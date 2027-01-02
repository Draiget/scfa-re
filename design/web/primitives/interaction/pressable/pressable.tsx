// Pressable: answers a mouse, a finger and the keys alike, and says its states to the sheet of the part that stands on it.
import { h } from 'preact';
import type { JSX, VNode } from 'preact';
import { useState } from 'preact/hooks';
import { first } from '#generated/primitives/interaction/pressable.ts';
import type { PressableProperties } from '#generated/primitives/interaction/pressable.ts';
import styles from './pressable.module.css';

type Piece = VNode | boolean | string | undefined;

/** Attributes for the frame. A style is refused here and taken away again below: how a part looks stands in its sheet alone. */
type Marks = Readonly<Record<string, boolean | string | undefined>> & { readonly style?: never };

interface Around extends PressableProperties {
  readonly children?: Piece | readonly Piece[];
  readonly class?: string | undefined;
  /** What the sheet of the part chooses by, and what else a screen reader needs, as attributes. */
  readonly marks?: Marks;
}

/** The marks without a style, for a caller that no type checked. */
const withoutStyle = (marks: Marks | undefined): Readonly<Record<string, boolean | string | undefined>> => {
  const clean: Record<string, boolean | string | undefined> = {};
  for (const [name, value] of Object.entries(marks ?? {})) {
    if (name !== 'style') {
      clean[name] = value;
    }
  }
  return clean;
};

/** What of a pressed key is asked for. */
interface KeyPress {
  readonly key: string;
  readonly preventDefault: () => void;
  readonly repeat: boolean;
}

const ENTER = 'Enter';

const Pressable = ({
  children,
  class: own = '',
  disabled = first.disabled,
  label,
  lit = first.lit,
  marks,
  onActivate,
  still = first.still,
  tip,
}: Around): JSX.Element => {
  // A browser calls a button active under the mouse and the space bar, but not under Enter.
  const [entered, setEntered] = useState(false);
  const letGo = (): void => {
    setEntered(false);
  };
  const clean = withoutStyle(marks);
  if (still) {
    return h('span', { ...clean, class: `${styles['frame'] ?? ''} ${own}`, 'data-still': true, title: tip }, children);
  }
  return h(
    'button',
    {
      ...clean,
      'aria-label': label,
      class: `${styles['frame'] ?? ''} ${own}`,
      'data-lit': lit || undefined,
      'data-pressed': entered || undefined,
      disabled,
      onBlur: letGo,
      onClick: onActivate,
      onKeyDown: (event: KeyPress): void => {
        if (event.key === ENTER) {
          setEntered(true);
          // Kept down, the key would press the button again and again.
          if (event.repeat) {
            event.preventDefault();
          }
        }
      },
      onKeyUp: ({ key }: KeyPress): void => {
        if (key === ENTER) {
          letGo();
        }
      },
      title: tip,
      type: 'button',
    },
    children,
  );
};

export { Pressable };
export type { Marks };
