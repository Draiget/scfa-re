// MapFilters: narrows the maps by places, size and kind, with two ticks more. Every choice counts at once.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import { first } from '#generated/widgets/dialogs/map-filters.ts';
import type { MapFiltersProperties } from '#generated/widgets/dialogs/map-filters.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { Groups } from './groups.tsx';
import styles from './map-filters.module.css';

const ZERO = 0;
const TWO = 2;
const FIVE = 5;
const SIX = 6;
const EIGHT = 8;
const SIXTEEN = 16;

/** The numbers of places a map can be narrowed by, nothing first. */
const PLACES: readonly number[] = Array.from({ length: EIGHT }, (_none, index) =>
  index === EIGHT - 1 ? SIXTEEN : index * TWO,
);
/** The sizes, in kilometres, a map can be narrowed by, nothing first. */
const SIZES: readonly number[] = Array.from({ length: SIX }, (_none, index) =>
  index === ZERO ? ZERO : FIVE * TWO ** (index - 1),
);

/** The word of a number, with nothing standing for every number. */
const wordOf = (number: number): string => (number === ZERO ? texts['menu-games/kind-all'] : String(number));

interface Segment {
  readonly label: string;
  readonly value: string;
}

type Around = Omit<MapFiltersProperties, 'onKind' | 'onPlaces' | 'onSize'> & {
  /** Whether the maps come with the game or were made by players: all, official or custom. */
  readonly kind: string;
  /** Called with the kind chosen, so whoever placed the window sets it. */
  readonly onKind: (value: string) => void;
  /** Called with the number of places chosen, as written, so whoever placed the window sets it. */
  readonly onPlaces: (value: string) => void;
  /** Called with the size chosen, as written, so whoever placed the window sets it. */
  readonly onSize: (value: string) => void;
};

const MapFilters = (given: Around): JSX.Element => {
  const {
    ai = first.ai,
    kind,
    older = first.older,
    onAi,
    onChosen,
    onClear,
    onClose,
    onKind,
    onOlder,
    onPlaces,
    onSize,
    places,
    size,
  } = given;
  const placesValues = useMemo(
    (): readonly Segment[] => PLACES.map((number) => ({ label: wordOf(number), value: String(number) })),
    [],
  );
  const sizesValues = useMemo(
    (): readonly Segment[] => SIZES.map((number) => ({ label: wordOf(number), value: String(number) })),
    [],
  );
  const kindValues = useMemo(
    (): readonly Segment[] => [
      { label: texts['menu-games/kind-all'], value: 'all' },
      { label: texts['maps/official'], value: 'official' },
      { label: texts['maps/custom'], value: 'custom' },
    ],
    [],
  );
  const foot = useMemo(
    () => (
      <>
        <span class={styles['aside']}>
          <Button kind="quiet" label={texts['maps/chosen']} onActivate={onChosen} sign="star" size="small" />
        </span>
        <Button label={texts['maps/clear']} onActivate={onClear} size="small" />
      </>
    ),
    [onChosen, onClear],
  );
  return (
    <Window foot={foot} onClose={onClose} title={texts['maps/filters-title']}>
      <div class={styles['body']}>
        <Groups
          ai={ai}
          kind={kind}
          kindValues={kindValues}
          onAi={onAi}
          onKind={onKind}
          onOlder={onOlder}
          onPlaces={onPlaces}
          onSize={onSize}
          older={older}
          places={String(places)}
          placesValues={placesValues}
          size={String(size)}
          sizesValues={sizesValues}
        />
      </div>
    </Window>
  );
};

export { MapFilters };
