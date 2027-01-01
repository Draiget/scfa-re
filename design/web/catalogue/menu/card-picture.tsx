// The small picture of a map, as a line or the details of a game show it.
import type { JSX } from 'preact';

interface Around {
  readonly address: string;
}

const CardPicture = ({ address }: Around): JSX.Element => <img alt="" src={address} />;

export { CardPicture };
