// Facts: what is counted and set of the map, each after its name.
import { Fragment } from 'preact';
import type { JSX } from 'preact';
import type { AboutMapProperties } from '#generated/widgets/dialogs/about-map.ts';
import { texts } from '#generated/foundations/values.ts';
import styles from './about-map.module.css';

type Around = Pick<
  AboutMapProperties,
  'hydrocarbon' | 'kind' | 'mass' | 'missingAt' | 'places' | 'timeOfDay' | 'weather'
>;

const Facts = ({ hydrocarbon = 0, kind, mass, missingAt, places, timeOfDay, weather }: Around): JSX.Element => {
  const facts = [
    { name: texts['maps/places'], value: places },
    { name: texts['maps/mass'], value: mass },
    { name: texts['maps/hydrocarbon'], value: hydrocarbon },
    { name: texts['maps/version'], value: texts['maps/newest'] },
    { name: texts['maps/kind'], value: kind },
    { name: texts['maps/weather'], value: weather },
    { name: texts['maps/time-of-day'], value: timeOfDay },
    { name: texts['maps/missing-at'], value: missingAt ?? texts['maps/nobody'] },
  ];
  return (
    <dl class={styles['facts']}>
      {facts.map(({ name, value }) => (
        <Fragment key={name}>
          <dt class={styles['name']}>{name}</dt>
          <dd class={styles['value']}>{value}</dd>
        </Fragment>
      ))}
    </dl>
  );
};

export { Facts };
