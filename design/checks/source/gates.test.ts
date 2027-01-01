// Each mistake that the four gates have to refuse, planted once: the gate that refuses it, the line, and the words.
import { describe, expect, it } from 'vitest';
import { FILES, checkChange, checkWith, lineOf, planted, withText } from '#checks/testing/planted.ts';
import type { Change } from '#checks/testing/planted.ts';
import { isSchema } from './source-files.ts';
import type { Gate } from './source.ts';

interface Fault extends Change {
  readonly gate: Gate;
  /** What stands on the line that has to be named, when that is not where the change begins. */
  readonly near?: string;
  /** The file that is named, when a rule about the changed one stands elsewhere. */
  readonly named?: string;
  readonly says: string;
}

const SCALES = 'foundations/limits/scales.json';
const SPACE = 'foundations/tokens/purpose/space.json';
const COLOUR = 'foundations/tokens/purpose/colour.json';
const BUTTON = 'components/actions/button/button.json';
const PRESSABLE = 'primitives/interaction/pressable/pressable.json';
const OWN = 'components/actions/button/tokens.json';
const OWN_TEXT = FILES.find(({ name }) => name === OWN)?.text ?? '';
const FOUR = '{ "value": 4, "unit": "px" }';
const TOO_LONG = '"english": "Leave the room for good now"';

const FAULTS: Readonly<Record<string, Fault>> = {
  'a choice of a part that has none of this name': {
    file: 'primitives/graphics/faction-sign/faction-sign.json',
    from: '"of": "faction"',
    gate: 'sense',
    says: 'one of a part as level/group/part/choice',
    to: '"of": "components/actions/button/kinds"',
  },
  'a colour out of range': {
    file: 'foundations/tokens/palette/base.json',
    from: '[0, 0, 0]',
    gate: 'range',
    says: 'allowed: ',
    to: '[0, 0, 2]',
  },
  'a derived part with cases of its own input': {
    file: BUTTON,
    from: '"built-on": "primitives/interaction/pressable",',
    gate: 'form',
    near: '{',
    says: 'never both',
    to: '"built-on": "primitives/interaction/pressable",\n  "input": { "click": { "input": "mouse", "does": ["press"], "emits": [] } },',
  },
  'a key twice': {
    file: SPACE,
    from: '"space-small": {',
    gate: 'text',
    near: '"space-tight": {\n    "$type": "dimension",\n    "$value": { "value": 8',
    says: 'space-tight: the key stands here a second time',
    to: '"space-tight": {',
  },
  'a letter in a number': { file: SPACE, from: '"value": 4,', gate: 'text', says: 'is no JSON', to: '"value": 4o,' },
  'a missing state': {
    file: PRESSABLE,
    from: '"pressed": "It lights up while the finger, the mouse button or the key is down",',
    gate: 'sense',
    near: '"says": {\n      "disabled"',
    says: 'each state once',
    to: '',
  },
  'a name with a typo': {
    file: SPACE,
    from: '"space-tight"',
    gate: 'sense',
    named: SCALES,
    near: '"space-small"',
    says: 'space-small',
    to: '"space-thight"',
  },
  'a number as text': { file: SPACE, from: '"value": 4,', gate: 'form', says: '"4" stands there', to: '"value": "4",' },
  'a part on one that is not there': {
    file: BUTTON,
    from: '"built-on": "primitives/interaction/pressable"',
    gate: 'sense',
    says: 'a part that stands alone',
    to: '"built-on": "primitives/interaction/pressible"',
  },
  'a part that is pressed and has no spoken name': {
    file: BUTTON,
    from: '"spoken-name": "label",',
    gate: 'sense',
    says: 'a property of the type text',
    to: '',
  },
  'a part that is pressed without cases of input': {
    file: BUTTON,
    from: '"built-on": "primitives/interaction/pressable",',
    gate: 'sense',
    near: '"events": {',
    says: 'events with cases of input',
    to: '',
  },
  'a part that says words that are not there': {
    file: 'components/status/sim-speed/sim-speed.json',
    from: '"speeds/slow"',
    gate: 'sense',
    says: 'a file below foundations/words/',
    to: '"speeds/slower"',
  },
  'a part token that takes one of another part': {
    file: OWN,
    from: '"button-ground"',
    gate: 'sense',
    says: 'button-',
    to: '"slider-ground"',
  },
  'a reference in a circle': {
    file: COLOUR,
    from: '"{base-frost}"',
    gate: 'sense',
    says: 'text-main',
    to: '"{text-main}"',
  },
  'a reference to another kind': {
    file: COLOUR,
    from: '"{base-frost}"',
    gate: 'sense',
    says: 'space-tight',
    to: '"{space-tight}"',
  },
  'a reference to nothing': {
    file: COLOUR,
    from: '"{base-frost}"',
    gate: 'sense',
    says: 'base-forst',
    to: '"{base-forst}"',
  },
  'a scale that falls': {
    file: SPACE,
    from: '"value": 4,',
    gate: 'sense',
    named: SCALES,
    near: '"space-small"',
    says: 'more than space-tight',
    to: '"value": 10,',
  },
  'a sign for no answer': {
    file: 'foundations/icons/faction.json',
    from: '"aeon": {',
    gate: 'sense',
    says: 'one sign for each of uef, aeon, cybran, seraphim',
    to: '"aeons": {',
  },
  'a sign from a set that is not there': {
    file: BUTTON,
    from: '"set": "action"',
    gate: 'sense',
    says: 'a file below foundations/icons/',
    to: '"set": "actions"',
  },
  'a sign that is no path': {
    file: 'foundations/icons/faction.json',
    from: '"M30 6 46 22 30 38 14 22Z"',
    gate: 'form',
    says: 'a path of SVG',
    to: '"a diamond"',
  },
  'a text too long': {
    file: 'foundations/words/actions.json',
    from: '"english": "Leave the room"',
    gate: 'sense',
    says: '24',
    to: TOO_LONG,
  },
  'a tint that hides the words': {
    file: 'components/data-display/player-row/tokens.json',
    from: '"$value": 0.2,',
    gate: 'sense',
    named: 'foundations/limits/colours.json',
    near: '"text-main", "text-muted", "state-warn"',
    says: 'a contrast of 4.5',
    to: '"$value": 0.3,',
  },
  'a unit forgotten': { file: SPACE, from: FOUR, gate: 'form', says: 'unit', to: '{ "value": 4 }' },
  'a value off its step': { file: SPACE, from: '"value": 4,', gate: 'range', says: '4.3', to: '"value": 4.3,' },
  'a value out of range': { file: SPACE, from: '"value": 4,', gate: 'range', says: '4000', to: '"value": 4000,' },
  'a wrong unit': {
    file: SPACE,
    from: FOUR,
    gate: 'form',
    says: '"em" stands there',
    to: '{ "value": 4, "unit": "em" }',
  },
  'an unknown field': {
    file: SPACE,
    from: '"$type": "dimension",',
    gate: 'form',
    says: 'no field of this name',
    to: '"$tpye": "dimension",',
  },
};

/** The file, the line and the words that have to come. */
const expectedOf = ({ file, from, named = file, near, says, to }: Fault): RegExp => {
  const changed = planted({ file, from, to });
  const text = named === file ? changed : FILES.find(({ name }) => name === named)?.text;
  const place = `${named}:${String(lineOf(text ?? '', near ?? to))} `;
  return new RegExp(`^${RegExp.escape(place)}.*${RegExp.escape(says)}`, 'u');
};

describe('the gates', () => {
  it('let the source of the repository through', () => {
    expect(checkWith(FILES)).toMatchObject({ found: [] });
  });

  it.each(Object.entries(FAULTS))('refuse %s', (_name, fault) => {
    const { found, ...result } = checkChange(fault);

    expect(result).toStrictEqual({ gate: fault.gate });

    expect(found.map((one) => `${one.place} ${one.says}`)).toContainEqual(expect.stringMatching(expectedOf(fault)));
  });

  it('refuse a file that nobody lists', () => {
    const { found, gate } = checkWith([
      ...FILES,
      {
        name: 'foundations/tokens/purpose/forgotten.json',
        text: '{"$schema": "../../../schema/tokens.schema.json", "$description": "Forgotten"}',
      },
    ]);

    expect(gate).toBe('range');
    expect(found[0]?.place).toBe('foundations/tokens/purpose/forgotten.json:1');
  });

  it('refuse an unnamed token file beside a part', () => {
    const { found, gate } = checkWith([
      ...FILES,
      { name: 'components/actions/button/other-tokens.json', text: OWN_TEXT },
    ]);

    expect(gate).toBe('range');
    expect(found[0]?.place).toBe('components/actions/button/other-tokens.json:1');
  });

  it('refuse a file that is missing', () => {
    const { found, gate } = checkWith(FILES.filter(({ name }) => name !== 'foundations/limits/scales.json'));

    expect(gate).toBe('form');
    expect(found[0]).toStrictEqual({
      place: 'foundations/limits/scales.json',
      says: 'is missing; the source needs it',
    });
  });

  it('refuse a limit that would let everything pass, as text', () => {
    const { gate } = checkWith(withText('foundations/limits/numbers.json', '{}'));

    expect(gate).toBe('form');
  });

  it('are asked with every schema', () => {
    expect(FILES.filter((file) => isSchema(file))).not.toHaveLength(0);
  });
});
