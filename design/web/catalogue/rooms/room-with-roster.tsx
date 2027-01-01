// The whole room with its roster: the reducer owns the places.
// The panels lie over it with the pressed place named. A notice with undo stands over the foot while it lasts.
import type { Opening } from '#catalogue/opened.ts';
import { RoomPage } from '#parts/screens/scenes/room-page/room-page.tsx';
import { h } from 'preact';
import type { ComponentProps, JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { blocksOf } from './demo-blocks.tsx';
import type { Look } from './demo-room.tsx';
import type { Own } from './demo-players.ts';
import { useRoomPanels } from './room-panels.tsx';
import { RoomNotice } from './room-notice.tsx';
import { useRoomPages } from './over/use-room-pages.ts';
import type { RulesOfRoom } from './over/use-rules.ts';
import { saidOfOptions, spawnOf } from './said.ts';
import { useRoster } from './use-roster.ts';

type Part = NonNullable<ComponentProps<typeof RoomPage>['part']>;

interface Given extends Look, Opening {
  readonly onPart: (part: Part) => void;
  readonly onSay: (text: string) => void;
  readonly part: Part;
  readonly rules: RulesOfRoom;
  readonly written: readonly string[];
}

const RoomWithRoster = ({ onPart, onSay, onOpened, opened, part, rules, written, ...look }: Given): JSX.Element => {
  const { places, situation, viewer } = look;
  const { act, mapOfRoom, me, roster } = useRoster({ places, situation, viewer });
  const opening = { onOpened, opened };
  const own = roster.seats.find(({ holder }) => holder === 'own');
  const {
    beside,
    map,
    onOpen,
    over: page,
  } = useRoomPages({
    act,
    look,
    mapOfRoom,
    opening,
    rules,
    saves: roster.saves,
  });
  const [over, onShow] = useRoomPanels(
    {
      ...look,
      act,
      auto: roster.auto,
      fillTeams: roster.fillTeams,
      me,
      observers: roster.observers,
      onOpen,
      options: rules.options,
      seats: roster.seats,
      watching: roster.watching,
    },
    opening,
  );
  const { notice } = roster;
  const onReady = useCallback((): void => {
    act({ kind: 'ready' });
  }, [act]);
  const onTake = useCallback(
    (place: number): void => {
      act({ kind: 'take', place });
    },
    [act],
  );
  const ownRoom: Own = {
    act,
    lines: roster.lines,
    map,
    observers: roster.observers,
    onOpen,
    onReady,
    onShow,
    onTake,
    ready: own?.ready === true,
    seats: roster.seats,
    watching: roster.watching,
  };
  const said = { options: saidOfOptions(rules.options.options), spawn: spawnOf(rules.options.options), ...look.said };
  const room = h(RoomPage, {
    ...blocksOf({ ...look, ...ownRoom, counts: rules.counts, onSay, said, written }),
    beside,
    onPart,
    over: page,
    part,
  });
  return (
    <>
      {room}
      {notice !== undefined && <RoomNotice act={act} notice={notice} />}
      {over}
    </>
  );
};

export { RoomWithRoster };
