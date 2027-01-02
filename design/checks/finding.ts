// One place that breaks a rule, and how a check hands it over.
/** One place that breaks a rule. A check returns all of them and prints nothing. */
interface Finding {
  readonly place: string;
  readonly says: string;
}

const finding = (place: string, says: string): Finding => ({ place, says });

export { finding };
export type { Finding };
