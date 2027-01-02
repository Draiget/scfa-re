// Body: the fields of the host, or the facts of a guest, in one window that never changes size.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { FactRow } from '#parts/components/data-display/fact-row/fact-row.tsx';
import { Field } from '#parts/components/input/field/field.tsx';
import { Tick } from '#parts/components/selection/tick/tick.tsx';
import styles from './about-room.module.css';

interface Around {
  /** Only friends may join the room. */
  readonly friends: boolean;
  /** The player is a guest of this room and reads its facts. Else he writes them as the host. */
  readonly guest: boolean;
  /** Who hosts the room, another player. Shown only in the facts of a guest. */
  readonly host?: string | undefined;
  /** Called when the tick is pressed, so whoever placed the window turns it. */
  readonly onFriends: () => void;
  /** Called with the new words on each keystroke. */
  readonly onPassword?: ((text: string) => void) | undefined;
  readonly onRange?: ((text: string) => void) | undefined;
  readonly onRules?: ((text: string) => void) | undefined;
  readonly onTitle?: ((text: string) => void) | undefined;
  /** The password as written. Empty: anyone can join. */
  readonly password?: string | undefined;
  /** The rating asked for, as written. */
  readonly range?: string | undefined;
  /** The game counts for the rating. */
  readonly rated: boolean;
  /** The rules of the room in the host's own words, as written. */
  readonly rules?: string | undefined;
  /** The title of the room, as written. */
  readonly title: string;
}

const Body = ({
  friends,
  guest,
  host,
  onFriends,
  onPassword,
  onRange,
  onRules,
  onTitle,
  password,
  range,
  rated,
  rules,
  title,
}: Around): JSX.Element => {
  if (guest) {
    const rulesText = rules === undefined || rules === '' ? texts['room/none-written'] : rules;
    const rangeText = range === undefined || range === '' ? texts['games/any-rating'] : range;
    return (
      <div class={styles['facts']}>
        {host !== undefined && <FactRow caption={texts['room/host']} value={host} />}
        <FactRow caption={texts['rules/title']} value={rulesText} />
        <FactRow
          caption={texts['room/who-may-join']}
          value={friends ? texts['room/friends-only'] : texts['samples/everyone']}
        />
        <FactRow caption={texts['players/rating']} value={rangeText} />
        <FactRow caption={texts['room/played-as']} value={texts['games/fa-forever']} />
        <FactRow caption={texts['room/counts-for-rating']} value={rated ? texts['room/yes'] : texts['room/no']} />
      </div>
    );
  }
  const friendsOnly = texts['room/friends-only'];
  const playedAs = `${texts['room/played-as']} ${texts['games/fa-forever']}`;
  return (
    <div class={styles['form']}>
      <div class={styles['fields']}>
        <span class={styles['label']} title={texts['menu-games/game-title']}>
          {texts['menu-games/game-title']}
        </span>
        <Field
          hint={texts['menu-games/game-title-hint']}
          label={texts['menu-games/game-title']}
          onChange={onTitle}
          value={title}
        />
        <span class={styles['label']} title={texts['rules/title']}>
          {texts['rules/title']}
        </span>
        <Field hint={texts['room/rules-hint']} label={texts['rules/title']} onChange={onRules} value={rules} />
        <span class={styles['label']} title={texts['players/rating']}>
          {texts['players/rating']}
        </span>
        <Field hint={texts['room/range-hint']} label={texts['players/rating']} onChange={onRange} value={range} />
        <span class={styles['label']} title={texts['games/password']}>
          {texts['games/password']}
        </span>
        <Field
          hint={texts['menu-games/password-hint']}
          label={texts['games/password']}
          onChange={onPassword}
          value={password}
        />
      </div>
      <span class={styles['cell']}>
        <Tick label={friendsOnly} on={friends} onToggle={onFriends} />
        <span class={styles['words']} title={friendsOnly}>
          {friendsOnly}
        </span>
      </span>
      <p class={styles['played-as']} title={playedAs}>
        {playedAs}
      </p>
    </div>
  );
};

export { Body };
