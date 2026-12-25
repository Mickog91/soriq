// Fabrique la version anglaise de ui/index.html à partir du français et de ui/en.json (lancé par embed_ui.py).
// Il s'arrête et liste les textes sans traduction. Usage : node tools/ui_en.js [sortie.html]  (sans argument : sortie standard)
'use strict';
const fs = require('fs'), path = require('path'), acorn = require('acorn');
const ui = path.join(__dirname, '..', 'ui');
const html = fs.readFileSync(path.join(ui, 'index.html'), 'utf8');
const d = JSON.parse(fs.readFileSync(path.join(ui, 'en.json'), 'utf8'));
const errors = [];
const has = (o, k) => Object.prototype.hasOwnProperty.call(o, k);
// un texte « français » : accents, guillemets, ou mots courants ; à traduire ou à déclarer dans « keep »
const FRENCH = /[À-ÖØ-öø-ÿ«»]|(^|[\s(’'])(le|la|les|un|une|des|du|ton|ta|tes|est|pas|pour|dans|avec|sur|ou|et|de|aucun|aucune|casque|micro|voix|bruit|reglage|choix)([\s,.:;)]|$)/i;
const keep = new Set(d.keep || []);

const parts = html.match(/^([\s\S]*?<script>)([\s\S]*?)(<\/script>[\s\S]*)$/);
if (!parts) throw new Error('<script> introuvable');
let [, head, js, tail] = parts;
for (const [fr, en] of d.code) {
  if (!js.includes(fr)) errors.push('code absent : ' + fr);
  js = js.split(fr).join(en);
}
const lits = [];
(function walk(n) {
  if (!n || typeof n.type !== 'string') return;
  if (n.type === 'Literal' && typeof n.value === 'string') lits.push(n);
  for (const k in n) { const v = n[k]; if (Array.isArray(v)) v.forEach(walk); else if (v && typeof v.type === 'string') walk(v); }
})(acorn.parse(js, { ecmaVersion: 2022 }));
const quote = (s) => "'" + s.replace(/\\/g, '\\\\').replace(/'/g, "\\'").replace(/\n/g, '\\n') + "'";
const used = new Set();
let out = '', last = 0;
for (const n of lits.sort((a, b) => a.start - b.start)) {
  if (has(d.js, n.value)) { out += js.slice(last, n.start) + quote(d.js[n.value]); last = n.end; used.add(n.value); }
  else if (FRENCH.test(n.value) && !keep.has(n.value)) errors.push('sans traduction (script) : ' + JSON.stringify(n.value));
}
js = out + js.slice(last);

function page(chunk) {
  const tr = (s) => {
    const t = s.trim();
    if (!/[A-Za-zÀ-ÿ]{2}/.test(t) || keep.has(t)) return s;
    const en = has(d.html, t) ? d.html[t] : has(d.js, t) ? d.js[t] : null;
    if (en === null) { errors.push('sans traduction (page) : ' + JSON.stringify(t)); return s; }
    return s.replace(t, () => en);
  };
  return chunk
    .replace(/>([^<>]+)</g, (m, t) => '>' + tr(t) + '<')
    .replace(/(aria-label|title|placeholder)="([^"]*)"/g, (m, a, v) => a + '="' + tr(v).replace(/"/g, '&quot;') + '"');
}
const cut = head.indexOf('<body>');
const top = head.slice(0, cut).replace('<html lang="fr">', '<html lang="en">').replace(/<title>([^<]*)<\/title>/, (m, t) => '<title>' + (d.html[t] || t) + '</title>');
const body = head.slice(cut).replace(/<svg[\s\S]*?<\/svg>|[\s\S]+?(?=<svg|$)/g, (m) => (m.startsWith('<svg') ? m : page(m)));
if (errors.length) { console.error([...new Set(errors)].join('\n')); process.exit(1); }
const en = top + body + js + tail;
if (process.argv[2]) fs.writeFileSync(process.argv[2], en); else process.stdout.write(en);
