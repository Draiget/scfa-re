// The first page stays as it was while another page is open. Its pictures are screens at work, and who comes back finds them
// Drawn instead of seeing each one load again.
import type { ComponentProps, JSX } from 'preact';
import { useState } from 'preact/hooks';
import { StartPage } from './start-page.tsx';

interface KeptStartProperties extends ComponentProps<typeof StartPage> {
  readonly isOpen: boolean;
}

const KeptStart = ({ areas, design, isOpen, options }: KeptStartProperties): JSX.Element | undefined => {
  const [shown, setShown] = useState(isOpen ? options : undefined);
  // What is picked elsewhere is drawn when the page is open again, never behind another one.
  if (isOpen && shown !== options) {
    setShown(options);
  }
  return shown === undefined ? undefined : (
    <main class="preview-main" hidden={!isOpen}>
      <StartPage areas={areas} design={design} options={shown} />
    </main>
  );
};

export { KeptStart };
