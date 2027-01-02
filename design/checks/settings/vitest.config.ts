// Which tests there are, and where they run: the checks in Node, the parts in a browser without a window.
// No clock ends a test or a hook (0 turns the limit off): a test ends when the work it waits for ends.
import { playwright } from '@vitest/browser-playwright';
import path from 'node:path';
import { defineConfig } from 'vitest/config';

export default defineConfig({
  root: path.resolve(import.meta.dirname, '../..'),
  test: {
    projects: [
      {
        test: {
          environment: 'node',
          hookTimeout: 0,
          include: ['checks/**/*.test.ts', 'preview/**/*.test.ts'],
          name: 'checks',
          testTimeout: 0,
        },
      },
      {
        oxc: { jsx: { importSource: 'preact', runtime: 'automatic' } },
        resolve: { alias: { '#images': path.resolve(import.meta.dirname, '../../../docs/images') } },
        test: {
          browser: {
            enabled: true,
            headless: true,
            instances: [{ browser: 'chromium' }],
            // The Chrome that the computer has: nothing is fetched for a test.
            provider: playwright({ launchOptions: { channel: 'chrome' } }),
            screenshotFailures: false,
          },
          // Vitest gives a condition one second, which a busy computer needs for a picture.
          expect: { poll: { timeout: 60_000 } },
          hookTimeout: 0,
          include: ['web/**/*.test.tsx', 'preview/**/*.test.tsx'],
          name: 'parts',
          setupFiles: ['web/catalogue/patient.ts'],
          testTimeout: 0,
        },
      },
    ],
  },
});
