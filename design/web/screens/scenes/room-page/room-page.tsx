// RoomPage: where the blocks of the room stand on a screen of each form. Whoever places it gives the blocks.
import type { JSX, VNode } from 'preact';
import { first } from '#generated/screens/scenes/room-page.ts';
import type { RoomPageProperties } from '#generated/screens/scenes/room-page.ts';
import { Ground } from './ground.tsx';
import { MapSide } from './map-side.tsx';
import { PartTabs } from './part-tabs.tsx';
import { RoomBar } from './room-bar.tsx';
import type { Part } from './room-bar.tsx';
import styles from './room-page.module.css';

interface Blocks extends Omit<RoomPageProperties, 'onPart'> {
  /** A page over the map and what is said of it, while one is open. The players and the talk stay in use. */
  readonly beside?: VNode | undefined;
  /** The talk of the room. A skirmish has none. */
  readonly chat?: VNode | undefined;
  readonly foot: VNode;
  /** Above the players. A flat or tall screen has no place for it. */
  readonly head: VNode;
  /** What is said of the map. */
  readonly map: VNode;
  /** Called with the part that a flat or tall screen shall show. Whoever placed the page gives it back as its part. */
  readonly onPart: (part: Part) => void;
  /** A page over the whole room, while one is open. Nothing under it takes a press or a key. */
  readonly over?: VNode | undefined;
  readonly picture: VNode;
  readonly players: VNode;
  readonly rules: readonly VNode[];
  readonly ways: VNode;
}

const RoomPage = (given: Blocks): JSX.Element => {
  const {
    beside,
    chat,
    faction,
    foot,
    form = first.form,
    head,
    map,
    onPart,
    over,
    part: asked = first.part,
    picture,
    players,
    talk = first.talk,
    ways,
  } = given;
  const isInParts = form === 'flat' || form === 'tall';
  const inert = over !== undefined;
  const part = asked === 'chat' && chat === undefined ? 'players' : asked;
  const hasBar = isInParts || form === 'square';
  const rules = <div class={styles['rules']}>{given.rules}</div>;
  return (
    <main class={styles['frame']} data-form={form} data-part={part} data-talk={talk}>
      <Ground faction={faction} />
      <MapSide about={map} beside={beside} inert={inert} picture={picture} ways={hasBar ? undefined : ways}>
        {form === 'square' && rules}
      </MapSide>
      <div class={styles['set']} inert={inert}>
        {!isInParts && <div class={styles['head']}>{head}</div>}
        <div class={styles['players']}>{players}</div>
        <div class={chat === undefined ? styles['rest'] : styles['chat']}>{chat}</div>
        {form !== 'square' && rules}
        {!hasBar && <div class={styles['foot']}>{foot}</div>}
      </div>
      {hasBar && (
        <RoomBar foot={foot} inert={inert} ways={ways}>
          {isInParts ? <PartTabs hasChat={chat !== undefined} onPart={onPart} part={part} /> : undefined}
        </RoomBar>
      )}
      {over}
    </main>
  );
};

export { RoomPage };
