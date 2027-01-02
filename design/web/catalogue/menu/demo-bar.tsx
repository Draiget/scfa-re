// The bar of the menu in the preview.
import type { ComponentProps, JSX } from 'preact';
import { backToRoom } from '#catalogue/go-to.ts';
import { MenuBar } from '#parts/widgets/bars/menu-bar/menu-bar.tsx';
import type { Corners } from './corners/use-corners.ts';
import { RATING } from './corners/words-of-corners.ts';
import { ASIDES, SECTIONS, sectionOf } from './ways.ts';

interface Around extends Pick<ComponentProps<typeof MenuBar>, 'faction' | 'onHome'> {
  readonly corners: Corners;
  /** A room stands open behind the menu. */
  readonly inRoom: boolean;
  readonly onPage: (page: string) => void;
  /** Called with a section, which opens on its page used last. */
  readonly onSection: (section: string) => void;
  readonly open: string | undefined;
  readonly width: NonNullable<ComponentProps<typeof MenuBar>['width']>;
}

const DemoBar = ({ corners, faction, inRoom, onHome, onPage, onSection, open, width }: Around): JSX.Element => {
  const { isSignedIn, name, onAccount, onMore, onNotices, onQuit, unread } = corners;
  return (
    <MenuBar
      aside={sectionOf(open)}
      asides={ASIDES}
      faction={faction}
      name={name}
      notices={unread}
      onAccount={onAccount}
      onAside={onPage}
      onBack={backToRoom}
      onBell={onNotices}
      onHome={onHome}
      onMore={onMore}
      onQuit={onQuit}
      onSection={onSection}
      rating={isSignedIn ? RATING : undefined}
      room={inRoom}
      section={sectionOf(open)}
      sections={SECTIONS}
      version="2026.12"
      width={width}
    />
  );
};

export { DemoBar };
