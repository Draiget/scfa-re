// HostWindow: the window that opens a room, with only what must be known before it opens. All else is set in the room.
import type { JSX, VNode } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/widgets/dialogs/host-window.ts';
import type { HostWindowProperties } from '#generated/widgets/dialogs/host-window.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { HostBody } from './host-body.tsx';

interface Segment {
  readonly label: string;
  readonly value: string;
}

type Around = Omit<HostWindowProperties, 'onGame' | 'onPlayers' | 'onRegion' | 'onWhere' | 'onWho'> & {
  /** The join code as written. */
  readonly code: string;
  /** The title of the game as written. */
  readonly gameTitle: string;
  /** The game that runs, by its value, and the games to choose between. */
  readonly gameValue: string;
  readonly gameValues: readonly Segment[];
  /** The picture of the map. Without it its place stands empty. */
  readonly map?: VNode;
  /** Called with the new words of a field on each keystroke. */
  readonly onCode?: ((text: string) => void) | undefined;
  /** Called with the value that was chosen, so whoever placed the window sets it. */
  readonly onGame: (value: string) => void;
  readonly onGameTitle?: ((text: string) => void) | undefined;
  readonly onPassword?: ((text: string) => void) | undefined;
  readonly onPlayers: (value: string) => void;
  readonly onRatingFrom?: ((text: string) => void) | undefined;
  readonly onRatingTo?: ((text: string) => void) | undefined;
  readonly onRegion: (value: string) => void;
  readonly onWhere: (value: string) => void;
  readonly onWho: (value: string) => void;
  /** The password as written. Empty: anyone can join. */
  readonly password: string;
  /** The number of places, by its value, and the numbers to choose between. */
  readonly playersValue: string;
  readonly playersValues: readonly Segment[];
  /** The rating asked for, from and to, as written. */
  readonly ratingFrom: string;
  readonly ratingTo: string;
  /** The region, by its value, and the regions to choose between. */
  readonly regionValue: string;
  readonly regionValues: readonly Segment[];
  /** What the chosen place means, in one sentence. */
  readonly whereNote: string;
  /** Where the room runs, by its value, and the places to choose between. */
  readonly whereValue: string;
  readonly whereValues: readonly Segment[];
  /** Who sees the room, by its value, and who can see it. */
  readonly whoValue: string;
  readonly whoValues: readonly Segment[];
};

const HostWindow = (given: Around): JSX.Element => {
  const {
    code,
    enforce = first.enforce,
    faf = first.faf,
    gameTitle,
    gameValue,
    gameValues,
    leaving = first.leaving,
    map,
    mapKm,
    mapName,
    mapPlaces,
    onClose,
    onCode,
    onEnforce,
    onGame,
    onGameTitle,
    onMap,
    onPassword,
    onPlayers,
    onRatingFrom,
    onRatingTo,
    onRegion,
    onSubmit,
    onWhere,
    onWho,
    password,
    playersValue,
    playersValues,
    ratingFrom,
    ratingTo,
    regionValue,
    regionValues,
    room = first.room,
    whereNote,
    whereValue,
    whereValues,
    whoValue,
    whoValues,
  } = given;
  const isUnnamed = gameTitle.trim() === '';
  const foot = useMemo(
    () => <Button disabled={isUnnamed} kind="main" label={texts['menu-games/open-room']} onActivate={onSubmit} />,
    [isUnnamed, onSubmit],
  );
  return (
    <Window
      cancel={texts['menu-games/cancel']}
      foot={foot}
      kind="window"
      leaving={leaving}
      note={texts['menu-games/host-foot-note']}
      onClose={onClose}
      title={texts['menu-games/host-title']}
    >
      <HostBody
        code={code}
        enforce={enforce}
        faf={faf}
        gameTitle={gameTitle}
        gameValue={gameValue}
        gameValues={gameValues}
        map={map}
        mapKm={mapKm}
        mapName={mapName}
        mapPlaces={mapPlaces}
        onCode={onCode}
        onEnforce={onEnforce}
        onGame={onGame}
        onGameTitle={onGameTitle}
        onMap={onMap}
        onPassword={onPassword}
        onPlayers={onPlayers}
        onRatingFrom={onRatingFrom}
        onRatingTo={onRatingTo}
        onRegion={onRegion}
        onWhere={onWhere}
        onWho={onWho}
        password={password}
        playersValue={playersValue}
        playersValues={playersValues}
        ratingFrom={ratingFrom}
        ratingTo={ratingTo}
        regionValue={regionValue}
        regionValues={regionValues}
        room={room}
        whereNote={whereNote}
        whereValue={whereValue}
        whereValues={whereValues}
        whoValue={whoValue}
        whoValues={whoValues}
      />
    </Window>
  );
};

export { HostWindow };
