// Test manuel des inspecteurs dans un vrai navigateur (Chromium), avec un faux Ulanzi Studio (WebSocket).
// Lancer : node test/inspector.chromium.mjs   (nécessite playwright ; variable CHROME facultative) — ne fait pas partie de « node --test ».
import { chromium } from 'playwright';
import { WebSocketServer } from 'ws';
import assert from 'node:assert/strict';
import path from 'node:path';
const PLUG = path.resolve(path.dirname(new URL(import.meta.url).pathname), '..');
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
const b = await chromium.launch({ executablePath: process.env.CHROME || undefined, args: ['--allow-file-access-from-files'] });
let failures = 0; const check = (c, m) => { if (!c) { failures++; console.log('ÉCHEC :', m); } else console.log('ok :', m); };

async function open(type, port, param, reply) {
  const wss = new WebSocketServer({ host: '127.0.0.1', port }); let sock; const got = [];
  wss.on('connection', (ws) => { sock = ws; ws.on('message', (d) => got.push(JSON.parse(String(d)))); });
  const p = await b.newPage({ viewport: { width: 420, height: 520 } });
  const errors = []; p.on('pageerror', (e) => errors.push(String(e))); p.on('console', (m) => { if (m.type() === 'error') errors.push(m.text()); });
  await p.goto(`file://${PLUG}/property-inspector/${type}/inspector.html?port=${port}&uuid=com.ulanzi.ulanzistudio.soriq.${type}&key=0_0&actionid=a1&mode=simulate`);
  await sleep(500);
  sock.send(JSON.stringify({ cmd: 'add', uuid: `com.ulanzi.ulanzistudio.soriq.${type}`, key: '0_0', actionid: 'a1', param }));
  await sleep(300);
  sock.send(JSON.stringify({ cmd: 'sendToPropertyInspector', payload: reply }));
  await sleep(400);
  return { p, got, errors, close: async () => { await p.close(); wss.close(); } };
}

// 1) inspecteur de pad : liste des pads, choix retrouvé par son nom, enregistrement du mode
const pads = [{ id: 0, name: 'Applaudissements' }, { id: 1, name: 'Klaxon' }, { id: 2, name: 'Jingle long' }];
let t = await open('pad', 20991, { pad: '0', padName: 'Klaxon', mode: 'toggle', port: '17900' }, { pads, problem: null });
check(await t.p.$$eval('#pad option', (o) => o.map((x) => x.textContent)).then((l) => l.join('|')) === '0 — Applaudissements|1 — Klaxon|2 — Jingle long', 'pad : les 3 pads sont listés');
check(await t.p.$eval('#pad', (s) => s.value) === '1', 'pad : « Klaxon » est sélectionné (retrouvé par son nom, pas par le numéro 0 enregistré)');
check(await t.p.$eval('#mode', (s) => s.value) === 'toggle', 'pad : le mode enregistré est restauré');
check((await t.p.textContent('#hint')).includes('3 pad(s) trouvé(s)'), 'pad : message « 3 pad(s) trouvé(s) »');
await t.p.selectOption('#pad', '2'); await t.p.selectOption('#mode', 'ignore'); await sleep(500);
const saved = t.got.filter((m) => m.cmd === 'paramfromplugin').at(-1)?.param;
check(saved && saved.padName === 'Jingle long' && saved.pad === '2' && saved.mode === 'ignore', `pad : réglages enregistrés (${JSON.stringify(saved && { pad: saved.pad, padName: saved.padName, mode: saved.mode })})`);
check(t.got.some((m) => m.cmd === 'sendToPlugin' && m.payload?.ask === 'pads'), 'pad : demande « pads » envoyée au service (et non « sources »)');
await t.p.screenshot({ path: '/tmp/pi_pad.png' }); check(t.errors.length === 0, `pad : aucune erreur dans la console (${t.errors.join(' ; ')})`); await t.close();

// 2) moteur ancien / sans pads
t = await open('pad', 20992, { pad: '1', padName: 'Klaxon', mode: 'restart' }, { pads: [], problem: 'old_engine' });
check((await t.p.textContent('#hint')).includes('Soriq 0.38'), 'pad : moteur ancien → message clair');
check((await t.p.$eval('#pad', (s) => s.selectedOptions[0].textContent)).includes('Klaxon (hors ligne)'), 'pad : le choix enregistré reste visible hors ligne');
await t.close();
t = await open('pad', 20993, {}, { pads: [], problem: null });
check((await t.p.textContent('#hint')).includes('Ajouter des sons'), 'pad : aucun pad → explique comment ajouter des sons'); await t.close();

// 3) « tout arrêter » : pas de liste, juste l'état du moteur
t = await open('stopall', 20994, { port: '17900' }, { pads, problem: null });
check((await t.p.textContent('#hint')).includes('3 pad(s) trouvé(s)') && (await t.p.$('#pad')) === null, 'stopall : indique les pads trouvés, sans liste à choisir');
check(t.errors.length === 0, 'stopall : aucune erreur dans la console'); await t.close();

// 3b) « redémarrer » : pas de liste, explique le double appui et dit si le moteur répond
t = await open('restart', 21010, { port: '17900' }, { sources: [{ id: 0, name: 'Microphone (fifine SC3)' }], problem: null });
check((await t.p.textContent('body')).includes('CONFIRMER ?') && (await t.p.$('#source')) === null && (await t.p.$('#pad')) === null, 'restart : explique le double appui, sans liste à choisir');
check((await t.p.textContent('#hint')).includes('1 source(s) trouvé(s)'), 'restart : indique que le moteur répond');
check(t.errors.length === 0, 'restart : aucune erreur dans la console'); await t.close();
t = await open('restart', 21011, {}, { sources: [], problem: 'engine_off' });
check((await t.p.textContent('#hint')).includes('Moteur éteint'), 'restart : moteur éteint → message clair'); await t.close();

t = await open('restartaudio', 21012, { port: '17900' }, { sources: [{ id: 0, name: 'Microphone (fifine SC3)' }], problem: null });
check((await t.p.textContent('body')).includes('Un seul appui') && (await t.p.$('#source')) === null, 'restartaudio : explique le geste, sans liste à choisir');
check((await t.p.textContent('#hint')).includes('1 source(s) trouvé(s)'), 'restartaudio : indique que le moteur répond');
check(t.errors.length === 0, 'restartaudio : aucune erreur dans la console'); await t.close();

// 4) les 3 inspecteurs existants marchent toujours (sources)
for (const [i, type] of ['fader', 'mute', 'step'].entries()) {
  t = await open(type, 20995 + i, { source: '1', sourceName: 'Bip de test 444 Hz', path: 'stream' }, { sources: [{ id: 0, name: 'Microphone (fifine SC3)' }, { id: 1, name: 'Bip de test 444 Hz' }, { id: 2, name: 'Soundboard' }], problem: null });
  check(await t.p.$eval('#source', (s) => s.value) === '1' && await t.p.$eval('#path', (s) => s.value) === 'stream', `${type} : source retrouvée par son nom, sortie restaurée`);
  check(t.got.some((m) => m.cmd === 'sendToPlugin' && m.payload?.ask === 'sources'), `${type} : demande « sources »`);
  check(t.errors.length === 0, `${type} : aucune erreur dans la console`); await t.close();
}
// 5) inspecteur « Effet » : source retrouvée par son nom, effet choisi enregistré
t = await open('fx', 20999, { source: '1', sourceName: 'Bip de test 444 Hz', effect: 'eq' }, { sources: [{ id: 0, name: 'Microphone (fifine SC3)' }, { id: 1, name: 'Bip de test 444 Hz' }, { id: 2, name: 'Soundboard' }], problem: null });
check(await t.p.$eval('#source', (s) => s.value) === '1' && await t.p.$eval('#effect', (s) => s.value) === 'eq', 'fx : source retrouvée par son nom, effet restauré');
check((await t.p.$$eval('#effect option', (o) => o.map((x) => x.value))).join() === 'nr,gate,eq,comp,voice,reverb,echo,monitor,voicemonitor', 'fx : les 9 effets sont proposés (voix nette, anti-bruit, égaliseur, compresseur, voix, réverb, écho, écoute des effets, écoute de la voix changée)');
await t.p.selectOption('#effect', 'nr'); await sleep(500);
const sfx = t.got.filter((m) => m.cmd === 'paramfromplugin').at(-1)?.param;
check(sfx && sfx.effect === 'nr' && sfx.sourceName === 'Bip de test 444 Hz', `fx : effet enregistré (${JSON.stringify(sfx && { effect: sfx.effect, sourceName: sfx.sourceName })})`);
check((await t.p.$('#path')) === null, 'fx : pas de choix casque/stream (un effet agit sur le chemin qui lui est propre)');
await t.p.screenshot({ path: '/tmp/pi_fx.png' }); check(t.errors.length === 0, `fx : aucune erreur dans la console (${t.errors.join(' ; ')})`); await t.close();
// 6) inspecteur « Voix (préréglage) » : préréglage restauré, quatre choix, choix enregistré avec le nom de la source
t = await open('voicepre', 21001, { source: '1', sourceName: 'Bip de test 444 Hz', preset: 'grave' }, { sources: [{ id: 0, name: 'Microphone (fifine SC3)' }, { id: 1, name: 'Bip de test 444 Hz' }, { id: 2, name: 'Soundboard' }] });
check(await t.p.$eval('#source', (s) => s.value) === '1' && await t.p.$eval('#preset', (s) => s.value) === 'grave', 'voicepre : source retrouvée par son nom, préréglage restauré');
check((await t.p.$$eval('#preset option', (o) => o.map((x) => x.value))).join() === 'femme,grave,tresgrave,off', 'voicepre : les 4 préréglages sont proposés (femme, homme grave, très grave, voix normale)');
await t.p.selectOption('#preset', 'tresgrave'); await sleep(500);
const sv = t.got.filter((m) => m.cmd === 'paramfromplugin').at(-1)?.param;
check(sv && sv.preset === 'tresgrave' && sv.sourceName === 'Bip de test 444 Hz', `voicepre : préréglage enregistré (${JSON.stringify(sv && { preset: sv.preset, sourceName: sv.sourceName })})`);
check((await t.p.$('#effect')) === null && (await t.p.$('#path')) === null, 'voicepre : pas de choix d\'effet ni casque/stream');
check(t.errors.length === 0, `voicepre : aucune erreur dans la console (${t.errors.join(' ; ')})`); await t.close();
// 7) inspecteurs « Pad : où il sort » et « Pad : volume + / − » (soundboard 0.38)
t = await open('padroute', 21002, { pad: '0', padName: 'Klaxon', padDest: 'live', port: '17900' }, { pads, problem: null });
check(await t.p.$eval('#pad', (s) => s.value) === '1' && await t.p.$eval('#padDest', (s) => s.value) === 'live', 'padroute : pad retrouvé par son nom, sortie « Live » restaurée');
check((await t.p.$$eval('#padDest option', (o) => o.map((x) => x.value))).join() === 'head,vocal,live', 'padroute : trois sorties proposées (casque, vocal, live)');
check((await t.p.$('#mode')) === null, 'padroute : pas de choix « si on rappuie »');
await t.p.selectOption('#padDest', 'vocal'); await sleep(500);
const sr = t.got.filter((m) => m.cmd === 'paramfromplugin').at(-1)?.param;
check(sr && sr.padDest === 'vocal' && sr.padName === 'Klaxon', `padroute : réglages enregistrés (${JSON.stringify(sr && { padDest: sr.padDest, padName: sr.padName })})`);
check(t.got.some((m) => m.cmd === 'sendToPlugin' && m.payload?.ask === 'pads'), 'padroute : demande « pads » envoyée');
check(t.errors.length === 0, `padroute : aucune erreur dans la console (${t.errors.join(' ; ')})`); await t.close();
t = await open('padstep', 21003, { pad: '2', padName: 'Jingle long', dir: 'down', step: '3', port: '17900' }, { pads, problem: null });
check(await t.p.$eval('#pad', (s) => s.value) === '2' && await t.p.$eval('#dir', (s) => s.value) === 'down' && await t.p.$eval('#step', (s) => s.value) === '3', 'padstep : pad, sens et pas restaurés');
await t.p.selectOption('#dir', 'up'); await sleep(500);
const ss = t.got.filter((m) => m.cmd === 'paramfromplugin').at(-1)?.param;
check(ss && ss.dir === 'up' && ss.padName === 'Jingle long', `padstep : réglages enregistrés (${JSON.stringify(ss && { dir: ss.dir, padName: ss.padName })})`);
check(t.errors.length === 0, `padstep : aucune erreur dans la console (${t.errors.join(' ; ')})`); await t.close();
// 6) v0.12 : volume général, volume + / -, limiteur et renfort casque, plugins VST3, tout couper — pas de liste, réglages restaurés et enregistrés
{
  const eng = { sources: [{ id: 0, name: 'Microphone (fifine SC3)' }], problem: null };
  t = await open('master', 21020, { out: 'live', step: '3', port: '17900' }, eng);
  check(await t.p.$eval('#out', (s) => s.value) === 'live' && await t.p.$eval('#step', (s) => s.value) === '3' && (await t.p.$('#source')) === null, 'master : sortie et pas restaurés, sans liste de sources');
  check((await t.p.textContent('#hint')).includes('Moteur joignable'), 'master : dit que le moteur répond (pas « 1 source(s) trouvé(s) »)');
  await t.p.selectOption('#out', 'vocal'); await sleep(500);
  const sm = t.got.filter((m) => m.cmd === 'paramfromplugin').at(-1)?.param; check(sm && sm.out === 'vocal' && sm.step === '3', `master : sortie enregistrée (${JSON.stringify(sm && { out: sm.out, step: sm.step })})`);
  check(t.errors.length === 0, `master : aucune erreur dans la console (${t.errors.join(' ; ')})`); await t.close();
  t = await open('masterstep', 21021, { out: 'head', dir: 'down', step: '1' }, eng);
  check(await t.p.$eval('#out', (s) => s.value) === 'head' && await t.p.$eval('#dir', (s) => s.value) === 'down', 'masterstep : sortie et sens restaurés');
  check(t.errors.length === 0, 'masterstep : aucune erreur dans la console'); await t.close();
  t = await open('mastertoggle', 21022, { toggle: 'bass' }, eng);
  check(await t.p.$eval('#toggle', (s) => s.value) === 'bass' && (await t.p.$$eval('#toggle option', (o) => o.map((x) => x.value))).join() === 'limiter,bass,level', 'mastertoggle : les 3 interrupteurs, choix restauré');
  await t.p.selectOption('#toggle', 'level'); await sleep(500);
  const st2 = t.got.filter((m) => m.cmd === 'paramfromplugin').at(-1)?.param; check(st2 && st2.toggle === 'level', 'mastertoggle : choix enregistré');
  check(t.errors.length === 0, 'mastertoggle : aucune erreur dans la console'); await t.close();
  t = await open('vst', 21023, { slot: '2' }, eng);
  check(await t.p.$eval('#slot', (s) => s.value) === '2' && (await t.p.$$eval('#slot option', (o) => o.length)) === 4, 'vst : 4 emplacements, le 3e restauré');
  check(t.errors.length === 0, 'vst : aucune erreur dans la console'); await t.close();
  t = await open('cutall', 21024, { port: '17900' }, { sources: [], problem: 'engine_off' });
  check((await t.p.textContent('body')).includes('coupe toutes les sources') && (await t.p.textContent('#hint')).includes('Moteur éteint'), 'cutall : explique le geste, dit que le moteur est éteint');
  check(t.errors.length === 0, 'cutall : aucune erreur dans la console'); await t.close();
}
await b.close();
console.log(failures ? `${failures} échec(s)` : 'Tous les contrôles de l\'inspecteur passent.');
process.exit(failures ? 1 : 0);
