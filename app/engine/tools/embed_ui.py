#!/usr/bin/env python3
"""Intègre ui/index.html dans core/ui_page.hpp (une chaîne C++) et calcule la politique CSP avec les empreintes SHA-256
du <script> et du <style> : le navigateur n'exécute que CE script, rien d'autre (pas de script injecté, pas d'attribut onclick).
Usage : python3 tools/embed_ui.py   (depuis code/engine ; à relancer après chaque modification de ui/index.html)"""
import base64, hashlib, re, subprocess, sys, pathlib
root = pathlib.Path(__file__).resolve().parent.parent
fr = (root / "ui" / "index.html").read_text(encoding="utf-8")
# version anglaise : fabriquée à partir du français et de ui/en.json (Node ; « npm ci » une fois dans tools/)
gen = subprocess.run(["node", str(root / "tools" / "ui_en.js")], capture_output=True, encoding="utf-8")
if gen.returncode:
    sys.exit("version anglaise : " + gen.stderr)

def check(html):
    scripts = re.findall(r"<script>(.*?)</script>", html, re.S)
    styles = re.findall(r"<style>(.*?)</style>", html, re.S)
    if len(scripts) != 1 or len(styles) != 1:
        sys.exit("ui/index.html doit contenir exactement un <script> et un <style>")
    if re.search(r"<script[^>]+src=|<link[^>]+href=|\son[a-z]+\s*=|\sstyle\s*=|<img|<iframe|https?://(?!127\.0\.0\.1)", html):
        sys.exit("ui/index.html contient une ressource externe, un attribut onxxx= ou style= : interdit par la CSP")
    if "%%SORIQ_TOKEN%%" not in html:
        sys.exit("marqueur %%SORIQ_TOKEN%% absent")
    def h(x): return "'sha256-" + base64.b64encode(hashlib.sha256(x.encode("utf-8")).digest()).decode() + "'"
    return "default-src 'none'; script-src %s; style-src %s; img-src data:; connect-src 'self'; base-uri 'none'; form-action 'none'; frame-ancestors 'none'" % (h(scripts[0]), h(styles[0]))

pages = [("", fr), ("En", gen.stdout)]
csps = [check(p) for _, p in pages]
delim = "SORIQUI"
assert all((")" + delim + '"') not in p for _, p in pages)
out = "// GÉNÉRÉ par tools/embed_ui.py à partir de ui/index.html et ui/en.json : ne pas modifier à la main.\n#pragma once\nnamespace soriq::ui {\n"
for (suffix, html), csp in zip(pages, csps):
    out += "static const char* const kHtml%s = R\"%s(%s)%s\";\nstatic const char* const kCsp%s = \"%s\";\n" % (suffix, delim, html, delim, suffix, csp)
out += "}  // namespace soriq::ui\n"
(root / "core" / "ui_page.hpp").write_text(out, encoding="utf-8")
print("core/ui_page.hpp écrit (%d octets), français et anglais." % len(out))
