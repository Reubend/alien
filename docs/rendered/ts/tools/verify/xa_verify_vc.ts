// [Alien pure view (ts) | 204 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a: any, b: any) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a: any, b: any): any => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a: any, b: any): any { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s: any): any { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out: number[] = [];
  for (const ch of s) {
    const c = ch.codePointAt(0)!;
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i: any): number { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v: any, i: any): any { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_vec_get_or(v: any, i: any, d: any): any { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
}
function al_list_head_or(xs: any, d: any): any { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Create the initial symbolic state with canonical boolean literal terms t (id 0), nil (id 1), and t != nil. */
export function xanStInit(): unknown {
  const t0 = mapPut(mapPut(new Map(), 0n, [sym("app"), cons(sym("bool-lit"), true), null, sym("bool")]), 1n, [sym("app"), cons(sym("bool-lit"), null), null, sym("bool")]);
  const c0 = mapPut(mapPut(new Map(), "bool:t", 0n), "bool:nil", 1n);
  return [2n, t0, c0, null, null, [cons(0n, 1n)], 0n, 0n, null, null];
}

/** Return the reserved symbolic term ID (0) representing boolean true. */
export function xanStTrueId(): unknown {
  return 0n;
}

/** Return the reserved symbolic term ID (1) representing boolean false/nil. */
export function xanStFalseId(): unknown {
  return 1n;
}

/** Return the path's trap-event log: (vec kind term-ids) entries for runtime checks that definitely executed. */
export function xanStEvs(st: unknown): unknown {
  return al_vec_get_or(st, 8n, null);
}

/** Return the equivalence check-mode flag (non-nil: event sites must be justified by the log, never extend it). */
export function xanStMode(st: unknown): unknown {
  return al_vec_get_or(st, 9n, null);
}

/** Allocate a new uncached symbolic term ID with the given descriptor in the state. */
export function xanStAllocFresh(st: unknown, desc: unknown): unknown {
  const id = al_at(st, 0n);
  return cons(
    id,
    [
      al_wrap((id + 1n)),
      mapPut(al_at(st, 1n), id, desc),
      al_at(st, 2n),
      al_at(st, 3n),
      al_at(st, 4n),
      al_at(st, 5n),
      al_at(st, 6n),
      al_at(st, 7n),
      xanStEvs(st),
      xanStMode(st)
    ]
  );
}

/** Hash-cons a deterministic symbolic term by string key so identical expressions share one term ID. */
export function xanStAllocCached(st: unknown, key: unknown, desc: unknown): unknown {
  const tc = al_at(st, 2n);
  if (tc.has(key)) {
    return cons((tc.get(key) ?? null), st);
  } else {
    const id = al_at(st, 0n);
    return cons(
      id,
      [
        al_wrap((id + 1n)),
        mapPut(al_at(st, 1n), id, desc),
        mapPut(tc, key, id),
        al_at(st, 3n),
        al_at(st, 4n),
        al_at(st, 5n),
        al_at(st, 6n),
        al_at(st, 7n),
        xanStEvs(st),
        xanStMode(st)
      ]
    );
  }
}

/** Conjoin a canonical linear inequality hypothesis (lin <= 0) onto a symbolic path state. */
export function xanStAddLe(st: unknown, lin: unknown): unknown {
  return [
    al_at(st, 0n),
    al_at(st, 1n),
    al_at(st, 2n),
    cons(lin, al_at(st, 3n)),
    al_at(st, 4n),
    al_at(st, 5n),
    al_at(st, 6n),
    al_at(st, 7n),
    xanStEvs(st),
    xanStMode(st)
  ];
}

/** Conjoin an exact integer equality (lin = 0) as both lin <= 0 and -lin <= 0. */
export function xanStAddEqInt(st: unknown, lin: unknown): unknown {
  return xanStAddLe(xanStAddLe(st, lin), xanLinNeg(lin));
}

/** Record a term equality hypothesis (t1 = t2), also adding linear equalities when both terms are integers. */
export function xanStAddTeq(st: unknown, t1: unknown, t2: unknown): unknown {
  if ((t1 === t2)) {
    return st;
  } else {
    const s1 = [
      al_at(st, 0n),
      al_at(st, 1n),
      al_at(st, 2n),
      al_at(st, 3n),
      cons(cons(t1, t2), al_at(st, 4n)),
      al_at(st, 5n),
      al_at(st, 6n),
      al_at(st, 7n),
      xanStEvs(st),
      xanStMode(st)
    ];
    const terms = al_at(s1, 1n);
    if ((al_truthy(xanTermIsIntP(t1, terms)) && al_truthy(xanTermIsIntP(t2, terms)))) {
      return xanStAddEqInt(s1, xanLinDiff(t1, t2));
    } else {
      return s1;
    }
  }
}

/** Record a term disequality hypothesis (t1 != t2) onto a symbolic path state. */
export function xanStAddTne(st: unknown, t1: unknown, t2: unknown): unknown {
  return [
    al_at(st, 0n),
    al_at(st, 1n),
    al_at(st, 2n),
    al_at(st, 3n),
    al_at(st, 4n),
    cons(cons(t1, t2), al_at(st, 5n)),
    al_at(st, 6n),
    al_at(st, 7n),
    xanStEvs(st),
    xanStMode(st)
  ];
}

/** Increment the state's verified VC and kernel-checked certificate counters. */
export function xanStBumpVc(st: unknown, nVc: unknown, nCert: unknown): unknown {
  return [
    al_at(st, 0n),
    al_at(st, 1n),
    al_at(st, 2n),
    al_at(st, 3n),
    al_at(st, 4n),
    al_at(st, 5n),
    al_wrap((al_at(st, 6n) + nVc)),
    al_wrap((al_at(st, 7n) + nCert)),
    xanStEvs(st),
    xanStMode(st)
  ];
}

/** Return the state with a replaced trap-event log and check-mode flag (all path facts and counters kept). */
export function xanStWithEvs(st: unknown, evs: unknown, mode: unknown): unknown {
  return [
    al_at(st, 0n),
    al_at(st, 1n),
    al_at(st, 2n),
    al_at(st, 3n),
    al_at(st, 4n),
    al_at(st, 5n),
    al_at(st, 6n),
    al_at(st, 7n),
    evs,
    mode
  ];
}

/** Intern a cached symbolic term constrained to equal a specific exact BigInt constant. */
export function xanStIntConst(st: unknown, n: unknown): unknown {
  const key = ("int:" + al_str(n));
  const tc = al_at(st, 2n);
  if (tc.has(key)) {
    return cons((tc.get(key) ?? null), st);
  } else {
    const ar = xanStAllocCached(st, key, [sym("var"), ("__c_" + al_str(n)), sym("int")]);
    const id = head(ar);
    const s1 = tail(ar);
    const s2 = xanStAddEqInt(s1, xanLinAdd(xanLinVar(id), xanLinConst((0n - n))));
    return cons(id, s2);
  }
}

/** Intern a cached symbolic literal term (string, symbol, or empty list) with its semantic kind. */
export function xanStLit(st: unknown, val: unknown, kind: unknown): unknown {
  const key = ("lit:" + al_str(kind) + ":" + al_str(val));
  return xanStAllocCached(st, key, [sym("app"), cons(sym("lit"), val), null, kind]);
}

/** Conjoin lower and upper integer range hypotheses (lo <= vid <= hi) onto a symbolic state. */
export function xanStAssumeRange(st: unknown, vid: unknown, lo: unknown, hi: unknown): unknown {
  const s1 = xanStAddLe(st, xanLinAdd(xanLinVarC(vid, -1n), xanLinConst(lo)));
  const s2 = xanStAddLe(s1, xanLinAdd(xanLinVar(vid), xanLinConst((0n - hi))));
  return s2;
}

/** Intern the cached non-negative container length term vlen(vid) bounded by [0, xan-vlen-max]. */
export function xanStVlen(st: unknown, vid: unknown): unknown {
  const key = ("vlen:" + al_str(vid));
  const tc = al_at(st, 2n);
  if (tc.has(key)) {
    return cons((tc.get(key) ?? null), st);
  } else {
    const ar = xanStAllocCached(st, key, [sym("app"), sym("vlen"), [vid], sym("int")]);
    const lid = head(ar);
    const s1 = xanStAssumeRange(tail(ar), lid, 0n, xanVlenMax());
    return cons(lid, s1);
  }
}

/** Intern the cached positive ADT structural size term sizeof(tid) >= 1 for termination proofs. */
export function xanStSizeof(st: unknown, tid: unknown): unknown {
  const key = ("sizeof:" + al_str(tid));
  const tc = al_at(st, 2n);
  if (tc.has(key)) {
    return cons((tc.get(key) ?? null), st);
  } else {
    const ar = xanStAllocCached(st, key, [sym("app"), sym("sizeof"), [tid], sym("int")]);
    const sid = head(ar);
    const s1 = xanStAddLe(tail(ar), xanLinAdd(xanLinVarC(sid, -1n), xanLinConst(1n)));
    return cons(sid, s1);
  }
}

/** Format a list of argument term IDs into a comma-separated hash-cons key fragment. */
export function xanIdsKey(ids: unknown, acc: unknown): unknown {
  if ((ids === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xanIdsKey(tail(ids), cons(("," + al_str(head(ids))), acc));
  }
}

/** Intern a cached uninterpreted/interpreted application term (app op arg-ids kind) in the state, keyed by kind. */
export function xanStApp(st: unknown, opKey: unknown, op: unknown, argIds: unknown, kind0: unknown): unknown {
  const kind = xanT12TermKindView(kind0);
  const key = (opKey + ":" + formatSexp(kind) + "(" + xanIdsKey(argIds, null) + ")");
  return xanStAllocCached(st, key, [sym("app"), op, argIds, kind]);
}

/**
 * Check if a state is dead (contradictory under current path hypotheses)
 * Returns (cons 'dead st-bumped) | (cons 'alive st) | (cons 'kernel-err msg)
 */
export function xanStCheckDead(st: unknown): unknown {
  const r = xanProveRefutation(al_at(st, 3n), al_at(st, 4n), al_at(st, 5n), al_at(st, 0n), al_at(st, 1n));
  if (al_eq(head(r), sym("ok"))) {
    return cons(sym("dead"), xanStBumpVc(st, 0n, 1n));
  } else if (al_eq(head(r), sym("kernel-err"))) {
    return r;
  } else {
    return cons(sym("alive"), st);
  }
}

/** Discharge one VC by refuting the state's facts plus the negated-goal hypotheses `hyps`, counting one certified VC. */
// local
function xanVcProveByRefuting(st: unknown, hyps: unknown, desc: unknown): unknown {
  const r = xanProveRefutation(hyps, al_at(st, 4n), al_at(st, 5n), al_at(st, 0n), al_at(st, 1n));
  if (al_eq(head(r), sym("ok"))) {
    return cons(true, xanStBumpVc(st, 1n, 1n));
  } else if (al_eq(head(r), sym("kernel-err"))) {
    return cons(null, tail(r));
  } else {
    return xanErrCat("Verification failed: could not prove ", desc);
  }
}

/** Prove a single linear inequality lin <= 0 on state st (by refuting -lin + 1 <= 0, i.e., lin >= 1) */
export function xanVcProveLe(st: unknown, lin: unknown, desc: unknown): unknown {
  return xanVcProveByRefuting(st, cons(xanLinAdd(xanLinNeg(lin), xanLinConst(1n)), al_at(st, 3n)), desc);
}

/** Prove integer non-zero (v != 0) by refuting v = 0 */
export function xanVcProveNz(st: unknown, vid: unknown, desc: unknown): unknown {
  return xanVcProveByRefuting(st, cons(xanLinVar(vid), cons(xanLinVarC(vid, -1n), al_at(st, 3n))), desc);
}

/** Prove 0 <= idx < len for a vector/tuple access, labelling both VCs with the access description prefix. */
// local
function xanVcProveIndex(st: unknown, idx: unknown, lenId: unknown, what: unknown): unknown {
  return xanLetOk(
    (r1(xanVcProveLe(st, xanLinVarC(idx, -1n), (what + " index >= 0"))))(),
    xanVcProveLe(r1, xanLinLt(idx, lenId), (what + " index < len"))
  );
}

/** Prove integer equality v1 = v2 */
export function xanVcProveIntEq(st: unknown, v1: unknown, v2: unknown, desc: unknown): unknown {
  return xanLetOk(
    (r1(xanVcProveLe(st, xanLinDiff(v1, v2), desc)))(),
    xanVcProveLe(r1, xanLinDiff(v2, v1), desc)
  );
}

/** Prove range lo <= vid <= hi */
export function xanVcProveRange(st: unknown, vid: unknown, lo: unknown, hi: unknown, desc: unknown): unknown {
  return xanLetOk(
    (r1(xanVcProveLe(st, xanLinAdd(xanLinVarC(vid, -1n), xanLinConst(lo)), (desc + " >= " + al_str(lo)))))(),
    xanVcProveLe(r1, xanLinAdd(xanLinVar(vid), xanLinConst((0n - hi))), (desc + " <= " + al_str(hi)))
  );
}

/** Prove all states in a list are dead (used for proving any boolean condition!) */
export function xanVcRefuteAllStates(sts: unknown, desc: unknown, vcAcc: unknown, certAcc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, cons(vcAcc, certAcc));
  } else {
    const st = head(sts);
    const r = xanProveRefutation(al_at(st, 3n), al_at(st, 4n), al_at(st, 5n), al_at(st, 0n), al_at(st, 1n));
    if (al_eq(head(r), sym("ok"))) {
      return xanVcRefuteAllStates(tail(sts), desc, al_wrap((vcAcc + 1n)), al_wrap((certAcc + 1n)));
    } else if (al_eq(head(r), sym("kernel-err"))) {
      return cons(null, tail(r));
    } else {
      return xanErrCat("Verification failed: could not prove ", desc);
    }
  }
}

/** Filter out provably dead states from a list (with branch limit!) */
export function xanVcPruneStates(sts: unknown, acc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, reverse(acc));
  } else {
    const dr = xanStCheckDead(head(sts));
    if (al_eq(head(dr), sym("kernel-err"))) {
      return cons(null, tail(dr));
    } else if (al_eq(head(dr), sym("dead"))) {
      return xanVcPruneStates(tail(sts), acc);
    } else {
      return xanVcPruneStates(tail(sts), cons(tail(dr), acc));
    }
  }
}

/** Filter out provably dead (value, kind, state) evaluation branches using the kernel-gated refuter. */
export function xanVcPruneBranches(brs: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const br = head(brs);
    const dr = xanStCheckDead(al_at(br, 2n));
    if (al_eq(head(dr), sym("kernel-err"))) {
      return cons(null, tail(dr));
    } else if (al_eq(head(dr), sym("dead"))) {
      return xanVcPruneBranches(tail(brs), acc);
    } else {
      return xanVcPruneBranches(tail(brs), cons([al_at(br, 0n), al_at(br, 1n), tail(dr)], acc));
    }
  }
}

/** Does kind k occur in the kind list ks (exact `equal`, kinds may carry pattern or type text)? */
export function xanEvKindInP(k: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (al_equal(k, head(ks))) {
    return true;
  } else {
    return xanEvKindInP(k, tail(ks));
  }
}

/** Are terms a and b provably equal on this path (identical ids, or a kernel-certified refutation of a != b)? */
export function xanEvTermEqP(st: unknown, a: unknown, b: unknown): unknown {
  if ((a === b)) {
    return true;
  } else if ((!(al_equal(xanTermKind(a, al_at(st, 1n)), xanTermKind(b, al_at(st, 1n)))))) {
    return null;
  } else {
    return al_eq(head(xanStCheckDead(xanStAddTne(st, a, b))), sym("dead"));
  }
}

/** Are two term-id lists of equal length pairwise provably equal on this path? */
export function xanEvTermsEqP(st: unknown, as: unknown, bs: unknown): unknown {
  if (((as === null) && (bs === null))) {
    return true;
  } else if (((as === null) || (bs === null))) {
    return null;
  } else if (al_truthy(xanEvTermEqP(st, head(as), head(bs)))) {
    return xanEvTermsEqP(st, tail(as), tail(bs));
  } else {
    return null;
  }
}

/** Does the event log hold an event whose kind is in ks and whose terms are provably equal to tids? */
export function xanEvLoggedP(st: unknown, ks: unknown, tids: unknown, evs: unknown): unknown {
  if ((evs === null)) {
    return null;
  } else if ((al_truthy(xanEvKindInP(al_at(head(evs), 0n), ks)) &&
    al_truthy(xanEvTermsEqP(st, al_at(head(evs), 1n), tids)))) {
    return true;
  } else {
    return xanEvLoggedP(st, ks, tids, tail(evs));
  }
}

/** Append a path fact (never a runtime check) to the trap-event log in every mode, e.g. a `deriv` (r a b) entry. */
export function xanStAddEvFact(st: unknown, kind: unknown, tids: unknown): unknown {
  return xanStWithEvs(st, cons([kind, tids], xanStEvs(st)), xanStMode(st));
}

/**
 * Record an `int-ok` fact for every validated i64 constructor argument: a payload or generic field read back from the
 * freshly built value is bound unvalidated, yet is that same integer term. The fact only ever justifies such an exact
 * read-back (xan-ev-int-ok-rb-p), never a term that is merely provably equal to the argument.
 */
export function xanStAddIntFacts(st: unknown, aids: unknown, aks: unknown): unknown {
  if (((aids === null) || (aks === null))) {
    return st;
  } else if (al_truthy(xanIntKP(head(aks)))) {
    return xanStAddIntFacts(xanStAddEvFact(st, sym("int-ok"), [head(aids)]), tail(aids), tail(aks));
  } else {
    return xanStAddIntFacts(st, tail(aids), tail(aks));
  }
}

/** Is term id x in the id list xs? */
export function xanEvIdInP(x: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((x === head(xs))) {
    return true;
  } else {
    return xanEvIdInP(x, tail(xs));
  }
}

/** Seed the integer-known id set with the terms of logged int/fix61/raw64 checks (runtime checks that executed). */
export function xanEvIntSeed(evs: unknown, acc: unknown): unknown {
  if ((evs === null)) {
    return acc;
  } else if (al_truthy(xanEvKindInP(al_at(head(evs), 0n), [sym("int"), sym("fix"), sym("raw")]))) {
    return xanEvIntSeed(tail(evs), cons(head(al_at(head(evs), 1n)), acc));
  } else {
    return xanEvIntSeed(tail(evs), acc);
  }
}

/** Collect the argument term ids of the `int-ok` facts on this path (validated i64 constructor arguments). */
export function xanEvIntOkIds(evs: unknown, acc: unknown): unknown {
  if ((evs === null)) {
    return acc;
  } else if (al_eq(al_at(head(evs), 0n), sym("int-ok"))) {
    return xanEvIntOkIds(tail(evs), cons(head(al_at(head(evs), 1n)), acc));
  } else {
    return xanEvIntOkIds(tail(evs), acc);
  }
}

/**
 * Is term tid an exact read-back of a validated i64 constructor argument (an `int-ok` id in oks)? Either that argument's
 * own term (a match binder on a constructor term binds the payload term itself) or a struct accessor applied directly to
 * an `smake` term whose accessed argument is one. Structural only: a term that is merely provably equal to such an
 * argument (through a requires equality that never ran, say) is not a read-back, so an unrelated constructor call on a
 * validated x can never stand in for an integer check on an unvalidated element (rev-1 R34 HIGH-2).
 */
export function xanEvIntOkRbP(st: unknown, tid: unknown, oks: unknown): unknown {
  return al_or(
    xanEvIdInP(tid, oks),
    () => (() => {
      const d = ((al_at(st, 1n)).get(tid) ?? null);
      return (
        (!(d === null))
          ? (
            al_eq(al_at(d, 0n), sym("app"))
              ? (
                pairp(al_at(d, 1n))
                  ? (
                    al_eq(head(al_at(d, 1n)), sym("sget"))
                      ? (
                        pairp(al_at(d, 2n))
                          ? (() => {
                            const sd = ((al_at(st, 1n)).get(head(al_at(d, 2n))) ?? null);
                            return (
                              (!(sd === null))
                                ? (
                                  al_eq(al_at(sd, 0n), sym("app"))
                                    ? (
                                      pairp(al_at(sd, 1n))
                                        ? (
                                          al_eq(head(al_at(sd, 1n)), sym("smake"))
                                            ? (
                                              al_eq(tail(al_at(sd, 1n)), head(tail(al_at(d, 1n))))
                                                ? (() => {
                                                  const aid = nth(tail(tail(al_at(d, 1n))), al_at(sd, 2n));
                                                  return ((!(aid === null)) ? xanEvIdInP(aid, oks) : null);
                                                })()
                                                : null
                                            )
                                            : null
                                        )
                                        : null
                                    )
                                    : null
                                )
                                : null
                            );
                          })()
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
    })()
  );
}

/** Add every derivation operand that is an exact int-ok read-back to an integer-known id set. */
export function xanEvIntRbSeed(st: unknown, evs: unknown, oks: unknown, acc: unknown): unknown {
  if ((evs === null)) {
    return acc;
  } else if (al_eq(al_at(head(evs), 0n), sym("deriv"))) {
    const ids = al_at(head(evs), 1n);
    const a1 = (
      ((!(al_truthy(xanEvIdInP(nth(1n, ids), acc)))) &&
        al_truthy(xanEvIntOkRbP(st, nth(1n, ids), oks)))
        ? cons(nth(1n, ids), acc)
        : acc
    );
    const a2 = (
      ((!(al_truthy(xanEvIdInP(nth(2n, ids), a1)))) &&
        al_truthy(xanEvIntOkRbP(st, nth(2n, ids), oks)))
        ? cons(nth(2n, ids), a1)
        : a1
    );
    return xanEvIntRbSeed(st, tail(evs), oks, a2);
  } else {
    return xanEvIntRbSeed(st, tail(evs), oks, acc);
  }
}

/** One closure step over `deriv` (r a b) facts: r known gives a and b; a and b known give r. */
export function xanEvIntStep(k: unknown, evs: unknown): unknown {
  if ((evs === null)) {
    return k;
  } else {
    const e = head(evs);
    if ((!(al_eq(al_at(e, 0n), sym("deriv"))))) {
      return xanEvIntStep(k, tail(evs));
    } else {
      const ids = al_at(e, 1n);
      const r = nth(0n, ids);
      const a = nth(1n, ids);
      const b = nth(2n, ids);
      const k1 = (al_truthy(xanEvIdInP(r, k)) ? (() => {
        const ka = (al_truthy(xanEvIdInP(a, k)) ? k : cons(a, k));
        if (al_truthy(xanEvIdInP(b, ka))) {
          return ka;
        } else {
          return cons(b, ka);
        }
      })() : ((al_truthy(xanEvIdInP(a, k)) && al_truthy(xanEvIdInP(b, k))) ? cons(r, k) : k));
      return xanEvIntStep(k1, tail(evs));
    }
  }
}

/** Saturate the integer-known id set (each step only grows it; the ids are finite). */
export function xanEvIntClose(k: unknown, evs: unknown): unknown {
  const k2 = xanEvIntStep(k, evs);
  if ((xanProperListLen(k2) === xanProperListLen(k))) {
    return k;
  } else {
    return xanEvIntClose(k2, evs);
  }
}

/** Does some id of k provably equal term tid on this path? */
export function xanEvAnyEqP(st: unknown, tid: unknown, k: unknown): unknown {
  if ((k === null)) {
    return null;
  } else if (al_truthy(xanEvTermEqP(st, tid, head(k)))) {
    return true;
  } else {
    return xanEvAnyEqP(st, tid, tail(k));
  }
}

/**
 * Is "term tid is an exact integer" established on this path? Either by a logged int, fix61 or raw64 check (on tid or a
 * provably equal term), closed under derivations, or by an exact read-back of a validated constructor argument (the
 * read-back term itself, or a derivation closed over such read-backs and checks). int-ok facts never close through
 * provable equality: an argument x that some constructor received is not an integer check on any term equal to x.
 */
export function xanEvIntKnownP(st: unknown, tid: unknown): unknown {
  const evs = xanStEvs(st);
  const kc = xanEvIntClose(xanEvIntSeed(evs, null), evs);
  if (al_truthy(xanEvIdInP(tid, kc))) {
    return true;
  } else {
    const oks = xanEvIntOkIds(evs, null);
    if (((!(oks === null)) && al_truthy(xanEvIntOkRbP(st, tid, oks)))) {
      return true;
    } else if (((!(oks === null)) &&
      al_truthy(xanEvIdInP(tid, xanEvIntClose(xanEvIntRbSeed(st, evs, oks, kc), evs))))) {
      return true;
    } else {
      return xanEvAnyEqP(st, tid, kc);
    }
  }
}

/**
 * Is term tid integer-known from exact read-backs alone (an int-ok read-back, or a derivation closed over such
 * read-backs only), with no logged check and no provable equality involved?
 */
export function xanEvIntRbKnownP(st: unknown, tid: unknown, oks: unknown): unknown {
  return al_or(
    xanEvIntOkRbP(st, tid, oks),
    () => xanEvIdInP(tid, xanEvIntClose(xanEvIntRbSeed(st, xanStEvs(st), oks, null), xanStEvs(st)))
  );
}

/**
 * Can this runtime check never trap? An integer check on an exact read-back of a validated constructor argument (or on a
 * derivation over such read-backs), a two-operand numeric check on two of them, or a fix61/raw64 check on one whose range
 * is provable. Such a vacuous check is no trap event, so normal mode never logs it: re-reading x out of a constructor of x
 * tests nothing, and must never stand in for a real check on another term that a requires equality equates with x
 * (rev-1 R34 HIGH-2). In check mode the same check is still justified through xan-ev-int-known-p.
 */
export function xanEvVacuousP(st: unknown, kind: unknown, tids: unknown): unknown {
  const oks = xanEvIntOkIds(xanStEvs(st), null);
  if ((oks === null)) {
    return null;
  } else if (al_eq(kind, sym("int"))) {
    return xanEvIntRbKnownP(st, head(tids), oks);
  } else if ((al_eq(kind, sym("num2")) || al_eq(kind, sym("num2d")) || al_eq(kind, sym("num2i")))) {
    return (
      al_truthy(xanEvIntRbKnownP(st, head(tids), oks))
        ? xanEvIntRbKnownP(st, head(tail(tids)), oks)
        : null
    );
  } else if ((al_eq(kind, sym("fix")) || al_eq(kind, sym("raw")))) {
    return (
      al_truthy(xanEvIntRbKnownP(st, head(tids), oks))
        ? head((
          al_eq(kind, sym("fix"))
            ? xanVcProveRange(st, head(tids), xanFxMin(), xanFxMax(), "vacuous fix61 check")
            : xanVcProveRange(st, head(tids), xanI64RawMin(), xanI64RawMax(), "vacuous raw64 check")
        ))
        : null
    );
  } else {
    return null;
  }
}

/**
 * Error for a runtime check that the other body never performed (so one body may trap where the other returns); the
 * equivalence driver prefixes the function name.
 */
export function xanEvFail(kind: unknown): unknown {
  return cons(
    null,
    ("runtime check (" + formatSexp(kind) + ") performed by one body is missing from the other, so one may trap where the other returns")
  );
}

/**
 * Justify one check-mode event: an identical-kind logged event on provably equal terms, an integer check implied
 * by a logged integer/range check (two known-integer operands never trap: a divisor was proved nonzero on this path),
 * or a fix61/raw64 range provable from the path once integrality is known.
 */
export function xanEvJustify(st: unknown, kind: unknown, tids: unknown): unknown {
  if (al_truthy(xanEvLoggedP(st, (al_eq(kind, sym("raw")) ? [sym("raw"), sym("fix")] : [kind]), tids, xanStEvs(st)))) {
    return cons(true, st);
  } else if ((al_eq(kind, sym("int")) && al_truthy(xanEvIntKnownP(st, head(tids))))) {
    return cons(true, st);
  } else if (((al_eq(kind, sym("num2")) || al_eq(kind, sym("num2d")) || al_eq(kind, sym("num2i"))) &&
    al_truthy(xanEvIntKnownP(st, head(tids))) &&
    al_truthy(xanEvIntKnownP(st, head(tail(tids)))))) {
    return cons(true, st);
  } else if (((al_eq(kind, sym("fix")) || al_eq(kind, sym("raw"))) &&
    al_truthy(xanEvIntKnownP(st, head(tids))))) {
    const r = (
      al_eq(kind, sym("fix"))
        ? xanVcProveRange(st, head(tids), xanFxMin(), xanFxMax(), "equivalence fix61 check")
        : xanVcProveRange(st, head(tids), xanI64RawMin(), xanI64RawMax(), "equivalence raw64 check")
    );
    if (al_truthy(head(r))) {
      return r;
    } else {
      return xanEvFail(kind);
    }
  } else {
    return xanEvFail(kind);
  }
}

/**
 * Record (normal mode), justify (check mode) or ignore (mode 'off) one runtime-check event on a path state; a check that
 * can never trap (xan-ev-vacuous-p) is not recorded.
 */
export function xanStEvent(st: unknown, kind: unknown, tids: unknown): unknown {
  const m = xanStMode(st);
  if ((m === null)) {
    if (al_truthy(xanEvVacuousP(st, kind, tids))) {
      return cons(true, st);
    } else {
      return cons(true, xanStWithEvs(st, cons([kind, tids], xanStEvs(st)), null));
    }
  } else if (al_eq(m, sym("off"))) {
    return cons(true, st);
  } else {
    return xanEvJustify(st, kind, tids);
  }
}

/** Silence event logging/checking on a state (contract evaluation is never executed by compiled code). */
export function xanStEvOff(st: unknown): unknown {
  return xanStWithEvs(st, xanStEvs(st), sym("off"));
}

/** Restore the trap-event log and mode of `from` onto `st` after a silenced contract evaluation. */
export function xanStEvRestore(st: unknown, from: unknown): unknown {
  return xanStWithEvs(st, xanStEvs(from), xanStMode(from));
}

/** Restore the trap-event log and mode of `from` onto every state in a list. */
export function xanStEvRestoreList(sts: unknown, from: unknown, acc: unknown): unknown {
  if ((sts === null)) {
    return reverse(acc);
  } else {
    return xanStEvRestoreList(tail(sts), from, cons(xanStEvRestore(head(sts), from), acc));
  }
}

/** Reset each (env . state) pair to an empty trap-event log in normal mode (the entry state after a silenced requires). */
export function xanStEvResetEsts(ests: unknown, acc: unknown): unknown {
  if ((ests === null)) {
    return reverse(acc);
  } else {
    return xanStEvResetEsts(tail(ests), cons(cons(head(head(ests)), xanStWithEvs(tail(head(ests)), null, null)), acc));
  }
}

/**
 * Global VC Environment accessors
 * genv = (vec smap dmap vmap fnmap tsigs cg cur-fn cur-p-ids cur-decs cur-adt-ps inline-depth sopmap tctx)
 * Return the struct declarations map from the global VC environment.
 */
export function xanGeSmap(g: unknown): unknown {
  return al_at(g, 0n);
}

/** Return the ADT data declarations map from the global VC environment. */
export function xanGeDmap(g: unknown): unknown {
  return al_at(g, 1n);
}

/** Return the ADT variant-to-declaration map from the global VC environment. */
export function xanGeVmap(g: unknown): unknown {
  return al_at(g, 2n);
}

/** Return the parsed defun declarations map from the global VC environment. */
export function xanGeFnmap(g: unknown): unknown {
  return al_at(g, 3n);
}

/** Return the verified typed function signatures map from the global VC environment. */
export function xanGeTsigs(g: unknown): unknown {
  return al_at(g, 4n);
}

/** Return the pure function call graph from the global VC environment. */
export function xanGeCg(g: unknown): unknown {
  return al_at(g, 5n);
}

/** Return the currently verified function name (or nil in contract/equiv contexts to disable self-IH). */
export function xanGeCurFn(g: unknown): unknown {
  return al_at(g, 6n);
}

/** Return the symbolic parameter term IDs of the currently verified function. */
export function xanGeCurPids(g: unknown): unknown {
  return al_at(g, 7n);
}

/** Return the evaluated entry decreases-measure term IDs for the currently verified recursive function. */
export function xanGeCurDecs(g: unknown): unknown {
  return al_at(g, 8n);
}

/** Return the (param-index . term-id) list of ADT parameters used for structural termination. */
export function xanGeCurAdts(g: unknown): unknown {
  return al_at(g, 9n);
}

/** Return the current non-recursive callee inlining depth (capped at 4). */
export function xanGeIdepth(g: unknown): unknown {
  return al_at(g, 10n);
}

/** Return the struct operator lookup table (make-S, S-f, S-with-f) from the global VC environment. */
export function xanGeSopmap(g: unknown): unknown {
  return al_at(g, 11n);
}

/** Return the type resolution context (vec tmap norm-amap tp-bind tp-set ep-set) from the global VC environment. */
export function xanGeTctx(g: unknown): unknown {
  return al_at(g, 12n);
}

/** Return type parameter kinds for annotations in the current function's expressions. */
export function xanGeTparams(g: unknown): unknown {
  const tc = al_vec_get_or(g, 12n, null);
  if ((tc === null)) {
    return null;
  } else {
    return al_at(tc, 2n);
  }
}

/** Change lexical type scope when entering a callee while preserving the verification context. */
export function xanGeWithScope(g: unknown, depth: unknown, tpBind: unknown): unknown {
  const otctx = al_vec_get_or(g, 12n, null);
  const ntctx = (
    (otctx === null)
      ? null
      : [al_at(otctx, 0n), al_at(otctx, 1n), tpBind, al_at(otctx, 3n), al_at(otctx, 4n)]
  );
  return [
    al_at(g, 0n),
    al_at(g, 1n),
    al_at(g, 2n),
    al_at(g, 3n),
    al_at(g, 4n),
    al_at(g, 5n),
    al_at(g, 6n),
    al_at(g, 7n),
    al_at(g, 8n),
    al_at(g, 9n),
    depth,
    al_at(g, 11n),
    ntctx
  ];
}

/** Clone the global VC environment for inlining a callee with updated depth and callee type context. */
export function xanGeWithInline(g: unknown, d: unknown, newTctx: unknown): unknown {
  return [
    al_at(g, 0n),
    al_at(g, 1n),
    al_at(g, 2n),
    al_at(g, 3n),
    al_at(g, 4n),
    al_at(g, 5n),
    al_at(g, 6n),
    al_at(g, 7n),
    al_at(g, 8n),
    al_at(g, 9n),
    d,
    al_at(g, 11n),
    newTctx
  ];
}

/** Clone the global VC environment for verifying a lambda body with self-recursion IH disabled. */
export function xanGeForLambda(g: unknown): unknown {
  return [
    al_at(g, 0n),
    al_at(g, 1n),
    al_at(g, 2n),
    al_at(g, 3n),
    al_at(g, 4n),
    al_at(g, 5n),
    null,
    al_at(g, 7n),
    null,
    al_at(g, 9n),
    al_at(g, 10n),
    al_at(g, 11n),
    al_at(g, 12n)
  ];
}

/** Constrain vlen(vid) = n exactly (a literal or fixed-arity vector/tuple term). */
export function xanStAssumeVlen(st: unknown, vid: unknown, n: unknown): unknown {
  const lr = xanStVlen(st, vid);
  return xanStAddEqInt(tail(lr), xanLinAdd(xanLinVar(head(lr)), xanLinConst((0n - n))));
}

/** Constrain vlen(vid) = N for a fixed-arity (tuple T1 ... TN) symbolic term. */
export function xanStAssumeTupleLen(st: unknown, vid: unknown, tk: unknown): unknown {
  return xanStAssumeVlen(st, vid, xanProperListLen(tail(tk)));
}

/** Resolve a raw type expression inside a function body (bind/mv-let/lambda) into (expanded-type . kind). */
export function xanVcResolveLocalKind(rawTy: unknown, genv: unknown, allowVal: unknown, ctx: unknown): unknown {
  const tctx = xanGeTctx(genv);
  const tmap = al_at(tctx, 0n);
  const normAmap = al_at(tctx, 1n);
  const tpBind = al_at(tctx, 2n);
  const tpSet = al_at(tctx, 3n);
  const epSet = al_at(tctx, 4n);
  return xanLetOk(
    (exp(
      (
        al_truthy(allowVal)
          ? xanResolveRetTypeExpr(rawTy, tmap, normAmap, tpSet, epSet, ctx)
          : xanResolveTypeExpr(rawTy, tmap, normAmap, tpSet, epSet, ctx)
      )
    ))(),
    (al_truthy(xanTypeMentionsFutureP(exp, xanGeSmap(genv), xanGeDmap(genv), new Map())) ? cons(
      null,
      ("Verification error in " + ctx + ": future / (future T) is impure concurrency and fails closed")
    ) : (() => {
      const k = xanTypeKind(exp, xanGeSmap(genv), xanGeDmap(genv), tpBind);
      if ((k === null)) {
        return cons(null, ("Unmodeled type in " + ctx + ": " + al_str(exp)));
      } else {
        return cons(true, cons(exp, k));
      }
    })())
  );
}

/** Build type-param binding map from formal tparams and actual type-arg kinds */
export function xanBindTparams(tps: unknown, ks: unknown, m: unknown): unknown {
  if (((tps === null) || (ks === null))) {
    return m;
  } else {
    return xanBindTparams(tail(tps), tail(ks), mapPut(m, head(tps), head(ks)));
  }
}

/**
 * Unify formal type expression against actual kind to infer polymorphic type parameters (an unvalidated actual
 * binds through its validated shape; trust is tracked on values, never inside type arguments).
 */
export function xanUnifyOne(fty0: unknown, ak0: unknown, tpSet: unknown, bind: unknown): unknown {
  const ak = xanStripUtd(ak0);
  const fty = xanT12FtyBase(fty0);
  if ((symbolp(fty) && tpSet.has(fty))) {
    if (bind.has(fty)) {
      const prev = (bind.get(fty) ?? null);
      if (al_truthy(xanKindCompatP(ak, prev))) {
        return cons(true, bind);
      } else if ((al_truthy(xanT12RefKP(prev)) && al_truthy(xanKindCompatP(ak, xanT12RefKBase(prev))))) {
        return cons(true, bind);
      } else if ((al_eq(prev, sym("empty-list")) && al_truthy(xanListKindP(ak)))) {
        return cons(true, mapPut(bind, fty, ak));
      } else if ((al_eq(prev, sym("null")) &&
        (al_truthy(xanListKindP(ak)) || al_truthy(xanOptKindP(ak)) || al_eq(ak, sym("bool"))))) {
        return cons(true, mapPut(bind, fty, ak));
      } else {
        return cons(null, null);
      }
    } else {
      return cons(true, mapPut(bind, fty, ak));
    }
  } else if ((pairp(fty) && al_truthy(xanProperListP(fty)) && symbolp(head(fty)))) {
    const hs = stringDowncase(al_str(head(fty)));
    const n = xanProperListLen(fty);
    if ((al_equal(hs, "?") && (n === 2n))) {
      if (al_truthy(xanOptKindP(ak))) {
        return xanUnifyOne(head(tail(fty)), tail(ak), tpSet, bind);
      } else if (al_eq(ak, sym("null"))) {
        return cons(true, bind);
      } else {
        return xanUnifyOne(head(tail(fty)), ak, tpSet, bind);
      }
    } else if ((al_equal(hs, "tuple") && (n >= 2n) && al_truthy(xanTupleKindP(ak)))) {
      return xanUnifyList(tail(fty), tail(ak), tpSet, bind);
    } else if ((al_equal(hs, "values") && (n >= 2n) && al_truthy(xanValuesKindP(ak)))) {
      return xanUnifyList(tail(fty), tail(ak), tpSet, bind);
    } else if ((al_equal(hs, "list") && (n === 2n) && pairp(ak) && al_eq(head(ak), sym("list")))) {
      return xanUnifyOne(head(tail(fty)), tail(ak), tpSet, bind);
    } else if ((al_equal(hs, "pid") && (n === 2n) && pairp(ak) && al_eq(head(ak), sym("pid")))) {
      return xanUnifyOne(head(tail(fty)), tail(ak), tpSet, bind);
    } else if ((al_equal(hs, "or") &&
      (n >= 3n) &&
      al_truthy(xanUnionKindP(ak)) &&
      (xanProperListLen(tail(fty)) === xanProperListLen(tail(ak))))) {
      return xanUnifyList(tail(fty), tail(ak), tpSet, bind);
    } else if (((al_equal(hs, "vec") || al_equal(hs, "!vec")) &&
      (n === 2n) &&
      pairp(ak) &&
      al_eq(head(ak), sym("vec")))) {
      return xanUnifyOne(head(tail(fty)), tail(ak), tpSet, bind);
    } else if ((al_equal(hs, "pvec") && (n === 2n) && pairp(ak) && al_eq(head(ak), sym("pvec")))) {
      return xanUnifyOne(head(tail(fty)), tail(ak), tpSet, bind);
    } else if (((al_equal(hs, "map") || al_equal(hs, "!map")) &&
      (n === 3n) &&
      pairp(ak) &&
      al_eq(head(ak), sym("map")) &&
      pairp(tail(ak)))) {
      return xanLetOk(
        (b1(xanUnifyOne(nth(1n, fty), head(tail(ak)), tpSet, bind)))(),
        xanUnifyOne(nth(2n, fty), tail(tail(ak)), tpSet, b1)
      );
    } else if ((al_equal(hs, "pair") &&
      (n === 3n) &&
      pairp(ak) &&
      al_eq(head(ak), sym("pair")) &&
      pairp(tail(ak)))) {
      return xanLetOk(
        (b1(xanUnifyOne(nth(1n, fty), head(tail(ak)), tpSet, bind)))(),
        xanUnifyOne(nth(2n, fty), tail(tail(ak)), tpSet, b1)
      );
    } else if ((al_equal(hs, "fn") &&
      ((n === 3n) || (n === 4n)) &&
      al_truthy(xanProperListP(nth(1n, fty))) &&
      pairp(ak) &&
      (al_eq(head(ak), sym("fn")) || al_eq(head(ak), sym("fn-eff"))))) {
      const akBody = (al_eq(head(ak), sym("fn-eff")) ? tail(tail(ak)) : tail(ak));
      if (pairp(akBody)) {
        return xanLetOk(
          (b1(xanUnifyList(nth(1n, fty), head(akBody), tpSet, bind)))(),
          xanUnifyOne(nth(2n, fty), tail(akBody), tpSet, b1)
        );
      } else {
        return cons(true, bind);
      }
    } else if ((pairp(ak) &&
      (al_eq(head(ak), sym("struct")) || al_eq(head(ak), sym("data"))) &&
      al_eq(head(fty), head(tail(ak))))) {
      return xanUnifyList(tail(fty), tail(tail(ak)), tpSet, bind);
    } else {
      return cons(true, bind);
    }
  } else {
    return cons(true, bind);
  }
}

/** Pointwise-unify formal field types against actual argument kinds to infer generic type parameters. */
export function xanUnifyList(ftys: unknown, aks: unknown, tpSet: unknown, bind: unknown): unknown {
  if (((ftys === null) && (aks === null))) {
    return cons(true, bind);
  } else if (((ftys === null) || (aks === null))) {
    return cons(null, null);
  } else {
    return xanLetOk(
      (r(xanUnifyOne(head(ftys), head(aks), tpSet, bind)))(),
      xanUnifyList(tail(ftys), tail(aks), tpSet, r)
    );
  }
}

/** Extract the list of raw field type expressions from (field-name . field-type) specs. */
export function xanExtractFieldTypes(fspecs: unknown, acc: unknown): unknown {
  if ((fspecs === null)) {
    return reverse(acc);
  } else {
    return xanExtractFieldTypes(tail(fspecs), cons(tail(head(fspecs)), acc));
  }
}

/** Resolve every formal type parameter against a unification map, failing if any remains unconstrained. */
export function xanResolveTpArgs(tps: unknown, bind: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return cons(true, reverse(acc));
  } else if (bind.has(head(tps))) {
    return xanResolveTpArgs(tail(tps), bind, cons((bind.get(head(tps)) ?? null), acc));
  } else {
    return cons(null, null);
  }
}

/** Lookup struct op kind: returns nil or (vec 'make sname) | (vec 'get sname fidx fty) | (vec 'with sname fidx fty) */
export function xanLookupStructOp(sym_2: unknown, smap: unknown, snames: unknown): unknown {
  if ((snames === null)) {
    return null;
  } else {
    const sn = head(snames);
    const sstr = stringDowncase(al_str(sn));
    const srec = (smap.get(sn) ?? null);
    const fields = al_at(srec, 1n);
    if (al_eq(sym_2, sym_2(("make-" + sstr)))) {
      return [sym("make"), sn, srec];
    } else {
      const fr = xanLookupStructFieldOp(sym_2, sstr, sn, srec, fields, 0n);
      if ((!(fr === null))) {
        return fr;
      } else {
        return xanLookupStructOp(sym_2, smap, tail(snames));
      }
    }
  }
}

/** Match a symbol against a struct's generated field accessor (S-f) or updater (S-with-f) names. */
export function xanLookupStructFieldOp(sym_2: unknown, sstr: unknown, sn: unknown, srec: unknown, fields: unknown, idx: unknown): unknown {
  if ((fields === null)) {
    return null;
  } else {
    const f = head(fields);
    const fstr = stringDowncase(al_str(head(f)));
    if (al_eq(sym_2, sym_2((sstr + "-" + fstr)))) {
      return [sym("get"), sn, srec, idx, tail(f)];
    } else if (al_eq(sym_2, sym_2((sstr + "-with-" + fstr)))) {
      return [sym("with"), sn, srec, idx, tail(f)];
    } else {
      return xanLookupStructFieldOp(sym_2, sstr, sn, srec, tail(fields), al_wrap((idx + 1n)));
    }
  }
}

/**
 * Evaluate a list of argument expressions sequentially across branches
 * Returns (cons t (list (vec arg-ids arg-kinds st))) | (cons nil err)
 * Evaluate argument expressions with optional per-argument expected kinds (bidirectional inference)
 */
export function xanVcEvalArgsTyped(args: unknown, expKs: unknown, env: unknown, st: unknown, genv: unknown): unknown {
  return xanVcEvalArgsTypedLoop(args, expKs, env, [[null, null, st]], genv);
}

/** Sequentially symbolically evaluate argument expressions across live branches with a 128-branch explosion cap. */
export function xanVcEvalArgsTypedLoop(args: readonly unknown[], expKs: readonly unknown[], env: unknown, accBrs: unknown, genv: unknown): unknown {
  if ((args === null)) {
    return cons(true, xanVcRevArgBrs(accBrs, null));
  } else {
    const ek = al_list_head_or(expKs, null);
    const nextEks = (pairp(expKs) ? tail(expKs) : null);
    return xanLetOk(
      (r(xanVcEvalArgsStepK(head(args), ek, env, accBrs, genv, null)))(),
      (
        (xanProperListLen(r) > 128n)
          ? cons(null, "Verification failed: branch explosion limit (128) exceeded")
          : xanVcEvalArgsTypedLoop(tail(args), nextEks, env, r, genv)
      )
    );
  }
}

/** Evaluate one argument expression with its expected kind across all currently accumulated branches. */
export function xanVcEvalArgsStepK(arg: unknown, ek: unknown, env: unknown, brs: unknown, genv: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    return xanLetOk(
      (er(xanVcEval(arg, env, al_at(b, 2n), genv, ek)))(nacc(xanVcAppendArgResults(er, al_at(b, 0n), al_at(b, 1n), acc))),
      xanVcEvalArgsStepK(arg, ek, env, tail(brs), genv, nacc)
    );
  }
}

/** Derive bidirectional expected field kinds for an ADT constructor call from an outer expected data kind. */
export function xanVcExpectedAdtArgKs(cname: unknown, genv: unknown, expK: unknown): unknown {
  const vrec = (xanGeVmap(genv).get(cname) ?? null);
  const dname = al_at(vrec, 0n);
  const fspecs = al_at(vrec, 2n);
  if ((pairp(expK) && al_eq(head(expK), sym("data")) && al_eq(head(tail(expK)), dname))) {
    const drec = (xanGeDmap(genv).get(dname) ?? null);
    const tpBind = xanBindTparams(al_at(drec, 0n), tail(tail(expK)), new Map());
    const fkr = xanVcFieldKinds(fspecs, xanGeSmap(genv), xanGeDmap(genv), tpBind, null);
    if (al_truthy(head(fkr))) {
      return tail(fkr);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Derive bidirectional expected field kinds for a make-S call from an outer expected struct kind. */
export function xanVcExpectedStructArgKs(sinfo: unknown, genv: unknown, expK: unknown): unknown {
  if (al_eq(al_at(sinfo, 0n), sym("make"))) {
    const sn = al_at(sinfo, 1n);
    const srec = al_at(sinfo, 2n);
    const fspecs = al_at(srec, 1n);
    if ((pairp(expK) && al_eq(head(expK), sym("struct")) && al_eq(head(tail(expK)), sn))) {
      const tpBind = xanBindTparams(al_at(srec, 0n), tail(tail(expK)), new Map());
      const fkr = xanVcFieldKinds(fspecs, xanGeSmap(genv), xanGeDmap(genv), tpBind, null);
      if (al_truthy(head(fkr))) {
        return tail(fkr);
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Symbolically evaluate a call's argument list without bidirectional expected kinds. */
export function xanVcEvalArgs(args: unknown, env: unknown, st: unknown, genv: unknown): unknown {
  return xanVcEvalArgsTyped(args, null, env, st, genv);
}

/** Untyped-expectation sequential argument evaluator enforcing the 128-branch cap. */
export function xanVcEvalArgsLoop(args: unknown, env: unknown, accBrs: unknown, genv: unknown): unknown {
  if ((args === null)) {
    return cons(true, xanVcRevArgBrs(accBrs, null));
  } else {
    return xanLetOk(
      (r(xanVcEvalArgsStep(head(args), env, accBrs, genv, null)))(),
      (
        (xanProperListLen(r) > 128n)
          ? cons(null, "Verification failed: branch explosion limit (128) exceeded")
          : xanVcEvalArgsLoop(tail(args), env, r, genv)
      )
    );
  }
}

/** Reverse accumulated per-branch argument ID and kind lists back into left-to-right argument order. */
export function xanVcRevArgBrs(brs: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return reverse(acc);
  } else {
    const b = head(brs);
    return xanVcRevArgBrs(tail(brs), cons([reverse(al_at(b, 0n)), reverse(al_at(b, 1n)), al_at(b, 2n)], acc));
  }
}

/** Evaluate one argument expression without an expected kind across all current branches. */
export function xanVcEvalArgsStep(arg: unknown, env: unknown, brs: unknown, genv: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    return xanLetOk(
      (er(xanVcEval(arg, env, al_at(b, 2n), genv, null)))(nacc(xanVcAppendArgResults(er, al_at(b, 0n), al_at(b, 1n), acc))),
      xanVcEvalArgsStep(arg, env, tail(brs), genv, nacc)
    );
  }
}

/** Extend accumulated argument ID/kind prefixes with each branch, rejecting multi-value (values ...) args. */
export function xanVcAppendArgResults(resBrs: unknown, prevIds: unknown, prevKs: unknown, acc: unknown): unknown {
  if ((resBrs === null)) {
    return cons(true, acc);
  } else {
    const rb = head(resBrs);
    if (al_truthy(xanValuesKindP(al_at(rb, 1n)))) {
      return cons(null, "Multi-value (values ...) cannot be used in a single-value argument position");
    } else {
      return xanVcAppendArgResults(tail(resBrs), prevIds, prevKs, cons([cons(al_at(rb, 0n), prevIds), cons(al_at(rb, 1n), prevKs), al_at(rb, 2n)], acc));
    }
  }
}

/** Prove predicate pred holds on state st -> (cons t st-bumped) | (cons nil err) */
export function xanVcProvePred(pred: unknown, env: unknown, st: unknown, genv: unknown, desc: unknown): unknown {
  return xanLetOk(
    (cr(xanVcEvalCond(pred, env, st, genv)))(),
    (() => {
      const fsts = tail(cr);
      return xanLetOk(
        (counts(xanVcRefuteAllStates(fsts, desc, 0n, 0n)))(),
        cons(true, xanStBumpVc(st, ((head(counts) === 0n) ? 1n : head(counts)), tail(counts)))
      );
    })()
  );
}

/** Assume predicate pred holds on a list of states -> (cons t true-states) | (cons nil err) */
export function xanVcAssumePredList(pred: unknown, env: unknown, sts: unknown, genv: unknown, acc: unknown): unknown {
  if ((sts === null)) {
    return xanVcPruneStates(reverse(acc), null);
  } else {
    return xanLetOk(
      (cr(xanVcEvalCond(pred, env, head(sts), genv)))(),
      xanVcAssumePredList(pred, env, tail(sts), genv, xanRevAppend(head(cr), acc))
    );
  }
}

/** Progressively assume a sequence of contract precondition predicates, pruning dead states after each. */
export function xanVcAssumePreds(preds: unknown, env: unknown, sts: unknown, genv: unknown): unknown {
  if ((preds === null)) {
    return cons(true, sts);
  } else {
    return xanLetOk(
      (r(xanVcAssumePredList(head(preds), env, sts, genv, null)))(),
      xanVcAssumePreds(tail(preds), env, r, genv)
    );
  }
}

/** Prove every predicate in a contract clause list (requires or ensures) holds on a symbolic state. */
export function xanVcProvePredsOnSt(preds: unknown, env: unknown, st: unknown, genv: unknown, ctx: unknown): unknown {
  if ((preds === null)) {
    return cons(true, st);
  } else {
    return xanLetOk(
      (r(xanVcProvePred(head(preds), env, st, genv, ctx)))(),
      xanVcProvePredsOnSt(tail(preds), env, r, genv, ctx)
    );
  }
}

/** Evaluate a condition expression into (cons t (cons true-states false-states)) | (cons nil err) */
export function xanVcEvalCond(expr: unknown, env: unknown, st: unknown, genv: unknown): unknown {
  if (al_eq(expr, true)) {
    return cons(true, cons([st], null));
  } else if ((expr === null)) {
    return cons(true, cons(null, [st]));
  } else if (symbolp(expr)) {
    if ((!env.has(expr))) {
      return xanErrCat("Unbound variable in condition: ", al_str(expr));
    } else {
      const bk = (env.get(expr) ?? null);
      const vid = head(bk);
      const k = tail(bk);
      if (al_eq(k, sym("null"))) {
        return cons(true, cons(null, [st]));
      } else if ((!al_truthy(xanBoolishKindP(k)))) {
        return xanErrCat("Non-bool variable used as condition: ", al_str(expr));
      } else {
        return xanLetOk(
          (tPr(xanVcPruneStates([xanStAddTne(st, vid, xanStFalseId())], null)))(fPr(xanVcPruneStates([xanStAddTeq(st, vid, xanStFalseId())], null))),
          cons(true, cons(tPr, fPr))
        );
      }
    }
  } else if ((pairp(expr) && al_truthy(xanProperListP(expr)) && symbolp(head(expr)))) {
    const hd = head(expr);
    const args = tail(expr);
    const alen = xanProperListLen(args);
    if (env.has(hd)) {
      return cons(null, ("Hygiene violation: cannot call local variable '" + al_str(hd) + "' in condition"));
    } else if (al_eq(hd, sym("not"))) {
      if ((!(alen === 1n))) {
        return xanErrCat("Arity error: 'not' expects 1 argument, got ", al_str(alen));
      } else {
        return xanLetOk((r(xanVcEvalCond(head(args), env, st, genv)))(), cons(true, cons(tail(r), head(r))));
      }
    } else if (al_eq(hd, sym("and"))) {
      return xanVcCondAnd(args, env, [st], null, genv);
    } else if (al_eq(hd, sym("or"))) {
      return xanVcCondOr(args, env, null, [st], genv);
    } else if ((al_eq(hd, sym("<")) ||
      al_eq(hd, sym("<=")) ||
      al_eq(hd, sym(">")) ||
      al_eq(hd, sym(">=")) ||
      al_eq(hd, sym("=")) ||
      al_eq(hd, sym("fx<")) ||
      al_eq(hd, sym("fx<=")) ||
      al_eq(hd, sym("fx>")) ||
      al_eq(hd, sym("fx>=")) ||
      al_eq(hd, sym("fx=")))) {
      if ((!(alen === 2n))) {
        return cons(null, ("Arity error: '" + al_str(hd) + "' expects 2 arguments, got " + al_str(alen)));
      } else {
        const isFx = (
          al_eq(hd, sym("fx<")) ||
          (
            al_eq(hd, sym("fx<=")) ||
            (al_eq(hd, sym("fx>")) || (al_eq(hd, sym("fx>=")) || al_eq(hd, sym("fx="))))
          )
        );
        return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanVcCondCmpBrs(hd, isFx, ar, null, null));
      }
    } else if (al_eq(hd, sym("equal"))) {
      if ((!(alen === 2n))) {
        return xanErrCat("Arity error: 'equal' expects 2 arguments, got ", al_str(alen));
      } else {
        return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanVcCondEqualBrs(ar, genv, null, null));
      }
    } else if (al_eq(hd, sym("eq"))) {
      if ((!(alen === 2n))) {
        return xanErrCat("Arity error: 'eq' expects 2 arguments, got ", al_str(alen));
      } else {
        return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanVcCondEqBrs(ar, null, null));
      }
    } else if ((al_eq(hd, sym("null")) || al_eq(hd, sym("pairp")))) {
      if ((!(alen === 1n))) {
        return cons(null, ("Arity error: '" + al_str(hd) + "' expects 1 argument, got " + al_str(alen)));
      } else {
        return xanLetOk((ar(xanVcEval(head(args), env, st, genv, null)))(), xanVcCondListPred(hd, ar, null, null));
      }
    } else if (al_eq(hd, sym("fixnump"))) {
      if ((!(alen === 1n))) {
        return cons(null, ("Arity error: 'fixnump' expects 1 argument, got " + al_str(alen)));
      } else {
        return xanLetOk((ar(xanVcEval(head(args), env, st, genv, null)))(), xanVcCondFixnump(ar, null, null));
      }
    } else if (al_truthy(xanTypePredOpP(hd))) {
      if ((!(alen === 1n))) {
        return cons(null, ("Arity error: '" + al_str(hd) + "' expects 1 argument, got " + al_str(alen)));
      } else {
        return xanLetOk((ar(xanVcEval(head(args), env, st, genv, null)))(), xanVcCondTypePred(hd, ar, null, null));
      }
    } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*")))) {
      if ((alen < 2n)) {
        return cons(null, ("Malformed " + al_str(hd) + " in condition"));
      } else {
        return xanLetOk(
          (br(xanVcEvalLetBinds(head(args), env, [cons(env, st)], al_eq(hd, sym("let*")), genv)))(),
          xanVcCondOverEnvSts(tail(args), br, genv, null, null)
        );
      }
    } else {
      return xanLetOk((er(xanVcEval(expr, env, st, genv, sym("bool"))))(), xanVcCondFromBoolBrs(er, null, null));
    }
  } else {
    return cons(null, "Unsupported expression in boolean condition");
  }
}

/** Extract bare states from a list of (env . state) pairs. */
export function xanVcEstsStates(ests: unknown, acc: unknown): unknown {
  if ((ests === null)) {
    return reverse(acc);
  } else {
    return xanVcEstsStates(tail(ests), cons(tail(head(ests)), acc));
  }
}

/** Symbolically split states across short-circuiting (and ...), narrowing non-null vars across conjuncts. */
export function xanVcCondAndEsts(args: unknown, tests: unknown, fsts: unknown, genv: unknown): unknown {
  if (((args === null) || (tests === null))) {
    return cons(true, cons(xanVcEstsStates(tests, null), fsts));
  } else {
    return xanLetOk(
      (r(xanVcCondMapEsts(head(args), tests, genv, null, null)))(),
      xanVcCondAndEsts(tail(args), head(r), xanAppendFast(fsts, xanVcEstsStates(tail(r), null)), genv)
    );
  }
}

/** Symbolically split states across short-circuiting (and ...), collecting surviving true and false path sets. */
export function xanVcCondAnd(args: unknown, env: unknown, tsts: unknown, fsts: unknown, genv: unknown): unknown {
  return xanVcCondAndEsts(args, xanVcTagEnv(env, tsts, null), fsts, genv);
}

/** Symbolically split states across short-circuiting (or ...), narrowing non-null vars across falsy disjuncts. */
export function xanVcCondOrEsts(args: unknown, tsts: unknown, fests: unknown, genv: unknown): unknown {
  if (((args === null) || (fests === null))) {
    return cons(true, cons(tsts, xanVcEstsStates(fests, null)));
  } else {
    return xanLetOk(
      (r(xanVcCondMapEsts(head(args), fests, genv, null, null)))(),
      xanVcCondOrEsts(tail(args), xanAppendFast(tsts, xanVcEstsStates(head(r), null)), tail(r), genv)
    );
  }
}

/** Symbolically split states across short-circuiting (or ...), collecting surviving true and false path sets. */
export function xanVcCondOr(args: unknown, env: unknown, tsts: unknown, fsts: unknown, genv: unknown): unknown {
  return xanVcCondOrEsts(args, tsts, xanVcTagEnv(env, fsts, null), genv);
}

/** Evaluate a boolean predicate across a list of states and partition into true- and false-state lists. */
export function xanVcCondMapList(pred: unknown, env: unknown, sts: unknown, genv: unknown, tacc: unknown, facc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, cons(reverse(tacc), reverse(facc)));
  } else {
    return xanLetOk(
      (r(xanVcEvalCond(pred, env, head(sts), genv)))(),
      xanVcCondMapList(pred, env, tail(sts), genv, xanRevAppend(head(r), tacc), xanRevAppend(tail(r), facc))
    );
  }
}

/** Evaluate a let/let* body as a boolean condition across each bound (env . state) branch. */
export function xanVcCondOverEnvSts(body: unknown, ests: unknown, genv: unknown, tacc: unknown, facc: unknown): unknown {
  if ((ests === null)) {
    return cons(true, cons(reverse(tacc), reverse(facc)));
  } else {
    const es = head(ests);
    const env1 = head(es);
    const st1 = tail(es);
    if ((tail(body) === null)) {
      return xanLetOk(
        (r(xanVcEvalCond(head(body), env1, st1, genv)))(),
        xanVcCondOverEnvSts(body, tail(ests), genv, xanRevAppend(head(r), tacc), xanRevAppend(tail(r), facc))
      );
    } else {
      return xanLetOk(
        (er(xanVcEvalProgn(body, env1, st1, genv, sym("bool"))))(fr(xanVcCondFromBoolBrs(er, null, null))),
        xanVcCondOverEnvSts(body, tail(ests), genv, xanRevAppend(head(fr), tacc), xanRevAppend(tail(fr), facc))
      );
    }
  }
}

/** Finish a condition split: prune the reversed true/false state accumulators and return (cons t (true . false)). */
// local
function xanVcPruneSplit(tacc: unknown, facc: unknown): unknown {
  return xanLetOk(
    (tp(xanVcPruneStates(reverse(tacc), null)))(fp(xanVcPruneStates(reverse(facc), null))),
    cons(true, cons(tp, fp))
  );
}

/** Prepend the two strict-inequality states a < b and b < a (the integer disequality a != b) onto acc. */
// local
function xanStIntNeStates(st: unknown, a: unknown, b: unknown, acc: unknown): unknown {
  return cons(xanStAddLe(st, xanLinLt(b, a)), cons(xanStAddLe(st, xanLinLt(a, b)), acc));
}

/** Split bool-valued expression branches into truthy (val != nil) and falsy (val = nil) path states. */
export function xanVcCondFromBoolBrs(brs: unknown, tacc: unknown, facc: unknown): unknown {
  if ((brs === null)) {
    return xanVcPruneSplit(tacc, facc);
  } else {
    const b = head(brs);
    const vid = al_at(b, 0n);
    const k = al_at(b, 1n);
    const st = al_at(b, 2n);
    if ((!al_truthy(xanBoolishKindP(k)))) {
      return xanErrCat("Expected bool expression in condition, got ", al_str(k));
    } else {
      return xanVcCondFromBoolBrs(tail(brs), cons(xanStAddTne(st, vid, xanStFalseId()), tacc), cons(xanStAddTeq(st, vid, xanStFalseId()), facc));
    }
  }
}

/**
 * Admissible int operand kinds for a comparison (or a validated-result arithmetic op): both validated, or exactly
 * one unvalidated and non-fx (the runtime traps on any non-integer operand there, so exact integer semantics hold).
 */
export function xanIntOperandsOkP(ka: unknown, kb: unknown, isFx: unknown): unknown {
  if (al_truthy(isFx)) {
    return (al_eq(ka, sym("int")) && al_eq(kb, sym("int")));
  } else {
    return al_or(
      (al_truthy(xanIntKP(ka)) ? xanIntKP(kb) : null),
      () => al_or(
        (al_truthy(xanIntKP(ka)) ? xanUtdIntP(kb) : null),
        () => (al_truthy(xanUtdIntP(ka)) ? xanIntKP(kb) : null)
      )
    );
  }
}

/**
 * True for the exact unbounded integer kind, validated or read back unvalidated. Arithmetic over one may never
 * report the fix61-bounded `i64` kind: a downstream `i64` boundary assumes a range from that kind, and nothing
 * ever proved one for an exact `int`.
 */
export function xanExintIshP(k: unknown): unknown {
  return (al_eq(k, sym("exint")) ? true : (al_truthy(xanUtdP(k)) ? al_eq(tail(k), sym("exint")) : null));
}

/**
 * Result kind of a non-fx int arithmetic op, or nil when inadmissible: two unvalidated operands give an unvalidated
 * result (float + float does not trap), any validated operand gives a validated int (mixed operands trap). An
 * exact `int` operand carries its exactness into the result, so the result never crosses an `i64` boundary free.
 */
export function xanArithResultKind(ka: unknown, kb: unknown, isFx: unknown): unknown {
  const ex = al_or(xanExintIshP(ka), () => xanExintIshP(kb));
  if (al_truthy(xanIntOperandsOkP(ka, kb, isFx))) {
    if (al_truthy(ex)) {
      return sym("exint");
    } else {
      return sym("int");
    }
  } else if (((!al_truthy(isFx)) && al_truthy(xanUtdIntP(ka)) && al_truthy(xanUtdIntP(kb)))) {
    if (al_truthy(ex)) {
      return cons(sym("utd"), sym("exint"));
    } else {
      return cons(sym("utd"), sym("int"));
    }
  } else {
    return null;
  }
}

/** Split numeric comparison branches (<, <=, >, >=, =, fx*) into true/false linear constraints, proving fixnum bounds on fx*. */
export function xanVcCondCmpBrs(op: unknown, isFx: unknown, brs: unknown, tacc: unknown, facc: unknown): unknown {
  if ((brs === null)) {
    return xanVcPruneSplit(tacc, facc);
  } else {
    const b = head(brs);
    const a = nth(0n, al_at(b, 0n));
    const v2 = nth(1n, al_at(b, 0n));
    const ka = nth(0n, al_at(b, 1n));
    const kb = nth(1n, al_at(b, 1n));
    const st0 = al_at(b, 2n);
    if ((!(al_truthy(xanIntOperandsOkP(ka, kb, isFx))))) {
      return cons(
        null,
        ("Numeric comparison '" + al_str(op) + "' requires int operands, got " + al_str(ka) + " and " + al_str(kb))
      );
    } else {
      return xanLetOk(
        (sr(
          (al_truthy(isFx) ? xanLetOk(
            (r1(xanVcProveRange(st0, a, xanFxMin(), xanFxMax(), (al_str(op) + " lhs fixnum"))))(),
            xanVcProveRange(r1, v2, xanFxMin(), xanFxMax(), (al_str(op) + " rhs fixnum"))
          ) : (al_truthy(xanUtdP(ka)) ? xanStEvent(st0, sym("int"), [a]) : (al_truthy(xanUtdP(kb)) ? xanStEvent(st0, sym("int"), [v2]) : cons(true, st0))))
        ))(),
        (() => {
          const st = sr;
          const isLt = (
            al_eq(op, sym("<")) ||
            (al_eq(op, sym("fx<")) || (al_eq(op, sym("<=")) || al_eq(op, sym("fx<="))))
          );
          const isGt = (
            al_eq(op, sym(">")) ||
            (al_eq(op, sym("fx>")) || (al_eq(op, sym(">=")) || al_eq(op, sym("fx>="))))
          );
          const strict = (
            al_eq(op, sym("<")) ||
            (al_eq(op, sym("fx<")) || (al_eq(op, sym(">")) || al_eq(op, sym("fx>"))))
          );
          const x = (al_truthy(isGt) ? v2 : a);
          const y = (al_truthy(isGt) ? a : v2);
          if ((al_truthy(isLt) || al_truthy(isGt))) {
            return xanVcCondCmpBrs(op, isFx, tail(brs), cons(xanStAddLe(st, (al_truthy(strict) ? xanLinLt(x, y) : xanLinDiff(x, y))), tacc), cons(xanStAddLe(st, (al_truthy(strict) ? xanLinDiff(y, x) : xanLinLt(y, x))), facc));
          } else {
            return xanVcCondCmpBrs(op, isFx, tail(brs), cons(xanStAddTeq(st, a, v2), tacc), xanStIntNeStates(st, a, v2, facc));
          }
        })()
      );
    }
  }
}

/** Coinductive check: does kind k have exact mathematical equality (no IEEE-754 floats or untyped containers)? */
export function xanKindListDecidableEqP(ks: unknown, smap: unknown, dmap: unknown, seen: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (al_truthy(xanKindDecidableEqP(head(ks), smap, dmap, seen))) {
    return xanKindListDecidableEqP(tail(ks), smap, dmap, seen);
  } else {
    return null;
  }
}

/** Coinductively check that every field of every variant of an ADT supports exact mathematical equality. */
export function xanDataVariantsDecidableEqP(vs: unknown, tpBind: unknown, smap: unknown, dmap: unknown, seen: unknown): unknown {
  if ((vs === null)) {
    return true;
  } else {
    const fkr = xanVcFieldKinds(tail(head(vs)), smap, dmap, tpBind, null);
    if ((al_truthy(head(fkr)) && al_truthy(xanKindListDecidableEqP(tail(fkr), smap, dmap, seen)))) {
      return xanDataVariantsDecidableEqP(tail(vs), tpBind, smap, dmap, seen);
    } else {
      return null;
    }
  }
}

/** Coinductively decide whether a semantic kind has exact equality (forbidding IEEE-754 floats and untyped containers). */
export function xanKindDecidableEqP(k: unknown, smap: unknown, dmap: unknown, seen: unknown): unknown {
  if ((al_truthy(xanIntKP(k)) ||
    al_eq(k, sym("bool")) ||
    al_eq(k, sym("null")) ||
    al_eq(k, sym("str")) ||
    al_eq(k, sym("sym")) ||
    al_eq(k, sym("empty-list")) ||
    al_eq(k, sym("i64vec")) ||
    al_eq(k, sym("i32vec")) ||
    al_eq(k, sym("u8vec")))) {
    return true;
  } else if (al_truthy(xanT12SymsetKP(k))) {
    return true;
  } else if ((al_eq(k, sym("float")) ||
    al_eq(k, sym("num")) ||
    al_eq(k, sym("f32vec")) ||
    al_eq(k, sym("f64vec")) ||
    al_eq(k, sym("vec")) ||
    al_eq(k, sym("map")) ||
    al_eq(k, sym("list")))) {
    return null;
  } else if ((pairp(k) && al_eq(head(k), sym("list")))) {
    return xanKindDecidableEqP(tail(k), smap, dmap, seen);
  } else if ((pairp(k) && al_eq(head(k), sym("opt")))) {
    return xanKindDecidableEqP(tail(k), smap, dmap, seen);
  } else if ((pairp(k) && al_eq(head(k), sym("union")))) {
    return xanKindListDecidableEqP(tail(k), smap, dmap, seen);
  } else if ((pairp(k) && al_eq(head(k), sym("pair")))) {
    return (
      al_truthy(xanKindDecidableEqP(head(tail(k)), smap, dmap, seen))
        ? xanKindDecidableEqP(tail(tail(k)), smap, dmap, seen)
        : null
    );
  } else if ((pairp(k) && (al_eq(head(k), sym("tuple")) || al_eq(head(k), sym("values"))))) {
    return xanKindListDecidableEqP(tail(k), smap, dmap, seen);
  } else if ((pairp(k) && al_eq(head(k), sym("struct")))) {
    const key = al_str(k);
    if (seen.has(key)) {
      return true;
    } else if ((!smap.has(head(tail(k))))) {
      return null;
    } else {
      const srec = (smap.get(head(tail(k))) ?? null);
      const tpBind = xanBindTparams(al_at(srec, 0n), tail(tail(k)), new Map());
      const fkr = xanVcFieldKinds(al_at(srec, 1n), smap, dmap, tpBind, null);
      return (
        al_truthy(head(fkr))
          ? xanKindListDecidableEqP(tail(fkr), smap, dmap, mapPut(seen, key, true))
          : null
      );
    }
  } else if ((pairp(k) && al_eq(head(k), sym("data")))) {
    const key = al_str(k);
    if (seen.has(key)) {
      return true;
    } else if ((!dmap.has(head(tail(k))))) {
      return null;
    } else {
      const drec = (dmap.get(head(tail(k))) ?? null);
      const tpBind = xanBindTparams(al_at(drec, 0n), tail(tail(k)), new Map());
      return xanDataVariantsDecidableEqP(al_at(drec, 1n), tpBind, smap, dmap, mapPut(seen, key, true));
    }
  } else {
    return null;
  }
}

/**
 * May runtime `equal` on validated values of kind k be modelled as term equality? Only for scalars: elements,
 * fields and payloads are never checked (NaN, floats, forged slots), so structural equal can be non-reflexive.
 */
export function xanKindRuntimeEqualP(k: unknown): unknown {
  return al_or(
    xanIntKP(k),
    () => (
      al_eq(k, sym("bool"))
        ? true
        : (
          al_eq(k, sym("str"))
            ? true
            : (
              al_eq(k, sym("sym"))
                ? true
                : (
                  al_eq(k, sym("empty-list"))
                    ? true
                    : al_or(
                      xanT12SymsetKP(k),
                      () => (al_eq(k, sym("i64vec")) || (al_eq(k, sym("i32vec")) || al_eq(k, sym("u8vec"))))
                    )
                )
            )
        )
    )
  );
}

/** Split (equal a b) branches into equality and disequality states, failing closed on floats or mismatched types. */
export function xanVcCondEqualBrs(brs: unknown, genv: unknown, tacc: unknown, facc: unknown): unknown {
  if ((brs === null)) {
    return xanVcPruneSplit(tacc, facc);
  } else {
    const b = head(brs);
    const a = nth(0n, al_at(b, 0n));
    const v2 = nth(1n, al_at(b, 0n));
    const ka = nth(0n, al_at(b, 1n));
    const kb = nth(1n, al_at(b, 1n));
    const st = al_at(b, 2n);
    if ((al_truthy(xanUtdP(ka)) || al_truthy(xanUtdP(kb)))) {
      return cons(
        null,
        ("equal is unmodeled on an unvalidated value (container element, ADT payload, generic field or bool): " + al_str(ka) + " / " + al_str(kb))
      );
    } else if (((al_eq(ka, sym("bool")) || al_eq(ka, sym("null"))) &&
      (al_eq(kb, sym("bool")) || al_eq(kb, sym("null"))))) {
      return xanVcCondEqualBrs(tail(brs), genv, cons(xanStAddTeq(st, a, v2), tacc), cons(xanStAddTne(st, a, v2), facc));
    } else if ((!(al_truthy(xanKindCompatP(ka, kb)) || al_truthy(xanKindCompatP(kb, ka))))) {
      return cons(null, ("equal requires matching types, got " + al_str(ka) + " and " + al_str(kb)));
    } else if ((!((al_eq(ka, sym("empty-list")) && al_truthy(xanListKindP(kb))) ||
      (al_eq(kb, sym("empty-list")) && al_truthy(xanListKindP(ka))) ||
      (al_truthy(xanKindRuntimeEqualP(ka)) && al_truthy(xanKindRuntimeEqualP(kb)))))) {
      return cons(
        null,
        ("equal is unmodeled on float/container/struct/ADT type: " + al_str(ka) + " / " + al_str(kb))
      );
    } else if (al_truthy(xanIntKP(ka))) {
      return xanVcCondEqualBrs(tail(brs), genv, cons(xanStAddTeq(st, a, v2), tacc), xanStIntNeStates(st, a, v2, facc));
    } else {
      return xanVcCondEqualBrs(tail(brs), genv, cons(xanStAddTeq(st, a, v2), tacc), cons(xanStAddTne(st, a, v2), facc));
    }
  }
}

/** Split (eq a b) branches safely on proven 61-bit fixnums, booleans, and symbols, rejecting heap/BigInt eq. */
export function xanVcCondEqBrs(brs: unknown, tacc: unknown, facc: unknown): unknown {
  if ((brs === null)) {
    return xanVcPruneSplit(tacc, facc);
  } else {
    const b = head(brs);
    const a = nth(0n, al_at(b, 0n));
    const v2 = nth(1n, al_at(b, 0n));
    const ka = nth(0n, al_at(b, 1n));
    const kb = nth(1n, al_at(b, 1n));
    const st0 = al_at(b, 2n);
    if ((al_truthy(xanIntKP(ka)) && al_truthy(xanIntKP(kb)))) {
      return xanLetOk(
        (r1(xanVcProveRange(st0, a, xanFxMin(), xanFxMax(), "eq lhs fixnum")))(r2(xanVcProveRange(r1, v2, xanFxMin(), xanFxMax(), "eq rhs fixnum"))),
        xanVcCondEqBrs(tail(brs), cons(xanStAddTeq(r2, a, v2), tacc), xanStIntNeStates(r2, a, v2, facc))
      );
    } else if ((((al_eq(ka, sym("bool")) || al_eq(ka, sym("null"))) &&
        (al_eq(kb, sym("bool")) || al_eq(kb, sym("null")))) ||
      (al_eq(xanT12SymView(ka), sym("sym")) && al_eq(xanT12SymView(kb), sym("sym"))) ||
      (al_eq(xanT12SymView(xanStripUtd(ka)), sym("sym")) && al_eq(xanT12SymView(kb), sym("sym"))) ||
      (al_eq(xanT12SymView(ka), sym("sym")) && al_eq(xanT12SymView(xanStripUtd(kb)), sym("sym"))) ||
      (pairp(ka) &&
        al_eq(head(ka), sym("tparam")) &&
        (al_eq(kb, sym("bool")) || al_eq(kb, sym("null")) || al_eq(xanT12SymView(kb), sym("sym")))) ||
      (pairp(kb) &&
        al_eq(head(kb), sym("tparam")) &&
        (al_eq(ka, sym("bool")) || al_eq(ka, sym("null")) || al_eq(xanT12SymView(ka), sym("sym")))))) {
      return xanVcCondEqBrs(tail(brs), cons(xanStAddTeq(st0, a, v2), tacc), cons(xanStAddTne(st0, a, v2), facc));
    } else {
      return cons(
        null,
        ("eq is unmodeled/unsafe on heap or mismatched types: " + al_str(ka) + ", " + al_str(kb))
      );
    }
  }
}

/** Return true if every member kind in a list is a validated non-null kind. */
export function xanAllNonnullValidatedP(ks: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (al_truthy(xanNonnullValidatedKindP(head(ks)))) {
    return xanAllNonnullValidatedP(tail(ks));
  } else {
    return null;
  }
}

/** Return true if a validated kind can never hold runtime nil (so (null x) is always false). */
export function xanNonnullValidatedKindP(k: unknown): unknown {
  if (al_truthy(xanT12SymsetKP(k))) {
    return true;
  } else if ((al_truthy(xanIntKP(k)) ||
    al_eq(k, sym("num")) ||
    al_eq(k, sym("float")) ||
    al_eq(k, sym("str")) ||
    al_eq(k, sym("sym")) ||
    al_eq(k, sym("slice")) ||
    al_eq(k, sym("strbuf")) ||
    al_eq(k, sym("ext-bytes")) ||
    al_eq(k, sym("mut-bytes")) ||
    al_eq(k, sym("pid")) ||
    al_eq(k, sym("i64vec")) ||
    al_eq(k, sym("i32vec")) ||
    al_eq(k, sym("u8vec")) ||
    al_eq(k, sym("f32vec")) ||
    al_eq(k, sym("f64vec")) ||
    al_eq(k, sym("vec")) ||
    al_eq(k, sym("pvec")) ||
    al_eq(k, sym("map")) ||
    al_eq(k, sym("pair")) ||
    al_eq(k, sym("fn")))) {
    return true;
  } else if (pairp(k)) {
    const tag = head(k);
    return (
      al_eq(tag, sym("vec"))
        ? true
        : (
          al_eq(tag, sym("pvec"))
            ? true
            : (
              al_eq(tag, sym("map"))
                ? true
                : (
                  al_eq(tag, sym("pair"))
                    ? true
                    : (
                      al_eq(tag, sym("pid"))
                        ? true
                        : (
                          al_eq(tag, sym("fn"))
                            ? true
                            : (
                              al_eq(tag, sym("fn-eff"))
                                ? true
                                : (
                                  al_eq(tag, sym("tuple"))
                                    ? true
                                    : (
                                      al_eq(tag, sym("struct"))
                                        ? true
                                        : (
                                          al_eq(tag, sym("data"))
                                            ? true
                                            : (al_eq(tag, sym("union")) ? xanAllNonnullValidatedP(tail(k)) : null)
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    );
  } else {
    return null;
  }
}

/** Recognize the 1-argument runtime type-discriminating predicates modeled for union and optional narrowing. */
export function xanTypePredOpP(op: unknown): unknown {
  switch (op) {
    case sym("stringp"):
    {
      return true;
    }
    case sym("numberp"):
    {
      return true;
    }
    case sym("f64p"):
    {
      return true;
    }
    case sym("symbolp"):
    {
      return true;
    }
    case sym("pidp"):
    {
      return true;
    }
    case sym("slicep"):
    {
      return true;
    }
    case sym("strbufp"):
    {
      return true;
    }
    case sym("ext-bytes-p"):
    {
      return true;
    }
    case sym("mut-bytes-p"):
    {
      return true;
    }
    case sym("mapp"):
    {
      return true;
    }
    case sym("functionp"):
    {
      return true;
    }
    case sym("vecp"):
    {
      return true;
    }
    case sym("pvecp"):
    {
      return true;
    }
    case sym("i64-vecp"):
    {
      return true;
    }
    case sym("i32-vecp"):
    {
      return true;
    }
    case sym("u8-vecp"):
    {
      return true;
    }
    case sym("f32-vecp"):
    {
      return true;
    }
    case sym("f64-vecp"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Recognize any 1-argument narrowing predicate (null, pairp, fixnump, or a runtime type predicate). */
export function xanNarrowPredOpP(op: unknown): unknown {
  return (
    al_eq(op, sym("null"))
      ? true
      : (al_eq(op, sym("pairp")) ? true : (al_eq(op, sym("fixnump")) ? true : xanTypePredOpP(op)))
  );
}

/**
 * Kind a `fixnump` receiver takes in the TRUE branch, or `nil` when nothing is learned. `fixnump`
 * holds exactly for an exact integer inside the 61-bit tagged-fixnum range `[-2^60, 2^60 - 1]`, so
 * an `int` (`exint`), `num` or untyped receiver narrows to the bounded `i64` kind there. It is a
 * refinement, not a disjoint runtime tag, so no branch is ever pruned and the false branch and any
 * unvalidated (`utd`) operand keep the kind they already had.
 */
export function xanFixnumpTrueKind(k: unknown): unknown {
  if (al_truthy(xanUtdP(k))) {
    return null;
  } else if (al_eq(k, sym("int"))) {
    return sym("int");
  } else if (al_eq(k, sym("exint"))) {
    return sym("int");
  } else if (al_eq(k, sym("num"))) {
    return sym("int");
  } else if (al_eq(k, sym("any"))) {
    return sym("int");
  } else {
    return null;
  }
}

/**
 * True when a `fixnump` receiver's kind is an exact-integer kind, so the narrowed term may be
 * equated with the original one in LIA instead of standing free.
 */
export function xanFixnumpIntSrcP(k: unknown): boolean {
  return (al_eq(k, sym("int")) || al_eq(k, sym("exint")));
}

/** Classify whether runtime predicate op holds on an atomic (non-opt, non-union) kind k: 'yes (always), 'no (never), or 'maybe. */
export function xanPredKindMatch(op: unknown, k: unknown): unknown {
  if ((al_eq(k, sym("any")) || (pairp(k) && al_eq(head(k), sym("tparam"))))) {
    return sym("maybe");
  } else if (al_eq(op, sym("null"))) {
    if ((al_eq(k, sym("null")) || al_eq(k, sym("empty-list")))) {
      return sym("yes");
    } else if ((al_eq(k, sym("bool")) || al_truthy(xanListKindP(k)))) {
      return sym("maybe");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("pairp"))) {
    if ((al_eq(k, sym("pair")) || (pairp(k) && al_eq(head(k), sym("pair"))))) {
      return sym("yes");
    } else if ((al_eq(k, sym("list")) || (pairp(k) && al_eq(head(k), sym("list"))))) {
      return sym("maybe");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("stringp"))) {
    if (al_eq(k, sym("str"))) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("numberp"))) {
    if (al_truthy(xanIntKP(k))) {
      return sym("yes");
    } else if (al_eq(k, sym("num"))) {
      return sym("maybe");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("f64p"))) {
    if (al_eq(k, sym("float"))) {
      return sym("yes");
    } else if (al_eq(k, sym("num"))) {
      return sym("maybe");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("symbolp"))) {
    if (al_eq(k, sym("sym"))) {
      return sym("yes");
    } else if (al_truthy(xanT12SymsetKP(k))) {
      return sym("yes");
    } else if (al_eq(k, sym("bool"))) {
      return sym("maybe");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("pidp"))) {
    if (al_truthy(xanPidKindP(k))) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("slicep"))) {
    if (al_eq(k, sym("slice"))) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("strbufp"))) {
    if (al_eq(k, sym("strbuf"))) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("ext-bytes-p"))) {
    if (al_eq(k, sym("ext-bytes"))) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("mut-bytes-p"))) {
    if (al_eq(k, sym("mut-bytes"))) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("mapp"))) {
    if ((al_eq(k, sym("map")) ||
      (pairp(k) && al_eq(head(k), sym("map"))) ||
      al_truthy(xanT15RecKindP(k)))) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("functionp"))) {
    if ((al_eq(k, sym("fn")) ||
      (pairp(k) && (al_eq(head(k), sym("fn")) || al_eq(head(k), sym("fn-eff")))))) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("i64-vecp"))) {
    if (al_eq(k, sym("i64vec"))) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("i32-vecp"))) {
    if (al_eq(k, sym("i32vec"))) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("u8-vecp"))) {
    if (al_eq(k, sym("u8vec"))) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("f32-vecp"))) {
    if (al_eq(k, sym("f32vec"))) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("f64-vecp"))) {
    if (al_eq(k, sym("f64vec"))) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("pvecp"))) {
    if ((al_eq(k, sym("pvec")) || (pairp(k) && al_eq(head(k), sym("pvec"))))) {
      return sym("yes");
    } else if ((al_truthy(xanVecKindP(k)) || al_truthy(xanTupleKindP(k)))) {
      return sym("maybe");
    } else {
      return sym("no");
    }
  } else if (al_eq(op, sym("vecp"))) {
    if (((!al_truthy(xanT15RecKindP(k))) &&
      (al_truthy(xanVecKindP(k)) ||
        al_truthy(xanTupleKindP(k)) ||
        al_eq(k, sym("pvec")) ||
        (pairp(k) && al_eq(head(k), sym("pvec"))) ||
        (pairp(k) && (al_eq(head(k), sym("struct")) || al_eq(head(k), sym("data"))))))) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else {
    return sym("maybe");
  }
}

/** Expand a validated kind (including opt and union) into its flat list of atomic member kinds (with 'null for opt). */
export function xanKindAtomicMembers(k: unknown): unknown {
  if (al_truthy(xanOptKindP(k))) {
    return cons(sym("null"), xanKindAtomicMembers(tail(k)));
  } else if (al_truthy(xanUnionKindP(k))) {
    return tail(k);
  } else {
    return [k];
  }
}

/** Filter atomic member kinds according to predicate op and branch polarity (t keeps 'yes/'maybe; nil keeps 'no/'maybe). */
export function xanFilterPredMembers(op: unknown, polarity: unknown, ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    const m = head(ms);
    const r = xanPredKindMatch(op, m);
    const keep = (al_truthy(polarity) ? al_bool((!(al_eq(r, sym("no"))))) : al_bool((!(al_eq(r, sym("yes"))))));
    return xanFilterPredMembers(op, polarity, tail(ms), (al_truthy(keep) ? cons(m, acc) : acc));
  }
}

/** Compute the narrowed semantic kind for a stripped kind k under (op x) = polarity, or nil if that branch is empty. */
export function xanNarrowKindByPred(op: unknown, polarity: unknown, k: unknown): unknown {
  const kept = xanFilterPredMembers(op, polarity, xanKindAtomicMembers(k), null);
  if ((kept === null)) {
    return null;
  } else {
    return xanMakeUnionKind(kept);
  }
}

/** Return the unique disjoint runtime type-tag ID (1..19) for a pairwise-exclusive predicate, or nil for pvecp. */
export function xanPredDisjointTag(op: unknown): unknown {
  switch (op) {
    case sym("numberp"):
    {
      return 1n;
    }
    case sym("stringp"):
    {
      return 2n;
    }
    case sym("symbolp"):
    {
      return 3n;
    }
    case sym("f64p"):
    {
      return 4n;
    }
    case sym("pidp"):
    {
      return 5n;
    }
    case sym("slicep"):
    {
      return 6n;
    }
    case sym("mapp"):
    {
      return 7n;
    }
    case sym("functionp"):
    {
      return 8n;
    }
    case sym("i64-vecp"):
    {
      return 9n;
    }
    case sym("i32-vecp"):
    {
      return 10n;
    }
    case sym("u8-vecp"):
    {
      return 11n;
    }
    case sym("f32-vecp"):
    {
      return 12n;
    }
    case sym("f64-vecp"):
    {
      return 13n;
    }
    case sym("null"):
    {
      return 14n;
    }
    case sym("pairp"):
    {
      return 15n;
    }
    case sym("vecp"):
    {
      return 16n;
    }
    case sym("strbufp"):
    {
      return 17n;
    }
    case sym("ext-bytes-p"):
    {
      return 18n;
    }
    case sym("mut-bytes-p"):
    {
      return 19n;
    }
    default:
    {
      return null;
    }
  }
}

/** Return the unique disjoint runtime type-tag ID (1..19) guaranteed for every value of validated kind k, or nil. */
export function xanKindDisjointTag(k: unknown): unknown {
  if (al_truthy(xanIntKP(k))) {
    return 1n;
  } else if (al_eq(k, sym("str"))) {
    return 2n;
  } else if (al_eq(k, sym("sym"))) {
    return 3n;
  } else if (al_truthy(xanT12SymsetKP(k))) {
    return 3n;
  } else if (al_eq(k, sym("float"))) {
    return 4n;
  } else if (al_truthy(xanPidKindP(k))) {
    return 5n;
  } else if (al_eq(k, sym("slice"))) {
    return 6n;
  } else if ((al_eq(k, sym("map")) ||
    (pairp(k) && al_eq(head(k), sym("map"))) ||
    al_truthy(xanT15RecKindP(k)))) {
    return 7n;
  } else if ((al_eq(k, sym("fn")) ||
    (pairp(k) && (al_eq(head(k), sym("fn")) || al_eq(head(k), sym("fn-eff")))))) {
    return 8n;
  } else if (al_eq(k, sym("i64vec"))) {
    return 9n;
  } else if (al_eq(k, sym("i32vec"))) {
    return 10n;
  } else if (al_eq(k, sym("u8vec"))) {
    return 11n;
  } else if (al_eq(k, sym("f32vec"))) {
    return 12n;
  } else if (al_eq(k, sym("f64vec"))) {
    return 13n;
  } else if ((al_eq(k, sym("null")) || al_eq(k, sym("empty-list")))) {
    return 14n;
  } else if ((al_eq(k, sym("pair")) || (pairp(k) && al_eq(head(k), sym("pair"))))) {
    return 15n;
  } else if (((!al_truthy(xanT15RecKindP(k))) &&
    (al_truthy(xanVecKindP(k)) ||
      al_truthy(xanTupleKindP(k)) ||
      al_eq(k, sym("pvec")) ||
      (pairp(k) && al_eq(head(k), sym("pvec"))) ||
      (pairp(k) && (al_eq(head(k), sym("struct")) || al_eq(head(k), sym("data"))))))) {
    return 16n;
  } else if (al_eq(k, sym("strbuf"))) {
    return 17n;
  } else if (al_eq(k, sym("ext-bytes"))) {
    return 18n;
  } else if (al_eq(k, sym("mut-bytes"))) {
    return 19n;
  } else {
    return null;
  }
}

/** Record val-tag(root-vid) = tag-num in both LIA and CC tables for kernel-certified predicate disjointness. */
export function xanStAssertValTagEq(st: unknown, rootVid: unknown, tagNum: unknown): unknown {
  const tr = xanStApp(st, "val-tag", sym("val-tag"), [rootVid], sym("int"));
  const tid = head(tr);
  const cr = xanStIntConst(tail(tr), tagNum);
  const cid = head(cr);
  const s1 = xanStAddTeq(tail(cr), tid, cid);
  return xanStAddEqInt(s1, xanLinAdd(xanLinVar(tid), xanLinConst((0n - tagNum))));
}

/** Record val-tag(root-vid) != tag-num in CC without introducing extra linear branch splits. */
export function xanStAssertValTagNe(st: unknown, rootVid: unknown, tagNum: unknown): unknown {
  const tr = xanStApp(st, "val-tag", sym("val-tag"), [rootVid], sym("int"));
  const tid = head(tr);
  const cr = xanStIntConst(tail(tr), tagNum);
  return xanStAddTne(tail(cr), tid, head(cr));
}

/** Build one true-state and false-state pair for a 1-arg predicate on (vid, k, st), respecting utd non-pruning. */
export function xanVcSplitTypePredOne(op: unknown, vid: unknown, k: unknown, st: unknown): unknown {
  const rootVid = xanVcNarrowRootVid(vid, al_at(st, 1n));
  const ar = xanStApp(st, ("pred:" + al_str(op)), cons(sym("pred"), op), [rootVid], sym("bool"));
  const pid = head(ar);
  const s1 = tail(ar);
  const dtag = xanPredDisjointTag(op);
  const tBase = (() => {
    const stT = xanStAddTne(s1, pid, xanStFalseId());
    if ((dtag === null)) {
      return stT;
    } else {
      return xanStAssertValTagEq(stT, rootVid, dtag);
    }
  })();
  const fBase = (() => {
    const stF = xanStAddTeq(s1, pid, xanStFalseId());
    if ((dtag === null)) {
      return stF;
    } else {
      return xanStAssertValTagNe(stF, rootVid, dtag);
    }
  })();
  if (al_truthy(xanUtdP(k))) {
    return cons([tBase], [fBase]);
  } else {
    const posK = xanNarrowKindByPred(op, true, k);
    const negK = xanNarrowKindByPred(op, null, k);
    const ptag = ((posK === null) ? null : xanKindDisjointTag(posK));
    const ntag = ((negK === null) ? null : xanKindDisjointTag(negK));
    const tSt = (((posK === null) || (ptag === null)) ? tBase : xanStAssertValTagEq(tBase, rootVid, ptag));
    const fSt = (((negK === null) || (ntag === null)) ? fBase : xanStAssertValTagEq(fBase, rootVid, ntag));
    if ((posK === null)) {
      return cons(null, [fSt]);
    } else if ((negK === null)) {
      return cons([tSt], null);
    } else {
      return cons([tSt], [fSt]);
    }
  }
}

/** True when semantic kind `k` is the Wave-T15 struct encoding of a structural record (a map at runtime). */
export function xanT15RecKindP(k: unknown): boolean {
  return (
    pairp(k)
      ? (
        al_eq(head(k), sym("struct"))
          ? (
            symbolp(head(tail(k)))
              ? xanStrContainsP(stringDowncase(al_str(head(tail(k)))), xanT15RecPfx())
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Split `(fixnump x)` into true/false states. For a validated exact-integer operand (`'int` / `'exint`),
 * `fixnump` is equivalent to `fx-min <= x <= fx-max`, so the true state asserts that range and the false
 * state splits into `x < fx-min` and `x > fx-max`. For other kinds (`num`, `any`, `utd`, non-ints), the
 * true state asserts `val-tag(root) = 1` (pruning provably non-integer kinds) and the false state keeps `pid = false`.
 */
export function xanVcCondFixnump(brs: unknown, tacc: unknown, facc: unknown): unknown {
  if ((brs === null)) {
    return xanVcPruneSplit(tacc, facc);
  } else {
    const b = head(brs);
    const vid = al_at(b, 0n);
    const k = al_at(b, 1n);
    const st = al_at(b, 2n);
    if (al_truthy(xanValuesKindP(xanStripUtd(k)))) {
      return cons(null, "fixnump cannot take multi-value (values ...) operand");
    } else {
      const rootVid = xanVcNarrowRootVid(vid, al_at(st, 1n));
      const ar = xanStApp(st, "pred:fixnump", cons(sym("pred"), sym("fixnump")), [rootVid], sym("bool"));
      const pid = head(ar);
      const s1 = tail(ar);
      const tBase = xanStAssertValTagEq(xanStAddTne(s1, pid, xanStFalseId()), rootVid, 1n);
      const fBase = xanStAddTeq(s1, pid, xanStFalseId());
      if (al_truthy(xanIntKP(k))) {
        const tSt = xanStAssumeRange(tBase, vid, xanFxMin(), xanFxMax());
        const fLo = xanStAddLe(fBase, xanLinAdd(xanLinVar(vid), xanLinConst((1n - xanFxMin()))));
        const fHi = xanStAddLe(fBase, xanLinAdd(xanLinVarC(vid, -1n), xanLinConst((xanFxMax() + 1n))));
        return xanVcCondFixnump(tail(brs), cons(tSt, tacc), cons(fLo, cons(fHi, facc)));
      } else {
        const dtag = (al_truthy(xanUtdP(k)) ? null : xanKindDisjointTag(k));
        if (((!(dtag === null)) && (!(dtag === 1n)))) {
          return xanVcCondFixnump(tail(brs), tacc, cons(fBase, facc));
        } else {
          return xanVcCondFixnump(tail(brs), cons(tBase, tacc), cons(fBase, facc));
        }
      }
    }
  }
}

/**
 * Split 1-arg type-predicate branches (stringp, numberp, symbolp, pidp, vecp, etc.) into true/false states;
 * unvalidated (utd) operands never prune branches as dead so unverified container elements cannot prove false VCs.
 */
export function xanVcCondTypePred(op: unknown, brs: unknown, tacc: unknown, facc: unknown): unknown {
  if ((brs === null)) {
    return xanVcPruneSplit(tacc, facc);
  } else {
    const b = head(brs);
    const vid = al_at(b, 0n);
    const k = al_at(b, 1n);
    const st = al_at(b, 2n);
    if (al_truthy(xanValuesKindP(xanStripUtd(k)))) {
      return cons(null, (al_str(op) + " cannot take multi-value (values ...) operand"));
    } else {
      const sp = xanVcSplitTypePredOne(op, vid, k, st);
      return xanVcCondTypePred(op, tail(brs), xanRevAppend(head(sp), tacc), xanRevAppend(tail(sp), facc));
    }
  }
}

/** Split (null x) and (pairp x) branches using exact list-length, nullable (? T), union (or ...), or bool nil constraints. */
export function xanVcCondListPred(op: unknown, brs: unknown, tacc: unknown, facc: unknown): unknown {
  if ((brs === null)) {
    return xanVcPruneSplit(tacc, facc);
  } else {
    const b = head(brs);
    const vid = al_at(b, 0n);
    const k = al_at(b, 1n);
    const st = al_at(b, 2n);
    if ((al_eq(op, sym("null")) && al_eq(k, sym("null")))) {
      return xanVcCondListPred(op, tail(brs), cons(st, tacc), facc);
    } else if ((al_eq(op, sym("pairp")) && al_eq(k, sym("null")))) {
      return xanVcCondListPred(op, tail(brs), tacc, cons(st, facc));
    } else if ((al_eq(op, sym("null")) && al_truthy(xanBoolishKindP(k)))) {
      return xanVcCondListPred(op, tail(brs), cons(xanStAddTeq(st, vid, xanStFalseId()), tacc), cons(xanStAddTne(st, vid, xanStFalseId()), facc));
    } else if ((al_eq(op, sym("null")) &&
      (al_truthy(xanOptKindP(k)) || (al_truthy(xanUtdP(k)) && al_truthy(xanOptKindP(tail(k))))))) {
      const bk = xanStripUtd(k);
      const nlr = xanStLit(st, null, bk);
      const nid = head(nlr);
      const s1 = tail(nlr);
      return xanVcCondListPred(op, tail(brs), cons(xanStAddTeq(s1, vid, nid), tacc), cons(xanStAddTne(s1, vid, nid), facc));
    } else if ((al_eq(op, sym("null")) && al_truthy(xanNonnullValidatedKindP(k)))) {
      return xanVcCondListPred(op, tail(brs), tacc, cons(st, facc));
    } else if (al_truthy(xanListKindP(k))) {
      const lr = xanStVlen(st, vid);
      const lid = head(lr);
      const s1 = tail(lr);
      const eq0 = xanStAddEqInt(s1, xanLinVar(lid));
      const ge1 = xanStAddLe(s1, xanLinAdd(xanLinVarC(lid, -1n), xanLinConst(1n)));
      if (al_eq(op, sym("null"))) {
        return xanVcCondListPred(op, tail(brs), cons(eq0, tacc), cons(ge1, facc));
      } else {
        return xanVcCondListPred(op, tail(brs), cons(ge1, tacc), cons(eq0, facc));
      }
    } else if ((al_truthy(xanUnionKindP(xanStripUtd(k))) ||
      (pairp(xanStripUtd(k)) && al_eq(head(xanStripUtd(k)), sym("tparam"))) ||
      (al_eq(op, sym("pairp")) &&
        (al_truthy(xanOptKindP(xanStripUtd(k))) || al_truthy(xanNonnullValidatedKindP(xanStripUtd(k))))))) {
      const sp = xanVcSplitTypePredOne(op, vid, k, st);
      return xanVcCondListPred(op, tail(brs), xanRevAppend(head(sp), tacc), xanRevAppend(tail(sp), facc));
    } else {
      return cons(
        null,
        (al_str(op) + " requires list, union, or nullable operand in verified contract, got " + al_str(k))
      );
    }
  }
}

/** Evaluate let / par-let / let* bindings -> (cons t (list (cons new-env st))) | (cons nil err) */
export function xanVcEvalLetBinds(binds: unknown, outerEnv: unknown, ests: unknown, seqP: unknown, genv: unknown): unknown {
  if ((binds === null)) {
    return cons(true, ests);
  } else {
    const b = head(binds);
    const lp = xanLetLhsParts(head(b));
    const nm = head(lp);
    const ty = tail(lp);
    const want = (al_truthy(ty) ? xanTypeKind(ty, xanGeSmap(genv), xanGeDmap(genv), xanGeTparams(genv)) : null);
    const rhs = head(tail(b));
    return xanLetOk(
      (_ty(
        ((al_truthy(ty) &&
          al_truthy(xanTypeMentionsFutureP(ty, xanGeSmap(genv), xanGeDmap(genv), new Map()))) ? cons(
          null,
          ("Verification error in let binding " + al_str(nm) + ": future / (future T) is impure concurrency and fails closed")
        ) : ((al_truthy(ty) && (want === null)) ? xanErrCat("Unsupported typed let binding: ", al_str(nm)) : cons(true, null)))
      ))(r(xanVcEvalOneBind(nm, rhs, want, outerEnv, ests, seqP, genv, null))),
      (
        (xanProperListLen(r) > 128n)
          ? cons(null, "Verification failed: branch explosion limit (128) exceeded in let")
          : xanVcEvalLetBinds(tail(binds), outerEnv, r, seqP, genv)
      )
    );
  }
}

/** Symbolically evaluate one let/let* /par-let binding RHS across active (env . state) pairs and bind its result. */
export function xanVcEvalOneBind(nm: unknown, rhs: unknown, want: unknown, outerEnv: unknown, ests: unknown, seqP: unknown, genv: unknown, acc: unknown): unknown {
  if ((ests === null)) {
    return cons(true, reverse(acc));
  } else {
    const es = head(ests);
    const curEnv = head(es);
    const st = tail(es);
    const evalEnv = (al_truthy(seqP) ? curEnv : outerEnv);
    return xanLetOk(
      (er(xanVcEval(rhs, evalEnv, st, genv, (al_eq(want, sym("any")) ? null : want))))(
        _ty(xanVcCheckLetKinds(nm, want, er)),
        nacc(xanVcBindResults(nm, want, curEnv, er, acc))
      ),
      xanVcEvalOneBind(nm, rhs, want, outerEnv, tail(ests), seqP, genv, nacc)
    );
  }
}

/** Check all RHS exit kinds without granting runtime validation that a let annotation does not perform. */
export function xanVcCheckLetKinds(nm: unknown, want: unknown, brs: unknown): unknown {
  if (((want === null) || al_eq(want, sym("any")) || (brs === null))) {
    return cons(true, null);
  } else {
    const got = xanStripUtd(al_at(head(brs), 1n));
    if ((al_truthy(xanKindCompatP(got, want)) || (pairp(got) && al_eq(head(got), want)))) {
      return xanVcCheckLetKinds(nm, want, tail(brs));
    } else {
      return cons(
        null,
        ("Type mismatch in let binding " + al_str(nm) + ": expected " + al_str(want) + ", got " + al_str(got))
      );
    }
  }
}

/**
 * Kind a binder carrying an explicit `int` or `num` annotation takes. Those two annotations are the binder's
 * whole type: `int` grants no fix61 range and `num` is not modelled numerically, so a narrower initializer
 * kind is widened back to the declaration instead of leaking a fixnum fact the declared type does not carry.
 */
export function xanVcDeclaredBindKind(want: unknown, rk: unknown): unknown {
  if (((al_eq(want, sym("exint")) || al_eq(want, sym("num"))) && (!al_truthy(xanValuesKindP(rk))))) {
    if (al_truthy(xanUtdP(rk))) {
      return cons(sym("utd"), want);
    } else {
      return want;
    }
  } else {
    return rk;
  }
}

/** Extend a lexical symbolic environment with a newly bound variable across all result branches, rejecting multi-value (values ...). */
export function xanVcBindResults(nm: unknown, want: unknown, baseEnv: unknown, brs: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, acc);
  } else {
    const b = head(brs);
    if (al_truthy(xanValuesKindP(al_at(b, 1n)))) {
      return cons(
        null,
        ("Multi-value (values ...) cannot be bound in let/let*/par-let for '" + al_str(nm) + "' (use bind/mv-let)")
      );
    } else {
      return xanVcBindResults(nm, want, baseEnv, tail(brs), cons(
        cons(
          mapPut(baseEnv, nm, cons(al_at(b, 0n), xanVcDeclaredBindKind(want, al_at(b, 1n)))),
          al_at(b, 2n)
        ),
        acc
      ));
    }
  }
}

/** Evaluate progn over a list of expressions (checking safety on all non-final exprs!) */
export function xanVcEvalProgn(exprs: unknown, env: unknown, st: unknown, genv: unknown, expK: unknown): unknown {
  if ((exprs === null)) {
    return cons(null, "Empty progn");
  } else if ((tail(exprs) === null)) {
    return xanVcEval(head(exprs), env, st, genv, expK);
  } else {
    return xanLetOk(
      (er(xanVcEval(head(exprs), env, st, genv, null)))(),
      xanVcEvalPrognRest(tail(exprs), env, er, genv, expK, null)
    );
  }
}

/** Continue evaluating remaining progn expressions across each branch produced by an earlier side expression. */
export function xanVcEvalPrognRest(exprs: unknown, env: unknown, brs: unknown, genv: unknown, expK: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    return xanLetOk(
      (er(xanVcEvalProgn(exprs, env, al_at(head(brs), 2n), genv, expK)))(),
      xanVcEvalPrognRest(exprs, env, tail(brs), genv, expK, xanRevAppend(er, acc))
    );
  }
}

/** Symbolically evaluate a body expression sequence across every bound (env . state) pair. */
export function xanVcEvalOverEsts(body: unknown, ests: unknown, genv: unknown, expK: unknown, acc: unknown): unknown {
  if ((ests === null)) {
    return cons(true, reverse(acc));
  } else {
    const es = head(ests);
    return xanLetOk(
      (er(xanVcEvalProgn(body, head(es), tail(es), genv, expK)))(),
      xanVcEvalOverEsts(body, tail(ests), genv, expK, xanRevAppend(er, acc))
    );
  }
}

/** Check constant value of an integer var-id from its term/hyps (for constant divisor/mul detection) */
export function xanVcKnownConst(vid: unknown, hypsLe: unknown): unknown {
  return xanVcKnownConstLoop(vid, hypsLe, null, null);
}

/** Scan unit bounds in linear hypotheses to detect when an integer variable is pinned to an exact constant. */
export function xanVcKnownConstLoop(vid: unknown, hyps: unknown, lo: unknown, hi: unknown): unknown {
  if ((hyps === null)) {
    if (((!(lo === null)) && (!(hi === null)) && (lo === hi))) {
      return lo;
    } else {
      return null;
    }
  } else {
    const l = head(hyps);
    const cs = tail(l);
    if ((pairp(cs) && (tail(cs) === null) && (head(head(cs)) === vid))) {
      const s = tail(head(cs));
      const k = head(l);
      if ((s === -1n)) {
        return xanVcKnownConstLoop(vid, tail(hyps), (((lo === null) || (k > lo)) ? k : lo), hi);
      } else if ((s === 1n)) {
        const u = (0n - k);
        return xanVcKnownConstLoop(vid, tail(hyps), lo, (((hi === null) || (u < hi)) ? u : hi));
      } else {
        return xanVcKnownConstLoop(vid, tail(hyps), lo, hi);
      }
    } else {
      return xanVcKnownConstLoop(vid, tail(hyps), lo, hi);
    }
  }
}

/**
 * Evaluate binary arithmetic op on arg branches
 * Compute exact BigInt 2^k for constant fxshl shift multiplication.
 */
export function xanPow2Loop(k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xanPow2Loop(al_wrap((k - 1n)), (acc * 2n));
  }
}

/** Prove every integer-typed argument in a call or constructor fits within its required runtime domain [lo, hi]. */
export function xanVcProveIntArgsRange(aids: unknown, ks: unknown, lo: unknown, hi: unknown, st: unknown, desc: unknown): unknown {
  if ((aids === null)) {
    return cons(true, st);
  } else {
    const aid = head(aids);
    const k = head(ks);
    if (al_eq(k, sym("int"))) {
      return xanLetOk(
        (r(xanVcProveRange(st, aid, lo, hi, desc)))(),
        xanVcProveIntArgsRange(tail(aids), tail(ks), lo, hi, r, desc)
      );
    } else {
      return xanVcProveIntArgsRange(tail(aids), tail(ks), lo, hi, st, desc);
    }
  }
}

/**
 * Discharge the i64 range of int and (? i64) boundary args: prove it for validated actuals; assume it for unvalidated
 * int args where the boundary has a runtime guard (gs flag); reject unvalidated values at (? i64) boundaries.
 */
export function xanVcGuardIntArgs(aids: unknown, aks: unknown, ks: unknown, gs: unknown, lo: unknown, hi: unknown, st: unknown, desc: unknown): unknown {
  if ((aids === null)) {
    return cons(true, st);
  } else {
    const aid = head(aids);
    const ak = head(aks);
    const k = head(ks);
    const g = head(gs);
    if (al_truthy(xanKindOptOrUnionHasIntP(k))) {
      if (al_eq(ak, sym("int"))) {
        return xanLetOk(
          (r(xanVcProveRange(st, aid, lo, hi, desc)))(),
          xanVcGuardIntArgs(tail(aids), tail(aks), tail(ks), tail(gs), lo, hi, r, desc)
        );
      } else if (al_truthy(xanUtdP(ak))) {
        return cons(null, ("Unvalidated value cannot cross " + al_str(k) + " boundary in " + desc));
      } else {
        return xanVcGuardIntArgs(tail(aids), tail(aks), tail(ks), tail(gs), lo, hi, st, desc);
      }
    } else if ((!(al_eq(k, sym("int"))))) {
      return xanVcGuardIntArgs(tail(aids), tail(aks), tail(ks), tail(gs), lo, hi, st, desc);
    } else if (al_truthy(xanUtdIntP(ak))) {
      return xanVcGuardIntArgs(tail(aids), tail(aks), tail(ks), tail(gs), lo, hi, ((al_truthy(g) && (xanStMode(st) === null)) ? xanStAssumeRange(st, aid, lo, hi) : st), desc);
    } else {
      return xanLetOk(
        (r(xanVcProveRange(st, aid, lo, hi, desc)))(),
        xanVcGuardIntArgs(tail(aids), tail(aks), tail(ks), tail(gs), lo, hi, r, desc)
      );
    }
  }
}

/** Allocate a fresh int term named nm constrained equal to linear form x, returning (term-id . state). */
// local
function xanStFreshIntEq(st: unknown, nm: unknown, x: unknown): unknown {
  const ar = xanStAllocFresh(st, [sym("var"), nm, sym("int")]);
  const rid = head(ar);
  return cons(rid, xanStAddEqInt(tail(ar), xanLinSub(xanLinVar(rid), x)));
}

/**
 * Result term of an exact-integer arithmetic op on validated operands a, v2: Ok (term-id . state) after proving any
 * nonzero divisor, or an error for a non-constant fxshl count or an unsupported op. Fixnum range checks are the caller's.
 */
// local
function xanVcArithIntTerm(op: unknown, a: unknown, v2: unknown, st: unknown): unknown {
  if ((al_eq(op, sym("+")) || al_eq(op, sym("fx+")))) {
    return cons(true, xanStFreshIntEq(st, "__add", xanLinAdd(xanLinVar(a), xanLinVar(v2))));
  } else if ((al_eq(op, sym("-")) || al_eq(op, sym("fx-")))) {
    return cons(true, xanStFreshIntEq(st, "__sub", xanLinDiff(a, v2)));
  } else if ((al_eq(op, sym("*")) || al_eq(op, sym("fx*")))) {
    const ca = xanVcKnownConst(a, al_at(st, 3n));
    const cb = xanVcKnownConst(v2, al_at(st, 3n));
    return cons(
      true,
      ((!(ca === null)) ? xanStFreshIntEq(st, "__mulc", xanLinVarC(v2, ca)) : ((!(cb === null)) ? xanStFreshIntEq(st, "__mulc", xanLinVarC(a, cb)) : xanStAllocCached(st, ("mul:" + al_str(a) + ":" + al_str(v2)), [sym("mul"), a, v2])))
    );
  } else if ((al_eq(op, sym("/")) ||
    al_eq(op, sym("mod")) ||
    al_eq(op, sym("fx/")) ||
    al_eq(op, sym("fxmod")))) {
    return xanLetOk(
      (s1(xanVcProveNz(st, v2, (al_str(op) + " divisor != 0"))))(),
      (() => {
        const cd = xanVcKnownConst(v2, al_at(s1, 3n));
        const isDiv = (al_eq(op, sym("/")) || al_eq(op, sym("fx/")));
        return cons(
          true,
          (
            ((!(cd === null)) && (!(cd === 0n)))
              ? (() => {
                const qr = xanStAllocCached(s1, ("fdivc:" + al_str(a) + ":" + al_str(cd)), [sym("fdiv-c"), a, cd]);
                if (al_truthy(isDiv)) {
                  return qr;
                } else {
                  return xanStAllocCached(tail(qr), ("fmodc:" + al_str(a) + ":" + al_str(cd)), [sym("fmod-c"), a, cd]);
                }
              })()
              : (() => {
                const qr = xanStAllocCached(s1, ("fdiv:" + al_str(a) + ":" + al_str(v2)), [sym("fdiv"), a, v2]);
                const qid = head(qr);
                const rr = xanStAllocCached(tail(qr), ("fmod:" + al_str(a) + ":" + al_str(v2)), [sym("fmod"), a, v2]);
                const pr = xanStAllocCached(tail(rr), ("mul:" + al_str(qid) + ":" + al_str(v2)), [sym("mul"), qid, v2]);
                return cons((al_truthy(isDiv) ? qid : head(rr)), tail(pr));
              })()
          )
        );
      })()
    );
  } else if (al_eq(op, sym("fxshl"))) {
    const ck = xanVcKnownConst(v2, al_at(st, 3n));
    if (((ck === null) || (ck < 0n) || (ck > 60n))) {
      return cons(null, "fxshl requires provably constant shift count in 0..60");
    } else {
      return cons(true, xanStFreshIntEq(st, "__fxshl", xanLinVarC(a, xanPow2Loop(ck, 1n))));
    }
  } else {
    return cons(null, ("Unsupported arithmetic op: " + al_str(op)));
  }
}

/** Symbolically evaluate exact and fixnum arithmetic (+, -, *, /, mod, fx*, fxshl), generating overflow and div!=0 VCs. */
export function xanVcEvalArithOp(op: unknown, isFx: unknown, brs: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const ids = al_at(b, 0n);
    const ks = al_at(b, 1n);
    const st0 = al_at(b, 2n);
    const a = nth(0n, ids);
    const v2 = nth(1n, ids);
    const ka = nth(0n, ks);
    const kb = nth(1n, ks);
    const rk = xanArithResultKind(ka, kb, isFx);
    if ((rk === null)) {
      return cons(
        null,
        ("Arithmetic op '" + al_str(op) + "' requires int operands, got " + al_str(ka) + " and " + al_str(kb))
      );
    } else {
      return xanLetOk(
        (st(
          (al_truthy(isFx) ? xanLetOk(
            (r1(xanVcProveRange(st0, a, xanFxMin(), xanFxMax(), (al_str(op) + " lhs fixnum"))))(),
            xanVcProveRange(r1, v2, xanFxMin(), xanFxMax(), (al_str(op) + " rhs fixnum"))
          ) : (al_truthy(xanUtdP(rk)) ? xanStEvent(st0, (al_eq(op, sym("mod")) ? sym("num2i") : (al_eq(op, sym("/")) ? sym("num2d") : sym("num2"))), [a, v2]) : (al_truthy(xanUtdP(ka)) ? xanStEvent(st0, sym("int"), [a]) : (al_truthy(xanUtdP(kb)) ? xanStEvent(st0, sym("int"), [v2]) : cons(true, st0)))))
        ))(),
        (al_truthy(xanUtdP(rk)) ? xanLetOk(
          (s1(
            (
              (al_eq(op, sym("/")) || al_eq(op, sym("mod")))
                ? xanVcProveNz(st, v2, (al_str(op) + " divisor != 0"))
                : cons(true, st)
            )
          ))(),
          (() => {
            const ar = xanStAllocCached(s1, ("utdarith:" + al_str(op) + ":" + al_str(a) + ":" + al_str(v2)), [sym("var"), "__utd_arith", sym("int")]);
            const s2 = xanStAddEvFact(tail(ar), sym("deriv"), [head(ar), a, v2]);
            return xanVcEvalArithOp(op, isFx, tail(brs), cons([head(ar), rk, s2], acc));
          })()
        ) : xanLetOk(
          (rp(xanVcArithIntTerm(op, a, v2, st)))(),
          (() => {
            const rid = head(rp);
            const s1 = tail(rp);
            return xanLetOk(
              (sr1(
                (
                  (al_truthy(isFx) || al_eq(op, sym("fxshl")))
                    ? xanVcProveRange(s1, rid, xanFxMin(), xanFxMax(), (al_str(op) + " result fixnum"))
                    : cons(true, s1)
                )
              ))(),
              xanVcEvalArithOp(op, isFx, tail(brs), cons([rid, rk, sr1], acc))
            );
          })()
        ))
      );
    }
  }
}

/**
 * Evaluate typed vector operations with FULL runtime bounds, cap & domain safety VCs
 * Return the runtime maximum allocation length cap for a typed vector kind.
 */
export function xanVcVecCapFor(vt: unknown): unknown {
  switch (vt) {
    case sym("i64vec"):
    {
      return xanI64vecCap();
    }
    case sym("i32vec"):
    {
      return xanI32vecCap();
    }
    case sym("u8vec"):
    {
      return xanU8vecCap();
    }
    case sym("f32vec"):
    {
      return xanF32vecCap();
    }
    case sym("f64vec"):
    {
      return xanI64vecCap();
    }
    default:
    {
      return 0n;
    }
  }
}

/** Prove a vector element value fits within the domain of i64-vec, i32-vec, u8-vec, or f32-vec. */
export function xanVcProveVecElemRange(st: unknown, vt: unknown, valId: unknown, valK: unknown): unknown {
  if (al_eq(vt, sym("i64vec"))) {
    if ((!(al_eq(valK, sym("int"))))) {
      return cons(null, "i64-vec element must be int");
    } else {
      return xanVcProveRange(st, valId, xanI64RawMin(), xanI64RawMax(), "i64-vec element i64");
    }
  } else if (al_eq(vt, sym("i32vec"))) {
    if ((!(al_eq(valK, sym("int"))))) {
      return cons(null, "i32-vec element must be int");
    } else {
      return xanVcProveRange(st, valId, xanI32Min(), xanI32Max(), "i32-vec element i32");
    }
  } else if (al_eq(vt, sym("u8vec"))) {
    if ((!(al_eq(valK, sym("int"))))) {
      return cons(null, "u8-vec element must be int");
    } else {
      return xanVcProveRange(st, valId, 0n, 255n, "u8-vec element u8");
    }
  } else if (al_eq(vt, sym("f32vec"))) {
    if ((al_eq(valK, sym("float")) || al_eq(valK, sym("int")))) {
      return cons(true, st);
    } else {
      return cons(null, "f32-vec element must be float or int");
    }
  } else {
    return cons(null, "unknown vector type");
  }
}

/** Return the symbolic element kind ('float for f32-vec, 'int for integer vectors). */
export function xanVcVecElemKind(vt: unknown): unknown {
  if (al_eq(vt, sym("f32vec"))) {
    return sym("float");
  } else {
    return sym("int");
  }
}

/** Return true if every kind in a non-empty list is equal to the first element's kind. */
export function xanAllKindsEqualLoop(k0: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (al_equal(k0, head(ks))) {
    return xanAllKindsEqualLoop(k0, tail(ks));
  } else {
    return null;
  }
}

/** Return true if a non-empty tuple element-kind list is homogeneous. */
export function xanAllKindsEqualP(ks: unknown): unknown {
  return (pairp(ks) ? xanAllKindsEqualLoop(head(ks), tail(ks)) : null);
}

/** Length branch (vec len-id 'int st) of a vector/str/list operand, first pinning a tuple operand's fixed length. */
// local
function xanVcLenBr(st: unknown, vid: unknown, k: unknown): unknown {
  const lr = xanStVlen((al_truthy(xanTupleKindP(k)) ? xanStAssumeTupleLen(st, vid, k) : st), vid);
  return [head(lr), sym("int"), tail(lr)];
}

/** Length-style vector ops (*-vec-len, vec-len, len, length): type-check the operand and return its length branch. */
export function xanVcVecOpLenBr(op: unknown, ids: unknown, ks: unknown, st: unknown, nargs: unknown): unknown {
  if ((al_eq(op, sym("i64-vec-len")) ||
    al_eq(op, sym("i32-vec-len")) ||
    al_eq(op, sym("u8-vec-len")) ||
    al_eq(op, sym("f32-vec-len")))) {
    const want = (() => {
      switch (op) {
        case sym("i64-vec-len"):
        {
          return sym("i64vec");
        }
        case sym("i32-vec-len"):
        {
          return sym("i32vec");
        }
        case sym("u8-vec-len"):
        {
          return sym("u8vec");
        }
        default:
        {
          return sym("f32vec");
        }
      }
    })();
    if ((!((nargs === 1n) && al_eq(nth(0n, ks), want)))) {
      return cons(null, (al_str(op) + " requires 1 arg of type " + al_str(want)));
    } else {
      return cons(true, xanVcLenBr(st, nth(0n, ids), want));
    }
  } else if (al_eq(op, sym("vec-len"))) {
    if ((!(nargs === 1n))) {
      return cons(null, "vec-len requires 1 arg");
    } else {
      const k0 = nth(0n, ks);
      const v0 = nth(0n, ids);
      if ((al_truthy(xanTupleKindP(k0)) || al_truthy(xanVecKindP(k0)))) {
        return cons(true, xanVcLenBr(st, v0, k0));
      } else {
        return xanErrCat("vec-len unsupported on type ", al_str(k0));
      }
    }
  } else if (al_eq(op, sym("len"))) {
    if ((!(nargs === 1n))) {
      return cons(null, "len requires 1 arg");
    } else {
      const k0 = nth(0n, ks);
      const v0 = nth(0n, ids);
      if ((al_truthy(xanTupleKindP(k0)) ||
        al_eq(k0, sym("i64vec")) ||
        al_eq(k0, sym("i32vec")) ||
        al_eq(k0, sym("u8vec")) ||
        al_eq(k0, sym("f32vec")) ||
        al_eq(k0, sym("f64vec")) ||
        al_eq(k0, sym("str")) ||
        al_truthy(xanVecKindP(k0)) ||
        al_truthy(xanListKindP(k0)))) {
        return cons(true, xanVcLenBr(st, v0, k0));
      } else {
        return xanErrCat("len unsupported on type ", al_str(k0));
      }
    }
  } else if (al_eq(op, sym("length"))) {
    if ((!(nargs === 1n))) {
      return cons(null, "length requires 1 arg");
    } else {
      const k0 = nth(0n, ks);
      const v0 = nth(0n, ids);
      if ((al_truthy(xanTupleKindP(k0)) ||
        al_eq(k0, sym("str")) ||
        al_truthy(xanVecKindP(k0)) ||
        al_truthy(xanListKindP(k0)))) {
        return cons(true, xanVcLenBr(st, v0, k0));
      } else {
        return cons(null, ("length unsupported on typed vector/type " + al_str(k0) + " (use len)"));
      }
    }
  } else {
    return xanErrCat("Unsupported vector op: ", al_str(op));
  }
}

/** vec-ref branch: constant-index or homogeneous tuple indexing and bounds-checked (vec T) indexing. */
export function xanVcVecOpRefBr(op: unknown, ids: unknown, ks: unknown, st: unknown, nargs: unknown): unknown {
  if (al_eq(op, sym("vec-ref"))) {
    if ((!(nargs === 2n))) {
      return cons(null, "vec-ref requires 2 args");
    } else {
      const k0 = nth(0n, ks);
      const k1 = nth(1n, ks);
      const vId = nth(0n, ids);
      const iId = nth(1n, ids);
      if ((!(al_eq(k1, sym("int"))))) {
        return cons(null, ("vec-ref requires int index, got " + al_str(k1)));
      } else if (al_truthy(xanTupleKindP(k0))) {
        const elemKs = tail(k0);
        const tn = xanProperListLen(elemKs);
        const s1 = xanStAssumeTupleLen(st, vId, k0);
        const lr = xanStVlen(s1, vId);
        const lid = head(lr);
        const s1b = tail(lr);
        const c = xanVcKnownConst(iId, al_at(s1b, 3n));
        if ((!(c === null))) {
          if (((c < 0n) || (c >= tn))) {
            return cons(
              null,
              ("vec-ref tuple index " + al_str(c) + " out of bounds for tuple of length " + al_str(tn))
            );
          } else {
            return xanLetOk(
              (r2(xanVcProveIndex(s1b, iId, lid, "vec-ref tuple")))(),
              (() => {
                const ek = nth(c, elemKs);
                const vd = ((al_at(r2, 1n)).get(vId) ?? null);
                if ((al_eq(al_at(vd, 0n), sym("app")) &&
                  al_eq(al_at(vd, 1n), sym("tuple")) &&
                  (c < xanProperListLen(al_at(vd, 2n))))) {
                  return cons(true, [nth(c, al_at(vd, 2n)), ek, r2]);
                } else {
                  const ar = xanStApp(r2, ("tup-ref:" + al_str(c)), cons(sym("tup-ref"), c), [vId], ek);
                  return cons(true, [head(ar), xanUtdKind(ek), tail(ar)]);
                }
              })()
            );
          }
        } else if ((!al_truthy(xanAllKindsEqualP(elemKs)))) {
          return cons(null, "vec-ref on heterogeneous tuple requires a provably constant index");
        } else {
          return xanLetOk(
            (r2(xanVcProveIndex(s1b, iId, lid, "vec-ref tuple")))(),
            (() => {
              const ek = head(elemKs);
              const ar = xanStApp(r2, "vref:tuple", cons(sym("vref"), sym("tuple")), [vId, iId], ek);
              return cons(true, [head(ar), xanUtdKind(ek), tail(ar)]);
            })()
          );
        }
      } else if ((pairp(k0) && al_eq(head(k0), sym("vec")))) {
        const ek = tail(k0);
        const lr = xanStVlen(st, vId);
        const lid = head(lr);
        const s1 = tail(lr);
        return xanLetOk(
          (r2(xanVcProveIndex(s1, iId, lid, "vec-ref")))(),
          (() => {
            const ar = xanStApp(r2, "vref:vec", cons(sym("vref"), sym("vec")), [vId, iId], ek);
            return cons(true, [head(ar), xanUtdKind(ek), tail(ar)]);
          })()
        );
      } else {
        return cons(null, ("vec-ref requires tuple or parameterized (vec T), got " + al_str(k0)));
      }
    }
  } else {
    return xanErrCat("Unsupported vector op: ", al_str(op));
  }
}

/** Typed vector constructors and accessors (*-vec-make, *-vec-ref, *-vec-set) with cap, bounds and domain VCs. */
export function xanVcVecOpTypedBr(op: unknown, ids: unknown, ks: unknown, st: unknown, nargs: unknown): unknown {
  if ((al_eq(op, sym("i64-vec-make")) ||
    al_eq(op, sym("i32-vec-make")) ||
    al_eq(op, sym("u8-vec-make")) ||
    al_eq(op, sym("f32-vec-make")))) {
    if ((!(nargs === 2n))) {
      return xanErrCat(al_str(op), " requires 2 args");
    } else {
      const vt = (() => {
        switch (op) {
          case sym("i64-vec-make"):
          {
            return sym("i64vec");
          }
          case sym("i32-vec-make"):
          {
            return sym("i32vec");
          }
          case sym("u8-vec-make"):
          {
            return sym("u8vec");
          }
          default:
          {
            return sym("f32vec");
          }
        }
      })();
      const nId = nth(0n, ids);
      const vId = nth(1n, ids);
      if ((!(al_eq(nth(0n, ks), sym("int"))))) {
        return xanErrCat(al_str(op), " size must be int");
      } else {
        return xanLetOk(
          (r1(xanVcProveRange(st, nId, 0n, xanVcVecCapFor(vt), (al_str(op) + " length cap"))))(r2(xanVcProveVecElemRange(r1, vt, vId, nth(1n, ks)))),
          (() => {
            const ar = xanStApp(r2, ("vmake:" + al_str(vt)), cons(sym("vmake"), vt), [nId, vId], vt);
            const vid = head(ar);
            const lr = xanStVlen(tail(ar), vid);
            const s3 = xanStAddEqInt(tail(lr), xanLinSub(xanLinVar(head(lr)), xanLinVar(nId)));
            return cons(true, [vid, vt, s3]);
          })()
        );
      }
    }
  } else if ((al_eq(op, sym("i64-vec-ref")) ||
    al_eq(op, sym("i32-vec-ref")) ||
    al_eq(op, sym("u8-vec-ref")) ||
    al_eq(op, sym("f32-vec-ref")))) {
    if ((!(nargs === 2n))) {
      return xanErrCat(al_str(op), " requires 2 args");
    } else {
      const vt = (() => {
        switch (op) {
          case sym("i64-vec-ref"):
          {
            return sym("i64vec");
          }
          case sym("i32-vec-ref"):
          {
            return sym("i32vec");
          }
          case sym("u8-vec-ref"):
          {
            return sym("u8vec");
          }
          default:
          {
            return sym("f32vec");
          }
        }
      })();
      const vId = nth(0n, ids);
      const iId = nth(1n, ids);
      if ((!(al_eq(nth(0n, ks), vt) && al_eq(nth(1n, ks), sym("int"))))) {
        return xanErrCat(al_str(op), " type mismatch");
      } else {
        const lr = xanStVlen(st, vId);
        const lid = head(lr);
        const s1 = tail(lr);
        return xanLetOk(
          (r2(xanVcProveIndex(s1, iId, lid, al_str(op))))(),
          (() => {
            const ek = xanVcVecElemKind(vt);
            const ar = xanStApp(r2, ("vref:" + al_str(vt)), cons(sym("vref"), vt), [vId, iId], ek);
            const rid = head(ar);
            const s2 = tail(ar);
            const s3 = (al_eq(vt, sym("u8vec")) ? xanStAddLe(xanStAddLe(s2, xanLinVarC(rid, -1n)), xanLinAdd(xanLinVar(rid), xanLinConst(-255n))) : (al_eq(vt, sym("i32vec")) ? xanStAddLe(xanStAddLe(s2, xanLinAdd(xanLinVarC(rid, -1n), xanLinConst(xanI32Min()))), xanLinAdd(xanLinVar(rid), xanLinConst((0n - xanI32Max())))) : (al_eq(vt, sym("i64vec")) ? xanStAssumeRange(s2, rid, xanI64RawMin(), xanI64RawMax()) : s2)));
            return cons(true, [rid, ek, s3]);
          })()
        );
      }
    }
  } else if ((al_eq(op, sym("i64-vec-set")) ||
    al_eq(op, sym("i32-vec-set")) ||
    al_eq(op, sym("u8-vec-set")) ||
    al_eq(op, sym("f32-vec-set")))) {
    if ((!(nargs === 3n))) {
      return xanErrCat(al_str(op), " requires 3 args");
    } else {
      const vt = (() => {
        switch (op) {
          case sym("i64-vec-set"):
          {
            return sym("i64vec");
          }
          case sym("i32-vec-set"):
          {
            return sym("i32vec");
          }
          case sym("u8-vec-set"):
          {
            return sym("u8vec");
          }
          default:
          {
            return sym("f32vec");
          }
        }
      })();
      const vId = nth(0n, ids);
      const iId = nth(1n, ids);
      const xId = nth(2n, ids);
      if ((!(al_eq(nth(0n, ks), vt) && al_eq(nth(1n, ks), sym("int"))))) {
        return xanErrCat(al_str(op), " type mismatch");
      } else {
        const lr = xanStVlen(st, vId);
        const lid = head(lr);
        const s1 = tail(lr);
        return xanLetOk(
          (r2(xanVcProveIndex(s1, iId, lid, al_str(op))))(r3(xanVcProveVecElemRange(r2, vt, xId, nth(2n, ks)))),
          (() => {
            const ar = xanStApp(r3, ("vset:" + al_str(vt)), cons(sym("vset"), vt), [vId, iId, xId], vt);
            const nid = head(ar);
            const nlr = xanStVlen(tail(ar), nid);
            const s4 = xanStAddEqInt(tail(nlr), xanLinSub(xanLinVar(head(nlr)), xanLinVar(lid)));
            return cons(true, [nid, vt, s4]);
          })()
        );
      }
    }
  } else {
    return xanErrCat("Unsupported vector op: ", al_str(op));
  }
}

/** Typed vector arithmetic and scans (add/dot, f32 scale, u8 find, *-vec-sum) with length and range facts. */
export function xanVcVecOpArithBr(op: unknown, ids: unknown, ks: unknown, st: unknown, nargs: unknown): unknown {
  if ((al_eq(op, sym("i32-vec-add")) ||
    al_eq(op, sym("f32-vec-add")) ||
    al_eq(op, sym("i32-vec-dot")))) {
    if ((!(nargs === 2n))) {
      return xanErrCat(al_str(op), " requires 2 args");
    } else {
      const vt = (al_eq(op, sym("f32-vec-add")) ? sym("f32vec") : sym("i32vec"));
      const aId = nth(0n, ids);
      const bId = nth(1n, ids);
      if ((!(al_eq(nth(0n, ks), vt) && al_eq(nth(1n, ks), vt)))) {
        return xanErrCat(al_str(op), " type mismatch");
      } else {
        const la = xanStVlen(st, aId);
        const lb = xanStVlen(tail(la), bId);
        return xanLetOk(
          (er(xanVcProveIntEq(tail(lb), head(la), head(lb), (al_str(op) + " equal lengths"))))(),
          (
            al_eq(op, sym("i32-vec-dot"))
              ? (() => {
                const ar = xanStApp(er, "i32dot", sym("i32dot"), [aId, bId], sym("int"));
                return cons(true, [head(ar), sym("int"), tail(ar)]);
              })()
              : (() => {
                const ar = xanStApp(er, ("vadd:" + al_str(vt)), cons(sym("vadd"), vt), [aId, bId], vt);
                const nid = head(ar);
                const nlr = xanStVlen(tail(ar), nid);
                const s3 = xanStAddEqInt(tail(nlr), xanLinSub(xanLinVar(head(nlr)), xanLinVar(head(la))));
                return cons(true, [nid, vt, s3]);
              })()
          )
        );
      }
    }
  } else if (al_eq(op, sym("f32-vec-scale"))) {
    if ((!(nargs === 2n))) {
      return cons(null, "f32-vec-scale requires 2 args");
    } else {
      const aId = nth(0n, ids);
      const kId = nth(1n, ids);
      if ((!(al_eq(nth(0n, ks), sym("f32vec")) && al_eq(nth(1n, ks), sym("float"))))) {
        return cons(null, "f32-vec-scale type mismatch (expected f32-vec and f64)");
      } else {
        const la = xanStVlen(st, aId);
        const ar = xanStApp(tail(la), "f32scale", sym("f32scale"), [aId, kId], sym("f32vec"));
        const nid = head(ar);
        const nlr = xanStVlen(tail(ar), nid);
        const s3 = xanStAddEqInt(tail(nlr), xanLinSub(xanLinVar(head(nlr)), xanLinVar(head(la))));
        return cons(true, [nid, sym("f32vec"), s3]);
      }
    }
  } else if (al_eq(op, sym("u8-vec-find"))) {
    if ((!(nargs === 3n))) {
      return cons(null, "u8-vec-find requires 3 args");
    } else {
      const vId = nth(0n, ids);
      const bId = nth(1n, ids);
      const sId = nth(2n, ids);
      if ((!(al_eq(nth(0n, ks), sym("u8vec")) &&
        al_eq(nth(1n, ks), sym("int")) &&
        al_eq(nth(2n, ks), sym("int"))))) {
        return cons(null, "u8-vec-find type mismatch");
      } else {
        const lr = xanStVlen(st, vId);
        const lid = head(lr);
        const s1 = tail(lr);
        return xanLetOk(
          (r1(xanVcProveRange(s1, bId, 0n, 255n, "u8-vec-find byte")))(
            r2(xanVcProveLe(r1, xanLinVarC(sId, -1n), "u8-vec-find start >= 0")),
            r3(xanVcProveLe(r2, xanLinDiff(sId, lid), "u8-vec-find start <= len"))
          ),
          (() => {
            const ar = xanStApp(r3, "u8find", sym("u8find"), [vId, bId, sId], sym("int"));
            const rid = head(ar);
            const s4 = xanStAddLe(tail(ar), xanLinAdd(xanLinVarC(rid, -1n), xanLinConst(-1n)));
            const s5 = xanStAddLe(s4, xanLinLt(rid, lid));
            return cons(true, [rid, sym("int"), s5]);
          })()
        );
      }
    }
  } else if ((al_eq(op, sym("i64-vec-sum")) || al_eq(op, sym("i32-vec-sum")) || al_eq(op, sym("u8-vec-sum")))) {
    const want = (() => {
      switch (op) {
        case sym("i64-vec-sum"):
        {
          return sym("i64vec");
        }
        case sym("i32-vec-sum"):
        {
          return sym("i32vec");
        }
        default:
        {
          return sym("u8vec");
        }
      }
    })();
    if ((!((nargs === 1n) && al_eq(nth(0n, ks), want)))) {
      return cons(null, (al_str(op) + " requires 1 arg of type " + al_str(want)));
    } else {
      const vid = nth(0n, ids);
      const lr = xanStVlen(st, vid);
      const lid = head(lr);
      const ar = xanStApp(tail(lr), ("vsum:" + al_str(want)), cons(sym("vsum"), want), [vid], sym("int"));
      const rid = head(ar);
      const s0 = tail(ar);
      const s1 = (al_eq(op, sym("u8-vec-sum")) ? xanStAddLe(xanStAddLe(s0, xanLinVarC(rid, -1n)), xanLinSub(xanLinVar(rid), xanLinVarC(lid, 255n))) : (al_eq(op, sym("i32-vec-sum")) ? xanStAddLe(xanStAddLe(s0, xanLinAdd(xanLinVarC(lid, xanI32Min()), xanLinVarC(rid, -1n))), xanLinSub(xanLinVar(rid), xanLinVarC(lid, xanI32Max()))) : xanStAddLe(xanStAddLe(s0, xanLinAdd(xanLinVarC(lid, xanI64RawMin()), xanLinVarC(rid, -1n))), xanLinSub(xanLinVar(rid), xanLinVarC(lid, xanI64RawMax())))));
      return cons(true, [rid, sym("int"), s1]);
    }
  } else {
    return xanErrCat("Unsupported vector op: ", al_str(op));
  }
}

/** Route one vector-op branch to its group evaluator, returning (cons t branch) or a (cons nil msg) rejection. */
export function xanVcVecOpBr(op: unknown, ids: unknown, ks: unknown, st: unknown, nargs: unknown): unknown {
  if ((al_eq(op, sym("i64-vec-len")) ||
    al_eq(op, sym("i32-vec-len")) ||
    al_eq(op, sym("u8-vec-len")) ||
    al_eq(op, sym("f32-vec-len")) ||
    al_eq(op, sym("vec-len")) ||
    al_eq(op, sym("len")) ||
    al_eq(op, sym("length")))) {
    return xanVcVecOpLenBr(op, ids, ks, st, nargs);
  } else if (al_eq(op, sym("vec-ref"))) {
    return xanVcVecOpRefBr(op, ids, ks, st, nargs);
  } else if ((al_eq(op, sym("i64-vec-make")) ||
    al_eq(op, sym("i32-vec-make")) ||
    al_eq(op, sym("u8-vec-make")) ||
    al_eq(op, sym("f32-vec-make")) ||
    al_eq(op, sym("i64-vec-ref")) ||
    al_eq(op, sym("i32-vec-ref")) ||
    al_eq(op, sym("u8-vec-ref")) ||
    al_eq(op, sym("f32-vec-ref")) ||
    al_eq(op, sym("i64-vec-set")) ||
    al_eq(op, sym("i32-vec-set")) ||
    al_eq(op, sym("u8-vec-set")) ||
    al_eq(op, sym("f32-vec-set")))) {
    return xanVcVecOpTypedBr(op, ids, ks, st, nargs);
  } else {
    return xanVcVecOpArithBr(op, ids, ks, st, nargs);
  }
}

/** Symbolically evaluate typed vector ops, tuple vec-len/vec-ref, and len/length, discharging bounds, cap, and domain VCs. */
export function xanVcEvalVecOp(op: unknown, brs: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const ids = al_at(b, 0n);
    return xanLetOk(
      (br(xanVcVecOpBr(op, ids, al_at(b, 1n), al_at(b, 2n), xanProperListLen(ids))))(),
      xanVcEvalVecOp(op, tail(brs), cons(br, acc))
    );
  }
}

/**
 * Shared result of the *-get-or / list-head-or lookups: prove an int default fix61 where the element kind ek may
 * hold an int, then return the lookup branch, whose value is unvalidated (stored values are never checked against T).
 */
// local
function xanVcGetOrBr(op: unknown, appOp: unknown, ids: unknown, dfltId: unknown, dk: unknown, ek: unknown, st: unknown): unknown {
  return xanLetOk(
    (s1(
      (
        (al_eq(dk, sym("int")) && (al_eq(ek, sym("int")) || al_truthy(xanKindOptOrUnionHasIntP(ek))))
          ? xanVcProveRange(st, dfltId, xanFxMin(), xanFxMax(), (al_str(op) + " default fix61"))
          : cons(true, st)
      )
    ))(),
    (() => {
      const ar = xanStApp(s1, al_str(appOp), appOp, ids, ek);
      return cons(true, [head(ar), xanUtdKind(ek), tail(ar)]);
    })()
  );
}

/**
 * Symbolically evaluate safe stdlib helpers (map-get-or, get-or, vec-get-or, pvec-get-or, list-head-or, try-parse-lisp),
 * checking argument types and fix61 defaults; element results are opaque terms of unvalidated (utd) kind.
 */
export function xanVcEvalSafeStdlib(op: unknown, brs: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const ids = al_at(b, 0n);
    const ks = al_at(b, 1n);
    const st = al_at(b, 2n);
    const nargs = xanProperListLen(ids);
    if ((al_eq(op, sym("map-get-or")) || al_eq(op, sym("get-or")))) {
      if ((!(nargs === 3n))) {
        return xanErrCat(al_str(op), " requires 3 args");
      } else {
        const mk = nth(0n, ks);
        const kk = nth(1n, ks);
        const dk = nth(2n, ks);
        if ((!(pairp(mk) && al_eq(head(mk), sym("map")) && pairp(tail(mk))))) {
          return xanErrCat(al_str(op), " requires parameterized (map K V) container");
        } else if ((!(al_truthy(xanKindCompatP(kk, head(tail(mk)))) && al_truthy(xanKindCompatP(dk, tail(tail(mk))))))) {
          return xanErrCat(al_str(op), " key/default type mismatch");
        } else {
          return xanLetOk(
            (br(xanVcGetOrBr(op, sym("map-get-or"), ids, nth(2n, ids), dk, tail(tail(mk)), st)))(),
            xanVcEvalSafeStdlib(op, tail(brs), cons(br, acc))
          );
        }
      }
    } else if ((al_eq(op, sym("vec-get-or")) || al_eq(op, sym("pvec-get-or")))) {
      if ((!(nargs === 3n))) {
        return xanErrCat(al_str(op), " requires 3 args");
      } else {
        const tag = (al_eq(op, sym("vec-get-or")) ? sym("vec") : sym("pvec"));
        const vk = nth(0n, ks);
        const ik = nth(1n, ks);
        const dk = nth(2n, ks);
        if ((!(pairp(vk) && al_eq(head(vk), tag) && al_eq(ik, sym("int"))))) {
          return cons(null, (al_str(op) + " requires parameterized (" + al_str(tag) + " T) and i64 index"));
        } else if ((!(al_truthy(xanKindCompatP(dk, tail(vk)))))) {
          return xanErrCat(al_str(op), " default type mismatch");
        } else {
          return xanLetOk(
            (br(xanVcGetOrBr(op, op, ids, nth(2n, ids), dk, tail(vk), st)))(),
            xanVcEvalSafeStdlib(op, tail(brs), cons(br, acc))
          );
        }
      }
    } else if (al_eq(op, sym("list-head-or"))) {
      if ((!(nargs === 2n))) {
        return cons(null, "list-head-or requires 2 args");
      } else {
        const lk = nth(0n, ks);
        const dk = nth(1n, ks);
        if (al_eq(lk, sym("empty-list"))) {
          return xanVcEvalSafeStdlib(op, tail(brs), cons([nth(1n, ids), dk, st], acc));
        } else if ((pairp(lk) && al_eq(head(lk), sym("list")))) {
          const ek = tail(lk);
          if ((!(al_truthy(xanKindCompatP(dk, ek))))) {
            return cons(null, "list-head-or default type mismatch");
          } else {
            return xanLetOk(
              (br(xanVcGetOrBr(op, op, ids, nth(1n, ids), dk, ek, st)))(),
              xanVcEvalSafeStdlib(op, tail(brs), cons(br, acc))
            );
          }
        } else {
          return cons(null, "list-head-or requires parameterized (list T) container");
        }
      }
    } else if (al_eq(op, sym("try-parse-lisp"))) {
      if ((!((nargs === 1n) && al_eq(nth(0n, ks), sym("str"))))) {
        return cons(null, "try-parse-lisp requires 1 str argument");
      } else {
        const ar = xanStApp(st, "try-parse-lisp", sym("try-parse-lisp"), ids, sym("vec"));
        const rid = head(ar);
        return xanVcEvalSafeStdlib(op, tail(brs), cons([rid, sym("vec"), tail(ar)], acc));
      }
    } else {
      return xanErrCat("Unsupported safe stdlib op: ", al_str(op));
    }
  }
}

/** Extract (ctor-name . field-ids) if a term ID directly denotes an ADT constructor application. */
export function xanVcCtorInfoOf(tid: unknown, terms: unknown): unknown {
  if ((!terms.has(tid))) {
    return null;
  } else {
    const d = (terms.get(tid) ?? null);
    if ((al_eq(al_at(d, 0n), sym("app")) &&
      pairp(al_at(d, 1n)) &&
      al_eq(head(al_at(d, 1n)), sym("ctor")))) {
      return cons(tail(al_at(d, 1n)), al_at(d, 2n));
    } else {
      return null;
    }
  }
}

/** Search path term-equality hypotheses to find a known ADT constructor bound to a scrutinee term. */
export function xanVcFindBoundCtorLoop(sv: unknown, teqs: unknown, terms: unknown): unknown {
  if ((teqs === null)) {
    return null;
  } else {
    const p = head(teqs);
    const other = ((head(p) === sv) ? tail(p) : ((tail(p) === sv) ? head(p) : null));
    if ((other === null)) {
      return xanVcFindBoundCtorLoop(sv, tail(teqs), terms);
    } else {
      const ci = xanVcCtorInfoOf(other, terms);
      if ((!(ci === null))) {
        return ci;
      } else {
        return xanVcFindBoundCtorLoop(sv, tail(teqs), terms);
      }
    }
  }
}

/** Return the known ADT constructor and field IDs for a scrutinee term from its descriptor or path equalities. */
export function xanVcFindBoundCtor(sv: unknown, st: unknown): unknown {
  const c0 = xanVcCtorInfoOf(sv, al_at(st, 1n));
  if ((!(c0 === null))) {
    return c0;
  } else {
    return xanVcFindBoundCtorLoop(sv, al_at(st, 4n), al_at(st, 1n));
  }
}

/** Is a match pattern catch-all-like (_, else, t, a binding variable, or an (or ...) with such an alternative)? */
export function xanPatWildLikeP(pat: unknown, vmap: unknown): unknown {
  if ((al_eq(pat, sym("_")) || al_eq(pat, sym("else")) || al_eq(pat, true))) {
    return true;
  } else if (al_eq(pat, sym("__xt18a_end"))) {
    return null;
  } else if ((symbolp(pat) && (!(pat === null)))) {
    return al_bool((!(vmap.has(pat) && (al_at((vmap.get(pat) ?? null), 2n) === null))));
  } else if ((pairp(pat) && al_eq(head(pat), sym("or")))) {
    return xanPatsAnyWildLikeP(tail(pat), vmap);
  } else {
    return null;
  }
}

/** Does any pattern in a list look like a catch-all (see xan-pat-wild-like-p)? */
export function xanPatsAnyWildLikeP(ps: unknown, vmap: unknown): unknown {
  if ((!pairp(ps))) {
    return null;
  } else if (al_truthy(xanPatWildLikeP(head(ps), vmap))) {
    return true;
  } else {
    return xanPatsAnyWildLikeP(tail(ps), vmap);
  }
}

/**
 * Match an arm against scrutinee (sv, sk0) -> (cons t (vec matched-env-sts fallthrough-sts)) | (cons nil err); a utd
 * scrutinee matches on its stripped kind, binders stay utd, and catch-all or t/nil arms on it fail closed.
 * `trust-inv` tracks whether the scrutinee comes from a validated ADT value so variant field invariants may be assumed.
 */
export function xanVcMatchPat(pat: unknown, sv: unknown, sk0: unknown, env: unknown, st: unknown, genv: unknown, fromOr: unknown, isTop: unknown, trustInv: unknown): unknown {
  const u = xanUtdP(sk0);
  const sk = xanStripUtd(sk0);
  if (al_truthy(xanT18aPatP(pat))) {
    return xanT18aVcMatchPat(pat, sv, sk0, env, st, genv, trustInv);
  } else if ((al_truthy(u) &&
    al_truthy(isTop) &&
    pairp(sk) &&
    (al_eq(head(sk), sym("data")) || al_eq(head(sk), sym("struct"))) &&
    al_truthy(xanPatWildLikeP(pat, xanGeVmap(genv))))) {
    return cons(
      null,
      ("Catch-all match arm on an unvalidated ADT/struct value (payload, element or generic field) is unmodeled; match every constructor explicitly: " + al_str(sk))
    );
  } else if ((al_truthy(u) && (al_eq(pat, true) || (pat === null)))) {
    return cons(null, ("Pattern t/nil on an unvalidated value is unmodeled: " + al_str(sk)));
  } else if ((al_truthy(u) && (numberp(pat) || stringp(pat)))) {
    return cons(
      null,
      ("Literal pattern on an unvalidated value (payload, element or generic field) is unmodeled: " + al_str(sk))
    );
  } else if (al_eq(pat, sym("_"))) {
    return cons(true, [[cons(env, st)], null]);
  } else if (al_truthy(xanNameSymP(pat))) {
    const vmap = xanGeVmap(genv);
    if ((vmap.has(pat) && (al_at((vmap.get(pat) ?? null), 2n) === null))) {
      if ((!(pairp(sk) &&
        al_eq(head(sk), sym("data")) &&
        al_eq(head(tail(sk)), al_at((vmap.get(pat) ?? null), 0n))))) {
        return cons(null, ("ADT pattern '" + al_str(pat) + "' does not match scrutinee type " + al_str(sk)));
      } else {
        const bc = xanVcFindBoundCtor(sv, st);
        if ((!(bc === null))) {
          if (al_eq(head(bc), pat)) {
            return cons(true, [[cons(env, st)], null]);
          } else {
            return cons(true, [null, [st]]);
          }
        } else {
          const cr = xanStApp(st, ("ctor:" + al_str(pat)), cons(sym("ctor"), pat), null, sk);
          const cid = head(cr);
          const s1 = tail(cr);
          const mSt = xanStAddTeq(s1, sv, cid);
          const fSt = xanStAddTne(s1, sv, cid);
          return xanLetOk(
            (mp(xanVcPruneStates([mSt], null)))(fp(xanVcPruneStates([fSt], null))),
            cons(true, [xanVcTagEnv(env, mp, null), fp])
          );
        }
      }
    } else {
      return cons(true, [[cons(mapPut(env, pat, cons(sv, sk0)), st)], null]);
    }
  } else if (al_eq(pat, true)) {
    if (al_eq(sk, sym("bool"))) {
      return xanLetOk(
        (mp(xanVcPruneStates([xanStAddTeq(st, sv, xanStTrueId())], null)))(fp(xanVcPruneStates([xanStAddTne(st, sv, xanStTrueId())], null))),
        cons(true, [xanVcTagEnv(env, mp, null), fp])
      );
    } else if ((al_truthy(isTop) && (!al_truthy(fromOr)) && pairp(sk) && al_eq(head(sk), sym("data")))) {
      return cons(true, [[cons(env, st)], null]);
    } else {
      return xanErrCat("Pattern 't' is not a valid wildcard for type ", al_str(sk));
    }
  } else if ((pat === null)) {
    if (al_eq(sk, sym("bool"))) {
      return xanLetOk(
        (mp(xanVcPruneStates([xanStAddTeq(st, sv, xanStFalseId())], null)))(fp(xanVcPruneStates([xanStAddTne(st, sv, xanStFalseId())], null))),
        cons(true, [xanVcTagEnv(env, mp, null), fp])
      );
    } else if (al_truthy(xanListKindP(sk))) {
      const lr = xanStVlen(st, sv);
      const lid = head(lr);
      const s1 = tail(lr);
      return xanLetOk(
        (mp(xanVcPruneStates([xanStAddEqInt(s1, xanLinVar(lid))], null)))(fp(xanVcPruneStates([xanStAddLe(s1, xanLinAdd(xanLinVarC(lid, -1n), xanLinConst(1n)))], null))),
        cons(true, [xanVcTagEnv(env, mp, null), fp])
      );
    } else {
      return xanErrCat("Pattern 'nil' does not match type ", al_str(sk));
    }
  } else if (numberp(pat)) {
    if ((!al_truthy(xanIntKP(sk)))) {
      return cons(null, ("Integer pattern " + al_str(pat) + " does not match type " + al_str(sk)));
    } else {
      const mSt = xanStAddEqInt(st, xanLinAdd(xanLinVar(sv), xanLinConst((0n - pat))));
      const f1 = xanStAddLe(st, xanLinAdd(xanLinVar(sv), xanLinConst((1n + (0n - pat)))));
      const f2 = xanStAddLe(st, xanLinAdd(xanLinVarC(sv, -1n), xanLinConst((pat + 1n))));
      return xanLetOk(
        (mp(xanVcPruneStates([mSt], null)))(fp(xanVcPruneStates([f1, f2], null))),
        cons(true, [xanVcTagEnv(env, mp, null), fp])
      );
    }
  } else if (stringp(pat)) {
    if ((!(al_eq(sk, sym("str"))))) {
      return xanErrCat("String pattern does not match type ", al_str(sk));
    } else {
      const lr = xanStLit(st, pat, sym("str"));
      const lid = head(lr);
      const s1 = tail(lr);
      return xanLetOk(
        (mp(xanVcPruneStates([xanStAddTeq(s1, sv, lid)], null)))(fp(xanVcPruneStates([xanStAddTne(s1, sv, lid)], null))),
        cons(true, [xanVcTagEnv(env, mp, null), fp])
      );
    }
  } else if ((pairp(pat) && al_truthy(xanProperListP(pat)) && symbolp(head(pat)))) {
    const hd = head(pat);
    if (al_eq(hd, sym("or"))) {
      return xanVcMatchOrAlts(tail(pat), sv, sk0, env, [st], genv, trustInv, null);
    } else if (xanGeVmap(genv).has(hd)) {
      return xanVcMatchAdtCtor(hd, tail(pat), sv, sk, env, st, genv, trustInv);
    } else {
      return xanErrCat("Unsupported match pattern: ", al_str(hd));
    }
  } else {
    return cons(null, "Unsupported match pattern");
  }
}

/**
 * Match an ADT constructor pattern `(hd pats...)` against scrutinee `(sv, sk)`, assuming declared and instantiated
 * field invariants on non-wildcard binders whenever `trust-inv` holds and `sv` was not passed unvalidated.
 */
export function xanVcMatchAdtCtor(hd: unknown, pats: unknown, sv: unknown, sk: unknown, env: unknown, st: unknown, genv: unknown, trustInv: unknown): unknown {
  const vrec = (xanGeVmap(genv).get(hd) ?? null);
  const dname = al_at(vrec, 0n);
  const fspecs = al_at(vrec, 2n);
  if ((!(pairp(sk) && al_eq(head(sk), sym("data")) && al_eq(head(tail(sk)), dname)))) {
    return cons(null, ("ADT pattern '" + al_str(hd) + "' does not match scrutinee type " + al_str(sk)));
  } else {
    const drec = (xanGeDmap(genv).get(dname) ?? null);
    const tpBind = xanBindTparams(al_at(drec, 0n), tail(tail(sk)), new Map());
    const fksR = xanVcFieldKinds(fspecs, xanGeSmap(genv), xanGeDmap(genv), tpBind, null);
    if ((head(fksR) === null)) {
      return xanErrCat("Could not resolve ADT field types for ", al_str(hd));
    } else {
      const fks = tail(fksR);
      const bc = xanVcFindBoundCtor(sv, st);
      const effTrust = (al_truthy(trustInv) ? al_bool((!(al_truthy(xanT12EvUtdArgP(sv, st))))) : null);
      if ((!(bc === null))) {
        if (al_eq(head(bc), hd)) {
          return xanLetOk(
            (msts(
              (
                al_truthy(effTrust)
                  ? xanT12MatchFieldInvs(pats, fspecs, tpBind, tail(bc), fks, [st], genv)
                  : cons(true, [st])
              )
            ))(),
            xanVcMatchSubpats(pats, tail(bc), fks, xanVcTagEnv(env, msts, null), null, genv, effTrust)
          );
        } else {
          return cons(true, [null, [st]]);
        }
      } else {
        const ar = xanVcAllocAdtFields(pats, fks, st, null);
        const fids = head(ar);
        const s1 = tail(ar);
        const cr = xanStApp(s1, ("ctor:" + al_str(hd)), cons(sym("ctor"), hd), fids, sk);
        const cid = head(cr);
        const s2 = tail(cr);
        const srSv = xanStSizeof(s2, sv);
        const s3 = xanVcAddAdtSizeofEq(head(srSv), fids, fks, tail(srSv));
        const mSt = xanStAddTeq(s3, sv, cid);
        const fSt = xanStAddTne(s2, sv, cid);
        return xanLetOk(
          (mp(xanVcPruneStates([mSt], null)))(
            fp(xanVcPruneStates([fSt], null)),
            msts(
              (
                al_truthy(effTrust)
                  ? xanT12MatchFieldInvs(pats, fspecs, tpBind, fids, fks, mp, genv)
                  : cons(true, mp)
              )
            )
          ),
          xanVcMatchSubpats(pats, fids, fks, xanVcTagEnv(env, msts, null), fp, genv, effTrust)
        );
      }
    }
  }
}

/** Pair a symbolic environment with every state in a list. */
export function xanVcTagEnv(env: unknown, sts: unknown, acc: unknown): unknown {
  if ((sts === null)) {
    return reverse(acc);
  } else {
    return xanVcTagEnv(env, tail(sts), cons(cons(env, head(sts)), acc));
  }
}

/** Resolve formal struct/ADT field type specs into concrete semantic kinds under a type-parameter binding map. */
export function xanVcFieldKinds(fspecs: unknown, smap: unknown, dmap: unknown, tpBind: unknown, acc: unknown): unknown {
  if ((fspecs === null)) {
    return cons(true, reverse(acc));
  } else {
    const k = xanTypeKind(tail(head(fspecs)), smap, dmap, tpBind);
    if ((k === null)) {
      return cons(null, null);
    } else {
      return xanVcFieldKinds(tail(fspecs), smap, dmap, tpBind, cons(k, acc));
    }
  }
}

/**
 * Allocate fresh symbolic variables for unpacked ADT constructor fields. No range is assumed: payloads are never
 * checked by `match` (a forged or generic payload may be a BigInt, float or any other value).
 */
export function xanVcAllocAdtFields(pats: unknown, fks: unknown, st: unknown, acc: unknown): unknown {
  if ((fks === null)) {
    return cons(reverse(acc), st);
  } else {
    const fk = head(fks);
    const ar = xanStAllocFresh(st, [sym("var"), "__adt_f", xanT12TermKindView(fk)]);
    return xanVcAllocAdtFields(tail(pats), tail(fks), tail(ar), cons(head(ar), acc));
  }
}

/** Constrain sizeof(ctor) = 1 + sum(sizeof(adt_field_i)) to enable structural termination proofs. */
export function xanVcAddAdtSizeofEq(svSz: unknown, fids: unknown, fks: unknown, st: unknown): unknown {
  const r = xanVcSumAdtSizes(fids, fks, st, xanLinConst(1n));
  return xanStAddEqInt(tail(r), xanLinSub(xanLinVar(svSz), head(r)));
}

/** Sum the structural sizeof terms of all ADT-typed fields of a constructor. */
export function xanVcSumAdtSizes(fids: unknown, fks: unknown, st: unknown, linAcc: unknown): unknown {
  if ((fids === null)) {
    return cons(linAcc, st);
  } else {
    const k = head(fks);
    if ((pairp(k) && al_eq(head(k), sym("data")))) {
      const sr = xanStSizeof(st, head(fids));
      return xanVcSumAdtSizes(tail(fids), tail(fks), tail(sr), xanLinAdd(linAcc, xanLinVar(head(sr))));
    } else {
      return xanVcSumAdtSizes(tail(fids), tail(fks), st, linAcc);
    }
  }
}

/** Match constructor sub-patterns left-to-right against unpacked field IDs, collecting matched and fallthrough states. */
export function xanVcMatchSubpats(pats: unknown, fids: unknown, fks: unknown, ests: unknown, fsts: unknown, genv: unknown, trustInv: unknown): unknown {
  if (((pats === null) || (ests === null))) {
    return cons(true, [ests, fsts]);
  } else {
    return xanLetOk(
      (r(xanVcMatchSubpatOne(head(pats), head(fids), head(fks), ests, genv, trustInv, null, fsts)))(),
      xanVcMatchSubpats(tail(pats), tail(fids), tail(fks), al_at(r, 0n), al_at(r, 1n), genv, trustInv)
    );
  }
}

/**
 * Match one constructor field pattern, expanding nested ADT fields into disjoint variants when refutable.
 * The field value is bound as unvalidated (utd): `match` never checks payload types.
 */
export function xanVcMatchSubpatOne(pat: unknown, fid: unknown, fk: unknown, ests: unknown, genv: unknown, trustInv: unknown, macc: unknown, facc: unknown): unknown {
  if ((ests === null)) {
    return cons(true, [reverse(macc), facc]);
  } else {
    const es = head(ests);
    const env1 = head(es);
    const st1 = tail(es);
    const childTrust = (al_truthy(trustInv) ? al_bool((!(al_truthy(xanT12EvUtdArgP(fid, st1))))) : null);
    const st1_2 = (al_truthy(childTrust) ? xanStAddEvFact(st1, sym("inv-ok"), [fid]) : st1);
    const needExp = (
      pairp(fk) &&
      (
        al_eq(head(fk), sym("data")) &&
        al_bool((!(al_truthy(xanPatIrrefutableP(pat, xanGeVmap(genv))))))
      )
    );
    return xanLetOk(
      (er((al_truthy(needExp) ? xanVcExpandAdtSts(fid, fk, [st1_2], genv, null) : cons(true, [st1_2]))))(sr(xanVcMatchArmSts(pat, fid, xanUtdKind(fk), env1, er, genv, null, childTrust, null, null))),
      xanVcMatchSubpatOne(pat, fid, fk, tail(ests), genv, trustInv, xanRevAppend(al_at(sr, 0n), macc), xanRevAppend(al_at(sr, 1n), facc))
    );
  }
}

/** Evaluate (or ...) pattern alternatives sequentially, threading unmatched states to subsequent alternatives. */
export function xanVcMatchOrAlts(alts: unknown, sv: unknown, sk: unknown, env: unknown, remSts: unknown, genv: unknown, trustInv: unknown, macc: unknown): unknown {
  if (((alts === null) || (remSts === null))) {
    return cons(true, [reverse(macc), remSts]);
  } else {
    return xanLetOk(
      (r(xanVcMatchOrStep(head(alts), sv, sk, env, remSts, genv, trustInv, null, null)))(),
      xanVcMatchOrAlts(tail(alts), sv, sk, env, al_at(r, 1n), genv, trustInv, xanRevAppend(al_at(r, 0n), macc))
    );
  }
}

/** Match one (or ...) alternative pattern across all remaining unmatched states. */
export function xanVcMatchOrStep(pat: unknown, sv: unknown, sk: unknown, env: unknown, sts: unknown, genv: unknown, trustInv: unknown, macc: unknown, facc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, [reverse(macc), reverse(facc)]);
  } else {
    return xanLetOk(
      (r(xanVcMatchPat(pat, sv, sk, env, head(sts), genv, true, null, trustInv)))(),
      xanVcMatchOrStep(pat, sv, sk, env, tail(sts), genv, trustInv, xanRevAppend(al_at(r, 0n), macc), xanRevAppend(al_at(r, 1n), facc))
    );
  }
}

/** Expand a data-typed value sv into disjoint variant states so nested ADT matches close cleanly! */
export function xanVcExpandAdtVariants(vlist: unknown, sv: unknown, sk: unknown, tpBind: unknown, st: unknown, genv: unknown, acc: unknown): unknown {
  if ((vlist === null)) {
    return xanVcPruneStates(reverse(acc), null);
  } else {
    const v = head(vlist);
    const vn = head(v);
    const fspecs = tail(v);
    const fkr = xanVcFieldKinds(fspecs, xanGeSmap(genv), xanGeDmap(genv), tpBind, null);
    if ((head(fkr) === null)) {
      return xanErrCat("Could not resolve ADT variant field types for ", al_str(vn));
    } else {
      const fks = tail(fkr);
      const ar = xanVcAllocAdtFields(fspecs, fks, st, null);
      const fids = head(ar);
      const s1 = tail(ar);
      const cr = xanStApp(s1, ("ctor:" + al_str(vn)), cons(sym("ctor"), vn), fids, sk);
      const cid = head(cr);
      const s2 = tail(cr);
      const srSv = xanStSizeof(s2, sv);
      const s3 = xanVcAddAdtSizeofEq(head(srSv), fids, fks, tail(srSv));
      const s4 = xanStAddTeq(s3, sv, cid);
      return xanVcExpandAdtVariants(tail(vlist), sv, sk, tpBind, st, genv, cons(s4, acc));
    }
  }
}

/** Expand every unexpanded ADT scrutinee state into disjoint variant cases before matching. */
export function xanVcExpandAdtSts(sv: unknown, sk: unknown, sts: unknown, genv: unknown, acc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, reverse(acc));
  } else {
    const st = head(sts);
    if ((pairp(sk) &&
      al_eq(head(sk), sym("data")) &&
      xanGeDmap(genv).has(head(tail(sk))) &&
      (xanVcFindBoundCtor(sv, st) === null))) {
      const drec = (xanGeDmap(genv).get(head(tail(sk))) ?? null);
      const tpBind = xanBindTparams(al_at(drec, 0n), tail(tail(sk)), new Map());
      return xanLetOk(
        (er(xanVcExpandAdtVariants(al_at(drec, 1n), sv, sk, tpBind, st, genv, null)))(),
        xanVcExpandAdtSts(sv, sk, tail(sts), genv, xanRevAppend(er, acc))
      );
    } else {
      return xanVcExpandAdtSts(sv, sk, tail(sts), genv, cons(st, acc));
    }
  }
}

/** Check if pattern `p` is a refutable ADT/struct constructor pattern (directly or inside `(or ...)`). */
export function xanPatIsCtorRefutP(p: unknown, vmap: unknown, smap: unknown): unknown {
  if ((symbolp(p) && (!(p === null)) && vmap.has(p) && (al_at((vmap.get(p) ?? null), 2n) === null))) {
    return true;
  } else if ((pairp(p) && al_eq(head(p), sym("or")))) {
    return xanPatsAnyCtorRefutP(tail(p), vmap, smap);
  } else if ((pairp(p) && symbolp(head(p)) && (vmap.has(head(p)) || smap.has(head(p))))) {
    return true;
  } else {
    return null;
  }
}

/** True iff any pattern in `ps` is a refutable ADT/struct constructor pattern. */
export function xanPatsAnyCtorRefutP(ps: unknown, vmap: unknown, smap: unknown): unknown {
  if ((!pairp(ps))) {
    return null;
  } else if (al_truthy(xanPatIsCtorRefutP(head(ps), vmap, smap))) {
    return true;
  } else {
    return xanPatsAnyCtorRefutP(tail(ps), vmap, smap);
  }
}

/** Pre-scan nested constructor sub-patterns inside `pat`, threading `marks` left-to-right across `(or ...)` alternatives. */
export function xanPrescanNestedPat(pat: unknown, vmap: unknown, smap: unknown, marks: unknown): unknown {
  if ((pairp(pat) && symbolp(head(pat)) && (vmap.has(head(pat)) || smap.has(head(pat))))) {
    return xanPrescanCtorArgs(al_str(head(pat)), tail(pat), 0n, vmap, smap, marks);
  } else {
    return cons(true, marks);
  }
}

/** Pre-scan one constructor argument at key `k = "ctor:idx"`, walking nested `(or ...)` alternatives sequentially. */
export function xanPrescanCtorArg(k: unknown, a: unknown, vmap: unknown, smap: unknown, marks: unknown): unknown {
  if ((pairp(a) && al_eq(head(a), sym("or")))) {
    return xanPrescanArgOr(k, tail(a), vmap, smap, marks);
  } else if ((marks.has(k) && al_truthy(xanPatWildLikeP(a, vmap)))) {
    return cons(
      null,
      "Nested catch-all sub-pattern on an unvalidated ADT/struct payload is unmodeled; match every constructor explicitly"
    );
  } else {
    return xanLetOk(
      (m1(xanPrescanNestedPat(a, vmap, smap, marks)))(),
      cons(true, (al_truthy(xanPatIsCtorRefutP(a, vmap, smap)) ? mapPut(m1, k, true) : m1))
    );
  }
}

/** Walk alternatives of a nested `(or ...)` inside a constructor argument, updating `marks` after each alternative. */
export function xanPrescanArgOr(k: unknown, alts: unknown, vmap: unknown, smap: unknown, marks: unknown): unknown {
  if ((!pairp(alts))) {
    return cons(true, marks);
  } else {
    return xanLetOk(
      (m1(xanPrescanCtorArg(k, head(alts), vmap, smap, marks)))(),
      xanPrescanArgOr(k, tail(alts), vmap, smap, m1)
    );
  }
}

/** Walk constructor sub-patterns `args` from left to right, rejecting marked catch-alls and updating `marks`. */
export function xanPrescanCtorArgs(cname: unknown, args: unknown, idx: unknown, vmap: unknown, smap: unknown, marks: unknown): unknown {
  if ((!pairp(args))) {
    return cons(true, marks);
  } else {
    const k = (cname + (":" + al_str(idx)));
    return xanLetOk(
      (m1(xanPrescanCtorArg(k, head(args), vmap, smap, marks)))(),
      xanPrescanCtorArgs(cname, tail(args), al_wrap((idx + 1n)), vmap, smap, m1)
    );
  }
}

/** Pre-scan one top-level clause pattern, threading `marks` sequentially across top-level `(or ...)` alternatives. */
export function xanPrescanTopPat(pat: unknown, sk: unknown, utdAdtP: unknown, vmap: unknown, smap: unknown, marks: unknown): unknown {
  if ((pairp(pat) && al_eq(head(pat), sym("or")))) {
    return xanPrescanTopOr(tail(pat), sk, utdAdtP, vmap, smap, marks);
  } else if ((al_truthy(utdAdtP) && al_truthy(xanPatWildLikeP(pat, vmap)))) {
    return cons(
      null,
      ("Catch-all match arm on an unvalidated ADT/struct value (payload, element or generic field) is unmodeled; match every constructor explicitly: " + al_str(sk))
    );
  } else if (((al_len(marks) > 0n) && al_truthy(xanPatWildLikeP(pat, vmap)))) {
    return cons(
      null,
      "Catch-all match arm after a nested ADT/struct payload pattern is unmodeled (forged payload fallthrough); match every constructor explicitly"
    );
  } else {
    return xanPrescanNestedPat(pat, vmap, smap, marks);
  }
}

/** Walk top-level `(or ...)` alternatives sequentially so later catch-alls after refutable patterns fail closed. */
export function xanPrescanTopOr(alts: unknown, sk: unknown, utdAdtP: unknown, vmap: unknown, smap: unknown, marks: unknown): unknown {
  if ((!pairp(alts))) {
    return cons(true, marks);
  } else {
    return xanLetOk(
      (m1(xanPrescanTopPat(head(alts), sk, utdAdtP, vmap, smap, marks)))(),
      xanPrescanTopOr(tail(alts), sk, utdAdtP, vmap, smap, m1)
    );
  }
}

/**
 * Pre-scan ALL clauses of a match before state-reduction short-circuiting so V-05 rejects:
 * (1) any catch-all arm on an unvalidated ADT/struct scrutinee (even trailing after exhaustive constructors), and
 * (2) any catch-all arm (outer, nested, or later inside an `(or ...)`) following a refutable nested ADT/struct pattern.
 */
export function xanVcPrescanMatchUtd(cls: unknown, sk: unknown, utdAdtP: unknown, vmap: unknown, smap: unknown, marks: unknown): unknown {
  if ((cls === null)) {
    return cons(true, null);
  } else {
    const sr = xanSplitMatchClause(head(cls));
    if ((al_at(sr, 0n) === null)) {
      return cons(null, "Malformed match clause");
    } else {
      return xanLetOk(
        (marks2(xanPrescanTopPat(al_at(sr, 1n), sk, utdAdtP, vmap, smap, marks)))(),
        xanVcPrescanMatchUtd(tail(cls), sk, utdAdtP, vmap, smap, marks2)
      );
    }
  }
}

/** Match arm dispatcher across all clauses (pre-scans all arms for V-05 soundness, then expands ADT scrutinee!) */
export function xanVcEvalMatchClauses(cls: unknown, sv: unknown, sk: unknown, env: unknown, sts: unknown, covAdts: unknown, genv: unknown, expK: unknown, accBrs: unknown): unknown {
  const bk = xanStripUtd(sk);
  const utdAdtP = (
    al_truthy(xanUtdP(sk))
      ? (pairp(bk) && (al_eq(head(bk), sym("data")) || al_eq(head(bk), sym("struct"))))
      : null
  );
  const isAdt = (pairp(bk) && al_eq(head(bk), sym("data")));
  return xanLetOk(
    (_chk(xanVcPrescanMatchUtd(cls, bk, utdAdtP, xanGeVmap(genv), xanGeSmap(genv), new Map())))(
      ests(
        (
          (al_truthy(isAdt) &&
            (!(al_truthy(xanEvCtorTermP(sv, head(sts))) && al_truthy(xanEvPatsFlatP(cls, xanGeVmap(genv))))))
            ? xanStEventList(sts, xanEvMatchKind(cls, xanGeVmap(genv), head(sts)), [sv], null)
            : cons(true, sts)
        )
      )
    ),
    xanLetOk(
      (er((al_truthy(isAdt) ? xanVcExpandAdtSts(sv, bk, ests, genv, null) : cons(true, ests))))(),
      xanVcEvalMatchClausesLoop(cls, sv, sk, env, er, covAdts, genv, expK, accBrs)
    )
  );
}

/** Record or justify one trap event on every state of a list. */
export function xanStEventList(sts: unknown, kind: unknown, tids: unknown, acc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, reverse(acc));
  } else {
    return xanLetOk(
      (s1(xanStEvent(head(sts), kind, tids)))(),
      xanStEventList(tail(sts), kind, tids, cons(s1, acc))
    );
  }
}

/**
 * Canonical arity-check shape of a match pattern: binders become `_` (they never trap), constructor heads and
 * literals stay, so matches differing only in binder names share one trap-event kind.
 */
export function xanEvPatShape(pat: unknown, vmap: unknown): unknown {
  if (al_truthy(xanNameSymP(pat))) {
    if ((vmap.has(pat) && (al_at((vmap.get(pat) ?? null), 2n) === null))) {
      return pat;
    } else {
      return sym("_");
    }
  } else if ((pairp(pat) && al_truthy(xanProperListP(pat)) && (!(al_eq(head(pat), sym("quote")))))) {
    return cons(
      head(pat),
      xanListMap(
        ((p) => {
          return xanEvPatShape(p, vmap);
        }),
        tail(pat)
      )
    );
  } else {
    return pat;
  }
}

/** Is term sv an ADT constructor application built on this path (a freshly constructed, well-formed value)? */
export function xanEvCtorTermP(sv: unknown, st: unknown): unknown {
  const d = ((al_at(st, 1n)).get(sv) ?? null);
  return (
    al_bool((!(d === null))) &&
    (
      al_eq(al_at(d, 0n), sym("app")) &&
      (pairp(al_at(d, 1n)) && al_eq(head(al_at(d, 1n)), sym("ctor")))
    )
  );
}

/**
 * Is a canonical pattern shape flat: a top-level constructor (or `_`) whose arguments are only `_` or literals, so
 * matching it checks just the scrutinee's own tag/arity and never inspects a payload?
 */
export function xanEvPatFlatP(sh: unknown, top: unknown): unknown {
  if (al_eq(sh, sym("_"))) {
    return true;
  } else if (((sh === null) || al_eq(sh, true) || numberp(sh) || stringp(sh))) {
    return true;
  } else if (symbolp(sh)) {
    return top;
  } else if ((al_truthy(top) && pairp(sh) && al_eq(head(sh), sym("or")))) {
    return xanListAllP(
      ((x) => {
        return xanEvPatFlatP(x, true);
      }),
      tail(sh)
    );
  } else if ((al_truthy(top) && pairp(sh) && symbolp(head(sh)) && (!(al_eq(head(sh), sym("quote")))))) {
    return xanListAllP(
      ((x) => {
        return xanEvPatFlatP(x, null);
      }),
      tail(sh)
    );
  } else {
    return null;
  }
}

/** Are all clause patterns flat (see xan-ev-pat-flat-p)? */
export function xanEvPatsFlatP(cls: unknown, vmap: unknown): unknown {
  return xanListAllP(
    ((cl) => {
      return xanEvPatFlatP(xanEvPatShape(al_at(xanSplitMatchClause(cl), 1n), vmap), true);
    }),
    cls
  );
}

/**
 * Trap-event kind of an ADT match: the clause pattern shapes; a `:when` guard decides which later arm runs its checks,
 * so a guarded match gets a site-unique kind that no other evaluation can justify (fail closed).
 */
export function xanEvMatchKind(cls: unknown, vmap: unknown, st: unknown): unknown {
  if (al_truthy(xanListAnyP(
    ((cl) => {
      return al_at(xanSplitMatchClause(cl), 2n);
    }),
    cls
  ))) {
    return cons(sym("match-guarded"), al_at(st, 0n));
  } else {
    return cons(
      sym("match"),
      formatSexp(
        xanListMap(
          ((cl) => {
            return xanEvPatShape(al_at(xanSplitMatchClause(cl), 1n), vmap);
          }),
          cls
        )
      )
    );
  }
}

/**
 * Retype a matched-ADT branch returning a known constructor `vn` from `(data D s1..sn)` to `exp-k = (data D t1..tn)`
 * when `vn`'s instantiated field kinds are identical under both parameter lists (e.g. `(Err e)` / `(None)` short-circuit).
 */
export function xanVcRetypeCtorBrs(brs: unknown, expK: unknown, genv: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return reverse(acc);
  } else {
    const b = head(brs);
    const rid = al_at(b, 0n);
    const rk = al_at(b, 1n);
    const st = al_at(b, 2n);
    const bk = xanStripUtd(rk);
    const ek = xanStripUtd(expK);
    const b2 = (
      (pairp(bk) &&
        al_eq(head(bk), sym("data")) &&
        pairp(ek) &&
        al_eq(head(ek), sym("data")) &&
        al_eq(head(tail(bk)), head(tail(ek))) &&
        (!(al_equal(bk, ek))))
        ? (() => {
          const ci = xanVcFindBoundCtor(rid, st);
          if ((ci === null)) {
            return b;
          } else {
            const vn = head(ci);
            const drec = (xanGeDmap(genv).get(head(tail(bk))) ?? null);
            const vrec = ((drec === null) ? null : assoc(vn, al_at(drec, 1n)));
            if ((vrec === null)) {
              return b;
            } else {
              const fspecs = tail(vrec);
              const tpB = xanBindTparams(al_at(drec, 0n), tail(tail(bk)), new Map());
              const tpE = xanBindTparams(al_at(drec, 0n), tail(tail(ek)), new Map());
              const fkb = xanVcFieldKinds(fspecs, xanGeSmap(genv), xanGeDmap(genv), tpB, null);
              const fke = xanVcFieldKinds(fspecs, xanGeSmap(genv), xanGeDmap(genv), tpE, null);
              if ((al_truthy(head(fkb)) &&
                al_truthy(head(fke)) &&
                al_equal(tail(fkb), tail(fke)) &&
                al_equal(xanT12FieldRefs(fspecs, tpB, null), xanT12FieldRefs(fspecs, tpE, null)))) {
                return [rid, (al_truthy(xanUtdP(rk)) ? xanUtdKind(ek) : ek), st];
              } else {
                return b;
              }
            }
          }
        })()
        : b
    );
    return xanVcRetypeCtorBrs(tail(brs), expK, genv, cons(b2, acc));
  }
}

/** Walk match clauses, evaluating :when guards and bodies on matched states and failing on reachable fallthrough. */
export function xanVcEvalMatchClausesLoop(cls: unknown, sv: unknown, sk: unknown, env: unknown, sts: unknown, covAdts: unknown, genv: unknown, expK: unknown, accBrs: unknown): unknown {
  if ((sts === null)) {
    return cons(true, reverse(accBrs));
  } else if ((cls === null)) {
    return cons(null, "Match error: reachable non-exhaustive fallthrough in verified function");
  } else {
    const sr = xanSplitMatchClause(head(cls));
    if ((al_at(sr, 0n) === null)) {
      return cons(null, "Malformed match clause");
    } else {
      const pat = al_at(sr, 1n);
      const hasg = al_at(sr, 2n);
      const guard = al_at(sr, 3n);
      const body = al_at(sr, 4n);
      return xanLetOk(
        (mr(xanVcMatchArmSts(pat, sv, sk, env, sts, genv, true, al_bool((!al_truthy(xanUtdP(sk)))), null, null)))(),
        (() => {
          const mEsts = al_at(mr, 0n);
          const fSts = al_at(mr, 1n);
          return xanLetOk(
            (gr(xanT18aGuardEsts(hasg, guard, mEsts, env, genv)))(),
            (() => {
              const runEsts = head(gr);
              const gfailSts = tail(gr);
              return xanLetOk(
                (br0(xanVcEvalOverEsts(body, runEsts, genv, expK, null)))(),
                (() => {
                  const br = ((expK === null) ? br0 : xanVcRetypeCtorBrs(br0, expK, genv, null));
                  const nextSts = xanAppendFast(fSts, gfailSts);
                  const cv = (al_truthy(hasg) ? null : xanPatTopCtorCovered(pat, xanGeVmap(genv)));
                  const ncov = ((cv === null) ? covAdts : mapPut(covAdts, cv, true));
                  return xanVcEvalMatchClausesLoop(tail(cls), sv, sk, env, nextSts, ncov, genv, expK, xanRevAppend(br, accBrs));
                })()
              );
            })()
          );
        })()
      );
    }
  }
}

/** Match a single clause's top-level pattern against every currently surviving fallthrough state. */
export function xanVcMatchArmSts(pat: unknown, sv: unknown, sk: unknown, env: unknown, sts: unknown, genv: unknown, isTop: unknown, trustInv: unknown, macc: unknown, facc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, [reverse(macc), reverse(facc)]);
  } else {
    return xanLetOk(
      (r(xanVcMatchPat(pat, sv, sk, env, head(sts), genv, null, isTop, trustInv)))(),
      xanVcMatchArmSts(pat, sv, sk, env, tail(sts), genv, isTop, trustInv, xanRevAppend(al_at(r, 0n), macc), xanRevAppend(al_at(r, 1n), facc))
    );
  }
}

/** Split pattern-matched (env . state) pairs across a :when guard into guard-true and guard-false paths. */
export function xanVcEvalGuardEsts(guard: unknown, ests: unknown, genv: unknown, tacc: unknown, facc: unknown): unknown {
  if ((ests === null)) {
    return cons(true, cons(reverse(tacc), reverse(facc)));
  } else {
    const es = head(ests);
    const env1 = head(es);
    const st1 = tail(es);
    return xanLetOk(
      (r(xanVcEvalCond(guard, env1, st1, genv)))(),
      xanVcEvalGuardEsts(guard, tail(ests), genv, xanRevAppend(xanVcTagEnv(env1, head(r), null), tacc), xanRevAppend(tail(r), facc))
    );
  }
}

/** Termination & Decreases Measure Verification on Self-Recursive Calls */
export function xanVcEvalMeasureExpr(mexpr: unknown, env: unknown, st: unknown, genv: unknown): unknown {
  return xanLetOk(
    (er(xanVcEval(mexpr, env, st, genv, null)))(),
    (
      (!(xanProperListLen(er) === 1n))
        ? cons(null, "decreases measure must be deterministic (single branch)")
        : (() => {
          const b = head(er);
          const id = al_at(b, 0n);
          const k = al_at(b, 1n);
          const s1 = al_at(b, 2n);
          if (al_truthy(xanIntKP(k))) {
            return cons(true, cons(id, s1));
          } else if ((al_eq(k, sym("i64vec")) ||
            al_eq(k, sym("i32vec")) ||
            al_eq(k, sym("u8vec")) ||
            al_eq(k, sym("f32vec")) ||
            al_truthy(xanListKindP(k)))) {
            const lr = xanStVlen(s1, id);
            return cons(true, cons(head(lr), tail(lr)));
          } else if ((pairp(k) && al_eq(head(k), sym("data")))) {
            const sr = xanStSizeof(s1, id);
            return cons(true, cons(head(sr), tail(sr)));
          } else {
            return cons(null, ("Unsupported decreases measure type: " + al_str(k)));
          }
        })()
    )
  );
}

