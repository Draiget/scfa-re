// MenuBar: the sign and the version of the game, the sections, the notices, the player and the way out.
import type { JSX } from 'preact';
import { first } from '#generated/widgets/bars/menu-bar.ts';
import type { MenuBarProperties } from '#generated/widgets/bars/menu-bar.ts';
import type { icons } from '#generated/foundations/icons.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import { MenuAsides } from './menu-asides.tsx';
import { MenuHome } from './menu-home.tsx';
import { MenuProfile } from './menu-profile.tsx';
import { MoreButton } from './more-button.tsx';
import { SectionTab } from './section-tab.tsx';
import styles from './menu-bar.module.css';

type Sign = keyof (typeof icons)['action'];

interface Aside {
  readonly label: string;
  readonly value: string;
}

interface Entry extends Aside {
  readonly sign: Sign;
}

type Around = Omit<MenuBarProperties, 'onAside' | 'onSection'> & {
  /** The aside that is shown now, by its value. Without one, none is lit. */
  readonly aside: string;
  readonly asides: readonly Aside[];
  /** Called with the aside that was chosen, so whoever placed the bar does it. */
  readonly onAside: (value: string) => void;
  /** Called with the section that was chosen, so whoever placed the bar shows that section. */
  readonly onSection: (value: string) => void;
  /** The section that is shown now, by its value. */
  readonly section: string;
  readonly sections: readonly Entry[];
};

const MenuBar = (given: Around): JSX.Element => {
  const {
    aside,
    asides,
    faction,
    name,
    notices = 0,
    onAccount,
    onAside,
    onBack,
    onBell,
    onHome,
    onMore,
    onQuit,
    onSection,
    rating,
    room = first.room,
    section,
    sections,
    signed = first.signed,
    version,
    width = first.width,
  } = given;
  const game = texts['menu/game-name'];
  const versionLine = filled(texts['menu/version'], { version });
  const isFolded = width === 'folded' || width === 'least';
  const ratingWords = rating === undefined ? undefined : filled(texts['menu/rating'], { rating });
  const note = ratingWords ?? (signed ? '' : texts['menu/not-signed-in']);
  const tabs = sections.map((entry) => (
    <SectionTab
      chosen={entry.value === section}
      key={entry.value}
      label={entry.label}
      onChoose={onSection}
      sign={entry.sign}
      value={entry.value}
    />
  ));
  const back = room && <Button kind="quiet" label={texts['menu/back-to-room']} lit onActivate={onBack} sign="back" />;
  return (
    <header class={styles['frame']} data-width={width}>
      <div class={styles['line']}>
        <MenuHome faction={faction} game={game} onHome={onHome} versionLine={versionLine} />
        <nav aria-label={texts['menu/main-menu']} class={styles['tabs']}>
          {tabs}
        </nav>
        <span class={styles['grow']} />
        <span class={styles['back-slot']}>{back}</span>
        <MenuAsides
          aside={aside}
          asides={asides}
          hasAsides={!isFolded}
          hasBell={width !== 'least'}
          notices={notices}
          onAside={onAside}
          onBell={onBell}
        />
        <MenuProfile name={name} note={note} onAccount={onAccount} />
        {isFolded ? (
          <MoreButton notices={width === 'least' ? notices : 0} onMore={onMore} />
        ) : (
          <Button kind="quiet" label={texts['menu/exit-game']} onActivate={onQuit} />
        )}
      </div>
    </header>
  );
};

export { MenuBar };
