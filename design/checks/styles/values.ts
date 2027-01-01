// Each value in a style sheet of a part comes from a token or stands in permitted.json, so that nothing about the look is
// Written by hand.
import { generate, parse, walk } from 'css-tree';
import type { CssNode, Declaration, List } from 'css-tree';
import { finding } from '#checks/finding.ts';
import type { SourceFile } from '#checks/files/files.ts';
import type { Finding } from '#checks/finding.ts';
import { RAW } from './token-types.ts';
import type { TokenTypes } from './token-types.ts';
import { groupOf, permittedCss } from './permitted.ts';
import type { PermittedGroup } from './permitted.ts';

/** What is wrong with one piece of a value; nothing when it is permitted. */
type Judge = (node: CssNode) => readonly string[];

const wordOf = (node: CssNode): string => generate(node);

const judgeVariable = (children: List<CssNode>, group: PermittedGroup, tokens: TokenTypes): readonly string[] => {
  const [first, ...rest] = children.toArray();
  const name = first === undefined ? '' : wordOf(first);
  const type = tokens.get(name);
  if (rest.length > 0) {
    return [`var(${name}) has a second value for the case that the token is missing; a token is never missing`];
  }
  if (type === undefined) {
    return [`no token defines ${name}`];
  }
  if (type === RAW) {
    return [`${name} is a raw value that only other tokens name; use one that says what it is for`];
  }
  return group.tokens?.includes(type) === true ? [] : [`${name} is a ${type}, which this property does not take`];
};

const judgeIn = (group: PermittedGroup, tokens: TokenTypes): Judge => {
  const words = new Set([...(group.words ?? []), ...permittedCss.everywhere]);
  const judge: Judge = (node) => {
    if (node.type === 'Function') {
      if (node.name === 'var') {
        return judgeVariable(node.children, group, tokens);
      }
      return group.functions?.includes(node.name) === true
        ? node.children.toArray().flatMap((child) => judge(child))
        : [`${node.name}() is not permitted here`];
    }
    if (node.type === 'Operator' || (node.type === 'Identifier' && group.names === true)) {
      return [];
    }
    const word = wordOf(node);
    return words.has(word) ? [] : [`${word} is written by hand; a value comes from a token`];
  };
  return judge;
};

const judgeDeclaration = (declaration: Declaration, tokens: TokenTypes): readonly string[] => {
  const { property, value } = declaration;
  if (declaration.important !== false) {
    return ['!important is not permitted'];
  }
  if (property.startsWith('--')) {
    return ['only the token files define a custom property'];
  }
  const group = groupOf.get(property);
  if (group === undefined) {
    return ['the property is not in the list of the permitted ones'];
  }
  if (value.type !== 'Value') {
    return ['the value cannot be read'];
  }
  const judge = judgeIn(group, tokens);
  return value.children.toArray().flatMap((node) => judge(node));
};

/** Refuses every value in a style sheet that neither comes from a token nor stands in the list of the permitted. */
const checkStyles = (files: readonly SourceFile[], tokens: TokenTypes): readonly Finding[] =>
  files.flatMap(({ name, text }) => {
    const found: Finding[] = [];
    const at = (node: CssNode): string => `${name}:${String(node.loc?.start.line ?? 0)}`;
    const tree = parse(text, {
      onParseError: (fault) => {
        found.push(finding(`${name}:${String(fault.line)}`, fault.message));
      },
      positions: true,
    });
    walk(tree, function visit(node) {
      if (node.type === 'Atrule') {
        const prelude = node.prelude === null ? '' : generate(node.prelude);
        const query = prelude.replaceAll(':', ': ');
        if (!permittedCss.atRules.includes(node.name)) {
          found.push(finding(at(node), `@${node.name} is not permitted`));
        } else if (node.name === 'media' && !permittedCss.media.includes(query)) {
          found.push(finding(at(node), `the condition ${query} is written by hand; sizes come from the tokens`));
        } else if (node.name === 'supports' && !permittedCss.supports.includes(query)) {
          found.push(finding(at(node), `the condition  on a feature is not permitted`));
        }
      }
      if (node.type === 'Rule' && this.atrule?.name === 'keyframes') {
        const step = generate(node.prelude);
        if (step.split(',').some((one) => !permittedCss.keyframes.includes(one))) {
          found.push(finding(at(node), `the step ${step} is written by hand; permitted are from and to`));
        }
      }
      if (node.type === 'Declaration') {
        for (const said of judgeDeclaration(node, tokens)) {
          found.push(finding(at(node), `${node.property}: ${said}`));
        }
      }
    });
    return found;
  });

export { checkStyles };
