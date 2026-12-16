#!/usr/bin/env bash
# Genera el libro del robot en HTML y PDF.
#   Requisitos: pandoc (>= 2.11), python3 y, para el PDF, node con playwright y Chromium.
#   Uso: docs/libro/build.sh            -> docs/libro/salida/robot_mecanum.{html,pdf}
set -euo pipefail
DIR="$(cd "$(dirname "$0")" && pwd)"
OUT="$DIR/salida"; mkdir -p "$OUT"
TMP="$(mktemp -d)"; trap 'rm -rf "$TMP"' EXIT
python3 "$DIR/preparar.py" "$TMP/libro.md"
FECHA="$(date +%Y-%m-%d)"
pandoc "$TMP/libro.md" -f markdown+pipe_tables+tex_math_dollars-implicit_figures \
  -t html5 -s --embed-resources --mathml --toc --toc-depth=2 --number-sections \
  --css "$DIR/estilo.css" -B "$DIR/portada.html" \
  --metadata pagetitle="Robot Mecanum" --metadata lang=es --metadata date="$FECHA" \
  --resource-path="$DIR" -o "$OUT/robot_mecanum.html"
echo "HTML: $OUT/robot_mecanum.html"
if command -v node >/dev/null && node -e "require('playwright')" 2>/dev/null; then
  node "$DIR/pdf.js" "$OUT/robot_mecanum.html" "$OUT/robot_mecanum.pdf"
  echo "PDF:  $OUT/robot_mecanum.pdf"
else
  echo "Sin node+playwright: abre el HTML en el navegador e imprime a PDF."
fi
