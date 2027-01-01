// The words on buttons that stand in less width than they need.

/** Words that only a screen reader has lie in one pixel. */
const HEARD_ONLY = 1;
/** Less than this is no cut, but how the browser rounds. */
const ROUNDED = 0.5;

/** How wide the words in this element are, and how wide it is, where they do not fit. */
const cutOf = (element: HTMLElement): readonly string[] => {
  const words = [...element.childNodes].filter(({ nodeType }) => nodeType === Node.TEXT_NODE);
  return words.flatMap((text) => {
    const range = document.createRange();
    range.selectNodeContents(text);
    const { width: needed } = range.getBoundingClientRect();
    const { width: has } = element.getBoundingClientRect();
    return has > HEARD_ONLY && needed > has + ROUNDED
      ? [`"${element.textContent}" needs ${String(Math.ceil(needed))} of ${String(Math.floor(has))}`]
      : [];
  });
};

/** The cut words on every button in this place. */
const cutIn = (place: HTMLElement): readonly string[] =>
  [place, ...place.querySelectorAll<HTMLElement>('*')]
    .filter((element) => element.closest('button') !== null)
    .flatMap((element) => cutOf(element));

export { cutIn };
