// Shows the list of the pages of the open area at the left, and hides it. It bears the name of that area, and its sign says
// That a list belongs to it.
import type { JSX } from 'preact';
import { useContext } from 'preact/hooks';
import { ListOfViewer } from './list-of-viewer.ts';

const ListButton = (): JSX.Element | undefined => {
  const { area, id, isOpen, onTurn } = useContext(ListOfViewer);
  return area === undefined ? undefined : (
    <button
      aria-controls={id}
      aria-expanded={isOpen}
      class="preview-list-button"
      onClick={onTurn}
      title={`${isOpen ? 'Hide' : 'Show'} the list at the left: ${area}`}
      type="button"
    >
      <svg aria-hidden="true" class="preview-sign" viewBox="0 0 16 16">
        <path class="preview-sign-line" d="M2 4h12M2 8h12M2 12h12" />
      </svg>
      {area}
    </button>
  );
};

export { ListButton };
