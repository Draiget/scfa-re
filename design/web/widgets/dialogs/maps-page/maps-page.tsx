// MapsPage: the maps to choose from over the whole room, where the map of the room is too small to choose in its place.
import { h } from 'preact';
import type { ComponentProps, JSX } from 'preact';
import { first } from '#generated/widgets/dialogs/maps-page.ts';
import type { MapsPageProperties } from '#generated/widgets/dialogs/maps-page.ts';
import { texts } from '#generated/foundations/values.ts';
import { FullPage } from '#parts/components/overlays/full-page/full-page.tsx';
import { MapGrid } from '#parts/components/selection/map-grid/map-grid.tsx';
import type { ShownMap } from '#parts/components/selection/map-grid/map-choice.ts';
import { filled } from '#parts/foundations/words/words.ts';
import { Tools } from './tools.tsx';

type Narrowing = ComponentProps<typeof Tools>;

interface Around extends Narrowing, Pick<MapsPageProperties, 'leaving' | 'onClose' | 'onShowAll' | 'total'> {
  /** The map in use, by its own name for it. */
  readonly chosen: string;
  /** The maps that the search and the filters leave, in their order. */
  readonly maps: readonly ShownMap[];
  /** Called with the map that is wanted, by its own name for it. */
  readonly onChoose: (id: string) => void;
  /** The page has gone back to the room: whoever placed it takes it away. */
  readonly onLeft: () => void;
}

/** How wide the pictures are at least on a screen of a form. */
const CARDS = { flat: 'low', tall: 'large' } as const;

const MapsPage = (given: Around): JSX.Element => {
  const {
    chosen,
    form = first.form,
    leaving = first.leaving,
    maps,
    onChoose,
    onClose,
    onLeft,
    onShowAll,
    total,
  } = given;
  const tools: JSX.Element = h(Tools, given);
  return (
    <FullPage
      leaving={leaving}
      low={form === 'flat'}
      note={filled(texts['maps/last-played-first'], { shown: maps.length, total })}
      onClose={onClose}
      onLeft={onLeft}
      title={texts['maps/title']}
      tools={tools}
    >
      <MapGrid cards={CARDS[form]} chosen={chosen} maps={maps} onChoose={onChoose} onShowAll={onShowAll} />
    </FullPage>
  );
};

export { MapsPage };
