// Fait parler le cerveau du plugin (controller.js, le même que pour Ulanzi) avec le protocole Elgato Stream Deck,
// que Mirabox Stream Dock reprend à l'identique (mêmes noms d'événements, même enregistrement).
import WebSocket from 'ws';
import { SoriqClient } from './soriq-client.js';
import { SoriqController } from './controller.js';

const DIAL_ICON_SIZE = 'icon';

export class StreamDeckHost {
  // args : { port, pluginUUID, registerEvent, info } (venus de la ligne de commande du plugin)
  constructor({ args, client = new SoriqClient(), WebSocketImpl = WebSocket, log = () => {} }) {
    this.args = args; this.log = log; this.WS = WebSocketImpl;
    this.kinds = new Map();          // context → 'Keypad' | 'Encoder'
    this.actions = new Map();        // context → UUID de l'action (le panneau de réglage doit le recevoir en retour)
    this.titles = new Map();         // context → dernier texte envoyé
    this.ctl = new SoriqController({ ud: this, client, log });
    this.ws = null;
  }

  connect() {
    const ws = this.ws = new this.WS(`ws://127.0.0.1:${this.args.port}`);
    ws.on('open', () => { this.#send({ event: this.args.registerEvent, uuid: this.args.pluginUUID }); this.ctl.start(); });
    ws.on('message', (data) => { try { this.#onMessage(JSON.parse(String(data))); } catch (e) { this.log('message illisible :', e?.message ?? e); } });
    ws.on('close', () => { this.ctl.stop(); this.onClose?.(); });
    ws.on('error', (e) => this.log('websocket :', e?.message ?? e));
    return this;
  }

  close() { this.ctl.stop(); try { this.ws?.close(); } catch { /* déjà fermé */ } }

  #send(o) { if (this.ws && this.ws.readyState === 1) this.ws.send(JSON.stringify(o)); }

  #onMessage(m) {
    const ctx = m.context;
    const settings = m.payload?.settings ?? {};
    switch (m.event) {
      case 'willAppear': {
        this.kinds.set(ctx, m.payload?.controller === 'Encoder' ? 'Encoder' : 'Keypad'); this.actions.set(ctx, m.action);
        this.ctl.onAdd({ context: ctx, uuid: m.action, param: settings });
        this.ctl.onSetActive({ context: ctx, active: true });
        break;
      }
      case 'willDisappear': this.ctl.onSetActive({ context: ctx, active: false }); break;
      case 'didReceiveSettings': this.ctl.onParam({ context: ctx, param: settings }); break;
      case 'keyDown': case 'dialDown': this.ctl.onPress({ context: ctx }); break;
      case 'dialRotate': {
        const t = Number(m.payload?.ticks) || 0, dir = t > 0 ? 1 : -1, fine = !!m.payload?.pressed;
        for (let i = 0; i < Math.min(Math.abs(t), 20); i++) this.ctl.onRotate({ context: ctx }, dir, fine);
        break;
      }
      case 'sendToPlugin': if (m.action) this.actions.set(ctx, m.action); this.ctl.onSendToPlugin({ context: ctx, payload: m.payload ?? {} }); break;
      default: break;
    }
  }

  // ---- ce que le cerveau appelle (même forme que le deck Ulanzi) ----
  setBaseDataIcon(context, icon, text) {
    if (this.kinds.get(context) === 'Encoder') {
      this.#send({ event: 'setFeedback', context, payload: { [DIAL_ICON_SIZE]: icon, value: text || '' } });
      return;
    }
    this.#send({ event: 'setImage', context, payload: { image: icon, target: 0 } });
    if (this.titles.get(context) !== (text || '')) { this.titles.set(context, text || ''); this.#send({ event: 'setTitle', context, payload: { title: text || '', target: 0 } }); }
  }

  sendToPropertyInspector(payload, context) {
    this.#send({ event: 'sendToPropertyInspector', context, action: this.actions.get(context), payload });
  }
}
