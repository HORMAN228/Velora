set -e
python3 art.py
for n in surface night sunset lagoon preview{0..3} icon; do inkscape "$n.svg" -o "$n.png" 2>/dev/null; done
convert icon.png -define icon:auto-resize=64,48,32,16 Velora.ico
montage preview{0..3}.png -tile 2x2 -geometry 720x465+5+5 -background '#35344a' Velora.png
