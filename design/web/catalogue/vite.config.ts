// Serves the catalogue to this computer alone, and builds both of its pages.
import { defineConfig } from 'vite';
import { keptFiles } from './kept-files.ts';
import { pageFiles } from './page-files.ts';

export default defineConfig({
  base: './',
  build: {
    // At the root of the design, the one place of built files that the checks leave out.
    // A folder that the caller names keeps what stands in it, unless the caller says --emptyOutDir.
    emptyOutDir: !process.argv.includes('--outDir'),
    outDir: `${import.meta.dirname}/../../dist`,
    rolldownOptions: {
      input: {
        index: `${import.meta.dirname}/index.html`,
        stage: `${import.meta.dirname}/stage.html`,
      },
    },
  },
  oxc: { jsx: { importSource: 'preact', runtime: 'automatic' } },
  plugins: [pageFiles(), keptFiles()],
  preview: { host: '127.0.0.1', open: false },
  // The pictures of our own game: one that is missing stops the build and the server by its name.
  resolve: { alias: { '#images': `${import.meta.dirname}/../../../docs/images` } },
  root: import.meta.dirname,
  // The stage lies in a frame without an origin, as in the one file; it may fetch what it is made of, and nobody else may.
  server: { cors: { origin: 'null' }, host: '127.0.0.1' },
});
