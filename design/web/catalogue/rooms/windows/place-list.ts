// What a list of one place gets: the roster, the pressed place, and how the list is closed.
import type { RosterAction, Seat } from '#catalogue/rooms/roster-seats.ts';

interface PlaceListProps {
  readonly act: (action: RosterAction) => void;
  readonly onClose: () => void;
  readonly seat: Seat;
  readonly seats: readonly Seat[];
}

export type { PlaceListProps };
