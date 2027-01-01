// The battle behind the menu of the preview: a film of our own game over a still of it. Where the film is missing or
// Cannot be played, the still is what is seen.
import type { JSX } from 'preact';
import { useCallback, useState } from 'preact/hooks';
import battle from '#images/battle-clear-day.jpg';
import styles from './demo-menu.module.css';
import { FILMS } from './films.ts';
import type { Film } from './films.ts';
import { useLessMotion } from './less-motion.ts';

interface Around {
  readonly films?: readonly Film[];
}

const DemoBattle = ({ films = FILMS }: Around): JSX.Element => {
  const isStill = useLessMotion();
  const [plays, setPlays] = useState(false);
  const show = useCallback((): void => {
    setPlays(true);
  }, []);
  return (
    <>
      <img alt="" class={styles['battle']} src={battle} />
      {!isStill && (
        <video
          autoPlay
          class={styles['film']}
          data-plays={plays || undefined}
          loop
          muted
          onPlaying={show}
          playsInline
          preload="auto"
        >
          {films.map(({ src, type }) => (
            <source key={src} src={src} type={type} />
          ))}
        </video>
      )}
    </>
  );
};

export { DemoBattle };
