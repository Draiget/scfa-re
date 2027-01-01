// MapLand: the pictures of the map from below: the one that is seen, and over it the one that comes.
import type { JSX } from 'preact';
import { MapGround } from './map-ground.tsx';

interface Around {
  readonly onCome: (picture: string) => void;
  readonly onFail: () => void;
  readonly pictures: readonly { readonly isCome: boolean; readonly picture: string }[];
  /** Which try this is: a picture that did not come is asked for anew. */
  readonly retry: number | undefined;
}

const MapLand = ({ onCome, onFail, pictures, retry = 0 }: Around): JSX.Element => (
  <>
    {pictures.map(({ isCome, picture }, above) => (
      <MapGround
        isCome={isCome}
        isFirst={above === 0}
        key={`${picture}:${String(retry)}`}
        onCome={onCome}
        onFail={onFail}
        picture={picture}
      />
    ))}
  </>
);

export { MapLand };
