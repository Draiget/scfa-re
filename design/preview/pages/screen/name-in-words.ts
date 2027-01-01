// A name of the source as a person reads it: `lost-connection` is "Lost connection".
const nameInWords = (name: string): string => {
  const words = name.replaceAll('-', ' ');
  return words.charAt(0).toUpperCase() + words.slice(1);
};

export { nameInWords };
