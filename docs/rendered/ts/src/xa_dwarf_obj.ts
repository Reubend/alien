// [Alien pure view (ts) | 79 fns, 0 structs | 6 effectful]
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

/** Unsigned little-endian integer of `n` bytes at `off`. */
export function xaDwoRd(b: unknown, off: unknown, n: unknown): unknown {
  return xaDwoRdLoop(b, off, al_wrap((n - 1n)), 0n);
}

/** Accumulate bytes from the most significant one down. */
export function xaDwoRdLoop(b: unknown, off: unknown, k: unknown, acc: unknown): unknown {
  if ((k < 0n)) {
    return acc;
  } else {
    return xaDwoRdLoop(b, off, al_wrap((k - 1n)), al_wrap((al_wrap((acc * 256n)) + al_at(b, al_wrap((off + k))))));
  }
}

/** NUL-terminated string of `b` at `off`. */
export function xaDwoCstrAt(b: unknown, off: unknown): unknown {
  const e = stringFind(b, bytesByte(0n), off);
  return al_sub(b, off, ((e < 0n) ? al_len(b) : e));
}

/** Section header `i` as `#(name type flags addr off size link info align entsize)` (name is the shstrtab offset). */
export function xaDwoShdr(b: unknown, shoff: unknown, i: unknown): unknown {
  const h = al_wrap((shoff + al_wrap((i * 64n))));
  return [
    xaDwoRd(b, h, 4n),
    xaDwoRd(b, al_wrap((h + 4n)), 4n),
    xaDwoRd(b, al_wrap((h + 8n)), 8n),
    xaDwoRd(b, al_wrap((h + 16n)), 8n),
    xaDwoRd(b, al_wrap((h + 24n)), 8n),
    xaDwoRd(b, al_wrap((h + 32n)), 8n),
    xaDwoRd(b, al_wrap((h + 40n)), 4n),
    xaDwoRd(b, al_wrap((h + 44n)), 4n),
    xaDwoRd(b, al_wrap((h + 48n)), 8n),
    xaDwoRd(b, al_wrap((h + 56n)), 8n)
  ];
}

/** All section headers of the object, in index order. */
export function xaDwoShdrs(b: unknown, shoff: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaDwoShdrs(b, shoff, al_wrap((i + 1n)), n, cons(xaDwoShdr(b, shoff, i), acc));
  }
}

/** Contents of a section header record ("" for SHT_NOBITS). */
export function xaDwoSecData(b: unknown, h: unknown): unknown {
  if ((al_at(h, 1n) === 8n)) {
    return "";
  } else {
    return al_sub(b, al_at(h, 4n), al_wrap((al_at(h, 4n) + al_at(h, 5n))));
  }
}

/** Names of the sections, resolved through `.shstrtab`. */
export function xaDwoSecNames(b: unknown, hs: unknown, stroff: unknown, acc: unknown): unknown {
  if ((hs === null)) {
    return reverse(acc);
  } else {
    return xaDwoSecNames(b, tail(hs), stroff, cons(xaDwoCstrAt(b, al_wrap((stroff + al_at(head(hs), 0n)))), acc));
  }
}

/**
 * True when the object has exactly the ten-section layout the Alien object writer emits for x86-64 (EM_X86_64) and
 * AArch64 (EM_AARCH64), optionally followed by the Wave 4A-1 `.note.alien.leaf` leaf metadata section.
 */
export function xaDwoLayoutOkP(b: unknown, names: unknown): unknown {
  return (
    (al_len(b) >= 64n)
      ? (
        al_truthy(stringEqAt(b, 0n, (bytesByte(127n) + "ELF")))
          ? (
            (xaDwoRd(b, 16n, 2n) === 1n)
              ? (
                ((xaDwoRd(b, 18n, 2n) === 62n) || (xaDwoRd(b, 18n, 2n) === 183n))
                  ? (() => {
                    const base = [
                      "",
                      ".text",
                      ".data",
                      ".bss",
                      ".rela.text",
                      ".rela.data",
                      ".symtab",
                      ".strtab",
                      ".shstrtab",
                      ".note.GNU-stack"
                    ];
                    return (al_equal(names, base) || al_equal(names, xaAppendFast(base, [".note.alien.leaf"])));
                  })()
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Symbols of `.symtab` as `#(name info other shndx value size)` records, in index order. */
export function xaDwoSyms(st: unknown, strs: unknown, off: unknown, acc: unknown): unknown {
  if ((al_wrap((off + 24n)) > al_len(st))) {
    return reverse(acc);
  } else {
    return xaDwoSyms(st, strs, al_wrap((off + 24n)), cons(
      [
        xaDwoCstrAt(strs, xaDwoRd(st, off, 4n)),
        al_at(st, al_wrap((off + 4n))),
        al_at(st, al_wrap((off + 5n))),
        xaDwoRd(st, al_wrap((off + 6n)), 2n),
        xaDwoRd(st, al_wrap((off + 8n)), 8n),
        xaDwoRd(st, al_wrap((off + 16n)), 8n)
      ],
      acc
    ));
  }
}

/** Address -> labels map of the `.text` function symbols (jump-table landing and dot labels excluded). */
export function xaDwoCodeLabels(syms: unknown, m: unknown): unknown {
  if ((syms === null)) {
    return m;
  } else {
    const s = head(syms);
    return xaDwoCodeLabels(tail(syms), (
      (((al_at(s, 1n) & 15n) === 2n) &&
        (al_at(s, 3n) === 1n) &&
        al_truthy(xaDwFnLabelP(al_at(s, 0n))))
        ? mapPut(m, al_at(s, 4n), cons(al_at(s, 0n), (m.get(al_at(s, 4n)) ?? null)))
        : m
    ));
  }
}

/** fid -> source name map from the `xen_<fid>` name strings in `.data`. */
export function xaDwoFidNames(syms: unknown, data: unknown, m: unknown): unknown {
  if ((syms === null)) {
    return m;
  } else {
    const s = head(syms);
    const fid = (
      ((al_at(s, 3n) === 2n) && al_truthy(xaDwPrefixP(al_at(s, 0n), "xen_")))
        ? xaDwDigits(al_at(s, 0n), 4n)
        : null
    );
    return xaDwoFidNames(tail(syms), data, (
      (al_truthy(fid) && (al_at(s, 4n) < al_len(data)))
        ? mapPut(m, fid, xaDwoCstrAt(data, al_at(s, 4n)))
        : m
    ));
  }
}

/** Names of all symbols, for the lambda-owner scan. */
export function xaDwoSymNames(syms: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return acc;
  } else {
    return xaDwoSymNames(tail(syms), cons(al_at(head(syms), 0n), acc));
  }
}

/**
 * Split `xdbg_*` debug labels out of an ObjBundle's `locals` symbol list: returns `(clean-bundle . xdbg-tbl)`
 * where `xdbg-tbl` maps each `xdbg_*` label name to its `.text` offset. Non-`-g` bundles have no `xdbg_*` labels.
 */
export function xaDwoSplitXdbgLocals(locals: unknown, keep: unknown, tbl: unknown): unknown {
  if ((locals === null)) {
    return cons(reverse(keep), tbl);
  } else {
    const s = head(locals);
    const nm = xaObjSymName(s);
    if ((stringp(nm) && al_truthy(xaDwPrefixP(nm, "xdbg_")))) {
      return xaDwoSplitXdbgLocals(tail(locals), keep, mapPut(tbl, nm, xaObjSymOff(s)));
    } else {
      return xaDwoSplitXdbgLocals(tail(locals), cons(s, keep), tbl);
    }
  }
}

/** Return `(clean-bundle . xdbg-tbl)` with all `xdbg_*` symbols moved out of `bundle`'s `locals` list. */
export function xaDwoSplitXdbgBundle(bundle: unknown): unknown {
  const sp = xaDwoSplitXdbgLocals(xaObjBLocals(bundle), null, new Map());
  if ((al_len(tail(sp)) === 0n)) {
    return cons(bundle, tail(sp));
  } else {
    return cons(xaDwoSetNth(bundle, 12n, head(sp), 0n, null), tail(sp));
  }
}

/**
 * Parameter DIEs with `DW_FORM_strp` and optional `.debug_loc` / `.debug_str` relocations (`elf-rel` true for
 * ELF64/COFF, nil for Mach-O 64): returns `#(bytes st1 rels1)`.
 */
export function xaDwoParamDies(ps: unknown, tyMap: unknown, pos: unknown, elfRel: unknown, st: unknown, acc: unknown, rel: unknown): unknown {
  if ((ps === null)) {
    return [xaDwJoin(reverse(acc)), st, rel];
  } else {
    const p = head(ps);
    const sr = xaDwStrtabAdd(head(p), st);
    const ty = xaDwParamTy(p, tyMap);
    const lo = xaDwParamLoc(p);
    const hasLoc = al_bool((!(lo === null)));
    const die = (
      al_truthy(hasLoc)
        ? xaDwJoin([xaDwU8(5n), xaDwU32(head(sr)), xaDwU32(ty), xaDwU32(lo)])
        : xaDwJoin([xaDwU8(6n), xaDwU32(head(sr)), xaDwU32(ty)])
    );
    const rel0 = (al_truthy(elfRel) ? cons([al_wrap((pos + 1n)), 10n, sym("str"), head(sr)], rel) : rel);
    const rel1 = (
      (al_truthy(elfRel) && al_truthy(hasLoc))
        ? cons([al_wrap((pos + 9n)), 10n, sym("loc"), lo], rel0)
        : rel0
    );
    return xaDwoParamDies(tail(ps), tyMap, al_wrap((pos + al_len(die))), elfRel, tail(sr), cons(die, acc), rel1);
  }
}

/**
 * Local variable DIEs with `DW_FORM_strp`, optional `.debug_loc`, `.debug_str`, and `DW_TAG_lexical_block`
 * `low_pc` relocations: returns `#(bytes st1 rels1)`.
 */
export function xaDwoVarDies(vs: unknown, tyMap: unknown, pos: unknown, elfRel: unknown, mrel1: unknown, st: unknown, acc: unknown, rel: unknown): unknown {
  if ((vs === null)) {
    return [xaDwJoin(reverse(acc)), st, rel];
  } else {
    const v = head(vs);
    const sr = xaDwStrtabAdd(al_at(v, 0n), st);
    const ty0 = (tyMap.get(al_at(v, 3n)) ?? null);
    const ty = (numberp(ty0) ? ty0 : (tyMap.get("val") ?? null));
    const file = ((al_at(v, 1n) > 0n) ? al_at(v, 1n) : 1n);
    const line = ((al_at(v, 2n) > 0n) ? al_at(v, 2n) : 1n);
    const expr = al_at(v, 5n);
    const vdie = (
      stringp(expr)
        ? xaDwJoin(
          [
            xaDwU8(9n),
            xaDwU32(head(sr)),
            xaDwUleb(file),
            xaDwUleb(line),
            xaDwU32(ty),
            xaDwUleb(al_len(expr)),
            expr
          ]
        )
        : xaDwJoin([xaDwU8(8n), xaDwU32(head(sr)), xaDwUleb(file), xaDwUleb(line), xaDwU32(ty), xaDwU32(al_at(v, 4n))])
    );
    const blkP = ((al_len(v) > 8n) ? al_at(v, 6n) : null);
    const vpos = (al_truthy(blkP) ? al_wrap((pos + 13n)) : pos);
    const die = (
      al_truthy(blkP)
        ? xaDwJoin(
          [
            xaDwU8(13n),
            xaDwU64(al_at(v, 7n)),
            xaDwU32(al_wrap((al_at(v, 8n) - al_at(v, 7n)))),
            vdie,
            xaDwU8(0n)
          ]
        )
        : vdie
    );
    const rel0 = (
      al_truthy(blkP)
        ? cons(
          (
            (mrel1 === null)
              ? [al_wrap((pos + 1n)), 1n, sym("text"), al_at(v, 7n)]
              : cons(al_wrap((pos + 1n)), mrel1)
          ),
          rel
        )
        : rel
    );
    const rel1 = (al_truthy(elfRel) ? cons([al_wrap((vpos + 1n)), 10n, sym("str"), head(sr)], rel0) : rel0);
    const rel2 = (
      (al_truthy(elfRel) && (!stringp(expr)))
        ? cons([al_wrap((vpos + al_wrap((al_len(vdie) - 4n)))), 10n, sym("loc"), al_at(v, 4n)], rel1)
        : rel1
    );
    return xaDwoVarDies(tail(vs), tyMap, al_wrap((pos + al_len(die))), elfRel, mrel1, tail(sr), cons(die, acc), rel2);
  }
}

/** Mutual helper for nested `DW_TAG_inlined_subroutine` DIEs with relocations (`mrel1` non-nil for Mach-O 64). */
export function xaDwoInlDiesKids(kids: unknown, absMap: unknown, pos: unknown, mrel1: unknown, rel: unknown): unknown {
  return xaDwoInlDies(kids, absMap, pos, mrel1, null, rel);
}

/** `DW_TAG_inlined_subroutine` DIEs with `DW_AT_low_pc` relocations (ELF64 when `mrel1` is nil, Mach-O 64 otherwise). */
export function xaDwoInlDies(nodes: unknown, absMap: unknown, pos: unknown, mrel1: unknown, acc: unknown, rel: unknown): unknown {
  if ((nodes === null)) {
    return cons(xaDwJoin(reverse(acc)), rel);
  } else {
    const nd = head(nodes);
    const aoff = (absMap.get(al_at(nd, 0n)) ?? null);
    const kids = al_at(nd, 5n);
    const cf = ((al_at(nd, 1n) > 0n) ? al_at(nd, 1n) : 1n);
    const cl = ((al_at(nd, 2n) > 0n) ? al_at(nd, 2n) : 1n);
    const lo = al_at(nd, 3n);
    const hi = al_at(nd, 4n);
    if (((!numberp(aoff)) || (lo >= hi))) {
      return xaDwoInlDies(tail(nodes), absMap, pos, mrel1, acc, rel);
    } else {
      const head_2 = xaDwJoin(
        [
          xaDwU8(((kids === null) ? 11n : 12n)),
          xaDwU32(aoff),
          xaDwU64(lo),
          xaDwU32(al_wrap((hi - lo))),
          xaDwUleb(cf),
          xaDwUleb(cl)
        ]
      );
      const lp = al_wrap((pos + 5n));
      const rel1 = cons(((mrel1 === null) ? [lp, 1n, sym("text"), lo] : cons(lp, mrel1)), rel);
      const kr = (
        (kids === null)
          ? cons("", rel1)
          : xaDwoInlDiesKids(kids, absMap, al_wrap((pos + al_len(head_2))), mrel1, rel1)
      );
      const die = ((kids === null) ? head_2 : xaDwJoin([head_2, head(kr), xaDwU8(0n)]));
      return xaDwoInlDies(tail(nodes), absMap, al_wrap((pos + al_len(die))), mrel1, cons(die, acc), tail(kr));
    }
  }
}

/**
 * Subprogram DIEs of the records from DIE offset `pos` with optional children (`pm`, `vm`, `inlm`), threading
 * `.debug_str` builder `st`: returns `#(bytes-list st1 rels1)`.
 */
export function xaDwoDies(fs: unknown, pm: unknown, vm: unknown, inlm: unknown, tyMap: unknown, absMap: unknown, pos: unknown, mrel1: unknown, st: unknown, parts: unknown, rel: unknown): unknown {
  if ((fs === null)) {
    return [reverse(parts), st, rel];
  } else {
    const f = head(fs);
    const elfRel = al_bool((mrel1 === null));
    const hasLine = al_bool((al_at(f, 5n) > 0n));
    const ps = ((al_truthy(hasLine) && mapp(pm)) ? (pm.get(al_at(f, 0n)) ?? null) : null);
    const vs = ((al_truthy(hasLine) && mapp(vm)) ? (vm.get(al_at(f, 0n)) ?? null) : null);
    const inls = ((al_truthy(hasLine) && mapp(inlm)) ? (inlm.get(al_at(f, 0n)) ?? null) : null);
    const lp = al_wrap((5n + (
      al_truthy(hasLine)
        ? al_wrap((al_len(xaDwUleb(al_at(f, 4n))) + al_len(xaDwUleb(al_at(f, 5n)))))
        : 0n
    )));
    const r0 = cons(
      (
        al_truthy(elfRel)
          ? [al_wrap((pos + lp)), 1n, sym("text"), al_at(f, 0n)]
          : cons(al_wrap((pos + lp)), mrel1)
      ),
      rel
    );
    if (((ps === null) && (vs === null) && (inls === null))) {
      const dr = xaDwSubprogramDie(f, st);
      const die = head(dr);
      const r1 = (
        al_truthy(elfRel)
          ? cons([al_wrap((pos + 1n)), 10n, sym("str"), xaDwoRd(die, 1n, 4n)], r0)
          : r0
      );
      return xaDwoDies(tail(fs), pm, vm, inlm, tyMap, absMap, al_wrap((pos + al_len(die))), mrel1, tail(dr), cons(die, parts), r1);
    } else {
      const sr = xaDwStrtabAdd(al_at(f, 2n), st);
      const hdr = xaDwJoin(
        [
          xaDwU8(4n),
          xaDwU32(head(sr)),
          xaDwUleb(al_at(f, 4n)),
          xaDwUleb(al_at(f, 5n)),
          xaDwU64(al_at(f, 0n)),
          xaDwU32(al_wrap((al_at(f, 1n) - al_at(f, 0n)))),
          xaDwU8(1n),
          xaDwU8(156n)
        ]
      );
      const r1 = (al_truthy(elfRel) ? cons([al_wrap((pos + 1n)), 10n, sym("str"), head(sr)], r0) : r0);
      const p1 = al_wrap((pos + al_len(hdr)));
      const pr = ((ps === null) ? ["", tail(sr), r1] : xaDwoParamDies(ps, tyMap, p1, elfRel, tail(sr), null, r1));
      const p2 = al_wrap((p1 + al_len(al_at(pr, 0n))));
      const vs1 = ((vs === null) ? null : xaDwFilterVarBlocks(vs, xaDwInlRanges(inls, null), null));
      const vr = (
        (vs1 === null)
          ? ["", al_at(pr, 1n), al_at(pr, 2n)]
          : xaDwoVarDies(vs1, tyMap, p2, elfRel, mrel1, al_at(pr, 1n), null, al_at(pr, 2n))
      );
      const p3 = al_wrap((p2 + al_len(al_at(vr, 0n))));
      const ir = (
        (inls === null)
          ? cons("", al_at(vr, 2n))
          : xaDwoInlDies(inls, absMap, p3, mrel1, null, al_at(vr, 2n))
      );
      const die = xaDwJoin([hdr, al_at(pr, 0n), al_at(vr, 0n), head(ir), xaDwU8(0n)]);
      return xaDwoDies(tail(fs), pm, vm, inlm, tyMap, absMap, al_wrap((pos + al_len(die))), mrel1, al_at(vr, 1n), cons(die, parts), tail(ir));
    }
  }
}

/**
 * One compile unit at `.debug_info` offset `base`, threading `.debug_str` builder `st`: returns `#(bytes st1 relocs)`,
 * with relocations for the abbreviation offset, CU strings, CU base address, range list, line program, and optional
 * params/locals/inlines/structs (`uext`).
 */
export function xaDwoCuInfo(fs: unknown, name: unknown, compDir: unknown, rangesOff: unknown, lineOff: unknown, base: unknown, uext: unknown, st: unknown): unknown {
  const sp0 = xaDwStrtabAdd(xaDwProducer(), st);
  const sp1 = xaDwStrtabAdd(name, tail(sp0));
  const sp2 = xaDwStrtabAdd(compDir, tail(sp1));
  const cuBase = al_wrap((base + 11n));
  const lowpc = al_wrap((cuBase + 15n));
  const cu = xaDwJoin(
    [
      xaDwU8(1n),
      xaDwU32(head(sp0)),
      xaDwU16(xaDwLang()),
      xaDwU32(head(sp1)),
      xaDwU32(head(sp2)),
      xaDwU64(0n),
      xaDwU32(rangesOff),
      xaDwU32(lineOff)
    ]
  );
  const pm = (vecp(uext) ? al_at(uext, 0n) : null);
  const vm = (vecp(uext) ? al_at(uext, 1n) : null);
  const inlm = (vecp(uext) ? al_at(uext, 2n) : null);
  const lmap = (vecp(uext) ? al_at(uext, 3n) : null);
  const structs = ((vecp(uext) && (al_len(uext) > 6n)) ? al_at(uext, 6n) : null);
  const off0 = al_wrap((cuBase + al_len(cu)));
  const cuOff0 = al_wrap((11n + al_len(cu)));
  const needBt = (
    al_bool((!(structs === null))) ||
    ((mapp(pm) && al_bool((al_len(pm) > 0n))) || (mapp(vm) && al_bool((al_len(vm) > 0n))))
  );
  const bt = (
    al_truthy(needBt)
      ? xaDwBaseTypesSt(cuOff0, off0, tail(sp2), true, null)
      : ["", new Map(), tail(sp2), null]
  );
  const btLen = al_len(al_at(bt, 0n));
  const cuOff1 = al_wrap((cuOff0 + btLen));
  const off1 = al_wrap((off0 + btLen));
  const stTy = (
    (structs === null)
      ? ["", al_at(bt, 1n), al_at(bt, 2n), al_at(bt, 3n)]
      : xaDwStructTypesSt(
        structs,
        al_at(bt, 1n),
        cuOff1,
        off1,
        8n,
        al_at(bt, 2n),
        true,
        al_at(bt, 3n),
        null
      )
  );
  const stLen = al_len(al_at(stTy, 0n));
  const cuOff2 = al_wrap((cuOff1 + stLen));
  const off2 = al_wrap((off1 + stLen));
  const callees = (
    (mapp(inlm) && (al_len(inlm) > 0n))
      ? xaDwAllInlCallees(xaDwcIsort(mapKeys(inlm)), inlm, new Map(), null)
      : null
  );
  const ab = (
    (callees === null)
      ? ["", new Map(), al_at(stTy, 2n), al_at(stTy, 3n)]
      : xaDwAbstractSubsSt(
        callees,
        lmap,
        cuOff2,
        off2,
        al_at(stTy, 2n),
        true,
        al_at(stTy, 3n),
        null,
        new Map()
      )
  );
  const dies = xaDwoDies(fs, pm, vm, inlm, al_at(stTy, 1n), al_at(ab, 1n), al_wrap((off2 + al_len(al_at(ab, 0n)))), null, al_at(ab, 2n), null, al_at(ab, 3n));
  const body = xaDwJoin(
    cons(
      cu,
      cons(
        al_at(bt, 0n),
        cons(al_at(stTy, 0n), cons(al_at(ab, 0n), append(al_at(dies, 0n), [xaDwU8(0n)])))
      )
    )
  );
  const hdr = xaDwJoin([xaDwU16(4n), xaDwU32(0n), xaDwU8(8n)]);
  const headRels = [
    [al_wrap((base + 6n)), 10n, sym("abbrev"), 0n],
    [al_wrap((cuBase + 1n)), 10n, sym("str"), head(sp0)],
    [al_wrap((cuBase + 7n)), 10n, sym("str"), head(sp1)],
    [al_wrap((cuBase + 11n)), 10n, sym("str"), head(sp2)],
    [lowpc, 1n, sym("text"), 0n],
    [al_wrap((lowpc + 8n)), 10n, sym("ranges"), rangesOff],
    [al_wrap((lowpc + 12n)), 10n, sym("line"), lineOff]
  ];
  return [
    xaDwJoin([xaDwU32(al_wrap((al_len(hdr) + al_len(body)))), hdr, body]),
    al_at(dies, 1n),
    append(headRels, al_at(dies, 2n))
  ];
}

/** One compile unit at `.debug_info` offset `base` with optional parameter map `pm`. */
export function xaDwoCuInfoPm(fs: unknown, name: unknown, compDir: unknown, rangesOff: unknown, lineOff: unknown, base: unknown, pm: unknown): unknown {
  const r = xaDwoCuInfo(fs, name, compDir, rangesOff, lineOff, base, ((pm === null) ? null : [pm, null, null, null, "", null, null]), xaDwStrtabNew());
  return cons(al_at(r, 0n), al_at(r, 2n));
}

/**
 * Line-program rows with relocations: like `xa-dw-line-rows`, tracking byte position `pos` so every sequence
 * start's address operand gets a `.text` relocation, and emitting statement rows `ss` when present.
 */
export function xaDwoLineRows(fs: unknown, ss: unknown, st: unknown, pos: unknown, acc: unknown, rel: unknown): unknown {
  if (((fs === null) && (st === null))) {
    return cons(acc, rel);
  } else if (((fs === null) ||
    (al_at(head(fs), 5n) === 0n) ||
    (pairp(st) && (!(nth(3n, st) === al_at(head(fs), 0n)))))) {
    if ((st === null)) {
      return xaDwoLineRows(tail(fs), ss, null, pos, acc, rel);
    } else {
      const c = xaDwLineClose(st);
      return xaDwoLineRows(fs, ss, null, al_wrap((pos + al_len(c))), cons(c, acc), rel);
    }
  } else {
    const f = head(fs);
    const row = xaDwLineRow(f, st);
    const rel1 = ((st === null) ? cons([al_wrap((pos + 3n)), 1n, sym("text"), al_at(f, 0n)], rel) : rel);
    const pos1 = al_wrap((pos + al_len(row)));
    const st1 = [al_at(f, 0n), al_at(f, 4n), al_at(f, 5n), al_at(f, 1n)];
    const sr = (
      (ss === null)
        ? [null, st1, null]
        : xaDwStmtRows(xaDwRowsFrom(ss, al_wrap((al_at(f, 0n) + 1n))), al_at(f, 1n), st1, null)
    );
    const sbytes = ((nth(2n, sr) === null) ? "" : xaDwJoin(reverse(nth(2n, sr))));
    return xaDwoLineRows(tail(fs), head(sr), head(tail(sr)), al_wrap((pos1 + al_len(sbytes))), ((al_len(sbytes) > 0n) ? cons(sbytes, cons(row, acc)) : cons(row, acc)), rel1);
  }
}

/** One line program at `.debug_line` offset `base` (the `xa-dw-line` layout): `(bytes . relocs)`. */
export function xaDwoLine(fs: unknown, paths: unknown, ss: unknown, base: unknown): unknown {
  const fixed = xaDwcBytes(reverse([1n, 1n, 1n, 251n, 14n, 13n, 0n, 1n, 1n, 1n, 1n, 0n, 0n, 0n, 1n, 0n, 0n, 1n, 0n]));
  const hrest = (fixed + xaDwLineFiles(paths, null));
  const rows = xaDwoLineRows(fs, ss, null, al_wrap((al_wrap((base + 10n)) + al_len(hrest))), null, null);
  const prog = xaDwJoin(reverse(head(rows)));
  const afterLen = xaDwJoin([xaDwU16(4n), xaDwU32(al_len(hrest)), hrest, prog]);
  return cons((xaDwU32(al_len(afterLen)) + afterLen), tail(rows));
}

/** One `.debug_aranges` set at offset `base` for the CU at `.debug_info` offset `cu-off`: `(bytes . relocs)`. */
export function xaDwoAranges(runs: unknown, cuOff: unknown, base: unknown): unknown {
  return cons(
    xaDwAranges(runs, cuOff),
    cons(
      [al_wrap((base + 6n)), 10n, sym("info"), cuOff],
      xaDwoArangesRel(runs, al_wrap((base + 16n)), null)
    )
  );
}

/** `.text` relocations of the aranges tuple addresses from offset `pos`. */
export function xaDwoArangesRel(runs: unknown, pos: unknown, acc: unknown): unknown {
  if ((runs === null)) {
    return acc;
  } else {
    return xaDwoArangesRel(tail(runs), al_wrap((pos + 16n)), cons([pos, 1n, sym("text"), head(head(runs))], acc));
  }
}

/**
 * Relocations of `.debug_frame` from the builder's `(field-offset . code-offset)` list: each FDE's CIE pointer
 * (into `.debug_frame`) and initial location (into `.text`).
 */
export function xaDwoFrameRel(locs: unknown, acc: unknown): unknown {
  if ((locs === null)) {
    return acc;
  } else {
    const l = head(locs);
    return xaDwoFrameRel(tail(locs), cons(
      [al_wrap((head(l) - 4n)), 10n, sym("frame"), 0n],
      cons([head(l), 1n, sym("text"), tail(l)], acc)
    ));
  }
}

/**
 * The DWARF sections of the program CU (`ufs`, `usrcs`, `comp-dir`) and the runtime CU (`rfs`, `rsrcs`,
 * `rt-comp-dir`) with their relocations: `#(info info-rel line line-rel ranges aranges aranges-rel)`.
 * Byte-string half of a `(bytes . relocs)` pair, narrowed for XAO1 unit compilation.
 */
export function xaDwoBytes(p: unknown): unknown {
  const s = head(p);
  if (stringp(s)) {
    return s;
  } else {
    return "";
  }
}

export function xaDwoDebugSections(ufs: unknown, uss: unknown, uext: unknown, usrcs: unknown, rfs: unknown, rsrcs: unknown, compDir: unknown, rtCompDir: unknown): unknown {
  const l1 = xaDwoLine(ufs, usrcs, uss, 0n);
  const l1b = xaDwoBytes(l1);
  const l2 = xaDwoLine(rfs, rsrcs, null, al_len(l1b));
  const uRuns = xaDwoRelRuns(ufs);
  const rRuns = xaDwoRelRuns(rfs);
  const rg1 = xaDwRanges(uRuns, null);
  const i1 = xaDwoCuInfo(ufs, ((usrcs === null) ? "<unknown>" : head(usrcs)), compDir, 0n, 0n, 0n, uext, xaDwStrtabNew());
  const i1b = al_at(i1, 0n);
  const i2 = xaDwoCuInfo(rfs, "<alien-runtime>", rtCompDir, al_len(rg1), al_len(l1b), al_len(i1b), null, al_at(i1, 1n));
  const irels = append(al_at(i1, 2n), al_at(i2, 2n));
  const a1 = xaDwoAranges(xaDwRuns(ufs, 0n, null, null), 0n, 0n);
  const a1b = xaDwoBytes(a1);
  const a2 = xaDwoAranges(xaDwRuns(rfs, 0n, null, null), al_len(i1b), al_len(a1b));
  return [
    xaDwoZero((i1b + al_at(i2, 0n)), irels),
    irels,
    xaDwoZero((l1b + xaDwoBytes(l2)), append(tail(l1), tail(l2))),
    append(tail(l1), tail(l2)),
    (rg1 + xaDwRanges(rRuns, null)),
    xaDwoZero((a1b + xaDwoBytes(a2)), append(tail(a1), tail(a2))),
    append(tail(a1), tail(a2)),
    (vecp(uext) ? al_at(uext, 4n) : ""),
    xaDwStrtabBytes(al_at(i2, 1n))
  ];
}

/**
 * Bytes of `s` with every relocated field zeroed (8 bytes for R_X86_64_64, 4 for R_X86_64_32): the value lives in
 * the RELA addend only, as assemblers write it, so linkers that add the field's contents to the addend agree with
 * those that do not.
 */
export function xaDwoZero(s: unknown, rels: unknown): unknown {
  const m = xaDwoFieldMap(rels, new Map());
  return xaDwoZeroLoop(s, xaDwcIsort(mapKeys(m)), m, 0n, null);
}

/** Offset -> field size map of relocations. */
export function xaDwoFieldMap(rels: unknown, m: unknown): unknown {
  if ((rels === null)) {
    return m;
  } else {
    return xaDwoFieldMap(tail(rels), mapPut(m, nth(0n, head(rels)), ((nth(1n, head(rels)) === 1n) ? 8n : 4n)));
  }
}

/** Copy `s` from `pos`, replacing the field at each ascending offset of `offs` with zeros. */
export function xaDwoZeroLoop(s: unknown, offs: unknown, m: unknown, pos: unknown, acc: unknown): unknown {
  if ((offs === null)) {
    return xaDwJoin(reverse(cons(al_sub(s, pos, al_len(s)), acc)));
  } else {
    const o = head(offs);
    return xaDwoZeroLoop(s, tail(offs), m, al_wrap((o + (m.get(o) ?? null))), cons(xaDwZeros((m.get(o) ?? null)), cons(al_sub(s, pos, o), acc)));
  }
}

/** Range-list runs of the records: absolute `.text` offsets, which are relative to the CU base (`.text` + 0). */
export function xaDwoRelRuns(fs: unknown): unknown {
  return xaDwRuns(fs, 0n, null, null);
}

/** New index of the object's symbol `i`. */
export function xaDwoSymIndex(i: unknown): unknown {
  if ((i < 1n)) {
    return i;
  } else if ((i < 4n)) {
    return al_wrap((i + 1n));
  } else {
    return al_wrap((i + 8n));
  }
}

/** Symbol index of a relocation target key. */
export function xaDwoTargetSym(k: unknown): unknown {
  if (al_eq(k, sym("text"))) {
    return 2n;
  } else if (al_eq(k, sym("abbrev"))) {
    return 5n;
  } else if (al_eq(k, sym("info"))) {
    return 6n;
  } else if (al_eq(k, sym("line"))) {
    return 7n;
  } else if (al_eq(k, sym("ranges"))) {
    return 8n;
  } else if (al_eq(k, sym("frame"))) {
    return 9n;
  } else if (al_eq(k, sym("loc"))) {
    return 10n;
  } else {
    return 11n;
  }
}

/**
 * `.rela` bytes of relocations `(offset type target addend)`, type 1 (64-bit absolute), 2 (32-bit PC-relative),
 * or 10 (32-bit absolute), written as R_X86_64_64/PC32/32, or R_AARCH64_ABS64/PREL32/ABS32 (257/261/258) when `a64`.
 */
export function xaDwoRela(rels: unknown, acc: unknown, a64: unknown): unknown {
  if ((rels === null)) {
    return xaDwJoin(reverse(acc));
  } else {
    const r = head(rels);
    const rt = nth(1n, r);
    const ty = (al_truthy(a64) ? ((rt === 1n) ? 257n : ((rt === 2n) ? 261n : 258n)) : rt);
    return xaDwoRela(tail(rels), cons(
      xaDwJoin([xaDwU64(nth(0n, r)), xaDwU32(ty), xaDwU32(xaDwoTargetSym(nth(2n, r))), xaDwU64(nth(3n, r))]),
      acc
    ), a64);
  }
}

/** Existing `.rela` bytes with every symbol index renumbered by `xa-dwo-sym-index`. */
export function xaDwoShiftRela(r: unknown, off: unknown, acc: unknown): unknown {
  if ((al_wrap((off + 24n)) > al_len(r))) {
    return xaDwJoin(reverse(acc));
  } else {
    const sym_2 = xaDwoRd(r, al_wrap((off + 12n)), 4n);
    return xaDwoShiftRela(r, al_wrap((off + 24n)), cons(
      xaDwJoin(
        [
          al_sub(r, off, al_wrap((off + 12n))),
          xaDwU32(xaDwoSymIndex(sym_2)),
          al_sub(r, al_wrap((off + 16n)), al_wrap((off + 24n)))
        ]
      ),
      acc
    ));
  }
}

/**
 * Source name for a local `xfn_*` function symbol (nil to keep the name): the record at its address when that
 * record is user code.
 */
export function xaDwoNewName(s: unknown, recs: unknown): unknown {
  if ((((al_at(s, 1n) & 15n) === 2n) &&
    ((al_at(s, 1n) >> 4n) === 0n) &&
    al_truthy(xaDwPrefixP(al_at(s, 0n), "xfn")))) {
    const f = (recs.get(al_at(s, 4n)) ?? null);
    if ((al_truthy(f) && al_truthy(al_at(f, 3n)))) {
      return al_at(f, 2n);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * New `.symtab` and `.strtab`: the null symbol, an STT_FILE symbol named `file`, the three section symbols, the
 * seven debug section symbols (including `.debug_str`), then the object's other symbols (local `xfn_*` functions
 * renamed). Names are appended to the original `.strtab`.
 */
export function xaDwoSymtab(st: unknown, strs: unknown, syms: unknown, recs: unknown, file: unknown): unknown {
  const sec = ((shndx) => {
    return xaDwJoin([xaDwU32(0n), xaDwU8(3n), xaDwU8(0n), xaDwU16(shndx), xaDwU64(0n), xaDwU64(0n)]);
  });
  const fsym = xaDwJoin([xaDwU32(al_len(strs)), xaDwU8(4n), xaDwU8(0n), xaDwU16(65521n), xaDwU64(0n), xaDwU64(0n)]);
  const head_2 = xaDwJoin(
    [
      al_sub(st, 0n, 24n),
      fsym,
      al_sub(st, 24n, 96n),
      sec(10n),
      sec(11n),
      sec(13n),
      sec(15n),
      sec(18n),
      sec(20n),
      sec(21n)
    ]
  );
  const spos = al_wrap((al_wrap((al_len(strs) + al_len(file))) + 1n));
  const rest = xaDwoSymtabRest(st, tail(tail(tail(tail(syms)))), 96n, recs, spos, null, null);
  return cons((head_2 + head(rest)), xaDwJoin([strs, xaDwCstr(file), tail(rest)]));
}

/** Copy symbol entries from offset `off`, renaming user functions with names appended at `.strtab` offset `spos`. */
export function xaDwoSymtabRest(st: unknown, syms: unknown, off: unknown, recs: unknown, spos: unknown, parts: unknown, names: unknown): unknown {
  if ((syms === null)) {
    return cons(xaDwJoin(reverse(parts)), xaDwJoin(reverse(names)));
  } else {
    const nn = xaDwoNewName(head(syms), recs);
    const ent = al_sub(st, off, al_wrap((off + 24n)));
    if ((nn === null)) {
      return xaDwoSymtabRest(st, tail(syms), al_wrap((off + 24n)), recs, spos, cons(ent, parts), names);
    } else {
      return xaDwoSymtabRest(st, tail(syms), al_wrap((off + 24n)), recs, al_wrap((al_wrap((spos + al_len(nn))) + 1n)), cons((xaDwU32(spos) + al_sub(ent, 4n, 24n)), parts), cons(xaDwCstr(nn), names));
    }
  }
}

/** Address -> record map of the function records. */
export function xaDwoRecMap(fs: unknown, m: unknown): unknown {
  if ((fs === null)) {
    return m;
  } else {
    return xaDwoRecMap(tail(fs), mapPut(m, al_at(head(fs), 0n), head(fs)));
  }
}

/** The original section `h` (named `nm`) as a section record carrying data `d` (nil for SHT_NOBITS). */
export function xaDwoKeep(h: unknown, nm: unknown, d: unknown): unknown {
  return xaDwSec(
    nm,
    al_at(h, 1n),
    al_at(h, 2n),
    al_at(h, 3n),
    0n,
    al_at(h, 5n),
    al_at(h, 6n),
    al_at(h, 7n),
    al_at(h, 8n),
    al_at(h, 9n),
    d
  );
}

/** Section records of the rewritten object (`.shstrtab` data filled in by `xa-dwo-assemble`). */
export function xaDwoSections(b: unknown, hs: unknown, names: unknown, dw: unknown, frames: unknown, frel: unknown, eh: unknown, ehrel: unknown, symtab: unknown, a64: unknown): unknown {
  const h = ((i) => {
    return nth(i, hs);
  });
  const d = ((i) => {
    return xaDwoSecData(b, nth(i, hs));
  });
  return xaBeLeafDropNils(
    [
      xaDwSec("", 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, null),
      xaDwoKeep(h(1n), ".text", d(1n)),
      xaDwoKeep(h(2n), ".data", d(2n)),
      xaDwoKeep(h(3n), ".bss", null),
      xaDwoKeep(h(4n), ".rela.text", xaDwoShiftRela(d(4n), 0n, null)),
      xaDwoKeep(h(5n), ".rela.data", xaDwoShiftRela(d(5n), 0n, null)),
      xaDwSec(".symtab", 2n, 0n, 0n, 0n, 0n, 7n, al_wrap((al_at(h(6n), 7n) + 8n)), 8n, 24n, head(symtab)),
      xaDwSec(".strtab", 3n, 0n, 0n, 0n, 0n, 0n, 0n, 1n, 0n, tail(symtab)),
      xaDwSec(".shstrtab", 3n, 0n, 0n, 0n, 0n, 0n, 0n, 1n, 0n, ""),
      xaDwoKeep(h(9n), ".note.GNU-stack", ""),
      xaDwSec(".debug_abbrev", 1n, 0n, 0n, 0n, 0n, 0n, 0n, 1n, 0n, xaDwAbbrev()),
      xaDwSec(".debug_info", 1n, 0n, 0n, 0n, 0n, 0n, 0n, 1n, 0n, al_at(dw, 0n)),
      xaDwSec(
        ".rela.debug_info",
        4n,
        64n,
        0n,
        0n,
        0n,
        6n,
        11n,
        8n,
        24n,
        xaDwoRela(al_at(dw, 1n), null, a64)
      ),
      xaDwSec(".debug_line", 1n, 0n, 0n, 0n, 0n, 0n, 0n, 1n, 0n, al_at(dw, 2n)),
      xaDwSec(
        ".rela.debug_line",
        4n,
        64n,
        0n,
        0n,
        0n,
        6n,
        13n,
        8n,
        24n,
        xaDwoRela(al_at(dw, 3n), null, a64)
      ),
      xaDwSec(".debug_ranges", 1n, 0n, 0n, 0n, 0n, 0n, 0n, 1n, 0n, al_at(dw, 4n)),
      xaDwSec(".debug_aranges", 1n, 0n, 0n, 0n, 0n, 0n, 0n, 1n, 0n, al_at(dw, 5n)),
      xaDwSec(
        ".rela.debug_aranges",
        4n,
        64n,
        0n,
        0n,
        0n,
        6n,
        16n,
        8n,
        24n,
        xaDwoRela(al_at(dw, 6n), null, a64)
      ),
      xaDwSec(".debug_frame", 1n, 0n, 0n, 0n, 0n, 0n, 0n, 8n, 0n, frames),
      xaDwSec(".rela.debug_frame", 4n, 64n, 0n, 0n, 0n, 6n, 18n, 8n, 24n, xaDwoRela(frel, null, a64)),
      xaDwSec(".debug_loc", 1n, 0n, 0n, 0n, 0n, 0n, 0n, 1n, 0n, al_at(dw, 7n)),
      xaDwSec(".debug_str", 1n, 48n, 0n, 0n, 0n, 0n, 0n, 1n, 1n, al_at(dw, 8n)),
      xaDwSec(".eh_frame", (al_truthy(a64) ? 1n : 1879048193n), 2n, 0n, 0n, 0n, 0n, 0n, 8n, 0n, eh),
      xaDwSec(".rela.eh_frame", 4n, 64n, 0n, 0n, 0n, 6n, 22n, 8n, 24n, xaDwoRela(ehrel, null, a64)),
      ((xaListLen(hs) === 11n) ? xaDwoKeep(h(10n), ".note.alien.leaf", d(10n)) : null)
    ],
    null
  );
}

/**
 * Lay the sections out after the original ELF header `ehdr`, put `.bss` right after `.data`, append the section
 * header table and point the header at it.
 */
export function xaDwoAssemble(ehdr: unknown, secs0: unknown): unknown {
  const names = xaDwShstrtab(secs0, 0n, null, null);
  const secs1 = xaDwoSetNth(secs0, 8n, xaDwSetData(nth(8n, secs0), head(names)), 0n, null);
  const pl = xaDwPlace(secs1, 64n, null, null);
  const data = nth(2n, tail(pl));
  const bss = nth(3n, tail(pl));
  const secs2 = xaDwoSetNth(tail(pl), 3n, xaDwSec(
    al_at(bss, 0n),
    al_at(bss, 1n),
    al_at(bss, 2n),
    al_at(bss, 3n),
    al_wrap((al_at(data, 4n) + al_at(data, 5n))),
    al_at(bss, 5n),
    al_at(bss, 6n),
    al_at(bss, 7n),
    al_at(bss, 8n),
    al_at(bss, 9n),
    null
  ), 0n, null);
  const endpos = al_wrap((64n + al_len(head(pl))));
  const pad = xaDwPad(endpos, 8n);
  const shoff = al_wrap((endpos + al_len(pad)));
  return xaDwJoin([xaDwPatchEhdrN(ehdr, shoff, al_len(secs2), 8n), head(pl), pad, xaDwShdrs(secs2, tail(names), null)]);
}

/** List `xs` with element `n` replaced by `v`. */
export function xaDwoSetNth(xs: unknown, n: unknown, v: unknown, i: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaDwoSetNth(tail(xs), n, v, al_wrap((i + 1n)), cons(((i === n) ? v : head(xs)), acc));
  }
}

/** ELF header bytes with e_shoff, e_shnum and e_shstrndx replaced (e_shentsize kept). */
export function xaDwPatchEhdrN(h: unknown, shoff: unknown, shnum: unknown, shstrndx: unknown): unknown {
  return xaDwJoin([al_sub(h, 0n, 40n), xaDwU64(shoff), al_sub(h, 48n, 60n), xaDwU16(shnum), xaDwU16(shstrndx)]);
}

/**
 * Build `uext` (`#(pm vm inlm lmap loc-bytes loc-rels structs)`) and statement rows `uss` for an object when
 * `extra` (`#(tbl dctx funs ftypes)`) is provided; returns `(uss . uext)`.
 */
export function xaDwoBuildExtra(ufs: unknown, text: unknown, sc: unknown, extra: unknown, a64: unknown, rel1: unknown, structs: unknown): unknown {
  if ((!vecp(extra))) {
    if ((structs === null)) {
      return cons(null, null);
    } else {
      return cons(null, [new Map(), new Map(), new Map(), al_at(sc, 0n), "", null, structs]);
    }
  } else {
    const tbl = al_at(extra, 0n);
    const dctx = al_at(extra, 1n);
    const funs = al_at(extra, 2n);
    const ftypes = al_at(extra, 3n);
    const tsz = al_len(text);
    const uss = (mapp(tbl) ? xaDwsLabelRows(tbl, 0n, tsz) : null);
    const inlMap = (
      (vecp(dctx) && (al_len(dctx) > 3n) && vecp(al_at(dctx, 3n)))
        ? al_at(al_at(dctx, 3n), 1n)
        : null
    );
    const fnLocs = ((vecp(dctx) && (al_len(dctx) > 4n)) ? al_at(dctx, 4n) : null);
    const vstarts = (mapp(tbl) ? xaDwsVarStarts(mapKeys(tbl), tbl, 0n, tsz, new Map()) : new Map());
    const jts = (mapp(tbl) ? xaDwlJtAddrs(mapKeys(tbl), tbl, 0n, tsz, null) : null);
    const inlm = (mapp(tbl) ? xaDwsInlineSpans(tbl, inlMap, ufs, 0n, tsz) : new Map());
    const va = xaDwlCuAll(
      ufs,
      funs,
      ftypes,
      text,
      0n,
      fnLocs,
      vstarts,
      jts,
      a64,
      rel1,
      new Map(),
      new Map(),
      0n,
      null,
      null
    );
    return cons(
      uss,
      [al_at(va, 0n), al_at(va, 1n), inlm, al_at(sc, 0n), al_at(va, 2n), al_at(va, 3n), structs]
    );
  }
}

/**
 * Add DWARF debug info, CFI and source-named symbols to the x86-64/AArch64 ELF object or Apple Mach-O 64 object `b`,
 * with optional in-memory `extra` (`#(tbl dctx funs ftypes)`) for statement lines, params, locals and inlined frames.
 */
/** @caps (!fs-ro !try) */
export function xaDwarfObjAddExt(b: unknown, dbg: unknown, extra: unknown): unknown {
  if (((al_len(b) >= 32n) && (xaDwoRd(b, 0n, 4n) === 4277009103n))) {
    return xaDwarfObjMachoAddExt(b, dbg, null, extra);
  } else {
    const shoff = xaDwoRd(b, 40n, 8n);
    const hs = xaDwoShdrs(b, shoff, 0n, xaDwoRd(b, 60n, 2n), null);
    const names = xaDwoSecNames(b, hs, al_at(nth(xaDwoRd(b, 62n, 2n), hs), 4n), null);
    if ((!(al_truthy(xaDwoLayoutOkP(b, names))))) {
      throw new Error("-g: debug info supports the x86-64/AArch64 ELF and Apple Mach-O 64 objects of the Alien object writer only");
    } else {
      return xaDwoAddChecked(b, hs, dbg, al_bool((xaDwoRd(b, 18n, 2n) === 183n)), extra);
    }
  }
}

/** Add DWARF debug info, CFI and source-named symbols to the x86-64/AArch64 ELF object or Apple Mach-O 64 object `b`. */
/** @caps (!fs-ro !try) */
export function xaDwarfObjAdd(b: unknown, dbg: unknown): unknown {
  return xaDwarfObjAddExt(b, dbg, null);
}

/**
 * `xa-dwarf-obj-add` once the layout is known (`a64` for an AArch64 object): function model, CFI, DWARF, symbol
 * table and the rewritten object.
 */
/** @caps (!fs-ro !try) */
export function xaDwoAddChecked(b: unknown, hs: unknown, dbg: unknown, a64: unknown, extra: unknown): unknown {
  const text = xaDwoSecData(b, nth(1n, hs));
  const data = xaDwoSecData(b, nth(2n, hs));
  const st = xaDwoSecData(b, nth(6n, hs));
  const strs = xaDwoSecData(b, nth(7n, hs));
  const syms = xaDwoSyms(st, strs, 0n, null);
  const lmap = xaDwoCodeLabels(syms, new Map());
  const usrcs = nth(1n, dbg);
  const rsrcs = nth(2n, dbg);
  const sc = xaDwScanSources(usrcs);
  const ctx = [
    lmap,
    xaDwoFidNames(syms, data, new Map()),
    xaDwLamOwners(xaDwoSymNames(syms, null), new Map()),
    al_at(sc, 0n),
    al_at(sc, 1n),
    xaDwScanRtSources(rsrcs, 1n, new Map(), a64),
    al_wrap((al_len(rsrcs) + 1n))
  ];
  const fs = xaDwFillLines(xaDwFnRecords(xaDwcIsort(mapKeys(lmap)), al_len(text), ctx, null), al_at(sc, 2n));
  const recs = xaBeLeafExtraRecs(extra);
  const cf = xaBeLeafCfiFuncs(xaDwCfiFuncs(fs, 0n, null), recs, null);
  const fr = xaDwDebugFrame(text, 0n, cf, a64);
  const frel = xaDwoFrameRel(al_at(fr, 3n), null);
  const eh = xaDwEhFrame(text, cf, a64);
  const disp = xaDwDisplay(dbg);
  const ufs = xaDwFilterUser(fs, true, null);
  const ex = xaDwoBuildExtra(ufs, text, sc, extra, a64, null, xaDwScanStructs(usrcs));
  const dw = xaDwoDebugSections(ufs, head(ex), tail(ex), al_at(disp, 1n), xaDwFilterUser(fs, null, null), append(al_at(disp, 3n), ["<alien-runtime>"]), al_at(disp, 0n), al_at(disp, 2n));
  return xaDwoAssemble(al_sub(b, 0n, 64n), xaDwoSections(b, hs, null, dw, xaDwoZero(al_at(fr, 0n), frel), frel, al_at(eh, 0n), al_at(eh, 3n), xaDwoSymtab(st, strs, syms, xaDwoRecMap(fs, new Map()), ((al_at(disp, 1n) === null) ? "<unknown>" : head(al_at(disp, 1n)))), a64));
}

/**
 * True when `b` has the exact 4-command ARM64 `MH_OBJECT` layout of `xa-obj-macho-emit`: 3 sections, or 4 when
 * the Wave 4A-1 `__ALIEN,__leaf` metadata section follows `__bss` (`xa-dwo-m-leaf-d` gives the command shift).
 */
export function xaDwoMLayoutOkP(b: unknown): unknown {
  const d = xaDwoMLeafD(b);
  return (
    al_bool((al_len(b) >= al_wrap((480n + d)))) &&
    (
      al_bool((xaDwoRd(b, 0n, 4n) === 4277009103n)) &&
      (
        al_bool((xaDwoRd(b, 4n, 4n) === 16777228n)) &&
        (
          al_bool((xaDwoRd(b, 12n, 4n) === 1n)) &&
          (
            al_bool((xaDwoRd(b, 16n, 4n) === 4n)) &&
            (
              al_bool((xaDwoRd(b, 20n, 4n) === al_wrap((440n + d)))) &&
              (
                al_bool((xaDwoRd(b, 32n, 4n) === 25n)) &&
                (
                  al_bool((xaDwoRd(b, 36n, 4n) === al_wrap((312n + d)))) &&
                  (
                    al_bool((xaDwoRd(b, 96n, 4n) === ((d === 0n) ? 3n : 4n))) &&
                    (
                      al_bool((xaDwoRd(b, al_wrap((344n + d)), 4n) === 50n)) &&
                      (
                        al_bool((xaDwoRd(b, al_wrap((368n + d)), 4n) === 2n)) &&
                        al_bool((xaDwoRd(b, al_wrap((392n + d)), 4n) === 11n))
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
 * Load-command shift of a writer object: 80 when its segment holds the fourth section `__ALIEN,__leaf` (no
 * relocations, `S_ATTR_DEBUG`), else 0.
 */
export function xaDwoMLeafD(b: unknown): unknown {
  if (((al_len(b) >= 560n) &&
    (xaDwoRd(b, 96n, 4n) === 4n) &&
    al_equal(al_sub(b, 344n, 360n), xaDwoMName16("__leaf")) &&
    al_equal(al_sub(b, 360n, 376n), xaDwoMName16("__ALIEN")) &&
    (xaDwoRd(b, 404n, 4n) === 0n) &&
    (xaDwoRd(b, 408n, 4n) === 33554432n))) {
    return 80n;
  } else {
    return 0n;
  }
}

/** 16-byte NUL-padded Mach-O section or segment name field of s. */
export function xaDwoMName16(s: unknown): unknown {
  return xaMachoBlistStrLoop(reverse(xaMachoPushFixedStr(s, 16n, null)), null, 0n, null);
}

/**
 * Parse `n` `nlist_64` records starting at `off` in `b`, resolving names through `strtab`, into a list of
 * `#(name n_type n_sect n_desc n_value)` records.
 */
export function xaDwoMNlists(b: unknown, off: unknown, i: unknown, n: unknown, strtab: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const p = al_wrap((off + al_wrap((i * 16n))));
    const strx = xaDwoRd(b, p, 4n);
    const nm = ((strx < al_len(strtab)) ? xaDwoCstrAt(strtab, strx) : "");
    return xaDwoMNlists(b, off, al_wrap((i + 1n)), n, strtab, cons(
      [
        nm,
        al_at(b, al_wrap((p + 4n))),
        al_at(b, al_wrap((p + 5n))),
        xaDwoRd(b, al_wrap((p + 6n)), 2n),
        xaDwoRd(b, al_wrap((p + 8n)), 8n)
      ],
      acc
    ));
  }
}

/**
 * Pack `r_word1` of a section-relative `ARM64_RELOC_UNSIGNED` (type 0, length 3 = 8-byte, extern = 0, pcrel = 0)
 * targeting 1-based section ordinal `sect-ord` (1 = `__TEXT,__text`), matching `llvm-mc`.
 */
export function xaDwoMRel1(sectOrd: unknown): unknown {
  return ((sectOrd & 16777215n) | 100663296n);
}

/** Build `lmap` (`offset -> label-list`), `fidn` (`fid -> source-name`) and `all-names` from ObjBundle `locals`/`globals`. */
export function xaDwoMBundleSyms(defs: unknown, data: unknown, lmap: unknown, fidn: unknown, names: unknown): unknown {
  if ((defs === null)) {
    return [lmap, fidn, names];
  } else {
    const d = head(defs);
    const nm = xaObjSymName(d);
    const sec = xaObjSymSec(d);
    const off = xaObjSymOff(d);
    const lmap1 = (
      (al_eq(sec, sym("text")) && al_truthy(xaDwFnLabelP(nm)))
        ? mapPut(lmap, off, cons(nm, (lmap.get(off) ?? null)))
        : lmap
    );
    const fid = ((al_eq(sec, sym("data")) && al_truthy(xaDwPrefixP(nm, "xen_"))) ? xaDwDigits(nm, 4n) : null);
    const fidn1 = ((al_truthy(fid) && (off < al_len(data))) ? mapPut(fidn, fid, xaDwoCstrAt(data, off)) : fidn);
    return xaDwoMBundleSyms(tail(defs), data, lmap1, fidn1, cons(nm, names));
  }
}

/** Build fallback `lmap` from Mach-O `LC_SYMTAB` `__text` symbols when called without ObjBundle metadata. */
export function xaDwoMSymtabLmap(syms: unknown, m: unknown): unknown {
  if ((syms === null)) {
    return m;
  } else {
    const s = head(syms);
    const nm0 = al_at(s, 0n);
    const nty = al_at(s, 1n);
    const nm = (
      (((nty & 1n) === 1n) && (al_len(nm0) > 1n) && (al_at(nm0, 0n) === 95n))
        ? al_sub(nm0, 1n, al_len(nm0))
        : nm0
    );
    return xaDwoMSymtabLmap(tail(syms), (
      ((al_at(s, 2n) === 1n) && ((nty & 14n) === 14n) && al_truthy(xaDwFnLabelP(nm)))
        ? mapPut(m, al_at(s, 4n), cons(nm, (m.get(al_at(s, 4n)) ?? null)))
        : m
    ));
  }
}

/**
 * One Mach-O compile unit at `__debug_info` offset `base`, threading `.debug_str` builder `st`: returns
 * `#(bytes st1 relocs)`. Cross-section offsets are in-place; CU `DW_AT_low_pc` is unrelocated 0.
 */
export function xaDwoMCuInfo(fs: unknown, name: unknown, compDir: unknown, rangesOff: unknown, lineOff: unknown, base: unknown, rel1: unknown, uext: unknown, st: unknown): unknown {
  const sp0 = xaDwStrtabAdd(xaDwProducer(), st);
  const sp1 = xaDwStrtabAdd(name, tail(sp0));
  const sp2 = xaDwStrtabAdd(compDir, tail(sp1));
  const cu = xaDwJoin(
    [
      xaDwU8(1n),
      xaDwU32(head(sp0)),
      xaDwU16(xaDwLang()),
      xaDwU32(head(sp1)),
      xaDwU32(head(sp2)),
      xaDwU64(0n),
      xaDwU32(rangesOff),
      xaDwU32(lineOff)
    ]
  );
  const pm = (vecp(uext) ? al_at(uext, 0n) : null);
  const vm = (vecp(uext) ? al_at(uext, 1n) : null);
  const inlm = (vecp(uext) ? al_at(uext, 2n) : null);
  const lmap = (vecp(uext) ? al_at(uext, 3n) : null);
  const structs = ((vecp(uext) && (al_len(uext) > 6n)) ? al_at(uext, 6n) : null);
  const cuOff0 = al_wrap((11n + al_len(cu)));
  const needBt = (
    al_bool((!(structs === null))) ||
    ((mapp(pm) && al_bool((al_len(pm) > 0n))) || (mapp(vm) && al_bool((al_len(vm) > 0n))))
  );
  const bt = (
    al_truthy(needBt)
      ? xaDwBaseTypesSt(cuOff0, 0n, tail(sp2), null, null)
      : ["", new Map(), tail(sp2), null]
  );
  const cuOff1 = al_wrap((cuOff0 + al_len(al_at(bt, 0n))));
  const stTy = (
    (structs === null)
      ? ["", al_at(bt, 1n), al_at(bt, 2n), null]
      : xaDwStructTypesSt(structs, al_at(bt, 1n), cuOff1, 0n, 8n, al_at(bt, 2n), null, null, null)
  );
  const cuOff2 = al_wrap((cuOff1 + al_len(al_at(stTy, 0n))));
  const callees = (
    (mapp(inlm) && (al_len(inlm) > 0n))
      ? xaDwAllInlCallees(xaDwcIsort(mapKeys(inlm)), inlm, new Map(), null)
      : null
  );
  const ab = (
    (callees === null)
      ? ["", new Map(), al_at(stTy, 2n), null]
      : xaDwAbstractSubsSt(callees, lmap, cuOff2, 0n, al_at(stTy, 2n), null, null, null, new Map())
  );
  const dies = xaDwoDies(fs, pm, vm, inlm, al_at(stTy, 1n), al_at(ab, 1n), al_wrap((base + al_wrap((cuOff2 + al_len(al_at(ab, 0n)))))), rel1, al_at(ab, 2n), null, null);
  const body = xaDwJoin(
    cons(
      cu,
      cons(
        al_at(bt, 0n),
        cons(al_at(stTy, 0n), cons(al_at(ab, 0n), append(al_at(dies, 0n), [xaDwU8(0n)])))
      )
    )
  );
  const hdr = xaDwJoin([xaDwU16(4n), xaDwU32(0n), xaDwU8(8n)]);
  return [
    xaDwJoin([xaDwU32(al_wrap((al_len(hdr) + al_len(body)))), hdr, body]),
    al_at(dies, 1n),
    al_at(dies, 2n)
  ];
}

/** Mach-O line-program rows with section-relative `ARM64_RELOC_UNSIGNED` (`rel1`) and optional statement rows `ss`. */
export function xaDwoMLineRows(fs: unknown, ss: unknown, st: unknown, pos: unknown, rel1: unknown, acc: unknown, rel: unknown): unknown {
  if (((fs === null) && (st === null))) {
    return cons(acc, rel);
  } else if (((fs === null) ||
    (al_at(head(fs), 5n) === 0n) ||
    (pairp(st) && (!(nth(3n, st) === al_at(head(fs), 0n)))))) {
    if ((st === null)) {
      return xaDwoMLineRows(tail(fs), ss, null, pos, rel1, acc, rel);
    } else {
      const c = xaDwLineClose(st);
      return xaDwoMLineRows(fs, ss, null, al_wrap((pos + al_len(c))), rel1, cons(c, acc), rel);
    }
  } else {
    const f = head(fs);
    const row = xaDwLineRow(f, st);
    const rel2 = ((st === null) ? cons(cons(al_wrap((pos + 3n)), rel1), rel) : rel);
    const pos1 = al_wrap((pos + al_len(row)));
    const st1 = [al_at(f, 0n), al_at(f, 4n), al_at(f, 5n), al_at(f, 1n)];
    const sr = (
      (ss === null)
        ? [null, st1, null]
        : xaDwStmtRows(xaDwRowsFrom(ss, al_wrap((al_at(f, 0n) + 1n))), al_at(f, 1n), st1, null)
    );
    const sbytes = ((nth(2n, sr) === null) ? "" : xaDwJoin(reverse(nth(2n, sr))));
    return xaDwoMLineRows(tail(fs), head(sr), head(tail(sr)), al_wrap((pos1 + al_len(sbytes))), rel1, ((al_len(sbytes) > 0n) ? cons(sbytes, cons(row, acc)) : cons(row, acc)), rel2);
  }
}

/** One Mach-O line program at `__debug_line` offset `base`: `(bytes . relocs)`. */
export function xaDwoMLine(fs: unknown, paths: unknown, ss: unknown, base: unknown, rel1: unknown): unknown {
  const fixed = xaDwcBytes(reverse([1n, 1n, 1n, 251n, 14n, 13n, 0n, 1n, 1n, 1n, 1n, 0n, 0n, 0n, 1n, 0n, 0n, 1n, 0n]));
  const hrest = (fixed + xaDwLineFiles(paths, null));
  const rows = xaDwoMLineRows(fs, ss, null, al_wrap((al_wrap((base + 10n)) + al_len(hrest))), rel1, null, null);
  const prog = xaDwJoin(reverse(head(rows)));
  const afterLen = xaDwJoin([xaDwU16(4n), xaDwU32(al_len(hrest)), hrest, prog]);
  return cons((xaDwU32(al_len(afterLen)) + afterLen), tail(rows));
}

/** One Mach-O `__debug_ranges` list from offset `pos`: `(bytes . relocs)`, with `ARM64_RELOC_UNSIGNED` on every entry. */
export function xaDwoMRanges(runs: unknown, pos: unknown, rel1: unknown, acc: unknown, rel: unknown): unknown {
  if ((runs === null)) {
    return cons(xaDwJoin(reverse(cons(xaDwU64(0n), cons(xaDwU64(0n), acc)))), rel);
  } else {
    const r = head(runs);
    return xaDwoMRanges(tail(runs), al_wrap((pos + 16n)), rel1, cons(xaDwU64(tail(r)), cons(xaDwU64(head(r)), acc)), cons(cons(al_wrap((pos + 8n)), rel1), cons(cons(pos, rel1), rel)));
  }
}

/** One Mach-O `__debug_aranges` set at offset `base` for CU at `cu-off`: `(bytes . relocs)`. */
export function xaDwoMAranges(runs: unknown, cuOff: unknown, base: unknown, rel1: unknown): unknown {
  const tr = xaDwoMArangesTuples(runs, al_wrap((base + 16n)), rel1, null, null);
  const body = xaDwJoin(
    [
      xaDwU16(2n),
      xaDwU32(cuOff),
      xaDwU8(8n),
      xaDwU8(0n),
      xaDwU32(0n),
      head(tr),
      xaDwU64(0n),
      xaDwU64(0n)
    ]
  );
  return cons((xaDwU32(al_len(body)) + body), tail(tr));
}

/** Mach-O aranges `(addr, len)` tuple bytes and `ARM64_RELOC_UNSIGNED` relocations from offset `pos`. */
export function xaDwoMArangesTuples(runs: unknown, pos: unknown, rel1: unknown, acc: unknown, rel: unknown): unknown {
  if ((runs === null)) {
    return cons(xaDwJoin(reverse(acc)), rel);
  } else {
    const r = head(runs);
    return xaDwoMArangesTuples(tail(runs), al_wrap((pos + 16n)), rel1, cons((xaDwU64(head(r)) + xaDwU64(al_wrap((tail(r) - head(r))))), acc), cons(cons(pos, rel1), rel));
  }
}

/** Collect Mach-O `ARM64_RELOC_UNSIGNED` relocation pairs for FDE initial locations (addresses already in place). */
export function xaDwoMFrameRels(locs: unknown, rel1: unknown, acc: unknown): unknown {
  if ((locs === null)) {
    return acc;
  } else {
    return xaDwoMFrameRels(tail(locs), rel1, cons(cons(head(head(locs)), rel1), acc));
  }
}

/**
 * Build all Mach-O `__DWARF` sections and their `ARM64_RELOC_UNSIGNED` relocation lists:
 * `#(info info-rel line line-rel ranges ranges-rel aranges aranges-rel loc loc-rel str)`.
 */
export function xaDwoMDebugSections(ufs: unknown, uss: unknown, uext: unknown, usrcs: unknown, rfs: unknown, rsrcs: unknown, compDir: unknown, rtCompDir: unknown, rel1: unknown): unknown {
  const l1 = xaDwoMLine(ufs, usrcs, uss, 0n, rel1);
  const l1b = xaDwoBytes(l1);
  const l2 = xaDwoMLine(rfs, rsrcs, null, al_len(l1b), rel1);
  const uRuns = xaDwRuns(ufs, 0n, null, null);
  const rRuns = xaDwRuns(rfs, 0n, null, null);
  const rg1 = xaDwoMRanges(uRuns, 0n, rel1, null, null);
  const rg1b = xaDwoBytes(rg1);
  const rg2 = xaDwoMRanges(rRuns, al_len(rg1b), rel1, null, null);
  const i1 = xaDwoMCuInfo(ufs, ((usrcs === null) ? "<unknown>" : head(usrcs)), compDir, 0n, 0n, 0n, rel1, uext, xaDwStrtabNew());
  const i1b = al_at(i1, 0n);
  const i2 = xaDwoMCuInfo(rfs, "<alien-runtime>", rtCompDir, al_len(rg1b), al_len(l1b), al_len(i1b), rel1, null, al_at(i1, 1n));
  const a1 = xaDwoMAranges(uRuns, 0n, 0n, rel1);
  const a1b = xaDwoBytes(a1);
  const a2 = xaDwoMAranges(rRuns, al_len(i1b), al_len(a1b), rel1);
  return [
    (i1b + al_at(i2, 0n)),
    append(al_at(i1, 2n), al_at(i2, 2n)),
    (l1b + xaDwoBytes(l2)),
    append(tail(l1), tail(l2)),
    (rg1b + xaDwoBytes(rg2)),
    append(tail(rg1), tail(rg2)),
    (a1b + xaDwoBytes(a2)),
    append(tail(a1), tail(a2)),
    (vecp(uext) ? al_at(uext, 4n) : ""),
    (vecp(uext) ? al_at(uext, 5n) : null),
    xaDwStrtabBytes(al_at(i2, 1n))
  ];
}

/** Collect the set of all existing symbol names in parsed `syms` to prevent rename collisions. */
export function xaDwoMSymNameSet(syms: unknown, m: unknown): unknown {
  if ((syms === null)) {
    return m;
  } else {
    return xaDwoMSymNameSet(tail(syms), mapPut(m, al_at(head(syms), 0n), true));
  }
}

/**
 * Map local symbol index -> `"_<source-name>"` for local `xfn_*` user functions, skipping any candidate name that
 * collides with an existing symbol (such as `_main`, `export-c` globals, libc undefs, or an earlier rename).
 */
export function xaDwoMRenameMap(locals: unknown, syms: unknown, nAnc: unknown, i: unknown, recs: unknown, used: unknown, m: unknown): unknown {
  if (((locals === null) || (syms === null))) {
    return m;
  } else {
    const d = head(locals);
    const s = head(syms);
    const nm = xaObjSymName(d);
    const off = xaObjSymOff(d);
    const f = (
      (al_eq(xaObjSymSec(d), sym("text")) &&
        (al_at(s, 2n) === 1n) &&
        (al_at(s, 4n) === off) &&
        al_truthy(xaDwPrefixP(nm, "xfn")))
        ? (recs.get(off) ?? null)
        : null
    );
    const cand = ((al_truthy(f) && al_eq(al_at(f, 3n), true)) ? ("_" + al_at(f, 2n)) : null);
    const ok = (al_bool((!(cand === null))) && al_bool((!used.has(cand))));
    return xaDwoMRenameMap(tail(locals), tail(syms), nAnc, al_wrap((i + 1n)), recs, (al_truthy(ok) ? mapPut(used, cand, true) : used), (al_truthy(ok) ? mapPut(m, al_wrap((nAnc + i)), cand) : m));
  }
}

/** Shift `n_value` of every defined `__DATA,__bss` (`n_sect == 3`, `N_SECT`, non-STAB) symbol by `delta`. */
export function xaDwoMShiftBssSyms(symList: unknown, delta: unknown, acc: unknown): unknown {
  if ((delta === 0n)) {
    return symList;
  } else if ((symList === null)) {
    return reverse(acc);
  } else {
    const s = head(symList);
    const nty = nth(1n, s);
    const nsec = nth(2n, s);
    const inBss = (al_bool(((nty & 224n) === 0n)) && (al_bool(((nty & 14n) === 14n)) && al_bool((nsec === 3n))));
    return xaDwoMShiftBssSyms(tail(symList), delta, cons(
      (al_truthy(inBss) ? [nth(0n, s), nty, nsec, nth(3n, s), al_wrap((nth(4n, s) + delta))] : s),
      acc
    ));
  }
}

/** Drop the first `k` elements of list `xs`. */
export function xaDwoMDrop(xs: unknown, k: unknown): unknown {
  if (((k <= 0n) || (xs === null))) {
    return xs;
  } else {
    return xaDwoMDrop(tail(xs), al_wrap((k - 1n)));
  }
}

/**
 * Convert parsed `#(name n_type n_sect n_desc n_value)` records to `(name n_type n_sect n_desc n_value)` for
 * `xa-macho-build-strtab`, applying local symbol renames from `rmap` without changing any index.
 */
export function xaDwoMSymsToList(syms: unknown, i: unknown, rmap: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return reverse(acc);
  } else {
    const s = head(syms);
    const rn = (rmap.get(i) ?? null);
    const nm = ((rn === null) ? al_at(s, 0n) : rn);
    return xaDwoMSymsToList(tail(syms), al_wrap((i + 1n)), rmap, cons([nm, al_at(s, 1n), al_at(s, 2n), al_at(s, 3n), al_at(s, 4n)], acc));
  }
}

/** Sort and serialize a Mach-O relocation list `(r_address . r_word1)` into `(count . flat-bytes)`. */
export function xaDwoMEncRel(rels: unknown): unknown {
  const sorted = xaMachoSortRelocsDesc(rels);
  return cons(xaListLen(sorted), xaMachoRelocsStrLoop(sorted, null, 0n, null));
}

/**
 * Emit the Mach-O 64 header and load commands (`LC_SEGMENT_64` with 11 sections, or 12 with `__ALIEN,__leaf`,
 * `LC_BUILD_VERSION`, `LC_SYMTAB`, `LC_DYSYMTAB`, 8-byte pad): `hsz` bytes, 1120 or 1200.
 */
export function xaDwoMHeader(mhFlags: unknown, lcBver: unknown, lcDysym: unknown, vmsize: unknown, filesize: unknown, sects: unknown, symOff: unknown, nsyms: unknown, strOff: unknown, strSz: unknown, hsz: unknown): unknown {
  const a0 = (() => {
    const __th_1 = null;
    const __th_2 = xaMachoPushU32(4277009103n, __th_1);
    const __th_3 = xaMachoPushU32(16777228n, __th_2);
    const __th_4 = xaMachoPushU32(0n, __th_3);
    const __th_5 = xaMachoPushU32(1n, __th_4);
    const __th_6 = xaMachoPushU32(4n, __th_5);
    const __th_7 = xaMachoPushU32(al_wrap((hsz - 40n)), __th_6);
    const __th_8 = xaMachoPushU32(mhFlags, __th_7);
    return xaMachoPushU32(0n, __th_8);
  })();
  const a1 = (() => {
    const __th_1 = a0;
    const __th_2 = xaMachoPushU32(25n, __th_1);
    const __th_3 = xaMachoPushU32(al_wrap((hsz - 168n)), __th_2);
    const __th_4 = xaMachoPushFixedStr("", 16n, __th_3);
    const __th_5 = xaMachoPushU64(0n, __th_4);
    const __th_6 = xaMachoPushU64(vmsize, __th_5);
    const __th_7 = xaMachoPushU64(hsz, __th_6);
    const __th_8 = xaMachoPushU64(filesize, __th_7);
    const __th_9 = xaMachoPushU32(7n, __th_8);
    const __th_10 = xaMachoPushU32(7n, __th_9);
    const __th_11 = xaMachoPushU32(al_div(al_wrap((hsz - 240n)), 80n), __th_10);
    return xaMachoPushU32(0n, __th_11);
  })();
  const a2 = xaDwoMPushSects(sects, a1);
  const head_2 = xaMachoBlistStrLoop(reverse(a2), null, 0n, null);
  const symcmd = xaMachoBlistStrLoop(
    reverse(
      (() => {
        const __th_1 = null;
        const __th_2 = xaMachoPushU32(2n, __th_1);
        const __th_3 = xaMachoPushU32(24n, __th_2);
        const __th_4 = xaMachoPushU32(symOff, __th_3);
        const __th_5 = xaMachoPushU32(nsyms, __th_4);
        const __th_6 = xaMachoPushU32(strOff, __th_5);
        return xaMachoPushU32(strSz, __th_6);
      })()
    ),
    null,
    0n,
    null
  );
  return bytesConcat([head_2, lcBver, symcmd, lcDysym, xaDwZeros(8n)]);
}

/** Push a list of 11 (or 12) section descriptors `#(sect seg addr sz off align reloff nreloc flags)` onto byte accumulator `acc`. */
export function xaDwoMPushSects(sects: unknown, acc: unknown): unknown {
  if ((sects === null)) {
    return acc;
  } else {
    const s = head(sects);
    return xaDwoMPushSects(tail(sects), xaMachoPushSect64(
      al_at(s, 0n),
      al_at(s, 1n),
      al_at(s, 2n),
      al_at(s, 3n),
      al_at(s, 4n),
      al_at(s, 5n),
      al_at(s, 6n),
      al_at(s, 7n),
      al_at(s, 8n),
      acc
    ));
  }
}

/**
 * Assemble the rewritten Mach-O 64 object with untouched `__text`/`__data` bytes, 8 `__DWARF` sections (including
 * `__debug_str`), relocations, renamed `LC_SYMTAB` and `strtab`. `orig` carries `#(mh-flags lc-bver lc-dysym text
 * data bss-addr bss-sz text-pad data-addr trel-n trel-bytes drel-n drel-bytes leaf)` and `dw` carries the 8 DWARF
 * blobs + 6 encoded reloc pairs. A non-nil `leaf` (the `__ALIEN,__leaf` payload) is copied verbatim as the fourth
 * section, its bytes after `__debug_str`, with `__bss` (zerofill) still last in the address space.
 */
export function xaDwoMAssemble(orig: unknown, dw: unknown, symList: unknown): unknown {
  const leaf = al_at(orig, 13n);
  const hsz = ((leaf === null) ? 1120n : 1200n);
  const lsz = ((leaf === null) ? 0n : al_len(leaf));
  const text = al_at(orig, 3n);
  const data = al_at(orig, 4n);
  const textSz = al_len(text);
  const dataSz = al_len(data);
  const dataAddr = al_at(orig, 8n);
  const textPad = al_at(orig, 7n);
  const dataOff = al_wrap((hsz + dataAddr));
  const bssAddr = al_at(orig, 5n);
  const bssSz = al_at(orig, 6n);
  const ab = al_at(dw, 0n);
  const inf = al_at(dw, 1n);
  const ln = al_at(dw, 2n);
  const rg = al_at(dw, 3n);
  const ar = al_at(dw, 4n);
  const fr = al_at(dw, 5n);
  const lc = al_at(dw, 6n);
  const dstr = al_at(dw, 13n);
  const afterData = al_wrap((dataOff + dataSz));
  const d0Off = xaMachoAlignUp(afterData, 8n);
  const d0Pad = al_wrap((d0Off - afterData));
  const d0Addr = al_wrap((d0Off - hsz));
  const abOff = d0Off;
  const abAddr = d0Addr;
  const inOff = al_wrap((abOff + al_len(ab)));
  const inAddr = al_wrap((abAddr + al_len(ab)));
  const lnOff = al_wrap((inOff + al_len(inf)));
  const lnAddr = al_wrap((inAddr + al_len(inf)));
  const rgOff = al_wrap((lnOff + al_len(ln)));
  const rgAddr = al_wrap((lnAddr + al_len(ln)));
  const arOff = al_wrap((rgOff + al_len(rg)));
  const arAddr = al_wrap((rgAddr + al_len(rg)));
  const arEndOff = al_wrap((arOff + al_len(ar)));
  const arEndAddr = al_wrap((arAddr + al_len(ar)));
  const frOff = xaMachoAlignUp(arEndOff, 8n);
  const frPad = al_wrap((frOff - arEndOff));
  const frAddr = xaMachoAlignUp(arEndAddr, 8n);
  const lcOff = al_wrap((frOff + al_len(fr)));
  const lcAddr = al_wrap((frAddr + al_len(fr)));
  const dsOff = al_wrap((lcOff + al_len(lc)));
  const dsAddr = al_wrap((lcAddr + al_len(lc)));
  const dsEnd0 = al_wrap((dsOff + al_len(dstr)));
  const lfOff = xaMachoAlignUp(dsEnd0, 4n);
  const lfPad = ((leaf === null) ? 0n : al_wrap((lfOff - dsEnd0)));
  const lfAddr = al_wrap((lfOff - hsz));
  const dsEndOff = al_wrap((al_wrap((dsEnd0 + lfPad)) + lsz));
  const newBssAddr = xaMachoAlignUp(al_wrap((dsEndOff - hsz)), 16n);
  const vmsize = al_wrap((newBssAddr + bssSz));
  const filesize = al_wrap((dsEndOff - hsz));
  const rel0 = xaMachoAlignUp(dsEndOff, 8n);
  const rel0Pad = al_wrap((rel0 - dsEndOff));
  const tn = al_at(orig, 9n);
  const tb = al_at(orig, 10n);
  const dn = al_at(orig, 11n);
  const db = al_at(orig, 12n);
  const inR = al_at(dw, 7n);
  const lnR = al_at(dw, 8n);
  const rgR = al_at(dw, 9n);
  const arR = al_at(dw, 10n);
  const frR = al_at(dw, 11n);
  const lcR = al_at(dw, 12n);
  const trelOff = ((tn > 0n) ? rel0 : 0n);
  const p1 = al_wrap((rel0 + al_len(tb)));
  const drelOff = ((dn > 0n) ? p1 : 0n);
  const p2 = al_wrap((p1 + al_len(db)));
  const irelOff = ((head(inR) > 0n) ? p2 : 0n);
  const p3 = al_wrap((p2 + al_len(tail(inR))));
  const lrelOff = ((head(lnR) > 0n) ? p3 : 0n);
  const p4 = al_wrap((p3 + al_len(tail(lnR))));
  const rgrelOff = ((head(rgR) > 0n) ? p4 : 0n);
  const p5 = al_wrap((p4 + al_len(tail(rgR))));
  const arelOff = ((head(arR) > 0n) ? p5 : 0n);
  const p6 = al_wrap((p5 + al_len(tail(arR))));
  const frelOff = ((head(frR) > 0n) ? p6 : 0n);
  const p7 = al_wrap((p6 + al_len(tail(frR))));
  const lcrelOff = ((head(lcR) > 0n) ? p7 : 0n);
  const p8 = al_wrap((p7 + al_len(tail(lcR))));
  const symOff = xaMachoAlignUp(p8, 8n);
  const symPad = al_wrap((symOff - p8));
  const symList2 = xaDwoMShiftBssSyms(symList, al_wrap((newBssAddr - bssAddr)), null);
  const nsyms = xaListLen(symList2);
  const strOff = al_wrap((symOff + al_wrap((nsyms * 16n))));
  const stRes = xaMachoBuildStrtab(symList2, 1n, [bytesByte(0n)], null);
  const sects = [
    ["__text", "__TEXT", 0n, textSz, hsz, 4n, trelOff, tn, 2147484672n],
    ["__data", "__DATA", dataAddr, dataSz, dataOff, 4n, drelOff, dn, 0n],
    ["__bss", "__DATA", newBssAddr, bssSz, 0n, 4n, 0n, 0n, 1n],
    ((leaf === null) ? null : ["__leaf", "__ALIEN", lfAddr, lsz, lfOff, 2n, 0n, 0n, 33554432n]),
    ["__debug_abbrev", "__DWARF", abAddr, al_len(ab), abOff, 0n, 0n, 0n, 33554432n],
    ["__debug_info", "__DWARF", inAddr, al_len(inf), inOff, 0n, irelOff, head(inR), 33554432n],
    ["__debug_line", "__DWARF", lnAddr, al_len(ln), lnOff, 0n, lrelOff, head(lnR), 33554432n],
    ["__debug_ranges", "__DWARF", rgAddr, al_len(rg), rgOff, 0n, rgrelOff, head(rgR), 33554432n],
    ["__debug_aranges", "__DWARF", arAddr, al_len(ar), arOff, 0n, arelOff, head(arR), 33554432n],
    ["__debug_frame", "__DWARF", frAddr, al_len(fr), frOff, 3n, frelOff, head(frR), 33554432n],
    ["__debug_loc", "__DWARF", lcAddr, al_len(lc), lcOff, 0n, lcrelOff, head(lcR), 33554432n],
    ["__debug_str", "__DWARF", dsAddr, al_len(dstr), dsOff, 0n, 0n, 0n, 33554432n]
  ];
  const hdr = xaDwoMHeader(al_at(orig, 0n), al_at(orig, 1n), al_at(orig, 2n), vmsize, filesize, xaBeLeafDropNils(sects, null), symOff, nsyms, strOff, nth(0n, stRes), hsz);
  return bytesConcat(
    [
      hdr,
      text,
      xaDwZeros(textPad),
      data,
      xaDwZeros(d0Pad),
      ab,
      inf,
      ln,
      rg,
      ar,
      xaDwZeros(frPad),
      fr,
      lc,
      dstr,
      xaDwZeros(lfPad),
      ((leaf === null) ? "" : leaf),
      xaDwZeros(rel0Pad),
      tb,
      db,
      tail(inR),
      tail(lnR),
      tail(rgR),
      tail(arR),
      tail(frR),
      tail(lcR),
      xaDwZeros(symPad),
      xaMachoNlistsStrLoop(nth(2n, stRes), null, 0n, null),
      nth(1n, stRes)
    ]
  );
}

/**
 * Add Apple `__DWARF` 4 sections, AArch64 CFI (including callee-saved x19..x28) and `ARM64_RELOC_UNSIGNED`
 * relocations to the Mach-O 64 `MH_OBJECT` byte string `b`, with optional `sym-info` and in-memory `extra`.
 */
/** @caps (!fs-ro !try) */
export function xaDwarfObjMachoAddExt(b: unknown, dbg: unknown, symInfo: unknown, extra: unknown): unknown {
  if (al_truthy(xaObjLeafTwinBytesP(b))) {
    return b;
  } else if ((!al_truthy(xaDwoMLayoutOkP(b)))) {
    throw new Error("-g: debug info supports the ARM64 Mach-O 64 objects of the Alien object writer only");
  } else {
    const d = xaDwoMLeafD(b);
    const textSz = xaDwoRd(b, 144n, 8n);
    const textOff = xaDwoRd(b, 152n, 4n);
    const trelOff = xaDwoRd(b, 160n, 4n);
    const nTrel = xaDwoRd(b, 164n, 4n);
    const dataAddr = xaDwoRd(b, 216n, 8n);
    const dataSz = xaDwoRd(b, 224n, 8n);
    const dataOff = xaDwoRd(b, 232n, 4n);
    const drelOff = xaDwoRd(b, 240n, 4n);
    const nDrel = xaDwoRd(b, 244n, 4n);
    const bssAddr = xaDwoRd(b, 296n, 8n);
    const bssSz = xaDwoRd(b, 304n, 8n);
    const symOff = xaDwoRd(b, al_wrap((376n + d)), 4n);
    const nsyms = xaDwoRd(b, al_wrap((380n + d)), 4n);
    const strOff = xaDwoRd(b, al_wrap((384n + d)), 4n);
    const strSz = xaDwoRd(b, al_wrap((388n + d)), 4n);
    const nLoc = xaDwoRd(b, al_wrap((404n + d)), 4n);
    const leaf = (
      (d === 0n)
        ? null
        : al_sub(b, xaDwoRd(b, 392n, 4n), al_wrap((xaDwoRd(b, 392n, 4n) + xaDwoRd(b, 384n, 8n))))
    );
    const text = al_sub(b, textOff, al_wrap((textOff + textSz)));
    const data = al_sub(b, dataOff, al_wrap((dataOff + dataSz)));
    const strtab = al_sub(b, strOff, al_wrap((strOff + strSz)));
    const syms = xaDwoMNlists(b, symOff, 0n, nsyms, strtab, null);
    const rel1 = xaDwoMRel1(1n);
    const bs = (
      pairp(symInfo)
        ? xaDwoMBundleSyms(append(head(symInfo), tail(symInfo)), data, new Map(), new Map(), null)
        : [xaDwoMSymtabLmap(syms, new Map()), new Map(), null]
    );
    const lmap = al_at(bs, 0n);
    const usrcs = nth(1n, dbg);
    const rsrcs = nth(2n, dbg);
    const sc = xaDwScanSources(usrcs);
    const ctx = [
      lmap,
      al_at(bs, 1n),
      xaDwLamOwners(al_at(bs, 2n), new Map()),
      al_at(sc, 0n),
      al_at(sc, 1n),
      xaDwScanRtSources(rsrcs, 1n, new Map(), true),
      al_wrap((al_len(rsrcs) + 1n))
    ];
    const fs = xaDwFillLines(xaDwFnRecords(xaDwcIsort(mapKeys(lmap)), textSz, ctx, null), al_at(sc, 2n));
    const fr0 = xaDwDebugFrame(
      text,
      0n,
      xaBeLeafCfiFuncs(xaDwCfiFuncs(fs, 0n, null), xaBeLeafExtraRecs(extra), null),
      true
    );
    const frels = xaDwoMFrameRels(al_at(fr0, 3n), rel1, null);
    const disp = xaDwDisplay(dbg);
    const ufs = xaDwFilterUser(fs, true, null);
    const ex = xaDwoBuildExtra(ufs, text, sc, extra, true, rel1, xaDwScanStructs(usrcs));
    const dw0 = xaDwoMDebugSections(ufs, head(ex), tail(ex), al_at(disp, 1n), xaDwFilterUser(fs, null, null), append(al_at(disp, 3n), ["<alien-runtime>"]), al_at(disp, 0n), al_at(disp, 2n), rel1);
    const nAnc = (pairp(symInfo) ? al_wrap((nLoc - xaListLen(head(symInfo)))) : -1n);
    const rmap = (
      (pairp(symInfo) && (nAnc >= 0n))
        ? xaDwoMRenameMap(head(symInfo), xaDwoMDrop(syms, nAnc), nAnc, 0n, xaDwoRecMap(fs, new Map()), xaDwoMSymNameSet(syms, new Map()), new Map())
        : new Map()
    );
    const symList = xaDwoMSymsToList(syms, 0n, rmap, null);
    const orig = [
      xaDwoRd(b, 24n, 4n),
      al_sub(b, al_wrap((344n + d)), al_wrap((368n + d))),
      al_sub(b, al_wrap((392n + d)), al_wrap((472n + d))),
      text,
      data,
      bssAddr,
      bssSz,
      al_wrap((dataAddr - textSz)),
      dataAddr,
      nTrel,
      ((nTrel > 0n) ? al_sub(b, trelOff, al_wrap((trelOff + al_wrap((nTrel * 8n))))) : ""),
      nDrel,
      ((nDrel > 0n) ? al_sub(b, drelOff, al_wrap((drelOff + al_wrap((nDrel * 8n))))) : ""),
      leaf
    ];
    const dw = [
      xaDwAbbrev(),
      al_at(dw0, 0n),
      al_at(dw0, 2n),
      al_at(dw0, 4n),
      al_at(dw0, 6n),
      al_at(fr0, 0n),
      al_at(dw0, 8n),
      xaDwoMEncRel(al_at(dw0, 1n)),
      xaDwoMEncRel(al_at(dw0, 3n)),
      xaDwoMEncRel(al_at(dw0, 5n)),
      xaDwoMEncRel(al_at(dw0, 7n)),
      xaDwoMEncRel(frels),
      xaDwoMEncRel(al_at(dw0, 9n)),
      al_at(dw0, 10n)
    ];
    return xaDwoMAssemble(orig, dw, symList);
  }
}

/** Build the `-g` source description list from parsed `xa-compile-air-obj-cli` options, or nil when `-g` is off. */
export function xaDwarfObjCliDbg(opts: unknown): unknown {
  if (((opts.get("debug-comp-dir") ?? null) === null)) {
    return null;
  } else {
    return [
      (opts.get("debug-comp-dir") ?? null),
      reverse((opts.get("debug-src") ?? null)),
      reverse((opts.get("debug-rt") ?? null)),
      reverse((opts.get("debug-map") ?? null)),
      (opts.get("debug-rt-root") ?? null)
    ];
  }
}

/** True for an Apple Mach-O 64 target triple supported by `-g`. */
export function xaDwoAppleTargetP(tgt: unknown): unknown {
  return (
    al_equal(tgt, "aarch64-apple-darwin") ||
    (al_equal(tgt, "aarch64-apple-ios") || al_equal(tgt, "aarch64-apple-ios-sim"))
  );
}

/**
 * Options of `xa-compile-air-obj-cli` beyond its own table: the `-g` source description (`--debug-comp-dir <dir>`,
 * repeated `--debug-src <path>`, `--debug-rt <path>` and `--debug-map OLD=NEW`, and `--debug-rt-root <dir>`), and the
 * Apple qualification twin flags `--leaf-twin-elf` / `--leaf-twin-manifest` (`src/xa_be_leaf_meta.aln`); anything
 * else is the unknown-option error.
 */
export function xaDwarfObjCliOpt(a: unknown, rest: unknown, opts: unknown): unknown {
  if (al_equal(a, "--leaf-twin-elf")) {
    return xaObjCliParse(rest, mapPut(opts, "leaf-twin", sym("elf")));
  } else if (al_equal(a, "--leaf-twin-manifest")) {
    return xaObjCliParse(rest, mapPut(opts, "leaf-twin", sym("manifest")));
  } else if ((rest === null)) {
    throw new Error(("xa-compile-air-obj-cli: unknown option: " + al_str(a)));
  } else if (al_equal(a, "--debug-comp-dir")) {
    return xaObjCliParse(tail(rest), mapPut(opts, "debug-comp-dir", head(rest)));
  } else if (al_equal(a, "--debug-src")) {
    return xaObjCliParse(
      tail(rest),
      mapPut(opts, "debug-src", cons(head(rest), (opts.get("debug-src") ?? null)))
    );
  } else if (al_equal(a, "--debug-rt")) {
    return xaObjCliParse(
      tail(rest),
      mapPut(opts, "debug-rt", cons(head(rest), (opts.get("debug-rt") ?? null)))
    );
  } else if (al_equal(a, "--debug-rt-root")) {
    return xaObjCliParse(tail(rest), mapPut(opts, "debug-rt-root", head(rest)));
  } else if (al_equal(a, "--debug-map")) {
    const eqp = stringFind(head(rest), "=", 0n);
    if ((eqp <= 0n)) {
      throw new Error(("xa-compile-air-obj-cli: --debug-map expects OLD=NEW, got: " + head(rest)));
    } else {
      return xaObjCliParse(
        tail(rest),
        mapPut(opts, "debug-map", cons(
          cons(al_sub(head(rest), 0n, eqp), al_sub(head(rest), al_wrap((eqp + 1n)), al_len(head(rest)))),
          (opts.get("debug-map") ?? null)
        ))
      );
    }
  } else {
    throw new Error(("xa-compile-air-obj-cli: unknown option: " + al_str(a)));
  }
}

/**
 * Rewrite object file `path` in place with DWARF debug info using `xa-dwarf-obj-add` (auto-detecting ELF64 or
 * Mach-O 64 by magic bytes). Returns 0.
 */
/** @caps (!fs !try) */
export function xaDwarfObjAddFile(path: unknown, dbg: unknown): unknown {
  writeFile(path, xaDwarfObjAdd(readFile(path), dbg));
  return 0n;
}

/**
 * After `xa-compile-air-obj-cli` wrote `out-obj`: supported targets (`x86-64-linux`, `aarch64-linux`,
 * `x86-64-linux-android`, `aarch64-linux-android`, and Apple Silicon Mach-O 64) already receive full DWARF in
 * `xa-obj-finish-*`; unsupported targets fail closed here.
 */
/** @caps (!fs !try) */
export function xaDwarfObjCliPost(opts: unknown, outObj: unknown): unknown {
  const tgt = (opts.get("target") ?? null);
  if (((opts.get("debug-comp-dir") ?? null) === null)) {
    return 0n;
  } else if ((al_truthy(xaDwoAppleTargetP(tgt)) ||
    al_equal(tgt, "x86-64-linux") ||
    al_equal(tgt, "aarch64-linux") ||
    al_equal(tgt, "x86-64-linux-android") ||
    al_equal(tgt, "aarch64-linux-android"))) {
    return 0n;
  } else {
    throw new Error(("-g: debug info is not supported for --target " + al_str(tgt) + " yet"));
  }
}

