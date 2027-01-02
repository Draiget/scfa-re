// Things of the design as links to their pages.
interface NamedLink {
  readonly name: string;
  readonly path: string;
}

const linksTo = (folder: string, things: readonly { readonly id: string; readonly name: string }[]): NamedLink[] =>
  things.map(({ id, name }) => ({ name, path: `${folder}/${id}` }));

export { linksTo };
export type { NamedLink };
