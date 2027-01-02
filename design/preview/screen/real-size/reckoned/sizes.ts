// How large a screen really is, and how large it has to be drawn for that. Inches and centimetres are those of the room in
// Which somebody sits, a page pixel is what the browser calls a pixel at its present zoom.
interface Size {
  readonly across: number;
  readonly down: number;
}

/** No screen of a viewer or a device is smaller or larger, in inches from corner to corner. */
const LEAST_INCHES = 3;
const MOST_INCHES = 200;

const CENTIMETRES = 2.54;

/** A bank card, ISO/IEC 7810 ID-1, in centimetres. */
const CARD: Size = { across: 8.56, down: 5.398 };

const isDiagonal = (inches: number): boolean => inches >= LEAST_INCHES && inches <= MOST_INCHES;

/** What somebody typed, or an address says; nothing when it is no diagonal. */
const diagonalIn = (written: string): number | undefined => {
  const inches = written.trim() === '' ? Number.NaN : Number(written);
  return isDiagonal(inches) ? inches : undefined;
};

const acrossCorners = ({ across, down }: Size): number => Math.hypot(across, down);

const scaled = ({ across, down }: Size, by: number): Size => ({ across: across * by, down: down * by });

/** The sides of a screen with this diagonal, in centimetres. */
const centimetresOf = (sides: Size, inches: number): Size =>
  scaled(sides, (inches * CENTIMETRES) / acrossCorners(sides));

/** The diagonal of the viewer's screen when the card, drawn so many page pixels wide, is as large as the one in the hand. */
const diagonalByCard = (screen: Size, cardWidth: number): number =>
  (acrossCorners(screen) * CARD.across) / (cardWidth * CENTIMETRES);

/** How many page pixels the card is wide on a screen with this diagonal. */
const cardWidthOn = (screen: Size, inches: number): number =>
  (acrossCorners(screen) * CARD.across) / (inches * CENTIMETRES);

/** What the rounding of numbers leaves between two sizes that are equal, in page pixels. */
const EQUAL = 0.01;

const fits = (size: Size, room: Size): boolean => size.across <= room.across + EQUAL && size.down <= room.down + EQUAL;

/** The largest scale at which a size fits in a room. */
const largest = (size: Size, room: Size): number => Math.min(room.across / size.across, room.down / size.down);

export {
  CARD,
  LEAST_INCHES,
  MOST_INCHES,
  acrossCorners,
  cardWidthOn,
  centimetresOf,
  diagonalByCard,
  diagonalIn,
  fits,
  largest,
  scaled,
};
export type { Size };
