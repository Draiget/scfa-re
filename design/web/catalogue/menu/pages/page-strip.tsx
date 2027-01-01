// A page of the menu under the strip of the pages that share its section. A screen held sideways is too low for the strip.
import type { JSX, VNode } from 'preact';
import { useLayoutEffect, useRef } from 'preact/hooks';
import { besides, nameOf, sectionOf } from '#catalogue/menu/ways.ts';
import { Tabs } from '#parts/components/navigation/tabs/tabs.tsx';
import styles from './pages.module.css';

interface Around {
  readonly children: VNode;
  readonly form: 'flat' | 'narrow' | 'wide';
  readonly onPage: (page: string) => void;
  readonly page: string;
}

const PageStrip = ({ children, form, onPage, page }: Around): JSX.Element => {
  const strip = useRef<HTMLDivElement>(null);
  const tabs = besides(page);
  useLayoutEffect(() => {
    strip.current?.querySelector('[aria-selected="true"]')?.scrollIntoView({ block: 'nearest', inline: 'center' });
  }, [page]);
  return (
    <div class={styles['frame']}>
      {form !== 'flat' && tabs.length > 0 && (
        <div class={styles['strip']} ref={strip}>
          <Tabs label={nameOf(sectionOf(page))} onChoose={onPage} tabs={tabs} value={page} />
        </div>
      )}
      <div class={styles['page']}>{children}</div>
    </div>
  );
};

export { PageStrip };
