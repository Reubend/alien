// [Alien pure view (js) | 20 fns, 0 structs | 15 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Run the guarded optimizer on a source text with an explicit certifying mode and literal-get switch, returning
 * `(vec ok out rewritten verified)`; `ok` is nil when the text does not parse.
 */
// local
/** @param {string} src @param {boolean} rlc @param {boolean} litget @caps (!fs-ro !try) @returns {readonly unknown[]} */
function xaoStT15Run(src, laws, rlc, litget) {
  const pres = xaoParseLisp(src);
  if ((head(pres) === null)) {
    return [null, tail(pres), 0n, 0n];
  } else {
    const forms = tail(pres);
    const [oforms, sv, _crecs] = xaoOptimizeProgramGuardedResLg(forms, laws, 4n, 250n, rlc, xaoMgResolve(forms, ".", null), litget);
    return [true, xaoFormatOut(oforms), al_at(sv, 1n), al_at(sv, 2n)];
  }
}

/**
 * Text assertion over one guarded run: every `present` needle survives, no `absent` needle appears, and exactly
 * `rc` defs are rewritten (`vc` of them verified, the rest using trusted custom laws).
 */
// local
/** @param {string} name @param {string} src @param {readonly string[]} present @param {readonly string[]} absent @param {bigint} rc @param {bigint} vc @param {boolean} rlc @param {boolean} litget @caps (!io !fs-ro !try) @returns {boolean} */
function xaoStT15Check(name, src, present, absent, rc, vc, laws, rlc, litget) {
  const r = xaoStT15Run(src, laws, rlc, litget);
  const out = al_at(r, 1n);
  const pass = (
    al_truthy(al_at(r, 0n))
      ? (
        al_truthy(xaoStT12AllInP(out, present))
          ? (
            al_truthy(xaoStT12NoneInP(out, absent))
              ? (al_bool((al_at(r, 2n) === rc)) && al_bool((al_at(r, 3n) === vc)))
              : null
          )
          : null
      )
      : null
  );
  return xaoStReport(
    name,
    pass,
    (out + " (rewritten=" + al_str(al_at(r, 2n)) + " verified=" + al_str(al_at(r, 3n)) + ")")
  );
}

/** Default-mode shorthand of xao-st-t15-check (literal-get law on, no Lean certificate). */
// local
/** @param {string} name @param {string} src @param {readonly string[]} present @param {readonly string[]} absent @param {bigint} rc @caps (!io !fs-ro !try) @returns {boolean} */
function xaoStT15Chk(name, src, present, absent, rc, laws) {
  return xaoStT15Check(name, src, present, absent, rc, rc, laws, null, true);
}

/**
 * The builtin laws plus one trusted custom law, `(- (+ x 1) 1) -> x`, which is wrong for floats: it fires on
 * untyped values and must never fire on an `int`/`num`-tainted operand.
 */
// local
function xaoStT15Claws(laws) {
  const r = xaoParseLawForms([[sym("law"), sym("t15-addsub1"), [sym("x")], [sym("-"), [sym("+"), sym("x"), 1n], 1n], sym("x")]]);
  if ((head(r) === null)) {
    return laws;
  } else {
    return xaoAppendFast(laws, tail(r));
  }
}

/** A sibling def that always folds, so a kept-verbatim def is told apart from a program kept whole. */
// local
/** @returns {string} */
function xaoStT15Sib() {
  return "(def sib ((x i64)) -> i64 (fx+ 3 4))\n";
}

/**
 * Source of the accepted trait program: an N-ary trait and impls, a parameterized impl binding an associated type,
 * `:where` constraints including an equality, and impl members that still fold.
 */
// local
/** @returns {string} */
function xaoStT15TraitSrc() {
  return ("(trait (Convert a b) (convert ((x a)) -> b))\n" + "(impl (Convert i64 str) (def convert ((x i64)) -> str (number-to-string (fx+ x (fx+ 1 2)))))\n" + "(trait (Seq c) (:type Elem Show) (seq-len ((xs c)) -> i64) (seq-head ((xs c)) -> (? Elem)))\n" + "(impl (a) (Seq (list a)) (:type Elem a) (def seq-len ((xs (list a))) -> i64 (fx* (fx+ 1 1) 1)) " + "(def seq-head ((xs (list a))) -> (? a) (if (null xs) nil (car xs))))\n" + "(impl ((a Show) (b Show)) (Convert (pair a b) str) (def convert ((x (pair a b))) -> str (number-to-string (fx+ 2 2))))\n" + "(impl (Seq str) (:type Elem i64) (def seq-len ((xs str)) -> i64 (fx- 9 1)) (def seq-head ((xs str)) -> (? i64) nil))\n" + "(def (to-pair a b :where (Convert a b)) ((x a)) -> (pair a b) (cons x (convert x)))\n" + "(def (first-or c :where (Seq c)) ((xs c) (d (Elem c))) -> (Elem c) (let ((h (seq-head xs))) (if (null h) d h)))\n" + "(def (sum-seq c :where (Seq c) (= (Elem c) i64)) ((xs c)) -> i64 (fx+ (seq-len xs) (fx* 2 3)))\n" + xaoStT15Sib());
}

/** Wave-T15 trait acceptance: every new form is kept verbatim while the defs and impl members around it optimize. */
// local
/** @caps (!io !fs-ro !try) @returns {boolean} */
function xaoStT15TraitsOk(laws) {
  return xaoAllPass(
    xaoStT15Chk("t15-nary-trait-impl-where-accepted", xaoStT15TraitSrc(), [
      "(trait (convert a b) (convert ((x a)) -> b))",
      "(number-to-string (fx+ x 3))",
      "(impl (a) (seq (list a)) (:type elem a)",
      "(def seq-len ((xs (list a))) -> i64 2)",
      "(impl ((a show) (b show)) (convert (pair a b) str) (def convert ((x (pair a b))) -> str (number-to-string 4)))",
      "(def seq-len ((xs str)) -> i64 8)",
      "(def (sum-seq c :where (seq c) (= (elem c) i64)) ((xs c)) -> i64 (fx+ (seq-len xs) 6))",
      "(def (to-pair a b :where (convert a b))",
      "(def sib ((x i64)) -> i64 7)"
    ], null, 6n, laws),
    xaoStReport(
      "t15-shared-pimpl-rule",
      (
        al_truthy(xaoOptParamImplFormP(
          [
            sym("impl"),
            [sym("a")],
            [sym("seq"), [sym("list"), sym("a")]],
            [sym("def"), sym("f"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
          ]
        ))
          ? (
            al_truthy(xaoOptImplFormP(
              [
                sym("impl"),
                [sym("seq"), sym("str")],
                [sym(":type"), sym("elem"), sym("i64")],
                [sym("def"), sym("f"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
              ]
            ))
              ? (
                al_truthy(xaoOptImplFormP(
                  [
                    sym("impl"),
                    [sym("tr"), sym("i64")],
                    [sym("def-"), sym("f"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
                  ]
                ))
                  ? (
                    al_truthy(xaoOptImplFormP(
                      [
                        sym("impl"),
                        [sym("tr"), sym("i64")],
                        [sym("defun-local"), sym("f"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
                      ]
                    ))
                      ? (
                        al_truthy(xaoOptImplFormP([sym("impl"), [sym("convert"), sym("i64"), sym("str")]]))
                          ? (
                            al_bool((xaoOptImplFormP(
                              [
                                sym("impl"),
                                [sym("a")],
                                [sym("seq"), [sym("list"), sym("a")]],
                                [sym("def"), sym("f"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
                              ]
                            ) === null)) &&
                            (
                              al_bool((xaoOptParamImplFormP(
                                [
                                  sym("impl"),
                                  [sym("tr"), sym("i64")],
                                  [sym("def-"), sym("f"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
                                ]
                              ) === null)) &&
                              al_bool((xaoOptParamImplFormP(
                                [
                                  sym("impl"),
                                  [sym("a"), sym("a")],
                                  [sym("seq"), [sym("pair"), sym("a"), sym("a")]],
                                  [sym("def"), sym("f"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
                                ]
                              ) === null))
                            )
                          )
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      ),
      "parameterized iff the third element is a non-def, non-keyword headed list"
    ),
    xaoStReport(
      "t15-header-where-grammar",
      (
        al_truthy(xaoFnHdrValidP([sym("f"), sym("a"), sym("b"), sym(":where"), [sym("convert"), sym("a"), sym("b")]]))
          ? (
            al_truthy(xaoFnHdrValidP(
              [
                sym("f"),
                sym("c"),
                sym(":where"),
                [sym("seq"), sym("c")],
                [sym("="), [sym("elem"), sym("c")], sym("i64")]
              ]
            ))
              ? (
                al_equal(xaoFnHdrTparams([sym("f"), sym("a"), sym("b"), sym(":where"), [sym("convert"), sym("a"), sym("b")]]), [sym("a"), sym("b")]) &&
                (
                  al_bool((xaoFnHdrValidP([sym("f"), sym("a"), sym(":where")]) === null)) &&
                  (
                    al_bool((xaoFnHdrValidP([sym("f"), sym(":where"), [sym("seq"), sym("c")]]) === null)) &&
                    (
                      al_bool((xaoFnHdrValidP([sym("f"), sym("a"), sym(":foo")]) === null)) &&
                      (
                        al_bool((xaoFnHdrValidP([sym("f"), sym("a"), sym(":where"), [sym("seq"), sym("c")], 3n]) === null)) &&
                        (
                          al_bool((xaoFnHdrValidP([sym("f"), sym("a"), sym(":where"), [sym("="), sym("elem"), sym("i64")]]) === null)) &&
                          al_bool((xaoFnHdrValidP([sym("f"), sym("a"), sym(":where"), [sym(":seq"), sym("a")]]) === null))
                        )
                      )
                    )
                  )
                )
              )
              : null
          )
          : null
      ),
      ":where needs a constraint, keywords are never type parameters"
    )
  );
}

/**
 * Wave-T15 trait rejections: a def with a malformed header is kept verbatim while its sibling folds; an unreadable
 * trait or impl, or a reserved space-led declaration, keeps the whole program verbatim.
 */
// local
/** @caps (!io !fs-ro !try) @returns {boolean} */
function xaoStT15TraitsRej(laws) {
  return xaoAllPass(
    xaoStT15Chk("t15-where-empty-and-keyword-param-def-kept", ("(def (f a :where) ((x a)) -> i64 (fx+ 1 2))\n(def (g a :foo) ((x a)) -> i64 (fx+ 1 2))\n" + xaoStT15Sib()), [
      "(def (f a :where) ((x a)) -> i64 (fx+ 1 2))",
      "(def (g a :foo) ((x a)) -> i64 (fx+ 1 2))",
      "(def sib ((x i64)) -> i64 7)"
    ], null, 1n, laws),
    xaoStT15Chk("t15-dup-trait-param-program-kept", ("(trait (C a a) (foo ((x a)) -> a))\n" + xaoStT15Sib()), ["(fx+ 3 4)"], null, 0n, laws),
    xaoStT15Chk("t15-space-led-trait-program-kept", ("(trait (| c| a) (foo ((x a)) -> a))\n" + xaoStT15Sib()), ["(fx+ 3 4)"], null, 0n, laws),
    xaoStT15Chk("t15-space-led-assoc-program-kept", ("(trait (C a) (:type | e|) (foo ((x a)) -> a))\n" + xaoStT15Sib()), ["(fx+ 3 4)"], null, 0n, laws),
    xaoStT15Chk("t15-space-led-struct-program-kept", ("(struct | rec:c| (x i64))\n" + xaoStT15Sib()), ["(fx+ 3 4)"], null, 0n, laws),
    xaoStT15Chk("t15-space-led-impl-target-program-kept", ("(impl (Show | rec:c|) (def shw ((v i64)) -> str \"x\"))\n" + xaoStT15Sib()), ["(fx+ 3 4)"], null, 0n, laws),
    xaoStT15Chk("t15-record-impl-target-program-kept", ("(impl (Show (record (:a i64))) (def shw ((v i64)) -> str \"x\"))\n" + xaoStT15Sib()), ["(fx+ 3 4)"], null, 0n, laws),
    xaoStT15Chk("t15-keyword-trait-param-program-kept", ("(trait (C :a) (foo ((x i64)) -> i64))\n" + xaoStT15Sib()), ["(fx+ 3 4)"], null, 0n, laws),
    xaoStT15Chk("t15-nary-trait-method-shadows-builtin", ("(trait (C a b) (car ((x a)) -> b))\n(def h () (car (cons 1 2)))\n" + xaoStT15Sib()), ["(def h nil (car (cons 1 2)))", "(def sib ((x i64)) -> i64 7)"], null, 1n, laws),
    xaoStT15Chk("t15-nary-impl-member-shadows-builtin", ("(trait (C a b) (foo ((x a)) -> b))\n(impl (C i64 str) (def car ((x i64)) -> str \"c\"))\n" + "(def h () (car (cons 1 2)))\n" + xaoStT15Sib()), ["(def h nil (car (cons 1 2)))", "(def sib ((x i64)) -> i64 7)"], null, 1n, laws)
  );
}

/** Wave-T15 record grammar at the type-expression level. */
// local
/** @caps !io @returns {boolean} */
function xaoStT15RecGrammar() {
  const rs = mapPut(new Map(), "r", true);
  return xaoStReport(
    "t15-record-type-grammar",
    (
      al_truthy(xaoTypeExprPWith(
        [
          sym("record"),
          [sym(":host"), sym("str")],
          [sym(":port"), sym("i64")],
          [sym(":timeout"), sym(":opt"), sym("i64")]
        ],
        null,
        true
      ))
        ? (
          al_truthy(xaoTypeExprPWith([sym("record")], null, true))
            ? (
              al_truthy(xaoTypeExprPWith([sym("record"), sym("&open")], null, true))
                ? (
                  al_truthy(xaoTypeExprPWith([sym("record"), [sym(":host"), sym("str")], sym("&open"), sym("r")], rs, true))
                    ? (
                      al_truthy(xaoTypeExprPWith([sym("!record"), [sym(":n"), sym("i64")]], null, true))
                        ? (
                          al_truthy(xaoTypeExprPWith(
                            [sym("record"), [sym(":inner"), [sym("record"), [sym(":z"), [sym("?"), sym("bool")]]]]],
                            null,
                            true
                          ))
                            ? (
                              (xaoTypeExprPWith([sym("record"), [sym(":host"), sym("str")], sym("&open"), sym("r")], null, true) === null)
                                ? (
                                  (xaoTypeExprPWith([sym("record"), [sym(":a"), sym("i64")], [sym(":a"), sym("str")]], null, true) === null)
                                    ? (
                                      (xaoTypeExprPWith([sym("record"), [sym(":a"), sym("i64")], [sym(":a"), sym("str")]], null, true) === null)
                                        ? (
                                          (xaoTypeExprPWith([sym("record"), [sym("host"), sym("str")]], null, true) === null)
                                            ? (
                                              (xaoTypeExprPWith([sym("record"), [sym(":host")]], null, true) === null)
                                                ? (
                                                  (xaoTypeExprPWith([sym("record"), [sym(":host"), sym(":opt")]], null, true) === null)
                                                    ? (
                                                      (xaoTypeExprPWith([sym("record"), [sym(":host"), sym("str"), sym("i64")]], null, true) === null)
                                                        ? (
                                                          (xaoTypeExprPWith([sym("record"), sym("&open"), [sym(":host"), sym("str")]], null, true) === null)
                                                            ? (
                                                              (xaoTypeExprPWith([sym("record"), [sym(":"), sym("str")]], null, true) === null)
                                                                ? (
                                                                  (xaoTypeExprPWith([sym("list"), [sym("!record"), [sym(":a"), sym("i64")]]], null, true) === null)
                                                                    ? (
                                                                      (xaoTypeExprPWith(sym("record"), null, true) === null)
                                                                        ? (
                                                                          (xaoTypeExprPWith(sym(" rec:c"), null, true) === null)
                                                                            ? (
                                                                              (xaoTypeExprPWith(xaoStT15Nest(17n), null, true) === null)
                                                                                ? (
                                                                                  al_truthy(xaoTypeExprPWith(xaoStT15Nest(16n), null, true))
                                                                                    ? (al_truthy(xaoReservedTypeAliasNameP("record")) ? xaoReservedTypeAliasNameP(" rec:c") : null)
                                                                                    : null
                                                                                )
                                                                                : null
                                                                            )
                                                                            : null
                                                                        )
                                                                        : null
                                                                    )
                                                                    : null
                                                                )
                                                                : null
                                                            )
                                                            : null
                                                        )
                                                        : null
                                                    )
                                                    : null
                                                )
                                                : null
                                            )
                                            : null
                                        )
                                        : null
                                    )
                                    : null
                                )
                                : null
                            )
                            : null
                        )
                        : null
                    )
                    : null
                )
                : null
            )
            : null
        )
        : null
    ),
    "fields, optional keys, rows, uniqueness, nesting cap and reserved names"
  );
}

/** A record type nested `n` deep through one field. */
// local
/** @param {bigint} n */
function xaoStT15Nest(n) {
  if ((n <= 1n)) {
    return [sym("record"), [sym(":z"), sym("i64")]];
  } else {
    return [sym("record"), [sym(":z"), xaoStT15Nest(al_wrap((n - 1n)))]];
  }
}

/**
 * Wave-T15 record acceptance: aliases of records, refined fields, optional keys and rows are accepted and bodies
 * still fold; malformed record annotations keep only their own def.
 */
// local
/** @caps (!io !fs-ro !try) @returns {boolean} */
function xaoStT15Records(laws) {
  return xaoAllPass(
    xaoStT15Chk("t15-record-alias-program-optimizes", ("(type Port (i64 p (and (>= p 1) (<= p 65535))))\n" + "(type Config (record (:host str) (:port Port) (:tls (? bool)) (:timeout :opt i64)))\n" + "(def endpoint ((c Config)) -> str (cat (get c ':host) (number-to-string (fx+ 1 2))))\n" + "(def (get-host r) ((cfg (record (:host str) &open r))) -> str (cat (get cfg ':host) (number-to-string (fx+ 1 2))))\n" + "(def bump ((c (!record (:n i64)))) -> (!record (:n i64)) (put c ':n (fx* 2 3)))\n" + xaoStT15Sib()), [
      "(type config (record (:host str) (:port port) (:tls (? bool)) (:timeout :opt i64)))",
      "(number-to-string 3)",
      "-> str (cat (get cfg ':host) (number-to-string 3)))",
      "(put c ':n 6)",
      "(def sib ((x i64)) -> i64 7)"
    ], null, 4n, laws),
    xaoStT15Chk("t15-malformed-record-def-kept", ("(def f ((c (record (:a i64) (:a i64)))) -> i64 (fx+ 1 2))\n" + "(def g ((c (record (:a i64) &open r))) -> i64 (fx+ 1 2))\n" + "(def h ((c (list (!record (:a i64))))) -> i64 (fx+ 1 2))\n" + "(def k ((c record)) -> i64 (fx+ 1 2))\n" + xaoStT15Sib()), [
      "(def f ((c (record (:a i64) (:a i64)))) -> i64 (fx+ 1 2))",
      "(def g ((c (record (:a i64) &open r))) -> i64 (fx+ 1 2))",
      "(def h ((c (list (!record (:a i64))))) -> i64 (fx+ 1 2))",
      "(def k ((c record)) -> i64 (fx+ 1 2))",
      "(def sib ((x i64)) -> i64 7)"
    ], null, 1n, laws),
    xaoStT15Chk("t15-type-named-record-program-kept", ("(type record i64)\n" + xaoStT15Sib()), ["(fx+ 3 4)"], null, 0n, laws)
  );
}

/**
 * Source of the taint program: every `t*` def reads a value that may be a BigInt or float through a record field or
 * an associated type projection, every `u*` def reads only fixnum-or-untyped values.
 */
// local
/** @returns {string} */
function xaoStT15TaintSrc() {
  return ("(type Config (record (:host str) (:port i64) (:n :opt int)))\n" + "(type Deep (record (:j (record (:z num)))))\n" + "(type Plain (record (:host str) (:port i64)))\n" + "(struct Box (cfg (record (:v int))))\n" + "(trait (Seq c) (:type Elem) (seq-head ((xs c)) -> (? Elem)))\n" + "(impl (Seq str) (:type Elem int) (def seq-head ((xs str)) -> (? int) nil) " + "(def peek ((e Elem)) -> any (- (+ e 1) 1)))\n" + "(def t1 ((c Config)) -> any (- (+ (get c ':n) 1) 1))\n" + "(def t2 ((c Deep)) -> any (- (+ (get (get c ':j) ':z) 1) 1))\n" + "(def (t3 c :where (Seq c)) ((xs c) (d (Elem c))) -> any (- (+ d 1) 1))\n" + "(def t4 ((c (? Config))) -> any (- (+ (get c ':n) 1) 1))\n" + "(def t5 ((b Box)) -> any (- (+ (get (box-cfg b) ':v) 1) 1))\n" + "(def mk () -> (record (:v num)) (map ':v 1.5))\n" + "(def t6 () -> any (- (+ (get (mk) ':v) 1) 1))\n" + "(def t7 ((c Config)) -> any (let ((d c)) (- (+ (get d ':n) 1) 1)))\n" + "(def t8 ((c (list (record (:k int))))) -> any (- (+ (get (car c) ':k) 1) 1))\n" + "(def u1 ((c Plain)) -> any (- (+ (get c ':port) 1) 1))\n" + "(def u2 (x) (- (+ x 1) 1))\n");
}

/**
 * Wave-T15 taint safety: the trusted float-unsound custom law fires on the `u*` defs and never on a `t*` def or the
 * impl member reading an associated type.
 */
// local
/** @caps (!io !fs-ro !try) @returns {boolean} */
function xaoStT15Taint(laws) {
  return xaoStT15Check("t15-int-num-taint-through-records-and-assoc", xaoStT15TaintSrc(), [
    "(def peek ((e elem)) -> any (- (+ e 1) 1))",
    "(def t1 ((c config)) -> any (- (+ (get c ':n) 1) 1))",
    "(def t2 ((c deep)) -> any (- (+ (get (get c ':j) ':z) 1) 1))",
    "(def (t3 c :where (seq c)) ((xs c) (d (elem c))) -> any (- (+ d 1) 1))",
    "(def t4 ((c (? config))) -> any (- (+ (get c ':n) 1) 1))",
    "(def t5 ((b box)) -> any (- (+ (get (box-cfg b) ':v) 1) 1))",
    "(def t6 nil -> any (- (+ (get (mk) ':v) 1) 1))",
    "(let ((d c)) (- (+ (get d ':n) 1) 1))",
    "(def t8 ((c (list (record (:k int))))) -> any (- (+ (get (car c) ':k) 1) 1))",
    "(def u1 ((c plain)) -> any (get c ':port))",
    "(def u2 (x) x)"
  ], null, 2n, 0n, xaoStT15Claws(laws), null, true);
}

/** Wave-T15 taint classification at the declared-kind level. */
// local
/** @caps !io @returns {boolean} */
function xaoStT15TaintKinds() {
  const al = mapPut(mapPut(new Map(), "cfg", [sym("alias"), null, [sym("record"), [sym(":n"), sym("int")]]]), xaoT15AssocKey("elem"), [sym("alias"), null, sym("num")]);
  return xaoStReport(
    "t15-declared-kind-taint",
    (
      al_eq(xaoDeclaredTypeKindAl([sym("record"), [sym(":n"), sym("int")]], al), sym("num")) &&
      (
        al_eq(xaoDeclaredTypeKindAl([sym("record"), [sym(":n"), sym(":opt"), sym("number")]], al), sym("num")) &&
        (
          al_eq(xaoDeclaredTypeKindAl(sym("cfg"), al), sym("num")) &&
          (
            al_eq(xaoDeclaredTypeKindAl([sym("?"), sym("cfg")], al), sym("num")) &&
            (
              al_eq(xaoDeclaredTypeKindAl([sym("elem"), sym("c")], al), sym("num")) &&
              (
                al_eq(xaoDeclaredTypeKindAl([sym("m/elem"), sym("c")], al), sym("num")) &&
                (
                  al_eq(xaoDeclaredTypeKindAl(sym("elem"), al), sym("num")) &&
                  (
                    al_eq(xaoDeclaredTypeKind([sym("!record"), [sym(":a"), [sym("record"), [sym(":b"), sym("int")]]]]), sym("num")) &&
                    (
                      al_bool((xaoDeclaredTypeKindAl([sym("record"), [sym(":n"), sym("i64")], [sym(":s"), sym("str")]], al) === null)) &&
                      (
                        al_bool((xaoDeclaredTypeKindAl([sym("list"), sym("i64")], al) === null)) &&
                        al_eq(xaoDeclResultTaintKindAl([sym("record"), [sym(":v"), sym("int")]], al), sym("ret-num"))
                      )
                    )
                  )
                )
              )
            )
          )
        )
      )
    ),
    "records reaching int/num and every projection fail closed; fixnum-only records do not"
  );
}

/**
 * Wave-T15 literal-get positives: map literals, make-map and put chains and map-get fold when every discarded value
 * is pure and total; an impure selected value is kept (its effect still runs).
 */
// local
/** @caps (!io !fs-ro !try) @returns {boolean} */
function xaoStT15LitgetOk(laws) {
  return xaoStT15Chk("t15-litget-folds", ("(def a1 () -> i64 (get (map ':a 1 ':b 2) ':b))\n" + "(def a2 ((x i64)) -> i64 (map-get (map-put (map-put (make-map) ':a x) ':b 3) ':a))\n" + "(def a3 ((x i64) (y i64)) -> i64 (get (put (map ':a y) ':b x) ':b))\n" + "(def a4 ((x i64)) -> any (get (map ':a (print x) ':b \"s\") ':a))\n" + "(def a5 ((x i64)) -> any (get (map 'p x 'q nil) 'p))\n"), [
    "(def a1 nil -> i64 2)",
    "(def a2 ((x i64)) -> i64 x)",
    "(def a3 ((x i64) (y i64)) -> i64 x)",
    "(def a4 ((x i64)) -> any (print x))",
    "(def a5 ((x i64)) -> any x)"
  ], null, 5n, laws);
}

/**
 * Wave-T15 literal-get negatives: duplicate and case-folded duplicate keys, non-literal keys, absent keys, impure or
 * trapping discarded values and every kind of shadowing keep the get untouched.
 */
// local
/** @caps (!io !fs-ro !try) @returns {boolean} */
function xaoStT15LitgetRej(laws) {
  return xaoStT15Chk("t15-litget-totality-and-shadow-safety", ("(def n1 ((x i64)) -> any (get (map ':a x ':a 2) ':a))\n" + "(def n2 ((x i64)) -> any (get (map '|K| x 'k 2 ':b 3) ':b))\n" + "(def n3 ((x i64) (k sym)) -> any (get (map k x ':b 2) ':b))\n" + "(def n4 ((x i64)) -> any (get (map ':a x) ':zz))\n" + "(def n5 ((x i64)) -> any (get (map ':a (print x) ':b 2) ':b))\n" + "(def n6 ((x any)) -> any (get (map ':a (car x) ':b 2) ':b))\n" + "(def n7 ((x i64) (get any)) -> any (get (map ':a x) ':a))\n" + "(def n8 ((x i64)) -> any (let ((map (lambda (k v) 5))) (get (map ':a x) ':a)))\n" + "(def n9 ((x i64)) -> any (get (map ':a x ':b (sys-time-ns)) ':a))\n" + "(def n10 ((x i64)) -> any (get (map ':a x ':b 2) (quote :a) 7))\n" + "(def n11 ((x i64)) -> any (quote (get (map ':a x) ':a)))\n"), [
    "(get (map ':a x ':a 2) ':a)",
    "(get (map 'k x 'k 2 ':b 3) ':b)",
    "(get (map k x ':b 2) ':b)",
    "(get (map ':a x) ':zz)",
    "(get (map ':a (print x) ':b 2) ':b)",
    "(get (map ':a (car x) ':b 2) ':b)",
    "(def n7 ((x i64) (get any)) -> any (get (map ':a x) ':a))",
    "(let ((map (lambda (k v) 5))) (get (map ':a x) ':a))",
    "(get (map ':a x ':b (sys-time-ns)) ':a)",
    "(get (map ':a x ':b 2) ':a 7)",
    "'(get (map ':a x) ':a)"
  ], null, 0n, laws);
}

/**
 * Wave-T15 literal-get under the certifying paths and against a top-level shadow: the law never fires under the
 * Lean-certificate mode, under `--equiv-orig`, or when a program redefines a builtin it relies on.
 */
// local
/** @caps (!io !fs-ro !try) @returns {boolean} */
function xaoStT15LitgetModes(laws) {
  const src = "(def a1 () -> i64 (get (map ':a 1 ':b 2) ':b))\n";
  return xaoAllPass(
    xaoStT15Check("t15-litget-off-under-lean-cert", src, ["(get (map ':a 1 ':b 2) ':b)"], null, 0n, 0n, laws, true, true),
    xaoStT15Check("t15-litget-off-under-equiv-orig", src, ["(get (map ':a 1 ':b 2) ':b)"], null, 0n, 0n, laws, null, null),
    xaoStT15Chk("t15-litget-off-when-top-level-shadowed", ("(def make-map () 7)\n" + src), ["(get (map ':a 1 ':b 2) ':b)"], null, 0n, laws),
    xaoStReport(
      "t15-equiv-orig-flag-parsed",
      (() => {
        const r = xaoParseArgsLoop(["--file", "x.aln", "--equiv-orig"], xaoDefaultOpts());
        return (al_truthy(head(r)) ? al_eq((tail(r).get("equiv-orig") ?? null), true) : null);
      })(),
      "--equiv-orig is a boolean alien-opt flag"
    ),
    xaoStReport(
      "t15-litget-flag-reserved",
      (
        (head(xaoParseLawForms([[sym("law"), xaoT15LitgetFlag(), [sym("x")], [sym("fx+"), sym("x"), 0n], sym("x")]])) === null)
          ? (
            al_truthy(xaoT15LitgetOnP(null, mapPut(new Map(), xaoT15LitgetFlag(), true)))
              ? (
                al_bool((xaoT15LitgetOnP(true, mapPut(new Map(), xaoT15LitgetFlag(), true)) === null)) &&
                al_bool((xaoT15LitgetOnP(null, new Map()) === null))
              )
              : null
          )
          : null
      ),
      "the enabling sentinel cannot be forged by a custom law and is ignored under the Lean mode"
    )
  );
}

/** Wave-T15 literal-get verifier: it accepts the rewrites the law makes and rejects forged ones. */
// local
/** @caps !io @returns {boolean} */
function xaoStT15LitgetVerifier() {
  const sh = mapPut(new Map(), sym("x"), true);
  const iv = mapPut(new Map(), sym("x"), sym("fix"));
  return xaoStReport(
    "t15-litget-verifier",
    (
      al_truthy(xaoLitgetVerify(
        [
          sym("get"),
          [sym("map"), [sym("quote"), sym(":a")], 1n, [sym("quote"), sym(":b")], 2n],
          [sym("quote"), sym(":b")]
        ],
        2n,
        new Map(),
        new Map(),
        null
      ))
        ? (
          al_truthy(xaoLitgetVerify(
            [
              sym("f"),
              [sym("get"), [sym("map"), [sym("quote"), sym(":a")], sym("x")], [sym("quote"), sym(":a")]]
            ],
            [sym("f"), sym("x")],
            sh,
            iv,
            null
          ))
            ? (
              al_bool((xaoLitgetVerify(
                [
                  sym("get"),
                  [sym("map"), [sym("quote"), sym(":a")], 1n, [sym("quote"), sym(":b")], 2n],
                  [sym("quote"), sym(":b")]
                ],
                1n,
                new Map(),
                new Map(),
                null
              ) === null)) &&
              (
                al_bool((xaoLitgetVerify(
                  [
                    sym("get"),
                    [sym("map"), [sym("quote"), sym(":a")], 1n, [sym("quote"), sym(":a")], 2n],
                    [sym("quote"), sym(":a")]
                  ],
                  1n,
                  new Map(),
                  new Map(),
                  null
                ) === null)) &&
                (
                  al_bool((xaoLitgetVerify(
                    [
                      sym("get"),
                      [sym("map"), [sym("quote"), sym(":a")], 1n, [sym("quote"), sym(":b")], [sym("car"), sym("y")]],
                      [sym("quote"), sym(":a")]
                    ],
                    1n,
                    new Map(),
                    new Map(),
                    null
                  ) === null)) &&
                  (
                    al_bool((xaoLitgetVerify(
                      [sym("quote"), [sym("get"), [sym("map"), [sym("quote"), sym(":a")], 1n], [sym("quote"), sym(":a")]]],
                      [sym("quote"), 1n],
                      new Map(),
                      new Map(),
                      null
                    ) === null)) &&
                    (
                      al_bool((xaoLitgetVerify(
                        [
                          sym("let"),
                          [[sym("get"), sym("car")]],
                          [sym("get"), [sym("map"), [sym("quote"), sym(":a")], 1n], [sym("quote"), sym(":a")]]
                        ],
                        [sym("let"), [[sym("get"), sym("car")]], 1n],
                        new Map(),
                        new Map(),
                        null
                      ) === null)) &&
                      al_bool((xaoLitgetVerify([sym("g"), 1n, 2n], [sym("g"), 1n], new Map(), new Map(), null) === null))
                    )
                  )
                )
              )
            )
            : null
        )
        : null
    ),
    "independent re-check of every literal-get rewrite"
  );
}

/**
 * Adversarial-review regressions (T15-VLO red team): binder scoping of the literal-get law (a rebound i64 name, a
 * `bind` producer, lambda type annotations), a module-qualified `:where` header shadowing builtins, and taint through
 * nested associated types, module-scoped record aliases and generic structs holding records.
 */
// local
/** @caps (!io !fs-ro !try) @returns {boolean} */
function xaoStT15Review(laws) {
  return xaoAllPass(
    xaoStT15Chk("t15-review-litget-binder-scope", ("(def boom ((x i64)) -> i64 (let ((x \"nf\")) (get (map ':a (fx+ x 1) ':b 42) ':b)))\n" + "(def f () (bind (a b) (values (get (map ':k a ':m 1) ':m) 2) (+ a b)))\n" + "(def g () (lambda ((x i64)) (get (map ':a i64 ':b 2) ':b)))\n" + xaoStT15Sib()), [
      "(get (map ':a (fx+ x 1) ':b 42) ':b)",
      "(values (get (map ':k a ':m 1) ':m) 2)",
      "(get (map ':a i64 ':b 2) ':b)",
      "(def sib ((x i64)) -> i64 7)"
    ], null, 1n, laws),
    xaoStT15Chk("t15-review-qualified-where-shadow", ("(module M (export Seq seq-len) (trait (Seq c) (seq-len ((xs c)) -> i64)) (impl (Seq str) (def seq-len ((xs str)) -> i64 (len xs))))\n" + "(def (get c :where (M/Seq c)) ((m any) (k any)) -> i64 99)\n(def (fx+ c :where (M/Seq c)) ((a i64) (b i64)) -> i64 777)\n" + "(def f () -> i64 (get (map ':a 1 ':b 2) ':b))\n(def g () -> i64 (fx+ 1 2))\n"), ["(def f nil -> i64 (get (map ':a 1 ':b 2) ':b))", "(def g nil -> i64 (fx+ 1 2))"], null, 0n, laws),
    xaoStT15Check("t15-review-taint-nested-assoc-scoped-alias-generic-struct", ("(trait (Seq c) (:type Elem) (seq-head ((xs c)) -> (? Elem)))\n" + "(impl (Seq str) (:type Elem num) (def seq-head ((xs str)) -> (? num) 1.5))\n" + "(def (f c :where (Seq c)) ((xs c) (d (? (Elem c)))) -> any (- (+ d 1) 1))\n" + "(def (g c :where (Seq c)) ((xs c)) -> any (- (+ (seq-head xs) 1) 1))\n" + "(module M (export Cfg) (type Inner num) (type Cfg (record (:n Inner))))\n(type Outer (record (:c M/Cfg)))\n" + "(def h ((o Outer)) -> any (- (+ (get (get o ':c) ':n) 1) 1))\n" + "(struct (Box a) (r (record (:v a))))\n(def k ((b (Box num))) -> any (- (+ (get (box-r b) ':v) 1) 1))\n" + "(def u2 (x) (- (+ x 1) 1))\n"), [
      "(def (f c :where (seq c)) ((xs c) (d (? (elem c)))) -> any (- (+ d 1) 1))",
      "(def (g c :where (seq c)) ((xs c)) -> any (- (+ (seq-head xs) 1) 1))",
      "(def h ((o outer)) -> any (- (+ (get (get o ':c) ':n) 1) 1))",
      "(def k ((b (box num))) -> any (- (+ (get (box-r b) ':v) 1) 1))",
      "(def u2 (x) x)"
    ], null, 1n, 0n, xaoStT15Claws(laws), null, true)
  );
}

/** Wave-T15 gate for alien-opt: acceptance, rejection, taint safety and literal-get totality/mode safety. */
/** @caps (!io !fs-ro !try) @returns {boolean} */
function xaoStTestT15(laws) {
  return xaoAllPass(
    xaoStT15TraitsOk(laws),
    xaoStT15TraitsRej(laws),
    xaoStT15RecGrammar(),
    xaoStT15Records(laws),
    xaoStT15Taint(laws),
    xaoStT15TaintKinds(),
    xaoStT15LitgetOk(laws),
    xaoStT15LitgetRej(laws),
    xaoStT15LitgetModes(laws),
    xaoStT15LitgetVerifier(),
    xaoStT15Review(laws)
  );
}

