// The screens on which a design is looked at, as the design hands them in, and how one of them is found.
type Device = 'PC' | 'Phone' | 'TV' | 'Tablet';

interface Screen {
  /** Units across and down: what a page counts in. */
  readonly across: number;
  /** What the design chooses for its device, such as the room and the input. */
  readonly choices: Readonly<Record<string, string>>;
  readonly device: Device;
  /** Inches from corner to corner. */
  readonly diagonal: number;
  readonly down: number;
  /** With more page pixels than these, both ways, a window has a unit larger than one of them. */
  readonly growsFrom: readonly [across: number, down: number];
  readonly id: string;
  /** The pixels, and the device where one stands for the size. */
  readonly name: string;
  readonly pixels: readonly [across: number, down: number];
  readonly ratio: string;
  /** The fewest units across and down that a screen of its device has; a smaller window is drawn smaller. */
  readonly smallest: readonly [across: number, down: number];
  /** From so many inches on a screen of this shape is such a device, whatever it is sold as. */
  readonly startsAt?: number;
  /** The first one of its device that is shown. */
  readonly usual: boolean;
}

/** On which device a page is shown when nobody chose. */
const FIRST: Device = 'PC';

const devicesOf = (screens: readonly Screen[]): readonly Device[] => [...new Set(screens.map(({ device }) => device))];

const usualOf = (screens: readonly Screen[], device: Device): Screen => {
  const found = screens.find((screen) => screen.device === device && screen.usual);
  if (found === undefined) {
    throw new Error(`no screen is the usual one of ${device}`);
  }
  return found;
};

/** The screen of this name; the usual one of a PC when there is none. */
const screenOf = (screens: readonly Screen[], id: string | undefined): Screen =>
  screens.find((screen) => screen.id === id) ?? usualOf(screens, FIRST);

export { FIRST, devicesOf, screenOf, usualOf };
export type { Device, Screen };
