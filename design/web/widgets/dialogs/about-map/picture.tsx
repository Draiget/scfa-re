// Picture: the whole map in a square, with its deposits where they are wanted and the numbers of its places.
import { h } from 'preact';
import type { ComponentProps, JSX } from 'preact';
import { MapSketch } from '#parts/components/data-display/map-sketch/map-sketch.tsx';
import { Panel } from '#parts/primitives/surfaces/panel/panel.tsx';
import styles from './about-map.module.css';

type Sketch = ComponentProps<typeof MapSketch>;

interface Around extends Omit<Sketch, 'size'> {
  /** The name of the map. */
  readonly name: string;
  /** How large the signs on it stand. */
  readonly size: NonNullable<Sketch['size']>;
}

const Picture = ({ finds, name, picture, size, starts }: Around): JSX.Element => {
  const sketch: JSX.Element = h(MapSketch, { finds, picture, size, starts });
  return (
    <div class={styles['picture']}>
      <Panel label={name}>
        <div class={styles['whole']}>{sketch}</div>
      </Panel>
    </div>
  );
};

export { Picture };
