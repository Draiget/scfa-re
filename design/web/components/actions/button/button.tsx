// Button: one action, in words. button.module.css says how it looks, and its rules are proven in button.test.tsx.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/components/actions/button.ts';
import type { ButtonProperties } from '#generated/components/actions/button.ts';
import { icons } from '#generated/foundations/icons.ts';
import { Drawing } from '#drawing';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { ButtonWords } from './button-words.tsx';
import styles from './button.module.css';

type Words = NonNullable<ButtonProperties['words']>;

/** The sizes in which the main button wears the stripes. */
const ARMOURED: ReadonlySet<ButtonProperties['size']> = new Set(['small-wide', 'wide']);

/** A sign stands alone only where there is one, and no count beside it. */
const formOf = ({ count, sign, words }: Pick<ButtonProperties, 'count' | 'sign' | 'words'>): Words =>
  sign === undefined || (words === 'spoken' && count !== undefined) ? first.words : (words ?? first.words);

const Button = ({
  asked = first.asked,
  count,
  disabled = first.disabled,
  kind = first.kind,
  label,
  lit = first.lit,
  note,
  onActivate,
  sign,
  size = first.size,
  words = first.words,
}: ButtonProperties): JSX.Element => {
  const isAlone = words === 'spoken' && sign !== undefined;
  const isArmour = kind === 'main' && ARMOURED.has(size);
  const shown = formOf({ count, sign, words });
  const counted = count === undefined ? label : `${label} ${String(count)}`;
  const said = note === undefined ? counted : `${counted}, ${note}`;
  const marks = useMemo(
    () => ({
      'data-asked': asked || undefined,
      'data-kind': kind,

      'data-size': size,
      'data-words': shown,
    }),
    [asked, kind, shown, size],
  );
  return (
    <Pressable
      class={styles['frame']}
      disabled={disabled}
      label={said}
      lit={lit}
      marks={marks}
      onActivate={onActivate}
      tip={isAlone || note !== undefined ? said : undefined}
    >
      {isArmour && <Drawing class={styles['before']} covers drawn={icons.stripes.before} />}
      <span class={note === undefined ? styles['content'] : styles['noted']}>
        {sign !== undefined && <Drawing class={styles['sign']} drawn={icons.action[sign]} />}
        {shown !== 'spoken' &&
          (isAlone ? <ButtonWords count={count} /> : <ButtonWords count={count} label={label} note={note} />)}
      </span>
      {isArmour && <Drawing class={styles['after']} covers drawn={icons.stripes.after} />}
    </Pressable>
  );
};

export { Button };
