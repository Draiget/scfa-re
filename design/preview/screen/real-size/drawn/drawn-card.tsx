// A bank card, drawn so many page pixels wide.
import type { JSX } from 'preact';
import { CARD } from '#preview/screen/real-size/reckoned/sizes.ts';

const DrawnCard = ({ wide }: { readonly wide: number }): JSX.Element => (
  <svg
    aria-hidden="true"
    class="preview-card"
    height={(wide * CARD.down) / CARD.across}
    viewBox="0 0 85.6 53.98"
    width={wide}
  >
    <rect class="preview-card-edge" height="53.98" rx="3.18" width="85.6" />
    <rect class="preview-card-chip" height="9" rx="1.5" width="11.5" x="10" y="19" />
    <path class="preview-card-lines" d="M10 37h40M10 44h24" />
  </svg>
);

export { DrawnCard };
