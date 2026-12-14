// [Alien pure view (ts) | 80 fns, 0 structs | 6 effectful]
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
 * R5 / R6), keep the division with `(attr nz t)` and one `(trap "leaf_bail")`, and select Tier 2 on x86-64 SysV,
 * AArch64 and, through the full leaf driver, Win64 with the `--win64-leaf-tier2` opt-in (declining without it).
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
    ["t9-srem-a64-tier2", xaBeLeafStA64Tier(r, uu, "u64"), 2n],
    ["t9-sdiv-x64-win64-driver-tier2", xaBeLeafStcDrvTier(d, "sdivu", uu, "u64", "win64-t2"), 2n],
    ["t9-srem-x64-win64-driver-tier2", xaBeLeafStcDrvTier(r, "sremu", uu, "u64", "win64-t2"), 2n],
    ["t9-sdiv-x64-sysv-driver-tier2", xaBeLeafStcDrvTier(d, "sdivu", uu, "u64", "x86-64-linux"), 2n],
    [
      "win64-driver-add1-tier2",
      xaBeLeafStcDrvTier(xaBeLeafFxAdd1(), "add1", [cons("x", "i64")], "i64", "win64-t2"),
      2n
    ],
    [
      "win64-driver-write-i32-tier2",
      xaBeLeafStcDrvTier(xaBeLeafFxWritei32(), "wri32", [cons("p", "c-ptr"), cons("v", "i64")], "i64", "win64-t2"),
      2n
    ],
    [
      "t9-sdiv-x64-win64-default-declines",
      xaBeLeafStcDrvTier(d, "sdivu", uu, "u64", "x86-64-pc-windows-msvc"),
      0n
    ],
    [
      "win64-default-add1-declines",
      xaBeLeafStcDrvTier(xaBeLeafFxAdd1(), "add1", [cons("x", "i64")], "i64", "x86-64-pc-windows-msvc"),
      0n
    ],
    [
      "win64-driver-read-u8-tier1",
      xaBeLeafStcDrvTier(xaBeLeafFxReadu8(), "rdu8", [cons("p", "c-ptr")], "i64", "x86-64-pc-windows-msvc"),
      1n
    ],
    [
      "win64-t2-read-u8-tier1",
      xaBeLeafStcDrvTier(xaBeLeafFxReadu8(), "rdu8", [cons("p", "c-ptr")], "i64", "win64-t2"),
      1n
    ],
    [
      "win64-arg-regs-int-f64-int-f64",
      xaBeX64LeafArgRegs(
        [cons("x", "i64"), cons("a", "f64"), cons("y", "i64"), cons("b", "f64")],
        true,
        0n,
        0n,
        0n,
        null
      ),
      [cons(sym("g"), 1n), cons(sym("f"), 1n), cons(sym("g"), 8n), cons(sym("f"), 3n)]
    ],
    [
      "win64-arg-regs-f64-f64-f64-int",
      xaBeX64LeafArgRegs(
        [cons("a", "f64"), cons("b", "f64"), cons("c", "f64"), cons("x", "i64")],
        true,
        0n,
        0n,
        0n,
        null
      ),
      [cons(sym("f"), 0n), cons(sym("f"), 1n), cons(sym("f"), 2n), cons(sym("g"), 9n)]
    ],
    [
      "sysv-arg-regs-int-f64-int-f64",
      xaBeX64LeafArgRegs(
        [cons("x", "i64"), cons("a", "f64"), cons("y", "i64"), cons("b", "f64")],
        null,
        0n,
        0n,
        0n,
        null
      ),
      [cons(sym("g"), 7n), cons(sym("f"), 0n), cons(sym("g"), 6n), cons(sym("f"), 1n)]
    ]
  ];
}

/**
 * Tier the full x86-64 leaf driver `xa-be-x64-leaf-u-try` selects for fixture src exported as c-sym with C params cps
 * and return cret on target tgt (`"win64-t2"`: Win64 with the opt-in marker): 1 or 2, or 0 for the general trampoline.
 */
export function xaBeLeafStcDrvTier(src: unknown, cSym: unknown, cps: unknown, cret: unknown, tgt: unknown): unknown {
  const f = xaBeLeafStFn(src, "");
  const d = xaFfiMkExport(cSym, al_str(xaAirFnName(f)), cps, cret);
  const td0 = xaTgtLookup((al_equal(tgt, "win64-t2") ? "x86-64-pc-windows-msvc" : tgt));
  const cl = xaBeX64LeafUTry(
    d,
    "f",
    mapPut(new Map(), "f", [f]),
    (al_equal(tgt, "win64-t2") ? xaTgtWithWin64LeafTier2(td0) : td0)
  );
  if ((cl === null)) {
    return 0n;
  } else {
    return al_vec_ref(cl, 3n);
  }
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

/**
 * Fixture for R5u bounded-dividend GM remainder `x - umulh(x, m) * 100` with `x = u & mask` (mask nil: unmasked `u`),
 * the fixup-free shape `xa-air-opt-kd-div-rw` emits when the dividend bound admits magic m.
 */
export function xaBeLeafFxGmb(mask: unknown, m: unknown): unknown {
  return ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (tg i64) (l.and w (i 7))) (= (c b1) (l.eq tg (i 0))) (br c lb0 lb1))" + " (block lb0 () (= (u0 i64) (l.sar w (i 3))) (jump lb2 u0))" + " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))" + " (block lb2 ((u i64)) (= (um i64) " + ((mask === null) ? "(l.add u (i 0))" : ("(l.and u (i " + al_str(mask) + "))")) + ")" + " (= (q i64) (l.umulh um (i " + al_str(m) + "))) (= (qd i64) (l.mul q (i 100))) (= (rm i64) (l.sub um qd))" + " (= (rv val) (call.rt (sym rt_w1d_u64_to_val) rm)) (ret rv))))");
}

/**
 * Fixture for R5u chained bounded GM remainders `(x & 65535) % d1 % 100` where the inner `q * d1` is the
 * strength-reduced `p1` form over `s1 = q1 << 8` with inner magic `m1` (d1 = 257: `(l.add s1 q1)`; d1 = 255:
 * `(l.sub s1 q1)`), as `xa-air-opt-kd-div-rw` + SR emit.
 */
export function xaBeLeafFxGmc(p1: unknown, m1: unknown): unknown {
  return xaBeLeafFxGmcT(p1, m1, "i64");
}

/** `xa-be-leaf-fx-gmc` with destination type `sty` for `s1 = q1 << 8` (a narrow type wraps the product). */
export function xaBeLeafFxGmcT(p1: unknown, m1: unknown, sty: unknown): unknown {
  return ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (tg i64) (l.and w (i 7))) (= (c b1) (l.eq tg (i 0))) (br c lb0 lb1))" + " (block lb0 () (= (u0 i64) (l.sar w (i 3))) (jump lb2 u0))" + " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))" + " (block lb2 ((u i64)) (= (um i64) (l.and u (i 65535))) (= (q1 i64) (l.umulh um (i " + al_str(m1) + ")))" + " (= (s1 " + sty + ") (l.shl q1 (i 8))) (= (p1 i64) " + p1 + ") (= (r1 i64) (l.sub um p1))" + " (= (q i64) (l.umulh r1 (i 184467440737095517))) (= (qd i64) (l.mul q (i 100))) (= (rm i64) (l.sub r1 qd))" + " (= (rv val) (call.rt (sym rt_w1d_u64_to_val) rm)) (ret rv))))");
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
    [
      "w4a2-r5u-gm-bounded-1023-tier1",
      xaBeLeafStSum(xaBeLeafStUnify(xaBeLeafFxGmb(1023n, 184467440737095517n), cu1, "i64")),
      [["raw-u64-mod"], ["i64"], 0n]
    ],
    [
      "w4a2-r5u-gm-bounded-unmasked-declines",
      xaBeLeafStUnify(xaBeLeafFxGmb(null, 184467440737095517n), cu1, "i64"),
      null
    ],
    [
      "w4a2-r5u-gm-chained-shl-add-tier1",
      xaBeLeafStSum(xaBeLeafStUnify(xaBeLeafFxGmc("(l.add s1 q1)", 71777214294589696n), cu1, "i64")),
      [["raw-u64-mod"], ["i64"], 0n]
    ],
    [
      "w4a2-r5u-gm-chained-shl-add-commuted-tier1",
      xaBeLeafStSum(xaBeLeafStUnify(xaBeLeafFxGmc("(l.add q1 s1)", 71777214294589696n), cu1, "i64")),
      [["raw-u64-mod"], ["i64"], 0n]
    ],
    [
      "w4a2-r5u-gm-chained-wrong-addend-declines",
      xaBeLeafStUnify(xaBeLeafFxGmc("(l.add s1 um)", 71777214294589696n), cu1, "i64"),
      null
    ],
    [
      "w4a2-r5u-gm-chained-sub-form-declines",
      xaBeLeafStUnify(xaBeLeafFxGmc("(l.sub s1 q1)", 71777214294589696n), cu1, "i64"),
      null
    ],
    [
      "w4a2-r5u-gm-chained-shl-sub-255-tier1",
      xaBeLeafStSum(xaBeLeafStUnify(xaBeLeafFxGmc("(l.sub s1 q1)", 72340172838076674n), cu1, "i64")),
      [["raw-u64-mod"], ["i64"], 0n]
    ],
    [
      "w4a2-r5u-gm-narrow-quotient-shr-declines",
      xaBeLeafStUnify(
        xaBeLeafStMut(xaBeLeafFxGm(5165088340638674453n), "(= (q i64) (l.shr t4", "(= (q i8) (l.shr t4"),
        cu1,
        "i64"
      ),
      null
    ],
    [
      "w4a2-r5u-gm-narrow-umulh-declines",
      xaBeLeafStUnify(
        xaBeLeafStMut(xaBeLeafFxGm(5165088340638674453n), "(= (t1 i64) (l.umulh", "(= (t1 i8) (l.umulh"),
        cu1,
        "i64"
      ),
      null
    ],
    [
      "w4a2-r5u-gm-narrow-t2-sub-declines",
      xaBeLeafStUnify(
        xaBeLeafStMut(xaBeLeafFxGm(5165088340638674453n), "(= (t2 i64) (l.sub", "(= (t2 i32) (l.sub"),
        cu1,
        "i64"
      ),
      null
    ],
    [
      "w4a2-r5u-gm-narrow-t3-shr-declines",
      xaBeLeafStUnify(
        xaBeLeafStMut(xaBeLeafFxGm(5165088340638674453n), "(= (t3 i64) (l.shr", "(= (t3 i32) (l.shr"),
        cu1,
        "i64"
      ),
      null
    ],
    [
      "w4a2-r5u-gm-narrow-t4-add-declines",
      xaBeLeafStUnify(
        xaBeLeafStMut(xaBeLeafFxGm(5165088340638674453n), "(= (t4 i64) (l.add", "(= (t4 i32) (l.add"),
        cu1,
        "i64"
      ),
      null
    ],
    [
      "w4a2-r5u-gm-narrow-qd-mul-declines",
      xaBeLeafStUnify(
        xaBeLeafStMut(xaBeLeafFxGm(5165088340638674453n), "(= (qd i64) (l.mul", "(= (qd i32) (l.mul"),
        cu1,
        "i64"
      ),
      null
    ],
    [
      "w4a2-r5u-gm-chained-narrow-shl-declines",
      xaBeLeafStUnify(xaBeLeafFxGmcT("(l.add s1 q1)", 71777214294589696n, "i8"), cu1, "i64"),
      null
    ],
    [
      "w4a2-r5u-gm-chained-sub-commuted-declines",
      xaBeLeafStUnify(xaBeLeafFxGmc("(l.sub q1 s1)", 72340172838076674n), cu1, "i64"),
      null
    ],
    [
      "w4a2-r5u-gm-bounded-too-wide-declines",
      xaBeLeafStUnify(xaBeLeafFxGmb(4611686018427387903n, 184467440737095517n), cu1, "i64"),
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

/** Wave 4A-3 classifier, signature-gate, and `xa-be-x64-load-tier2-params` emitted `r11`-pair self-tests (Section 3.5, 3.8, Test #10). */
export function xaBeLeafStcW4a3ClsCases(): unknown {
  const tdLin = xaTgtLookup("x86-64-linux");
  const tdW64 = xaTgtLookup("x86-64-pc-windows-msvc");
  const tdA64 = xaTgtLookup("aarch64-linux");
  const tdMac = xaTgtLookup("aarch64-apple-darwin");
  const p8f = [
    cons("a", "f64"),
    cons("b", "f64"),
    cons("c", "f64"),
    cons("d", "f64"),
    cons("e", "f64"),
    cons("f", "f64"),
    cons("g", "f64"),
    cons("h", "f64")
  ];
  const p10i = [
    cons("a", "i64"),
    cons("b", "i64"),
    cons("c", "i64"),
    cons("d", "i64"),
    cons("e", "i64"),
    cons("f", "i64"),
    cons("g", "i64"),
    cons("h", "i64"),
    cons("i", "bool"),
    cons("j", "i32")
  ];
  const p16i = xaAppendFast(
    p10i,
    [
      cons("k", "i64"),
      cons("l", "i64"),
      cons("m", "i64"),
      cons("n", "i64"),
      cons("o", "i64"),
      cons("p", "i64")
    ]
  );
  const p17i = cons(cons("q", "i64"), p16i);
  const cw64 = xaFfiClassifyArgs(p8f, tdW64, 0n);
  const ca64 = xaBeA64ClassifyArgs(p10i, tdA64, 0n);
  const cmac = xaBeA64ClassifyArgs(p10i, tdMac, 0n);
  const frT2 = (() => {
    const f = xaAirListToVec(xaBeLeafStRep(null, 29n, null));
    return mapPut(f, 9n, mapPut(new Map(), 0n, -24n));
  })();
  const t2St = xaBeX64LoadTier2Params([cons(4n, [sym("raw-slot"), 0n])], frT2, [null, null, null]);
  const t2Ins = reverse(head(t2St));
  const t2Body = xaAirListToVec(xaAppendFast([[0n, ".L0"]], xaAppendFast(t2Ins, [[28n, 7n, 7n], [5n, "e", ".Lb"], [21n]])));
  const t2Desc = [[48n, "raw-f64", 8n, cons(sym("mem"), -24n)]];
  return [
    ["w4a3-sig-10-sysv-ok", xaBeX64LeafUSigP(p10i, "i64", null), true],
    ["w4a3-sig-10-win64-ok", xaBeX64LeafUSigP(p10i, "i64", true), true],
    ["w4a3-sig-10-a64-ok", xaBeA64LeafUSigP(p10i, "i64"), true],
    ["w4a3-sig-16-sysv-ok", xaBeX64LeafUSigP(p16i, "i64", null), true],
    ["w4a3-sig-16-win64-ok", xaBeX64LeafUSigP(p16i, "i64", true), true],
    ["w4a3-sig-16-a64-ok", xaBeA64LeafUSigP(p16i, "i64"), true],
    ["w4a3-sig-17-sysv-reject", xaBeX64LeafUSigP(p17i, "i64", null), null],
    ["w4a3-sig-17-win64-reject", xaBeX64LeafUSigP(p17i, "i64", true), null],
    ["w4a3-sig-17-a64-reject", xaBeA64LeafUSigP(p17i, "i64"), null],
    [
      "w4a3-win64-sum8-slots",
      [nth(2n, nth(4n, cw64)), nth(2n, nth(5n, cw64)), nth(2n, nth(6n, cw64)), nth(2n, nth(7n, cw64))],
      [32n, 40n, 48n, 56n]
    ],
    [
      "w4a3-win64-sum8-arg-regs-only4",
      xaBeX64LeafArgRegsCls(cw64, true, null),
      [cons(sym("f"), 0n), cons(sym("f"), 1n), cons(sym("f"), 2n), cons(sym("f"), 3n)]
    ],
    ["w4a3-linux-a64-stack-slots", [nth(2n, nth(8n, ca64)), nth(2n, nth(9n, ca64))], [0n, 8n]],
    [
      "w4a3-apple-a64-packed-slots",
      [nth(2n, nth(8n, cmac)), nth(3n, nth(8n, cmac)), nth(2n, nth(9n, cmac)), nth(3n, nth(9n, cmac))],
      [0n, 1n, 4n, 4n]
    ],
    ["w4a3-load-tier2-params-emits-r11-pair", t2Ins, [[2n, 11n, 5n, 48n], [3n, 5n, -24n, 11n]]],
    [
      "w4a3-load-tier2-params-pair-passes-mir-prefix",
      xaBeLeafPrefixOkExP(t2Body, "x86-64", ".Lb", t2Desc, -32n, -16n, null),
      true
    ],
    [
      "w4a3-frameless-desc-with-stack-rejected",
      xaBeLeafDescOkP(xaBeLeafMkDesc("x86-64", "sysv", null, true, null, 0n, null), 2n),
      null
    ]
  ];
}

/** Helper: run `xa-be-leaf-prefix-ok-ex-p` on instruction list xs with explicit caller-stack descriptor and bounds. */
export function xaBeLeafStcStkOk(xs: unknown, isa: unknown, bail: unknown, desc: unknown, flo: unknown, fhi: unknown, w64: unknown): unknown {
  return xaBeLeafPrefixOkExP(xaAirListToVec(xs), isa, bail, desc, flo, fhi, w64);
}

/** Wave 4A-3 Section 3.5 caller-stack MIR prefix exception positives & adversarial negatives (Test #10). */
export function xaBeLeafStcW4a3MirCases(): unknown {
  const dAll = [
    [16n, "tagged-61-signed", 8n, cons(sym("gpr"), 0n)],
    [24n, "tagged-60-unsigned", 8n, cons(sym("gpr"), 10n)],
    [32n, "raw-i32", 4n, cons(sym("gpr"), 8n)],
    [40n, "raw-u32", 4n, cons(sym("gpr"), 9n)],
    [48n, "raw-bool", 1n, cons(sym("gpr"), 7n)],
    [56n, "raw-f64", 8n, cons(sym("fpr"), 4n)]
  ];
  const dK2 = [[64n, "raw-f64", 8n, cons(sym("mem"), -104n)], [72n, "raw-f64", 8n, cons(sym("mem"), -112n)]];
  const dI32 = [[16n, "raw-i32", 4n, cons(sym("gpr"), 0n)]];
  const dA64 = [
    [16n, "raw-bool", 1n, cons(sym("gpr"), 8n)],
    [17n, "raw-bool", 1n, cons(sym("gpr"), 9n)],
    [20n, "raw-i32", 4n, cons(sym("gpr"), 10n)],
    [24n, "tagged-60-unsigned", 8n, cons(sym("gpr"), 11n)],
    [32n, "raw-f64", 8n, cons(sym("fpr"), 4n)],
    [40n, "raw-f64", 8n, cons(sym("mem"), -48n)]
  ];
  return [
    [
      "w4a3-x64-all-tags-t2-prefix-ok",
      xaBeLeafStcStkOk([
        [0n, ".L0"],
        [2n, 0n, 5n, 16n],
        [34n, 0n, 3n],
        [2n, 10n, 5n, 24n],
        [34n, 10n, 3n],
        [135n, 11n, 5n, 32n],
        [145n, 32n, 8n, 11n],
        [34n, 8n, 3n],
        [135n, 9n, 5n, 40n],
        [34n, 9n, 3n],
        [38n, 7n, 5n, 48n],
        [95n, 4n, 5n, 56n],
        [28n, 7n, 7n],
        [5n, "e", ".Lb"],
        [86n, 0n, 4n],
        [21n]
      ], "x86-64", ".Lb", dAll, -64n, 0n, null),
      true
    ],
    [
      "w4a3-x64-k2-n96-two-spilled-f64-r11-pairs-ok",
      xaBeLeafStcStkOk([
        [0n, ".L0"],
        [2n, 11n, 5n, 64n],
        [3n, 5n, -104n, 11n],
        [2n, 11n, 5n, 72n],
        [3n, 5n, -112n, 11n],
        [28n, 7n, 7n],
        [5n, "e", ".Lb"],
        [95n, 0n, 5n, -112n],
        [21n]
      ], "x86-64", ".Lb", dK2, -112n, -16n, null),
      true
    ],
    [
      "w4a3-a64-apple-packed-t2-prefix-ok",
      xaBeLeafStcStkOk([
        [sym("lbl"), ".L0"],
        [sym("ldr-b"), 8n, 29n, 16n],
        [sym("ldr-b"), 9n, 29n, 17n],
        [sym("ldrsw-x"), 10n, 29n, 20n],
        [sym("ldr-x"), 11n, 29n, 24n],
        [sym("ldr-d"), 4n, 29n, 32n],
        [sym("ldr-x"), 16n, 29n, 40n],
        [sym("stur-x"), 16n, 29n, -48n],
        [sym("cbz"), 0n, ".Lb"],
        [sym("fadd-d"), 0n, 0n, 4n],
        [sym("ret")]
      ], "aarch64", ".Lb", dA64, -64n, -16n, null),
      true
    ],
    [
      "w4a3-neg-x64-write-caller-stack-gpr",
      xaBeLeafStcStkOk([[0n, ".L0"], [3n, 5n, 16n, 0n], [21n]], "x86-64", null, dAll, -64n, 0n, null),
      null
    ],
    [
      "w4a3-neg-x64-write-caller-stack-xmm",
      xaBeLeafStcStkOk([[0n, ".L0"], [96n, 5n, 56n, 4n], [21n]], "x86-64", null, dAll, -64n, 0n, null),
      null
    ],
    [
      "w4a3-neg-a64-write-caller-stack",
      xaBeLeafStcStkOk([[sym("lbl"), ".L0"], [sym("str-x"), 0n, 29n, 24n], [sym("ret")]], "aarch64", null, dA64, -64n, -16n, null),
      null
    ],
    [
      "w4a3-neg-x64-load-retaddr-rbp8",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 0n, 5n, 8n], [21n]], "x86-64", null, dAll, -64n, 0n, null),
      null
    ],
    [
      "w4a3-neg-x64-load-saved-rbp0",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 0n, 5n, 0n], [21n]], "x86-64", null, dAll, -64n, 0n, null),
      null
    ],
    [
      "w4a3-neg-x64-load-undeclared-rbp80",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 0n, 5n, 80n], [21n]], "x86-64", null, dAll, -64n, 0n, null),
      null
    ],
    [
      "w4a3-neg-a64-load-saved-lr-x29-8",
      xaBeLeafStcStkOk([[sym("lbl"), ".L0"], [sym("ldr-x"), 0n, 29n, 8n], [sym("ret")]], "aarch64", null, dA64, -64n, -16n, null),
      null
    ],
    [
      "w4a3-neg-a64-unaligned-desc-4b",
      xaBeLeafStcStkOk([[sym("lbl"), ".L0"], [sym("ldrsw-x"), 10n, 29n, 18n], [sym("ret")]], "aarch64", null, [[18n, "raw-i32", 4n, cons(sym("gpr"), 10n)]], -64n, -16n, null),
      null
    ],
    [
      "w4a3-neg-x64-wrong-width-8b-on-u32",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 9n, 5n, 40n], [21n]], "x86-64", null, dAll, -64n, 0n, null),
      null
    ],
    [
      "w4a3-neg-x64-wrong-width-8b-on-bool",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 7n, 5n, 48n], [21n]], "x86-64", null, dAll, -64n, 0n, null),
      null
    ],
    [
      "w4a3-neg-x64-wrong-width-4b-on-i64",
      xaBeLeafStcStkOk([[0n, ".L0"], [135n, 0n, 5n, 16n], [21n]], "x86-64", null, dAll, -64n, 0n, null),
      null
    ],
    [
      "w4a3-neg-a64-wrong-width-ldrx-on-bool",
      xaBeLeafStcStkOk([[sym("lbl"), ".L0"], [sym("ldr-x"), 8n, 29n, 16n], [sym("ret")]], "aarch64", null, dA64, -64n, -16n, null),
      null
    ],
    [
      "w4a3-neg-x64-load-after-store",
      xaBeLeafStcStkOk([[0n, ".L0"], [3n, 7n, 0n, 6n], [2n, 0n, 5n, 16n], [21n]], "x86-64", ".Lb", dAll, -64n, 0n, null),
      null
    ],
    [
      "w4a3-neg-x64-load-after-fp",
      xaBeLeafStcStkOk([[0n, ".L0"], [86n, 0n, 1n], [2n, 0n, 5n, 16n], [21n]], "x86-64", null, dAll, -64n, 0n, null),
      null
    ],
    [
      "w4a3-neg-x64-load-after-branch-label",
      xaBeLeafStcStkOk([[0n, ".L0"], [28n, 7n, 7n], [5n, "e", ".L1"], [0n, ".L1"], [2n, 0n, 5n, 16n], [21n]], "x86-64", null, dAll, -64n, 0n, null),
      null
    ],
    [
      "w4a3-neg-a64-load-after-store",
      xaBeLeafStcStkOk([[sym("lbl"), ".L0"], [sym("str-x"), 0n, 1n, 0n], [sym("ldr-x"), 11n, 29n, 24n], [sym("ret")]], "aarch64", ".Lb", dA64, -64n, -16n, null),
      null
    ],
    [
      "w4a3-neg-i32-lone-mov-rm32",
      xaBeLeafStcStkOk([[0n, ".L0"], [135n, 0n, 5n, 16n], [34n, 0n, 3n], [21n]], "x86-64", null, dI32, -64n, 0n, null),
      null
    ],
    [
      "w4a3-neg-i32-movsx-wrong-src",
      xaBeLeafStcStkOk([[0n, ".L0"], [135n, 11n, 5n, 16n], [145n, 32n, 0n, 6n], [21n]], "x86-64", null, dI32, -64n, 0n, null),
      null
    ],
    [
      "w4a3-neg-i32-movsx-width-16",
      xaBeLeafStcStkOk([[0n, ".L0"], [135n, 11n, 5n, 16n], [145n, 16n, 0n, 11n], [21n]], "x86-64", null, dI32, -64n, 0n, null),
      null
    ],
    [
      "w4a3-neg-i32-separated-pair",
      xaBeLeafStcStkOk([[0n, ".L0"], [135n, 11n, 5n, 16n], [1n, 10n, 6n], [145n, 32n, 0n, 11n], [21n]], "x86-64", null, dI32, -64n, 0n, null),
      null
    ],
    [
      "w4a3-neg-i32-label-between-pair",
      xaBeLeafStcStkOk([[0n, ".L0"], [135n, 11n, 5n, 16n], [0n, ".Lm"], [145n, 32n, 0n, 11n], [21n]], "x86-64", null, dI32, -64n, 0n, null),
      null
    ],
    [
      "w4a3-neg-i32-indexed-120",
      xaBeLeafStcStkOk([[0n, ".L0"], [120n, 0n, 5n, 11n, 16n], [21n]], "x86-64", null, dI32, -64n, 0n, null),
      null
    ],
    [
      "w4a3-neg-i32-scratch-read-after-pair",
      xaBeLeafStcStkOk([[0n, ".L0"], [135n, 11n, 5n, 16n], [145n, 32n, 0n, 11n], [23n, 0n, 11n], [21n]], "x86-64", null, dI32, -64n, 0n, null),
      null
    ],
    [
      "w4a3-neg-f64-store-wrong-arg-slot",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 11n, 5n, 64n], [3n, 5n, -112n, 11n], [21n]], "x86-64", ".Lb", dK2, -112n, -16n, null),
      null
    ],
    [
      "w4a3-neg-f64-store-temp-slot",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 11n, 5n, 64n], [3n, 5n, -24n, 11n], [21n]], "x86-64", ".Lb", dK2, -112n, -16n, null),
      null
    ],
    [
      "w4a3-neg-f64-store-cs-slot-8",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 11n, 5n, 64n], [3n, 5n, -8n, 11n], [21n]], "x86-64", ".Lb", [[64n, "raw-f64", 8n, cons(sym("mem"), -8n)]], -112n, -16n, null),
      null
    ],
    [
      "w4a3-neg-f64-store-cs-slot-16",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 11n, 5n, 64n], [3n, 5n, -16n, 11n], [21n]], "x86-64", ".Lb", [[64n, "raw-f64", 8n, cons(sym("mem"), -16n)]], -112n, -16n, null),
      null
    ],
    [
      "w4a3-neg-f64-store-below-alloc-120",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 11n, 5n, 72n], [3n, 5n, -120n, 11n], [21n]], "x86-64", ".Lb", [[72n, "raw-f64", 8n, cons(sym("mem"), -120n)]], -112n, -16n, null),
      null
    ],
    [
      "w4a3-neg-f64-store-wrong-width-mr32",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 11n, 5n, 64n], [136n, 5n, -104n, 11n], [21n]], "x86-64", ".Lb", dK2, -112n, -16n, null),
      null
    ],
    [
      "w4a3-neg-f64-wrong-scratch-r10",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 10n, 5n, 64n], [3n, 5n, -104n, 10n], [21n]], "x86-64", ".Lb", dK2, -112n, -16n, null),
      null
    ],
    [
      "w4a3-neg-f64-separated-pair",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 11n, 5n, 64n], [1n, 10n, 7n], [3n, 5n, -104n, 11n], [21n]], "x86-64", ".Lb", dK2, -112n, -16n, null),
      null
    ],
    [
      "w4a3-neg-f64-jump-lands-on-store",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 11n, 5n, 64n], [0n, ".Ls"], [3n, 5n, -104n, 11n], [21n]], "x86-64", ".Lb", dK2, -112n, -16n, null),
      null
    ],
    [
      "w4a3-neg-f64-r11-read-after-store",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 11n, 5n, 64n], [3n, 5n, -104n, 11n], [1n, 0n, 11n], [21n]], "x86-64", ".Lb", dK2, -112n, -16n, null),
      null
    ],
    [
      "w4a3-neg-win64-xmm6-stack-load",
      xaBeLeafStcStkOk([[0n, ".L0"], [95n, 6n, 5n, 48n], [21n]], "x86-64", null, [[48n, "raw-f64", 8n, cons(sym("fpr"), 6n)]], -64n, 0n, true),
      null
    ]
  ];
}

/** Round-2 Wave 4A-3 adversarial MIR & descriptor regressions (Sol-H1, Opus-L1, Sol-M1, Opus-L2, Opus-L4). */
export function xaBeLeafStcW4a3R2Cases(): unknown {
  const dI320 = [[16n, "raw-i32", 4n, cons(sym("gpr"), 0n)]];
  const dI321 = [[16n, "raw-i32", 4n, cons(sym("gpr"), 1n)]];
  const dI640 = [[16n, "tagged-61-signed", 8n, cons(sym("gpr"), 0n)]];
  const dTwo = [
    [16n, "tagged-61-signed", 8n, cons(sym("gpr"), 0n)],
    [24n, "tagged-61-signed", 8n, cons(sym("gpr"), 10n)]
  ];
  const dF644 = [[48n, "raw-f64", 8n, cons(sym("fpr"), 4n)]];
  const dI32M = [[24n, "raw-i32", 4n, cons(sym("mem"), -16n)]];
  const daI64 = [[16n, "tagged-61-signed", 8n, cons(sym("gpr"), 8n)]];
  const daF64 = [[32n, "raw-f64", 8n, cons(sym("fpr"), 4n)]];
  const daF64m = [[16n, "raw-f64", 8n, cons(sym("mem"), -16n)]];
  const p7 = [
    cons(sym("a"), "i32"),
    cons(sym("b"), "i32"),
    cons(sym("c"), "i32"),
    cons(sym("d"), "i32"),
    cons(sym("e"), "i32"),
    cons(sym("f"), "i32"),
    cons(sym("g"), "i32")
  ];
  const s7 = ("(air-module m (func f7 ((a val) (b val) (c val) (d val) (e val) (f val) (g val)) -> (val)" + " (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val))" + "  (= (wa i64) (l.val.bits a)) (= (wg i64) (l.val.bits g)) (= (s i64) (l.add wa wg))" + "  (= (r val) (l.fix.word s)) (ret r))))");
  const u7 = xaBeLeafStUnify(
    s7,
    [
      cons("a", "i32"),
      cons("b", "i32"),
      cons("c", "i32"),
      cons("d", "i32"),
      cons("e", "i32"),
      cons("f", "i32"),
      cons("g", "i32")
    ],
    "i64"
  );
  const tdx = xaTgtLookup("x86-64-linux");
  const cls7 = xaFfiClassifyArgs(p7, tdx, 0n);
  const tags7 = ((u7 === null) ? null : xaBeLeafUbTagList(xaAirFnParams(nth(0n, u7)), nth(3n, u7)));
  const plan7 = ((u7 === null) ? null : [sym("leaf-c-abi"), cls7, tags7, tdx]);
  const c7 = (
    (u7 === null)
      ? null
      : xaBeX64LeafUCompilePlan(nth(0n, u7), "f7", "f7", xaBeX64LeafRaTgtSysv(), tdx, plan7)
  );
  const h7 = (pairp(c7) ? tail(c7) : null);
  const g7Home = (pairp(h7) ? nth(3n, head(h7)) : null);
  const g7Wrong = ((pairp(g7Home) && al_eq(head(g7Home), sym("gpr")) && (tail(g7Home) === 0n)) ? 10n : 0n);
  const p9 = [
    cons(sym("a"), "i32"),
    cons(sym("b"), "i32"),
    cons(sym("c"), "i32"),
    cons(sym("d"), "i32"),
    cons(sym("e"), "i32"),
    cons(sym("f"), "i32"),
    cons(sym("g"), "i32"),
    cons(sym("h"), "i32"),
    cons(sym("i"), "i32")
  ];
  const s9 = ("(air-module m (func f9 ((a val) (b val) (c val) (d val) (e val) (f val) (g val) (h val) (i val)) -> (val)" + " (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val) (h val) (i val))" + "  (= (wa i64) (l.val.bits a)) (= (wi i64) (l.val.bits i)) (= (s i64) (l.add wa wi))" + "  (= (r val) (l.fix.word s)) (ret r))))");
  const u9 = xaBeLeafStUnify(
    s9,
    [
      cons("a", "i32"),
      cons("b", "i32"),
      cons("c", "i32"),
      cons("d", "i32"),
      cons("e", "i32"),
      cons("f", "i32"),
      cons("g", "i32"),
      cons("h", "i32"),
      cons("i", "i32")
    ],
    "i64"
  );
  const tda = xaTgtLookup("aarch64-linux");
  const cls9 = xaBeA64ClassifyArgs(p9, tda, 0n);
  const tags9 = ((u9 === null) ? null : xaBeLeafUbTagList(xaAirFnParams(nth(0n, u9)), nth(3n, u9)));
  const plan9 = ((u9 === null) ? null : [sym("leaf-c-abi"), cls9, tags9, tda]);
  const c9 = (
    (u9 === null)
      ? null
      : xaBeA64LeafUCompilePlan(nth(0n, u9), "f9", "f9", xaBeA64LeafRaTgt(), plan9)
  );
  const h9 = (pairp(c9) ? tail(c9) : null);
  const i9Home = (pairp(h9) ? nth(3n, head(h9)) : null);
  const i9Wrong = ((pairp(i9Home) && al_eq(head(i9Home), sym("gpr"))) ? ((tail(i9Home) === 8n) ? 9n : 8n) : 9n);
  const daN0 = xaBeA64LeafMkDescEx(null, null, null, 0n, true);
  const paN0 = xaBeA64LeafPrologue(daN0);
  const mdaN0 = xaBeLeafMdDesc(
    xaAppendFast(
      paN0,
      [
        [sym("ldr-x"), 0n, 29n, 16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]
    ),
    "k",
    "aarch64",
    "aapcs64"
  );
  return [
    [
      "w4a3-r2-neg-reg-wildcard-rejected",
      xaBeLeafStcStkOk([[0n, ".L0"], [135n, 11n, 5n, 16n], [145n, 32n, 0n, 11n], [21n]], "x86-64", null, [[16n, "raw-i32", 4n, sym("reg")]], -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-x64-i32-wrong-dst-reg",
      xaBeLeafStcStkOk([[0n, ".L0"], [135n, 11n, 5n, 16n], [145n, 32n, 1n, 11n], [21n]], "x86-64", null, dI320, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-x64-f64-wrong-dst-xmm",
      xaBeLeafStcStkOk([[0n, ".L0"], [95n, 3n, 5n, 48n], [21n]], "x86-64", null, dF644, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-x64-i64-wrong-dst-reg",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 10n, 5n, 16n], [21n]], "x86-64", null, dI640, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-x64-missing-load",
      xaBeLeafStcStkOk([[0n, ".L0"], [4n, 0n, 0n], [21n]], "x86-64", null, dI320, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-x64-missing-one-of-two",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 0n, 5n, 16n], [21n]], "x86-64", null, dTwo, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-x64-duplicate-load",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 0n, 5n, 16n], [2n, 0n, 5n, 16n], [21n]], "x86-64", null, dI640, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-x64-disp-exceeds-i32",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 0n, 5n, 4294967312n], [21n]], "x86-64", null, [[4294967312n, "tagged-61-signed", 8n, cons(sym("gpr"), 0n)]], -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-x64-loop-to-entry-lbl0",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 0n, 5n, 16n], [7n, ".L0"]], "x86-64", null, dI640, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-x64-spilled-int-wrong-slot",
      xaBeLeafStcStkOk([
        [0n, ".L0"],
        [135n, 11n, 5n, 24n],
        [145n, 32n, 11n, 11n],
        [34n, 11n, 3n],
        [3n, 5n, -24n, 11n],
        [21n]
      ], "x86-64", null, dI32M, -32n, 0n, null),
      null
    ],
    [
      "w4a3-r2-pos-x64-spilled-int-exact-slot",
      xaBeLeafStcStkOk([
        [0n, ".L0"],
        [135n, 11n, 5n, 24n],
        [145n, 32n, 11n, 11n],
        [34n, 11n, 3n],
        [3n, 5n, -16n, 11n],
        [21n]
      ], "x86-64", null, dI32M, -32n, 0n, null),
      true
    ],
    [
      "w4a3-r2-neg-a64-wrong-dst-gpr",
      xaBeLeafStcStkOk([[sym("lbl"), ".L0"], [sym("ldr-x"), 9n, 29n, 16n], [sym("ret")]], "aarch64", null, daI64, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-a64-wrong-dst-fpr",
      xaBeLeafStcStkOk([[sym("lbl"), ".L0"], [sym("ldr-d"), 5n, 29n, 32n], [sym("ret")]], "aarch64", null, daF64, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-a64-missing-load",
      xaBeLeafStcStkOk([[sym("lbl"), ".L0"], [sym("movz"), 0n, 0n, 0n], [sym("ret")]], "aarch64", null, daI64, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-a64-duplicate-load",
      xaBeLeafStcStkOk([[sym("lbl"), ".L0"], [sym("ldr-x"), 8n, 29n, 16n], [sym("ldr-x"), 8n, 29n, 16n], [sym("ret")]], "aarch64", null, daI64, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-a64-overlapping-desc",
      xaBeLeafStcStkOk([[sym("lbl"), ".L0"], [sym("ldr-x"), 8n, 29n, 16n], [sym("ldrsw-x"), 9n, 29n, 20n], [sym("ret")]], "aarch64", null, [[16n, "tagged-61-signed", 8n, cons(sym("gpr"), 8n)], [20n, "raw-i32", 4n, cons(sym("gpr"), 9n)]], -16n, 0n, null),
      null
    ],
    ["w4a3-r2-prod-x64-home-exact-gpr", (pairp(g7Home) && al_eq(head(g7Home), sym("gpr"))), true],
    [
      "w4a3-r2-prod-x64-mut-wrong-reg-rejected",
      xaBeLeafStcStkOk([[0n, ".L0"], [135n, 11n, 5n, 16n], [145n, 32n, g7Wrong, 11n], [21n]], "x86-64", null, h7, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-prod-x64-mut-missing-rejected",
      xaBeLeafStcStkOk([[0n, ".L0"], [4n, 0n, 0n], [21n]], "x86-64", null, h7, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-prod-x64-mut-dup-rejected",
      xaBeLeafStcStkOk([
        [0n, ".L0"],
        [135n, 11n, 5n, 16n],
        [145n, 32n, tail(g7Home), 11n],
        [135n, 11n, 5n, 16n],
        [145n, 32n, tail(g7Home), 11n],
        [21n]
      ], "x86-64", null, h7, -16n, 0n, null),
      null
    ],
    ["w4a3-r2-prod-a64-home-exact-gpr", (pairp(i9Home) && al_eq(head(i9Home), sym("gpr"))), true],
    [
      "w4a3-r2-prod-a64-mut-wrong-reg-rejected",
      xaBeLeafStcStkOk([[sym("lbl"), ".L0"], [sym("ldrsw-x"), i9Wrong, 29n, 16n], [sym("ret")]], "aarch64", null, h9, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-x64-i32-scratch-rax-escapes-ret",
      xaBeLeafStcStkOk([[0n, ".L0"], [135n, 0n, 5n, 16n], [145n, 32n, 1n, 0n], [21n]], "x86-64", null, dI321, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-pos-x64-i32-scratch-rax-killed-before-ret",
      xaBeLeafStcStkOk([[0n, ".L0"], [135n, 0n, 5n, 16n], [145n, 32n, 1n, 0n], [4n, 0n, 7n], [21n]], "x86-64", null, dI321, -16n, 0n, null),
      true
    ],
    [
      "w4a3-r2-neg-x64-i32-scratch-rdx-escapes-ret",
      xaBeLeafStcStkOk([[0n, ".L0"], [135n, 2n, 5n, 16n], [145n, 32n, 1n, 2n], [21n]], "x86-64", null, dI321, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-a64-f64-x16-read-mov",
      xaBeLeafStcStkOk([
        [sym("lbl"), ".L0"],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("stur-x"), 16n, 29n, -16n],
        [sym("mov-rr"), 0n, 16n],
        [sym("ret")]
      ], "aarch64", null, daF64m, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-a64-f64-x16-read-cbz",
      xaBeLeafStcStkOk([
        [sym("lbl"), ".L0"],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("stur-x"), 16n, 29n, -16n],
        [sym("cbz"), 16n, ".Lb"],
        [sym("ret")]
      ], "aarch64", ".Lb", daF64m, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-a64-f64-x16-read-tbz",
      xaBeLeafStcStkOk([
        [sym("lbl"), ".L0"],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("stur-x"), 16n, 29n, -16n],
        [sym("tbz"), 16n, 0n, ".Lb"],
        [sym("ret")]
      ], "aarch64", ".Lb", daF64m, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-a64-f64-x16-read-after-branch",
      xaBeLeafStcStkOk([
        [sym("lbl"), ".L0"],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("stur-x"), 16n, 29n, -16n],
        [sym("b"), ".L1"],
        [sym("lbl"), ".L1"],
        [sym("add-r"), 0n, 0n, 16n],
        [sym("ret")]
      ], "aarch64", null, daF64m, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-pos-a64-f64-x16-killed-before-read",
      xaBeLeafStcStkOk([
        [sym("lbl"), ".L0"],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("stur-x"), 16n, 29n, -16n],
        [sym("movz"), 16n, 0n, 0n],
        [sym("mov-rr"), 0n, 16n],
        [sym("ret")]
      ], "aarch64", null, daF64m, -16n, 0n, null),
      true
    ],
    [
      "w4a3-r2-neg-x64-lock-xadd-rbp",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 0n, 5n, 16n], [72n, 5n, 16n, 0n], [21n]], "x86-64", null, dI640, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-x64-movdqu-store-rbp",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 0n, 5n, 16n], [151n, 5n, 16n, 0n], [21n]], "x86-64", null, dI640, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-x64-vsib-rbp",
      xaBeLeafStcStkOk([[0n, ".L0"], [2n, 0n, 5n, 16n], [210n, 0n, 5n, 1n, 0n, 16n], [21n]], "x86-64", null, dI640, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-x64-add-rbp",
      xaBeLeafStcStkOk([[0n, ".L0"], [11n, 5n, 8n], [2n, 0n, 5n, 16n], [21n]], "x86-64", null, dI640, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-x64-mov-rbp",
      xaBeLeafStcStkOk([[0n, ".L0"], [1n, 5n, 0n], [2n, 0n, 5n, 16n], [21n]], "x86-64", null, dI640, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-x64-sub-rsp",
      xaBeLeafStcStkOk([[0n, ".L0"], [12n, 4n, 16n], [2n, 0n, 5n, 16n], [21n]], "x86-64", null, dI640, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-a64-add-x29",
      xaBeLeafStcStkOk([[sym("lbl"), ".L0"], [sym("add-i"), 29n, 29n, 8n], [sym("ldr-x"), 8n, 29n, 16n], [sym("ret")]], "aarch64", null, daI64, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-a64-stp-pre-x29",
      xaBeLeafStcStkOk([[sym("lbl"), ".L0"], [sym("ldr-x"), 8n, 29n, 16n], [sym("stp-pre"), 0n, 1n, 29n, 2n], [sym("ret")]], "aarch64", null, daI64, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-a64-str-pre-x29",
      xaBeLeafStcStkOk([[sym("lbl"), ".L0"], [sym("ldr-x"), 8n, 29n, 16n], [sym("str-pre"), 0n, 29n, 16n], [sym("ret")]], "aarch64", null, daI64, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-neg-a64-sub-sp",
      xaBeLeafStcStkOk([[sym("lbl"), ".L0"], [sym("sub-i"), 31n, 31n, 16n], [sym("ldr-x"), 8n, 29n, 16n], [sym("ret")]], "aarch64", null, daI64, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r2-a64-n0-prologue-no-sub-sp0",
      paN0,
      [[sym("stp-pre"), 29n, 30n, 31n, -2n], [sym("mov-rr"), 29n, 31n]]
    ],
    [
      "w4a3-r2-a64-n0-md-desc-roundtrip",
      (
        (!(mdaN0 === null))
          ? (
            (xaBeLeafDescN(al_vec_ref(mdaN0, 0n)) === 0n)
              ? (
                al_truthy(xaBeLeafDescFramedP(al_vec_ref(mdaN0, 0n)))
                  ? al_bool((xaBeLeafMdNpro(al_vec_ref(mdaN0, 0n)) === 2n))
                  : null
              )
              : null
          )
          : null
      ),
      true
    ]
  ];
}

/** Round-3 Wave 4A-3 Sol-R2-H1 assembler regressions (misdirected/copy-misdirected/omitted/double-promoted non-f64 spills). */
export function xaBeLeafStcW4a3R3AsmCases(): unknown {
  const tdx = xaTgtLookup("x86-64-linux");
  const tda = xaTgtLookup("aarch64-linux");
  const p7u = [
    cons("a", "u64"),
    cons("b", "u64"),
    cons("c", "u64"),
    cons("d", "u64"),
    cons("e", "u64"),
    cons("f", "u64"),
    cons("g", "u64")
  ];
  const p8u = xaAppendFast(p7u, [cons("h", "u64")]);
  const t7u = [
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod"
  ];
  const t8u = cons("raw-u64-mod", t7u);
  const c7x = xaFfiClassifyArgs(p7u, tdx, 0n);
  const c8x = xaFfiClassifyArgs(p8u, tdx, 0n);
  const hx1 = [[16n, "raw-u64-mod", 8n, cons(sym("mem"), -24n)]];
  const hx2 = [[16n, "raw-u64-mod", 8n, cons(sym("mem"), -24n)], [24n, "raw-u64-mod", 8n, cons(sym("mem"), -32n)]];
  const p9u = xaAppendFast(p8u, [cons("i", "u64")]);
  const p10u = xaAppendFast(p9u, [cons("j", "u64")]);
  const t9u = cons("raw-u64-mod", t8u);
  const t10u = cons("raw-u64-mod", t9u);
  const c9a = xaBeA64ClassifyArgs(p9u, tda, 0n);
  const c10a = xaBeA64ClassifyArgs(p10u, tda, 0n);
  const xOk = xaBeX64LeafUAssemble(
    "f",
    p7u,
    [
      [
        [0n, ".Lleaf_f"],
        [3n, 5n, -16n, 7n],
        [2n, 11n, 5n, 16n],
        [3n, 5n, -24n, 11n],
        [2n, 0n, 5n, -16n],
        [2n, 11n, 5n, -24n],
        [23n, 0n, 11n],
        [21n]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    tdx,
    t7u,
    c7x
  );
  const xFwd = xaBeX64LeafUAssemble(
    "f",
    p7u,
    [
      [
        [0n, ".Lleaf_f"],
        [3n, 5n, -16n, 7n],
        [2n, 11n, 5n, 16n],
        [2n, 0n, 5n, -16n],
        [23n, 0n, 11n],
        [21n]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    tdx,
    t7u,
    c7x
  );
  const xMis = xaBeX64LeafUAssemble(
    "f",
    p7u,
    [
      [
        [0n, ".Lleaf_f"],
        [3n, 5n, -16n, 7n],
        [2n, 11n, 5n, 16n],
        [3n, 5n, -16n, 11n],
        [2n, 0n, 5n, -16n],
        [23n, 0n, 11n],
        [21n]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    tdx,
    t7u,
    c7x
  );
  const xCmis = xaBeX64LeafUAssemble(
    "f",
    p7u,
    [
      [
        [0n, ".Lleaf_f"],
        [3n, 5n, -16n, 7n],
        [2n, 11n, 5n, 16n],
        [1n, 10n, 11n],
        [3n, 5n, -16n, 10n],
        [2n, 0n, 5n, -16n],
        [23n, 0n, 11n],
        [21n]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    tdx,
    t7u,
    c7x
  );
  const xOmit = xaBeX64LeafUAssemble(
    "f",
    p7u,
    [
      [[0n, ".Lleaf_f"], [3n, 5n, -16n, 7n], [2n, 11n, 5n, 16n], [2n, 0n, 5n, -16n], [21n]],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    tdx,
    t7u,
    c7x
  );
  const xDbl = xaBeX64LeafUAssemble(
    "f",
    p8u,
    [
      [[0n, ".Lleaf_f"], [2n, 11n, 5n, 16n], [2n, 11n, 5n, 24n], [1n, 0n, 11n], [21n]],
      1n,
      null,
      24n,
      8n,
      hx2
    ],
    tdx,
    t8u,
    c8x
  );
  const aOk = xaBeA64LeafUAssemble(
    "f",
    p9u,
    [
      [
        [sym("lbl"), ".Lleaf_f"],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("stur-x"), 16n, 29n, -24n],
        [sym("ldur-x"), 0n, 29n, -16n],
        [sym("ldur-x"), 16n, 29n, -24n],
        [sym("add-r"), 0n, 0n, 16n],
        [sym("ret")]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    t9u,
    c9a
  );
  const aFwd = xaBeA64LeafUAssemble(
    "f",
    p9u,
    [
      [
        [sym("lbl"), ".Lleaf_f"],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("ldur-x"), 0n, 29n, -16n],
        [sym("add-r"), 0n, 0n, 16n],
        [sym("ret")]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    t9u,
    c9a
  );
  const aMis = xaBeA64LeafUAssemble(
    "f",
    p9u,
    [
      [
        [sym("lbl"), ".Lleaf_f"],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("stur-x"), 16n, 29n, -16n],
        [sym("ldur-x"), 0n, 29n, -16n],
        [sym("add-r"), 0n, 0n, 16n],
        [sym("ret")]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    t9u,
    c9a
  );
  const aCmis = xaBeA64LeafUAssemble(
    "f",
    p9u,
    [
      [
        [sym("lbl"), ".Lleaf_f"],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("mov-rr"), 9n, 16n],
        [sym("stur-x"), 9n, 29n, -16n],
        [sym("ldur-x"), 0n, 29n, -16n],
        [sym("add-r"), 0n, 0n, 16n],
        [sym("ret")]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    t9u,
    c9a
  );
  const aOmit = xaBeA64LeafUAssemble(
    "f",
    p9u,
    [
      [
        [sym("lbl"), ".Lleaf_f"],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("ldur-x"), 0n, 29n, -16n],
        [sym("ret")]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    t9u,
    c9a
  );
  const aDbl = xaBeA64LeafUAssemble(
    "f",
    p10u,
    [
      [
        [sym("lbl"), ".Lleaf_f"],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("ldr-x"), 16n, 29n, 24n],
        [sym("mov-rr"), 0n, 16n],
        [sym("ret")]
      ],
      1n,
      null,
      24n,
      8n,
      hx2
    ],
    t10u,
    c10a
  );
  return [
    [
      "w4a3-r3-pos-x64-asm-exact-spill",
      (al_bool((!(xOk === null))) && al_eq(al_vec_ref(xOk, 0n), sym("leaf-clone"))),
      true
    ],
    [
      "w4a3-r3-pos-x64-asm-genuine-forwarded-r11",
      (al_bool((!(xFwd === null))) && al_eq(al_vec_ref(xFwd, 0n), sym("leaf-clone"))),
      true
    ],
    ["w4a3-r3-neg-x64-asm-sol-r2-h1-misdirected-store", xMis, null],
    ["w4a3-r3-neg-x64-asm-copy-misdirected-store", xCmis, null],
    ["w4a3-r3-neg-x64-asm-omitted-dead-store", xOmit, null],
    ["w4a3-r3-neg-x64-asm-double-promoted-r11", xDbl, null],
    [
      "w4a3-r3-pos-a64-asm-exact-spill",
      (al_bool((!(aOk === null))) && al_eq(al_vec_ref(aOk, 0n), sym("leaf-clone"))),
      true
    ],
    [
      "w4a3-r3-pos-a64-asm-genuine-forwarded-x16",
      (al_bool((!(aFwd === null))) && al_eq(al_vec_ref(aFwd, 0n), sym("leaf-clone"))),
      true
    ],
    ["w4a3-r3-neg-a64-asm-sol-r2-h1-misdirected-store", aMis, null],
    ["w4a3-r3-neg-a64-asm-copy-misdirected-store", aCmis, null],
    ["w4a3-r3-neg-a64-asm-omitted-dead-store", aOmit, null],
    ["w4a3-r3-neg-a64-asm-double-promoted-x16", aDbl, null]
  ];
}

/**
 * Round-3 Wave 4A-3 Opus-R2-M1 & Sol/Opus-R2-L1 MIR verifier regressions (XP1..XP4, AP1..AP3, XN6G, AN1F, AE1..AE4,
 * duplicate GPR/FPR homes, and standalone implicit SP/LR writers push/pop/push-i/call/call-r/bl/blr).
 */
export function xaBeLeafStcW4a3R3MirCases(): unknown {
  const dxPm = [
    [16n, "tagged-61-signed", 8n, cons(sym("gpr"), 11n)],
    [24n, "tagged-61-signed", 8n, cons(sym("mem"), -16n)]
  ];
  const dxMp = [
    [16n, "tagged-61-signed", 8n, cons(sym("mem"), -16n)],
    [24n, "tagged-61-signed", 8n, cons(sym("gpr"), 11n)]
  ];
  const dxPp = [
    [16n, "tagged-61-signed", 8n, cons(sym("gpr"), 11n)],
    [24n, "tagged-61-signed", 8n, cons(sym("gpr"), 11n)]
  ];
  const dxPf = [[16n, "tagged-61-signed", 8n, cons(sym("gpr"), 11n)], [24n, "raw-f64", 8n, cons(sym("mem"), -16n)]];
  const dxPi = [[16n, "tagged-61-signed", 8n, cons(sym("gpr"), 11n)], [24n, "raw-i32", 4n, cons(sym("gpr"), 1n)]];
  const dxTm = [[16n, "tagged-61-signed", 8n, cons(sym("mem"), -16n)]];
  const dxIm = [[24n, "raw-i32", 4n, cons(sym("mem"), -16n)]];
  const dxI64 = [[16n, "tagged-61-signed", 8n, cons(sym("gpr"), 0n)]];
  const daPm = [
    [16n, "tagged-61-signed", 8n, cons(sym("gpr"), 16n)],
    [24n, "tagged-61-signed", 8n, cons(sym("mem"), -16n)]
  ];
  const daMp = [
    [16n, "tagged-61-signed", 8n, cons(sym("mem"), -16n)],
    [24n, "tagged-61-signed", 8n, cons(sym("gpr"), 16n)]
  ];
  const daPp = [
    [16n, "tagged-61-signed", 8n, cons(sym("gpr"), 16n)],
    [24n, "tagged-61-signed", 8n, cons(sym("gpr"), 16n)]
  ];
  const daPf = [[16n, "tagged-61-signed", 8n, cons(sym("gpr"), 16n)], [24n, "raw-f64", 8n, cons(sym("mem"), -16n)]];
  const daTm = [[16n, "tagged-61-signed", 8n, cons(sym("mem"), -16n)]];
  const daBm = [[16n, "raw-bool", 1n, cons(sym("mem"), -16n)]];
  const daI64 = [[16n, "tagged-61-signed", 8n, cons(sym("gpr"), 8n)]];
  return [
    [
      "w4a3-r3-neg-xp1-promoted-r11-clobbered-by-mem-pair",
      xaBeLeafStcStkOk([[0n, "f"], [2n, 11n, 5n, 16n], [2n, 11n, 5n, 24n], [3n, 5n, -16n, 11n], [1n, 0n, 11n], [21n]], "x86-64", null, dxPm, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-xp1b-promoted-r11-clobbered-no-postread",
      xaBeLeafStcStkOk([[0n, "f"], [2n, 11n, 5n, 16n], [2n, 11n, 5n, 24n], [3n, 5n, -16n, 11n], [21n]], "x86-64", null, dxPm, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-xp2-double-promoted-r11",
      xaBeLeafStcStkOk([[0n, "f"], [2n, 11n, 5n, 16n], [2n, 11n, 5n, 24n], [1n, 0n, 11n], [21n]], "x86-64", null, dxPp, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-xp3-promoted-r11-clobbered-by-f64-pair",
      xaBeLeafStcStkOk([[0n, "f"], [2n, 11n, 5n, 16n], [2n, 11n, 5n, 24n], [3n, 5n, -16n, 11n], [1n, 0n, 11n], [21n]], "x86-64", null, dxPf, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-xp4-promoted-r11-clobbered-by-i32-pair",
      xaBeLeafStcStkOk([[0n, "f"], [2n, 11n, 5n, 16n], [135n, 11n, 5n, 24n], [145n, 32n, 1n, 11n], [1n, 0n, 11n], [21n]], "x86-64", null, dxPi, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-ap1-promoted-x16-clobbered-by-mem-pair",
      xaBeLeafStcStkOk([
        [sym("lbl"), "f"],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("ldr-x"), 16n, 29n, 24n],
        [sym("stur-x"), 16n, 29n, -16n],
        [sym("mov-rr"), 0n, 16n],
        [sym("ret")]
      ], "aarch64", null, daPm, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-ap1b-promoted-x16-clobbered-no-postread",
      xaBeLeafStcStkOk([
        [sym("lbl"), "f"],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("ldr-x"), 16n, 29n, 24n],
        [sym("stur-x"), 16n, 29n, -16n],
        [sym("ret")]
      ], "aarch64", null, daPm, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-ap2-double-promoted-x16",
      xaBeLeafStcStkOk([
        [sym("lbl"), "f"],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("ldr-x"), 16n, 29n, 24n],
        [sym("mov-rr"), 0n, 16n],
        [sym("ret")]
      ], "aarch64", null, daPp, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-ap3-promoted-x16-clobbered-by-f64-pair",
      xaBeLeafStcStkOk([
        [sym("lbl"), "f"],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("ldr-x"), 16n, 29n, 24n],
        [sym("stur-x"), 16n, 29n, -16n],
        [sym("mov-rr"), 0n, 16n],
        [sym("ret")]
      ], "aarch64", null, daPf, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-xn6g-tag-mem-clobber-r11",
      xaBeLeafStcStkOk([[0n, "f"], [1n, 11n, 7n], [2n, 11n, 5n, 16n], [3n, 5n, -16n, 11n], [1n, 0n, 11n], [21n]], "x86-64", null, dxTm, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-an1f-tag-mem-clobber-x16",
      xaBeLeafStcStkOk([
        [sym("lbl"), "f"],
        [sym("mov-rr"), 16n, 0n],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("stur-x"), 16n, 29n, -16n],
        [sym("mov-rr"), 0n, 16n],
        [sym("ret")]
      ], "aarch64", null, daTm, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-ae1-a64-tag-mem-postread",
      xaBeLeafStcStkOk([
        [sym("lbl"), "f"],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("stur-x"), 16n, 29n, -16n],
        [sym("mov-rr"), 0n, 16n],
        [sym("ret")]
      ], "aarch64", null, daTm, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-ae2-x64-tag-mem-postread",
      xaBeLeafStcStkOk([[0n, "f"], [2n, 11n, 5n, 16n], [3n, 5n, -16n, 11n], [1n, 0n, 11n], [21n]], "x86-64", null, dxTm, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-ae3-x64-i32-mem-postread",
      xaBeLeafStcStkOk([[0n, "f"], [135n, 11n, 5n, 24n], [145n, 32n, 11n, 11n], [3n, 5n, -16n, 11n], [1n, 0n, 11n], [21n]], "x86-64", null, dxIm, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-ae4-a64-bool-mem-postread",
      xaBeLeafStcStkOk([
        [sym("lbl"), "f"],
        [sym("ldr-b"), 16n, 29n, 16n],
        [sym("stur-x"), 16n, 29n, -16n],
        [sym("add-r"), 0n, 0n, 16n],
        [sym("ret")]
      ], "aarch64", null, daBm, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-x64-dup-gpr-home",
      xaBeLeafStcStkOk([[0n, "f"], [2n, 0n, 5n, 16n], [2n, 0n, 5n, 24n], [21n]], "x86-64", null, [
        [16n, "tagged-61-signed", 8n, cons(sym("gpr"), 0n)],
        [24n, "tagged-61-signed", 8n, cons(sym("gpr"), 0n)]
      ], -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-x64-dup-fpr-home",
      xaBeLeafStcStkOk([[0n, "f"], [95n, 0n, 5n, 16n], [95n, 0n, 5n, 24n], [21n]], "x86-64", null, [[16n, "raw-f64", 8n, cons(sym("fpr"), 0n)], [24n, "raw-f64", 8n, cons(sym("fpr"), 0n)]], -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-a64-dup-gpr-home",
      xaBeLeafStcStkOk([[sym("lbl"), "f"], [sym("ldr-x"), 0n, 29n, 16n], [sym("ldr-x"), 0n, 29n, 24n], [sym("ret")]], "aarch64", null, [
        [16n, "tagged-61-signed", 8n, cons(sym("gpr"), 0n)],
        [24n, "tagged-61-signed", 8n, cons(sym("gpr"), 0n)]
      ], -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-a64-dup-fpr-home",
      xaBeLeafStcStkOk([[sym("lbl"), "f"], [sym("ldr-d"), 0n, 29n, 16n], [sym("ldr-d"), 0n, 29n, 24n], [sym("ret")]], "aarch64", null, [[16n, "raw-f64", 8n, cons(sym("fpr"), 0n)], [24n, "raw-f64", 8n, cons(sym("fpr"), 0n)]], -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-pos-x64-mem-pair-then-promoted-r11",
      xaBeLeafStcStkOk([[0n, "f"], [2n, 11n, 5n, 16n], [3n, 5n, -16n, 11n], [2n, 11n, 5n, 24n], [1n, 0n, 11n], [21n]], "x86-64", null, dxMp, -16n, 0n, null),
      true
    ],
    [
      "w4a3-r3-pos-a64-mem-pair-then-promoted-x16",
      xaBeLeafStcStkOk([
        [sym("lbl"), "f"],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("stur-x"), 16n, 29n, -16n],
        [sym("ldr-x"), 16n, 29n, 24n],
        [sym("mov-rr"), 0n, 16n],
        [sym("ret")]
      ], "aarch64", null, daMp, -16n, 0n, null),
      true
    ],
    [
      "w4a3-r3-neg-x64-implicit-push-rax",
      xaBeLeafStcStkOk([[0n, "f"], [2n, 0n, 5n, 16n], [18n, 0n], [21n]], "x86-64", null, dxI64, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-x64-implicit-push-pop-rcx",
      xaBeLeafStcStkOk([[0n, "f"], [2n, 0n, 5n, 16n], [18n, 1n], [19n, 1n], [21n]], "x86-64", null, dxI64, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-x64-implicit-pop-rcx",
      xaBeLeafStcStkOk([[0n, "f"], [2n, 0n, 5n, 16n], [19n, 1n], [21n]], "x86-64", null, dxI64, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-x64-implicit-push-imm",
      xaBeLeafStcStkOk([[0n, "f"], [2n, 0n, 5n, 16n], [20n, 7n], [21n]], "x86-64", null, dxI64, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-x64-implicit-call",
      xaBeLeafStcStkOk([[0n, "f"], [2n, 0n, 5n, 16n], [9n, "g"], [21n]], "x86-64", null, dxI64, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-x64-implicit-call-r",
      xaBeLeafStcStkOk([[0n, "f"], [2n, 0n, 5n, 16n], [59n, 0n], [21n]], "x86-64", null, dxI64, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-x64-implicit-win64-probe",
      xaBeLeafStcStkOk([[0n, "f"], [2n, 0n, 5n, 16n], [182n, 4096n], [21n]], "x86-64", null, dxI64, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-a64-implicit-bl",
      xaBeLeafStcStkOk([[sym("lbl"), "f"], [sym("ldr-x"), 8n, 29n, 16n], [sym("bl"), "g"], [sym("ret")]], "aarch64", null, daI64, -16n, 0n, null),
      null
    ],
    [
      "w4a3-r3-neg-a64-implicit-blr",
      xaBeLeafStcStkOk([[sym("lbl"), "f"], [sym("ldr-x"), 8n, 29n, 16n], [sym("blr"), 9n], [sym("ret")]], "aarch64", null, daI64, -16n, 0n, null),
      null
    ]
  ];
}

/**
 * Round-4 Wave 4A-3 Sol-R3-H1 / Opus-R3-L1 sound scratch-promotion assembler regressions: non-`mov` copies (`lea`,
 * `add #0`, `orr xzr`, `cmov`/`csel`, 32-bit `mov`), in-place identities (`lea r11,[r11]`, `add x16,x16,#0`),
 * GPR-to-FPR copies + `movsd`/`stur d`, private stores after scratch kill, and `rsp`/`sp` stores MUST all be rejected
 * through BOTH real `xa-be-x64-leaf-u-assemble` and `xa-be-a64-leaf-u-assemble` entry points, while genuine
 * Tier-2 forwarded positives (zero reachable private stores after promoted load) still promote cleanly.
 */
export function xaBeLeafStcW4a3R4AsmCases(): unknown {
  const tdx = xaTgtLookup("x86-64-linux");
  const tda = xaTgtLookup("aarch64-linux");
  const p7u = [
    cons("a", "u64"),
    cons("b", "u64"),
    cons("c", "u64"),
    cons("d", "u64"),
    cons("e", "u64"),
    cons("f", "u64"),
    cons("g", "u64")
  ];
  const t7u = [
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod"
  ];
  const c7x = xaFfiClassifyArgs(p7u, tdx, 0n);
  const hx1 = [[16n, "raw-u64-mod", 8n, cons(sym("mem"), -24n)]];
  const p9u = xaAppendFast(p7u, [cons("h", "u64"), cons("i", "u64")]);
  const t9u = cons("raw-u64-mod", cons("raw-u64-mod", t7u));
  const c9a = xaBeA64ClassifyArgs(p9u, tda, 0n);
  const xLea = xaBeX64LeafUAssemble(
    "f",
    p7u,
    [
      [
        [0n, ".Lleaf_f"],
        [3n, 5n, -16n, 7n],
        [2n, 11n, 5n, 16n],
        [14n, 10n, 11n, 0n],
        [3n, 5n, -16n, 10n],
        [2n, 0n, 5n, -16n],
        [23n, 0n, 11n],
        [21n]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    tdx,
    t7u,
    c7x
  );
  const xId = xaBeX64LeafUAssemble(
    "f",
    p7u,
    [
      [
        [0n, ".Lleaf_f"],
        [3n, 5n, -16n, 7n],
        [2n, 11n, 5n, 16n],
        [14n, 11n, 11n, 0n],
        [3n, 5n, -16n, 11n],
        [2n, 0n, 5n, -16n],
        [23n, 0n, 11n],
        [21n]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    tdx,
    t7u,
    c7x
  );
  const xFpr = xaBeX64LeafUAssemble(
    "f",
    p7u,
    [
      [
        [0n, ".Lleaf_f"],
        [3n, 5n, -16n, 7n],
        [2n, 11n, 5n, 16n],
        [79n, 0n, 11n],
        [96n, 5n, -16n, 0n],
        [2n, 0n, 5n, -16n],
        [23n, 0n, 11n],
        [21n]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    tdx,
    t7u,
    c7x
  );
  const xCmov = xaBeX64LeafUAssemble(
    "f",
    p7u,
    [
      [
        [0n, ".Lleaf_f"],
        [3n, 5n, -16n, 7n],
        [2n, 11n, 5n, 16n],
        [28n, 0n, 0n],
        [76n, "ne", 10n, 11n],
        [3n, 5n, -16n, 10n],
        [2n, 0n, 5n, -16n],
        [23n, 0n, 11n],
        [21n]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    tdx,
    t7u,
    c7x
  );
  const xM32 = xaBeX64LeafUAssemble(
    "f",
    p7u,
    [
      [
        [0n, ".Lleaf_f"],
        [3n, 5n, -16n, 7n],
        [2n, 11n, 5n, 16n],
        [56n, 10n, 11n],
        [3n, 5n, -16n, 10n],
        [2n, 0n, 5n, -16n],
        [23n, 0n, 11n],
        [21n]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    tdx,
    t7u,
    c7x
  );
  const xKill = xaBeX64LeafUAssemble(
    "f",
    p7u,
    [
      [
        [0n, ".Lleaf_f"],
        [3n, 5n, -16n, 7n],
        [2n, 11n, 5n, 16n],
        [2n, 0n, 5n, -16n],
        [23n, 0n, 11n],
        [4n, 11n, 0n],
        [3n, 5n, -16n, 0n],
        [21n]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    tdx,
    t7u,
    c7x
  );
  const xRsp = xaBeX64LeafUAssemble(
    "f",
    p7u,
    [
      [
        [0n, ".Lleaf_f"],
        [3n, 5n, -16n, 7n],
        [2n, 11n, 5n, 16n],
        [3n, 4n, 0n, 11n],
        [2n, 0n, 5n, -16n],
        [23n, 0n, 11n],
        [21n]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    tdx,
    t7u,
    c7x
  );
  const xT2Ok = xaBeX64LeafUAssemble(
    "f",
    p7u,
    [
      [
        [0n, ".Lleaf_f"],
        [3n, 5n, -16n, 7n],
        [2n, 11n, 5n, 16n],
        [2n, 0n, 5n, -16n],
        [28n, 0n, 0n],
        [5n, "e", ".Lleaf_bail_f"],
        [23n, 0n, 11n],
        [21n]
      ],
      2n,
      null,
      16n,
      8n,
      hx1
    ],
    tdx,
    t7u,
    c7x
  );
  const xT2Bad = xaBeX64LeafUAssemble(
    "f",
    p7u,
    [
      [
        [0n, ".Lleaf_f"],
        [3n, 5n, -16n, 7n],
        [2n, 11n, 5n, 16n],
        [2n, 0n, 5n, -16n],
        [28n, 0n, 0n],
        [5n, "e", ".Lleaf_bail_f"],
        [79n, 0n, 11n],
        [96n, 5n, -16n, 0n],
        [23n, 0n, 11n],
        [21n]
      ],
      2n,
      null,
      16n,
      8n,
      hx1
    ],
    tdx,
    t7u,
    c7x
  );
  const aAdd0 = xaBeA64LeafUAssemble(
    "f",
    p9u,
    [
      [
        [sym("lbl"), ".Lleaf_f"],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("add-i"), 9n, 16n, 0n],
        [sym("stur-x"), 9n, 29n, -16n],
        [sym("ldur-x"), 0n, 29n, -16n],
        [sym("add-r"), 0n, 0n, 16n],
        [sym("ret")]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    t9u,
    c9a
  );
  const aId = xaBeA64LeafUAssemble(
    "f",
    p9u,
    [
      [
        [sym("lbl"), ".Lleaf_f"],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("add-i"), 16n, 16n, 0n],
        [sym("stur-x"), 16n, 29n, -16n],
        [sym("ldur-x"), 0n, 29n, -16n],
        [sym("add-r"), 0n, 0n, 16n],
        [sym("ret")]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    t9u,
    c9a
  );
  const aFpr = xaBeA64LeafUAssemble(
    "f",
    p9u,
    [
      [
        [sym("lbl"), ".Lleaf_f"],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("fmov-dx"), 0n, 16n],
        [sym("stur-d"), 0n, 29n, -16n],
        [sym("ldur-x"), 0n, 29n, -16n],
        [sym("add-r"), 0n, 0n, 16n],
        [sym("ret")]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    t9u,
    c9a
  );
  const aOrr = xaBeA64LeafUAssemble(
    "f",
    p9u,
    [
      [
        [sym("lbl"), ".Lleaf_f"],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("orr-r"), 9n, 31n, 16n],
        [sym("stur-x"), 9n, 29n, -16n],
        [sym("ldur-x"), 0n, 29n, -16n],
        [sym("add-r"), 0n, 0n, 16n],
        [sym("ret")]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    t9u,
    c9a
  );
  const aCsel = xaBeA64LeafUAssemble(
    "f",
    p9u,
    [
      [
        [sym("lbl"), ".Lleaf_f"],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("cmp-i"), 0n, 0n],
        [sym("csel"), 9n, 16n, 16n, "eq"],
        [sym("stur-x"), 9n, 29n, -16n],
        [sym("ldur-x"), 0n, 29n, -16n],
        [sym("add-r"), 0n, 0n, 16n],
        [sym("ret")]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    t9u,
    c9a
  );
  const aKill = xaBeA64LeafUAssemble(
    "f",
    p9u,
    [
      [
        [sym("lbl"), ".Lleaf_f"],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("ldur-x"), 0n, 29n, -16n],
        [sym("add-r"), 0n, 0n, 16n],
        [sym("movz"), 16n, 0n, 0n],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("ret")]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    t9u,
    c9a
  );
  const aSp = xaBeA64LeafUAssemble(
    "f",
    p9u,
    [
      [
        [sym("lbl"), ".Lleaf_f"],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("str-x"), 16n, 31n, 0n],
        [sym("ldur-x"), 0n, 29n, -16n],
        [sym("add-r"), 0n, 0n, 16n],
        [sym("ret")]
      ],
      1n,
      null,
      16n,
      8n,
      hx1
    ],
    t9u,
    c9a
  );
  const aT2Ok = xaBeA64LeafUAssemble(
    "f",
    p9u,
    [
      [
        [sym("lbl"), ".Lleaf_f"],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("ldur-x"), 0n, 29n, -16n],
        [sym("cbz"), 0n, ".Lleaf_bail_f"],
        [sym("add-r"), 0n, 0n, 16n],
        [sym("ret")]
      ],
      2n,
      null,
      16n,
      8n,
      hx1
    ],
    t9u,
    c9a
  );
  const aT2Bad = xaBeA64LeafUAssemble(
    "f",
    p9u,
    [
      [
        [sym("lbl"), ".Lleaf_f"],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("ldr-x"), 16n, 29n, 16n],
        [sym("ldur-x"), 0n, 29n, -16n],
        [sym("cbz"), 0n, ".Lleaf_bail_f"],
        [sym("fmov-dx"), 0n, 16n],
        [sym("stur-d"), 0n, 29n, -16n],
        [sym("add-r"), 0n, 0n, 16n],
        [sym("ret")]
      ],
      2n,
      null,
      16n,
      8n,
      hx1
    ],
    t9u,
    c9a
  );
  return [
    ["w4a3-r4-neg-x64-asm-lea-copy-priv-store", xLea, null],
    ["w4a3-r4-neg-x64-asm-inplace-lea-id-priv-store", xId, null],
    ["w4a3-r4-neg-x64-asm-gpr-fpr-movsd-priv-store", xFpr, null],
    ["w4a3-r4-neg-x64-asm-cmov-copy-priv-store", xCmov, null],
    ["w4a3-r4-neg-x64-asm-mov32-copy-priv-store", xM32, null],
    ["w4a3-r4-neg-x64-asm-kill-then-priv-store", xKill, null],
    ["w4a3-r4-neg-x64-asm-rsp-priv-store", xRsp, null],
    [
      "w4a3-r4-pos-x64-asm-t2-genuine-forwarded-r11",
      (al_bool((!(xT2Ok === null))) && al_eq(al_vec_ref(xT2Ok, 0n), sym("leaf-clone"))),
      true
    ],
    ["w4a3-r4-neg-x64-asm-t2-priv-store-after-bail", xT2Bad, null],
    ["w4a3-r4-neg-a64-asm-add0-copy-priv-store", aAdd0, null],
    ["w4a3-r4-neg-a64-asm-inplace-add0-id-priv-store", aId, null],
    ["w4a3-r4-neg-a64-asm-gpr-fpr-sturd-priv-store", aFpr, null],
    ["w4a3-r4-neg-a64-asm-orr-xzr-copy-priv-store", aOrr, null],
    ["w4a3-r4-neg-a64-asm-csel-copy-priv-store", aCsel, null],
    ["w4a3-r4-neg-a64-asm-kill-then-priv-store", aKill, null],
    ["w4a3-r4-neg-a64-asm-sp-priv-store", aSp, null],
    [
      "w4a3-r4-pos-a64-asm-t2-genuine-forwarded-x16",
      (al_bool((!(aT2Ok === null))) && al_eq(al_vec_ref(aT2Ok, 0n), sym("leaf-clone"))),
      true
    ],
    ["w4a3-r4-neg-a64-asm-t2-priv-store-after-bail", aT2Bad, null]
  ];
}

/**
 * Wave 4C Part A/B unit regressions: loop-header constant offset `(l.le (l.add X k) B)` (wrap/zero-trip/non-8-aligned
 * negatives), R10m jump-chain merge & chronological effect accounting, R1b constant-BigInt comparison collapse,
 * ordered W2 division witnesses + `cmov`/`csel` zwalk + AArch64 `ccmp-i` chain + verified non-trapping div in PRE.
 */
export function xaBeLeafStcW4cAirCases(): unknown {
  const offOk = xaBeLeafStAn(
    "(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i 1))) (jump hd z)) (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (w1 i64) (l.add w (i 32))) (= (c b1) (l.le w1 (i 2048))) (br c body done)) (block body () (= (w2 i64) (l.add w (i 32))) (= (x2 val) (l.fix.word w2)) (jump hd x2)) (block done () (ret x))))",
    [cons("n", "tagged-61-signed")]
  );
  const offN8 = xaBeLeafStAn(
    "(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i 0))) (jump hd z)) (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (w1 i64) (l.add w (i 4))) (= (c b1) (l.lt w1 (i 8))) (br c body done)) (block body () (= (w2 i64) (l.add w (i 8))) (= (x2 val) (l.fix.word w2)) (jump hd x2)) (block done () (ret x))))",
    [cons("n", "tagged-61-signed")]
  );
  const offWrap = xaBeLeafStAn(
    "(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (jump hd (i 9223372036854775800))) (block hd ((x i64)) (= (w1 i64) (l.add x (i 32))) (= (c b1) (l.lt w1 (i 100))) (br c body done)) (block body () (= (x2 i64) (l.add x (i 8))) (jump hd x2)) (block done () (ret n))))",
    [cons("n", "tagged-61-signed")]
  );
  const r1bSrc = ("(air-module m (data bi_lo bigint -9223372036854775808) (data bi_hi bigint 9223372036854775807)" + " (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + "  (block entry ((x val)) (= (k val) (h.const (data bi_lo))) (= (wx i64) (l.val.bits x)) (= (wk i64) (l.val.bits k))" + "   (= (o i64) (l.or wx wk)) (= (t1 i64) (l.and o (i 7))) (= (c b1) (l.eq t1 (i 0))) (br c f1 c1))" + "  (block f1 () (= (cf b1) (l.ge wx wk)) (br cf ok bad))" + "  (block c1 () (attrs cold) (= (rv val) (call.rt (sym rt_b_ge) x k)) (= (rw i64) (l.val.bits rv)) (= (rc b1) (l.ne rw (i 7))) (br rc ok bad))" + "  (block ok () (= (k2 val) (h.const (data bi_hi))) (= (wk2 i64) (l.val.bits k2)) (= (o2 i64) (l.or wx wk2))" + "   (= (t2 i64) (l.and o2 (i 7))) (= (c2 b1) (l.eq t2 (i 0))) (br c2 f2 c2b))" + "  (block f2 () (= (cf2 b1) (l.gt wx wk2)) (br cf2 bad retok))" + "  (block c2b () (attrs cold) (= (rv2 val) (call.rt (sym rt_b_gt) x k2)) (= (rw2 i64) (l.val.bits rv2)) (= (rc2 b1) (l.ne rw2 (i 7))) (br rc2 bad retok))" + "  (block retok () (ret x))" + "  (block bad () (= (m val) (h.const (i -1))) (ret m))))");
  const r1bMod = tail(xaAirParseStr(r1bSrc));
  const r1bFn = head(xaAirModFuncs(r1bMod));
  const r1bMd = xaBeLeafModDataPack(xaAirModData(r1bMod));
  const r1bOk = xaBeLeafUnifyData(r1bFn, [cons("x", "i64")], "i64", r1bMd);
  const r1bNomd = xaBeLeafUnifyData(r1bFn, [cons("x", "i64")], "i64", null);
  const r1bInrng = xaBeLeafModDataPack([["bi_fx", "bigint", 42n]]);
  const mCold = xaBeLeafRwOfFn(
    xaBeLeafStFn(
      "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump c)) (block c () (attrs cold) (ret x))))",
      ""
    ),
    [cons("x", "i64")],
    "i64"
  );
  const mConv = mapPut(xaBeLeafRwOfFn(
    xaBeLeafStFn(
      "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump b)) (block b () (ret x))))",
      ""
    ),
    [cons("x", "i64")],
    "i64"
  ), "conv", mapPut(new Map(), "b", true));
  return [
    ["w4c-iv-hdr-off-body", xaBeLeafStAv(offOk, "body", "x"), [8n, 2016n, true]],
    ["w4c-iv-hdr-off-hdr", xaBeLeafStAv(offOk, "hd", "x"), [8n, 2048n, true]],
    ["w4c-iv-hdr-off-non8-not-zerotrip", xaBeLeafIvReachedP(offN8, xaBeLeafIvBidx(offN8, "body")), true],
    [
      "w4c-iv-hdr-off-wrap-unmatched",
      [
        xaBeLeafIvLo(xaBeLeafIvBase(offWrap, "x")),
        xaBeLeafIvReachedP(offWrap, xaBeLeafIvBidx(offWrap, "body"))
      ],
      [xaBeLeafIvSmin(), true]
    ],
    [
      "w4c-r1b-bigint-bounds-unifies",
      (pairp(r1bOk) && al_bool((xaBeLeafStNbail(nth(1n, r1bOk)) === 0n))),
      true
    ],
    ["w4c-r1b-no-data-declines", r1bNomd, null],
    ["w4c-r1b-inrange-bigint-excluded", al_bool(xaBeLeafMdBigs(r1bInrng).has("bi_fx")), null],
    ["w4c-r10m-refuses-cold-target", xaBeLeafRwR10m(mCold, "entry"), sym("fail")],
    ["w4c-r10m-refuses-post-r6-conv", xaBeLeafRwR10m(mConv, "entry"), sym("fail")],
    [
      "w4c-eff-replay-rejects-double-merge",
      xaBeLeafUbEffectsOkP(
        xaBeLeafStFn(
          "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump b)) (block b () (ret x))))",
          ""
        ),
        xaBeLeafStFn("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (ret x))))", ""),
        [[sym("r10m"), "entry", "b"], [sym("r10m"), "entry", "b"]]
      ),
      null
    ]
  ];
}

/**
 * Wave 4C MIR regressions: ordered W2 witnesses on x86-64 & AArch64, `same-val-p` copy aliases, AArch64 `ccmp-i`
 * chains, `cmov`/`csel` zwalk, and verified non-trapping division in PRE (`div-pre-ok-p = t` vs `nil`).
 */
export function xaBeLeafStcW4cMirCases(): unknown {
  const xLe = [
    [0n, ".L0"],
    [28n, 6n, 6n],
    [5n, "le", ".Lb"],
    [1n, 1n, 6n],
    [36n, 1n, 3n],
    [1n, 11n, 1n],
    [163n, 2n, 2n],
    [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
    [21n]
  ];
  const xAlias = [
    [0n, ".L0"],
    [1n, 1n, 2n],
    [28n, 2n, 2n],
    [5n, "le", ".Lb"],
    [4n, 2n, 0n],
    [1n, 8n, 1n],
    [36n, 8n, 3n],
    [1n, 11n, 8n],
    [163n, 2n, 2n],
    [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 8n)]],
    [21n]
  ];
  const xAliasBad = [
    [0n, ".L0"],
    [1n, 1n, 2n],
    [28n, 2n, 2n],
    [4n, 1n, 0n],
    [5n, "le", ".Lb"],
    [1n, 8n, 1n],
    [36n, 8n, 3n],
    [1n, 11n, 8n],
    [163n, 2n, 2n],
    [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 8n)]],
    [21n]
  ];
  const xCmov = [
    [0n, ".L0"],
    [4n, 1n, 800n],
    [28n, 6n, 6n],
    [76n, "g", 1n, 6n],
    [28n, 1n, 1n],
    [5n, "e", ".Lb"],
    [36n, 1n, 3n],
    [1n, 11n, 1n],
    [163n, 2n, 2n],
    [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
    [21n]
  ];
  const xCmovBad = [
    [0n, ".L0"],
    [4n, 1n, 801n],
    [28n, 6n, 6n],
    [76n, "g", 1n, 6n],
    [28n, 1n, 1n],
    [5n, "e", ".Lb"],
    [36n, 1n, 3n],
    [1n, 11n, 1n],
    [163n, 2n, 2n],
    [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
    [21n]
  ];
  const aCcmp = [
    [sym("lbl"), ".L0"],
    [sym("cmp-i"), 0n, 0n],
    [sym("ccmp-i"), 1n, 0n, 4n, "gt"],
    [sym("bcond"), "le", ".Lb"],
    [sym("sbfm"), 2n, 1n, 3n, 63n],
    [sym("sdiv"), 3n, 0n, 2n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 2n)]],
    [sym("ret")]
  ];
  const aCcmpFirst = [
    [sym("lbl"), ".L0"],
    [sym("cmp-i"), 0n, 0n],
    [sym("ccmp-i"), 1n, 0n, 4n, "gt"],
    [sym("bcond"), "le", ".Lb"],
    [sym("sbfm"), 2n, 0n, 3n, 63n],
    [sym("sdiv"), 3n, 1n, 2n, [sym("xa-div"), "q", cons(sym("gpr"), 1n), cons(sym("gpr"), 2n)]],
    [sym("ret")]
  ];
  const aCcmpPosCtrl = [
    [sym("lbl"), ".L0"],
    [sym("cmp-i"), 0n, 0n],
    [sym("ccmp-i"), 1n, 0n, 4n, "gt"],
    [sym("bcond"), "le", ".Lb"],
    [sym("sdiv"), 3n, 1n, 0n, [sym("xa-div"), "q", cons(sym("gpr"), 1n), cons(sym("gpr"), 0n)]],
    [sym("ret")]
  ];
  const aCcmpBad = [
    [sym("lbl"), ".L0"],
    [sym("cmp-i"), 0n, 0n],
    [sym("ccmp-i"), 1n, 0n, 0n, "gt"],
    [sym("bcond"), "le", ".Lb"],
    [sym("sbfm"), 2n, 1n, 3n, 63n],
    [sym("sdiv"), 3n, 0n, 2n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 2n)]],
    [sym("ret")]
  ];
  const aCcmpMi = [
    [sym("lbl"), ".L0"],
    [sym("cmp-i"), 0n, 0n],
    [sym("ccmp-i"), 1n, 0n, 8n, "gt"],
    [sym("bcond"), "mi", ".Lt"],
    [sym("b"), ".Lb"],
    [sym("lbl"), ".Lt"],
    [sym("sdiv"), 3n, 1n, 0n, [sym("xa-div"), "q", cons(sym("gpr"), 1n), cons(sym("gpr"), 0n)]],
    [sym("ret")]
  ];
  const aCcmpMiAsr = [
    [sym("lbl"), ".L0"],
    [sym("cmp-i"), 0n, 0n],
    [sym("ccmp-i"), 1n, 0n, 8n, "gt"],
    [sym("bcond"), "mi", ".Lt"],
    [sym("b"), ".Lb"],
    [sym("lbl"), ".Lt"],
    [sym("sbfm"), 2n, 0n, 3n, 63n],
    [sym("sdiv"), 3n, 1n, 2n, [sym("xa-div"), "q", cons(sym("gpr"), 1n), cons(sym("gpr"), 2n)]],
    [sym("ret")]
  ];
  const aCcmpPl = [
    [sym("lbl"), ".L0"],
    [sym("cmp-i"), 0n, 0n],
    [sym("ccmp-i"), 1n, 0n, 0n, "gt"],
    [sym("bcond"), "pl", ".Lt"],
    [sym("b"), ".Lb"],
    [sym("lbl"), ".Lt"],
    [sym("sdiv"), 3n, 1n, 0n, [sym("xa-div"), "q", cons(sym("gpr"), 1n), cons(sym("gpr"), 0n)]],
    [sym("ret")]
  ];
  const aCcmpE = [
    [sym("lbl"), ".L0"],
    [sym("cmp-i"), 0n, 0n],
    [sym("ccmp-i"), 1n, 0n, 4n, "gt"],
    [sym("bcond"), "e", ".Lt"],
    [sym("b"), ".Lb"],
    [sym("lbl"), ".Lt"],
    [sym("sdiv"), 3n, 1n, 0n, [sym("xa-div"), "q", cons(sym("gpr"), 1n), cons(sym("gpr"), 0n)]],
    [sym("ret")]
  ];
  const aCcmpVs = [
    [sym("lbl"), ".L0"],
    [sym("cmp-i"), 0n, 0n],
    [sym("ccmp-i"), 1n, 0n, 1n, "gt"],
    [sym("bcond"), "vs", ".Lt"],
    [sym("b"), ".Lb"],
    [sym("lbl"), ".Lt"],
    [sym("sdiv"), 3n, 1n, 0n, [sym("xa-div"), "q", cons(sym("gpr"), 1n), cons(sym("gpr"), 0n)]],
    [sym("ret")]
  ];
  const aCcmpAl = [
    [sym("lbl"), ".L0"],
    [sym("cmp-i"), 0n, 0n],
    [sym("ccmp-i"), 1n, 0n, 0n, "gt"],
    [sym("bcond"), "al", ".Lt"],
    [sym("b"), ".Lb"],
    [sym("lbl"), ".Lt"],
    [sym("sdiv"), 3n, 1n, 0n, [sym("xa-div"), "q", cons(sym("gpr"), 1n), cons(sym("gpr"), 0n)]],
    [sym("ret")]
  ];
  const aAlias = [
    [sym("lbl"), ".L0"],
    [sym("mov-rr"), 19n, 0n],
    [sym("cmp-i"), 0n, 0n],
    [sym("bcond"), "le", ".Lb"],
    [sym("movz"), 0n, 5n, 0n],
    [sym("sbfm"), 2n, 19n, 3n, 63n],
    [sym("sdiv"), 3n, 1n, 2n, [sym("xa-div"), "q", cons(sym("gpr"), 1n), cons(sym("gpr"), 2n)]],
    [sym("ret")]
  ];
  const aCsel = [
    [sym("lbl"), ".L0"],
    [sym("movz"), 2n, 800n, 0n],
    [sym("cmp-i"), 1n, 0n],
    [sym("csel"), 3n, 2n, 1n, "gt"],
    [sym("cbz"), 3n, ".Lb"],
    [sym("sbfm"), 4n, 3n, 3n, 63n],
    [sym("sdiv"), 0n, 0n, 4n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 4n)]],
    [sym("ret")]
  ];
  const aCselBad = [
    [sym("lbl"), ".L0"],
    [sym("movz"), 2n, 801n, 0n],
    [sym("cmp-i"), 1n, 0n],
    [sym("csel"), 3n, 2n, 1n, "gt"],
    [sym("cbz"), 3n, ".Lb"],
    [sym("sbfm"), 4n, 3n, 3n, 63n],
    [sym("sdiv"), 0n, 0n, 4n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 4n)]],
    [sym("ret")]
  ];
  return [
    [
      "w4c-x64-w2-test-jle-accepted",
      xaBeX64LeafDivOkP(xLe, [cons("q", cons(sym("w2"), true))], [6n]),
      true
    ],
    [
      "w4c-x64-w2-cmp-neg1-jle-rejected",
      xaBeX64LeafDivOkP(
        [
          [0n, ".L0"],
          [10n, 6n, -1n],
          [5n, "le", ".Lb"],
          [1n, 11n, 6n],
          [163n, 2n, 2n],
          [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 6n)]],
          [21n]
        ],
        [["q", sym("w2")]],
        [6n]
      ),
      null
    ],
    [
      "w4c-x64-w2-cmp-0-jl-rejected",
      xaBeX64LeafDivOkP(
        [
          [0n, ".L0"],
          [10n, 6n, 0n],
          [5n, "l", ".Lb"],
          [1n, 11n, 6n],
          [163n, 2n, 2n],
          [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 6n)]],
          [21n]
        ],
        [["q", sym("w2")]],
        [6n]
      ),
      null
    ],
    [
      "w4c-x64-w2-sar-jle-rejected",
      xaBeX64LeafDivOkP(
        [
          [0n, ".L0"],
          [36n, 6n, 3n],
          [5n, "le", ".Lb"],
          [1n, 11n, 6n],
          [163n, 2n, 2n],
          [65n, 11n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 6n)]],
          [21n]
        ],
        [["q", sym("w2")]],
        [6n]
      ),
      null
    ],
    [
      "w4c-x64-w2-copy-alias-accepted",
      xaBeX64LeafDivOkP(xAlias, [cons("q", cons(sym("w2"), true))], [2n]),
      true
    ],
    [
      "w4c-x64-w2-copy-alias-clobbered-rejected",
      xaBeX64LeafDivOkP(xAliasBad, [cons("q", cons(sym("w2"), true))], [2n]),
      null
    ],
    [
      "w4c-x64-zwalk-cmov-accepted",
      xaBeX64LeafDivOkP(xCmov, [cons("q", cons(sym("w2"), true))], [6n]),
      true
    ],
    [
      "w4c-x64-zwalk-cmov-nonz-rejected",
      xaBeX64LeafDivOkP(xCmovBad, [cons("q", cons(sym("w2"), true))], [6n]),
      null
    ],
    [
      "w4c-a64-w2-ccmp-second-accepted",
      xaBeA64LeafDivOkP(aCcmp, [cons("q", cons(sym("w2"), true))], [0n, 1n]),
      true
    ],
    [
      "w4c-a64-w2-ccmp-first-accepted",
      xaBeA64LeafDivOkP(aCcmpFirst, [cons("q", cons(sym("w2"), true))], [0n, 1n]),
      true
    ],
    [
      "w4c-a64-w2-ccmp-gt-ble-pos-control",
      xaBeA64LeafDivOkP(aCcmpPosCtrl, [["q", sym("w2")]], [0n, 1n]),
      true
    ],
    [
      "w4c-a64-w2-ccmp-wrong-nzcv-rejected",
      xaBeA64LeafDivOkP(aCcmpBad, [cons("q", cons(sym("w2"), true))], [0n, 1n]),
      null
    ],
    [
      "w4c-a64-w2-ccmp-unknown-mi-rejected",
      xaBeA64LeafDivOkP(aCcmpMi, [["q", sym("w2")]], [0n, 1n]),
      null
    ],
    [
      "w4c-a64-w2-ccmp-unknown-mi-asr-rejected",
      xaBeA64LeafDivOkP(aCcmpMiAsr, [cons("q", cons(sym("w2"), true))], [0n, 1n]),
      null
    ],
    [
      "w4c-a64-w2-ccmp-unknown-pl-rejected",
      xaBeA64LeafDivOkP(aCcmpPl, [["q", sym("w2")]], [0n, 1n]),
      null
    ],
    ["w4c-a64-w2-ccmp-alias-e-rejected", xaBeA64LeafDivOkP(aCcmpE, [["q", sym("w2")]], [0n, 1n]), null],
    [
      "w4c-a64-w2-ccmp-unknown-vs-rejected",
      xaBeA64LeafDivOkP(aCcmpVs, [["q", sym("w2")]], [0n, 1n]),
      null
    ],
    [
      "w4c-a64-w2-ccmp-unknown-al-rejected",
      xaBeA64LeafDivOkP(aCcmpAl, [["q", sym("w2")]], [0n, 1n]),
      null
    ],
    [
      "w4c-a64-reg31-same-val-rejected",
      xaBeA64LeafSameValP(xaAirListToVec([[sym("lbl"), ".L0"], [sym("mov-rr"), 0n, 31n]]), 1n, 31n, 31n),
      null
    ],
    ["w4c-a64-reg31-cmp-reg-rejected", xaBeA64LeafCmpReg([sym("cmp-i"), 31n, 0n]), null],
    [
      "w4c-a64-w2-cmp-1-blt-rejected",
      xaBeA64LeafDivOkP(
        [
          [sym("lbl"), ".L0"],
          [sym("cmp-i"), 1n, 1n],
          [sym("bcond"), "ge", ".Lb"],
          [sym("udiv"), 0n, 0n, 1n, [sym("xa-div"), "q", cons(sym("gpr"), 0n), cons(sym("gpr"), 1n)]],
          [sym("ret")]
        ],
        [["q", sym("w2")]],
        [1n]
      ),
      null
    ],
    [
      "w4c-a64-w2-copy-alias-accepted",
      xaBeA64LeafDivOkP(aAlias, [cons("q", cons(sym("w2"), true))], [0n, 1n]),
      true
    ],
    [
      "w4c-a64-zwalk-csel-accepted",
      xaBeA64LeafDivOkP(aCsel, [cons("q", cons(sym("w2"), true))], [1n]),
      true
    ],
    [
      "w4c-a64-zwalk-csel-nonz-rejected",
      xaBeA64LeafDivOkP(aCselBad, [cons("q", cons(sym("w2"), true))], [1n]),
      null
    ],
    [
      "w4c-x64-pre-div-verified-accepted",
      xaBeLeafPrefixOkEx2P(
        xaAirListToVec([[0n, ".L0"], [163n, 2n, 2n], [65n, 11n], [7n, ".Lb"]]),
        "x86-64",
        ".Lb",
        null,
        -4096n,
        0n,
        null,
        true
      ),
      true
    ],
    [
      "w4c-x64-pre-div-unverified-rejected",
      xaBeLeafPrefixOkEx2P(
        xaAirListToVec([[0n, ".L0"], [163n, 2n, 2n], [65n, 11n], [7n, ".Lb"]]),
        "x86-64",
        ".Lb",
        null,
        -4096n,
        0n,
        null,
        null
      ),
      null
    ],
    [
      "w4c-a64-pre-sdiv-verified-accepted",
      xaBeLeafPrefixOkEx2P(
        xaAirListToVec([[sym("lbl"), ".L0"], [sym("sdiv"), 0n, 0n, 1n], [sym("b"), ".Lb"]]),
        "aarch64",
        ".Lb",
        null,
        -256n,
        0n,
        null,
        true
      ),
      true
    ],
    [
      "w4c-a64-pre-sdiv-unverified-rejected",
      xaBeLeafPrefixOkEx2P(
        xaAirListToVec([[sym("lbl"), ".L0"], [sym("sdiv"), 0n, 0n, 1n], [sym("b"), ".Lb"]]),
        "aarch64",
        ".Lb",
        null,
        -256n,
        0n,
        null,
        null
      ),
      null
    ]
  ];
}

/**
 * Wave 4D AIR-L unit & adversarial negatives: multi-value exact-arity splicing (+ arity mismatch / root-mv / mutated
 * return rejection), R5u immediate bounds (0, 2^60-1 vs 2^60, -1), R5u64 closed-network u64 box/unbox + <0 + mod
 * collapse (+ escape / unguarded divisor / forged R5u64add op rejection), R1bt BigInt tag-6 fold (+ non-BigInt data
 * rejection), and x86-64 / AArch64 leaf-index alignment skip.
 */
export function xaBeLeafStcW4dAirCases(): unknown {
  const mvOk = ("(air-module m" + " (func pair ((a val) (b val)) -> (val val)" + "  (block e ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))" + "   (= (s i64) (l.add wa wb)) (= (d i64) (l.sub wa wb))" + "   (= (vs val) (l.fix.word s)) (= (vd val) (l.fix.word d)) (ret vs vd)))" + " (func w ((x val) (y val)) -> (val)" + "  (block e ((x val) (y val)) (= ((r0 val) (r1 val)) (call (sym pair) x y))" + "   (= (w0 i64) (l.val.bits r0)) (= (w1 i64) (l.val.bits r1))" + "   (= (q i64) (l.xor w0 w1)) (= (vq val) (l.fix.word q)) (ret vq))))");
  const mvBad = ("(air-module m" + " (func tri ((a val)) -> (val val val) (block e ((a val)) (ret a a a)))" + " (func w ((x val)) -> (val) (block e ((x val)) (= ((r0 val) (r1 val)) (call (sym tri) x)) (ret r0))))");
  const mvRoot = "(air-module m (func id ((a val)) -> (val) (block e ((a val)) (ret a))) (func w ((x val)) -> (val val) (block e ((x val)) (= (y val) (call (sym id) x)) (ret y y))))";
  const spOk = xaBeLeafStcModSplice(mvOk, "w");
  const spBad = xaBeLeafStcModSplice(mvBad, "w");
  const spRoot = xaBeLeafStcModSplice(mvRoot, "w");
  const r5uOk = "(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div)) (block e ((x val)) (= (v val) (call.rt (sym rt_w1d_u64_to_val) (i 1152921504606846975))) (ret v))))";
  const r5uOv = "(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div)) (block e ((x val)) (= (v val) (call.rt (sym rt_w1d_u64_to_val) (i 1152921504606846976))) (ret v))))";
  const r5uNeg = "(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div)) (block e ((x val)) (= (v val) (call.rt (sym rt_w1d_u64_to_val) (i -1))) (ret v))))";
  const r5u64Ok = ("(air-module m (func f ((x val) (d val)) -> (val) (attrs (effects read write alloc move hp trap div))" + " (block e ((x val) (d val)) (= (wx i64) (l.val.bits x)) (= (wd i64) (l.val.bits d))" + "  (= (ok b1) (l.gt wd (i 0))) (br ok go bad))" + " (block bad () (= (z val) (h.const (i 0))) (ret z))" + " (block go () (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))" + "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))" + " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1))" + "  (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))" + " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))" + " (block mjn ((mr val)) (ret mr))))");
  const r5u64Esc = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))" + " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))" + "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u)) (ret bv))))");
  const r5u64Unw = ("(air-module m (func f ((x val) (d val)) -> (val) (attrs (effects read write alloc move hp trap div))" + " (block e ((x val) (d val)) (= (wx i64) (l.val.bits x)) (= (wd i64) (l.val.bits d))" + "  (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))" + "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))" + " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1))" + "  (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))" + " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))" + " (block mjn ((mr val)) (ret mr))))");
  const r1btMod = tail(xaAirParseStr("(air-module m (data bi0 bigint 18446744073709551616) (func f ((x val)) -> (val) (block e ((x val)) (= (k val) (h.const (data bi0))) (= (wk i64) (l.val.bits k)) (= (tk i64) (l.and wk (i 7))) (= (ck b1) (l.eq tk (i 0))) (br ck bad ok)) (block bad () (ret k)) (block ok () (= (r val) (h.const (i 7))) (ret r))))"));
  const r1btStr = tail(xaAirParseStr("(air-module m (data s0 bytes \"abc\") (func f ((x val)) -> (val) (block e ((x val)) (= (k val) (h.const (data s0))) (= (wk i64) (l.val.bits k)) (= (tk i64) (l.and wk (i 7))) (= (ck b1) (l.eq tk (i 0))) (br ck bad ok)) (block bad () (ret k)) (block ok () (= (r val) (h.const (i 7))) (ret r))))"));
  const uR5u64 = xaBeLeafStUnify(r5u64Ok, [cons("x", "i64"), cons("d", "i64")], "i64");
  const uMv = (
    al_truthy(spOk)
      ? xaBeLeafUnifyData(spOk, [cons("x", "i64"), cons("y", "i64")], "i64", null)
      : null
  );
  return [
    ["w4d-mv-splice-2ret-ok", (al_bool((!(spOk === null))) && pairp(uMv)), true],
    ["w4d-mv-splice-arity-mismatch-rejects", spBad, null],
    ["w4d-mv-splice-root-2ret-rejects", spRoot, null],
    ["w4d-r5u-imm-max-fix-ok", pairp(xaBeLeafStUnify(r5uOk, [cons("x", "i64")], "i64")), true],
    ["w4d-r5u-imm-2p60-declines", xaBeLeafStUnify(r5uOv, [cons("x", "i64")], "i64"), null],
    ["w4d-r5u-imm-neg1-declines", xaBeLeafStUnify(r5uNeg, [cons("x", "i64")], "i64"), null],
    ["w4d-r5u64-closed-mod-ok", pairp(uR5u64), true],
    ["w4d-r5u64-escape-declines", xaBeLeafStUnify(r5u64Esc, [cons("x", "i64")], "i64"), null],
    [
      "w4d-r5u64-unguarded-div-declines",
      xaBeLeafStUnify(r5u64Unw, [cons("x", "i64"), cons("d", "i64")], "i64"),
      null
    ],
    [
      "w4d-r5u64-forged-add-op-rejected",
      xaBeLeafUbEffReplay(
        [[sym("r5u64add"), "go", "r", "l.sdiv", sym("add")]],
        mapPut(new Map(), "go", null),
        new Map()
      ),
      sym("fail")
    ],
    [
      "w4d-r1bt-bigint-tag6-folds",
      pairp(
        xaBeLeafUnifyData(
          head(xaAirModFuncs(r1btMod)),
          [cons("x", "i64")],
          "i64",
          xaBeLeafModDataPack(xaAirModData(r1btMod))
        )
      ),
      true
    ],
    [
      "w4d-r1bt-nonbigint-bytes-declines",
      xaBeLeafUnifyData(
        head(xaAirModFuncs(r1btStr)),
        [cons("x", "i64")],
        "i64",
        xaBeLeafModDataPack(xaAirModData(r1btStr))
      ),
      null
    ],
    [
      "w4d-x64-first-lbl-skips-align",
      xaBeX64LeafFirstLbl([[51n], [191n], [0n, "xfn_9"], [21n]]),
      "xfn_9"
    ],
    [
      "w4d-a64-first-lbl-skips-align",
      xaBeA64LeafFirstLbl([[sym("align16")], [sym("align32")], [sym("lbl"), "xfn_9"], [sym("ret")]]),
      "xfn_9"
    ]
  ];
}

/**
 * Wave 4D IV unit & adversarial negatives: checked `imp` (n > 0 => p >= 8) with derived sub-counts and non-ptr /
 * weak-guard negatives, binary-search midpoint convexity (`l.and -8` and `l.shl (l.sar d 4) 3` + overflow negative),
 * directional Cousot-Cousot widening, path-sensitive `l.select`, and `mask-rem` `floor8` negative.
 */
export function xaBeLeafStcW4dIvCases(): unknown {
  const impOk = ("(air-module m (func f ((p val) (n val)) -> (val)" + " (block e ((p val) (n val)) (= (wp i64) (l.val.bits p)) (= (wn i64) (l.val.bits n))" + "  (= (cn b1) (l.lt wn (i 0))) (br cn bad chk))" + " (block chk () (= (cp b1) (l.eq wp (i 0))) (br cp chk2 go))" + " (block chk2 () (= (cz b1) (l.eq wn (i 0))) (br cz go bad))" + " (block go () (= (en i64) (l.and wn (i -64))) (= (rm i64) (l.sub wn en)) (jump go2))" + " (block go2 () (= (cr b1) (l.eq rm (i 0))) (br cr bad use))" + " (block use () (ret p)) (block bad () (ret p))))");
  const impWeak = ("(air-module m (func f ((p val) (n val)) -> (val)" + " (block e ((p val) (n val)) (= (wp i64) (l.val.bits p)) (= (wn i64) (l.val.bits n))" + "  (= (cp b1) (l.eq wp (i 0))) (br cp chk2 go))" + " (block chk2 () (= (cz b1) (l.ge wn (i 0))) (br cz go bad))" + " (block go () (= (cr b1) (l.gt wn (i 0))) (br cr use bad))" + " (block use () (ret p)) (block bad () (ret p))))");
  const bsShl = ("(air-module m (func f ((n val)) -> (val)" + " (block e ((n val)) (= (z val) (h.const (i 0))) (= (h val) (h.const (i 128))) (jump hd z h))" + " (block hd ((lo val) (hi val)) (= (l0 i64) (l.val.bits lo)) (= (l1 i64) (l.val.bits hi))" + "  (= (c b1) (l.ge l0 l1)) (br c done body))" + " (block done () (ret lo))" + " (block body () (= (d i64) (l.sub l1 l0)) (= (s i64) (l.sar d (i 4))) (= (m i64) (l.shl s (i 3)))" + "  (= (mid i64) (l.add l0 m)) (= (mv val) (l.fix.word mid)) (= (p i64) (l.add mid (i 8)))" + "  (= (pv val) (l.fix.word p)) (= (c2 b1) (l.lt l0 (i 64))) (br c2 t1 t2))" + " (block t1 () (jump hd pv hi)) (block t2 () (jump hd lo mv))))");
  const midOvf = ("(air-module m (func f ((a val) (b val)) -> (val)" + " (block e ((a val) (b val)) (= (la i64) (l.val.bits a)) (= (lb i64) (l.val.bits b))" + "  (= (d i64) (l.sub lb la)) (= (s i64) (l.sar d (i 1))) (= (mid i64) (l.add la s)) (ret a))))");
  const selU32 = ("(air-module m (func f ((x val)) -> (val)" + " (block e ((x val)) (= (w i64) (l.val.bits x)) (= (c0 b1) (l.ge w (i 0))) (br c0 b1 bad))" + " (block b1 () (= (c1 b1) (l.le w (i 34359738360))) (br c1 ok bad))" + " (block ok () (= (sub i64) (l.sub w (i 34359738368))) (= (vs val) (l.fix.word sub))" + "  (= (ws i64) (l.val.bits vs)) (= (s1 i64) (l.sar ws (i 3))) (= (s2 i64) (l.sar w (i 3)))" + "  (= (cg b1) (l.ge w (i 17179869184))) (= (sel i64) (l.select cg s1 s2)) (ret x))" + " (block bad () (ret x))))");
  const mremFw = ("(air-module m (func f ((w i64)) -> (i64)" + " (block e ((w i64)) (= (c0 b1) (l.ge w (i 0))) (br c0 ok bad))" + " (block ok () (= (a i64) (l.and w (i -4))) (= (v val) (l.fix.word a))" + "  (= (wv i64) (l.val.bits v)) (= (r i64) (l.sub w wv)) (ret r)) (block bad () (ret w))))");
  const anImp = xaBeLeafStAn(impOk, [cons("p", "tagged-56-ptr"), cons("n", "tagged-61-signed")]);
  const anImpNonptr = xaBeLeafStAn(impOk, [cons("p", "tagged-61-signed"), cons("n", "tagged-61-signed")]);
  const anImpWeak = xaBeLeafStAn(impWeak, [cons("p", "tagged-56-ptr"), cons("n", "tagged-61-signed")]);
  const anBs = xaBeLeafStAn(bsShl, [cons("n", "tagged-61-signed")]);
  const anOvf = xaBeLeafStAn(midOvf, [cons("a", "tagged-61-signed"), cons("b", "tagged-61-signed")]);
  const anSel = xaBeLeafStAn(selU32, [cons("x", "tagged-61-signed")]);
  const anMr = xaBeLeafStAn(mremFw, [cons("w", "i64")]);
  return [
    ["w4d-iv-imp-maskrem-proves-ptr-ge-8", nth(0n, xaBeLeafStAv(anImp, "use", "p")), 8n],
    [
      "w4d-iv-imp-nonptr-does-not-fire",
      al_bool((nth(0n, xaBeLeafStAv(anImpNonptr, "use", "p")) <= 0n)),
      true
    ],
    ["w4d-iv-imp-weak-ge0-does-not-fire", nth(0n, xaBeLeafStAv(anImpWeak, "use", "p")), 0n],
    ["w4d-iv-bsearch-shl-sar-exact-lo", nth(0n, xaBeLeafStAv(anBs, "body", "mid")), 0n],
    ["w4d-iv-bsearch-shl-sar-exact-hi", nth(1n, xaBeLeafStAv(anBs, "body", "mid")), 1016n],
    [
      "w4d-iv-mid-overflow-stays-sound",
      al_bool((nth(0n, xaBeLeafStAv(anOvf, "e", "mid")) <= xaBeLeafIvSmin())),
      true
    ],
    ["w4d-iv-select-u32-to-i32-lo", nth(0n, xaBeLeafStAv(anSel, "ok", "sel")), -2147483648n],
    ["w4d-iv-select-u32-to-i32-hi", nth(1n, xaBeLeafStAv(anSel, "ok", "sel")), 2147483647n],
    ["w4d-iv-maskrem-fixword-floor8-hi", al_bool((nth(1n, xaBeLeafStAv(anMr, "ok", "r")) >= 7n)), true]
  ];
}

/**
 * Wave 4D Round-2 IV adversarial regressions: Opus-R1-C1 + Sol-R1-H2 live-in `imp` restriction (and independent
 * `imp-sound-p` backstop), Opus-R1-H1 `mid1` `(l.shl (l.sar d 5) 4)` negative, and Opus-R1-M2 directional-widening
 * outgoing edge-env (`eenv`) post-fixpoint regression (modeling `w4d-unrolled-diff` step-58 `_li2_cel_14`).
 */
export function xaBeLeafStcW4dR2IvCases(): unknown {
  const impStale = ("(air-module m (func f ((p val) (q val) (n0 val)) -> (val)" + " (block e ((p val) (q val) (n0 val)) (= (wp i64) (l.val.bits p)) (= (cp b1) (l.eq wp (i 0))) (br cp bad pre))" + " (block pre () (= (z i64) (h.const (i 0))) (jump hd p z))" + " (block hd ((pb val) (i i64)) (= (n i64) (l.sub i (i 5))) (= (cn b1) (l.gt n (i 0))) (br cn use latch))" + " (block use () (ret pb)) (block latch () (= (i2 i64) (l.add i (i 1))) (jump hd q i2))" + " (block bad () (ret p))))");
  const impStale2 = ("(air-module m (func f ((p val) (q val) (n0 val)) -> (val)" + " (block e ((p val) (q val) (n0 val)) (= (wp i64) (l.val.bits p)) (= (cp b1) (l.eq wp (i 0))) (br cp bad pre))" + " (block pre () (= (wn i64) (l.val.bits n0)) (jump hd p wn))" + " (block hd ((pb val) (i i64)) (= (n i64) (l.and i (i 255))) (= (cn b1) (l.gt n (i 0))) (br cn use latch))" + " (block use () (ret pb)) (block latch () (= (i2 i64) (l.add i (i 1))) (jump hd q i2))" + " (block bad () (ret p))))");
  const impSolH2 = ("(air-module m (func f ((p val) (q val)) -> (val)" + " (block e ((p val) (q val)) (= (wp i64) (l.val.bits p)) (= (cp b1) (l.eq wp (i 0))) (br cp bad pre))" + " (block pre () (= (z i64) (h.const (i 0))) (jump hd p z))" + " (block hd ((pb val) (c i64)) (= (k i64) (l.sub c (i 0))) (= (ck b1) (l.gt k (i 0))) (br ck use latch))" + " (block use () (ret pb)) (block latch () (= (o i64) (h.const (i 1))) (jump hd q o))" + " (block bad () (ret p))))");
  const mid54 = ("(air-module m (func f ((x i64) (y i64)) -> (i64)" + " (block e ((x i64) (y i64)) (= (c0 b1) (l.ge x (i 0))) (br c0 e1 bad))" + " (block e1 () (= (c1 b1) (l.le x (i 100))) (br c1 e2 bad))" + " (block e2 () (= (c2 b1) (l.ge y (i 0))) (br c2 e3 bad))" + " (block e3 () (= (c3 b1) (l.le y (i 100))) (br c3 ok bad))" + " (block ok () (= (a8 i64) (l.shl x (i 3))) (= (b8 i64) (l.shl y (i 3)))" + "  (= (d i64) (l.sub b8 a8)) (= (s i64) (l.sar d (i 5))) (= (m i64) (l.shl s (i 4)))" + "  (= (mid i64) (l.add a8 m)) (= (cm b1) (l.lt mid (i 0))) (br cm neg pos))" + " (block neg () (ret x)) (block pos () (ret y)) (block bad () (ret x))))");
  const mid43 = ("(air-module m (func f ((x i64) (y i64)) -> (i64)" + " (block e ((x i64) (y i64)) (= (c0 b1) (l.ge x (i 0))) (br c0 e1 bad))" + " (block e1 () (= (c1 b1) (l.le x (i 100))) (br c1 e2 bad))" + " (block e2 () (= (c2 b1) (l.ge y (i 0))) (br c2 e3 bad))" + " (block e3 () (= (c3 b1) (l.le y (i 100))) (br c3 ok bad))" + " (block ok () (= (a8 i64) (l.shl x (i 3))) (= (b8 i64) (l.shl y (i 3)))" + "  (= (d i64) (l.sub b8 a8)) (= (s i64) (l.sar d (i 4))) (= (m i64) (l.shl s (i 3)))" + "  (= (mid i64) (l.add a8 m)) (ret mid)) (block bad () (ret x))))");
  const step58 = ("(air-module m (func f ((n val)) -> (val)" + " (block e ((n val)) (= (wn i64) (l.val.bits n)) (= (c0 b1) (l.le wn (i 0))) (br c0 bad e1))" + " (block e1 () (= (c1 b1) (l.gt wn (i 32768))) (br c1 bad pre))" + " (block pre () (= (z val) (h.const (i 0))) (jump hd z n))" + " (block hd ((cnt val) (cap val)) (= (lc i64) (l.val.bits cnt)) (jump brk))" + " (block brk () (= (lp i64) (l.val.bits cap)) (= (cg b1) (l.ge lc lp)) (br cg done cel))" + " (block cel () (= (nx i64) (l.add lc (i 8))) (= (nv val) (l.fix.word nx)) (jump hd nv cap))" + " (block done () (ret cnt)) (block bad () (ret n))))");
  const impLocalSub = ("(air-module m (func f ((p val) (n val)) -> (val)" + " (block e ((p val) (n val)) (= (wp i64) (l.val.bits p)) (= (wn i64) (l.val.bits n))" + "  (= (cn b1) (l.lt wn (i 0))) (br cn bad chk))" + " (block chk () (= (cp b1) (l.eq wp (i 0))) (br cp chk2 go))" + " (block chk2 () (= (cz b1) (l.eq wn (i 0))) (br cz go bad))" + " (block go () (= (rm i64) (l.and wn (i 56))) (= (cr b1) (l.eq rm (i 0))) (br cr bad use))" + " (block use () (ret p)) (block bad () (ret p))))");
  const a1 = xaBeLeafStAn(
    impStale,
    [cons("p", "tagged-56-ptr"), cons("q", "tagged-56-ptr"), cons("n0", "tagged-61-signed")]
  );
  const a2 = xaBeLeafStAn(
    impStale2,
    [cons("p", "tagged-56-ptr"), cons("q", "tagged-56-ptr"), cons("n0", "tagged-61-signed")]
  );
  const a3 = xaBeLeafStAn(impSolH2, [cons("p", "tagged-56-ptr"), cons("q", "tagged-56-ptr")]);
  const a4 = xaBeLeafStAn(impLocalSub, [cons("p", "tagged-56-ptr"), cons("n", "tagged-61-signed")]);
  const hd1 = (al_eq(a1, sym("fail")) ? 0n : xaBeLeafIvBidx(a1, "hd"));
  const frs1 = (
    al_eq(a1, sym("fail"))
      ? null
      : xaBeLeafIvFeasible(a1, xaBeLeafIvPreds((a1.get("cfg") ?? null), hd1), null)
  );
  const am54 = xaBeLeafStAn(mid54, [cons("x", "i64"), cons("y", "i64")]);
  const am43 = xaBeLeafStAn(mid43, [cons("x", "i64"), cons("y", "i64")]);
  const as58 = xaBeLeafStAn(step58, [cons("n", "tagged-61-signed")]);
  return [
    [
      "w4d-r2-c1-imp-stale-sub-use-lo-0",
      (
        al_bool((!(al_eq(a1, sym("fail"))))) &&
        al_bool((nth(0n, xaBeLeafStAv(a1, "use", "pb")) === 0n))
      ),
      true
    ],
    [
      "w4d-r2-c1-imp-stale-and-use-lo-0",
      (
        al_bool((!(al_eq(a2, sym("fail"))))) &&
        al_bool((nth(0n, xaBeLeafStAv(a2, "use", "pb")) === 0n))
      ),
      true
    ],
    [
      "w4d-r2-h2-imp-backedge-nullable-lo-0",
      (
        al_bool((!(al_eq(a3, sym("fail"))))) &&
        al_bool((nth(0n, xaBeLeafStAv(a3, "use", "pb")) === 0n))
      ),
      true
    ],
    [
      "w4d-r2-c1-imp-sameblk-subcount-pos",
      (
        al_bool((!(al_eq(a4, sym("fail"))))) &&
        al_bool((nth(0n, xaBeLeafStAv(a4, "use", "p")) === 8n))
      ),
      true
    ],
    [
      "w4d-r2-c1-imp-sound-rejects-non-livein",
      (
        al_bool((!(al_eq(a1, sym("fail"))))) &&
        al_bool((!(al_truthy(xaBeLeafIvImpSoundP(a1, hd1, frs1, mapPut(new Map(), "n", ["pb"]))))))
      ),
      true
    ],
    [
      "w4d-r2-h1-mid54-lo-negative",
      (
        al_bool((!(al_eq(am54, sym("fail"))))) &&
        al_bool((nth(0n, xaBeLeafStAv(am54, "ok", "mid")) < 0n))
      ),
      true
    ],
    [
      "w4d-r2-h1-mid54-cmp-not-false",
      (
        al_bool((!(al_eq(am54, sym("fail"))))) &&
        al_bool((xaBeLeafIvB1Of(am54, [sym("var"), "cm"]) === null))
      ),
      true
    ],
    ["w4d-r2-h1-mid43-pos-control", xaBeLeafStAv(am43, "ok", "mid"), [0n, 800n, true]],
    ["w4d-r2-m2-step58-fresh-an-ok", al_bool((!(al_eq(as58, sym("fail"))))), true],
    ["w4d-r2-m2-step58-cel-cnt-widened", xaBeLeafStAv(as58, "cel", "cnt"), [0n, 32760n, true]]
  ];
}

/** Build an R5u64 constant-divisor modulo AIR fixture for divisor `dk` with custom fast-arm body `fbody` and tail `ftail`. */
export function xaBeLeafStcW4dGmMod(dk: unknown, fbody: unknown, ftail: unknown): unknown {
  return ("(air-module m (func f ((x val) (d0 val)) -> (val) (attrs (effects read write alloc move hp trap div))" + " (block e ((x val) (d0 val)) (= (wx i64) (l.val.bits x)) (= (d val) (h.const (i " + dk + ")))" + "  (= (wd i64) (l.val.bits d)) (= (ok b1) (l.gt wd (i 0))) (br ok go bad))" + " (block bad () (= (z val) (h.const (i 0))) (ret z))" + " (block go () (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))" + "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7)))" + "  (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))" + " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) " + fbody + " " + ftail + ")" + " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))" + " (block mjn ((mr val)) (ret mr))))");
}

/** Build an R5u64 `dk = 1000000000` signed Granlund-Montgomery AIR fixture for multiplier `ms` and shift `sh`. */
export function xaBeLeafStcW4dGm1e9(ms: unknown, sh: unknown): unknown {
  return xaBeLeafStcW4dGmMod("1000000000", ("(= (hh i64) (l.mulh s0 (i " + ms + "))) (= (sh i64) (l.sar hh (i " + sh + ")))" + " (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg)) (= (qd i64) (l.mul q (i 1000000000)))"), "(= (rm i64) (l.sub s0 qd)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)");
}

/** Build an R5u64 `dk = 1000003` negative-magic signed Granlund-Montgomery AIR fixture with shift step `add-s`. */
export function xaBeLeafStcW4dGmNeg(addS: unknown): unknown {
  return xaBeLeafStcW4dGmMod("1000003", ("(= (hh i64) (l.mulh s0 (i -8775366530925146571))) " + addS + " (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg)) (= (qd i64) (l.mul q (i 1000003)))"), "(= (rm i64) (l.sub s0 qd)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)");
}

/**
 * Wave 4D Round-2/Round-3 R5u64 adversarial regressions: Sol-R1-H1 fast-arm equivalence, Opus-R1-M1 direct
 * `xa-be-leaf-rw-r5u64` closure completeness, Opus-R2-M1 `(q<<k)-/+q` & `_c64_` shapes, and Sol-R2-L1 signed-GM bounds.
 */
export function xaBeLeafStcW4dR2RwCases(): unknown {
  const pfx = ("(air-module m (func f ((x val) (d val)) -> (val) (attrs (effects read write alloc move hp trap div))" + " (block e ((x val) (d val)) (= (wx i64) (l.val.bits x)) (= (wd i64) (l.val.bits d))" + "  (= (ok b1) (l.gt wd (i 0))) (br ok go bad)) (block bad () (= (z val) (h.const (i 0))) (ret z))" + " (block go () (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))" + "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))");
  const sfx = (" (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))" + " (block mjn ((mr val)) (ret mr))))");
  const h1Retd = (pfx + " (block mfast () (jump mjn d))" + sfx);
  const h1Swap = (pfx + " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s1 s0)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))" + sfx);
  const h1Unrel = (pfx + " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (rm i64) (l.srem s0 s0)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))" + sfx);
  const h13bad = (pfx + " (block mfast () (= (cz b1) (l.eq wd (i 0))) (br cz mfast2 mcold2))" + " (block mfast2 () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))" + " (block mcold2 () (attrs cold) (= (cm2 val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm2))" + sfx);
  const h13ok = (pfx + " (block mfast () (= (cz b1) (l.ne wd (i 0))) (br cz mfast2 mcold2))" + " (block mfast2 () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1))" + "  (= (sgn i64) (l.sar wd (i 63))) (= (flp i64) (l.xor rm sgn)) (= (dr i64) (l.sub flp sgn))" + "  (= (msk i64) (l.sar dr (i 63))) (= (adj i64) (l.and msk s1)) (= (flr i64) (l.add rm adj))" + "  (= (rs i64) (l.shl flr (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))" + " (block mcold2 () (attrs cold) (= (cm2 val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm2))" + sfx);
  const straySel = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))" + " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))" + "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))" + "  (= (w0 i64) (l.val.bits bv)) (= (t0 i64) (l.and w0 (i 7))) (= (c0 b1) (l.eq t0 (i 0)))" + "  (= (s i64) (l.sar w0 (i 3))) (= (sel i64) (l.select c0 s (i 5))) (= (sh i64) (l.shl sel (i 3)))" + "  (= (rv val) (l.fix.word sh)) (ret rv))))");
  const straySar = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))" + " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))" + "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))" + "  (= (w0 i64) (l.val.bits bv)) (= (s i64) (l.sar w0 (i 3))) (= (sh i64) (l.shl s (i 3)))" + "  (= (rv val) (l.fix.word sh)) (ret rv))))");
  const strayLt = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))" + " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))" + "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))" + "  (= (w0 i64) (l.val.bits bv)) (= (c b1) (l.lt w0 (i 0))) (= (z i64) (l.zext (type i64) c))" + "  (= (sh i64) (l.shl z (i 3))) (= (rv val) (l.fix.word sh)) (ret rv))))");
  const gtail = "(= (rm i64) (l.sub s0 qd)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)";
  const q7 = "(= (hh i64) (l.mulh s0 (i 5270498306774157605))) (= (sh i64) (l.sar hh (i 1))) (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg)) ";
  const q9 = "(= (hh i64) (l.mulh s0 (i 2049638230412172402))) (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add hh sg)) ";
  const qmax = ("(= (hh i64) (l.mulh s0 (i -9223372036854775799))) (= (v1 i64) (l.add hh s0))" + " (= (sh i64) (l.sar v1 (i 59))) (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg))" + " (= (c64 i64) (l.add (i 1152921504606846975) (i 0))) (= (qd i64) (l.mul q c64))");
  const qmaxTail = ("(= (rm i64) (l.sub s0 qd)) (= (msk i64) (l.sar rm (i 63))) (= (adj i64) (l.and msk c64))" + " (= (flr i64) (l.add rm adj)) (= (rs i64) (l.shl flr (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)");
  const cps2 = [cons("x", "i64"), cons("d", "i64")];
  const cps2k = [cons("x", "i64"), cons("d0", "i64")];
  const cps1 = [cons("x", "i64")];
  return [
    ["w4d-r2-h1-mod-ret-divisor-declines", xaBeLeafStUnify(h1Retd, cps2, "i64"), null],
    ["w4d-r2-h1-mod-swapped-srem-declines", xaBeLeafStUnify(h1Swap, cps2, "i64"), null],
    ["w4d-r2-h1-mod-unrelated-srem-declines", xaBeLeafStUnify(h1Unrel, cps2, "i64"), null],
    ["w4d-r2-h1-mod-3arm-inverted-declines", xaBeLeafStUnify(h13bad, cps2, "i64"), null],
    ["w4d-r2-h1-mod-3arm-valid-floored-ok", pairp(xaBeLeafStUnify(h13ok, cps2, "i64")), true],
    [
      "w4d-r2-m1-direct-r5u64-stray-select-fail",
      xaBeLeafRwR5u64(xaBeLeafRwOfFnEx(xaBeLeafStFn(straySel, ""), cps1, "i64", new Map())),
      sym("fail")
    ],
    [
      "w4d-r2-m1-direct-r5u64-stray-sar-fail",
      xaBeLeafRwR5u64(xaBeLeafRwOfFnEx(xaBeLeafStFn(straySar, ""), cps1, "i64", new Map())),
      sym("fail")
    ],
    [
      "w4d-r2-m1-direct-r5u64-stray-lt-fail",
      xaBeLeafRwR5u64(xaBeLeafRwOfFnEx(xaBeLeafStFn(strayLt, ""), cps1, "i64", new Map())),
      sym("fail")
    ],
    [
      "w4d-r3-m1-mod7-shlsub-ok",
      pairp(
        xaBeLeafStUnify(
          xaBeLeafStcW4dGmMod("7", (q7 + "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub mk q))"), gtail),
          cps2k,
          "i64"
        )
      ),
      true
    ],
    [
      "w4d-r3-m1-mod9-shladd-ok",
      pairp(
        xaBeLeafStUnify(
          xaBeLeafStcW4dGmMod("9", (q9 + "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.add mk q))"), gtail),
          cps2k,
          "i64"
        )
      ),
      true
    ],
    [
      "w4d-r3-m1-mod9-shladd-comm-ok",
      pairp(
        xaBeLeafStUnify(
          xaBeLeafStcW4dGmMod("9", (q9 + "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.add q mk))"), gtail),
          cps2k,
          "i64"
        )
      ),
      true
    ],
    [
      "w4d-r3-m1-modmax-c64-ok",
      pairp(xaBeLeafStUnify(xaBeLeafStcW4dGmMod("1152921504606846975", qmax, qmaxTail), cps2k, "i64")),
      true
    ],
    [
      "w4d-r3-m1-mod7-shlsub-k2-declines",
      xaBeLeafStUnify(
        xaBeLeafStcW4dGmMod("7", (q7 + "(= (mk i64) (l.shl q (i 2))) (= (qd i64) (l.sub mk q))"), gtail),
        cps2k,
        "i64"
      ),
      null
    ],
    [
      "w4d-r3-m1-mod7-shladd-declines",
      xaBeLeafStUnify(
        xaBeLeafStcW4dGmMod("7", (q7 + "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.add mk q))"), gtail),
        cps2k,
        "i64"
      ),
      null
    ],
    [
      "w4d-r3-m1-mod7-shlsub-s0-declines",
      xaBeLeafStUnify(
        xaBeLeafStcW4dGmMod("7", (q7 + "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub mk s0))"), gtail),
        cps2k,
        "i64"
      ),
      null
    ],
    [
      "w4d-r3-m1-mod7-subswap-declines",
      xaBeLeafStUnify(
        xaBeLeafStcW4dGmMod("7", (q7 + "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub q mk))"), gtail),
        cps2k,
        "i64"
      ),
      null
    ],
    [
      "w4d-r3-m1-mod9-shlsub-declines",
      xaBeLeafStUnify(
        xaBeLeafStcW4dGmMod("9", (q9 + "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub mk q))"), gtail),
        cps2k,
        "i64"
      ),
      null
    ],
    [
      "w4d-r3-l1-gm-1e9-canon-ok",
      pairp(xaBeLeafStUnify(xaBeLeafStcW4dGm1e9("1237940039285380275", "26"), cps2k, "i64")),
      true
    ],
    [
      "w4d-r3-l1-gm-1e9-m-minus1-declines",
      xaBeLeafStUnify(xaBeLeafStcW4dGm1e9("1237940039285380274", "26"), cps2k, "i64"),
      null
    ],
    [
      "w4d-r3-l1-gm-1e9-m-plus1-declines",
      xaBeLeafStUnify(xaBeLeafStcW4dGm1e9("1237940039285380276", "26"), cps2k, "i64"),
      null
    ],
    [
      "w4d-r3-l1-gm-1e9-s-minus1-declines",
      xaBeLeafStUnify(xaBeLeafStcW4dGm1e9("1237940039285380275", "25"), cps2k, "i64"),
      null
    ],
    [
      "w4d-r3-l1-gm-1e9-s-plus1-declines",
      xaBeLeafStUnify(xaBeLeafStcW4dGm1e9("1237940039285380275", "27"), cps2k, "i64"),
      null
    ],
    [
      "w4d-r3-l1-gm-neg-add-ok",
      pairp(
        xaBeLeafStUnify(
          xaBeLeafStcW4dGmNeg("(= (v1 i64) (l.add hh s0)) (= (sh i64) (l.sar v1 (i 19)))"),
          cps2k,
          "i64"
        )
      ),
      true
    ],
    [
      "w4d-r3-l1-gm-neg-noadd-declines",
      xaBeLeafStUnify(xaBeLeafStcW4dGmNeg("(= (sh i64) (l.sar hh (i 19)))"), cps2k, "i64"),
      null
    ]
  ];
}

/** Wave 4D path-sensitive `l.select` `'bot` propagation and R5/R5u64 signed `rp` provenance preservation regressions. */
export function xaBeLeafStcW4dSelRpCases(): unknown {
  const selPfx = ("(air-module m (func f ((a val) (b val)) -> (val)" + " (block e ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))" + "  (= (c0 b1) (l.ge wa (i 0))) (br c0 e1 bad))" + " (block e1 () (= (c1 b1) (l.le wa (i 800))) (br c1 e2 bad))" + " (block e2 () (= (c2 b1) (l.ge wb (i 0))) (br c2 e3 bad))" + " (block e3 () (= (c3 b1) (l.le wb (i 800))) (br c3 e4 bad))" + " (block e4 () (= (z i64) (l.sub wa (i 160))) (= (cz b1) (l.ge z (i 0))) (br cz ok bad))" + " (block bad () (= (zz val) (h.const (i 0))) (ret zz))");
  const selFw = (selPfx + " (block ok () (= (zf val) (l.fix.word z) (attr tag0 t)) (= (cs b1) (l.lt wa (i 80)))" + "  (= (sr val) (l.select cs zf b)) (ret sr))))");
  const selShl = (selPfx + " (block ok () (= (y i64) (l.shl z (i 1))) (= (cs b1) (l.lt wa (i 80)))" + "  (= (sr i64) (l.select cs y wb)) (= (sv val) (l.fix.word sr)) (ret sv))))");
  const selAdd = (selPfx + " (block ok () (= (y i64) (l.add z wb)) (= (cs b1) (l.lt wa (i 80)))" + "  (= (sr i64) (l.select cs y wb)) (= (sv val) (l.fix.word sr)) (ret sv))))");
  const afw = xaBeLeafStAn(selFw, [cons("a", "tagged-61-signed"), cons("b", "tagged-61-signed")]);
  const ashl = xaBeLeafStAn(selShl, [cons("a", "tagged-61-signed"), cons("b", "tagged-61-signed")]);
  const aadd = xaBeLeafStAn(selAdd, [cons("a", "tagged-61-signed"), cons("b", "tagged-61-signed")]);
  const rpRet = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))" + " (block e ((x val)) (= (w i64) (l.val.bits x)) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) w))" + "  (ret bv))))");
  const rpMod = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))" + " (block e ((x val)) (= (w i64) (l.val.bits x)) (= (d val) (h.const (i 7))) (= (wd i64) (l.val.bits d))" + "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) w)) (= (w0 i64) (l.val.bits bv))" + "  (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))" + " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3)))" + "  (= (rm i64) (l.srem s0 s1)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))" + " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))" + " (block mjn ((mr val)) (ret mr))))");
  const refR5 = (() => {
    const r0 = xaBeLeafRwOfFnEx(xaBeLeafStFn(rpRet, ""), [cons("x", "i64")], "u64", new Map());
    return mapPut(r0, "rp", mapPut((r0.get("rp") ?? null), "w", sym("signed")));
  })();
  const refM = (() => {
    const r0 = xaBeLeafRwOfFnEx(xaBeLeafStFn(rpMod, ""), [cons("x", "i64")], "u64", new Map());
    return mapPut(r0, "rp", mapPut((r0.get("rp") ?? null), "w", sym("signed")));
  })();
  const resM = xaBeLeafRwR5u64(refM);
  return [
    ["w4d-sel-bot-fixword-exact-live-arm", xaBeLeafStAv(afw, "ok", "sr"), [0n, 800n, true]],
    ["w4d-sel-bot-shl-exact-live-arm", xaBeLeafStAv(ashl, "ok", "sr"), [0n, 800n, true]],
    ["w4d-sel-bot-add-exact-live-arm", xaBeLeafStAv(aadd, "ok", "sr"), [0n, 800n, true]],
    ["w4d-r5-signed-rp-conflict-declines", xaBeLeafRwR5(refR5, "e"), sym("fail")],
    ["w4d-r5u64-signed-rp-ret-conflict-declines", xaBeLeafRwR5u64(refR5), sym("fail")],
    [
      "w4d-r5u64-signed-rp-nonret-preserves-signed",
      (
        al_bool((!(al_eq(resM, sym("fail"))))) &&
        al_eq(((resM.get("rp") ?? null).get("w") ?? null), sym("signed"))
      ),
      true
    ]
  ];
}

/**
 * Wave 4E IV unit and adversarial tests: 4-corner `l.mul`, strength-reduced `3*x`, exact 64-bit `l.and`, rule (g)
 * loop-invariant `val` step and bounded loop-body accumulator, and 0-threshold widening.
 */
export function xaBeLeafStcW4eIvCases(): unknown {
  const a1 = xaBeLeafIvNorm(-10n, 20n, 0n, 18446744073709551615n, null);
  const b1 = xaBeLeafIvNorm(3n, 5n, 3n, 5n, null);
  const m1 = xaBeLeafIvMul(a1, b1, [sym("var"), "a"], [sym("var"), "b"]);
  const abig = xaBeLeafIvNorm(0n, 4294967296n, 0n, 4294967296n, null);
  const mbig = xaBeLeafIvMul(abig, abig, [sym("var"), "a"], [sym("var"), "b"]);
  const u1 = xaBeLeafIvUand(10344n, 248n);
  const u2 = xaBeLeafIvUand(18446744073709551615n, 248n);
  const srSrc = ("(air-module m (func f ((w val)) -> (val)" + " (block entry ((w val)) (= (wb i64) (l.val.bits w)) (= (c0 b1) (l.gt wb (i 0))) (br c0 b1 bad))" + " (block b1 () (= (c1 b1) (l.le wb (i 8000))) (br c1 b2 bad))" + " (block b2 () (= (s1 i64) (l.shl wb (i 1))) (= (s3 i64) (l.add s1 wb)) (= (fw val) (l.fix.word s3)) (ret fw))" + " (block bad () (ret w))))");
  const srAn = xaBeLeafIvAnalyze(
    xaBeLeafStFn(srSrc, ""),
    mapPut(new Map(), "w", xaBeLeafIvSeed("tagged-61-signed"))
  );
  const srAv = xaBeLeafRwAv(srAn, "b2", [sym("var"), "s3"]);
  const gSrc = ("(air-module m (func f ((w val) (d val)) -> (val)" + " (block entry ((w val) (d val)) (= (ww i64) (l.val.bits w)) (= (dw i64) (l.val.bits d))" + "  (= (c0 b1) (l.ge ww (i 8))) (br c0 b1 bad))" + " (block b1 () (= (c1 b1) (l.le ww (i 8000))) (br c1 b2 bad))" + " (block b2 () (= (c2 b1) (l.ge dw (i 8))) (br c2 b3 bad))" + " (block b3 () (= (c3 b1) (l.le dw (i 64))) (br c3 b4 bad))" + " (block b4 () (= (z0 val) (l.fix.word (i 0))) (jump lh z0 z0))" + " (block lh ((i val) (rb val)) (= (iw i64) (l.val.bits i)) (= (cl b1) (l.lt iw dw)) (br cl body done))" + " (block body () (= (rw i64) (l.val.bits rb)) (= (rn i64) (l.add rw ww)) (= (rb1 val) (l.fix.word rn))" + "  (= (in i64) (l.add iw (i 8))) (= (i1 val) (l.fix.word in)) (jump lh i1 rb1))" + " (block done () (ret rb)) (block bad () (ret w))))");
  const gAn = xaBeLeafIvAnalyze(
    xaBeLeafStFn(gSrc, ""),
    mapPut(mapPut(new Map(), "w", xaBeLeafIvSeed("tagged-61-signed")), "d", xaBeLeafIvSeed("tagged-61-signed"))
  );
  const gAv = xaBeLeafRwAv(gAn, "body", [sym("var"), "rb"]);
  return [
    ["w4e-iv-mul-4corner-lo", xaBeLeafIvLo(m1), -50n],
    ["w4e-iv-mul-4corner-hi", xaBeLeafIvHi(m1), 100n],
    ["w4e-iv-mul-overflow-top", xaBeLeafIvHi(mbig), xaBeLeafIvSmax()],
    ["w4e-iv-uand-struct-hdr", u1, 104n],
    ["w4e-iv-uand-u64max", u2, 248n],
    ["w4e-iv-sr-lin-3x-lo", xaBeLeafIvLo(srAv), 24n],
    ["w4e-iv-sr-lin-3x-hi", xaBeLeafIvHi(srAv), 24000n],
    ["w4e-iv-rule-g-inv-val-lo", xaBeLeafIvLo(gAv), 0n],
    ["w4e-iv-rule-g-inv-val-hi", al_bool((xaBeLeafIvHi(gAv) <= 64000n)), true]
  ];
}

/**
 * Wave 4E AIR rewrite unit and adversarial tests: R3-eq ret-select, R7b nested select, R5s struct/pair SRA, R8nc
 * profitability, and R9g guarded division W2 injection.
 */
export function xaBeLeafStcW4eRwCases(): unknown {
  const r5sOk = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + " (block entry ((x val))" + "  (= (s val) (h.const (sym __struct_demo/pair2)))" + "  (= (p ptr) (l.alloc (i 40) (i 10344)))" + "  (l.store (type i64) p (i 8) (i 3))" + "  (l.store (type val) p (i 16) s)" + "  (l.store (type val) p (i 24) x)" + "  (l.store (type val) p (i 32) x)" + "  (= (b val) (l.tag p (i 5)))" + "  (= (h i64) (l.load (type i64) b (i -5)))" + "  (= (hm i64) (l.and h (i 248)))" + "  (= (hc b1) (l.eq hm (i 104)))" + "  (br hc ok err))" + " (block ok () (= (v val) (l.load (type val) b (i 19))) (ret v))" + " (block err () (trap (sym type)))))");
  const r5sEsc = ("(air-module m (func f ((x val) (dst val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + " (block entry ((x val) (dst val))" + "  (= (p ptr) (l.alloc (i 24) (i 6152)))" + "  (l.store (type val) p (i 8) x)" + "  (l.store (type val) p (i 16) dst)" + "  (= (b val) (l.tag p (i 1)))" + "  (= (r val) (call.rt (sym rt_b_cons) b dst))" + "  (ret r))))");
  const r9gSrc = ("(air-module m (func f ((a val) (b val)) -> (val) (attrs (effects trap div noreturn))" + " (block entry ((a val) (b val))" + "  (= (aw i64) (l.val.bits a)) (= (bw i64) (l.val.bits b))" + "  (= (au i64) (l.sar aw (i 3))) (= (bu i64) (l.sar bw (i 3)))" + "  (= (q i64) (l.sdiv au bu))" + "  (= (qs i64) (l.shl q (i 3))) (= (rv val) (l.fix.word qs)) (ret rv))))");
  const r8ncStub = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))" + " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.lt w (i 0))) (br c e1 b1))" + " (block e1 () (= (v1 val) (h.const (i -1))) (jump jn v1))" + " (block b1 () (= (c2 b1) (l.gt w (i 80))) (br c2 e2 slow))" + " (block e2 () (= (v2 val) (h.const (i -2))) (jump jn v2))" + " (block slow () (= (s val) (call.rt (sym rt_ffi_read_str) x x) (cap ffi)) (ret s))" + " (block jn ((rv val)) (ret rv))))");
  const r8ncGood = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))" + " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.le w (i 80))) (br c fast slow))" + " (block fast () (= (r val) (l.fix.word w)) (ret r))" + " (block slow () (= (s val) (call.rt (sym rt_ffi_read_str) x x) (cap ffi)) (ret s))))");
  const r7bNest = ("(air-module m (func f ((a val) (b val)) -> (val)" + " (block entry ((a val) (b val))" + "  (= (aw i64) (l.val.bits a)) (= (bw i64) (l.val.bits b))" + "  (= (c1 b1) (l.eq aw (i 8))) (= (c2 b1) (l.eq bw (i 8)))" + "  (= (vt val) (h.const t)) (= (vn val) (h.const nil))" + "  (= (s1 val) (l.select c1 vt vn)) (= (w1 i64) (l.val.bits s1))" + "  (= (s2 i64) (l.select c2 w1 (i 7)))" + "  (= (c3 b1) (l.ne s2 (i 7)))" + "  (= (r i64) (l.select c3 (i 8) (i 0))) (= (rv val) (l.fix.word r)) (ret rv))))");
  const r7bSib = ("(air-module m (func f ((x val)) -> (val)" + " (block entry ((x val)) (= (xw i64) (l.val.bits x))" + "  (= (c b1) (l.eq xw (i 8))) (= (d b1) (l.eq xw (i 16)))" + "  (= (vt val) (h.const t)) (= (vn val) (h.const nil))" + "  (= (sel val) (l.select c vt vn)) (= (sw i64) (l.val.bits sel))" + "  (= (sib i64) (l.select d (i 15) (i 7)))" + "  (= (out i64) (l.select c sw sib)) (= (test b1) (l.ne out (i 7)))" + "  (= (rv val) (l.select test vt vn)) (ret rv))))");
  const r7bSibRw = xaBeLeafRwR7b(xaBeLeafRwOfFnEx(xaBeLeafStFn(r7bSib, ""), [cons("x", "i64")], "bool", new Map()));
  const r7bSibShr = ("(air-module m (func f ((x val)) -> (val)" + " (block entry ((x val)) (= (xw i64) (l.val.bits x))" + "  (= (c b1) (l.eq xw (i 8))) (= (d b1) (l.eq xw (i 16)))" + "  (= (vt val) (h.const t)) (= (vn val) (h.const nil))" + "  (= (sel val) (l.select c vt vn)) (= (sw i64) (l.val.bits sel))" + "  (= (sib i64) (l.select d (i 15) (i 7)))" + "  (= (ext b1) (l.eq sib (i 15)))" + "  (= (out i64) (l.select c sw sib)) (= (test b1) (l.ne out (i 7)))" + "  (= (rv val) (l.select test vt vn)) (ret rv))))");
  const r7bSibShrRef = xaBeLeafRwOfFnEx(xaBeLeafStFn(r7bSibShr, ""), [cons("x", "i64")], "bool", new Map());
  const r5sBadHdr = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + " (block entry ((x val)) (= (p ptr) (l.alloc (i 24) (i 6160)))" + "  (l.store (type val) p (i 8) x) (l.store (type val) p (i 16) x)" + "  (= (b val) (l.tag p (i 5))) (= (v val) (l.load (type val) b (i 3))) (ret v))))");
  const r5uRef = xaBeLeafRwOfFnEx(
    xaBeLeafStFn(
      ("(air-module m (func f ((a val) (b val)) -> (val)" + " (block entry ((a val) (b val))" + "  (= (neg val) (h.const -4611686018427387904))" + "  (= (pos val) (h.const 18446744073709551615))" + "  (jump jn neg))" + " (block jn ((p val)) (ret p))))"),
      ""
    ),
    [cons("a", "i64"), cons("b", "i64")],
    "i64",
    new Map()
  );
  const r5uCm = mapPut(mapPut(new Map(), "a", sym("s")), "b", sym("u"));
  const ivMixF = xaBeLeafStFn(
    ("(air-module m (func f ((side b1) (d i64)) -> (i64)" + " (block entry ((side b1) (d i64)) (jump h (i 0) (i 0)))" + " (block h ((i i64) (q i64)) (= (c b1) (l.lt i (i 4))) (br c body done))" + " (block body () (br side a b))" + " (block a () (= (i1 i64) (l.add i (i 1))) (= (q1 i64) (l.add q d)) (jump h i1 q1))" + " (block b () (= (d2 i64) (l.and i (i 1))) (= (i2 i64) (l.add i (i 1))) (= (q2 i64) (l.add q d2)) (jump h i2 q2))" + " (block done () (ret q))))"),
    ""
  );
  const ivMixCfg = xaBeLeafIvCfg(ivMixF);
  const ivMixRpo = xaBeLeafIvRpo(ivMixCfg);
  const ivMixIdom = xaBeLeafIvIdom(ivMixCfg, ivMixRpo, xaBeLeafIvRpoPos(ivMixRpo, 0n, new Map()));
  const ivMixLoops = xaBeLeafIvLoops(ivMixCfg, ivMixRpo, ivMixIdom, new Map());
  const ivMixGs = ((ivMixLoops.get(((ivMixCfg.get("bidx") ?? null).get("h") ?? null)) ?? null).get("g") ?? null);
  const ivMixPs = tail(nth(2n, head(ivMixGs)));
  return [
    ["w4e-r5s-struct-sra-ok", pairp(xaBeLeafStUnify(r5sOk, [cons("x", "i64")], "i64")), true],
    [
      "w4e-r5s-escaping-alloc-declines",
      xaBeLeafStUnify(r5sEsc, [cons("x", "i64"), cons("dst", "i64")], "i64"),
      null
    ],
    [
      "w4e-r5s-bad-hdr-declines",
      xaBeLeafRwR5s(
        xaBeLeafRwOfFnEx(xaBeLeafStFn(r5sBadHdr, ""), [cons("x", "i64")], "i64", new Map()),
        "p"
      ),
      sym("fail")
    ],
    [
      "w4e-r9g-unwitnessed-sdiv-ok",
      pairp(xaBeLeafStUnify(r9gSrc, [cons("a", "i64"), cons("b", "i64")], "i64")),
      true
    ],
    ["w4e-r8nc-neg-phi-stub-declines", xaBeLeafStUnify(r8ncStub, [cons("x", "i64")], "i64"), null],
    ["w4e-r8nc-good-fastpath-ok", pairp(xaBeLeafStUnify(r8ncGood, [cons("x", "i64")], "i64")), true],
    [
      "w4e-r7b-nested-select-ok",
      pairp(xaBeLeafStUnify(r7bNest, [cons("a", "i64"), cons("b", "i64")], "i64")),
      true
    ],
    [
      "w4e-r7b-sib-sel-rewrites-arms-to-01",
      xaAirInstArgs(xaBeLeafRwDinst(r7bSibRw, "sib")),
      [[sym("var"), "d"], [sym("imm-i"), 1n], [sym("imm-i"), 0n]]
    ],
    [
      "w4e-r7b-sib-multiuse-declines",
      xaBeLeafRwBoolSelOpP(r7bSibShrRef, ["sel"], [sym("var"), "sib"], "sw"),
      null
    ],
    [
      "w4e-r5u64a-jpreds-s-into-u-declines",
      xaBeLeafRwR5u64aJpredsOkP(
        r5uRef,
        [["entry", sym("jump"), [[sym("var"), "a"]]]],
        new Map(),
        r5uCm,
        sym("u")
      ),
      null
    ],
    [
      "w4e-r5u64a-jpreds-u-into-s-declines",
      xaBeLeafRwR5u64aJpredsOkP(
        r5uRef,
        [["entry", sym("jump"), [[sym("var"), "b"]]]],
        new Map(),
        r5uCm,
        sym("s")
      ),
      null
    ],
    [
      "w4e-r5u64a-jpreds-neg-bigint-into-u-declines",
      xaBeLeafRwR5u64aJpredsOkP(
        r5uRef,
        [["entry", sym("jump"), [[sym("var"), "neg"]]]],
        new Map(),
        r5uCm,
        sym("u")
      ),
      null
    ],
    [
      "w4e-r5u64a-jpreds-uconst-into-s-declines",
      xaBeLeafRwR5u64aJpredsOkP(
        r5uRef,
        [["entry", sym("jump"), [[sym("var"), "pos"]]]],
        new Map(),
        r5uCm,
        sym("s")
      ),
      null
    ],
    [
      "w4e-r5u64a-jpreds-same-sort-ok",
      xaBeLeafRwR5u64aJpredsOkP(
        r5uRef,
        [["entry", sym("jump"), [[sym("var"), "b"]]]],
        new Map(),
        r5uCm,
        sym("u")
      ),
      true
    ],
    [
      "w4e-iv-ruleg-mixed-latch-distinct-ids",
      al_bool((!(head(nth(0n, ivMixPs)) === head(nth(1n, ivMixPs))))),
      true
    ]
  ];
}

/**
 * Wave 4E MIR verifier unit and adversarial tests: coinductive loop-invariant wwalk/zwalk, private spill-slot wwalk,
 * rax dividend-load exemption in b1, peephole-inverted `je` fallthrough in sdiv-ex, op 142 private immediate spill,
 * and 16B leaf fast-entry alignment.
 */
export function xaBeLeafStcW4eMirCases(): unknown {
  const wits = [["d1", sym("w2")]];
  const witsS = [cons("d1", cons(sym("w2"), true))];
  const loopOk = [
    [0n, ".L0"],
    [28n, 12n, 12n],
    [5n, "e", ".Lb"],
    [0n, ".Lh"],
    [1n, 11n, 12n],
    [4n, 0n, -1n],
    [163n, 2n, 2n],
    [65n, 11n, [sym("xa-div"), "d1", cons(sym("imm"), 18446744073709551615n), cons(sym("gpr"), 12n)]],
    [5n, "ne", ".Lh"],
    [21n],
    [0n, ".Lb"],
    [21n]
  ];
  const loopBad = [
    [0n, ".L0"],
    [28n, 12n, 12n],
    [5n, "e", ".Lb"],
    [0n, ".Lh"],
    [1n, 11n, 12n],
    [4n, 0n, -1n],
    [163n, 2n, 2n],
    [65n, 11n, [sym("xa-div"), "d1", cons(sym("imm"), 18446744073709551615n), cons(sym("gpr"), 12n)]],
    [12n, 12n, 1n],
    [28n, 8n, 8n],
    [5n, "ne", ".Lh"],
    [21n],
    [0n, ".Lb"],
    [21n]
  ];
  const raxOk = [
    [0n, ".L0"],
    [28n, 0n, 0n],
    [5n, "e", ".Lb"],
    [1n, 11n, 0n],
    [4n, 0n, -1n],
    [163n, 2n, 2n],
    [65n, 11n, [sym("xa-div"), "d1", cons(sym("imm"), 18446744073709551615n), cons(sym("gpr"), 0n)]],
    [21n],
    [0n, ".Lb"],
    [21n]
  ];
  const jeOk = [
    [0n, ".L0"],
    [28n, 8n, 8n],
    [5n, "e", ".Lb"],
    [1n, 0n, 7n],
    [1n, 2n, 8n],
    [1n, 11n, 2n],
    [10n, 2n, -1n],
    [5n, "ne", ".Lok"],
    [4n, 2n, -9223372036854775808n],
    [22n, 0n, 2n],
    [5n, "e", ".Lovf"],
    [0n, ".Lok"],
    [52n],
    [66n, 11n, [sym("xa-div"), "d1", cons(sym("gpr"), 0n), cons(sym("gpr"), 2n)]],
    [21n],
    [0n, ".Lovf"],
    [21n],
    [0n, ".Lb"],
    [21n]
  ];
  const jeBad = [
    [0n, ".L0"],
    [28n, 8n, 8n],
    [5n, "e", ".Lb"],
    [1n, 0n, 7n],
    [1n, 2n, 8n],
    [1n, 11n, 2n],
    [10n, 2n, -1n],
    [5n, "ne", ".Lok"],
    [4n, 2n, 0n],
    [22n, 0n, 2n],
    [5n, "e", ".Lovf"],
    [0n, ".Lok"],
    [52n],
    [66n, 11n, [sym("xa-div"), "d1", cons(sym("gpr"), 0n), cons(sym("gpr"), 2n)]],
    [21n],
    [0n, ".Lovf"],
    [21n],
    [0n, ".Lb"],
    [21n]
  ];
  const spOk = [
    [0n, ".L0"],
    [28n, 7n, 7n],
    [5n, "e", ".Lb"],
    [3n, 5n, -16n, 7n],
    [2n, 11n, 5n, -16n],
    [4n, 0n, 10n],
    [163n, 2n, 2n],
    [65n, 11n, [sym("xa-div"), "d1", cons(sym("imm"), 10n), cons(sym("mem"), -16n)]],
    [21n],
    [0n, ".Lb"],
    [21n]
  ];
  const spBad = [
    [0n, ".L0"],
    [28n, 7n, 7n],
    [5n, "e", ".Lb"],
    [3n, 5n, -16n, 7n],
    [142n, 5n, -16n, 0n],
    [2n, 11n, 5n, -16n],
    [4n, 0n, 10n],
    [163n, 2n, 2n],
    [65n, 11n, [sym("xa-div"), "d1", cons(sym("imm"), 10n), cons(sym("mem"), -16n)]],
    [21n],
    [0n, ".Lb"],
    [21n]
  ];
  const mo = [null, -48n, -8n, null];
  return [
    ["w4e-mir-loop-inv-wwalk-ok", xaBeX64LeafDivOkP(loopOk, wits, null), true],
    ["w4e-mir-loop-mutated-wwalk-rejects", xaBeX64LeafDivOkP(loopBad, wits, null), null],
    ["w4e-mir-rax-divisor-b1-ok", xaBeX64LeafDivOkP(raxOk, wits, null), true],
    ["w4e-mir-sdiv-je-fallthrough-ok", xaBeX64LeafDivOkP(jeOk, wits, null), true],
    ["w4e-mir-sdiv-je-wrong-imm-rejects", xaBeX64LeafDivOkP(jeBad, wits, null), null],
    ["w4e-mir-spill-slot-wwalk-ok", xaBeX64LeafDivOkP(spOk, wits, null), true],
    ["w4e-mir-spill-slot-clobbered-rejects", xaBeX64LeafDivOkP(spBad, wits, null), null],
    ["w4e-mir-op142-priv-spill-ok", xaBeX64LeafSpillP([142n, 5n, -40n, 800n], mo), true],
    ["w4e-mir-op142-pos-slot-rejects", xaBeX64LeafSpillP([142n, 5n, 16n, 800n], mo), null],
    ["w4e-mir-op142-pre-ok", xaBeX64LeafPreInsExP([142n, 5n, -40n, 800n], -48n, -8n), true],
    [
      "w4e-mir-op142-remap-ok",
      xaBeX64LeafRemapSpills([[142n, 5n, -40n, 800n]], -16n, null),
      [[142n, 5n, -56n, 800n]]
    ],
    [
      "w4e-mir-zwalk-sar-loop-ok",
      xaBeX64LeafDivOkP(
        [
          [0n, ".L0"],
          [28n, 7n, 7n],
          [5n, "e", ".Lb"],
          [0n, ".Lh"],
          [1n, 11n, 7n],
          [36n, 11n, 3n],
          [4n, 0n, -1n],
          [163n, 2n, 2n],
          [65n, 11n, [sym("xa-div"), "d1", cons(sym("imm"), 18446744073709551615n), cons(sym("gpr"), 11n)]],
          [11n, 7n, 16n],
          [5n, "ne", ".Lh"],
          [21n],
          [0n, ".Lb"],
          [21n]
        ],
        witsS,
        [7n]
      ),
      true
    ],
    [
      "w4e-mir-zwalk-sar-loop-unaligned-rejects",
      xaBeX64LeafDivOkP(
        [
          [0n, ".L0"],
          [28n, 7n, 7n],
          [5n, "e", ".Lb"],
          [0n, ".Lh"],
          [1n, 11n, 7n],
          [36n, 11n, 3n],
          [4n, 0n, -1n],
          [163n, 2n, 2n],
          [65n, 11n, [sym("xa-div"), "d1", cons(sym("imm"), 18446744073709551615n), cons(sym("gpr"), 11n)]],
          [11n, 7n, 1n],
          [5n, "ne", ".Lh"],
          [21n],
          [0n, ".Lb"],
          [21n]
        ],
        witsS,
        [7n]
      ),
      null
    ],
    [
      "w4e-a64-slot-partial-overlap-detected",
      xaBeA64LeafSlotWrittenP([sym("stur-x"), 0n, 29n, -20n], -16n),
      true
    ],
    [
      "w4e-a64-slot-disjoint-not-written",
      xaBeA64LeafSlotWrittenP([sym("stur-x"), 0n, 29n, -24n], -16n),
      null
    ]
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
                  xaAppendFast(
                    xaBeLeafStcW4a2R2Cases(),
                    xaAppendFast(
                      xaBeLeafStcCshCases(),
                      xaAppendFast(
                        xaBeLeafStcW4a3ClsCases(),
                        xaAppendFast(
                          xaBeLeafStcW4a3MirCases(),
                          xaAppendFast(
                            xaBeLeafStcW4a3R2Cases(),
                            xaAppendFast(
                              xaBeLeafStcW4a3R3AsmCases(),
                              xaAppendFast(
                                xaBeLeafStcW4a3R3MirCases(),
                                xaAppendFast(
                                  xaBeLeafStcW4a3R4AsmCases(),
                                  xaAppendFast(
                                    xaBeLeafStcW4cAirCases(),
                                    xaAppendFast(
                                      xaBeLeafStcW4cMirCases(),
                                      xaAppendFast(
                                        xaBeLeafStcW4dAirCases(),
                                        xaAppendFast(
                                          xaBeLeafStcW4dIvCases(),
                                          xaAppendFast(
                                            xaBeLeafStcW4dR2IvCases(),
                                            xaAppendFast(
                                              xaBeLeafStcW4dR2RwCases(),
                                              xaAppendFast(
                                                xaBeLeafStcW4dSelRpCases(),
                                                xaAppendFast(
                                                  xaBeLeafStcW4eIvCases(),
                                                  xaAppendFast(xaBeLeafStcW4eRwCases(), xaBeLeafStcW4eMirCases())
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
        )
      )
    ),
    0n
  )));
}

