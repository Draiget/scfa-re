// RatingCell: the picture of a player, which keeps its place where there is none, and his rating.
import type { JSX } from 'preact';
import type { PlayerRowProperties } from '#generated/components/data-display/player-row.ts';
import { texts } from '#generated/foundations/values.ts';
import { Avatar } from '#parts/primitives/graphics/avatar/avatar.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './player-row.module.css';

type Around = Pick<PlayerRowProperties, 'avatar' | 'deviation' | 'games' | 'holder' | 'name' | 'rating'>;

const tipOf = ({ deviation, games, holder, rating }: Around): string | undefined => {
  if (holder === 'computer') {
    return texts['lines/ai-rating'];
  }
  return deviation === undefined || games === undefined || rating === undefined
    ? undefined
    : filled(texts['lines/rating'], { deviation, games, rating });
};

const RatingCell = (given: Around): JSX.Element => {
  const { avatar, name = '', rating } = given;
  return (
    <span class={styles['rating']}>
      <span class={styles['face']}>{avatar !== undefined && <Avatar name={name} picture={avatar} />}</span>
      <span title={tipOf(given)}>{rating}</span>
    </span>
  );
};

export { RatingCell };
