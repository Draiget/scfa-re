// The page in the frame of a device: shows a screen with the choices of its address, and then with those that the viewer
// Around it tells. It is never loaded anew for them.
import { screens } from '#generated/screens.ts';
import { NOTHING, hearShown, sayShown } from '@scfa-design/preview/hear-shown';
import { shownWith } from '@scfa-design/preview/shown-with';
import { openPage, tellViewer } from '@scfa-design/preview/tell-viewer';
import { render } from 'preact';
import { placeIn } from './place.ts';
import { screenSampleOf } from './screen-sample.ts';
import type { ScreenSample } from './screen-sample.ts';
import styles from './stage.module.css';
import { unpacked } from './unpacked.ts';

type Chosen = Readonly<Record<string, string>>;

interface Drawn {
  readonly options: Chosen;
  readonly page: string;
  readonly sample: ScreenSample | undefined;
}

const root = document.documentElement;
const place = placeIn(document, 'stage');
/** What was asked for last, what is drawn, and the names of the choices that the page bears. */
const now: { asked?: Chosen; drawn?: Drawn; named: readonly string[]; turning?: Promise<void> } = { named: [] };

/** What is open stands in the address, so the viewer is told and tells it back; a page that stands alone tells itself. */
const onOpened = (opened: string): void => {
  const { drawn } = now;
  if (drawn === undefined) {
    return;
  }
  if (parent === globalThis.window) {
    sayShown(parent, { ...drawn.options, opened, page: drawn.page });
  } else {
    openPage(`screens/${drawn.page}`, { opened });
  }
};

const show = (): void => {
  if (now.drawn === undefined) {
    return;
  }
  const { options, page, sample } = now.drawn;
  const view = { across: innerWidth, down: innerHeight, onOpened, opened: options['opened'] ?? NOTHING, options };
  const named = Object.entries(shownWith({ ...options, ...sample?.choices?.(view) }, screens));
  for (const gone of now.named.filter((name) => named.every(([one]) => one !== name))) {
    root.removeAttribute(gone);
  }
  for (const [name, answer] of named) {
    root.setAttribute(name, answer);
  }
  now.named = named.map(([name]) => name);
  render(
    <div class={styles['screen']} key={page}>
      {sample?.draw(view) ?? `The screen "${page}" is not drawn yet`}
    </div>,
    place,
  );
};

/** What is drawn stays until the screen that is asked for is there. */
const turnTo = async ({ page = '', ...options }: Chosen): Promise<void> => {
  now.asked = options;
  const sample = now.drawn?.page === page ? now.drawn.sample : await screenSampleOf(page);
  if (now.drawn !== undefined && now.drawn.page !== page) {
    await unpacked(sample?.pictures?.(options) ?? []);
  }
  if (now.asked === options) {
    now.drawn = { options, page, sample };
    show();
  }
};

hearShown((shows) => {
  now.turning = turnTo(shows);
});
tellViewer();
addEventListener('resize', show);
await turnTo(Object.fromEntries(new URLSearchParams(location.search)));
