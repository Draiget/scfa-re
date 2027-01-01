// HostPlainFields: off FAF the players, the region and the join code, each in its row.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import { Field } from '#parts/components/input/field/field.tsx';
import { Segments } from '#parts/components/selection/segments/segments.tsx';
import { HostRow } from './host-row.tsx';

interface Segment {
  readonly label: string;
  readonly value: string;
}

interface Around {
  /** The join code as written. */
  readonly code: string;
  /** Called with the new words on each keystroke. */
  readonly onCode?: ((text: string) => void) | undefined;
  /** Called with the number of places that was chosen, so whoever placed the window sets it. */
  readonly onPlayers: (value: string) => void;
  /** Called with the region that was chosen, so whoever placed the window sets it. */
  readonly onRegion: (value: string) => void;
  /** The number of places, by its value. */
  readonly playersValue: string;
  /** The numbers to choose between. */
  readonly playersValues: readonly Segment[];
  /** The region, by its value. */
  readonly regionValue: string;
  /** The regions to choose between. */
  readonly regionValues: readonly Segment[];
}

const HostPlainFields = ({
  code,
  onCode,
  onPlayers,
  onRegion,
  playersValue,
  playersValues,
  regionValue,
  regionValues,
}: Around): JSX.Element => (
  <>
    <HostRow label={texts['players/title']}>
      <Segments label={texts['players/title']} onChoose={onPlayers} value={playersValue} values={playersValues} />
    </HostRow>
    <HostRow label={texts['menu-games/region']}>
      <Segments label={texts['menu-games/region']} onChoose={onRegion} value={regionValue} values={regionValues} />
    </HostRow>
    <HostRow label={texts['menu-games/join-code']}>
      <Field
        hint={texts['menu-games/join-code-hint']}
        label={texts['menu-games/join-code']}
        onChange={onCode}
        value={code}
      />
    </HostRow>
  </>
);

export { HostPlainFields };
