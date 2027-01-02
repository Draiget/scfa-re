// What a key of the whole page does, wherever the keyboard is.
import { useEffect } from 'preact/hooks';

type Press = Pick<KeyboardEvent, 'altKey' | 'ctrlKey' | 'key' | 'metaKey' | 'preventDefault' | 'target'>;

/** Tells whether it has used the key, which then does nothing else. */
type OnKey = (press: Readonly<Press>) => boolean;

const useKey = (onKey: OnKey): void => {
  useEffect(() => {
    const press = (event: Readonly<Press>): void => {
      if (onKey(event)) {
        event.preventDefault();
      }
    };
    addEventListener('keydown', press);
    return (): void => {
      removeEventListener('keydown', press);
    };
  }, [onKey]);
};

export { useKey };
export type { OnKey, Press };
