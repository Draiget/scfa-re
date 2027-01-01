// Tools: the groups and only changed, the search, and all to defaults at the end.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import type { RulesProperties } from '#generated/widgets/dialogs/rules.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Field } from '#parts/components/input/field/field.tsx';
import { Segments } from '#parts/components/selection/segments/segments.tsx';
import { NARROWED, ONLY_CHANGED } from './rule-option.ts';
import styles from './rules.module.css';

interface Around {
  /** The form of the screen. */
  readonly form: RulesProperties['form'];
  /** The group shown, by its name; none while a search goes through all of them. */
  readonly group: string;
  /** Some option differs from its usual value. */
  readonly hasChanged: boolean;
  readonly onDefaults: () => void;
  readonly onGroup: (group: string) => void;
  readonly onOnly: () => void;
  readonly onSearch: (text: string) => void;
  /** Only what was changed is shown, out of every group. */
  readonly only: boolean;
  readonly search: string;
  /** The player is a guest and reads the options only. */
  readonly still: boolean;
}

const Tools = (given: Around): JSX.Element => {
  const { form, group, hasChanged, onDefaults, onGroup, onOnly, onSearch, only, search, still } = given;
  const choose = useCallback(
    (value: string): void => {
      if (value === ONLY_CHANGED) {
        onOnly();
      } else {
        onGroup(value);
      }
    },
    [onGroup, onOnly],
  );
  return (
    <>
      <Segments
        label={texts['rules/game-options']}
        onChoose={choose}
        value={only ? ONLY_CHANGED : group}
        values={NARROWED}
      />
      <div class={styles['search']} data-form={form}>
        <Field
          hint={texts[form === 'flat' ? 'rules/search' : 'rules/search-options']}
          label={texts['rules/search-options']}
          onChange={onSearch}
          value={search}
        />
      </div>
      {!still && (
        <div class={styles['end']}>
          <Button disabled={!hasChanged} label={texts['rules/defaults']} onActivate={onDefaults} size="small" />
        </div>
      )}
    </>
  );
};

export { Tools };
