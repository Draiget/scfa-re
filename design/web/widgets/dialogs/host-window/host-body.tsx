// HostBody: the form and the map side by side, the body of the window that opens a room.
import type { JSX, VNode } from 'preact';
import { HostForm } from './host-form.tsx';
import { HostMap } from './host-map.tsx';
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
  /** The picture of the map. Without it its place stands empty. */
  readonly map?: VNode | undefined;
  /** The side of the map, in kilometres. */
  readonly mapKm: number;
  /** The name of the map. */
  readonly mapName: string;
  /** How many places the map has. */
  readonly mapPlaces: number;
  /** Called with the new words on each keystroke. */
  readonly onCode?: ((text: string) => void) | undefined;
  /** Called when the tick is pressed, so whoever placed the window turns it. */
  readonly onEnforce: () => void;
  /** Called with the game that was chosen, so whoever placed the window sets it. */
  readonly onGame: (value: string) => void;
  readonly onGameTitle?: ((text: string) => void) | undefined;
  /** Called when the change of the map is pressed, so whoever placed the window changes it. */
  readonly onMap: () => void;
  readonly onPassword?: ((text: string) => void) | undefined;
  /** Called with the number of places that was chosen, so whoever placed the window sets it. */
  readonly onPlayers: (value: string) => void;
  readonly onRatingFrom?: ((text: string) => void) | undefined;
  readonly onRatingTo?: ((text: string) => void) | undefined;
  /** Called with the region that was chosen, so whoever placed the window sets it. */
  readonly onRegion: (value: string) => void;
  /** Called with the place that was chosen, so whoever placed the window sets it. */
  readonly onWhere: (value: string) => void;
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
  /** How much room the window has. */
  readonly room: 'narrow' | 'wide';
  /** What the chosen place means, in one sentence. */
  readonly whereNote: string;
  /** Where the room runs, by its value. */
  readonly whereValue: string;
  /** The places to choose between. */
  readonly whereValues: readonly Segment[];
  /** Who sees the room, by its value. */
  readonly whoValue: string;
  /** Who can see the room. */
  readonly whoValues: readonly Segment[];
}

const HostBody = ({
  code,
  enforce,
  faf,
  gameTitle,
  gameValue,
  gameValues,
  map,
  mapKm,
  mapName,
  mapPlaces,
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
  onWhere,
  onWho,
  password,
  playersValue,
  playersValues,
  ratingFrom,
  ratingTo,
  regionValue,
  regionValues,
  room,
  whereNote,
  whereValue,
  whereValues,
  whoValue,
  whoValues,
}: Around): JSX.Element => (
  <div class={styles['body']} data-room={room}>
    <HostForm
      code={code}
      enforce={enforce}
      faf={faf}
      gameTitle={gameTitle}
      gameValue={gameValue}
      gameValues={gameValues}
      onCode={onCode}
      onEnforce={onEnforce}
      onGame={onGame}
      onGameTitle={onGameTitle}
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
      whereNote={whereNote}
      whereValue={whereValue}
      whereValues={whereValues}
      whoValue={whoValue}
      whoValues={whoValues}
    />
    <HostMap map={map} mapKm={mapKm} mapName={mapName} mapPlaces={mapPlaces} onMap={onMap} />
  </div>
);

export { HostBody };
