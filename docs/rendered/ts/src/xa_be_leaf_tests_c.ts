// [Alien pure view (ts) | 31 fns, 0 structs | 4 effectful]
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

/** Part C self-test entry: "OK <n>" or raises. */
export function xaBeLeafPartcSelftest(): unknown {
  return ("OK " + al_str(xaBeLeafStLoop(
    "xa-be-leaf-partc-selftest",
    xaAppendFast(
      xaBeLeafStcXmmCases(),
      xaAppendFast(
        xaBeLeafStcMetaCases(),
        xaAppendFast(xaBeLeafStcReplayCases(), xaAppendFast(xaBeLeafStcT9Cases(), xaBeLeafStcT15bCases()))
      )
    ),
    0n
  )));
}

