// Draws every screen and every part of the design for each faction, without a browser, and says what came out wrong.
//   node tools/interface-book/check.js            says it, too, when design/links.js isn't what the screens do now
//   node tools/interface-book/check.js --write    writes design/links.js: what leads where, and which parts a screen has
// It finds what breaks a picture: a script that stops, a value that is missing (undefined, NaN), markup that doesn't close,
// a name that nothing defines, a screen of the list that can't be opened, a state that changes nothing. And it finds a
// screen that is called in the game without the file that draws it there, and a page of the game that the map leaves out.
// It presses the buttons, too: none may stop a script or leave a broken picture. How a picture looks, and whether words fit, needs
// a browser: the Checks page of the book measures that.
const fs = require('node:fs'), os = require('node:os'), path = require('node:path'), vm = require('node:vm'), { Worker, isMainThread, parentPort } = require('node:worker_threads');
const here = name => path.join(__dirname, name);

// ---- As much of a browser as the design asks for while it loads and draws ----
function element() {
  const known = { style: {}, dataset: {}, classList: { add() {}, remove() {}, contains: () => false }, children: [], innerHTML: '', textContent: '' };
  return new Proxy(known, {
    get(target, name) {
      if (name in target) return target[name];
      if (name === 'getContext') return () => ({ font: '', measureText(text) { return { width: String(text).length * (parseFloat(/([\d.]+)px/.exec(this.font)?.[1]) || 14) * .54 }; } });
      if (name === 'getBoundingClientRect') return () => ({ left: 0, top: 0, width: 1920, height: 1080 });
      if (name === 'querySelectorAll') return () => [];
      if (name === 'querySelector' || name === 'closest') return () => null;
      return typeof name === 'symbol' ? undefined : () => undefined;
    },
    set(target, name, value) { target[name] = value; return true; },
  });
}
const faults = [], fault = (where, what) => faults.push(`${where}: ${what}`);

// A function that is written as a constant becomes a variable here, so that its calls can be counted like the others'.
const files = [...fs.readFileSync(here('stage.html'), 'utf8').matchAll(/<script src="([^"]+)"/g)].map(([, name]) => new vm.Script(fs.readFileSync(here(name), 'utf8').replace(/^const (\w+ = (?:\([^()]*\)|\w+) =>)/gm, 'var $1'), { filename: name }));

// ---- What leads where, and which parts a screen has: seen while the screens are drawn and their buttons pressed ----
const LINKS = path.join('design', 'links.js'), leads = {}, partOf = {}, kits = { 'LN.K.pop': 'popup', 'LN.K.but': 'launcher-button', 'LN.K.go': 'main-button', 'LN.K.chip': 'filter-chip' };
const by = {}; // a function's name and the part that it draws
// What a part's code calls first is what draws it, without what only holds a value while it draws or sets type.
function drawnBy({ id, code }) {
  const kit = Object.keys(kits).find(name => kits[name] === id); if (kit) return kit;
  const own = { 'metal-button': 'face', title: 'holoTitle' }[id]; if (own) return own;
  return [...code.matchAll(/(?<![.\w'’])([a-zA-Z]\w*)(?=\(|\)(?:,|$)| : )/g)].map(m => m[1]).find(name => !/^(chosen|held|row|at|txt|btn|number|words|p|i|t|yes|no|can)$/.test(name));
}
function watch(world, heard) {
  const wrap = (holder, name, part) => { const was = holder[name]; holder[name] = function (...given) { heard.parts.add(part); return was.apply(this, given); }; };
  for (const name of Object.keys(by)) { if (typeof world[name] !== 'function') throw new Error(`${name} draws the part ${by[name]} and can't be watched`); wrap(world, name, by[name]); }
  const kit = world.lnKit; world.lnKit = (...given) => { const made = kit(...given); for (const name in kits) wrap(made, name.split('.').pop(), kits[name]); return made; };
}
// The screen of the list that is open now: four of them are another screen with something else in it.
const HERE = `V.scr === 'lobby' && LN.lobby?.local ? 'skirmish' : V.scr === 'launcher' && LN.page === 'camp' ? 'camp' : V.scr === 'hud' && FL.game === 'mission' ? 'objhud' : V.scr === 'hud' && FL.game === 'tutorial' ? 'tutor' : V.scr`;
const lead = (from, to, words) => { if (from !== to) { leads[from] ??= {}; leads[from][to] ??= words; } };
// What a button says: under the pointer, or what is written on it.
function wordsOf(svg, key) {
  const from = svg.lastIndexOf('<g', svg.indexOf(`data-id="${key}"`)); let deep = 0, end = from;
  for (const tag of svg.slice(from).matchAll(/<(\/?)g\b[^>]*>/g)) { deep += tag[1] ? -1 : 1; if (!deep) { end = from + tag.index; break; } }
  const own = svg.slice(from, end), say = [/<title>([^<]+)<\/title>/g, /<text[^>]*>([^<]+)<\/text>/g].flatMap(kind => [...own.matchAll(kind)].map(m => m[1])).find(words => /\p{L}{3}/u.test(words)) ?? 'a button without words';
  return say.replace(/&amp;/g, '&').split(/[:;.] /)[0].trim();
}

// A page of its own, with the scripts of stage.html loaded as its address says.
function load(hash = '') {
  const elements = { '#stage': element(), '#press': element(), '#dlg': element(), '#type': element() }, heard = [], later = []; let acted = 0;
  const document = Object.assign(Object.create(null), {
    querySelector: s => elements[s] || null, querySelectorAll: () => [], getElementById: () => null, createElement: () => element(), addEventListener() {},
    head: element(), body: element(), hidden: true, fonts: { ready: new Promise(() => {}), load: () => new Promise(() => {}) },
  });
  const world = {
    document, console, location: { hash, origin: '' }, navigator: { clipboard: { writeText() { acted++; } } }, open() { acted++; }, performance, innerWidth: 1920, innerHeight: 1080,
    addEventListener(kind, listener) { if (kind === 'pointerup') heard.push(listener); }, setInterval() {}, setTimeout(run) { later.push(run); }, clearTimeout() {}, clearInterval() {}, requestAnimationFrame() {}, matchMedia: () => ({ matches: true, addEventListener() {} }),
  };
  world.window = world; world.parent = world; world.globalThis = world;
  vm.createContext(world);
  for (const file of files) file.runInContext(world);
  later.length = 0;
  const seen = { parts: new Set() }; watch(world, seen);
  const ask = (where, code) => { try { return vm.runInContext(code, world); } catch (error) { fault(where, String(error.stack).split('\n').slice(0, 3).join(' ')); } };
  // A button pressed and let go, and what it does a moment later. `data` is what its markup has in data-...
  const press = (where, data, between = () => {}, after = () => {}) => {
    const button = Object.assign(element(), { dataset: data });
    world.pressed = { closest: s => s === '.b' ? button : null };
    ask(where, `drag = { k: 'pan', t: pressed }`);
    for (const run of heard) { try { run({ clientX: 900, clientY: 500, target: world.pressed }); } catch (error) { fault(where, String(error.stack).split('\n').slice(0, 3).join(' ')); } }
    between();
    for (const run of later.splice(0)) { try { run(); } catch (error) { fault(where, `a moment later: ${String(error.stack).split('\n').slice(0, 3).join(' ')}`); } after(); }
    later.length = 0;
    if (elements['#dlg'].innerHTML) { elements['#dlg'].innerHTML = ''; ask(where, 'render()'); } // a window drew only itself again
  };
  return { stage: elements['#stage'], ask, press, seen, acted: () => acted };
}

// Markup that closes what it opens, and refers only to names it defines.
function look(where, svg) {
  for (const [, word] of svg.matchAll(/\b(undefined|NaN|\[object Object\])\b/g)) { const at = svg.indexOf(word); fault(where, `"${word}" in ${svg.slice(Math.max(0, at - 70), at + 30)}`); break; }
  const open = [];
  for (const [, closing, tag, , alone] of svg.matchAll(/<(\/?)([a-zA-Z]+)((?:"[^"]*"|'[^']*'|[^'">])*?)(\/?)>/g)) {
    if (closing) { const last = open.pop(); if (last !== tag) { fault(where, `</${tag}> closes <${last}>`); break; } } else if (!alone) open.push(tag);
  }
  if (open.length) fault(where, `<${open.at(-1)}> is never closed`);
  const names = new Set([...svg.matchAll(/\bid="([^"]+)"/g)].map(m => m[1]));
  for (const name of new Set([...svg.matchAll(/url\(#([^)]+)\)/g)].map(m => m[1]))) if (!names.has(name)) fault(where, `nothing is called #${name}`);
}

let first;
try { first = load(); } catch (error) { console.error(`A script stops while it loads: ${error.stack}`); process.exit(1); }
const { ask, stage } = first;
const factions = ask('kit', 'Object.keys(F)'), screens = ask('the list of screens', 'Stage.screens()') || [], parts = ask('the library', 'Stage.parts()') || [];
for (const part of parts) { const name = drawnBy(part); if (!name) fault(`part ${part.id}`, 'its code names no function that draws it'); else if (!name.startsWith('LN.')) { if (by[name]) fault(`part ${part.id}`, `${name} draws the part ${by[name]} already`); by[name] = part.id; } partOf[part.id] = new Set(); }
by.unitviewVet = 'unit-view';
let drawn = 0, states = 0, clicks = 0, fields = 0;
// Which buttons changed something, by screen: a button that never does is one that nobody made yet. These few are right to
// do nothing when a screen opens, each for the reason given.
const moves = {}, RESTS = { mmr: 'the minimap has its size', mmz: 'it is dragged', eng: 'the engineer is selected', o_stop: 'nobody has an order', ln_send: 'nothing is written', rj_sel: 'the only game is chosen', 'objhud m_team': 'a mission has no scoreboard to colour', fxb: 'a picture of the window effect', pr_ACU: 'it is the chosen one', w_ne_: 'it opens the field beside it' };
const sortOf = id => /^[a-z]+_[a-z]+_/.exec(id)?.[0] ?? id.replace(/\d+/g, '');
const unlit = svg => svg.replace(/class="b on"/g, 'class="b"'); // that it lights up is not enough
// One screen as it opens, or in one of its states, which has to show something else.
function checkScreen({ id, state, file, words }) {
  if (!words && (state === 1) !== !!file) fault(`screen ${id}`, file ? `the map doesn't call it in the game, and in-game.js has ${file}` : 'the map calls it in the game, and in-game.js has no file for it');
  const name = `screen ${id}${words && `, ${words}`}`; states += words ? 1 : 0;
  const begin = () => { try { return load(`#${id}/uef${words && `/${words}`}`); } catch (error) { fault(name, `it stops while it loads: ${String(error.stack).split('\n').slice(0, 3).join(' ')}`); } };
  const page = begin(); let plain = ''; if (!page) return;
  for (const faction of factions) {
    const where = `${name}, ${faction}`;
    page.stage.innerHTML = ''; page.ask(where, `Stage.show('${id}', '${faction}', '${words}')`); drawn++;
    const svg = page.stage.innerHTML;
    svg.length < 3000 ? fault(where, 'nothing was drawn') : look(where, svg);
    if (faction !== factions[0]) continue;
    for (const part of page.seen.parts) partOf[part]?.add(id);
    const still = text => text.replace(/\d+(\.\d+)?/g, '0'); // without the numbers, as some of them are the time
    if (!words) continue;
    const start = load(`#${id}/uef`); start.ask(where, `Stage.show('${id}', '${faction}', '')`); plain = start.stage.innerHTML;
    if (still(svg) === still(plain)) fault(where, 'it looks as the screen does without this state');
  }
  // Each button of it, one after the other as a person would; of a numbered row the first and the last.
  const buttonsOf = svg => new Map([...svg.matchAll(/<g class="b[ "][^>]*>/g)].map(([tag]) => Object.fromEntries([...tag.matchAll(/data-(\w+)="([^"]*)"/g)].map(([, k, v]) => [k, v]))).filter(data => data.id).map(data => [JSON.stringify(data), data]));
  const buttons = () => buttonsOf(page.stage.innerHTML), open = (of = page) => of.ask(name, `Stage.show('${id}', 'uef', '${words}')`), kind = key => key.replace(/\d+/g, '#');
  open(); const first = page.stage.innerHTML, all = [...buttons()], rows = new Map();
  for (const [key] of all) rows.set(kind(key), [rows.get(kind(key))?.[0] ?? key, key]);
  const ends = all.filter(([key]) => rows.get(kind(key)).includes(key));
  for (const [key, data] of ends) {
    if (!buttons().has(key)) { open(); if (!buttons().has(key)) continue; }
    const where = `${name}, a click on ${data.id}`; page.press(where, data); clicks++;
    const svg = page.stage.innerHTML; svg.length < 3000 ? fault(where, 'nothing was drawn') : look(where, svg);
  }
  // And where it leads: on a page where nothing was pressed before, and only the buttons of the window on top. A button that
  // the screen has as it opens was tried there.
  const top = svg => buttonsOf(svg.slice(Math.max(0, svg.indexOf('id="dlg"')))), before = new Set([...top(plain).values()].map(data => data.id)), own = new Map([...top(first)].filter(([, data]) => !before.has(data.id)));
  let fresh = null, shows = ''; const clean = () => { open(fresh); fresh.ask(name, 'render()'); shows = unlit(fresh.stage.innerHTML); return fresh.stage.innerHTML.replace(/\d+(\.\d+)?/g, '0'); }; let untouched = '';
  const many = new Map(); // buttons of one sort: two hundred units, or the keys of a keyboard. Of a dozen and more the ends are enough.
  for (const [, data] of own) { const sort = /^[a-z]+_[a-z]+_/.exec(data.id)?.[0] ?? data.id.replace(/\d+/g, '#'); many.set(sort, [...many.get(sort) ?? [], data]); }
  for (const data of [...many.values()].flatMap(like => like.length < 12 ? like : [like[0], like.at(-1)])) {
    if (!fresh || clean() !== untouched) { fresh = begin(); if (!fresh) break; untouched = clean(); } // the same page again only when nothing of the last press is left
    const where = `${name}, a click on ${data.id}`, here = () => fresh.ask(where, HERE), says = wordsOf(first, data.id), from = here(); let on = from;
    const did = fresh.acted(), sort = `${id} ${sortOf(data.id)}`; let moved = false; const same = () => { fresh.ask(where, 'render()'); return unlit(fresh.stage.innerHTML) === shows; }; // drawn again whole, as some redraw only a part
    fresh.press(where, data, () => { on = here(); lead(from, on, says); moved = on !== from || !same(); }, () => { moved ||= !same(); }); lead(on, here(), on === from ? says : '');
    moves[sort] ||= moved || !same() || fresh.acted() > did ? 'yes' : ''; if (!moves[sort]) moves[sort + '?'] ??= `${where} (${says})`;
  }
  // Every field takes words, shows them, and Enter does no harm.
  fresh = begin(); if (!fresh) return; open(fresh);
  for (const key of fresh.ask(name, 'Object.keys(FIELD.seen)') || []) {
    const where = `${name}, writing into ${key}`; fields++; open(fresh); if (!fresh.ask(where, `!!FIELD.seen['${key}']`)) continue; fresh.ask(where, `typeSays('${key}', 'Qz <7>')`);
    const svg = fresh.stage.innerHTML; look(where, svg); if (!/Qz/.test(svg)) fault(where, 'the words are not shown'); fresh.ask(where, `typeEnter('${key}')`); look(where, fresh.stage.innerHTML);
  }
}
// A few threads take one after the other, as each of them is a page of its own.
const list = screens.flatMap(g => g.screens).flatMap(screen => [[''], ...screen.states].map(([words]) => ({ ...screen, words })));
if (!isMainThread) {
  parentPort.on('message', at => { checkScreen(list[at]); parentPort.postMessage({ at, faults: faults.splice(0), drawn, states, clicks, fields, leads, partOf, moves }); drawn = states = clicks = fields = 0; });
  parentPort.postMessage({});
  return;
}
const threads = Math.min(4, os.availableParallelism()), told = []; let next = 0;
const screensDone = Promise.all(Array.from({ length: threads }, () => new Promise((done, failed) => {
  const thread = new Worker(__filename); thread.on('error', failed);
  thread.on('message', said => { if ('at' in said) told[said.at] = said; if (next < list.length) thread.postMessage(next++); else thread.terminate().then(done); });
})));
for (const faction of factions) {
  // The launcher's pages in its two looks, and the screens that have layouts of their own for other displays.
  const more = ['custom', 'mm', 'chat', 'lb', 'rp', 'vault', 'set', 'tr', 'camp', 'lan', 'units'].flatMap(p => ['modern', 'metal'].map(look => [`launcher page ${p}, ${look}`, `LN.look = '${look}'; LN.page = '${p}'; go('launcher')`]));
  for (const size of ['1280, 720, 0', '1366, 768, 0', '1280, 800, 1', '1067, 480, 1', '1920, 1080, 0']) for (const id of ['lobby', 'skirmish', 'patchnotes']) more.push([`screen ${id} on ${size}`, `Stage.show('${id}', '${faction}'); Stage.display(${size})`]);
  for (const [name, code] of more) {
    const where = `${name}, ${faction}`;
    stage.innerHTML = '';
    ask(where, `V.fac = '${faction}'; ${code}`); drawn++;
    const svg = stage.innerHTML;
    svg.length < 3000 ? fault(where, 'nothing was drawn') : look(where, svg);
  }
  for (const part of parts) {
    // as it comes, then once with each choice of each switch
    const sets = [{}, ...(part.props || []).flatMap(p => p.of ? p.of.map(v => ({ [p.id]: v })) : p.to ? [{ [p.id]: p.to[0] }, { [p.id]: p.to[1] }] : typeof p.is === 'boolean' ? [{ [p.id]: !p.is }] : [{ [p.id]: '' }])];
    for (const given of sets) {
      const where = `part ${part.id} ${JSON.stringify(given)}, ${faction}`;
      const made = ask(where, `(() => { const box = boxOf; boxOf = () => [0, 0, 100, 100]; try { return Stage.part('${part.id}', ${JSON.stringify(given)}, '${faction}'); } finally { boxOf = box; } })()`);
      drawn++; if (made) made.svg.length < 300 ? fault(where, 'nothing was drawn') : look(where, made.svg);
    }
  }
}
// A part is used on its page: each of its buttons, its slider and its fields, and what comes of it can be drawn.
let used = 0;
for (const part of parts) {
  const page = load(), draw = (where, set) => page.ask(where, `(() => { const box = boxOf; boxOf = () => [0, 0, 100, 100]; try { return Stage.part('${part.id}', ${JSON.stringify(set)}, 'uef'); } finally { boxOf = box; } })()`)?.svg || '';
  const tags = [...draw(`part ${part.id}`, {}).matchAll(/<g class="(?:[a-z]+ )*(?:b|fld)[ "][^>]*>/g)].map(([tag]) => Object.fromEntries([...tag.matchAll(/data-(\w+)="([^"]*)"/g)].map(([, k, v]) => [k, v])));
  const can = new Map(tags.map(d => [d.id ? d.id.replace(/\d+/g, '') : d.wsl ?? d.field, d.id ? { id: d.id, data: d } : d.wsl ? { slide: d.wsl, v: .25 } : d.field ? { field: d.field, words: 'Qz <7>' } : null]));
  if (tags.some(d => /^p\d+-/.test(d.id ?? ''))) fault(`part ${part.id}`, 'its buttons lose their names on its page');
  for (const did of can.values()) { if (!did) continue; used++;
    const where = `part ${part.id}, used: ${JSON.stringify(did).slice(0, 80)}`, got = page.ask(where, `Stage.use('${part.id}', {}, 'uef', ${JSON.stringify(did)})`); if (!got) continue;
    const svg = draw(where, got.set); if (svg) look(where, svg); if (did.field && !/Qz/.test(svg)) fault(where, 'the words are not shown');
    const own = (part.props || []).some(p => ['on', 'cur', 'v'].includes(p.id)); if (own && (did.slide || /^part/.test(did.id)) && !Object.keys(got.set).length) fault(where, 'it stays as it was'); }
}
// A link can carry a part's words: they have to stay words.
for (const part of parts) for (const p of part.props || []) {
  const where = `part ${part.id}, ${p.id} from a link`, made = ask(where, `(() => { const box = boxOf; boxOf = () => [0, 0, 100, 100]; try { return Stage.part('${part.id}', { ${p.id}: '<img src=x onerror=y>"\\'' }, 'uef'); } finally { boxOf = box; } })()`);
  if (made && /<img|onerror=y>/.test(made.svg)) fault(where, 'it goes into the page as markup');
  if (made) look(where, made.svg);
}
ask('the foundations', 'designValues()');
// The room shows the map that was chosen.
if (!ask('the map of the room', `(() => { Stage.show('lobby', 'uef'); roomNow(); svMapSet('scmp_013'); render(); return svg.innerHTML.includes(IMG.mp_scmp_013); })()`)) fault('the map of the room', 'another map was chosen, and the picture stays');
// The other way round: what the game has is drawn here, or is on the list of what isn't.
const game = path.join(__dirname, '../../data/scfa/modules/lua/ui'), listed = new Set(ask('in-game.js', '[...Object.values(IN_GAME), ...DRAWN_WITH, ...NOT_DRAWN.map(m => m.file)]'));
for (const [folder, name] of [['launcher', /(page|window)\.lua$/], ['game', /glass\.lua$/]]) for (const file of fs.readdirSync(path.join(game, folder)).filter(f => name.test(f) && f !== 'menuwindow.lua')) {
  if (!listed.has(`data/scfa/modules/lua/ui/${folder}/${file}`)) fault('the screen map', `the game has ${folder}/${file}, and design/in-game.js doesn't say whether it is drawn here`);
}
for (const file of listed) if (!fs.existsSync(path.join(__dirname, '../..', file))) fault('the screen map', `in-game.js names ${file}, which isn't there`);
// The screen map has each of them once.
const placed = []; (function walk(n) { if (!n) return; placed.push(n.key); n.under.forEach(walk); })(ask('the screen map', 'Stage.map()'));
const toPlace = [...screens.flatMap(g => g.screens).flatMap(s => [s.id, ...s.states.map(([words]) => `${s.id}/${words}`)]), ...ask('in-game.js', 'NOT_DRAWN.map(m => m.file)').map(f => f.slice('data/scfa/modules/lua/ui/'.length, -4))];
for (const key of toPlace) { const times = placed.filter(k => k === key).length; if (times !== 1) fault('the screen map', `${key} is on it ${times} times: design/map.js says where it stands`); }
// The factions' colours are written in the game as well: both have to say the same.
const palettes = fs.readFileSync(path.join(game, 'remaster/vector.lua'), 'utf8').split('local Palettes = {')[1]?.split('\n}')[0] || '', colours = ask('kit.js', 'F');
for (const faction of Object.keys(colours)) {
  const inGame = [...(palettes.match(new RegExp(`${faction} = \\{([^}]*)\\}`))?.[1] || '').matchAll(/(\w+) = '(\w{6})'/g)];
  if (!inGame.length) fault('the colours', `remaster/vector.lua of the game has no palette for ${faction} where it was`);
  for (const [, name, value] of inGame) if (colours[faction][name] !== `#${value}`) fault('the colours', `${faction} ${name} is ${colours[faction][name]} in design/kit.js and #${value} in the game's remaster/vector.lua`);
}
(async () => {
await screensDone;
for (const said of told) { faults.push(...said.faults); drawn += said.drawn; states += said.states; clicks += said.clicks; fields += said.fields; for (const k in said.moves) moves[k] ||= said.moves[k]; }
for (const k in moves) if (!moves[k] && !RESTS[k] && !RESTS[k.split(' ')[1]]) fault('a button that does nothing', moves[k + '?']);
// A thread tells all it has seen so far, so the order of the screens decides which words stay.
for (const said of told) { for (const from in said.leads) leads[from] = { ...said.leads[from], ...leads[from] }; for (const part in said.partOf) for (const id of said.partOf[part]) partOf[part].add(id); }
// What was seen on the way is written down for the book, which can't press every button itself.
const order = screens.flatMap(g => g.screens.map(s => s.id)), lines = (name, entries) => `  ${name}: {\n${entries.map(([k, v]) => `    ${JSON.stringify(k)}: ${JSON.stringify(v)},\n`).join('')}  },\n`;
const made = `// Written by check.js --write, from drawing every screen and pressing its buttons: which screen leads to which, by which
// button, and on which screens a part is. Don't change it by hand.
const LINKS = {
${lines('leads', order.filter(id => leads[id]).map(id => [id, Object.fromEntries(order.filter(to => to !== id && to in leads[id]).map(to => [to, leads[id][to]]))]).filter(([, to]) => Object.keys(to).length))}${lines('parts', parts.map(p => [p.id, order.filter(id => partOf[p.id].has(id))]))}};
`;
if (process.argv.includes('--write')) fs.writeFileSync(here(LINKS), made);
else if (fs.readFileSync(here(LINKS), 'utf8').replace(/\r/g, '') !== made) fault(LINKS, 'the screens lead elsewhere or have other parts now: run check.js --write');
const ids = parts.map(p => p.id); ids.filter((id, i) => ids.indexOf(id) !== i).forEach(id => fault('the library', `two parts are called ${id}`));
for (const line of faults.slice(0, 40)) console.error(line);
if (faults.length > 40) console.error(`... and ${faults.length - 40} more`);
console.log(`${drawn} pictures of ${screens.reduce((sum, g) => sum + g.screens.length, 0)} screens, ${states} states of them and ${parts.length} parts, ${clicks} clicks, ${fields} fields written into, ${used} uses of a part, ${faults.length} faults`);
process.exit(faults.length ? 1 : 0);
})();
