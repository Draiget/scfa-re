// Each mistake in the list of the screens, planted once: the gate that refuses it, its line, and the words.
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

const PREVIEWS = 'previews.json';
const SMALL =
  '      "small": { "pixels": [1280, 720], "units": [640, 360], "ratio": "16:9", "diagonal": 5, "note": "the smallest" },\n';

const FAULTS: Readonly<Record<string, Fault>> = {
  'a device without a usual screen': {
    file: PREVIEWS,
    from: '"diagonal": 24, "usual": true }',
    gate: 'sense',
    near: '"screens": {\n      "sxga"',
    says: 'one screen with "usual"',
    to: '"diagonal": 24 }',
  },
  'a diagonal of nothing': {
    file: PREVIEWS,
    from: '"diagonal": 9.7',
    gate: 'form',
    says: 'inches from corner to corner',
    to: '"diagonal": 0',
  },
  'a name of another screen': {
    file: PREVIEWS,
    from: '"small": {',
    gate: 'sense',
    near: '"ipad": { "pixels": [1280',
    says: 'a name that no other screen has',
    to: '"ipad": {',
  },
  'a ratio of other pixels': {
    file: PREVIEWS,
    from: '"pixels": [1280, 1024], "units": [1280, 1024], "ratio": "5:4"',
    gate: 'sense',
    says: 'the ratio of its pixels',
    to: '"pixels": [1280, 1024], "units": [1280, 1024], "ratio": "1:1"',
  },
  'a screen without a diagonal': {
    file: PREVIEWS,
    from: ', "diagonal": 9.7',
    gate: 'form',
    near: '"ipad"',
    says: '"diagonal" has to stand here too',
    to: '',
  },
  'two usual screens': {
    file: PREVIEWS,
    from: '"diagonal": 20',
    gate: 'sense',
    near: '"fhd"',
    says: 'one "usual" for a device',
    to: '"diagonal": 20, "usual": true',
  },
  'units a few pixels beside those that follow': {
    file: PREVIEWS,
    from: '"pixels": [3840, 2160], "units": [1600, 900]',
    gate: 'sense',
    says: '1600 units across and 900 down, which follow from "growsFrom"',
    to: '"pixels": [3840, 2160], "units": [1604, 902.25]',
  },
  'units of another ratio': {
    file: PREVIEWS,
    from: '"units": [640, 360]',
    gate: 'sense',
    says: 'as many pixels for a unit across as down',
    to: '"units": [640, 400]',
  },
  'units that do not follow from the pixels': {
    file: PREVIEWS,
    from: '"pixels": [3840, 2160], "units": [1600, 900]',
    gate: 'sense',
    says: '1600 units across and 900 down, which follow from "growsFrom"',
    to: '"pixels": [3840, 2160], "units": [1920, 1080]',
  },
  'units whose width alone is beside the one that follows': {
    file: PREVIEWS,
    from: '"pixels": [3840, 2160], "units": [1600, 900]',
    gate: 'sense',
    says: '1600 units across and 900 down, which follow from "growsFrom"',
    to: '"pixels": [3840, 2160], "units": [1600.1, 900]',
  },
};

const expectedAt = (place: string, says: string): { readonly place: string; readonly says: unknown } => ({
  place,
  says: expect.stringContaining(says),
});

describe('the screens of the previews', () => {
  it.each(Object.entries(FAULTS))('%s is refused', (_name, { gate, says, to, near = to, ...change }) => {
    const { found, gate: stopped } = checkChange({ ...change, to });
    const line = lineOf(planted({ ...change, to }), near);

    expect(stopped).toBe(gate);
    expect(found).toContainEqual(expectedAt(`${PREVIEWS}:${String(line)}`, says));
  });

  it('need what their device chooses, and a device that chooses needs screens', () => {
    const entry = 'source.json';
    const phone = '"phone": { "space": "narrow",';
    const { found } = checkChange({ file: entry, from: phone, to: phone.replace('phone', 'watch') });

    expect(found.map(({ says }) => says)).toStrictEqual([
      expect.stringContaining('a device of "previews" in source.json'),
      expect.stringContaining('a device with screens in previews.json'),
    ]);
  });

  it('stand in the order of a list: a smaller one after a wider one is refused', () => {
    const late = checkChange({ file: PREVIEWS, from: SMALL, to: '' }).found;
    const moved = checkChange({
      file: PREVIEWS,
      from: '"ratio": "4:3", "diagonal": 20 }',
      to: '"ratio": "4:3", "diagonal": 20 },\n      "late": { "pixels": [800, 600], "units": [800, 600], "ratio": "4:3", "diagonal": 12 }',
    }).found;

    expect(late).toStrictEqual([]);
    expect(moved.map(({ says }) => says)).toStrictEqual([
      expect.stringContaining('a place after the squarer and the smaller ones'),
    ]);
  });

  it('bear what the source chooses for their device, and the first answer where it says nothing', () => {
    const { source } = checkWith(FILES);
    const chosen = new Map(source?.screens.map(({ choices, device }) => [device, choices]));

    expect(Object.fromEntries(chosen)).toStrictEqual({
      PC: { input: 'pointer', space: 'large' },
      Phone: { input: 'touch', space: 'narrow' },
      TV: { input: 'pointer', space: 'compact' },
      Tablet: { input: 'touch', space: 'compact' },
    });
  });
});
