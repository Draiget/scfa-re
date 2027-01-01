// The panels over the room that are about people.
// A place, a player, the question of removing him, the AIs and the teams stand here.
// The lists of a colour, a faction and a team, who only looks on, the speed of a computer and inviting a friend stand in list-windows.tsx.
import type { JSX } from 'preact';
import { listWindow } from './list-windows.tsx';
import type { Given } from './list-windows.tsx';
import { KickDemo } from './kick.tsx';
import { PlayerDemo } from './player.tsx';
import { SeatDemo } from './seat.tsx';
import { SwapDemo } from './swap.tsx';
import { TeamsDemo } from './teams.tsx';

const peopleWindow = (kind: string, given: Given): JSX.Element | undefined => {
  const { act, ai, auto, fillTeams, onClose, onShow, place, seats, still } = given;
  const seat = place === undefined ? undefined : seats.find((one) => one.place === place);
  switch (kind) {
    case 'seat': {
      return seat === undefined ? undefined : (
        <SeatDemo act={act} ai={ai} onClose={onClose} onShow={onShow} seat={seat} seats={seats} still={still} />
      );
    }
    case 'player': {
      return seat === undefined ? undefined : (
        <PlayerDemo act={act} onClose={onClose} onShow={onShow} seat={seat} still={still} />
      );
    }
    case 'kick': {
      return seat === undefined ? undefined : (
        <KickDemo act={act} name={seat.name ?? ''} onClose={onClose} place={seat.place} />
      );
    }
    case 'swap': {
      return place === undefined ? undefined : <SwapDemo act={act} onClose={onClose} place={place} seats={seats} />;
    }
    case 'teams': {
      return <TeamsDemo act={act} auto={auto} fillTeams={fillTeams} onClose={onClose} seats={seats} still={still} />;
    }
    default: {
      return listWindow(kind, given, seat);
    }
  }
};

export { peopleWindow };
