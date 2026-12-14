// [Alien pure view (ts) | 6 fns, 0 structs | 2 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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

/** Shared Store prelude: effect-parameterized trait with pure Mem and impure Disk (!fs) impls. */
// local
function xanStT18bStore(): string {
  return ("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))" + " (struct Mem (v i64)) (struct Disk (v i64))" + " (impl (Store Mem) (def store-get ((x Mem) (k str)) -> i64 (if (> (Mem-v x) 0) 1 0)))" + " (impl (Store Disk !fs) (def store-get ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))");
}

/** Shared Source prelude for dyn fail-closed tests. */
// local
function xanStT18bSource(): string {
  return ("(trait (Source s !e) (read-key ((x s) (k str)) -> i64 !e))" + " (struct Mem (v i64)) (struct Disk (v i64))" + " (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 (if (> (Mem-v x) 0) 1 0)))" + " (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))");
}

/** Wave-T18B positives: every program must verify with real VCs and zero vacuous skips. */
// local
function xanStT18bGood(): unknown {
  const st = xanStT18bStore();
  const src = xanStT18bSource();
  return [
    (st + " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (store-get m \"k\"))"),
    (st + " (def (lookup a !e :where (Store a !e)) ((s a) (k str)) -> i64 !e (store-get s k))" + " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (lookup m \"k\"))"),
    (src + " (def pure-ok ((m Mem)) -> i64 (ensures (>= result 0)) (read-key m \"k\"))" + " (def io-shell ((d Disk) (xs (list (dyn (Source !fs))))) -> i64 !fs (progn (read-key d \"k\") (pack-dyn (Source !fs) d) 0))"),
    (st + " (struct (Cached s) (inner s))" + " (impl (s !e :where (Store s !e)) (Store (Cached s) !e)" + "   (def store-get ((x (Cached s)) (k str)) -> i64 !e (+ 1 (store-get (Cached-inner x) k))))" + " (def demo ((c (Cached Mem))) -> i64 (ensures (>= result 1)) (store-get c \"k\"))"),
    ("(trait (Seq s !e) (:type Elem) (seq-head ((xs s)) -> Elem !e))" + " (struct MemSeq (xs (list i64))) (struct DiskSeq (v i64))" + " (impl (Seq MemSeq) (:type Elem i64) (def seq-head ((xs MemSeq)) -> i64 (len (MemSeq-xs xs))))" + " (impl (Seq DiskSeq !fs) (:type Elem i64) (def seq-head ((xs DiskSeq)) -> i64 !fs (progn (read-file \"x\") 0)))" + " (def (first-i64 c !e :where (Seq c !e) (= (Elem c) i64)) ((xs c)) -> i64 !e (seq-head xs))" + " (def demo ((m MemSeq)) -> i64 (ensures (>= result 0)) (first-i64 m))"),
    (st + " (trait (Store2 s !e) :super (Store s !e)" + "   (def store-twice ((x s) (k str)) -> i64 !e (+ (store-get x k) (store-get x k))))" + " (impl (Store2 Mem))" + " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (store-twice m \"k\"))"),
    (st + " (def demo ((m Mem)) -> (i64 (>= result 0)) (store-get m \"k\"))"),
    ("(module st (export Store store-get Mem make-Mem Mem-v Disk make-Disk lookup)" + "   (trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))" + "   (struct Mem (v i64)) (struct Disk (v i64))" + "   (impl (Store Mem) (def store-get ((x Mem) (k str)) -> i64 (if (> (Mem-v x) 0) 1 0)))" + "   (impl (Store Disk !fs) (def store-get ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))" + "   (def (lookup a !e :where (Store a !e)) ((s a) (k str)) -> i64 !e (store-get s k)))" + " (import st)" + " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (lookup m \"k\"))")
  ];
}

/** Wave-T18B negatives: each `(source . expected-substring)` must fail closed with the exact diagnostic. */
// local
function xanStT18bBad(): unknown {
  const st = xanStT18bStore();
  const src = xanStT18bSource();
  return [
    cons(
      (st + " (def bad ((d Disk)) -> i64 (store-get d \"k\"))"),
      "Impure trait instance: store for disk binds !e to !fs; only pure instances are verified"
    ),
    cons(
      (st + " (def (lookup a !e :where (Store a !e)) ((s a) (k str)) -> i64 !e (store-get s k))" + " (def bad ((d Disk)) -> i64 (lookup d \"k\"))"),
      "Impure trait instance: store for disk binds !e to !fs; only pure instances are verified"
    ),
    cons(
      (st + " (struct (Cached s) (inner s))" + " (impl (s !e :where (Store s !e)) (Store (Cached s) !e)" + "   (def store-get ((x (Cached s)) (k str)) -> i64 !e (store-get (Cached-inner x) k)))" + " (def bad ((c (Cached Disk))) -> i64 (store-get c \"k\"))"),
      "Impure trait instance: store for (cached disk) binds !e to !fs; only pure instances are verified"
    ),
    cons(
      (src + " (def bad ((d (dyn Source))) -> i64 0)"),
      "Unmodelled dyn value: (dyn source) has no pack site in the verified program (needed by defun bad)"
    ),
    cons(
      (src + " (def bad ((xs (list (dyn (Source !fs))))) -> i64 0)"),
      "Unmodelled dyn value: (dyn source) has no pack site in the verified program (needed by defun bad)"
    ),
    cons(
      (src + " (def bad ((d Disk)) -> any (pack-dyn (Source !fs) d))"),
      "Unmodelled dyn value: (dyn source) packs disk, whose method read-key is impure"
    ),
    cons(
      (src + " (def bad (m) (pack-dyn (Source !fs) m))"),
      "Unmodelled dyn pack site: cannot determine the concrete type packed at (pack-dyn (source !fs) ...) in defun bad"
    ),
    cons(
      (src + " (type DynSrc (dyn Source)) (def bad ((d DynSrc)) -> i64 0)"),
      "Unmodelled dyn value: (dyn source) has no pack site in the verified program"
    ),
    cons(
      "(trait (Show s) (shw ((x s)) -> i64)) (struct Pt (x i64)) (impl (Show Pt) (def shw ((x Pt)) -> i64 (Pt-x x))) (def bad ((d (dyn Show))) -> i64 0)",
      "Unmodelled dyn value: (dyn show) has no pack site in the verified program (needed by defun bad)"
    ),
    cons(
      (src + " (law bad-dyn (m) (pack-dyn Source m) m)"),
      "Unmodelled dyn pack site: cannot determine the concrete type packed at (pack-dyn source ...) in law bad-dyn"
    ),
    cons(
      ("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))" + " (struct Disk (v i64))" + " (impl (Store Disk !fs) (def store-get ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))" + " (def (pure-only a :where (Store a !pure)) ((s a) (k str)) -> i64 (store-get s k))"),
      "Verification target pure-only has zero checked instances"
    ),
    cons(
      ("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))" + " (struct Disk (v i64))" + " (impl (Store Disk !fs) (def store-get ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))" + " (def (lookup a !e :where (Store a !e)) ((s a) (k str)) -> i64 !e (store-get s k))"),
      "Verification target lookup has zero checked instances"
    ),
    cons(
      ("(trait (D s !e) (def dd ((x s)) -> i64 !e 1))" + " (struct Disk (v i64)) (impl (D Disk !fs))"),
      "Verification target default method dd of trait d has zero checked instances"
    ),
    cons(
      ("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))" + " (struct (Cached s) (inner s))" + " (impl (s !e :where (Store s !e)) (Store (Cached s) !e)" + "   (def store-get ((x (Cached s)) (k str)) -> i64 !e (store-get (Cached-inner x) k)))"),
      "has zero checked instances"
    ),
    cons(
      (src + " (def io-h ((d (dyn (Source !fs)))) -> i64 !fs 0) (def pure-bad ((d (dyn (Source !fs)))) -> i64 (io-h d))"),
      "Unmodelled dyn value: (dyn source) has no pack site in the verified program (needed by defun pure-bad)"
    ),
    cons(
      (st + " (def io-h ((d Disk)) -> i64 !fs (store-get d \"k\")) (def pure-bad ((d Disk)) -> i64 (io-h d))"),
      "Impure trait instance: store for disk binds !e to !fs; only pure instances are verified"
    ),
    cons(
      ("(trait (Log s !e) (emit ((x s)) -> i64 (!io !e)))" + " (struct Mem (v i64))" + " (impl (Log Mem) (def emit ((x Mem)) -> i64 !io (progn (print (Mem-v x)) 1)))" + " (def bad ((m Mem)) -> i64 (emit m))"),
      "Impure trait instance: log for mem binds !e to !io; only pure instances are verified"
    ),
    cons(
      ("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))" + " (struct Bad (v i64))" + " (def io-helper ((n i64)) -> i64 !io (print n) n)" + " (impl (Store Bad) (def store-get ((x Bad) (k str)) -> i64 (io-helper (Bad-v x))))" + " (def demo ((b Bad)) -> i64 (store-get b \"k\"))"),
      "io-helper"
    ),
    cons(
      ("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))" + " (struct Bad (v i64))" + " (impl (Store Bad) (def store-get ((x Bad) (k str)) -> i64 (progn (print (Bad-v x)) 1)))" + " (def demo ((b Bad)) -> i64 (store-get b \"k\"))"),
      "print"
    ),
    cons(
      "(trait (Bad s !io) (m ((x s)) -> i64 !io))",
      "Trait error: invalid effect parameter !io in the header of trait bad"
    ),
    cons(
      "(trait (Bad s (!e Show)) (m ((x s)) -> i64 !e))",
      "Trait error: effect parameter !e of trait bad cannot carry trait constraints"
    ),
    cons(
      "(trait (Bad s !e) (m ((x s)) -> i64 !z))",
      "Trait error: undeclared effect variable !z in method m of trait bad"
    ),
    cons(
      "(trait (Plain s) (m ((x s)) -> i64 !z))",
      "Trait error: undeclared effect variable !z in method m of trait plain"
    ),
    cons(
      "(trait (Unused s !e) (m ((x s)) -> i64))",
      "Trait error: effect parameter !e of trait unused is not used by any method"
    ),
    cons(
      "(trait (Store s !e) (m ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Store Mem !e) (def m ((x Mem)) -> i64 !e 1))",
      "Impl error: concrete impl of trait store for mem cannot use effect variable !e"
    ),
    cons(
      "(trait (Store s !e) (m ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Store Mem) (def m ((x Mem)) -> i64 !io 1))",
      "Impl error: method m of trait store for mem declares effects that differ from the trait"
    ),
    cons(
      "(trait (Store s !e) (m ((x s)) -> i64 !e)) (struct (Wrap s) (x s)) (impl (s !e) (Store (Wrap s) !e) (def m ((x (Wrap s))) -> i64 !e 1))",
      "Impl error: effect parameter !e of impl of trait store is not determined by a :where constraint"
    ),
    cons(
      (st + " (def (bad (a Store)) ((s a)) -> i64 (store-get s \"k\"))"),
      "Type error: constraint (a store) in bad must give the effect arguments of trait store"
    ),
    cons(
      ("(trait (Store s !e) (m ((x s)) -> i64 !e)) (struct Mem (v i64))" + " (impl (Store Mem) (def m ((x Mem)) -> i64 1))" + " (impl (Store Mem !io) (def m ((x Mem)) -> i64 !io 2))"),
      "Impl error: overlapping impls of trait store"
    ),
    cons(
      (st + " (def (pure-only a :where (Store a !pure)) ((s a) (k str)) -> i64 (store-get s k))" + " (def bad ((d Disk)) -> i64 (pure-only d \"k\"))"),
      "Type error: impl store for disk has effects !fs incompatible with !pure required by pure-only (covariant effect parameter !e)"
    ),
    cons(
      (st + " (def bad ((m Mem)) -> i64 (ensures (>= result 2)) (store-get m \"k\"))"),
      "could not prove ensures in bad"
    ),
    cons((st + " (def __xt18_forged () -> i64 1)"), "uses the reserved __xt18_ namespace")
  ];
}

/** Run every negative case and confirm its diagnostic contains the expected substring. */
// local
/** @caps (!try) */
function xanStT18bAllBad(cases: unknown, n: bigint): unknown {
  if ((cases === null)) {
    return cons(true, n);
  } else {
    const r = xanVerifySource(head(head(cases)));
    if (al_truthy(head(r))) {
      return cons(null, ("accepted: " + head(head(cases))));
    } else if ((!(al_truthy(xanStrContainsP(tail(r), tail(head(cases))))))) {
      return cons(
        null,
        ("wrong reason (" + tail(r) + ") expected (" + tail(head(cases)) + ") for: " + head(head(cases)))
      );
    } else {
      return xanStT18bAllBad(tail(cases), al_wrap((n + 1n)));
    }
  }
}

/** Wave-T18B self-test suite for alien-verify: pure effect traits, fail-closed impure & dyn paths, zero-instance ok:false. */
/** @caps (!io !try) */
export function xanStT18bEffTraitsDyn(): unknown {
  const gr = xanStT15AllGood(xanStT18bGood(), 0n);
  const br = xanStT18bAllBad(xanStT18bBad(), 0n);
  const cnt = xanVerifySource((xanStT18bStore() + " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (store-get m \"k\"))"));
  const ok = (
    al_truthy(head(gr))
      ? (
        al_truthy(head(br))
          ? (
            al_truthy(head(cnt))
              ? (al_bool((al_at(tail(cnt), 3n) > 0n)) && al_bool((al_at(tail(cnt), 4n) > 0n)))
              : null
          )
          : null
      )
      : null
  );
  return xanStReport(
    "t18b-eff-traits-dyn",
    ok,
    ((!al_truthy(head(gr))) ? ("positive suite failed: " + al_str(tail(gr))) : ((!al_truthy(head(br))) ? ("negative suite failed: " + al_str(tail(br))) : ((!al_truthy(head(cnt))) ? ("counted positive failed: " + al_str(tail(cnt))) : ("positive=" + al_str(tail(gr)) + " rejected=" + al_str(tail(br)) + "/" + al_str(tail(br)) + " vcs=" + al_str(al_at(tail(cnt), 3n)) + " kernel_certs=" + al_str(al_at(tail(cnt), 4n))))))
  );
}

