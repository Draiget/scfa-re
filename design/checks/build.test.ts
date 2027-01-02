// The built catalogue in a browser, from a server that only hands out files, below a folder of its address: a real part is
// Shown by its page, a real screen through the stage, each page that is linked has its file, and an address that there is not
// Says so. Without a production entry for the stage, the output has no stage.html and this fails before the browser starts.
import { spawn } from 'node:child_process';
import { once } from 'node:events';
import { mkdtemp, readFile, readdir, rm } from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import { text } from 'node:stream/consumers';
import { chromium } from 'playwright';
import type { Browser } from 'playwright';
import { describe, expect, it } from 'vitest';
import { asRecord, asText } from '#checks/record.ts';
import { servePlainly } from '#checks/testing/plain-server.ts';

const ROOT = path.resolve(import.meta.dirname, '..');

const CONFIG = 'web/catalogue/vite.config.ts';

const NO_CODE = -1;
/** Not the first part of the catalogue: that one is also shown for a name that it does not know. */
const PART = 'components/preset-button';
/** The screen shown whole through the stage, as the preview shows it. */
const SCREEN = 'room';
/** Where the built folder lies on the server, as the page of a project does on GitHub Pages. */
const BELOW = '/some/folder/';
/** The pages from whose lists every other page is reached. */
const LISTS = ['screens', 'library', 'foundations'];

/** No time is set on the wait for the whole test: it ends by its events, not by a time. Vitest turns its limit off at 0. */
const NO_LIMIT = 0;

/** The words of the preset button in the source: what it is, and the preset that it is given; read from the file that owns them. */
const sampleWords = async (): Promise<string> => {
  const file = 'source/foundations/words/presets.json';
  const wordsText = await readFile(path.join(ROOT, file), 'utf8');
  const parsed: unknown = JSON.parse(wordsText);
  const words = asRecord(parsed);
  const [title, sample] = ['in-use', 'sample'].map((id) => asText(asRecord(words[id])['english']));
  if (title === '' || sample === '') {
    throw new TypeError(`${file} holds no words for both`);
  }
  return `${title}${sample}`;
};

/** Runs Vite, as the build script does, into a folder of its own; what it says is part of a failure. */
const buildInto = async (folder: string): Promise<void> => {
  const program = spawn(
    process.execPath,
    [path.join(ROOT, 'node_modules', 'vite', 'bin', 'vite.js'), 'build', '--config', CONFIG, '--outDir', folder],
    { cwd: ROOT },
  );
  let code: number | null = NO_CODE;
  program.once('close', (ended: number | null) => {
    code = ended;
  });
  const closed = once(program, 'close');
  const [out, problems] = await Promise.all([text(program.stdout), text(program.stderr)]);
  await closed;
  if (code !== 0) {
    throw new Error(`vite build ended with ${String(code)}:\n${out}${problems}`);
  }
};

interface Shown {
  readonly buttonWords: string;
  /** The buttons of the screen drawn whole through the stage; none when the stage drew nothing. */
  readonly drawnButtons: number;
  /** The linked pages that have no file. */
  readonly missing: readonly string[];
  /** How many pages are linked. */
  readonly pages: number;
}

/** Where the links of one list lead, below the address of the catalogue. */
const linkedFrom = async (browser: Browser, address: string, list: string): Promise<readonly string[]> => {
  const page = await browser.newPage();
  await page.goto(`${address}${list}`, { waitUntil: 'load' });
  await page.getByRole('heading', { level: 1 }).waitFor();
  const links = await page.locator('a[href]').all();
  const written = await Promise.all(links.map(async (link) => await link.getAttribute('href')));
  await page.close();
  const all = written.map((href) => new URL(href ?? '', address)).map(({ origin, pathname }) => `${origin}${pathname}`);
  return all;
};

const linkedPages = async (browser: Browser, address: string): Promise<readonly string[]> => {
  const all = await Promise.all(LISTS.map(async (list) => await linkedFrom(browser, address, list)));
  return [...new Set(all.flat())].map((one) => one.replace(address, ''));
};

/**
 * Opens the built catalogue in Chrome and reads what it shows. The pages render before their load event,
 * So what stands after it is what there is: a part with no sample or a screen that is not drawn fails the
 * Assertions here, with the errors of the page, instead of waiting for what will never come.
 */
const shownInBrowser = async (folder: string): Promise<Shown> => {
  const server = await servePlainly(folder, BELOW);
  try {
    const { url: address } = server;
    const browser = await chromium.launch({ channel: 'chrome' });
    try {
      const errors: string[] = [];
      const page = await browser.newPage();
      page.on('pageerror', (error) => errors.push(error.message));
      page.on('console', (message) => {
        if (message.type() === 'error') {
          errors.push(message.text());
        }
      });
      /** The catalogue page with a real part shown on it, and the words of its button. */
      const catalogueWords = async (): Promise<string> => {
        await page.goto(`${address}${PART}`, { waitUntil: 'load' });
        await page.getByRole('heading', { level: 1, name: 'Preset button' }).waitFor();
        const live = page.locator('.preview-live-part');
        const button = live.locator('button').first();

        expect(errors, 'the catalogue page reported no error').toStrictEqual([]);

        const counts = await Promise.all([live.count(), button.count()]);

        expect(counts).toStrictEqual([1, 1]);

        return (await button.textContent()) ?? '';
      };
      /** The stage, with a real screen drawn through it whole: how many buttons it drew. */
      const stageDrawn = async (): Promise<number> => {
        await page.goto(`${address}stage.html?page=${SCREEN}`, { waitUntil: 'load' });
        const stage = page.locator('#stage');
        // The screen's code comes after the page has loaded, and the stage stays empty until then.
        await stage.locator(':scope > *').waitFor();

        expect(errors, 'the stage reported no error').toStrictEqual([]);
        await expect(stage.count()).resolves.toBe(1);

        const stageText = (await stage.textContent()) ?? '';
        const buttons = await stage.locator('button').count();
        return stageText.includes('is not drawn yet') ? 0 : buttons;
      };
      const buttonWords = await catalogueWords();
      const drawnButtons = await stageDrawn();
      const pages = await linkedPages(browser, address);
      const files = await readdir(folder, { recursive: true });
      const missing = pages.filter((one) => !files.includes(path.join(one, 'index.html')));

      expect(drawnButtons, `the stage drew the screen ${SCREEN}, not its empty message`).toBeGreaterThan(0);

      return { buttonWords, drawnButtons, missing, pages: pages.length };
    } finally {
      await browser.close();
    }
  } finally {
    await server.close();
  }
};

/** What the head of the page says for an address that there is not, on a server of the catalogue alone. */
const saidOfNothing = async (folder: string): Promise<string | null> => {
  const server = await servePlainly(folder, '/');
  const browser = await chromium.launch({ channel: 'chrome' });
  try {
    const page = await browser.newPage();
    await page.goto(`${server.url}no/such/page`, { waitUntil: 'load' });
    return await page.getByRole('heading', { level: 1 }).textContent();
  } finally {
    await browser.close();
    await server.close();
  }
};

describe('the built catalogue', () => {
  it(
    'holds both pages and shows a real part and a real screen in a browser',
    async () => {
      expect.hasAssertions();

      const folder = await mkdtemp(path.join(os.tmpdir(), 'scfa-design-build-'));
      try {
        const built = path.join(folder, 'dist');
        await buildInto(built);
        const [index, stage, expected] = await Promise.all([
          readFile(path.join(built, 'index.html'), 'utf8'),
          readFile(path.join(built, 'stage.html'), 'utf8'),
          sampleWords(),
        ]);

        expect([index.includes('id="index"'), stage.includes('id="stage"')]).toStrictEqual([true, true]);

        const shown = await shownInBrowser(built);

        expect(shown.buttonWords.trim()).toBe(expected);
        expect(shown.missing).toStrictEqual([]);
        expect(shown.pages).toBeGreaterThan(LISTS.length);
        await expect(saidOfNothing(built)).resolves.toBe('There is no such page');
      } finally {
        await rm(folder, { recursive: true });
      }
    },
    NO_LIMIT,
  );
});
