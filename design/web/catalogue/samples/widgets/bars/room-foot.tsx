// The foot of the room: why the game cannot start yet, Ready, Launch and the reminder.
// The reminder here stands in for the look of the room, which whoever places the foot gives it while the own faction
// Is not chosen yet.
import { FactionSign } from '#parts/primitives/graphics/faction-sign/faction-sign.tsx';
import { filled, texts } from '#parts/foundations/tokens/tokens.ts';
import type { Sample } from '#catalogue/sample.ts';
import styles from '#catalogue/stage.module.css';

const sample: Sample = {
  given: {
    reminder: (
      <span class={styles['sign']}>
        <FactionSign faction={undefined} label={texts['factions/random']} />
      </span>
    ),
    why: filled(texts['room/waiting-for'], { name: texts['samples/player'] }),
  },
  layout: 'column',
  scenes: { 'Everybody is ready': { given: { ready: true, why: undefined } } },
};

export { sample };
