// MenuReturn: over the whole screen while the battle is watched alone. It has the keys, and any press brings the menu back.
import type { JSX } from 'preact';
import { useEffect, useRef } from 'preact/hooks';
import { texts } from '#generated/foundations/values.ts';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './menu-page.module.css';

interface Around {
  /** Called when it is pressed. */
  readonly onReturn: () => void;
}

const MenuReturn = ({ onReturn }: Around): JSX.Element => {
  const place = useRef<HTMLDivElement>(null);
  useEffect(() => {
    place.current?.querySelector('button')?.focus();
  }, []);
  return (
    <div class={styles['over']} ref={place}>
      <Pressable class={styles['return']} label={texts['menu/watch-return']} onActivate={onReturn}>
        <span class={styles['hint']}>{texts['menu/watch-return']}</span>
      </Pressable>
    </div>
  );
};

export { MenuReturn };
