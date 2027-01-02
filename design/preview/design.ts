// The form in which a design hands itself to the viewer. The viewer knows nothing else of it.
import type { VNode } from 'preact';
import type { Screen } from './screen/screens.ts';
import type { Sign } from './toolbar/sign.tsx';

interface NamedSign extends Sign {
  readonly name: string;
}

/** How the answers stand in the toolbar as buttons, each with a sign. */
interface Buttons {
  /** Its style sheet gives a button the colour of its writing. It lies around each one, with `data-<choice>="<answer>"`. */
  readonly class: string;
  readonly signs: Readonly<Record<string, NamedSign>>;
}

/** What is chosen for the whole design. What is shown bears it as `data-<id>="<answer>"`. */
interface Choice {
  readonly id: string;
  /** The first one stands until another is picked. */
  readonly answers: readonly string[];
  /** A choice without them is a list. */
  readonly buttons?: Buttons;
}

interface Meaning {
  readonly id: string;
  readonly says: string;
}

/** What can be different on a screen while it stays the same one. */
interface Mode extends Meaning {
  readonly answers: readonly Meaning[];
}

interface ShownScreen extends Meaning {
  readonly name: string;
  /** `screen`, `window` over its screen, or `section`, which only gathers others. */
  readonly kind: string;
  /** The screen from which it is reached; the first one has none. */
  readonly from?: string | undefined;
  readonly openedBy: string;
  readonly modes: readonly Mode[];
  /** The ids of its parts. */
  readonly parts: readonly string[];
  readonly words: readonly string[];
  readonly leadsTo: readonly { readonly says: string; readonly to: string }[];
  /** Its look is decided; nothing for a section, which has none. */
  readonly designed?: boolean | undefined;
  /** The stage can show it. */
  readonly isDrawn: boolean;
}

type Settings = Readonly<Record<string, unknown>>;

interface Property {
  readonly name: string;
  readonly says: string;
  /** How it is set: by a switch, one of its answers, or words and numbers that somebody writes. Nothing else can be set. */
  readonly kind: 'choice' | 'flag' | 'number' | 'text';
  readonly answers: readonly string[];
  readonly isOptional: boolean;
  /** What holds when nobody gives it, in words; empty when it has to be given. */
  readonly standard: string;
}

/** The part with one of its values, and the name of the value. */
interface Specimen {
  readonly name: string;
  readonly shown: VNode;
}

interface PartCase extends Meaning {
  readonly group: string;
  readonly name: string;
  readonly specimens: readonly Specimen[];
}

interface ShownPart extends Meaning {
  readonly name: string;
  /** How its cases lie: beside each other, over the whole width, or with room for what hangs below each. */
  readonly layout: 'column' | 'marks' | 'row' | 'whole';
  /** Its level and group in the structure, by which the list gathers it. */
  readonly level: string;
  readonly group: string;
  readonly where: string;
  readonly properties: readonly Property[];
  readonly events: readonly Meaning[];
  readonly rules: readonly Meaning[];
  /** The ids of the parts that it is built of. */
  readonly madeOf: readonly string[];
}

/** A value of the design. What bears `data-token="<id>"` has it as `--sample`. */
interface Token extends Meaning {
  /** It decides how the value is drawn: `color`, `dimension` and the like, or `sign`. */
  readonly kind: string;
  /** What it is for the answers that stand now. */
  readonly valueFor: (options: Readonly<Record<string, string>>) => string;
  readonly sign?: Sign;
  /** An answer that it has for itself, such as one of the players. */
  readonly given?: Readonly<Record<string, string>>;
  /** What stands in its line, if that is not its id. */
  readonly name?: string;
}

/** One value in a foundation file: its name, what it is for, and how it is shown. */
interface FoundationValue extends Meaning {
  readonly name: string;
  readonly colour?: string;
  readonly text?: string;
  readonly icon?: { readonly areas: readonly string[]; readonly box: number; readonly lines: readonly string[] };
}

/** One file of a foundation group, with the values it holds. */
interface FoundationMember extends Meaning {
  readonly name: string;
  readonly subgroup: string | undefined;
  readonly values: readonly FoundationValue[];
  readonly shown: VNode | undefined;
}

/** A group of the foundations level: tokens, themes, icons, typeface, words or limits. */
interface FoundationGroup extends Meaning {
  readonly name: string;
  readonly members: readonly FoundationMember[];
}

/** A group in a level: what its members have in common, when to add one there, and what belongs to a neighbour instead. */
interface PartGroup extends Meaning {
  readonly name: string;
  readonly addWhen: string;
  readonly instead: string;
}

/** One level of the structure, with the question that decides it and the levels it may be built of. */
interface Level extends Meaning {
  readonly name: string;
  readonly question: string;
  readonly builtOf: readonly string[];
  readonly groups: readonly PartGroup[];
}

interface Design {
  readonly title: string;
  readonly says: string;
  readonly choices: readonly Choice[];
  readonly screens: readonly ShownScreen[];
  /** The screens of devices on which it is looked at. */
  readonly sizes: readonly Screen[];
  readonly parts: readonly ShownPart[];
  readonly levels: readonly Level[];
  readonly foundations: readonly FoundationGroup[];
  /** The class of what lies around a part of the design: its ground and its writing. */
  readonly ground: string;
  readonly casesOf: (part: string) => readonly PartCase[];
  /** All that the part is given when somebody changed this much. */
  readonly settingsOf: (part: string, changed: Settings) => Settings;
  readonly live: (part: string, changed: Settings) => VNode;
  /**
   * The page that shows a screen, below the root. It stands in a frame of the size of the picked device, so that no style of
   * the viewer reaches it, and none of its own.
   */
  readonly stage: string;
  /** The choices with which a screen stands still, as the small picture of a card shows it. */
  readonly atRest: Readonly<Record<string, string>>;
}

export type {
  Buttons,
  Choice,
  Design,
  FoundationGroup,
  FoundationMember,
  FoundationValue,
  Level,
  Meaning,
  PartGroup,
  Mode,
  PartCase,
  Property,
  Settings,
  ShownPart,
  ShownScreen,
  Specimen,
  Token,
};
