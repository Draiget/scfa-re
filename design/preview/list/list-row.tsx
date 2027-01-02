// A page in the list: the whole row opens it.
import type { JSX } from 'preact';
import { PageLink } from '#preview/address/page-link.tsx';
import { StateMark } from '#preview/screen/state/state-mark.tsx';
import type { Row } from './blocks.ts';
import { pressOnRow } from './keys.ts';

interface ListRowProperties {
  readonly isOpen: boolean;
  readonly row: Row;
}

/** What can be used needs no mark among those that wait. */
const READY = 'Done';

const ListRow = ({ isOpen, row: { name, path, state } }: ListRowProperties): JSX.Element => (
  <li>
    <PageLink class="preview-row" isOpen={isOpen} onKeyDown={pressOnRow} path={path}>
      <span>{name}</span>
      {state === undefined || state === READY ? undefined : <StateMark isShort state={state} />}
    </PageLink>
  </li>
);

export { ListRow };
