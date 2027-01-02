// Which way the panel over the screen opened from a place of the map. What is used most stands at the pointer, so a panel that
// Opens upwards has its parts turned round. Undefined: it was not opened from a place of the map.
import { createContext } from 'preact';

type Opens = 'down' | 'up' | undefined;

const OpensFromPlace = createContext<Opens>(undefined);

export { OpensFromPlace };
export type { Opens };
