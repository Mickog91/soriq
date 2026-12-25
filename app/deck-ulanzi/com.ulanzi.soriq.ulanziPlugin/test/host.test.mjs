// Test de bout en bout du service principal (plugin/app.js, avec le vrai SDK Ulanzi) contre un faux « Ulanzi Studio »
// (serveur WebSocket) et le vrai code de l'API du moteur. Lancer : node --test test/
import test from 'node:test';
import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { mkdtemp, writeFile } from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import { WebSocketServer } from 'ws';
import { SoriqClient } from '../plugin/soriq-client.js';

const SERVER = process.env.SORIQ_TEST_SERVER || '/tmp/api_server_linux';
const TOKEN = 'c0ffee00c0ffee00c0ffee00c0ffee00';
const APP = path.resolve(path.dirname(new URL(import.meta.url).pathname), '../plugin/app.js');
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
const waitFor = async (fn, ms = 3000) => { const t0 = Date.now(); for (;;) { const v = fn(); if (v) return v; if (Date.now() - t0 > ms) throw new Error('délai dépassé'); await sleep(20); } };

test('service principal : ajout de touche, molette, appui, inspecteur — messages réels du protocole Ulanzi', async () => {
  const apiPort = 19000 + Math.floor(Math.random() * 500), hostPort = 19600 + Math.floor(Math.random() * 300);
  const engine = spawn(SERVER, [String(apiPort), TOKEN], { stdio: ['ignore', 'pipe', 'inherit'] });
  await new Promise((res) => engine.stdout.once('data', res));
  const dir = await mkdtemp(path.join(os.tmpdir(), 'soriq-host-')); await writeFile(path.join(dir, 'soriq-token.txt'), TOKEN);

  const wss = new WebSocketServer({ host: '127.0.0.1', port: hostPort });
  const fromPlugin = []; let sock = null;
  wss.on('connection', (ws) => { sock = ws; ws.on('message', (d) => fromPlugin.push(JSON.parse(String(d)))); });
  const app = spawn(process.execPath, [APP, '127.0.0.1', String(hostPort), 'fr'], { stdio: ['ignore', 'ignore', 'ignore'] });
  const send = (o) => sock.send(JSON.stringify(o));
  const states = (key) => fromPlugin.filter((m) => m.cmd === 'state' && m.param?.statelist?.[0]?.key === key).map((m) => m.param.statelist[0]);
  const A = (type) => `com.ulanzi.ulanzistudio.soriq.${type}`;
  const settings = { source: '0', sourceName: 'Microphone (fifine SC3)', path: 'head', step: '2', engineDir: dir, port: String(apiPort) };
  try {
    await waitFor(() => fromPlugin.some((m) => m.cmd === 'connected' && m.uuid === 'com.ulanzi.ulanzistudio.soriq'));
    send({ cmd: 'add', uuid: A('fader'), key: '0_0', actionid: 'f1', param: settings });
    send({ cmd: 'add', uuid: A('mute'), key: '0_1', actionid: 'm1', param: { ...settings, path: 'stream' } });
    send({ cmd: 'add', uuid: A('fx'), key: '0_2', actionid: 'x1', param: { ...settings, effect: 'nr' } });
    const first = await waitFor(() => states('0_0').find((x) => x.textData === '0.0 dB'));
    assert.equal(states('0_0')[0].textData, '');   // avant la 1re réponse du moteur : icône d'attente, pas de chiffre inventé
    assert.equal(first.type, 1); assert.ok(first.data.startsWith('data:image/svg+xml;base64,')); assert.equal(first.textData, '0.0 dB');
    await waitFor(() => states('0_1').find((x) => x.textData === 'ACTIF'));

    for (let i = 0; i < 3; i++) send({ cmd: 'dialrotate', uuid: A('fader'), key: '0_0', actionid: 'f1', rotateEvent: 'left' });
    await waitFor(() => states('0_0').at(-1).textData === '-6.0 dB');
    send({ cmd: 'dialrotate', uuid: A('fader'), key: '0_0', actionid: 'f1', rotateEvent: 'hold-right' });
    await waitFor(() => states('0_0').at(-1).textData === '-5.5 dB');

    send({ cmd: 'run', uuid: A('mute'), key: '0_1', actionid: 'm1' });
    await waitFor(() => states('0_1').at(-1).textData === 'MUET');

    await waitFor(() => states('0_2').find((x) => x.textData === 'COUPÉ'));
    send({ cmd: 'run', uuid: A('fx'), key: '0_2', actionid: 'x1' });
    await waitFor(() => states('0_2').at(-1).textData === 'ACTIF');

    const c = new SoriqClient({ dir, port: apiPort, env: {}, home: '/x' });
    const src = (await c.state()).data.sources[0];
    assert.deepEqual([src.head_db, src.stream_db, src.head_mute, src.stream_mute], [-5.5, -6, false, true]);
    assert.deepEqual([src.fx.nr_on, src.fx.gate_on, src.fx.eq_on, src.fx.comp_on], [true, false, false, false]);   // la touche Effet n'a touché que la voix nette

    send({ cmd: 'sendToPlugin', uuid: A('fader'), key: '0_0', actionid: 'f1', payload: { ask: 'sources', engineDir: dir, port: String(apiPort) } });
    const pi = await waitFor(() => fromPlugin.find((m) => m.cmd === 'sendToPropertyInspector'));
    assert.equal(pi.payload.sources.length, 3); assert.equal(pi.payload.problem, null);

    // le moteur s'arrête : la touche passe en alerte sans que le plugin ne tombe
    engine.kill();
    await waitFor(() => states('0_0').at(-1).textData === '', 5000);
    assert.equal(app.exitCode, null);
    send({ cmd: 'clear', uuid: A('fader'), key: '0_0', actionid: 'f1', param: [{ uuid: A('fader'), key: '0_0', actionid: 'f1' }] });
    await sleep(100); assert.equal(app.exitCode, null);
  } finally { app.kill(); engine.kill(); wss.close(); }
});

test('service principal : touche pad avec le vrai SDK — ajout, appui « run », allumage, fin du son', async () => {
  const apiPort = 19000 + Math.floor(Math.random() * 500), hostPort = 19600 + Math.floor(Math.random() * 300);
  const engine = spawn(SERVER, [String(apiPort), TOKEN], { stdio: ['ignore', 'pipe', 'inherit'] });
  await new Promise((res) => engine.stdout.once('data', res));
  const dir = await mkdtemp(path.join(os.tmpdir(), 'soriq-host-')); await writeFile(path.join(dir, 'soriq-token.txt'), TOKEN);
  const wss = new WebSocketServer({ host: '127.0.0.1', port: hostPort });
  const fromPlugin = []; let sock = null;
  wss.on('connection', (ws) => { sock = ws; ws.on('message', (d) => fromPlugin.push(JSON.parse(String(d)))); });
  const app = spawn(process.execPath, [APP, '127.0.0.1', String(hostPort), 'fr'], { stdio: ['ignore', 'ignore', 'ignore'] });
  const send = (o) => sock.send(JSON.stringify(o));
  const states = (key) => fromPlugin.filter((m) => m.cmd === 'state' && m.param?.statelist?.[0]?.key === key).map((m) => m.param.statelist[0]);
  const A = (type) => `com.ulanzi.ulanzistudio.soriq.${type}`;
  const settings = { pad: '1', padName: 'Klaxon', mode: 'restart', engineDir: dir, port: String(apiPort) };
  try {
    await waitFor(() => fromPlugin.some((m) => m.cmd === 'connected'));
    send({ cmd: 'add', uuid: A('pad'), key: '1_0', actionid: 'p1', param: settings });
    send({ cmd: 'add', uuid: A('stopall'), key: '1_1', actionid: 's1', param: { engineDir: dir, port: String(apiPort) } });
    send({ cmd: 'add', uuid: A('restart'), key: '1_2', actionid: 'r1', param: { engineDir: dir, port: String(apiPort) } });
    send({ cmd: 'add', uuid: A('restartaudio'), key: '1_3', actionid: 'ra1', param: { engineDir: dir, port: String(apiPort) } });
    await waitFor(() => states('1_0').find((x) => x.textData === '0.3 s'));
    await waitFor(() => states('1_1').find((x) => x.textData === 'RIEN'));
    await waitFor(() => states('1_2').find((x) => x.textData === 'PRÊT'));
    await waitFor(() => states('1_3').find((x) => x.textData === 'PRÊT'));
    send({ cmd: 'run', uuid: A('restartaudio'), key: '1_3', actionid: 'ra1' });
    await waitFor(() => states('1_3').at(-1).textData === '…');
    await waitFor(() => states('1_3').at(-1).textData === '0,7 s', 4000);
    send({ cmd: 'run', uuid: A('restart'), key: '1_2', actionid: 'r1' });
    await waitFor(() => states('1_2').at(-1).textData === 'APPUIE ENCORE');
    send({ cmd: 'run', uuid: A('pad'), key: '1_0', actionid: 'p1' });
    await waitFor(() => states('1_0').at(-1).textData === 'EN COURS');
    await waitFor(() => states('1_0').at(-1).textData === '0.3 s', 3000);          // le Klaxon se termine tout seul : la touche redevient normale
    send({ cmd: 'sendToPlugin', uuid: A('pad'), key: '1_0', actionid: 'p1', payload: { ask: 'pads', engineDir: dir, port: String(apiPort) } });
    const pi = await waitFor(() => fromPlugin.find((m) => m.cmd === 'sendToPropertyInspector' && m.payload?.pads));
    assert.deepEqual(pi.payload.pads.map((p) => p.name), ['Applaudissements', 'Klaxon', 'Jingle long']);
    assert.equal(app.exitCode, null);
  } finally { app.kill(); engine.kill(); wss.close(); }
});
