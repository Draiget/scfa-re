// A key that is pressed while somebody writes or chooses belongs to the field, and one with another key to the browser.
import type { Press } from '#preview/use-key.ts';

const FIELDS = 'input, select, textarea, [contenteditable]';

const isWriting = ({ altKey, ctrlKey, metaKey, target }: Readonly<Press>): boolean =>
  altKey || ctrlKey || metaKey || (target instanceof Element && target.closest(FIELDS) !== null);

export { isWriting };
