// A sign in the toolbar, drawn from paths in the colour of the writing beside it.
import type { JSX } from 'preact';

interface Sign {
  /** The side of the square in which it is drawn. */
  readonly box: number;
  /** Paths whose inside is filled. */
  readonly areas: readonly string[];
  /** Paths that are drawn as a line. */
  readonly lines: readonly string[];
}

const SignOf = ({ sign: { areas, box, lines } }: { readonly sign: Sign }): JSX.Element => (
  <svg aria-hidden="true" class="preview-sign" viewBox={`0 0 ${String(box)} ${String(box)}`}>
    {areas.map((path) => (
      <path class="preview-sign-area" d={path} key={path} />
    ))}
    {lines.map((path) => (
      <path class="preview-sign-line" d={path} key={path} />
    ))}
  </svg>
);

export { SignOf };
export type { Sign };
