// The kept games with the newest shown; an older version's game, which cannot be loaded; and none kept.
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';
import { SAVES_DEMO } from '#catalogue/rooms/demo-saves.ts';

const given = {
  chosen: 'Before the big push',
  onChoose: nothing,
  onClose: nothing,
  onLeft: nothing,
  onLoad: nothing,
  onRemove: nothing,
  saves: SAVES_DEMO,
} as const;

const sample: Sample = {
  given,
  layout: 'whole',
  scenes: {
    'An older version wrote it': { given: { chosen: 'Old campaign night' } },
    'No game has been saved yet': { given: { chosen: '', saves: [] } },
  },
};

export { sample };
