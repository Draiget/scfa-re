// ChatLine: one line of the room's chat. A player's name stands in its colour; the room itself has none.
import type { JSX } from 'preact';
import type { ChatLineProperties } from '#generated/components/data-display/chat-line.ts';
import styles from './chat-line.module.css';

const ChatLine = ({ colour, name, text }: ChatLineProperties): JSX.Element => (
  <p class={styles['frame']} data-player={colour}>
    {name === undefined ? (
      <span class={styles['room']}>{text}</span>
    ) : (
      <>
        <span class={styles['name']}>{name}</span> {text}
      </>
    )}
  </p>
);

export { ChatLine };
