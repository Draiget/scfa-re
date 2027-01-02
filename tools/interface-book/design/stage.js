// ---- The stage: draws one screen of the design, as large as its window allows, and hands out parts and values. ----
function render() {
  T = F[V.fac]; uid = 0;
  const screen = SCR[V.scr]; sbClear();
  FIELD.seen = {}; const drawn = screen.draw(), areas = { ...SB };
  V.vb = [...screen.vb];
  svg.innerHTML = `<defs>${stageDefs()}</defs>${ground()}${drawn}`;
  Object.assign(SB, areas);
  svg.setAttribute('viewBox', V.vb.join(' '));
  fitStage(); perfDraw(); typePlace();
}
// The world under the battle, from where the minimap's frame says.
function ground() {
  const [x, y] = (HUDS.has(V.scr) && B.view) || [], far = x !== undefined;
  return `<image data-ground="world" href="${IMG.world}" ${far ? `x="${n(-960 * (x - .11) / .78)}" y="${n(-540 * (y - .07) / .86)}" width="2880" height="1620"` : 'width="1920" height="1080"'} preserveAspectRatio="xMidYMid slice"/>`;
}
const stageDefs = () => defs() + '<radialGradient id="ivig"><stop offset=".45" stop-color="#000" stop-opacity=".1"/><stop offset="1" stop-color="#000" stop-opacity=".62"/></radialGradient>';

// As large as fits, in the middle. What is left at the sides shows the world.
function fitStage() {
  const scale = Math.min(innerWidth / V.vb[2], innerHeight / V.vb[3]);
  svg.style.width = V.vb[2] * scale + 'px'; svg.style.height = V.vb[3] * scale + 'px';
  typePlace();
}
addEventListener('resize', fitStage);

let opening = false; // the book opens a screen itself, so it needs no word about that
function go(s) {
  V.scr = s; S.open = 1; render(); S.open = 0;
  if (parent !== window && !opening) parent.postMessage({ stage: 'screen', screen: s }, location.origin);
}
const pt = e => { const r = svg.getBoundingClientRect(); return [V.vb[0] + (e.clientX - r.left) / r.width * V.vb[2], V.vb[1] + (e.clientY - r.top) / r.height * V.vb[3]]; };

// ---- What the book asks of the stage ----
// The box that something covers: what a clip path cuts away doesn't count, so a pane of glass is as large as its outline.
// With `hits` the invisible areas that take clicks count too.
function boxOf(root, hits) {
  let l = Infinity, t = Infinity, r = -Infinity, b = -Infinity;
  const base = root.getScreenCTM().inverse();
  const add = (el, from) => {
    const q = el.getBBox(); if (!q.width && !q.height) return;
    const m = base.multiply(from.getScreenCTM());
    for (const [x, y] of [[q.x, q.y], [q.x + q.width, q.y], [q.x, q.y + q.height], [q.x + q.width, q.y + q.height]]) {
      const u = m.a * x + m.c * y + m.e, v = m.b * x + m.d * y + m.f;
      l = Math.min(l, u); r = Math.max(r, u); t = Math.min(t, v); b = Math.max(b, v);
    }
  };
  const walk = el => {
    if (/^(defs|title|style|clipPath|mask|linearGradient|radialGradient|pattern|filter|animate\w*)$/.test(el.tagName)) return;
    const clip = /#([^)"]+)/.exec(el.getAttribute('clip-path') || '');
    if (clip) { const cut = document.getElementById(clip[1])?.firstElementChild; if (cut) add(cut, el); return; }
    if (el.tagName === 'g' || el.tagName === 'svg') for (const c of el.children) walk(c);
    else if (hits || el.getAttribute('fill') !== 'transparent') add(el, el);
  };
  for (const c of root.children) walk(c);
  return l === Infinity ? [0, 0, 10, 10] : [l, t, r - l, b - t];
}

// A part's values can come from a link that someone sent: only a choice of its list, a number in its range, or words that
// stay words, never markup.
const plain = s => String(s).slice(0, 200).replace(/[&<>"']/g, c => `&#${c.charCodeAt(0)};`);
const valueOf = (p, v) => v === undefined ? (typeof p.is === 'string' && !p.of ? plain(p.is) : p.is) : p.of ? (p.of.includes(v) ? v : p.is) : p.to ? (Number.isFinite(+v) ? Math.min(p.to[1], Math.max(p.to[0], +v)) : p.is) : typeof p.is === 'boolean' ? v === true : plain(v);

let partsMade = 0;
const Stage = window.Stage = {
  screens: () => LISTG.map(([name, items]) => ({ name, screens: items.map(([id, label, state]) => ({ id, name: label, state, note: SCR[id]?.note || '', states: SCREEN_STATES[id] || [], file: IN_GAME[id], leads: LINKS.leads[id] || {} })) })),
  map: () => mapOf(MAP),
  // Opens a screen as it starts in the game, or as the words of the stage's address have set it. What was clicked before
  // stays in the page, so the book loads the stage again for each screen that it opens.
  show(screen, faction, words) {
    V.fac = faction; opening = true;
    try {
      if (!words) return jump(screen);
      const front = FRONT.includes(screen) || screen === 'room';
      FL.from = front ? 'lobby' : 'hud'; FL.game = front ? null : 'skirmish'; go(screen);
    } finally { opening = false; }
  },
  // Where something is on the page, without what its clip paths hide.
  rect(el) { const [x, y, w, h] = boxOf(el, true), m = el.getScreenCTM(); const across = [m.a * x + m.e, m.a * (x + w) + m.e].sort((a, b) => a - b), down = [m.d * y + m.f, m.d * (y + h) + m.f].sort((a, b) => a - b); // a mirrored part has its left at the right
    return { left: across[0], right: across[1], top: down[0], bottom: down[1], width: across[1] - across[0], height: down[1] - down[0] }; },
  // The screens that have layouts of their own take the one for this display; the others are drawn for 1920 x 1080 and scaled.
  display(w, h, touch) {
    LB.lay = touch ? (h < 600 ? 'phone' : 'tablet') : h <= 720 ? 's720' : h <= 768 ? 's768' : 'full';
    PNS.lay = h <= 800 ? 's720' : 'full'; PNS.drop = false; PNS.ls = null;
    render();
  },
  still(yes) { document.documentElement.classList.toggle('still', yes); },
  faction(faction) { V.fac = faction; render(); },
  parts: () => PARTS.map(({ draw, use, ...rest }) => ({ ...rest, screens: LINKS.parts[rest.id] || [], code: String(draw).replace(/^\(?p?\)?\s*=>\s*/, '') })),
  values: () => designValues(),
  // A part is used on its page in the book, outside of this page. `did` is what happened there: { id, data } a button,
  // { slide, v } a slider at that part of its way, { ground, x, y } a click into the world or the minimap, { field, words }
  // what is written, with `enter` once Enter was pressed. The answer: `set`, the values that it has then; `opens`, the
  // screen that it led to; `says`, the field's words afterwards. Everything else it keeps, as on a screen.
  use(id, given, faction, did) {
    const part = PARTS.find(p => p.id === id), p = Object.fromEntries((part.props || []).map(q => [q.id, valueOf(q, given[q.id])])), on = part.on ?? 'hud';
    const own = part.use?.(did, p); if (own) return { set: own, says: did.words };
    if (did.slide === 'part') return { set: { v: Math.round(did.v * 100) } };
    if (did.id?.startsWith('part')) { const at = /\d+$/.exec(did.id)?.[0]; return { set: p.ro ? {} : at && 'cur' in p ? { cur: at } : 'on' in p ? { on: !p.on } : {} }; }
    V.fac = faction; opening = true;
    try {
      if (V.scr !== on) { if (on === 'votes') FL.game ??= 'mp'; go(on); }
      if (did.field) { typeSays(did.field, did.words); if (did.enter) typeEnter(did.field); return { set: {}, says: said(did.field) }; }
      if (did.ground) did.ground === 'mini' ? groundClick(10 + (did.x - 10) / B.mini, 160 + (did.y - 160) / B.mini, true) : groundClick(did.x, did.y);
      else if (did.id) clicked({ dataset: did.data ?? { id: did.id }, closest: () => null }, did.id);
      return { set: {}, opens: V.scr !== on ? V.scr : '' };
    } finally { opening = false; }
  },
  // One part as markup that stands alone: its names are its own, so many can stand on a page. In the field that is being
  // written into (`writing`) the book lays an input of the browser, so its words are left out.
  part(id, given, faction, writing = null) {
    const part = PARTS.find(p => p.id === id), kept = [T, V.fac, LN.M, LN.K, FIELD.on];
    T = F[faction]; V.fac = faction; FIELD.on = writing;
    try {
      LN.M = true; LN.K = lnKit(true);
      const drawn = part.draw(Object.fromEntries((part.props || []).map(p => [p.id, valueOf(p, given[p.id])])));
      if (typeof drawn !== 'string') throw new Error(`The part ${id} draws no markup`);
      const press = $('#press'); press.innerHTML = `<g>${drawn}</g>`;
      const pad = part.pad ?? 12, [x, y, w, h] = part.box || boxOf(press.firstElementChild);
      press.innerHTML = '';
      const view = [x - pad, y - pad, w + 2 * pad, h + 2 * pad].map(v => Math.round(v * 10) / 10), name = `p${++partsMade}-`;
      const all = `<defs>${stageDefs().replaceAll('x="-200" y="-200" width="2400" height="1600"', `x="${view[0]}" y="${view[1]}" width="${view[2]}" height="${view[3]}"`)}</defs>${drawn}`;
      return { view, svg: all.replace(/(?<![-\w])id="([^"]+)"/g, `id="${name}$1"`).replace(/url\(#([^)]+)\)/g, `url(#${name}$1)`).replace(/href="#([^"]+)"/g, `href="#${name}$1"`) };
    } finally { [T, V.fac, LN.M, LN.K, FIELD.on] = kept; }
  },
};
