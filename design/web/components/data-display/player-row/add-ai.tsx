// The host's button that gives an open place to an AI.
import type { JSX } from 'preact';
import { texts } from '#generated/foundations/values.ts';
import type { PlayerRowProperties } from '#generated/components/data-display/player-row.ts';
import { Button } from '#parts/components/actions/button/button.tsx';

const AddAi = ({ onAddAi }: Pick<PlayerRowProperties, 'onAddAi'>): JSX.Element => (
  <Button kind="quiet" label={texts['actions/add-ai']} onActivate={onAddAi} size="small" />
);

export { AddAi };
