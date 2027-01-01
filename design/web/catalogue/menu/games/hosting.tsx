// Opening a room of one's own: what is written and chosen here is what the window shows.
import { h } from 'preact';
import type { JSX } from 'preact';
import { useCallback, useMemo, useState } from 'preact/hooks';
import { hostRoom } from '#catalogue/go-to.ts';
import { nothing } from '#catalogue/sample.ts';
import { DEMO_MAP, MAPS } from '#catalogue/rooms/demo-maps.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { HostWindow } from '#parts/widgets/dialogs/host-window/host-window.tsx';
import { MapPicture } from '#parts/widgets/maps/map-picture/map-picture.tsx';
import { GAMES, PLAYERS, REGIONS, WHERE, WHO } from './choices-of-host.ts';

interface Around {
  readonly onClose: () => void;
  /** Narrow on a phone. */
  readonly room: 'narrow' | 'wide';
}

const USUAL = {
  code: '',
  enforce: false,
  gameTitle: 'Friday evening',
  gameValue: 'fa-forever',
  password: '',
  playersValue: '8',
  ratingFrom: '',
  ratingTo: '',
  regionValue: 'nearest',
  whereValue: 'faf-forever',
  whoValue: 'everyone',
};

type Written = typeof USUAL;

const ALL_MAPS = [...MAPS.values()];
/** These run on a server of this game, and so without the lobby of FAF. */
const OURS = new Set(['client-server', 'my-pc', 'room']);

const Hosting = ({ onClose, room }: Around): JSX.Element => {
  const [asked, setAsked] = useState(USUAL);
  const [map, setMap] = useState(DEMO_MAP);
  const heard = useMemo(() => {
    const write =
      (field: Exclude<keyof Written, 'enforce'>) =>
      (text: string): void => {
        setAsked((before) => ({ ...before, [field]: text }));
      };
    return {
      onCode: write('code'),
      onEnforce: (): void => {
        setAsked((before) => ({ ...before, enforce: !before.enforce }));
      },
      onGame: write('gameValue'),
      onGameTitle: write('gameTitle'),
      onMap: (): void => {
        setMap((before) => ALL_MAPS[(ALL_MAPS.indexOf(before) + 1) % ALL_MAPS.length] ?? DEMO_MAP);
      },
      onPassword: write('password'),
      onPlayers: write('playersValue'),
      onRatingFrom: write('ratingFrom'),
      onRatingTo: write('ratingTo'),
      onRegion: write('regionValue'),
      onWhere: write('whereValue'),
      onWho: write('whoValue'),
    };
  }, []);
  /** Back leads from the room to the list of games, and not into this window again. */
  const submit = useCallback((): void => {
    onClose();
    hostRoom();
  }, [onClose]);
  const { onMap } = heard;
  const isOurs = OURS.has(asked.whereValue);
  return h(HostWindow, {
    ...asked,
    ...heard,
    faf: !isOurs,
    gameValues: GAMES,
    map: <MapPicture onChoose={onMap} onRetry={nothing} onWhole={onMap} picture={map.smallPicture} />,
    mapKm: map.size,
    mapName: map.name,
    mapPlaces: map.places.length,
    onClose,
    onSubmit: submit,
    playersValues: PLAYERS,
    regionValues: REGIONS,
    room,
    whereNote: texts[isOurs ? 'samples/where-client-server-note' : 'samples/where-faf-note'],
    whereValues: WHERE,
    whoValues: WHO,
  });
};

export { Hosting };
