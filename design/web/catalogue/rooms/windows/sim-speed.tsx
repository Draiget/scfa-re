// The sim speed panel of this player over the demo room: measuring this computer goes through its steps.
import type { JSX } from 'preact';
import { useCallback, useEffect, useState } from 'preact/hooks';
import type { Seat } from '#catalogue/rooms/roster-seats.ts';
import { SimSpeedWindow } from '#parts/widgets/dialogs/sim-speed-window/sim-speed-window.tsx';
import { KNOWN } from './player-facts.ts';

/** How long, in the demo, one step of the measuring takes. */
const STEP_MS = 700;
/** The steps of the measuring, from the first to the last. */
const STEPS = 5;
/** The first step of the measuring. */
const FIRST_STEP = 1;
/** The recorded games the number is reckoned from. */
const TESTS = 12;
/** No recorded game of this kind is known to fall behind. */
const FALLS = 0;

interface SimSpeedDemoProps {
  readonly onClose: () => void;
  readonly seat: Seat;
  readonly seats: readonly Seat[];
}

/** How fast a place usually is, as the room knows it: the smaller, the slower. */
const usualOf = (seat: Seat): number => KNOWN[seat.name ?? '']?.usual ?? 0;

/** The slowest player of the room: the game runs as fast as he does. */
const slowestOf = (seats: readonly Seat[]): Seat | undefined => {
  const taken = seats.filter(({ kind }) => kind === 'taken');
  const least = Math.min(...taken.map((seat) => usualOf(seat)));
  return taken.find((seat) => usualOf(seat) === least);
};

const SimSpeedDemo = ({ onClose, seat, seats }: SimSpeedDemoProps): JSX.Element => {
  const [measuring, setMeasuring] = useState(false);
  const [step, setStep] = useState(FIRST_STEP);
  const measure = useCallback((): void => {
    setStep(FIRST_STEP);
    setMeasuring(true);
  }, []);
  useEffect(() => {
    const timer = globalThis.setTimeout((): void => {
      if (measuring) {
        if (step >= STEPS) {
          setMeasuring(false);
        } else {
          setStep(step + 1);
        }
      }
    }, STEP_MS);
    return (): void => {
      globalThis.clearTimeout(timer);
    };
  }, [measuring, step]);
  const known = KNOWN[seat.name ?? ''];
  const slowestSeat = slowestOf(seats);
  const slowestKnown = slowestSeat === undefined ? undefined : KNOWN[slowestSeat.name ?? ''];
  return (
    <SimSpeedWindow
      cpu={known?.cpu ?? 0}
      falls={FALLS}
      measuring={measuring}
      mine={seat.holder === 'own'}
      name={seat.name ?? ''}
      onClose={onClose}
      onMeasure={measure}
      slowest={known?.slowest ?? 0}
      slowestName={slowestSeat?.name}
      slowestSpeed={slowestKnown?.speed}
      speed={known?.speed ?? seat.speed ?? 'unknown'}
      step={step}
      tests={TESTS}
      usual={known?.usual ?? 0}
    />
  );
};

export { SimSpeedDemo };
