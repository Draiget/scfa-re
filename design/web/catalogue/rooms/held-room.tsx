// The room with no viewer around it, for the tests: it holds by itself what is open on it.
import { h } from 'preact';
import type { JSX } from 'preact';
import { useHeldOpening } from '#catalogue/opened.ts';
import { DemoRoom } from './demo-room.tsx';
import type { Look } from './demo-room.tsx';

interface Given extends Look {
  /** What is open at first. */
  readonly opens?: string;
}

const HeldRoom = ({ opens, ...look }: Given): JSX.Element => h(DemoRoom, { ...look, ...useHeldOpening(opens) });

export { HeldRoom };
