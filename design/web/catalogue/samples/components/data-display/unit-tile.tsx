// The tile of a unit: its picture is the address of a file, which no word of the source can say.
import { CATALOGUE_DEMO } from '#catalogue/rooms/demo-units.ts';
import type { Sample } from '#catalogue/sample.ts';

const sample: Sample = { given: { picture: CATALOGUE_DEMO.units.find(({ name }) => name === 'Titan')?.picture } };

export { sample };
