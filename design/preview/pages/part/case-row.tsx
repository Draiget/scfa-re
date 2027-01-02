// A case of a part: its name, what it means, and the part in it on one ground.
import type { JSX } from 'preact';
import type { PartCase, ShownPart } from '#preview/design.ts';
import type { Screen } from '#preview/screen/screens.ts';
import { Ground } from './ground.ts';
import { SpecimenFigure } from './specimen-figure.tsx';

interface CaseRowProperties {
  readonly ground: string;
  readonly layout: ShownPart['layout'];
  readonly one: PartCase;
  readonly options: Readonly<Record<string, string>>;
  readonly sizes: readonly Screen[];
}

const CaseRow = ({ ground, layout, one, options, sizes }: CaseRowProperties): JSX.Element => (
  <section class="preview-case">
    <h3>
      {one.name}
      <small>{one.says}</small>
    </h3>
    <Ground class={`preview-specimens ${ground}`} layout={layout} options={options} sizes={sizes}>
      {one.specimens.map((specimen) => (
        <SpecimenFigure key={specimen.name} specimen={specimen} />
      ))}
    </Ground>
  </section>
);

export { CaseRow };
