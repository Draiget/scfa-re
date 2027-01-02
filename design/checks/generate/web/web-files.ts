// Everything that the web takes from the source: the style sheet of the tokens, and the types, facts and texts.
import { headOf } from '#checks/generate/generated-file.ts';
import type { GeneratedFile } from '#checks/generate/generated-file.ts';
import type { CheckedSource } from '#checks/source/checked-source.ts';
import { partComponents } from './part-components.ts';
import { allFacts, partFacts } from './part-facts.ts';
import { partTypes } from './part-types.ts';
import { foundationFiles } from './foundation-files.ts';
import { foundationsFacts } from './foundation-facts.ts';
import { groupsFacts } from './group-facts.ts';
import { pageFacts } from './page-facts.ts';
import { screenFacts, screenSheet } from './screen-facts.ts';
import { partUses } from './part-uses.ts';

const FOLDER = 'generated/web';

const webFiles = async (source: CheckedSource): Promise<readonly GeneratedFile[]> => {
  const head = headOf(source.digest);
  const sheet = (name: string, text: string): GeneratedFile => ({
    name: `${FOLDER}/${name}.css`,
    text: `/* ${head} */\n${text}`,
  });
  const module = (name: string, text: string): GeneratedFile => ({
    name: `${FOLDER}/${name}.ts`,
    text: `// ${head}\n${text}`,
  });
  return [
    ...(await foundationFiles({ module, sheet, source })),
    module('pages', pageFacts(source.pages)),
    module('screens', screenFacts(source.screens)),
    sheet('screens', screenSheet(source.screens)),
    module('groups', groupsFacts(source.levels)),
    module('foundations', foundationsFacts(source)),
    module('parts', partComponents(source.parts)),
    module('part-uses', partUses(source.parts)),
    module('facts', allFacts(source.parts)),
    ...source.parts.flatMap((part) => [
      module(part.path, partTypes(part)),
      module(`${part.path}.facts`, partFacts(part)),
    ]),
  ];
};

export { FOLDER, webFiles };
