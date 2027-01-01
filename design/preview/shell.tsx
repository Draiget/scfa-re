// The shell of the viewer: the bar at the top, and below it list, tools, page and panel, with what every place in them may
// Ask for. Only the page and what stands beside it are scrolled, so the bar never moves.
import './viewer.css';
import type { JSX, VNode } from 'preact';
import { WaysOfViewer } from './address/ways.ts';
import type { Ways } from './address/ways.ts';
import { ListOfViewer } from './list/list-of-viewer.ts';
import type { ListOfPages } from './list/list-of-viewer.ts';
import { RealSizeOfViewer } from './screen/real-size/viewer/real-size-of-viewer.ts';
import type { RealSize } from './screen/real-size/viewer/real-size-of-viewer.ts';

interface ShellProperties {
  readonly children: readonly (VNode | undefined)[];
  readonly list: ListOfPages;
  readonly real: RealSize;
  readonly ways: Ways;
}

const Shell = ({ children, list, real, ways }: ShellProperties): JSX.Element => (
  <WaysOfViewer.Provider value={ways}>
    <RealSizeOfViewer.Provider value={real}>
      <ListOfViewer.Provider value={list}>
        <div class="preview" data-place={real.place}>
          {children}
        </div>
      </ListOfViewer.Provider>
    </RealSizeOfViewer.Provider>
  </WaysOfViewer.Provider>
);

export { Shell };
