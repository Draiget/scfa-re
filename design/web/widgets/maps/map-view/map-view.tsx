// MapView: the map that comes nearer inside its square, by wheel, fingers, mouse and keys. Whoever places it draws the part
// Of the map that is seen; this part knows only which part that is.
import { h } from 'preact';
import type { JSX } from 'preact';
import { useCallback, useLayoutEffect, useMemo, useRef, useState } from 'preact/hooks';
import type { MapViewProperties } from '#generated/widgets/maps/map-view.ts';
import { glideOf } from './glide.ts';
import { handOf } from './hand.ts';
import { afterKey } from './keys-of-map.ts';
import styles from './map-view.module.css';
import { WHOLE } from './part-of-map.ts';
import type { View } from './part-of-map.ts';

/** What of the map is seen, and how the whole of it is asked for. */
interface Seen {
  readonly onWhole: () => void;
  readonly view: View;
  readonly zoomed: boolean;
}

interface Around extends MapViewProperties {
  readonly draw: (seen: Seen) => JSX.Element;
}

/** What of a pressed key is asked for. */
interface KeyPress {
  readonly altKey: boolean;
  readonly ctrlKey: boolean;
  readonly key: string;
  readonly metaKey: boolean;
  readonly preventDefault: () => void;
}

/** A double tap or a drag on the map marks no words of it. The style for it is not known to every browser of the list. */
const onSelectStart = (event: { readonly preventDefault: () => void }): void => {
  event.preventDefault();
};

const MapView = ({ draw, label }: Around): JSX.Element => {
  const frame = useRef<HTMLDivElement>(null);
  const [view, setView] = useState(WHOLE);
  const glide = useMemo(() => glideOf(() => frame.current, setView), []);
  const hand = useMemo(() => handOf(glide), [glide]);
  useLayoutEffect(() => glide.reset, [glide, label]);
  const onKeyDown = useCallback(
    (event: KeyPress): void => {
      const next = afterKey(event.key, glide.goal());
      // With Ctrl or Command the key is the browser's.
      if (next !== undefined && !event.ctrlKey && !event.metaKey && !event.altKey) {
        event.preventDefault();
        glide.go(next);
      }
    },
    [glide],
  );
  const onWhole = useCallback((): void => {
    glide.go(() => WHOLE);
    // The button goes, and the keys stay with the map.
    frame.current?.focus({ preventScroll: true });
  }, [glide]);
  const zoomed = view.scale > WHOLE.scale;
  return h(
    'div',
    {
      ...hand,
      'aria-label': label,
      class: zoomed ? `${styles['frame']} ${styles['zoomed']}` : styles['frame'],
      onKeyDown,
      onSelectStart,
      ref: frame,
      role: 'group',
      tabIndex: 0,
    },
    draw({ onWhole, view, zoomed }),
  );
};

export { MapView };
export type { Seen };
