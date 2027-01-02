// A line of a table of two columns: a word, and what stands behind it.
import type { JSX, VNode } from 'preact';

interface WordRowProperties {
  readonly children: VNode | string;
  readonly head: string;
}

const WordRow = ({ children, head }: WordRowProperties): JSX.Element => (
  <div class="preview-links">
    <span>{head}</span>
    {typeof children === 'string' ? <span>{children}</span> : children}
  </div>
);

export { WordRow };
