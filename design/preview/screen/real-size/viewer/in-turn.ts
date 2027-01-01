// Steps that take their time, one after the other: each begins when the one before it is done.

type Step = () => Promise<void>;

const inTurn = (): ((step: Step) => void) => {
  let last = Promise.resolve();
  return (step: Step): void => {
    const before = last;
    const run = async (): Promise<void> => {
      await before;
      await step();
    };
    last = run();
  };
};

export { inTurn };
