// HostFields: the title and the password stand always; then the rows of FAF or of the plain way in.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Field } from '#parts/components/input/field/field.tsx';
import { HostFafFields } from './host-faf-fields.tsx';
import { HostPlainFields } from './host-plain-fields.tsx';
import { HostRow } from './host-row.tsx';
import styles from './host-window.module.css';

interface Segment {
  readonly label: string;
  readonly value: string;
}

interface Around {
  /** The join code as written. */
  readonly code: string;
  /** Players outside the rating range are refused. */
  readonly enforce: boolean;
  /** The room runs on FAF. */
  readonly faf: boolean;
  /** The title of the game as written. */
  readonly gameTitle: string;
  /** The game that runs, by its value. */
  readonly gameValue: string;
  /** The games to choose between. */
  readonly gameValues: readonly Segment[];
  /** Called with the new words on each keystroke. */
  readonly onCode?: ((text: string) => void) | undefined;
  /** Called when the tick is pressed, so whoever placed the window turns it. */
  readonly onEnforce: () => void;
  /** Called with the game that was chosen, so whoever placed the window sets it. */
  readonly onGame: (value: string) => void;
  readonly onGameTitle?: ((text: string) => void) | undefined;
  readonly onPassword?: ((text: string) => void) | undefined;
  /** Called with the number of places that was chosen, so whoever placed the window sets it. */
  readonly onPlayers: (value: string) => void;
  readonly onRatingFrom?: ((text: string) => void) | undefined;
  readonly onRatingTo?: ((text: string) => void) | undefined;
  /** Called with the region that was chosen, so whoever placed the window sets it. */
  readonly onRegion: (value: string) => void;
  /** Called with who sees the room that was chosen, so whoever placed the window sets it. */
  readonly onWho: (value: string) => void;
  /** The password as written. Empty: anyone can join. */
  readonly password: string;
  /** The number of places, by its value. */
  readonly playersValue: string;
  /** The numbers to choose between. */
  readonly playersValues: readonly Segment[];
  /** The rating asked for, from, as written. */
  readonly ratingFrom: string;
  /** The rating asked for, to, as written. */
  readonly ratingTo: string;
  /** The region, by its value. */
  readonly regionValue: string;
  /** The regions to choose between. */
  readonly regionValues: readonly Segment[];
  /** Who sees the room, by its value. */
  readonly whoValue: string;
  /** Who can see the room. */
  readonly whoValues: readonly Segment[];
}

const HostFields = ({
  code,
  enforce,
  faf,
  gameTitle,
  gameValue,
  gameValues,
  onCode,
  onEnforce,
  onGame,
  onGameTitle,
  onPassword,
  onPlayers,
  onRatingFrom,
  onRatingTo,
  onRegion,
  onWho,
  password,
  playersValue,
  playersValues,
  ratingFrom,
  ratingTo,
  regionValue,
  regionValues,
  whoValue,
  whoValues,
}: Around): JSX.Element => (
  <section class={styles['fields']}>
    <HostRow label={texts['menu-games/game-title']}>
      <Field
        hint={texts['menu-games/game-title-hint']}
        label={texts['menu-games/game-title']}
        onChange={onGameTitle}
        value={gameTitle}
      />
    </HostRow>
    <HostRow label={texts['games/password']}>
      <Field
        hint={texts['menu-games/password-hint']}
        label={texts['games/password']}
        onChange={onPassword}
        value={password}
      />
    </HostRow>
    {faf ? (
      <HostFafFields
        enforce={enforce}
        gameValue={gameValue}
        gameValues={gameValues}
        onEnforce={onEnforce}
        onGame={onGame}
        onRatingFrom={onRatingFrom}
        onRatingTo={onRatingTo}
        onWho={onWho}
        ratingFrom={ratingFrom}
        ratingTo={ratingTo}
        whoValue={whoValue}
        whoValues={whoValues}
      />
    ) : (
      <HostPlainFields
        code={code}
        onCode={onCode}
        onPlayers={onPlayers}
        onRegion={onRegion}
        playersValue={playersValue}
        playersValues={playersValues}
        regionValue={regionValue}
        regionValues={regionValues}
      />
    )}
  </section>
);

export { HostFields };
