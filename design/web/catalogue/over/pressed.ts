// Which button of the screen was pressed last: the panel that it opens stands beside it (over-screen.module.css). A click is
// Heard and not the focus, as Safari gives a pressed button no focus. A press inside an open panel changes nothing: a panel that
// Takes the place of another stands where the first one stood.

/** What is kept between two presses. */
const last: { pressed: HTMLElement | undefined } = { pressed: undefined };

document.addEventListener(
  'click',
  ({ target }) => {
    const button = target instanceof Element ? target.closest<HTMLElement>('button') : undefined;
    if (button && !button.closest('dialog')) {
      last.pressed = button;
    }
  },
  { capture: true },
);

/** Marks the button that was pressed last, until what is returned is called. */
const markPressed = (): (() => void) => {
  const { pressed } = last;
  if (pressed !== undefined) {
    pressed.dataset['pressed'] = '';
  }
  return (): void => {
    delete pressed?.dataset['pressed'];
  };
};

export { markPressed };
