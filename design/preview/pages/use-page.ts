// The page of a design that the address names, and the ways to another one.
import { useCallback } from 'preact/hooks';
import { useAddress } from '#preview/address/use-address.ts';
import type { Design } from '#preview/design.ts';
import { optionsOf, pageOf } from './page-of.ts';
import type { PageOfDesign } from './page-of.ts';
import { pathToday } from './path-of-part.ts';

interface OpenPage extends ReturnType<typeof useAddress> {
  readonly page: PageOfDesign;
}

const usePage = (design: Design, root: string): OpenPage => {
  const known = useCallback((path: string) => optionsOf(design, path), [design]);
  const today = useCallback((path: string) => pathToday(design, path), [design]);
  const open = useAddress({ optionsOf: known, pathToday: today, root });
  return { ...open, page: pageOf(design, open.address.path) };
};

export { usePage };
