// The kept presets with one in use and the room changed since; and with nothing in use.
import { texts } from '#parts/foundations/tokens/tokens.ts';
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';
import { PRESETS_DEMO } from '#catalogue/rooms/demo-presets.ts';

const given = {
  inUse: 'Last game',
  onChoose: nothing,
  onClose: nothing,
  onDuplicate: nothing,
  onRemove: nothing,
  onRename: nothing,
  onSave: nothing,
  onSaveAs: nothing,
  presets: PRESETS_DEMO,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'Changed since': { given: { changed: true } },
    'Nothing in use': { given: { inUse: texts['presets/sample'] } },
  },
};

export { sample };
