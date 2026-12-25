// Définition unique des touches Soriq pour Elgato Stream Deck et Mirabox Stream Dock : sert à générer les deux manifestes et les panneaux de réglage.
export const PLUGIN_UUID = 'com.micko.soriq';

const PATH = { id: 'path', label: 'Sortie', options: [['head', 'Casque (mon retour)'], ['stream', 'Stream (ce que j’envoie)']] };
const STEP = { id: 'step', label: 'Pas (dB)', type: 'number', def: '2' };

export const ACTIONS = [
  { type: 'fader', name: 'Fader (molette ou touche)', tooltip: 'Molette : volume de la source dans le casque ou dans le stream. Appui : coupe / remet cette sortie.', controllers: ['Keypad', 'Encoder'], ask: 'sources', fields: [PATH, STEP] },
  { type: 'mute', name: 'Coupure (casque ou stream)', tooltip: 'Coupe ou remet une source dans le casque ou dans le stream, sans toucher à l’autre.', controllers: ['Keypad'], ask: 'sources', fields: [PATH] },
  { type: 'step', name: 'Volume + / - (touche)', tooltip: 'Monte ou baisse le volume d’un cran à chaque appui.', controllers: ['Keypad'], ask: 'sources', fields: [PATH, { id: 'dir', label: 'Sens', options: [['up', 'Monter (+)'], ['down', 'Baisser (-)']] }, STEP] },
  { type: 'fx', name: 'Effet (voix nette, anti-bruit, égaliseur…)', tooltip: 'Active ou coupe un effet de la source. La touche s’allume quand l’effet est actif.', controllers: ['Keypad'], ask: 'sources', fields: [{ id: 'effect', label: 'Effet', options: [
    ['nr', 'Voix nette (anti-bruit IA, stream)'], ['gate', 'Anti-bruit (gate)'], ['eq', 'Voix claire (égaliseur)'], ['comp', 'Voix régulière (compresseur)'], ['voice', 'Changeur de voix (allumé / éteint)'],
    ['reverb', 'Réverb (s’entend dans le stream)'], ['echo', 'Écho (s’entend dans le stream)'], ['monitor', 'Retour écho et réverb (casque)'], ['voicemonitor', 'Retour voix (casque, +50 ms)']] }] },
  { type: 'voicepre', name: 'Voix (préréglage)', tooltip: 'Choisit une voix : femme, homme grave, très grave, ou voix normale.', controllers: ['Keypad'], ask: 'sources', fields: [{ id: 'preset', label: 'Préréglage', options: [['femme', 'Femme'], ['grave', 'Homme grave'], ['tresgrave', 'Homme très grave'], ['off', 'Voix normale (changeur éteint)']] }] },
  { type: 'teq', name: 'Égaliseur de piste', tooltip: 'Égaliseur d’une application ou d’un périphérique : marche / arrêt ou préréglage.', controllers: ['Keypad'], ask: 'sources', onlyTeq: true, fields: [{ id: 'teqMode', label: 'Réglage', options: [['toggle', 'Marche / arrêt de l’égaliseur'], ['boost', 'Boost basses'], ['basaigus', 'Basses + aigus'], ['voix', 'Voix claire'], ['jeu', 'Jeu / bruits de pas'], ['cinema', 'Cinéma'], ['douce', 'Musique douce']] }] },
  { type: 'pad', name: 'Pad (son du soundboard)', tooltip: 'Joue un son du soundboard.', controllers: ['Keypad'], ask: 'pads', fields: [{ id: 'mode', label: 'Si on rappuie', options: [['restart', 'Relancer depuis le début'], ['toggle', 'Arrêter (marche / arrêt)'], ['ignore', 'Ne rien faire (finir le son)']] }] },
  { type: 'stopall', name: 'Pads : tout arrêter', tooltip: 'Arrête tous les sons du soundboard.', controllers: ['Keypad'], ask: 'pads', fields: [] },
  { type: 'restart', name: 'Redémarrer le moteur (complet)', tooltip: 'Premier appui : CONFIRMER ? Second appui dans les 4 secondes : le moteur redémarre.', controllers: ['Keypad'], ask: null, fields: [], note: 'Premier appui : la touche affiche « CONFIRMER ? ». Second appui dans les 4 secondes : le moteur redémarre tout seul.' },
  { type: 'restartaudio', name: 'Redémarrer l’audio', tooltip: 'Ferme puis rouvre les flux audio sans relancer le moteur. Un seul appui.', controllers: ['Keypad'], ask: null, fields: [], note: 'Un seul appui : le moteur ferme puis rouvre ses flux audio (micro, casque, stream) sans se relancer.' },
];
