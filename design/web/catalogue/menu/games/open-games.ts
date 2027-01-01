// The games that stand open in the preview. Together they have every case that the list must show: a password, a full
// Room, a map or a mod that is missing here, a rating that is asked, no teams, one place and sixteen.

interface Seated {
  readonly name: string;
  readonly rating: number;
  /** Without it, he plays for himself. */
  readonly team?: 1 | 2;
}

interface OpenGame {
  readonly age: number;
  /** A friend of the player is inside. */
  readonly friend?: true;
  readonly host: string;
  readonly kind: 'client-server' | 'faf';
  /** The name of the file of its map in rooms/maps. */
  readonly map: string;
  /** Its map is not on this computer yet. */
  readonly mapMissing?: true;
  readonly mod?: 'FAF Develop';
  readonly mods: readonly string[];
  readonly observers: number;
  readonly password?: string;
  /** The least and the most rating that is asked. */
  readonly range?: { readonly from: number; readonly to: number };
  readonly seated: readonly Seated[];
  readonly title: string;
}

const AI = 'AIx: M28 Adaptive';
const AI_RATING = 1300;

const draiget = { name: 'Draiget', rating: 1310 } as const;
const winoGarcia = { name: 'WinoGarcia', rating: 980 } as const;
const m3rt1n99 = { name: 'M3RT1N99', rating: 1125 } as const;
const sergiusDu = { name: 'SergiusDu', rating: 1240 } as const;

const ais = ({ count, team }: { readonly count: number; readonly team?: 1 | 2 }): readonly Seated[] =>
  Array.from({ length: count }, () => ({ name: AI, rating: AI_RATING, ...(team !== undefined && { team }) }));

const OPEN_GAMES: readonly OpenGame[] = [
  {
    age: 4,
    friend: true,
    host: 'SergiusDu',
    kind: 'faf',
    map: 'setons-clutch',
    mods: [],
    observers: 2,
    seated: [
      { ...sergiusDu, team: 1 },
      { ...winoGarcia, team: 2 },
      { ...m3rt1n99, team: 1 },
      { ...draiget, team: 2 },
    ],
    title: 'Friday evening',
  },
  {
    age: 9,
    host: 'Draiget',
    kind: 'faf',
    map: 'dualgap-adaptive',
    mods: ['Advanced Strategic Icons'],
    observers: 0,
    range: { from: 1000, to: 2500 },
    seated: [
      { ...draiget, team: 1 },
      { ...m3rt1n99, team: 2 },
      ...ais({ count: 2, team: 1 }),
      ...ais({ count: 1, team: 2 }),
    ],
    title: 'Teams of six, 1000+',
  },
  {
    age: 1,
    host: 'WinoGarcia',
    kind: 'faf',
    map: 'arctic-refuge',
    mods: [],
    observers: 0,
    seated: [{ ...winoGarcia, team: 1 }],
    title: 'Everybody welcome, no rush 10',
  },
  {
    age: 2,
    friend: true,
    host: 'M3RT1N99',
    kind: 'client-server',
    map: 'debris',
    mods: ['M28AI'],
    observers: 1,
    seated: [{ ...m3rt1n99, team: 1 }, ...ais({ count: 2, team: 2 })],
    title: 'With M28 against AI',
  },
  {
    age: 12,
    host: 'Draiget',
    kind: 'faf',
    map: 'rotun',
    mapMissing: true,
    mod: 'FAF Develop',
    mods: [],
    observers: 0,
    range: { from: 800, to: 1300 },
    seated: [{ ...draiget, team: 1 }],
    title: '1v1, only for practice',
  },
  {
    age: 6,
    friend: true,
    host: 'WinoGarcia',
    kind: 'faf',
    map: 'vya-3-protectorate',
    mods: ['BrewLAN'],
    observers: 0,
    password: 'circle',
    seated: [
      { ...winoGarcia, team: 1 },
      { ...sergiusDu, team: 2 },
    ],
    title: 'Our own circle',
  },
  {
    age: 15,
    host: 'M3RT1N99',
    kind: 'faf',
    map: 'adaptive-hilly-plateau',
    mods: [],
    observers: 4,
    seated: [m3rt1n99, draiget, ...ais({ count: 8 })],
    title: 'Sixteen, free for all',
  },
  {
    age: 3,
    host: 'SergiusDu',
    kind: 'client-server',
    map: 'the-dark-heart',
    mods: ['Phantom-X', 'M28AI'],
    observers: 3,
    range: { from: 1500, to: 3000 },
    seated: [sergiusDu, winoGarcia, ...ais({ count: 4 })],
    title: 'Phantom-X',
  },
];

export { OPEN_GAMES };
export type { OpenGame, Seated };
