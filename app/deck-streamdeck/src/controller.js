// Cerveau du plugin : relie les touches/molettes du deck à l'API du moteur. Reçoit le deck ($UD) et le client en paramètres,
// donc testable sans deck et sans moteur réel. Règle de base : si le moteur n'est pas là, la touche le dit et ne fait rien.
import { FaderModel, cleanSettings, resolveSource, resolvePad, padDestField, padHasRoutes, clampPadDb, fromEngineDb, formatDb, fxField, destField, voicePresetActive, voicePressFields, teqModeActive, teqPressFields, MasterModel, masterOutField, masterToggleField, clampMasterDb, vstSlotStatus, allCut } from './fader-logic.js';
import { faderIcon, muteIcon, routeIcon, stepIcon, padIcon, padRouteIcon, padStepIcon, stopAllIcon, restartIcon, fxIcon, voiceIcon, teqIcon, masterIcon, masterStepIcon, masterToggleIcon, vstIcon, cutAllIcon } from './icons.js';

const POLL_OK_MS = 400;     // moteur joignable : on rafraîchit les touches 2,5 fois par seconde
const POLL_FAIL_MS = 2000;  // moteur absent : on ne le harcèle pas
const POLL_PADS_MS = 150;   // un pad joue : la touche doit s'éteindre à la fin du son
const OBS_ASK_MS = 2000;     // la sortie Live (OBS) est-elle active ? relue au plus toutes les 2 s
const PAD_REFRESH_MS = 120; // juste après un appui : on relit l'état des pads sans attendre
const PAD_TYPES = new Set(['pad', 'stopall', 'padroute', 'padstep']);
const MASTER_TYPES = new Set(['master', 'masterstep']);   // volume général : un modèle borné à -60 / +12 dB
const SEND_DELAY_MS = 40;   // la molette tourne vite : on groupe les envois
const DEDUPE_MS = 250;      // une même pression ne doit pas couper puis remettre

const CONFIRM_MS = 4000;    // « redémarrer » : le 2e appui doit venir dans ce délai, sinon la touche se désarme
const RESTART_WAIT_MS = 20000;  // après l'ordre : on attend le retour du moteur au plus ce temps
const POLL_RESTART_MS = 300;
const AUDIO_WAIT_MS = 25000;   // « redémarrer l'audio » : on suit l'état du moteur au plus ce temps
const DONE_SHOW_MS = 5000;     // « FAIT » reste affiché ce temps

const PROBLEMS = new Set(['no_token', 'engine_off', 'unauthorized']);

export class SoriqController {
  constructor({ ud, client, log = () => {}, now = Date.now }) {
    this.ud = ud; this.client = client; this.log = log; this.now = now;
    this.instances = new Map();
    this.state = null;      // dernier /v1/state reçu
    this.pads = null;       // derniers pads reçus (null = pas encore de réponse)
    this.obsAskedAt = -Infinity;
    this.padsObsOn = false; // la sortie Live (OBS) existe : « Live » a un sens pour les pads
    this.vst = null;        // dernier /v1/vst reçu (null = pas encore de réponse)
    this.vstOld = false;    // le moteur répond « route inconnue » à /v1/vst : version sans plugins VST3
    this.padsOld = false;   // le moteur répond « route inconnue » à /v1/pads : version sans soundboard
    this.problem = null;    // no_token | engine_off | unauthorized | error | null
    this.timer = null; this.running = false;
  }

  // ---- cycle de vie -------------------------------------------------------
  start() { if (this.running) return; this.running = true; this.#loop(); }
  stop() { this.running = false; clearTimeout(this.timer); this.timer = null; }
  async #loop() {
    if (!this.running) return;
    await this.tick();
    if (this.running) this.timer = setTimeout(() => this.#loop(), this.#restarting() ? POLL_RESTART_MS : this.problem ? POLL_FAIL_MS : this.#padPlaying() ? POLL_PADS_MS : POLL_OK_MS);
  }

  #restarting() { const t = this.now(); return [...this.instances.values()].some((i) => i.active && (i.type === 'restart' || i.type === 'restartaudio') && (i.restartUntil > t || i.audioUntil > t)); }

  #padPlaying() { return this.pads?.some((p) => p.playing) && [...this.instances.values()].some((i) => i.active && PAD_TYPES.has(i.type)); }

  async tick() {
    const act = [...this.instances.values()].filter((i) => i.active);
    if (act.length === 0) return;
    let problem = null;
    if (act.some((i) => !PAD_TYPES.has(i.type))) {
      const r = await this.client.state();
      if (r.ok) this.state = r.data; else problem = PROBLEMS.has(r.reason) ? r.reason : 'error';
    }
    if (act.some((i) => i.type === 'vst') && !problem) {
      const r = await this.client.vst();
      if (r.ok) { this.vst = r.data; this.vstOld = false; }
      else if (r.reason === 'bad_request') { this.vst = null; this.vstOld = true; }          // 404 « plugins VST3 non disponibles » : moteur sans VST3
    }
    if (act.some((i) => PAD_TYPES.has(i.type))) {
      const r = await this.client.pads();
      if (r.ok) {
        this.pads = r.data.pads || []; this.padsOld = false;
        if (typeof r.data.obs_on === 'boolean') this.padsObsOn = r.data.obs_on;
        else if (this.pads.length && this.now() - this.obsAskedAt > OBS_ASK_MS) {     // Soriq 0.38 ne le dit pas dans /v1/pads : on le lit dans l'état, au plus toutes les 2 s
          this.obsAskedAt = this.now();
          const st = await this.client.state();
          if (st.ok) this.padsObsOn = st.data?.master?.obs_on === true;
        }
      }
      else if (r.reason === 'bad_request') { this.pads = []; this.padsOld = true; }          // 404 « route inconnue » : moteur sans soundboard
      else problem = problem ?? (PROBLEMS.has(r.reason) ? r.reason : 'error');
    }
    this.problem = problem;
    const audioWaiting = act.filter((i) => i.type === 'restartaudio' && i.audioUntil > this.now());
    if (audioWaiting.length) { const r = await this.client.audioRestartStatus(); for (const i of audioWaiting) this.#audioProgress(i, r); }
    for (const i of act) if ((i.type === 'restart' || i.type === 'restartaudio') && i.restartUntil) {
      if (problem) i.sawDown = true;                                              // le moteur s'est bien arrêté
      else if (i.sawDown || this.now() >= i.restartUntil) { i.restartUntil = 0; i.sawDown = false; }   // revenu (ou jamais parti : on n'attend pas plus longtemps)
    }
    this.renderAll();
  }

  // ---- événements du deck ------------------------------------------------
  #typeOf(msg) { return String(msg.uuid ?? '').split('.').pop(); }

  onAdd(msg) {
    const type = this.#typeOf(msg);
    if (!['fader', 'mute', 'route', 'step', 'pad', 'stopall', 'padroute', 'padstep', 'restart', 'restartaudio', 'fx', 'voicepre', 'teq', 'master', 'masterstep', 'mastertoggle', 'vst', 'cutall'].includes(type)) return;
    let inst = this.instances.get(msg.context);
    if (!inst) {
      inst = { context: msg.context, type, active: true, settings: cleanSettings({}), model: new (MASTER_TYPES.has(type) ? MasterModel : FaderModel)({ now: this.now }), lastKey: null, timer: null, sending: false, again: false, lastToggle: -Infinity, armedUntil: 0, restartUntil: 0, audioUntil: 0, doneUntil: 0, doneMs: 0, refusedUntil: 0, sawDown: false, armTimer: null, saved: new Map() };
      this.instances.set(msg.context, inst);
    }
    this.onParam(msg);
    if (this.running && !(PAD_TYPES.has(type) ? this.pads : this.state)) this.tick();   // premier affichage sans attendre le prochain tour
  }

  onParam(msg) {
    const inst = this.instances.get(msg.context);
    if (!inst) return;
    inst.settings = cleanSettings(msg.param || {});
    inst.model.step = inst.settings.step;
    if (inst.settings.dir || msg.param?.port) this.client.configure({ dir: inst.settings.dir || undefined, port: msg.param?.port });
    inst.lastKey = null;
    this.render(inst);
  }

  onSetActive(msg) {
    const inst = this.instances.get(msg.context);
    if (!inst) return;
    inst.active = !!msg.active; inst.lastKey = null;
    if (inst.active) this.render(inst);
  }

  onClear(msg) {
    for (const item of msg.param || []) {
      const inst = this.instances.get(item.context);
      if (inst) { clearTimeout(inst.timer); clearTimeout(inst.armTimer); clearTimeout(inst.doneTimer); this.instances.delete(item.context); }
    }
  }

  // touche pressée (ou molette enfoncée)
  async onPress(msg) {
    const inst = this.instances.get(msg.context);
    if (!inst) return;
    const t = this.now();
    // un pad « restart » peut être martelé (relancer deux fois ne fait pas de mal) ; les autres touches basculent : doublon ignoré
    if (!(inst.type === 'pad' && inst.settings.mode !== 'toggle')) {
      if (t - inst.lastToggle < DEDUPE_MS) return;
      inst.lastToggle = t;
    }
    if (PAD_TYPES.has(inst.type)) { await this.#pressPad(inst); return; }
    if (inst.type === 'restart') { await this.#pressRestart(inst, t); return; }
    if (inst.type === 'restartaudio') { await this.#pressRestartAudio(inst, t); return; }
    if (inst.type === 'master' || inst.type === 'masterstep' || inst.type === 'mastertoggle') { await this.#pressMaster(inst); return; }
    if (inst.type === 'vst') { await this.#pressVst(inst); return; }
    if (inst.type === 'cutall') { await this.#pressCutAll(inst); return; }
    const src = this.#source(inst);
    if (!src) { this.render(inst); return; }
    if (inst.type === 'step') {
      if (inst.model.db === null) inst.model.sync(src[`${inst.settings.path}_db`]);
      if (inst.model.nudge(inst.settings.dirUp === 'down' ? -1 : 1)) { this.render(inst); await this.#flush(inst); }
      return;
    }
    if (inst.type === 'fx') {
      if (typeof src.fx?.[fxField(inst.settings.effect)] !== 'boolean') { this.render(inst); return; }   // source sans effets ou moteur trop ancien : on n'envoie rien (un refus ferait croire à une panne générale)
      this.#applyResult(await this.client.setFx(src.id, { [fxField(inst.settings.effect)]: 'toggle' }));
      return;
    }
    if (inst.type === 'teq') {
      if (typeof src.teq?.teq_on !== 'boolean') { this.render(inst); return; }   // piste sans égaliseur (micro, bip, soundboard) ou moteur trop ancien : rien n'est envoyé
      this.#applyResult(await this.client.setTeq(src.id, teqPressFields(src.teq, inst.settings.teqMode)));   // un seul envoi : allumé + 5 bandes + fréquences + gain d'entrée d'un coup
      return;
    }
    if (inst.type === 'route') {
      if (this.#routeProblem(src)) { this.render(inst); return; }   // pas de 2e sortie ou moteur ancien : rien n'est envoyé (le moteur ignorerait l'ordre)
      this.#applyResult(await this.client.setSends(src.id, { [destField(inst.settings.dest)]: 'toggle' }));
      return;
    }
    if (inst.type === 'voicepre') {
      if (typeof src.fx?.voice_on !== 'boolean') { this.render(inst); return; }   // moteur sans changeur de voix (version < 0.10) : rien n'est envoyé
      this.#applyResult(await this.client.setFx(src.id, voicePressFields(src.fx, inst.settings.preset)));   // un seul envoi : allumé + hauteur + timbre d'un coup
      return;
    }
    const r = await this.client.setSends(src.id, { [`${inst.settings.path}_mute`]: 'toggle' });
    this.#applyResult(r);
  }

  // rotation de molette : +1 droite, -1 gauche ; fine = molette enfoncée
  onRotate(msg, dir, fine) {
    const inst = this.instances.get(msg.context);
    if (!inst) return;
    if (inst.type === 'master') {
      if (this.problem || this.#masterProblem(inst)) return;        // moteur absent, trop ancien ou sans sortie Live : la molette ne fait rien
      if (inst.model.db === null) inst.model.sync(this.#masterDb(inst));
      if (!inst.model.rotate(dir, fine)) return;
      this.render(inst);
      if (!inst.timer) inst.timer = setTimeout(() => { inst.timer = null; this.#flush(inst); }, SEND_DELAY_MS);
      return;
    }
    if (inst.type !== 'fader') return;
    const src = this.#source(inst);
    if (!src) return;
    if (inst.model.db === null) inst.model.sync(src[`${inst.settings.path}_db`]);
    if (!inst.model.rotate(dir, fine)) return;
    this.render(inst);
    if (!inst.timer) inst.timer = setTimeout(() => { inst.timer = null; this.#flush(inst); }, SEND_DELAY_MS);
  }

  // l'inspecteur demande la liste des sources (ou des pads) du moteur
  async onSendToPlugin(msg) {
    const p = msg.payload || {};
    if (p.ask !== 'sources' && p.ask !== 'pads') return;
    this.client.configure({ dir: typeof p.engineDir === 'string' && p.engineDir ? p.engineDir : undefined, port: p.port });
    if (p.ask === 'pads') {
      const r = await this.client.pads();
      const problem = r.ok ? null : r.reason === 'bad_request' ? 'old_engine' : r.reason;
      this.ud.sendToPropertyInspector({ pads: r.ok ? (r.data.pads || []).map(({ id, name }) => ({ id, name })) : [], problem }, msg.context);
      return;
    }
    const r = await this.client.state();
    this.ud.sendToPropertyInspector({ sources: r.ok ? (r.data.sources || []).map(({ id, name, orig_name, kind, teq }) => ({ id, name, orig_name: orig_name ?? name, kind: kind ?? '', teq: !!teq })) : [], problem: r.ok ? null : r.reason }, msg.context);
  }

  // ---- interne ------------------------------------------------------------
  // « Part vers » n'a de sens que si le moteur a un 2e câble (Live) ; sinon tout part au Vocal et l'interrupteur serait sans effet
  #routeProblem(src) {
    if (typeof src?.to_stream !== 'boolean' || typeof src?.to_obs !== 'boolean') return 'no_route';
    return this.state?.master?.obs_on === true ? null : 'no_live';
  }
  #source(inst) { return resolveSource(this.state?.sources, inst.settings); }
  #pad(inst) { return resolvePad(this.pads, inst.settings); }

  // double appui : le 1er arme la touche (« CONFIRMER ? » pendant CONFIRM_MS), le 2e envoie l'ordre. Jamais d'ordre si le moteur est injoignable.
  async #pressRestart(inst, t) {
    if (inst.restartUntil > t) return;                          // déjà en cours : on n'en lance pas un deuxième
    if (this.problem || !this.state) { inst.armedUntil = 0; this.render(inst); return; }
    if (inst.armedUntil <= t) {
      inst.armedUntil = t + CONFIRM_MS;
      clearTimeout(inst.armTimer);
      inst.armTimer = setTimeout(() => { inst.armTimer = null; if (inst.armedUntil <= this.now()) this.render(inst); }, CONFIRM_MS + 20);
      inst.armTimer.unref?.();
      this.render(inst);
      return;
    }
    inst.armedUntil = 0; clearTimeout(inst.armTimer); inst.armTimer = null;
    const r = await this.client.restartEngine();
    if (r.ok) { inst.restartUntil = this.now() + RESTART_WAIT_MS; inst.sawDown = false; }
    else if (r.reason === 'bad_request') inst.refusedUntil = this.now() + 4000;       // moteur sans cette route (avant 0.22b) : seule cette touche le dit
    else this.problem = PROBLEMS.has(r.reason) ? r.reason : 'error';
    this.renderAll();
    if (this.running) setTimeout(() => this.tick(), POLL_RESTART_MS);
  }

  // « redémarrer l'audio » : un seul appui (c'est la touche « ça grésille, tout de suite »). Jamais d'ordre si le moteur est injoignable ou déjà en train de redémarrer.
  async #pressRestartAudio(inst, t) {
    if (inst.audioUntil > t || inst.restartUntil > t) return;
    if (this.problem || !this.state) { this.render(inst); return; }
    const r = await this.client.restartAudio();
    if (r.ok) { inst.audioUntil = this.now() + AUDIO_WAIT_MS; inst.doneUntil = 0; }
    else if (r.reason === 'bad_request') inst.refusedUntil = this.now() + 4000;       // moteur d'avant la v0.22b
    else this.problem = PROBLEMS.has(r.reason) ? r.reason : 'error';
    this.renderAll();
    if (this.running) setTimeout(() => this.tick(), POLL_RESTART_MS);
  }

  // suite d'un redémarrage léger : fini (on affiche la durée), échec ou moteur disparu (il se relance entièrement : on attend comme pour « redémarrer le moteur »)
  #audioProgress(inst, r) {
    const t = this.now();
    if (r.ok && r.data?.state === 'running') return;
    inst.audioUntil = 0;
    if (r.ok && r.data?.state === 'done') { inst.doneUntil = t + DONE_SHOW_MS; inst.doneMs = Number(r.data.last_ms) || 0; return; }
    if (r.ok && r.data?.state !== 'failed') return;                                   // « idle » : rien en cours
    if (!r.ok && r.reason === 'bad_request') { inst.refusedUntil = t + 4000; return; }
    inst.restartUntil = t + RESTART_WAIT_MS; inst.sawDown = false;                    // échec ou moteur disparu : relance complète en cours
  }

  async #pressPad(inst) {
    if (inst.type === 'stopall') {
      const r = await this.client.stopAllPads();
      if (r.ok && this.pads) for (const p of this.pads) p.playing = false;
      else if (!r.ok) this.problem = PROBLEMS.has(r.reason) ? r.reason : 'error';
    } else {
      const pad = this.#pad(inst);
      if (!pad) { this.render(inst); return; }               // pad absent : jamais « le pad qui a pris son numéro »
      if (inst.type === 'padroute' || inst.type === 'padstep') { await this.#pressPadSetting(inst, pad); return; }
      const r = await this.client.playPad(pad.id, inst.settings.mode);
      if (r.ok) {
        pad.playing = r.data.command === 'play' || (r.data.command === 'none' && pad.playing);   // la réponse est donnée avant que le son démarre : on l'affiche tout de suite, la relecture confirmera
        this.problem = null;
      } else this.problem = PROBLEMS.has(r.reason) ? r.reason : 'error';
    }
    this.renderAll();
    if (this.running) setTimeout(() => this.tick(), PAD_REFRESH_MS);
  }

  // touches « où sort ce pad » et « volume du pad » : un seul envoi, la touche affiche la réponse du moteur
  async #pressPadSetting(inst, pad) {
    if (!padHasRoutes(pad)) { this.render(inst); return; }          // moteur d'avant la 0.38 : rien n'est envoyé
    const s = inst.settings;
    let fields;
    if (inst.type === 'padroute') {
      if (s.padDest === 'live' && !this.padsObsOn) { this.render(inst); return; }   // pas de sortie Live : l'ordre ne servirait à rien
      fields = { [padDestField(s.padDest)]: 'toggle' };
    } else fields = { gain_db: clampPadDb((Number(pad.gain_db) || 0) + (s.dirUp === 'down' ? -1 : 1) * s.step) };
    const r = await this.client.setPad(pad.id, fields);
    if (r.ok && r.data && this.pads) { const i = this.pads.findIndex((p) => p.id === r.data.id); if (i >= 0) this.pads[i] = r.data; this.problem = null; }
    else if (!r.ok) this.problem = PROBLEMS.has(r.reason) ? r.reason : 'error';
    this.renderAll();
  }

  // ---- touches générales ----------------------------------------------------------------------------
  // niveau actuel de la sortie choisie (dB), ou null si le moteur ne le dit pas (absent, ou trop ancien)
  #masterDb(inst) {
    const v = this.state?.master?.[masterOutField(inst.settings.out)];
    return typeof v === 'number' ? v : null;
  }
  // « Part vers Live » n'a de sens que si la sortie Live existe
  #masterProblem(inst) {
    if (!this.state) return 'wait';
    const m = this.state.master;
    if (!m) return 'no_master';
    if (inst.type === 'mastertoggle') return typeof m[masterToggleField(inst.settings.toggle)] === 'boolean' ? null : 'no_master';
    if (typeof m[masterOutField(inst.settings.out)] !== 'number') return 'no_master';
    return inst.settings.out === 'live' && m.obs_on !== true ? 'no_live' : null;
  }
  #applyMaster(r, redraw = true) {
    if (r.ok && r.data && this.state) { this.state.master = { ...this.state.master, ...r.data }; this.problem = null; }
    else if (!r.ok) this.problem = PROBLEMS.has(r.reason) ? r.reason : 'error';
    if (redraw) this.renderAll();
  }
  async #pressMaster(inst) {
    if (this.problem || this.#masterProblem(inst)) { this.render(inst); return; }      // rien n'est envoyé si le moteur n'est pas là, trop ancien, ou sans sortie Live
    const s = inst.settings;
    if (inst.type === 'mastertoggle') { this.#applyMaster(await this.client.setMaster({ [masterToggleField(s.toggle)]: 'toggle' })); return; }
    if (inst.type === 'master') {   // appui sur la molette : retour à 0 dB (l'affichage suit le moteur tout de suite)
      clearTimeout(inst.timer); inst.timer = null; inst.model.dirty = false; inst.model.db = null; inst.model.lastLocal = -Infinity;
      this.#applyMaster(await this.client.setMaster({ [masterOutField(s.out)]: 0 })); return;
    }
    if (inst.model.db === null) inst.model.sync(this.#masterDb(inst));
    if (inst.model.nudge(s.dirUp === 'down' ? -1 : 1)) { this.render(inst); await this.#flush(inst); }
  }
  // un plugin VST3 : allumé / éteint. Un emplacement vide ou en erreur : rien n'est envoyé.
  async #pressVst(inst) {
    const slot = this.vst?.slots?.[inst.settings.slot];
    if (this.problem || this.vstOld || vstSlotStatus(slot) !== 'ok') { this.render(inst); return; }
    const r = await this.client.setVstSlot(inst.settings.slot, { on: 'toggle' });
    if (r.ok && r.data?.slots) { this.vst = r.data; this.problem = null; }
    else if (!r.ok) this.problem = PROBLEMS.has(r.reason) ? r.reason : r.reason === 'bad_request' ? this.problem : 'error';
    this.renderAll();
  }
  // Tout couper : la même règle que le bouton de la page. 1er appui : on retient l'état de chaque source et on coupe tout ; 2e appui : on remet chacune comme avant.
  async #pressCutAll(inst) {
    const list = this.state?.sources;
    if (this.problem || !list?.length) { this.render(inst); return; }
    const cutting = !allCut(list);
    const jobs = list.map((x) => {
      if (cutting) { inst.saved.set(x.id, [!!x.head_mute, !!x.stream_mute]); return this.client.setSends(x.id, { head_mute: true, stream_mute: true }); }
      const o = inst.saved.get(x.id) ?? [false, false];
      return this.client.setSends(x.id, { head_mute: o[0], stream_mute: o[1] });
    });
    const results = await Promise.all(jobs);
    for (const r of results) this.#applyResult(r, false);
    this.renderAll();
  }

  async #flush(inst) {
    if (inst.sending) { inst.again = true; return; }
    inst.sending = true;
    try {
      do {
        inst.again = false;
        const v = inst.model.take();
        if (v === null) break;
        if (MASTER_TYPES.has(inst.type)) { this.#applyMaster(await this.client.setMaster({ [masterOutField(inst.settings.out)]: v }), false); continue; }
        const src = this.#source(inst);
        if (!src) break;
        this.#applyResult(await this.client.setSends(src.id, { [`${inst.settings.path}_db`]: v }), false);
      } while (inst.again || inst.model.dirty);
    } finally { inst.sending = false; }
  }

  #applyResult(r, redraw = true) {
    if (r.ok && r.data && this.state?.sources) {
      const i = this.state.sources.findIndex((s) => s.id === r.data.id);
      if (i >= 0) this.state.sources[i] = r.data;
      this.problem = null;
    } else if (!r.ok) {
      this.problem = PROBLEMS.has(r.reason) ? r.reason : 'error';
    }
    if (redraw) this.renderAll();
  }

  renderAll() { for (const inst of this.instances.values()) this.render(inst); }

  renderPad(inst) {
    const s = inst.settings, pad = this.#pad(inst);
    let problem = this.problem;
    if (!problem) problem = this.padsOld ? 'old_engine' : !this.pads ? 'wait' : this.pads.length === 0 ? 'no_pads' : (inst.type === 'pad' || inst.type === 'padroute' || inst.type === 'padstep') && !pad ? 'pad_missing' : null;
    let icon, text = '';
    if (inst.type === 'stopall') {
      const n = (this.pads || []).filter((p) => p.playing).length;
      icon = stopAllIcon({ playingCount: n, problem }); text = problem ? '' : n > 0 ? `${n} en cours` : 'RIEN';
    } else if (inst.type === 'padroute') {
      const known = padHasRoutes(pad), live = s.padDest === 'live';
      const p = problem ?? (!known ? 'old_engine' : live && !this.padsObsOn ? 'no_live' : null);
      const on = !!pad?.[padDestField(s.padDest)];
      icon = padRouteIcon({ dest: s.padDest, padName: pad?.name ?? s.padName, on, problem: p }); text = p ? '' : on ? 'ACTIF' : 'COUPÉ';
      problem = p;
    } else if (inst.type === 'padstep') {
      const p = problem ?? (padHasRoutes(pad) ? null : 'old_engine');
      icon = padStepIcon({ padName: pad?.name ?? s.padName, dir: s.dirUp, problem: p });
      text = p ? '' : `${(Number(pad.gain_db) || 0) > 0 ? '+' : ''}${(Number(pad.gain_db) || 0).toFixed(1)} dB`;
      problem = p;
    } else {
      const known = padHasRoutes(pad);
      icon = padIcon({ name: pad?.name ?? s.padName, playing: !!pad?.playing, mode: s.mode, problem, progress: pad?.progress, dests: known ? { head: pad.to_head, stream: pad.to_stream, obs: pad.to_obs } : null, loop: !!pad?.loop, obsOn: this.padsObsOn });
      text = problem ? '' : pad.playing ? 'EN COURS' : `${pad.seconds.toFixed(1)} s`;
    }
    const prog = pad?.playing ? Math.round((pad.progress || 0) * 20) : 0;   // 20 pas : la touche se redessine sans saturer le deck
    const key = `${icon.length}|${icon.slice(-60)}|${text}|${problem}|${pad?.playing ? 1 : 0}|${prog}|${s.mode}|${s.padDest}|${pad?.name ?? s.padName}|${this.padsObsOn ? 1 : 0}|${pad ? `${pad.to_head}${pad.to_stream}${pad.to_obs}${pad.loop}` : ''}`;
    if (key === inst.lastKey) return;
    inst.lastKey = key;
    this.ud.setBaseDataIcon(inst.context, icon, text);
  }

  renderGeneral(inst) {
    const s = inst.settings;
    let icon, text = '', problem = this.problem;
    if (inst.type === 'vst') {
      const slot = this.vst?.slots?.[s.slot], status = vstSlotStatus(slot);
      problem = problem ?? (!this.state ? 'wait' : this.vstOld ? 'no_vst' : !this.vst ? 'wait' : status === 'missing' ? 'no_vst' : null);
      const on = status === 'ok' && slot.on === true;
      icon = vstIcon({ slot: s.slot, name: slot?.name ?? '', status, on, problem });
      text = problem ? '' : status === 'ok' ? (on ? 'ACTIF' : 'COUPÉ') : status === 'empty' ? 'VIDE' : status === 'loading' ? '…' : 'ERREUR';
    } else if (inst.type === 'cutall') {
      const list = this.state?.sources;
      problem = problem ?? (this.state ? null : 'wait');
      const cut = allCut(list);
      icon = cutAllIcon({ cut, count: list?.length ?? 0, problem });
      text = problem ? '' : !list?.length ? 'AUCUNE' : cut ? 'COUPÉ' : 'PRÊT';
    } else {
      problem = problem ?? this.#masterProblem(inst);
      if (inst.type === 'mastertoggle') {
        const on = !problem && this.state.master[masterToggleField(s.toggle)] === true;
        icon = masterToggleIcon({ what: s.toggle, on, problem }); text = problem ? '' : on ? 'ACTIF' : 'COUPÉ';
      } else {
        let db = !problem ? this.#masterDb(inst) : 0;
        if (inst.type === 'master' && !problem) { inst.model.sync(db); if (inst.model.db !== null) db = inst.model.db; }
        db = clampMasterDb(db ?? 0);
        icon = inst.type === 'master' ? masterIcon({ out: s.out, db, problem }) : masterStepIcon({ out: s.out, dir: s.dirUp, problem });
        text = problem ? '' : `${db > 0 ? '+' : ''}${db.toFixed(1)} dB`;
      }
    }
    let h = 0; for (let i = 0; i < icon.length; i += 7) h = (h * 31 + icon.charCodeAt(i)) | 0;   // l'icône entière compte (le nom d'un plugin peut changer sans changer la longueur)
    const key = `${icon.length}|${h}|${text}|${problem}`;
    if (key === inst.lastKey) return;
    inst.lastKey = key;
    this.ud.setBaseDataIcon(inst.context, icon, text);
  }

  renderRestart(inst) {
    const t = this.now(), audio = inst.type === 'restartaudio';
    const waiting = inst.restartUntil > t || inst.audioUntil > t, done = audio && !waiting && inst.doneUntil > t;
    const armed = !audio && !waiting && inst.armedUntil > t;
    // pendant le redémarrage, « moteur éteint » est normal : la touche affiche « en cours », pas une alerte
    const problem = waiting ? null : inst.refusedUntil > t ? 'old_engine' : this.problem ?? (this.state ? null : 'wait');
    const phase = waiting ? 'wait' : done && !problem ? 'done' : armed && !problem ? 'confirm' : 'idle';
    const icon = restartIcon({ phase, problem, kind: audio ? 'audio' : 'engine' });
    const text = problem ? '' : phase === 'wait' ? '…' : phase === 'done' ? `${(inst.doneMs / 1000).toFixed(1).replace('.', ',')} s` : phase === 'confirm' ? 'APPUIE ENCORE' : 'PRÊT';
    const key = `${icon.length}|${icon.slice(-40)}|${text}|${problem}`;
    if (key === inst.lastKey) return;
    inst.lastKey = key;
    this.ud.setBaseDataIcon(inst.context, icon, text);
    if (done && !inst.doneTimer) inst.doneTimer = setTimeout(() => { inst.doneTimer = null; this.render(inst); }, DONE_SHOW_MS + 20), inst.doneTimer.unref?.();
  }

  render(inst) {
    if (!inst.active) return;
    if (inst.type === 'restart' || inst.type === 'restartaudio') { this.renderRestart(inst); return; }
    if (PAD_TYPES.has(inst.type)) { this.renderPad(inst); return; }
    if (inst.type === 'master' || inst.type === 'masterstep' || inst.type === 'mastertoggle' || inst.type === 'vst' || inst.type === 'cutall') { this.renderGeneral(inst); return; }
    const s = inst.settings, src = this.#source(inst);
    const problem = this.problem ?? (src ? null : this.state ? 'missing' : 'wait');   // 'wait' : le moteur n'a pas encore répondu
    let icon, text = '';
    const name = src?.name ?? s.sourceName, muted = !!src?.[`${s.path}_mute`];
    let db = src ? fromEngineDb(src[`${s.path}_db`]) : 0;
    if (inst.type === 'fader' || inst.type === 'step') { if (src) inst.model.sync(src[`${s.path}_db`]); if (inst.model.db !== null) db = inst.model.db; }
    if (inst.type === 'fx') {
      // un moteur sans effets pour cette source (ou trop ancien pour l'anti-bruit de voix) : la touche le dit au lieu de mentir
      const known = src?.fx && typeof src.fx[fxField(s.effect)] === 'boolean';
      const p = problem ?? (known ? null : 'no_fx');
      const on = !!src?.fx?.[fxField(s.effect)];
      icon = fxIcon({ effect: s.effect, sourceName: name, on, problem: p }); text = p ? '' : on ? 'ACTIF' : 'COUPÉ';
    }
    else if (inst.type === 'teq') {
      const known = typeof src?.teq?.teq_on === 'boolean';
      const p = problem ?? (known ? null : 'no_teq');
      const on = teqModeActive(src?.teq, s.teqMode);
      icon = teqIcon({ mode: s.teqMode, sourceName: name, on, problem: p }); text = p ? '' : on ? 'ACTIF' : 'COUPÉ';
    }
    else if (inst.type === 'voicepre') {
      const known = src?.fx && typeof src.fx.voice_on === 'boolean';
      const p = problem ?? (known ? null : 'no_fx');
      const on = voicePresetActive(src?.fx, s.preset);
      icon = voiceIcon({ preset: s.preset, sourceName: name, on, problem: p }); text = p ? '' : on ? 'ACTIF' : 'COUPÉ';
    }
    else if (inst.type === 'route') {
      const p = problem ?? this.#routeProblem(src);
      const on = !!src?.[destField(s.dest)];
      icon = routeIcon({ dest: s.dest, sourceName: name, on, problem: p }); text = p ? '' : on ? 'ACTIF' : 'COUPÉ';
    }
    else if (problem) { icon = (inst.type === 'step' ? stepIcon : inst.type === 'mute' ? muteIcon : faderIcon)({ problem }); }
    else if (inst.type === 'fader') { icon = faderIcon({ path: s.path, sourceName: name, db, muted }); text = muted ? 'MUET' : formatDb(db); }
    else if (inst.type === 'step') { icon = stepIcon({ path: s.path, sourceName: name, dir: s.dirUp }); text = formatDb(db); }
    else { icon = muteIcon({ path: s.path, sourceName: name, muted }); text = muted ? 'MUET' : 'ACTIF'; }
    const key = `${icon.length}|${icon.slice(-40)}|${text}|${problem}`;
    if (key === inst.lastKey) return;
    inst.lastKey = key;
    this.ud.setBaseDataIcon(inst.context, icon, text);
  }
}
