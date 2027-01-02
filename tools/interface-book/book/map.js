// The screen map: every screen and window as a tree that is dragged, zoomed and unfolded. What stands where is in design/map.js.
const MAPW = 250, MAPH = 48, MAPX = 76, MAPY = 8;
const KINDS = { 1: 'In the game', 0: 'Only drawn', 3: 'In review for the FAF client', undrawn: 'To draw' };
const mapView = { open: new Set(['launcher', '*Play', 'lobby']), x: 24, y: 0, k: 1, seen: false };
const farOf = n => n.kind === 'undrawn' ? 'undrawn' : n.kind === 'screen' ? String(n.far) : '';
const everyItem = n => [n, ...n.under.flatMap(everyItem)];
let mapTree, mapPlace = new Map();

// Only what the filter wants, with what leads there, all of it unfolded.
const wanted = (n, far) => { const under = n.under.map(u => wanted(u, far)).filter(Boolean); return farOf(n) === far || under.length ? { ...n, under, dim: farOf(n) !== far } : null; };
// From the left to the right; what has something under it stands in the middle of that.
function layMap(root, open) {
  const list = []; let row = 0;
  const walk = (n, deep, up) => {
    const item = { ...n, up, x: deep * (MAPW + MAPX) }; list.push(item);
    const under = open(n) ? n.under.map(u => walk(u, deep + 1, item)) : [];
    if (under.length) { item.y = (under[0].y + under.at(-1).y) / 2; item.shown = under; row += .25; } else { item.y = row * (MAPH + MAPY); row++; }
    return item;
  };
  walk(root, 0); return list;
}
const EYE = '<svg viewBox="0 0 24 24" aria-hidden="true"><path d="M2 12s3.600-6.500 10-6.500S22 12 22 12s-3.600 6.500-10 6.500S2 12 2 12z"/><circle cx="12" cy="12" r="3"/></svg>';
function mapItem(n) {
  const to = n.file ? `https://github.com/Draiget/scfa-re/blob/master/${n.file}` : address('screen', n.screen, n.state ? { state: n.state } : {}), far = farOf(n);
  const all = n.under.length && !at.set.only ? everyItem(n).filter(u => farOf(u)) : [], done = all.filter(u => farOf(u) !== 'undrawn').length, fold = n.under.length && !at.set.only;
  const words = `<span><b>${escape(n.name)}</b><small>${escape(n.by || (n.kind === 'state' ? 'A state' : ''))}</small></span>` +
    (far === 'undrawn' ? '<em class="todo">to draw</em>' : far === '0' ? '<em class="some">only drawn</em>' : far === '3' ? '<em class="some">in review</em>' : far === '1' && all.length < 2 ? '<em class="done" title="In the game">✓</em>' : '') +
    (all.length > 1 && far !== 'undrawn' ? `<em class="${done === all.length ? 'done' : 'some'}" title="${done} of ${all.length} here and under it are drawn">${done} of ${all.length}</em>` : '') + (fold ? `<i>${n.shown ? '–' : '+'}</i>` : '');
  const about = n.file ? 'The game’s file' : `Open ${n.name}`;
  return `<div class="at ${n.kind}${n.dim ? ' dim' : ''}" data-key="${escape(n.key)}" title="${escape(n.name)}" style="left:${n.x}px;top:${n.y}px">` + (fold ? `<button data-fold="${escape(n.key)}" aria-expanded="${!!n.shown}">${words}</button>` : `<a class="name" href="${to}">${words}</a>`) +
    `<a class="eye" href="${to}" title="${escape(about)}" aria-label="${escape(about)}">${EYE}</a></div>`;
}
const bend = (a, b) => { const x = a.x + MAPW, y = a.y + MAPH / 2, v = b.y + MAPH / 2, m = x + MAPX / 2, r = Math.min(8, Math.abs(v - y) / 2), d = Math.sign(v - y); return d ? `M${x} ${y}H${m - r}q${r} 0 ${r} ${r * d}V${v - r * d}q0 ${r * d} ${r} ${r * d}H${b.x}` : `M${x} ${y}H${b.x}`; };
function drawMap() {
  const only = at.set.only, root = only ? wanted(mapTree, only) : mapTree, list = root ? layMap(root, n => !!only || mapView.open.has(n.key)) : [];
  mapPlace = new Map(list.map(n => [n.key, n]));
  $('#map > div').innerHTML = `<svg class="lines"><path d="${list.filter(n => n.up).map(n => bend(n.up, n)).join('')}"/><g></g></svg>` + list.map(mapItem).join('');
  moveMap();
}
function moveMap() { $('#map > div').style.transform = `translate(${mapView.x}px, ${mapView.y}px) scale(${mapView.k})`; $('#map').style.backgroundPosition = `${mapView.x}px ${mapView.y}px`; }
// Nearer or farther, and what is at (x, y) stays there.
function zoomMap(by, x = $('#map').clientWidth / 2, y = $('#map').clientHeight / 2) {
  const k = Math.min(2, Math.max(.12, mapView.k * by)), q = k / mapView.k;
  mapView.x = x - (x - mapView.x) * q; mapView.y = y - (y - mapView.y) * q; mapView.k = k; moveMap();
}
function fitMap() {
  const list = [...mapPlace.values()], box = $('#map'), w = Math.max(...list.map(n => n.x)) + MAPW, top = Math.min(...list.map(n => n.y)), h = Math.max(...list.map(n => n.y)) + MAPH - top;
  mapView.k = Math.min(1, (box.clientWidth - 48) / w, (box.clientHeight - 48) / h);
  mapView.x = (box.clientWidth - w * mapView.k) / 2; mapView.y = (box.clientHeight - h * mapView.k) / 2 - top * mapView.k; moveMap();
}
// The launcher at the left and in the middle, large enough to read.
function startMap() {
  const first = mapPlace.get('launcher'); if (!first) return; const low = Math.max(...[...mapPlace.values()].map(n => n.y)) + MAPH, high = $('#map').clientHeight;
  mapView.k = 1; mapView.x = 24; mapView.y = low < high - 40 ? (high - low) / 2 : high / 2 - first.y - MAPH / 2; moveMap();
}

function mapPage() {
  mapTree = Stage.map(); const all = everyItem(mapTree), count = far => all.filter(n => farOf(n) === far).length, total = all.filter(n => farOf(n)).length;
  const pick = (far, name) => `<button data-set="only" data-to="${far}" aria-pressed="${(at.set.only || '') === far}"><span class="${far === 'undrawn' ? 'todo' : far === '1' ? 'done' : far ? 'some' : ''}">${far === '1' ? '✓ ' : ''}${name}</span> ${far ? count(far) : total}</button>`;
  return `<h1>Screen map</h1><div class="maphead"><div class="only" role="group" aria-label="Show">${pick('', 'All')}${Object.entries(KINDS).sort(([a], [b]) => ['1', '0', '3', 'undrawn'].indexOf(a) - ['1', '0', '3', 'undrawn'].indexOf(b)).filter(([far]) => count(far)).map(([far, name]) => pick(far, name)).join('')}</div>` +
    `<p>A click unfolds a screen, the eye opens it. Under the pointer: where its buttons lead.</p></div>` +
    `<div id="map" tabindex="0" aria-label="Map of the screens"><div></div><div class="mapkeys"><button class="plain" data-map="all">Unfold all</button><button class="plain" data-map="none">Fold</button><button class="plain" data-map="in" aria-label="Nearer">+</button><button class="plain" data-map="out" aria-label="Farther">–</button><button class="plain" data-map="fit">Show all</button></div></div>`;
}
function mapShown(moved) {
  drawMap(); if (moved || !mapView.seen) { fitMap(); if (!at.set.only || mapView.k < .6) startMap(); }
  if (!mapView.seen) document.fonts.ready.then(() => { if ($('#map')) startMap(); }); // the words above it have their height only now
  mapView.seen = true;
}

// Where the buttons of the screen under the pointer lead, over the tree's own lines.
function mapLeads(key) {
  const g = $('#map .lines g'); if (!g) return; for (const e of document.querySelectorAll('#map .led')) e.classList.remove('led');
  const from = mapPlace.get(key), to = from?.kind === 'screen' && !from.state ? Object.keys(screenOf(from.screen).leads).map(id => mapPlace.get(id)).filter(n => n && n.up !== from) : [];
  g.innerHTML = to.map(n => { const back = n.x <= from.x, x = from.x + (back ? 0 : MAPW), u = n.x + (back ? MAPW : 0), y = from.y + MAPH / 2, v = n.y + MAPH / 2, d = back ? -60 : 60; return `<path d="M${x} ${y}C${x + d} ${y} ${u - d} ${v} ${u} ${v}"/><circle cx="${u}" cy="${v}" r="4"/>`; }).join('');
  for (const n of to) document.querySelector(`#map [data-key="${CSS.escape(n.key)}"]`)?.classList.add('led');
}
const held = new Map(); let dragged = false; // the fingers on the map, and whether they moved it
document.addEventListener('pointerdown', e => { const box = e.target.closest?.('#map'); if (!box || e.button || e.target.closest('.mapkeys')) return; if (!held.size) dragged = false; held.set(e.pointerId, [e.clientX, e.clientY, e.clientX, e.clientY]); });
document.addEventListener('pointermove', e => {
  const p = held.get(e.pointerId); if (!p) { const key = e.target.closest?.('#map .at')?.dataset.key; if (key !== mapView.over && $('#map')) mapLeads(mapView.over = key); return; }
  if (!$('#map')) return held.clear();
  if (!dragged && Math.hypot(e.clientX - p[2], e.clientY - p[3]) < 5) return; dragged = true; $('#map').classList.add('held');
  const other = [...held].find(([id]) => id !== e.pointerId)?.[1], box = $('#map').getBoundingClientRect();
  if (other) { const was = Math.hypot(p[0] - other[0], p[1] - other[1]), now = Math.hypot(e.clientX - other[0], e.clientY - other[1]); if (was > 8) zoomMap(now / was, other[0] - box.left, other[1] - box.top); } else { mapView.x += e.clientX - p[0]; mapView.y += e.clientY - p[1]; moveMap(); }
  p[0] = e.clientX; p[1] = e.clientY;
});
for (const kind of ['pointerup', 'pointercancel']) document.addEventListener(kind, e => { held.delete(e.pointerId); if (!held.size) $('#map')?.classList.remove('held'); });
document.addEventListener('dragstart', e => { if (e.target.closest?.('#map')) e.preventDefault(); });
document.addEventListener('wheel', e => { const box = e.target.closest?.('#map'); if (!box) return; e.preventDefault(); const r = box.getBoundingClientRect(); zoomMap(Math.exp(-Math.max(-120, Math.min(120, e.deltaY * (e.deltaMode ? 30 : 1))) * .0016), e.clientX - r.left, e.clientY - r.top); }, { passive: false });
document.addEventListener('focusin', e => { const key = e.target.closest?.('#map .at')?.dataset.key; if (key) mapLeads(mapView.over = key); });
document.addEventListener('click', e => {
  if (!e.target.closest?.('#map')) return; if (dragged) { dragged = false; e.preventDefault(); e.stopPropagation(); return; }
  const fold = e.target.closest('[data-fold]')?.dataset.fold, act = e.target.closest('[data-map]')?.dataset.map;
  if (fold) { const before = mapPlace.get(fold); mapView.open.has(fold) ? mapView.open.delete(fold) : mapView.open.add(fold); drawMap(); mapView.y += (before.y - mapPlace.get(fold).y) * mapView.k; moveMap(); document.querySelector(`[data-fold="${CSS.escape(fold)}"]`)?.focus({ preventScroll: true }); mapLeads(fold); }
  else if (act === 'in' || act === 'out') zoomMap(act === 'in' ? 1.25 : .8);
  else if (act === 'fit') fitMap();
  else if (act) { mapView.open = new Set(act === 'all' ? everyItem(mapTree).map(n => n.key) : ['launcher']); drawMap(); startMap(); }
}, true);
document.addEventListener('keydown', e => {
  if (e.target.id !== 'map') return; const step = { ArrowLeft: [80, 0], ArrowRight: [-80, 0], ArrowUp: [0, 80], ArrowDown: [0, -80] }[e.key];
  if (step) { mapView.x += step[0]; mapView.y += step[1]; moveMap(); } else if (e.key === '+' || e.key === '=') zoomMap(1.25); else if (e.key === '-') zoomMap(.8); else return; e.preventDefault();
});
