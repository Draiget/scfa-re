// The states that only a mouse, a finger or a key brings about, drawn without any of them: below an element with
// `data-shown="hover"` every rule for the pointer holds. The rules are those of the parts themselves, never a copy by hand.
const PSEUDO: Readonly<Record<string, string>> = {
  focus: ':focus-visible',
  hover: ':hover',
  pressed: ':active',
};

const DRAWN = 'data-shown';

/** The commas between selectors, and not those inside of brackets. */
const BETWEEN = /,(?![^()]*\))/u;

const drawnSelector = (selector: string, state: string, pseudo: string): string =>
  selector
    .split(BETWEEN)
    .filter((one) => one.includes(pseudo))
    .map((one) => `[${DRAWN}="${state}"] ${one.trim().replaceAll(pseudo, ':is(*)')}`)
    .join(', ');

const isHolder = (rule: unknown): rule is CSSGroupingRule | CSSStyleRule =>
  rule instanceof CSSGroupingRule || rule instanceof CSSStyleRule;

const drawnSelectors = (rule: unknown): readonly string[] => {
  if (!(rule instanceof CSSStyleRule) || rule.selectorText.includes(DRAWN)) {
    return [];
  }
  return Object.entries(PSEUDO)
    .filter(([, pseudo]) => rule.selectorText.includes(pseudo))
    .map(([state, pseudo]) => drawnSelector(rule.selectorText, state, pseudo));
};

const drawIn = (holder: unknown): void => {
  if (!(holder instanceof CSSStyleSheet || isHolder(holder))) {
    return;
  }
  for (const rule of holder.cssRules) {
    if (isHolder(rule)) {
      drawIn(rule);
    }
    const drawn = drawnSelectors(rule);
    if (drawn.length > 0 && rule instanceof CSSStyleRule) {
      // The rule itself holds for the drawn state too, so nothing of it is copied.
      rule.selectorText = [rule.selectorText, ...drawn].join(', ');
    }
  }
};

const drawAll = (): void => {
  for (const sheet of document.styleSheets) {
    drawIn(sheet);
  }
};

/** Draws them in every style sheet, and again whenever one is added or changed. */
const drawStates = (): (() => void) => {
  drawAll();
  const watch = new MutationObserver(drawAll);
  watch.observe(document.head, { characterData: true, childList: true, subtree: true });
  return (): void => {
    watch.disconnect();
  };
};

/** Whether the state can be drawn so; others are flags that the part is given. */
const isDrawn = (state: string): boolean => state in PSEUDO;

export { drawStates, isDrawn };
