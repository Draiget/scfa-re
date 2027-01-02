// A value as it looks: a colour fills a small square, a sign is drawn. What has no look leaves its place empty.
import type { JSX } from 'preact';
import type { FoundationValue } from '#preview/design.ts';

const SIDE = 24;

const ValuePicture = ({ value: { colour, icon } }: { readonly value: FoundationValue }): JSX.Element => {
  const box = icon?.box ?? SIDE;
  return (
    <svg aria-hidden="true" viewBox={`0 0 ${String(box)} ${String(box)}`}>
      {colour === undefined ? undefined : <rect fill={colour} height={box} width={box} />}
      {icon?.areas.map((area) => (
        <path d={area} fill="currentColor" key={area} />
      ))}
      {icon?.lines.map((line) => (
        <path d={line} fill="none" key={line} stroke="currentColor" />
      ))}
    </svg>
  );
};

export { ValuePicture };
