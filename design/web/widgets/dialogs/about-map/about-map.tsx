// AboutMap: the map in use, large, with all that is known of it and its deposits shown or hidden.
import { h } from 'preact';
import type { ComponentProps, JSX } from 'preact';
import { first } from '#generated/widgets/dialogs/about-map.ts';
import type { AboutMapProperties } from '#generated/widgets/dialogs/about-map.ts';
import { texts } from '#generated/foundations/values.ts';
import { FullPage } from '#parts/components/overlays/full-page/full-page.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { KnownPanel } from './known-panel.tsx';
import { Picture } from './picture.tsx';
import styles from './about-map.module.css';

type Sketch = ComponentProps<typeof Picture>;

interface Around extends AboutMapProperties, Pick<Sketch, 'picture' | 'starts'> {
  /** The deposits of the map. */
  readonly deposits: Sketch['finds'];
  /** The page has gone back to the room: whoever placed it takes it away. */
  readonly onLeft: () => void;
}

const NONE: Sketch['finds'] = [];

const AboutMap = (given: Around): JSX.Element => {
  const { deposits, finds = first.finds, form = first.form, leaving = first.leaving, low = first.low } = given;
  const { name, onClose, onLeft, picture, size, starts } = given;
  // On a small picture the signs of the deposits would cover it.
  const signs = low || form === 'tall' ? 'tile' : 'large';
  const known: JSX.Element = h(KnownPanel, { ...given, finds });
  return (
    <FullPage
      leaving={leaving}
      low={low}
      note={filled(texts['maps/side'], { size })}
      onClose={onClose}
      onLeft={onLeft}
      title={name}
    >
      <div class={styles['body']} data-form={form}>
        <Picture finds={finds ? deposits : NONE} name={name} picture={picture} size={signs} starts={starts} />
        {known}
      </div>
    </FullPage>
  );
};

export { AboutMap };
