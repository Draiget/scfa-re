// What the check prints: a line for each finding, the first ones and how many more, and the page that explains them.
import type { Finding } from './finding.ts';

/** More of them cost the reader more than they tell: the first ones are cured, then the check runs again. */
const MOST = 20;

const PAGE = 'docs/development/design-preview/source.md';

const reportOf = (found: readonly Finding[]): string => {
  const more = found.length - MOST;
  return [
    ...found.slice(0, MOST).map(({ place, says }) => `${place} ${says}`),
    ...(more > 0 ? [`and ${String(more)} more`] : []),
    `What is allowed, and why: ${PAGE}`,
  ].join('\n');
};

export { reportOf };
