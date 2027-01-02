// What is open on a screen, such as a page over the room or the panel on one of its places, as an option of the address. The
// Screen gives the names and says when one opens or closes; the viewer only holds the one that is open.
import type { Option } from '#preview/address/address.ts';
import type { Mode } from '#preview/design.ts';
import { NOTHING } from '#preview/screen/shows.ts';

const OPENED = 'opened';
const NAME = /^[a-z0-9-]+(?:\.[a-z0-9-]+)*$/u;

/** `modes` are those of the screen, which may say what can be open on it. */
const openedOption = (modes: readonly Mode[]): Option => ({
  allows: (written) => NAME.test(written),
  answers: modes.find(({ id }) => id === OPENED)?.answers.map(({ id }) => id) ?? [NOTHING],
  id: OPENED,
  isOfPage: true,
  isStep: true,
});

export { OPENED, openedOption };
