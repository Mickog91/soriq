#!/usr/bin/env python3
"""Fabrique les images de l'installeur (accueil/fin 164x314, bandeau 150x57) aux couleurs de Soriq.
Usage : python3 make_art.py   (écrit welcome.bmp, welcome-en.bmp et header.bmp à côté du script ; nécessite Pillow et rsvg-convert)"""
import io, os, subprocess
from PIL import Image, ImageDraw, ImageFont, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
BG = (0x0D, 0x0A, 0x18); SURF = (0x17, 0x12, 0x28); TEXT = (0xF3, 0xF0, 0xFA)
MUTED = (0xB4, 0xAA, 0xCB); PINK = (0xFF, 0x2E, 0x9A); CYAN = (0x21, 0xE6, 0xD1)
SVG = ('<svg xmlns="http://www.w3.org/2000/svg" viewBox="4 -10 224 224"><g fill="none" stroke-linecap="round" stroke-linejoin="round"><path d="M52.4 181.6L43.9 190.1" stroke="#21E6D1" stroke-width="7"/><path d="M32.9 152.4L21.8 157.0" stroke="#21E6D1" stroke-width="7"/><path d="M26.0 118.0L14.0 118.0" stroke="#21E6D1" stroke-width="7"/><path d="M32.9 83.6L21.8 79.0" stroke="#21E6D1" stroke-width="7"/><path d="M52.4 54.4L43.9 45.9" stroke="#21E6D1" stroke-width="7"/><path d="M81.6 34.9L77.0 23.8" stroke="#21E6D1" stroke-width="7"/><path d="M116.0 28.0L116.0 16.0" stroke="#21E6D1" stroke-width="7"/><path d="M150.4 34.9L155.0 23.8" stroke="#21E6D1" stroke-width="7"/><path d="M179.6 54.4L188.1 45.9" stroke="#21E6D1" stroke-width="7"/><path d="M199.1 83.6L210.2 79.0" stroke="#4A3B73" stroke-width="7"/><path d="M206.0 118.0L218.0 118.0" stroke="#4A3B73" stroke-width="7"/><circle cx="116" cy="118" r="62" stroke="#F3F0FA" stroke-width="24"/><path d="M116 118L140.0 94.0" stroke="#21E6D1" stroke-width="20"/><path d="M140 138L190 172" stroke="#FF2E9A" stroke-width="24"/></g></svg>')
FONTS = ['/usr/share/fonts/opentype/inter/Inter-Bold.otf', '/usr/share/fonts/opentype/inter/Inter-SemiBold.otf']
FONT_R = '/usr/share/fonts/opentype/inter/Inter-Regular.otf'
S = 4  # on dessine 4 fois plus grand puis on réduit (bords lisses)

def logo(h):
    png = subprocess.run(['rsvg-convert', '-h', str(h), '-f', 'png'], input=SVG.encode(), capture_output=True, check=True).stdout
    return Image.open(io.BytesIO(png)).convert('RGBA')

def font(path, px): return ImageFont.truetype(path, px)

def welcome(lines=('Chaque voix', 'à sa place.'), name='welcome.bmp'):
    W, H = 164 * S, 314 * S
    im = Image.new('RGB', (W, H), BG)
    # léger dégradé vertical vers le violet sombre
    d = ImageDraw.Draw(im)
    for y in range(H):
        t = y / H
        c = tuple(int(BG[i] + (SURF[i] - BG[i]) * t) for i in range(3))
        d.line([(0, y), (W, y)], fill=c)
    # halo rose très discret en bas
    glow = Image.new('RGB', (W, H), (0, 0, 0)); g = ImageDraw.Draw(glow)
    g.ellipse([-W // 2, int(H * .78), W + W // 2, int(H * 1.35)], fill=(44, 8, 30))
    glow = glow.filter(ImageFilter.GaussianBlur(40 * S))
    im = Image.blend(im, Image.composite(glow, im, Image.new('L', (W, H), 255)), 0.0)
    from PIL import ImageChops
    im = ImageChops.add(im, glow)
    lg = logo(70 * S)
    im.paste(lg, ((W - lg.width) // 2, 40 * S), lg)
    d = ImageDraw.Draw(im)
    f = None
    for p in FONTS:
        if os.path.exists(p): f = font(p, 30 * S); break
    t = 'Soriq'; tw = d.textlength(t, font=f)
    d.text(((W - tw) / 2, 124 * S), t, font=f, fill=TEXT)
    fs = font(FONT_R, 11 * S)
    for i, line in enumerate(lines):
        lw = d.textlength(line, font=fs)
        d.text(((W - lw) / 2, (170 + i * 16) * S), line, font=fs, fill=MUTED)
    # fine barre rose → cyan en bas
    for x in range(W):
        t = x / W
        c = tuple(int(PINK[i] + (CYAN[i] - PINK[i]) * t) for i in range(3))
        d.line([(x, H - 4 * S), (x, H)], fill=c)
    im.resize((164, 314), Image.LANCZOS).save(os.path.join(HERE, name))

def header():
    W, H = 150 * S, 57 * S
    im = Image.new('RGB', (W, H), BG)
    lg = logo(34 * S)
    d = ImageDraw.Draw(im)
    f = None
    for p in FONTS:
        if os.path.exists(p): f = font(p, 19 * S); break
    t = 'Soriq'; tw = d.textlength(t, font=f); total = lg.width + 8 * S + tw
    x0 = (W - total) / 2
    im.paste(lg, (int(x0), (H - lg.height) // 2 - 2 * S), lg)
    d.text((x0 + lg.width + 8 * S, (H - 19 * S) / 2 - 7 * S), t, font=f, fill=TEXT)
    for x in range(W):
        tt = x / W
        c = tuple(int(PINK[i] + (CYAN[i] - PINK[i]) * tt) for i in range(3))
        d.line([(x, H - 2 * S), (x, H)], fill=c)
    im.resize((150, 57), Image.LANCZOS).save(os.path.join(HERE, 'header.bmp'))

if __name__ == '__main__':
    welcome(); welcome(('Every voice', 'in its place.'), 'welcome-en.bmp'); header(); print('welcome.bmp, welcome-en.bmp et header.bmp écrits')
