// Opens the preview of the design at an address, as its page does, for the tests of the whole.
import '#generated/screens.css';
import { showDesign } from '@scfa-design/preview';
import { render } from 'preact';
import { act } from 'preact/test-utils';
import { page } from 'vitest/browser';
import { design } from '#catalogue/design.ts';

const ROOT = new URL('/tried/preview/', location.origin).href;

/** The frames of the screens stay empty: these tests look at what lies around them. */
const AROUND = { ...design, stage: 'about:blank' };

interface Window {
  readonly across: number;
  readonly down: number;
}

const openPreview = async (path: string, { across, down }: Window): Promise<void> => {
  await page.viewport(across, down);
  const base = document.querySelector('base') ?? document.createElement('base');
  base.href = ROOT;
  document.head.append(base);
  history.replaceState(undefined, '', `${ROOT}${path}`);
  const place = document.createElement('div');
  await act(() => {
    // The preview of the test before would go on to hear the keys.
    for (const before of document.body.children) {
      render(undefined, before);
    }
    document.body.replaceChildren(place);
    showDesign(AROUND, place);
  });
};

/** What the address names below the start. */
const addressNow = (): string => location.href.slice(ROOT.length);

export { addressNow, openPreview };
export type { Window };
