// The eye in a closed screen: one press opens the screen itself, without a further press.
import type { JSX } from 'preact';
import { PageLink } from '#preview/address/page-link.tsx';
import { SCREENS } from '#preview/list/entries.ts';

const OPEN_SCREEN = 'Open this screen';

const MapEye = ({ screenId }: { readonly screenId: string }): JSX.Element => (
  <PageLink class="preview-map-eye" label={OPEN_SCREEN} path={`${SCREENS}/${screenId}`}>
    <svg aria-hidden="true" class="preview-map-eye-icon" viewBox="0 0 16 16">
      <title>{OPEN_SCREEN}</title>
      <path d="M1 8c2.5-4 11.5-4 14 0-2.5 4-11.5 4-14 0Z" />
      <circle cx="8" cy="8" r="2.5" />
    </svg>
  </PageLink>
);

export { MapEye };
