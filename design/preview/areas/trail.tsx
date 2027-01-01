// Where the page lies, and at the end of the line the pages before and after it.
import './trail.css';
import type { JSX } from 'preact';
import type { Entry } from '#preview/list/entries.ts';
import { Neighbours } from './neighbours.tsx';
import { TrailLine } from './trail-line.tsx';

interface TrailProperties {
  /** Beside a screen, which needs the room, the line is the head of the page, and begins below the area. */
  readonly isHead?: boolean;
  /** From the area down to the page. */
  readonly trail: readonly Entry[];
}

const Trail = ({ isHead = false, trail }: TrailProperties): JSX.Element => (
  <div class="preview-trail" data-head={isHead || undefined}>
    <nav aria-label="Where this page lies">
      <TrailLine isHead={isHead} trail={trail} />
    </nav>
    {isHead ? undefined : <Neighbours trail={trail} />}
  </div>
);

export { Trail };
