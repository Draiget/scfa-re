// Does the steps of a case of input as a player does them. The browser itself is told, so that what it makes of a mouse, a
// Finger or a key is tested too: a focus, a click, the end of a press.
import { cdp } from 'vitest/browser';
import { middleOf } from './middle.ts';
import type { Point } from './middle.ts';

type By = 'finger' | 'keyboard' | 'mouse' | 'wheel';

/** Does a step at the control that is meant, inside the part that holds it. */
type Does = (part: HTMLElement, control: HTMLElement) => Promise<void>;

/** Farther than the reach of any part. */
const AWAY = 200;
const TURN = 120;
const CORNER: Point = { x: 0, y: 0 };

/** The place in the whole window, as the test runs in a frame of it. */
const inWindow = ({ x, y }: Point): Point => {
  const frame = globalThis.frameElement?.getBoundingClientRect() ?? new DOMRect();
  const scale = frame.width === 0 ? 1 : frame.width / globalThis.innerWidth;
  return { x: frame.x + x * scale, y: frame.y + y * scale };
};

const onControl = (control: HTMLElement): Point => inWindow(middleOf(control));

const besideControl = (control: HTMLElement): Point => {
  const { x, y } = onControl(control);
  return { x: x + AWAY, y: y + AWAY };
};

const mouse = async (
  type: 'mouseMoved' | 'mousePressed' | 'mouseReleased',
  at: Point,
  buttons: 0 | 1,
): Promise<void> => {
  await cdp().send('Input.dispatchMouseEvent', { button: 'left', buttons, clickCount: 1, type, ...at });
};

const finger = async (
  type: 'touchCancel' | 'touchEnd' | 'touchMove' | 'touchStart',
  touches: readonly Point[],
): Promise<void> => {
  await cdp().send('Input.dispatchTouchEvent', { touchPoints: [...touches], type });
};

const KEYS = {
  enter: { code: 'Enter', key: 'Enter', text: '\r', windowsVirtualKeyCode: 13 },
  space: { code: 'Space', key: ' ', text: ' ', windowsVirtualKeyCode: 32 },
  tab: { code: 'Tab', key: 'Tab', text: '', windowsVirtualKeyCode: 9 },
} as const;

const down =
  (name: keyof typeof KEYS, autoRepeat = false): Does =>
  async (): Promise<void> => {
    await cdp().send('Input.dispatchKeyEvent', { ...KEYS[name], autoRepeat, type: 'keyDown' });
  };

const released = ({ code, key, windowsVirtualKeyCode }: (typeof KEYS)[keyof typeof KEYS]) =>
  ({ code, key, type: 'keyUp', windowsVirtualKeyCode }) as const;

const up =
  (name: keyof typeof KEYS): Does =>
  async (): Promise<void> => {
    await cdp().send('Input.dispatchKeyEvent', released(KEYS[name]));
  };

/** By the Tab key from the element around the part: a browser marks a focus only for who came to it by a key. Tab is
 * pressed again while the control that is meant stands behind another one, as a player tabs through the part. */
const focus: Does = async (part, control) => {
  const around = part.parentElement ?? document.body;
  around.tabIndex = -1;
  around.focus();
  const reachable = part.querySelectorAll('button, input, select, textarea, a[href], [tabindex]').length;
  const tabUntilMeant = async (left: number): Promise<void> => {
    if (left === 0 || document.activeElement === control) {
      return;
    }
    await down('tab')(part, control);
    await up('tab')(part, control);
    await tabUntilMeant(left - 1);
  };
  await tabUntilMeant(reachable + 1);
  if (document.activeElement !== control && !control.matches(':disabled')) {
    throw new Error('the Tab key did not reach the control that was meant');
  }
};

const blur: Does = async (_part, control) => {
  await Promise.resolve();
  control.blur();
};

/** What each step of schema/part/input.schema.json does. */
const STEPS: Readonly<Record<By, ReadonlyMap<string, Does>>> = {
  finger: new Map<string, Does>([
    [
      'press',
      async (_part, control): Promise<void> => {
        await finger('touchStart', [onControl(control)]);
      },
    ],
    [
      'move-away',
      async (_part, control): Promise<void> => {
        await finger('touchMove', [besideControl(control)]);
      },
    ],
    [
      'release',
      async (): Promise<void> => {
        await finger('touchEnd', []);
      },
    ],
    [
      'release-beside',
      async (): Promise<void> => {
        await finger('touchEnd', []);
      },
    ],
  ]),
  keyboard: new Map<string, Does>([
    ['focus', focus],
    ['move-focus-away', blur],
    ['press-enter', down('enter')],
    ['repeat-enter', down('enter', true)],
    ['release-enter', up('enter')],
    ['press-space', down('space')],
    ['release-space', up('space')],
  ]),
  mouse: new Map<string, Does>([
    [
      'move-to',
      async (_part, control): Promise<void> => {
        await mouse('mouseMoved', onControl(control), 0);
      },
    ],
    [
      'press',
      async (_part, control): Promise<void> => {
        await mouse('mouseMoved', onControl(control), 0);
        await mouse('mousePressed', onControl(control), 1);
      },
    ],
    [
      'move-away',
      async (_part, control): Promise<void> => {
        await mouse('mouseMoved', besideControl(control), 1);
      },
    ],
    [
      'release',
      async (_part, control): Promise<void> => {
        await mouse('mouseReleased', onControl(control), 0);
      },
    ],
    [
      'release-beside',
      async (_part, control): Promise<void> => {
        await mouse('mouseReleased', besideControl(control), 0);
      },
    ],
  ]),
  wheel: new Map<string, Does>([
    [
      'turn-wheel',
      async (_part, control): Promise<void> => {
        await cdp().send('Input.dispatchMouseEvent', {
          deltaX: 0,
          deltaY: TURN,
          type: 'mouseWheel',
          ...onControl(control),
        });
      },
    ],
  ]),
};

/** Whoever has moved away lets go beside the part. */
const placed = (steps: readonly string[]): readonly string[] =>
  steps.map((step, index) => (step === 'release' && steps[index - 1] === 'move-away' ? 'release-beside' : step));

interface Steps {
  readonly by: By;
  readonly control?: HTMLElement;
  readonly part: HTMLElement;
  readonly steps: readonly string[];
}

const doSteps = async ({ by, part, control = part, steps }: Steps): Promise<void> => {
  const [step, ...rest] = placed(steps);
  if (step === undefined) {
    return;
  }
  const does = STEPS[by].get(step);
  if (does === undefined) {
    throw new Error(`nobody knows how to do the step "${step}" by ${by}`);
  }
  await does(part, control);
  await doSteps({ by, control, part, steps: rest });
};

/** Lets go of whatever a test still holds, so that the next one begins with nobody touching the page. */
const letGoOfAll = async (): Promise<void> => {
  await mouse('mouseReleased', CORNER, 0);
  // The browser lets only a finger go that is down.
  await finger('touchStart', [CORNER]);
  await finger('touchCancel', []);
  await Promise.all(Object.values(KEYS).map(async (key) => await cdp().send('Input.dispatchKeyEvent', released(key))));
};

export { doSteps, inWindow, letGoOfAll };
