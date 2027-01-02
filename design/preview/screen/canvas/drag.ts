// A picture that is taken hold of with one hand: on the free ground and on the frame of the device. Over its page that is only
// While the space bar is held, as the page has its own clicks.
import type { Size } from '#preview/screen/real-size/reckoned/sizes.ts';

interface Hand {
  readonly clientX: number;
  readonly clientY: number;
  readonly pointerId: number;
}

const NOBODY = -1;

const placeOf = ({ clientX, clientY }: Hand): Size => ({ across: clientX, down: clientY });

/** Until the returned function is called. Tells by how many page pixels the hand went on. */
const watchDrag = (canvas: HTMLElement, onMove: (by: Size) => void): (() => void) => {
  const over = new AbortController();
  const how = { passive: true, signal: over.signal };
  let hand = NOBODY;
  let last: Size = { across: 0, down: 0 };
  const grasp = (event: Hand & { readonly button: number; readonly isPrimary: boolean }): void => {
    if (event.isPrimary && event.button === 0) {
      canvas.setPointerCapture(event.pointerId);
      hand = event.pointerId;
      last = placeOf(event);
    }
  };
  const go = (event: Hand): void => {
    if (event.pointerId === hand) {
      const next = placeOf(event);
      onMove({ across: next.across - last.across, down: next.down - last.down });
      last = next;
    }
  };
  const letGo = (): void => {
    hand = NOBODY;
  };
  // Two fingers change the scale, and the first of them moves nothing by itself then.
  const count = ({ touches }: { readonly touches: { readonly length: number } }): void => {
    if (touches.length > 1) {
      letGo();
    }
  };
  canvas.addEventListener('pointerdown', grasp, how);
  canvas.addEventListener('pointermove', go, how);
  canvas.addEventListener('lostpointercapture', letGo, how);
  canvas.addEventListener('touchstart', count, how);
  return (): void => {
    over.abort();
  };
};

export { watchDrag };
