#!/usr/bin/env python3
import os
import re
import sys

# Mots à exclure (les classes/structures Raylib, nos propres structures, etc.)
EXCLUDES = {
    "Texture2D", "Vector2", "Color", "KeyboardKey", "MouseButton", "Music", 
    "Sound", "Image", "Rectangle", "Font", "GameState", "IntroState", 
    "PlayerState", "Player", "Settings", "Theme", "Button", "t_resolution", 
    "t_res", "t_data", "t_time", "t_sky", "t_sun", "CheckKeyName", 
    "InitPlayer", "UpdatePlayer", "DrawPlayer", "LoadResources", 
    "UnloadResources", "LoadData", "SaveData", "LoadTextureFromFile", 
    "ChangeSelect", "MousePressed", "CenterTextPositionX", "CenterTextPositionY", 
    "AlphaFadingValue", "InitTimeCycle", "UpdateTime", "UpdateSky", 
    "UpdateSun", "DrawTime", "DrawSky", "DrawSun", "InitTheme", 
    "DrawButton", "DrawCursor", "LoadSettings", "SaveSettings", "baseSize"
}

def camel_to_snake(name):
    s1 = re.sub('(.)([A-Z][a-z]+)', r'\1_\2', name)
    return re.sub('([a-z0-9])([A-Z])', r'\1_\2', s1).lower()

def snake_to_pascal(name):
    return ''.join(word.capitalize() for word in name.split('_'))

def fix_file(filepath):
    with open(filepath, 'r', encoding='utf-8') as f:
        content = f.read()

    original_content = content

    # 1. Fix variables (camelCase to snake_case) 
    words = set(re.findall(r'\b[a-z]+[A-Z][a-zA-Z0-9]*\b', content))
    for word in words:
        if word not in EXCLUDES and word != "main":
            snake_word = camel_to_snake(word)
            # Use negative lookbehind/lookahead to only replace exact words
            content = re.sub(r'\b' + re.escape(word) + r'\b', snake_word, content)
            print(f"[{filepath}] Renamed variable: {word} -> {snake_word}")

    # 2. Fix functions (snake_case or lowercase to PascalCase)
    lines = content.split('\n')
    for i, line in enumerate(lines):
        # Match function declarations specifically at the start of a line
        match = re.match(r'^([a-z][a-z0-9_]*)\(', line)
        if match:
            func_name = match.group(1)
            if func_name != "main":
                pascal_name = snake_to_pascal(func_name)
                # replace in the whole file because this function is called elsewhere!
                content = re.sub(r'\b' + re.escape(func_name) + r'\b', pascal_name, content)
                print(f"[{filepath}] Renamed function: {func_name} -> {pascal_name}")
                # We update lines in memory just to avoid messing up the loop
                lines = content.split('\n')

    if content != original_content:
        with open(filepath, 'w', encoding='utf-8') as f:
            f.write(content)
        return True
    return False

def main():
    dirs_to_check = ['scripts', 'includes']
    fixed_any = False

    for d in dirs_to_check:
        if not os.path.exists(d):
            continue
        for root, dirs, files in os.walk(d):
            for file in files:
                if file.endswith('.c') or file.endswith('.h'):
                    filepath = os.path.join(root, file)
                    if fix_file(filepath):
                        fixed_any = True

    if fixed_any:
        print("\nFix complet ! Veuillez recompiler avec 'make' pour vérifier les changements.")
    else:
        print("\nAucune violation de norme n'a pu être corrigée automatiquement (ou il n'y en a pas).")

if __name__ == "__main__":
    main()
