// Every panel that opens over the room, of every kind of place and for the host and a guest, drawn for the tests that measure them.
import { h, render } from 'preact';
import { act } from 'preact/test-utils';
import { onTestFinished } from 'vitest';
import { page } from 'vitest/browser';
import { OverScreen } from '#catalogue/over/over-screen.tsx';
import type { Screen } from '#testing/listed-screens.ts';
import { ROOMS, formOfScreen } from './form-of-screen.ts';
import { given } from './panels-to-test.ts';
import type { Opened } from './panels-to-test.ts';
import { fromOf } from './room-panels.tsx';
import { peopleWindow } from './windows/people-windows.tsx';
import { setupWindow } from './windows/setup-windows.tsx';

const host = document.createElement('div');

const shown = async (screen: Screen, still: boolean, opened: Opened): Promise<HTMLElement> => {
  const all = given(screen, still, opened);
  const built = peopleWindow(opened.kind, all) ?? setupWindow(opened.kind, all);
  if (built === undefined) {
    throw new TypeError(`there is no panel ${opened.kind}`);
  }
  await act(() => {
    render(undefined, host);
    render(h(OverScreen, { children: built, from: fromOf(opened.kind, all.form), onClose: all.onClose }), host);
  });
  const panel = host.querySelector<HTMLElement>('dialog section, dialog [role="listbox"]');
  if (panel === null) {
    throw new TypeError(`the panel ${opened.kind} is not drawn`);
  }
  return panel;
};

const nameOf = ({ ai = false, kind, place = 0 }: Opened, still: boolean): string =>
  `${still ? 'guest' : 'host'}, ${kind}${place === 0 ? '' : ` of place ${String(place)}`}${ai ? ' with its AIs' : ''}`;

const on = async ({ high, input, wide }: Screen): Promise<void> => {
  await page.viewport(wide, high);
  const { space } = ROOMS[formOfScreen(wide, high)];
  Object.assign(document.documentElement.dataset, { faction: 'uef', input, motion: 'reduced', space });
  document.body.replaceChildren(host);
  onTestFinished(() => {
    render(undefined, host);
  });
  await Promise.all([...document.fonts].map(async (face) => await face.load()));
};

/** What is wrong with each of these panels, for the host and for a guest. */
const wrongIn = async (
  screen: Screen,
  panels: readonly Opened[],
  wrongOf: (panel: HTMLElement) => readonly string[],
): Promise<readonly string[]> => {
  await on(screen);
  const cases = panels.flatMap((opened) => [false, true].map((still) => ({ opened, still })));
  const wrong = await Array.fromAsync(cases, async ({ opened, still }) =>
    wrongOf(await shown(screen, still, opened)).map((one) => `${nameOf(opened, still)}: ${one}`),
  );
  return wrong.flat();
};

export { wrongIn };
