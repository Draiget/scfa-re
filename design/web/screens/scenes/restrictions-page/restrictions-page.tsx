// RestrictionsPage: what may not be built in a game, over the whole screen. Whoever places it keeps what is chosen.
import { h } from 'preact';
import type { ComponentProps, JSX, VNode } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/screens/scenes/restrictions-page.ts';
import type { RestrictionsPageProperties } from '#generated/screens/scenes/restrictions-page.ts';
import { texts } from '#generated/foundations/values.ts';
import { FullPage } from '#parts/components/overlays/full-page/full-page.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { Answers } from './answers.tsx';
import { ROOMS } from './column-rooms.ts';
import { Columns } from './columns.tsx';
import styles from './restrictions-page.module.css';

type Shown = Omit<ComponentProps<typeof Columns>, 'form' | 'listed' | 'naming'>;

interface Around extends Omit<RestrictionsPageProperties, keyof Shown>, Shown {
  /** A short notice, above the foot. */
  readonly notice?: VNode | undefined;
  /** It has gone back to the room: whoever placed it takes it away. */
  readonly onLeft: () => void;
}

const noteOf = (banned: number, units: number): string =>
  banned === 0
    ? texts['restrictions/all-allowed-note']
    : filled(texts['restrictions/banned-summary'], { banned, units });

const RestrictionsPage = (given: Around): JSX.Element => {
  const { bans, catalogue, form = first.form, leaving = first.leaving, listed = first.listed } = given;
  const { naming = first.naming, notice, onAllow, onApply, onClose, onLeft, onList, ...shown } = given;
  const choices = given.choices.length;
  const foot = useMemo(
    () => (
      <Answers
        banned={bans.count}
        choices={choices}
        form={form}
        hasList={!ROOMS[form].sums}
        listed={listed}
        onAllow={onAllow}
        onApply={onApply}
        onList={onList}
      />
    ),
    [bans, choices, form, listed, onAllow, onApply, onList],
  );
  return (
    <FullPage
      foot={foot}
      leaving={leaving}
      low={form === 'flat'}
      note={noteOf(bans.count, catalogue.units.length)}
      onClose={onClose}
      onLeft={onLeft}
      title={texts['rules/unit-restrictions']}
    >
      <div class={styles['frame']} data-form={form}>
        {h(Columns, { ...shown, form, listed, naming })}
        {notice !== undefined && <div class={styles['notice']}>{notice}</div>}
      </div>
    </FullPage>
  );
};

export { RestrictionsPage };
