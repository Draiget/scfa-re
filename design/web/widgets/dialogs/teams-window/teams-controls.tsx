// Controls: how the teams are made automatically, and balancing them.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import type { TeamsWindowProperties } from '#generated/widgets/dialogs/teams-window.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { ChoiceList } from '#parts/components/selection/choice-list/choice-list.tsx';
import type { Choice } from '#parts/components/selection/choice-list/choice-item.tsx';
import { Segments } from '#parts/components/selection/segments/segments.tsx';
import styles from './teams-window.module.css';

const FILL_TEAMS = [
  { label: '2', value: '2' },
  { label: '3', value: '3' },
  { label: '4', value: '4' },
] as const;

type Given = Pick<
  TeamsWindowProperties,
  'closed' | 'filled' | 'onBalance' | 'onPlaces' | 'onUnfill' | 'open' | 'teamsToFill'
> & {
  /** How the teams are made automatically, by its value. */
  readonly auto: string;
  /** Called with the value that was chosen, so whoever placed the window makes the teams that way. */
  readonly onAuto: (value: string) => void;
  /** Called with how many teams the fill uses, so whoever placed the window keeps it. */
  readonly onFillTeams: (value: string) => void;
};

const TeamsControls = (given: Given): JSX.Element => {
  const { auto, closed, filled, onAuto, onBalance, onFillTeams, onPlaces, onUnfill, open, teamsToFill } = given;
  const autos = useMemo<readonly Choice[]>(
    () =>
      [
        { label: texts['room/auto-off'], value: 'off' },
        { label: texts['room/auto-top-bottom'], value: 'top-bottom' },
        { label: texts['room/auto-left-right'], value: 'left-right' },
        { label: texts['room/auto-odd-even'], value: 'odd-even' },
        { label: texts['room/auto-manual'], value: 'manual' },
      ].map((one) => ({ ...one, chosen: one.value === auto })),
    [auto],
  );
  return (
    <div class={styles['controls']}>
      <span class={styles['heading']}>{texts['room/auto-title']}</span>
      <ChoiceList choices={autos} label={texts['room/auto-title']} onChoose={onAuto} />
      <div class={styles['fill-row']}>
        <span class={styles['fill-words']} title={texts['room/fill-teams']}>
          {texts['room/fill-teams']}
        </span>
        <Segments
          label={texts['room/fill-teams']}
          onChoose={onFillTeams}
          value={String(teamsToFill)}
          values={FILL_TEAMS}
        />
      </div>
      <div class={styles['actions']}>
        <Button label={texts['room/balance']} onActivate={onBalance} size="small" />
        <Button
          disabled={open === 0 && closed === 0}
          label={closed > 0 ? texts['room/open-all'] : texts['room/close-open']}
          onActivate={onPlaces}
          sign="lock"
          size="small"
        />
        <Button disabled={filled === 0} label={texts['room/remove-filled']} onActivate={onUnfill} size="small" />
      </div>
    </div>
  );
};

export { TeamsControls };
