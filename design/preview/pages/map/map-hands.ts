// What the hands on the board say: drag the ground with a mouse or one finger, and magnify at the pointer
// With two fingers or the wheel with Ctrl or Command; a plain wheel moves the board.
import type { ViewPoint } from './map-view.ts';

const DRAG_START = 4;
const ZOOM_STEP = 1.25;
const KEY_PAN = 72;
const LINE = 16;
const NOTCH = 20;
const PART = 0.01;

type End = () => void;
type PanBy = (byX: number, byY: number) => void;
type ZoomAt = (at: ViewPoint, by: number) => void;
interface Pair {
  readonly apart: number;
  readonly mid: ViewPoint;
}

interface KeyMoves {
  readonly panBy: PanBy;
  readonly showAll: () => void;
  readonly zoomCentre: (by: number) => void;
}

interface PressGesture {
  readonly button: number;
  readonly clientX: number;
  readonly clientY: number;
  readonly pointerId: number;
  readonly pointerType: string;
}

interface ClickGesture {
  readonly preventDefault: () => void;
  readonly stopPropagation: () => void;
}

interface WheelGesture {
  readonly clientX: number;
  readonly clientY: number;
  readonly ctrlKey: boolean;
  readonly deltaMode: number;
  readonly deltaX: number;
  readonly deltaY: number;
  readonly metaKey: boolean;
  readonly preventDefault: () => void;
}

interface KeyGesture {
  readonly key: string;
  readonly preventDefault: () => void;
  readonly target: EventTarget | null;
}

const pairOf = (one: ViewPoint, other: ViewPoint): Pair => ({
  apart: Math.hypot(other.x - one.x, other.y - one.y),
  mid: { x: (one.x + other.x) / 2, y: (one.y + other.y) / 2 },
});

const localOf = (board: HTMLElement, clientX: number, clientY: number): ViewPoint => {
  const rect = board.getBoundingClientRect();
  return { x: clientX - rect.left, y: clientY - rect.top };
};

/** A drag that begins on a screen moves the board and does not press the screen. */
const watchPointers = (board: HTMLElement, panBy: PanBy, zoomAt: ZoomAt): End => {
  const over = new AbortController();
  const pointers = new Map<number, ViewPoint>();
  let down: ViewPoint = { x: 0, y: 0 };
  let last: ViewPoint = { x: 0, y: 0 };
  let holding = false;
  let started = false;
  let moved = false;
  let pinch: Pair = { apart: 0, mid: { x: 0, y: 0 } };
  const buildPinch = (): void => {
    const [one, other] = [...pointers.values()];
    if (one === undefined || other === undefined) {
      return;
    }
    const pair = pairOf(one, other);
    if (pinch.apart > 0) {
      panBy(pair.mid.x - pinch.mid.x, pair.mid.y - pinch.mid.y);
      zoomAt(localOf(board, pair.mid.x, pair.mid.y), pair.apart / pinch.apart);
    }
    pinch = pair;
    moved = true;
  };
  const pressDown = (event: PressGesture): void => {
    if (event.pointerType === 'mouse' && event.button !== 0) {
      return;
    }
    moved = false;
    pointers.set(event.pointerId, { x: event.clientX, y: event.clientY });
    if (pointers.size === 1) {
      down = { x: event.clientX, y: event.clientY };
      last = down;
      holding = true;
      started = false;
    } else {
      pinch = { apart: 0, mid: { x: 0, y: 0 } };
      moved = true;
    }
  };
  const pressMove = (event: PressGesture): void => {
    if (!pointers.has(event.pointerId)) {
      return;
    }
    pointers.set(event.pointerId, { x: event.clientX, y: event.clientY });
    if (pointers.size === 2) {
      buildPinch();
      return;
    }
    if (!holding) {
      return;
    }
    const now = { x: event.clientX, y: event.clientY };
    if (!started) {
      if (Math.hypot(now.x - down.x, now.y - down.y) < DRAG_START) {
        return;
      }
      started = true;
      moved = true;
      board.setPointerCapture(event.pointerId);
      last = down;
    }
    panBy(now.x - last.x, now.y - last.y);
    last = now;
  };
  const pressUp = (event: PressGesture): void => {
    pointers.delete(event.pointerId);
    if (pointers.size < 2) {
      pinch = { apart: 0, mid: { x: 0, y: 0 } };
    }
    if (pointers.size === 1) {
      const [rest] = [...pointers.values()];
      down = rest ?? down;
      last = down;
      holding = true;
      started = true;
    }
    if (pointers.size === 0) {
      holding = false;
      started = false;
      if (board.hasPointerCapture(event.pointerId)) {
        board.releasePointerCapture(event.pointerId);
      }
    }
  };
  const swallow = (event: ClickGesture): void => {
    if (!moved) {
      return;
    }
    moved = false;
    event.preventDefault();
    event.stopPropagation();
  };
  const how = { signal: over.signal };
  board.addEventListener('pointerdown', pressDown, how);
  board.addEventListener('pointermove', pressMove, how);
  board.addEventListener('pointerup', pressUp, how);
  board.addEventListener('pointercancel', pressUp, how);
  board.addEventListener('click', swallow, { capture: true, signal: over.signal });
  return (): void => {
    over.abort();
  };
};

/** Ctrl or Command with the wheel magnifies; a plain wheel moves the board. */
const watchWheel = (board: HTMLElement, panBy: PanBy, zoomAt: ZoomAt): End => {
  const over = new AbortController();
  const wheel = (event: WheelGesture): void => {
    event.preventDefault();
    const unit = event.deltaMode === 1 ? LINE : 1;
    if (event.ctrlKey || event.metaKey) {
      const turned = Math.min(Math.max(event.deltaY * unit, -NOTCH), NOTCH);
      zoomAt(localOf(board, event.clientX, event.clientY), Math.exp(-turned * PART));
      return;
    }
    panBy(-event.deltaX * unit, -event.deltaY * unit);
  };
  board.addEventListener('wheel', wheel, { passive: false, signal: over.signal });
  return (): void => {
    over.abort();
  };
};

/** Arrows move the board, `+` and `-` magnify, `0` shows the whole tree. */
const watchKeys = (board: HTMLElement, moves: KeyMoves): End => {
  const over = new AbortController();
  const keys = (event: KeyGesture): void => {
    if (event.target instanceof HTMLInputElement || event.target instanceof HTMLTextAreaElement) {
      return;
    }
    const { panBy, showAll, zoomCentre } = moves;
    if (event.key === 'ArrowLeft') {
      panBy(KEY_PAN, 0);
    } else if (event.key === 'ArrowRight') {
      panBy(-KEY_PAN, 0);
    } else if (event.key === 'ArrowUp') {
      panBy(0, KEY_PAN);
    } else if (event.key === 'ArrowDown') {
      panBy(0, -KEY_PAN);
    } else if (event.key === '+' || event.key === '=') {
      zoomCentre(ZOOM_STEP);
    } else if (event.key === '-' || event.key === '_') {
      zoomCentre(1 / ZOOM_STEP);
    } else if (event.key === '0') {
      showAll();
    } else {
      return;
    }
    event.preventDefault();
  };
  board.addEventListener('keydown', keys, { signal: over.signal });
  return (): void => {
    over.abort();
  };
};

export { ZOOM_STEP, watchKeys, watchPointers, watchWheel };
