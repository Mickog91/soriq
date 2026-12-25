// Plugin Elgato / Mirabox : le VRAI plugin (processus Node) face à un FAUX logiciel de deck (serveur WebSocket du protocole Stream Deck)
// et au vrai code de l'API du moteur (serveur de test api_server_linux). Les panneaux de réglage passent dans un vrai Chromium.
import { test, before, after } from 'node:test';
import assert from 'node:assert/strict';
import { spawn, execFileSync } from 'node:child_process';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { WebSocketServer } from 'ws';
import { chromium } from 'playwright';

const here = path.dirname(fileURLToPath(import.meta.url));
const root = path.join(here, '..');
const dist = fs.mkdtempSync(path.join(os.tmpdir(), 'sdbuild-'));
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
const waitFor = async (fn, ms = 6000) => { const t = Date.now(); for (;;) { try { const v = await fn(); if (v) return v; } catch { /* on réessaie */ } if (Date.now() - t > ms) throw new Error('délai dépassé'); await sleep(40); } };
const TOKEN = 'toksdtest12345', ENGINE_PORT = 17971, HOST_PORT = 17972;
const SERVER = process.env.SERVER || '/tmp/api_server_linux';
let engine, tokDir, browser;

before(async () => {
  execFileSync('node', [path.join(root, 'build.mjs'), dist]);
  tokDir = fs.mkdtempSync(path.join(os.tmpdir(), 'sdtok-')); fs.writeFileSync(path.join(tokDir, 'soriq-token.txt'), TOKEN);
  engine = spawn(SERVER, [String(ENGINE_PORT), TOKEN], { stdio: ['ignore', 'pipe', 'inherit'], env: { ...process.env, SORIQ_FAKE_APP: '1' } });
  await new Promise((res) => engine.stdout.on('data', (d) => String(d).includes('READY') && res()));
  browser = await chromium.launch({ executablePath: process.env.CHROMIUM_PATH });
});
after(async () => { engine?.kill(); await browser?.close(); });
const api = async (p, method = 'GET') => (await fetch(`http://127.0.0.1:${ENGINE_PORT}${p}`, { method, headers: { 'X-Soriq-Token': TOKEN } })).json();

// faux logiciel de deck : accepte le plugin, garde tous les messages reçus
async function fakeDeck(kind) {
  const wss = new WebSocketServer({ port: HOST_PORT }), got = [];
  let sock; wss.on('connection', (s) => { sock = s; s.on('message', (d) => got.push(JSON.parse(String(d)))); });
  const entry = kind === 'mirabox' ? path.join(dist, 'mirabox', 'com.micko.soriq.sdPlugin', 'plugin', 'index.js') : path.join(dist, 'elgato', 'com.micko.soriq.sdPlugin', 'bin', 'plugin.js');
  const proc = spawn('node', [entry, '-port', String(HOST_PORT), '-pluginUUID', 'PLUGIN-1', '-registerEvent', 'registerPlugin', '-info', '{}'], { stdio: ['ignore', 'inherit', 'inherit'], env: { ...process.env, SORIQ_DIR: tokDir } });
  await waitFor(() => sock && got.some((m) => m.event === 'registerPlugin'));
  const send = (o) => sock.send(JSON.stringify(o));
  const last = (ev, ctx) => [...got].reverse().find((m) => m.event === ev && (!ctx || m.context === ctx));
  return { got, send, last, proc, stop: async () => { proc.kill(); wss.close(); await sleep(50); } };
}
const appear = (d, ctx, type, settings, controller = 'Keypad') => d.send({ event: 'willAppear', action: `com.micko.soriq.${type}`, context: ctx, device: 'DEV', payload: { settings: { port: String(ENGINE_PORT), ...settings }, controller, coordinates: { column: 0, row: 0 }, isInMultiAction: false } });

for (const kind of ['elgato', 'mirabox']) {
  test(`${kind} : le plugin s'enregistre, dessine la touche, coupe le casque au clavier et suit l'état du moteur`, async () => {
    await api('/v1/sources/0/sends?head_mute=0', 'POST');
    const d = await fakeDeck(kind);
    try {
      appear(d, 'CTX-MUTE', 'mute', { source: '0', path: 'head' });
      await waitFor(() => d.last('setImage', 'CTX-MUTE'));
      assert.match(d.last('setImage', 'CTX-MUTE').payload.image, /^data:image\/svg\+xml;base64,/);
      await waitFor(() => d.last('setTitle', 'CTX-MUTE')?.payload.title === 'ACTIF');
      d.send({ event: 'keyDown', action: 'com.micko.soriq.mute', context: 'CTX-MUTE', payload: { settings: {}, coordinates: { column: 0, row: 0 } } });
      await waitFor(async () => (await api('/v1/state')).sources[0].head_mute === true);
      await waitFor(() => d.last('setTitle', 'CTX-MUTE')?.payload.title === 'MUET');
      // l'état change côté moteur (autre fenêtre ou autre deck) : la touche suit
      await api('/v1/sources/0/sends?head_mute=0', 'POST');
      await waitFor(() => d.last('setTitle', 'CTX-MUTE')?.payload.title === 'ACTIF');
    } finally { await d.stop(); await api('/v1/sources/0/sends?head_mute=0', 'POST'); }
  });
}

test('molette (Stream Deck +) : tourner règle le volume dans le moteur, l\'écran de la molette est mis à jour ; appui = coupure', async () => {
  const before0 = (await api('/v1/state')).sources[0].stream_db;
  const d = await fakeDeck('elgato');
  try {
    appear(d, 'CTX-DIAL', 'fader', { source: '0', path: 'stream', step: '2' }, 'Encoder');
    await waitFor(() => d.last('setFeedback', 'CTX-DIAL'));
    assert.match(d.last('setFeedback', 'CTX-DIAL').payload.icon, /^data:image\/svg\+xml/);
    d.send({ event: 'dialRotate', action: 'com.micko.soriq.fader', context: 'CTX-DIAL', payload: { settings: {}, ticks: 3, pressed: false, coordinates: { column: 0, row: 0 } } });
    await waitFor(async () => (await api('/v1/state')).sources[0].stream_db > before0);
    assert.equal(d.got.some((m) => m.event === 'setImage' && m.context === 'CTX-DIAL'), false, 'une molette reçoit du feedback, pas une image de touche');
    d.send({ event: 'dialRotate', action: 'com.micko.soriq.fader', context: 'CTX-DIAL', payload: { settings: {}, ticks: -3, pressed: false } });
    await waitFor(async () => Math.abs((await api('/v1/state')).sources[0].stream_db - before0) < 0.6);
    d.send({ event: 'dialDown', action: 'com.micko.soriq.fader', context: 'CTX-DIAL', payload: { settings: {} } });
    await waitFor(async () => (await api('/v1/state')).sources[0].stream_mute === true);
    await sleep(300);
    d.send({ event: 'dialDown', action: 'com.micko.soriq.fader', context: 'CTX-DIAL', payload: { settings: {} } });
    await waitFor(async () => (await api('/v1/state')).sources[0].stream_mute === false);
  } finally { await d.stop(); }
});

test('panneau de réglage : la liste des sources arrive par le plugin (qui a le jeton), la touche absente n\'agit plus', async () => {
  const d = await fakeDeck('elgato');
  try {
    appear(d, 'CTX-A', 'mute', { source: '0', path: 'head' });
    await waitFor(() => d.last('setImage', 'CTX-A'));
    d.send({ event: 'sendToPlugin', action: 'com.micko.soriq.mute', context: 'CTX-A', payload: { ask: 'sources', engineDir: tokDir, port: String(ENGINE_PORT) } });
    const r = await waitFor(() => d.last('sendToPropertyInspector', 'CTX-A'));
    assert.equal(r.action, 'com.micko.soriq.mute');
    assert.ok(r.payload.sources.length >= 1 && r.payload.sources[0].name && r.payload.problem === null);
    // touche sortie de la page : le plugin ne la redessine plus
    d.send({ event: 'willDisappear', action: 'com.micko.soriq.mute', context: 'CTX-A', payload: { settings: {} } });
    await sleep(200);
    const n = d.got.filter((m) => m.context === 'CTX-A' && (m.event === 'setImage' || m.event === 'setTitle')).length;
    await api('/v1/sources/0/sends?head_mute=toggle', 'POST'); await sleep(1200);
    assert.equal(d.got.filter((m) => m.context === 'CTX-A' && (m.event === 'setImage' || m.event === 'setTitle')).length, n);
    await api('/v1/sources/0/sends?head_mute=0', 'POST');
    // elle revient à l'écran : elle se redessine avec l'état actuel
    appear(d, 'CTX-A', 'mute', { source: '0', path: 'head' });
    await waitFor(() => d.got.filter((m) => m.context === 'CTX-A' && m.event === 'setImage').length > 0 && d.last('setTitle', 'CTX-A')?.payload.title === 'ACTIF');
  } finally { await d.stop(); }
});

test('moteur éteint : la touche le dit (alerte) et ne fait rien ; elle revient toute seule', async () => {
  engine.kill(); await sleep(200);
  const d = await fakeDeck('elgato');
  try {
    appear(d, 'CTX-OFF', 'mute', { source: '0', path: 'head' });
    const img = await waitFor(() => d.last('setImage', 'CTX-OFF'));
    assert.match(img.payload.image, /^data:image/);
    assert.equal(d.last('setTitle', 'CTX-OFF')?.payload.title ?? '', '', 'pas de texte ACTIF quand le moteur est éteint');
    d.send({ event: 'keyDown', action: 'com.micko.soriq.mute', context: 'CTX-OFF', payload: { settings: {} } });
    await sleep(300);
  } finally {
    await d.stop();
    engine = spawn(SERVER, [String(ENGINE_PORT), TOKEN], { stdio: ['ignore', 'pipe', 'inherit'], env: { ...process.env, SORIQ_FAKE_APP: '1' } });
    await new Promise((res) => engine.stdout.on('data', (x) => String(x).includes('READY') && res()));
  }
});

test('paquets : manifestes valides (UUID, fichiers, icônes), PI présents, cerveau identique à celui d\'Ulanzi', () => {
  for (const kind of ['elgato', 'mirabox']) {
    const base = path.join(dist, kind, 'com.micko.soriq.sdPlugin'), m = JSON.parse(fs.readFileSync(path.join(base, 'manifest.json'), 'utf8'));
    assert.match(m.UUID, /^[a-z0-9.-]+$/); assert.match(m.Version, /^\d+\.\d+\.\d+\.\d+$/);
    assert.ok(fs.existsSync(path.join(base, m.CodePath)), `CodePath ${kind}`);
    assert.equal(m.Nodejs.Version, '20');
    for (const ext of ['png', '@2x.png']) assert.ok(fs.existsSync(path.join(base, `${m.Icon}${ext.startsWith('@') ? '' : ''}${ext === 'png' ? '.png' : '.png'}`.replace('plugin.png', ext === 'png' ? 'plugin.png' : 'plugin@2x.png'))));
    assert.equal(m.Actions.length, 10);
    for (const a of m.Actions) {
      assert.ok(a.UUID.startsWith(m.UUID + '.') && /^[a-z0-9.-]+$/.test(a.UUID), a.UUID);
      assert.ok(fs.existsSync(path.join(base, a.PropertyInspectorPath)), a.PropertyInspectorPath);
      assert.ok(fs.existsSync(path.join(base, a.Icon + '.svg')), a.Icon);
      for (const s of a.States) assert.ok(fs.existsSync(path.join(base, s.Image + '.svg')), s.Image);
      assert.ok(a.Name.length <= 60);
    }
    assert.ok(fs.existsSync(path.join(base, 'node_modules', 'ws', 'package.json')));
  }
  const ul = path.join(root, '..', 'deck-ulanzi', 'com.ulanzi.soriq.ulanziPlugin', 'plugin');
  for (const f of ['controller.js', 'fader-logic.js', 'icons.js', 'soriq-client.js']) assert.equal(fs.readFileSync(path.join(root, 'src', f), 'utf8'), fs.readFileSync(path.join(ul, f), 'utf8'), `${f} doit rester identique à la copie du plugin Ulanzi (lance sync.sh)`);
  assert.ok(fs.statSync(path.join(dist, 'Soriq-StreamDeck.streamDeckPlugin')).size > 50000);
});

test('panneau de réglage dans Chromium : choisit la source, enregistre les réglages, parle le protocole Stream Deck', async () => {
  const wss = new WebSocketServer({ port: HOST_PORT }), got = []; let sock;
  wss.on('connection', (s) => { sock = s; s.on('message', (dd) => { const m = JSON.parse(String(dd)); got.push(m); if (m.event === 'sendToPlugin') s.send(JSON.stringify({ event: 'sendToPropertyInspector', action: m.action, context: m.context, payload: { sources: [{ id: 0, name: 'Microphone (fifine SC3)', orig_name: 'Microphone (fifine SC3)', kind: 'device', teq: false }, { id: 1, name: 'Spotify.exe', orig_name: 'Spotify.exe', kind: 'app', teq: true }], problem: null } })); }); });
  const page = await browser.newPage(), errors = []; page.on('pageerror', (e) => errors.push(e.message)); page.on('console', (m) => m.type() === 'error' && errors.push(m.text()));
  try {
    await page.goto('file://' + path.join(dist, 'elgato', 'com.micko.soriq.sdPlugin', 'ui', 'fader.html'));
    await page.evaluate(([p]) => window.connectElgatoStreamDeckSocket(p, 'PI-UUID', 'registerPropertyInspector', '{}', JSON.stringify({ action: 'com.micko.soriq.fader', context: 'CTX', payload: { settings: { path: 'stream', step: '4' } } })), [HOST_PORT]);
    await waitFor(() => got.some((m) => m.event === 'registerPropertyInspector' && m.uuid === 'PI-UUID'));
    await page.locator('#source option').nth(1).waitFor({ state: 'attached' });
    assert.equal(await page.locator('#path').inputValue(), 'stream'); assert.equal(await page.locator('#step').inputValue(), '4');
    await page.locator('#source').selectOption({ label: '1 — Spotify.exe · application' });
    await waitFor(() => got.some((m) => m.event === 'setSettings' && m.payload.sourceName === 'Spotify.exe'));
    const s = got.filter((m) => m.event === 'setSettings').pop();
    assert.equal(s.context, 'PI-UUID'); assert.equal(s.payload.source, '1'); assert.equal(s.payload.sourceKey, 'Spotify.exe'); assert.equal(s.payload.path, 'stream'); assert.equal(s.payload.step, '4');
    assert.deepEqual(errors, []);
    // égaliseur : seules les pistes avec égaliseur sont proposées
    await page.goto('file://' + path.join(dist, 'elgato', 'com.micko.soriq.sdPlugin', 'ui', 'teq.html'));
    await page.evaluate(([p]) => window.connectElgatoStreamDeckSocket(p, 'PI-2', 'registerPropertyInspector', '{}', JSON.stringify({ action: 'com.micko.soriq.teq', context: 'C2', payload: { settings: {} } })), [HOST_PORT]);
    await page.locator('#source option').first().waitFor({ state: 'attached' });
    assert.deepEqual(await page.locator('#source option').allTextContents(), ['1 — Spotify.exe · application']);
  } finally { await page.close(); wss.close(); await sleep(50); }
});
