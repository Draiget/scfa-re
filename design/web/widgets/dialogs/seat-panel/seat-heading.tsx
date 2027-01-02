// SeatHeading: the sign of the place, who has it, and the cross. A name that is cut stands whole over the heading.
import type { JSX } from 'preact';
import { useMemo } from 'preact/hooks';
import type { SeatPanelProperties } from '#generated/widgets/dialogs/seat-panel.ts';
import { PlaceDiamond } from '#parts/components/data-display/place-diamond/place-diamond.tsx';
import { Title } from '#parts/components/data-display/title/title.tsx';
import styles from './seat-panel.module.css';

interface Around extends Pick<SeatPanelProperties, 'colour' | 'faction' | 'kind' | 'onClose' | 'place'> {
  readonly title: string;
}

const SeatHeading = ({ colour, faction, kind, onClose, place, title }: Around): JSX.Element => {
  const badge = useMemo(() => {
    const dress = kind === 'taken' ? { colour, faction } : {};
    return (
      <span class={styles['badge']}>
        <PlaceDiamond colour={dress.colour} faction={dress.faction} kind={kind} place={place} />
      </span>
    );
  }, [colour, faction, kind, place]);
  const handleClose = onClose;
  return (
    <span class={styles['heading']} title={title}>
      <Title badge={badge} closable onClose={handleClose} text={title} />
    </span>
  );
};

export { SeatHeading };
