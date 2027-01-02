// The main menu on a screen of any size, over a battle.
import { h } from 'preact';
import { DemoMenu } from '#catalogue/menu/demo-menu.tsx';
import { formOfMenu } from '#catalogue/menu/form-of-menu.ts';
import type { ScreenSample } from '#catalogue/screen-sample.ts';
import battle from '#images/battle-clear-day.jpg';

const FACTIONS = ['uef', 'aeon', 'cybran', 'seraphim'] as const;

const sample: ScreenSample = {
  choices: ({ across, down }) => ({ space: formOfMenu(across, down).space }),
  draw: ({ across, down, onOpened, opened, options }) => {
    const { bar, battle: sides, form, room } = formOfMenu(across, down);
    return h(DemoMenu, {
      bar,
      battle: sides,
      faction: FACTIONS.find((one) => one === options['faction']) ?? 'uef',
      form,
      inRoom: options['behind'] === 'room',
      onOpened,
      opened,
      room,
    });
  },
  pictures: () => [battle],
};

export { sample };
