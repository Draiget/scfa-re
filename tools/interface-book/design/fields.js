// ---- Typing. ----
// A field is drawn like everything else. A click on it lays a real input of the browser over it, so that the caret,
// selecting, copying and a phone's keyboard work as everywhere. Its words are kept here, by the field's name.
const FIELD = { on: null, said: {}, seen: {} };
const said = (key, is = '') => FIELD.said[key] ?? is;
// The words of a field with the area that takes the click; the frame round it is the caller's. `is` are the words it starts
// with (`raw`: they are markup already), `hint` stands there while it is empty, `auto` takes what is typed when no field is open, `change` and `enter` are
// told the words, and `clear` empties it after Enter.
function typed(key, x, y, w, h, o = {}) {
  FIELD.seen[key] = o; const words = said(key, o.is), s = o.s ?? 14, pad = o.pad ?? 12, id = 'fl' + (++uid), by = y + h / 2 + s * .35;
  const look = { s, w: words ? o.w ?? 500 : 400, f: words ? o.f ?? '#f1f6f7' : T.dim, x: o.mono ? 'style="font-family:Consolas,monospace"' : '' };
  return `<g class="fld" data-field="${key}" data-look="${s},${pad},${o.mono ? 1 : 0},${o.w ?? 500}" data-words="${(o.raw ? String : plainWords)(words)}"><rect x="${n(x)}" y="${n(y)}" width="${n(w)}" height="${n(h)}" fill="transparent"/>` +
    (FIELD.on === key ? '' : `<clipPath id="${id}"><rect x="${n(x)}" y="${n(y)}" width="${n(w - 4)}" height="${n(h)}"/></clipPath><g clip-path="url(#${id})">${txt(n(x + pad), n(by), (o.raw ? String : plainWords)(words || o.hint || ''), look)}</g>` +
      (o.auto ? `<rect class="pulse" x="${n(x + pad + (words ? Math.min(w - pad - 8, mw(words, s, o.w ?? 500)) + 2 : -4))}" y="${n(y + h / 2 - s * .65)}" width="1.600" height="${n(s * 1.3)}" fill="${T.core}"/>` : '')) + '</g>';
}
const plainWords = s => String(s).replace(/[&<>"]/g, c => `&#${c.charCodeAt(0)};`);
const typeBox = $('#type');
function typeInto(key, end) { const o = FIELD.seen[key]; if (!o) return; FIELD.on = key; render(); typeBox.value = said(key, o.is); typeBox.maxLength = o.max ?? 120; typeBox.focus({ preventScroll: true }); end ? typeBox.setSelectionRange(typeBox.value.length, typeBox.value.length) : typeBox.select(); }
function typeEnd() { if (!FIELD.on) return; FIELD.on = null; typeBox.hidden = true; render(); }
// What the words are now: kept, told, and the picture follows them.
function typeSays(key, words) { FIELD.said[key] = words; FIELD.seen[key]?.change?.(words); render(); }
function typeEnter(key) { const o = FIELD.seen[key], words = said(key, o?.is).trim(); if (o?.clear) { FIELD.said[key] = ''; typeBox.value = ''; } else typeEnd(); if (words || !o?.clear) o?.enter?.(words); render(); }
// Over the field, wherever it is drawn now. It goes away with its field.
function typePlace() {
  if (!FIELD.on) return; const el = document.querySelector(`[data-field="${FIELD.on}"]`), r = el?.firstElementChild.getBoundingClientRect(); if (!r?.width) { FIELD.on = null; typeBox.hidden = true; return; }
  const k = r.width / el.firstElementChild.getBBox().width, [s, pad, mono, weight] = el.dataset.look.split(',').map(Number);
  typeBox.hidden = false; Object.assign(typeBox.style, { left: r.left + 'px', top: r.top + 'px', width: r.width + 'px', height: r.height + 'px', padding: `0 ${4 * k}px 0 ${pad * k}px`, font: `${weight} ${s * k}px ${mono ? 'Consolas, monospace' : '"Exo 2", sans-serif'}`, caretColor: T.core });
}
typeBox?.addEventListener('input', () => FIELD.on && typeSays(FIELD.on, typeBox.value));
typeBox?.addEventListener('blur', () => setTimeout(() => { if (FIELD.on && document.activeElement !== typeBox) typeEnd(); }));
typeBox?.addEventListener('keydown', e => {
  e.stopPropagation(); const key = FIELD.on; if (!key) return;
  if (e.key === 'Enter') { e.preventDefault(); typeEnter(key); } else if (e.key === 'Escape') { e.preventDefault(); typeEnd(); }
  else if (e.key === 'Tab' && FIELD.seen[key]?.tab) { e.preventDefault(); FIELD.seen[key].tab(); render(); }
  else if (e.key === 'Tab') { e.preventDefault(); const all = [...document.querySelectorAll('#stage [data-field]')].map(f => f.dataset.field), to = all[(all.indexOf(key) + (e.shiftKey ? all.length - 1 : 1)) % all.length]; if (to && to !== key) { typeEnd(); typeInto(to); } }
});
// A letter with no field open goes to the one that waits for it. The browser writes it there itself, as the input has the focus by then.
function typeAuto(e) {
  if (e.ctrlKey || e.metaKey || e.altKey || (e.key.length !== 1 && e.key !== 'Backspace') || FIELD.on) return false;
  const key = [...document.querySelectorAll('#stage [data-field]')].map(f => f.dataset.field).reverse().find(k => FIELD.seen[k]?.auto); if (!key) return false;
  typeInto(key, true); return true;
}
const finds = (key, ...words) => { const q = said(key).trim().toLowerCase(); return !q || words.some(w => String(w).toLowerCase().includes(q)); };
