// The exact way to the inches of the viewer's screen: a card that everybody has lies on it, and its drawing is made as large.
import type { JSX } from 'preact';
import { useCallback, useLayoutEffect, useRef, useState } from 'preact/hooks';
import { cardWidthOn, diagonalByCard } from '#preview/screen/real-size/reckoned/sizes.ts';
import type { OwnScreenWithInches } from '#preview/screen/real-size/viewer/use-own-screen.ts';
import { DrawnCard } from './drawn-card.tsx';

interface CardDialogProperties {
  readonly onClose: () => void;
  readonly onInches: (inches: number) => void;
  readonly own: OwnScreenWithInches;
}

/** How wide the card can be drawn: a large television from near, and a fine phone. */
const LEAST = 80;
const MOST = 720;
const STEP = 0.5;
/** Where nobody told the inches: as browsers count, 96 page pixels for an inch. */
const USUAL = 323.5;
const TENTH = 10;

const WORDS = {
  cancel: 'Cancel',
  card: 'Width of the card',
  head: 'Measure with a card',
  says: 'Hold a bank card against the screen and drag until the drawn one is as large. Every card has the same size.',
  take: 'Use it',
} as const;

const CardDialog = ({ onClose, onInches, own: { inches, size } }: CardDialogProperties): JSX.Element => {
  const box = useRef<HTMLDialogElement>(null);
  const [wide, setWide] = useState(() =>
    inches === undefined ? USUAL : Math.min(MOST, Math.max(LEAST, cardWidthOn(size, inches))),
  );
  const found = Math.round(diagonalByCard(size, wide) * TENTH) / TENTH;
  const drag = useCallback(({ currentTarget }: { readonly currentTarget: { readonly value: string } }): void => {
    setWide(Number(currentTarget.value));
  }, []);
  const take = useCallback((): void => {
    onInches(found);
    onClose();
  }, [found, onClose, onInches]);
  useLayoutEffect(() => {
    box.current?.showModal();
  }, []);
  return (
    <dialog aria-label={WORDS.head} class="preview-dialog" onClose={onClose} ref={box}>
      <h2>{WORDS.head}</h2>
      <p>{WORDS.says}</p>
      <div class="preview-card-place">
        <DrawnCard wide={wide} />
      </div>
      <input
        aria-label={WORDS.card}
        aria-valuetext={`${String(found)} inches`}
        class="preview-drag"
        max={MOST}
        min={LEAST}
        onInput={drag}
        step={STEP}
        type="range"
        value={wide}
      />
      <div class="preview-dialog-foot">
        <output>{`Your screen: ${found.toFixed(1)} inches`}</output>
        <button class="preview-quiet" onClick={onClose} type="button">
          {WORDS.cancel}
        </button>
        <button class="preview-quiet" onClick={take} type="button">
          {WORDS.take}
        </button>
      </div>
    </dialog>
  );
};

export { CardDialog };
