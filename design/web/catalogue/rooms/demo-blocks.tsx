// The blocks of the room with the players of the preview.
import type { RoomPage } from '#parts/screens/scenes/room-page/room-page.tsx';
import type { ComponentProps } from 'preact';
import { mapInfo, mapPicture } from './demo-map.ts';
import { ofOthers } from './demo-players.ts';
import type { Own, Seats } from './demo-players.ts';
import { foot, head, players } from './demo-set.ts';
import { rules, talk } from './demo-talk.ts';
import type { Counts } from './over/use-rules.ts';
import { ways } from './demo-bar.tsx';
import { ROOMS } from './form-of-screen.ts';
import type { Form, Rooms } from './form-of-screen.ts';
import { USUAL } from './said.ts';
import type { Said } from './said.ts';

/** How the room looks: on which form of screen, who looks at it, and who has its places. */
interface Look extends Seats {
  /** The own faction, whose armour the ground of the room shows. */
  readonly faction: ComponentProps<typeof RoomPage>['faction'];
  readonly form: Form;
  /** What was chosen and named, where it is not as usual. */
  readonly said?: Partial<Said>;
  /** How much room the blocks have, where the form alone does not say it. */
  readonly rooms?: Rooms;
}

type Blocks = Omit<ComponentProps<typeof RoomPage>, 'beside' | 'onPart' | 'over' | 'part'>;

interface Asked extends Look, Own {
  readonly counts: Counts;
  readonly onSave: () => void;
  readonly onSay: (text: string) => void;
  /** What the player has written in the chat. */
  readonly written: readonly string[];
}

/** What a form does not say, where nobody measured the screen. */
const USUAL_ROOMS = { head: 'middle', talk: 'low' } as const;

const blocksOf = ({ counts, faction, form, onSave, onSay, rooms, said: given, written, ...seats }: Asked): Blocks => {
  const said = { ...USUAL, ...given };
  const { viewer } = seats;
  const usual = ROOMS[form];
  const { head: headRoom, list, map: mapRoom, talk: lines, ways: waysRoom } = { ...USUAL_ROOMS, ...usual, ...rooms };
  const isInParts = form === 'flat' || form === 'tall';
  return {
    chat: viewer === 'alone' ? undefined : talk({ announced: seats.lines, onSay, viewer, written }),
    faction,
    foot: foot(seats, usual.foot),
    form,
    head: head({ ...said, onOpen: seats.onOpen, onSave, onShow: seats.onShow, room: headRoom, viewer }),
    map: mapInfo({
      ...said,
      onOpen: seats.onOpen,
      onShow: seats.onShow,
      played: seats.map,
      room: mapRoom,
      still: ofOthers(viewer),
    }),
    picture: mapPicture(seats, isInParts || form === 'square' ? 'spoken' : 'shown'),
    players: players(seats, { ...said, linesOnly: isInParts, room: list }),
    rules: rules({ counts, faction, onOpen: seats.onOpen, options: said.options }),
    talk: lines,
    ways: ways(seats.onShow, waysRoom),
  };
};

export { blocksOf };
export type { Look };
