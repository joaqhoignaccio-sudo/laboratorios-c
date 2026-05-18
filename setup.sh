#!/bin/bash
# ─────────────────────────────────────────────────────────
# setup.sh — Sube el repositorio a GitHub
# Uso: bash setup.sh <tu-usuario-github> <nombre-del-repo>
#
# Ejemplo:
#   bash setup.sh Joaqho laboratorios-c
# ─────────────────────────────────────────────────────────

USER=$1
REPO=$2

if [ -z "$USER" ] || [ -z "$REPO" ]; then
    echo "Uso: bash setup.sh <usuario-github> <nombre-repo>"
    echo "Ejemplo: bash setup.sh Joaqho laboratorios-c"
    exit 1
fi

echo "Inicializando repositorio Git..."
git init
git add .
git commit -m "Initial commit — Practicas universitarias C y NASM"
git branch -M main
git remote add origin "https://github.com/$USER/$REPO.git"

echo ""
echo "Subiendo a GitHub..."
git push -u origin main

echo ""
echo "Listo. Visita: https://github.com/$USER/$REPO"
