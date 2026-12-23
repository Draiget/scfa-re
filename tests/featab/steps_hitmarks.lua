-- Craters and burnt ground (ren_HitMarks) while the 'shelling' scene fires, then once it is quiet: from play height,
-- close, low, from far out, and without the marks for comparison.
if AB_TX == 150 then AB_TY = 0.5 end -- the desert view: the sand's own height
AB_PRESETS = {
    play = { 48, 1.1, 0, 0, 2 },
    close = { 14, 0.8, 0, 2, 0 },
    low = { 30, 0.35, 0, 0, 0 },
    far = { 150, 1.3, 0, 0, 0 },
}
AB_STEPS = {
    { 'warm', { 'ren_Weather 0', 'ren_CloudShadows 0', 'ren_HdrAutoExposure 0', 'ren_HitMarks 1' }, 'play' },
    { 'firing', {}, 'play' }, { 'firing2', {}, 'play' }, { 'firing3', {}, 'play' }, { 'firing4', {}, 'play' },
    { 'firing5', {}, 'play' }, { 'quiet', {}, 'play' }, { 'quiet2', {}, 'play' },
    { 'close', {}, 'close' }, { 'low', {}, 'low' }, { 'far', {}, 'far' }, { 'play', {}, 'play' },
    { 'off', { 'ren_HitMarks 0' }, 'play' },
}
