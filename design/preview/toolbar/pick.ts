// What every picker of the toolbar calls and hears: which choice was made and the answer to it, and a list that changed.
type Pick = (choice: string, answer: string) => void;

/** As much of the event as a picker reads. */
interface ListChange {
  readonly currentTarget: { readonly value: string };
}

export type { ListChange, Pick };
