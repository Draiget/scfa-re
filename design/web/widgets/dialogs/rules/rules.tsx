// Rules: every option of the game as a page over the room, in groups and searched, set by the host or read by a guest.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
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

interface Around extends Omit<RulesProperties, 'onGroup' | 'onHelp' | 'onOption'> {
  /** The group shown, by its name, where nothing is searched for. */
  readonly group: string;
  /** Called with the group that was chosen, so whoever placed the page shows it, ends the search and shows unchanged ones too. */
  readonly onGroup: (group: string) => void;
  /** Called with the option whose name was pressed, so whoever placed the page tells its help, or no longer. */
  readonly onHelp: (key: string) => void;
  /** The page has gone back to the room: whoever placed it takes it away. */
  readonly onLeft: () => void;
  /** Called with the option and the value chosen, so whoever placed the page sets it. */
  readonly onOption: (key: string, value: number) => void;
  /** Called with the new words of the search on each keystroke. */
  readonly onSearch: (text: string) => void;
  /** Every option of the game, in their groups and order. */
  readonly options: readonly RuleOption[];
  /** The search as written. */
  readonly search: string;
  /** The option whose help is told where the screen is low. */
  readonly told?: string | undefined;
}

const Rules = (given: Around): JSX.Element => {
  const { group, onClose, onDefaults, onGroup, onHelp, onLeft, onOnly, onOption, onSearch, options, search } = given;
  const { form = first.form, leaving = first.leaving, only = first.only, still = first.still, told } = given;
  const changed = options.filter((option) => isChanged(option)).length;
  const shown = shownOf(options, { group, only, search });
  const hasChanged = changed > 0;
  const tools = useMemo(
    () => (
      <Tools
        form={form}
        group={search === '' ? group : ''}
        hasChanged={hasChanged}
        onDefaults={onDefaults}
        onGroup={onGroup}
        only={only}
        onOnly={onOnly}
        onSearch={onSearch}
        search={search}
        still={still}
      />
    ),
    [form, group, hasChanged, onDefaults, onGroup, onOnly, onSearch, only, search, still],
  );
  return (
    <FullPage
      leaving={leaving}
      low={form === 'flat'}
      note={still ? texts['rules/host-sets'] : filled(texts['rules/changed-from-defaults'], { count: changed })}
      onClose={onClose}
      onLeft={onLeft}
      title={texts['rules/game-options']}
      tools={tools}
    >
      {shown.length === 0 ? (
        <p class={styles['none']}>{texts['rules/nothing-here']}</p>
      ) : (
        <ul class={styles['list']} data-form={form}>
          {shown.map((option) => (
            <Row
              isLow={form === 'flat'}
              isTold={option.key === told}
              key={option.key}
              onHelp={onHelp}
              onOption={onOption}
              option={option}
              still={still}
            />
          ))}
        </ul>
      )}
    </FullPage>
  );
};

export { Rules };
export type { RuleOption } from './rule-option.ts';
