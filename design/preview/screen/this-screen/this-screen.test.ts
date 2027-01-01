// Like which device the screen of a viewer is, for the usual screens and the scales of their systems, and for typed inches.
import { describe, expect, it } from 'vitest';
import type { Size } from '#preview/screen/real-size/reckoned/sizes.ts';
import { inchesOf, kindOf } from './kind-of-screen.ts';
import cases from './this-screen.json';
import { nameOfThis, wordsOfThis } from './words.ts';

const { PC, Phone, TV, Tablet } = cases.design;
const DESIGN = [
  { ...TV, device: 'TV' },
  { ...PC, device: 'PC' },
  { ...Tablet, device: 'Tablet' },
  { ...Phone, device: 'Phone' },
] as const;
const INCHES = 46;
const HELD = { device: 'Phone', inches: undefined, isTyped: false } as const;

const sizeOf = ([across = 0, down = 0]: readonly number[]): Size => ({ across, down });

describe('the screen of a viewer', () => {
  it.each(cases.screens)('is $device for $name', ({ device, inches, size }) => {
    const own = sizeOf(size);
    const reckoned = inchesOf(own);

    expect(Math.round(reckoned)).toBe(inches);
    expect(kindOf(DESIGN, { inches: reckoned, isHeld: false, size: own })).toBe(device);
  });

  it.each(cases.typed)('is $device where $inches inches are typed for $size', ({ device, inches, size }) => {
    expect(kindOf(DESIGN, { inches, isHeld: false, size: sizeOf(size) })).toBe(device);
  });

  it.each(cases.held)('is $device where $size is held in the hands', ({ device, size }) => {
    expect(kindOf(DESIGN, { inches: 0, isHeld: true, size: sizeOf(size) })).toBe(device);
  });
});

describe('what is said about it', () => {
  it('has the inches, and asks for them only where they are reckoned', () => {
    const typed = { device: 'TV', inches: INCHES, isTyped: true } as const;

    expect(nameOfThis(INCHES)).toBe('This screen, 46 inches');
    expect(wordsOfThis({ ...typed, isTyped: false })).toContain('about 46 inches: shown as on a TV. No browser');
    expect(wordsOfThis(typed)).toBe('Your screen has 46 inches: shown as on a TV.');
  });

  it('has none where no rule reckons them', () => {
    expect(nameOfThis(HELD.inches)).toBe('This screen');
    expect(wordsOfThis(HELD)).toBe('This screen is held in the hands: shown as on a phone.');
  });
});
