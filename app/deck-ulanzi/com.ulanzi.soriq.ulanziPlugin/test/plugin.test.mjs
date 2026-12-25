// Tests du plugin contre le VRAI code de l'API du moteur (core/api.hpp) servi par un petit serveur Linux.
// Lancer : node --test test/   (le serveur doit être compilé : voir LISEZ-MOI du dossier code/)
import test from 'node:test';
import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { mkdtemp, writeFile, readFile, access } from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import { SoriqClient, candidateDirs, cleanPort, TOKEN_FILE } from '../plugin/soriq-client.js';
import * as L from '../plugin/fader-logic.js';
import { SoriqController } from '../plugin/controller.js';
import { faderIcon, muteIcon, routeIcon, stepIcon, padIcon, padRouteIcon, padStepIcon, stopAllIcon, restartIcon, fxIcon, teqIcon, masterIcon, masterStepIcon, masterToggleIcon, vstIcon, cutAllIcon, wrapName, shortName, esc } from '../plugin/icons.js';

import { existsSync } from 'node:fs';
const VST_DIR = process.env.SORIQ_TEST_VST_DIR || '/tmp/vst3sdk_src/build/VST3/Release';
const SERVER = process.env.SORIQ_TEST_SERVER || '/tmp/api_server_linux';
const TOKEN = 'a1b2c3d4e5f60718293a4b5c6d7e8f90';
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
let port = 18000 + Math.floor(Math.random() * 1500);

async function startEngine(token = TOKEN, env = {}) {
  const p = port++;
  const child = spawn(SERVER, [String(p), token], { stdio: ['ignore', 'pipe', 'inherit'], env: { ...process.env, ...env } });
  await new Promise((res, rej) => { child.stdout.once('data', res); child.once('error', rej); setTimeout(() => rej(new Error('serveur de test non démarré')), 3000); });
  return { port: p, stop: () => child.kill() };
}
async function tokenDir(token = TOKEN) {
  const d = await mkdtemp(path.join(os.tmpdir(), 'soriq-'));
  await writeFile(path.join(d, TOKEN_FILE), `${token}\n`);
  return d;
}
const noHome = { env: {}, home: '/nonexistent-home' };

// ---------------------------------------------------------------- logique pure
test('fader-logic : bornes, silence, formats', () => {
  assert.equal(L.clampUi(100), 60); assert.equal(L.clampUi(30), 30); assert.equal(L.clampUi(-100), -60);
  assert.equal(L.toEngineDb(-60), -90); assert.equal(L.toEngineDb(-59.5), -59.5);
  assert.equal(L.fromEngineDb(-90), -60); assert.equal(L.fromEngineDb(80), 60); assert.equal(L.fromEngineDb(20), 20);
  assert.equal(L.formatDb(-60), '-inf'); assert.equal(L.formatDb(3), '+3.0 dB'); assert.equal(L.formatDb(-10), '-10.0 dB'); assert.equal(L.formatDb(0), '0.0 dB');
  assert.equal(L.levelFraction(-60), 0); assert.equal(L.levelFraction(60), 1);
  assert.equal(L.cleanStep('abc'), 2); assert.equal(L.cleanStep('0.1'), 2); assert.equal(L.cleanStep('3'), 3); assert.equal(L.cleanStep('50'), 2);
});

test('fader-logic : réglages de la touche nettoyés (valeurs absurdes → défauts sûrs)', () => {
  const s = L.cleanSettings({ source: '-3', path: 'autre', step: 'x', engineDir: 42, dir: 'bas' });
  assert.deepEqual([s.source, s.path, s.step, s.dir, s.dirUp], [0, 'head', 2, '', 'up']);
  const t = L.cleanSettings({ source: '1', path: 'stream', step: '1.5', engineDir: 'C:\\k', dir: 'down' });
  assert.deepEqual([t.source, t.path, t.step, t.dir, t.dirUp], [1, 'stream', 1.5, 'C:\\k', 'down']);
});

test('resolveSource : suit le nom si l\'ordre change entre deux lancements', () => {
  const a = [{ id: 0, name: 'Mic' }, { id: 1, name: 'Bip' }];
  assert.equal(L.resolveSource(a, { source: 1, sourceName: 'Bip' }).id, 1);
  const b = [{ id: 0, name: 'Bip' }, { id: 1, name: 'Mic' }];
  assert.equal(L.resolveSource(b, { source: 1, sourceName: 'Bip' }).id, 0);   // le numéro 1 est devenu « Mic » : on suit le nom
  assert.equal(L.resolveSource(b, { source: 1, sourceName: '' }).id, 1);      // pas de nom enregistré : le numéro fait foi
  assert.equal(L.resolveSource(a, { source: 5, sourceName: 'Inconnu' }), null);
  assert.equal(L.resolveSource(a, { source: 1, sourceName: 'Source disparue' }), null);   // ne JAMAIS retomber sur la source qui a pris ce numéro
  assert.equal(L.resolveSource([], { source: 0, sourceName: '' }), null);
});

test('FaderModel : pas, pas fin, bornes, envoi groupé, pas d\'écho du moteur pendant la rotation', () => {
  let t = 1000; const m = new L.FaderModel({ step: 2, holdMs: 800, now: () => t });
  assert.equal(m.rotate(1), false);                       // pas de valeur connue : rien
  assert.equal(m.sync(-6), true); assert.equal(m.db, -6);
  m.rotate(-1); m.rotate(-1); m.rotate(1, true);          // -2, -2, +0.5
  assert.equal(m.db, -9.5);
  assert.equal(m.take(), -9.5); assert.equal(m.take(), null);   // un seul envoi pour 3 crans
  assert.equal(m.sync(-6), false);                         // le moteur renvoie encore l'ancienne valeur : ignorée
  t += 900; assert.equal(m.sync(-9.5), false);             // plus de blocage, même valeur : rien à redessiner
  assert.equal(m.sync(-3), true); assert.equal(m.db, -3);  // changement venu d'ailleurs : suivi
  m.db = 59; m.rotate(1); assert.equal(m.db, 60); m.rotate(1); assert.equal(m.db, 60);
  m.db = -59; m.rotate(-1); assert.equal(m.db, -60); assert.equal(m.take(), -90);
});

// ---------------------------------------------------------------- client contre le vrai code de l'API
test('client : sans jeton, moteur éteint, mauvais jeton, bon jeton', async () => {
  const eng = await startEngine();
  try {
    const empty = await mkdtemp(path.join(os.tmpdir(), 'soriq-empty-'));
    assert.equal((await new SoriqClient({ dir: empty, port: eng.port, ...noHome }).state()).reason, 'no_token');
    const bad = await tokenDir('ffffffffffffffffffffffffffffffff');
    const rBad = await new SoriqClient({ dir: bad, port: eng.port, ...noHome }).state();
    assert.deepEqual([rBad.ok, rBad.reason, rBad.status], [false, 'unauthorized', 401]);
    const good = await tokenDir();
    const r = await new SoriqClient({ dir: good, port: eng.port, ...noHome }).state();
    assert.equal(r.ok, true); assert.equal(r.data.sources.length, 3); assert.equal(r.data.sources[2].name, 'Soundboard');   // le soundboard est une source comme les autres : ses faders marchent avec l'action Fader
    assert.equal(r.data.sources[0].name, 'Microphone (fifine SC3)');
    assert.equal((await new SoriqClient({ dir: good, port: 1999, ...noHome, timeoutMs: 500 }).state()).reason, 'engine_off');
  } finally { eng.stop(); }
});

test('client : le moteur est relancé avec un nouveau jeton → relecture automatique du fichier', async () => {
  const eng = await startEngine();
  try {
    const dir = await tokenDir('0000000000000000000000000000000a');    // ancien jeton, périmé
    const c = new SoriqClient({ dir, port: eng.port, ...noHome });
    assert.equal((await c.state()).reason, 'unauthorized');
    await writeFile(path.join(dir, TOKEN_FILE), TOKEN);               // le moteur a écrit le nouveau jeton
    assert.equal((await c.state()).ok, true);
  } finally { eng.stop(); }
});

test('client : un vieux soriq-token.txt oublié (Téléchargements) ne masque plus le bon jeton ; le bon est mémorisé', async () => {
  const eng = await startEngine();
  try {
    const old = await tokenDir('0000000000000000000000000000000a'), good = await tokenDir();
    const c = new SoriqClient({ dir: old, env: { SORIQ_DIR: good }, home: '/nonexistent-home', port: eng.port });   // le dossier réglé contient le périmé, l'autre le bon
    assert.equal((await c.state()).ok, true);
    assert.equal(c.token, TOKEN);                                                   // mémorisé : les requêtes suivantes n'essaient plus le périmé
    assert.equal((await c.state()).ok, true);
    const onlyOld = new SoriqClient({ dir: old, ...noHome, port: eng.port });
    assert.equal((await onlyOld.state()).reason, 'unauthorized');                   // aucun bon jeton nulle part : toujours « refusé »
    assert.equal(onlyOld.token, null);
    const off = new SoriqClient({ dir: old, env: { SORIQ_DIR: good }, home: '/nonexistent-home', port: 1999, timeoutMs: 400 });
    assert.equal((await off.state()).reason, 'engine_off');                         // moteur éteint : pas pris pour un jeton refusé
  } finally { eng.stop(); }
});

test('client : head_db agit sur le casque seulement ; valeur invalide = rien ne change ; coupures séparées', async () => {
  const eng = await startEngine();
  try {
    const c = new SoriqClient({ dir: await tokenDir(), port: eng.port, ...noHome });
    const r = await c.setSends(0, { head_db: -10 });
    assert.deepEqual([r.ok, r.data.head_db, r.data.stream_db], [true, -10, -6]);
    const bad = await c.setSends(0, { head_db: 'abc', stream_db: 3 });
    assert.deepEqual([bad.ok, bad.reason], [false, 'bad_request']);
    const st = (await c.state()).data.sources[0];
    assert.deepEqual([st.head_db, st.stream_db], [-10, -6]);                     // « valider tout puis appliquer »
    const m = await c.setSends(0, { stream_mute: 'toggle' });
    assert.deepEqual([m.data.stream_mute, m.data.head_mute], [true, false]);
    assert.equal((await c.setSends(0, { stream_mute: 'toggle' })).data.stream_mute, false);
    assert.equal((await c.setSends(0, { head_db: 99 })).data.head_db, 60);       // le moteur borne à +60
    assert.equal((await c.setSends(0, { head_db: -90 })).data.head_db, -90);
    assert.equal((await c.setSends(7, { head_db: 0 })).reason, 'bad_request');   // source inconnue
    assert.equal((await c.setSends(-1, { head_db: 0 })).reason, 'bad_request');  // refusée avant même d'appeler le moteur
  } finally { eng.stop(); }
});

test('client : une requête portant un en-tête Origin (page web) est refusée par le moteur', async () => {
  const eng = await startEngine();
  try {
    const res = await fetch(`http://127.0.0.1:${eng.port}/v1/state`, { headers: { 'X-Soriq-Token': TOKEN, Origin: 'https://exemple.com' } });
    assert.equal(res.status, 403);
    assert.equal((await fetch(`http://127.0.0.1:${eng.port}/v1/state`, { headers: { 'X-Soriq-Token': TOKEN } })).status, 200);
  } finally { eng.stop(); }
});

test('client : dossiers cherchés dans l\'ordre, port nettoyé', () => {
  const d = candidateDirs('"C:\\Moteur"', { SORIQ_DIR: 'D:\\k' }, 'C:\\Users\\mike');
  assert.equal(d[0], 'C:\\Moteur'); assert.equal(d[1], 'D:\\k'); assert.ok(d.some((x) => x.includes('Desktop')) && d.some((x) => x.includes('Downloads')));
  assert.ok(d.some((x) => x.includes('Programs') && x.includes('Soriq')), 'dossier de l\'installeur cherché');
  assert.ok(candidateDirs('', { LOCALAPPDATA: 'E:\\L' }, 'C:\\Users\\mike').some((x) => x.startsWith('E:\\L')), 'LOCALAPPDATA respecté');
  const kc = new SoriqClient({ port: 17955, ...noHome });
  kc.configure({ port: '' }); assert.equal(kc.port, 17955);          // champ vide : on garde le port qui marche
  kc.configure({ port: 'abc' }); assert.equal(kc.port, 17955);
  kc.configure({ port: '17956' }); assert.equal(kc.port, 17956);
  assert.equal(cleanPort('80'), 17900); assert.equal(cleanPort('abc'), 17900); assert.equal(cleanPort('17901'), 17901);
});

// ---------------------------------------------------------------- icônes
test('icônes : SVG valide en base64, échappement du nom, états hors ligne distincts', () => {
  const dec = (u) => Buffer.from(u.split(',')[1], 'base64').toString('utf8');
  const u = faderIcon({ path: 'head', sourceName: 'Micro <b>&"x"', db: -10 });
  assert.ok(u.startsWith('data:image/svg+xml;base64,'));
  const svg = dec(u);
  assert.ok(svg.startsWith('<svg') && svg.endsWith('</svg>'));
  assert.ok(!svg.includes('<b>') && svg.includes('&lt;b&gt;'));
  assert.notEqual(faderIcon({ problem: 'engine_off' }), faderIcon({ problem: 'no_token' }));
  assert.notEqual(muteIcon({ muted: true }), muteIcon({ muted: false }));
  assert.notEqual(stepIcon({ dir: 'up' }), stepIcon({ dir: 'down' }));
  assert.equal(shortName('Microphone (fifine SC3)'), 'fifine SC3'); assert.equal(shortName('Un nom vraiment très long'), 'Un nom vra…');
  assert.equal(esc('<&>'), '&lt;&amp;&gt;');
});

// ---------------------------------------------------------------- contrôleur (deck factice + vrai moteur)
function fakeDeck() {
  const icons = []; const toPI = [];
  return { icons, toPI, setBaseDataIcon: (context, data, text) => icons.push({ context, data, text }), sendToPropertyInspector: (p, c) => toPI.push({ p, c }), last: (c) => [...icons].reverse().find((i) => i.context === c) };
}
const msg = (type, context, param) => ({ uuid: `com.ulanzi.ulanzistudio.soriq.${type}`, context, param });
async function setup(settings = {}, type = 'fader') {
  const eng = await startEngine(); const ud = fakeDeck();
  const client = new SoriqClient({ dir: await tokenDir(), port: eng.port, ...noHome, timeoutMs: 800 });
  const ctl = new SoriqController({ ud, client });
  ctl.onAdd(msg(type, 'k1', { source: '0', sourceName: 'Microphone (fifine SC3)', path: 'head', step: '2', ...settings }));
  await ctl.tick();
  return { eng, ud, client, ctl };
}

test('contrôleur : la molette baisse le casque par crans, envoi groupé, le stream ne bouge pas', async () => {
  const { eng, ud, client, ctl } = await setup();
  try {
    assert.equal(ud.last('k1').text, '0.0 dB');
    for (let i = 0; i < 5; i++) ctl.onRotate(msg('fader', 'k1'), -1, false);    // 5 crans à gauche
    assert.equal(ud.last('k1').text, '-10.0 dB');                               // affichage immédiat
    await sleep(250);
    const s = (await client.state()).data.sources[0];
    assert.deepEqual([s.head_db, s.stream_db], [-10, -6]);                       // moteur à jour, stream intact
    ctl.onRotate(msg('fader', 'k1'), +1, true); await sleep(250);               // un cran fin vers le haut
    assert.equal((await client.state()).data.sources[0].head_db, -9.5);
    await ctl.tick(); assert.equal(ud.last('k1').text, '-9.5 dB');
  } finally { eng.stop(); }
});

test('contrôleur : fader sur le stream ; descendre tout en bas envoie le silence (-90)', async () => {
  const { eng, client, ctl } = await setup({ path: 'stream', step: '12' });
  try {
    for (let i = 0; i < 6; i++) ctl.onRotate(msg('fader', 'k1'), -1, false);    // -6 → -18 ... jusqu'à la butée -60
    await sleep(250);
    const s = (await client.state()).data.sources[0];
    assert.deepEqual([s.stream_db, s.head_db], [-90, 0]);
  } finally { eng.stop(); }
});

test('contrôleur : appui = coupe uniquement la sortie choisie ; double événement < 250 ms ignoré', async () => {
  const { eng, ud, client, ctl } = await setup({ path: 'stream' }, 'mute');
  try {
    assert.equal(ud.last('k1').text, 'ACTIF');
    await ctl.onPress(msg('mute', 'k1'));
    assert.equal(ud.last('k1').text, 'MUET');
    await ctl.onPress(msg('mute', 'k1'));                                        // 2e événement immédiat (run + dialdown) : ignoré
    const s = (await client.state()).data.sources[0];
    assert.deepEqual([s.stream_mute, s.head_mute], [true, false]);
  } finally { eng.stop(); }
});

test('contrôleur : touche « volume - » : un pas par appui, jamais sous -60 (silence) ni au-dessus de +60', async () => {
  let t = 0;
  const eng = await startEngine(); const ud = fakeDeck();
  const client = new SoriqClient({ dir: await tokenDir(), port: eng.port, ...noHome });
  const ctl = new SoriqController({ ud, client, now: () => (t += 1000) });     // chaque appui est « 1 s plus tard »
  try {
    ctl.onAdd(msg('step', 'k1', { source: '0', sourceName: 'Microphone (fifine SC3)', path: 'head', step: '3', dir: 'down' })); await ctl.tick();
    await ctl.onPress(msg('step', 'k1')); await ctl.onPress(msg('step', 'k1'));
    assert.equal((await client.state()).data.sources[0].head_db, -6);
  } finally { eng.stop(); }
});

test('contrôleur : moteur éteint → la touche le dit (icône changée, pas de chiffre trompeur) et rien ne plante', async () => {
  const { eng, ud, ctl } = await setup();
  const before = ud.last('k1');
  assert.equal(before.text, '0.0 dB');
  eng.stop(); await sleep(100);
  await ctl.tick();
  const after = ud.last('k1');
  assert.notEqual(after.data, before.data);                                       // icône « MOTEUR ÉTEINT »
  assert.equal(after.text, '');                                                   // pas de chiffre trompeur
  assert.equal(ctl.problem, 'engine_off');
  ctl.onRotate(msg('fader', 'k1'), -1, false);                                    // sans effet, sans exception
  await ctl.onPress(msg('fader', 'k1'));
  assert.equal(ctl.problem, 'engine_off');
});

test('contrôleur : source absente (autre ordre / autre moteur) → « SOURCE ? », pas de réglage envoyé à une autre source', async () => {
  const { eng, ud, client, ctl } = await setup({ source: '1', sourceName: 'Source disparue' });
  try {
    await ctl.tick();
    ctl.onRotate(msg('fader', 'k1'), -1, false); await sleep(150);
    assert.equal(ud.last('k1').text, '');
    const s = (await client.state()).data.sources;
    assert.deepEqual([s[0].head_db, s[1].head_db], [0, -26]);                     // rien n'a bougé
  } finally { eng.stop(); }
});

test('contrôleur : l\'inspecteur reçoit la liste des sources (id, nom, nom d\'origine, type, égaliseur)', async () => {
  const { eng, ud, ctl } = await setup();
  try {
    await ctl.onSendToPlugin({ context: 'k1', payload: { ask: 'sources', engineDir: '', port: '' } });
    const p = ud.toPI.at(-1).p;
    assert.deepEqual(p.sources.map((s) => s.name), ['Microphone (fifine SC3)', 'Bip de test 444 Hz', 'Soundboard']);
    assert.deepEqual(Object.keys(p.sources[0]).sort(), ['id', 'kind', 'name', 'orig_name', 'teq']);
    assert.deepEqual(p.sources.map((x) => x.teq), [false, false, false]);   // ni micro, ni bip, ni soundboard n'ont d'égaliseur de piste
    assert.equal(p.problem, null);
  } finally { eng.stop(); }
});

test('contrôleur : clear retire la touche ; messages d\'actions inconnues ignorés', async () => {
  const { eng, ctl } = await setup();
  try {
    ctl.onAdd(msg('inconnue', 'k9', {})); assert.equal(ctl.instances.has('k9'), false);
    ctl.onClear({ param: [{ context: 'k1' }] }); assert.equal(ctl.instances.size, 0);
    await ctl.tick();                                                              // sans touche : aucune requête, aucune erreur
  } finally { eng.stop(); }
});

// ---------------------------------------------------------------- manifest
test('manifest : UUID, fichiers référencés, contrôleurs cohérents', async () => {
  const root = path.resolve(path.dirname(new URL(import.meta.url).pathname), '..');
  const m = JSON.parse(await readFile(path.join(root, 'manifest.json'), 'utf8'));
  assert.equal(m.UUID.split('.').length, 4); assert.equal(m.Type, 'JavaScript');
  const files = [m.Icon, m.CategoryIcon, m.CodePath];
  const types = new Set(['fader', 'mute', 'route', 'step', 'pad', 'stopall', 'restart', 'restartaudio', 'fx', 'voicepre', 'teq', 'padroute', 'padstep', 'master', 'masterstep', 'mastertoggle', 'vst', 'cutall']);
  for (const a of m.Actions) {
    assert.ok(a.UUID.split('.').length > 4 && a.UUID.startsWith(`${m.UUID}.`), a.UUID);
    assert.ok(types.has(a.UUID.split('.').pop()));
    assert.ok(Array.isArray(a.States) && a.States.length >= 1);
    files.push(a.Icon, a.PropertyInspectorPath, ...a.States.map((s) => s.Image));
    for (const c of a.Controllers) assert.ok(['Keypad', 'Encoder'].includes(c));
  }
  for (const f of files) await access(path.join(root, f));
});

// ================================================================ soundboard (pads) — plugin v0.2
test('réglages des pads : valeurs absurdes → défauts sûrs ; le nom prime sur le numéro', () => {
  const s = L.cleanSettings({ pad: '-2', mode: 'nimporte', padName: 12 });
  assert.deepEqual([s.pad, s.mode, s.padName], [0, 'restart', '']);
  const t = L.cleanSettings({ pad: '2', mode: 'toggle', padName: 'Klaxon' });
  assert.deepEqual([t.pad, t.mode, t.padName], [2, 'toggle', 'Klaxon']);
  const a = [{ id: 0, name: 'Applaudissements' }, { id: 1, name: 'Klaxon' }];
  assert.equal(L.resolvePad(a, { pad: 1, padName: 'Klaxon' }).id, 1);
  const b = [{ id: 0, name: 'Klaxon' }, { id: 1, name: 'Zèbre' }];                       // un nouveau son a décalé les numéros
  assert.equal(L.resolvePad(b, { pad: 1, padName: 'Klaxon' }).id, 0);
  assert.equal(L.resolvePad(b, { pad: 0, padName: 'Supprimé' }), null);                    // jamais « le pad qui a pris ce numéro »
});

test('icônes de pad : nom sur 2 lignes, échappé, états distincts', () => {
  assert.deepEqual(wrapName('Klaxon'), ['Klaxon']);
  assert.deepEqual(wrapName('Jingle long'), ['Jingle long']);
  assert.deepEqual(wrapName('Applaudissements'), ['Applaudiss…']);
  assert.deepEqual(wrapName('Rire de sorcière fou'), ['Rire de', 'sorcière…']);           // trop long : « … » marque la coupure
  assert.deepEqual(wrapName('un deux trois quatre cinq six'), ['un deux', 'trois…']);
  assert.deepEqual(wrapName('Rire de sorcière'), ['Rire de', 'sorcière']);
  assert.deepEqual(wrapName(''), ['']);
  const dec = (u) => Buffer.from(u.split(',')[1], 'base64').toString('utf8');
  assert.ok(!dec(padIcon({ name: '<b>x</b>' })).includes('<b>'));
  assert.notEqual(padIcon({ name: 'A', playing: true }), padIcon({ name: 'A', playing: false }));
  assert.notEqual(padIcon({ name: 'A', mode: 'toggle' }), padIcon({ name: 'A', mode: 'restart' }));
  assert.notEqual(padIcon({ problem: 'no_pads' }), padIcon({ problem: 'pad_missing' }));
  assert.notEqual(stopAllIcon({ playingCount: 2 }), stopAllIcon({ playingCount: 0 }));
});

test('client : pads() liste ; playPad restart/toggle/ignore ; id ou mode invalide refusé avant le moteur', async () => {
  const eng = await startEngine();
  try {
    const c = new SoriqClient({ dir: await tokenDir(), port: eng.port, ...noHome });
    const l = await c.pads();
    assert.deepEqual(l.data.pads.map((p) => p.name), ['Applaudissements', 'Klaxon', 'Jingle long']);
    assert.equal((await c.playPad(2, 'toggle')).data.command, 'play');
    await sleep(80);
    assert.equal((await c.pads()).data.pads[2].playing, true);                          // le serveur de test fait avancer les pads comme le moteur
    assert.equal((await c.playPad(2, 'ignore')).data.command, 'none');
    assert.equal((await c.playPad(2, 'toggle')).data.command, 'stop');
    assert.equal((await c.playPad(9)).reason, 'bad_request');                           // pad inconnu
    assert.equal((await c.playPad(-1)).reason, 'bad_request');
    assert.equal((await c.playPad(0, 'rafale')).reason, 'bad_request');
    await c.playPad(2); await sleep(60);
    assert.equal((await c.stopAllPads()).data.command, 'stop_all');
    await sleep(120);
    assert.equal((await c.pads()).data.pads[2].playing, false);
  } finally { eng.stop(); }
});

test('client : id ou mode invalide refusé SANS appeler le moteur', async () => {
  let calls = 0;
  const c = new SoriqClient({ dir: await tokenDir(), port: 17999, ...noHome, fetchImpl: async () => { calls++; return { status: 200, ok: true, json: async () => ({}) }; } });
  assert.equal((await c.playPad(-1)).reason, 'bad_request'); assert.equal((await c.playPad(1.5)).reason, 'bad_request'); assert.equal((await c.playPad('2')).reason, 'bad_request');
  assert.equal((await c.playPad(0, 'rafale')).reason, 'bad_request'); assert.equal((await c.playPad(0, undefined)).ok, true);   // mode absent = restart
  assert.equal(calls, 1);
});

async function setupPad(settings = {}, type = 'pad', running = false, env = {}) {
  const eng = await startEngine(TOKEN, env); const ud = fakeDeck();
  const client = new SoriqClient({ dir: await tokenDir(), port: eng.port, ...noHome, timeoutMs: 800 });
  const ctl = new SoriqController({ ud, client });
  ctl.onAdd(msg(type, 'p1', { pad: '1', padName: 'Klaxon', mode: 'restart', ...settings }));
  await ctl.tick();
  return { eng, ud, client, ctl };
}

test('contrôleur : touche pad — durée affichée, appui lance le son, la touche s\'allume puis s\'éteint à la fin', async () => {
  const { eng, ud, ctl } = await setupPad();
  try {
    assert.equal(ud.last('p1').text, '0.3 s');
    const idle = ud.last('p1').data;
    await ctl.onPress(msg('pad', 'p1'));
    assert.equal(ud.last('p1').text, 'EN COURS');                                       // affichage immédiat, sans attendre le rafraîchissement
    assert.notEqual(ud.last('p1').data, idle);
    await sleep(120); await ctl.tick();
    assert.equal(ud.last('p1').text, 'EN COURS');                                       // le Klaxon dure 0,3 s : toujours là
    await sleep(450); await ctl.tick();
    assert.equal(ud.last('p1').text, '0.3 s');                                          // fini : la touche redevient normale
    assert.equal(ud.last('p1').data, idle);
  } finally { eng.stop(); }
});

test('contrôleur : modes — toggle arrête, ignore ne relance pas, restart relance ; restart peut être martelé', async () => {
  let t = 0;
  const eng = await startEngine(); const ud = fakeDeck();
  const client = new SoriqClient({ dir: await tokenDir(), port: eng.port, ...noHome });
  const ctl = new SoriqController({ ud, client, now: () => t });
  try {
    ctl.onAdd(msg('pad', 'a', { pad: '2', padName: 'Jingle long', mode: 'toggle' }));
    ctl.onAdd(msg('pad', 'b', { pad: '2', padName: 'Jingle long', mode: 'ignore' }));
    await ctl.tick();
    t = 1000; await ctl.onPress(msg('pad', 'a')); await sleep(60); await ctl.tick();
    assert.equal(ud.last('a').text, 'EN COURS'); assert.equal(ud.last('b').text, 'EN COURS');   // deux touches, même son : les deux s'allument
    t = 1100; await ctl.onPress(msg('pad', 'a'));                                      // doublon < 250 ms en toggle (run + dialdown) : ignoré, le son continue
    await sleep(60); await ctl.tick(); assert.equal(ud.last('a').text, 'EN COURS');
    t = 2000; await ctl.onPress(msg('pad', 'b'));                                      // ignore : il joue déjà → rien
    await sleep(60); await ctl.tick(); assert.equal(ud.last('a').text, 'EN COURS');
    t = 3000; await ctl.onPress(msg('pad', 'a'));                                      // vrai 2e appui en toggle : arrêt
    await sleep(120); await ctl.tick(); assert.equal(ud.last('a').text, '6.0 s');
    // restart : appuis rapprochés tous pris en compte (jamais d'arrêt)
    ctl.onAdd(msg('pad', 'c', { pad: '2', padName: 'Jingle long', mode: 'restart' })); await ctl.tick();
    const sent = []; const orig = client.playPad.bind(client); client.playPad = (id, mode) => { sent.push([id, mode]); return orig(id, mode); };
    t = 4000; await ctl.onPress(msg('pad', 'c')); t = 4010; await ctl.onPress(msg('pad', 'c'));
    assert.deepEqual(sent, [[2, 'restart'], [2, 'restart']]);                          // les deux appuis sont partis (relance voulue, pas un doublon)
    await sleep(60); await ctl.tick(); assert.equal(ud.last('c').text, 'EN COURS');
  } finally { eng.stop(); }
});

test('contrôleur : « tout arrêter » coupe tous les pads et dit combien jouaient', async () => {
  let t = 0;
  const eng = await startEngine(); const ud = fakeDeck();
  const client = new SoriqClient({ dir: await tokenDir(), port: eng.port, ...noHome });
  const ctl = new SoriqController({ ud, client, now: () => (t += 1000) });
  try {
    ctl.onAdd(msg('stopall', 's', {})); ctl.onAdd(msg('pad', 'j', { pad: '2', padName: 'Jingle long' })); await ctl.tick();
    assert.equal(ud.last('s').text, 'RIEN');
    await ctl.onPress(msg('pad', 'j')); await sleep(60); await ctl.tick();
    assert.equal(ud.last('s').text, '1 en cours');
    await ctl.onPress(msg('stopall', 's'));
    assert.equal(ud.last('s').text, 'RIEN'); assert.equal(ud.last('j').text, '6.0 s');   // les touches s'éteignent tout de suite, sans attendre la relecture
    await sleep(120); await ctl.tick();
    assert.equal(ud.last('s').text, 'RIEN'); assert.equal(ud.last('j').text, '6.0 s');
  } finally { eng.stop(); }
});

test('contrôleur : pad absent (supprimé du dossier) → « PAD ? », jamais un autre son ; moteur éteint → alerte', async () => {
  const { eng, ud, ctl, client } = await setupPad({ pad: '1', padName: 'Son supprimé' });
  try {
    assert.equal(ud.last('p1').text, '');
    const before = ud.last('p1').data;
    await ctl.onPress(msg('pad', 'p1')); await sleep(80); await ctl.tick();
    assert.equal((await client.pads()).data.pads.some((p) => p.playing), false);        // rien n'a été lancé
    eng.stop(); await sleep(100); await ctl.tick();
    assert.equal(ctl.problem, 'engine_off'); assert.notEqual(ud.last('p1').data, before);
    await ctl.onPress(msg('pad', 'p1'));                                               // sans exception
  } finally { eng.stop(); }
});

test('contrôleur : moteur sans pads (--pads absent) → « AUCUN PAD » ; moteur trop ancien (404) → « trop ancien »', async () => {
  const ud = fakeDeck();
  const fake = (handler) => ({ pads: handler, state: async () => ({ ok: true, data: { sources: [] } }), configure() {} });
  const ctl = new SoriqController({ ud, client: fake(async () => ({ ok: true, data: { pads: [] } })) });
  ctl.onAdd(msg('pad', 'x', { pad: '0', padName: 'A' })); await ctl.tick();
  const none = ud.last('x').data;
  const ctl2 = new SoriqController({ ud, client: fake(async () => ({ ok: false, reason: 'bad_request', status: 404 })) });
  ctl2.onAdd(msg('pad', 'y', { pad: '0', padName: 'A' })); await ctl2.tick();
  assert.notEqual(ud.last('y').data, none);
  assert.equal(ctl2.padsOld, true);
  const dec = (u) => Buffer.from(u.split(',')[1], 'base64').toString('utf8');
  assert.ok(dec(none).includes('AUCUN PAD')); assert.ok(dec(ud.last('y').data).includes('trop ancien'));
});

test('contrôleur : l\'inspecteur reçoit la liste des pads (id + nom) ; moteur ancien → old_engine', async () => {
  const { eng, ud, ctl } = await setupPad();
  try {
    await ctl.onSendToPlugin({ context: 'p1', payload: { ask: 'pads', engineDir: '', port: '' } });
    const p = ud.toPI.at(-1).p;
    assert.deepEqual(p.pads.map((x) => x.name), ['Applaudissements', 'Klaxon', 'Jingle long']);
    assert.deepEqual(Object.keys(p.pads[0]).sort(), ['id', 'name']); assert.equal(p.problem, null);
  } finally { eng.stop(); }
  const ud2 = fakeDeck();
  const old = new SoriqController({ ud: ud2, client: { pads: async () => ({ ok: false, reason: 'bad_request' }), configure() {} } });
  await old.onSendToPlugin({ context: 'z', payload: { ask: 'pads' } });
  assert.equal(ud2.toPI.at(-1).p.problem, 'old_engine');
});

// ================================================================ touche « Effet » — plugin v0.3
test('réglages de la touche Effet : valeur inconnue → voix nette ; les 9 effets acceptés ; l\'ancienne « réverb casque » devient « m\'entendre »', () => {
  assert.equal(L.cleanSettings({ effect: 'nimporte' }).effect, 'nr');
  assert.equal(L.cleanSettings({}).effect, 'nr');
  assert.equal(L.cleanSettings({ effect: { toString: () => 'eq' } }).effect, 'nr');              // pas un texte : refusé
  for (const e of ['nr', 'gate', 'eq', 'comp', 'voice', 'reverb', 'echo', 'monitor', 'voicemonitor']) assert.equal(L.cleanSettings({ effect: e }).effect, e);
  assert.equal(L.cleanSettings({ effect: 'reverb_head' }).effect, 'monitor');                  // touche réglée avec la v0.9 : elle garde un sens
  assert.deepEqual([L.fxField('nr'), L.fxField('reverb'), L.fxField('echo'), L.fxField('voice'), L.fxField('monitor'), L.fxField('voicemonitor')], ['nr_on', 'reverb_on', 'echo_on', 'voice_on', 'fx_monitor_on', 'fx_voice_monitor_on']);
});

test('préréglages de voix : valeurs, état actif, une pression sur le préréglage actif revient à la voix normale', () => {
  assert.equal(L.cleanSettings({ preset: 'nimporte' }).preset, 'femme');
  assert.equal(L.cleanSettings({ preset: '__proto__' }).preset, 'femme');                      // pas de piège avec les noms de propriétés
  for (const p of ['femme', 'grave', 'tresgrave', 'off']) assert.equal(L.cleanSettings({ preset: p }).preset, p);
  assert.deepEqual(L.VOICE_PRESETS.femme, { on: true, pitch: 6, formant: 3, label: 'FEMME' });
  assert.deepEqual([L.VOICE_PRESETS.grave.pitch, L.VOICE_PRESETS.grave.formant, L.VOICE_PRESETS.tresgrave.pitch, L.VOICE_PRESETS.tresgrave.formant], [-4, -1.5, -8, -3]);
  const off = { voice_on: false, voice_pitch_st: 0, voice_formant_st: 0 }, fem = { voice_on: true, voice_pitch_st: 6, voice_formant_st: 3 }, tg = { voice_on: true, voice_pitch_st: -8, voice_formant_st: -3 };
  assert.deepEqual([L.voicePresetActive(off, 'off'), L.voicePresetActive(off, 'femme'), L.voicePresetActive(fem, 'femme'), L.voicePresetActive(fem, 'tresgrave'), L.voicePresetActive(tg, 'tresgrave'), L.voicePresetActive(tg, 'off')], [true, false, true, false, true, false]);
  assert.equal(L.voicePresetActive({ voice_on: true, voice_pitch_st: 6, voice_formant_st: 0 }, 'femme'), false);   // même hauteur mais autre timbre : ce n'est plus ce préréglage
  assert.equal(L.voicePresetActive({ voice_on: false, voice_pitch_st: 6, voice_formant_st: 3 }, 'femme'), false);  // réglé mais éteint : pas actif
  assert.equal(L.voicePresetActive(undefined, 'femme'), false); assert.equal(L.voicePresetActive({}, 'off'), false);  // moteur sans changeur : jamais « actif »
  assert.deepEqual(L.voicePressFields(off, 'femme'), { voice_on: true, voice_pitch_st: 6, voice_formant_st: 3 });
  assert.deepEqual(L.voicePressFields(fem, 'femme'), { voice_on: false, voice_pitch_st: 0, voice_formant_st: 0 });
  assert.deepEqual(L.voicePressFields(fem, 'tresgrave'), { voice_on: true, voice_pitch_st: -8, voice_formant_st: -3 });   // passer d'un préréglage à l'autre
  assert.deepEqual(L.voicePressFields(fem, 'off'), { voice_on: false, voice_pitch_st: 0, voice_formant_st: 0 });
  assert.deepEqual(L.voicePressFields(off, 'off'), { voice_on: false, voice_pitch_st: 0, voice_formant_st: 0 });
});

test('icône Effet : allumée ≠ éteinte, un pictogramme par effet, hors ligne et « indisponible » distincts', () => {
  const all = ['nr', 'gate', 'eq', 'comp', 'voice', 'reverb', 'echo', 'monitor', 'voicemonitor'];
  for (const e of all) assert.notEqual(fxIcon({ effect: e, on: true }), fxIcon({ effect: e, on: false }), e);
  const set = new Set(all.map((e) => fxIcon({ effect: e, on: true })));
  assert.equal(set.size, 9);
  assert.notEqual(fxIcon({ problem: 'no_fx' }), fxIcon({ problem: 'engine_off' }));
  const svg = Buffer.from(fxIcon({ effect: 'nr', sourceName: 'Micro <b>', on: true }).split(',')[1], 'base64').toString('utf8');
  assert.ok(svg.startsWith('<svg') && svg.endsWith('</svg>') && !svg.includes('<b>'));
});

test('client : setFx bascule un effet, refuse un identifiant ou une valeur invalide sans rien changer', async () => {
  const eng = await startEngine();
  try {
    const client = new SoriqClient({ dir: await tokenDir(), port: eng.port, ...noHome, timeoutMs: 800 });
    const before = (await client.state()).data.sources[0].fx;
    assert.equal(before.nr_on, false);
    const r = await client.setFx(0, { nr_on: 'toggle' });
    assert.ok(r.ok); assert.equal(r.data.fx.nr_on, true); assert.equal(r.data.fx.gate_on, before.gate_on);
    assert.equal((await client.setFx(0, { nr_on: 'toggle' })).data.fx.nr_on, false);
    const bad = await client.setFx(0, { nr_on: 'peut-etre', gate_on: 'toggle' });
    assert.equal(bad.ok, false); assert.equal(bad.reason, 'bad_request');
    assert.equal((await client.state()).data.sources[0].fx.gate_on, before.gate_on);       // la demande invalide n'a rien changé
    assert.equal((await client.setFx(-1, { nr_on: 1 })).reason, 'bad_request');
  } finally { eng.stop(); }
});

test('contrôleur : touche Effet — affiche l\'état, appui bascule seulement cet effet, double événement ignoré', async () => {
  const { eng, ud, client, ctl } = await setup({ effect: 'nr' }, 'fx');
  try {
    assert.equal(ud.last('k1').text, 'COUPÉ');
    const off = ud.last('k1').data;
    await ctl.onPress(msg('fx', 'k1'));
    assert.equal(ud.last('k1').text, 'ACTIF'); assert.notEqual(ud.last('k1').data, off);
    await ctl.onPress(msg('fx', 'k1'));                                                   // 2e événement immédiat : ignoré
    const fx = (await client.state()).data.sources[0].fx;
    assert.deepEqual([fx.nr_on, fx.eq_on, fx.comp_on], [true, false, false]);
    ctl.onParam(msg('fx', 'k1', { source: '0', sourceName: 'Microphone (fifine SC3)', effect: 'comp' }));
    assert.equal(ud.last('k1').text, 'COUPÉ');                                             // la touche suit l'effet choisi
  } finally { eng.stop(); }
});

test('contrôleur : touche Effet — source sans effets (Soundboard) : le dit, n\'envoie rien ; moteur éteint : le dit aussi', async () => {
  const { eng, ud, client, ctl } = await setup({ source: '2', sourceName: 'Soundboard', effect: 'nr' }, 'fx');
  try {
    const shown = ud.last('k1');
    assert.equal(shown.text, '');                                                            // pas de « ACTIF » ni « COUPÉ » trompeur
    const before = JSON.stringify((await client.state()).data.sources);
    await ctl.onPress(msg('fx', 'k1'));
    assert.equal(JSON.stringify((await client.state()).data.sources), before);               // rien n'a été envoyé ni changé
    assert.equal(ud.last('k1').data, shown.data);
    ctl.onParam(msg('fx', 'k1', { source: '0', sourceName: 'Microphone (fifine SC3)', effect: 'nr' }));
    assert.equal(ud.last('k1').text, 'COUPÉ');
    eng.stop(); await sleep(100); await ctl.tick();
    assert.equal(ud.last('k1').text, '');                                                    // moteur éteint : message d'erreur, pas d'état
  } finally { eng.stop(); }
});

test('contrôleur : touche Effet — deux appuis espacés allument puis éteignent (vraie bascule, pas « allumer »)', async () => {
  let t = 0;
  const eng = await startEngine(); const ud = fakeDeck();
  const client = new SoriqClient({ dir: await tokenDir(), port: eng.port, ...noHome, timeoutMs: 800 });
  const ctl = new SoriqController({ ud, client, now: () => (t += 1000) });
  try {
    ctl.onAdd(msg('fx', 'k1', { source: '0', sourceName: 'Microphone (fifine SC3)', effect: 'gate' })); await ctl.tick();
    const gate0 = (await client.state()).data.sources[0].fx.gate_on;
    await ctl.onPress(msg('fx', 'k1'));
    assert.equal((await client.state()).data.sources[0].fx.gate_on, !gate0);
    await ctl.onPress(msg('fx', 'k1'));
    assert.equal((await client.state()).data.sources[0].fx.gate_on, gate0);
    assert.equal(ud.last('k1').text, gate0 ? 'ACTIF' : 'COUPÉ');
  } finally { eng.stop(); }
});

test('contrôleur : touches Réverb, Écho, Voix et « m\'entendre » — quatre interrupteurs indépendants du moteur, l\'ancienne « réverb casque » est reprise par « m\'entendre »', async () => {
  let t = 0;
  const eng = await startEngine(); const ud = fakeDeck();
  const client = new SoriqClient({ dir: await tokenDir(), port: eng.port, ...noHome, timeoutMs: 800 });
  const ctl = new SoriqController({ ud, client, now: () => (t += 1000) });
  const SRC = { source: '0', sourceName: 'Microphone (fifine SC3)' };
  try {
    ctl.onAdd(msg('fx', 'rv', { ...SRC, effect: 'reverb' })); ctl.onAdd(msg('fx', 'ec', { ...SRC, effect: 'echo' }));
    ctl.onAdd(msg('fx', 'vo', { ...SRC, effect: 'voice' })); ctl.onAdd(msg('fx', 'mo', { ...SRC, effect: 'monitor' }));
    ctl.onAdd(msg('fx', 'old', { ...SRC, effect: 'reverb_head' })); await ctl.tick();            // touche réglée avec la v0.9
    assert.deepEqual(['rv', 'ec', 'vo', 'mo', 'old'].map((k) => ud.last(k).text), ['COUPÉ', 'COUPÉ', 'COUPÉ', 'COUPÉ', 'COUPÉ']);
    const flags = async () => { const f = (await client.state()).data.sources[0].fx; return [f.reverb_on, f.echo_on, f.voice_on, f.fx_monitor_on, f.nr_on]; };
    await ctl.onPress(msg('fx', 'rv'));  assert.deepEqual(await flags(), [true, false, false, false, false]);
    await ctl.onPress(msg('fx', 'ec'));  assert.deepEqual(await flags(), [true, true, false, false, false]);
    await ctl.onPress(msg('fx', 'vo'));  assert.deepEqual(await flags(), [true, true, true, false, false]);
    await ctl.onPress(msg('fx', 'mo'));  assert.deepEqual(await flags(), [true, true, true, true, false]);
    assert.deepEqual(['rv', 'ec', 'vo', 'mo', 'old'].map((k) => ud.last(k).text), ['ACTIF', 'ACTIF', 'ACTIF', 'ACTIF', 'ACTIF']);   // l'ancienne touche suit « m'entendre »
    await ctl.onPress(msg('fx', 'rv'));  assert.deepEqual(await flags(), [false, true, true, true, false]);       // vraie bascule : les autres restent allumés
    await ctl.onPress(msg('fx', 'old')); assert.deepEqual(await flags(), [false, true, true, false, false]);      // l'ancienne touche éteint « m'entendre »
    // « m'entendre avec ma voix changée » : son propre interrupteur, indépendant des autres
    ctl.onAdd(msg('fx', 'vm', { ...SRC, effect: 'voicemonitor' })); await ctl.tick();
    assert.equal(ud.last('vm').text, 'COUPÉ');
    await ctl.onPress(msg('fx', 'vm'));
    const f2 = (await client.state()).data.sources[0].fx;
    assert.deepEqual([f2.fx_voice_monitor_on, f2.fx_monitor_on, f2.voice_on, f2.echo_on], [true, false, true, true]);   // il n'a touché que lui-même
    assert.equal(ud.last('vm').text, 'ACTIF');
    await ctl.onPress(msg('fx', 'vm')); assert.equal((await client.state()).data.sources[0].fx.fx_voice_monitor_on, false);
  } finally { eng.stop(); }
});

test('contrôleur : touche Voix (préréglage) — un envoi, bascule, passage d\'un préréglage à l\'autre, voix normale', async () => {
  let t = 0;
  const eng = await startEngine(); const ud = fakeDeck();
  const client = new SoriqClient({ dir: await tokenDir(), port: eng.port, ...noHome, timeoutMs: 800 });
  const ctl = new SoriqController({ ud, client, now: () => (t += 1000) });
  const SRC = { source: '0', sourceName: 'Microphone (fifine SC3)' };
  const sent = []; const orig = client.setFx.bind(client); client.setFx = (id, f) => { sent.push(f); return orig(id, f); };
  try {
    ctl.onAdd(msg('voicepre', 'f', { ...SRC, preset: 'femme' })); ctl.onAdd(msg('voicepre', 'g', { ...SRC, preset: 'grave' }));
    ctl.onAdd(msg('voicepre', 'tg', { ...SRC, preset: 'tresgrave' })); ctl.onAdd(msg('voicepre', 'n', { ...SRC, preset: 'off' })); await ctl.tick();
    assert.deepEqual(['f', 'g', 'tg', 'n'].map((k) => ud.last(k).text), ['COUPÉ', 'COUPÉ', 'COUPÉ', 'ACTIF']);       // « voix normale » est lit tant que le changeur est éteint
    const fx = async () => (await client.state()).data.sources[0].fx;
    await ctl.onPress(msg('voicepre', 'f'));
    assert.equal(sent.length, 1); assert.deepEqual(sent[0], { voice_on: true, voice_pitch_st: 6, voice_formant_st: 3 });   // une seule requête, atomique
    let f = await fx(); assert.deepEqual([f.voice_on, f.voice_pitch_st, f.voice_formant_st], [true, 6, 3]);
    assert.deepEqual(['f', 'g', 'tg', 'n'].map((k) => ud.last(k).text), ['ACTIF', 'COUPÉ', 'COUPÉ', 'COUPÉ']);
    await ctl.onPress(msg('voicepre', 'tg'));
    f = await fx(); assert.deepEqual([f.voice_on, f.voice_pitch_st, f.voice_formant_st], [true, -8, -3]);
    assert.deepEqual(['f', 'g', 'tg', 'n'].map((k) => ud.last(k).text), ['COUPÉ', 'COUPÉ', 'ACTIF', 'COUPÉ']);
    await ctl.onPress(msg('voicepre', 'tg'));                                                                          // deuxième appui : retour à la voix normale
    f = await fx(); assert.deepEqual([f.voice_on, f.voice_pitch_st, f.voice_formant_st], [false, 0, 0]);
    assert.deepEqual(['f', 'g', 'tg', 'n'].map((k) => ud.last(k).text), ['COUPÉ', 'COUPÉ', 'COUPÉ', 'ACTIF']);
    await ctl.onPress(msg('voicepre', 'g')); await ctl.onPress(msg('voicepre', 'n'));
    f = await fx(); assert.deepEqual([f.voice_on, f.voice_pitch_st, f.voice_formant_st], [false, 0, 0]);
    const others = [f.nr_on, f.gate_on, f.eq_on, f.comp_on, f.reverb_on, f.echo_on]; assert.deepEqual(others, [false, false, false, false, false, false]);   // aucun autre effet touché
    // source sans effets (Soundboard) : « indisponible », rien n'est envoyé
    ctl.onAdd(msg('voicepre', 'sb', { source: '2', sourceName: 'Soundboard', preset: 'femme' })); await ctl.tick();
    const n0 = sent.length; await ctl.onPress(msg('voicepre', 'sb')); assert.equal(sent.length, n0);
  } finally { eng.stop(); }
});


// ================================================================ v0.7 : sources ajoutées (applications / périphériques) + touche Égaliseur
test('resolveSource : le nom d\'origine suit la source même renommée ; ancien réglage (nom affiché seul) toujours compris ; jamais de repli', () => {
  const run1 = [{ id: 0, name: 'Mic' }, { id: 3, name: 'Spotify.exe', orig_name: 'Spotify.exe' }];
  assert.equal(L.resolveSource(run1, { source: 3, sourceName: 'Spotify.exe', sourceKey: 'Spotify.exe' }).id, 3);
  const renamed = [{ id: 0, name: 'Mic' }, { id: 3, name: 'Musique', orig_name: 'Spotify.exe' }];
  assert.equal(L.resolveSource(renamed, { source: 3, sourceName: 'Spotify.exe', sourceKey: 'Spotify.exe' }).name, 'Musique');   // renommée : retrouvée par son nom d'origine
  const shifted = [{ id: 0, name: 'Mic' }, { id: 3, name: 'Discord.exe', orig_name: 'Discord.exe' }, { id: 4, name: 'Musique', orig_name: 'Spotify.exe' }];
  assert.equal(L.resolveSource(shifted, { source: 3, sourceName: 'Spotify.exe', sourceKey: 'Spotify.exe' }).id, 4);             // les numéros ont bougé : on suit l'identité
  assert.equal(L.resolveSource(shifted, { source: 3, sourceName: 'Spotify.exe' }).id, 4);                                      // réglage v0.6 : nom affiché = nom d'origine
  assert.equal(L.resolveSource([{ id: 0, name: 'Mic' }, { id: 3, name: 'Discord.exe', orig_name: 'Discord.exe' }], { source: 3, sourceName: 'Spotify.exe', sourceKey: 'Spotify.exe' }), null);   // appli fermée : null, pas Discord
  assert.equal(L.resolveSource(renamed, { source: 3, sourceName: 'Musique' }).id, 3);                                           // ancien réglage fait après un renommage : le nom affiché marche encore
  const twins = [{ id: 3, name: 'Chrome A', orig_name: 'chrome.exe' }, { id: 4, name: 'Chrome B', orig_name: 'chrome.exe' }];
  assert.equal(L.resolveSource(twins, { source: 4, sourceKey: 'chrome.exe' }).id, 4);                                           // deux sources de même origine : le numéro départage
  assert.equal(L.cleanSettings({ sourceKey: 12 }).sourceKey, ''); assert.equal(L.cleanSettings({ sourceKey: 'Spotify.exe' }).sourceKey, 'Spotify.exe');
});

test('égaliseur : modes valides, préréglages = ceux de la page, gain d\'entrée, activité', () => {
  assert.equal(L.cleanTeqMode('nimporte'), 'toggle'); assert.equal(L.cleanTeqMode('voix'), 'voix'); assert.equal(L.cleanSettings({ teqMode: 'x' }).teqMode, 'toggle');
  assert.deepEqual(L.TEQ_PRESETS.boost.gains, [8, 3, 0, 0, 0]); assert.deepEqual(L.TEQ_PRESETS.voix.gains, [-3, -1, 2, 4, 1]);
  assert.equal(L.teqPreamp([8, 3, 0, 0, 0]), -4); assert.equal(L.teqPreamp([0, 0, 0, 0, 0]), 0); assert.equal(L.teqPreamp([12, 0, 0, 0, 0]), -6); assert.equal(L.teqPreamp([-3, -1, 2, 4, 1]), -2);
  assert.deepEqual(L.teqPressFields({ teq_on: false }, 'toggle'), { teq_on: 'toggle' });
  const f = L.teqPressFields({ teq_on: false }, 'boost');
  assert.equal(f.teq_on, true); assert.equal(f.teq_b1_db, 8); assert.equal(f.teq_b2_db, 3); assert.equal(f.teq_b5_db, 0); assert.equal(f.teq_b1_hz, 100); assert.equal(f.teq_b5_hz, 10000); assert.equal(f.teq_preamp_db, -4);
  assert.equal(Object.keys(f).length, 12);                                                   // allumé + gain d'entrée + 5 gains + 5 fréquences
  const act = { teq_on: true, teq_preamp_db: -4, teq_b1_db: 8, teq_b2_db: 3, teq_b3_db: 0, teq_b4_db: 0, teq_b5_db: 0, teq_b1_hz: 100, teq_b2_hz: 250, teq_b3_hz: 1000, teq_b4_hz: 4000, teq_b5_hz: 10000 };
  assert.equal(L.teqModeActive(act, 'boost'), true); assert.equal(L.teqModeActive({ ...act, teq_on: false }, 'boost'), false);
  assert.equal(L.teqModeActive({ ...act, teq_b2_db: 4 }, 'boost'), false); assert.equal(L.teqModeActive(act, 'voix'), false);
  assert.equal(L.teqModeActive({ ...act, teq_b1_hz: 120 }, 'boost'), false);                 // même gains, autre fréquence : ce n'est plus ce préréglage
  assert.equal(L.teqModeActive(act, 'toggle'), true); assert.equal(L.teqModeActive(undefined, 'toggle'), false); assert.equal(L.teqModeActive({}, 'boost'), false);
  assert.deepEqual(L.teqPressFields(act, 'boost'), { teq_on: false });                         // préréglage déjà actif : on éteint, réglages gardés
});

test('icône Égaliseur : un dessin par réglage, allumée ≠ éteinte, indisponible et hors ligne distincts, nom échappé', () => {
  const dec = (u) => Buffer.from(u.split(',')[1], 'base64').toString('utf8');
  const off = teqIcon({ mode: 'toggle', sourceName: 'Spotify.exe', on: false }), on = teqIcon({ mode: 'toggle', sourceName: 'Spotify.exe', on: true });
  assert.notEqual(off, on); assert.ok(off.startsWith('data:image/svg+xml;base64,'));
  const modes = L.TEQ_MODES.map((m) => teqIcon({ mode: m, sourceName: 'X', on: true }));
  assert.equal(new Set(modes).size, L.TEQ_MODES.length);
  assert.ok(dec(teqIcon({ mode: 'voix', sourceName: 'X', on: true })).includes('VOIX CLAIRE'));
  assert.notEqual(teqIcon({ problem: 'no_teq' }), teqIcon({ problem: 'engine_off' }));
  assert.ok(dec(teqIcon({ problem: 'no_teq' })).includes('ÉGALISEUR ?'));
  assert.ok(dec(teqIcon({ mode: 'toggle', sourceName: '<b>&"x', on: true })).includes('&lt;b&gt;'));
});

// moteur de test : ajoute à chaud une application (Spotify.exe, clé 4242) à la fin de la liste, comme dans Soriq
async function setupAdded(type, settings = {}, preAdd = true) {
  const eng = await startEngine(); const ud = fakeDeck();
  const client = new SoriqClient({ dir: await tokenDir(), port: eng.port, ...noHome, timeoutMs: 800 });
  const ctl = new SoriqController({ ud, client });
  if (preAdd) { const r = await client.request('POST', '/v1/sources/add?kind=app&key=4242'); assert.equal(r.ok, true, JSON.stringify(r)); }
  ctl.onAdd(msg(type, 'k1', { source: '3', sourceName: 'Spotify.exe', sourceKey: 'Spotify.exe', path: 'head', step: '2', effect: 'nr', ...settings }));
  await ctl.tick();
  return { eng, ud, client, ctl };
}

test('contrôleur : touche Égaliseur sur une appli ajoutée — bascule, un réglage s\'applique d\'un coup, le même réglage éteint', async () => {
  const { eng, ud, client, ctl } = await setupAdded('teq', { teqMode: 'toggle' });
  try {
    assert.equal(ud.last('k1').text, 'COUPÉ');
    await ctl.onPress(msg('teq', 'k1'));
    assert.equal(ud.last('k1').text, 'ACTIF');
    let t = (await client.state()).data.sources[3].teq;
    assert.equal(t.teq_on, true); assert.equal(t.teq_b1_db, 0);                              // bascule : rien d'autre ne bouge
    await sleep(300);
    ctl.onParam(msg('teq', 'k1', { source: '3', sourceName: 'Spotify.exe', sourceKey: 'Spotify.exe', teqMode: 'boost' }));
    assert.equal(ud.last('k1').text, 'COUPÉ');                                                // la touche suit le réglage choisi (boost pas encore appliqué)
    await ctl.onPress(msg('teq', 'k1'));
    t = (await client.state()).data.sources[3].teq;
    assert.deepEqual([t.teq_on, t.teq_b1_db, t.teq_b2_db, t.teq_b3_db, t.teq_preamp_db], [true, 8, 3, 0, -4]);
    assert.equal(ud.last('k1').text, 'ACTIF');
    await sleep(300); await ctl.onPress(msg('teq', 'k1'));                                     // 2e appui : éteint, curseurs gardés
    t = (await client.state()).data.sources[3].teq;
    assert.deepEqual([t.teq_on, t.teq_b1_db], [false, 8]); assert.equal(ud.last('k1').text, 'COUPÉ');
  } finally { eng.stop(); }
});

test('contrôleur : touche Égaliseur — micro / bip / soundboard (pas d\'égaliseur) : le dit, n\'envoie rien ; aucune touche ne touche une autre source', async () => {
  const { eng, ud, client, ctl } = await setupAdded('teq', { source: '0', sourceName: 'Microphone (fifine SC3)', sourceKey: 'Microphone (fifine SC3)' });
  try {
    assert.equal(ud.last('k1').text, '');
    const still = async () => JSON.stringify((await client.state()).data.sources.map(({ peak, level, level_db, ...rest }) => rest));   // sans les niveaux, qui bougent tout seuls
    const before = await still(); let calls = 0; const orig = client.setTeq.bind(client); client.setTeq = (...a) => { calls++; return orig(...a); };
    await ctl.onPress(msg('teq', 'k1'));
    assert.equal(calls, 0);                                                                    // aucune requête n'est même partie vers le moteur
    assert.equal(await still(), before);
  } finally { eng.stop(); }
});

test('contrôleur : source ajoutée renommée dans Soriq — les touches (faders, coupure, effet, égaliseur) la suivent par son nom d\'origine', async () => {
  const { eng, ud, client, ctl } = await setupAdded('fader');
  try {
    await ctl.tick(); const named = ud.last('k1').text; assert.equal(named, '0.0 dB');
    const r = await client.request('POST', '/v1/sources/3/rename?name=' + encodeURIComponent('Ma musique')); assert.equal(r.ok, true, JSON.stringify(r));
    await ctl.tick();
    ctl.onRotate(msg('fader', 'k1'), -1, false); await sleep(200);
    const s = (await client.state()).data.sources;
    assert.equal(s[3].name, 'Ma musique'); assert.equal(s[3].orig_name, 'Spotify.exe');
    assert.equal(s[3].head_db, -2);                                                            // la touche réglée avant le renommage pilote toujours cette source
    assert.equal(s[0].head_db, 0);
  } finally { eng.stop(); }
});

test('contrôleur : appli pas encore ajoutée / retirée → « SOURCE ? », rien n\'est envoyé ailleurs ; elle revient → la touche reprend', async () => {
  const { eng, ud, client, ctl } = await setupAdded('mute', {}, false);
  try {
    assert.equal(ud.last('k1').text, '');                                                      // pas de source n°3 du tout
    await ctl.onPress(msg('mute', 'k1'));
    const s0 = (await client.state()).data.sources; assert.equal(s0.length, 3);
    await client.request('POST', '/v1/sources/add?kind=app&key=4242');
    await sleep(300); await ctl.tick();
    assert.notEqual(ud.last('k1').text, '');                                                   // l'appli est apparue : la touche l'a retrouvée toute seule
    await ctl.onPress(msg('mute', 'k1'));
    const s = (await client.state()).data.sources; assert.equal(s[3].head_mute, true);
    assert.deepEqual([s[0].head_mute, s[1].head_mute], [false, false]);
    await client.request('POST', '/v1/sources/3/remove'); await sleep(100); await ctl.tick();
    assert.equal(ud.last('k1').text, '');                                                      // appli retirée : « SOURCE ? »
  } finally { eng.stop(); }
});

test('contrôleur : l\'inspecteur voit les applis ajoutées avec leur type et si elles ont un égaliseur', async () => {
  const { eng, ud, ctl } = await setupAdded('teq');
  try {
    await ctl.onSendToPlugin({ context: 'k1', payload: { ask: 'sources', engineDir: '', port: '' } });
    const p = ud.toPI.at(-1).p; const a = p.sources.find((x) => x.name === 'Spotify.exe');
    assert.deepEqual([a.id, a.kind, a.orig_name, a.teq], [3, 'app', 'Spotify.exe', true]);
  } finally { eng.stop(); }
});

// ================================================================ touche « Redémarrer le moteur » — plugin v0.8
const restartCount = async (port) => (await (await fetch(`http://127.0.0.1:${port}/test/restarts`)).json()).count;

test('icône « redémarrer » : une image par phase, et les alertes du moteur', () => {
  const [a, b, c] = ['idle', 'confirm', 'wait'].map((phase) => restartIcon({ phase }));
  assert.ok(a !== b && b !== c && a !== c);
  assert.ok(Buffer.from(b.split(',')[1], 'base64').toString().includes('CONFIRMER'));
  assert.equal(restartIcon({ phase: 'confirm', problem: 'engine_off' }), restartIcon({ problem: 'engine_off' }));   // moteur éteint : l'alerte passe devant
});

test('contrôleur : « redémarrer » = double appui ; le 1er arme, le 2e redémarre, la touche attend le retour du moteur', async () => {
  let t = 1_000_000;
  const eng = await startEngine(); const ud = fakeDeck();
  const client = new SoriqClient({ dir: await tokenDir(), port: eng.port, ...noHome, timeoutMs: 500 });
  const ctl = new SoriqController({ ud, client, now: () => t });
  try {
    ctl.onAdd(msg('restart', 'r', {})); await ctl.tick();
    assert.equal(ud.last('r').text, 'PRÊT'); assert.equal(ud.last('r').data, restartIcon({ phase: 'idle' }));
    await ctl.onPress(msg('restart', 'r'));
    assert.equal(ud.last('r').text, 'APPUIE ENCORE'); assert.equal(await restartCount(eng.port), 0);   // armée, rien d'envoyé
    t += 5000; ctl.renderAll();                                                                         // 2e appui trop tard : la touche s'est désarmée
    assert.equal(ud.last('r').text, 'PRÊT');
    await ctl.onPress(msg('restart', 'r')); assert.equal(ud.last('r').text, 'APPUIE ENCORE'); assert.equal(await restartCount(eng.port), 0);
    t += 100; await ctl.onPress(msg('restart', 'r')); assert.equal(await restartCount(eng.port), 0);     // < 250 ms : rebond ignoré
    t += 400; await ctl.onPress(msg('restart', 'r'));                                                   // confirmation dans les 4 s
    assert.equal(ud.last('r').text, '…'); assert.equal(ud.last('r').data, restartIcon({ phase: 'wait' }));
    t += 300; await ctl.onPress(msg('restart', 'r')); await sleep(50);                                  // appui pendant l'attente : pas de 2e ordre
    await ctl.tick(); assert.equal(ud.last('r').text, '…');                                              // moteur coupé : « en cours », pas une alerte
    await sleep(1700); t += 2000; await ctl.tick();                                                     // le moteur est revenu
    assert.equal(ud.last('r').text, 'PRÊT'); assert.equal(await restartCount(eng.port), 1);
  } finally { eng.stop(); }
});

test('contrôleur : « redémarrer » sans moteur n\'envoie rien ; moteur ancien (route inconnue) → seule cette touche le dit', async () => {
  let t = 1_000_000;
  const ud = fakeDeck();
  const down = new SoriqClient({ dir: await tokenDir(), port: 1, ...noHome, timeoutMs: 300 });
  const c1 = new SoriqController({ ud, client: down, now: () => t });
  c1.onAdd(msg('restart', 'x', {})); await c1.tick();
  assert.equal(ud.last('x').text, ''); const off = ud.last('x').data;
  await c1.onPress(msg('restart', 'x')); t += 500; await c1.onPress(msg('restart', 'x'));
  assert.equal(ud.last('x').data, off);                                   // toujours « moteur éteint », jamais « confirmer »
  let sent = 0;
  const old = { state: async () => ({ ok: true, data: { sources: [{ id: 0, name: 'Mic', head_db: 0, stream_db: 0, head_mute: false, stream_mute: false }] } }), restartEngine: async () => { sent++; return { ok: false, reason: 'bad_request', status: 404 }; }, configure() {} };
  const ud2 = fakeDeck(); const c2 = new SoriqController({ ud: ud2, client: old, now: () => t });
  c2.onAdd(msg('restart', 'y', {})); await c2.tick(); c2.onAdd(msg('fader', 'f', { source: '0', sourceName: 'Mic', path: 'head' })); await c2.tick();
  await c2.onPress(msg('restart', 'y')); t += 500; await c2.onPress(msg('restart', 'y'));
  assert.equal(sent, 1); assert.equal(ud2.last('y').data, restartIcon({ problem: 'old_engine' }));
  assert.notEqual(ud2.last('f').text, '');                                // les autres touches ne sont pas touchées par ce refus
});

// ================================================================ touche « Redémarrer l'audio » (léger) — plugin v0.9
const audioCount = async (client) => (await client.audioRestartStatus()).data.count;

test('icône « redémarrer l\'audio » : version cyan avec ondes, phases distinctes, différente de la touche moteur', () => {
  const a = ['idle', 'wait', 'done'].map((phase) => restartIcon({ phase, kind: 'audio' }));
  assert.equal(new Set(a).size, 3);
  assert.notEqual(restartIcon({ phase: 'idle', kind: 'audio' }), restartIcon({ phase: 'idle' }));
  assert.ok(Buffer.from(a[2].split(',')[1], 'base64').toString().includes('FAIT'));
  assert.equal(restartIcon({ kind: 'audio', problem: 'engine_off' }), restartIcon({ problem: 'engine_off' }));
});

test('contrôleur : « redémarrer l\'audio » = un seul appui ; « EN COURS » puis « FAIT 0,7 s » puis « PRÊT » ; un appui pendant l\'exécution n\'en lance pas un autre', async () => {
  let t = 1_000_000;
  const eng = await startEngine(); const ud = fakeDeck();
  const client = new SoriqClient({ dir: await tokenDir(), port: eng.port, ...noHome, timeoutMs: 800 });
  const ctl = new SoriqController({ ud, client, now: () => t });
  try {
    ctl.onAdd(msg('restartaudio', 'a', {})); await ctl.tick();
    assert.equal(ud.last('a').text, 'PRÊT'); assert.equal(ud.last('a').data, restartIcon({ phase: 'idle', kind: 'audio' }));
    await ctl.onPress(msg('restartaudio', 'a'));                                   // pas de confirmation
    assert.equal(ud.last('a').text, '…'); assert.equal(ud.last('a').data, restartIcon({ phase: 'wait', kind: 'audio' }));
    t += 300; await ctl.onPress(msg('restartaudio', 'a'));                         // 2e appui pendant l'exécution : ignoré
    await ctl.tick(); assert.equal(ud.last('a').text, '…');                        // toujours en cours
    await sleep(900); t += 900; await ctl.tick();
    assert.equal(ud.last('a').text, '0,7 s'); assert.equal(ud.last('a').data, restartIcon({ phase: 'done', kind: 'audio' }));
    assert.equal(await audioCount(client), 1);                                      // une seule exécution
    t += 6000; ctl.renderAll(); assert.equal(ud.last('a').text, 'PRÊT');           // « FAIT » s'efface
    t += 300; await ctl.onPress(msg('restartaudio', 'a')); await sleep(900); t += 900; await ctl.tick();
    assert.equal(await audioCount(client), 2); assert.equal(ud.last('a').text, '0,7 s');
    const r = await fetch(`http://127.0.0.1:${eng.port}/test/restarts`); assert.equal((await r.json()).count, 0);   // le moteur complet n'a jamais été relancé
  } finally { eng.stop(); }
});

test('contrôleur : « redémarrer l\'audio » refusé par Windows → le moteur se relance entièrement, la touche attend son retour', async () => {
  let t = 1_000_000;
  const eng = await startEngine(); const ud = fakeDeck();
  const client = new SoriqClient({ dir: await tokenDir(), port: eng.port, ...noHome, timeoutMs: 500 });
  const ctl = new SoriqController({ ud, client, now: () => t });
  try {
    ctl.onAdd(msg('restartaudio', 'a', {})); await ctl.tick();
    await fetch(`http://127.0.0.1:${eng.port}/test/audio_fail`);
    await ctl.onPress(msg('restartaudio', 'a')); await sleep(900); t += 900;
    await ctl.tick();                                                               // le moteur répond « failed » puis disparaît
    assert.equal(ud.last('a').text, '…');
    await ctl.tick(); assert.equal(ud.last('a').text, '…');                         // moteur coupé : « en cours », pas une alerte
    await sleep(1700); t += 2000; await ctl.tick();
    assert.equal(ud.last('a').text, 'PRÊT');
    assert.equal((await (await fetch(`http://127.0.0.1:${eng.port}/test/restarts`)).json()).count, 1);
  } finally { eng.stop(); }
});

test('contrôleur : « redémarrer l\'audio » sans moteur n\'envoie rien ; moteur ancien → seule cette touche le dit', async () => {
  let t = 1_000_000;
  const ud = fakeDeck();
  const c1 = new SoriqController({ ud, client: new SoriqClient({ dir: await tokenDir(), port: 1, ...noHome, timeoutMs: 300 }), now: () => t });
  c1.onAdd(msg('restartaudio', 'x', {})); await c1.tick();
  const off = ud.last('x').data; await c1.onPress(msg('restartaudio', 'x')); assert.equal(ud.last('x').data, off);
  let sent = 0;
  const old = { state: async () => ({ ok: true, data: { sources: [{ id: 0, name: 'Mic', head_db: 0, stream_db: 0, head_mute: false, stream_mute: false }] } }), restartAudio: async () => { sent++; return { ok: false, reason: 'bad_request', status: 404 }; }, audioRestartStatus: async () => ({ ok: false, reason: 'bad_request' }), configure() {} };
  const ud2 = fakeDeck(); const c2 = new SoriqController({ ud: ud2, client: old, now: () => t });
  c2.onAdd(msg('restartaudio', 'y', {})); await c2.tick(); c2.onAdd(msg('fader', 'f', { source: '0', sourceName: 'Mic', path: 'head' })); await c2.tick();
  await c2.onPress(msg('restartaudio', 'y'));
  assert.equal(sent, 1); assert.equal(ud2.last('y').data, restartIcon({ problem: 'old_engine', kind: 'audio' }));
  assert.notEqual(ud2.last('f').text, '');
  t += 5000; c2.renderAll(); assert.equal(ud2.last('y').text, 'PRÊT');           // le refus s'efface tout seul
});

// ================================================================ touche « Part vers » (vocal / live) — plugin v0.10
async function setupRoute(settings = {}, withLive = true) {
  const eng = await startEngine(TOKEN, withLive ? { SORIQ_FAKE_OBS: '1' } : {}); const ud = fakeDeck();
  const client = new SoriqClient({ dir: await tokenDir(), port: eng.port, ...noHome, timeoutMs: 800 });
  let t = 0;
  const ctl = new SoriqController({ ud, client, now: () => (t += 1000) });     // chaque appui est « 1 s plus tard » (pas de doublon ignoré)
  ctl.onAdd(msg('route', 'r1', { source: '0', sourceName: 'Microphone (fifine SC3)', dest: 'vocal', ...settings }));
  await ctl.tick();
  return { eng, ud, client, ctl };
}

test('réglage « Part vers » : vocal par défaut, live accepté, reste invalide → vocal ; champs du moteur', () => {
  assert.equal(L.cleanSettings({}).dest, 'vocal'); assert.equal(L.cleanSettings({ dest: 'live' }).dest, 'live'); assert.equal(L.cleanSettings({ dest: 'obs' }).dest, 'vocal');
  assert.equal(L.destField('vocal'), 'to_stream'); assert.equal(L.destField('live'), 'to_obs'); assert.equal(L.destField('???'), 'to_stream');
});

test('icônes : étiquettes Vocal / Casque (plus « STREAM »), « Part vers » distincte vocal / live / coupé / erreurs', () => {
  const dec = (u) => Buffer.from(u.split(',')[1], 'base64').toString('utf8');
  assert.ok(dec(faderIcon({ path: 'stream', sourceName: 'x' })).includes('VOCAL') && !dec(faderIcon({ path: 'stream', sourceName: 'x' })).includes('STREAM'));
  assert.ok(dec(muteIcon({ path: 'head' })).includes('CASQUE'));
  const a = routeIcon({ dest: 'vocal', on: true }), b = routeIcon({ dest: 'live', on: true }), c = routeIcon({ dest: 'live', on: false });
  assert.equal(new Set([a, b, c]).size, 3);
  assert.ok(dec(a).includes('VERS VOCAL') && dec(b).includes('VERS LIVE'));
  assert.ok(dec(routeIcon({ problem: 'no_live' })).includes('2E CÂBLE'));
  assert.ok(dec(routeIcon({ problem: 'no_route' })).includes('sans routage'));
});

test('contrôleur : « Part vers le live » retire / remet la source du live sans toucher au vocal, au casque ni aux volumes', async () => {
  const { eng, ud, client, ctl } = await setupRoute({ dest: 'live' });
  try {
    assert.equal(ud.last('r1').text, 'ACTIF');
    await ctl.onPress(msg('route', 'r1'));
    assert.equal(ud.last('r1').text, 'COUPÉ');
    let s = (await client.state()).data.sources[0];
    assert.deepEqual([s.to_obs, s.to_stream, s.head_mute, s.stream_mute, s.head_db, s.stream_db], [false, true, false, false, 0, -6]);
    await ctl.onPress(msg('route', 'r1'));
    assert.equal(ud.last('r1').text, 'ACTIF');
    s = (await client.state()).data.sources[0];
    assert.deepEqual([s.to_obs, s.to_stream], [true, true]);
  } finally { eng.stop(); }
});

test('contrôleur : « Part vers le vocal » ne touche que to_stream ; deux touches (vocal et live) sont indépendantes', async () => {
  const { eng, ud, client, ctl } = await setupRoute({ dest: 'vocal' });
  try {
    ctl.onAdd(msg('route', 'r2', { source: '0', sourceName: 'Microphone (fifine SC3)', dest: 'live' })); await ctl.tick();
    await ctl.onPress(msg('route', 'r1'));
    let s = (await client.state()).data.sources[0];
    assert.deepEqual([s.to_stream, s.to_obs], [false, true]);
    assert.equal(ud.last('r1').text, 'COUPÉ'); assert.equal(ud.last('r2').text, 'ACTIF');
    await ctl.onPress(msg('route', 'r2'));
    s = (await client.state()).data.sources[0];
    assert.deepEqual([s.to_stream, s.to_obs], [false, false]);
    assert.equal(ud.last('r2').text, 'COUPÉ');
  } finally { eng.stop(); }
});

test('contrôleur : sans 2e câble (pas de live), la touche le dit et n\'envoie rien', async () => {
  const { eng, ud, client, ctl } = await setupRoute({ dest: 'live' }, false);
  try {
    assert.equal(ud.last('r1').text, '');
    assert.ok(Buffer.from(ud.last('r1').data.split(',')[1], 'base64').toString('utf8').includes('2E CÂBLE'));
    await ctl.onPress(msg('route', 'r1'));
    const s = (await client.state()).data.sources[0];
    assert.deepEqual([s.to_stream, s.to_obs], [true, true]);                    // rien n'a changé
  } finally { eng.stop(); }
});

test('contrôleur : « Part vers » avec une source absente : « SOURCE ? », jamais une autre source', async () => {
  const { eng, ud, ctl } = await setupRoute({ source: '9', sourceName: 'Inconnue', sourceKey: 'Inconnue', dest: 'vocal' });
  try {
    assert.ok(Buffer.from(ud.last('r1').data.split(',')[1], 'base64').toString('utf8').includes('SOURCE ?'));
    await ctl.onPress(msg('route', 'r1'));
  } finally { eng.stop(); }
});


// ================================================================ soundboard 0.38 — plugin v0.11
test('icône de pad 0.38 : barre de progression seulement en lecture, points de destination, boucle', () => {
  const dec = (u) => Buffer.from(u.split(',')[1], 'base64').toString('utf8');
  const play = dec(padIcon({ name: 'A', playing: true, progress: 0.5, dests: { head: true, stream: true, obs: false } }));
  assert.ok(play.includes('width="70"'), 'barre à moitié');
  assert.ok(!dec(padIcon({ name: 'A', playing: false, progress: 0.5 })).includes('width="70"'));
  const circles = (svg) => (svg.match(/<circle cx="\d+" cy="187"/g) || []).length;
  assert.equal(circles(dec(padIcon({ name: 'A', dests: { head: true, stream: true, obs: true } }))), 2);              // sans sortie Live : deux points
  assert.equal(circles(dec(padIcon({ name: 'A', dests: { head: true, stream: true, obs: true }, obsOn: true }))), 3);
  assert.equal(circles(dec(padIcon({ name: 'A' }))), 0);                                                                // moteur d'avant la 0.38 : pas de points
  assert.ok(dec(padIcon({ name: 'A', loop: true })).includes('∞') && !dec(padIcon({ name: 'A' })).includes('∞'));
  assert.notEqual(padIcon({ name: 'A', dests: { head: true, stream: true, obs: true }, obsOn: true }), padIcon({ name: 'A', dests: { head: false, stream: true, obs: true }, obsOn: true }));
  assert.ok(!dec(padRouteIcon({ padName: '<i>x</i>' })).includes('<i>'));
  assert.notEqual(padRouteIcon({ dest: 'head' }), padRouteIcon({ dest: 'vocal' })); assert.notEqual(padRouteIcon({ dest: 'live' }), padRouteIcon({ dest: 'vocal' }));
  assert.notEqual(padRouteIcon({ on: true }), padRouteIcon({ on: false }));
  assert.notEqual(padStepIcon({ dir: 'up' }), padStepIcon({ dir: 'down' }));
});

test('réglages 0.38 : sortie du pad et bornes du volume', () => {
  assert.equal(L.cleanSettings({ padDest: 'live' }).padDest, 'live'); assert.equal(L.cleanSettings({ padDest: 'n\'importe quoi' }).padDest, 'head'); assert.equal(L.cleanSettings({ padDest: '__proto__' }).padDest, 'head');
  assert.equal(L.padDestField('head'), 'to_head'); assert.equal(L.padDestField('vocal'), 'to_stream'); assert.equal(L.padDestField('live'), 'to_obs');
  assert.equal(L.clampPadDb(50), 6); assert.equal(L.clampPadDb(-80), -30); assert.equal(L.clampPadDb(-3.26), -3.5);
});

test('contrôleur : « où il sort » — la touche bascule Casque / Vocal et affiche l\'état réel', async () => {
  const { eng, ud, ctl } = await setupPad({ padDest: 'head' }, 'padroute');
  try {
    assert.equal(ud.last('p1').text, 'ACTIF');
    await ctl.onPress(msg('padroute', 'p1'));
    assert.equal(ud.last('p1').text, 'COUPÉ');
    await ctl.tick(); assert.equal(ud.last('p1').text, 'COUPÉ');                     // le moteur confirme
    const pads = (await (await fetch(`http://127.0.0.1:${eng.port}/v1/pads`, { headers: { 'X-Soriq-Token': TOKEN } })).json()).pads;
    assert.equal(pads.find((p) => p.name === 'Klaxon').to_head, false); assert.equal(pads.find((p) => p.name === 'Klaxon').to_stream, true);   // seul le casque a changé, les autres pads aussi
    assert.equal(pads.find((p) => p.name === 'Jingle long').to_head, true);
    await sleep(260); await ctl.onPress(msg('padroute', 'p1')); assert.equal(ud.last('p1').text, 'ACTIF');
  } finally { eng.stop(); }
});

test('contrôleur : « où il sort » vers Live — refusé sans sortie Live (rien envoyé), actif avec', async () => {
  const a = await setupPad({ padDest: 'live' }, 'padroute');
  try {
    const before = ud_data(a.ud);
    await a.ctl.onPress(msg('padroute', 'p1'));
    assert.equal(a.ud.last('p1').text, '');                                          // alerte « pas de Live »
    assert.equal(ud_data(a.ud), before);
    const r = await (await fetch(`http://127.0.0.1:${a.eng.port}/v1/pads`, { headers: { 'X-Soriq-Token': TOKEN } })).json();
    assert.equal(r.pads.find((p) => p.name === 'Klaxon').to_obs, true);                // pas touché
  } finally { a.eng.stop(); }
  const b = await setupPad({ padDest: 'live' }, 'padroute', false, { SORIQ_FAKE_OBS: '1' });
  try {
    assert.equal(b.ud.last('p1').text, 'ACTIF');
    await b.ctl.onPress(msg('padroute', 'p1'));
    assert.equal(b.ud.last('p1').text, 'COUPÉ');
    const r = await (await fetch(`http://127.0.0.1:${b.eng.port}/v1/pads`, { headers: { 'X-Soriq-Token': TOKEN } })).json();
    assert.equal(r.obs_on, true); assert.equal(r.pads.find((p) => p.name === 'Klaxon').to_obs, false);
  } finally { b.eng.stop(); }
});
function ud_data(ud) { return ud.last('p1').data; }

test('contrôleur : volume du pad + / − — pas fixe, borné à +6 / −30 dB, seul ce pad change', async () => {
  const up = await setupPad({ step: '2', dir: 'up' }, 'padstep');
  try {
    assert.equal(up.ud.last('p1').text, '0.0 dB');
    let t = 0;
    for (let i = 0; i < 5; i++) { await up.ctl.onPress(msg('padstep', 'p1')); await sleep(260); }
    assert.equal(up.ud.last('p1').text, '+6.0 dB');                                  // 5 × 2 dB = 10 → borné à +6
    const pads = (await (await fetch(`http://127.0.0.1:${up.eng.port}/v1/pads`, { headers: { 'X-Soriq-Token': TOKEN } })).json()).pads;
    assert.equal(pads.find((p) => p.name === 'Klaxon').gain_db, 6); assert.equal(pads.find((p) => p.name === 'Jingle long').gain_db, 0);
  } finally { up.eng.stop(); }
  const down = await setupPad({ step: '12', dir: 'down' }, 'padstep');
  try {
    for (let i = 0; i < 4; i++) { await down.ctl.onPress(msg('padstep', 'p1')); await sleep(260); }
    assert.equal(down.ud.last('p1').text, '-30.0 dB');
  } finally { down.eng.stop(); }
});

test('contrôleur : pad retiré dans Soriq — les touches pad / où il sort / volume affichent « PAD ? », sans toucher à un autre son', async () => {
  const { eng, ud, ctl } = await setupPad({ padName: 'Son supprimé', pad: '1', padDest: 'head' }, 'padroute');
  try {
    const d = ud.last('p1').data;
    await ctl.onPress(msg('padroute', 'p1'));
    assert.equal(ud.last('p1').data, d);
    const pads = (await (await fetch(`http://127.0.0.1:${eng.port}/v1/pads`, { headers: { 'X-Soriq-Token': TOKEN } })).json()).pads;
    assert.ok(pads.every((p) => p.to_head === true));
  } finally { eng.stop(); }
});

test('contrôleur : moteur 0.38 (pas d\'obs_on dans /v1/pads) — la sortie Live est lue dans l\'état, au plus toutes les 2 s', async () => {
  let t = 0, stateCalls = 0;
  const pads = [{ id: 0, name: 'Klaxon', seconds: 0.3, playing: false, progress: 0, gain_db: 0, to_head: true, to_stream: true, to_obs: true, loop: false }];
  const client = {
    configure() {}, pads: async () => ({ ok: true, data: { pads } }),
    state: async () => { stateCalls++; return { ok: true, data: { sources: [], master: { obs_on: true } } }; },
    setPad: async (id, f) => { pads[0].to_obs = !pads[0].to_obs; return { ok: true, data: { ...pads[0] } }; },
  };
  const ud = fakeDeck(); const ctl = new SoriqController({ ud, client, now: () => t });
  ctl.onAdd(msg('padroute', 'p1', { pad: '0', padName: 'Klaxon', padDest: 'live' }));
  await ctl.tick();
  assert.equal(ud.last('p1').text, 'ACTIF'); assert.equal(stateCalls, 1);
  t = 500; await ctl.tick(); t = 1500; await ctl.tick(); assert.equal(stateCalls, 1);         // pas à chaque tour
  t = 2500; await ctl.tick(); assert.equal(stateCalls, 2);
  t = 3000; await ctl.onPress(msg('padroute', 'p1')); assert.equal(ud.last('p1').text, 'COUPÉ');
});

// ================================================================ plugin v0.12 — volume général, limiteur / renfort casque, VST3, tout couper
const slots = (...st) => ({ max: 4, slots: [0, 1, 2, 3].map((i) => ({ i, state: st[i] ?? 'empty', name: st[i] === 'ok' ? `Plugin ${i}` : '', on: true })) });
const fakeEngine = (over = {}) => {
  const calls = [];
  const st = { sources: [{ id: 0, name: 'Micro', head_db: 0, stream_db: 0, head_mute: false, stream_mute: false }, { id: 1, name: 'Jeu', head_db: -6, stream_db: -6, head_mute: true, stream_mute: false }], master: { limiter_on: true, out_head_db: -3, out_stream_db: 0, out_obs_db: 0, obs_on: false, head_bass_on: false, head_level_on: true } };
  const vst = slots('ok', 'empty', 'error', 'loading');
  const client = {
    configure() {}, calls, st, vst,
    state: async () => ({ ok: true, data: st }), vst: async () => ({ ok: true, data: vst }),
    setMaster: async (f) => { calls.push(['master', f]); for (const [k, v] of Object.entries(f)) st.master[k] = v === 'toggle' ? !st.master[k] : v; return { ok: true, data: { ...st.master } }; },
    setSends: async (id, f) => { calls.push(['sends', id, f]); Object.assign(st.sources[id], f); return { ok: true, data: { ...st.sources[id] } }; },
    setVstSlot: async (i, f) => { calls.push(['vst', i, f]); vst.slots[i].on = !vst.slots[i].on; return { ok: true, data: vst }; },
    ...over,
  };
  return client;
};

test('v0.12 logique : bornes du volume général, interrupteurs, emplacements VST3, « tout coupé »', () => {
  assert.equal(L.clampMasterDb(99), 12); assert.equal(L.clampMasterDb(-99), -60); assert.equal(L.clampMasterDb('x'), 0);
  assert.equal(L.formatMasterDb(3), '+3.0 dB'); assert.equal(L.formatMasterDb(-60), '-60.0 dB');
  assert.equal(L.masterFraction(-60), 0); assert.equal(L.masterFraction(12), 1);
  const m = new L.MasterModel({ step: 5, now: () => 0 });
  assert.equal(m.rotate(1), false); m.sync(10); m.rotate(1); assert.equal(m.take(), 12); assert.equal(m.take(), null);   // plafond du moteur : +12
  m.db = -58; m.rotate(-1); assert.equal(m.db, -60);                                                                // pas de « silence » spécial : le moteur s'arrête à -60
  const s = L.cleanSettings({ out: 'autre', toggle: 'x', slot: '9' }); assert.deepEqual([s.out, s.toggle, s.slot], ['head', 'limiter', 0]);
  const t = L.cleanSettings({ out: 'live', toggle: 'bass', slot: '3' }); assert.deepEqual([t.out, t.toggle, t.slot], ['live', 'bass', 3]);
  assert.deepEqual([L.masterOutField('vocal'), L.masterOutField('zzz'), L.masterToggleField('level'), L.masterToggleField('zzz')], ['out_stream_db', 'out_head_db', 'head_level_on', 'limiter_on']);
  assert.deepEqual(['ok', 'error', 'loading', 'empty'].map((x) => L.vstSlotStatus({ state: x })), ['ok', 'error', 'loading', 'empty']); assert.equal(L.vstSlotStatus(undefined), 'missing');
  assert.equal(L.allCut([]), false); assert.equal(L.allCut([{ head_mute: true, stream_mute: true }, { head_mute: true, stream_mute: false }]), false); assert.equal(L.allCut([{ head_mute: true, stream_mute: true }]), true);
});

test('v0.12 icônes : états distincts, rien d\'injecté', () => {
  assert.notEqual(masterIcon({ out: 'head', db: -20 }), masterIcon({ out: 'head', db: 6 }));
  assert.notEqual(masterIcon({ out: 'head' }), masterIcon({ out: 'vocal' })); assert.notEqual(masterIcon({ out: 'vocal' }), masterIcon({ out: 'live' }));
  assert.notEqual(masterStepIcon({ dir: 'up' }), masterStepIcon({ dir: 'down' }));
  for (const w of ['limiter', 'bass', 'level']) assert.notEqual(masterToggleIcon({ what: w, on: true }), masterToggleIcon({ what: w, on: false }));
  assert.notEqual(masterToggleIcon({ what: 'bass', on: true }), masterToggleIcon({ what: 'level', on: true }));
  assert.notEqual(vstIcon({ status: 'ok', on: true }), vstIcon({ status: 'ok', on: false })); assert.notEqual(vstIcon({ status: 'empty' }), vstIcon({ status: 'error' }));
  const dec = (u) => Buffer.from(u.split(',')[1], 'base64').toString('utf8');
  assert.ok(!dec(vstIcon({ name: '<b>x</b>' })).includes('<b>'));
  assert.ok(dec(vstIcon({ slot: 2, status: 'ok' })).includes('VST3 · 3'));
  assert.notEqual(cutAllIcon({ cut: true }), cutAllIcon({ cut: false }));
  assert.notEqual(masterIcon({ problem: 'no_master' }), masterIcon({ problem: 'no_live' })); assert.notEqual(vstIcon({ problem: 'no_vst' }), vstIcon({ problem: 'wait' }));
});

test('v0.12 contrôleur : volume général — la molette règle toute la sortie, envoi groupé, appui = 0 dB', async () => {
  const client = fakeEngine(); const ud = fakeDeck(); const ctl = new SoriqController({ ud, client });
  ctl.onAdd(msg('master', 'm1', { out: 'head', step: '2' })); await ctl.tick();
  assert.equal(ud.last('m1').text, '-3.0 dB');
  ctl.onRotate(msg('master', 'm1'), -1, false); ctl.onRotate(msg('master', 'm1'), -1, false); ctl.onRotate(msg('master', 'm1'), 1, true);   // -2, -2, +0.5
  assert.equal(ud.last('m1').text, '-6.5 dB');
  await sleep(120);
  assert.deepEqual(client.calls, [['master', { out_head_db: -6.5 }]]);                       // un seul envoi, seule cette sortie change
  assert.equal(client.st.master.out_stream_db, 0);
  await ctl.onPress(msg('master', 'm1')); assert.deepEqual(client.calls.at(-1), ['master', { out_head_db: 0 }]); assert.equal(ud.last('m1').text, '0.0 dB');
});

test('v0.12 contrôleur : volume général + / - — pas fixe, bornes -60 / +12', async () => {
  const client = fakeEngine(); const ud = fakeDeck(); const ctl = new SoriqController({ ud, client });
  ctl.onAdd(msg('masterstep', 'u', { out: 'vocal', dir: 'up', step: '5' })); ctl.onAdd(msg('masterstep', 'd', { out: 'vocal', dir: 'down', step: '5' })); await ctl.tick();
  await ctl.onPress(msg('masterstep', 'u')); await sleep(20); assert.equal(client.st.master.out_stream_db, 5);
  await sleep(300); await ctl.onPress(msg('masterstep', 'u')); await sleep(20); await sleep(300); await ctl.onPress(msg('masterstep', 'u')); await sleep(20);
  assert.equal(client.st.master.out_stream_db, 12);                                         // plafond
  await sleep(300); await ctl.onPress(msg('masterstep', 'd')); await sleep(20); assert.equal(client.st.master.out_stream_db, 7);
});

test('v0.12 contrôleur : volume Live sans 2e câble — « 2E CÂBLE ? », rien n\'est envoyé ; avec le câble, ça marche', async () => {
  const client = fakeEngine(); const ud = fakeDeck(); const ctl = new SoriqController({ ud, client });
  ctl.onAdd(msg('master', 'l', { out: 'live' })); await ctl.tick();
  assert.equal(ud.last('l').data, masterIcon({ out: 'live', problem: 'no_live' }));
  ctl.onRotate(msg('master', 'l'), 1, false); await ctl.onPress(msg('master', 'l')); await sleep(100);
  assert.equal(client.calls.length, 0);
  client.st.master.obs_on = true; await ctl.tick(); ctl.onRotate(msg('master', 'l'), 1, false); await sleep(100);
  assert.deepEqual(client.calls, [['master', { out_obs_db: 2 }]]);
});

test('v0.12 contrôleur : limiteur et renfort casque — un appui bascule, la touche montre l\'état réel', async () => {
  const client = fakeEngine(); const ud = fakeDeck(); const ctl = new SoriqController({ ud, client });
  ctl.onAdd(msg('mastertoggle', 'a', { toggle: 'limiter' })); ctl.onAdd(msg('mastertoggle', 'b', { toggle: 'bass' })); ctl.onAdd(msg('mastertoggle', 'c', { toggle: 'level' })); await ctl.tick();
  assert.deepEqual(['a', 'b', 'c'].map((c) => ud.last(c).text), ['ACTIF', 'COUPÉ', 'ACTIF']);
  await ctl.onPress(msg('mastertoggle', 'a')); await ctl.onPress(msg('mastertoggle', 'b')); await ctl.onPress(msg('mastertoggle', 'c'));
  assert.deepEqual(client.calls, [['master', { limiter_on: 'toggle' }], ['master', { head_bass_on: 'toggle' }], ['master', { head_level_on: 'toggle' }]]);
  assert.deepEqual(['a', 'b', 'c'].map((c) => ud.last(c).text), ['COUPÉ', 'ACTIF', 'COUPÉ']);
});

test('v0.12 contrôleur : moteur sans réglages généraux (ancien) — « MOTEUR trop ancien », rien n\'est envoyé', async () => {
  const client = fakeEngine(); delete client.st.master; const ud = fakeDeck(); const ctl = new SoriqController({ ud, client });
  ctl.onAdd(msg('master', 'm')); ctl.onAdd(msg('mastertoggle', 't')); await ctl.tick();
  assert.equal(ud.last('m').data, masterIcon({ problem: 'no_master' })); assert.equal(ud.last('t').data, masterToggleIcon({ problem: 'no_master' }));
  ctl.onRotate(msg('master', 'm'), 1, false); await ctl.onPress(msg('master', 'm')); await ctl.onPress(msg('mastertoggle', 't')); await sleep(100);
  assert.equal(client.calls.length, 0);
});

test('v0.12 contrôleur : plugins VST3 — bascule un plugin chargé ; vide / erreur / chargement : rien d\'envoyé et la touche le dit', async () => {
  const client = fakeEngine(); const ud = fakeDeck(); const ctl = new SoriqController({ ud, client });
  for (let i = 0; i < 4; i++) ctl.onAdd(msg('vst', `v${i}`, { slot: String(i) }));
  await ctl.tick();
  assert.deepEqual([0, 1, 2, 3].map((i) => ud.last(`v${i}`).text), ['ACTIF', 'VIDE', 'ERREUR', '…']);
  for (let i = 0; i < 4; i++) { await ctl.onPress(msg('vst', `v${i}`)); await sleep(260); }
  assert.deepEqual(client.calls, [['vst', 0, { on: 'toggle' }]]);                             // seul l'emplacement chargé a reçu un ordre
  assert.equal(ud.last('v0').text, 'COUPÉ');
});

test('v0.12 contrôleur : moteur sans VST3 — « VST3 ? indisponible », rien n\'est envoyé', async () => {
  const client = fakeEngine({ vst: async () => ({ ok: false, reason: 'bad_request', status: 404 }) }); const ud = fakeDeck(); const ctl = new SoriqController({ ud, client });
  ctl.onAdd(msg('vst', 'v', { slot: '0' })); await ctl.tick();
  assert.equal(ud.last('v').data, vstIcon({ slot: 0, problem: 'no_vst' }));
  await ctl.onPress(msg('vst', 'v')); assert.equal(client.calls.length, 0);
});

test('v0.12 contrôleur : tout couper — coupe tout, puis remet chaque source comme avant (même une source déjà coupée)', async () => {
  const client = fakeEngine(); const ud = fakeDeck(); const ctl = new SoriqController({ ud, client });
  ctl.onAdd(msg('cutall', 'x')); await ctl.tick();
  assert.equal(ud.last('x').text, 'PRÊT');
  await ctl.onPress(msg('cutall', 'x'));
  assert.deepEqual(client.st.sources.map((s) => [s.head_mute, s.stream_mute]), [[true, true], [true, true]]); assert.equal(ud.last('x').text, 'COUPÉ');
  await sleep(300); await ctl.onPress(msg('cutall', 'x'));
  assert.deepEqual(client.st.sources.map((s) => [s.head_mute, s.stream_mute]), [[false, false], [true, false]]);   // « Jeu » était déjà coupé dans le casque : il le reste
  assert.equal(ud.last('x').text, 'PRÊT');
});

test('v0.12 contre le VRAI moteur : volume général, limiteur, tout couper', async () => {
  const eng = await startEngine(); const ud = fakeDeck();
  const client = new SoriqClient({ dir: await tokenDir(), port: eng.port, ...noHome, timeoutMs: 800 }); const ctl = new SoriqController({ ud, client });
  try {
    ctl.onAdd(msg('master', 'm', { out: 'vocal', step: '2' })); ctl.onAdd(msg('mastertoggle', 't', { toggle: 'limiter' })); ctl.onAdd(msg('mastertoggle', 'b', { toggle: 'bass' })); ctl.onAdd(msg('cutall', 'x'));
    await ctl.tick();
    ctl.onRotate(msg('master', 'm'), -1, false); await sleep(150);
    let st = (await client.state()).data; assert.equal(st.master.out_stream_db, -2); assert.equal(st.master.out_head_db, 0);
    const lim = st.master.limiter_on, bass = st.master.head_bass_on;
    await ctl.onPress(msg('mastertoggle', 't')); await ctl.onPress(msg('mastertoggle', 'b'));
    st = (await client.state()).data; assert.equal(st.master.limiter_on, !lim); assert.equal(st.master.head_bass_on, !bass);
    assert.equal(ud.last('t').text, st.master.limiter_on ? 'ACTIF' : 'COUPÉ');
    await ctl.onPress(msg('cutall', 'x')); st = (await client.state()).data;
    assert.ok(st.sources.every((s) => s.head_mute && s.stream_mute)); assert.equal(ud.last('x').text, 'COUPÉ');
    await sleep(300); await ctl.onPress(msg('cutall', 'x')); st = (await client.state()).data;
    assert.ok(st.sources.every((s) => !s.head_mute && !s.stream_mute));
  } finally { eng.stop(); }
});

test('v0.12 contre le VRAI moteur : VST3 — plugin chargé, allumé / éteint depuis la touche', { skip: !existsSync(VST_DIR) }, async () => {
  const cfg = await mkdtemp(path.join(os.tmpdir(), 'soriq-vst-')); const eng = await startEngine(TOKEN, { SORIQ_VST_DIR: VST_DIR, SORIQ_VST_CFG: `${cfg}/` }); const ud = fakeDeck();
  const client = new SoriqClient({ dir: await tokenDir(), port: eng.port, ...noHome, timeoutMs: 1500 }); const ctl = new SoriqController({ ud, client });
  try {
    ctl.onAdd(msg('vst', 'v0', { slot: '0' })); ctl.onAdd(msg('vst', 'v1', { slot: '1' })); await ctl.tick();
    assert.deepEqual([ud.last('v0').text, ud.last('v1').text], ['VIDE', 'VIDE']);
    await client.request('POST', `/v1/vst/slots/0?path=${encodeURIComponent(`${VST_DIR}/adelay.vst3`)}&on=1`);
    for (let i = 0; i < 40 && ud.last('v0').text !== 'ACTIF'; i++) { await sleep(250); await ctl.tick(); }
    assert.equal(ud.last('v0').text, 'ACTIF');
    await ctl.onPress(msg('vst', 'v0')); assert.equal(ud.last('v0').text, 'COUPÉ'); assert.equal((await client.vst()).data.slots[0].on, false);
    await sleep(300); await ctl.onPress(msg('vst', 'v1')); assert.equal((await client.vst()).data.slots[1].on, true);   // emplacement vide : l'état du moteur n'a pas bougé
  } finally { eng.stop(); }
});
