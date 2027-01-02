// What was drawn last, for what is heard between two drawings.
interface Latest<Kept> {
  readonly keep: (next: Kept) => void;
  readonly read: () => Kept;
}

const latestOf = <Kept>(first: Kept): Latest<Kept> => {
  let kept = first;
  return {
    keep: (next): void => {
      kept = next;
    },
    read: () => kept,
  };
};

export { latestOf };
