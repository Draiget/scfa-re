// MapPicture: the square of the map, with the signs of its deposits and the marks of its places on it.
// Whoever places it gives the picture, where each sign lies and where each place begins, as shares of the map, and which
// Part of the map is seen; this part draws it, and keeps the signs, the marks and its own square as large as they are.
import type { JSX } from 'preact';
import { useCallback, useState } from 'preact/hooks';
import { first } from '#generated/widgets/maps/map-picture.ts';
import type { MapPictureProperties } from '#generated/widgets/maps/map-picture.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Icon } from '#parts/primitives/graphics/icon/icon.tsx';
import { MapLayers } from './map-layers.tsx';
import type { LayersProperties } from './map-layers.tsx';
import styles from './map-picture.module.css';

type Around = LayersProperties & Omit<MapPictureProperties, 'onChoose'>;

const MapPicture = (given: Around): JSX.Element => {
  const { finds, name, onChoose, onRetry, onWhole, picture, smallPicture, starts } = given;
  const { state = first.state, view, words, zoomed = first.zoomed } = given;
  // The picture that did not come is missing, whoever placed it: waiting for it would never end.
  const [failed, setFailed] = useState<string>();
  const [again, setAgain] = useState(0);
  const onFail = useCallback((): void => {
    setFailed(picture);
  }, [picture]);
  const onRetryAgain = useCallback((): void => {
    setFailed(undefined);
    setAgain((count) => count + 1);
    onRetry();
  }, [onRetry]);
  const shown = failed !== undefined && failed === picture ? 'missing' : state;
  return (
    <div class={styles['frame']} data-state={shown} data-zoomed={zoomed || undefined}>
      <MapLayers
        finds={finds}
        onChoose={onChoose}
        onFail={onFail}
        picture={picture}
        retry={again}
        smallPicture={smallPicture}
        starts={starts}
        view={view}
        words={words}
      />
      {picture !== undefined && shown !== 'missing' && (
        <span aria-hidden="true" class={styles['sweep']} data-light key={`${picture}:${String(again)}`} />
      )}
      {shown === 'missing' && (
        <div class={styles['fail']}>
          <Icon sign="map" size="large" />
          {name !== undefined && <span>{name}</span>}
          <span>{texts['maps/missing']}</span>
          <Button label={texts['actions/try-again']} onActivate={onRetryAgain} />
        </div>
      )}
      <span class={styles['whole']}>
        <Button disabled={!zoomed} label={texts['actions/whole-map']} onActivate={onWhole} size="small" />
      </span>
    </div>
  );
};

export { MapPicture };
export type { Find } from '#parts/components/data-display/map-sketch/map-sketch.tsx';
export type { Start } from './map-starts.tsx';
