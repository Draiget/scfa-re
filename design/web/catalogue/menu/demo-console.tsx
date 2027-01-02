// The first page of the menu in the preview: who plays, and the ways to play.
import type { ComponentProps, JSX } from 'preact';
import { HomeConsole } from '#parts/screens/scenes/home-console/home-console.tsx';
import { WAYS } from './ways.ts';

type Around = Required<Pick<ComponentProps<typeof HomeConsole>, 'faction' | 'form' | 'name' | 'onChoose'>>;

const DemoConsole = ({ faction, form, name, onChoose }: Around): JSX.Element => (
  <HomeConsole faction={faction} form={form} name={name} onChoose={onChoose} ways={WAYS} />
);

export { DemoConsole };
