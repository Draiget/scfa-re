// The order of the parts of a panel. What is given first is used most; the title comes before all of it, or is the furthest from it.
import type { VNode } from 'preact';
import type { SeatPanelProperties } from '#generated/widgets/dialogs/seat-panel.ts';

type Order = NonNullable<SeatPanelProperties['order']>;
type Parts = readonly (VNode | false)[];

/** The same parts, turned round where the panel opens upwards. */
const turned = (parts: Parts, order: Order): Parts => (order === 'near-last' ? parts.toReversed() : parts);

const ordered = (title: VNode, parts: Parts, order: Order): Parts =>
  order === 'title-first' ? [title, ...parts] : turned([...parts, title], order);

export { ordered, turned };
export type { Order, Parts };
