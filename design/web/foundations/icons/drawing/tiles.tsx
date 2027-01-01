// A drawing of the source again and again, side by side, over the whole of its place: for a ground, never for a sign.
import type { JSX } from 'preact';
import { useId } from 'preact/hooks';
import type { Drawn } from './drawing.tsx';
import { Strokes } from './strokes.tsx';

interface TilesProperties {
  readonly class: string | undefined;
  readonly drawn: Drawn;
}

const Tiles = ({ class: place, drawn }: TilesProperties): JSX.Element => {
  const id = useId();
  return (
    <svg aria-hidden="true" class={place}>
      <pattern height={drawn.box} id={id} patternUnits="userSpaceOnUse" width={drawn.box}>
        <Strokes drawn={drawn} />
      </pattern>
      <rect fill={`url(#${id})`} height="100%" width="100%" />
    </svg>
  );
};

export { Tiles };
