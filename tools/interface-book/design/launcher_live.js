// ---- What the launcher's controls do: notices, dropdowns, downloads, chat channels, the party, News and Report a bug. ----
// The pages themselves are in launcher.js and launcher_more.js. Everything here is sample data that changes as you use it.
LNMODS.push(['Advanced Target Priorities', 'FAF', 'Sim', '12', '186k', 4.6, 1, 'More presets for what your units shoot at first.']);
const lnSay = (t, sub = '') => { LN.toast = { t, sub, at: Date.now() }; };
const lnCopy = (words, t) => { navigator.clipboard?.writeText(words)?.catch?.(() => {}); lnSay(t, words); };
const lnWeb = url => { window.open?.(url, '_blank', 'noopener'); lnSay('Opens in your browser', url.replace(/^https:\/\//, '')); };
const lnLater = t => lnSay(t, 'The game has this page. The storybook doesn’t draw it yet.');

// A dropdown: the field shows the choice, a click opens the list under it. LN.val keeps what was chosen, by the field's id.
LN.drop = {}; LN.val = {};
const lnPicked = id => LN.val[id] ?? 0;
function lnDrop(id, x, y, w, items, tip = 'Choose', o = {}) { LN.drop[id] = { x, y, w, h: 36, items, cur: o.cur ?? lnPicked(id), take: o.take }; return btn(id, tip, lnField(x, y, w, items[o.cur ?? lnPicked(id)], { chev: 1, mono: o.mono })); }
// Another button that opens a list: an invitation, a folder. Nothing in it is ticked.
const lnOpens = (id, x, y, w, h, items, take) => { LN.drop[id] = { x, y, w, h, items, cur: -1, take }; };
function lnPicker(K) {
  const d = LN.drop[LN.menu], h = d.items.length * 34 + 14, y = d.y + d.h + 6 + h > 1040 ? d.y - 6 - h : d.y + d.h + 6;
  return K.pop(d.x, y, d.w, h) + d.items.map((t, i) => { const yy = y + 7 + i * 34, on = i === d.cur;
    return btn('ln_pk' + i, '', `<rect class="lit2" x="${d.x + 6}" y="${yy}" width="${d.w - 12}" height="32" rx="6" fill="#fff" opacity="0"/>` + (on ? lic('check', d.x + 14, yy + 8, 16, T.glow, 2.6) : '') + txt(d.x + 40, yy + 21, fitW(t, d.w - 56, 14, 600), { s: 14, w: on ? 700 : 500, f: on ? '#f4fbfc' : TXT })); }).join('');
}
// A search field of a page, as wide as it is asked to be.
const lnFind = (K, key, x, y, w, hint, o = {}) => K.field(x, y, w, o.h ?? 34, o.auto || FIELD.on === key) + lic('search', x + 13, y + 9, 17, SUB) + typed(key, x + 34, y, w - 34, o.h ?? 34, { hint, s: 14, pad: 6, ...o });
// A field of a form with words of its own, in the look of lnField.
const lnInput = (key, x, y, w, is, o = {}) => LN.K.field(x, y, w, o.h ?? 36, FIELD.on === key) + typed(key, x, y, w, o.h ?? 36, { is, s: o.mono ? 13 : 14, w: 600, pad: 14, f: TXT, ...o });

// ---- Downloads: one runs at a time, the others wait. They stand still until you start one or open their list. ----
LN.dls = [{ t: 'Hanna Oasis', mb: 4.1, got: .64 }]; LN.dlGo = false;
LN.has = new Set(Object.keys(LNMAP).filter((k, i) => i % 3 === 0));
const lnMapOf = t => Object.keys(LNMAP).find(k => LNMAP[k][0] === t);
const lnGet = (t, mb) => { if (!LN.dls.some(d => d.t === t)) LN.dls.push({ t, mb, got: 0 }); LN.dlGo = true; };
const lnGot = d => { const map = lnMapOf(d.t), mod = LNMODS.find(r => r[0] === d.t); if (map) LN.has.add(map); if (mod) mod[6] = 1; lnSay(`${d.t} downloaded`, map ? 'The map is ready to play.' : mod ? 'The mod is installed.' : 'It is on this PC now.'); };
setInterval(() => { if (V.scr !== 'launcher' || !LN.dlGo || FIELD.on || LN.menu && LN.menu !== 'dl') return; const d = LN.dls.find(d => !d.off); if (!d) { LN.dlGo = false; return; }
  d.got += 1.6 / d.mb; if (d.got >= 1) { LN.dls.splice(LN.dls.indexOf(d), 1); lnGot(d); } render(); }, 500);
function lnDownloads(K) {
  const w = 460, n0 = LN.dls.length, h = 62 + Math.max(1, n0) * 62, x = 960 - w / 2, y = (LN.M ? 1028 - WM : 1032) - h; let s = K.pop(x, y, w, h) + txt(x + 20, y + 32, 'Downloads', { s: 16, w: 700, f: '#f4fbfc' });
  if (!n0) return s + txt(x + 20, y + 72, 'Nothing is downloading. Maps and mods from the Vault come here.', { s: 13.5, f: SUB });
  LN.dls.forEach((d, i) => { const yy = y + 50 + i * 62, run = !d.off && d === LN.dls.find(q => !q.off); s += txt(x + 20, yy + 20, d.t, { s: 14.5, w: 700, f: TXT }) + txt(x + w - 100, yy + 20, `${(d.mb * d.got).toFixed(1)} of ${d.mb} MB  ·  ${d.off ? 'paused' : run ? '3.1 MB/s' : 'waits'}`, { s: 12.5, a: 'end', f: SUB }) +
    `<rect x="${x + 20}" y="${yy + 32}" width="${w - 120}" height="6" rx="3" fill="#fff" fill-opacity=".12"/><rect x="${x + 20}" y="${yy + 32}" width="${n((w - 120) * d.got)}" height="6" rx="3" fill="${d.off ? SUB : T.glow}"/>` +
    btn('ln_dp' + i, d.off ? 'Go on' : 'Pause', `<rect x="${x + w - 88}" y="${yy + 10}" width="32" height="32" fill="transparent"/>` + (d.off ? lic('play', x + w - 82, yy + 16, 20, T.glow) : `<path d="M${x + w - 77} ${yy + 18}v16M${x + w - 69} ${yy + 18}v16" stroke="${SUB}" stroke-width="3"/>`)) +
    btn('ln_dx' + i, 'Cancel', `<rect x="${x + w - 50}" y="${yy + 10}" width="32" height="32" fill="transparent"/>` + lic('x', x + w - 44, yy + 16, 20, SUB, 2.4)); });
  return s;
}

// ---- Chat: each channel keeps its own talk. A message is [time, player, words, 1 when it names you]; without a time the engine says it. ----
const LNTALK = (() => { const say = ['anyone up for a 1v1?', 'the new water looks great', 'gg all, close one', 'who hosts dual gap?', 'my rating dropped 40 today, new keyboard', 'watch the replay, minute 14', 'lf2m Open Palms', 'ping is fine here', 'brb food', 'who wants coop, Red Flag hard', 'nice nuke', 'that was my nuke :('];
  return Array.from({ length: 26 }, (_, i) => [`18:${String(20 + i).padStart(2, '0')}`, 16 + (i * 7) % 40, say[(i * 5) % 12]]); })();
LN.chs = [
  { t: '#aeolus', here: '312', about: 'FAF’s main channel: be kind, no spam', talk: [...LNTALK, ['19:02', 14, 'Seton’s tonight at 20:00, casting it on stream'], ['19:03', 7, 'gl! anyone for 2v2 on our server? ru-1 has seats'], ['19:03', 1, 'Draiget: joining yours, give me a sec', 1], ['19:04', 3, 'server games are cheating, p2p or nothing'], ['19:04', 14, 'Tuskhorn, keep it civil please'],
    [null, 'Kazbek_77 invited you to “2v2 on our server, all welcome”'], ['19:05', 10, 'new patch notes are up, the Jester change is big'], ['19:06', 11, 'how do i get the map generator to work?'], ['19:06', 8, 'tank_kid: Vault, then Map generator, it downloads what it needs'], ['19:07', 2, 'brb']] },
  { t: '#newbie', here: '88', about: 'Ask anything, everyone started here', talk: [['18:40', 11, 'why does my base stop building?'], ['18:41', 8, 'you ran out of mass: build extractors before more factories'], ['18:42', 11, 'oh. thanks!'], ['18:55', 2, 'is there a way to queue upgrades?'], ['18:56', 13, 'hold Shift and click the next one'], ['19:01', 5, 'the Training tab has a good tutorial too']] },
  { t: '#clan-SNF', here: '12', about: 'The clan’s own channel', un: 3, talk: [['18:30', 9, 'clan game on Saturday, who is in?'], ['18:33', 1, 'me, and I bring two more'], ['18:58', 9, 'map is Seton’s, mids are taken'], ['19:00', 1, 'Draiget: can you take air?', 1], ['19:01', 9, 'or beach']] },
  { t: 'Kazbek_77', who: 1, un: 2, talk: [['18:59', 1, 'hey, 2v2 tonight?'], ['19:03', 1, 'I am in your lobby already']] },
  { t: 'Nadir', who: 9, talk: [['17:20', 9, 'thanks for the game'], ['17:21', 0, 'same, well played']] }];
LN.drafts = {};
// The channel of that name, made when there is none: channels first, private talks under them.
function lnChannel(t) {
  const who = t[0] === '#' ? undefined : LNPL.findIndex(p => p[0].toLowerCase() === t.toLowerCase()); if (who === -1) { lnSay(`${t} isn’t here`, 'Check the name: only players who are online can be written to.'); return -1; }
  const name = who === undefined ? t.toLowerCase().replace(/[^#\w-]/g, '') : LNPL[who][0]; let at = LN.chs.findIndex(c => c.t === name);
  if (at < 0) { at = who === undefined ? LN.chs.findIndex(c => c.who !== undefined) : LN.chs.length; if (at < 0) at = LN.chs.length; LN.chs.splice(at, 0, who === undefined ? { t: name, here: '1', about: 'A new channel: you are the first here', talk: [] } : { t: name, who, talk: [] }); }
  LN.chan = at; LN.chs[at].un = 0; return at;
}
function lnWrite(words) { // Enter and Send
  const to = /^\/w\s+(\S+)\s*(.*)$/i.exec(words); if (to) { if (lnChannel(to[1]) >= 0 && to[2]) LN.chs[LN.chan].talk.push(['19:08', ME, to[2]]); } else if (words) LN.chs[LN.chan].talk.push(['19:08', ME, words]);
  SBEND.add('lnchat' + LN.chan); // the newest line is in sight
}

// ---- The bell ----
LN.bell = [{ ic: 'users', t: 'Kazbek_77 invites you', d: 'to “2v2 on our server, all welcome” on ru-1', when: '2 min ago', un: 1, act: 'join' }, { ic: 'download', t: 'Update 2026.12.005 is ready', d: 'Restart to update; your settings stay', when: '1 h ago', un: 1, act: 'restart' }, { ic: 'check', t: 'Hanna Oasis downloaded', d: 'Ready for the game you looked at', when: 'yesterday' }];
LN.bell.splice(2, 1, { ic: 'trophy', t: 'The season ends in 9 days', d: 'You are 24 points from the next division', when: 'yesterday' });
const lnUnread = () => { LN.bellN = LN.bell.filter(b => b.un).length; };

// ---- Matchmaking: the queue you wait in since when, the party, the factions you would play ----
LN.mmAt = Date.now() - 42000; LN.ff = new Set([0, 1, 3]); LN.party = [[0, 'Leader · ready'], [1, 'Ready'], [7, 'Invited · waiting']];
const lnWaits = () => { const s = Math.max(0, Math.floor((Date.now() - LN.mmAt) / 1000)); return `Cancel  ${Math.floor(s / 60)}:${String(s % 60).padStart(2, '0')}`; };
setInterval(() => { if (V.scr === 'launcher' && LN.page === 'mm' && LN.mmq >= 0) { const words = document.querySelector('[data-id="ln_qx"] text'); if (words && words.textContent !== lnWaits()) document.querySelectorAll('[data-id="ln_qx"] text').forEach(t => { t.textContent = lnWaits(); }); } }, 500);
const lnInvites = () => LNPL.map((p, i) => i).filter(i => i < 16 && i !== ME && LNPL[i][5] !== 'foe' && !LN.party.some(m => m[0] === i) && !/In game/.test(LNPL[i][7])).slice(0, 8);
function lnInvite(p) { const member = [p, 'Invited · waiting']; LN.party.push(member); setTimeout(() => { if (!LN.party.includes(member)) return; member[1] = 'Ready'; lnSay(`${LNPL[p][0]} joined your party`, `${LN.party.length} of 4 players`); if (V.scr === 'launcher') render(); }, 2600); }

// ---- Settings that start at something else than on ----
const LNST0 = { ...LN.st }, LNLIST = { lang: ['English', 'Deutsch', 'Français', 'Русский', 'Polski', 'Español', 'Čeština', '简体中文'], hsrv: ['Nearest: ru-1 Moscow, 38 ms', 'eu-1 Frankfurt, 61 ms', 'us-1 Ashburn, 128 ms'] };
const LNDIRS = ['C:\\ProgramData\\FAForever\\bin_x64', 'D:\\Games\\FAForever\\bin_x64', 'D:\\SteamLibrary\\steamapps\\common\\Supreme Commander Forged Alliance\\bin'];
// Buttons of a setting: what stands beside them now, what the button says, and what a press does.
const LNDO = {
  cache: () => LN.st.cleared ? ['365 maps and 31 mods: 2.7 GB', 'Clear unused', () => lnSay('Nothing to clear', 'Every map and mod here was used in the last 90 days.')] : ['412 maps and 37 mods: 3.2 GB', 'Clear unused', () => { LN.st.cleared = true; lnSay('0.5 GB cleared', '47 maps and 6 mods that were not used for 90 days.'); }],
  faf: () => LN.paused ? ['Draiget, signed out', 'Sign in', () => { LN.paused = false; lnSay('Signed in as Draiget', 'You are back in the lobby of ' + lnShort() + '.'); }] : ['Draiget, signed in', 'Sign out', () => { LN.paused = true; lnSay('Signed out', 'Client-server games still work without an account.'); }],
  steam: () => LN.st.nosteam ? ['Not linked', 'Link Steam', () => { LN.st.nosteam = false; lnSay('Steam linked', 'It owns Forged Alliance.'); }] : ['Linked: owns Forged Alliance', 'Unlink', () => { LN.st.nosteam = true; lnSay('Steam unlinked', 'Link it again before you host through Steam.'); }],
  logs: () => ['For bug reports: the game’s log and crash files', 'Open folder', () => lnSay('Opens in Windows', 'C:\\Users\\Player\\AppData\\Local\\scfa-re\\logs')],
};
const lnSetRows = () => said('ln_qs').trim() ? LNSET.flatMap(c => c[4].filter(r => finds('ln_qs', r[2], r[3], c[2])).map(r => r)).slice(0, 11) : LNSET[LN.scat][4];

// ---- The map a generator's settings make: the same one for the same seed ----
LN.gen.seed = 'neroxis_map_7f3a9c';
const lnGenMap = () => { const g = LN.gen, seed = g.seed === 'neroxis_map_7f3a9c' ? 0 : [...g.seed].reduce((a, c) => (a * 31 + c.charCodeAt(0)) % 9973, 7); return Object.keys(LNMAP)[(g.pl * 3 + g.sz + g.ter + seed + (g.water > 60 ? 3 : 0)) % 24]; };
const lnSeed = () => 'neroxis_map_' + Math.floor(Math.random() * 0xffffff).toString(16).padStart(6, '0');

// ---- News: FAF's posts as cards with their pictures, the chosen one in full, the links ----
// Made-up posts. Title, kind (1 tournaments, 2 game updates, 3 community), day, who wrote it, picture, words.
const LNNEWS = [
  ['Winter Cup: sign-ups are open', 1, '30 Dec 2026', 'Valk', 'scmp_013', ['Sixteen seats, 1v1, best of three. The final is best of five and is cast live.', 'Sign up until Friday evening. The maps are the ladder’s pool of this month, and every round has a day of its own, so nobody plays two in one night.', 'The first three keep the winter badge on their profile for a year.']],
  ['What changed in the last game update', 2, '28 Dec 2026', 'Petrichor', 'scmp_009', ['Transports no longer drop their cargo beside the order when a shield stands there.', 'The strategic view shows pings of your allies above your own units, and the hotkeys of the build menu can be set for each faction.', 'The full list is in the patch notes.']],
  ['Three maps to try over the holidays', 3, '24 Dec 2026', 'Mireille', 'scmp_028', ['A crater lake, a frozen river and a desert with one way through: three maps for four to eight players that deserve more games.', 'All three are in the Vault, and each has a replay that shows how it opens.']],
  ['2v2 league, round four', 1, '21 Dec 2026', 'Valk', 'scmp_026', ['Eight teams are left. Two of them have not lost a game yet, and they meet this round.', 'Games are on Sunday. The times are on the tournament’s page.']],
  ['Ladder pool for January', 2, '19 Dec 2026', 'Petrichor', 'scmp_040', ['Seven maps stay, five are new. Two 5 km maps make room for larger ones in the upper half of the ladder.', 'The pool changes on the first of the month.']],
  ['Cast of the month: forty minutes on Seton’s', 3, '16 Dec 2026', 'Okonkwo', 'scmp_007', ['Two navies, one lost commander, and a comeback that nobody in the chat believed in.', 'The cast has Russian and English sound.']],
  ['Coaching: ask for an hour', 3, '12 Dec 2026', 'Brynja', 'scmp_001', ['Six players with a rating over 1500 give an hour a week to anyone who asks.', 'Write in #newbie which part of the game you want to look at, and bring a replay.']]];
const LNLINKS = [['globe', 'Website', 'https://www.faforever.com/'], ['news', 'Forum', 'https://forum.faforever.com/'], ['book', 'Wiki', 'https://wiki.faforever.com/'], ['trophy', 'Tournaments', 'https://tournaments.faforever.com/'], ['shield', 'Rules', 'https://www.faforever.com/rules']];
LN.news = 0; LN.newsT = 0;
function lnNews(K, M, L, R, ay0, ay1) {
  const top = ay0 + 44, DW = 760, GW = R - L - DW - 24, list = LNNEWS.map((p, i) => [p, i]).filter(([p]) => !LN.newsT || p[1] === LN.newsT), ly = ay1 - 92;
  let s = lnSubTabs(K, M, L, ay0 + 16, [['All'], ['Tournaments'], ['Game updates'], ['Community']], LN.newsT, 'ln_nt'), b = '';
  list.forEach(([[t, , day, by, m, words], i], k) => { const y = top + k * 122; b += btn('ln_np' + i, '', K.row(L, y, GW, 112, i === LN.news) + `<rect class="hov" x="${L}" y="${y}" width="${GW}" height="112" rx="8" fill="#fff"/><image href="${IMG['mp_' + m]}" x="${L + 10}" y="${y + 10}" width="92" height="92"/>` +
    txt(L + 120, y + 34, fitW(t, GW - 140, 17, 700), { s: 17, w: 700, f: '#f4fbfc' }) + txt(L + 120, y + 56, `${day}  ·  ${by}`, { s: 12.5, f: DIM }) + lnWrap(words[0], GW - 140, 13.5).slice(0, 2).map((l, j) => txt(L + 120, y + 80 + j * 18, l, { s: 13.5, f: SUB })).join('')); });
  s += sbox('lnnews' + LN.newsT, L - 2, top - 2, GW + 18, ly - top - 8, list.length * 122, b, { bar: 9 });
  s += K.head(L, ly + 22, 'FAF links'); { let x = L; LNLINKS.forEach(([ic, t, url], i) => { const [c, w] = K.chip('ln_url' + i, x, ly + 36, t, false, { ic, tip: url, w: mw(t, 13.5, 700) }); s += c; x += w + 8; }); }
  const [t, , day, by, m, words] = LNNEWS[LN.news], x = R - DW, iw = DW - 56; s += K.big(x, top - 6, DW, ay1 - top + 6); const cid = 'lnn' + (++uid);
  s += `<clipPath id="${cid}"><rect x="${x + 28}" y="${top + 22}" width="${iw}" height="270" rx="${M ? 4 : 10}"/></clipPath><image href="${IMG['mp_' + m]}" x="${x + 28}" y="${top + 22}" width="${iw}" height="270" preserveAspectRatio="xMidYMid slice" clip-path="url(#${cid})"/>` + K.title(x + 28, top + 334, fitW(t, iw, 24, 700), 24) + txt(x + 28, top + 360, `${day}  ·  by ${by}`, { s: 13.5, f: SUB });
  let y = top + 400; words.forEach(p => { lnWrap(p, iw, 16).forEach(l => { s += txt(x + 28, y, l, { s: 16, f: TXT }); y += 25; }); y += 14; });
  return s + K.chip('ln_url0', x + 28, ay1 - 54, 'Open on FAF’s website', false, { ic: 'globe', w: mw('Open on FAF’s website', 13.5, 700) })[0] + (LNNEWS[LN.news][1] === 2 ? K.chip('ln_fa', x + 28 + mw('Open on FAF’s website', 13.5, 700) + 60, ay1 - 54, 'Patch notes', false, { ic: 'book', w: mw('Patch notes', 13.5, 700) })[0] : '');
}

// ---- Report a bug: what went wrong in your words, what goes along, where an answer should go ----
LN.bug = { open: false, attach: true, sent: '', sending: false };
function lnBugDlg(K, M) {
  const b = LN.bug, w = 760, h = 520, x = 960 - w / 2, y = 540 - h / 2, L = x + 32, iw = w - 64, what = said('ln_bw').trim(), ready = what.length > 2;
  let s = `<rect width="1920" height="1080" fill="#000" opacity=".55"/>` + btn('ln_bx', '', `<rect width="1920" height="1080" fill="transparent"/>`) + K.pop(x, y, w, h) + K.title(L, y + 46, 'Report a bug', 22) + btn('ln_bx', 'Close (Esc)', `<rect x="${x + w - 52}" y="${y + 20}" width="32" height="32" fill="transparent"/>` + lic('x', x + w - 46, y + 26, 20, SUB, 2.4));
  s += lnWrap('Goes to this engine’s developers, not to FAF’s moderators. A few words are enough, in any language.', iw, 14).map((l, i) => txt(L, y + 78 + i * 20, l, { s: 14, f: SUB })).join('') + K.head(L, y + 128, 'What went wrong') + lnInput('ln_bw', L, y + 140, iw, '', { h: 48, hint: 'What you did, and what happened', max: 400, w: 500, enter: () => {} });
  s += lnCheck('ln_ba', L, y + 210, 'Attach the logs and the last crashes', b.attach) + lnWrap('The logs name the players, maps and mods of your last games; a crash file holds a piece of the game’s memory.', iw - 30, 13).map((l, i) => txt(L + 28, y + 246 + i * 18, l, { s: 13, f: DIM })).join('');
  s += K.head(L, y + 306, 'An answer to') + lnInput('ln_bc', L, y + 318, 420, '', { hint: 'Discord or e-mail, if you want an answer', max: 100, w: 500 });
  const note = b.sending ? ['Sending...', SUB] : b.sent ? [`Thank you! The report is sent. Its number is ${b.sent}.`, '#8fe06a'] : ready ? ['', SUB] : ['Write a few words about what went wrong.', SUB];
  s += txt(L, y + h - 92, note[0], { s: 14, w: 600, f: note[1] }) + (M ? hair(x + 20, y + h - 76, x + w - 20, y + h - 76, .35) : '');
  return s + K.chip(b.sent ? 'ln_bx' : 'ln_bno', x + w - 32 - 230 - 12 - 110, y + h - 52, b.sent ? 'Close' : 'Cancel', false, { w: 84 - 13 })[0] + K.go(b.sent ? 'ln_bn' : 'ln_bs', x + w - 32 - 230, y + h - 62, 230, M ? 48 : 44, b.sent ? 'Copy number' : 'Send bug report', !b.sent && (!ready || b.sending));
}

// ---- Presses that belong to the above; true when one did ----
function lnLive(id) {
  const k = +(/\d+/.exec(id)?.[0] ?? NaN), d = LN.drop[id];
  if (d) { LN.menu = LN.menu === id ? null : id; LN.fopen = false; }
  else if (/^ln_pk\d/.test(id)) { const from = LN.drop[LN.menu]; if (from) from.take ? from.take(k) : LN.val[LN.menu] = k; LN.menu = null; }
  // the status line
  else if (id === 'ln_dl') { LN.menu = LN.menu === 'dl' ? null : 'dl'; LN.fopen = false; LN.dlGo = true; }
  else if (/^ln_dp\d/.test(id)) { LN.dls[k].off = !LN.dls[k].off; LN.dlGo = true; } else if (/^ln_dx\d/.test(id)) { lnSay('Download cancelled', LN.dls[k].t); LN.dls.splice(k, 1); }
  // a game
  else if (id === 'ln_link') lnCopy('https://scfa.example/g/' + (28104500 + LN.sel), 'Link to this game copied');
  else if (id === 'ln_watch') { enterRoom(false); lbAct(LB.me, 'obs'); go('lobby'); return true; }
  else if (id === 'ln_cj') { flowClick('ln_join'); return true; }
  // the bell
  else if (id === 'ln_b_read') { LN.bell.forEach(b => { b.un = 0; }); lnUnread(); } else if (/^ln_bd\d/.test(id)) { LN.bell.splice(k, 1); lnUnread(); }
  else if (id === 'ln_b_rs') { LN.menu = null; LN.bell = LN.bell.filter(b => b.act !== 'restart'); lnUnread(); lnSay('The launcher restarts', 'It comes back as 2026.12.005 in a few seconds.'); }
  else if (id === 'ln_b_set') { LN.menu = null; LN.page = 'set'; LN.scat = LNSET.findIndex(c => c[0] === 'notes'); FIELD.said.ln_qs = ''; }
  // the account
  else if (id === 'ln_a_user') { LN.menu = null; lnLater('Your profile'); } else if (id === 'ln_a_manage') { LN.menu = null; lnLater('Your profiles in the game'); }
  else if (id === 'ln_a_swap') { LN.menu = null; lnSay('Sign in with another account', 'FAF’s sign-in page opens in your browser.'); } else if (id === 'ln_a_logout') { LN.menu = null; LNDO.faf()[2](); }
  // matchmaking
  else if (/^ln_ff\d/.test(id)) { if (LN.ff.has(k)) { if (LN.ff.size > 1) LN.ff.delete(k); else lnSay('One faction has to stay', 'The queue picks from the lit ones.'); } else LN.ff.add(k); }
  else if (/^ln_pt\d/.test(id)) { const [p] = LN.party.splice(k, 1)[0]; lnSay(`${LNPL[p][0]} left your party`, `${LN.party.length} of 4 players`); }
  // chat
  else if (/^ln_pm\d/.test(id)) lnChannel(LNPL[k][0]); else if (id === 'ln_chx') { LN.chs.splice(LN.chan, 1); LN.chan = 0; }
  // leaderboards and replays
  else if (/^ln_lf_/.test(id)) LN.lbf = id.slice(6); else if (/^ln_ls\d/.test(id)) LN.lbs = k;
  else if (/^ln_rf_/.test(id)) { const q = id.slice(6); LN.rf.has(q) ? LN.rf.delete(q) : LN.rf.add(q); }
  else if (id === 'ln_rdl') { lnGet(`Replay ${LN.rid}`, 2.4); lnSay('The replay downloads', 'It will be under On this PC.'); } else if (id === 'ln_rid' || id === 'ln_fact8') lnCopy(String(LN.rid), 'Replay ID copied');
  // the Vault
  else if (/^ln_vf\d/.test(id)) { LN.vf.has(k) ? LN.vf.delete(k) : LN.vf.add(k); SBS.lnmaps = 0; } else if (/^ln_vmf\d/.test(id)) { LN.vmf = k; SBS.lnmods = 0; }
  else if (id === 'ln_vget') { const m = Object.keys(LNMAP)[LN.vsel], t = LNMAP[m][0]; if (LN.has.has(m)) { LN.has.delete(m); lnSay(`${t} removed`, 'It can be downloaded again at any time.'); } else if (LN.dls.some(d => d.t === t)) { LN.dls = LN.dls.filter(d => d.t !== t); lnSay('Download cancelled', t); } else lnGet(t, 6 + LN.vsel % 9); }
  else if (id === 'ln_vai') { const at = SKMAPS.findIndex(m => m[3] === Object.keys(LNMAP)[LN.vsel]); if (at >= 0) SK.map = at; go('skirmish'); return true; }
  else if (id === 'ln_gseed') { LN.gen.seed = lnSeed(); delete FIELD.said.ln_gs; }
  // settings
  else if (id === 'ln_sreset') { const c = LNSET[LN.scat]; for (const [, key] of c[4]) { if (key in LNST0) LN.st[key] = LNST0[key]; else delete LN.st[key]; delete LN.val['ln_sx_' + key]; delete FIELD.said['ln_sx_' + key]; } if (c[0] === 'look') { LN.look = 'metal'; V.fac = 'uef'; } lnSay(`${c[2]} is back to its defaults`, c[3]); }
  else if (id === 'ln_sl_grid') { over('keys'); return true; } else if (id === 'ln_sl_eye') { over('options'); return true; } else if (id === 'ln_sl_cpu') lnLater('Performance switches');
  // news and a bug
  else if (id === 'ln_news') { LN.page = 'news'; LN.menu = null; LN.fopen = false; } else if (/^ln_nt\d/.test(id)) { LN.newsT = k; } else if (/^ln_np\d/.test(id)) LN.news = k; else if (/^ln_url\d/.test(id)) lnWeb(LNLINKS[k][2]);
  else if (id === 'ln_bug') { LN.bug.open = true; LN.menu = null; LN.fopen = false; } else if (id === 'ln_bx' || id === 'ln_bno') { LN.bug.open = false; if (LN.bug.sent) { LN.bug.sent = ''; delete FIELD.said.ln_bw; } }
  else if (id === 'ln_ba') LN.bug.attach = !LN.bug.attach; else if (id === 'ln_bn') lnCopy(LN.bug.sent, 'Number copied');
  else if (id === 'ln_bs') { LN.bug.sending = true; setTimeout(() => { LN.bug.sending = false; LN.bug.sent = 'B-1284'; if (V.scr === 'launcher') render(); }, 1200); }
  else return false;
  return true;
}
// A double click on a game, or Enter, joins the chosen one.
addEventListener('dblclick', e => { if (V.scr === 'launcher' && e.target.closest?.('[data-lg]')) lnEnter(); });
addEventListener('keydown', e => { if (V.scr === 'launcher' && e.key === 'Enter' && LN.page === 'custom' && !LN.menu && !LN.fopen && !LN.hostOpen && !LN.bug.open && LN.cl == null) lnEnter(); });
const lnEnter = () => { const g = LNG[LN.sel]; if (gFits(g) && !gFull(g)) flowClick('ln_join'); };
// Ctrl+F goes to the page's search.
addEventListener('keydown', e => { if (V.scr !== 'launcher' || !e.ctrlKey || e.key.toLowerCase() !== 'f') return; const key = [...document.querySelectorAll('#stage [data-field]')].map(f => f.dataset.field).find(k => /^ln_q/.test(k)); if (key) { e.preventDefault(); typeInto(key); } });
{ const r = location.hash.slice(1).split('/'); if (r.includes('news')) LN.page = 'news'; if (r.includes('bug')) LN.bug.open = true; if (r.includes('downloads')) LN.menu = 'dl'; }
// ---- The filters of the lists ----
LN.lbf = 'all'; LN.lbs = 2; LN.rf = new Set(['me']); LN.vmf = 0;
// of the same kind one is enough, and every kind has to fit: players, size, then the two that stand alone
const LNVF = [['2', 'pl', 'For 2 players'], ['4', 'pl', 'For 4 players'], ['6', 'pl', 'For 6 players'], ['8+', 'pl', 'For 8 players and more'], ['10 km', 'km', ''], ['20 km', 'km', ''], ['Installed', 'in', 'On this PC'], ['Ranked', 'rk', 'In this month’s ladder pool']];
LN.vf = new Set([3, 5]);
function lnVaultMaps() {
  const fits = (m, i) => [LNPLY[m] === 2, LNPLY[m] === 4, LNPLY[m] === 6, LNPLY[m] >= 8, LNMAP[m][1] === 10, LNMAP[m][1] === 20, LN.has.has(m), ['scmp_013', 'scmp_040', 'scmp_007', 'scmp_016', 'scmp_026'].includes(m)][i], on = [...LN.vf];
  return Object.keys(LNMAP).map((m, i) => i).filter(i => { const m = Object.keys(LNMAP)[i]; return finds('ln_qm', LNMAP[m][0]) && ['pl', 'km', 'in', 'rk'].every(kind => { const of = on.filter(k => LNVF[k][1] === kind); return !of.length || of.some(k => fits(m, k)); }); });
}
