// Whether the window meets a condition of a style sheet, for what the style sheet cannot decide alone.
import { useEffect, useState } from 'preact/hooks';

/** So little room that list and tools would take it from the page; the style sheet of the shell has the same bound. */
const NARROW = '(width < 60rem), (height < 34rem)';
/** A phone: the tools of a screen stand in its panel, and not in its bar. Every other window has them in the bar, in two rows
 *  where one has no room for them. */
const CRAMPED = '(width < 48rem), (height < 34rem)';
/** A phone or a tablet, whose screen has nothing but fingers on it. */
const HELD = '(hover: none) and (pointer: coarse)';

const useMedia = (condition: string): boolean => {
  const [isMet, setMet] = useState(() => matchMedia(condition).matches);
  useEffect(() => {
    const query = matchMedia(condition);
    const change = (): void => {
      setMet(query.matches);
    };
    query.addEventListener('change', change);
    return (): void => {
      query.removeEventListener('change', change);
    };
  }, [condition]);
  return isMet;
};

export { CRAMPED, HELD, NARROW, useMedia };
