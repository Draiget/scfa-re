// Which form of the main menu a screen of a size has.

interface FormOfMenu {
  /** What the bar has room for. */
  readonly bar: 'broad' | 'folded' | 'least' | 'middle' | 'narrow' | 'wide';
  readonly form: 'flat' | 'narrow' | 'wide';
  /** How much room a line of a game has. */
  readonly room: 'narrow' | 'wide';
  /** How far apart all things stand. */
  readonly space: 'compact' | 'large' | 'narrow';
}

/** A phone held sideways, or a window as low as one. */
const FLAT = 620;
/** Lower than this, the ways to play stand closer together. */
const HIGH = 850;
const WIDE = 1400;
/** A window narrower than this is a phone for the menu. */
const CONSOLE = 720;
/** Narrower than this, a list has no room for anything beside it. */
const DETAILS = 640;

/** What each form of the bar needs so that all its words are whole. */
const BARS = { broad: 1880, folded: 1000, middle: 1700, narrow: 1340, wide: 2000 } as const;
const WIDEST_FIRST = ['wide', 'broad', 'middle', 'narrow', 'folded'] as const;

const barOf = (across: number): FormOfMenu['bar'] => WIDEST_FIRST.find((bar) => across >= BARS[bar]) ?? 'least';

const formOfMenu = (across: number, down: number): FormOfMenu => {
  const bar = barOf(across);
  const small = across < DETAILS ? 'narrow' : 'flat';
  const room = across < WIDE ? 'narrow' : 'wide';
  if (down <= FLAT || across < CONSOLE) {
    return { bar, form: small, room, space: 'narrow' };
  }
  return { bar, form: 'wide', room, space: across < WIDE || down < HIGH ? 'compact' : 'large' };
};

export { CONSOLE, FLAT, formOfMenu };
