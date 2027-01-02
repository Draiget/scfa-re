// BannedKinds: the kinds that are banned, in the groups and rows in which they are chosen.
import { h } from 'preact';
import type { JSX } from 'preact';
import type { Catalogue } from '#parts/foundations/bans/bans.ts';
import type { Choices } from '#parts/foundations/bans/choices.ts';
import { BannedChoice } from './banned-choice.tsx';
import { TallyLine } from './tally-line.tsx';
import { TallyPart } from './tally-part.tsx';

interface Given {
  readonly catalogue: Pick<Catalogue, 'tree'>;
  readonly choices: Choices;
  readonly onBan: (key: string) => void;
}

const BannedKinds = ({ catalogue, choices, onBan }: Given): JSX.Element => (
  <>
    {catalogue.tree.flatMap(({ rows, title }): readonly JSX.Element[] => {
      const lines = rows.flatMap(({ name, presets }): readonly JSX.Element[] => {
        const chosen = presets.filter(({ key }) => choices.includes(key));
        const children: readonly JSX.Element[] = chosen.map(({ key, word }) =>
          h(BannedChoice, { ban: key, key, onBan, word }),
        );
        return children.length === 0 ? [] : [h(TallyLine, { children, key: name, name })];
      });
      return lines.length === 0 ? [] : [h(TallyPart, { children: lines, key: title, name: title })];
    })}
  </>
);

export { BannedKinds };
