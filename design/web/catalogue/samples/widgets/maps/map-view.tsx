// The map that comes nearer: the picture of the map of the room, with its deposits.
import { MapPicture } from '#parts/widgets/maps/map-picture/map-picture.tsx';
import type { Seen } from '#parts/widgets/maps/map-view/map-view.tsx';
import { h } from 'preact';
import type { JSX } from 'preact';
import { DEMO_MAP } from '#catalogue/rooms/demo-maps.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const draw = (seen: Seen): JSX.Element =>
  h(MapPicture, { ...seen, finds: DEMO_MAP.finds, onRetry: nothing, picture: DEMO_MAP.picture });

const sample: Sample = { given: { draw }, layout: 'column' };

export { sample };
