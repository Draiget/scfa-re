// How far a screen or a window has come; what is missing stands in the tooltip of the mark alone.
import type { JSX } from 'preact';
import { SignOf } from '#preview/toolbar/sign.tsx';
import type { Coverage } from './map-of.ts';

const CHECK = { areas: [], box: 16, lines: ['M3 8.5 6.5 11.5 13 4'] };

const MapMark = ({ coverage, text }: { readonly coverage: Coverage; readonly text: string }): JSX.Element => (
  <span
    class="preview-map-mark"
    data-state={coverage.state}
    title={coverage.missing.length === 0 ? undefined : coverage.missing.join('\n')}
  >
    {coverage.state === 'Done' ? <SignOf sign={CHECK} /> : undefined}
    {text}
  </span>
);

export { MapMark };
