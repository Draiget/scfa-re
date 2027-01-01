// Which form of the main menu a screen of a size has.

interface FormOfMenu {
  /** What the bar has room for. */
  readonly bar: 'broad' | 'folded' | 'least' | 'middle' | 'narrow' | 'wide';
  /** The battle goes on mirrored on both sides of its film, or the film alone fills the screen. */
  readonly battle: 'alone' | 'mirrored';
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

/** Up to this many times its height, a window shows the film of 16:9 alone, cut above and below. The bars of a browser make a window
    Flatter than its screen: on a screen of 16:9 it is about 2.2 times as wide as high, on one of 21:9 about 2.8, on 32:9 over 3.5. */
const ALONE = 3;

/** What each form of the bar needs so that all its words are whole. */
const BARS = { broad: 1880, folded: 1000, middle: 1700, narrow: 1340, wide: 2000 } as const;
const WIDEST_FIRST = ['wide', 'broad', 'middle', 'narrow', 'folded'] as const;

/** On a wider screen the bar stands in its middle and has no more room than here. */
const MOST = BARS.broad;

const barOf = (across: number): FormOfMenu['bar'] =>
  WIDEST_FIRST.find((bar) => Math.min(across, MOST) >= BARS[bar]) ?? 'least';

const formOfMenu = (across: number, down: number): FormOfMenu => {
  const bar = barOf(across);
  const battle = across > ALONE * down ? 'mirrored' : 'alone';
  const small = across < DETAILS ? 'narrow' : 'flat';
  const room = across < WIDE ? 'narrow' : 'wide';
  if (down <= FLAT || across < CONSOLE) {
    return { bar, battle, form: small, room, space: 'narrow' };
  }
  return { bar, battle, form: 'wide', room, space: across < WIDE || down < HIGH ? 'compact' : 'large' };
};

export { CONSOLE, FLAT, formOfMenu };
