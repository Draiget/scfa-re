// The page of all screens, in the sections of the game. A field and the states narrow it in place, however many there are.
import './screens-page.css';
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import type { Area } from '#preview/areas/areas.ts';
import type { Design } from '#preview/design.ts';
import { CardGroup } from '#preview/pages/cards/card-group.tsx';
import { EntryCard } from '#preview/pages/cards/entry-card.tsx';
import { PageHead } from '#preview/pages/page-head.tsx';
import type { ListChange, Pick } from '#preview/toolbar/pick.ts';
import { FIND, STATE, groupsOf } from './filter.ts';
import { StateFilter } from './state-filter.tsx';

interface ScreensPageProperties {
  readonly area: Area;
  readonly design: Design;
  readonly onPick: Pick;
  readonly options: Readonly<Record<string, string>>;
}

const FIELD = 'Find a screen';
const NONE = 'No screen has these words in its name and is in this state.';

const ScreensPage = ({
  area: { entries, name, says },
  design,
  onPick,
  options,
}: ScreensPageProperties): JSX.Element => {
  const words = options[FIND] ?? '';
  const write = useCallback(
    ({ currentTarget }: ListChange): void => {
      onPick(FIND, currentTarget.value);
    },
    [onPick],
  );
  const groups = groupsOf(entries, { state: options[STATE], words }).map(({ entry, screens }) => (
    <CardGroup
      key={entry.key}
      name={entry.name}
      path={entry.state === undefined ? entry.path : undefined}
      says={entry.common}
    >
      {screens.map((screen) => (
        <EntryCard design={design} entry={screen} key={screen.key} options={options} />
      ))}
    </CardGroup>
  ));
  return (
    <div class="preview-groups">
      <PageHead name={name} says={says} />
      <search class="preview-narrow">
        <input
          aria-label={FIELD}
          class="preview-find"
          onInput={write}
          placeholder={FIELD}
          type="search"
          value={words}
        />
        <StateFilter onPick={onPick} picked={options[STATE]} />
      </search>
      {groups.length === 0 ? <p class="preview-nothing">{NONE}</p> : groups}
    </div>
  );
};

export { ScreensPage };
