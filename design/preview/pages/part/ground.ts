// The ground on which parts stand: it bears every choice of the toolbar, so that the design's values for them hold on it,
// And is no wider than the picked screen.
import { h } from 'preact';
import type { JSX, VNode } from 'preact';
import type { ShownPart } from '#preview/design.ts';
import { withoutRealSize } from '#preview/screen/real-size/viewer/real-size-options.ts';
import { SCREEN, shownWith } from '#preview/screen/screen-option.ts';
import type { Screen } from '#preview/screen/screens.ts';
import { usePickedScreen } from '#preview/screen/this-screen/use-this-screen.ts';

interface GroundProperties {
  readonly children: VNode | readonly VNode[];
  /** The ground of the design, and what the viewer adds. */
  readonly class: string;
  readonly layout: ShownPart['layout'];
  readonly options: Readonly<Record<string, string>>;
  readonly sizes: readonly Screen[];
}

const Ground = ({ children, class: look, layout, options, sizes }: GroundProperties): JSX.Element => {
  const { id } = usePickedScreen(sizes, options);
  return h(
    'div',
    {
      ...shownWith({ ...withoutRealSize(options), [SCREEN]: id }, sizes),
      class: `preview-ground ${look}`,
      'data-layout': layout,
      'data-screen': options[SCREEN],
    },
    children,
  );
};

export { Ground };
