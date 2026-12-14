// [Alien pure view (ts) | 171 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * src/xa_be_x64_opts_a.aln -- x86-64 AIR-L Backend Kit: Backend Optimizations Part A (section 8b: liveness rewriter, br-clean, stub/ddb, dead-slot-stores, lcse, loop rotation)
 * Shard of the x86-64 AIR-L backend kit (src/xa_be_x64.aln holds the module overview and shard list);
 * pure Stage-0, xa-be-x64- namespace.
 * Map a known fixed call arity `k` (0..5) to the SysV GPR argument mask plus `r10`, `rsp`, `rbp`, `r12`, `r13`.
 */
export function xaBeX64LvArityUseMask(k: unknown): unknown {
  switch (k) {
    case 0n:
    {
      return 13360n;
    }
    case 1n:
    {
      return 13488n;
    }
    case 2n:
    {
      return 13552n;
    }
    case 3n:
    {
      return 13556n;
    }
    case 4n:
    {
      return 13558n;
    }
    case 5n:
    {
      return 13814n;
    }
    default:
    {
      return 14326n;
    }
  }
}

/** Return the exact conservative GPR use mask read by a direct call to `tgt` (using `call-arity-m` and known RT ABIs). */
export function xaBeX64LvCallUseMask(tgt: unknown, callArityM: unknown): unknown {
  const arity = ((callArityM === null) ? null : (callArityM.get(tgt) ?? null));
  if ((al_equal(tgt, "rt_tail_guard_chk") || al_equal(tgt, "rt_tail_guard"))) {
    return 65535n;
  } else if ((al_equal(tgt, "rt_call_clo") || al_equal(tgt, "rt_call_clo_vec"))) {
    return 13556n;
  } else if ((!(arity === null))) {
    return xaBeX64LvArityUseMask(arity);
  } else if ((stringp(tgt) && (al_len(tgt) >= 4n) && al_truthy(stringEqAt(tgt, 0n, "rt_")))) {
    if ((al_equal(tgt, "rt_prim_oob") ||
      al_equal(tgt, "rt_prim_oob_val") ||
      al_equal(tgt, "rt_div_zero") ||
      al_equal(tgt, "rt_gc_oom") ||
      al_equal(tgt, "rt_sandbox_fuel_err") ||
      al_equal(tgt, "rt_sb_stack_err") ||
      al_equal(tgt, "rt_err_catch_depth"))) {
      return 13360n;
    } else if (al_equal(tgt, "rt_fatal_str")) {
      return 13488n;
    } else if (al_truthy(xaBeX64RtVariadicP(tgt))) {
      return 13552n;
    } else if ((al_equal(tgt, "rt_err_type") ||
      al_equal(tgt, "rt_err_pair") ||
      al_equal(tgt, "rt_err_not_num") ||
      al_equal(tgt, "rt_err_i64_val") ||
      al_equal(tgt, "rt_err_arity") ||
      al_equal(tgt, "rt_err_i64raw_ovf") ||
      al_equal(tgt, "rt_err_not_str") ||
      al_equal(tgt, "rt_err_not_vec") ||
      al_equal(tgt, "rt_err_not_map") ||
      al_equal(tgt, "rt_err_not_slice") ||
      al_equal(tgt, "rt_err_notfn") ||
      al_equal(tgt, "rt_err_expects"))) {
      return 13552n;
    } else {
      const rk = xaBeX64RtFixedArity1(tgt);
      if ((rk >= 0n)) {
        return (xaBeX64LvArityUseMask(rk) & 64511n);
      } else {
        return 14326n;
      }
    }
  } else if ((stringp(tgt) && (al_len(tgt) >= 4n) && al_truthy(stringEqAt(tgt, 0n, "xfn_")))) {
    return 14326n;
  } else {
    return 14327n;
  }
}

/** A lane of -1 was never written. Some cold-call root checks distinguish an absent lane from an explicit zero. */
export function xaBeX64LvGet(liveIn: unknown, bid: unknown): unknown {
  const v = al_vec_ref(liveIn, bid);
  if ((v < 0n)) {
    return null;
  } else {
    return v;
  }
}

/**
 * Compute the 17-bit liveness mask (bits 0..15 = GPRs, bit 16 = RFLAGS) immediately BEFORE `ins` given `live` after.
 * Conservatively over-approximates reads and under-approximates defs for every x86-64 IR opcode 0..176. A call also
 * reads the GC root registers rbx/r14/r15 (49160): a callee saves them into GC-scanned slots, so the nil scrub of a
 * dead arena pointer before `rt_arena_exit` (xa-be-x64-emit-arena-exit) must never be deleted as a dead def.
 */
export function xaBeX64LvStep(ins: unknown, live: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 0n:
    case 51n:
    case 191n:
    case 75n:
    case 186n:
    {
      return live;
    }
    case 5n:
    case 6n:
    {
      const tgt = nth(2n, ins);
      const tbid = (lblToBid.get(tgt) ?? null);
      const tRaw = ((tbid === null) ? null : xaBeX64LvGet(liveInM, tbid));
      const tIn = ((!(tbid === null)) ? ((tRaw === null) ? 0n : tRaw) : (al_equal(tgt, "rt_sb_stack_err") ? 13360n : 65535n));
      return (live | (65536n | tIn));
    }
    case 7n:
    case 8n:
    {
      const tgt = head(tail(ins));
      const tbid = (lblToBid.get(tgt) ?? null);
      if ((!(tbid === null))) {
        const tr = xaBeX64LvGet(liveInM, tbid);
        if ((tr === null)) {
          return 0n;
        } else {
          return tr;
        }
      } else {
        return ((retMask & 49160n) | xaBeX64LvCallUseMask(tgt, callArityM));
      }
    }
    case 21n:
    {
      return retMask;
    }
    case 60n:
    {
      return 65535n;
    }
    case 9n:
    {
      const tgt = head(tail(ins));
      if (al_equal(tgt, "rt_tail_guard_chk")) {
        return 65535n;
      } else {
        return ((live & 61496n) | (49160n | xaBeX64LvCallUseMask(tgt, callArityM)));
      }
    }
    case 59n:
    {
      return ((live & 61496n) | (63486n | al_wrap((1n << (head(tail(ins)) & 63n)))));
    }
    case 1n:
    {
      return ((live & (131071n ^ al_wrap((1n << (head(tail(ins)) & 63n))))) | al_wrap((1n << (nth(2n, ins) & 63n))));
    }
    case 2n:
    case 14n:
    case 38n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    {
      return ((live & (131071n ^ al_wrap((1n << (head(tail(ins)) & 63n))))) | al_wrap((1n << (nth(2n, ins) & 63n))));
    }
    case 3n:
    case 39n:
    case 136n:
    case 144n:
    {
      return (live | (al_wrap((1n << (head(tail(ins)) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n)))));
    }
    case 4n:
    case 15n:
    case 16n:
    case 70n:
    case 80n:
    case 84n:
    case 93n:
    case 132n:
    {
      return (live & (131071n ^ al_wrap((1n << (head(tail(ins)) & 63n)))));
    }
    case 10n:
    case 13n:
    {
      return ((live & 65535n) | al_wrap((1n << (head(tail(ins)) & 63n))));
    }
    case 11n:
    case 12n:
    case 31n:
    case 32n:
    case 33n:
    {
      const db = al_wrap((1n << (head(tail(ins)) & 63n)));
      if (al_truthy(xaPeepNopP(ins))) {
        return (live | db);
      } else {
        return ((live & 65535n) | db);
      }
    }
    case 17n:
    case 71n:
    case 79n:
    case 92n:
    {
      return (live | al_wrap((1n << (nth(2n, ins) & 63n))));
    }
    case 18n:
    {
      return (live | (16n | al_wrap((1n << (head(tail(ins)) & 63n)))));
    }
    case 19n:
    {
      return ((live & (131071n ^ al_wrap((1n << (head(tail(ins)) & 63n))))) | 16n);
    }
    case 20n:
    {
      return (live | 16n);
    }
    case 22n:
    case 28n:
    {
      return ((live & 65535n) | (al_wrap((1n << (head(tail(ins)) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n)))));
    }
    case 263n:
    {
      return (live | (al_wrap((1n << (head(tail(ins)) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n)))));
    }
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    {
      return ((live & 65535n) | (al_wrap((1n << (head(tail(ins)) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n)))));
    }
    case 27n:
    case 163n:
    {
      const d = head(tail(ins));
      const s = nth(2n, ins);
      if ((d === s)) {
        return (live & (131071n ^ (65536n | al_wrap((1n << (d & 63n))))));
      } else {
        return ((live & 65535n) | (al_wrap((1n << (d & 63n))) | al_wrap((1n << (s & 63n)))));
      }
    }
    case 29n:
    case 30n:
    {
      return (live | (65536n | (al_wrap((1n << (head(tail(ins)) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))))));
    }
    case 34n:
    case 35n:
    case 36n:
    case 61n:
    case 62n:
    case 137n:
    case 183n:
    case 138n:
    case 207n:
    case 141n:
    {
      return (live | al_wrap((1n << (head(tail(ins)) & 63n))));
    }
    case 37n:
    {
      return (live | (al_wrap((1n << (head(tail(ins)) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n)))));
    }
    case 40n:
    case 42n:
    case 44n:
    case 187n:
    case 120n:
    case 148n:
    case 246n:
    case 247n:
    {
      return ((live & (131071n ^ al_wrap((1n << (head(tail(ins)) & 63n))))) | (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n)))));
    }
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 190n:
    case 248n:
    {
      return (live | (al_wrap((1n << (head(tail(ins)) & 63n))) | (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n))))));
    }
    case 196n:
    case 197n:
    case 210n:
    {
      return (live | (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n)))));
    }
    case 211n:
    {
      return (live | (al_wrap((1n << (head(tail(ins)) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n)))));
    }
    case 52n:
    {
      return ((live & (131071n ^ 4n)) | 1n);
    }
    case 54n:
    case 55n:
    {
      return (live | 194n);
    }
    case 243n:
    case 244n:
    {
      return (live | 131n);
    }
    case 56n:
    case 77n:
    case 78n:
    case 189n:
    case 139n:
    {
      return ((live & (131071n ^ al_wrap((1n << (head(tail(ins)) & 63n))))) | al_wrap((1n << (nth(2n, ins) & 63n))));
    }
    case 57n:
    case 58n:
    case 67n:
    {
      return (live | (2n | al_wrap((1n << (head(tail(ins)) & 63n)))));
    }
    case 63n:
    case 64n:
    {
      return ((live & (131071n ^ 5n)) | (1n | al_wrap((1n << (head(tail(ins)) & 63n)))));
    }
    case 65n:
    case 66n:
    case 238n:
    {
      return (live | (5n | al_wrap((1n << (head(tail(ins)) & 63n)))));
    }
    case 68n:
    {
      return (live & (131071n ^ 5n));
    }
    case 69n:
    {
      return ((live & (131071n ^ (65536n | al_wrap((1n << (head(tail(ins)) & 63n)))))) | al_wrap((1n << (nth(2n, ins) & 63n))));
    }
    case 72n:
    case 73n:
    {
      return (live | (al_wrap((1n << (head(tail(ins)) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n)))));
    }
    case 74n:
    {
      return ((live & 65535n) | (1n | (al_wrap((1n << (head(tail(ins)) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n))))));
    }
    case 76n:
    {
      return (live | (65536n | (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n))))));
    }
    case 140n:
    {
      return (live | (65536n | al_wrap((1n << (nth(2n, ins) & 63n)))));
    }
    case 142n:
    {
      return (live | al_wrap((1n << (head(tail(ins)) & 63n))));
    }
    case 145n:
    {
      return ((live & (131071n ^ al_wrap((1n << (nth(2n, ins) & 63n))))) | al_wrap((1n << (nth(3n, ins) & 63n))));
    }
    case 150n:
    {
      return live;
    }
    case 91n:
    {
      return (live & 65535n);
    }
    case 81n:
    case 95n:
    case 97n:
    case 106n:
    case 111n:
    case 114n:
    case 121n:
    case 126n:
    case 127n:
    case 134n:
    case 171n:
    {
      return (live | al_wrap((1n << (nth(2n, ins) & 63n))));
    }
    case 96n:
    case 98n:
    case 107n:
    case 115n:
    case 122n:
    case 128n:
    case 151n:
    {
      return (live | al_wrap((1n << (head(tail(ins)) & 63n))));
    }
    case 82n:
    case 83n:
    case 85n:
    case 86n:
    case 87n:
    case 88n:
    case 89n:
    case 90n:
    case 94n:
    case 99n:
    case 100n:
    case 101n:
    case 102n:
    case 105n:
    case 108n:
    case 109n:
    case 110n:
    case 112n:
    case 113n:
    case 116n:
    case 117n:
    case 118n:
    case 119n:
    case 123n:
    case 124n:
    case 125n:
    case 129n:
    case 130n:
    case 131n:
    case 133n:
    case 152n:
    case 153n:
    case 154n:
    case 155n:
    case 156n:
    case 157n:
    case 158n:
    case 159n:
    case 160n:
    case 161n:
    case 162n:
    case 164n:
    case 165n:
    case 166n:
    case 167n:
    case 168n:
    case 169n:
    case 170n:
    case 172n:
    case 173n:
    case 174n:
    case 175n:
    case 176n:
    case 179n:
    case 180n:
    case 181n:
    case 184n:
    case 185n:
    case 192n:
    case 193n:
    case 194n:
    case 195n:
    case 198n:
    case 199n:
    case 200n:
    case 201n:
    case 202n:
    case 203n:
    case 204n:
    case 205n:
    case 206n:
    case 208n:
    case 209n:
    case 212n:
    case 213n:
    case 214n:
    case 215n:
    case 216n:
    case 217n:
    case 218n:
    case 219n:
    case 220n:
    case 221n:
    case 222n:
    case 223n:
    case 224n:
    case 225n:
    case 226n:
    case 262n:
    case 264n:
    case 265n:
    {
      return live;
    }
    default:
    {
      return 131071n;
    }
  }
}

/**
 * Summarize reversed straight-line IR (calls read the GC roots just as in `lv-step`).
 * Return packed `(use | kill << 17)`, or pair it with the unconsumed tail at the first conditional branch.
 */
export function xaBeX64LvBodyUd(revBody: unknown, u: unknown, k: unknown, callArityM: unknown): unknown {
  if ((revBody === null)) {
    return (u | al_wrap((k << 17n)));
  } else {
    const ins = head(revBody);
    const op = head(ins);
    const rem = tail(revBody);
    switch (op) {
      case 5n:
      case 6n:
      {
        return cons((u | al_wrap((k << 17n))), revBody);
      }
      case 0n:
      case 51n:
      case 191n:
      case 75n:
      case 186n:
      case 150n:
      case 82n:
      case 83n:
      case 85n:
      case 86n:
      case 87n:
      case 88n:
      case 89n:
      case 90n:
      case 94n:
      case 99n:
      case 100n:
      case 101n:
      case 102n:
      case 105n:
      case 108n:
      case 109n:
      case 110n:
      case 112n:
      case 113n:
      case 116n:
      case 117n:
      case 118n:
      case 119n:
      case 123n:
      case 124n:
      case 125n:
      case 129n:
      case 130n:
      case 131n:
      case 133n:
      case 152n:
      case 153n:
      case 154n:
      case 155n:
      case 156n:
      case 157n:
      case 158n:
      case 159n:
      case 160n:
      case 161n:
      case 162n:
      case 164n:
      case 165n:
      case 166n:
      case 167n:
      case 168n:
      case 169n:
      case 170n:
      case 172n:
      case 173n:
      case 174n:
      case 175n:
      case 176n:
      case 179n:
      case 180n:
      case 181n:
      case 184n:
      case 185n:
      case 192n:
      case 193n:
      case 194n:
      case 195n:
      case 198n:
      case 199n:
      case 200n:
      case 201n:
      case 202n:
      case 203n:
      case 204n:
      case 205n:
      case 206n:
      case 208n:
      case 209n:
      case 212n:
      case 213n:
      case 214n:
      case 215n:
      case 216n:
      case 217n:
      case 218n:
      case 219n:
      case 220n:
      case 221n:
      case 222n:
      case 223n:
      case 224n:
      case 225n:
      case 226n:
      case 262n:
      case 264n:
      case 265n:
      {
        return xaBeX64LvBodyUd(rem, u, k, callArityM);
      }
      case 9n:
      {
        const tgt = head(tail(ins));
        if (al_equal(tgt, "rt_tail_guard_chk")) {
          return xaBeX64LvBodyUd(rem, 65535n, (k | 65536n), callArityM);
        } else {
          return xaBeX64LvBodyUd(rem, ((u & 61496n) | (49160n | xaBeX64LvCallUseMask(tgt, callArityM))), (k | 69575n), callArityM);
        }
      }
      case 59n:
      {
        return xaBeX64LvBodyUd(rem, ((u & 61496n) | (63486n | al_wrap((1n << (head(tail(ins)) & 63n))))), (k | 69575n), callArityM);
      }
      case 1n:
      case 2n:
      case 14n:
      case 38n:
      case 56n:
      case 77n:
      case 78n:
      case 189n:
      case 135n:
      case 139n:
      case 143n:
      case 245n:
      case 261n:
      {
        const db = al_wrap((1n << (head(tail(ins)) & 63n)));
        return xaBeX64LvBodyUd(rem, ((u & (131071n ^ db)) | al_wrap((1n << (nth(2n, ins) & 63n)))), (k | db), callArityM);
      }
      case 3n:
      case 39n:
      case 136n:
      case 144n:
      case 72n:
      case 73n:
      {
        return xaBeX64LvBodyUd(rem, (u | (al_wrap((1n << (head(tail(ins)) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n))))), k, callArityM);
      }
      case 4n:
      case 15n:
      case 16n:
      case 70n:
      case 80n:
      case 84n:
      case 93n:
      case 132n:
      {
        const db = al_wrap((1n << (head(tail(ins)) & 63n)));
        return xaBeX64LvBodyUd(rem, (u & (131071n ^ db)), (k | db), callArityM);
      }
      case 10n:
      case 13n:
      {
        return xaBeX64LvBodyUd(rem, ((u & 65535n) | al_wrap((1n << (head(tail(ins)) & 63n)))), (k | 65536n), callArityM);
      }
      case 11n:
      case 12n:
      case 31n:
      case 32n:
      case 33n:
      {
        const db = al_wrap((1n << (head(tail(ins)) & 63n)));
        if (al_truthy(xaPeepNopP(ins))) {
          return xaBeX64LvBodyUd(rem, (u | db), k, callArityM);
        } else {
          return xaBeX64LvBodyUd(rem, ((u & 65535n) | db), (k | 65536n), callArityM);
        }
      }
      case 17n:
      case 71n:
      case 79n:
      case 92n:
      {
        return xaBeX64LvBodyUd(rem, (u | al_wrap((1n << (nth(2n, ins) & 63n)))), k, callArityM);
      }
      case 18n:
      {
        return xaBeX64LvBodyUd(rem, (u | (16n | al_wrap((1n << (head(tail(ins)) & 63n))))), k, callArityM);
      }
      case 19n:
      {
        const db = al_wrap((1n << (head(tail(ins)) & 63n)));
        return xaBeX64LvBodyUd(rem, ((u & (131071n ^ db)) | 16n), (k | db), callArityM);
      }
      case 20n:
      {
        return xaBeX64LvBodyUd(rem, (u | 16n), k, callArityM);
      }
      case 22n:
      case 23n:
      case 24n:
      case 25n:
      case 26n:
      case 28n:
      {
        return xaBeX64LvBodyUd(rem, ((u & 65535n) | (al_wrap((1n << (head(tail(ins)) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))))), (k | 65536n), callArityM);
      }
      case 263n:
      {
        return xaBeX64LvBodyUd(rem, (u | (al_wrap((1n << (head(tail(ins)) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))))), k, callArityM);
      }
      case 27n:
      case 163n:
      {
        const d = head(tail(ins));
        const s = nth(2n, ins);
        if ((d === s)) {
          const db = (65536n | al_wrap((1n << (d & 63n))));
          return xaBeX64LvBodyUd(rem, (u & (131071n ^ db)), (k | db), callArityM);
        } else {
          return xaBeX64LvBodyUd(rem, ((u & 65535n) | (al_wrap((1n << (d & 63n))) | al_wrap((1n << (s & 63n))))), (k | 65536n), callArityM);
        }
      }
      case 29n:
      case 30n:
      {
        return xaBeX64LvBodyUd(rem, (u | (65536n | (al_wrap((1n << (head(tail(ins)) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n)))))), k, callArityM);
      }
      case 34n:
      case 35n:
      case 36n:
      case 61n:
      case 62n:
      case 137n:
      case 183n:
      case 138n:
      case 207n:
      {
        return xaBeX64LvBodyUd(rem, (u | al_wrap((1n << (head(tail(ins)) & 63n)))), k, callArityM);
      }
      case 141n:
      {
        const d = head(tail(ins));
        if ((pairp(rem) && (head(head(rem)) === 140n) && (nth(2n, head(rem)) === d))) {
          const db = al_wrap((1n << (d & 63n)));
          return xaBeX64LvBodyUd(tail(rem), ((u & (131071n ^ db)) | 65536n), (k | db), callArityM);
        } else {
          return xaBeX64LvBodyUd(rem, (u | al_wrap((1n << (d & 63n)))), k, callArityM);
        }
      }
      case 142n:
      case 96n:
      case 98n:
      case 107n:
      case 115n:
      case 122n:
      case 128n:
      case 151n:
      {
        return xaBeX64LvBodyUd(rem, (u | al_wrap((1n << (head(tail(ins)) & 63n)))), k, callArityM);
      }
      case 37n:
      {
        return xaBeX64LvBodyUd(rem, (u | (al_wrap((1n << (head(tail(ins)) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))))), k, callArityM);
      }
      case 40n:
      case 42n:
      case 44n:
      case 187n:
      case 120n:
      case 148n:
      case 246n:
      case 247n:
      {
        const db = al_wrap((1n << (head(tail(ins)) & 63n)));
        return xaBeX64LvBodyUd(rem, ((u & (131071n ^ db)) | (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n))))), (k | db), callArityM);
      }
      case 41n:
      case 43n:
      case 45n:
      case 188n:
      case 190n:
      case 248n:
      {
        return xaBeX64LvBodyUd(rem, (u | (al_wrap((1n << (head(tail(ins)) & 63n))) | (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n)))))), k, callArityM);
      }
      case 52n:
      {
        return xaBeX64LvBodyUd(rem, ((u & (131071n ^ 4n)) | 1n), (k | 4n), callArityM);
      }
      case 54n:
      case 55n:
      {
        return xaBeX64LvBodyUd(rem, (u | 194n), k, callArityM);
      }
      case 243n:
      case 244n:
      {
        return xaBeX64LvBodyUd(rem, (u | 131n), k, callArityM);
      }
      case 57n:
      case 58n:
      case 67n:
      {
        return xaBeX64LvBodyUd(rem, (u | (2n | al_wrap((1n << (head(tail(ins)) & 63n))))), k, callArityM);
      }
      case 63n:
      case 64n:
      {
        return xaBeX64LvBodyUd(rem, ((u & (131071n ^ 5n)) | (1n | al_wrap((1n << (head(tail(ins)) & 63n))))), (k | 5n), callArityM);
      }
      case 65n:
      case 66n:
      case 238n:
      {
        return xaBeX64LvBodyUd(rem, (u | (5n | al_wrap((1n << (head(tail(ins)) & 63n))))), k, callArityM);
      }
      case 68n:
      {
        return xaBeX64LvBodyUd(rem, (u & (131071n ^ 5n)), (k | 5n), callArityM);
      }
      case 69n:
      {
        const db = (65536n | al_wrap((1n << (head(tail(ins)) & 63n))));
        return xaBeX64LvBodyUd(rem, ((u & (131071n ^ db)) | al_wrap((1n << (nth(2n, ins) & 63n)))), (k | db), callArityM);
      }
      case 74n:
      {
        return xaBeX64LvBodyUd(rem, ((u & 65535n) | (1n | (al_wrap((1n << (head(tail(ins)) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n)))))), (k | 65536n), callArityM);
      }
      case 76n:
      {
        return xaBeX64LvBodyUd(rem, (u | (65536n | (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n)))))), k, callArityM);
      }
      case 140n:
      {
        return xaBeX64LvBodyUd(rem, (u | (65536n | al_wrap((1n << (nth(2n, ins) & 63n))))), k, callArityM);
      }
      case 145n:
      {
        const db = al_wrap((1n << (nth(2n, ins) & 63n)));
        return xaBeX64LvBodyUd(rem, ((u & (131071n ^ db)) | al_wrap((1n << (nth(3n, ins) & 63n)))), (k | db), callArityM);
      }
      case 91n:
      {
        return xaBeX64LvBodyUd(rem, (u & 65535n), (k | 65536n), callArityM);
      }
      case 81n:
      case 95n:
      case 97n:
      case 106n:
      case 111n:
      case 114n:
      case 121n:
      case 126n:
      case 127n:
      case 134n:
      case 171n:
      {
        return xaBeX64LvBodyUd(rem, (u | al_wrap((1n << (nth(2n, ins) & 63n)))), k, callArityM);
      }
      case 196n:
      case 197n:
      case 210n:
      {
        return xaBeX64LvBodyUd(rem, (u | (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n))))), k, callArityM);
      }
      case 211n:
      {
        return xaBeX64LvBodyUd(rem, (u | (al_wrap((1n << (head(tail(ins)) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))))), k, callArityM);
      }
      default:
      {
        return xaBeX64LvBodyUd(rem, 131071n, k, callArityM);
      }
    }
  }
}

/**
 * Split a flat x86-64 IR list into basic blocks at labels and unconditional terminators (keeping mid-block jccs
 * inside their block to keep block counts small), dropping unreferenced local labels inline (preserving `cold-first`),
 * tracking per-block `has-jcc-p` and whole-function `mv-ret-p` in a single pass.
 */
/** @unique lblMap: !map */
export function xaBeX64LvSplit(xs: unknown, refM: unknown, coldFirst: unknown, bid: unknown, curLbls: unknown, curRev: unknown, curJcc: unknown, mvP: unknown, blksAcc: unknown, lblMap: ReadonlyMap<unknown, unknown>): unknown {
  if ((xs === null)) {
    const bFinal = (
      ((curLbls === null) && (curRev === null))
        ? blksAcc
        : cons([bid, reverse(curLbls), curRev, null, curJcc], blksAcc)
    );
    return [reverse(bFinal), lblMap, mvP];
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 0n)) {
      const lbl = nth(1n, ins);
      if (((!(refM === null)) &&
        al_truthy(xaBeX64PeepLocalLblP(lbl)) &&
        (!refM.has(lbl)) &&
        (!(al_equal(ins, coldFirst))))) {
        return xaBeX64LvSplit(tail(xs), refM, coldFirst, bid, curLbls, curRev, curJcc, mvP, blksAcc, lblMap);
      } else if ((curRev === null)) {
        return xaBeX64LvSplit(tail(xs), refM, coldFirst, bid, cons(ins, curLbls), null, null, mvP, blksAcc, mapPut(lblMap, lbl, bid));
      } else {
        const nbid = al_wrap((bid + 1n));
        return xaBeX64LvSplit(tail(xs), refM, coldFirst, nbid, [ins], null, null, mvP, cons([bid, reverse(curLbls), curRev, true, curJcc], blksAcc), mapPut(lblMap, lbl, nbid));
      }
    } else if (((op === 7n) || (op === 8n) || (op === 21n) || (op === 60n))) {
      const nbid = al_wrap((bid + 1n));
      return xaBeX64LvSplit(tail(xs), refM, coldFirst, nbid, null, null, null, mvP, cons([bid, reverse(curLbls), cons(ins, curRev), null, curJcc], blksAcc), lblMap);
    } else if (((op === 5n) || (op === 6n))) {
      return xaBeX64LvSplit(tail(xs), refM, coldFirst, bid, curLbls, cons(ins, curRev), true, mvP, blksAcc, lblMap);
    } else {
      const mv1 = (
        al_truthy(mvP)
          ? mvP
          : (
            (
              al_bool((op === 71n)) &&
              (al_bool((nth(1n, ins) === 216n)) || al_bool((nth(1n, ins) === 224n)))
            ) ||
            (al_bool((op === 70n)) && al_bool((nth(2n, ins) === 224n)))
          )
      );
      return xaBeX64LvSplit(tail(xs), refM, coldFirst, bid, curLbls, cons(ins, curRev), curJcc, mv1, blksAcc, lblMap);
    }
  }
}

/**
 * Pre-resolve each mid-block conditional branch and summarize the straight-line segment after it.
 * The segments are consumed backwards, in the same order as the original instruction transfers.
 */
// local
function xaBeX64LvJccSegments(revBody: unknown, lblToBid: unknown, callArityM: unknown, acc: unknown): unknown {
  const uk = xaBeX64LvBodyUd(revBody, 0n, 0n, callArityM);
  if ((!pairp(uk))) {
    return cons(uk, reverse(acc));
  } else {
    const rest = tail(uk);
    const tgt = nth(2n, head(rest));
    const bid = (lblToBid.get(tgt) ?? null);
    const edge = ((bid === null) ? (al_equal(tgt, "rt_sb_stack_err") ? -13361n : -65536n) : bid);
    return xaBeX64LvJccSegments(tail(rest), lblToBid, callArityM, cons(cons(head(uk), edge), acc));
  }
}

/** Prepare the terminal transfer and the ordered straight-line summaries of a block with internal branches. */
// local
function xaBeX64LvPrepJcc(revInsts: unknown, lblToBid: unknown, callArityM: unknown, retMask: unknown): unknown {
  const ins = head(revInsts);
  const op = head(ins);
  switch (op) {
    case 7n:
    case 8n:
    {
      const tgt = head(tail(ins));
      const bid = (lblToBid.get(tgt) ?? null);
      const segs = xaBeX64LvJccSegments(tail(revInsts), lblToBid, callArityM, null);
      if ((bid === null)) {
        return [head(segs), 3n, ((retMask & 49160n) | xaBeX64LvCallUseMask(tgt, callArityM)), tail(segs)];
      } else {
        return [head(segs), 2n, bid, tail(segs)];
      }
    }
    case 21n:
    case 60n:
    {
      const segs = xaBeX64LvJccSegments(tail(revInsts), lblToBid, callArityM, null);
      return [head(segs), 3n, ((op === 21n) ? retMask : 65535n), tail(segs)];
    }
    default:
    {
      const segs = xaBeX64LvJccSegments(revInsts, lblToBid, callArityM, null);
      return [head(segs), 0n, 0n, tail(segs)];
    }
  }
}

/** Precompute body and terminal transfers once so the sweeps visit only blocks and conditional edges. */
export function xaBeX64LvPrepBlks(blksList: unknown, lblToBid: unknown, callArityM: unknown, retMask: unknown, acc: unknown): unknown {
  if ((blksList === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const b = head(blksList);
    const revInsts = al_vec_ref(b, 2n);
    const ftP = al_vec_ref(b, 3n);
    const hasJcc = al_vec_ref(b, 4n);
    if (al_truthy(hasJcc)) {
      const summary = xaBeX64LvPrepJcc(revInsts, lblToBid, callArityM, retMask);
      const uk = head(summary);
      return xaBeX64LvPrepBlks(tail(blksList), lblToBid, callArityM, retMask, cons(
        [
          al_vec_ref(b, 0n),
          al_vec_ref(b, 1n),
          revInsts,
          ftP,
          (uk & 131071n),
          (uk >> 17n),
          4n,
          tail(summary)
        ],
        acc
      ));
    } else {
      const lastIns = (pairp(revInsts) ? head(revInsts) : null);
      const lop = ((lastIns === null) ? -1n : head(lastIns));
      if (((lop === 7n) || (lop === 8n))) {
        const tgt = nth(1n, lastIns);
        const tbid = (lblToBid.get(tgt) ?? null);
        const uk = xaBeX64LvBodyUd(tail(revInsts), 0n, 0n, callArityM);
        if ((!(tbid === null))) {
          return xaBeX64LvPrepBlks(tail(blksList), lblToBid, callArityM, retMask, cons(
            [al_vec_ref(b, 0n), al_vec_ref(b, 1n), revInsts, null, (uk & 131071n), (uk >> 17n), 2n, tbid],
            acc
          ));
        } else {
          return xaBeX64LvPrepBlks(tail(blksList), lblToBid, callArityM, retMask, cons(
            [
              al_vec_ref(b, 0n),
              al_vec_ref(b, 1n),
              revInsts,
              null,
              (uk & 131071n),
              (uk >> 17n),
              3n,
              ((retMask & 49160n) | xaBeX64LvCallUseMask(tgt, callArityM))
            ],
            acc
          ));
        }
      } else if ((lop === 21n)) {
        const uk = xaBeX64LvBodyUd(tail(revInsts), 0n, 0n, callArityM);
        return xaBeX64LvPrepBlks(tail(blksList), lblToBid, callArityM, retMask, cons(
          [al_vec_ref(b, 0n), al_vec_ref(b, 1n), revInsts, null, (uk & 131071n), (uk >> 17n), 3n, retMask],
          acc
        ));
      } else if ((lop === 60n)) {
        const uk = xaBeX64LvBodyUd(tail(revInsts), 0n, 0n, callArityM);
        return xaBeX64LvPrepBlks(tail(blksList), lblToBid, callArityM, retMask, cons(
          [al_vec_ref(b, 0n), al_vec_ref(b, 1n), revInsts, null, (uk & 131071n), (uk >> 17n), 3n, 65535n],
          acc
        ));
      } else {
        const uk = xaBeX64LvBodyUd(revInsts, 0n, 0n, callArityM);
        return xaBeX64LvPrepBlks(tail(blksList), lblToBid, callArityM, retMask, cons(
          [al_vec_ref(b, 0n), al_vec_ref(b, 1n), revInsts, ftP, (uk & 131071n), (uk >> 17n), 0n, 0n],
          acc
        ));
      }
    }
  }
}

/** Apply the precomputed straight-line transfer after the terminator or the last internal edge. */
// local
function xaBeX64LvBlockIn(blk: unknown, tailIn: unknown): unknown {
  return (al_vec_ref(blk, 4n) | (tailIn & (131071n ^ al_vec_ref(blk, 5n))));
}

/** Apply each cached conditional edge, threading ownership back to the descending block sweep. */
// local
/** @unique liveIn: !i64-vec */
function xaBeX64LvSweepJcc(blks: unknown, i: unknown, nb: unknown, liveIn: bigint[], iter: unknown, chg: unknown, segs: unknown, live: unknown): unknown {
  if ((segs === null)) {
    const old = al_vec_ref(liveIn, i);
    const newIn = xaBeX64LvBlockIn(al_vec_ref(blks, i), live);
    if ((newIn === ((old < 0n) ? 0n : old))) {
      return xaBeX64LvSweep(blks, al_wrap((i - 1n)), nb, liveIn, iter, chg);
    } else {
      return xaBeX64LvSweep(blks, al_wrap((i - 1n)), nb, i64VecSet(liveIn, i, newIn), iter, true);
    }
  } else {
    const seg = head(segs);
    const uk = head(seg);
    const edge = tail(seg);
    const edgeIn = ((edge < 0n) ? al_wrap((-1n - edge)) : al_vec_ref(liveIn, edge));
    const v = ((uk & 131071n) | (live & (131071n ^ (uk >> 17n))));
    return xaBeX64LvSweepJcc(blks, i, nb, liveIn, iter, chg, tail(segs), (65536n | (v | ((edgeIn < 0n) ? 0n : edgeIn))));
  }
}

/** Sweep backwards using dense live-in masks. Keep the original update order and 24-sweep fail-closed bound. */
// local
/** @unique liveIn: !i64-vec */
function xaBeX64LvSweep(blks: unknown, i: unknown, nb: unknown, liveIn: bigint[], iter: unknown, chg: unknown): unknown {
  if ((i < 0n)) {
    if ((!al_truthy(chg))) {
      return liveIn;
    } else if ((iter >= 23n)) {
      return null;
    } else {
      return xaBeX64LvSweep(blks, al_wrap((nb - 1n)), nb, liveIn, al_wrap((iter + 1n)), null);
    }
  } else {
    const blk = al_vec_ref(blks, i);
    const tk0 = al_vec_ref(blk, 6n);
    const ta0 = al_vec_ref(blk, 7n);
    const mixedP = al_bool((tk0 === 4n));
    const tk = (al_truthy(mixedP) ? head(ta0) : tk0);
    const ta = (al_truthy(mixedP) ? nth(1n, ta0) : ta0);
    const next = al_wrap((i + 1n));
    const raw = (() => {
      switch (tk) {
        case 0n:
        {
          if ((al_truthy(al_vec_ref(blk, 3n)) && (next < nb))) {
            return al_vec_ref(liveIn, next);
          } else {
            return 0n;
          }
        }
        case 2n:
        {
          return al_vec_ref(liveIn, ta);
        }
        default:
        {
          return ta;
        }
      }
    })();
    const tailIn = ((raw < 0n) ? 0n : raw);
    if (al_truthy(mixedP)) {
      return xaBeX64LvSweepJcc(blks, i, nb, liveIn, iter, chg, nth(2n, ta0), tailIn);
    } else {
      const old = al_vec_ref(liveIn, i);
      const newIn = xaBeX64LvBlockIn(blk, tailIn);
      if ((newIn === ((old < 0n) ? 0n : old))) {
        return xaBeX64LvSweep(blks, al_wrap((i - 1n)), nb, liveIn, iter, chg);
      } else {
        return xaBeX64LvSweep(blks, al_wrap((i - 1n)), nb, i64VecSet(liveIn, i, newIn), iter, true);
      }
    }
  }
}

/** Solve from an untouched live-in table; retain unwritten lanes for the cold-call root analysis. */
export function xaBeX64LvSolve(blks: unknown, nb: unknown): unknown {
  return xaBeX64LvSweep(blks, al_wrap((nb - 1n)), nb, new Array(al_idx(nb)).fill(-1n), 0n, null);
}

/**
 * Check whether `ins` is a pure single-GPR-defining instruction safe to delete when its destination is dead
 * (respecting stack-only loads for non-faulting safety and requiring flags dead for flag-setting ops).
 */
export function xaBeX64LvDeadDefP(ins: unknown, live: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 1n:
    case 4n:
    case 14n:
    case 15n:
    case 16n:
    case 56n:
    case 70n:
    case 141n:
    case 148n:
    {
      const d = nth(1n, ins);
      return (
        al_bool((!(d === 4n))) &&
        (al_bool((!(d === 5n))) && al_bool(((live & al_wrap((1n << (d & 63n)))) === 0n)))
      );
    }
    case 76n:
    case 140n:
    case 145n:
    {
      const d = nth(2n, ins);
      return (
        al_bool((!(d === 4n))) &&
        (al_bool((!(d === 5n))) && al_bool(((live & al_wrap((1n << (d & 63n)))) === 0n)))
      );
    }
    case 2n:
    case 38n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    {
      const d = nth(1n, ins);
      return (
        al_bool((nth(2n, ins) === 5n)) &&
        (
          numberp(nth(3n, ins)) &&
          (
            al_bool((nth(3n, ins) < 0n)) &&
            (
              al_bool((!(d === 4n))) &&
              (al_bool((!(d === 5n))) && al_bool(((live & al_wrap((1n << (d & 63n)))) === 0n)))
            )
          )
        )
      );
    }
    case 11n:
    case 12n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 37n:
    case 61n:
    case 62n:
    case 69n:
    case 77n:
    case 137n:
    case 183n:
    case 138n:
    case 207n:
    case 163n:
    {
      const d = nth(1n, ins);
      return (
        al_bool((!(d === 4n))) &&
        (
          al_bool((!(d === 5n))) &&
          (al_bool(((live & al_wrap((1n << (d & 63n)))) === 0n)) && al_bool(((live & 65536n) === 0n)))
        )
      );
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Retarget a single-def producer instruction's destination GPR from `r` to `dst`, returning the rewritten
 * instruction (or `'drop` if `(1 dst dst)`), or nil when `ins` is not a retargetable producer of `r`.
 */
export function xaBeX64LvRetargetProd(ins: unknown, r: unknown, dst: unknown, flagFreeOnlyP: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 1n:
    {
      if ((nth(1n, ins) === r)) {
        if ((dst === nth(2n, ins))) {
          return sym("drop");
        } else {
          return [1n, dst, nth(2n, ins)];
        }
      } else {
        return null;
      }
    }
    case 4n:
    case 15n:
    case 16n:
    case 56n:
    case 70n:
    case 80n:
    case 84n:
    case 93n:
    case 132n:
    {
      if ((nth(1n, ins) === r)) {
        return [op, dst, nth(2n, ins)];
      } else {
        return null;
      }
    }
    case 2n:
    case 14n:
    case 38n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    {
      if (((nth(1n, ins) === r) &&
        (!((nth(2n, ins) === 5n) && numberp(nth(3n, ins)) && (nth(3n, ins) >= 16n))))) {
        return [op, dst, nth(2n, ins), nth(3n, ins)];
      } else {
        return null;
      }
    }
    case 145n:
    {
      if ((nth(2n, ins) === r)) {
        return [145n, nth(1n, ins), dst, nth(3n, ins)];
      } else {
        return null;
      }
    }
    case 148n:
    {
      if ((nth(1n, ins) === r)) {
        return [148n, dst, nth(2n, ins), nth(3n, ins), nth(4n, ins), nth(5n, ins)];
      } else {
        return null;
      }
    }
    case 40n:
    case 42n:
    case 44n:
    case 187n:
    case 120n:
    case 246n:
    case 247n:
    {
      if ((nth(1n, ins) === r)) {
        const t4 = tail(tail(tail(tail(ins))));
        if (pairp(t4)) {
          return [op, dst, nth(2n, ins), nth(3n, ins), head(t4)];
        } else {
          return [op, dst, nth(2n, ins), nth(3n, ins)];
        }
      } else {
        return null;
      }
    }
    case 163n:
    {
      if (((!al_truthy(flagFreeOnlyP)) && (nth(1n, ins) === r) && (nth(2n, ins) === r))) {
        return [163n, dst, dst];
      } else {
        return null;
      }
    }
    case 69n:
    case 78n:
    case 189n:
    case 139n:
    {
      if (((!al_truthy(flagFreeOnlyP)) && (nth(1n, ins) === r))) {
        return [op, dst, nth(2n, ins)];
      } else {
        return null;
      }
    }
    case 77n:
    {
      if (((!al_truthy(flagFreeOnlyP)) && (nth(1n, ins) === r))) {
        return [77n, dst, nth(2n, ins), nth(3n, ins)];
      } else {
        return null;
      }
    }
    default:
    {
      return null;
    }
  }
}

/** Retarget a 2-op read-modify-write ALU instruction on `r` to operate on `dst` (when `dst` is not its rhs). */
export function xaBeX64LvRetargetRmw(ins: unknown, r: unknown, dst: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 11n:
    case 12n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    {
      if ((nth(1n, ins) === r)) {
        return [op, dst, nth(2n, ins)];
      } else {
        return null;
      }
    }
    case 61n:
    case 62n:
    {
      if ((nth(1n, ins) === r)) {
        return [op, dst];
      } else {
        return null;
      }
    }
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 37n:
    {
      if (((nth(1n, ins) === r) && (!(nth(2n, ins) === dst)))) {
        return [op, dst, ((nth(2n, ins) === r) ? dst : nth(2n, ins))];
      } else {
        return null;
      }
    }
    default:
    {
      return null;
    }
  }
}

/** Extract the read GPR bitmask of a flag-free producer instruction (for 1-instruction commute hazard check). */
export function xaBeX64LvProdUseMask(ins: unknown): unknown {
  switch (head(ins)) {
    case 1n:
    case 2n:
    case 14n:
    case 38n:
    case 56n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    {
      return al_wrap((1n << (nth(2n, ins) & 63n)));
    }
    case 145n:
    {
      return al_wrap((1n << (nth(3n, ins) & 63n)));
    }
    case 40n:
    case 42n:
    case 44n:
    case 187n:
    case 120n:
    case 148n:
    case 246n:
    case 247n:
    {
      return (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n))));
    }
    default:
    {
      return 0n;
    }
  }
}

/**
 * Fold `(14 r base disp)` into a directly following memory op `ins1` whose base is `r` (when `r` is dead after `ins1`,
 * even when `dst != r`), returning the folded memory op or nil.
 */
export function xaBeX64LvFoldLeaMem(r: unknown, base: unknown, disp: unknown, ins1: unknown): unknown {
  const op1 = head(ins1);
  if ((((op1 === 2n) ||
      (op1 === 38n) ||
      (op1 === 135n) ||
      (op1 === 143n) ||
      (op1 === 245n) ||
      (op1 === 261n)) &&
    (nth(2n, ins1) === r))) {
    const sum_2 = (disp + nth(3n, ins1));
    if ((al_truthy(xaBeX64I32Fits(sum_2)) && (!((base === 5n) && (sum_2 < 0n))))) {
      return [op1, nth(1n, ins1), base, sum_2];
    } else {
      return null;
    }
  } else if ((((op1 === 3n) || (op1 === 39n) || (op1 === 136n) || (op1 === 144n)) &&
    (nth(1n, ins1) === r) &&
    (!(nth(3n, ins1) === r)))) {
    const sum_2 = (disp + nth(2n, ins1));
    if ((al_truthy(xaBeX64I32Fits(sum_2)) && (!((base === 5n) && (sum_2 < 0n))))) {
      return [op1, base, sum_2, nth(3n, ins1)];
    } else {
      return null;
    }
  } else if ((((op1 === 40n) ||
      (op1 === 42n) ||
      (op1 === 44n) ||
      (op1 === 187n) ||
      (op1 === 120n) ||
      (op1 === 246n) ||
      (op1 === 247n)) &&
    (nth(2n, ins1) === r) &&
    (!(nth(3n, ins1) === r)) &&
    al_truthy(xaBeX64SibRegsOkP(base, nth(3n, ins1))))) {
    const t4 = tail(tail(tail(tail(ins1))));
    const disp2 = (pairp(t4) ? head(t4) : 0n);
    const sum_2 = (disp + disp2);
    if ((al_truthy(xaBeX64I32Fits(sum_2)) && (!((base === 5n) && (sum_2 < 0n))))) {
      if ((sum_2 === 0n)) {
        return [op1, nth(1n, ins1), base, nth(3n, ins1)];
      } else {
        return [op1, nth(1n, ins1), base, nth(3n, ins1), sum_2];
      }
    } else {
      return null;
    }
  } else if ((((op1 === 41n) || (op1 === 43n) || (op1 === 45n) || (op1 === 188n) || (op1 === 248n)) &&
    (nth(1n, ins1) === r) &&
    (!(nth(2n, ins1) === r)) &&
    (!(nth(3n, ins1) === r)) &&
    al_truthy(xaBeX64SibRegsOkP(base, nth(2n, ins1))))) {
    const t4 = tail(tail(tail(tail(ins1))));
    const disp2 = (pairp(t4) ? head(t4) : 0n);
    const sum_2 = (disp + disp2);
    if ((al_truthy(xaBeX64I32Fits(sum_2)) && (!((base === 5n) && (sum_2 < 0n))))) {
      if ((sum_2 === 0n)) {
        return [op1, base, nth(2n, ins1), nth(3n, ins1)];
      } else {
        return [op1, base, nth(2n, ins1), nth(3n, ins1), sum_2];
      }
    } else {
      return null;
    }
  } else if (((op1 === 148n) &&
    (nth(2n, ins1) === r) &&
    (!(nth(3n, ins1) === r)) &&
    al_truthy(xaBeX64SibRegsOkP(base, nth(3n, ins1))))) {
    const sum_2 = (disp + nth(5n, ins1));
    if ((al_truthy(xaBeX64I32Fits(sum_2)) && (!((base === 5n) && (sum_2 < 0n))))) {
      return [148n, nth(1n, ins1), base, nth(3n, ins1), nth(4n, ins1), sum_2];
    } else {
      return null;
    }
  } else {
    return xaBeX64LvFoldLeaIdx(r, base, disp, ins1);
  }
}

/**
 * True when the value a `lea r, ...` leaves in `r` is dead after memory op `o0` (`l0` = live after `o0`): `r` is not
 * live there, or `o0` is a load or `lea-sib` overwriting `r` after forming its address from it.
 */
export function xaBeX64LvLeaDiesP(r: unknown, o0: unknown, l0: unknown): unknown {
  return (
    ((l0 & al_wrap((1n << (r & 63n)))) === 0n)
      ? true
      : (
        pairp(o0)
          ? (() => {
            switch (head(o0)) {
              case 2n:
              case 38n:
              case 135n:
              case 143n:
              case 245n:
              case 261n:
              case 40n:
              case 42n:
              case 44n:
              case 187n:
              case 120n:
              case 148n:
              case 246n:
              case 247n:
              {
                return al_bool((nth(1n, o0) === r));
              }
              default:
              {
                return null;
              }
            }
          })()
          : null
      )
  );
}

/** Index scale (1, 4 or 8) of indexed load or store opcode `op`, or 0 for any other opcode. */
// local
function xaBeX64LvIdxScale(op: unknown): unknown {
  switch (op) {
    case 40n:
    case 41n:
    case 187n:
    case 188n:
    case 246n:
    case 247n:
    case 248n:
    {
      return 1n;
    }
    case 42n:
    case 43n:
    case 120n:
    {
      return 4n;
    }
    case 44n:
    case 45n:
    {
      return 8n;
    }
    default:
    {
      return 0n;
    }
  }
}

/**
 * Fold `(14 r base disp)` into a directly following indexed load, store or `lea-sib` `ins1` that uses `r` only as its
 * index (the caller proves `r` dead after `ins1`): `[b + (base + disp) * sc + d2]` is `[b + base * sc + (d2 + disp * sc)]`
 * in wrapping 64-bit address arithmetic. The new index is never rsp, rbp or r11 and the memory base is never rbp, so no
 * frame-slot access shape changes. Returns the folded instruction or nil.
 */
// local
function xaBeX64LvFoldLeaIdx(r: unknown, base: unknown, disp: unknown, ins1: unknown): unknown {
  const op1 = head(ins1);
  const sc = ((op1 === 148n) ? al_wrap((1n << (nth(4n, ins1) & 63n))) : xaBeX64LvIdxScale(op1));
  if (((sc === 0n) || (base === 4n) || (base === 5n) || (base === 11n) || (!numberp(disp)))) {
    return null;
  } else if ((((op1 === 40n) ||
      (op1 === 42n) ||
      (op1 === 44n) ||
      (op1 === 187n) ||
      (op1 === 120n) ||
      (op1 === 246n) ||
      (op1 === 247n)) &&
    (nth(3n, ins1) === r) &&
    (!(nth(2n, ins1) === r)) &&
    (!(nth(2n, ins1) === 5n)) &&
    al_truthy(xaBeX64SibRegsOkP(nth(2n, ins1), base)))) {
    const sum_2 = (xaIdxDisp(ins1) + (disp * sc));
    if ((!al_truthy(xaBeX64I32Fits(sum_2)))) {
      return null;
    } else if ((sum_2 === 0n)) {
      return [op1, nth(1n, ins1), nth(2n, ins1), base];
    } else {
      return [op1, nth(1n, ins1), nth(2n, ins1), base, sum_2];
    }
  } else if ((((op1 === 41n) || (op1 === 43n) || (op1 === 45n) || (op1 === 188n) || (op1 === 248n)) &&
    (nth(2n, ins1) === r) &&
    (!(nth(1n, ins1) === r)) &&
    (!(nth(3n, ins1) === r)) &&
    (!(nth(1n, ins1) === 5n)) &&
    al_truthy(xaBeX64SibRegsOkP(nth(1n, ins1), base)))) {
    const sum_2 = (xaIdxDisp(ins1) + (disp * sc));
    if ((!al_truthy(xaBeX64I32Fits(sum_2)))) {
      return null;
    } else if ((sum_2 === 0n)) {
      return [op1, nth(1n, ins1), base, nth(3n, ins1)];
    } else {
      return [op1, nth(1n, ins1), base, nth(3n, ins1), sum_2];
    }
  } else if (((op1 === 148n) &&
    (nth(3n, ins1) === r) &&
    (!(nth(2n, ins1) === r)) &&
    (!(nth(2n, ins1) === 5n)) &&
    al_truthy(xaBeX64SibRegsOkP(nth(2n, ins1), base)))) {
    const sum_2 = (nth(5n, ins1) + (disp * sc));
    if (al_truthy(xaBeX64I32Fits(sum_2))) {
      return [148n, nth(1n, ins1), nth(2n, ins1), base, nth(4n, ins1), sum_2];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Check whether a flag-free instruction `ins` touches (reads or writes) register `r` (for `setcc+cmovcc` collapse). */
export function xaBeX64LvTranspTouchesP(ins: unknown, r: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 4n:
    case 15n:
    case 16n:
    {
      return al_bool((nth(1n, ins) === r));
    }
    case 1n:
    case 2n:
    case 14n:
    case 38n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    {
      return (al_bool((nth(1n, ins) === r)) || al_bool((nth(2n, ins) === r)));
    }
    case 148n:
    {
      return (
        al_bool((nth(1n, ins) === r)) ||
        (al_bool((nth(2n, ins) === r)) || al_bool((nth(3n, ins) === r)))
      );
    }
    default:
    {
      return true;
    }
  }
}

/** Check whether `ins` is a pure flag-free GPR/load op safe to keep across `setcc+movzx+test+cmovcc` collapse. */
export function xaBeX64LvCmovTranspP(ins: unknown): unknown {
  switch (head(ins)) {
    case 1n:
    case 2n:
    case 4n:
    case 14n:
    case 15n:
    case 16n:
    case 38n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    case 148n:
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Scan up to `rem` flag-transparent instructions after `test r, r` to find a `(76 "e"|"ne" dst src)` with flags dead. */
export function xaBeX64LvFindCmovPost(xs: unknown, ls: unknown, rem: unknown, postAcc: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const x = head(xs);
    const lx = head(ls);
    const op = head(x);
    if (((op === 76n) &&
      (al_equal(nth(1n, x), "e") || al_equal(nth(1n, x), "ne")) &&
      ((lx & 65536n) === 0n))) {
      return [reverse(postAcc), x, lx, tail(xs), tail(ls)];
    } else if (((rem > 0n) && al_truthy(xaBeX64LvCmovTranspP(x)))) {
      return xaBeX64LvFindCmovPost(tail(xs), tail(ls), al_wrap((rem - 1n)), cons(x, postAcc));
    } else {
      return null;
    }
  }
}

/** Scan up to `rem` flag-transparent instructions (not touching `r`) after `movzx-rb r` to find `(28 r r)` + `cmovcc`. */
export function xaBeX64LvFindCmovPre(r: unknown, xs: unknown, ls: unknown, rem: unknown, preAcc: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const x = head(xs);
    const lx = head(ls);
    const op = head(x);
    if (((op === 28n) &&
      (nth(1n, x) === r) &&
      (nth(2n, x) === r) &&
      ((lx & al_wrap((1n << (r & 63n)))) === 0n))) {
      const post = xaBeX64LvFindCmovPost(tail(xs), tail(ls), 2n, null);
      if ((post === null)) {
        return null;
      } else {
        return cons(reverse(preAcc), post);
      }
    } else if (((rem > 0n) &&
      al_truthy(xaBeX64LvCmovTranspP(x)) &&
      (!(al_truthy(xaBeX64LvTranspTouchesP(x, r)))))) {
      return xaBeX64LvFindCmovPre(r, tail(xs), tail(ls), al_wrap((rem - 1n)), cons(x, preAcc));
    } else {
      return null;
    }
  }
}

/** Prepend a reversed list of rewritten instructions onto `(out . out-lives)` recomputing exact live-after masks. */
export function xaBeX64LvPrependRewritten(revXs: unknown, live: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  if ((revXs === null)) {
    return [live, out, outLives];
  } else {
    const x = head(revXs);
    const nl = xaBeX64LvStep(x, live, lblToBid, liveInM, callArityM, retMask);
    return xaBeX64LvPrependRewritten(tail(revXs), nl, cons(x, out), cons(live, outLives), lblToBid, liveInM, callArityM, retMask);
  }
}

/** Return the bitmask of GPRs read or written by a straight-line instruction allowed inside spill-cache promotion, or -1 if disallowed. */
export function xaBeX64LvScRwMask(ins: unknown, off: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 1n:
    case 22n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 28n:
    case 263n:
    case 37n:
    case 56n:
    case 77n:
    case 163n:
    {
      return (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))));
    }
    case 4n:
    case 10n:
    case 11n:
    case 12n:
    case 13n:
    case 15n:
    case 16n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 61n:
    case 62n:
    case 70n:
    case 141n:
    {
      return al_wrap((1n << (nth(1n, ins) & 63n)));
    }
    case 71n:
    {
      return al_wrap((1n << (nth(2n, ins) & 63n)));
    }
    case 150n:
    {
      return 0n;
    }
    case 2n:
    case 38n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    {
      return (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))));
    }
    case 14n:
    {
      if (((nth(2n, ins) === 5n) && (nth(3n, ins) < 0n))) {
        return -1n;
      } else {
        return (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))));
      }
    }
    case 3n:
    case 39n:
    case 136n:
    case 144n:
    {
      if (((nth(1n, ins) === 5n) &&
        (nth(2n, ins) <= al_wrap((off + 7n))) &&
        (nth(2n, ins) >= al_wrap((off - 7n))))) {
        return -1n;
      } else {
        return (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n))));
      }
    }
    case 142n:
    {
      if (((nth(1n, ins) === 5n) &&
        (nth(2n, ins) <= al_wrap((off + 7n))) &&
        (nth(2n, ins) >= al_wrap((off - 7n))))) {
        return -1n;
      } else {
        return al_wrap((1n << (nth(1n, ins) & 63n)));
      }
    }
    case 40n:
    case 42n:
    case 44n:
    case 187n:
    case 120n:
    case 246n:
    case 247n:
    {
      return (al_wrap((1n << (nth(1n, ins) & 63n))) | (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n)))));
    }
    case 196n:
    case 197n:
    case 210n:
    {
      return (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n))));
    }
    case 211n:
    {
      if (((nth(1n, ins) === 5n) || (nth(2n, ins) === 5n))) {
        return -1n;
      } else {
        return (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))));
      }
    }
    case 148n:
    {
      if (((nth(2n, ins) === 5n) && (nth(5n, ins) < 0n))) {
        return -1n;
      } else {
        return (al_wrap((1n << (nth(1n, ins) & 63n))) | (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n)))));
      }
    }
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 190n:
    case 248n:
    {
      if ((nth(1n, ins) === 5n)) {
        return -1n;
      } else {
        return (al_wrap((1n << (nth(1n, ins) & 63n))) | (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n)))));
      }
    }
    case 76n:
    {
      return (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n))));
    }
    case 140n:
    {
      return al_wrap((1n << (nth(2n, ins) & 63n)));
    }
    case 145n:
    {
      return (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n))));
    }
    default:
    {
      return -1n;
    }
  }
}

/** Pick a free caller-saved GPR from `(10 0 1 2 6 7 8 9)` not set in `busy-m`, preferring `pref` when eligible. */
export function xaBeX64LvPickFreeSc(pref: unknown, busyM: unknown, cands: unknown): unknown {
  if (((pref >= 0n) &&
    ((pref === 0n) ||
      (pref === 1n) ||
      (pref === 2n) ||
      (pref === 6n) ||
      (pref === 7n) ||
      (pref === 8n) ||
      (pref === 9n) ||
      (pref === 10n)) &&
    ((busyM & al_wrap((1n << (pref & 63n)))) === 0n))) {
    return pref;
  } else if ((cands === null)) {
    return -1n;
  } else if (((busyM & al_wrap((1n << (head(cands) & 63n)))) === 0n)) {
    return head(cands);
  } else {
    return xaBeX64LvPickFreeSc(-1n, busyM, tail(cands));
  }
}

/**
 * Scan up to `steps` straight-line instructions after `(3 5 off 11)` for a reload `(2 r_use 5 off)` where a free
 * caller-saved GPR can cache `[rbp+off]` in place of `r11`, avoiding the store-to-load reload stall.
 */
export function xaBeX64LvScFind(xs: unknown, ls: unknown, off: unknown, steps: unknown, busyM: unknown, midRev: unknown): unknown {
  if (((xs === null) || (steps <= 0n))) {
    return null;
  } else {
    const x = head(xs);
    const lx = head(ls);
    const xop = head(x);
    if (((xop === 2n) &&
      (nth(2n, x) === 5n) &&
      (nth(3n, x) === off) &&
      (!(nth(1n, x) === 4n)) &&
      (!(nth(1n, x) === 5n)))) {
      const rUse = nth(1n, x);
      const rf = xaBeX64LvPickFreeSc(rUse, busyM, [10n, 0n, 1n, 2n, 6n, 7n, 8n, 9n]);
      if ((rf < 0n)) {
        return null;
      } else {
        return [rf, rUse, midRev, lx, tail(xs), tail(ls)];
      }
    } else {
      const rw = xaBeX64LvScRwMask(x, off);
      if ((rw < 0n)) {
        return null;
      } else {
        return xaBeX64LvScFind(tail(xs), tail(ls), off, al_wrap((steps - 1n)), (busyM | (lx | rw)), cons(x, midRev));
      }
    }
  }
}

/**
 * Try Rule 5/5b/5c/6 when the next emitted instruction `o0` is a register move `(1 dst r)` with `r` dead in `l0`,
 * True when `ins` is the `movsxd dst, r11d` second half of a Wave 4A-3 caller-stack `raw-i32` load pair.
 */
// local
function xaBeX64LvStkI32P(ins: unknown, rem: unknown): unknown {
  return (
    pairp(ins) &&
    (
      al_bool((head(ins) === 145n)) &&
      (
        al_bool((nth(1n, ins) === 32n)) &&
        (
          al_bool((nth(3n, ins) === 11n)) &&
          (
            pairp(rem) &&
            (
              pairp(head(rem)) &&
              (
                al_bool((head(head(rem)) === 135n)) &&
                (
                  al_bool((nth(1n, head(rem)) === 11n)) &&
                  (
                    al_bool((nth(2n, head(rem)) === 5n)) &&
                    (numberp(nth(3n, head(rem))) && al_bool((nth(3n, head(rem)) >= 16n)))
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
 * True when any leaf-clone tagged `div`/`idiv` (`(65|66 rd (xa-div nm aloc bloc))`) within `steps` instructions of `xs`
 * names `(gpr . r)` as its AIR operand location, so copy-retargeting must not eliminate the write to `r`.
 */
// local
function xaBeX64LvDivTagUsesP(xs: unknown, r: unknown, steps: unknown): unknown {
  if (((xs === null) || (steps <= 0n))) {
    return null;
  } else {
    const x = head(xs);
    const op = head(x);
    if ((op === 50n)) {
      return xaBeX64LvDivTagUsesP(tail(xs), r, steps);
    } else if (((op === 0n) || (op === 7n) || (op === 8n))) {
      return null;
    } else if ((((op === 65n) || (op === 66n)) && pairp(tail(tail(x))))) {
      const tag = nth(2n, x);
      if ((pairp(tag) &&
        al_eq(head(tag), sym("xa-div")) &&
        (al_equal(nth(2n, tag), cons(sym("gpr"), r)) || al_equal(nth(3n, tag), cons(sym("gpr"), r))))) {
        return true;
      } else {
        return xaBeX64LvDivTagUsesP(tail(xs), r, al_wrap((steps - 1n)));
      }
    } else {
      return xaBeX64LvDivTagUsesP(tail(xs), r, al_wrap((steps - 1n)));
    }
  }
}

/** returning `(list next-rem nlive new-out new-lives)` or nil. */
export function xaBeX64LvTryMovNext(ins: unknown, op: unknown, rem: unknown, o0: unknown, l0: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  const dst = nth(1n, o0);
  const r = nth(2n, o0);
  if (((dst === r) ||
    (dst === 4n) ||
    (dst === 5n) ||
    (r === 4n) ||
    (r === 5n) ||
    (!((l0 & al_wrap((1n << (r & 63n)))) === 0n)) ||
    al_truthy(xaBeX64LvDivTagUsesP(tail(out), r, 12n)))) {
    return null;
  } else {
    const rw1 = (al_truthy(xaBeX64LvStkI32P(ins, rem)) ? null : xaBeX64LvRetargetProd(ins, r, dst, null));
    if ((!(rw1 === null))) {
      if (al_eq(rw1, sym("drop"))) {
        return [rem, l0, tail(out), tail(outLives)];
      } else {
        const nlive = xaBeX64LvStep(rw1, l0, lblToBid, liveInM, callArityM, retMask);
        return [rem, nlive, cons(rw1, tail(out)), cons(l0, tail(outLives))];
      }
    } else if ((((op === 23n) || (op === 25n) || (op === 26n) || (op === 27n) || (op === 37n)) &&
      (nth(1n, ins) === r) &&
      (nth(2n, ins) === dst))) {
      const nins = [op, dst, r];
      const nlive = xaBeX64LvStep(nins, l0, lblToBid, liveInM, callArityM, retMask);
      return [rem, nlive, cons(nins, tail(out)), cons(l0, tail(outLives))];
    } else if ((((op === 11n) || (op === 12n)) &&
      (nth(1n, ins) === r) &&
      ((l0 & 65536n) === 0n) &&
      (!(pairp(rem) && (head(head(rem)) === 15n) && (nth(1n, head(rem)) === r))) &&
      al_truthy((() => {
        const disp = ((op === 11n) ? nth(2n, ins) : al_wrap((0n - nth(2n, ins))));
        return xaBeX64I32Fits(disp);
      })()))) {
      const disp = ((op === 11n) ? nth(2n, ins) : al_wrap((0n - nth(2n, ins))));
      const nins = ((disp === 0n) ? [1n, dst, r] : [14n, dst, r, disp]);
      const nlive = xaBeX64LvStep(nins, l0, lblToBid, liveInM, callArityM, retMask);
      return [rem, nlive, cons(nins, tail(out)), cons(l0, tail(outLives))];
    } else if (((op === 23n) &&
      (nth(1n, ins) === r) &&
      ((l0 & 65536n) === 0n) &&
      al_truthy((() => {
        const s = nth(2n, ins);
        return (
          al_bool((!(s === 4n))) &&
          (al_bool((!(s === 5n))) && (al_bool((!((r & 7n) === 4n))) || al_bool((!((s & 7n) === 4n)))))
        );
      })()))) {
      const s = nth(2n, ins);
      const swp = al_bool(((s & 7n) === 4n));
      const nins = [148n, dst, (al_truthy(swp) ? s : r), (al_truthy(swp) ? r : s), 0n, 0n];
      const nlive = xaBeX64LvStep(nins, l0, lblToBid, liveInM, callArityM, retMask);
      return [rem, nlive, cons(nins, tail(out)), cons(l0, tail(outLives))];
    } else if (((op === 4n) || (op === 15n) || (op === 16n))) {
      return xaBeX64LvFoldConstSwap(ins, op, rem, o0, out, outLives, lblToBid, liveInM, callArityM, retMask);
    } else if (pairp(rem)) {
      const aluRw = xaBeX64LvRetargetRmw(ins, r, dst);
      if (((aluRw === null) || al_truthy(xaBeX64LvStkI32P(head(rem), tail(rem))))) {
        return null;
      } else {
        const prodRw = xaBeX64LvRetargetProd(head(rem), r, dst, null);
        if ((prodRw === null)) {
          return null;
        } else {
          const lMid = xaBeX64LvStep(aluRw, l0, lblToBid, liveInM, callArityM, retMask);
          if (al_eq(prodRw, sym("drop"))) {
            return [tail(rem), lMid, cons(aluRw, tail(out)), cons(l0, tail(outLives))];
          } else {
            const lPre = xaBeX64LvStep(prodRw, lMid, lblToBid, liveInM, callArityM, retMask);
            return [tail(rem), lPre, cons(prodRw, cons(aluRw, tail(out))), cons(lMid, cons(l0, tail(outLives)))];
          }
        }
      }
    } else {
      return null;
    }
  }
}

/** Destination GPR written by a retargetable single-def producer instruction, or -1 otherwise. */
// local
function xaBeX64LvProdDst(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 1n:
    case 2n:
    case 4n:
    case 14n:
    case 15n:
    case 16n:
    case 38n:
    case 40n:
    case 42n:
    case 44n:
    case 56n:
    case 69n:
    case 70n:
    case 77n:
    case 78n:
    case 80n:
    case 84n:
    case 93n:
    case 120n:
    case 132n:
    case 135n:
    case 139n:
    case 143n:
    case 148n:
    case 187n:
    case 189n:
    case 245n:
    case 246n:
    case 247n:
    case 261n:
    {
      return nth(1n, ins);
    }
    case 163n:
    {
      if ((nth(1n, ins) === nth(2n, ins))) {
        return nth(1n, ins);
      } else {
        return -1n;
      }
    }
    case 145n:
    {
      return nth(2n, ins);
    }
    default:
    {
      return -1n;
    }
  }
}

/**
 * Scan up to 3 independent straight-line ops past `ins` (producing `r`) for a terminal `(1 dst r)` with `r` dead,
 * retargeting `ins` in place without reordering loads/stores. Returns `(list nlive new-out new-lives)` or nil.
 */
// local
function xaBeX64LvRetargetScan(ins: unknown, r: unknown, xs: unknown, ls: unknown, touched: unknown, steps: unknown, midRev: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const x = head(xs);
    const lx = head(ls);
    if ((pairp(midRev) &&
      (head(x) === 1n) &&
      (nth(2n, x) === r) &&
      al_truthy((() => {
        const dst = nth(1n, x);
        return (
          al_bool((!(dst === r))) &&
          (
            al_bool((!(dst === 4n))) &&
            (
              al_bool((!(dst === 5n))) &&
              (
                al_bool(((lx & al_wrap((1n << (r & 63n)))) === 0n)) &&
                al_bool(((touched & (al_wrap((1n << (r & 63n))) | al_wrap((1n << (dst & 63n))))) === 0n))
              )
            )
          )
        );
      })()))) {
      const rw = xaBeX64LvRetargetProd(ins, r, nth(1n, x), null);
      if ((rw === null)) {
        return null;
      } else {
        const allRev = (al_eq(rw, sym("drop")) ? midRev : xaAppendFast(midRev, [rw]));
        return xaBeX64LvPrependRewritten(allRev, lx, tail(xs), tail(ls), lblToBid, liveInM, callArityM, retMask);
      }
    } else if ((steps <= 0n)) {
      return null;
    } else {
      const mw = xaBeX64LvStraightRwMask(x);
      if (((mw < 0n) || (!((mw & al_wrap((1n << (r & 63n)))) === 0n)))) {
        return null;
      } else {
        return xaBeX64LvRetargetScan(ins, r, tail(xs), tail(ls), (touched | mw), al_wrap((steps - 1n)), cons(x, midRev), lblToBid, liveInM, callArityM, retMask);
      }
    }
  }
}

/**
 * Try Rule 5d/7 (1-op add/sub->lea commute past `o0`, or in-place producer retarget across 1..3 independent ops),
 * returning `(list nlive new-out new-lives)` or nil.
 */
export function xaBeX64LvTryMovNext2(ins: unknown, op: unknown, rem: unknown, o0: unknown, o1: unknown, l1: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  const op0 = head(o0);
  const dst = (pairp(o1) ? nth(1n, o1) : -1n);
  const r = (pairp(o1) ? nth(2n, o1) : -1n);
  if ((pairp(o1) &&
    (head(o1) === 1n) &&
    (!(dst === r)) &&
    (!(dst === 4n)) &&
    (!(dst === 5n)) &&
    (!(r === 4n)) &&
    (!(r === 5n)) &&
    ((l1 & al_wrap((1n << (r & 63n)))) === 0n) &&
    ((op === 11n) || (op === 12n)) &&
    (nth(1n, ins) === r) &&
    (!(pairp(rem) && (head(head(rem)) === 15n) && (nth(1n, head(rem)) === r))) &&
    ((l1 & 65536n) === 0n) &&
    ((op0 === 1n) || (op0 === 2n) || (op0 === 4n) || (op0 === 14n)) &&
    (!(nth(1n, o0) === r)) &&
    (!(nth(1n, o0) === dst)) &&
    ((op0 === 4n) || (!(nth(2n, o0) === r))) &&
    al_truthy(xaBeX64I32Fits(((op === 11n) ? nth(2n, ins) : al_wrap((0n - nth(2n, ins)))))))) {
    const disp = ((op === 11n) ? nth(2n, ins) : al_wrap((0n - nth(2n, ins))));
    const nins = ((disp === 0n) ? [1n, dst, r] : [14n, dst, r, disp]);
    const lMid = xaBeX64LvStep(nins, l1, lblToBid, liveInM, callArityM, retMask);
    const nlive = xaBeX64LvStep(o0, lMid, lblToBid, liveInM, callArityM, retMask);
    return [nlive, cons(o0, cons(nins, tail(tail(out)))), cons(lMid, cons(l1, tail(tail(outLives))))];
  } else {
    const pr = xaBeX64LvProdDst(ins);
    if (((pr < 0n) || (pr === 4n) || (pr === 5n) || al_truthy(xaBeX64LvStkI32P(ins, rem)))) {
      return null;
    } else {
      return xaBeX64LvRetargetScan(ins, pr, out, outLives, 0n, 3n, null, lblToBid, liveInM, callArityM, retMask);
    }
  }
}

/** Return the 16-bit GPR read/write mask for a straight-line instruction with no implicit GPRs, or -1 otherwise. */
export function xaBeX64LvStraightRwMask(ins: unknown): unknown {
  switch (head(ins)) {
    case 1n:
    case 2n:
    case 14n:
    case 22n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 28n:
    case 263n:
    case 37n:
    case 38n:
    case 56n:
    case 69n:
    case 77n:
    case 78n:
    case 189n:
    case 135n:
    case 139n:
    case 143n:
    case 245n:
    case 261n:
    case 163n:
    {
      return (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))));
    }
    case 4n:
    case 10n:
    case 11n:
    case 12n:
    case 13n:
    case 15n:
    case 16n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 61n:
    case 62n:
    case 70n:
    case 80n:
    case 84n:
    case 93n:
    case 96n:
    case 98n:
    case 107n:
    case 115n:
    case 122n:
    case 128n:
    case 132n:
    case 137n:
    case 183n:
    case 138n:
    case 207n:
    case 141n:
    case 142n:
    case 151n:
    {
      return al_wrap((1n << (nth(1n, ins) & 63n)));
    }
    case 71n:
    case 79n:
    case 81n:
    case 92n:
    case 95n:
    case 97n:
    case 106n:
    case 111n:
    case 114n:
    case 121n:
    case 126n:
    case 127n:
    case 134n:
    case 140n:
    case 171n:
    {
      return al_wrap((1n << (nth(2n, ins) & 63n)));
    }
    case 3n:
    case 39n:
    case 136n:
    case 144n:
    {
      return (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n))));
    }
    case 40n:
    case 41n:
    case 42n:
    case 43n:
    case 44n:
    case 187n:
    case 45n:
    case 188n:
    case 190n:
    case 120n:
    case 148n:
    case 246n:
    case 247n:
    case 248n:
    {
      return (al_wrap((1n << (nth(1n, ins) & 63n))) | (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n)))));
    }
    case 196n:
    case 197n:
    case 210n:
    {
      return (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n))));
    }
    case 211n:
    {
      return (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))));
    }
    case 76n:
    case 145n:
    {
      return (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n))));
    }
    case 150n:
    {
      return 0n;
    }
    default:
    {
      return -1n;
    }
  }
}

/**
 * True when `(145 w r r)` is followed within `steps` straight-line instructions not touching `r` by an equal-or-narrower
 * store of `r` (not using `r` as base or index) after which `r` is dead in `ls`.
 */
// local
function xaBeX64LvDeadSextP(w: unknown, r: unknown, xs: unknown, ls: unknown, steps: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const x = head(xs);
    const lx = head(ls);
    const xop = head(x);
    const rbit = al_wrap((1n << (r & 63n)));
    if ((((xop === 39n) || ((xop === 144n) && (w >= 16n)) || ((xop === 136n) && (w >= 32n))) &&
      (nth(3n, x) === r) &&
      (!(nth(1n, x) === r)))) {
      return al_bool(((lx & rbit) === 0n));
    } else if ((((xop === 41n) || (((xop === 43n) || (xop === 248n)) && (w >= 32n))) &&
      (nth(3n, x) === r) &&
      (!(nth(1n, x) === r)) &&
      (!(nth(2n, x) === r)))) {
      return al_bool(((lx & rbit) === 0n));
    } else if ((steps <= 0n)) {
      return null;
    } else {
      const rw = xaBeX64LvStraightRwMask(x);
      if (((rw >= 0n) && ((rw & rbit) === 0n))) {
        return xaBeX64LvDeadSextP(w, r, tail(xs), tail(ls), al_wrap((steps - 1n)));
      } else {
        return null;
      }
    }
  }
}

/** Return the GPR tested against zero by `(28 r r)` or `(10 r 0)`, or -1 otherwise. */
// local
function xaBeX64LvNzTestReg(ins: unknown): unknown {
  const op = head(ins);
  if (((op === 28n) && (nth(1n, ins) === nth(2n, ins)))) {
    return nth(1n, ins);
  } else if (((op === 10n) && numberp(nth(2n, ins)) && (nth(2n, ins) === 0n))) {
    return nth(1n, ins);
  } else {
    return -1n;
  }
}

/** True when `(xs, ls)` begins with `mov $imm, r11; bsf/bsr dst, src; cmove dst, r11` with `src/dst != r11` and `r11` dead after `cmove`. */
// local
function xaBeX64LvCtzGuardMatchP(src: unknown, xs: unknown, ls: unknown): unknown {
  if (((src >= 0n) && (!(src === 11n)) && pairp(xs) && pairp(tail(xs)) && pairp(tail(tail(xs))))) {
    const x0 = nth(0n, xs);
    const x1 = nth(1n, xs);
    const x2 = nth(2n, xs);
    const l2 = nth(2n, ls);
    return (
      (head(x0) === 4n)
        ? (
          (nth(1n, x0) === 11n)
            ? (
              ((head(x1) === 78n) || (head(x1) === 139n))
                ? (
                  (nth(2n, x1) === src)
                    ? (() => {
                      const dst = nth(1n, x1);
                      return (
                        al_bool((!(dst === 11n))) &&
                        (
                          al_bool((head(x2) === 76n)) &&
                          (
                            al_equal(nth(1n, x2), "e") &&
                            (
                              al_bool((nth(2n, x2) === dst)) &&
                              (al_bool((nth(3n, x2) === 11n)) && al_bool(((l2 & 2048n) === 0n)))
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
        : null
    );
  } else {
    return null;
  }
}

/** Drop redundant `mov $imm, r11; ...; cmove dst, r11` around `bsf`/`bsr` immediately after `test/cmp src, 0; je lbl`. */
// local
function xaBeX64LvRwNzCtz(ins: unknown, rem: unknown, o0: unknown, o0Op: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  const src = xaBeX64LvNzTestReg(ins);
  if (((src >= 0n) &&
    ((o0Op === 5n) || (o0Op === 6n)) &&
    al_equal(nth(1n, o0), "e") &&
    al_truthy(xaBeX64LvCtzGuardMatchP(src, tail(out), tail(outLives))))) {
    const o2 = nth(2n, out);
    const l3 = nth(3n, outLives);
    const tailO = tail(tail(tail(tail(out))));
    const tailL = tail(tail(tail(tail(outLives))));
    const l0New = xaBeX64LvStep(o2, l3, lblToBid, liveInM, callArityM, retMask);
    const lIns = xaBeX64LvStep(o0, l0New, lblToBid, liveInM, callArityM, retMask);
    const nlive = xaBeX64LvStep(ins, lIns, lblToBid, liveInM, callArityM, retMask);
    return [rem, nlive, cons(ins, cons(o0, cons(o2, tailO))), cons(lIns, cons(l0New, cons(l3, tailL)))];
  } else {
    return null;
  }
}

/** Finalize a rewritten block, stripping a leading `mov $imm, r11; ...; cmove dst, r11` when `nz-r` is proven non-zero on entry. */
// local
function xaBeX64LvFinishBlk(nzR: unknown, out: unknown, outLives: unknown): unknown {
  if (al_truthy(xaBeX64LvCtzGuardMatchP(nzR, out, outLives))) {
    return cons(nth(1n, out), tail(tail(tail(out))));
  } else {
    return out;
  }
}

/** Live-in mask of local jump target `lbl`, or -1 when it is not a block of this function or liveness is unsolved. */
export function xaBeX64LvTgtIn(lbl: unknown, lblToBid: unknown, liveInM: unknown): unknown {
  const tbid = (((liveInM === null) || (lblToBid === null)) ? null : (lblToBid.get(lbl) ?? null));
  if ((tbid === null)) {
    return -1n;
  } else {
    const v = xaBeX64LvGet(liveInM, tbid);
    if ((v === null)) {
      return 0n;
    } else {
      return v;
    }
  }
}

/** True when RFLAGS (bit 65536) is dead at jump target `lbl` (local block or external non-local ABI/trap label). */
export function xaBeX64LvTgtFlDeadP(lbl: unknown, lblToBid: unknown, liveInM: unknown): unknown {
  const tin = xaBeX64LvTgtIn(lbl, lblToBid, liveInM);
  if ((tin >= 0n)) {
    return al_bool(((tin & 65536n) === 0n));
  } else {
    return al_bool((!al_truthy(xaBeX64PeepLocalLblP(lbl))));
  }
}

/**
 * True when flags consumer `o0` (jcc, setcc or cmovcc) reads only ZF or SF (`e`, `ne`, `s`, `ns`) and RFLAGS is dead
 * after it on every path (`l0` = live after `o0`; a jcc needs a local or external target whose live-in lacks RFLAGS).
 */
// local
function xaBeX64LvZsUseP(o0: unknown, l0: unknown, lblToBid: unknown, liveInM: unknown): unknown {
  return (
    ((l0 & 65536n) === 0n)
      ? (
        al_truthy((() => {
          const cc = nth(1n, o0);
          return (al_equal(cc, "e") || (al_equal(cc, "ne") || (al_equal(cc, "s") || al_equal(cc, "ns"))));
        })())
          ? (() => {
            switch (head(o0)) {
              case 5n:
              case 6n:
              {
                return xaBeX64LvTgtFlDeadP(nth(2n, o0), lblToBid, liveInM);
              }
              case 76n:
              case 140n:
              {
                return true;
              }
              default:
              {
                return null;
              }
            }
          })()
          : null
      )
      : null
  );
}

/**
 * True when `p` leaves ZF and SF exactly as `test r, r` on its 64-bit result in `r` would: add, sub, and, or, xor, neg,
 * or a shift by a count that is nonzero mod 64 (a zero count leaves RFLAGS untouched). Immediate forms with a zero
 * operand are excluded because the assembler peepholes may delete them; `imul` leaves ZF and SF undefined.
 */
// local
function xaBeX64LvZsSrcP(p: unknown, r: unknown): unknown {
  return (
    pairp(p)
      ? (() => {
        switch (head(p)) {
          case 23n:
          case 24n:
          case 25n:
          case 26n:
          case 27n:
          case 61n:
          {
            return al_bool((nth(1n, p) === r));
          }
          case 11n:
          case 12n:
          case 31n:
          case 32n:
          case 33n:
          {
            return (al_bool((nth(1n, p) === r)) && (numberp(nth(2n, p)) && al_bool((!(al_equal(nth(2n, p), 0n))))));
          }
          case 34n:
          case 35n:
          case 36n:
          {
            return (
              al_bool((nth(1n, p) === r)) &&
              (numberp(nth(2n, p)) && al_bool((!((nth(2n, p) & 63n) === 0n))))
            );
          }
          default:
          {
            return null;
          }
        }
      })()
      : null
  );
}

/**
 * `shr t, 63` (after an optional `mov t, r`) right before `test t, t` whose jcc `o0` reads ZF only: when `t` is dead
 * after the jcc on both paths, returns `(cons src rest)` (the register whose sign bit the jcc can test directly and the
 * instructions before the idiom), else nil.
 */
// local
function xaBeX64LvSignSrc(tr: unknown, rem: unknown, o0: unknown, l0: unknown, lblToBid: unknown, liveInM: unknown): unknown {
  const p = head(rem);
  if ((((head(o0) === 5n) || (head(o0) === 6n)) &&
    (al_equal(nth(1n, o0), "e") || al_equal(nth(1n, o0), "ne")) &&
    (head(p) === 35n) &&
    (nth(1n, p) === tr) &&
    al_equal(nth(2n, p), 63n) &&
    ((l0 & al_wrap((1n << (tr & 63n)))) === 0n) &&
    ((xaBeX64LvTgtIn(nth(2n, o0), lblToBid, liveInM) & al_wrap((1n << (tr & 63n)))) === 0n))) {
    const q = (pairp(tail(rem)) ? nth(1n, rem) : null);
    if ((pairp(q) &&
      (head(q) === 1n) &&
      (nth(1n, q) === tr) &&
      (!(nth(2n, q) === tr)) &&
      (!(nth(2n, q) === 4n)) &&
      (!(nth(2n, q) === 5n)))) {
      return cons(nth(2n, q), tail(tail(rem)));
    } else {
      return cons(tr, tail(rem));
    }
  } else {
    return null;
  }
}

/**
 * Zero-test elision at `ins` = `test r, r` / `cmp r, 0` feeding only the ZF/SF consumer `o0`: the test vanishes when
 * the instruction before it already set ZF and SF from `r`, and `mov t, r; shr t, 63; test t, t; jne/je L` with `t`
 * dead becomes `test r, r; js/jns L`. Returns the rewrite continuation `(rem live out out-lives)` or nil.
 */
// local
function xaBeX64LvRwTestElide(ins: unknown, rem: unknown, live: unknown, o0: unknown, l0: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  const r = xaBeX64LvNzTestReg(ins);
  if (((r < 0n) ||
    (r === 4n) ||
    (r === 5n) ||
    (!pairp(rem)) ||
    (!(al_truthy(xaBeX64LvZsUseP(o0, l0, lblToBid, liveInM)))))) {
    return null;
  } else {
    const sg = xaBeX64LvSignSrc(r, rem, o0, l0, lblToBid, liveInM);
    if ((!(sg === null))) {
      const nt = [28n, head(sg), head(sg)];
      const nj = [head(o0), (al_equal(nth(1n, o0), "ne") ? "s" : "ns"), nth(2n, o0)];
      const lj = xaBeX64LvStep(nj, l0, lblToBid, liveInM, callArityM, retMask);
      return [
        tail(sg),
        xaBeX64LvStep(nt, lj, lblToBid, liveInM, callArityM, retMask),
        cons(nt, cons(nj, tail(out))),
        cons(lj, cons(l0, tail(outLives)))
      ];
    } else if (al_truthy(xaBeX64LvZsSrcP(head(rem), r))) {
      return [rem, live, out, outLives];
    } else {
      return null;
    }
  }
}

/** Zero-test rewrites at `ins` = `test r, r` / `cmp r, 0`: the guarded `bsf`/`bsr` cleanup, else zero-test elision. */
// local
function xaBeX64LvRwTest(ins: unknown, rem: unknown, live: unknown, o0: unknown, l0: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  const h = xaBeX64LvRwNzCtz(ins, rem, o0, head(o0), out, outLives, lblToBid, liveInM, callArityM, retMask);
  if ((h === null)) {
    return xaBeX64LvRwTestElide(ins, rem, live, o0, l0, out, outLives, lblToBid, liveInM, callArityM, retMask);
  } else {
    return h;
  }
}

/** Merge label `lbl`'s incoming non-zero register provenance (`r >= 0` or `-1` for mixed/poisoned) into `m`. */
// local
function xaBeX64LvNzLblMerge(m: unknown, lbl: unknown, r: unknown): unknown {
  const cur = (m.get(lbl) ?? null);
  if ((cur === null)) {
    return mapPut(m, lbl, r);
  } else if ((cur === r)) {
    return m;
  } else {
    return mapPut(m, lbl, -1n);
  }
}

/**
 * Scan one block's reversed instructions for `test/cmp r, 0; jne lbl` provenance, poisoning all other label uses;
 * returns `nil` if an indirect `jmp-r` (op 60) is present.
 */
// local
function xaBeX64LvNzScanRev(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const rest = tail(xs);
    switch (op) {
      case 60n:
      {
        return null;
      }
      case 5n:
      case 6n:
      {
        const r = ((al_equal(nth(1n, ins), "ne") && pairp(rest)) ? xaBeX64LvNzTestReg(head(rest)) : -1n);
        return xaBeX64LvNzScanRev(rest, xaBeX64LvNzLblMerge(m, nth(2n, ins), r));
      }
      case 7n:
      case 8n:
      case 9n:
      case 17n:
      case 47n:
      {
        return xaBeX64LvNzScanRev(rest, mapPut(m, nth(1n, ins), -1n));
      }
      case 15n:
      case 16n:
      case 180n:
      {
        return xaBeX64LvNzScanRev(rest, mapPut(m, nth(2n, ins), -1n));
      }
      default:
      {
        return xaBeX64LvNzScanRev(rest, m);
      }
    }
  }
}

/** Build a map from local labels to a GPR guaranteed non-zero on every incoming edge, or `nil` if indirect jumps exist. */
// local
function xaBeX64LvNzLbls(blks: unknown, i: unknown, nb: unknown, m: unknown): unknown {
  if ((i >= nb)) {
    return m;
  } else {
    const m1 = xaBeX64LvNzScanRev(al_vec_ref(al_vec_ref(blks, i), 2n), m);
    if ((m1 === null)) {
      return null;
    } else {
      return xaBeX64LvNzLbls(blks, al_wrap((i + 1n)), nb, m1);
    }
  }
}

/** Per-opcode backward liveness folds for `xa-be-x64-lv-rewrite-blk`, falling through to `xa-be-x64-lv-rw-extra`. */
// local
function xaBeX64LvRwOp(ins: unknown, op: unknown, rem: unknown, live: unknown, o0: unknown, o0Op: unknown, l0: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown, localSlotM: unknown): unknown {
  const hit = (() => {
    switch (op) {
      case 10n:
      case 28n:
      {
        return xaBeX64LvRwTest(ins, rem, live, o0, l0, out, outLives, lblToBid, liveInM, callArityM, retMask);
      }
      case 140n:
      {
        return xaBeX64LvRwSetcc(ins, rem, o0, out, outLives, lblToBid, liveInM, callArityM, retMask);
      }
      case 38n:
      case 40n:
      case 135n:
      case 42n:
      {
        const r = nth(1n, ins);
        if (((op === 42n) &&
          (o0Op === 145n) &&
          (nth(1n, o0) === 32n) &&
          (nth(3n, o0) === r) &&
          ((nth(2n, o0) === r) || ((l0 & al_wrap((1n << (r & 63n)))) === 0n)))) {
          const nd = nth(2n, o0);
          const nins = (
            pairp(tail(tail(tail(tail(ins)))))
              ? [120n, nd, nth(2n, ins), nth(3n, ins), nth(4n, ins)]
              : [120n, nd, nth(2n, ins), nth(3n, ins)]
          );
          return [
            rem,
            xaBeX64LvStep(nins, l0, lblToBid, liveInM, callArityM, retMask),
            cons(nins, tail(out)),
            cons(l0, tail(outLives))
          ];
        } else if (((o0Op === 34n) &&
          (nth(1n, o0) === r) &&
          (!(r === 4n)) &&
          (!(r === 5n)) &&
          numberp(nth(2n, o0)) &&
          (nth(2n, o0) >= 1n) &&
          (nth(2n, o0) <= 3n))) {
          const k = nth(2n, o0);
          const ch = xaBeX64LvShlCmpChain(
            r,
            k,
            al_wrap((al_wrap((1n << (k & 63n))) - 1n)),
            tail(out),
            tail(outLives),
            lblToBid,
            liveInM,
            8n,
            null
          );
          if ((ch === null)) {
            return null;
          } else {
            const res = xaBeX64LvPrependRewritten(xaAppendFast(nth(0n, ch), [ins]), nth(1n, ch), nth(2n, ch), nth(3n, ch), lblToBid, liveInM, callArityM, retMask);
            return [rem, nth(0n, res), nth(1n, res), nth(2n, res)];
          }
        } else {
          return null;
        }
      }
      case 15n:
      {
        const r = nth(1n, ins);
        if ((((l0 & al_wrap((1n << (r & 63n)))) === 0n) &&
          (((o0Op === 2n) && (nth(2n, o0) === r) && (nth(3n, o0) === 0n)) ||
            ((o0Op === 3n) &&
              (nth(1n, o0) === r) &&
              (nth(2n, o0) === 0n) &&
              (!(nth(3n, o0) === r)) &&
              (!(nth(3n, o0) === 11n)) &&
              ((l0 & 2048n) === 0n))))) {
          const lbl = nth(2n, ins);
          const nins = ((o0Op === 2n) ? [16n, nth(1n, o0), lbl] : [17n, lbl, nth(3n, o0)]);
          const nlive = xaBeX64LvStep(nins, l0, lblToBid, liveInM, callArityM, retMask);
          return [rem, nlive, cons(nins, tail(out)), cons(l0, tail(outLives))];
        } else {
          return null;
        }
      }
      case 11n:
      case 12n:
      {
        const d = nth(1n, ins);
        const dp = ((op === 11n) ? nth(2n, ins) : al_wrap((0n - nth(2n, ins))));
        if (((o0Op === 23n) &&
          (nth(1n, o0) === d) &&
          (!(d === 4n)) &&
          (!(d === 5n)) &&
          al_truthy((() => {
            const s = nth(2n, o0);
            return (al_bool((!(s === d))) && (al_bool((!(s === 4n))) && al_bool((!(s === 5n)))));
          })()) &&
          ((l0 & 65536n) === 0n) &&
          al_truthy(xaBeX64I32Fits(dp)))) {
          const f = [148n, d, d, nth(2n, o0), 0n, dp];
          return [
            rem,
            xaBeX64LvStep(f, l0, lblToBid, liveInM, callArityM, retMask),
            cons(f, tail(out)),
            cons(l0, tail(outLives))
          ];
        } else {
          return null;
        }
      }
      case 14n:
      {
        return xaBeX64LvRwLea(ins, rem, o0, o0Op, l0, out, outLives, lblToBid, liveInM, callArityM, retMask);
      }
      case 23n:
      {
        const f = xaBeX64LvFoldAddSib(nth(1n, ins), nth(2n, ins), o0, l0);
        if ((f === null)) {
          return null;
        } else {
          return [
            rem,
            xaBeX64LvStep(f, l0, lblToBid, liveInM, callArityM, retMask),
            cons(f, tail(out)),
            cons(l0, tail(outLives))
          ];
        }
      }
      case 34n:
      {
        const f = xaBeX64LvFoldShlAdd(nth(1n, ins), nth(2n, ins), o0, l0);
        if ((f === null)) {
          return null;
        } else {
          return [
            rem,
            xaBeX64LvStep(f, l0, lblToBid, liveInM, callArityM, retMask),
            cons(f, tail(out)),
            cons(l0, tail(outLives))
          ];
        }
      }
      case 148n:
      {
        const f = xaBeX64LvFoldLeasib(ins, o0, l0);
        if ((f === null)) {
          return null;
        } else {
          return [
            rem,
            xaBeX64LvStep(f, l0, lblToBid, liveInM, callArityM, retMask),
            cons(f, tail(out)),
            cons(l0, tail(outLives))
          ];
        }
      }
      case 1n:
      {
        return xaBeX64LvRwMov(ins, rem, o0, o0Op, l0, out, outLives, lblToBid, liveInM, callArityM, retMask);
      }
      default:
      {
        return null;
      }
    }
  })();
  if ((!(hit === null))) {
    return hit;
  } else {
    return xaBeX64LvRwExtra(
      ins,
      op,
      rem,
      o0,
      o0Op,
      l0,
      out,
      outLives,
      lblToBid,
      liveInM,
      callArityM,
      retMask,
      localSlotM
    );
  }
}

/**
 * Rewrite one basic block backwards using exact 17-bit liveness (`out-lives` parallels `out`, holding the exact
 * live-after mask of each instruction in `out`): dead-def deletion, zero-idiom `xor32`, dead-dst `and->test`,
 * `setcc+movzx+test+jcc/cmovcc` collapse, zero-test elision, `lea`/`add`/`shl`/`lea-sib` SIB folding, multi-cmp
 * `movzx/movl+shl+cmp` elision, spill-cache promotion, emergency-scratch elimination, and producer-to-copy retargeting.
 */
export function xaBeX64LvRewriteBlk(revInsts: unknown, live: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown, safeSlotMin: unknown, nzR: unknown, localSlotM: unknown): unknown {
  if ((revInsts === null)) {
    return xaBeX64LvFinishBlk(nzR, out, outLives);
  } else {
    const ins0 = head(revInsts);
    const rem = tail(revInsts);
    const op0In = head(ins0);
    const ins = (((op0In === 4n) && al_equal(nth(2n, ins0), 0n) && ((live & 65536n) === 0n)) ? [163n, nth(1n, ins0), nth(1n, ins0)] : (((op0In === 31n) &&
      al_truthy((() => {
        const r = nth(1n, ins0);
        const imm = nth(2n, ins0);
        return (
          (!(r === 4n))
            ? (
              (!(r === 5n))
                ? (
                  al_truthy((((imm >= 0n) && (imm <= 127n)) ? true : ((!(r === 0n)) ? xaBeX64I32Fits(imm) : null)))
                    ? (al_bool(((live & al_wrap((1n << (r & 63n)))) === 0n)) && al_bool((!((live & 65536n) === 0n))))
                    : null
                )
                : null
            )
            : null
        );
      })())) ? [13n, nth(1n, ins0), nth(2n, ins0)] : (((op0In === 26n) &&
      (!(nth(1n, ins0) === 4n)) &&
      (!(nth(1n, ins0) === 5n)) &&
      ((live & al_wrap((1n << (nth(1n, ins0) & 63n)))) === 0n) &&
      (!((live & 65536n) === 0n))) ? [28n, nth(1n, ins0), nth(2n, ins0)] : (((op0In === 77n) &&
      ((live & 65536n) === 0n) &&
      al_truthy((() => {
        const d = nth(1n, ins0);
        const s = nth(2n, ins0);
        return (
          al_bool((!(d === 4n))) &&
          (
            al_bool((!(d === 5n))) &&
            (
              al_bool((!(s === 4n))) &&
              (
                al_bool((!(s === 5n))) &&
                (al_bool((!((s & 7n) === 4n))) && al_bool((xaBeX64MulLeaSc(nth(3n, ins0)) > 0n)))
              )
            )
          )
        );
      })())) ? [148n, nth(1n, ins0), nth(2n, ins0), nth(2n, ins0), xaBeX64MulLeaSc(nth(3n, ins0)), 0n] : ins0))));
    const op = head(ins);
    if (((al_truthy(xaBeX64LvDeadDefP(ins, live)) && (!(al_truthy(xaBeX64LvStkI32P(ins, rem))))) ||
      ((op === 3n) &&
        (!(localSlotM === null)) &&
        (nth(1n, ins) === 5n) &&
        localSlotM.has(nth(2n, ins)) &&
        al_truthy(xaBeX64LvLocalSlotDeadP(out, nth(2n, ins)))) ||
      ((op === 145n) &&
        (nth(2n, ins) === nth(3n, ins)) &&
        al_truthy((() => {
          const w = nth(1n, ins);
          return (
            ((w === 8n) || (w === 16n) || (w === 32n))
              ? xaBeX64LvDeadSextP(w, nth(2n, ins), out, outLives, 8n)
              : null
          );
        })())))) {
      return xaBeX64LvRewriteBlk(rem, live, out, outLives, lblToBid, liveInM, callArityM, retMask, safeSlotMin, nzR, localSlotM);
    } else if ((out === null)) {
      const nlive = xaBeX64LvStep(ins, live, lblToBid, liveInM, callArityM, retMask);
      return xaBeX64LvRewriteBlk(rem, nlive, cons(ins, out), cons(live, outLives), lblToBid, liveInM, callArityM, retMask, safeSlotMin, nzR, localSlotM);
    } else {
      const o0 = head(out);
      const o0Op = head(o0);
      const l0 = head(outLives);
      const resSp = (
        ((o0Op === 3n) &&
          (!(safeSlotMin === null)) &&
          (nth(1n, o0) === 5n) &&
          (nth(3n, o0) === 11n) &&
          (nth(2n, o0) < 0n) &&
          (nth(2n, o0) >= safeSlotMin) &&
          ((l0 & 2048n) === 0n) &&
          (!((op === 2n) && (nth(2n, ins) === 5n) && (nth(3n, ins) >= 16n))) &&
          (!(xaBeX64LvRetargetProd(ins, 11n, 10n, true) === null)))
          ? xaBeX64LvScFind(tail(out), tail(outLives), nth(2n, o0), 6n, l0, null)
          : null
      );
      if ((!(resSp === null))) {
        const off = nth(2n, o0);
        const rf = nth(0n, resSp);
        const rUse = nth(1n, resSp);
        const midRev = nth(2n, resSp);
        const lLd = nth(3n, resSp);
        const tailO = nth(4n, resSp);
        const tailL = nth(5n, resSp);
        const insRw = xaBeX64LvRetargetProd(ins, 11n, rf, true);
        const o0Rw = [3n, 5n, off, rf];
        const preRev = ((rf === rUse) ? midRev : cons([1n, rUse, rf], midRev));
        const allRev = (() => {
          const w0 = xaAppendFast(preRev, [o0Rw]);
          if (al_eq(insRw, sym("drop"))) {
            return w0;
          } else {
            return xaAppendFast(w0, [insRw]);
          }
        })();
        const res = xaBeX64LvPrependRewritten(allRev, lLd, tailO, tailL, lblToBid, liveInM, callArityM, retMask);
        return xaBeX64LvRewriteBlk(rem, nth(0n, res), nth(1n, res), nth(2n, res), lblToBid, liveInM, callArityM, retMask, safeSlotMin, nzR, localSlotM);
      } else {
        const opHit = xaBeX64LvRwOp(ins, op, rem, live, o0, o0Op, l0, out, outLives, lblToBid, liveInM, callArityM, retMask, localSlotM);
        if ((!(opHit === null))) {
          return xaBeX64LvRewriteBlk(nth(0n, opHit), nth(1n, opHit), nth(2n, opHit), nth(3n, opHit), lblToBid, liveInM, callArityM, retMask, safeSlotMin, nzR, localSlotM);
        } else {
          const mv1 = (
            (o0Op === 1n)
              ? xaBeX64LvTryMovNext(ins, op, rem, o0, l0, out, outLives, lblToBid, liveInM, callArityM, retMask)
              : null
          );
          if ((!(mv1 === null))) {
            return xaBeX64LvRewriteBlk(nth(0n, mv1), nth(1n, mv1), nth(2n, mv1), nth(3n, mv1), lblToBid, liveInM, callArityM, retMask, safeSlotMin, nzR, localSlotM);
          } else {
            const mv2 = (
              pairp(tail(out))
                ? xaBeX64LvTryMovNext2(ins, op, rem, o0, nth(1n, out), nth(1n, outLives), out, outLives, lblToBid, liveInM, callArityM, retMask)
                : null
            );
            if ((!(mv2 === null))) {
              return xaBeX64LvRewriteBlk(rem, nth(0n, mv2), nth(1n, mv2), nth(2n, mv2), lblToBid, liveInM, callArityM, retMask, safeSlotMin, nzR, localSlotM);
            } else {
              const nlive = (
                ((op === 140n) && (o0Op === 141n) && (nth(1n, o0) === nth(2n, ins)))
                  ? ((l0 & (131071n ^ al_wrap((1n << (nth(2n, ins) & 63n))))) | 65536n)
                  : xaBeX64LvStep(ins, live, lblToBid, liveInM, callArityM, retMask)
              );
              return xaBeX64LvRewriteBlk(rem, nlive, cons(ins, out), cons(live, outLives), lblToBid, liveInM, callArityM, retMask, safeSlotMin, nzR, localSlotM);
            }
          }
        }
      }
    }
  }
}

/**
 * Setcc-after-movzx-rb peephole: when the current `setcc r` is followed by a `movzx r, r` and a test/jcc on r,
 * collapse into a direct `jcc` (materializing fallthrough constant 0/1 after `jcc` when `r` is dead at target for
 * macro-fusion, or propagating through a subsequent `cmov`).
 */
export function xaBeX64LvRwSetcc(ins: unknown, rem: unknown, o0: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  if (((head(o0) === 141n) && (nth(1n, o0) === nth(2n, ins)))) {
    const r = nth(2n, ins);
    if ((pairp(tail(out)) &&
      pairp(tail(tail(out))) &&
      al_truthy((() => {
        const o1 = nth(1n, out);
        const o2 = nth(2n, out);
        const l2 = nth(2n, outLives);
        return (
          (((head(o1) === 28n) && (nth(1n, o1) === r) && (nth(2n, o1) === r)) ||
            ((head(o1) === 10n) && (nth(1n, o1) === r) && al_equal(nth(2n, o1), 0n)))
            ? (
              ((head(o2) === 5n) || (head(o2) === 6n))
                ? (
                  (al_equal(nth(1n, o2), "e") || al_equal(nth(1n, o2), "ne"))
                    ? (
                      al_truthy((al_equal(nth(1n, o2), "ne") ? true : xaBeX64InvertibleCcP(nth(1n, ins))))
                        ? (((l2 & 65536n) === 0n) ? xaBeX64LvTgtFlDeadP(nth(2n, o2), lblToBid, liveInM) : null)
                        : null
                    )
                    : null
                )
                : null
            )
            : null
        );
      })()))) {
      const o2 = nth(2n, out);
      const l1 = nth(1n, outLives);
      const l2 = nth(2n, outLives);
      const cc = nth(1n, ins);
      const effCc = (al_equal(nth(1n, o2), "e") ? xaBeX64InvertCc(cc) : cc);
      const njcc = [head(o2), effCc, nth(2n, o2)];
      const tailO = tail(tail(tail(out)));
      const tailL = tail(tail(tail(outLives)));
      const tin = xaBeX64LvTgtIn(nth(2n, o2), lblToBid, liveInM);
      if (((l1 & al_wrap((1n << (r & 63n)))) === 0n)) {
        const nlive = xaBeX64LvStep(njcc, l2, lblToBid, liveInM, callArityM, retMask);
        return [rem, nlive, cons(njcc, tailO), cons(l2, tailL)];
      } else if (((tin >= 0n) && ((tin & al_wrap((1n << (r & 63n)))) === 0n) && (!(r === 4n)) && (!(r === 5n)))) {
        const fv = (al_equal(nth(1n, o2), "e") ? 1n : 0n);
        const mi = (((fv === 0n) && ((l2 & 65536n) === 0n)) ? [163n, r, r] : [4n, r, fv]);
        const lm = xaBeX64LvStep(mi, l2, lblToBid, liveInM, callArityM, retMask);
        const nlive = xaBeX64LvStep(njcc, lm, lblToBid, liveInM, callArityM, retMask);
        return [rem, nlive, cons(njcc, cons(mi, tailO)), cons(lm, cons(l2, tailL))];
      } else {
        const lj = xaBeX64LvStep(njcc, l2, lblToBid, liveInM, callArityM, retMask);
        const lzx = xaBeX64LvStep(o0, lj, lblToBid, liveInM, callArityM, retMask);
        const nlive = ((lj & (131071n ^ al_wrap((1n << (r & 63n))))) | 65536n);
        return [rem, nlive, cons(ins, cons(o0, cons(njcc, tailO))), cons(lzx, cons(lj, cons(l2, tailL)))];
      }
    } else {
      const ex = xaBeX64LvRwSetccExtra(ins, rem, o0, out, outLives, lblToBid, liveInM, callArityM, retMask);
      if ((!(ex === null))) {
        return ex;
      } else {
        const m = xaBeX64LvFindCmovPre(r, tail(out), tail(outLives), 2n, null);
        if (((m === null) ||
          (al_equal(nth(1n, nth(2n, m)), "e") && (!(al_truthy(xaBeX64InvertibleCcP(nth(1n, ins)))))))) {
          return null;
        } else {
          const preTs = nth(0n, m);
          const postTs = nth(1n, m);
          const cmov = nth(2n, m);
          const lCmov = nth(3n, m);
          const tailO = nth(4n, m);
          const tailL = nth(5n, m);
          const effCc = (al_equal(nth(1n, cmov), "e") ? xaBeX64InvertCc(nth(1n, ins)) : nth(1n, ins));
          const cmovRw = [76n, effCc, nth(2n, cmov), nth(3n, cmov)];
          const revSeq = cons(cmovRw, xaAppendFast(reverse(postTs), reverse(preTs)));
          const res = xaBeX64LvPrependRewritten(revSeq, lCmov, tailO, tailL, lblToBid, liveInM, callArityM, retMask);
          return [rem, nth(0n, res), nth(1n, res), nth(2n, res)];
        }
      }
    }
  } else {
    return null;
  }
}

/** True when `o0` unconditionally overwrites `r` after reading it (so `mov r, s` can substitute `s` even if `r` is live). */
// local
function xaBeX64LvMovOvwP(o0: unknown, o0Op: unknown, r: unknown): unknown {
  switch (o0Op) {
    case 2n:
    case 14n:
    case 38n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    case 40n:
    case 42n:
    case 44n:
    case 120n:
    case 148n:
    case 187n:
    case 246n:
    case 247n:
    case 56n:
    case 69n:
    case 77n:
    case 189n:
    {
      return al_bool((nth(1n, o0) === r));
    }
    case 145n:
    {
      return al_bool((nth(2n, o0) === r));
    }
    default:
    {
      return null;
    }
  }
}

/**
 * `mov r, s` peephole: fold `and r,m; cmp r,k; jcc` into `test s,m; jcc` (for k=0 or single-bit k=m) or
 * `lea r,[s-k]; test r,m; jcc`, and substitute source `s` into `o0` when `r` dies or `o0` overwrites `r`.
 */
export function xaBeX64LvRwMov(ins: unknown, rem: unknown, o0: unknown, o0Op: unknown, l0: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  const r = nth(1n, ins);
  const s = nth(2n, ins);
  if (((!(r === s)) &&
    (!(r === 4n)) &&
    (!(r === 5n)) &&
    (!(s === 4n)) &&
    (!(s === 5n)) &&
    (o0Op === 31n) &&
    (nth(1n, o0) === r) &&
    numberp(nth(2n, o0)) &&
    pairp(tail(out)) &&
    pairp(tail(tail(out))) &&
    al_truthy((() => {
      const o1 = nth(1n, out);
      const o2 = nth(2n, out);
      const l1 = nth(1n, outLives);
      const l2 = nth(2n, outLives);
      return (
        (head(o1) === 10n)
          ? (
            (nth(1n, o1) === r)
              ? (
                numberp(nth(2n, o1))
                  ? (
                    ((l1 & al_wrap((1n << (r & 63n)))) === 0n)
                      ? (
                        ((head(o2) === 5n) || (head(o2) === 6n))
                          ? (
                            (al_equal(nth(1n, o2), "e") || al_equal(nth(1n, o2), "ne"))
                              ? (((l2 & 65536n) === 0n) ? xaBeX64LvTgtFlDeadP(nth(2n, o2), lblToBid, liveInM) : null)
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
      );
    })()))) {
    const m = nth(2n, o0);
    const k = nth(2n, nth(1n, out));
    const o2 = nth(2n, out);
    const l2 = nth(2n, outLives);
    const tailO = tail(tail(tail(out)));
    const tailL = tail(tail(tail(outLives)));
    const tok = (((m >= 0n) && (m <= 127n)) ? true : ((!(s === 0n)) ? xaBeX64I32Fits(m) : null));
    if ((al_truthy(tok) && (k === 0n))) {
      const nt = [13n, s, m];
      const lo2 = xaBeX64LvStep(o2, l2, lblToBid, liveInM, callArityM, retMask);
      const nlive = xaBeX64LvStep(nt, lo2, lblToBid, liveInM, callArityM, retMask);
      return [rem, nlive, cons(nt, cons(o2, tailO)), cons(lo2, cons(l2, tailL))];
    } else if ((al_truthy(tok) && (m > 0n) && al_equal(k, m) && ((m & al_wrap((m - 1n))) === 0n))) {
      const nt = [13n, s, m];
      const nj = [head(o2), xaBeX64InvertCc(nth(1n, o2)), nth(2n, o2)];
      const lo2 = xaBeX64LvStep(nj, l2, lblToBid, liveInM, callArityM, retMask);
      const nlive = xaBeX64LvStep(nt, lo2, lblToBid, liveInM, callArityM, retMask);
      return [rem, nlive, cons(nt, cons(nj, tailO)), cons(lo2, cons(l2, tailL))];
    } else if (((m > 0n) && (m <= 127n) && ((m & al_wrap((m + 1n))) === 0n) && (k > 0n) && (k <= m))) {
      const nlea = [14n, r, s, al_wrap((0n - k))];
      const ntst = [13n, r, m];
      const lo2 = xaBeX64LvStep(o2, l2, lblToBid, liveInM, callArityM, retMask);
      const ltst = xaBeX64LvStep(ntst, lo2, lblToBid, liveInM, callArityM, retMask);
      const nlive = xaBeX64LvStep(nlea, ltst, lblToBid, liveInM, callArityM, retMask);
      return [rem, nlive, cons(nlea, cons(ntst, cons(o2, tailO))), cons(ltst, cons(lo2, cons(l2, tailL)))];
    } else {
      return null;
    }
  } else if (((!(r === s)) &&
    (!(r === 4n)) &&
    (!(r === 5n)) &&
    (!(s === 4n)) &&
    (!(s === 5n)) &&
    (((l0 & al_wrap((1n << (r & 63n)))) === 0n) || al_truthy(xaBeX64LvMovOvwP(o0, o0Op, r))))) {
    const nins = xaBeX64LvRwMovSubst(o0, o0Op, r, s, al_bool(((l0 & al_wrap((1n << (r & 63n)))) === 0n)));
    if ((nins === null)) {
      return xaBeX64LvFoldMovRmwSt(r, s, rem, o0, out, outLives, lblToBid, liveInM, callArityM, retMask);
    } else {
      const nlive = xaBeX64LvStep(nins, l0, lblToBid, liveInM, callArityM, retMask);
      return [rem, nlive, cons(nins, tail(out)), cons(l0, tail(outLives))];
    }
  } else {
    return xaBeX64LvFoldMovRmwSt(r, s, rem, o0, out, outLives, lblToBid, liveInM, callArityM, retMask);
  }
}

/** Attempt to rewrite `o0` by substituting source `s` for `r` (when `r` is dead in `l0`, or `o0` overwrites `r`). */
export function xaBeX64LvRwMovSubst(o0: unknown, o0Op: unknown, r: unknown, s: unknown, rDeadP: unknown): unknown {
  switch (o0Op) {
    case 10n:
    case 13n:
    {
      if ((al_truthy(rDeadP) && (nth(1n, o0) === r))) {
        return [o0Op, s, nth(2n, o0)];
      } else {
        return null;
      }
    }
    case 31n:
    {
      if ((al_truthy(rDeadP) &&
        (nth(1n, o0) === r) &&
        (((nth(2n, o0) >= 0n) && (nth(2n, o0) <= 127n)) ||
          ((!(s === 0n)) && al_truthy(xaBeX64I32Fits(nth(2n, o0))))))) {
        return [13n, s, nth(2n, o0)];
      } else {
        return null;
      }
    }
    case 22n:
    case 28n:
    case 263n:
    {
      if ((al_truthy(rDeadP) && ((nth(1n, o0) === r) || (nth(2n, o0) === r)))) {
        return [o0Op, ((nth(1n, o0) === r) ? s : nth(1n, o0)), ((nth(2n, o0) === r) ? s : nth(2n, o0))];
      } else {
        return null;
      }
    }
    case 2n:
    case 14n:
    case 38n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    {
      if (((nth(2n, o0) === r) && (al_truthy(rDeadP) || (nth(1n, o0) === r)))) {
        return [o0Op, nth(1n, o0), s, nth(3n, o0)];
      } else {
        return null;
      }
    }
    case 40n:
    case 42n:
    case 44n:
    case 120n:
    case 187n:
    case 246n:
    case 247n:
    {
      const b = nth(2n, o0);
      const ix = nth(3n, o0);
      if ((((b === r) || (ix === r)) && (al_truthy(rDeadP) || (nth(1n, o0) === r)))) {
        const nb = ((b === r) ? s : b);
        const nix = ((ix === r) ? s : ix);
        const t4 = tail(tail(tail(tail(o0))));
        if (pairp(t4)) {
          return [o0Op, nth(1n, o0), nb, nix, head(t4)];
        } else {
          return [o0Op, nth(1n, o0), nb, nix];
        }
      } else {
        return null;
      }
    }
    case 148n:
    {
      const b = nth(2n, o0);
      const ix = nth(3n, o0);
      if ((((b === r) || (ix === r)) && (al_truthy(rDeadP) || (nth(1n, o0) === r)))) {
        return [148n, nth(1n, o0), ((b === r) ? s : b), ((ix === r) ? s : ix), nth(4n, o0), nth(5n, o0)];
      } else {
        return null;
      }
    }
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 248n:
    {
      const b = nth(1n, o0);
      const ix = nth(2n, o0);
      const v = nth(3n, o0);
      if ((al_truthy(rDeadP) && ((b === r) || (ix === r) || (v === r)))) {
        const nb = ((b === r) ? s : b);
        const nix = ((ix === r) ? s : ix);
        const nv = ((v === r) ? s : v);
        const t4 = tail(tail(tail(tail(o0))));
        if (pairp(t4)) {
          return [o0Op, nb, nix, nv, head(t4)];
        } else {
          return [o0Op, nb, nix, nv];
        }
      } else {
        return null;
      }
    }
    case 3n:
    case 39n:
    case 136n:
    case 144n:
    {
      if ((al_truthy(rDeadP) && ((nth(1n, o0) === r) || (nth(3n, o0) === r)))) {
        return [
          o0Op,
          ((nth(1n, o0) === r) ? s : nth(1n, o0)),
          nth(2n, o0),
          ((nth(3n, o0) === r) ? s : nth(3n, o0))
        ];
      } else {
        return null;
      }
    }
    case 142n:
    {
      if ((al_truthy(rDeadP) && (nth(1n, o0) === r))) {
        return [142n, s, nth(2n, o0), nth(3n, o0)];
      } else {
        return null;
      }
    }
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 37n:
    {
      if ((al_truthy(rDeadP) && (nth(2n, o0) === r) && (!(nth(1n, o0) === r)))) {
        return [o0Op, nth(1n, o0), s];
      } else {
        return null;
      }
    }
    case 56n:
    case 69n:
    case 189n:
    {
      if (((nth(2n, o0) === r) && (al_truthy(rDeadP) || (nth(1n, o0) === r)))) {
        return [o0Op, nth(1n, o0), s];
      } else {
        return null;
      }
    }
    case 78n:
    case 139n:
    {
      if ((al_truthy(rDeadP) && (nth(2n, o0) === r) && (!(nth(1n, o0) === r)))) {
        return [o0Op, nth(1n, o0), s];
      } else {
        return null;
      }
    }
    case 77n:
    {
      if (((nth(2n, o0) === r) && (al_truthy(rDeadP) || (nth(1n, o0) === r)))) {
        return [77n, nth(1n, o0), s, nth(3n, o0)];
      } else {
        return null;
      }
    }
    case 76n:
    {
      if ((al_truthy(rDeadP) && (nth(3n, o0) === r) && (!(nth(2n, o0) === r)))) {
        return [76n, nth(1n, o0), nth(2n, o0), s];
      } else {
        return null;
      }
    }
    case 145n:
    {
      if (((nth(3n, o0) === r) && (al_truthy(rDeadP) || (nth(2n, o0) === r)))) {
        return [145n, nth(1n, o0), nth(2n, o0), s];
      } else {
        return null;
      }
    }
    case 17n:
    {
      if ((al_truthy(rDeadP) && (nth(2n, o0) === r) && (!(s === 11n)))) {
        return [17n, nth(1n, o0), s];
      } else {
        return null;
      }
    }
    case 71n:
    case 79n:
    case 92n:
    {
      if ((al_truthy(rDeadP) && (nth(2n, o0) === r))) {
        return [o0Op, nth(1n, o0), s];
      } else {
        return null;
      }
    }
    case 81n:
    case 95n:
    case 97n:
    case 106n:
    case 111n:
    case 114n:
    case 121n:
    case 126n:
    case 127n:
    case 134n:
    case 171n:
    {
      if ((al_truthy(rDeadP) && (nth(2n, o0) === r))) {
        return [o0Op, nth(1n, o0), s, nth(3n, o0)];
      } else {
        return null;
      }
    }
    case 96n:
    case 98n:
    case 107n:
    case 115n:
    case 122n:
    case 128n:
    case 151n:
    {
      if ((al_truthy(rDeadP) && (nth(1n, o0) === r))) {
        return [o0Op, s, nth(2n, o0), nth(3n, o0)];
      } else {
        return null;
      }
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Rewrite from the last block to the first, prepending each rewritten body once.
 * Keep the accumulated suffix out of the block rewriter so its local folds cannot cross labels.
 */
// local
function xaBeX64LvEmitBlks(blks: unknown, i: unknown, nb: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown, safeSlotMin: unknown, nzM: unknown, localSlotM: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return acc;
  } else {
    const blk = al_vec_ref(blks, i);
    const next = al_wrap((i + 1n));
    const ftRaw = ((al_truthy(al_vec_ref(blk, 3n)) && (next < nb)) ? xaBeX64LvGet(liveInM, next) : null);
    const liveOut = ((ftRaw === null) ? 0n : ftRaw);
    const lbls = al_vec_ref(blk, 1n);
    const nzR = (
      ((!(nzM === null)) &&
        (i > 0n) &&
        (!(al_truthy(al_vec_ref(al_vec_ref(blks, al_wrap((i - 1n))), 3n)))) &&
        pairp(lbls) &&
        (tail(lbls) === null) &&
        al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(lbls)))))
        ? (() => {
          const v = (nzM.get(nth(1n, head(lbls))) ?? null);
          if ((v === null)) {
            return -1n;
          } else {
            return v;
          }
        })()
        : -1n
    );
    const rwInsts = xaBeX64LvRewriteBlk(al_vec_ref(blk, 2n), liveOut, null, null, lblToBid, liveInM, callArityM, retMask, safeSlotMin, nzR, localSlotM);
    return xaBeX64LvEmitBlks(blks, al_wrap((i - 1n)), nb, lblToBid, liveInM, callArityM, retMask, safeSlotMin, nzM, localSlotM, xaAppendFast(lbls, xaAppendFast(rwInsts, acc)));
  }
}

/**
 * Exact 17-bit (16 GPR + RFLAGS) backward liveness and dead-def/copy-retarget optimization over one function's IR,
 * stripping unreferenced local labels inline (preserving `cold-first`), fast-pathing single-block leaf functions,
 * seeding `mv-ret-p` so `raw-mv` and multi-return `no-tc` functions keep `rdx`/`rcx`/`r8` live at `ret`,
 * and using pre-summarized O(1) block fixpoint sweeps for multi-block functions.
 */
export function xaBeX64LivenessOptR3(irList: unknown, refM: unknown, coldFirst: unknown, callArityM: unknown, safeSlotMin: unknown, mvRetP: unknown): unknown {
  if ((irList === null)) {
    return irList;
  } else {
    const dcl = xaBeX64LvDupColdLoad(irList, refM, coldFirst);
    const ir0 = head(dcl);
    const ref0 = tail(dcl);
    const lslots = xaBeX64LvLocalSlots(ir0, safeSlotMin);
    const sp = xaBeX64LvSplit(ir0, ref0, coldFirst, 0n, null, null, null, mvRetP, null, new Map());
    const blksRaw = nth(0n, sp);
    const lblToBid = nth(1n, sp);
    const retMask = (al_truthy(nth(2n, sp)) ? 61759n : 61497n);
    if ((blksRaw === null)) {
      return ir0;
    } else if (((tail(blksRaw) === null) && (!(al_truthy(al_at(head(blksRaw), 4n)))))) {
      const b0 = head(blksRaw);
      const rev0 = al_vec_ref(b0, 2n);
      const lop = (pairp(rev0) ? head(head(rev0)) : -1n);
      const selfJmp = ((al_bool((lop === 7n)) || al_bool((lop === 8n))) && al_bool(lblToBid.has(nth(1n, head(rev0)))));
      if ((!al_truthy(selfJmp))) {
        const rw0 = xaBeX64LvRewriteBlk(rev0, 0n, null, null, lblToBid, null, callArityM, retMask, safeSlotMin, -1n, lslots);
        return xaAppendFast(al_vec_ref(b0, 1n), rw0);
      } else {
        const blks = xaBeX64LvPrepBlks(blksRaw, lblToBid, callArityM, retMask, null);
        const liveInM = xaBeX64LvSolve(blks, 1n);
        if ((liveInM === null)) {
          return ir0;
        } else {
          return xaBeX64LvEmitBlks(blks, 0n, 1n, lblToBid, liveInM, callArityM, retMask, safeSlotMin, null, lslots, null);
        }
      }
    } else {
      const blks = xaBeX64LvPrepBlks(blksRaw, lblToBid, callArityM, retMask, null);
      const nb = al_len(blks);
      const liveInM = xaBeX64LvSolve(blks, nb);
      if ((liveInM === null)) {
        return ir0;
      } else {
        const nzM = ((nb > 1n) ? xaBeX64LvNzLbls(blks, 0n, nb, new Map()) : null);
        const outIr = xaBeX64LvEmitBlks(blks, al_wrap((nb - 1n)), nb, lblToBid, liveInM, callArityM, retMask, safeSlotMin, nzM, lslots, null);
        const s1 = xaBeX64LvSinkSetccCold(outIr, coldFirst, lblToBid, liveInM);
        return xaBeX64LvSinkRotLoops(s1, coldFirst, safeSlotMin, lblToBid, liveInM, callArityM, retMask);
      }
    }
  }
}

/** Backwards-compatible 5-argument liveness pass entry point (`mv-ret-p` inferred from TC ops only). */
export function xaBeX64LivenessOptR2(irList: unknown, refM: unknown, coldFirst: unknown, callArityM: unknown, safeSlotMin: unknown): unknown {
  return xaBeX64LivenessOptR3(irList, refM, coldFirst, callArityM, safeSlotMin, null);
}

/** Backwards-compatible 4-argument liveness pass entry point (spill-cache promotion disabled). */
export function xaBeX64LivenessOptEx(irList: unknown, refM: unknown, coldFirst: unknown, callArityM: unknown): unknown {
  return xaBeX64LivenessOptR2(irList, refM, coldFirst, callArityM, null);
}

/** Backwards-compatible 1-argument liveness pass entry point. */
export function xaBeX64LivenessOpt(irList: unknown): unknown {
  return xaBeX64LivenessOptEx(irList, null, null, null);
}

/** Copy the unchanged run up to `stop` onto the reversed edited prefix, only when an edit needs it. */
// local
function xaBeX64BrFlush(xs: unknown, stop: unknown, acc: unknown): unknown {
  if (al_eq(xs, stop)) {
    return acc;
  } else {
    return xaBeX64BrFlush(tail(xs), stop, cons(head(xs), acc));
  }
}

/**
 * Trim exposed fallthrough branches, sharing the untouched suffix. `prev` is the last emitted instruction,
 * whether it lives in the pending original run or the already edited prefix.
 */
// local
function xaBeX64BrCleanLoop(xs: unknown, pending: unknown, prev: unknown, hasLj: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(xaRevPrepend(acc, pending), hasLj);
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    switch (head(ins)) {
      case 5n:
      {
        const dst = nth(2n, ins);
        if (al_truthy(xaBeX64PeepLeadingLblP(r1, dst))) {
          return xaBeX64BrCleanLoop(r1, r1, prev, hasLj, xaBeX64BrFlush(pending, xs, acc));
        } else if ((pairp(r1) &&
          (caar(r1) === 7n) &&
          al_truthy(xaBeX64PeepLocalLblP(head(tail(head(r1))))) &&
          al_truthy(xaBeX64PeepLeadingLblP(tail(r1), dst)))) {
          const dst2 = head(tail(head(r1)));
          const rest = tail(r1);
          const pre = xaBeX64BrFlush(pending, xs, acc);
          if (al_truthy(xaBeX64PeepLeadingLblP(rest, dst2))) {
            return xaBeX64BrCleanLoop(rest, rest, prev, hasLj, pre);
          } else {
            const j = [5n, xaBeX64InvertCc(head(tail(ins))), dst2];
            return xaBeX64BrCleanLoop(rest, rest, j, hasLj, cons(j, pre));
          }
        } else {
          return xaBeX64BrCleanLoop(r1, pending, ins, hasLj, acc);
        }
      }
      case 7n:
      {
        const dst = head(tail(ins));
        if (al_truthy(xaBeX64PeepLeadingLblP(r1, dst))) {
          return xaBeX64BrCleanLoop(r1, r1, prev, hasLj, xaBeX64BrFlush(pending, xs, acc));
        } else if ((pairp(prev) &&
          (head(prev) === 5n) &&
          al_truthy(xaBeX64PeepLocalLblP(dst)) &&
          al_truthy(xaBeX64PeepLeadingLblP(r1, nth(2n, prev))))) {
          const j = [5n, xaBeX64InvertCc(head(tail(prev))), dst];
          const pre = xaBeX64BrFlush(pending, xs, acc);
          return xaBeX64BrCleanLoop(r1, r1, j, hasLj, cons(j, tail(pre)));
        } else {
          return xaBeX64BrCleanLoop(r1, pending, ins, (al_truthy(hasLj) ? hasLj : xaBeX64PeepLocalLblP(dst)), acc);
        }
      }
      default:
      {
        return xaBeX64BrCleanLoop(r1, pending, ins, hasLj, acc);
      }
    }
  }
}

/** Return `(cleaned-ir . has-local-jmp)` to let the caller skip stub analysis on straight-line code. */
// local
function xaBeX64BrClean(ir: unknown): unknown {
  return xaBeX64BrCleanLoop(ir, ir, null, null, null);
}

/** Scan IR to count direct branch refs to local labels, detect fallthrough/aliased labels, and mark indirect targets. */
export function xaBeX64StubScan(xs: unknown, prevTermP: unknown, refCnt: unknown, fallM: unknown, badM: unknown): unknown {
  if ((xs === null)) {
    return [refCnt, fallM, badM];
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    const op = head(ins);
    switch (op) {
      case 0n:
      {
        const l = nth(1n, ins);
        const nextLbl = (pairp(r1) && al_bool((head(head(r1)) === 0n)));
        const fm1 = (((!al_truthy(prevTermP)) || al_truthy(nextLbl)) ? mapPut(fallM, l, true) : fallM);
        return xaBeX64StubScan(r1, null, refCnt, fm1, badM);
      }
      case 5n:
      case 6n:
      {
        const l = nth(2n, ins);
        const c = (refCnt.get(l) ?? null);
        return xaBeX64StubScan(r1, null, mapPut(refCnt, l, ((c === null) ? 1n : al_wrap((c + 1n)))), fallM, badM);
      }
      case 7n:
      case 8n:
      {
        const l = nth(1n, ins);
        const c = (refCnt.get(l) ?? null);
        return xaBeX64StubScan(r1, true, mapPut(refCnt, l, ((c === null) ? 1n : al_wrap((c + 1n)))), fallM, badM);
      }
      case 21n:
      case 60n:
      {
        return xaBeX64StubScan(r1, true, refCnt, fallM, badM);
      }
      case 15n:
      case 16n:
      {
        return xaBeX64StubScan(r1, null, refCnt, fallM, mapPut(badM, nth(2n, ins), true));
      }
      case 17n:
      case 47n:
      {
        return xaBeX64StubScan(r1, null, refCnt, fallM, mapPut(badM, nth(1n, ins), true));
      }
      default:
      {
        return xaBeX64StubScan(r1, null, refCnt, fallM, badM);
      }
    }
  }
}

/** Run post-liveness micro-peepholes with optional `align32-p` and explicit `single-ret-p` ABI guarantee. */
export function xaBeX64PostPeepRawOpts(ir: unknown, align32P: unknown, singleRetP: unknown): unknown {
  if ((ir === null)) {
    return ir;
  } else {
    const ir1 = xaBeX64PpRawLoop(ir, xaBeX64PpLblTails(ir, new Map()), align32P, singleRetP, null);
    if (al_truthy(singleRetP)) {
      return xaBeX64PpExtPass(ir1);
    } else {
      return ir1;
    }
  }
}

/** Run post-liveness micro-peepholes conservatively without assuming single-register return ABI. */
export function xaBeX64PostPeepRaw(ir: unknown): unknown {
  return xaBeX64PostPeepRawOpts(ir, null, null);
}

/** True when no block in `blks` forwards multi-value returns via tailcall or `h.catch-ret`. */
// local
function xaBeX64NoMvFwdBlksP(blks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const tm = xaAirBlkTerm(xaAirVBlkAt(blks, i));
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    if ((al_equal(top, "tailcall") ||
      al_equal(top, "tailcall.u") ||
      al_equal(top, "tailcall.rt") ||
      al_equal(top, "tailcall.clo") ||
      al_equal(top, "h.catch-ret"))) {
      return null;
    } else {
      return xaBeX64NoMvFwdBlksP(blks, al_wrap((i + 1n)), n);
    }
  }
}

/** True when `air-fn` can only return at most 1 GPR value (in `rax`), never multi-value `rax:rdx:rcx:r8`. */
// local
function xaBeX64SingleRetFnP(airFn: unknown): unknown {
  return (
    (xaListLen(xaAirFnRets(airFn)) <= 1n)
      ? (() => {
        const blks = xaAirFnBlocks(airFn);
        return xaBeX64NoMvFwdBlksP(blks, 0n, xaAirVNblks(blks));
      })()
      : null
  );
}

/**
 * Replace rbp-framed prologue/epilogue in spill-free uncounted functions (`no-tc`+`noguard`, or call/trap-free leaves)
 * with compact push/pop, and strip redundant `gs:[224]` clears on verified `"sv-nomv"` functions.
 */
export function xaBeX64CompactRawFrame(ir: unknown, airFn: unknown, fr: unknown, noguardP: unknown, hasFpGetP: unknown): unknown {
  return xaBeX64CompactRawFrameEx(ir, airFn, fr, noguardP, hasFpGetP, null);
}

export function xaBeX64CompactRawFrameEx(ir: unknown, airFn: unknown, fr: unknown, noguardP: unknown, hasFpGetP: unknown, sysvSelfOkP: unknown): unknown {
  const ir0 = xaBeX64DedupLeaR11(xaBeX64StripSvNomv(ir, airFn));
  const noTcP = xaAirVHasAttrP(xaAirFnAttrs(airFn), "no-tc");
  const rawOk = (al_truthy(noguardP) ? noTcP : null);
  const fname = xaAirFnName(airFn);
  const isRtFn = (stringp(fname) ? ((al_len(fname) >= 3n) ? stringEqAt(fname, 0n, "rt_") : null) : null);
  const singleRetP = (al_truthy(noguardP) ? xaBeX64SingleRetFnP(airFn) : null);
  const ir1 = (
    al_truthy(singleRetP)
      ? xaBeX64PostPeepRawOpts(ir0, (
        al_truthy(noTcP)
          ? (
            al_bool((!al_truthy(isRtFn))) &&
            al_bool((!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(airFn), "opt-size")))))
          )
          : null
      ), true)
      : ir0
  );
  const res = (
    ((ir1 === null) ||
      al_truthy(hasFpGetP) ||
      (xaBeX64FrTier2OutBytes(fr) > 0n) ||
      al_truthy(xaBeX64Tier2InP(airFn)) ||
      al_truthy(xaBeX64FrCountedP(fr)) ||
      al_truthy(xaBeX64FrFramelessP(fr)) ||
      (al_truthy(isRtFn) && (!al_truthy(rawOk))))
      ? ir1
      : (() => {
        const sc = xaBeX64CrfScan(ir1, xaBeX64CrfLbls(ir1, new Map()), null, null, null, null, 0n);
        if (((sc === null) ||
          ((!al_truthy(rawOk)) &&
            (al_truthy(nth(1n, sc)) || al_truthy(nth(2n, sc)) || al_truthy(nth(3n, sc))) &&
            (!(al_truthy(sysvSelfOkP) &&
              (!al_truthy(isRtFn)) &&
              al_truthy(xaBeX64CrfSelfNogcOkP(ir1, nth(0n, sc), nth(4n, sc), nth(3n, sc)))))))) {
          if (al_truthy(rawOk)) {
            return xaBeX64FramedRawOpt(xaBeX64TrimFramedCs(ir1), al_bool((!al_truthy(isRtFn))));
          } else {
            return ir1;
          }
        } else {
          const saves = nth(0n, sc);
          const hasRetCall = nth(1n, sc);
          const hasTrapCall = nth(2n, sc);
          const hasTrapJmp = nth(3n, sc);
          const usedCs = nth(4n, sc);
          const kept0 = xaBeX64CrfFilterSaves(saves, usedCs, null);
          const dem = xaBeX64CrfDemoteLoop(ir1, kept0, xaBeX64PpLblTails(ir1, new Map()), null);
          const ir2 = head(dem);
          const kept = tail(dem);
          const k = xaListLen(kept);
          const evenK = al_bool(((k & 1n) === 0n));
          const tailOpt = ((k === 0n) ? (al_truthy(hasRetCall) ? xaBeX64CrfAllTailP(ir2, saves) : null) : null);
          const effRetCall = (al_truthy(hasRetCall) ? al_bool((!al_truthy(tailOpt))) : null);
          const pad8 = (al_truthy(effRetCall) ? evenK : null);
          const padTraps = ((!al_truthy(effRetCall)) ? (al_truthy(hasTrapCall) ? evenK : null) : null);
          if ((al_truthy(xaBeX64CrfHasHeapP(kept)) ||
            (al_truthy(hasTrapJmp) && ((!al_truthy(evenK)) || al_truthy(pad8))))) {
            if (al_truthy(rawOk)) {
              return xaBeX64FramedRawOpt(xaBeX64TrimFramedCs(ir1), al_bool((!al_truthy(isRtFn))));
            } else {
              return ir1;
            }
          } else {
            return xaBeX64CrfRewrite(
              ir2,
              saves,
              xaBeX64CrfPushRev(kept, pad8, null),
              xaBeX64CrfPopRev(kept, pad8),
              padTraps,
              tailOpt,
              null,
              null
            );
          }
        }
      })()
  );
  return xaBeX64UarchPost(xaBeX64PpAddJccPass(res), fr, hasFpGetP);
}

/**
 * Classify an IR opcode for the scalar XMM passes: 0 touches no XMM register, 1 is an allowed scalar (low-lane) XMM
 * op, 2 is a branch, call or return ending straight-line facts, 3 is a vector op that can observe or move bits 127:64
 * of an XMM register (it disqualifies the whole function; unknown future opcodes count as vector ops).
 */
export function xaBeX64XsClass(op: unknown): unknown {
  switch (op) {
    case 79n:
    case 80n:
    case 86n:
    case 87n:
    case 88n:
    case 89n:
    case 90n:
    case 91n:
    case 92n:
    case 93n:
    case 94n:
    case 95n:
    case 96n:
    case 105n:
    case 114n:
    case 115n:
    case 116n:
    case 117n:
    case 118n:
    case 119n:
    case 152n:
    case 161n:
    case 162n:
    case 168n:
    case 180n:
    case 184n:
    case 185n:
    case 196n:
    case 197n:
    case 262n:
    {
      return 1n;
    }
    case 5n:
    case 6n:
    case 7n:
    case 8n:
    case 9n:
    case 21n:
    case 46n:
    case 47n:
    case 48n:
    case 49n:
    case 50n:
    case 53n:
    case 59n:
    case 60n:
    {
      return 2n;
    }
    case 81n:
    case 82n:
    case 83n:
    case 84n:
    case 85n:
    case 97n:
    case 98n:
    case 99n:
    case 100n:
    case 101n:
    case 102n:
    case 106n:
    case 107n:
    case 108n:
    case 109n:
    case 110n:
    case 111n:
    case 112n:
    case 113n:
    case 121n:
    case 122n:
    case 123n:
    case 124n:
    case 125n:
    case 126n:
    case 127n:
    case 128n:
    case 129n:
    case 130n:
    case 131n:
    case 132n:
    case 133n:
    case 134n:
    case 151n:
    case 153n:
    case 154n:
    case 155n:
    case 156n:
    case 157n:
    case 158n:
    case 159n:
    case 160n:
    case 164n:
    case 165n:
    case 166n:
    case 167n:
    case 169n:
    case 170n:
    case 171n:
    case 172n:
    case 173n:
    case 174n:
    case 175n:
    case 176n:
    case 179n:
    case 181n:
    {
      return 3n;
    }
    default:
    {
      if ((op >= 192n)) {
        return 3n;
      } else {
        return 0n;
      }
    }
  }
}

/**
 * True when `xs` touches XMM registers only through scalar ops, so no instruction reads, stores or moves bits 127:64
 * into a low lane, a GPR, memory or RFLAGS, and touches at least one: every XMM register is then a 64-bit scalar.
 */
export function xaBeX64XsScalarIrP(xs: unknown, seen: unknown): unknown {
  if ((xs === null)) {
    return seen;
  } else {
    switch (xaBeX64XsClass(head(head(xs)))) {
      case 3n:
      {
        return null;
      }
      case 1n:
      {
        return xaBeX64XsScalarIrP(tail(xs), true);
      }
      default:
      {
        return xaBeX64XsScalarIrP(tail(xs), seen);
      }
    }
  }
}

/**
 * Packed scalar-view XMM effect of an allowed op: bits 0..15 = registers read, bits 16..31 = registers whose low lane
 * is overwritten without being read. Read-modify-write ops (`addsd`, `cvtsd2ss`, `addss`, `vfmadd`) only read.
 */
export function xaBeX64XsUd(ins: unknown): unknown {
  switch (head(ins)) {
    case 79n:
    case 92n:
    case 95n:
    case 114n:
    case 180n:
    case 196n:
    case 197n:
    {
      return al_wrap((1n << (al_wrap((16n + nth(1n, ins))) & 63n)));
    }
    case 80n:
    case 93n:
    {
      return al_wrap((1n << (nth(2n, ins) & 63n)));
    }
    case 96n:
    case 115n:
    {
      return al_wrap((1n << (nth(3n, ins) & 63n)));
    }
    case 90n:
    case 94n:
    case 116n:
    case 152n:
    case 262n:
    {
      return (al_wrap((1n << (al_wrap((16n + nth(1n, ins))) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))));
    }
    case 86n:
    case 87n:
    case 88n:
    case 89n:
    case 91n:
    case 117n:
    case 118n:
    case 119n:
    case 184n:
    case 185n:
    {
      return (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))));
    }
    case 161n:
    case 162n:
    {
      return (al_wrap((1n << (nth(1n, ins) & 63n))) | (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n)))));
    }
    case 168n:
    {
      if ((nth(1n, ins) === nth(2n, ins))) {
        return al_wrap((1n << (al_wrap((16n + nth(1n, ins))) & 63n)));
      } else {
        return (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))));
      }
    }
    default:
    {
      return 0n;
    }
  }
}

/**
 * Scalar-view XMM liveness before `ins` from the 16-bit mask `live` after it. Branches, calls and returns make every
 * XMM register live (their targets and callees are not analysed); labels pass liveness through to the fallthrough.
 */
export function xaBeX64XsLiveBefore(ins: unknown, live: unknown): unknown {
  const cls = xaBeX64XsClass(head(ins));
  if ((cls === 2n)) {
    return 65535n;
  } else if ((cls === 1n)) {
    const ud = xaBeX64XsUd(ins);
    return ((live & (65535n ^ (ud >> 16n))) | (ud & 65535n));
  } else {
    return live;
  }
}

/** The XMM register an allowed scalar op writes, fully or partially, or -1 when it writes none. */
export function xaBeX64XsDst(ins: unknown): unknown {
  switch (head(ins)) {
    case 79n:
    case 86n:
    case 87n:
    case 88n:
    case 89n:
    case 90n:
    case 92n:
    case 94n:
    case 95n:
    case 114n:
    case 116n:
    case 117n:
    case 118n:
    case 119n:
    case 152n:
    case 161n:
    case 162n:
    case 168n:
    case 180n:
    case 184n:
    case 185n:
    case 196n:
    case 197n:
    case 262n:
    {
      return nth(1n, ins);
    }
    default:
    {
      return -1n;
    }
  }
}

/**
 * True for a scalar op whose only effect is writing the low lane of its first operand without reading it (a register
 * copy, a GPR move, a frame/pool load or a zero idiom), so it can be deleted once that register is dead.
 */
export function xaBeX64XsPureDefP(ins: unknown): unknown {
  switch (head(ins)) {
    case 79n:
    case 94n:
    case 152n:
    case 180n:
    {
      return true;
    }
    case 95n:
    case 114n:
    {
      return (al_bool((nth(2n, ins) === 5n)) && (numberp(nth(3n, ins)) && al_bool((nth(3n, ins) < 0n))));
    }
    case 168n:
    {
      return al_bool((nth(1n, ins) === nth(2n, ins)));
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Retarget a pure low-lane producer of XMM `(nth 1 ins)` (load, SIB load, pool load, GPR move, int conversion, copy,
 * `sqrtsd`, `cvtss2sd`) to write `b` instead, reading the same sources at the same point; nil for any other op.
 */
export function xaBeX64XsRetarget(ins: unknown, b: unknown): unknown {
  switch (head(ins)) {
    case 79n:
    case 92n:
    case 90n:
    case 94n:
    case 116n:
    case 152n:
    case 180n:
    {
      return [head(ins), b, nth(2n, ins)];
    }
    case 262n:
    {
      return [262n, b, nth(2n, ins), nth(3n, ins)];
    }
    case 95n:
    case 114n:
    {
      if (((nth(2n, ins) === 5n) && numberp(nth(3n, ins)) && (nth(3n, ins) >= 16n))) {
        return null;
      } else {
        return [head(ins), b, nth(2n, ins), nth(3n, ins)];
      }
    }
    case 196n:
    case 197n:
    {
      return [head(ins), b, nth(2n, ins), nth(3n, ins), nth(4n, ins), nth(5n, ins)];
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Fold `ins` with the instruction `o0` emitted right after it (`l0` = XMM live after `o0`): `movsd d, s; sqrtsd d, d`
 * becomes `sqrtsd d, s`, and a pure producer of `a` whose value `o0` = `movsd b, a` copies on while `a` dies is
 * retargeted to write `b`. Returns the replacement for both instructions, `'drop` when both vanish, or nil.
 */
export function xaBeX64XsPairRw(ins: unknown, o0: unknown, l0: unknown): unknown {
  const op = head(ins);
  const op0 = head(o0);
  if (((op === 94n) &&
    ((op0 === 90n) || (op0 === 116n)) &&
    (nth(1n, o0) === nth(1n, ins)) &&
    (nth(2n, o0) === nth(1n, ins)))) {
    return [op0, nth(1n, ins), nth(2n, ins)];
  } else if (((op === 94n) &&
    (op0 === 262n) &&
    (nth(1n, o0) === nth(1n, ins)) &&
    (nth(2n, o0) === nth(1n, ins)))) {
    return [262n, nth(1n, ins), nth(2n, ins), nth(3n, o0)];
  } else if ((((op0 === 94n) || (op0 === 152n)) &&
    (nth(2n, o0) === nth(1n, ins)) &&
    (!(nth(1n, o0) === nth(1n, ins))) &&
    ((l0 & al_wrap((1n << (nth(1n, ins) & 63n)))) === 0n))) {
    const n = xaBeX64XsRetarget(ins, nth(1n, o0));
    if ((n === null)) {
      return null;
    } else if ((((head(n) === 94n) || (head(n) === 152n)) && (nth(1n, n) === nth(2n, n)))) {
      return sym("drop");
    } else if ((head(n) === 94n)) {
      return [152n, nth(1n, n), nth(2n, n)];
    } else {
      return n;
    }
  } else {
    return null;
  }
}

/**
 * Emit `ins` (a scalar `movsd d, s` register copy becomes the full-width `movdqa d, s`, which register renaming
 * eliminates and which carries no false dependency on `d`) or fold it into the next emitted instruction.
 */
export function xaBeX64XsBwdPair(ins: unknown, rem: unknown, live: unknown, out: unknown, outl: unknown): unknown {
  const o0 = (pairp(out) ? head(out) : null);
  const l0 = (pairp(outl) ? head(outl) : 65535n);
  const n = ((o0 === null) ? null : xaBeX64XsPairRw(ins, o0, l0));
  if ((n === null)) {
    const e = ((head(ins) === 94n) ? [152n, nth(1n, ins), nth(2n, ins)] : ins);
    return xaBeX64XsBwd(rem, xaBeX64XsLiveBefore(ins, live), cons(e, out), cons(live, outl));
  } else if (al_eq(n, sym("drop"))) {
    return xaBeX64XsBwd(rem, l0, tail(out), tail(outl));
  } else {
    return xaBeX64XsBwd(rem, xaBeX64XsLiveBefore(n, l0), cons(n, tail(out)), cons(l0, tail(outl)));
  }
}

/**
 * Backward block-local scalar XMM liveness rewrite of reversed IR `rev` (`live` = XMM live after `(car rev)`, `outl`
 * parallels `out` with each instruction's live-after mask): drops self copies and dead pure defs, then folds pairs.
 */
export function xaBeX64XsBwd(rev: unknown, live: unknown, out: unknown, outl: unknown): unknown {
  if ((rev === null)) {
    return out;
  } else {
    const ins = head(rev);
    const op = head(ins);
    const cls = xaBeX64XsClass(op);
    if ((cls === 2n)) {
      return xaBeX64XsBwd(tail(rev), 65535n, cons(ins, out), cons(live, outl));
    } else if ((!(cls === 1n))) {
      return xaBeX64XsBwd(tail(rev), live, cons(ins, out), cons(live, outl));
    } else if ((((op === 94n) || (op === 152n)) && (nth(1n, ins) === nth(2n, ins)))) {
      return xaBeX64XsBwd(tail(rev), live, out, outl);
    } else if ((al_truthy(xaBeX64XsPureDefP(ins)) && ((live & al_wrap((1n << (nth(1n, ins) & 63n)))) === 0n))) {
      return xaBeX64XsBwd(tail(rev), live, out, outl);
    } else {
      return xaBeX64XsBwdPair(ins, tail(rev), live, out, outl);
    }
  }
}

/** Drop every `(key . x)` fact of alist `m` whose XMM register is `x`. */
export function xaBeX64XsKillReg(m: unknown, x: unknown, acc: unknown): unknown {
  if ((m === null)) {
    return acc;
  } else if ((tail(head(m)) === x)) {
    return xaBeX64XsKillReg(tail(m), x, acc);
  } else {
    return xaBeX64XsKillReg(tail(m), x, cons(head(m), acc));
  }
}

/** Drop every register-equality fact `(a . b)` of alist `m` naming XMM register `x` on either side. */
export function xaBeX64XsKillEq(m: unknown, x: unknown, acc: unknown): unknown {
  if ((m === null)) {
    return acc;
  } else if (((head(head(m)) === x) || (tail(head(m)) === x))) {
    return xaBeX64XsKillEq(tail(m), x, acc);
  } else {
    return xaBeX64XsKillEq(tail(m), x, cons(head(m), acc));
  }
}

/** Drop every slot fact `(off . x)` whose 8-byte slot `[rbp + off]` overlaps the written bytes `[k, k + w)`. */
export function xaBeX64XsKillSlot(m: unknown, k: unknown, w: unknown, acc: unknown): unknown {
  if ((m === null)) {
    return acc;
  } else if (al_truthy((() => {
    const off = head(head(m));
    return (al_bool((off < al_wrap((k + w)))) && al_bool((k < al_wrap((off + 8n)))));
  })())) {
    return xaBeX64XsKillSlot(tail(m), k, w, acc);
  } else {
    return xaBeX64XsKillSlot(tail(m), k, w, cons(head(m), acc));
  }
}

/** The XMM register a slot fact records for `[rbp + off]`, or -1. */
export function xaBeX64XsSlotGet(m: unknown, off: unknown): unknown {
  if ((m === null)) {
    return -1n;
  } else if ((head(head(m)) === off)) {
    return tail(head(m));
  } else {
    return xaBeX64XsSlotGet(tail(m), off);
  }
}

/** True when equality alist `m` records that XMM registers `a` and `b` hold the same low lane. */
export function xaBeX64XsEqP(m: unknown, a: unknown, b: unknown): unknown {
  if ((m === null)) {
    return null;
  } else if (al_truthy((() => {
    const p = head(m);
    return (
      (al_bool((head(p) === a)) && al_bool((tail(p) === b))) ||
      (al_bool((head(p) === b)) && al_bool((tail(p) === a)))
    );
  })())) {
    return true;
  } else {
    return xaBeX64XsEqP(tail(m), a, b);
  }
}

/**
 * Collapse `(4/15/16 cr val); (1 t s); (1 s cr); (1 cr t)` (or symmetric `(1 t cr); (1 cr s); (1 s t)`) with dead `t`
 * into `(1 cr s); (4/15/16 s val)`, eliminating 2-cycle parallel-copy swaps after rematerialized return constants.
 */
export function xaBeX64LvFoldConstSwap(ins: unknown, op: unknown, rem: unknown, o0: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  if ((((op === 4n) || (op === 15n) || (op === 16n)) && pairp(tail(out)) && pairp(tail(tail(out))))) {
    const cr = nth(1n, ins);
    const t0 = nth(1n, o0);
    const s0 = nth(2n, o0);
    const o1 = nth(1n, out);
    const o2 = nth(2n, out);
    const l2 = nth(2n, outLives);
    const s = (((head(o1) === 1n) &&
      (head(o2) === 1n) &&
      (nth(1n, o1) === s0) &&
      (nth(2n, o1) === cr) &&
      (nth(1n, o2) === cr) &&
      (nth(2n, o2) === t0)) ? s0 : (((head(o1) === 1n) &&
      (head(o2) === 1n) &&
      (s0 === cr) &&
      (nth(1n, o1) === cr) &&
      (nth(1n, o2) === nth(2n, o1)) &&
      (nth(2n, o2) === t0)) ? nth(2n, o1) : -1n));
    if (((s >= 0n) &&
      (!(s === cr)) &&
      (!(t0 === cr)) &&
      (!(t0 === s)) &&
      (!(cr === 4n)) &&
      (!(cr === 5n)) &&
      (!(s === 4n)) &&
      (!(s === 5n)) &&
      (!(t0 === 4n)) &&
      (!(t0 === 5n)) &&
      ((l2 & al_wrap((1n << (t0 & 63n)))) === 0n))) {
      const n2 = [op, s, nth(2n, ins)];
      const n1 = [1n, cr, s];
      const lm = xaBeX64LvStep(n2, l2, lblToBid, liveInM, callArityM, retMask);
      const nl = xaBeX64LvStep(n1, lm, lblToBid, liveInM, callArityM, retMask);
      return [rem, nl, cons(n1, cons(n2, tail(tail(tail(out))))), cons(lm, cons(l2, tail(tail(tail(outLives)))))];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when `(3 5 off r)` precedes `ins` within `fuel` non-clobbering ops (proving `r` still caches `[rbp+off]`). */
// local
function xaBeX64LvHasPriorSpillP(r: unknown, off: unknown, rem: unknown, fuel: bigint): unknown {
  if (((rem === null) || (fuel <= 0n))) {
    return null;
  } else {
    const x = head(rem);
    const op = head(x);
    if (((op === 3n) && (nth(1n, x) === 5n) && (nth(2n, x) === off) && (nth(3n, x) === r))) {
      return true;
    } else if (((op === 5n) ||
      (op === 6n) ||
      (op === 10n) ||
      (op === 13n) ||
      (op === 22n) ||
      (op === 28n) ||
      (op === 263n) ||
      (((op === 1n) ||
          (op === 2n) ||
          (op === 4n) ||
          (op === 14n) ||
          (op === 38n) ||
          (op === 135n) ||
          (op === 245n) ||
          (op === 261n)) &&
        (!(nth(1n, x) === r))))) {
      return xaBeX64LvHasPriorSpillP(r, off, tail(rem), al_wrap((fuel - 1n)));
    } else {
      return null;
    }
  }
}

/**
 * Handle `(14 r base disp)` folds in `lv-rewrite-blk`: preserve cached spill reg across `lea; test; jcc; reload`,
 * or fold `lea` directly into a following memory/SIB op (at distance 0 or across 1..2 independent pure/load ops).
 */
export function xaBeX64LvRwLea(ins: unknown, rem: unknown, o0: unknown, o0Op: unknown, l0: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  const r = nth(1n, ins);
  const base = nth(2n, ins);
  const disp = nth(3n, ins);
  const f0 = (al_truthy(xaBeX64LvLeaDiesP(r, o0, l0)) ? xaBeX64LvFoldLeaMem(r, base, disp, o0) : null);
  if ((!(f0 === null))) {
    return [
      rem,
      xaBeX64LvStep(f0, l0, lblToBid, liveInM, callArityM, retMask),
      cons(f0, tail(out)),
      cons(l0, tail(outLives))
    ];
  } else if (((r === base) &&
    (!(r === 4n)) &&
    (!(r === 5n)) &&
    (o0Op === 13n) &&
    (nth(1n, o0) === r) &&
    ((l0 & al_wrap((1n << (r & 63n)))) === 0n) &&
    pairp(tail(out)) &&
    pairp(tail(tail(out))) &&
    al_truthy((() => {
      const o1 = nth(1n, out);
      const o2 = nth(2n, out);
      return (
        ((head(o1) === 5n) || (head(o1) === 6n))
          ? (
            (head(o2) === 2n)
              ? (
                (nth(2n, o2) === 5n)
                  ? (
                    (nth(3n, o2) < -8n)
                      ? (
                        (!(nth(1n, o2) === 4n))
                          ? ((!(nth(1n, o2) === 5n)) ? xaBeX64LvHasPriorSpillP(r, nth(3n, o2), rem, 6n) : null)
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
    })()))) {
    const o1 = nth(1n, out);
    const o2 = nth(2n, out);
    const l2 = nth(2n, outLives);
    const dst = nth(1n, o2);
    const tin = xaBeX64LvTgtIn(nth(2n, o1), lblToBid, liveInM);
    const tf = (
      (tin < 0n)
        ? -1n
        : xaBeX64LvPickFreeSc(-1n, (l2 | (tin | (al_wrap((1n << (r & 63n))) | al_wrap((1n << (dst & 63n)))))), (
          (numberp(nth(2n, o0)) && (nth(2n, o0) >= 0n) && (nth(2n, o0) <= 127n))
            ? [10n, 0n, 1n, 2n, 6n, 7n, 8n, 9n]
            : [10n, 1n, 2n, 6n, 7n, 8n, 9n]
        ))
    );
    if ((tf < 0n)) {
      return null;
    } else {
      const bseq = [o1, [13n, tf, nth(2n, o0)], [14n, tf, r, disp]];
      const rev = ((dst === r) ? bseq : cons([1n, dst, r], bseq));
      const res = xaBeX64LvPrependRewritten(rev, l2, tail(tail(tail(out))), tail(tail(tail(outLives))), lblToBid, liveInM, callArityM, retMask);
      return [rem, nth(0n, res), nth(1n, res), nth(2n, res)];
    }
  } else if ((pairp(tail(out)) &&
    al_truthy(xaBeX64LvLeaDiesP(r, nth(1n, out), nth(1n, outLives))) &&
    al_truthy((() => {
      const mw = xaBeX64LvStraightRwMask(o0);
      return (
        al_bool((mw >= 0n)) &&
        (
          al_bool(((mw & (al_wrap((1n << (r & 63n))) | al_wrap((1n << (base & 63n))))) === 0n)) &&
          (
            al_bool((!(o0Op === 3n))) &&
            (
              al_bool((!(o0Op === 39n))) &&
              (al_bool((!(o0Op === 136n))) && (al_bool((!(o0Op === 144n))) && al_bool((!(o0Op === 142n)))))
            )
          )
        )
      );
    })()))) {
    const f1 = xaBeX64LvFoldLeaMem(r, base, disp, nth(1n, out));
    if ((f1 === null)) {
      return null;
    } else {
      const l1 = nth(1n, outLives);
      const lMid = xaBeX64LvStep(f1, l1, lblToBid, liveInM, callArityM, retMask);
      return [
        rem,
        xaBeX64LvStep(o0, lMid, lblToBid, liveInM, callArityM, retMask),
        cons(o0, cons(f1, tail(tail(out)))),
        cons(lMid, cons(l1, tail(tail(outLives))))
      ];
    }
  } else if ((pairp(tail(out)) &&
    pairp(tail(tail(out))) &&
    al_truthy(xaBeX64LvLeaDiesP(r, nth(2n, out), nth(2n, outLives))) &&
    al_truthy((() => {
      const m0 = xaBeX64LvStraightRwMask(o0);
      const m1 = xaBeX64LvStraightRwMask(nth(1n, out));
      const rb = (al_wrap((1n << (r & 63n))) | al_wrap((1n << (base & 63n))));
      return (al_bool((m0 >= 0n)) && (al_bool((m1 >= 0n)) && al_bool((((m0 | m1) & rb) === 0n))));
    })()))) {
    const f2 = xaBeX64LvFoldLeaMem(r, base, disp, nth(2n, out));
    if ((f2 === null)) {
      return null;
    } else {
      const res = xaBeX64LvPrependRewritten([f2, nth(1n, out), o0], nth(2n, outLives), tail(tail(tail(out))), tail(tail(tail(outLives))), lblToBid, liveInM, callArityM, retMask);
      return [rem, nth(0n, res), nth(1n, res), nth(2n, res)];
    }
  } else {
    return null;
  }
}

/**
 * The frame bytes `(off . width)` that `ins` stores at `[rbp + off]`, `'all` when it may write any frame slot
 * (rbp-based indexed stores and atomics, string moves, writing rbp or letting the frame address escape), else nil.
 * Stores through any other base register never reach the unescaped frame, as in the forward GPR slot cache.
 */
export function xaBeX64XsFrameWrite(ins: unknown): unknown {
  switch (head(ins)) {
    case 3n:
    case 142n:
    case 96n:
    {
      if ((nth(1n, ins) === 5n)) {
        return cons(nth(2n, ins), 8n);
      } else {
        return null;
      }
    }
    case 136n:
    case 115n:
    {
      if ((nth(1n, ins) === 5n)) {
        return cons(nth(2n, ins), 4n);
      } else {
        return null;
      }
    }
    case 144n:
    {
      if ((nth(1n, ins) === 5n)) {
        return cons(nth(2n, ins), 2n);
      } else {
        return null;
      }
    }
    case 39n:
    {
      if ((nth(1n, ins) === 5n)) {
        return cons(nth(2n, ins), 1n);
      } else {
        return null;
      }
    }
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 190n:
    case 211n:
    case 248n:
    {
      if (((nth(1n, ins) === 5n) || (nth(2n, ins) === 5n))) {
        return sym("all");
      } else {
        return null;
      }
    }
    case 72n:
    case 73n:
    case 74n:
    {
      if ((nth(1n, ins) === 5n)) {
        return sym("all");
      } else {
        return null;
      }
    }
    case 54n:
    case 55n:
    case 243n:
    case 244n:
    {
      return sym("all");
    }
    default:
    {
      if ((al_truthy(xaBeX64ShRbpEscapeP(ins)) || (!((xaBeX64RcsDefMask(ins, null) & 32n) === 0n)))) {
        return sym("all");
      } else {
        return null;
      }
    }
  }
}

/**
 * Same-block XMM fact update for an instruction kept as is: kill slot facts its frame store overlaps and every fact
 * about the XMM register it writes, then record a frame spill `movsd [rbp + off], x` (off within `smin..-8`).
 */
export function xaBeX64XsFwdStep(ins: unknown, smin: unknown, sm: unknown, em: unknown): unknown {
  const w = xaBeX64XsFrameWrite(ins);
  const sm1 = (al_eq(w, sym("all")) ? null : ((w === null) ? sm : xaBeX64XsKillSlot(sm, head(w), tail(w), null)));
  const x = xaBeX64XsDst(ins);
  const sm2 = ((x < 0n) ? sm1 : xaBeX64XsKillReg(sm1, x, null));
  const em2 = ((x < 0n) ? em : xaBeX64XsKillEq(em, x, null));
  if (((head(ins) === 96n) &&
    (nth(1n, ins) === 5n) &&
    (nth(2n, ins) < 0n) &&
    (nth(2n, ins) >= smin) &&
    (!(al_truthy(xaBeX64ListLongerP(sm2, 24n)))))) {
    return cons(cons(cons(nth(2n, ins), nth(3n, ins)), sm2), em2);
  } else {
    return cons(sm2, em2);
  }
}

/**
 * Forward same-block XMM store-to-load forwarding and copy elimination over straight-line code: a reload of a frame
 * slot whose spilled value still sits in an XMM register becomes a register copy (or vanishes), and a copy between
 * registers already holding the same low lane vanishes. Labels, calls, jumps and returns clear every fact; frame
 * slots are raw (non-GC) scalar spills, so no copying-GC update can reach them.
 */
export function xaBeX64XsFwd(xs: unknown, smin: unknown, sm: unknown, em: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 0n) || ((xaBeX64XsClass(op) === 2n) && (!(op === 5n)) && (!(op === 6n))))) {
      return xaBeX64XsFwd(r1, smin, null, null, cons(ins, acc));
    } else if (((op === 95n) && (nth(2n, ins) === 5n) && (nth(3n, ins) < 0n) && (nth(3n, ins) >= smin))) {
      const x = nth(1n, ins);
      const off = nth(3n, ins);
      const y = xaBeX64XsSlotGet(sm, off);
      const sm1 = xaBeX64XsKillReg(sm, x, null);
      const em1 = xaBeX64XsKillEq(em, x, null);
      if ((y === x)) {
        return xaBeX64XsFwd(r1, smin, sm, em, acc);
      } else if ((y >= 0n)) {
        return xaBeX64XsFwd(r1, smin, cons(cons(off, x), sm1), cons(cons(x, y), em1), cons([94n, x, y], acc));
      } else {
        return xaBeX64XsFwd(r1, smin, (al_truthy(xaBeX64ListLongerP(sm1, 24n)) ? null : cons(cons(off, x), sm1)), em1, cons(ins, acc));
      }
    } else if ((((op === 94n) || (op === 152n)) &&
      ((nth(1n, ins) === nth(2n, ins)) || al_truthy(xaBeX64XsEqP(em, nth(1n, ins), nth(2n, ins)))))) {
      return xaBeX64XsFwd(r1, smin, sm, em, acc);
    } else if (((op === 94n) || (op === 152n))) {
      const d = nth(1n, ins);
      return xaBeX64XsFwd(r1, smin, xaBeX64XsKillReg(sm, d, null), cons(cons(d, nth(2n, ins)), xaBeX64XsKillEq(em, d, null)), cons(ins, acc));
    } else {
      const st = xaBeX64XsFwdStep(ins, smin, sm, em);
      return xaBeX64XsFwd(r1, smin, head(st), tail(st), cons(ins, acc));
    }
  }
}

/**
 * Break partial-register false XMM dependencies before `cvtsi2sd d, r` and cross-register `sqrtsd`/`cvtss2sd`/
 * `cvtsd2ss` (`d != s`) by inserting a 0-latency `pxor d, d` (op 168, flag-preserving) unless `prev` already zeroed `d`.
 */
// local
function xaBeX64XsDepBreak(xs: unknown, prev: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const needP = (
      al_bool((op === 92n)) ||
      (
        (al_bool((op === 90n)) || (al_bool((op === 116n)) || al_bool((op === 117n)))) &&
        al_bool((!(nth(1n, ins) === nth(2n, ins))))
      )
    );
    if ((al_truthy(needP) &&
      (!(pairp(prev) &&
        (head(prev) === 168n) &&
        (nth(1n, prev) === nth(1n, ins)) &&
        (nth(2n, prev) === nth(1n, ins)))))) {
      const d = nth(1n, ins);
      return xaBeX64XsDepBreak(tail(xs), ins, cons(ins, cons([168n, d, d], acc)));
    } else {
      return xaBeX64XsDepBreak(tail(xs), ins, cons(ins, acc));
    }
  }
}

/**
 * Rewrite `jb Lf; je Lt; [jmp Lf]` (from ordered FP `==`) to `jne Lf; jb Lf; [jmp Lt]` (dropping `jmp Lt` when `Lt`
 * follows), or to the 2-branch `jne Lf; jae Lt` when `Lf:` is the immediate fallthrough label, so `<` and `>` share
 * one predictable `jne` and the carry branch only fires on NaN (0% taken on finite floats).
 */
// local
function xaBeX64FcmpBrOpt(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const i0 = head(xs);
    const r1 = tail(xs);
    const i1 = (pairp(r1) ? head(r1) : null);
    const r2 = (pairp(r1) ? tail(r1) : null);
    const i2 = (pairp(r2) ? head(r2) : null);
    if (((head(i0) === 5n) &&
      al_equal(nth(1n, i0), "b") &&
      pairp(i1) &&
      (head(i1) === 5n) &&
      al_equal(nth(1n, i1), "e") &&
      (!(al_equal(nth(2n, i0), nth(2n, i1)))) &&
      pairp(i2))) {
      const lf = nth(2n, i0);
      const lt = nth(2n, i1);
      if (((head(i2) === 7n) && al_equal(nth(1n, i2), lf))) {
        const r3 = tail(r2);
        const fallT = (pairp(r3) && (al_bool((head(head(r3)) === 0n)) && al_equal(nth(1n, head(r3)), lt)));
        const a1 = cons([5n, "b", lf], cons([5n, "ne", lf], acc));
        return xaBeX64FcmpBrOpt(r3, (al_truthy(fallT) ? a1 : cons([7n, lt], a1)));
      } else if (((head(i2) === 0n) && al_equal(nth(1n, i2), lf))) {
        return xaBeX64FcmpBrOpt(r2, cons([5n, "ae", lt], cons([5n, "ne", lf], acc)));
      } else {
        return xaBeX64FcmpBrOpt(r1, cons(i0, acc));
      }
    } else {
      return xaBeX64FcmpBrOpt(r1, cons(i0, acc));
    }
  }
}

/**
 * Scalar XMM machine peepholes for a function whose XMM use is purely scalar (never SIMD): same-block XMM
 * store-to-load forwarding and copy elimination (framed functions with an unescaped frame), then block-local XMM
 * liveness rewrites, emitting every remaining `movsd` register copy as a rename-eliminated full `movdqa`, followed by
 * low-mispredict `f64=` branch ordering and partial-XMM dependency breaking (`pxor` before `cvtsi2sd`/`sqrtsd`).
 */
export function xaBeX64XsPeep(ir: unknown, fr: unknown, hasFpGetP: unknown, safeSlotMin: unknown): unknown {
  if ((ir === null)) {
    return ir;
  } else {
    const s1 = (
      (al_truthy(xaBeX64FrHasSimd(fr)) || (!(al_truthy(xaBeX64XsScalarIrP(ir, null)))))
        ? ir
        : (() => {
          const f = (
            (al_truthy(hasFpGetP) || al_truthy(xaBeX64FrFramelessP(fr)))
              ? ir
              : xaBeX64XsFwd(ir, safeSlotMin, null, null, null)
          );
          return xaBeX64XsBwd(reverse(f), 65535n, null, null);
        })()
    );
    return xaBeX64XsDepBreak(xaBeX64FcmpBrOpt(s1, null), null, null);
  }
}

/** Scan template DAG `tdag` to compute node use-counts, `iv-uses`, `ones`/`zero`/`mul` flags, and `mul-inv`. */
// local
function xaBeX64AvxDagInfoLoop(tdag: unknown, i: unknown, n: unknown, uses: unknown, ivUses: unknown, flg: unknown, mulInv: unknown): unknown {
  if ((i >= n)) {
    return [uses, ivUses, nth(0n, flg), nth(1n, flg), nth(2n, flg), mulInv];
  } else {
    const nd = al_vec_ref(tdag, i);
    const tag = head(nd);
    const ones = nth(0n, flg);
    const zr = nth(1n, flg);
    const hmul = nth(2n, flg);
    if ((al_eq(tag, sym("iv")) ||
      al_eq(tag, sym("inv")) ||
      al_eq(tag, sym("ld")) ||
      al_eq(tag, sym("acc")))) {
      return xaBeX64AvxDagInfoLoop(tdag, al_wrap((i + 1n)), n, uses, ivUses, flg, mulInv);
    } else if (al_eq(tag, sym("un"))) {
      const op = nth(1n, nd);
      const a = nth(2n, nd);
      const u1 = i64VecSet(uses, a, al_wrap((al_vec_ref(uses, a) + 1n)));
      return xaBeX64AvxDagInfoLoop(tdag, al_wrap((i + 1n)), n, u1, ivUses, [
        (al_truthy(ones) ? ones : al_eq(op, sym("not"))),
        (al_truthy(zr) ? zr : al_eq(op, sym("neg"))),
        hmul
      ], mulInv);
    } else if (al_eq(tag, sym("sh"))) {
      const a = nth(2n, nd);
      const u1 = i64VecSet(uses, a, al_wrap((al_vec_ref(uses, a) + 1n)));
      return xaBeX64AvxDagInfoLoop(tdag, al_wrap((i + 1n)), n, u1, ivUses, flg, mulInv);
    } else {
      const op = nth(1n, nd);
      const a = nth(2n, nd);
      const b = nth(3n, nd);
      const u1 = i64VecSet(uses, a, al_wrap((al_vec_ref(uses, a) + 1n)));
      const u2 = i64VecSet(u1, b, al_wrap((al_vec_ref(u1, b) + 1n)));
      const mp = al_eq(op, sym("mul"));
      const mi1 = (
        al_truthy(mp)
          ? (() => {
            const na = al_vec_ref(tdag, a);
            const nb = al_vec_ref(tdag, b);
            if (al_eq(head(nb), sym("inv"))) {
              return mapPut(mulInv, nth(1n, nb), true);
            } else if (al_eq(head(na), sym("inv"))) {
              return mapPut(mulInv, nth(1n, na), true);
            } else {
              return mulInv;
            }
          })()
          : mulInv
      );
      return xaBeX64AvxDagInfoLoop(tdag, al_wrap((i + 1n)), n, u2, ivUses, [ones, zr, (al_truthy(hmul) ? hmul : mp)], mi1);
    }
  }
}

/** Add accumulator root references into `uses`. */
// local
function xaBeX64AvxDagAddRoots(roots: unknown, uses: unknown): unknown {
  if ((roots === null)) {
    return uses;
  } else {
    const tid = nth(2n, head(roots));
    return xaBeX64AvxDagAddRoots(tail(roots), i64VecSet(uses, tid, al_wrap((al_vec_ref(uses, tid) + 1n))));
  }
}

/** Sum total DAG uses per deduplicated `iv-vec` index into `iv-uses`. */
// local
function xaBeX64AvxDagSumIvs(tdag: unknown, i: unknown, n: unknown, uses: unknown, ivUses: unknown): unknown {
  if ((i >= n)) {
    return ivUses;
  } else {
    const nd = al_vec_ref(tdag, i);
    return xaBeX64AvxDagSumIvs(tdag, al_wrap((i + 1n)), n, uses, (
      al_eq(head(nd), sym("iv"))
        ? (() => {
          const idx = nth(1n, nd);
          return i64VecSet(ivUses, idx, al_wrap((al_vec_ref(ivUses, idx) + al_vec_ref(uses, i))));
        })()
        : ivUses
    ));
  }
}

/** Build a list `(0 1 k k+1 ... 15)` of free YMM register indices with reserved scratch `0` and `1` first. */
export function xaBeX64AvxFreeList(k: unknown, acc: unknown): unknown {
  if ((k >= 16n)) {
    return cons(0n, cons(1n, reverse(acc)));
  } else {
    return xaBeX64AvxFreeList(al_wrap((k + 1n)), cons(k, acc));
  }
}

/** Allocate sequential YMM registers for list `xs` starting at `nxt`, returning `(list vec-of-ymms next-ymm)`. */
// local
function xaBeX64AvxAllocSeq(xs: unknown, nxt: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return [xaAirListToVec(reverse(acc)), nxt];
  } else {
    return xaBeX64AvxAllocSeq(tail(xs), al_wrap((nxt + 1n)), cons(nxt, acc));
  }
}

/** Allocate sequential YMM registers for each key in `ks`, returning `(list map next-ymm)`. */
// local
function xaBeX64AvxAllocMap(ks: unknown, nxt: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return [m, nxt];
  } else {
    return xaBeX64AvxAllocMap(tail(ks), al_wrap((nxt + 1n)), mapPut(m, head(ks), nxt));
  }
}

/** Extract IV register numbers from `ivs` alist. */
// local
function xaBeX64AvxIvRegs(ivs: unknown, acc: unknown): unknown {
  if ((ivs === null)) {
    return reverse(acc);
  } else {
    return xaBeX64AvxIvRegs(tail(ivs), cons(head(head(ivs)), acc));
  }
}

/**
 * Assign pinned YMM registers (starting at `ymm2`, keeping `ymm0`/`ymm1` always free) for `nv` (`1` or `2`) 4-lane groups.
 * Returns a 10-slot vec: `0:inv-ys 1:mhi-m 2:ones-y 3:zero-y 4:delta-m 5:iv0 6:iv1 7:acc0 8:acc1 9:free`.
 */
// local
function xaBeX64AvxAllocPins(plan: unknown, info: unknown, nv: bigint): unknown {
  const ivVecs = nth(1n, plan);
  const invConsts = nth(2n, plan);
  const accRoots = nth(3n, plan);
  const ivs = nth(4n, plan);
  const onesP = nth(2n, info);
  const zeroP = nth(3n, info);
  const mulInv = nth(5n, info);
  const r0 = xaBeX64AvxAllocSeq(invConsts, 2n, null);
  const r1 = xaBeX64AvxAllocMap(mapKeys(mulInv), nth(1n, r0), new Map());
  const n0 = nth(1n, r1);
  const onesY = (al_truthy(onesP) ? n0 : -1n);
  const n1 = (al_truthy(onesP) ? al_wrap((n0 + 1n)) : n0);
  const zeroY = (al_truthy(zeroP) ? n1 : -1n);
  const n2 = (al_truthy(zeroP) ? al_wrap((n1 + 1n)) : n1);
  const rd = xaBeX64AvxAllocMap(xaBeX64AvxIvRegs(ivs, null), n2, new Map());
  const ri0 = xaBeX64AvxAllocSeq(ivVecs, nth(1n, rd), null);
  const ri1 = ((nv === 2n) ? xaBeX64AvxAllocSeq(ivVecs, nth(1n, ri0), null) : [null, nth(1n, ri0)]);
  const ra0 = xaBeX64AvxAllocSeq(accRoots, nth(1n, ri1), null);
  const ra1 = ((nv === 2n) ? xaBeX64AvxAllocSeq(accRoots, nth(1n, ra0), null) : [null, nth(1n, ra0)]);
  const endY = nth(1n, ra1);
  if ((endY > 16n)) {
    return null;
  } else {
    return [
      nth(0n, r0),
      nth(0n, r1),
      onesY,
      zeroY,
      nth(0n, rd),
      nth(0n, ri0),
      nth(0n, ri1),
      nth(0n, ra0),
      nth(0n, ra1),
      xaBeX64AvxFreeList(endY, null)
    ];
  }
}

/** Emit GPR instructions computing affine `(base pos neg imm)` into `tmp`, prepended onto reversed `acc`. */
// local
function xaBeX64AvxEmitAff(tmp: unknown, base: unknown, pos: unknown, neg: unknown, imm: unknown, acc: unknown): unknown {
  const initSt = ((!(base === null)) ? [cons([1n, tmp, base], acc), pos, imm] : ((!(imm === 0n)) ? [cons([4n, tmp, imm], acc), pos, 0n] : (pairp(pos) ? [cons([1n, tmp, head(pos)], acc), tail(pos), imm] : [cons([163n, tmp, tmp], acc), null, 0n])));
  const a2 = xaBeX64AvxEmitAffOps(tmp, 24n, neg, xaBeX64AvxEmitAffOps(tmp, 23n, nth(1n, initSt), nth(0n, initSt)));
  const remI = nth(2n, initSt);
  if ((remI === 0n)) {
    return a2;
  } else {
    return cons([11n, tmp, remI], a2);
  }
}

/** Emit `(op tmp r)` for each register `r` in `rs`, prepended onto reversed `acc`. */
// local
function xaBeX64AvxEmitAffOps(tmp: unknown, op: unknown, rs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else {
    return xaBeX64AvxEmitAffOps(tmp, op, tail(rs), cons([op, tmp, head(rs)], acc));
  }
}

/** Emit 256-bit AVX2 preheader broadcasts for invariant constants and `vpshufd $0xB1` high-dword multiplier copies. */
export function xaBeX64AvxEmitConsts(ics: unknown, i: unknown, invYs: unknown, mhiM: unknown, tmp: unknown, acc: unknown): unknown {
  if ((ics === null)) {
    return acc;
  } else {
    const ck = head(ics);
    const y = al_vec_ref(invYs, i);
    const a1 = (
      al_eq(head(ck), sym("reg"))
        ? xaBeX64AvxV256Bcast(y, tail(ck), acc)
        : xaBeX64AvxV256BcastImm(y, tail(ck), tmp, acc)
    );
    const mh = (mhiM.get(i) ?? null);
    return xaBeX64AvxEmitConsts(tail(ics), al_wrap((i + 1n)), invYs, mhiM, tmp, ((mh === null) ? a1 : cons([255n, mh, y, 177n], a1)));
  }
}

/** Emit 256-bit `ones` (`vpcmpeqb`) and `zero` (`vpxor`) constant masks when needed by `not`/`neg`. */
export function xaBeX64AvxEmitV256Masks(pins: unknown, acc: unknown): unknown {
  const oy = al_vec_ref(pins, 2n);
  const a1 = ((oy < 0n) ? acc : cons([131n, oy, oy, oy], acc));
  const zy = al_vec_ref(pins, 3n);
  if ((zy < 0n)) {
    return a1;
  } else {
    return cons([113n, zy, zy, zy], a1);
  }
}

/** Broadcast `1 * D` into each IV's delta YMM register `delta-m[r]`. */
// local
function xaBeX64AvxEmitDeltas1(ivs: unknown, deltaM: unknown, tmp: unknown, acc: unknown): unknown {
  if ((ivs === null)) {
    return acc;
  } else {
    const ent = head(ivs);
    const d = tail(ent);
    return xaBeX64AvxEmitDeltas1(tail(ivs), deltaM, tmp, xaBeX64AvxV256Bcast(
      (deltaM.get(head(ent)) ?? null),
      tmp,
      xaBeX64AvxEmitAff(tmp, null, nth(1n, d), nth(2n, d), nth(3n, d), acc)
    ));
  }
}

/** Scale every IV delta YMM in `delta-m` from `1 * D` to `scale-k * D` (`1..4`). */
// local
function xaBeX64AvxScaleDeltas(ivs: unknown, deltaM: unknown, scaleK: bigint, acc: unknown): unknown {
  if ((ivs === null)) {
    return acc;
  } else {
    return xaBeX64AvxScaleDeltas(tail(ivs), deltaM, scaleK, xaBeX64AvxScaleY((deltaM.get(head(head(ivs))) ?? null), scaleK, acc));
  }
}

/** Pack four 64-bit lanes `[r+o0, r+o1, r+o2, r+o3]` into `ymm_y` (`y >= 2`) via 100% VEX ops using scratch `ymm0`/`ymm1`/`tmp`. */
// local
function xaBeX64AvxPack4(y: unknown, r: unknown, o0: unknown, o1: unknown, o2: unknown, o3: unknown, tmp: unknown, acc: unknown): unknown {
  const a0 = cons([259n, y, tmp], xaBeX64AvxEmitAff(tmp, r, nth(1n, o0), nth(2n, o0), nth(3n, o0), acc));
  const a1 = cons(
    [252n, y, y, 0n],
    cons([259n, 0n, tmp], xaBeX64AvxEmitAff(tmp, r, nth(1n, o1), nth(2n, o1), nth(3n, o1), a0))
  );
  const a2 = cons([259n, 0n, tmp], xaBeX64AvxEmitAff(tmp, r, nth(1n, o2), nth(2n, o2), nth(3n, o2), a1));
  const a3 = cons(
    [252n, 0n, 0n, 1n],
    cons([259n, 1n, tmp], xaBeX64AvxEmitAff(tmp, r, nth(1n, o3), nth(2n, o3), nth(3n, o3), a2))
  );
  return cons([257n, y, y, 0n, 1n], a3);
}

/** Pack 4-lane AVX2 IV vectors `iv0` (and `iv1 = iv0 + D` when `nv = 2`), optionally shifting `iv0` by `+D` for hybrid modes. */
// local
function xaBeX64AvxPackIvs(ivVecs: unknown, i: unknown, iv0Ys: unknown, iv1Ys: unknown, deltaM: unknown, nv: bigint, shift0P: unknown, tmp: unknown, acc: unknown): unknown {
  if ((ivVecs === null)) {
    return acc;
  } else {
    const ivk = head(ivVecs);
    const r = nth(0n, ivk);
    const y0 = al_vec_ref(iv0Ys, i);
    const yd = (deltaM.get(r) ?? null);
    const a1 = xaBeX64AvxPack4(y0, r, nth(1n, ivk), nth(2n, ivk), nth(3n, ivk), nth(4n, ivk), tmp, acc);
    const a2 = (al_truthy(shift0P) ? cons([172n, y0, y0, yd], a1) : a1);
    const a3 = ((nv === 2n) ? cons([172n, al_vec_ref(iv1Ys, i), y0, yd], a2) : a2);
    return xaBeX64AvxPackIvs(tail(ivVecs), al_wrap((i + 1n)), iv0Ys, iv1Ys, deltaM, nv, shift0P, tmp, a3);
  }
}

/** Add invariant affine delta `d = (nil pos neg imm)` into GPR `tmp`. */
// local
function xaBeX64AvxEmitAffAdd(tmp: unknown, d: unknown, acc: unknown): unknown {
  const a2 = xaBeX64AvxEmitAffOps(tmp, 24n, nth(2n, d), xaBeX64AvxEmitAffOps(tmp, 23n, nth(1n, d), acc));
  const im = nth(3n, d);
  if ((im === 0n)) {
    return a2;
  } else {
    return cons([11n, tmp, im], a2);
  }
}

/** Emit identity initialization (`0` via `vpxor`, `-1` via `vpcmpeqb`) for each 256-bit AVX2 accumulator in `acc-roots`. */
// local
function xaBeX64AvxEmitAccInits(accRoots: unknown, i: unknown, accYs: unknown, acc: unknown): unknown {
  if ((accRoots === null)) {
    return acc;
  } else {
    const rop = nth(1n, head(accRoots));
    const ya = al_vec_ref(accYs, i);
    return xaBeX64AvxEmitAccInits(tail(accRoots), al_wrap((i + 1n)), accYs, cons((al_eq(rop, sym("and")) ? [131n, ya, ya, ya] : [113n, ya, ya, ya]), acc));
  }
}

/** Emit common 256-bit AVX2 preheader: constants, masks, `1*D` deltas, packed IVs (`iv0`/`iv1`), scaled deltas, and acc inits. */
// local
function xaBeX64AvxEmitV256Pre(plan: unknown, pins: unknown, nv: bigint, shift0P: unknown, scaleK: bigint, tmp: unknown, acc: unknown): unknown {
  const a1 = xaBeX64AvxEmitConsts(nth(2n, plan), 0n, al_vec_ref(pins, 0n), al_vec_ref(pins, 1n), tmp, acc);
  const a2 = xaBeX64AvxEmitV256Masks(pins, a1);
  const a3 = xaBeX64AvxEmitDeltas1(nth(4n, plan), al_vec_ref(pins, 4n), tmp, a2);
  const a4 = xaBeX64AvxPackIvs(nth(1n, plan), 0n, al_vec_ref(pins, 5n), al_vec_ref(pins, 6n), al_vec_ref(pins, 4n), nv, shift0P, tmp, a3);
  const a5 = xaBeX64AvxScaleDeltas(nth(4n, plan), al_vec_ref(pins, 4n), scaleK, a4);
  const a6 = xaBeX64AvxEmitAccInits(nth(3n, plan), 0n, al_vec_ref(pins, 7n), a5);
  if ((nv === 2n)) {
    return xaBeX64AvxEmitAccInits(nth(3n, plan), 0n, al_vec_ref(pins, 8n), a6);
  } else {
    return a6;
  }
}

/** Copy an `i64-vec` of length `n` into a fresh `i64-vec`. */
// local
function xaBeX64AvxCopyIv(src: unknown, i: unknown, n: unknown, dst: unknown): unknown {
  if ((i >= n)) {
    return dst;
  } else {
    return xaBeX64AvxCopyIv(src, al_wrap((i + 1n)), n, i64VecSet(dst, i, al_vec_ref(src, i)));
  }
}

/** Decrement remaining use of `cid`: frees dead temp YMM, or advances IV via `vpaddq` on final consumer. */
// local
function xaBeX64AvxV256Dec(cid: unknown, keepY: unknown, tdag: unknown, ivVecs: unknown, rem: unknown, ivRem: unknown, loc: unknown, ivYs: unknown, deltaM: unknown, free: unknown, acc: unknown): unknown {
  const r1 = al_wrap((al_vec_ref(rem, cid) - 1n));
  const rem1 = i64VecSet(rem, cid, r1);
  const nd = al_vec_ref(tdag, cid);
  const tag = head(nd);
  if (al_eq(tag, sym("iv"))) {
    const idx = nth(1n, nd);
    const ir1 = al_wrap((al_vec_ref(ivRem, idx) - 1n));
    const ivr1 = i64VecSet(ivRem, idx, ir1);
    if ((ir1 === 0n)) {
      const yiv = al_vec_ref(ivYs, idx);
      const yd = (deltaM.get(nth(0n, nth(idx, ivVecs))) ?? null);
      return [rem1, ivr1, free, cons([172n, yiv, yiv, yd], acc)];
    } else {
      return [rem1, ivr1, free, acc];
    }
  } else if ((al_eq(tag, sym("inv")) || al_eq(tag, sym("acc")))) {
    return [rem1, ivRem, free, acc];
  } else if (((r1 === 0n) && (!(al_vec_ref(loc, cid) === keepY)))) {
    return [rem1, ivRem, cons(al_vec_ref(loc, cid), free), acc];
  } else {
    return [rem1, ivRem, free, acc];
  }
}

/** True when DAG node `cid` is a non-pinned temp whose last remaining use is the current op (`rem[cid] == 1`). */
// local
function xaBeX64AvxTempDiesP(cid: unknown, tdag: unknown, rem: unknown): unknown {
  const tag = head(al_vec_ref(tdag, cid));
  return (
    al_bool((!(al_eq(tag, sym("iv"))))) &&
    (
      al_bool((!(al_eq(tag, sym("inv"))))) &&
      (al_bool((!(al_eq(tag, sym("acc"))))) && al_bool((al_vec_ref(rem, cid) === 1n)))
    )
  );
}

/** Emit first-class 256-bit AVX2 64-bit shift or rotate `(op ra k)` (4×64-bit lanes); returns `(list dst rem iv-rem free acc)` or nil. */
// local
function xaBeX64AvxEmitV256Sh(op: unknown, a: unknown, k: unknown, tdag: unknown, ivVecs: unknown, rem: unknown, ivRem: unknown, loc: unknown, ivYs: unknown, deltaM: unknown, free: unknown, acc: unknown): unknown {
  const ra = al_vec_ref(loc, a);
  const reuse = xaBeX64AvxTempDiesP(a, tdag, rem);
  if ((al_eq(op, sym("ror")) && (!(k === 32n)))) {
    if (((free === null) || ((!al_truthy(reuse)) && (tail(free) === null)))) {
      return null;
    } else {
      const t0 = (al_truthy(reuse) ? ra : head(free));
      const t1 = (al_truthy(reuse) ? head(free) : head(tail(free)));
      const f1 = (al_truthy(reuse) ? tail(free) : tail(tail(free)));
      const a1 = cons([174n, t0, t0, t1], cons([253n, t0, ra, k], cons([254n, t1, ra, al_wrap((64n - k))], acc)));
      return cons(t0, xaBeX64AvxV256Dec(a, t0, tdag, ivVecs, rem, ivRem, loc, ivYs, deltaM, cons(t1, f1), a1));
    }
  } else if (((!al_truthy(reuse)) && (free === null))) {
    return null;
  } else {
    const dst = (al_truthy(reuse) ? ra : head(free));
    const f1 = (al_truthy(reuse) ? free : tail(free));
    const ins = (al_eq(op, sym("shr")) ? [253n, dst, ra, k] : (al_eq(op, sym("shl")) ? [254n, dst, ra, k] : [255n, dst, ra, 177n]));
    return cons(
      dst,
      xaBeX64AvxV256Dec(a, dst, tdag, ivVecs, rem, ivRem, loc, ivYs, deltaM, f1, cons(ins, acc))
    );
  }
}

/** Emit first-class 256-bit AVX2 64-bit multiply `(a * b)` mod 2^64 (invariant or variable); returns `(list dst rem iv-rem free acc)` or nil. */
// local
function xaBeX64AvxEmitV256Mul(a: unknown, b: unknown, tdag: unknown, ivVecs: unknown, rem: unknown, ivRem: unknown, loc: unknown, pins: unknown, ivYs: unknown, deltaM: unknown, free: unknown, acc: unknown): unknown {
  const na = al_vec_ref(tdag, a);
  const nb = al_vec_ref(tdag, b);
  const invB = al_eq(head(nb), sym("inv"));
  const invA = (al_bool((!al_truthy(invB))) && al_eq(head(na), sym("inv")));
  if ((al_truthy(invB) || al_truthy(invA))) {
    const xid = (al_truthy(invB) ? a : b);
    const mid = (al_truthy(invB) ? b : a);
    const invIdx = nth(1n, (al_truthy(invB) ? nb : na));
    const rx = al_vec_ref(loc, xid);
    const ym = al_vec_ref(al_vec_ref(pins, 0n), invIdx);
    const ymh = ((al_vec_ref(pins, 1n)).get(invIdx) ?? null);
    const reuseX = xaBeX64AvxTempDiesP(xid, tdag, rem);
    if (((free === null) ||
      (tail(free) === null) ||
      ((!al_truthy(reuseX)) && (tail(tail(free)) === null)))) {
      return null;
    } else {
      const t0 = (al_truthy(reuseX) ? rx : head(free));
      const t1 = (al_truthy(reuseX) ? head(free) : head(tail(free)));
      const t2 = (al_truthy(reuseX) ? head(tail(free)) : nth(2n, free));
      const f1 = (al_truthy(reuseX) ? tail(tail(free)) : tail(tail(tail(free))));
      const a1 = cons(
        [172n, t0, t0, t1],
        cons(
          [254n, t1, t1, 32n],
          cons(
            [172n, t1, t1, t2],
            cons(
              [251n, t1, t1, ym],
              cons([251n, t0, rx, ym], cons([251n, t2, rx, ymh], cons([255n, t1, rx, 177n], acc)))
            )
          )
        )
      );
      const d1 = xaBeX64AvxV256Dec(xid, t0, tdag, ivVecs, rem, ivRem, loc, ivYs, deltaM, cons(t1, cons(t2, f1)), a1);
      const d2 = xaBeX64AvxV256Dec(mid, t0, tdag, ivVecs, nth(0n, d1), nth(1n, d1), loc, ivYs, deltaM, nth(2n, d1), nth(3n, d1));
      return cons(t0, d2);
    }
  } else if (((free === null) || (tail(free) === null) || (tail(tail(free)) === null))) {
    return null;
  } else {
    const ra = al_vec_ref(loc, a);
    const rb = al_vec_ref(loc, b);
    const t0 = head(free);
    const t1 = head(tail(free));
    const t2 = nth(2n, free);
    const f1 = tail(tail(tail(free)));
    const a1 = cons(
      [172n, t0, t0, t1],
      cons(
        [254n, t1, t1, 32n],
        cons(
          [172n, t1, t1, t2],
          cons(
            [251n, t0, ra, rb],
            cons(
              [251n, t2, t2, ra],
              cons([251n, t1, t1, rb], cons([255n, t2, rb, 177n], cons([255n, t1, ra, 177n], acc)))
            )
          )
        )
      )
    );
    const d1 = xaBeX64AvxV256Dec(a, t0, tdag, ivVecs, rem, ivRem, loc, ivYs, deltaM, cons(t1, cons(t2, f1)), a1);
    const d2 = xaBeX64AvxV256Dec(b, t0, tdag, ivVecs, nth(0n, d1), nth(1n, d1), loc, ivYs, deltaM, nth(2n, d1), nth(3n, d1));
    return cons(t0, d2);
  }
}

/** Emit one 256-bit AVX2 template DAG node `i`, returning `(list loc rem iv-rem free acc)` or nil on YMM exhaustion. */
// local
function xaBeX64AvxEmitV256Node(i: unknown, tdag: unknown, ivVecs: unknown, rem: unknown, ivRem: unknown, loc: unknown, pins: unknown, ivYs: unknown, deltaM: unknown, free: unknown, acc: unknown): unknown {
  const nd = al_vec_ref(tdag, i);
  const tag = head(nd);
  if (al_eq(tag, sym("iv"))) {
    return [i64VecSet(loc, i, al_vec_ref(ivYs, nth(1n, nd))), rem, ivRem, free, acc];
  } else if (al_eq(tag, sym("inv"))) {
    return [i64VecSet(loc, i, al_vec_ref(al_vec_ref(pins, 0n), nth(1n, nd))), rem, ivRem, free, acc];
  } else if (al_eq(tag, sym("un"))) {
    const op = nth(1n, nd);
    const a = nth(2n, nd);
    const ra = al_vec_ref(loc, a);
    const reuse = xaBeX64AvxTempDiesP(a, tdag, rem);
    if (((!al_truthy(reuse)) && (free === null))) {
      return null;
    } else {
      const dst = (al_truthy(reuse) ? ra : head(free));
      const f1 = (al_truthy(reuse) ? free : tail(free));
      const ins = (
        al_eq(op, sym("not"))
          ? [113n, dst, ra, al_vec_ref(pins, 2n)]
          : [249n, dst, al_vec_ref(pins, 3n), ra]
      );
      return cons(
        i64VecSet(loc, i, dst),
        xaBeX64AvxV256Dec(a, dst, tdag, ivVecs, rem, ivRem, loc, ivYs, deltaM, f1, cons(ins, acc))
      );
    }
  } else if (al_eq(tag, sym("sh"))) {
    const sr = xaBeX64AvxEmitV256Sh(nth(1n, nd), nth(2n, nd), nth(3n, nd), tdag, ivVecs, rem, ivRem, loc, ivYs, deltaM, free, acc);
    if ((sr === null)) {
      return null;
    } else {
      return cons(i64VecSet(loc, i, head(sr)), tail(sr));
    }
  } else {
    const op = nth(1n, nd);
    const a = nth(2n, nd);
    const b = nth(3n, nd);
    if (al_eq(op, sym("mul"))) {
      const mr = xaBeX64AvxEmitV256Mul(a, b, tdag, ivVecs, rem, ivRem, loc, pins, ivYs, deltaM, free, acc);
      if ((mr === null)) {
        return null;
      } else {
        return cons(i64VecSet(loc, i, head(mr)), tail(mr));
      }
    } else {
      const ra = al_vec_ref(loc, a);
      const rb = al_vec_ref(loc, b);
      const raOk = xaBeX64AvxTempDiesP(a, tdag, rem);
      const rbOk = ((!al_truthy(raOk)) ? xaBeX64AvxTempDiesP(b, tdag, rem) : null);
      const reuse = (al_truthy(raOk) ? raOk : rbOk);
      if (((!al_truthy(reuse)) && (free === null))) {
        return null;
      } else {
        const dst = (al_truthy(raOk) ? ra : (al_truthy(rbOk) ? rb : head(free)));
        const f1 = (al_truthy(reuse) ? free : tail(free));
        const a1 = cons(xaBeX64AvxV256Bin(op, dst, ra, rb), acc);
        const d1 = xaBeX64AvxV256Dec(a, dst, tdag, ivVecs, rem, ivRem, loc, ivYs, deltaM, f1, a1);
        const d2 = xaBeX64AvxV256Dec(b, dst, tdag, ivVecs, nth(0n, d1), nth(1n, d1), loc, ivYs, deltaM, nth(2n, d1), nth(3n, d1));
        return cons(i64VecSet(loc, i, dst), d2);
      }
    }
  }
}

/** Emit all 256-bit AVX2 DAG nodes `0..n-1`, returning `(list loc rem iv-rem free acc)` or nil. */
export function xaBeX64AvxEmitV256Loop(i: unknown, n: unknown, tdag: unknown, ivVecs: unknown, rem: unknown, ivRem: unknown, loc: unknown, pins: unknown, ivYs: unknown, deltaM: unknown, free: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return [loc, rem, ivRem, free, acc];
  } else {
    const r = xaBeX64AvxEmitV256Node(i, tdag, ivVecs, rem, ivRem, loc, pins, ivYs, deltaM, free, acc);
    if ((r === null)) {
      return null;
    } else {
      return xaBeX64AvxEmitV256Loop(al_wrap((i + 1n)), n, tdag, ivVecs, nth(1n, r), nth(2n, r), nth(0n, r), pins, ivYs, deltaM, nth(3n, r), nth(4n, r));
    }
  }
}

/** Fold each DAG accumulator root into its 256-bit AVX2 accumulator `acc-ys[j]`. */
// local
function xaBeX64AvxEmitV256Accs(roots: unknown, j: unknown, tdag: unknown, ivVecs: unknown, rem: unknown, ivRem: unknown, loc: unknown, ivYs: unknown, deltaM: unknown, accYs: unknown, free: unknown, acc: unknown): unknown {
  if ((roots === null)) {
    return acc;
  } else {
    const rt = head(roots);
    const rop = nth(1n, rt);
    const tid = nth(2n, rt);
    const ya = al_vec_ref(accYs, j);
    const ins = xaBeX64AvxV256Bin(rop, ya, ya, al_vec_ref(loc, tid));
    const d1 = xaBeX64AvxV256Dec(tid, -1n, tdag, ivVecs, rem, ivRem, loc, ivYs, deltaM, free, cons(ins, acc));
    return xaBeX64AvxEmitV256Accs(tail(roots), al_wrap((j + 1n)), tdag, ivVecs, nth(0n, d1), nth(1n, d1), loc, ivYs, deltaM, accYs, nth(2n, d1), nth(3n, d1));
  }
}

/** Emit one complete 4-lane 256-bit AVX2 DAG body + accumulator updates; returns reversed IR or nil. */
// local
function xaBeX64AvxEmitV256Dag(plan: unknown, info: unknown, pins: unknown, ivYs: unknown, deltaM: unknown, accYs: unknown, free: unknown, acc: unknown): unknown {
  const tdag = nth(0n, plan);
  const nt = al_len(tdag);
  const ivVecs = nth(1n, plan);
  const ni = xaListLen(ivVecs);
  const rem = xaBeX64AvxCopyIv(nth(0n, info), 0n, nt, new Array(al_idx(nt)).fill(0n));
  const ivRem = xaBeX64AvxCopyIv(nth(1n, info), 0n, ni, new Array(al_idx(ni)).fill(0n));
  const r = xaBeX64AvxEmitV256Loop(0n, nt, tdag, ivVecs, rem, ivRem, new Array(al_idx(nt)).fill(-1n), pins, ivYs, deltaM, free, acc);
  if ((r === null)) {
    return null;
  } else {
    return xaBeX64AvxEmitV256Accs(nth(3n, plan), 0n, tdag, ivVecs, nth(1n, r), nth(2n, r), nth(0n, r), ivYs, deltaM, accYs, nth(3n, r), nth(4n, r));
  }
}

/** Decrement scalar DAG node use in hybrid emitter; advances scalar IV on final use unless ping-pong already stepped it. */
// local
function xaBeX64AvxScDec(cid: unknown, keepR: unknown, tdag: unknown, invConsts: unknown, rem: unknown, loc: unknown, ppP: unknown, ivStep: unknown, free: unknown, acc: unknown): unknown {
  const r1 = al_wrap((al_vec_ref(rem, cid) - 1n));
  const rem1 = i64VecSet(rem, cid, r1);
  const tag = head(al_vec_ref(tdag, cid));
  const pinP = (
    (al_eq(tag, sym("iv")) && al_bool((!al_truthy(ppP)))) ||
    (
      al_eq(tag, sym("inv")) &&
      al_eq(head(nth(nth(1n, al_vec_ref(tdag, cid)), invConsts)), sym("reg"))
    )
  );
  if ((al_eq(tag, sym("iv")) && (!al_truthy(ppP)) && (r1 === 0n))) {
    return [rem1, free, cons(ivStep, acc)];
  } else if ((al_truthy(pinP) || (!(r1 === 0n)) || (al_vec_ref(loc, cid) === keepR))) {
    return [rem1, free, acc];
  } else {
    return [rem1, cons(al_vec_ref(loc, cid), free), acc];
  }
}

/** True when scalar DAG node `cid` is a modifiable temp dying at this use (`rem[cid] == 1`). */
// local
function xaBeX64AvxScDiesP(cid: unknown, tdag: unknown, invConsts: unknown, rem: unknown, ppP: unknown): unknown {
  const nd = al_vec_ref(tdag, cid);
  return (
    (al_vec_ref(rem, cid) === 1n)
      ? al_or(
        (al_eq(head(nd), sym("iv")) ? ppP : null),
        () => (
          al_bool((!(al_eq(head(nd), sym("iv"))))) &&
          al_bool((!(al_eq(head(nd), sym("inv")) && al_eq(head(nth(nth(1n, nd), invConsts)), sym("reg")))))
        )
      )
      : null
  );
}

/** Emit one scalar GPR DAG node `i` for a hybrid scalar lane; returns `(list loc rem free acc)` or nil. */
// local
function xaBeX64AvxEmitScNode(i: unknown, tdag: unknown, invConsts: unknown, rem: unknown, loc: unknown, rIv: unknown, ppP: unknown, ivStep: unknown, free: unknown, acc: unknown): unknown {
  const nd = al_vec_ref(tdag, i);
  const tag = head(nd);
  if (al_eq(tag, sym("iv"))) {
    return [i64VecSet(loc, i, rIv), rem, free, acc];
  } else if (al_eq(tag, sym("inv"))) {
    const ck = nth(nth(1n, nd), invConsts);
    if (al_eq(head(ck), sym("reg"))) {
      return [i64VecSet(loc, i, tail(ck)), rem, free, acc];
    } else if ((free === null)) {
      return null;
    } else {
      const dst = head(free);
      return [i64VecSet(loc, i, dst), rem, tail(free), cons([4n, dst, tail(ck)], acc)];
    }
  } else if ((al_eq(tag, sym("un")) || al_eq(tag, sym("sh")))) {
    const op = nth(1n, nd);
    const a = nth(2n, nd);
    const ra = al_vec_ref(loc, a);
    const reuse = xaBeX64AvxScDiesP(a, tdag, invConsts, rem, ppP);
    if (((!al_truthy(reuse)) && (free === null))) {
      return null;
    } else {
      const dst = (al_truthy(reuse) ? ra : head(free));
      const f1 = (al_truthy(reuse) ? free : tail(free));
      const a0 = (al_truthy(reuse) ? acc : cons([1n, dst, ra], acc));
      const ins = (al_eq(op, sym("not")) ? [62n, dst] : (al_eq(op, sym("neg")) ? [61n, dst] : (al_eq(op, sym("shl")) ? [34n, dst, nth(3n, nd)] : (al_eq(op, sym("shr")) ? [35n, dst, nth(3n, nd)] : [183n, dst, nth(3n, nd)]))));
      const d1 = xaBeX64AvxScDec(a, dst, tdag, invConsts, rem, loc, ppP, ivStep, f1, cons(ins, a0));
      return cons(i64VecSet(loc, i, dst), d1);
    }
  } else {
    const op = nth(1n, nd);
    const a = nth(2n, nd);
    const b = nth(3n, nd);
    const ra = al_vec_ref(loc, a);
    const rb = al_vec_ref(loc, b);
    const raOk = xaBeX64AvxScDiesP(a, tdag, invConsts, rem, ppP);
    const rbOk = (
      (!al_truthy(raOk))
        ? ((!(al_eq(op, sym("sub")))) ? xaBeX64AvxScDiesP(b, tdag, invConsts, rem, ppP) : null)
        : null
    );
    const reuse = (al_truthy(raOk) ? raOk : rbOk);
    if (((!al_truthy(reuse)) && (free === null))) {
      return null;
    } else {
      const dst = (al_truthy(raOk) ? ra : (al_truthy(rbOk) ? rb : head(free)));
      const f1 = (al_truthy(reuse) ? free : tail(free));
      const a1 = (al_truthy(raOk) ? cons(xaBeX64AvxScBin(op, ra, rb), acc) : (al_truthy(rbOk) ? cons(xaBeX64AvxScBin(op, rb, ra), acc) : cons(xaBeX64AvxScBin(op, dst, rb), cons([1n, dst, ra], acc))));
      const d1 = xaBeX64AvxScDec(a, dst, tdag, invConsts, rem, loc, ppP, ivStep, f1, a1);
      const d2 = xaBeX64AvxScDec(b, dst, tdag, invConsts, nth(0n, d1), loc, ppP, ivStep, nth(1n, d1), nth(2n, d1));
      return cons(i64VecSet(loc, i, dst), d2);
    }
  }
}

/** Loop emitting all scalar DAG nodes `0..n-1` for one hybrid scalar lane. */
// local
function xaBeX64AvxEmitScLoop(i: unknown, n: unknown, tdag: unknown, invConsts: unknown, rem: unknown, loc: unknown, rIv: unknown, ppP: unknown, ivStep: unknown, free: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return [loc, rem, free, acc];
  } else {
    const r = xaBeX64AvxEmitScNode(i, tdag, invConsts, rem, loc, rIv, ppP, ivStep, free, acc);
    if ((r === null)) {
      return null;
    } else {
      return xaBeX64AvxEmitScLoop(al_wrap((i + 1n)), n, tdag, invConsts, nth(1n, r), nth(0n, r), rIv, ppP, ivStep, nth(2n, r), nth(3n, r));
    }
  }
}

/** Emit one complete scalar lane for single-IV/single-acc hybrid loop, returning forward IR list or nil. */
// local
function xaBeX64AvxEmitScLane(plan: unknown, info: unknown, rIv: unknown, ppP: unknown, ivStep: unknown, rAcc: unknown, free: unknown): unknown {
  const tdag = nth(0n, plan);
  const nt = al_len(tdag);
  const invConsts = nth(2n, plan);
  const rt = head(nth(3n, plan));
  const rop = nth(1n, rt);
  const tid = nth(2n, rt);
  const rem = xaBeX64AvxCopyIv(nth(0n, info), 0n, nt, new Array(al_idx(nt)).fill(0n));
  const a0 = (al_truthy(ppP) ? [ivStep] : null);
  const r = xaBeX64AvxEmitScLoop(0n, nt, tdag, invConsts, rem, new Array(al_idx(nt)).fill(-1n), rIv, ppP, ivStep, free, a0);
  if ((r === null)) {
    return null;
  } else {
    const loc = nth(0n, r);
    const a1 = cons(xaBeX64AvxScBin(rop, rAcc, al_vec_ref(loc, tid)), nth(3n, r));
    const d1 = xaBeX64AvxScDec(tid, -1n, tdag, invConsts, nth(1n, r), loc, ppP, ivStep, nth(2n, r), a1);
    return reverse(nth(2n, d1));
  }
}

/** Split forward instruction list `xs` by taking up to `k` elements onto reversed `acc`; returns `(cons new-acc rest)`. */
// local
function xaBeX64AvxTakeRev(xs: unknown, k: bigint, acc: unknown): unknown {
  if (((xs === null) || (k <= 0n))) {
    return cons(acc, xs);
  } else {
    return xaBeX64AvxTakeRev(tail(xs), al_wrap((k - 1n)), cons(head(xs), acc));
  }
}

/** Interleave forward AVX2 instruction list `vxs` evenly across a list of forward scalar lane lists `slanes` onto reversed `acc`. */
export function xaBeX64AvxInterleave(slanes: unknown, vxs: unknown, nRem: bigint, acc: unknown): unknown {
  if ((slanes === null)) {
    return xaRevPrepend(vxs, acc);
  } else {
    const a1 = xaRevPrepend(head(slanes), acc);
    const vlen = xaListLen(vxs);
    const q = ((nRem <= 1n) ? vlen : al_div(al_wrap((vlen + al_wrap((nRem - 1n)))), nRem));
    const tk = xaBeX64AvxTakeRev(vxs, q, a1);
    return xaBeX64AvxInterleave(tail(slanes), tail(tk), al_wrap((nRem - 1n)), head(tk));
  }
}

/** Collect bitmask of GPRs referenced as `(reg . r)` inside `inv-consts`. */
// local
function xaBeX64AvxInvRegMask(ics: unknown, m: unknown): unknown {
  if ((ics === null)) {
    return m;
  } else {
    const ck = head(ics);
    return xaBeX64AvxInvRegMask(tail(ics), (al_eq(head(ck), sym("reg")) ? (m | al_wrap((1n << (tail(ck) & 63n)))) : m));
  }
}

/** Collect all caller-saved GPRs in `cands` whose bit is 0 in `mask`. */
// local
function xaBeX64AvxFreeGprs(mask: unknown, cands: unknown, acc: unknown): unknown {
  if ((cands === null)) {
    return reverse(acc);
  } else {
    return xaBeX64AvxFreeGprs(mask, tail(cands), (((mask & al_wrap((1n << (head(cands) & 63n)))) === 0n) ? cons(head(cands), acc) : acc));
  }
}

/** Pair up to `need` stashable GPRs from `cands` (absent from `forbid`) with spare XMMs (keeping `>= 3` XMMs free). */
// local
function xaBeX64AvxStashGprs(cands: unknown, forbid: unknown, freeXs: unknown, need: bigint, acc: unknown): unknown {
  if (((cands === null) || (need <= 0n) || (xaListLen(freeXs) <= 3n))) {
    return [reverse(acc), freeXs];
  } else {
    const r = head(cands);
    if ((!((forbid & al_wrap((1n << (r & 63n)))) === 0n))) {
      return xaBeX64AvxStashGprs(tail(cands), forbid, freeXs, need, acc);
    } else {
      const rx = reverse(freeXs);
      const xs = head(rx);
      const f1 = reverse(tail(rx));
      return xaBeX64AvxStashGprs(tail(cands), (forbid | al_wrap((1n << (r & 63n)))), f1, al_wrap((need - 1n)), cons(cons(r, xs), acc));
    }
  }
}

/** Emit `(259 x r)` (`vmovq xmm, r`) saves for stashed `(r . x)` pairs, prepended onto reversed `acc`. */
// local
function xaBeX64AvxEmitStashes(stashes: unknown, acc: unknown): unknown {
  if ((stashes === null)) {
    return acc;
  } else {
    return xaBeX64AvxEmitStashes(tail(stashes), cons([259n, tail(head(stashes)), head(head(stashes))], acc));
  }
}

/** Emit `(260 r x)` (`vmovq r, xmm`) restores for stashed `(r . x)` pairs, prepended onto reversed `acc`. */
// local
function xaBeX64AvxEmitRestores(stashes: unknown, acc: unknown): unknown {
  if ((stashes === null)) {
    return acc;
  } else {
    return xaBeX64AvxEmitRestores(tail(stashes), cons([260n, head(head(stashes)), tail(head(stashes))], acc));
  }
}

/** Emit scalar accumulator identity init (`xor r, r` for xor/add/or, `mov r, -1` for and) onto reversed `acc`. */
// local
function xaBeX64AvxInitScAcc(r: unknown, rop: unknown, acc: unknown): unknown {
  return cons((al_eq(rop, sym("and")) ? [4n, r, -1n] : [163n, r, r]), acc);
}

/** Merge 2nd-group 256-bit AVX2 accumulators `acc1-ys` into `acc0-ys`. */
// local
function xaBeX64AvxMergeAccs(roots: unknown, j: unknown, acc0Ys: unknown, acc1Ys: unknown, acc: unknown): unknown {
  if ((roots === null)) {
    return acc;
  } else {
    const rop = nth(1n, head(roots));
    const y0 = al_vec_ref(acc0Ys, j);
    const y1 = al_vec_ref(acc1Ys, j);
    return xaBeX64AvxMergeAccs(tail(roots), al_wrap((j + 1n)), acc0Ys, acc1Ys, cons(xaBeX64AvxV256Bin(rop, y0, y0, y1), acc));
  }
}

/** Horizontally reduce each 4-lane 256-bit AVX2 accumulator `acc0-ys[j]` into its scalar GPR `r` via scratch `ymm0`/`tmp`. */
// local
function xaBeX64AvxHreduceAccs(roots: unknown, j: unknown, acc0Ys: unknown, tmp: unknown, acc: unknown): unknown {
  if ((roots === null)) {
    return acc;
  } else {
    const rt = head(roots);
    const r = nth(0n, rt);
    const rop = nth(1n, rt);
    const y0 = al_vec_ref(acc0Ys, j);
    const a1 = cons(
      xaBeX64AvxScBin(rop, r, tmp),
      cons(
        [260n, tmp, y0],
        cons(
          xaBeX64AvxV256Bin(rop, y0, y0, 0n),
          cons([255n, 0n, y0, 238n], cons(xaBeX64AvxV256Bin(rop, y0, y0, 0n), cons([258n, 0n, y0, 1n], acc)))
        )
      )
    );
    return xaBeX64AvxHreduceAccs(tail(roots), al_wrap((j + 1n)), acc0Ys, tmp, a1);
  }
}

/** Locate the first `iv-vec` entry whose base GPR is `r`, returning `(cons index lane0-offset)`. */
// local
function xaBeX64AvxFindIvVec(r: unknown, ivVecs: unknown, i: unknown): unknown {
  if ((nth(0n, head(ivVecs)) === r)) {
    return cons(i, nth(1n, head(ivVecs)));
  } else {
    return xaBeX64AvxFindIvVec(r, tail(ivVecs), al_wrap((i + 1n)));
  }
}

/** Recover final scalar value for each IV `r` as `lane0(ymmIV0) - off_0` (exact mod 2^64). */
// local
function xaBeX64AvxRecoverIvs(ivs: unknown, ivVecs: unknown, iv0Ys: unknown, tmp: unknown, acc: unknown): unknown {
  if ((ivs === null)) {
    return acc;
  } else {
    const r = head(head(ivs));
    const ivInfo = xaBeX64AvxFindIvVec(r, ivVecs, 0n);
    const o0 = tail(ivInfo);
    const a1 = cons([260n, r, al_vec_ref(iv0Ys, head(ivInfo))], acc);
    const a2 = (
      (pairp(nth(1n, o0)) || pairp(nth(2n, o0)) || (!(nth(3n, o0) === 0n)))
        ? cons([24n, r, tmp], xaBeX64AvxEmitAff(tmp, null, nth(1n, o0), nth(2n, o0), nth(3n, o0), a1))
        : a1
    );
    return xaBeX64AvxRecoverIvs(tail(ivs), ivVecs, iv0Ys, tmp, a2);
  }
}

/** Recover scalar IV `r` directly from live scalar `r = s_final + o0` as `r - o0` via `tmp`. */
// local
function xaBeX64AvxRecoverScIv(r: unknown, o0: unknown, tmp: unknown, acc: unknown): unknown {
  if ((pairp(nth(1n, o0)) || pairp(nth(2n, o0)) || (!(nth(3n, o0) === 0n)))) {
    return cons([24n, r, tmp], xaBeX64AvxEmitAff(tmp, null, nth(1n, o0), nth(2n, o0), nth(3n, o0), acc));
  } else {
    return acc;
  }
}

/** Emit trip-count guard jumping to `skip-lbl` unless strictly more than `4 * vstep` counter units remain. */
// local
function xaBeX64AvxEmitGuard(kind: unknown, cnt: unknown, vstep0: unknown, lim: unknown, tmp: unknown, skipLbl: unknown, acc: unknown): unknown {
  return xaBeX64AvxEmitGuardK(kind, cnt, (
    (al_eq(kind, sym("jl-i")) && (!(al_truthy(xaBeX64I32Fits((lim - (4n * vstep0)))))))
      ? vstep0
      : al_wrap((4n * vstep0))
  ), lim, tmp, skipLbl, acc);
}

/** Emit the guard of `xa-be-x64-avx-emit-guard` for minimum remaining counter units `vstep`. */
// local
function xaBeX64AvxEmitGuardK(kind: unknown, cnt: unknown, vstep: unknown, lim: unknown, tmp: unknown, skipLbl: unknown, acc: unknown): unknown {
  switch (kind) {
    case sym("js"):
    {
      return cons([5n, "ge", skipLbl], cons([10n, cnt, al_wrap((0n - vstep))], acc));
    }
    case sym("jl-i"):
    {
      return cons([5n, "ge", skipLbl], cons([10n, cnt, al_wrap((lim - vstep))], acc));
    }
    case sym("jl-r"):
    {
      return cons(
        [5n, "le", skipLbl],
        cons([10n, tmp, vstep], cons([5n, "o", skipLbl], cons([24n, tmp, cnt], cons([1n, tmp, lim], acc))))
      );
    }
    case sym("jl-m"):
    {
      return cons(
        [5n, "le", skipLbl],
        cons(
          [10n, tmp, vstep],
          cons([5n, "o", skipLbl], cons([24n, tmp, cnt], cons([2n, tmp, 5n, head(lim)], acc)))
        )
      );
    }
    default:
    {
      return cons([5n, "le", skipLbl], cons([10n, cnt, vstep], acc));
    }
  }
}

/** Emit counter bias (`js`/`jg`/`jne1`) or `tmp = lim - vstep` (`jl-r`/`jl-m`) right before entering a stepped loop. */
// local
function xaBeX64AvxEmitBias(kind: unknown, cnt: unknown, vstep: unknown, lim: unknown, tmp: unknown, acc: unknown): unknown {
  switch (kind) {
    case sym("js"):
    {
      return cons([11n, cnt, vstep], acc);
    }
    case sym("jl-r"):
    {
      return cons([12n, tmp, vstep], cons([1n, tmp, lim], acc));
    }
    case sym("jl-m"):
    {
      return cons([12n, tmp, vstep], cons([2n, tmp, 5n, head(lim)], acc));
    }
    case sym("jg"):
    case sym("jne1"):
    {
      return cons([12n, cnt, vstep], acc);
    }
    default:
    {
      return acc;
    }
  }
}

/** Emit counter unbias after exiting a biased loop. */
// local
function xaBeX64AvxEmitUnbias(kind: unknown, cnt: unknown, vstep: unknown, acc: unknown): unknown {
  switch (kind) {
    case sym("js"):
    {
      return cons([12n, cnt, vstep], acc);
    }
    case sym("jg"):
    case sym("jne1"):
    {
      return cons([11n, cnt, vstep], acc);
    }
    default:
    {
      return acc;
    }
  }
}

/** Emit backedge latch for a biased stepped loop. */
// local
function xaBeX64AvxEmitLatch(kind: unknown, cnt: unknown, vstep: unknown, lim: unknown, tmp: unknown, lbl: unknown, acc: unknown): unknown {
  switch (kind) {
    case sym("js"):
    {
      return cons([5n, "s", lbl], cons([11n, cnt, vstep], acc));
    }
    case sym("jl-i"):
    {
      return cons([5n, "l", lbl], cons([10n, cnt, al_wrap((lim - vstep))], cons([11n, cnt, vstep], acc)));
    }
    case sym("jl-r"):
    case sym("jl-m"):
    {
      return cons([5n, "l", lbl], cons([22n, cnt, tmp], cons([11n, cnt, vstep], acc)));
    }
    default:
    {
      return cons([5n, "g", lbl], cons([12n, cnt, vstep], acc));
    }
  }
}

/** Rewrite `orig-loop` (instructions between `L_hdr` and its backedge) with its backedge targeting `l-sc`. */
export function xaBeX64AvxRetargetSc(origRev: unknown, lSc: unknown): unknown {
  const jcc = head(origRev);
  return reverse(cons([head(jcc), nth(1n, jcc), lSc], tail(origRev)));
}

/** Allocate `k` module-unique numeric local labels from `cmod`, returning `(cons lbls new-cmod)`. */
export function xaBeX64AvxAllocLbls(k: bigint, cmod: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return cons(reverse(acc), cmod);
  } else {
    const lp = xaCmodLabel(".Lavx_", cmod);
    return xaBeX64AvxAllocLbls(al_wrap((k - 1n)), tail(lp), cons(head(lp), acc));
  }
}

/** Count `(iv ...)` nodes in `tdag`; hybrid scalar modes require exactly one `(iv 0)` node (at index 0). */
// local
function xaBeX64AvxCountIvNodes(tdag: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaBeX64AvxCountIvNodes(tdag, al_wrap((i + 1n)), n, (al_eq(head(al_vec_ref(tdag, i)), sym("iv")) ? al_wrap((acc + 1n)) : acc));
  }
}

/** Compute bitmask of all GPRs in list `rs`. */
// local
function xaBeX64AvxRegListMask(rs: unknown, m: unknown): unknown {
  if ((rs === null)) {
    return m;
  } else {
    return xaBeX64AvxRegListMask(tail(rs), (m | al_wrap((1n << (head(rs) & 63n)))));
  }
}

/**
 * Emit a pair of zero-mov Mode-1 scalar lanes `(r0, stp0)` and `(r1, stp1)`; when `a1 < 0` and both results land in
 * `r0`/`r1`, tree-fold `(r1 rop r0)` then `(a0 rop r1)` to halve the `a0` dependency chain with zero extra GPRs/insns.
 */
// local
function xaBeX64AvxEmitPpPair(plan: unknown, info: unknown, r0: unknown, stp0: unknown, r1: unknown, stp1: unknown, a0: unknown, a1: unknown): unknown {
  const tdag = nth(0n, plan);
  const nt = al_len(tdag);
  const ics = nth(2n, plan);
  const rt = head(nth(3n, plan));
  const rop = nth(1n, rt);
  const tid = nth(2n, rt);
  const rem0 = xaBeX64AvxCopyIv(nth(0n, info), 0n, nt, new Array(al_idx(nt)).fill(0n));
  const rem1 = xaBeX64AvxCopyIv(nth(0n, info), 0n, nt, new Array(al_idx(nt)).fill(0n));
  const c0 = xaBeX64AvxEmitScLoop(0n, nt, tdag, ics, rem0, new Array(al_idx(nt)).fill(-1n), r0, true, stp0, null, [stp0]);
  const c1 = (
    (c0 === null)
      ? null
      : xaBeX64AvxEmitScLoop(0n, nt, tdag, ics, rem1, new Array(al_idx(nt)).fill(-1n), r1, true, stp1, null, [stp1])
  );
  if ((c1 === null)) {
    return null;
  } else {
    const k0 = al_vec_ref(nth(0n, c0), tid);
    const k1 = al_vec_ref(nth(0n, c1), tid);
    if (((a1 < 0n) && (k0 === r0) && (k1 === r1) && (!(r0 === r1)))) {
      return [
        reverse(nth(3n, c0)),
        reverse(cons(xaBeX64AvxScBin(rop, a0, r1), cons(xaBeX64AvxScBin(rop, r1, r0), nth(3n, c1))))
      ];
    } else {
      return [
        reverse(cons(xaBeX64AvxScBin(rop, a0, k0), nth(3n, c0))),
        reverse(cons(xaBeX64AvxScBin(rop, ((a1 >= 0n) ? a1 : a0), k1), nth(3n, c1)))
      ];
    }
  }
}

/** Build Hybrid Mode 1 (`8s + 16v` zero-mov 2-round ping-pong = 24 lanes/iter, `vstep = 6 * step`), or nil. */
// local
function xaBeX64AvxTryHybPp(lHdr: unknown, latch: unknown, plan: unknown, info: unknown, origRev: unknown, freeGs: unknown, forbidSt: unknown, tmp: unknown, cmod: unknown): unknown {
  const kind = nth(0n, latch);
  const cnt = nth(1n, latch);
  const step = nth(2n, latch);
  const lim = nth(3n, latch);
  const tdag = nth(0n, plan);
  const ivVecs = nth(1n, plan);
  const accRoots = nth(3n, plan);
  const ivs = nth(4n, plan);
  const u = nth(5n, plan);
  const s6 = al_wrap((6n * step));
  const ok = (
    (u === 4n)
      ? (
        (xaListLen(ivs) === 1n)
          ? (
            (xaListLen(ivVecs) === 1n)
              ? (
                (xaListLen(accRoots) === 1n)
                  ? (
                    (xaBeX64AvxCountIvNodes(tdag, 0n, al_len(tdag), 0n) === 1n)
                      ? (
                        al_eq(head(al_vec_ref(tdag, 0n)), sym("iv"))
                          ? (
                            (!(al_truthy(nth(4n, info))))
                              ? (
                                (al_len(tdag) <= 6n)
                                  ? (
                                    (al_vec_ref(nth(0n, info), 0n) === 1n)
                                      ? (
                                        (xaListLen(freeGs) >= 4n)
                                          ? (
                                            al_truthy(xaBeX64I32Fits((6n * step)))
                                              ? ((!(al_eq(kind, sym("jl-i")))) ? true : xaBeX64I32Fits((lim - (6n * step))))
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
  );
  if ((!al_truthy(ok))) {
    return null;
  } else {
    const pins = xaBeX64AvxAllocPins(plan, info, 2n);
    if ((pins === null)) {
      return null;
    } else {
      const s0 = head(head(ivs));
      const d = tail(head(ivs));
      const ivk = head(ivVecs);
      const o0 = nth(1n, ivk);
      const o1 = nth(2n, ivk);
      const o2 = nth(3n, ivk);
      const o3 = nth(4n, ivk);
      const a0 = nth(0n, head(accRoots));
      const rop = nth(1n, head(accRoots));
      const s1 = nth(0n, freeGs);
      const s2 = nth(1n, freeGs);
      const s3 = nth(2n, freeGs);
      const st12 = nth(3n, freeGs);
      const restGs = tail(tail(tail(tail(freeGs))));
      const needSt = al_wrap((3n - xaListLen(restGs)));
      const fb = (forbidSt | xaBeX64AvxRegListMask(freeGs, 0n));
      const sr = (
        (needSt > 0n)
          ? xaBeX64AvxStashGprs([7n, 8n, 9n, 10n, 11n, 0n, 1n, 2n, 6n], fb, al_vec_ref(pins, 9n), needSt, null)
          : [null, al_vec_ref(pins, 9n)]
      );
      const stashes = nth(0n, sr);
      const fys = nth(1n, sr);
      const pool = xaAppendFast(restGs, xaBeX64AvxIvRegs(stashes, null));
      if ((xaListLen(pool) < 2n)) {
        return null;
      } else {
        const p0 = nth(0n, pool);
        const p1 = nth(1n, pool);
        const a1 = ((xaListLen(pool) >= 3n) ? nth(2n, pool) : -1n);
        const q0 = xaBeX64AvxEmitPpPair(plan, info, s0, [148n, p0, s0, st12, 0n, 0n], s1, [148n, p1, s1, st12, 0n, 0n], a0, a1);
        const q1 = (
          (q0 === null)
            ? null
            : xaBeX64AvxEmitPpPair(plan, info, s2, [148n, s0, s2, st12, 0n, 0n], s3, [148n, s1, s3, st12, 0n, 0n], a0, a1)
        );
        const q2 = (
          (q1 === null)
            ? null
            : xaBeX64AvxEmitPpPair(plan, info, s0, [148n, s2, s0, st12, 0n, 0n], s1, [148n, s3, s1, st12, 0n, 0n], a0, a1)
        );
        const q3 = (
          (q2 === null)
            ? null
            : xaBeX64AvxEmitPpPair(plan, info, p0, [148n, s0, p0, st12, 0n, 0n], p1, [148n, s1, p1, st12, 0n, 0n], a0, a1)
        );
        const v0 = xaBeX64AvxEmitV256Dag(plan, info, pins, al_vec_ref(pins, 5n), al_vec_ref(pins, 4n), al_vec_ref(pins, 7n), fys, null);
        const v1 = xaBeX64AvxEmitV256Dag(plan, info, pins, al_vec_ref(pins, 6n), al_vec_ref(pins, 4n), al_vec_ref(pins, 8n), fys, null);
        if (((q3 === null) || (v0 === null) || (v1 === null))) {
          return null;
        } else {
          const al = xaBeX64AvxAllocLbls(2n, cmod, null);
          const ls = head(al);
          const cm1 = tail(al);
          const lHyb = nth(0n, ls);
          const lSc = nth(1n, ls);
          const jlrP = al_eq(kind, sym("jl-r"));
          const p00 = (
            al_truthy(jlrP)
              ? cons([5n, "o", lSc], cons([11n, tmp, s6], cons([1n, tmp, lim], [[0n, lHdr]])))
              : [[0n, lHdr]]
          );
          const p0_2 = xaBeX64AvxEmitGuard(kind, cnt, s6, lim, tmp, lSc, p00);
          const p1_2 = cons([5n, "e", lSc], cons([28n, tmp, tmp], cons([16n, tmp, "rt_has_avx2_fma"], p0_2)));
          const p2 = xaBeX64AvxEmitV256Pre(plan, pins, 2n, true, 3n, tmp, p1_2);
          const p3 = xaBeX64AvxEmitAff(s1, s0, nth(1n, o1), nth(2n, o1), nth(3n, o1), p2);
          const p4 = xaBeX64AvxEmitAff(s2, s0, nth(1n, o2), nth(2n, o2), nth(3n, o2), p3);
          const p5 = xaBeX64AvxEmitAff(s3, s0, nth(1n, o3), nth(2n, o3), nth(3n, o3), p4);
          const p6 = xaBeX64AvxEmitAffAdd(s0, o0, p5);
          const p7 = cons(
            [148n, st12, st12, st12, 1n, 0n],
            xaBeX64AvxEmitAff(st12, null, nth(1n, d), nth(2n, d), nth(3n, d), p6)
          );
          const p8 = xaBeX64AvxEmitStashes(stashes, p7);
          const p9 = ((a1 >= 0n) ? xaBeX64AvxInitScAcc(a1, rop, p8) : p8);
          const p10 = (al_truthy(jlrP) ? cons([11n, cnt, s6], p9) : xaBeX64AvxEmitBias(kind, cnt, s6, lim, tmp, p9));
          const b0_2 = cons([0n, lHyb], cons([191n], p10));
          const b1 = xaBeX64AvxInterleave(q0, reverse(v0), 2n, b0_2);
          const b2 = xaBeX64AvxInterleave(q1, reverse(v1), 2n, b1);
          const b3 = xaBeX64AvxInterleave(q2, reverse(v0), 2n, b2);
          const b4 = xaBeX64AvxInterleave(q3, reverse(v1), 2n, b3);
          const e0 = (
            al_truthy(jlrP)
              ? cons([5n, "l", lHyb], cons([22n, cnt, lim], cons([11n, cnt, s6], b4)))
              : xaBeX64AvxEmitLatch(kind, cnt, s6, lim, tmp, lHyb, b4)
          );
          const e1 = ((a1 >= 0n) ? cons(xaBeX64AvxScBin(rop, a0, a1), e0) : e0);
          const e2 = xaBeX64AvxMergeAccs(accRoots, 0n, al_vec_ref(pins, 7n), al_vec_ref(pins, 8n), e1);
          const e3 = xaBeX64AvxHreduceAccs(accRoots, 0n, al_vec_ref(pins, 7n), p0, e2);
          const e4 = cons([105n], xaBeX64AvxEmitRestores(stashes, e3));
          const e5 = xaBeX64AvxRecoverScIv(s0, o0, s1, e4);
          const e6 = (al_truthy(jlrP) ? cons([12n, cnt, s6], e5) : xaBeX64AvxEmitUnbias(kind, cnt, s6, e5));
          const sc = cons([0n, lSc], xaBeX64AvxRetargetSc(origRev, lSc));
          return cons(xaRevPrepend(e6, sc), cm1);
        }
      }
    }
  }
}

/** Build Hybrid Mode 2 (`4s + 8v` = 12 lanes/iter for `nv=2`, or `4s + 4v` = 8 lanes/iter for `nv=1`), or nil. */
// local
function xaBeX64AvxTryHybHeavyNv(lHdr: unknown, latch: unknown, plan: unknown, info: unknown, origRev: unknown, freeGs: unknown, forbidSt: unknown, tmp: unknown, cmod: unknown, nv: bigint): unknown {
  const kind = nth(0n, latch);
  const cnt = nth(1n, latch);
  const step = nth(2n, latch);
  const lim = nth(3n, latch);
  const tdag = nth(0n, plan);
  const ivVecs = nth(1n, plan);
  const accRoots = nth(3n, plan);
  const ivs = nth(4n, plan);
  const u = nth(5n, plan);
  const mult = al_wrap((nv + 1n));
  const vstep = al_wrap((mult * step));
  const step2 = (
    ((u === 4n) &&
      (xaListLen(ivs) === 1n) &&
      (xaListLen(ivVecs) === 1n) &&
      (xaListLen(accRoots) === 1n) &&
      (xaBeX64AvxCountIvNodes(tdag, 0n, al_len(tdag), 0n) === 1n))
      ? (() => {
        const ivk = head(ivVecs);
        return xaBeX64AvxStep2(nth(1n, ivk), nth(2n, ivk), nth(3n, ivk), nth(4n, ivk), tail(head(ivs)));
      })()
      : null
  );
  const ok = (
    (!(step2 === null))
      ? (
        (xaListLen(freeGs) >= 2n)
          ? (
            al_truthy(xaBeX64I32Fits((mult * step)))
              ? ((!(al_eq(kind, sym("jl-i")))) ? true : xaBeX64I32Fits((lim - (mult * step))))
              : null
          )
          : null
      )
      : null
  );
  if ((!al_truthy(ok))) {
    return null;
  } else {
    const pins = xaBeX64AvxAllocPins(plan, info, nv);
    if ((pins === null)) {
      return null;
    } else {
      const s0 = head(head(ivs));
      const ivk = head(ivVecs);
      const o0 = nth(1n, ivk);
      const o1 = nth(2n, ivk);
      const a0 = nth(0n, head(accRoots));
      const rop = nth(1n, head(accRoots));
      const s1 = nth(0n, freeGs);
      const st2 = nth(1n, freeGs);
      const restGs = tail(tail(freeGs));
      const needSt = al_wrap((4n - xaListLen(restGs)));
      const fb = (forbidSt | xaBeX64AvxRegListMask(freeGs, 0n));
      const sr = (
        (needSt > 0n)
          ? xaBeX64AvxStashGprs([10n, 8n, 9n, 11n, 0n, 1n, 2n, 6n, 7n], fb, al_vec_ref(pins, 9n), needSt, null)
          : [null, al_vec_ref(pins, 9n)]
      );
      const stashes = nth(0n, sr);
      const fys = nth(1n, sr);
      const pool = xaAppendFast(restGs, xaBeX64AvxIvRegs(stashes, null));
      if ((xaListLen(pool) < 3n)) {
        return null;
      } else {
        const scT0 = nth(0n, pool);
        const scT1 = nth(1n, pool);
        const stBig = nth(2n, pool);
        const a1 = ((xaListLen(pool) >= 4n) ? nth(3n, pool) : -1n);
        const accB = ((a1 >= 0n) ? a1 : a0);
        const scFree = [scT0, scT1];
        const l0 = xaBeX64AvxEmitScLane(plan, info, s0, null, [23n, s0, st2], a0, scFree);
        const l1 = xaBeX64AvxEmitScLane(plan, info, s1, null, [23n, s1, st2], accB, scFree);
        const l2 = xaBeX64AvxEmitScLane(plan, info, s0, null, [23n, s0, stBig], a0, scFree);
        const l3 = xaBeX64AvxEmitScLane(plan, info, s1, null, [23n, s1, stBig], accB, scFree);
        const v0 = xaBeX64AvxEmitV256Dag(plan, info, pins, al_vec_ref(pins, 5n), al_vec_ref(pins, 4n), al_vec_ref(pins, 7n), fys, null);
        const v1 = (
          ((v0 === null) || (nv === 1n))
            ? v0
            : xaBeX64AvxEmitV256Dag(plan, info, pins, al_vec_ref(pins, 6n), al_vec_ref(pins, 4n), al_vec_ref(pins, 8n), fys, null)
        );
        if (((l0 === null) ||
          (l1 === null) ||
          (l2 === null) ||
          (l3 === null) ||
          (v0 === null) ||
          (v1 === null))) {
          return null;
        } else {
          const al = xaBeX64AvxAllocLbls(2n, cmod, null);
          const ls = head(al);
          const cm1 = tail(al);
          const lHyb = nth(0n, ls);
          const lSc = nth(1n, ls);
          const p0_2 = xaBeX64AvxEmitGuard(kind, cnt, vstep, lim, tmp, lSc, [[0n, lHdr]]);
          const p1_2 = cons([5n, "e", lSc], cons([28n, tmp, tmp], cons([16n, tmp, "rt_has_avx2_fma"], p0_2)));
          const p2 = xaBeX64AvxEmitV256Pre(plan, pins, nv, true, mult, tmp, p1_2);
          const p3 = xaBeX64AvxEmitAff(s1, s0, nth(1n, o1), nth(2n, o1), nth(3n, o1), p2);
          const p4 = xaBeX64AvxEmitAffAdd(s0, o0, p3);
          const p5 = xaBeX64AvxEmitAff(st2, null, nth(1n, step2), nth(2n, step2), nth(3n, step2), p4);
          const p6 = xaBeX64AvxEmitStashes(stashes, p5);
          const p7 = cons([148n, stBig, st2, st2, ((nv === 2n) ? 2n : 1n), 0n], p6);
          const p8 = ((a1 >= 0n) ? xaBeX64AvxInitScAcc(a1, rop, p7) : p7);
          const p9 = xaBeX64AvxEmitBias(kind, cnt, vstep, lim, tmp, p8);
          const b0_2 = cons([0n, lHyb], cons([191n], p9));
          const b1 = (
            (nv === 2n)
              ? xaBeX64AvxInterleave([l2, l3], reverse(v1), 2n, xaBeX64AvxInterleave([l0, l1], reverse(v0), 2n, b0_2))
              : xaBeX64AvxInterleave([l0, l1, l2, l3], reverse(v0), 4n, b0_2)
          );
          const e0 = xaBeX64AvxEmitLatch(kind, cnt, vstep, lim, tmp, lHyb, b1);
          const e1 = ((a1 >= 0n) ? cons(xaBeX64AvxScBin(rop, a0, a1), e0) : e0);
          const e2 = (
            (nv === 2n)
              ? xaBeX64AvxMergeAccs(accRoots, 0n, al_vec_ref(pins, 7n), al_vec_ref(pins, 8n), e1)
              : e1
          );
          const e3 = xaBeX64AvxHreduceAccs(accRoots, 0n, al_vec_ref(pins, 7n), scT0, e2);
          const e4 = cons([105n], xaBeX64AvxEmitRestores(stashes, e3));
          const e5 = xaBeX64AvxRecoverScIv(s0, o0, s1, e4);
          const e6 = xaBeX64AvxEmitUnbias(kind, cnt, vstep, e5);
          const sc = cons([0n, lSc], xaBeX64AvxRetargetSc(origRev, lSc));
          return cons(xaRevPrepend(e6, sc), cm1);
        }
      }
    }
  }
}

/** Build Pure 256-bit AVX2 mode (`0s + 8v` for `u=4, nv=2` or `0s + 4v` for `u=1,2,4, nv=1`), or nil. */
// local
function xaBeX64AvxTryPureV256Nv(lHdr: unknown, latch: unknown, plan: unknown, info: unknown, origRev: unknown, tmp: unknown, cmod: unknown, nv: bigint): unknown {
  const kind = nth(0n, latch);
  const cnt = nth(1n, latch);
  const step = nth(2n, latch);
  const lim = nth(3n, latch);
  const u = nth(5n, plan);
  const scaleK = (() => {
    switch (u) {
      case 4n:
      {
        return nv;
      }
      case 2n:
      {
        return 2n;
      }
      default:
      {
        return 4n;
      }
    }
  })();
  const vstep = al_wrap((scaleK * step));
  const limOk = (
    al_truthy(xaBeX64I32Fits((scaleK * step)))
      ? ((!(al_eq(kind, sym("jl-i")))) ? true : xaBeX64I32Fits((lim - (scaleK * step))))
      : null
  );
  if ((!al_truthy(limOk))) {
    return null;
  } else {
    const pins = xaBeX64AvxAllocPins(plan, info, nv);
    if ((pins === null)) {
      return null;
    } else {
      const fys = al_vec_ref(pins, 9n);
      const b0 = xaBeX64AvxEmitV256Dag(plan, info, pins, al_vec_ref(pins, 5n), al_vec_ref(pins, 4n), al_vec_ref(pins, 7n), fys, null);
      const b1_2 = (
        ((b0 === null) || (nv === 1n))
          ? b0
          : xaBeX64AvxEmitV256Dag(plan, info, pins, al_vec_ref(pins, 6n), al_vec_ref(pins, 4n), al_vec_ref(pins, 8n), fys, b0)
      );
      if ((b1_2 === null)) {
        return null;
      } else {
        const al = xaBeX64AvxAllocLbls(2n, cmod, null);
        const ls = head(al);
        const cm1 = tail(al);
        const lVec = nth(0n, ls);
        const lSc = nth(1n, ls);
        const a0 = xaBeX64AvxEmitGuard(kind, cnt, vstep, lim, tmp, lSc, [[0n, lHdr]]);
        const a1 = cons([5n, "e", lSc], cons([28n, tmp, tmp], cons([16n, tmp, "rt_has_avx2_fma"], a0)));
        const a2 = xaBeX64AvxEmitV256Pre(plan, pins, nv, null, scaleK, tmp, a1);
        const a3 = xaBeX64AvxEmitBias(kind, cnt, vstep, lim, tmp, a2);
        const a4 = xaAppendFast(b1_2, cons([0n, lVec], cons([191n], a3)));
        const a5 = xaBeX64AvxEmitLatch(kind, cnt, vstep, lim, tmp, lVec, a4);
        const a6 = (
          (nv === 2n)
            ? xaBeX64AvxMergeAccs(nth(3n, plan), 0n, al_vec_ref(pins, 7n), al_vec_ref(pins, 8n), a5)
            : a5
        );
        const a7 = xaBeX64AvxHreduceAccs(nth(3n, plan), 0n, al_vec_ref(pins, 7n), tmp, a6);
        const a8 = cons([105n], xaBeX64AvxRecoverIvs(nth(4n, plan), nth(1n, plan), al_vec_ref(pins, 5n), tmp, a7));
        const a9 = xaBeX64AvxEmitUnbias(kind, cnt, vstep, a8);
        const sc = cons([0n, lSc], xaBeX64AvxRetargetSc(origRev, lSc));
        return cons(xaRevPrepend(a9, sc), cm1);
      }
    }
  }
}

/** Build guarded Hybrid Scalar+AVX2 or Pure 256-bit AVX2 loop IR using 100% first-class opcodes 0..260. */
// local
function xaBeX64AvxBuildLoop(lHdr: unknown, latch: unknown, plan: unknown, origRev: unknown, entryLive: unknown, exitLive: unknown, cmod: unknown): unknown {
  const kind = nth(0n, latch);
  const cnt = nth(1n, latch);
  const lim = nth(3n, latch);
  const copyR = nth(5n, latch);
  const defM = nth(6n, plan);
  const useM = nth(7n, plan);
  const tdag = nth(0n, plan);
  const nt = al_len(tdag);
  const ni = xaListLen(nth(1n, plan));
  const busyAll = (48n | (entryLive | (exitLive | (defM | (useM | (al_wrap((1n << (cnt & 63n))) | ((al_eq(kind, sym("jl-r")) ? al_wrap((1n << (lim & 63n))) : 0n) | ((copyR >= 0n) ? al_wrap((1n << (copyR & 63n))) : 0n))))))));
  const tmpCands = xaBeX64AvxFreeGprs(busyAll, [11n, 10n, 0n, 1n, 2n, 6n, 7n, 8n, 9n], null);
  const tmp = ((tmpCands === null) ? -1n : head(tmpCands));
  if (((tmp < 0n) || (!((entryLive & 65536n) === 0n)) || (!((exitLive & 65536n) === 0n)))) {
    return null;
  } else {
    const i0 = xaBeX64AvxDagInfoLoop(tdag, 0n, nt, new Array(al_idx(nt)).fill(0n), new Array(al_idx(ni)).fill(0n), [null, null, null], new Map());
    const u1 = xaBeX64AvxDagAddRoots(nth(3n, plan), nth(0n, i0));
    const info = [
      u1,
      xaBeX64AvxDagSumIvs(tdag, 0n, nt, u1, nth(1n, i0)),
      nth(2n, i0),
      nth(3n, i0),
      nth(4n, i0),
      nth(5n, i0)
    ];
    const invRm = xaBeX64AvxInvRegMask(nth(2n, plan), 0n);
    const keepTmp = ((al_eq(kind, sym("jl-r")) || al_eq(kind, sym("jl-m"))) ? al_wrap((1n << (tmp & 63n))) : 0n);
    const liveHyb = (48n | (entryLive | (exitLive | (invRm | (keepTmp | (al_wrap((1n << (cnt & 63n))) | ((al_eq(kind, sym("jl-r")) ? al_wrap((1n << (lim & 63n))) : 0n) | ((copyR >= 0n) ? al_wrap((1n << (copyR & 63n))) : 0n))))))));
    const freeGs = xaBeX64AvxFreeGprs(liveHyb, [2n, 11n, 6n, 7n, 9n, 10n, 0n, 1n, 8n], null);
    const forbidSt = (61496n | ((exitLive & 65535n) | (invRm | (keepTmp | (al_wrap((1n << (cnt & 63n))) | ((al_eq(kind, sym("jl-r")) ? al_wrap((1n << (lim & 63n))) : 0n) | (((copyR >= 0n) ? al_wrap((1n << (copyR & 63n))) : 0n) | ((pairp(nth(4n, plan)) ? al_wrap((1n << (head(head(nth(4n, plan))) & 63n))) : 0n) | (pairp(nth(3n, plan)) ? al_wrap((1n << (nth(0n, head(nth(3n, plan))) & 63n))) : 0n)))))))));
    const freePp = (al_eq(kind, sym("jl-r")) ? cons(tmp, freeGs) : freeGs);
    const r1 = xaBeX64AvxTryHybPp(lHdr, latch, plan, info, origRev, freePp, forbidSt, tmp, cmod);
    if ((!(r1 === null))) {
      return r1;
    } else {
      const r2 = xaBeX64AvxTryHybHeavyNv(lHdr, latch, plan, info, origRev, freeGs, forbidSt, tmp, cmod, 2n);
      if ((!(r2 === null))) {
        return r2;
      } else {
        const r3 = xaBeX64AvxTryHybHeavyNv(lHdr, latch, plan, info, origRev, freeGs, forbidSt, tmp, cmod, 1n);
        if ((!(r3 === null))) {
          return r3;
        } else {
          const r4 = (
            (nth(5n, plan) === 4n)
              ? xaBeX64AvxTryPureV256Nv(lHdr, latch, plan, info, origRev, tmp, cmod, 2n)
              : null
          );
          if ((!(r4 === null))) {
            return r4;
          } else {
            return xaBeX64AvxTryPureV256Nv(lHdr, latch, plan, info, origRev, tmp, cmod, 1n);
          }
        }
      }
    }
  }
}

/**
 * Compute live-mask right after the exact backedge `jcc` at `skip-n` instructions from the end of `rev-body`
 * (fails closed with -1 if `skip-n < 0` or `rev-body` does not land on `jcc`, so a later backedge to the same header
 * inside the same `lv-split` block can never mask live uses between the first and second backedges).
 */
export function xaBeX64AvxExitLive(revBody: unknown, skipN: unknown, live: unknown, jcc: unknown, lblToBid: unknown, liveInM: unknown, retMask: unknown): unknown {
  if (((revBody === null) || (skipN < 0n))) {
    return -1n;
  } else if ((skipN === 0n)) {
    if (al_equal(head(revBody), jcc)) {
      return live;
    } else {
      return -1n;
    }
  } else {
    return xaBeX64AvxExitLive(tail(revBody), al_wrap((skipN - 1n)), xaBeX64LvStep(head(revBody), live, lblToBid, liveInM, null, retMask), jcc, lblToBid, liveInM, retMask);
  }
}

/**
 * Collect instructions of a single-block loop starting right after `(0 l-hdr)` up to `(5/6 cc l-hdr)`.
 * Returns `(cons rev-loop-insts-incl-jcc rest-after-jcc)` or nil if another label/branch/call occurs first.
 */
// local
function xaBeX64AvxCollectLoop(xs: unknown, lHdr: unknown, n: unknown, acc: unknown): unknown {
  if (((xs === null) || (n > 160n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((((op === 5n) || (op === 6n)) && al_equal(nth(2n, ins), lHdr))) {
      return cons(cons(ins, acc), tail(xs));
    } else if (((op === 0n) ||
      (op === 5n) ||
      (op === 6n) ||
      (op === 7n) ||
      (op === 8n) ||
      (op === 9n) ||
      (op === 21n) ||
      (op === 59n) ||
      (op === 60n))) {
      return null;
    } else {
      return xaBeX64AvxCollectLoop(tail(xs), lHdr, al_wrap((n + 1n)), cons(ins, acc));
    }
  }
}

/** Retarget final write-only VEX destination in reversed `prep-rev` from `res-y` to `dst-y`, or prepend `vpor`. */
export function xaBeX64AvxRetargetY(prepRev: unknown, resY: unknown, dstY: unknown): unknown {
  if ((resY === dstY)) {
    return prepRev;
  } else if ((pairp(prepRev) &&
    (nth(1n, head(prepRev)) === resY) &&
    al_truthy((() => {
      switch (head(head(prepRev))) {
        case 113n:
        case 172n:
        case 174n:
        case 249n:
        case 250n:
        case 251n:
        case 252n:
        case 253n:
        case 254n:
        case 255n:
        case 264n:
        case 265n:
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })()))) {
    return cons(cons(head(head(prepRev)), cons(dstY, tail(tail(head(prepRev))))), tail(prepRev));
  } else {
    return cons([174n, dstY, resY, resY], prepRev);
  }
}

/** Build guarded 4-lane 256-bit AVX2 u64 load-prep + serial scalar fold loop IR (64 B hybrid or 64 B pure-AVX2 pipeline). */
// local
function xaBeX64LfBuild(lh: unknown, lf: unknown, entryLive: unknown, exitLive: unknown, origRev: unknown, cmod: unknown): unknown {
  const kind = nth(0n, lf);
  const cnt = nth(1n, lf);
  const lim = nth(2n, lf);
  const idxR = nth(3n, lf);
  const step = nth(4n, lf);
  const base = nth(5n, lf);
  const disp = nth(6n, lf);
  const tdag = nth(7n, lf);
  const invConsts = nth(8n, lf);
  const kOut = nth(9n, lf);
  const kTid = nth(10n, lf);
  const fold = nth(11n, lf);
  const laneWm = nth(12n, lf);
  const laneRm = nth(13n, lf);
  const invRm = nth(14n, lf);
  const lane0 = nth(16n, lf);
  const busy = (48n | (entryLive | (exitLive | (laneWm | (laneRm | (invRm | (al_wrap((1n << (base & 63n))) | (al_wrap((1n << (cnt & 63n))) | (al_eq(kind, sym("jl-r")) ? al_wrap((1n << (lim & 63n))) : 0n)))))))));
  const uCands = xaBeX64AvxFreeGprs(busy, [9n, 10n, 11n, 2n, 8n, 6n, 7n, 0n, 1n], null);
  const limOk = (
    al_eq(kind, sym("jl-r"))
      ? true
      : (al_truthy(xaBeX64I32Fits((lim + step))) ? xaBeX64I32Fits((4n * step)) : null)
  );
  if (((uCands === null) || (!al_truthy(limOk)))) {
    return null;
  } else {
    const uIdx = head(uCands);
    const nt = al_len(tdag);
    const i0 = xaBeX64AvxDagInfoLoop(tdag, 0n, nt, new Array(al_idx(nt)).fill(0n), new Array(al_idx(1n)).fill(0n), [null, null, null], new Map());
    const u1 = i64VecSet(nth(0n, i0), kTid, al_wrap((al_vec_ref(nth(0n, i0), kTid) + 1n)));
    const r0 = xaBeX64AvxAllocSeq(invConsts, 2n, null);
    const r1 = xaBeX64AvxAllocMap(mapKeys(nth(5n, i0)), nth(1n, r0), new Map());
    const n0 = nth(1n, r1);
    const oy = (al_truthy(nth(2n, i0)) ? n0 : -1n);
    const n1 = (al_truthy(nth(2n, i0)) ? al_wrap((n0 + 1n)) : n0);
    const zy = (al_truthy(nth(3n, i0)) ? n1 : -1n);
    const n2 = (al_truthy(nth(3n, i0)) ? al_wrap((n1 + 1n)) : n1);
    if ((n2 > 13n)) {
      return null;
    } else {
      const pins = [nth(0n, r0), nth(0n, r1), oy, zy, null, null, null, null, null, null];
      const idxOk = (
        al_bool(((laneRm & al_wrap((1n << (cnt & 63n)))) === 0n)) &&
        (
          al_bool((idxR < 0n)) ||
          (
            (al_bool((idxR === nth(15n, lf))) || al_bool(((laneRm & al_wrap((1n << (idxR & 63n)))) === 0n))) &&
            (al_bool((!(al_eq(kind, sym("jl-r"))))) || al_bool((!(idxR === lim))))
          )
        )
      );
      const hybOk = (
        al_truthy(idxOk)
          ? (
            (n2 <= 12n)
              ? (
                pairp(lane0)
                  ? (
                    al_truthy(xaBeX64I32Fits((disp + 64n)))
                      ? (
                        (!al_truthy(xaBeX64LfHasMulP(fold)))
                          ? (al_eq(kind, sym("jl-r")) ? pairp(tail(uCands)) : xaBeX64I32Fits((lim - al_wrap((2n * step)))))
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
      const h64 = (
        al_truthy(hybOk)
          ? xaBeX64LfBuildHyb64(
            lh,
            lf,
            uIdx,
            (al_eq(kind, sym("jl-r")) ? head(tail(uCands)) : -1n),
            pins,
            n2,
            tdag,
            u1,
            origRev,
            cmod
          )
          : null
      );
      const sc32Ok = (
        (h64 === null)
          ? (
            al_truthy(idxOk)
              ? (
                pairp(lane0)
                  ? (
                    al_truthy(xaBeX64LfHasMulP(fold))
                      ? ((xaBeX64LfPrepMulCnt(tdag, 0n, nt, 0n) <= 2n) ? xaBeX64I32Fits((disp + 24n)) : null)
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
      const sc32 = (al_truthy(sc32Ok) ? xaBeX64LfBuildSc32(lh, lf, uIdx, exitLive, origRev, cmod) : null);
      const p64Ok = (
        (h64 === null)
          ? (
            (sc32 === null)
              ? (
                al_truthy(idxOk)
                  ? (
                    (n2 <= 11n)
                      ? (
                        al_truthy(xaBeX64I32Fits((disp + 64n)))
                          ? (
                            al_truthy(xaBeX64I32Fits((2n * step)))
                              ? (al_eq(kind, sym("jl-r")) ? true : xaBeX64I32Fits((lim + al_wrap((2n * step)))))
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
      );
      const p64 = (
        al_truthy(p64Ok)
          ? xaBeX64LfBuildPipe64(lh, lf, uIdx, pins, n2, tdag, u1, origRev, cmod)
          : null
      );
      if ((!(h64 === null))) {
        return h64;
      } else if ((!(sc32 === null))) {
        return sc32;
      } else if ((!(p64 === null))) {
        return p64;
      } else {
        const fys = tail(xaBeX64AvxFreeList(n2, null));
        const loc0 = i64VecSet(new Array(al_idx(nt)).fill(-1n), 0n, 0n);
        const dr = xaBeX64AvxEmitV256Loop(1n, nt, tdag, null, u1, new Array(al_idx(1n)).fill(0n), loc0, pins, null, null, fys, null);
        if (((dr === null) || (nth(3n, dr) === null) || (tail(nth(3n, dr)) === null))) {
          return null;
        } else {
          const resY = al_vec_ref(nth(0n, dr), kTid);
          const tY = head(nth(3n, dr));
          const hiY = head(tail(nth(3n, dr)));
          const al = xaBeX64AvxAllocLbls(3n, cmod, null);
          const ls = head(al);
          const cm1 = tail(al);
          const lVec = nth(0n, ls);
          const lSc = nth(1n, ls);
          const lDone = nth(2n, ls);
          const p0 = cons(
            [5n, "ge", lSc],
            cons((al_eq(kind, sym("jl-r")) ? [22n, cnt, lim] : [10n, cnt, lim]), [[0n, lh]])
          );
          const p1 = (
            al_eq(kind, sym("jl-r"))
              ? cons([5n, "o", lSc], cons([11n, uIdx, step], cons([1n, uIdx, lim], p0)))
              : p0
          );
          const p2_2 = cons(
            [5n, "l", lSc],
            cons(
              [10n, uIdx, al_wrap((4n * step))],
              cons(
                [5n, "o", lSc],
                cons([24n, uIdx, cnt], cons((al_eq(kind, sym("jl-r")) ? [1n, uIdx, lim] : [4n, uIdx, lim]), p1))
              )
            )
          );
          const p3_2 = cons([5n, "e", lSc], cons([28n, uIdx, uIdx], cons([16n, uIdx, "rt_has_avx2_fma"], p2_2)));
          const p4_2 = xaBeX64AvxEmitV256Masks(pins, xaBeX64AvxEmitConsts(invConsts, 0n, al_vec_ref(pins, 0n), al_vec_ref(pins, 1n), uIdx, p3_2));
          const p5_2 = (
            (step === 256n)
              ? cons([36n, uIdx, 3n], cons([1n, uIdx, cnt], p4_2))
              : cons([1n, uIdx, cnt], p4_2)
          );
          const b1_2 = xaAppendFast(
            nth(4n, dr),
            cons([210n, 0n, base, uIdx, disp, 0n, 3n], cons([0n, lVec], cons([191n], p5_2)))
          );
          const b5 = xaBeX64LfEmitFold4(resY, hiY, tY, kOut, fold, b1_2);
          const b6 = cons(
            [5n, "l", lVec],
            cons(
              (al_eq(kind, sym("jl-r")) ? [22n, cnt, lim] : [10n, cnt, lim]),
              cons([11n, cnt, step], cons([11n, uIdx, 32n], b5))
            )
          );
          const e0_2 = cons([105n], b6);
          const e1_2 = (
            ((idxR >= 0n) && (!((exitLive & al_wrap((1n << (idxR & 63n)))) === 0n)))
              ? cons([36n, idxR, 3n], cons([1n, idxR, cnt], e0_2))
              : e0_2
          );
          const sc = cons([0n, lSc], xaAppendFast(xaBeX64AvxRetargetSc(origRev, lSc), [[0n, lDone]]));
          return cons(xaRevPrepend(cons([7n, lDone], e1_2), sc), cm1);
        }
      }
    }
  }
}

/** Emit scalar fold ops `fops` updating accumulator `v` using lane input `k-tmp`, prepended onto reversed `acc`. */
// local
function xaBeX64StEmitFold(v: unknown, kTmp: unknown, fops: unknown, acc: unknown): unknown {
  if ((fops === null)) {
    return acc;
  } else {
    const f = head(fops);
    const op = nth(0n, f);
    const arg = nth(1n, f);
    if ((pairp(arg) && al_eq(head(arg), sym("imm")) && (!al_truthy(xaBeX64I32Fits(tail(arg)))))) {
      return xaBeX64StEmitFold(v, kTmp, tail(fops), cons(xaBeX64AvxScBin(op, v, kTmp), cons([4n, kTmp, tail(arg)], acc)));
    } else {
      const ins = (al_eq(op, sym("not")) ? [62n, v] : (al_eq(op, sym("neg")) ? [61n, v] : (al_eq(op, sym("shl")) ? [34n, v, arg] : (al_eq(op, sym("shr")) ? [35n, v, arg] : (al_eq(op, sym("ror")) ? [183n, v, arg] : (al_eq(arg, sym("k")) ? xaBeX64AvxScBin(op, v, kTmp) : (al_eq(head(arg), sym("reg")) ? xaBeX64AvxScBin(op, v, tail(arg)) : (al_eq(op, sym("mul")) ? [77n, v, v, tail(arg)] : [
        (() => {
          switch (op) {
            case sym("add"):
            {
              return 11n;
            }
            case sym("sub"):
            {
              return 12n;
            }
            case sym("and"):
            {
              return 31n;
            }
            case sym("or"):
            {
              return 32n;
            }
            default:
            {
              return 33n;
            }
          }
        })(),
        v,
        tail(arg)
      ]))))))));
      return xaBeX64StEmitFold(v, kTmp, tail(fops), cons(ins, acc));
    }
  }
}

/** Emit Mode 5 preheader guards (trip-count, signed overflow, and `rt_has_avx2_fma`) using only `g-tmp`. */
// local
function xaBeX64StEmitGuards(lh: unknown, kind: unknown, cnt: unknown, lim: unknown, step: unknown, gTmp: unknown, lSc: unknown): unknown {
  const a0 = [[0n, lh]];
  const a1 = (al_eq(kind, sym("jl-m")) ? cons(
    [5n, "o", lSc],
    cons(
      [11n, gTmp, step],
      cons([5n, "ge", lSc], cons([22n, cnt, gTmp], cons([2n, gTmp, 5n, head(lim)], a0)))
    )
  ) : (al_eq(kind, sym("jl-r")) ? cons(
    [5n, "o", lSc],
    cons([11n, gTmp, step], cons([1n, gTmp, lim], cons([5n, "ge", lSc], cons([22n, cnt, lim], a0))))
  ) : cons([5n, "ge", lSc], cons([10n, cnt, lim], a0))));
  const a2 = cons(
    [5n, "l", lSc],
    cons(
      [10n, gTmp, al_wrap((4n * step))],
      cons(
        [5n, "o", lSc],
        cons(
          [24n, gTmp, cnt],
          cons(
            (al_eq(kind, sym("jl-m")) ? [2n, gTmp, 5n, head(lim)] : (al_eq(kind, sym("jl-r")) ? [1n, gTmp, lim] : [4n, gTmp, lim])),
            a1
          )
        )
      )
    )
  );
  return cons([5n, "e", lSc], cons([28n, gTmp, gTmp], cons([16n, gTmp, "rt_has_avx2_fma"], a2)));
}

/** Build 4 forward lane extract+fold lists for prepped Mode 5H vector `py`. */
// local
function xaBeX64StFoldLanes(py: unknown, hi: unknown, ty: unknown, k: unknown, vs: unknown, fops: unknown): unknown {
  return [
    cons(
      [258n, hi, py, 1n],
      cons([260n, k, py], reverse(xaBeX64StEmitFold(nth(0n, vs), k, fops, null)))
    ),
    cons(
      [255n, ty, py, 238n],
      cons([260n, k, ty], reverse(xaBeX64StEmitFold(nth(1n, vs), k, fops, null)))
    ),
    cons([260n, k, hi], reverse(xaBeX64StEmitFold(nth(2n, vs), k, fops, null))),
    cons(
      [255n, ty, hi, 238n],
      cons([260n, k, ty], reverse(xaBeX64StEmitFold(nth(3n, vs), k, fops, null)))
    )
  ];
}

/** Emit one software-pipelined Mode 5H step: load `[base+u-idx+ndisp]` and interleave next prep with folding `psrc`. */
// local
function xaBeX64StPipeStep(base: unknown, uIdx: unknown, ndisp: unknown, prepFwd: unknown, psrc: unknown, pdst: unknown, hi: unknown, ty: unknown, k: unknown, vs: unknown, fops: unknown, acc: unknown): unknown {
  const fs = xaBeX64StFoldLanes(psrc, hi, ty, k, vs, fops);
  const a0 = cons([210n, 0n, base, uIdx, ndisp, 0n, 3n], acc);
  if ((psrc === pdst)) {
    return xaBeX64AvxInterleave([xaAppendFast(nth(0n, fs), nth(1n, fs)), nth(2n, fs), nth(3n, fs)], prepFwd, 3n, a0);
  } else {
    return xaBeX64AvxInterleave(fs, prepFwd, 4n, a0);
  }
}

/** Emit epilogue-only 4-lane scalar fold of Mode 5H prepped vector `py` onto reversed `acc`. */
// local
function xaBeX64StFoldOnly(py: unknown, hi: unknown, ty: unknown, k: unknown, vs: unknown, fops: unknown, acc: unknown): unknown {
  const fs = xaBeX64StFoldLanes(py, hi, ty, k, vs, fops);
  return xaRevPrepend(
    nth(3n, fs),
    xaRevPrepend(nth(2n, fs), xaRevPrepend(nth(1n, fs), xaRevPrepend(nth(0n, fs), acc)))
  );
}

/** Emit 1 or 2 unpipelined stripes of Mode 5H onto reversed `acc`. */
// local
function xaBeX64StEmitHyb(base: unknown, uIdx: unknown, disp: unknown, ns: bigint, prepRev: unknown, resY: unknown, tY: unknown, hiY: unknown, kTmp: unknown, vs: unknown, fops: unknown, acc: unknown): unknown {
  const b4_2 = xaBeX64StFoldOnly(resY, hiY, tY, kTmp, vs, fops, xaAppendFast(prepRev, cons([210n, 0n, base, uIdx, disp, 0n, 3n], acc)));
  if ((ns <= 1n)) {
    return b4_2;
  } else {
    return xaBeX64StEmitHyb(base, uIdx, (disp + 32n), al_wrap((ns - 1n)), prepRev, resY, tY, hiY, kTmp, vs, fops, b4_2);
  }
}

/** Emit 1 or 2 stripes of Mode 5P (pure 256-bit AVX2 4-lane stripe) onto reversed `acc`. */
// local
function xaBeX64StEmitPure(base: unknown, uIdx: unknown, disp: unknown, ns: bigint, dagRev: unknown, resY: unknown, ymmV: unknown, acc: unknown): unknown {
  const b0 = xaAppendFast(dagRev, cons([210n, 0n, base, uIdx, disp, 0n, 3n], acc));
  const b1_2 = ((resY === ymmV) ? b0 : cons([174n, ymmV, resY, resY], b0));
  if ((ns <= 1n)) {
    return b1_2;
  } else {
    return xaBeX64StEmitPure(base, uIdx, (disp + 32n), al_wrap((ns - 1n)), dagRev, resY, ymmV, b1_2);
  }
}

/** Build software-pipelined Mode 5H loop IR (`ns=2` 64 B/iter ping-pong or `ns=1` 32 B/iter), or nil on YMM exhaustion. */
// local
function xaBeX64StBuildPipe(lh: unknown, st: unknown, exitLive: unknown, origRev: unknown, cmod: unknown, gTmp: unknown, uIdx: unknown, kTmp: unknown, lim2: unknown, pins: unknown, n2: unknown, tdag: unknown, invs: unknown, rtid: unknown, u1: unknown, fops: unknown): unknown {
  const kind = nth(0n, st);
  const cnt = nth(1n, st);
  const lim = nth(2n, st);
  const idxR = nth(3n, st);
  const copyR = nth(4n, st);
  const step = nth(5n, st);
  const tgd = nth(6n, st);
  const ns = nth(7n, st);
  const base = nth(8n, st);
  const disp = nth(9n, st);
  const vs = nth(10n, st);
  const limR = (al_eq(kind, sym("jl-m")) ? tail(lim) : lim2);
  const pa = n2;
  const pb = ((ns === 2n) ? al_wrap((n2 + 1n)) : n2);
  const hi = ((ns === 2n) ? al_wrap((n2 + 2n)) : al_wrap((n2 + 1n)));
  const ty = al_wrap((hi + 1n));
  const fys = tail(xaBeX64AvxFreeList(al_wrap((ty + 1n)), null));
  const loc0 = i64VecSet(new Array(al_idx(al_len(tdag))).fill(-1n), 0n, 0n);
  const dr = xaBeX64AvxEmitV256Loop(1n, al_len(tdag), tdag, null, u1, new Array(al_idx(1n)).fill(0n), loc0, pins, null, null, fys, null);
  if ((dr === null)) {
    return null;
  } else {
    const resY = al_vec_ref(nth(0n, dr), rtid);
    const paRev = xaBeX64AvxRetargetY(nth(4n, dr), resY, pa);
    const pbRev = ((ns === 2n) ? xaBeX64AvxRetargetY(nth(4n, dr), resY, pb) : paRev);
    const paFwd = reverse(paRev);
    const pbFwd = reverse(pbRev);
    const al = xaBeX64AvxAllocLbls(3n, cmod, null);
    const ls = head(al);
    const cm1 = tail(al);
    const lVec = nth(0n, ls);
    const lSc = nth(1n, ls);
    const lDone = nth(2n, ls);
    const p0 = xaBeX64StEmitGuards(lh, kind, cnt, lim, step, gTmp, lSc);
    const p1 = xaBeX64AvxEmitV256Masks(pins, xaBeX64AvxEmitConsts(invs, 0n, al_vec_ref(pins, 0n), al_vec_ref(pins, 1n), uIdx, p0));
    const p3_2 = (al_eq(kind, sym("jl-m")) ? cons([12n, limR, step], cons([2n, limR, 5n, head(lim)], p1)) : (al_eq(kind, sym("jl-r")) ? cons([12n, lim2, step], cons([1n, lim2, lim], p1)) : p1));
    const p4_2 = (
      al_truthy(tgd)
        ? cons([36n, uIdx, 3n], cons([1n, uIdx, cnt], p3_2))
        : cons([1n, uIdx, cnt], p3_2)
    );
    const p5_2 = xaAppendFast(paRev, cons([210n, 0n, base, uIdx, disp, 0n, 3n], p4_2));
    const b0 = cons([0n, lVec], cons([191n], p5_2));
    const b1_2 = (
      (ns === 2n)
        ? xaBeX64StPipeStep(base, uIdx, (disp + 64n), paFwd, pb, pa, hi, ty, kTmp, vs, fops, xaBeX64StPipeStep(base, uIdx, (disp + 32n), pbFwd, pa, pb, hi, ty, kTmp, vs, fops, b0))
        : xaBeX64StPipeStep(base, uIdx, (disp + 32n), paFwd, pa, pa, hi, ty, kTmp, vs, fops, b0)
    );
    const b2_2 = cons(
      [5n, "l", lVec],
      cons(
        (al_eq(kind, sym("jl-i")) ? [10n, cnt, (lim - step)] : [22n, cnt, limR]),
        cons([11n, cnt, step], cons([11n, uIdx, al_wrap((32n * ns))], b1_2))
      )
    );
    const ep0 = (
      (ns === 2n)
        ? xaBeX64StFoldOnly(pb, hi, ty, kTmp, vs, fops, xaBeX64StPipeStep(base, uIdx, (disp + 32n), pbFwd, pa, pb, hi, ty, kTmp, vs, fops, b2_2))
        : xaBeX64StFoldOnly(pa, hi, ty, kTmp, vs, fops, b2_2)
    );
    const e1_2 = cons([105n], cons([11n, cnt, step], ep0));
    const e1b = (
      (al_eq(kind, sym("jl-m")) && (!((exitLive & al_wrap((1n << (limR & 63n)))) === 0n)))
        ? cons([2n, limR, 5n, head(lim)], e1_2)
        : e1_2
    );
    const e2_2 = (
      ((copyR >= 0n) && (!((exitLive & al_wrap((1n << (copyR & 63n)))) === 0n)))
        ? cons([1n, copyR, cnt], e1b)
        : e1b
    );
    const e3_2 = (
      ((idxR >= 0n) && (!((exitLive & al_wrap((1n << (idxR & 63n)))) === 0n)))
        ? cons([36n, idxR, 3n], cons([1n, idxR, cnt], e2_2))
        : e2_2
    );
    const sc = cons([0n, lSc], xaAppendFast(xaBeX64AvxRetargetSc(origRev, lSc), [[0n, lDone]]));
    return cons(xaRevPrepend(cons([7n, lDone], e3_2), sc), cm1);
  }
}

/** Build guarded Mode 5 (4-lane parallel stripe 256-bit AVX2, Pure 5P or software-pipelined Hybrid 5H) loop IR. */
// local
function xaBeX64StBuild(lh: unknown, st: unknown, entryLive: unknown, exitLive: unknown, origRev: unknown, cmod: unknown): unknown {
  const kind = nth(0n, st);
  const cnt = nth(1n, st);
  const lim = nth(2n, st);
  const idxR = nth(3n, st);
  const copyR = nth(4n, st);
  const step = nth(5n, st);
  const tgd = nth(6n, st);
  const ns = nth(7n, st);
  const base = nth(8n, st);
  const disp = nth(9n, st);
  const vs = nth(10n, st);
  const mode = nth(11n, st);
  const invRm = nth(12n, st);
  const pureP = al_eq(head(mode), sym("pure"));
  const vM = xaBeX64AvxRegListMask(vs, 0n);
  const limR = (al_eq(kind, sym("jl-r")) ? lim : (al_eq(kind, sym("jl-m")) ? tail(lim) : -1n));
  const ciM = (((copyR >= 0n) ? al_wrap((1n << (copyR & 63n))) : 0n) | ((idxR >= 0n) ? al_wrap((1n << (idxR & 63n))) : 0n));
  const coreM = (48n | (al_wrap((1n << (base & 63n))) | (al_wrap((1n << (cnt & 63n))) | (vM | (invRm | (al_eq(kind, sym("jl-r")) ? al_wrap((1n << (lim & 63n))) : 0n))))));
  const gCs = xaBeX64AvxFreeGprs((coreM | (entryLive | (exitLive | ciM))), [11n, 10n, 9n, 2n, 8n, 6n, 7n, 0n, 1n], null);
  const vCs = xaBeX64AvxFreeGprs((coreM | ((exitLive & (65535n ^ ciM)) | ((limR >= 0n) ? al_wrap((1n << (limR & 63n))) : 0n))), [0n, 2n, 9n, 10n, 11n, 8n, 6n, 7n, 1n], null);
  const limOk = (
    al_truthy(xaBeX64I32Fits((4n * step)))
      ? ((!(al_eq(kind, sym("jl-i")))) ? true : xaBeX64I32Fits((lim + step)))
      : null
  );
  if (((gCs === null) ||
    (vCs === null) ||
    ((!al_truthy(pureP)) && (tail(vCs) === null)) ||
    (!al_truthy(limOk)))) {
    return null;
  } else {
    const gTmp = head(gCs);
    const uIdx = head(vCs);
    const kTmp = (al_truthy(pureP) ? -1n : head(tail(vCs)));
    const tdag = nth(1n, mode);
    const invs = nth(2n, mode);
    const rtid = nth(3n, mode);
    const nt = al_len(tdag);
    const i0 = xaBeX64AvxDagInfoLoop(tdag, 0n, nt, new Array(al_idx(nt)).fill(0n), new Array(al_idx(1n)).fill(0n), [null, null, null], new Map());
    const u1 = i64VecSet(nth(0n, i0), rtid, al_wrap((al_vec_ref(nth(0n, i0), rtid) + 1n)));
    const r0 = xaBeX64AvxAllocSeq(invs, 2n, null);
    const r1 = xaBeX64AvxAllocMap(mapKeys(nth(5n, i0)), nth(1n, r0), new Map());
    const n0 = nth(1n, r1);
    const oy = (al_truthy(nth(2n, i0)) ? n0 : -1n);
    const n1 = (al_truthy(nth(2n, i0)) ? al_wrap((n0 + 1n)) : n0);
    const zy = (al_truthy(nth(3n, i0)) ? n1 : -1n);
    const n2 = (al_truthy(nth(3n, i0)) ? al_wrap((n1 + 1n)) : n1);
    if ((n2 > (al_truthy(pureP) ? 12n : 13n))) {
      return null;
    } else {
      const pins = [nth(0n, r0), nth(0n, r1), oy, zy, null, null, null, null, null, null];
      const pipeOk = (
        (!al_truthy(pureP))
          ? (
            (al_wrap((n2 + ((ns === 2n) ? 4n : 3n))) <= 14n)
              ? (
                al_truthy(xaBeX64I32Fits((disp + al_wrap((32n * ns)))))
                  ? (al_eq(kind, sym("jl-m")) ? true : (al_eq(kind, sym("jl-i")) ? xaBeX64I32Fits((lim - step)) : pairp(tail(tail(vCs)))))
                  : null
              )
              : null
          )
          : null
      );
      const pp0 = (
        al_truthy(pipeOk)
          ? xaBeX64StBuildPipe(lh, st, exitLive, origRev, cmod, gTmp, uIdx, kTmp, (al_eq(kind, sym("jl-r")) ? nth(2n, vCs) : -1n), pins, n2, tdag, invs, rtid, u1, nth(4n, mode))
          : null
      );
      const pp = (
        ((!al_truthy(pureP)) && (!(pp0 === null)))
          ? xaBeX64StTryAvx512(
            lh,
            st,
            exitLive,
            pp0,
            gTmp,
            uIdx,
            tdag,
            invs,
            rtid,
            u1,
            nth(2n, i0),
            nth(3n, i0),
            nth(4n, mode)
          )
          : pp0
      );
      if ((!(pp === null))) {
        return pp;
      } else {
        const ymmV = (al_truthy(pureP) ? n2 : -1n);
        const fys = tail(xaBeX64AvxFreeList((al_truthy(pureP) ? al_wrap((n2 + 1n)) : n2), null));
        const loc0 = (() => {
          const l = i64VecSet(new Array(al_idx(nt)).fill(-1n), 0n, 0n);
          if (al_truthy(pureP)) {
            return i64VecSet(l, 1n, ymmV);
          } else {
            return l;
          }
        })();
        const dr = xaBeX64AvxEmitV256Loop((al_truthy(pureP) ? 2n : 1n), nt, tdag, null, u1, new Array(al_idx(1n)).fill(0n), loc0, pins, null, null, fys, null);
        if (((dr === null) ||
          ((!al_truthy(pureP)) && ((nth(3n, dr) === null) || (tail(nth(3n, dr)) === null))))) {
          return null;
        } else {
          const resY = al_vec_ref(nth(0n, dr), rtid);
          const al = xaBeX64AvxAllocLbls(3n, cmod, null);
          const ls = head(al);
          const cm1 = tail(al);
          const lVec = nth(0n, ls);
          const lSc = nth(1n, ls);
          const lDone = nth(2n, ls);
          const p0 = xaBeX64StEmitGuards(lh, kind, cnt, lim, step, gTmp, lSc);
          const p1 = xaBeX64AvxEmitV256Masks(pins, xaBeX64AvxEmitConsts(invs, 0n, al_vec_ref(pins, 0n), al_vec_ref(pins, 1n), uIdx, p0));
          const p2_2 = (
            (!al_truthy(pureP))
              ? p1
              : cons(
                [257n, ymmV, ymmV, 0n, 1n],
                cons(
                  [252n, 0n, 0n, 1n],
                  cons(
                    [259n, 1n, nth(3n, vs)],
                    cons(
                      [259n, 0n, nth(2n, vs)],
                      cons([252n, ymmV, ymmV, 0n], cons([259n, 0n, nth(1n, vs)], cons([259n, ymmV, nth(0n, vs)], p1)))
                    )
                  )
                )
              )
          );
          const p3_2 = (al_eq(kind, sym("jl-m")) ? cons([2n, limR, 5n, head(lim)], p2_2) : p2_2);
          const p4_2 = (
            al_truthy(tgd)
              ? cons([36n, uIdx, 3n], cons([1n, uIdx, cnt], p3_2))
              : cons([1n, uIdx, cnt], p3_2)
          );
          const b0 = cons([0n, lVec], cons([191n], p4_2));
          const b1_2 = (
            al_truthy(pureP)
              ? xaBeX64StEmitPure(base, uIdx, disp, ns, nth(4n, dr), resY, ymmV, b0)
              : xaBeX64StEmitHyb(base, uIdx, disp, ns, nth(4n, dr), resY, head(nth(3n, dr)), head(tail(nth(3n, dr))), kTmp, vs, nth(4n, mode), b0)
          );
          const b2_2 = cons(
            [5n, "l", lVec],
            cons(
              (al_eq(kind, sym("jl-i")) ? [10n, cnt, lim] : [22n, cnt, limR]),
              cons([11n, cnt, step], cons([11n, uIdx, al_wrap((32n * ns))], b1_2))
            )
          );
          const e0_2 = (
            (!al_truthy(pureP))
              ? b2_2
              : cons(
                [260n, nth(3n, vs), 1n],
                cons(
                  [255n, 1n, 0n, 238n],
                  cons(
                    [260n, nth(2n, vs), 0n],
                    cons(
                      [260n, nth(1n, vs), 1n],
                      cons([255n, 1n, ymmV, 238n], cons([260n, nth(0n, vs), ymmV], cons([258n, 0n, ymmV, 1n], b2_2)))
                    )
                  )
                )
              )
          );
          const e1_2 = cons([105n], e0_2);
          const e2_2 = (
            ((copyR >= 0n) && (!((exitLive & al_wrap((1n << (copyR & 63n)))) === 0n)))
              ? cons([1n, copyR, cnt], e1_2)
              : e1_2
          );
          const e3_2 = (
            ((idxR >= 0n) && (!((exitLive & al_wrap((1n << (idxR & 63n)))) === 0n)))
              ? cons([36n, idxR, 3n], cons([1n, idxR, cnt], e2_2))
              : e2_2
          );
          const sc = cons([0n, lSc], xaAppendFast(xaBeX64AvxRetargetSc(origRev, lSc), [[0n, lDone]]));
          return cons(xaRevPrepend(cons([7n, lDone], e3_2), sc), cm1);
        }
      }
    }
  }
}

/** Walk IR `xs`, rewriting eligible single-block counted loops (up to `budget` loops per function). */
// local
function xaBeX64AvxRewriteIr(xs: unknown, irAll: unknown, prevLblP: unknown, blks: unknown, nb: unknown, lblToBid: unknown, liveInM: unknown, retMask: unknown, rawHi: bigint, cmod: unknown, budget: bigint, chg: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return [reverse(acc), cmod, chg];
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 0n) &&
      (budget > 0n) &&
      (!al_truthy(prevLblP)) &&
      al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))) &&
      (!(pairp(r1) && (head(head(r1)) === 0n))))) {
      const lh = nth(1n, ins);
      const col = xaBeX64AvxCollectLoop(r1, lh, 0n, null);
      const bid = ((col === null) ? null : (lblToBid.get(lh) ?? null));
      if (((col === null) || (bid === null))) {
        return xaBeX64AvxRewriteIr(r1, irAll, true, blks, nb, lblToBid, liveInM, retMask, rawHi, cmod, budget, chg, cons(ins, acc));
      } else {
        const origRev = head(col);
        const afterJcc = tail(col);
        const blk = al_vec_ref(blks, bid);
        const nxtB = al_wrap((bid + 1n));
        const ftRaw = ((al_truthy(al_vec_ref(blk, 3n)) && (nxtB < nb)) ? xaBeX64LvGet(liveInM, nxtB) : null);
        const ftLive = ((ftRaw === null) ? 0n : ftRaw);
        const entRaw = xaBeX64LvGet(liveInM, bid);
        const entryLive = ((entRaw === null) ? 131071n : entRaw);
        const exitLive = xaBeX64AvxExitLive(al_vec_ref(blk, 2n), al_wrap((xaListLen(al_vec_ref(blk, 2n)) - xaListLen(origRev))), ftLive, head(origRev), lblToBid, liveInM, retMask);
        const latch = ((exitLive < 0n) ? null : xaBeX64AvxMatchLatch(tail(origRev), head(origRev)));
        const plan = ((latch === null) ? null : xaBeX64AvxAnalyze(latch, exitLive));
        const built = ((!(plan === null)) ? xaBeX64AvxBuildLoop(lh, latch, plan, origRev, entryLive, exitLive, cmod) : ((exitLive < 0n) ? null : (() => {
          const rc = xaBeX64LfCountRefs(irAll, lh, 0n);
          const lf = xaBeX64LfAnalyze(origRev, acc, entryLive, exitLive, rc);
          if ((!(lf === null))) {
            return xaBeX64LfBuild(lh, lf, entryLive, exitLive, origRev, cmod);
          } else {
            const st = xaBeX64StAnalyzeX(origRev, afterJcc, acc, entryLive, exitLive, rc, irAll, lh, rawHi);
            if ((st === null)) {
              return null;
            } else {
              return xaBeX64StBuild(lh, st, entryLive, exitLive, origRev, cmod);
            }
          }
        })()));
        if ((built === null)) {
          return xaBeX64AvxRewriteIr(r1, irAll, true, blks, nb, lblToBid, liveInM, retMask, rawHi, cmod, budget, chg, cons(ins, acc));
        } else {
          return xaBeX64AvxRewriteIr(afterJcc, irAll, null, blks, nb, lblToBid, liveInM, retMask, rawHi, tail(built), al_wrap((budget - 1n)), true, xaRevPrepend(head(built), acc));
        }
      }
    } else {
      return xaBeX64AvxRewriteIr(r1, irAll, al_bool((op === 0n)), blks, nb, lblToBid, liveInM, retMask, rawHi, cmod, budget, chg, cons(ins, acc));
    }
  }
}

/**
 * General-purpose x86-64 Hybrid Scalar + 256-bit AVX2 counted-loop auto-vectorizer over `(cons ir cmod)`.
 * Vectorizes pure 64-bit integer affine-IV, load-prep+fold, and 4-lane stripe loops behind `rt_has_avx2_fma`.
 */
export function xaBeX64Avx2VecWrap(pair: unknown, airFn: unknown, fr: unknown): unknown {
  const ir = head(pair);
  const cmod = tail(pair);
  if ((!(al_truthy(xaBeX64AvxFnOkP(ir, airFn, fr, cmod))))) {
    return pair;
  } else {
    const refM = xaBeX64CollectRefLbls(ir, new Map());
    const mvRetP = al_bool((xaBeX64RetGprCount(xaAirFnRets(airFn), 0n) >= 2n));
    const sp = xaBeX64LvSplit(ir, refM, null, 0n, null, null, null, mvRetP, null, new Map());
    const blksRaw = nth(0n, sp);
    const lblToBid = nth(1n, sp);
    const retMask = (al_truthy(nth(2n, sp)) ? 61759n : 61497n);
    if ((blksRaw === null)) {
      return pair;
    } else {
      const blks = xaBeX64LvPrepBlks(blksRaw, lblToBid, null, retMask, null);
      const nb = al_len(blks);
      const liveInM = xaBeX64LvSolve(blks, nb);
      const rhi0 = (
        ((fr === null) ||
          al_truthy(xaBeX64FrFramelessP(fr)) ||
          (!(xaBeX64FrProfFid(fr) === null)) ||
          (xaBeX64FrAllocaBase(fr) < 0n))
          ? 0n
          : al_wrap((0n - al_wrap((xaBeX64FrTopUsed(fr) + al_wrap((8n * xaListLen(xaBeX64FrSavedRawOffs(fr))))))))
      );
      const rhi = (
        ((rhi0 < 0n) &&
          al_truthy((() => {
            const ok = xaBeX64LrFnOk(ir, rhi0, -1000000000n, true);
            return ((!(ok === null)) ? tail(ok) : null);
          })()))
          ? rhi0
          : 0n
      );
      if ((liveInM === null)) {
        return pair;
      } else {
        const rw = xaBeX64AvxRewriteIr(ir, ir, null, blks, nb, lblToBid, liveInM, retMask, rhi, cmod, 4n, null, null);
        if (al_truthy(nth(2n, rw))) {
          return cons(nth(0n, rw), nth(1n, rw));
        } else {
          return pair;
        }
      }
    }
  }
}

