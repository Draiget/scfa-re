// Gate 4, devices: pixels, density and units of a device belong together, and each kind has one device for a level. A
// Number that was not found is no fault, and nothing is worked out from it.
import type { Finding } from '#checks/finding.ts';
import { asRecord } from '#checks/record.ts';
import { at, refuse } from '#checks/source/refusal.ts';
import type { Document } from '#checks/source/text.ts';
import { PREVIEWS } from '#checks/source/screens.ts';
import type { ScreenInFile } from '#checks/source/screens.ts';
import { checkScreens } from './screens.ts';

const DEVICES = 'devices/';

/** Android counts one unit for a pixel at this density. */
const DOTS_FOR_ONE_UNIT = 160;

/** Systems round the units to whole ones, up or down. */
const MOST_ROUNDED = 1;

const numberAt = (document: Document, ...keys: readonly string[]): number | undefined => {
  const value = at(document.value, [...keys, 'value']);
  return typeof value === 'number' ? value : undefined;
};

const scaleOf = (document: Document): number | undefined => {
  const dots = numberAt(document, 'density', 'dots-per-inch');
  return dots === undefined ? numberAt(document, 'density', 'scale') : dots / DOTS_FOR_ONE_UNIT;
};

const checkUnits = (document: Document): readonly Finding[] =>
  ['long', 'short'].flatMap((side) => {
    const [pixels, scale, units] = [
      numberAt(document, 'pixels', side),
      scaleOf(document),
      numberAt(document, 'units', side),
    ];
    if (pixels === undefined || scale === undefined || units === undefined) {
      return [];
    }
    return Math.abs(pixels / scale - units) <= MOST_ROUNDED
      ? []
      : [
          refuse({
            allowed: `${String(pixels / scale)}, from pixels and density`,
            document,
            keys: ['units', side, 'value'],
          }),
        ];
  });

interface ScreensOfDevices {
  /** The file that says what each kind of device chooses. */
  readonly entry: Document;
  readonly screens: readonly ScreenInFile[];
}

const checkDevices = (
  documents: ReadonlyMap<string, Document>,
  { entry, screens }: ScreensOfDevices,
): readonly Finding[] => {
  const list = documents.get(PREVIEWS);
  if (list === undefined) {
    throw new Error(`${PREVIEWS}: is missing`);
  }
  const devices = [...documents.values()].filter(({ name }) => name.startsWith(DEVICES));
  const levels = new Map<string, string>();
  const ofDevices = devices.flatMap((document) => {
    const { kind, level } = asRecord(document.value);
    const id = `${String(kind)} ${String(level)}`;
    const first = levels.get(id);
    levels.set(id, document.name);
    return [
      ...checkUnits(document),
      ...(first === undefined
        ? []
        : [refuse({ allowed: `a level that ${first} does not have already`, document, keys: ['level'] })]),
    ];
  });
  return [...ofDevices, ...checkScreens(screens, list, entry)];
};

export { checkDevices };
