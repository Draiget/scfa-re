// The panel of one place over the demo room, from the map or from the list.
// What can be changed about the place is changed in the roster. A colour another has stands dimmed there, as the panel draws it.
import type { JSX } from 'preact';
import { useCallback, useContext, useMemo, useState } from 'preact/hooks';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { SeatPanel } from '#parts/widgets/dialogs/seat-panel/seat-panel.tsx';
import { OpensFromPlace } from '#catalogue/over/opens.ts';
import type { Show } from '#catalogue/rooms/room-panels.tsx';
import type { RosterAction, Seat } from '#catalogue/rooms/roster-seats.ts';
import { AIS } from './ais.ts';

/** What is used most stands at the pointer: on top of a panel that opens downwards, at the foot of one that opens upwards. */
const ORDERS = { down: 'near-first', list: 'title-first', up: 'near-last' } as const;

interface SeatDemoProps {
  readonly act: (action: RosterAction) => void;
  /** The list of AIs stands open where the panel was opened for adding one. */
  readonly ai?: boolean | undefined;
  readonly onClose: () => void;
  readonly onShow: Show;
  readonly seat: Seat;
  readonly seats: readonly Seat[];
  readonly still: boolean;
}

const NO_AIS: readonly string[] = [];

const SeatDemo = ({ act, ai = false, onClose, onShow, seat, seats, still }: SeatDemoProps): JSX.Element => {
  const [aisOpen, setAisOpen] = useState(ai);
  const { place } = seat;
  const take = useCallback((): void => {
    act({ kind: 'take', place });
    onClose();
  }, [act, onClose, place]);
  const closePlace = useCallback((): void => {
    act({ kind: 'close', mex: false, place });
    onClose();
  }, [act, onClose, place]);
  const closeMex = useCallback((): void => {
    act({ kind: 'close', mex: true, place });
    onClose();
  }, [act, onClose, place]);
  const openPlace = useCallback((): void => {
    act({ kind: 'open-place', place });
    onClose();
  }, [act, onClose, place]);
  const moreAi = useCallback((): void => {
    setAisOpen(true);
  }, []);
  const addAi = useCallback(
    (name: string): void => {
      act({ kind: 'ai', name, place });
      if (ai) {
        onClose();
        return;
      }
      setAisOpen(false);
    },
    [act, ai, onClose, place],
  );
  const colour = useCallback(
    (value: NonNullable<Seat['colour']>): void => {
      // A second press on the colour already chosen closes the panel, as in the example.
      if (value === seat.colour) {
        onClose();
        return;
      }
      act({ colour: value, kind: 'colour', place });
    },
    [act, onClose, place, seat.colour],
  );
  const faction = useCallback(
    (value: NonNullable<Seat['faction']> | undefined): void => {
      act({ faction: value, kind: 'faction', place });
    },
    [act, place],
  );
  const team = useCallback(
    (value: number): void => {
      act({ kind: 'team', place, team: value });
    },
    [act, place],
  );
  const remove = useCallback((): void => {
    if (seat.holder === 'computer') {
      act({ kind: 'remove-ai', place });
      onClose();
      return;
    }
    onShow({ kind: 'kick', place });
  }, [act, onClose, onShow, place, seat.holder]);
  const moveTo = useCallback(
    (to: number): void => {
      act({ from: place, kind: 'move', to });
      onClose();
    },
    [act, onClose, place],
  );
  const moveHere = useCallback(
    (from: number): void => {
      act({ from, kind: 'move', to: place });
      onClose();
    },
    [act, onClose, place],
  );
  const others = useMemo(
    () =>
      seats
        .filter((one) => one.kind === 'taken' && one.holder !== 'own')
        .map((one) => ({ name: one.name ?? '', place: one.place })),
    [seats],
  );
  const used = useMemo(
    () =>
      seats
        .filter((one) => one.kind === 'taken' && one.place !== place && one.colour !== undefined)
        .map((one) => one.colour ?? 'white'),
    [place, seats],
  );
  const free = useMemo(() => seats.filter(({ kind }) => kind === 'open').map(({ place: found }) => found), [seats]);
  const ais = useMemo(() => (aisOpen ? AIS : NO_AIS), [aisOpen]);
  const name = seat.kind === 'closed' && seat.mex === true ? texts['places/closed-mex'] : seat.name;
  return (
    <SeatPanel
      ais={ais}
      colour={seat.colour}
      faction={seat.faction}
      free={free}
      holder={seat.holder ?? 'other'}
      kind={seat.kind}
      name={name}
      onAi={addAi}
      onClose={onClose}
      onCloseMex={closeMex}
      onClosePlace={closePlace}
      onColour={colour}
      onFaction={faction}
      onMoreAi={moreAi}
      onMoveHere={moveHere}
      onMoveTo={moveTo}
      onOpen={openPlace}
      onRemove={remove}
      onTake={take}
      onTeam={team}
      order={ORDERS[useContext(OpensFromPlace) ?? 'list']}
      others={others}
      place={place}
      places={seats.length}
      still={still && seat.holder !== 'own'}
      team={seat.team}
      used={used}
    />
  );
};

export { SeatDemo };
