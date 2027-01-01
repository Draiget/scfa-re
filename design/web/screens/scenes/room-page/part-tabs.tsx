// The parts that a flat screen shows one at a time. A room without a talk has no tab for it.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { texts } from '#generated/foundations/values.ts';
import { Tabs } from '#parts/components/navigation/tabs/tabs.tsx';
import type { Part } from './room-bar.tsx';

interface Around {
  readonly hasChat: boolean;
  readonly onPart: (part: Part) => void;
  readonly part: Part;
}

const SET: readonly { readonly label: string; readonly value: Part }[] = [
  { label: texts['players/title'], value: 'players' },
  { label: texts['rules/title'], value: 'rules' },
];

const WITH_CHAT: typeof SET = [...SET, { label: texts['players/chat'], value: 'chat' }];

const PartTabs = ({ hasChat, onPart, part }: Around): JSX.Element => {
  const choose = useCallback(
    (value: string): void => {
      const next = WITH_CHAT.find((tab) => tab.value === value);
      if (next !== undefined) {
        onPart(next.value);
      }
    },
    [onPart],
  );
  return <Tabs onChoose={choose} tabs={hasChat ? WITH_CHAT : SET} value={part} />;
};

export { PartTabs };
