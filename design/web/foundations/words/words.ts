// Words of the source with what stands in their braces.
const filled = (text: string, values: Readonly<Record<string, number | string>>): string => {
  let words = text;
  for (const [name, value] of Object.entries(values)) {
    words = words.replaceAll(`{${name}}`, String(value));
  }
  return words;
};

export { filled };
