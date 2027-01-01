// Which button of the screen was pressed last, and where: the panel that it opens stands beside it (beside-press.ts). A click is
// Heard and not the focus, as Safari gives a pressed button no focus. A press inside an open panel changes nothing: a panel that
// Takes the place of another stands where the first one stood.

interface Pressed {
  /** Where across the screen the pointer was. A key that presses a button has no such point. */
  readonly across: number | undefined;
  readonly button: HTMLElement;
}

/** What is kept between two presses. */
const last: { pressed: Pressed | undefined } = { pressed: undefined };

document.addEventListener(
  'click',
  ({ clientX, detail, target }) => {
    const button = target instanceof Element ? target.closest<HTMLElement>('button') : undefined;
    if (button && !button.closest('dialog')) {
      last.pressed = { across: detail === 0 ? undefined : clientX, button };
    }
  },
  { capture: true },
);

/** The button that was pressed last, as long as it is on the screen. */
const pressedLast = (): Pressed | undefined => (last.pressed?.button.isConnected === true ? last.pressed : undefined);

export { pressedLast };
