// What a player sees of a part: the style, the size, the words and the drawings of it and of everything in it, and when each
// Of them begins to move.
const SHOWN = [
  'animation-delay',
  'background-color',
  'background-image',
  'border-top-color',
  'border-top-style',
  'box-shadow',
  'color',
  'cursor',
  'display',
  'fill',
  'filter',
  'font-size',
  'font-weight',
  'height',
  'min-width',
  'opacity',
  'scale',
  'visibility',
  'width',
] as const;

const styleOf = (element: Element): readonly string[] =>
  [undefined, '::before', '::after'].flatMap((piece) => {
    const style = getComputedStyle(element, piece);
    return SHOWN.map((name) => style.getPropertyValue(name));
  });

/** Two looks are the same text only when nobody can tell them apart. */
const lookOf = (part: Element): string => {
  for (const change of document.getAnimations()) {
    if (change.effect?.getTiming().iterations === Infinity) {
      // It has no end: each look is taken at its start.
      change.pause();
      change.currentTime = 0;
    } else {
      change.finish();
    }
  }
  const all = [part, ...part.querySelectorAll('*')];
  const own = all.flatMap((element) => [element.getAttribute('d') ?? '', ...styleOf(element)]);
  return [part.textContent, ...own].join(' ');
};

export { lookOf };
