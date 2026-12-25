// Client de l'API locale du moteur Soriq (127.0.0.1 seulement). Aucune dépendance : fetch et fs de Node 20.
// Le jeton est lu dans soriq-token.txt, écrit par le moteur à côté de soriq_engine.exe, et relu si le moteur
// a été relancé (nouveau jeton → 401 → une seule relecture, puis on réessaie une fois).
import { readFile } from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';

export const TOKEN_FILE = 'soriq-token.txt';
export const DEFAULT_PORT = 17900;

// Dossiers où chercher le jeton : celui réglé dans l'inspecteur d'abord, puis des endroits usuels.
export function candidateDirs(configured, env = process.env, home = os.homedir()) {
  const out = [];
  const add = (d) => {
    if (typeof d !== 'string') return;
    const v = d.trim().replace(/^"+|"+$/g, '');
    if (v && !out.includes(v)) out.push(v);
  };
  add(configured);
  add(env.SORIQ_DIR);
  // Dossier de l'installeur (Soriq-Setup) : c'est là que Soriq.exe écrit soriq-token.txt.
  add(path.join(env.LOCALAPPDATA || path.join(home, 'AppData', 'Local'), 'Programs', 'Soriq'));
  add(path.join(home, 'Desktop'));
  add(path.join(home, 'Downloads'));
  add(path.join(home, 'Documents', 'Soriq'));
  return out;
}

export function cleanPort(p) {
  const n = Number(p);
  return Number.isInteger(n) && n >= 1024 && n <= 65535 ? n : DEFAULT_PORT;
}

export class SoriqClient {
  constructor({ dir = '', port = DEFAULT_PORT, fetchImpl = globalThis.fetch, timeoutMs = 1500, readFileImpl = readFile, env = process.env, home = os.homedir() } = {}) {
    this.dir = dir; this.port = cleanPort(port);
    this.fetchImpl = fetchImpl; this.timeoutMs = timeoutMs; this.readFileImpl = readFileImpl; this.env = env; this.home = home;
    this.token = null;
  }

  configure({ dir, port }) {
    // un port vide ou absurde dans l'inspecteur ne doit pas écraser celui qui marche : on garde l'actuel
    const asked = Number(port);
    const p = port !== undefined && port !== null && port !== '' && Number.isInteger(asked) && asked >= 1024 && asked <= 65535 ? asked : this.port;
    const d = typeof dir === 'string' ? dir : this.dir;
    if (d !== this.dir || p !== this.port) { this.dir = d; this.port = p; this.token = null; }
  }

  // Tous les jetons valides trouvés, dans l'ordre des dossiers (un vieux soriq-token.txt oublié dans Téléchargements ne doit pas masquer le bon).
  async loadTokens() {
    const out = [];
    for (const d of candidateDirs(this.dir, this.env, this.home)) {
      try {
        const t = String(await this.readFileImpl(path.join(d, TOKEN_FILE), 'utf8')).trim();
        if (/^[A-Za-z0-9]{8,128}$/.test(t) && !out.includes(t)) out.push(t);
      } catch { /* dossier sans jeton : on essaie le suivant */ }
    }
    return out;
  }

  async loadToken() {
    this.token = (await this.loadTokens())[0] ?? null;
    return this.token;
  }

  async #send(token, method, pathAndQuery) {
    let res;
    try {
      res = await this.fetchImpl(`http://127.0.0.1:${this.port}${pathAndQuery}`, {
        method, headers: { 'X-Soriq-Token': token }, signal: AbortSignal.timeout(this.timeoutMs),
      });
    } catch {
      return { ok: false, reason: 'engine_off' };
    }
    if (res.status === 401) return { ok: false, reason: 'unauthorized', status: 401 };
    let data = null;
    try { data = await res.json(); } catch { /* corps vide ou illisible */ }
    if (!res.ok) return { ok: false, reason: res.status === 400 || res.status === 404 ? 'bad_request' : 'error', status: res.status, message: data?.error };
    return { ok: true, data };
  }

  // Retourne toujours un objet, jamais d'exception : { ok:true, data } ou { ok:false, reason, status?, message? }
  // reason : no_token | engine_off | unauthorized | bad_request | error
  // Jeton refusé (moteur relancé, ou mauvais fichier trouvé en premier) : on relit les fichiers et on essaie chacun des jetons trouvés.
  async request(method, pathAndQuery) {
    if (!this.token) await this.loadToken();
    if (!this.token) return { ok: false, reason: 'no_token' };
    let r = await this.#send(this.token, method, pathAndQuery);
    if (r.reason !== 'unauthorized') return r;
    this.token = null;
    for (const t of await this.loadTokens()) {
      r = await this.#send(t, method, pathAndQuery);
      if (r.reason !== 'unauthorized') { if (r.reason !== 'engine_off') this.token = t; return r; }
    }
    return { ok: false, reason: 'unauthorized', status: 401 };
  }

  state() { return this.request('GET', '/v1/state'); }

  // fields : { head_db, stream_db, head_mute, stream_mute } — tout ce qui est absent reste inchangé côté moteur
  setSends(id, fields) {
    if (!Number.isInteger(id) || id < 0) return Promise.resolve({ ok: false, reason: 'bad_request', message: 'source invalide' });
    const q = new URLSearchParams();
    for (const [k, v] of Object.entries(fields)) q.set(k, typeof v === 'boolean' ? (v ? '1' : '0') : String(v));
    return this.request('POST', `/v1/sources/${id}/sends?${q.toString()}`);
  }

  // effets d'une source : { nr_on, gate_on, eq_on, comp_on } (true / false / 'toggle'). Réponse : la source avec son état d'effets.
  setFx(id, fields) {
    if (!Number.isInteger(id) || id < 0) return Promise.resolve({ ok: false, reason: 'bad_request', message: 'source invalide' });
    const q = new URLSearchParams();
    for (const [k, v] of Object.entries(fields)) q.set(k, typeof v === 'boolean' ? (v ? '1' : '0') : String(v));
    return this.request('POST', `/v1/sources/${id}/fx?${q.toString()}`);
  }

  // égaliseur de piste (applications, périphériques) : { teq_on, teq_b1_db…teq_b5_db, teq_b1_hz…teq_b5_hz, teq_preamp_db }
  setTeq(id, fields) {
    if (!Number.isInteger(id) || id < 0) return Promise.resolve({ ok: false, reason: 'bad_request', message: 'source invalide' });
    const q = new URLSearchParams();
    for (const [k, v] of Object.entries(fields)) q.set(k, typeof v === 'boolean' ? (v ? '1' : '0') : String(v));
    return this.request('POST', `/v1/sources/${id}/teq?${q.toString()}`);
  }

  // réglages généraux : { out_head_db, out_stream_db, out_obs_db (-60 à +12), limiter_on, head_bass_on, head_level_on (true / false / 'toggle') }. Réponse : tous les réglages généraux.
  setMaster(fields) {
    const q = new URLSearchParams();
    for (const [k, v] of Object.entries(fields)) q.set(k, typeof v === 'boolean' ? (v ? '1' : '0') : String(v));
    return this.request('POST', `/v1/master?${q.toString()}`);
  }

  // plugins VST3 : vst() = { max, slots:[{ i, state:'empty'|'loading'|'ok'|'error', name, on, head… }] } ; setVstSlot(i, { on }) bascule l'emplacement i. Réponse : tout l'état VST3.
  vst() { return this.request('GET', '/v1/vst'); }
  setVstSlot(i, fields) {
    if (!Number.isInteger(i) || i < 0 || i > 3) return Promise.resolve({ ok: false, reason: 'bad_request', message: 'emplacement invalide' });
    const q = new URLSearchParams();
    for (const [k, v] of Object.entries(fields)) q.set(k, typeof v === 'boolean' ? (v ? '1' : '0') : String(v));
    return this.request('POST', `/v1/vst/slots/${i}?${q.toString()}`);
  }

  // soundboard — pads() : { pads:[{id,name,seconds,playing,progress,gain_db,to_head,to_stream,to_obs,loop}], obs_on }
  pads() { return this.request('GET', '/v1/pads'); }
  // mode : restart (repart du début), toggle (relancer = arrêter), ignore (déjà en lecture = rien). Réponse : { command:'play'|'stop'|'none', pad }
  playPad(id, mode = 'restart') {
    if (!Number.isInteger(id) || id < 0) return Promise.resolve({ ok: false, reason: 'bad_request', message: 'pad invalide' });
    if (!['restart', 'toggle', 'ignore'].includes(mode)) return Promise.resolve({ ok: false, reason: 'bad_request', message: 'mode invalide' });
    return this.request('POST', `/v1/pads/${id}/play?mode=${mode}`);
  }
  // réglages d'un pad : { to_head, to_stream, to_obs, loop } (true / false / 'toggle') et gain_db. Réponse : le pad.
  setPad(id, fields) {
    if (!Number.isInteger(id) || id < 0) return Promise.resolve({ ok: false, reason: 'bad_request', message: 'pad invalide' });
    const q = new URLSearchParams();
    for (const [k, v] of Object.entries(fields)) q.set(k, typeof v === 'boolean' ? (v ? '1' : '0') : String(v));
    return this.request('POST', `/v1/pads/${id}/settings?${q.toString()}`);
  }
  stopAllPads() { return this.request('POST', '/v1/pads/stop_all'); }

  // redémarre le moteur (arrêt propre puis relance automatique, nouveau jeton). Réponse : { restarting: true }
  // Un moteur antérieur à 0.22b répond « route inconnue » (404) → reason 'bad_request'.
  restartEngine() { return this.request('POST', '/v1/engine/restart'); }
  // redémarrage LÉGER de l'audio (flux fermés puis rouverts, le programme reste) : restartAudio() lance, audioRestartStatus() suit.
  // État : { state: 'idle'|'running'|'done'|'failed', count, last_ms, message } — « failed » : le moteur se relance entièrement tout seul.
  restartAudio() { return this.request('POST', '/v1/audio/restart'); }
  audioRestartStatus() { return this.request('GET', '/v1/audio/restart'); }
}
