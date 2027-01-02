// Shows a page as a system does whose player has chosen colours of their own for everything.
import { cdp } from 'vitest/browser';

/** With nothing given, the page has its own colours again. */
const takeColoursOfPlayer = async (isTaken: boolean): Promise<void> => {
  await cdp().send('Emulation.setEmulatedMedia', {
    features: [{ name: 'forced-colors', value: isTaken ? 'active' : 'none' }],
  });
};

export { takeColoursOfPlayer };
