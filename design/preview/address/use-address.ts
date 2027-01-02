// What the viewer shows, held by the address alone: a reload, a copied link, back and forward keep it. A page is a step that
// Back undoes, and so is what is opened on it; any other changed option is none.
import { useCallback, useEffect, useMemo, useRef, useState } from 'preact/hooks';
import type { Pick } from '#preview/toolbar/pick.ts';
import { arrivedAt, completed, readAddress, takenOver, usualOf, writeAddress } from './address.ts';
import type { Address, Option, Options } from './address.ts';
import { FIRST, stepIn, wayTo } from './steps.ts';
import type { Step } from './steps.ts';

interface AddressOfViewer {
  readonly address: Address;
  readonly hrefOf: (path: string, own?: Options) => string;
  /** Opens the page that a link names. */
  readonly go: (href: string) => void;
  readonly pick: Pick;
}

interface Known {
  /** The address of the start, with a slash at its end. */
  readonly root: string;
  /** The address that a page has today, for a link from before. */
  readonly pathToday: (path: string) => string;
  readonly optionsOf: (path: string) => readonly Option[];
}

const useAddress = ({ optionsOf, pathToday, root }: Known): AddressOfViewer => {
  const read = useCallback(
    (href: string): Address => {
      const { options, path: told } = readAddress(href, root);
      const path = pathToday(told);
      return { options: completed(options, optionsOf(path)), path };
    },
    [optionsOf, pathToday, root],
  );
  const hrefFor = useCallback(
    (address: Address): string => writeAddress(address, root, optionsOf(address.path)),
    [optionsOf, root],
  );
  const [address, setAddress] = useState(() => read(location.href));
  const shownRef = useRef(address);
  /** The browser goes back a moment later; until it has, this is what was asked for meanwhile. */
  const waitingRef = useRef<(() => void)[] | undefined>(undefined);
  const show = useCallback(
    (next: Address, how: 'pushState' | 'replaceState', step: Step): void => {
      history[how](step, '', hrefFor(next));
      shownRef.current = next;
      setAddress(next);
    },
    [hrefFor],
  );
  useEffect(() => {
    /** An old link and a wrong option become the address that is right. */
    const settle = (): void => {
      const arrived = read(location.href);
      const step = stepIn(history.state);
      // An entry without a step is a link that somebody followed or wrote: all that it says holds.
      const next = step === undefined ? arrived : arrivedAt(arrived, shownRef.current, optionsOf(arrived.path));
      show(next, 'replaceState', step ?? FIRST);
      const waiting = waitingRef.current ?? [];
      waitingRef.current = undefined;
      for (const act of waiting) {
        act();
      }
    };
    settle();
    addEventListener('popstate', settle);
    return (): void => {
      removeEventListener('popstate', settle);
    };
  }, [optionsOf, read, show]);
  return useMemo(() => {
    const whenThere = (act: () => void): void => {
      if (waitingRef.current === undefined) {
        act();
      } else {
        waitingRef.current.push(() => {
          whenThere(act);
        });
      }
    };
    const turn = (next: Address, option: Option, now: string): void => {
      const way = wayTo(
        { next: next.options[option.id] ?? '', now, rest: usualOf(option) },
        stepIn(history.state) ?? FIRST,
      );
      if ('back' in way) {
        waitingRef.current = [];
        history.go(-way.back);
      } else {
        show(next, way.how, way.step);
      }
    };
    return {
      address,
      go: (href): void => {
        whenThere(() => {
          const isHere = href === location.href;
          show(read(href), isHere ? 'replaceState' : 'pushState', isHere ? (stepIn(history.state) ?? FIRST) : FIRST);
        });
      },
      hrefOf: (path, own = {}): string => {
        const { options } = address;
        const kept = path === address.path ? options : takenOver(options, optionsOf(address.path));
        return hrefFor({ options: { ...kept, ...own }, path });
      },
      // Read from the address: the one drawn last is older than the next choice.
      pick: (choice, answer): void => {
        whenThere(() => {
          const { options, path } = read(location.href);
          const known = optionsOf(path);
          const option = known.find(({ id }) => id === choice);
          const dropped = option?.drops ?? [];
          const kept = Object.fromEntries(Object.entries(options).filter(([id]) => !dropped.includes(id)));
          const next = { options: completed({ ...kept, [choice]: answer }, known), path };
          if (option?.isStep === true) {
            turn(next, option, options[choice] ?? '');
          } else {
            show(next, 'replaceState', stepIn(history.state) ?? FIRST);
          }
        });
      },
    };
  }, [address, hrefFor, optionsOf, read, show]);
};

export { useAddress };
