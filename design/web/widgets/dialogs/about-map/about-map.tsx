// AboutMap: the map in use, large, with all that is known of it and its deposits shown or hidden.
import type { JSX, VNode } from 'preact';
import { first } from '#generated/widgets/dialogs/about-map.ts';
import type { AboutMapProperties } from '#generated/widgets/dialogs/about-map.ts';
import { texts } from '#generated/foundations/values.ts';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { Detail } from './detail.tsx';
import styles from './about-map.module.css';

interface Around extends AboutMapProperties {
  /** The large picture of the map. Without it its place stands empty. */
  readonly picture?: VNode;
}

const AboutMap = (given: Around): JSX.Element => {
  const {
    about,
    finds = first.finds,
    hydrocarbon,
    kind,
    mass,
    missingAt,
    name,
    onChange,
    onClose,
    onFinds,
    onWeather,
    picture,
    places,
    size,
    still = first.still,
    timeOfDay,
    weather,
  } = given;
  return (
    <Window
      cancel={texts['menu-games/cancel']}
      kind="window"
      onClose={onClose}
      sentence={filled(texts['maps/size'], { places, size })}
      title={name}
    >
      <div class={styles['body']}>
        <span class={styles['picture']}>{picture}</span>
        <Detail
          about={about}
          finds={finds}
          hydrocarbon={hydrocarbon}
          kind={kind}
          mass={mass}
          missingAt={missingAt}
          onChange={onChange}
          onFinds={onFinds}
          onWeather={onWeather}
          places={places}
          still={still}
          timeOfDay={timeOfDay}
          weather={weather}
        />
      </div>
    </Window>
  );
};

export { AboutMap };
