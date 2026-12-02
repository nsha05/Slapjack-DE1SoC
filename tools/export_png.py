#!/usr/bin/env python3
"""Dump every RGB565 array in src/assets/ back out as a PNG (into assets_png/)."""
import re
from pathlib import Path

import numpy as np
from PIL import Image

root = Path(__file__).resolve().parent.parent
out = root / "assets_png"
out.mkdir(exist_ok=True)
decl = re.compile(r"const int (\w+)\[(\d+)\]\[(\d+)\]\s*=\s*\{")

for path in (root / "src" / "assets").glob("*.c"):
    text = path.read_text()
    for m in decl.finditer(text):
        name, h, w = m.group(1), int(m.group(2)), int(m.group(3))
        end = text.index("};", m.end())
        nums = np.array(re.findall(r"\d+", text[m.end():end])[: h * w], dtype=np.uint32)
        a = nums.reshape(h, w) & 0xFFFF
        rgb = np.dstack([((a >> 11) & 31) * 255 // 31,
                         ((a >> 5) & 63) * 255 // 63,
                         (a & 31) * 255 // 31]).astype(np.uint8)
        Image.fromarray(rgb).save(out / f"{name}.png")
        print(name)
