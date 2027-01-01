// LoadBody: the list of the kept games and the detail of the one that is shown, side by side in their panels.
import type { JSX } from 'preact';
import { Fragment, h } from 'preact';
import type { LoadGameProperties } from '#generated/widgets/dialogs/load-game.ts';
import { texts } from '#generated/foundations/values.ts';
import { Button } from '#parts/components/actions/button/button.tsx';
import { SaveRow } from './row.tsx';
import type { KeptGame } from './row.tsx';
import styles from './load-game.module.css';

/** One fact: its caption, and its value with all its words for the pointer that waits on it. */
const fact = (caption: string, value: string): readonly JSX.Element[] => [
  h('dt', { title: caption }, caption),
  h('dd', { title: value }, value),
];

const Facts = (given: { readonly shown: Pick<KeptGame, 'long' | 'map' | 'men' | 'size' | 'when'> }): JSX.Element =>
  h(
    'dl',
    { className: styles['facts'] },
    ...fact(texts['menu-games/map'], given.shown.map),
    ...fact(texts['load-game/played'], given.shown.long),
    ...fact(texts['menu-games/players'], given.shown.men),
    ...fact(texts['load-game/saved-on'], given.shown.when),
    ...fact(texts['load-game/size'], given.shown.size),
  );

interface DetailAround {
  readonly onLoad: () => void;
  readonly onRemove: () => void;
  readonly shown: KeptGame;
}

const Detail = ({ onLoad, onRemove, shown }: DetailAround): JSX.Element =>
  h(
    Fragment,
    {},
    h('span', { className: styles['detailPicture'] }, shown.picture),
    h('h2', { className: styles['name'], title: shown.name }, shown.name),
    h(Facts, { shown }),
    h(
      'span',
      { className: styles['actions'] },
      h(Button, {
        disabled: shown.old === true,
        kind: 'plain',
        label: texts['load-game/load-it'],
        lit: shown.old !== true,
        onActivate: onLoad,
      }),
      h('span', { className: styles['grow'] }),
      h(Button, { kind: 'leave', label: texts['load-game/delete'], onActivate: onRemove }),
    ),
    // Below the buttons: they stand where they stand for every other game.
    shown.old === true &&
      h('p', { className: styles['old'], title: texts['load-game/old-save'] }, texts['load-game/old-save']),
  );

type FormOfPage = NonNullable<LoadGameProperties['form']>;

interface Around {
  readonly form: FormOfPage;
  readonly onChoose: (name: string) => void;
  readonly onLoad: () => void;
  readonly onRemove: () => void;
  readonly saves: readonly KeptGame[];
  readonly shown: KeptGame | undefined;
}

const LoadBody = ({ form, onChoose, onLoad, onRemove, saves, shown }: Around): JSX.Element => {
  if (shown === undefined) {
    return h('p', { className: styles['empty'] }, texts['load-game/no-saves']);
  }
  const rows = saves.map((save) => h(SaveRow, { chosen: save.name === shown.name, key: save.name, onChoose, save }));
  const list = h('div', { className: styles['panel'] }, h('div', { className: styles['list'] }, rows));
  const detail = h('div', { className: styles['detail'] }, h(Detail, { onLoad, onRemove, shown }));
  return h('div', { className: styles['split'], 'data-form': form }, list, detail);
};

export { LoadBody };
