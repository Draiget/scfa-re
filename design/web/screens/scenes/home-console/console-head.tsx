// ConsoleHead: the sign of the faction, and the name of the game above its commander.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import type { HomeConsoleProperties } from '#generated/screens/scenes/home-console.ts';
import { filled } from '#parts/foundations/words/words.ts';
import { FactionSign } from '#parts/primitives/graphics/faction-sign/faction-sign.tsx';
import styles from './home-console.module.css';

const ConsoleHead = ({ faction, name }: Pick<HomeConsoleProperties, 'faction' | 'name'>): JSX.Element => {
  const game = texts['menu/game-name'];
  const commander = filled(texts['menu/commander'], {
    faction: texts[`factions/${faction}` as keyof typeof texts],
    name,
  });
  return (
    <header class={styles['head']}>
      <span class={styles['sign']}>
        <FactionSign faction={faction} />
      </span>
      <span class={styles['words']}>
        <span class={styles['game']} title={game}>
          {game}
        </span>
        <span class={styles['commander']} title={commander}>
          {commander}
        </span>
      </span>
    </header>
  );
};

export { ConsoleHead };
