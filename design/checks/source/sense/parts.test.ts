// A direct control is known by its group alone: the fields it must have are demanded of it there, and a sample
// Is judged like any other name of the words and any other value of its kind.
import { describe, expect, it } from 'vitest';
import { checkChange, checkWith, planted, withText } from '#checks/testing/planted.ts';

const BUTTON = 'components/actions/button/button.json';

describe('a direct control and its samples', () => {
  it('refuse a direct action whose built-on and spoken name are taken away', () => {
    const withoutBuiltOn = planted({
      file: BUTTON,
      from: '"built-on": "primitives/interaction/pressable",',
      to: '',
    });
    const { found, gate } = checkWith(withText(BUTTON, withoutBuiltOn.replace('"spoken-name": "label",', '')));

    expect(gate).toBe('sense');
    expect(found.map(({ says }) => says)).toContainEqual(expect.stringContaining('a property of the type text'));
    expect(found.map(({ says }) => says)).toContainEqual(expect.stringContaining('events with cases of input'));
  });

  it('refuse a sample of a wrong kind and a sample that is not there', () => {
    const CHIP = 'components/status/chip/chip.json';
    const wrongKind = checkChange({ file: CHIP, from: '"samples/player"', to: '12' });
    const missing = checkChange({ file: CHIP, from: '"samples/player"', to: '"samples/none-player"' });

    expect(wrongKind.gate).toBe('form');
    expect(missing.gate).toBe('sense');
    expect(missing.found.map(({ says }) => says)).toContainEqual(
      expect.stringContaining('a file below foundations/words/'),
    );
  });
});
