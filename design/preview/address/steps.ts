// What Back leads through on one page of the preview: whatever is opened there is a step of its own, and closing it goes back to
// What it was opened from. Each entry of the history holds the names of those before it on the same page.
interface Step {
  /** The names that were open before this one, the first one first. */
  readonly beneath: readonly string[];
}

/** How the address comes to the next name: some steps back, or written as a new entry or over the present one. */
type Way = { readonly back: number } | { readonly how: 'pushState' | 'replaceState'; readonly step: Step };

interface Turn {
  readonly next: string;
  readonly now: string;
  /** The name when nothing is open. */
  readonly rest: string;
}

/** The first entry of a page. */
const FIRST: Step = { beneath: [] };

const isRecord = (value: unknown): value is Readonly<Record<string, unknown>> =>
  typeof value === 'object' && value !== null;

/** What an entry of the history holds; nothing where the preview did not write it. */
const stepIn = (state: unknown): Step | undefined => {
  const beneath: unknown = isRecord(state) ? state['beneath'] : undefined;
  return Array.isArray(beneath) && beneath.every((one): one is string => typeof one === 'string')
    ? { beneath }
    : undefined;
};

/** `maps` holds `maps.filters`, and the page with nothing open holds them all. */
const isHeldBy = (now: string, { next, rest }: Turn): boolean => next === rest || now.startsWith(`${next}.`);

/** A link leads right to what is open: there is nothing to go back to, and closing writes over it. */
const wayTo = (turn: Turn, step: Step): Way => {
  const { next, now } = turn;
  const { beneath } = step;
  if (next === now) {
    return { how: 'replaceState', step };
  }
  if (!isHeldBy(now, turn)) {
    return { how: 'pushState', step: { beneath: [...beneath, now] } };
  }
  const at = beneath.lastIndexOf(next);
  return at === -1 ? { how: 'replaceState', step } : { back: beneath.length - at };
};

export { FIRST, stepIn, wayTo };
export type { Step, Way };
