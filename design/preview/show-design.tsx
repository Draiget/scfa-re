// The one call that a design makes: the viewer shows it in an element of the page.
import { render } from 'preact';
import type { Design } from './design.ts';
import { Viewer } from './viewer.tsx';

/** Every page of the viewer names the start as its base; read once, as the address changes with each page. */
const showDesign = (design: Design, place: Element): void => {
  render(<Viewer design={design} root={new URL('.', document.baseURI).href} />, place);
};

export { showDesign };
