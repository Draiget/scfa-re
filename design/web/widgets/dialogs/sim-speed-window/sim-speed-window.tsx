// SimSpeedWindow: how fast a computer computes the game.
import type { JSX } from 'preact';
import { first } from '#generated/widgets/dialogs/sim-speed-window.ts';
import type { SimSpeedWindowProperties } from '#generated/widgets/dialogs/sim-speed-window.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { SimCard } from './sim-card.tsx';
import styles from './sim-speed-window.module.css';

const SimSpeedWindow = (given: SimSpeedWindowProperties): JSX.Element => {
  const { cpu, measuring = first.measuring, mine = first.mine, name, onClose, onMeasure } = given;
  return (
    <Window kind="beside" onClose={onClose} title={filled(texts['speeds/sim-title'], { name })}>
      <SimCard
        falls={given.falls}
        measuring={measuring}
        slowest={given.slowest}
        slowestName={given.slowestName}
        slowestSpeed={given.slowestSpeed}
        speed={given.speed}
        step={given.step}
        tests={given.tests}
        usual={given.usual}
      />
      <p class={styles['note']}>{filled(texts['speeds/cpu-note'], { cpu })}</p>
      {mine && (
        <div class={styles['actions']}>
          <Button
            disabled={measuring}
            label={texts['speeds/measure-again']}
            onActivate={onMeasure}
            sign="again"
            size="small"
          />
        </div>
      )}
    </Window>
  );
};

export { SimSpeedWindow };
