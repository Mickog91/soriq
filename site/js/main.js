// Soriq : site de présentation. Tout est local, rien n'est envoyé nulle part.
const $ = (s, r = document) => r.querySelector(s);
const $$ = (s, r = document) => Array.from(r.querySelectorAll(s));
const clamp = (x, a = 0, b = 1) => Math.min(b, Math.max(a, x));
const ease = t => (t < .5 ? 4 * t * t * t : 1 - Math.pow(-2 * t + 2, 3) / 2);
const reduced = matchMedia('(prefers-reduced-motion: reduce)').matches;
const vh = () => window.innerHeight;
const EN = document.documentElement.lang === 'en';
const t = (fr, en) => (EN ? en : fr);

/* ---------- apparition douce ---------- */
$$('.sec .center > *, .duo-txt > *, .tour-head, .bcard, .specs > div, .beta .wrap > *, .vs-card, .why-end').forEach(el => el.classList.add('rv'));
const rvObs = new IntersectionObserver(es => es.forEach(e => {
  if (e.isIntersecting) { e.target.classList.add('in'); rvObs.unobserve(e.target); }
}), { threshold: .12 });
$$('.rv').forEach(el => rvObs.observe(el));

/* ---------- paragraphe mot à mot ---------- */
const words = $('#words');
const wordEls = [];
if (words) {
  const hl = ['Casque', 'casque', 'Discord', 'live', 'Séparément.', 'headphones', 'stream', 'Separately.'];
  const frag = document.createDocumentFragment();
  words.textContent.trim().split(/\s+/).forEach((w, i, all) => {
    const s = document.createElement('span');
    s.className = 'w' + (hl.includes(w.replace(/[.,]/g, '')) || hl.includes(w) ? ' hl' : '');
    s.textContent = w;
    frag.append(s, i < all.length - 1 ? ' ' : '');
    wordEls.push(s);
  });
  words.textContent = '';
  words.append(frag);
}

/* ---------- potard 3D ---------- */
let knob = null;
const knobWrap = $('#knobWrap');
async function initKnob() {
  try {
    const gl = document.createElement('canvas').getContext('webgl2') || document.createElement('canvas').getContext('webgl');
    if (!gl) return;
    const m = await import('./knob.js');
    knob = m.startKnob($('#knob'), knobWrap, { reduced });
    knobWrap.classList.add('gl-ok');
    window.__soriqKnob = knob;
    if (!window.__noLoop) {
      new IntersectionObserver(es => es.forEach(e => (e.isIntersecting ? knob.start() : knob.stop())), { threshold: 0 }).observe(knobWrap);
    }
  } catch (err) {
    console.warn('Potard 3D indisponible, image fixe à la place.', err);
  }
}
// Le potard 3D (three.js, ~680 Ko) n'est chargé que s'il sert : écran large, animations permises, pas d'économie de données.
const saveData = !!(navigator.connection && navigator.connection.saveData);
if (!reduced && !saveData && innerWidth > 700) {
  const go = () => initKnob();
  'requestIdleCallback' in window ? requestIdleCallback(go, { timeout: 1500 }) : setTimeout(go, 400);
}

/* ---------- scènes liées au défilement ---------- */
const pins = $$('[data-pin]');
const tilts = $$('[data-tilt="in"]');
const stepsEls = $$('.outs .step');
const pagerEls = $$('.outs .pager li');
const route = $('#route');
const routeNames = ['casque', 'vocal', 'live'];
const cfCards = $$('.cf-card');
const cfCaps = $$('.cf-caps p');
let lastStep = -1, lastCf = -1;

function pinProgress(el) {
  const r = el.getBoundingClientRect();
  return clamp(-r.top / Math.max(1, r.height - vh()));
}

function update() {
  // hero : le potard suit le défilement
  if (knob) {
    const hp = clamp(window.scrollY / (vh() * .9));
    knob.setScroll(hp);
  }

  // scènes épinglées
  for (const el of pins) {
    const r = el.getBoundingClientRect();
    if (r.bottom < -50 || r.top > vh() + 50) continue;
    const p = pinProgress(el);
    el.style.setProperty('--p', p.toFixed(4));

    if (el.classList.contains('stage')) {
      const win = $('.win', el);
      const t = reduced ? 0 : 1 - ease(clamp(p / .55));
      win.style.setProperty('--t', t.toFixed(4));
    }
    if (el.id === 'sorties') {
      const i = Math.min(2, Math.floor(p * 3));
      if (i !== lastStep) {
        lastStep = i;
        stepsEls.forEach((s, k) => s.classList.toggle('on', k === i));
        pagerEls.forEach((s, k) => s.classList.toggle('on', k === i));
        route.dataset.active = routeNames[i];
      }
    }
    if (el.id === 'voix') {
      const n = cfCards.length;
      const f = reduced ? 0 : p * (n - 1);
      const near = Math.round(f);
      cfCards.forEach((c, k) => {
        const d = k - f, a = Math.abs(d);
        const narrow = innerWidth < 700;
        const x = d * (narrow ? 26 : 30);
        const z = -a * 260;
        const ry = clamp(d, -2, 2) * -22;
        c.style.transform = `translate3d(${x}%,${a * -3}%,${z}px) rotateY(${ry}deg) scale(${1 - Math.min(a, 2) * .04})`;
        c.style.opacity = String(narrow ? clamp(1.2 - a * 1.3) : clamp(1.25 - a * .6));
        c.style.zIndex = String(10 - Math.round(a * 2));
        c.style.pointerEvents = a < .4 ? 'auto' : 'none';
      });
      if (near !== lastCf) {
        lastCf = near;
        cfCaps.forEach((c, k) => c.classList.toggle('on', k === near));
      }
    }
  }

  // fenêtres qui se redressent en entrant
  for (const el of tilts) {
    const r = el.getBoundingClientRect();
    if (r.bottom < -100 || r.top > vh() + 100) continue;
    const p = clamp((vh() - r.top) / (vh() * .8));
    el.style.setProperty('--t', reduced ? '0' : (1 - ease(p)).toFixed(4));
  }

  // paragraphe mot à mot
  if (wordEls.length) {
    const r = words.getBoundingClientRect();
    const p = reduced ? 1 : clamp((vh() * .82 - r.top) / (r.height + vh() * .3));
    const n = Math.round(p * wordEls.length * 1.05);
    wordEls.forEach((w, i) => w.classList.toggle('on', i < n));
  }

  // deck : s'incline selon la position
  const deck = $('#deckScene');
  if (deck) {
    const r = deck.getBoundingClientRect();
    if (r.bottom > 0 && r.top < vh()) deck.firstElementChild.style.setProperty('--d', clamp((vh() - r.top) / (vh() + r.height)).toFixed(3));
  }
}
let ticking = false;
function onScroll() {
  if (ticking) return;
  ticking = true;
  requestAnimationFrame(() => { ticking = false; update(); });
}
addEventListener('scroll', onScroll, { passive: true });
addEventListener('resize', onScroll);
update();

/* ---------- Simple / Avancée ---------- */
(function () {
  const tabs = $$('.seg button');
  const imgs = $$('.viewswap .swap img');
  tabs.forEach((b, i) => b.addEventListener('click', () => {
    tabs.forEach((t, k) => t.setAttribute('aria-selected', String(k === i)));
    imgs.forEach((im, k) => im.classList.toggle('on', k === i));
  }));
})();

/* ---------- assistant : onglets + lecture auto ---------- */
(function () {
  const tabs = $$('.asst-tabs button');
  const imgs = $$('.asst-win .swap img');
  const sec = $('#assistant');
  let cur = 0, timer = 0, userTouched = false;
  function go(i) {
    cur = i;
    tabs.forEach((t, k) => t.setAttribute('aria-selected', String(k === i)));
    imgs.forEach((im, k) => im.classList.toggle('on', k === i));
    const t = tabs[i];
    if (t && t.parentElement.scrollWidth > t.parentElement.clientWidth) t.scrollIntoView({ inline: 'center', block: 'nearest', behavior: 'smooth' });
  }
  tabs.forEach((b, i) => b.addEventListener('click', () => { userTouched = true; clearInterval(timer); go(i); }));
  tabs.forEach(b => b.addEventListener('keydown', e => {
    if (e.key !== 'ArrowDown' && e.key !== 'ArrowRight' && e.key !== 'ArrowUp' && e.key !== 'ArrowLeft') return;
    e.preventDefault();
    const d = (e.key === 'ArrowDown' || e.key === 'ArrowRight') ? 1 : -1;
    const n = (cur + d + tabs.length) % tabs.length;
    userTouched = true; clearInterval(timer); go(n); tabs[n].focus();
  }));
  if (reduced) return;
  new IntersectionObserver(es => es.forEach(e => {
    clearInterval(timer);
    if (e.isIntersecting && !userTouched) timer = setInterval(() => go((cur + 1) % tabs.length), 4200);
  }), { threshold: .45 }).observe($('.asst-win'));
})();

/* ---------- carrousel de la visite ---------- */
(function () {
  const sc = $('.tour .scroller');
  if (!sc) return;
  $$('.tour .cbtn').forEach(b => b.addEventListener('click', () => {
    const card = sc.querySelector('.card');
    sc.scrollBy({ left: Number(b.dataset.dir) * (card.offsetWidth + 18), behavior: 'smooth' });
  }));
  sc.addEventListener('keydown', e => {
    if (e.key === 'ArrowRight') { e.preventDefault(); sc.scrollBy({ left: 300, behavior: 'smooth' }); }
    if (e.key === 'ArrowLeft') { e.preventDefault(); sc.scrollBy({ left: -300, behavior: 'smooth' }); }
  });
})();

/* ---------- chiffres qui montent ---------- */
(function () {
  const els = $$('[data-count]');
  const obs = new IntersectionObserver(es => es.forEach(e => {
    if (!e.isIntersecting) return;
    obs.unobserve(e.target);
    const el = e.target, end = Number(el.dataset.count), suf = el.dataset.suffix || '';
    if (reduced || end === 0) { el.textContent = end + suf; return; }
    const t0 = performance.now(), dur = 1100;
    (function tick(now) {
      const p = clamp((now - t0) / dur);
      el.textContent = Math.round(end * (1 - Math.pow(1 - p, 3))) + suf;
      if (p < 1) requestAnimationFrame(tick);
    })(t0);
  }), { threshold: .6 });
  els.forEach(el => obs.observe(el));
})();


/* ---------- menu mobile ---------- */
(function () {
  const nav = $('.nav'), btn = $('.nav-toggle');
  if (!nav || !btn) return;
  const set = open => {
    nav.classList.toggle('nav-open', open);
    btn.setAttribute('aria-expanded', String(open));
    btn.setAttribute('aria-label', open ? t('Fermer le menu', 'Close menu') : t('Ouvrir le menu', 'Open menu'));
  };
  btn.addEventListener('click', () => set(!nav.classList.contains('nav-open')));
  $$('.nav-links a').forEach(a => a.addEventListener('click', () => set(false)));
  addEventListener('keydown', e => { if (e.key === 'Escape' && nav.classList.contains('nav-open')) { set(false); btn.focus(); } });
  addEventListener('resize', () => { if (innerWidth > 1100) set(false); });
})();

/* ---------- les étapes de « trois sorties » prennent la hauteur de la plus longue ---------- */
(function () {
  const box = $('.outs .steps');
  if (!box) return;
  const fit = () => {
    const h = Math.max(0, ...$$('.step', box).map(s => s.offsetHeight));
    if (h) box.style.minHeight = Math.ceil(h) + 'px';
  };
  fit();
  addEventListener('resize', fit);
  if (document.fonts && document.fonts.ready) document.fonts.ready.then(fit);
})();

/* ---------- capture agrandie ---------- */
(function () {
  const lb = $('#lb'), img = $('#lbImg');
  if (!lb || !img) return;
  const closeBtn = $('.lb-x', lb), scroller = $('.lb-scroll', lb);
  let from = null;
  const pick = t => {
    const el = t.closest && t.closest('img');
    if (!el || !/assets\//.test(el.getAttribute('src') || '') || /demo-poster|og\./.test(el.getAttribute('src'))) return null;
    const sw = el.closest('.swap');
    return sw ? (sw.querySelector('img.on') || el) : el;
  };
  function open(el) {
    from = document.activeElement;
    img.src = el.currentSrc || el.src;
    img.alt = el.alt;
    img.style.width = '';
    if (innerWidth < 900) {
      const w = el.naturalWidth || 1100;
      img.style.width = Math.max(innerWidth, Math.min(1100, w)) + 'px';
    }
    lb.hidden = false;
    document.body.classList.add('lb-open');
    scroller.scrollTop = 0; scroller.scrollLeft = 0;
    closeBtn.focus();
  }
  function close() {
    lb.hidden = true;
    document.body.classList.remove('lb-open');
    img.removeAttribute('src');
    if (from && from.focus) from.focus();
  }
  document.addEventListener('click', e => {
    if (!lb.hidden) { if (e.target === lb || e.target === scroller || e.target === closeBtn) close(); return; }
    const el = pick(e.target);
    if (el) open(el);
  });
  addEventListener('keydown', e => { if (e.key === 'Escape' && !lb.hidden) close(); });
  $$('img').forEach(el => { if (pick(el) === el) { el.style.cursor = 'zoom-in'; } });
})();

/* ---------- vidéo de démonstration ---------- */
(function () {
  const v = $('#demoVid'), btn = $('#vidToggle');
  if (!v || !btn) return;
  let userPaused = reduced;
  const label = () => { btn.textContent = v.paused ? t('Lancer la lecture', 'Play') : t('Mettre en pause', 'Pause'); btn.setAttribute('aria-pressed', String(v.paused)); };
  if (reduced) v.controls = true;
  v.addEventListener('play', label); v.addEventListener('pause', label);
  btn.addEventListener('click', () => {
    if (v.paused) { userPaused = false; v.play().catch(() => {}); } else { userPaused = true; v.pause(); }
  });
  new IntersectionObserver(es => es.forEach(e => {
    if (e.isIntersecting) { if (!userPaused) v.play().catch(() => {}); } else v.pause();
  }), { threshold: .35 }).observe(v);
  label();
})();

/* ---------- interrupteur de langue : on arrive sur la même section ---------- */
(function () {
  const a = $('.lang');
  if (!a) return;
  const base = a.getAttribute('href');
  a.addEventListener('click', () => {
    const here = $$('main section[id]').filter(s => s.getBoundingClientRect().top <= 80).pop();
    a.setAttribute('href', here && here.id !== 'hero' ? base + '#' + here.id : base);
  });
})();
