// DressPicker: the look of the menu, by the signs of the factions. One sign stands in the foot line; over the page each sign has its name.
import type { JSX } from 'preact';
import { first } from '#generated/components/selection/dress-picker.ts';
import type { DressPickerProperties } from '#generated/components/selection/dress-picker.ts';
import { texts } from '#generated/foundations/values.ts';
import { Tick } from '#parts/components/selection/tick/tick.tsx';
import { DressOption } from './dress-option.tsx';
import type { Faction } from './dress-option.tsx';
import styles from './dress-picker.module.css';

type Around = Omit<DressPickerProperties, 'onDress'> & {
  /** Called with the faction whose look was chosen, so whoever placed the picker dresses the menu in it. */
  readonly onDress: (faction: Faction) => void;
};

const FACTIONS: readonly Faction[] = ['uef', 'aeon', 'cybran', 'seraphim'];

const DressPicker = ({ dress, kind = first.kind, onDress, onOwn, own = first.own }: Around): JSX.Element => (
  <fieldset aria-label={texts['menu/look-of-menu']} class={styles['frame']} data-kind={kind}>
    <div class={styles['options']}>
      {FACTIONS.map((faction) => (
        <DressOption chosen={faction === dress} faction={faction} key={faction} kind={kind} onChoose={onDress} />
      ))}
    </div>
    {kind === 'grid' && (
      <span class={styles['own']}>
        <Tick label={texts['menu-games/look-in-room']} on={own} onToggle={onOwn} />
        <span class={styles['own-words']} title={texts['menu-games/look-in-room']}>
          {texts['menu-games/look-in-room']}
        </span>
      </span>
    )}
  </fieldset>
);

export { DressPicker };
