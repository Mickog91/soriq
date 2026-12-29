#!/usr/bin/env python3
"""Intègre ui/index.html dans core/ui_page.hpp (une chaîne C++) et calcule la politique CSP avec les empreintes SHA-256
du <script> et du <style> : le navigateur n'exécute que CE script, rien d'autre (pas de script injecté, pas d'attribut onclick).
Usage : python3 tools/embed_ui.py   (depuis code/engine ; à relancer après chaque modification de ui/index.html)"""
import base64, hashlib, json, re, subprocess, sys, pathlib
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
    return "default-src 'none'; script-src %s; style-src %s; img-src data:; connect-src 'self' https://api.github.com; base-uri 'none'; form-action 'none'; frame-ancestors 'none'" % (h(scripts[0]), h(styles[0]))

# notes de version (app/notes.json) : la version de l'installeur doit avoir son entrée, sinon on s'arrête
app = root.parent
notes = json.loads((app / "notes.json").read_text(encoding="utf-8"))["versions"]
ver = re.search(r'!define VERSION "([^"]+)"', (app / "installer" / "soriq.nsi").read_text(encoding="utf-8")).group(1)
if notes[0]["v"] != ver:
    sys.exit("app/notes.json : ajoute en haut une entrée pour la version %s (la première entrée est %s)" % (ver, notes[0]["v"]))
if 'kSoriqVersion = "%s";' % ver not in (root / "win" / "soriq_engine.cpp").read_text(encoding="utf-8"):
    sys.exit("win/soriq_engine.cpp n'annonce pas la version %s" % ver)

def with_notes(html, lang):
    data = [{"v": n["v"], "items": [{"type": i["type"], "title": i[lang][0], "text": i[lang][1]} for i in n["items"]]} for n in notes]
    mark = "/*@NOTES@*/[]"
    if html.count(mark) != 1:
        sys.exit("marqueur des notes absent de ui/index.html")
    return html.replace(mark, json.dumps(data, ensure_ascii=False).replace("</", "<\\/"))

# la partie « Nouveautés » du texte de la release : l'application la relit pour annoncer la mise à jour
rel = app / "installer" / "notes-release.md"
text = rel.read_text(encoding="utf-8")
def section(lang, title, sep):
    tags = {"fr": {"new": "Nouveau", "better": "Amélioration", "fix": "Correctif"}, "en": {"new": "New", "better": "Improved", "fix": "Fixed"}}[lang]
    return "## %s\n" % title + "".join("- **%s · %s**%s %s\n" % (tags[i["type"]], i[lang][0], sep, i[lang][1]) for i in notes[0]["items"])
block = "<!-- notes:debut (généré depuis app/notes.json) -->\n" + section("fr", "Nouveautés", " :") + "\n" + section("en", "What’s new", ":") + "<!-- notes:fin -->"
text, found = re.subn(r"<!-- notes:debut.*?<!-- notes:fin -->", lambda m: block, text, flags=re.S)
if not found:
    sys.exit("installer/notes-release.md : repères notes:debut / notes:fin absents")
rel.write_text(text, encoding="utf-8")

pages = [("", with_notes(fr, "fr")), ("En", with_notes(gen.stdout, "en"))]
csps = [check(p) for _, p in pages]
delim = "SORIQUI"
assert all((")" + delim + '"') not in p for _, p in pages)
out = "// GÉNÉRÉ par tools/embed_ui.py à partir de ui/index.html et ui/en.json : ne pas modifier à la main.\n#pragma once\nnamespace soriq::ui {\n"
for (suffix, html), csp in zip(pages, csps):
    out += "static const char* const kHtml%s = R\"%s(%s)%s\";\nstatic const char* const kCsp%s = \"%s\";\n" % (suffix, delim, html, delim, suffix, csp)
out += "}  // namespace soriq::ui\n"
(root / "core" / "ui_page.hpp").write_text(out, encoding="utf-8")
print("core/ui_page.hpp écrit (%d octets), français et anglais." % len(out))
