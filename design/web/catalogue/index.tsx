// The catalogue's page: gives the kit to the viewer.
import '#generated/screens.css';
import { showDesign } from '@scfa-design/preview';
import { design } from './design.ts';
import { drawStates } from './drawn-states.ts';
import { placeIn } from './place.ts';

drawStates();
showDesign(design, placeIn(document, 'index'));
