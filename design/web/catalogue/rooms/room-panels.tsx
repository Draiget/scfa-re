// What lies over the room: the panel that a press on one of its places or buttons opened, at the side where it was pressed.
// The questions — removing a player, leaving, saving a preset under a name — stand in the middle, as the example asks them.
// The panels about people stand in windows/people-windows.tsx, those about the setup in windows/setup-windows.tsx.
import type { JSX } from 'preact';
import { useCallback, useMemo } from 'preact/hooks';
import { goToMenu } from '#catalogue/go-to.ts';
import { NOTHING } from '@scfa-design/preview/hear-shown';
import type { Opening } from '#catalogue/opened.ts';
import { OverScreen } from '#catalogue/over/over-screen.tsx';
import type { Observer } from '#parts/widgets/dialogs/observers-window/observers-window.tsx';
import type { Form } from './form-of-screen.ts';
import { ofOthers } from './demo-players.ts';
import { moreWays } from './more-ways.ts';
import type { Around, Way } from './more-ways.ts';
import { nameOfPanel, panelIn } from './opened-panel.ts';
import type { Panel, Shown } from './opened-panel.ts';
import { peopleWindow } from './windows/people-windows.tsx';
import { setupWindow } from './windows/setup-windows.tsx';
import type { Options } from './over/use-options.ts';
import type { PresetsOfRoom } from './use-presets.ts';
import { RoomNotice } from './room-notice.tsx';
import type { Roster, RosterAction, Seat } from './roster-seats.ts';

/** Opens a panel over the room, in place of the one that is open. */
type Show = (panel: Panel) => void;

/** What every panel over the room gets, from whoever owns the room. */
interface Given {
  readonly act: (action: RosterAction) => void;
  readonly ai?: boolean | undefined;
  readonly at?: 'list' | 'map' | undefined;
  readonly auto: string;
  readonly fillTeams: number;
  readonly form: Form;
  readonly me?: Observer | undefined;
  readonly observers: readonly Observer[];
  readonly onClose: () => void;
  readonly onLeave: () => void;
  readonly onShow: Show;
  readonly options: Options;
  readonly presets: PresetsOfRoom;
  readonly place?: number | undefined;
  readonly seats: readonly Seat[];
  readonly still: boolean;
  readonly watching: boolean;
  /** The ways that have no button of their own on this screen. */
  readonly ways: readonly Way[];
}

type From = 'across' | 'middle' | 'pressed' | 'sheet';

/** Where the panel opens: beside what was pressed, as a sheet on a flat screen, the questions in the middle. */
const fromOf = (kind: Shown, form: Form): From => {
  if (kind === 'kick' || kind === 'leave' || kind === 'look' || kind === 'rename-preset' || kind === 'save-preset') {
    return 'middle';
  }
  if (form === 'flat') {
    return 'sheet';
  }
  return form === 'tall' ? 'across' : 'pressed';
};

/** The place of the map that the panel stands beside. On a flat screen it is a sheet at the end, as from everywhere else. */
const markOf = ({ at, kind, place }: Panel, form: Form): number | undefined =>
  at === 'map' && kind === 'seat' && form !== 'flat' ? place : undefined;

type Placed = Pick<
  Given,
  'act' | 'auto' | 'fillTeams' | 'me' | 'observers' | 'options' | 'presets' | 'seats' | 'watching'
> &
  Pick<Roster, 'notice'>;

/** The panel that is open over the room, and how another is opened. A second press on what opened it closes it. */
const useRoomPanels = (
  placed: Around & Placed,
  { onOpened, opened }: Opening,
): readonly [JSX.Element | undefined, Show] => {
  const shown = useMemo(() => panelIn(opened), [opened]);
  const onClose = useCallback((): void => {
    onOpened(NOTHING);
  }, [onOpened]);
  const onShow = useCallback<Show>(
    (panel) => {
      const { ai = false, kind, place } = panel;
      const isShown = shown?.kind === kind && shown.place === place && shown.ai === ai;
      onOpened(isShown ? NOTHING : nameOfPanel(panel));
    },
    [onOpened, shown],
  );
  const onLeave = useCallback((): void => {
    onClose();
    goToMenu();
  }, [onClose]);
  const given: Given = {
    ...placed,
    ai: shown?.ai,
    at: shown?.at,
    onClose,
    onLeave,
    onShow,
    place: shown?.place,
    still: ofOthers(placed.viewer),
    ways: moreWays(placed),
  };
  const { act, notice } = placed;
  const said = useMemo(() => notice && <RoomNotice act={act} notice={notice} />, [act, notice]);
  const built = shown && (peopleWindow(shown.kind, given) ?? setupWindow(shown.kind, given));
  return [
    shown && built && (
      <OverScreen
        from={fromOf(shown.kind, placed.form)}
        mark={markOf(shown, placed.form)}
        notice={said}
        onClose={onClose}
      >
        {built}
      </OverScreen>
    ),
    onShow,
  ];
};

export { fromOf, useRoomPanels };
export type { From, Given, Show };
