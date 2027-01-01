// The legend above the tree: how many screens and windows stand in each state, and the filter by that state.
import type { JSX } from 'preact';
import { MapMark } from './map-mark.tsx';
import { ALL, MAP_STATES } from './map-of.ts';
import type { Coverage, MapState, Totals } from './map-of.ts';

interface MapLegendProperties {
  readonly filter: string;
  readonly onPick: (picked: string) => () => void;
  readonly totals: Totals;
}

const markOf = (state: MapState): Coverage => ({ done: 0, label: '', missing: [], state, total: 0 });

const MapLegend = ({ filter, onPick, totals }: MapLegendProperties): JSX.Element => {
  const every = MAP_STATES.reduce((sum, state) => sum + totals.all[state], 0);
  return (
    <fieldset aria-label="State" class="preview-map-filter">
      <button aria-pressed={filter === ALL} class="preview-map-filter-button" onClick={onPick(ALL)} type="button">
        {`${ALL} · ${every}`}
      </button>
      {MAP_STATES.map((state) => (
        <button
          aria-pressed={filter === state}
          class="preview-map-filter-button"
          key={state}
          onClick={onPick(state)}
          type="button"
        >
          <MapMark coverage={markOf(state)} text={state} />
          {`· ${totals.all[state]}`}
        </button>
      ))}
    </fieldset>
  );
};

export { MapLegend };
