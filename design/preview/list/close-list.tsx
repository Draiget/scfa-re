// The button that closes the list of the pages.
import type { JSX } from 'preact';

const CloseList = ({ onClose }: { readonly onClose: () => void }): JSX.Element => (
  <button
    aria-label="Close the list"
    class="preview-quiet"
    data-sign
    onClick={onClose}
    title="Close the list"
    type="button"
  >
    <svg aria-hidden="true" class="preview-sign" viewBox="0 0 16 16">
      <path class="preview-sign-line" d="M3 3l10 10M13 3L3 13" />
    </svg>
  </button>
);

export { CloseList };
