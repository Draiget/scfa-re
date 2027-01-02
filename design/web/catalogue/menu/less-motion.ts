// Whether the player asked for less motion: by the choice of the design that the page bears, or in the system.
import { useEffect, useState } from 'preact/hooks';

const ASKED = '(prefers-reduced-motion: reduce)';

const useLessMotion = (): boolean => {
  const [isAsked, setAsked] = useState(() => matchMedia(ASKED).matches);
  useEffect(() => {
    const query = matchMedia(ASKED);
    const change = (): void => {
      setAsked(query.matches);
    };
    query.addEventListener('change', change);
    return (): void => {
      query.removeEventListener('change', change);
    };
  }, []);
  // The viewer always says which motion is chosen, `full` where nobody chose: only `reduced` is somebody's wish.
  return isAsked || document.documentElement.dataset['motion'] === 'reduced';
};

export { useLessMotion };
