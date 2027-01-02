// ---- The screen map: what stands under what, from the launcher on. ----
// An item is a screen of the list, one of its states as `screen/state`, a page of the game that isn't drawn here (by its
// file, as in in-game.js), or words of its own for a branch. After it: how one gets there, when no button of the drawn
// screens says it, and what stands under it. States that aren't named here hang under their screen by themselves.
// check.js wants every screen of the list and every page of the game once.
const MAP = ['launcher', '', [
  ['*Play', 'Play in the bar', [
    ['*Custom games', 'The first page', [['launcher/list'], ['launcher/filters'], ['launcher/sort'], ['launcher/hov2'], ['launcher/host'], ['launcher/hosted'], ['launcher/watch'], ['launcher/paused']]],
    ['launcher/mm', 'Matchmaking in the strip'], ['launcher/lan', 'LAN in the strip'], ['launcher/tr', 'Training in the strip'],
    ['camp', '', [['briefing']]],
    ['skirmish', '', [['survhud', 'A survival game starts', [['survend', 'The last wave is over']]]]],
    ['lobby', '', [
      ['room'], ['restrict'], ['launcher/roombox'],
      ['loading', '', [
        ['game/leaveload'],
        ['hud', 'The game has loaded', [
          ['*Panels', 'On the battle', [['score'], ['modes'], ['priority'], ['pings'], ['vet'], ['tips'], ['notices'], ['effects'], ['netgraph', 'Shift+F11'], ['pause'], ['game/skyglass', 'The sky button'], ['game/unitpreview', 'A balance change shown'], ['griff/griffhud', 'Touch controls'], ['hud/editor', 'Options, Arrange']]],
          ['*A mission', 'From the campaign', [['objhud'], ['objectives'], ['transmission'], ['tutor'], ['faction']]],
          ['menu', '', [['save'], ['load'], ['options'], ['keys', '', [['hotbuild']]], ['notify'], ['confirm'], ['game/leaving', 'Leaving takes long']]],
          ['*With others', 'Keys and events', [['chat', 'Enter', [['chatset']]], ['diplomacy'], ['votes', 'Someone asks for a vote'], ['network', 'F11 in a network game'], ['rename', 'Ctrl+N'], ['connection', 'A player is gone'], ['desync', 'Two games differ'], ['game/rejoinglass', 'Back in a running game']]],
          ['end', 'The game is over'], ['game/benchmark', 'The benchmark has run'],
        ]],
        ['replay', 'A replay has loaded'],
      ]],
    ]],
  ]],
  ['launcher/chat', 'Chat in the bar', [['launcher/contactspage', 'Contacts in the strip'], ['launcher/report', 'A player’s menu']]],
  ['launcher/lb', 'Leaderboards in the bar', [['launcher/tournamentspage', 'Tournaments in the strip']]],
  ['launcher/rp', 'Replays in the bar', [['launcher/savewindow', 'Saved games and replays']]],
  ['launcher/vault', 'Vault in the bar', [['launcher/vault/vt1', 'Mods in the strip'], ['launcher/reviews', 'Stars of a map or mod'], ['launcher/upload', 'Upload']]],
  ['launcher/units', 'Units in the bar'],
  ['launcher/news', 'News in the bar', [['launcher/eventspage', 'Events in the strip'], ['launcher/linkspage', 'Links in the strip'], ['patchnotes']]],
  ['launcher/set', 'The sliders', [['launcher/phonepage', 'Share to phone']]],
  ['launcher/acct', 'Your name', [['launcher/profile', 'Your profile'], ['launcher/profilewindow', 'Manage profiles']]],
  ['launcher/srv', 'The server’s name'], ['launcher/bell', 'The bell'], ['launcher/bug', 'The beetle'], ['launcher/downloads', 'The download in the status line'],
  ['*Back after a crash', 'The launcher starts again', [['rejoin'], ['rejoinkept', 'Later'], ['fafreturn', 'In the FAF client']]],
  ['*Its looks', 'Settings', [['launcher/modern'], ['launcher/modern/list'], ['launcher/classic', 'The Classic look'], ['launcher/softwarerenderer', 'No graphics card']]],
]];
// The launcher's own pages: states of its screen here, pages in the game.
const MAP_PAGES = ['mm', 'lan', 'tr', 'chat', 'lb', 'rp', 'vault', 'vault/vt1', 'units', 'set', 'news', 'bug'];
// Each item with its name, where it opens, and how far it is.
function mapOf([key, by = '', under = []], from = 'launcher', placed = mapPlaced()) {
  const [id, ...words] = key.split('/'), entry = LISTG.flatMap(g => g[1]).find(s => s[0] === id), state = words.length && (SCREEN_STATES[id] || []).find(([w]) => w === words.join('/'));
  const undrawn = words.length && !state && NOT_DRAWN.find(m => m.file.endsWith(`/ui/${key}.lua`)), screen = !words.length && entry ? id : from;
  const below = under.map(u => mapOf(u, screen, placed)), rest = screen === key ? (SCREEN_STATES[id] || []).filter(([w]) => !placed.has(`${id}/${w}`)) : [];
  const states = rest.map(([w, name]) => ({ key: `${id}/${w}`, kind: 'state', name, by: '', screen: id, state: w, under: [] }));
  if (states.length) below.push({ key: `${id}/*`, kind: 'branch', name: states.length > 1 ? `${states.length} states` : 'A state', by: 'Chosen above the screen', screen: id, state: '', under: states });
  if (key[0] === '*') return { key, kind: 'branch', name: key.slice(1), by, screen: from, state: '', under: below };
  if (undrawn) return { key, kind: 'undrawn', name: undrawn.name.replace(/^Launcher: ./, s => s.slice(-1).toUpperCase()), by, file: undrawn.file, under: below };
  if (state) return { key, kind: id === 'launcher' && MAP_PAGES.includes(state[0]) ? 'screen' : 'state', far: 1, name: state[1], by, screen: id, state: state[0], under: below };
  if (words.length || !entry) throw new Error(`The screen map names ${key}, which is no screen, state or page of the game`);
  return { key, kind: 'screen', name: entry[1], by: by || LINKS.leads[from]?.[id] || '', screen: id, state: '', far: entry[2], under: below };
}
const mapPlaced = (item = MAP, all = new Set()) => { all.add(item[0]); for (const u of item[2] || []) mapPlaced(u, all); return all; };
