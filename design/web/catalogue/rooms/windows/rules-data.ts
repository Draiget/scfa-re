// Every option of the game the preview sets, in its groups and order.
import type { RuleOption } from '#parts/widgets/dialogs/rules/rule-option.ts';
import { OPTIONS as AI_OPTIONS } from './rules-ai.ts';
import { OPTIONS as GAME_OPTIONS } from './rules-game.ts';
import { OPTIONS as TEAM_OPTIONS } from './rules-teams.ts';

/** The options the room stands with: three changed from their usual values. */
const OPTIONS: readonly RuleOption[] = [...GAME_OPTIONS, ...TEAM_OPTIONS, ...AI_OPTIONS];

export { OPTIONS };
