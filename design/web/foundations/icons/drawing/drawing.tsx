// A drawing of the source, in the colour of what stands around it and as large as its class says.
import type { JSX } from 'preact';
import { Strokes } from './strokes.tsx';

interface Drawn {
  readonly areas: readonly string[];
  readonly box: number;
  readonly lines: readonly string[];
}

interface DrawingProperties {
  readonly class: string | undefined;
  readonly drawn: Drawn;
  /** It covers its whole place and is cut where that is narrower. Else all of it is seen. */
  readonly covers?: boolean;
}

const Drawing = ({ class: place, covers = false, drawn }: DrawingProperties): JSX.Element => (
  <svg
    aria-hidden="true"
    class={place}
    preserveAspectRatio={covers ? 'xMidYMid slice' : 'xMidYMid meet'}
    viewBox={`0 0 ${String(drawn.box)} ${String(drawn.box)}`}
  >
    <Strokes drawn={drawn} />
  </svg>
);

export { Drawing };
export type { Drawn };
