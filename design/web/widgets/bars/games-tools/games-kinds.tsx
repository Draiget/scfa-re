// GamesKinds: the kinds of a game that can be shown, one beside the search.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Segments } from '#parts/components/selection/segments/segments.tsx';
import styles from './games-tools.module.css';

interface Kind {
  readonly label: string;
  readonly value: string;
}

interface Around {
  /** The kind that is shown now, by its value. */
  readonly kind: string;
  /** The kinds of a game that can be shown. */
  readonly kinds: readonly Kind[];
  /** Called with the kind that was chosen, so whoever placed the tools shows only games of it. */
  readonly onKind: (value: string) => void;
}

const GamesKinds = ({ kind, kinds, onKind }: Around): JSX.Element => (
  <span class={styles['kinds']}>
    <Segments label={texts['menu/games-kind']} onChoose={onKind} value={kind} values={kinds} />
  </span>
);

export { GamesKinds };
export type { Kind };
