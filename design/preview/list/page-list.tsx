// The list at the left: the pages of an area, each in a row of its own, under headings that say what they have in common.
import './page-list.css';
import type { JSX } from 'preact';
import { useEffect, useRef } from 'preact/hooks';
import type { Listed } from './blocks.ts';
import { ListBlock } from './list-block.tsx';

const PageList = ({ blocks, marked }: Listed): JSX.Element => {
  const list = useRef<HTMLElement>(null);
  useEffect(() => {
    list.current?.querySelector('[aria-current]')?.scrollIntoView({ block: 'nearest' });
  }, [marked]);
  return (
    <nav aria-label="Pages of this area" class="preview-pages" ref={list}>
      {blocks.map((block) => (
        <ListBlock block={block} key={block.key} marked={marked} />
      ))}
    </nav>
  );
};

export { PageList };
