// What the real size is worked out from: the inches of the shown device, and those of the viewer's own screen.
import './inch-tools.css';
import type { JSX } from 'preact';
import { useContext } from 'preact/hooks';
import type { Screen } from '#preview/screen/screens.ts';
import { RealSizeOfViewer } from '#preview/screen/real-size/viewer/real-size-of-viewer.ts';
import { InchField } from './inch-field.tsx';
import { OwnInches } from './own-inches.tsx';

const InchTools = ({ screen }: { readonly screen: Screen }): JSX.Element => {
  const { diagonal, onDiagonal } = useContext(RealSizeOfViewer);
  return (
    <div class="preview-inch-tools">
      <InchField
        inches={diagonal}
        instead={String(screen.diagonal)}
        name={screen.device}
        onInches={onDiagonal}
        says="The inches of the shown device, from corner to corner"
      />
      <OwnInches />
    </div>
  );
};

export { InchTools };
