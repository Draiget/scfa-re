// ColourLine: the colours of the game in cells. One that another player has answers nothing, and keeps its place.
import type { JSX } from 'preact';
import { choices, texts } from '#generated/foundations/values.ts';
import { filled } from '#parts/foundations/words/words.ts';
import { ColourCell } from './colour-cell.tsx';
import type { ColourName } from './colour-cell.tsx';
import { Line } from './line.tsx';

interface ColourLineProperties {
  readonly colour?: ColourName | undefined;
  readonly onChoose: (colour: ColourName) => void;
  readonly used: readonly ColourName[];
}

const ColourLine = ({ colour, onChoose, used }: ColourLineProperties): JSX.Element => {
  const cells = choices.player.map((one, index) => (
    <ColourCell
      chosen={colour === one}
      colour={one}
      disabled={used.includes(one)}
      key={one}
      label={filled(texts['players/colour-to-choose'], { colour: index + 1 })}
      onChoose={onChoose}
    />
  ));
  return (
    <Line kind="colours" label={texts['places/colour']}>
      {cells}
    </Line>
  );
};

export { ColourLine };
