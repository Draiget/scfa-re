// The frame with the page of a screen. It is loaded once: what is chosen later, and another screen too, the page is told.
// So nothing is gone while it changes, what somebody has opened in it stays, and Back never leads through the choices.
import type { RefObject } from 'preact';
import { useCallback, useLayoutEffect, useRef, useState } from 'preact/hooks';
import { writeWords } from '#preview/address/address.ts';
import type { Options } from '#preview/address/address.ts';
import { sayShown } from './shows.ts';

interface Stage {
  readonly frame: RefObject<HTMLIFrameElement | null>;
  /** What was chosen while the page was still loading it is told once it is there. */
  readonly onLoad: () => void;
  readonly src: string;
}

/** `stage` is the address of the page that draws a screen. */
const useStage = (stage: string, options: Options): Stage => {
  const frame = useRef<HTMLIFrameElement>(null);
  const words = writeWords(options);
  const [src] = useState(`${stage}${words}`);
  const onLoad = useCallback((): void => {
    sayShown(frame.current?.contentWindow, Object.fromEntries(new URLSearchParams(words)));
  }, [words]);
  useLayoutEffect(onLoad, [onLoad]);
  return { frame, onLoad, src };
};

export { useStage };
