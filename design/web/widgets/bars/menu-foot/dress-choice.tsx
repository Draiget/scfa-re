// DressChoice: the look of the menu, one button for each faction.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { DressButton } from './dress-button.tsx';
import type { Faction } from './dress-button.tsx';
import styles from './menu-foot.module.css';

interface Around {
  readonly dress: Faction;
  readonly onDress: (faction: Faction) => void;
}

const FACTIONS: readonly Faction[] = ['uef', 'aeon', 'cybran', 'seraphim'];

const DressChoice = ({ dress, onDress }: Around): JSX.Element => (
  <fieldset aria-label={texts['menu/look-of-menu']} class={styles['dress']}>
    {FACTIONS.map((faction) => (
      <DressButton chosen={faction === dress} faction={faction} key={faction} onChoose={onDress} />
    ))}
  </fieldset>
);

export { DressChoice };
