// The type of a part's properties, so that a kind that is not in the source cannot be written.
import type { Part, Property } from '#checks/source/parts.ts';

const START = 1;

/** `place-mark` becomes `PlaceMark`. */
const typeName = (name: string): string =>
  name
    .split('-')
    .map((word) => `${word.slice(0, START).toUpperCase()}${word.slice(START)}`)
    .join('');

const variableName = (name: string): string => {
  const whole = typeName(name);
  return `${whole.slice(0, START).toLowerCase()}${whole.slice(START)}`;
};

const PLAIN: Readonly<Record<string, string>> = { flag: 'boolean', number: 'number', text: 'string' };

const typeOf = ({ answers, isOptional, type }: Property): string => {
  const one = PLAIN[type] ?? answers.map((answer) => `'${answer}'`).join(' | ');
  // Whoever places the part often has none, and says so.
  return isOptional ? `${one} | undefined` : one;
};

const hasFirst = ({ type }: Property): boolean => type === 'choice' || type === 'flag';

const fieldOf = ([id, property]: readonly [string, Property]): string => {
  const { first, isOptional, says } = property;
  const standard = hasFirst(property) ? ` Without it: ${String(first)}.` : '';
  const mark = isOptional || hasFirst(property) ? '?' : '';
  return `  /** ${says}.${standard} */\n  readonly ${variableName(id)}${mark}: ${typeOf(property)};\n`;
};

/** What holds where whoever places the part says nothing. The part takes it from here, so that the source alone decides. */
const firstsOf = ({ properties }: Part): string => {
  const firsts = [...properties]
    .filter(([, property]) => hasFirst(property))
    .map(([id, { first }]) => `  ${variableName(id)}: ${typeof first === 'string' ? `'${first}'` : String(first)},\n`);
  return firsts.length === 0 ? '' : `\nexport const first = {\n${firsts.join('')}} as const;\n`;
};

const eventOf = (name: string): string => `  readonly on${typeName(name)}: () => void;\n`;

const partTypes = (part: Part): string => {
  const fields = [...part.properties].map((one) => fieldOf(one)).join('');
  const events = part.events.map((event) => eventOf(event)).join('');
  return `export interface ${typeName(part.name)}Properties {\n${fields}${events}}\n${firstsOf(part)}`;
};

export { partTypes, typeName, variableName };
