// MenuPage: where the blocks of the main menu stand on a screen of each form. Whoever places it gives the blocks.
import type { JSX, RefObject, VNode } from 'preact';
import { useEffect, useRef } from 'preact/hooks';
import { first } from '#generated/screens/scenes/menu-page.ts';
import type { MenuPageProperties } from '#generated/screens/scenes/menu-page.ts';
import { MenuReturn } from './menu-return.tsx';
import styles from './menu-page.module.css';

interface Blocks extends MenuPageProperties {
  /** What is known of the chosen one of a list. */
  readonly aside?: VNode | undefined;
  readonly bar: VNode;
  /** The battle. */
  readonly behind: VNode;
  readonly foot: VNode;
  /** The ways to play, or in their place what is opened. */
  readonly main: VNode;
}

/** The keys go to the first control of what is shown now, where the one that had them went away. Where nothing can be
 * pressed they go to its place, so that the next key goes on from there. */
const useKeys = (shows: NonNullable<Blocks['shows']>, watching: boolean): RefObject<HTMLDivElement | null> => {
  const place = useRef<HTMLDivElement>(null);
  useEffect(
    () => (): void => {
      if (document.activeElement === document.body) {
        const { current: holder } = place;
        // Under a strip of pages the keys are on the page that it lights.
        (
          holder?.querySelector<HTMLElement>('[aria-selected="true"]') ??
          holder?.querySelector('button') ??
          holder
        )?.focus();
      }
    },
    [shows, watching],
  );
  return place;
};

const MenuPage = (given: Blocks): JSX.Element => {
  const { aside, bar, behind, foot, form = first.form, main } = given;
  const { onReturn, shows = first.shows, watching = first.watching } = given;
  const place = useKeys(shows, watching);
  return (
    <main class={styles['frame']} data-form={form} data-shows={shows} data-watching={watching || undefined}>
      <div aria-hidden="true" class={styles['behind']}>
        {behind}
      </div>
      <div class={styles['bar']} inert={watching}>
        {bar}
      </div>
      <div class={styles['body']} inert={watching}>
        <div class={shows === 'console' ? styles['console'] : styles['main']} ref={place} tabIndex={-1}>
          {main}
        </div>
        {shows === 'list' && <div class={styles['aside']}>{aside}</div>}
      </div>
      {form === 'wide' && (
        <div class={styles['foot']} inert={watching}>
          {foot}
        </div>
      )}
      {watching && <MenuReturn onReturn={onReturn} />}
    </main>
  );
};

export { MenuPage };
