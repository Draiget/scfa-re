// A part at work as the picture of a card.
import type { JSX } from 'preact';
import type { Design, ShownPart } from '#preview/design.ts';
import { Ground } from '#preview/pages/part/ground.ts';

interface PartPictureProperties {
  readonly design: Design;
  readonly options: Readonly<Record<string, string>>;
  readonly part: ShownPart;
}

const NOTHING = {};

const PartPicture = ({ design, options, part: { id, layout } }: PartPictureProperties): JSX.Element => (
  <Ground class={design.ground} layout={layout} options={options} sizes={design.sizes}>
    {design.live(id, NOTHING)}
  </Ground>
);

export { PartPicture };
