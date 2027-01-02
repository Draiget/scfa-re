// The map in the room of the preview, and what is told about it. A press on a mark opens the panel of that place.
import { MapInfo } from '#parts/components/data-display/map-info/map-info.tsx';
import { MapPicture } from '#parts/widgets/maps/map-picture/map-picture.tsx';
import { MapView } from '#parts/widgets/maps/map-view/map-view.tsx';
import { h } from 'preact';
import type { ComponentProps, JSX } from 'preact';
import { nothing } from '#catalogue/sample.ts';
import type { DemoMap } from './demo-maps.ts';
import { spotOf, startOf } from './demo-players.ts';
import type { Page } from './over/use-over-room.ts';
import type { Own, Seats } from './demo-players.ts';
import type { Said } from './said.ts';
import type { Show } from './room-panels.tsx';

const mapPicture = (seats: Own & Seats, words: 'shown' | 'spoken'): JSX.Element => {
  const { finds, name, picture, places, smallPicture } = seats.map;
  const starts = seats.seats.map((row) => startOf({ ...row, ...spotOf(places, row.place - 1) }));
  const choose = (place: number): void => {
    seats.onShow({ at: 'map', kind: 'seat', place });
  };
  return h(MapView, {
    draw: (seen) =>
      h(MapPicture, {
        ...seen,
        finds,
        name,
        onChoose: choose,
        onRetry: nothing,
        picture,
        smallPicture,
        starts,
        words,
      }),
    label: name,
  });
};

interface InfoOf extends Pick<Said, 'map' | 'spawn'> {
  readonly onOpen: (page: Page) => void;
  readonly onShow: Show;
  /** The map that is played on. */
  readonly played: DemoMap;
  readonly room: NonNullable<ComponentProps<typeof MapInfo>['room']>;
  readonly still: boolean;
}

const mapInfo = ({ map: named, onOpen, onShow, played, room, spawn, still }: InfoOf): JSX.Element =>
  h(MapInfo, {
    hydrocarbon: played.hydrocarbon.length,
    mass: played.mass.length,
    name: named ?? played.name,
    onAbout: (): void => {
      onOpen('map');
    },
    onChange: (): void => {
      onOpen('maps');
    },
    onSpawn: (): void => {
      onShow({ at: 'map', kind: 'spawn' });
    },
    places: played.places.length,
    room,
    size: played.size,
    spawn,
    still,
  });

export { mapInfo, mapPicture };
