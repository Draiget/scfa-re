// The viewer: at the top the ways to every area, at the left the pages of the open one, and the page that the address names,
// With its tools above it where it shows a part or a screen.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { useAreas } from './areas/use-areas.ts';
import type { Design } from './design.ts';
import { isStage } from './pages/page-of.ts';
import { usePage } from './pages/use-page.ts';
import { ViewedPage } from './pages/viewed-page.tsx';
import { useRealSize } from './screen/real-size/viewer/use-real-size.ts';
import { Shell } from './shell.tsx';
import { Side } from './side.tsx';
import { TopBar } from './top-bar.tsx';
import { useList } from './use-list.ts';

interface ViewerProperties {
  readonly design: Design;
  /** The address of the start, with a slash at its end. */
  readonly root: string;
}

const LIST = 'preview-side';

const Viewer = ({ design, root }: ViewerProperties): JSX.Element => {
  const { address, go, hrefOf, page, pick } = usePage(design, root);
  const { path } = address;
  const where = useAreas(design, path);
  const { areas, trail } = where;
  const { isAsked, isOpen, listed, onLeave, onTurn } = useList(isStage(page), where);
  const open = useCallback(
    (href: string): void => {
      go(href);
      onLeave();
    },
    [go, onLeave],
  );
  const ways = useMemo(() => ({ go: open, hrefOf }), [hrefOf, open]);
  const hasList = (trail[0]?.entries.length ?? 0) > 0;
  const list = useMemo(
    () => ({ area: hasList ? trail[0]?.name : undefined, id: LIST, isOpen, onTurn }),
    [hasList, isOpen, onTurn, trail],
  );
  const real = useRealSize(address, pick);
  return (
    <Shell list={list} real={real} ways={ways}>
      <TopBar areas={areas} open={path} openArea={trail[0]?.key} title={design.title} />
      <Side
        area={trail[0]?.name}
        id={LIST}
        isAsked={isAsked}
        isOpen={isOpen && hasList}
        listed={listed}
        onClose={onTurn}
      />
      <ViewedPage address={address} areas={areas} design={design} onPick={pick} page={page} trail={trail} />
    </Shell>
  );
};

export { Viewer };
