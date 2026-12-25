// Service principal du plugin Soriq pour Ulanzi Studio (Node.js 20 fourni par Ulanzi Studio).
import { UlanziApi } from './ulanzi-api/index.js';
import { SoriqClient } from './soriq-client.js';
import { SoriqController } from './controller.js';

const $UD = new UlanziApi();
const ctl = new SoriqController({ ud: $UD, client: new SoriqClient(), log: (...a) => console.log('[soriq]', ...a) });

process.on('unhandledRejection', (e) => console.warn('[soriq] erreur non gérée :', e?.message ?? e));

$UD.connect('com.ulanzi.ulanzistudio.soriq');
$UD.onConnected(() => ctl.start());
$UD.onClose(() => ctl.stop());

$UD.onAdd((m) => ctl.onAdd(m));
$UD.onParamFromApp((m) => ctl.onParam(m));
$UD.onParamFromPlugin((m) => ctl.onParam(m));
$UD.onSetActive((m) => ctl.onSetActive(m));
$UD.onClear((m) => ctl.onClear(m));
$UD.onRun((m) => ctl.onPress(m));
$UD.onDialDown((m) => ctl.onPress(m));
$UD.on('daildown', (m) => ctl.onPress(m));   // le simulateur du SDK écrit « daildown » : on accepte les deux (le double événement est ignoré)
$UD.onDialRotateLeft((m) => ctl.onRotate(m, -1, false));
$UD.onDialRotateRight((m) => ctl.onRotate(m, +1, false));
$UD.onDialRotateHoldLeft((m) => ctl.onRotate(m, -1, true));
$UD.onDialRotateHoldRight((m) => ctl.onRotate(m, +1, true));
$UD.onSendToPlugin((m) => ctl.onSendToPlugin(m));
