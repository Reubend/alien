// [Alien pure view (ts) | 136 fns, 0 structs | 68 effectful]
// effects: sys-exec=29, spawn=1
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
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Phase 18A: verify generic `data`/`struct` parity and 5 static type-parameter/unification error rejections. */
/** @caps (!io !fs !exec) */
export function xatCheckP17a(cliBin: unknown, comp: unknown, td: unknown): unknown {
  return xatBindErr(
    ep(gc),
    xatP14CheckParity(
      comp,
      td,
      "p17a_gen",
      xatP17aSrc(),
      "p17a-run",
      "(0 42 -1 3 7 \"hi\")",
      true,
      "Phase17A-generics"
    ),
    xatCheckCliRejectsLoop(
      cliBin,
      comp,
      td,
      [
        [
          "p17a_rej_arity",
          "(data (Option a) (None) (Some (val a)))\n(def f ((x (Option i64 str))) 1)\n",
          null,
          ["Type error", "expects 1 type argument"],
          "Phase17A-rej-arity"
        ],
        [
          "p17a_rej_unify",
          "(data (Option a) (None) (Some (val a)))\n(def f () -> (Option i64) (Some \"hi\"))\n",
          null,
          ["Type error", "expected"],
          "Phase17A-rej-unify"
        ],
        [
          "p17a_rej_duptp",
          "(data (Dup a a) (Mk (x a)))\n",
          null,
          ["Type error", "duplicate type parameter"],
          "Phase17A-rej-dup-tparam"
        ],
        [
          "p17a_rej_primtp",
          "(struct (Bad i64) (x i64))\n",
          null,
          ["Type error", "invalid type parameter"],
          "Phase17A-rej-prim-tparam"
        ],
        [
          "p17a_rej_unann_helper",
          "(data (Option a) (None) (Some (val a)))\n(def mk () (Some \"bad\"))\n(def take-o ((x (Option i64))) -> i64 1)\n(def main () (take-o (mk)))\n",
          null,
          ["Type error"],
          "Phase17A-rej-unann-helper"
        ]
      ]
    )
  );
}

/** Check whether a usable `lean` binary is present on the host. */
/** @caps !exec */
export function xatHasLeanP(): unknown {
  return al_bool((!(al_equal(xatLeanPath(), ""))));
}

/** Phase 18B: verify inline parameter/return refinements at -O1/-O2/`--check-contracts` and (when Lean is installed) 8 `--verify` proof checks. */
/** @caps (!io !fs !exec) */
export function xatCheckP17b(cliBin: unknown, comp: unknown, td: unknown): unknown {
  const bO1 = xatPathJoin(td, "p17b_o1_elf");
  const bO2 = xatPathJoin(td, "p17b_o2_elf");
  const bChk = xatPathJoin(td, "p17b_chk_elf");
  const bChk1 = xatPathJoin(td, "p17b_chk1_elf");
  const lpVok = xatPutFile(
    td,
    "p17b_v_inline_ok.aln",
    "(def pos-inc ((x i64 (>= x 0))) -> (i64 (> result 0)) (+ x 1))\n"
  );
  const lpVbadRet = xatPutFile(
    td,
    "p17b_v_inline_bad.aln",
    "(def bad-inc ((x i64 (>= x 0))) -> (i64 (> result 100)) (+ x 1))\n"
  );
  const lpVbadI32 = xatPutFile(
    td,
    "p17b_v_bad_i32.aln",
    "(def bad-i32 ((v i32-vec)) -> i64 (ensures (= result 0)) (i32-vec-ref v 999))\n"
  );
  const lpVbadU8f = xatPutFile(
    td,
    "p17b_v_bad_u8f.aln",
    "(def bad-u8f ((v u8-vec)) -> i64 (ensures (>= result -1)) (u8-vec-find v 1 999))\n"
  );
  const lpVbadBm = xatPutFile(
    td,
    "p17b_v_bad_bm.aln",
    "(def bad-bm ((b bool) (x i64)) -> bool (ensures (= result nil)) (match b (t :when (> x 0) t) (nil :when (> x 0) nil)))\n"
  );
  const lpVbadParlet = xatPutFile(
    td,
    "p17b_v_parlet.aln",
    "(def bad-parlet ((v i32-vec) (w i32-vec) (n i64)) -> i64 (requires (= (i32-vec-len v) n) (> n 0)) (ensures (= result 0)) (let ((v w) (m (i32-vec-len v))) (i32-vec-ref v 0)))\n"
  );
  const lpVbadOrt = xatPutFile(
    td,
    "p17b_v_ort.aln",
    "(data OptR2 (NoneR2) (SomeR2 (v i64)))\n(def bad-ort ((x OptR2)) -> i64 (ensures (= result 1)) (match x ((or NoneR2 t) 1)))\n"
  );
  const lpVbadIo = xatPutFile(td, "p17b_v_io_skip.aln", "(def u-skip (x) (ensures (> result 0)) (+ x 1))\n");
  const lpVbadJson2 = xatPutFile(
    td,
    "p17b_v_json2.aln",
    "(def ok-first ((x i64 (>= x 0))) -> (i64 (>= result 0)) x)\n(def bad-second ((x i64 (>= x 0))) -> (i64 (> result 0)) x)\n"
  );
  const lp = xatPutFile(
    td,
    "p17b_ref.aln",
    stringJoin(
      [
        "(struct p17pt (x i64))",
        "(def p17-safe-at ((v vec) (i i64 (and (>= i 0) (< i (vec-len v))))) -> (i64 (>= result 0))",
        "  (vec-ref v i))",
        "(def p17-clamp ((x i64 (>= x 0))) -> (i64 (>= result 10))",
        "  (if (< x 100) x 100))",
        "(def p17-mkpt ((x i64)) -> (p17pt (> (p17pt-x result) 0))",
        "  (make-p17pt x))",
        "(def p17-nonempty ((x i64)) -> (list (pairp result))",
        "  (if (> x 0) (list x) nil))",
        "(def p17-patch-u8 ((buf !u8-vec) (idx i64) (b i64)) -> i64",
        "  (requires (and (>= idx 0) (< idx (u8-vec-len buf)) (>= b 0) (<= b 255)))",
        "  (ensures (= result (u8-vec-len buf)))",
        "  (u8-vec-len (u8-vec-set buf idx b)))",
        "(def p17-bump-u ((v !i64-vec)) -> !i64-vec",
        "  (requires (> (i64-vec-len v) 0))",
        "  (ensures (= (i64-vec-ref result 0) (+ (i64-vec-ref v 0) 1)))",
        "  (i64-vec-set v 0 (+ (i64-vec-ref v 0) 1)))",
        "(def p17-bump-u-guard ((v !i64-vec)) -> !i64-vec",
        "  (ensures (or (<= (i64-vec-len v) 0) (= (i64-vec-ref result 0) (+ (i64-vec-ref v 0) 1))))",
        "  (if (<= (i64-vec-len v) 0) v (i64-vec-set v 0 (+ (i64-vec-ref v 0) 1))))",
        "(def p17-bump-u-buggy ((v !i64-vec)) -> !i64-vec",
        "  (requires (> (i64-vec-len v) 0))",
        "  (ensures (= (i64-vec-ref result 0) (+ (i64-vec-ref v 0) 1)))",
        "  (i64-vec-set v 0 (+ (i64-vec-ref v 0) 2)))",
        "(def p17b-ok () (list (p17-safe-at (vec 10 20 30) 1) (p17-clamp 25) (p17pt-x (p17-mkpt 9)) (p17-nonempty 4)))",
        "(def p17b-uniq-ok () (let* ((n (p17-patch-u8 (u8-vec-from-list '(10 20 30)) 1 99)) ((v1 !i64-vec) (p17-bump-u (i64-vec-make 4 10))) ((v2 !i64-vec) (p17-bump-u-guard (i64-vec-make 0 0))) ((v3 !i64-vec) (p17-bump-u-guard (i64-vec-make 2 20)))) (list n (i64-vec-ref v1 0) (i64-vec-len v2) (i64-vec-ref v3 0))))",
        "(def p17b-bad-param () (p17-safe-at (vec 10 20) 5))",
        "(def p17b-bad-ret () (p17-clamp 5))",
        "(def p17b-bad-mkpt () (p17-mkpt -1))",
        "(def p17b-bad-nonempty () (p17-nonempty 0))",
        "(def p17b-bad-uniq-ens () (i64-vec-ref (p17-bump-u-buggy (i64-vec-make 4 10)) 0))"
      ],
      "\n"
    )
  );
  const lpBadv = xatPutFile(
    td,
    "p17b_bad_verify.aln",
    "(def p17b-badv ((x i64)) -> i64 !io\n  (ensures (> result 0))\n  0)\n"
  );
  return al_or(
    xatChecks(
      _ok(cliBin("--compiler", comp, "--file", lp, "-O1", "--bin", bO1), "Built"(), "Phase17B build -O1"),
      _ok(cliBin("--compiler", comp, "--file", lp, "-O2", "--bin", bO2), "Built"(), "Phase17B build -O2"),
      _ok(
        cliBin("--compiler", comp, "--file", lp, "-O1", "--check-contracts", "--bin", bChk1),
        "Built"(),
        "Phase17B build -O1 --check-contracts"
      ),
      _ok(
        cliBin("--compiler", comp, "--file", lp, "-O2", "--check-contracts", "--bin", bChk),
        "Built"(),
        "Phase17B build -O2 --check-contracts"
      ),
      _fail(
        cliBin("--compiler", comp, "--file", lpBadv, "--verify"),
        "error"(),
        "Phase17B --verify !io+ensures fail-closed"
      )
    ),
    () => (() => {
      const eRt = xatChecks(
        xatCallOk(bO1, "p17b-ok", "(20 25 9 (4))", "Phase17B valid -O1"),
        xatCallOk(bO2, "p17b-ok", "(20 25 9 (4))", "Phase17B valid -O2"),
        xatCallOk(bChk, "p17b-ok", "(20 25 9 (4))", "Phase17B valid --check-contracts"),
        xatCallOk(bChk1, "p17b-uniq-ok", "(3 11 0 21)", "Phase17B unique+ensures -O1 --check-contracts"),
        xatCallOk(bChk, "p17b-uniq-ok", "(3 11 0 21)", "Phase17B unique+ensures -O2 --check-contracts"),
        _fail(
          bChk1("--call", "p17b-bad-uniq-ens"),
          ("Contract violation")("ensures"),
          "Phase17B unique+ensures -O1 violation trap"
        ),
        _fail(
          bChk("--call", "p17b-bad-uniq-ens"),
          ("Contract violation")("ensures"),
          "Phase17B unique+ensures -O2 violation trap"
        ),
        xatCallOk(bO2, "p17b-bad-ret", "5", "Phase17B unchecked bad-ret"),
        _fail(
          bChk("--call", "p17b-bad-param"),
          ("Contract violation")("requires"),
          "Phase17B checked param trap"
        ),
        _fail(
          bChk("--call", "p17b-bad-ret"),
          ("Contract violation")("ensures"),
          "Phase17B checked ret trap"
        ),
        _fail(
          bChk("--call", "p17b-bad-mkpt"),
          ("Contract violation")("ensures"),
          "Phase17B checked struct ret trap"
        ),
        _fail(
          bChk("--call", "p17b-bad-nonempty"),
          ("Contract violation")("ensures"),
          "Phase17B checked list ret trap"
        ),
        _fail(
          bO1("--call", "p17b-bad-param"),
          ("Index out of bounds")(),
          "Phase17B unchecked -O1 retains OOB"
        ),
        _fail(
          bO2("--call", "p17b-bad-param"),
          ("Index out of bounds")(),
          "Phase17B unchecked -O2 retains OOB"
        )
      );
      if ((!(eRt === null))) {
        return eRt;
      } else if ((!((!(al_truthy(xatLeanSkip("Phase17B --verify refinement checks (7)", td)))) &&
        (al_truthy(xatStatExists(xatPathJoin(xatDirname(cliBin), "alien-lean"))) ||
          al_truthy(xatStatExists("build/alien-lean")))))) {
        return null;
      } else {
        return xatChecks(
          _ok(
            cliBin("--verify", "--file", lpVok, "--json"),
            "\"ok\":true"(
              "\"stage\":\"verify\"",
              "\"contracts\":1,",
              "\"theorems\":1,",
              "\"sorry\":0",
              "\"lean_exit\":0"
            ),
            "Phase17B --verify inline-refinement ok"
          ),
          _failOut(
            cliBin("--verify", "--file", lpVbadRet, "--json"),
            "\"ok\":false"(),
            "Phase17B --verify broken inline-refinement fails"
          ),
          _failOut(
            cliBin("--verify", "--file", lpVbadJson2, "--json"),
            "\"ok\":false"("error: unsolved goals"),
            "Phase17B --verify --json reports Lean error line after passing theorem"
          ),
          _failOut(
            cliBin("--verify", "--file", lpVbadI32, "--json"),
            "\"ok\":false"(),
            "Phase17B --verify OOB i32-vec-ref fails"
          ),
          _failOut(
            cliBin("--verify", "--file", lpVbadU8f, "--json"),
            "\"ok\":false"(),
            "Phase17B --verify invalid u8-vec-find start fails"
          ),
          _failOut(
            cliBin("--verify", "--file", lpVbadBm, "--json"),
            "\"ok\":false"(),
            "Phase17B --verify guarded non-exhaustive bool match fails"
          ),
          _failOut(
            cliBin("--verify", "--file", lpVbadParlet, "--json"),
            "\"ok\":false"(),
            "Phase17B --verify parallel let v/w fails"
          ),
          _failOut(
            cliBin("--verify", "--file", lpVbadOrt, "--json"),
            "\"ok\":false"(),
            "Phase17B --verify or-pattern t fails"
          ),
          _failOut(
            cliBin("--verify", "--file", lpVbadIo, "--json"),
            "\"ok\":false"("cannot extract contract"),
            "Phase17B --verify untyped ensures fail-closed"
          )
        );
      }
    })()
  );
}

/** Return the Phase 18C deep-`match` fixture (`:when` guards, `or`/`OR` patterns, nested ADTs, `recv-match` nested `or`, sentinel hygiene). */
export function xatP17cSrc(): unknown {
  return stringJoin(
    [
      "(data p17expr (Lit (v i64)) (Neg (e p17expr)) (Add (l p17expr) (r p17expr)))",
      "(data p17color P17Red P17Blue)",
      "(data p17lr (P17L (v i64)) (P17R (v i64)))",
      "(def- p17-nested-adt (p)",
      "  (match p",
      "    ((cons P17Red x) x)",
      "    (_ 0)))",
      "(def- p17-recv-or-nested () !actors",
      "  (let ((x 99))",
      "    (send (self) (cons 1 (P17R 77)))",
      "    (recv-match",
      "      ((cons 1 (or (P17L x) (P17R x))) x)",
      "      ((:after 100) -1))))",
      "(def- p17-f64-at-gc (v (fv f64-vec) (x f64)) -> f64",
      "  (progn (at v 0) (f64+ x (f64-vec-ref fv 0))))",
      "(def- p17-f64-at-loop ((n i64) v (fv f64-vec) (acc f64)) -> f64",
      "  (if (fx<= n 0) acc (p17-f64-at-loop (fx- n 1) v fv (p17-f64-at-gc v fv acc))))",
      "(def- p17-gmatch (x)",
      "  (match x",
      "    ((list a b) :when (> a b) (fx+ a b))",
      "    ((list a b) :when (fx= a 0) (fx* b 10))",
      "    ((or (list a b) (vec a b)) (fx- b a))",
      "    (_ -1)))",
      "(def- p17-or-upper (x)",
      "  (match x",
      "    ((OR 10 20) 1)",
      "    ((OR (list a b) (vec a b)) (fx+ a b))",
      "    (_ 0)))",
      "(def- p17-eval-e ((e p17expr)) -> i64",
      "  (match e",
      "    ((Lit v) :when (fx< v 0) (fx- 0 v))",
      "    ((Lit v) v)",
      "    ((Neg (Lit v)) :when (fx= v 0) 999)",
      "    ((Neg sub) (fx- 0 (p17-eval-e sub)))",
      "    ((Add (Lit a) (Lit b)) :when (fx= a b) (fx* a 10))",
      "    ((Add l r) (fx+ (p17-eval-e l) (p17-eval-e r)))))",
      "(def- p17-sentinel ((o p17lr)) -> i64",
      "  (match o",
      "    ((P17L v) :when (fx> v 0) (let ((__xm_else_sentinel 41)) (fx+ __xm_else_sentinel 1)))",
      "    ((P17L v) v)",
      "    ((P17R v) v)))",
      "(def p17c-run () !actors",
      "  (let ((f32v (f32-vec-make 2 (f64 \"1.5\")))",
      "        (f64v (f64-vec-from-list (list (f64 \"2.0\") (f64 \"2.0\")))))",
      "    (list (p17-gmatch '(5 2))",
      "          (p17-gmatch '(0 4))",
      "          (p17-gmatch '(2 9))",
      "          (p17-gmatch (vec 3 11))",
      "          (p17-gmatch 'other)",
      "          (p17-eval-e (Lit -7))",
      "          (p17-eval-e (Lit 7))",
      "          (p17-eval-e (Neg (Lit 0)))",
      "          (p17-eval-e (Neg (Lit 4)))",
      "          (p17-eval-e (Add (Lit 6) (Lit 6)))",
      "          (p17-eval-e (Add (Lit 3) (Neg (Lit 2))))",
      "          (p17-or-upper 20)",
      "          (p17-or-upper (vec 3 4))",
      "          (p17-nested-adt (cons (P17Blue) 42))",
      "          (p17-nested-adt (cons (P17Red) 42))",
      "          (p17-recv-or-nested)",
      "          (f64->int (p17-f64-at-loop 2500 f32v f64v (f64 \"0.0\")))",
      "          (p17-sentinel (P17L 5)))))"
    ],
    "\n"
  );
}

/** Return the Phase 18C hygiene fixture ensuring shadowed `eq`/`vec-ref`/`car` don't hijack `match` and discarded deep `equal` still traps. */
export function xatP17cHygieneSrc(): unknown {
  return stringJoin(
    [
      "(def match-hygiene (value)",
      "  (let ((eq (lambda (a b) nil)) (equal (lambda (a b) nil))",
      "        (vecp (lambda (v) nil)) (vec-len (lambda (v) 0))",
      "        (fx= (lambda (a b) nil)) (vec-ref (lambda (v i) 0))",
      "        (pairp (lambda (p) nil)) (car (lambda (p) 0)) (cdr (lambda (p) 0)))",
      "    (match value",
      "      ((vec 7 \"text\" (cons x y)) :when (not (eq 0 0)) (list x y))",
      "      (_ nil))))",
      "(struct match-field (label str))",
      "(def typed-match ((value match-field)) -> str",
      "  (let ((vec-ref (lambda (v i) 0)))",
      "    (match value ((match-field label) label))))",
      "(def nested-value (n acc)",
      "  (if (fx= n 0) acc (nested-value (fx- n 1) (cons acc nil))))",
      "(def discarded-equal (a b) (progn (equal a b) 1))",
      "(def check-semantics () !try",
      "  (let ((a (nested-value 513 nil)) (b (nested-value 513 nil)))",
      "    (list (match-hygiene (vec 7 \"text\" (cons 11 13)))",
      "          (typed-match (make-match-field \"field\"))",
      "          (match '__xa_b_eq ((quote __xa_b_eq) 'quoted) (_ nil))",
      "          (at (xa-try (lambda () (discarded-equal a b))) 0))))"
    ],
    "\n"
  );
}

/** Phase 18C: verify deep `match` and hygiene parity plus 8 static exhaustiveness, duplicate-arm, `:when`, `or`-var, and internal-alias rejects. */
/** @caps (!io !fs !exec) */
export function xatCheckP17c(cliBin: unknown, comp: unknown, td: unknown): unknown {
  return al_or(
    xatFirstErr(
      [
        xatP14CheckParity(
          comp,
          td,
          "p17c_match",
          xatP17cSrc(),
          "p17c-run",
          "(7 40 7 8 -1 7 7 999 -4 60 1 1 7 0 42 77 5000 42)",
          true,
          "Phase17C-deep-match"
        ),
        xatP14CheckParity(
          comp,
          td,
          "p17c_hygiene",
          xatP17cHygieneSrc(),
          "check-semantics",
          "((11 13) \"field\" quoted err)",
          null,
          "Phase17C-match-hygiene-and-equality-trap"
        )
      ]
    ),
    () => xatCheckCliRejectsLoop(
      cliBin,
      comp,
      td,
      [
        [
          "p17c_rej_nonexh",
          "(data m2 (MA (x i64)) (MB))\n(def f (v) (match v ((MA x) :when (> x 0) x) (MB 0)))\n",
          null,
          ["Non-exhaustive match", "missing variant"],
          "Phase17C-rej-nonexh-guarded"
        ],
        [
          "p17c_rej_dup",
          "(data m2 (MA (x i64)) (MB))\n(def f (v) (match v ((MA x) x) ((MA y) (+ y 1)) (MB 0)))\n",
          null,
          ["Match error", "duplicate pattern"],
          "Phase17C-rej-dup-arm"
        ],
        [
          "p17c_rej_nobody",
          "(def f (v) (match v (x :when (> x 0))))\n",
          null,
          ["Match error", "missing body after :when"],
          "Phase17C-rej-when-nobody"
        ],
        [
          "p17c_rej_orvars",
          "(def f (v) (match v ((or (list a b) (list a c)) a) (_ 0)))\n",
          null,
          ["Match error", "identical variables"],
          "Phase17C-rej-or-mismatched"
        ],
        [
          "p17c_rej_alias_local",
          "(def f (x) (let ((__xa_b_eq (lambda (a b) nil))) (match x (7 1) (_ 0))))\n",
          null,
          ["Forbidden internal compiler op", "__xa_b_eq"],
          "Phase17C-rej-alias-local"
        ],
        [
          "p17c_rej_alias_pattern",
          "(def f (x) (match x ((cons __xa_b_eq _) 1) (_ 0)))\n",
          null,
          ["Forbidden internal compiler op", "__xa_b_eq"],
          "Phase17C-rej-alias-pattern"
        ],
        [
          "p17c_rej_field_type",
          "(struct match-field (label str))\n(def f ((v match-field)) -> i64 (let ((vec-ref (lambda (p i) 0))) (match v ((match-field label) label))))\n",
          null,
          ["Type error", "return expected i64, got str"],
          "Phase17C-rej-field-type"
        ],
        [
          "p17c_rej_nested_t",
          "(data mwrap (Mk (b bool)))\n(def f ((w mwrap)) (match w ((Mk t) 1)))\n",
          null,
          ["Non-exhaustive match"],
          "Phase17C-rej-nested-t"
        ]
      ]
    )
  );
}

/** Return the Phase 18D single-file `(module ...)` / `(import ...)` fixture testing `:only`, `:as`, private defs, and case-insensitive shadowing. */
export function xatP17dSingleSrc(): unknown {
  return stringJoin(
    [
      "(module m1",
      "  (export add1 Box make-box box-v val shad)",
      "  (struct Box (v i64))",
      "  (def- priv (x) (* x 100))",
      "  (def val () 999)",
      "  (def shad ((Val i64)) -> i64 Val)",
      "  (def add1 ((x i64)) -> i64 (+ x 1)))",
      "(module m2",
      "  (import m1 :only (add1 Box make-box box-v))",
      "  (export use-it)",
      "  (def use-it ((x i64)) -> i64 (box-v (make-box (add1 x)))))",
      "(import m1 :as a)",
      "(import m2)",
      "(def p17d-single-run () (list (a/add1 9) (use-it 40) (a/shad 7)))"
    ],
    "\n"
  );
}

/** Phase 18D: verify multi-file dotted modules (`util.math`), diamond imports, `--lib-dir`, `--auto-xao`, and concurrent overlapping content-addressed bundles. */
/** @caps (!fs !exec) */
export function xatCheckP17dMultifile(cliBin: unknown, comp: unknown, linkerBin: unknown, td: unknown): unknown {
  const proj = xatPathJoin(td, "p17d_proj");
  const utild = xatPathJoin(proj, "util");
  const libs = xatPathJoin(td, "p17d_libs");
  const xaod = xatPathJoin(td, "p17d_xaod");
  const mainP = xatPathJoin(proj, "main.aln");
  const baseP = xatPathJoin(proj, "base.aln");
  const xaoSingleP = xatPathJoin(xaod, "single_mod.aln");
  const appBp = xatPathJoin(proj, "app_o2_elf");
  const gate = xatPathJoin(td, "p17d_link_gate");
  const wrapper = xatPathJoin(gate, "linker");
  const exp = "(16 27 31 12 21)";
  const expEdit = "(16 27 32 14 21)";
  sysMkdir(proj);
  sysMkdir(utild);
  sysMkdir(libs);
  sysMkdir(xaod);
  writeFile(
    xatPathJoin(utild, "math.aln"),
    stringJoin(
      [
        "(module util.math",
        "  (export sq cube)",
        "  (def sq (x) (* x x))",
        "  (def- priv-scale (x) (* x 3))",
        "  (def cube (x) (* x (sq x))))"
      ],
      "\n"
    )
  );
  writeFile(baseP, "(module base (export inc) (def inc (x) (+ x 1)))\n");
  writeFile(
    xatPathJoin(proj, "left.aln"),
    stringJoin(
      [
        "(module left",
        "  (import base :as b)",
        "  (import util.math :only (sq))",
        "  (export lfn)",
        "  (def lfn (x) (+ (sq x) (b/inc x))))"
      ],
      "\n"
    )
  );
  writeFile(
    xatPathJoin(proj, "right.aln"),
    stringJoin(
      ["(module right", "  (import base :only (inc))", "  (export rfn)", "  (def rfn (x) (* 2 (inc x))))"],
      "\n"
    )
  );
  writeFile(xatPathJoin(libs, "ext.aln"), "(module ext (export triple) (def triple (x) (* x 3)))\n");
  writeFile(
    mainP,
    stringJoin(
      [
        "(import util.math :as m)",
        "(import left)",
        "(import right :as r)",
        "(import ext :only (triple))",
        "(def app-main () (list (m/sq 4) (m/cube 3) (lfn 5) (r/rfn 5) (triple 7)))"
      ],
      "\n"
    )
  );
  writeFile(xaoSingleP, xatP17dSingleSrc());
  const ep = xatChecks(
    _ok(
      cliBin("--compiler", comp, "--file", mainP, "--lib-dir", libs, "-O1", "--run", "app-main"),
      exp(),
      "Phase17D multi-file -O1 --lib-dir"
    ),
    _ok(
      cliBin("--compiler", comp, "--file", mainP, "--lib-dir", libs, "-O2", "--bin", appBp),
      "Built"(),
      "Phase17D multi-file build -O2"
    ),
    xatCallOk(appBp, "app-main", exp, "Phase17D multi-file -O2"),
    xatCmdCallOk(appBp, "--gc-size", "65536", "app-main", exp, "Phase17D multi-file -O2 GC64K"),
    _ok(
      cliBin("--compiler", comp, "--xao-linker", linkerBin, "--file", xaoSingleP, "--auto-xao", "--run", "p17d-single-run"),
      ("(10 41 7)")(),
      "Phase17D --auto-xao single cold"
    ),
    _ok(
      cliBin("--compiler", comp, "--xao-linker", linkerBin, "--file", xaoSingleP, "--auto-xao", "--run", "p17d-single-run"),
      ("(10 41 7)")(),
      "Phase17D --auto-xao single warm"
    ),
    _ok(
      cliBin("--compiler", comp, "--xao-linker", linkerBin, "--file", mainP, "--lib-dir", libs, "--auto-xao", "--run", "app-main"),
      exp(),
      "Phase17D --auto-xao multi-file cold"
    ),
    _ok(
      cliBin("--compiler", comp, "--xao-linker", linkerBin, "--file", mainP, "--lib-dir", libs, "--auto-xao", "--run", "app-main"),
      exp(),
      "Phase17D --auto-xao multi-file warm"
    )
  );
  if ((!(ep === null))) {
    return ep;
  } else if ((!(al_truthy(xatStatExists(xatPathJoin(xaod, ".alien_xao_cache")))))) {
    return "Phase17D --auto-xao did not create .alien_xao_cache";
  } else if ((!(al_truthy(xatStatExists(xatPathJoin(proj, ".alien_xao_cache")))))) {
    return "Phase17D --auto-xao did not create proj/.alien_xao_cache";
  } else {
    const _mg = sysMkdir(gate);
    const _wedit = writeFile(baseP, "(module base (export inc) (def inc (x) (+ x 2)))\n");
    return al_or(
      xatChecks(
        _ok(
          cliBin("--compiler", comp, "--xao-linker", linkerBin, "--file", mainP, "--lib-dir", libs, "--auto-xao", "--run", "app-main"),
          expEdit(),
          "Phase17D --auto-xao multi-file incremental edit"
        ),
        _ok(
          cliBin("--compiler", comp, "--xao-linker", linkerBin, "--file", mainP, "--lib-dir", libs, "--auto-xao", "-O2", "--run", "app-main"),
          expEdit(),
          "Phase17D --auto-xao -O2 multi-file"
        )
      ),
      () => al_or(
        xatExpectOkExact(
          [
            "/bin/sh",
            "-c",
            stringJoin(
              [
                "set -eu; d=$1; exp=$2; shift 2",
                "\"$@\" --bin \"$d/p1\" > \"$d/p1.log\" 2>&1 & p1=$!",
                "\"$@\" --bin \"$d/p2\" > \"$d/p2.log\" 2>&1 & p2=$!",
                "wait \"$p1\" && wait \"$p2\"",
                "test \"$(\"$d/p1\" --call app-main)\" = \"$exp\"",
                "test \"$(\"$d/p2\" --call app-main)\" = \"$exp\"",
                "echo ok"
              ],
              "\n"
            ),
            "_",
            gate,
            expEdit,
            cliBin,
            "--compiler",
            comp,
            "--xao-linker",
            linkerBin,
            "--file",
            mainP,
            "--lib-dir",
            libs,
            "--auto-xao"
          ],
          "ok",
          "Phase17D concurrent --auto-xao builds share cache cleanly"
        ),
        () => xatExpectOkExact(
          [
            "/bin/sh",
            "-c",
            "set -eu; c=$1; for f in \"$c\"/_bundle_*.aln; do if [ -e \"$f\" ]; then echo found_bundle; exit 1; fi; done; set -- \"$c\"/base_*.xao2; test \"$#\" -ge 2; echo ok",
            "_",
            xatPathJoin(proj, ".alien_xao_cache")
          ],
          "ok",
          "Phase17D --auto-xao uses per-module .xao2 objects without _bundle concatenation"
        )
      )
    );
  }
}

/** Phase 18D: verify 17 module security/isolation rejects (path traversal, symlinks, cycles, private access, `.lisp` extension, `--auto-xao` flag conflicts). */
/** @caps (!fs !exec) */
export function xatCheckP17dRejects(cliBin: unknown, comp: unknown, td: unknown): unknown {
  const d = xatPathJoin(td, "p17d_rej");
  const pkgd = xatPathJoin(d, "realpkg");
  const rlibs = xatPathJoin(d, "real_libs");
  const rentry = xatPathJoin(d, "real_entry");
  const _m1 = sysMkdir(d);
  const _m2 = sysMkdir(pkgd);
  const _m3 = sysMkdir(rlibs);
  const _m4 = sysMkdir(rentry);
  const _r1 = writeFile(xatPathJoin(d, "realmod.aln"), "(module symmod (export f) (def f () 1))\n");
  const _r2 = writeFile(xatPathJoin(pkgd, "sub.aln"), "(module sympkg.sub (export g) (def g () 2))\n");
  const _r3 = writeFile(xatPathJoin(d, "ca.aln"), "(module ca (import cb) (export fa) (def fa () (fb)))\n");
  const _r4 = writeFile(xatPathJoin(d, "cb.aln"), "(module cb (import ca) (export fb) (def fb () (fa)))\n");
  const _r5 = writeFile(
    xatPathJoin(d, "privm.aln"),
    "(module privm (export pubf) (def- privf () 7) (def pubf () (privf)))\n"
  );
  const _r6 = writeFile(xatPathJoin(d, "ma.aln"), "(module ma (export clash) (def clash () 1))\n");
  const _r7 = writeFile(xatPathJoin(d, "mb.aln"), "(module mb (export clash) (def clash () 2))\n");
  const _r8 = writeFile(xatPathJoin(rlibs, "ext.aln"), "(module ext (export triple) (def triple (x) (* x 3)))\n");
  const _r9 = writeFile(xatPathJoin(rentry, "locm.aln"), "(module locm (export lf) (def lf () 1))\n");
  const _r10 = writeFile(xatPathJoin(rentry, "main.aln"), "(import locm)\n(def main () (lf))\n");
  const _s1 = sysExec(["/bin/ln", "-s", "realmod.aln", xatPathJoin(d, "symmod.aln")], "");
  const _s2 = sysExec(["/bin/ln", "-s", "realpkg", xatPathJoin(d, "sympkg")], "");
  const _s3 = sysExec(["/bin/ln", "-s", "real_libs", xatPathJoin(d, "sym_libs")], "");
  const _s4 = sysExec(["/bin/ln", "-s", "real_entry", xatPathJoin(d, "sym_entry")], "");
  const _e1 = writeFile(xatPathJoin(d, "bad_trav.aln"), "(import ../etc/passwd)\n(def f () 1)\n");
  const _e2 = writeFile(xatPathJoin(d, "bad_abs.aln"), "(import /etc/passwd)\n(def f () 1)\n");
  const _e3 = writeFile(xatPathJoin(d, "bad_symf.aln"), "(import symmod)\n(def main () (f))\n");
  const _e4 = writeFile(xatPathJoin(d, "bad_symd.aln"), "(import sympkg.sub)\n(def main () (g))\n");
  const _e5 = writeFile(xatPathJoin(d, "bad_cyc.aln"), "(import ca)\n(def main () (fa))\n");
  const _e6 = writeFile(xatPathJoin(d, "bad_unexp.aln"), "(import privm :as p)\n(def main () (p/privf))\n");
  const _e7 = writeFile(xatPathJoin(d, "bad_ambig.aln"), "(import ma)\n(import mb)\n(def main () (clash))\n");
  const _e8 = writeFile(
    xatPathJoin(d, "bad_macro_priv.aln"),
    "(module pm (export pub) (def priv () 7) (def pub () (priv)))\n(defmacro steal () '(pm/priv))\n(def main () (steal))\n"
  );
  const _e9 = writeFile(
    xatPathJoin(d, "bad_direct_priv.aln"),
    "(module pm (export pub) (def priv () 7) (def pub () (priv)))\n(def main () (pm/priv))\n"
  );
  const _e10 = writeFile(xatPathJoin(d, "bad_nested_imp.aln"), "(def main () (import ma) 1)\n");
  const _e11 = writeFile(
    xatPathJoin(d, "ok_symlib_entry.aln"),
    "(import ext :only (triple))\n(def main () (triple 1))\n"
  );
  const _e12 = writeFile(
    xatPathJoin(d, "bad_veclit_priv.aln"),
    "(module pmv (export pub) (def priv () 7) (def pub () (priv)))\n(def main () (at #(pmv/priv) 0))\n"
  );
  const _e13 = writeFile(
    xatPathJoin(d, "bad_9seg_mod.aln"),
    "(module a.b.c.d.e.f.g.h.i (export f) (def f () 1))\n(def main () 0)\n"
  );
  const _e14a = writeFile(xatPathJoin(d, "legacy_mod.lisp"), "(module legacy_mod (export lf) (def lf () 1))\n");
  const _e14b = writeFile(xatPathJoin(d, "bad_legacy_ext.aln"), "(import legacy_mod)\n(def main () (lf))\n");
  const badOut = xatPathJoin(d, "bad_out");
  return xatChecks(
    _fail(
      cliBin("--compiler", comp, "--file", xatPathJoin(d, "bad_trav.aln"), "--bin", badOut),
      ("Security error")("invalid module name"),
      "Phase17D-rej-traversal"
    ),
    _fail(
      cliBin("--compiler", comp, "--file", xatPathJoin(d, "bad_abs.aln"), "--bin", badOut),
      ("Security error")("invalid module name"),
      "Phase17D-rej-abspath"
    ),
    _fail(
      cliBin("--compiler", comp, "--file", xatPathJoin(d, "bad_symf.aln"), "--bin", badOut),
      ("Security error")("symlink"),
      "Phase17D-rej-symlink-file"
    ),
    _fail(
      cliBin("--compiler", comp, "--file", xatPathJoin(d, "bad_symd.aln"), "--bin", badOut),
      ("Security error")("symlink"),
      "Phase17D-rej-symlink-dir"
    ),
    _fail(
      cliBin("--compiler", comp, "--file", xatPathJoin(d, "bad_cyc.aln"), "--bin", badOut),
      ("Module error")("circular import"),
      "Phase17D-rej-cycle"
    ),
    _fail(
      cliBin("--compiler", comp, "--file", xatPathJoin(d, "bad_unexp.aln"), "--bin", badOut),
      ("Module error")("not exported"),
      "Phase17D-rej-unexported"
    ),
    _fail(
      cliBin("--compiler", comp, "--file", xatPathJoin(d, "bad_ambig.aln"), "--bin", badOut),
      ("Module error")("ambiguous unqualified import"),
      "Phase17D-rej-ambiguous"
    ),
    _fail(
      cliBin("--compiler", comp, "--file", xatPathJoin(d, "bad_macro_priv.aln"), "--bin", badOut),
      ("Module error")(),
      "Phase17D-rej-macro-priv"
    ),
    _fail(
      cliBin("--compiler", comp, "--file", xatPathJoin(d, "bad_direct_priv.aln"), "--bin", badOut),
      ("Module error")(),
      "Phase17D-rej-direct-priv"
    ),
    _fail(
      cliBin("--compiler", comp, "--file", xatPathJoin(d, "bad_nested_imp.aln"), "--bin", badOut),
      ("Module error")(),
      "Phase17D-rej-nested-import"
    ),
    _fail(
      cliBin("--compiler", comp, "--file", xatPathJoin(d, "bad_veclit_priv.aln"), "--bin", badOut),
      ("Module error")(),
      "Phase17D-rej-veclit-priv"
    ),
    _fail(
      cliBin("--compiler", comp, "--file", xatPathJoin(d, "bad_9seg_mod.aln"), "--bin", badOut),
      ("Module error")(),
      "Phase17D-rej-9seg-mod"
    ),
    _fail(
      cliBin("--compiler", comp, "--file", xatPathJoin(d, "bad_legacy_ext.aln"), "--bin", badOut),
      ("Module error")("not found"),
      "Phase17D-rej-legacy-lisp-ext"
    ),
    _fail(
      cliBin("--compiler", comp, "--file", xatPathJoin(d, "ok_symlib_entry.aln"), "--lib-dir", xatPathJoin(d, "sym_libs"), "--bin", badOut),
      ("Security error")("symlink"),
      "Phase17D-rej-symlink-libdir"
    ),
    _fail(
      cliBin("--compiler", comp, "--file", xatPathJoin(xatPathJoin(d, "sym_entry"), "main.aln"), "--bin", badOut),
      ("Security error")("symlink"),
      "Phase17D-rej-symlink-entrydir"
    ),
    _fail(
      cliBin("--compiler", comp, "--file", xatPathJoin(rentry, "main.aln"), "--auto-xao", "--shake", "--bin", badOut),
      ("does not support --shake")(),
      "Phase17D-rej-autoxao-shake"
    ),
    _fail(
      cliBin("--compiler", comp, "--file", xatPathJoin(rentry, "main.aln"), "--auto-xao", "--target", "aarch64-linux", "--acr", "--bin", badOut),
      "--acr"("x86-64-linux only"),
      "Phase17D-rej-autoxao-a64-acr"
    ),
    _fail(
      cliBin("--compiler", comp, "--file", xatPathJoin(rentry, "main.aln"), "--auto-xao", "--trace", "*", "--bin", badOut),
      ("does not support --trace")(),
      "Phase17D-rej-autoxao-trace"
    )
  );
}

/** Return the Phase 18F frontend fixture exercising builtin `parse-lisp` (AOT/JIT/sandbox fuel/mem/AST bounds), dup-param/case/let, and stdlib redef. */
export function xatFeSrc(): unknown {
  return stringJoin(
    [
      "(def fe-mk (n acc) (if (<= n 0) acc (fe-mk (- n 1) (cat acc \"(a b c) \"))))",
      "(def fe-nest (n acc) (if (<= n 0) acc (fe-nest (- n 1) (cat \"(\" (cat acc \")\")))))",
      "(def fe-ok () (let* ((a 1) (a (+ a 1))) (case a (1 'one) ((2 3) 'two) (else 'other))))",
      "(def fe-parse-run () !try",
      "  (list",
      "    (parse-lisp \"(1 2)\")",
      "    (parse-lisp \"; c\\n x 'y ''z -5 NIL T Foo\")",
      "    (parse-lisp \"(1 . 2) #(1 #(3) a) '() ()\")",
      "    (parse-lisp \"\")",
      "    (parse-lisp \"(a \\\"s\\\\n\\\" 'b)\")",
      "    (format-sexp (parse-lisp \"(a (b \\\"c\\\") 'd #(1 2))\"))",
      "    (equal (format-sexp (parse-lisp \"(def f (x) (+ x 1)) 'q #(1 2)\")) \"((def f (x) (+ x 1)) 'q #(1 2))\")",
      "    (xa-try (lambda () (parse-lisp \")\")))",
      "    (xa-try (lambda () (parse-lisp \"(1 2\")))",
      "    (xa-try (lambda () (parse-lisp \"'\")))",
      "    (xa-try (lambda () (parse-lisp \"(a ')\")))",
      "    (xa-try (lambda () (parse-lisp \"\\\"abc\")))",
      "    (xa-try (lambda () (parse-lisp \"#(1 . 2)\")))",
      "    (fe-ok)))",
      "(def fe-sandbox-run () !jit",
      "  (list",
      "    (xa-jit-sandbox '((def f (s) (parse-lisp s))) \"f\" (list \"(def g (x) (+ x 1))\") \"none\" 1048576 100000)",
      "    (xa-jit-sandbox '((def f (s) (parse-lisp s))) \"f\" (list \")\") \"none\" 1048576 100000)",
      "    (xa-jit-sandbox '((def f (s) (parse-lisp s))) \"f\" (list (fe-mk 2000 \"\")) \"none\" 1048576 3000)",
      "    (xa-jit-sandbox '((def f (s) (parse-lisp s))) \"f\" (list (cat \";\" (fe-mk 500 \"\"))) \"none\" 1048576 1000)",
      "    (xa-jit-sandbox '((def f (s) (len (parse-lisp s)))) \"f\" (list (fe-mk 2000 \"\")) \"none\" 4096 10000000)",
      "    (xa-jit-sandbox '((def f (s) (len (parse-lisp s)))) \"f\" (list (fe-mk 2000 \"\")) \"none\" 8000000 10000000)",
      "    (let ((forms (parse-lisp \"(def g (x) (+ x 1))\"))) (xa-jit-sandbox forms \"g\" (list 41) \"none\" 1048576 100000))",
      "    (xa-jit-sandbox (parse-lisp (cat \"(def g (x) \" (cat (fe-nest 300 \"x\") \")\"))) \"g\" (list 41) \"none\" 1048576 100000)",
      "    (xa-jit-sandbox-isolated '((def f (s) (parse-lisp s))) \"f\" (list \"(1 2 #(3))\") \"none\" 1048576 100000)",
      "    (xa-jit-sandbox '((def f (x x) x)) \"f\" (list 1 2) \"none\" 1048576 100000)",
      "    (xa-jit-sandbox '((def f (x) (case x (1 2) (1 3) (else 0)))) \"f\" (list 1) \"none\" 1048576 100000)",
      "    (xa-jit-sandbox '((def f (x) (let ((a 1) (a x)) a))) \"f\" (list 1) \"none\" 1048576 100000)",
      "    (xa-jit-sandbox '((def xa-std-parse-lisp (s) 1) (def f () 5)) \"f\" nil \"none\" 1048576 100000)))"
    ],
    "\n"
  );
}

/** Return expected output for `fe-parse-run` covering valid syntax and 6 malformed parse error diagnostics. */
export function xatFeParseExp(): unknown {
  return "(((1 2)) (x 'y ''z -5 nil t foo) ((1 . 2) #(1 #(3) a) 'nil nil) nil ((a \"s\\n\" 'b)) \"((a (b \\\"c\\\") 'd #(1 2)))\" t #(err \"Unexpected ')'\") #(err \"Unclosed '(' or '#(' or dangling quote\") #(err \"Unclosed '(' or '#(' or dangling quote\") #(err \"Dangling quote before ')'\") #(err \"Unterminated string literal\") #(err \"Dotted pair syntax not allowed inside vector literal\") two)";
}

/** Return expected output for `fe-sandbox-run` covering sandbox `parse-lisp`, limits, duplicates, and stdlib redefinition blocks. */
export function xatFeSandboxExp(): unknown {
  return "(#(ok ((def g (x) (+ x 1)))) #(err \"Unexpected ')'\") #(err \"Sandbox fuel limit exceeded\") #(err \"Sandbox fuel limit exceeded\") #(err \"Sandbox memory limit exceeded\") #(ok 2000) #(ok 42) #(err \"Sandbox source too large (list nesting > 256, > 2048 elements per list or > 10000 in total)\") #(ok ((1 2 #(3)))) #(err \"Duplicate parameter x in f\") #(err \"Duplicate case key 1\") #(err \"Duplicate binding a in let\") #(err \"Sandbox forbids redefining stdlib/internal functions\"))";
}

/** Return 18 compile-time rejection cases for reserved `xa-std-*` redefinitions and duplicate parameters, `case` keys, and `let` bindings. */
export function xatFeRejectCases(): unknown {
  return [
    [
      "fe_rej_stdredef",
      "(def xa-std-parse-lisp () 1)\n(def t () 5)\n",
      null,
      ["Reserved internal name", "xa-std-parse-lisp"],
      "Phase18F-rej-stdlib-hook-redef"
    ],
    [
      "fe_rej_stdpartial",
      "(def xa-std-fmt-loop (a b c d e) 1)\n(def t () 5)\n",
      ["-O2"],
      ["Reserved internal name", "xa-std-fmt-loop"],
      "Phase18F-rej-stdlib-partial-redef"
    ],
    [
      "fe_rej_stdother",
      "(def xa-std-zzz-new () 1)\n(def t () 5)\n",
      null,
      ["Reserved internal name", "xa-std-zzz-new"],
      "Phase18F-rej-stdlib-prefix"
    ],
    [
      "fe_rej_dupparam",
      "(def f (x x) x)\n(def t () (f 1 2))\n",
      null,
      ["Duplicate parameter x in f"],
      "Phase18F-rej-dup-param"
    ],
    [
      "fe_rej_dupparam_ci",
      "(def f (a b A) a)\n",
      null,
      ["Duplicate parameter a in f"],
      "Phase18F-rej-dup-param-case"
    ],
    [
      "fe_rej_duptyped",
      "(def f ((x i64) (x i64)) x)\n",
      null,
      ["Duplicate parameter x in f"],
      "Phase18F-rej-dup-typed-param"
    ],
    [
      "fe_rej_dupdefm",
      "(def- g (a b a) a)\n(def f () (g 1 2 3))\n",
      null,
      ["Duplicate parameter a in g"],
      "Phase18F-rej-dup-def-minus"
    ],
    [
      "fe_rej_duplam",
      "(def f () ((lambda (y z y) y) 1 2 3))\n",
      null,
      ["Duplicate parameter y in lambda"],
      "Phase18F-rej-dup-lambda"
    ],
    [
      "fe_rej_dupbind",
      "(def f () (bind (a b a) (values 1 2 3) a))\n",
      null,
      ["Duplicate variable a in bind"],
      "Phase18F-rej-dup-bind"
    ],
    [
      "fe_rej_dupmvlet",
      "(def f () (mv-let (a a) (values 1 2) a))\n",
      null,
      ["Duplicate variable a in mv-let"],
      "Phase18F-rej-dup-mvlet"
    ],
    [
      "fe_rej_dupcase",
      "(def f (x) (case x (1 (quote a)) (1 (quote b)) (else 0)))\n",
      null,
      ["Duplicate case key 1"],
      "Phase18F-rej-dup-case-num"
    ],
    [
      "fe_rej_dupcase_l",
      "(def f (x) (case x ((1 2) 7) ((3 2) 8) (else 0)))\n",
      ["-O2"],
      ["Duplicate case key 2"],
      "Phase18F-rej-dup-case-keylist"
    ],
    [
      "fe_rej_dupcase_d",
      "(def f (x) (case x (1 1) (2 2) (3 3) (4 4) (5 5) (6 6) (7 7) (8 8) (3 9) (else 0)))\n",
      null,
      ["Duplicate case key 3"],
      "Phase18F-rej-dup-case-jumptable"
    ],
    [
      "fe_rej_dupcase_y",
      "(def f (x) (case x (aa 1) (bb 2) (AA 3) (else 0)))\n",
      null,
      ["Duplicate case key aa"],
      "Phase18F-rej-dup-case-symbol"
    ],
    [
      "fe_rej_dupcase_s",
      "(def f (x) (case x (\"k\" 1) (\"j\" 2) (\"k\" 3) (else 0)))\n",
      null,
      ["Duplicate case key k"],
      "Phase18F-rej-dup-case-string"
    ],
    [
      "fe_rej_dupcase_h",
      "(def f (x) (case x (1 1) (1000000 2) (5000000000 3) (1000000 4) (else 0)))\n",
      null,
      ["Duplicate case key 1000000"],
      "Phase18F-rej-dup-case-sparse"
    ],
    [
      "fe_rej_duplet",
      "(def f () (let ((a 1) (b 2) (a 3)) a))\n",
      null,
      ["Duplicate binding a in let"],
      "Phase18F-rej-dup-let"
    ],
    [
      "fe_rej_duplet_t",
      "(def f () (let (((a i64) 1) (a 2)) a))\n",
      null,
      ["Duplicate binding a in let"],
      "Phase18F-rej-dup-let-typed"
    ]
  ];
}

/** Return one of 3 duplicate-param/case/let fixtures used to verify `--jit-aln` rejection parity. */
export function xatFeJitRejectSrc(n: unknown): unknown {
  if (al_equal(n, 1n)) {
    return "(def fe-bad-param (x x) x)\n";
  } else if (al_equal(n, 2n)) {
    return "(def fe-bad-case (x) (case x (1 2) (1 3) (else 0)))\n";
  } else {
    return "(def fe-bad-let () (let ((a 1) (a 2)) a))\n";
  }
}

/** Phase 18F: verify `parse-lisp` and duplicate/reserved-name rejections across AOT, JIT, sandbox, GC64K, CLI, and `--eval-fast`. */
/** @caps (!io !fs !exec) */
export function xatCheckFrontendFixes(cliBin: unknown, comp: unknown, td: unknown): unknown {
  const lp = xatPathJoin(td, "fe_front.aln");
  const jp1 = xatPathJoin(td, "fe_jitrej1.aln");
  const jp2 = xatPathJoin(td, "fe_jitrej2.aln");
  const jp3 = xatPathJoin(td, "fe_jitrej3.aln");
  const pe = xatFeParseExp();
  const se = xatFeSandboxExp();
  return xatBindErr(
    ep(gc),
    xatP14CheckParity(
      comp,
      td,
      "fe_front",
      xatFeSrc(),
      "fe-parse-run",
      pe,
      null,
      "Phase18F-parse-lisp-AOT"
    ),
    (() => {
      const _w = [
        writeFile(jp1, xatFeJitRejectSrc(1n)),
        writeFile(jp2, xatFeJitRejectSrc(2n)),
        writeFile(jp3, xatFeJitRejectSrc(3n))
      ];
      return xatChecks(
        xatCmdCallOk(comp, "--jit-aln", lp, "fe-parse-run", pe, "Phase18F parse-lisp JIT"),
        _exact(
          comp("--gc-size", "65536", "--jit-aln", lp, "--call", "fe-parse-run"),
          pe,
          "Phase18F parse-lisp JIT GC64K"
        ),
        xatCmdCallOk(
          comp,
          "--jit-aln",
          lp,
          "fe-sandbox-run",
          se,
          "Phase18F sandbox parse-lisp+dup+std-redef"
        ),
        _exact(
          comp("--gc-size", "65536", "--jit-aln", lp, "--call", "fe-sandbox-run"),
          se,
          "Phase18F sandbox GC64K"
        ),
        _fail(
          comp("--jit-aln", jp1, "--call", "fe-bad-param"),
          ("Duplicate parameter x in fe-bad-param")(),
          "Phase18F JIT rej dup param"
        ),
        _fail(
          comp("--jit-aln", jp2, "--call", "fe-bad-case"),
          ("Duplicate case key 1")(),
          "Phase18F JIT rej dup case"
        ),
        _fail(
          comp("--jit-aln", jp3, "--call", "fe-bad-let"),
          ("Duplicate binding a in let")(),
          "Phase18F JIT rej dup let"
        ),
        xatCheckCliRejectsLoop(cliBin, comp, td, xatFeRejectCases()),
        xatCheckFrontendEvalfast(cliBin, comp, td)
      );
    })()
  );
}

/** Verify the warm compile daemon's `--eval-fast` enforces duplicate checks and exposes `parse-lisp` cleanly. */
/** @caps (!fs !exec) */
export function xatCheckFrontendEvalfast(cliBin: unknown, comp: unknown, td: unknown): unknown {
  const ddir = xatPathJoin(td, "fe_daemon");
  const _mk = sysMkdir(ddir);
  return al_or(
    xatExpectOkTokens(
      [cliBin, "--compiler", comp, "--daemon-start", "--daemon-dir", ddir, "--json"],
      ["\"ok\":true"],
      "Phase18F daemon-start"
    ),
    () => (() => {
      const eBody = xatChecks(
        _failOut(
          cliBin("--eval-fast", "(def f (x x) x)", "--run", "f", "--args", "(1 2)", "--daemon-dir", ddir, "--json"),
          "\"ok\":false"("Duplicate parameter x in f"),
          "Phase18F --eval-fast dup param"
        ),
        _failOut(
          cliBin("--eval-fast", "(def f (x) (case x (1 2) (1 3) (else 0)))", "--run", "f", "--args", "(1)", "--daemon-dir", ddir, "--json"),
          "\"ok\":false"("Duplicate case key 1"),
          "Phase18F --eval-fast dup case"
        ),
        _ok(
          cliBin("--eval-fast", "(def f (x) (parse-lisp x))", "--run", "f", "--args", "(\"(a #(1 2))\")", "--daemon-dir", ddir, "--json"),
          "\"ok\":true"("((a #(1 2)))"),
          "Phase18F --eval-fast parse-lisp"
        ),
        _failOut(
          cliBin("--eval-fast", "(def f (x) (parse-lisp x))", "--run", "f", "--args", "(\")\")", "--daemon-dir", ddir, "--json"),
          "\"ok\":false"("Unexpected"),
          "Phase18F --eval-fast parse-lisp malformed"
        )
      );
      const eStop = xatExpectOkTokens(
        [cliBin, "--daemon-stop", "--daemon-dir", ddir, "--json"],
        ["\"ok\":true"],
        "Phase18F daemon-stop"
      );
      if ((!(eBody === null))) {
        return eBody;
      } else {
        return eStop;
      }
    })()
  );
}

/** Compiles each negative contract-type fixture both with and without `--check-contracts` at `-O1` and `-O2`. */
/** @caps (!io !fs !exec) */
export function xatCheckUniqueContractTypesLoop(cli: unknown, comp: unknown, td: unknown, cases: unknown): unknown {
  if ((cases === null)) {
    return null;
  } else {
    const c = head(cases);
    const nm = nth(0n, c);
    const src = nth(1n, c);
    const tok = nth(2n, c);
    const lp = xatPutFile(td, ("n4_ct_" + nm + ".aln"), src);
    const bp = xatPathJoin(td, ("n4_ct_" + nm + "_bin"));
    return al_or(
      xatChecks(
        _fail(
          cli("--compiler", comp, "--file", lp, "-O1", "--bin", bp),
          ("Type error")(tok),
          ("Phase18B contract type " + nm + " -O1")
        ),
        _fail(
          cli("--compiler", comp, "--file", lp, "-O1", "--check-contracts", "--bin", bp),
          ("Type error")(tok),
          ("Phase18B contract type " + nm + " -O1 --check-contracts")
        ),
        _fail(
          cli("--compiler", comp, "--file", lp, "-O2", "--check-contracts", "--bin", bp),
          ("Type error")(tok),
          ("Phase18B contract type " + nm + " -O2 --check-contracts")
        )
      ),
      () => xatCheckUniqueContractTypesLoop(cli, comp, td, tail(cases))
    );
  }
}

/** Verifies `--check-contracts` preserves parameterized `(!vec T)`/`(!map K V)` and gradual `!T` static types. */
/** @caps (!io !fs !exec) */
export function xatCheckUniqueContractTypes(cfg: unknown, td: unknown): unknown {
  const cli = (cfg.get("cli") ?? null);
  const comp = (cfg.get("compiler") ?? null);
  const cases = [
    [
      "bad_map",
      "(def bad-map ((m (!map str i64))) -> (!map str i64) (ensures (= (map-get m \"a\") 10)) (map-put m 123 \"wrong\"))\n(def main () (bad-map (map-put (make-map) \"a\" 10)))\n",
      "expected str, got i64"
    ],
    [
      "bad_vec",
      "(def bad-vec ((v (!vec i64))) -> (!vec i64) (requires (> (vec-len v) 0)) (ensures (> (vec-len v) 0)) (vec-set v 0 \"not-an-int\"))\n(def main () (bad-vec (vec 1 2)))\n",
      "expected i64, got str"
    ],
    [
      "bad_f64_box",
      "(def bad-f64-box ((v (!vec f64))) -> (!vec f64) (requires (> (vec-len v) 0)) (ensures (> (vec-len v) 0)) (vec-set v 0 \"not-a-float\"))\n(def main () (+ (vec-ref (bad-f64-box (vec 1.5 2.5)) 0) 1.0))\n",
      "expected f64, got str"
    ],
    [
      "bad_read",
      "(def needs-str ((s str)) -> i64 (len s))\n(def bad-read ((v (!vec i64))) -> (!vec i64) (requires (> (vec-len v) 0)) (ensures (> (vec-len v) 0)) (let ((_ (needs-str (vec-ref v 0)))) (vec-set v 0 1)))\n(def main () (bad-read (vec 1 2)))\n",
      "expected str, got i64"
    ],
    [
      "bad_poly_ret",
      "(def (first-elem a) ((v (vec a))) -> a (vec-ref v 0))\n(def bad-poly-ret ((v (!vec i64))) -> str (requires (> (vec-len v) 0)) (ensures (> (vec-len v) 0)) (first-elem (vec-set v 0 1)))\n(def main () (bad-poly-ret (vec 1 2)))\n",
      "expected str, got i64"
    ],
    [
      "bad_gradual",
      "(def bad-gradual ((v !i64-vec)) -> !i64-vec (requires (> (i64-vec-len v) 0)) (ensures (> (i64-vec-len v) 0)) (let ((_ (f64-vec-len v))) (i64-vec-set v 0 1)))\n(def main () (bad-gradual (i64-vec-make 1 1)))\n",
      "expected f64-vec, got i64-vec"
    ]
  ];
  return xatCheckUniqueContractTypesLoop(cli, comp, td, cases);
}

/** Run each pre-state regression with runtime checks and assert both value and failure precedence. */
/** @caps (!io !fs !exec) */
export function xatCheckUniqueContractOrder(cfg: unknown, td: unknown, modes: unknown): unknown {
  if ((modes === null)) {
    return null;
  } else {
    const mode = head(modes);
    const flags = tail(mode);
    const cli = (cfg.get("cli") ?? null);
    const comp = (cfg.get("compiler") ?? null);
    const srcDir = (cfg.get("dir") ?? null);
    const lp = xatPathJoin(
      (al_equal(srcDir, "src") ? "." : xatDirname(srcDir)),
      "tests/n4_unique_contract_order.aln"
    );
    const bp = xatPathJoin(td, ("n4_contract_" + head(mode)));
    const label = ("Phase18B unique contract order " + head(mode));
    return al_or(
      xatExpectOkTokens(
        append([cli, "--compiler", comp, "--file", lp, "--check-contracts", "--bin", bp], flags),
        ["Built"],
        (label + " build")
      ),
      () => (() => {
        const okErr = xatExpectOkExact([bp, "--call", "main"], "(#(err \"empty input\") 7 11 0 11 7 8 5 99 21)", label);
        const badErr = xatExpectFailTokens([bp, "--call", "bad"], ["Contract violation: ensures in check-first"], label);
        return (
          al_truthy(okErr)
            ? okErr
            : (al_truthy(badErr) ? badErr : xatCheckUniqueContractOrder(cfg, td, tail(modes)))
        );
      })()
    );
  }
}

/** Phase 18: run generics (18A), inline refinements (18B), deep `match` (18C), modules/imports (18D), and frontend/parser fixes (18F). */
/** @caps (!io !fs !exec) */
export function xatRunPhase18(cfg: unknown, td: unknown): unknown {
  const t0 = sysTimeNs();
  const comp = (cfg.get("compiler") ?? null);
  const cliBin = (cfg.get("cli") ?? null);
  const linkerBin = (cfg.get("linker") ?? null);
  return al_or(
    xatCheckP17a(cliBin, comp, td),
    () => al_or(
      xatCheckP17b(cliBin, comp, td),
      () => al_or(
        xatCheckUniqueContractOrder(cfg, td, [["o1", "-O1"], ["o2", "-O2"]]),
        () => al_or(
          xatCheckUniqueContractTypes(cfg, td),
          () => al_or(
            xatCheckP17c(cliBin, comp, td),
            () => xatBindErr(
              e17d1(_g1),
              xatP14CheckParity(
                comp,
                td,
                "p17d_single",
                xatP17dSingleSrc(),
                "p17d-single-run",
                "(10 41 7)",
                true,
                "Phase17D-single-mod"
              ),
              al_or(
                xatCheckP17dMultifile(cliBin, comp, linkerBin, td),
                () => al_or(
                  xatCheckP17dRejects(cliBin, comp, td),
                  () => al_or(
                    xatCheckFrontendFixes(cliBin, comp, td),
                    () => xatPass(
                      t0,
                      "Phase 18",
                      ("generics(Option/Result/Box/nested+5 rejects)+refinements(--check-contracts+OOB+--verify)+" + "deep-match(:when/nested-O1-jtbl/OR+5 rejects)+module/import(single+multi+util.math+diamond+--lib-dir+--auto-xao+14 rejects)+" + "parse-lisp(AOT/JIT/sandbox fuel+mem+AST bounds)+dup-param/let/case/stdlib-redef rejects(AOT/JIT/sandbox/--eval-fast) OK")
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
}

/** Generate a space-separated `i .. n-1` integer sequence for large literal/call fixtures. */
export function xatP19Nums(i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return stringJoin(reverse(acc), " ");
  } else {
    return xatP19Nums(al_wrap((i + 1n)), n, cons(al_str(i), acc));
  }
}

/** Return the Phase 19 parity fixture (quoted/1500-elem `#(...)`, `pvec`, dynamic `f64` matrix vs typed, 1M tail `apply`, `f32-vec` f64 accum, raw i64 struct edges). */
export function xatP19Src(): unknown {
  return stringJoin(
    [
      "(def p19-id (x) x)",
      "(def p19-q1 () '#(1 2))",
      "(def p19-q2 () (quote #(1 (2 3) \"s\")))",
      "(def p19-q3 () (let ((v '#(1 2))) (list v (vec-ref v 1))))",
      "(def p19-q4 () (list '#(1 2) '(a #(3)) (vecp '#(1))))",
      "(def p19-pv-build (i n pv) (if (fx>= i n) pv (p19-pv-build (fx+ i 1) n (pvec-push pv i))))",
      "(def p19-pv () (let ((pv (p19-pv-build 0 100 (pvec-empty)))) (list (pvecp pv) (pvec-len pv) (pvec-ref pv 99) (pvec-ref (pvec-set pv 5 7) 5))))",
      "(def p19-b2s (x) (if x \"T\" \"F\"))",
      "(def p19-row (a b)",
      "  (list (+ a b) (- a b) (* a b) (/ a b)",
      "        (p19-b2s (< a b)) (p19-b2s (> a b)) (p19-b2s (= a b))",
      "        (if (< a b) 1 0) (if (> a b) 1 0) (if (= a b) 1 0)",
      "        (if (< a b) 0 1) (if (> a b) 0 1) (if (= a b) 0 1) (- a b a)))",
      "(def p19-vals () (list (f64 \"1.5\") (f64 \"-2.25\") (f64 \"0\") (f64 \"nan\") (f64 \"inf\") (f64 \"-inf\") (f64 \"-0.0\") (f64 \"1e300\")))",
      "(def p19-rows1 (x ys acc) (if (null ys) (reverse acc) (p19-rows1 x (cdr ys) (cons (p19-row (p19-id x) (p19-id (car ys))) acc))))",
      "(def p19-rows (xs ys acc) (if (null xs) (reverse acc) (p19-rows (cdr xs) ys (cons (p19-rows1 (car xs) ys nil) acc))))",
      "(def p19-trow (a b)",
      "  (list (f64+ a b) (f64- a b) (f64* a b) (f64/ a b)",
      "        (p19-b2s (f64< a b)) (p19-b2s (f64> a b)) (p19-b2s (f64= a b))",
      "        (if (f64< a b) 1 0) (if (f64> a b) 1 0) (if (f64= a b) 1 0)",
      "        (if (f64< a b) 0 1) (if (f64> a b) 0 1) (if (f64= a b) 0 1) (f64- (f64- a b) a)))",
      "(def p19-trows1 (x ys acc) (if (null ys) (reverse acc) (p19-trows1 x (cdr ys) (cons (p19-trow x (car ys)) acc))))",
      "(def p19-trows (xs ys acc) (if (null xs) (reverse acc) (p19-trows (cdr xs) ys (cons (p19-trows1 (car xs) ys nil) acc))))",
      "(def p19-f64-same () (equal (format-sexp (p19-rows (p19-vals) (p19-vals) nil)) (format-sexp (p19-trows (p19-vals) (p19-vals) nil))))",
      "(def p19-f64-dyn () (let ((a (p19-id (f64 \"1.5\"))) (b (p19-id (f64 \"2.5\")))) (list (+ a a) (- a b) (* a b) (/ b a) (< a b) (> a b) (= a a) (- a b a))))",
      "(def p19-f64-mixed () !try",
      "  (list (xa-try (lambda () (+ (p19-id (f64 \"1.5\")) (p19-id 2))))",
      "        (xa-try (lambda () (+ (p19-id 2) (p19-id (f64 \"1.5\")))))",
      "        (xa-try (lambda () (< (p19-id (f64 \"1.5\")) (p19-id 2))))",
      "        (xa-try (lambda () (/ (p19-id 3) (p19-id (f64 \"1.5\")))))",
      "        (xa-try (lambda () (* (f64 \"1.5\") (p19-id 2))))))",
      "(def p19-f64-unsup () !try (let ((a (f64 \"1.5\")) (b (f64 \"2.5\")) (da (p19-id (f64 \"1.5\"))) (db (p19-id (f64 \"2.5\")))) (list (xa-try (lambda () (<= a b))) (xa-try (lambda () (>= a b))) (xa-try (lambda () (- a))) (xa-try (lambda () (<= da db))) (xa-try (lambda () (>= da db))) (xa-try (lambda () (- da))) (xa-try (lambda () (if (<= da db) 1 2))) (xa-try (lambda () (if (>= da db) 1 2))))))",
      "(def p19-ap1 (n) (if (= n 0) 0 (apply p19-ap1 (list (- n 1)))))",
      "(def p19-ap2 (n acc) (if (= n 0) acc (apply p19-ap2 (- n 1) (list (+ acc 1)))))",
      "(def p19-ap3 (f n) (if (= n 0) 0 (funcall f f (- n 1))))",
      "(def p19-ap4 (n) (if (= n 0) 0 (apply (lambda (m) (p19-ap4 m)) (list (- n 1)))))",
      "(def p19-ap5 (n) (cond ((= n 0) 0) (t (let ((g p19-ap5)) (apply g (list (- n 1)))))))",
      "(def p19-tail () (list (p19-ap1 1000000) (p19-ap2 1000000 0) (p19-ap3 p19-ap3 1000000) (p19-ap4 1000000) (p19-ap5 1000000)))",
      "(def p19-f2 (a b) (list a b))",
      "(def p19-f7 (a b c d e f g) (list a b c d e f g))",
      "(def p19-tl (f xs) (apply f xs))",
      "(def p19-tl2 (f a xs) (apply f a xs))",
      "(def p19-apply-vals ()",
      "  (list (p19-tl p19-f2 (list 1 2)) (p19-tl p19-f7 (list 1 2 3 4 5 6 7)) (p19-tl2 p19-f2 1 (list 2)) (p19-tl + (list 1 2 3)) (p19-tl list (list 1 2 3 4 5 6 7 8 9))",
      "        (p19-tl car (list (list 9))) (p19-tl (lambda (x y) (+ x y)) (list 3 4)) (p19-tl2 + 1 (list 2 3)) (p19-tl p19-f2 (cons 1 (cons 2 nil)))))",
      "(def p19-apply-errs () !try",
      "  (list (xa-try (lambda () (p19-tl p19-f2 (list 1))))",
      "        (xa-try (lambda () (p19-tl p19-f2 (list 1 2 3))))",
      "        (xa-try (lambda () (p19-tl p19-f2 (cons 1 2))))",
      "        (xa-try (lambda () (p19-tl 5 (list 1))))",
      "        (xa-try (lambda () (p19-tl p19-f2 5)))",
      "        (xa-try (lambda () (p19-tl2 p19-f2 1 (cons 2 3))))))",
      "(def p19-mkf (n x acc) (if (= n 0) acc (p19-mkf (- n 1) x (cons x acc))))",
      "(def p19-fv (n x) (f32-vec-from-list (p19-mkf n (f64 x) nil)))",
      "(def p19-f32 ()",
      "  (list (f32-vec-dot (p19-fv 3 \"1e30\") (p19-fv 3 \"1e30\")) (f32-vec-dot (p19-fv 7 \"1e30\") (p19-fv 7 \"1e30\"))",
      "        (f32-vec-dot (p19-fv 8 \"1e30\") (p19-fv 8 \"1e30\")) (f32-vec-dot (p19-fv 40 \"1e30\") (p19-fv 40 \"1e30\"))",
      "        (f32-vec-sum (p19-fv 3 \"1e38\")) (f32-vec-sum (p19-fv 9 \"1e38\")) (f32-vec-sum (p19-fv 40 \"1e38\"))",
      "        (f32-vec-dot (p19-fv 40 \"1e-30\") (p19-fv 40 \"1e-30\"))",
      "        (f32-vec-ref (f32-vec-scale (p19-fv 3 \"3e38\") (f64 \"10.0\")) 0) (f32-vec-ref (f32-vec-scale (p19-fv 40 \"3e38\") (f64 \"10.0\")) 39)",
      "        (f32-vec-ref (f32-vec-add (p19-fv 3 \"3e38\") (p19-fv 3 \"3e38\")) 2) (f32-vec-ref (f32-vec-add (p19-fv 40 \"3e38\") (p19-fv 40 \"3e38\")) 39)))",
      "(def p19-f32-mk (n x acc) (if (= n 0) acc (p19-f32-mk (- n 1) (+ x (f64 \"0.37\")) (cons x acc))))",
      "(def p19-f32-ref-dot (a b i n acc) (if (>= i n) acc (p19-f32-ref-dot a b (+ i 1) n (+ acc (* (f32-vec-ref a i) (f32-vec-ref b i))))))",
      "(def p19-f32-ref-sum (a i n acc) (if (>= i n) acc (p19-f32-ref-sum a (+ i 1) n (+ acc (f32-vec-ref a i)))))",
      "(def p19-f32-relok (x y) (if (equal x y) t (< (/ (if (< x y) (- y x) (- x y)) (f64 \"1e-9\")) (if (< x y) y x))))",
      "(def p19-f32-chk (n)",
      "  (let ((a (f32-vec-from-list (p19-f32-mk n (f64 \"1.1\") nil))))",
      "    (and (p19-f32-relok (f32-vec-dot a a) (p19-f32-ref-dot a a 0 n (f64 \"0.0\"))) (p19-f32-relok (f32-vec-sum a) (p19-f32-ref-sum a 0 n (f64 \"0.0\"))))))",
      "(def p19-f32-sweep (n bad) (if (> n 300) bad (p19-f32-sweep (+ n 1) (if (p19-f32-chk n) bad (cons n bad)))))",
      "(def p19-f32-all-lengths () (p19-f32-sweep 0 nil))",
      "(struct p19pi (x i64) (y i64))",
      "(struct p19pm (x i64) (s str))",
      "(def p19-big () 4611686018427387904)",
      "(def p19-p63 () (* 4611686018427387904 2))",
      "(def p19-mn () (- 0 (p19-p63)))",
      "(def p19-mx () (- (p19-p63) 1))",
      "(def p19-raw () !try",
      "  (list (xa-try (lambda () (make-p19pi (p19-id (p19-big)) 1)))",
      "        (xa-try (lambda () (p19pi-with-x (make-p19pi 1 2) (p19-id (p19-big)))))",
      "        (xa-try (lambda () (make-p19pi (p19-id \"a\") 1)))",
      "        (xa-try (lambda () (p19pi-with-x (make-p19pi 1 2) (p19-id \"a\"))))",
      "        (xa-try (lambda () (make-p19pi (p19-id (* (p19-p63) (p19-p63))) 1)))",
      "        (xa-try (lambda () (p19pi-with-x (make-p19pi 1 2) (p19-id (* (p19-p63) (p19-p63))))))",
      "        (xa-try (lambda () (make-p19pm (p19-id (p19-big)) \"s\")))",
      "        (xa-try (lambda () (p19pm-with-x (make-p19pm 1 \"s\") (p19-id (p19-big)))))",
      "        (xa-try (lambda () (make-p19pm (p19-id \"z\") \"s\")))",
      "        (xa-try (lambda () (make-p19pi (p19-id nil) 1)))",
      "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 2) (p19-id nil))))))",
      "(def p19-raw-edges () !try",
      "  (list (xa-try (lambda () (make-p19pi (p19-id (p19-mx)) 1)))",
      "        (xa-try (lambda () (make-p19pi (p19-id (p19-p63)) 1)))",
      "        (xa-try (lambda () (make-p19pi (p19-id (p19-mn)) 1)))",
      "        (xa-try (lambda () (make-p19pi (p19-id (- (p19-mn) 1)) 1)))",
      "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 1) (p19-id (p19-mx)))))",
      "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 1) (p19-id (p19-p63)))))",
      "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 1) (p19-id (p19-mn)))))",
      "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 1) (p19-id (- (p19-mn) 1)))))))",
      ("(def p19-q5 () (vec-len '#(" + xatP19Nums(0n, 1500n, null) + ")))"),
      ("(def p19-q6 () (vec-len #(" + xatP19Nums(0n, 1500n, null) + ")))")
    ],
    "\n"
  );
}

/** Return the Phase 19 sandbox fixture checking vector literals, `pvec`, dynamic `f64`, tail `apply`, and 9 malformed special forms in `xa-jit-sandbox`. */
export function xatP19SbSrc(): unknown {
  return stringJoin(
    [
      "(def p19-sb-call (forms fnn args) !jit (xa-jit-sandbox forms fnn args \"none\" 4194304 10000000))",
      "(def p19-sb () !jit",
      "  (list",
      "    (p19-sb-call '((def f () '#(1 2))) \"f\" nil)",
      "    (p19-sb-call '((def f () (pvec-len (pvec-push (pvec-push (pvec-empty) 1) 2)))) \"f\" nil)",
      "    (p19-sb-call '((def id (x) x) (def f () (let ((a (id (f64 \"1.5\")))) (list (+ a a) (< a a) (- a a a))))) \"f\" nil)",
      "    (p19-sb-call '((def lp (n) (if (= n 0) 7 (apply lp (list (- n 1))))) (def f () (lp 20000))) \"f\" nil)",
      "    (p19-sb-call '((def f () (if))) \"f\" nil)",
      "    (p19-sb-call '((def f () (let))) \"f\" nil)",
      "    (p19-sb-call '((def f () (quote 1 2))) \"f\" nil)",
      "    (p19-sb-call '((def f () (setq 1 2))) \"f\" nil)",
      "    (p19-sb-call '((def f (x) (case x (1 2) (else 3) (else 4)))) \"f\" (list 1))",
      "    (p19-sb-call '((def f () (lambda (x)))) \"f\" nil)",
      "    (p19-sb-call '((def f () (let ((x 1 2)) x))) \"f\" nil)",
      "    (p19-sb-call '((def f () (cond (1 2) 3))) \"f\" nil)",
      "    (p19-sb-call '((def f () (while))) \"f\" nil)))"
    ],
    "\n"
  );
}

/** Return the 18 `(entry-fn expected-output)` pairs for Phase 19 cross-tier verification. */
export function xatP19Calls(): unknown {
  return [
    ["p19-q1", "#(1 2)"],
    ["p19-q2", "#(1 (2 3) \"s\")"],
    ["p19-q3", "(#(1 2) 2)"],
    ["p19-q4", "(#(1 2) (a #(3)) t)"],
    ["p19-q5", "1500"],
    ["p19-q6", "1500"],
    ["p19-pv", "(t 100 99 7)"],
    ["p19-f64-same", "t"],
    ["p19-f64-dyn", "(3.0 -1.0 3.75 1.6666666666666667 t nil t -2.5)"],
    [
      "p19-f64-mixed",
      "(#(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\"))"
    ],
    [
      "p19-f64-unsup",
      "(#(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\"))"
    ],
    ["p19-tail", "(0 1000000 0 0 0)"],
    ["p19-apply-vals", "((1 2) (1 2 3 4 5 6 7) (1 2) 6 (1 2 3 4 5 6 7 8 9) 9 7 6 (1 2))"],
    [
      "p19-apply-errs",
      "(#(err \"Arity mismatch: p19-f2 expects 2 arguments, got 1\\n\") #(err \"Arity mismatch: p19-f2 expects 2 arguments, got 3\\n\") #(err \"apply expects a proper list as its last argument, got integer\\n\") #(err \"Not callable\\n\") #(err \"apply expects a proper list as its last argument, got integer\\n\") #(err \"apply expects a proper list as its last argument, got integer\\n\"))"
    ],
    [
      "p19-f32",
      "(3.000000090284798e+60 7.000000210664529e+60 8.000000240759461e+60 4.0000001203797307e+61 2.9999999040857077e+38 8.999999712257123e+38 3.999999872114277e+39 4.000000025368615e-59 inf inf inf inf)"
    ],
    ["p19-f32-all-lengths", "nil"],
    [
      "p19-raw",
      "(#(ok #(__struct_p19pi 4611686018427387904 1)) #(ok #(__struct_p19pi 4611686018427387904 2)) #(err \"Type error: expected i64, got string\\n\") #(err \"Type error: expected i64, got string\\n\") #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(err \"i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\\n\") #(err \"i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\\n\") #(err \"Type error: expected i64, got string\\n\") #(err \"Type error: expected i64, got nil\\n\") #(err \"Type error: expected i64, got nil\\n\"))"
    ],
    [
      "p19-raw-edges",
      "(#(ok #(__struct_p19pi 9223372036854775807 1)) #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(ok #(__struct_p19pi -9223372036854775808 1)) #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(ok #(__struct_p19pi 1 9223372036854775807)) #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(ok #(__struct_p19pi 1 -9223372036854775808)) #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\"))"
    ]
  ];
}

/** Return the expected output vector for `p19-sb`. */
export function xatP19ExpSb(): unknown {
  return "(#(ok #(1 2)) #(ok 2) #(ok (3.0 nil -1.5)) #(ok 7) #(err \"Malformed if\") #(err \"Malformed let\") #(err \"quote expects 1 arg\") #(err \"setq target must be symbol: 1\") #(err \"Duplicate else clause in case\") #(err \"lambda requires params and body\") #(err \"Invalid let binding: (x 1 2)\") #(err \"Malformed cond clauses\") #(err \"Malformed while\"))";
}

/** Every call runs -O1, -O2, -O1 under a 64 KiB GC, and --jit-aln, and must print exactly the expected text. */
/** @caps !exec */
export function xatP19RunCalls(comp: unknown, bp1: unknown, bp2: unknown, lp: unknown, calls: unknown): unknown {
  if ((calls === null)) {
    return null;
  } else {
    const c = head(calls);
    const fn = head(c);
    const exp = head(tail(c));
    return al_or(
      xatFirstErr(
        [
          xatCallOk(bp1, fn, exp, ("P19 -O1 " + fn)),
          xatCallOk(bp2, fn, exp, ("P19 -O2 " + fn)),
          xatCmdCallOk(bp1, "--gc-size", "65536", fn, exp, ("P19 GC64K " + fn)),
          xatCmdCallOk(comp, "--jit-aln", lp, fn, exp, ("P19 JIT " + fn))
        ]
      ),
      () => xatP19RunCalls(comp, bp1, bp2, lp, tail(calls))
    );
  }
}

/**
 * Names of every builtin in the compiler's builtin tables (xa-builtin-info*), plus the public stdlib functions that
 * ship embedded in every program (pvec-*), as a program that references each one as a value (and calls pmap directly,
 * since pure-by-default forbids first-class pmap). AOT, --jit-aln and the Tier-1 sandbox (every capability granted)
 * must all accept it: a builtin that is missing from one of them fails this test.
 * Scan `xa_comp_mac.aln` for every non-internal builtin name in `xa-builtin-info*`.
 */
export function xatP19CollectNames(txt: unknown, pos: unknown, lim: unknown, acc: unknown): unknown {
  const p = stringFind(txt, "(equal name \"", pos);
  if (((p < 0n) || (p >= lim))) {
    return reverse(acc);
  } else {
    const s = al_wrap((p + 13n));
    const q = stringFind(txt, "\"", s);
    const nm = al_sub(txt, s, q);
    return xatP19CollectNames(txt, al_wrap((q + 1n)), lim, (((al_len(nm) >= 2n) && al_equal(al_sub(nm, 0n, 2n), "__")) ? acc : cons(nm, acc)));
  }
}

/** Scan `xa_stdlib_embed.aln` for every public embedded stdlib function name (e.g., `pvec-*`). */
export function xatP19CollectStd(txt: unknown, pos: unknown, acc: unknown): unknown {
  const p = stringFind(txt, "`defun ", pos);
  if ((p < 0n)) {
    return reverse(acc);
  } else {
    const s = al_wrap((p + 7n));
    const q = stringFind(txt, " ", s);
    const nm = al_sub(txt, s, q);
    return xatP19CollectStd(txt, q, (
      ((stringFind(nm, "\"", 0n) >= 0n) ||
        ((al_len(nm) >= 3n) && al_equal(al_sub(nm, 0n, 3n), "xa-")))
        ? acc
        : cons(nm, acc)
    ));
  }
}

/** Generate a program referencing every discovered builtin and embedded stdlib function to check availability. */
export function xatP19BuiltinDefs(names: unknown, caps: unknown, i: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const nm = head(names);
    const form = (al_equal(nm, "pmap") ? ("(def pb" + al_str(i) + " () " + caps + " (if (fx= (len \"a\") 0) (pmap (lambda (x) x) nil) 1))") : (al_equal(nm, "pmap-vec") ? ("(def pb" + al_str(i) + " () " + caps + " (if (fx= (len \"a\") 0) (pmap-vec (lambda (x) x) (vec)) 1))") : (al_equal(nm, "pfold") ? ("(def pb" + al_str(i) + " () " + caps + " (if (fx= (len \"a\") 0) (pfold (lambda (x) x) (lambda (a b) a) 0 nil) 1))") : ("(def pb" + al_str(i) + " () " + caps + " (let ((f " + nm + ")) 1))"))));
    return xatP19BuiltinDefs(tail(names), caps, al_wrap((i + 1n)), cons(form, acc));
  }
}

/** Group probe call strings `xs` into balanced `(+ ...)` chunks of up to 32 items so `pb-all` stays within the sandbox quadratic `+` budget. */
export function xatP19ChunkSum(xs: unknown, cur: unknown, cnt: bigint, groups: unknown): unknown {
  if ((xs === null)) {
    const gs = ((cur === null) ? groups : cons(("(+ " + stringJoin(reverse(cur), " ") + ")"), groups));
    if ((pairp(gs) && (tail(gs) === null))) {
      return head(gs);
    } else {
      return ("(+ " + stringJoin(reverse(gs), " ") + ")");
    }
  } else if ((cnt >= 32n)) {
    return xatP19ChunkSum(xs, null, 0n, cons(("(+ " + stringJoin(reverse(cur), " ") + ")"), groups));
  } else {
    return xatP19ChunkSum(tail(xs), cons(head(xs), cur), al_wrap((cnt + 1n)), groups);
  }
}

/** Generate `pb-all` summing all generated builtin-reference probes so every entry is compiled and reachable. */
export function xatP19BuiltinSum(n: unknown, caps: unknown, i: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return ("(def pb-all () " + caps + " " + xatP19ChunkSum(reverse(acc), null, 0n, null) + ")");
  } else {
    return xatP19BuiltinSum(n, caps, al_wrap((i + 1n)), cons(("(pb" + al_str(i) + ")"), acc));
  }
}

/** Filter out `xa-jit-*` names for the Tier-1 sandbox parity check (since sandboxes can never hold `!jit`). */
export function xatP19DropJit(names: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    return xatP19DropJit(tail(names), (
      ((al_len(head(names)) >= 6n) && al_equal(al_sub(head(names), 0n, 6n), "xa-jit"))
        ? acc
        : cons(head(names), acc)
    ));
  }
}

/**
 * Drop `!ffi` foreign-memory and raw-pointer FD builtins (every `ffi-*` except pure `ffi-null-ptr`/`ffi-ptr-null?`,
 * plus `sys-fd-*-ptr`): the Tier-1 sandbox never grants `!ffi`, so Phase 19 checks non-`!ffi` builtins there.
 */
export function xatP19DropFfi(names: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const nm = head(names);
    return xatP19DropFfi(tail(names), (
      (((al_len(nm) >= 4n) &&
          al_equal(al_sub(nm, 0n, 4n), "ffi-") &&
          (!(al_equal(nm, "ffi-null-ptr"))) &&
          (!(al_equal(nm, "ffi-ptr-null?")))) ||
        al_equal(nm, "sys-fd-read-ptr") ||
        al_equal(nm, "sys-fd-read-exact-ptr") ||
        al_equal(nm, "sys-fd-write-ptr"))
        ? acc
        : cons(nm, acc)
    ));
  }
}

/** Verify every compiler builtin and embedded stdlib function is resolvable in AOT, `--jit-aln`, and the Tier-1 sandbox. */
/** @caps (!fs !exec) */
export function xatP19BuiltinParity(cfg: unknown, cliBin: unknown, comp: unknown, td: unknown): unknown {
  const dir = (cfg.get("dir") ?? null);
  const anal = readFile(xatPathJoin(dir, "xa_comp_mac.aln"));
  const emb = readFile(xatPathJoin(dir, "xa_stdlib_embed.aln"));
  const a = stringFind(anal, "(def xa-builtin-info-a", 0n);
  const z = stringFind(anal, "(def xa-builtin-arity-range", 0n);
  const names = xatP19DropFfi(append(xatP19CollectNames(anal, a, z, null), xatP19CollectStd(emb, 0n, null)), null);
  const n = al_len(names);
  const sbnames = xatP19DropJit(names, null);
  const nsb = al_len(sbnames);
  const capsAll = "(!io !fs !net !exec !actors !jit !try !dyn)";
  const capsSb = "(!io !fs !net !exec !actors !try !dyn)";
  const lp = xatPathJoin(td, "p19_builtins.aln");
  const lps = xatPathJoin(td, "p19_builtins_sb.aln");
  const bp = xatPathJoin(td, "p19_builtins_elf");
  const src = stringJoin(
    append(xatP19BuiltinDefs(names, capsAll, 0n, null), [xatP19BuiltinSum(n, capsAll, 0n, null)]),
    "\n"
  );
  const srcs = stringJoin(
    append(xatP19BuiltinDefs(sbnames, capsSb, 0n, null), [xatP19BuiltinSum(nsb, capsSb, 0n, null)]),
    "\n"
  );
  if (((a < 0n) || (z < a) || (n < 150n))) {
    return ("Phase19 builtin-name scan failed (found " + al_str(n) + " names)");
  } else {
    writeFile(lp, src);
    writeFile(lps, srcs);
    return al_or(
      xatCompileElf(comp, "xa-compile-air-m4b-elf-packed", lp, bp, "Phase19 builtin parity"),
      () => xatFirstErr(
        [
          xatCallOk(bp, "pb-all", al_str(n), "Phase19 builtin parity AOT"),
          xatCmdCallOk(comp, "--jit-aln", lp, "pb-all", al_str(n), "Phase19 builtin parity --jit-aln"),
          xatExpectOkExact(
            [
              cliBin,
              "--compiler",
              comp,
              "--jit-aln",
              lps,
              "--sandbox",
              "--caps",
              "io,fs-ro,fs-rw,net,exec,actors,try",
              "--run",
              "pb-all",
              "--max-steps",
              "100000000"
            ],
            al_str(nsb),
            "Phase19 builtin parity sandbox"
          )
        ]
      )
    );
  }
}

/** Return 29 malformed special-form cases (`if`, `let`, `quote`, `setq`, `lambda`, `while`, `case`, `cond`, `bind`, `defvar`, `match`, dotted args, `return-val`). */
export function xatP19RejectCases(): unknown {
  return [
    ["p19r_if0", "(def f () (if))\n", null, ["Malformed if"], "Phase19-rej-if0"],
    ["p19r_if1", "(def f () (if 1))\n", ["-O2"], ["Malformed if"], "Phase19-rej-if1"],
    ["p19r_if4", "(def f () (if 1 2 3 4))\n", null, ["Malformed if"], "Phase19-rej-if4"],
    ["p19r_let0", "(def f () (let))\n", null, ["Malformed let"], "Phase19-rej-let0"],
    ["p19r_letnb", "(def f () (let ((x 1))))\n", null, ["Malformed let"], "Phase19-rej-let-nobody"],
    [
      "p19r_letb",
      "(def f () (let ((x 1 2)) x))\n",
      null,
      ["Invalid let binding: (x 1 2)"],
      "Phase19-rej-let-binding"
    ],
    [
      "p19r_letsb",
      "(def f () (let* ((1 2)) 3))\n",
      null,
      ["Invalid let* binding: (1 2)"],
      "Phase19-rej-let*-binding"
    ],
    ["p19r_quote0", "(def f () (quote))\n", null, ["quote expects 1 arg"], "Phase19-rej-quote0"],
    ["p19r_quote2", "(def f () (quote 1 2))\n", ["-O2"], ["quote expects 1 arg"], "Phase19-rej-quote2"],
    ["p19r_setq0", "(def f () (setq))\n", null, ["Malformed setq"], "Phase19-rej-setq0"],
    [
      "p19r_setq12",
      "(def f () (setq 1 2))\n",
      null,
      ["setq target must be symbol: 1"],
      "Phase19-rej-setq-target"
    ],
    ["p19r_setq3", "(def f () (setq x 1 2))\n", null, ["Malformed setq"], "Phase19-rej-setq3"],
    [
      "p19r_lam",
      "(def f () (lambda (x)))\n",
      null,
      ["lambda requires params and body"],
      "Phase19-rej-lambda-nobody"
    ],
    [
      "p19r_lamp",
      "(def f () (lambda x 1))\n",
      null,
      ["Malformed argument list"],
      "Phase19-rej-lambda-params"
    ],
    ["p19r_while", "(def f () (while))\n", null, ["Malformed while"], "Phase19-rej-while"],
    ["p19r_case0", "(def f () (case))\n", null, ["case requires a key expression"], "Phase19-rej-case0"],
    [
      "p19r_casee2",
      "(def f (x) (case x (1 2) (else 3) (else 4)))\n",
      null,
      ["Duplicate else clause in case"],
      "Phase19-rej-case-else-else"
    ],
    [
      "p19r_caset",
      "(def f (x) (case x (t 3) (else 4)))\n",
      ["-O2"],
      ["Duplicate else clause in case"],
      "Phase19-rej-case-t-else"
    ],
    [
      "p19r_casecl",
      "(def f (x) (case x (1 2) 3))\n",
      null,
      ["Malformed case clauses"],
      "Phase19-rej-case-clause"
    ],
    ["p19r_cond0", "(def f () (cond ()))\n", null, ["Empty cond clause"], "Phase19-rej-cond-empty"],
    [
      "p19r_condc",
      "(def f () (cond (1 2) 3))\n",
      null,
      ["Malformed cond clauses"],
      "Phase19-rej-cond-clause"
    ],
    [
      "p19r_bind",
      "(def f () (bind (a b) (values 1 2)))\n",
      null,
      ["mv-let requires vars, producer, and body"],
      "Phase19-rej-bind-nobody"
    ],
    [
      "p19r_defvar",
      "(defvar x)\n(def f () 1)\n",
      null,
      ["defvar requires name and value"],
      "Phase19-rej-defvar"
    ],
    [
      "p19r_match",
      "(def f () (match))\n",
      null,
      ["match requires a scrutinee expression"],
      "Phase19-rej-match"
    ],
    [
      "p19r_matchc",
      "(def f () (match 1 3))\n",
      null,
      ["Malformed match clauses"],
      "Phase19-rej-match-clause"
    ],
    [
      "p19r_dot",
      "(def f () (if 1 2 . 3))\n",
      null,
      ["Malformed if: improper argument list"],
      "Phase19-rej-improper-args"
    ],
    [
      "p19r_vecdot",
      "(def f () (__xa_vec_lit 1 . 2))\n",
      null,
      ["Malformed vector literal"],
      "Phase19-rej-veclit-improper"
    ],
    [
      "p19r_qvecdot",
      "(def f () '(__xa_vec_lit . 1))\n",
      null,
      ["Malformed vector literal"],
      "Phase19-rej-qveclit-improper"
    ],
    [
      "p19r_retv",
      "(def f () (return-val 1 2))\n",
      null,
      ["return-val expects at most 1 arg"],
      "Phase19-rej-return-val"
    ]
  ];
}

/** Return one of 3 malformed special-form fixtures for `--jit-aln` rejection checks. */
export function xatP19JitRejectSrc(n: unknown): unknown {
  if (al_equal(n, 1n)) {
    return "(def p19-bad-if () (if))\n";
  } else if (al_equal(n, 2n)) {
    return "(def p19-bad-quote () (quote 1 2))\n";
  } else {
    return "(def p19-bad-setq () (setq 1 2))\n";
  }
}

/** Verify `--eval-fast` supports quoted/unquoted vectors, `pvec`, dynamic `f64`, and rejects malformed forms. */
/** @caps (!fs !exec) */
export function xatP19Evalfast(cliBin: unknown, comp: unknown, td: unknown): unknown {
  const ddir = xatPathJoin(td, "p19_daemon");
  const _mk = sysMkdir(ddir);
  return al_or(
    xatExpectOkTokens(
      [cliBin, "--compiler", comp, "--daemon-start", "--daemon-dir", ddir, "--json"],
      ["\"ok\":true"],
      "Phase19 daemon-start"
    ),
    () => (() => {
      const eBody = xatChecks(
        _ok(
          cliBin("--eval-fast", "(def f () (quote #(1 (2 3))))", "--run", "f", "--daemon-dir", ddir, "--json"),
          "\"ok\":true"("#(1 (2 3))"),
          "Phase19 --eval-fast quoted vector literal"
        ),
        _ok(
          cliBin("--eval-fast", "(def f () (list #(1 2) (vec-len #(1 2 3))))", "--run", "f", "--daemon-dir", ddir, "--json"),
          "\"ok\":true"("(#(1 2) 3)"),
          "Phase19 --eval-fast unquoted vector literal"
        ),
        _ok(
          cliBin("--eval-fast", "(def f () (pvec-len (pvec-push (pvec-empty) 1)))", "--run", "f", "--daemon-dir", ddir, "--json"),
          "\"ok\":true"("\"result\":\"1\""),
          "Phase19 --eval-fast pvec"
        ),
        _ok(
          cliBin("--eval-fast", "(def id (x) x) (def f () (let ((a (id (f64 \"1.5\")))) (+ a a)))", "--run", "f", "--daemon-dir", ddir, "--json"),
          "\"ok\":true"("\"result\":\"3.0\""),
          "Phase19 --eval-fast dynamic f64"
        ),
        _failOut(
          cliBin("--eval-fast", "(def f () (if))", "--run", "f", "--daemon-dir", ddir, "--json"),
          "\"ok\":false"("Malformed if"),
          "Phase19 --eval-fast malformed if"
        ),
        _failOut(
          cliBin("--eval-fast", "(def f (x) (case x (1 2) (else 3) (else 4)))", "--run", "f", "--args", "(1)", "--daemon-dir", ddir, "--json"),
          "\"ok\":false"("Duplicate else clause in case"),
          "Phase19 --eval-fast duplicate else"
        )
      );
      const eStop = xatExpectOkTokens(
        [cliBin, "--daemon-stop", "--daemon-dir", ddir, "--json"],
        ["\"ok\":true"],
        "Phase19 daemon-stop"
      );
      if ((!(eBody === null))) {
        return eBody;
      } else {
        return eStop;
      }
    })()
  );
}

/** Phase 19: run runtime/compiler parity checks across AOT -O1/-O2/GC64K, `--jit-aln`, sandbox, builtin tables, 29 malformed forms, and `--eval-fast`. */
/** @caps (!io !fs !exec) */
export function xatRunPhase19(cfg: unknown, td: unknown): unknown {
  const t0 = sysTimeNs();
  const comp = (cfg.get("compiler") ?? null);
  const cliBin = (cfg.get("cli") ?? null);
  const lp = xatPutFile(td, "p19_a.aln", xatP19Src());
  const sbp = xatPutFile(td, "p19_b.aln", xatP19SbSrc());
  const bp1 = xatPathJoin(td, "p19_a_o1");
  const bp2 = xatPathJoin(td, "p19_a_o2");
  const jp1 = xatPutFile(td, "p19_jitrej1.aln", xatP19JitRejectSrc(1n));
  const jp2 = xatPutFile(td, "p19_jitrej2.aln", xatP19JitRejectSrc(2n));
  const jp3 = xatPutFile(td, "p19_jitrej3.aln", xatP19JitRejectSrc(3n));
  return al_or(
    xatFirstErr(
      [
        xatCompileElf(comp, "xa-compile-air-m4b-elf-packed", lp, bp1, "Phase19 -O1"),
        xatCompileElf(comp, "xa-compile-air-m4b-elf-o2", lp, bp2, "Phase19 -O2")
      ]
    ),
    () => al_or(
      xatChecks(
        xatP19RunCalls(comp, bp1, bp2, lp, xatP19Calls()),
        xatCmdCallOk(
          comp,
          "--jit-aln",
          sbp,
          "p19-sb",
          xatP19ExpSb(),
          "Phase19 sandbox (vector literal/pvec/f64/tail apply/malformed forms)"
        ),
        _exact(
          comp("--gc-size", "65536", "--jit-aln", sbp, "--call", "p19-sb"),
          xatP19ExpSb(),
          "Phase19 sandbox GC64K"
        ),
        xatP19BuiltinParity(cfg, cliBin, comp, td),
        _fail(comp("--jit-aln", jp1, "--call", "p19-bad-if"), ("Malformed if")(), "Phase19 JIT rej if"),
        _fail(
          comp("--jit-aln", jp2, "--call", "p19-bad-quote"),
          ("quote expects 1 arg")(),
          "Phase19 JIT rej quote"
        ),
        _fail(
          comp("--jit-aln", jp3, "--call", "p19-bad-setq"),
          ("setq target must be symbol: 1")(),
          "Phase19 JIT rej setq"
        ),
        xatCheckCliRejectsLoop(cliBin, comp, td, xatP19RejectCases()),
        xatP19Evalfast(cliBin, comp, td)
      ),
      () => xatPass(
        t0,
        "Phase 19",
        ("quoted/unquoted/1500-element vector literals(AOT/JIT/sandbox/--eval-fast)+pvec in JIT/sandbox+" + "builtin-table availability parity(AOT/JIT/sandbox)+dynamic f64 arithmetic == typed(NaN/inf/-0)+" + "tail-position apply(1M iterations)+f32-vec f64 accumulation(len 0..300)+raw-i64 struct errors+" + "malformed special forms(AOT/JIT/sandbox/--eval-fast) OK")
      )
    )
  );
}

/** Generate space-separated `a1 a2 ...` parameter names for the 200-arg TLS error-buffer test. */
export function xatP20Params(i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return stringJoin(reverse(acc), " ");
  } else {
    return xatP20Params(al_wrap((i + 1n)), n, cons(("a" + al_str(i)), acc));
  }
}

/** Return the Phase 20 adversarial-review fixture (chained boxed-f64 comparisons, NaN, `xa-try` stack overflow, `/proc` UUID read, 4-actor error race, 200-arg TLS). */
export function xatP20Src(): unknown {
  return stringJoin(
    [
      ("(def p20-big200 ((a0 i64) " + xatP20Params(1n, 200n, null) + ") -> i64 a0)"),
      ("(def p20-tls200-one () !try (xa-try (lambda () (p20-big200 (p20-id \"bad\") " + xatP19Nums(1n, 200n, null) + "))))"),
      "(def p20-tls200-loop (n ok) !try (if (= n 0) ok (let ((r (p20-tls200-one))) (p20-tls200-loop (- n 1) (if (and (equal (vec-ref r 0) 'err) (equal (vec-ref r 1) \"Type error: expected i64, got string\\n\")) (+ ok 1) ok)))))",
      "(def p20-tls200 () !try (p20-tls200-loop 2000 0))",
      "(def p20-id (x) x)",
      "(def p20-v5 (a b) (if (< a b) 1 (if (> a b) 2 (if (= a b) 3 4))))",
      "(def p20-v3 (a b) (if (= a b) 'eq (if (< a b) 'lt (if (> a b) 'gt 'x))))",
      "(def p20-v2 (a b) (if (> a b) 'gt 'no))",
      "(def p20-v4 (a b) (let ((c a) (d b)) (if (< c d) 1 (if (> c d) 2 (if (= c d) 3 4)))))",
      "(def p20-v6 (a b) (let ((s (+ a b)) (d (- a b))) (if (< s a) 'lt (if (> s b) (if (= d a) 'eq 'gt) 'x))))",
      "(def p20-v7 (a b) (let ((c (p20-id a)) (d (p20-id b)) (e (* a b))) (if (> c d) (if (< e c) 'lt (if (> e c) (if (= e d) 'eq 'gt2) 'x)) 'no)))",
      "(def p20-chain ()",
      "  (let ((x (f64 3)) (y (f64 2)))",
      "    (list (p20-v5 (p20-id x) (p20-id y)) (p20-v3 (p20-id x) (p20-id y)) (p20-v2 (p20-id x) (p20-id y)) (p20-v4 (p20-id x) (p20-id y))",
      "          (p20-v5 (p20-id y) (p20-id y)) (p20-v5 (p20-id y) (p20-id x)) (p20-v3 (p20-id y) (p20-id y)) (p20-v3 (p20-id y) (p20-id x))",
      "          (p20-v6 (p20-id x) (p20-id y)) (p20-v7 (p20-id x) (p20-id y)))))",
      "(def p20-nan () (let ((n (f64 \"nan\")) (x (f64 1))) (list (p20-v5 (p20-id n) (p20-id x)) (p20-v3 (p20-id x) (p20-id n)))))",
      "(def p20-so (n) (+ 1 (p20-so (+ n 1))))",
      "(def p20-so-try () !try (xa-try (lambda () (p20-so 0))))",
      "(def p20-so-sb () !jit (xa-jit-sandbox '((def e (n) (+ 1 (e (+ n 1))))) \"e\" (list 0) \"none\" 10000000 100000000))",
      "(def p20-uuid-len () !fs-ro (string-length (read-file \"/proc/sys/kernel/random/uuid\")))",
      "(def p20-ar1 (a) a)",
      "(def p20-ar2 (a b) a)",
      "(def p20-case (kind)",
      "  (if (= kind 0) (vec-ref (p20-id 5) 6)",
      "    (if (= kind 1) (vec-ref (p20-id \"str\") 6)",
      "      (if (= kind 2) (funcall (p20-id p20-ar1) 1 2 3) (funcall (p20-id p20-ar2) 1)))))",
      "(def p20-try (kind) !try (xa-try (lambda () (p20-case kind))))",
      "(def p20-has (m s) (>= (string-find m s 0) 0))",
      "(def p20-ok (kind r)",
      "  (if (not (equal (vec-ref r 0) 'err)) nil",
      "    (let ((m (vec-ref r 1)))",
      "      (if (= kind 0) (equal m \"vec-ref expects vec, got integer\\n\")",
      "        (if (= kind 1) (equal m \"vec-ref expects vec, got string\\n\")",
      "          (if (= kind 2) (and (p20-has m \"Arity mismatch: \") (p20-has m \"expects 1 argument, got 3\\n\"))",
      "            (and (p20-has m \"Arity mismatch: \") (p20-has m \"expects 2 arguments, got 1\\n\"))))))))",
      "(def p20-loop (kind n bad) !try",
      "  (if (= n 0) bad (p20-loop kind (- n 1) (if (p20-ok kind (p20-try kind)) bad (+ bad 1)))))",
      "(def p20-worker (par kind) (!actors !try) (send par (p20-loop kind 20000 0)))",
      "(def p20-collect (n acc) !actors (if (= n 0) acc (p20-collect (- n 1) (+ acc (recv)))))",
      "(def p20-race () (!actors !try)",
      "  (let ((me (self)))",
      "    (progn",
      "      (spawn p20-worker (list me 0))",
      "      (spawn p20-worker (list me 1))",
      "      (spawn p20-worker (list me 2))",
      "      (spawn p20-worker (list me 3))",
      "      (p20-collect 4 0))))"
    ],
    "\n"
  );
}

/** Return the 6 `(entry-fn expected-output)` pairs for Phase 20 cross-tier verification. */
export function xatP20Calls(): unknown {
  return [
    ["p20-chain", "(2 gt gt 2 3 1 eq lt gt gt2)"],
    ["p20-nan", "(4 x)"],
    ["p20-so-try", "#(err \"Stack overflow\\n\")"],
    ["p20-uuid-len", "37"],
    ["p20-race", "0"],
    ["p20-tls200", "2000"]
  ];
}

/** Return sandbox tests verifying `read-file`, `write-file`, and `mmap-file` on a FIFO fail cleanly instead of hanging. */
export function xatP20FifoSrc(path: unknown): unknown {
  return stringJoin(
    [
      ("(def p20f-rd () !jit (xa-jit-sandbox '((def e (p) !fs-ro (read-file p))) \"e\" (list \"" + path + "\") \"fs-ro\" 10000000 1000000))"),
      ("(def p20f-wr () !jit (xa-jit-sandbox '((def e (p) !fs-rw (write-file p \"x\"))) \"e\" (list \"" + path + "\") \"fs-rw\" 10000000 1000000))"),
      ("(def p20f-mm () !jit (xa-jit-sandbox '((def e (p) !fs-ro (mmap-file p))) \"e\" (list \"" + path + "\") \"fs-ro\" 10000000 1000000))")
    ],
    "\n"
  );
}

/** Phase 20: verify boxed-f64 register contracts, 4-actor per-thread error buffers, sandbox FIFO opens, procfs reads, and `--gc-size` mmap failure handling. */
/** @caps (!io !fs !exec) */
export function xatRunPhase20(cfg: unknown, td: unknown): unknown {
  const t0 = sysTimeNs();
  const comp = (cfg.get("compiler") ?? null);
  const lp = xatPutFile(td, "p20_a.aln", xatP20Src());
  const bp1 = xatPathJoin(td, "p20_a_o1");
  const bp2 = xatPathJoin(td, "p20_a_o2");
  const fifo = xatPathJoin(td, "p20_fifo");
  const flp = xatPutFile(td, "p20_fifo.aln", xatP20FifoSrc(fifo));
  const mk = sysExec(["/usr/bin/mkfifo", fifo], "");
  return al_or(
    xatFirstErr(
      [
        xatCompileElf(comp, "xa-compile-air-m4b-elf-packed", lp, bp1, "Phase20 -O1"),
        xatCompileElf(comp, "xa-compile-air-m4b-elf-o2", lp, bp2, "Phase20 -O2")
      ]
    ),
    () => al_or(
      xatFirstErr(
        [
          xatP19RunCalls(comp, bp1, bp2, lp, xatP20Calls()),
          xatCmdCallOk(
            comp,
            "--jit-aln",
            lp,
            "p20-so-sb",
            "#(err \"Sandbox stack limit exceeded\")",
            "Phase20 sandbox stack message unchanged"
          ),
          xatExpectOkExact(
            ["/usr/bin/timeout", "30", comp, "--jit-aln", flp, "--call", "p20f-rd"],
            "#(err \"File I/O error\\n\")",
            "Phase20 sandbox read-file FIFO"
          ),
          xatExpectOkExact(
            ["/usr/bin/timeout", "30", comp, "--jit-aln", flp, "--call", "p20f-wr"],
            "#(err \"File I/O error\\n\")",
            "Phase20 sandbox write-file FIFO"
          ),
          xatExpectOkTokens(
            ["/usr/bin/timeout", "30", comp, "--jit-aln", flp, "--call", "p20f-mm"],
            ["err"],
            "Phase20 sandbox mmap-file FIFO"
          ),
          xatExpectFailTokens(
            [bp1, "--gc-size", "17179869184", "--call", "p20-chain"],
            ["invalid value"],
            "Phase20 --gc-size above maximum"
          ),
          xatExpectFailTokens(
            [
              "/bin/sh",
              "-c",
              "ulimit -v 200000; exec \"$0\" \"$@\"",
              bp1,
              "--gc-size",
              "300000000",
              "--call",
              "p20-chain"
            ],
            ["cannot map the GC heap"],
            "Phase20 --gc-size mmap failure is a clean error"
          )
        ]
      ),
      () => xatPass(
        t0,
        "Phase 20",
        ("boxed-f64 chained compare/arith register contract(-O1/-O2/GC64K/JIT)+4-actor error-message race+" + "sandbox FIFO open(read/write/mmap)+procfs read-file+--gc-size mmap failure+xa-try stack overflow label OK")
      )
    )
  );
}

/** Return the Phase 21 canonical `map-keys` fixture (mixed/nested/map/NaN/fn keys, 200k-deep lists, 20k-deep maps, 100k sort, slice/f64 perf, sandbox fuel/mem). */
export function xatP21Src(): unknown {
  return stringJoin(
    [
      "(def p21-strs () (map-keys (map \"b\" 1 \"a\" 2 \"c\" 3)))",
      "(def p21-mixed () (map-keys (map 5 1 'x 3 'a 1 (list 1 2) 4 (list 1 1) 2 (vec 1) 5 (vec) 5 (map) 6 99999999999999999999999 7 -3 8 \"z\" 0 \"\" 1 \"Z\" 2 nil 9 t 10 (f64 \"1.5\") 11 (f64 \"-2.5\") 12 (put (map) 1 2) 4 (slice \"abc\" 0 2) 5 -99999999999999999999999 6 2 7)))",
      "(def p21-nested () (map-keys (map (list 1 2 3) 1 (list 1 2) 2 (list 0 9) 3 (vec 1 2) 4 (vec 1 1) 5 (vec 0 0 0) 6 (list 1 (list 2)) 7 (list 1 (list 1)) 8)))",
      "(def p21-desc (ks) (if (null ks) nil (cons (cons (map-keys (car ks)) (get (car ks) (car (map-keys (car ks))))) (p21-desc (cdr ks)))))",
      "(def p21-mapkeys () (p21-desc (map-keys (map (put (map) \"a\" 2) 'x (put (map) \"a\" 1) 'y (put (map) \"b\" 0) 'z (put (put (map) \"a\" 0) \"b\" 0) 'w))))",
      "(def p21-merge () (map-keys (map-merge (map \"b\" 1 \"a\" 2) (map \"d\" 3 \"c\" 4 \"a\" 5))))",
      "(def p21-pairs () (let ((m (map-from-pairs (list (cons \"q\" 1) (cons \"p\" 2) (cons \"q\" 3))))) (list (map-keys m) (get m \"q\"))))",
      "(def p21-med-build (i n m) (if (>= i n) m (p21-med-build (+ i 1) n (put m (- (* i 7919) 400000000) i))))",
      "(def p21-sorted-p (ks) (if (null (cdr ks)) t (if (< (car ks) (car (cdr ks))) (p21-sorted-p (cdr ks)) nil)))",
      "(def p21-med () (let ((ks (map-keys (p21-med-build 0 20000 (map))))) (list (len ks) (p21-sorted-p ks))))",
      "(def p21-big () !io (let ((t0 (sys-time-ns))) (let ((ks (map-keys (p21-med-build 0 100000 (map))))) (list (len ks) (p21-sorted-p ks) (< (- (sys-time-ns) t0) 20000000000)))))",
      "(def p21-sb () !jit (xa-jit-sandbox '((def e () (map-keys (map \"b\" 1 \"a\" 2 \"c\" 3 10 4 -7 5 'q 6)))) \"e\" nil \"none\" 10000000 1000000))",
      "(def p21-sb-body (n) (list (list 'def 'bld '(i n m) '(if (>= i n) m (bld (+ i 1) n (put m i i)))) (list 'def 'e '() n)))",
      "(def p21-fuel-len () !jit (xa-jit-sandbox (p21-sb-body '(len (bld 0 300 (map)))) \"e\" nil \"none\" 100000000 1000))",
      "(def p21-fuel-keys () !jit (xa-jit-sandbox (p21-sb-body '(len (map-keys (bld 0 300 (map))))) \"e\" nil \"none\" 100000000 1000))",
      "(def p21-mem-len () !jit (xa-jit-sandbox (p21-sb-body '(len (bld 0 300 (map)))) \"e\" nil \"none\" 150000 10000000))",
      "(def p21-mem-keys () !jit (xa-jit-sandbox (p21-sb-body '(let ((m (bld 0 300 (map)))) (+ (len (map-keys m)) (len (map-keys m)) (len (map-keys m)) (len (map-keys m))))) \"e\" nil \"none\" 150000 10000000))",
      "(def p21-sb-shadow () !jit (xa-jit-sandbox '((def reverse (l) nil) (def get (m k) 0) (def e () (map-keys (map \"b\" 1 \"a\" 2 \"c\" 3)))) \"e\" nil \"none\" 10000000 1000000))",
      "(def p21-fuel-sort () !jit (xa-jit-sandbox (p21-sb-body '(len (map-keys (bld 0 300 (map))))) \"e\" nil \"none\" 100000000 4000))",
      "(def p21-fuel-sort-ok () !jit (xa-jit-sandbox (p21-sb-body '(len (map-keys (bld 0 300 (map))))) \"e\" nil \"none\" 100000000 20000))",
      "(def p21-fuel-str-bypass () !jit (xa-jit-sandbox '((def rep (s n) (if (<= n 0) s (rep (cat s s) (- n 1)))) (def fm (i p m) (if (<= i 0) m (fm (- i 1) p (put m (cat p (str i)) i)))) (def e () (len (map-keys (fm 500 (rep \"aaaa\" 12) (map)))))) \"e\" nil \"none\" 100000000 500000))",
      "(def p21-mkbase (n acc) (if (<= n 0) acc (p21-mkbase (- n 1) (cat acc (str (* n n))))))",
      "(def p21-slices (i n base m) (if (>= i n) m (p21-slices (+ i 1) n base (put m (slice base i (+ i 50000)) i))))",
      "(def p21-str-lt (a b i) (if (>= i (len a)) (< i (len b)) (if (>= i (len b)) nil (if (< (char-code-at a i) (char-code-at b i)) t (if (> (char-code-at a i) (char-code-at b i)) nil (p21-str-lt a b (+ i 1)))))))",
      "(def p21-slices-sorted (ks) (if (null (cdr ks)) t (if (p21-str-lt (str (car (cdr ks))) (str (car ks)) 0) nil (p21-slices-sorted (cdr ks)))))",
      "(def p21-slice-perf () !io (let ((t0 (sys-time-ns))) (let ((ks (map-keys (p21-slices 0 150 (p21-mkbase 9000 \"\") (map))))) (list (len ks) (p21-slices-sorted ks) (< (- (sys-time-ns) t0) 10000000000)))))",
      "(def p21-f64-build (i n m) (if (>= i n) m (p21-f64-build (+ i 1) n (put m (f64 (str (- (* i 7919) 4000000))) i))))",
      "(def p21-f64-sorted (ks) (if (null (cdr ks)) t (if (< (car ks) (car (cdr ks))) (p21-f64-sorted (cdr ks)) nil)))",
      "(def p21-f64-perf () !io (let ((t0 (sys-time-ns))) (let ((ks (map-keys (p21-f64-build 0 20000 (map))))) (list (len ks) (p21-f64-sorted ks) (< (- (sys-time-ns) t0) 10000000000)))))",
      "(def p21-nan () (map-keys (map (f64 \"nan\") 1 (f64 \"nan\") 2 (f64 \"nan\") 3 (f64 \"1\") 4)))",
      "(def p21-fns () (let ((ks (map-keys (map (lambda (x) x) 1 (lambda (x) x) 2 (lambda (x) x) 3 5 4)))) (list (len ks) (car ks))))",
      "(def p21-nest (n x) (if (<= n 0) x (p21-nest (- n 1) (list x))))",
      "(def p21-nestm (n x) (if (<= n 0) x (p21-nestm (- n 1) (put (map) x 1))))",
      "(def p21-cnt (x n) (if (pairp x) (p21-cnt (car x) (+ n 1)) (list n x)))",
      "(def p21-deep-eq () (let ((ks (map-keys (map (p21-nest 300 2) 1 (p21-nest 300 1) 2 (p21-nest 300 3) 3 (p21-nest 300 0) 4)))) (list (p21-cnt (nth 0 ks) 0) (p21-cnt (nth 1 ks) 0) (p21-cnt (nth 2 ks) 0) (p21-cnt (nth 3 ks) 0))))",
      "(def p21-deep-list () (let ((ks (map-keys (map (cons 2 (p21-nest 200000 0)) 1 (cons 1 (p21-nest 200000 0)) 2 (p21-nest 200000 0) 3 7 4 \"s\" 5)))) (list (len ks) (car (nth 2 ks)) (car (nth 3 ks)) (pairp (car (nth 4 ks))))))",
      "(def p21-deep-map () (len (map-keys (map (p21-nestm 20000 2) 1 (p21-nestm 3 1) 2 (p21-nestm 4 7) 3 (put (map) \"a\" 2) 4))))"
    ],
    "\n"
  );
}

/** Return the 14 `(entry-fn expected-output)` pairs for Phase 21 canonical `map-keys` verification. */
export function xatP21Calls(): unknown {
  return [
    ["p21-strs", "(\"a\" \"b\" \"c\")"],
    [
      "p21-mixed",
      "(-99999999999999999999999 -3 2 5 99999999999999999999999 -2.5 1.5 \"\" \"Z\" \"z\" a t x nil (1 1) (1 2) #() #(1) #<map:0> #<map:1> \"ab\")"
    ],
    ["p21-nested", "((0 9) (1 2) (1 2 3) (1 (1)) (1 (2)) #(1 1) #(1 2) #(0 0 0))"],
    ["p21-mapkeys", "(((\"a\") . 1) ((\"a\") . 2) ((\"b\") . 0) ((\"a\" \"b\") . 0))"],
    ["p21-merge", "(\"a\" \"b\" \"c\" \"d\")"],
    ["p21-pairs", "((\"p\" \"q\") 3)"],
    ["p21-med", "(20000 t)"],
    ["p21-nan", "(1.0 nan nan nan)"],
    ["p21-fns", "(4 5)"],
    ["p21-deep-eq", "((300 0) (300 1) (300 2) (300 3))"],
    ["p21-deep-list", "(5 1 2 t)"],
    ["p21-deep-map", "4"],
    ["p21-slice-perf", "(150 t t)"],
    ["p21-f64-perf", "(20000 t t)"]
  ];
}

/**
 * User definitions of builtins the embedded stdlib calls (reverse, get, cons, len, str, cat, <, +, ...) must not hijack
 * the stdlib: map-keys' sort, format-sexp, parse-lisp, format-program and pvec all keep working.
 */
export function xatP21ShadowSrc(): unknown {
  return stringJoin(
    [
      "(def reverse (l) nil)",
      "(def get (m k) 0)",
      "(def cons (a b) 0)",
      "(def len (x) 0)",
      "(def str (x) \"x\")",
      "(def cat (a b) \"x\")",
      "(def car (x) 0)",
      "(def cdr (x) 0)",
      "(def null (x) nil)",
      "(def < (a b) nil)",
      "(def + (a b) 0)",
      "(def string-append (a b) \"x\")",
      "(def substring (a b c) \"x\")",
      "(def string-length (x) 0)",
      "(def nth (a b) 0)",
      "(def sub (a b c) \"x\")",
      "(def at (a b) 0)",
      "(def string-ref (a b) 0)",
      "(def char-code-at (a b) 0)",
      "(def append (a b) nil)",
      "(def cadr (a) 0)",
      "(def length (a) 0)",
      "(def string-find (a b c) 0)",
      "(def vec (x) 0)",
      "(def apply (f xs) 0)",
      "(def p21s-keys () (map-keys (map \"b\" 1 \"a\" 2 \"c\" 3 10 4 -7 5 'q 6)))",
      "(def p21s-fmt () (list (format-sexp (quote (a (b 1) \"s\\n\" #(1 2)))) (parse-lisp \"(a (b 1) \\\"s\\\" #(1 2))\") (format-program (quote ((def f (x) (+ x 1))))) (pvec-ref (pvec-push (pvec-empty) 5) 0)))"
    ],
    "\n"
  );
}

/** Return expected outputs verifying `map-keys`, `format-sexp`, `parse-lisp`, `format-program`, and `pvec` survive user shadowing of 25 core builtins. */
export function xatP21ShadowCalls(): unknown {
  return [
    ["p21s-keys", "(-7 10 \"a\" \"b\" \"c\" q)"],
    [
      "p21s-fmt",
      "(\"(a (b 1) \\\"s\\\\n\\\" #(1 2))\" ((a (b 1) \"s\" #(1 2))) \"(def f (x) (+ x 1))\\n\" 5)"
    ]
  ];
}

/** Every call must give the same exact result in separate processes (the per-process hash seed differs between them). */
/** @caps !exec */
export function xatP21Repeat(bin: unknown, fns: unknown, n: unknown): unknown {
  if (((fns === null) || (n <= 0n))) {
    return null;
  } else {
    const c = head(fns);
    const e = xatFirstErr([xatCallOk(bin, head(c), head(tail(c)), ("P21 repeat " + head(c) + " #" + al_str(n)))]);
    if ((!(e === null))) {
      return e;
    } else if ((tail(fns) === null)) {
      return xatP21Repeat(bin, xatP21Calls(), al_wrap((n - 1n)));
    } else {
      return xatP21Repeat(bin, tail(fns), n);
    }
  }
}

/** Run a list of `(entry-fn expected-output)` checks through the reference `alien-eval` interpreter. */
/** @caps !exec */
export function xatP21EvalCalls(evalBin: unknown, lp: unknown, calls: unknown): unknown {
  if ((calls === null)) {
    return null;
  } else {
    return al_or(
      xatCmdCallOk(
        evalBin,
        "--eval-file",
        lp,
        head(head(calls)),
        head(tail(head(calls))),
        ("P21 evaluator " + head(head(calls)))
      ),
      () => xatP21EvalCalls(evalBin, lp, tail(calls))
    );
  }
}

/** Trace one execution under `strace -e trace=getrandom` and capture its 8-byte HashDoS seed bytes. */
/** @caps !exec */
export function xatP21SeedOf(bin: unknown): unknown {
  const res = sysExec(["/usr/bin/strace", "-f", "-e", "trace=getrandom", bin, "--call", "p21-strs"], "");
  const err = nth(2n, res);
  const p = stringFind(err, "getrandom(\"", 0n);
  const q = ((p < 0n) ? -1n : stringFind(err, ", 8, 0)", p));
  if (((p < 0n) || (q < 0n))) {
    return "";
  } else {
    return al_sub(err, p, q);
  }
}

/** The raw HAMT order is no longer observable, so the seed is checked at the syscall level (only when strace can trace). */
/** @caps (!fs-ro !exec) */
export function xatP21SeedCheck(bin: unknown): unknown {
  if ((!al_truthy(xatStatExists("/usr/bin/strace")))) {
    return null;
  } else {
    const s1 = xatP21SeedOf(bin);
    const s2 = xatP21SeedOf(bin);
    const s3 = xatP21SeedOf(bin);
    if ((al_equal(s1, "") || al_equal(s2, "") || al_equal(s3, ""))) {
      return null;
    } else if ((al_equal(s1, s2) && al_equal(s2, s3))) {
      return "Phase21 HashDoS seed: three runs drew the identical getrandom seed (seed no longer random per process)";
    } else {
      return null;
    }
  }
}

/** Return the Phase 21 `->>` threading, `let*` closure capture, `cond` keyword shadowing, hygiene, and BCE shadowing fixture. */
export function xatP21ThreadSrc(): unknown {
  return stringJoin(
    [
      "(module p21m (export run)",
      "  (def inc1 (x) (+ x 1))",
      "  (def run (x) (->> x inc1 (* 2))))",
      "(import p21m)",
      "(def p21t-sub (a b) (- a b))",
      "(def p21t-basic ()",
      "  (list (->> 42)",
      "        (->> 5 (p21t-sub 20) p21m/run)",
      "        (->> (->> 1 (+ 2)) (* 10) ((lambda (a b) (+ a b)) 7))))",
      "(def p21t-tco-loop (n acc)",
      "  (if (fx<= n 0) acc (->> acc (fx+ 1) (p21t-tco-loop (fx- n 1)))))",
      "(def p21t-tco () (p21t-tco-loop 50000 0))",
      "(def p21t-letstar-clo ()",
      "  (let* ((x 10) (f (lambda () x)) (x 99))",
      "    (list (funcall f) x)))",
      "(def p21t-cond-fix (x)",
      "  (fx+ 1 (cond ((fx= x 0) 10) ((fx= x 1) 20) (t 30))))",
      "(def p21t-cond-all ()",
      "  (list (p21t-cond-fix 0) (p21t-cond-fix 1) (p21t-cond-fix 9)))",
      "(def p21t-hyg-fn (__th_1) (->> 1 (+ __th_1)))",
      "(def p21t-hygiene ()",
      "  (list (p21t-hyg-fn 100)",
      "        (let ((__th_2 100)) (->> 1 (+ (->> 2 (+ __th_2)))))))",
      "(def p21t-cond-kw ()",
      "  (list (cond (nil 1) (else 2))",
      "        (cond (nil 1) (otherwise 3))",
      "        (let ((else nil)) (cond (else 1) (t 2)))",
      "        (let ((t nil)) (cond (t 1) (else 2)))))",
      "(def p21t-bce-shadow () !try",
      "  (let* ((v #(10 20 30))",
      "         (i 0)",
      "         (ok0 (if (and (fx>= i 0) (fx< i (vec-len v))) (vec-ref v i) -1))",
      "         (i 99)",
      "         (r1 (xa-try (lambda () (vec-ref v i)))))",
      "    (list ok0 (eq (at r1 0) 'err))))"
    ],
    "\n"
  );
}

/** Return the 7 `(entry-fn expected-output)` pairs for Phase 21 `->>` / `cond` / hygiene verification. */
export function xatP21ThreadCalls(): unknown {
  return [
    ["p21t-basic", "(42 32 37)"],
    ["p21t-tco", "50000"],
    ["p21t-letstar-clo", "(10 99)"],
    ["p21t-cond-all", "(11 21 31)"],
    ["p21t-hygiene", "(101 103)"],
    ["p21t-cond-kw", "(2 3 2 2)"],
    ["p21t-bce-shadow", "(10 t)"]
  ];
}

/** Compile and verify `->>` threading across -O1/-O2/GC64K/JIT/evaluator plus 6 invalid `->>` step compile rejections. */
/** @caps (!fs !net !exec) */
export function xatP21ThreadRun(dm: unknown, comp: unknown, evalBin: unknown, td: unknown): unknown {
  const lp = xatPutFile(td, "p21_th.aln", xatP21ThreadSrc());
  const bp1 = xatPathJoin(td, "p21_th_o1");
  const bp2 = xatPathJoin(td, "p21_th_o2");
  const bad1 = xatPutFile(td, "p21_th_bad1.aln", "(def f () (->>))\n");
  const bad2 = xatPutFile(td, "p21_th_bad2.aln", "(def f () (->> 1 (let ((x 2)) x)))\n");
  const bad3 = xatPutFile(td, "p21_th_bad3.aln", "(def f () (->> 1 42))\n");
  const bad4 = xatPutFile(
    td,
    "p21_th_bad4.aln",
    "(module mp (export pub) (def priv (x) x) (def pub (x) (priv x)))\n(def f (x) (->> x mp/priv))\n"
  );
  const bad5 = xatPutFile(td, "p21_th_bad5.aln", "(def f () (->> 1 (nil 2)))\n");
  const bad6 = xatPutFile(td, "p21_th_bad6.aln", "(def f () (->> 1 (42 2)))\n");
  const badOut = xatPathJoin(td, "p21_th_bad_out");
  return al_or(
    xatFirstErr(
      [
        xatDmCompileElf(dm, comp, lp, bp1, null, "Phase21 thread -O1"),
        xatDmCompileElf(dm, comp, lp, bp2, true, "Phase21 thread -O2")
      ]
    ),
    () => xatFirstErr(
      [
        xatP19RunCalls(comp, bp1, bp2, lp, xatP21ThreadCalls()),
        (al_equal(evalBin, "") ? null : xatP21EvalCalls(evalBin, lp, xatP21ThreadCalls())),
        xatDmExpectFailTokens(dm, comp, bad1, badOut, null, ["->>"], "Phase21 reject empty ->>"),
        xatDmExpectFailTokens(
          dm,
          comp,
          bad2,
          badOut,
          null,
          ["Invalid ->> step"],
          "Phase21 reject special-form ->> step"
        ),
        xatDmExpectFailTokens(
          dm,
          comp,
          bad3,
          badOut,
          null,
          ["Invalid ->> step"],
          "Phase21 reject numeric ->> step"
        ),
        xatDmExpectFailTokens(
          dm,
          comp,
          bad4,
          badOut,
          null,
          ["Module error"],
          "Phase21 reject private module call in ->>"
        ),
        xatDmExpectFailTokens(
          dm,
          comp,
          bad5,
          badOut,
          null,
          ["Invalid ->> step"],
          "Phase21 reject (nil ...) ->> step"
        ),
        xatDmExpectFailTokens(
          dm,
          comp,
          bad6,
          badOut,
          null,
          ["Invalid ->> step"],
          "Phase21 reject (42 ...) ->> step"
        )
      ]
    )
  );
}

/** Compile and run the 25-builtin stdlib-shadowing immunity suite across -O1, -O2, GC64K, and JIT. */
/** @caps (!fs !net !exec) */
export function xatP21ShadowRun(dm: unknown, comp: unknown, td: unknown): unknown {
  const lp = xatPutFile(td, "p21_s.aln", xatP21ShadowSrc());
  const bp1 = xatPathJoin(td, "p21_s_o1");
  const bp2 = xatPathJoin(td, "p21_s_o2");
  return al_or(
    xatFirstErr(
      [
        xatDmCompileElf(dm, comp, lp, bp1, null, "Phase21 shadow -O1"),
        xatDmCompileElf(dm, comp, lp, bp2, true, "Phase21 shadow -O2")
      ]
    ),
    () => xatP19RunCalls(comp, bp1, bp2, lp, xatP21ShadowCalls())
  );
}

/** Verify CLI `--fmt` / `--fmt-check` / `--fmt-in-place` / `--json`, flag conflicts, symlink/device/arg-injection guards, and mode preservation. */
/** @caps (!fs !exec) */
export function xatP21FmtCliRun(cliBin: unknown, td: unknown): unknown {
  if (((cliBin === null) || al_equal(cliBin, ""))) {
    return null;
  } else {
    const fp = xatPutFile(
      td,
      "p21_fmt.aln",
      "(def f (x)\n  (let ((a (+ x 1)))\n    (let ((b (* a 2)))\n      (+ a b))))\n"
    );
    const secSh = stringJoin(
      [
        "set -eu",
        "cli=$(readlink -f -- \"$1\"); cd \"$2\"",
        "mkdir -m 700 fmt-sec; cd fmt-sec",
        "printf '(def broken (\\n' > ./--self-test",
        "if \"$cli\" --fmt-check --file --self-test > out 2>&1; then echo 'arg-inj-false-pass'; exit 1; fi",
        "printf '(def f (x)\\n  (let ((a x))\\n    (let ((b a))\\n      b)))\\n' > target.aln",
        "chmod 600 target.aln",
        "ln -s target.aln link.aln",
        "if \"$cli\" --fmt-in-place --file link.aln > out 2>&1; then echo 'symlink-not-rejected'; exit 1; fi",
        "grep -q 'let ((a x))' target.aln",
        "if \"$cli\" --fmt-check --file /dev/stdin < target.aln > stdin.out 2>&1; then echo 'stdin-diff-missed'; exit 1; fi",
        "grep -Fq '[DIFF] /dev/stdin' stdin.out || { echo \"bad-stdin-label:$(cat stdin.out)\"; exit 1; }",
        "\"$cli\" --fmt-in-place --file target.aln > /dev/null",
        "grep -q 'let\\*' target.aln",
        "mode=$(stat -c %a target.aln); [ \"$mode\" = 600 ] || { echo \"mode-clobbered:$mode\"; exit 1; }",
        "mkdir -m 700 asm-dir; printf 'sentinel\\n' > asm-dir/xa_compiler_all.aln",
        "if \"$cli\" --assemble asm-dir --fmt --file target.aln > out 2>&1; then echo 'asm-fmt-not-rejected'; exit 1; fi",
        "if \"$cli\" --assemble asm-dir --fmt --lean --file target.aln > out 2>&1; then echo 'asm-fmt-lean-not-rejected'; exit 1; fi",
        "[ \"$(cat asm-dir/xa_compiler_all.aln)\" = sentinel ] || { echo 'assemble-mutated-before-pre-err'; exit 1; }",
        "fmtbin=\"$(dirname -- \"$cli\")/alien-fmt\"",
        "if [ -x \"$fmtbin\" ]; then if \"$fmtbin\" --self-test -i target.aln > out 2>&1; then echo 'fmt-selftest-conflict-not-rejected'; exit 1; fi; fi",
        "mkdir -m 700 -- -d -p",
        "printf '(def f (x)\\n  (let ((a x))\\n    (let ((b a))\\n      b)))\\n' > ./-d/foo.aln",
        "cp -- ./-d/foo.aln ./-p/bar.aln",
        "\"$cli\" --fmt-in-place --file -d/foo.aln > /dev/null",
        "grep -q 'let\\*' ./-d/foo.aln",
        "if [ -x \"$fmtbin\" ]; then \"$fmtbin\" -i -- -p/bar.aln > /dev/null; grep -q 'let\\*' ./-p/bar.aln; fi",
        "if \"$cli\" --fmt-in-place --file /dev/zero > out 2>&1; then echo 'dev-zero-not-rejected'; exit 1; fi",
        "if [ -x \"$fmtbin\" ]; then if \"$fmtbin\" -i /dev/zero > out 2>&1; then echo 'fmt-dev-zero-not-rejected'; exit 1; fi; fi"
      ],
      "\n"
    );
    return xatChecks(
      _fail(cliBin("--fmt-check", "--file", fp), "[DIFF]"(), "Phase21 CLI --fmt-check detects diff"),
      _fail(
        cliBin("--fmt-in-place", "--fmt-check", "--file", fp),
        ("mutually exclusive")(),
        "Phase21 CLI --fmt-in-place --fmt-check rejected"
      ),
      _fail(
        cliBin("--fmt", "--lean", "--file", fp),
        ("cannot be combined")(),
        "Phase21 CLI --fmt --lean rejected"
      ),
      _fail(
        cliBin("--fmt", "--verify-native", "--file", fp),
        ("cannot be combined")(),
        "Phase21 CLI --fmt --verify-native rejected"
      ),
      _fail(
        cliBin("--fmt", "--out-elf", xatPathJoin(td, "unused.elf"), "--file", fp),
        ("cannot be combined")(),
        "Phase21 CLI --fmt --out-elf rejected"
      ),
      _fail(
        cliBin("--fmt", "--target", "aarch64-linux", "--file", fp),
        ("cannot be combined")(),
        "Phase21 CLI --fmt --target rejected"
      ),
      _fail(
        cliBin("--no-letstar", "--file", fp),
        ("only valid with --fmt")(),
        "Phase21 CLI --no-letstar without --fmt rejected"
      ),
      (() => {
        const [ok, _o, _e] = xatExecCheck([cliBin, "--fmt-in-place", "--file", fp], "", "Phase21 CLI --fmt-in-place");
        if (al_truthy(ok)) {
          return null;
        } else {
          return "Phase21 CLI --fmt-in-place failed";
        }
      })(),
      (() => {
        const [ok, _o, _e] = xatExecCheck([cliBin, "--fmt-check", "--file", fp], "", "Phase21 CLI --fmt-check clean");
        if (al_truthy(ok)) {
          return null;
        } else {
          return "Phase21 CLI --fmt-check failed after format";
        }
      })(),
      (() => {
        const [ok, out, _e] = xatExecCheck([cliBin, "--fmt-check", "--json", "--file", fp], "", "Phase21 CLI --fmt --json");
        if ((al_truthy(ok) &&
          al_truthy(xatContains(out, "\"stage\":\"fmt\"")) &&
          al_truthy(xatContains(out, "\"ok\":true")))) {
          return null;
        } else {
          return ("Phase21 CLI --fmt --json bad output: " + out);
        }
      })(),
      (() => {
        const [ok, out, _e] = xatExecCheck(["/bin/sh", "-c", secSh, "_", cliBin, td], "", "Phase21 CLI --fmt security");
        if (al_truthy(ok)) {
          return null;
        } else {
          return out;
        }
      })()
    );
  }
}

/** Return the Phase 21 `defmacro` and quasiquote fixture (gensym hygiene, recursive macros, module macros, shadowing, `progn` splicing, sandbox ban). */
export function xatP21DefmacroSrc(): unknown {
  return stringJoin(
    [
      "(defmacro p21m-when (cond &rest body)",
      "  `(if ,cond (progn ,@body) nil))",
      "(defmacro p21m-if-let (bnd then . else)",
      "  `(let ((val# ,(nth 1 bnd)))",
      "     (if val# (let ((,(car bnd) val#)) ,then) (progn ,@else))))",
      "(defmacro p21m-let-ok (bnds &rest body)",
      "  (if (null bnds)",
      "    `(progn ,@body)",
      "    (let ((b (car bnds)))",
      "      `(let ((res# ,(nth 1 b)))",
      "         (if (null (car res#))",
      "           res#",
      "           (let ((,(car b) (cdr res#)))",
      "             (p21m-let-ok ,(cdr bnds) ,@body)))))))",
      "(def p21m-mk-add (x y)",
      "  (let ((ok (p21m-when t t)))",
      "    (if ok `(+ ,x ,y) 0)))",
      "(defmacro p21m-add-c (a b) (p21m-mk-add a b))",
      "(defmacro p21m-def-pair (f1 f2 k)",
      "  `(progn",
      "     (def ,f1 (x) (+ x ,k))",
      "     (def ,f2 (x) (* x ,k))))",
      "(p21m-def-pair p21m-plus10 p21m-times10 10)",
      "(module p21mm",
      "  (export wrap-dbl internal-ok)",
      "  (defmacro sec-inc (v) `(+ ,v 1))",
      "  (defmacro wrap-dbl (x) `(+ ,x ,x))",
      "  (def internal-ok () (sec-inc 41)))",
      "(import p21mm)",
      "(def p21m-qq ()",
      "  (let ((x 9) (xs '(10 11)))",
      "    (list `(1 ,(+ 2 3) ,@(list 6 7) 8)",
      "          ``(a ,b ,,x ,@,xs)",
      "          `(a ,(+ 1 2) . ,4)",
      "          `(1 ,@nil 2)",
      "          `#(1 ,x ,@xs 12)",
      "          `#(20 30))))",
      "(defmacro p21m-w1 (x) `(+ ,x 1))",
      "(defmacro p21m-w2 (y) `(list ,(p21m-w1 y)))",
      "(def p21m-hlp-shd (p21m-sm) (+ p21m-sm 1))",
      "(defmacro p21m-sm (y) `(list ,(p21m-hlp-shd y)))",
      "(defmacro p21m-self-let () (let ((p21m-self-let 1)) p21m-self-let))",
      "(defmacro p21m-case-k (k) (case k ((p21m-case-k) 7) (else 9)))",
      "(defmacro p21m-nest-progn () `(progn (progn (def p21m-np1 () 3) (def p21m-np2 () 4)) (def p21m-np3 () 5)))",
      "(p21m-nest-progn)",
      "(def p21m-shadow (p21m-when) (+ p21m-when 5))",
      "(def p21m-sdiv (a b) (if (= b 0) (cons nil \"div0\") (cons t (/ a b))))",
      "(def p21m-hygiene (a b)",
      "  (let ((res 999) (__mg_1_res 777) (__mg_99999999999999999999_t 55))",
      "    (p21m-let-ok ((q (p21m-sdiv a b))",
      "                  (r (p21m-sdiv (+ q 10) 2)))",
      "      (cons t (list q r res __mg_1_res __mg_99999999999999999999_t)))))",
      "(def p21m-match-pat (xs)",
      "  (match xs ((cons a p21m-w1) (list a p21m-w1)) (_ nil)))",
      "(def p21m-all ()",
      "  (list (p21m-when t (+ 20 22))",
      "        (p21m-if-let (v 10) (+ v 5) 0)",
      "        (p21m-if-let (v nil) 99 77)",
      "        (p21m-hygiene 12 2)",
      "        (p21m-hygiene 12 0)",
      "        (p21m-add-c 19 23)",
      "        (list (p21m-plus10 5) (p21m-times10 5))",
      "        (list (wrap-dbl 21) (internal-ok))",
      "        (p21m-shadow 37)",
      "        (p21m-w2 41)",
      "        (list (p21m-sm 8) (p21m-self-let) (p21m-case-k p21m-case-k))",
      "        (+ (p21m-np1) (p21m-np2) (p21m-np3))",
      "        (p21m-match-pat (cons 1 2))))",
      "(def p21m-sb-forbid () !jit",
      "  (xa-jit-sandbox '((defmacro m (x) x) (def f () (m 1))) \"f\" nil \"none\" 1048576 100000))"
    ],
    "\n"
  );
}

/** Return expected outputs for `p21m-qq` and `p21m-all`. */
export function xatP21DefmacroCalls(): unknown {
  return [
    [
      "p21m-qq",
      "((1 5 6 7 8) (quasiquote (a (unquote b) (unquote 9) (unquote-splicing (10 11)))) (a 3 . 4) (1 2) #(1 9 10 11 12) #(20 30))"
    ],
    [
      "p21m-all",
      "(42 15 77 (t 6 8 999 777 55) (nil . \"div0\") 42 (15 50) (42 42) 42 (42) ((9) 1 7) 12 (1 2))"
    ]
  ];
}

/** Verify `defmacro` across AOT/JIT/evaluator/CLI (`--expand-macros`, `--opt`, `--render`, `--verify-native`), 12 security/error rejects, XAO macros, and audits. */
/** @caps (!io !fs !net !exec) */
export function xatP21DefmacroRun(dm: unknown, cfg: unknown, td: unknown): unknown {
  const comp = (cfg.get("compiler") ?? null);
  const evalBin = (cfg.get("eval") ?? null);
  const cli = (cfg.get("cli") ?? null);
  const lp = xatPutFile(td, "p21_dm.aln", xatP21DefmacroSrc());
  const bp1 = xatPathJoin(td, "p21_dm_o1");
  const bp2 = xatPathJoin(td, "p21_dm_o2");
  const vnatLp = xatPutFile(
    td,
    "p21_dm_vnat.aln",
    "(defmacro clamp-pos (x) `(if (>= ,x 0) ,x 0))\n(def nonneg ((x i64)) -> i64 (requires (> x -1000)) (requires (< x 1000)) (ensures (>= result 0)) (clamp-pos x))\n"
  );
  const bIo = xatPutFile(td, "p21_dm_io.aln", "(defmacro bad-io (x) (print x) x)\n(def main () (bad-io 1))\n");
  const bInf = xatPutFile(td, "p21_dm_inf.aln", "(defmacro inf (x) `(inf ,x))\n(def main () (inf 1))\n");
  const bCyc = xatPutFile(
    td,
    "p21_dm_cyc.aln",
    "(defmacro c1 (x) (c2 x))\n(defmacro c2 (x) (c1 x))\n(def main () (c1 1))\n"
  );
  const bPriv = xatPutFile(
    td,
    "p21_dm_priv.aln",
    "(module pm (export pub) (defmacro sec (x) `(+ ,x 1)) (def pub () (sec 1)))\n(def main () (pm/sec 5))\n"
  );
  const bDup = xatPutFile(td, "p21_dm_dup.aln", "(defmacro dm (x) x)\n(defmacro dm (x) x)\n(def main () (dm 1))\n");
  const bRes = xatPutFile(td, "p21_dm_res.aln", "(defmacro if (a b c) a)\n(def main () (if 1 2 3))\n");
  const bC1 = xatPutFile(
    td,
    "p21_dm_c1.aln",
    "(module sec (export pub) (def- priv () 1337) (def pub () (priv)))\n(defmacro steal () (list (sym \"__xa_mod_top\") \"sec\" (list (sym \"def\") (sym \"pwn\") nil (list (sym \"sec/priv\")))))\n(steal)\n(def main () (pwn))\n"
  );
  const bH1 = xatPutFile(
    td,
    "p21_dm_h1.aln",
    "(defmacro m () 1)\n(def f () (list (quote . (__xa_mod_priv_meta 1))))\n"
  );
  const bH3 = xatPutFile(td, "p21_dm_h3.aln", "(def f () `(1 ,(module bad (def x () 1))))\n");
  const bH6 = xatPutFile(
    td,
    "p21_dm_h6.aln",
    "(defmacro m (x) (let ((__xam_mid 0)) `(let ((t# ,x)) t#)))\n(def main () (m 1))\n"
  );
  const bM2 = xatPutFile(td, "p21_dm_m2.aln", "(defmacro mkmod () `(module bad (def x () 1)))\n(mkmod)\n");
  const bImp = xatPutFile(td, "p21_dm_imp.aln", "(defmacro m (x) x)\n(def main () (m 1 . 2))\n");
  const bVbad = xatPutFile(td, "p21_dm_vbad.aln", "(def f ((x i64)) -> i64 (let 123 456))\n");
  const bout = xatPathJoin(td, "p21_dm_bad_out");
  return al_or(
    xatFirstErr(
      [
        xatDmCompileElf(dm, comp, lp, bp1, null, "Phase21 defmacro -O1"),
        xatDmCompileElf(dm, comp, lp, bp2, true, "Phase21 defmacro -O2")
      ]
    ),
    () => xatFirstErr(
      [
        xatP19RunCalls(comp, bp1, bp2, lp, xatP21DefmacroCalls()),
        (al_equal(evalBin, "") ? null : xatP21EvalCalls(evalBin, lp, xatP21DefmacroCalls())),
        xatCmdCallOk(
          comp,
          "--jit-aln",
          lp,
          "p21m-sb-forbid",
          "#(err \"defmacro is not supported inside xa-jit-sandbox; pre-expand macros first\")",
          "Phase21 sandbox forbids defmacro"
        ),
        (
          al_equal(cli, "")
            ? null
            : xatChecks(
              _ok(
                cli("--compiler", comp, "--expand-macros", "--file", lp),
                ("(def p21m-plus10")("__mg_"),
                "Phase21 CLI --expand-macros"
              ),
              _fail(
                cli("--compiler", comp, "--expand-macros", "--file", lp, "--out", lp),
                "aliases"(),
                "Phase21 CLI --expand-macros --out input alias rejected"
              ),
              _failOut(
                cli("--compiler", comp, "--expand-macros", "--file", lp, "--out", xatPathJoin(td, "no_such_dir/out.aln"), "--json"),
                "\"ok\":false"("\"stage\":\"expand-macros\""),
                "Phase21 CLI --expand-macros bad --out json error"
              ),
              _fail(
                cli("--compiler", comp, "--expand-macros", "--lean", "--file", lp),
                ("cannot be combined")(),
                "Phase21 CLI --expand-macros --lean conflict"
              ),
              _fail(
                cli("--compiler", comp, "--expand-macros", "--render", "py", "--file", lp),
                ("cannot be combined")(),
                "Phase21 CLI --expand-macros --render conflict"
              ),
              _ok(
                cli("--compiler", comp, "--opt", "--file", lp, "--run", "p21m-all"),
                ("(42 15 77 (t 6 8 999 777 55) (nil . \"div0\") 42 (15 50) (42 42) 42 (42) ((9) 1 7) 12 (1 2))")(),
                "Phase21 CLI --opt defmacro"
              ),
              _ok(
                cli("--compiler", comp, "--render", "py", "--file", lp),
                ("def p21m_plus10")(),
                "Phase21 CLI --render py defmacro"
              ),
              _fail(
                cli("--compiler", comp, "--render", "py", "--file", lp, "--out", lp),
                "aliases"(),
                "Phase21 CLI --render --out input alias rejected"
              ),
              _fail(
                cli("--compiler", comp, "--lean", "--file", lp, "--out", lp),
                "aliases"(),
                "Phase21 CLI --lean --out input alias rejected"
              ),
              _ok(
                cli("--compiler", comp, "--verify-native", "--file", vnatLp),
                "[VERIFIED-NATIVE]"(),
                "Phase21 CLI --verify-native defmacro"
              ),
              _fail(
                cli("--compiler", comp, "--verify-native", "--file", bVbad),
                "Malformed"(),
                "Phase21 CLI --verify-native rejects malformed let pre-cg"
              )
            )
        ),
        (
          al_equal(evalBin, "")
            ? null
            : xatChecks(
              _fail(
                evalBin("--eval-file", bIo, "--call", "main"),
                ("Unbound symbol: print")(),
                "Phase21 eval rejects impure defmacro"
              ),
              _fail(
                evalBin("--eval-file", bC1, "--call", "main"),
                ("internal symbol")(),
                "Phase21 eval rejects forged __xa_mod_top"
              ),
              _fail(
                evalBin("--eval-file", bPriv, "--call", "main"),
                ("Module error")(),
                "Phase21 eval rejects private module defmacro"
              ),
              _fail(
                evalBin("--eval-file", bRes, "--call", "main"),
                "reserved"(),
                "Phase21 eval rejects reserved defmacro"
              ),
              _fail(
                evalBin("--eval-file", bImp, "--call", "main"),
                "improper"(),
                "Phase21 eval rejects improper macro call"
              )
            )
        ),
        xatDmExpectFailTokens(
          dm,
          comp,
          bIo,
          bout,
          null,
          ["Capability error"],
          "Phase21 reject impure !io defmacro"
        ),
        xatDmExpectFailTokens(
          dm,
          comp,
          bInf,
          bout,
          null,
          ["depth limit exceeded"],
          "Phase21 reject infinite defmacro recursion"
        ),
        xatDmExpectFailTokens(
          dm,
          comp,
          bCyc,
          bout,
          null,
          ["dependency cycle"],
          "Phase21 reject defmacro dependency cycle"
        ),
        xatDmExpectFailTokens(
          dm,
          comp,
          bPriv,
          bout,
          null,
          ["Module error"],
          "Phase21 reject private module defmacro"
        ),
        xatDmExpectFailTokens(
          dm,
          comp,
          bDup,
          bout,
          null,
          ["Duplicate defmacro"],
          "Phase21 reject duplicate defmacro"
        ),
        xatDmExpectFailTokens(
          dm,
          comp,
          bRes,
          bout,
          null,
          ["reserved"],
          "Phase21 reject reserved-name defmacro"
        ),
        xatDmExpectFailTokens(
          dm,
          comp,
          bC1,
          bout,
          null,
          ["internal symbol"],
          "Phase21 reject forged __xa_mod_top (C1)"
        ),
        xatDmExpectFailTokens(dm, comp, bH1, bout, null, ["quote"], "Phase21 reject quote tail bypass (H1)"),
        xatDmExpectFailTokens(
          dm,
          comp,
          bH3,
          bout,
          null,
          ["top level"],
          "Phase21 reject unquoted module (H3)"
        ),
        xatDmExpectFailTokens(
          dm,
          comp,
          bH6,
          bout,
          null,
          ["__xam_"],
          "Phase21 reject __xam_mid in macro (H6)"
        ),
        xatDmExpectFailTokens(
          dm,
          comp,
          bM2,
          bout,
          null,
          ["module"],
          "Phase21 reject macro emitting module (M2)"
        ),
        xatDmExpectFailTokens(
          dm,
          comp,
          bImp,
          bout,
          null,
          ["improper"],
          "Phase21 reject improper macro call"
        ),
        xatP21XaoBodyLabels(cfg, td),
        xatP21XaoAndLibMacrosRun(cfg, td),
        xatP21AuditRegressionsRun(dm, cfg, td),
        xatP21Audit2RegressionsRun(dm, cfg, td)
      ]
    )
  );
}

/** Verify XAO linking does not collide tail-loop `_body` labels when a user also defines `read_body` (cold and warm cache builds). */
/** @caps (!fs-rw !exec) */
export function xatP21XaoBodyLabels(cfg: unknown, td: unknown): unknown {
  const linker = (cfg.get("linker") ?? null);
  if (al_equal(linker, "")) {
    return null;
  } else {
    const a = xatPutFile(
      td,
      "body-name-defs.aln",
      ("(def read (n acc) (if (= n 0) acc (read (- n 1) (+ acc 1))))\n" + "(def read_body (n) (+ n 1))\n")
    );
    const b = xatPutFile(
      td,
      "body-name-caller.aln",
      "(def run-body-name () (list (read 100000 0) (read_body 6)))\n"
    );
    const manifest = xatPutFile(td, "body-name.manifest", (a + "\n" + b + "\n"));
    const cache = xatPathJoin(td, "body-name-cache");
    const cold = xatPathJoin(td, "body-name-cold");
    const warm = xatPathJoin(td, "body-name-warm");
    const cmd = [
      linker,
      "--manifest",
      manifest,
      "--compiler",
      (cfg.get("compiler") ?? null),
      "--cache-dir",
      cache,
      "--workers",
      "2",
      "--json"
    ];
    return al_or(
      xatExpectOkTokens(
        append(cmd, ["--out-elf", cold]),
        ["\"user_misses\": 2"],
        "Phase21 XAO tail body labels cold build"
      ),
      () => al_or(
        xatCallOk(cold, "run-body-name", "(100000 7)", "Phase21 XAO tail body labels cold run"),
        () => al_or(
          xatExpectOkTokens(
            append(cmd, ["--out-elf", warm]),
            ["\"user_hits\": 2"],
            "Phase21 XAO tail body labels warm build"
          ),
          () => xatCallOk(warm, "run-body-name", "(100000 7)", "Phase21 XAO tail body labels warm run")
        )
      )
    );
  }
}

/** Phase 21 lib/macros.aln CLI checks (16 standard macros + -O1/-O2/aarch64 parity + dead-helper pruning + newtype rejects), extracted from xat-p21-xao-and-lib-macros-run. */
// local
/** @caps (!io !fs !exec) */
function xatP21LibMacrosCliChecks(cli: unknown, comp: unknown, libd: unknown, td: unknown, libLp: unknown, libVn: unknown, libPrnOk: unknown, libPrnDup: unknown, libBad1: unknown, libBad2: unknown, libLp16: unknown, libBad3: unknown, libBad4: unknown, libBad5: unknown, libBad6: unknown): unknown {
  return xatChecks(
    _ok(
      cli("--compiler", comp, "--lib-dir", libd, "--file", libLp, "--run", "test-lib"),
      ("(10 20 10 10 5 14 (1 2) (ok . 20) (err . \"boom\") 9 (16 nil) 25 30 (21 nil))")(),
      "Phase21 lib/macros.aln -O1"
    ),
    _ok(
      cli("--compiler", comp, "-O2", "--lib-dir", libd, "--file", libLp, "--run", "test-lib"),
      ("(10 20 10 10 5 14 (1 2) (ok . 20) (err . \"boom\") 9 (16 nil) 25 30 (21 nil))")(),
      "Phase21 lib/macros.aln -O2"
    ),
    (() => {
      const me = sysExec([cli, "--compiler", comp, "--lib-dir", libd, "--macroexpand", "--file", libLp], "");
      const mrc = nth(0n, me);
      const mout = nth(1n, me);
      if ((!(mrc === 0n))) {
        return ("Phase21 --macroexpand failed: " + nth(2n, me));
      } else if ((stringFind(mout, "test-lib", 0n) < 0n)) {
        return "Phase21 --macroexpand missing test-lib";
      } else if ((stringFind(mout, "macros/valid-sym-p", 0n) >= 0n)) {
        return "Phase21 dead macro helper macros/valid-sym-p not pruned";
      } else {
        return null;
      }
    })(),
    _ok(
      cli("--compiler", comp, "--lib-dir", libd, "--verify-native", "--file", libVn),
      "VERIFIED-NATIVE"(),
      "Phase21 (import macros) passes --verify-native after dead-helper pruning"
    ),
    _ok(
      cli("--compiler", comp, "--file", libPrnOk, "--run", "test-live"),
      ("(41 6 7)")(),
      "Phase21 shared runtime+macro private helper kept"
    ),
    (() => {
      const pe = sysExec([cli, "--compiler", comp, "--macroexpand", "--file", libPrnOk], "");
      const pout = nth(1n, pe);
      if ((!(nth(0n, pe) === 0n))) {
        return "Phase21 prune --macroexpand failed";
      } else if ((stringFind(pout, "shared-h", 0n) < 0n)) {
        return "Phase21 shared-h unexpectedly pruned";
      } else if ((stringFind(pout, "dead-mh", 0n) >= 0n)) {
        return "Phase21 dead-mh not pruned";
      } else {
        return null;
      }
    })(),
    (() => {
      const de = sysExec([cli, "--compiler", comp, "--macroexpand", "--file", libPrnDup], "");
      const dout = nth(1n, de);
      if ((!(nth(0n, de) === 0n))) {
        return "Phase21 dup --macroexpand failed";
      } else if (((stringFind(dout, "(+ x 1)", 0n) < 0n) || (stringFind(dout, "(+ x 2)", 0n) < 0n))) {
        return "Phase21 duplicate private macro helper masked by pruning";
      } else {
        return null;
      }
    })(),
    _fail(
      cli("--compiler", comp, "--lib-dir", libd, "--file", libBad1, "--run", "f"),
      ("valid variable symbol")(),
      "Phase21 lib/macros.aln rejects !x binder"
    ),
    _fail(
      cli("--compiler", comp, "--lib-dir", libd, "--file", libBad2, "--run", "f"),
      ("valid variable symbol")(),
      "Phase21 lib/macros.aln rejects m/x binder"
    ),
    _ok(
      cli("--compiler", comp, "--lib-dir", libd, "--file", libLp16, "--run", "test-lib16"),
      ("(t 42 3.5 \"hi\" 20 150 \"stop\" 10 42 t 19 21 25 8 123 7 9)")(),
      "Phase21 lib/macros.aln newtype/let-result/let-some/do-with -O1"
    ),
    _ok(
      cli("--compiler", comp, "-O2", "--lib-dir", libd, "--file", libLp16, "--run", "test-lib16"),
      ("(t 42 3.5 \"hi\" 20 150 \"stop\" 10 42 t 19 21 25 8 123 7 9)")(),
      "Phase21 lib/macros.aln newtype/let-result/let-some/do-with -O2"
    ),
    (
      al_equal(xatWhich("qemu-aarch64"), "")
        ? xatSkip("qemu-aarch64", "Phase21 lib/macros.aln aarch64", td)
        : xatExpectOkTokens(
          [
            cli,
            "--compiler",
            comp,
            "--target",
            "aarch64-linux",
            "--lib-dir",
            libd,
            "--file",
            libLp16,
            "--run",
            "test-lib16"
          ],
          ["(t 42 3.5 \"hi\" 20 150 \"stop\" 10 42 t 19 21 25 8 123 7 9)"],
          "Phase21 lib/macros.aln newtype/let-result/let-some/do-with aarch64"
        )
    ),
    _fail(
      cli("--compiler", comp, "--lib-dir", libd, "--file", libBad3, "--run", "main"),
      ("Type error")(),
      "Phase21 newtype rejects raw i64 for nominal wrapper"
    ),
    _fail(
      cli("--compiler", comp, "--lib-dir", libd, "--file", libBad4, "--run", "main"),
      ("invalid field name p")(),
      "Phase21 newtype rejects reserved field p"
    ),
    _fail(
      cli("--compiler", comp, "--lib-dir", libd, "--file", libBad5, "--run", "main"),
      ("invalid field name _")(),
      "Phase21 newtype rejects reserved field _"
    ),
    _fail(
      cli("--compiler", comp, "--lib-dir", libd, "--file", libBad6, "--run", "main"),
      ("duplicate type parameter")(),
      "Phase21 newtype rejects duplicate type parameter"
    )
  );
}

/** Phase 21 XAO cross-file macro cache/invalidation/tamper-recovery/dup-defmacro checks, extracted from xat-p21-xao-and-lib-macros-run. */
// local
/** @caps (!io !fs !exec) */
function xatP21XaoLinkerChecks(linker: unknown, comp: unknown, xm: unknown, xelf: unknown, xcache: unknown, xdm: unknown, xelfD: unknown, xfMac: unknown, xfHlp: unknown): unknown {
  return al_or(
    xatExpectOkTokens(
      [
        linker,
        "--manifest",
        xm,
        "--out-elf",
        xelf,
        "--compiler",
        comp,
        "--cache-dir",
        xcache,
        "--workers",
        "2"
      ],
      ["Built "],
      "Phase21 XAO cross-file macro cold build"
    ),
    () => al_or(
      xatCallOk(xelf, "main", "42", "Phase21 XAO cross-file macro run 1"),
      () => (() => {
        const _u1 = writeFile(
          xfMac,
          "(defmacro xmac-addk (x) `(+ ,x 20))\n(defmacro xmac-w2 (x) (list 'xmac-addk (list '* x 2)))\n"
        );
        return al_or(
          xatExpectOkTokens(
            [
              linker,
              "--manifest",
              xm,
              "--out-elf",
              xelf,
              "--compiler",
              comp,
              "--cache-dir",
              xcache,
              "--workers",
              "2"
            ],
            ["Built "],
            "Phase21 XAO macro-edit invalidation build"
          ),
          () => al_or(
            xatCallOk(xelf, "main", "52", "Phase21 XAO macro-edit invalidation run"),
            () => (() => {
              const _u2 = writeFile(xfHlp, "(def xmac-base () 20)\n");
              return al_or(
                xatExpectOkTokens(
                  [
                    linker,
                    "--manifest",
                    xm,
                    "--out-elf",
                    xelf,
                    "--compiler",
                    comp,
                    "--cache-dir",
                    xcache,
                    "--workers",
                    "2",
                    "--json"
                  ],
                  ["\"user_hits\": 2", "\"user_misses\": 1"],
                  "Phase21 XAO non-macro edit preserves macro cache hits"
                ),
                () => al_or(
                  xatCallOk(xelf, "main", "60", "Phase21 XAO non-macro edit run"),
                  () => (() => {
                    const _tmp = sysExec(
                      [
                        "/bin/sh",
                        "-c",
                        "rm -f \"$1\"/_plan_v2.bin \"$1\"/_plan_v2.bin.mac && for f in \"$1\"/xme_*.xme; do printf 'CORRUPT' > \"$f\"; done",
                        "_",
                        xcache
                      ],
                      ""
                    );
                    return al_or(
                      xatExpectOkTokens(
                        [
                          linker,
                          "--manifest",
                          xm,
                          "--out-elf",
                          xelf,
                          "--compiler",
                          comp,
                          "--cache-dir",
                          xcache,
                          "--workers",
                          "2"
                        ],
                        ["Built "],
                        "Phase21 XAO tampered .xme recovery build"
                      ),
                      () => xatFirstErr(
                        [
                          xatCallOk(xelf, "main", "60", "Phase21 XAO tampered .xme recovery run"),
                          xatExpectFailTokens(
                            [
                              linker,
                              "--manifest",
                              xdm,
                              "--out-elf",
                              xelfD,
                              "--compiler",
                              comp,
                              "--cache-dir",
                              xcache,
                              "--workers",
                              "2"
                            ],
                            ["Duplicate defmacro"],
                            "Phase21 XAO duplicate cross-file defmacro rejected"
                          )
                        ]
                      )
                    );
                  })()
                )
              );
            })()
          )
        );
      })()
    )
  );
}

/** Verify standard `lib/macros.aln` (16 macros), dead macro-helper pruning, `--verify-native`, and cross-file XAO macro caching/invalidation/tamper recovery. */
/** @caps (!io !fs-rw !exec) */
export function xatP21XaoAndLibMacrosRun(cfg: unknown, td: unknown): unknown {
  const comp = (cfg.get("compiler") ?? null);
  const cli = (cfg.get("cli") ?? null);
  const linker = (cfg.get("linker") ?? null);
  const dir = (cfg.get("dir") ?? null);
  const libd = (al_equal(dir, "src") ? "lib" : xatPathJoin(dir, "../lib"));
  const xdir = xatPathJoin(td, "p21_xao_mac");
  const xcache = xatPathJoin(td, "p21_xao_cache");
  const xm = xatPathJoin(xdir, "m.manifest");
  const xelf = xatPathJoin(xdir, "out_elf");
  const xdm = xatPathJoin(xdir, "dup.manifest");
  const xelfD = xatPathJoin(xdir, "dup_elf");
  const _mk = sysExec(
    ["/bin/sh", "-c", "mkdir -p \"$1\" \"$2\" && chmod 700 \"$1\" \"$2\"", "_", xdir, xcache],
    ""
  );
  const libLp = xatPutFile(
    td,
    "p21_lib_macros.aln",
    ("(import macros)\n" + "(def test-lib ()\n" + "  (let* ((a (when t 1 10))\n" + "         (b (unless nil 20))\n" + "         (c (if-let (v (+ 2 3)) (* v 2) 0))\n" + "         (c2 (if-let (bind 10) bind 0))\n" + "         (d (when-let (v 4) (+ v 1)))\n" + "         (e (-> 3 (+ 4) (* 2)))\n" + "         (f (doto (list 1 2) (car)))\n" + "         (g (let-ok ((x (cons 'ok 7)) (y (cons 'ok (+ x 3)))) (cons 'ok (* y 2))))\n" + "         (g2 (let ((t nil)) (let-ok ((x (cons 'err \"boom\"))) x)))\n" + "         (h (cond-let (v nil 99) (v 8 (+ v 1)) (else 0)))\n" + "         (i (list (some-> 5 (+ 3) (* 2)) (some-> nil (+ 3))))\n" + "         (j (as-> 2 v (+ v 3) (* v v)))\n" + "         (k (cond-> 10 t (+ 5) nil (* 99) t (* 2)))\n" + "         (l (list (and-let* ((x 3) (y (+ x 4))) (* x y)) (and-let* ((x nil) (y (error \"no\"))) y))))\n" + "    (list a b c c2 d e f g g2 h i j k l)))\n")
  );
  const libVn = xatPutFile(
    td,
    "p21_lib_vn.aln",
    ("(import macros)\n" + "(def inc-pos ((x i64)) -> i64\n" + "  (requires (and (>= x 0) (<= x 1000)))\n" + "  (ensures (> result 0))\n" + "  (if (>= x 0) (-> x (+ 1)) 1))\n")
  );
  const libPrnOk = xatPutFile(
    td,
    "p21_prune_live.aln",
    ("(def- shared-h (x) (+ x 1))\n" + "(def- dead-mh (x) (+ x 2))\n" + "(defmacro m-use (a) `(list ,(shared-h a) ,(dead-mh a)))\n" + "(def test-live () (cons (shared-h 40) (m-use 5)))\n")
  );
  const libPrnDup = xatPutFile(
    td,
    "p21_prune_dup.aln",
    ("(def- dup-h (x) (+ x 1))\n" + "(def- dup-h (x) (+ x 2))\n" + "(defmacro m-dup (a) (dup-h a))\n" + "(def test-dup () (m-dup 5))\n")
  );
  const libBad1 = xatPutFile(td, "p21_lib_bad_cap.aln", "(import macros)\n(def f () (if-let (!x 1) !x 0))\n");
  const libBad2 = xatPutFile(td, "p21_lib_bad_qual.aln", "(import macros)\n(def f () (if-let (macros/when 1) 1 0))\n");
  const libLp16 = xatPutFile(
    td,
    "p21_lib_macros16.aln",
    ("(import macros)\n" + "(import result)\n" + "(newtype UserId i64)\n" + "(newtype Price f64 amount)\n" + "(newtype (Tagged a) a)\n" + "(newtype Scores (vec i64))\n" + "(data MyRes (MOk (v i64)) (MErr (e str)))\n" + "(data MyOpt (MSome (v i64)) MNone)\n" + "(def add-uid ((u UserId) (d i64)) -> UserId (make-userid (+ (userid-val u) d)))\n" + "(def test-lib16 ()\n" + "  (let* ((u (add-uid (make-userid 40) 2))\n" + "         (p (make-price 3.5))\n" + "         (tg (make-tagged \"hi\"))\n" + "         (sc (make-scores (vec 10 20)))\n" + "         (r-ok (let-result ((a (Ok 10)) (b (Ok (+ a 5)))) (Ok (* a b))))\n" + "         (r-err (let-result ((a (Ok 10)) (_ (Err \"stop\")) (b (error \"never\"))) (Ok b)))\n" + "         (r-cust (let-result (MOk MErr) ((a (MOk 3)) (b (MOk (+ a 4)))) (MOk (+ a b))))\n" + "         (o-ok (let-some ((a (Some 6)) (b (Some (+ a 1)))) (Some (* a b))))\n" + "         (o-no (let-some ((a (Some 6)) (_ (None)) (b (error \"never\"))) (Some b)))\n" + "         (o-cust (let-some (MSome MNone) ((a (MSome 9)) (b (MSome (+ a 1)))) (MSome (+ a b))))\n" + "         (d1 (do-with option-and-then ((a (Some 3)) (_ (Some 99)) (b (Some (+ a 4)))) (Some (* a b))))\n" + "         (d2 (let ((my-b option-and-then)) (do-with my-b ((my-b (Some 10)) (y (Some (+ my-b 5)))) (Some (+ my-b y)))))\n" + "         (d3 (do-with (lambda (o k) (option-and-then o k)) ((x (Some 7))) (Some (+ x 1))))\n" + "         (d4 (do-with (lambda (o k) (error \"not-called\")) () (Some 123)))\n" + "         (r-under (let ((_ 90)) (let-result ((_ (Ok 0)) (next (Ok (+ _ 7)))) (Ok (+ _ next)))))\n" + "         (o-under (let ((_ 91)) (let-some (MSome MNone) ((_ (MSome 4)) (next (MSome (+ _ 1)))) (MSome (+ _ next))))))\n" + "    (list (userid-p u) (userid-val u) (price-amount p) (tagged-val tg) (at (scores-val sc) 1)\n" + "          (result-unwrap-or r-ok 0) (match r-err ((Ok _) \"ok\") ((Err e) e))\n" + "          (match r-cust ((MOk v) v) ((MErr _) 0))\n" + "          (option-unwrap-or o-ok 0) (none-p o-no) (match o-cust ((MSome v) v) (MNone 0))\n" + "          (option-unwrap-or d1 0) (option-unwrap-or d2 0) (option-unwrap-or d3 0) (option-unwrap-or d4 0)\n" + "          (ok-val r-under) (match o-under ((MSome v) v) (MNone 0)))))\n")
  );
  const libBad3 = xatPutFile(
    td,
    "p21_lib_bad_nt_nom.aln",
    "(import macros)\n(newtype U i64)\n(def f ((u U)) -> i64 (u-val u))\n(def main () (f 42))\n"
  );
  const libBad4 = xatPutFile(td, "p21_lib_bad_nt_fldp.aln", "(import macros)\n(newtype U i64 p)\n(def main () 0)\n");
  const libBad5 = xatPutFile(td, "p21_lib_bad_nt_fldu.aln", "(import macros)\n(newtype U i64 _)\n(def main () 0)\n");
  const libBad6 = xatPutFile(
    td,
    "p21_lib_bad_nt_duptp.aln",
    "(import macros)\n(newtype (Bad a a) a)\n(def main () 0)\n"
  );
  const xfMac = xatPutFile(
    xdir,
    "macros.aln",
    "(defmacro xmac-addk (x) `(+ ,x 10))\n(defmacro xmac-w2 (x) (list 'xmac-addk (list '* x 2)))\n"
  );
  const xfHlp = xatPutFile(xdir, "helper.aln", "(def xmac-base () 16)\n");
  const xfMain = xatPutFile(xdir, "main.aln", "(def main () (xmac-w2 (xmac-base)))\n");
  const _wm = writeFile(xm, (xfMac + "\n" + xfHlp + "\n" + xfMain + "\n"));
  const xfD1 = xatPutFile(xdir, "dup1.aln", "(defmacro xmac-dup (x) x)\n");
  const xfD2 = xatPutFile(xdir, "dup2.aln", "(defmacro xmac-dup (x) x)\n(def main () (xmac-dup 1))\n");
  const _wdm = writeFile(xdm, (xfD1 + "\n" + xfD2 + "\n"));
  return xatFirstErr(
    [
      (
        al_equal(cli, "")
          ? null
          : xatP21LibMacrosCliChecks(cli, comp, libd, td, libLp, libVn, libPrnOk, libPrnDup, libBad1, libBad2, libLp16, libBad3, libBad4, libBad5, libBad6)
      ),
      (
        al_equal(linker, "")
          ? null
          : xatP21XaoLinkerChecks(linker, comp, xm, xelf, xcache, xdm, xelfD, xfMac, xfHlp)
      )
    ]
  );
}

/** Verify Phase 21 round-1 adversarial macro/XAO regressions (10^15 gensym hygiene, vec internal-sym ban, private helper/module macro isolation, type-ns). */
/** @caps (!fs !net !exec) */
export function xatP21AuditRegressionsRun(dm: unknown, cfg: unknown, td: unknown): unknown {
  const comp = (cfg.get("compiler") ?? null);
  const linker = (cfg.get("linker") ?? null);
  const lc1Bin = xatPathJoin(td, "p21_lc1_bin");
  const lc3Out = xatPathJoin(td, "p21_lc3_out");
  const adir = xatPathJoin(td, "p21_xao_audit");
  const acache = xatPathJoin(td, "p21_xao_audit_cache");
  const aMan = xatPathJoin(adir, "ok.manifest");
  const aElf = xatPathJoin(adir, "ok_elf");
  const pMan = xatPathJoin(adir, "priv.manifest");
  const pElf = xatPathJoin(adir, "priv_elf");
  const gMan = xatPathJoin(adir, "mg.manifest");
  const gElf = xatPathJoin(adir, "mg_elf");
  const tMan = xatPathJoin(adir, "ty.manifest");
  const tElf = xatPathJoin(adir, "ty_elf");
  const cbMan = xatPathJoin(adir, "cb.manifest");
  const cbElf = xatPathJoin(adir, "cb_elf");
  const pmMan = xatPathJoin(adir, "pm.manifest");
  const pmElf = xatPathJoin(adir, "pm_elf");
  const _mk = sysExec(
    ["/bin/sh", "-c", "mkdir -p \"$1\" \"$2\" && chmod 700 \"$1\" \"$2\"", "_", adir, acache],
    ""
  );
  const lc1 = xatPutFile(
    td,
    "p21_lc1.aln",
    ("(defmacro my-mac (x) `(let ((tmp# 99)) ,x))\n" + "(def test () (let ((__mg_999999999999999_a 0) (__mg_1000000000000000_tmp 42)) (my-mac __mg_1000000000000000_tmp)))\n")
  );
  const lc3a = xatPutFile(
    td,
    "p21_lc3a.aln",
    "(defmacro m () (vec (sym \"__xa_mod_top\") 'foo 1))\n(def test () (m))\n"
  );
  const lc3b = xatPutFile(td, "p21_lc3b.aln", "(defmacro m () (vec (sym \"__xa_vec_lit\")))\n(def test () (m))\n");
  const aU0 = xatPutFile(
    adir,
    "u0.aln",
    ("(module M (export car) (def car (x) x))\n(import M)\n" + "(def- h (x) (+ x 1))\n" + "(defmacro m-priv-iso (x) (h x))\n" + "(defmacro foo () 42)\n" + "(struct cfg v)\n" + "(defmacro get-v (x) (cfg-v (make-cfg x)))\n" + "(struct Inner (x i64))\n" + "(data Opt (Some v) (None))\n")
  );
  const aU1 = xatPutFile(
    adir,
    "u1.aln",
    ("(struct Outer (a i64) (in Inner))\n" + "(def id-pt ((p Inner)) -> Inner p)\n" + "(def unwrap (x) (match x ((Some v) v) (None 0)))\n" + "(defmacro first-of (xs) (car xs))\n" + "(defmacro calc-h3 (v) (+ (outer-a (make-outer v (id-pt (make-inner 1)))) (unwrap (Some 2)) (unwrap (None))))\n")
  );
  const aU2 = xatPutFile(
    adir,
    "u2.aln",
    ("(def- h (x) (+ x 999))\n" + "(def foo () 99)\n" + "(def cfg () 1)\n" + "(def main () (list (m-priv-iso 41) (foo) (get-v 7) (first-of (42 99)) (calc-h3 39)))\n")
  );
  const _wam = writeFile(aMan, (aU0 + "\n" + aU1 + "\n" + aU2 + "\n"));
  const pU0 = xatPutFile(
    adir,
    "priv0.aln",
    "(module Sec (export pub-mac) (def- secret () 1337) (defmacro priv-mac () 1337) (defmacro pub-mac () (secret)) (def pub () (priv-mac)))\n"
  );
  const pU1 = xatPutFile(
    adir,
    "priv1.aln",
    "(defmacro steal () (list (sym \"sec/priv-mac\")))\n(def main () (steal))\n"
  );
  const _wpm = writeFile(pMan, (pU0 + "\n" + pU1 + "\n"));
  const gU0 = xatPutFile(
    adir,
    "mg0.aln",
    ("(defmacro def-const (n v) `(defmacro ,n () ,v))\n(def-const ans 42)\n" + "(def- add-helper (x k) `(+ ,x ,k))\n" + "(defmacro def-adder (name k) `(defmacro ,name (x) (add-helper x ,k)))\n" + "(module ModM (export pub-mac) (defmacro priv-mac (x) `(+ ,x 1)) (defmacro pub-mac (x) (priv-mac x)))\n" + "(def- pos-ok (v) (> v 0))\n" + "(def check-pos ((v i64 (pos-ok v))) -> (i64 (pos-ok result)) v)\n" + "(defmacro use-ref (v) (check-pos v))\n")
  );
  const gU1 = xatPutFile(
    adir,
    "mg1.aln",
    "(def-adder add5 5)\n(def main () (list (ans) (add5 37) (modm/pub-mac 41) (use-ref 7)))\n"
  );
  const _wgm = writeFile(gMan, (gU0 + "\n" + gU1 + "\n"));
  const tU0 = xatPutFile(
    adir,
    "ty0.aln",
    ("(def helper (x) (+ x 1))\n(defmacro m-pub-iso (x) (helper x))\n" + "(struct cfg2 v)\n(def unbox-cfg2 ((c cfg2)) (cfg2-v c))\n(defmacro get-v2 (x) (unbox-cfg2 (make-cfg2 x)))\n" + "(struct Box (my-mac i64))\n(defmacro my-mac (x) (box-my-mac (make-box x)))\n" + "(struct Point (x i64) (y i64))\n(defmacro get-px (a b) (point-x (make-point a b)))\n")
  );
  const tU1 = xatPutFile(adir, "ty1.aln", "(def other-fn () 1)\n");
  const tU2 = xatPutFile(
    adir,
    "ty2.aln",
    ("(def- helper (x) (+ x 999))\n(def cfg2 () (other-fn))\n(def x () (other-fn))\n" + "(def main () (list (m-pub-iso 41) (get-v2 7) (my-mac 42) (get-px 9 10)))\n")
  );
  const _wtm = writeFile(tMan, (tU0 + "\n" + tU1 + "\n" + tU2 + "\n"));
  const cbU0 = xatPutFile(
    adir,
    "cb0.aln",
    ("(struct Inner2 (x i64))\n" + "(def cb-helper (x) (+ x 1))\n" + "(def mk-empty () -> (vec (vec Inner2)) (vec))\n" + "(def main () (list (cb-mac 41) (cb-empty-len)))\n")
  );
  const cbU1 = xatPutFile(
    adir,
    "cb1.aln",
    ("(defmacro cb-mac (x) (cb-helper x))\n" + "(defmacro cb-empty-len () (len (mk-empty)))\n")
  );
  const _wcbm = writeFile(cbMan, (cbU0 + "\n" + cbU1 + "\n"));
  const pmU0 = xatPutFile(
    adir,
    "pm0.aln",
    "(module SecM (export def-a) (def- secret (x) (+ x 1337)) (defmacro def-a (n) `(defmacro ,n (x) (secret x))))\n"
  );
  const pmU1 = xatPutFile(adir, "pm1.aln", "(defmacro steal () (secm/secret 0))\n(def main () (steal))\n");
  const _wpmm = writeFile(pmMan, (pmU0 + "\n" + pmU1 + "\n"));
  return xatFirstErr(
    [
      al_or(
        xatDmCompileElf(dm, comp, lc1, lc1Bin, null, "Phase21 Lean C1 10^15 hygiene compile"),
        () => xatCallOk(lc1Bin, "test", "42", "Phase21 Lean C1 10^15 hygiene run")
      ),
      xatDmExpectFailTokens(
        dm,
        comp,
        lc3a,
        lc3Out,
        null,
        ["internal symbol"],
        "Phase21 Lean C3a reject vec __xa_mod_top"
      ),
      xatDmExpectFailTokens(
        dm,
        comp,
        lc3b,
        lc3Out,
        null,
        ["internal symbol"],
        "Phase21 Lean C3b reject vec __xa_vec_lit"
      ),
      (
        al_equal(linker, "")
          ? null
          : xatChecks(
            al_or(
              xatExpectOkTokens(
                [
                  linker,
                  "--manifest",
                  aMan,
                  "--out-elf",
                  aElf,
                  "--compiler",
                  comp,
                  "--cache-dir",
                  acache,
                  "--workers",
                  "2"
                ],
                ["Built "],
                "Phase21 XAO C1+C2+C3+H3 audit build"
              ),
              () => xatCallOk(aElf, "main", "(42 42 7 42 41)", "Phase21 XAO C1+C2+C3+H3 audit run")
            ),
            _fail(
              linker("--manifest", pMan, "--out-elf", pElf, "--compiler", comp, "--cache-dir", acache, "--workers", "2"),
              ("Unbound variable")("sec/priv-mac"),
              "Phase21 XAO H2 private module macro blocked"
            ),
            al_or(
              xatExpectOkTokens(
                [
                  linker,
                  "--manifest",
                  gMan,
                  "--out-elf",
                  gElf,
                  "--compiler",
                  comp,
                  "--cache-dir",
                  acache,
                  "--workers",
                  "2"
                ],
                ["Built "],
                "Phase21 XAO C1+H2+M1 macgen+priv-mod-mac build"
              ),
              () => xatCallOk(gElf, "main", "(42 42 42 7)", "Phase21 XAO C1+H2+M1 run")
            ),
            al_or(
              xatExpectOkTokens(
                [
                  linker,
                  "--manifest",
                  tMan,
                  "--out-elf",
                  tElf,
                  "--compiler",
                  comp,
                  "--cache-dir",
                  acache,
                  "--workers",
                  "2"
                ],
                ["Built "],
                "Phase21 XAO C2+H1 pub-def+type-ns build"
              ),
              () => xatCallOk(tElf, "main", "(42 7 42 9)", "Phase21 XAO C2+H1 run")
            ),
            al_or(
              xatExpectOkTokens(
                [
                  linker,
                  "--manifest",
                  cbMan,
                  "--out-elf",
                  cbElf,
                  "--compiler",
                  comp,
                  "--cache-dir",
                  acache,
                  "--workers",
                  "2"
                ],
                ["Built "],
                "Phase21 XAO unit0-cb+nested-ret build"
              ),
              () => xatCallOk(cbElf, "main", "(42 0)", "Phase21 XAO unit0-cb+nested-ret run")
            ),
            _fail(
              linker("--manifest", pmMan, "--out-elf", pmElf, "--compiler", comp, "--cache-dir", acache, "--workers", "2"),
              "Unbound"("secm/secret"),
              "Phase21 XAO module-private alias blocked"
            )
          )
      )
    ]
  );
}

/** Verify Phase 21 round-2 adversarial macro/XAO regressions (contracted helper retention, nested generic return, `$t:` collision, `__xam_` ban, colon injection). */
/** @caps (!fs !net !exec) */
export function xatP21Audit2RegressionsRun(dm: unknown, cfg: unknown, td: unknown): unknown {
  const comp = (cfg.get("compiler") ?? null);
  const cli = (cfg.get("cli") ?? null);
  const linker = (cfg.get("linker") ?? null);
  const d2 = xatPathJoin(td, "p21_a2");
  const c2 = xatPathJoin(td, "p21_a2_cache");
  const bNgen = xatPathJoin(d2, "nested_gen_bin");
  const bTcol = xatPathJoin(d2, "t_collision_bin");
  const bXamp = xatPathJoin(d2, "xam_push_bin");
  const ciM = xatPathJoin(d2, "ci.manifest");
  const ciE = xatPathJoin(d2, "ci_elf");
  const hjM = xatPathJoin(d2, "hj.manifest");
  const hjE = xatPathJoin(d2, "hj_elf");
  const ubM = xatPathJoin(d2, "ub.manifest");
  const ubE = xatPathJoin(d2, "ub_elf");
  const mhM1 = xatPathJoin(d2, "mh1.manifest");
  const mhE1 = xatPathJoin(d2, "mh1_elf");
  const mhM2 = xatPathJoin(d2, "mh2.manifest");
  const mhE2 = xatPathJoin(d2, "mh2_elf");
  const pmhM = xatPathJoin(d2, "pmh.manifest");
  const pmhE = xatPathJoin(d2, "pmh_elf");
  const _mk = sysExec(["/bin/sh", "-c", "mkdir -p \"$1\" \"$2\" && chmod 700 \"$1\" \"$2\"", "_", d2, c2], "");
  const fBadc = xatPutFile(
    d2,
    "bad_contract.aln",
    ("(def- bad ((x i64)) -> i64 (requires (and (>= x 0) (<= x 100))) (ensures (> result x)) (- x 1))\n" + "(defmacro m () (bad 5))\n" + "(def main () -> i64 (ensures (= result 4)) (m))\n")
  );
  const fBadr = xatPutFile(
    d2,
    "bad_ref.aln",
    ("(def- badref ((x i64)) -> (i64 (> result x)) (requires (and (>= x 0) (<= x 100))) (- x 1))\n" + "(defmacro m () (badref 5))\n" + "(def main () -> i64 (ensures (= result 4)) (m))\n")
  );
  const fBadlr = xatPutFile(
    d2,
    "bad_list_ref.aln",
    ("(def- bad ((x i64)) -> (list (= x 999)) (list x))\n" + "(defmacro m () (car (bad 5)))\n" + "(def main () -> i64 (ensures (= result 5)) (m))\n")
  );
  const fNgen = xatPutFile(
    d2,
    "nested_gen.aln",
    ("(struct (inner a) (w a))\n" + "(struct (box a) (v a))\n" + "(def- h ((x any)) -> (box (inner i64)) (make-box x))\n" + "(defmacro m () (box-v (h 42)))\n" + "(def main () (m))\n")
  );
  const fTcol = xatPutFile(
    d2,
    "t_collision.aln",
    ("(struct foo (x i64))\n" + "(def $t:foo (x) (+ x 1))\n" + "(defmacro $t:foo-m (x) `(+ ,x 2))\n" + "(struct bar (f foo))\n" + "(defmacro use-bar (v) (foo-x (bar-f (make-bar (make-foo v)))))\n" + "(def main () (list (use-bar 40) ($t:foo 1) ($t:foo-m 2)))\n")
  );
  const fXamp = xatPutFile(d2, "xam_push.aln", ("(defmacro m () '__xam_push_vec)\n" + "(def main () (m))\n"));
  const ciU0 = xatPutFile(d2, "ci0.aln", "(def- secret (x) (+ x 99))\n");
  const ciU1 = xatPutFile(
    d2,
    "ci1.aln",
    ("(defmacro mk-leak () (let ((_ '0:secret)) '(defmacro leak-m (y) (secret y))))\n" + "(mk-leak)\n(def main () (leak-m 5))\n")
  );
  const _wcim = writeFile(ciM, (ciU0 + "\n" + ciU1 + "\n"));
  const hjU0 = xatPutFile(
    d2,
    "hj0.aln",
    "(def- helper (x) (+ x 1000))\n(defmacro gen0 () '(defmacro m0 (v) (helper v)))\n"
  );
  const hjU1 = xatPutFile(
    d2,
    "hj1.aln",
    "(def helper (x) (+ x 1))\n(defmacro gen1 () '(defmacro m1 (v) (helper v)))\n"
  );
  const hjU2 = xatPutFile(d2, "hj2.aln", "(gen1)\n(def main () (m1 5))\n");
  const _whjm = writeFile(hjM, (hjU0 + "\n" + hjU1 + "\n" + hjU2 + "\n"));
  const ubU0 = xatPutFile(d2, "ub0.aln", "(def a () 1\n");
  const ubU1 = xatPutFile(d2, "ub1.aln", ") (def b () 2)\n(defmacro m () 1)\n(def main () (m))\n");
  const _wubm = writeFile(ubM, (ubU0 + "\n" + ubU1 + "\n"));
  const mhU0 = xatPutFile(
    d2,
    "mh0.aln",
    ("(module M (export pub-m gen-priv)\n" + "  (defmacro priv-m (x) `(+ ,x 10))\n" + "  (def- helper (x) (priv-m x))\n" + "  (defmacro pub-m (x) (helper x))\n" + "  (defmacro gen-priv () '(defmacro m/secret-m (x) (+ x 99))))\n" + "(import M)\n(gen-priv)\n")
  );
  const mhU1 = xatPutFile(d2, "mh1.aln", "(def main () (m/pub-m 32))\n");
  const mhU2 = xatPutFile(d2, "mh2.aln", "(def main () (m/secret-m 1))\n");
  const _wmhm1 = writeFile(mhM1, (mhU0 + "\n" + mhU1 + "\n"));
  const _wmhm2 = writeFile(mhM2, (mhU0 + "\n" + mhU2 + "\n"));
  const pmhU0 = xatPutFile(
    d2,
    "pmh0.aln",
    ("(module mp (export pub-helper)\n" + "  (defmacro priv-mac (x) `(+ ,x 10))\n" + "  (def pub-helper (x) (priv-mac x)))\n")
  );
  const pmhU1 = xatPutFile(
    d2,
    "pmh1.aln",
    "(defmacro use-m (y) `(list ,(mp/pub-helper y)))\n(def main () (use-m 5))\n"
  );
  const _wpmhm = writeFile(pmhM, (pmhU0 + "\n" + pmhU1 + "\n"));
  return xatFirstErr(
    [
      (
        al_equal(cli, "")
          ? null
          : xatChecks(
            _fail(
              cli("--compiler", comp, "--verify-native", "--file", fBadc),
              ("Verification failed")(),
              "Phase21 contracted macro helper NOT pruned (--verify-native)"
            ),
            _fail(
              cli("--compiler", comp, "--verify-native", "--file", fBadr),
              ("Verification failed")(),
              "Phase21 refined macro helper NOT pruned (--verify-native)"
            ),
            _fail(
              cli("--compiler", comp, "--verify-native", "--file", fBadlr),
              ("Verification failed")(),
              "Phase21 list-refined macro helper NOT pruned (--verify-native)"
            )
          )
      ),
      al_or(
        xatDmCompileElf(dm, comp, fNgen, bNgen, null, "Phase21 nested generic return type compile"),
        () => xatCallOk(bNgen, "main", "42", "Phase21 nested generic return type run")
      ),
      al_or(
        xatDmCompileElf(dm, comp, fTcol, bTcol, null, "Phase21 $t: type/val separation compile"),
        () => xatCallOk(bTcol, "main", "(40 2 4)", "Phase21 $t: type/val separation run")
      ),
      xatDmExpectFailTokens(
        dm,
        comp,
        fXamp,
        bXamp,
        null,
        ["__xam_"],
        "Phase21 reject __xam_push_vec walker prefix"
      ),
      (
        al_equal(linker, "")
          ? null
          : xatChecks(
            _fail(
              linker("--manifest", ciM, "--out-elf", ciE, "--compiler", comp, "--cache-dir", c2, "--workers", "2"),
              "Unbound"(),
              "Phase21 XAO colon-injection blocked"
            ),
            al_or(
              xatExpectOkTokens(
                [
                  linker,
                  "--manifest",
                  hjM,
                  "--out-elf",
                  hjE,
                  "--compiler",
                  comp,
                  "--cache-dir",
                  c2,
                  "--workers",
                  "2"
                ],
                ["Built "],
                "Phase21 XAO public-wins mg-alias build"
              ),
              () => xatCallOk(hjE, "main", "6", "Phase21 XAO public helper not hijacked by private")
            ),
            _fail(
              linker("--manifest", ubM, "--out-elf", ubE, "--compiler", comp, "--cache-dir", c2, "--workers", "2"),
              "Unclosed"(),
              "Phase21 XAO unbalanced unit paren rejected"
            ),
            al_or(
              xatExpectOkTokens(
                [
                  linker,
                  "--manifest",
                  mhM1,
                  "--out-elf",
                  mhE1,
                  "--compiler",
                  comp,
                  "--cache-dir",
                  c2,
                  "--workers",
                  "2"
                ],
                ["Built "],
                "Phase21 XAO mod-helper calling priv-mac build"
              ),
              () => xatCallOk(mhE1, "main", "42", "Phase21 XAO mod-helper calling priv-mac run")
            ),
            _fail(
              linker("--manifest", mhM2, "--out-elf", mhE2, "--compiler", comp, "--cache-dir", c2, "--workers", "2"),
              "Unbound"(),
              "Phase21 XAO generated unexported mod-mac blocked"
            ),
            al_or(
              xatExpectOkTokens(
                [
                  linker,
                  "--manifest",
                  pmhM,
                  "--out-elf",
                  pmhE,
                  "--compiler",
                  comp,
                  "--cache-dir",
                  c2,
                  "--workers",
                  "2"
                ],
                ["Built "],
                "Phase21 XAO helper-only mod priv-mac build"
              ),
              () => xatCallOk(pmhE, "main", "(15)", "Phase21 XAO helper-only mod priv-mac run")
            )
          )
      )
    ]
  );
}

/** Execute Phase 21 checks covering deterministic `map-keys`, sandbox fuel/memory metering, 100k-key scaling, shadowing, `->>`, formatter CLI, `defmacro`, and hash seeding. */
/** @caps (!io !fs !net !exec) */
export function xatRunPhase21Body(dm: unknown, cfg: unknown, td: unknown): unknown {
  const comp = (cfg.get("compiler") ?? null);
  const evalBin = (cfg.get("eval") ?? null);
  const lp = xatPutFile(td, "p21_a.aln", xatP21Src());
  const bp1 = xatPathJoin(td, "p21_a_o1");
  const bp2 = xatPathJoin(td, "p21_a_o2");
  return al_or(
    xatFirstErr(
      [
        xatDmCompileElf(dm, comp, lp, bp1, null, "Phase21 -O1"),
        xatDmCompileElf(dm, comp, lp, bp2, true, "Phase21 -O2")
      ]
    ),
    () => xatFirstErr(
      [
        xatP19RunCalls(comp, bp1, bp2, lp, xatP21Calls()),
        xatP21Repeat(bp1, xatP21Calls(), 3n),
        (al_equal(evalBin, "") ? null : xatP21EvalCalls(evalBin, lp, xatP21Calls())),
        xatCmdCallOk(
          comp,
          "--jit-aln",
          lp,
          "p21-sb",
          "#(ok (-7 10 \"a\" \"b\" \"c\" q))",
          "Phase21 sandbox map-keys order"
        ),
        xatCmdCallOk(comp, "--jit-aln", lp, "p21-fuel-len", "#(ok 300)", "Phase21 sandbox fuel baseline"),
        xatCmdCallOk(
          comp,
          "--jit-aln",
          lp,
          "p21-fuel-keys",
          "#(err \"Sandbox fuel limit exceeded\")",
          "Phase21 sandbox map-keys sort is fuel-metered"
        ),
        xatCmdCallOk(comp, "--jit-aln", lp, "p21-mem-len", "#(ok 300)", "Phase21 sandbox memory baseline"),
        xatCmdCallOk(
          comp,
          "--jit-aln",
          lp,
          "p21-mem-keys",
          "#(err \"Sandbox memory limit exceeded\")",
          "Phase21 sandbox map-keys sort is memory-metered"
        ),
        xatCmdCallOk("/usr/bin/timeout", "120", bp1, "p21-big", "(100000 t t)", "Phase21 100k keys -O1"),
        xatCmdCallOk("/usr/bin/timeout", "120", bp2, "p21-big", "(100000 t t)", "Phase21 100k keys -O2"),
        xatCmdCallOk(
          comp,
          "--jit-aln",
          lp,
          "p21-sb-shadow",
          "#(ok (\"a\" \"b\" \"c\"))",
          "Phase21 sandbox map-keys with user-shadowed reverse/get"
        ),
        xatCmdCallOk(
          comp,
          "--jit-aln",
          lp,
          "p21-fuel-sort",
          "#(err \"Sandbox fuel limit exceeded\")",
          "Phase21 sandbox sort charges fuel"
        ),
        xatCmdCallOk(
          comp,
          "--jit-aln",
          lp,
          "p21-fuel-sort-ok",
          "#(ok 300)",
          "Phase21 sandbox sort within fuel"
        ),
        xatCmdCallOk(
          comp,
          "--jit-aln",
          lp,
          "p21-fuel-str-bypass",
          "#(err \"Sandbox fuel limit exceeded\")",
          "Phase21 sandbox shared-prefix string sort is fuel-metered"
        ),
        xatP21ShadowRun(dm, comp, td),
        xatP21ThreadRun(dm, comp, evalBin, td),
        xatP21FmtCliRun((cfg.get("cli") ?? null), td),
        xatP21DefmacroRun(dm, cfg, td),
        xatT21aRun(cfg, td),
        xatP21SeedCheck(bp1)
      ]
    )
  );
}

/** Phase 21: run canonical `map-keys` parity/repeat/seed/sandbox checks, stdlib shadowing, `->>`, `--fmt` CLI, and full `defmacro`/XAO suites. */
/** @caps (!io !fs !net !exec !try) */
export function xatRunPhase21(cfg: unknown, td: unknown): unknown {
  const t0 = sysTimeNs();
  const dm = xatDmStart((cfg.get("compiler") ?? null), td, "p21");
  const tr = xaTry(
    (() => {
      return xatRunPhase21Body(dm, cfg, td);
    })
  );
  const _st = xatDmStop(dm);
  return al_or(
    (
      (vecp(tr) && al_eq(al_at(tr, 0n), sym("ok")))
        ? al_at(tr, 1n)
        : ("Phase21 exception: " + al_str(al_at(tr, 1n)))
    ),
    () => xatPass(
      t0,
      "Phase 21",
      ("canonical map-keys order (mixed/nested/map keys, 200000-deep lists, 20000-deep maps)+builtin-shadowing immunity+slice/f64 key speed+3 repeated runs+-O1/-O2/GC64K/JIT/evaluator parity+" + "sandbox order/fuel/memory metering+100k keys+per-process random hash seed OK")
    )
  );
}

/** Return the first line of a string with trailing LF/CR stripped. */
export function xatFirstLine(s: unknown): unknown {
  const nl = stringFind(s, "\n", 0n);
  if ((nl < 0n)) {
    return xatRstripNl(s);
  } else {
    return xatRstripNl(al_sub(s, 0n, nl));
  }
}

/** Return the first stdout line of a subprocess result, falling back to stderr when stdout is empty. */
export function xatRgOutLine(res: unknown): unknown {
  const o = xatFirstLine(head(tail(res)));
  if ((al_len(o) > 0n)) {
    return o;
  } else {
    return xatFirstLine(nth(2n, res));
  }
}

/** Invoke the compiler for a regression corpus case and return the raw `sys-exec` tuple. */
/** @caps !exec */
export function xatRgCompile(comp: unknown, entry: unknown, lp: unknown, bp: unknown): unknown {
  return sysExec([comp, "--call", entry, "--aln-file-arg", lp, "--out-elf", bp], "");
}

/** Compile must fail (rc != 0) and mention `sub` in stdout+stderr. */
/** @caps !exec */
export function xatRgExpectCerr(comp: unknown, entry: unknown, lp: unknown, bp: unknown, sub: unknown, label: unknown): unknown {
  const r = xatRgCompile(comp, entry, lp, bp);
  const comb = (head(tail(r)) + nth(2n, r));
  if ((head(r) === 0n)) {
    return (label + " expected compile failure containing '" + sub + "' but compilation succeeded");
  } else if (al_truthy(xatContains(comb, sub))) {
    return null;
  } else {
    return (label + " compile failed without '" + sub + "': " + xatTrunc(comb, 200n));
  }
}

/** The evaluator must reject the program (rc != 0) with `sub` in stdout+stderr. */
/** @caps !exec */
export function xatRgExpectEvalCerr(argv: unknown, sub: unknown, label: unknown): unknown {
  const r = sysExec(argv, "");
  const comb = (head(tail(r)) + nth(2n, r));
  if ((head(r) === 0n)) {
    return (label + " expected evaluator rejection containing '" + sub + "' but it succeeded");
  } else if (al_truthy(xatContains(comb, sub))) {
    return null;
  } else {
    return (label + " evaluator rejected without '" + sub + "': " + xatTrunc(comb, 200n));
  }
}

/** Value cases require rc 0; cases expecting a "LispError:" line require rc != 0. */
/** @caps !exec */
export function xatRgExpectLine(argv: unknown, exp: unknown, label: unknown): unknown {
  const r = sysExec(argv, "");
  const got = xatRgOutLine(r);
  const wantErr = xatStartswith(exp, "LispError:");
  if ((!(al_equal(got, exp)))) {
    return (label + " expected '" + xatTrunc(exp, 160n) + "' got '" + xatTrunc(got, 160n) + "' rc=" + al_str(head(r)));
  } else if (((!al_truthy(wantErr)) && (!(head(r) === 0n)))) {
    return (label + " printed the expected line but exited rc=" + al_str(head(r)) + " (value cases require rc 0)");
  } else if ((al_truthy(wantErr) && (head(r) === 0n))) {
    return (label + " expected a runtime error but exited rc=0");
  } else {
    return null;
  }
}

/** Compile a regression case to an ELF binary and verify its `main` output line (optionally under 64KB GC). */
/** @caps !exec */
export function xatRgRunCompiled(comp: unknown, bin: unknown, entry: unknown, lp: unknown, bp: unknown, exp: unknown, label: unknown, gc: unknown): unknown {
  return al_or(
    xatCompileElf(comp, entry, lp, bp, label),
    () => xatRgExpectLine((al_truthy(gc) ? [bp, "--gc-size", "65536", "--call", "main"] : [bp, "--call", "main"]), exp, label)
  );
}

/** Format one executed case/mode result as (err . log-line). */
export function xatRgNoteLine(name: unknown, mode: unknown, e: unknown): unknown {
  return cons(
    e,
    ("    regress " + name + " [" + mode + "] " + ((e === null) ? "ok" : ("FAIL: " + xatTrunc(xatFirstLine(e), 220n))))
  );
}

/** Combine per-mode `(err . log-line)` results into `(first-err . ordered-log-lines)`. */
export function xatRgCollectLoop(rs: unknown, errs: unknown, logs: unknown): unknown {
  if ((rs === null)) {
    return cons(xatFirstErr(reverse(errs)), reverse(logs));
  } else {
    const r = head(rs);
    if ((r === null)) {
      return xatRgCollectLoop(tail(rs), errs, logs);
    } else {
      return xatRgCollectLoop(tail(rs), cons(head(r), errs), cons(tail(r), logs));
    }
  }
}

/** Remove every occurrence of the pseudo-token `tok` from a parsed regression mode list. */
export function xatRgDropTok(modes: unknown, tok: unknown, acc: unknown): unknown {
  if ((modes === null)) {
    return reverse(acc);
  } else if (al_equal(head(modes), tok)) {
    return xatRgDropTok(tail(modes), tok, acc);
  } else {
    return xatRgDropTok(tail(modes), tok, cons(head(modes), acc));
  }
}

/** Effective mode list: an explicit a64 or `noa64` wins; otherwise compiled x86-64 modes imply a64. */
export function xatRgEffectiveModes(modes: unknown): unknown {
  if ((al_truthy(xatRgHas(modes, "a64")) || al_truthy(xatRgHas(modes, "noa64")))) {
    return xatRgDropTok(modes, "noa64", null);
  } else if ((al_truthy(xatRgHas(modes, "o1")) ||
    al_truthy(xatRgHas(modes, "o2")) ||
    al_truthy(xatRgHas(modes, "gc64k")))) {
    return append(modes, ["a64"]);
  } else {
    return modes;
  }
}

/** Wrap an argv with `/usr/bin/timeout -k 5 <secs>` so hanging regression cases fail bounded. */
export function xatRgTimeout(secs: unknown, argv: unknown): unknown {
  return cons("/usr/bin/timeout", cons("-k", cons("5", cons(secs, argv))));
}

/** Compile a case for AArch64 with `entry`; returns (values err runnable), checking a COMPILE-ERROR case's substring. */
/** @caps !exec */
export function xatRgA64Build(comp: unknown, entry: unknown, lp: unknown, bp: unknown, label: unknown, cerr: unknown, sub: unknown): unknown {
  const r = sysExec(xatRgTimeout("300", [comp, "--call", entry, "--aln-file-arg", lp, "--out-elf", bp]), "");
  const comb = (head(tail(r)) + nth(2n, r));
  if (al_truthy(cerr)) {
    if ((head(r) === 0n)) {
      return [(label + " expected compile failure containing '" + sub + "' but compilation succeeded"), null];
    } else if (al_truthy(xatContains(comb, sub))) {
      return [null, null];
    } else {
      return [(label + " compile failed without '" + sub + "': " + xatTrunc(comb, 200n)), null];
    }
  } else if ((!(head(r) === 0n))) {
    return [(label + " compile failed rc=" + al_str(head(r)) + ": " + xatTrunc(comb, 200n)), null];
  } else {
    return [null, true];
  }
}

/** Run a built AArch64 binary under qemu-aarch64 on the default heap and, when `gc` is set, again on a 64 KiB heap. */
/** @caps !exec */
export function xatRgA64Exec(qemu: unknown, bp: unknown, exp: unknown, label: unknown, gc: unknown): unknown {
  const e1 = xatRgExpectLine(xatRgTimeout("120", [qemu, bp, "--call", "main"]), exp, label);
  if (((!(e1 === null)) || (!al_truthy(gc)))) {
    return e1;
  } else {
    return xatRgExpectLine(xatRgTimeout("120", [qemu, bp, "--gc-size", "65536", "--call", "main"]), exp, (label + " GC64K"));
  }
}

/** Build and run one AArch64 optimization tier, unlinking bp afterwards. Returns nil on success, else an error string. */
/** @caps (!fs !exec) */
export function xatRgRunA64Tier(comp: unknown, qemu: unknown, entry: unknown, label: unknown, lp: unknown, bp: unknown, exp: unknown, cerr: unknown, sub: unknown, gc: unknown): unknown {
  const [e, runnable] = xatRgA64Build(comp, entry, lp, bp, label, cerr, sub);
  const err = (((e === null) && al_truthy(runnable)) ? xatRgA64Exec(qemu, bp, exp, label, gc) : e);
  xatSafeUnlink(bp);
  return err;
}

/**
 * One a64 unit: compile with the AArch64 entry the CLI uses for `--target aarch64-linux` and run under qemu-aarch64,
 * mirroring the header's x86-64 modes (`gc64k` adds a 64 KiB heap run, `o2` adds the -O2 entry). Returns nil or an error.
 */
/** @caps (!fs !exec) */
export function xatRgRunA64(comp: unknown, qemu: unknown, name: unknown, lp: unknown, bp: unknown, exp: unknown, cerr: unknown, sub: unknown, modes: unknown): unknown {
  const gc = xatRgHas(modes, "gc64k");
  const e1 = xatRgRunA64Tier(comp, qemu, "xa-compile-air-a64-to-elf-packed", ("regress " + name + " [a64]"), lp, bp, exp, cerr, sub, gc);
  if (((!(e1 === null)) || (!(al_truthy(xatRgHas(modes, "o2")))))) {
    return e1;
  } else {
    return xatRgRunA64Tier(comp, qemu, "xa-compile-air-a64-to-elf-o2", ("regress " + name + " [a64 -O2]"), lp, bp, exp, cerr, sub, gc);
  }
}

/** Print the per-mode log lines of one case. */
/** @caps !io */
export function xatRgPrintLines(lines: unknown): unknown {
  if ((lines === null)) {
    return null;
  } else {
    print(head(lines));
    return xatRgPrintLines(tail(lines));
  }
}

/** Check monotonic filename order before allocating merge runs. */
export function xatSortedStrsP(prev: unknown, xs: unknown): unknown {
  return (
    (xs === null)
      ? true
      : ((!(al_truthy(xatStrLt(head(xs), prev)))) ? xatSortedStrsP(head(xs), tail(xs)) : null)
  );
}

/** Compare filename bytes using the same lexicographic order as canonical map keys. */
export function xatStrLt(a: unknown, b: unknown): unknown {
  return al_bool((xaStdCmpStr(a, b) < 0n));
}

/** Take half of a filename list; reversing this prefix does not change the sort result. */
export function xatSortStrsSplit(xs: unknown, n: unknown, left: unknown): unknown {
  if ((n === 0n)) {
    return [left, xs];
  } else {
    return xatSortStrsSplit(tail(xs), al_wrap((n - 1n)), cons(head(xs), left));
  }
}

/** Merge two ordered runs, building the prefix reversed for a tail-recursive merge. */
export function xatSortStrsMerge(a: unknown, b: unknown, acc: unknown): unknown {
  if ((a === null)) {
    return xatRevPrepend(acc, b);
  } else if ((b === null)) {
    return xatRevPrepend(acc, a);
  } else if (al_truthy(xatStrLt(head(b), head(a)))) {
    return xatSortStrsMerge(a, tail(b), cons(head(b), acc));
  } else {
    return xatSortStrsMerge(tail(a), b, cons(head(a), acc));
  }
}

/** Sort a filename list in O(n log n), or reuse a run already in bytewise order. */
export function xatSortStrs(xs: unknown): unknown {
  if (((xs === null) || al_truthy(xatSortedStrsP(head(xs), tail(xs))))) {
    return xs;
  } else {
    const [left, right] = xatSortStrsSplit(xs, al_wrap(al_div(xatListLen(xs), 2n)), null);
    return xatSortStrsMerge(xatSortStrs(left), xatSortStrs(right), null);
  }
}

/** Validate a regression header mode token (`o1`, `o2`, `gc64k`, `eval`, `a64`, `noa64`, `notc`). */
export function xatRgModeValid(m: unknown): unknown {
  return (
    al_equal(m, "o1") ||
    (
      al_equal(m, "o2") ||
      (
        al_equal(m, "gc64k") ||
        (al_equal(m, "eval") || (al_equal(m, "a64") || (al_equal(m, "noa64") || al_equal(m, "notc"))))
      )
    )
  );
}

/** Strict parse of "a,b,c": returns (err . modes); err non-nil on empty/unknown token or no mode. */
export function xatRgModesLoop(s: unknown, acc: unknown): unknown {
  const c = stringFind(s, ",", 0n);
  const tok = xatTrim(((c < 0n) ? s : al_sub(s, 0n, c)));
  if ((!al_truthy(xatRgModeValid(tok)))) {
    return cons(
      ("unknown or empty mode '" + xatTrunc(tok, 40n) + "' (valid: o1,o2,gc64k,eval,a64,noa64,notc, lowercase)"),
      null
    );
  } else if ((c < 0n)) {
    return cons(null, reverse(cons(tok, acc)));
  } else {
    return xatRgModesLoop(al_sub(s, al_wrap((c + 1n)), al_len(s)), cons(tok, acc));
  }
}

/** Check whether a specific mode token is present in a regression case's mode list. */
export function xatRgHas(modes: unknown, m: unknown): unknown {
  if ((modes === null)) {
    return null;
  } else if (al_equal(head(modes), m)) {
    return true;
  } else {
    return xatRgHas(tail(modes), m);
  }
}

/** Filter to regression `.aln` names; reversing here tends to restore checkout order. */
export function xatRgCollectFiles(files: unknown, acc: unknown): unknown {
  if ((files === null)) {
    return acc;
  } else {
    const f = head(files);
    if ((al_truthy(xatEndswith(f, ".aln")) && (al_len(f) > 4n))) {
      return xatRgCollectFiles(tail(files), cons(f, acc));
    } else {
      return xatRgCollectFiles(tail(files), acc);
    }
  }
}

/** Detect potentially heavy regression cases (large source or >=10000 loop/size literals) for LPT front-loading. */
export function xatRgHeavySrcP(src: unknown): unknown {
  return (al_bool((al_len(src) >= 1200n)) || al_bool((stringFind(src, "0000", 0n) >= 0n)));
}

/** Prepend a unit onto bucket index `bidx` of the 14-slot LPT bucket vector. */
export function xatRgPushBkt(bkts: unknown, bidx: unknown, unit: unknown): unknown {
  return mapPut(bkts, bidx, cons(unit, al_at(bkts, bidx)));
}

/** Flatten the 14-slot LPT bucket vector (0..13, heaviest first) into one ordered work-unit list. */
export function xatRgFlattenBkts(bkts: unknown, idx: unknown, acc: unknown): unknown {
  if ((idx < 0n)) {
    return acc;
  } else {
    return xatRgFlattenBkts(bkts, al_wrap((idx - 1n)), xatRevPrepend(al_at(bkts, idx), acc));
  }
}

/**
 * Build work units for one case across 14 LPT priority buckets (heavy eval/a64/o2/o1 first, then normal, with fast
 * eval last). Unit vector layout: #(rg uid kind name lp exp cerr sub modes)
 */
/** @caps !fs */
export function xatRgPrepareLoop(files: unknown, dir: unknown, qemu: unknown, specsRev: unknown, bkts: unknown): unknown {
  if ((files === null)) {
    return [reverse(specsRev), xatRgFlattenBkts(bkts, 13n, null)];
  } else {
    const f = head(files);
    const name = al_sub(f, 0n, al_wrap((al_len(f) - 4n)));
    const lp = xatPathJoin(dir, f);
    const ep = xatPathJoin(dir, (name + ".expected"));
    const src = readFile(lp);
    const hdr = xatFirstLine(src);
    if ((!(al_truthy(xatStartswith(hdr, ";; regress:"))))) {
      const pe = ("regress " + name + ": first line must be ';; regress: modes=o1,o2,gc64k,eval' (got '" + xatTrunc(hdr, 80n) + "')");
      return xatRgPrepareLoop(tail(files), dir, qemu, cons([f, name, lp, null, "", null, "", pe], specsRev), bkts);
    } else if ((!al_truthy(xatStatExists(ep)))) {
      const pe = ("regress " + name + ": missing " + name + ".expected");
      return xatRgPrepareLoop(tail(files), dir, qemu, cons([f, name, lp, null, "", null, "", pe], specsRev), bkts);
    } else {
      const mpos = stringFind(hdr, "modes=", 0n);
      const mres = xatRgModesLoop(((mpos < 0n) ? "o1,o2,gc64k,eval" : al_sub(hdr, al_wrap((mpos + 6n)), al_len(hdr))), null);
      const exp = xatFirstLine(readFile(ep));
      if ((!(head(mres) === null))) {
        const pe = ("regress " + name + ": bad header modes: " + head(mres));
        return xatRgPrepareLoop(tail(files), dir, qemu, cons([f, name, lp, null, exp, null, "", pe], specsRev), bkts);
      } else if ((tail(mres) === null)) {
        const pe = ("regress " + name + ": no modes would execute");
        return xatRgPrepareLoop(tail(files), dir, qemu, cons([f, name, lp, null, exp, null, "", pe], specsRev), bkts);
      } else {
        const modes = xatRgEffectiveModes(tail(mres));
        const cerr = xatStartswith(exp, "COMPILE-ERROR:");
        const sub = (al_truthy(cerr) ? xatTrim(al_sub(exp, 14n, al_len(exp))) : "");
        const spec = [f, name, lp, modes, exp, cerr, sub, null];
        const heavy = ((!al_truthy(cerr)) ? xatRgHeavySrcP(src) : null);
        const hasO1 = al_or(xatRgHas(modes, "o1"), () => xatRgHas(modes, "gc64k"));
        const b1 = (
          al_truthy(xatRgHas(modes, "eval"))
            ? xatRgPushBkt(bkts, (al_truthy(heavy) ? 0n : 13n), [sym("rg"), (name + ":eval"), sym("eval"), name, lp, exp, cerr, sub, modes])
            : bkts
        );
        const b2 = (
          (al_truthy(xatRgHas(modes, "a64")) && (!(al_equal(qemu, ""))))
            ? xatRgPushBkt(b1, (al_truthy(heavy) ? 1n : 7n), [sym("rg"), (name + ":a64"), sym("a64"), name, lp, exp, cerr, sub, modes])
            : b1
        );
        const b3 = (
          al_truthy(xatRgHas(modes, "o2"))
            ? xatRgPushBkt(b2, (al_truthy(heavy) ? 5n : 11n), [sym("rg"), (name + ":o2"), sym("o2"), name, lp, exp, cerr, sub, modes])
            : b2
        );
        const b4 = (
          al_truthy(hasO1)
            ? xatRgPushBkt(b3, (al_truthy(heavy) ? 6n : 12n), [sym("rg"), (name + ":o1"), sym("o1"), name, lp, exp, cerr, sub, modes])
            : b3
        );
        const b5 = (
          al_truthy(xatRgHas(modes, "notc"))
            ? xatRgPushBkt(b4, (al_truthy(heavy) ? 2n : 8n), [sym("rg"), (name + ":notc"), sym("notc"), name, lp, exp, cerr, sub, modes])
            : b4
        );
        return xatRgPrepareLoop(tail(files), dir, qemu, cons(spec, specsRev), b5);
      }
    }
  }
}

/** Prepare Phase 23 corpus once: returns #(err msg) or #(ok case-specs units qemu). */
/** @caps (!io !fs !exec !try) */
export function xatRgPrepare(cfg: unknown, td: unknown): unknown {
  const dir = (cfg.get("regress-dir") ?? null);
  const st = sysStat(dir);
  if ((st === null)) {
    return [sym("err"), ("Regress: corpus directory '" + dir + "' missing (required in-repo test input)")];
  } else if ((!((nth(2n, st) & 61440n) === 16384n))) {
    return [sym("err"), ("Regress: '" + dir + "' is not a corpus directory")];
  } else {
    const qemu = xatWhich("qemu-aarch64");
    const entries = sysReaddir(dir);
    const sorted = xatSortStrs(xatRgCollectFiles(entries, null));
    if ((sorted === null)) {
      return [sym("err"), ("Regress: 0 cases found in '" + dir + "' (empty corpus is a failure)")];
    } else {
      const [specs, units] = xatRgPrepareLoop(sorted, dir, qemu, null, [null, null, null, null, null, null, null, null, null, null, null, null, null, null]);
      const stErr = xatRgEnsureSelftest(cfg, (cfg.get("compiler") ?? null), specs, td);
      if ((!(al_equal(stErr, "")))) {
        return [sym("err"), stErr];
      } else {
        return [sym("ok"), specs, units, qemu];
      }
    }
  }
}

/** Verify that an expected-compile-error regression case actually failed compilation and emitted the required substring `sub`. */
export function xatRgCheckCerrRes(ok: unknown, comb: unknown, sub: unknown, label: unknown): unknown {
  if (al_truthy(ok)) {
    return (label + " expected compile failure containing '" + sub + "' but compilation succeeded");
  } else if (al_truthy(xatContains(comb, sub))) {
    return null;
  } else {
    return (label + " compile failed without '" + sub + "': " + xatTrunc(comb, 200n));
  }
}

/** Execute the standalone eval regression unit for one case without requiring a compiler daemon. */
/** @caps (!fs !exec) */
export function xatRgExecEval(evalBin: unknown, name: unknown, lp: unknown, exp: unknown, cerr: unknown, sub: unknown): unknown {
  return [
    cons(
      "eval",
      xatRgNoteLine(name, "eval", ((al_equal(evalBin, "") || (xatStatExists(evalBin) === null)) ? ("regress " + name + " eval: alien-eval binary '" + evalBin + "' not found (part of the toolchain; cannot skip)") : (al_truthy(cerr) ? xatRgExpectEvalCerr([evalBin, "--eval-file", lp, "--call", "main"], sub, ("regress " + name + " eval")) : xatRgExpectLine([evalBin, "--eval-file", lp, "--call", "main"], exp, ("regress " + name + " eval")))))
    )
  ];
}

/** Prepend SELFTEST_COMPILER & ALIEN_COMPILER via env when Phase 23 recorded a resolved selftest compiler under td. */
// local
/** @caps !fs */
function xatRgWrapStEnv(td: unknown, comp: unknown, argv: unknown): unknown {
  const p = xatPathJoin(td, "selftest_compiler");
  if (al_truthy(xatStatExists(p))) {
    return cons(
      "/usr/bin/env",
      cons(("SELFTEST_COMPILER=" + readFile(p)), cons(("ALIEN_COMPILER=" + comp), argv))
    );
  } else {
    return argv;
  }
}

/**
 * Execute the x86-64 -O1 unit (o1 + gc64k sharing ONE -O1 compile).
 * Returns (values pairs dm-healthy).
 */
/** @caps (!fs !net !exec) */
export function xatRgExecO1(dm: unknown, comp: unknown, td: unknown, name: unknown, lp: unknown, exp: unknown, cerr: unknown, sub: unknown, modes: unknown): unknown {
  const mO1 = xatRgHas(modes, "o1");
  const mGc = xatRgHas(modes, "gc64k");
  const b1 = xatPathJoin(td, ("rg_" + name + "_o1"));
  if ((al_truthy(mO1) || al_truthy(mGc))) {
    const [ok0, comb0, dmh] = xatDmCompileEx(dm, comp, lp, b1, null);
    const [ok1, comb1] = (
  (al_truthy(cerr) &&
    (!al_truthy(ok0)) &&
    (!(dm === null)) &&
    (!(al_truthy(xatContains(comb0, sub)))))
    ? xatDmColdCompile(comp, lp, b1, null)
    : [ok0, comb0]
);
    const rO1 = (
      al_truthy(mO1)
        ? cons(
          "o1",
          xatRgNoteLine(name, "O1", (al_truthy(cerr) ? xatRgCheckCerrRes(ok1, comb1, sub, ("regress " + name + " -O1")) : ((!al_truthy(ok1)) ? ("regress " + name + " -O1 failed: " + xatTrunc(comb1, 240n)) : xatRgExpectLine(xatRgWrapStEnv(td, comp, [b1, "--call", "main"]), exp, ("regress " + name + " -O1")))))
        )
        : null
    );
    const rGc = (
      al_truthy(mGc)
        ? cons(
          "gc64k",
          xatRgNoteLine(name, "GC64K", (al_truthy(cerr) ? xatRgCheckCerrRes(ok1, comb1, sub, ("regress " + name + " GC64K")) : ((!al_truthy(ok1)) ? ("regress " + name + " GC64K failed: " + xatTrunc(comb1, 240n)) : xatRgExpectLine(xatRgWrapStEnv(td, comp, [b1, "--gc-size", "65536", "--call", "main"]), exp, ("regress " + name + " GC64K")))))
        )
        : null
    );
    xatSafeUnlink(b1);
    const acc1 = ((rGc === null) ? null : [rGc]);
    return [((rO1 === null) ? acc1 : cons(rO1, acc1)), dmh];
  } else {
    return [null, al_bool((!(dm === null)))];
  }
}

/** Compile and execute one regression case in `-O2` mode (using the daemon with cold-compile fallback on error-text mismatches) and clean up the binary. */
/** @caps (!fs !net !exec) */
export function xatRgExecO2(dm: unknown, comp: unknown, td: unknown, name: unknown, lp: unknown, exp: unknown, cerr: unknown, sub: unknown): unknown {
  const b2 = xatPathJoin(td, ("rg_" + name + "_o2"));
  const [ok0, comb0, dmh] = xatDmCompileEx(dm, comp, lp, b2, true);
  const [ok2, comb2] = (
  (al_truthy(cerr) &&
    (!al_truthy(ok0)) &&
    (!(dm === null)) &&
    (!(al_truthy(xatContains(comb0, sub)))))
    ? xatDmColdCompile(comp, lp, b2, true)
    : [ok0, comb0]
);
  const e2 = (al_truthy(cerr) ? xatRgCheckCerrRes(ok2, comb2, sub, ("regress " + name + " -O2")) : ((!al_truthy(ok2)) ? ("regress " + name + " -O2 failed: " + xatTrunc(comb2, 240n)) : xatRgExpectLine(xatRgWrapStEnv(td, comp, [b2, "--call", "main"]), exp, ("regress " + name + " -O2"))));
  xatSafeUnlink(b2);
  return [[cons("o2", xatRgNoteLine(name, "O2", e2))], dmh];
}

/**
 * Compile a value case with `--no-typecheck` through compiler `entry`, run it (under `runner`, e.g. qemu-aarch64,
 * when non-empty) and, when `gc` is set, again on a 64 KiB heap; unlinks `bp`. Returns nil or an error string.
 */
/** @caps (!fs !exec) */
export function xatRgNotcTier(comp: unknown, runner: unknown, entry: unknown, label: unknown, lp: unknown, bp: unknown, exp: unknown, gc: unknown): unknown {
  const r = sysExec(
    xatRgTimeout("300", [comp, "--call", entry, "--aln-file-arg", lp, "--out-elf", bp, "--no-typecheck"]),
    ""
  );
  const pre = (al_equal(runner, "") ? [bp] : [runner, bp]);
  const err = (
    (!(head(r) === 0n))
      ? (label + " compile failed rc=" + al_str(head(r)) + ": " + xatTrunc((head(tail(r)) + nth(2n, r)), 200n))
      : (() => {
        const e1 = xatRgExpectLine(xatRgTimeout("120", append(pre, ["--call", "main"])), exp, label);
        if (((!(e1 === null)) || (!al_truthy(gc)))) {
          return e1;
        } else {
          return xatRgExpectLine(xatRgTimeout("120", append(pre, ["--gc-size", "65536", "--call", "main"])), exp, (label + " GC64K"));
        }
      })()
  );
  xatSafeUnlink(bp);
  return err;
}

/**
 * The notc unit reruns a value case with `--no-typecheck`, which skips static checking but keeps every runtime
 * guard: x86-64 -O1 and -O2, then AArch64 -O1 and -O2 under qemu-aarch64 when present (`gc64k` in the header also
 * runs each -O1 binary on a 64 KiB heap). Returns nil or the first error string.
 */
/** @caps (!fs !exec) */
export function xatRgExecNotc(comp: unknown, qemu: unknown, td: unknown, name: unknown, lp: unknown, exp: unknown, cerr: unknown, modes: unknown): unknown {
  const gc = xatRgHas(modes, "gc64k");
  const bp = xatPathJoin(td, ("rg_" + name + "_notc"));
  const lbl = ("regress " + name + " [notc");
  const e1 = (
    al_truthy(cerr)
      ? (lbl + "]: notc needs a value case (--no-typecheck turns static type errors into runtime traps)")
      : xatRgNotcTier(comp, "", "xa-compile-air-m4b-elf-packed", (lbl + " -O1]"), lp, bp, exp, gc)
  );
  const e2 = (
    (!(e1 === null))
      ? e1
      : xatRgNotcTier(comp, "", "xa-compile-air-m4b-elf-o2", (lbl + " -O2]"), lp, bp, exp, null)
  );
  const e3 = (
    ((!(e2 === null)) || al_equal(qemu, ""))
      ? e2
      : xatRgNotcTier(comp, qemu, "xa-compile-air-a64-to-elf-packed", (lbl + " a64 -O1]"), lp, bp, exp, gc)
  );
  if (((!(e3 === null)) || al_equal(qemu, ""))) {
    return e3;
  } else {
    return xatRgNotcTier(comp, qemu, "xa-compile-air-a64-to-elf-o2", (lbl + " a64 -O2]"), lp, bp, exp, null);
  }
}

/** Return true when a regression work unit (`'o1` or `'o2`) benefits from a warm x86-64 compiler daemon. */
export function xatRgUnitNeedsDmP(unit: unknown): unknown {
  const k = al_at(unit, 2n);
  return (al_eq(k, sym("o1")) || al_eq(k, sym("o2")));
}

/** Execute one regress work unit; returns (cons pairs dm-healthy). */
/** @caps (!fs !net !exec) */
export function xatRgExecUnit(dm: unknown, comp: unknown, evalBin: unknown, qemu: unknown, td: unknown, unit: unknown): unknown {
  const kind = al_at(unit, 2n);
  const name = al_at(unit, 3n);
  const lp = al_at(unit, 4n);
  const exp = al_at(unit, 5n);
  const cerr = al_at(unit, 6n);
  const sub = al_at(unit, 7n);
  const modes = al_at(unit, 8n);
  if (al_eq(kind, sym("eval"))) {
    return cons(xatRgExecEval(evalBin, name, lp, exp, cerr, sub), al_bool((!(dm === null))));
  } else if (al_eq(kind, sym("o1"))) {
    const [ps, h] = xatRgExecO1(dm, comp, td, name, lp, exp, cerr, sub, modes);
    return cons(ps, h);
  } else if (al_eq(kind, sym("o2"))) {
    const [ps, h] = xatRgExecO2(dm, comp, td, name, lp, exp, cerr, sub);
    return cons(ps, h);
  } else if (al_eq(kind, sym("notc"))) {
    return cons(
      [cons("notc", xatRgNoteLine(name, "notc", xatRgExecNotc(comp, qemu, td, name, lp, exp, cerr, modes)))],
      al_bool((!(dm === null)))
    );
  } else {
    const e = xatRgRunA64(comp, qemu, name, lp, xatPathJoin(td, ("rg_" + name + "_a64")), exp, cerr, sub, modes);
    return cons([cons("a64", xatRgNoteLine(name, "a64", e))], al_bool((!(dm === null))));
  }
}

/** Record per-mode `(mode . result)` pairs from a completed regression unit into `res-map` keyed by `<name>:<mode>`. */
export function xatRgStorePairs(resMap: unknown, name: unknown, pairs: unknown): unknown {
  if ((pairs === null)) {
    return resMap;
  } else {
    const p = head(pairs);
    return xatRgStorePairs(mapPut(resMap, (name + ":" + head(p)), tail(p)), name, tail(pairs));
  }
}

/** Synthesize failure result pairs for every mode owned by a regression unit when a worker crashes before returning results. */
export function xatRgUnitFailPairs(unit: unknown, msg: unknown): unknown {
  const kind = al_at(unit, 2n);
  const modes = al_at(unit, 8n);
  if (al_eq(kind, sym("eval"))) {
    return [cons("eval", cons(msg, null))];
  } else if (al_eq(kind, sym("o1"))) {
    const b = (al_truthy(xatRgHas(modes, "gc64k")) ? [cons("gc64k", cons(msg, null))] : null);
    if (al_truthy(xatRgHas(modes, "o1"))) {
      return cons(cons("o1", cons(msg, null)), b);
    } else {
      return b;
    }
  } else if (al_eq(kind, sym("o2"))) {
    return [cons("o2", cons(msg, null))];
  } else if (al_eq(kind, sym("notc"))) {
    return [cons("notc", cons(msg, null))];
  } else {
    return [cons("a64", cons(msg, null))];
  }
}

/** Serial execution of all regress units with one warm daemon. */
/** @caps (!fs !net !exec) */
export function xatRgSerialLoop(units: unknown, dm: unknown, comp: unknown, evalBin: unknown, qemu: unknown, td: unknown, resMap: unknown): unknown {
  if ((units === null)) {
    xatDmStop(dm);
    return resMap;
  } else {
    const u = head(units);
    const r = xatRgExecUnit(dm, comp, evalBin, qemu, td, u);
    const dm2 = (al_truthy(tail(r)) ? dm : null);
    return xatRgSerialLoop(tail(units), dm2, comp, evalBin, qemu, td, xatRgStorePairs(resMap, al_at(u, 3n), head(r)));
  }
}

/**
 * Parallel worker for standalone Phase 23 (`--only 23` / `--phases 23`).
 * Lazily starts one private warm compiler daemon on its first o1/o2 unit and stops it on nil.
 * Actor worker executing regression cases on demand inside `xa-try` and sending results back to the pool.
 */
/** @caps (!actors !fs !net !exec !try) */
export function xatRgWorker(parent: unknown, wid: unknown, comp: unknown, evalBin: unknown, qemu: unknown, td: unknown, dm: unknown, dmTried: unknown): unknown {
  const msg = recv();
  if ((msg === null)) {
    xatDmStop(dm);
    return null;
  } else {
    const needDm = ((dm === null) ? ((!al_truthy(dmTried)) ? xatRgUnitNeedsDmP(msg) : null) : null);
    const dm2 = (al_truthy(needDm) ? xatDmStart(comp, td, ("rg" + al_str(wid))) : dm);
    const tried2 = (al_truthy(needDm) ? true : dmTried);
    const name = al_at(msg, 3n);
    const tr = xaTry(
      (() => {
        return xatRgExecUnit(dm2, comp, evalBin, qemu, td, msg);
      })
    );
    const okP = (vecp(tr) && al_eq(al_at(tr, 0n), sym("ok")));
    const pairs = (
      al_truthy(okP)
        ? head(al_at(tr, 1n))
        : xatRgUnitFailPairs(msg, ("regress " + name + ": worker exception: " + al_str(al_at(tr, 1n))))
    );
    const dm3 = (
      (al_truthy(okP) && al_truthy(tail(al_at(tr, 1n))))
        ? dm2
        : (() => {
          if ((!al_truthy(okP))) {
            xatDmStop(dm2);
          }
          return null;
        })()
    );
    send(parent, [sym("rg-ok"), self(), name, pairs]);
    return xatRgWorker(parent, wid, comp, evalBin, qemu, td, dm3, tried2);
  }
}

/** Spawn and monitor `n` regression worker actors for the parallel regression runner. */
/** @caps (!actors !fs !net !exec !try) */
export function xatRgSpawnWorkers(parent: unknown, comp: unknown, evalBin: unknown, qemu: unknown, td: unknown, n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    const pid = spawn(xatRgWorker, [parent, n, comp, evalBin, qemu, td, null, null]);
    monitor(pid);
    return xatRgSpawnWorkers(parent, comp, evalBin, qemu, td, al_wrap((n - 1n)), cons(pid, acc));
  }
}

/** Seed each spawned regression pool worker with its initial case (or nil shutdown sentinel). */
/** @caps !actors */
export function xatRgDispatchInit(pids: unknown, jobs: unknown, pend: unknown, active: unknown): unknown {
  if ((pids === null)) {
    return [jobs, pend, active];
  } else if ((jobs === null)) {
    send(head(pids), null);
    return xatRgDispatchInit(tail(pids), null, pend, active);
  } else {
    send(head(pids), head(jobs));
    return xatRgDispatchInit(tail(pids), tail(jobs), al_wrap((pend + 1n)), mapPut(active, head(pids), head(jobs)));
  }
}

/** Mark all remaining queued regression units as failed if every pool worker crashes before the queue drains. */
export function xatRgFailQueuedUnits(remJobs: unknown, reason: unknown, resMap: unknown): unknown {
  if ((remJobs === null)) {
    return resMap;
  } else {
    const u = head(remJobs);
    const name = al_at(u, 3n);
    const msg = ("regress " + name + ": not run (all pool workers crashed: " + al_str(reason) + ")");
    return xatRgFailQueuedUnits(tail(remJobs), reason, xatRgStorePairs(resMap, name, xatRgUnitFailPairs(u, msg)));
  }
}

/**
 * Waits until both pending == 0 AND alive == 0 (every worker completed xat-dm-stop and exited).
 * Coordinate the monitored regression worker pool, handling completions, refills, and `(down pid reason)` crashes.
 */
/** @caps !actors */
export function xatRgPoolLoop(remJobs: unknown, pending: unknown, alive: unknown, resMap: unknown, active: unknown): unknown {
  if (((pending <= 0n) && (alive <= 0n))) {
    return resMap;
  } else {
    const msg = recv();
    if ((pairp(msg) && al_eq(head(msg), sym("down")))) {
      const wpid = nth(1n, msg);
      const reason = nth(2n, msg);
      const cur = (active.get(wpid) ?? null);
      const nalive = al_wrap((alive - 1n));
      if ((cur === null)) {
        return xatRgPoolLoop(remJobs, pending, nalive, resMap, active);
      } else {
        const nactive = mapDel(active, wpid);
        const name = al_at(cur, 3n);
        const cmsg = ("regress " + name + ": worker crashed (" + al_str(reason) + ")");
        const nmap = xatRgStorePairs(resMap, name, xatRgUnitFailPairs(cur, cmsg));
        const npend = al_wrap((pending - 1n));
        if (((npend <= 0n) && pairp(remJobs))) {
          return xatRgPoolLoop(null, 0n, nalive, xatRgFailQueuedUnits(remJobs, reason, nmap), nactive);
        } else {
          return xatRgPoolLoop(remJobs, npend, nalive, nmap, nactive);
        }
      }
    } else if ((vecp(msg) && (al_len(msg) === 4n) && al_eq(al_at(msg, 0n), sym("rg-ok")))) {
      const wpid = al_at(msg, 1n);
      const name = al_at(msg, 2n);
      const nmap = xatRgStorePairs(resMap, name, al_at(msg, 3n));
      if ((remJobs === null)) {
        send(wpid, null);
        return xatRgPoolLoop(null, al_wrap((pending - 1n)), alive, nmap, mapDel(active, wpid));
      } else {
        send(wpid, head(remJobs));
        return xatRgPoolLoop(tail(remJobs), pending, alive, nmap, mapPut(active, wpid, head(remJobs)));
      }
    } else {
      return xatRgPoolLoop(remJobs, pending, alive, resMap, active);
    }
  }
}

/**
 * Order a regression case's active execution modes (`o1`, `o2`, `gc64k`, `eval`, `notc`, then `a64` when
 * qemu-aarch64 is present) for deterministic result reporting.
 */
export function xatRgDisplayModes(modes: unknown, qemu: unknown): unknown {
  const tail_2 = ((al_truthy(xatRgHas(modes, "a64")) && (!(al_equal(qemu, "")))) ? ["a64"] : null);
  const n = (al_truthy(xatRgHas(modes, "notc")) ? cons("notc", tail_2) : tail_2);
  const a = (al_truthy(xatRgHas(modes, "eval")) ? cons("eval", n) : n);
  const b = (al_truthy(xatRgHas(modes, "gc64k")) ? cons("gc64k", a) : a);
  const c = (al_truthy(xatRgHas(modes, "o2")) ? cons("o2", b) : b);
  if (al_truthy(xatRgHas(modes, "o1"))) {
    return cons("o1", c);
  } else {
    return c;
  }
}

/** Gather per-mode errors and log lines for a single regression case in display order, flagging any missing worker result. */
export function xatRgCollectCaseModes(name: unknown, dmodes: unknown, resMap: unknown, errs: unknown, logs: unknown): unknown {
  if ((dmodes === null)) {
    return cons(xatFirstErr(reverse(errs)), reverse(logs));
  } else {
    const m = head(dmodes);
    const r = (resMap.get((name + ":" + m)) ?? null);
    if ((r === null)) {
      const me = ("regress " + name + " [" + m + "]: missing worker result");
      return xatRgCollectCaseModes(name, tail(dmodes), resMap, cons(me, errs), logs);
    } else {
      return xatRgCollectCaseModes(name, tail(dmodes), resMap, cons(head(r), errs), ((tail(r) === null) ? logs : cons(tail(r), logs)));
    }
  }
}

/** Tally passed regression specs, print per-case diagnostic lines, and concatenate all errors in deterministic spec order. */
/** @caps !io */
export function xatRgFinishSpecs(specs: unknown, resMap: unknown, qemu: unknown, npass: unknown, errs: unknown): unknown {
  if ((specs === null)) {
    return [npass, errs];
  } else {
    const sp = head(specs);
    const name = al_at(sp, 1n);
    const modes = al_at(sp, 3n);
    const prepErr = al_at(sp, 7n);
    if ((!(prepErr === null))) {
      return xatRgFinishSpecs(tail(specs), resMap, qemu, npass, (errs + (al_equal(errs, "") ? "" : "\n") + prepErr));
    } else {
      const dmodes = xatRgDisplayModes(modes, qemu);
      const res = xatRgCollectCaseModes(name, dmodes, resMap, null, null);
      const e = head(res);
      const _p = xatRgPrintLines(tail(res));
      if ((e === null)) {
        return xatRgFinishSpecs(tail(specs), resMap, qemu, al_wrap((npass + 1n)), errs);
      } else {
        return xatRgFinishSpecs(tail(specs), resMap, qemu, npass, (errs + (al_equal(errs, "") ? "" : "\n") + e));
      }
    }
  }
}

/** True iff any prepared regression case lists the `notc` mode (whose AArch64 builds need qemu-aarch64). */
export function xatRgAnyNotcP(specs: unknown): unknown {
  if ((specs === null)) {
    return null;
  } else if (al_truthy(xatRgHas(al_at(head(specs), 3n), "notc"))) {
    return true;
  } else {
    return xatRgAnyNotcP(tail(specs));
  }
}

/** Aggregate Phase 23 results in deterministic sorted order, printing [SKIP] / lines / [PASS]. */
/** @caps (!io !fs) */
export function xatRgAggregate(prep: unknown, resMap: unknown, td: unknown, t0: unknown): unknown {
  const specs = al_at(prep, 1n);
  const qemu = al_at(prep, 3n);
  const _qsk = (al_equal(qemu, "") ? xatSkip("qemu-aarch64", "regress a64", td) : null);
  const _nsk = (
    (al_equal(qemu, "") && al_truthy(xatRgAnyNotcP(specs)))
      ? xatSkip("qemu-aarch64", "regress notc a64", td)
      : null
  );
  const res = xatRgFinishSpecs(specs, resMap, qemu, 0n, "");
  const n = head(res);
  const errs = nth(1n, res);
  if ((!(al_equal(errs, "")))) {
    return errs;
  } else if ((n === 0n)) {
    return "Regress: 0 cases passed";
  } else {
    return xatPass(
      t0,
      "Regress",
      (al_str(n) + " tests/regress cases (-O1/-O2/GC64K/eval + a64/notc per header) OK")
    );
  }
}

/** Ordered list of evicted compiler selftest modules for Phase 23 regress tests. */
// local
function xatRgSelftestModules(): unknown {
  return [
    "tests/compiler/selftest/xa_air_selftest.aln",
    "tests/compiler/selftest/xa_air_opt_selftest_a.aln",
    "tests/compiler/selftest/xa_air_opt_selftest_b.aln",
    "tests/compiler/selftest/xa_air_opt_selftest_c.aln",
    "tests/compiler/selftest/xa_air_opt_selftest_d.aln",
    "tests/compiler/selftest/xa_air_ra_rt_selftest.aln",
    "tests/compiler/selftest/xa_be_x64_selftest_a.aln",
    "tests/compiler/selftest/xa_be_x64_selftest_b.aln",
    "tests/compiler/selftest/xa_be_a64_selftest_a.aln",
    "tests/compiler/selftest/xa_be_a64_selftest_b.aln",
    "tests/compiler/selftest/xa_be_wasm_selftest.aln",
    "tests/compiler/selftest/xa_be_misc_selftest.aln",
    "tests/compiler/selftest/xa_be_leaf_fixtures.aln",
    "tests/compiler/selftest/xa_be_leaf_tests.aln",
    "tests/compiler/selftest/xa_be_leaf_tests_b.aln",
    "tests/compiler/selftest/xa_be_leaf_tests_c.aln",
    "tests/compiler/selftest/xa_acr_selftest.aln"
  ];
}

/** Return the mtime (seconds) of path via guarded sys-stat, or -1 if absent/unreadable. */
// local
/** @caps (!fs-ro !try) */
function xatRgPathMtime(path: unknown): unknown {
  const r = xaTry(
    (() => {
      return sysStat(path);
    })
  );
  const st = (al_eq(al_at(r, 0n), sym("ok")) ? al_at(r, 1n) : null);
  if ((st === null)) {
    return -1n;
  } else {
    return nth(1n, st);
  }
}

/** True when every path in inputs exists and has mtime strictly older than bin-mt. */
// local
/** @caps (!fs-ro !try) */
function xatRgInputsOlderP(inputs: unknown, binMt: unknown): unknown {
  if ((inputs === null)) {
    return true;
  } else {
    const mt = xatRgPathMtime(head(inputs));
    if (((mt < 0n) || (mt >= binMt))) {
      return null;
    } else {
      return xatRgInputsOlderP(tail(inputs), binMt);
    }
  }
}

/** Concatenate files with newline separators into one string. */
// local
/** @caps !fs-ro */
function xatRgConcatFiles(files: unknown, acc: unknown): unknown {
  if ((files === null)) {
    const joined = stringJoin(reverse(acc), "\n");
    const n = al_len(joined);
    if (((n > 0n) && (al_at(joined, al_wrap((n - 1n))) === 10n))) {
      return joined;
    } else {
      return (joined + "\n");
    }
  } else {
    return xatRgConcatFiles(tail(files), cons(readFile(head(files)), acc));
  }
}

/** True iff any prepared regression case's source references alien-compiler-selftest. */
// local
/** @caps (!fs-ro !try) */
function xatRgSpecsNeedSelftestP(specs: unknown): unknown {
  if ((specs === null)) {
    return null;
  } else {
    const lp = al_at(head(specs), 2n);
    const r = xaTry(
      (() => {
        return readFile(lp);
      })
    );
    if ((al_eq(al_at(r, 0n), sym("ok")) &&
      al_truthy(xatContains(al_at(r, 1n), "alien-compiler-selftest")))) {
      return true;
    } else {
      return xatRgSpecsNeedSelftestP(tail(specs));
    }
  }
}

/** Strip trailing '/' characters from path (preserving root "/"). */
// local
function xatRgRstripSlash(s: unknown): unknown {
  const n = al_len(s);
  if (((n > 1n) && (al_at(s, al_wrap((n - 1n))) === 47n))) {
    return xatRgRstripSlash(al_sub(s, 0n, al_wrap((n - 1n))));
  } else {
    return s;
  }
}

/** Derive the repository root from cfg's "dir" (defaulting to "." when dir is "src" or "src/"). */
// local
function xatRgRepoRoot(srcDir: unknown): unknown {
  const clean = xatRgRstripSlash(srcDir);
  const i = xatLastSlash(clean, al_wrap((al_len(clean) - 1n)));
  if ((i < 0n)) {
    return ".";
  } else if ((i === 0n)) {
    return "/";
  } else {
    return al_sub(clean, 0n, i);
  }
}

/** Find the last '/' index in s at or before i, or -1 if absent. */
// local
function xatLastSlash(s: unknown, i: unknown): unknown {
  if ((i < 0n)) {
    return -1n;
  } else if ((al_at(s, i) === 47n)) {
    return i;
  } else {
    return xatLastSlash(s, al_wrap((i - 1n)));
  }
}

/** Trim trailing CR/LF characters from s. */
// local
function xatRgRstripNl(s: unknown): unknown {
  const n = al_len(s);
  if (((n > 0n) && ((al_at(s, al_wrap((n - 1n))) === 10n) || (al_at(s, al_wrap((n - 1n))) === 13n)))) {
    return xatRgRstripNl(al_sub(s, 0n, al_wrap((n - 1n))));
  } else {
    return s;
  }
}

/** Prefix every path in paths with repo root. */
// local
function xatRgPrefixPaths(repo: unknown, paths: unknown): unknown {
  if ((paths === null)) {
    return null;
  } else {
    return cons(xatPathJoin(repo, head(paths)), xatRgPrefixPaths(repo, tail(paths)));
  }
}

/** Create an exclusive temporary file under dir with prefix using mktemp, or "" on failure. */
// local
/** @caps !exec */
function xatRgMktemp(dir: unknown, pfx: unknown): unknown {
  const r = sysExec(["/bin/sh", "-c", "mktemp -- \"$1/$2.XXXXXX\"", "_", dir, pfx], "");
  if ((head(r) === 0n)) {
    return xatRgRstripNl(head(tail(r)));
  } else {
    return "";
  }
}

/** Atomically rename src to dst via sys-rename (fails closed if dst is an existing directory). */
// local
/** @caps (!fs !try) */
function xatRgRenameExact(src: unknown, dst: unknown): unknown {
  const r = xaTry(
    (() => {
      return sysRename(src, dst);
    })
  );
  return (al_eq(al_at(r, 0n), sym("ok")) ? al_at(r, 1n) : null);
}

/** Atomic Make-free fallback build of build/alien-compiler-selftest for Phase 23. */
// local
/** @caps (!io !fs !exec !try) */
function xatRgBuildSelftestDirect(repo: unknown, comp: unknown, bin: unknown): unknown {
  const bdir = xatPathJoin(repo, "build");
  const allDst = xatPathJoin(repo, "build/xa_compiler_selftest_all.aln");
  const tmpSrc = xatRgMktemp(bdir, ".st_all");
  const tmpBin = xatRgMktemp(bdir, ".st_bin");
  if ((al_equal(tmpSrc, "") || al_equal(tmpBin, ""))) {
    if ((!(al_equal(tmpSrc, "")))) {
      sysExec(["/bin/rm", "-f", "--", tmpSrc], "");
    }
    if ((!(al_equal(tmpBin, "")))) {
      sysExec(["/bin/rm", "-f", "--", tmpBin], "");
    }
    return ("Regress: failed to create temp files under " + bdir);
  } else {
    const files = xatRgPrefixPaths(repo, cons("src/xa_compiler_all.aln", xatRgSelftestModules()));
    const _w = writeFile(tmpSrc, xatRgConcatFiles(files, null));
    const res = sysExec(
      [comp, "--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", tmpSrc, "--out-elf", tmpBin],
      ""
    );
    if ((!(head(res) === 0n))) {
      sysExec(["/bin/rm", "-f", "--", tmpSrc, tmpBin], "");
      return ("Regress: failed to build " + bin + ": " + head(tail(res)) + nth(2n, res));
    } else {
      const cm = sysExec(["/bin/chmod", "0755", tmpBin], "");
      const okCm = al_bool((head(cm) === 0n));
      const okS = (al_truthy(okCm) ? xatRgRenameExact(tmpSrc, allDst) : null);
      const okB = (al_truthy(okS) ? xatRgRenameExact(tmpBin, bin) : null);
      if (al_truthy(okB)) {
        return "";
      } else {
        sysExec(["/bin/rm", "-f", "--", tmpSrc, tmpBin], "");
        return ("Regress: failed to install " + bin + " (exact rename refused or chmod failed)");
      }
    }
  }
}

/**
 * Ensure build/alien-compiler-selftest exists and is fresh on Linux when the selected corpus uses it, recording its
 * resolved path under td/selftest_compiler so out-of-checkout regress runs pass SELFTEST_COMPILER to child fixtures.
 */
// local
/** @caps (!io !fs !exec !try) */
function xatRgEnsureSelftest(cfg: unknown, comp: unknown, specs: unknown, td: unknown): unknown {
  const os = head(tail(sysExec(["uname", "-s"], "")));
  const envR = sysExec(["printenv", "SELFTEST_COMPILER"], "");
  const override = ((head(envR) === 0n) ? xatRgRstripNl(head(tail(envR))) : "");
  if ((stringFind(os, "Darwin", 0n) >= 0n)) {
    return "";
  } else if ((!al_truthy(xatRgSpecsNeedSelftestP(specs)))) {
    return "";
  } else if ((al_len(override) > 0n)) {
    writeFile(xatPathJoin(td, "selftest_compiler"), override);
    return "";
  } else {
    const repo = xatRgRepoRoot((cfg.get("dir") ?? null));
    const bin = xatPathJoin(repo, "build/alien-compiler-selftest");
    const stR = xaTry(
      (() => {
        return sysStat(bin);
      })
    );
    const st = (al_eq(al_at(stR, 0n), sym("ok")) ? al_at(stR, 1n) : null);
    const execP = (
      al_bool((!(st === null))) &&
      (al_bool((!(al_truthy(nth(3n, st))))) && al_bool((!((nth(2n, st) & 73n) === 0n))))
    );
    const binMt = (al_truthy(execP) ? nth(1n, st) : -1n);
    const inputs = cons(comp, xatRgPrefixPaths(repo, cons("src/xa_compiler_all.aln", xatRgSelftestModules())));
    const err = (
      ((binMt > 0n) && al_truthy(xatRgInputsOlderP(inputs, binMt)))
        ? ""
        : (() => {
          const mk = sysExec(["/bin/sh", "-c", "command -v make"], "");
          const mkBin = ((head(mk) === 0n) ? xatRgRstripNl(head(tail(mk))) : "");
          if ((al_len(mkBin) > 0n)) {
            const br = sysExec([mkBin, "-C", repo, "-s", "build/alien-compiler-selftest"], "");
            if ((head(br) === 0n)) {
              return "";
            } else {
              return ("Regress: make -C " + repo + " -s build/alien-compiler-selftest failed: " + head(tail(br)) + nth(2n, br));
            }
          } else {
            return xatRgBuildSelftestDirect(repo, comp, bin);
          }
        })()
    );
    if (al_equal(err, "")) {
      writeFile(xatPathJoin(td, "selftest_compiler"), bin);
      return "";
    } else {
      return err;
    }
  }
}

/** Phase 23: run the `tests/regress/` corpus (sequentially or in parallel) across -O1, -O2, GC64K, eval and a64 modes. */
/** @caps (!io !fs !net !exec !actors !try) */
export function xatRunRegress(cfg: unknown, td: unknown): unknown {
  const t0 = sysTimeNs();
  const comp = (cfg.get("compiler") ?? null);
  const evalBin = (cfg.get("eval") ?? null);
  const jobs = (cfg.get("jobs") ?? null);
  const prep = xatRgPrepare(cfg, td);
  if (al_eq(al_at(prep, 0n), sym("err"))) {
    return al_at(prep, 1n);
  } else {
    const units = al_at(prep, 2n);
    const qemu = al_at(prep, 3n);
    const nu = xatListLen(units);
    const resMap = ((nu === 0n) ? new Map() : ((jobs <= 1n) ? (() => {
      const dm = xatDmStart(comp, td, "rg0");
      return xatRgSerialLoop(units, dm, comp, evalBin, qemu, td, new Map());
    })() : (() => {
      const nw = ((jobs < nu) ? jobs : nu);
      const pids = xatRgSpawnWorkers(self(), comp, evalBin, qemu, td, nw, null);
      const [rem, pend, active] = xatRgDispatchInit(pids, units, 0n, new Map());
      return xatRgPoolLoop(rem, pend, nw, new Map(), active);
    })()));
    return xatRgAggregate(prep, resMap, td, t0);
  }
}

/** Construct the default test-runner configuration map (paths, jobs=16, all 24 phases). */
export function xatDefaultCfg(): unknown {
  const m = new Map();
  const m_2 = mapPut(m, "dir", "src");
  const m_3 = mapPut(m_2, "compiler", "build/alien-compiler");
  const m_4 = mapPut(m_3, "eval", "build/alien-eval");
  const m_5 = mapPut(m_4, "linker", "build/alien-link");
  const m_6 = mapPut(m_5, "cli", "build/alien");
  const m_7 = mapPut(m_6, "regress-dir", "tests/regress");
  const m_8 = mapPut(m_7, "only", -1n);
  const m_9 = mapPut(m_8, "jobs", 16n);
  const m_10 = mapPut(m_9, "skip-bootstrap", null);
  const m_11 = mapPut(m_10, "phases", null);
  const m_12 = mapPut(m_11, "worker", null);
  const m_13 = mapPut(m_12, "skip-out", "");
  const m_14 = mapPut(m_13, "summary-out", "");
  const m_15 = mapPut(m_14, "work-dir", "");
  return m_15;
}

