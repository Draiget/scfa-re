// Each mistake in the file of a page, planted once: the gate that refuses it, its line, and the words.
import { describe, expect, it } from 'vitest';
import { FILES, checkChange, checkWith, lineOf, planted } from '#checks/testing/planted.ts';
import type { Change } from '#checks/testing/planted.ts';
import type { Gate } from '#checks/source/source.ts';

/** Where the finding has to point: the place of the change, or what stands near it. */
const expectedOf = ({ near, says, ...change }: Fault): { readonly place: string; readonly says: unknown } => ({
  place: `${change.file}:${String(lineOf(planted(change), near ?? change.to))}`,
  says: expect.stringContaining(says),
});

interface Fault extends Change {
  readonly gate: Gate;
  /** What stands on the line that is named, when that is not where the change begins. */
  readonly near?: string;
  readonly says: string;
}

const ROOM = 'screens/play/room.json';

const roomText = FILES.find(({ name }) => name === ROOM)?.text ?? '';
const PRESETS = 'screens/play/presets.json';

const FAULTS: Readonly<Record<string, Fault>> = {
  'a look that a section cannot have': {
    file: 'screens/play/play.json',
    from: '"kind": "section"',
    gate: 'sense',
    near: '"designed"',
    says: 'a section has no look',
    to: '"kind": "section",\n  "designed": true',
  },
  'a mode without a choice': {
    file: ROOM,
    from: ',\n        "guest": "This player decides only about the own place",\n        "observer": "This player only looks on",\n        "alone": "A skirmish against the computer"',
    gate: 'form',
    near: '"one-of"',
    says: 'two choices or more',
    to: '',
  },
  'a page before it that is not there': {
    file: PRESETS,
    from: '"from": "room"',
    gate: 'sense',
    says: '"rooms" stands there',
    to: '"from": "rooms"',
  },
  'a page that does not say whether its look is decided': {
    file: PRESETS,
    from: '"designed": true,\n  ',
    gate: 'sense',
    near: '{',
    says: 'whether its look is decided',
    to: '',
  },
  'a part that is not there': {
    file: ROOM,
    from: '"components/data-display/rule-row"',
    gate: 'sense',
    says: 'a part: the path of a file below its level/group/ folder',
    to: '"components/data-display/titel"',
  },
  'a ring of pages': {
    file: PRESETS,
    from: '"from": "room"',
    gate: 'sense',
    says: 'a page that is not reached from this one',
    to: '"from": "save-preset"',
  },
  'a second page that nothing leads to': {
    file: PRESETS,
    from: '"from": "room",\n  "opened-by": "Presets"',
    gate: 'sense',
    near: '{',
    says: 'one page alone has none',
    to: '"words": ["presets/title"]',
  },
  'a way to a page that is not there': {
    file: ROOM,
    from: '"games": "Leave"',
    gate: 'sense',
    says: 'the name of a file below screens/',
    to: '"game": "Leave"',
  },
  'a way without what is pressed': {
    file: PRESETS,
    from: ',\n  "opened-by": "Presets"',
    gate: 'sense',
    near: '{',
    says: 'what the player presses',
    to: '',
  },
  'words that are not there': {
    file: ROOM,
    from: '"rules/mods"',
    gate: 'sense',
    says: 'a file below foundations/words/',
    to: '"rules/mod"',
  },
};

describe('a planted fault in a page', () => {
  it('has a source without one to stand in', () => {
    expect(checkWith(FILES).found).toStrictEqual([]);
  });

  it('refuses a source in which no page stands alone', () => {
    const { found, gate } = checkChange({
      file: 'screens/main-menu/main-menu.json',
      from: '"kind": "screen",',
      to: '"kind": "screen",\n  "from": "room",',
    });

    expect(gate).toBe('sense');

    const wanted: { readonly place: unknown; readonly says: unknown } = {
      place: expect.any(String),
      says: expect.stringContaining('one page alone without from'),
    };

    expect(found).toContainEqual(wanted);
  });

  it('refuses two pages of one name in two sections, naming both files', () => {
    expect.hasAssertions();

    const { found, gate } = checkWith([...FILES, { name: 'screens/main-menu/room.json', text: roomText }]);

    const wantedPlay: { readonly place: unknown; readonly says: unknown } = {
      place: expect.stringMatching(/^screens\/play\/room\.json:\d+$/u),
      says: expect.stringContaining('screens/main-menu/room.json'),
    };
    const wantedMenu: { readonly place: unknown; readonly says: unknown } = {
      place: expect.stringMatching(/^screens\/main-menu\/room\.json:\d+$/u),
      says: expect.stringContaining('screens/play/room.json'),
    };

    expect(gate).toBe('sense');
    expect(found).toContainEqual(wantedPlay);
    expect(found).toContainEqual(wantedMenu);
  });

  it.each(Object.entries(FAULTS))('%s is refused with its place', (_, fault) => {
    const { found, gate } = checkChange(fault);

    expect(gate).toBe(fault.gate);
    expect(found).toContainEqual(expectedOf(fault));
  });
});
