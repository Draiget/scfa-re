// Every kind of display that the tokens know: how much space it has, and whether it is touched.
const SPACES = ['large', 'compact', 'narrow'] as const;
const INPUTS = ['pointer', 'touch'] as const;

/** Does it once on each of them, with its name, and leaves the page as it was. */
const onEachDisplay = (does: (display: string) => void): void => {
  const { dataset } = document.documentElement;
  for (const space of SPACES) {
    for (const input of INPUTS) {
      Object.assign(dataset, { input, space });
      does(`${space}, ${input}`);
    }
  }
  delete dataset['input'];
  delete dataset['space'];
};

export { onEachDisplay };
