// The page of the game options over the room of the preview. It opens with the first group, and holds what its options are
// Narrowed down to until it closes.
import type { ComponentProps, JSX } from 'preact';
import { useCallback, useState } from 'preact/hooks';
import { Rules } from '#parts/widgets/dialogs/rules/rules.tsx';
import type { Way } from './use-over-room.ts';
import type { Options } from './use-options.ts';

interface Given extends Options, Way {
  /** What the options are searched for when the page opens; empty, all of the first group stand there. */
  readonly find: string;
  readonly form: NonNullable<ComponentProps<typeof Rules>['form']>;
  /** The player is a guest, who reads only what the host has set. */
  readonly still: boolean;
}

/** What the page shows of the options. */
interface Narrowed {
  readonly group: string;
  readonly only: boolean;
  readonly search: string;
  /** The option whose help is told where the screen is low. */
  readonly told?: string | undefined;
}

const AT_FIRST: Narrowed = { group: 'game', only: false, search: '' };

const OptionsOverRoom = (given: Given): JSX.Element => {
  const { find, form, leaving, onClose, onDefaults, onLeft, onOption, options, still } = given;
  const [{ group, only, search, told }, narrow] = useState({ ...AT_FIRST, search: find });
  const onGroup = useCallback((chosen: string): void => {
    narrow({ ...AT_FIRST, group: chosen });
  }, []);
  const onHelp = useCallback((key: string): void => {
    narrow((before) => ({ ...before, told: before.told === key ? undefined : key }));
  }, []);
  const onOnly = useCallback((): void => {
    narrow((before) => ({ ...before, only: !before.only }));
  }, []);
  const onSearch = useCallback((words: string): void => {
    narrow((before) => ({ ...before, search: words }));
  }, []);
  return (
    <Rules
      form={form}
      group={group}
      leaving={leaving}
      onClose={onClose}
      onDefaults={onDefaults}
      onGroup={onGroup}
      onHelp={onHelp}
      onLeft={onLeft}
      onOnly={onOnly}
      onOption={onOption}
      onSearch={onSearch}
      only={only}
      options={options}
      search={search}
      still={still}
      told={told}
    />
  );
};

export { OptionsOverRoom };
