// The head of the list: how many places somebody has, and the buttons that concern everybody.
import type { JSX } from 'preact';
import type { PlayerListProperties } from '#generated/widgets/lists/player-list.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Title } from '#parts/components/data-display/title/title.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import type { Row } from './list-rows.ts';
import styles from './player-list.module.css';

type Said = 'observers' | 'observing' | 'onFill' | 'onObserve' | 'onObservers' | 'onTeams' | 'room' | 'still';

interface HeadProperties extends Required<Pick<PlayerListProperties, Said>> {
  readonly rows: readonly Row[];
}

/** How many stand in each team, in their order. One team stands against nobody. */
const sidesOf = (rows: readonly Row[]): string | undefined => {
  const teams = Map.groupBy(
    rows.filter(({ kind, team }) => kind === 'taken' && team !== undefined),
    ({ team }) => team,
  );
  if (teams.size < 2) {
    return undefined;
  }
  const [last = '', ...before] = [...teams]
    .toSorted(([one = 0], [other = 0]) => one - other)
    .map(([, team]) => String(team.length))
    .toReversed();
  let sides = last;
  for (const one of before) {
    sides = filled(texts['players/sides'], { one, other: sides });
  }
  return sides;
};

const countOf = (rows: readonly Row[]): string =>
  [
    filled(texts['players/title-count'], {
      places: rows.length,
      taken: rows.filter(({ kind }) => kind === 'taken').length,
    }),
    sidesOf(rows),
  ]
    .filter((part) => part !== undefined)
    .join(', ');

const ListHead = (given: HeadProperties): JSX.Element => {
  const { observers, observing, onFill, onObserve, onObservers, onTeams, room, rows, still } = given;
  return (
    <div class={[styles['head'], room !== 'wide' && styles['close']].filter(Boolean).join(' ')}>
      <Title lamp note={countOf(rows)} text={texts['players/title']} />
      <div class={styles['tools']}>
        <Button label={texts['players/teams']} onActivate={onTeams} size="small" />
        <Button
          count={observers}
          label={texts['players/observers']}
          onActivate={onObservers}
          sign={room === 'wide' ? 'watch' : undefined}
          size="small"
        />
        <Button label={texts['players/observe']} lit={observing} onActivate={onObserve} size="small" />
        {!still && (
          <Button
            disabled={rows.every(({ kind }) => kind !== 'open')}
            label={texts['players/fill']}
            onActivate={onFill}
            sign={room === 'wide' ? 'ai' : undefined}
            size="small"
          />
        )}
      </div>
    </div>
  );
};

export { ListHead };
