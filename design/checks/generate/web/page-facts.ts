// What the files of the pages say, for whoever shows the pages and the ways between them.
import type { Page } from '#checks/source/pages.ts';

/** All pages by their names, in the order of their files. */
const pageFacts = (pages: readonly Page[]): string => {
  const facts = Object.fromEntries(pages.map(({ document, id, ...says }) => [id, { ...says, file: document.name }]));
  return `export const pages = ${JSON.stringify(facts, undefined, 2)} as const;\n`;
};

export { pageFacts };
