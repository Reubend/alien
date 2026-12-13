// [Alien pure view (ts) | 56 fns, 0 structs | 6 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** `-O2` AIR-L of the spilling four-argument `f64` kernel `f64-wide` (bench/leaf_cabi/frames.aln). */
export function xaBeLeafFxF64wide(): unknown {
  return xaBeLeafFxMod(
    [
      "  (func f64-wide ((a val) (b val) (c val) (d val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap noreturn) loop-opt)",
      "    (block entry ((a val) (b val) (c val) (d val))",
      "      (= (l_0 i64) (l.val.bits a))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (l_2 b1) (l.eq l_1 (i 5)))",
      "      (br l_2 lb_0 lb_3))",
      "    (block lb_0 ()",
      "      (= (l_3 val) (h.refine a (fact (tag 5))))",
      "      (= (l_4 i64) (l.load (type i64) l_3 (i -5)))",
      "      (= (l_5 i64) (l.and l_4 (i 248)))",
      "      (= (l_6 b1) (l.eq l_5 (i 216)))",
      "      (br l_6 lb_2 lb_3))",
      "    (block lb_2 ()",
      "      (= (l_8 i64) (l.val.bits b))",
      "      (= (l_9 i64) (l.and l_8 (i 7)))",
      "      (= (l_10 b1) (l.eq l_9 (i 5)))",
      "      (br l_10 lb_4 lb_3))",
      "    (block lb_4 ()",
      "      (= (l_11 val) (h.refine b (fact (tag 5))))",
      "      (= (l_12 i64) (l.load (type i64) l_11 (i -5)))",
      "      (= (l_13 i64) (l.and l_12 (i 248)))",
      "      (= (l_14 b1) (l.eq l_13 (i 216)))",
      "      (br l_14 lb_6 lb_3))",
      "    (block lb_6 ()",
      "      (= (l_16 i64) (l.val.bits c))",
      "      (= (l_17 i64) (l.and l_16 (i 7)))",
      "      (= (l_18 b1) (l.eq l_17 (i 5)))",
      "      (br l_18 lb_7 lb_3))",
      "    (block lb_7 ()",
      "      (= (l_19 val) (h.refine c (fact (tag 5))))",
      "      (= (l_20 i64) (l.load (type i64) l_19 (i -5)))",
      "      (= (l_21 i64) (l.and l_20 (i 248)))",
      "      (= (l_22 b1) (l.eq l_21 (i 216)))",
      "      (br l_22 lb_9 lb_3))",
      "    (block lb_9 ()",
      "      (= (l_24 i64) (l.val.bits d))",
      "      (= (l_25 i64) (l.and l_24 (i 7)))",
      "      (= (l_26 b1) (l.eq l_25 (i 5)))",
      "      (br l_26 lb_10 lb_3))",
      "    (block lb_10 ()",
      "      (= (l_27 val) (h.refine d (fact (tag 5))))",
      "      (= (l_28 i64) (l.load (type i64) l_27 (i -5)))",
      "      (= (l_29 i64) (l.and l_28 (i 248)))",
      "      (= (l_30 b1) (l.eq l_29 (i 216)))",
      "      (br l_30 body_0 lb_3))",
      "    (block body_0 ()",
      "      (= (l_32 f64) (l.load (type f64) a (i 3)))",
      "      (= (l_33 f64) (l.load (type f64) b (i 3)))",
      "      (= (l_34 f64) (l.fmul l_32 l_33))",
      "      (= (l_35 f64) (l.load (type f64) c (i 3)))",
      "      (= (l_36 f64) (l.load (type f64) d (i 3)))",
      "      (= (l_37 f64) (l.fmul l_35 l_36))",
      "      (= (l_40 f64) (l.fadd l_32 l_35))",
      "      (= (l_43 f64) (l.fadd l_33 l_36))",
      "      (= (l_44 f64) (l.fsub l_34 l_37))",
      "      (= (l_45 f64) (l.fsub l_40 l_43))",
      "      (= (l_46 f64) (l.fmul l_44 l_45))",
      "      (= (l_47 f64) (l.fadd l_34 l_40))",
      "      (= (l_48 f64) (l.fmul l_46 l_47))",
      "      (= (l_49 f64) (l.fmul l_34 l_43))",
      "      (= (l_50 f64) (l.fadd l_48 l_49))",
      "      (= (l_51 f64) (l.fmul l_37 l_40))",
      "      (= (l_52 f64) (l.fmul l_45 l_47))",
      "      (= (l_53 f64) (l.fsub l_44 l_52))",
      "      (= (l_54 f64) (l.fadd l_51 l_53))",
      "      (= (l_55 f64) (l.fadd l_50 l_54))",
      "      (= (l_56 ptr) (l.alloc (i 16) (i 4312)))",
      "      (l.store (type f64) l_56 (i 8) l_55)",
      "      (= (r23 val) (l.tag l_56 (i 5)) (facts (kind f64)))",
      "      (ret r23))",
      "    (block lb_3 ()",
      "      (attrs cold)",
      "      (trap (sym type))))"
    ]
  );
}

/**
 * Unified clone MIR of f64-wide compiled under the explicit clone context: with the Win64 target descriptor its frame
 * draws XMM temporaries from `(5 4 3 2 1 0)` (w64-p), without it from the shared `(15 14 0 1 2 3)` (the forced-old
 * picker negative of Test #11). cs-p selects the framed callee-saved target.
 */
export function xaBeLeafStcW64Mir(w64P: unknown, csP: unknown): unknown {
  const u = xaBeLeafUnify(xaBeLeafStFn(xaBeLeafFxF64wide(), "f64-wide"), xaBeLeafStcFfff(), "f64");
  if ((u === null)) {
    return null;
  } else {
    return xaBeX64LeafUCompile(
      nth(0n, u),
      "f",
      "t",
      (al_truthy(csP) ? xaBeX64LeafRaTgtCs(true) : xaBeX64LeafRaTgtWin64()),
      (al_truthy(w64P) ? xaTgtLookup("x86-64-pc-windows-msvc") : null)
    );
  }
}

export function xaBeLeafStcFfff(): unknown {
  return [cons("a", "f64"), cons("b", "f64"), cons("c", "f64"), cons("d", "f64")];
}

/** Highest XMM register a MIR names (-1 without XMM operands). */
export function xaBeLeafStcMaxXmm(mir: unknown): unknown {
  const us = xaBeX64LeafXmmUsed(mir, null);
  if (al_eq(us, sym("unknown"))) {
    return 99n;
  } else {
    return xaBeLeafStcMax(us, -1n);
  }
}

export function xaBeLeafStcMax(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    return xaBeLeafStcMax(tail(xs), ((head(xs) > m) ? head(xs) : m));
  }
}

/** Clone check of a Win64 MIR (cs-p framed target, private spill slots), tier or 0. */
export function xaBeLeafStcW64Tier(mir: unknown, csP: unknown): unknown {
  if ((mir === null)) {
    return -1n;
  } else {
    const r = xaBeX64LeafUCloneChecked(mir, "f", "t", null, true, csP, null, true, null);
    if ((r === null)) {
      return 0n;
    } else {
      return al_vec_ref(r, 1n);
    }
  }
}

/**
 * Test #11 / Neon R1 MEDIUM-1 / Sol R1 B4: the Win64 leaf frame's candidate list is the frame-local `(5 4 3 2 1 0)` at
 * selection time (no post-pass rename): every other frame keeps `(15 14 0 1 2 3)`, the Win64 clone never names
 * xmm6..xmm15 and is selected, and the forced-old picker names xmm15 / xmm14 and declines.
 */
export function xaBeLeafStcXmmCases(): unknown {
  const f29 = xaAirListToVec(xaBeLeafStRep(null, 29n, null));
  const fw = xaBeX64FrWithXmmCands(f29, [5n, 4n, 3n, 2n, 1n, 0n]);
  const nw = xaBeLeafStcW64Mir(true, true);
  const no = xaBeLeafStcW64Mir(null, true);
  return [
    ["w64-frame-default-candidates", xaBeX64FrXmmCands(f29), [15n, 14n, 0n, 1n, 2n, 3n]],
    ["w64-frame-leaf-candidates", xaBeX64FrXmmCands(fw), [5n, 4n, 3n, 2n, 1n, 0n]],
    ["w64-frame-nil-candidates-unchanged", al_eq(xaBeX64FrWithXmmCands(f29, null), f29), true],
    ["w64-picker-first-volatile", xaBeX64PickXmmTemp(fw, null), 5n],
    ["w64-picker-forbid-skips", xaBeX64PickXmmTemp(fw, [5n, 4n]), 3n],
    ["default-picker-unchanged", xaBeX64PickXmmTemp(f29, [15n]), 14n],
    ["w64-direct-temps-no-xmm-above-5", al_bool((xaBeLeafStcMaxXmm(nw) <= 5n)), true],
    ["w64-direct-temps-clone-tier1", xaBeLeafStcW64Tier(nw, true), 1n],
    ["w64-forced-old-picker-names-xmm14-15", al_bool((xaBeLeafStcMaxXmm(no) >= 14n)), true],
    ["w64-forced-old-picker-clone-rejected", xaBeLeafStcW64Tier(no, true), 0n]
  ];
}

/** A two-record payload: a Tier-2 export and a declined one. */
export function xaBeLeafStcRecs(): unknown {
  return [["fa", 2n, 16n, 8n, 32n, 12n, 48n, 40n], ["nb", 0n, 96n, 20n, 0n, 0n, 0n, 0n]];
}

/** Payload s with byte i replaced by v. */
export function xaBeLeafStcPoke(s: unknown, i: unknown, v: unknown): unknown {
  return bytesConcat([al_sub(s, 0n, i), xaDwcBytes([v]), al_sub(s, al_wrap((i + 1n)), al_len(s))]);
}

export function xaBeLeafStcMetaCases(): unknown {
  const p = xaBeLeafGmEncode(xaBeLeafStcRecs());
  const d = xaBeLeafGmDecode(p);
  return [
    ["gm-size-exact", al_len(p), al_wrap((al_wrap((16n + 80n)) + 6n))],
    ["gm-magic", al_sub(p, 0n, 8n), "ALNLEAF1"],
    ["gm-roundtrip-names", [al_vec_ref(nth(0n, d), 0n), al_vec_ref(nth(1n, d), 0n)], ["fa", "nb"]],
    [
      "gm-roundtrip-extents",
      [
        al_vec_ref(nth(0n, d), 3n),
        al_vec_ref(nth(0n, d), 4n),
        al_vec_ref(nth(0n, d), 5n),
        al_vec_ref(nth(0n, d), 6n),
        al_vec_ref(nth(0n, d), 7n),
        al_vec_ref(nth(0n, d), 8n)
      ],
      [16n, 8n, 32n, 12n, 48n, 40n]
    ],
    [
      "gm-tier0-zero-fields",
      [al_vec_ref(nth(1n, d), 1n), al_vec_ref(nth(1n, d), 5n), al_vec_ref(nth(1n, d), 7n)],
      [0n, 0n, 0n]
    ],
    ["gm-rejects-bad-magic", xaBeLeafGmDecode(xaBeLeafStcPoke(p, 0n, 66n)), null],
    ["gm-rejects-version-2", xaBeLeafGmDecode(xaBeLeafStcPoke(p, 8n, 2n)), null],
    ["gm-rejects-trailing-byte", xaBeLeafGmDecode((p + "x")), null],
    ["gm-rejects-truncated", xaBeLeafGmDecode(al_sub(p, 0n, al_wrap((al_len(p) - 1n)))), null],
    ["gm-rejects-text-sec-2", xaBeLeafGmDecode(xaBeLeafStcPoke(p, 24n, 2n)), null],
    ["gm-rejects-reserved", xaBeLeafGmDecode(xaBeLeafStcPoke(p, 28n, 1n)), null],
    [
      "gm-rejects-tier0-with-fast",
      xaBeLeafGmDecode(xaBeLeafGmEncode([["nb", 0n, 96n, 20n, 120n, 4n, 0n, 0n]])),
      null
    ],
    [
      "gm-rejects-tier1-zero-slow",
      xaBeLeafGmDecode(xaBeLeafGmEncode([["fa", 1n, 16n, 8n, 32n, 12n, 48n, 0n]])),
      null
    ],
    [
      "gm-rejects-overlap",
      xaBeLeafGmDecode(xaBeLeafGmEncode([["fa", 1n, 16n, 8n, 32n, 12n, 48n, 40n], ["nb", 0n, 60n, 4n, 0n, 0n, 0n, 0n]])),
      null
    ],
    [
      "gm-rejects-dup-names",
      xaBeLeafGmDecode(xaBeLeafGmEncode([["fa", 0n, 16n, 8n, 0n, 0n, 0n, 0n], ["fa", 0n, 32n, 8n, 0n, 0n, 0n, 0n]])),
      null
    ],
    [
      "gm-rejects-tier3",
      xaBeLeafGmDecode(xaBeLeafGmEncode([["fa", 3n, 16n, 8n, 32n, 12n, 48n, 40n]])),
      null
    ],
    ["gm-empty-payload-ok", xaBeLeafGmDecode(xaBeLeafGmEncode(null)), null],
    [
      "gm-nops-10",
      xaDwcBytes(reverse([102n, 46n, 15n, 31n, 132n, 0n, 0n, 0n, 0n, 0n])),
      xaBeLeafGmNops(10n)
    ],
    ["gm-nops-12", al_len(xaBeLeafGmNops(12n)), 12n],
    ["gm-x64-fill-nops", xaBeLeafGmX64FillP((xaDwcBytes([195n]) + xaBeLeafGmNops(15n)), 1n, 16n), true],
    [
      "gm-x64-fill-rejects-int3",
      xaBeLeafGmX64FillP((xaDwcBytes([195n]) + xaBeLeafGmNops(14n) + xaDwcBytes([204n])), 1n, 16n),
      null
    ],
    [
      "gm-x64-end-before-fill",
      xaBeLeafGmEnd((xaDwcBytes([195n]) + xaBeLeafGmNops(15n)), "x86-64", 0n, 16n),
      1n
    ],
    [
      "gm-a64-end-before-nops",
      xaBeLeafGmEnd(
        xaBeLeafStcA64Words([
          3596551104n,
          3573751839n,
          3573751839n,
          3573751839n,
          3573751839n,
          3573751839n,
          3573751839n,
          3573751839n
        ]),
        "aarch64",
        0n,
        32n
      ),
      4n
    ],
    [
      "gm-a64-end-no-fill",
      xaBeLeafGmEnd(xaBeLeafStcA64Words([3596551104n, 3596551104n]), "aarch64", 0n, 8n),
      8n
    ],
    ["macho-leaf-header", xaBeLeafStcMachoShape(true), [4n, 520n, 4n, "__leaf", 33554432n]],
    ["macho-no-leaf-header", xaBeLeafStcMachoShape(null), [4n, 440n, 3n, "", 0n]],
    ["macho-leaf-g-layout-ok", xaDwoMLayoutOkP(xaObjMachoEmit(xaBeLeafStcBundle(true))), true],
    ["macho-leaf-shift", xaDwoMLeafD(xaObjMachoEmit(xaBeLeafStcBundle(true))), 80n],
    ["macho-leaf-payload-verbatim", xaBeLeafStcMachoPayload(), p],
    ["elf-note-padded", (al_len(xaObjLeafElfNote(p)) & 3n), 0n],
    ["elf-note-desc-roundtrip", xaBeLeafNoteDesc(xaObjLeafElfNote(p)), p],
    [
      "coff-alienlf-flags",
      nth(4n, head(xaObjLeafCoffDsecs(xaBeLeafStcBundle(true), null))),
      1110444096n
    ]
  ];
}

/** Little-endian words as a byte string. */
export function xaBeLeafStcA64Words(ws: unknown): unknown {
  return xaDwcBytes(xaBeLeafStcWordsRev(ws, null));
}

export function xaBeLeafStcWordsRev(ws: unknown, acc: unknown): unknown {
  if ((ws === null)) {
    return acc;
  } else {
    return xaBeLeafStcWordsRev(tail(ws), xaBeLeafMdU(head(ws), 4n, acc));
  }
}

/** A one-function AArch64 Apple bundle, with the Section 6.3 payload of `xa-be-leaf-stc-recs` in field 16 when leaf-p. */
export function xaBeLeafStcBundle(leafP: unknown): unknown {
  const b = xaObjMkBundle(
    "aarch64",
    "darwin",
    "macho64",
    true,
    "",
    0n,
    0n,
    xaBeLeafStcA64Words([3596551104n, 3596551104n]),
    null,
    0n,
    null,
    null,
    null,
    [xaObjMkSym("f", sym("text"), 0n, 0n, sym("func"))],
    null
  );
  if (al_truthy(leafP)) {
    return xaBeLeafGmSet(b, xaBeLeafGmEncode(xaBeLeafStcRecs()), null);
  } else {
    return b;
  }
}

/** `(ncmds sizeofcmds nsects sect4-name sect4-flags)` of the Mach-O object of the bundle. */
export function xaBeLeafStcMachoShape(leafP: unknown): unknown {
  const o = xaObjMachoEmit(xaBeLeafStcBundle(leafP));
  return [
    xaDwoRd(o, 16n, 4n),
    xaDwoRd(o, 20n, 4n),
    xaDwoRd(o, 96n, 4n),
    (al_truthy(leafP) ? xaBeLeafGmCstr(al_sub(o, 344n, 360n), 0n, 16n) : ""),
    (al_truthy(leafP) ? xaDwoRd(o, 408n, 4n) : 0n)
  ];
}

/** The `__ALIEN,__leaf` bytes of the leaf bundle's Mach-O object (section offset 392, size 384). */
export function xaBeLeafStcMachoPayload(): unknown {
  const o = xaObjMachoEmit(xaBeLeafStcBundle(true));
  return al_sub(o, xaDwoRd(o, 392n, 4n), al_wrap((xaDwoRd(o, 392n, 4n) + xaDwoRd(o, 384n, 8n))));
}

/**
 * Full validator replay of function fname of the AIR-L module text in file path for C parameters cps and C return
 * cret: `(unified replay-exact unpriv-verified one-return attrs-delta tier-tags)`; every flag nil when the unified
 * pipeline declines.
 */
/** @caps (!fs-ro) */
export function xaBeLeafStReplayFile(path: unknown, fname: unknown, cps: unknown, cret: unknown): unknown {
  const f = xaBeLeafStFn(readFile(path), fname);
  const u = xaBeLeafUnify(f, cps, cret);
  if ((u === null)) {
    return [null, null, null, null, null, null];
  } else {
    return [
      true,
      xaBeLeafUbVerifyFn(f, nth(1n, u), cps, cret, nth(2n, u)),
      xaBeLeafUbVerifyAirP(nth(1n, u), true),
      al_bool((xaListLen(xaAirFnRets(nth(1n, u))) === 1n)),
      xaBeLeafUbAttrsDeltaP(nth(0n, u), nth(1n, u)),
      xaBeLeafUbTagList(xaAirFnParams(f), nth(3n, u))
    ];
  }
}

/**
 * `-O2` AIR-L of the untyped `(def f64-add-raw (a b) (f64+ a b))` (Test #15a, Opus R7-1c): header loads straight on the
 * parameters, the payload read of a between the two checks, and one shared cold `rt_b_f64_add` arm feeding the join.
 */
export function xaBeLeafFxF64addraw(): unknown {
  return xaBeLeafFxMod(
    [
      "  (func f64-add-raw ((a val) (b val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div) loop-opt)",
      "    (block entry ((a val) (b val))",
      "      (= (l_0 i64) (l.val.bits a))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (l_2 b1) (l.eq l_1 (i 5)))",
      "      (br l_2 lb_2 lb_0))",
      "    (block lb_2 ()",
      "      (= (l_3 i64) (l.load (type i64) a (i -5)))",
      "      (= (l_4 i64) (l.and l_3 (i 248)))",
      "      (= (l_5 b1) (l.eq l_4 (i 216)))",
      "      (br l_5 lb_3 lb_0))",
      "    (block lb_3 ()",
      "      (= (l_6 f64) (l.load (type f64) a (i 3)))",
      "      (= (l_7 i64) (l.val.bits b))",
      "      (= (l_8 i64) (l.and l_7 (i 7)))",
      "      (= (l_9 b1) (l.eq l_8 (i 5)))",
      "      (br l_9 lb_4 lb_0))",
      "    (block lb_4 ()",
      "      (= (l_10 i64) (l.load (type i64) b (i -5)))",
      "      (= (l_11 i64) (l.and l_10 (i 248)))",
      "      (= (l_12 b1) (l.eq l_11 (i 216)))",
      "      (br l_12 lb_5 lb_0))",
      "    (block lb_5 ()",
      "      (= (l_13 f64) (l.load (type f64) b (i 3)))",
      "      (= (l_14 f64) (l.fadd l_6 l_13))",
      "      (= (l_15 ptr) (l.alloc (i 16) (i 4312)))",
      "      (l.store (type f64) l_15 (i 8) l_14)",
      "      (= (l_16 val) (l.tag l_15 (i 5)))",
      "      (jump lb_1 l_16))",
      "    (block lb_0 ()",
      "      (attrs cold)",
      "      (= (l_17 val) (call.rt (sym rt_b_f64_add) a b))",
      "      (jump lb_1 l_17))",
      "    (block lb_1 ((r0 val))",
      "      (ret r0)))"
    ]
  );
}

/** Unified result of the untyped f64 add for C `((a f64) (b f64)) -> f64`. */
export function xaBeLeafStcAddraw(): unknown {
  return xaBeLeafUnify(
    xaBeLeafStFn(xaBeLeafFxF64addraw(), "f64-add-raw"),
    [cons("a", "f64"), cons("b", "f64")],
    "f64"
  );
}

export function xaBeLeafStcReplayCases(): unknown {
  const u = xaBeLeafStcAddraw();
  return [
    ["f64-add-raw-untyped-unified", al_bool((!(u === null))), true],
    [
      "f64-add-raw-untyped-raw-carriers",
      (
        (u === null)
          ? null
          : xaBeLeafUbTagList(xaAirFnParams(xaBeLeafStFn(xaBeLeafFxF64addraw(), "f64-add-raw")), nth(3n, u))
      ),
      ["raw-f64", "raw-f64"]
    ],
    [
      "f64-add-raw-untyped-script",
      ((u === null) ? null : xaBeLeafStRules(nth(2n, u))),
      ["r0", "r11f", "r6", "r6final"]
    ],
    [
      "f64-add-raw-untyped-no-cold-call",
      ((u === null) ? true : xaBeLeafStHasOpP(nth(1n, u), "call.rt", null)),
      null
    ],
    [
      "f64-add-raw-untyped-box-gone",
      ((u === null) ? true : xaBeLeafStHasOpP(nth(1n, u), "l.alloc", null)),
      null
    ],
    ["f64-add-raw-untyped-one-ret", ((u === null) ? 0n : xaListLen(xaAirFnRets(nth(1n, u)))), 1n]
  ];
}

/** A raw-word AArch64 Apple bundle carrying an empty Section 6.3 payload (zero records), so the gate's Mach-O checks run. */
export function xaBeLeafStcHb(words: unknown, data: unknown, locals: unknown, globals: unknown): unknown {
  return xaBeLeafGmSet(
    xaObjMkBundle(
      "aarch64",
      "darwin",
      "macho64",
      true,
      "",
      0n,
      0n,
      xaBeLeafStcA64Words(words),
      xaDwcBytes(data),
      0n,
      null,
      null,
      locals,
      globals,
      null
    ),
    xaBeLeafGmEncode(null),
    null
  );
}

/** An IR-built AArch64 Apple bundle (the compiler's own object collector) carrying an empty Section 6.3 payload. */
export function xaBeLeafStcIr(code: unknown, data: unknown, globals: unknown): unknown {
  return xaBeLeafGmSet(
    xaBeA64EmitObjBundle(code, data, 0n, globals, null, xaTgtLookup("aarch64-apple-darwin"), null),
    xaBeLeafGmEncode(null),
    null
  );
}

/**
 * The hand-built bundle of kind: "ws4" (the tests/multi_target/ws4_macho_test.aln subsections shape: roots 0, 16, 20,
 * one BRANCH26 at 4 against _fn_helper, N_ALT_ENTRY on L_intra and d_off8), "backspan" (a backward b.eq from 12 to 0
 * merges the candidate at 8), "globalonly" (a global _g at 16 merged by a fallthrough span and reached by a bl from
 * another atom: the BRANCH26 names _g), "pageoff1" (an 8-byte load at addend 16 and an ldrb at addend 1 against one data
 * label), "xid-a" / "xid-b" (one load of data + 8 through the label at 8, or through the label at 0 with addend 8),
 * "xpart-a" / "xpart-b" (a local T reached by a bl; the second build adds an unreferenced local behind a ret, a new
 * root that moves T to another atom).
 */
export function xaBeLeafStcHbKind(kind: unknown): unknown {
  const nop = 3573751839n;
  const ret = 3596551104n;
  const d8 = [0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n];
  if (al_equal(kind, "ws4")) {
    return xaBeLeafStcHb([1409286208n, 2483027971n, ret, 0n, ret, ret], [0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 1n, 0n, 0n, 0n, 0n, 0n, 0n, 0n], [
      xaObjMkSym("L_intra", sym("text"), 8n, 0n, sym("func")),
      xaObjMkSym("d_off8", sym("data"), 8n, 8n, sym("obj"))
    ], [
      xaObjMkSym("fn_live", sym("text"), 0n, 16n, sym("func")),
      xaObjMkSym("fn_helper", sym("text"), 16n, 4n, sym("func")),
      xaObjMkSym("fn_dead", sym("text"), 20n, 4n, sym("func"))
    ]);
  } else if (al_equal(kind, "backspan")) {
    return xaBeLeafStcHb([nop, ret, nop, 1426063264n, ret, ret], d8, [xaObjMkSym("L_mid", sym("text"), 8n, 0n, sym("func"))], [
      xaObjMkSym("fn_a", sym("text"), 0n, 16n, sym("func")),
      xaObjMkSym("fn_b", sym("text"), 20n, 4n, sym("func"))
    ]);
  } else if (al_equal(kind, "globalonly")) {
    return xaBeLeafStcHb([2483027972n, ret, nop, nop, nop, ret], d8, null, [
      xaObjMkSym("fn_main", sym("text"), 0n, 8n, sym("func")),
      xaObjMkSym("fn_c", sym("text"), 8n, 8n, sym("func")),
      xaObjMkSym("g", sym("text"), 16n, 8n, sym("func"))
    ]);
  } else if (al_equal(kind, "pageoff1")) {
    return xaBeLeafStcIr([
      [sym("lbl"), "pf_main"],
      [sym("adrp-ldr-lbl"), 8n, "pf_tbl", 64n, 16n],
      [sym("adrp-ldr-lbl"), 9n, "pf_tbl", 8n, 1n],
      [sym("ret")]
    ], [[sym("lbl"), "pf_tbl"], [sym("u64"), 1n], [sym("u64"), 2n], [sym("u64"), 3n]], ["pf_main"]);
  } else if ((al_equal(kind, "xid-a") || al_equal(kind, "xid-b"))) {
    return xaBeLeafStcIr([
      [sym("lbl"), "xi_f"],
      (
        al_equal(kind, "xid-a")
          ? [sym("adrp-ldr-lbl"), 8n, "xi_b", 64n, 0n]
          : [sym("adrp-ldr-lbl"), 8n, "xi_a", 64n, 8n]
      ),
      [sym("ret")]
    ], [[sym("lbl"), "xi_a"], [sym("u64"), 1n], [sym("lbl"), "xi_b"], [sym("u64"), 2n]], ["xi_f"]);
  } else if ((al_equal(kind, "xpart-a") || al_equal(kind, "xpart-b"))) {
    return xaBeLeafStcHb([2483027973n, ret, nop, ret, nop, nop, ret], d8, (
      al_equal(kind, "xpart-a")
        ? [xaObjMkSym("xp_t", sym("text"), 20n, 0n, sym("func"))]
        : [
          xaObjMkSym("xp_u", sym("text"), 16n, 0n, sym("func")),
          xaObjMkSym("xp_t", sym("text"), 20n, 0n, sym("func"))
        ]
    ), [
      xaObjMkSym("xp_main", sym("text"), 0n, 8n, sym("func")),
      xaObjMkSym("xp_r", sym("text"), 8n, 8n, sym("func"))
    ]);
  } else {
    throw new Error(("xa-be-leaf-stc-hb-kind: unknown kind " + kind));
  }
}

/**
 * Gate self-test entry: write the bundle of kind as the Mach-O object path, its ELF twin `<path>.twin.o` and its bundle
 * symbol manifest `<path>.manifest` (the three gate inputs of an Apple build). Returns t.
 */
/** @caps (!fs) */
export function xaBeLeafStWriteBundle(kind: unknown, path: unknown): unknown {
  const b = xaBeLeafStcHbKind(kind);
  writeFile(path, xaObjMachoEmit(b));
  writeFile((path + ".twin.o"), xaObjElfEmit(b));
  writeFile((path + ".manifest"), xaObjLeafManifest(b));
  return true;
}

/**
 * The synthetic `fn-pre` of op (`"l.sdiv"` or `"l.srem"`): the `xa-word-u64-unbox-op` diamond on each parameter, then
 * `(br (l.ne wb 0) ok z)` with a cold pre-effect `(trap (sym div0))`, the division, and the C `-> u64` box.
 */
export function xaBeLeafFxSdivu(op: unknown): unknown {
  return xaBeLeafFxMod(
    [
      "  (func sdiv-u ((a val) (b val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)",
      "    (block entry ((a val) (b val)) (= (l_0 i64) (l.val.bits a)) (= (l_1 i64) (l.and l_0 (i 7))) (= (mgk1 b1) (l.eq l_1 (i 0)))",
      "      (br mgk1 orok_3 orn_1))",
      "    (block orn_1 () (= (mgk3 b1) (l.eq l_1 (i 6))) (br mgk3 orok_3 ortr_4))",
      "    (block ortr_4 () (attrs cold) (trap (sym type)))",
      "    (block orok_3 () (= (l_4 i64) (l.val.bits b)) (= (l_5 i64) (l.and l_4 (i 7))) (= (mgk6 b1) (l.eq l_5 (i 0))) (br mgk6 orok_8 orn_6))",
      "    (block orn_6 () (= (mgk8 b1) (l.eq l_5 (i 6))) (br mgk8 orok_8 ortr_9))",
      "    (block ortr_9 () (attrs cold) (trap (sym type)))",
      "    (block orok_8 () (= (l_11 b1) (l.eq l_1 (i 0))) (br l_11 lb_0 lb_1))",
      "    (block lb_0 () (= (l_12 i64) (l.sar l_0 (i 3))) (jump lb_2 l_12))",
      "    (block lb_1 () (attrs cold) (= (l_13 i64) (call.rt (sym rt_w1d_val_to_low_u64) a)) (jump lb_2 l_13))",
      "    (block lb_2 ((l_8 i64)) (= (l_15 i64) (l.val.bits b)) (= (l_16 i64) (l.and l_15 (i 7))) (= (l_17 b1) (l.eq l_16 (i 0)))",
      "      (br l_17 lb_3 lb_4))",
      "    (block lb_3 () (= (l_18 i64) (l.sar l_15 (i 3))) (jump lb_5 l_18))",
      "    (block lb_4 () (attrs cold) (= (l_19 i64) (call.rt (sym rt_w1d_val_to_low_u64) b)) (jump lb_5 l_19))",
      "    (block lb_5 ((l_14 i64)) (= (nz1 b1) (l.ne l_14 (i 0))) (br nz1 ok_6 z_7))",
      "    (block z_7 () (attrs cold) (trap (sym div0)))",
      ("    (block ok_6 () (= (q_8 i64) (" + op + " l_8 l_14)) (= (r16 val) (call.rt (sym rt_w1d_u64_to_val) q_8)) (ret r16)))")
    ]
  );
}

/**
 * Test #9 full-replay cases: both ops unify through the whole replay (two R11 transactions, the witnessed division,
 * R5 / R6), keep the division with `(attr nz t)` and one `(trap "leaf_bail")`, and select Tier 2 on x86-64 SysV and
 * AArch64 (Win64 declines its Tier-2 outcome until the live RtlVirtualUnwind gate).
 */
export function xaBeLeafStcT9Cases(): unknown {
  const uu = [cons("a", "u64"), cons("b", "u64")];
  const d = xaBeLeafFxSdivu("l.sdiv");
  const r = xaBeLeafFxSdivu("l.srem");
  const ud = xaBeLeafStUnify(d, uu, "u64");
  const ur = xaBeLeafStUnify(r, uu, "u64");
  return [
    ["t9-sdiv-full-replay", xaBeLeafStSum(ud), [["raw-u64-mod", "raw-u64-mod"], ["i64"], 1n]],
    ["t9-srem-full-replay", xaBeLeafStSum(ur), [["raw-u64-mod", "raw-u64-mod"], ["i64"], 1n]],
    [
      "t9-sdiv-script",
      ((ud === null) ? null : xaBeLeafStRules(nth(2n, ud))),
      ["r11u", "r11u", "r5", "r8", "r6", "r6final", "r9"]
    ],
    [
      "t9-sdiv-witnessed-nz",
      (al_truthy(ud) ? xaBeLeafStHasOpP(nth(1n, ud), "l.sdiv", "nz") : null),
      true
    ],
    [
      "t9-srem-witnessed-nz",
      (al_truthy(ur) ? xaBeLeafStHasOpP(nth(1n, ur), "l.srem", "nz") : null),
      true
    ],
    ["t9-sdiv-w2-witness-no-sar", ((ud === null) ? null : nth(4n, ud)), [["q_8", sym("w2")]]],
    [
      "t9-sdiv-box-collapsed",
      (al_truthy(ud) ? xaBeLeafStHasOpP(nth(1n, ud), "call.rt", null) : null),
      null
    ],
    ["t9-sdiv-x64-sysv-tier2", xaBeLeafStX64Tier(d, uu, "u64", null), 2n],
    ["t9-srem-x64-sysv-tier2", xaBeLeafStX64Tier(r, uu, "u64", null), 2n],
    ["t9-sdiv-a64-tier2", xaBeLeafStA64Tier(d, uu, "u64"), 2n],
    ["t9-srem-a64-tier2", xaBeLeafStA64Tier(r, uu, "u64"), 2n]
  ];
}

/**
 * Live Test #9 object for leaf_cabi_c.aln: the x86-64 SysV (isa "x86-64") or AArch64 (isa "aarch64") fast bodies
 * `xa_lf_fast_sdivu` / `xa_lf_fast_sremu` of the full-replay fixtures, as selected and checked by the real leaf drivers,
 * each followed by a stand-in `xa_lf_slow_*` returning 0xdeadbeef (the bailout target), written as an ELF object at
 * path. Returns t, or nil when either export declines.
 */
/** @caps (!fs) */
export function xaBeLeafStWriteT9(isa: unknown, path: unknown): unknown {
  const cd = xaBeLeafStcT9Fast(isa, "sdivu", "l.sdiv");
  const cr = xaBeLeafStcT9Fast(isa, "sremu", "l.srem");
  if (((cd === null) || (cr === null))) {
    return null;
  } else {
    const b = (
      al_equal(isa, "x86-64")
        ? xaEmitX64ObjBundle(
          xaAppendFast(cd, cr),
          null,
          0n,
          ["xa_lf_fast_sdivu", "xa_lf_fast_sremu"],
          null,
          null
        )
        : xaBeA64EmitObjBundle(
          xaAppendFast(cd, cr),
          null,
          0n,
          ["xa_lf_fast_sdivu", "xa_lf_fast_sremu"],
          null,
          xaTgtLookup("aarch64-linux"),
          null
        )
    );
    writeFile(path, xaObjElfEmit(b));
    return true;
  }
}

export function xaBeLeafStcT9Fast(isa: unknown, cSym: unknown, op: unknown): unknown {
  const f = xaBeLeafStFn(xaBeLeafFxSdivu(op), "");
  const d = xaFfiMkExport(cSym, "sdiv-u", [cons("a", "u64"), cons("b", "u64")], "u64");
  const idx = mapPut(new Map(), "f", [f]);
  const cl = (
    al_equal(isa, "x86-64")
      ? xaBeX64LeafUTry(d, "f", idx, xaTgtLookup("x86-64-linux"))
      : xaBeA64LeafUTry(d, "f", idx)
  );
  if (((cl === null) || (!(al_vec_ref(cl, 3n) === 2n)))) {
    return null;
  } else if (al_equal(isa, "x86-64")) {
    return xaAppendFast(al_vec_ref(cl, 1n), [[0n, xaBeLeafSlowLbl(cSym)], [4n, 0n, 3735928559n], [21n]]);
  } else {
    return xaAppendFast(
      al_vec_ref(cl, 1n),
      [
        [sym("lbl"), xaBeLeafSlowLbl(cSym)],
        [sym("movz"), 0n, 48879n, 0n],
        [sym("movk"), 0n, 57005n, 1n],
        [sym("ret")]
      ]
    );
  }
}

/** `u64-inc` from the `-O2` dump of its kernel source; sym replaces the R4 cold arm's runtime routine. */
export function xaBeLeafFxU64inc(sym_2: unknown): unknown {
  return xaBeLeafFxMod(
    [
      "  (func u64-inc ((p val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div noreturn) (caps ffi) loop-opt)",
      "    (block entry ((p val))",
      "      (= (l_0 i64) (l.val.bits p))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (mgk1 b1) (l.eq l_1 (i 0)))",
      "      (br mgk1 body_0 orn_1))",
      "    (block orn_1 ()",
      "      (= (mgk3 b1) (l.eq l_1 (i 6)))",
      "      (br mgk3 body_0 ortr_4))",
      "    (block ortr_4 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block body_0 ()",
      "      (= (v6 val) (h.const (i 0)) (facts fix))",
      "      (= (sbm7 i64) (l.tc.load (type i64) (sym sandbox)))",
      "      (= (sbc8 b1) (l.eq sbm7 (i 2)))",
      "      (br sbc8 ffcl_5 sbo_7))",
      "    (block sbo_7 ()",
      "      (= (fpf11 b1) (l.eq l_1 (i 0)))",
      "      (br fpf11 ffp_8 ffcl_5))",
      "    (block ffp_8 ()",
      "      (= (fpp12 b1) (l.gt l_0 (i 0)))",
      "      (br fpp12 ffo_9 ffcl_5))",
      "    (block ffo_9 ()",
      "      (= (ffb18 i64) (l.shr l_0 (i 3)))",
      "      (= (ffp19 ptr) (l.i64.to.ptr ffb18) (cap ffi))",
      "      (= (ffv21 i64) (l.load (type i64) ffp19 (i 0)))",
      "      (= (ffh22 i64) (l.shl ffv21 (i 3)))",
      "      (= (ffk23 i64) (l.sar ffh22 (i 3)))",
      "      (= (ffq24 b1) (l.eq ffk23 ffv21))",
      "      (br ffq24 ffok_12 ffcl_5))",
      "    (block ffok_12 ()",
      "      (= (ffx25 val) (l.fix.word ffh22) (attr tag0 t))",
      "      (jump ffjn_6 ffx25))",
      "    (block ffcl_5 ()",
      "      (attrs cold)",
      "      (= (ffc26 val) (call.rt (sym rt_ffi_read_i64) p v6) (cap ffi))",
      "      (jump ffjn_6 ffc26))",
      "    (block ffjn_6 ((ffr_27 val))",
      "      (= (l_5 i64) (l.val.bits ffr_27))",
      "      (= (l_6 i64) (l.and l_5 (i 7)))",
      "      (= (l_7 b1) (l.eq l_6 (i 0)))",
      "      (br l_7 lb_0 lb_1))",
      "    (block lb_0 ()",
      "      (= (l_8 i64) (l.sar l_5 (i 3)))",
      "      (jump lb_2 l_8))",
      "    (block lb_1 ()",
      "      (attrs cold)",
      ("      (= (l_9 i64) (call.rt (sym " + sym_2 + ") ffr_27))"),
      "      (jump lb_2 l_9))",
      "    (block lb_2 ((l_4 i64))",
      "      (= (l_10 i64) (l.add l_4 (i 1)))",
      "      (= (r29 val) (call.rt (sym rt_w1d_u64_to_val) l_10))",
      "      (ret r29)))"
    ]
  );
}

export function xaBeLeafStcT15bCases(): unknown {
  const cp = [cons("p", "c-ptr")];
  const src = xaBeLeafFxU64inc("rt_w1d_val_to_low_u64");
  const u = xaBeLeafStUnify(src, cp, "u64");
  return [
    ["t15b-u64inc-full-replay", xaBeLeafStSum(u), [["tagged-56-ptr"], ["i64"], 1n]],
    [
      "t15b-u64inc-r3-consumes-r4",
      ((u === null) ? null : xaBeLeafStRules(nth(2n, u))),
      ["r0", "r2", "r1", "r1", "r5", "r10", "r10", "r10", "r8", "r3", "r10", "r6", "r6final"]
    ],
    [
      "t15b-u64inc-no-val-reads",
      (
        al_truthy(u)
          ? (
            al_bool((!(al_truthy(xaBeLeafStHasOpP(nth(1n, u), "call.rt", null))))) &&
            al_bool((!(al_truthy(xaBeLeafStHasOpP(nth(1n, u), "l.val.bits", null)))))
          )
          : null
      ),
      null
    ],
    ["t15b-u64inc-x64-tier2", xaBeLeafStX64Tier(src, cp, "u64", null), 2n],
    ["t15b-u64inc-a64-tier2", xaBeLeafStA64Tier(src, cp, "u64"), 2n],
    [
      "t15b-u64inc-other-cold-routine-declines",
      xaBeLeafStUnify(xaBeLeafFxU64inc("rt_w1d_val_to_u64"), cp, "u64"),
      null
    ],
    [
      "t15b-u64inc-u64-box-under-c-i64-return-declines",
      xaBeLeafStSum(xaBeLeafStUnify(src, cp, "i64")),
      sym("decline")
    ]
  ];
}

/**
 * Harness-only object CLI of the Test #12 two-export Apple negative control (Sol R9-1, Sol R2-M4): exactly the hosted object
 * CLI (`--call xa-be-leaf-st-obj-cli-short-catch -- <object CLI flags>`, twin and manifest modes included) with the
 * AArch64 `--lib` general trampoline's catch-depth check left as the short `(bcond "cs" "rt_err_catch_depth")`, so the
 * Mach-O object, its ELF twin, its manifest and its metadata are all re-emitted from that branch. No CLI flag sets it.
 */
/** @caps (!io !fs !exec !try !jit) */
export function xaBeLeafStObjCliShortCatch(): unknown {
  return xaCompileAirObjCliOpts(mapPut(xaObjCliParse(xaObjCliAfterDd(sysArgv()), xaObjCliHostedDefaults()), "leaf-test-short-catch", true));
}

/** Build fn-map from parsed AIR module text src and run `xa-be-leaf-unify-mod` on function rname. */
export function xaBeLeafStcModUnify(src: unknown, rname: unknown, cps: unknown, cret: unknown): unknown {
  const pr = xaAirParseStr(src);
  if (al_truthy(xaAirErrP(pr))) {
    throw new Error(("xa-be-leaf-stc-mod-unify: parse failed: " + al_str(tail(pr))));
  } else {
    const fm = xaBeLeafStcFm(xaAirModFuncs(tail(pr)), new Map());
    return xaBeLeafUnifyMod((fm.get(rname) ?? null), fm, cps, cret);
  }
}

export function xaBeLeafStcFm(fs: unknown, m: unknown): unknown {
  if ((fs === null)) {
    return m;
  } else {
    return xaBeLeafStcFm(tail(fs), mapPut(m, al_str(xaAirFnName(head(fs))), head(fs)));
  }
}

/** Run `xa-be-leaf-splice-helpers` on function rname of AIR module text src. */
export function xaBeLeafStcModSplice(src: unknown, rname: unknown): unknown {
  const pr = xaAirParseStr(src);
  if (al_truthy(xaAirErrP(pr))) {
    throw new Error(("xa-be-leaf-stc-mod-splice: parse failed: " + al_str(tail(pr))));
  } else {
    const fm = xaBeLeafStcFm(xaAirModFuncs(tail(pr)), new Map());
    return xaBeLeafSpliceHelpers((fm.get(rname) ?? null), fm);
  }
}

/** Fixture for R2z: `(l.zext i64 (cmp (l.tc.load i64 sandbox) k))`. */
export function xaBeLeafFxR2z(cmp: unknown, k: unknown): unknown {
  return ("(air-module m (func f ((x val)) -> (val) (attrs (effects read))" + " (block entry ((x val)) (= (sb i64) (l.tc.load (type i64) (sym sandbox)))" + " (= (c b1) (" + cmp + " sb (i " + al_str(k) + "))) (= (z i64) (l.zext (type i64) c))" + " (= (w i64) (l.val.bits x)) (= (sh i64) (l.shl z (i 3))) (= (s i64) (l.add w sh))" + " (= (r val) (l.fix.word s)) (ret r))))");
}

/** Fixture for R5u + Granlund-Montgomery constant-divisor `u64-rem` (m = 5165088340638674453 for d = 100). */
export function xaBeLeafFxGm(m: unknown): unknown {
  return ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (tg i64) (l.and w (i 7))) (= (c b1) (l.eq tg (i 0))) (br c lb0 lb1))" + " (block lb0 () (= (u0 i64) (l.sar w (i 3))) (jump lb2 u0))" + " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))" + " (block lb2 ((u i64)) (= (t1 i64) (l.umulh u (i " + al_str(m) + "))) (= (t2 i64) (l.sub u t1))" + " (= (t3 i64) (l.shr t2 (i 1))) (= (t4 i64) (l.add t1 t3)) (= (q i64) (l.shr t4 (i 6)))" + " (= (qd i64) (l.mul q (i 100))) (= (rm i64) (l.sub u qd))" + " (= (rv val) (call.rt (sym rt_w1d_u64_to_val) rm)) (ret rv))))");
}

/** Fixture for R5u with variable-count `l.shl (i 1) k` bounded by `k <= lim`. */
export function xaBeLeafFxVsh(lim: unknown): unknown {
  return ("(air-module m (func f ((k val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + " (block entry ((k val)) (= (w i64) (l.val.bits k)) (= (u i64) (l.sar w (i 3)))" + " (= (ok b1) (l.ule u (i " + al_str(lim) + "))) (br ok go bad))" + " (block bad () (= (z val) (h.const (i 0))) (ret z))" + " (block go () (= (s i64) (l.shl (i 1) u)) (= (rv val) (call.rt (sym rt_w1d_u64_to_val) s)) (ret rv))))");
}

/** Fixture for R7b (`-> bool` join of `l.select` of `h.const t`/`nil`) and `R11bj` (two `bool` params compared via `eq`). */
export function xaBeLeafFxR7bJoin(): unknown {
  return ("(air-module m (func f ((a val) (b val)) -> (val)" + " (block entry ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))" + " (= (c b1) (l.eq wa wb)) (= (ct val) (h.const t)) (= (cn val) (h.const nil))" + " (= (sel val) (l.select c ct cn)) (jump j sel)) (block j ((r val)) (ret r))))");
}

export function xaBeLeafFxR7bEq(): unknown {
  return ("(air-module m (func f ((a val) (b val)) -> (val)" + " (block entry ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))" + " (= (c1 b1) (l.eq wa (i 0))) (= (c2 b1) (l.eq wb (i 0))) (= (ct val) (h.const t)) (= (cn val) (h.const nil))" + " (= (s1 val) (l.select c1 cn ct)) (= (s2 val) (l.select c2 cn ct)) (jump j s1 s2))" + " (block j ((b1 val) (b2 val)) (= (w1 i64) (l.val.bits b1)) (= (w2 i64) (l.val.bits b2))" + " (= (eqb b1) (l.eq w1 w2)) (= (k1 val) (h.const (i 1))) (= (k0 val) (h.const (i 0)))" + " (= (rv val) (l.select eqb k1 k0)) (ret rv))))");
}

export function xaBeLeafFxR11bj(): unknown {
  return ("(air-module m (func f ((a val) (b val)) -> (val)" + " (block entry ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))" + " (= (c b1) (l.eq wa wb)) (= (k1 val) (h.const (i 1))) (= (k0 val) (h.const (i 0)))" + " (= (rv val) (l.select c k1 k0)) (ret rv))))");
}

/** Fixture for R3w (`rt_ffi_write_i64` of `box-rt` on masked or unmasked u64 word, with/without base guard & disp). */
export function xaBeLeafFxR3w(boxRt: unknown, mask: unknown, guardP: unknown, disp: unknown): unknown {
  return ("(air-module m (func f ((p val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))" + " (block entry ((p val) (x val)) (= (wp i64) (l.val.bits p))" + (al_truthy(guardP) ? " (= (gp b1) (l.gt wp (i 0))) (br gp go bad))" : " (jump go))") + " (block bad () (= (neg val) (h.const (i -1))) (ret neg))" + " (block go () (= (wx i64) (l.val.bits x)) (= (tx i64) (l.and wx (i 7))) (= (cx b1) (l.eq tx (i 0))) (br cx lb0 lb1))" + " (block lb0 () (= (u0 i64) (l.sar wx (i 3))) (jump lb2 u0))" + " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))" + " (block lb2 ((u i64))" + (
    al_truthy(mask)
      ? (" (= (um i64) (l.and u (i " + al_str(mask) + "))) (= (bx val) (call.rt (sym " + boxRt + ") um))")
      : (" (= (um i64) (l.xor u (i 1))) (= (bx val) (call.rt (sym " + boxRt + ") um))")
  ) + " (= (fvw i64) (l.val.bits bx)) (= (fvt i64) (l.and fvw (i 7))) (= (fvf b1) (l.eq fvt (i 0))) (br fvf ffv ffcl))" + " (block ffv () (= (ffb i64) (l.shr wp (i 3))) (= (ffp ptr) (l.i64.to.ptr ffb) (cap ffi))" + " (= (ffi i64) (l.sar fvw (i 3))) (l.store (type i64) ffp (i " + al_str(disp) + ") ffi) (= (vn val) (h.const nil)) (jump ffjn vn))" + " (block ffcl () (attrs cold) (= (vo val) (h.const (i 0))) (= (fc val) (call.rt (sym rt_ffi_write_i64) p vo bx) (cap ffi)) (jump ffjn fc))" + " (block ffjn ((fr val)) (= (ok val) (h.const (i 0))) (ret ok))))");
}

/** Fixture for R3w on `rt_ffi_write_u64_be` (unconstrained u64 box). */
export function xaBeLeafFxR3wU64be(): unknown {
  return ("(air-module m (func f ((p val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))" + " (block entry ((p val) (x val)) (= (wp i64) (l.val.bits p)) (= (gp b1) (l.gt wp (i 0))) (br gp go bad))" + " (block bad () (= (neg val) (h.const (i -1))) (ret neg))" + " (block go () (= (wx i64) (l.val.bits x)) (= (tx i64) (l.and wx (i 7))) (= (cx b1) (l.eq tx (i 0))) (br cx lb0 lb1))" + " (block lb0 () (= (u0 i64) (l.sar wx (i 3))) (jump lb2 u0))" + " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))" + " (block lb2 ((u i64)) (= (um i64) (l.xor u (i 1))) (= (bx val) (call.rt (sym rt_w1d_u64_to_val) um))" + " (= (fvw i64) (l.val.bits bx)) (= (fvt i64) (l.and fvw (i 7))) (= (fvf b1) (l.eq fvt (i 0))) (br fvf ffv ffcl))" + " (block ffv () (= (ffq b1) (l.ge fvw (i 0))) (br ffq ffok ffcl))" + " (block ffok () (= (ffb i64) (l.shr wp (i 3))) (= (ffp ptr) (l.i64.to.ptr ffb) (cap ffi))" + " (= (ffi i64) (l.shr fvw (i 3))) (= (bs i64) (l.bswap ffi)) (l.store (type i64) ffp (i 0) bs)" + " (= (vn val) (h.const nil)) (jump ffjn vn))" + " (block ffcl () (attrs cold) (= (vo val) (h.const (i 0))) (= (fc val) (call.rt (sym rt_ffi_write_u64_be) p vo bx) (cap ffi)) (jump ffjn fc))" + " (block ffjn ((fr val)) (= (ok val) (h.const (i 0))) (ret ok))))");
}

/** B0 / interval / rewrite positive and negative cases. */
export function xaBeLeafStcW4a2B0Cases(): unknown {
  const cp1 = [cons("x", "i64")];
  const cu1 = [cons("x", "u64")];
  const cp2 = [cons("a", "i64"), cons("b", "i64")];
  const cpu = [cons("p", "c-ptr"), cons("x", "u64")];
  const uR2zNe = xaBeLeafStUnify(xaBeLeafFxR2z("l.ne", 2n), cp1, "i64");
  const uR2zEq = xaBeLeafStUnify(xaBeLeafFxR2z("l.eq", 2n), cp1, "i64");
  const uGm = xaBeLeafStUnify(xaBeLeafFxGm(5165088340638674453n), cu1, "i64");
  const uVsh = xaBeLeafStUnify(xaBeLeafFxVsh(32n), [cons("k", "i32")], "i64");
  const uR7j = xaBeLeafStUnify(xaBeLeafFxR7bJoin(), cp2, "bool");
  const uR7e = xaBeLeafStUnify(xaBeLeafFxR7bEq(), cp2, "i64");
  const u11bj = xaBeLeafStUnify(xaBeLeafFxR11bj(), [cons("a", "bool"), cons("b", "bool")], "i64");
  const uR3w62 = xaBeLeafStUnify(xaBeLeafFxR3w("rt_w1d_u64_to_val", 4611686018427387903n, true, 0n), cpu, "i64");
  const uR3wi64 = xaBeLeafStUnify(xaBeLeafFxR3w("rt_w1d_i64_to_val", null, true, 0n), cpu, "i64");
  const uR3wbe = xaBeLeafStUnify(xaBeLeafFxR3wU64be(), cpu, "i64");
  const uiv2An = xaBeLeafStAn(
    ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (jump hd (i 0)))" + " (block hd ((i i64)) (= (c b1) (l.ge i (i 100))) (br c done body))" + " (block body () (= (s i64) (l.shl i (i 3))) (= (a i64) (l.add s (i 8))) (= (i2 i64) (l.sar a (i 3))) (jump hd i2))" + " (block done () (ret n))))"),
    [cons("n", "tagged-61-signed")]
  );
  const lsubAn = xaBeLeafStAn(
    ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (= (z val) (h.const (i 50))) (jump hd z))" + " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.le w (i 0))) (br c done body))" + " (block body () (= (w2 i64) (l.sub w (i 8))) (= (x2 val) (l.fix.word w2)) (jump hd x2))" + " (block done () (ret x))))"),
    [cons("n", "tagged-61-signed")]
  );
  const symAn = xaBeLeafStAn(
    ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (jump hd (i 0)))" + " (block hd ((i i64)) (= (c b1) (l.le (i 100) i)) (br c done body))" + " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))" + " (block done () (ret n))))"),
    [cons("n", "tagged-61-signed")]
  );
  return [
    [
      "w4a2-r2z-ne-tier1",
      (pairp(uR2zNe) && al_bool((!(al_truthy(xaBeLeafStHasOpP(nth(1n, uR2zNe), "l.tc.load", null)))))),
      true
    ],
    [
      "w4a2-r2z-eq-tier1",
      (pairp(uR2zEq) && al_bool((!(al_truthy(xaBeLeafStHasOpP(nth(1n, uR2zEq), "l.tc.load", null)))))),
      true
    ],
    ["w4a2-r2z-eq-3-declines", xaBeLeafStUnify(xaBeLeafFxR2z("l.eq", 3n), cp1, "i64"), null],
    ["w4a2-r5u-gm-rem-100-tier1", xaBeLeafStSum(uGm), [["raw-u64-mod"], ["i64"], 0n]],
    [
      "w4a2-r5u-gm-bad-magic-declines",
      xaBeLeafStUnify(xaBeLeafFxGm(5165088340638674452n), cu1, "i64"),
      null
    ],
    ["w4a2-r5u-vsh-32-tier1", xaBeLeafStSum(uVsh), [["raw-i32"], ["i64"], 0n]],
    ["w4a2-r5u-vsh-64-declines", xaBeLeafStUnify(xaBeLeafFxVsh(64n), [cons("k", "i32")], "i64"), null],
    [
      "w4a2-r7b-bool-join-ret-tier1",
      (pairp(uR7j) && al_bool((!(al_truthy(xaBeLeafStHasOpP(nth(1n, uR7j), "h.const", null)))))),
      true
    ],
    [
      "w4a2-r7b-bool-eq-tier1",
      xaBeLeafStSum(uR7e),
      [["tagged-61-signed", "tagged-61-signed"], ["i64"], 0n]
    ],
    ["w4a2-r11bj-two-bool-params-tier1", xaBeLeafStSum(u11bj), [["raw-bool", "raw-bool"], ["i64"], 0n]],
    [
      "w4a2-r3w-write-i64-62bit-tier1",
      xaBeLeafStSum(uR3w62),
      [["tagged-56-ptr", "raw-u64-mod"], ["i64"], 0n]
    ],
    [
      "w4a2-r3w-write-i64-unbounded-u64-declines",
      xaBeLeafStUnify(xaBeLeafFxR3w("rt_w1d_u64_to_val", null, true, 0n), cpu, "i64"),
      null
    ],
    [
      "w4a2-r3w-write-i64-signed-box-tier1",
      xaBeLeafStSum(uR3wi64),
      [["tagged-56-ptr", "raw-u64-mod"], ["i64"], 0n]
    ],
    [
      "w4a2-r3w-write-u64be-tier1",
      xaBeLeafStSum(uR3wbe),
      [["tagged-56-ptr", "raw-u64-mod"], ["i64"], 0n]
    ],
    [
      "w4a2-r3w-missing-base-guard-declines",
      xaBeLeafStUnify(xaBeLeafFxR3w("rt_w1d_u64_to_val", 4611686018427387903n, null, 0n), cpu, "i64"),
      null
    ],
    [
      "w4a2-r3w-wrong-disp-declines",
      xaBeLeafStUnify(xaBeLeafFxR3w("rt_w1d_u64_to_val", 4611686018427387903n, true, 8n), cpu, "i64"),
      null
    ],
    ["w4a2-iv-uiv2-step-bounds", xaBeLeafStAv(uiv2An, "body", "i"), [0n, 99n, null]],
    ["w4a2-iv-lsub-countdown-bounds", xaBeLeafStAv(lsubAn, "body", "x"), [8n, 400n, true]],
    ["w4a2-iv-symmetric-bound", xaBeLeafStAv(symAn, "body", "i"), [0n, 99n, null]]
  ];
}

/**
 * Build an 8-level doubling diamond DAG (`w -> a0 (2x) -> a1 (2x) -> ... -> a7 (2x)` = 256 transitive copies) to
 * verify O(V+E) upfront size-DP rejection with zero exponential cloning.
 */
export function xaBeLeafFxDiamondDag(k: unknown, acc: unknown): unknown {
  if ((k > 7n)) {
    return ("(air-module m (func leaf ((x val)) -> (val) (block e ((x val)) (ret x)))" + acc + " (func w ((x val)) -> (val) (block e ((x val)) (= (r val) (call (sym a7) x)) (ret r))))");
  } else {
    const nm = ("a" + al_str(k));
    const nxt = ((k === 0n) ? "leaf" : ("a" + al_str(al_wrap((k - 1n)))));
    return xaBeLeafFxDiamondDag(al_wrap((k + 1n)), (acc + " (func " + nm + " ((x val)) -> (val) (block e ((x val))" + " (= (r1 val) (call (sym " + nxt + ") x)) (= (r2 val) (call (sym " + nxt + ") r1)) (ret r2)))"));
  }
}

/** Wave 4A-2 helper-splicer positive and negative cases (Section 3.7 + Test #10). */
export function xaBeLeafStcW4a2SpCases(): unknown {
  const cp1 = [cons("x", "i64")];
  const sCt = ("(air-module m" + " (func b ((x val)) -> (val) (block e ((x val)) (= (w i64) (l.val.bits x)) (= (w2 i64) (l.add w (i 8))) (= (r val) (l.fix.word w2)) (ret r)))" + " (func a ((x val)) -> (val) (block e ((x val)) (tailcall (sym b) x)))" + " (func w ((x val)) -> (val) (block e ((x val)) (= (y val) (call (sym a) x))" + "  (= (wy i64) (l.val.bits y)) (= (wy2 i64) (l.add wy (i 16))) (= (r val) (l.fix.word wy2)) (ret r))))");
  const s2c = ("(air-module m" + " (func h ((x val)) -> (val) (block e ((x val)) (jump join x)) (block join ((v val)) (ret v)))" + " (func w ((x val)) -> (val) (block e ((x val)) (= (a val) (call (sym h) x)) (= (b val) (call (sym h) a)) (ret b))))");
  const sCu = ("(air-module m" + " (func hf ((x f64)) -> (f64) (block e ((x f64)) (= (y f64) (l.fadd x x)) (ret y)))" + " (func w ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + "  (block e ((x val)) (= (p f64) (l.load (type f64) x (i 3)))" + "  (= (r f64) (call.u (sym hf) p)) (= (b val) (call.rt (sym rt_f64_box) r)) (ret b))))");
  const sLp = ("(air-module m" + " (func lp ((i val) (n val)) -> (val) (attrs (effects div))" + "  (block entry ((i val) (n val)) (= (wi i64) (l.val.bits i)) (= (wn i64) (l.val.bits n))" + "   (= (c b1) (l.ge wi wn)) (br c done step))" + "  (block step () (= (wi2 i64) (l.add wi (i 8))) (= (i2 val) (l.fix.word wi2)) (jump entry i2 n))" + "  (block done () (ret i)))" + " (func w ((n val)) -> (val) (attrs (effects div))" + "  (block entry ((n val)) (= (wn i64) (l.val.bits n)) (= (ok b1) (l.ule wn (i 800))) (br ok go bad))" + "  (block bad () (= (z val) (h.const (i 0))) (ret z))" + "  (block go () (= (z0 val) (h.const (i 0))) (tailcall (sym lp) z0 n))))");
  const sZr = ("(air-module m" + " (func tr ((x val)) -> (val) (attrs (effects trap noreturn)) (block e ((x val)) (trap (sym type))))" + " (func w ((x val)) -> (val) (attrs (effects trap noreturn))" + "  (block e ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.eq w (i 0))) (br c ok bad))" + "  (block ok () (ret x))" + "  (block bad () (attrs cold) (= (y val) (call (sym tr) x)) (ret y))))");
  const sRec = "(air-module m (func r ((x val)) -> (val) (block e ((x val)) (tailcall (sym r) x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym r) x))))";
  const sMut = "(air-module m (func a ((x val)) -> (val) (block e ((x val)) (tailcall (sym b) x))) (func b ((x val)) -> (val) (block e ((x val)) (tailcall (sym a) x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym a) x))))";
  const sUnk = "(air-module m (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym missing) x))))";
  const sMv = "(air-module m (func h ((x val)) -> (val val) (block e ((x val)) (ret x x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))";
  const sRg = "(air-module m (func h ((x val)) -> (val) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x (attr ret-guard \"i64\")))))";
  const sCap = "(air-module m (func h ((x val)) -> (val) (attrs (caps ffi)) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))";
  const sEff = "(air-module m (func h ((x val)) -> (val) (attrs (effects write)) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))";
  const sPrv = "(air-module m (func h ((x val)) -> (val) (attrs no-tc) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))";
  const sTy = "(air-module m (func h ((x i64)) -> (val) (block e ((x i64)) (= (z val) (h.const (i 0))) (ret z))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))";
  const sAlc = "(air-module m (func h ((x val)) -> (val) (attrs (effects alloc)) (block e ((x val)) (= (p ptr) (l.alloc (i 24) (i 6152))) (= (v val) (l.tag p (i 1))) (ret v))) (func w ((x val)) -> (val) (attrs (effects alloc)) (block e ((x val)) (tailcall (sym h) x))))";
  const sTc = "(air-module m (func h ((x val)) -> (val) (attrs (effects read)) (block e ((x val)) (= (hp i64) (l.tc.load (type i64) (sym hp))) (= (v val) (l.fix.word hp)) (ret v))) (func w ((x val)) -> (val) (attrs (effects read)) (block e ((x val)) (tailcall (sym h) x))))";
  const uCt = xaBeLeafStcModUnify(sCt, "w", cp1, "i64");
  const u2c = xaBeLeafStcModUnify(s2c, "w", cp1, "i64");
  const uCu = xaBeLeafStcModUnify(sCu, "w", [cons("x", "f64")], "f64");
  const uLp = xaBeLeafStcModUnify(sLp, "w", [cons("n", "i32")], "i64");
  const uZr = xaBeLeafStcModUnify(sZr, "w", cp1, "i64");
  const spCt = xaBeLeafStcModSplice(sCt, "w");
  const spLp = xaBeLeafStcModSplice(sLp, "w");
  const lpOrig = xaBeLeafStFn(sLp, "lp");
  const wLp = xaBeLeafStFn(sLp, "w");
  const wCt = xaBeLeafStFn(sCt, "w");
  return [
    ["w4a2-sp-call-to-tailcall-tier1", xaBeLeafStSum(uCt), [["tagged-61-signed"], ["i64"], 0n]],
    [
      "w4a2-sp-call-to-tailcall-post-code-kept",
      (pairp(uCt) ? xaBeLeafStHasOpP(nth(1n, uCt), "l.add", null) : null),
      true
    ],
    ["w4a2-sp-two-calls-and-join-name-tier1", xaBeLeafStSum(u2c), [["tagged-61-signed"], ["i64"], 0n]],
    ["w4a2-sp-call-u-f64-tier1", xaBeLeafStSum(uCu), [["raw-f64"], ["f64"], 0n]],
    ["w4a2-sp-self-loop-entry-tier1", xaBeLeafStSum(uLp), [["raw-i32"], ["i64"], 0n]],
    ["w4a2-sp-zero-ret-pruned-tier2", xaBeLeafStSum(uZr), [["tagged-61-signed"], ["i64"], 1n]],
    ["w4a2-sp-direct-rec-declines", xaBeLeafStcModSplice(sRec, "w"), null],
    ["w4a2-sp-mutual-rec-declines", xaBeLeafStcModSplice(sMut, "w"), null],
    ["w4a2-sp-unknown-callee-declines", xaBeLeafStcModSplice(sUnk, "w"), null],
    ["w4a2-sp-multi-value-declines", xaBeLeafStcModSplice(sMv, "w"), null],
    ["w4a2-sp-ret-guard-declines", xaBeLeafStcModSplice(sRg, "w"), null],
    ["w4a2-sp-cap-widening-declines", xaBeLeafStcModSplice(sCap, "w"), null],
    ["w4a2-sp-eff-widening-declines", xaBeLeafStcModSplice(sEff, "w"), null],
    ["w4a2-sp-priv-callee-declines", xaBeLeafStcModSplice(sPrv, "w"), null],
    ["w4a2-sp-type-mismatch-declines", xaBeLeafStcModSplice(sTy, "w"), null],
    ["w4a2-sp-alloc-helper-declines", xaBeLeafStcModUnify(sAlc, "w", cp1, "i64"), null],
    ["w4a2-sp-tc-helper-declines", xaBeLeafStcModUnify(sTc, "w", cp1, "i64"), null],
    ["w4a2-sp-oversize-diamond-declines", xaBeLeafStcModSplice(xaBeLeafFxDiamondDag(0n, ""), "w"), null],
    [
      "w4a2-sp-verify-rejects-corrupt-edge-arg",
      (
        al_bool((!(spLp === null))) &&
        al_bool((!(al_truthy(xaBeLeafSpVerify(
          wLp,
          spLp,
          [["_li0_", lpOrig, "go", [[sym("var"), "n"], [sym("var"), "z0"]], null]]
        )))))
      ),
      true
    ],
    [
      "w4a2-sp-verify-rejects-wrong-cont",
      (
        al_bool((!(spCt === null))) &&
        al_bool((!(al_truthy(xaBeLeafSpVerify(wCt, spCt, [["_li1_", xaBeLeafStFn(sCt, "a"), "e", [[sym("var"), "x"]], null]])))))
      ),
      true
    ]
  ];
}

/** Fixture for Sol-H1: `v = l.fix.word(k)`, `w = l.val.bits(v)`, `(br (l.eq w cmp-val) bt bf)` returning 1 or 0. */
export function xaBeLeafFxFixw(k: unknown, cmpVal: unknown, attrS: unknown): unknown {
  return ("(air-module m (func f ((x val)) -> (val)" + " (block entry ((x val)) (= (v val) (l.fix.word (i " + al_str(k) + "))" + attrS + ")" + "  (= (w i64) (l.val.bits v)) (= (c b1) (l.eq w (i " + al_str(cmpVal) + "))) (br c bt bf))" + " (block bt () (= (r1 val) (h.const (i 1))) (ret r1))" + " (block bf () (= (r0 val) (h.const (i 0))) (ret r0))))");
}

/** Variable `l.fix.word` counterpart of Sol-H1: `k = l.add 0 val`, `v = l.fix.word(k)`, branch on `w == cmp-val`. */
export function xaBeLeafFxFixwVar(k: unknown, cmpVal: unknown): unknown {
  return ("(air-module m (func f ((x val)) -> (val)" + " (block entry ((x val)) (= (k i64) (l.add (i 0) (i " + al_str(k) + "))) (= (v val) (l.fix.word k))" + "  (= (w i64) (l.val.bits v)) (= (c b1) (l.eq w (i " + al_str(cmpVal) + "))) (br c bt bf))" + " (block bt () (= (r1 val) (h.const (i 1))) (ret r1))" + " (block bf () (= (r0 val) (h.const (i 0))) (ret r0))))");
}

/** Extract the single returned `(imm-i n)` integer of a constant-returning unified clone, or 'bad. */
export function xaBeLeafStcRetImm(u: unknown): unknown {
  if ((u === null)) {
    return sym("bad");
  } else {
    const f = nth(1n, u);
    const blks = xaAirFnBlocks(f);
    return xaBeLeafStcRetImmB(blks, 0n, xaAirVNblks(blks), null);
  }
}

export function xaBeLeafStcRetImmB(blks: unknown, b: unknown, nb: unknown, found: unknown): unknown {
  if ((b >= nb)) {
    if ((found === null)) {
      return sym("bad");
    } else {
      return head(found);
    }
  } else {
    const tm = xaAirBlkTerm(xaAirVBlkAt(blks, b));
    const op = al_str(xaAirTermOp(tm));
    const as = xaAirTermArgs(tm);
    if (al_equal(op, "ret")) {
      if (((found === null) && pairp(as) && pairp(head(as)) && al_eq(head(head(as)), sym("imm-i")))) {
        return xaBeLeafStcRetImmB(blks, al_wrap((b + 1n)), nb, [nth(1n, head(as))]);
      } else {
        return sym("bad");
      }
    } else {
      return xaBeLeafStcRetImmB(blks, al_wrap((b + 1n)), nb, found);
    }
  }
}

/** Build a caller calling non-returning `tr` followed by `n` unreachable calls to identity helper `id` (Sol-M1). */
export function xaBeLeafFxDeadCalls(n: unknown): unknown {
  return ("(air-module m" + " (func tr ((x val)) -> (val) (attrs (effects trap noreturn)) (block e ((x val)) (trap (sym type))))" + " (func id ((x val)) -> (val) (block e ((x val)) (ret x)))" + " (func w ((x val)) -> (val) (attrs (effects trap noreturn))" + "  (block e ((x val)) (= (y0 val) (call (sym tr) x))" + xaBeLeafFxDeadCallsLoop(1n, n, "") + " (ret y" + al_str(n) + "))))");
}

export function xaBeLeafFxDeadCallsLoop(i: unknown, n: unknown, acc: unknown): unknown {
  if ((i > n)) {
    return acc;
  } else {
    return xaBeLeafFxDeadCallsLoop(al_wrap((i + 1n)), n, (acc + " (= (y" + al_str(i) + " val) (call (sym id) y" + al_str(al_wrap((i - 1n))) + "))"));
  }
}

/**
 * Round-2 regression cases: Sol-H1 (immediate & variable `l.fix.word` + unaligned `val` IVs), Sol-H2 (deleted
 * reachable call path & clone-body mutations rejected by `xa-be-leaf-sp-verify`), and Sol-M1 (unreachable `ret`
 * in trap-only callee and 50 unreachable calls after non-returning call).
 */
export function xaBeLeafStcW4a2R2Cases(): unknown {
  const cp1 = [cons("x", "i64")];
  const ivUnaligned = xaBeLeafStAn(
    ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (= (z val) (h.const (i 2))) (jump hd z))" + " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.gt w (i 5))) (br c body done))" + " (block body () (= (w2 i64) (l.sub w (i 1))) (= (x2 val) (l.fix.word w2)) (jump hd x2))" + " (block done () (ret x))))"),
    [cons("n", "tagged-61-signed")]
  );
  const ivNonz = xaBeLeafStAn(
    ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (= (z val) (h.const nil)) (jump hd z))" + " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.lt w (i 80))) (br c body done))" + " (block body () (= (w2 i64) (l.add w (i 8))) (= (x2 val) (l.fix.word w2)) (jump hd x2))" + " (block done () (ret x))))"),
    [cons("n", "tagged-61-signed")]
  );
  const anForged = xaBeLeafStAn(xaBeLeafFxFixw(7n, 7n, " (attr tag0 t)"), [cons("x", "tagged-61-signed")]);
  const fForgedRet = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v val) (l.fix.word (i 7)) (attr tag0 t)) (ret v))))";
  const sLp = ("(air-module m" + " (func lp ((i val) (n val)) -> (val) (attrs (effects div))" + "  (block entry ((i val) (n val)) (= (wi i64) (l.val.bits i)) (= (wn i64) (l.val.bits n))" + "   (= (c b1) (l.ge wi wn)) (br c done step))" + "  (block step () (= (wi2 i64) (l.add wi (i 8))) (= (i2 val) (l.fix.word wi2)) (jump entry i2 n))" + "  (block done () (ret i)))" + " (func w ((n val)) -> (val) (attrs (effects div))" + "  (block entry ((n val)) (= (wn i64) (l.val.bits n)) (= (ok b1) (l.ule wn (i 800))) (br ok go bad))" + "  (block bad () (= (z val) (h.const (i 0))) (ret z))" + "  (block go () (= (z0 val) (h.const (i 0))) (tailcall (sym lp) z0 n))))");
  const wLp = xaBeLeafStFn(sLp, "w");
  const lpOrig = xaBeLeafStFn(sLp, "lp");
  const spLp = xaBeLeafStcModSplice(sLp, "w");
  const recLp = [["_li0_", lpOrig, "go", [[sym("var"), "z0"], [sym("var"), "n"]], null]];
  const wDel = xaBeLeafStFn(
    "(air-module m (func w ((n val)) -> (val) (attrs (effects div)) (block entry ((n val)) (ret n))))",
    "w"
  );
  const spLpBadInst = xaBeLeafStcModSplice(xaBeLeafStMut(sLp, "(l.add wi (i 8))", "(l.add wi (i 16))"), "w");
  const sDeadret = ("(air-module m" + " (func tr ((x val)) -> (val) (attrs (effects trap noreturn))" + "  (block e ((x val)) (trap (sym type))) (block dead () (ret x)))" + " (func w ((x val)) -> (val) (attrs (effects trap noreturn))" + "  (block e ((x val)) (= (y val) (call (sym tr) x)) (ret y))))");
  const spDr = xaBeLeafStcModSplice(sDeadret, "w");
  const sp50 = xaBeLeafStcModSplice(xaBeLeafFxDeadCalls(50n), "w");
  const sUnreach = ("(air-module m" + " (func rec ((x val)) -> (val) (block e ((x val)) (tailcall (sym rec) x)))" + " (func w ((x val)) -> (val)" + "  (block e ((x val)) (jump ok x)) (block ok ((v val)) (ret v))" + "  (block dead () (= (y val) (call (sym rec) x)) (ret y))))");
  const spUr = xaBeLeafStcModSplice(sUnreach, "w");
  return [
    [
      "r2-sol-h1-fixw-imm-7-eq-7-returns-0",
      xaBeLeafStcRetImm(xaBeLeafStUnify(xaBeLeafFxFixw(7n, 7n, ""), cp1, "i64")),
      0n
    ],
    [
      "r2-sol-h1-fixw-imm-7-eq-0-returns-1",
      xaBeLeafStcRetImm(xaBeLeafStUnify(xaBeLeafFxFixw(7n, 0n, ""), cp1, "i64")),
      1n
    ],
    [
      "r2-sol-h1-fixw-imm-13-eq-8-returns-1",
      xaBeLeafStcRetImm(xaBeLeafStUnify(xaBeLeafFxFixw(13n, 8n, ""), cp1, "i64")),
      1n
    ],
    [
      "r2-sol-h1-fixw-imm-neg1-eq-neg1-returns-0",
      xaBeLeafStcRetImm(xaBeLeafStUnify(xaBeLeafFxFixw(-1n, -1n, ""), cp1, "i64")),
      0n
    ],
    [
      "r2-sol-h1-fixw-imm-neg1-eq-neg8-returns-1",
      xaBeLeafStcRetImm(xaBeLeafStUnify(xaBeLeafFxFixw(-1n, -8n, ""), cp1, "i64")),
      1n
    ],
    [
      "r2-sol-h1-fixw-imm-16-aligned-returns-1",
      xaBeLeafStcRetImm(xaBeLeafStUnify(xaBeLeafFxFixw(16n, 16n, ""), cp1, "i64")),
      1n
    ],
    [
      "r2-sol-h1-fixw-imm-neg16-aligned-returns-1",
      xaBeLeafStcRetImm(xaBeLeafStUnify(xaBeLeafFxFixw(-16n, -16n, ""), cp1, "i64")),
      1n
    ],
    [
      "r2-sol-h1-fixw-var-7-eq-7-returns-0",
      xaBeLeafStcRetImm(xaBeLeafStUnify(xaBeLeafFxFixwVar(7n, 7n), cp1, "i64")),
      0n
    ],
    [
      "r2-sol-h1-fixw-var-7-eq-0-returns-1",
      xaBeLeafStcRetImm(xaBeLeafStUnify(xaBeLeafFxFixwVar(7n, 0n), cp1, "i64")),
      1n
    ],
    [
      "r2-sol-h1-fixw-forged-tag0-no-fold",
      xaBeLeafIvDecision(anForged, xaBeLeafIvBidx(anForged, "entry")),
      null
    ],
    ["r2-sol-h1-fixw-forged-tag0-declines", xaBeLeafStUnify(fForgedRet, cp1, "i64"), null],
    [
      "r2-sol-h1-val-iv-unaligned-lsub-widens",
      nth(0n, xaBeLeafStAv(ivUnaligned, "done", "x")),
      xaBeLeafIvSmin()
    ],
    ["r2-sol-h1-val-iv-nonz-entry-widens", nth(0n, xaBeLeafStAv(ivNonz, "hd", "x")), xaBeLeafIvSmin()],
    [
      "r2-sol-h2-sp-verify-good-accepts",
      ((!(spLp === null)) ? xaBeLeafSpVerify(wLp, spLp, recLp) : null),
      true
    ],
    [
      "r2-sol-h2-sp-verify-rejects-deleted-call-path",
      (
        al_truthy(xaBeLeafUbVerifyAirP(wDel, null))
          ? al_bool((!(al_truthy(xaBeLeafSpVerify(wLp, wDel, recLp)))))
          : null
      ),
      true
    ],
    [
      "r2-sol-h2-sp-verify-rejects-mutated-clone-inst",
      al_bool((!(al_truthy(xaBeLeafSpVerify(wLp, spLpBadInst, recLp))))),
      true
    ],
    [
      "r2-sol-m1-dead-ret-callee-2blks",
      (
        (!(spDr === null))
          ? ((xaAirVNblks(xaAirFnBlocks(spDr)) === 2n) ? xaBeLeafUbVerifyAirP(spDr, null) : null)
          : null
      ),
      true
    ],
    [
      "r2-sol-m1-50-dead-calls-after-noret-2blks",
      (
        (!(sp50 === null))
          ? ((xaAirVNblks(xaAirFnBlocks(sp50)) === 2n) ? xaBeLeafUbVerifyAirP(sp50, null) : null)
          : null
      ),
      true
    ],
    [
      "r2-sol-m1-unreach-caller-blk-pruned",
      (
        al_bool((!(spUr === null))) &&
        (
          al_bool((xaAirVNblks(xaAirFnBlocks(spUr)) === 2n)) &&
          al_bool((!al_truthy(xaBeLeafFnHasCallsP(spUr))))
        )
      ),
      true
    ]
  ];
}

/**
 * Live multi-target Sol-H1 parity object writer (x86-64 / AArch64): compiles Sol-H1's exact AIR-L fixtures through
 * the real leaf drivers into ELF object `path` exposing `xa_lf_fast_fw_{pos7,neg1,al16,var7}`. Returns t or nil.
 */
/** @caps (!fs) */
export function xaBeLeafStWriteFixw(isa: unknown, path: unknown): unknown {
  const c1 = xaBeLeafStcFixwFast(isa, "fw_pos7", xaBeLeafFxFixw(7n, 7n, ""));
  const c2 = xaBeLeafStcFixwFast(isa, "fw_neg1", xaBeLeafFxFixw(-1n, -8n, ""));
  const c3 = xaBeLeafStcFixwFast(isa, "fw_al16", xaBeLeafFxFixw(16n, 16n, ""));
  const c4 = xaBeLeafStcFixwFast(isa, "fw_var7", xaBeLeafFxFixwVar(7n, 7n));
  if (((c1 === null) || (c2 === null) || (c3 === null) || (c4 === null))) {
    return null;
  } else {
    const code = xaAppendFast(c1, xaAppendFast(c2, xaAppendFast(c3, c4)));
    const globs = ["xa_lf_fast_fw_pos7", "xa_lf_fast_fw_neg1", "xa_lf_fast_fw_al16", "xa_lf_fast_fw_var7"];
    const b = (
      al_equal(isa, "x86-64")
        ? xaEmitX64ObjBundle(code, null, 0n, globs, null, null)
        : xaBeA64EmitObjBundle(code, null, 0n, globs, null, xaTgtLookup("aarch64-linux"), null)
    );
    writeFile(path, xaObjElfEmit(b));
    return true;
  }
}

export function xaBeLeafStcFixwFast(isa: unknown, cSym: unknown, src: unknown): unknown {
  const f = xaBeLeafStFn(src, "f");
  const d = xaFfiMkExport(cSym, "f", [cons("x", "i64")], "i64");
  const idx = mapPut(new Map(), "f", [f]);
  const cl = (
    al_equal(isa, "x86-64")
      ? xaBeX64LeafUTry(d, "f", idx, xaTgtLookup("x86-64-linux"))
      : xaBeA64LeafUTry(d, "f", idx)
  );
  if (((!(cl === null)) && (al_vec_ref(cl, 3n) === 1n))) {
    return al_vec_ref(cl, 1n);
  } else {
    return null;
  }
}

/**
 * Qualify interior-fill ELF fixture emitter (Sol-M2 + Opus-L1): builds a minimal valid Tier-1 ELF object with an
 * explicit interior alignment fill (aligned, misaligned, or trailing unreachable run) on AArch64 or x86-64.
 */
/** @caps (!fs) */
export function xaBeLeafStWriteFill(kind: unknown, path: unknown): unknown {
  const nop = 3573751839n;
  const ret = 3596551104n;
  const b4 = 335544321n;
  const mov1 = 3531604000n;
  const spec = (al_equal(kind, "a64-ok") ? [
    "aarch64",
    xaBeLeafStcA64Words([b4, 3019899104n, ret, nop, nop, nop, nop, nop, mov1, ret, ret]),
    4n,
    36n,
    40n,
    4n
  ] : (al_equal(kind, "a64-mis") ? [
    "aarch64",
    xaBeLeafStcA64Words([b4, 3019899072n, ret, nop, nop, nop, nop, mov1, ret, ret]),
    4n,
    32n,
    36n,
    4n
  ] : (al_equal(kind, "a64-trail") ? ["aarch64", xaBeLeafStcA64Words([b4, mov1, ret, nop, ret, ret]), 4n, 16n, 20n, 4n] : (al_equal(kind, "x64-ok") ? [
    "x86-64",
    xaDwcBytes(reverse([235n, 0n, 72n, 133n, 255n, 116n, 9n, 195n, 15n, 31n, 132n, 0n, 0n, 0n, 0n, 0n, 144n, 195n, 195n])),
    2n,
    16n,
    18n,
    1n
  ] : (al_equal(kind, "x64-mis") ? [
    "x86-64",
    xaDwcBytes(reverse([235n, 0n, 72n, 133n, 255n, 116n, 7n, 195n, 102n, 15n, 31n, 68n, 0n, 0n, 144n, 195n, 195n])),
    2n,
    14n,
    16n,
    1n
  ] : (al_equal(kind, "x64-trail") ? ["x86-64", xaDwcBytes(reverse([235n, 0n, 195n, 144n, 195n, 195n])), 2n, 3n, 5n, 1n] : (() => { throw new Error(("xa-be-leaf-st-write-fill: unknown kind " + kind)); })()))))));
  const arch = nth(0n, spec);
  const tb = nth(1n, spec);
  const clen = nth(2n, spec);
  const flen = nth(3n, spec);
  const soff = nth(4n, spec);
  const slen = nth(5n, spec);
  const locs = [
    xaObjMkSym("xa_lf_fast_f", sym("text"), clen, flen, sym("func")),
    xaObjMkSym("xa_lf_slow_f", sym("text"), soff, slen, sym("func"))
  ];
  const globs = [xaObjMkSym("f", sym("text"), 0n, clen, sym("func"))];
  const b0 = xaObjMkBundle(arch, "linux", "elf64", true, "", 0n, 0n, tb, null, 0n, null, null, locs, globs, null);
  const b1 = xaBeLeafGmSet(b0, xaBeLeafGmEncode([["f", 1n, 0n, clen, clen, flen, soff, slen]]), null);
  writeFile(path, xaObjElfEmit(b1));
  return true;
}

/** `csh` (`(l.shl phi 3)` header compare) positive + wrap-attack negative regressions (rule (f) / (g) after R733). */
export function xaBeLeafStcCshCases(): unknown {
  const sd = [cons("n", "tagged-61-signed")];
  const anInc = xaBeLeafStAn(
    ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (jump hd (i 0) (i 0)))" + " (block hd ((i i64) (q i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.ge s (i 56))) (br c done body))" + " (block body () (= (a i64) (l.add s (i 8))) (= (i2 i64) (l.sar a (i 3))) (= (q2 i64) (l.add q (i 32))) (jump hd i2 q2))" + " (block done () (ret n))))"),
    sd
  );
  const anDec = xaBeLeafStAn(
    ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (jump hd (i 10)))" + " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.le s (i 1))) (br c done body))" + " (block body () (= (i2 i64) (l.sub i (i 1))) (jump hd i2))" + " (block done () (ret n))))"),
    sd
  );
  const anSym = xaBeLeafStAn(
    ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (jump hd (i 56) (i 0)))" + " (block hd ((b i64) (i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.le b s)) (br c done body))" + " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd b i2))" + " (block done () (ret n))))"),
    sd
  );
  const anZt = xaBeLeafStAn(
    ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (jump hd (i 10)))" + " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.ge s (i 56))) (br c done body))" + " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))" + " (block done () (ret n))))"),
    sd
  );
  const anW1 = xaBeLeafStAn(
    ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (jump hd (i 1152921504606846976)))" + " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.lt s (i 0))) (br c body done))" + " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))" + " (block done () (ret n))))"),
    sd
  );
  const anW2 = xaBeLeafStAn(
    ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (jump hd (i 0)))" + " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.lt s (i 9223372036854775807))) (br c body done))" + " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))" + " (block done () (ret n))))"),
    sd
  );
  const anW3 = xaBeLeafStAn(
    ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (jump hd (i 0)))" + " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.ge s (i -9223372036854775808))) (br c body done))" + " (block body () (= (i2 i64) (l.sub i (i 1))) (jump hd i2))" + " (block done () (ret n))))"),
    sd
  );
  return [
    ["w4a2-csh-inc-uiv2-body-i-0-6", xaBeLeafStAv(anInc, "body", "i"), [0n, 6n, null]],
    ["w4a2-csh-inc-lockstep-q-0-192", xaBeLeafStAv(anInc, "body", "q"), [0n, 192n, true]],
    ["w4a2-csh-dec-nonmult8-body-i-1-10", xaBeLeafStAv(anDec, "body", "i"), [1n, 10n, null]],
    ["w4a2-csh-sym-passthrough-body-i-0-6", xaBeLeafStAv(anSym, "body", "i"), [0n, 6n, null]],
    ["w4a2-csh-zero-trip-safe-folds", xaBeLeafIvDecision(anZt, xaBeLeafIvBidx(anZt, "hd")), sym("true")],
    ["w4a2-csh-zero-trip-wrap-2p60-no-fold", xaBeLeafIvDecision(anW1, xaBeLeafIvBidx(anW1, "hd")), null],
    ["w4a2-csh-inc-wrap-smax-widens", nth(1n, xaBeLeafStAv(anW2, "hd", "i")), xaBeLeafIvSmax()],
    ["w4a2-csh-dec-wrap-smin-widens", nth(0n, xaBeLeafStAv(anW3, "hd", "i")), xaBeLeafIvSmin()]
  ];
}

/** Part C self-test entry: "OK <n>" or raises. */
export function xaBeLeafPartcSelftest(): unknown {
  return ("OK " + al_str(xaBeLeafStLoop(
    "xa-be-leaf-partc-selftest",
    xaAppendFast(
      xaBeLeafStcXmmCases(),
      xaAppendFast(
        xaBeLeafStcMetaCases(),
        xaAppendFast(
          xaBeLeafStcReplayCases(),
          xaAppendFast(
            xaBeLeafStcT9Cases(),
            xaAppendFast(
              xaBeLeafStcT15bCases(),
              xaAppendFast(
                xaBeLeafStcW4a2B0Cases(),
                xaAppendFast(
                  xaBeLeafStcW4a2SpCases(),
                  xaAppendFast(xaBeLeafStcW4a2R2Cases(), xaBeLeafStcCshCases())
                )
              )
            )
          )
        )
      )
    ),
    0n
  )));
}

