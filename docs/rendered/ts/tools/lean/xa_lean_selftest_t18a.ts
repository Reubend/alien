// [Alien pure view (ts) | 12 fns, 0 structs | 4 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_eq = (a: any, b: any): any => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * The positive program: the contract's worked examples plus BigInt-versus-i64, lazy and trapping defaults, a
 * closed record pattern that skips a required key, a default visible to its guard and the binding forms.
 */
// local
function xalStT18aSrc(): string {
  return ("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n" + "(def route ((q Req)) -> i64 (match q\n" + "  ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n" + "  ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n" + "(def describe (v) (match v (nil 0) ((: n i64) n) ((: s str) (len s)) ((record (:path p) &open) (len p))))\n" + "(def f (v) (match v ((record (:a x)) x) (_ 'no)))\n" + "(def g (v) (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n" + "(def h (a b) (if-some ((x a) (y (+ x b))) (list x y) 'none))\n" + "(def w (a) (when-some (x a) (+ x 1)))\n" + "(def wm (v) (when-match (: s str) v (len s)))\n" + "(def k (v) (match v ((: n i64) 1) ((: b int) 2)))\n" + "(def lazy (v) (match v ((record (:a :opt x (sym 5)) &open) x) (_ 'later)))\n" + "(type R2 (record (:a i64) (:b i64)))\n" + "(def cr ((r R2)) -> i64 (match r ((record (:a x)) 1) ((record (:a x) (:b y)) 2)))\n" + "(def gd (v) (match v ((record (:t :opt x 5) &open) :when (> x 3) x) (_ 0)))\n" + "(data Sh (Circle (r i64)) (Sq (s i64)))\n" + "(def sh (v) (match v ((: c Sh) 1) ((: o (? (or str sym))) 2)))\n" + "(data Opt (None) (Some (v i64)))\n" + "(def u (o) (match o ((Some x) x) (nil 0) ((None) 1)))\n" + "(def u5 (o) (match o ((Some x) x) (nil 0)))\n");
}

/** Lean map literal over `(key . value-text)` entries. */
// local
function xalStT18aM(kvs: unknown): string {
  return ("(AVal.map [" + xalJoin(
    xalListMap(
      ((kv) => {
        return ("(AVal.sym \"" + head(kv) + "\", " + tail(kv) + ")");
      }),
      kvs
    ),
    ", "
  ) + "])");
}

/** Lean string value text. */
// local
function xalStT18aS(x: string): string {
  return ("(AVal.str (" + xalLeanBytes(x) + "))");
}

/** Positive theorems, each closed by `rfl` (the model evaluates the arms; no unmodelled marker is reached). */
// local
function xalStT18aPosThms(): string {
  const get = cons(":method", xalStT18aS("GET"));
  return xalJoin(
    [
      ("theorem t18a_route1 : route " + xalStT18aM([get, cons(":path", xalStT18aS("/ab"))]) + " = AVal.int 5003 := by rfl"),
      ("theorem t18a_route2 : route " + xalStT18aM([get, cons(":path", xalStT18aS("/ab")), cons(":timeout", "AVal.int 7")]) + " = AVal.int 10 := by rfl"),
      ("theorem t18a_route3 : route " + xalStT18aM([cons(":method", xalStT18aS("POST")), cons(":path", xalStT18aS("/"))]) + " = AVal.int 4 := by rfl"),
      "theorem t18a_desc_nil : describe AVal.nil = AVal.int 0 := by rfl",
      "theorem t18a_desc_int : describe (AVal.int 7) = AVal.int 7 := by rfl",
      ("theorem t18a_desc_str : describe " + xalStT18aS("abc") + " = AVal.int 3 := by rfl"),
      ("theorem t18a_desc_rec : describe " + xalStT18aM([cons(":path", xalStT18aS("xy")), cons(":z", "AVal.int 1")]) + " = AVal.int 2 := by rfl"),
      "theorem t18a_desc_sym : describe (AVal.sym \"q\") = AVal.err \"Match failure\" := by rfl",
      "theorem t18a_desc_big : describe (AVal.int 4611686018427387904) = AVal.err \"Match failure\" := by rfl",
      "theorem t18a_desc_fix_edge : describe (AVal.int 1152921504606846975) = AVal.int 1152921504606846975 := by rfl",
      ("theorem t18a_f1 : f " + xalStT18aM([cons(":a", "AVal.int 1")]) + " = AVal.int 1 := by rfl"),
      ("theorem t18a_f_closed : f " + xalStT18aM([cons(":a", "AVal.int 1"), cons(":b", "AVal.int 2")]) + " = AVal.sym \"no\" := by rfl"),
      ("theorem t18a_f_nil : f " + xalStT18aM([cons(":a", "AVal.nil")]) + " = AVal.nil := by rfl"),
      "theorem t18a_f_empty : f (AVal.map []) = AVal.sym \"no\" := by rfl",
      ("theorem t18a_g1 : g " + xalStT18aM([cons(":a", "AVal.int 4"), cons(":q", "AVal.int 0")]) + " = AVal.int 8 := by rfl"),
      ("theorem t18a_g2 : g " + xalStT18aM([cons(":a", xalStT18aS("s"))]) + " = AVal.int (-1) := by rfl"),
      "theorem t18a_h1 : h (AVal.int 1) (AVal.int 2) = aList [AVal.int 1, AVal.int 3] := by rfl",
      "theorem t18a_h2 : h AVal.nil (AVal.int 2) = AVal.sym \"none\" := by rfl",
      "theorem t18a_w : w (AVal.int 1) = AVal.int 2 ∧ w AVal.nil = AVal.nil := by constructor <;> rfl",
      ("theorem t18a_wm : wm " + xalStT18aS("ab") + " = AVal.int 2 ∧ wm (AVal.int 1) = AVal.nil := by constructor <;> rfl"),
      "theorem t18a_k_big : k (AVal.int 1152921504606846976) = AVal.int 2 := by rfl",
      "theorem t18a_k_fix : k (AVal.int (-1152921504606846976)) = AVal.int 1 := by rfl",
      ("theorem t18a_lazy_present : lazy " + xalStT18aM([cons(":a", "AVal.int 3")]) + " = AVal.int 3 := by rfl"),
      "theorem t18a_trap_absent : lazy (AVal.map []) = AVal.err \"type\" := by rfl",
      ("theorem t18a_cr : cr " + xalStT18aM([cons(":a", "AVal.int 1"), cons(":b", "AVal.int 2")]) + " = AVal.int 2 := by rfl"),
      "theorem t18a_gd_dflt : gd (AVal.map []) = AVal.int 5 := by rfl",
      ("theorem t18a_gd_guard : gd " + xalStT18aM([cons(":t", "AVal.int 1")]) + " = AVal.int 0 := by rfl"),
      "theorem t18a_u : u AVal.nil = AVal.int 0 ∧ u (AVal.vec [AVal.err \"__data_3:opt:some\", AVal.int 3]) = AVal.int 3 ∧ u (AVal.vec [AVal.err \"__data_3:opt:none\"]) = AVal.int 1 := by refine ⟨?_, ?_, ?_⟩ <;> rfl",
      "theorem t18a_u5 : u5 (AVal.vec [AVal.err \"__data_3:opt:none\"]) = AVal.err \"Match failure\" := by rfl",
      ("theorem t18a_sh : sh " + xalStT18aS("x") + " = AVal.int 2 ∧ sh AVal.nil = AVal.int 2 ∧ sh (AVal.int 1) = AVal.err \"Match failure\" := by refine ⟨?_, ?_, ?_⟩ <;> rfl")
    ],
    "\n"
  );
}

/** Number of positive theorems in xal-st-t18a-pos-thms. */
// local
function xalStT18aPosCount(): bigint {
  return 30n;
}

/**
 * Kernel negatives: each false claim, appended alone to the extracted program, must be refuted (`simp` reduces it
 * to an unsolved `False`).
 */
// local
function xalStT18aNegThms(): unknown {
  return [
    "theorem t18a_neg_fix61 : k (AVal.int 1152921504606846976) = AVal.int 1 := by simp [k]",
    "theorem t18a_neg_desc : describe (AVal.int 1152921504606846976) = AVal.int 1152921504606846976 := by simp [describe]",
    "theorem t18a_neg_trap : lazy (AVal.map []) = AVal.sym \"later\" := by simp [lazy]",
    ("theorem t18a_neg_lazy : lazy " + xalStT18aM([cons(":a", "AVal.int 3")]) + " = AVal.err \"type\" := by simp [lazy]"),
    ("theorem t18a_neg_closed : cr " + xalStT18aM([cons(":a", "AVal.int 1"), cons(":b", "AVal.int 2")]) + " = AVal.int 1 := by simp [cr]"),
    ("theorem t18a_neg_f : f " + xalStT18aM([cons(":a", "AVal.int 1"), cons(":b", "AVal.int 2")]) + " = AVal.int 1 := by simp [f]"),
    "theorem t18a_neg_fall : describe (AVal.sym \"q\") = AVal.nil := by simp [describe]",
    "theorem t18a_neg_adt_fall : u5 (AVal.vec [AVal.err \"__data_3:opt:none\"]) = AVal.nil := by simp [u5]"
  ];
}

/** Programs that must be rejected at extraction, each for its own reason: `(source . message-substring)`. */
// local
function xalStT18aExtractNegs(): unknown {
  return [
    cons("(def f (v) (match v ((: g fn) 1) (_ 0)))", "Unmodelled type pattern fn"),
    cons("(def f (v) (match v ((: g slice) 1) (_ 0)))", "Unmodelled type pattern slice"),
    cons("(def f (v) (match v ((: g pid) 1) (_ 0)))", "Unmodelled type pattern pid"),
    cons("(def f (v) (match v ((: g future) 1) (_ 0)))", "Unmodelled type pattern future"),
    cons("(def f (v) (match v ((: g (fn (i64) i64)) 1) (_ 0)))", "Unmodelled type pattern (fn"),
    cons(
      "(def (f a) ((v a)) -> i64 (match v ((: x a) 1) (_ 0)))",
      "Match error: type pattern cannot test a"
    ),
    cons(
      "(def f (v) (match v ((: x NoSuchType) 1) (_ 0)))",
      "Match error: type pattern cannot test nosuchtype"
    ),
    cons(
      "(type P (i64 p (> p 0))) (def f (v) (match v ((: x P) 1) (_ 0)))",
      "Unmodelled type pattern p"
    ),
    cons(
      "(type R (record (:a i64))) (def f (v) (match v ((: x R) 1) (_ 0)))",
      "Unmodelled type pattern r"
    ),
    cons(
      "(def f (v) (match v ((record (a x)) 1) (_ 0)))",
      "Match error: record pattern key must be a keyword symbol, got a"
    ),
    cons(
      "(def f (v) (match v ((record (:a x) (:a y)) 1) (_ 0)))",
      "Match error: duplicate record pattern key :a"
    ),
    cons(
      "(def f (v) (match v ((record (:a x y z q)) 1) (_ 0)))",
      "Match error: malformed record field pattern (:a x y z q)"
    ),
    cons(
      "(def f (v) (match v ((record (:a :opt (cons x y) 1)) 1) (_ 0)))",
      "needs a binder or _ (a refutable pattern cannot follow a default)"
    ),
    cons(
      "(def f (v) (match v ((record (:t)) 1) (_ 0)))",
      "Match error: record pattern pun (:t) cannot bind t; write (:t name)"
    ),
    cons(
      "(def f (v) (match v ((or (record (:a :opt x 1)) (record (:b x))) 1) (_ 0)))",
      "defaults are not allowed inside an or pattern"
    ),
    cons(
      "(def f (v) (match v ((record &open (:a x)) 1) (_ 0)))",
      "Match error: &open must end a record pattern"
    ),
    cons(
      "(def f (v) (match v ((: x) 1) (_ 0)))",
      "Match error: type pattern expects (: pattern type), got (: x)"
    ),
    cons(
      "(def f (a) (if-some (1 a) 1 0))",
      "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols"
    ),
    cons("(def f (a) (if-some (x a) 1 0 2))", "if-some: expected at most 1 else expression"),
    cons("(def f (a) (if-match x a))", "if-match: expected (if-match pattern expr then [else])"),
    cons("(def f (a) (when-match x))", "when-match: expected (when-match pattern expr body ...)"),
    cons("(def f (m) (match m ((record (:a x) (:b :opt y x)) 1) (_ 0)))", "a default names x"),
    cons("(def f (a) (let ((__xt18a_g0_0 a)) 1))", "Reserved extractor name")
  ];
}

/** Every extraction negative is rejected with its expected message; returns `(cons ok count-or-detail)`. */
// local
function xalStT18aRejects(cases: unknown, n: bigint): unknown {
  if ((cases === null)) {
    return cons(true, n);
  } else {
    const pr = xalParseLisp(head(head(cases)));
    if ((head(pr) === null)) {
      return cons(null, ("unparsable negative: " + head(head(cases))));
    } else {
      const [ok, msg, _dc, _lc] = xalTranslateProgram(tail(pr), "T18aReject");
      if (al_truthy(ok)) {
        return cons(null, ("accepted: " + head(head(cases))));
      } else if ((!(al_truthy(xalStrContainsP(msg, tail(head(cases))))))) {
        return cons(null, ("wrong reason (" + msg + ") for: " + head(head(cases))));
      } else {
        return xalStT18aRejects(tail(cases), al_wrap((n + 1n)));
      }
    }
  }
}

/** Write each kernel negative as its own Lean file; returns `(cons jobs keys)`. */
// local
/** @caps !fs */
function xalStT18aWriteNegs(negs: unknown, code: string, tmpDir: string, i: bigint, jobs: unknown, keys: unknown): unknown {
  if ((negs === null)) {
    return cons(reverse(jobs), reverse(keys));
  } else {
    const key = ("t18a_neg_" + al_str(i));
    const p = (tmpDir + "/" + key + ".lean");
    writeFile(p, xalStT15Insert(code, "T18aTest", head(negs)));
    return xalStT18aWriteNegs(tail(negs), code, tmpDir, al_wrap((i + 1n)), cons([key, p], jobs), cons(cons(key, p), keys));
  }
}

/** Prepares the Wave-T18A suite: extraction-time rejections, the positive file and one file per kernel negative. */
/** @caps !fs */
export function xalStPrepT18a(leanBin: unknown, tmpDir: unknown, usePre: unknown): unknown {
  const rj = xalStT18aRejects(xalStT18aExtractNegs(), 0n);
  const pres = xalParseLisp(xalStT18aSrc());
  if ((head(rj) === null)) {
    return [sym("done"), null, tail(rj)];
  } else if ((head(pres) === null)) {
    return [sym("done"), null, tail(pres)];
  } else if ((leanBin === null)) {
    return [sym("skip")];
  } else {
    const [ok, code, dcnt, _lcnt] = xalTranslateProgramOpts(tail(pres), "T18aTest", usePre);
    if ((ok === null)) {
      return [sym("done"), null, ("T18A positive suite failed to extract: " + code)];
    } else {
      const p = (tmpDir + "/t18a_patterns.lean");
      const full = xalStT15Insert(code, "T18aTest", xalStT18aPosThms());
      const hasModel = (
        al_truthy(xalStrContainsP(code, "aIsFix61 __xal_m"))
          ? (
            al_truthy(xalStrContainsP(code, "aMapHasB __xal_m (AVal.sym \":timeout\")"))
              ? (
                al_truthy(xalStrContainsP(code, "if aIsErr __xal_t18d0 then __xal_t18d0 else"))
                  ? (
                    al_truthy(xalStrContainsP(code, "(AVal.err \"Match failure\")"))
                      ? xalStrContainsP(code, "aMapLenN __xal_m =")
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
      const noSorrySrc = al_bool((!(al_truthy(xalStrContainsP(full, "sorry")))));
      const nr = (() => {
        writeFile(p, full);
        return xalStT18aWriteNegs(xalStT18aNegThms(), code, tmpDir, 0n, null, null);
      })();
      return [
        sym("run"),
        cons(["t18a_patterns", p], head(nr)),
        [p, dcnt, tail(rj), noSorrySrc, hasModel, tail(nr)]
      ];
    }
  }
}

/** True when every kernel negative was refuted: non-zero exit with `simp` reducing the false claim to `False`. */
// local
/** @caps !exec */
function xalStT18aRefutedP(leanBin: unknown, tmpDir: unknown, resMap: unknown, keys: unknown, usePre: unknown): unknown {
  if ((keys === null)) {
    return true;
  } else {
    const ex = xalStGetLeanRes(leanBin, tmpDir, resMap, head(head(keys)), tail(head(keys)), usePre);
    const both = (nth(1n, ex) + "\n" + nth(2n, ex));
    return (
      (!(nth(0n, ex) === 0n))
        ? (
          al_truthy(xalStrContainsP(both, "unsolved goals"))
            ? (
              al_truthy(xalStrContainsP(both, "⊢ False"))
                ? (
                  (!(al_truthy(xalStrContainsP(both, "sorry"))))
                    ? xalStT18aRefutedP(leanBin, tmpDir, resMap, tail(keys), usePre)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  }
}

/** Checks the live Lean results for the Wave-T18A suite. */
/** @caps (!io !exec) */
export function xalStFinishT18a(leanBin: unknown, tmpDir: unknown, prep: unknown, resMap: unknown, usePre: unknown): unknown {
  const tag = al_at(prep, 0n);
  if (al_eq(tag, sym("skip"))) {
    return xalStSkip("t18a-patterns-lean4");
  } else if (al_eq(tag, sym("done"))) {
    return xalStReport("t18a-patterns-lean4", al_at(prep, 1n), al_at(prep, 2n));
  } else {
    const st = al_at(prep, 2n);
    const ex = xalStGetLeanRes(leanBin, tmpDir, resMap, "t18a_patterns", al_at(st, 0n), usePre);
    const out = nth(1n, ex);
    const err = nth(2n, ex);
    const noSorryAx = xalStNoSorryAxP(out, err);
    const noWarn = xalStNoWarnP(out, err);
    const kernOk = xalStT18aRefutedP(leanBin, tmpDir, resMap, al_at(st, 5n), usePre);
    const pass = (
      (nth(0n, ex) === 0n)
        ? (
          al_truthy(al_at(st, 3n))
            ? (
              al_truthy(noSorryAx)
                ? (al_truthy(noWarn) ? (al_truthy(al_at(st, 4n)) ? kernOk : null) : null)
                : null
            )
            : null
        )
        : null
    );
    return xalStReport(
      "t18a-patterns-lean4",
      pass,
      (
        al_truthy(pass)
          ? ("exit=0 sorry=0 sorryAx=0 warnings=0 defuns=" + al_str(al_at(st, 1n)) + " positive_theorems=" + al_str(xalStT18aPosCount()) + " kernel_refuted=" + al_str(xalProperListLen(al_at(st, 5n))) + " extract_rejected=" + al_str(al_at(st, 2n)))
          : ("rc=" + al_str(nth(0n, ex)) + " warn_ok=" + (al_truthy(noWarn) ? "t" : "nil") + " has_model=" + (al_truthy(al_at(st, 4n)) ? "t" : "nil") + " kernel_refuted=" + (al_truthy(kernOk) ? "t" : "nil") + " err=" + err + " out=" + out)
      )
    );
  }
}

