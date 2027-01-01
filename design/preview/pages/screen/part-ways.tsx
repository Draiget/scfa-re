// In the bar of a screen: the ways to the parts that it is built of.
import type { JSX } from 'preact';
import { useCallback, useContext } from 'preact/hooks';
import { WaysOfViewer } from '#preview/address/ways.ts';
import type { Design, ShownScreen } from '#preview/design.ts';
import { linkToPart } from '#preview/pages/path-of-part.ts';
import type { ListChange } from '#preview/toolbar/pick.ts';

interface PartWaysProperties {
  readonly parts: Design['parts'];
  readonly screen: ShownScreen;
}

const NAME = 'Components';

const PartWays = ({ parts, screen }: PartWaysProperties): JSX.Element => {
  const { go, hrefOf } = useContext(WaysOfViewer);
  const open = useCallback(
    ({ currentTarget }: ListChange): void => {
      go(new URL(hrefOf(currentTarget.value), document.baseURI).href);
    },
    [go, hrefOf],
  );
  const own = parts.filter(({ id }) => screen.parts.includes(id)).map((part) => linkToPart(part));
  return (
    <label class="preview-choice preview-part-ways" title="What this screen is built of">
      <select aria-label={NAME} onChange={open} value="">
        <option value="">{NAME}</option>
        {own.map(({ name, path }) => (
          <option key={path} value={path}>
            {name}
          </option>
        ))}
      </select>
    </label>
  );
};

export { PartWays };
