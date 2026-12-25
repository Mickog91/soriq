// Point d'entrée lancé par Stream Deck / Stream Dock : node plugin.js -port N -pluginUUID X -registerEvent E -info JSON
import { StreamDeckHost } from './sd-adapter.js';

function parseArgs(argv) {
  const a = {};
  for (let i = 0; i < argv.length - 1; i += 2) a[String(argv[i]).replace(/^-+/, '')] = argv[i + 1];
  return a;
}
const args = parseArgs(process.argv.slice(2));
if (!args.port || !args.pluginUUID || !args.registerEvent) { console.error('[soriq] arguments de lancement manquants (-port, -pluginUUID, -registerEvent)'); process.exit(1); }

process.on('unhandledRejection', (e) => console.warn('[soriq] erreur non gérée :', e?.message ?? e));
const host = new StreamDeckHost({ args, log: (...a) => console.log('[soriq]', ...a) });
host.onClose = () => process.exit(0);   // le logiciel du deck s'est fermé : le plugin s'arrête avec lui
host.connect();
