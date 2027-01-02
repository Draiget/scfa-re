// MapTools: where the players begin, and Change map. Each in words, and where there is no room for both, Change map alone.
import type { JSX } from 'preact';
import { first } from '#generated/components/data-display/map-info.ts';
import type { MapInfoProperties } from '#generated/components/data-display/map-info.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';

type Around = Pick<MapInfoProperties, 'onChange' | 'onSpawn' | 'room' | 'spawn'>;

const MapTools = ({ onChange, onSpawn, room = first.room, spawn }: Around): JSX.Element => (
  <>
    {room !== 'bare' && <Button kind="quiet" label={texts['maps/spawn']} note={spawn} onActivate={onSpawn} />}
    <Button
      label={texts['maps/change']}
      onActivate={onChange}
      sign={room === 'wide' || room === 'middle' ? 'map' : undefined}
    />
  </>
);

export { MapTools };
