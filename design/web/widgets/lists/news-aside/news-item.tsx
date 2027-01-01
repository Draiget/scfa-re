// NewsItem: one piece of news in NewsAside, and the game that it was in.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { Button } from '#parts/components/actions/button/button.tsx';
import styles from './news-aside.module.css';

interface Around {
  /** What can be done about this news, in words. Without it nothing can be pressed here. */
  readonly action?: string | undefined;
  /** The game that this news was in. Without it the news is about no one game. */
  readonly game?: string | undefined;
  /** Called with this news, so whoever placed the aside does what it offers. */
  readonly onChoose: (value: string) => void;
  readonly text?: string | undefined;
  readonly title: string;
  readonly value: string;
}

const NewsItem = ({ action, game, onChoose, text, title, value }: Around): JSX.Element => {
  const choose = useCallback((): void => {
    onChoose(value);
  }, [onChoose, value]);
  return (
    <li class={styles['item']}>
      <span class={styles['title']} title={title}>
        {title}
      </span>
      {text !== undefined && (
        <span class={styles['text']} title={text}>
          {text}
        </span>
      )}
      {game !== undefined && (
        <span class={styles['game']} title={game}>
          {game}
        </span>
      )}
      {action !== undefined && <Button kind="plain" label={action} onActivate={choose} size="small" />}
    </li>
  );
};

export { NewsItem };
