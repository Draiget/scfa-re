// The look of the room for this player alone: the map behind it, and the faction with the room in a window.
import { nothing } from '#catalogue/sample.ts';
import type { Sample } from '#catalogue/sample.ts';

const given = {
  back: 'map',
  onBack: nothing,
  onChatText: nothing,
  onClassic: nothing,
  onClose: nothing,
  onNames: nothing,
  onNews: nothing,
  onSnowflakes: nothing,
  onStretch: nothing,
  onWindow: nothing,
} as const;

const sample: Sample = {
  given,
  layout: 'column',
  scenes: {
    'Faction behind, names plain, room in a window': {
      given: { back: 'faction', names: false, window: true },
    },
    'Nothing behind': { given: { back: 'none', snow: 0, stretch: false, textSize: 22 } },
  },
};

export { sample };
