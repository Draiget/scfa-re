// The words of a screen on the map: its name and one short line.
import type { JSX } from 'preact';

interface MapWordsProperties {
  readonly name: string;
  readonly shortLine: string;
}

const MapWords = ({ name, shortLine }: MapWordsProperties): JSX.Element => (
  <span class="preview-map-words">
    <b>{name}</b>
    <small>{shortLine}</small>
  </span>
);

export { MapWords };
