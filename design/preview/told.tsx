// What every place in the viewer may ask for besides the list: the ways to other pages, and the real size of the screen.
import type { JSX, VNode } from 'preact';
import { WaysOfViewer } from './address/ways.ts';
import type { Ways } from './address/ways.ts';
import { RealSizeOfViewer } from './screen/real-size/viewer/real-size-of-viewer.ts';
import type { RealSize } from './screen/real-size/viewer/real-size-of-viewer.ts';

interface ToldProperties {
  readonly children: VNode;
  readonly real: RealSize;
  readonly ways: Ways;
}

const Told = ({ children, real, ways }: ToldProperties): JSX.Element => (
  <WaysOfViewer.Provider value={ways}>
    <RealSizeOfViewer.Provider value={real}>{children}</RealSizeOfViewer.Provider>
  </WaysOfViewer.Provider>
);

export { Told };
