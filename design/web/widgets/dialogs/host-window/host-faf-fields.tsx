// HostFafFields: on FAF the game, who sees it, the rating and the refusal, each in its row.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Segments } from '#parts/components/selection/segments/segments.tsx';
import { HostRatingFields } from './host-rating-fields.tsx';
import { HostRefuseCell } from './host-refuse-cell.tsx';
import { HostRow } from './host-row.tsx';

interface Segment {
  readonly label: string;
  readonly value: string;
}

interface Around {
  /** Players outside the rating range are refused. */
  readonly enforce: boolean;
  /** The game that runs, by its value. */
  readonly gameValue: string;
  /** The games to choose between. */
  readonly gameValues: readonly Segment[];
  /** Called when the tick is pressed, so whoever placed the window turns it. */
  readonly onEnforce: () => void;
  /** Called with the game that was chosen, so whoever placed the window sets it. */
  readonly onGame: (value: string) => void;
  /** Called with the new words on each keystroke. */
  readonly onRatingFrom?: ((text: string) => void) | undefined;
  readonly onRatingTo?: ((text: string) => void) | undefined;
  /** Called with who sees the room that was chosen, so whoever placed the window sets it. */
  readonly onWho: (value: string) => void;
  /** The rating asked for, from, as written. */
  readonly ratingFrom: string;
  /** The rating asked for, to, as written. */
  readonly ratingTo: string;
  /** Who sees the room, by its value. */
  readonly whoValue: string;
  /** Who can see the room. */
  readonly whoValues: readonly Segment[];
}

const HostFafFields = ({
  enforce,
  gameValue,
  gameValues,
  onEnforce,
  onGame,
  onRatingFrom,
  onRatingTo,
  onWho,
  ratingFrom,
  ratingTo,
  whoValue,
  whoValues,
}: Around): JSX.Element => (
  <>
    <HostRow label={texts['menu-games/game']}>
      <Segments label={texts['menu-games/game']} onChoose={onGame} value={gameValue} values={gameValues} />
    </HostRow>
    <HostRow label={texts['menu-games/who-sees-it']}>
      <Segments label={texts['menu-games/who-sees-it']} onChoose={onWho} value={whoValue} values={whoValues} />
    </HostRow>
    <HostRow label={texts['players/rating']}>
      <HostRatingFields
        onRatingFrom={onRatingFrom}
        onRatingTo={onRatingTo}
        ratingFrom={ratingFrom}
        ratingTo={ratingTo}
      />
    </HostRow>
    <HostRow>
      <HostRefuseCell enforce={enforce} onEnforce={onEnforce} />
    </HostRow>
  </>
);

export { HostFafFields };
