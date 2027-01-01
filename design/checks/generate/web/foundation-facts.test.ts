// A colour of the foundations shown in its catalogue member keeps the precision the source gives it, and a
// Theme member is shown with the answer of its own file, not with the first answer of the choice.
import { describe, expect, it } from 'vitest';
import { asList, asRecord, asText } from '#checks/record.ts';
import { FILES, checkWith } from '#checks/testing/planted.ts';
import { foundationsFacts } from './foundation-facts.ts';

const { source } = checkWith(FILES);
if (source === undefined) {
  throw new Error('the source is refused');
}

interface Fact {
  readonly colour?: string;
  readonly name: string;
}

interface FactGroup {
  readonly id: string;
  readonly members: readonly { readonly id: string; readonly values: readonly Fact[] }[];
}

/** The groups as the facts stand written: each fact with the name and colour it is shown by. */
const groupsOf = (value: unknown): readonly FactGroup[] =>
  asList(value).map((given) => {
    const group = asRecord(given);
    return {
      id: asText(group['id']),
      members: asList(group['members']).map((memberGiven) => {
        const member = asRecord(memberGiven);
        return {
          id: asText(member['id']),
          values: asList(member['values']).map((factGiven) => {
            const fact = asRecord(factGiven);
            const { colour } = fact;
            return { ...(typeof colour === 'string' ? { colour } : {}), name: asText(fact['name']) };
          }),
        };
      }),
    };
  });

const shown = foundationsFacts(source);
const shownList = shown.slice(shown.indexOf('['), shown.lastIndexOf(']') + 1);
const groups = groupsOf(JSON.parse(shownList));
const colourOf = (member: string, name: string): string | undefined =>
  groups
    .find(({ id }) => id === 'themes')
    ?.members.find(({ id }) => id === member)
    ?.values.find(({ name: own }) => own === name)?.colour;

describe('foundationFacts', () => {
  it('shows a colour channel at the precision of the source', () => {
    expect(colourOf('aeon', 'light-glow')).toBe('rgb(52.55% 90.2% 16.47% / 1)');
  });

  it('shows a theme member with its own answer, not the first', () => {
    expect(colourOf('aeon', 'light-glow')).not.toBe(colourOf('uef', 'light-glow'));
    expect(colourOf('aeon', 'armour-row')).toBeUndefined();
  });
});
