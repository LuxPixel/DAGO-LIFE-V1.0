#!/bin/bash

# check_norm.sh - Script de vérification de la norme DAGO LIFE

RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m'

ERRORS=0

echo -e "${YELLOW}Vérification de la Norme...${NC}"

# Vérification des noms de variables (snake_case)
check_variables() {
    echo -e "\n${YELLOW}[1/3] Vérification des variables (snake_case)...${NC}"
    VIOLATIONS=$(find src/ includes/ -type f \( -name "*.c" -o -name "*.h" \) -exec grep -HnE "\b[a-z]+[A-Z][a-zA-Z0-9]*\b" {} + | \
        grep -vE "Texture2D|Vector2|Color|KeyboardKey|MouseButton|Music|Sound|Image|Rectangle|Font|GameState|IntroState|PlayerState|t_player|Settings|Themes|t_button|Resolution|Res|Data|t_time|t_sky|t_sun|CheckKeyName|InitPlayer|UpdatePlayer|DrawPlayer|LoadResources|UnloadResources|LoadData|SaveData|LoadTextureFromFile|ChangeSelect|MousePressed|CenterTextPositionX|CenterTextPositionY|AlphaFadingValue|InitTimeCycle|UpdateTime|UpdateSky|UpdateSun|DrawTime|DrawSky|DrawSun|InitTheme|DrawButton|DrawCursor|LoadSettings|SaveSettings|baseSize|frameCount|logoScreen")
    
    if [ -n "$VIOLATIONS" ]; then
        echo -e "${RED}Violations détectées (Variables devant être en snake_case):${NC}"
        echo "$VIOLATIONS"
        ERRORS=$((ERRORS + 1))
    else
        echo -e "${GREEN}OK${NC}"
    fi
}

#  Vérification des noms de fonctions
check_functions() {
    echo -e "\n${YELLOW}[2/3] Vérification des fonctions (PascalCase)...${NC}"
    VIOLATIONS=$(find src/ includes/ -type f \( -name "*.c" -o -name "*.h" \) -exec grep -HnE "^[a-z][a-z0-9_]+\(" {} + | grep -v "main(")
    
    if [ -n "$VIOLATIONS" ]; then
        echo -e "${RED}Violations détectées (Fonctions devant être en PascalCase):${NC}"
        echo "$VIOLATIONS"
        ERRORS=$((ERRORS + 1))
    else
        echo -e "${GREEN}OK${NC}"
    fi
}

#  Vérification de la mise à jour du CHANGELOG.md
check_changelog() {
    echo -e "\n${YELLOW}[3/3] Vérification du CHANGELOG.md...${NC}"
    # Si on est dans un dépôt git, on vérifie si CHANGELOG.md a été modifié parallèlement aux fichiers sources
    if git rev-parse --is-inside-work-tree > /dev/null 2>&1; then
        SOURCE_CHANGES=$(git diff --name-only | grep -E "\.c$|\.h$")
        CHANGELOG_CHANGES=$(git diff --name-only | grep "CHANGELOG.md")
        
        if [ -n "$SOURCE_CHANGES" ] && [ -z "$CHANGELOG_CHANGES" ]; then
            echo -e "${RED}Attention: Vous avez modifié du code source mais pas le CHANGELOG.md !${NC}"
            ERRORS=$((ERRORS + 1))
        else
            echo -e "${GREEN}OK${NC}"
        fi
    else
        echo -e "${YELLOW}Pas un dépôt Git, vérification passée.${NC}"
    fi
}

check_variables
check_functions
check_changelog

if [ $ERRORS -eq 0 ]; then
    echo -e "${GREEN}Audit terminé : Norme respectée !${NC}"
    exit 0
else
    echo -e "${RED}Audit terminé : $ERRORS type(s) de violation(s) trouvée(s).${NC}"
    exit 1
fi
