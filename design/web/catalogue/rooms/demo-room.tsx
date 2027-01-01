// The whole room with the players of the preview. On a flat screen its bar leads from part to part.
import type { Opening } from '#catalogue/opened.ts';
import type { RoomPage } from '#parts/screens/scenes/room-page/room-page.tsx';
import { h } from 'preact';
import type { ComponentProps, JSX } from 'preact';
import { useState } from 'preact/hooks';
import type { Look as Blocks } from './demo-blocks.tsx';
import { useRules } from './over/use-rules.ts';
import { RoomWithRoster } from './room-with-roster.tsx';

type Part = NonNullable<ComponentProps<typeof RoomPage>['part']>;

interface Look extends Blocks {
  /** The part that a flat screen shows first. */
  readonly part?: Part;
}

interface Given extends Look, Opening {}

const DemoRoom = ({ part = 'players', ...look }: Given): JSX.Element => {
  const [chosen, setChosen] = useState<Part>();
  const [written, setWritten] = useState<readonly string[]>([]);
  const rules = useRules();
  const onSay = (text: string): void => {
    setWritten((before) => [...before, text]);
  };
  return h(RoomWithRoster, {
    ...look,
    onPart: setChosen,
    onSay,
    part: chosen ?? part,
    rules,
    written,
  });
};

export { DemoRoom };
export type { Look };
