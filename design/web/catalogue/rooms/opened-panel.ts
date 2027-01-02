// The panels over the room, and how the address names one: `player.3` for the player on the third place.
import { nameOfAll, partsOf } from '#catalogue/opened.ts';

const KINDS = [
  'colour',
  'faction',
  'team',
  'fill',
  'invite',
  'kick',
  'leave',
  'look',
  'more',
  'observers',
  'player',
  'presets',
  'rename-preset',
  'save-preset',
  'seat',
  'speed',
  'spawn',
  'swap',
  'teams',
] as const;

type Shown = (typeof KINDS)[number];

/** One panel opening: which panel, about which place where it is about one, opening its AI list, and where it was pressed. */
interface Panel {
  readonly ai?: boolean | undefined;
  readonly at?: 'list' | 'map' | undefined;
  readonly kind: Shown;
  readonly place?: number | undefined;
}

const AI = 'ai';
const MAP = 'map';

const nameOfPanel = ({ ai, at, kind, place }: Panel): string =>
  nameOfAll([
    kind,
    place === undefined ? undefined : String(place),
    ai === true ? AI : undefined,
    at === MAP ? MAP : undefined,
  ]);

const panelIn = (opened: string): Panel | undefined => {
  const [name, ...more] = partsOf(opened);
  const kind = KINDS.find((one) => one === name);
  const place = more.find((one) => /^\d+$/u.test(one));
  return kind === undefined
    ? undefined
    : {
        ai: more.includes(AI),
        at: more.includes(MAP) ? MAP : 'list',
        kind,
        place: place === undefined ? undefined : Number(place),
      };
};

export { nameOfPanel, panelIn };
export type { Panel, Shown };
