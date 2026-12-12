// [Alien pure view (ts) | 10 fns, 0 structs | 3 effectful]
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

/** Shared refined Port newtype declaration (raw source form). */
// local
function xanStT21aPort(): string {
  return "(newtype Port (i64 p (and (>= p 1) (<= p 65535))))";
}

/** Shared refined Port newtype declaration in the compiler `--macroexpand` carrier form. */
// local
function xanStT21aPortCarrier(): string {
  return "(struct port (val (__xa_ntbase (i64 p (and (>= p 1) (<= p 65535))))))";
}

/** Wave-T21A positive verification programs: each must verify cleanly with zero errors. */
// local
function xanStT21aGood(): unknown {
  const port = xanStT21aPort();
  const portc = xanStT21aPortCarrier();
  return [
    ("(newtype UserId i64)" + " (def ok-id ((x i64)) -> i64 (ensures (= result x)) (userid-val (make-userid x)))" + " (def ok-upd ((u UserId) (y i64)) -> i64 (ensures (= result y)) (userid-val (userid-with-val u y)))" + " (def ok-p ((u UserId)) -> bool (ensures result) (userid-p u))"),
    ("(struct userid (val (__xa_ntbase i64)))" + " (def ok-c ((x i64)) -> i64 (ensures (= result x)) (userid-val (make-userid x)))"),
    ("(newtype Meters f64)" + " (def ok-m ((m Meters)) -> Meters (make-meters (meters-val m)))" + " (def ok-mp ((m Meters)) -> bool (ensures result) (meters-p m))"),
    ("(newtype Price f64 amount)" + " (def ok-pr ((p Price)) -> Price (price-with-amount p (price-amount p)))"),
    ("(newtype Name str)" + " (def ok-s ((s str)) -> i64 (ensures (= result (len s))) (len (name-val (make-name s))))" + " (def ok-sp ((n Name)) -> bool (ensures result) (name-p n))"),
    ("(newtype (Tagged a) a)" + " (def ok-tg ((x i64)) -> i64 (ensures (= result x)) (tagged-val (make-tagged x)))"),
    ("(struct User (uid i64)) (newtype (Id a) i64)" + " (def ok-ph ((u (Id User))) -> i64 (ensures (= result (id-val u))) (id-val (make-id (id-val u))))"),
    ("(newtype (Cb !e) (fn (i64) i64 !e))" + " (def ok-cb ((x i64)) -> i64 (ensures (= result x)) x)"),
    (port + " (struct Server (port Port))" + " (def mk-srv ((x i64)) -> Server (requires (and (>= x 1) (<= x 65535))) (make-Server (make-port x)))" + " (def get-p ((s Server)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val (Server-port s)))" + " (def ok-80 () -> i64 (ensures (= result 80)) (port-val (make-port 80)))" + " (def ok-upd ((p Port)) -> i64 (ensures (= result 443)) (port-val (port-with-val p 443)))"),
    (portc + " (def ok-car ((p Port)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val p))" + " (def ok-car-mk () -> Port (make-port 443))"),
    ("(struct port (val (__xa_ntbase i64) (and (>= val 1) (<= val 65535))))" + " (def ok-car2 ((p Port)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val p))" + " (def ok-car2-mk () -> Port (make-port 443))"),
    ("(newtype A i64) (newtype B A)" + " (def ok-ch ((x i64)) -> i64 (ensures (= result x)) (a-val (b-val (make-b (make-a x)))))"),
    (port + " (newtype PrivPort (Port q (<= q 1023)))" + " (def ok-pp ((p PrivPort)) -> i64 (ensures (and (>= result 1) (<= result 1023))) (port-val (privport-val p)))" + " (def ok-pp-mk () -> PrivPort (make-privport (make-port 80)))"),
    ("(module acct (export UserId make-userid userid-val) (newtype UserId i64))" + " (import acct)" + " (def ok-mod ((x i64)) -> i64 (ensures (= result x)) (userid-val (make-userid x)))"),
    ("(newtype Buf (!vec i64))" + " (def peek ((b &Buf)) -> i64 (ensures (>= result 0)) (len (buf-val b)))"),
    ("(newtype Names (vec str)) (newtype Ids i64-vec)" + " (def nn ((n &Names)) -> i64 (ensures (>= result 0)) (vec-len (names-val n)))" + " (def il ((m &Ids)) -> i64 (ensures (>= result 0)) (i64-vec-len (ids-val m)))" + " (def both ((n &Names) (m &Ids)) -> i64 (ensures (>= result 0)) (+ (nn n) (il m)))"),
    ("(struct OldBox ((val i64)))" + " (def ok-old ((x i64)) -> i64 (ensures (= result x)) (OldBox-val (make-OldBox x)))"),
    ("(struct Pt (x i64)) (newtype Wrap Pt)" + " (def ok-w ((w Wrap)) -> bool (ensures (eq result t)) (wrap-p w))" + " (def ok-opt ((x (? Wrap))) -> bool (ensures (if (null x) (not result) (eq result t))) (if (null x) (wrap-p x) (wrap-p x)))" + " (def ok-str ((s str)) -> bool (ensures (not result)) (wrap-p s))"),
    ("(data Color Red Blue) (newtype CWrap Color)" + " (def ok-c ((c CWrap)) -> bool (ensures (eq result t)) (cwrap-p c))" + " (def ok-cs ((s str)) -> bool (ensures (not result)) (cwrap-p s))"),
    ("(newtype Flag bool)" + " (def ok-fs ((s str)) -> bool (ensures (eq result t)) (flag-p s))" + " (def ok-ft ((x i64)) -> bool (ensures (eq result (> x 0))) (flag-val (make-flag (> x 0))))"),
    ("(newtype BigChk i64)" + " (def ok-big ((x int)) -> bool (requires (= x 2000000000000000000)) (ensures (not result)) (bigchk-p x))"),
    "(def ok-some-shad ((a (? i64)) (b (? i64))) -> i64 (if-some ((x a) (x b)) x 0))",
    ("(type Pos (i64 x (> x 0)))" + " (def take-pos ((xs (list Pos))) -> i64 (len xs))" + " (def ok-mul-pos ((x i64) (y i64)) -> i64 (requires (and (>= x 1) (<= x 100) (>= y 1) (<= y 100)))" + "   (let ((xs (list (* x y)))) (take-pos xs)))")
  ];
}

/** Wave-T21A negative programs: `(source . expected-substring)`. Every case MUST be rejected. */
// local
function xanStT21aBad(): unknown {
  const port = xanStT21aPort();
  const portc = xanStT21aPortCarrier();
  return [
    cons((port + " (def bad () -> Port (make-port 0))"), "could not prove requires of make-port"),
    cons((portc + " (def bad () -> Port (make-port 0))"), "could not prove requires of make-port"),
    cons((port + " (def bad () -> Port (make-port 70000))"), "could not prove requires of make-port"),
    cons(
      (port + " (def bad ((p Port)) -> Port (port-with-val p 0))"),
      "could not prove requires of port-with-val"
    ),
    cons(
      (port + " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))" + " (def forge ((x any)) -> i64 (ensures (>= result 1)) (use-port x))"),
      "Type mismatch in call to use-port"
    ),
    cons(
      (portc + " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))" + " (def forge ((x any)) -> i64 (ensures (>= result 1)) (use-port x))"),
      "Type mismatch in call to use-port"
    ),
    cons(
      (port + " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))" + " (def forge (x) (use-port x))"),
      "cannot call typed/contracted function"
    ),
    cons((port + " (def forge ((x any)) -> Port x)"), "Return type mismatch"),
    cons((port + " (def forge ((x any)) -> Port (make-port x))"), "Type mismatch in call to make-port"),
    cons(
      ("(newtype NonNull (any x (not (null x))))" + " (def use-nn ((v NonNull)) -> bool (ensures result) (not (null (nonnull-val v))))" + " (def forge ((x any)) -> bool (ensures result) (use-nn x))"),
      "got any"
    ),
    cons(
      ("(type MaybeInt (? i64)) (newtype SomeInt (MaybeInt x (not (null x))))" + " (def use-si ((v SomeInt)) -> bool (ensures result) (not (null (someint-val v))))" + " (def forge ((x MaybeInt)) -> bool (ensures result) (use-si x))"),
      "could not prove requires of use-si"
    ),
    cons(
      (port + " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))" + " (def bad ((x i64)) -> i64 (ensures (>= result 1)) (use-port x))"),
      "could not prove requires of use-port"
    ),
    cons(
      (port + " (struct Server (port Port)) (def bad () -> Server (make-Server 0))"),
      "could not prove"
    ),
    cons("(def bad ((x i64)) -> i64 (->> x newtype))", "Invalid ->> step"),
    cons("(newtype or i64)", "newtype: invalid type name"),
    cons("(newtype (Box tuple) (list tuple))", "newtype: invalid type parameter"),
    cons("(newtype (Bad a a) a)", "newtype: duplicate type parameter"),
    cons("(newtype Bad !nil)", "newtype: invalid base type"),
    cons("(newtype Bad i64 p)", "newtype: invalid field name"),
    cons("(newtype Bad i64 _)", "newtype: invalid field name"),
    cons("(newtype A B) (newtype B A)", "newtype: cyclic newtype definition"),
    cons("(newtype (Buf N) (vec i64 N))", "newtype: length parameter"),
    cons(
      ("(struct Pt (x i64)) (newtype Wrap Pt)" + " (def f ((x (or Wrap str))) -> bool (ensures (eq result t)) (wrap-p x))" + " (def main () -> bool (f \"not-a-pt\"))"),
      "could not prove ensures in f"
    ),
    cons(
      ("(struct Pt (x i64)) (newtype Wrap Pt)" + " (def f ((x (? Wrap))) -> bool (ensures (eq result t)) (wrap-p x))" + " (def main () -> bool (f nil))"),
      "could not prove ensures in f"
    ),
    cons(
      ("(data Color Red Blue) (newtype CWrap Color)" + " (def f ((x (or CWrap str))) -> bool (ensures (eq result t)) (cwrap-p x))"),
      "could not prove ensures in f"
    ),
    cons(
      ("(newtype Flag bool)" + " (def bad-flag ((b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (flag-val (make-flag b)))"),
      "Return type mismatch in bad-flag"
    ),
    cons(
      ("(newtype Flag bool)" + " (def bad-flag-eq ((b bool)) -> i64 (ensures (= result 1)) (if (or (eq (flag-val (make-flag b)) t) (eq (flag-val (make-flag b)) nil)) 1 0))"),
      "eq is unmodeled"
    ),
    cons(
      ("(newtype BigChk i64)" + " (def bad-big ((x int)) -> bool (requires (= x 2000000000000000000)) (ensures (eq result t)) (bigchk-p x))"),
      "could not prove ensures in bad-big"
    ),
    cons(
      "(newtype BadStrbuf strbuf) (def f ((x any)) -> bool (badstrbuf-p x))",
      "Unmodelled newtype predicate"
    )
  ];
}

/** Shared trait for the nominal-receiver cases: one `i64` method. */
// local
function xanStT21aShow(): string {
  return "(trait (Show a) (show ((x a)) -> i64))";
}

/**
 * Wave-T21A trait cases that must verify: an `impl` on an unrefined and on a refined newtype, called directly and
 * through `(pack-dyn Show ...)`, a newtype impl next to its base's impl (distinct nominal dispatch), a struct field
 * of newtype type, and the impl and `dyn` contracts proved from the refinement invariant.
 */
// local
function xanStT21aTraitGood(): unknown {
  const port = xanStT21aPort();
  const show = xanStT21aShow();
  return [
    ("(newtype UserId i64) " + show + " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))" + " (def ok-u ((n i64)) -> i64 (ensures (= result n)) (show (make-userid n)))"),
    ("(newtype UserId i64) " + show + " (impl (Show UserId) (def show ((x UserId)) -> i64 1000))" + " (impl (Show i64) (def show ((x i64)) -> i64 x))" + " (def ok-two () -> i64 (ensures (= result 1007)) (+ (show (make-userid 5)) (show 7)))"),
    ("(newtype UserId i64) " + show + " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))" + " (def run ((d (dyn Show))) -> i64 (show d))" + " (def ok-ud ((n i64)) -> i64 (run (pack-dyn Show (make-userid n))))"),
    (port + " " + show + " (impl (Show Port) (def show ((x Port)) -> i64 (ensures (>= result 1)) (port-val x)))" + " (def run ((d (dyn Show))) -> i64 (ensures (>= result 1)) (show d))" + " (def ok-pd () -> i64 (run (pack-dyn Show (make-port 443))))" + " (def ok-pp ((p Port)) -> i64 (ensures (<= result 65535)) (show p))"),
    (port + " (struct Server (port Port)) " + show + " (impl (Show Server) (def show ((x Server)) -> i64 (port-val (Server-port x))))" + " (def ok-srv ((s Server)) -> i64 (ensures (>= result 1)) (show s))")
  ];
}

/**
 * Wave-T21A trait cases that must be refuted or rejected: an unguarded `make-port` behind direct and `dyn` dispatch,
 * a false impl contract, an unrefined newtype that breaks a `dyn` contract, and the base type with no impl of its own.
 */
// local
function xanStT21aTraitBad(): unknown {
  const port = xanStT21aPort();
  const show = xanStT21aShow();
  return [
    cons(
      (port + " " + show + " (impl (Show Port) (def show ((x Port)) -> i64 (port-val x)))" + " (def mk ((n i64)) -> i64 (show (make-port n)))"),
      "could not prove requires of make-port"
    ),
    cons(
      (port + " " + show + " (impl (Show Port) (def show ((x Port)) -> i64 (port-val x)))" + " (def run ((d (dyn Show))) -> i64 (show d))" + " (def mk ((n i64)) -> i64 (run (pack-dyn Show (make-port n))))"),
      "could not prove requires of make-port"
    ),
    cons(
      (port + " " + show + " (impl (Show Port) (def show ((x Port)) -> i64 (ensures (>= result 2)) (port-val x)))"),
      "could not prove ensures in __xat_impl_show_port_show"
    ),
    cons(
      (port + " (newtype UserId i64) " + show + " (impl (Show Port) (def show ((x Port)) -> i64 (port-val x)))" + " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))" + " (def run ((d (dyn Show))) -> i64 (ensures (>= result 1)) (show d))" + " (def main () -> i64 (+ (run (pack-dyn Show (make-port 80))) (run (pack-dyn Show (make-userid 0)))))"),
      "could not prove ensures in run"
    ),
    cons(
      ("(newtype UserId i64) " + show + " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))" + " (def f ((x i64)) -> i64 (show x))"),
      "Missing impl for trait method call show at type i64"
    )
  ];
}

/** Runs every positive Wave-T21A case, returning `(cons ok count-or-detail)`. */
// local
/** @caps (!try) */
function xanStT21aAllGood(srcs: unknown, n: bigint): unknown {
  if ((srcs === null)) {
    return cons(true, n);
  } else {
    const r = xanVerifySource(head(srcs));
    if (al_truthy(head(r))) {
      return xanStT21aAllGood(tail(srcs), al_wrap((n + 1n)));
    } else {
      return cons(null, (tail(r) + " in: " + head(srcs)));
    }
  }
}

/** Runs every negative Wave-T21A case, asserting failure with the expected substring. */
// local
/** @caps (!try) */
function xanStT21aAllBad(cases: unknown, n: bigint): unknown {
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
      return xanStT21aAllBad(tail(cases), al_wrap((n + 1n)));
    }
  }
}

/** Wave-T21 Pillar A self-test suite for alien-verify. */
/** @caps (!io !try) */
export function xanStT21aNewtypes(): unknown {
  const gr = xanStT21aAllGood(xanAppendFast(xanStT21aGood(), xanStT21aTraitGood()), 0n);
  const br = xanStT21aAllBad(xanAppendFast(xanStT21aBad(), xanStT21aTraitBad()), 0n);
  const cnt = xanVerifySource((xanStT21aPort() + " (def ok ((p Port)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val p))" + " (def mk () -> Port (make-port 80))"));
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
    "t21a-newtypes",
    ok,
    ((!al_truthy(head(gr))) ? ("positive suite failed: " + al_str(tail(gr))) : ((!al_truthy(head(br))) ? ("negative suite failed: " + al_str(tail(br))) : ((!al_truthy(head(cnt))) ? ("counted positive failed: " + al_str(tail(cnt))) : ("positive=" + al_str(tail(gr)) + " rejected=" + al_str(tail(br)) + "/" + al_str(tail(br)) + " vcs=" + al_str(al_at(tail(cnt), 3n)) + " kernel_certs=" + al_str(al_at(tail(cnt), 4n))))))
  );
}

