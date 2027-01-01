// Detail: what is known of the map, beside its picture.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { FactRow } from '#parts/components/data-display/fact-row/fact-row.tsx';
import { Tick } from '#parts/components/selection/tick/tick.tsx';
import styles from './about-map.module.css';

const ZERO = 0;

interface Around {
  /** One sentence of what the map is. */
  readonly about?: string | undefined;
  /** The deposits are shown on the picture. */
  readonly finds: boolean;
  /** How many hydrocarbon deposits the map has. */
  readonly hydrocarbon?: number | undefined;
  /** Whether the map comes with the game or was made by players, in words. */
  readonly kind: string;
  /** How many mass deposits the map has. */
  readonly mass: number;
  /** The players who have not got this map, in words. */
  readonly missingAt?: string | undefined;
  /** Called when another map is asked for. */
  readonly onChange: () => void;
  /** Called when the deposits are asked to be shown or not. */
  readonly onFinds: () => void;
  /** Called when the weather and the time of day are asked for. */
  readonly onWeather: () => void;
  /** How many places the map has. */
  readonly places: number;
  /** The player is a guest and cannot change the map. */
  readonly still: boolean;
  /** The light of the day everyone sees in this game, in words. */
  readonly timeOfDay: string;
  /** The weather everyone sees in this game, in words. */
  readonly weather: string;
}

const Detail = ({
  about,
  finds,
  hydrocarbon,
  kind,
  mass,
  missingAt,
  onChange,
  onFinds,
  onWeather,
  places,
  still,
  timeOfDay,
  weather,
}: Around): JSX.Element => (
  <div class={styles['detail']}>
    {about !== undefined && (
      <p class={styles['about']} title={about}>
        {about}
      </p>
    )}
    <div class={styles['facts']}>
      <FactRow caption={texts['maps/places']} value={String(places)} />
      <FactRow caption={texts['players/mass-deposits']} value={String(mass)} />
      <FactRow caption={texts['players/hydrocarbon-deposits']} value={String(hydrocarbon ?? ZERO)} />
      <FactRow caption={texts['maps/version']} value={texts['maps/newest']} />
      <FactRow caption={texts['maps/kind']} value={kind} />
      <FactRow caption={texts['maps/weather']} value={weather} />
      <FactRow caption={texts['maps/time-of-day']} value={timeOfDay} />
      <FactRow caption={texts['maps/missing-at']} value={missingAt ?? texts['maps/nobody']} />
    </div>
    <span class={styles['cell']}>
      <Tick label={texts['maps/show-finds']} on={finds} onToggle={onFinds} />
      <span class={styles['words']} title={texts['maps/show-finds']}>
        {texts['maps/show-finds']}
      </span>
    </span>
    {!still && (
      <span class={styles['actions']}>
        <Button label={texts['maps/change']} onActivate={onChange} sign="map" />
        <Button label={texts['maps/weather-and-time']} onActivate={onWeather} sign="cog" />
      </span>
    )}
  </div>
);

export { Detail };
