// GameDetail: the chosen game at the right. The picture, the facts and the note keep their places while values come.
import type { JSX, VNode } from 'preact';
import { first } from '#generated/widgets/details/game-detail.ts';
import type { GameDetailProperties } from '#generated/widgets/details/game-detail.ts';
import { texts } from '#generated/foundations/values.ts';
import { FactRow } from '#parts/components/data-display/fact-row/fact-row.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { GameActions } from './game-actions.tsx';
import { GameMapWords } from './game-map-words.tsx';
import styles from './game-detail.module.css';

type Piece = VNode | boolean | string | undefined;

interface Around extends GameDetailProperties {
  readonly children?: Piece | readonly Piece[];
  /** The picture of the map. Its place stands also before the picture has come. */
  readonly picture?: VNode;
}

const GameDetail = ({
  age,
  children,
  even,
  full = first.full,
  host,
  join,
  mapInfo,
  mapName,
  mod,
  mods,
  note,
  observers,
  onJoin,
  onObserve,
  picture,
  rating,
  room = first.room,
  title,
}: Around): JSX.Element => {
  const sub = filled(texts['games/host-open'], { age, host });
  return (
    <div class={styles['frame']} data-room={room}>
      <span class={styles['picture']}>
        <span class={styles['drawing']}>{picture}</span>
        {(mapName !== undefined || mapInfo !== undefined) && <GameMapWords mapInfo={mapInfo} mapName={mapName} />}
      </span>
      <span class={styles['title']} title={title}>
        {title}
      </span>
      <span class={styles['sub']} title={sub}>
        {sub}
      </span>
      <span class={styles['roster']}>{children}</span>
      <span class={styles['facts']}>
        {mod !== undefined && <FactRow caption={texts['games/mod']} value={mod} />}
        {rating !== undefined && <FactRow caption={texts['players/rating']} value={rating} />}
        {even !== undefined && (
          <FactRow caption={texts['games/how-even']} value={filled(texts['games/even-percent'], { percent: even })} />
        )}
        {observers !== undefined && (
          <FactRow
            caption={texts['games/observers']}
            value={observers === 0 ? texts['games/none'] : String(observers)}
          />
        )}
        {mods !== undefined && <FactRow caption={texts['games/mods']} value={mods} />}
      </span>
      <span class={styles['note']} title={note}>
        {note}
      </span>
      <GameActions full={full} join={join} onJoin={onJoin} onObserve={onObserve} room={room} />
    </div>
  );
};

export { GameDetail };
