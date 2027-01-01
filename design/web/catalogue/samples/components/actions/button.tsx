// The button: its words follow its kind, as no button leaves the room with the words of another, and it says why it cannot be
// Pressed only while it cannot.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Sample } from '#catalogue/sample.ts';

const LOOKS: Readonly<Record<string, Readonly<Record<string, unknown>>>> = {
  clear: { label: texts['restrictions/allow-everything'], sign: undefined },
  leave: { label: texts['actions/leave-room'], sign: 'leave' },
  main: { label: texts['actions/launch'], sign: undefined },
  plain: { label: texts['actions/add-ai'], sign: 'ai' },
  quiet: { label: texts['actions/undo'], sign: undefined },
};

const sample: Sample = {
  follows: ({ disabled, kind }) => ({
    ...LOOKS[String(kind)],
    count: undefined,
    note: disabled === true && kind === 'main' ? texts['room/not-ready-yet'] : undefined,
  }),
};

export { sample };
