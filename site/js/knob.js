// Potard 3D du hero : le Q de Soriq, vu comme un bouton de table de mixage.
// Le cercle blanc est le bouton, l'aiguille cyan indique le niveau, la barre rose est la queue du Q.
import * as THREE from '../vendor/three.module.min.js';

const DEG = Math.PI / 180;
const POSE = 45;            // angle de l'aiguille dans le logo (degrés, sens horaire depuis le haut)
const START = -135;         // début de l'échelle
const ease = t => 1 - Math.pow(1 - t, 3);

function glowTexture(color) {
  const c = document.createElement('canvas');
  c.width = c.height = 128;
  const g = c.getContext('2d');
  const grad = g.createRadialGradient(64, 64, 0, 64, 64, 64);
  grad.addColorStop(0, color);
  grad.addColorStop(1, 'rgba(0,0,0,0)');
  g.fillStyle = grad;
  g.fillRect(0, 0, 128, 128);
  return new THREE.CanvasTexture(c);
}

export function startKnob(canvas, wrap, { reduced = false } = {}) {
  const renderer = new THREE.WebGLRenderer({ canvas, antialias: true, alpha: true, powerPreference: 'high-performance' });
  renderer.setClearColor(0x000000, 0);
  renderer.toneMapping = THREE.ACESFilmicToneMapping;
  renderer.toneMappingExposure = 1.05;
  renderer.outputColorSpace = THREE.SRGBColorSpace;

  const scene = new THREE.Scene();
  const camera = new THREE.PerspectiveCamera(32, 1, 0.1, 50);

  // Reflets : une petite pièce de studio avec deux boîtes à lumière (cyan et rose).
  const pm = new THREE.PMREMGenerator(renderer);
  const env = new THREE.Scene();
  env.add(new THREE.Mesh(new THREE.SphereGeometry(20, 24, 16), new THREE.MeshBasicMaterial({ color: 0x0a0a16, side: THREE.BackSide })));
  const box = (c, x, y, z, w, h) => {
    const m = new THREE.Mesh(new THREE.PlaneGeometry(w, h), new THREE.MeshBasicMaterial({ color: c, side: THREE.DoubleSide }));
    m.position.set(x, y, z); m.lookAt(0, 0, 0); env.add(m);
  };
  box(0xffffff, 6, 8, 8, 9, 5);
  box(0x21e6d1, 10, 1, 3, 3, 10);
  box(0xff2e9a, -10, -2, 4, 3, 10);
  box(0x8a6bff, 0, -9, 6, 10, 2);
  scene.environment = pm.fromScene(env, 0.03).texture;
  pm.dispose();

  scene.add(new THREE.AmbientLight(0xffffff, 0.25));
  const key = new THREE.DirectionalLight(0xffffff, 1.8); key.position.set(2.5, 4, 5); scene.add(key);

  // Lueurs derrière l'objet
  const mkGlow = (color, x, y, s) => {
    const sp = new THREE.Sprite(new THREE.SpriteMaterial({ map: glowTexture(color), blending: THREE.AdditiveBlending, depthWrite: false, transparent: true }));
    sp.position.set(x, y, -1.2); sp.scale.setScalar(s); scene.add(sp); return sp;
  };
  const glowC = mkGlow('rgba(33,230,209,.42)', 1.1, 1.0, 4.4);
  const glowP = mkGlow('rgba(255,46,154,.38)', 1.2, -1.1, 3.8);

  const root = new THREE.Group();      // inclinaison souris / défilement
  scene.add(root);
  const knob = new THREE.Group();      // la partie qui tourne : anneau, aiguille, queue
  root.add(knob);

  const white = new THREE.MeshStandardMaterial({ color: 0xf6f3ff, metalness: 0.35, roughness: 0.24 });
  const ring = new THREE.Mesh(new THREE.TorusGeometry(1, 0.2, 48, 140), white);
  knob.add(ring);

  const body = new THREE.Mesh(
    new THREE.CylinderGeometry(0.82, 0.86, 0.34, 72),
    new THREE.MeshStandardMaterial({ color: 0x24204a, metalness: 0.45, roughness: 0.42 })
  );
  body.rotation.x = Math.PI / 2; body.position.z = -0.02; knob.add(body);

  // Aiguille cyan
  const cyanMat = new THREE.MeshStandardMaterial({ color: 0x21e6d1, emissive: 0x21e6d1, emissiveIntensity: 0.9, metalness: 0.1, roughness: 0.35 });
  const pLen = 0.548;
  const pointer = new THREE.Mesh(new THREE.CapsuleGeometry(0.16, pLen - 0.32, 10, 24), cyanMat);
  const pd = new THREE.Vector2(Math.sin(POSE * DEG), Math.cos(POSE * DEG));
  pointer.position.set(pd.x * pLen / 2, pd.y * pLen / 2, 0.2);
  pointer.rotation.z = -POSE * DEG;
  knob.add(pointer);

  // Queue rose du Q
  const pinkMat = new THREE.MeshStandardMaterial({ color: 0xff2e9a, emissive: 0xff2e9a, emissiveIntensity: 0.55, metalness: 0.15, roughness: 0.35 });
  const td = new THREE.Vector2(24, -20).normalize();
  const t0 = 0.5, t1 = 1.5;
  const tail = new THREE.Mesh(new THREE.CapsuleGeometry(0.19, (t1 - t0) - 0.38, 10, 24), pinkMat);
  tail.position.set(td.x * (t0 + t1) / 2, td.y * (t0 + t1) / 2, 0.06);
  tail.rotation.z = Math.atan2(-td.x, td.y);
  knob.add(tail);

  // Graduations (fixes) : s'allument jusqu'à l'aiguille
  const ticks = [];
  for (let i = 0; i < 13; i++) {
    const a = START + i * 22.5;
    if (a >= 100 && a <= 150) continue;
    const mat = new THREE.MeshStandardMaterial({ color: 0x4a3b73, emissive: 0x21e6d1, emissiveIntensity: 0, metalness: 0.2, roughness: 0.4 });
    const m = new THREE.Mesh(new THREE.CapsuleGeometry(0.055, 0.1, 6, 12), mat);
    const r = 1.58;
    m.position.set(Math.sin(a * DEG) * r, Math.cos(a * DEG) * r, 0.05);
    m.rotation.z = -a * DEG;
    root.add(m);
    ticks.push({ a, mat, lit: 0 });
  }

  // ---- taille / caméra ----
  function resize() {
    const w = wrap.clientWidth, h = wrap.clientHeight;
    if (!w || !h) return;
    renderer.setPixelRatio(Math.min(window.devicePixelRatio || 1, 2));
    renderer.setSize(w, h, false);
    camera.aspect = w / h;
    // l'objet fait ±2 de large (graduations comprises) : on recule si la zone est étroite
    const halfH = Math.tan(camera.fov * DEG / 2);
    const need = Math.max(2.35 / halfH, 2.35 / (halfH * camera.aspect));
    camera.position.set(0.05, 0, need);
    camera.updateProjectionMatrix();
  }
  resize();
  new ResizeObserver(resize).observe(wrap);

  // ---- état ----
  const S = { mx: 0, my: 0, rx: 0, ry: 0, scroll: 0, t0: performance.now(), running: false, raf: 0 };
  window.addEventListener('pointermove', e => {
    const r = wrap.getBoundingClientRect();
    S.mx = ((e.clientX - r.left) / Math.max(r.width, 1) - 0.5) * 2;
    S.my = ((e.clientY - r.top) / Math.max(r.height, 1) - 0.5) * 2;
    S.mx = Math.max(-1.5, Math.min(1.5, S.mx)); S.my = Math.max(-1.5, Math.min(1.5, S.my));
  }, { passive: true });

  function frame(t, scroll) {
    // t en secondes depuis le début
    const intro = reduced ? 1 : Math.min(1, Math.max(0, (t - 0.25) / 2.2));
    let A = START + (POSE - START) * ease(intro);
    if (!reduced && intro >= 1) A += Math.sin(t * 0.9) * 5;
    A += scroll * 85;
    knob.rotation.z = -(A - POSE) * DEG;

    for (const k of ticks) {
      const target = A >= k.a - 1 ? 1 : 0;
      k.lit += (target - k.lit) * (reduced ? 1 : 0.18);
      k.mat.emissiveIntensity = k.lit * 1.7;
      k.mat.color.setHex(k.lit > 0.5 ? 0x7ff5ea : 0x4a3b73);
    }

    const ty = reduced ? 0 : S.mx * 0.32 + scroll * 0.9;
    const tx = reduced ? 0 : S.my * 0.2 - scroll * 0.25;
    S.ry += (ty - S.ry) * 0.07; S.rx += (tx - S.rx) * 0.07;
    root.rotation.y = S.ry; root.rotation.x = S.rx;
    root.position.y = reduced ? 0 : Math.sin(t * 0.8) * 0.05 - scroll * 0.35;
    glowC.material.opacity = 0.9 - scroll * 0.5;
    renderer.render(scene, camera);
  }

  function loop() {
    if (!S.running) return;
    frame((performance.now() - S.t0) / 1000, S.scroll);
    S.raf = requestAnimationFrame(loop);
  }

  const api = {
    setScroll(p) { S.scroll = Math.max(0, Math.min(1, p)); if (!S.running) frame((performance.now() - S.t0) / 1000, S.scroll); },
    start() { if (reduced || S.running) return; S.running = true; loop(); },
    stop() { S.running = false; cancelAnimationFrame(S.raf); },
    // pour les tests : dessine une image à un instant donné
    renderAt(t, scroll = 0) { api.stop(); resize(); for (let i = 0; i < 40; i++) frame(t, scroll); },
  };

  // dessine tout de suite une première image
  frame(reduced ? 1 : 0, 0);
  return api;
}
