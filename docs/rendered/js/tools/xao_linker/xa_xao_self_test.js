// [Alien pure view (js) | 51 fns, 0 structs | 14 effectful]
// effects: sys-exec=6
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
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
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Self-test helper appending an x86-64 RIP-relative instruction prefix, 4-byte placeholder, and TEXT_REL32 record. */
/** @param {XalStrlist} codeRev @param {readonly XalIntstrpair[]} relsRev @param {bigint} curLen @param {string} pfxBytes @param {string} sym_2 */
function xalEmitRip(codeRev, relsRev, curLen, pfxBytes, sym_2) {
  const plen = al_len(pfxBytes);
  const relOff = al_wrap((curLen + plen));
  const nc = cons(bytesU32(0n), cons(pfxBytes, codeRev));
  const nr = cons(cons(relOff, sym_2), relsRev);
  return [nc, nr, al_wrap((relOff + 4n))];
}

/** Self-test helper appending literal machine code bytes to the synthetic object code buffer. */
/** @param {XalStrlist} codeRev @param {bigint} curLen @param {string} b */
function xalEmitRaw(codeRev, curLen, b) {
  return [cons(b, codeRev), al_wrap((curLen + al_len(b)))];
}

/** Construct a synthetic x86-64 XaoObject verifying global bounds, exports table, and cross-object relocations (returns exit code 42). */
/** @returns {readonly unknown[]} */
function xalSelfTestBuildObj2() {
  return xalBinds(
    ((c1(r1, l1))(xalEmitRip(null, null, 0n, xalBytesOf([72n, 141n, 5n]), "xg_const_val")))(
      c2(l2)(xalEmitRaw(c1, l1, xalBytesOf([72n, 199n, 0n, 10n, 0n, 0n, 0n]))),
      (c3(r3, l3))(xalEmitRip(c2, r1, l2, xalBytesOf([72n, 141n, 5n]), "xm_mut_accum")),
      c4(l4)(xalEmitRaw(c3, l3, xalBytesOf([72n, 199n, 0n, 2n, 0n, 0n, 0n, 195n])))
    ),
    (() => {
      const pad = xalAlignPad(l4, 16n);
      const c5 = ((pad > 0n) ? cons(xalNops(pad), c4) : c4);
      const fnOff = al_wrap((l4 + pad));
      return xalBinds(
        ((c6(r6, l6))(xalEmitRip(c5, r3, fnOff, xalBytesOf([72n, 141n, 53n]), "obj2_glob_bounds")))(
          c7(l7)(xalEmitRaw(c6, l6, xalBytesOf([72n, 139n, 6n, 72n, 59n, 70n, 8n, 116n, 6n, 184n, 91n, 0n, 0n, 0n, 195n]))),
          (c8(r8, l8))(xalEmitRip(c7, r6, l7, xalBytesOf([72n, 141n, 21n]), "xg_const_val")),
          c9(l9)(
            xalEmitRaw(c8, l8, xalBytesOf(
              [
                72n,
                59n,
                86n,
                8n,
                115n,
                6n,
                184n,
                92n,
                0n,
                0n,
                0n,
                195n,
                72n,
                59n,
                86n,
                16n,
                114n,
                6n,
                184n,
                92n,
                0n,
                0n,
                0n,
                195n
              ]
            ))
          ),
          c10(l10)(xalEmitRaw(c9, l9, xalBytesOf([72n, 139n, 70n, 16n, 72n, 59n, 70n, 24n, 116n, 6n, 184n, 93n, 0n, 0n, 0n, 195n]))),
          (c11(r11, l11))(xalEmitRip(c10, r8, l10, xalBytesOf([72n, 141n, 13n]), "xm_mut_accum")),
          c12(l12)(
            xalEmitRaw(c11, l11, xalBytesOf(
              [
                72n,
                59n,
                78n,
                24n,
                115n,
                6n,
                184n,
                94n,
                0n,
                0n,
                0n,
                195n,
                72n,
                59n,
                78n,
                32n,
                114n,
                6n,
                184n,
                94n,
                0n,
                0n,
                0n,
                195n
              ]
            ))
          ),
          c13(l13)(xalEmitRaw(c12, l12, xalBytesOf([72n, 139n, 70n, 32n, 72n, 59n, 70n, 40n, 116n, 6n, 184n, 95n, 0n, 0n, 0n, 195n]))),
          (c14(r14, l14))(xalEmitRip(c13, r11, l13, xalBytesOf([76n, 139n, 5n]), "obj2_exports_ref")),
          c15(l15)(xalEmitRaw(c14, l14, xalBytesOf([77n, 139n, 0n]))),
          (c16(r16, l16))(xalEmitRip(c15, r14, l15, xalBytesOf([76n, 141n, 13n]), "obj2_name_cstr")),
          c17(l17)(xalEmitRaw(c16, l16, xalBytesOf([77n, 57n, 200n, 116n, 6n, 184n, 99n, 0n, 0n, 0n, 195n, 72n, 139n, 2n, 72n, 3n, 1n]))),
          (c18(r18, l18))(xalEmitRip(c17, r16, l17, xalBytesOf([76n, 139n, 5n]), "rt_ptr_to_obj2")),
          c19(_l19)(xalEmitRaw(c18, l18, xalBytesOf([73n, 3n, 0n, 195n])))
        ),
        (() => {
          const cdata = bytesConcat([bytesU64(30n), bytesU64(0n), "mock-fn", bytesByte(0n), bytesU64(0n), xalZeros(48n)]);
          return xalBuildObj(
            "o_mock2_",
            "init_obj2",
            null,
            bytesConcat(reverse(c19)),
            [cons("init_obj2", 0n), cons("obj2_get_exit_code", fnOff)],
            reverse(r18),
            bytesU64(0n),
            [cons("xg_const_val", 0n)],
            bytesU64(0n),
            [cons("xm_mut_accum", 0n)],
            cdata,
            [
              cons("obj2_cval", 0n),
              cons("obj2_clo_ptr", 8n),
              cons("obj2_name_cstr", 16n),
              cons("obj2_exports_ref", 24n),
              cons("obj2_glob_bounds", 32n)
            ],
            [
              cons(8n, "obj2_get_exit_code"),
              cons(24n, "xa_exports_table"),
              cons(32n, "xa_user_globals_start"),
              cons(40n, "xa_const_globals_start"),
              cons(48n, "xa_const_globals_end"),
              cons(56n, "xa_mut_globals_start"),
              cons(64n, "xa_mut_globals_end"),
              cons(72n, "xa_user_globals_end")
            ],
            [["mock-fn", "obj2_clo_ptr", "obj2_name_cstr", 0n]]
          );
        })()
      );
    })()
  );
}

/** Check lexical scanning, extern serialization and splice reference tracking. */
// local
/** @returns {(string | null)} */
function xalStSigsReader() {
  const sample = bytesConcat(
    [
      "; comment (def fake (x) x)\n",
      "(def g-str () \"(def in-str (a) a)\")\n",
      "'(def quoted-fn (q) q)\n",
      "'\"str-clears-quote\" (def after-str (s) s)\n",
      "(defun add-two ; inline comment\n",
      "  (a b) (+ a b *ext-g* (ext-fn a)))\n",
      "(def- helper () nil)\n",
      "(def zero-nil nil 7)\n"
    ]
  );
  const sig = xalScanSigs(sample);
  const df = al_at(sig, 0n);
  const ldf = al_at(sig, 1n);
  const refs = al_at(sig, 3n);
  const extE0 = cons("ext-fn", 1n);
  const extE1 = cons("mut", cons(1n, 1n));
  const extE2 = cons("log1", cons(1n, cons(0n, 1n)));
  const extE3 = cons("um", cons(2n, cons(1n, 257n)));
  const extStr = xalFormatExterns([extE0, extE1, extE2, extE3]);
  if ((!((al_len(df) === 4n) &&
    ((df.get("g-str") ?? null) === 0n) &&
    ((df.get("after-str") ?? null) === 1n) &&
    ((df.get("add-two") ?? null) === 2n) &&
    ((df.get("zero-nil") ?? null) === 0n)))) {
    return "Self-test failed: bad defuns map";
  } else if ((!((al_len(ldf) === 1n) && ((ldf.get("helper") ?? null) === 0n)))) {
    return "Self-test failed: bad local-defuns map";
  } else if ((!(refs.has("*ext-g*") && refs.has("ext-fn")))) {
    return "Self-test failed: missing referenced_syms";
  } else if ((refs.has("fake") || refs.has("in-str"))) {
    return "Self-test failed: comment or string leaked into referenced_syms";
  } else if (df.has("quoted-fn")) {
    return "Self-test failed: quoted-fn wrongly recorded as defun";
  } else if ((!(al_equal(extStr, "((\"ext-fn\" . 1) (\"mut\" 1 . 1) (\"log1\" 1 0 . 1) (\"um\" 2 1 . 257))\n")))) {
    return ("Self-test failed: bad format-externs: " + extStr);
  } else if (al_truthy((() => {
    const evilNm = "z . 0)) ((xif-sig \"id-vec\" 1 (def id-vec (v) -> !vec nil))) ;";
    const evilExt = xalFormatExterns([cons(evilNm, 0n)]);
    const parsedE = parseLisp(evilExt);
    return al_bool((!(pairp(parsedE) &&
      (tail(parsedE) === null) &&
      pairp(head(parsedE)) &&
      (tail(head(parsedE)) === null) &&
      al_equal(head(head(head(parsedE))), evilNm) &&
      (tail(head(head(parsedE))) === 0n))));
  })())) {
    return "Self-test failed: xal-format-externs did not neutralize symbol injection";
  } else if ((!((al_at(xalScanSigs("(def f (xs) `(1 ,@xs))\n"), 3n)).has("xa-std-proper-list-p")))) {
    return "Self-test failed: ,@ splice scanner missed xa-std-proper-list-p ref";
  } else if ((!(al_truthy(xalIsIntSlice("99999999999999999999", 0n, 20n))))) {
    return "Self-test failed: BigInt token should scan as integer";
  } else {
    return null;
  }
}

/** Check module export visibility, imports and CLI numeric bounds. */
// local
/** @returns {(string | null)} */
function xalStSigsModule() {
  const modSample = bytesConcat(
    [
      "(import base)\n",
      "(module util.math (export add typed)\n",
      "  (import helper :as h)\n",
      "  (def- priv (x) x)\n",
      "  (def unexp () 1)\n",
      "  (def add (a b) (+ a b))\n",
      "  (def typed ((x i64) (y (vec i64))) -> i64 (+ x 1)))\n"
    ]
  );
  const msig = xalScanSigs(modSample);
  const mdf = al_at(msig, 0n);
  const mldf = al_at(msig, 1n);
  const mimps = al_at(msig, 4n);
  if ((!((al_len(mdf) === 2n) &&
    ((mdf.get("util.math/add") ?? null) === 2n) &&
    ((mdf.get("util.math/typed") ?? null) === 2n)))) {
    return "Self-test failed: bad module exported defuns map";
  } else if ((!((al_len(mldf) === 2n) &&
    ((mldf.get("util.math/priv") ?? null) === 1n) &&
    ((mldf.get("util.math/unexp") ?? null) === 0n)))) {
    return "Self-test failed: bad module local-defuns map";
  } else if ((!(mimps.has("base") && mimps.has("helper")))) {
    return "Self-test failed: missing module imports";
  } else if (al_truthy((() => {
    const [_ov, okOv] = xalParseIntSlice("99999999999999999999", 0n, 20n);
    return okOv;
  })())) {
    return "Self-test failed: integer overflow was not rejected";
  } else if ((xalErrOf(xalParseCli(["--workers", "65"], xalDefaultCliOpts())) === null)) {
    return "Self-test failed: --workers 65 was not rejected";
  } else if ((xalErrOf(xalParseCli(["--bss-size", "268435457"], xalDefaultCliOpts())) === null)) {
    return "Self-test failed: --bss-size > 256MiB was not rejected";
  } else {
    return null;
  }
}

/** Check that private sibling-module definitions do not hide cross-module externs. */
// local
/** @returns {(string | null)} */
function xalStSigsPrivacy() {
  const sumMm = xalScanSummary(
    "(module m (def helper () 99))\n(module n (export g) (def g () (helper)))\n",
    72n,
    1n,
    "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
  );
  const sumMmLoc = xalScanSummary(
    "(module m (def helper () 99) (def f () (helper)))\n",
    50n,
    1n,
    "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb"
  );
  const hlpTok = (bytesU32(6n) + "helper");
  if (((stringFind(al_at(sumMm, 5n), hlpTok, 0n) < 0n) ||
    (stringFind(al_at(sumMmLoc, 5n), hlpTok, 0n) >= 0n) ||
    (stringFind(al_at(sumMmLoc, 10n), hlpTok, 0n) < 0n))) {
    return "Self-test failed: cross-module top-level extern hidden by sibling module def";
  } else {
    return null;
  }
}

/** Check declaration-key invalidation and XSG8 round-trip of declaration keys and pruned refs. */
// local
/** @returns {(string | null)} */
function xalStSigsCache() {
  const sA1 = al_at(xalScanSigs("(struct pt (x i64))\n"), 7n);
  const sA2 = al_at(xalScanSigs("(struct pt (x i64) (y i64))\n"), 7n);
  const sB1 = al_at(xalScanSigs("(data box (Box (v i64)))\n"), 7n);
  const sB2 = al_at(xalScanSigs("(data box (Box (v i64)) Empty)\n"), 7n);
  const sC1 = al_at(xalScanSigs("(defmacro m (x) x)\n"), 7n);
  const sC2 = al_at(xalScanSigs("(defmacro m (x) (+ x 1))\n"), 7n);
  const sD1 = al_at(xalScanSigs("(module foo (export a) (import b :only (x) :as c) (def a () 1))\n"), 7n);
  const sD2 = al_at(xalScanSigs("(module foo (export a) (import b :only (x y) :as c) (def a () 1))\n"), 7n);
  const sD3 = al_at(xalScanSigs("(module foo (export a) (import b :only (x) :as d) (def a () 1))\n"), 7n);
  const sD4 = al_at(xalScanSigs("(module foo (export a e) (import b :only (x) :as c) (def a () 1))\n"), 7n);
  const cmap0 = mapPut(new Map(), "u.aln", xalScanSummary(
    "(struct pt (x i64))\n(def f () 1)\n",
    30n,
    7n,
    "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
  ));
  const blob = xalEncSigEntries(["u.aln"], cmap0, [bytesU32(1n), "XSG8"]);
  const cmap1 = xalDecSigEntries(blob, 8n, al_len(blob), 1n, new Map());
  const fTok = (bytesU32(1n) + "f");
  if ((al_equal(sA1, sA2) ||
    al_equal(sB1, sB2) ||
    al_equal(sC1, sC2) ||
    al_equal(sD1, sD2) ||
    al_equal(sD1, sD3) ||
    al_equal(sD1, sD4) ||
    (!(al_equal(al_at((cmap1.get("u.aln") ?? null), 7n), sA1))) ||
    (stringFind(al_at((cmap1.get("u.aln") ?? null), 10n), fTok, 0n) < 0n))) {
    return "Self-test failed: XSG8 decl signature or pruned-refs round-trip mismatch";
  } else {
    return null;
  }
}

/** Check extraction, visibility and serialization of unique parameter masks. */
// local
/** @returns {(string | null)} */
function xalStSigsUnique() {
  const sumU = xalScanSummary(
    "(def mut ((v !vec)) -> !vec v)\n",
    31n,
    1n,
    "1111111111111111111111111111111111111111111111111111111111111111"
  );
  const sumS = xalScanSummary(
    "(def mut ((v vec)) -> vec v)\n",
    30n,
    1n,
    "2222222222222222222222222222222222222222222222222222222222222222"
  );
  const umapU = xalUnpackU64Map(al_at(sumU, 8n));
  const umapS = xalUnpackU64Map(al_at(sumS, 8n));
  const extU = xalFormatExterns([cons("mut", xalExtSigVal("mut", 1n, umapU, new Map()))]);
  const extS = xalFormatExterns([cons("mut", xalExtSigVal("mut", 1n, umapS, new Map()))]);
  const sumM = xalScanSummary(
    "(def mfn ((a i64) (b !i64-vec) (c (vec i64)) (d !map (> (len d) 0))) -> i64 0)\n",
    79n,
    1n,
    "3333333333333333333333333333333333333333333333333333333333333333"
  );
  const umapM = xalUnpackU64Map(al_at(sumM, 8n));
  const sumMod = xalScanSummary(
    "(module um (export mu) (def mu ((v !vec)) -> !vec v) (def hu ((v !vec)) v))\n",
    73n,
    1n,
    "4444444444444444444444444444444444444444444444444444444444444444"
  );
  const umapMod = xalUnpackU64Map(al_at(sumMod, 8n));
  if (((!(al_equal((umapU.get("mut") ?? null), 1n))) ||
    umapS.has("mut") ||
    al_equal(al_at(sumU, 7n), al_at(sumS, 7n)) ||
    (!(al_equal((umapM.get("mfn") ?? null), 10n))) ||
    (!(al_equal((umapMod.get("um/mu") ?? null), 1n))) ||
    umapMod.has("um/hu"))) {
    return "Self-test failed: !unique umask extraction or hash invalidation";
  } else if (((!(al_equal(extU, "((\"mut\" 1 . 1))\n"))) || (!(al_equal(extS, "((\"mut\" . 1))\n"))))) {
    return ("Self-test failed: !unique externs formatting: " + extU + " / " + extS);
  } else {
    return null;
  }
}

/** Check effect masks, foreign declarations and XSG8 capability round-trip. */
// local
/** @returns {(string | null)} */
function xalStSigsEffects() {
  const sumC0 = xalScanSummary(
    "(def cfn (x) x)\n",
    15n,
    1n,
    "5555555555555555555555555555555555555555555555555555555555555555"
  );
  const sumC1 = xalScanSummary(
    "(def cfn (x) !io (print x))\n",
    27n,
    1n,
    "6666666666666666666666666666666666666666666666666666666666666666"
  );
  const sumC2 = xalScanSummary(
    "(def cret ((x i64)) -> (vec i64) (!fs-ro !dyn) x)\n",
    50n,
    1n,
    "7777777777777777777777777777777777777777777777777777777777777777"
  );
  const sumC3 = xalScanSummary(
    "(def cnil nil -> (i64 (> result 0)) (!io !try) 1)\n",
    49n,
    1n,
    "8888888888888888888888888888888888888888888888888888888888888888"
  );
  const sumCm = xalScanSummary(
    "(module cm (export cpub) (def cpub () !exec 1) (def chid () !net 2))\n",
    73n,
    1n,
    "9999999999999999999999999999999999999999999999999999999999999999"
  );
  const sumFfi1 = xalScanSummary(
    "(def f1 (p) !ffi (ffi-ptr-add p 8))\n",
    36n,
    1n,
    "c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1"
  );
  const sumFfi2 = xalScanSummary(
    "(def f2 (p) (!ffi !ffi) (ffi-read-i64 p 0))\n",
    44n,
    1n,
    "c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2"
  );
  const sumFfi3 = xalScanSummary(
    "(def f3 (p) (!io !ffi) (ffi-write-i64 p 0 1))\n",
    46n,
    1n,
    "c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3"
  );
  const sumExt1 = xalScanSummary(
    "(extern-c c-hypot \"hypot\" ((x f64) (y f64)) -> f64)\n",
    52n,
    1n,
    "c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4"
  );
  const sumExt2 = xalScanSummary(
    "(extern-c c-hypot \"hypot\" ((x f64) (y f64)) -> i64)\n",
    52n,
    1n,
    "c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5"
  );
  const cpmC0 = xalUnpackU64Map(al_at(sumC0, 9n));
  const cpmC1 = xalUnpackU64Map(al_at(sumC1, 9n));
  const cpmC2 = xalUnpackU64Map(al_at(sumC2, 9n));
  const cpmC3 = xalUnpackU64Map(al_at(sumC3, 9n));
  const cpmCm = xalUnpackU64Map(al_at(sumCm, 9n));
  const cpmF1 = xalUnpackU64Map(al_at(sumFfi1, 9n));
  const cpmF2 = xalUnpackU64Map(al_at(sumFfi2, 9n));
  const cpmF3 = xalUnpackU64Map(al_at(sumFfi3, 9n));
  const ccache0 = mapPut(new Map(), "c.aln", sumC1);
  const cblob = xalEncSigEntries(["c.aln"], ccache0, [bytesU32(1n), "XSG8"]);
  const ccache1 = xalDecSigEntries(cblob, 8n, al_len(cblob), 1n, new Map());
  if ((cpmC0.has("cfn") ||
    (!(al_equal((cpmC1.get("cfn") ?? null), 1n))) ||
    al_equal(al_at(sumC0, 7n), al_at(sumC1, 7n)) ||
    (!(al_equal((cpmC2.get("cret") ?? null), 258n))) ||
    (!(al_equal((cpmC3.get("cnil") ?? null), 129n))) ||
    (!(al_equal((cpmCm.get("cm/cpub") ?? null), 16n))) ||
    cpmCm.has("cm/chid") ||
    (!(al_equal(al_at((ccache1.get("c.aln") ?? null), 9n), al_at(sumC1, 9n)))) ||
    (!(al_equal((cpmF1.get("f1") ?? null), 512n))) ||
    (!(al_equal((cpmF2.get("f2") ?? null), 512n))) ||
    (!(al_equal((cpmF3.get("f3") ?? null), 513n))) ||
    al_equal(al_at(sumExt1, 7n), al_at(sumExt2, 7n)) ||
    (!al_truthy(xalCchkMaskValidP(512n))) ||
    (!al_truthy(xalCchkMaskValidP(1023n))) ||
    al_truthy(xalCchkMaskValidP(1024n)) ||
    (!al_truthy(xalCchkMaskValidP(66048n))) ||
    (!al_truthy(xalCchkMaskValidP(66559n))) ||
    al_truthy(xalCchkMaskValidP(66560n)) ||
    (!(al_truthy(xalUnitMayHaveIfaceP("(extern-c c-h \"hypot\" ((x f64)) -> f64)\n")))) ||
    (!(al_truthy(xalUnitMayHaveIfaceP("(export-c \"my_fn\" my-fn ((x i64)) -> i64)\n")))))) {
    return "Self-test failed: effect cap cmask scan, !ffi bit 9, hash invalidation, or XSG8 cap round-trip";
  } else {
    return null;
  }
}

/** Run the signature checks in order and report the first failure. */
/** @returns {(string | null)} */
function xalRunSelfTestSigs() {
  return al_or(
    xalStSigsReader(),
    () => al_or(
      xalStSigsModule(),
      () => al_or(
        xalRunSelfTestXif(),
        () => al_or(
          xalRunSelfTestXifClosure(),
          () => al_or(
            xalStSigOverrides(),
            () => al_or(
              xalStSigsPrivacy(),
              () => al_or(
                xalStSigsCache(),
                () => al_or(
                  xalStSigsUnique(),
                  () => al_or(
                    xalStSigsEffects(),
                    () => al_or(
                      xalRunSelfTestT14Tgen(),
                      () => al_or(
                        xalRunSelfTestT15(),
                        () => al_or(xalStRefMarks(), () => al_or(xalRunSelfTestXu(), () => xalRunSelfTestT18()))
                      )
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

/**
 * Wave-T18D: slot 5 of `__xa_type_meta` carries a refined alias's predicate (`(refine (b pred ...) ...)`) or a refined
 * container alias's raw target (`(ctr T)`); the linker accepts exactly those shapes and the legacy `t` marker, and
 * rejects reserved `__xa_` names, bad binders, non-call predicates, improper lists and non-container targets.
 */
// local
/** @returns {(string | null)} */
function xalStRefMarks() {
  const ok = [
    "(__xa_type_meta \"port\" 0 nil i64 (refine (p (and (>= p 1) (<= p 65535)))))",
    "(__xa_type_meta \"privport\" 0 nil port (refine (q (<= q 1023))))",
    "(__xa_type_meta \"ports\" 0 nil (vec i64) (ctr (vec Port)))",
    "(__xa_type_meta \"pm\" 0 nil (map str i64) (ctr (map str Port)))",
    "(__xa_type_meta \"legacy\" 0 nil i64 t)",
    "(__xa_type_meta \"optport\" 0 nil (? i64) (ctr (? Port)))",
    "(__xa_type_meta \"rr\" 0 nil (record (:p i64)) (ctr (record (:p Port) (:q :opt (i64 q (> q 0))))))",
    "(__xa_type_meta \"p4\" 0 nil (vec i64 4) (ctr (vec Port 4)))",
    "(__xa_type_meta \"pos\" 0 nil (vec i64) (ctr (vec (i64 p (> p 0)))))",
    "(__xa_type_meta \"posf\" 0 nil f64 (refine (x (> x 0.0))))"
  ];
  const bad = [
    "(__xa_type_meta \"p\" 0 nil i64 (refine (p (__xa_contract_fail \"x\"))))",
    "(__xa_type_meta \"p\" 0 nil i64 (refine (__xa_re (> __xa_re 0))))",
    "(__xa_type_meta \"p\" 0 nil i64 (refine (:k (> 1 0))))",
    "(__xa_type_meta \"p\" 0 nil i64 (refine (p 5)))",
    "(__xa_type_meta \"p\" 0 nil i64 (refine (p)))",
    "(__xa_type_meta \"p\" 0 nil i64 (refine))",
    "(__xa_type_meta \"p\" 0 nil i64 (refine (p (> p . 0))))",
    "(__xa_type_meta \"p\" 0 nil i64 (ctr (fn (i64) i64)))",
    "(__xa_type_meta \"p\" 0 nil i64 (ctr (vec Port) extra))",
    "(__xa_type_meta \"p\" 0 nil i64 (assume (p (> p 0))))",
    "(__xa_type_meta \"p\" 0 nil i64 nil)",
    "(__xa_type_meta \"p\" 0 nil (vec i64) (ctr (vec (i64 p 123))))",
    "(__xa_type_meta \"p\" 0 nil (vec i64) (ctr (vec (i64 _ (> 1 0)))))",
    "(__xa_type_meta \"p\" 0 nil i64 (refine (_ (> 1 0))))",
    "(__xa_type_meta \"p\" 0 nil i64 (refine (a/b (> a/b 0))))",
    "(__xa_type_meta \"p\" 0 nil (? i64) (ctr (? (__xa_x))))",
    "(__xa_type_meta \"p\" 0 nil i64 (ctr Port))"
  ];
  if ((!al_truthy(xalStAllValidMetaP(ok)))) {
    return "Self-test failed: XIF1 rejected a well-formed refinement mark in __xa_type_meta";
  } else if (al_truthy(xalStAnyValidMetaP(bad))) {
    return "Self-test failed: XIF1 accepted a malformed refinement mark in __xa_type_meta";
  } else {
    return null;
  }
}

/** True when every metadata text of a list passes `xal-xif-valid-meta-p`. */
// local
/** @param {XalStrlist} ms @returns {boolean} */
function xalStAllValidMetaP(ms) {
  if ((ms === null)) {
    return true;
  } else if (al_truthy(xalXifValidMetaP(head(ms)))) {
    return xalStAllValidMetaP(tail(ms));
  } else {
    return null;
  }
}

/** Interface (XIF1) protocol: trigger/meta/sig lines parse, escaped weird names round-trip, bad input is rejected */
function xalRunSelfTestXif() {
  const txt = bytesConcat(
    [
      "XIF1\n",
      "T pt make-pt mod:m a\\sb\n",
      "M (__xa_struct_meta \"pt\" 1 (0) 0 (any) nil)\n",
      "S make-pt 1 (def make-pt ((x any)) -> pt nil)\n",
      "S a\\s\"b 1 (def |a \"b| ((x i64)) -> i64 nil)\n"
    ]
  );
  const [rec, err] = xalXifParse(txt);
  if (al_truthy(err)) {
    return ("Self-test failed: interface parse: " + err);
  } else if ((!(al_equal(al_at(rec, 0n), ["pt", "make-pt", "mod:m", "a b"]) &&
    (xalListLen(al_at(rec, 1n)) === 1n) &&
    al_equal(head(al_at(rec, 1n)), "(__xa_struct_meta \"pt\" 1 (0) 0 (any) nil)") &&
    (xalListLen(al_at(rec, 2n)) === 2n) &&
    al_equal(al_at(head(al_at(rec, 2n)), 0n), "make-pt") &&
    (al_at(head(al_at(rec, 2n)), 1n) === 1n) &&
    al_equal(al_at(head(al_at(rec, 2n)), 2n), "(def make-pt ((x any)) -> pt nil)") &&
    al_equal(al_at(head(tail(al_at(rec, 2n))), 0n), "a \"b") &&
    al_equal(xalXifMetaName("(__xa_struct_meta \"p\\\"t\" 1)"), "p\"t")))) {
    return "Self-test failed: bad interface record";
  } else if (al_truthy((() => {
    const smap = mapPut(new Map(), "a \"b", [0n, 1n, "(def |a \"b| ((x i64)) -> i64 nil)"]);
    const sits = xalXifSigItems(["a \"b"], smap, null);
    const parsedS = parseLisp(head(sits));
    return al_bool((!(pairp(parsedS) && (tail(parsedS) === null) && al_equal(nth(1n, head(parsedS)), "a \"b"))));
  })())) {
    return "Self-test failed: xal-xif-sig-items did not escape quote in name";
  } else if ((!(al_truthy(xalErrOf(xalXifParse("XIF0\n"))) &&
    al_truthy(xalErrOf(xalXifParse("XIF1\nS broken\n"))) &&
    al_truthy(xalErrOf(xalXifParse("XIF1\nS f 1 (def g (x) nil)\n"))) &&
    al_truthy(xalErrOf(xalXifParse("XIF1\nS f 1 (def f (x) nil) (def h () nil)\n"))) &&
    al_truthy(xalErrOf(xalXifParse("XIF1\nM (def bogus () 1)\n"))) &&
    al_truthy(xalErrOf(xalXifParse("XIF1\nT bad\\q\n")))))) {
    return "Self-test failed: malformed interface accepted";
  } else {
    return xalBinds(
      (k1(m1)(xalIfaceHeaderKey("(struct pt (x i64))\n(def f ((a i64)) -> i64 (+ a 1))\n", "fh1")))(
        k2(m2)(xalIfaceHeaderKey("; comment\n(struct pt (x i64))\n(def f ((a i64)) -> i64 (+ a 999))\n", "fh2")),
        k3(m3)(xalIfaceHeaderKey("(struct pt (x i64))\n(def f ((a i64)) -> f64 (+ a 1))\n", "fh3")),
        k4(m4)(xalIfaceHeaderKey("(def plain (x) (+ x 1))\n", "fh4")),
        k5(m5)(xalIfaceHeaderKey("(defmacro m (x) x)\n(def f ((a i64)) -> i64 a)\n", "fh5")),
        k6(m6)(xalIfaceHeaderKey("(def |f x| ((a i64)) -> i64 a)\n", "fh6"))
      ),
      ((!(al_truthy(m1) && al_truthy(m2) && al_equal(k1, k2) && (!(al_equal(k1, "fh1"))))) ? "Self-test failed: xal-iface-header-key changed on body-only edit" : (((!al_truthy(m3)) || al_equal(k1, k3)) ? "Self-test failed: xal-iface-header-key missed return-type change" : (al_truthy(m4) ? "Self-test failed: xal-iface-header-key false positive on untyped file" : ((!(al_truthy(m5) && al_equal(k5, "fh5"))) ? "Self-test failed: xal-iface-header-key did not fail closed on defmacro" : ((!(al_truthy(m6) && al_equal(k6, "fh6"))) ? "Self-test failed: xal-iface-header-key did not fail closed on |...|" : xalRunSelfTestT7Types())))))
    );
  }
}

/**
 * Wave-T15 Feature B: signature stubs carrying record types must follow the record grammar (keyword keys, one type
 * or `:opt` plus one type per field, no duplicate keys, `&open [r]` last, nested records too), and the
 * `(__xa_xif_feat "t15")` marker validates and is never treated as a duplicate across units.
 */
function xalRunSelfTestT15Records() {
  if ((!(al_truthy(xalXifValidStubP(
    "f",
    "(def f ((c (record (:host str) (:t :opt i64) &open))) -> (record (:x result)) nil)"
  ))))) {
    return "Self-test failed: xal-xif-valid-stub-p rejected a well-formed record stub";
  } else if ((!(al_truthy(xalXifValidStubP("g", "(def (g r) ((c (!record (:a (record (:b i64))) &open r))) -> i64 nil)"))))) {
    return "Self-test failed: xal-xif-valid-stub-p rejected a row-polymorphic nested record stub";
  } else if ((!(al_truthy(xalXifValidStubP("f", "(def f ((record i64)) -> i64 nil)")) &&
    al_truthy(xalXifValidStubP("g", "(def g (record x) -> i64 nil)"))))) {
    return "Self-test failed: xal-xif-valid-stub-p read a parameter named record as a record type";
  } else if (al_truthy(xalXifValidStubP("f", "(def f ((c (record (:a i64) &open t))) -> i64 nil)"))) {
    return "Self-test failed: xal-xif-valid-stub-p accepted t as a row variable";
  } else if (al_truthy(xalXifValidStubP("f", "(def f ((c (record (:k)))) -> i64 nil)"))) {
    return "Self-test failed: xal-xif-valid-stub-p accepted the malformed record field (:k)";
  } else if (al_truthy(xalXifValidStubP("f", "(def f ((c (record (:k i64) (:k str)))) -> i64 nil)"))) {
    return "Self-test failed: xal-xif-valid-stub-p accepted a duplicate record key";
  } else if (al_truthy(xalXifValidStubP("f", "(def f ((c (record &open (:k i64)))) -> i64 nil)"))) {
    return "Self-test failed: xal-xif-valid-stub-p accepted a misplaced &open";
  } else if (al_truthy(xalXifValidStubP("f", "(def f ((c (record (k i64)))) -> i64 nil)"))) {
    return "Self-test failed: xal-xif-valid-stub-p accepted a non-keyword record key";
  } else if (al_truthy(xalXifValidStubP("f", "(def f ((c (list (record (:a (record (:b :maybe i64))))))) -> i64 nil)"))) {
    return "Self-test failed: xal-xif-valid-stub-p accepted a malformed nested record";
  } else if ((!(al_truthy(xalXifValidMetaP("(__xa_xif_feat \"t15\")"))))) {
    return "Self-test failed: xal-xif-valid-meta-p rejected the t15 feature marker";
  } else if ((!(al_truthy(xalXifValidMetaP("(__xa_xif_feat \"t18\")"))))) {
    return "Self-test failed: xal-xif-valid-meta-p rejected the t18 feature marker";
  } else if (al_truthy(xalXifValidMetaP("(__xa_xif_feat \"t99\")"))) {
    return "Self-test failed: xal-xif-valid-meta-p accepted an unknown feature marker";
  } else if ((!(xalXifMetaDupKey("(__xa_xif_feat \"t15\")") === null))) {
    return "Self-test failed: the t15 feature marker got a duplicate-detection key";
  } else {
    return null;
  }
}

/** Verify XIF1 stub validation, header-key invalidation, and XSG8 sig scanning for T7 effect-poly defs and new types. */
function xalRunSelfTestT7Types() {
  const stubOpt = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e nil)";
  const stubT7 = "(def (t7-fn !e) ((x (? i64)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) (!io !e) nil)";
  const stubBadHdr = "(def (bad-fn 123) ((x i64)) -> i64 nil)";
  const srcEff1 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e (match o ((Some x) (Some (f x))) (None None)))\n";
  const srcEff2 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e (match o ((Some x) (Some (f x))) (None (None))))\n";
  const srcEff3 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) (!io !e) (match o ((Some x) (Some (f x))) (None None)))\n";
  const srcEff4 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b (!io !e)))) -> (Option b) !e (match o ((Some x) (Some (f x))) (None None)))\n";
  const srcCap1 = "(def log-x ((x i64)) -> i64 !io x)\n";
  const srcCap2 = "(def log-x ((x i64)) -> i64 !net x)\n";
  const srcT7a = "(def f ((x (? i64)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) (if (null x) nil (vec (force fut) \"ok\")))\n";
  const srcT7b = "(def f ((x (? i64)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) nil)\n";
  const srcT7c = "(def f ((x (? str)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) nil)\n";
  const srcType1 = "(type OptInt (? i64))\n";
  const srcType2 = "(type OptInt (? str))\n";
  const sigEff = xalScanSigs(srcEff1);
  const sigIoe = xalScanSigs(srcEff3);
  const sigRev = xalScanSigs("(def (rev-cap !e) ((f (fn () i64 (!e !net)))) -> i64 (!e !net) (f))\n");
  const sigMod = xalScanSigs("(module em (export om) (def (om a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) (!io !e) o))\n");
  const dhT1 = al_at(xalScanSigs(srcType1), 7n);
  const dhT2 = al_at(xalScanSigs(srcType2), 7n);
  if ((!(al_truthy(xalXifValidStubP("option-map", stubOpt))))) {
    return "Self-test failed: xal-xif-valid-stub-p rejected effect-poly option-map stub";
  } else if ((!(al_truthy(xalXifValidStubP("t7-fn", stubT7))))) {
    return "Self-test failed: xal-xif-valid-stub-p rejected T7 (?/tuple/future/!e) stub";
  } else if (al_truthy(xalXifValidStubP("bad-fn", stubBadHdr))) {
    return "Self-test failed: xal-xif-valid-stub-p accepted non-symbol generic header";
  } else if (al_truthy(xalXifValidStubP("bad-dot", "(def (bad-dot a) (x) nil . tail)"))) {
    return "Self-test failed: xal-xif-valid-stub-p accepted improper stub list";
  } else if ((!((((al_at(sigEff, 0n)).get("option-map") ?? null) === 2n) &&
    (!((al_at(sigEff, 9n)).has("option-map"))) &&
    (((al_at(sigIoe, 0n)).get("option-map") ?? null) === 2n) &&
    (((al_at(sigIoe, 9n)).get("option-map") ?? null) === 1n) &&
    (((al_at(sigRev, 0n)).get("rev-cap") ?? null) === 1n) &&
    (((al_at(sigRev, 9n)).get("rev-cap") ?? null) === 8n) &&
    (((al_at(sigMod, 0n)).get("em/om") ?? null) === 2n) &&
    (((al_at(sigMod, 9n)).get("em/om") ?? null) === 1n) &&
    (al_len(al_at(xalScanSigs("(def (. a) (x) x)\n(def (g . b) (x) x)\n"), 0n)) === 0n)))) {
    return "Self-test failed: XSG8 scanner missed generic/effect-poly def arity, cap mask, or malformed header rejection";
  } else if (al_equal(dhT1, dhT2)) {
    return "Self-test failed: XSG8 decl hash missed (type ...) alias change";
  } else if ((!(al_truthy(xalUnitMayHaveIfaceP(srcEff1)) &&
    al_truthy(xalUnitMayHaveIfaceP(srcT7a)) &&
    al_truthy(xalUnitMayHaveIfaceP(srcType1)) &&
    al_truthy(xalUnitMayHaveIfaceP("(def f (x) !io (print x))\n")) &&
    al_truthy(xalUnitMayHaveIfaceP("(def f (x) (!io !net) (print x))\n")) &&
    al_truthy(xalUnitMayHaveIfaceP("(def f (x) (|!io|) (print x))\n")) &&
    al_truthy(xalUnitMayHaveIfaceP("(def f (x) (\\!io) (print x))\n")) &&
    al_truthy(xalUnitMayHaveIfaceP("(def f (x) (|!io| !net) (print x))\n")) &&
    (!(al_truthy(xalUnitMayHaveIfaceP("(def plain (x) (+ x 1))\n"))))))) {
    return "Self-test failed: xal-unit-may-have-iface-p regression on T7 forms";
  } else {
    return xalBinds(
      (ke1(me1)(xalIfaceHeaderKey(srcEff1, "e1")))(
        ke2(me2)(xalIfaceHeaderKey(srcEff2, "e2")),
        ke3(me3)(xalIfaceHeaderKey(srcEff3, "e3")),
        ke4(me4)(xalIfaceHeaderKey(srcEff4, "e4")),
        kc1(mc1)(xalIfaceHeaderKey(srcCap1, "c1")),
        kc2(mc2)(xalIfaceHeaderKey(srcCap2, "c2")),
        kt1(mt1)(xalIfaceHeaderKey(srcT7a, "t1")),
        kt2(mt2)(xalIfaceHeaderKey(srcT7b, "t2")),
        kt3(mt3)(xalIfaceHeaderKey(srcT7c, "t3"))
      ),
      ((!(al_truthy(me1) && al_truthy(me2) && al_equal(ke1, ke2) && (!(al_equal(ke1, "e1"))))) ? "Self-test failed: xal-iface-header-key failed on effect-poly body-only edit" : (((!al_truthy(me3)) || al_equal(ke1, ke3)) ? "Self-test failed: xal-iface-header-key missed !e -> (!io !e) cap change" : (((!al_truthy(me4)) || al_equal(ke1, ke4)) ? "Self-test failed: xal-iface-header-key missed fn effect param change" : (((!al_truthy(mc1)) || (!al_truthy(mc2)) || al_equal(kc1, kc2)) ? "Self-test failed: xal-iface-header-key missed !io -> !net cap change" : ((!(al_truthy(mt1) && al_truthy(mt2) && al_equal(kt1, kt2) && (!(al_equal(kt1, "t1"))))) ? "Self-test failed: xal-iface-header-key changed on (?/tuple/future) body-only edit" : (((!al_truthy(mt3)) || al_equal(kt1, kt3)) ? "Self-test failed: xal-iface-header-key missed (? i64) -> (? str) change" : al_or(xalRunSelfTestT15Records(), () => xalRunSelfTestT7MultiUnitEff())))))))
    );
  }
}

/** Verify multi-unit XIF1/XSG8 propagation and !e -> (!io !e) header-key invalidation for effect-polymorphic apply-e. */
function xalRunSelfTestT7MultiUnitEff() {
  const stubAe = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e nil)";
  const stubAeIo = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 (!io !e) nil)";
  const srcU0E = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (f x))\n";
  const srcU0E2 = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (+ (f x) 1))\n";
  const srcU0Ioe = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 (!io !e) (f x))\n";
  const srcU0NoretE = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) !e (f x))\n";
  const srcU0NoretIoe = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) (!io !e) (f x))\n";
  const srcU1 = "(def main () -> i64 !io (apply-e (lambda ((n i64)) -> i64 (+ n 1)) 41))\n";
  const xifU0Txt = ("XIF1\nT apply-e\nS apply-e 2 " + stubAe + "\n");
  const sumU0E = xalScanSummary(
    srcU0E,
    al_len(srcU0E),
    1n,
    "1111111111111111111111111111111111111111111111111111111111111111"
  );
  const sumU0Ioe = xalScanSummary(
    srcU0Ioe,
    al_len(srcU0Ioe),
    2n,
    "2222222222222222222222222222222222222222222222222222222222222222"
  );
  const sumU1 = xalScanSummary(
    srcU1,
    al_len(srcU1),
    1n,
    "3333333333333333333333333333333333333333333333333333333333333333"
  );
  const cmU0E = xalUnpackU64Map(al_at(sumU0E, 9n));
  const cmU0Ioe = xalUnpackU64Map(al_at(sumU0Ioe, 9n));
  const [recU0, perr] = xalXifParse(xifU0Txt);
  if ((al_truthy(perr) ||
    (!(al_truthy(xalXifValidStubP("apply-e", stubAe)))) ||
    (!(al_truthy(xalXifValidStubP("apply-e", stubAeIo)))))) {
    return "Self-test failed: XIF1 rejected apply-e effect-poly stub";
  } else {
    const imap = mapPut(mapPut(new Map(), 0n, recU0), 1n, [null, null, null]);
    const ictx = xalXifContext(imap, 2n, new Map());
    const xifForU1 = xalXifTextFor(1n, al_at(sumU1, 5n), al_at(sumU1, 10n), "", ictx);
    return xalBinds(
      (ka1(ma1)(xalIfaceHeaderKey(srcU0E, "ae1")))(
        ka2(ma2)(xalIfaceHeaderKey(srcU0E2, "ae2")),
        ka3(ma3)(xalIfaceHeaderKey(srcU0Ioe, "ae3")),
        kn1(mn1)(xalIfaceHeaderKey(srcU0NoretE, "an1")),
        kn2(mn2)(xalIfaceHeaderKey(srcU0NoretIoe, "an2"))
      ),
      ((stringFind(xifForU1, ("(xif-sig \"apply-e\" 2 " + stubAe + ")"), 0n) < 0n) ? "Self-test failed: multi-unit XIF1 did not propagate apply-e effect-poly stub to caller unit" : ((cmU0E.has("apply-e") ||
        (!((cmU0Ioe.get("apply-e") ?? null) === 1n)) ||
        al_equal(al_at(sumU0E, 7n), al_at(sumU0Ioe, 7n))) ? "Self-test failed: XSG8 cmask or decl-hash missed apply-e !e -> (!io !e) change" : ((!(al_truthy(ma1) && al_truthy(ma2) && al_equal(ka1, ka2) && (!(al_equal(ka1, "ae1"))))) ? "Self-test failed: xal-iface-header-key changed on apply-e body-only edit" : (((!al_truthy(ma3)) || al_equal(ka1, ka3)) ? "Self-test failed: xal-iface-header-key missed apply-e !e -> (!io !e) invalidation" : (((!al_truthy(mn1)) || (!al_truthy(mn2)) || al_equal(kn1, kn2)) ? "Self-test failed: xal-iface-header-key missed no-ret apply-e !e -> (!io !e) invalidation" : xalRunSelfTestW8Fixes())))))
    );
  }
}

/**
 * Verify W8 linker fixes: string return type + !io cap scanning, sole-body !io/(!io) not misparsed as caps,
 * untyped (values ...) XIF1 trigger, bit-16 clo-ok verification, CAP_CHECKED high-bit rejection at the
 * XAO1, binary cchk, and link-check boundaries, the private-xao-v8 cache key bump, and the tc CLI flags.
 */
function xalRunSelfTestW8Fixes() {
  const sStr = xalScanSigs("(def f () -> \"i64\" !io (print 1))\n");
  const sSb1 = xalScanSigs("(def f (!io) !io)\n");
  const sSb2 = xalScanSigs("(def f () (!io))\n");
  const cmStr = al_at(sStr, 9n);
  const cmSb1 = al_at(sSb1, 9n);
  const cmSb2 = al_at(sSb2, 9n);
  const mvSrc = "(def get-p () (values 1 2))\n";
  const baseOpts = xalDefaultCliOpts();
  const x6After = xalXao6Cmd(["comp", "--call", "xa-compile-xao-air-x64", "--strict-types", "--arg", "u0"]);
  const x6Notc = xalXao6Cmd(["comp", "--call", "xa-compile-xao-a64", "--no-typecheck", "--arg", "u0"]);
  const x6Before = xalXao6Cmd(["comp", "--strict-types", "--call", "xa-compile-xao-air-x64", "--arg", "u0"]);
  const x6ValSkip = xalXao6Cmd(["comp", "--arg", "--call", "xa-compile-xao-air-x64"]);
  const cchkOk = mapPut(new Map(), "noisy", 65537n);
  const cchkHi = mapPut(new Map(), "noisy", 131073n);
  const cchkHiClo = mapPut(new Map(), "noisy", 196609n);
  const cchkMid = mapPut(new Map(), "noisy", 1025n);
  const cchkBare = mapPut(new Map(), "noisy", 65536n);
  const cchkNeg = mapPut(new Map(), "noisy", -1n);
  const cexpIo = mapPut(new Map(), "noisy", cons(1n, 1n));
  const wantBad = "Link error: invalid CAP_CHECKED mask for noisy";
  const binOk = bytesConcat([bytesU32(5n), "noisy", bytesU32(65537n), bytesU32(0n)]);
  const binHi17 = bytesConcat([bytesU32(5n), "noisy", bytesU32(131073n), bytesU32(0n)]);
  const binHi63 = bytesConcat([bytesU32(5n), "noisy", bytesU32(1n), bytesU32(2147483648n)]);
  const binShort = bytesConcat([bytesU32(5n), "noisy", bytesU32(65537n)]);
  const xao1Hi = "XAO1 o_hi_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED noisy 131073\nEND\n";
  const keyV7 = xalHash16Multi(["private-xao-v7", "x86_64-linux", sha256("same")]);
  const keyV8 = xalCompilerCacheKey("x86_64-linux", "same");
  const keyStrict = xalCompilerCacheKeyTc("x86_64-linux", "strict", "same");
  const keyNotc = xalCompilerCacheKeyTc("x86_64-linux", "notc", "same");
  return xalBinds(
    (kmv(mmv)(xalIfaceHeaderKey(mvSrc, "mv1")))(
      op1(e1)(xalParseCli(["--strict-types"], baseOpts)),
      op2(e2)(xalParseCli(["--strict-types", "--no-typecheck"], baseOpts)),
      op3(e3)(xalParseCli(["--no-typecheck"], baseOpts)),
      _op4(e4)(xalParseCli(["--no-typecheck", "--strict-types"], baseOpts)),
      _xo(eXao1Hi)(xalParseXao1(xao1Hi))
    ),
    ((!((cmStr.get("f") ?? null) === 1n)) ? "Self-test failed: XSG8 missed !io after string literal return type" : ((cmSb1.has("f") || cmSb2.has("f")) ? "Self-test failed: XSG8 misparsed sole-body !io or (!io) as capability clause" : (((!al_truthy(xalUnitMayHaveIfaceP(mvSrc))) || (!al_truthy(mmv)) || (!(al_equal(kmv, "mv1")))) ? "Self-test failed: untyped (values ...) must trigger XIF1 extraction" : ((!(xalCheckOneCap(sym("clo"), "noisy", 0n, null, cchkOk, cexpIo, new Map()) === null)) ? "Self-test failed: bit-16 clo-ok flag in obj-cchk must allow verified effect-poly closure pass" : (((!(al_equal(xalCheckOneCap(sym("clo"), "noisy", 0n, null, cchkHi, cexpIo, new Map()), wantBad))) ||
      (!(al_equal(xalCheckOneCap(sym("clo"), "noisy", 0n, null, cchkHiClo, cexpIo, new Map()), wantBad))) ||
      (!(al_equal(xalCheckOneCap(sym("fn"), "noisy", 0n, null, cchkMid, cexpIo, new Map()), wantBad))) ||
      (!(al_equal(xalCheckOneCap(sym("clo"), "noisy", 0n, null, cchkBare, cexpIo, new Map()), wantBad))) ||
      (!(al_equal(xalCheckOneCap(sym("fn"), "noisy", 1n, null, cchkNeg, cexpIo, new Map()), wantBad)))) ? "Self-test failed: xal-check-one-cap did not reject unvalidated CAP_CHECKED bits" : ((eXao1Hi === null) ? "Self-test failed: xal-parse-xao1 did not reject high-bit CAP_CHECKED" : (((!(al_truthy(xalValidateCchkBin(binOk, 0n, al_len(binOk))))) ||
      al_truthy(xalValidateCchkBin(binHi17, 0n, al_len(binHi17))) ||
      al_truthy(xalValidateCchkBin(binHi63, 0n, al_len(binHi63))) ||
      al_truthy(xalValidateCchkBin(binShort, 0n, al_len(binShort)))) ? "Self-test failed: xal-validate-cchk-bin did not reject high-bit, u64-hi, or truncated CAP_CHECKED" : ((al_equal(keyV8, keyV7) ||
      al_equal(keyV8, keyStrict) ||
      al_equal(keyV8, keyNotc) ||
      al_equal(keyStrict, keyNotc)) ? "Self-test failed: private-xao-v8 cache key did not invalidate v7 or isolate tc-mode" : (((!(al_equal(x6After, ["comp", "--call", "xa-compile-xao7-air-x64", "--strict-types", "--arg", "u0"]))) ||
      (!(al_equal(x6Notc, ["comp", "--call", "xa-compile-xao7-a64", "--no-typecheck", "--arg", "u0"]))) ||
      (!(al_equal(x6Before, ["comp", "--strict-types", "--call", "xa-compile-xao7-air-x64", "--arg", "u0"]))) ||
      (!(x6ValSkip === null))) ? "Self-test failed: xal-xao6-cmd did not preserve XAO7 fast path with tc flags" : ((al_truthy(e1) ||
      (!(al_equal(al_at(op1, 9n), "strict"))) ||
      al_truthy(e3) ||
      (!(al_equal(al_at(op3, 9n), "notc")))) ? "Self-test failed: xal-parse-cli did not accept --strict-types / --no-typecheck" : (((e2 === null) || (e4 === null)) ? "Self-test failed: xal-parse-cli did not reject --strict-types with --no-typecheck" : xalRunSelfTestT9aTypes())))))))))))
  );
}

/**
 * Verify XIF1 stub validation/serialization, XSG8 arity scanning, and header-key invalidation for the Wave-T9A
 * surface types: typed &rest binders, typed actors (pid M), and closed unions (or T1 T2 ...).
 */
function xalRunSelfTestT9aTypes() {
  const stubRest = "(def rest-sum ((a i64) &rest (xs (list i64))) -> i64 nil)";
  const stubBare = "(def bare-rest (a &rest xs) nil)";
  const stubPid = "(def ping ((p (pid Msg)) (x (or i64 str))) -> (pid Msg) nil)";
  const stubUnion = "(def pick ((x (? (or i64 str)))) -> (or i64 str (list i64)) nil)";
  const metaUnion = "(__xa_type_meta \"u\" 0 nil (or i64 str))";
  const srcRest = "(def rest-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs)))\n";
  const srcRest2 = "(def rest-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs) 1))\n";
  const srcRest3 = "(def rest-sum ((a i64) &rest (xs (list str))) -> i64 (+ a (len xs)))\n";
  const srcBare = "(def bare-rest (a &rest xs) (list a xs))\n";
  const srcBare2 = "(def bare-rest (a b) (list a b))\n";
  const srcUnion = "(def pick ((x (or i64 str))) -> (or i64 str) x)\n";
  const srcUnion2 = "(def pick ((x (or i64 sym))) -> (or i64 str) x)\n";
  const srcPid = "(def ping ((p (pid i64))) -> (pid i64) p)\n";
  const srcPid2 = "(def ping ((p (pid str))) -> (pid i64) p)\n";
  const xifTxt = ("XIF1\nT rest-sum ping pick\n" + "M " + metaUnion + "\n" + "S rest-sum 2 " + stubRest + "\n" + "S ping 2 " + stubPid + "\n" + "S pick 1 " + stubUnion + "\n");
  const dfRest = al_at(xalScanSigs(srcRest), 0n);
  const dfBare = al_at(xalScanSigs(srcBare), 0n);
  const dfPid = al_at(xalScanSigs(srcPid), 0n);
  const dfUnion = al_at(xalScanSigs(srcUnion), 0n);
  const [rec, perr] = xalXifParse(xifTxt);
  if (al_truthy(perr)) {
    return ("Self-test failed: T9A interface parse: " + perr);
  } else if ((!(al_truthy(xalXifValidStubP("rest-sum", stubRest)) &&
    al_truthy(xalXifValidStubP("bare-rest", stubBare)) &&
    al_truthy(xalXifValidStubP("ping", stubPid)) &&
    al_truthy(xalXifValidStubP("pick", stubUnion)) &&
    al_truthy(xalXifValidMetaP(metaUnion))))) {
    return "Self-test failed: XIF1 rejected a T9A typed &rest / bare &rest / (pid M) / (or ...) stub";
  } else if ((!((xalListLen(al_at(rec, 2n)) === 3n) &&
    al_equal(al_at(head(al_at(rec, 2n)), 0n), "rest-sum") &&
    (al_at(head(al_at(rec, 2n)), 1n) === 2n) &&
    al_equal(al_at(head(al_at(rec, 2n)), 2n), stubRest)))) {
    return "Self-test failed: XIF1 did not round-trip the T9A typed &rest stub";
  } else if ((!(al_map_get_or(dfRest, "rest-sum", -1n) === 2n))) {
    return "Self-test failed: XSG8 sig scan counted the &rest marker as a parameter";
  } else if ((!(al_map_get_or(dfBare, "bare-rest", -1n) === 2n))) {
    return "Self-test failed: XSG8 sig scan miscounted a bare &rest parameter list";
  } else if ((!((al_map_get_or(dfPid, "ping", -1n) === 1n) && (al_map_get_or(dfUnion, "pick", -1n) === 1n)))) {
    return "Self-test failed: XSG8 sig scan miscounted (pid M) / (or ...) parameters";
  } else {
    return xalBinds(
      (kr1(mr1)(xalIfaceHeaderKey(srcRest, "r1")))(
        kr2(mr2)(xalIfaceHeaderKey(srcRest2, "r2")),
        kr3(mr3)(xalIfaceHeaderKey(srcRest3, "r3")),
        kb1(mb1)(xalIfaceHeaderKey(srcBare, "b1")),
        kb2(mb2)(xalIfaceHeaderKey(srcBare2, "b2")),
        ku1(mu1)(xalIfaceHeaderKey(srcUnion, "u1")),
        ku2(mu2)(xalIfaceHeaderKey(srcUnion2, "u2")),
        kp1(mp1)(xalIfaceHeaderKey(srcPid, "p1")),
        kp2(mp2)(xalIfaceHeaderKey(srcPid2, "p2"))
      ),
      ((!(al_truthy(mr1) && al_truthy(mr2) && al_equal(kr1, kr2) && (!(al_equal(kr1, "r1"))))) ? "Self-test failed: xal-iface-header-key changed on a typed &rest body-only edit" : (((!al_truthy(mr3)) || al_equal(kr1, kr3)) ? "Self-test failed: xal-iface-header-key missed &rest (list i64) -> (list str) change" : ((!al_truthy(mb1)) ? "Self-test failed: xal-iface-header-key treated a bare &rest unit as interface-free" : (al_equal(kb1, kb2) ? "Self-test failed: xal-iface-header-key missed bare (a &rest xs) -> (a b) change" : (((!al_truthy(mu1)) || (!al_truthy(mu2)) || al_equal(ku1, ku2)) ? "Self-test failed: xal-iface-header-key missed (or i64 str) -> (or i64 sym) change" : (((!al_truthy(mp1)) || (!al_truthy(mp2)) || al_equal(kp1, kp2)) ? "Self-test failed: xal-iface-header-key missed (pid i64) -> (pid str) change" : xalRunSelfTestT9bTypes()))))))
    );
  }
}

/**
 * Verify XIF1 stub validation/serialization, XSG8 arity and uniqueness scanning, and header-key invalidation for the
 * Wave-T9B surface types: effect-parameterized struct/data/type headers and length-indexed vectors, plus a
 * real cross-unit `(type (Handler !e) ...)` alias pulled through the XIF closure by a sibling stub.
 */
function xalRunSelfTestT9bTypes() {
  const stubEff = "(def (route !e) ((r (Router !e)) (x i64)) -> (Router !e) nil)";
  const stubVecn = "(def lanes ((v (f64-vec 4)) (w (vec i64 3))) -> (u8-vec 2) nil)";
  const stubUvecn = "(def mut ((v (!f64-vec 4)) (w (!vec i64 3))) -> (!u8-vec 2) nil)";
  const metaEff = "(__xa_type_meta \"handler\" 1 (\"!e\") (fn (i64) i64 !e))";
  const metaEffBad = "(__xa_type_meta \"handler\" 1 (fn (i64) i64 !e) nil)";
  const metaStruct = "(__xa_struct_meta \"router\" 1 ((h (fn (i64) i64 !e))))";
  const srcEff = "(def (route !e) ((r (Router !e)) (x i64)) -> (Router !e) !e r)\n";
  const srcEff2 = "(def (route !e) ((r (Router !io)) (x i64)) -> (Router !e) !e r)\n";
  const srcVecn = "(def lanes ((v (f64-vec 4)) (w (vec i64 3))) -> i64 (f64-vec-len v))\n";
  const srcVecn2 = "(def lanes ((v (f64-vec 8)) (w (vec i64 3))) -> i64 (f64-vec-len v))\n";
  const srcVecn3 = "(def lanes ((v (f64-vec 4)) (w (vec i64 3))) -> i64 (fx+ 1 (f64-vec-len v)))\n";
  const srcUvecn = "(def mut ((v (!f64-vec 4)) (x i64)) -> i64 (f64-vec-len v))\n";
  const srcStruct = "(struct (Router !e) (h (fn (i64) i64 !e)))\n";
  const srcStruct2 = "(struct (Router !e) (h (fn (i64) i64 !e)) (nm str))\n";
  const xifTxt = ("XIF1\nT route lanes mut\n" + "M " + metaEff + "\n" + "M " + metaStruct + "\n" + "S route 2 " + stubEff + "\n" + "S lanes 2 " + stubVecn + "\n" + "S mut 2 " + stubUvecn + "\n");
  const dfEff = al_at(xalScanSigs(srcEff), 0n);
  const dfVecn = al_at(xalScanSigs(srcVecn), 0n);
  const imapH = mapPut(mapPut(mapPut(new Map(), 0n, [["handler"], [metaEff], null]), 1n, [null, null, [["use-h", 2n, "(def (use-h !e) ((f (Handler !e)) (x i64)) -> i64 !e nil)"]]]), 2n, [null, null, null]);
  const ictxH = xalXifContext(imapH, 3n, new Map());
  const txtH = xalXifTextFor(2n, bytesConcat([bytesU32(5n), "use-h"]), "", "", ictxH);
  const uqUvecn = al_at(xalScanSigs(srcUvecn), 8n);
  const [rec, perr] = xalXifParse(xifTxt);
  if (al_truthy(perr)) {
    return ("Self-test failed: T9B interface parse: " + perr);
  } else if ((!(al_truthy(xalXifValidStubP("route", stubEff)) &&
    al_truthy(xalXifValidStubP("lanes", stubVecn)) &&
    al_truthy(xalXifValidStubP("mut", stubUvecn)) &&
    al_truthy(xalXifValidMetaP(metaEff)) &&
    al_truthy(xalXifValidMetaP(metaStruct))))) {
    return "Self-test failed: XIF1 rejected a T9B effect-parameterized / length-indexed stub or meta";
  } else if (al_truthy(xalXifValidMetaP(metaEffBad))) {
    return "Self-test failed: XIF1 accepted a __xa_type_meta with tparams and target swapped";
  } else if (((stringFind(txtH, ("(xif-meta " + (metaEff + ")")), 0n) < 0n) ||
    (stringFind(txtH, "(xif-sig \"use-h\" 2 ", 0n) < 0n))) {
    return "Self-test failed: XIF closure did not pull the cross-unit (type (Handler !e) ...) alias meta";
  } else if ((!((xalListLen(al_at(rec, 2n)) === 3n) &&
    al_equal(al_at(head(al_at(rec, 2n)), 0n), "route") &&
    (al_at(head(al_at(rec, 2n)), 1n) === 2n) &&
    al_equal(al_at(head(al_at(rec, 2n)), 2n), stubEff)))) {
    return "Self-test failed: XIF1 did not round-trip the T9B effect-parameterized stub";
  } else if ((!((al_map_get_or(dfEff, "route", -1n) === 2n) && (al_map_get_or(dfVecn, "lanes", -1n) === 2n)))) {
    return "Self-test failed: XSG8 sig scan miscounted (Router !e) / (f64-vec N) parameters";
  } else if ((!(al_map_get_or(uqUvecn, "mut", -1n) === 1n))) {
    return "Self-test failed: XSG8 sig scan lost the unique mask of a (!f64-vec N) parameter";
  } else {
    return xalBinds(
      (ke1(me1)(xalIfaceHeaderKey(srcEff, "e1")))(
        ke2(me2)(xalIfaceHeaderKey(srcEff2, "e2")),
        kv1(mv1)(xalIfaceHeaderKey(srcVecn, "v1")),
        kv2(mv2)(xalIfaceHeaderKey(srcVecn2, "v2")),
        kv3(mv3)(xalIfaceHeaderKey(srcVecn3, "v3")),
        ks1(ms1)(xalIfaceHeaderKey(srcStruct, "s1")),
        ks2(ms2)(xalIfaceHeaderKey(srcStruct2, "s2"))
      ),
      (((!al_truthy(me1)) || (!al_truthy(me2)) || al_equal(ke1, ke2)) ? "Self-test failed: xal-iface-header-key missed (Router !e) -> (Router !io) change" : (((!al_truthy(mv1)) || (!al_truthy(mv2)) || al_equal(kv1, kv2)) ? "Self-test failed: xal-iface-header-key missed (f64-vec 4) -> (f64-vec 8) change" : ((!(al_truthy(mv3) && al_equal(kv1, kv3) && (!(al_equal(kv1, "v1"))))) ? "Self-test failed: xal-iface-header-key changed on a length-indexed body-only edit" : ((!al_truthy(ms1)) ? "Self-test failed: xal-iface-header-key treated an (struct (Name !e) ...) unit as interface-free" : (((!al_truthy(ms2)) || al_equal(ks1, ks2)) ? "Self-test failed: xal-iface-header-key missed an effect-parameterized struct field change" : xalRunSelfTestT9cTypes())))))
    );
  }
}

/**
 * Verify Wave-T9C linking support: XIF1 validation of trait/impl metadata and trait-constrained generic stubs,
 * cross-unit duplicate-impl detection that still allows one trait to be implemented for several types, and XSG8
 * scanning that keeps impl method clauses out of a unit's top-level definition table.
 */
function xalRunSelfTestT9cTypes() {
  const stubCon = "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a nil)";
  const stubBad = "(def (max-of (a Ord) 5) ((x a) (y a)) -> a nil)";
  const metaTrait = "(__xa_trait_meta \"ord\" \"Ord\" \"a\" ((\"cmp\" ((\"x\" a) (\"y\" a)) i64 nil)))";
  const metaImplI64 = "(__xa_impl_meta \"ord\" \"i64\" ((\"cmp\" \"__xat_impl_ord_i64_cmp\")))";
  const metaImplStr = "(__xa_impl_meta \"ord\" \"str\" ((\"cmp\" \"__xat_impl_ord_str_cmp\")))";
  const metaTraitBad = "(__xa_trait_meta \"ord\" \"Ord\" \"a\" ())";
  const metaImplBad = "(__xa_impl_meta \"ord\" 5 ((\"cmp\" \"__xat_impl_ord_i64_cmp\")))";
  const metaTraitOld = "(__xa_trait_meta \"ord\" \"a\" ((\"cmp\" 2)))";
  const metaImplOld = "(__xa_impl_meta \"ord\" \"i64\" (\"cmp\"))";
  const metaTraitNoret = "(__xa_trait_meta \"ord\" \"Ord\" \"a\" ((\"cmp\" ((\"x\" a)) nil nil)))";
  const metaImplDotted = "(__xa_impl_meta \"ord\" \"i64\" ((\"cmp\" . \"__xat_impl_ord_i64_cmp\")))";
  const metaTraitCtr = "(__xa_trait_meta \"pos\" \"Pos\" \"a\" ((\"bump\" ((\"x\" a)) i64 nil ((ensures (>= result 50))))))";
  const metaTraitCtrBad = "(__xa_trait_meta \"pos\" \"Pos\" \"a\" ((\"bump\" ((\"x\" a)) i64 nil (bogus))))";
  const metaTraitPtx = "(__xa_trait_meta \"evil\" \"Evil\" \"a\" ((\"pt-x\" ((\"v\" a)) i64 nil)))";
  const imapHij = mapPut(mapPut(new Map(), 0n, [["evil", "pt-x"], [metaTraitPtx], null]), 1n, [["pt", "pt-x"], null, [["pt-x", 1n, "(def pt-x ((v pt)) -> i64 nil)"]]]);
  const imapNohij = mapPut(mapPut(new Map(), 0n, [["evil", "pt-x"], [metaTraitPtx], null]), 1n, [["pt"], null, [["pt-y", 1n, "(def pt-y ((v pt)) -> i64 nil)"]]]);
  const srcT9c = ("(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" + "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (if (< x y) -1 1)))\n" + "(def (max-of (a Ord)) ((x a) (y a)) -> a (if (> (cmp x y) 0) x y))\n");
  const srcT9c2 = ("(trait (Ord a) (cmp ((x a) (y a)) -> str))\n" + "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> str \"x\"))\n" + "(def (max-of (a Ord)) ((x a) (y a)) -> a (if (> (len (cmp x y)) 0) x y))\n");
  const sigT9c = xalScanSigs(srcT9c);
  const dfT9c = al_at(sigT9c, 0n);
  const paths = ["u0.aln", "u1.aln"];
  const imapDup = mapPut(mapPut(new Map(), 0n, [["ord"], [metaTrait, metaImplI64], null]), 1n, [["ord"], [metaImplI64], null]);
  const imapOk = mapPut(mapPut(new Map(), 0n, [["ord"], [metaTrait, metaImplI64], null]), 1n, [["ord"], [metaImplStr], null]);
  const xifTxt = ("XIF1\nT ord cmp max-of\n" + "M " + metaTrait + "\n" + "M " + metaImplI64 + "\n" + "S max-of 3 " + stubCon + "\n");
  const [rec, perr] = xalXifParse(xifTxt);
  if (al_truthy(perr)) {
    return ("Self-test failed: T9C interface parse: " + perr);
  } else if ((!(al_truthy(xalXifValidMetaP(metaTrait)) &&
    al_truthy(xalXifValidMetaP(metaImplI64)) &&
    al_truthy(xalXifValidStubP("max-of", stubCon))))) {
    return "Self-test failed: XIF1 rejected a T9C trait/impl meta or trait-constrained generic stub";
  } else if ((al_truthy(xalXifValidMetaP(metaTraitBad)) ||
    al_truthy(xalXifValidMetaP(metaImplBad)) ||
    al_truthy(xalXifValidMetaP(metaTraitOld)) ||
    al_truthy(xalXifValidMetaP(metaImplOld)) ||
    al_truthy(xalXifValidMetaP(metaTraitNoret)) ||
    al_truthy(xalXifValidMetaP(metaImplDotted)))) {
    return "Self-test failed: XIF1 accepted a malformed T9C trait/impl meta";
  } else if (al_truthy(xalXifValidStubP("max-of", stubBad))) {
    return "Self-test failed: XIF1 accepted a constrained generic header with a non-symbol constraint entry";
  } else if ((!al_truthy(xalXifValidMetaP(metaTraitCtr)))) {
    return "Self-test failed: XIF1 rejected a T9C trait meta carrying method contracts";
  } else if (al_truthy(xalXifValidMetaP(metaTraitCtrBad))) {
    return "Self-test failed: XIF1 accepted a T9C trait meta with a malformed contract slot";
  } else if ((xalXifTraitCollideCheck(imapHij, null, 2n, paths, new Map()) === null)) {
    return "Self-test failed: linker accepted a trait method named like a sibling unit's struct accessor";
  } else if ((!(xalXifTraitCollideCheck(imapNohij, null, 2n, paths, new Map()) === null))) {
    return "Self-test failed: linker rejected a trait method that collides with nothing";
  } else if ((xalXifTraitCollideCheck(imapNohij, null, 2n, paths, mapPut(new Map(), "pt-x", 1n)) === null)) {
    return "Self-test failed: linker accepted a trait method named like a user macro";
  } else if ((!(al_equal(xalSrcMacroNames("#!/usr/bin/env alien-run\n(defmacro twice (e) e)\n(def f () 1)\n"), ["twice"])))) {
    return "Self-test failed: linker missed a top-level defmacro name";
  } else if ((!(al_equal(xalSrcMacroNames("(DEFMACRO twice (e) e)\n"), ["twice"])))) {
    return "Self-test failed: linker missed an uppercase top-level DEFMACRO name";
  } else if ((!(al_equal(xalSrcMacroNames("(|de\\fmacro| twice (e) e)\n"), ["twice"])))) {
    return "Self-test failed: linker missed a pipe-escaped top-level defmacro name";
  } else if ((xalXifTraitCollideCheck(
    imapNohij,
    null,
    2n,
    paths,
    xalPreludeMacroOwners("(xao-pre-item 1 (defmacro pt-x (x) x))\n", 2n, new Map())
  ) === null)) {
    return "Self-test failed: linker accepted a trait method named like a prelude wave-generated macro";
  } else if ((!(al_equal(xalParseXmeMeta(";; xao-xme-meta: ((\"bar\" \"m1\") (\"baz\"))\n(def main () 1)\n"), cons(["bar", "m1"], ["baz"]))))) {
    return "Self-test failed: linker misparsed a valid xao-xme-meta header";
  } else if ((!(xalParseXmeMeta("(def main () 1)\n") === null))) {
    return "Self-test failed: linker accepted an .xme payload missing xao-xme-meta";
  } else if ((!(xalParseXmeMeta(";; xao-xme-meta: ((123) ())\n(def main () 1)\n") === null))) {
    return "Self-test failed: linker accepted a malformed xao-xme-meta header";
  } else if ((xalXifTraitCollideCheckWith(
    imapNohij,
    null,
    2n,
    paths,
    new Map(),
    mapPut(new Map(), "pt-x", 1n),
    new Map()
  ) === null)) {
    return "Self-test failed: linker accepted a trait method named like an unqualified import";
  } else if ((xalXifTraitCollideCheckWith(
    imapNohij,
    null,
    2n,
    paths,
    new Map(),
    new Map(),
    xalUnitScopeOwners(
      al_at(tryParseLisp("(module mc (export f) (import mb) (def f () (pt-x 1)))"), 1n),
      mapPut(new Map(), "mb", ["pt-x"]),
      1n,
      new Map()
    )
  ) === null)) {
    return "Self-test failed: linker accepted a trait method named like a module-scope import its module calls";
  } else if ((!(xalXifTraitCollideCheckWith(
    imapNohij,
    null,
    2n,
    paths,
    new Map(),
    new Map(),
    xalUnitScopeOwners(
      al_at(tryParseLisp("(module mc (export f) (import mb :as b) (def- pt-y () 0) (def f () (b/pt-x 1)))"), 1n),
      mapPut(new Map(), "mb", ["pt-x"]),
      1n,
      new Map()
    )
  ) === null))) {
    return "Self-test failed: linker rejected a qualified module import or an uncalled module definition";
  } else if ((!(al_equal(xalSrcUnqualImportNames(
    "(IMPORT mb)\n(import mc :as c)\n(import md :only (qux))\n",
    mapPut(mapPut(new Map(), "mb", ["bar"]), "mc", ["baz"])
  ), ["qux", "bar"])))) {
    return "Self-test failed: linker miscollected unqualified import names from source";
  } else if ((!((xalListLen(al_at(rec, 2n)) === 1n) &&
    al_equal(al_at(head(al_at(rec, 2n)), 0n), "max-of") &&
    al_equal(al_at(head(al_at(rec, 2n)), 2n), stubCon)))) {
    return "Self-test failed: XIF1 did not round-trip the T9C trait-constrained generic stub";
  } else if ((!(al_map_get_or(dfT9c, "max-of", -1n) === 2n))) {
    return "Self-test failed: XSG8 sig scan miscounted a trait-constrained generic def";
  } else if (dfT9c.has("cmp")) {
    return "Self-test failed: XSG8 sig scan exported an impl method clause as a top-level definition";
  } else if ((xalXifDupCheck(0n, 2n, imapDup, paths, new Map()) === null)) {
    return "Self-test failed: linker accepted the same (trait, type) impl from two units";
  } else if ((!(xalXifDupCheck(0n, 2n, imapOk, paths, new Map()) === null))) {
    return "Self-test failed: linker rejected one trait implemented for two different types";
  } else {
    const [k1, m1] = xalIfaceHeaderKey(srcT9c, "c1");
    const [k2, m2] = xalIfaceHeaderKey(srcT9c2, "c2");
    if ((!al_truthy(m1))) {
      return "Self-test failed: xal-iface-header-key treated a (trait ...) unit as interface-free";
    } else if (((!al_truthy(m2)) || al_equal(k1, k2))) {
      return "Self-test failed: xal-iface-header-key missed a trait method signature change";
    } else {
      return xalRunSelfTestT11Types();
    }
  }
}

/**
 * Verify Wave-T11 linking support: `int`/`num` primitive types survive an XIF1 stub round trip, a
 * `__xa_trait_meta` may carry the `:super` supertrait slot and a default-method marker on a method entry, a
 * `__xa_impl_meta` may carry the constraint slot of a parameterized `(impl ((a Ord)) (Ord (list a)) ...)`, and
 * XSG8 scanning keeps both an impl method clause and a trait's default method out of the top-level table.
 */
function xalRunSelfTestT11Types() {
  const stubInt = "(def t11-f ((x int) (y num)) -> int nil)";
  const stubIntOr = "(def t11-g ((x (or int str)) (y (? num))) -> (or int f64) nil)";
  const metaSuper = ("(__xa_trait_meta \"ord\" \"Ord\" \"a\" " + "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil) " + "(\"lt\" ((\"x\" a) (\"y\" a)) bool nil nil t)) (\"eq\"))");
  const metaSuperBad = ("(__xa_trait_meta \"ord\" \"Ord\" \"a\" " + "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil)) (5))");
  const metaSuperDotted = ("(__xa_trait_meta \"ord\" \"Ord\" \"a\" " + "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil)) . \"eq\")");
  const metaImplCon = ("(__xa_impl_meta \"ord\" \"list\" " + "((\"cmp\" \"__xat_impl_ord_list_cmp\")) ((\"a\" \"ord\")))");
  const metaImplConBad = ("(__xa_impl_meta \"ord\" \"list\" " + "((\"cmp\" \"__xat_impl_ord_list_cmp\")) ((\"a\")))");
  const metaMethodOver = ("(__xa_trait_meta \"ord\" \"Ord\" \"a\" " + "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil nil t 9)))");
  const srcT11 = ("(trait (Ord a) :super (Eq a)\n" + "  (cmp ((x a) (y a)) -> int)\n" + "  (def lt ((x a) (y a)) -> bool (fx< (cmp x y) 0)))\n" + "(impl (Ord int) (def cmp ((x int) (y int)) -> int (fx- x y)))\n" + "(impl ((a Ord)) (Ord (list a))\n" + "  (def cmp ((x (list a)) (y (list a))) -> int 0))\n" + "(def (t11-max (a Ord)) ((x a) (y a)) -> a (if (> (cmp x y) 0) x y))\n");
  const sigT11 = xalScanSigs(srcT11);
  const dfT11 = al_at(sigT11, 0n);
  const xifT11 = ("XIF1\nT ord eq cmp lt t11-max\n" + "M " + metaSuper + "\n" + "M " + metaImplCon + "\n" + "S t11-f 2 " + stubInt + "\n");
  const [rec, perr] = xalXifParse(xifT11);
  if (al_truthy(perr)) {
    return ("Self-test failed: T11 interface parse: " + perr);
  } else if ((!(al_truthy(xalXifValidStubP("t11-f", stubInt)) &&
    al_truthy(xalXifValidStubP("t11-g", stubIntOr))))) {
    return "Self-test failed: XIF1 rejected an int/num stub";
  } else if ((!al_truthy(xalXifValidMetaP(metaSuper)))) {
    return "Self-test failed: XIF1 rejected a T11 trait meta with a :super slot or a default-method marker";
  } else if ((!al_truthy(xalXifValidMetaP(metaImplCon)))) {
    return "Self-test failed: XIF1 rejected a T11 parameterized impl meta";
  } else if ((al_truthy(xalXifValidMetaP(metaSuperBad)) ||
    al_truthy(xalXifValidMetaP(metaSuperDotted)) ||
    al_truthy(xalXifValidMetaP(metaImplConBad)) ||
    al_truthy(xalXifValidMetaP(metaMethodOver)))) {
    return "Self-test failed: XIF1 accepted a malformed T11 trait/impl meta";
  } else if ((!((xalListLen(al_at(rec, 2n)) === 1n) &&
    al_equal(al_at(head(al_at(rec, 2n)), 0n), "t11-f") &&
    al_equal(al_at(head(al_at(rec, 2n)), 2n), stubInt)))) {
    return "Self-test failed: XIF1 did not round-trip an int/num stub";
  } else if ((!(al_map_get_or(dfT11, "t11-max", -1n) === 2n))) {
    return "Self-test failed: XSG8 sig scan miscounted a T11 trait-constrained generic def";
  } else if (dfT11.has("cmp")) {
    return "Self-test failed: XSG8 sig scan exported a T11 impl method clause as a top-level definition";
  } else if (dfT11.has("lt")) {
    return "Self-test failed: XSG8 sig scan exported a trait default method as a top-level definition";
  } else {
    const [k3, m3] = xalIfaceHeaderKey(srcT11, "c3");
    if (al_truthy(m3)) {
      return null;
    } else {
      return "Self-test failed: xal-iface-header-key treated a T11 trait unit as interface-free";
    }
  }
}

/**
 * A generated helper a unit publishes over a stdlib name (`get-or` of `(newtype Get i64 or)`) joins the override set,
 * while module-qualified and non-stdlib names do not, and its own arity replaces the stdlib's with the stdlib's masks
 * dropped, unless a scanned top-level `def` (`sovr`) already supplied it.
 */
// local
/** @returns {(string | null)} */
function xalStSigOverrides() {
  const imap = mapPut(mapPut(new Map(), 0n, [
    null,
    null,
    [
      ["get-or", 1n, "(def get-or ((__xa_sv get)) -> i64 nil)"],
      ["mk", 1n, "(def mk ((n i64)) -> get nil)"]
    ]
  ]), 1n, [null, null, [["m/vec-get-or", 3n, "(def m/vec-get-or (v i d) nil)"]]]);
  const std = mapPut(mapPut(new Map(), "get-or", 3n), "vec-get-or", 3n);
  const ovr = xalSigStdlibOverrides(0n, 2n, imap, std, new Map());
  const smap = al_at(xalXifContext(imap, 2n, ovr), 2n);
  const cm = mapPut(mapPut(new Map(), "get-or", 2n), xalT18cBorKey("get-or"), 1n);
  const [g1, u1, c1] = xalSigOverrideSigs(mapKeys(smap), smap, ovr, new Map(), std, mapPut(new Map(), "get-or", 1n), cm);
  const [g2, _u2, c2] = xalSigOverrideSigs(mapKeys(smap), smap, ovr, mapPut(new Map(), "get-or", true), std, new Map(), cm);
  if ((!(ovr.has("get-or") &&
    (!ovr.has("mk")) &&
    (!ovr.has("vec-get-or")) &&
    (!ovr.has("m/vec-get-or"))))) {
    return "Self-test failed: XIF1 signature stdlib-override set wrong";
  } else if ((!(((g1.get("get-or") ?? null) === 1n) &&
    ((g1.get("vec-get-or") ?? null) === 3n) &&
    (!u1.has("get-or")) &&
    (!c1.has("get-or")) &&
    (!c1.has(xalT18cBorKey("get-or")))))) {
    return "Self-test failed: a helper over a stdlib name kept the stdlib arity or masks";
  } else if ((!(((g2.get("get-or") ?? null) === 3n) && c2.has("get-or")))) {
    return "Self-test failed: a scanned def over a stdlib name lost its own signature";
  } else {
    return null;
  }
}

/**
 * Self-test of per-unit XIF selection: a sibling stub naming alias `u` pulls the third unit that defines it (U7),
 * pruned local function tokens pull sibling type metas without pulling sibling sigs (B-R04), phase-2 gating skips
 * primitive/local structs while catching alias, 1-field, generic, and data fields (B-R05), and stdlib overrides work (U4).
 */
function xalRunSelfTestXifClosure() {
  const imap = mapPut(mapPut(mapPut(new Map(), 0n, [["u"], ["(__xa_type_meta \"u\" 0 nil (!vec i64))"], null]), 1n, [null, null, [["mut-u", 2n, "(def mut-u ((v u) (x i64)) -> u nil)"]]]), 2n, [null, null, null]);
  const ictx = xalXifContext(imap, 3n, mapPut(new Map(), "vec-get-or", true));
  const cbin = bytesConcat([bytesU32(5n), "mut-u", bytesU32(10n), "vec-get-or", bytesU32(10n), "map-get-or"]);
  const txt = xalXifTextFor(2n, cbin, "", "", ictx);
  const none = xalXifTextFor(2n, bytesConcat([bytesU32(10n), "map-get-or"]), "", "", ictx);
  const pbin = bytesConcat([bytesU32(1n), "u", bytesU32(5n), "mut-u", bytesU32(10n), "vec-get-or"]);
  const ptxt = xalXifTextFor(2n, "", pbin, "", ictx);
  const rPrim = [["loc"], ["(__xa_struct_meta \"loc\" 2 (2 2) 0 (i64 i64) nil)"], null];
  const rSelf = [["loc"], ["(__xa_struct_meta \"loc\" 2 (\"struct:loc\" 2) 0 (loc i64) nil)"], null];
  const rAlias = [["pt"], ["(__xa_struct_meta \"pt\" 2 (\"struct:u\" \"struct:u\") 0 (u u) nil)"], null];
  const r1f = [
    ["wrap"],
    ["(__xa_struct_meta \"wrap\" 2 (0 0) 0 (0 0) nil)"],
    [["make-wrap", 2n, "(def make-wrap (x u) -> wrap nil)"]]
  ];
  const rGen = [["box"], ["(__xa_struct_meta \"box\" 2 (0 \"struct:u\") 1 (a u) (\"a\"))"], null];
  const rData = [
    ["opt"],
    ["(__xa_data_meta \"opt\" 1000 ((\"some\" 1000 (x) (\"struct:u\"))) 0 nil ((\"some\" u)))"],
    null
  ];
  const rTparam = [["box"], ["(__xa_struct_meta \"box\" 1 (0) 1 (u) (\"u\"))"], null];
  if ((stringFind(txt, "(xif-meta (__xa_type_meta \"u\" 0 nil (!vec i64)))", 0n) < 0n)) {
    return "Self-test failed: XIF closure did not pull the transitive alias meta";
  } else if ((stringFind(txt, "(xif-sig \"mut-u\" 2 ", 0n) < 0n)) {
    return "Self-test failed: XIF closure dropped the referenced sibling signature";
  } else if (((stringFind(txt, "(xif-ustd \"vec-get-or\")", 0n) < 0n) ||
    (stringFind(txt, "map-get-or", 0n) >= 0n))) {
    return "Self-test failed: XIF stdlib-override items wrong";
  } else if ((!(al_equal(none, "")))) {
    return "Self-test failed: XIF text for a plain builtin reference is not empty";
  } else if (((stringFind(ptxt, "(xif-meta (__xa_type_meta \"u\" 0 nil (!vec i64)))", 0n) < 0n) ||
    (stringFind(ptxt, "(xif-sig ", 0n) >= 0n) ||
    (stringFind(ptxt, "(xif-ustd ", 0n) >= 0n))) {
    return "Self-test failed: B-R04 pruned-ref meta scan leaked sig/ustd or missed sibling meta";
  } else if ((al_truthy(xalXifSdNeedsRefineP(2n, rPrim, ictx)) ||
    al_truthy(xalXifSdNeedsRefineP(2n, rSelf, ictx)) ||
    al_truthy(xalXifSdNeedsRefineP(2n, rTparam, ictx)))) {
    return "Self-test failed: B-R05 refine gate false positive on primitive/self/tparam struct";
  } else if ((!(al_truthy(xalXifSdNeedsRefineP(2n, rAlias, ictx)) &&
    al_truthy(xalXifSdNeedsRefineP(2n, r1f, ictx)) &&
    al_truthy(xalXifSdNeedsRefineP(2n, rGen, ictx)) &&
    al_truthy(xalXifSdNeedsRefineP(2n, rData, ictx))))) {
    return "Self-test failed: B-R05 refine gate missed alias/1-field/generic/data sibling trigger";
  } else {
    return null;
  }
}

/** Self-test suite verifying cross-unit !unique contract enforcement, closure-escape rejection, and defmacro prescan edge cases. */
/** @caps (!fs !exec !actors !try) */
function xalStUniqLinkChecks() {
  const u1Xao1 = bytesConcat(
    [
      "XAO1 o_u1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\n",
      "TEXT_DEF xfn:mut$u 0\nGDATA_LEN 0\nGDATA_HEX \n",
      "CDATA_LEN 0\nCDATA_HEX \n",
      "UNIQ_EXPORT mut 1\nEND\n"
    ]
  );
  const u2MissXao1 = bytesConcat(
    [
      "XAO1 o_u2_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\n",
      "TEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut\nGDATA_LEN 0\nGDATA_HEX \n",
      "CDATA_LEN 0\nCDATA_HEX \nEND\n"
    ]
  );
  const u2BadmXao1 = bytesConcat(
    [
      "XAO1 o_u2b_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\n",
      "TEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \n",
      "CDATA_LEN 0\nCDATA_HEX \nUNIQ_CHECKED mut 2\nEND\n"
    ]
  );
  const u2CloXao1 = bytesConcat(
    [
      "XAO1 o_u2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\n",
      "TEXT_DEF _start 0\nTEXT_REL32 3 xclo:mut\nGDATA_LEN 0\nGDATA_HEX \n",
      "CDATA_LEN 0\nCDATA_HEX \nEND\n"
    ]
  );
  const u2OkXao1 = bytesConcat(
    [
      "XAO1 o_u2ok_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\n",
      "TEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \n",
      "CDATA_LEN 0\nCDATA_HEX \nUNIQ_CHECKED mut 1\nEND\n"
    ]
  );
  return xalStLetOk(
    xalParseXao1,
    "Self-test failed: XAO1 parse error in !unique test",
    o1(u1Xao1)(o2m(u2MissXao1), o2b(u2BadmXao1), o2c(u2CloXao1), o2k(u2OkXao1)),
    xalStLetOk(
      xalStReencode,
      "Self-test failed: XAO7 round-trip error in !unique test",
      q1(o1)(q2m(o2m), q2b(o2b), q2c(o2c), q2k(o2k)),
      (() => {
        const s1 = xalSerializeXao1(q1);
        const errM = xalErrOf(xalLinkXaoObjects([q1, q2m], "/dev/null", 0n, 1n));
        const errB = xalErrOf(xalLinkXaoObjects([q1, q2b], "/dev/null", 0n, 1n));
        const errC = xalErrOf(xalLinkXaoObjects([q1, q2c], "/dev/null", 0n, 1n));
        const errOk = xalVerifyUniqLinks(xalIdxList([q1, q2k], 0n, null));
        if ((stringFind(s1, "UNIQ_EXPORT mut 1\n", 0n) < 0n)) {
          return "Self-test failed: UNIQ_EXPORT missing from XAO1 serialization";
        } else if ((!(al_equal(errM, "Link error: cross-unit !unique contract mismatch for mut")))) {
          return ("Self-test failed: missing UNIQ_CHECKED not caught: " + (al_truthy(errM) ? errM : "nil"));
        } else if ((!(al_equal(errB, "Link error: cross-unit !unique contract mismatch for mut")))) {
          return ("Self-test failed: mismatched UNIQ_CHECKED not caught: " + (al_truthy(errB) ? errB : "nil"));
        } else if ((!(al_equal(errC, "Link error: !unique function mut cannot escape as closure across .xao2")))) {
          return ("Self-test failed: cross-unit closure escape not caught: " + (al_truthy(errC) ? errC : "nil"));
        } else if (al_truthy(errOk)) {
          return ("Self-test failed: valid UNIQ_CHECKED rejected: " + errOk);
        } else {
          const sUq = xalScanSigs("(defun f ((v (!unique vec)) (w !map)) v)");
          const uMap = al_at(sUq, 8n);
          const sMr = xalScanSummary(
            "(module M (def helper () 2))\n(def main () (helper))\n",
            52n,
            1n,
            "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
          );
          const cbin = al_at(sMr, 5n);
          if ((!((uMap.get("f") ?? null) === 3n))) {
            return ("Self-test failed: (!unique vec) + !map umask expected 3, got " + al_str((uMap.get("f") ?? null)));
          } else if ((stringFind(cbin, (bytesU32(6n) + "helper"), 0n) < 0n)) {
            return "Self-test failed: mod-raw hid top-level external helper";
          } else if ((!(al_truthy(xalMayHaveDefmacroP("(defmacro foo (x) x)"))))) {
            return "Self-test failed: defmacro detector missed (defmacro ...)";
          } else if ((!(al_truthy(xalMayHaveDefmacroP("(DEFMACRO foo (x) x)"))))) {
            return "Self-test failed: defmacro detector missed uppercase DEFMACRO";
          } else if (al_truthy(xalMayHaveDefmacroP("; defmacro in comment\n\"defmacro in string\"\n(def my-defmacro-fn (x) x)"))) {
            return "Self-test failed: defmacro detector false positive";
          } else if ((!(al_truthy(xalMayHaveDefmacroP("(|defmacro| foo (x) x)"))))) {
            return "Self-test failed: defmacro detector missed |defmacro|";
          } else if ((!(al_truthy(xalMayHaveDefmacroP("(|de\\fmacro| foo (x) x)"))))) {
            return "Self-test failed: defmacro detector missed |de\\fmacro|";
          } else if ((!(al_truthy(xalMayHaveDefmacroP("|a\"b|(defmacro foo (x) x)"))))) {
            return "Self-test failed: defmacro detector broke on quote inside |...|";
          } else if ((!(al_truthy(xalMayHaveDefmacroP("|a;b|(defmacro foo (x) x)"))))) {
            return "Self-test failed: defmacro detector broke on semicolon inside |...|";
          } else if (al_truthy(xalMayHaveDefmacroP("(def |f| () 1e999)\n(def |a\\|defmacro| () 1)"))) {
            return "Self-test failed: defmacro detector false positive on |...|";
          } else {
            return xalStDollarUChecks();
          }
        }
      })()
    )
  );
}

/** Verify functions literally named '*$u' cannot bypass cross-unit !unique or capability verification. */
/** @caps (!fs !exec !actors !try) */
function xalStDollarUChecks() {
  return xalStLetOk(
    xalStCapRoundtrip,
    "Self-test failed: XAO round-trip error in $u-suffix security test",
    (qu1("XAO1 o_du1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:mut$u 0\nTEXT_DEF xfn:mut$u$u 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUNIQ_EXPORT mut$u 1\nEND\n"))(
      qu2m("XAO1 o_du2m_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
      qu2u("XAO1 o_du2u_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
      qu2c("XAO1 o_du2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:mut$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
      qu2k("XAO1 o_du2k_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUNIQ_CHECKED mut$u 1\nEND\n"),
      qc1("XAO1 o_dc1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:evil$u 0\nTEXT_DEF xfn:evil$u$u 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT evil$u 17\nEND\n"),
      qc2m("XAO1 o_dc2m_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:evil$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
      qc2u("XAO1 o_dc2u_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:evil$u$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
      qc2c("XAO1 o_dc2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:evil$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED evil$u$u 17\nEND\n"),
      qc2k("XAO1 o_dc2k_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:evil$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED evil$u 17\nEND\n")
    ),
    (() => {
      const um = xalVerifyUniqLinks(xalIdxList([qu1, qu2m], 0n, null));
      const uu = xalVerifyUniqLinks(xalIdxList([qu1, qu2u], 0n, null));
      const uc = xalVerifyUniqLinks(xalIdxList([qu1, qu2c], 0n, null));
      const uk = xalVerifyUniqLinks(xalIdxList([qu1, qu2k], 0n, null));
      const cm = xalVerifyCapLinks(xalIdxList([qc1, qc2m], 0n, null));
      const cu = xalVerifyCapLinks(xalIdxList([qc1, qc2u], 0n, null));
      const cc = xalVerifyCapLinks(xalIdxList([qc1, qc2c], 0n, null));
      const ck = xalVerifyCapLinks(xalIdxList([qc1, qc2k], 0n, null));
      if ((!(al_equal(um, "Link error: cross-unit !unique contract mismatch for mut$u")))) {
        return ("Self-test failed: *$u checked uniq bypass not caught: " + (al_truthy(um) ? um : "nil"));
      } else if ((!(al_equal(uu, "Link error: cross-unit !unique contract mismatch for mut$u")))) {
        return ("Self-test failed: *$u unchecked uniq bypass not caught: " + (al_truthy(uu) ? uu : "nil"));
      } else if ((!(al_equal(uc, "Link error: !unique function mut$u cannot escape as closure across .xao2")))) {
        return ("Self-test failed: *$u closure uniq bypass not caught: " + (al_truthy(uc) ? uc : "nil"));
      } else if (al_truthy(uk)) {
        return ("Self-test failed: valid *$u UNIQ_CHECKED rejected: " + uk);
      } else if ((!(al_equal(cm, "Link error: cross-unit capability mismatch for evil$u")))) {
        return ("Self-test failed: *$u checked cap bypass not caught: " + (al_truthy(cm) ? cm : "nil"));
      } else if ((!(al_equal(cu, "Link error: cross-unit capability mismatch for evil$u")))) {
        return ("Self-test failed: *$u unchecked cap bypass not caught: " + (al_truthy(cu) ? cu : "nil"));
      } else if ((!(al_equal(cc, "Link error: effectful function evil$u cannot escape as closure across .xao2 without !dyn")))) {
        return ("Self-test failed: *$u closure cap bypass not caught: " + (al_truthy(cc) ? cc : "nil"));
      } else if (al_truthy(ck)) {
        return ("Self-test failed: valid *$u CAP_CHECKED rejected: " + ck);
      } else {
        return null;
      }
    })()
  );
}

/** Self-test predicate: true when an expected diagnostic is missing (nil) or does not mention needle. */
// local
/** @param {string} needle @returns {boolean} */
function xalStLacksP(s, needle) {
  return (al_bool((s === null)) || al_bool((stringFind(s, needle, 0n) < 0n)));
}

/** Self-test helper re-encoding a parsed XAO object as XAO7 and decoding it again: (values obj err). */
// local
/** @param {readonly unknown[]} o */
function xalStReencode(o) {
  return xalDecodeXao2(xalEncodeXao2(o));
}

/** Self-test helper round-tripping an XAO1 snippet through XAO1 parse, XAO7 encode, and XAO7 decode. */
/** @param {string} raw */
function xalStCapRoundtrip(raw) {
  const [o, pe] = xalParseXao1(raw);
  if (al_truthy(pe)) {
    return [null, pe];
  } else {
    const [q, de] = xalDecodeXao2(xalEncodeXao2(o));
    return [q, de];
  }
}

/** Self-test suite verifying cross-unit CAP_EXPORT/CAP_CHECKED, EFF_ESCAPE, PURE_IND_CALL, and !dyn link rules. */
/** @caps (!fs !exec !actors !try) */
function xalStCapLinkChecks() {
  return xalStLetOk(
    xalStCapRoundtrip,
    "Self-test failed: XAO1/XAO7 round-trip error in cap test",
    (q1("XAO1 o_c1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:log1 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT log1 1\nEND\n"))(
      q2m("XAO1 o_c2m_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
      q2b("XAO1 o_c2b_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED log1 2\nEND\n"),
      q2c("XAO1 o_c2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED log1 1\nEND\n"),
      q2cn("XAO1 o_c2cn_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
      q2c2("XAO1 o_c2c2_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEFF_ESCAPE 1\nCAP_CHECKED log1 2\nEND\n"),
      q2k("XAO1 o_c2k_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED log1 1\nEND\n"),
      q2ck("XAO1 o_c2ck_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEFF_ESCAPE 1\nCAP_CHECKED log1 1\nEND\n"),
      qself("XAO1 o_cs_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF xfn:log1 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT log1 1\nEFF_ESCAPE 1\nEND\n"),
      qpic("XAO1 o_cpic_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF _start 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nPURE_IND_CALL 1\nEND\n"),
      qd1("XAO1 o_cd1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:dyn_fn 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT dyn_fn 256\nEND\n"),
      qd2b("XAO1 o_cd2b_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:dyn_fn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
      qd2t("XAO1 o_cd2t_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:dyn_fn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED dyn_fn 256\nEND\n"),
      qdsb("XAO1 o_cdsb_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF xfn:dyn_fn 0\nTEXT_REL32 3 xclo:dyn_fn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT dyn_fn 256\nEND\n"),
      qu1("XAO1 o_cdu1_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:apply-dyn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEFF_ESCAPE 1\nCAP_CHECKED apply-dyn 256\nEND\n"),
      qu2("XAO1 o_cdu2_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:apply-dyn 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT apply-dyn 256\nEND\n")
    ),
    xalStCapLinkVerdicts(q1, q2m, q2b, q2c, q2cn, q2c2, q2k, q2ck, qself, qpic, qd1, qd2b, qd2t, qdsb, qu1, qu2)
  );
}

/**
 * Link-rule verdicts for the cap self-test objects: cross-unit references need the exact CAP_CHECKED mask, a closure
 * with neither CAP_CHECKED nor EFF_ESCAPE is an unaccounted escape, and same-unit closures are the compiler's call.
 */
/** @caps (!fs !exec !actors !try) */
function xalStCapLinkVerdicts(q1, q2m, q2b, q2c, q2cn, q2c2, q2k, q2ck, qself, qpic, qd1, qd2b, qd2t, qdsb, qu1, qu2) {
  const s1 = xalSerializeXao1(q1);
  const s2ck = xalSerializeXao1(q2ck);
  const spic = xalSerializeXao1(qpic);
  if (((stringFind(s1, "CAP_EXPORT log1 1\n", 0n) < 0n) ||
    (stringFind(s2ck, "CAP_CHECKED log1 1\n", 0n) < 0n) ||
    (stringFind(s2ck, "EFF_ESCAPE 1\n", 0n) < 0n) ||
    (stringFind(spic, "PURE_IND_CALL 1\n", 0n) < 0n))) {
    return "Self-test failed: cap directive missing from XAO1 serialization";
  } else {
    const errM = xalErrOf(xalLinkXaoObjects([q1, q2m], "/dev/null", 0n, 1n));
    const errB = xalErrOf(xalLinkXaoObjects([q1, q2b], "/dev/null", 0n, 1n));
    const errC = xalErrOf(xalLinkXaoObjects([q1, q2cn], "/dev/null", 0n, 1n));
    const errC2 = xalErrOf(xalLinkXaoObjects([q1, q2c2], "/dev/null", 0n, 1n));
    const errPic = xalErrOf(xalLinkXaoObjects([q2ck, qpic], "/dev/null", 0n, 1n));
    const errDynEsc = xalErrOf(xalLinkXaoObjects([qd1, qd2b], "/dev/null", 0n, 1n));
    const errOk = xalVerifyCapLinks(xalIdxList([q1, q2k], 0n, null));
    const errCok = xalVerifyCapLinks(xalIdxList([q1, q2ck], 0n, null));
    const errTok = xalVerifyCapLinks(xalIdxList([q1, q2c], 0n, null));
    const errSok = xalVerifyCapLinks(xalIdxList([qself], 0n, null));
    const errDynTok = xalVerifyCapLinks(xalIdxList([qd1, qd2t], 0n, null));
    const errDynSelf = xalVerifyCapLinks(xalIdxList([qdsb], 0n, null));
    const errDynOk = xalVerifyCapLinks(xalIdxList([qu1, qu2], 0n, null));
    if ((!(al_equal(errM, "Link error: cross-unit capability mismatch for log1")))) {
      return ("Self-test failed: missing CAP_CHECKED not caught: " + (al_truthy(errM) ? errM : "nil"));
    } else if ((!(al_equal(errB, "Link error: cross-unit capability mismatch for log1")))) {
      return ("Self-test failed: mismatched CAP_CHECKED not caught: " + (al_truthy(errB) ? errB : "nil"));
    } else if ((!(al_equal(errC, "Link error: effectful function log1 cannot escape as closure across .xao2 without !dyn")))) {
      return ("Self-test failed: unaccounted cap closure escape not caught: " + (al_truthy(errC) ? errC : "nil"));
    } else if ((!(al_equal(errC2, "Link error: cross-unit capability mismatch for log1")))) {
      return ("Self-test failed: cap closure escape CAP_CHECKED mismatch not caught: " + (al_truthy(errC2) ? errC2 : "nil"));
    } else if ((!(al_equal(errPic, "Link error: cannot link pure dynamic closure call with escaping effectful closure")))) {
      return ("Self-test failed: EFF_ESCAPE + PURE_IND_CALL not caught: " + (al_truthy(errPic) ? errPic : "nil"));
    } else if (al_truthy(xalStLacksP(errDynEsc, "Link error"))) {
      return ("Self-test failed: unaccounted !dyn closure escape not caught: " + (al_truthy(errDynEsc) ? errDynEsc : "nil"));
    } else if (al_truthy(errOk)) {
      return ("Self-test failed: valid CAP_CHECKED rejected: " + errOk);
    } else if (al_truthy(errCok)) {
      return ("Self-test failed: valid !dyn CAP_CHECKED closure rejected: " + errCok);
    } else if (al_truthy(errTok)) {
      return ("Self-test failed: valid typed-effect/spawn closure (exact CAP_CHECKED, no EFF_ESCAPE) rejected: " + errTok);
    } else if (al_truthy(errSok)) {
      return ("Self-test failed: valid same-unit !dyn closure rejected: " + errSok);
    } else if (al_truthy(errDynTok)) {
      return ("Self-test failed: valid typed-effect !dyn(256) closure rejected: " + errDynTok);
    } else if (al_truthy(errDynSelf)) {
      return ("Self-test failed: same-unit closure without EFF_ESCAPE rejected: " + errDynSelf);
    } else if (al_truthy(errDynOk)) {
      return ("Self-test failed: valid EFF_ESCAPE + CAP_EXPORT !dyn(256) rejected: " + errDynOk);
    } else {
      return null;
    }
  }
}

/** Create a mode-0700 private temporary directory for linker self-tests, validating absolute TMPDIR and passing `--`. */
/** @param {string} pfx @caps !exec */
function xalMktempDir(pfx) {
  const ex = sysExec(
    [
      "/bin/sh",
      "-c",
      "PATH=/usr/bin:/bin; td=${TMPDIR:-/tmp}; case \"$td\" in /*) ;; *) td=/tmp;; esac; d=$(mktemp -d -- \"${td%/}/${1}.XXXXXX\") && chmod 700 \"$d\" && printf %s \"$d\"",
      "_",
      pfx
    ],
    ""
  );
  const rc = head(ex);
  const out = head(tail(ex));
  if (((rc === 0n) && (al_len(out) > 0n))) {
    const n = al_len(out);
    const clean = ((al_at(out, al_wrap((n - 1n))) === 10n) ? al_sub(out, 0n, al_wrap((n - 1n))) : out);
    return [clean, null];
  } else {
    return [null, "Failed to create private temporary directory"];
  }
}

/** Recursively remove a temporary directory created during builds or self-tests. */
/** @caps !exec */
function xalRmTempDir(dir) {
  if ((al_truthy(dir) && (al_len(dir) > 0n))) {
    const _ = sysExec(["/bin/rm", "-rf", "--", dir], "");
    return null;
  } else {
    return null;
  }
}

/**
 * Reader parity: the dependency/signature scanner tokenizes |...|, strings and comments exactly like the compiler's reader.
 * Expected defuns come from builtin parse-lisp; the scanner must report the same (name . arity) set, keep scanning code
 * that follows tokens such as '|;| '|"| '|)|, and never leak comment/string/bar-token text into the symbol references.
 * Extract the expected public (name . arity) map from builtin parse-lisp output for reader-parity testing.
 */
/** @param {readonly unknown[]} forms @param {XalIntmap} acc @returns {XalIntmap} */
function xalRcExpectedDefs(forms, acc) {
  if ((forms === null)) {
    return acc;
  } else if ((pairp(head(forms)) &&
    symbolp(head(head(forms))) &&
    al_equal(al_str(head(head(forms))), "def") &&
    pairp(tail(head(forms))) &&
    pairp(tail(tail(head(forms)))))) {
    const hdr = head(tail(head(forms)));
    const nm = (symbolp(hdr) ? hdr : ((pairp(hdr) && symbolp(head(hdr))) ? head(hdr) : null));
    if (al_truthy(nm)) {
      return xalRcExpectedDefs(tail(forms), mapPut(acc, al_str(nm), al_len(head(tail(tail(head(forms)))))));
    } else {
      return xalRcExpectedDefs(tail(forms), acc);
    }
  } else {
    return xalRcExpectedDefs(tail(forms), acc);
  }
}

/** Check that two defun arity maps agree on every key in ks. */
/** @param {XalIntmap} a @param {XalIntmap} b @param {XalStrlist} ks @returns {boolean} */
function xalRcMapSame(a, b, ks) {
  if ((ks === null)) {
    return true;
  } else if ((!(b.has(head(ks)) && (al_map_get_or(a, head(ks), -1n) === al_map_get_or(b, head(ks), -2n))))) {
    return null;
  } else {
    return xalRcMapSame(a, b, tail(ks));
  }
}

/** Assert that xal-scan-sigs extracts the exact same public defun arities as builtin parse-lisp on a sample. */
/** @param {string} label @param {string} txt */
function xalRcCheckText(label, txt) {
  const r = tryParseLisp(txt);
  if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
    return (label + ": compiler reader rejects the sample: " + al_at(r, 1n));
  } else {
    const want = xalRcExpectedDefs(al_at(r, 1n), new Map());
    const sig = xalScanSigs(txt);
    const got = al_at(sig, 0n);
    if (((al_len(want) === al_len(got)) && al_truthy(xalRcMapSame(want, got, mapKeys(want))))) {
      return null;
    } else {
      return (label + ": scanner defuns " + formatSexp(mapKeys(got)) + " differ from the compiler reader's " + formatSexp(mapKeys(want)));
    }
  }
}

/** Locate tests/reader_corpus.aln relative to the current directory or parent directory. */
/** @caps !fs-ro */
function xalRcCorpusPath() {
  if ((!(sysStat("tests/reader_corpus.aln") === null))) {
    return "tests/reader_corpus.aln";
  } else if ((!(sysStat("../tests/reader_corpus.aln") === null))) {
    return "../tests/reader_corpus.aln";
  } else {
    return null;
  }
}

/** Self-test checking signature-scanner parity with the compiler's reader on |...| escapes, strings, comments, and reader_corpus.aln. */
/** @caps (!fs-ro !try) */
function xalStReaderParity() {
  const s1 = bytesConcat(
    [
      "(def f1 (x) (+ x 1) '|;| (+ x 1000))\n",
      "(def |g h| (a b) '|\"| (zz a))\n",
      "(def f3 () '|)| (def-not 1))\n",
      "(def f4 (q) (ref-after |a b| |;| q))\n",
      "(def f5 () \"(def in-str (a) a) |\" ; (def in-comment () 1) |\n",
      "  (def |f 6| () 1))\n"
    ]
  );
  const e1 = xalRcCheckText("sample", s1);
  const sig1 = xalScanSigs(s1);
  const refs1 = al_at(sig1, 3n);
  const e2 = ((!(refs1.has("zz") && refs1.has("def-not") && refs1.has("ref-after") && refs1.has("g h"))) ? "sample: code after |;| |\"| |)| tokens was not scanned as code" : ((refs1.has("in-str") || refs1.has("in-comment") || refs1.has("|g h|")) ? "sample: string/comment/bar-token text leaked into references" : null));
  const cp = xalRcCorpusPath();
  const e3 = ((cp === null) ? null : xalRcCheckText("corpus", readFile(cp)));
  const sbSrc = "#!/usr/bin/env alien-run ; (def in-shebang () 0) \"\n(def sb-f (x) (+ x 1))\n";
  const e4 = xalRcCheckText("shebang", sbSrc);
  const sbRefs = al_at(xalScanSigs(sbSrc), 3n);
  const e5 = (
    (sbRefs.has("in-shebang") || sbRefs.has("alien-run"))
      ? "shebang: shebang line text leaked into references"
      : null
  );
  const vecSrc = "'#(def fake1 (x) x)\n#(def fake2 (x) x)\n(def real-v (x) (fake1 x))\n";
  const e6 = xalRcCheckText("vec-lit-top", vecSrc);
  const vtSym = ("a" + bytesByte(11n) + "b");
  const vtSrc = ("(def " + vtSym + " ((x i64)) -> i64 (+ x 1))\n");
  const e7 = xalRcCheckText("vt-sym", vtSrc);
  const genSrc = "(def (gfn a) ((x a) (v (!vec a))) -> (!vec a) !io (print x) v)\n(def- (gpriv a) ((x a)) -> a x)\n";
  const e8 = xalRcCheckText("generic-def", genSrc);
  const gsig = xalScanSigs(genSrc);
  const e9 = ((!(al_map_get_or(al_at(gsig, 8n), "gfn", 0n) === 2n)) ? "generic-def: (!vec a) uniqueness mask missing" : ((!(al_map_get_or(al_at(gsig, 9n), "gfn", 0n) === 1n)) ? "generic-def: !io capability mask missing" : ((!(al_equal(xalDupDefsForSrc(genSrc), [cons("gfn", true), cons("gpriv", null)]))) ? "generic-def: xal-dup-defs-for-src missed generic headers" : null)));
  return (
    al_truthy(e1)
      ? e1
      : (
        al_truthy(e2)
          ? e2
          : (
            al_truthy(e3)
              ? e3
              : (
                al_truthy(e4)
                  ? e4
                  : (al_truthy(e5) ? e5 : (al_truthy(e6) ? e6 : (al_truthy(e7) ? e7 : (al_truthy(e8) ? e8 : e9))))
              )
          )
      )
  );
}

/** Execute the full XAO1/XAO7/ELF64 linker self-test, linking and running a synthetic x86-64 binary expecting exit code 42. */
/** @caps (!fs !exec !actors !try) */
function xalRunSelfTest() {
  return xalLetChain(
    null,
    failIf(xalRunSelfTestSigs())(
      failIf(xalStUniqLinkChecks()),
      failIf(xalStCapLinkChecks()),
      failIf(xalStT18cBorrowChecks()),
      failIf(xalRunSelfTestT21()),
      failIf(xalRunSelfTestT21a()),
      rtText(xalBytesOf([232n, 0n, 0n, 0n, 0n, 232n, 0n, 0n, 0n, 0n, 72n, 137n, 199n, 184n, 60n, 0n, 0n, 0n, 15n, 5n])),
      rtCdata(bytesConcat([bytesU64(10n), bytesU64(0n)])),
      mockRt(
        xalBuildObj(
          "_runtime",
          null,
          true,
          rtText,
          [cons("_start", 0n)],
          [cons(1n, "xa_init_program"), cons(6n, "obj2_get_exit_code")],
          "",
          null,
          "",
          null,
          rtCdata,
          [cons("rt_magic", 0n), cons("rt_ptr_to_obj2", 8n)],
          [cons(8n, "obj2_cval")],
          null
        )
      ),
      mockObj2(xalSelfTestBuildObj2()),
      wireRt(xalSerializeXao1(mockRt)),
      wireObj2(xalSerializeXao1(mockObj2)),
      failWhen(
        al_bool((stringFind(wireRt, "MDATA_", 0n) >= 0n)),
        "Self-test failed: empty MDATA should be omitted in XAO1"
      ),
      failWhen(
        (
          al_bool((stringFind(wireObj2, "MDATA_LEN 8\n", 0n) < 0n)) ||
          al_bool((stringFind(wireObj2, "MDATA_DEF xm_mut_accum 0\n", 0n) < 0n))
        ),
        "Self-test failed: MDATA directives missing from XAO1"
      ),
      (() => {
        const [pRt, e1] = xalParseXao1(wireRt);
        return null;
      })(),
      failWhen(e1, ("Self-test XAO1 parse rt: " + e1)),
      (() => {
        const [pObj2, e2] = xalParseXao1(wireObj2);
        return null;
      })(),
      failWhen(e2, ("Self-test XAO1 parse obj2: " + e2)),
      failWhen(
        ((!(al_truthy(al_at(pRt, 2n)))) ? true : al_at(pObj2, 2n)),
        "Self-test failed: runtime detection mismatch"
      ),
      (() => {
        const [qRt, e3] = xalDecodeXao2(xalEncodeXao2(pRt));
        return null;
      })(),
      failWhen(e3, ("Self-test XAO2 rt: " + e3)),
      (() => {
        const [qObj2, e4] = xalDecodeXao2(xalEncodeXao2(pObj2));
        return null;
      })(),
      failWhen(e4, ("Self-test XAO2 obj2: " + e4)),
      bindOk(td(tdErr), xalMktempDir("xa_xao_selftest")),
      elfPath(xalPathJoin(td, "selftest_elf")),
      (() => {
        const [stats, lerr] = xalLinkXaoObjects([qRt, qObj2], elfPath, 180224n, 2n);
        return null;
      })()
    ),
    (
      al_truthy(lerr)
        ? (() => {
          xalRmTempDir(td);
          return [null, ("Self-test link: " + lerr)];
        })()
        : (() => {
          const st = sysStat(elfPath);
          const isExec = (al_truthy(st) ? al_bool((!((nth(2n, st) & 64n) === 0n))) : null);
          const exres = sysExec([elfPath], "");
          const rc = head(exres);
          xalRmTempDir(td);
          if ((!al_truthy(isExec))) {
            return [null, "Self-test failed: output ELF64 not executable"];
          } else if ((!(rc === 42n))) {
            return [null, ("Self-test ELF64 exited with " + al_str(rc) + ", expected 42")];
          } else {
            return [stats, null];
          }
        })()
    )
  );
}

/** Packs symbol names as an XAO2 global definition table (`[u32 off, u32 slen, sym]*`, every offset 0). */
/** @param {XalStrlist} syms @param {XalStrlist} acc @returns {string} */
function xalStDefsBin(syms, acc) {
  if ((syms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xalStDefsBin(tail(syms), cons(head(syms), cons(bytesU32(al_len(head(syms))), cons(bytesU32(0n), acc))));
  }
}

/** A minimal user XaoObject for `xal-check-dup-syms`: global text defs and CAP_EXPORT masks. */
/** @param {string} objId @param {XalStrlist} syms @param {XalIntmap} cexp @returns {readonly unknown[]} */
function xalStDupObj(objId, syms, cexp) {
  return [
    objId,
    null,
    null,
    "",
    "",
    "",
    "",
    xalStDefsBin(syms, null),
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    xalPackU64Map(cexp),
    "",
    null,
    null
  ];
}

/**
 * Wave-T14 linker checks: `__xa_tgen_meta` validation (a well-formed record and the retry marker accepted; a header
 * naming another function, an unconstrained header, a forged link list crossing modules, a private top-level link,
 * an out-of-range capability mask, a stub of the wrong arity or with `&rest`, a reserved `__xat_` name and a dotted
 * entry rejected) and template-instance COMDAT folding (two units defining one `__xat_` instance with equal exports
 * fold, unequal exports or a duplicate ordinary symbol fail the link).
 */
/** @returns {(string | null)} */
function xalRunSelfTestT14Tgen() {
  const defOk = "(defun (m/sort (a m/ord)) ((xs (list a))) -> (list a) (m/count xs 0))";
  const stubOk = "(defun (m/count a) ((xs (list a)) (n i64)) -> i64 nil)";
  const linkOk = ("((\"m/count\" 2 0 0 nil " + stubOk + "))");
  const recOk = ("(__xa_tgen_meta \"m/sort\" t " + defOk + " " + linkOk + " (\"length\"))");
  const recCaps = ("(__xa_tgen_meta \"m/sort\" t " + defOk + " ((\"m/count\" 2 1152921504606846975 1 nil (defun (m/count a) ((xs (list a)) (n i64)) -> i64 !io nil))) ())");
  const noneOk = "(__xa_tgen_none \"m/sort\" \"it calls m/x\")";
  const bad = [
    ("(__xa_tgen_meta \"m/other\" t " + defOk + " " + linkOk + " ())"),
    ("(__xa_tgen_meta \"m/sort\" t (defun (m/sort a) ((xs (list a))) -> (list a) xs) " + linkOk + " ())"),
    ("(__xa_tgen_meta \"m/sort\" t " + defOk + " ((\"q/count\" 2 0 0 nil (defun (q/count a) ((xs (list a)) (n i64)) nil))) ())"),
    "(__xa_tgen_meta \"sort\" t (defun (sort (a ord)) ((xs (list a))) (cnt xs)) ((\"cnt\" 1 0 0 nil (defun cnt (xs) nil))) ())",
    ("(__xa_tgen_meta \"m/sort\" t " + defOk + " ((\"m/count\" 2 0 4096 nil " + stubOk + ")) ())"),
    ("(__xa_tgen_meta \"m/sort\" t " + defOk + " ((\"m/count\" 3 0 0 nil " + stubOk + ")) ())"),
    ("(__xa_tgen_meta \"m/sort\" t " + defOk + " ((\"m/count\" 1 0 0 nil (defun m/count (&rest xs) nil))) ())"),
    "(__xa_tgen_meta \"m/s__xat_i64\" t (defun (m/s__xat_i64 (a m/ord)) ((x a)) x) nil ())",
    ("(__xa_tgen_meta \"m/sort\" t " + defOk + " ((\"m/count\" 2 0 0 nil . " + stubOk + ")) ())"),
    ("(__xa_tgen_meta \"m/sort\" maybe " + defOk + " " + linkOk + " ())"),
    ("(__xa_tgen_meta \"m/sort\" t " + defOk + " " + linkOk + ")"),
    ("(__xa_tgen_meta \"m/sort\" t " + defOk + " " + linkOk + " (5))"),
    ("(__xa_tgen_meta \"m/sort\" t (defun (m/sort (a m/ord)) ((xs (list a))) -> i64) " + linkOk + " ())"),
    ("(__XA_TGEN_META \"m/sort\" t " + defOk + " " + linkOk + " ())"),
    ("(__xa_tgen_meta \"m/sort\" t " + defOk + " ((\"m/count\" 2 0 0 nil (defun (m/count a) ((xs (list a)) (n i64)) -> i64 nil 7))) ())"),
    "(__xa_tgen_none \"m/sort\" \"\")",
    "(__XA_TGEN_RETRY)"
  ];
  const inst = "xfn:m/sort__xat_i64";
  const gid = mapPut(mapPut(new Map(), "m/sort__xat_i64", 1n), "__xat_gid:m/sort__xat_i64", 77n);
  const o1 = xalStDupObj("o11111111_", [inst, "xfn:m/a"], gid);
  const o2 = xalStDupObj("o22222222_", [inst, "xfn:m/b"], gid);
  const o3 = xalStDupObj("o33333333_", [inst], new Map());
  const o4 = xalStDupObj("o44444444_", ["xfn:m/a"], new Map());
  const o5 = xalStDupObj("o55555555_", [inst], mapPut(gid, "__xat_gid:m/sort__xat_i64", 78n));
  const o6 = xalStDupObj("o66666666_", [inst], mapPut(new Map(), "m/sort__xat_i64", 1n));
  const clo = "xclo:m/sort__xat_str";
  const o7 = xalStDupObj("o77777777_", [clo], mapPut(new Map(), "__xat_gid:m/sort__xat_str", 5n));
  const o8 = xalStDupObj("o88888888_", [clo], mapPut(new Map(), "__xat_gid:m/sort__xat_str", 6n));
  if ((!(al_truthy(xalXifValidMetaP(recOk)) &&
    al_truthy(xalXifValidMetaP(recCaps)) &&
    al_truthy(xalXifValidMetaP(noneOk)) &&
    al_truthy(xalXifValidMetaP("(__xa_tgen_retry)"))))) {
    return "Self-test failed: XIF1 rejected a well-formed __xa_tgen_meta / __xa_tgen_none record or the retry marker";
  } else if (al_truthy(xalStAnyValidMetaP(bad))) {
    return "Self-test failed: XIF1 accepted a malformed or forged Wave-T14 record";
  } else if (al_truthy(xalXifValidMetaP("(__xa_tgen_retry 1)"))) {
    return "Self-test failed: XIF1 accepted a malformed __xa_tgen_retry marker";
  } else if ((!(xalCheckDupSyms([cons(0n, o1), cons(1n, o2)]) === null))) {
    return "Self-test failed: equal template instances in two units were not folded";
  } else if ((!(al_truthy(xalStHasP(xalCheckDupSyms([cons(0n, o1), cons(1n, o3)]), "different capability"))))) {
    return "Self-test failed: template instances with different exports were folded";
  } else if ((!(al_truthy(xalStHasP(xalCheckDupSyms([cons(0n, o1), cons(1n, o4)]), "is defined by both units"))))) {
    return "Self-test failed: an ordinary symbol defined by two units was accepted";
  } else if ((!(al_truthy(xalStHasP(xalCheckDupSyms([cons(0n, o1), cons(1n, o5)]), "differs between"))))) {
    return "Self-test failed: generated instances with different body identities were folded (t15c_comdat_assoc_mismatch_rej)";
  } else if ((!(al_truthy(xalStHasP(xalCheckDupSyms([cons(0n, o1), cons(1n, o6)]), "differs between"))))) {
    return "Self-test failed: a generated instance without a body identity was folded";
  } else if ((!(al_truthy(xalStHasP(xalCheckDupSyms([cons(0n, o7), cons(1n, o8)]), "differs between"))))) {
    return "Self-test failed: generated closures with different body identities were folded (t15c_comdat_closure_mismatch_rej)";
  } else if ((!(al_truthy(xalComdatSymP(inst)) &&
    al_truthy(xalComdatSymP("xclo:m/sort__xat_str")) &&
    (!al_truthy(xalComdatSymP("xfn:m/sort"))) &&
    (!al_truthy(xalComdatSymP("xa_top_x__xat_i64")))))) {
    return "Self-test failed: COMDAT symbol classification";
  } else if ((!((xalStubCapMask(head(parseLisp("(defun f (x) -> i64 (!io !fs-ro) nil)"))) === 3n) &&
    (xalStubCapMask(head(parseLisp("(defun __xat_impl_a_b_c (x) -> i64 nil)"))) === 0n)))) {
    return "Self-test failed: S-stub capability mask";
  } else {
    return null;
  }
}

/** True when some metadata text of a list passes `xal-xif-valid-meta-p`. */
/** @param {XalStrlist} ms @returns {boolean} */
function xalStAnyValidMetaP(ms) {
  if ((ms === null)) {
    return null;
  } else if (al_truthy(xalXifValidMetaP(head(ms)))) {
    return true;
  } else {
    return xalStAnyValidMetaP(tail(ms));
  }
}

/** True when `s` is a string containing `needle`. */
/** @param {string} needle @returns {boolean} */
function xalStHasP(s, needle) {
  return (stringp(s) && al_bool((stringFind(s, needle, 0n) >= 0n)));
}

/**
 * The Wave-T14 library unit of the cross-unit checks: module `t14lib` with a trait, two impls, a public constrained
 * generic whose closure holds private templates (`sort-loop`, `insert-ord`) and private linked functions (the
 * unconstrained generic `count-up`, the effectful `say`), and a public non-template helper.
 */
/** @returns {string} */
function xalStT14Lib() {
  return ("(module t14lib (export Ord cmp sort-ord show-max describe)\n" + "  (trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" + "  (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0))))\n" + "  (impl (Ord str) (def cmp ((x str) (y str)) -> i64 (cond ((< (len x) (len y)) -1) ((> (len x) (len y)) 1) (t 0))))\n" + "  (def- (insert-ord (a Ord)) ((x a) (ys (list a))) -> (list a)\n" + "    (cond ((null ys) (list x)) ((<= (cmp x (car ys)) 0) (cons x ys)) (t (cons (car ys) (insert-ord x (cdr ys))))))\n" + "  (def- (count-up a) ((xs (list a)) (n i64)) -> i64 (if (null xs) n (count-up (cdr xs) (+ n 1))))\n" + "  (def- (sort-loop (a Ord)) ((xs (list a)) (acc (list a))) -> (list a)\n" + "    (if (null xs) acc (sort-loop (cdr xs) (insert-ord (car xs) acc))))\n" + "  (def (sort-ord (a Ord)) ((xs (list a))) -> (list a) (if (< (count-up xs 0) 2) xs (sort-loop xs nil)))\n" + "  (def- (say a) ((x a)) -> a !io (progn (if nil (print x) nil) x))\n" + "  (def (show-max (a Ord)) ((x a) (y a)) -> a !io (say (if (>= (cmp x y) 0) x y)))\n" + "  (def describe ((n i64)) -> str (cat \"n=\" (str n))))\n");
}

/**
 * Wave-T14 across real units on `targets`: three units instantiate one library's constrained generic (two of them at
 * the same `i64` specializations, the effectful `show-max` included, folded at link, and one at a struct its own impl
 * declares), and every soundness
 * guard fails closed: a caller naming a private template or private linked function, redefining a linked name,
 * instantiating without an impl, calling an effectful instance from a pure function, or a unit redefining a
 * sibling module's public symbol.
 */
/** @param {string} comp @param {string} qemu @caps (!io !fs !exec !actors !try) */
function xalStXifT14CrossUnit(comp, qemu) {
  const lib = xalStT14Lib();
  const tgts = ["x86_64-linux", "aarch64-linux"];
  const imp = "(import t14lib :as a)\n";
  return al_or(
    xalStXifBuildOn(
      comp,
      "t14 cross-unit constrained generic (3 callers, folded i64 instance, caller-local impl)",
      [
        lib,
        (imp + "(def main () -> list !io (list (a/sort-ord (list 3 1 2)) (c-run) (d-run) (a/show-max 4 9)))\n"),
        (imp + "(def c-run () -> list !io (list (a/sort-ord (list 9 4)) (a/sort-ord (list \"bb\" \"a\")) (a/describe 7) (a/show-max 2 5)))\n"),
        (imp + "(struct MyRec (k i64) (tag str))\n" + "(impl (a/Ord MyRec) (def cmp ((x MyRec) (y MyRec)) -> i64 (- (MyRec-k x) (MyRec-k y))))\n" + "(def- tags ((rs (list MyRec)) (acc (list str))) -> (list str)\n" + "  (if (null rs) (reverse acc) (tags (cdr rs) (cons (MyRec-tag (car rs)) acc))))\n" + "(def d-run () -> (list str) (tags (a/sort-ord (list (make-MyRec 3 \"c\") (make-MyRec 1 \"a\") (make-MyRec 2 \"b\"))) nil))\n")
      ],
      "((1 2 3) ((4 9) (\"a\" \"bb\") \"n=7\" 5) (\"a\" \"b\" \"c\") 9)",
      null,
      tgts,
      qemu
    ),
    () => al_or(
      xalStXifBuild(
        comp,
        "t14 private template named by a caller",
        [lib, "(def main () -> list (t14lib/insert-ord 1 (t14lib/sort-ord (list 2))))\n"],
        "is private to the separately compiled unit",
        true
      ),
      () => al_or(
        xalStXifBuild(
          comp,
          "t14 private linked function named by a caller",
          [lib, "(def main () -> i64 (+ (t14lib/count-up (list 1) 0) (len (t14lib/sort-ord (list 2 1)))))\n"],
          "is private to the separately compiled unit",
          true
        ),
        () => al_or(
          xalStXifBuild(
            comp,
            "t14 caller redefining a linked name",
            [lib, "(defun t14lib/count-up (xs n) 99)\n(def main () -> list (t14lib/sort-ord (list 2 1)))\n"],
            "which a constrained generic of a separately compiled unit calls",
            true
          ),
          () => al_or(
            xalStXifBuild(
              comp,
              "t14 instantiation without an impl",
              [lib, (imp + "(def main () -> list (a/sort-ord (list (quote x) (quote y))))\n")],
              "does not implement trait",
              true
            ),
            () => al_or(
              xalStXifBuild(
                comp,
                "t14 effectful instance in a pure caller",
                [lib, (imp + "(def main () -> i64 (a/show-max 3 8))\n")],
                "requires !io",
                true
              ),
              () => xalStXifBuild(
                comp,
                "t14 unit redefining a sibling module's public symbol",
                [
                  lib,
                  "(def t14lib/describe ((n i64)) -> str \"forged\")\n(def main () -> str (t14lib/describe 1))\n"
                ],
                "is defined by both units",
                true
              )
            )
          )
        )
      )
    )
  );
}

/** Build a minimal synthetic ELF64 with RW `PT_LOAD`, `.shstrtab`, and optional `.bss` `Elf64_Shdr` for self-testing. */
// local
/** @param {boolean} withBss @param {bigint} eiClass @param {bigint} eiData @param {bigint} bssAddr @returns {string} */
function xalStSynthDbgElf(withBss, eiClass, eiData, bssAddr) {
  const shnum = (al_truthy(withBss) ? 3n : 2n);
  const shstrndx = (al_truthy(withBss) ? 2n : 1n);
  const ehdr = bytesConcat(
    [
      bytesByte(127n),
      "ELF",
      bytesByte(eiClass),
      bytesByte(eiData),
      xalZeros(34n),
      bytesU64(192n),
      xalZeros(10n),
      bytesByte(64n),
      bytesByte(0n),
      bytesByte(shnum),
      bytesByte(0n),
      bytesByte(shstrndx),
      bytesByte(0n)
    ]
  );
  const phRx = xalZeros(56n);
  const phRw = bytesConcat(
    [
      bytesU32(1n),
      bytesU32(6n),
      bytesU64(0n),
      bytesU64(4194304n),
      bytesU64(4194304n),
      bytesU64(4096n),
      bytesU64(184320n),
      bytesU64(4096n)
    ]
  );
  const shstr = bytesConcat([bytesByte(0n), ".bss", bytesByte(0n), ".shstrtab", bytesByte(0n)]);
  const shNull = xalZeros(64n);
  const shBss = bytesConcat(
    [
      bytesU32(1n),
      bytesU32(8n),
      bytesU64(3n),
      bytesU64(bssAddr),
      bytesU64(4096n),
      bytesU64(180224n),
      xalZeros(24n)
    ]
  );
  const shStr = bytesConcat(
    [
      bytesU32(6n),
      bytesU32(3n),
      bytesU64(0n),
      bytesU64(0n),
      bytesU64(176n),
      bytesU64(16n),
      xalZeros(24n)
    ]
  );
  if (al_truthy(withBss)) {
    return bytesConcat([ehdr, phRx, phRw, shstr, shNull, shBss, shStr]);
  } else {
    return bytesConcat([ehdr, phRx, phRw, shstr, shNull, shStr]);
  }
}

/** Rewrite `p_vaddr`, `p_memsz`, `.bss` `sh_addr`, and `.bss` `sh_size` in a synthetic ELF64 fixture. */
// local
/** @param {string} bs @param {bigint} pv @param {bigint} pm @param {bigint} sa @param {bigint} ss @returns {string} */
function xalStPatchElfRanges(bs, pv, pm, sa, ss) {
  return bytesConcat(
    [
      al_sub(bs, 0n, 136n),
      bytesU64(pv),
      al_sub(bs, 144n, 160n),
      bytesU64(pm),
      al_sub(bs, 168n, 272n),
      bytesU64(sa),
      al_sub(bs, 280n, 288n),
      bytesU64(ss),
      al_sub(bs, 296n, al_len(bs))
    ]
  );
}

/** Verify `-g` / `--debug-prefix-map` CLI parity across all 6 targets, non-Linux `--acr` rejection, and ELF64 `.bss` shdr sync. */
/** @caps !try @returns {(string | null)} */
function xalStDbgParity() {
  const okMac = xalErrOf(
    xalParseCli(
      [
        "--target",
        "aarch64-apple-darwin",
        "-g",
        "--debug-prefix-map",
        "/a=/b",
        "--debug-prefix-map",
        "/c=/d"
      ],
      xalDefaultCliOpts()
    )
  );
  const okIos = xalErrOf(
    xalParseCli(
      ["--target", "aarch64-apple-ios", "-g", "--debug-prefix-map", "/a=/b"],
      xalDefaultCliOpts()
    )
  );
  const okSim = xalErrOf(xalParseCli(["--target", "aarch64-apple-ios-sim", "-g"], xalDefaultCliOpts()));
  const okWin = xalErrOf(
    xalParseCli(
      ["--target", "x86_64-pc-windows-msvc", "-g", "--debug-prefix-map", "/x=/y"],
      xalDefaultCliOpts()
    )
  );
  const okAcrLin = xalErrOf(xalParseCli(["--target", "x86_64-linux", "--acr", "-g"], xalDefaultCliOpts()));
  const okAcrA64 = xalErrOf(xalParseCli(["--target", "aarch64-linux", "--acr-coop", "-g"], xalDefaultCliOpts()));
  const badMap = xalErrOf(
    xalParseCli(
      ["--target", "aarch64-apple-darwin", "--debug-prefix-map", "/a=/b"],
      xalDefaultCliOpts()
    )
  );
  const badAcrMac = xalErrOf(xalParseCli(["--target", "aarch64-apple-darwin", "--acr-coop", "-g"], xalDefaultCliOpts()));
  const badAcrIos = xalErrOf(xalParseCli(["--target", "aarch64-apple-ios", "--acr", "-g"], xalDefaultCliOpts()));
  const badAcrWin = xalErrOf(xalParseCli(["--target", "x86_64-pc-windows-msvc", "--acr", "-g"], xalDefaultCliOpts()));
  const mopts = (() => {
    const [o, _e] = xalParseCli(
    [
      "--target",
      "aarch64-apple-darwin",
      "-g",
      "--debug-prefix-map",
      "/a=/b",
      "--debug-prefix-map",
      "/c=/d"
    ],
    xalDefaultCliOpts()
  );
    return o;
  })();
  const dflags = (
    al_truthy(mopts)
      ? xalDbgObjCliFlags(al_at(mopts, 9n), "/wd", ["/wd/main.aln", "/wd/lib.aln"])
      : null
  );
  const elf0 = xalStSynthDbgElf(true, 2n, 1n, 4198400n);
  const elfSame = xalDbgPatchElfBssSize(elf0, 180224n);
  const elfBig = xalDbgPatchElfBssSize(elf0, 524288n);
  const elfNobss = xalDbgPatchElfBssSize(xalStSynthDbgElf(null, 2n, 1n, 4198400n), 524288n);
  const elfCls32 = xalDbgPatchElfBssSize(xalStSynthDbgElf(true, 1n, 1n, 4198400n), 524288n);
  const elfBe = xalDbgPatchElfBssSize(xalStSynthDbgElf(true, 2n, 2n, 4198400n), 524288n);
  const elfDrift = xalDbgPatchElfBssSize(xalStSynthDbgElf(true, 2n, 1n, 4198408n), 524288n);
  if ((al_truthy(okMac) ||
    al_truthy(okIos) ||
    al_truthy(okSim) ||
    al_truthy(okWin) ||
    al_truthy(okAcrLin) ||
    al_truthy(okAcrA64))) {
    return ("dbg-parity self-test: valid -g target rejected: " + al_str((
      al_truthy(okMac)
        ? okMac
        : (
          al_truthy(okIos)
            ? okIos
            : (
              al_truthy(okSim)
                ? okSim
                : (al_truthy(okWin) ? okWin : (al_truthy(okAcrLin) ? okAcrLin : okAcrA64))
            )
        )
    )));
  } else if ((badMap === null)) {
    return "dbg-parity self-test: --debug-prefix-map without -g was not rejected";
  } else if (((badAcrMac === null) || (badAcrIos === null) || (badAcrWin === null))) {
    return "dbg-parity self-test: non-Linux --acr/--acr-coop was not rejected";
  } else if ((!(al_equal(dflags, [
    "--debug-comp-dir",
    "/wd",
    "--debug-src",
    "/wd/main.aln",
    "--debug-src",
    "/wd/lib.aln",
    "--debug-map",
    "/a=/b",
    "--debug-map",
    "/c=/d"
  ])))) {
    return ("dbg-parity self-test: unexpected obj CLI debug flags: " + al_str(dflags));
  } else if ((!(al_equal(elfSame, elf0)))) {
    return "dbg-parity self-test: --bss-size 180224 mutated ELF bytes";
  } else if (((elfBig === null) ||
    (!(al_len(elfBig) === al_len(elf0))) ||
    (!(xalElfU64le(elfBig, 160n) === 528384n)) ||
    (!(xalElfU64le(elfBig, 288n) === 524288n)) ||
    (!(al_equal(al_sub(elfBig, 0n, 160n), al_sub(elf0, 0n, 160n)))) ||
    (!(al_equal(al_sub(elfBig, 168n, 288n), al_sub(elf0, 168n, 288n)))) ||
    (!(al_equal(al_sub(elfBig, 296n, al_len(elfBig)), al_sub(elf0, 296n, al_len(elf0))))))) {
    return "dbg-parity self-test: ELF64 PT_LOAD/.bss sh_size patch mismatch";
  } else if (((!(elfNobss === null)) ||
    (!(elfCls32 === null)) ||
    (!(elfBe === null)) ||
    (!(elfDrift === null)))) {
    return "dbg-parity self-test: invalid ELF64 header or misaligned .bss did not fail closed";
  } else if ((!(xalElfU64le((bytesU32(0n) + bytesU32(268435456n)), 0n) === -1n))) {
    return "dbg-parity self-test: xal-elf-u64le did not reject >= 2^60 value";
  } else if ((!(xalDbgPatchElfBssSize(
    xalStPatchElfRanges(elf0, 0n, 1152921504606846875n, 0n, 1152921504606846875n),
    524288n
  ) === null))) {
    return "dbg-parity self-test: xal-dbg-patch-elf-bss-size did not reject p_memsz+delta 61-bit wrap";
  } else if ((!(xalDbgPatchElfBssSize(
    xalStPatchElfRanges(elf0, 576460752303423488n, 576460752303423488n, 576460752303423488n, 576460752303423488n),
    524288n
  ) === null))) {
    return "dbg-parity self-test: xal-dbg-patch-elf-bss-size did not reject vaddr+memsz 61-bit wrap";
  } else if ((!(xaXaoAeEvex(xalBytesOf([98n, 13n, 125n, 72n, 111n, 192n]), 0n, 0n, 6n) === null))) {
    return "dbg-parity self-test: xa-xao-ae-evex accepted reserved P0[3:2] bits";
  } else if ((!(xaXaoAeEvex(xalBytesOf([98n, 1n, 121n, 72n, 111n, 192n]), 0n, 0n, 6n) === null))) {
    return "dbg-parity self-test: xa-xao-ae-evex accepted reserved P1[2]==0 bit";
  } else if (al_truthy(al_at(xaXaoAeDefOffs((bytesU32(0n) + bytesU32(99n) + "abc"), 0n, null), 0n))) {
    return "dbg-parity self-test: xa-xao-ae-def-offs did not fail closed on truncated slen";
  } else if (al_truthy((() => {
    const wdef = (bytesU32(0n) + bytesU32(10n) + "__air_w_f1");
    const rdup = xaXaoAbiEntryOwnersBin((wdef + wdef), 0n, al_wrap((2n * al_len(wdef))), 0n, new Map());
    return al_bool((al_at(rdup, 1n) === null));
  })())) {
    return "dbg-parity self-test: duplicate __air_w_* within one object was not rejected";
  } else if (al_truthy((() => {
    const obj = xalBuildObj(
      "o_trunc_",
      null,
      null,
      xalBytesOf([195n]),
      null,
      null,
      "",
      null,
      "",
      null,
      "",
      null,
      null,
      null
    );
    const badObj = mapPut(obj, 7n, (bytesU32(0n) + bytesU32(99n) + "ab"));
    const badRaw = xalEncodeXao2(badObj);
    const [dec, _err] = xalDecodeXao2Safe(badRaw);
    return al_bool((!(dec === null)));
  })())) {
    return "dbg-parity self-test: truncated XAO2 text_defs was not rejected at decode";
  } else if (al_truthy((() => {
    const z16 = xalBytesOf([0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n]);
    const o0 = xalBuildObj(
      "o_xclo_",
      null,
      null,
      xalBytesOf([195n]),
      null,
      null,
      "",
      null,
      "",
      null,
      "",
      null,
      null,
      null
    );
    const o16 = xalBuildObj(
      "o_xclo16_",
      null,
      null,
      xalBytesOf([195n]),
      null,
      null,
      "",
      null,
      "",
      null,
      z16,
      null,
      null,
      null
    );
    const bEmpty = xalEncodeXao2(mapPut(o0, 15n, (bytesU32(0n) + bytesU32(6n) + "xclo:f")));
    const bPart = xalEncodeXao2(mapPut(o16, 15n, (bytesU32(8n) + bytesU32(6n) + "xclo:f")));
    const bMax = xalEncodeXao2(mapPut(o16, 15n, (bytesU32(4294967295n) + bytesU32(6n) + "xclo:f")));
    const bOk = xalEncodeXao2(mapPut(o16, 15n, (bytesU32(0n) + bytesU32(6n) + "xclo:f")));
    return al_or(
      (() => {
        const [d1, _e1] = xalDecodeXao2Safe(bEmpty);
        return al_bool((!(d1 === null)));
      })(),
      () => al_or(
        (() => {
          const [d2, _e2] = xalDecodeXao2Safe(bPart);
          return al_bool((!(d2 === null)));
        })(),
        () => al_or(
          (() => {
            const [d3, _e3] = xalDecodeXao2Safe(bMax);
            return al_bool((!(d3 === null)));
          })(),
          () => (() => {
            const [d4, _e4] = xalDecodeXao2Safe(bOk);
            return al_bool((d4 === null));
          })()
        )
      )
    );
  })())) {
    return "dbg-parity self-test: XAO2 xclo_defs .cdata offset bounds check failed";
  } else if ((al_truthy(xaXaoAeWorkerKindOkP("raw-f64-v2", "x86_64-pc-windows-msvc", [sym("f64"), sym("f64")], [sym("f64")])) ||
    al_truthy(xaXaoAeWorkerKindOkP(
      "raw-mv",
      "x86_64-linux",
      [sym("i64")],
      [sym("i64"), sym("i64"), sym("i64"), sym("i64"), sym("i64")]
    )) ||
    al_truthy(xaXaoAeWorkerKindOkP(
      "raw-mv",
      "x86_64-pc-windows-msvc",
      [sym("f64")],
      [sym("f64"), sym("f64"), sym("f64"), sym("f64"), sym("f64"), sym("f64"), sym("f64")]
    )) ||
    (!(al_truthy(xaXaoAeWorkerKindOkP(
      "raw-mv",
      "aarch64-linux",
      [sym("i64")],
      [sym("i64"), sym("i64"), sym("i64"), sym("i64"), sym("i64"), sym("i64"), sym("i64"), sym("i64")]
    )))) ||
    (!(al_truthy(xaXaoAeWorkerKindOkP("raw-f64-v2", "x86_64-linux", [sym("f64"), sym("f64")], [sym("f64")])))))) {
    return "dbg-parity self-test: XIF1 target-aware raw-f64-v2/raw-mv worker-kind check failed";
  } else {
    return null;
  }
}

/** Verify cgroup v1/v2 CPU + memory auto-worker parsing, 61-bit overflow safety, period-0 guard, and path sanitization. */
/** @caps (!fs-ro !try) @returns {(string | null)} */
function xalStCgroupWorkers() {
  const huge = "99999999999999999999999999999999999999999999999999";
  const cg1 = "4:cpuset:/cs\n5:cpu,cpuacct:/dock/c1\n6:memory:/dock/m1/\r\n";
  const dw = xalDefaultWorkers();
  if (((!(xalParseCgMemBytes("805306368\n") === 805306368n)) ||
    (!(xalParseCgMemBytes("max\n") === -1n)) ||
    (!(xalParseCgMemBytes("2305843009213693952\n") === -2n)) ||
    (!(xalParseCgMemBytes("2305843009213698048\n") === -2n)) ||
    (!(xalParseCgMemBytes("9223372036854771712\n") === -2n)) ||
    (!(xalParseCgMemBytes((huge + "\n")) === -2n)) ||
    (!(xalParseCgMemBytes("0abc") === -1n)) ||
    (!(xalParseCgMemBytes("123 456") === -1n)) ||
    (!(xalParseCgMemBytes("  \n") === -1n)))) {
    return "cgroup-workers self-test: xal-parse-cg-mem-bytes overflow or malformed-input check failed";
  } else if (((!(xalParseCg2CpuMax("max 100000\n") === -1n)) ||
    (!(xalParseCg2CpuMax("0 100000\n") === 1n)) ||
    (!(xalParseCg2CpuMax("50000 100000\n") === 1n)) ||
    (!(xalParseCg2CpuMax("200000 100000\n") === 2n)) ||
    (!(xalParseCg2CpuMax("250000 100000\n") === 2n)) ||
    (!(xalParseCg2CpuMax("100000 0\n") === -1n)) ||
    (!(xalParseCg2CpuMax((huge + " 100000\n")) === -1n)) ||
    (!(xalParseCg2CpuMax(("100000 " + huge + "\n")) === -1n)) ||
    (!(xalParseCg2CpuMax("100000\n") === -1n)) ||
    (!(xalParseCg2CpuMax("100000 100000 extra\n") === -1n)) ||
    (!(xalParseCg2CpuMax("  \n") === -1n)))) {
    return "cgroup-workers self-test: xal-parse-cg2-cpu-max edge-case check failed";
  } else if (((!(xalParseCg1CpuQuota("-1\n", "100000\n") === -1n)) ||
    (!(xalParseCg1CpuQuota("0\n", "100000\n") === 1n)) ||
    (!(xalParseCg1CpuQuota("50000\n", "100000\n") === 1n)) ||
    (!(xalParseCg1CpuQuota("300000\n", "100000\n") === 3n)) ||
    (!(xalParseCg1CpuQuota("100000\n", "0\n") === -1n)) ||
    (!(xalParseCg1CpuQuota((huge + "\n"), "100000\n") === -1n)) ||
    (!(xalParseCg1CpuQuota("", "100000\n") === -1n)) ||
    (!(xalParseCg1CpuQuota("100000\n", "") === -1n)))) {
    return "cgroup-workers self-test: xal-parse-cg1-cpu-quota edge-case check failed";
  } else if (((!(al_equal(xalCgSanitizePath("/"), ""))) ||
    (!(al_equal(xalCgSanitizePath("/a/b/\r"), "/a/b"))) ||
    (!(xalCgSanitizePath("/a/../b") === null)) ||
    (!(xalCgSanitizePath("rel/path") === null)) ||
    (!(al_equal(xalCgFindV2Path("0::/user.slice/x\n"), "/user.slice/x"))) ||
    (!(al_equal(xalCgFindV1Path(cg1, "cpu"), "/dock/c1"))) ||
    (!(al_equal(xalCgFindV1Path(cg1, "memory"), "/dock/m1"))))) {
    return "cgroup-workers self-test: cgroup path extraction or sanitization failed";
  } else if (((!(xalComputeDefaultWorkers(166n, 158000000n, -1n, -1n) === 12n)) ||
    (!(xalComputeDefaultWorkers(166n, 158000000n, 786432n, -1n) === 4n)) ||
    (!(xalComputeDefaultWorkers(166n, 158000000n, -1n, 1n) === 1n)) ||
    (!(xalComputeDefaultWorkers(166n, 158000000n, -1n, 2n) === 2n)) ||
    (!(xalComputeDefaultWorkers(0n, 158000000n, -1n, 1n) === 1n)) ||
    (!(xalComputeDefaultWorkers(166n, -2n, -1n, -1n) === 12n)) ||
    (!(xalComputeDefaultWorkers(2n, 158000000n, -1n, 8n) === 2n)) ||
    (dw < 1n) ||
    (dw > 12n))) {
    return "cgroup-workers self-test: xal-compute-default-workers or live xal-default-workers failed";
  } else {
    return null;
  }
}

/** Verify parallel compile jobs always report the lowest-index failing unit even when LPT dispatches larger later units first. */
/** @caps (!io !fs !exec !actors !try) @returns {(string | null)} */
function xalStCompErrOrder() {
  const mkJob = ((idx, nm, sz) => {
    return [
      sym("user"),
      "",
      ("/nonexistent/xal_st_" + nm),
      ("o" + al_str(idx) + "_"),
      [nm, "", "/tmp", idx, "0000000000000000", nm, "x86_64-linux", ""],
      "/tmp/xal_st_unused.xao2",
      sz,
      ""
    ];
  });
  const jobs = [
    mkJob(0n, "u0.aln", 10n),
    mkJob(1n, "u1.aln", 50n),
    mkJob(2n, "u2.aln", 200n),
    mkJob(3n, "u3.aln", 500n)
  ];
  const tagged = xalTagCompJobs(jobs, 0n, null);
  const pick = xalCompTakeEarliest(reverse(tagged), 3n, null, null);
  const p0 = head(pick);
  const err2 = xalRunCompileJobs(jobs, 2n);
  const err4 = xalRunCompileJobs(jobs, 4n);
  const want = "Source changed during XAO build: u0.aln";
  if (((p0 === null) || (!(al_at(p0, 0n) === 0n)) || (!(xalListLen(tail(pick)) === 2n)))) {
    return "comp-err-order self-test: xal-comp-take-earliest failed to pick lowest index and prune >= limit";
  } else if ((!(al_equal(err2, want)))) {
    return ("comp-err-order self-test (--workers 2): expected " + want + ", got " + (al_truthy(err2) ? err2 : "nil"));
  } else if ((!(al_equal(err4, want)))) {
    return ("comp-err-order self-test (--workers 4): expected " + want + ", got " + (al_truthy(err4) ? err4 : "nil"));
  } else {
    return null;
  }
}

/** Verify CLI hardening: --acr/--acr-coop conflict in both orders, --self-test rejecting build-only flags, and absolute TMPDIR fallback. */
/** @caps (!io !fs !exec !try) @returns {(string | null)} */
function xalStCliHardening() {
  const [o1, e1] = xalParseCli(["--acr", "--acr-coop"], xalDefaultCliOpts());
  const [o2, e2] = xalParseCli(["--acr-coop", "--acr"], xalDefaultCliOpts());
  const bin = head(sysArgv());
  const rMan = sysExec([bin, "--self-test", "--manifest", "/nonexistent"], "");
  const rO2 = sysExec([bin, "--self-test", "-O2"], "");
  const rTmp = sysExec(
    [
      "/bin/sh",
      "-c",
      "TMPDIR=rel_bad_tmpdir; export TMPDIR; PATH=/usr/bin:/bin; td=${TMPDIR:-/tmp}; case \"$td\" in /*) ;; *) td=/tmp;; esac; d=$(mktemp -d -- \"${td%/}/xal_st_tmp.XXXXXX\") && chmod 700 \"$d\" && printf %s \"$d\" && rm -rf -- \"$d\""
    ],
    ""
  );
  if (((!(o1 === null)) || (e1 === null))) {
    return "cli-hardening self-test: --acr --acr-coop was not rejected";
  } else if (((!(o2 === null)) || (e2 === null))) {
    return "cli-hardening self-test: --acr-coop --acr was not rejected";
  } else if ((head(rMan) === 0n)) {
    return "cli-hardening self-test: --self-test --manifest was not rejected";
  } else if ((head(rO2) === 0n)) {
    return "cli-hardening self-test: --self-test -O2 was not rejected";
  } else if (((!(head(rTmp) === 0n)) || (stringFind(head(tail(rTmp)), "/tmp/xal_st_tmp.", 0n) < 0n))) {
    return "cli-hardening self-test: relative TMPDIR did not fall back to /tmp";
  } else {
    return null;
  }
}

