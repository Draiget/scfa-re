// Avatar: the picture of a player, or a quiet stand-in where there is none, in one square that never moves.
import type { JSX } from 'preact';
import type { AvatarProperties } from '#generated/primitives/graphics/avatar.ts';
import styles from './avatar.module.css';

const Avatar = ({ name, picture }: AvatarProperties): JSX.Element => (
  <span class={styles['frame']}>
    {picture === undefined ? (
      <span aria-hidden="true" class={styles['stand-in']}>
        {name.charAt(0).toUpperCase()}
      </span>
    ) : (
      <img alt="" class={styles['picture']} src={picture} />
    )}
  </span>
);

export { Avatar };
