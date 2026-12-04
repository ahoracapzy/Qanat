#!/usr/bin/env python3
"""Adds numbered arrows to the screenshots in docs/screenshots/raw.

The images carry only numbers. The explanation of each number is written in the README, in every
language, so one set of images serves all of them.

Needs only Pillow:   pip install pillow
Run from the project root:   python tools/annotate_screenshots.py

Input : docs/screenshots/raw/<name>.png   (clean screenshots, see tools/screenshots/README.md)
Output: docs/screenshots/<name>.png       (and a copy in docs/site/screenshots)

Coordinates below are pixels of the 560-pixel-wide clean screenshot, whatever its real size.
"""
import pathlib
import shutil

from PIL import Image, ImageDraw, ImageFilter, ImageFont

ROOT = pathlib.Path(__file__).resolve().parent.parent
RAW = ROOT / "docs" / "screenshots" / "raw"
OUT = ROOT / "docs" / "screenshots"
SITE = ROOT / "docs" / "site" / "screenshots"
FONT = ROOT / "client" / "fonts" / "pt-root-ui_vf.ttf"

SCALE = 1.5          # output size relative to the 560-pixel layout
MARGIN = 78          # space for the number badges on each side
PAD = 22
BG = (10, 9, 18)
ACCENT = (139, 92, 246)
LINE = (196, 181, 253)

# name -> list of (side, x, y, dy)   side: "L" or "R"; dy moves the badge up or down
SPECS = {
    "01-add-connection": [
        ("R", 500, 128, 0), ("R", 490, 274, 0), ("R", 490, 357, 0), ("R", 490, 442, 0),
        ("R", 490, 526, 0), ("R", 490, 610, 0), ("L", 279, 684, 0),
    ],
    "02-server-ssh": [
        ("L", 20, 152, 0), ("L", 20, 227, 0), ("R", 509, 303, 0), ("R", 500, 395, 0),
        ("R", 490, 493, 0), ("R", 500, 612, 0),
    ],
    "03-home": [
        ("R", 375, 227, 0), ("R", 385, 484, 0), ("R", 350, 577, 0), ("R", 385, 625, 0), ("L", 217, 684, 0),
    ],
    # the traffic panel spans x 70..490, y 383..456 in this layout
    "04-home-connected": [
        ("R", 373, 186, 0), ("L", 78, 420, 0), ("R", 286, 385, -44), ("R", 484, 420, 0), ("R", 385, 484, 14),
    ],
    "05-servers": [
        ("R", 350, 106, 0), ("R", 352, 231, 0), ("L", 43, 349, 0), ("R", 505, 349, 0), ("L", 43, 421, 0),
    ],
    "06-protocols": [
        ("L", 43, 291, 0), ("L", 43, 393, 0), ("L", 43, 484, 0), ("L", 43, 576, 0),
    ],
    "07-settings": [
        ("R", 492, 99, 0), ("R", 492, 155, 0), ("R", 492, 211, 0), ("R", 492, 267, 0),
        ("R", 492, 323, 0), ("R", 492, 379, 0),
    ],
    # row centres measured from the separator lines of the render
    "08-connection": [
        ("R", 516, 107, 0), ("R", 490, 179, 0), ("R", 490, 251, 0), ("R", 490, 323, 0),
        ("R", 516, 405, 0), ("R", 516, 497, 0), ("R", 490, 579, 0),
    ],
    "09-killswitch": [
        ("R", 516, 101, 0), ("R", 440, 165, 0), ("L", 43, 265, 0), ("R", 490, 375, 0),
    ],
    "10-dns": [
        ("R", 400, 152, 0), ("R", 400, 227, 0), ("R", 400, 620, 0), ("R", 400, 679, 0),
    ],
    "11-application": [
        ("R", 516, 107, 0), ("R", 516, 179, 0), ("R", 516, 261, 0), ("R", 490, 343, 0),
        ("R", 490, 415, 0), ("R", 490, 480, 0),
    ],
    "12-backup": [
        ("R", 440, 179, 0), ("R", 440, 620, 0), ("R", 440, 679, 0),
    ],
    "13-about": [
        ("L", 280, 118, 0), ("L", 22, 420, 0), ("L", 22, 490, 0), ("L", 22, 563, 0), ("L", 22, 633, 0),
        ("R", 342, 713, 0), ("R", 352, 763, 0), ("R", 345, 815, 0),
    ],
    "14-update": [
        ("R", 172, 192, 0), ("R", 400, 250, 0), ("L", 12, 332, 0), ("R", 400, 426, 0), ("L", 12, 497, 0),
        ("R", 400, 680, 0),
    ],
}


def font(size):
    try:
        f = ImageFont.truetype(str(FONT), size)
        try:
            f.set_variation_by_axes([700])
        except Exception:
            pass
        return f
    except OSError:
        return ImageFont.load_default(size=size)


def annotate(name, items):
    raw = Image.open(RAW / f"{name}.png").convert("RGB")
    w = int(560 * SCALE)
    h = int(raw.height * 560 / raw.width * SCALE)
    shot = raw.resize((w, h), Image.LANCZOS)

    width = w + MARGIN * 2 + PAD * 2
    height = h + PAD * 2
    ox, oy = MARGIN + PAD, PAD
    SS = 2  # draw at 2x and shrink, for smooth lines
    canvas = Image.new("RGB", (width * SS, height * SS), BG)

    # soft glow and border around the screenshot
    glow = Image.new("RGB", canvas.size, BG)
    ImageDraw.Draw(glow).rounded_rectangle([ox * SS - 6, oy * SS - 6, (ox + w) * SS + 6, (oy + h) * SS + 6], 22, fill=(60, 40, 110))
    canvas = Image.blend(canvas, glow.filter(ImageFilter.GaussianBlur(26)), 0.55)
    d = ImageDraw.Draw(canvas)
    mask = Image.new("L", (w * SS, h * SS), 0)
    ImageDraw.Draw(mask).rounded_rectangle([0, 0, w * SS - 1, h * SS - 1], 14 * SS, fill=255)
    canvas.paste(shot.resize((w * SS, h * SS), Image.LANCZOS), (ox * SS, oy * SS), mask)
    d.rounded_rectangle([ox * SS, oy * SS, (ox + w) * SS, (oy + h) * SS], 14 * SS, outline=(58, 54, 96), width=2 * SS)

    # badge positions: keep badges on one side at least 46 px apart
    plan = []
    for i, (side, x, y, dy) in enumerate(items, 1):
        plan.append([i, side, x, y, y * SCALE + oy + dy])
    for side in ("L", "R"):
        group = sorted([p for p in plan if p[1] == side], key=lambda p: p[4])
        last = -999
        for p in group:
            if p[4] < last + 46:
                p[4] = last + 46
            last = p[4]

    for i, side, x, y, by in plan:
        tx, ty = ox + x * SCALE, oy + y * SCALE
        bx = (ox - 36) if side == "L" else (ox + w + 36)
        c = bx + (tx - bx) * 0.55
        pts = []
        for k in range(41):  # cubic bezier from the badge to the target
            t = k / 40
            px = (1 - t) ** 3 * bx + 3 * (1 - t) ** 2 * t * c + 3 * (1 - t) * t ** 2 * c + t ** 3 * tx
            py = (1 - t) ** 3 * by + 3 * (1 - t) ** 2 * t * by + 3 * (1 - t) * t ** 2 * ty + t ** 3 * ty
            pts.append((px * SS, py * SS))
        d.line(pts, fill=LINE, width=int(2.6 * SS), joint="curve")
        # a hollow ring, so the text or icon under it stays readable
        for radius, colour, thickness in ((10, (244, 242, 255), 2), (8, ACCENT, 3)):
            d.ellipse([(tx - radius) * SS, (ty - radius) * SS, (tx + radius) * SS, (ty + radius) * SS],
                      outline=colour, width=int(thickness * SS))
        br = 17
        d.ellipse([(bx - br) * SS, (by - br) * SS, (bx + br) * SS, (by + br) * SS], fill=ACCENT, outline=(244, 242, 255), width=2 * SS)
        f = font(19 * SS)
        label = str(i)
        box = d.textbbox((0, 0), label, font=f)
        d.text((bx * SS - (box[2] + box[0]) / 2, by * SS - (box[3] + box[1]) / 2), label, font=f, fill=(255, 255, 255))

    return canvas.resize((width, height), Image.LANCZOS)


def main():
    SITE.mkdir(parents=True, exist_ok=True)
    for name, items in SPECS.items():
        out = annotate(name, items)
        target = OUT / f"{name}.png"
        out.save(target, optimize=True)
        shutil.copyfile(target, SITE / target.name)
        print("wrote", target.relative_to(ROOT), out.size, f"{target.stat().st_size // 1024} KB")


if __name__ == "__main__":
    main()
