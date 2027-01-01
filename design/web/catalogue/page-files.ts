// Every page of the viewer as a file of its own, so that any plain server opens it, in any folder. All of them are the one
// Built page; only the way back to the start differs, which its base says.
import { createServer } from 'vite';
import type { Plugin } from 'vite';

const START = 'index.html';
const HEAD = '<head>';
const HERE = './';
/** What a server shows for an address that there is not. It can be any, so only a base of the whole server leads from it. */
const NOT_FOUND = '404.html';

const withBase = (page: string, base: string): string => page.replace(HEAD, `${HEAD}\n    <base href="${base}">`);

const isList = (value: unknown): value is readonly string[] =>
  Array.isArray(value) && value.every((one) => typeof one === 'string');

/** The addresses come from the design that the page shows, which imports pictures and styles, so Vite has to load it. */
const addressesOf = async (config: string): Promise<readonly string[]> => {
  const server = await createServer({
    appType: 'custom',
    configFile: config,
    optimizeDeps: { noDiscovery: true },
    server: { hmr: false, middlewareMode: true, ws: false },
  });
  try {
    const { addresses } = await server.ssrLoadModule('/addresses.ts');
    if (!isList(addresses)) {
      throw new TypeError('addresses.ts has no list of addresses');
    }
    return addresses;
  } finally {
    await server.close();
  }
};

/** A server opens the folder of an address with a slash behind it, so each name in the address is one step back. */
const stepsBack = (address: string): string => '../'.repeat(address.split('/').length);

const pageFiles = (): Plugin => {
  let [base, config] = [HERE, ''];
  return {
    configResolved: (resolved): void => {
      ({ base, configFile: config = '' } = resolved);
    },
    enforce: 'post',
    async generateBundle(_options, bundle): Promise<void> {
      const start = bundle[START];
      if (start?.type !== 'asset') {
        throw new Error(`the build has no ${START}`);
      }
      const page = String(start.source);
      if (base !== HERE) {
        start.source = withBase(page, base);
      }
      const put = (fileName: string, back: string): void => {
        this.emitFile({ fileName, source: withBase(page, base === HERE ? back : base), type: 'asset' });
      };
      for (const address of await addressesOf(config)) {
        if (address !== '') {
          put(`${address}/${START}`, stepsBack(address));
        }
      }
      put(NOT_FOUND, '/');
    },
    name: 'page-files',
    transformIndexHtml: {
      handler: (page, { path: file, server }) =>
        server === undefined || file !== `/${START}` ? page : withBase(page, '/'),
      order: 'pre',
    },
  };
};

export { pageFiles };
