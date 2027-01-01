// The panels over the room that are about its setup, kept here: leaving it, its look, its presets, how the players begin, and More.
import type { JSX } from 'preact';
import { LeaveInRoom } from './leave.tsx';
import { LookOfRoom } from './look.tsx';
import { MoreInRoom } from './more.tsx';
import { PresetsInRoom } from './presets.tsx';
import { SavePresetInRoom } from './save-preset.tsx';
import { SpawnListDemo } from './spawn-list.tsx';
import type { Given as Panels } from '#catalogue/rooms/room-panels.tsx';

/** What a panel about the setup gets: how it is closed, how the room is left, how the preset is saved, the options, and what More opens. */
type Given = Pick<Panels, 'onClose' | 'onLeave' | 'onSavePreset' | 'onShow' | 'options' | 'ways'>;

const setupWindow = (kind: string, given: Given): JSX.Element | undefined => {
  const { onClose, onLeave, onSavePreset, onShow, options, ways } = given;
  switch (kind) {
    case 'leave': {
      return <LeaveInRoom onClose={onClose} onLeave={onLeave} />;
    }
    case 'look': {
      return <LookOfRoom onClose={onClose} />;
    }
    case 'more': {
      return <MoreInRoom onClose={onClose} onShow={onShow} ways={ways} />;
    }
    case 'presets': {
      return <PresetsInRoom onClose={onClose} onSaveAs={onSavePreset} />;
    }
    case 'save-preset': {
      return <SavePresetInRoom onClose={onClose} onSubmit={onClose} />;
    }
    case 'spawn': {
      return <SpawnListDemo onClose={onClose} options={options} />;
    }
    default: {
      return undefined;
    }
  }
};

export { setupWindow };
