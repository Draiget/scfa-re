// What a browser keeps of the built preview. A file whose name bears its content never changes; of every other one the
// Browser asks whether it is still the same.
import type { Plugin } from 'vite';

const NAMED_BY_CONTENT = '/assets/';
const FOR_EVER = 'public, max-age=31536000, immutable';
const ASK = 'no-cache';

const keptFiles = (): Plugin => ({
  configurePreviewServer: ({ middlewares }): void => {
    middlewares.use(({ url = '' }, response, next) => {
      response.setHeader('Cache-Control', url.startsWith(NAMED_BY_CONTENT) ? FOR_EVER : ASK);
      next();
    });
  },
  name: 'kept-files',
});

export { keptFiles };
