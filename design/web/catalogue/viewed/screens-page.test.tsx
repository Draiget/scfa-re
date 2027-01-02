// The list of all screens: each says how far it is, and the filter and the field leave only what was asked for.
import { describe, expect, it } from 'vitest';
import { page, userEvent } from 'vitest/browser';
import { design } from '#catalogue/design.ts';
import { addressNow, openPreview } from './open-preview.ts';

const WIDE = { across: 1500, down: 900 };
const SCREENS = design.screens.filter(({ kind }) => kind !== 'section');

const cardsNow = (): readonly string[] =>
  [...document.querySelectorAll('.preview-page-card .preview-card-words > b')].map((name) => name.textContent);
const marksNow = (): ReadonlySet<string> =>
  new Set([...document.querySelectorAll('.preview-page-card .preview-state')].map((mark) => mark.textContent));
const button = (name: string): ReturnType<typeof page.getByRole> => page.getByRole('button', { name });

describe('the list of all screens', () => {
  it('has a card for each screen and each window, and a mark for what is not ready', async () => {
    expect.hasAssertions();

    await openPreview('screens', WIDE);

    expect(cardsNow().toSorted()).toStrictEqual(SCREENS.map(({ name }) => name).toSorted());
    expect(marksNow()).toStrictEqual(new Set(['Not done']));
  });

  it('leaves those in the picked state, and the address says so', async () => {
    expect.hasAssertions();

    await openPreview('screens', WIDE);
    await userEvent.click(button('Not done'));

    await expect.poll(addressNow).toBe('screens?state=not-done');

    expect(cardsNow().toSorted()).toStrictEqual(
      SCREENS.filter(({ isDrawn }) => !isDrawn)
        .map(({ name }) => name)
        .toSorted(),
    );
    expect(marksNow()).toStrictEqual(new Set(['Not done']));
  });

  it('is narrowed in its place by the words that are typed, and is as narrow after the way back', async () => {
    expect.hasAssertions();

    await openPreview('screens', WIDE);
    await userEvent.fill(page.getByRole('searchbox', { name: 'Find a screen' }), 'chat');

    await expect.poll(cardsNow).toStrictEqual(['Chat']);

    expect(addressNow()).toBe('screens?find=chat');

    await userEvent.click(page.getByRole('link', { name: /Chat/u }).last());

    await expect.poll(addressNow).toBe('screens/chat');

    history.back();

    await expect.poll(cardsNow).toStrictEqual(['Chat']);
  });

  it('opens an honest stub where nothing is drawn: what it is for, and where it stands', async () => {
    expect.hasAssertions();

    await openPreview('screens/chat', WIDE);

    await expect.element(page.getByText('This screen is in development')).toBeVisible();

    expect(document.querySelector('.preview-main .preview-stub')?.textContent).toBe('Not done');
    expect(document.querySelector('iframe')).toBeNull();
  });
});
