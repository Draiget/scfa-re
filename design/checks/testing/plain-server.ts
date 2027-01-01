// A server as plain as any: the files of one folder, below a folder of its own address. It opens the folder of an address with
// A slash behind it, and answers an address that there is not with the page for it, if the folder has one.
import { once } from 'node:events';
import { readFile, stat } from 'node:fs/promises';
import { createServer } from 'node:http';
import type { ServerResponse } from 'node:http';
import path from 'node:path';

interface PlainServer {
  readonly close: () => Promise<void>;
  /** Of the folder, with a slash at its end. */
  readonly url: string;
}

interface Answer {
  readonly file: string;
  readonly status: number;
  /** Where the browser has to go instead. */
  readonly to?: string;
}

const TYPES: Readonly<Record<string, string>> = {
  '.css': 'text/css',
  '.html': 'text/html',
  '.js': 'text/javascript',
  '.svg': 'image/svg+xml',
};
const INDEX = 'index.html';
const ANY_PORT = 0;
const FOUND = 200;
const MOVED = 301;
const MISSING = 404;

const kindOf = async (file: string): Promise<'file' | 'folder' | 'nothing'> => {
  try {
    const found = await stat(file);
    return found.isDirectory() ? 'folder' : 'file';
  } catch {
    return 'nothing';
  }
};

const answerTo = async (folder: string, asked: string): Promise<Answer> => {
  const file = path.join(folder, asked);
  const kind = await kindOf(file);
  if (kind === 'folder' && asked !== '' && !asked.endsWith('/')) {
    return { file, status: MOVED, to: `${path.posix.basename(asked)}/` };
  }
  const shown = kind === 'folder' ? path.join(file, INDEX) : file;
  return (await kindOf(shown)) === 'file'
    ? { file: shown, status: FOUND }
    : { file: path.join(folder, '404.html'), status: MISSING };
};

const bodyOf = async ({ file, to }: Answer): Promise<Buffer | string> =>
  to === undefined && (await kindOf(file)) === 'file' ? await readFile(file) : '';

type Responding = Readonly<Pick<ServerResponse, 'end' | 'writeHead'>>;

/** The files of a folder, and where that stands in the address, with a slash at both ends. */
interface Served {
  readonly below: string;
  readonly folder: string;
}

const respond = async ({ below, folder }: Served, url: string, response: Responding): Promise<void> => {
  const { pathname } = new URL(url, 'http://plain');
  const told = pathname.startsWith(below)
    ? await answerTo(folder, decodeURIComponent(pathname.slice(below.length)))
    : { file: '', status: MISSING };
  const body = await bodyOf(told);
  response.writeHead(told.status, {
    // As GitHub Pages says it. The stage lies in a frame without an origin, and is empty on a server that does not say it.
    'Access-Control-Allow-Origin': '*',
    'Content-Type': TYPES[path.extname(told.file)] ?? 'application/octet-stream',
    ...(told.to === undefined ? {} : { Location: told.to }),
  });
  response.end(body);
};

const servePlainly = async (folder: string, below: string): Promise<PlainServer> => {
  const server = createServer();
  const answers: Promise<void>[] = [];
  server.on('request', ({ url = '/' }, response) => {
    answers.push(respond({ below, folder }, url, response));
  });
  server.listen(ANY_PORT, '127.0.0.1');
  await once(server, 'listening');
  const address = server.address();
  const port = typeof address === 'object' && address !== null ? address.port : ANY_PORT;
  return {
    close: async (): Promise<void> => {
      await Promise.all(answers);
      server.close();
      server.closeAllConnections();
      await once(server, 'close');
    },
    url: `http://127.0.0.1:${String(port)}${below}`,
  };
};

export { servePlainly };
