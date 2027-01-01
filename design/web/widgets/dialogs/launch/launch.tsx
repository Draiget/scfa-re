// Launch: the count when everybody is ready, three seconds, and Cancel stops it.
import type { JSX } from 'preact';
import type { LaunchProperties } from '#generated/widgets/dialogs/launch.ts';
import { texts } from '#generated/foundations/values.ts';
import { Window } from '#parts/components/overlays/window/window.tsx';
import { filled } from '#parts/foundations/words/words.ts';
import styles from './launch.module.css';

const Launch = ({ map, onClose, players, seconds }: LaunchProperties): JSX.Element => (
  <Window
    className={styles['frame']}
    cancel={texts['menu-games/cancel']}
    onClose={onClose}
    sentence={filled(texts['launch/launch-sentence'], { map, players })}
    title={filled(texts['launch/starts-in'], { seconds })}
  />
);

export { Launch };
