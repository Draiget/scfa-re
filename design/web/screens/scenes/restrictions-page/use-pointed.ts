// What of the page was pointed at last, by the pointer or by the focus. It stays until something else is pointed at.
import { useEffect, useState } from 'preact/hooks';
import type { RefObject } from 'preact';
import type { Pointed } from '#parts/widgets/details/ban-detail/ban-detail.tsx';

const pointedBy = ({ target }: Pick<Event, 'target'>): Pointed | undefined => {
  if (!(target instanceof Element)) {
    return undefined;
  }
  const { preset, unit } = target.closest<HTMLElement>('[data-unit], [data-preset]')?.dataset ?? {};
  if (preset !== undefined) {
    return { preset };
  }
  return unit === undefined ? undefined : { place: Number(unit) };
};

/** Listens once at the page and not at each of its hundreds of units. */
const usePointed = (within: Readonly<RefObject<HTMLElement | null>>): Pointed | undefined => {
  const [pointed, setPointed] = useState<Pointed>();
  useEffect(() => {
    const ended = new AbortController();
    const hear = (event: Pick<Event, 'target'>): void => {
      const found = pointedBy(event);
      if (found !== undefined) {
        setPointed(found);
      }
    };
    within.current?.addEventListener('mouseover', hear, { signal: ended.signal });
    within.current?.addEventListener('focusin', hear, { signal: ended.signal });
    return (): void => {
      ended.abort();
    };
  }, [within]);
  return pointed;
};

export { usePointed };
