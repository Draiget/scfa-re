// The map of the preview's room: the one chosen there, until the viewer asks for another number of places.
import { useCallback, useState } from 'preact/hooks';
import { mapForPlaces } from '#catalogue/rooms/demo-maps.ts';
import { idOf, mapOf } from './shown-maps.ts';

interface MapOfRoom {
  readonly chosen: string;
  /** How many places the chosen map has; nothing while nobody chose one. */
  readonly onMap: number | undefined;
  readonly toMap: (id: string) => void;
}

/** `places`: as many as the viewer asks for. */
const useMapOfRoom = (places: number): MapOfRoom => {
  const [held, setHeld] = useState<{ readonly id: string; readonly places: number }>();
  const toMap = useCallback(
    (id: string): void => {
      setHeld({ id, places });
    },
    [places],
  );
  return held?.places === places
    ? { chosen: held.id, onMap: mapOf(held.id).places.length, toMap }
    : { chosen: idOf(mapForPlaces(places)), onMap: undefined, toMap };
};

export { useMapOfRoom };
export type { MapOfRoom };
