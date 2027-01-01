// Who sits where in the room of the preview. Another viewer, number of places or situation starts it again from the places that it
// Then shows, on the map that was chosen; the room around it stays as it is.
import { useMemo, useReducer } from 'preact/hooks';
import { SAVES_DEMO, placesFor, rowOf } from './demo-players.ts';
import type { Seats } from './demo-players.ts';
import { useMapOfRoom } from './over/use-map-of-room.ts';
import type { MapOfRoom } from './over/use-map-of-room.ts';
import { initialRoster, rosterReducer, watcherOf } from './roster.ts';
import type { Roster, RosterAction } from './roster.ts';

/** The choices that the roster began with. */
interface Started extends Seats {
  /** The places of the map that was chosen in the room; without it there are as many as the viewer asks for. */
  readonly onMap?: number | undefined;
}

interface RosterOnMap {
  readonly act: (action: RosterAction) => void;
  readonly mapOfRoom: MapOfRoom;
  /** The own player, where that one only looks on. */
  readonly me: ReturnType<typeof watcherOf>;
  readonly roster: Roster;
}

interface Held {
  readonly of: Started;
  readonly roster: Roster;
}

const begun = (of: Started): Held => {
  const { onMap, places, situation, viewer } = of;
  const roster = initialRoster(
    placesFor({ places, situation, viewer }).map((row) => rowOf(row)),
    viewer === 'observer',
    SAVES_DEMO,
  );
  // That some had no place on it was said when it was chosen.
  return {
    of,
    roster:
      onMap === undefined ? roster : { ...rosterReducer(roster, { kind: 'map', places: onMap }), notice: undefined },
  };
};

/** The choices of the toolbar are others than those that the roster began with. */
const isOther = (of: Started, { places, situation, viewer }: Started): boolean =>
  of.places !== places || of.situation !== situation || of.viewer !== viewer;

/** Another choice brings the roster that begins with it. */
const next = (held: Held, action: Held | RosterAction): Held =>
  'kind' in action ? { ...held, roster: rosterReducer(held.roster, action) } : action;

const useRoster = (seats: Seats): RosterOnMap => {
  const mapOfRoom = useMapOfRoom(seats.places);
  const asked = { ...seats, onMap: mapOfRoom.onMap };
  const [held, act] = useReducer(next, asked, begun);
  // The places of before are never drawn on the map of now, which may have fewer.
  const { of, roster } = isOther(held.of, asked) ? begun(asked) : held;
  if (of !== held.of) {
    act({ of, roster });
  }
  const me = useMemo(() => watcherOf(roster), [roster]);
  return { act, mapOfRoom, me, roster };
};

export { useRoster };
