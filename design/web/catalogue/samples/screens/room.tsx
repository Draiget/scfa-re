// The room on a screen of any size, for whoever looks at it, with as many places as its map has.
import { h } from 'preact';
import { DemoRoom } from '#catalogue/rooms/demo-room.tsx';
import type { Seats } from '#catalogue/rooms/demo-players.ts';
import { ROOMS, formOfScreen, roomsOfScreen } from '#catalogue/rooms/form-of-screen.ts';
import { choices } from '#parts/foundations/tokens/tokens.ts';
import type { ScreenSample } from '#catalogue/screen-sample.ts';
import { mapForPlaces } from '#catalogue/rooms/demo-maps.ts';

/** The answers of the page's file in the source, each with what it means here. */
const PLACES: Readonly<Record<string, number>> = { eight: 8, four: 4, sixteen: 16, twelve: 12, two: 2 };
const SITUATIONS: readonly Seats['situation'][] = ['filled', 'empty', 'lost-connection'];
const VIEWERS: readonly Seats['viewer'][] = ['host', 'guest', 'observer', 'alone'];

const STANDARD: Seats = { places: 8, situation: 'filled', viewer: 'host' };

const seatsIn = (options: Readonly<Record<string, string>>): Seats => ({
  places: PLACES[options['places'] ?? ''] ?? STANDARD.places,
  situation: SITUATIONS.find((one) => one === options['situation']) ?? STANDARD.situation,
  viewer: VIEWERS.find((one) => one === options['viewer']) ?? STANDARD.viewer,
});

const sample: ScreenSample = {
  choices: ({ across, down }) => ({ space: ROOMS[formOfScreen(across, down)].space }),
  draw: ({ across, down, onOpened, opened, options }) =>
    h(DemoRoom, {
      ...seatsIn(options),
      faction: choices.faction.find((one) => one === options['faction']) ?? choices.faction[0],
      form: formOfScreen(across, down),
      onOpened,
      opened,
      rooms: roomsOfScreen(across, down),
    }),
  pictures: (options) => {
    const { picture, smallPicture } = mapForPlaces(seatsIn(options).places);
    return [picture, smallPicture];
  },
};

export { sample };
