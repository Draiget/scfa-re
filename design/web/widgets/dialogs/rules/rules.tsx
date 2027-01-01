// Rules: every option of the game as a page over the room, in groups and searched, set by the host or read by a guest.
import type { JSX } from 'preact';
import { useCallback, useMemo, useState } from 'preact/hooks';
import { first } from '#generated/widgets/dialogs/rules.ts';
import type { RulesProperties } from '#generated/widgets/dialogs/rules.ts';
import { texts } from '#generated/foundations/values.ts';
import { FullPage } from '#parts/components/overlays/full-page/full-page.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { Row } from './row.tsx';
import { Tools } from './tools.tsx';
import { isChanged, shownOf } from './rule-option.ts';
import type { RuleOption } from './rule-option.ts';
import styles from './rules.module.css';

interface Around extends Omit<RulesProperties, 'onOption'> {
  /** The page has gone back to the room: whoever placed it takes it away. */
  readonly onLeft: () => void;
  /** Called with the option and the value chosen, so whoever placed the page sets it. */
  readonly onOption: (key: string, value: number) => void;
  /** Every option of the game, in their groups and order. */
  readonly options: readonly RuleOption[];
  /** What the page searches for when it opens. */
  readonly search?: string;
}

const Rules = ({
  leaving = first.leaving,
  onClose,
  onDefaults,
  onLeft,
  onOption,
  options,
  search = '',
  still = first.still,
}: Around): JSX.Element => {
  const [group, setGroup] = useState('game');
  const [find, setFind] = useState(search);
  const showGroup = useCallback((chosen: string): void => {
    setGroup(chosen);
    setFind('');
  }, []);
  const changed = options.filter((option) => isChanged(option)).length;
  const shown = shownOf(options, group, find);
  const hasChanged = changed > 0;
  const tools = useMemo(
    () => (
      <Tools
        group={find === '' ? group : ''}
        hasChanged={hasChanged}
        onDefaults={onDefaults}
        onGroup={showGroup}
        onSearch={setFind}
        search={find}
        still={still}
      />
    ),
    [find, group, hasChanged, onDefaults, showGroup, still],
  );
  return (
    <FullPage
      leaving={leaving}
      note={still ? texts['rules/host-sets'] : filled(texts['rules/changed-from-defaults'], { count: changed })}
      onClose={onClose}
      onLeft={onLeft}
      title={texts['rules/game-options']}
      tools={tools}
    >
      {shown.length === 0 ? (
        <p class={styles['none']}>{texts['rules/nothing-here']}</p>
      ) : (
        <ul class={styles['list']}>
          {shown.map((option) => (
            <Row key={option.key} onOption={onOption} option={option} still={still} />
          ))}
        </ul>
      )}
    </FullPage>
  );
};

export { Rules };
export type { RuleOption } from './rule-option.ts';
