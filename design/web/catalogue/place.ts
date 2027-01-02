// The element of a page that a program fills.
const placeIn = (page: Document, id: string): HTMLElement => {
  const place = page.querySelector<HTMLElement>(`#${id}`);
  if (place === null) {
    throw new Error(`the page has no element "${id}"`);
  }
  return place;
};

export { placeIn };
