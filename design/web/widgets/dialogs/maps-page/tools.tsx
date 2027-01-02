// Tools: the search, what the maps are narrowed by, and, at the end of the row, a map drawn by lot and the chosen maps.
import type { JSX } from 'preact';
import { first } from '#generated/widgets/dialogs/maps-page.ts';
import type { MapsPageProperties } from '#generated/widgets/dialogs/maps-page.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Field } from '#parts/components/input/field/field.tsx';
import { ChoiceButton } from '#parts/components/selection/choice-button/choice-button.tsx';
import { Segments } from '#parts/components/selection/segments/segments.tsx';
import { KINDS, placesIn, sizesIn } from './narrowed-by.ts';
import styles from './maps-page.module.css';

type Named = Pick<
  MapsPageProperties,
  'ai' | 'form' | 'older' | 'onAi' | 'onChosen' | 'onOlder' | 'onRandom' | 'places' | 'size'
>;

interface Around extends Named {
  /** Whether the maps come with the game or were made by players: all, official or custom. */
  readonly kind: string;
  /** Called with the kind chosen, so whoever placed the page sets it. */
  readonly onKind: (value: string) => void;
  /** Called with the number of places chosen, as written, so whoever placed the page sets it. */
  readonly onPlaces: (value: string) => void;
  /** Called with the new words of the search on each keystroke. */
  readonly onSearch: (text: string) => void;
  /** Called with the size chosen, as written, so whoever placed the page sets it. */
  readonly onSize: (value: string) => void;
  /** The search as written. */
  readonly search: string;
}

const Tools = (given: Around): JSX.Element => {
  const { ai = first.ai, form = first.form, kind, older = first.older, places, search, size } = given;
  const { onAi, onChosen, onKind, onOlder, onPlaces, onRandom, onSearch, onSize } = given;
  const isLow = form === 'flat';
  return (
    <>
      <span class={styles['search']} data-form={form}>
        <Field
          hint={texts[isLow ? 'maps/search' : 'samples/search-map']}
          label={texts['samples/search-map']}
          onChange={onSearch}
          value={search}
        />
      </span>
      <span class={styles['rest']} data-form={form}>
        <Segments label={texts['maps/places']} onChoose={onPlaces} value={String(places)} values={placesIn(isLow)} />
        <ChoiceButton choices={sizesIn(size)} label={texts['maps/size-caption']} onChoose={onSize} />
        <Segments label={texts['maps/kind']} onChoose={onKind} value={kind} values={KINDS} />
        <Button label={texts['maps/for-ai']} lit={ai} onActivate={onAi} />
        <Button label={texts['maps/older-versions']} lit={older} onActivate={onOlder} />
        <span class={styles['room']} />
        <Button label={texts['maps/random-map']} onActivate={onRandom} sign="again" />
        <Button kind="quiet" label={texts['maps/chosen']} onActivate={onChosen} sign="star" />
      </span>
    </>
  );
};

export { Tools };
