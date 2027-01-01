// What the button More of the room opens: every way that has no button of its own on this screen, in the order of the room itself.
import { goToMenu } from '#catalogue/go-to.ts';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Look } from './demo-blocks.tsx';
import { ofOthers } from './demo-players.ts';
import type { Own } from './demo-players.ts';
import type { Panel } from './opened-panel.ts';
import type { Options } from './over/use-options.ts';
import { USUAL, spawnOf } from './said.ts';

interface Way {
  readonly label: string;
  /** What is chosen now. */
  readonly note?: string;
  /** What is done at once. Without it, the way opens a panel. */
  readonly onPress?: () => void;
  readonly opens?: Panel;
}

interface Given extends Pick<Own, 'act' | 'onOpen'>, Pick<Look, 'form' | 'rooms' | 'said' | 'viewer'> {
  readonly options: Options;
}

/** What is over the list of the players, where the screen has room for its head. */
const ofPlayers = ({ act, viewer }: Given): readonly Way[] => [
  ...(viewer === 'alone' ? [] : [{ label: texts['actions/invite'], opens: { kind: 'invite' } } as const]),
  { label: texts['players/teams'], opens: { kind: 'teams' } },
  ...(viewer === 'alone'
    ? []
    : [
        { label: texts['players/observers'], opens: { kind: 'observers' } } as const,
        {
          label: texts['players/observe'],
          onPress: (): void => {
            act({ kind: 'observe' });
          },
        },
      ]),
  ...(ofOthers(viewer) ? [] : [{ label: texts['players/fill'], opens: { kind: 'fill' } } as const]),
];

/** What the host alone sets, and what of it has no button on this screen. */
const ofHost = (given: Given, isInParts: boolean): readonly Way[] => {
  const { onOpen, options, rooms, said } = given;
  const load = {
    label: texts['actions/load-game'],
    onPress: (): void => {
      onOpen('load');
    },
  };
  return [
    ...(rooms?.map === 'bare'
      ? [
          {
            label: texts['maps/spawn'],
            note: said?.spawn ?? spawnOf(options.options),
            opens: { kind: 'spawn' },
          } as const,
        ]
      : []),
    ...(isInParts
      ? [{ label: texts['presets/in-use'], note: said?.preset ?? USUAL.preset, opens: { kind: 'presets' } } as const]
      : []),
    ...(isInParts || rooms?.head === 'narrow' ? [load] : []),
  ];
};

const moreWays = (given: Given): readonly Way[] => {
  const isInParts = given.form === 'flat' || given.form === 'tall';
  return [
    ...(isInParts ? ofPlayers(given) : []),
    ...(ofOthers(given.viewer) ? [] : ofHost(given, isInParts)),
    { label: texts['actions/home'], onPress: goToMenu },
    { label: texts['actions/look'], opens: { kind: 'look' } },
  ];
};

export { moreWays };
export type { Given as Around, Way };
