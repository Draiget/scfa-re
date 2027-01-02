// How a screen of the interface is drawn whole, and which screens are drawn already: each that has a file in samples/screens.
import type { JSX } from 'preact';
import type { Opening } from './opened.ts';

interface ScreenView extends Opening {
  /** The size of the screen, in the units of the page. */
  readonly across: number;
  readonly down: number;
  /** What the address says: the answers to the modes of the screen among them. */
  readonly options: Readonly<Record<string, string>>;
}

interface ScreenSample {
  /** The choices of the design that the screen makes itself by its size, such as how far apart all things stand. */
  readonly choices?: (view: ScreenView) => Readonly<Record<string, string>>;
  readonly draw: (view: ScreenView) => JSX.Element;
  /** The pictures that fill the screen: another screen is left for this one when they are there. */
  readonly pictures?: (options: ScreenView['options']) => readonly string[];
}

const samples = import.meta.glob<{ readonly sample: ScreenSample }>('./samples/screens/*.tsx');

const fileOf = (id: string): string => `./samples/screens/${id}.tsx`;

const isDrawn = (id: string): boolean => fileOf(id) in samples;

const screenSampleOf = async (id: string): Promise<ScreenSample | undefined> => {
  const file = await samples[fileOf(id)]?.();
  return file?.sample;
};

export { isDrawn, screenSampleOf };
export type { ScreenSample, ScreenView };
