// How much room the columns have on a screen of each form, and whether what is banned has a column of its own.
const ROOMS = {
  flat: { kinds: 'flat', size: 'middle', sums: false, units: 'flat' },
  middle: { kinds: 'wide', size: 'middle', sums: true, units: 'wide' },
  small: { kinds: 'narrow', size: 'small', sums: false, units: 'narrow' },
  tall: { kinds: 'flat', size: 'middle', sums: false, units: 'flat' },
  wide: { kinds: 'wide', size: 'large', sums: true, units: 'wide' },
} as const;

export { ROOMS };
