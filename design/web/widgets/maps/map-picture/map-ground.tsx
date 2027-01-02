// MapGround: the picture of the map. The browser unpacks it beside its other work, so that no frame waits for it. The first
// One comes softly over the ground of the square, or at once where the browser has it. One that follows takes the place of
// The one before when all of it is there.
import type { JSX } from 'preact';
import { useCallback, useLayoutEffect, useRef, useState } from 'preact/hooks';
import styles from './map-picture.module.css';

interface Around {
  /** It is there, and is seen. */
  readonly isCome: boolean;
  /** There is none under it, so it comes softly. */
  readonly isFirst: boolean;
  /** Called with the picture when it can be drawn at once. */
  readonly onCome: (picture: string) => void;
  /** What to say where the picture did not come. */
  readonly onFail?: (() => void) | undefined;
  readonly picture: string;
}

const WHOLE = '100%';

const MapGround = ({ isCome, isFirst, onCome, onFail, picture }: Around): JSX.Element => {
  const image = useRef<HTMLImageElement>(null);
  const [isSoft, setSoft] = useState(false);
  const look = isCome ? [styles['picture'], isSoft ? styles['soft'] : ''] : [styles['picture'], styles['waiting']];
  useLayoutEffect(() => {
    if (image.current?.complete === true && image.current.naturalWidth > 0) {
      onCome(picture);
    }
  }, [onCome, picture]);
  const unpackingRef = useRef<Promise<void>>(undefined);
  const onLoad = useCallback((): void => {
    const unpack = async (): Promise<void> => {
      try {
        await image.current?.decode();
      } catch {
        // What cannot be unpacked beforehand is unpacked when it is drawn.
      }
      setSoft(isFirst);
      onCome(picture);
    };
    unpackingRef.current = unpack();
  }, [isFirst, onCome, picture]);
  return (
    <foreignObject height={WHOLE} width={WHOLE}>
      <img alt="" class={look.join(' ')} decoding="async" onError={onFail} onLoad={onLoad} ref={image} src={picture} />
    </foreignObject>
  );
};

export { MapGround };
