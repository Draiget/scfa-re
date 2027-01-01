// Gate 4, screens: pixels, units and ratio of a screen belong together, each device has one screen that is shown first, and
// The screens stand in the order in which a list shows them.
import type { Finding } from '#checks/finding.ts';
import { asRecord } from '#checks/record.ts';
import { extensionOf } from '#checks/source/definitions.ts';
import { refuse } from '#checks/source/refusal.ts';
import { scaleOn } from '#checks/source/screens.ts';
import type { ScreenInFile } from '#checks/source/screens.ts';
import type { Document } from '#checks/source/text.ts';

/** Makers round a ratio to the name that sells: 3440 x 1440 is called 21:9. */
const ROUNDED = 0.03;
/** A device draws whole pixels for units that are none. */
const HALF_A_PIXEL = 0.005;
/** As many places behind the point as units have in the source. */
const PLACES = 3;

const isNear = (one: number, other: number, most: number): boolean => Math.abs(one / other - 1) <= most;

const named = (ratio: string): number => {
  const [across = 0, down = 1] = ratio.split(':').map(Number);
  return across / down;
};

/** The units of a screen whose device says from which size on they grow are written to the last place that the source has. */
const checkReckoned = (screen: ScreenInFile, document: Document): readonly Finding[] => {
  const { across, down, growsFrom, isReckoned, keys, pixels } = screen;
  const [wide, high] = pixels.map((count) => Number((count / scaleOn(pixels, growsFrom)).toFixed(PLACES)));
  const allowed = `${String(wide)} units across and ${String(high)} down, which follow from "growsFrom"`;
  return !isReckoned || (across === wide && down === high)
    ? []
    : [refuse({ allowed, document, keys: [...keys, 'units'] })];
};

const checkSizes = (screen: ScreenInFile, document: Document): readonly Finding[] => {
  const { across, down, keys, pixels, ratio } = screen;
  const [wide, high] = pixels;
  return [
    ...(isNear(wide / across, high / down, HALF_A_PIXEL)
      ? []
      : [refuse({ allowed: 'as many pixels for a unit across as down', document, keys: [...keys, 'units'] })]),
    ...(isNear(wide / high, named(ratio), ROUNDED)
      ? []
      : [refuse({ allowed: 'the ratio of its pixels', document, keys: [...keys, 'ratio'] })]),
  ];
};

/** Negative when the first one stands before the other: by ratio, then by the amount of pixels. */
const inOrder = (one: ScreenInFile, other: ScreenInFile): number =>
  named(one.ratio) - named(other.ratio) || one.pixels[0] * one.pixels[1] - other.pixels[0] * other.pixels[1];

const checkDevice = (screens: readonly ScreenInFile[], document: Document): readonly Finding[] => {
  const usual = screens.filter((screen) => screen.usual);
  const late = screens.filter((screen, index) => inOrder(screens[index - 1] ?? screen, screen) > 0);
  const keys = (screens[0]?.keys ?? []).slice(0, -1);
  return [
    ...(usual.length === 0 ? [refuse({ allowed: 'one screen with "usual"', document, keys })] : []),
    ...usual
      .slice(1)
      .map((screen) => refuse({ allowed: 'one "usual" for a device', document, keys: [...screen.keys, 'usual'] })),
    ...late.map((screen) =>
      refuse({ allowed: 'a place after the squarer and the smaller ones', document, keys: screen.keys }),
    ),
  ];
};

const EXTENSION = 'io.github.draiget.scfa-re';

/** What a device chooses stands in the entry of the source, and its screens here; each of them needs the other. */
const checkKinds = (document: Document, entry: Document): readonly Finding[] => {
  const chosen = Object.keys(asRecord(extensionOf(entry.value)['previews']));
  const drawn = Object.keys(asRecord(document.value)).filter((key) => !key.startsWith('$'));
  return [
    ...drawn
      .filter((kind) => !chosen.includes(kind))
      .map((kind) => refuse({ allowed: 'a device of "previews" in source.json', document, keys: [kind] })),
    ...chosen
      .filter((kind) => !drawn.includes(kind))
      .map((kind) =>
        refuse({
          allowed: 'a device with screens in previews.json',
          document: entry,
          keys: ['$extensions', EXTENSION, 'previews', kind],
        }),
      ),
  ];
};

const checkScreens = (screens: readonly ScreenInFile[], document: Document, entry: Document): readonly Finding[] => {
  const byId = Map.groupBy(screens, ({ id }) => id);
  const doubled = [...byId.values()].flatMap((same) => same.slice(1));
  return [
    ...checkKinds(document, entry),
    ...screens.flatMap((screen) => [...checkSizes(screen, document), ...checkReckoned(screen, document)]),
    ...[...Map.groupBy(screens, ({ device }) => device).values()].flatMap((own) => checkDevice(own, document)),
    ...doubled.map(({ keys }) => refuse({ allowed: 'a name that no other screen has', document, keys })),
  ];
};

export { checkScreens };
