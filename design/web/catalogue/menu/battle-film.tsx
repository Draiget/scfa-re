// The film of the battle over its still.
import type { JSX } from 'preact';
import styles from './demo-menu.module.css';
import type { Film } from './films.ts';

interface Shown {
  readonly films: readonly Film[];
  readonly onPlays: () => void;
  readonly plays: boolean;
}

const BattleFilm = ({ films, onPlays, plays }: Shown): JSX.Element => (
  <video
    autoPlay
    class={styles['film']}
    data-plays={plays || undefined}
    loop
    muted
    onPlaying={onPlays}
    playsInline
    preload="auto"
  >
    {films.map(({ src, type }) => (
      <source key={src} src={src} type={type} />
    ))}
  </video>
);

export { BattleFilm };
