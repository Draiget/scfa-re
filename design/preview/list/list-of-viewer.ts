// The list at the left, for its button, which stands at the head of the second bar of every page.
import { createContext } from 'preact';

interface ListOfPages {
  /** The name of the open area, whose pages it holds. */
  readonly area: string | undefined;
  /** The id of the list. */
  readonly id: string;
  readonly isOpen: boolean;
  readonly onTurn: () => void;
}

const ListOfViewer = createContext<ListOfPages>({
  area: undefined,
  id: '',
  isOpen: false,
  onTurn: () => {
    // Without a viewer there is no list.
  },
});

export { ListOfViewer };
export type { ListOfPages };
