// Which folders have a map of their own, and what each map says first.
interface FolderMap {
  /** The path from the folder of the design. */
  readonly folder: string;
  readonly title: string;
  readonly says: string;
}

const MAPS: readonly FolderMap[] = [
  { folder: 'checks', says: 'What keeps the design in its form. No other folder uses it.', title: 'Checks' },
  {
    folder: 'preview',
    says: 'Design Preview: shows a design in the browser. It knows none, and is given one.',
    title: 'Preview',
  },
  {
    folder: 'preview/pages',
    says: 'What each page of Design Preview shows. Around them lie the bar at the top and the list at the left.',
    title: 'Pages of the preview',
  },
  {
    folder: 'preview/screen',
    says: 'A screen of the game as the preview shows it: on a device, in a size, in its real size.',
    title: 'Shown screens',
  },
  { folder: 'web/catalogue/samples', says: 'The states in which each part is shown.', title: 'Samples' },
  { folder: 'web/catalogue/menu', says: 'The menu of the game as the preview plays it.', title: 'Menu of the preview' },
  { folder: 'web/catalogue/rooms', says: 'The room of a game as the preview plays it.', title: 'Room of the preview' },
  { folder: 'web/catalogue', says: 'Joins the kit and Design Preview, and nothing else does.', title: 'Catalogue' },
  {
    folder: 'web',
    says: 'The parts for the browser. How they look comes from the source.',
    title: 'Reference',
  },
  {
    folder: 'source',
    says: [
      'Everything a value or word decides, for web and game. Change it here, then `npm run generate`.',
      'Tokens and themes in `foundations/`. Elements by level/group, pages in `screens/`. See `groups.json`.',
    ].join('\n\n'),
    title: 'Source of the design',
  },
  {
    folder: 'source/screens',
    says: 'Each page of the interface: what it is for, from where it is reached, its modes and its parts. The name of the file is the name of the page.',
    title: 'Pages of the interface',
  },
];

export { MAPS };
export type { FolderMap };
