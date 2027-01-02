// The buttons of the board: nearer, further, and the whole tree again.
import type { JSX } from 'preact';

const CLOSER = '+';
const FURTHER = '-';
const SHOW_ALL = 'Show all';
const CLOSER_LABEL = 'Closer';
const FURTHER_LABEL = 'Further';

interface MapControlsProperties {
  readonly further: () => void;
  readonly nearer: () => void;
  readonly showAll: () => void;
}

const MapControls = ({ further, nearer, showAll }: MapControlsProperties): JSX.Element => {
  const handleCloser = nearer;
  const handleFurther = further;
  const handleShowAll = showAll;
  return (
    <div class="preview-map-controls">
      <button
        aria-label={CLOSER_LABEL}
        class="preview-quiet preview-map-control"
        onClick={handleCloser}
        title={CLOSER_LABEL}
        type="button"
      >
        {CLOSER}
      </button>
      <button
        aria-label={FURTHER_LABEL}
        class="preview-quiet preview-map-control"
        onClick={handleFurther}
        title={FURTHER_LABEL}
        type="button"
      >
        {FURTHER}
      </button>
      <button
        aria-label={SHOW_ALL}
        class="preview-quiet preview-map-control-wide"
        onClick={handleShowAll}
        title={SHOW_ALL}
        type="button"
      >
        {SHOW_ALL}
      </button>
    </div>
  );
};

export { MapControls };
