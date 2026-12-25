// Icônes des touches, dessinées en SVG (originales, aux couleurs de Soriq). Le chiffre (« -10.0 dB », « MUET »)
// est envoyé à part comme texte de la touche : le deck le place lui-même (sous l'icône, ou dans la zone texte de la molette).
import { levelFraction, TEQ_PRESETS, MASTER_OUTS, MASTER_TOGGLES, masterFraction } from './fader-logic.js';

export const COLORS = { bg: '#0B0B14', head: '#21E6D1', stream: '#FF2E9A', violet: '#7B2FF7', text: '#F4F4FA', dim: '#6B6B80', alert: '#FFB020', pad: '#B07CFF' };

export const esc = (s) => String(s).replace(/[&<>"']/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&apos;' }[c]));

// « Microphone (fifine SC3) » → « fifine SC3 » ; sinon on raccourcit
export function shortName(name, max = 11) {
  const s = String(name ?? '');
  const m = s.match(/\(([^)]+)\)\s*$/);
  const base = (m ? m[1] : s).trim();
  return base.length > max ? `${base.slice(0, max - 1)}…` : base;
}

const toUrl = (svg) => `data:image/svg+xml;base64,${Buffer.from(svg, 'utf8').toString('base64')}`;
const accent = (p) => (p === 'stream' ? COLORS.stream : COLORS.head);
const pathLabel = (p) => (p === 'stream' ? 'VOCAL' : 'CASQUE');

// pictogramme : casque (cyan) ou ondes de diffusion (rose)
function glyph(p, color, muted) {
  const body = p === 'stream'
    ? `<circle cx="100" cy="86" r="9" fill="${color}"/><path d="M78 64a32 32 0 0 0 0 44M122 64a32 32 0 0 1 0 44M62 50a54 54 0 0 0 0 72M138 50a54 54 0 0 1 0 72" fill="none" stroke="${color}" stroke-width="7" stroke-linecap="round"/>`
    : `<path d="M58 100V90a42 42 0 0 1 84 0v10" fill="none" stroke="${color}" stroke-width="8" stroke-linecap="round"/><rect x="50" y="94" width="20" height="34" rx="8" fill="${color}"/><rect x="130" y="94" width="20" height="34" rx="8" fill="${color}"/>`;
  const slash = muted ? `<path d="M58 48L142 124" stroke="${COLORS.alert}" stroke-width="10" stroke-linecap="round"/>` : '';
  return `<g opacity="${muted ? 0.45 : 1}">${body}</g>${slash}`;
}

function frame(inner, border) {
  return `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 200 200" width="200" height="200"><rect width="200" height="200" rx="26" fill="${COLORS.bg}"/><rect x="3" y="3" width="194" height="194" rx="24" fill="none" stroke="${border}" stroke-width="3" opacity="0.7"/>${inner}</svg>`;
}

const label = (txt, y, size, color, weight = 700) => `<text x="100" y="${y}" text-anchor="middle" font-family="Segoe UI, Arial, sans-serif" font-size="${size}" font-weight="${weight}" fill="${color}">${esc(txt)}</text>`;

// états hors-ligne : message court sur fond sombre
function offline(kind) {
  const [l1, l2] = { engine_off: ['MOTEUR', 'ÉTEINT'], no_token: ['JETON ?', 'dossier'], unauthorized: ['JETON', 'REFUSÉ'], missing: ['SOURCE ?', 'absente'], pad_missing: ['PAD ?', 'absent'], no_pads: ['AUCUN PAD', 'ajoute-en'], old_engine: ['MOTEUR', 'trop ancien'], no_fx: ['EFFET ?', 'indisponible'], no_teq: ['ÉGALISEUR ?', 'appli / périph.'], no_live: ['2E CÂBLE ?', 'Réglages'], no_route: ['MOTEUR', 'sans routage'], no_master: ['MOTEUR', 'trop ancien'], no_vst: ['VST3 ?', 'indisponible'], wait: ['…', 'connexion'], error: ['ERREUR', 'moteur'] }[kind] ?? ['ERREUR', ''];
  if (kind === 'wait') return toUrl(frame(`<g fill="${COLORS.dim}"><circle cx="64" cy="76" r="9"/><circle cx="100" cy="76" r="9"/><circle cx="136" cy="76" r="9"/></g>${label('connexion', 140, 24, COLORS.dim, 500)}`, COLORS.dim));
  return toUrl(frame(`<g opacity="0.8"><circle cx="100" cy="70" r="30" fill="none" stroke="${COLORS.alert}" stroke-width="7"/><path d="M100 52v22M100 84v2" stroke="${COLORS.alert}" stroke-width="8" stroke-linecap="round"/></g>${label(l1, 140, 26, COLORS.alert)}${label(l2, 168, 22, COLORS.dim, 500)}`, COLORS.dim));
}

// fader : jauge verticale + nom de la source
export function faderIcon({ path = 'head', sourceName = '', db = 0, muted = false, problem = null }) {
  if (problem) return offline(problem);
  const c = accent(path), f = levelFraction(db);
  const barW = 160, fill = Math.max(0, Math.round(barW * f));
  return toUrl(frame(
    `${label(pathLabel(path), 34, 22, c)}${glyph(path, c, muted)}` +
    `${label(shortName(sourceName), 150, 24, COLORS.text, 600)}` +
    `<rect x="20" y="164" width="${barW}" height="14" rx="7" fill="#1B1B2E"/><rect x="20" y="164" width="${fill}" height="14" rx="7" fill="${muted ? COLORS.dim : c}"/>`, c));
}

// touche de coupure
export function muteIcon({ path = 'head', sourceName = '', muted = false, problem = null }) {
  if (problem) return offline(problem);
  const c = accent(path);
  return toUrl(frame(
    `${label(pathLabel(path), 34, 22, c)}${glyph(path, c, muted)}${label(shortName(sourceName), 168, 24, COLORS.text, 600)}`, muted ? COLORS.alert : c));
}

// touche « Part vers » : cette source part-elle vers le Vocal (Discord, appels) ou vers le Live (logiciel de stream) ?
export function routeIcon({ dest = 'vocal', sourceName = '', on = true, problem = null }) {
  if (problem) return offline(problem);
  const live = dest === 'live', c = live ? '#B58CFF' : COLORS.stream;   // violet clair : lisible sur le fond sombre
  const body = live
    ? `<circle cx="100" cy="86" r="14" fill="${c}"/><circle cx="100" cy="86" r="34" fill="none" stroke="${c}" stroke-width="7"/>`
    : `<circle cx="100" cy="86" r="9" fill="${c}"/><path d="M78 64a32 32 0 0 0 0 44M122 64a32 32 0 0 1 0 44M62 50a54 54 0 0 0 0 72M138 50a54 54 0 0 1 0 72" fill="none" stroke="${c}" stroke-width="7" stroke-linecap="round"/>`;
  const slash = on ? '' : `<path d="M58 48L142 124" stroke="${COLORS.alert}" stroke-width="10" stroke-linecap="round"/>`;
  return toUrl(frame(
    `${label(live ? 'VERS LIVE' : 'VERS VOCAL', 34, 22, c)}<g opacity="${on ? 1 : 0.45}">${body}</g>${slash}${label(shortName(sourceName), 168, 24, COLORS.text, 600)}`, on ? c : COLORS.alert));
}

// touche « niveau + » ou « niveau - »
export function stepIcon({ path = 'head', sourceName = '', dir = 'up', problem = null }) {
  if (problem) return offline(problem);
  const c = accent(path), plus = dir === 'up';
  return toUrl(frame(
    `${label(pathLabel(path), 34, 22, c)}<circle cx="100" cy="92" r="42" fill="none" stroke="${c}" stroke-width="7"/><path d="M78 92h44${plus ? 'M100 70v44' : ''}" stroke="${c}" stroke-width="9" stroke-linecap="round"/>${label(shortName(sourceName), 168, 24, COLORS.text, 600)}`, c));
}

// nom de pad sur 1 ou 2 lignes (11 caractères par ligne, « … » si trop long)
export function wrapName(name, max = 11) {
  const words = String(name ?? '').trim().split(/\s+/).filter(Boolean);
  if (words.length === 0) return [''];
  const cut = (w) => (w.length > max ? `${w.slice(0, max - 1)}…` : w);
  const lines = [''];
  for (const w of words) {
    const cur = lines[lines.length - 1];
    if (cur === '') lines[lines.length - 1] = cut(w);
    else if (cur.length + 1 + w.length <= max) lines[lines.length - 1] = `${cur} ${w}`;
    else if (lines.length < 2) lines.push(cut(w));
    else { const l = lines[1]; lines[1] = l.endsWith('…') ? l : `${l.slice(0, Math.max(0, max - 1))}…`; break; }
  }
  return lines;
}

// touche de pad : triangle « lecture » (violet) ou barres animées « en cours » (cyan vif, cadre plein).
// 0.38 : barre de progression sous le titre pendant la lecture, trois points en bas (casque cyan, vocal rose, live violet : pleins = le son y va),
// « ∞ » à côté du titre quand le pad tourne en boucle. dests = null (moteur d'avant la 0.38) : pas de points.
export function padIcon({ name = '', playing = false, mode = 'restart', problem = null, progress = 0, dests = null, loop = false, obsOn = false }) {
  if (problem) return offline(problem);
  const c = playing ? COLORS.head : COLORS.pad;
  const glyphSvg = playing
    ? `<g fill="${c}"><rect x="62" y="64" width="16" height="44" rx="5"/><rect x="88" y="48" width="16" height="76" rx="5"/><rect x="114" y="72" width="16" height="36" rx="5"/><rect x="140" y="56" width="16" height="60" rx="5"/></g>`
    : `<path d="M74 52L146 90L74 128Z" fill="${c}" stroke="${c}" stroke-width="10" stroke-linejoin="round"/>`;
  const [l1, l2] = wrapName(name);
  const lines = l2 === undefined ? label(l1, 164, 24, COLORS.text, 600) : `${label(l1, 146, 24, COLORS.text, 600)}${label(l2, 172, 24, COLORS.text, 600)}`;
  const tag = ({ restart: 'PAD', toggle: 'PAD ON/OFF', ignore: 'PAD 1x' }[mode] ?? 'PAD') + (loop ? ' ∞' : '');
  const g = l2 === undefined ? glyphSvg : `<g transform="translate(100 78) scale(0.66) translate(-100 -90)">${glyphSvg}</g>`;   // 2 lignes de nom : pictogramme réduit pour ne pas les toucher
  const p = Math.max(0, Math.min(1, Number(progress) || 0));
  const bar = playing ? `<rect x="30" y="39" width="140" height="4" rx="2" fill="${COLORS.dim}" opacity="0.5"/><rect x="30" y="39" width="${Math.max(3, Math.round(140 * p))}" height="4" rx="2" fill="${c}"/>` : '';
  let dots = '';
  if (dests) {
    const list = [['head', COLORS.head, !!dests.head], ['stream', COLORS.stream, !!dests.stream]];
    if (obsOn) list.push(['obs', '#B58CFF', !!dests.obs]);
    const x0 = 100 - (list.length - 1) * 12;
    dots = list.map(([, col, on], i) => `<circle cx="${x0 + i * 24}" cy="187" r="5" fill="${on ? col : 'none'}" stroke="${col}" stroke-width="2.5" opacity="${on ? 1 : 0.55}"/>`).join('');
  }
  return toUrl(frame(`${label(tag, 34, 22, c)}${bar}${g}${lines}${dots}`, c).replace('stroke-width="3" opacity="0.7"', playing ? 'stroke-width="7" opacity="1"' : 'stroke-width="3" opacity="0.7"'));
}

// touche « où sort ce pad » : Casque, Vocal ou Live, allumé ou coupé (un pad peut aller à plusieurs endroits : une touche par endroit)
export function padRouteIcon({ dest = 'head', padName = '', on = true, problem = null }) {
  if (problem) return offline(problem);
  const live = dest === 'live', head = dest === 'head';
  const c = head ? COLORS.head : live ? '#B58CFF' : COLORS.stream;
  const body = head ? glyph('head', c, false) : live
    ? `<circle cx="100" cy="86" r="14" fill="${c}"/><circle cx="100" cy="86" r="34" fill="none" stroke="${c}" stroke-width="7"/>`
    : `<circle cx="100" cy="86" r="9" fill="${c}"/><path d="M78 64a32 32 0 0 0 0 44M122 64a32 32 0 0 1 0 44M62 50a54 54 0 0 0 0 72M138 50a54 54 0 0 1 0 72" fill="none" stroke="${c}" stroke-width="7" stroke-linecap="round"/>`;
  const slash = on ? '' : `<path d="M58 48L142 124" stroke="${COLORS.alert}" stroke-width="10" stroke-linecap="round"/>`;
  return toUrl(frame(`${label(head ? 'PAD CASQUE' : live ? 'PAD LIVE' : 'PAD VOCAL', 34, 22, c)}<g opacity="${on ? 1 : 0.45}">${body}</g>${slash}${label(shortName(padName), 168, 24, COLORS.text, 600)}`, on ? c : COLORS.alert));
}

// touche « volume du pad + / − »
export function padStepIcon({ padName = '', dir = 'up', problem = null }) {
  if (problem) return offline(problem);
  const c = COLORS.pad, plus = dir === 'up';
  return toUrl(frame(`${label(plus ? 'PAD VOL +' : 'PAD VOL −', 34, 22, c)}<circle cx="100" cy="92" r="42" fill="none" stroke="${c}" stroke-width="7"/><path d="M78 92h44${plus ? 'M100 70v44' : ''}" stroke="${c}" stroke-width="9" stroke-linecap="round"/>${label(shortName(padName), 168, 24, COLORS.text, 600)}`, c));
}

// touche « tout arrêter » : carré d'arrêt, alerte si au moins un pad joue
export function stopAllIcon({ playingCount = 0, problem = null }) {
  if (problem) return offline(problem);
  const c = playingCount > 0 ? COLORS.alert : COLORS.dim;
  return toUrl(frame(`${label('PADS', 34, 22, c)}<rect x="66" y="52" width="68" height="68" rx="12" fill="${c}"/>${label('Tout arrêter', 168, 24, COLORS.text, 600)}`, c));
}

// touches « Redémarrer » : flèche circulaire. kind 'engine' (moteur complet) : gris = prêt, orange = « appuie encore pour confirmer », violet = en cours.
// kind 'audio' (léger, un seul appui) : cyan = prêt, violet = en cours, cyan plein « FAIT » juste après.
export function restartIcon({ phase = 'idle', problem = null, kind = 'engine' }) {
  if (problem) return offline(problem);
  const audio = kind === 'audio';
  const c = phase === 'confirm' ? COLORS.alert : phase === 'wait' ? COLORS.violet : phase === 'done' || (audio && phase === 'idle') ? COLORS.head : COLORS.dim;
  const title = phase === 'confirm' ? 'CONFIRMER ?' : phase === 'wait' ? 'EN COURS' : phase === 'done' ? 'FAIT' : audio ? 'AUDIO' : 'MOTEUR';
  const arrow = `<path d="M134 80a38 38 0 1 0 6 28" fill="none" stroke="${c}" stroke-width="10" stroke-linecap="round"/><path d="M142 54v32h-32z" fill="${c}"/>`;
  const bars = audio ? `<path d="M88 100v-14M100 108v-30M112 100v-14" stroke="${c}" stroke-width="7" stroke-linecap="round"/>` : '';
  return toUrl(frame(`${label(title, 34, 22, c)}<g transform="translate(0 -2)">${arrow}${bars}</g>${label(phase === 'wait' ? 'redémarre…' : 'Redémarrer', 168, 24, COLORS.text, 600)}`, c));
}

// touche « Effet » : nom de l'effet en haut, pictogramme, source en bas. Allumée (cyan, cadre plein) = l'effet est actif.
export const EFFECT_LABELS = { nr: 'VOIX NETTE', gate: 'ANTI-BRUIT', eq: 'ÉGALISEUR', comp: 'COMPRESSEUR', voice: 'CHANGEUR VOIX', reverb: 'RÉVERB', echo: 'ÉCHO', monitor: 'ÉCOUTE EFFETS', voicemonitor: 'ÉCOUTE VOIX' };
export function fxIcon({ effect = 'nr', sourceName = '', on = false, problem = null }) {
  if (problem) return offline(problem);
  const c = on ? COLORS.head : COLORS.dim;
  const g = {
    nr: `<path d="M44 100c14-30 24 30 38 0s24 30 38 0 24 30 38 0" fill="none" stroke="${c}" stroke-width="9" stroke-linecap="round"/><path d="M52 62h96M52 138h96" stroke="${c}" stroke-width="6" stroke-linecap="round" opacity="0.5"/>`,
    gate: `<path d="M40 130h30V70h60v60h30" fill="none" stroke="${c}" stroke-width="9" stroke-linecap="round" stroke-linejoin="round"/>`,
    eq: `<g fill="${c}"><rect x="48" y="84" width="20" height="46" rx="6"/><rect x="90" y="52" width="20" height="78" rx="6"/><rect x="132" y="96" width="20" height="34" rx="6"/></g>`,
    reverb: `<g fill="none" stroke="${c}" stroke-linecap="round"><path d="M52 92h14M66 70v44" stroke-width="9"/><path d="M92 76v32" stroke-width="9"/><path d="M114 62v60" stroke-width="7" opacity="0.8"/><path d="M134 70v44" stroke-width="6" opacity="0.6"/><path d="M152 80v24" stroke-width="5" opacity="0.4"/></g>`,
    monitor: `<g fill="none" stroke="${c}" stroke-linecap="round"><path d="M58 104V94a38 38 0 0 1 76 0v10" stroke-width="8"/><rect x="50" y="98" width="18" height="30" rx="7" fill="${c}" stroke="none"/><rect x="124" y="98" width="18" height="30" rx="7" fill="${c}" stroke="none"/><path d="M152 70c8 8 8 30 0 38M164 60c13 14 13 46 0 60" stroke-width="6" opacity="0.7"/></g>`,
    voicemonitor: `<g fill="none" stroke="${c}" stroke-linecap="round"><path d="M58 104V94a38 38 0 0 1 76 0v10" stroke-width="8"/><rect x="50" y="98" width="18" height="30" rx="7" fill="${c}" stroke="none"/><rect x="124" y="98" width="18" height="30" rx="7" fill="${c}" stroke="none"/><path d="M96 70v18M96 108v10M80 82v30M112 82v30" stroke-width="7" opacity="0.8"/><path d="M152 70c8 8 8 30 0 38M164 60c13 14 13 46 0 60" stroke-width="6" opacity="0.7"/></g>`,
    echo: `<g fill="none" stroke="${c}" stroke-linecap="round"><circle cx="58" cy="92" r="16" stroke-width="9"/><circle cx="104" cy="92" r="16" stroke-width="7" opacity="0.7"/><circle cx="144" cy="92" r="16" stroke-width="5" opacity="0.45"/><circle cx="176" cy="92" r="10" stroke-width="4" opacity="0.25"/></g>`,
    voice: `<g fill="none" stroke="${c}" stroke-linecap="round" stroke-linejoin="round"><rect x="84" y="50" width="32" height="56" rx="16" stroke-width="8"/><path d="M68 92a32 32 0 0 0 64 0M100 124v14" stroke-width="8"/><path d="M150 82l12-14 12 14M150 108l12 14 12-14" stroke-width="7" opacity="0.75"/></g>`,
    comp: `<path d="M44 70l40 22-40 22M156 70l-40 22 40 22" fill="none" stroke="${c}" stroke-width="9" stroke-linecap="round" stroke-linejoin="round"/>`,
  }[effect] ?? '';
  const len = (EFFECT_LABELS[effect] ?? '').length, size = len > 11 ? 17 : len > 9 ? 19 : 22;
  return toUrl(frame(`${label(EFFECT_LABELS[effect] ?? 'EFFET', 34, size, c)}<g opacity="${on ? 1 : 0.55}">${g}</g>${label(shortName(sourceName), 168, 24, COLORS.text, 600)}`, on ? COLORS.head : COLORS.dim));
}

// touche « Voix (préréglage) » : nom du préréglage en haut, flèche de hauteur (haut = plus aiguë, bas = plus grave), source en bas.
export function voiceIcon({ preset = 'femme', sourceName = '', on = false, problem = null }) {
  if (problem) return offline(problem);
  const c = on ? COLORS.head : COLORS.dim;
  const name = { off: 'VOIX NORMALE', femme: 'FEMME', grave: 'HOMME GRAVE', tresgrave: 'TRÈS GRAVE' }[preset] ?? 'VOIX';
  const arrow = {
    off: `<path d="M44 92h112" stroke="${c}" stroke-width="9" stroke-linecap="round"/>`,
    femme: `<path d="M100 130V62M72 88l28-28 28 28" fill="none" stroke="${c}" stroke-width="10" stroke-linecap="round" stroke-linejoin="round"/>`,
    grave: `<path d="M100 54v68M72 96l28 28 28-28" fill="none" stroke="${c}" stroke-width="10" stroke-linecap="round" stroke-linejoin="round"/>`,
    tresgrave: `<path d="M100 44v56M72 76l28 28 28-28M72 106l28 28 28-28" fill="none" stroke="${c}" stroke-width="10" stroke-linecap="round" stroke-linejoin="round"/>`,
  }[preset] ?? '';
  const size = name.length > 11 ? 17 : name.length > 9 ? 19 : 22;
  return toUrl(frame(`${label(name, 34, size, c)}<g opacity="${on ? 1 : 0.55}">${arrow}</g>${label(shortName(sourceName), 168, 24, COLORS.text, 600)}`, on ? COLORS.head : COLORS.dim));
}

// touche « Égaliseur de piste » : le nom du préréglage en haut, ses 5 bandes dessinées (monte = boost, descend = coupe), la source en bas.
// Mode « toggle » : bandes au repos. Allumée (cyan, cadre plein) = l'égaliseur de cette piste est en marche avec ce réglage.
export function teqIcon({ mode = 'toggle', sourceName = '', on = false, problem = null }) {
  if (problem) return offline(problem);
  const c = on ? COLORS.head : COLORS.dim;
  const p = TEQ_PRESETS[mode], name = p ? p.label : 'ÉGALISEUR';
  const gains = p ? p.gains : [0, 0, 0, 0, 0];
  const bars = gains.map((g, i) => {
    const h = Math.max(5, Math.round(Math.abs(g) / 12 * 46)), x = 38 + i * 28, y = g >= 0 ? 92 - h : 92;
    return `<rect x="${x}" y="${y}" width="20" height="${h}" rx="5"/>`;
  }).join('');
  const size = name.length > 12 ? 16 : name.length > 9 ? 19 : 22;
  return toUrl(frame(`${label(name, 34, size, c)}<path d="M30 92h140" stroke="${c}" stroke-width="3" opacity="0.5"/><g fill="${c}" opacity="${on ? 1 : 0.55}">${bars}</g>${label(shortName(sourceName), 168, 24, COLORS.text, 600)}`, on ? COLORS.head : COLORS.dim));
}

// ---- touches « générales » : volume des sorties, limiteur / renfort casque, plugins VST3, tout couper ----------------------
const outColor = (o) => (o === 'vocal' ? COLORS.stream : o === 'live' ? '#B58CFF' : COLORS.head);
const outGlyph = (o, c) => (o === 'vocal'
  ? `<circle cx="100" cy="82" r="8" fill="${c}"/><path d="M80 62a28 28 0 0 0 0 40M120 62a28 28 0 0 1 0 40" fill="none" stroke="${c}" stroke-width="7" stroke-linecap="round"/>`
  : o === 'live'
    ? `<circle cx="100" cy="82" r="12" fill="${c}"/><circle cx="100" cy="82" r="30" fill="none" stroke="${c}" stroke-width="7"/>`
    : `<path d="M62 94V86a38 38 0 0 1 76 0v8" fill="none" stroke="${c}" stroke-width="8" stroke-linecap="round"/><rect x="54" y="90" width="18" height="30" rx="7" fill="${c}"/><rect x="128" y="90" width="18" height="30" rx="7" fill="${c}"/>`);

// volume général d'une sortie (molette) : titre = sortie, jauge de -60 à +12 dB
export function masterIcon({ out = 'head', db = 0, problem = null }) {
  if (problem) return offline(problem);
  const c = outColor(out), barW = 160, fill = Math.max(0, Math.round(barW * masterFraction(db)));
  return toUrl(frame(
    `${label(`VOLUME ${MASTER_OUTS[out]?.label ?? 'CASQUE'}`, 34, 19, c)}${outGlyph(out, c)}${label('Volume général', 150, 22, COLORS.text, 600)}` +
    `<rect x="20" y="164" width="${barW}" height="14" rx="7" fill="#1B1B2E"/><rect x="20" y="164" width="${fill}" height="14" rx="7" fill="${c}"/>`, c));
}

// volume général + / -
export function masterStepIcon({ out = 'head', dir = 'up', problem = null }) {
  if (problem) return offline(problem);
  const c = outColor(out), plus = dir === 'up';
  return toUrl(frame(
    `${label(`VOLUME ${MASTER_OUTS[out]?.label ?? 'CASQUE'}`, 34, 19, c)}<circle cx="100" cy="92" r="42" fill="none" stroke="${c}" stroke-width="7"/><path d="M78 92h44${plus ? 'M100 70v44' : ''}" stroke="${c}" stroke-width="9" stroke-linecap="round"/>${label('Volume général', 168, 22, COLORS.text, 600)}`, c));
}

// interrupteurs : limiteur (mur), booster de basses (haut-parleur + vague), niveau égalisé (barres qui se rapprochent)
export function masterToggleIcon({ what = 'limiter', on = false, problem = null }) {
  if (problem) return offline(problem);
  const c = on ? COLORS.head : COLORS.dim;
  const g = {
    limiter: `<path d="M36 128c14 0 18-56 32-56s16 40 32 40 16-40 32-40 18 56 32 56" fill="none" stroke="${c}" stroke-width="8" stroke-linecap="round" stroke-linejoin="round" opacity="0.5"/><path d="M36 64h128" stroke="${c}" stroke-width="9" stroke-linecap="round"/>`,
    bass: `<g fill="none" stroke="${c}" stroke-linecap="round" stroke-linejoin="round"><path d="M44 80h22l30-24v72l-30-24H44z" fill="${c}" stroke-width="5"/><path d="M118 74c9 10 9 22 0 32M134 62c16 18 16 44 0 62" stroke-width="8"/></g>`,
    level: `<g fill="${c}"><rect x="46" y="48" width="16" height="84" rx="6" opacity="0.4"/><rect x="72" y="66" width="16" height="48" rx="6"/><rect x="98" y="58" width="16" height="64" rx="6"/><rect x="124" y="72" width="16" height="36" rx="6"/><rect x="150" y="52" width="16" height="76" rx="6" opacity="0.4"/></g>`,
  }[what] ?? '';
  const name = MASTER_TOGGLES[what]?.label ?? 'RÉGLAGE', size = name.length > 11 ? 19 : 22;
  return toUrl(frame(`${label(name, 34, size, c)}<g opacity="${on ? 1 : 0.6}">${g}</g>${label(on ? 'ACTIF' : 'COUPÉ', 168, 24, COLORS.text, 600)}`, on ? COLORS.head : COLORS.dim));
}

// plugin VST3 d'un emplacement : numéro + nom du plugin. Allumé = le plugin traite le micro.
// status : ok (chargé) | empty (rien dedans) | loading | error
export function vstIcon({ slot = 0, name = '', status = 'ok', on = false, problem = null }) {
  if (problem) return offline(problem);
  const live = status === 'ok', c = status === 'error' ? COLORS.alert : live && on ? COLORS.head : COLORS.dim;
  const body = `<rect x="52" y="52" width="96" height="64" rx="12" fill="none" stroke="${c}" stroke-width="8"/><path d="M52 84h22l10-18 14 36 10-18h40" fill="none" stroke="${c}" stroke-width="7" stroke-linecap="round" stroke-linejoin="round"/>`;
  const foot = status === 'empty' ? 'vide' : status === 'loading' ? 'chargement…' : status === 'error' ? 'erreur' : shortName(name, 12) || 'VST3';
  return toUrl(frame(`${label(`VST3 · ${slot + 1}`, 34, 22, c)}<g opacity="${live ? (on ? 1 : 0.6) : 0.5}">${body}</g>${label(foot, 168, 24, COLORS.text, 600)}`, live && on ? COLORS.head : c));
}

// « Tout couper » : toutes les sources coupées (casque, vocal et live) d'un appui ; un 2e appui remet comme avant
export function cutAllIcon({ cut = false, count = 0, problem = null }) {
  if (problem) return offline(problem);
  const c = cut ? COLORS.alert : COLORS.stream;
  const body = `<path d="M52 82h26l34-28v92l-34-28H52z" fill="${c}"/><path d="M130 76l36 36M166 76l-36 36" stroke="${c}" stroke-width="9" stroke-linecap="round"/>`;
  return toUrl(frame(`${label(cut ? 'TOUT COUPÉ' : 'TOUT COUPER', 34, 22, c)}<g opacity="${cut ? 1 : 0.9}">${body}</g>${label(cut ? 'Tout rétablir' : `${count} source${count > 1 ? 's' : ''}`, 168, 24, COLORS.text, 600)}`, c));
}
