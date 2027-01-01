// The space bar, held to take hold of the picture. Where it writes it stays theirs, and where somebody came by the Tab key, too:
// There it presses. Who has clicked at something before means the picture.
import { endOf } from './ends.ts';
import type { End } from './ends.ts';

interface Space {
  readonly hold: (isHeld: boolean) => void;
  /** The keyboard has gone from this page, which then hears no more of the key: to another page, or to another window. */
  readonly leave: () => void;
}

interface Key {
  readonly key: string;
  readonly preventDefault: () => void;
  readonly repeat: boolean;
  readonly target: EventTarget | null;
  readonly type: string;
}

const SPACE = ' ';
const TAB = 'Tab';
const WRITTEN = 'input:not([type="range"], [type="checkbox"], [type="radio"]), textarea, select, [contenteditable]';
const REACHED = ':focus-visible:not(body)';

const isOn = (target: EventTarget | null, what: string): boolean => target instanceof Element && target.matches(what);

type Hear = (key: Key) => void;

const watchKey = (name: 'keydown' | 'keyup', hear: Hear): End => {
  addEventListener(name, hear, { capture: true });
  return (): void => {
    removeEventListener(name, hear, { capture: true });
  };
};

const watchPointer = (hear: () => void): End => {
  addEventListener('pointerdown', hear, { capture: true });
  return (): void => {
    removeEventListener('pointerdown', hear, { capture: true });
  };
};

/** Until the returned function is called. */
const watchSpace = ({ hold, leave }: Space): End => {
  let isPointed = false;
  const press = (key: Key): void => {
    isPointed &&= key.key !== TAB;
    if (key.key !== SPACE || isOn(key.target, WRITTEN) || (!isPointed && isOn(key.target, REACHED))) {
      return;
    }
    key.preventDefault();
    if (!key.repeat) {
      hold(key.type === 'keydown');
    }
  };
  addEventListener('blur', leave);
  return endOf([
    watchKey('keydown', press),
    watchKey('keyup', press),
    watchPointer(() => {
      isPointed = true;
    }),
    (): void => {
      removeEventListener('blur', leave);
    },
  ]);
};

export { watchSpace };
