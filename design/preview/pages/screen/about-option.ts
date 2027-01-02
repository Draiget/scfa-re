// Whether the panel about a screen is open, as an option of the address, which another screen does not take over.
import type { Option } from '#preview/address/address.ts';

const ABOUT = 'about';
const CLOSED = 'closed';
const OPEN = 'open';

const ABOUT_OPTION: Option = { answers: [CLOSED, OPEN], id: ABOUT, isOfPage: true };

export { ABOUT, ABOUT_OPTION, CLOSED, OPEN };
