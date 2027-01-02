// The kinds of the left panel of the restrictions, flat: every group, row and choice in its order.
import type { KindGroup } from '#parts/foundations/bans/bans.ts';

/** The kinds of the left panel, flat: every group, row and choice in its order. */
const TREE_DEMO: readonly KindGroup[] = [
  {
    rows: [
      {
        name: 'All units',
        presets: [
          { key: 'T1', word: 'T1' },
          { key: 'T2', word: 'T2' },
          { key: 'T3', word: 'T3' },
          { key: 'T4', word: 'Experimental' },
        ],
      },
      {
        name: 'Land',
        presets: [
          { key: 'LAND', word: 'All' },
          { key: 'T1_LAND_SPAM', word: 'T1' },
          { key: 'T2_LAND_SPAM', word: 'T2' },
          { key: 'T3_LAND_SPAM', word: 'T3' },
        ],
      },
      {
        name: 'Air',
        presets: [
          { key: 'AIR', word: 'All' },
          { key: 'T1_AIR_SPAM', word: 'T1' },
          { key: 'T2_AIR_SPAM', word: 'T2' },
          { key: 'T3_AIR_SPAM', word: 'T3' },
        ],
      },
      {
        name: 'Navy',
        presets: [
          { key: 'NAVAL', word: 'All' },
          { key: 'T1_NAVY_SPAM', word: 'T1' },
          { key: 'T2_NAVY_SPAM', word: 'T2' },
          { key: 'T3_NAVY_SPAM', word: 'T3' },
        ],
      },
      {
        name: 'Buildings',
        presets: [
          { key: 'BASE', word: 'All' },
          { key: 'T1_BASE_SPAM', word: 'T1' },
          { key: 'T2_BASE_SPAM', word: 'T2' },
          { key: 'T3_BASE_SPAM', word: 'T3' },
        ],
      },
      {
        name: 'How it moves',
        presets: [
          { key: 'HOVER', word: 'Hover' },
          { key: 'AMPHIBIOUS', word: 'Amphibious' },
          { key: 'SUBS', word: 'Submarine' },
          { key: 'BOTS', word: 'Bots' },
        ],
      },
    ],
    title: 'Tech level and kind',
  },
  {
    rows: [
      {
        name: 'Point defence',
        presets: [
          { key: 'DIRECTFIRE_BASE', word: 'All' },
          { key: 'DIRECTFIRE_BASE_T1', word: 'T1' },
          { key: 'DIRECTFIRE_BASE_T2', word: 'T2' },
          { key: 'DIRECTFIRE_BASE_T3', word: 'T3' },
        ],
      },
      {
        name: 'Anti-air',
        presets: [
          { key: 'ANTIAIR_BASE', word: 'Buildings' },
          { key: 'ANTIAIR_LAND', word: 'Land' },
          { key: 'ANTIAIR_FIGHTERS', word: 'Fighters' },
          { key: 'ANTIAIR_NAVY', word: 'Ships' },
          { key: 'T3_MOBILE_AA', word: 'Land T3' },
        ],
      },
      {
        name: 'Shields',
        presets: [
          { key: 'SHIELD_BASE', word: 'Buildings' },
          { key: 'SHIELD_LAND', word: 'Land' },
          { key: 'SHIELD_AIR', word: 'Air' },
          { key: 'SHIELD_NAVY', word: 'Ships' },
        ],
      },
      {
        name: 'Anti-missile',
        presets: [
          { key: 'TMLDEF', word: 'Tactical' },
          { key: 'NUKET3DEF', word: 'Nuclear' },
        ],
      },
    ],
    title: 'Defence',
  },
  {
    rows: [
      {
        name: 'Direct fire',
        presets: [
          { key: 'DIRECTFIRE_LAND', word: 'Land' },
          { key: 'DIRECTFIRE_BOTS', word: 'Bots' },
          { key: 'DIRECTFIRE_AIR', word: 'Bombers' },
          { key: 'DIRECTFIRE_GUNSHIPS', word: 'Gunships' },
          { key: 'DIRECTFIRE_NAVY', word: 'Ships' },
        ],
      },
      {
        name: 'T3 air',
        presets: [
          { key: 'T3_AIR_BOMBERS', word: 'Bombers' },
          { key: 'T3_AIR_GUNSHIPS', word: 'Gunships' },
        ],
      },
      {
        name: 'Torpedoes',
        presets: [
          { key: 'TORPEDO_BASE', word: 'Buildings' },
          { key: 'TORPEDO_LAND', word: 'Land' },
          { key: 'TORPEDO_AIR', word: 'Air' },
          { key: 'TORPEDO_BOATS', word: 'Ships' },
        ],
      },
      {
        name: 'Snipes',
        presets: [
          { key: 'SNIPES_AIR', word: 'Air' },
          { key: 'SNIPES_BOTS', word: 'Sniper bots' },
          { key: 'SNIPES_LAND', word: 'Mobile bombs' },
        ],
      },
    ],
    title: 'Attack',
  },
  {
    rows: [
      {
        name: 'Artillery',
        presets: [
          { key: 'T2ARTY', word: 'T2' },
          { key: 'T3ARTY', word: 'Heavy' },
          { key: 'T4ARTY', word: 'Super' },
          { key: 'T3_MOBILE_ARTY', word: 'Mobile T3' },
          { key: 'SATELLITE', word: 'Satellite' },
        ],
      },
      {
        name: 'Tactical',
        presets: [
          { key: 'TMLBASE', word: 'Buildings' },
          { key: 'TMLMOBILE', word: 'Mobile' },
          { key: 'TMLNAVAL', word: 'Ships' },
        ],
      },
      {
        name: 'Nukes',
        presets: [
          { key: 'NUKET3ML', word: 'Buildings' },
          { key: 'NUKENAVAL', word: 'Ships' },
          { key: 'NUKET4ML', word: 'Experimental' },
        ],
      },
    ],
    title: 'Artillery and missiles',
  },
  {
    rows: [
      {
        name: 'Radar',
        presets: [
          { key: 'INTEL_BASE', word: 'Buildings' },
          { key: 'INTEL_LAND', word: 'Land' },
          { key: 'INTEL_AIR', word: 'Air' },
          { key: 'INTEL_SONAR', word: 'Sonar' },
          { key: 'INTEL_OPTICS', word: 'All-seeing' },
        ],
      },
      {
        name: 'Stealth',
        presets: [
          { key: 'STEALTH_BASE', word: 'Buildings' },
          { key: 'STEALTH_LAND', word: 'Land' },
          { key: 'STEALTH_AIR', word: 'Air' },
          { key: 'STEALTH_NAVY', word: 'Ships' },
        ],
      },
    ],
    title: 'Radar and stealth',
  },
  {
    rows: [
      {
        name: 'Income',
        presets: [
          { key: 'MASSINCOME', word: 'Mass' },
          { key: 'ENGYINCOME', word: 'Energy' },
          { key: 'FABS', word: 'Fabricators' },
          { key: 'PARAGON', word: 'Paragon' },
        ],
      },
      {
        name: 'Builders',
        presets: [
          { key: 'ENGINEERS', word: 'Engineers' },
          { key: 'ENGISTATION', word: 'Stations' },
          { key: 'ENGIDRONES', word: 'Drones' },
          { key: 'SUPCOMS', word: 'Sub-commanders' },
          { key: 'SUPPFAC', word: 'Support factories' },
          { key: 'AIR_TANSPORTS', word: 'Transports' },
        ],
      },
    ],
    title: 'Economy and building',
  },
  {
    rows: [
      {
        name: 'Upgrades',
        presets: [
          { key: 'TELE', word: 'Teleport' },
          { key: 'RAS', word: 'Resources' },
          { key: 'TMLPACK', word: 'Missiles' },
          { key: 'BILLY', word: 'Billy nuke' },
          { key: 'CLOAK', word: 'Cloak' },
        ],
      },
    ],
    title: 'Commander upgrades',
  },
];

export { TREE_DEMO };
