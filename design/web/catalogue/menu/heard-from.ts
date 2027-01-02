// What the menu tells the viewer, in whose place the page of the tests stands.
import { onTestFinished } from 'vitest';

const heardFrom = (): readonly unknown[] => {
  const heard: unknown[] = [];
  const ended = new AbortController();
  parent.addEventListener(
    'message',
    ({ data }) => {
      heard.push(data);
    },
    { signal: ended.signal },
  );
  onTestFinished(() => {
    ended.abort();
  });
  return heard;
};

export { heardFrom };
