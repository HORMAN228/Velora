set -e
python3 art.py
for n in surface preview icon; do inkscape "$n.svg" -o "$n.png" 2>/dev/null; done
convert icon.png -define icon:auto-resize=64,48,32,16 Velora.ico
cp preview.png Velora.png
