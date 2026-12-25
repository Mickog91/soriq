// Assemble les deux paquets à partir de src/ : node build.mjs [dossier-de-sortie]
//   <out>/elgato/com.micko.soriq.sdPlugin     (Elgato Stream Deck 6.4+, SDK v2, Node 20)
//   <out>/mirabox/com.micko.soriq.sdPlugin    (Mirabox Stream Dock 3.10+, même protocole)
// puis les zippe si `zip` existe : Soriq-StreamDeck.streamDeckPlugin et Soriq-StreamDock-Mirabox.zip.
import fs from 'node:fs';
import path from 'node:path';
import { execFileSync } from 'node:child_process';
import { fileURLToPath } from 'node:url';
import { ACTIONS, PLUGIN_UUID } from './src/actions.mjs';

const here = path.dirname(fileURLToPath(import.meta.url));
const out = path.resolve(process.argv[2] || path.join(here, 'dist'));
const VERSION = '1.0.0.0';
const rm = (p) => fs.rmSync(p, { recursive: true, force: true });
const mk = (p) => fs.mkdirSync(p, { recursive: true });
const wr = (p, s) => { mk(path.dirname(p)); fs.writeFileSync(p, s); };
const esc = (s) => String(s).replace(/[&<>"]/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' }[c]));

// pictogrammes blancs 20×20 (liste des actions de Stream Deck) : un tracé par touche
const GLYPH = {
  fader: 'M6 3v14M14 3v14M3 12h6M11 7h6', mute: 'M3 12V9a7 7 0 0 1 14 0v3M2 11h3v6H2zM15 11h3v6h-3zM3 3l14 14',
  step: 'M10 4v12M4 10h12', fx: 'M10 3l1.6 4.4L16 9l-4.4 1.6L10 15l-1.6-4.4L4 9l4.4-1.6z', voicepre: 'M3 10h2M7 6v8M11 3v14M15 7v6M18 10h-1',
  teq: 'M4 3v14M10 3v14M16 3v14M2 12h4M8 6h4M14 13h4', pad: 'M3 3h6v6H3zM11 3h6v6h-6zM3 11h6v6H3zM11 11h6v6h-6z', stopall: 'M5 5h10v10H5z',
  restart: 'M16 10a6 6 0 1 1-2-4.5M16 3v4h-4', restartaudio: 'M3 8h3l5-4v12l-5-4H3zM14 7a4 4 0 0 1 0 6',
};
const glyph = (t, size = 20) => `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 20 20" width="${size}" height="${size}" fill="none" stroke="#FFFFFF" stroke-width="1.6" stroke-linecap="round" stroke-linejoin="round"><path d="${GLYPH[t] || GLYPH.fader}"/></svg>`;

function manifest(kind) {
  const mirabox = kind === 'mirabox';
  return {
    ...(mirabox ? {} : { $schema: 'https://schemas.elgato.com/streamdeck/plugins/manifest.json' }),
    SDKVersion: mirabox ? 1 : 2,
    Name: 'Soriq', Version: VERSION, Author: 'MickoG.',
    Description: 'Pilote la console de mixage Soriq : volume casque et stream séparés, coupures, effets de voix, soundboard, redémarrage de l’audio.',
    Icon: 'imgs/plugin', Category: 'Soriq', CategoryIcon: 'imgs/category', URL: 'https://github.com/Mickog91/soriq',
    CodePath: mirabox ? 'plugin/index.js' : 'bin/plugin.js',
    ...(mirabox ? { CodePathWin: 'plugin/index.js' } : {}),
    Nodejs: { Version: '20' },
    Software: { MinimumVersion: mirabox ? '3.10.188.226' : '6.4' },
    OS: [{ Platform: 'windows', MinimumVersion: mirabox ? '7' : '10' }],
    UUID: PLUGIN_UUID,
    Actions: ACTIONS.map((a) => ({
      UUID: `${PLUGIN_UUID}.${a.type}`, Name: a.name, Tooltip: a.tooltip, Icon: `imgs/actions/${a.type}`,
      PropertyInspectorPath: `ui/${a.type}.html`, Controllers: a.controllers, SupportedInMultiActions: false,
      States: [{ Image: `imgs/states/${a.type}`, TitleAlignment: 'bottom', FontSize: 11, FontStyle: 'Bold' }],
      ...(a.controllers.includes('Encoder') ? { Encoder: { layout: '$A1', Icon: `imgs/states/${a.type}`, TriggerDescription: { Push: 'Couper / remettre', Rotate: 'Volume' } } } : {}),
    })),
  };
}

function piHtml(a) {
  const rows = a.fields.map((f) => `<div class="r"><label for="${f.id}">${esc(f.label)}</label>${f.options
    ? `<select id="${f.id}" data-f="${f.id}">${f.options.map(([v, t]) => `<option value="${esc(v)}">${esc(t)}</option>`).join('')}</select>`
    : `<input id="${f.id}" data-f="${f.id}" type="number" min="0.5" max="12" step="0.5" value="${f.def}">`}</div>`).join('');
  const pick = a.ask === 'pads' && a.type === 'pad' ? '<div class="r"><label for="pad">Pad (son)</label><select id="pad"><option value="0">Pad 0</option></select></div>'
    : a.ask === 'sources' ? '<div class="r"><label for="source">Source</label><select id="source"><option value="0">Source 0</option></select></div>' : '';
  return `<!DOCTYPE html><html lang="fr"><head><meta charset="utf-8"><title>Soriq</title><link rel="stylesheet" href="pi.css"></head><body>
${pick}${rows}${a.note ? `<p class="n">${esc(a.note)}</p>` : ''}
<details><summary>Moteur</summary>
<div class="r"><label for="engineDir">Dossier</label><input id="engineDir" data-f="engineDir" type="text" placeholder="vide = Bureau ou Téléchargements"></div>
<div class="r"><label for="port">Port</label><input id="port" data-f="port" type="text" value="17900" inputmode="numeric"></div>
<div class="r"><label>&nbsp;</label><button type="button" id="refresh">Actualiser</button></div></details>
<p id="hint" class="n" role="status"></p>
<script>var ASK=${JSON.stringify(a.ask)};var ONLY_TEQ=${!!a.onlyTeq};</script><script src="pi.js"></script></body></html>`;
}
const PI_CSS = `body{margin:0;padding:8px 12px;background:#2d2d2d;color:#d8d8d8;font:13px/1.4 "Segoe UI",system-ui,sans-serif}
.r{display:flex;align-items:center;gap:8px;margin:8px 0}.r label{flex:0 0 96px;color:#a8a8a8}
select,input[type=text],input[type=number],button{flex:1;min-width:0;box-sizing:border-box;height:28px;background:#1e1e1e;color:#eee;border:1px solid #555;border-radius:4px;padding:0 8px;font:inherit}
button{flex:0 0 auto;cursor:pointer}button:hover{border-color:#21E6D1}summary{cursor:pointer;color:#a8a8a8;margin-top:12px}.n{color:#a8a8a8;margin:10px 0 0;font-size:12px}`;

function pngFromSvg(src, dst, size) { execFileSync('python3', ['-c', `
from PIL import Image
im=Image.open(r'''${src}''').convert('RGBA').resize((${size},${size}),Image.LANCZOS); im.save(r'''${dst}''')`]); }

function assemble(kind) {
  const root = path.join(out, kind, `${PLUGIN_UUID}.sdPlugin`); rm(path.join(out, kind)); mk(root);
  wr(path.join(root, 'manifest.json'), JSON.stringify(manifest(kind), null, 2) + '\n');
  wr(path.join(root, 'package.json'), JSON.stringify({ name: PLUGIN_UUID, version: '1.0.0', private: true, type: 'module', dependencies: { ws: '8.23.4' } }, null, 2) + '\n');
  const code = path.join(root, kind === 'mirabox' ? 'plugin' : 'bin'), entry = kind === 'mirabox' ? 'index.js' : 'plugin.js';
  for (const f of ['controller.js', 'fader-logic.js', 'icons.js', 'soriq-client.js', 'sd-adapter.js', 'actions.mjs']) { mk(code); fs.copyFileSync(path.join(here, 'src', f), path.join(code, f)); }
  fs.copyFileSync(path.join(here, 'src', 'plugin.js'), path.join(code, entry));
  fs.cpSync(path.join(here, 'node_modules', 'ws'), path.join(root, 'node_modules', 'ws'), { recursive: true });
  // panneaux de réglage
  wr(path.join(root, 'ui', 'pi.css'), PI_CSS); fs.copyFileSync(path.join(here, 'src', 'pi.js'), path.join(root, 'ui', 'pi.js'));
  for (const a of ACTIONS) { wr(path.join(root, 'ui', `${a.type}.html`), piHtml(a)); wr(path.join(root, 'imgs', 'actions', `${a.type}.svg`), glyph(a.type)); wr(path.join(root, 'imgs', 'actions', `${a.type}@2x.svg`), glyph(a.type, 40)); }
  wr(path.join(root, 'imgs', 'category.svg'), glyph('fader', 28));
  const logo = path.join(here, 'assets', 'logo.png');
  for (const [n, s] of [['plugin', 256], ['plugin@2x', 512]]) pngFromSvg(logo, path.join(root, 'imgs', `${n}.png`), s);
  for (const a of ACTIONS) { mk(path.join(root, 'imgs', 'states')); fs.copyFileSync(path.join(here, 'assets', 'states', `${a.type}.svg`), path.join(root, 'imgs', 'states', `${a.type}.svg`)); }
  return root;
}

rm(out); mk(out);
const roots = ['elgato', 'mirabox'].map((k) => assemble(k));
if (fs.existsSync(path.join(here, 'LISEZ-MOI.md'))) for (const k of ['elgato', 'mirabox']) fs.copyFileSync(path.join(here, 'LISEZ-MOI.md'), path.join(out, k, 'LISEZ-MOI.md'));
try {
  execFileSync('sh', ['-c', `cd '${path.join(out, 'elgato')}' && zip -qr '${path.join(out, 'Soriq-StreamDeck.streamDeckPlugin')}' ${PLUGIN_UUID}.sdPlugin && cd '${path.join(out, 'mirabox')}' && zip -qr '${path.join(out, 'Soriq-StreamDock-Mirabox.zip')}' ${PLUGIN_UUID}.sdPlugin LISEZ-MOI.md 2>/dev/null || true`]);
} catch (e) { console.warn('zip indisponible :', e.message); }
console.log('paquets :', roots.map((r) => path.relative(out, r)).join(', '));
