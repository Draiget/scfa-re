// The page that covers the whole room of the preview. The choice of maps covers the map alone, so it is not one of them.
import { h } from 'preact';
import type { ComponentProps, JSX } from 'preact';
import { Mods } from '#parts/widgets/dialogs/mods/mods.tsx';
import { texts } from '#parts/foundations/tokens/tokens.ts';
import type { Opening } from '#catalogue/opened.ts';
import type { DemoMap } from '#catalogue/rooms/demo-maps.ts';
import { AboutMapOverRoom } from './about-map-over-room.tsx';
import { LoadOverRoom } from './load-over-room.tsx';
import { OptionsOverRoom } from './options-over-room.tsx';
import { UnitsOverRoom } from './units-over-room.tsx';
import type { Page, Way } from './use-over-room.ts';
import type { RulesOfRoom } from './use-rules.ts';

type Load = Omit<ComponentProps<typeof LoadOverRoom>, keyof Way | 'form'>;
type PageForm = NonNullable<ComponentProps<typeof UnitsOverRoom>['form']>;
type Units = Pick<ComponentProps<typeof UnitsOverRoom>, 'faction'>;

interface Given extends Load, Units, Opening {
  /** How much room a page over the room has. */
  readonly form: PageForm;
  /** The map in use. */
  readonly map: DemoMap;
  readonly rules: RulesOfRoom;
  /** The player is a guest, who reads only what the host has set. */
  readonly still: boolean;
  readonly way: Way;
}

/** The address of the options that are searched for the weather. */
const WEATHER = 'options.weather';

/** The unit restrictions alone are laid out otherwise on a laptop than on a PC. */
const onPhone = (form: PageForm): 'flat' | 'tall' | 'wide' => (form === 'flat' || form === 'tall' ? form : 'wide');

/** How each of them stands over the room. */
const OVER: Readonly<Record<Exclude<Page, 'maps'>, (given: Given) => JSX.Element>> = {
  load: ({ act, form, saves, way }) => h(LoadOverRoom, { ...way, act, form: onPhone(form), saves }),
  map: ({ form, map, onOpened, rules, still, way }) =>
    h(AboutMapOverRoom, { ...way, form: onPhone(form), map, onOpened, options: rules.options.options, still }),
  mods: ({ form, rules, still, way }) => h(Mods, { ...way, form: onPhone(form), ...rules.mods, still }),
  options: ({ form, opened, rules, still, way }) =>
    h(OptionsOverRoom, {
      ...way,
      ...rules.options,
      find: opened === WEATHER ? texts['maps/weather'] : '',
      form: onPhone(form),
      still,
    }),
  units: ({ faction, form, rules, way }) => h(UnitsOverRoom, { ...way, ...rules.bans, faction, form }),
};

const pageOverRoom = (page: Page | undefined, given: Given): JSX.Element | undefined =>
  page === undefined || page === 'maps' ? undefined : OVER[page](given);

export { pageOverRoom };
