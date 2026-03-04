#!/usr/bin/env python3
import os
import re
import sys

# Mots à exclure (les classes/structures Raylib, nos propres structures, etc.)
EXCLUDES = {
    "Texture2D", "Vector2", "Color", "KeyboardKey", "MouseButton", "Music", 
    "Sound", "Image", "Rectangle", "Font", "GameState", "IntroState", 
    "PlayerState", "t_player", "t_settings", "t_themes", "t_button", "t_resolution", 
    "t_res", "t_data", "t_time", "t_sky", "t_sun", "CheckKeyName", 
    "InitPlayer", "UpdatePlayer", "DrawPlayer", "LoadResources", 
    "UnloadResources", "LoadData", "SaveData", "LoadTextureFromFile", 
    "ChangeSelect", "MousePressed", "CenterTextPositionX", "CenterTextPositionY", 
    "AlphaFadingValue", "InitTimeCycle", "UpdateTime", "UpdateSky", 
    "UpdateSun", "DrawTime", "DrawSky", "DrawSun", "InitTheme", 
    "DrawButton", "DrawCursor", "LoadSettings", "SaveSettings", "baseSize"
}

def camel_to_snake(name):
    # re.sub = trouve ou le nouveau mot commence
    s1 = re.sub('(.)([A-Z][a-z]+)', r'\1_\2', name)
    return re.sub('([a-z0-9])([A-Z])', r'\1_\2', s1).lower()

def snake_to_pascal(name):
    return ''.join(word.capitalize() for word in name.split('_'))

def fix_file(filepath):
    with open(filepath, 'r', encoding='utf-8') as f:
        content = f.read()

    original_content = content

    # Corriger les variables (camelCase vers snake_case) 
    words = set(re.findall(r'\b[a-z]+[A-Z][a-zA-Z0-9]*\b', content))
    for word in words:
        if word not in EXCLUDES and word != "main":
            snake_word = camel_to_snake(word)
            # regex pour remplacer le mot exact
            content = re.sub(r'\b' + re.escape(word) + r'\b', snake_word, content)
            print(f"[{filepath}] Variable renommée : {word} -> {snake_word}")

    # Corriger les fonctions (snake_case ou minuscules vers PascalCase)
    lines = content.split('\n')
    for i, line in enumerate(lines):
        match = re.match(r'^([a-z][a-z0-9_]*)\(', line)
        if match:
            func_name = match.group(1)
            if func_name != "main":
                pascal_name = snake_to_pascal(func_name)
                # remplacer la ou la fonction a ete utiliser
                content = re.sub(r'\b' + re.escape(func_name) + r'\b', pascal_name, content)
                print(f"[{filepath}] Fonction renommée : {func_name} -> {pascal_name}")
                lines = content.split('\n')

    if content != original_content:
        with open(filepath, 'w', encoding='utf-8') as f:
            f.write(content)
        return True
    return False

def main():
    dirs_to_check = ['src', 'includes']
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
