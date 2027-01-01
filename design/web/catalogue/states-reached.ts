// The states that the parts test brings a part into, and which parts have one of them.
import type { PartFacts } from './part-facts.ts';

/** The states that somebody brings about, beside the ones that whoever placed the part sets. A state is made only
 * for a part that declares it: `pressed by Enter` reaches the state `pressed` by the keys. */
const REACHED = {
  focus: { by: 'keyboard', does: ['focus'], state: 'focus' },
  hover: { by: 'mouse', does: ['move-to'], state: 'hover' },
  pressed: { by: 'mouse', does: ['press'], state: 'pressed' },
  'pressed by Enter': { by: 'keyboard', does: ['focus', 'press-enter'], state: 'pressed' },
} as const;

const REACHED_STATES: ReadonlySet<string> = new Set(Object.values(REACHED).map(({ state }) => state));

/** The states that somebody can bring the part into, and for a part with none of them: what in it is in force, which
 * whoever placed the part says. */
const isReached = ({ states }: PartFacts): boolean => states.some((state) => REACHED_STATES.has(state));
const isOnlySaid = (facts: PartFacts): boolean => facts.states.length > 0 && !isReached(facts);

export { REACHED, isOnlySaid, isReached };
