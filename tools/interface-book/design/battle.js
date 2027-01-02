// ---- The battle under the panels: what is selected, its orders, what is built, pings and the map's layers. ----
// It is there so that the panels answer each other. Nobody fights, and the numbers are made up.
const B0 = () => ({ sel: 'eng', order: '', doing: null, queue: [], work: 0, page: 0, off: new Set(), ping: '', marks: [], named: null, pop: '', money: 0, mini: 1, view: null, layers: new Set(['mini', 'frame']) });
const B = B0();
const PICK = {
  eng: { name: 'T3 Engineer', u: 'uel0309', hp: 800, rate: '32.5', ab: ['Transportable', 'Engineering Suite', 'Aquatic'], tech: 4 },
  eng2: { name: 'T2 Engineer', u: 'uel0208', hp: 340, rate: '12.5', ab: ['Transportable', 'Engineering Suite', 'Aquatic'], tech: 2 },
  eng1: { name: 'T1 Engineer', u: 'uel0105', hp: 160, rate: '5', ab: ['Transportable', 'Engineering Suite', 'Aquatic'], tech: 1 },
  acu: { name: 'Armored Command Unit', u: 'uel0001', hp: 12000, rate: '10', ab: ['Engineering Suite', 'Upgrades', 'Volatile'], tech: 1, arms: 1 },
  fac: { name: 'T3 Land Factory', u: 'ueb0301', hp: 29000, rate: '90', ab: ['Factory', 'Upgrades'], tech: 3, makes: 'LAND' },
  fac2: { name: 'T2 Air Factory', u: 'ueb0202', hp: 7200, rate: '40', ab: ['Factory', 'Upgrades'], tech: 2, makes: 'AIR' },
};
const IDLE = { eng: [['eng', 2], ['eng2', 3], ['eng1', 4]], fac: [['fac', 1], ['fac2', 1]] };
const TEMPLATES = [['Power for a shield', ['ueb1301', 'ueb4301']], ['Firebase', ['xeb2306', 'ueb2304', 'ueb4301']], ['Mass and its fabricator', ['ueb1302', 'ueb1303']]];
const picked = () => PICK[B.sel], techOf = () => ({ t1: 1, t2: 2, t3: 3, t4: 4 })[['t1', 't2', 't3', 't4', 'tpl'].find(t => S.sel.has(t))] ?? 0;
const nameOfUnit = u => BUILD.find(b => b[0] === u)?.[4] ?? UD.u[UQ[u]]?.[5] ?? u;
// What the open tab offers: [unit, ground, x, key, name, what a click does].
function offers() {
  const p = picked(), t = techOf(), line = list => list.map(([u, name, bg = 'land', key = ''], i) => [u, bg, 690 + i * 62, key, name]);
  if (S.sel.has('tab1')) return [[p.u, p.u[2] === 'b' ? 'land' : 'amph', 690, '', p.name]];
  if (S.sel.has('tab2')) return line(UD.u.filter(u => /^UEF_uel0001_/.test(u[0])).map(u => [u[0], u[5]]));
  if (!t) return p.makes ? [] : TEMPLATES.map(([name, l], i) => [l[0], 'land', 690 + i * 62, String(i + 1), name, l]);
  if (t === 3 && B.sel === 'eng') return BUILD;
  const of = p.makes ? u => u[2] === p.makes || (u[2] === 'CON' && /^uel0(105|208|309)$/.test(u[0]) && p.makes === 'LAND') : u => /^(CON|ECO|DEF|SUP)$/.test(u[2]) && /^[ux]eb|^ues/.test(u[0]);
  return line(UD.u.filter(u => u[1] === 0 && u[3] === t && of(u)).slice(0, 18).map(u => [u[0], u[5], /^(land|air|sea|amph)$/.test(u[14]) ? u[14] : 'land']));
}
const queued = () => B.queue.reduce((a, q) => a + q.n, 0), busy = () => B.queue.length > 0 && !S.sel.has('pau');
function buildMore(u) { const last = B.queue.at(-1); last?.u === u ? last.n++ : B.queue.length < 18 && B.queue.push({ u, n: 1 }); B.doing = null; }
// One thing on the build bar: its picture, its key, how many wait, and how far the first is.
function cell(id, name, u, bg, x, y, k, i, many = 0, first = false) {
  const p = box(x + 1, y + 1, 56, 56, 8);
  return btn(id, name, `<path d="${box(x - 1, y - 1, 60, 61, 9)}" fill="#000" opacity=".6"/><clipPath id="${i}"><path d="${p}"/></clipPath><g clip-path="url(#${i})"><image href="${IMG['bg_' + bg]}" x="${x}" y="${y}" width="58" height="58" class="ubg"/><path d="${p}" fill="url(#ivig)"/><image href="${IMG['u_' + u]}" x="${x}" y="${y}" width="58" height="58" class="ui"/><path d="M${x} ${y}h58v22l-58 10z" fill="url(#gloss)" opacity=".5"/>` +
    (first ? `<rect x="${x}" y="${y + 51}" width="58" height="7" fill="#000" opacity=".7"/><rect id="qwork" x="${x}" y="${y + 52}" width="${n(58 * B.work)}" height="5" fill="${GOOD}"/>` : '') + `</g><path d="${p}" fill="none" stroke="#000" stroke-width="3"/><path class="rim" d="${p}" fill="none" stroke="${T.btn}" stroke-width="1.5"/>${/^(UEF|CYBRAN|AEON|SERAPHIM)_/.test(u) ? '' : `<image href="${IMG['s_' + u]}" x="${x + 1}" y="${y + 1}" width="19" height="19"/>`}` + (many > 1 ? key(x + 60, y + 60.5, String(many), '#d9f6ff') : '') + (k ? key(x + 60, y + 60.5, k) : ''));
}
// A small list beside a button: rows that a click ticks or takes.
function popList(x, y, w, title, rows) {
  const h = 38 + rows.length * 30 + 8, d = box(x, y, w, h, 9);
  return glass(d, { a: .92 }) + coat(d, .42) + tube(d, 1.3, .85) + txt(x + 14, y + 25, title, { s: 15, w: 700, f: T.glow }) + hair(x + 10, y + 34, x + w - 10, y + 34, .45) +
    rows.map(([id, words, on], i) => { const r = y + 39 + i * 30; return btn(id, words, `<rect class="lit" x="${x + 5}" y="${r}" width="${w - 10}" height="28" fill="${T.glow}"/><rect x="${x + 5}" y="${r}" width="${w - 10}" height="28" fill="transparent"/>` + (on === undefined ? '' : `<path d="${box(x + 14, r + 6, 16, 16, 3)}" fill="#04080a" stroke="${on ? T.core : T.dim}"/>` + (on ? `<path d="M${x + 17} ${r + 14}l4 4l7-8" fill="none" stroke="${T.core}" stroke-width="2.4"/>` : '')) + txt(x + (on === undefined ? 14 : 40), r + 19, words, { s: 14.5 })); }).join('');
}
const LAYERS = { globe: ['Map options', [['mini', 'Minimap'], ['frame', 'The camera’s frame'], ['spots', 'Mass spots']]], more: ['Ranges', [['guns', 'Weapons'], ['radar', 'Radar'], ['sonar', 'Sonar'], ['omni', 'Omni']]] };
const RINGS = { guns: [BAD, 24], radar: ['#35cdf5', 46], sonar: ['#4a6cff', 38], omni: ['#eebf3a', 30] };
// What lies over the battle: orders and pings where they were given, markers, the open list, and what the next click does.
const onMini = (x, y) => { const v = B.view ?? [.5, .5]; return [50 + 203 * (v[0] + (x / 1920 - .5) * .22), 199 + 203 * (v[1] + (y / 1080 - .5) * .13)]; };
const ORDERS = { amove: ['Attack-move', '#ff3b30', 'Attacking on the way'], move: ['Move', '#35d3f7', 'Moving'], attack: ['Attack', '#ff3b30', 'Attacking'], patrol: ['Patrol', '#35d3f7', 'On patrol'], guard: ['Assist', '#ffc42e', 'Assisting'], transport: ['Call transport', '#35d3f7', 'Waiting'], reclaim: ['Reclaim', '#ffc42e', 'Reclaiming'], capture: ['Capture', '#ffc42e', 'Capturing'], repair: ['Repair', '#ffc42e', 'Repairing'] };
function battleTop() {
  let s = B.marks.map(m => m.mini ? '' : m.ping ? `<g pointer-events="none" transform="translate(${n(m.x - 80)} ${n(m.y - 80)}) scale(.8)">${pingRing(m.ping)}</g>` : m.name ? markerAt(m.x, m.y, m.name) :
    `<g pointer-events="none"><circle cx="${n(m.x)}" cy="${n(m.y)}" r="19" fill="#05080a" fill-opacity=".6" stroke="${ORDERS[m.order][1]}" stroke-width="2"/>${at(m.x - 13, m.y - 13, 26, glowIc(I[m.order], ORDERS[m.order][1]))}</g>`).join('');
  const patrol = B.marks.filter(m => m.order === 'patrol'); if (patrol.length > 1) s += `<path pointer-events="none" d="M${patrol.map(m => `${n(m.x)} ${n(m.y)}`).join('L')}Z" fill="none" stroke="#35d3f7" stroke-width="2" stroke-dasharray="8 6" opacity=".7"/>`;
  for (const m of B.marks) if (m.mini) { const a = Math.atan2(m.y - (B.view?.[1] ?? .5), m.x - (B.view?.[0] ?? .5)), c = Math.cos(a), q = Math.sin(a), k = Math.min(900 / Math.abs(c || .001), 430 / Math.abs(q || .001)); s += `<g pointer-events="none" transform="translate(${n(960 + c * k - 26)} ${n(540 + q * k - 26)})">${pingEdge(m.ping, n(a * 180 / Math.PI + 90), 'up')}</g>`; }
  const list = LAYERS[B.pop]; if (list) s += popList(B.pop === 'globe' ? 300 : 306, 101, 210, list[0], list[1].map(([k, t]) => ['mo_' + k, t, B.layers.has(k)]));
  if (IDLE[B.pop]) s += popList(1620, (B.pop === 'eng' ? 328 : 382) + (FL.game === 'mission' ? 150 : perfH()), 200, B.pop === 'eng' ? 'Idle engineers' : 'Idle factories', IDLE[B.pop].map(([k, many]) => ['is_' + k, `${many} x ${PICK[k].name}`]));
  const next = B.order ? `${ORDERS[B.order][0]}: click where to` : B.ping ? `${B.ping === 'marker' ? 'Marker' : 'Ping'}: click the ground or the minimap` : ''; if (next) s += modeStrip([{ t: next }]);
  return s;
}
function markerAt(x, y, name) { const w = mw(name, 14, 700) + 28, l = x - w / 2, t = y + 11; return `<g pointer-events="none"><rect x="${n(x - 6)}" y="${n(y - 6)}" width="12" height="12" fill="#ff2a22"/><g transform="translate(${n(x - 10)} ${n(y - 10)})">${pingPin()}</g><path d="${box(l, t, w, 24, 7)}" fill="#05090b" fill-opacity=".82" stroke="${T.glow}" stroke-width="1.7"/>${txt(n(x), n(t + 17), plainWords(name), { s: 14, a: 'middle', f: '#f1f6f7', w: 700 })}</g>`; }
// On the minimap: the camera's frame, pings, and the layers that are on.
function miniTop() {
  const v = B.view ?? [.5, .5], on = k => B.layers.has(k), c = [50 + 203 * v[0], 199 + 203 * v[1]]; let s = '';
  if (on('spots')) s += [[.2, .2], [.3, .32], [.72, .24], [.8, .7], [.28, .74], [.68, .8], [.45, .2], [.55, .8]].map(([x, y]) => `<rect x="${n(48 + 203 * x)}" y="${n(197 + 203 * y)}" width="4" height="4" fill="${MASS}"/>`).join('');
  for (const k in RINGS) if (on(k)) s += [[.3, .68], [.42, .58], [.24, .5]].map(([x, y]) => `<circle cx="${n(50 + 203 * x)}" cy="${n(199 + 203 * y)}" r="${RINGS[k][1]}" fill="${RINGS[k][0]}" fill-opacity=".08" stroke="${RINGS[k][0]}"/>`).join('');
  if (S.sel.has('m_econ')) s += [[.2, .2, '+2'], [.3, .68, '+12'], [.28, .74, '+6'], [.45, .5, '+18']].map(([x, y, t]) => `<circle cx="${n(50 + 203 * x)}" cy="${n(199 + 203 * y)}" r="9" fill="#05080a" stroke="${MASS}"/>` + txt(n(50 + 203 * x), n(202.5 + 203 * y), t, { s: 9, a: 'middle', w: 700, f: MASS })).join('');
  for (const m of B.marks) { const [x, y] = m.mini ? [50 + 203 * m.x, 199 + 203 * m.y] : onMini(m.x, m.y); s += `<circle cx="${n(x)}" cy="${n(y)}" r="${m.ping ? 6 : 2.5}" fill="none" stroke="${m.ping ? PINGC[m.ping] : m.order ? ORDERS[m.order][1] : '#fff'}" stroke-width="2"/>`; }
  return (on('frame') ? `<rect x="${n(c[0] - 22)}" y="${n(c[1] - 13)}" width="44" height="26" fill="none" stroke="#fff" stroke-width="1.200" opacity=".85"/>` : '') + s;
}
const orderNow = k => { for (const o of Object.keys(ORDERS)) S.sel.delete('o_' + o); for (const p of ['alert', 'move', 'attack', 'marker']) S.sel.delete('m_' + p); B.order = B.ping = ''; if (k) { const [what, id] = k.split('_'); what === 'o' ? B.order = id : B.ping = id; S.sel.add(k); } };
function pick(k) { B.sel = k; B.queue.length = 0; B.work = 0; B.doing = null; B.page = 0; B.pop = ''; orderNow(); for (const t of ['t1', 't2', 't3', 't4', 'tpl', 'tab0', 'tab1', 'tab2', 'pau', 'rep']) S.sel.delete(t); S.sel.add('tab0').add('t' + Math.min(3, PICK[k].tech)); }
const fades = m => setTimeout(() => { const i = B.marks.indexOf(m); if (i >= 0) { B.marks.splice(i, 1); if (HUDS.has(V.scr)) render(); } }, 7000);
const HUDS = new Set(['hud', 'score', 'objhud', 'tutor', 'survhud', 'replay', 'netgraph', 'modes', 'vet', 'tips', 'pings', 'priority', 'pause']);
// The ground or the minimap was clicked at (x, y): the order or ping that waits goes there. True when the click is used.
function groundClick(x, y, mini) {
  if (mini && !B.ping && !B.order) { B.view = [Math.min(.89, Math.max(.11, (x - 50) / 203)), Math.min(.93, Math.max(.07, (y - 199) / 203))]; render(); return true; }
  if (B.pop && !mini && !B.order && !B.ping) { B.pop = ''; render(); return true; }
  if (!B.order && !B.ping) return false;
  const m = mini ? { mini: 1, x: (x - 50) / 203, y: (y - 199) / 203 } : { x, y };
  if (B.ping === 'marker') { orderNow(); nameLeft(); B.named = mini ? { x: 960, y: 520 } : m; FL.from = V.scr === 'replay' ? 'replay' : 'hud'; go('rename'); typeInto('in_name'); return true; }
  if (B.ping) { m.ping = B.ping; B.marks.push(m); fades(m); orderNow(); }
  else { if (mini) Object.assign(m, { x: 960, y: 300, mini: 0 }); m.order = B.order; if (B.order !== 'patrol' || B.doing !== 'patrol') B.marks = B.marks.filter(q => !q.order); B.marks.push(m); B.doing = B.order; B.queue.length = 0; if (B.order !== 'patrol') { orderNow(); fades(m); } }
  render(); return true;
}
function battleClick(id) {
  const k = id.slice(id.indexOf('_') + 1), flip = (set, v) => set.has(v) ? set.delete(v) : set.add(v);
  if (/^c_/.test(id) || id === 'tcol') flip(B.off, id === 'tcol' ? 'tabs' : k);
  else if (id === 'acu' || id === 'eng' || id === 'fac') pick(id); else if (/^is_/.test(id)) pick(k); else if (/^il_/.test(id)) B.pop = B.pop === k ? '' : k;
  else if (id === 'o_stop') { orderNow(); B.doing = null; B.queue.length = 0; B.work = 0; B.marks = B.marks.filter(m => !m.order); } else if (/^o_/.test(id)) { const on = B.order === k; orderNow(on ? '' : id); if (!on && k === 'patrol') { B.marks = B.marks.filter(m => !m.order); B.doing = null; } }
  else if (/^m_(alert|move|attack|marker)$/.test(id)) orderNow(B.ping === k ? '' : id);
  else if (id === 'm_globe' || id === 'm_more') B.pop = B.pop === k ? '' : k; else if (/^mo_/.test(id)) { flip(B.layers, k); flip(S.sel, 'm_mil'); S.sel.delete('m_mil'); if (Object.keys(RINGS).some(r => B.layers.has(r))) S.sel.add('m_mil'); }
  else if (id === 'm_mil') { const on = Object.keys(RINGS).some(r => B.layers.has(r)); for (const r in RINGS) on ? B.layers.delete(r) : B.layers.add(r); on ? S.sel.delete(id) : S.sel.add(id); } else if (id === 'm_team' || id === 'm_econ') flip(S.sel, id);
  else if (id === 'mmx') B.layers.delete('mini'); else if (id === 'mmr') B.mini = 1; else if (id === 'mmp') flip(S.sel, id); else if (id === 'mmz') return true;
  else if (id === 'info') B.money = (B.money + 1) % 3;
  else if (/^u_/.test(id)) { const o = offers().find(q => q[0] === k); if (S.sel.has('tab1')) pick('acu'); else (o?.[5] ?? [k]).forEach(buildMore); } else if (/^qu\d/.test(id)) { const q = B.queue[+id.slice(2)]; if (q && !--q.n) { B.queue.splice(+id.slice(2), 1); if (id === 'qu0') B.work = 0; } }
  else if (id === 'rep' || id === 'pau') flip(S.sel, id);
  else if (/^pr_/.test(id)) PRIO.on = k === 'default' ? 'Default' : k === 'snipe' ? 'Snipe' : k;
  else return false;
  render(); return true;
}
// The keys that the buttons show. Esc first drops what waits for a click.
function battleKey(e) {
  if (!HUDS.has(V.scr) || e.ctrlKey || e.altKey || e.metaKey) return false;
  if (e.key === 'Escape' && (B.order || B.ping || B.pop)) { orderNow(); B.pop = ''; render(); return true; }
  const order = Object.keys(ORDERS).concat('stop').find(k => ({ move: 'Tab', attack: 'a', patrol: 'q', stop: 's', guard: 'i', transport: '[', reclaim: 'r', capture: 'c', repair: 'e' })[k] === (e.key === 'Tab' ? 'Tab' : e.key.toLowerCase()));
  return !!order && !!document.querySelector(`#stage [data-id="o_${order}"]`) && battleClick('o_' + order);
}
// What is built goes on while the battle is watched.
setInterval(() => {
  if (!busy() || document.hidden || !['hud', 'objhud', 'score', 'survhud'].includes(V.scr) || drag) return;
  B.work += .25 / 5; if (B.work < 1) { $('#qwork')?.setAttribute('width', n(58 * B.work)); return; }
  B.work = 0; const first = B.queue[0]; if (S.sel.has('rep')) buildMore(first.u); if (!--first.n) B.queue.shift(); render();
}, 250);
