// Test des panneaux de réglage du plugin Soriq dans un vrai navigateur (Chromium), face à un faux « Ulanzi Studio ».
// Lancer (depuis app/deck-ulanzi, avec playwright installé ; CHROMIUM_PATH facultatif) : node --test soriq-pi.e2e.test.mjs
import test from 'node:test';
import assert from 'node:assert/strict';
import { chromium } from 'playwright';
import { WebSocketServer } from './com.ulanzi.soriq.ulanziPlugin/node_modules/ws/wrapper.mjs';
import { fileURLToPath } from 'node:url';

const PLUG = fileURLToPath(new URL('./com.ulanzi.soriq.ulanziPlugin', import.meta.url));
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
const waitFor = async (fn, ms = 4000) => { const t0 = Date.now(); for (;;) { const v = await fn(); if (v) return v; if (Date.now() - t0 > ms) throw new Error('délai dépassé'); await sleep(25); } };

async function openPI(type, savedParam) {
  const port = 20000 + Math.floor(Math.random() * 900);
  const wss = new WebSocketServer({ host: '127.0.0.1', port });
  const got = []; let sock = null;
  wss.on('connection', (ws) => { sock = ws; ws.on('message', (d) => got.push(JSON.parse(String(d)))); });
  const browser = await chromium.launch({ executablePath: process.env.CHROMIUM_PATH, args: ['--allow-file-access-from-files'] });
  const page = await browser.newPage();
  const errors = []; page.on('pageerror', (e) => errors.push(e.message)); page.on('console', (m) => { if (m.type() === 'error') errors.push(m.text()); });
  const uuid = 'com.ulanzi.ulanzistudio.soriq.' + type;
  await page.goto('file://' + PLUG + '/property-inspector/' + type + '/inspector.html?port=' + port + '&uuid=' + uuid + '&key=0_0&actionid=a1&address=127.0.0.1');
  await waitFor(() => got.some((m) => m.cmd === 'connected'));
  const send = (o) => sock.send(JSON.stringify(o));
  if (savedParam) send({ cmd: 'add', uuid, key: '0_0', actionid: 'a1', param: savedParam });
  return { page, got, send, errors, close: async () => { await browser.close(); wss.close(); } };
}
const SOURCES = [{ id: 0, name: 'Microphone (fifine SC3)' }, { id: 1, name: 'Bip de test 444 Hz' }];

test('inspecteur fader : demande les sources, les affiche, enregistre les choix (nom compris)', async () => {
  const pi = await openPI('fader', { source: '1', sourceName: 'Bip de test 444 Hz', path: 'stream', step: '3', engineDir: 'C:\\Soriq', port: '17901' });
  try {
    const ask = await waitFor(() => pi.got.find((m) => m.cmd === 'sendToPlugin' && m.payload?.ask === 'sources'));
    assert.equal(ask.payload.engineDir, 'C:\\Soriq');                      // le dossier enregistré est transmis au service
    pi.send({ cmd: 'sendToPropertyInspector', uuid: 'x', key: '0_0', actionid: 'a1', payload: { sources: SOURCES, problem: null } });
    await waitFor(async () => (await pi.page.locator('#source option').count()) === 2);
    assert.equal(await pi.page.locator('#source').inputValue(), '1');            // la source enregistrée est re-sélectionnée
    assert.equal(await pi.page.locator('#path').inputValue(), 'stream');
    assert.equal(await pi.page.locator('#step').inputValue(), '3');
    assert.equal(await pi.page.locator('#port').inputValue(), '17901');
    assert.match(await pi.page.locator('#hint').innerText(), /2 source/);

    await pi.page.selectOption('#source', '0'); await pi.page.selectOption('#path', 'head'); await pi.page.fill('#step', '1.5');
    const saved = await waitFor(() => [...pi.got].reverse().find((m) => m.cmd === 'paramfromplugin' && m.param?.step === '1.5'));
    assert.deepEqual([saved.param.source, saved.param.sourceName, saved.param.path], ['0', 'Microphone (fifine SC3)', 'head']);
    assert.equal(saved.actionid, 'a1');
    assert.deepEqual(pi.errors, []);
  } finally { await pi.close(); }
});

test('inspecteur : moteur éteint → message clair, la source enregistrée reste affichée « hors ligne »', async () => {
  const pi = await openPI('mute', { source: '0', sourceName: 'Microphone (fifine SC3)', path: 'head' });
  try {
    await waitFor(() => pi.got.find((m) => m.cmd === 'sendToPlugin'));
    pi.send({ cmd: 'sendToPropertyInspector', uuid: 'x', key: '0_0', actionid: 'a1', payload: { sources: [], problem: 'engine_off' } });
    await waitFor(async () => /Moteur éteint/.test(await pi.page.locator('#hint').innerText()));
    assert.match(await pi.page.locator('#source option').first().innerText(), /fifine SC3.*hors ligne/);
    assert.equal(await pi.page.locator('#step').count(), 0);                       // pas de champ « pas » sur la coupure
  } finally { await pi.close(); }
});

test('inspecteur : « Actualiser » redemande la liste ; jeton introuvable → message dédié ; sens pour la touche +/-', async () => {
  const pi = await openPI('step', null);
  try {
    await waitFor(() => pi.got.filter((m) => m.cmd === 'sendToPlugin').length >= 1);
    const n = pi.got.filter((m) => m.cmd === 'sendToPlugin').length;
    await pi.page.click('#refresh');
    await waitFor(() => pi.got.filter((m) => m.cmd === 'sendToPlugin').length > n);
    pi.send({ cmd: 'sendToPropertyInspector', uuid: 'x', key: '0_0', actionid: 'a1', payload: { sources: [], problem: 'no_token' } });
    await waitFor(async () => /Jeton introuvable/.test(await pi.page.locator('#hint').innerText()));
    await pi.page.selectOption('#dir', 'down');
    const saved = await waitFor(() => [...pi.got].reverse().find((m) => m.cmd === 'paramfromplugin' && m.param?.dir === 'down'));
    assert.equal(saved.param.port, '17900');                                        // valeurs par défaut posées
    assert.equal(saved.param.step, '2');
  } finally { await pi.close(); }
});

// ---------------------------------------------------------------- v0.7 : sources ajoutées + panneau Égaliseur
const SRC7 = [
  { id: 0, name: 'Microphone (fifine SC3)', orig_name: 'Microphone (fifine SC3)', kind: 'mic', teq: false },
  { id: 3, name: 'Ma musique', orig_name: 'Spotify.exe', kind: 'app', teq: true },
  { id: 4, name: 'CABLE Output (VB-Audio)', orig_name: 'CABLE Output (VB-Audio)', kind: 'device', teq: true },
  { id: 5, name: 'Discord.exe', orig_name: 'Discord.exe', kind: 'app', teq: true },
];

test('inspecteur Égaliseur : seulement les applis / périphériques, type affiché, enregistre le nom d\'origine et le réglage', async () => {
  const pi = await openPI('teq', { source: '5', sourceName: 'Discord.exe', sourceKey: 'Discord.exe', teqMode: 'voix' });
  try {
    await waitFor(() => pi.got.find((m) => m.cmd === 'sendToPlugin' && m.payload?.ask === 'sources'));
    pi.send({ cmd: 'sendToPropertyInspector', uuid: 'x', key: '0_0', actionid: 'a1', payload: { sources: SRC7, problem: null } });
    await waitFor(async () => (await pi.page.locator('#source option').count()) === 3);          // le micro n'a pas d'égaliseur de piste : absent de la liste
    const opts = await pi.page.locator('#source option').allInnerTexts();
    assert.match(opts[0], /Ma musique.*application/); assert.match(opts[1], /CABLE.*périphérique/);
    assert.equal(await pi.page.locator('#source').inputValue(), '5');                              // Discord re-sélectionné
    assert.equal(await pi.page.locator('#teqMode').inputValue(), 'voix');
    assert.match(await pi.page.locator('#hint').innerText(), /3 source/);
    await pi.page.selectOption('#source', '3'); await pi.page.selectOption('#teqMode', 'boost');
    const saved = await waitFor(() => [...pi.got].reverse().find((m) => m.cmd === 'paramfromplugin' && m.param?.teqMode === 'boost' && m.param?.source === '3'));
    assert.deepEqual([saved.param.sourceName, saved.param.sourceKey], ['Ma musique', 'Spotify.exe']);   // le nom d'origine est enregistré : un renommage ne casse plus la touche
    assert.deepEqual(pi.errors, []);
  } finally { await pi.close(); }
});

test('inspecteur : une appli renommée dans Soriq est re-sélectionnée par son nom d\'origine (fader)', async () => {
  const pi = await openPI('fader', { source: '3', sourceName: 'Spotify.exe', sourceKey: 'Spotify.exe', path: 'head', step: '2' });
  try {
    await waitFor(() => pi.got.find((m) => m.cmd === 'sendToPlugin'));
    pi.send({ cmd: 'sendToPropertyInspector', uuid: 'x', key: '0_0', actionid: 'a1', payload: { sources: SRC7, problem: null } });
    await waitFor(async () => (await pi.page.locator('#source option').count()) === 4);
    assert.equal(await pi.page.locator('#source').inputValue(), '3');
    assert.equal(await pi.page.locator('#source option:checked').innerText().then((t) => /Ma musique/.test(t)), true);
  } finally { await pi.close(); }
});

test('inspecteur Égaliseur : appli fermée → reste affichée « hors ligne », n\'en choisit pas une autre ; aucun égaliseur dispo → message', async () => {
  const pi = await openPI('teq', { source: '3', sourceName: 'Spotify.exe', sourceKey: 'Spotify.exe', teqMode: 'toggle' });
  try {
    await waitFor(() => pi.got.find((m) => m.cmd === 'sendToPlugin'));
    pi.send({ cmd: 'sendToPropertyInspector', uuid: 'x', key: '0_0', actionid: 'a1', payload: { sources: [SRC7[0], SRC7[3]], problem: null } });
    await waitFor(async () => (await pi.page.locator('#source option').count()) === 2);
    assert.match(await pi.page.locator('#source option').first().innerText(), /Spotify\.exe \(hors ligne\)/);
    assert.equal(await pi.page.locator('#source').inputValue(), '3');
    pi.send({ cmd: 'sendToPropertyInspector', uuid: 'x', key: '0_0', actionid: 'a1', payload: { sources: [SRC7[0]], problem: null } });
    await waitFor(async () => /Aucune piste avec égaliseur/.test(await pi.page.locator('#hint').innerText()));
  } finally { await pi.close(); }
});

test('inspecteur « Part vers » : source + destination (vocal / live) restaurées et enregistrées', async () => {
  const pi = await openPI('route', { source: '1', sourceName: 'Bip de test 444 Hz', dest: 'live', port: '17900' });
  try {
    await waitFor(() => pi.got.find((m) => m.cmd === 'sendToPlugin' && m.payload?.ask === 'sources'));
    pi.send({ cmd: 'sendToPropertyInspector', uuid: 'x', key: '0_0', actionid: 'a1', payload: { sources: SOURCES, problem: null } });
    await waitFor(async () => (await pi.page.locator('#source option').count()) === 2);
    assert.equal(await pi.page.locator('#source').inputValue(), '1');
    assert.equal(await pi.page.locator('#dest').inputValue(), 'live');
    assert.deepEqual(await pi.page.locator('#dest option').evaluateAll((o) => o.map((x) => x.value)), ['vocal', 'live']);
    assert.equal(await pi.page.locator('#path').count(), 0);                      // pas de choix casque/vocal ici
    await pi.page.selectOption('#dest', 'vocal');
    const saved = await waitFor(() => [...pi.got].reverse().find((m) => m.cmd === 'paramfromplugin' && m.param?.dest === 'vocal'));
    assert.deepEqual([saved.param.source, saved.param.sourceName], ['1', 'Bip de test 444 Hz']);
    assert.deepEqual(pi.errors, []);
  } finally { await pi.close(); }
});
