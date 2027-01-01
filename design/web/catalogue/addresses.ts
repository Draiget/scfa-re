// The address of every page of the catalogue, read by the build, which has no browser.
import { addressesOf } from '@scfa-design/preview/addresses';
import { design } from './design.ts';

const addresses = addressesOf(design);

export { addresses };
