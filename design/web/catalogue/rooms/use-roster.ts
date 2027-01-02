// Who sits where in the room of the preview. Another viewer, number of places or situation starts it again from the places that it
// Then shows, on the map that was chosen; the room around it stays as it is.
import { useCallback, useMemo, useReducer } from 'preact/hooks';
import { SAVES_DEMO, placesFor, rowOf } from './demo-players.ts';
import type { Seats } from './demo-players.ts';
import { FIRST_PRESETS } from './demo-presets.ts';
import { useMapOfRoom } from './over/use-map-of-room.ts';
import type { MapOfRoom } from './over/use-map-of-room.ts';
import { onMap as withMap } from './roster-map.ts';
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

/** The presets stay as they are when another player looks at the room. */
const begun = (of: Started, presets: Roster['presets'] = FIRST_PRESETS): Held => {
  const { onMap, places, situation, viewer } = of;
  const roster = {
    ...initialRoster(
      placesFor({ places, situation, viewer }).map((row) => rowOf(row)),
      viewer === 'observer',
      SAVES_DEMO,
    ),
    presets,
  };
  // That some had no place on it was said when it was chosen.
  return {
    of,
    roster: onMap === undefined ? roster : { ...withMap(roster, onMap), notice: undefined },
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
  const [held, change] = useReducer(next, asked, (of) => begun(of));
  // The places of before are never drawn on the map of now, which may have fewer.
  const { of, roster } = isOther(held.of, asked) ? begun(asked, held.roster.presets) : held;
  if (of !== held.of) {
    change({ of, roster });
  }
  const { mapBefore } = roster;
  const { toMap } = mapOfRoom;
  const act = useCallback(
    (action: RosterAction): void => {
      if (action.kind === 'preset') {
        toMap(action.to);
      } else if (action.kind === 'undo' && mapBefore !== undefined) {
        toMap(mapBefore);
      }
      change(action);
    },
    [mapBefore, toMap],
  );
  const me = useMemo(() => watcherOf(roster), [roster]);
  return { act, mapOfRoom, me, roster };
};

export { useRoster };
