// What stands beside the map in the room that the preview shows.
// Every press here is answered by the roster. A press that opens a panel names the place it was pressed on.
import { RoomFoot } from '#parts/widgets/bars/room-foot/room-foot.tsx';
import { RoomHead } from '#parts/widgets/bars/room-head/room-head.tsx';
import { PlayerList } from '#parts/widgets/lists/player-list/player-list.tsx';
import { h } from 'preact';
import type { ComponentProps, JSX } from 'preact';
import { nothing } from '#catalogue/sample.ts';
import { HOST, ofOthers } from './demo-players.ts';
import type { Own, Seats, Viewer } from './demo-players.ts';
import { reasonToWait } from './reason-to-wait.ts';
import type { Page } from './over/use-over-room.ts';
import type { Panel } from './opened-panel.ts';
import type { Show } from './room-panels.tsx';
import type { Said } from './said.ts';

/** A press that opens a panel over the room, in place of the one that is open. */
const opensPanel =
  (onShow: Show, opening: Panel): (() => void) =>
  (): void => {
    onShow(opening);
  };

interface HeadOf extends Pick<Said, 'changed' | 'preset' | 'title'> {
  readonly onOpen: (page: Page) => void;
  readonly onSave: () => void;
  readonly onShow: Show;
  readonly room: NonNullable<ComponentProps<typeof RoomHead>['room']>;
  readonly viewer: Viewer;
}

const head = ({ changed, onOpen, onSave, onShow, preset, room, title, viewer }: HeadOf): JSX.Element =>
  h(RoomHead, {
    changed,
    kind: viewer === 'alone' ? 'skirmish' : 'room',
    onAbout: nothing,
    onInvite: opensPanel(onShow, { kind: 'invite' }),
    onLoad: (): void => {
      onOpen('load');
    },
    onPresets: opensPanel(onShow, { kind: 'presets' }),
    onSave,
    preset,
    room,
    still: ofOthers(viewer),
    title,
    ...(ofOthers(viewer) && { host: HOST.name }),
  });

interface PlayersOf extends Pick<Said, 'observers' | 'player'> {
  readonly linesOnly: boolean;
  readonly room: 'middle' | 'narrow' | 'wide';
}

type PlaceHandler = (place: number) => void;

interface ListHandlers {
  readonly onAbout: PlaceHandler;
  readonly onAddAi: PlaceHandler;
  readonly onClose: PlaceHandler;
  readonly onColour: PlaceHandler;
  readonly onFaction: PlaceHandler;
  readonly onFill: () => void;
  readonly onLinks: () => void;
  readonly onMeasure: () => void;
  readonly onObserve: () => void;
  readonly onObservers: () => void;
  readonly onOpen: PlaceHandler;
  readonly onReady: PlaceHandler;
  readonly onRemove: PlaceHandler;
  readonly onSpeed: PlaceHandler;
  readonly onTake: PlaceHandler;
  readonly onTeam: PlaceHandler;
}

/** What a press in the list does, by the place it was pressed on and who has that place. */
const handlersOf = (room: Own & Seats): ListHandlers => {
  const { act, onShow } = room;
  const seatOf = (place: number): (typeof room.seats)[number] | undefined =>
    room.seats.find((one) => one.place === place);
  return {
    onAbout: (place: number): void => {
      onShow({ kind: seatOf(place)?.holder === 'computer' ? 'seat' : 'player', place });
    },
    onAddAi: (place: number): void => {
      onShow({ ai: true, kind: 'seat', place });
    },
    onClose: (place: number): void => {
      act({ kind: 'close', mex: false, place });
    },
    onColour: (place: number): void => {
      onShow({ kind: 'colour', place });
    },
    onFaction: (place: number): void => {
      onShow({ kind: 'faction', place });
    },
    onFill: opensPanel(onShow, { kind: 'fill' }),
    onLinks: nothing,
    onMeasure: nothing,
    onObserve: (): void => {
      act({ kind: 'observe' });
    },
    onObservers: opensPanel(onShow, { kind: 'observers' }),
    onOpen: (place: number): void => {
      act({ kind: 'open-place', place });
    },
    onReady: room.onReady,
    onRemove: (place: number): void => {
      if (seatOf(place)?.holder === 'computer') {
        act({ kind: 'remove-ai', place });
        return;
      }
      onShow({ kind: 'kick', place });
    },
    onSpeed: (place: number): void => {
      onShow({ kind: 'speed', place });
    },
    onTake: (place: number): void => {
      act({ kind: 'take', place });
    },
    onTeam: (place: number): void => {
      onShow({ kind: 'team', place });
    },
  };
};

const players = (seats: Own & Seats, { linesOnly, observers, player, room }: PlayersOf): JSX.Element =>
  h(PlayerList, {
    ...handlersOf(seats),
    linesOnly,
    observers: observers ?? seats.observers.length + (seats.watching ? 1 : 0),
    observing: seats.watching,
    onTeams: opensPanel(seats.onShow, { kind: 'teams' }),
    room,
    rows: seats.seats.map((place) => ({
      ...place,
      ...(place.kind === 'taken' && player),
      still: ofOthers(seats.viewer),
    })),
    still: ofOthers(seats.viewer),
  });

const foot = (seats: Own & Seats, room: 'middle' | 'narrow' | 'wide'): JSX.Element => {
  const { onReady, viewer } = seats;
  const own = seats.seats.find(({ holder }) => holder === 'own');
  const why = reasonToWait(viewer, seats.seats);
  return h(RoomFoot, {
    mode: viewer === 'alone' ? 'skirmish' : 'multiplayer',
    observing: seats.watching,
    onLaunch: nothing,
    onReady,
    ready: own?.ready === true,
    role: ofOthers(viewer) ? 'guest' : 'own',
    room,
    ...(why !== undefined && { why }),
  });
};

export { foot, head, players };
