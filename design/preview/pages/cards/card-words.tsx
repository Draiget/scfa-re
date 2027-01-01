// The words of a card: a name, at the end of its line what kind of thing it is, and below it one line what it is for.
import type { JSX } from 'preact';

interface CardWordsProperties {
  readonly kind: string | undefined;
  readonly name: string;
  readonly says: string;
}

const CardWords = ({ kind, name, says }: CardWordsProperties): JSX.Element => (
  <span class="preview-card-words">
    <b>{name}</b>
    {kind === undefined ? undefined : <small>{kind}</small>}
    <span>{says}</span>
  </span>
);

export { CardWords };
