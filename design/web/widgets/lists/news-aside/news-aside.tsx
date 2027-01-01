// NewsAside: what is new, at the side of the page, and the game that one of the news was in.
import type { JSX } from 'preact';
import type { NewsAsideProperties } from '#generated/widgets/lists/news-aside.ts';
import { Panel } from '#parts/primitives/surfaces/panel/panel.tsx';
import { Title } from '#parts/components/data-display/title/title.tsx';
import { NewsItem } from './news-item.tsx';
import styles from './news-aside.module.css';

interface Entry {
  /** What can be done about this news, in words. Without it nothing can be pressed here. */
  readonly action?: string | undefined;
  /** The game that this news was in. Without it the news is about no one game. */
  readonly game?: string | undefined;
  readonly text?: string | undefined;
  readonly title: string;
  readonly value: string;
}

type Around = Omit<NewsAsideProperties, 'onChoose'> & {
  /** The news, newest first. */
  readonly items: readonly Entry[];
  /** Called with the news that was chosen, so whoever placed the aside does what it offers. */
  readonly onChoose: (value: string) => void;
};

interface ListGiven {
  /** The news, newest first. */
  readonly items: readonly Entry[];
  /** Called with the news that was chosen, so whoever placed the aside does what it offers. */
  readonly onChoose: (value: string) => void;
}

const listShown = ({ items, onChoose }: ListGiven): JSX.Element => (
  <ul class={styles['list']}>
    {items.map((entry) => (
      <NewsItem
        action={entry.action}
        game={entry.game}
        key={entry.value}
        onChoose={onChoose}
        text={entry.text}
        title={entry.title}
        value={entry.value}
      />
    ))}
  </ul>
);

const NewsAside = (given: Around): JSX.Element => {
  const { headline, items, onChoose } = given;
  return (
    <Panel label={headline}>
      <div class={styles['frame']}>
        <Title text={headline} />
        {listShown({ items, onChoose })}
      </div>
    </Panel>
  );
};

export { NewsAside };
export type { Entry };
