// What the viewer tells the page of a screen: everything that is chosen now. The page goes on as it is and draws itself with it.
import type { Options } from '#preview/address/address.ts';

/** What is open on a screen with nothing open on it. */
const NOTHING = 'nothing';

/** The page cannot be read from here, and its origin is no name that could be written; the choices are no secret. */
const ANYBODY = '*';

const sayShown = (page: Pick<Window, 'postMessage'> | null | undefined, shows: Options): void => {
  page?.postMessage({ shows }, ANYBODY);
};

const isRecord = (value: unknown): value is Readonly<Record<string, unknown>> =>
  typeof value === 'object' && value !== null;

const isOptions = (value: unknown): value is Options =>
  isRecord(value) && Object.values(value).every((answer) => typeof answer === 'string');

/** Called once by the page of a screen; nothing counts but what the page around it says. */
const hearShown = (take: (shows: Options) => void): void => {
  addEventListener('message', ({ data, source }: { readonly data: unknown; readonly source: unknown }) => {
    const shows = source === parent && isRecord(data) ? data['shows'] : undefined;
    if (isOptions(shows)) {
      take(shows);
    }
  });
};

export { NOTHING, hearShown, sayShown };
