#!/usr/bin/env python3
"""Génère la version anglaise du site (site/en/) à partir des pages françaises.

Après une modification du site français : python3 scripts/site_en.py
Le script s'arrête et liste les textes qui n'ont pas encore de traduction
dans scripts/site_en.json.
"""
import json, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SITE = ROOT / "site"
URL = "https://mickog91.github.io/soriq/"
PAGES = ["index.html", "confidentialite.html", "mentions-legales.html"]
EN = json.loads((ROOT / "scripts" / "site_en.json").read_text(encoding="utf-8"))

TOKEN = re.compile(r"(<!--.*?-->|<script\b[^>]*>.*?</script>|<style\b[^>]*>.*?</style>|<[^>]+>)", re.S)
ATTR = re.compile(r'\b(alt|aria-label|title|placeholder)="([^"]*)"')
META = re.compile(r'<meta (?:name|property)="(?:description|claude:search|og:title|og:description|og:image:alt)"')
CONTENT = re.compile(r'\bcontent="([^"]*)"')
LOCAL = re.compile(r'\b(href|src|poster)="((?:img|css|js|assets|fonts)/[^"]*)"')
SWITCH = re.compile(r"<!--lang-->.*?<!--/lang-->", re.S)

missing = []


def tr(s):
    core = s.strip()
    if not re.search(r"[A-Za-zÀ-ÖØ-öø-ÿ]", re.sub(r"&#?\w+;", "", core)):
        return s
    if core not in EN:
        if core not in missing:
            missing.append(core)
        return s
    return s.replace(core, EN[core])


def tag(t):
    t = ATTR.sub(lambda m: f'{m[1]}="{tr(m[2])}"', t)
    if META.match(t):
        t = CONTENT.sub(lambda m: f'content="{tr(m[1])}"', t)
    return LOCAL.sub(lambda m: f'{m[1]}="../{m[2]}"', t)


def jsonld(block):
    body = block[block.index(">") + 1 : block.rindex("<")]
    data = json.loads(body)
    data["description"] = tr(data["description"])
    data["url"] = URL + "en/"
    return block.replace(body, json.dumps(data, ensure_ascii=False))


def switch(page):
    """Interrupteur de la page anglaise : activé, il ramène à la version française."""
    href = "../" if page == "index.html" else "../" + page
    return (f'<!--lang--><a class="lang on" href="{href}" hreflang="fr" '
            'aria-label="English is on. Switch back to French">'
            '<span>English</span><i aria-hidden="true"></i></a><!--/lang-->')


def convert(page):
    html = (SITE / page).read_text(encoding="utf-8")
    html = SWITCH.sub("\x00", html)
    out = []
    for i, part in enumerate(TOKEN.split(html)):
        if i % 2 == 0:
            out.append(tr(part))
        elif part.startswith("<script") and "ld+json" in part:
            out.append(jsonld(part))
        elif part.startswith("<script"):
            out.append(tag(part))
        elif part.startswith("<!--"):
            out.append(part)
        else:
            out.append(tag(part))
    html = "".join(out).replace("\x00", switch(page))
    html = html.replace('<html lang="fr">', '<html lang="en">')
    html = html.replace('content="fr_FR"', 'content="en_US"')
    html = html.replace(f'<link rel="canonical" href="{URL}">', f'<link rel="canonical" href="{URL}en/">')
    html = html.replace(f'property="og:url" content="{URL}"', f'property="og:url" content="{URL}en/"')
    return html


results = {p: convert(p) for p in PAGES}
if missing:
    print("Textes sans traduction dans scripts/site_en.json :")
    print(json.dumps(missing, ensure_ascii=False, indent=0))
    sys.exit(1)
(SITE / "en").mkdir(exist_ok=True)
for p, html in results.items():
    (SITE / "en" / p).write_text(html, encoding="utf-8")
print("OK :", ", ".join("site/en/" + p for p in PAGES))
