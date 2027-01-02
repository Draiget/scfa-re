// The kit in the form that the viewer takes. The names and answers come from the source.
import { levels } from '#generated/groups.ts';
import { pages } from '#generated/pages.ts';
import { screens as sizes } from '#generated/screens.ts';
import { choices, icons } from '#parts/foundations/tokens/tokens.ts';
import type { Buttons, Design } from '@scfa-design/preview';
import { casesOf, livePart } from './part-cases.tsx';
import { isDrawn } from './screen-sample.ts';
import { foundationsShown, idOf, partsShown, pathOf } from './shown-sections.ts';
import { givenTo } from './shown-part.ts';
import styles from './toolbar.module.css';

/** The picked screen decides room and input, and a part shows the players' colours side by side. */
const { faction, input: _byDevice, player: _shownByParts, space: _bySize, ...forThePage } = choices;

const { aeon, cybran, seraphim, uef } = icons.faction;

const FACTION_BUTTONS: Buttons = {
  class: styles['light'] ?? '',
  signs: {
    aeon: { ...aeon, name: 'Aeon' },
    cybran: { ...cybran, name: 'Cybran' },
    seraphim: { ...seraphim, name: 'Seraphim' },
    uef: { ...uef, name: 'UEF' },
  },
};

/** What a room can be in the middle of a game being made is looked at in its tests, and is no choice of the preview. */
const HIDDEN = 'situation';

const design: Design = {
  atRest: { motion: 'reduced' },
  casesOf: (part) => casesOf(pathOf(part)),
  choices: [
    { answers: faction, buttons: FACTION_BUTTONS, id: 'faction' },
    ...Object.entries(forThePage).map(([id, answers]) => ({ answers, id })),
  ],
  foundations: foundationsShown,
  ground: styles['ground'] ?? '',
  levels: levels.map((level) => ({
    builtOf: level['built-of'],
    groups: level.groups.map((group) => ({
      addWhen: group['add-when'],
      id: group.id,
      instead: group.instead,
      name: group.name,
      says: group.common,
    })),
    id: level.id,
    name: level.name,
    question: level.question,
    says: level.says,
  })),
  live: (part, changed) => livePart(pathOf(part), changed),
  parts: partsShown,
  says: 'Every screen of the game outside a battle, and every element that they are made of',
  screens: Object.entries(pages).map(([id, page]) => ({
    ...page,
    from: 'from' in page ? page.from : undefined,
    id,
    isDrawn: isDrawn(id),
    modes: page.modes.filter((mode) => mode.id !== HIDDEN),
    parts: page.parts.map((path) => idOf(path)),
  })),
  settingsOf: (part, changed) => givenTo(pathOf(part), changed),
  sizes,
  stage: './stage.html',
  title: 'Design Preview',
};

export { design };
