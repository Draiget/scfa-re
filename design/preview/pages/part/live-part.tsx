// The part as it stands in a screen, in its true size, and below it everything that can be set on it.
import type { JSX } from 'preact';
import { useCallback, useState } from 'preact/hooks';
import type { Design, Settings, ShownPart } from '#preview/design.ts';
import { Control } from './control.tsx';
import { Ground } from './ground.ts';

interface LivePartProperties {
  readonly design: Design;
  readonly options: Readonly<Record<string, string>>;
  readonly part: ShownPart;
}

const NOTHING: Settings = {};
const RESET = 'Reset';

const LivePart = ({ design, options, part: { id, layout, properties } }: LivePartProperties): JSX.Element => {
  const [changed, setChanged] = useState(NOTHING);
  const set = useCallback((name: string, value: unknown): void => {
    setChanged((before) => ({ ...before, [name]: value }));
  }, []);
  const reset = useCallback((): void => {
    setChanged(NOTHING);
  }, []);
  const given = design.settingsOf(id, changed);
  const controls = properties.map((property) => (
    <Control key={property.name} onSet={set} property={property} value={given[property.name]} />
  ));
  return (
    <section aria-label="Live" class="preview-live">
      <Ground class={`preview-live-ground ${design.ground}`} layout={layout} options={options} sizes={design.sizes}>
        <div class="preview-live-part">{design.live(id, changed)}</div>
      </Ground>
      {controls.length === 0 ? undefined : (
        <fieldset aria-label="Settings" class="preview-controls">
          {controls}
          <button class="preview-quiet" disabled={changed === NOTHING} onClick={reset} type="button">
            {RESET}
          </button>
        </fieldset>
      )}
    </section>
  );
};

export { LivePart };
