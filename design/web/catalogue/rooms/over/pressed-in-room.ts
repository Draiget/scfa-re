// Presses a button of the room by the words that it begins with, for the tests that act in the room.
import { userEvent } from 'vitest/browser';

/** The button whose words or spoken name begin so. */
const buttonOf = (room: Element, words: string): HTMLElement => {
  const found = [...room.querySelectorAll<HTMLElement>('button')].find((button) =>
    (button.getAttribute('aria-label') ?? button.textContent).startsWith(words),
  );
  if (found === undefined) {
    throw new TypeError(`no button begins with "${words}"`);
  }
  return found;
};

const press = async (room: Element, words: string): Promise<void> => {
  await userEvent.click(buttonOf(room, words));
};

export { buttonOf, press };
