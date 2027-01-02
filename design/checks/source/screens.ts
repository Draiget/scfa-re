// The screens on which the design is looked at, as the gates and the generators read them: one list out of previews.json.
import { asList, asRecord, asText } from '#checks/record.ts';
import type { Definitions } from './definitions.ts';
import { extensionOf } from './definitions.ts';
import type { Document } from './text.ts';

type Size = readonly [across: number, down: number];

interface Screen {
  /** Units across and down: what a screen of the game counts in. */
  readonly across: number;
  readonly down: number;
  /** What its device chooses, such as the room and the input. */
  readonly choices: Readonly<Record<string, string>>;
  readonly device: string;
  /** Inches from corner to corner. */
  readonly diagonal: number;
  /** With more pixels than it has units here, both ways, a unit is larger than a pixel. */
  readonly growsFrom: Size;
  readonly id: string;
  /** The pixels, and the device where one stands for the size. */
  readonly name: string;
  readonly pixels: Size;
  readonly ratio: string;
  /** The fewest units across and down that a screen of its device has. */
  readonly smallest: Size;
  /** From so many inches on a screen of this shape is such a device. */
  readonly startsAt?: number;
  /** The first one of its device that is shown. */
  readonly usual: boolean;
}

interface ScreenInFile extends Screen {
  /** The keys that lead to it in the file. */
  readonly keys: readonly string[];
  /** Its units follow from its pixels by what stands for its device. */
  readonly isReckoned: boolean;
}

const PREVIEWS = 'previews.json';

const sizeIn = (given: unknown): Size => {
  const [across = 0, down = 0] = asList(given).map(Number);
  return [across, down];
};

const screenIn = (
  given: unknown,
): Omit<Screen, 'choices' | 'device' | 'growsFrom' | 'id' | 'smallest' | 'startsAt'> => {
  const { diagonal, note, pixels, ratio, units, usual } = asRecord(given);
  const [across, down] = sizeIn(units);
  const size = sizeIn(pixels);
  const words = [size.join(' x '), ...(typeof note === 'string' ? [note] : [])];
  return {
    across,
    diagonal: Number(diagonal),
    down,
    name: words.join(', '),
    pixels: size,
    ratio: asText(ratio),
    usual: usual === true,
  };
};

const sizeOf = (screen: Pick<Screen, 'across' | 'down'> | undefined): Size => [screen?.across ?? 0, screen?.down ?? 0];

const smallestOf = (screens: readonly Pick<Screen, 'across' | 'down'>[]): Size => [
  Math.min(...screens.map(({ across }) => across)),
  Math.min(...screens.map(({ down }) => down)),
];

/** How many pixels a unit has on a screen with these pixels. The preview draws by the same in kind-of-screen.ts. */
const scaleOn = ([wide, high]: Size, [across, down]: Size): number => Math.max(1, Math.min(wide / across, high / down));

/** What the source chooses for a kind of device; what it leaves out is the first answer. */
const choicesOf = (kind: string, { choices, entry }: Definitions): Readonly<Record<string, string>> => {
  const previews = asRecord(extensionOf(entry.value)['previews']);
  const named = new Set(Object.values(previews).flatMap((chosen) => Object.keys(asRecord(chosen))));
  const chosen = asRecord(previews[kind]);
  return Object.fromEntries(
    choices.filter(({ id }) => named.has(id)).map(({ answers, id }) => [id, asText(chosen[id] ?? answers[0])]),
  );
};

const screensIn = (documents: ReadonlyMap<string, Document>, definitions: Definitions): readonly ScreenInFile[] => {
  const { $description: _says, $schema: _schema, ...devices } = asRecord(documents.get(PREVIEWS)?.value);
  return Object.entries(devices).flatMap(([kind, given]) => {
    const { growsFrom, name, screens, startsAt } = asRecord(given);
    const own = Object.entries(asRecord(screens)).map(([id, screen]) => ({ ...screenIn(screen), id }));
    const usual = own.find((screen) => screen.usual) ?? own[0];
    const all = {
      growsFrom: growsFrom === undefined ? sizeOf(usual) : sizeIn(asRecord(growsFrom)['units']),
      isReckoned: growsFrom !== undefined,
      smallest: smallestOf(own),
      ...(startsAt === undefined ? {} : { startsAt: Number(asRecord(startsAt)['inches']) }),
    };
    const choices = choicesOf(kind, definitions);
    return own.map((screen) => ({
      ...screen,
      ...all,
      choices,
      device: asText(name),
      keys: [kind, 'screens', screen.id],
    }));
  });
};

export { PREVIEWS, scaleOn, screensIn };
export type { Screen, ScreenInFile };
