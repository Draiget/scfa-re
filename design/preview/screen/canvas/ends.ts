// What is listened to until it is ended.
type End = () => void;

const endOf = (ends: readonly End[]): End => {
  const endAll = (): void => {
    for (const end of ends) {
      end();
    }
  };
  return endAll;
};

export { endOf };
export type { End };
