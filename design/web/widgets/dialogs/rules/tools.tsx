// Tools: the groups and only changed, the search, and all to defaults at the end.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Field } from '#parts/components/input/field/field.tsx';
import { Segments } from '#parts/components/selection/segments/segments.tsx';
import { NARROWED } from './rule-option.ts';
import styles from './rules.module.css';

interface Around {
  /** The group shown, by its name; none while a search goes through all of them. */
  readonly group: string;
  /** Some option differs from its usual value. */
  readonly hasChanged: boolean;
  readonly onDefaults: () => void;
  readonly onGroup: (group: string) => void;
  readonly onSearch: (text: string) => void;
  readonly search: string;
  /** The player is a guest and reads the options only. */
  readonly still: boolean;
}

const Tools = ({ group, hasChanged, onDefaults, onGroup, onSearch, search, still }: Around): JSX.Element => (
  <>
    <Segments label={texts['rules/game-options']} onChoose={onGroup} value={group} values={NARROWED} />
    <div class={styles['search']}>
      <Field
        hint={texts['rules/search-options']}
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

export { Tools };
