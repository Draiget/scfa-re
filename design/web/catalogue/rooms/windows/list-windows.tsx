// The lists of one place, and the panels that concern everybody in the room at once.
import type { JSX } from 'preact';
import { InviteDemo } from './invite.tsx';
import { FillDemo } from './fill.tsx';
import { ObserversDemo } from './observers.tsx';
import { ColourListDemo } from './colour-list.tsx';
import { FactionListDemo } from './faction-list.tsx';
import { SimSpeedDemo } from './sim-speed.tsx';
import { TeamListDemo } from './team-list.tsx';
import type { Observer } from '#parts/widgets/dialogs/observers-window/observers-window.tsx';
import type { RosterAction, Seat } from '#catalogue/rooms/roster-seats.ts';
import type { Show } from '#catalogue/rooms/room-panels.tsx';

/** What a panel about people gets: the roster, the pressed place, and how another panel is opened. */
interface Given {
  readonly act: (action: RosterAction) => void;
  readonly ai?: boolean | undefined;
  readonly auto: string;
  readonly fillTeams: number;
  readonly me?: Observer | undefined;
  readonly observers: readonly Observer[];
  readonly onClose: () => void;
  readonly onShow: Show;
  readonly place?: number | undefined;
  readonly seats: readonly Seat[];
  readonly still: boolean;
  readonly watching: boolean;
}

const listWindow = (kind: string, given: Given, seat: Seat | undefined): JSX.Element | undefined => {
  const { act, me, observers, onClose, seats, still } = given;
  switch (kind) {
    case 'colour': {
      return seat === undefined ? undefined : <ColourListDemo act={act} onClose={onClose} seat={seat} seats={seats} />;
    }
    case 'faction': {
      return seat === undefined ? undefined : <FactionListDemo act={act} onClose={onClose} seat={seat} seats={seats} />;
    }
    case 'team': {
      return seat === undefined ? undefined : <TeamListDemo act={act} onClose={onClose} seat={seat} seats={seats} />;
    }
    case 'fill': {
      return <FillDemo act={act} onClose={onClose} />;
    }
    case 'observers': {
      return <ObserversDemo act={act} me={me} observers={observers} onClose={onClose} own={!still} />;
    }
    case 'speed': {
      return seat === undefined ? undefined : <SimSpeedDemo onClose={onClose} seat={seat} seats={seats} />;
    }
    case 'invite': {
      return <InviteDemo onClose={onClose} />;
    }
    default: {
      return undefined;
    }
  }
};

export { listWindow };
export type { Given };
