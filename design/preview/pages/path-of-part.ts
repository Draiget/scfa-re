// The address of a part: its level and its own name, so that it stays when the part moves to another group of its level.
import type { Design, ShownPart } from '#preview/design.ts';
import type { NamedLink } from './links-to.ts';

/** Where every part lay before it had a level. */
const BEFORE_LEVELS = 'parts/';

const pathOfPart = ({ id, level }: Pick<ShownPart, 'id' | 'level'>): string => `${level}/${id}`;

const linkToPart = (part: ShownPart): NamedLink => ({ name: part.name, path: pathOfPart(part) });

/** An address from before the levels, `parts/button` or `button`, leads to the page that the part has today. */
const pathToday = ({ parts }: Pick<Design, 'parts'>, path: string): string => {
  const id = path.startsWith(BEFORE_LEVELS) ? path.slice(BEFORE_LEVELS.length) : path;
  const part = parts.find((one) => one.id === id);
  return part === undefined ? path : pathOfPart(part);
};

export { linkToPart, pathOfPart, pathToday };
