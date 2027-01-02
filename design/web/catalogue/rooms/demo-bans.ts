// The bans that the preview shows before anybody chose some: a ready set, one unit by itself, and the sets that the player kept.
import { bansOf } from '#parts/foundations/bans/bans.ts';
import type { ChoiceSet } from '#parts/foundations/bans/bans.ts';
import { CATALOGUE_DEMO } from './demo-units.ts';

/** The set of bans that the player of the preview has kept. */
const KEPT_DEMO: readonly ChoiceSet[] = [{ keys: ['NUKET3ML', 'NUKENAVAL', 'T4ARTY', 'TELE'], name: 'Friday 3v3' }];

const choices = [...(CATALOGUE_DEMO.ready[1]?.keys ?? []), CATALOGUE_DEMO.units[0]?.id ?? ''];

/** What a part of the restrictions is given while something is banned, and while all is allowed. */
const BANNED_DEMO = { bans: bansOf(CATALOGUE_DEMO, choices), catalogue: CATALOGUE_DEMO, choices } as const;
const ALLOWED_DEMO = { bans: bansOf(CATALOGUE_DEMO, []), choices: [] } as const;

export { ALLOWED_DEMO, BANNED_DEMO, KEPT_DEMO };
