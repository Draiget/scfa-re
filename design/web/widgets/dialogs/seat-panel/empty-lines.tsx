// What can be done with an open place. It is taken, filled or shut, or somebody is moved to it. A guest takes it, and nothing
// Else stands here for him.
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { MoveHereLine } from './move-here-line.tsx';
import type { OtherSeat } from './player-to-move.tsx';
import type { Parts } from './order.ts';
import styles from './seat-panel.module.css';

interface OpenProperties {
  readonly onCloseMex: () => void;
  readonly onClosePlace: () => void;
  readonly onMoreAi: () => void;
  readonly onMoveHere: (place: number) => void;
  readonly onTake: () => void;
  readonly others: readonly OtherSeat[];
  readonly still: boolean;
}

const openParts = (given: OpenProperties): Parts => {
  const { onCloseMex, onClosePlace, onMoreAi, onMoveHere, onTake, others, still } = given;
  return [
    <div class={styles['actions']} data-nearest key="take">
      <Button label={texts['places/take']} lit onActivate={onTake} size="small" />
      {!still && <Button label={texts['actions/add-ai']} onActivate={onMoreAi} size="small" />}
    </div>,
    !still && (
      <div class={styles['actions']} key="shut">
        <Button label={texts['places/close']} onActivate={onClosePlace} size="small" />
        <Button label={texts['places/close-mex']} onActivate={onCloseMex} size="small" />
      </div>
    ),
    !still && others.length > 0 && (
      <div class={styles['section']} key="move">
        <MoveHereLine onMove={onMoveHere} others={others} />
      </div>
    ),
  ];
};

export { openParts };
