// UnitTile: the picture of a unit on the ground that it stands on, and whether it is banned.
import type { JSX } from 'preact';
import { useCallback, useMemo, useState } from 'preact/hooks';
import { first } from '#generated/components/data-display/unit-tile.ts';
import type { UnitTileProperties } from '#generated/components/data-display/unit-tile.ts';
import { icons } from '#generated/foundations/icons.ts';
import { Drawing } from '#drawing';
import { lettersOf } from '#parts/foundations/bans/names.ts';
import { Pressable } from '#parts/primitives/interaction/pressable/pressable.tsx';
import { Ground } from './ground.tsx';
import styles from './unit-tile.module.css';

interface Around extends Omit<UnitTileProperties, 'onPress'> {
  /** Called with the place, so that all tiles of a list share one answer. Without it the tile only shows its unit. */
  readonly onPress?: ((place: number) => void) | undefined;
  /** The place of the unit among all units. Without it nobody can ask which unit is pointed at. */
  readonly place?: number | undefined;
}

const UnitTile = ({
  ban = first.ban,
  faction,
  ground = first.ground,
  label,
  name,
  onPress,
  picture,
  place,
  size = first.size,
}: Around): JSX.Element => {
  const [isMissing, setMissing] = useState(false);
  const miss = useCallback((): void => {
    setMissing(true);
  }, []);
  const press = useCallback((): void => {
    onPress?.(place ?? 0);
  }, [onPress, place]);
  const isPressed = onPress === undefined || label !== undefined ? undefined : String(ban !== 'none');
  const marks = useMemo(
    () => ({
      'aria-pressed': isPressed,
      'data-ban': ban,
      'data-size': size,
      'data-unit': place === undefined ? undefined : String(place),
    }),
    [ban, isPressed, place, size],
  );
  // The same answer as before spares the whole tile when one of hundreds changes.
  return useMemo(
    () => (
      <Pressable
        class={styles['frame']}
        label={label ?? name}
        marks={marks}
        onActivate={press}
        still={onPress === undefined}
        tip={label === undefined ? undefined : name}
      >
        <span class={styles['stand']} data-faction={faction}>
          <Ground kind={ground} />
        </span>
        {picture === undefined || isMissing ? (
          <span class={styles['letters']}>{lettersOf(name)}</span>
        ) : (
          <img alt="" class={styles['picture']} draggable={false} onError={miss} src={picture} />
        )}
        {ban !== 'none' && (
          <span class={styles['mark']}>
            <Drawing class={styles['bar']} drawn={icons.motif.bar} />
          </span>
        )}
      </Pressable>
    ),
    [ban, faction, ground, isMissing, label, marks, miss, name, onPress, picture, press],
  );
};

export { UnitTile };
