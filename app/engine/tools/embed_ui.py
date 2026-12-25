#!/usr/bin/env python3
"""Intègre ui/index.html dans core/ui_page.hpp (une chaîne C++) et calcule la politique CSP avec les empreintes SHA-256
du <script> et du <style> : le navigateur n'exécute que CE script, rien d'autre (pas de script injecté, pas d'attribut onclick).
Usage : python3 tools/embed_ui.py   (depuis code/engine ; à relancer après chaque modification de ui/index.html)"""
import base64, hashlib, re, sys, pathlib
root = pathlib.Path(__file__).resolve().parent.parent
html = (root / "ui" / "index.html").read_text(encoding="utf-8")
scripts = re.findall(r"<script>(.*?)</script>", html, re.S)
styles = re.findall(r"<style>(.*?)</style>", html, re.S)
if len(scripts) != 1 or len(styles) != 1:
    sys.exit("ui/index.html doit contenir exactement un <script> et un <style>")
if re.search(r"<script[^>]+src=|<link[^>]+href=|\son[a-z]+\s*=|\sstyle\s*=|<img|<iframe|https?://(?!127\.0\.0\.1)", html):
    sys.exit("ui/index.html contient une ressource externe, un attribut onxxx= ou style= : interdit par la CSP")
if "%%SORIQ_TOKEN%%" not in html:
    sys.exit("marqueur %%SORIQ_TOKEN%% absent")
def h(x): return "'sha256-" + base64.b64encode(hashlib.sha256(x.encode("utf-8")).digest()).decode() + "'"
csp = "default-src 'none'; script-src %s; style-src %s; img-src data:; connect-src 'self'; base-uri 'none'; form-action 'none'; frame-ancestors 'none'" % (h(scripts[0]), h(styles[0]))
delim = "SORIQUI"
assert (")" + delim + '"') not in html
out = ("// GÉNÉRÉ par tools/embed_ui.py à partir de ui/index.html : ne pas modifier à la main.\n#pragma once\nnamespace soriq::ui {\n"
       "static const char* const kHtml = R\"%s(%s)%s\";\nstatic const char* const kCsp = \"%s\";\n}  // namespace soriq::ui\n" % (delim, html, delim, csp))
(root / "core" / "ui_page.hpp").write_text(out, encoding="utf-8")
print("core/ui_page.hpp écrit (%d octets). CSP : %s" % (len(out), csp))
