// The shown device: its frame, and in it the page with as many units as on the device. Given a size, it is so large.
import type { JSX, VNode } from 'preact';
import type { Size } from './real-size/reckoned/sizes.ts';
import type { Screen } from './screens.ts';
import './screen-frame.css';

interface DeviceProperties {
  /** The frame with the page that the device shows. */
  readonly children: VNode;
  /** It has no frame, and the page lies over all the room. */
  readonly isFilled?: boolean;
  readonly screen: Screen;
  /** In page pixels; without it all of the device fits in the room. */
  readonly size?: Size | undefined;
}

const Device = ({ children, isFilled = false, screen: { device, id }, size }: DeviceProperties): JSX.Element => (
  <div
    class={isFilled ? 'preview-filled-units' : 'preview-device'}
    data-device={device}
    data-screen={id}
    data-sized={size === undefined ? undefined : ''}
  >
    {size === undefined ? undefined : <svg aria-hidden="true" height={size.down} width={size.across} />}
    <div class="preview-glass">{children}</div>
  </div>
);

export { Device };
