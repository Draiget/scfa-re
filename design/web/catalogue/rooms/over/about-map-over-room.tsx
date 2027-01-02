// The map in use, large, over the room of the preview.
import type { JSX } from 'preact';
import { useCallback, useState } from 'preact/hooks';
import { AboutMap } from '#parts/widgets/dialogs/about-map/about-map.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { DemoMap } from '#catalogue/rooms/demo-maps.ts';
import type { Form } from '#catalogue/rooms/form-of-screen.ts';
import type { RuleOption } from '#parts/widgets/dialogs/rules/rules.tsx';
import { kindOf } from './shown-maps.ts';
import type { Way } from './use-over-room.ts';

interface Given extends Way {
  readonly form: Form;
  readonly map: DemoMap;
  /** Opens another page over the room, by its name in the address. */
  readonly onOpened: (opened: string) => void;
  readonly options: readonly RuleOption[];
  /** The player is a guest, who reads only what the host has set. */
  readonly still: boolean;
}

/** What is written of a map. The preview has the words of one. */
const ABOUT = new Map([["Seton's Clutch", texts['maps/about-setons-clutch']]]);

const KINDS = { custom: texts['maps/custom'], official: texts['maps/official'] };

const valueOf = (options: readonly RuleOption[], wanted: string): string => {
  const option = options.find(({ key }) => key === wanted);
  return option?.values[option.value] ?? texts['maps/each-own'];
};

const AboutMapOverRoom = ({ form, leaving, map, onClose, onLeft, onOpened, options, still }: Given): JSX.Element => {
  const [finds, showFinds] = useState(true);
  const onFinds = useCallback((): void => {
    showFinds((before) => !before);
  }, []);
  const onChange = useCallback((): void => {
    onOpened('maps');
  }, [onOpened]);
  const onWeather = useCallback((): void => {
    onOpened('options.weather');
  }, [onOpened]);
  return (
    <AboutMap
      about={ABOUT.get(map.name)}
      deposits={map.finds}
      finds={finds}
      form={form === 'tall' ? form : 'wide'}
      hydrocarbon={map.hydrocarbon.length}
      kind={KINDS[kindOf(map)]}
      leaving={leaving}
      low={form === 'flat'}
      mass={map.mass.length}
      name={map.name}
      onChange={onChange}
      onClose={onClose}
      onFinds={onFinds}
      onLeft={onLeft}
      onWeather={onWeather}
      picture={map.picture}
      places={map.places.length}
      size={map.size}
      starts={map.places}
      still={still}
      timeOfDay={valueOf(options, 'ScfaTimeOfDay')}
      weather={valueOf(options, 'ScfaWeather')}
    />
  );
};

export { AboutMapOverRoom };
