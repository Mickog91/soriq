// Panneau de réglage (Property Inspector) commun à toutes les touches. Il ne parle jamais au moteur : il demande la liste
// des sources (ou des pads) au plugin, qui détient le jeton, puis enregistre les choix comme réglages de la touche.
/* global ASK, ONLY_TEQ, FIELDS */
let ws = null, uuid = '', actionUuid = '', context = '', saved = {};
const $ = (id) => document.getElementById(id);
const KEY_KEY = ASK === 'pads' ? null : 'sourceKey';
const NAME_KEY = ASK === 'pads' ? 'padName' : 'sourceName';
const SEL = ASK === 'pads' ? 'pad' : 'source';
const KIND_TXT = { app: 'application', device: 'périphérique' };
const MSG = {
  engine_off: 'Moteur éteint : lance Soriq, puis « Actualiser ».',
  no_token: 'Jeton introuvable : indique le dossier où se trouve Soriq.',
  unauthorized: 'Jeton refusé : relance Soriq, puis « Actualiser ».',
  error: 'Réponse inattendue du moteur.',
  old_engine: 'Ce moteur n’a pas de soundboard : installe Soriq 0.6 ou plus.',
};
const send = (o) => { if (ws && ws.readyState === 1) ws.send(JSON.stringify(o)); };

function values() {
  const v = { ...saved };
  for (const f of document.querySelectorAll('[data-f]')) v[f.dataset.f] = f.value;
  const sel = $(SEL);
  if (sel && sel.selectedOptions[0]) {
    v[SEL] = sel.value; v[NAME_KEY] = sel.selectedOptions[0].dataset.name || '';
    if (KEY_KEY) v[KEY_KEY] = sel.selectedOptions[0].dataset.key || v[NAME_KEY];
  }
  return v;
}
function save() { saved = values(); send({ event: 'setSettings', context: uuid, payload: saved }); }
function ask() { const v = values(); send({ event: 'sendToPlugin', context: uuid, action: actionUuid, payload: { ask: ASK, engineDir: v.engineDir || '', port: v.port || '' } }); }

function fill(list, problem) {
  const sel = $(SEL), hint = $('hint');
  const keyOf = (s) => (KEY_KEY ? (s.orig_name ?? s.name) : s.name);
  if (ONLY_TEQ) list = list.filter((s) => s.teq);
  const wanted = list.find((s) => KEY_KEY && saved[KEY_KEY] && keyOf(s) === saved[KEY_KEY]) ?? list.find((s) => saved[NAME_KEY] && s.name === saved[NAME_KEY]) ?? list.find((s) => !saved[NAME_KEY] && String(s.id) === String(saved[SEL] ?? 0));
  if (sel) {
    sel.textContent = '';
    if (!wanted && (saved[NAME_KEY] || list.length === 0)) {   // la source choisie n'est pas là en ce moment : on la garde « hors ligne » pour ne pas en choisir une autre à ta place
      const o = document.createElement('option'); o.value = saved[SEL] ?? '0'; o.dataset.name = saved[NAME_KEY] || ''; o.dataset.key = (KEY_KEY && saved[KEY_KEY]) || saved[NAME_KEY] || '';
      o.textContent = saved[NAME_KEY] ? `${saved[NAME_KEY]} (hors ligne)` : `${ASK === 'pads' ? 'Pad' : 'Source'} ${saved[SEL] ?? 0}`; sel.appendChild(o);
    }
    for (const s of list) {
      const o = document.createElement('option'); o.value = String(s.id); o.dataset.name = s.name; o.dataset.key = keyOf(s);
      o.textContent = `${s.id} — ${s.name}` + (KIND_TXT[s.kind] ? ` · ${KIND_TXT[s.kind]}` : ''); sel.appendChild(o);
    }
    if (wanted) sel.value = String(wanted.id); else if (sel.options.length) sel.selectedIndex = 0;
  }
  hint.textContent = problem ? (MSG[problem] || MSG.error) : list.length === 0 ? (ASK === 'pads' ? 'Aucun pad : ajoute des sons dans le soundboard de Soriq.' : ONLY_TEQ ? 'Aucune application ni périphérique : l’égaliseur n’existe que sur ces pistes.' : 'Aucune source dans Soriq.') : '';
  save();
}

function apply(settings) {
  saved = { ...saved, ...(settings || {}) };
  for (const f of document.querySelectorAll('[data-f]')) { const v = saved[f.dataset.f]; if (v !== undefined && v !== null && v !== '') f.value = String(v); }
  if (!$('port').value) $('port').value = '17900';
}

window.connectElgatoStreamDeckSocket = function (port, inUUID, registerEvent, info, actionInfo) {
  uuid = inUUID;
  const ai = JSON.parse(actionInfo || '{}'); actionUuid = ai.action || '';
  ws = new WebSocket(`ws://127.0.0.1:${port}`);
  ws.onopen = () => { send({ event: registerEvent, uuid }); apply(ai.payload && ai.payload.settings); ask(); };
  ws.onmessage = (e) => {
    const m = JSON.parse(e.data);
    if (m.event === 'didReceiveSettings') apply(m.payload && m.payload.settings);
    else if (m.event === 'sendToPropertyInspector') { const p = m.payload || {}; fill(p[ASK] || [], p.problem || null); }
  };
};
document.addEventListener('DOMContentLoaded', () => {
  for (const f of document.querySelectorAll('[data-f]')) f.addEventListener('change', () => { save(); if (f.dataset.f === 'engineDir' || f.dataset.f === 'port') ask(); });
  if ($(SEL)) $(SEL).addEventListener('change', save);
  const r = $('refresh'); if (r) r.addEventListener('click', ask);
  if (!$('port').value) $('port').value = '17900';
});
