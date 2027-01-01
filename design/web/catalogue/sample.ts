// What a part needs beside its file in the source to be shown: content that no value of the source can say, and scenes that
// Join several of its answers. A part that needs nothing has no sample.

type Changes = Readonly<Record<string, unknown>>;

/** Beside each other; below each other, each over the whole width; with room for what hangs below each; or each as large as a screen. */
type Layout = 'column' | 'marks' | 'row' | 'whole';

/** As large as a sign, for a part that fills what it stands in. */
type Place = 'sign';

interface Scene {
  /** What is different from the part as it is given. */
  readonly given: Changes;
  readonly place?: Place;
}

/** A control by its role and the name a player hears for it. */
interface NamedControl {
  readonly name: string;
  readonly role: string;
}

/** A control that the sample itself supplies, with what its callback writes down each time it is pressed. */
interface SuppliedControl extends NamedControl {
  readonly heard: readonly string[];
}

interface Sample {
  /** The control that the input cases of a composed part mean. Without it, the part itself is that control. */
  readonly control?: NamedControl;
  /** Controls that stand in the sample, not in the part: each is expected to hear its own press, and nothing else. */
  readonly supplied?: readonly SuppliedControl[];
  /** Without it: row. */
  readonly layout?: Layout;
  /** What the part is given beside what its file in the source says. */
  readonly given?: Changes;
  /** What follows from what it is given, such as the words of a button from its kind. */
  readonly follows?: (given: Changes) => Changes;
  /** The place that it fills in all its cases. */
  readonly place?: Place;
  /** More of its cases, each by its name. */
  readonly scenes?: Readonly<Record<string, Scene>>;
}

/** What whoever shows a part does when it asks for something: nothing. */
const nothing = (): void => {
  // The page and the tests put their own in its place.
};

export { nothing };
export type { Changes, Layout, NamedControl, Place, Sample, Scene, SuppliedControl };
