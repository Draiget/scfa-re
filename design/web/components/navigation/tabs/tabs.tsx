// Tabs: the pages of a screen side by side, the page that is shown lit.
import type { JSX } from 'preact';
import type { TabsProperties } from '#generated/components/navigation/tabs.ts';
import { Tab } from './tab.tsx';
import styles from './tabs.module.css';

interface Page {
  readonly label: string;
  readonly value: string;
}

type Around = Omit<TabsProperties, 'onChoose'> & {
  /** Called with the page that was chosen, so whoever placed it shows that page. */
  readonly onChoose: (value: string) => void;
  readonly tabs: readonly Page[];
  readonly value: string;
};

const Tabs = ({ label, onChoose, tabs, value }: Around): JSX.Element => (
  <div aria-label={label} class={styles['frame']} role="tablist">
    {tabs.map((page) => (
      <Tab chosen={page.value === value} key={page.value} label={page.label} onChoose={onChoose} value={page.value} />
    ))}
  </div>
);

export { Tabs };
