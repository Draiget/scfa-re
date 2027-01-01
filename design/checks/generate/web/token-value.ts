// How a token is written in CSS. Terrazzo writes the plain values; the name of the next token stands in place of its
// Value, so that a choice which replaces that one reaches everything that is made of it.
import type { TokenNormalized } from '@terrazzo/token-tools';
import { transformCSSValue } from '@terrazzo/token-tools/css';
import type { TransformCSSValueOptions } from '@terrazzo/token-tools/css';
import { asRecord } from '#checks/record.ts';
import { extensionOf, isReference, nameIn } from '#checks/source/definitions.ts';

const IN_PERCENT = 100;

const percent = (share: number): string => `${String(Number((share * IN_PERCENT).toFixed(1)))}%`;

/** The name of a token is the name of its custom property. */
const variable = (name: string): string => `var(--${name})`;

const plainValueOf = (token: TokenNormalized, options: TransformCSSValueOptions): string => {
  const written: unknown = token.originalValue?.$value;
  if (isReference(written)) {
    return variable(nameIn(written));
  }
  const value = transformCSSValue(token, options);
  if (typeof value !== 'string') {
    throw new TypeError(`${token.id}: a token of the type ${token.$type} has no single value for CSS`);
  }
  return value;
};

const cssValueOf = (token: TokenNormalized, options: TransformCSSValueOptions): string => {
  const value = plainValueOf(token, options);
  const { mix, opacity, unit } = extensionOf(token);
  const { share, with: other } = asRecord(mix);
  if (isReference(other)) {
    return `color-mix(in srgb, ${variable(nameIn(other))} ${percent(Number(share))}, ${value})`;
  }
  return opacity === undefined
    ? `${value}${typeof unit === 'string' ? unit : ''}`
    : `color-mix(in srgb, ${value} ${percent(Number(opacity))}, transparent)`;
};

export { cssValueOf, percent, variable };
