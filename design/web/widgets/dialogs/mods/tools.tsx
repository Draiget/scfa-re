// ModTools: the kinds to show, and switching every mod off at once.
import type { JSX } from 'preact';
import { Fragment, h } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Segments } from '#parts/components/selection/segments/segments.tsx';
import styles from './mods.module.css';

const KINDS = [
  { label: texts['menu-games/kind-all'], value: 'all' },
  { label: texts['mods/filter-on'], value: 'on' },
  { label: texts['mods/kind-game'], value: 'Game' },
  { label: texts['mods/kind-interface'], value: 'Interface' },
  { label: texts['mods/kind-ai'], value: 'AI' },
] as const;

interface Around {
  readonly anyOn: boolean;
  readonly kind: string;
  readonly onAllOff: () => void;
  readonly onKind: (value: string) => void;
  /** The room is another player's: switching every mod off at once is the host's. */
  readonly still?: boolean | undefined;
}

const ModTools = (given: Around): JSX.Element => {
  const { anyOn, kind, onAllOff, onKind, still } = given;
  return h(
    Fragment,
    {},
    h(Segments, { label: texts['rules/mods'], onChoose: onKind, value: kind, values: KINDS }),
    h('span', { className: styles['grow'] }),
    still !== true &&
      h(Button, { disabled: !anyOn, label: texts['mods/switch-all-off'], onActivate: onAllOff, size: 'small' }),
  );
};

export { ModTools };
