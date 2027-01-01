// Rows: what the list knows of each line, and how its events get the place number.
import type { PlayerRowProperties } from '#generated/components/data-display/player-row.ts';

type RowEvent = Extract<keyof PlayerRowProperties, `on${string}`>;
type Room = PlayerRowProperties['room'];

/** What a line asks for, here with the number of its place. */
type Asked = Readonly<Record<RowEvent, (place: number) => void>>;

/** All that a line shows. The list gives the room and takes the events. */
type Row = Omit<PlayerRowProperties, RowEvent | 'room'>;

const eventsAt = (place: number, asked: Asked): Pick<PlayerRowProperties, RowEvent> => ({
  onAbout: (): void => {
    asked.onAbout(place);
  },
  onAddAi: (): void => {
    asked.onAddAi(place);
  },
  onClose: (): void => {
    asked.onClose(place);
  },
  onColour: (): void => {
    asked.onColour(place);
  },
  onFaction: (): void => {
    asked.onFaction(place);
  },
  onOpen: (): void => {
    asked.onOpen(place);
  },
  onReady: (): void => {
    asked.onReady(place);
  },
  onRemove: (): void => {
    asked.onRemove(place);
  },
  onSpeed: (): void => {
    asked.onSpeed(place);
  },
  onTake: (): void => {
    asked.onTake(place);
  },
  onTeam: (): void => {
    asked.onTeam(place);
  },
});

export { eventsAt };
export type { Asked, Room, Row, RowEvent };
