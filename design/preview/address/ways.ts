// How a link inside the viewer finds its address, and how it opens: every link keeps the options that stand now.
import { createContext } from 'preact';
import type { Options } from './address.ts';

interface Ways {
  /** Opens the page that an address names. */
  readonly go: (href: string) => void;
  /** The address of a page, with own answers of it where they are given. */
  readonly hrefOf: (path: string, own?: Options) => string;
}

const WaysOfViewer = createContext<Ways>({
  go: (href) => {
    location.assign(href);
  },
  hrefOf: (path) => path,
});

export { WaysOfViewer };
export type { Ways };
