// A change that nobody sees is the worst one: what the gates let through changes what the web or the game reads.
import { describe, expect, it } from 'vitest';
import { gameFiles } from '#checks/generate/game/game-files.ts';
import { webFiles } from '#checks/generate/web/web-files.ts';
import { FILES, checkChange, checkWith, withText } from '#checks/testing/planted.ts';
import { OTHER, WRONG, singleChanges } from '#checks/testing/single-changes.ts';
import type { SingleChange } from '#checks/testing/single-changes.ts';
import type { CheckedSource } from './checked-source.ts';
import { isSchema } from './source-files.ts';

const SOURCE = FILES.filter((file) => !isSchema(file));

/** What stands in these files judges the others, and goes into no generated file. */
const INTO_THE_GAME = SOURCE.filter(({ name }) => !/^(?:foundations\/limits\/|planned\.json$)/u.test(name));

const ROW = { count: 300, start: 1429 };

type Answer = 'passes' | 'refused' | 'unseen';

const answerTo = ({ name, text }: SingleChange): Answer =>
  checkWith(withText(name, text)).source === undefined ? 'refused' : 'passes';

/** Everything that the generators write, without the digest, which each change changes. */
const writtenFrom = async (source: CheckedSource): Promise<string> => {
  const files = [...gameFiles(source), ...(await webFiles(source))];
  return JSON.stringify(files).replaceAll(source.digest, '');
};

const { source: ours } = checkWith(FILES);
const BEFORE = ours === undefined ? '' : await writtenFrom(ours);

/** As above, and whether what passes is written anywhere. */
const writtenAnswerTo = async ({ name, text }: SingleChange): Promise<Answer> => {
  const { source } = checkWith(withText(name, text));
  if (source === undefined) {
    return 'refused';
  }
  return (await writtenFrom(source)) === BEFORE ? 'unseen' : 'passes';
};

const sameValue = ({ name, text }: SingleChange): boolean =>
  SOURCE.some(
    (file) => file.name === name && JSON.stringify(JSON.parse(file.text)) === JSON.stringify(JSON.parse(text)),
  );

const WRONG_ONES = singleChanges(SOURCE, WRONG, ROW);
/**
 * Samples and a word's letter limit judge the checks, like the limits of the sizes; no generator writes them,
 * So they are left out here, of the comparison with what is written, and nowhere else.
 */
const OTHERS = singleChanges(INTO_THE_GAME, OTHER, ROW).filter(
  (change) => !sameValue(change) && !change.says.includes('samples') && !change.says.includes('most-letters'),
);

// Each change is a test of its own, so that no more of them make one test longer.
describe('a single change', () => {
  it('is made in many places', () => {
    expect(BEFORE).not.toBe('');
    expect(WRONG_ONES).toHaveLength(ROW.count);
    expect(OTHERS.length).toBeGreaterThan(1);
  });

  it('of a wrong kind is wrong where a number is taken from another too, and where a number of its own is right', () => {
    const from = '"{armour-form}"';
    const to = JSON.stringify(WRONG['the wrong kind']?.(JSON.parse(from)));
    const file = 'foundations/tokens/purpose/shape.json';

    expect(checkChange({ file, from, to: '1' })).toMatchObject({ found: [] });
    expect(checkChange({ file, from, to })).toMatchObject({ gate: 'form' });
  });

  it.each(WRONG_ONES)('of a wrong kind passes nowhere: $says', (change) => {
    expect(answerTo(change)).toBe('refused');
  });

  it.each(OTHERS)('that passes is seen in a generated file: $says', async (change) => {
    expect.hasAssertions();

    await expect(writtenAnswerTo(change)).resolves.not.toBe('unseen');
  });
});
