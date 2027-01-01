// The page that the address names, and behind it the first page, which is kept.
import './pages.css';
import { h } from 'preact';
import type { ComponentProps, JSX } from 'preact';
import { useOpenedPage } from '#preview/use-opened-page.ts';
import { OpenPage } from './open-page.tsx';
import { KeptStart } from './start/kept-start.tsx';

const ViewedPage = (given: ComponentProps<typeof OpenPage>): JSX.Element => {
  const { address, areas, design, page, trail } = given;
  const isStart = page.kind === 'start';
  useOpenedPage(address.path, trail.at(-1)?.name ?? '', design.title);
  // The first page stands last, so that the head of the open page is the first one in the document.
  return (
    <>
      {isStart ? undefined : h(OpenPage, given)}
      <KeptStart areas={areas} design={design} isOpen={isStart} key="start" options={address.options} />
    </>
  );
};

export { ViewedPage };
