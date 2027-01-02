// The pages whose name holds what somebody writes; those whose name begins with it stand first. A part stands before the file of
// Its values in the foundations, which has the same name.
import { pagesIn } from '#preview/areas/areas.ts';
import type { Area } from '#preview/areas/areas.ts';
import { FOUNDATIONS } from '#preview/list/entries.ts';

interface Found {
  readonly area: string;
  readonly key: string;
  readonly name: string;
  readonly path: string;
}

const isLast = ({ key }: Area): boolean => key === FOUNDATIONS;

const foundFor = (areas: readonly Area[], written: string): readonly Found[] => {
  const words = written.trim().toLowerCase();
  if (words === '') {
    return [];
  }
  const inOrder = [...areas.filter((area) => !isLast(area)), ...areas.filter((area) => isLast(area))];
  const all = inOrder.flatMap((area) =>
    pagesIn([area]).map(({ key, name, path = '' }) => ({ area: area.name, key, name, path })),
  );
  const holding = all.filter(({ name }) => name.toLowerCase().includes(words));
  const begins = ({ name }: Found): boolean => name.toLowerCase().startsWith(words);
  return [...holding.filter((one) => begins(one)), ...holding.filter((one) => !begins(one))];
};

export { foundFor };
export type { Found };
