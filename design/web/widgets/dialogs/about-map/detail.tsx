// Detail: what is known of the map, whether its deposits are shown, and the ways to another map and to the weather.
import { h } from 'preact';
import type { JSX } from 'preact';
import { first } from '#generated/widgets/dialogs/about-map.ts';
import type { AboutMapProperties } from '#generated/widgets/dialogs/about-map.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Tick } from '#parts/components/selection/tick/tick.tsx';
import { Facts } from './facts.tsx';
import styles from './about-map.module.css';

type Known = Omit<AboutMapProperties, 'form' | 'leaving' | 'low' | 'name' | 'onClose' | 'size'>;

const Detail = (given: Known): JSX.Element => {
  const facts: JSX.Element = h(Facts, given);
  const { about, finds = first.finds, onChange, onFinds, onWeather, still = first.still } = given;
  return (
    <div class={styles['detail']}>
      {about !== undefined && <p class={styles['about']}>{about}</p>}
      {facts}
      <span class={styles['cell']}>
        <Tick label={texts['maps/show-finds']} on={finds} onToggle={onFinds} />
        <span>{texts['maps/show-finds']}</span>
      </span>
      {!still && (
        <span class={styles['actions']}>
          <Button label={texts['maps/change']} onActivate={onChange} sign="map" />
          <Button label={texts['maps/weather-and-time']} onActivate={onWeather} sign="sun" />
        </span>
      )}
    </div>
  );
};

export { Detail };
export type { Known };
