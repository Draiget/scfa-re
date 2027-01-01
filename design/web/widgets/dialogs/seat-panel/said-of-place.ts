// The words about a place as a whole: its title, and what stands there for who can change nothing.
import { texts } from '#generated/foundations/values.ts';
import type { SeatPanelProperties } from '#generated/widgets/dialogs/seat-panel.ts';
import { filled } from '#parts/foundations/words/words.ts';

const titleOf = ({ kind, name, place }: Pick<SeatPanelProperties, 'kind' | 'name' | 'place'>): string => {
  if (name !== undefined) {
    return name;
  }
  if (kind === 'open') {
    return texts['places/open'];
  }
  if (kind === 'closed') {
    return texts['places/closed'];
  }
  return filled(texts['players/place'], { place });
};

const summaryOf = ({ faction, team }: Pick<SeatPanelProperties, 'faction' | 'team'>): string => {
  const words = team === undefined || team === 0 ? texts['players/no-team'] : filled(texts['players/team'], { team });
  return `${texts[`factions/${faction ?? 'random'}`]}, ${words}`;
};

export { summaryOf, titleOf };
