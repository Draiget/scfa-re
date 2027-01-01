// NoticeItem: one line of the bell list. Where the notice offers something to do, its button stands at the end.
import type { JSX } from 'preact';
import type { NoticeItemProperties } from '#generated/components/data-display/notice-item.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import styles from './notice-item.module.css';

const NoticeItem = ({ action, onActivate, text, title }: NoticeItemProperties): JSX.Element => (
  <div class={styles['frame']}>
    <span class={styles['words']}>
      <span class={styles['title']} title={title}>
        {title}
      </span>
      {text !== undefined && (
        <span class={styles['text']} title={text}>
          {text}
        </span>
      )}
    </span>
    {action !== undefined && <Button label={action} onActivate={onActivate} size="small" />}
  </div>
);

export { NoticeItem };
