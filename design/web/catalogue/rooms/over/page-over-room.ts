// The page that covers the whole room of the preview. The choice of maps covers the map alone, so it is not one of them.
import { h } from 'preact';
import type { ComponentProps, JSX } from 'preact';
import { Mods } from '#parts/widgets/dialogs/mods/mods.tsx';
import { Rules } from '#parts/widgets/dialogs/rules/rules.tsx';
import { LoadOverRoom } from './load-over-room.tsx';
import { UnitsOverRoom } from './units-over-room.tsx';
import type { Page, Way } from './use-over-room.ts';
import type { RulesOfRoom } from './use-rules.ts';

type Load = Omit<ComponentProps<typeof LoadOverRoom>, keyof Way>;
type Units = Pick<ComponentProps<typeof UnitsOverRoom>, 'faction'>;

interface Given extends Load, Units {
  readonly rules: RulesOfRoom;
  /** The player is a guest, who reads only what the host has set. */
  readonly still: boolean;
  /** How much room the page of the unit restrictions has. */
  readonly unitsForm: ComponentProps<typeof UnitsOverRoom>['form'];
  readonly way: Way;
}

const pageOverRoom = (page: Page | undefined, given: Given): JSX.Element | undefined => {
  const { act, faction, form, rules, saves, still, unitsForm, way } = given;
  switch (page) {
    case 'load': {
      return h(LoadOverRoom, { ...way, act, form, saves });
    }
    case 'mods': {
      return h(Mods, { ...way, ...rules.mods, still });
    }
    case 'options': {
      return h(Rules, { ...way, ...rules.options, still });
    }
    case 'units': {
      return h(UnitsOverRoom, { ...way, ...rules.bans, faction, form: unitsForm });
    }
    default: {
      return undefined;
    }
  }
};

export { pageOverRoom };
