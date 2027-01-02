// PlayerToMove: a player who can be moved to an open place, with his number, and his name where there is room for it.
import type { JSX } from 'preact';
import { useCallback } from 'preact/hooks';
import { Button } from '#parts/components/actions/button/button.tsx';
import styles from './seat-panel.module.css';

interface OtherSeat {
  readonly name: string;
  readonly place: number;
}

interface Around extends OtherSeat {
  readonly named: boolean;
  readonly onMove: (place: number) => void;
}

const PlayerToMove = ({ name, named, onMove, place }: Around): JSX.Element => {
  const words = `${String(place)} ${name}`;
  const move = useCallback((): void => {
    onMove(place);
  }, [onMove, place]);
  return (
    <span class={styles['person']} title={words}>
      <Button label={named ? words : String(place)} onActivate={move} size="small" />
    </span>
  );
};

export { PlayerToMove };
export type { OtherSeat };
