// What happens when another page is open: the window bears its name, and the keyboard and a screen reader go on at its head.
import { useEffect, useState } from 'preact/hooks';

/** The second bar stays as the page changes. */
const KEEPS = '.preview-bar';

const useOpenedPage = (path: string, name: string, title: string): void => {
  const [first] = useState({ path });
  useEffect(() => {
    document.title = name === '' ? title : `${name}, ${title}`;
  }, [name, title]);
  useEffect(() => {
    // The page that the browser itself has loaded keeps the focus where the browser puts it.
    if (first.path !== path) {
      // Who goes on from window to window has the next step under the same key.
      if (document.querySelector(`${KEEPS}:focus-within`) === null) {
        document.querySelector<HTMLElement>('.preview h1')?.focus({ preventScroll: true });
      }
      document.querySelector('.preview-main')?.scrollTo(0, 0);
    }
    return (): void => {
      first.path = '\0';
    };
  }, [first, path]);
};

export { useOpenedPage };
