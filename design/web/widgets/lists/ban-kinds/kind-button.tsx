// KindButton: one kind that can be banned. It is dimmed where other choices ban all of it already.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import type { Bans, Catalogue } from '#parts/foundations/bans/bans.ts';
import { areAllBanned } from '#parts/foundations/bans/choices.ts';
import type { Choices } from '#parts/foundations/bans/choices.ts';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import styles from './ban-kinds.module.css';

interface Given {
  readonly ban: string;
  readonly bans: Bans;
  readonly catalogue: Catalogue;
  readonly choices: Choices;
  readonly onBan: (key: string) => void;
  readonly word: string;
}

const KindButton = ({ ban, bans, catalogue, choices, onBan, word }: Given): JSX.Element => {
  const preset = catalogue.presets.get(ban);
  const isOn = choices.includes(ban);
  const isCovered = !isOn && areAllBanned(bans, preset?.bans ?? []);
  const marks = useMemo(() => ({ 'aria-pressed': String(isOn), 'data-preset': ban }), [ban, isOn]);
  const choose = useCallback((): void => {
    onBan(ban);
  }, [ban, onBan]);
  return (
    <Pressable
      class={`${styles['kind'] ?? ''}${isCovered ? ` ${styles['covered'] ?? ''}` : ''}`}
      label={preset?.name ?? word}
      lit={isOn}
      marks={marks}
      onActivate={choose}
    >
      {word}
    </Pressable>
  );
};

export { KindButton };
