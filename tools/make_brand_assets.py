#!/usr/bin/env python3
"""Generate every logo / icon / banner of the project from one drawing.

Needs:  pip install cairosvg pillow
Run from the project root:  python tools/make_brand_assets.py
Colors and the name are read from brand/brand.json and the PALETTE below.
"""
import io
import json
import pathlib
import sys

import cairosvg
from PIL import Image, ImageDraw, ImageFilter

ROOT = pathlib.Path(__file__).resolve().parent.parent
NAME = json.loads((ROOT / "brand" / "brand.json").read_text(encoding="utf-8"))["name"]

PALETTE = {
    "bg_dark": "#0E0D18",
    "bg_mid": "#1D1B36",
    "indigo": "#4F46E5",
    "violet": "#8B5CF6",
    "lilac": "#C4B5FD",
    "orb": "#EDE9FE",
    "text": "#F4F2FF",
    "muted": "#A1A1AA",
    "error": "#F87171",
}

ARCH_OUTER = "M96 448V236C96 142 168 72 256 72C344 72 416 142 416 236V448Z"
ARCH_INNER = "M176 448V254C176 208 212 170 256 170C300 170 336 208 336 254V448Z"


def mark_group(prefix="g", fill=None, orb=True, glow=True):
    """The logo mark in a 512x512 box."""
    paint = fill or f"url(#{prefix}-grad)"
    defs = (
        f'<linearGradient id="{prefix}-grad" x1="96" y1="72" x2="416" y2="448" gradientUnits="userSpaceOnUse">'
        f'<stop offset="0" stop-color="{PALETTE["lilac"]}"/>'
        f'<stop offset="0.5" stop-color="{PALETTE["violet"]}"/>'
        f'<stop offset="1" stop-color="{PALETTE["indigo"]}"/></linearGradient>'
        f'<radialGradient id="{prefix}-orb" cx="256" cy="300" r="60" gradientUnits="userSpaceOnUse">'
        f'<stop offset="0" stop-color="{PALETTE["orb"]}"/>'
        f'<stop offset="0.45" stop-color="{PALETTE["lilac"]}"/>'
        f'<stop offset="1" stop-color="{PALETTE["violet"]}" stop-opacity="0"/></radialGradient>'
    )
    body = f'<path d="{ARCH_OUTER} {ARCH_INNER}" fill="{paint}" fill-rule="evenodd"/>'
    if orb:
        if glow:
            body += f'<circle cx="256" cy="300" r="60" fill="url(#{prefix}-orb)"/>'
        body += f'<circle cx="256" cy="300" r="22" fill="{PALETTE["orb"]}"/>'
    return defs, body


def svg_doc(width, height, view, content, defs=""):
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" viewBox="{view}">'
            f'<defs>{defs}</defs>{content}</svg>')


def mark_svg(width=512, height=512, **kw):
    defs, body = mark_group(**kw)
    return svg_doc(width, height, "0 0 512 512", body, defs)


def app_icon_svg():
    defs, body = mark_group("icon")
    bg = (f'<linearGradient id="bg" x1="0" y1="0" x2="512" y2="512" gradientUnits="userSpaceOnUse">'
          f'<stop offset="0" stop-color="{PALETTE["bg_mid"]}"/><stop offset="1" stop-color="{PALETTE["bg_dark"]}"/></linearGradient>')
    content = (f'<rect width="512" height="512" rx="112" fill="url(#bg)"/>'
               f'<g transform="translate(64 60) scale(0.75)">{body}</g>')
    return svg_doc(512, 512, "0 0 512 512", content, defs + bg)


def png(svg, size=None, width=None, height=None):
    data = cairosvg.svg2png(bytestring=svg.encode("utf-8"), output_width=width or size, output_height=height or size)
    return Image.open(io.BytesIO(data)).convert("RGBA")


def write(path, text):
    path = ROOT / path
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="utf-8")


def save(img, path, **kw):
    path = ROOT / path
    path.parent.mkdir(parents=True, exist_ok=True)
    img.save(path, **kw)


def wordmark(height, color):
    font = "/usr/share/fonts/truetype/google-fonts/Poppins-Bold.ttf"
    from PIL import ImageFont
    size = int(height * 0.95)
    f = ImageFont.truetype(font, size)
    probe = Image.new("RGBA", (10, 10))
    box = ImageDraw.Draw(probe).textbbox((0, 0), NAME, font=f)
    w, h = box[2] - box[0], box[3] - box[1]
    img = Image.new("RGBA", (w + 4, h + 8), (0, 0, 0, 0))
    ImageDraw.Draw(img).text((2 - box[0], 4 - box[1]), NAME, font=f, fill=color)
    return img


def hero(width, height, with_mark=True):
    base = Image.new("RGB", (width, height), PALETTE["bg_dark"])
    glow = Image.new("RGB", (width, height), (0, 0, 0))
    d = ImageDraw.Draw(glow)
    d.ellipse((width * 0.35, -height * 0.25, width * 1.25, height * 0.75), fill=(110, 80, 235))
    d.ellipse((-width * 0.25, height * 0.45, width * 0.55, height * 1.3), fill=(60, 55, 200))
    glow = glow.filter(ImageFilter.GaussianBlur(radius=width * 0.12))
    out = Image.blend(base, Image.composite(glow, base, Image.new("L", (width, height), 150)), 0.9)
    ring = Image.new("RGBA", (width, height), (0, 0, 0, 0))
    rd = ImageDraw.Draw(ring)
    cx, cy = width * 0.68, height * 0.62
    for i, r in enumerate((0.28, 0.40, 0.54)):
        rr = height * r
        rd.rounded_rectangle((cx - rr * 0.8, cy - rr * 1.15, cx + rr * 0.8, cy + rr * 1.15),
                             radius=int(rr * 0.8), outline=(196, 181, 253, 70 - i * 18), width=3)
    out = Image.alpha_composite(out.convert("RGBA"), ring)
    if with_mark:
        logo = png(mark_svg(), size=int(height * 0.42))
        out.alpha_composite(logo, (int(cx - logo.width / 2), int(cy - logo.height / 2)))
    return out.convert("RGB")


def main():
    # ---- master vector files
    write("brand/assets/logo-mark.svg", mark_svg())
    write("brand/assets/app-icon.svg", app_icon_svg())

    # ---- in-app images
    defs, body = mark_group("app")
    write("client/images/amneziaLogo.svg", svg_doc(131, 131, "0 0 512 512", body, defs))
    # Qt on Windows draws this SVG badly (gradients), so the app UI uses a PNG of the same logo
    save(png(svg_doc(512, 512, "0 0 512 512", body, defs), size=393), "client/images/qanatLogo.png")
    defs24, body24 = mark_group("small", fill="#D7D8DB", orb=True, glow=False)
    write("client/images/controls/amnezia.svg",
          svg_doc(24, 24, "0 0 512 512", body24.replace(PALETTE["orb"], "#D7D8DB"), ""))

    icon = png(app_icon_svg(), size=256)
    save(icon, "client/images/icon.png")
    save(png(app_icon_svg(), size=512), f"deploy/data/linux/{NAME}.png")
    icon.save(ROOT / "client/images/app.ico", sizes=[(16, 16), (24, 24), (32, 32), (48, 48), (64, 64), (128, 128), (256, 256)])

    for state, kw in {"default": {"fill": PALETTE["muted"]}, "active": {}, "error": {"fill": PALETTE["error"]}}.items():
        save(png(mark_svg(prefix=f"t{state}", **kw), size=200), f"client/images/tray/{state}.png")

    save(wordmark(44, PALETTE["text"]), "client/images/AmneziaVPN.png")
    save(hero(1200, 1025), "client/images/update/updateHeroDark.jpg", quality=92)

    # ---- README / GitHub / site assets
    banner_defs, banner_body = mark_group("ban")
    wm = wordmark(110, PALETTE["text"])
    banner = Image.new("RGBA", (1600, 400), PALETTE["bg_dark"])
    banner.alpha_composite(hero(1600, 400, with_mark=False).convert("RGBA"))
    mk = png(mark_svg(), size=230)
    banner.alpha_composite(mk, (170, 85))
    banner.alpha_composite(wm, (450, 100))
    tag = wordmark(40, PALETTE["lilac"])
    from PIL import ImageFont
    f = ImageFont.truetype("/usr/share/fonts/truetype/google-fonts/Poppins-Medium.ttf", 38)
    ImageDraw.Draw(banner).text((456, 250), "Fast, private, self-hosted VPN client", font=f, fill=PALETTE["lilac"])
    save(banner.convert("RGB"), "brand/assets/banner.png")

    social = Image.new("RGBA", (1280, 640), PALETTE["bg_dark"])
    social.alpha_composite(hero(1280, 640, with_mark=False).convert("RGBA"))
    social.alpha_composite(png(mark_svg(), size=300), (130, 170))
    social.alpha_composite(wordmark(120, PALETTE["text"]), (470, 215))
    f2 = ImageFont.truetype("/usr/share/fonts/truetype/google-fonts/Poppins-Medium.ttf", 36)
    ImageDraw.Draw(social).text((476, 380), "Self-hosted VPN client  -  AmneziaWG", font=f2, fill=PALETTE["lilac"])
    save(social.convert("RGB"), "brand/assets/social-preview.png")

    save(png(mark_svg(), size=512), "brand/assets/logo-mark.png")
    save(png(app_icon_svg(), size=512), "brand/assets/app-icon.png")
    favicon = png(app_icon_svg(), size=256)
    favicon.save(ROOT / "docs/site/favicon.ico", sizes=[(16, 16), (32, 32), (48, 48)]) if (ROOT / "docs/site").exists() else None
    print("assets generated")


if __name__ == "__main__":
    sys.exit(main())
