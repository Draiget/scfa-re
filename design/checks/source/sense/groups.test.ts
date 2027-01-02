// Each mistake in the level and group of an element, planted once: the gate that refuses it, its line, and the words.
// The folder is the one place that says level and group, so the plants move a file into another folder.
import { describe, expect, it } from 'vitest';
import { FILES, checkChange, checkWith, lineOf, planted } from '#checks/testing/planted.ts';
import type { Change } from '#checks/testing/planted.ts';
import type { Gate } from '#checks/source/source.ts';

interface Fault extends Change {
  readonly gate: Gate;
  /** What stands on the line that is named, when that is not where the change begins. */
  readonly near?: string;
  readonly says: string;
}

const BUTTON = 'components/actions/button/button.json';
const GROUPS = 'actions, selection, navigation, input, status, feedback, data-display';
const LEVELS = 'foundations, primitives, components, widgets, layouts, screens';

const expectedOf = ({ near, says, ...change }: Fault): { readonly place: string; readonly says: unknown } => ({
  place: `${change.file}:${String(lineOf(planted(change), near ?? change.to))}`,
  says: expect.stringContaining(says),
});

const FAULTS: Readonly<Record<string, Fault>> = {
  'a component built on a widget': {
    file: BUTTON,
    from: '"built-on": "primitives/interaction/pressable"',
    gate: 'sense',
    says: 'built only of foundations, primitives, components',
    to: '"built-on": "widgets/conversation/chat-box"',
  },
  'the levels out of order': {
    file: 'groups.json',
    from: '"id": "foundations"',
    gate: 'sense',
    near: '"levels"',
    says: LEVELS,
    to: '"id": "primitives"',
  },
};

/** The same file under another name: another folder, another level or group. */
const renamed = (to: string): typeof FILES =>
  FILES.map((file) => (file.name === BUTTON ? { ...file, name: to } : file));

/** The line of `$description` in button.json, where a folder fault is named. */
const BUTTON_LINE = 3;

const BUTTON_TEXT = FILES.find(({ name }) => name === BUTTON)?.text ?? '';

const TOAST_AS_STATUS: typeof FILES = FILES.map((file) =>
  file.name === 'components/feedback/toast/toast.json' ? { ...file, name: 'components/status/toast/toast.json' } : file,
);

const named = (place: string, says: string): { readonly place: string; readonly says: unknown } => ({
  place,
  says: expect.stringContaining(says),
});

describe('a planted fault in a level or group', () => {
  it('has a source without one to stand in', () => {
    expect(checkWith(FILES).found).toStrictEqual([]);
  });

  it.each(Object.entries(FAULTS))('%s is refused with its place', (_, fault) => {
    const { found, gate } = checkChange(fault);

    expect(gate).toBe(fault.gate);
    expect(found).toContainEqual(expectedOf(fault));
  });

  it('refuses a folder that groups.json does not name as a group of its level', () => {
    const { found, gate } = checkWith(renamed('components/wrong/button/button.json'));

    expect(gate).toBe('sense');

    expect(found).toContainEqual(named(`components/wrong/button/button.json:${String(BUTTON_LINE)}`, GROUPS));
  });

  it('refuses a folder that groups.json does not name as a level', () => {
    const { found, gate } = checkWith(renamed('things/actions/button.json'));

    expect(gate).toBe('form');

    expect(found).toContainEqual(named('things/actions/button.json', 'no kind of file has this place'));
  });

  it('refuses two elements of one name in different folders, naming both files', () => {
    const { found, gate } = checkWith([...FILES, { name: 'components/status/button/button.json', text: BUTTON_TEXT }]);

    expect(gate).toBe('sense');

    const oneName = 'a name that no other element bears';

    expect(found).toContainEqual(named(`components/actions/button/button.json:${String(BUTTON_LINE)}`, oneName));
    expect(found).toContainEqual(named(`components/status/button/button.json:${String(BUTTON_LINE)}`, oneName));
  });

  it('refuses a passing notice in status, though its folder is named', () => {
    const { found, gate } = checkWith(TOAST_AS_STATUS);

    expect(gate).toBe('sense');
    expect(found).toContainEqual(named('components/status/toast/toast.json:4', 'a passing notice stands in feedback'));
  });
});
