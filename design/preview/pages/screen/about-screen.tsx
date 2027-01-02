// The panel beside a screen: what it is for, what can be different on it, and where it stands among the others.
import './screen-pages.css';
import type { JSX, VNode } from 'preact';
import type { Design, ShownScreen } from '#preview/design.ts';
import type { Pick } from '#preview/toolbar/pick.ts';
import { ModeChoice } from './mode-choice.tsx';
import { ScreenLinks } from './screen-links.tsx';

interface AboutScreenProperties {
  readonly children: readonly (VNode | undefined)[];
  readonly design: Design;
  /** The id of the panel, which its button names. */
  readonly id: string;
  readonly onPick: Pick;
  readonly options: Readonly<Record<string, string>>;
  readonly screen: ShownScreen;
}

const AboutScreen = ({ children, design, id, onPick, options, screen }: AboutScreenProperties): JSX.Element => (
  <aside aria-label={`About ${screen.name}`} class="preview-about" id={id}>
    <p class="preview-lead">{screen.says}</p>
    {children}
    {screen.modes.map((mode) => (
      <ModeChoice key={mode.id} mode={mode} onPick={onPick} picked={options[mode.id]} />
    ))}
    <ScreenLinks design={design} screen={screen} />
  </aside>
);

export { AboutScreen };
