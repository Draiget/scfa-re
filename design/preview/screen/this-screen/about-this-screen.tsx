// In the panel about a screen that fills the window: for which screen it is drawn, and how to say its true inches.
import type { JSX } from 'preact';
import { OwnInches } from '#preview/screen/real-size/drawn/own-inches.tsx';
import type { ThisScreen } from './use-this-screen.ts';

const AboutThisScreen = ({ on }: { readonly on: ThisScreen }): JSX.Element => (
  <section aria-label="Size" class="preview-about-size">
    <output>{on.says}</output>
    <div class="preview-inch-tools">
      <OwnInches />
    </div>
  </section>
);

export { AboutThisScreen };
