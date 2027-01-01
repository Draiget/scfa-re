// No setting limits the lines of a file or a function in the design: its one limit counts characters (file-size.ts). The
// Linters' rules for lines are looked for by their names, so that a new version's rule of that kind is found as well.
import { finding } from '#checks/finding.ts';
import type { Finding } from '#checks/finding.ts';
import type { SourceFile } from './files.ts';

/** Oxlint has these on by its categories, so that they have to be off by name. */
const ON_BY_THEMSELVES = ['eslint/max-lines', 'eslint/max-lines-per-function'];

/** A rule by its name and what is set for it. A comment is left out before. */
const RULE = /"(?<rule>[\w/-]*(?:max-?lines|excessive-?lines)[\w-]*)"\s*:\s*(?<value>"[^"]*"|[[{\d])/giu;

const withoutComments = (text: string): string => text.replaceAll(/^\s*\/\/.*$/gmu, '');

const checkLineLimits = (settings: readonly SourceFile[], oxlint: string): readonly Finding[] =>
  settings.flatMap(({ name, text }) => {
    const set = [...withoutComments(text).matchAll(RULE)].map(({ groups }) => ({
      rule: groups?.['rule'] ?? '',
      value: groups?.['value'] ?? '',
    }));
    const off = new Set(set.filter(({ value }) => value === '"off"').map(({ rule }) => rule));
    return [
      ...set
        .filter(({ value }) => value !== '"off"')
        .map(({ rule }) => finding(name, `${rule} limits lines; allowed: "off". The one limit counts characters`)),
      ...(name === oxlint ? ON_BY_THEMSELVES : [])
        .filter((rule) => !off.has(rule) && !set.some((one) => one.rule === rule))
        .map((rule) => finding(name, `${rule} is on by its category; allowed: "off". The one limit counts characters`)),
    ];
  });

export { checkLineLimits };
