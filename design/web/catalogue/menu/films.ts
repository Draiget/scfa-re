// The film of the battle behind the menu, recorded by our own engine. It is laid beside the built page and enters no commit.

interface Film {
  readonly src: string;
  /** With its codecs, so that the browser passes over a form that it cannot play without fetching it. */
  readonly type: string;
}

const PLACE = `${import.meta.env.BASE_URL}film/`;

/** The browser plays the first that it can: the small one in AV1, and H.264 where there is no AV1. */
const FILMS: readonly Film[] = [
  { src: `${PLACE}battle-1920.mp4`, type: 'video/mp4; codecs="av01.0.08M.10"' },
  { src: `${PLACE}battle-1920-h264.mp4`, type: 'video/mp4; codecs="avc1.640032"' },
];

export { FILMS };
export type { Film };
