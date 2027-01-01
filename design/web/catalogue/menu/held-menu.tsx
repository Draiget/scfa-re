// The menu with no viewer around it, for the tests: it holds by itself what is open on it.
import { h } from 'preact';
import type { ComponentProps, JSX } from 'preact';
import { useHeldOpening } from '#catalogue/opened.ts';
import type { Opening } from '#catalogue/opened.ts';
import { DemoMenu } from './demo-menu.tsx';

interface Given extends Omit<ComponentProps<typeof DemoMenu>, keyof Opening> {
  /** What is open at first. */
  readonly opens?: string | undefined;
}

const HeldMenu = ({ opens, ...look }: Given): JSX.Element => h(DemoMenu, { ...look, ...useHeldOpening(opens) });

export { HeldMenu };
