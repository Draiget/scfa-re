// To get: what the game gets for this computer before the player can join.
interface ToGet {
  /** Whether it is the map or a mod. */
  readonly kind: 'map' | 'mod';
  /** Its name, as FAF has it. */
  readonly name: string;
  /** Its size, in the words of whoever placed it. Left out where it has none to show. */
  readonly size?: string | undefined;
}

export type { ToGet };
