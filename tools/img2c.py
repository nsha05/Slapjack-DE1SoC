#!/usr/bin/env python3
"""Convert an image into an RGB565 C array for the VGA pixel buffer.

    python3 tools/img2c.py card.png jackS --size 75x107 >> src/assets/cards.c
"""
import argparse
from PIL import Image

p = argparse.ArgumentParser()
p.add_argument("image")
p.add_argument("name")
p.add_argument("--size", help="WxH to resize to, e.g. 75x107")
args = p.parse_args()

img = Image.open(args.image).convert("RGB")
if args.size:
    w, h = map(int, args.size.lower().split("x"))
    img = img.resize((w, h), Image.LANCZOS)
w, h = img.size

rows = []
for y in range(h):
    px = []
    for x in range(w):
        r, g, b = img.getpixel((x, y))
        px.append(str(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)))
    rows.append("{" + ",".join(px) + "}")

print(f"const int {args.name}[{h}][{w}] = {{")
print(",\n".join(rows))
print("};")
