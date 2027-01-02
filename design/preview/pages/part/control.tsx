// One setting of the live part: its name, and what sets it.
import type { JSX } from 'preact';
import { ControlInput } from './control-input.tsx';
import type { ControlInputProperties } from './control-input.tsx';

const Control = ({ onSet, property, value }: ControlInputProperties): JSX.Element => (
  <div class="preview-control" title={property.says}>
    <span aria-hidden="true">{property.name}</span>
    <ControlInput onSet={onSet} property={property} value={value} />
  </div>
);

export { Control };
