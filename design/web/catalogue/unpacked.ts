// Pictures that can be drawn at once. They are held, so that the browser does not let them go before they are drawn.
const held = new Map<string, HTMLImageElement>();

const unpack = async (picture: string): Promise<void> => {
  if (held.has(picture)) {
    return;
  }
  const image = new Image();
  image.src = picture;
  held.set(picture, image);
  try {
    await image.decode();
  } catch {
    // It did not come. The screen that wants it says so itself, and asks for it anew.
    held.delete(picture);
  }
};

const unpacked = async (pictures: readonly string[]): Promise<void> => {
  await Promise.all(
    pictures.map(async (picture) => {
      await unpack(picture);
    }),
  );
};

export { unpacked };
