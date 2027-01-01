// The pages over the room of the preview, one at a time, and the map that the room plays on.
import { h } from 'preact';
import type { JSX } from 'preact';
import { choices } from '#parts/foundations/tokens/tokens.ts';
import type { Opening } from '#catalogue/opened.ts';
import type { Look } from '#catalogue/rooms/demo-blocks.tsx';
import type { DemoMap } from '#catalogue/rooms/demo-maps.ts';
import { ofOthers } from '#catalogue/rooms/demo-players.ts';
import { ROOMS } from '#catalogue/rooms/form-of-screen.ts';
import type { Roster, RosterAction } from '#catalogue/rooms/roster-seats.ts';
import { MapsOverRoom } from './maps-over-room.tsx';
import { pageOverRoom } from './page-over-room.ts';
import type { MapOfRoom } from './use-map-of-room.ts';
import { mapOf } from './shown-maps.ts';
import { useOverRoom } from './use-over-room.ts';
import type { Page } from './use-over-room.ts';
import type { RulesOfRoom } from './use-rules.ts';

interface Given {
  readonly act: (action: RosterAction) => void;
  readonly look: Look;
  readonly mapOfRoom: MapOfRoom;
  readonly opening: Opening;
  readonly rules: RulesOfRoom;
  readonly saves: Roster['saves'];
}

interface RoomPages {
  /** A page over the map alone. */
  readonly beside: JSX.Element | undefined;
  readonly map: DemoMap;
  readonly onOpen: (page: Page) => void;
  /** A page over the whole room. */
  readonly over: JSX.Element | undefined;
}

const useRoomPages = ({ act, look, mapOfRoom, opening, rules, saves }: Given): RoomPages => {
  const { faction = choices.faction[0], form, rooms, viewer } = look;
  const { open, page, way } = useOverRoom(opening);
  const { chosen, toMap } = mapOfRoom;
  const hasRoom = form !== 'flat' && form !== 'tall';
  const maps = page === 'maps' ? h(MapsOverRoom, { ...way, ...opening, act, chosen, form, onMap: toMap }) : undefined;
  return {
    beside: hasRoom ? maps : undefined,
    map: mapOf(chosen),
    onOpen: open,
    over:
      (hasRoom ? undefined : maps) ??
      pageOverRoom(page, {
        ...opening,
        act,
        faction,
        form: rooms?.page ?? ROOMS[form].page,
        map: mapOf(chosen),
        rules,
        saves,
        still: ofOthers(viewer),
        way,
      }),
  };
};

export { useRoomPages };
