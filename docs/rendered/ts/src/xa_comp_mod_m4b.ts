// [Alien pure view (ts) | 221 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function mapDel(m: any, k: any): any { const out = new Map(m); out.delete(k); return out; }
function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Smallest cons-cell count shipped as a global-DAG static image; 16 packs medium quoted lists off the startup heap. */
export function xaQsMinCells(): unknown {
  return 16n;
}

/** Whether the global static quote DAG totals 64Ki+ cells, the compiler-sized case `xa-qs-prefault-ir` serves. */
export function xaQsPrefaultP(ncells: unknown): unknown {
  return al_bool((ncells >= 65536n));
}

/**
 * Direct-spine cons-cell counter for static quote eligibility: walks `x` with work stack `stk`, returning total cons
 * cells or -1 at the first vector/map/other non-encodable value without pushing nil/atom tails onto `stk`.
 */
// local
function xaQsCellsWalk(x: unknown, stk: unknown, n: bigint): bigint {
  if (pairp(x)) {
    const hd = head(x);
    const tl = tail(x);
    if (al_truthy(xaQsMarkerP(hd))) {
      return -1n;
    } else if (pairp(hd)) {
      if (pairp(tl)) {
        return xaQsCellsWalk(hd, cons(tl, stk), al_wrap((n + 1n)));
      } else if (((tl === null) || numberp(tl) || f64p(tl) || stringp(tl) || symbolp(tl))) {
        return xaQsCellsWalk(hd, stk, al_wrap((n + 1n)));
      } else {
        return -1n;
      }
    } else if (((hd === null) || numberp(hd) || f64p(hd) || stringp(hd) || symbolp(hd))) {
      if (pairp(tl)) {
        return xaQsCellsWalk(tl, stk, al_wrap((n + 1n)));
      } else if (((tl === null) || numberp(tl) || f64p(tl) || stringp(tl) || symbolp(tl))) {
        if ((stk === null)) {
          return al_wrap((n + 1n));
        } else {
          return xaQsCellsWalk(head(stk), tail(stk), al_wrap((n + 1n)));
        }
      } else {
        return -1n;
      }
    } else {
      return -1n;
    }
  } else if (((x === null) || numberp(x) || f64p(x) || stringp(x) || symbolp(x))) {
    if ((stk === null)) {
      return n;
    } else {
      return xaQsCellsWalk(head(stk), tail(stk), n);
    }
  } else {
    return -1n;
  }
}

/**
 * Count the cons cells of the quoted data on the work stack `stk` while every atom has a static encoding (nil,
 * numbers, strings, symbols); -1 at the first vector or map literal or other value.
 */
export function xaQsCellsLoop(stk: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return n;
  } else {
    return xaQsCellsWalk(head(stk), tail(stk), n);
  }
}

/**
 * True when quoted datum `qv` ships as a lazily unpacked static image: an encodable pair of at least
 * `xa-qs-min-cells` cells.
 */
export function xaQsStaticP(qv: unknown): unknown {
  return (pairp(qv) && al_bool((xaQsCellsLoop([qv], 0n) >= xaQsMinCells())));
}

/** Static quote slot labels added to the quote list `qs` in front of the pre-compile list `old`. */
export function xaQsNewLbls(qs: unknown, old: unknown, mod: unknown, acc: unknown): unknown {
  if (((qs === null) || al_eq(qs, old))) {
    return acc;
  } else {
    const ent = head(qs);
    return xaQsNewLbls(tail(qs), old, mod, (al_truthy(xaQsStaticP(tail(ent))) ? cons(xaObjSym("xq_", head(ent), mod), acc) : acc));
  }
}

/** True when slot label `s` appears in `lbls`. */
export function xaQsLblInP(s: unknown, lbls: unknown): unknown {
  if ((lbls === null)) {
    return null;
  } else if (al_equal(s, head(lbls))) {
    return true;
  } else {
    return xaQsLblInP(s, tail(lbls));
  }
}

/** True when an instruction's operand list `ops` references any static quote slot in `lbls`. */
export function xaQsInsHasP(ops: unknown, lbls: unknown): unknown {
  if ((!pairp(ops))) {
    return null;
  } else if ((stringp(head(ops)) && al_truthy(xaQsLblInP(head(ops), lbls)))) {
    return true;
  } else {
    return xaQsInsHasP(tail(ops), lbls);
  }
}

/**
 * Rewrite one function's final IR so every instruction touching a static quote slot first runs `call xa_qs_chk`,
 * which leaves the flags and all registers intact.
 */
export function xaQsRewriteIr(ir: unknown, lbls: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return reverse(acc);
  } else {
    const ins = head(ir);
    const hit = (pairp(ins) ? xaQsInsHasP(tail(ins), lbls) : null);
    return xaQsRewriteIr(tail(ir), lbls, cons(ins, (al_truthy(hit) ? cons([9n, "xa_qs_chk"], acc) : acc)));
  }
}

/** Resolve non-pair, non-nil, non-small-fixnum atom `x` to `(list lbl tag qmod1 wide-m1 wide-rev1 nwide1)` for `xa-qs-hc-u`. */
// local
function xaQsAtomInfo(x: unknown, qmod: unknown, wideM: unknown, wideRev: unknown, nwide: unknown): unknown {
  if (f64p(x)) {
    const pr = xaCmodAddQuote(x, qmod);
    return [xaObjSym("xq_", head(pr), tail(pr)), 2n, tail(pr), wideM, wideRev, nwide];
  } else if (numberp(x)) {
    if (al_truthy(xaFixnumFits(x))) {
      const hit = (wideM.get(x) ?? null);
      if ((!(hit === null))) {
        return [hit, 2n, qmod, wideM, wideRev, nwide];
      } else {
        const lbl = xaObjSym("xqw_", nwide, qmod);
        return [lbl, 2n, qmod, mapPut(wideM, x, lbl), cons(cons(lbl, (x * 8n)), wideRev), al_wrap((nwide + 1n))];
      }
    } else {
      const pr = xaCmodInternBig(al_str(x), qmod);
      return [xaObjSym("xbig_", head(pr), tail(pr)), 2n, tail(pr), wideM, wideRev, nwide];
    }
  } else if (stringp(x)) {
    if ((al_len(x) === 0n)) {
      return ["rt_val_empty_str", 2n, qmod, wideM, wideRev, nwide];
    } else {
      const pr = xaCmodInternStr(x, qmod);
      return [xaObjSym("xstr_", head(pr), tail(pr)), 4n, tail(pr), wideM, wideRev, nwide];
    }
  } else {
    const low = stringDowncase(al_str(x));
    if (al_equal(low, "t")) {
      return ["rt_val_t", 2n, qmod, wideM, wideRev, nwide];
    } else {
      const pr = xaCmodInternSym(low, qmod);
      return [xaObjSym("xsym_", head(pr), tail(pr)), 2n, tail(pr), wideM, wideRev, nwide];
    }
  }
}

/** Little-endian 8-byte image word for wide fixnum `w` (may exceed fixnum range, split into two 32-bit halves). */
export function xaQsWordBytes(w: unknown): unknown {
  if (((w >= -1152921504606846976n) && (w <= 1152921504606846975n))) {
    return bytesU64(w);
  } else {
    const lo = al_mod(w, 4294967296n);
    const hi = al_mod(al_div((w - lo), 4294967296n), 4294967296n);
    return bytesConcat([bytesU32(lo), bytesU32(hi)]);
  }
}

/** Append packed 8-byte little-endian `[car-w LE32][cdr-w LE32]` onto reversed chunk list `acc`. */
// local
function xaQsPushCell(carW: unknown, cdrW: unknown, acc: unknown): unknown {
  if ((cdrW < 268435456n)) {
    return cons(bytesU64((carW | al_wrap((cdrW << 32n)))), acc);
  } else {
    return cons(bytesU32(cdrW), cons(bytesU32(carW), acc));
  }
}

/**
 * Fused in-place `!map`/`!vec` bottom-up DAG hash-conser for static quotes using unique `(vec)` sentinel `mark`
 * (collision-free since `xa-qs-static-p` rejects vectors), eliminating per-pair vector/HAMT copies and tag conses.
 */
// local
/** @unique srcM: !map, hcF: !map, hcS: !map, misc: !vec */
function xaQsHcU(sq: unknown, rootsRev: unknown, qid: unknown, stk: unknown, wStk: unknown, mark: unknown, srcM: ReadonlyMap<unknown, unknown>, hcF: ReadonlyMap<unknown, unknown>, hcS: ReadonlyMap<unknown, unknown>, misc: readonly unknown[], bytesRev: unknown, ncells: bigint): unknown {
  if ((stk === null)) {
    const roots1 = cons(cons(qid, (head(wStk) >> 3n)), rootsRev);
    if ((sq === null)) {
      return [
        reverse(roots1),
        [
          al_at(misc, 0n),
          srcM,
          al_at(misc, 1n),
          al_at(misc, 2n),
          al_at(misc, 3n),
          al_at(misc, 4n),
          al_at(misc, 5n),
          hcF,
          hcS,
          bytesRev,
          ncells
        ]
      ];
    } else {
      const ent = head(sq);
      return xaQsHcU(tail(sq), roots1, head(ent), [tail(ent)], null, mark, srcM, hcF, hcS, misc, bytesRev, ncells);
    }
  } else {
    const top = head(stk);
    const rem = tail(stk);
    if (al_eq(top, mark)) {
      const cdrW = head(wStk);
      const w1 = tail(wStk);
      const carW = head(w1);
      const w2 = tail(w1);
      const fastP = (al_bool((carW < 1073741824n)) && al_bool((cdrW < 1073741824n)));
      const k = (al_truthy(fastP) ? (al_wrap((carW << 30n)) | cdrW) : ((carW * 4294967296n) + cdrW));
      const hit = (al_truthy(fastP) ? (hcF.get(k) ?? null) : (hcS.get(k) ?? null));
      if ((!(hit === null))) {
        return xaQsHcU(sq, rootsRev, qid, rem, cons((al_wrap((hit << 3n)) | 1n), w2), mark, srcM, hcF, hcS, misc, bytesRev, ncells);
      } else {
        const _chk = (
          (ncells >= 536870912n)
            ? (() => { throw new Error("xa-qs-intern-pair: DAG cell index overflow"); })()
            : null
        );
        return xaQsHcU(sq, rootsRev, qid, rem, cons((al_wrap((ncells << 3n)) | 1n), w2), mark, srcM, (al_truthy(fastP) ? mapPut(hcF, k, ncells) : hcF), (al_truthy(fastP) ? hcS : mapPut(hcS, k, ncells)), misc, xaQsPushCell(carW, cdrW, bytesRev), al_wrap((ncells + 1n)));
      }
    } else if (pairp(top)) {
      return xaQsHcU(sq, rootsRev, qid, cons(head(top), cons(tail(top), cons(mark, rem))), wStk, mark, srcM, hcF, hcS, misc, bytesRev, ncells);
    } else if ((top === null)) {
      return xaQsHcU(sq, rootsRev, qid, rem, cons(7n, wStk), mark, srcM, hcF, hcS, misc, bytesRev, ncells);
    } else if ((numberp(top) && (!f64p(top)) && (top >= -268435456n) && (top <= 268435455n))) {
      const w0 = al_wrap((top * 8n));
      return xaQsHcU(sq, rootsRev, qid, rem, cons(((w0 < 0n) ? (w0 + 4294967296n) : w0), wStk), mark, srcM, hcF, hcS, misc, bytesRev, ncells);
    } else {
      const info = xaQsAtomInfo(top, al_at(misc, 0n), al_at(misc, 3n), al_at(misc, 4n), al_at(misc, 5n));
      const lbl = nth(0n, info);
      const tag = nth(1n, info);
      const m1: readonly unknown[] = vecSet(
        vecSet(vecSet(vecSet(misc, 0n, nth(2n, info)), 3n, nth(3n, info)), 4n, nth(4n, info)),
        5n,
        nth(5n, info)
      ); // !unique
      const hit = (srcM.get(lbl) ?? null);
      if ((!(hit === null))) {
        return xaQsHcU(sq, rootsRev, qid, rem, cons((al_wrap((hit << 3n)) | tag), wStk), mark, srcM, hcF, hcS, m1, bytesRev, ncells);
      } else {
        const idx = al_at(m1, 2n);
        const _chk = (
          (idx >= 536870912n)
            ? (() => { throw new Error("xa-qs-src-word: source table index overflow"); })()
            : null
        );
        const m2: readonly unknown[] = vecSet(vecSet(m1, 1n, cons(lbl, al_at(m1, 1n))), 2n, al_wrap((idx + 1n))); // !unique
        return xaQsHcU(sq, rootsRev, qid, rem, cons((al_wrap((idx << 3n)) | tag), wStk), mark, mapPut(srcM, lbl, idx), hcF, hcS, m2, bytesRev, ncells);
      }
    }
  }
}

/** Hash-cons every static quote of `sq` (`(qid . datum)` entries) into one shared DAG; returns `#(roots-fwd st)`. */
export function xaQsImagesLoop(sq: unknown, rootsRev: unknown, st: unknown): unknown {
  if ((sq === null)) {
    return [reverse(rootsRev), st];
  } else {
    const ent = head(sq);
    const s1 = al_at(st, 1n);
    const s7 = al_at(st, 7n);
    const s8 = al_at(st, 8n);
    const srcM: ReadonlyMap<unknown, unknown> = ((al_len(s1) === 0n) ? new Map() : xaAirCopyToUmap(mapKeys(s1), s1, new Map())); // !unique
    const hcF: ReadonlyMap<unknown, unknown> = ((al_len(s7) === 0n) ? new Map() : xaAirCopyToUmap(mapKeys(s7), s7, new Map())); // !unique
    const hcS: ReadonlyMap<unknown, unknown> = ((al_len(s8) === 0n) ? new Map() : xaAirCopyToUmap(mapKeys(s8), s8, new Map())); // !unique
    const misc: readonly unknown[] = [al_at(st, 0n), al_at(st, 2n), al_at(st, 3n), al_at(st, 4n), al_at(st, 5n), al_at(st, 6n)]; // !unique
    return xaQsHcU(tail(sq), rootsRev, head(ent), [tail(ent)], null, [], srcM, hcF, hcS, misc, al_at(st, 9n), al_at(st, 10n));
  }
}

/** Static quote entries of the emission-ordered quote list `rquos`, kept in order. */
export function xaQsStaticQuos(rquos: unknown, acc: unknown): unknown {
  if ((rquos === null)) {
    return reverse(acc);
  } else if (al_truthy(xaQsStaticP(tail(head(rquos))))) {
    return xaQsStaticQuos(tail(rquos), cons(head(rquos), acc));
  } else {
    return xaQsStaticQuos(tail(rquos), acc);
  }
}

/** Build a map of static quote IDs for O(1) filtering in `xa-qs-eager-quos`. */
export function xaQsQidSet(sq: unknown, m: unknown): unknown {
  if ((sq === null)) {
    return m;
  } else {
    return xaQsQidSet(tail(sq), mapPut(m, head(head(sq)), true));
  }
}

/** The emission-ordered quote list `rquos` without the static entries in `sq-m`: the quotes `xa_init_program` builds. */
export function xaQsEagerQuos(rquos: unknown, sqM: unknown, acc: unknown): unknown {
  if ((rquos === null)) {
    return reverse(acc);
  } else if (sqM.has(head(head(rquos)))) {
    return xaQsEagerQuos(tail(rquos), sqM, acc);
  } else {
    return xaQsEagerQuos(tail(rquos), sqM, cons(head(rquos), acc));
  }
}

/** Prepend wide-fixnum 8-byte data slots onto reversed data accumulator `acc`. */
// local
function xaQsWideItems(ws: unknown, acc: unknown): unknown {
  if ((ws === null)) {
    return acc;
  } else {
    const w = head(ws);
    return xaQsWideItems(tail(ws), cons([48n, xaQsWordBytes(tail(w))], cons([0n, head(w)], acc)));
  }
}

/** Prepend `(root-byte-off+1, &xq_<qid>)` pairs for each static quote onto reversed data accumulator `acc`. */
// local
function xaQsRootItems(roots: unknown, mod: unknown, acc: unknown): unknown {
  if ((roots === null)) {
    return acc;
  } else {
    const r = head(roots);
    return xaQsRootItems(tail(roots), mod, cons(
      [47n, xaObjSym("xq_", head(r), mod)],
      cons([46n, al_wrap((al_wrap((tail(r) * 24n)) + 1n))], acc)
    ));
  }
}

/** Prepend the source table entries (labels in index order) onto `acc`. */
export function xaQsSrcItems(lbls: unknown, acc: unknown): unknown {
  if ((lbls === null)) {
    return acc;
  } else {
    return xaQsSrcItems(tail(lbls), cons([47n, head(lbls)], acc));
  }
}

/**
 * User-data records for the compact global DAG (`xa_qs_state`, wide fixnums, `xa_qs_src`, `xa_qs_roots`, `xqp_all`)
 * followed by the 16-aligned `.bss` target buffer `xa_qs_cells` (moved to NOBITS by `xa-rt-bss-split`).
 */
export function xaQsData(roots: unknown, wideRev: unknown, srcs: unknown, packedBytes: unknown, ncells: unknown, mod: unknown): unknown {
  const bssBytes = (al_wrap((al_wrap((ncells * 24n)) + 15n)) & -16n);
  return reverse(
    (() => {
      const __th_1 = [
        [46n, bssBytes],
        [46n, xaListLen(roots)],
        [46n, ncells],
        [46n, 0n],
        [46n, 0n],
        [46n, 0n],
        [0n, "xa_qs_state"],
        [50n]
      ];
      const __th_2 = xaQsWideItems(reverse(wideRev), __th_1);
      const __th_3 = cons([0n, "xa_qs_src"], __th_2);
      const __th_4 = xaQsSrcItems(srcs, __th_3);
      const __th_5 = cons([0n, "xa_qs_roots"], __th_4);
      const __th_6 = xaQsRootItems(roots, mod, __th_5);
      const __th_7 = cons([0n, "xqp_all"], __th_6);
      const __th_8 = cons([48n, packedBytes], __th_7);
      const __th_9 = cons([51n], __th_8);
      const __th_10 = cons([0n, "xa_qs_cells"], __th_9);
      return cons([49n, bssBytes], __th_10);
    })()
  );
}

/**
 * Append one field unpack of `xa_qs_fix`: load u32 `[rdi+src-off]`, decode tag 1 (DAG cell), 2 (source slot),
 * 4 (static string), or sign-extended small fixnum / nil (7), and store the 64-bit value at `[rdx+dst-off]`.
 */
export function xaQsFixFieldIr(srcOff: unknown, dstOff: unknown, sfx: unknown, acc: unknown): unknown {
  const la = (".Lxa_qs_fa" + sfx);
  const lb = (".Lxa_qs_fb" + sfx);
  const lc = (".Lxa_qs_fc" + sfx);
  const le = (".Lxa_qs_fe" + sfx);
  return xaAsm(
    acc,
    movRm32(0n, 7n, srcOff),
    movRr(9n, 0n),
    andRi(9n, 7n),
    cmpRi(9n, 1n),
    jcc("ne", la),
    shrRi(0n, 3n),
    imulRri(0n, 0n, 24n),
    addRr(0n, 6n),
    addRi(0n, 1n),
    jmp(le),
    label(la),
    cmpRi(9n, 2n),
    jcc("ne", lb),
    shrRi(0n, 3n),
    movRx64(0n, 8n, 0n),
    movRm(0n, 0n, 0n),
    jmp(le),
    label(lb),
    cmpRi(9n, 4n),
    jcc("ne", lc),
    shrRi(0n, 3n),
    movRx64(0n, 8n, 0n),
    addRi(0n, 2n),
    jmp(le),
    label(lc),
    shlRi(0n, 32n),
    sarRi(0n, 32n),
    label(le),
    movMr(2n, dstOff, 0n)
  );
}

/**
 * Raw `xa_qs_chk` / `xa_qs_fix` routines (forward IR). `xa_qs_chk` returns immediately when `[xa_qs_state]` is set;
 * otherwise it takes the spin lock at `[xa_qs_state+8]`, optionally kicks `rt_w2s_qs_pf_kick` on `xa_qs_cells`,
 * runs `xa_qs_fix` to unpack `xqp_all` into `.bss` `xa_qs_cells` and populate all `xq_*` root slots, publishes the
 * flag and unlocks while preserving flags and every register.
 */
export function xaQsRoutinesIr(): unknown {
  const pushfq = bytesByte(156n);
  const popfq = bytesByte(157n);
  const a0 = xaAsm(
    null,
    label("xa_qs_chk"),
    ascii(pushfq),
    push(0n),
    movRrip(0n, "xa_qs_state"),
    testRr(0n, 0n),
    jcc("e", ".Lxa_qs_slow"),
    pop(0n),
    ascii(popfq),
    ret(),
    label(".Lxa_qs_slow"),
    push(3n),
    push(1n),
    push(2n),
    push(6n),
    push(7n),
    push(8n),
    push(9n),
    push(10n),
    push(11n),
    leaRip(3n, "xa_qs_state"),
    movRm(0n, 3n, 16n),
    cmpRi(0n, 1n),
    jcc("ne", ".Lxa_qs_retry"),
    movRgs(0n, 224n),
    push(0n),
    movRr(3n, 4n),
    andRi(4n, -16n),
    leaRip(7n, "xa_qs_state"),
    addRi(7n, 16n),
    leaRip(6n, "xa_qs_cells"),
    movRm(2n, 7n, 24n),
    addRr(2n, 6n),
    call("rt_w2s_qs_pf_kick"),
    movRr(4n, 3n),
    pop(0n),
    movGsr(224n, 0n),
    leaRip(3n, "xa_qs_state"),
    label(".Lxa_qs_retry"),
    movRm(0n, 3n, 0n),
    testRr(0n, 0n),
    jcc("ne", ".Lxa_qs_out"),
    movRi(0n, 0n),
    movRi(1n, 1n),
    lockCmpxchgMr(3n, 8n, 1n),
    jcc("ne", ".Lxa_qs_spin"),
    movRm(0n, 3n, 0n),
    testRr(0n, 0n),
    jcc("ne", ".Lxa_qs_unlock"),
    call("xa_qs_fix"),
    movRi(0n, 1n),
    movMr(3n, 0n, 0n),
    label(".Lxa_qs_unlock"),
    movRi(0n, 0n),
    movMr(3n, 8n, 0n),
    jmp(".Lxa_qs_out"),
    label(".Lxa_qs_spin"),
    pause(),
    jmp(".Lxa_qs_retry"),
    label(".Lxa_qs_out"),
    pop(11n),
    pop(10n),
    pop(9n),
    pop(8n),
    pop(7n),
    pop(6n),
    pop(2n),
    pop(1n),
    pop(3n),
    pop(0n),
    ascii(popfq),
    ret()
  );
  return xaQsFixIr(a0);
}

/**
 * Append leaf `xa_qs_fix` IR onto reversed accumulator `a0` and return the combined forward IR list.
 * Unpacks `xqp_all` into `.bss` `xa_qs_cells` and populates `xa_qs_roots` without touching `rsp`/`rbp`/XMM.
 */
export function xaQsFixIr(a0: unknown): unknown {
  const a1 = xaAsm(
    a0,
    label("xa_qs_fix"),
    leaRip(6n, "xa_qs_cells"),
    movRr(2n, 6n),
    leaRip(7n, "xqp_all"),
    movRm(1n, 3n, 24n),
    leaRip(8n, "xa_qs_src"),
    movRi(11n, 6152n),
    label(".Lxa_qs_cell"),
    testRr(1n, 1n),
    jcc("e", ".Lxa_qs_roots"),
    movMr(2n, 0n, 11n)
  );
  const a2 = xaQsFixFieldIr(4n, 16n, "d", xaQsFixFieldIr(0n, 8n, "a", a1));
  return reverse(
    xaAsm(
      a2,
      addRi(7n, 8n),
      addRi(2n, 24n),
      subRi(1n, 1n),
      jmp(".Lxa_qs_cell"),
      label(".Lxa_qs_roots"),
      leaRip(7n, "xa_qs_roots"),
      movRm(1n, 3n, 32n),
      label(".Lxa_qs_rloop"),
      testRr(1n, 1n),
      jcc("e", ".Lxa_qs_done"),
      movRm(0n, 7n, 0n),
      addRr(0n, 6n),
      movRm(9n, 7n, 8n),
      movMr(9n, 0n, 0n),
      addRi(7n, 16n),
      subRi(1n, 1n),
      jmp(".Lxa_qs_rloop"),
      label(".Lxa_qs_done"),
      ret()
    )
  );
}

/**
 * Startup IR run first in `xa_init_program` when the global DAG has 64Ki+ cells: it calls `rt_w2s_qs_prefault`
 * over the `.bss` cell buffer `[xa_qs_cells, xa_qs_cells + bss_bytes)`.
 */
export function xaQsPrefaultIr(): unknown {
  return reverse(
    xaAsm(
      null,
      leaRip(7n, "xa_qs_state"),
      addRi(7n, 16n),
      leaRip(6n, "xa_qs_cells"),
      movRm(2n, 7n, 24n),
      addRr(2n, 6n),
      call("rt_w2s_qs_prefault")
    )
  );
}

/**
 * `xa-air-m4b-compile-init-program` for the par-fused M4b paths, whose workers rewrote every static quote slot load
 * (`xa-qs-rewrite-ir`). Returns `((cmod . sst) . qs-data)`: static quotes are hash-consed into one compact global
 * DAG unpacked lazily into `.bss` `xa_qs_cells`, while small quotes stay in `xa_init_program`.
 */
export function xaAirM4bCompileInitProgramQs(cmod: unknown, topFn: unknown, sst: unknown): unknown {
  const qmod0 = xaCmodUpd(cmod, _code, null, _cold, null);
  const sq = xaQsStaticQuos(reverse(xaCmodXcmquos(qmod0)), null);
  if ((sq === null)) {
    return cons(xaAirM4bInitProgramCore(qmod0, reverse(xaCmodXcmquos(qmod0)), topFn, sst, null), null);
  } else {
    const st0 = [qmod0, new Map(), null, 0n, new Map(), null, 0n, new Map(), new Map(), null, 0n];
    const ir = xaQsImagesLoop(sq, null, st0);
    const st1 = al_at(ir, 1n);
    const qmod1 = al_at(st1, 0n);
    const ncells = al_at(st1, 10n);
    const preIr = (al_truthy(xaQsPrefaultP(ncells)) ? xaQsPrefaultIr() : null);
    const eager = xaQsEagerQuos(reverse(xaCmodXcmquos(qmod1)), xaQsQidSet(sq, new Map()), null);
    const ipr = xaAirM4bInitProgramCore(qmod1, eager, topFn, sst, preIr);
    const sst2 = xaStreamAddIr(xaQsRoutinesIr(), 4194304n, tail(ipr));
    const packed = bytesConcat(reverse(al_at(st1, 9n)));
    return cons(
      cons(head(ipr), sst2),
      xaQsData(al_at(ir, 0n), al_at(st1, 5n), reverse(al_at(st1, 2n)), packed, ncells, qmod1)
    );
  }
}

/** Build pooled AOT data, then append the separately laid-out static quote images when present. */
export function xaAirM4bUserDataQs(mod: unknown, qsd: unknown): unknown {
  const data = xaBuildUserDataPooled(mod);
  if ((qsd === null)) {
    return data;
  } else {
    return xaAppendFast(data, qsd);
  }
}

/** Compile `xa_init_program` for M4b ELF binaries, honoring `rt_opt_sbworker` skip and 16-byte stack alignment. */
export function xaAirM4bCompileInitProgram(cmod: unknown, topFn: unknown, sst: unknown): unknown {
  const qmod0 = xaCmodUpd(cmod, _code, null, _cold, null);
  return xaAirM4bInitProgramCore(qmod0, reverse(xaCmodXcmquos(qmod0)), topFn, sst, null);
}

/**
 * Init program body over the code-reset module `qmod0`, building the emission-ordered quotes `rquos`; the forward
 * IR `pre-ir` runs right after the prologue, before symbol interning.
 */
export function xaAirM4bInitProgramCore(qmod0: unknown, rquos: unknown, topFn: unknown, sst: unknown, preIr: unknown): unknown {
  const initregs = [3n, 14n, 15n];
  const ctx0 = makeXaFnctx("", "", null, null, 0n, 0n, null, null, null, null, null, initregs, 0n, null);
  if ((xaListLen(rquos) >= 16n)) {
    const pi = xaInitPreinternQuotes(rquos, 0n, 0n, 0n, null, qmod0);
    const maxs = nth(0n, pi);
    const totw = nth(1n, pi);
    const wquos = nth(2n, pi);
    const smod2 = nth(3n, pi);
    const nslots0 = (3n + maxs);
    const nslots = (((nslots0 & 1n) === 0n) ? al_wrap((nslots0 + 1n)) : nslots0);
    const objpfx = xaCmodXcmobjpfx(smod2);
    const pbuf0 = xaAsm(null, label("xa_init_program"));
    const pbuf1 = xaRtProWith(nslots, 0n, pbuf0);
    const pbuf2 = xaInitSymsBuf(reverse(xaCmodXcmsymord(smod2)), objpfx, xaRevPrepend(preIr, pbuf1));
    const pbuf3 = xaInitBigsBuf(reverse(xaCmodXcmbigord(smod2)), objpfx, pbuf2);
    const sst1 = xaStreamAddIr(xaPeepholeForMod(reverse(pbuf3), smod2), 4194304n, sst);
    const sst2 = xaInitStreamParQuotes(wquos, rquos, totw, 0n, xaCmodO2P(smod2), smod2, 4194304n, sst1);
    const fbuf = xaAsm(null, call("rt_freeze_const_globals"));
    const topcode = ((xaCmodXcmtops(smod2) === null) ? null : xaAsm(null, call(("xfn_" + topFn))));
    const tpr = xaEmitInitTopcode(topcode, true, smod2, fbuf);
    const smod2b = tail(tpr);
    const tbuf = xaRtEpiOnto(head(tpr));
    const sst3 = xaStreamAddIr(xaPeepholeForMod(reverse(tbuf), smod2b), 4194304n, sst2);
    const smod3 = xaCmodUpd(smod2b, _code, null);
    return cons(smod3, sst3);
  } else {
    const rq = xaInitQuotesLoop(rquos, ctx0, qmod0);
    const ctx2 = head(rq);
    const qmod1 = tail(rq);
    const quocode = reverse(xaCmodXcmcode(qmod1));
    const smod2 = xaCmodUpd(qmod1, _code, null);
    const objpfx = xaCmodXcmobjpfx(smod2);
    const nslots0 = (3n + xaFnctxXfcmaxslot(ctx2));
    const nslots = (((nslots0 & 1n) === 0n) ? al_wrap((nslots0 + 1n)) : nslots0);
    const buf = xaAsm(null, label("xa_init_program"));
    const buf_2 = xaRtProWith(nslots, 0n, buf);
    const buf_3 = xaInitSymsBuf(reverse(xaCmodXcmsymord(smod2)), objpfx, xaRevPrepend(preIr, buf_2));
    const buf_4 = xaInitBigsBuf(reverse(xaCmodXcmbigord(smod2)), objpfx, buf_3);
    const buf_5 = xaRevPrepend(quocode, buf_4);
    const buf_6 = xaAsm(buf_5, call("rt_freeze_const_globals"));
    const topcode = ((xaCmodXcmtops(smod2) === null) ? null : xaAsm(null, call(("xfn_" + topFn))));
    const tpr = xaEmitInitTopcode(topcode, true, smod2, buf_6);
    const smod2b = tail(tpr);
    const buf_7 = xaRtEpiOnto(head(tpr));
    const opt = xaPeepholeForMod(reverse(buf_7), smod2b);
    const sst2 = xaStreamAddIr(opt, 4194304n, sst);
    const smod3 = xaCmodUpd(smod2b, _code, null);
    return cons(smod3, sst2);
  }
}

/** Resolve referenced builtin closure labels (`rt_clo_*`) to their underlying runtime function names as tree-shaking roots. */
export function xaAirM4bBcloTargetFns(refs: unknown, tbl: unknown, acc: unknown): unknown {
  if ((refs === null)) {
    return acc;
  } else {
    const hit = xaSbGet(head(refs), tbl);
    if ((hit === null)) {
      return xaAirM4bBcloTargetFns(tail(refs), tbl, acc);
    } else {
      return xaAirM4bBcloTargetFns(tail(refs), tbl, cons(nth(0n, tail(hit)), acc));
    }
  }
}

/** Deduplicate a concatenated list of builtin closure label names while preserving first-seen order. */
export function xaAirM4bMergeBclosLoop(xs: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const x = head(xs);
    if ((xaSbGet(x, seen) === null)) {
      return xaAirM4bMergeBclosLoop(tail(xs), xaSbPut(x, true, seen), cons(x, acc));
    } else {
      return xaAirM4bMergeBclosLoop(tail(xs), seen, acc);
    }
  }
}

/** Merge two builtin-closure reference lists without duplicates. */
export function xaAirM4bMergeBclos(a: unknown, b: unknown): unknown {
  return xaAirM4bMergeBclosLoop(xaAppendFast(a, b), new Map(), null);
}

/** Runtime functions the fixed M4b trampolines, startup and CLI paths call in every static ELF, whatever the program. */
export function xaAirM4bStaticRtRoots(): unknown {
  return [
    "rt_gc_run",
    "rt_intern_buf",
    "rt_err_notfn",
    "rt_err_arity",
    "rt_err_arity_clo",
    "rt_err_type",
    "rt_err_i64_val",
    "rt_err_catch_depth",
    "rt_fatal_str",
    "rt_b_vec",
    "rt_arena_unwind_to",
    "rt_arena_unwind_to_depth",
    "rt_sigaction_ign_pipe",
    "rt_init_main_stk",
    "rt_w1s_init_heap",
    "rt_freeze_const_globals",
    "rt_find_export",
    "rt_write_cstr",
    "rt_write_all",
    "rt_w1s_str_from_cstr",
    "rt_b_cons",
    "rt_b_reverse",
    "rt_prim_oob",
    "rt_sb_stack_err",
    "rt_alloc",
    "rt_alloc_slow",
    "rt_rem_slot",
    "rt_cli_env_telemetry",
    "rt_print_profile"
  ];
}

/** Minimal startup roots for compact shaken static ELFs (`dd-p` adds `m4b_parse_cli_dashdash` deps when `cli-args` is live). */
export function xaAirM4bStaticRtRootsCompact(ddP: unknown): unknown {
  const base = [
    "rt_intern_buf",
    "rt_freeze_const_globals",
    "rt_sigaction_ign_pipe",
    "rt_init_main_stk",
    "rt_w1s_init_heap",
    "rt_find_export",
    "rt_write_cstr",
    "rt_write_all",
    "rt_cli_env_telemetry",
    "rt_print_profile",
    "rt_fatal_str",
    "rt_call_clo"
  ];
  if (al_truthy(ddP)) {
    return cons("rt_w1s_str_from_cstr", cons("rt_b_cons", base));
  } else {
    return base;
  }
}

/** Runtime calls only the generic startup dispatcher emits; an exported xa-cli-main already owns argument handling. */
export function xaAirM4bGenericCliRoots(): unknown {
  return [
    "rt_cstr_to_num",
    "rt_b_parse_lisp",
    "rt_cli_args_list",
    "rt_apply_list",
    "rt_w1s_str_from_cstr",
    "rt_b_cons",
    "rt_b_reverse",
    "rt_cli_file_arg",
    "rt_cli_aln_file_arg",
    "rt_cli_aln_manifest",
    "rt_cli_validate_flags",
    "rt_cli_run_repl",
    "rt_cli_run_comp_daemon",
    "rt_cli_emit_result"
  ];
}

/** Check every exported function in `names` against `funs`: mode `'zero` requires arity == 0, `'repl` checks arity == 2 or -1. */
// local
function xaAirM4bExportsArityLoop(names: unknown, cmod: unknown, funs: unknown, mode: unknown): unknown {
  if ((names === null)) {
    return al_eq(mode, sym("zero"));
  } else {
    const nm = head(names);
    if ((!(al_truthy(xaAirM4bExportP(cmod, nm))))) {
      return xaAirM4bExportsArityLoop(tail(names), cmod, funs, mode);
    } else {
      const rec = xaSbGetVal(nm, funs);
      const ar = (pairp(rec) ? nth(1n, rec) : -1n);
      if (al_eq(mode, sym("zero"))) {
        if ((numberp(ar) && (ar === 0n))) {
          return xaAirM4bExportsArityLoop(tail(names), cmod, funs, mode);
        } else {
          return null;
        }
      } else if ((numberp(ar) && ((ar === 2n) || (ar === -1n)))) {
        return true;
      } else {
        return xaAirM4bExportsArityLoop(tail(names), cmod, funs, mode);
      }
    }
  }
}

/** True when every exported function in `cmod` has fixed arity 0 (so CLI argument flags cannot invoke any export). */
export function xaAirM4bExportsAllZeroP(cmod: unknown): unknown {
  return (
    (!(cmod === null))
      ? xaAirM4bExportsArityLoop(xaCmodXcmfunord(cmod), cmod, xaCmodXcmfuns(cmod), sym("zero"))
      : null
  );
}

/** True when at least one exported function in `cmod` can serve as a 2-arg `--repl-step` handler (arity 2 or variadic). */
export function xaAirM4bExportsHasReplStepP(cmod: unknown): unknown {
  return (
    (!(cmod === null))
      ? xaAirM4bExportsArityLoop(xaCmodXcmfunord(cmod), cmod, xaCmodXcmfuns(cmod), sym("repl"))
      : null
  );
}

/** Compute the shaken x86-64 trampoline bitmask from `cli-main-p`, kept runtime set `rt-kept`, `u-refs`, and `bclo-refs0`. */
export function xaAirM4bTrampMaskFromKept(cliMainP: unknown, rtKept: unknown, uRefs: unknown, bcloRefs0: unknown): unknown {
  const m0 = (al_truthy(cliMainP) ? 1n : 0n);
  const m1 = (al_truthy(xaSbHasP("rt_gc_run", rtKept)) ? (m0 | 2n) : m0);
  const tryP = al_or(
    xaSbHasP("rt_b_xa_try", rtKept),
    () => al_or(
      xaAirRtRefsUseTryP(uRefs),
      () => al_or(
        xaSbHasP("rt_w2p_try_fresh_arena", rtKept),
        () => xaSbHasP("rt_w2p_exec_future_inline_try", rtKept)
      )
    )
  );
  const catchP = (
    (!al_truthy(tryP))
      ? al_or(
        xaSbHasP("rt_catch_barrier", rtKept),
        () => al_or(
          xaSbHasP("rt_unwind_return", rtKept),
          () => al_or(
            xaSbHasP("rt_bad_ret", rtKept),
            () => al_or(
              xaSbHasP("rt_w2p_call_clo_barrier", rtKept),
              () => al_or(
                xaAirRtInListP("rt_catch_barrier", uRefs),
                () => xaAirRtInListP("rt_unwind_return", uRefs)
              )
            )
          )
        )
      )
      : null
  );
  const m2 = (al_truthy(tryP) ? (m1 | 4n) : (al_truthy(catchP) ? (m1 | 1024n) : m1));
  const m3 = (
    (al_truthy(xaSbHasP("rt_clone_thread", rtKept)) ||
      al_truthy(xaSbHasP("rt_pal_spawn_thread", rtKept)) ||
      al_truthy(xaSbHasP("rt_pal_thread_spawn", rtKept)))
      ? (m2 | 8n)
      : m2
  );
  const m4 = (
    (al_truthy(xaSbHasP("rt_tail_guard", rtKept)) ||
      al_truthy(xaSbHasP("rt_tail_guard_chk", rtKept)) ||
      al_truthy(xaAirRtInListP("rt_tail_guard", uRefs)))
      ? (m3 | 32n)
      : m3
  );
  const m5 = (
    (al_truthy(xaSbHasP("rt_call_clo_vec", rtKept)) ||
      al_truthy(xaSbHasP("rt_b_apply", rtKept)) ||
      al_truthy(xaSbHasP("rt_w1s_apply", rtKept)) ||
      al_truthy(xaSbHasP("rt_apply_list", rtKept)) ||
      al_truthy(xaSbHasP("rt_apply_list_plain", rtKept)) ||
      al_truthy(xaSbHasP("rt_w2p_task_vec_entry", rtKept)) ||
      al_truthy(xaSbHasP("rt_call_clo_task_vec", rtKept)))
      ? (m4 | 64n)
      : m4
  );
  const m6 = (
    (al_truthy(xaSbHasP("rt_b_cli_args", rtKept)) ||
      al_truthy(xaAirRtInListP("rt_b_cli_args", uRefs)) ||
      al_truthy(xaAirRtInListP("rt_clo_cli_args", bcloRefs0)))
      ? (m5 | 128n)
      : m5
  );
  const sbljP = (
    al_truthy(tryP)
      ? tryP
      : al_or(
        xaSbHasP("rt_fatal_str", rtKept),
        () => al_or(
          xaSbHasP("rt_b_error", rtKept),
          () => al_or(
            xaSbHasP("rt_w2s_error_uncaught", rtKept),
            () => al_or(
              xaSbHasP("rt_sb_longjmp", rtKept),
              () => al_or(xaSbHasP("rt_jit_invoke_tramp", rtKept), () => xaSbHasP("rt_w2p_actor_catch", rtKept))
            )
          )
        )
      )
  );
  const m7 = (al_truthy(sbljP) ? (m6 | 256n) : m6);
  const m8 = (
    (al_truthy(xaSbHasP("rt_crc32c_raw", rtKept)) || al_truthy(xaSbHasP("rt_crc32c_hw", rtKept)))
      ? (m7 | 512n)
      : m7
  );
  const m9 = (
    (al_truthy(xaSbHasP("rt_w1d_vec_writable", rtKept)) ||
      al_truthy(xaSbHasP("rt_x64_wr_slow", rtKept)) ||
      al_truthy(xaAirRtInListP("rt_w1d_vec_writable", uRefs)))
      ? (m8 | 2048n)
      : m8
  );
  const m10 = (
    (al_truthy(xaSbHasP("rt_soft_f64_floor", rtKept)) ||
      al_truthy(xaSbHasP("rt_soft_f64_ceil", rtKept)) ||
      al_truthy(xaSbHasP("rt_soft_f64_trunc", rtKept)) ||
      al_truthy(xaSbHasP("rt_soft_f64_round", rtKept)) ||
      al_truthy(xaSbHasP("rt_b_f64_floor", rtKept)) ||
      al_truthy(xaSbHasP("rt_b_f64_ceil", rtKept)) ||
      al_truthy(xaSbHasP("rt_b_f64_trunc", rtKept)) ||
      al_truthy(xaAirRtInListP("rt_soft_f64_floor", uRefs)) ||
      al_truthy(xaAirRtInListP("rt_soft_f64_ceil", uRefs)) ||
      al_truthy(xaAirRtInListP("rt_soft_f64_trunc", uRefs)) ||
      al_truthy(xaAirRtInListP("rt_has_sse41", uRefs)))
      ? (m9 | 4096n)
      : m9
  );
  if (al_truthy(xaAirRtInListP("rt_has_avx512vl_dq", uRefs))) {
    return (m10 | 8192n);
  } else {
    return m10;
  }
}

/** Prove the startup lookup for export name `nm` succeeds using the exact export rules of `xa-build-user-data`. */
export function xaAirM4bExportP(cmod: unknown, nm: unknown): unknown {
  return (
    al_truthy(xaSbHasP(nm, xaCmodXcmfuns(cmod)))
      ? (
        al_truthy(xaStrInListP(nm, xaCmodXcmfunord(cmod)))
          ? (() => {
            const exps = xaCmodXcmexports(cmod);
            if ((exps === null)) {
              return al_bool((xaSbGetVal(nm, xaCmodXcmlocals(cmod)) === null));
            } else {
              return xaStrInListP(nm, exps);
            }
          })()
          : null
      )
      : null
  );
}

/** Prove the startup lookup succeeds using the same export rules as xa-build-user-data, not mere name presence. */
export function xaAirM4bMainExportP(cmod: unknown): unknown {
  return xaAirM4bExportP(cmod, "xa-cli-main");
}

/** True when `cmod` exports both `--compile-daemon` hooks (`xa-daemon-prefix` and `xa-daemon-compile`). */
export function xaAirM4bDaemonExportP(cmod: unknown): unknown {
  return (
    al_truthy(xaAirM4bExportP(cmod, "xa-daemon-prefix"))
      ? xaAirM4bExportP(cmod, "xa-daemon-compile")
      : null
  );
}

/** Build the set of runtime functions directly called by M4b trampolines, quote/bignum init, and builtin closures for RT tree-shaking. */
export function xaAirM4bExtraRootsOpts(cmod: unknown, bcloRefs: unknown, bcloTbl: unknown, usesJitP: unknown): unknown {
  const base = xaAirM4bStaticRtRoots();
  const r0a = (al_truthy(xaAirM4bMainExportP(cmod)) ? base : xaRevPrepend(xaAirM4bGenericCliRoots(), base));
  const r0 = (
    al_truthy(usesJitP)
      ? cons("rt_sandbox_worker_main", cons("rt_w2s_jit_cli_exec", cons("rt_w2s_jit_cli_cleanup", r0a)))
      : r0a
  );
  const __th_1 = ((xaCmodXcmbigord(cmod) === null) ? r0 : cons("rt_cstr_to_num", r0));
  const __th_2 = xaAirRtScanQuosRoots(xaCmodXcmquos(cmod), null, __th_1);
  return xaAirM4bBcloTargetFns(bcloRefs, bcloTbl, __th_2);
}

/** True when the shaken runtime retains any SHA-256 routine that calls `rt_sha256_blocks_shani`. */
// local
function xaRtShaniNeededP(rtNames: unknown): unknown {
  return xaAirM4bRtShaniNeededP(rtNames);
}

/**
 * Emit minimal fallback stubs for shaken-out JIT/sandbox CLI entrypoints (`rt_sandbox_worker_main`, `rt_w2s_jit_cli_*`) in non-JIT M4b builds.
 * `rt-names` is the name -> t membership map of the kept runtime routines.
 */
export function xaAirM4bNonjitStubsIr(rtNames: unknown): unknown {
  const a0 = null;
  const a1 = (
    (xaSbHasP("rt_sandbox_worker_main", rtNames) === null)
      ? xaAsm(a0, label("rt_sandbox_worker_main"), movRi(7n, 1n), movRi(0n, 231n), syscall())
      : a0
  );
  const a2 = (
    (!(al_truthy(xaSbHasP("rt_w2s_jit_cli_exec", rtNames)) ||
      al_truthy(xaSbHasP("rt_aot_jit_cli_exec", rtNames))))
      ? xaAsm(a1, label("rt_w2s_jit_cli_exec"), movRi(7n, 1n), movRi(0n, 231n), syscall())
      : a1
  );
  const a3 = (
    (xaSbHasP("rt_w2s_jit_cli_cleanup", rtNames) === null)
      ? xaAsm(a2, label("rt_w2s_jit_cli_cleanup"), ret())
      : a2
  );
  const base = reverse(xaAirM4bStandaloneJitStubs(xaAirRtStandaloneJitAlts(), rtNames, a3));
  const withShani = (
    al_truthy(xaRtShaniNeededP(rtNames))
      ? xaAppendFast(base, reverse(xaAirM4bTrampShaniOnlyIr(null)))
      : base
  );
  const withAead = (al_truthy(xaRtAeadNeededP(rtNames)) ? xaAppendFast(withShani, xaRtAeadX64Ir()) : withShani);
  const withEcc = (al_truthy(xaRtEccNeededP(rtNames)) ? xaAppendFast(withAead, xaRtEccX64Ir()) : withAead);
  const withModexp = (al_truthy(xaRtModexpNeededP(rtNames)) ? xaAppendFast(withEcc, xaRtModexpX64Ir()) : withEcc);
  if (al_truthy(xaRtFfiBmi2NeededP(rtNames))) {
    return xaAppendFast(withModexp, xaRtFfiBmi2X64Ir());
  } else {
    return withModexp;
  }
}

/** Emit the 16 `rt_err_i64_r0..15` compatibility stubs jumping to `rt_err_not_num` for JIT-emitted code in M4b binaries. */
export function xaAirM4bJitErrI64Stubs(i: unknown, acc: unknown): unknown {
  if ((i > 15n)) {
    return acc;
  } else {
    return xaAirM4bJitErrI64Stubs((i + 1n), xaAsm(acc, label(("rt_err_i64_r" + al_str(i))), jmp("rt_err_not_num")));
  }
}

/** Emit JIT runtime compatibility bridges (`rt_bytes_notstr`, `rt_cons_slow`, `rt_f64_xmm0_to_int`, `rt_err_i64_r*`) and AEAD + ECC HW leaves for M4b. */
export function xaAirM4bJitCompatIr(): unknown {
  return xaAppendFast(
    reverse(
      xaAirM4bJitErrI64Stubs(0n, xaAsm(
        null,
        label("rt_bytes_notstr"),
        jmp("rt_err_not_str"),
        label("rt_f64_xmm0_to_int"),
        movqRx(1n, 0n),
        shrRi(1n, 52n),
        andRi(1n, 2047n),
        cmpRi(1n, 2047n),
        jcc("e", "rt_err_type"),
        cvttsd2siRx(7n, 0n),
        movRi(1n, 1n),
        shlRi(1n, 63n),
        cmpRr(7n, 1n),
        jcc("ne", "rt_i64_to_val"),
        movqRx(1n, 0n),
        movRi(2n, 50144n),
        shlRi(2n, 48n),
        cmpRr(1n, 2n),
        jcc("ne", "rt_err_type"),
        jmp("rt_i64_to_val")
      ))
    ),
    xaAppendFast(
      reverse(xaAirM4bTrampShaniOnlyIr(null)),
      xaAppendFast(
        xaRtAeadX64Ir(),
        xaAppendFast(xaRtEccX64Ir(), xaAppendFast(xaRtModexpX64Ir(), xaRtFfiBmi2X64Ir()))
      )
    )
  );
}

/** Append unseen string references from `xs` into `acc` while updating the deduplication map `seen`. */
export function xaAirM4bDedupRefsLoop(xs: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(seen, acc);
  } else {
    const x = head(xs);
    if ((stringp(x) && (xaSbGet(x, seen) === null))) {
      return xaAirM4bDedupRefsLoop(tail(xs), xaSbPut(x, true, seen), cons(x, acc));
    } else {
      return xaAirM4bDedupRefsLoop(tail(xs), seen, acc);
    }
  }
}

/** Scan newly prepended prefix `[cur .. stop)` of a bclo accumulator for full-runtime references in O(delta). */
// local
function xaAirM4bAnyFullRtUntilP(cur: unknown, stop: unknown): unknown {
  if (((cur === null) || al_eq(cur, stop))) {
    return null;
  } else if (al_truthy(xaAirM4bFullRuntimeRefP(head(cur)))) {
    return true;
  } else {
    return xaAirM4bAnyFullRtUntilP(tail(cur), stop);
  }
}

/**
 * Lower one fused worker chunk `hfuncs` through H-opt -> H2L -> L-opt -> optional `--profile` fid tag,
 * collecting runtime-shaker refs, builtin-closure refs (or raw `"rt_clo_*"` candidates when `bclo-tbl` is `'raw`),
 * optional `hrel` param metadata (`meta`), and JIT usage. Returns `(list lfuncs jit bseen bacc rt-acc meta)`.
 */
// local
function xaAirM4bParFusedLowerLoop(hfuncs: unknown, dataKinds: unknown, bcloTbl: unknown, jitP: unknown, bcloSeen: unknown, bcloAcc: unknown, rtSeen: unknown, rtAcc: unknown, pctx: unknown, kdCtx: unknown, meta: unknown, acc: unknown): unknown {
  if ((hfuncs === null)) {
    return [reverse(acc), jitP, bcloSeen, bcloAcc, rtAcc, meta];
  } else {
    const it = head(hfuncs);
    const afn2 = (
      al_eq(head(it), sym("ptw-l"))
        ? xaAirOptKdApplyOne(tail(it), kdCtx)
        : xaAirOptKdApplyOne(xaAirH2lFnWithData(xaAirOptHFnDk(it, dataKinds), dataKinds), kdCtx)
    );
    const meta1 = ((meta === null) ? null : xaAirM4bHrelMetaPush(afn2, kdCtx, meta));
    const afn3 = (al_eq(head(it), sym("ptw-l")) ? xaAirM4bOptLFnPostRo(afn2, null) : xaAirM4bOptLFn(afn2));
    const afn4 = ((pctx === null) ? afn3 : xaAirAttachProfFidOne(afn3, head(pctx), tail(pctx)));
    const blks = xaAirFnBlocks(afn3);
    const nb = xaAirVNblks(blks);
    const fnRefs = (al_truthy(jitP) ? null : xaAirRtShakeScanBlks(blks, 0n, nb, null));
    const br = (
      al_truthy(jitP)
        ? cons(bcloSeen, bcloAcc)
        : xaAirM4bCollectBlksBclos(blks, nb, bcloTbl, bcloSeen, bcloAcc)
    );
    const nbSeen = head(br);
    const nbAcc = tail(br);
    const jit1 = (
      al_truthy(jitP)
        ? jitP
        : al_or(
          xaAirRtJitFnNameP(xaAirFnName(afn3)),
          () => al_or(xaAirM4bAnyFullRuntimeRefP(fnRefs), () => xaAirM4bAnyFullRtUntilP(nbAcc, bcloAcc))
        )
    );
    const rr = (al_truthy(jit1) ? cons(rtSeen, rtAcc) : xaAirM4bDedupRefsLoop(fnRefs, rtSeen, rtAcc));
    return xaAirM4bParFusedLowerLoop(tail(hfuncs), dataKinds, bcloTbl, jit1, nbSeen, nbAcc, head(rr), tail(rr), pctx, kdCtx, meta1, cons(afn4, acc));
  }
}

/** Compile and stream already-lowered chunk `lfuncs` with chunk-wide GC and no-heap-regs facts. */
// local
function xaAirM4bParFusedBeLoop(lfuncs: unknown, fnLblMap: unknown, dataMap: unknown, mod: unknown, sst: unknown, sdefs: unknown, target: unknown, nogcFns: unknown, nhrCtx: unknown): unknown {
  if ((lfuncs === null)) {
    return [mod, sst, sdefs];
  } else {
    const res = xaBeX64CompileFnWithFactsNhr(
      head(lfuncs),
      fnLblMap,
      dataMap,
      mod,
      null,
      null,
      target,
      null,
      nogcFns,
      nhrCtx
    );
    if (al_truthy(xaAirErrP(res))) {
      throw new Error(tail(res));
    } else {
      const payload = tail(res);
      const irList = nth(0n, payload);
      const newMod = nth(1n, payload);
      const opt0 = xaPeepholeO2(irList);
      const nq = xaCmodXcmquos(newMod);
      const qsl = (al_eq(nq, xaCmodXcmquos(mod)) ? null : xaQsNewLbls(nq, xaCmodXcmquos(mod), newMod, null));
      const opt = ((qsl === null) ? opt0 : xaQsRewriteIr(opt0, qsl, null));
      const streamed = xaParStreamFn(opt, sst, sdefs);
      const nsst = head(streamed);
      const nsdefs = tail(streamed);
      return xaAirM4bParFusedBeLoop(tail(lfuncs), fnLblMap, dataMap, xaParResetCode(newMod), nsst, nsdefs, target, nogcFns, nhrCtx);
    }
  }
}

/**
 * Fast 1-pass streaming fused M4b worker loop for known full-JIT builds (`jit-p` already true, `meta` nil), skipping dead
 * runtime-shaker and builtin-closure scans per function while preserving exact output code and quote rewrites.
 */
// local
function xaAirM4bParFusedStreamJitLoop(hfuncs: unknown, dataKinds: unknown, fnLblMap: unknown, dataMap: unknown, mod: unknown, sst: unknown, sdefs: unknown, target: unknown, ptwNogc: unknown, nhrCtx: unknown, bcloSeen: unknown, bcloAcc: unknown, rtAcc: unknown, pctx: unknown, kdCtx: unknown): unknown {
  if ((hfuncs === null)) {
    return [mod, sst, sdefs, true, bcloSeen, bcloAcc, rtAcc, null];
  } else {
    const it = head(hfuncs);
    const afn2 = (
      al_eq(head(it), sym("ptw-l"))
        ? ((kdCtx === null) ? tail(it) : xaAirOptKdApplyOne(tail(it), kdCtx))
        : (() => {
          const l0 = xaAirH2lFnWithData(xaAirOptHFnDk(it, dataKinds), dataKinds);
          if ((kdCtx === null)) {
            return l0;
          } else {
            return xaAirOptKdApplyOne(l0, kdCtx);
          }
        })()
    );
    const afn3 = (al_eq(head(it), sym("ptw-l")) ? xaAirM4bOptLFnPostRo(afn2, null) : xaAirM4bOptLFn(afn2));
    const afn4 = ((pctx === null) ? afn3 : xaAirAttachProfFidOne(afn3, head(pctx), tail(pctx)));
    const res = xaBeX64CompileFnWithFactsNhr(
      afn4,
      fnLblMap,
      dataMap,
      mod,
      null,
      null,
      target,
      null,
      ptwNogc,
      nhrCtx
    );
    if (al_truthy(xaAirErrP(res))) {
      throw new Error(tail(res));
    } else {
      const payload = tail(res);
      const irList = nth(0n, payload);
      const newMod = nth(1n, payload);
      const opt0 = xaPeepholeO2(irList);
      const nq = xaCmodXcmquos(newMod);
      const qsl = (al_eq(nq, xaCmodXcmquos(mod)) ? null : xaQsNewLbls(nq, xaCmodXcmquos(mod), newMod, null));
      const opt = ((qsl === null) ? opt0 : xaQsRewriteIr(opt0, qsl, null));
      const streamed = xaParStreamFn(opt, sst, sdefs);
      return xaAirM4bParFusedStreamJitLoop(tail(hfuncs), dataKinds, fnLblMap, dataMap, xaParResetCode(newMod), head(streamed), tail(streamed), target, ptwNogc, nhrCtx, bcloSeen, bcloAcc, rtAcc, pctx, kdCtx);
    }
  }
}

/**
 * Streaming 1-pass fused M4b worker loop for large chunks (>128 fns): drops each AIR-L function immediately after
 * codegen so nursery/GC pressure stays O(1), while forwarding whole-PTW `ptw-nogc` + `nhr-ctx` facts.
 */
// local
function xaAirM4bParFusedStreamLoop(hfuncs: unknown, dataKinds: unknown, fnLblMap: unknown, dataMap: unknown, bcloTbl: unknown, mod: unknown, sst: unknown, sdefs: unknown, target: unknown, ptwNogc: unknown, nhrCtx: unknown, jitP: unknown, bcloSeen: unknown, bcloAcc: unknown, rtSeen: unknown, rtAcc: unknown, pctx: unknown, kdCtx: unknown, meta: unknown): unknown {
  if ((hfuncs === null)) {
    return [mod, sst, sdefs, jitP, bcloSeen, bcloAcc, rtAcc, meta];
  } else if ((al_truthy(jitP) && (meta === null))) {
    return xaAirM4bParFusedStreamJitLoop(hfuncs, dataKinds, fnLblMap, dataMap, mod, sst, sdefs, target, ptwNogc, nhrCtx, bcloSeen, bcloAcc, rtAcc, pctx, kdCtx);
  } else {
    const it = head(hfuncs);
    const afn2 = (
      al_eq(head(it), sym("ptw-l"))
        ? xaAirOptKdApplyOne(tail(it), kdCtx)
        : xaAirOptKdApplyOne(xaAirH2lFnWithData(xaAirOptHFnDk(it, dataKinds), dataKinds), kdCtx)
    );
    const meta1 = ((meta === null) ? null : xaAirM4bHrelMetaPush(afn2, kdCtx, meta));
    const afn3 = (al_eq(head(it), sym("ptw-l")) ? xaAirM4bOptLFnPostRo(afn2, null) : xaAirM4bOptLFn(afn2));
    const afn4 = ((pctx === null) ? afn3 : xaAirAttachProfFidOne(afn3, head(pctx), tail(pctx)));
    const blks = xaAirFnBlocks(afn3);
    const nb = xaAirVNblks(blks);
    const fnRefs = (al_truthy(jitP) ? null : xaAirRtShakeScanBlks(blks, 0n, nb, null));
    const br = (
      al_truthy(jitP)
        ? cons(bcloSeen, bcloAcc)
        : xaAirM4bCollectBlksBclos(blks, nb, bcloTbl, bcloSeen, bcloAcc)
    );
    const nbSeen = head(br);
    const nbAcc = tail(br);
    const jit1 = (
      al_truthy(jitP)
        ? jitP
        : al_or(
          xaAirRtJitFnNameP(xaAirFnName(afn3)),
          () => al_or(xaAirM4bAnyFullRuntimeRefP(fnRefs), () => xaAirM4bAnyFullRtUntilP(nbAcc, bcloAcc))
        )
    );
    const rr = (al_truthy(jit1) ? cons(rtSeen, rtAcc) : xaAirM4bDedupRefsLoop(fnRefs, rtSeen, rtAcc));
    const afn4b = (
      ((!al_truthy(jitP)) &&
        (!al_truthy(jit1)) &&
        (!(kdCtx === null)) &&
        (xaCmodSandboxP(mod) === null))
        ? xaAirOptNoSb2Fn(afn4)
        : afn4
    );
    const res = xaBeX64CompileFnWithFactsNhr(
      afn4b,
      fnLblMap,
      dataMap,
      mod,
      null,
      null,
      target,
      null,
      ptwNogc,
      nhrCtx
    );
    if (al_truthy(xaAirErrP(res))) {
      throw new Error(tail(res));
    } else {
      const payload = tail(res);
      const irList = nth(0n, payload);
      const newMod = nth(1n, payload);
      const opt0 = xaPeepholeO2(irList);
      const nq = xaCmodXcmquos(newMod);
      const qsl = (al_eq(nq, xaCmodXcmquos(mod)) ? null : xaQsNewLbls(nq, xaCmodXcmquos(mod), newMod, null));
      const opt = ((qsl === null) ? opt0 : xaQsRewriteIr(opt0, qsl, null));
      const streamed = xaParStreamFn(opt, sst, sdefs);
      return xaAirM4bParFusedStreamLoop(tail(hfuncs), dataKinds, fnLblMap, dataMap, bcloTbl, xaParResetCode(newMod), head(streamed), tail(streamed), target, ptwNogc, nhrCtx, jit1, nbSeen, nbAcc, head(rr), tail(rr), pctx, kdCtx, meta1);
    }
  }
}

/** Union two optional string-set maps (`a` and `b`), returning nil when both are empty. */
// local
function xaAirM4bUnionSets(a: unknown, b: unknown): unknown {
  if ((a === null)) {
    return b;
  } else if ((b === null)) {
    return a;
  } else {
    return xaAirM4bUnionKeys(mapKeys(b), a);
  }
}

// local
function xaAirM4bUnionKeys(ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaAirM4bUnionKeys(tail(ks), mapPut(acc, head(ks), true));
  }
}

/** Merge chunk-local `nhr-ctx` with precomputed whole-PTW `nhr-m` (`nil` or map). */
// local
function xaAirM4bMergeNhrCtx(nhrCtx: unknown, ptwNhr: unknown, target: unknown): unknown {
  if ((ptwNhr === null)) {
    return nhrCtx;
  } else if ((pairp(nhrCtx) && al_truthy(xaCmodMapP(head(nhrCtx))))) {
    return cons(xaAirM4bUnionSets(head(nhrCtx), ptwNhr), tail(nhrCtx));
  } else {
    return cons(ptwNhr, xaAirRaTargetX64ForNhr(target));
  }
}

/** Fused M4b worker inner loop with optional precomputed whole-PTW facts and optional `hrel` metadata capture (`want-meta`). */
export function xaAirM4bParFusedChunkLoopMeta(hfuncs: unknown, dataKinds: unknown, fnLblMap: unknown, dataMap: unknown, bcloTbl: unknown, mod: unknown, sst: unknown, sdefs: unknown, target: unknown, jitP: unknown, bcloSeen: unknown, bcloAcc: unknown, rtSeen: unknown, rtAcc: unknown, pctx: unknown, kdCtx: unknown, ptwFacts: unknown, wantMeta: unknown): unknown {
  const ptwNogc = (pairp(ptwFacts) ? head(ptwFacts) : null);
  const ptwNhr = (pairp(ptwFacts) ? tail(ptwFacts) : null);
  const meta0 = (al_truthy(wantMeta) ? [sym("meta")] : null);
  if ((xaListLen(hfuncs) > 128n)) {
    return xaAirM4bParFusedStreamLoop(hfuncs, dataKinds, fnLblMap, dataMap, bcloTbl, mod, sst, sdefs, target, ptwNogc, (
      (ptwNhr === null)
        ? cons(sym("local"), xaAirRaTargetX64ForNhr(target))
        : cons(ptwNhr, xaAirRaTargetX64ForNhr(target))
    ), jitP, bcloSeen, bcloAcc, rtSeen, rtAcc, pctx, kdCtx, meta0);
  } else {
    const lr = xaAirM4bParFusedLowerLoop(hfuncs, dataKinds, bcloTbl, jitP, bcloSeen, bcloAcc, rtSeen, rtAcc, pctx, kdCtx, meta0, null);
    const lfuncs0 = nth(0n, lr);
    const lfuncs = (
      ((!al_truthy(jitP)) &&
        (!(al_truthy(nth(1n, lr)))) &&
        (!(kdCtx === null)) &&
        (xaCmodSandboxP(mod) === null))
        ? xaAirOptNoSb2Fns(lfuncs0, null)
        : lfuncs0
    );
    const nogcFns = xaAirM4bUnionSets(xaBeX64ComputeNogcFns(lfuncs), ptwNogc);
    const nhrCtx = xaAirM4bMergeNhrCtx(xaBeX64MkNhrCtx(lfuncs, target), ptwNhr, target);
    const br = xaAirM4bParFusedBeLoop(lfuncs, fnLblMap, dataMap, mod, sst, sdefs, target, nogcFns, nhrCtx);
    return [
      nth(0n, br),
      nth(1n, br),
      nth(2n, br),
      nth(1n, lr),
      nth(2n, lr),
      nth(3n, lr),
      nth(4n, lr),
      nth(5n, lr)
    ];
  }
}

/** Fused M4b worker inner loop with optional precomputed whole-PTW `(ptw-nogc . ptw-nhr)` facts. */
export function xaAirM4bParFusedChunkLoopEx(hfuncs: unknown, dataKinds: unknown, fnLblMap: unknown, dataMap: unknown, bcloTbl: unknown, mod: unknown, sst: unknown, sdefs: unknown, target: unknown, jitP: unknown, bcloSeen: unknown, bcloAcc: unknown, rtSeen: unknown, rtAcc: unknown, pctx: unknown, kdCtx: unknown, ptwFacts: unknown): unknown {
  return xaAirM4bParFusedChunkLoopMeta(hfuncs, dataKinds, fnLblMap, dataMap, bcloTbl, mod, sst, sdefs, target, jitP, bcloSeen, bcloAcc, rtSeen, rtAcc, pctx, kdCtx, ptwFacts, null);
}

/** Fused M4b worker inner loop (wrapper without precomputed PTW facts). */
export function xaAirM4bParFusedChunkLoop(hfuncs: unknown, dataKinds: unknown, fnLblMap: unknown, dataMap: unknown, bcloTbl: unknown, mod: unknown, sst: unknown, sdefs: unknown, target: unknown, jitP: unknown, bcloSeen: unknown, bcloAcc: unknown, rtSeen: unknown, rtAcc: unknown, pctx: unknown, kdCtx: unknown): unknown {
  return xaAirM4bParFusedChunkLoopEx(hfuncs, dataKinds, fnLblMap, dataMap, bcloTbl, mod, sst, sdefs, target, jitP, bcloSeen, bcloAcc, rtSeen, rtAcc, pctx, kdCtx, null);
}

/** Whether source-level instrumentation requires preserving M4b calls as written. */
export function xaAirM4bNoInlineP(cmod: unknown, prof: unknown): unknown {
  return (al_truthy(prof) ? prof : al_or(xaCmodTraceFn(cmod), () => xaCmodContractsP(cmod)));
}

/** Find private inlinees using the -O2 inliner's 95-node AST screen, without admitting a self-recursive peel. */
export function xaAirM4bInlineCandidates(names: unknown, funs: unknown, counts: unknown, utbl: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const name = head(names);
    const count = xaO2CcGet(name, counts);
    const rec = xaSbGetVal(name, funs);
    const body = nth(3n, rec);
    const uniq = tail(xaUqUtblGet(name, utbl));
    const cost = (
      ((count > 0n) &&
        (count <= 3n) &&
        (nth(1n, rec) <= 6n) &&
        pairp(body) &&
        (tail(body) === null) &&
        (uniq === null))
        ? xaO2InlineAstLoop(body, name, funs, 0n, 0n, 0n)
        : null
    );
    return xaAirM4bInlineCandidates(tail(names), funs, counts, utbl, (
      (al_truthy(cost) && (nth(1n, cost) === 0n) && ((count === 1n) || (head(cost) <= 35n)))
        ? mapPut(acc, name, count)
        : acc
    ));
  }
}

/**
 * Thin inlinee screen over every definition the private screen did not pick: called at least once, non-recursive, at
 * most 8 parameters, none unique, and a single-form body of at most 16 AST nodes (accessor-style getters and the thin
 * wrappers a module exports over its private kernels). Maps a private name to 0 and any other name to -1; the lowered
 * body must still fit the thin AIR budget (`xa-air-m4b-thin-fits-p`).
 */
// local
function xaAirM4bInlineThinCands(names: unknown, funs: unknown, counts: unknown, utbl: unknown, privs: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const name = head(names);
    const rec = xaSbGetVal(name, funs);
    const body = nth(3n, rec);
    const cost = (
      ((!acc.has(name)) &&
        (xaO2CcGet(name, counts) > 0n) &&
        numberp(nth(1n, rec)) &&
        (nth(1n, rec) <= 8n) &&
        pairp(body) &&
        (tail(body) === null) &&
        (tail(xaUqUtblGet(name, utbl)) === null))
        ? xaO2InlineAstLoop(body, name, funs, 0n, 0n, 0n)
        : null
    );
    return xaAirM4bInlineThinCands(tail(names), funs, counts, utbl, privs, (
      (al_truthy(cost) &&
        (nth(1n, cost) === 0n) &&
        (head(cost) <= (al_truthy(xaSbHasP(name, privs)) ? 28n : 16n)))
        ? mapPut(acc, name, (al_truthy(xaSbHasP(name, privs)) ? 0n : -1n))
        : acc
    ));
  }
}

/**
 * Reuse the -O2 inliner's call-site cost estimate for private callees (count >= 1) and add the thin screen's entries
 * (0 for private, -1 for exported names). Dead-definition removal separately proves there are no references.
 */
export function xaAirM4bInlinePlan(cmod: unknown): unknown {
  const locals = xaCmodXcmlocals(cmod);
  const names = xaCmodXcmfunord(cmod);
  const exports = xaBuildNameSet(xaCmodXcmexports(cmod), null);
  const private_ = xaAirM4bInlinePrivate(names, locals, exports, null);
  const funs = xaCmodXcmfuns(cmod);
  const utbl = xaCmodUtbl(cmod);
  const counts = xaO2CcDefuns(names, funs, xaO2CcScan(xaCmodXcmtops(cmod), "", funs, new Map()));
  return xaAirM4bInlineThinCands(names, funs, counts, utbl, xaBuildNameSet(private_, null), (
    (private_ === null)
      ? new Map()
      : xaAirM4bInlineCandidates(private_, funs, counts, utbl, new Map())
  ));
}

/** Collect only private definitions which are not named in an explicit export list. */
export function xaAirM4bInlinePrivate(names: unknown, locals: unknown, exports: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const name = head(names);
    return xaAirM4bInlinePrivate(tail(names), locals, exports, (
      (al_truthy(xaSbGetVal(name, locals)) && (!(al_truthy(xaSbHasP(name, exports)))))
        ? cons(name, acc)
        : acc
    ));
  }
}

/** Reject context-sensitive ops and ownership facts before reusing the AIR-H instruction cloner. */
export function xaAirM4bInlineSafeInsts(insts: unknown, i: unknown, n: unknown, vt: unknown, kinds: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_at(insts, i);
    const op = xaAirInstOp(ins);
    return (
      (!(al_equal(op, "h.catch.enter") ||
        al_equal(op, "h.catch.exit") ||
        al_equal(op, "h.arena.enter") ||
        al_equal(op, "h.arena.exit") ||
        al_equal(op, "h.clo.new") ||
        al_equal(op, "h.case") ||
        al_equal(op, "call.clo") ||
        al_equal(op, "h.mv.call") ||
        (al_equal(op, "call.rt") && al_truthy(xaAirVFbipRtP(xaAirVCalleeName(xaAirInstArgs(ins)))))))
        ? (
          (!al_truthy(xaAirVIsConsumingP(ins)))
            ? (
              (!(al_truthy(xaAirVHasFactP(xaAirInstFacts(ins), "unique"))))
                ? (
                  (!(al_truthy(xaAirOptHInlineDstsUniqueP(xaAirInstDsts(ins), vt))))
                    ? (
                      al_truthy(xaAirM4bInlineDataOkP(xaAirInstArgs(ins), kinds))
                        ? xaAirM4bInlineSafeInsts(insts, al_wrap((i + 1n)), n, vt, kinds)
                        : null
                    )
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  }
}

/**
 * `xa-air-opt-h-inline-data-ok-p` that also admits a boxed `f64` literal (immutable shared data, as the single M4b data
 * list makes every label module-wide), so an `f64` kernel comparing against `0.0` stays inlinable.
 */
// local
function xaAirM4bInlineDataOkP(args: unknown, kinds: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if ((al_eq(xaAirVOpTag(head(args)), sym("imm-data")) &&
    al_equal((kinds.get(al_str(xaAirVOpArg1(head(args)))) ?? null), "f64"))) {
    return xaAirM4bInlineDataOkP(tail(args), kinds);
  } else if (al_truthy(xaAirOptHInlineDataOkP([head(args)], kinds))) {
    return xaAirM4bInlineDataOkP(tail(args), kinds);
  } else {
    return null;
  }
}

/** Normalize a fixed-width forwarding tail call so each cloned exit can jump to the caller's continuation. */
export function xaAirM4bInlineReturningBlock(blk: unknown, sigs: unknown, nrets: unknown, rets: unknown, used: unknown, next: unknown): unknown {
  const term = xaAirBlkTerm(blk);
  const args = xaAirTermArgs(term);
  const op = xaAirTermOp(term);
  const sig = (al_equal(op, "tailcall") ? xaSbGetVal(xaAirVCalleeName(args), sigs) : null);
  const tret = ((al_truthy(sig) && (xaListLen(sig) > 5n) && pairp(nth(5n, sig))) ? tail(nth(5n, sig)) : "val");
  if ((!al_truthy(xaAirVTailcallOpP(op)))) {
    return cons(blk, next);
  } else if ((al_truthy(sig) &&
    (xaAirTermAttrs(term) === null) &&
    (nth(1n, sig) === nrets) &&
    (((nrets === 1n) && al_equal(tret, head(rets))) || ((nrets > 1n) && al_truthy(nth(4n, sig)))))) {
    const fr = xaAirM4bInlineResults(rets, used, next, null);
    const dsts = head(fr);
    const c = xaAirMkInst(
      dsts,
      "call",
      args,
      xaAirM4bInlineCallFacts(sig, nrets, tret),
      xaAirTermSrc(term),
      ((nrets > 1n) ? [["mv-exact", true]] : null)
    );
    const insts = xaAirBlkInsts(blk);
    const ni = xaAirListToVec(reverse(cons(c, xaAirOptVecToRevList(insts, 0n, al_len(insts), null))));
    const ret = xaAirMkTerm("ret", xaAirM4bInlineResultOps(dsts, null), xaAirTermSrc(term), null);
    return cons(
      xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), xaAirBlkParams(blk), ni, ret, xaAirBlkAttrs(blk)),
      tail(fr)
    );
  } else {
    return null;
  }
}

/**
 * The fact a normalized single-value `val` tail call's result carries: the one its target's single return guard proves
 * (as `xa-air-l-emit-call1` gives every direct call), so a join of an inlined chain keeps the result's `f64` kind.
 */
// local
function xaAirM4bInlineCallFacts(sig: unknown, nrets: unknown, tret: unknown): unknown {
  const rg = (((nrets === 1n) && al_equal(tret, "val")) ? nth(3n, sig) : null);
  const f = ((pairp(rg) && (tail(rg) === null)) ? xaAirLRetguardFact(head(rg)) : null);
  if ((f === null)) {
    return null;
  } else {
    return [f];
  }
}

/** Make collision-free AIR destinations preserving exact return types for a fixed-width tail call. */
export function xaAirM4bInlineResults(rets: unknown, used: unknown, next: unknown, acc: unknown): unknown {
  if ((rets === null)) {
    return cons(reverse(acc), next);
  } else {
    const fr = xaAirOptFreshVar("inlret", next, used);
    return xaAirM4bInlineResults(tail(rets), used, tail(fr), cons([head(fr), head(rets)], acc));
  }
}

/** Project SSA variables from a fixed-width result list. */
export function xaAirM4bInlineResultOps(dsts: unknown, acc: unknown): unknown {
  if ((dsts === null)) {
    return reverse(acc);
  } else {
    return xaAirM4bInlineResultOps(tail(dsts), cons([sym("var"), head(head(dsts))], acc));
  }
}

/** Validate an acyclic lowered body and normalize its fixed-width exits for the existing AIR cloner. */
export function xaAirM4bInlineCalleeBlocks(blocks: unknown, i: unknown, n: unknown, vt: unknown, kinds: unknown, sigs: unknown, nrets: unknown, rets: unknown, next: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const blk = al_at(blocks, i);
    const ins = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const op = xaAirTermOp(term);
    if (((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
      al_truthy(xaAirOptHInlineParamsOkP(xaAirBlkParams(blk), vt)) &&
      al_truthy(xaAirM4bInlineSafeInsts(ins, 0n, al_len(ins), vt, kinds)) &&
      al_truthy((
        al_equal(op, "ret")
          ? (
            al_bool((xaAirTermAttrs(term) === null)) &&
            al_bool((xaListLen(xaAirTermArgs(term)) === nrets))
          )
          : (
            al_equal(op, "jump")
              ? true
              : (
                al_equal(op, "br")
                  ? true
                  : (al_equal(op, "switch") ? true : (al_equal(op, "trap") ? true : xaAirVTailcallOpP(op)))
              )
          )
      )))) {
      const r = xaAirM4bInlineReturningBlock(blk, sigs, nrets, rets, vt, next);
      if (al_truthy(r)) {
        return xaAirM4bInlineCalleeBlocks(blocks, al_wrap((i + 1n)), n, vt, kinds, sigs, nrets, rets, tail(r), cons(head(r), acc));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Index private fixed-width callees with bounded, acyclic AIR bodies; keep all of their lowered type checks. A callee
 * must also pass xa-air-m4b-inline-capfree-p (`fmap` maps names to functions), so a clone never moves a capability.
 */
export function xaAirM4bInlineAirCandidates(fns: unknown, plan: unknown, sigs: unknown, kinds: unknown, fmap: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const name = xaAirFnName(fn);
    const sig = (plan.has(name) ? xaSbGetVal(name, sigs) : null);
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const rets = xaAirFnRets(fn);
    const nrets = (al_truthy(sig) ? nth(1n, sig) : 0n);
    const new_ = (
      (al_truthy(sig) &&
        (nrets > 0n) &&
        (xaListLen(rets) === nrets) &&
        ((nrets === 1n) || al_truthy(nth(4n, sig))) &&
        (nb <= 16n) &&
        (xaAirFnCaps(fn) === 0n) &&
        (!al_truthy(xaAirOptHInlineFnForbiddenAttrP(fn))) &&
        al_truthy(xaAirOptHInlineAcyclicP(blocks, xaAirFnBlkidx(fn))) &&
        al_truthy(xaAirM4bInlineCapfreeP(fn, fmap)))
        ? xaAirM4bInlineCalleeBlocks(blocks, 0n, nb, xaAirFnValtbl(fn), kinds, sigs, nrets, rets, 0n, null)
        : null
    );
    return xaAirM4bInlineAirCandidates(tail(fns), plan, sigs, kinds, fmap, (al_truthy(new_) ? mapPut(acc, name, xaAirOptRebuildFn(fn, xaAirListToVec(new_))) : acc));
  }
}

/**
 * True when `fn` is pure under an empty capability grant: the AIR verifier's capability walk (xa-air-v-caps-eff-blks,
 * zero caps, unprivileged) finds no `(cap ...)` / `(caps ...)` attribute, privileged op, unproven-pure dynamic call or
 * call of a function holding a capability (`fmap` maps names to functions). Inlining such a body into any caller,
 * under any `--caps` grant, adds no capability use to it.
 */
// local
function xaAirM4bInlineCapfreeP(fn: unknown, fmap: unknown): unknown {
  const bs = xaAirFnBlocks(fn);
  return al_bool((tail(xaAirVCapsEffBlks(bs, 0n, al_len(bs), null, 0n, fmap, xaAirFnName(fn), 0n, null)) === null));
}

/**
 * The inline plan `acc` with the raw worker of each dual-entry function among `names` (the xa-air-l-dual-target of its
 * signature in `sigs`) given its wrapper's plan entry: every direct call of the function enters the worker, so the
 * inliner takes the worker there, and a call site it skips still passes `f64` arguments unboxed.
 */
// local
function xaAirM4bInlinePlanDuals(names: unknown, sigs: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const w = xaAirLDualTarget(xaSbGetVal(head(names), sigs));
    return xaAirM4bInlinePlanDuals(tail(names), sigs, (stringp(w) ? mapPut(acc, w, (acc.get(head(names)) ?? null)) : acc));
  }
}

/**
 * Thin AIR budget: a normalized private `def-` inlinee of at most 20 instructions over at most 10 blocks (or an
 * exported cross-module thin callee of at most 8 instructions over at most 8 blocks).
 */
// local
function xaAirM4bThinFitsP(fn: unknown, privP: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  return (
    al_bool((al_len(blocks) <= (al_truthy(privP) ? 10n : 8n))) &&
    al_bool((xaAirOptHInlineCountInstsBlks(blocks, 0n, al_len(blocks), 0n) <= (al_truthy(privP) ? 20n : 8n)))
  );
}

/**
 * Split the normalized candidates `cands` (names `names`): thin ones join the thin set and inline under the per-caller
 * thin cap, other ones stay only when the private screen picked them (plan count >= 1). Returns `(cands . thin)`.
 */
// local
function xaAirM4bInlineThinSplit(names: unknown, cands: unknown, plan: unknown, acc: unknown, thin: unknown): unknown {
  if ((names === null)) {
    return cons(acc, thin);
  } else {
    const nm = head(names);
    const fn = (cands.get(nm) ?? null);
    const pv = (plan.get(nm) ?? null);
    const tp = xaAirM4bThinFitsP(fn, (numberp(pv) && al_bool((pv >= 0n))));
    return xaAirM4bInlineThinSplit(tail(names), cands, plan, ((al_truthy(tp) || (numberp(pv) && (pv > 0n))) ? mapPut(acc, nm, fn) : acc), (al_truthy(tp) ? mapPut(thin, nm, true) : thin));
  }
}

/** The entries of map `m` whose names `keep` holds. */
// local
function xaAirM4bInlineSubMap(names: unknown, m: unknown, keep: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else if (keep.has(head(names))) {
    return xaAirM4bInlineSubMap(tail(names), m, keep, mapPut(acc, head(names), (m.get(head(names)) ?? null)));
  } else {
    return xaAirM4bInlineSubMap(tail(names), m, keep, acc);
  }
}

/** Collapse thin-to-thin chains once, keeping an expanded body within the private (28/14) or exported (16/12) cap. */
// local
function xaAirM4bInlineThinChain(names: unknown, cands: unknown, thin: unknown, tcands: unknown, plan: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const nm = head(names);
    const fn = (cands.get(nm) ?? null);
    const pv = (plan.get(nm) ?? null);
    const privP = (numberp(pv) && al_bool((pv >= 0n)));
    const nf = (thin.has(nm) ? head(xaAirM4bInlineAirFns([fn], tcands, thin, null)) : fn);
    const nbs = xaAirFnBlocks(nf);
    return xaAirM4bInlineThinChain(tail(names), cands, thin, tcands, plan, mapPut(acc, nm, (
      ((!(al_eq(nf, fn))) &&
        (al_len(nbs) <= (al_truthy(privP) ? 14n : 12n)) &&
        (xaAirOptHInlineCountInstsBlks(nbs, 0n, al_len(nbs), 0n) <= (al_truthy(privP) ? 28n : 16n)))
        ? nf
        : fn
    )));
  }
}

/**
 * Final candidate set for one compile: the private picks plus thin callees with their thin chains collapsed.
 * Returns `(cands . thin)`.
 */
// local
function xaAirM4bInlineFinalCands(cands0: unknown, plan: unknown): unknown {
  const ct = xaAirM4bInlineThinSplit(mapKeys(cands0), cands0, plan, new Map(), new Map());
  const cands = head(ct);
  const thin = tail(ct);
  if ((al_len(thin) === 0n)) {
    return ct;
  } else {
    return cons(
      xaAirM4bInlineThinChain(mapKeys(cands), cands, thin, xaAirM4bInlineSubMap(mapKeys(cands), cands, thin, new Map()), plan, new Map()),
      thin
    );
  }
}

/** Pick an ordinary direct call whose result ABI agrees exactly with the normalized inlinee. */
export function xaAirM4bInlineCallCandidate(ins: unknown, caller: unknown, candidates: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const name = (al_equal(xaAirInstOp(ins), "call") ? xaAirVCalleeName(args) : null);
  const cand = (
    (al_truthy(name) && (!(al_equal(name, xaAirFnName(caller)))))
      ? (candidates.get(name) ?? null)
      : null
  );
  const attrs = xaAirInstAttrs(ins);
  const dsts = xaAirInstDsts(ins);
  const vt = xaAirFnValtbl(caller);
  if ((al_truthy(cand) &&
    ((attrs === null) || al_equal(attrs, [["mv-exact", true]])) &&
    (!(al_truthy(xaAirVHasFactP(xaAirInstFacts(ins), "unique")))) &&
    (!(al_truthy(xaAirOptHInlineDstsUniqueP(dsts, vt)))) &&
    al_truthy(xaAirOptHInlineDstsMatchP(dsts, xaAirFnRets(cand))) &&
    al_truthy(xaAirOptHInlineArgsMatchP(tail(args), xaAirFnParams(cand), vt)))) {
    return cand;
  } else {
    return null;
  }
}

/**
 * Split the original block once per selected call. Never rescan a cloned body, including mutual recursion.
 * `ctx` is `(vt cnt used-bnames b-cnt out n-private thin n-thin cold)`: at most 3 private and 16 thin sites per caller,
 * and no thin site in a cold block (`cold` marks the original block being scanned), where inlining buys nothing.
 */
export function xaAirM4bInlineBlock(ins: unknown, i: unknown, n: unknown, curName: unknown, params: unknown, attrs: unknown, term: unknown, caller: unknown, candidates: unknown, acc: unknown, ctx: unknown): unknown {
  if ((i >= n)) {
    return [
      cons(xaAirMkBlk(0n, curName, params, xaAirListToVec(reverse(acc)), term, attrs), nth(4n, ctx)),
      nth(0n, ctx),
      nth(1n, ctx),
      nth(2n, ctx),
      nth(3n, ctx),
      nth(5n, ctx),
      nth(7n, ctx)
    ];
  } else {
    const site = al_at(ins, i);
    const cand0 = xaAirM4bInlineCallCandidate(site, caller, candidates);
    const thinP = (al_truthy(cand0) ? al_bool((nth(6n, ctx)).has(xaAirFnName(cand0))) : null);
    const cand = ((cand0 === null) ? null : (al_truthy(thinP) ? (((nth(7n, ctx) < 16n) && (!(al_truthy(nth(8n, ctx))))) ? cand0 : null) : ((nth(5n, ctx) < 3n) ? cand0 : null)));
    if ((cand === null)) {
      return xaAirM4bInlineBlock(ins, al_wrap((i + 1n)), n, curName, params, attrs, term, caller, candidates, cons(site, acc), ctx);
    } else {
      const blocks = xaAirFnBlocks(cand);
      const src = xaAirInstSrc(site);
      const abn = xaAirOptHInlineAllocBnames(blocks, 0n, al_len(blocks), nth(2n, ctx), nth(3n, ctx), new Map());
      const bmap = nth(2n, abn);
      const post = xaAirOptFreshVar("inljoin", nth(1n, abn), nth(0n, abn));
      const entry = (bmap.get(xaAirBlkName(al_at(blocks, 0n))) ?? null);
      const args = tail(xaAirInstArgs(site));
      const bp = xaAirOptHInlineBindParams(
        xaAirFnParams(cand),
        args,
        src,
        nth(0n, ctx),
        xaAirFnValtbl(caller),
        nth(1n, ctx),
        new Map(),
        acc,
        0n
      );
      const jmp = xaAirMkTerm("jump", [[sym("blk-ref"), entry, null]], src, null);
      const pre = xaAirMkBlk(0n, curName, params, xaAirListToVec(reverse(nth(4n, bp))), jmp, attrs);
      const crpo = head(xaAirOptBlksRpo(blocks, xaAirFnBlkidx(cand)));
      const cl = xaAirOptHInlineCloneBlksRpo(
        crpo,
        blocks,
        bmap,
        head(post),
        xaDwsInlCtx(src, xaAirFnName(cand), head(post)),
        nth(0n, bp),
        nth(1n, bp),
        nth(2n, bp),
        nth(3n, bp),
        0n,
        new Map()
      );
      const out = xaAirM4bInlineClones(nth(5n, cl), 0n, nth(4n, cl), cons(pre, nth(4n, ctx)));
      const postParams = xaAirM4bInlinePostParams(xaAirInstDsts(site), xaAirInstFacts(site), null);
      const next = [
        nth(0n, cl),
        nth(2n, cl),
        mapPut(nth(0n, abn), head(post), true),
        tail(post),
        out,
        (al_truthy(thinP) ? nth(5n, ctx) : al_wrap((nth(5n, ctx) + 1n))),
        nth(6n, ctx),
        (al_truthy(thinP) ? al_wrap((nth(7n, ctx) + 1n)) : nth(7n, ctx)),
        nth(8n, ctx)
      ];
      return xaAirM4bInlineBlock(ins, al_wrap((i + 1n)), n, head(post), postParams, null, term, caller, candidates, null, next);
    }
  }
}

/** Append cloned CFG blocks in RPO to the reversed output; rebuild assigns the final block IDs. */
export function xaAirM4bInlineClones(blks: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirM4bInlineClones(blks, al_wrap((i + 1n)), n, cons((blks.get(i) ?? null), acc));
  }
}

/** Bind the original call result names, including all MV slots, on the continuation block. */
export function xaAirM4bInlinePostParams(dsts: unknown, facts: unknown, acc: unknown): unknown {
  if ((dsts === null)) {
    return reverse(acc);
  } else {
    const d = head(dsts);
    return xaAirM4bInlinePostParams(tail(dsts), facts, cons([xaAirVDstName(d), xaAirVDstType(d), facts], acc));
  }
}

/** Walk only original blocks and preserve the original function when no call was changed. */
export function xaAirM4bInlineBlocks(blocks: unknown, i: unknown, n: unknown, caller: unknown, candidates: unknown, ctx: unknown): unknown {
  if ((i >= n)) {
    if (((nth(5n, ctx) === 0n) && (nth(7n, ctx) === 0n))) {
      return caller;
    } else {
      return xaAirOptRebuildFn(caller, xaAirListToVec(reverse(nth(4n, ctx))));
    }
  } else {
    const blk = al_at(blocks, i);
    const ins = xaAirBlkInsts(blk);
    const r = xaAirM4bInlineBlock(ins, 0n, al_len(ins), xaAirBlkName(blk), xaAirBlkParams(blk), xaAirBlkAttrs(blk), xaAirBlkTerm(blk), caller, candidates, null, ctx);
    return xaAirM4bInlineBlocks(blocks, al_wrap((i + 1n)), n, caller, candidates, [
      nth(1n, r),
      nth(2n, r),
      nth(3n, r),
      nth(4n, r),
      nth(0n, r),
      nth(5n, r),
      nth(6n, ctx),
      nth(6n, r),
      (
        (al_wrap((i + 1n)) < n)
          ? xaAirVHasAttrP(xaAirBlkAttrs(al_at(blocks, al_wrap((i + 1n)))), "cold")
          : null
      )
    ]);
  }
}

/**
 * Rewrite one caller with a small per-function expansion budget (`thin` names thin callees) and jump merging,
 * skipping callers with zero matching `call` sites before allocating block-name maps.
 */
export function xaAirM4bInlineAirOne(fn: unknown, candidates: unknown, thin: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if (((nb <= 0n) ||
    (!(al_truthy(xaAirOptHInlineHasSiteP(blocks, 0n, nb, candidates, xaAirFnName(fn))))))) {
    return fn;
  } else {
    const nf = xaAirM4bInlineBlocks(blocks, 0n, nb, fn, candidates, [
      xaAirFnValtbl(fn),
      0n,
      xaAirOptHInlineSeedBnames(blocks, 0n, nb, new Map()),
      0n,
      null,
      0n,
      thin,
      0n,
      xaAirVHasAttrP(xaAirBlkAttrs(al_at(blocks, 0n)), "cold")
    ]);
    if (al_eq(nf, fn)) {
      return fn;
    } else {
      return xaAirM4bMergeJumps(nf);
    }
  }
}

/**
 * Rewrite callers with a small per-function expansion budget (`thin` names the thin callees), retaining original
 * exported definitions.
 */
export function xaAirM4bInlineAirFns(fns: unknown, candidates: unknown, thin: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirM4bInlineAirFns(tail(fns), candidates, thin, cons(xaAirM4bInlineAirOne(head(fns), candidates, thin), acc));
  }
}

/** Count each terminator edge into a block (`blk-ref`, also inside `sw-arm`) in `cnt`. */
// local
function xaAirM4bMjCount(ops: unknown, cnt: unknown): unknown {
  if ((ops === null)) {
    return cnt;
  } else if ((pairp(head(ops)) && al_eq(head(head(ops)), sym("blk-ref")))) {
    const o = (cnt.get(nth(1n, head(ops))) ?? null);
    return xaAirM4bMjCount(tail(ops), mapPut(cnt, nth(1n, head(ops)), ((o === null) ? 1n : al_wrap((o + 1n)))));
  } else if ((pairp(head(ops)) && al_eq(head(head(ops)), sym("sw-arm")))) {
    return xaAirM4bMjCount(cons(nth(2n, head(ops)), tail(ops)), cnt);
  } else {
    return xaAirM4bMjCount(tail(ops), cnt);
  }
}

/** True when an instruction of `insts` from `i` on opens or closes a catch or arena region or names a block (`h.case`). */
// local
function xaAirM4bMjRegionP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const op = al_str(xaAirInstOp(al_vec_ref(insts, i)));
    return (
      al_equal(op, "h.catch.enter") ||
      (
        al_equal(op, "h.catch.exit") ||
        (al_equal(op, "h.arena.enter") || (al_equal(op, "h.arena.exit") || al_equal(op, "h.case")))
      )
    );
  })())) {
    return true;
  } else {
    return xaAirM4bMjRegionP(insts, al_wrap((i + 1n)), n);
  }
}

/**
 * True when no instruction of `insts` from `i` on is pinned (`h.refine` or a flag-4 op): the AIR verifier keeps those
 * in the leading prefix of their own block, justified by its entry edge.
 */
// local
function xaAirM4bMjUnpinnedP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy((() => {
    const op = xaAirInstOp(al_vec_ref(insts, i));
    const info = xaAirOpInfo(op);
    return (
      al_bool((info === null)) ||
      (al_equal(al_str(op), "h.refine") || al_bool((!((xaAirVOpFlags(info) & 4n) === 0n))))
    );
  })())) {
    return null;
  } else {
    return xaAirM4bMjUnpinnedP(insts, al_wrap((i + 1n)), n);
  }
}

/**
 * Predecessor-edge count of every block name, and whether some instruction opens a region or names a block (such a
 * function is left alone). Returns `(cnt . region)`.
 */
// local
function xaAirM4bMjScan(blocks: unknown, b: unknown, nb: unknown, cnt: unknown, region: unknown): unknown {
  if ((b >= nb)) {
    return cons(cnt, region);
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const insts = xaAirBlkInsts(blk);
    return xaAirM4bMjScan(blocks, al_wrap((b + 1n)), nb, ((term === null) ? cnt : xaAirM4bMjCount(xaAirTermArgs(term), cnt)), (al_truthy(region) ? region : xaAirM4bMjRegionP(insts, 0n, al_len(insts))));
  }
}

/** True when every fact of `pfs` (a block parameter's facts) is `equal` to one of `afs` (its argument's facts). */
// local
function xaAirM4bMjFactsInP(pfs: unknown, afs: unknown): unknown {
  if ((pfs === null)) {
    return true;
  } else if (al_truthy(xaAirM4bMjMemP(head(pfs), afs))) {
    return xaAirM4bMjFactsInP(tail(pfs), afs);
  } else {
    return null;
  }
}

/** True when `x` is `equal` to an element of `xs`. */
// local
function xaAirM4bMjMemP(x: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(x, head(xs))) {
    return true;
  } else {
    return xaAirM4bMjMemP(x, tail(xs));
  }
}

/**
 * Facts value `nm` is known to carry: its value-table facts, plus the kind an `h.check` defining it proves (the check
 * traps otherwise), which AIR-H facts only record later.
 */
// local
function xaAirM4bMjArgFacts(nm: unknown, vt: unknown, blocks: unknown): unknown {
  const ve = xaAirVValEntry(nm, vt);
  const fs = nth(2n, ve);
  const ins = (
    (pairp(ve) && al_equal(nth(5n, ve), "h.check") && numberp(nth(3n, ve)) && numberp(nth(4n, ve)))
      ? al_vec_ref(xaAirBlkInsts(al_vec_ref(blocks, nth(3n, ve))), nth(4n, ve))
      : null
  );
  const a0 = ((ins === null) ? null : head(xaAirInstArgs(ins)));
  const k = ((pairp(a0) && al_eq(xaAirVOpTag(a0), sym("imm-kind"))) ? al_str(xaAirVOpArg1(a0)) : null);
  if ((k === null)) {
    return fs;
  } else if (al_equal(k, "fix")) {
    return cons("fix", fs);
  } else {
    return cons(["kind", k], fs);
  }
}

/**
 * Bind the parameters `ps` of a block being absorbed to its edge arguments `args` (resolved through the substitution
 * built so far) in `subst`; nil when an argument is not a variable or is not known (`xa-air-m4b-mj-arg-facts`) to carry
 * a fact its parameter carries, so no fact is ever lost.
 */
// local
function xaAirM4bMjBind(ps: unknown, args: unknown, vt: unknown, blocks: unknown, subst: unknown): unknown {
  const a = (pairp(args) ? xaAirOptSubstResolve(head(args), subst, 0n) : null);
  if (((ps === null) && (args === null))) {
    return subst;
  } else if (((ps === null) || (args === null))) {
    return null;
  } else if ((!(al_eq(xaAirVOpTag(a), sym("var"))))) {
    return null;
  } else if ((!(al_truthy(xaAirM4bMjFactsInP(nth(2n, head(ps)), xaAirM4bMjArgFacts(xaAirVOpArg1(a), vt, blocks)))))) {
    return null;
  } else {
    return xaAirM4bMjBind(tail(ps), tail(args), vt, blocks, mapPut(subst, nth(0n, head(ps)), a));
  }
}

/**
 * Index of the block that terminator `term` of block `self` may absorb: the target of an unconditional `jump` that no
 * other edge enters, holding no pinned instruction, and neither the entry, a handler nor a loop header; else nil.
 */
// local
function xaAirM4bMjTarget(term: unknown, self: unknown, entry: unknown, blocks: unknown, blkidx: unknown, cnt: unknown, absorbed: unknown): unknown {
  const targs = (
    ((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "jump"))
      ? xaAirTermArgs(term)
      : null
  );
  const r = (
    (pairp(targs) &&
      (tail(targs) === null) &&
      pairp(head(targs)) &&
      al_eq(head(head(targs)), sym("blk-ref")))
      ? head(targs)
      : null
  );
  const nm = ((r === null) ? null : nth(1n, r));
  const ci = ((nm === null) ? null : (blkidx.get(nm) ?? null));
  const c = ((ci === null) ? null : al_vec_ref(blocks, ci));
  if (((!(c === null)) &&
    (!(al_equal(nm, self))) &&
    (!(al_equal(nm, entry))) &&
    al_equal((cnt.get(nm) ?? null), 1n) &&
    (!absorbed.has(ci)) &&
    (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(c), "handler")))) &&
    (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(c), "loop-header")))) &&
    al_truthy(xaAirM4bMjUnpinnedP(xaAirBlkInsts(c), 0n, al_len(xaAirBlkInsts(c)))))) {
    return ci;
  } else {
    return null;
  }
}

/**
 * Absorb the chain of single-entry jump targets that follows block `self` (reversed instructions `insts-rev`, current
 * terminator `term`), at most `fuel` blocks. Returns `(insts-rev term absorbed subst)`.
 */
// local
function xaAirM4bMjChain(self: unknown, instsRev: unknown, term: unknown, blocks: unknown, blkidx: unknown, entry: unknown, cnt: unknown, vt: unknown, absorbed: unknown, subst: unknown, fuel: unknown): unknown {
  const ci = ((fuel <= 0n) ? null : xaAirM4bMjTarget(term, self, entry, blocks, blkidx, cnt, absorbed));
  const c = ((ci === null) ? null : al_vec_ref(blocks, ci));
  const s2 = (
    (c === null)
      ? null
      : xaAirM4bMjBind(xaAirBlkParams(c), nth(2n, head(xaAirTermArgs(term))), vt, blocks, subst)
  );
  if ((s2 === null)) {
    return [instsRev, term, absorbed, subst];
  } else {
    return xaAirM4bMjChain(self, xaAirOptVecToRevList(xaAirBlkInsts(c), 0n, al_len(xaAirBlkInsts(c)), instsRev), xaAirBlkTerm(c), blocks, blkidx, entry, cnt, vt, mapPut(absorbed, ci, true), s2, al_wrap((fuel - 1n)));
  }
}

/**
 * Visit the blocks of `rpo` in order, each absorbing its chain (absorbed blocks are skipped; a block's only
 * predecessor precedes it in RPO). Returns `(rewritten-map absorbed subst)`.
 */
// local
function xaAirM4bMjLoop(rpo: unknown, blocks: unknown, blkidx: unknown, entry: unknown, cnt: unknown, vt: unknown, out: unknown, absorbed: unknown, subst: unknown): unknown {
  if ((rpo === null)) {
    return [out, absorbed, subst];
  } else if (absorbed.has(head(rpo))) {
    return xaAirM4bMjLoop(tail(rpo), blocks, blkidx, entry, cnt, vt, out, absorbed, subst);
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const r = xaAirM4bMjChain(xaAirBlkName(blk), xaAirOptVecToRevList(insts, 0n, al_len(insts), null), xaAirBlkTerm(blk), blocks, blkidx, entry, cnt, vt, absorbed, subst, 64n);
    return xaAirM4bMjLoop(tail(rpo), blocks, blkidx, entry, cnt, vt, (
      al_eq(nth(1n, r), xaAirBlkTerm(blk))
        ? out
        : mapPut(out, b, xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          xaAirListToVec(reverse(nth(0n, r))),
          nth(1n, r),
          xaAirBlkAttrs(blk)
        ))
    ), nth(2n, r), nth(3n, r));
  }
}

/** Blocks `b`..`nb`-1 with the rewritten ones of `out`, dropping the absorbed ones. */
// local
function xaAirM4bMjKeep(blocks: unknown, b: unknown, nb: unknown, out: unknown, absorbed: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else if (absorbed.has(b)) {
    return xaAirM4bMjKeep(blocks, al_wrap((b + 1n)), nb, out, absorbed, acc);
  } else {
    return xaAirM4bMjKeep(blocks, al_wrap((b + 1n)), nb, out, absorbed, cons(
      (() => {
        const o = (out.get(b) ?? null);
        if ((o === null)) {
          return al_vec_ref(blocks, b);
        } else {
          return o;
        }
      })(),
      acc
    ));
  }
}

/**
 * In a function the M4b inliner rewrote, merge every block that a single unconditional `jump` enters into the block
 * ending in that jump, binding its parameters to the edge arguments. Inlining splits the caller around each clone; this
 * removes the split, the clone's entry-to-body hand-off and a single-return continuation, so the f64 join analysis
 * (`xa-air-h2l-fp-select`) sees no single-entry parameter that would keep an inlined helper's float boxed. A function
 * with a catch, arena or `h.case` region is left unchanged.
 */
// local
function xaAirM4bMergeJumps(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const blkidx = xaAirFnBlkidx(fn);
  const sc = xaAirM4bMjScan(blocks, 0n, nb, new Map(), null);
  const r = (
    al_truthy(tail(sc))
      ? [null, new Map(), null]
      : xaAirM4bMjLoop(head(xaAirOptBlksRpo(blocks, blkidx)), blocks, blkidx, xaAirBlkName(al_vec_ref(blocks, 0n)), head(sc), xaAirFnValtbl(fn), new Map(), new Map(), new Map())
  );
  if ((al_len(nth(1n, r)) === 0n)) {
    return fn;
  } else {
    const kept = xaAirM4bMjKeep(blocks, 0n, nb, nth(0n, r), nth(1n, r), null);
    return xaAirM4bF64Clean(xaAirOptRebuildFn(fn, xaAirOptApplySubstBlks(kept, 0n, al_len(kept), nth(2n, r), null)), null);
  }
}

/** Direct-spine AST node weight walker skipping atoms and single-tail pushes, capping at `lim`. */
// local
function xaAirExprWeightWalk(x: unknown, stk: unknown, w: bigint, lim: bigint): bigint {
  if ((w >= lim)) {
    return w;
  } else if (pairp(x)) {
    const hd = head(x);
    const tl = tail(x);
    if (al_eq(hd, sym("quote"))) {
      const w2 = al_wrap((w + 2n));
      if (((w2 >= lim) || (stk === null))) {
        return w2;
      } else {
        return xaAirExprWeightWalk(head(stk), tail(stk), w2, lim);
      }
    } else if (pairp(hd)) {
      return xaAirExprWeightWalk(hd, (pairp(tl) ? cons(tl, stk) : stk), al_wrap((w + 1n)), lim);
    } else if (pairp(tl)) {
      return xaAirExprWeightWalk(tl, stk, al_wrap((w + 1n)), lim);
    } else if ((stk === null)) {
      return al_wrap((w + 1n));
    } else {
      return xaAirExprWeightWalk(head(stk), tail(stk), al_wrap((w + 1n)), lim);
    }
  } else if ((stk === null)) {
    return w;
  } else {
    return xaAirExprWeightWalk(head(stk), tail(stk), w, lim);
  }
}

/** Estimate unquoted AST node weight of an expression, skipping inside `(quote ...)` and capping at `lim`. */
export function xaAirExprWeightLoop(stk: unknown, w: unknown, lim: unknown): unknown {
  if (((stk === null) || (w >= lim))) {
    return w;
  } else {
    return xaAirExprWeightWalk(head(stk), tail(stk), w, lim);
  }
}

/** Compute unquoted AST compilation weight for a scanned definition record `(fname params retcnt caps body ...)`. */
export function xaAirDefWeight(d: unknown): unknown {
  return xaAirExprWeightLoop([nth(4n, d)], 1n, 2500n);
}

/** Sum AIR block instruction counts across a function's block vector to weight parallel compilation chunks. */
export function xaAirHfnBlksWeight(blks: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirHfnBlksWeight(blks, al_wrap((i + 1n)), n, al_wrap((acc + al_wrap((2n + al_len(xaAirBlkInsts(al_at(blks, i))))))));
  }
}

/** Compute total AIR instruction weight for an already-lowered AIR-H function (or `'ptw-l` pre-lowered entry). */
export function xaAirHfnWeight(afn: unknown): unknown {
  const blks = xaAirFnBlocks((al_eq(head(afn), sym("ptw-l")) ? tail(afn) : afn));
  return xaAirHfnBlksWeight(blks, 0n, al_len(blks), 1n);
}

/** Sum total AIR-H instruction counts across a list of lowered functions for O(n) inline size guarding. */
export function xaAirM4bCountFnsInsts(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    return xaAirM4bCountFnsInsts(tail(fns), al_wrap((acc + xaAirHfnWeight(head(fns)))));
  }
}

/** Stable descending merge of two `(weight . item)` lists sorted by non-increasing fixnum weight. */
export function xaAirWmergeDesc(a: unknown, b: unknown, acc: unknown): unknown {
  if ((a === null)) {
    return xaRevPrepend(acc, b);
  } else if ((b === null)) {
    return xaRevPrepend(acc, a);
  } else if ((head(head(a)) >= head(head(b)))) {
    return xaAirWmergeDesc(tail(a), b, cons(head(a), acc));
  } else {
    return xaAirWmergeDesc(a, tail(b), cons(head(b), acc));
  }
}

/** Merge adjacent pairs of descending sorted runs into a single pass of bottom-up merge sort. */
export function xaAirWmergePassDesc(runs: unknown, acc: unknown): unknown {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xaAirWmergePassDesc(tail(tail(runs)), cons(xaAirWmergeDesc(head(runs), nth(1n, runs), null), acc));
  }
}

/** Split `(weight . item)` pairs into maximal non-increasing runs for bottom-up natural merge sort. */
export function xaAirWrunsDesc(xs: unknown, curRev: unknown, runs: unknown): unknown {
  if ((xs === null)) {
    return reverse(((curRev === null) ? runs : cons(reverse(curRev), runs)));
  } else if (((curRev === null) || (head(head(curRev)) >= head(head(xs))))) {
    return xaAirWrunsDesc(tail(xs), cons(head(xs), curRev), runs);
  } else {
    return xaAirWrunsDesc(tail(xs), [head(xs)], cons(reverse(curRev), runs));
  }
}

/** Repeatedly merge descending run lists until a single globally sorted list remains. */
export function xaAirWmsortRunsDesc(runs: unknown): unknown {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xaAirWmsortRunsDesc(xaAirWmergePassDesc(runs, null));
  }
}

/** Deterministically sort `(weight . item)` pairs by non-increasing fixnum weight (preserving input order on ties). */
export function xaAirWsortDesc(xs: unknown): unknown {
  return xaAirWmsortRunsDesc(xaAirWrunsDesc(xs, null, null));
}

/** Attach unquoted AST weights to scanned defs in module order. */
export function xaAirWeightDefsLoop(defs: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return reverse(acc);
  } else {
    const d = head(defs);
    return xaAirWeightDefsLoop(tail(defs), cons(cons(xaAirDefWeight(d), d), acc));
  }
}

/** Attach AIR instruction weights to lowered AIR-H functions in module order. */
export function xaAirWeightHfnsLoop(hfns: unknown, acc: unknown): unknown {
  if ((hfns === null)) {
    return reverse(acc);
  } else {
    const f = head(hfns);
    return xaAirWeightHfnsLoop(tail(hfns), cons(cons(xaAirHfnWeight(f), f), acc));
  }
}

/** Maps each pre-certification function name to its original weight so LPT chunking preserves exact baseline layout. */
// local
/** @unique acc: !map, -> !map */
function xaAirHfnWeightMap(hfns: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((hfns === null)) {
    return acc;
  } else {
    const f = head(hfns);
    return xaAirHfnWeightMap(tail(hfns), mapPut(acc, xaAirFnName(f), xaAirHfnWeight(f)));
  }
}

/** Pairs each function in `hfns` with its pre-certification weight from `wmap` (falling back to current weight). */
// local
function xaAirWeightHfnsOrigLoop(hfns: unknown, wmap: unknown, acc: unknown): unknown {
  if ((hfns === null)) {
    return reverse(acc);
  } else {
    const f = head(hfns);
    const af = (al_eq(head(f), sym("ptw-l")) ? tail(f) : f);
    const w0 = (wmap.get(xaAirFnName(af)) ?? null);
    return xaAirWeightHfnsOrigLoop(tail(hfns), wmap, cons(cons(((w0 === null) ? xaAirHfnWeight(af) : w0), f), acc));
  }
}

/** Find the bucket index in `[0, k)` with minimum current load (breaking ties by smallest index). */
export function xaAirLptMinIdx(loads: unknown, i: unknown, k: unknown, bestI: unknown, bestV: unknown): unknown {
  if ((i >= k)) {
    return bestI;
  } else {
    const v = al_vec_ref(loads, i);
    if ((v < bestV)) {
      return xaAirLptMinIdx(loads, al_wrap((i + 1n)), k, i, v);
    } else {
      return xaAirLptMinIdx(loads, al_wrap((i + 1n)), k, bestI, bestV);
    }
  }
}

/** Greedily assign descending weighted items to the lightest of `k` buckets (deterministic LPT scheduling). */
export function xaAirLptAssign(witems: unknown, loads: unknown, bmap: unknown, k: unknown): unknown {
  if ((witems === null)) {
    return cons(loads, bmap);
  } else {
    const wi = head(witems);
    const w = head(wi);
    const it = tail(wi);
    const bi = xaAirLptMinIdx(loads, 1n, k, 0n, al_vec_ref(loads, 0n));
    const nloads = i64VecSet(loads, bi, al_wrap((al_vec_ref(loads, bi) + w)));
    const cur = xaSbGetVal(bi, bmap);
    const nbmap = xaSbPut(bi, cons(it, cur), bmap);
    return xaAirLptAssign(tail(witems), nloads, nbmap, k);
  }
}

/** Collect non-empty LPT buckets as `(load . forward-items)` pairs for heaviest-first work-stealing ordering. */
export function xaAirLptCollect(loads: unknown, bmap: unknown, i: unknown, k: unknown, acc: unknown): unknown {
  if ((i >= k)) {
    return reverse(acc);
  } else {
    const rev = xaSbGetVal(i, bmap);
    if ((rev === null)) {
      return xaAirLptCollect(loads, bmap, al_wrap((i + 1n)), k, acc);
    } else {
      return xaAirLptCollect(loads, bmap, al_wrap((i + 1n)), k, cons(cons(al_vec_ref(loads, i), reverse(rev)), acc));
    }
  }
}

/** Strip total-load keys from sorted LPT buckets to produce the final chunk list (heaviest chunk first). */
export function xaAirLptStripLoads(wbuckets: unknown, acc: unknown): unknown {
  if ((wbuckets === null)) {
    return reverse(acc);
  } else {
    return xaAirLptStripLoads(tail(wbuckets), cons(tail(head(wbuckets)), acc));
  }
}

/** Scan `!i64-vec` `loads[i..k)` for the lightest bucket, update `loads` and `!map` `bmap` in place, and continue `xa-air-lpt-assign-u`. */
// local
/** @unique loads: !i64-vec, bmap: !map */
function xaAirLptScanU(witems: unknown, loads: bigint[], bmap: ReadonlyMap<unknown, unknown>, i: bigint, k: bigint, bi: bigint, bv: bigint): unknown {
  if ((i >= k)) {
    const wi = head(witems);
    const nw = al_wrap((bv + head(wi)));
    const cur = (bmap.get(bi) ?? null);
    return xaAirLptAssignU(tail(witems), i64VecSet(loads, bi, nw), mapPut(bmap, bi, cons(tail(wi), cur)), k);
  } else {
    const v = al_vec_ref(loads, i);
    if ((v < bv)) {
      return xaAirLptScanU(witems, loads, bmap, al_wrap((i + 1n)), k, i, v);
    } else {
      return xaAirLptScanU(witems, loads, bmap, al_wrap((i + 1n)), k, bi, bv);
    }
  }
}

/** Greedily assign descending weighted items to the lightest of `k` buckets using in-place `!i64-vec` and `!map` updates. */
// local
/** @unique loads: !i64-vec, bmap: !map */
function xaAirLptAssignU(witems: unknown, loads: bigint[], bmap: ReadonlyMap<unknown, unknown>, k: bigint): unknown {
  if ((witems === null)) {
    return cons(loads, bmap);
  } else {
    const v0 = al_vec_ref(loads, 0n);
    return xaAirLptScanU(witems, loads, bmap, 1n, k, 0n, v0);
  }
}

/** Partition weighted items into up to `nchunks` (clamped >= 1) deterministic LPT buckets ordered heaviest-first for `pmap-vec`. */
export function xaAirLptPartition(witems: unknown, nchunks: unknown): unknown {
  if ((witems === null)) {
    return null;
  } else {
    const n = xaListLen(witems);
    const nc = ((nchunks < 1n) ? 1n : nchunks);
    const k = ((n < nc) ? n : nc);
    const sorted = xaAirWsortDesc(witems);
    const loads: bigint[] = new Array(al_idx(k)).fill(0n); // !unique
    const bmap: ReadonlyMap<unknown, unknown> = new Map(); // !unique
    const res = xaAirLptAssignU(sorted, loads, bmap, k);
    const rawB = xaAirLptCollect(head(res), tail(res), 0n, k, null);
    return xaAirLptStripLoads(xaAirWsortDesc(rawB), null);
  }
}

/**
 * Choose deterministic user chunk count: compiler-scale unified-JIT builds use 64 chunks so each chunk stays
 * L3-resident inside the 16 MiB worker nursery and avoids wave-tail stragglers; all non-JIT builds keep exact layout.
 */
export function xaAirChooseNchunks(n: unknown, unifiedJitP: unknown): unknown {
  if ((al_truthy(unifiedJitP) && (n >= 4096n))) {
    return 64n;
  } else if ((n >= 256n)) {
    return 16n;
  } else if ((n >= 48n)) {
    if (al_truthy(unifiedJitP)) {
      return 11n;
    } else {
      return 12n;
    }
  } else if (al_truthy(unifiedJitP)) {
    return 7n;
  } else {
    return 8n;
  }
}

/** Lower a list of scanned definitions to AIR-H, using LPT-balanced parallel chunks from 64 defs on. */
export function xaAirM4bLowerDefsPar(defs: unknown, sigs: unknown, topFn: unknown, pureClo: unknown): unknown {
  const n = xaListLen(defs);
  if ((n >= 64n)) {
    const k = ((n >= 160n) ? 16n : 8n);
    const chunks = xaAirLptPartition(xaAirWeightDefsLoop(defs, null), k);
    const tasks = xaAirMkLowerTasks(chunks, 0n, sigs, topFn, pureClo, null);
    return xaAirMergeLowerChunks(pmapVec(xaAirParLowerChunk, tasks), 0n, null, null);
  } else {
    const r = xaAirParLowerChunk([0n, defs, sigs, topFn, pureClo]);
    if (al_truthy(xaAirErrP(r))) {
      throw new Error(tail(r));
    } else {
      return tail(r);
    }
  }
}

/** Pack LPT def chunks into a vector of `xa-air-par-lower-chunk` tasks with disjoint data-label base IDs. */
export function xaAirMkLowerTasks(chunks: unknown, idx: unknown, sigs: unknown, topFn: unknown, pureClo: unknown, acc: unknown): unknown {
  if ((chunks === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirMkLowerTasks(tail(chunks), al_wrap((idx + 1n)), sigs, topFn, pureClo, cons([(al_wrap((idx + 1n)) * 1000000n), head(chunks), sigs, topFn, pureClo], acc));
  }
}

/** Prove a private definition has no remaining direct call, tail call, or closure reference. */
export function xaAirM4bInlineLiveName(op: unknown, args: unknown, candidates: unknown, live: unknown): unknown {
  if ((al_truthy(xaAirVCallOpP(op)) || al_equal(op, "h.clo.new"))) {
    const name = xaAirVCalleeName(args);
    if (candidates.has(name)) {
      return mapPut(live, name, true);
    } else {
      return live;
    }
  } else {
    return live;
  }
}

/** Accumulate candidate references in one lowered instruction vector. */
export function xaAirM4bInlineLiveInsts(ins: unknown, i: unknown, n: unknown, candidates: unknown, live: unknown): unknown {
  if ((i >= n)) {
    return live;
  } else {
    const in_ = al_at(ins, i);
    return xaAirM4bInlineLiveInsts(ins, al_wrap((i + 1n)), n, candidates, xaAirM4bInlineLiveName(xaAirInstOp(in_), xaAirInstArgs(in_), candidates, live));
  }
}

/** Include terminators so a surviving tail call keeps its target and closure metadata. */
export function xaAirM4bInlineLiveBlocks(blocks: unknown, i: unknown, n: unknown, candidates: unknown, live: unknown): unknown {
  if ((i >= n)) {
    return live;
  } else {
    const b = al_at(blocks, i);
    const ins = xaAirBlkInsts(b);
    const term = xaAirBlkTerm(b);
    const next = xaAirM4bInlineLiveName(xaAirTermOp(term), xaAirTermArgs(term), candidates, live);
    return xaAirM4bInlineLiveBlocks(blocks, al_wrap((i + 1n)), n, candidates, xaAirM4bInlineLiveInsts(ins, 0n, al_len(ins), candidates, next));
  }
}

/** Scan all rewritten functions, including top-level and lifted closures, before filtering any definitions. */
export function xaAirM4bInlineLiveFns(fns: unknown, candidates: unknown, live: unknown): unknown {
  if ((fns === null)) {
    return live;
  } else {
    const blocks = xaAirFnBlocks(head(fns));
    return xaAirM4bInlineLiveFns(tail(fns), candidates, xaAirM4bInlineLiveBlocks(blocks, 0n, al_len(blocks), candidates, live));
  }
}

/** Keep emitted code in order; retain runtime hooks even when they have no source-level callers. */
export function xaAirM4bInlineShakeFns(fns: unknown, candidates: unknown, live: unknown, dead: unknown, kept: unknown): unknown {
  if ((fns === null)) {
    return cons(reverse(kept), dead);
  } else {
    const fn = head(fns);
    const name = xaAirFnName(fn);
    if ((candidates.has(name) &&
      (!live.has(name)) &&
      (!al_truthy(xaFpStdHookP(name))) &&
      (!al_truthy(xaAirRtJitFnNameP(name))))) {
      return xaAirM4bInlineShakeFns(tail(fns), candidates, live, mapPut(dead, name, true), kept);
    } else {
      return xaAirM4bInlineShakeFns(tail(fns), candidates, live, dead, cons(fn, kept));
    }
  }
}

/** Drop closure and backtrace data for the private definitions removed from codegen. */
export function xaAirM4bInlineKeepOrd(names: unknown, dead: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    return xaAirM4bInlineKeepOrd(tail(names), dead, (dead.has(head(names)) ? acc : cons(head(names), acc)));
  }
}

/** Keep just the codegen flags and literal IDs that M4b fused workers consume; the parent retains analysis state. */
export function xaAirM4bWorkerCmod(mod: unknown, prof: unknown): unknown {
  return makeXaCmod(
    null,
    null,
    xaCmodXcmid(mod),
    (al_truthy(prof) ? xaCmodXcmfuns(mod) : null),
    null,
    null,
    null,
    null,
    null,
    xaCmodXcmsyms(mod),
    null,
    xaCmodXcmstrs(mod),
    null,
    xaCmodXcmbigs(mod),
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    xaCmodXcmprof(mod),
    xaCmodXcmobjpfx(mod),
    xaCmodXcmpure(mod),
    xaCmodO2P(mod),
    xaCmodXcmqlbls(mod),
    xaCmodXcmdbg(mod)
  );
}

/**
 * Fused M4b parallel worker: lowers a slice of defs to AIR, specializes known local closures when inline-p is set,
 * registers lifted lambdas, and compiles each function into a packed x86-64 chunk.
 */
export function xaAirM4bParFusedChunk(task: unknown): unknown {
  const k = nth(0n, task);
  const baseId = nth(1n, task);
  const baseDid = nth(2n, task);
  const chunkDefs = nth(3n, task);
  const cmodp = nth(4n, task);
  const fnSigs = nth(5n, task);
  const flmIn = nth(6n, task);
  const fnLblMap0 = (
    ((!(flmIn === null)) && flmIn.has(sym("xa-fpx-preconditions")))
      ? flmIn
      : xaBeX64FpxLabelMap(flmIn)
  );
  const topFn = nth(7n, task);
  const wopts = nth(8n, task);
  const initJitP = nth(0n, wopts);
  const prof = nth(1n, wopts);
  const inlineP = nth(2n, wopts);
  const pureClo = nth(3n, wopts);
  const wt4 = tail(tail(tail(tail(wopts))));
  const hoistBclo = (pairp(wt4) ? head(wt4) : null);
  const hoistTgt = ((pairp(wt4) && pairp(tail(wt4))) ? head(tail(wt4)) : null);
  const o1Ctx = ((pairp(wt4) && pairp(tail(wt4)) && pairp(tail(tail(wt4)))) ? head(tail(tail(wt4))) : null);
  const st0 = xaAirLMkSt(fnSigs, new Map(), null, baseDid);
  const st0a = xaAirLStSetOpts(st0, pureClo, null, null, topFn);
  const lr = xaAirLLowerDefsLoop(chunkDefs, st0a, null);
  if (al_truthy(xaAirErrP(lr))) {
    throw new Error(tail(lr));
  } else {
    const hfuncs0 = head(tail(lr));
    const chunkData = tail(tail(lr));
    const leafData = ((o1Ctx === null) ? null : nth(2n, o1Ctx));
    const dm0 = xaAirBuildDataMapLoop(chunkData, new Map());
    const dataMap = ((leafData === null) ? dm0 : xaAirBuildDataMapLoop(leafData, dm0));
    const dk0 = xaAirH2lBuildDataKinds(chunkData, new Map());
    const dataKinds = ((leafData === null) ? dk0 : xaAirH2lBuildDataKinds(leafData, dk0));
    const hfuncs1 = (al_truthy(inlineP) ? xaAirOptHKnownCloLocal(hfuncs0) : ((!(o1Ctx === null)) ? xaAirM4bO1ChunkOpt(hfuncs0, o1Ctx, dataKinds) : hfuncs0));
    const objpfx = xaCat3("_c", al_str(k), "_");
    const fnLblMap = xaAirRegLiftedLamsPfxLoop(hfuncs1, fnLblMap0, objpfx, 0n);
    const m0 = xaCmodUpd(
      cmodp,
      _code,
      null,
      _cold,
      null,
      _id,
      baseId,
      _lams,
      null,
      _symord,
      null,
      _strord,
      null,
      _bigord,
      null,
      _quos,
      null,
      _data,
      xaAirEmitLamClosLoop(hfuncs1, fnLblMap, topFn, fnLblMap0, null),
      _dbg,
      xaDwsDbgWorker(xaCmodXcmdbg(cmodp), baseId)
    );
    const bcloTbl = (al_truthy(initJitP) ? new Map() : ((!(hoistBclo === null)) ? hoistBclo : xaAirRtBcloTable()));
    const target = ((hoistTgt === null) ? xaAirRaTargetX64() : hoistTgt);
    const pctx = ((prof === null) ? null : cons(xaCmodXcmfuns(m0), topFn));
    const res = xaAirM4bParFusedChunkLoop(hfuncs1, dataKinds, fnLblMap, dataMap, bcloTbl, m0, xaStreamNew(0n, null), null, target, initJitP, new Map(), null, new Map(), null, pctx, null);
    const mf = nth(0n, res);
    const csst = nth(1n, res);
    const sdefs = nth(2n, res);
    const jit0 = nth(3n, res);
    const bseen0 = nth(4n, res);
    const bacc0 = nth(5n, res);
    const rtRefs = nth(6n, res);
    const b1 = (
      (al_truthy(jit0) || (chunkData === null))
        ? cons(bseen0, bacc0)
        : xaAirM4bScanSexpBclos(chunkData, bcloTbl, bseen0, bacc0)
    );
    const mfd = xaCmodXcmdata(mf);
    const mfq = xaCmodXcmquos(mf);
    const b2 = (
      (al_truthy(jit0) || (mfd === null))
        ? b1
        : xaAirM4bScanSexpBclos(mfd, bcloTbl, head(b1), tail(b1))
    );
    const b3 = (
      (al_truthy(jit0) || (mfq === null))
        ? b2
        : xaAirM4bScanSexpBclos(mfq, bcloTbl, head(b2), tail(b2))
    );
    const bclos = (al_truthy(jit0) ? null : reverse(tail(b3)));
    const jitF = (al_truthy(jit0) ? jit0 : xaAirM4bAnyFullRuntimeRefP(bclos));
    const cpos0 = head(csst);
    const cpad = (al_truthy(xaCmodO2P(mf)) ? xaAlign32Pad(cpos0) : 0n);
    const cpos = al_wrap((cpos0 + cpad));
    const cacc = xaPushNops(cpad, nth(2n, csst));
    const packed = xaParPackCacc(cacc, 0n, null, null);
    const pchunk = [
      cpos,
      nth(0n, packed),
      nth(1n, packed),
      nth(2n, packed),
      sdefs,
      xaCmodXcmcold(mf),
      xaCmodXcmsymord(mf),
      xaCmodXcmstrord(mf),
      xaCmodXcmbigord(mf),
      mfq,
      mfd,
      xaCmodXcmdbg(mf)
    ];
    return [pchunk, jitF, bclos, (al_truthy(jitF) ? null : rtRefs)];
  }
}

/** Sum cons-cell counts of all static quote images (`>= xa-qs-min-cells` cells) in `(qid . qv)` list `quos`. */
// local
function xaAirM4bQsCellsSum(quos: unknown, acc: unknown): unknown {
  if ((quos === null)) {
    return acc;
  } else {
    const qv = tail(head(quos));
    const n = (pairp(qv) ? xaQsCellsLoop([qv], 0n) : -1n);
    return xaAirM4bQsCellsSum(tail(quos), ((n >= xaQsMinCells()) ? al_wrap((acc + n)) : acc));
  }
}

/**
 * True when `call.rt` callee `rtn` always allocates and returns a fresh boxed `f64` value (`rt_b_f64` is excluded
 * because it returns an existing `f64` argument unchanged, preserving `eq` identity).
 */
// local
function xaAirM4bF64RtFreshP(op: unknown, args: unknown): unknown {
  return (
    al_equal(op, "call.rt")
      ? (
        pairp(args)
          ? (
            al_eq(xaAirVOpTag(head(args)), sym("imm-sym"))
              ? (() => {
                const rtn = al_str(xaAirVOpArg1(head(args)));
                return (
                  al_equal(rtn, "rt_b_f64_add") ||
                  (
                    al_equal(rtn, "rt_b_f64_sub") ||
                    (
                      al_equal(rtn, "rt_b_f64_mul") ||
                      (
                        al_equal(rtn, "rt_b_f64_div") ||
                        (
                          al_equal(rtn, "rt_b_f64_sqrt") ||
                          (
                            al_equal(rtn, "rt_b_f64_floor") ||
                            (
                              al_equal(rtn, "rt_b_f64_ceil") ||
                              (
                                al_equal(rtn, "rt_b_f64_trunc") ||
                                (al_equal(rtn, "rt_b_f64_vec_ref") || al_equal(rtn, "rt_b_f32_vec_ref"))
                              )
                            )
                          )
                        )
                      )
                    )
                  )
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** True when `call.rt` callee `rtn` is guaranteed to return a boxed `f64` value (may alias its input, e.g. `rt_b_f64`). */
// local
function xaAirM4bF64RtKnownP(op: unknown, args: unknown): unknown {
  return al_or(
    xaAirM4bF64RtFreshP(op, args),
    () => (
      al_equal(op, "call.rt") &&
      (
        pairp(args) &&
        (
          al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
          al_equal(al_str(xaAirVOpArg1(head(args))), "rt_b_f64")
        )
      )
    )
  );
}

/**
 * True when instruction `(op args)` consumes boxed `f64` operands without observing `eq` identity or escaping them.
 * When `allow-unbox-p` is nil, `h.f64.unbox` is treated as escaping so Rule 2(b) leaves box->unbox chains for Rule 1.
 */
// local
function xaAirM4bF64RtSafeUseP(op: unknown, args: unknown, allowUnboxP: unknown): unknown {
  return al_or(
    (al_truthy(allowUnboxP) ? al_equal(op, "h.f64.unbox") : null),
    () => (
      al_equal(op, "call.rt")
        ? (
          pairp(args)
            ? (
              al_eq(xaAirVOpTag(head(args)), sym("imm-sym"))
                ? (() => {
                  const rtn = al_str(xaAirVOpArg1(head(args)));
                  return (
                    al_equal(rtn, "rt_b_f64_add") ||
                    (
                      al_equal(rtn, "rt_b_f64_sub") ||
                      (
                        al_equal(rtn, "rt_b_f64_mul") ||
                        (
                          al_equal(rtn, "rt_b_f64_div") ||
                          (
                            al_equal(rtn, "rt_b_f64_sqrt") ||
                            (
                              al_equal(rtn, "rt_b_f64_floor") ||
                              (
                                al_equal(rtn, "rt_b_f64_ceil") ||
                                (
                                  al_equal(rtn, "rt_b_f64_trunc") ||
                                  (
                                    al_equal(rtn, "rt_b_f64_lt") ||
                                    (
                                      al_equal(rtn, "rt_b_f64_gt") ||
                                      (
                                        al_equal(rtn, "rt_b_f64_eq") ||
                                        (
                                          al_equal(rtn, "rt_b_f64_to_int") ||
                                          (al_equal(rtn, "rt_b_f64_vec_set") || al_equal(rtn, "rt_b_f32_vec_set"))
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
                  );
                })()
                : null
            )
            : null
        )
        : null
    )
  );
}

/** Record every variable referenced in operand list `ops` (including inside `blk-ref` and `sw-arm`) into `esc`. */
// local
function xaAirM4bMarkOps(ops: unknown, esc: unknown): unknown {
  if ((ops === null)) {
    return esc;
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    if (al_eq(tg, sym("var"))) {
      return xaAirM4bMarkOps(tail(ops), mapPut(esc, xaAirVOpArg1(o), true));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirM4bMarkOps(xaAppendFast(nth(2n, o), tail(ops)), esc);
    } else if ((pairp(o) && al_eq(head(o), sym("sw-arm")))) {
      return xaAirM4bMarkOps(cons(nth(2n, o), tail(ops)), esc);
    } else {
      return xaAirM4bMarkOps(tail(ops), esc);
    }
  }
}

/** Record operands of instructions that may escape or observe identity on a `val` into `esc`. */
// local
function xaAirM4bF64EscInsts(insts: unknown, i: unknown, n: unknown, allowUnboxP: unknown, esc: unknown): unknown {
  if ((i >= n)) {
    return esc;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    return xaAirM4bF64EscInsts(insts, al_wrap((i + 1n)), n, allowUnboxP, (al_truthy(xaAirM4bF64RtSafeUseP(op, args, allowUnboxP)) ? esc : xaAirM4bMarkOps(args, esc)));
  }
}

/** Collect all variables in `blocks` that reach a terminator or any non-f64-consumer instruction. */
// local
function xaAirM4bF64EscBlks(blocks: unknown, b: unknown, nb: unknown, allowUnboxP: unknown, esc: unknown): unknown {
  if ((b >= nb)) {
    return esc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const e1 = xaAirM4bF64EscInsts(iv, 0n, al_len(iv), allowUnboxP, esc);
    const e2 = ((term === null) ? e1 : xaAirM4bMarkOps(xaAirTermArgs(term), e1));
    return xaAirM4bF64EscBlks(blocks, al_wrap((b + 1n)), nb, allowUnboxP, e2);
  }
}

/** Live use count of `nm` from incremental map `rem` (falling back to initial `uses`). */
// local
function xaAirM4bLiveUse(nm: unknown, uses: unknown, rem: unknown): unknown {
  const c0 = (rem.get(nm) ?? null);
  const c = ((c0 === null) ? (uses.get(nm) ?? null) : c0);
  if (numberp(c)) {
    return c;
  } else {
    return 0n;
  }
}

/** Update live use counts `rem` when folding instruction `d0 -> tgt` that consumed operand `consumed`. */
// local
function xaAirM4bTransferUses(d0: unknown, consumed: unknown, tgt: unknown, uses: unknown, rem: unknown): unknown {
  const dc = xaAirM4bLiveUse(d0, uses, rem);
  const cc = xaAirM4bLiveUse(consumed, uses, rem);
  const r1 = mapPut(rem, consumed, al_wrap((cc - 1n)));
  const tc = xaAirM4bLiveUse(tgt, uses, r1);
  return mapPut(r1, tgt, al_wrap((tc + dc)));
}

/** Fast check for whether any instruction in `blocks` is `h.f64.box` or `h.f64.unbox`. */
// local
function xaAirM4bHasF64BoxInstsP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const op = al_str(xaAirInstOp(al_vec_ref(insts, i)));
    return (al_equal(op, "h.f64.box") || al_equal(op, "h.f64.unbox"));
  })())) {
    return true;
  } else {
    return xaAirM4bHasF64BoxInstsP(insts, al_wrap((i + 1n)), n);
  }
}

/** Fast scan across all blocks of a function to skip `xa-air-m4b-f64-clean` with zero allocations when absent. */
// local
function xaAirM4bHasF64BoxP(blocks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blocks, b));
    if (al_truthy(xaAirM4bHasF64BoxInstsP(iv, 0n, al_len(iv)))) {
      return true;
    } else {
      return xaAirM4bHasF64BoxP(blocks, al_wrap((b + 1n)), nb);
    }
  }
}

/**
 * Fold same-block `(h.f64.unbox (h.f64.box raw))` and `(h.f64.box (h.f64.unbox x))` roundtrips in one block.
 * `st` is `(box-src unb-src fresh-f64 known-f64 rem cand-dead sub chg)`. Returns `(insts-vec rem cand-dead sub chg)`.
 */
// local
function xaAirM4bF64CleanInsts(insts: unknown, i: unknown, n: unknown, vt: unknown, kinds: unknown, uses: unknown, esc: unknown, st: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return [xaAirListToVec(reverse(acc)), nth(4n, st), nth(5n, st), nth(6n, st), nth(7n, st)];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const sub = nth(6n, st);
    const args0 = xaAirInstArgs(ins);
    const args = ((al_len(sub) === 0n) ? args0 : xaAirOptSubstOps(args0, sub, null));
    const ins1 = (
      al_eq(args, args0)
        ? ins
        : xaAirMkInst(
          xaAirInstDsts(ins),
          xaAirInstOp(ins),
          args,
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        )
    );
    const ds = xaAirInstDsts(ins);
    const d0 = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    const uq = al_or(
      xaAirVHasFactP(xaAirInstFacts(ins), "unique"),
      () => (al_truthy(d0) ? xaAirOptHInlineDstsUniqueP(ds, vt) : null)
    );
    const a0v = (
      (pairp(args) && (tail(args) === null) && al_eq(xaAirVOpTag(head(args)), sym("var")))
        ? xaAirVOpArg1(head(args))
        : null
    );
    if ((al_truthy(d0) &&
      (!al_truthy(uq)) &&
      al_truthy(a0v) &&
      al_equal(op, "h.f64.unbox") &&
      (nth(0n, st)).has(a0v))) {
      const raw = ((nth(0n, st)).get(a0v) ?? null);
      const rem1 = xaAirM4bTransferUses(d0, a0v, raw, uses, nth(4n, st));
      return xaAirM4bF64CleanInsts(insts, al_wrap((i + 1n)), n, vt, kinds, uses, esc, [
        nth(0n, st),
        nth(1n, st),
        nth(2n, st),
        nth(3n, st),
        rem1,
        mapPut(nth(5n, st), a0v, true),
        mapPut(sub, d0, [sym("var"), raw]),
        true
      ], acc);
    } else if ((al_truthy(d0) &&
      (!al_truthy(uq)) &&
      al_truthy(a0v) &&
      al_equal(op, "h.f64.box") &&
      (nth(1n, st)).has(a0v) &&
      al_truthy((() => {
        const x = ((nth(1n, st)).get(a0v) ?? null);
        return (
          (!(al_truthy(xaAirVHasFactP(xaAirVValFacts(x, vt), "unique"))))
            ? (
              ((nth(2n, st)).has(x) &&
                (xaAirM4bLiveUse(x, uses, nth(4n, st)) === 1n) &&
                (xaAirM4bLiveUse(a0v, uses, nth(4n, st)) === 1n))
                ? true
                : (
                  (!esc.has(d0))
                    ? ((nth(3n, st)).has(x) ? true : xaAirOptHFactsSatisfyP(xaAirVValFacts(x, vt), "f64"))
                    : null
                )
            )
            : null
        );
      })()))) {
      const x = ((nth(1n, st)).get(a0v) ?? null);
      const fr1 = ((nth(2n, st)).has(x) ? mapDel(nth(2n, st), x) : nth(2n, st));
      const rem1 = xaAirM4bTransferUses(d0, a0v, x, uses, nth(4n, st));
      return xaAirM4bF64CleanInsts(insts, al_wrap((i + 1n)), n, vt, kinds, uses, esc, [
        nth(0n, st),
        nth(1n, st),
        fr1,
        nth(3n, st),
        rem1,
        mapPut(nth(5n, st), a0v, true),
        mapPut(sub, d0, [sym("var"), x]),
        true
      ], acc);
    } else {
      const bs1 = (
        (al_truthy(d0) && (!al_truthy(uq)) && al_truthy(a0v) && al_equal(op, "h.f64.box"))
          ? mapPut(nth(0n, st), d0, a0v)
          : nth(0n, st)
      );
      const us1 = (
        (al_truthy(d0) && (!al_truthy(uq)) && al_truthy(a0v) && al_equal(op, "h.f64.unbox"))
          ? mapPut(nth(1n, st), d0, a0v)
          : nth(1n, st)
      );
      const isFr = (
        al_truthy(d0)
          ? ((!al_truthy(uq)) ? (al_equal(op, "h.f64.box") ? true : xaAirM4bF64RtFreshP(op, args)) : null)
          : null
      );
      const fr1 = (al_truthy(isFr) ? mapPut(nth(2n, st), d0, true) : nth(2n, st));
      const isKn = (
        al_truthy(isFr)
          ? isFr
          : al_or(
            (al_truthy(d0) ? ((!al_truthy(uq)) ? xaAirM4bF64RtKnownP(op, args) : null) : null),
            () => (
              al_truthy(d0)
                ? (
                  al_bool((!(kinds === null))) &&
                  (
                    al_equal(op, "h.const") &&
                    (
                      pairp(args) &&
                      (
                        al_eq(xaAirVOpTag(head(args)), sym("imm-data")) &&
                        al_equal(xaSbGetVal(al_str(xaAirVOpArg1(head(args))), kinds), "f64")
                      )
                    )
                  )
                )
                : null
            )
          )
      );
      const kn1 = (al_truthy(isKn) ? mapPut(nth(3n, st), d0, true) : nth(3n, st));
      return xaAirM4bF64CleanInsts(insts, al_wrap((i + 1n)), n, vt, kinds, uses, esc, [bs1, us1, fr1, kn1, nth(4n, st), nth(5n, st), sub, nth(7n, st)], cons(ins1, acc));
    }
  }
}

/** Filter instructions of `iv` dropping any `cand-dead` def whose final post-substitution use count in `uses2` is 0. */
// local
function xaAirM4bPruneDeadInsts(iv: unknown, i: unknown, n: unknown, candDead: unknown, uses2: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(iv, i);
    const ds = xaAirInstDsts(ins);
    const d0 = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    const drop = (
      al_truthy(d0)
        ? (al_bool(candDead.has(d0)) && al_bool(((uses2.get(d0) ?? null) === null)))
        : null
    );
    return xaAirM4bPruneDeadInsts(iv, al_wrap((i + 1n)), n, candDead, uses2, (al_truthy(drop) ? acc : cons(ins, acc)));
  }
}

/** Drop truly dead `cand-dead` box/unbox instructions across all substituted blocks using exact post-subst `uses2`. */
// local
function xaAirM4bPruneDeadBlks(blocks: unknown, b: unknown, nb: unknown, candDead: unknown, uses2: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const niv = xaAirM4bPruneDeadInsts(iv, 0n, al_len(iv), candDead, uses2, null);
    return xaAirM4bPruneDeadBlks(blocks, al_wrap((b + 1n)), nb, candDead, uses2, cons(
      xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        niv,
        xaAirBlkTerm(blk),
        xaAirBlkAttrs(blk)
      ),
      acc
    ));
  }
}

/** Run same-block `h.f64.box`/`h.f64.unbox` cleanup over all blocks of a function. */
// local
function xaAirM4bF64CleanBlks(blocks: unknown, b: unknown, nb: unknown, vt: unknown, kinds: unknown, uses: unknown, esc: unknown, rem: unknown, cdead: unknown, sub: unknown, chg: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return [xaAirListToVec(reverse(acc)), cdead, sub, chg];
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirM4bF64CleanInsts(iv, 0n, al_len(iv), vt, kinds, uses, esc, [new Map(), new Map(), new Map(), new Map(), rem, cdead, sub, chg], null);
    const sub1 = nth(3n, r);
    const term0 = xaAirBlkTerm(blk);
    const term1 = ((al_len(sub1) === 0n) ? term0 : xaAirOptSubstTerm(term0, sub1));
    return xaAirM4bF64CleanBlks(blocks, al_wrap((b + 1n)), nb, vt, kinds, uses, esc, nth(1n, r), nth(2n, r), sub1, nth(4n, r), cons(
      xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        nth(0n, r),
        term1,
        xaAirBlkAttrs(blk)
      ),
      acc
    ));
  }
}

/** Eliminate redundant same-block `h.f64.box`/`h.f64.unbox` pairs left by M4b jump merging or -O1 `_rmv` unboxing. */
export function xaAirM4bF64Clean(fn: unknown, kinds: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if ((!(al_truthy(xaAirM4bHasF64BoxP(blocks, 0n, nb))))) {
    return fn;
  } else {
    const vt = xaAirFnValtbl(fn);
    const uses = xaAirOptCountUsesBlks(blocks, 0n, nb, new Map());
    const esc = xaAirM4bF64EscBlks(blocks, 0n, nb, null, new Map());
    const r = xaAirM4bF64CleanBlks(blocks, 0n, nb, vt, kinds, uses, esc, new Map(), new Map(), new Map(), null, null);
    if ((!(al_truthy(nth(3n, r))))) {
      return fn;
    } else {
      const bs1 = nth(0n, r);
      const cdead = nth(1n, r);
      const sub = nth(2n, r);
      const bs2 = ((al_len(sub) === 0n) ? bs1 : xaAirOptApplySubstBlks(bs1, 0n, al_len(bs1), sub, null));
      const bs3 = (
        (al_len(cdead) === 0n)
          ? bs2
          : xaAirM4bPruneDeadBlks(bs2, 0n, al_len(bs2), cdead, xaAirOptCountUsesBlks(bs2, 0n, al_len(bs2), new Map()), null)
      );
      return xaAirOptRebuildFn(fn, bs3);
    }
  }
}

/** True when `fn` is a closed-world `_rmv` / `_rmv6` multi-return worker eligible for in-place `f64` slot unboxing. */
// local
function xaAirM4bRmvWorkerP(fn: unknown): unknown {
  const nm = xaAirFnName(fn);
  const rets = xaAirFnRets(fn);
  const n = xaListLen(rets);
  return (
    al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "closed-world"))
      ? (
        al_truthy(al_or(xaAirW13bEndsWithP(nm, "_rmv"), () => xaAirW13bEndsWithP(nm, "_rmv6")))
          ? ((n >= 2n) ? ((n <= 8n) ? xaAirIpaAllValP(rets) : null) : null)
          : null
      )
      : null
  );
}

/** True when `fns` contains at least one closed-world `_rmv` / `_rmv6` worker. */
export function xaAirM4bRmvAnyP(fns: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else if (al_truthy((() => {
    const nm = xaAirFnName(head(fns));
    return (
      al_truthy(xaAirVHasAttrP(xaAirFnAttrs(head(fns)), "closed-world"))
        ? al_or(xaAirW13bEndsWithP(nm, "_rmv"), () => xaAirW13bEndsWithP(nm, "_rmv6"))
        : null
    );
  })())) {
    return true;
  } else {
    return xaAirM4bRmvAnyP(tail(fns));
  }
}

/** True when any function in `fns` already carries the `raw-mv` attribute (indicating `xa-air-w13b-promote-mod` ran). */
export function xaAirM4bAnyRawMvP(fns: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else if (al_truthy(xaAirVHasAttrP(xaAirFnAttrs(head(fns)), "raw-mv"))) {
    return true;
  } else {
    return xaAirM4bAnyRawMvP(tail(fns));
  }
}

/** True when S-expression worklist `stk` contains a `(values ...)` form anywhere outside quotes. */
// local
function xaAirM4bSexpHasValuesP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((!pairp(x))) {
      return xaAirM4bSexpHasValuesP(rem);
    } else if (al_eq(head(x), sym("quote"))) {
      return xaAirM4bSexpHasValuesP(rem);
    } else if ((symbolp(head(x)) &&
      al_equal(al_str(head(x)), "values") &&
      pairp(tail(x)) &&
      pairp(tail(tail(x))))) {
      return true;
    } else {
      return xaAirM4bSexpHasValuesP(cons(head(x), cons(tail(x), rem)));
    }
  }
}

/** True when any private `def-` in `names` contains a multi-value `(values ...)` form. */
// local
function xaAirM4bPrivHasValuesP(names: unknown, funs: unknown): unknown {
  if ((names === null)) {
    return null;
  } else if (al_truthy((() => {
    const rec = xaSbGetVal(head(names), funs);
    return (pairp(rec) ? xaAirM4bSexpHasValuesP(nth(3n, rec)) : null);
  })())) {
    return true;
  } else {
    return xaAirM4bPrivHasValuesP(tail(names), funs);
  }
}

/** Fast AST check for whether `-O1` `cmod` can produce any closed-world `_rmv` workers. */
export function xaAirM4bO1HasRmvP(cmod: unknown): unknown {
  return (
    al_truthy(xaAirW13bModeOnP(cmod))
      ? (() => {
        const exports = xaBuildNameSet(xaCmodXcmexports(cmod), null);
        const priv = xaAirM4bInlinePrivate(xaCmodXcmfunord(cmod), xaCmodXcmlocals(cmod), exports, null);
        return xaAirM4bPrivHasValuesP(priv, xaCmodXcmfuns(cmod));
      })()
      : null
  );
}

/** Collect eligible closed-world `_rmv` workers into map `acc`. */
// local
function xaAirM4bRmvCollectCands(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    return xaAirM4bRmvCollectCands(tail(fns), (al_truthy(xaAirM4bRmvWorkerP(fn)) ? mapPut(acc, xaAirFnName(fn), fn) : acc));
  }
}

/** Bitmask of destination indices `j` in `dsts` whose variable appears in `esc` (cannot unbox `'const` slots). */
// local
function xaAirM4bRmvDstEscMask(dsts: unknown, j: unknown, esc: unknown, mask: unknown): unknown {
  if ((dsts === null)) {
    return mask;
  } else {
    const nm = xaAirVDstName(head(dsts));
    return xaAirM4bRmvDstEscMask(tail(dsts), al_wrap((j + 1n)), esc, (esc.has(nm) ? (mask | al_wrap((1n << (j & 63n)))) : mask));
  }
}

/** Scan instructions of one caller block for calls targeting `_rmv` candidates `cands`, updating `(bad . ncm)`. */
// local
function xaAirM4bRmvScanInsts(insts: unknown, i: unknown, n: unknown, vt: unknown, esc: unknown, cands: unknown, bad: unknown, ncm: unknown): unknown {
  if ((i >= n)) {
    return cons(bad, ncm);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const cname = (
      ((al_equal(op, "call") || al_equal(op, "call.u")) &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
        ? al_str(xaAirVOpArg1(head(args)))
        : null
    );
    const cfn = ((cname === null) ? null : (cands.get(cname) ?? null));
    if ((cfn === null)) {
      return xaAirM4bRmvScanInsts(insts, al_wrap((i + 1n)), n, vt, esc, cands, bad, ncm);
    } else {
      const ok = (
        al_equal(op, "call")
          ? (
            al_truthy(xaAirIpaCallOkP(ins, vt))
              ? (
                (xaAirInstFacts(ins) === null)
                  ? (
                    (xaAirVGetAttr(xaAirInstAttrs(ins), "abi") === null)
                      ? (
                        al_truthy(xaAirOptHInlineArgsMatchP(tail(args), xaAirFnParams(cfn), vt))
                          ? xaAirOptHInlineDstsMatchP(xaAirInstDsts(ins), xaAirFnRets(cfn))
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
      const nbad = (al_truthy(ok) ? bad : mapPut(bad, cname, true));
      const m0 = (() => {
        const v = (ncm.get(cname) ?? null);
        if ((v === null)) {
          return 0n;
        } else {
          return v;
        }
      })();
      const m1 = xaAirM4bRmvDstEscMask(xaAirInstDsts(ins), 0n, esc, m0);
      return xaAirM4bRmvScanInsts(insts, al_wrap((i + 1n)), n, vt, esc, cands, nbad, mapPut(ncm, cname, m1));
    }
  }
}

/** Scan blocks of one caller for `_rmv` call safety and non-plain `tailcall` / `tailcall.u` into candidates. */
// local
function xaAirM4bRmvScanBlks(blocks: unknown, b: unknown, nb: unknown, vt: unknown, esc: unknown, cands: unknown, bad: unknown, ncm: unknown): unknown {
  if ((b >= nb)) {
    return cons(bad, ncm);
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirM4bRmvScanInsts(iv, 0n, al_len(iv), vt, esc, cands, bad, ncm);
    const term = xaAirBlkTerm(blk);
    const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    const tc = (
      ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
        pairp(targs) &&
        al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")))
        ? al_str(xaAirVOpArg1(head(targs)))
        : null
    );
    const nbad = (
      (al_truthy(tc) &&
        cands.has(tc) &&
        (al_equal(top, "tailcall.u") || (!(xaAirTermAttrs(term) === null))))
        ? mapPut(head(r), tc, true)
        : head(r)
    );
    return xaAirM4bRmvScanBlks(blocks, al_wrap((b + 1n)), nb, vt, esc, cands, nbad, tail(r));
  }
}

/** Scan all callers in `fns` for unsafe `_rmv` sites and per-slot escape masks. Returns `(bad . ncm)`. */
// local
function xaAirM4bRmvScanCallers(fns: unknown, cands: unknown, bad: unknown, ncm: unknown): unknown {
  if ((fns === null)) {
    return cons(bad, ncm);
  } else {
    const fn = head(fns);
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const esc = xaAirM4bF64EscBlks(blks, 0n, nb, true, new Map());
    const r = xaAirM4bRmvScanBlks(blks, 0n, nb, xaAirFnValtbl(fn), esc, cands, bad, ncm);
    return xaAirM4bRmvScanCallers(tail(fns), cands, head(r), tail(r));
  }
}

/**
 * True when operand `op` has exact use count 1 at every hop along single-edge params and checks back to a fresh
 * non-aliasing producer (rejecting `rt_b_f64` and any box that also escapes into a list, vec, or sibling slot).
 */
// local
function xaAirM4bRmvUniqueChainP(op: unknown, vt: unknown, blocks: unknown, inc1: unknown, useCnt: unknown, fuel: unknown): unknown {
  if (((fuel <= 0n) || (!(al_eq(xaAirVOpTag(op), sym("var")))))) {
    return null;
  } else {
    const nm = xaAirVOpArg1(op);
    if ((!(al_equal((useCnt.get(nm) ?? null), 1n)))) {
      return null;
    } else {
      const ve = (vt.get(nm) ?? null);
      const dop = ((ve === null) ? "" : nth(5n, ve));
      if (al_equal(dop, "param")) {
        const blk = al_vec_ref(blocks, nth(3n, ve));
        const args = (inc1.get(xaAirBlkName(blk)) ?? null);
        const j = ((args === null) ? -1n : xaAirIpaParamIdx(xaAirBlkParams(blk), nm, 0n));
        if (((j < 0n) || (j >= xaListLen(args)))) {
          return null;
        } else {
          return xaAirM4bRmvUniqueChainP(nth(j, args), vt, blocks, inc1, useCnt, al_wrap((fuel - 1n)));
        }
      } else if ((al_equal(dop, "h.check") || al_equal(dop, "h.refine"))) {
        const ins = xaAirIpaDefInst(nm, vt, blocks);
        const args = ((ins === null) ? null : xaAirInstArgs(ins));
        const src = (al_equal(dop, "h.check") ? nth(1n, args) : head(args));
        if ((src === null)) {
          return null;
        } else {
          return xaAirM4bRmvUniqueChainP(src, vt, blocks, inc1, useCnt, al_wrap((fuel - 1n)));
        }
      } else if (al_equal(dop, "call.rt")) {
        const ins = xaAirIpaDefInst(nm, vt, blocks);
        const args = ((ins === null) ? null : xaAirInstArgs(ins));
        return al_bool((!(pairp(args) &&
          al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
          al_equal(al_str(xaAirVOpArg1(head(args))), "rt_b_f64"))));
      } else {
        return true;
      }
    }
  }
}

/**
 * Classify slot `j` across all return `sites`: `'f64` when every site is uniquely-used fresh (or fresh/const with >=1
 * uniquely-used fresh and `allow-const` true), else `'val`.
 */
// local
function xaAirM4bRmvSlotCls(sites: unknown, j: unknown, ctx: unknown, useCnt: unknown, allowConst: unknown, hasFresh: unknown): unknown {
  if ((sites === null)) {
    if (al_truthy(hasFresh)) {
      return sym("f64");
    } else {
      return sym("val");
    }
  } else {
    const op = nth(j, nth(1n, head(sites)));
    const c = xaAirIpaF64Class(op, ctx);
    if ((al_eq(c, sym("fresh")) &&
      al_truthy(xaAirM4bRmvUniqueChainP(op, nth(0n, ctx), nth(1n, ctx), nth(2n, ctx), useCnt, 16n)))) {
      return xaAirM4bRmvSlotCls(tail(sites), j, ctx, useCnt, allowConst, true);
    } else if ((al_truthy(allowConst) && al_eq(c, sym("const")))) {
      return xaAirM4bRmvSlotCls(tail(sites), j, ctx, useCnt, allowConst, hasFresh);
    } else {
      return sym("val");
    }
  }
}

/** Classify all `n` return slots of a candidate `_rmv` worker from `j` upward. */
// local
function xaAirM4bRmvClsLoop(sites: unknown, j: unknown, n: unknown, ctx: unknown, useCnt: unknown, ncm: unknown, acc: unknown): unknown {
  if ((j >= n)) {
    return reverse(acc);
  } else {
    const allowC = al_bool(((ncm & al_wrap((1n << (j & 63n)))) === 0n));
    return xaAirM4bRmvClsLoop(sites, al_wrap((j + 1n)), n, ctx, useCnt, ncm, cons(xaAirM4bRmvSlotCls(sites, j, ctx, useCnt, allowC, null), acc));
  }
}

/** True when `cls` fits `raw-mv` hardware registers (`ng <= 4`, `nf <= fp-lim`, `ng + nf <= 8`). */
// local
function xaAirM4bRmvLanesOkP(cls: unknown, fpLim: unknown, ng: unknown, nf: unknown): unknown {
  if ((cls === null)) {
    return (al_bool((ng <= 4n)) && (al_bool((nf <= fpLim)) && al_bool((al_wrap((ng + nf)) <= 8n))));
  } else if (al_eq(head(cls), sym("f64"))) {
    return xaAirM4bRmvLanesOkP(tail(cls), fpLim, ng, al_wrap((nf + 1n)));
  } else {
    return xaAirM4bRmvLanesOkP(tail(cls), fpLim, al_wrap((ng + 1n)), nf);
  }
}

/** Local multi-return `f64`-unboxing analysis of closed-world `_rmv` worker `fn` (`2..8` slots). */
// local
function xaAirM4bRmvLocal(fn: unknown, dk: unknown, ncm: unknown): unknown {
  const nm = xaAirFnName(fn);
  const rets = xaAirFnRets(fn);
  const n = xaListLen(rets);
  const fpLim = (al_truthy(xaAirW13bEndsWithP(nm, "_rmv6")) ? 6n : 8n);
  if ((!(al_truthy(xaAirIpaCalleeOkP(fn, 600n))))) {
    return null;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const inc = xaAirIpaIncBlks(blocks, 0n, nb, new Map());
    const rc = xaAirIpaRjCands(blocks, 0n, nb, n, inc, new Map());
    const joins = xaAirIpaRjKeep(mapKeys(rc), rc, al_wrap((al_len(rc) + 1n)), new Map());
    const sf = xaAirIpaRetSites(blocks, 0n, nb, joins, null, null);
    if (((sf === null) || ((nth(0n, sf) === null) && (nth(1n, sf) === null)))) {
      return null;
    } else {
      const vt = xaAirFnValtbl(fn);
      const useCnt = xaAirOptCountUsesBlks(blocks, 0n, nb, new Map());
      const ctx = [vt, blocks, xaAirIpaInc1(mapKeys(inc), inc, xaAirBlkName(al_vec_ref(blocks, 0n)), new Map()), dk];
      const cls = ((nth(0n, sf) === null) ? null : xaAirM4bRmvClsLoop(nth(0n, sf), 0n, n, ctx, useCnt, ncm, null));
      const sp = (
        (al_truthy(cls) &&
          al_truthy(xaAirVInListP(sym("f64"), cls)) &&
          al_truthy(xaAirM4bRmvLanesOkP(cls, fpLim, 0n, 0n)))
          ? [sym("mv"), cls]
          : null
      );
      return [nth(0n, sf), nth(1n, sf), joins, sp, ctx, useCnt];
    }
  }
}

/** Analyze all non-escaped, non-bad `_rmv` candidates in `names` into `(lcs . specs)`. */
// local
function xaAirM4bRmvAnalyze(names: unknown, cands: unknown, esc: unknown, badMv: unknown, bad: unknown, nstail: unknown, ncm: unknown, dk: unknown, lcs: unknown, specs: unknown): unknown {
  if ((names === null)) {
    return cons(lcs, specs);
  } else {
    const nm = head(names);
    const skip = (al_bool(esc.has(nm)) || (al_bool(badMv.has(nm)) || al_bool(bad.has(nm))));
    const mask = (
      nstail.has(nm)
        ? -1n
        : (() => {
          const v = (ncm.get(nm) ?? null);
          if ((v === null)) {
            return 0n;
          } else {
            return v;
          }
        })()
    );
    const lc = (al_truthy(skip) ? null : xaAirM4bRmvLocal((cands.get(nm) ?? null), dk, mask));
    const sp0 = ((lc === null) ? null : nth(3n, lc));
    return xaAirM4bRmvAnalyze(tail(names), cands, esc, badMv, bad, nstail, ncm, dk, ((lc === null) ? lcs : mapPut(lcs, nm, lc)), ((lc === null) ? specs : ((!(sp0 === null)) ? mapPut(specs, nm, sp0) : ((!(nth(1n, lc) === null)) ? mapPut(specs, nm, sym("pending")) : specs))));
  }
}

/** Resolve forwarding `fwds` of candidate `nm` against `specs`: returns `cur`, `'pending`, or `nil` (reject). */
// local
function xaAirM4bRmvFwdsOk(fwds: unknown, nm: unknown, cur: unknown, specs: unknown): unknown {
  if ((fwds === null)) {
    return cur;
  } else {
    const tgt = nth(1n, head(fwds));
    const tsp = (al_equal(tgt, nm) ? cur : (specs.get(tgt) ?? null));
    if (al_equal(tgt, nm)) {
      return xaAirM4bRmvFwdsOk(tail(fwds), nm, cur, specs);
    } else if ((tsp === null)) {
      return null;
    } else if (al_eq(tsp, sym("pending"))) {
      return xaAirM4bRmvFwdsOk(tail(fwds), nm, ((cur === null) ? sym("pending") : cur), specs);
    } else if (((cur === null) || al_eq(cur, sym("pending")))) {
      return xaAirM4bRmvFwdsOk(tail(fwds), nm, tsp, specs);
    } else if (al_equal(cur, tsp)) {
      return xaAirM4bRmvFwdsOk(tail(fwds), nm, cur, specs);
    } else {
      return null;
    }
  }
}

/** True when every tailcall target in `tgts` of caller `caller` agrees with `caller`'s spec in `specs`. */
// local
function xaAirM4bRmvTedgeOkP(tgts: unknown, caller: unknown, csp: unknown, specs: unknown): unknown {
  if ((tgts === null)) {
    return true;
  } else if (al_truthy((() => {
    const tgt = head(tgts);
    const tsp = (symbolp(tgt) ? null : (specs.get(tgt) ?? null));
    return (
      (al_bool((!(csp === null))) && al_bool((!(al_equal(csp, tsp))))) ||
      (al_bool((!(tsp === null))) && al_bool((!(al_equal(csp, tsp)))))
    );
  })())) {
    return null;
  } else {
    return xaAirM4bRmvTedgeOkP(tail(tgts), caller, csp, specs);
  }
}

/** Demote any candidate in `specs` touched by an inconsistent tailcall edge in `tkeys` / `tedges`. */
// local
function xaAirM4bRmvDemoteTedges(tkeys: unknown, tedges: unknown, specs: unknown, chg: unknown): unknown {
  if ((tkeys === null)) {
    return cons(specs, chg);
  } else {
    const caller = head(tkeys);
    const tgts = (tedges.get(caller) ?? null);
    const csp = (specs.get(caller) ?? null);
    if (al_truthy(xaAirM4bRmvTedgeOkP(tgts, caller, csp, specs))) {
      return xaAirM4bRmvDemoteTedges(tail(tkeys), tedges, specs, chg);
    } else {
      const s1 = ((csp === null) ? specs : mapDel(specs, caller));
      const s2 = xaAirM4bRmvDelTgts(tgts, s1);
      return xaAirM4bRmvDemoteTedges(tail(tkeys), tedges, s2, true);
    }
  }
}

/** Remove every string target in `tgts` present in `specs`. */
// local
function xaAirM4bRmvDelTgts(tgts: unknown, specs: unknown): unknown {
  if ((tgts === null)) {
    return specs;
  } else {
    const t0 = head(tgts);
    return xaAirM4bRmvDelTgts(tail(tgts), ((stringp(t0) && specs.has(t0)) ? mapDel(specs, t0) : specs));
  }
}

/** One pass resolving `fwds` and checking symmetric tailcall agreement across `lcs` and `tedges`. */
// local
function xaAirM4bRmvFixStep(names: unknown, lcs: unknown, specs: unknown, acc: unknown, chg: unknown): unknown {
  if ((names === null)) {
    return cons(acc, chg);
  } else {
    const nm = head(names);
    const old = (specs.get(nm) ?? null);
    const lc = (lcs.get(nm) ?? null);
    const cur = (((old === null) || al_eq(old, sym("pending"))) ? nth(3n, lc) : old);
    const nxt = ((old === null) ? null : xaAirM4bRmvFwdsOk(nth(1n, lc), nm, cur, specs));
    return xaAirM4bRmvFixStep(tail(names), lcs, specs, ((nxt === null) ? acc : mapPut(acc, nm, nxt)), (al_truthy(chg) ? chg : al_bool((!(al_equal(nxt, old))))));
  }
}

/** Drop any unresolved `'pending` entries from `specs`. */
// local
function xaAirM4bRmvDropPending(names: unknown, specs: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const sp = (specs.get(head(names)) ?? null);
    return xaAirM4bRmvDropPending(tail(names), specs, ((pairp(sp) && al_eq(head(sp), sym("mv"))) ? mapPut(acc, head(names), sp) : acc));
  }
}

/** Resolve forwarding `fwds` to fixpoint before dropping unresolved `'pending` entries. */
// local
function xaAirM4bRmvResolveLoop(names: unknown, lcs: unknown, specs: unknown, fuel: unknown): unknown {
  if ((fuel <= 0n)) {
    return xaAirM4bRmvDropPending(mapKeys(specs), specs, new Map());
  } else {
    const r = xaAirM4bRmvFixStep(names, lcs, specs, new Map(), null);
    if ((!al_truthy(tail(r)))) {
      return xaAirM4bRmvDropPending(mapKeys(head(r)), head(r), new Map());
    } else {
      return xaAirM4bRmvResolveLoop(names, lcs, head(r), al_wrap((fuel - 1n)));
    }
  }
}

/** Repeatedly demote any candidate in `specs` incident to an inconsistent tailcall edge until fixpoint. */
// local
function xaAirM4bRmvDemoteLoop(tkeys: unknown, tedges: unknown, specs: unknown, fuel: unknown): unknown {
  if ((fuel <= 0n)) {
    return specs;
  } else {
    const r = xaAirM4bRmvDemoteTedges(tkeys, tedges, specs, null);
    if ((!al_truthy(tail(r)))) {
      return head(r);
    } else {
      return xaAirM4bRmvDemoteLoop(tkeys, tedges, head(r), al_wrap((fuel - 1n)));
    }
  }
}

/** Iterate `_rmv` spec resolution first, then symmetric tailcall demotion to fixpoint. */
// local
function xaAirM4bRmvFix(names: unknown, tkeys: unknown, lcs: unknown, tedges: unknown, specs: unknown, fuel: unknown): unknown {
  const sp1 = xaAirM4bRmvResolveLoop(names, lcs, specs, fuel);
  return xaAirM4bRmvDemoteLoop(tkeys, tedges, sp1, fuel);
}

/** Identity map `nm -> nm` for in-place `_rmv` rewrites. */
// local
function xaAirM4bIdMap(names: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xaAirM4bIdMap(tail(names), mapPut(acc, head(names), head(names)));
  }
}

/** Rewrite one surviving `_rmv` worker in place to return raw `f64` lanes for its unboxed slots. */
// local
function xaAirM4bRmvRewriteCallee(fn: unknown, sp: unknown, lc: unknown, names: unknown, dk: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const sm = xaAirIpaByBlk(nth(0n, lc), new Map());
  const fwm = xaAirIpaByBlk(nth(1n, lc), new Map());
  const tys = xaAirIpaSpecRets(sp);
  const nblks = xaAirIpaCloneBlks(blks, 0n, al_len(blks), fn, sp, lc, sm, fwm, names, tys, new Map(), null);
  const eff = ((() => {
    const e = xaAirFnEffects(fn);
    if (numberp(e)) {
      return e;
    } else {
      return 0n;
    }
  })() | xaAirEffBit("trap"));
  const nf0 = xaAirMkFn(
    xaAirFnName(fn),
    xaAirFnParams(fn),
    tys,
    eff,
    xaAirFnCaps(fn),
    nblks,
    null,
    null,
    null,
    xaAirFnAttrs(fn)
  );
  return xaAirM4bF64Clean(xaAirOptRebuildFn(nf0, nblks), dk);
}

/** Rewrite direct `call` sites targeting in-place unboxed `_rmv` workers in one block's instructions. */
// local
function xaAirM4bRmvRwInsts(insts: unknown, i: unknown, n: unknown, specs: unknown, used: unknown, cnt: unknown, chg: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return [xaAirListToVec(reverse(acc)), used, cnt, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const args = xaAirInstArgs(ins);
    const cname = (
      (al_equal(al_str(xaAirInstOp(ins)), "call") &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
        ? al_str(xaAirVOpArg1(head(args)))
        : null
    );
    const sp = ((cname === null) ? null : (specs.get(cname) ?? null));
    if ((sp === null)) {
      return xaAirM4bRmvRwInsts(insts, al_wrap((i + 1n)), n, specs, used, cnt, chg, cons(ins, acc));
    } else {
      const src = xaAirInstSrc(ins);
      const mr = xaAirIpaMvDsts(nth(1n, sp), xaAirInstDsts(ins), src, used, cnt, null, null);
      const attrs0 = xaAirInstAttrs(ins);
      const attrs = (al_truthy(xaAirVHasAttrP(attrs0, "mv-exact")) ? attrs0 : cons(["mv-exact", true], attrs0));
      const ncall = xaAirMkInst(nth(0n, mr), "call", args, null, src, attrs);
      return xaAirM4bRmvRwInsts(insts, al_wrap((i + 1n)), n, specs, nth(2n, mr), nth(3n, mr), true, xaAppendFast(nth(1n, mr), cons(ncall, acc)));
    }
  }
}

/** Rewrite all blocks of one caller for in-place unboxed `_rmv` callees in `specs`. */
// local
function xaAirM4bRmvRwBlks(blocks: unknown, b: unknown, nb: unknown, specs: unknown, used: unknown, cnt: unknown, chg: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return cons(xaAirListToVec(reverse(acc)), chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirM4bRmvRwInsts(iv, 0n, al_len(iv), specs, used, cnt, chg, null);
    return xaAirM4bRmvRwBlks(blocks, al_wrap((b + 1n)), nb, specs, nth(1n, r), nth(2n, r), nth(3n, r), cons(
      xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        nth(0n, r),
        xaAirBlkTerm(blk),
        xaAirBlkAttrs(blk)
      ),
      acc
    ));
  }
}

/** Rewrite one function in place: first its own return sites if in `specs`, then every direct call to `specs`. */
// local
function xaAirM4bRmvRwFn(fn: unknown, specs: unknown, lcs: unknown, names: unknown, dk: unknown): unknown {
  const nm = xaAirFnName(fn);
  const sp = (specs.get(nm) ?? null);
  const f1 = ((sp === null) ? fn : xaAirM4bRmvRewriteCallee(fn, sp, (lcs.get(nm) ?? null), names, dk));
  const blks = xaAirFnBlocks(f1);
  const nb = al_len(blks);
  const r = xaAirM4bRmvRwBlks(blks, 0n, nb, specs, xaAirFnValtbl(f1), 0n, null, null);
  if ((!al_truthy(tail(r)))) {
    return f1;
  } else {
    return xaAirM4bF64Clean(xaAirOptRebuildFn(f1, head(r)), dk);
  }
}

/** Apply in-place `_rmv` rewrites to all functions of `fns`. */
// local
function xaAirM4bRmvRwFns(fns: unknown, specs: unknown, lcs: unknown, names: unknown, dk: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirM4bRmvRwFns(tail(fns), specs, lcs, names, dk, cons(xaAirM4bRmvRwFn(head(fns), specs, lcs, names, dk), acc));
  }
}

/** Strip `"closed-world"` from `attrs` so an excluded `_rmv` worker stays on legacy multi-return. */
// local
function xaAirM4bDropCwAttr(attrs: unknown, acc: unknown): unknown {
  if ((attrs === null)) {
    return reverse(acc);
  } else if ((al_equal(head(attrs), "closed-world") ||
    (symbolp(head(attrs)) && al_equal(symbolToString(head(attrs)), "closed-world")))) {
    return xaAirM4bDropCwAttr(tail(attrs), acc);
  } else {
    return xaAirM4bDropCwAttr(tail(attrs), cons(head(attrs), acc));
  }
}

/** Strip `"closed-world"` from any function in `fns` not in `allow` so cross-chunk callers keep their legacy ABI. */
// local
function xaAirM4bRmvKeepCw(fns: unknown, allow: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    return xaAirM4bRmvKeepCw(tail(fns), allow, cons(
      (
        (al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "closed-world")) && (!allow.has(xaAirFnName(fn))))
          ? xaAirMkFn(
            xaAirFnName(fn),
            xaAirFnParams(fn),
            xaAirFnRets(fn),
            xaAirFnEffects(fn),
            xaAirFnCaps(fn),
            xaAirFnBlocks(fn),
            xaAirFnValtbl(fn),
            xaAirFnValord(fn),
            xaAirFnBlkidx(fn),
            xaAirM4bDropCwAttr(xaAirFnAttrs(fn), null)
          )
          : fn
      ),
      acc
    ));
  }
}

/**
 * Run closed-world in-place `_rmv` `f64` slot unboxing followed by `xa-air-w13b-promote-mod`.
 * When `allow` is non-nil (chunk-0 parallel `-O1`), only workers in `allow` keep `"closed-world"` so non-co-located
 * workers (such as `raw-f64-v2` helpers called from other chunks) keep their legacy ABI.
 */
export function xaAirM4bO1UnboxRmvFnsAllow(fns: unknown, dataKinds: unknown, allow: unknown): unknown {
  const fns0 = ((allow === null) ? fns : xaAirM4bRmvKeepCw(fns, allow, null));
  if ((!al_truthy(xaAirM4bRmvAnyP(fns0)))) {
    if ((allow === null)) {
      return xaAirW13bPromoteMod(fns0, dataKinds);
    } else {
      return fns0;
    }
  } else {
    const cands = xaAirM4bRmvCollectCands(fns0, new Map());
    const fns1 = (
      (al_len(cands) === 0n)
        ? fns0
        : (() => {
          const fm = xaAirLBuildFnMap(fns0, new Map());
          const sc = xaAirW13bScanMod(fns0, fm, [new Map(), new Map(), new Map(), new Map()]);
          const cr = xaAirM4bRmvScanCallers(fns0, cands, new Map(), new Map());
          const an = xaAirM4bRmvAnalyze(mapKeys(cands), cands, nth(0n, sc), nth(3n, sc), head(cr), nth(1n, sc), tail(cr), dataKinds, new Map(), new Map());
          const lcs = head(an);
          const specs = xaAirM4bRmvFix(mapKeys(lcs), mapKeys(nth(2n, sc)), lcs, nth(2n, sc), tail(an), al_wrap((al_len(lcs) + 4n)));
          if ((al_len(specs) === 0n)) {
            return fns0;
          } else {
            return xaAirM4bRmvRwFns(fns0, specs, lcs, xaAirM4bIdMap(mapKeys(specs), new Map()), dataKinds, null);
          }
        })()
    );
    return xaAirW13bPromoteMod(fns1, dataKinds);
  }
}

/** Run closed-world in-place `_rmv` `f64` slot unboxing followed by `xa-air-w13b-promote-mod` (`raw-mv` + `(attr abi ...)`). */
export function xaAirM4bO1UnboxRmvFns(fns: unknown, dataKinds: unknown): unknown {
  return xaAirM4bO1UnboxRmvFnsAllow(fns, dataKinds, null);
}

/**
 * Fast AST screen for `-O1` tiny trap-free leaf helpers (pre-gated by `xa-air-expr-weight-loop` so large functions exit
 * in <= 20 steps with zero full-AST walks): private `def-` (<= 6 args, <= 20 AST nodes) -> 0, exported (<= 4 args,
 * <= 12 AST nodes) -> -1.
 */
// local
function xaAirM4bO1LeafAstLoop(names: unknown, funs: unknown, utbl: unknown, privs: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const name = head(names);
    const privP = xaSbHasP(name, privs);
    const rec = xaSbGetVal(name, funs);
    const body = nth(3n, rec);
    const maxAr = (al_truthy(privP) ? 6n : 4n);
    const maxNd = (al_truthy(privP) ? 20n : 12n);
    const cost = (
      (numberp(nth(1n, rec)) &&
        (nth(1n, rec) <= maxAr) &&
        pairp(body) &&
        (tail(body) === null) &&
        (xaAirExprWeightLoop(body, 0n, al_wrap((maxNd + 1n))) <= maxNd) &&
        (!(al_truthy(xaUqFnHasUparamP(name, utbl)))))
        ? xaO2InlineAstLoop(body, name, funs, 0n, 0n, 0n)
        : null
    );
    return xaAirM4bO1LeafAstLoop(tail(names), funs, utbl, privs, (
      (al_truthy(cost) && (nth(1n, cost) === 0n) && (nth(2n, cost) === 0n) && (head(cost) <= maxNd))
        ? mapPut(acc, name, (al_truthy(privP) ? 0n : -1n))
        : acc
    ));
  }
}

/** Build the `-O1` tiny leaf inline plan without any whole-module call-count scan. */
export function xaAirM4bO1InlinePlan(cmod: unknown): unknown {
  const names = xaCmodXcmfunord(cmod);
  const exports = xaBuildNameSet(xaCmodXcmexports(cmod), null);
  const privs = xaBuildNameSet(xaAirM4bInlinePrivate(names, xaCmodXcmlocals(cmod), exports, null), null);
  if ((names === null)) {
    return new Map();
  } else {
    return xaAirM4bO1LeafAstLoop(names, xaCmodXcmfuns(cmod), xaCmodUtbl(cmod), privs, new Map());
  }
}

/**
 * True when every instruction in `insts` is strictly trap-free (never traps at runtime, so `-O1` backtraces never drop
 * a frame): pure arithmetic/compare on proven params, `h.const`, `h.f64.box`/`unbox`, and compiler struct `l.load`.
 */
// local
function xaAirM4bO1TrapfreeInstsP(insts: unknown, i: unknown, n: unknown, vt: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const ok = ((al_equal(op, "h.const") ||
      al_equal(op, "h.f64.box") ||
      al_equal(op, "h.null?") ||
      al_equal(op, "h.truthy?") ||
      al_equal(op, "h.eq") ||
      al_equal(op, "h.fx.add") ||
      al_equal(op, "h.fx.sub") ||
      al_equal(op, "h.fx.mul") ||
      al_equal(op, "h.fx.and") ||
      al_equal(op, "h.fx.or") ||
      al_equal(op, "h.fx.xor") ||
      al_equal(op, "h.fx.shl") ||
      al_equal(op, "h.fx.shr") ||
      al_equal(op, "h.fx.lt") ||
      al_equal(op, "h.fx.le") ||
      al_equal(op, "h.fx.gt") ||
      al_equal(op, "h.fx.ge") ||
      al_equal(op, "h.fx.eq")) ? true : ((al_equal(op, "h.f64.unbox") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("var"))) ? (() => {
      const v = xaAirVOpArg1(head(args));
      const ve = (vt.get(v) ?? null);
      const dop = ((ve === null) ? "" : nth(5n, ve));
      return (
        al_equal(dop, "h.f64.box")
          ? true
          : (
            al_equal(dop, "call.rt")
              ? true
              : xaAirOptHFactsSatisfyP(((ve === null) ? null : nth(2n, ve)), "f64")
          )
      );
    })() : ((al_equal(op, "l.load") &&
      (xaListLen(args) === 3n) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, args)), "__xa_sv")) ? true : ((al_equal(op, "call.rt") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym"))) ? (() => {
      const rtn = al_str(xaAirVOpArg1(head(args)));
      return (
        al_equal(rtn, "rt_b_f64_add") ||
        (
          al_equal(rtn, "rt_b_f64_sub") ||
          (
            al_equal(rtn, "rt_b_f64_mul") ||
            (
              al_equal(rtn, "rt_b_f64_div") ||
              (
                al_equal(rtn, "rt_b_f64_sqrt") ||
                (
                  al_equal(rtn, "rt_b_f64_floor") ||
                  (
                    al_equal(rtn, "rt_b_f64_ceil") ||
                    (
                      al_equal(rtn, "rt_b_f64_trunc") ||
                      (
                        al_equal(rtn, "rt_b_f64_lt") ||
                        (
                          al_equal(rtn, "rt_b_f64_gt") ||
                          (al_equal(rtn, "rt_b_f64_eq") || (al_equal(rtn, "rt_b_null") || al_equal(rtn, "rt_b_eq")))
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
    })() : null))));
    if (al_truthy(ok)) {
      return xaAirM4bO1TrapfreeInstsP(insts, al_wrap((i + 1n)), n, vt);
    } else {
      return null;
    }
  }
}

/** True when all blocks of `fn` use only strictly trap-free ops and non-trapping terminators. */
// local
function xaAirM4bO1LeafBlksP(blocks: unknown, b: unknown, nb: unknown, vt: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    if (((al_equal(top, "ret") ||
        al_equal(top, "jump") ||
        al_equal(top, "br") ||
        al_equal(top, "switch")) &&
      al_truthy(xaAirM4bO1TrapfreeInstsP(iv, 0n, al_len(iv), vt)))) {
      return xaAirM4bO1LeafBlksP(blocks, al_wrap((b + 1n)), nb, vt);
    } else {
      return null;
    }
  }
}

/** True when every parameter of a trap-free `-O1` leaf has a statically proven scalar/struct type (never trapping on entry). */
// local
function xaAirM4bO1TrapfreeParamsP(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((!pairp(head(ps)))) {
    return null;
  } else if (al_truthy((() => {
    const nm = xaAirVParamName(head(ps));
    const ty = al_str(xaAirVParamType(head(ps)));
    const fs = xaAirVParamFacts(head(ps));
    return (
      al_equal(ty, "f64")
        ? true
        : (
          al_equal(ty, "i64")
            ? true
            : (
              al_equal(ty, "b1")
                ? true
                : al_or(
                  xaAirVHasFactP(fs, "fix"),
                  () => al_or(
                    xaAirOptHFactsSatisfyP(fs, "f64"),
                    () => (
                      al_equal(nm, "__xa_sv")
                        ? al_or(
                          xaAirOptHFactsSatisfyP(fs, "vec"),
                          () => al_or(
                            xaAirOptHFactsSatisfyP(fs, "raw-f64-struct"),
                            () => xaAirOptHFactsSatisfyP(fs, "raw-i64-struct")
                          )
                        )
                        : null
                    )
                  )
                )
            )
        )
    );
  })())) {
    return xaAirM4bO1TrapfreeParamsP(tail(ps));
  } else {
    return null;
  }
}

/**
 * Filter normalized AIR-H inline candidates `cands` into `(all . micro)` for `-O1`: strictly trap-free single-return
 * leaves (`nb <= 2`, private `ni <= 10`, exported `ni <= 6`; `micro` holds size-neutral `ni <= 6` leaves).
 */
export function xaAirM4bO1LeafCands(names: unknown, cands: unknown, plan: unknown, all: unknown, micro: unknown): unknown {
  if ((names === null)) {
    return cons(all, micro);
  } else {
    const nm = head(names);
    const fn = (cands.get(nm) ?? null);
    const pv = (plan.get(nm) ?? null);
    const privP = (numberp(pv) && al_bool((pv >= 0n)));
    const bs = xaAirFnBlocks(fn);
    const nb = al_len(bs);
    const ni = xaAirOptHInlineCountInstsBlks(bs, 0n, nb, 0n);
    const nrets = xaListLen(xaAirFnRets(fn));
    const ok = (
      (nrets === 1n)
        ? (
          (nb <= 2n)
            ? (
              (ni <= (al_truthy(privP) ? 10n : 6n))
                ? (
                  al_truthy(xaAirM4bO1TrapfreeParamsP(xaAirFnParams(fn)))
                    ? xaAirM4bO1LeafBlksP(bs, 0n, nb, xaAirFnValtbl(fn))
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    const micP = (al_truthy(ok) ? al_bool((ni <= 6n)) : null);
    return xaAirM4bO1LeafCands(tail(names), cands, plan, (al_truthy(ok) ? mapPut(all, nm, fn) : all), (al_truthy(micP) ? mapPut(micro, nm, fn) : micro));
  }
}

/** Build a name -> t set from list `names`. */
export function xaAirM4bNameSet(names: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xaAirM4bNameSet(tail(names), mapPut(acc, head(names), true));
  }
}

/** Run `xa-air-m4b-f64-clean` with `kinds` on every function in `fns` whose identity changed during inlining. */
export function xaAirM4bF64CleanChanged(orig: unknown, cur: unknown, kinds: unknown, acc: unknown): unknown {
  if ((cur === null)) {
    return reverse(acc);
  } else {
    const o = head(orig);
    const c = head(cur);
    return xaAirM4bF64CleanChanged(tail(orig), tail(cur), kinds, cons((al_eq(o, c) ? c : xaAirM4bF64Clean(c, kinds)), acc));
  }
}

/**
 * Keep only scanned `defs` in `plan` that are single-return, cap-free, and already pass `xa-air-m4b-o1-trapfree-params-p`
 * so untyped defs are never lowered unnecessarily on the parent thread.
 */
export function xaAirM4bFilterDefs(defs: unknown, plan: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return reverse(acc);
  } else {
    const d = head(defs);
    return xaAirM4bFilterDefs(tail(defs), plan, (
      (plan.has(nth(0n, d)) &&
        al_equal(nth(2n, d), 1n) &&
        al_truthy((() => {
          const c = nth(3n, d);
          return (al_bool((c === null)) || al_equal(c, 0n));
        })()) &&
        al_truthy(xaAirM4bO1TrapfreeParamsP(nth(1n, d))))
        ? cons(d, acc)
        : acc
    ));
  }
}

/** Collect `_rmv` / `_rmv6` worker names present in `defs` into map `acc`. */
// local
function xaAirM4bRmvDefWorkers(defs: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else {
    const nm = nth(0n, head(defs));
    return xaAirM4bRmvDefWorkers(tail(defs), (
      (al_truthy(xaAirW13bEndsWithP(nm, "_rmv")) || al_truthy(xaAirW13bEndsWithP(nm, "_rmv6")))
        ? mapPut(acc, nm, true)
        : acc
    ));
  }
}

/** Map every `_rmv` worker and its dual-entry owner name (and lowercased spelling) to its worker name in `acc`. */
// local
function xaAirM4bRmvOwnerMap(keys: unknown, sigs: unknown, rmvW: unknown, acc: unknown): unknown {
  if ((keys === null)) {
    return acc;
  } else {
    const k = head(keys);
    const w = xaAirLDualTarget(xaSbGetVal(k, sigs));
    if ((stringp(w) && rmvW.has(w))) {
      return xaAirM4bRmvOwnerMap(tail(keys), sigs, rmvW, mapPut(mapPut(mapPut(mapPut(acc, k, w), stringDowncase(k), w), w, w), stringDowncase(w), w));
    } else {
      return xaAirM4bRmvOwnerMap(tail(keys), sigs, rmvW, acc);
    }
  }
}

/** Collect every worker name in `omap` referenced by any symbol in S-expression worklist `stk`. */
// local
function xaAirM4bSexpHitOmap(stk: unknown, omap: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      const s = al_str(x);
      const w0 = (omap.get(s) ?? null);
      const w = ((w0 === null) ? (omap.get(stringDowncase(s)) ?? null) : w0);
      return xaAirM4bSexpHitOmap(rem, omap, ((w === null) ? acc : mapPut(acc, w, true)));
    } else if (pairp(x)) {
      return xaAirM4bSexpHitOmap(cons(head(x), cons(tail(x), rem)), omap, acc);
    } else {
      return xaAirM4bSexpHitOmap(rem, omap, acc);
    }
  }
}

/** True when S-expression worklist `stk` contains any symbol present in `omap`. */
// local
function xaAirM4bSexpAnyOmapP(stk: unknown, omap: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      const s = al_str(x);
      if ((omap.has(s) || omap.has(stringDowncase(s)))) {
        return true;
      } else {
        return xaAirM4bSexpAnyOmapP(rem, omap);
      }
    } else if (pairp(x)) {
      return xaAirM4bSexpAnyOmapP(cons(head(x), cons(tail(x), rem)), omap);
    } else {
      return xaAirM4bSexpAnyOmapP(rem, omap);
    }
  }
}

/** Partition `defs` into `(rmv-defs . rest-defs)`: any def naming or mentioning an `_rmv` worker/owner joins `rmv-defs`. */
// local
function xaAirM4bSplitRmvDefs(defs: unknown, omap: unknown, rAcc: unknown, oAcc: unknown): unknown {
  if ((defs === null)) {
    return cons(reverse(rAcc), reverse(oAcc));
  } else {
    const d = head(defs);
    const nm = nth(0n, d);
    const hit = (
      omap.has(nm)
        ? true
        : (omap.has(stringDowncase(nm)) ? true : xaAirM4bSexpAnyOmapP([nth(4n, d)], omap))
    );
    return xaAirM4bSplitRmvDefs(tail(defs), omap, (al_truthy(hit) ? cons(d, rAcc) : rAcc), (al_truthy(hit) ? oAcc : cons(d, oAcc)));
  }
}

/** Collect any `_rmv` worker names mentioned by `top-defs` into `acc` (excluded from chunk-0 `_rmv` promotion). */
// local
function xaAirM4bTopRmvExcl(topDefs: unknown, omap: unknown, acc: unknown): unknown {
  if ((topDefs === null)) {
    return acc;
  } else {
    return xaAirM4bTopRmvExcl(tail(topDefs), omap, xaAirM4bSexpHitOmap([nth(4n, head(topDefs))], omap, acc));
  }
}

/** Collect `_rmv` / `_rmv6` worker names present in `omap` and not excluded by `rmv-excl` (safe to promote in chunk 0). */
// local
function xaAirM4bRmvAllowSet(keys: unknown, omap: unknown, rmvExcl: unknown, acc: unknown): unknown {
  if ((keys === null)) {
    return acc;
  } else {
    const w = (omap.get(head(keys)) ?? null);
    return xaAirM4bRmvAllowSet(tail(keys), omap, rmvExcl, ((stringp(w) && (!rmvExcl.has(w))) ? mapPut(acc, w, true) : acc));
  }
}

/**
 * Prepare `-O1` parallel fused-chunk metadata on the parent: lower only tiny trap-free leaf defs (with `base-did = 0`)
 * and co-locate any `_rmv` workers with all of their referencing defs in chunk 0.
 * Returns `(list u-chunks has-rmv-chunk o1-leaves o1-micro leaf-data rmv-allow)`.
 */
export function xaAirM4bO1ParPrep(cmod0: unknown, fnSigs: unknown, defs: unknown, topDefs: unknown, topFn: unknown, pureClo: unknown, nchunks: unknown): unknown {
  const plan0 = xaAirM4bO1InlinePlan(cmod0);
  const plan = ((al_len(plan0) === 0n) ? plan0 : xaAirM4bInlinePlanDuals(mapKeys(plan0), fnSigs, plan0));
  const ldefs = ((al_len(plan) === 0n) ? null : xaAirM4bFilterDefs(defs, plan, null));
  const lres = (
    (ldefs === null)
      ? [new Map(), new Map(), null]
      : (() => {
        const lr = xaAirLLowerDefsLoop(
          ldefs,
          xaAirLStSetOpts(xaAirLMkSt(fnSigs, new Map(), null, 0n), pureClo, null, null, topFn),
          null
        );
        if (al_truthy(xaAirErrP(lr))) {
          return [new Map(), new Map(), null];
        } else {
          const lfns = head(tail(lr));
          const ldata = tail(tail(lr));
          const ldk = xaAirOptHInlineBuildDataKinds(ldata, new Map());
          const c0 = xaAirM4bInlineAirCandidates(lfns, plan, fnSigs, ldk, xaAirLBuildFnMap(lfns, new Map()), new Map());
          const cp = (
            (al_len(c0) === 0n)
              ? cons(new Map(), new Map())
              : xaAirM4bO1LeafCands(mapKeys(c0), c0, plan, new Map(), new Map())
          );
          return [head(cp), tail(cp), ((al_len(head(cp)) === 0n) ? null : ldata)];
        }
      })()
  );
  const rmvW = xaAirM4bRmvDefWorkers(defs, new Map());
  const omap = (
    (al_len(rmvW) === 0n)
      ? new Map()
      : xaAirM4bRmvOwnerMap(mapKeys(fnSigs), fnSigs, rmvW, new Map())
  );
  const rmvExcl = ((al_len(omap) === 0n) ? new Map() : xaAirM4bTopRmvExcl(topDefs, omap, new Map()));
  const rmvAllow = (
    (al_len(omap) === 0n)
      ? new Map()
      : xaAirM4bRmvAllowSet(mapKeys(omap), omap, rmvExcl, new Map())
  );
  const sp = ((al_len(rmvAllow) === 0n) ? null : xaAirM4bSplitRmvDefs(defs, omap, null, null));
  const useRc = (
    al_bool((!(sp === null))) &&
    (al_bool((!(head(sp) === null))) && al_bool((xaListLen(head(sp)) <= 128n)))
  );
  const chunks = (
    al_truthy(useRc)
      ? (() => {
        const rc = (
          (tail(sp) === null)
            ? null
            : xaAirLptPartition(xaAirWeightDefsLoop(tail(sp), null), ((nchunks > 1n) ? al_wrap((nchunks - 1n)) : 1n))
        );
        return cons(head(sp), rc);
      })()
      : xaAirLptPartition(xaAirWeightDefsLoop(defs, null), nchunks)
  );
  return [chunks, useRc, nth(0n, lres), nth(1n, lres), nth(2n, lres), rmvAllow];
}

/** Run per-chunk `-O1` bounded trap-free tiny leaf inlining and (on chunk 0) closed-world `_rmv` unboxing in parallel. */
export function xaAirM4bO1ChunkOpt(hfuncs: unknown, o1Ctx: unknown, dataKinds: unknown): unknown {
  const leaves = nth(0n, o1Ctx);
  const micro = nth(1n, o1Ctx);
  const rmvP = nth(3n, o1Ctx);
  const rmvAllow = nth(4n, o1Ctx);
  const h1 = (
    (al_len(leaves) === 0n)
      ? hfuncs
      : (() => {
        const room = al_wrap(al_div(al_wrap((15n * al_wrap((xaAirM4bFnsInsts(hfuncs, 0n) + 200n)))), 1000n));
        const p1 = xaAirM4bThinPass(
          hfuncs,
          leaves,
          xaAirM4bNameSet(mapKeys(leaves), new Map()),
          true,
          room,
          null,
          null
        );
        const p2 = (
          (al_len(micro) === 0n)
            ? p1
            : xaAirM4bThinPass(
              nth(0n, p1),
              micro,
              xaAirM4bNameSet(mapKeys(micro), new Map()),
              null,
              nth(1n, p1),
              nth(2n, p1),
              null
            )
        );
        if (al_truthy(nth(2n, p2))) {
          return xaAirM4bF64CleanChanged(hfuncs, nth(0n, p2), dataKinds, null);
        } else {
          return hfuncs;
        }
      })()
  );
  if (al_truthy(rmvP)) {
    return xaAirM4bO1UnboxRmvFnsAllow(h1, dataKinds, rmvAllow);
  } else {
    return h1;
  }
}

/** True when `lbl` is an unseen `"rt_clo_*"` candidate string (zero `bclo-tbl` lookup inside parallel workers). */
// local
function xaAirM4bRawBcloP(lbl: unknown, seen: unknown): unknown {
  return (
    (al_len(lbl) >= 7n)
      ? (
        (al_at(lbl, 0n) === 114n)
          ? (
            al_truthy(stringEqAt(lbl, 0n, "rt_clo_"))
              ? al_bool((!(al_truthy(xaSbHasP(lbl, seen)))))
              : null
          )
          : null
      )
      : null
  );
}

/** Iteratively collect unseen `"rt_clo_*"` candidate strings from S-expression worklist `xs`/`stk` without `bclo-tbl`. */
// local
function xaAirM4bScanListRawBclos(xs: unknown, stk: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    if ((stk === null)) {
      return cons(seen, acc);
    } else {
      return xaAirM4bScanListRawBclos(head(stk), tail(stk), seen, acc);
    }
  } else if (pairp(xs)) {
    const hd = head(xs);
    const tl = tail(xs);
    if (pairp(hd)) {
      const h1 = head(hd);
      const h2 = tail(hd);
      if ((pairp(h2) && (tail(h2) === null) && symbolp(h1) && al_truthy(xaAirRtAirTagSymP(h1)))) {
        const v = head(h2);
        if (stringp(v)) {
          if (al_truthy(xaAirM4bRawBcloP(v, seen))) {
            return xaAirM4bScanListRawBclos(tl, stk, xaSbPut(v, true, seen), cons(v, acc));
          } else {
            return xaAirM4bScanListRawBclos(tl, stk, seen, acc);
          }
        } else if ((numberp(v) || (v === null) || f64p(v))) {
          return xaAirM4bScanListRawBclos(tl, stk, seen, acc);
        } else {
          return xaAirM4bScanListRawBclos(h2, ((tl === null) ? stk : cons(tl, stk)), seen, acc);
        }
      } else {
        return xaAirM4bScanListRawBclos(hd, ((tl === null) ? stk : cons(tl, stk)), seen, acc);
      }
    } else if (stringp(hd)) {
      if (al_truthy(xaAirM4bRawBcloP(hd, seen))) {
        return xaAirM4bScanListRawBclos(tl, stk, xaSbPut(hd, true, seen), cons(hd, acc));
      } else {
        return xaAirM4bScanListRawBclos(tl, stk, seen, acc);
      }
    } else if (symbolp(hd)) {
      if (al_truthy(xaAirRtAirTagSymP(hd))) {
        return xaAirM4bScanListRawBclos(tl, stk, seen, acc);
      } else {
        const s = symbolToString(hd);
        if (al_truthy(xaAirM4bRawBcloP(s, seen))) {
          return xaAirM4bScanListRawBclos(tl, stk, xaSbPut(s, true, seen), cons(s, acc));
        } else {
          return xaAirM4bScanListRawBclos(tl, stk, seen, acc);
        }
      }
    } else if (vecp(hd)) {
      return xaAirM4bScanListRawBclos(xaAirRtPushVecElems(hd, 0n, al_len(hd), null), ((tl === null) ? stk : cons(tl, stk)), seen, acc);
    } else {
      return xaAirM4bScanListRawBclos(tl, stk, seen, acc);
    }
  } else if ((stringp(xs) || symbolp(xs) || vecp(xs))) {
    return xaAirM4bScanListRawBclos([xs], stk, seen, acc);
  } else {
    return xaAirM4bScanListRawBclos(null, stk, seen, acc);
  }
}

/** Collect unseen `"rt_clo_*"` candidates from block instructions `insts[i..n)` (including `h.clo.new` callees). */
// local
function xaAirM4bCollectInstsRawBclos(insts: unknown, i: unknown, n: unknown, seen: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return cons(seen, acc);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const args = xaAirInstArgs(ins);
    const res1 = (
      ((al_len(op) === 9n) && al_equal(op, "h.clo.new"))
        ? (() => {
          const lbl = xaAirRtResolveCloLbl(xaAirVCalleeName(args));
          if ((stringp(lbl) && al_truthy(xaAirM4bRawBcloP(lbl, seen)))) {
            return xaAirM4bScanListRawBclos(args, null, xaSbPut(lbl, true, seen), cons(lbl, acc));
          } else {
            return xaAirM4bScanListRawBclos(args, null, seen, acc);
          }
        })()
        : xaAirM4bScanListRawBclos(args, null, seen, acc)
    );
    return xaAirM4bCollectInstsRawBclos(insts, al_wrap((i + 1n)), n, head(res1), tail(res1));
  }
}

/** Collect unseen `"rt_clo_*"` candidates across all blocks and terminators `blks[b..nb)` without `bclo-tbl`. */
// local
function xaAirM4bCollectBlksRawBclos(blks: unknown, b: unknown, nb: unknown, seen: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return cons(seen, acc);
  } else {
    const blk = xaAirVBlkAt(blks, b);
    const insts = xaAirBlkInsts(blk);
    const r0 = xaAirM4bCollectInstsRawBclos(insts, 0n, xaAirVNinsts(insts), seen, acc);
    const tm = xaAirBlkTerm(blk);
    const r1 = ((tm === null) ? r0 : xaAirM4bScanListRawBclos(xaAirTermArgs(tm), null, head(r0), tail(r0)));
    return xaAirM4bCollectBlksRawBclos(blks, al_wrap((b + 1n)), nb, head(r1), tail(r1));
  }
}

/** Dispatch S-expression bclo scanning to raw `"rt_clo_*"` collection when `tbl` is `'raw`, else `xa-air-rt-scan-sexp-bclos`. */
export function xaAirM4bScanSexpBclos(stk: unknown, tbl: unknown, seen: unknown, acc: unknown): unknown {
  if (al_eq(tbl, sym("raw"))) {
    return xaAirM4bScanListRawBclos(stk, null, seen, acc);
  } else {
    return xaAirRtScanSexpBclos(stk, tbl, seen, acc);
  }
}

/** Dispatch AIR block bclo scanning to raw `"rt_clo_*"` collection when `tbl` is `'raw`, else `xa-air-rt-collect-blks-bclos`. */
export function xaAirM4bCollectBlksBclos(blks: unknown, nb: unknown, tbl: unknown, seen: unknown, acc: unknown): unknown {
  if (al_eq(tbl, sym("raw"))) {
    return xaAirM4bCollectBlksRawBclos(blks, 0n, nb, seen, acc);
  } else {
    return xaAirRtCollectBlksBclos(blks, 0n, nb, tbl, seen, acc);
  }
}

/** Filter worker raw `"rt_clo_*"` candidate list `xs` against parent `bclo-tbl` while preserving order. */
export function xaAirM4bFilterBclos(xs: unknown, tbl: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const x = head(xs);
    return xaAirM4bFilterBclos(tail(xs), tbl, (al_truthy(xaSbHasP(x, tbl)) ? cons(x, acc) : acc));
  }
}

/** Strip trailing `"__pwf"` suffix from a PTW twin function name to match its base function's closed-world key. */
export function xaAirM4bBaseNm(nm: unknown): unknown {
  const n = al_len(nm);
  if (((n > 5n) && al_truthy(stringEqAt(nm, al_wrap((n - 5n)), "__pwf")))) {
    return al_sub(nm, 0n, al_wrap((n - 5n)));
  } else {
    return nm;
  }
}

/** True when `fn` is an eligible non-entry, non-FFI `mod-local` candidate for closed-world KD/`hrel` seeding. */
export function xaAirM4bModLocalOkP(fn: unknown): unknown {
  const a = xaAirFnAttrs(fn);
  return (
    al_truthy(xaAirVHasAttrP(a, "mod-local"))
      ? (
        al_bool((!(al_truthy(xaAirVHasAttrP(a, "entry"))))) &&
        al_bool((!(al_truthy(xaAirVHasAttrP(a, "ffi-export")))))
      )
      : null
  );
}

/** Capture minimal `(nm fn-params b0-params)` metadata for post-wave `hrel` hit validation when `fn` is eligible. */
// local
function xaAirM4bHrelMetaPush(fn: unknown, kdCtx: unknown, meta: unknown): unknown {
  const nm = al_str(xaAirFnName(fn));
  const bnm = xaAirM4bBaseNm(nm);
  const blks = xaAirFnBlocks(fn);
  const nb = (vecp(blks) ? al_len(blks) : 0n);
  if (((nb > 0n) &&
    al_truthy(xaAirOptLoopEnabledP(fn)) &&
    ((kdCtx === null) || ((!head(kdCtx).has(nm)) && (!head(kdCtx).has(bnm)))) &&
    (al_truthy(xaAirM4bModLocalOkP(fn)) || (!(al_equal(nm, bnm)))))) {
    return cons([nm, xaAirFnParams(fn), xaAirBlkParams(al_vec_ref(blks, 0n))], meta);
  } else {
    return meta;
  }
}

/** Collect block-index successor list from terminator operands `args` (`blk-ref` and `sw-arm` targets). */
// local
function xaAirM4bTermSuccs(args: unknown, blkidx: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else {
    const a = head(args);
    const tg = xaAirVOpTag(a);
    const bref = (al_eq(tg, sym("blk-ref")) ? a : (al_eq(tg, sym("sw-arm")) ? nth(2n, a) : null));
    const tid = (
      (pairp(bref) && al_eq(head(bref), sym("blk-ref")))
        ? (blkidx.get(xaAirVOpArg1(bref)) ?? null)
        : null
    );
    return xaAirM4bTermSuccs(tail(args), blkidx, (numberp(tid) ? cons(tid, acc) : acc));
  }
}

/** True when any instruction in `insts[i..n)` is `h.case` or references a block (`blk-ref`) via an abnormal edge. */
// local
function xaAirM4bInstsAbnP(insts: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    if ((al_equal(op, "h.case") || al_equal(op, "h.catch.enter"))) {
      return true;
    } else {
      return xaAirM4bInstsAbnP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** Iterative 3-color DFS over `!i64-vec` `color` (0=white, 1=gray, 2=black) detecting any cycle reachable from block 0. */
// local
/** @unique color: !i64-vec */
function xaAirM4bDfsCycle(stk: unknown, color: bigint[], blocks: readonly unknown[], blkidx: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const top = head(stk);
    const u = head(top);
    const ss = tail(top);
    if ((ss === null)) {
      return xaAirM4bDfsCycle(tail(stk), i64VecSet(color, u, 2n), blocks, blkidx);
    } else {
      const v = head(ss);
      const rem = tail(ss);
      const cv = al_vec_ref(color, v);
      if ((cv === 1n)) {
        return true;
      } else if ((cv === 2n)) {
        return xaAirM4bDfsCycle(cons(cons(u, rem), tail(stk)), color, blocks, blkidx);
      } else {
        const vblk = al_vec_ref(blocks, v);
        const viv = xaAirBlkInsts(vblk);
        if (al_truthy(xaAirM4bInstsAbnP(viv, 0n, al_len(viv)))) {
          return true;
        } else {
          const vtm = xaAirBlkTerm(vblk);
          const vss = ((vtm === null) ? null : xaAirM4bTermSuccs(xaAirTermArgs(vtm), blkidx, null));
          return xaAirM4bDfsCycle(cons(cons(v, vss), cons(cons(u, rem), tail(stk))), i64VecSet(color, v, 1n), blocks, blkidx);
        }
      }
    }
  }
}

/**
 * True when `blocks` contains any reachable cycle or abnormal block-target op (`h.case`/`h.catch.enter`) from block 0.
 * Uses `xa-air-opt-licm-has-retreat-p` first so forward-ordered DAGs return `nil` with zero `!i64-vec` allocations.
 */
export function xaAirM4bBlksHasCycleP(blocks: readonly unknown[], blkidx: unknown): unknown {
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  if (((nb <= 0n) ||
    (blkidx === null) ||
    (!(al_truthy(xaAirOptLicmHasRetreatP(blocks, 0n, nb, blkidx)))))) {
    return null;
  } else {
    const b0 = al_vec_ref(blocks, 0n);
    const iv0 = xaAirBlkInsts(b0);
    if (al_truthy(xaAirM4bInstsAbnP(iv0, 0n, al_len(iv0)))) {
      return true;
    } else {
      const tm0 = xaAirBlkTerm(b0);
      const s0 = ((tm0 === null) ? null : xaAirM4bTermSuccs(xaAirTermArgs(tm0), blkidx, null));
      return xaAirM4bDfsCycle([cons(0n, s0)], i64VecSet(new Array(al_idx(nb)).fill(0n), 0n, 1n), blocks, blkidx);
    }
  }
}

/** Scan instructions `insts[i..n)` setting feature bits: 4=l.sar, 8=l.ult, 16=l.loadx, 32=f64, 64=l.sdiv/udiv, 128=l.load, 256=or/xor/trunc. */
// local
function xaAirM4bLOpMaskInsts(insts: readonly unknown[], i: bigint, n: bigint, m: bigint): bigint {
  if (((i >= n) || ((m & 508n) === 508n))) {
    return m;
  } else {
    const op = al_str(xaAirInstOp(al_vec_ref(insts, i)));
    const bit = (al_equal(op, "l.sar") ? 4n : (al_equal(op, "l.ult") ? 8n : (al_equal(op, "l.loadx") ? 16n : (al_equal(op, "l.load") ? 128n : ((al_equal(op, "l.or") || al_equal(op, "l.xor") || al_equal(op, "l.trunc")) ? 256n : ((al_equal(op, "l.sdiv") || al_equal(op, "l.udiv")) ? 64n : ((al_equal(op, "l.fcmp") ||
      al_equal(op, "l.fmin") ||
      al_equal(op, "l.fmax") ||
      al_equal(op, "l.fsub") ||
      al_equal(op, "l.fneg") ||
      al_equal(op, "l.fabs") ||
      al_equal(op, "l.fadd") ||
      al_equal(op, "l.fmul") ||
      al_equal(op, "l.fdiv") ||
      al_equal(op, "l.fsqrt") ||
      al_equal(op, "l.ffloor") ||
      al_equal(op, "l.fceil") ||
      al_equal(op, "l.ftrunc") ||
      al_equal(op, "h.f64.box") ||
      al_equal(op, "h.f64.unbox")) ? 32n : 0n)))))));
    return xaAirM4bLOpMaskInsts(insts, al_wrap((i + 1n)), n, (m | bit));
  }
}

/** Single-pass O(insts) feature bitmask across `blocks[b..nb)` (bit 1=cold/pwf-cold, 2=loop-header, 4..256=opcodes). */
// local
function xaAirM4bLScanMaskLoop(blocks: readonly unknown[], b: bigint, nb: bigint, m: bigint): bigint {
  if (((b >= nb) || (m === 511n))) {
    return m;
  } else {
    const blk = al_vec_ref(blocks, b);
    const ba = xaAirBlkAttrs(blk);
    const m1 = (
      (al_truthy(xaAirVHasAttrP(ba, "cold")) || al_truthy(xaAirVHasAttrP(ba, "pwf-cold")))
        ? (m | 1n)
        : m
    );
    const m2 = (al_truthy(xaAirVHasAttrP(ba, "loop-header")) ? (m1 | 2n) : m1);
    const iv = xaAirBlkInsts(blk);
    return xaAirM4bLScanMaskLoop(blocks, al_wrap((b + 1n)), nb, xaAirM4bLOpMaskInsts(iv, 0n, al_len(iv), m2));
  }
}

/** Prescanned bit-identical M4b twin of `xa-air-opt-l-fn-pre`: skips provably no-op loop/f64/bswap/str-bypass/O2 passes. */
export function xaAirM4bOptLFnPre(fn0: unknown): unknown {
  const f00 = xaAirOptLFnCore(xaAirWproofPeerDrop(fn0));
  const b00 = xaAirFnBlocks(f00);
  const nb0 = (vecp(b00) ? al_len(b00) : 0n);
  const loopP = xaAirOptLoopEnabledP(f00);
  const pm = ((nb0 >= (al_truthy(loopP) ? 12n : 32n)) ? xaAirM4bLScanMaskLoop(b00, 0n, nb0, 0n) : 511n);
  if ((!al_truthy(loopP))) {
    const fa1 = (((pm & 260n) === 0n) ? f00 : xaAirOptLBswapFn(f00));
    const fa2 = xaAirOptLUnswitchFn(fa1);
    const f0a = ((al_eq(fa2, f00) && ((pm & 32n) === 0n)) ? fa2 : xaAirOptLFminmaxFn(fa2));
    const cyc = xaAirM4bBlksHasCycleP(xaAirFnBlocks(f0a), xaAirFnBlkidx(f0a));
    const f1 = (al_truthy(cyc) ? xaAirOptLicmFn(xaAirOptLicmVsumFn(f0a)) : f0a);
    const caps1 = xaAirFnCaps(f1);
    const f2 = (
      ((!(al_eq(f1, f0a))) &&
        numberp(caps1) &&
        (!((caps1 & 512n) === 0n)) &&
        (!(al_len(xaAirFnBlocks(f1)) === al_len(xaAirFnBlocks(f0a)))))
        ? xaAirOptLFnCore(f1)
        : f1
    );
    const f2a = (al_truthy(cyc) ? xaAirOptLHoistImm64Fn(xaAirOptLUnrollScanFn(f2)) : f2);
    return xaAirOptLCseImm64Fn(f2a);
  } else {
    const fa1 = (((pm & 260n) === 0n) ? f00 : xaAirOptLBswapFn(f00));
    const fa2 = xaAirOptLicmSinkFn(fa1);
    const fa3 = xaAirOptLUnswitchFn(fa2);
    const fa4 = (
      (al_eq(fa3, f00) && (((pm & 8n) === 0n) || ((pm & 128n) === 0n)))
        ? fa3
        : xaAirOptLStrBypassFn(fa3)
    );
    const fa5 = ((al_eq(fa4, f00) && ((pm & 32n) === 0n)) ? fa4 : xaAirOptLFminmaxFn(fa4));
    const f0 = xaAirOptLAlgFoldFn(xaAirOptLIfconvFn(fa5));
    const cyc = xaAirM4bBlksHasCycleP(xaAirFnBlocks(f0), xaAirFnBlkidx(f0));
    const f1 = (al_truthy(cyc) ? xaAirOptLicmFn(xaAirOptLicmVsumFn(f0)) : f0);
    const caps1 = xaAirFnCaps(f1);
    const f2 = (
      ((!(al_eq(f1, f0))) &&
        numberp(caps1) &&
        (!((caps1 & 512n) === 0n)) &&
        (!(al_len(xaAirFnBlocks(f1)) === al_len(xaAirFnBlocks(f0)))))
        ? xaAirOptLFnCore(f1)
        : f1
    );
    if (al_truthy(xaAirVHasAttrP(xaAirFnAttrs(f2), "opt-size"))) {
      return xaAirOptLO2PostPre(xaAirOptLCseImm64Fn((al_truthy(cyc) ? xaAirOptLHoistImm64Fn(xaAirOptLO2Pre(f2)) : xaAirOptLO2Pre(f2))));
    } else if (al_truthy(cyc)) {
      return xaAirOptLO2PostPre(xaAirOptLCseImm64Fn(xaAirOptLHoistImm64Fn(xaAirOptBwFn(xaAirOptLoopFn(xaAirOptLO2Pre(xaAirOptLUnrollScanFn(f2)))))));
    } else {
      const f2p = ((al_eq(f2, f00) && ((pm & 40n) === 0n)) ? f2 : xaAirOptLO2Pre(f2));
      const f2b = ((al_eq(f2p, f00) && ((pm & 8n) === 0n)) ? f2p : xaAirOptBwFn(f2p));
      return xaAirOptLO2PostPre(xaAirOptLCseImm64Fn(f2b));
    }
  }
}

/**
 * Prescanned bit-identical M4b twin of `xa-air-opt-l-fn-post-ro`: skips provably no-op DAG `uiv2` rollback loops
 * (`c-base == 0`), `-O1`-only skips, and idempotent `r1-sar3` / `r1-sink-br` re-runs.
 */
export function xaAirM4bOptLFnPostRo(fn: unknown, roFns: unknown): unknown {
  const nm = al_str(xaAirFnName(fn));
  const bnm = xaAirM4bBaseNm(nm);
  if ((!(al_equal(nm, bnm)))) {
    return xaAirOptLFnPostRo(fn, roFns);
  } else {
    const loopP = xaAirOptLoopEnabledP(fn);
    const blks = xaAirFnBlocks(fn);
    const nb = (vecp(blks) ? al_len(blks) : 0n);
    const probeP = ((nb >= 4n) ? xaAirPwfAnyProbeP(blks, 0n, nb) : null);
    const cyc = (
      (al_truthy(loopP) && (!al_truthy(probeP)))
        ? xaAirM4bBlksHasCycleP(blks, xaAirFnBlkidx(fn))
        : true
    );
    const q0 = (al_truthy(probeP) ? xaAirOptPwfFnRo(fn, roFns) : fn);
    const q1a = ((!al_truthy(loopP)) ? q0 : ((al_truthy(probeP) || al_truthy(cyc)) ? xaAirOptLShlFactorFn(q0) : (() => {
      const fb0 = xaAirOptLShlFactorCore(q0);
      const fb1 = xaAirOptLColdSinkFn(fb0);
      if ((al_eq(fb0, q0) && al_eq(fb1, fb0))) {
        return fb1;
      } else {
        return xaAirOptLShlFactorCore(fb1);
      }
    })()));
    const q1 = (
      ((!al_truthy(loopP)) || al_eq(q1a, q0))
        ? q1a
        : xaAirOptLDemandedMaskFn(xaAirOptLIdxDispFn(xaAirOptLOvfCseFn(q1a)))
    );
    if ((!al_truthy(loopP))) {
      const q5 = xaAirOptBrSelectFn(xaAirOptSbBatchFn(q1));
      if ((xaAirWproofCallsOf(q5) === null)) {
        return q5;
      } else {
        return xaAirWproofLCheck(q5);
      }
    } else {
      const q6 = xaAirOptR1DedupPhiFn(xaAirOptBrSelectFn(xaAirOptSbBatchFn(xaAirOptLvIdTrampFn(q1))));
      const qblks = xaAirFnBlocks(q6);
      const qnb = al_len(qblks);
      const qm = ((qnb >= 16n) ? xaAirM4bLScanMaskLoop(qblks, 0n, qnb, 0n) : 511n);
      const q7 = xaAirOptR1Sar3Fn(q6);
      const s3f1 = al_eq(q7, q6);
      const q8 = (((qm & 2n) === 0n) ? q7 : xaAirOptR1UnboxLhFn(q7));
      const q9 = ((al_eq(q8, q7) && (((qm & 4n) === 0n) || ((qm & 8n) === 0n))) ? q8 : xaAirOptR1UltAddFn(q8));
      const skip10 = (al_truthy(s3f1) ? (al_eq(q8, q7) && al_eq(q9, q8)) : null);
      const q10 = (al_truthy(skip10) ? q9 : xaAirOptR1Sar3Fn(q9));
      const s3f2 = (al_truthy(skip10) ? true : al_eq(q10, q9));
      const q11 = ((al_eq(q10, q6) && ((qm & 8n) === 0n)) ? q10 : xaAirOptR1BceWinFn(q10));
      const q12 = ((al_eq(q11, q6) && ((qm & 4n) === 0n)) ? q11 : xaAirOptR1UntagUseFn(q11));
      const q13 = ((al_truthy(s3f2) && al_eq(q11, q10) && al_eq(q12, q11)) ? q12 : xaAirOptR1Sar3Fn(q12));
      const q14 = xaAirOptR2PostDomFn(q13);
      const q15 = xaAirOptR1SinkBrFn(q14);
      const q16 = ((al_eq(q15, q6) && ((qm & 16n) === 0n)) ? q15 : xaAirOptR1Load2WinFn(q15));
      const q17 = ((al_eq(q15, q14) && al_eq(q16, q15)) ? q16 : xaAirOptR1SinkBrFn(q16));
      const q18 = xaAirOptR1SinkColdFn(q17);
      if ((xaAirWproofCallsOf(q18) === null)) {
        return q18;
      } else {
        return xaAirWproofLCheck(q18);
      }
    }
  }
}

/** Prescanned bit-identical M4b twin of `xa-air-opt-l-fn`. */
export function xaAirM4bOptLFn(fn0: unknown): unknown {
  return xaAirM4bOptLFnPostRo(xaAirM4bOptLFnPre(fn0), null);
}

