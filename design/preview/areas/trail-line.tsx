// The line itself that says where a page lies: links down to the page, and its name at the end.
import type { JSX } from 'preact';
import { PageLink } from '#preview/address/page-link.tsx';
import type { Entry } from '#preview/list/entries.ts';

interface TrailLineProperties {
  readonly isHead: boolean;
  readonly trail: readonly Entry[];
}

const linkTo = (path: string, name: string): JSX.Element => <PageLink path={path}>{name}</PageLink>;

const TrailLine = ({ isHead, trail }: TrailLineProperties): JSX.Element => {
  const name = trail.at(-1)?.name;
  const isAlone = trail.length === 1 && !isHead;
  return (
    <ol>
      {trail.slice(1, -1).map((step) => (
        <li key={step.key}>{step.path === undefined ? step.name : linkTo(step.path, step.name)}</li>
      ))}
      {isAlone ? undefined : <li>{isHead ? <h1 tabIndex={-1}>{name}</h1> : name}</li>}
    </ol>
  );
};

export { TrailLine };
