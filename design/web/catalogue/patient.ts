// A test waits for what it waits for, on a busy computer too: a minute where Vitest would give up after one second. Who finds
// It at once goes on at once, so this is how long a test that fails takes, not one that passes.
import { vi } from 'vitest';

const LONGEST = 60_000;

const { waitFor } = vi;
const patient: typeof waitFor = async (look) => await waitFor(look, LONGEST);
vi.waitFor = patient;
