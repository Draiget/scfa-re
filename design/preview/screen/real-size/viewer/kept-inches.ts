// The inches of each screen of the viewer, kept in his browser and nowhere else. Where the browser keeps nothing, they hold
// Until the page is closed.
import { diagonalIn } from '#preview/screen/real-size/reckoned/sizes.ts';

const BEFORE = 'design-preview/inches/';

const untilClosed = new Map<string, string>();

const keptInches = (screen: string): number | undefined => {
  try {
    return diagonalIn(localStorage.getItem(`${BEFORE}${screen}`) ?? '');
  } catch {
    return diagonalIn(untilClosed.get(screen) ?? '');
  }
};

const keepInches = (screen: string, inches: number | undefined): void => {
  const written = inches === undefined ? '' : String(inches);
  try {
    localStorage.setItem(`${BEFORE}${screen}`, written);
  } catch {
    untilClosed.set(screen, written);
  }
};

export { keepInches, keptInches };
