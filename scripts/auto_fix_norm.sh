#!/bin/bash

# auto_fix_norm.sh - Script pour appeler l'autofix python
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m'

echo -e "${YELLOW}Normalize code${NC}"

if command -v python3 &>/dev/null; then
    python3 scripts/auto_fix_norm.py
else
    echo -e "${RED}Erreur : python3 n'est pas installé sur votre système .${NC}"
    exit 1
fi

echo -e "${YELLOW}Vérification avec le script de norme normal :${NC}"
bash scripts/check_norm.sh
