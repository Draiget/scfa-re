// ModBody: the list of the mods that are shown and the detail of the one that is shown.
import type { JSX } from 'preact';
import { h } from 'preact';
import type { ModsProperties } from '#generated/widgets/dialogs/mods.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { Panel } from '#parts/primitives/surfaces/panel/panel.tsx';
import { ModRow } from './row.tsx';
import type { ModLine } from './row.tsx';
import styles from './mods.module.css';

/** One fact: its caption, and its value with all its words for the pointer that waits on it. */
const fact = (caption: string, value: string): readonly JSX.Element[] => [
  h('dt', { title: caption }, caption),
  h('dd', { title: value }, value),
];

const Facts = (given: { readonly detailed: ModLine }): JSX.Element =>
  h(
    'dl',
    { className: styles['facts'] },
    ...fact(texts['mods/kind'], given.detailed.kind),
    ...fact(texts['load-game/size'], given.detailed.size),
    ...fact(
      texts['mods/everybody-needs'],
      given.detailed.kind === texts['mods/kind-interface'] ? texts['mods/no'] : texts['mods/yes'],
    ),
  );

const Detail = (given: {
  readonly detailed: ModLine | undefined;
  readonly onToggle: (name: string) => void;
}): JSX.Element => {
  const { detailed, onToggle } = given;
  if (detailed === undefined) {
    return h(
      'div',
      { className: styles['detail'] },
      h('p', { className: styles['empty'] }, texts['mods/no-mods-kind']),
    );
  }
  return h(
    'div',
    { className: styles['detail'] },
    h('span', { className: styles['name'], title: detailed.name }, detailed.name),
    h('span', { className: styles['about'], title: detailed.about }, detailed.about),
    h(Facts, { detailed }),
    h(Button, {
      disabled: detailed.bad === true,
      label: detailed.on ? texts['mods/switch-off'] : texts['mods/switch-on'],
      lit: detailed.on,
      onActivate: (): void => {
        onToggle(detailed.name);
      },
    }),
    // Below the button, which stands where it stands for every other mod.
    detailed.bad === true && h('p', { className: styles['bad'], title: texts['mods/mod-bad'] }, texts['mods/mod-bad']),
  );
};

const List = (given: {
  readonly detailed: string | undefined;
  readonly onChoose: (name: string) => void;
  readonly onToggle: (name: string) => void;
  readonly shown: readonly ModLine[];
}): JSX.Element =>
  h(
    'div',
    { className: styles['list'] },
    given.shown.length === 0
      ? h('p', { className: styles['empty'] }, texts['mods/no-mods-kind'])
      : given.shown.map((mod) =>
          h(ModRow, {
            chosen: mod.name === given.detailed,
            key: mod.name,
            mod,
            onChoose: given.onChoose,
            onToggle: given.onToggle,
          }),
        ),
  );

interface Around {
  readonly form: NonNullable<ModsProperties['form']>;
  readonly detailed: ModLine | undefined;
  readonly onChoose: (name: string) => void;
  readonly onToggle: (name: string) => void;
  readonly shown: readonly ModLine[];
}

const ModBody = (given: Around): JSX.Element => {
  const { detailed, form, onChoose, onToggle, shown } = given;
  return (
    <div class={styles['body']} data-form={form}>
      <Panel label={texts['rules/mods']}>
        <List detailed={detailed?.name} onChoose={onChoose} onToggle={onToggle} shown={shown} />
      </Panel>
      <Panel label={detailed?.name ?? texts['rules/mods']}>
        <Detail detailed={detailed} onToggle={onToggle} />
      </Panel>
    </div>
  );
};

export { ModBody };
