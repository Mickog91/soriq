// Logique pure (sans réseau, sans deck) des faders : bornes en dB, pas de molette, source choisie.
export const DB_MIN_UI = -60;   // bas de course : on envoie -90 (silence) au moteur
export const DB_MAX = 60;
export const DB_SILENCE = -90;
export const FINE_STEP = 0.5;   // molette enfoncée = pas fin

export const round1 = (x) => Math.round(x * 10) / 10;
export const clampUi = (db) => Math.min(DB_MAX, Math.max(DB_MIN_UI, db));
export const toEngineDb = (db) => (db <= DB_MIN_UI ? DB_SILENCE : db);
export const fromEngineDb = (db) => (db <= DB_MIN_UI ? DB_MIN_UI : Math.min(DB_MAX, db));
export const formatDb = (db) => (db <= DB_MIN_UI ? '-inf' : `${db > 0 ? '+' : ''}${round1(db).toFixed(1)} dB`);
// 0 = bas de course (-60 dB), 1 = +60 dB
export const levelFraction = (db) => (clampUi(db) - DB_MIN_UI) / (DB_MAX - DB_MIN_UI);

export function cleanStep(s, fallback = 2) {
  const n = Number(s);
  return Number.isFinite(n) && n >= 0.5 && n <= 12 ? n : fallback;
}

// touche « Part vers » : destination -> champ de routage de la source dans l'API du moteur
export const DEST_FIELDS = { vocal: 'to_stream', live: 'to_obs' };
export const destField = (d) => DEST_FIELDS[d === 'live' ? 'live' : 'vocal'];

export const PAD_MODES = ['restart', 'toggle', 'ignore'];
// touches « pad » du soundboard 0.38 : où sort le son (casque, vocal, live) et volume du pad
export const PAD_DEST_FIELDS = { head: 'to_head', vocal: 'to_stream', live: 'to_obs' };
export const cleanPadDest = (d) => (Object.hasOwn(PAD_DEST_FIELDS, d) ? d : 'head');
export const padDestField = (d) => PAD_DEST_FIELDS[cleanPadDest(d)];
export const PAD_DB_MIN = -30, PAD_DB_MAX = 6;
export const clampPadDb = (db) => Math.max(PAD_DB_MIN, Math.min(PAD_DB_MAX, Math.round(db * 2) / 2));
// le moteur sait-il gérer les destinations des pads ? (versions avant 0.38 : pas de to_obs)
export const padHasRoutes = (p) => !!p && typeof p.to_obs === 'boolean' && typeof p.to_head === 'boolean' && typeof p.to_stream === 'boolean';
export const cleanMode = (m) => (PAD_MODES.includes(m) ? m : 'restart');
// effets pilotables par la touche « Effet ». Chaque effet allumé s'entend dans le vocal et le live ; « monitor » = « m'entendre avec écho et réverb dans mon casque ».
export const EFFECTS = ['nr', 'gate', 'eq', 'comp', 'voice', 'reverb', 'echo', 'monitor', 'voicemonitor'];
export const FX_FIELDS = { monitor: 'fx_monitor_on', voicemonitor: 'fx_voice_monitor_on' };   // « m'entendre » : écho+réverb ; « m'entendre avec ma voix changée »
export const fxField = (effect) => FX_FIELDS[effect] ?? `${effect}_on`;   // nom du champ booléen dans l'API du moteur
// une touche réglée en v0.9 sur « Réverb casque » (reverb_head) devient « m'entendre avec écho et réverb » : c'est ce qui la remplace dans le moteur
export const cleanEffect = (e) => (EFFECTS.includes(e) ? e : e === 'reverb_head' ? 'monitor' : 'nr');

// touche « Voix (préréglage) » : hauteur et timbre en demi-tons, comme les boutons de la page du moteur
export const VOICE_PRESETS = {
  off: { on: false, pitch: 0, formant: 0, label: 'VOIX NORMALE' },
  femme: { on: true, pitch: 6, formant: 3, label: 'FEMME' },
  grave: { on: true, pitch: -4, formant: -1.5, label: 'HOMME GRAVE' },
  tresgrave: { on: true, pitch: -8, formant: -3, label: 'HOMME TRÈS GRAVE' },
};
export const cleanPreset = (p) => (Object.prototype.hasOwnProperty.call(VOICE_PRESETS, p) ? p : 'femme');
const near = (a, b) => typeof a === 'number' && Math.abs(a - b) < 0.01;
// ce préréglage est-il celui qui est actif dans le moteur ? (« voix normale » = changeur éteint)
export function voicePresetActive(fx, preset) {
  if (!fx || typeof fx.voice_on !== 'boolean') return false;
  const v = VOICE_PRESETS[cleanPreset(preset)];
  return v.on ? fx.voice_on && near(fx.voice_pitch_st, v.pitch) && near(fx.voice_formant_st, v.formant) : !fx.voice_on;
}
// ce qu'une pression envoie : un préréglage déjà actif se désactive (retour à la voix normale), sinon on l'applique
export function voicePressFields(fx, preset) {
  const p = cleanPreset(preset), v = VOICE_PRESETS[voicePresetActive(fx, p) ? 'off' : p];
  return { voice_on: v.on, voice_pitch_st: v.pitch, voice_formant_st: v.formant };
}

// touche « Égaliseur de piste » : mode « toggle » (allume / éteint) ou un préréglage (mêmes valeurs que la page du moteur)
const TEQ_FREQS = [100, 250, 1000, 4000, 10000];
export const TEQ_PRESETS = {
  boost: { gains: [8, 3, 0, 0, 0], label: 'BOOST BASSES' },
  basaigus: { gains: [6, 1, -2, 1, 5], label: 'BASSES + AIGUS' },
  voix: { gains: [-3, -1, 2, 4, 1], label: 'VOIX CLAIRE' },
  jeu: { gains: [1, -3, 0, 5, 2], label: 'JEU / PAS' },
  cinema: { gains: [5, 0, -1, 2, 4], label: 'CINÉMA' },
  douce: { gains: [2, 1, 0, -2, -3], label: 'MUSIQUE DOUCE' },
};
export const TEQ_MODES = ['toggle', ...Object.keys(TEQ_PRESETS)];
export const cleanTeqMode = (m) => (TEQ_MODES.includes(m) ? m : 'toggle');
// gain d'entrée du préréglage : la moitié du plus gros boost (au plus -6 dB), comme sur la page, pour que le boost ne sature pas
export const teqPreamp = (gains) => 0 - Math.min(6, Math.round(Math.max(0, ...gains)) / 2);
const hasTeq = (t) => !!t && typeof t.teq_on === 'boolean';
// ce préréglage est-il celui qui est actif ? (mode « toggle » : l'égaliseur est-il en marche)
export function teqModeActive(t, mode) {
  if (!hasTeq(t)) return false;
  const m = cleanTeqMode(mode);
  if (m === 'toggle') return t.teq_on;
  const p = TEQ_PRESETS[m];
  return t.teq_on && p.gains.every((g, i) => near(t[`teq_b${i + 1}_db`], g) && near(t[`teq_b${i + 1}_hz`], TEQ_FREQS[i])) && near(t.teq_preamp_db, teqPreamp(p.gains));
}
// ce qu'une pression envoie : « toggle » bascule ; un préréglage déjà actif éteint l'égaliseur (réglages gardés), sinon il s'applique et allume
export function teqPressFields(t, mode) {
  const m = cleanTeqMode(mode);
  if (m === 'toggle') return { teq_on: 'toggle' };
  if (teqModeActive(t, m)) return { teq_on: false };
  const p = TEQ_PRESETS[m], q = { teq_on: true, teq_preamp_db: teqPreamp(p.gains) };
  p.gains.forEach((g, i) => { q[`teq_b${i + 1}_db`] = g; q[`teq_b${i + 1}_hz`] = TEQ_FREQS[i]; });
  return q;
}

// ---- réglages généraux du moteur (POST /v1/master) -------------------------------------------------
// « Volume général » : le niveau de chaque sortie (casque, vocal, live), de -60 à +12 dB
export const MASTER_OUTS = { head: { field: 'out_head_db', label: 'CASQUE' }, vocal: { field: 'out_stream_db', label: 'VOCAL' }, live: { field: 'out_obs_db', label: 'LIVE' } };
export const cleanMasterOut = (o) => (Object.hasOwn(MASTER_OUTS, o) ? o : 'head');
export const masterOutField = (o) => MASTER_OUTS[cleanMasterOut(o)].field;
export const MASTER_DB_MIN = -60, MASTER_DB_MAX = 12;
export const clampMasterDb = (db) => Math.min(MASTER_DB_MAX, Math.max(MASTER_DB_MIN, round1(Number(db) || 0)));
export const formatMasterDb = (db) => `${db > 0 ? '+' : ''}${round1(db).toFixed(1)} dB`;
// part de la jauge : 0 = -60 dB, 1 = +12 dB
export const masterFraction = (db) => (clampMasterDb(db) - MASTER_DB_MIN) / (MASTER_DB_MAX - MASTER_DB_MIN);

// « Limiteur et renfort casque » : trois interrupteurs du moteur
export const MASTER_TOGGLES = {
  limiter: { field: 'limiter_on', label: 'LIMITEUR', name: 'Limiteur' },
  bass: { field: 'head_bass_on', label: 'BASSES CASQUE', name: 'Booster de basses' },
  level: { field: 'head_level_on', label: 'NIVEAU CASQUE', name: 'Niveau sonore égalisé' },
};
export const cleanMasterToggle = (t) => (Object.hasOwn(MASTER_TOGGLES, t) ? t : 'limiter');
export const masterToggleField = (t) => MASTER_TOGGLES[cleanMasterToggle(t)].field;

// ---- plugins VST3 (4 emplacements sur le micro) ----------------------------------------------------
export const VST_SLOTS = 4;
export const cleanVstSlot = (n) => { const i = Number(n); return Number.isInteger(i) && i >= 0 && i < VST_SLOTS ? i : 0; };
// ce que la touche montre d'un emplacement : 'empty' (rien de chargé), 'loading', 'error', 'ok' (chargé : allumé ou éteint)
export const vstSlotStatus = (slot) => (!slot ? 'missing' : ['ok', 'loading', 'error', 'empty'].includes(slot.state) ? slot.state : 'empty');

// ---- Tout couper : toutes les sources, casque ET vocal/live ----------------------------------------
export const allCut = (sources) => Array.isArray(sources) && sources.length > 0 && sources.every((x) => x.head_mute === true && x.stream_mute === true);

export function cleanSettings(raw = {}) {
  const id = Number(raw.source), padId = Number(raw.pad);
  return {
    pad: Number.isInteger(padId) && padId >= 0 ? padId : 0,
    padName: typeof raw.padName === 'string' ? raw.padName : '',
    mode: cleanMode(raw.mode),
    padDest: cleanPadDest(raw.padDest),
    effect: cleanEffect(raw.effect),
    preset: cleanPreset(raw.preset),
    source: Number.isInteger(id) && id >= 0 ? id : 0,
    sourceName: typeof raw.sourceName === 'string' ? raw.sourceName : '',
    sourceKey: typeof raw.sourceKey === 'string' ? raw.sourceKey : '',      // nom d'origine de la source (stable même si tu la renommes dans Soriq)
    teqMode: cleanTeqMode(raw.teqMode),
    path: raw.path === 'stream' ? 'stream' : 'head',
    dest: raw.dest === 'live' ? 'live' : 'vocal',                           // touche « Part vers » : le Vocal (to_stream) ou le Live (to_obs)
    step: cleanStep(raw.step),
    dir: typeof raw.engineDir === 'string' ? raw.engineDir : '',
    port: raw.port,
    dirUp: raw.dir === 'down' ? 'down' : 'up',
    out: cleanMasterOut(raw.out),
    toggle: cleanMasterToggle(raw.toggle),
    slot: cleanVstSlot(raw.slot),
  };
}

// Retrouve la source voulue. L'identité d'une source est son NOM D'ORIGINE (orig_name) : il reste le même quand tu la renommes dans
// Soriq, et d'un lancement à l'autre (les numéros, eux, changent). Les touches réglées avant v0.7 n'ont que le nom affiché : on le
// retrouve aussi. Dès qu'une touche a une identité, JAMAIS de repli sur « la source qui a pris son numéro » : source absente = null.
// Sans identité enregistrée (touche réglée moteur éteint), le numéro fait foi.
export function resolveSource(sources, { source, sourceName, sourceKey }) {
  if (!Array.isArray(sources) || sources.length === 0) return null;
  const key = sourceKey || sourceName;
  if (!key) return sources.find((s) => s.id === source) ?? null;
  const origHits = sources.filter((s) => (s.orig_name ?? s.name) === key);
  if (origHits.length) return origHits.find((s) => s.id === source) ?? origHits[0];
  const nameHits = sources.filter((s) => s.name === key || (sourceName && s.name === sourceName));
  return nameHits.find((s) => s.id === source) ?? nameHits[0] ?? null;
}

// Même règle pour les pads : le nom enregistré prime sur le numéro (l'ordre alphabétique change si on ajoute un son).
export const resolvePad = (pads, { pad, padName }) => resolveSource(pads, { source: pad, sourceName: padName });

// Valeur locale d'un fader. La molette tourne vite : on garde la valeur en local, on envoie groupé,
// et on n'écoute pas l'état du moteur pendant (holdMs) pour que l'affichage ne saute pas en arrière.
export class FaderModel {
  constructor({ step = 2, holdMs = 800, now = Date.now } = {}) {
    this.step = step; this.holdMs = holdMs; this.now = now;
    this.db = null; this.dirty = false; this.lastLocal = -Infinity;
  }
  rotate(dir, fine = false) {
    if (this.db === null) return false;
    const d = dir > 0 ? 1 : -1;
    this.db = clampUi(round1(this.db + d * (fine ? FINE_STEP : this.step)));
    this.dirty = true; this.lastLocal = this.now();
    return true;
  }
  nudge(dir) { return this.rotate(dir, false); }
  // valeur à envoyer au moteur, ou null s'il n'y a rien de nouveau
  take() { if (!this.dirty) return null; this.dirty = false; return toEngineDb(this.db); }
  // met à jour depuis le moteur ; true si l'affichage doit changer
  sync(engineDb) {
    if (this.dirty || this.now() - this.lastLocal < this.holdMs) return false;
    const v = fromEngineDb(engineDb);
    if (this.db === null || Math.abs(this.db - v) > 0.05) { this.db = v; return true; }
    return false;
  }
}

// Volume général : comme FaderModel, mais borné à -60 / +12 dB (le moteur ne descend pas plus bas, pas de « silence » spécial)
export class MasterModel extends FaderModel {
  rotate(dir, fine = false) {
    if (this.db === null) return false;
    const d = dir > 0 ? 1 : -1;
    this.db = clampMasterDb(this.db + d * (fine ? FINE_STEP : this.step));
    this.dirty = true; this.lastLocal = this.now();
    return true;
  }
  take() { if (!this.dirty) return null; this.dirty = false; return this.db; }
  sync(engineDb) {
    if (this.dirty || this.now() - this.lastLocal < this.holdMs) return false;
    const v = clampMasterDb(engineDb);
    if (this.db === null || Math.abs(this.db - v) > 0.05) { this.db = v; return true; }
    return false;
  }
}
