// The servers that the game can play on, one of which is in use.
import type { JSX } from 'preact';
import { OneOf } from './one-of.tsx';
import type { Corners } from './use-corners.ts';
import { SERVERS, TITLES } from './words-of-corners.ts';

interface Around {
  readonly corners: Corners;
}

const ServerWindow = ({ corners: { changeServer, onClose, server } }: Around): JSX.Element => (
  <OneOf chosen={server} names={SERVERS} onChoose={changeServer} onClose={onClose} title={TITLES.server} />
);

export { ServerWindow };
