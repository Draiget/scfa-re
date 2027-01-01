// The battle behind the menu of the preview: a film of our own game over a still of it. Where the film is missing or
// Cannot be played, the still is what is seen. On a very wide screen it stays in the middle and goes on mirrored beside it.
import type { JSX } from 'preact';
import { useCallback, useState } from 'preact/hooks';
import battle from '#images/battle-clear-day.jpg';
import styles from './demo-menu.module.css';
import { BattleFilm } from './battle-film.tsx';
import { FILMS } from './films.ts';
import type { Film } from './films.ts';
import { useLessMotion } from './less-motion.ts';
import { useMirrors } from './mirrors.ts';

interface Around {
  readonly films?: readonly Film[];
  readonly sides?: 'alone' | 'mirrored';
}

const DemoBattle = ({ films = FILMS, sides = 'alone' }: Around): JSX.Element => {
  const isStill = useLessMotion();
  const [plays, setPlays] = useState(false);
  const show = useCallback((): void => {
    setPlays(true);
  }, []);
  const isMirrored = sides === 'mirrored';
  const field = useMirrors(isMirrored, plays);
  return (
    <div class={styles['field']} data-sides={sides} ref={field}>
      {isMirrored && <canvas class={styles['side']} />}
      <div class={styles['middle']}>
        <img alt="" class={styles['battle']} decoding="sync" src={battle} />
        {!isStill && <BattleFilm films={films} onPlays={show} plays={plays} />}
      </div>
      {isMirrored && <canvas class={styles['side']} />}
    </div>
  );
};

export { DemoBattle };
