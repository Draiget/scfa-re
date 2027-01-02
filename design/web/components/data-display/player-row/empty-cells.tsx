// What stands in the line of a place that nobody has: the line is one button, and the host's own two lie over it.
import { texts } from '#generated/foundations/values.ts';
import { first } from '#generated/components/data-display/player-row.ts';
import type { PlayerRowProperties } from '#generated/components/data-display/player-row.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { PlaceDiamond } from '#parts/components/data-display/place-diamond/place-diamond.tsx';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import type { Cells } from '#parts/primitives/grids/player-columns/player-columns.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { AddAi } from './add-ai.tsx';
import styles from './player-row.module.css';

const emptyCells = (given: PlayerRowProperties): Cells => {
  const { kind, onAddAi, onClose, place, still = first.still } = given;
  const isOpen = kind === 'open';
  const isHosts = isOpen && !still;
  const says = isOpen ? texts['players/open'] : texts['players/closed'];
  const does = isOpen ? texts['players/take'] : texts['players/open-again'];
  const isStill = still && !isOpen;
  return {
    name: (
      <Pressable
        class={styles['take']}
        label={`${filled(texts['players/place'], { place })}: ${does}`}
        onActivate={isOpen ? given.onTake : given.onOpen}
        still={isStill}
      >
        <span class={styles['words']}>
          <span class={styles['state']}>{says}</span>
          {!isStill && <span class={styles['hint']}>{does}</span>}
        </span>
      </Pressable>
    ),
    place: <PlaceDiamond kind={kind} place={place} />,
    remove: isHosts && (
      <Button
        kind="quiet"
        label={texts['players/close']}
        onActivate={onClose}
        sign="remove"
        size="small"
        words="spoken"
      />
    ),
    team: isHosts && <AddAi onAddAi={onAddAi} />,
  };
};

export { emptyCells };
