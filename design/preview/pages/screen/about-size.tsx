// In the panel about a screen: how large the picked device is shown, and the inches from which its real size is worked out.
import type { JSX } from 'preact';
import { InchTools } from '#preview/screen/real-size/drawn/inch-tools.tsx';
import { SizeLine } from '#preview/screen/real-size/drawn/size-line.tsx';
import type { Shown } from '#preview/screen/real-size/viewer/use-showing.ts';

const AboutSize = ({ shown: { says, screen, showing } }: { readonly shown: Shown }): JSX.Element => (
  <section aria-label="Size" class="preview-about-size">
    <SizeLine says={says} showing={showing} />
    {showing.kind === 'real' || showing.kind === 'untold' ? <InchTools screen={screen} /> : undefined}
  </section>
);

export { AboutSize };
