// The talk and the rules of the room that the preview shows.
import { ChatBox } from '#parts/widgets/conversation/chat-box/chat-box.tsx';
import { ChatLine } from '#parts/components/data-display/chat-line/chat-line.tsx';
import { RuleRow } from '#parts/components/data-display/rule-row/rule-row.tsx';
import { filled, texts } from '#parts/foundations/tokens/tokens.ts';
import { h } from 'preact';
import type { ComponentProps, JSX } from 'preact';
import { nothing } from '#catalogue/sample.ts';
import { ME, OTHER } from '#catalogue/who.ts';
import type { Viewer } from './demo-players.ts';
import type { Page } from './over/use-over-room.ts';
import type { Counts } from './over/use-rules.ts';
import type { Said } from './said.ts';

const RELAYED = 'M3RT1N99 joined, linked through a relay';

/** Who came in, in this order, before the talk began. Who looks at the room came last, if it is not his. */
const ARRIVED: Readonly<Record<Exclude<Viewer, 'alone'>, readonly string[]>> = {
  guest: [`${OTHER} opened the room`, 'WinoGarcia joined', RELAYED, `${ME} joined`],
  host: [`${ME} opened the room`, 'WinoGarcia joined', `${OTHER} joined`, RELAYED],
  observer: [`${OTHER} opened the room`, 'WinoGarcia joined', RELAYED, `${ME} observes`],
};

const TALK: readonly JSX.Element[] = [
  h(ChatLine, { text: 'Saltwind and oldtimer_44 observe' }),
  h(ChatLine, { colour: 'red', name: OTHER, text: "guys, let's redo the UI and do it properly this time" }),
  h(ChatLine, { colour: 'blue', name: ME, text: "yes, let's do it" }),
  h(ChatLine, { colour: 'yellow', name: 'M3RT1N99', text: 'finally! I am in' }),
  h(ChatLine, { colour: 'green', name: 'WinoGarcia', text: 'me too. And happy New Year, everyone!' }),
  h(ChatLine, { colour: 'red', name: OTHER, text: 'happy New Year, commanders!' }),
];

/** The same lines each time the room is drawn: a talk in which nothing is new stays where it is read. */
const LINES = {
  guest: [...ARRIVED.guest.map((text) => h(ChatLine, { text })), ...TALK],
  host: [...ARRIVED.host.map((text) => h(ChatLine, { text })), ...TALK],
  observer: [...ARRIVED.observer.map((text) => h(ChatLine, { text })), ...TALK],
};

interface Talk {
  /** Lines the room itself said, as the roster keeps them. */
  readonly announced: readonly string[];
  readonly onSay: (text: string) => void;
  readonly viewer: Exclude<Viewer, 'alone'>;
  /** What the player at this computer has written since the page was opened. */
  readonly written: readonly string[];
}

const talk = ({ announced, onSay, viewer, written }: Talk): JSX.Element => {
  const before = LINES[viewer];
  const system = announced.map((text) => h(ChatLine, { text }));
  const own = written.map((text) => h(ChatLine, { colour: 'blue', name: ME, text }));
  const children = [...before, ...system, ...own];
  return h(ChatBox, { children, label: texts['players/chat'], onNewest: nothing, onSay });
};

interface RulesSaid {
  readonly counts: Counts;
  readonly faction: ComponentProps<typeof RuleRow>['faction'];
  /** Opens the page of a row. */
  readonly onOpen: (page: Page) => void;
  readonly options: Said['options'];
}

const rules = ({ counts, faction, onOpen, options }: RulesSaid): readonly JSX.Element[] => [
  h(RuleRow, {
    faction,
    key: 'options',
    onOpen: (): void => {
      onOpen('options');
    },
    sign: 'cog',
    title: texts['rules/game-options'],
    ...options,
  }),
  h(RuleRow, {
    changed: counts.mods > 0,
    faction,
    key: 'mods',
    onOpen: (): void => {
      onOpen('mods');
    },
    sign: 'box',
    title: texts['rules/mods'],
    value: counts.mods > 0 ? filled(texts['rules/in-use'], { count: counts.mods }) : texts['rules/none'],
  }),
  h(RuleRow, {
    changed: counts.bans > 0,
    faction,
    key: 'units',
    onOpen: (): void => {
      onOpen('units');
    },
    sign: 'lock',
    title: texts['rules/unit-restrictions'],
    value: counts.bans > 0 ? filled(texts['rules/banned'], { count: counts.bans }) : texts['rules/all-allowed'],
  }),
];

export { rules, talk };
