// The title of the room, who is its host, and what not everybody may: it takes what the buttons leave, whatever its words are.
import type { JSX } from 'preact';
import { first } from '#generated/widgets/bars/room-head.ts';
import type { RoomHeadProperties } from '#generated/widgets/bars/room-head.ts';
import { icons } from '#generated/foundations/icons.ts';
import { texts } from '#generated/foundations/values.ts';
import { Drawing } from '#drawing';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { Tag } from '#parts/components/status/tag/tag.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './room-head.module.css';
import { TitleWords } from './title-words.tsx';

type Said = Pick<RoomHeadProperties, 'friends' | 'host' | 'onAbout' | 'password' | 'range' | 'still' | 'title'>;

const RoomTitle = ({
  friends = first.friends,
  host,
  onAbout,
  password = first.password,
  range,
  still = first.still,
  title,
}: Said): JSX.Element => {
  const tail = host === undefined ? texts['room/hosted-by-you'] : filled(texts['room/hosted-by'], { host });
  const marks = [
    password ? texts['room/password'] : undefined,
    friends ? texts['room/friends-only'] : undefined,
    range,
  ].filter((mark) => mark !== undefined);
  return (
    <div class={styles['title']}>
      {title !== undefined && (
        <Pressable
          class={styles['about']}
          label={`${title}, ${tail}`}
          onActivate={onAbout}
          tip={`${title}, ${tail}. ${still ? texts['room/about'] : texts['room/about-own']}`}
        >
          <TitleWords tail={tail} title={title} />
          <Drawing class={styles['sign']} drawn={icons.action.about} />
        </Pressable>
      )}
      {marks.map((mark) => (
        <Tag key={mark} label={mark} />
      ))}
    </div>
  );
};

export { RoomTitle };
