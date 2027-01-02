// The search at the end of the bar: one field for every page of the preview. A key leads into it from anywhere, Down goes on
// Into what was found, Enter opens the first page, Escape empties it.
import './search.css';
import type { JSX } from 'preact';
import { useCallback, useEffect, useMemo, useRef, useState } from 'preact/hooks';
import type { KeyPress } from '#preview/address/page-link.tsx';
import type { Area } from '#preview/areas/areas.ts';
import { useKey } from '#preview/use-key.ts';
import type { OnKey } from '#preview/use-key.ts';
import { foundFor } from './found.ts';
import { FoundPages } from './found-pages.tsx';
import { isWriting } from './is-writing.ts';

interface SearchProperties {
  readonly areas: readonly Area[];
  /** The path of the page that is shown: with another one the search is over. */
  readonly open: string;
}

const KEY = '/';
const NAME = 'Find a page';

const Search = ({ areas, open }: SearchProperties): JSX.Element => {
  const [words, setWords] = useState('');
  const field = useRef<HTMLInputElement>(null);
  const found = useMemo(() => foundFor(areas, words), [areas, words]);
  const write = useCallback(({ currentTarget }: { readonly currentTarget: { readonly value: string } }): void => {
    setWords(currentTarget.value);
  }, []);
  const press = useCallback((event: KeyPress): void => {
    const pages = event.currentTarget.nextElementSibling;
    if (event.key === 'ArrowDown') {
      event.preventDefault();
      pages?.querySelector('a')?.focus();
    } else if (event.key === 'Enter') {
      pages?.querySelector('a')?.click();
    }
  }, []);
  const seek = useCallback<OnKey>((event) => {
    const isEnded = event.key === 'Escape' && field.current?.closest('search')?.matches(':focus-within') === true;
    if (isEnded) {
      setWords('');
    }
    const isSought = isEnded || (event.key === KEY && !isWriting(event));
    if (isSought) {
      field.current?.focus();
    }
    return isSought;
  }, []);
  useKey(seek);
  useEffect(() => {
    setWords('');
  }, [open]);
  return (
    <search class="preview-search">
      <input
        aria-keyshortcuts={KEY}
        aria-label={NAME}
        class="preview-find"
        onInput={write}
        onKeyDown={press}
        placeholder={NAME}
        ref={field}
        type="search"
        value={words}
      />
      {words.trim() === '' ? <kbd aria-hidden="true">{KEY}</kbd> : <FoundPages found={found} open={open} />}
    </search>
  );
};

export { Search };
