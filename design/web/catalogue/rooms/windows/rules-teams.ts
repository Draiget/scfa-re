// The team options of the preview, as the game and FAF set them.
import type { RuleOption } from '#parts/widgets/dialogs/rules/rule-option.ts';

const OPTIONS: readonly RuleOption[] = [
  {
    group: 'teams',
    help: 'Determine what positions players spawn on the map',
    key: 'TeamSpawn',
    name: 'Spawn',
    standard: 0,
    value: 0,
    values: [
      'Fixed',
      'Autobalance',
      'Random - Unbalanced',
      'Optimal balance',
      'Flexible balance',
      'Random (Revealed)',
      'Optimal balance (Revealed)',
      'Optimal balance mirrored (Revealed)',
      'Flexible balance (Revealed)',
    ],
  },
  {
    group: 'teams',
    help: 'Determines if players may switch teams while in game',
    key: 'TeamLock',
    name: 'Team',
    standard: 0,
    value: 0,
    values: ['Locked', 'Unlocked'],
  },
  {
    group: 'teams',
    help: 'Auto ally the players before the game starts',
    key: 'AutoTeams',
    name: 'Auto Teams',
    standard: 0,
    value: 0,
    values: ['None', 'Top vs Bottom', 'Left vs Right', 'Odd vs Even', 'Manual Select'],
  },
  {
    group: 'teams',
    help: 'Allows you to adjust how teams and armies co-operate with each other. Ranging from the default Supreme Commander experience to one army, shared by the entire team.',
    key: 'CommonArmy',
    name: 'Army control',
    standard: 0,
    value: 0,
    values: [
      'Default',
      'Union control upon disconnect',
      'Multiple armies, union control',
      'Single army, union control',
    ],
  },
  {
    group: 'teams',
    help: 'Set whether distribution of excess resources to allies is initially enabled or disabled. Players can toggle it through the diplomacy menu when teams are unlocked.',
    key: 'TeamShareOverflow',
    name: 'Overflow',
    standard: 0,
    value: 0,
    values: ['Enabled', 'Disabled'],
  },
];

export { OPTIONS };
