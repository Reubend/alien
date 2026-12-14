// [Alien pure view (js) | 70 fns, 0 structs | 3 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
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
function al_int(x) { // int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
  if (typeof x === "bigint") return x;
  if (typeof x === "number") { if (!Number.isFinite(x)) throw new RangeError("int of a non-finite float"); return BigInt(Math.trunc(x)); }
  if (typeof x === "string") { const m = /^[ \t\n\r]*([+-]?[0-9]+)/.exec(x); return m ? BigInt(m[1]) : 0n; }
  throw new TypeError("int: unsupported operand");
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Build a `-v2` AArch64 MIR dump of one entry `(fname ngc 80 t insts nil ev)` without AIR-L. */
// local
/** @param {string} fname @param {bigint} ngc @param {readonly unknown[]} insts @param {unknown} ev @returns {readonly unknown[]} */
function xavA64CspV2(fname, ngc, insts, ev) {
  return [sym("xa-air-a64-mir-dump-v2"), "a64-test", null, null, [[fname, ngc, 80n, true, insts, null, ev]]];
}

/** `(IDX ORIGIN SP)` records of every call of `v` from `i`, re-derived by xav-a64-csp-origin. */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspTCalls(v, i, acc) {
  if ((i >= al_len(v))) {
    return reverse(acc);
  } else if (al_truthy(member(head(al_at(v, i)), [sym("bl"), sym("blr")]))) {
    const o = xavA64CspOrigin(v, i, al_len(v));
    return xavA64CspTCalls(v, al_wrap((i + 1n)), cons([i, head(parseLisp(head(o))), tail(o)], acc));
  } else {
    return xavA64CspTCalls(v, al_wrap((i + 1n)), acc);
  }
}

/** Evidence element of machine-only `insts` re-derived with the verifier's own rules (empty binding, no site). */
/** @param {readonly unknown[]} insts @returns {readonly unknown[]} */
function xavA64CspTEv(insts) {
  const v = vec(...insts);
  const fr = xavA64CspFrame(v);
  return [
    sym("ev"),
    1n,
    [
      sym("csp-v1"),
      head(fr),
      tail(fr),
      [sym("imap")],
      [sym("def")],
      [sym("use")],
      cons(sym("calls"), xavA64CspTCalls(v, 0n, null))
    ]
  ];
}

/** `-v2` dump of `insts` with its derived evidence. */
// local
/** @param {string} fname @param {bigint} ngc @param {readonly unknown[]} insts @returns {readonly unknown[]} */
function xavA64CspTDump(fname, ngc, insts) {
  return xavA64CspV2(fname, ngc, insts, xavA64CspTEv(insts));
}

/** `xs` with the first element equal to `old` replaced by the elements of `new` (none: deleted). */
// local
/** @param {readonly unknown[]} xs @param {unknown} old @param {readonly unknown[]} new_ @returns {readonly unknown[]} */
function xavA64CspSubst(xs, old, new_) {
  return xavA64CspSubstAcc(xs, old, new_, null);
}

/** Tail loop of xav-a64-csp-subst with the passed prefix reversed on `acc`. */
// local
/** @param {readonly unknown[]} xs @param {unknown} old @param {readonly unknown[]} new_ @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspSubstAcc(xs, old, new_, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_equal(head(xs), old)) {
    return append(reverse(acc), append(new_, tail(xs)));
  } else {
    return xavA64CspSubstAcc(tail(xs), old, new_, cons(head(xs), acc));
  }
}

/** `ev` (an `(ev 1 (csp-v1 ...))` element) with its csp-v1 section transformed by `f`. */
// local
/** @param {readonly unknown[]} ev @param {((a0: readonly unknown[]) => readonly unknown[])} f @returns {readonly unknown[]} */
function xavA64CspMapSec(ev, f) {
  return [sym("ev"), 1n, f(nth(2n, ev))];
}

/** `trap user` fixture: two staged arguments, `bl rt_b_error`, the stage scrub and the forwarding epilogue. */
// local
/** @param {string} fname @returns {readonly unknown[]} */
function xavA64CspFTrapu(fname) {
  return append(
    [[sym("lbl"), fname]],
    [
      [sym("ldr-x"), 16n, 28n, 504n],
      [sym("cmp-sp"), 31n, 16n],
      [sym("bcond"), "ls", "rt_sb_stack_err"],
      [sym("stp-pre"), 29n, 30n, 31n, -2n],
      [sym("mov-rr"), 29n, 31n],
      [sym("sub-i"), 31n, 31n, 48n],
      [sym("movz"), 16n, 5n, 0n],
      [sym("movz"), 17n, 7n, 0n],
      [sym("stp-off"), 17n, 16n, 29n, -2n],
      [sym("stp-off"), 17n, 17n, 29n, -4n],
      [sym("stp-off"), 17n, 17n, 29n, -6n],
      [sym("cmp-i"), 0n, 0n],
      [sym("bcond"), "le", 7n],
      [sym("str-x"), 31n, 28n, 224n],
      [sym("mov-rr"), 31n, 29n],
      [sym("ldp-post"), 29n, 30n, 31n, 2n],
      [sym("ret")],
      [sym("lbl"), 7n],
      [sym("adr-lbl-add"), 2n, "xstr_9", 2n],
      [sym("stp-off"), 2n, 0n, 29n, -5n],
      [sym("stur-x"), 1n, 29n, -24n],
      [sym("movz"), 0n, 3n, 0n],
      [sym("sub-i"), 1n, 29n, 40n],
      [sym("bl"), "rt_b_error"],
      [sym("movz"), 16n, 7n, 0n],
      [sym("stp-off"), 16n, 16n, 29n, -4n],
      [sym("stur-x"), 16n, 29n, -40n],
      [sym("ldr-x"), 16n, 28n, 224n],
      [sym("cmp-r"), 16n, 29n],
      [sym("bcond"), "ne", 10n],
      [sym("ldr-x"), 16n, 29n, 0n],
      [sym("str-x"), 16n, 28n, 224n],
      [sym("lbl"), 10n],
      [sym("mov-rr"), 31n, 29n],
      [sym("ldp-post"), 29n, 30n, 31n, 2n],
      [sym("ret")]
    ]
  );
}

/** Divide fixture: the hot `sdiv` / `msub` remainder with frameless `rt_div_zero` noreturn trap pads. */
// local
/** @param {string} fname @returns {readonly unknown[]} */
function xavA64CspFDiv(fname) {
  return append(
    [[sym("lbl"), fname]],
    [
      [sym("ldr-x"), 16n, 28n, 504n],
      [sym("cmp-sp"), 31n, 16n],
      [sym("bcond"), "ls", "rt_sb_stack_err"],
      [sym("cbz"), 1n, 13n],
      [sym("sbfm"), 0n, 0n, 3n, 63n],
      [sym("sbfm"), 2n, 1n, 3n, 63n],
      [sym("cbz"), 2n, 16n],
      [sym("sdiv"), 3n, 0n, 2n],
      [sym("msub"), 0n, 3n, 2n, 0n],
      [sym("ubfm"), 0n, 0n, 61n, 60n],
      [sym("str-x"), 31n, 28n, 224n],
      [sym("ret")],
      [sym("lbl"), 13n],
      [sym("stp-pre"), 29n, 30n, 31n, -2n],
      [sym("mov-rr"), 29n, 31n],
      [sym("bl"), "rt_div_zero"],
      [sym("brk"), 0n],
      [sym("lbl"), 16n],
      [sym("stp-pre"), 29n, 30n, 31n, -2n],
      [sym("mov-rr"), 29n, 31n],
      [sym("bl"), "rt_div_zero"],
      [sym("brk"), 0n]
    ]
  );
}

/** The trap-user fixture with `ins` inserted after its counted prologue (before `(cmp-i 0 0)`). */
// local
/** @param {string} fname @param {readonly unknown[]} ins @returns {readonly unknown[]} */
function xavA64CspFBody(fname, ins) {
  return xavA64CspSubst(xavA64CspFTrapu(fname), [sym("cmp-i"), 0n, 0n], append(ins, [[sym("cmp-i"), 0n, 0n]]));
}

/** The trap-user fixture with an explicit, continuing `rt_b_error` call followed by `ins`. */
// local
/** @param {string} fname @param {readonly unknown[]} ins @returns {readonly unknown[]} */
function xavA64CspFCall(fname, ins) {
  return xavA64CspSubst(xavA64CspFTrapu(fname), [sym("movz"), 16n, 7n, 0n], append(ins, [[sym("movz"), 0n, 7n, 0n], [sym("movz"), 16n, 7n, 0n]]));
}

/** Positive machine-only csp-v1 fixtures. */
// local
/** @returns {readonly unknown[]} */
function xavA64CspPosCases() {
  return append(
    xavA64CspPosR1074Cases(),
    append(
      [
        ["a64-csp-pos-trap-user", null, xavA64CspTDump("xfn_csp3", 5n, xavA64CspFTrapu("xfn_csp3"))],
        [
          "a64-csp-pos-trap-user-far-scrub",
          null,
          xavA64CspTDump("xfn_csp3f", 5n, xavA64CspSubst(xavA64CspFTrapu("xfn_csp3f"), [sym("stur-x"), 16n, 29n, -40n], [[sym("sub-i"), 17n, 29n, 40n], [sym("str-x"), 16n, 17n, 0n]]))
        ],
        [
          "a64-pos-x27-dyn-bounded-aligned",
          null,
          xavA64CspTDump("xfn_x27_dyn_ok", 0n, [
            [sym("lbl"), "xfn_x27_dyn_ok"],
            [sym("movz"), 16n, 8192n, 1n],
            [sym("cmp-r"), 0n, 16n],
            [sym("bcond"), "hi", ".Lslow"],
            [sym("cmp-i"), 0n, 0n],
            [sym("bcond"), "gt", ".Lnz"],
            [sym("movz"), 0n, 8n, 0n],
            [sym("lbl"), ".Lnz"],
            [sym("add-i"), 0n, 0n, 7n],
            [sym("and-bm"), 0n, 0n, 61n, 60n],
            [sym("add-r"), 16n, 27n, 0n],
            [sym("cmp-r"), 16n, 26n],
            [sym("bcond"), "hi", ".Lslow"],
            [sym("mov-rr"), 27n, 16n],
            [sym("movz"), 0n, 0n, 0n],
            [sym("ret")],
            [sym("lbl"), ".Lslow"],
            [sym("movz"), 0n, 0n, 0n],
            [sym("ret")]
          ])
        ],
        ["a64-csp-pos-div-trap", null, xavA64CspTDump("xfn_csp4", 0n, xavA64CspFDiv("xfn_csp4"))],
        [
          "a64-csp-pos-x16-across-lbl",
          null,
          xavA64CspTDump("xfn_csp7", 5n, xavA64CspFBody("xfn_csp7", [[sym("movz"), 16n, 9n, 0n], [sym("lbl"), 98n], [sym("mov-rr"), 3n, 16n]]))
        ],
        [
          "a64-csp-pos-frame-store",
          null,
          xavA64CspTDump("xfn_csp6", 5n, xavA64CspFBody("xfn_csp6", [[sym("sub-i"), 8n, 29n, 24n], [sym("stur-x"), 0n, 8n, 0n]]))
        ],
        [
          "a64-csp-pos-air-rt-b-error",
          null,
          xavA64CspTDump("xfn_csp5", 5n, xavA64CspFCall("xfn_csp5", null))
        ],
        [
          "a64-r14-pos-counted-nil-root",
          null,
          xavA64CspTDump("xfn_r14p1", 3n, [
            [sym("lbl"), "xfn_r14p1"],
            [sym("stp-pre"), 29n, 30n, 31n, -2n],
            [sym("mov-rr"), 29n, 31n],
            [sym("sub-i"), 31n, 31n, 48n],
            [sym("movz"), 16n, 3n, 0n],
            [sym("stp-off"), 19n, 16n, 29n, -2n],
            [sym("movz"), 16n, 7n, 0n],
            [sym("stp-off"), 16n, 16n, 29n, -4n],
            [sym("tst-bm"), 0n, 0n, 2n],
            [sym("bcond"), "ne", ".Lskip"],
            [sym("add-i"), 19n, 0n, 8n],
            [sym("stur-x"), 19n, 29n, -24n],
            [sym("bl"), "rt_b_cons"],
            [sym("lbl"), ".Lskip"],
            [sym("ldur-x"), 19n, 29n, -16n],
            [sym("mov-rr"), 31n, 29n],
            [sym("ldp-post"), 29n, 30n, 31n, 2n],
            [sym("ret")]
          ])
        ],
        [
          "a64-r14-pos-fixnum-guard-mul",
          null,
          xavA64CspTDump("xfn_r14p2", 2n, [
            [sym("lbl"), "xfn_r14p2"],
            [sym("stp-pre"), 29n, 30n, 31n, -2n],
            [sym("mov-rr"), 29n, 31n],
            [sym("sub-i"), 31n, 31n, 32n],
            [sym("movz"), 16n, 2n, 0n],
            [sym("stp-off"), 19n, 16n, 29n, -2n],
            [sym("movz"), 16n, 7n, 0n],
            [sym("stur-x"), 16n, 29n, -24n],
            [sym("tst-bm"), 0n, 0n, 2n],
            [sym("bcond"), "ne", ".Lskip"],
            [sym("movz"), 11n, 3n, 0n],
            [sym("mul"), 19n, 0n, 11n],
            [sym("stur-x"), 19n, 29n, -24n],
            [sym("bl"), "rt_b_cons"],
            [sym("lbl"), ".Lskip"],
            [sym("ldur-x"), 19n, 29n, -16n],
            [sym("mov-rr"), 31n, 29n],
            [sym("ldp-post"), 29n, 30n, 31n, 2n],
            [sym("ret")]
          ])
        ],
        [
          "a64-r14-pos-neon-nil-fill",
          null,
          xavA64CspTDump("xfn_r14p3", 5n, [
            [sym("lbl"), "xfn_r14p3"],
            [sym("stp-pre"), 29n, 30n, 31n, -2n],
            [sym("mov-rr"), 29n, 31n],
            [sym("sub-i"), 31n, 31n, 64n],
            [sym("movz"), 16n, 5n, 0n],
            [sym("stp-off"), 19n, 16n, 29n, -2n],
            [sym("movz"), 16n, 7n, 0n],
            [sym("v-dup-gpr"), sym("d2"), 31n, 16n],
            [sym("stp-q-off"), 31n, 31n, 29n, -3n],
            [sym("bl"), "rt_b_cons"],
            [sym("ldur-x"), 19n, 29n, -16n],
            [sym("mov-rr"), 31n, 29n],
            [sym("ldp-post"), 29n, 30n, 31n, 2n],
            [sym("ret")]
          ])
        ],
        ["a64-csp-pos-lit-i64", null, xavA64CspLitI64Dump("xfn_liti64_ok", 40n, true)],
        ["a64-r14-pos-air-phi-fixret", null, xavA64R14PhiDump("xfn_phip", sym("ok"))],
        [
          "a64-r14-pos-ubfiz-shift3",
          null,
          xavA64CspTDump("xfn_r525p1", 6n, [
            [sym("lbl"), "xfn_r525p1"],
            [sym("stp-pre"), 29n, 30n, 31n, -2n],
            [sym("mov-rr"), 29n, 31n],
            [sym("sub-i"), 31n, 31n, 64n],
            [sym("movz"), 16n, 6n, 0n],
            [sym("stp-off"), 19n, 16n, 29n, -2n],
            [sym("movz"), 16n, 7n, 0n],
            [sym("stp-off"), 16n, 16n, 29n, -4n],
            [sym("stp-off"), 16n, 16n, 29n, -6n],
            [sym("stur-x"), 16n, 29n, -56n],
            [sym("movz"), 1n, 5n, 0n],
            [sym("ubfm"), 1n, 1n, 61n, 0n],
            [sym("stur-x"), 1n, 29n, -56n],
            [sym("bl"), "rt_fbip_i64_vec_ecc"],
            [sym("ldur-x"), 19n, 29n, -16n],
            [sym("mov-rr"), 31n, 29n],
            [sym("ldp-post"), 29n, 30n, 31n, 2n],
            [sym("ret")]
          ])
        ],
        [
          "a64-r14-pos-sbfm-keeps-gpr-tag",
          null,
          xavA64CspTDump("xfn_r525p2", 2n, [
            [sym("lbl"), "xfn_r525p2"],
            [sym("stp-pre"), 29n, 30n, 31n, -2n],
            [sym("mov-rr"), 29n, 31n],
            [sym("sub-i"), 31n, 31n, 32n],
            [sym("movz"), 16n, 2n, 0n],
            [sym("stp-off"), 19n, 16n, 29n, -2n],
            [sym("movz"), 16n, 7n, 0n],
            [sym("stur-x"), 16n, 29n, -24n],
            [sym("and-bm"), 10n, 2n, 0n, 2n],
            [sym("sbfm"), 11n, 3n, 3n, 63n],
            [sym("cbnz"), 10n, ".Lskip"],
            [sym("add-i"), 19n, 2n, 8n],
            [sym("bl"), "rt_b_cons"],
            [sym("lbl"), ".Lskip"],
            [sym("ldur-x"), 19n, 29n, -16n],
            [sym("mov-rr"), 31n, 29n],
            [sym("ldp-post"), 29n, 30n, 31n, 2n],
            [sym("ret")]
          ])
        ],
        [
          "a64-r14-pos-popcnt-fixret",
          null,
          xavA64CspTDump("xfn_r525p3", 2n, [
            [sym("lbl"), "xfn_r525p3"],
            [sym("stp-pre"), 29n, 30n, 31n, -2n],
            [sym("mov-rr"), 29n, 31n],
            [sym("sub-i"), 31n, 31n, 32n],
            [sym("movz"), 16n, 2n, 0n],
            [sym("stp-off"), 19n, 16n, 29n, -2n],
            [sym("movz"), 16n, 7n, 0n],
            [sym("stur-x"), 16n, 29n, -24n],
            [sym("bl"), "rt_b_i64_popcnt"],
            [sym("add-r"), 19n, 0n, 0n],
            [sym("movz"), 1n, 7n, 0n],
            [sym("bl"), "rt_b_cons"],
            [sym("ldur-x"), 19n, 29n, -16n],
            [sym("mov-rr"), 31n, 29n],
            [sym("ldp-post"), 29n, 30n, 31n, 2n],
            [sym("ret")]
          ])
        ],
        [
          "a64-r14-pos-ccmp-fixnum-guard",
          null,
          xavA64CspTDump("xfn_r581p1", 3n, [
            [sym("lbl"), "xfn_r581p1"],
            [sym("stp-pre"), 29n, 30n, 31n, -2n],
            [sym("mov-rr"), 29n, 31n],
            [sym("sub-i"), 31n, 31n, 48n],
            [sym("movz"), 16n, 3n, 0n],
            [sym("stp-off"), 19n, 16n, 29n, -2n],
            [sym("stp-off"), 21n, 20n, 29n, -4n],
            [sym("mov-rr"), 19n, 0n],
            [sym("tst-bm"), 19n, 0n, 2n],
            [sym("ccmp-i"), 19n, 0n, 4n, "eq"],
            [sym("bcond"), "le", ".Lskip"],
            [sym("sbfm"), 1n, 19n, 3n, 63n],
            [sym("mul"), 1n, 1n, 19n],
            [sym("add-r-lsl"), 21n, 1n, 1n, 1n],
            [sym("bl"), "rt_b_cons"],
            [sym("lbl"), ".Lskip"],
            [sym("ldp-off"), 20n, 19n, 29n, -3n],
            [sym("ldur-x"), 21n, 29n, -32n],
            [sym("mov-rr"), 31n, 29n],
            [sym("ldp-post"), 29n, 30n, 31n, 2n],
            [sym("ret")]
          ])
        ],
        [
          "a64-r14-pos-x25-copy-fixnum-guard",
          null,
          xavA64CspTDump("xfn_r581p2", 2n, [
            [sym("lbl"), "xfn_r581p2"],
            [sym("stp-pre"), 29n, 30n, 31n, -2n],
            [sym("mov-rr"), 29n, 31n],
            [sym("sub-i"), 31n, 31n, 48n],
            [sym("movz"), 16n, 2n, 0n],
            [sym("stp-off"), 19n, 16n, 29n, -2n],
            [sym("movz"), 16n, 7n, 0n],
            [sym("stur-x"), 16n, 29n, -24n],
            [sym("stur-x"), 25n, 29n, -32n],
            [sym("mov-rr"), 25n, 2n],
            [sym("tst-bm"), 2n, 0n, 2n],
            [sym("bcond"), "ne", ".Lskip"],
            [sym("add-i"), 19n, 25n, 8n],
            [sym("bl"), "rt_b_cons"],
            [sym("lbl"), ".Lskip"],
            [sym("ldur-x"), 19n, 29n, -16n],
            [sym("ldur-x"), 25n, 29n, -32n],
            [sym("mov-rr"), 31n, 29n],
            [sym("ldp-post"), 29n, 30n, 31n, 2n],
            [sym("ret")]
          ])
        ],
        [
          "a64-r672-pos-tcb-store-keeps-slot-alias",
          null,
          xavA64CspTDump("xfn_r672p1", 2n, [
            [sym("lbl"), "xfn_r672p1"],
            [sym("stp-pre"), 29n, 30n, 31n, -2n],
            [sym("mov-rr"), 29n, 31n],
            [sym("sub-i"), 31n, 31n, 32n],
            [sym("movz"), 16n, 2n, 0n],
            [sym("stp-off"), 19n, 16n, 29n, -2n],
            [sym("movz"), 16n, 7n, 0n],
            [sym("stur-x"), 16n, 29n, -24n],
            [sym("stur-x"), 0n, 29n, -24n],
            [sym("ldur-x"), 1n, 29n, -24n],
            [sym("str-x"), 31n, 28n, 200n],
            [sym("tst-bm"), 1n, 0n, 2n],
            [sym("bcond"), "ne", ".Lskip"],
            [sym("ldur-x"), 2n, 29n, -24n],
            [sym("add-i"), 19n, 2n, 8n],
            [sym("bl"), "rt_b_cons"],
            [sym("lbl"), ".Lskip"],
            [sym("ldur-x"), 19n, 29n, -16n],
            [sym("mov-rr"), 31n, 29n],
            [sym("ldp-post"), 29n, 30n, 31n, 2n],
            [sym("ret")]
          ])
        ],
        [
          "a64-r672-pos-movz-csel-pfix",
          null,
          xavA64CspTDump("xfn_r672p2", 2n, [
            [sym("lbl"), "xfn_r672p2"],
            [sym("stp-pre"), 29n, 30n, 31n, -2n],
            [sym("mov-rr"), 29n, 31n],
            [sym("sub-i"), 31n, 31n, 32n],
            [sym("movz"), 16n, 2n, 0n],
            [sym("stp-off"), 19n, 16n, 29n, -2n],
            [sym("movz"), 16n, 7n, 0n],
            [sym("stur-x"), 16n, 29n, -24n],
            [sym("tst-bm"), 0n, 0n, 2n],
            [sym("movz"), 2n, 0n, 0n],
            [sym("csel"), 0n, 0n, 2n, "eq"],
            [sym("add-i"), 19n, 0n, 8n],
            [sym("bl"), "rt_b_cons"],
            [sym("ldur-x"), 19n, 29n, -16n],
            [sym("mov-rr"), 31n, 29n],
            [sym("ldp-post"), 29n, 30n, 31n, 2n],
            [sym("ret")]
          ])
        ],
        [
          "a64-r672-pos-orrbm-tag0-gcslot",
          null,
          xavA64CspTDump("xfn_r672p3", 2n, [
            [sym("lbl"), "xfn_r672p3"],
            [sym("stp-pre"), 29n, 30n, 31n, -2n],
            [sym("mov-rr"), 29n, 31n],
            [sym("sub-i"), 31n, 31n, 32n],
            [sym("movz"), 16n, 2n, 0n],
            [sym("stp-off"), 19n, 16n, 29n, -2n],
            [sym("movz"), 16n, 7n, 0n],
            [sym("stur-x"), 16n, 29n, -24n],
            [sym("orr-bm"), 16n, 31n, 61n, 51n],
            [sym("stur-x"), 16n, 29n, -24n],
            [sym("bl"), "rt_b_cons"],
            [sym("ldur-x"), 19n, 29n, -16n],
            [sym("mov-rr"), 31n, 29n],
            [sym("ldp-post"), 29n, 30n, 31n, 2n],
            [sym("ret")]
          ])
        ]
      ],
      xavA64PosR703Cases()
    )
  );
}

/** Build an AIR-bound `-v2` dump with a verified all-fixnum quote vector `xq_r703` for R703 bounds-checked load fixtures. */
// local
/** @param {string} fname @param {readonly unknown[]} tail_2 @returns {readonly unknown[]} */
function xavA64R703FxvDump(fname, tail_2) {
  const ins = append(
    [
      [sym("lbl"), fname],
      [sym("stp-pre"), 29n, 30n, 31n, -2n],
      [sym("mov-rr"), 29n, 31n],
      [sym("sub-i"), 31n, 31n, 32n],
      [sym("movz"), 16n, 2n, 0n],
      [sym("stp-off"), 19n, 16n, 29n, -2n],
      [sym("movz"), 16n, 7n, 0n],
      [sym("stur-x"), 16n, 29n, -24n],
      [sym("adr-ldr-x"), 0n, "xq_r703"]
    ],
    tail_2,
    [
      [sym("lbl"), ".Lskip"],
      [sym("ldur-x"), 19n, 29n, -16n],
      [sym("mov-rr"), 31n, 29n],
      [sym("ldp-post"), 29n, 30n, 31n, 2n],
      [sym("ret")]
    ]
  );
  const ni = xavListLen(ins);
  const ci = xavListLen(append([0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n], tail_2));
  return [
    sym("xa-air-a64-mir-dump-v2"),
    "a64-r703fxv",
    null,
    [
      sym("air-module"),
      sym("m"),
      [sym("data"), sym("v_r703"), sym("vec"), [8n, 16n, 24n]],
      [
        sym("func"),
        stringToSymbol(fname),
        [[sym("a"), sym("val")], [sym("b"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [
          sym("block"),
          sym("entry"),
          [[sym("a"), sym("val")], [sym("b"), sym("val")]],
          [sym("="), [sym("q"), sym("val")], [sym("h.const"), [sym("data"), sym("v_r703")]]],
          [
            sym("="),
            [sym("r"), sym("val")],
            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("q"), sym("b")]
          ],
          [sym("ret"), sym("r")]
        ]
      ]
    ],
    [
      [
        fname,
        2n,
        48n,
        true,
        ins,
        null,
        [
          sym("ev"),
          1n,
          [
            sym("csp-v1"),
            2n,
            7n,
            [
              sym("imap"),
              [sym("fn"), fname],
              [0n, 0n, sym("main"), 8n, 9n],
              [0n, 1n, sym("main"), 9n, ci],
              [0n, 2n, sym("main"), ci, ni]
            ],
            [
              sym("def"),
              ["a", [[sym("main"), -2n, 0n]], "x0"],
              ["b", [[sym("main"), -2n, 0n]], "x1"],
              ["q", [[sym("main"), 8n, 0n]], "x0"],
              ["r", [[sym("main"), al_wrap((ci - 1n)), 0n]], "x0"]
            ],
            [sym("use")],
            [sym("calls"), [al_wrap((ci - 1n)), [sym("air"), 0n, 1n, sym("main")], 1n]]
          ],
          [sym("air-fn"), fname],
          [
            sym("tier2-v1"),
            [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
            [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
            0n,
            0n,
            [sym("entry-copy"), 0n, 0n],
            [sym("calls")]
          ]
        ]
      ]
    ]
  ];
}

/** Build an AIR-bound 2-fn `-v2` dump testing GFP `raw-mv` fixnum return propagation into A-CSP (`x23` across safepoint). */
// local
/** @param {string} fname @param {boolean} nonfixP @returns {readonly unknown[]} */
function xavA64R703RawmvDump(fname, nonfixP) {
  const cnm = (fname + "_cal");
  const cins = [
    [sym("lbl"), cnm],
    [sym("cbnz"), 1n, ".Lb1"],
    [sym("movz"), 0n, 8n, 0n],
    [sym("movz"), 1n, 16n, 0n],
    [sym("ret")],
    [sym("lbl"), ".Lb1"],
    [sym("movz"), 0n, 8n, 0n],
    (al_truthy(nonfixP) ? [sym("mov-rr"), 1n, 0n] : [sym("movz"), 1n, 24n, 0n]),
    [sym("ret")]
  ];
  const minss = [
    [sym("lbl"), fname],
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("sub-i"), 31n, 31n, 48n],
    [sym("movz"), 16n, 2n, 0n],
    [sym("stp-off"), 19n, 16n, 29n, -2n],
    [sym("movz"), 16n, 7n, 0n],
    [sym("stur-x"), 16n, 29n, -24n],
    [sym("stur-x"), 23n, 29n, -40n],
    [sym("mov-rr"), 19n, 0n],
    [sym("bl"), cnm],
    [sym("stur-x"), 1n, 29n, -24n],
    [sym("mov-rr"), 23n, 1n],
    [sym("mov-rr"), 0n, 19n],
    [sym("mov-rr"), 1n, 19n],
    [sym("bl"), "rt_b_cons"],
    [sym("ldur-x"), 1n, 29n, -24n],
    [sym("mov-rr"), 0n, 19n],
    [sym("bl"), "rt_b_cons"],
    [sym("add-i"), 0n, 23n, 8n],
    [sym("ldur-x"), 19n, 29n, -16n],
    [sym("ldur-x"), 23n, 29n, -40n],
    [sym("mov-rr"), 31n, 29n],
    [sym("ldp-post"), 29n, 30n, 31n, 2n],
    [sym("ret")]
  ];
  return [
    sym("xa-air-a64-mir-dump-v2"),
    "a64-r703mv",
    null,
    [
      sym("air-module"),
      sym("m"),
      [
        sym("func"),
        stringToSymbol(cnm),
        [[sym("p"), sym("val")], [sym("c"), sym("b1")]],
        sym("->"),
        [sym("val"), sym("val")],
        [sym("attrs"), sym("raw-mv")],
        [
          sym("block"),
          sym("entry"),
          [[sym("p"), sym("val")], [sym("c"), sym("b1")]],
          [sym("br"), sym("c"), sym("b1"), sym("b0")]
        ],
        [
          sym("block"),
          sym("b0"),
          null,
          [sym("="), [sym("a"), sym("val")], [sym("h.const"), [sym("i"), 1n]], [sym("facts"), sym("fix")]],
          [sym("="), [sym("b"), sym("val")], [sym("h.const"), [sym("i"), 2n]], [sym("facts"), sym("fix")]],
          [sym("ret"), sym("a"), sym("b")]
        ],
        (
          al_truthy(nonfixP)
            ? [
              sym("block"),
              sym("b1"),
              null,
              [sym("="), [sym("a2"), sym("val")], [sym("h.const"), [sym("i"), 1n]], [sym("facts"), sym("fix")]],
              [sym("ret"), sym("a2"), sym("p")]
            ]
            : [
              sym("block"),
              sym("b1"),
              null,
              [sym("="), [sym("a2"), sym("val")], [sym("h.const"), [sym("i"), 1n]], [sym("facts"), sym("fix")]],
              [sym("="), [sym("b2"), sym("val")], [sym("h.const"), [sym("i"), 3n]], [sym("facts"), sym("fix")]],
              [sym("ret"), sym("a2"), sym("b2")]
            ]
        )
      ],
      [
        sym("func"),
        stringToSymbol(fname),
        [[sym("x"), sym("val")], [sym("c"), sym("b1")]],
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [
          sym("block"),
          sym("entry"),
          [[sym("x"), sym("val")], [sym("c"), sym("b1")]],
          [
            sym("="),
            [[sym("r0"), sym("val")], [sym("r1"), sym("val")]],
            [sym("call"), [sym("sym"), stringToSymbol(cnm)], sym("x"), sym("c")],
            [sym("attr"), sym("mv-exact"), true],
            [
              sym("attr"),
              sym("abi"),
              [[sym("raw-mv")], [sym("params"), "val", "b1"], [sym("rets"), "val", "val"]]
            ]
          ],
          [sym("="), [sym("b1"), sym("i64")], [sym("l.val.bits"), sym("r1")]],
          [
            sym("="),
            [sym("k"), sym("val")],
            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
          ],
          [
            sym("="),
            [sym("k2"), sym("val")],
            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("r1")]
          ],
          [sym("="), [sym("b2"), sym("i64")], [sym("l.add"), sym("b1"), [sym("i"), 8n]]],
          [sym("="), [sym("v"), sym("val")], [sym("l.fix.word"), sym("b2")], [sym("attr"), sym("tag0"), true]],
          [sym("ret"), sym("v")]
        ]
      ]
    ],
    [
      [
        cnm,
        0n,
        16n,
        true,
        cins,
        null,
        [
          sym("ev"),
          1n,
          [
            sym("csp-v1"),
            0n,
            -1n,
            append(
              [
                sym("imap"),
                [sym("fn"), cnm],
                [0n, 0n, sym("main"), 1n, 2n],
                [1n, 0n, sym("main"), 2n, 3n],
                [1n, 1n, sym("main"), 3n, 4n],
                [1n, 2n, sym("main"), 4n, 5n],
                [2n, 0n, sym("main"), 5n, 7n]
              ],
              (
                al_truthy(nonfixP)
                  ? [[2n, 1n, sym("main"), 7n, 9n]]
                  : [[2n, 1n, sym("main"), 7n, 8n], [2n, 2n, sym("main"), 8n, 9n]]
              )
            ),
            (
              al_truthy(nonfixP)
                ? [
                  sym("def"),
                  ["p", [[sym("main"), -2n, 0n]], "x0"],
                  ["c", [[sym("main"), -2n, 0n]], "x1"],
                  ["a", [[sym("main"), 2n, 0n]], "x0"],
                  ["b", [[sym("main"), 3n, 0n]], "x1"],
                  ["a2", [[sym("main"), 6n, 0n]], "x0"]
                ]
                : [
                  sym("def"),
                  ["p", [[sym("main"), -2n, 0n]], "x0"],
                  ["c", [[sym("main"), -2n, 0n]], "x1"],
                  ["a", [[sym("main"), 2n, 0n]], "x0"],
                  ["b", [[sym("main"), 3n, 0n]], "x1"],
                  ["a2", [[sym("main"), 6n, 0n]], "x0"],
                  ["b2", [[sym("main"), 7n, 0n]], "x1"]
                ]
            ),
            [sym("use")],
            [sym("calls")]
          ],
          [sym("air-fn"), cnm],
          [
            sym("tier2-v1"),
            [
              sym("sig"),
              [sym("params"), sym("val"), sym("b1")],
              [sym("rets"), sym("val"), sym("val")],
              [sym("raw-mv")]
            ],
            [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("b1"), sym("gpr"), 1n]],
            0n,
            0n,
            [sym("entry-copy"), 0n, 0n],
            [sym("calls")]
          ]
        ]
      ],
      [
        fname,
        2n,
        64n,
        true,
        minss,
        null,
        [
          sym("ev"),
          1n,
          [
            sym("csp-v1"),
            2n,
            7n,
            [
              sym("imap"),
              [sym("fn"), fname],
              [0n, 0n, sym("main"), 9n, 12n],
              [0n, 1n, sym("main"), 12n, 13n],
              [0n, 2n, sym("main"), 13n, 16n],
              [0n, 3n, sym("main"), 16n, 19n],
              [0n, 4n, sym("main"), 19n, 20n],
              [0n, 5n, sym("main"), 20n, 20n],
              [0n, 6n, sym("main"), 20n, 25n]
            ],
            [
              sym("def"),
              ["x", [[sym("main"), -2n, 0n]], "x19"],
              ["c", [[sym("main"), -2n, 0n]], "x1"],
              ["r0", [[sym("main"), 10n, 0n]], "x0"],
              ["r1", [[sym("main"), 10n, 1n]], "x1"],
              ["b1", [[sym("main"), 12n, 0n]], "x23"],
              ["k", [[sym("main"), 15n, 0n]], "x0"],
              ["k2", [[sym("main"), 18n, 0n]], "x0"],
              ["b2", [[sym("main"), 19n, 0n]], "x0"],
              ["v", [[sym("main"), -1n, 0n]], "=b2"]
            ],
            [sym("use")],
            [
              sym("calls"),
              [10n, [sym("air"), 0n, 0n, sym("main")], 0n],
              [15n, [sym("air"), 0n, 2n, sym("main")], 1n],
              [18n, [sym("air"), 0n, 3n, sym("main")], 1n]
            ]
          ],
          [sym("air-fn"), fname],
          [
            sym("tier2-v1"),
            [sym("sig"), [sym("params"), sym("val"), sym("b1")], [sym("rets"), sym("val")], sym("legacy")],
            [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("b1"), sym("gpr"), 1n]],
            0n,
            0n,
            [sym("entry-copy"), 0n, 0n],
            [sym("calls")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * R703 positive fixtures for `N=0` bitmask `orr-bm0`/`and-bm0`, `SP`-adj preserving tag-tests, store between `orr-r`
 * and `tst-bm`, bounds-checked quote-fixvec indexed load, and GFP `raw-mv` fixnum return across safepoint.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64PosR703Cases() {
  return [
    [
      "a64-r703-pos-orrbm0-es32-gcslot",
      null,
      xavA64CspTDump("xfn_r703p1", 2n, [
        [sym("lbl"), "xfn_r703p1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("orr-bm0"), 16n, 31n, 29n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    [
      "a64-r703-pos-orrbm0-es4-gcslot",
      null,
      xavA64CspTDump("xfn_r703p2", 2n, [
        [sym("lbl"), "xfn_r703p2"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("orr-bm0"), 16n, 31n, 1n, 56n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    [
      "a64-r703-pos-andbm0-es32-gcslot",
      null,
      xavA64CspTDump("xfn_r703p3", 2n, [
        [sym("lbl"), "xfn_r703p3"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("and-bm0"), 16n, 0n, 29n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    [
      "a64-r703-pos-sp-adj-keeps-tagtest",
      null,
      xavA64CspTDump("xfn_r703p4", 2n, [
        [sym("lbl"), "xfn_r703p4"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("and-bm"), 12n, 0n, 0n, 2n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("str-x"), 16n, 31n, 0n],
        [sym("ldr-x"), 16n, 31n, 0n],
        [sym("add-i"), 31n, 31n, 16n],
        [sym("cbnz"), 12n, ".Lskip"],
        [sym("add-i"), 19n, 0n, 8n],
        [sym("bl"), "rt_b_cons"],
        [sym("lbl"), ".Lskip"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    [
      "a64-r703-pos-orr-store-tstbm-mul",
      null,
      xavA64CspTDump("xfn_r703p5", 2n, [
        [sym("lbl"), "xfn_r703p5"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 48n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("orr-r"), 16n, 0n, 1n],
        [sym("stur-x"), 16n, 29n, -40n],
        [sym("tst-bm"), 16n, 0n, 2n],
        [sym("bcond"), "ne", ".Lskip"],
        [sym("mul"), 16n, 0n, 1n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("lbl"), ".Lskip"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    [
      "a64-r703-pos-fxv-bchk-ldur11",
      null,
      xavA64R703FxvDump("xfn_r703p6", [
        [sym("ldur-x"), 2n, 0n, 3n],
        [sym("movz"), 16n, 0n, 0n],
        [sym("cmp-r-lsl"), 16n, 2n, 3n],
        [sym("bcond"), "cs", ".Lskip"],
        [sym("add-r"), 16n, 0n, 16n],
        [sym("ldur-x"), 0n, 16n, 11n],
        [sym("add-i"), 19n, 0n, 8n],
        [sym("bl"), "rt_b_cons"]
      ])
    ],
    ["a64-r703-pos-rawmv-gfp-x23", null, xavA64R703RawmvDump("xfn_r703p7", null)],
    ["a64-csp-pos-r5ub-fix-step8", null, xavA64CspR5ubDump("xfn_r5ub_p1", true, 8n, null)],
    ["a64-csp-pos-r5ub-fix-step1", null, xavA64CspR5ubDump("xfn_r5ub_p2", true, 1n, null)],
    [
      "a64-r14-pos-andbm-merge-intp",
      null,
      xavA64CspTDump("xfn_intp_p1", 2n, [
        [sym("lbl"), "xfn_intp_p1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("and-bm"), 10n, 0n, 0n, 2n],
        [sym("cbz"), 10n, ".Ljoin"],
        [sym("cmp-i"), 10n, 6n],
        [sym("bcond"), "eq", ".Ljoin"],
        [sym("b"), ".Lskip"],
        [sym("lbl"), ".Ljoin"],
        [sym("cbnz"), 10n, ".Lskip"],
        [sym("add-i"), 19n, 0n, 8n],
        [sym("bl"), "rt_b_cons"],
        [sym("lbl"), ".Lskip"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    [
      "a64-r14-pos-cmpi-cmni-fixconst",
      null,
      xavA64CspTDump("xfn_fxc_p1", 2n, [
        [sym("lbl"), "xfn_fxc_p1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("cmp-i"), 0n, 64n],
        [sym("bcond"), "eq", ".Lfx"],
        [sym("cmn-i"), 0n, 32n],
        [sym("bcond"), "ne", ".Lskip"],
        [sym("lbl"), ".Lfx"],
        [sym("add-i"), 19n, 0n, 8n],
        [sym("bl"), "rt_b_cons"],
        [sym("lbl"), ".Lskip"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    ["a64-csp-pos-andbm-gap-raw-spill", null, xavA64CspAndbmGapDump("xfn_abgap_p1", null)]
  ];
}

/**
 * Build a `csp-v1` dump testing `and-bm r src 0 2` separated from `cbnz r` by unrelated instructions (`clob-src-p` nil)
 * vs a clobber of `src` (`clob-src-p` t), followed by a raw-slot spill of `src` across a safepoint and reload into `x17`.
 */
// local
/** @param {string} fname @param {boolean} clobSrcP @returns {readonly unknown[]} */
function xavA64CspAndbmGapDump(fname, clobSrcP) {
  const mid = (al_truthy(clobSrcP) ? [sym("mov-rr"), 1n, 0n] : [sym("sub-i"), 16n, 16n, 8n]);
  const insts = [
    [sym("lbl"), fname],
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("sub-i"), 31n, 31n, 48n],
    [sym("movz"), 16n, 2n, 0n],
    [sym("stp-off"), 19n, 16n, 29n, -2n],
    [sym("movz"), 16n, 7n, 0n],
    [sym("stur-x"), 16n, 29n, -24n],
    [sym("mov-rr"), 19n, 0n],
    [sym("and-bm"), 10n, 1n, 0n, 2n],
    mid,
    [sym("stur-x"), 16n, 29n, -40n],
    [sym("cbnz"), 10n, ".Ltrap"],
    [sym("stur-x"), 1n, 29n, -48n],
    [sym("mov-rr"), 0n, 19n],
    [sym("mov-rr"), 1n, 19n],
    [sym("bl"), "rt_b_cons"],
    [sym("ldur-x"), 17n, 29n, -48n],
    [sym("add-i"), 0n, 17n, 8n],
    [sym("ldur-x"), 19n, 29n, -16n],
    [sym("mov-rr"), 31n, 29n],
    [sym("ldp-post"), 29n, 30n, 31n, 2n],
    [sym("ret")],
    [sym("lbl"), ".Ltrap"],
    [sym("mov-rr"), 0n, 1n],
    [sym("bl"), "rt_err_i64_val"],
    [sym("brk"), 0n]
  ];
  return [
    sym("xa-air-a64-mir-dump-v2"),
    "a64-abgap",
    null,
    [
      sym("air-module"),
      sym("m"),
      [
        sym("func"),
        stringToSymbol(fname),
        [[sym("a"), sym("val")], [sym("p"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [
          sym("block"),
          sym("entry"),
          [[sym("a"), sym("val")], [sym("p"), sym("val")]],
          [sym("="), [sym("b0"), sym("i64")], [sym("l.val.bits"), sym("p")]],
          [sym("="), [sym("t0"), sym("i64")], [sym("l.and"), sym("b0"), [sym("i"), 7n]]],
          [sym("="), [sym("c0"), sym("b1")], [sym("l.eq"), sym("t0"), [sym("i"), 0n]]],
          [sym("br"), sym("c0"), sym("ok"), sym("bad")]
        ],
        [
          sym("block"),
          sym("ok"),
          null,
          [
            sym("="),
            [sym("r"), sym("val")],
            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("a"), sym("a")]
          ],
          [sym("="), [sym("s0"), sym("i64")], [sym("l.add"), sym("b0"), [sym("i"), 8n]]],
          [
            sym("="),
            [sym("rv"), sym("val")],
            [sym("l.fix.word"), sym("s0")],
            [sym("attr"), sym("tag0"), true]
          ],
          [sym("ret"), sym("rv")]
        ],
        [
          sym("block"),
          sym("bad"),
          null,
          [sym("attrs"), sym("cold")],
          [sym("trap"), [sym("sym"), sym("i64")], sym("p")]
        ]
      ]
    ],
    [
      [
        fname,
        2n,
        64n,
        true,
        insts,
        null,
        [
          sym("ev"),
          1n,
          [
            sym("csp-v1"),
            2n,
            7n,
            [
              sym("imap"),
              [sym("fn"), fname],
              [0n, 0n, sym("main"), 9n, 9n],
              [0n, 1n, sym("main"), 9n, 12n],
              [0n, 2n, sym("main"), 12n, 12n],
              [0n, 3n, sym("main"), 12n, 13n],
              [1n, 0n, sym("main"), 13n, 17n],
              [1n, 1n, sym("main"), 17n, 19n],
              [1n, 2n, sym("main"), 19n, 19n],
              [1n, 3n, sym("main"), 19n, 23n],
              [2n, 0n, sym("main"), 23n, 27n]
            ],
            [
              sym("def"),
              ["a", [[sym("main"), -2n, 0n]], "x19"],
              ["p", [[sym("main"), -2n, 0n]], "x1"],
              ["b0", [[sym("main"), -1n, 0n]], "=p"],
              ["t0", [[sym("main"), 9n, 0n]], "x10"],
              ["r", [[sym("main"), 16n, 0n]], "x0"],
              ["s0", [[sym("main"), 18n, 0n]], "x0"],
              ["rv", [[sym("main"), -1n, 0n]], "=s0"]
            ],
            [sym("use")],
            [sym("calls"), [16n, [sym("air"), 1n, 0n, sym("main")], 1n], [25n, [sym("rt"), sym("trap")], 0n]]
          ],
          [sym("air-fn"), fname],
          [
            sym("tier2-v1"),
            [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
            [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
            0n,
            0n,
            [sym("entry-copy"), 0n, 0n],
            [sym("calls")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Build an AIR-bound `-v2` bottom-test loop dump exercising an R5-unboxed `l.val.bits` param (`fix-p`) carried in `x24`
 * across a safepoint call with step `step` and optional GC-slot store (`spill-gc-p`).
 */
// local
/** @param {string} fname @param {boolean} fixP @param {bigint} step @param {boolean} spillGcP @returns {readonly unknown[]} */
function xavA64CspR5ubDump(fname, fixP, step, spillGcP) {
  const pp = (
    al_truthy(fixP)
      ? [sym("p"), sym("val"), [[sym("range"), 0n, 1000n], sym("fix")]]
      : [sym("p"), sym("val")]
  );
  const spIns = (al_truthy(spillGcP) ? [[sym("stur-x"), 24n, 29n, -24n]] : null);
  const ci = (al_truthy(spillGcP) ? 16n : 15n);
  const subI = al_wrap((ci + 2n));
  const hdrI = al_wrap((subI + 1n));
  const doneI = al_wrap((hdrI + 2n));
  const endI = al_wrap((doneI + 7n));
  const insts = append(
    [
      [sym("lbl"), fname],
      [sym("stp-pre"), 29n, 30n, 31n, -2n],
      [sym("mov-rr"), 29n, 31n],
      [sym("sub-i"), 31n, 31n, 48n],
      [sym("movz"), 16n, 2n, 0n],
      [sym("stp-off"), 19n, 16n, 29n, -2n],
      [sym("movz"), 16n, 7n, 0n],
      [sym("stur-x"), 16n, 29n, -24n],
      [sym("stur-x"), 24n, 29n, -40n],
      [sym("mov-rr"), 19n, 0n],
      [sym("mov-rr"), 24n, 1n],
      [sym("b"), ".Lhdr"],
      [sym("lbl"), ".Lbody"],
      [sym("mov-rr"), 0n, 19n],
      [sym("mov-rr"), 1n, 19n]
    ],
    spIns,
    [
      [sym("bl"), "rt_b_cons"],
      [sym("mov-rr"), 19n, 0n],
      [sym("sub-i"), 24n, 24n, step],
      [sym("lbl"), ".Lhdr"],
      [sym("tbz"), 24n, 63n, ".Lbody"],
      [sym("lbl"), ".Ldone"],
      [sym("mov-rr"), 0n, 19n],
      [sym("ldur-x"), 19n, 29n, -16n],
      [sym("ldur-x"), 24n, 29n, -40n],
      [sym("mov-rr"), 31n, 29n],
      [sym("ldp-post"), 29n, 30n, 31n, 2n],
      [sym("ret")]
    ]
  );
  return [
    sym("xa-air-a64-mir-dump-v2"),
    "a64-r5ub",
    null,
    [
      sym("air-module"),
      sym("m"),
      [
        sym("func"),
        stringToSymbol(fname),
        [[sym("a"), sym("val")], pp],
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [
          sym("block"),
          sym("pre"),
          [[sym("a"), sym("val")], pp],
          [sym("="), [sym("_r5ub_0"), sym("i64")], [sym("l.val.bits"), sym("p")]],
          [sym("jump"), sym("entry"), sym("a"), sym("_r5ub_0")]
        ],
        [
          sym("block"),
          sym("entry"),
          [[sym("a1"), sym("val")], [sym("l_0"), sym("i64")]],
          [sym("="), [sym("c"), sym("b1")], [sym("l.ge"), sym("l_0"), [sym("i"), 0n]]],
          [sym("br"), sym("c"), sym("body"), sym("done")]
        ],
        [
          sym("block"),
          sym("body"),
          null,
          [
            sym("="),
            [sym("r"), sym("val")],
            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("a1"), sym("a1")]
          ],
          [sym("="), [sym("l_next"), sym("i64")], [sym("l.sub"), sym("l_0"), [sym("i"), step]]],
          [sym("jump"), sym("entry"), sym("r"), sym("l_next")]
        ],
        [sym("block"), sym("done"), null, [sym("ret"), sym("a1")]]
      ]
    ],
    [
      [
        fname,
        2n,
        64n,
        true,
        insts,
        null,
        [
          sym("ev"),
          1n,
          [
            sym("csp-v1"),
            2n,
            7n,
            [
              sym("imap"),
              [sym("fn"), fname],
              [0n, 0n, sym("main"), 10n, 11n],
              [0n, 1n, sym("main"), 11n, 11n],
              [1n, 0n, sym("main"), 11n, 11n],
              [1n, 1n, sym("main"), 11n, 12n],
              [2n, 0n, sym("main"), 12n, al_wrap((ci + 2n))],
              [2n, 1n, sym("main"), al_wrap((ci + 2n)), doneI],
              [2n, 2n, sym("main"), doneI, doneI],
              [3n, 0n, sym("main"), doneI, endI]
            ],
            [
              sym("def"),
              ["a", [[sym("main"), -2n, 0n]], "x19"],
              ["p", [[sym("main"), -2n, 0n]], "x1"],
              ["a1", [[sym("main"), -2n, 0n]], "x19"],
              ["l_0", [[sym("main"), -2n, 0n]], "x24"],
              ["_r5ub_0", [[sym("main"), 10n, 0n]], "x24"],
              ["r", [[sym("main"), ci, 0n]], "x0"],
              ["l_next", [[sym("main"), subI, 0n]], "x24"]
            ],
            [sym("use")],
            [sym("calls"), [ci, [sym("air"), 2n, 0n, sym("main")], 1n]]
          ],
          [sym("air-fn"), fname],
          [
            sym("tier2-v1"),
            [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
            [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
            0n,
            0n,
            [sym("entry-copy"), 0n, 0n],
            [sym("calls")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Build an AIR-bound `-v2` dump passing a `gcok`-joined heap pointer in `x24` into a `(fix)` block parameter `tp` across
 * a safepoint call, verifying `c0` never upgrades `gcok` to `tag0`.
 */
// local
/** @param {string} fname @returns {readonly unknown[]} */
function xavA64CspC0GcokDump(fname) {
  const insts = [
    [sym("lbl"), fname],
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("sub-i"), 31n, 31n, 48n],
    [sym("movz"), 16n, 2n, 0n],
    [sym("stp-off"), 19n, 16n, 29n, -2n],
    [sym("movz"), 16n, 7n, 0n],
    [sym("stur-x"), 16n, 29n, -24n],
    [sym("stur-x"), 24n, 29n, -40n],
    [sym("mov-rr"), 19n, 0n],
    [sym("cbnz"), 2n, ".Lb1"],
    [sym("mov-rr"), 24n, 1n],
    [sym("b"), ".Lj1"],
    [sym("lbl"), ".Lb1"],
    [sym("mov-rr"), 24n, 0n],
    [sym("lbl"), ".Lj1"],
    [sym("b"), ".Lj2"],
    [sym("lbl"), ".Lj2"],
    [sym("mov-rr"), 0n, 19n],
    [sym("mov-rr"), 1n, 19n],
    [sym("bl"), "rt_b_cons"],
    [sym("mov-rr"), 0n, 24n],
    [sym("ldur-x"), 19n, 29n, -16n],
    [sym("ldur-x"), 24n, 29n, -40n],
    [sym("mov-rr"), 31n, 29n],
    [sym("ldp-post"), 29n, 30n, 31n, 2n],
    [sym("ret")]
  ];
  return [
    sym("xa-air-a64-mir-dump-v2"),
    "a64-c0neg",
    null,
    [
      sym("air-module"),
      sym("m"),
      [
        sym("func"),
        stringToSymbol(fname),
        [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("c"), sym("b1")]],
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [
          sym("block"),
          sym("entry"),
          [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("c"), sym("b1")]],
          [sym("br"), sym("c"), sym("b1"), sym("b2")]
        ],
        [sym("block"), sym("b1"), null, [sym("jump"), sym("j1"), sym("a")]],
        [sym("block"), sym("b2"), null, [sym("jump"), sym("j1"), sym("b")]],
        [sym("block"), sym("j1"), [[sym("m"), sym("val")]], [sym("jump"), sym("j2"), sym("m")]],
        [
          sym("block"),
          sym("j2"),
          [[sym("tp"), sym("val"), [sym("fix")]]],
          [
            sym("="),
            [sym("r"), sym("val")],
            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("a"), sym("a")]
          ],
          [sym("ret"), sym("tp")]
        ]
      ]
    ],
    [
      [
        fname,
        2n,
        64n,
        true,
        insts,
        null,
        [
          sym("ev"),
          1n,
          [
            sym("csp-v1"),
            2n,
            7n,
            [
              sym("imap"),
              [sym("fn"), fname],
              [0n, 0n, sym("main"), 10n, 11n],
              [2n, 0n, sym("main"), 11n, 13n],
              [1n, 0n, sym("main"), 13n, 15n],
              [3n, 0n, sym("main"), 15n, 17n],
              [4n, 0n, sym("main"), 17n, 21n],
              [4n, 1n, sym("main"), 21n, 27n]
            ],
            [
              sym("def"),
              ["a", [[sym("main"), -2n, 0n]], "x19"],
              ["b", [[sym("main"), -2n, 0n]], "x1"],
              ["c", [[sym("main"), -2n, 0n]], "x2"],
              ["m", [[sym("main"), -2n, 0n]], "x24"],
              ["tp", [[sym("main"), -2n, 0n]], "x24"],
              ["r", [[sym("main"), 20n, 0n]], "x0"]
            ],
            [sym("use")],
            [sym("calls"), [20n, [sym("air"), 4n, 0n, sym("main")], 1n]]
          ],
          [sym("air-fn"), fname],
          [
            sym("tier2-v1"),
            [
              sym("sig"),
              [sym("params"), sym("val"), sym("val"), sym("b1")],
              [sym("rets"), sym("val")],
              sym("legacy")
            ],
            [
              sym("layout"),
              [0n, sym("val"), sym("gpr"), 0n],
              [1n, sym("val"), sym("gpr"), 1n],
              [2n, sym("b1"), sym("gpr"), 2n]
            ],
            0n,
            0n,
            [sym("entry-copy"), 0n, 0n],
            [sym("calls")]
          ]
        ]
      ]
    ]
  ];
}

/** Build an AIR-bound AArch64 MIR dump testing two-predecessor `(jump join b)` vs `(jump join (i 40))` with optional reload. */
// local
/** @param {string} fname @param {bigint} w @param {boolean} reloadP @returns {readonly unknown[]} */
function xavA64CspLitI64Dump(fname, w, reloadP) {
  return [
    sym("xa-air-a64-mir-dump-v2"),
    "a64-liti64",
    null,
    [
      sym("air-module"),
      sym("m"),
      [
        sym("func"),
        stringToSymbol(fname),
        [[sym("a"), sym("val")], [sym("b"), sym("i64")], [sym("c"), sym("b1")]],
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [
          sym("block"),
          sym("entry"),
          [[sym("a"), sym("val")], [sym("b"), sym("i64")], [sym("c"), sym("b1")]],
          [sym("br"), sym("c"), sym("b1"), sym("b2")]
        ],
        [sym("block"), sym("b1"), null, [sym("jump"), sym("join"), sym("b")]],
        [sym("block"), sym("b2"), null, [sym("jump"), sym("join"), [sym("i"), 40n]]],
        [
          sym("block"),
          sym("join"),
          [[sym("p"), sym("i64")]],
          [sym("attrs"), sym("cold")],
          [sym("="), [sym("v"), sym("val")], [sym("l.fix.word"), sym("p")], [sym("attr"), sym("tag0"), true]],
          [
            sym("="),
            [sym("r"), sym("val")],
            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("a"), sym("a")]
          ],
          [sym("ret"), sym("v")]
        ]
      ]
    ],
    [
      [
        fname,
        2n,
        32n,
        true,
        [
          [sym("lbl"), fname],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 32n],
          [sym("movz"), 16n, 2n, 0n],
          [sym("stp-off"), 19n, 16n, 29n, -2n],
          [sym("movz"), 16n, 7n, 0n],
          [sym("stur-x"), 16n, 29n, -24n],
          [sym("cbnz"), 2n, ".Lb1"],
          [sym("lbl"), ".Lb2"],
          [sym("movz"), 3n, w, 0n],
          [sym("b"), ".Ljoin"],
          [sym("lbl"), ".Lb1"],
          [sym("mov-rr"), 3n, 1n],
          [sym("lbl"), ".Ljoin"],
          [sym("stur-x"), 3n, 29n, -24n],
          [sym("mov-rr"), 1n, 0n],
          [sym("bl"), "rt_b_cons"],
          (al_truthy(reloadP) ? [sym("ldur-x"), 3n, 29n, -24n] : [sym("movz"), 3n, 0n, 0n]),
          [sym("movz"), 16n, 7n, 0n],
          [sym("stur-x"), 16n, 29n, -24n],
          [sym("mov-rr"), 0n, 3n],
          [sym("ldur-x"), 19n, 29n, -16n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ],
        null,
        [
          sym("ev"),
          1n,
          [
            sym("csp-v1"),
            2n,
            7n,
            [
              sym("imap"),
              [sym("fn"), fname],
              [0n, 0n, sym("main"), 8n, 9n],
              [2n, 0n, sym("main"), 9n, 12n],
              [1n, 0n, sym("main"), 12n, 14n],
              [3n, 0n, sym("main"), 14n, 14n],
              [3n, 1n, sym("main"), 14n, 21n],
              [3n, 2n, sym("main"), 21n, 26n]
            ],
            [
              sym("def"),
              ["a", [[sym("main"), -2n, 0n]], "x0"],
              ["b", [[sym("main"), -2n, 0n]], "x1"],
              ["c", [[sym("main"), -2n, 0n]], "x2"],
              ["p", [[sym("main"), -2n, 0n]], "x3"],
              ["v", [[sym("main"), -1n, 0n]], "=p"],
              ["r", [[sym("main"), 17n, 0n]], "x0"]
            ],
            [sym("use")],
            [sym("calls"), [17n, [sym("air"), 3n, 1n, sym("main")], 1n]],
            [sym("site"), 17n, [sym("plan"), ["x3", sym("val"), -24n]]]
          ],
          [sym("air-fn"), fname],
          [
            sym("tier2-v1"),
            [
              sym("sig"),
              [sym("params"), sym("val"), sym("i64"), sym("b1")],
              [sym("rets"), sym("val")],
              sym("legacy")
            ],
            [
              sym("layout"),
              [0n, sym("val"), sym("gpr"), 0n],
              [1n, sym("i64"), sym("gpr"), 1n],
              [2n, sym("b1"), sym("gpr"), 2n]
            ],
            0n,
            0n,
            [sym("entry-copy"), 0n, 0n],
            [sym("calls")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Build a 2-function AArch64 R1-R4 dump where caller adds 8 to `h`'s return and stores into a GC slot.
 * `mode`: `'ok` (fixnum join), `'nonfix` (mixed edge), `'handler` (`(attrs handler)`), `'entry` (entry backedge), `'switch`.
 */
// local
/** @param {string} prefix @param {string} mode @returns {readonly unknown[]} */
function xavA64R14PhiDump(prefix, mode) {
  const hnm = (prefix + "_h");
  const cnm = (prefix + "_c");
  const hsym = stringToSymbol(hnm);
  const hAir = (al_eq(mode, sym("entry")) ? [
    sym("func"),
    hsym,
    [[sym("x"), sym("val")], [sym("c"), sym("b1")]],
    sym("->"),
    [sym("val")],
    [sym("attrs")],
    [
      sym("block"),
      sym("entry"),
      [[sym("x"), sym("val")], [sym("c"), sym("b1")]],
      [sym("="), [sym("z"), sym("val")], [sym("h.const"), [sym("i"), 0n]]],
      [sym("br"), sym("c"), [sym("done")], [sym("entry"), sym("z"), sym("c")]]
    ],
    [sym("block"), sym("done"), null, [sym("ret"), sym("x")]]
  ] : (al_eq(mode, sym("switch")) ? [
    sym("func"),
    hsym,
    [
      [sym("x"), sym("val"), [sym("fix")]],
      [sym("y"), sym("val")],
      [sym("k"), sym("i64")],
      [sym("c"), sym("b1")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs")],
    [
      sym("block"),
      sym("entry"),
      [
        [sym("x"), sym("val"), [sym("fix")]],
        [sym("y"), sym("val")],
        [sym("k"), sym("i64")],
        [sym("c"), sym("b1")]
      ],
      [sym("br"), sym("c"), [sym("join"), sym("x")], sym("swb")]
    ],
    [
      sym("block"),
      sym("swb"),
      null,
      [
        sym("switch"),
        sym("k"),
        [[[sym("i"), 1n], [sym("join"), sym("y")]]],
        [sym("default"), [sym("join"), sym("x")]]
      ]
    ],
    [sym("block"), sym("join"), [[sym("p"), sym("val")]], [sym("ret"), sym("p")]]
  ] : [
    sym("func"),
    hsym,
    (
      al_eq(mode, sym("nonfix"))
        ? [[sym("x"), sym("val"), [sym("fix")]], [sym("y"), sym("val")], [sym("c"), sym("b1")]]
        : [[sym("x"), sym("val"), [sym("fix")]], [sym("y"), sym("val"), [sym("fix")]], [sym("c"), sym("b1")]]
    ),
    sym("->"),
    [sym("val")],
    [sym("attrs")],
    [
      sym("block"),
      sym("entry"),
      [[sym("x"), sym("val")], [sym("y"), sym("val")], [sym("c"), sym("b1")]],
      [sym("br"), sym("c"), [sym("join"), sym("x")], [sym("join"), sym("y")]]
    ],
    (
      al_eq(mode, sym("handler"))
        ? [
          sym("block"),
          sym("join"),
          [[sym("p"), sym("val")]],
          [sym("attrs"), sym("handler")],
          [sym("ret"), sym("p")]
        ]
        : [sym("block"), sym("join"), [[sym("p"), sym("val")]], [sym("ret"), sym("p")]]
    )
  ]));
  const cAir = (al_eq(mode, sym("entry")) ? [
    sym("func"),
    stringToSymbol(cnm),
    [[sym("x"), sym("val")], [sym("c"), sym("b1")]],
    sym("->"),
    [sym("val")],
    [sym("attrs")],
    [
      sym("block"),
      sym("entry"),
      [[sym("x"), sym("val")], [sym("c"), sym("b1")]],
      [sym("="), [sym("r"), sym("val")], [sym("call"), [sym("sym"), hsym], sym("x"), sym("c")]],
      [sym("ret"), sym("r")]
    ]
  ] : (al_eq(mode, sym("switch")) ? [
    sym("func"),
    stringToSymbol(cnm),
    [
      [sym("x"), sym("val"), [sym("fix")]],
      [sym("y"), sym("val")],
      [sym("k"), sym("i64")],
      [sym("c"), sym("b1")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs")],
    [
      sym("block"),
      sym("entry"),
      [
        [sym("x"), sym("val"), [sym("fix")]],
        [sym("y"), sym("val")],
        [sym("k"), sym("i64")],
        [sym("c"), sym("b1")]
      ],
      [
        sym("="),
        [sym("r"), sym("val")],
        [sym("call"), [sym("sym"), hsym], sym("x"), sym("y"), sym("k"), sym("c")]
      ],
      [sym("ret"), sym("r")]
    ]
  ] : [
    sym("func"),
    stringToSymbol(cnm),
    [[sym("x"), sym("val"), [sym("fix")]], [sym("y"), sym("val")], [sym("c"), sym("b1")]],
    sym("->"),
    [sym("val")],
    [sym("attrs")],
    [
      sym("block"),
      sym("entry"),
      [[sym("x"), sym("val"), [sym("fix")]], [sym("y"), sym("val")], [sym("c"), sym("b1")]],
      [sym("="), [sym("r"), sym("val")], [sym("call"), [sym("sym"), hsym], sym("x"), sym("y"), sym("c")]],
      [sym("ret"), sym("r")]
    ]
  ]));
  return [
    sym("xa-air-a64-mir-dump"),
    "a64-r14-phi",
    null,
    [sym("air-module"), sym("m"), hAir, cAir],
    [
      [hnm, 0n, 16n, true, [[sym("lbl"), hnm], [sym("ret")]], null],
      [
        cnm,
        2n,
        32n,
        true,
        [
          [sym("lbl"), cnm],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 32n],
          [sym("movz"), 16n, 2n, 0n],
          [sym("stp-off"), 19n, 16n, 29n, -2n],
          [sym("movz"), 16n, 7n, 0n],
          [sym("stur-x"), 16n, 29n, -24n],
          [sym("bl"), hnm],
          [sym("add-i"), 1n, 0n, 8n],
          [sym("stur-x"), 1n, 29n, -24n],
          [sym("bl"), "rt_b_cons"],
          [sym("ldur-x"), 19n, 29n, -16n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ],
        null
      ]
    ]
  ];
}

/** Machine-fault negative with re-derived evidence (`want` the rejecting rule's message). */
// local
/** @param {string} nm @param {bigint} ngc @param {readonly unknown[]} insts @param {string} want @returns {readonly unknown[]} */
function xavA64CspMfault(nm, ngc, insts, want) {
  return [nm, null, xavA64CspTDump("xfn_cspm", ngc, insts), want];
}

/** Negative machine-only fixtures: evidence shape, frame and prologue footprint stores (A-CSP-4). */
// local
/** @returns {readonly unknown[]} */
function xavA64NegCspCasesA() {
  const f = xavA64CspFTrapu("xfn_cspn");
  const ev = xavA64CspTEv(f);
  const fm = xavA64CspFTrapu("xfn_cspm");
  const pro = ((ins) => {
    return xavA64CspSubst(fm, [sym("stp-off"), 17n, 17n, 29n, -6n], cons([sym("stp-off"), 17n, 17n, 29n, -6n], ins));
  });
  return [
    [
      "a64-csp-neg-no-ev",
      null,
      [sym("xa-air-a64-mir-dump-v2"), "a64-test", null, null, [["xfn_cspn", 5n, 80n, true, f, null]]],
      "lacks its (ev 1"
    ],
    [
      "a64-csp-neg-no-csp-sec",
      null,
      xavA64CspV2("xfn_cspn", 5n, f, [sym("ev"), 1n, [sym("tier2-v1")]]),
      "lacks its (csp-v1"
    ],
    [
      "a64-csp-neg-unknown-sec",
      null,
      xavA64CspV2("xfn_cspn", 5n, f, append(ev, [[sym("bogus-v9")]])),
      "unknown evidence section"
    ],
    [
      "a64-csp-neg-imap-claim",
      null,
      xavA64CspV2("xfn_cspn", 5n, f, xavA64CspMapSec(ev, ((s) => {
        return xavA64CspSubst(s, [sym("imap")], [[sym("imap"), [sym("fn"), "f"], [0n, 0n, sym("main"), 0n, 1n]]]);
      }))),
      "bindings in a dump without AIR-L"
    ],
    [
      "a64-csp-neg-site-no-air",
      null,
      xavA64CspV2("xfn_cspn", 5n, f, xavA64CspMapSec(ev, ((s) => {
        return append(s, [[sym("site"), 24n, [sym("plan")]]]);
      }))),
      "site record on a noreturn trap call"
    ],
    [
      "a64-csp-neg-use-claim",
      null,
      xavA64CspV2("xfn_cspn", 5n, f, xavA64CspMapSec(ev, ((s) => {
        return xavA64CspSubst(s, [sym("use")], [[sym("use"), [sym("x")]]]);
      }))),
      "malformed (csp-v1"
    ],
    [
      "a64-csp-neg-delete-call",
      null,
      xavA64CspV2("xfn_cspn", 5n, f, xavA64CspMapSec(ev, ((s) => {
        return xavA64CspSubst(s, nth(6n, s), [[sym("calls")]]);
      }))),
      "has no call record"
    ],
    [
      "a64-csp-neg-pend",
      null,
      xavA64CspV2("xfn_cspn", 5n, f, xavA64CspMapSec(ev, ((s) => {
        return cons(nth(0n, s), cons(nth(1n, s), cons(3n, xavA64CspDropN(s, 3n))));
      }))),
      "differs from the prologue"
    ],
    [
      "a64-csp-neg-ngc",
      null,
      xavA64CspV2("xfn_cspn", 4n, f, ev),
      "differs from the entry's counted slots"
    ],
    xavA64CspMfault("a64-csp-neg-pro-stur-d", 5n, pro([[sym("stur-d"), 8n, 29n, -24n]]), "raw, FP or non-root word"),
    xavA64CspMfault("a64-csp-neg-pro-stp-d", 5n, pro([[sym("stp-d-off"), 8n, 9n, 29n, -4n]]), "raw, FP or non-root word"),
    xavA64CspMfault("a64-csp-neg-pro-x23", 5n, pro([[sym("stur-x"), 23n, 29n, -24n]]), "raw, FP or non-root word"),
    xavA64CspMfault("a64-csp-neg-pro-xzr", 5n, pro([[sym("stur-x"), 31n, 29n, -48n]]), "raw, FP or non-root word"),
    xavA64CspMfault("a64-csp-neg-prologue-count", 5n, xavA64CspSubst(fm, [sym("movz"), 16n, 5n, 0n], [[sym("movz"), 16n, 2n, 0n]]), "differs from the entry's counted slots")
  ];
}

/**
 * Negative machine-only fixtures: body stores through x29-derived registers, the count header, raw words in GC slots
 * and clobbered scratch reads (A-CSP-4/6).
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegCspCasesB() {
  const bd = ((ins) => {
    return xavA64CspFBody("xfn_cspm", ins);
  });
  return [
    xavA64CspMfault("a64-csp-neg-str-d-top", 5n, bd([[sym("stur-d"), 0n, 29n, -16n]]), "into the GC slot footprint"),
    xavA64CspMfault("a64-csp-neg-str-d-bottom", 5n, bd([[sym("stur-d"), 0n, 29n, -48n]]), "into the GC slot footprint"),
    xavA64CspMfault("a64-csp-neg-str-w-slot", 5n, bd([[sym("stur-w"), 3n, 29n, -40n]]), "into the GC slot footprint"),
    xavA64CspMfault("a64-csp-neg-hdr-store", 5n, bd([[sym("stur-x"), 2n, 29n, -8n]]), "store to the count header"),
    xavA64CspMfault("a64-csp-neg-mov-x29-d", 5n, bd([[sym("mov-rr"), 8n, 29n], [sym("stur-d"), 0n, 8n, -16n]]), "into the GC slot footprint"),
    xavA64CspMfault("a64-csp-neg-sub-i-x29-d", 5n, bd([[sym("sub-i"), 8n, 29n, 16n], [sym("stur-d"), 0n, 8n, 0n]]), "into the GC slot footprint"),
    xavA64CspMfault("a64-csp-neg-sub-r-hdr", 5n, bd([[sym("movz"), 17n, 8n, 0n], [sym("sub-r"), 17n, 29n, 17n], [sym("stur-x"), 0n, 17n, 0n]]), "store to the count header"),
    xavA64CspMfault("a64-csp-neg-sub-i12-slot", 5n, bd([[sym("sub-i12"), 17n, 29n, 1n], [sym("add-i"), 17n, 17n, 4080n], [sym("stur-d"), 0n, 17n, 0n]]), "into the GC slot footprint"),
    xavA64CspMfault("a64-csp-neg-sub-r-unknown", 5n, bd([[sym("sub-r"), 17n, 29n, 9n], [sym("stur-x"), 0n, 17n, 0n]]), "unknown-offset"),
    xavA64CspMfault("a64-csp-neg-clob-into-slot", 5n, xavA64CspFCall("xfn_cspm", [[sym("stur-x"), 9n, 29n, -24n]]), "a clobbered register"),
    xavA64CspMfault("a64-csp-neg-x16-after-call", 5n, xavA64CspFCall("xfn_cspm", [[sym("mov-rr"), 3n, 16n]]), "x16 read after a call"),
    xavA64CspMfault("a64-csp-neg-x16-fallthrough-lbl", 5n, xavA64CspFCall("xfn_cspm", [[sym("lbl"), 99n], [sym("mov-rr"), 3n, 16n]]), "x16 read after a call"),
    xavA64CspMfault("a64-csp-neg-x9-after-call", 5n, xavA64CspFCall("xfn_cspm", [[sym("mov-rr"), 3n, 9n]]), "x9 read after a call")
  ];
}

/** Negatives over the trap fixtures: forwarding-trap and noreturn-trap origins must match their machine shapes. */
// local
/** @returns {readonly unknown[]} */
function xavA64NegCspCasesC() {
  const tu = xavA64CspFTrapu("xfn_cspt");
  const dv = xavA64CspFDiv("xfn_cspt");
  const evTu = xavA64CspTEv(tu);
  const evDv = xavA64CspTEv(dv);
  const ab = xavA64CspFCall("xfn_cspt", null);
  const cs = ((ev, c) => {
    return xavA64CspMapSec(ev, ((s) => {
      return xavA64CspSubst(s, nth(6n, s), c);
    }));
  });
  return [
    [
      "a64-csp-neg-trap-user-as-trap",
      null,
      xavA64CspV2("xfn_cspt", 5n, tu, cs(evTu, [[sym("calls"), [24n, [sym("rt"), sym("trap")], 0n]]])),
      "does not match its machine shape"
    ],
    [
      "a64-csp-neg-trap-user-brk",
      null,
      xavA64CspV2("xfn_cspt", 5n, xavA64CspSubst(tu, [sym("movz"), 16n, 7n, 0n], [[sym("brk"), 0n], [sym("movz"), 16n, 7n, 0n]]), evTu),
      "does not match its machine shape"
    ],
    [
      "a64-csp-neg-trap-user-no-ret",
      null,
      xavA64CspV2("xfn_cspt", 5n, xavA64CspSubst(tu, [sym("lbl"), 10n], [[sym("lbl"), 10n], [sym("b"), 10n]]), evTu),
      "does not match its machine shape"
    ],
    [
      "a64-csp-neg-trap-user-bne-target",
      null,
      xavA64CspV2("xfn_cspt", 5n, xavA64CspSubst(xavA64CspSubst(tu, [sym("bcond"), "ne", 10n], [[sym("bcond"), "ne", 11n]]), [sym("lbl"), 10n], [[sym("lbl"), 10n], [sym("lbl"), 11n]]), evTu),
      "does not match its machine shape"
    ],
    [
      "a64-csp-neg-trap-user-no-forward",
      null,
      xavA64CspV2("xfn_cspt", 5n, xavA64CspSubst(tu, [sym("str-x"), 16n, 28n, 224n], [[sym("nop")]]), evTu),
      "does not match its machine shape"
    ],
    [
      "a64-csp-neg-air-rt-b-error-as-trap-user",
      null,
      xavA64CspV2("xfn_cspt", 5n, ab, cs(xavA64CspTEv(ab), [[sym("calls"), [24n, [sym("rt"), sym("trap-user")], 0n]]])),
      "does not match its machine shape"
    ],
    [
      "a64-csp-neg-div-trap-as-call",
      null,
      xavA64CspV2("xfn_cspt", 0n, dv, cs(evDv, [[sym("calls"), [16n, [sym("call"), "rt_div_zero"], 1n], [21n, [sym("rt"), sym("trap")], 0n]]])),
      "does not match its machine shape"
    ],
    [
      "a64-csp-neg-div-trap-as-trap-user",
      null,
      xavA64CspV2("xfn_cspt", 0n, dv, cs(evDv, [[sym("calls"), [16n, [sym("rt"), sym("trap-user")], 0n], [21n, [sym("rt"), sym("trap")], 0n]]])),
      "does not match its machine shape"
    ],
    [
      "a64-csp-neg-sp-bit",
      null,
      xavA64CspV2("xfn_cspt", 5n, ab, cs(xavA64CspTEv(ab), [[sym("calls"), [24n, [sym("call"), "rt_b_error"], 0n]]])),
      "recorded safepoint bit"
    ],
    [
      "a64-csp-neg-dup-call",
      null,
      xavA64CspV2("xfn_cspt", 5n, ab, cs(xavA64CspTEv(ab), [[sym("calls"), [24n, [sym("call"), "rt_b_error"], 1n], [24n, [sym("call"), "rt_b_error"], 1n]]])),
      "duplicate call record"
    ]
  ];
}

/** Build an unprivileged AIR-bound AArch64 MIR dump with one function `fname` and instruction list `insts`. */
// local
/** @param {string} fname @param {readonly unknown[]} insts @returns {readonly unknown[]} */
function xavA64L2AirDump(fname, insts) {
  return [
    sym("xa-air-a64-mir-dump-v2"),
    "l2-neg",
    null,
    [
      sym("air-module"),
      sym("m"),
      [
        sym("func"),
        stringToSymbol(fname),
        [[sym("a"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [sym("block"), sym("b0"), [[sym("a"), sym("val")]], [sym("ret"), sym("a")]]
      ]
    ],
    [[fname, 0n, 16n, true, insts, null, [sym("ev"), 1n]]]
  ];
}

/** L2-Opus (privileged D4a/system opcodes in unprivileged AArch64 AIR-bound MIR) and L1-Opus (large rt_alloc > 32768 B). */
// local
/** @returns {readonly unknown[]} */
function xavA64NegL2Cases() {
  return [
    [
      "l2-neg-a64-unpriv-air-msr",
      null,
      xavA64L2AirDump("xfn_a64l2_1", [
        [sym("lbl"), "xfn_a64l2_1"],
        [sym("msr-sysreg"), 0n, 24345n],
        [sym("movz"), 0n, 7n, 0n],
        [sym("ret")]
      ]),
      "xfn_a64l2_1@1: forbidden privileged/system instruction in unprivileged AIR-bound MIR: msr-sysreg"
    ],
    [
      "l2-neg-a64-unpriv-air-dc-ivac",
      null,
      xavA64L2AirDump("xfn_a64l2_2", [[sym("lbl"), "xfn_a64l2_2"], [sym("dc-ivac"), 0n], [sym("movz"), 0n, 7n, 0n], [sym("ret")]]),
      "xfn_a64l2_2@1: forbidden privileged/system instruction in unprivileged AIR-bound MIR: dc-ivac"
    ],
    [
      "l2-neg-a64-unpriv-air-wfi-dead",
      null,
      xavA64L2AirDump("xfn_a64l2_3", [[sym("lbl"), "xfn_a64l2_3"], [sym("movz"), 0n, 7n, 0n], [sym("ret")], [sym("wfi")]]),
      "xfn_a64l2_3@3: forbidden privileged/system instruction in unprivileged AIR-bound MIR: wfi"
    ],
    [
      "l1-neg-a64-x27-large-rt-alloc",
      null,
      xavA64CspTDump("xfn_a64l1_1", 0n, [
        [sym("lbl"), "xfn_a64l1_1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("movz"), 0n, 16n, 1n],
        [sym("bl"), "rt_alloc"],
        [sym("add-i"), 27n, 0n, 8n],
        [sym("movz"), 0n, 7n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "xfn_a64l1_1@6: unaligned or unchecked batch bump on x27 after rt_alloc"
    ],
    [
      "a64-neg-x27-unbounded-add-r",
      null,
      xavA64CspTDump("xfn_x27_n1", 0n, [
        [sym("lbl"), "xfn_x27_n1"],
        [sym("add-r"), 16n, 27n, 0n],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Lslow"],
        [sym("mov-rr"), 27n, 16n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")],
        [sym("lbl"), ".Lslow"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_n1@4: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-neg-const-add-r",
      null,
      xavA64CspTDump("xfn_x27_n2", 0n, [
        [sym("lbl"), "xfn_x27_n2"],
        [sym("movn"), 1n, 7n, 0n],
        [sym("add-r"), 16n, 27n, 1n],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Lslow"],
        [sym("mov-rr"), 27n, 16n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")],
        [sym("lbl"), ".Lslow"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_n2@5: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-unaligned-add-i",
      null,
      xavA64CspTDump("xfn_x27_n3", 0n, [
        [sym("lbl"), "xfn_x27_n3"],
        [sym("add-i"), 16n, 27n, 3n],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Lslow"],
        [sym("mov-rr"), 27n, 16n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")],
        [sym("lbl"), ".Lslow"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_n3@4: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-bounded-unaligned-add-r",
      null,
      xavA64CspTDump("xfn_x27_n4", 0n, [
        [sym("lbl"), "xfn_x27_n4"],
        [sym("movz"), 16n, 8192n, 1n],
        [sym("cmp-r"), 0n, 16n],
        [sym("bcond"), "hi", ".Lslow"],
        [sym("add-r"), 16n, 27n, 0n],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Lslow"],
        [sym("mov-rr"), 27n, 16n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")],
        [sym("lbl"), ".Lslow"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_n4@7: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-stale-hp-pre-across-call",
      null,
      xavA64CspTDump("xfn_x27_n6", 0n, [
        [sym("lbl"), "xfn_x27_n6"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("stp-off"), 19n, 20n, 31n, 0n],
        [sym("add-i"), 19n, 27n, 16n],
        [sym("movz"), 0n, 16n, 0n],
        [sym("bl"), "rt_alloc"],
        [sym("cmp-r"), 19n, 26n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("mov-rr"), 27n, 19n],
        [sym("lbl"), ".Ls"],
        [sym("ldp-off"), 19n, 20n, 31n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("movz"), 0n, 7n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_n6@10: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-stale-dyn-hp-pre-across-call",
      null,
      xavA64CspTDump("xfn_x27_n7", 0n, [
        [sym("lbl"), "xfn_x27_n7"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("stp-off"), 19n, 20n, 31n, 0n],
        [sym("movz"), 16n, 64n, 0n],
        [sym("cmp-r"), 0n, 16n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("and-bm"), 0n, 0n, 61n, 60n],
        [sym("add-r"), 19n, 27n, 0n],
        [sym("movz"), 0n, 16n, 0n],
        [sym("bl"), "rt_alloc"],
        [sym("cmp-r"), 19n, 26n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("mov-rr"), 27n, 19n],
        [sym("lbl"), ".Ls"],
        [sym("ldp-off"), 19n, 20n, 31n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("movz"), 0n, 7n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_n7@14: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-stale-hp-cand-across-call",
      null,
      xavA64CspTDump("xfn_x27_n8", 0n, [
        [sym("lbl"), "xfn_x27_n8"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("stp-off"), 19n, 20n, 31n, 0n],
        [sym("add-i"), 19n, 27n, 16n],
        [sym("cmp-r"), 19n, 26n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("movz"), 0n, 16n, 0n],
        [sym("bl"), "rt_alloc"],
        [sym("mov-rr"), 27n, 19n],
        [sym("lbl"), ".Ls"],
        [sym("ldp-off"), 19n, 20n, 31n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("movz"), 0n, 7n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_n8@10: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-aligned-unbounded-add-r",
      null,
      xavA64CspTDump("xfn_x27_n5", 0n, [
        [sym("lbl"), "xfn_x27_n5"],
        [sym("and-bm"), 0n, 0n, 61n, 60n],
        [sym("add-r"), 16n, 27n, 0n],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Lslow"],
        [sym("mov-rr"), 27n, 16n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")],
        [sym("lbl"), ".Lslow"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_n5@5: corrupted heap pointer x27"
    ],
    [
      "t2-neg-a64-raw-mv-stur-tc216",
      null,
      [
        sym("xa-air-a64-mir-dump-v2"),
        "a64-t2",
        null,
        [
          sym("air-module"),
          "m",
          [
            sym("func"),
            "f_rmv",
            [[sym("x"), sym("val")], [sym("y"), sym("val")]],
            sym("->"),
            [sym("val"), sym("val")],
            [sym("attrs"), [sym("conv"), sym("raw-mv")]],
            [
              sym("block"),
              sym("entry"),
              [[sym("x"), sym("val")], [sym("y"), sym("val")]],
              [sym("ret"), sym("x"), sym("y")]
            ]
          ]
        ],
        [
          [
            "xfn_f_rmv",
            0n,
            16n,
            null,
            [[sym("lbl"), "xfn_f_rmv"], [sym("stur-x"), 31n, 28n, 216n], [sym("ret")]],
            null,
            [
              sym("ev"),
              1n,
              [
                sym("csp-v1"),
                0n,
                -1n,
                [sym("imap"), [sym("fn"), "f_rmv"], [0n, 0n, sym("main"), 1n, 3n]],
                [sym("def"), ["x", [[sym("main"), -2n, 0n]], "x0"], ["y", [[sym("main"), -2n, 0n]], "x1"]],
                [sym("use")],
                [sym("calls")]
              ],
              [sym("air-fn"), "f_rmv"],
              [
                sym("tier2-v1"),
                [
                  sym("sig"),
                  [sym("params"), sym("val"), sym("val")],
                  [sym("rets"), sym("val"), sym("val")],
                  [sym("raw-mv")]
                ],
                [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
                [sym("calls")]
              ]
            ]
          ]
        ]
      ],
      "xfn_f_rmv@1: raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263)"
    ]
  ];
}

/** Pin fixtures for AArch64 x27 bump bounds/alignment/merge, raw-mv TC with call, and non-x28 TC copy stores. */
// local
/** @returns {readonly unknown[]} */
function xavA64NegX27PinCases() {
  return [
    [
      "a64-neg-x27-cmp-r-signed-gt",
      null,
      xavA64CspTDump("xfn_x27_c04", 0n, [
        [sym("lbl"), "xfn_x27_c04"],
        [sym("movz"), 16n, 64n, 0n],
        [sym("cmp-r"), 0n, 16n],
        [sym("bcond"), "gt", ".Ls"],
        [sym("and-bm"), 0n, 0n, 61n, 60n],
        [sym("add-r"), 16n, 27n, 0n],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("mov-rr"), 27n, 16n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")],
        [sym("lbl"), ".Ls"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_c04@8: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-cmp-r-1g-hi",
      null,
      xavA64CspTDump("xfn_x27_h02", 0n, [
        [sym("lbl"), "xfn_x27_h02"],
        [sym("movz"), 16n, 16384n, 1n],
        [sym("cmp-r"), 0n, 16n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("and-bm"), 0n, 0n, 61n, 60n],
        [sym("add-r"), 16n, 27n, 0n],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("mov-rr"), 27n, 16n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")],
        [sym("lbl"), ".Ls"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_h02@8: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-cmp-r-flag-collision",
      null,
      xavA64CspTDump("xfn_x27_c02", 0n, [
        [sym("lbl"), "xfn_x27_c02"],
        [sym("movz"), 16n, 4n, 0n],
        [sym("movk"), 16n, 32768n, 1n],
        [sym("cmp-r"), 0n, 16n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("and-bm"), 0n, 0n, 61n, 60n],
        [sym("add-r"), 16n, 27n, 0n],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("mov-rr"), 27n, 16n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")],
        [sym("lbl"), ".Ls"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_c02@9: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-const-unaligned-add-r",
      null,
      xavA64CspTDump("xfn_x27_h04", 0n, [
        [sym("lbl"), "xfn_x27_h04"],
        [sym("movz"), 1n, 12n, 0n],
        [sym("add-r"), 16n, 27n, 1n],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("mov-rr"), 27n, 16n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")],
        [sym("lbl"), ".Ls"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_h04@5: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-chain-unaligned-step",
      null,
      xavA64CspTDump("xfn_x27_h10", 0n, [
        [sym("lbl"), "xfn_x27_h10"],
        [sym("add-i"), 16n, 27n, 8n],
        [sym("add-i"), 17n, 16n, 7n],
        [sym("cmp-r"), 17n, 26n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("mov-rr"), 27n, 17n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")],
        [sym("lbl"), ".Ls"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_h10@5: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-aligned-plus-add-i4",
      null,
      xavA64CspTDump("xfn_x27_h12", 0n, [
        [sym("lbl"), "xfn_x27_h12"],
        [sym("movz"), 16n, 64n, 0n],
        [sym("and-bm"), 0n, 0n, 61n, 60n],
        [sym("add-i"), 0n, 0n, 4n],
        [sym("cmp-r"), 0n, 16n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("add-r"), 16n, 27n, 0n],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("mov-rr"), 27n, 16n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")],
        [sym("lbl"), ".Ls"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_h12@9: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-ubfm-lsl2",
      null,
      xavA64CspTDump("xfn_x27_h14", 0n, [
        [sym("lbl"), "xfn_x27_h14"],
        [sym("movz"), 16n, 64n, 0n],
        [sym("cmp-r"), 0n, 16n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("ubfm"), 0n, 0n, 62n, 61n],
        [sym("add-r"), 16n, 27n, 0n],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("mov-rr"), 27n, 16n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")],
        [sym("lbl"), ".Ls"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_h14@8: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-movrr-unaligned",
      null,
      xavA64CspTDump("xfn_x27_h15", 0n, [
        [sym("lbl"), "xfn_x27_h15"],
        [sym("add-i"), 17n, 27n, 8n],
        [sym("mov-rr"), 1n, 0n],
        [sym("movz"), 16n, 64n, 0n],
        [sym("cmp-r"), 1n, 16n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("add-r"), 16n, 27n, 1n],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("mov-rr"), 27n, 16n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")],
        [sym("lbl"), ".Ls"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_h15@9: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-andbm-lowmask",
      null,
      xavA64CspTDump("xfn_x27_h16", 0n, [
        [sym("lbl"), "xfn_x27_h16"],
        [sym("add-i"), 17n, 27n, 8n],
        [sym("and-bm"), 0n, 0n, 0n, 5n],
        [sym("add-r"), 16n, 27n, 0n],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("mov-rr"), 27n, 16n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")],
        [sym("lbl"), ".Ls"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_h16@6: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-aligned-then-ldrb",
      null,
      xavA64CspTDump("xfn_x27_h17", 0n, [
        [sym("lbl"), "xfn_x27_h17"],
        [sym("add-i"), 17n, 27n, 8n],
        [sym("and-bm"), 0n, 0n, 61n, 60n],
        [sym("ldr-b"), 0n, 1n, 0n],
        [sym("add-r"), 16n, 27n, 0n],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("mov-rr"), 27n, 16n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")],
        [sym("lbl"), ".Ls"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_h17@7: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-merge-nonempty-align",
      null,
      xavA64CspTDump("xfn_x27_h18", 0n, [
        [sym("lbl"), "xfn_x27_h18"],
        [sym("add-i"), 17n, 27n, 8n],
        [sym("and-bm"), 1n, 1n, 61n, 60n],
        [sym("movz"), 16n, 64n, 0n],
        [sym("cmp-r"), 0n, 16n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("cbz"), 2n, ".Lj"],
        [sym("and-bm"), 0n, 0n, 61n, 60n],
        [sym("lbl"), ".Lj"],
        [sym("add-r"), 16n, 27n, 0n],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("mov-rr"), 27n, 16n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")],
        [sym("lbl"), ".Ls"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_h18@12: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-merge-left-delta",
      null,
      xavA64CspTDump("xfn_x27_h19", 0n, [
        [sym("lbl"), "xfn_x27_h19"],
        [sym("cbz"), 2n, ".La"],
        [sym("add-i"), 16n, 27n, 8n],
        [sym("b"), ".Lj"],
        [sym("lbl"), ".La"],
        [sym("add-i"), 17n, 27n, 8n],
        [sym("sub-i"), 16n, 27n, 64n],
        [sym("lbl"), ".Lj"],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("mov-rr"), 27n, 16n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")],
        [sym("lbl"), ".Ls"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_h19@10: corrupted heap pointer x27"
    ],
    [
      "a64-neg-x27-merge-right-delta",
      null,
      xavA64CspTDump("xfn_x27_h19b", 0n, [
        [sym("lbl"), "xfn_x27_h19b"],
        [sym("cbz"), 2n, ".La"],
        [sym("add-i"), 17n, 27n, 8n],
        [sym("sub-i"), 16n, 27n, 64n],
        [sym("b"), ".Lj"],
        [sym("lbl"), ".La"],
        [sym("add-i"), 16n, 27n, 8n],
        [sym("lbl"), ".Lj"],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Ls"],
        [sym("mov-rr"), 27n, 16n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")],
        [sym("lbl"), ".Ls"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("ret")]
      ]),
      "xfn_x27_h19b@10: corrupted heap pointer x27"
    ],
    [
      "t2-neg-a64-raw-mv-xzr216-with-call",
      null,
      [
        sym("xa-air-a64-mir-dump-v2"),
        "a64-t2",
        null,
        [
          sym("air-module"),
          "m",
          [
            sym("func"),
            "f_rmv2",
            [[sym("x"), sym("val")], [sym("y"), sym("val")]],
            sym("->"),
            [sym("val"), sym("val")],
            [sym("attrs"), [sym("conv"), sym("raw-mv")]],
            [
              sym("block"),
              sym("entry"),
              [[sym("x"), sym("val")], [sym("y"), sym("val")]],
              [sym("ret"), sym("x"), sym("y")]
            ]
          ]
        ],
        [
          [
            "xfn_f_rmv2",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_f_rmv2"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 16n],
              [sym("stur-x"), 31n, 28n, 216n],
              [sym("movz"), 0n, 16n, 0n],
              [sym("bl"), "rt_alloc"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("add-i"), 31n, 31n, 16n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ],
            null,
            [
              sym("ev"),
              1n,
              [
                sym("csp-v1"),
                0n,
                -1n,
                [sym("imap"), [sym("fn"), "f_rmv2"], [0n, 0n, sym("main"), 1n, 12n]],
                [sym("def"), ["x", [[sym("main"), -2n, 0n]], "x0"], ["y", [[sym("main"), -2n, 0n]], "x1"]],
                [sym("use")],
                [sym("calls"), [6n, [sym("rt"), sym("alloc")], 1n]]
              ],
              [sym("air-fn"), "f_rmv2"],
              [
                sym("tier2-v1"),
                [
                  sym("sig"),
                  [sym("params"), sym("val"), sym("val")],
                  [sym("rets"), sym("val"), sym("val")],
                  [sym("raw-mv")]
                ],
                [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
                [sym("calls")]
              ]
            ]
          ]
        ]
      ],
      "xfn_f_rmv2@4: raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263)"
    ],
    [
      "t2-neg-a64-raw-mv-tc232-copy",
      null,
      [
        sym("xa-air-a64-mir-dump-v2"),
        "a64-t2",
        null,
        [
          sym("air-module"),
          "m",
          [
            sym("func"),
            "f_rmv3",
            [[sym("x"), sym("val")], [sym("y"), sym("val")]],
            sym("->"),
            [sym("val"), sym("val")],
            [sym("attrs"), [sym("conv"), sym("raw-mv")]],
            [
              sym("block"),
              sym("entry"),
              [[sym("x"), sym("val")], [sym("y"), sym("val")]],
              [sym("ret"), sym("x"), sym("y")]
            ]
          ]
        ],
        [
          [
            "xfn_f_rmv3",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_f_rmv3"],
              [sym("add-i"), 5n, 28n, 232n],
              [sym("stur-x"), 31n, 5n, 0n],
              [sym("ret")]
            ],
            null,
            [
              sym("ev"),
              1n,
              [
                sym("csp-v1"),
                0n,
                -1n,
                [sym("imap"), [sym("fn"), "f_rmv3"], [0n, 0n, sym("main"), 1n, 4n]],
                [sym("def"), ["x", [[sym("main"), -2n, 0n]], "x0"], ["y", [[sym("main"), -2n, 0n]], "x1"]],
                [sym("use")],
                [sym("calls")]
              ],
              [sym("air-fn"), "f_rmv3"],
              [
                sym("tier2-v1"),
                [
                  sym("sig"),
                  [sym("params"), sym("val"), sym("val")],
                  [sym("rets"), sym("val"), sym("val")],
                  [sym("raw-mv")]
                ],
                [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
                [sym("calls")]
              ]
            ]
          ]
        ]
      ],
      "xfn_f_rmv3@2: raw-mv function must not write TC mv-count/mv-marker/mv-roots through non-x28 TC copy [x28 + 232]"
    ],
    [
      "t2-neg-a64-raw-mv-tc240-strx-copy",
      null,
      [
        sym("xa-air-a64-mir-dump-v2"),
        "a64-t2",
        null,
        [
          sym("air-module"),
          "m",
          [
            sym("func"),
            "f_rmv4",
            [[sym("x"), sym("val")], [sym("y"), sym("val")]],
            sym("->"),
            [sym("val"), sym("val")],
            [sym("attrs"), [sym("conv"), sym("raw-mv")]],
            [
              sym("block"),
              sym("entry"),
              [[sym("x"), sym("val")], [sym("y"), sym("val")]],
              [sym("ret"), sym("x"), sym("y")]
            ]
          ]
        ],
        [
          [
            "xfn_f_rmv4",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_f_rmv4"],
              [sym("add-i"), 5n, 28n, 8n],
              [sym("str-x"), 0n, 5n, 240n],
              [sym("ret")]
            ],
            null,
            [
              sym("ev"),
              1n,
              [
                sym("csp-v1"),
                0n,
                -1n,
                [sym("imap"), [sym("fn"), "f_rmv4"], [0n, 0n, sym("main"), 1n, 4n]],
                [sym("def"), ["x", [[sym("main"), -2n, 0n]], "x0"], ["y", [[sym("main"), -2n, 0n]], "x1"]],
                [sym("use")],
                [sym("calls")]
              ],
              [sym("air-fn"), "f_rmv4"],
              [
                sym("tier2-v1"),
                [
                  sym("sig"),
                  [sym("params"), sym("val"), sym("val")],
                  [sym("rets"), sym("val"), sym("val")],
                  [sym("raw-mv")]
                ],
                [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
                [sym("calls")]
              ]
            ]
          ]
        ]
      ],
      "xfn_f_rmv4@2: raw-mv function must not write TC mv-count/mv-marker/mv-roots through non-x28 TC copy [x28 + 248]"
    ]
  ];
}

/** Helper building a `-v1` AArch64 MIR dump with explicit `ngc` so `xav-a64-gc-r14-verify-mod` is exercised directly. */
// local
/** @param {string} fname @param {bigint} ngc @param {readonly unknown[]} insts @returns {readonly unknown[]} */
function xavA64R14V1(fname, ngc, insts) {
  return [sym("xa-air-a64-mir-dump"), "a64-test", null, null, [[fname, ngc, 64n, true, insts]]];
}

/** P9-2 AArch64 GC-root value-kind R1-R4 negative fault-injection fixtures (13 cases covering R1, R2, R3, R4). */
// local
/** @returns {readonly unknown[]} */
function xavA64NegGcR14Cases() {
  return [
    [
      "a64-r14-neg-r1-uninit-slot",
      null,
      xavA64CspTDump("xfn_r14n1", 2n, [
        [sym("lbl"), "xfn_r14n1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r14-neg-r1-raw-alu-slot",
      null,
      xavA64CspTDump("xfn_r14n2", 2n, [
        [sym("lbl"), "xfn_r14n2"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("add-i"), 1n, 0n, 1n],
        [sym("stur-x"), 1n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r14-neg-r1-raw-x19",
      null,
      xavA64CspTDump("xfn_r14n3", 2n, [
        [sym("lbl"), "xfn_r14n3"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("sbfm"), 19n, 0n, 3n, 63n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-r14-neg-r1-fmov-x20",
      null,
      xavA64CspTDump("xfn_r14n4", 2n, [
        [sym("lbl"), "xfn_r14n4"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 20n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("fmov-xd"), 20n, 0n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 20n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x20"
    ],
    [
      "a64-r14-neg-r1-raw-stack-smuggle",
      null,
      xavA64CspTDump("xfn_r14n5", 2n, [
        [sym("lbl"), "xfn_r14n5"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 48n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("add-i"), 1n, 0n, 1n],
        [sym("stur-x"), 1n, 29n, -32n],
        [sym("ldur-x"), 2n, 29n, -32n],
        [sym("stur-x"), 2n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r14-neg-r3-post-call-scratch",
      null,
      xavA64CspTDump("xfn_r14n6", 2n, [
        [sym("lbl"), "xfn_r14n6"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("stur-x"), 1n, 29n, -24n],
        [sym("movz"), 1n, 7n, 0n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r14-neg-r2-fp-in-gc-slot",
      null,
      xavA64R14V1("xfn_r14n7", 2n, [
        [sym("lbl"), "xfn_r14n7"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("str-d"), 0n, 31n, 8n],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R2 violation: unboxed float/narrow write"
    ],
    [
      "a64-r14-neg-r2-simd-in-gc-slot",
      null,
      xavA64R14V1("xfn_r14n8", 3n, [
        [sym("lbl"), "xfn_r14n8"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 48n],
        [sym("movz"), 16n, 3n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stp-off"), 16n, 16n, 29n, -4n],
        [sym("str-q"), 0n, 31n, 16n],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R2 violation: unboxed SIMD write"
    ],
    [
      "a64-r14-neg-r2-narrow-in-gc-slot",
      null,
      xavA64R14V1("xfn_r14n9", 2n, [
        [sym("lbl"), "xfn_r14n9"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("str-w"), 0n, 31n, 8n],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R2 violation: unboxed float/narrow write"
    ],
    [
      "a64-r14-neg-r3-corrupt-hdr",
      null,
      xavA64R14V1("xfn_r14n10", 2n, [
        [sym("lbl"), "xfn_r14n10"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("str-x"), 0n, 31n, 24n],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R3/R4 violation: non-constant or invalid GC frame header"
    ],
    [
      "a64-r14-neg-r4-missing-hdr",
      null,
      xavA64R14V1("xfn_r14n11", 2n, [
        [sym("lbl"), "xfn_r14n11"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("bl"), "rt_b_cons"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R4 violation: GC-capable call rt_b_cons without counted frame header"
    ],
    [
      "a64-r14-neg-r4-hdr-too-small",
      null,
      xavA64R14V1("xfn_r14n12", 3n, [
        [sym("lbl"), "xfn_r14n12"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 48n],
        [sym("movz"), 16n, 1n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R4 violation: GC frame header count N=1 < required 3"
    ],
    [
      "a64-r14-neg-r4-csroot-in-raw",
      null,
      xavA64R14V1("xfn_r14n13", 2n, [
        [sym("lbl"), "xfn_r14n13"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 48n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stur-x"), 16n, 29n, -8n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stp-off"), 16n, 16n, 29n, -3n],
        [sym("stur-x"), 19n, 29n, -32n],
        [sym("mov-rr"), 19n, 0n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -32n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R4 violation: modified callee-saved GC root reg x19 not saved in counted GC slot"
    ],
    [
      "a64-r14-neg-r1-unguarded-param-add",
      null,
      xavA64R14V1("xfn_r14n14", 2n, [
        [sym("lbl"), "xfn_r14n14"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("add-r"), 1n, 0n, 0n],
        [sym("stur-x"), 1n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r14-neg-r1-unrelated-cbz-tst",
      null,
      xavA64R14V1("xfn_r14n15", 2n, [
        [sym("lbl"), "xfn_r14n15"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("movz"), 8n, 1n, 0n],
        [sym("movz"), 1n, 0n, 0n],
        [sym("tst-bm"), 8n, 0n, 2n],
        [sym("cbz"), 1n, ".Ltaken"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")],
        [sym("lbl"), ".Ltaken"],
        [sym("stur-x"), 8n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r14-neg-r2-unaligned-stur-gc",
      null,
      xavA64R14V1("xfn_r14n16", 3n, [
        [sym("lbl"), "xfn_r14n16"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 48n],
        [sym("movz"), 16n, 3n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stp-off"), 16n, 16n, 29n, -4n],
        [sym("movz"), 8n, 1n, 0n],
        [sym("stur-x"), 8n, 29n, -31n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R2/R3 violation: unaligned store (stur-x) overlaps GC-root or header slots"
    ],
    [
      "a64-r14-neg-r4-uncounted-csroot",
      null,
      xavA64R14V1("xfn_r14n17", 0n, [
        [sym("lbl"), "xfn_r14n17"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("stur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 19n, 0n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R4 violation: modified callee-saved GC root reg x19 not saved in counted GC slot"
    ],
    [
      "a64-r14-neg-r2-movrr-fp-alias",
      null,
      xavA64R14V1("xfn_r14n18", 2n, [
        [sym("lbl"), "xfn_r14n18"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("mov-rr"), 8n, 29n],
        [sym("stur-d"), 0n, 8n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R2 violation: unboxed float/narrow write"
    ]
  ];
}

/** Extra P9-2 R1-R4 negative fixtures pinning strict pfix closure on ubfm/lslv/madd/and-r-lsl & killed mod-8 aliases. */
// local
/** @returns {readonly unknown[]} */
function xavA64NegGcR14CasesB() {
  return [
    [
      "a64-r14-neg-r1-copied-fp-alias-kill",
      null,
      xavA64CspTDump("xfn_r14n5b", 2n, [
        [sym("lbl"), "xfn_r14n5b"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("stur-x"), 0n, 29n, -24n],
        [sym("ldur-x"), 10n, 29n, -24n],
        [sym("mov-rr"), 11n, 29n],
        [sym("movz"), 12n, 7n, 0n],
        [sym("stur-x"), 12n, 11n, -24n],
        [sym("tst-bm"), 10n, 0n, 2n],
        [sym("bcond"), "ne", 1n],
        [sym("ldur-x"), 13n, 29n, -24n],
        [sym("ubfm"), 13n, 13n, 63n, 62n],
        [sym("stur-x"), 13n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("lbl"), 1n],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r14-neg-r1-cmprlsl-clobbers-tst",
      null,
      xavA64CspTDump("xfn_r14n5c", 2n, [
        [sym("lbl"), "xfn_r14n5c"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("ldur-x"), 10n, 29n, -24n],
        [sym("tst-bm"), 10n, 0n, 2n],
        [sym("movz"), 11n, 0n, 0n],
        [sym("cmp-r-lsl"), 11n, 11n, 1n],
        [sym("bcond"), "ne", 1n],
        [sym("ldur-x"), 13n, 29n, -24n],
        [sym("ubfm"), 13n, 13n, 63n, 62n],
        [sym("stur-x"), 13n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("lbl"), 1n],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r14-neg-r1-ubfm-lsl1-raw",
      null,
      xavA64R14V1("xfn_r14n17", 2n, [
        [sym("lbl"), "xfn_r14n17"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("movz"), 8n, 1n, 0n],
        [sym("ubfm"), 8n, 8n, 63n, 62n],
        [sym("stur-x"), 8n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r14-neg-r1-lslv-raw",
      null,
      xavA64R14V1("xfn_r14n18", 2n, [
        [sym("lbl"), "xfn_r14n18"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("movz"), 8n, 1n, 0n],
        [sym("movz"), 1n, 3n, 0n],
        [sym("lslv"), 8n, 8n, 1n],
        [sym("stur-x"), 8n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r14-neg-r1-madd-raw-acc",
      null,
      xavA64R14V1("xfn_r14n19", 2n, [
        [sym("lbl"), "xfn_r14n19"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("movz"), 1n, 8n, 0n],
        [sym("movz"), 2n, 3n, 0n],
        [sym("movz"), 8n, 1n, 0n],
        [sym("madd"), 8n, 1n, 2n, 8n],
        [sym("stur-x"), 8n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r14-neg-r1-and-r-lsl-raw",
      null,
      xavA64R14V1("xfn_r14n20", 2n, [
        [sym("lbl"), "xfn_r14n20"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("movz"), 8n, 5n, 0n],
        [sym("movz"), 1n, 1n, 0n],
        [sym("and-r-lsl"), 8n, 8n, 1n, 2n],
        [sym("stur-x"), 8n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r14-neg-r1-mod8-alias-killed",
      null,
      xavA64R14V1("xfn_r14n21", 2n, [
        [sym("lbl"), "xfn_r14n21"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("add-i"), 3n, 0n, 32n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("tst-bm"), 0n, 0n, 2n],
        [sym("bcond"), "ne", ".Ltrap"],
        [sym("stur-x"), 3n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("lbl"), ".Ltrap"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-csp-neg-lit-i64-drop-reload",
      null,
      xavA64CspLitI64Dump("xfn_liti64_bad", 40n, null),
      "differs from the machine saves"
    ],
    [
      "a64-r14-neg-air-phi-nonfix",
      null,
      xavA64R14PhiDump("xfn_phin1", sym("nonfix")),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r14-neg-air-phi-handler",
      null,
      xavA64R14PhiDump("xfn_phin2", sym("handler")),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r14-neg-air-entry-backedge",
      null,
      xavA64R14PhiDump("xfn_phin3", sym("entry")),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r14-neg-air-switch-nonfix",
      null,
      xavA64R14PhiDump("xfn_phin4", sym("switch")),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r14-neg-r1-ubfiz-shift2-raw",
      null,
      xavA64R14V1("xfn_r525n1", 2n, [
        [sym("lbl"), "xfn_r525n1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("movz"), 8n, 1n, 0n],
        [sym("ubfm"), 8n, 8n, 62n, 0n],
        [sym("stur-x"), 8n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r14-neg-r1-ubfx-61-61-raw",
      null,
      xavA64R14V1("xfn_r525n2", 2n, [
        [sym("lbl"), "xfn_r525n2"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("movz"), 8n, 1n, 0n],
        [sym("ubfm"), 8n, 8n, 61n, 61n],
        [sym("stur-x"), 8n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r14-neg-r1-sbfm-clobbers-tag",
      null,
      xavA64R14V1("xfn_r525n3", 2n, [
        [sym("lbl"), "xfn_r525n3"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("and-bm"), 10n, 2n, 0n, 2n],
        [sym("sbfm"), 10n, 3n, 3n, 63n],
        [sym("cbnz"), 10n, ".Lskip"],
        [sym("add-i"), 19n, 2n, 8n],
        [sym("bl"), "rt_b_cons"],
        [sym("lbl"), ".Lskip"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-r14-neg-r1-csel-unverified-mv",
      null,
      xavA64R14V1("xfn_r525n4", 2n, [
        [sym("lbl"), "xfn_r525n4"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("movz"), 5n, 8n, 0n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("csel"), 5n, 5n, 16n, "gt"],
        [sym("add-i"), 19n, 5n, 8n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-r14-neg-r1-ccmp-wrong-nzcv",
      null,
      xavA64R14V1("xfn_r581n1", 2n, [
        [sym("lbl"), "xfn_r581n1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("mov-rr"), 19n, 0n],
        [sym("tst-bm"), 19n, 0n, 2n],
        [sym("ccmp-i"), 19n, 0n, 0n, "eq"],
        [sym("bcond"), "le", ".Lskip"],
        [sym("add-i"), 19n, 19n, 8n],
        [sym("bl"), "rt_b_cons"],
        [sym("lbl"), ".Lskip"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-r14-neg-r1-ccmp-wrong-cond",
      null,
      xavA64R14V1("xfn_r581n2", 2n, [
        [sym("lbl"), "xfn_r581n2"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("mov-rr"), 19n, 0n],
        [sym("tst-bm"), 19n, 0n, 2n],
        [sym("ccmp-i"), 19n, 0n, 4n, "ne"],
        [sym("bcond"), "le", ".Lskip"],
        [sym("add-i"), 19n, 19n, 8n],
        [sym("bl"), "rt_b_cons"],
        [sym("lbl"), ".Lskip"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-r14-neg-r1-x30-lr-fixnum-guard",
      null,
      xavA64R14V1("xfn_r581n3", 2n, [
        [sym("lbl"), "xfn_r581n3"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("tst-bm"), 30n, 0n, 2n],
        [sym("bcond"), "ne", ".Lskip"],
        [sym("add-i"), 19n, 30n, 8n],
        [sym("bl"), "rt_b_cons"],
        [sym("lbl"), ".Lskip"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ]
  ];
}

/**
 * Negative R1-R4 GC-root fixtures for `csinc`/`csinv`: reject invalid-tag constants (8+1=9, ~8=-9), non-constant r2,
 * and treating a `nil|1` `csinc` result as a fixnum (`pfix`).
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegGcCsopCases() {
  return [
    [
      "a64-r14-neg-r1-csinc-bad-tag",
      null,
      xavA64R14V1("xfn_csopn1", 2n, [
        [sym("lbl"), "xfn_csopn1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("movz"), 5n, 8n, 0n],
        [sym("csinc"), 19n, 5n, 5n, "eq"],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-r14-neg-r1-csinv-bad-tag",
      null,
      xavA64R14V1("xfn_csopn2", 2n, [
        [sym("lbl"), "xfn_csopn2"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("movz"), 5n, 8n, 0n],
        [sym("csinv"), 19n, 5n, 5n, "eq"],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-r14-neg-r1-csinc-nonconst",
      null,
      xavA64R14V1("xfn_csopn3", 2n, [
        [sym("lbl"), "xfn_csopn3"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("csinc"), 19n, 0n, 0n, "eq"],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-r14-neg-r1-csinc-nil-not-pfix",
      null,
      xavA64R14V1("xfn_csopn4", 2n, [
        [sym("lbl"), "xfn_csopn4"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("movz"), 5n, 7n, 0n],
        [sym("csinc"), 5n, 5n, 5n, "eq"],
        [sym("add-i"), 19n, 5n, 8n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ]
  ];
}

/** R672 negative soundness pins for stack-alias kill, wrong `csel` cc after `tst-bm`, and non-tag0 `orr-bm` in GC slot. */
// local
/** @returns {readonly unknown[]} */
function xavA64NegR672Cases() {
  return [
    [
      "a64-r672-neg-stk-store-kills-slot-alias",
      null,
      xavA64R14V1("xfn_r672n1", 2n, [
        [sym("lbl"), "xfn_r672n1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("stur-x"), 0n, 29n, -24n],
        [sym("ldur-x"), 1n, 29n, -24n],
        [sym("movz"), 5n, 5n, 0n],
        [sym("stur-x"), 5n, 29n, -24n],
        [sym("tst-bm"), 1n, 0n, 2n],
        [sym("bcond"), "ne", ".Lskip"],
        [sym("bl"), "rt_b_cons"],
        [sym("lbl"), ".Lskip"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r672-neg-csel-wrong-cc-raw",
      null,
      xavA64R14V1("xfn_r672n2", 2n, [
        [sym("lbl"), "xfn_r672n2"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("tst-bm"), 0n, 0n, 2n],
        [sym("movz"), 2n, 0n, 0n],
        [sym("csel"), 0n, 0n, 2n, "ne"],
        [sym("add-i"), 19n, 0n, 8n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-r672-neg-orrbm-tag7-gcslot",
      null,
      xavA64CspTDump("xfn_r672n3", 2n, [
        [sym("lbl"), "xfn_r672n3"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("orr-bm"), 16n, 31n, 0n, 51n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "stur-x stores the raw constant 4503599627370495 into a GC slot"
    ],
    [
      "a64-r14-neg-andbm-src-clobber",
      null,
      xavA64R14V1("xfn_intp_n1", 2n, [
        [sym("lbl"), "xfn_intp_n1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("and-bm"), 10n, 0n, 0n, 2n],
        [sym("mov-rr"), 0n, 1n],
        [sym("cbnz"), 10n, ".Lskip"],
        [sym("add-i"), 19n, 0n, 8n],
        [sym("bl"), "rt_b_cons"],
        [sym("lbl"), ".Lskip"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-r14-neg-cmpi-nonfixconst",
      null,
      xavA64R14V1("xfn_fxc_n1", 2n, [
        [sym("lbl"), "xfn_fxc_n1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("cmp-i"), 0n, 7n],
        [sym("bcond"), "ne", ".Lskip"],
        [sym("add-i"), 19n, 0n, 8n],
        [sym("bl"), "rt_b_cons"],
        [sym("lbl"), ".Lskip"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-r14-neg-cmpi-fixconst-wrong-pol",
      null,
      xavA64R14V1("xfn_fxc_n2", 2n, [
        [sym("lbl"), "xfn_fxc_n2"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("cmp-i"), 0n, 64n],
        [sym("bcond"), "eq", ".Lskip"],
        [sym("add-i"), 19n, 0n, 8n],
        [sym("bl"), "rt_b_cons"],
        [sym("lbl"), ".Lskip"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ]
  ];
}

/** Negative AArch64 GC-root & indirect-call fixtures for `orr-bm0`, fixnum-guarded `csel`, and static-closure `adr-lbl-add`. */
// local
/** @returns {readonly unknown[]} */
function xavA64NegGcBm0CselCases() {
  return [
    [
      "a64-r14-neg-r1-orrbm0-bad-tag",
      null,
      xavA64R14V1("xfn_bm0n1", 2n, [
        [sym("lbl"), "xfn_bm0n1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("orr-bm0"), 19n, 31n, 0n, 0n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-r14-neg-r1-csel-wrong-cc",
      null,
      xavA64R14V1("xfn_csfxn1", 2n, [
        [sym("lbl"), "xfn_csfxn1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("tst-bm"), 0n, 0n, 2n],
        [sym("csel"), 1n, 31n, 0n, "eq"],
        [sym("add-i"), 19n, 1n, 8n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-r14-neg-r1-csel-untested-reg",
      null,
      xavA64R14V1("xfn_csfxn2", 2n, [
        [sym("lbl"), "xfn_csfxn2"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("tst-bm"), 0n, 0n, 2n],
        [sym("csel"), 1n, 31n, 2n, "ne"],
        [sym("add-i"), 19n, 1n, 8n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-neg-adr-lbl-add-nonclo-blr",
      null,
      xavA64R14V1("xfn_adrcn1", 0n, [
        [sym("lbl"), "xfn_adrcn1"],
        [sym("adr-lbl-add"), 9n, "xstr_1", 4n],
        [sym("ldur-x"), 16n, 9n, 4n],
        [sym("blr"), 16n],
        [sym("ret")]
      ]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-adr-lbl-add-wrong-tag-blr",
      null,
      xavA64R14V1("xfn_adrcn2", 0n, [
        [sym("lbl"), "xfn_adrcn2"],
        [sym("adr-lbl-add"), 9n, "xclo_lam_1", 2n],
        [sym("ldur-x"), 16n, 9n, 4n],
        [sym("blr"), 16n],
        [sym("ret")]
      ]),
      "unvalidated indirect call blr x16"
    ]
  ];
}

/**
 * R703 hostile negative soundness pins for N=0 bitmask masks, SP-adj tag-test clobber, store-skipping clobber,
 * quote-fixvec bounds/offset/cc/clobber attacks, and non-fixnum `raw-mv` lane across safepoint.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegR703Cases() {
  return [
    [
      "a64-r703-neg-orrbm0-tag4-gcslot",
      null,
      xavA64R14V1("xfn_r703n1", 2n, [
        [sym("lbl"), "xfn_r703n1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("orr-bm0"), 16n, 31n, 30n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r703-neg-orrbm0-es4-s1-gcslot",
      null,
      xavA64R14V1("xfn_r703n2", 2n, [
        [sym("lbl"), "xfn_r703n2"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("orr-bm0"), 16n, 31n, 1n, 57n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r703-neg-orrbm0-es2-gcslot",
      null,
      xavA64R14V1("xfn_r703n3", 2n, [
        [sym("lbl"), "xfn_r703n3"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("orr-bm0"), 16n, 31n, 1n, 60n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r703-neg-orrbm0-nonfix-src",
      null,
      xavA64R14V1("xfn_r703n4", 2n, [
        [sym("lbl"), "xfn_r703n4"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("orr-bm0"), 16n, 0n, 29n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r703-neg-sp-adj-clob-src",
      null,
      xavA64R14V1("xfn_r703n5", 2n, [
        [sym("lbl"), "xfn_r703n5"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("and-bm"), 12n, 0n, 0n, 2n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("movz"), 0n, 5n, 0n],
        [sym("add-i"), 31n, 31n, 16n],
        [sym("cbnz"), 12n, ".Lskip"],
        [sym("add-i"), 19n, 0n, 8n],
        [sym("bl"), "rt_b_cons"],
        [sym("lbl"), ".Lskip"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-r703-neg-orr-movz-tstbm-mul",
      null,
      xavA64CspTDump("xfn_r703n6", 2n, [
        [sym("lbl"), "xfn_r703n6"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("orr-r"), 16n, 0n, 1n],
        [sym("movz"), 1n, 5n, 0n],
        [sym("tst-bm"), 16n, 0n, 2n],
        [sym("bcond"), "ne", ".Lskip"],
        [sym("mul"), 16n, 0n, 1n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("bl"), "rt_b_cons"],
        [sym("lbl"), ".Lskip"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "a64-r703-neg-fxv-unchecked-add",
      null,
      xavA64R703FxvDump("xfn_r703n7", [
        [sym("movn"), 16n, 7n, 0n],
        [sym("add-r"), 16n, 0n, 16n],
        [sym("ldur-x"), 0n, 16n, 11n],
        [sym("add-i"), 19n, 0n, 8n],
        [sym("bl"), "rt_b_cons"]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-r703-neg-fxv-wrong-cc",
      null,
      xavA64R703FxvDump("xfn_r703n8", [
        [sym("ldur-x"), 2n, 0n, 3n],
        [sym("movn"), 16n, 7n, 0n],
        [sym("cmp-r-lsl"), 16n, 2n, 3n],
        [sym("bcond"), "cc", ".Lskip"],
        [sym("add-r"), 16n, 0n, 16n],
        [sym("ldur-x"), 0n, 16n, 11n],
        [sym("add-i"), 19n, 0n, 8n],
        [sym("bl"), "rt_b_cons"]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-r703-neg-fxv-wrong-off19",
      null,
      xavA64R703FxvDump("xfn_r703n9", [
        [sym("ldur-x"), 2n, 0n, 3n],
        [sym("movz"), 16n, 0n, 0n],
        [sym("cmp-r-lsl"), 16n, 2n, 3n],
        [sym("bcond"), "cs", ".Lskip"],
        [sym("add-r"), 16n, 0n, 16n],
        [sym("ldur-x"), 0n, 16n, 19n],
        [sym("add-i"), 19n, 0n, 8n],
        [sym("bl"), "rt_b_cons"]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-r703-neg-fxv-movrr-kills-rv",
      null,
      xavA64R703FxvDump("xfn_r703n10", [
        [sym("ldur-x"), 2n, 0n, 3n],
        [sym("mov-rr"), 0n, 2n],
        [sym("movz"), 16n, 0n, 0n],
        [sym("cmp-r-lsl"), 16n, 0n, 3n],
        [sym("bcond"), "cs", ".Lskip"],
        [sym("add-r"), 16n, 0n, 16n],
        [sym("ldur-x"), 0n, 16n, 11n],
        [sym("add-i"), 19n, 0n, 8n],
        [sym("bl"), "rt_b_cons"]
      ]),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ],
    [
      "a64-r703-neg-rawmv-nonfix-x23",
      null,
      xavA64R703RawmvDump("xfn_r703n11", true),
      "x23 read after a safepoint left it stale"
    ],
    [
      "a64-csp-neg-r5ub-nonfix-stale",
      null,
      xavA64CspR5ubDump("xfn_r5ub_n1", null, 8n, null),
      "x24 read after a safepoint left it stale"
    ],
    [
      "a64-csp-neg-r5ub-step1-gcslot",
      null,
      xavA64CspR5ubDump("xfn_r5ub_n2", true, 1n, true),
      "stores a word of unproven type"
    ],
    [
      "a64-csp-neg-c0-gcok-tag0-param",
      null,
      xavA64CspC0GcokDump("xfn_r5ub_n3"),
      "x24 read after a safepoint left it stale"
    ],
    [
      "a64-csp-neg-andbm-gap-src-clob",
      null,
      xavA64CspAndbmGapDump("xfn_abgap_n1", true),
      "x17 read after a safepoint left it stale"
    ]
  ];
}

/**
 * Build an A-CSP dump testing slot-scoped constant edge-rename: `x1` holds raw `i64` `l_1` refined to `(k . 7)` while
 * `x5` carries `h.const 7` for `val` param `mr`; when `bad-p`, `x5` omits `7` and only `x1` holds `7`.
 */
// local
/** @param {string} fname @param {boolean} badP @returns {readonly unknown[]} */
function xavA64CspR1074ConstRenDump(fname, badP) {
  return [
    sym("xa-air-a64-mir-dump-v2"),
    "a64-r1074-cren",
    null,
    [
      sym("air-module"),
      sym("m"),
      [
        sym("func"),
        stringToSymbol(fname),
        [[sym("a"), sym("val")], [sym("x"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [
          sym("block"),
          sym("entry"),
          [[sym("a"), sym("val")], [sym("x"), sym("i64")]],
          [sym("="), [sym("c"), sym("b1")], [sym("l.eq"), sym("x"), [sym("i"), 7n]]],
          [sym("br"), sym("c"), sym("b1"), sym("b2")]
        ],
        [
          sym("block"),
          sym("b1"),
          null,
          [sym("="), [sym("k"), sym("val")], [sym("h.const"), [sym("i"), 7n]]],
          [sym("jump"), sym("j1"), sym("k")]
        ],
        [sym("block"), sym("b2"), null, [sym("jump"), sym("j1"), sym("a")]],
        [
          sym("block"),
          sym("j1"),
          [[sym("mr"), sym("val")]],
          [sym("attrs"), sym("cold")],
          [
            sym("="),
            [sym("r"), sym("val")],
            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("a"), sym("a")]
          ],
          [sym("="), [sym("sh"), sym("i64")], [sym("l.shl"), sym("x"), [sym("i"), 3n]]],
          [
            sym("="),
            [sym("fv"), sym("val")],
            [sym("l.fix.word"), sym("sh")],
            [sym("attr"), sym("tag0"), true]
          ],
          [sym("ret"), sym("fv")]
        ]
      ]
    ],
    [
      [
        fname,
        2n,
        48n,
        true,
        [
          [sym("lbl"), fname],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 48n],
          [sym("movz"), 16n, 2n, 0n],
          [sym("stp-off"), 19n, 16n, 29n, -2n],
          [sym("movz"), 16n, 7n, 0n],
          [sym("stur-x"), 16n, 29n, -24n],
          [sym("cmp-i"), 1n, 7n],
          [sym("bcond"), "eq", ".Lb1"],
          [sym("mov-rr"), 5n, 0n],
          [sym("b"), ".Lj1"],
          [sym("lbl"), ".Lb1"],
          (al_truthy(badP) ? [sym("movz"), 5n, 0n, 0n] : [sym("movz"), 5n, 7n, 0n]),
          [sym("lbl"), ".Lj1"],
          [sym("stur-x"), 1n, 29n, -32n],
          [sym("stur-x"), 5n, 29n, -24n],
          [sym("mov-rr"), 1n, 0n],
          [sym("bl"), "rt_b_cons"],
          [sym("ldur-x"), 1n, 29n, -32n],
          [sym("ldur-x"), 5n, 29n, -24n],
          [sym("movz"), 16n, 7n, 0n],
          [sym("stur-x"), 16n, 29n, -24n],
          [sym("ubfm"), 0n, 1n, 61n, 60n],
          [sym("ldur-x"), 19n, 29n, -16n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ],
        null,
        [
          sym("ev"),
          1n,
          [
            sym("csp-v1"),
            2n,
            7n,
            [
              sym("imap"),
              [sym("fn"), fname],
              [0n, 0n, sym("main"), 8n, 8n],
              [0n, 1n, sym("main"), 8n, 10n],
              [2n, 0n, sym("main"), 10n, 12n],
              [1n, 0n, sym("main"), 12n, 14n],
              [1n, 1n, sym("main"), 14n, 14n],
              [3n, 0n, sym("main"), 14n, 23n],
              [3n, 1n, sym("main"), 23n, 24n],
              [3n, 2n, sym("main"), 24n, 24n],
              [3n, 3n, sym("main"), 24n, 28n]
            ],
            [
              sym("def"),
              ["a", [[sym("main"), -2n, 0n]], "x0"],
              ["x", [[sym("main"), -2n, 0n]], "x1"],
              ["mr", [[sym("main"), -2n, 0n]], "x5"],
              ["k", [[sym("main"), 13n, 0n]], "x5"],
              ["r", [[sym("main"), 18n, 0n]], "x0"],
              ["sh", [[sym("main"), 23n, 0n]], "x0"],
              ["fv", [[sym("main"), -1n, 0n]], "=sh"]
            ],
            [sym("use")],
            [sym("calls"), [18n, [sym("air"), 3n, 0n, sym("main")], 1n]],
            [sym("site"), 18n, [sym("plan"), ["x1", sym("raw"), -32n], ["x5", sym("val"), -24n]]]
          ],
          [sym("air-fn"), fname],
          [
            sym("tier2-v1"),
            [sym("sig"), [sym("params"), sym("val"), sym("i64")], [sym("rets"), sym("val")], sym("legacy")],
            [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("i64"), sym("gpr"), 1n]],
            0n,
            0n,
            [sym("entry-copy"), 0n, 0n],
            [sym("calls")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Build an A-CSP dump testing empty-range `tj`-clamped watch: `bl rt_b_cons` followed by fused `cbnz 0 ".Lret"` inside
 * block 1's call range before merge label `.Lm` (also reached from block 0 skipping the call); `clob-p` clobbers `x0`.
 */
// local
/** @param {string} fname @param {boolean} clobP @returns {readonly unknown[]} */
function xavA64CspR1074TjClampDump(fname, clobP) {
  const body = (
    al_truthy(clobP)
      ? [
        [sym("lbl"), fname],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("cbnz"), 1n, ".Lm"],
        [sym("mov-rr"), 1n, 0n],
        [sym("bl"), "rt_b_cons"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("cbnz"), 0n, ".Lret"],
        [sym("lbl"), ".Lm"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("lbl"), ".Lret"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]
      : [
        [sym("lbl"), fname],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stp-off"), 19n, 16n, 29n, -2n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("cbnz"), 1n, ".Lm"],
        [sym("mov-rr"), 1n, 0n],
        [sym("bl"), "rt_b_cons"],
        [sym("cbnz"), 0n, ".Lret"],
        [sym("lbl"), ".Lm"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("lbl"), ".Lret"],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]
  );
  const me = (al_truthy(clobP) ? 13n : 12n);
  const ee = (al_truthy(clobP) ? 20n : 19n);
  return [
    sym("xa-air-a64-mir-dump-v2"),
    "a64-r1074-tj",
    null,
    [
      sym("air-module"),
      sym("m"),
      [
        sym("func"),
        stringToSymbol(fname),
        [[sym("a"), sym("val")], [sym("c"), sym("b1")]],
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [
          sym("block"),
          sym("entry"),
          [[sym("a"), sym("val")], [sym("c"), sym("b1")]],
          [sym("br"), sym("c"), sym("bm"), sym("b1")]
        ],
        [
          sym("block"),
          sym("b1"),
          null,
          [
            sym("="),
            [sym("r"), sym("val")],
            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("a"), sym("a")]
          ],
          [sym("="), [sym("rb"), sym("i64")], [sym("l.val.bits"), sym("r")]],
          [sym("="), [sym("rz"), sym("b1")], [sym("l.eq"), sym("rb"), [sym("i"), 0n]]],
          [sym("br"), sym("rz"), sym("bm"), sym("bret")]
        ],
        [sym("block"), sym("bret"), null, [sym("ret"), sym("r")]],
        [
          sym("block"),
          sym("bm"),
          null,
          [sym("="), [sym("z"), sym("val")], [sym("h.const"), [sym("i"), 7n]]],
          [sym("ret"), sym("z")]
        ]
      ]
    ],
    [
      [
        fname,
        2n,
        32n,
        true,
        body,
        null,
        [
          sym("ev"),
          1n,
          [
            sym("csp-v1"),
            2n,
            7n,
            [
              sym("imap"),
              [sym("fn"), fname],
              [0n, 0n, sym("main"), 8n, 9n],
              [1n, 0n, sym("main"), 9n, me],
              [1n, 1n, sym("main"), me, me],
              [1n, 2n, sym("main"), me, me],
              [1n, 3n, sym("main"), me, me],
              [3n, 0n, sym("main"), me, al_wrap((me + 2n))],
              [3n, 1n, sym("main"), al_wrap((me + 2n)), ee],
              [2n, 0n, sym("main"), ee, ee]
            ],
            [
              sym("def"),
              ["a", [[sym("main"), -2n, 0n]], "x0"],
              ["c", [[sym("main"), -2n, 0n]], "x1"],
              ["r", [[sym("main"), 10n, 0n]], "x0"],
              ["rb", [[sym("main"), -1n, 0n]], "=r"],
              ["z", [[sym("main"), al_wrap((me + 1n)), 0n]], "x0"]
            ],
            [sym("use")],
            [sym("calls"), [10n, [sym("air"), 1n, 0n, sym("main")], 1n]]
          ],
          [sym("air-fn"), fname],
          [
            sym("tier2-v1"),
            [sym("sig"), [sym("params"), sym("val"), sym("b1")], [sym("rets"), sym("val")], sym("legacy")],
            [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("b1"), sym("gpr"), 1n]],
            0n,
            0n,
            [sym("entry-copy"), 0n, 0n],
            [sym("calls")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Build an A-CSP negative twin of `xav-a64-csp-r1074-const-ren-dump`: when `x` is a `val` (not `i64`) saved in raw
 * slot `[x29-32]` across `bl rt_b_cons`, reading `x1` after the safepoint MUST still be rejected as stale.
 */
// local
/** @param {string} fname @returns {readonly unknown[]} */
function xavA64CspR1074ConstValNeg(fname) {
  return [
    sym("xa-air-a64-mir-dump-v2"),
    "a64-r1074-cvaln",
    null,
    [
      sym("air-module"),
      sym("m"),
      [
        sym("func"),
        stringToSymbol(fname),
        [[sym("a"), sym("val")], [sym("x"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [
          sym("block"),
          sym("entry"),
          [[sym("a"), sym("val")], [sym("x"), sym("val")]],
          [sym("="), [sym("xb"), sym("i64")], [sym("l.val.bits"), sym("x")]],
          [sym("="), [sym("c"), sym("b1")], [sym("l.eq"), sym("xb"), [sym("i"), 7n]]],
          [sym("br"), sym("c"), sym("b1"), sym("b2")]
        ],
        [
          sym("block"),
          sym("b1"),
          null,
          [sym("="), [sym("k"), sym("val")], [sym("h.const"), [sym("i"), 7n]]],
          [sym("jump"), sym("j1"), sym("k")]
        ],
        [sym("block"), sym("b2"), null, [sym("jump"), sym("j1"), sym("a")]],
        [
          sym("block"),
          sym("j1"),
          [[sym("mr"), sym("val")]],
          [sym("attrs"), sym("cold")],
          [
            sym("="),
            [sym("r"), sym("val")],
            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("a"), sym("a")]
          ],
          [sym("ret"), sym("x")]
        ]
      ]
    ],
    [
      [
        fname,
        2n,
        48n,
        true,
        [
          [sym("lbl"), fname],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 48n],
          [sym("movz"), 16n, 2n, 0n],
          [sym("stp-off"), 19n, 16n, 29n, -2n],
          [sym("movz"), 16n, 7n, 0n],
          [sym("stur-x"), 16n, 29n, -24n],
          [sym("cmp-i"), 1n, 7n],
          [sym("bcond"), "eq", ".Lb1"],
          [sym("mov-rr"), 5n, 0n],
          [sym("b"), ".Lj1"],
          [sym("lbl"), ".Lb1"],
          [sym("movz"), 5n, 7n, 0n],
          [sym("lbl"), ".Lj1"],
          [sym("stur-x"), 1n, 29n, -32n],
          [sym("stur-x"), 5n, 29n, -24n],
          [sym("mov-rr"), 1n, 0n],
          [sym("bl"), "rt_b_cons"],
          [sym("ldur-x"), 1n, 29n, -32n],
          [sym("ldur-x"), 5n, 29n, -24n],
          [sym("movz"), 16n, 7n, 0n],
          [sym("stur-x"), 16n, 29n, -24n],
          [sym("mov-rr"), 0n, 1n],
          [sym("ldur-x"), 19n, 29n, -16n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ],
        null,
        [
          sym("ev"),
          1n,
          [
            sym("csp-v1"),
            2n,
            7n,
            [
              sym("imap"),
              [sym("fn"), fname],
              [0n, 0n, sym("main"), 8n, 8n],
              [0n, 1n, sym("main"), 8n, 8n],
              [0n, 2n, sym("main"), 8n, 10n],
              [2n, 0n, sym("main"), 10n, 12n],
              [1n, 0n, sym("main"), 12n, 14n],
              [1n, 1n, sym("main"), 14n, 14n],
              [3n, 0n, sym("main"), 14n, 23n],
              [3n, 1n, sym("main"), 23n, 28n]
            ],
            [
              sym("def"),
              ["a", [[sym("main"), -2n, 0n]], "x0"],
              ["x", [[sym("main"), -2n, 0n]], "x1"],
              ["xb", [[sym("main"), -1n, 0n]], "=x"],
              ["mr", [[sym("main"), -2n, 0n]], "x5"],
              ["k", [[sym("main"), 13n, 0n]], "x5"],
              ["r", [[sym("main"), 18n, 0n]], "x0"]
            ],
            [sym("use")],
            [sym("calls"), [18n, [sym("air"), 3n, 0n, sym("main")], 1n]],
            [sym("site"), 18n, [sym("plan"), ["x1", sym("raw"), -32n], ["x5", sym("val"), -24n]]]
          ],
          [sym("air-fn"), fname],
          [
            sym("tier2-v1"),
            [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
            [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
            0n,
            0n,
            [sym("entry-copy"), 0n, 0n],
            [sym("calls")]
          ]
        ]
      ]
    ]
  ];
}

/** Positive A-CSP fixtures for R1074 (slot-scoped constant edge-rename and empty-range `tj`-clamped watches). */
// local
/** @returns {readonly unknown[]} */
function xavA64CspPosR1074Cases() {
  return [
    ["a64-csp-pos-r1074-const-ren-scoped", null, xavA64CspR1074ConstRenDump("xfn_r1074crp", null)],
    ["a64-csp-pos-r1074-empty-use-tj-clamp", null, xavA64CspR1074TjClampDump("xfn_r1074tjp", null)]
  ];
}

/** Negative A-CSP fixtures for R1074 (val-in-raw-slot still stale and clobbered value before `tj`-clamped watch). */
// local
/** @returns {readonly unknown[]} */
function xavA64CspNegR1074Cases() {
  return [
    [
      "a64-csp-neg-r1074-const-ren-val-stale",
      null,
      xavA64CspR1074ConstValNeg("xfn_r1074crn"),
      "val x live across a cold safepoint is in no root register or GC slot"
    ],
    [
      "a64-csp-neg-r1074-empty-use-clob-tj",
      null,
      xavA64CspR1074TjClampDump("xfn_r1074tjn", true),
      "no longer held anywhere"
    ]
  ];
}

/** All machine-only csp-v1, P9-2 R1-R4 GC-root, and L2-Opus AIR-bound negative fixtures. */
// local
/** @returns {readonly unknown[]} */
function xavA64NegCspCases() {
  return append(
    xavA64NegCspCasesA(),
    append(
      xavA64NegCspCasesB(),
      append(
        xavA64NegCspCasesC(),
        append(
          xavA64NegGcR14Cases(),
          append(
            xavA64NegGcR14CasesB(),
            append(
              xavA64NegGcCsopCases(),
              append(
                xavA64NegR672Cases(),
                append(
                  xavA64NegGcBm0CselCases(),
                  append(
                    xavA64NegR703Cases(),
                    append(xavA64NegL2Cases(), append(xavA64CspNegR1074Cases(), xavA64NegX27PinCases()))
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

/** `xs` without its first `k` elements. */
// local
/** @param {readonly unknown[]} xs @param {bigint} k @returns {readonly unknown[]} */
function xavA64CspDropN(xs, k) {
  if (((k <= 0n) || (xs === null))) {
    return xs;
  } else {
    return xavA64CspDropN(tail(xs), al_wrap((k - 1n)));
  }
}

/** Cold-call kernel compiled for the real-dump csp fixtures: `val` values live across cold `call.rt` slow paths. */
// local
/** @returns {string} */
function xavA64CspRealSrc() {
  return ("(def walk (xs k acc big)\n" + "  (if (null xs) (list acc big k)\n" + "    (let* ((s (car xs)) (b2 (+ big (* big 3))) (k2 (+ k (len s))))\n" + "      (walk (cdr xs) k2 (+ acc (len s)) (if (> b2 100000000000000000000000000000) 7 b2)))))\n" + "(def main () !io (print (walk (list \"a\" \"bb\") 0 0 4611686018427387000)) 0)\n(main)\n");
}

/**
 * Far-offset kernel: 48 `val` values live across a cold `rt_mul2` call, so its save slots lie below `x29 - 256`; `usemv`
 * keeps two `val`s across the cold slow path of an argument and receives eight results of a branching `values` call.
 */
// local
/** @returns {string} */
function xavA64CspFarSrc() {
  return ("(def big (a b) (let* (" + xavA64CspFarBinds(0n, null) + " (s (+ b (* b 3)))) (list " + xavA64CspFarUses(0n, null) + " s)))\n" + "(def mv8 (a) (if (> a 5) (values a 1 2 3 4 5 6 7) (values 7 6 5 4 3 2 1 a)))\n" + "(def usemv (a b) (let* ((x (cons a b)) (y (cons b a)))\n" + "  (bind (p0 p1 p2 p3 p4 p5 p6 p7) (mv8 (+ a (* b 4611686018427387000))) (list x y p0 p7))))\n" + "(def main () !io (print (len (big 1 4611686018427387000))) (print (usemv 3 4)) 0)\n(main)\n");
}

/** Binding text `(v0 (cons a 0)) ...` of the far-offset kernel from `i` to 47. */
// local
/** @param {bigint} i @param {readonly unknown[]} acc @returns {string} */
function xavA64CspFarBinds(i, acc) {
  if ((i >= 48n)) {
    return bytesConcat(reverse(acc));
  } else {
    return xavA64CspFarBinds(al_wrap((i + 1n)), cons((" (v" + al_str(i) + " (cons a " + al_str(i) + "))"), acc));
  }
}

/** Use text `v0 v1 ...` of the far-offset kernel from `i` to 47. */
// local
/** @param {bigint} i @param {readonly unknown[]} acc @returns {string} */
function xavA64CspFarUses(i, acc) {
  if ((i >= 48n)) {
    return bytesConcat(reverse(acc));
  } else {
    return xavA64CspFarUses(al_wrap((i + 1n)), cons((" v" + al_str(i)), acc));
  }
}

/** `(e k (REG CLASS OFF))` of the first site of `fents` with a plan entry below `x29 - 256`, or nil. */
// local
/** @param {readonly unknown[]} fents @param {bigint} e @returns {unknown} */
function xavA64CspPickFar(fents, e) {
  if ((fents === null)) {
    return null;
  } else {
    const hit = xavListFold(
      ((acc, st) => {
        if ((!(acc === null))) {
          return acc;
        } else {
          const p = xavListFold(
            ((a, q) => {
              if (((a === null) && (nth(2n, q) < -256n))) {
                return q;
              } else {
                return a;
              }
            }),
            null,
            tail(nth(2n, st))
          );
          if ((p === null)) {
            return null;
          } else {
            return [e, nth(1n, st), p];
          }
        }
      }),
      null,
      xavA64CspDropN(nth(2n, nth(6n, head(fents))), 7n)
    );
    if ((hit === null)) {
      return xavA64CspPickFar(tail(fents), al_wrap((e + 1n)));
    } else {
      return hit;
    }
  }
}

/**
 * Far-offset real-dump cases of dump `form`: `(pos negs)`; the negatives drop the far nil scrub of one save slot and
 * reload one saved register from the neighbouring slot.
 */
// local
/** @param {readonly unknown[]} form @param {readonly unknown[]} pick @returns {readonly unknown[]} */
function xavA64CspFarMuts(form, pick) {
  const e = nth(0n, pick);
  const k = nth(1n, pick);
  const ent = nth(2n, pick);
  const v = vec(...(nth(4n, nth(e, nth(4n, form)))));
  const r = xavA64CspRnum(nth(0n, ent));
  const no = al_wrap((0n - nth(2n, ent)));
  const ri = xavA64CspFind(v, al_wrap((k + 1n)), 1n, ((x) => {
    return al_equal(x, [sym("sub-i"), r, 29n, no]);
  }));
  const sc = xavA64CspFind(v, al_wrap((k + 1n)), 1n, ((x) => {
    return al_equal(x, [sym("sub-i"), 17n, 29n, no]);
  }));
  const insF = ((g) => {
    return xavA64CspUpdEnt(form, e, ((x) => {
      return xavA64CspSetNth(x, 4n, g(nth(4n, x)));
    }));
  });
  return [
    [["a64-csp-real-pos-far", null, form]],
    (
      ((ri < 0n) || (sc < 0n))
        ? [["a64-csp-real-far-shape", null, "far-offset kernel lacks its reload or scrub"]]
        : [
          [
            "a64-csp-real-neg-far-drop-scrub",
            insF(((xs) => {
              return xavA64CspSetNth(xavA64CspSetNth(xs, sc, [sym("nop")]), al_wrap((sc + 1n)), [sym("nop")]);
            })),
            "without a nil scrub"
          ],
          [
            "a64-csp-real-neg-far-wrong-reload",
            insF(((xs) => {
              return xavA64CspSetNth(xs, ri, [sym("sub-i"), r, 29n, al_wrap((no + 8n))]);
            })),
            "differs from the machine saves"
          ]
        ]
    )
  ];
}

/** `xs` with element `i` replaced by `x`. */
// local
/** @param {readonly unknown[]} xs @param {bigint} i @returns {readonly unknown[]} */
function xavA64CspSetNth(xs, i, x) {
  return xavA64CspSetNthAcc(xs, i, x, null);
}

/** Tail loop of xav-a64-csp-set-nth. */
// local
/** @param {readonly unknown[]} xs @param {bigint} i @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspSetNthAcc(xs, i, x, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((i === 0n)) {
    return append(reverse(acc), cons(x, tail(xs)));
  } else {
    return xavA64CspSetNthAcc(tail(xs), al_wrap((i - 1n)), x, cons(head(xs), acc));
  }
}

/** `xs` with `x` inserted before element `i`. */
// local
/** @param {readonly unknown[]} xs @param {bigint} i @returns {readonly unknown[]} */
function xavA64CspInsNth(xs, i, x) {
  return append(xavA64CspTakeN(xs, i), cons(x, xavA64CspDropN(xs, i)));
}

/** The first `k` elements of `xs`. */
// local
/** @param {readonly unknown[]} xs @param {bigint} k @returns {readonly unknown[]} */
function xavA64CspTakeN(xs, k) {
  if (((k <= 0n) || (xs === null))) {
    return null;
  } else {
    return cons(head(xs), xavA64CspTakeN(tail(xs), al_wrap((k - 1n))));
  }
}

/** Dump `form` with entry `e` transformed by `f`. */
// local
/** @param {readonly unknown[]} form @param {bigint} e @param {((a0: readonly unknown[]) => readonly unknown[])} f @returns {readonly unknown[]} */
function xavA64CspUpdEnt(form, e, f) {
  return xavA64CspSetNth(form, 4n, xavA64CspSetNth(nth(4n, form), e, f(nth(e, nth(4n, form)))));
}

/** Entry `fe` with its csp-v1 section transformed by `f`. */
// local
/** @param {readonly unknown[]} fe @param {((a0: readonly unknown[]) => readonly unknown[])} f @returns {readonly unknown[]} */
function xavA64CspUpdSec(fe, f) {
  const ev = nth(6n, fe);
  return xavA64CspSetNth(fe, 6n, xavA64CspSetNth(ev, 2n, f(nth(2n, ev))));
}

/** Index `x` shifted for an instruction inserted before index `j`. */
// local
/** @param {unknown} x @param {bigint} j @returns {unknown} */
function xavA64CspSh(x, j) {
  if ((al_truthy(fixnump(x)) && (x >= j))) {
    return al_wrap((x + 1n));
  } else {
    return x;
  }
}

/** csp-v1 section `s` with every machine index shifted for an instruction inserted before `j`. */
// local
/** @param {readonly unknown[]} s @param {bigint} j @returns {readonly unknown[]} */
function xavA64CspShiftSec(s, j) {
  const im = nth(3n, s);
  return append(
    [
      nth(0n, s),
      nth(1n, s),
      nth(2n, s),
      cons(
        sym("imap"),
        cons(
          nth(1n, im),
          xavA64CspLmap(((r) => {
            return [
              nth(0n, r),
              nth(1n, r),
              nth(2n, r),
              ((nth(3n, r) > j) ? al_wrap((nth(3n, r) + 1n)) : nth(3n, r)),
              ((nth(4n, r) > j) ? al_wrap((nth(4n, r) + 1n)) : nth(4n, r))
            ];
          }), tail(tail(im)))
        )
      ),
      cons(
        sym("def"),
        xavA64CspLmap(((d) => {
          return [
            nth(0n, d),
            xavA64CspLmap(((a) => {
              return [nth(0n, a), xavA64CspSh(nth(1n, a), j), nth(2n, a)];
            }), nth(1n, d)),
            nth(2n, d)
          ];
        }), tail(nth(4n, s)))
      ),
      nth(5n, s),
      cons(
        sym("calls"),
        xavA64CspLmap(((r) => {
          return cons(xavA64CspSh(nth(0n, r), j), tail(r));
        }), tail(nth(6n, s)))
      )
    ],
    xavA64CspLmap(((x) => {
      return [sym("site"), xavA64CspSh(nth(1n, x), j), nth(2n, x)];
    }), xavA64CspDropN(s, 7n))
  );
}

/** Entry `fe` with `ins` inserted before instruction `j` and its evidence shifted. */
// local
/** @param {readonly unknown[]} fe @param {bigint} j @param {readonly unknown[]} ins @returns {readonly unknown[]} */
function xavA64CspInsert(fe, j, ins) {
  return xavA64CspUpdSec(xavA64CspSetNth(fe, 4n, xavA64CspInsNth(nth(4n, fe), j, ins)), ((s) => {
    return xavA64CspShiftSec(s, j);
  }));
}

/**
 * `(e k ent)` of the first entry with a site on an AIR-origin call whose plan holds the one `val` entry `ent` (a
 * single-register save, reload and scrub), or nil.
 */
// local
/** @param {readonly unknown[]} fents @param {bigint} e @returns {unknown} */
function xavA64CspPickSite(fents, e) {
  if ((fents === null)) {
    return null;
  } else {
    const s = nth(2n, nth(6n, head(fents)));
    const calls = tail(nth(6n, s));
    const hit = xavListFold(
      ((acc, st) => {
        if (((!(acc === null)) || (tail(nth(2n, st)) === null) || pairp(tail(tail(nth(2n, st)))))) {
          return acc;
        } else {
          const rec = xavListFold(
            ((a, r) => {
              if (al_equal(nth(0n, r), nth(1n, st))) {
                return r;
              } else {
                return a;
              }
            }),
            null,
            calls
          );
          if ((pairp(rec) && al_equal(xavA64CspHead(nth(1n, rec)), "air"))) {
            return [e, nth(1n, st), head(tail(nth(2n, st)))];
          } else {
            return null;
          }
        }
      }),
      null,
      xavA64CspDropN(s, 7n)
    );
    if ((hit === null)) {
      return xavA64CspPickSite(tail(fents), al_wrap((e + 1n)));
    } else {
      return hit;
    }
  }
}

/** Index of the first instruction of `insts` from `i` satisfying `p`, or -1 (scanning toward `step`). */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} step @param {((a0: readonly unknown[]) => boolean)} p @returns {bigint} */
function xavA64CspFind(v, i, step, p) {
  if (((i < 0n) || (i >= al_len(v)))) {
    return -1n;
  } else if (al_truthy(p(al_at(v, i)))) {
    return i;
  } else {
    return xavA64CspFind(v, al_wrap((i + step)), step, p);
  }
}

/** `f` applied to every element of `xs`, in order. */
// local
/** @param {((a0: unknown) => unknown)} f @param {unknown} xs @returns {readonly unknown[]} */
function xavA64CspLmap(f, xs) {
  return reverse(
    xavListFold(
      ((acc, x) => {
        return cons(f(x), acc);
      }),
      null,
      (pairp(xs) ? xs : null)
    )
  );
}

/** Register number of a plan register name ("x3" -> 3). */
// local
/** @param {string} s @returns {bigint} */
function xavA64CspRnum(s) {
  return al_int(al_sub(s, 1n, al_len(s)));
}

/**
 * Real-dump mutations around the site `(e k (REG CLASS OFF))` of dump `form`: `(name dump want)` cases (nil when the
 * machine shape a mutation needs is absent).
 */
// local
/** @param {readonly unknown[]} form @param {readonly unknown[]} pick @returns {readonly unknown[]} */
function xavA64CspSiteMuts(form, pick) {
  const e = nth(0n, pick);
  const k = nth(1n, pick);
  const ent = nth(2n, pick);
  const fe = nth(e, nth(4n, form));
  const v = vec(...(nth(4n, fe)));
  const r = xavA64CspRnum(nth(0n, ent));
  const off = nth(2n, ent);
  const si = xavA64CspFind(v, al_wrap((k - 1n)), -1n, ((x) => {
    return al_equal(tail(x), [r, 29n, off]);
  }));
  const ri = xavA64CspFind(v, al_wrap((k + 1n)), 1n, ((x) => {
    return (
      al_truthy(member(head(x), [sym("ldur-x"), sym("ldr-x")]))
        ? al_equal(tail(x), [r, 29n, off])
        : null
    );
  }));
  const sc = (
    (ri < 0n)
      ? -1n
      : xavA64CspFind(v, al_wrap((ri + 1n)), 1n, ((x) => {
        return al_equal(tail(x), [16n, 29n, off]);
      }))
  );
  const secF = ((f) => {
    return xavA64CspUpdEnt(form, e, ((x) => {
      return xavA64CspUpdSec(x, f);
    }));
  });
  const insF = ((g) => {
    return xavA64CspUpdEnt(form, e, ((x) => {
      return xavA64CspSetNth(x, 4n, g(nth(4n, x)));
    }));
  });
  const nop3 = ((xs) => {
    return xavA64CspSetNth(xavA64CspSetNth(xavA64CspSetNth(xs, si, [sym("nop")]), ri, [sym("nop")]), sc, [sym("nop")]);
  });
  const noSite = ((s) => {
    return xavListFold(
      ((a, x) => {
        if ((pairp(x) && al_equal(xavA64CspHead(x), "site") && al_equal(nth(1n, x), k))) {
          return a;
        } else {
          return append(a, [x]);
        }
      }),
      null,
      s
    );
  });
  return append(
    [
      ["a64-csp-real-neg-delete-site", secF(noSite), "has no site record"],
      [
        "a64-csp-real-neg-sp-bit",
        secF(((s) => {
          return xavA64CspSetNth(s, 6n, cons(
            sym("calls"),
            xavA64CspLmap(((c) => {
              if (al_equal(nth(0n, c), k)) {
                return [k, nth(1n, c), 0n];
              } else {
                return c;
              }
            }), tail(nth(6n, s)))
          ));
        })),
        "recorded safepoint bit"
      ],
      [
        "a64-csp-real-neg-relabel",
        secF(((s) => {
          return xavA64CspSetNth(s, 6n, cons(
            sym("calls"),
            xavA64CspLmap(((c) => {
              if (al_equal(nth(0n, c), k)) {
                return [k, [sym("call"), nth(1n, al_at(v, k))], 1n];
              } else {
                return c;
              }
            }), tail(nth(6n, s)))
          ));
        })),
        "carries the backend origin"
      ],
      [
        "a64-csp-real-neg-plan-class",
        secF(((s) => {
          return xavA64CspLmap(((x) => {
            if ((pairp(x) && al_equal(xavA64CspHead(x), "site") && al_equal(nth(1n, x), k))) {
              return [
                sym("site"),
                k,
                cons(
                  sym("plan"),
                  xavA64CspLmap(((p) => {
                    if (al_equal(p, ent)) {
                      return [nth(0n, p), sym("raw"), nth(2n, p)];
                    } else {
                      return p;
                    }
                  }), tail(nth(2n, x)))
                )
              ];
            } else {
              return x;
            }
          }), s);
        })),
        "differs from the machine saves"
      ],
      [
        "a64-csp-real-neg-plan-delete",
        secF(((s) => {
          return xavA64CspLmap(((x) => {
            if ((pairp(x) && al_equal(xavA64CspHead(x), "site") && al_equal(nth(1n, x), k))) {
              return [
                sym("site"),
                k,
                cons(
                  sym("plan"),
                  xavListFold(
                    ((a, p) => {
                      if (al_equal(p, ent)) {
                        return a;
                      } else {
                        return append(a, [p]);
                      }
                    }),
                    null,
                    tail(nth(2n, x))
                  )
                )
              ];
            } else {
              return x;
            }
          }), s);
        })),
        "differs from the machine saves"
      ]
    ],
    (
      ((si < 0n) || (ri < 0n) || (sc < 0n))
        ? null
        : [
          [
            "a64-csp-real-neg-clob-into-slot",
            xavA64CspUpdEnt(form, e, ((x) => {
              return xavA64CspInsert(x, al_wrap((sc + 1n)), [sym("stur-x"), 9n, 29n, off]);
            })),
            "a clobbered register"
          ],
          [
            "a64-csp-real-neg-x16-across-lbl",
            xavA64CspUpdEnt(form, e, ((x) => {
              const li = xavA64CspFind(v, al_wrap((sc + 1n)), 1n, ((y) => {
                return al_eq(head(y), sym("lbl"));
              }));
              return xavA64CspInsert(xavA64CspInsert(x, al_wrap((li + 1n)), [sym("mov-rr"), 16n, 16n]), li, [sym("movz"), 16n, 9n, 0n]);
            })),
            "x16 read after a call clobbered it (live across the call or a label)"
          ],
          [
            "a64-csp-real-neg-drop-scrub",
            insF(((xs) => {
              return xavA64CspSetNth(xs, sc, [sym("nop")]);
            })),
            "without a nil scrub"
          ],
          [
            "a64-csp-real-neg-delete-site-and-saves",
            xavA64CspUpdEnt(secF(noSite), e, ((x) => {
              return xavA64CspSetNth(x, 4n, nop3(nth(4n, x)));
            })),
            "has no site record"
          ],
          [
            "a64-csp-real-neg-wrong-reload-slot",
            insF(((xs) => {
              return xavA64CspSetNth(xs, ri, [head(al_at(v, ri)), r, 29n, al_wrap((off - 8n))]);
            })),
            "differs from the machine saves"
          ],
          [
            "a64-csp-real-neg-saved-reg-clobbered",
            xavA64CspUpdEnt(secF(((s) => {
              return xavA64CspLmap(((x) => {
                if ((pairp(x) && al_equal(xavA64CspHead(x), "site") && al_equal(nth(1n, x), k))) {
                  return [
                    sym("site"),
                    k,
                    cons(
                      sym("plan"),
                      xavA64CspLmap(((p) => {
                        if (al_equal(p, ent)) {
                          return ["x9", nth(1n, p), nth(2n, p)];
                        } else {
                          return p;
                        }
                      }), tail(nth(2n, x)))
                    )
                  ];
                } else {
                  return x;
                }
              }), s);
            })), e, ((x) => {
              return xavA64CspInsert(xavA64CspSetNth(x, 4n, xavA64CspSetNth(xavA64CspSetNth(nth(4n, x), si, [head(al_at(v, si)), 9n, 29n, off]), ri, [head(al_at(v, ri)), 9n, 29n, off])), al_wrap((k + 1n)), [sym("movz"), 9n, 0n, 0n]);
            })),
            "written between the call and its reload"
          ]
        ]
    )
  );
}

/**
 * The reload-before-capture mutation of the site `(e k ...)`: when `x0` is saved and the call's result is captured by
 * `mov Xd, x0` before the `x0` reload, the reload and the capture swap places (the result token is lost).
 */
// local
/** @param {readonly unknown[]} form @param {readonly unknown[]} pick @returns {readonly unknown[]} */
function xavA64CspCaptureMut(form, pick) {
  const e = nth(0n, pick);
  const k = nth(1n, pick);
  const fe = nth(e, nth(4n, form));
  const v = vec(...(nth(4n, fe)));
  const site = xavListFold(
    ((a, x) => {
      if ((pairp(x) && al_equal(xavA64CspHead(x), "site") && al_equal(nth(1n, x), k))) {
        return x;
      } else {
        return a;
      }
    }),
    null,
    xavA64CspDropN(nth(2n, nth(6n, fe)), 7n)
  );
  const x0 = xavListFold(
    ((a, p) => {
      if (al_equal(nth(0n, p), "x0")) {
        return p;
      } else {
        return a;
      }
    }),
    null,
    tail(nth(2n, site))
  );
  const ri = (
    (x0 === null)
      ? -1n
      : xavA64CspFind(v, al_wrap((k + 1n)), 1n, ((x) => {
        return (
          al_truthy(member(head(x), [sym("ldur-x"), sym("ldr-x")]))
            ? al_equal(tail(x), [0n, 29n, nth(2n, x0)])
            : null
        );
      }))
  );
  const ci = (
    (ri < 0n)
      ? -1n
      : xavA64CspFind(v, al_wrap((k + 1n)), 1n, ((x) => {
        return (al_eq(head(x), sym("mov-rr")) && al_equal(nth(2n, x), 0n));
      }))
  );
  if (((ci < 0n) || (ci > ri))) {
    return null;
  } else {
    return [
      [
        "a64-csp-real-neg-reload-before-capture",
        xavA64CspUpdEnt(form, e, ((x) => {
          return xavA64CspSetNth(x, 4n, xavA64CspSetNth(xavA64CspSetNth(nth(4n, x), ci, al_at(v, ri)), ri, al_at(v, ci)));
        })),
        "no longer held anywhere"
      ]
    ];
  }
}

/**
 * Binding mutations of entry `e` of dump `form`: a deleted or shifted imap range, a def bound outside its range, an
 * unknown AIR function, a moved call origin.
 */
// local
/** @param {readonly unknown[]} form @param {bigint} e @returns {readonly unknown[]} */
function xavA64CspBindMuts(form, e) {
  const fe = nth(e, nth(4n, form));
  const s = nth(2n, nth(6n, fe));
  const rs = tail(tail(nth(3n, s)));
  const secF = ((f) => {
    return xavA64CspUpdEnt(form, e, ((x) => {
      return xavA64CspUpdSec(x, f);
    }));
  });
  const ds = tail(nth(4n, s));
  const d0 = xavListFold(
    ((a, d) => {
      if (((a === null) && (!(al_truthy(xavStrStartsWithP(nth(2n, d), "=")))))) {
        return d;
      } else {
        return a;
      }
    }),
    null,
    ds
  );
  const ds_2 = xavListFold(
    ((a, d) => {
      if (al_equal(d, d0)) {
        return a;
      } else {
        return append(a, [d]);
      }
    }),
    null,
    ds
  );
  const far = xavListFold(
    ((a, r) => {
      if (((a === null) && (nth(4n, r) < nth(3n, head(rs))))) {
        return r;
      } else {
        return a;
      }
    }),
    null,
    reverse(rs)
  );
  return [
    [
      "a64-csp-real-neg-imap-delete",
      secF(((x) => {
        return xavA64CspSetNth(x, 3n, cons(sym("imap"), cons(nth(1n, nth(3n, x)), tail(rs))));
      })),
      "imap"
    ],
    [
      "a64-csp-real-neg-imap-shift",
      secF(((x) => {
        const r0 = head(rs);
        return xavA64CspSetNth(x, 3n, cons(
          sym("imap"),
          cons(
            nth(1n, nth(3n, x)),
            cons([nth(0n, r0), nth(1n, r0), nth(2n, r0), nth(3n, r0), al_wrap((nth(4n, r0) + 1n))], tail(rs))
          )
        ));
      })),
      "imap"
    ],
    [
      "a64-csp-real-neg-imap-fn",
      secF(((x) => {
        return xavA64CspSetNth(x, 3n, cons(sym("imap"), cons([sym("fn"), "no_such_fn"], rs)));
      })),
      "names no AIR-L function"
    ],
    [
      "a64-csp-real-neg-def-anchor",
      secF(((x) => {
        return xavA64CspSetNth(x, 4n, cons(
          sym("def"),
          cons(
            [nth(0n, d0), [[sym("main"), al_wrap((nth(1n, head(nth(1n, d0))) + 1n)), 0n]], nth(2n, d0)],
            tail(ds_2)
          )
        ));
      })),
      "def"
    ]
  ];
}

/** Kernel exercising -O2 PTW cold range traps (`rt_err_i32_rng`, `rt_err_u8_rng`) and nogc `u8-vec-u16-at` under [A-CSP]. */
// local
/** @returns {string} */
function xavA64CspPtwRngSrc() {
  return ("(def noinl-id ((x i64)) -> i64 (if (fx= x 999999999) (fx+ x 1) x))\n" + "(def i32-fill ((v !i32-vec) (i i64) (n i64) (b i64)) -> !i32-vec\n" + "  (if (fx>= i n) v (i32-fill (i32-vec-set v i (fx- b (fx* i 17))) (fx+ i 1) n b)))\n" + "(def u8-fill ((v !u8-vec) (i i64) (n i64) (b i64)) -> !u8-vec\n" + "  (if (fx>= i n) v (u8-fill (u8-vec-set v i (fx+ b i)) (fx+ i 1) n b)))\n" + "(def main () -> i64\n" + "  (let ((a (i32-fill (i32-vec-make 8 0) 0 8 (noinl-id 77)))\n" + "        (u (u8-fill (u8-vec-make 8 0) 0 8 (noinl-id 7))))\n" + "    (fx+ (i32-vec-ref a 0) (u8-vec-u16-at u 0))))\n" + "(main)\n");
}

/** Kernel exercising -O2 R5-unboxed `(fix)` loop IV (`_r5ub_0` in `x24`) across a cold `rt_fbip_i32_vec_set` safepoint. */
// local
/** @returns {string} */
function xavA64CspR5ubShiftSrc() {
  return ("(def- shift-loop ((a !i32-vec) (ub i64) (j i64) (key i64) (ks i64)) -> !i32-vec\n" + "  (if (and (fx>= j 0) (fx> (i32-vec-ref a (fx+ ub j)) ks))\n" + "    (let ((uj (i32-vec-ref a (fx+ ub j))))\n" + "      (shift-loop (i32-vec-set a (fx+ ub (fx+ j 1)) uj) ub (fx- j 1) key ks))\n" + "    (i32-vec-set a (fx+ ub (fx+ j 1)) key)))\n" + "(def main () -> i64\n" + "  (let* (((a !i32-vec) (i32-vec-make 16 5))\n" + "         ((b !i32-vec) (shift-loop a 0 10 1 2)))\n" + "    (i32-vec-ref b 0)))\n" + "(main)\n");
}

/** Kernel exercising back-to-back fused `l.<cmp>` + `l.select` chains reusing `x0` under [A-CSP] (`xa-be-a64-ev-anchor`). */
// local
/** @returns {string} */
function xavA64CspFusedSelChainSrc() {
  return ("(def sink (ok a b) (if ok (len a) (len b)))\n" + "(def probe ((s str) (n i64)) -> i64 (if (fx= n 999999999) 0 (fx+ (len s) n)))\n" + "(def check-chain ((s str) b0 b1 b2)\n" + "  (let* ((m (if (fx>= (len s) 4) (probe s (fx- (len s) 4)) -1))\n" + "         (a8 (and (fx>= m 0) (fx= (fxand m 7) 0))))\n" + "    (sink (and b0 b1 b2 a8) (cat \"x=\" (str m)) (cat (str b0) (str b1) (str b2) (str m)))))\n" + "(def main () (check-chain \"0123456789\" t t t))\n" + "(main)\n");
}

/**
 * Kernel exercising an SLP-vectorized function (`has-simd = t`, `ldur-q` + `v-dup-d`) whose `f64` call result is saved
 * into a callee-saved FPR via `v-mov` across a second call and used afterwards under [A-CSP].
 */
// local
/** @returns {string} */
function xavA64CspSimdVmovSrc() {
  return ("(struct Pose (x f64) (y f64) (th f64))\n" + "(def fcos-w (x)\n" + "  (if (f64> x 100.0) (fcos-w (f64- x 1.0)) (f64- 1.0 (f64* 0.5 (f64* x x)))))\n" + "(def fsin-w (x)\n" + "  (if (f64> x 100.0) (fsin-w (f64- x 1.0)) (f64- x (f64* 0.16666666666666666 (f64* x (f64* x x))))))\n" + "(def- wrap ((x f64)) -> f64 (if (f64> x 3.14) (wrap (f64- x 6.28)) x))\n" + "(def- compose ((a Pose) (b Pose)) -> Pose\n" + "  (let* ((u (wrap (Pose-th a))) (v (wrap (Pose-th b)))\n" + "         (c (fcos-w u)) (s (fsin-w u)) (x (Pose-x b)) (y (Pose-y b)))\n" + "    (make-Pose (f64+ (Pose-x a) (f64- (f64* c x) (f64* s y)))\n" + "               (f64+ (Pose-y a) (f64+ (f64* s x) (f64* c y))) (wrap (f64+ u v)))))\n" + "(def se2-compose ((a Pose) (b Pose)) -> Pose (compose a b))\n" + "(def main () -> i64\n" + "  (let* ((r1 (se2-compose (make-Pose 1.5 -2.0 0.25) (make-Pose 3.0 4.0 0.5)))\n" + "         (r2 (se2-compose r1 (make-Pose -1.0 2.5 -0.3))))\n" + "    (if (f64> (Pose-x r2) 0.0) 1 0)))\n" + "(main)\n");
}

/** Real-dump csp fixtures: `(pos negs strict-negs)` built from compiled `-v2` dumps, or a diagnostic string. */
/** @param {string} comp @param {string} td @caps (!fs !exec !try) @returns {unknown} */
function xavA64CspRealCases(comp, td) {
  const fa = xavA64CspRealDump(comp, td, "a64_csp_real", xavA64CspRealSrc(), null);
  const fb = xavA64CspRealDump(comp, td, "a64_csp_far", xavA64CspFarSrc(), null);
  const fc = xavA64CspRealDump(comp, td, "a64_csp_ptw_rng", xavA64CspPtwRngSrc(), true);
  const fd = xavA64CspRealDump(comp, td, "a64_csp_r5ub_shift", xavA64CspR5ubShiftSrc(), true);
  const fe = xavA64CspRealDump(comp, td, "a64_csp_fused_sel", xavA64CspFusedSelChainSrc(), true);
  const ff = xavA64CspRealDump(comp, td, "a64_csp_simd_vmov", xavA64CspSimdVmovSrc(), true);
  if (stringp(fa)) {
    return fa;
  } else if (stringp(fb)) {
    return fb;
  } else if (stringp(fc)) {
    return fc;
  } else if (stringp(fd)) {
    return fd;
  } else if (stringp(fe)) {
    return fe;
  } else if (stringp(ff)) {
    return ff;
  } else {
    const pick = xavA64CspPickSite(nth(4n, fa), 0n);
    const pfar = xavA64CspPickFar(nth(4n, fb), 0n);
    if ((pick === null)) {
      return "real csp dump has no val cold-safepoint site";
    } else if ((pfar === null)) {
      return "far-offset csp dump has no save slot below x29 - 256";
    } else {
      const far = xavA64CspFarMuts(fb, pfar);
      return [
        cons(
          ["a64-csp-real-pos", null, fa],
          cons(
            ["a64-csp-real-ptw-rng-o2", null, fc],
            cons(
              ["a64-csp-real-r5ub-shift-o2", null, fd],
              cons(
                ["a64-csp-real-fused-sel-chain-o2", null, fe],
                cons(["a64-csp-real-simd-vmov-o2", null, ff], nth(0n, far))
              )
            )
          )
        ),
        append(
          xavA64CspSiteMuts(fa, pick),
          append(xavA64CspCaptureMut(fa, pick), append(xavA64CspBindMuts(fa, nth(0n, pick)), nth(1n, far)))
        ),
        [
          [
            "a64-csp-real-neg-v1-root",
            cons(sym("xa-air-a64-mir-dump"), tail(xavA64CspTakeN(fa, 5n))),
            "requires --legacy-dump"
          ]
        ]
      ];
    }
  }
}

/** Parsed `-v2` dump form of the kernel `src` compiled under the name `nm` in `td` (`o2` selects `-O2`), or a diagnostic. */
// local
/** @param {string} comp @param {string} td @param {string} nm @param {string} src @param {boolean} o2 @caps (!fs !exec !try) @returns {unknown} */
function xavA64CspRealDump(comp, td, nm, src, o2) {
  const sp = xavPathJoin(td, (nm + ".aln"));
  const dp = xavPathJoin(td, (nm + ".a64dump"));
  const _w = writeFile(sp, src);
  const fn = (al_truthy(o2) ? "xa-dump-air-a64-mir-o2-to" : "xa-dump-air-a64-mir-to");
  const [ok, msg] = xavRunCmd([comp, "--call", fn, "--aln-file-arg", sp, "--arg", dp], ("dump-a64 " + nm));
  if ((!al_truthy(ok))) {
    return msg;
  } else {
    return head(parseLisp(readFile(dp)));
  }
}

/**
 * Run the real-dump csp fixtures (xav-a64-csp-real-cases) under Tier A with `--strict-binding` and without
 * `--legacy-dump` (the -v1 root case): the number of cases, or the first failure.
 */
// local
/** @param {string} comp @param {string} td @param {readonly unknown[]} rtA @caps (!fs !exec !try) @returns {unknown} */
function xavA64CspRunReal(comp, td, rtA) {
  const rc = xavA64CspRealCases(comp, td);
  if (stringp(rc)) {
    return ("A64 csp real-dump fixtures: " + rc);
  } else {
    const [okp, np, errp] = xavA64RunPosLoop(nth(0n, rc), xavA64CspStrictTbls(rtA), rtA, 0n);
    if ((okp === null)) {
      return errp;
    } else {
      const [okn, nn, errn] = xavA64RunNegLoop(
  xavA64CspLmap(((c) => {
    return [nth(0n, c), null, nth(1n, c), nth(2n, c)];
  }), append(nth(1n, rc), nth(2n, rc))),
  xavA64CspStrictTbls(rtA),
  rtA,
  0n
);
      if ((okn === null)) {
        return errn;
      } else {
        return al_wrap((np + nn));
      }
    }
  }
}

