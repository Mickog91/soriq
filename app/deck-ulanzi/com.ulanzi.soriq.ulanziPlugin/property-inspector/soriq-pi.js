// Panneau de réglage commun aux 3 actions. Il ne parle jamais au moteur : il demande la liste des sources au service
// principal du plugin (qui détient le jeton), puis enregistre les choix comme paramètres de la touche.
let form;
let saved = {};
let gotAdd = false;
// Ce que cette action choisit dans le moteur : une source (fader, coupure, pas) ou un pad. La page le dit avec window.SORIQ_ASK.
const ASK = window.SORIQ_ASK === 'pads' ? 'pads' : 'sources';
const SEL = ASK === 'pads' ? 'pad' : 'source';
const NAME_KEY = ASK === 'pads' ? 'padName' : 'sourceName';
const KEY_KEY = ASK === 'pads' ? null : 'sourceKey';          // identité stable d'une source : son nom d'origine (il ne change pas si tu la renommes dans Soriq)
const ONLY_TEQ = window.SORIQ_ONLY_TEQ === true;              // l'égaliseur n'existe que sur les pistes application et périphérique
const NOLIST = window.SORIQ_NOLIST === true;                  // touches « générales » : pas de liste à remplir, on dit seulement si le moteur répond
const KIND_TXT = { app: 'application', device: 'périphérique' };
$UD.connect(window.ACTION_UUID);

const val = (id) => document.getElementById(id);
const MSG = {
  engine_off: 'Moteur éteint : lance Soriq, puis « Actualiser ».',
  no_token: 'Jeton introuvable : indique le dossier de Soriq (en général C:\\Users\\toi\\AppData\\Local\\Programs\\Soriq).',
  unauthorized: 'Jeton refusé : Soriq est lancé mais le plugin lit un autre soriq-token.txt. Indique le dossier de Soriq, puis « Actualiser ».',
  error: 'Réponse inattendue du moteur.',
  old_engine: 'Ce moteur est trop ancien pour cette touche : installe Soriq 0.38 ou plus.',
};

function save() {
  const v = Utils.getFormValue(form);
  const sel = val(SEL);
  v[NAME_KEY] = sel && sel.selectedOptions[0] ? (sel.selectedOptions[0].dataset.name || '') : (saved[NAME_KEY] || '');
  if (KEY_KEY) v[KEY_KEY] = sel && sel.selectedOptions[0] ? (sel.selectedOptions[0].dataset.key || v[NAME_KEY]) : (saved[KEY_KEY] || '');
  saved = v;
  $UD.sendParamFromPlugin(v);
}

function askSources() {
  const v = Utils.getFormValue(form);
  $UD.sendToPlugin({ ask: ASK, engineDir: v.engineDir || '', port: v.port || '' });
}

function fillSources(list, problem) {
  if (NOLIST) { const h = val('hint'); if (h) h.textContent = problem ? (MSG[problem] || MSG.error) : 'Moteur joignable.'; return; }
  const sel = val(SEL);
  const hint = val('hint');
  const noun = ASK === 'pads' ? 'pad' : 'source';
  const all = list;
  if (ONLY_TEQ) list = list.filter((s) => s.teq);
  const keyOf = (s) => (KEY_KEY ? (s.orig_name ?? s.name) : s.name);
  const wanted = list.find((s) => KEY_KEY && saved[KEY_KEY] && keyOf(s) === saved[KEY_KEY]) ?? list.find((s) => saved[NAME_KEY] && s.name === saved[NAME_KEY]) ?? list.find((s) => !saved[NAME_KEY] && String(s.id) === String(saved[SEL]));
  if (sel) {
    sel.innerHTML = '';
    // la source choisie n'est pas dans le moteur en ce moment (appli fermée, moteur éteint) : on la garde, marquée « hors ligne »,
    // pour que rouvrir ce panneau n'en choisisse pas une autre à ta place
    if (!wanted && (saved[NAME_KEY] || list.length === 0)) {
      const o = document.createElement('option');
      o.value = saved[SEL] ?? '0'; o.dataset.name = saved[NAME_KEY] || ''; o.dataset.key = (KEY_KEY && saved[KEY_KEY]) || saved[NAME_KEY] || '';
      o.textContent = saved[NAME_KEY] ? `${saved[NAME_KEY]} (hors ligne)` : `${ASK === 'pads' ? 'Pad' : 'Source'} ${saved[SEL] ?? 0}`;
      sel.appendChild(o);
    }
    for (const s of list) {
      const o = document.createElement('option');
      o.value = String(s.id); o.dataset.name = s.name; o.dataset.key = keyOf(s);
      o.textContent = `${s.id} — ${s.name}` + (KIND_TXT[s.kind] ? ` · ${KIND_TXT[s.kind]}` : '');
      sel.appendChild(o);
    }
    if (wanted) sel.value = String(wanted.id);
    else if (sel.options.length) sel.selectedIndex = 0;
  }
  if (hint) hint.textContent = problem ? (MSG[problem] || MSG.error) : list.length === 0 && ASK === 'pads' ? 'Aucun pad : ajoute des sons dans la page Soundboard de Soriq (« Ajouter des sons »), puis « Actualiser ».' : ONLY_TEQ && list.length === 0 ? (all.length ? 'Aucune piste avec égaliseur : ajoute une application ou un périphérique dans Soriq, puis « Actualiser ».' : MSG.error) : `${list.length} ${noun}(s) trouvé(s).`;
}

function applySaved(param) {
  if (!param) return;
  saved = { ...saved, ...param };
  Utils.setFormValue(param, form);
  if (!val('port').value) val('port').value = '17900';
  if (val('step') && !val('step').value) val('step').value = '2';
}

$UD.onConnected(() => {
  form = document.querySelector('#property-inspector');
  document.querySelector('.uspi-wrapper').classList.remove('hidden');
  if (val('port') && !val('port').value) val('port').value = '17900';
  if (val('step') && !val('step').value) val('step').value = '2';
  form.addEventListener('input', Utils.debounce(save, 200));
  form.addEventListener('change', Utils.debounce(save, 200));
  val('refresh').addEventListener('click', askSources);
  // les réglages enregistrés arrivent avec l'événement « add » : on attend un peu avant de demander les sources, sinon on interroge avec un dossier vide
  setTimeout(() => { if (!gotAdd) askSources(); }, 600);
});
$UD.onAdd((m) => { gotAdd = true; applySaved(m && m.param); askSources(); });
$UD.onParamFromApp((m) => applySaved(m && m.param));
$UD.onSendToPropertyInspector((m) => { const p = (m && m.payload) || {}; fillSources(p[ASK] || [], p.problem || null); });
