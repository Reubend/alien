// [Alien pure view (ts) | 258 fns, 0 structs | 5 effectful]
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Thread-context base address (TC slots of docs/AIR.md Appendix B, 128 KiB). */
export function xaBeWasmTcBase(): unknown {
  return 4096n;
}

/** Lowest address of the shadow root stack (1 MiB, 192 KiB under --wasm-compact; grows down from xa-be-wasm-shadow-hi). */
export function xaBeWasmShadowLo(): unknown {
  return 135168n;
}

/** One-past-highest shadow stack address (initial $ssp): --wasm-stack-size <KiB> when set, else 192 KiB compact / 1 MiB default. */
export function xaBeWasmShadowHi(mc: unknown): unknown {
  const sk = xaBeWasmO(mc, "stack-kib");
  if (al_truthy((mc.get("mcu-nogc") ?? null))) {
    return 36864n;
  } else if (numberp(sk)) {
    return al_wrap((xaBeWasmShadowLo() + al_wrap((sk * 1024n))));
  } else if (al_truthy(xaBeWasmO(mc, "compact"))) {
    return 331776n;
  } else {
    return 1183744n;
  }
}

/** Output capture buffer used by wasm32-unknown-unknown writes, right above the shadow stack. */
export function xaBeWasmOutbuf(mc: unknown): unknown {
  return xaBeWasmShadowHi(mc);
}

/** Output capture buffer capacity in bytes (1 MiB, 4 KiB under --wasm-compact). */
export function xaBeWasmOutbufCap(mc: unknown): unknown {
  if (al_truthy(xaBeWasmO(mc, "compact"))) {
    return 4096n;
  } else {
    return 1048576n;
  }
}

/** NUL-terminated last-error buffer returned by `alien_last_error` (4 KiB, right after the output buffer). */
export function xaBeWasmLasterr(mc: unknown): unknown {
  return (xaBeWasmOutbuf(mc) + xaBeWasmOutbufCap(mc));
}

/** Scratch cells for capture length, exit code, WASI ciovec, errno scratch and the clock result. */
export function xaBeWasmScratch(mc: unknown): unknown {
  return (xaBeWasmLasterr(mc) + 4096n);
}

/** Base address of the static data image (runtime + user data). */
export function xaBeWasmDataBase(mc: unknown): unknown {
  return (xaBeWasmScratch(mc) + 4096n);
}

/** Initial extent of the non-moving host FFI exchange arena after static data (4 MiB, 64 KiB under --wasm-compact). */
export function xaBeWasmFfiSize(mc: unknown): unknown {
  if (al_truthy((mc.get("mcu-nogc") ?? null))) {
    return 0n;
  } else if (al_truthy(xaBeWasmO(mc, "compact"))) {
    return 65536n;
  } else {
    return 4194304n;
  }
}

/** Default maximum linear memory pages (256 MiB; override via --wasm-max-pages up to 65536 = 4 GiB). */
export function xaBeWasmMaxPages(): unknown {
  return 4096n;
}

/** Global index of the heap pointer ($hp). */
export function xaBeWasmGHp(): unknown {
  return 0n;
}

/** Global index of the heap limit ($hl). */
export function xaBeWasmGHl(): unknown {
  return 1n;
}

/** Global index of the current shadow frame pointer ($fp, 0 = none). */
export function xaBeWasmGFp(): unknown {
  return 2n;
}

/** Global index of the shadow stack pointer ($ssp, lowest used byte). */
export function xaBeWasmGSsp(): unknown {
  return 3n;
}

/** Global index of the current closure ($clo, read by l.clo.self). */
export function xaBeWasmGClo(): unknown {
  return 4n;
}

/** Global index of the dynamic result count ($mvn, i32). */
export function xaBeWasmGMvn(): unknown {
  return 5n;
}

/** Global index of extra result register k (1..7). */
export function xaBeWasmGMv(k: unknown): unknown {
  return al_wrap((5n + k));
}

/** Global index of the memory limit minus the 4 KiB guard ($memlim4k, i64). */
export function xaBeWasmGMemlim(): unknown {
  return 13n;
}

/** Global index of the runtime-initialized flag ($inited, i32). */
export function xaBeWasmGInited(): unknown {
  return 14n;
}

/** Global index of the FFI arena bump pointer ($ffibrk, i64). */
export function xaBeWasmGFfibrk(): unknown {
  return 15n;
}

/** Global index of the FFI arena end ($ffiend, i64). */
export function xaBeWasmGFfiend(): unknown {
  return 16n;
}

/** Global index of the allocation stress flag (i32, off by default). */
export function xaBeWasmGGcStress(): unknown {
  return 17n;
}

/** Global index of the number of collections requested by the stress flag. */
export function xaBeWasmGGcStressCount(): unknown {
  return 18n;
}

/**
 * Global index of the in-wasm flag ($act, i32): set while an export-c wrapper or the entry point runs wasm code and
 * cleared around host import calls, so a host entry that still finds it set knows an uncatchable trap killed the
 * previous activation.
 */
export function xaBeWasmGAct(): unknown {
  return 19n;
}

/** Global index of the innermost suspended host import record ($imp_rec, i64 shadow-stack address, 0 = none). */
export function xaBeWasmGImpRec(): unknown {
  return 20n;
}

/** Per-width limit globals ($memlim4k - nb for nb = 1, 2, 4, 8, 16) of the inline bounds check, or nil for other widths. */
export function xaBeWasmGLim(nb: unknown): unknown {
  if ((nb === 1n)) {
    return 21n;
  } else if ((nb === 2n)) {
    return 22n;
  } else if ((nb === 4n)) {
    return 23n;
  } else if ((nb === 8n)) {
    return 24n;
  } else if ((nb === 16n)) {
    return 25n;
  } else {
    return null;
  }
}

/** Global index of the cached current shadow-frame root-slot base ($tsb, i32 linear address, mirrors $fp - 8*(N+1)). */
export function xaBeWasmGTsb(): unknown {
  return 26n;
}

/**
 * Lowest shadow-stack address ordinary functions may allocate down to; the 64 KiB red zone below it is reserved for
 * noguard runtime routines (the fatal-error path) so reporting an overflow never needs more stack.
 */
export function xaBeWasmShadowSoft(): unknown {
  return al_wrap((xaBeWasmShadowLo() + 65536n));
}

/** Absolute address of the with-arena depth TC slot (TC[65496]). */
export function xaBeWasmTcArenaDepth(): unknown {
  return al_wrap((xaBeWasmTcBase() + 65496n));
}

/** Absolute address of the FFI cleanup list head TC slot (TC[70064], ffi-cleanup-top). */
export function xaBeWasmTcFfiTop(): unknown {
  return al_wrap((xaBeWasmTcBase() + 70064n));
}

/** Absolute address of the c-str scratch arena top offset (TC[70080]). */
export function xaBeWasmTcCstrTop(): unknown {
  return al_wrap((xaBeWasmTcBase() + 70080n));
}

/** Absolute address of the saved with-arena snapshot stack head (TC[70088], wasm32 fresh-arena tasks). */
export function xaBeWasmTcArenaSave(): unknown {
  return al_wrap((xaBeWasmTcBase() + 70088n));
}

/**
 * Bytes of a host import record on the shadow stack: {prev record, $fp, arena depth, FFI cleanup head, c-str scratch
 * top, $act} at offsets 0..40.
 */
export function xaBeWasmHostRecSize(): unknown {
  return 48n;
}

/** Static message reported by rt_wasm_oob_trap (formatted like rt_fatal_str output). */
export function xaBeWasmMsgOob(): unknown {
  return "LispError: Memory access out of bounds\n";
}

/** Static message reported by rt_wasm_stack_trap when the shadow stack floor is reached. */
export function xaBeWasmMsgStk(): unknown {
  return "LispError: Stack overflow\n";
}

/** Type index of the uniform closure signature (env i64, argv i32, argc i32) -> i64. */
export function xaBeWasmCloType(): unknown {
  return 0n;
}

/** Type index of the empty () -> () signature (exception tags). */
export function xaBeWasmVoidType(): unknown {
  return 1n;
}

/** Exception tag index used to unwind the wasm stack on process exit (unknown-unknown and lib modes). */
export function xaBeWasmExitTag(): unknown {
  return 0n;
}

/** Exception tag index used by catch-return / xa-try non-local exits. */
export function xaBeWasmNlxTag(): unknown {
  return 1n;
}

/** Round up to a multiple of a power-of-two alignment. */
export function xaBeWasmAlign(n: unknown, a: unknown): unknown {
  return (al_div((n + (a - 1n)), a) * a);
}

/** Thread-last friendly map update (`(->> m (xa-be-wasm-mput k v))` == `(put m k v)`). */
export function xaBeWasmMput(k: unknown, v: unknown, m: unknown): unknown {
  return mapPut(m, k, v);
}

/** Fetch a string-keyed entry from a persistent map context, or nil. */
export function xaBeWasmMg(m: unknown, k: unknown): unknown {
  return (m.get(k) ?? null);
}

/** Prepend every element of a forward list onto a reversed accumulator. */
export function xaBeWasmRevcat(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaBeWasmRevcat(tail(xs), cons(head(xs), acc));
  }
}

/** Expand a list of string keys into (equal v ...) tests for xa-be-wasm-str-case. */
// local
function xaBeWasmStrEqs(v: unknown, ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    return xaBeWasmStrEqs(v, tail(ks), cons([sym("equal"), v, head(ks)], acc));
  }
}

/** Lower xa-be-wasm-str-case clauses into cond clauses (supports string, list of strings, or else/t). */
// local
function xaBeWasmStrClauses(v: unknown, cls: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return reverse(acc);
  } else {
    const cl = head(cls);
    const pat = head(cl);
    const body = tail(cl);
    if ((symbolp(pat) && (al_eq(pat, true) || al_equal(stringDowncase(al_str(pat)), "else")))) {
      return xaBeWasmStrClauses(v, tail(cls), cons(cons(true, body), acc));
    } else if (stringp(pat)) {
      return xaBeWasmStrClauses(v, tail(cls), cons(cons([sym("equal"), v, pat], body), acc));
    } else if ((pairp(pat) && (tail(pat) === null) && stringp(head(pat)))) {
      return xaBeWasmStrClauses(v, tail(cls), cons(cons([sym("equal"), v, head(pat)], body), acc));
    } else if (pairp(pat)) {
      return xaBeWasmStrClauses(v, tail(cls), cons(cons(cons(sym("or"), xaBeWasmStrEqs(v, pat, null)), body), acc));
    } else {
      throw new Error("xa-be-wasm-str-case: invalid key pattern");
    }
  }
}

/** Stage-0 string dispatch macro expanding to cond over equal tests with single scrutinee evaluation. */
// macro
export function xaBeWasmStrCase(v: unknown, ...clauses: readonly unknown[]): unknown {
  if ((symbolp(v) && (!(v === null)) && (!(al_eq(v, true))))) {
    return cons(sym("cond"), xaBeWasmStrClauses(v, clauses, null));
  } else {
    const sv = sym("v#");
    return [sym("let"), [[sv, v]], cons(sym("cond"), xaBeWasmStrClauses(sv, clauses, null))];
  }
}

/** Lower one xa-be-wasm-asm step into a forward list of ->> pipeline forms; unknown forms pass through unchanged. */
// local
function xaBeWasmAsmStep(form: unknown): unknown {
  if ((symbolp(form) && (!(form === null)) && (!(al_eq(form, true))))) {
    return [form];
  } else if ((pairp(form) && symbolp(head(form)))) {
    const h = stringDowncase(al_str(head(form)));
    const a = tail(form);
    return xaBeWasmStrCase(h, "lget"([cons(sym("xa-obj-wasm-local-get"), a)]), "lset"([cons(sym("xa-obj-wasm-local-set"), a)]), "ltee"([cons(sym("xa-obj-wasm-local-tee"), a)]), "gget"([cons(sym("xa-obj-wasm-global-get"), a)]), "gset"([cons(sym("xa-obj-wasm-global-set"), a)]), "i32"([cons(sym("xa-obj-wasm-i32-const"), a)]), "i64"([cons(sym("xa-obj-wasm-i64-const"), a)]), "f64b"([cons(sym("xa-obj-wasm-f64-const-bits"), a)]), "op"([cons(sym("xa-obj-wasm-op"), a)]), "mem"([cons(sym("xa-obj-wasm-mem"), a)]), "call"([cons(sym("xa-obj-wasm-call"), a)]), "call-fn"([[sym("xa-obj-wasm-call"), [sym("xa-be-wasm-fidx"), head(a), head(tail(a))]]]), "rcall"([cons(sym("xa-be-wasm-rcall"), a)]), "icall"([cons(sym("xa-obj-wasm-call-indirect"), a)]), "ricall"([cons(sym("xa-be-wasm-ricall"), a)]), "if"([cons(sym("xa-obj-wasm-if"), a)]), "else"([[sym("xa-obj-wasm-else")]]), "end"([[sym("xa-obj-wasm-end")]]), "br"([cons(sym("xa-obj-wasm-br"), a)]), "drop"([[sym("xa-obj-wasm-drop")]]), "ret"([[sym("xa-obj-wasm-return")]]), "unreach"([[sym("xa-obj-wasm-unreachable")]]), "select"([[sym("xa-obj-wasm-select")]]), "try"([cons(sym("xa-obj-wasm-try"), a)]), "catch"([cons(sym("xa-obj-wasm-catch"), a)]), "catch-all"([[sym("xa-obj-wasm-catch-all")]]), "rethrow"([cons(sym("xa-obj-wasm-rethrow"), a)]), "throw"([cons(sym("xa-obj-wasm-throw"), a)]), "mcopy"([[sym("xa-obj-wasm-memory-copy")]]), "mfill"([[sym("xa-obj-wasm-memory-fill")]]), "msize"([[sym("xa-obj-wasm-memory-size")]]), "mgrow"([[sym("xa-obj-wasm-memory-grow")]]), "trap-if"(
      [
        [sym("xa-obj-wasm-if"), 64n],
        [sym("xa-obj-wasm-call"), [sym("xa-be-wasm-fidx"), head(a), head(tail(a))]],
        [sym("xa-obj-wasm-unreachable")],
        [sym("xa-obj-wasm-end")]
      ]
    ), else_([form]));
  } else {
    throw new Error("xa-be-wasm-asm: invalid instruction form");
  }
}

/** Tail-recursively lower all xa-be-wasm-asm forms into a forward list of ->> steps. */
// local
function xaBeWasmAsmSteps(ops: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    return xaBeWasmAsmSteps(tail(ops), xaBeWasmRevcat(xaBeWasmAsmStep(head(ops)), acc));
  }
}

/** Stage-0 macro threading concise Wasm instructions and helpers onto a reversed byte accumulator via ->>. */
// macro
export function xaBeWasmAsm(acc: unknown, ...ops: readonly unknown[]): unknown {
  return cons(sym("->>"), cons(acc, xaBeWasmAsmSteps(ops, null)));
}

/** Append a reversed-accumulator fragment (newest first) onto another reversed accumulator. */
export function xaBeWasmAccAppend(fragRev: unknown, acc: unknown): unknown {
  return xaBeWasmRevcat(reverse(fragRev), acc);
}

/** Map an AIR type to its wasm valtype byte (126 i64 for val/int/ptr, 127 i32 for b1, 124 f64, 125 f32, 123 v128). */
export function xaBeWasmVt(ty: unknown): unknown {
  const s = (stringp(ty) ? ty : (symbolp(ty) ? al_str(ty) : (pairp(ty) ? "vec" : "val")));
  if (al_equal(s, "f64")) {
    return 124n;
  } else if (al_equal(s, "f32")) {
    return 125n;
  } else if (al_equal(s, "b1")) {
    return 127n;
  } else if (al_equal(s, "vec")) {
    return 123n;
  } else {
    return 126n;
  }
}

/** Normalize an AIR type to a plain string name ("vec" for SIMD vector types). */
export function xaBeWasmTyname(ty: unknown): unknown {
  if (stringp(ty)) {
    return ty;
  } else if (symbolp(ty)) {
    return al_str(ty);
  } else if (pairp(ty)) {
    return "vec";
  } else {
    return "val";
  }
}

/** Map an AIR result-type list to the wasm result list (first result only; extras travel in $mv globals). */
export function xaBeWasmResVts(rets: unknown): unknown {
  if ((rets === null)) {
    return null;
  } else {
    return [xaBeWasmVt(head(rets))];
  }
}

/** Map an AIR parameter list ((name type facts) ...) to wasm valtypes. */
export function xaBeWasmParamVts(params: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return reverse(acc);
  } else {
    return xaBeWasmParamVts(tail(params), cons(xaBeWasmVt(xaAirVParamType(head(params))), acc));
  }
}

/** Return a list of n copies of x. */
export function xaBeWasmRepeat(x: unknown, n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaBeWasmRepeat(x, al_wrap((n - 1n)), cons(x, acc));
  }
}

/** Push an address placeholder for data label `lbl` + `addend` as an `i64.const` (resolved after data layout). */
export function xaBeWasmAddr64(lbl: unknown, addend: unknown, acc: unknown): unknown {
  return cons([sym("a64"), lbl, addend], acc);
}

/** Push an address placeholder for data label `lbl` + `addend` as an `i32.const`. */
export function xaBeWasmAddr32(lbl: unknown, addend: unknown, acc: unknown): unknown {
  return cons([sym("a32"), lbl, addend], acc);
}

/**
 * Expand a reversed body accumulator with address and thunk-slot placeholders into a forward byte list using
 * `amap` and `thunks`; `(tbr)` trap branches pass through to the post-pass of xa-obj-wasm-pp-body.
 */
export function xaBeWasmResolveBody(rev: unknown, amap: unknown, thunks: unknown, out: unknown): unknown {
  if ((rev === null)) {
    return out;
  } else {
    const x = head(rev);
    if ((pairp(x) && (al_eq(head(x), sym("a64")) || al_eq(head(x), sym("a32"))))) {
      const lbl = nth(1n, x);
      const a = (amap.get(lbl) ?? null);
      const _ = (
        (a === null)
          ? (() => { throw new Error(("xa-be-wasm: unresolved data label " + al_str(lbl))); })()
          : true
      );
      const v = (a + nth(2n, x));
      const bs = (al_eq(head(x), sym("a64")) ? xaObjWasmI64Const(v, null) : xaObjWasmI32Const(v, null));
      return xaBeWasmResolveBody(tail(rev), amap, thunks, xaBeWasmRevcat(bs, out));
    } else if ((pairp(x) && al_eq(head(x), sym("tslot")))) {
      const fnm = nth(1n, x);
      const sl = ((thunks === null) ? null : (thunks.get(fnm) ?? null));
      const _ = (
        (sl === null)
          ? (() => { throw new Error(("xa-be-wasm: unresolved thunk slot " + al_str(fnm))); })()
          : true
      );
      const bs = xaObjWasmI64Const(sl, null);
      return xaBeWasmResolveBody(tail(rev), amap, thunks, xaBeWasmRevcat(bs, out));
    } else {
      return xaBeWasmResolveBody(tail(rev), amap, thunks, cons(x, out));
    }
  }
}

/** Return types of the hand-written wasm intrinsics called from Alien-S routines (added to the lowering sigs). */
export function xaBeWasmIntrinsicSigs(m: unknown): unknown {
  const __th_1 = m;
  const __th_2 = xaSbPut("rt_wasm_memory_size", ["i64"], __th_1);
  const __th_3 = xaSbPut("rt_wasm_memory_grow", ["i64"], __th_2);
  const __th_4 = xaSbPut("rt_wasm_host_write", ["i64"], __th_3);
  const __th_5 = xaSbPut("rt_wasm_host_read", ["i64"], __th_4);
  const __th_6 = xaSbPut("rt_wasm_host_exit", null, __th_5);
  const __th_7 = xaSbPut("rt_wasm_clock_ns", ["i64"], __th_6);
  const __th_8 = xaSbPut("rt_wasm_wall_ns", ["i64"], __th_7);
  return xaSbPut("rt_wasm_stack_trap", null, __th_8);
}

/** Wasm emulation of the Linux syscalls the portable runtime issues, plus fail-closed reporting helpers. */
export function xaBeWasmRtSysRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_wasm_sys_mmap",
      [
        [sym("addr"), sym("i64")],
        [sym("len"), sym("i64")],
        [sym("prot"), sym("i64")],
        [sym("flags"), sym("i64")],
        [sym("fd"), sym("i64")],
        [sym("off"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("!="), sym("fd"), -1n], [sym("ret"), -19n]],
      [sym("if"), [sym("<="), sym("len"), 0n], [sym("ret"), -22n]],
      [sym("if"), [sym("u>"), sym("len"), 1073741824n], [sym("ret"), -12n]],
      [
        sym("let*"),
        [
          [sym("sz"), sym("i64"), [sym("and"), [sym("+"), sym("len"), 4095n], -4096n]],
          [sym("prev"), sym("i64"), [sym("sym-addr"), "rt_wasm_mm_free"]],
          [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("prev")], 0n]],
          [sym("bc"), sym("i64"), [sym("sym-addr"), "rt_wasm_mm_brk"]],
          [sym("top"), sym("i64"), [sym("shl"), [sym("call"), "rt_wasm_memory_size"], 16n]],
          [sym("zl"), sym("i64"), sym("sz")]
        ],
        [
          sym("while"),
          [
            sym("and"),
            [sym("!="), sym("cur"), 0n],
            [sym("u<"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n], sym("sz")]
          ],
          [sym("set!"), sym("prev"), sym("cur")],
          [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("cur"), 0n],
          [
            sym("let*"),
            [
              [sym("brk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bc")], 0n]],
              [sym("need"), sym("i64"), [sym("+"), sym("brk"), sym("sz")]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u>"), sym("need"), sym("top")],
                [
                  sym("<"),
                  [
                    sym("call"),
                    "rt_wasm_memory_grow",
                    [sym("shr"), [sym("-"), [sym("+"), sym("need"), 65535n], sym("top")], 16n]
                  ],
                  0n
                ]
              ],
              [sym("ret"), -12n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bc")], 0n, sym("need")],
            [
              sym("set!"),
              sym("zl"),
              [sym("select"), [sym("u<"), sym("need"), sym("top")], sym("sz"), [sym("-"), sym("top"), sym("brk")]]
            ],
            [sym("set!"), sym("cur"), sym("brk")]
          ],
          [
            sym("let"),
            [
              [sym("csz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]],
              [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]
            ],
            [
              sym("if"),
              [sym("u>"), sym("csz"), sym("sz")],
              [
                sym("let"),
                [[sym("rem"), sym("i64"), [sym("+"), sym("cur"), sym("sz")]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rem")], 0n, sym("nxt")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rem")], 8n, [sym("-"), sym("csz"), sym("sz")]],
                [sym("set!"), sym("nxt"), sym("rem")]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 0n, sym("nxt")]
          ]
        ],
        [sym("memset"), [sym("i64->ptr"), sym("cur")], 0n, sym("zl")],
        [sym("ret"), sym("cur")]
      ]
    ],
    [
      sym("routine"),
      "rt_wasm_sys_munmap",
      [[sym("addr"), sym("i64")], [sym("len"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("bc"), sym("i64"), [sym("sym-addr"), "rt_wasm_mm_brk"]],
          [
            sym("end"),
            sym("i64"),
            [sym("+"), sym("addr"), [sym("and"), [sym("+"), sym("len"), 4095n], -4096n]]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<="), sym("len"), 0n],
            [sym("!="), [sym("and"), sym("addr"), 4095n], 0n],
            [sym("<"), sym("addr"), [sym("sym-addr"), "rt_wasm_mmap_base"]],
            [sym("u>"), sym("end"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bc")], 0n]]
          ],
          [sym("ret"), -22n]
        ],
        [
          sym("tailcall"),
          "rt_wasm_fl_put",
          [sym("sym-addr"), "rt_wasm_mm_free"],
          sym("addr"),
          sym("end"),
          sym("bc")
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_wasm_fl_put",
      [
        [sym("head"), sym("i64")],
        [sym("h"), sym("i64")],
        [sym("end"), sym("i64")],
        [sym("bc"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("pp"), sym("i64"), sym("head")],
          [sym("p"), sym("i64"), sym("head")],
          [sym("c"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("head")], 0n]],
          [sym("a"), sym("i64"), sym("h")]
        ],
        [
          sym("while"),
          [sym("u<"), [sym("-"), sym("c"), 1n], [sym("-"), sym("h"), 1n]],
          [sym("set!"), sym("pp"), sym("p")],
          [sym("set!"), sym("p"), sym("c")],
          [sym("set!"), sym("c"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 0n]]
        ],
        [
          sym("let"),
          [
            [
              sym("pe"),
              sym("i64"),
              [
                sym("select"),
                [sym("=="), sym("p"), sym("head")],
                0n,
                [sym("+"), sym("p"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 8n]]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("pe"), sym("h")],
              [sym("u<"), [sym("-"), sym("c"), 1n], [sym("-"), sym("end"), 1n]]
            ],
            [sym("ret"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("c"), sym("end")],
            [
              sym("progn"),
              [
                sym("set!"),
                sym("end"),
                [sym("+"), sym("c"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 8n]]
              ],
              [sym("set!"), sym("c"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 0n]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("pe"), sym("h")],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("h")], 8n, 0n],
              [sym("set!"), sym("a"), sym("p")],
              [sym("set!"), sym("p"), sym("pp")]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("bc"), 0n],
              [sym("=="), sym("end"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bc")], 0n]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bc")], 0n, sym("a")],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 0n, sym("c")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 8n, [sym("-"), sym("end"), sym("a")]],
              [sym("set!"), sym("c"), sym("a")]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n, sym("c")],
          [sym("ret"), 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_wasm_sys_write",
      [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<"), sym("n"), 0n], [sym("ret"), -22n]],
      [sym("tailcall"), "rt_wasm_host_write", sym("fd"), sym("buf"), sym("n")]
    ],
    [
      sym("routine"),
      "rt_wasm_sys_read",
      [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<"), sym("n"), 0n], [sym("ret"), -22n]],
      [sym("tailcall"), "rt_wasm_host_read", sym("fd"), sym("buf"), sym("n")]
    ],
    [
      sym("routine"),
      "rt_wasm_sys_exit_group",
      [[sym("code"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_wasm_host_exit", sym("code")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_wasm_sys_exit",
      [[sym("code"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_wasm_host_exit", sym("code")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_wasm_sys_clock_gettime",
      [[sym("clk"), sym("i64")], [sym("ts"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("ns"), sym("i64"), [sym("call"), "rt_wasm_clock_ns", sym("clk")]]],
        [sym("if"), [sym("<"), sym("ns"), 0n], [sym("ret"), sym("ns")]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0n, [sym("udiv"), sym("ns"), 1000000000n]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8n, [sym("urem"), sym("ns"), 1000000000n]],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_wasm_retguard",
      [[sym("v"), sym("val")], [sym("code"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]],
          [
            sym("kd"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("tg"), 5n],
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
              -1n
            ]
          ]
        ],
        [sym("if"), [sym("=="), sym("code"), 0n], [sym("ret"), sym("v")]],
        [
          sym("if"),
          [sym("=="), sym("code"), 1n],
          [
            sym("progn"),
            [sym("if"), [sym("=="), sym("tg"), 0n], [sym("ret"), sym("v")]],
            [sym("call-void"), "rt_err_i64_val", sym("w")],
            [sym("ret"), sym("v")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 2n],
          [sym("if"), [sym("=="), sym("kd"), 216n], [sym("ret"), sym("v")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 3n],
          [sym("if"), [sym("=="), sym("tg"), 2n], [sym("ret"), sym("v")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 4n],
          [sym("if"), [sym("=="), sym("tg"), 3n], [sym("ret"), sym("v")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 5n],
          [sym("if"), [sym("=="), sym("tg"), 1n], [sym("ret"), sym("v")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 6n],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("w"), 7n], [sym("=="), sym("tg"), 1n]],
            [sym("ret"), sym("v")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 7n],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), sym("kd"), 104n],
              [sym("=="), sym("kd"), 120n],
              [sym("=="), sym("kd"), 152n]
            ],
            [sym("ret"), sym("v")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 8n],
          [sym("if"), [sym("=="), sym("kd"), 168n], [sym("ret"), sym("v")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 9n],
          [sym("if"), [sym("=="), sym("tg"), 4n], [sym("ret"), sym("v")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 10n],
          [sym("if"), [sym("=="), sym("kd"), 200n], [sym("ret"), sym("v")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 11n],
          [sym("if"), [sym("=="), sym("kd"), 72n], [sym("ret"), sym("v")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 12n],
          [sym("if"), [sym("=="), sym("kd"), 136n], [sym("ret"), sym("v")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 13n],
          [sym("if"), [sym("=="), sym("kd"), 56n], [sym("ret"), sym("v")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 14n],
          [sym("if"), [sym("=="), sym("kd"), 88n], [sym("ret"), sym("v")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 15n],
          [sym("if"), [sym("=="), sym("kd"), 184n], [sym("ret"), sym("v")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 16n],
          [sym("if"), [sym("=="), sym("kd"), 248n], [sym("ret"), sym("v")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 17n],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("tg"), 0n], [sym("=="), sym("tg"), 6n], [sym("=="), sym("kd"), 216n]],
            [sym("ret"), sym("v")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 18n],
          [sym("if"), [sym("=="), sym("tg"), 6n], [sym("ret"), sym("v")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 19n],
          [sym("if"), [sym("=="), sym("kd"), 176n], [sym("ret"), sym("v")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 20n],
          [sym("if"), [sym("=="), sym("kd"), 120n], [sym("ret"), sym("v")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 21n],
          [sym("if"), [sym("=="), sym("kd"), 152n], [sym("ret"), sym("v")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 22n],
          [sym("if"), [sym("=="), sym("kd"), 64n], [sym("ret"), sym("v")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("code"), 23n],
          [sym("if"), [sym("=="), sym("kd"), 96n], [sym("ret"), sym("v")]]
        ],
        [sym("call-void"), "rt_err_type"],
        [sym("ret"), sym("v")]
      ]
    ]
  ];
}

/** Wasm replacements for portable runtime routines whose portable bodies need host libc or native stacks. */
export function xaBeWasmRtOverrideRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_stack_limit_raw",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("ret"), 266240n]
    ],
    [
      sym("routine"),
      "rt_pal_stack_limit",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), 266240n]
    ],
    [
      sym("routine"),
      "rt_b_sys_time_ns",
      null,
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 1n],
      [
        sym("let"),
        [[sym("ns"), sym("i64"), [sym("call"), "rt_wasm_clock_ns", 1n]]],
        [
          sym("if"),
          [sym("<"), sym("ns"), 0n],
          [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("sar"), [sym("shl"), sym("ns"), 3n], 3n], sym("ns")],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("ns"), 3n]]]
        ],
        [sym("tailcall"), "rt_u64_to_val", sym("ns")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_sys_wall_seconds",
      null,
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 1n],
      [
        sym("let"),
        [[sym("ns"), sym("i64"), [sym("call"), "rt_wasm_wall_ns"]]],
        [sym("if"), [sym("<"), sym("ns"), 0n], [sym("ret"), [sym("fix-word"), -8n]]],
        [
          sym("let"),
          [[sym("sec"), sym("i64"), [sym("sdiv"), sym("ns"), 1000000000n]]],
          [
            sym("if"),
            [
              sym("and"),
              [sym(">="), sym("sec"), 0n],
              [sym("=="), [sym("sar"), [sym("shl"), sym("sec"), 3n], 3n], sym("sec")]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("sec"), 3n]]]
          ],
          [sym("ret"), [sym("fix-word"), -8n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_print_backtrace",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_fatal_str",
      [[sym("msg"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_restore_heap_regs"],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_err_pfx"]],
      [sym("call-void"), "rt_write_cstr", 2n, sym("msg")],
      [sym("call-void"), "rt_fatal_nl", sym("msg")],
      [sym("sys-void"), sym("exit_group"), 1n],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_pal_init_fsgsbase",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_sigaction_ign_pipe",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_init_main_stk",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_main_stk_limit"]], 0n, 266240n],
      [sym("tc-store"), sym("stack-limit"), 266240n],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_sb_stack_err",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_wasm_stack_trap"],
      [sym("ret")]
    ]
  ];
}

/** Collect every SSA variable name referenced by a parsed operand (vars, block refs, switch arms) onto acc. */
export function xaBeWasmOpVars(op: unknown, acc: unknown): unknown {
  if ((!pairp(op))) {
    return acc;
  } else if (al_eq(head(op), sym("var"))) {
    return cons(nth(1n, op), acc);
  } else if (al_eq(head(op), sym("blk-ref"))) {
    return xaBeWasmOpsVars(nth(2n, op), acc);
  } else if (symbolp(head(op))) {
    return xaBeWasmOpsVars(tail(op), acc);
  } else {
    return xaBeWasmOpsVars(op, acc);
  }
}

/** Collect SSA variable names referenced by a list of operands. */
export function xaBeWasmOpsVars(ops: unknown, acc: unknown): unknown {
  if ((!pairp(ops))) {
    return acc;
  } else {
    return xaBeWasmOpsVars(tail(ops), xaBeWasmOpVars(head(ops), acc));
  }
}

/** Collect block-ref target names reachable from an operand tree onto acc. */
export function xaBeWasmOpBrefs(op: unknown, acc: unknown): unknown {
  if ((!pairp(op))) {
    return acc;
  } else if (al_eq(head(op), sym("blk-ref"))) {
    return cons(nth(1n, op), acc);
  } else if (al_eq(head(op), sym("var"))) {
    return acc;
  } else if (symbolp(head(op))) {
    return xaBeWasmOpsBrefs(tail(op), acc);
  } else {
    return xaBeWasmOpsBrefs(op, acc);
  }
}

/** Collect block-ref target names from a list of operands. */
export function xaBeWasmOpsBrefs(ops: unknown, acc: unknown): unknown {
  if ((!pairp(ops))) {
    return acc;
  } else {
    return xaBeWasmOpsBrefs(tail(ops), xaBeWasmOpBrefs(head(ops), acc));
  }
}

/** Return the successor block names of a terminator (empty for ret/tailcall/trap/unreachable). */
export function xaBeWasmTermSuccs(tm: unknown): unknown {
  if ((tm === null)) {
    return null;
  } else {
    return reverse(xaBeWasmOpsBrefs(xaAirTermArgs(tm), null));
  }
}

/** Return the AIR type string of a value name from the function value table (defaults to "val"). */
export function xaBeWasmVty(name: unknown, valtbl: unknown): unknown {
  const e = ((valtbl === null) ? null : (valtbl.get(name) ?? null));
  if ((e === null)) {
    return "val";
  } else {
    return xaBeWasmTyname(nth(1n, e));
  }
}

/** Test whether a value name is GC-traced (AIR type val without proven immediate fact `fix` or `nogc-imm`). */
export function xaBeWasmValP(name: unknown, valtbl: unknown): unknown {
  const e = ((valtbl === null) ? null : (valtbl.get(name) ?? null));
  return (
    al_equal(((e === null) ? "val" : xaBeWasmTyname(nth(1n, e))), "val") &&
    al_bool((!(pairp(e) &&
      (al_truthy(xaAirVHasFactP(nth(2n, e), "fix")) ||
        al_truthy(xaAirVHasFactP(nth(2n, e), "nogc-imm"))))))
  );
}

/** Runtime routines proven not to collect (wasm intrinsics, sys emulation, and the AArch64 kit's nogc list). */
export function xaBeWasmRtNogcP(nm: unknown): unknown {
  return (
    ((al_len(nm) >= 8n) &&
      al_equal(al_sub(nm, 0n, 8n), "rt_wasm_") &&
      (!(al_equal(nm, "rt_wasm_retguard"))) &&
      (!(al_equal(nm, "rt_wasm_f64_from_num"))))
      ? true
      : (al_equal(nm, "rt_rem_slot") ? true : xaBeA64RtNogcP(nm))
  );
}

/**
 * Classify whether an instruction is a GC safepoint (may allocate or move objects). A direct call to a function in
 * the no-collection set ng (xa-be-wasm-nogc-set) is not a safepoint.
 */
export function xaBeWasmSafepointP(ins: unknown, ng: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  if (((al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) &&
    (!((ng.get(xaAirVCalleeName(args)) ?? null) === null)))) {
    return null;
  } else if ((al_equal(op, "call") ||
    al_equal(op, "call.u") ||
    al_equal(op, "call.clo") ||
    al_equal(op, "h.mv.call") ||
    al_equal(op, "call.ext") ||
    al_equal(op, "l.alloc") ||
    al_equal(op, "l.alloc.fill") ||
    al_equal(op, "h.arena.enter") ||
    al_equal(op, "h.arena.exit"))) {
    return true;
  } else if (al_equal(op, "h.clo.new")) {
    return al_bool((xaListLen(args) > 1n));
  } else if (al_equal(op, "call.rt")) {
    const nm = xaAirVCalleeName(args);
    return al_bool((!(stringp(nm) && al_truthy(xaBeWasmRtNogcP(nm)))));
  } else {
    return null;
  }
}

/**
 * Collection summary of one AIR function for xa-be-wasm-nogc-set: (gc-p . callees). gc-p is set by any safepoint
 * that is not a direct call to a function in known; callees lists the known functions it calls or tail-calls.
 */
export function xaBeWasmGcScanFn(f: unknown, known: unknown): unknown {
  const blks = xaAirFnBlocks(f);
  return xaBeWasmGcScanBlks(blks, 0n, xaAirVNblks(blks), known, null, null);
}

/** Scan blocks i..n-1 (instructions and terminators) for xa-be-wasm-gc-scan-fn. */
export function xaBeWasmGcScanBlks(blks: unknown, i: unknown, n: unknown, known: unknown, gc: unknown, cs: unknown): unknown {
  if ((i >= n)) {
    return cons(gc, cs);
  } else {
    const b = xaAirVBlkAt(blks, i);
    const insts = xaAirBlkInsts(b);
    const r = xaBeWasmGcScanInsts(insts, 0n, xaAirVNinsts(insts), known, gc, cs);
    const tr = xaBeWasmGcScanTerm(xaAirBlkTerm(b), known, head(r), tail(r));
    return xaBeWasmGcScanBlks(blks, al_wrap((i + 1n)), n, known, head(tr), tail(tr));
  }
}

/** Classify one direct call of nm (rt-p for call.rt / tailcall.rt): (gc-p . callees) after it. */
export function xaBeWasmGcCall(nm: unknown, rtP: unknown, known: unknown, gc: unknown, cs: unknown): unknown {
  if ((!stringp(nm))) {
    return cons(true, cs);
  } else if ((al_truthy(rtP) && al_truthy(xaBeWasmRtNogcP(nm)))) {
    return cons(gc, cs);
  } else if ((!((known.get(nm) ?? null) === null))) {
    return cons(gc, cons(nm, cs));
  } else {
    return cons(true, cs);
  }
}

/** Scan instructions i..n-1 of a block for xa-be-wasm-gc-scan-fn. */
export function xaBeWasmGcScanInsts(insts: unknown, i: unknown, n: unknown, known: unknown, gc: unknown, cs: unknown): unknown {
  if ((i >= n)) {
    return cons(gc, cs);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const r = ((al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) ? xaBeWasmGcCall(xaAirVCalleeName(xaAirInstArgs(ins)), al_equal(op, "call.rt"), known, gc, cs) : (al_truthy(xaBeWasmSafepointP(ins, new Map())) ? cons(true, cs) : cons(gc, cs)));
    return xaBeWasmGcScanInsts(insts, al_wrap((i + 1n)), n, known, head(r), tail(r));
  }
}

/**
 * Classify a terminator: direct tail calls are call edges (a return guard may collect), closure tail calls collect;
 * returns, branches and traps (which never resume a wasm caller frame) do not.
 */
export function xaBeWasmGcScanTerm(tm: unknown, known: unknown, gc: unknown, cs: unknown): unknown {
  const op = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
  if ((al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt"))) {
    const r = xaBeWasmGcCall(xaAirVCalleeName(xaAirTermArgs(tm)), al_equal(op, "tailcall.rt"), known, gc, cs);
    return cons(al_or(head(r), () => al_bool((!(xaBeWasmRetguard(xaAirTermAttrs(tm)) === null)))), tail(r));
  } else if ((al_equal(op, "jump") ||
    al_equal(op, "br") ||
    al_equal(op, "br.cond") ||
    al_equal(op, "switch") ||
    al_equal(op, "trap") ||
    al_equal(op, "unreachable"))) {
    return cons(gc, cs);
  } else if ((al_equal(op, "ret") || al_equal(op, "ret.u"))) {
    return cons((al_truthy(gc) ? gc : al_bool((!(xaBeWasmRetguard(xaAirTermAttrs(tm)) === null)))), cs);
  } else {
    return cons(true, cs);
  }
}

/** Name -> t map of the given AIR functions. */
export function xaBeWasmFnNameSet(fns: unknown, m: unknown): unknown {
  if ((fns === null)) {
    return m;
  } else {
    return xaBeWasmFnNameSet(tail(fns), mapPut(m, xaAirFnName(head(fns)), true));
  }
}

/** Scan every function: (seed-gc-names . callee->callers map). */
export function xaBeWasmGcSummaries(fns: unknown, known: unknown, seeds: unknown, rev: unknown): unknown {
  if ((fns === null)) {
    return cons(seeds, rev);
  } else {
    const nm = xaAirFnName(head(fns));
    const r = xaBeWasmGcScanFn(head(fns), known);
    return xaBeWasmGcSummaries(tail(fns), known, (al_truthy(head(r)) ? cons(nm, seeds) : seeds), xaBeWasmGcAddCallers(tail(r), nm, rev));
  }
}

/** List stored under key k of map m (nil when absent). */
export function xaBeWasmMgList(m: unknown, k: unknown): unknown {
  const v = (m.get(k) ?? null);
  if ((v === null)) {
    return null;
  } else {
    return v;
  }
}

/** Record nm as a caller of each callee in cs. */
export function xaBeWasmGcAddCallers(cs: unknown, nm: unknown, rev: unknown): unknown {
  if ((cs === null)) {
    return rev;
  } else {
    return xaBeWasmGcAddCallers(tail(cs), nm, mapPut(rev, head(cs), cons(nm, xaBeWasmMgList(rev, head(cs)))));
  }
}

/** Mark the worklist names and, transitively, all their callers as able to collect. */
export function xaBeWasmGcClose(work: unknown, rev: unknown, gcs: unknown): unknown {
  if ((work === null)) {
    return gcs;
  } else if ((!((gcs.get(head(work)) ?? null) === null))) {
    return xaBeWasmGcClose(tail(work), rev, gcs);
  } else {
    return xaBeWasmGcClose(xaAppendFast(xaBeWasmMgList(rev, head(work)), tail(work)), rev, mapPut(gcs, head(work), true));
  }
}

/** Known functions outside the collecting set. */
export function xaBeWasmGcComplement(fns: unknown, gcs: unknown, m: unknown): unknown {
  if ((fns === null)) {
    return m;
  } else if ((!((gcs.get(xaAirFnName(head(fns))) ?? null) === null))) {
    return xaBeWasmGcComplement(tail(fns), gcs, m);
  } else {
    return xaBeWasmGcComplement(tail(fns), gcs, mapPut(m, xaAirFnName(head(fns)), true));
  }
}

/**
 * Inter-procedural no-collection set (name -> t) over all AIR functions of the module: a function is in it when no
 * path that returns to its caller can reach a safepoint (allocation, arena exit, closure or host call, or a call to
 * a function outside the set). Calls to such functions need no shadow-stack spill and reload around them.
 */
export function xaBeWasmNogcSet(fns: unknown): unknown {
  const known = xaBeWasmFnNameSet(fns, new Map());
  const sm = xaBeWasmGcSummaries(fns, known, null, new Map());
  return xaBeWasmGcComplement(fns, xaBeWasmGcClose(head(sm), tail(sm), new Map()), new Map());
}

/** Val operands that must survive (be reloaded after) a safepoint because the op consumes them after allocating. */
export function xaBeWasmPostUses(ins: unknown, valtbl: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  if (al_equal(op, "h.clo.new")) {
    return xaBeWasmFilterVals(xaBeWasmOpsVars(tail(args), null), valtbl, null);
  } else if (al_equal(op, "l.alloc.fill")) {
    return xaBeWasmFilterVals(xaBeWasmOpsVars(tail(tail(args)), null), valtbl, null);
  } else {
    return null;
  }
}

/** Keep only val-typed names from a list. */
export function xaBeWasmFilterVals(names: unknown, valtbl: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else if (al_truthy(xaBeWasmValP(head(names), valtbl))) {
    return xaBeWasmFilterVals(tail(names), valtbl, cons(head(names), acc));
  } else {
    return xaBeWasmFilterVals(tail(names), valtbl, acc);
  }
}

/** Add a list of names to a set map. */
export function xaBeWasmSetAddList(names: unknown, m: unknown): unknown {
  if ((names === null)) {
    return m;
  } else {
    return xaBeWasmSetAddList(tail(names), mapPut(m, head(names), true));
  }
}

/** Remove a list of names from a set map. */
export function xaBeWasmSetDelList(names: unknown, m: unknown): unknown {
  if ((names === null)) {
    return m;
  } else {
    return xaBeWasmSetDelList(tail(names), mapDel(m, head(names)));
  }
}

/** Union of set maps b into a. */
export function xaBeWasmSetUnion(a: unknown, b: unknown): unknown {
  return xaBeWasmSetAddList(mapKeys(b), a);
}

/** Names of an instruction's destinations. */
export function xaBeWasmDstNames(dsts: unknown, acc: unknown): unknown {
  if ((dsts === null)) {
    return reverse(acc);
  } else {
    return xaBeWasmDstNames(tail(dsts), cons(xaAirVDstName(head(dsts)), acc));
  }
}

/** Names of a block's parameters. */
export function xaBeWasmParamNames(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaBeWasmParamNames(tail(ps), cons(xaAirVParamName(head(ps)), acc));
  }
}

/** Compute (gen . kill) val sets of one block (gen = upward-exposed val uses). */
export function xaBeWasmBlkGenkill(blk: unknown, valtbl: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const kill0 = xaBeWasmSetAddList(xaBeWasmParamNames(xaAirBlkParams(blk), null), new Map());
  const r = xaBeWasmGenkillLoop(insts, 0n, xaAirVNinsts(insts), valtbl, new Map(), kill0);
  const tm = xaAirBlkTerm(blk);
  const tuses = (
    (tm === null)
      ? null
      : xaBeWasmFilterVals(xaBeWasmOpsVars(xaAirTermArgs(tm), null), valtbl, null)
  );
  const gen = xaBeWasmGenAdd(tuses, tail(r), head(r));
  return cons(gen, tail(r));
}

/** Add uses not yet killed to gen. */
export function xaBeWasmGenAdd(uses: unknown, kill: unknown, gen: unknown): unknown {
  if ((uses === null)) {
    return gen;
  } else if ((!((kill.get(head(uses)) ?? null) === null))) {
    return xaBeWasmGenAdd(tail(uses), kill, gen);
  } else {
    return xaBeWasmGenAdd(tail(uses), kill, mapPut(gen, head(uses), true));
  }
}

/** Walk a block's instructions forward accumulating (gen . kill). */
export function xaBeWasmGenkillLoop(insts: unknown, i: unknown, n: unknown, valtbl: unknown, gen: unknown, kill: unknown): unknown {
  if ((i >= n)) {
    return cons(gen, kill);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const uses = xaBeWasmFilterVals(xaBeWasmOpsVars(xaAirInstArgs(ins), null), valtbl, null);
    const gen1 = xaBeWasmGenAdd(uses, kill, gen);
    const kill1 = xaBeWasmSetAddList(xaBeWasmDstNames(xaAirInstDsts(ins), null), kill);
    return xaBeWasmGenkillLoop(insts, al_wrap((i + 1n)), n, valtbl, gen1, kill1);
  }
}

/** Build per-block vectors: names, succ index lists, gen and kill sets. */
export function xaBeWasmCfgInfo(blks: unknown, valtbl: unknown): unknown {
  const n = xaAirVNblks(blks);
  const bidx = xaBeWasmBidxLoop(blks, 0n, n, new Map());
  return [n, bidx, xaBeWasmBlkInfos(blks, 0n, n, bidx, valtbl, new Map())];
}

/** Map block names to dispatcher indices. */
export function xaBeWasmBidxLoop(blks: unknown, i: unknown, n: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    return xaBeWasmBidxLoop(blks, al_wrap((i + 1n)), n, mapPut(m, xaAirBlkName(xaAirVBlkAt(blks, i)), i));
  }
}

/** Per-block (succ-indices gen kill) records as an index-keyed map. */
export function xaBeWasmBlkInfos(blks: unknown, i: unknown, n: unknown, bidx: unknown, valtbl: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const b = xaAirVBlkAt(blks, i);
    const succs = xaBeWasmNamesToIdx(xaBeWasmTermSuccs(xaAirBlkTerm(b)), bidx, null);
    const gk = xaBeWasmBlkGenkill(b, valtbl);
    return xaBeWasmBlkInfos(blks, al_wrap((i + 1n)), n, bidx, valtbl, mapPut(acc, i, [succs, head(gk), tail(gk)]));
  }
}

/** Translate block names to indices. */
export function xaBeWasmNamesToIdx(names: unknown, bidx: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const i = (bidx.get(head(names)) ?? null);
    if ((i === null)) {
      throw new Error(("xa-be-wasm: unknown block target " + al_str(head(names))));
    } else {
      return xaBeWasmNamesToIdx(tail(names), bidx, cons(i, acc));
    }
  }
}

/** Fetch the live-in set of block i (empty map when not yet computed). */
export function xaBeWasmSetOf(livein: unknown, i: unknown): unknown {
  const s = (livein.get(i) ?? null);
  if ((s === null)) {
    return new Map();
  } else {
    return s;
  }
}

/** Live-out of block i = union of successor live-ins. */
export function xaBeWasmLiveOut(succs: unknown, livein: unknown, acc: unknown): unknown {
  if ((succs === null)) {
    return acc;
  } else {
    return xaBeWasmLiveOut(tail(succs), livein, xaBeWasmSetUnion(acc, xaBeWasmSetOf(livein, head(succs))));
  }
}

/** One backward sweep of live-in recomputation; returns (changed-p . livein-vec). */
export function xaBeWasmLiveSweep(infos: unknown, livein: unknown, i: unknown, changed: unknown): unknown {
  if ((i < 0n)) {
    return cons(changed, livein);
  } else {
    const inf = (infos.get(i) ?? null);
    const out = xaBeWasmLiveOut(nth(0n, inf), livein, new Map());
    const in_ = xaBeWasmSetUnion(nth(1n, inf), xaBeWasmSetDelList(mapKeys(nth(2n, inf)), out));
    const old = xaBeWasmSetOf(livein, i);
    const same = al_bool((al_len(mapKeys(in_)) === al_len(mapKeys(old))));
    if (al_truthy(same)) {
      return xaBeWasmLiveSweep(infos, livein, al_wrap((i - 1n)), changed);
    } else {
      return xaBeWasmLiveSweep(infos, mapPut(livein, i, in_), al_wrap((i - 1n)), true);
    }
  }
}

/** Iterate live-in sweeps to a fixed point (sets only grow, so equal sizes mean equal sets). */
export function xaBeWasmLiveFix(infos: unknown, livein: unknown, n: unknown): unknown {
  const r = xaBeWasmLiveSweep(infos, livein, al_wrap((n - 1n)), null);
  if (al_truthy(head(r))) {
    return xaBeWasmLiveFix(infos, tail(r), n);
  } else {
    return tail(r);
  }
}

/** Backward walk over one block recording, for each safepoint instruction, the val names live across it. */
export function xaBeWasmAcrossBlk(insts: unknown, i: unknown, live: unknown, valtbl: unknown, bi: unknown, ng: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return acc;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const dn = xaBeWasmDstNames(xaAirInstDsts(ins), null);
    const after = xaBeWasmSetDelList(dn, live);
    const acc1 = (
      al_truthy(xaBeWasmSafepointP(ins, ng))
        ? (() => {
          const xs = xaBeWasmSetAddList(xaBeWasmPostUses(ins, valtbl), after);
          return mapPut(acc, al_wrap((al_wrap((bi * 100000n)) + i)), mapKeys(xs));
        })()
        : acc
    );
    const uses = xaBeWasmFilterVals(xaBeWasmOpsVars(xaAirInstArgs(ins), null), valtbl, null);
    const before = xaBeWasmSetAddList(uses, after);
    return xaBeWasmAcrossBlk(insts, al_wrap((i - 1n)), before, valtbl, bi, ng, acc1);
  }
}

/** Compute the across map (key bi*100000+ii -> val names) over all blocks. */
export function xaBeWasmAcrossAll(blks: unknown, infos: unknown, livein: unknown, i: unknown, n: unknown, valtbl: unknown, ng: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const b = xaAirVBlkAt(blks, i);
    const inf = (infos.get(i) ?? null);
    const out = xaBeWasmLiveOut(nth(0n, inf), livein, new Map());
    const tm = xaAirBlkTerm(b);
    const tuses = (
      (tm === null)
        ? null
        : xaBeWasmFilterVals(xaBeWasmOpsVars(xaAirTermArgs(tm), null), valtbl, null)
    );
    const live = xaBeWasmSetAddList(tuses, out);
    const insts = xaAirBlkInsts(b);
    return xaBeWasmAcrossAll(blks, infos, livein, al_wrap((i + 1n)), n, valtbl, ng, xaBeWasmAcrossBlk(insts, al_wrap((xaAirVNinsts(insts) - 1n)), live, valtbl, i, ng, acc));
  }
}

/** Count how many non-cold safepoints each val name crosses across the `across` map. */
export function xaBeWasmAcrossCounts(keys: unknown, across: unknown, blks: unknown, m: unknown): unknown {
  if ((keys === null)) {
    return m;
  } else {
    const b = ((blks === null) ? null : xaAirVBlkAt(blks, al_div(head(keys), 100000n)));
    return xaBeWasmAcrossCounts(tail(keys), across, blks, (
      ((!(b === null)) && al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b), "cold")))
        ? m
        : xaBeWasmKconstCount((across.get(head(keys)) ?? null), m)
    ));
  }
}

/** Count how many distinct val names map to each shadow slot index in `slots`. */
export function xaBeWasmSlotMult(ks: unknown, slots: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    const sl = (slots.get(head(ks)) ?? null);
    const c = (() => {
      const v = (m.get(sl) ?? null);
      if ((v === null)) {
        return 0n;
      } else {
        return v;
      }
    })();
    return xaBeWasmSlotMult(tail(ks), slots, mapPut(m, sl, al_wrap((c + 1n))));
  }
}

/**
 * Choose val names kept directly in exclusive shadow slots (zero spills, zero reloads, zero local):
 * restricted to slots with multiplicity 1 and profitable whenever 3 * uses <= 7 * safepoints crossed.
 */
export function xaBeWasmSlotResLoop(names: unknown, slots: unknown, mult: unknown, acnt: unknown, uses: unknown, m: unknown): unknown {
  if ((names === null)) {
    return m;
  } else {
    const nm = head(names);
    const sl = (slots.get(nm) ?? null);
    const s = (() => {
      const v = (acnt.get(nm) ?? null);
      if ((v === null)) {
        return 0n;
      } else {
        return v;
      }
    })();
    const u = (() => {
      const v = (uses.get(nm) ?? null);
      if ((v === null)) {
        return 0n;
      } else {
        return v;
      }
    })();
    return xaBeWasmSlotResLoop(tail(names), slots, mult, acnt, uses, (
      (((mult.get(sl) ?? null) === 1n) && (s >= 1n) && (al_wrap((3n * u)) <= al_wrap((7n * s))))
        ? mapPut(m, nm, sl)
        : m
    ));
  }
}

/** Build the exclusive slot-resident map (val-name -> shadow slot index) for a function's `slots` and `across` sets. */
export function xaBeWasmSlotResMap(slots: unknown, across: unknown, uses: unknown, blks: unknown): unknown {
  const ks = mapKeys(slots);
  if ((ks === null)) {
    return new Map();
  } else {
    return xaBeWasmSlotResLoop(ks, slots, xaBeWasmSlotMult(ks, slots, new Map()), xaBeWasmAcrossCounts(mapKeys(across), across, blks, new Map()), uses, new Map());
  }
}

/** Assign compacted shadow slots starting at `k` via greedy interference-graph coloring over `across`, returning `(slot-map . K)`. */
export function xaBeWasmAssignSlots(keys: unknown, across: unknown, m: unknown, k: unknown): unknown {
  if ((keys === null)) {
    return cons(m, k);
  } else {
    const adj = xaBeWasmBuildAdj(keys, across, new Map());
    return xaBeWasmColorLoop(mapKeys(adj), adj, m, k, k);
  }
}

/** Tagged word of an h.const operand that is a single i64.const (nil or a fixnum), or nil. */
export function xaBeWasmKconstWord(op: unknown): unknown {
  const tag = xaAirVOpTag(op);
  const a1 = xaAirVOpArg1(op);
  if (al_eq(tag, sym("imm-nil"))) {
    return 7n;
  } else if ((al_eq(tag, sym("imm-i")) && numberp(a1) && (!f64p(a1)) && al_truthy(xaBeA64FixnumFits(a1)))) {
    return (a1 * 8n);
  } else {
    return null;
  }
}

/** Count every variable operand of instructions i..n-1 (and the block terminators) of blocks bi..nb-1. */
export function xaBeWasmKconstUses(blks: unknown, bi: unknown, nb: unknown, m: unknown): unknown {
  if ((bi >= nb)) {
    return m;
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const tm = xaAirBlkTerm(b);
    const m1 = xaBeWasmKconstCount(((tm === null) ? null : xaBeWasmOpsVars(xaAirTermArgs(tm), null)), m);
    return xaBeWasmKconstUses(blks, al_wrap((bi + 1n)), nb, xaBeWasmKconstUsesInsts(xaAirBlkInsts(b), 0n, xaAirVNinsts(xaAirBlkInsts(b)), m1));
  }
}

/** Count the variable operands of instructions i..n-1 onto m. */
export function xaBeWasmKconstUsesInsts(insts: unknown, i: unknown, n: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    return xaBeWasmKconstUsesInsts(insts, al_wrap((i + 1n)), n, xaBeWasmKconstCount(xaBeWasmOpsVars(xaAirInstArgs(xaAirVInstAt(insts, i)), null), m));
  }
}

/** Add one use for each name of the list. */
export function xaBeWasmKconstCount(names: unknown, m: unknown): unknown {
  if ((names === null)) {
    return m;
  } else {
    return xaBeWasmKconstCount(tail(names), mapPut(m, head(names), al_wrap((1n + (() => {
      const c = (m.get(head(names)) ?? null);
      if ((c === null)) {
        return 0n;
      } else {
        return c;
      }
    })()))));
  }
}

/**
 * True for an h.const operand lowered to the address of a static, pointer-free object (a non-empty string literal or a
 * boxed f64): static data lies below the collected heap, so such a value never moves and needs no GC root.
 */
export function xaBeWasmStaticConstP(op: unknown, dm: unknown): unknown {
  const tag = xaAirVOpTag(op);
  const a1 = xaAirVOpArg1(op);
  if (al_eq(tag, sym("imm-str"))) {
    return (stringp(a1) && al_bool((al_len(a1) > 0n)));
  } else if (al_eq(tag, sym("imm-f"))) {
    return true;
  } else if (al_eq(tag, sym("imm-data"))) {
    const e = ((dm === null) ? null : (dm.get(a1) ?? null));
    return (
      al_bool((!(e === null))) &&
      (al_equal(nth(0n, e), "string") && (stringp(nth(1n, e)) && al_bool((al_len(nth(1n, e)) > 0n))))
    );
  } else {
    return null;
  }
}

/**
 * Scan of the h.const destinations: (remat . nonptr), remat mapping each rematerialized name to its tagged word and
 * nonptr holding every h.const destination that is never a heap pointer (fixnums, nil, static pointer-free objects).
 */
export function xaBeWasmKconstMap(blks: unknown, nb: unknown, lvt: unknown, dm: unknown): unknown {
  if ((nb === 0n)) {
    return cons(new Map(), new Map());
  } else {
    return xaBeWasmKconstBlks(blks, 0n, nb, lvt, dm, xaBeWasmKconstUses(blks, 0n, nb, new Map()), cons(new Map(), new Map()));
  }
}

/** Scan blocks bi..nb-1 for xa-be-wasm-kconst-map. */
export function xaBeWasmKconstBlks(blks: unknown, bi: unknown, nb: unknown, lvt: unknown, dm: unknown, uses: unknown, m: unknown): unknown {
  if ((bi >= nb)) {
    return m;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, bi));
    return xaBeWasmKconstBlks(blks, al_wrap((bi + 1n)), nb, lvt, dm, uses, xaBeWasmKconstInsts(insts, 0n, xaAirVNinsts(insts), lvt, dm, uses, m));
  }
}

/** Scan instructions i..n-1 for xa-be-wasm-kconst-blks. */
export function xaBeWasmKconstInsts(insts: unknown, i: unknown, n: unknown, lvt: unknown, dm: unknown, uses: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const ds = xaAirInstDsts(ins);
    const onm = al_str(xaAirInstOp(ins));
    const hc = (al_equal(onm, "h.const") && (pairp(ds) && al_bool((tail(ds) === null))));
    const fw = (al_equal(onm, "l.fix.word") && (pairp(ds) && al_bool((tail(ds) === null))));
    const op = (al_truthy(hc) ? head(xaAirInstArgs(ins)) : null);
    const w = (al_truthy(hc) ? xaBeWasmKconstWord(op) : null);
    const nm = ((al_truthy(hc) || al_truthy(fw)) ? xaAirVDstName(head(ds)) : null);
    const k = (
      (nm === null)
        ? 0n
        : (() => {
          const c = (uses.get(nm) ?? null);
          if ((c === null)) {
            return 0n;
          } else {
            return c;
          }
        })()
    );
    const rm = (
      ((!(w === null)) &&
        al_eq((lvt.get(nm) ?? null), 126n) &&
        ((k <= 1n) || ((w >= -64n) && (w < 64n))))
        ? mapPut(head(m), nm, w)
        : head(m)
    );
    const np = (
      (al_truthy(fw) ||
        (al_truthy(hc) && ((!(w === null)) || al_truthy(xaBeWasmStaticConstP(op, dm)))))
        ? mapPut(tail(m), nm, true)
        : tail(m)
    );
    return xaBeWasmKconstInsts(insts, al_wrap((i + 1n)), n, lvt, dm, uses, cons(rm, np));
  }
}

/** Value table for the GC liveness analysis: non-pointer constants are retyped i64, so they get no shadow slot. */
export function xaBeWasmKconstValtbl(names: unknown, valtbl: unknown): unknown {
  if ((names === null)) {
    return valtbl;
  } else {
    return xaBeWasmKconstValtbl(tail(names), mapPut(((valtbl === null) ? new Map() : valtbl), head(names), [head(names), "i64", null]));
  }
}

/** True when an l.alloc with size operand op-n takes the inline bump path, which spills only on its slow branch. */
export function xaBeWasmAllocImmP(opN: unknown): unknown {
  return (
    al_eq(xaAirVOpTag(opN), sym("imm-i")) &&
    (al_bool((xaAirVOpArg1(opN) > 0n)) && al_bool((xaAirVOpArg1(opN) <= 536870912n)))
  );
}

/**
 * Sync set after instruction ins at across key k: spilling `xs` invalidates any different variable sharing a slot
 * with `xs` (including on inline `l.alloc` slow branches), adds `xs` on unconditional safepoints, scrubs on arena exit,
 * and kills redefined destinations.
 */
export function xaBeWasmSsyncStep(ins: unknown, k: unknown, s: unknown, across: unknown, slots: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const xs = (across.get(k) ?? null);
  const s0 = (
    ((xs === null) || (slots === null) || (al_len(s) === 0n))
      ? s
      : xaBeWasmSsyncKillClob(mapKeys(s), s, slots, xaBeWasmSsyncOwners(xs, slots, new Map()))
  );
  const s1 = (al_equal(op, "h.arena.exit") ? xaBeWasmSetAddList(xs, new Map()) : ((al_equal(op, "l.alloc") && al_truthy(xaBeWasmAllocImmP(head(xaAirInstArgs(ins))))) ? s0 : xaBeWasmSetAddList(xs, s0)));
  return xaBeWasmSetDelList(xaBeWasmDstNames(xaAirInstDsts(ins), null), s1);
}

/**
 * Walk instructions i..n-1 of block bi from sync set s, returning the exit set; when skip is a map, also record at
 * each safepoint key the across names whose slot already matches (returns (exit-set . skip) then).
 */
export function xaBeWasmSsyncInsts(insts: unknown, i: unknown, n: unknown, bi: unknown, s: unknown, across: unknown, slots: unknown, skip: unknown): unknown {
  if ((i >= n)) {
    return cons(s, skip);
  } else {
    const k = al_wrap((al_wrap((bi * 100000n)) + i));
    const xs = (across.get(k) ?? null);
    const skip1 = (
      ((skip === null) || (xs === null))
        ? skip
        : mapPut(skip, k, xaBeWasmSsyncInter(xs, s, new Map()))
    );
    return xaBeWasmSsyncInsts(insts, al_wrap((i + 1n)), n, bi, xaBeWasmSsyncStep(xaAirVInstAt(insts, i), k, s, across, slots), across, slots, skip1);
  }
}

/** Set of the names in list ks that set map b holds. */
export function xaBeWasmSsyncInter(ks: unknown, b: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else if (((b.get(head(ks)) ?? null) === null)) {
    return xaBeWasmSsyncInter(tail(ks), b, acc);
  } else {
    return xaBeWasmSsyncInter(tail(ks), b, mapPut(acc, head(ks), true));
  }
}

/** Meet of the computed exit sets (outs entries are (set)) of predecessors ps: (found-p . intersection). */
export function xaBeWasmSsyncMeet(ps: unknown, outs: unknown, found: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return cons(found, acc);
  } else if (((outs.get(head(ps)) ?? null) === null)) {
    return xaBeWasmSsyncMeet(tail(ps), outs, found, acc);
  } else if ((!al_truthy(found))) {
    return xaBeWasmSsyncMeet(tail(ps), outs, true, head((outs.get(head(ps)) ?? null)));
  } else {
    return xaBeWasmSsyncMeet(tail(ps), outs, true, xaBeWasmSsyncInter(mapKeys(acc), head((outs.get(head(ps)) ?? null)), new Map()));
  }
}

/**
 * Entry sync set of block bi, or nil while every predecessor is still unknown (optimistic top). The function
 * entry block and blocks without predecessors start empty; block parameters are rewritten by edge copies.
 */
export function xaBeWasmSsyncIn(bi: unknown, preds: unknown, outs: unknown, bparams: unknown): unknown {
  const ps = xaBeWasmMgList(preds, bi);
  if (((bi === 0n) || (ps === null))) {
    return new Map();
  } else {
    const r = xaBeWasmSsyncMeet(ps, outs, null, null);
    if (al_truthy(head(r))) {
      return xaBeWasmSetDelList((bparams.get(bi) ?? null), tail(r));
    } else {
      return null;
    }
  }
}

/** Predecessor lists (block index -> list) from the per-block successor indices in infos. */
export function xaBeWasmSsyncPreds(infos: unknown, i: unknown, n: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    return xaBeWasmSsyncPreds(infos, al_wrap((i + 1n)), n, xaBeWasmGcAddCallers(nth(0n, (infos.get(i) ?? null)), i, m));
  }
}

/**
 * One forward sweep over blocks i..n-1 recomputing exit sets (outs entries are (set)); returns (changed-p . outs).
 * Sets only shrink once known, so an unchanged size means an unchanged set.
 */
export function xaBeWasmSsyncSweep(blks: unknown, i: unknown, n: unknown, preds: unknown, bparams: unknown, across: unknown, slots: unknown, outs: unknown, changed: unknown): unknown {
  if ((i >= n)) {
    return cons(changed, outs);
  } else {
    const s = xaBeWasmSsyncIn(i, preds, outs, bparams);
    if ((s === null)) {
      return xaBeWasmSsyncSweep(blks, al_wrap((i + 1n)), n, preds, bparams, across, slots, outs, changed);
    } else {
      const insts = xaAirBlkInsts(xaAirVBlkAt(blks, i));
      const out = head(xaBeWasmSsyncInsts(insts, 0n, xaAirVNinsts(insts), i, s, across, slots, null));
      const old = (outs.get(i) ?? null);
      const same = (al_bool((!(old === null))) && al_bool((al_len(head(old)) === al_len(out))));
      return xaBeWasmSsyncSweep(blks, al_wrap((i + 1n)), n, preds, bparams, across, slots, (al_truthy(same) ? outs : mapPut(outs, i, [out])), (al_truthy(changed) ? changed : al_bool((!al_truthy(same)))));
    }
  }
}

/** Iterate sweeps to the greatest fixed point. */
export function xaBeWasmSsyncFix(blks: unknown, n: unknown, preds: unknown, bparams: unknown, across: unknown, slots: unknown, outs: unknown): unknown {
  const r = xaBeWasmSsyncSweep(blks, 0n, n, preds, bparams, across, slots, outs, null);
  if (al_truthy(head(r))) {
    return xaBeWasmSsyncFix(blks, n, preds, bparams, across, slots, tail(r));
  } else {
    return tail(r);
  }
}

/** Record the skip sets of blocks i..n-1 from the fixed point (a block whose entry stays unknown is unreachable). */
export function xaBeWasmSsyncRecord(blks: unknown, i: unknown, n: unknown, preds: unknown, bparams: unknown, across: unknown, slots: unknown, outs: unknown, skip: unknown): unknown {
  if ((i >= n)) {
    return skip;
  } else {
    const s = xaBeWasmSsyncIn(i, preds, outs, bparams);
    return xaBeWasmSsyncRecord(blks, al_wrap((i + 1n)), n, preds, bparams, across, slots, outs, (
      (s === null)
        ? skip
        : (() => {
          const insts = xaAirBlkInsts(xaAirVBlkAt(blks, i));
          return tail(xaBeWasmSsyncInsts(insts, 0n, xaAirVNinsts(insts), i, s, across, slots, skip));
        })()
    ));
  }
}

/** Map across key -> set of the names whose slot already matches their local at that safepoint (no spill needed). */
export function xaBeWasmSsyncSkip(blks: unknown, infos: unknown, n: unknown, across: unknown, bparams: unknown, slots: unknown): unknown {
  if ((al_len(across) === 0n)) {
    return new Map();
  } else {
    const preds = xaBeWasmSsyncPreds(infos, 0n, n, new Map());
    const outs = xaBeWasmSsyncFix(blks, n, preds, bparams, across, slots, new Map());
    return xaBeWasmSsyncRecord(blks, 0n, n, preds, bparams, across, slots, outs, new Map());
  }
}

/** Arithmetic, memory, and non-allocating string-print helpers the lowering calls. */
export function xaBeWasmRtHelperRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_wasm_bswap64",
      [[sym("x"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("a"),
            sym("i64"),
            [
              sym("or"),
              [sym("and"), [sym("shr"), sym("x"), 8n], 71777214294589695n],
              [sym("shl"), [sym("and"), sym("x"), 71777214294589695n], 8n]
            ]
          ],
          [
            sym("b"),
            sym("i64"),
            [
              sym("or"),
              [sym("and"), [sym("shr"), sym("a"), 16n], 281470681808895n],
              [sym("shl"), [sym("and"), sym("a"), 281470681808895n], 16n]
            ]
          ]
        ],
        [sym("ret"), [sym("or"), [sym("shr"), sym("b"), 32n], [sym("shl"), sym("b"), 32n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_wasm_umulh",
      [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("alo"), sym("i64"), [sym("and"), sym("a"), 4294967295n]],
          [sym("ahi"), sym("i64"), [sym("shr"), sym("a"), 32n]],
          [sym("blo"), sym("i64"), [sym("and"), sym("b"), 4294967295n]],
          [sym("bhi"), sym("i64"), [sym("shr"), sym("b"), 32n]],
          [sym("p0"), sym("i64"), [sym("*"), sym("alo"), sym("blo")]],
          [sym("p1"), sym("i64"), [sym("*"), sym("alo"), sym("bhi")]],
          [sym("p2"), sym("i64"), [sym("*"), sym("ahi"), sym("blo")]],
          [sym("p3"), sym("i64"), [sym("*"), sym("ahi"), sym("bhi")]],
          [
            sym("mid"),
            sym("i64"),
            [
              sym("+"),
              [sym("+"), [sym("shr"), sym("p0"), 32n], [sym("and"), sym("p1"), 4294967295n]],
              [sym("and"), sym("p2"), 4294967295n]
            ]
          ]
        ],
        [
          sym("ret"),
          [
            sym("+"),
            [sym("+"), [sym("+"), sym("p3"), [sym("shr"), sym("p1"), 32n]], [sym("shr"), sym("p2"), 32n]],
            [sym("shr"), sym("mid"), 32n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_wasm_mulh",
      [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("h"), sym("i64"), [sym("call"), "rt_wasm_umulh", sym("a"), sym("b")]]],
        [sym("if"), [sym("<"), sym("a"), 0n], [sym("set!"), sym("h"), [sym("-"), sym("h"), sym("b")]]],
        [sym("if"), [sym("<"), sym("b"), 0n], [sym("set!"), sym("h"), [sym("-"), sym("h"), sym("a")]]],
        [sym("ret"), sym("h")]
      ]
    ],
    [
      sym("routine"),
      "rt_wasm_alloc_fill",
      [
        [sym("p"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("v"), sym("i64")],
        [sym("wbs"), sym("i64")],
        [sym("valp"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("sz"),
            sym("i64"),
            [sym("if"), [sym("<="), sym("n"), 0n], 8n, [sym("and"), [sym("+"), sym("n"), 7n], -8n]]
          ],
          [sym("i"), sym("i64"), 8n],
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]
        ],
        [
          sym("while"),
          [sym("u<"), sym("i"), sym("sz")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("i")]], 0n, sym("v")],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("valp"), 0n],
            [sym("!="), [sym("and"), sym("v"), 7n], 0n],
            [sym("!="), sym("v"), 7n]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [
                sym("u>="),
                [sym("-"), sym("p"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 16n]], 0n]],
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 32n]], 0n]
              ],
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65496n]], 0n], 0n]
            ],
            [
              sym("progn"),
              [sym("set!"), sym("i"), sym("wbs")],
              [
                sym("while"),
                [sym("u<"), sym("i"), sym("sz")],
                [sym("call-void"), "rt_rem_slot", [sym("+"), sym("p"), sym("i")], sym("v")],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
              ]
            ]
          ]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_wasm_write_all",
      [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("off"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("off"), sym("n")],
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_wasm_host_write",
                  sym("fd"),
                  [sym("+"), sym("buf"), sym("off")],
                  [sym("-"), sym("n"), sym("off")]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("rc"), -4n],
              [sym("continue")],
              [
                sym("if"),
                [sym("<="), sym("rc"), 0n],
                [sym("break")],
                [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
              ]
            ]
          ]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_wasm_print_str_sp",
      [[sym("fd"), sym("i64")], [sym("s"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]]],
        [
          sym("call-void"),
          "rt_wasm_write_all",
          sym("fd"),
          [sym("+"), sym("obj"), 16n],
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n]
        ],
        [sym("call-void"), "rt_wasm_write_all", sym("fd"), [sym("sym-addr"), "rt_wasm_sp_nl"], 1n],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_wasm_print_str_fd",
      [[sym("fd"), sym("i64")], [sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]]],
        [
          sym("call-void"),
          "rt_wasm_write_all",
          sym("fd"),
          [sym("+"), sym("obj"), 16n],
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n]
        ],
        [
          sym("call-void"),
          "rt_wasm_write_all",
          sym("fd"),
          [sym("+"), [sym("sym-addr"), "rt_wasm_sp_nl"], 1n],
          1n
        ],
        [sym("ret"), sym("s")]
      ]
    ],
    [
      sym("routine"),
      "rt_wasm_print_nl_fd",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("call-void"),
        "rt_wasm_write_all",
        sym("fd"),
        [sym("+"), [sym("sym-addr"), "rt_wasm_sp_nl"], 1n],
        1n
      ],
      [sym("ret"), [null]]
    ]
  ];
}

/** Index of a callable by name (error when missing). */
export function xaBeWasmFidx(nm: unknown, mc: unknown): unknown {
  const info = xaBeWasmFnInfo(nm, mc);
  if ((info === null)) {
    throw new Error(("xa-be-wasm: missing function " + nm));
  } else {
    return nth(0n, info);
  }
}

/** Hot-offset 64-bit load helper specs (single i64 base arg -> i64) for common Alien object/struct offsets. */
export function xaBeWasmLd64Specs(): unknown {
  return [
    ["__wasm_ld64", ["i64"], ["i64"], [126n], [126n]],
    ["__wasm_ld64_o", ["i64", "i64"], ["i64"], [126n, 126n], [126n]],
    ["__wasm_ld64_m5", ["i64"], ["i64"], [126n], [126n]],
    ["__wasm_ld64_3", ["i64"], ["i64"], [126n], [126n]],
    ["__wasm_ld64_6", ["i64"], ["i64"], [126n], [126n]],
    ["__wasm_ld64_7", ["i64"], ["i64"], [126n], [126n]],
    ["__wasm_ld64_8", ["i64"], ["i64"], [126n], [126n]],
    ["__wasm_ld64_11", ["i64"], ["i64"], [126n], [126n]],
    ["__wasm_ld64_14", ["i64"], ["i64"], [126n], [126n]],
    ["__wasm_ld64_15", ["i64"], ["i64"], [126n], [126n]],
    ["__wasm_ld64_16", ["i64"], ["i64"], [126n], [126n]],
    ["__wasm_ld64_19", ["i64"], ["i64"], [126n], [126n]],
    ["__wasm_ld64_24", ["i64"], ["i64"], [126n], [126n]],
    ["__wasm_ld64_27", ["i64"], ["i64"], [126n], [126n]],
    ["__wasm_ld8", ["i64"], ["i64"], [126n], [126n]],
    ["__wasm_ld8_o", ["i64", "i64"], ["i64"], [126n, 126n], [126n]],
    ["__wasm_st8", ["i64", "i64"], null, [126n, 126n], null],
    ["__wasm_st8_o", ["i64", "i64", "i64"], null, [126n, 126n, 126n], null]
  ];
}

/** Outlined bounds-checked store, address-check, shadow-frame, and bump-alloc helper specs (placed at low indices < 128). */
export function xaBeWasmCompactSpecs(): unknown {
  return xaAppendFast(
    xaBeWasmLd64Specs(),
    xaAppendFast(
      xaBeWasmDietStubSpecs(),
      [
        ["__wasm_st64", ["i64", "i64"], null, [126n, 126n], null],
        ["__wasm_st64_o", ["i64", "i64", "i64"], null, [126n, 126n, 126n], null],
        ["__wasm_st64_8", ["i64", "i64"], null, [126n, 126n], null],
        ["__wasm_st64_16", ["i64", "i64"], null, [126n, 126n], null],
        ["__wasm_st64_24", ["i64", "i64"], null, [126n, 126n], null],
        ["__wasm_st64_32", ["i64", "i64"], null, [126n, 126n], null],
        ["__wasm_chk1", ["i64"], ["i32"], [126n], [127n]],
        ["__wasm_chk2", ["i64"], ["i32"], [126n], [127n]],
        ["__wasm_chk4", ["i64"], ["i32"], [126n], [127n]],
        ["__wasm_chk8", ["i64"], ["i32"], [126n], [127n]],
        ["__wasm_chk16", ["i64"], ["i32"], [126n], [127n]],
        ["__wasm_chk16_off", ["i64", "i64"], ["i32"], [126n, 126n], [127n]],
        ["__wasm_pro", ["i32", "i32"], ["i32"], [127n, 127n], [127n]],
        ["__wasm_pro_ng", ["i32", "i32"], ["i32"], [127n, 127n], [127n]],
        ["__wasm_pro_v", ["i32", "i32"], null, [127n, 127n], null],
        ["__wasm_pro_v_ng", ["i32", "i32"], null, [127n, 127n], null],
        ["__wasm_pro0", null, null, null, null],
        ["__wasm_pro0_ng", null, null, null, null],
        ["__wasm_epi", null, null, null, null],
        ["__wasm_epi1", null, null, null, null],
        ["__wasm_try_alloc", ["i64"], ["i64"], [126n], [126n]],
        ["__wasm_alloc_hdr", ["i64", "i64"], ["i64"], [126n, 126n], [126n]]
      ]
    )
  );
}

/** Hand-written wasm stub specs: (name air-param-types air-rets wasm-params wasm-results). */
export function xaBeWasmStubSpecs(): unknown {
  return xaAppendFast(
    xaBeWasmCompactSpecs(),
    [
      ["rt_gc_entry", null, null, null, null],
      ["rt_call_clo", ["val", "i64", "ptr"], ["val"], [126n, 126n, 126n], [126n]],
      ["rt_call_clo_vec", ["val", "val"], ["val"], [126n, 126n], [126n]],
      ["rt_sha256_blocks_shani", ["i64", "i64", "i64"], null, [126n, 126n, 126n], null],
      ["rt_crc32c_hw", ["i64", "i64", "i64"], ["i64"], [126n, 126n, 126n], [126n]],
      ["rt_wasm_memory_size", null, ["i64"], null, [126n]],
      ["rt_wasm_memory_grow", ["i64"], ["i64"], [126n], [126n]],
      ["rt_wasm_host_write", ["i64", "i64", "i64"], ["i64"], [126n, 126n, 126n], [126n]],
      ["rt_wasm_host_read", ["i64", "i64", "i64"], ["i64"], [126n, 126n, 126n], [126n]],
      ["rt_wasm_host_exit", ["i64"], null, [126n], null],
      ["rt_wasm_clock_ns", ["i64"], ["i64"], [126n], [126n]],
      ["rt_wasm_wall_ns", null, ["i64"], null, [126n]],
      ["rt_sb_longjmp", ["i64"], null, [126n], null],
      [
        "rt_jit_invoke_tramp",
        ["i64", "i64", "i64", "i64", "i64", "i64", "i64"],
        ["val"],
        [126n, 126n, 126n, 126n, 126n, 126n, 126n],
        [126n]
      ],
      ["rt_clone_thread", ["i64", "i64", "i64", "i64"], ["i64"], [126n, 126n, 126n, 126n], [126n]],
      ["rt_lib_run_init_on_tc", ["i64"], ["i64"], [126n], [126n]],
      ["rt_wasm_oob_trap", null, null, null, null],
      ["rt_wasm_stack_trap", null, null, null, null],
      ["rt_wasm_reset_state", null, null, null, null],
      [
        "rt_wasm_restore_state",
        ["i64", "i64", "i64", "i64", "i64", "i64"],
        null,
        [126n, 126n, 126n, 126n, 126n, 126n],
        null
      ],
      ["rt_wasm_host_return", null, null, null, null],
      ["rt_wasm_sync_memlim", null, null, null, null],
      ["rt_wasm_leaf_cold", ["i32"], null, [127n], null]
    ]
  );
}

/** Append bytes [lsrc, lsrc+ln) into a capped linear-memory buffer whose i32 length lives at len-addr, optionally NUL-terminating. */
export function xaBeWasmBufAppend(buf: unknown, cap: unknown, lenAddr: unknown, lsrc: unknown, ln: unknown, lt: unknown, nulTermP: unknown, acc: unknown): unknown {
  const base = xaBeWasmAsm(acc, i32(cap), i32(lenAddr), mem(40n, 2n, 0n), op(107n), lget(ln), op(167n), ltee(lt), i32(cap), i32(lenAddr), mem(40n, 2n, 0n), op(107n), lget(lt), op(73n), select(), lset(lt), i32(buf), i32(lenAddr), mem(40n, 2n, 0n), op(106n), lget(lsrc), op(167n), lget(lt), mcopy(), i32(lenAddr), i32(lenAddr), mem(40n, 2n, 0n), lget(lt), op(106n));
  if (al_truthy(nulTermP)) {
    return xaBeWasmAsm(base, ltee(lt), mem(54n, 2n, 0n), i32(buf), lget(lt), op(106n), i32(0n), mem(58n, 0n, 0n));
  } else {
    return xaObjWasmMem(54n, 2n, 0n, base);
  }
}

/**
 * Append bytes copying [src, src+n) (i64 locals) to the last-error buffer (capped at 4095, NUL-terminated)
 * and mark `g_inited = 3` and `g_leaf_err = 3` so pure-leaf fast paths detect dirty `lasterr` without a linear-memory load.
 */
export function xaBeWasmLasterrAppend(lsrc: unknown, ln: unknown, lt: unknown, mc: unknown, acc: unknown): unknown {
  return xaBeWasmLasterrAppendVec(lsrc, ln, lt, mc, acc);
}

/** Load the table index only after checking the untagged closure address. */
export function xaBeWasmLoadCloIndex(clo: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(acc, lget(clo), i64(-8n), op(131n), xaBeWasmChkAddr(16n, fx_2, mc), mem(41n, 3n, 8n), op(167n));
}

/** Dispatch apply's vector through a counted, non-moving copy of its argument values. */
export function xaBeWasmCallVectorBody(mc: unknown): unknown {
  const fx_2 = xaBeWasmGenFx(2n, 1030n);
  const vec_2 = (fx_2.get("ti") ?? null);
  const argc = (fx_2.get("ti2") ?? null);
  return [
    xaBeWasmGenLocals(),
    xaBeWasmAsm(null, lget(0n), i64(7n), op(131n), i64(4n), op(82n), trapIf("rt_err_notfn", mc), lget(1n), i64(7n), op(131n), i64(5n), op(82n), trapIf("rt_err_not_vec", mc), lget(1n), i64(5n), op(125n), xaBeWasmChkAddr(16n, fx_2, mc), ltee(vec_2), mem(41n, 3n, 0n), i64(248n), op(131n), i64(104n), op(82n), trapIf("rt_err_not_vec", mc), lget(vec_2), mem(41n, 3n, 8n), ltee((fx_2.get("tb") ?? null)), i64(1030n), op(86n), trapIf("rt_prim_oob", mc), lget((fx_2.get("tb") ?? null)), op(167n), lset(argc), lget(vec_2), op(173n), i64(4080n), op(125n), lget((fx_2.get("tb") ?? null)), i64(3n), op(134n), op(124n), gget(xaBeWasmGMemlim()), op(86n), xaBeWasmOobBr(), xaBeWasmPro(fx_2, mc), lget((fx_2.get("tsb") ?? null)), lget(vec_2), i32(16n), op(106n), lget(argc), i32(3n), op(116n), mcopy(), lget(0n), lget((fx_2.get("tsb") ?? null)), lget(argc), xaBeWasmLoadCloIndex(0n, fx_2, mc), icall(xaBeWasmCloType()), xaBeWasmEpi(fx_2, mc))
  ];
}

/** Emit a WASI preview1 fd_write/fd_read call using one ciovec at scratch+16 and nwritten/nread at scratch+32. */
export function xaBeWasmWasiFdIo(scr: unknown, wasiFn: unknown, mc: unknown, pre: unknown): unknown {
  return [
    [127n],
    xaBeWasmAsm(pre, i32((scr + 16n)), lget(1n), op(167n), mem(54n, 2n, 0n), i32((scr + 20n)), lget(2n), op(167n), mem(54n, 2n, 0n), lget(0n), op(167n), i32((scr + 16n)), i32(1n), i32((scr + 32n)), callFn(wasiFn, mc), ltee(3n), if_(126n), i64(0n), lget(3n), op(173n), op(125n), else_(), i32((scr + 32n)), mem(53n, 2n, 0n), end())
  ];
}

/**
 * Refresh the checked-access memory limit global and its per-width limits from the current page count (top of
 * stack: i64 pages).
 */
export function xaBeWasmSyncMemlim(acc: unknown): unknown {
  return xaBeWasmSyncLims([1n, 2n, 4n, 8n, 16n], xaBeWasmAsm(acc, i64(16n), op(134n), i64(4096n), op(125n), gset(xaBeWasmGMemlim())));
}

/** Set each per-width limit global of widths nbs to $memlim4k - nb. */
export function xaBeWasmSyncLims(nbs: unknown, acc: unknown): unknown {
  if ((nbs === null)) {
    return acc;
  } else {
    return xaBeWasmSyncLims(tail(nbs), xaBeWasmAsm(acc, gget(xaBeWasmGMemlim()), i64(head(nbs)), op(125n), gset(xaBeWasmGLim(head(nbs)))));
  }
}

/** Build the wasm body (reversed) of a handwritten runtime intrinsic; returns (locals body-rev). */
export function xaBeWasmStubBody(nm: unknown, mc: unknown): unknown {
  const wasi = (mc.get("wasi") ?? null);
  const scr = xaBeWasmScratch(mc);
  return xaBeWasmStrCase(nm, "rt_gc_entry"([null, xaObjWasmCall(xaBeWasmFidx("rt_gc_run", mc), null)]), "rt_call_clo"(
    [
      [126n],
      xaBeWasmAsm(null, lget(0n), i64(7n), op(131n), i64(4n), op(82n), trapIf("rt_err_notfn", mc), lget(0n), lget(2n), op(167n), lget(1n), op(167n), xaBeWasmLoadCloIndex(0n, mapPut(new Map(), "ta", 3n), mc), ricall(xaBeWasmCloType(), mc))
    ]
  ), "rt_call_clo_vec"(xaBeWasmCallVectorBody(mc)), ("rt_sha256_blocks_shani"("rt_sb_longjmp", "rt_jit_invoke_tramp", "rt_lib_run_init_on_tc"))([null, xaObjWasmUnreachable(null)]), "rt_crc32c_hw"([null, xaObjWasmI64Const(0n, null)]), "rt_clone_thread"([null, xaObjWasmI64Const(-38n, null)]), "rt_wasm_memory_size"([[126n], xaBeWasmAsm(null, msize(), op(173n), ltee(0n), xaBeWasmSyncMemlim(), lget(0n))]), "rt_wasm_memory_grow"(
    [
      [127n],
      xaBeWasmAsm(null, lget(0n), i64(65536n), op(86n), if_(64n), i64(-1n), ret(), end(), lget(0n), op(167n), mgrow(), ltee(1n), i32(-1n), op(71n), if_(64n), msize(), op(173n), xaBeWasmSyncMemlim(), end(), lget(1n), op(172n))
    ]
  ), "rt_wasm_host_write"(
    (() => {
      const pre = xaBeWasmAsm(null, lget(0n), i64(2n), op(81n), if_(64n), xaBeWasmLasterrAppend(1n, 2n, 3n, mc), end());
      if (al_truthy(wasi)) {
        return xaBeWasmWasiFdIo(scr, "wasi_fd_write", mc, pre);
      } else {
        return [
          [127n],
          xaBeWasmAsm(pre, lget(0n), i64(1n), op(81n), lget(0n), i64(2n), op(81n), op(114n), op(69n), if_(64n), i64(-9n), ret(), end(), xaBeWasmBufAppend(xaBeWasmOutbuf(mc), xaBeWasmOutbufCap(mc), scr, 1n, 2n, 3n, null), lget(2n))
        ];
      }
    })()
  ), "rt_wasm_host_read"(
    (
      al_truthy(wasi)
        ? xaBeWasmWasiFdIo(scr, "wasi_fd_read", mc, null)
        : [null, xaObjWasmI64Const(0n, null)]
    )
  ), "rt_wasm_host_exit"(
    (
      (al_truthy(wasi) && (!(al_truthy((mc.get("lib-p") ?? null)))))
        ? [null, xaBeWasmAsm(null, lget(0n), op(167n), callFn("wasi_proc_exit", mc), unreach())]
        : [null, xaBeWasmAsm(null, i32((scr + 8n)), lget(0n), mem(55n, 3n, 0n), xaBeWasmExitThrow(mc))]
    )
  ), "rt_wasm_clock_ns"(
    (
      al_truthy(wasi)
        ? [
          null,
          xaBeWasmAsm(null, lget(0n), i64(3n), op(86n), if_(127n), i32(1n), else_(), lget(0n), op(167n), end(), i64(1n), i32((scr + 48n)), callFn("wasi_clock_time_get", mc), if_(126n), i64(-5n), else_(), i32((scr + 48n)), mem(41n, 3n, 0n), end())
        ]
        : [
          null,
          xaBeWasmAsm(null, i32((scr + 48n)), i32((scr + 48n)), mem(41n, 3n, 0n), i64(1000n), op(124n), mem(55n, 3n, 0n), i32((scr + 48n)), mem(41n, 3n, 0n))
        ]
    )
  ), "rt_wasm_wall_ns"(
    [
      null,
      (
        al_truthy(wasi)
          ? xaBeWasmAsm(null, i32(0n), i64(1n), i32((scr + 48n)), callFn("wasi_clock_time_get", mc), if_(126n), i64(-5n), else_(), i32((scr + 48n)), mem(41n, 3n, 0n), end())
          : xaObjWasmI64Const(-5n, null)
      )
    ]
  ), "rt_wasm_oob_trap"([null, xaBeWasmFatalStubBody("rt_wasm_msg_oob", al_len(xaBeWasmMsgOob()), mc)]), "rt_wasm_stack_trap"([null, xaBeWasmFatalStubBody("rt_wasm_msg_stk", al_len(xaBeWasmMsgStk()), mc)]), "rt_wasm_reset_state"([[127n, 127n], xaBeWasmResetStateBody(mc)]), "rt_wasm_restore_state"([[127n], xaBeWasmRestoreStateBody(mc)]), "rt_wasm_host_return"([[127n, 127n], xaBeWasmHostReturnBody(mc)]), "rt_wasm_sync_memlim"(
    [
      [126n],
      xaBeWasmAsm(null, msize(), op(173n), i64(16n), op(134n), i64(4096n), op(125n), ltee(0n), gget(xaBeWasmGMemlim()), op(82n), if_(64n), lget(0n), gset(xaBeWasmGMemlim()), xaBeWasmSyncLims([1n, 2n, 4n, 8n, 16n]), end())
    ]
  ), "rt_wasm_leaf_cold"([null, xaBeWasmLeafColdBody(mc)]), else_(xaBeWasmCompactStubBody(nm, mc)));
}

/** Body of an outlined bounds-checked address check `(addr: i64) -> i32` for width nb (1/2/4/8/16). */
export function xaBeWasmChkBody(nb: unknown, mc: unknown): unknown {
  return [
    null,
    xaBeWasmAsm(null, lget(0n), i64(4096n), op(125n), gget(xaBeWasmGLim(nb)), op(86n), trapIf("rt_wasm_oob_trap", mc), lget(0n), op(167n))
  ];
}

/** Body of an outlined bounds-checked 64-bit load at constant offset `off` `(base: i64) -> i64`. */
export function xaBeWasmLd64KBody(off: unknown, mc: unknown): unknown {
  return [
    [126n],
    xaBeWasmAsm(null, lget(0n), i64((off - 4096n)), op(124n), ltee(1n), gget(xaBeWasmGLim(8n)), op(86n), trapIf("rt_wasm_oob_trap", mc), lget(1n), op(167n), mem(41n, 3n, 4096n))
  ];
}

/** Body of an outlined bounds-checked 64-bit store at constant offset `off` `(base: i64, val: i64) -> ()`. */
export function xaBeWasmSt64KBody(off: unknown, mc: unknown): unknown {
  return [
    [126n],
    xaBeWasmAsm(null, lget(0n), i64((off - 4096n)), op(124n), ltee(2n), gget(xaBeWasmGLim(8n)), op(86n), trapIf("rt_wasm_oob_trap", mc), lget(2n), op(167n), lget(1n), mem(55n, 3n, 4096n))
  ];
}

/** Body of an outlined shadow-stack frame prologue `(rb: i32, n: i32) -> i32` (or void when `void-p`) computing `tot = rb + 8*(n+2)`. */
export function xaBeWasmProBody(ng: unknown, voidP: unknown, mc: unknown): unknown {
  const lim = (al_truthy(ng) ? xaBeWasmShadowLoMc(mc) : xaBeWasmShadowSoftMc(mc));
  const err = (
    (al_truthy(ng) || (xaBeWasmFnInfo("rt_sb_stack_err", mc) === null))
      ? "rt_wasm_stack_trap"
      : "rt_sb_stack_err"
  );
  const core = xaBeWasmAsm(null, gget(xaBeWasmGSsp()), lget(1n), i32(3n), op(116n), ltee(4n), lget(0n), op(106n), i32(16n), op(106n), op(173n), op(125n), ltee(2n), i64(lim), op(83n), trapIf(err, mc), lget(2n), op(167n), lget(0n), op(106n), ltee(3n), lget(4n), op(106n), ltee(5n), gget(xaBeWasmGFp()), mem(55n, 3n, 8n), lget(5n), lget(1n), op(173n), mem(55n, 3n, 0n), xaBeWasmProZeroSlots(3n, 1n, 4n), lget(5n), i32(8n), op(106n), op(173n), gset(xaBeWasmGFp()), lget(2n), gset(xaBeWasmGSsp()), xaBeWasmSetTsbOpt(3n, mc));
  return [[126n, 127n, 127n, 127n], (al_truthy(voidP) ? core : xaObjWasmLocalGet(3n, core))];
}

/** Body of an outlined 16-byte shadow-stack frame prologue `() -> ()` (strictly for framed N=0, R=0, tot=16 fns). */
export function xaBeWasmPro0Body(ng: unknown, mc: unknown): unknown {
  const lim = (al_truthy(ng) ? xaBeWasmShadowLoMc(mc) : xaBeWasmShadowSoftMc(mc));
  const err = (
    (al_truthy(ng) || (xaBeWasmFnInfo("rt_sb_stack_err", mc) === null))
      ? "rt_wasm_stack_trap"
      : "rt_sb_stack_err"
  );
  return [
    [126n, 127n],
    xaBeWasmAsm(null, gget(xaBeWasmGSsp()), i64(16n), op(125n), ltee(0n), i64(lim), op(83n), trapIf(err, mc), lget(0n), op(167n), ltee(1n), gget(xaBeWasmGFp()), mem(55n, 3n, 8n), lget(1n), i64(0n), mem(55n, 3n, 0n), lget(1n), i32(8n), op(106n), op(173n), gset(xaBeWasmGFp()), lget(0n), gset(xaBeWasmGSsp()))
  ];
}

/** Bodies of outlined memory, shadow-frame, and bump-allocator helper stubs. */
export function xaBeWasmCompactStubBody(nm: unknown, mc: unknown): unknown {
  return xaBeWasmStrCase(nm, "__wasm_ld64"(xaBeWasmLd64KBody(0n, mc)), "__wasm_ld64_o"(xaBeWasmLdOBody(8n, 41n, 3n, mc)), "__wasm_ld64_m5"(xaBeWasmLd64KBody(-5n, mc)), "__wasm_ld64_3"(xaBeWasmLd64KBody(3n, mc)), "__wasm_ld64_6"(xaBeWasmLd64KBody(6n, mc)), "__wasm_ld64_7"(xaBeWasmLd64KBody(7n, mc)), "__wasm_ld64_8"(xaBeWasmLd64KBody(8n, mc)), "__wasm_ld64_11"(xaBeWasmLd64KBody(11n, mc)), "__wasm_ld64_14"(xaBeWasmLd64KBody(14n, mc)), "__wasm_ld64_15"(xaBeWasmLd64KBody(15n, mc)), "__wasm_ld64_16"(xaBeWasmLd64KBody(16n, mc)), "__wasm_ld64_19"(xaBeWasmLd64KBody(19n, mc)), "__wasm_ld64_24"(xaBeWasmLd64KBody(24n, mc)), "__wasm_ld64_27"(xaBeWasmLd64KBody(27n, mc)), "__wasm_ld8"(xaBeWasmLdKBody(0n, 1n, 48n, 0n, mc)), "__wasm_ld8_o"(xaBeWasmLdOBody(1n, 48n, 0n, mc)), "__wasm_st8"(xaBeWasmStKBody(0n, 1n, 60n, 0n, mc)), "__wasm_st8_o"(xaBeWasmStOBody(1n, 60n, 0n, mc)), "__wasm_st64"(xaBeWasmSt64KBody(0n, mc)), "__wasm_st64_o"(xaBeWasmStOBody(8n, 55n, 3n, mc)), "__wasm_st64_8"(xaBeWasmSt64KBody(8n, mc)), "__wasm_st64_16"(xaBeWasmSt64KBody(16n, mc)), "__wasm_st64_24"(xaBeWasmSt64KBody(24n, mc)), "__wasm_st64_32"(xaBeWasmSt64KBody(32n, mc)), "__wasm_chk1"(xaBeWasmChkBody(1n, mc)), "__wasm_chk2"(xaBeWasmChkBody(2n, mc)), "__wasm_chk4"(xaBeWasmChkBody(4n, mc)), "__wasm_chk8"(xaBeWasmChkBody(8n, mc)), "__wasm_chk16"(xaBeWasmChkBody(16n, mc)), "__wasm_chk16_off"(
    [
      null,
      xaBeWasmAsm(null, lget(0n), lget(1n), op(125n), gget(xaBeWasmGLim(16n)), op(86n), trapIf("rt_wasm_oob_trap", mc), lget(0n), op(167n))
    ]
  ), "__wasm_pro"(xaBeWasmProBody(null, null, mc)), "__wasm_pro_ng"(xaBeWasmProBody(true, null, mc)), "__wasm_pro_v"(xaBeWasmProBody(null, true, mc)), "__wasm_pro_v_ng"(xaBeWasmProBody(true, true, mc)), "__wasm_pro0"(xaBeWasmPro0Body(null, mc)), "__wasm_pro0_ng"(xaBeWasmPro0Body(true, mc)), "__wasm_epi"(
    [
      [126n, 127n],
      xaBeWasmAsm(null, gget(xaBeWasmGFp()), ltee(0n), op(167n), mem(41n, 3n, 0n), gset(xaBeWasmGFp()), lget(0n), i64(8n), op(124n), gset(xaBeWasmGSsp()), xaBeWasmSyncTsbOpt(1n, mc))
    ]
  ), "__wasm_epi1"(
    [
      [126n, 127n],
      xaBeWasmAsm(null, i32(1n), gset(xaBeWasmGMvn()), gget(xaBeWasmGFp()), ltee(0n), op(167n), mem(41n, 3n, 0n), gset(xaBeWasmGFp()), lget(0n), i64(8n), op(124n), gset(xaBeWasmGSsp()), xaBeWasmSyncTsbOpt(1n, mc))
    ]
  ), "__wasm_try_alloc"(
    [
      [126n],
      xaBeWasmAsm(null, gget(xaBeWasmGHp()), lget(0n), op(124n), ltee(1n), gget(xaBeWasmGHp()), op(90n), lget(1n), gget(xaBeWasmGHl()), op(88n), op(113n), gget(xaBeWasmGGcStress()), op(69n), op(113n), if_(126n), gget(xaBeWasmGHp()), lget(1n), gset(xaBeWasmGHp()), else_(), i64(0n), end())
    ]
  ), "__wasm_alloc_hdr"(
    [
      [126n],
      xaBeWasmAsm(null, lget(0n), callFn("__wasm_try_alloc", mc), ltee(2n), op(80n), if_(64n), lget(0n), callFn("rt_alloc_slow", mc), lset(2n), end(), lget(2n), op(167n), lget(1n), mem(55n, 3n, 0n), lget(2n))
    ]
  ), else_(xaBeWasmDietStubBody(nm, mc)));
}

/**
 * Report a fatal runtime error from the static message at data label lbl (n bytes) without touching the shadow stack:
 * write it to stderr (also the last-error buffer of export-c callers), then leave through rt_wasm_host_exit (WASI
 * proc_exit in a standalone WASI module, else the exit tag that export-c wrappers and the entry point catch).
 */
export function xaBeWasmFatalStubBody(lbl: unknown, n: unknown, mc: unknown): unknown {
  const __th_1 = null;
  const __th_2 = xaObjWasmI64Const(2n, __th_1);
  const __th_3 = xaBeWasmAddr64(lbl, 0n, __th_2);
  const __th_4 = xaObjWasmI64Const(n, __th_3);
  const __th_5 = xaObjWasmCall(xaBeWasmFidx("rt_wasm_host_write", mc), __th_4);
  const __th_6 = xaObjWasmDrop(__th_5);
  const __th_7 = xaObjWasmI64Const(1n, __th_6);
  const __th_8 = xaObjWasmCall(xaBeWasmFidx("rt_wasm_host_exit", mc), __th_7);
  return xaObjWasmUnreachable(__th_8);
}

/**
 * Unwind any saved wasm32 fresh-arena snapshots below $ssp (TC[70088]), then unwind with-arena depth to tgt.
 * Omitted when closed-world analysis proves the module never enters an arena.
 */
export function xaBeWasmUnwindArenaTo(tgt: unknown, mc: unknown, acc: unknown): unknown {
  const caps = (mc.get("caps") ?? null);
  if (((!(caps === null)) && ((caps.get("uses-arena") ?? null) === null))) {
    return acc;
  } else {
    const uw = xaBeWasmFnInfo("rt_w2p_wasm_arena_unwind", mc);
    const a0 = (
      (uw === null)
        ? acc
        : xaBeWasmAsm(acc, i32(xaBeWasmTcArenaSave()), mem(41n, 3n, 0n), i64(0n), op(82n), if_(64n), gget(xaBeWasmGSsp()), call(nth(0n, uw)), end())
    );
    const __th_1 = a0;
    const __th_2 = xaObjWasmI32Const(xaBeWasmTcArenaDepth(), __th_1);
    const __th_3 = xaObjWasmMem(41n, 3n, 0n, __th_2);
    const __th_4 = xaBeWasmAccAppend(tgt, __th_3);
    const __th_5 = xaObjWasmOp(82n, __th_4);
    const __th_6 = xaObjWasmIf(64n, __th_5);
    const __th_7 = xaBeWasmAccAppend(tgt, __th_6);
    const __th_8 = xaObjWasmI64Const(1n, __th_7);
    const __th_9 = xaObjWasmCall(xaBeWasmFidx("rt_arena_unwind_to_depth", mc), __th_8);
    return xaObjWasmEnd(__th_9);
  }
}

/**
 * Release FFI cleanup buffers down to the list head pushed by the reversed fragment tgt, calling rt_ffi_cleanup_unwind
 * only when it differs from TC[70064] and the module can allocate FFI cleanup buffers.
 */
export function xaBeWasmUnwindFfiTo(tgt: unknown, mc: unknown, acc: unknown): unknown {
  const caps = (mc.get("caps") ?? null);
  if (((!(caps === null)) && ((caps.get("uses-ffi-cleanup") ?? null) === null))) {
    return acc;
  } else {
    const __th_1 = acc;
    const __th_2 = xaObjWasmI32Const(xaBeWasmTcFfiTop(), __th_1);
    const __th_3 = xaObjWasmMem(41n, 3n, 0n, __th_2);
    const __th_4 = xaBeWasmAccAppend(tgt, __th_3);
    const __th_5 = xaObjWasmOp(82n, __th_4);
    const __th_6 = xaObjWasmIf(64n, __th_5);
    const __th_7 = xaBeWasmAccAppend(tgt, __th_6);
    const __th_8 = xaObjWasmCall(xaBeWasmFidx("rt_ffi_cleanup_unwind", mc), __th_7);
    return xaObjWasmEnd(__th_8);
  }
}

/** Store the i64 pushed by the reversed fragment tgt as the c-str scratch arena top (TC[70080]); no-op in MCU mode. */
export function xaBeWasmSetCstrTop(tgt: unknown, mc: unknown, acc: unknown): unknown {
  if (al_truthy((mc.get("mcu-nogc") ?? null))) {
    return acc;
  } else {
    const __th_1 = acc;
    const __th_2 = xaObjWasmI32Const(xaBeWasmTcCstrTop(), __th_1);
    const __th_3 = xaBeWasmAccAppend(tgt, __th_2);
    return xaObjWasmMem(55n, 3n, 0n, __th_3);
  }
}

/**
 * Body of rt_wasm_restore_state(ssp fp ad fc cs ir): reinstate the activation state an export-c wrapper or the entry
 * point saved on entry, releasing the arenas and FFI buffers the activation left behind.
 */
export function xaBeWasmRestoreStateBody(mc: unknown): unknown {
  return xaBeWasmAsm(null, lget(0n), gset(xaBeWasmGSsp()), lget(1n), gset(xaBeWasmGFp()), xaBeWasmSyncTsbFromFp(6n), xaBeWasmUnwindArenaTo(xaObjWasmLocalGet(2n, null), mc), xaBeWasmUnwindFfiTo(xaObjWasmLocalGet(3n, null), mc), xaBeWasmSetCstrTop(xaObjWasmLocalGet(4n, null), mc), lget(5n), gset(xaBeWasmGImpRec()));
}

/** Load the innermost host import record into local 0 and restore $ssp, $fp, $g_tsb, arena depth, FFI cleanup head, and c-str top. */
export function xaBeWasmRestoreImpRec(mc: unknown, acc: unknown): unknown {
  const rec = xaObjWasmLocalGet(0n, null);
  return xaBeWasmAsm(acc, gget(xaBeWasmGImpRec()), op(167n), lset(0n), lget(0n), op(173n), gset(xaBeWasmGSsp()), lget(0n), mem(41n, 3n, 8n), gset(xaBeWasmGFp()), xaBeWasmSyncTsbFromFp(1n), xaBeWasmUnwindArenaTo(xaObjWasmMem(41n, 3n, 16n, rec), mc), xaBeWasmUnwindFfiTo(xaObjWasmMem(41n, 3n, 24n, rec), mc), xaBeWasmSetCstrTop(xaObjWasmMem(41n, 3n, 32n, rec), mc));
}

/**
 * Body of rt_wasm_host_return: pop the host import record at $imp_rec once the import returned, restoring the caller's
 * $ssp, $fp and in-wasm flag and unwinding arena or FFI state a nested export left behind if the host caught its trap
 * (the import result stays on the caller's operand stack). $fp is back on the caller's live frame before the unwind
 * routines run (a collection they trigger walks that chain), and the record stays reserved until its fields are read.
 */
export function xaBeWasmHostReturnBody(mc: unknown): unknown {
  return xaBeWasmAsm(null, callFn("rt_wasm_sync_memlim", mc), xaBeWasmRestoreImpRec(mc), lget(0n), mem(41n, 3n, 40n), op(167n), gset(xaBeWasmGAct()), lget(0n), mem(41n, 3n, 0n), gset(xaBeWasmGImpRec()), lget(0n), op(173n), i64(xaBeWasmHostRecSize()), op(124n), gset(xaBeWasmGSsp()));
}

/** Poison any busy R1 library handles (TC+73704 != 0) when the module links rt_ffi_handle_poison_busy. */
export function xaBeWasmPoisonBusyHandles(mc: unknown, acc: unknown): unknown {
  const info = xaBeWasmFnInfo("rt_ffi_handle_poison_busy", mc);
  if ((info === null)) {
    return acc;
  } else {
    const __th_1 = acc;
    const __th_2 = xaObjWasmI32Const(al_wrap((xaBeWasmTcBase() + 73704n)), __th_1);
    const __th_3 = xaObjWasmMem(41n, 3n, 0n, __th_2);
    const __th_4 = xaObjWasmI64Const(0n, __th_3);
    const __th_5 = xaObjWasmOp(82n, __th_4);
    const __th_6 = xaObjWasmIf(64n, __th_5);
    const __th_7 = xaObjWasmCall(nth(0n, info), __th_6);
    return xaObjWasmEnd(__th_7);
  }
}

/**
 * Body of rt_wasm_reset_state, run when a host entry finds the in-wasm flag still set (an uncatchable trap killed the
 * previous activation): with no suspended host import return to the idle baseline, else roll back to the innermost
 * import record, whose caller may still be live. Poisons any busy R1 handles and clears the flag.
 */
export function xaBeWasmResetStateBody(mc: unknown): unknown {
  const zero = xaObjWasmI64Const(0n, null);
  return xaBeWasmAsm(null, gget(xaBeWasmGImpRec()), op(80n), if_(64n), i64(xaBeWasmShadowHi(mc)), gset(xaBeWasmGSsp()), i64(0n), gset(xaBeWasmGFp()), i32(0n), gset(xaBeWasmGTsb()), xaBeWasmUnwindArenaTo(zero, mc), xaBeWasmUnwindFfiTo(zero, mc), xaBeWasmSetCstrTop(zero, mc), else_(), xaBeWasmRestoreImpRec(mc), end(), xaBeWasmPoisonBusyHandles(mc), i32(0n), gset(xaBeWasmGAct()));
}

/** Root a variadic tail handoff before calling code that can allocate or enter another closure. */
export function xaBeWasmThunkVar(info: unknown, rvt: unknown, mc: unknown, acc: unknown): unknown {
  const fx_2 = xaBeWasmGenFx(3n, 1024n);
  return xaBeWasmAsm(acc, lget(1n), xaBeWasmAddr32("rt_wasm_tail_argv", 0n), op(70n), if_(((rvt === null) ? 64n : rvt)), xaBeWasmPro(fx_2, mc), lget((fx_2.get("tsb") ?? null)), lget(1n), lget(2n), i32(3n), op(116n), mcopy(), lget(2n), op(173n), lget((fx_2.get("tsb") ?? null)), op(173n), call(nth(0n, info)), xaBeWasmEpi(fx_2, mc), else_(), lget(2n), op(173n), lget(1n), op(173n), call(nth(0n, info)), end());
}

/** Build the closure-entry thunk (env i64, argv i32, argc i32) -> i64 for callable `nm`. */
export function xaBeWasmThunkBody(nm: unknown, mc: unknown): unknown {
  const info = xaBeWasmFnInfo(nm, mc);
  const ptys = nth(1n, info);
  const n = xaListLen(ptys);
  const rvt = xaBeWasmInfoRvt(info);
  if (al_truthy(xaBeWasmVariadicP(nm, mc))) {
    const a = xaBeWasmAsm(null, lget(0n), gset(xaBeWasmGClo()), xaBeWasmThunkVar(info, rvt, mc));
    return xaBeWasmThunkRet(rvt, a);
  } else {
    const a0 = xaBeWasmAsm(null, lget(2n), i32(n), op(71n), if_(64n), lget(0n), lget(2n), op(173n), callFn("rt_err_arity_clo", mc), unreach(), end(), lget(0n), gset(xaBeWasmGClo()));
    const a1 = xaBeWasmThunkArgs(ptys, 0n, a0);
    if (((!(al_truthy(nth(4n, info)))) && (!(rvt === null)) && (rvt === 126n))) {
      return xaBeWasmRcall(nth(0n, info), mc, a1);
    } else {
      return xaBeWasmThunkRet(rvt, xaBeWasmCallLegacy(info, xaObjWasmCall(nth(0n, info), a1)));
    }
  }
}

/** Load thunk arguments argv[i] converted to the callee's parameter valtypes. */
export function xaBeWasmThunkArgs(ptys: unknown, i: unknown, acc: unknown): unknown {
  if ((ptys === null)) {
    return acc;
  } else {
    return xaBeWasmThunkArgs(tail(ptys), al_wrap((i + 1n)), xaBeWasmConv(
      126n,
      xaBeWasmVt(head(ptys)),
      xaObjWasmMem(41n, 3n, al_wrap((8n * i)), xaObjWasmLocalGet(1n, acc))
    ));
  }
}

/** Convert a thunk callee's primary result to the uniform i64 result. */
export function xaBeWasmThunkRet(rvt: unknown, acc: unknown): unknown {
  if ((rvt === null)) {
    const __th_1 = acc;
    const __th_2 = xaObjWasmI32Const(1n, __th_1);
    const __th_3 = xaObjWasmGlobalSet(xaBeWasmGMvn(), __th_2);
    return xaObjWasmI64Const(7n, __th_3);
  } else {
    return xaBeWasmConv(rvt, 126n, acc);
  }
}

/**
 * The exchange starts at 4 MiB and grows from the linear-memory tail shared with mmap. The configured
 * instance limit (default 256 MiB, up to 4 GiB) includes runtime/heap, static data, and headers.
 * Hosts must refresh views after growth and normalize exported i32 pointers with `>>> 0`.
 * Allocate contiguous, non-moving FFI blocks and return 0 if no range can satisfy a request.
 */
export function xaBeWasmRtFfiRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_wasm_ffi_take",
      [
        [sym("h"), sym("i64")],
        [sym("sz"), sym("i64")],
        [sym("avail"), sym("i64")],
        [sym("link"), sym("i64")],
        [sym("next"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u>"), sym("avail"), sym("sz")],
        [
          sym("let"),
          [[sym("rem"), sym("i64"), [sym("+"), sym("h"), sym("sz")]]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rem")], 0n, sym("next")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rem")], 8n, [sym("-"), sym("avail"), sym("sz")]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("link")], 0n, sym("rem")]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("link")], 0n, sym("next")]
      ],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("h")], 8n, [sym("or"), sym("sz"), 1n]],
      [sym("ret"), [sym("+"), sym("h"), 16n]]
    ],
    [
      sym("routine"),
      "rt_wasm_ffi_grow",
      [[sym("sz"), sym("i64")], [sym("last"), sym("i64")], [sym("last-link"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("head"), sym("i64"), [sym("sym-addr"), "rt_wasm_ffi_free_head"]],
          [sym("extent-cell"), sym("i64"), [sym("sym-addr"), "rt_wasm_ffi_extent"]],
          [sym("extent"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("extent-cell")], 0n]],
          [sym("end"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("extent")], 8n]],
          [sym("mm"), sym("i64"), [sym("sym-addr"), "rt_wasm_mm_brk"]],
          [sym("brk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mm")], 0n]],
          [sym("h"), sym("i64"), [sym("+"), sym("brk"), 16n]],
          [sym("link"), sym("i64"), sym("last")]
        ],
        [
          sym("if"),
          [sym("=="), sym("brk"), sym("end")],
          [
            sym("progn"),
            [sym("set!"), sym("h"), sym("brk")],
            [
              sym("if"),
              [sym("!="), sym("last"), sym("head")],
              [
                sym("if"),
                [
                  sym("=="),
                  [sym("+"), sym("last"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("last")], 8n]],
                  sym("brk")
                ],
                [sym("progn"), [sym("set!"), sym("h"), sym("last")], [sym("set!"), sym("link"), sym("last-link")]]
              ]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("need"), sym("i64"), [sym("and"), [sym("+"), sym("h"), sym("sz"), 65535n], -65536n]],
            [sym("top"), sym("i64"), [sym("shl"), [sym("call"), "rt_wasm_memory_size"], 16n]]
          ],
          [
            sym("if"),
            [sym("u>"), sym("need"), sym("top")],
            [
              sym("if"),
              [
                sym("<"),
                [sym("call"), "rt_wasm_memory_grow", [sym("shr"), [sym("-"), sym("need"), sym("top")], 16n]],
                0n
              ],
              [sym("ret"), 0n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("brk"), sym("end")],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("brk")], 0n, sym("extent")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("extent-cell")], 0n, sym("brk")],
              [sym("set!"), sym("extent"), sym("brk")]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("extent")], 8n, sym("need")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mm")], 0n, sym("need")],
          [
            sym("ret"),
            [
              sym("call"),
              "rt_wasm_ffi_take",
              sym("h"),
              sym("sz"),
              [sym("-"), sym("need"), sym("h")],
              sym("link"),
              0n
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_wasm_ffi_alloc",
      [[sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<="), sym("n"), 0n], [sym("set!"), sym("n"), 16n]],
      [
        sym("let*"),
        [
          [sym("sz"), sym("i64"), [sym("+"), [sym("and"), [sym("+"), sym("n"), 15n], -16n], 16n]],
          [sym("prev"), sym("i64"), [sym("sym-addr"), "rt_wasm_ffi_free_head"]],
          [sym("prev-link"), sym("i64"), sym("prev")],
          [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("prev")], 0n]]
        ],
        [
          sym("while"),
          [sym("!="), sym("cur"), 0n],
          [
            sym("let"),
            [
              [sym("csz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]],
              [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]
            ],
            [
              sym("if"),
              [sym("u>="), sym("csz"), sym("sz")],
              [
                sym("ret"),
                [sym("call"), "rt_wasm_ffi_take", sym("cur"), sym("sz"), sym("csz"), sym("prev"), sym("nxt")]
              ]
            ],
            [sym("set!"), sym("prev-link"), sym("prev")],
            [sym("set!"), sym("prev"), sym("cur")],
            [sym("set!"), sym("cur"), sym("nxt")]
          ]
        ],
        [sym("ret"), [sym("call"), "rt_wasm_ffi_grow", sym("sz"), sym("prev"), sym("prev-link")]]
      ]
    ],
    [
      sym("routine"),
      "rt_wasm_ffi_free",
      [[sym("p"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("base"), sym("i64"), [sym("sym-addr"), "rt_wasm_ffi_base"]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u<"), sym("p"), [sym("+"), sym("base"), 32n]],
            [sym("!="), [sym("and"), sym("p"), 15n], 0n]
          ],
          [sym("ret")]
        ],
        [sym("if"), [sym("<="), sym("n"), 0n], [sym("set!"), sym("n"), 16n]],
        [
          sym("let*"),
          [
            [sym("h"), sym("i64"), [sym("-"), sym("p"), 16n]],
            [sym("sz"), sym("i64"), [sym("+"), [sym("and"), [sym("+"), sym("n"), 15n], -16n], 16n]],
            [sym("end"), sym("i64"), [sym("+"), sym("h"), sym("sz")]],
            [
              sym("extent"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_wasm_ffi_extent"]], 0n]
            ]
          ],
          [
            sym("while"),
            [sym("and"), [sym("!="), sym("extent"), 0n], [sym("u<"), sym("h"), [sym("+"), sym("extent"), 16n]]],
            [sym("set!"), sym("extent"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("extent")], 0n]]
          ],
          [sym("if"), [sym("=="), sym("extent"), 0n], [sym("ret")]],
          [
            sym("if"),
            [sym("u>"), sym("end"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("extent")], 8n]],
            [sym("ret")]
          ],
          [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 8n], [sym("or"), sym("sz"), 1n]],
            [sym("ret")]
          ],
          [
            sym("let"),
            [
              [
                sym("r"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_wasm_fl_put",
                  [sym("sym-addr"), "rt_wasm_ffi_free_head"],
                  sym("h"),
                  sym("end"),
                  0n
                ]
              ]
            ],
            [sym("ret")]
          ]
        ]
      ]
    ]
  ];
}

/** A minimal framed function context for generated code with np params and n GC slots. */
export function xaBeWasmGenFx(np: unknown, n: unknown): unknown {
  const __th_1 = new Map();
  const __th_2 = xaBeWasmMput("name", "__wasm_gen", __th_1);
  const __th_3 = xaBeWasmMput("loc", new Map(), __th_2);
  const __th_4 = xaBeWasmMput("lvt", new Map(), __th_3);
  const __th_5 = xaBeWasmMput("ta", np, __th_4);
  const __th_6 = xaBeWasmMput("tb", al_wrap((np + 1n)), __th_5);
  const __th_7 = xaBeWasmMput("tc", al_wrap((np + 2n)), __th_6);
  const __th_8 = xaBeWasmMput("tf", al_wrap((np + 3n)), __th_7);
  const __th_9 = xaBeWasmMput("tf2", al_wrap((np + 4n)), __th_8);
  const __th_10 = xaBeWasmMput("tg", al_wrap((np + 5n)), __th_9);
  const __th_11 = xaBeWasmMput("tg2", al_wrap((np + 6n)), __th_10);
  const __th_12 = xaBeWasmMput("ti", al_wrap((np + 7n)), __th_11);
  const __th_13 = xaBeWasmMput("ti2", al_wrap((np + 8n)), __th_12);
  const __th_14 = xaBeWasmMput("tpc", al_wrap((np + 9n)), __th_13);
  const __th_15 = xaBeWasmMput("tsb", al_wrap((np + 10n)), __th_14);
  const __th_16 = xaBeWasmMput("tlow", al_wrap((np + 11n)), __th_15);
  const __th_17 = xaBeWasmMput("tprev", al_wrap((np + 12n)), __th_16);
  const __th_18 = xaBeWasmMput("slots", new Map(), __th_17);
  const __th_19 = xaBeWasmMput("K", n, __th_18);
  const __th_20 = xaBeWasmMput("S", 0n, __th_19);
  const __th_21 = xaBeWasmMput("N", n, __th_20);
  const __th_22 = xaBeWasmMput("R", 0n, __th_21);
  const __th_23 = xaBeWasmMput("framed", true, __th_22);
  return xaBeWasmMput("res", null, __th_23);
}

/** Local valtypes of a generated function context (the 13 standard temps). */
export function xaBeWasmGenLocals(): unknown {
  return [126n, 126n, 126n, 124n, 124n, 125n, 125n, 127n, 127n, 127n, 127n, 127n, 126n];
}

/** Push frame slot k's value. */
export function xaBeWasmSlotGet(k: unknown, fx_2: unknown, acc: unknown): unknown {
  return xaObjWasmMem(41n, 3n, al_wrap((8n * k)), xaObjWasmLocalGet((fx_2.get("tsb") ?? null), acc));
}

/** Store the i64 produced by `push-rev` (a reversed fragment) into frame slot k. */
export function xaBeWasmSlotPut(k: unknown, pushRev: unknown, fx_2: unknown, acc: unknown): unknown {
  return xaObjWasmMem(
    55n,
    3n,
    al_wrap((8n * k)),
    xaBeWasmAccAppend(pushRev, xaObjWasmLocalGet((fx_2.get("tsb") ?? null), acc))
  );
}

/** Pre-intern every symbol, BigInt and string a quoted literal mentions (so startup init sees final tables). */
export function xaBeWasmQIntern(qv: unknown, mc: unknown): unknown {
  if ((qv === null)) {
    return mc;
  } else if (symbolp(qv)) {
    if (al_equal(stringDowncase(al_str(qv)), "t")) {
      return mc;
    } else {
      return mapPut(mc, "cmod", tail(xaCmodInternSym(stringDowncase(al_str(qv)), (mc.get("cmod") ?? null))));
    }
  } else if ((numberp(qv) && (!f64p(qv)) && (!al_truthy(xaBeA64FixnumFits(qv))))) {
    return mapPut(mc, "cmod", tail(xaCmodInternBig(numberToString(qv), (mc.get("cmod") ?? null))));
  } else if (pairp(qv)) {
    return xaBeWasmQInternList(qv, mc);
  } else {
    return mc;
  }
}

/** Pre-intern each element of a quoted list spine (and its dotted tail). */
export function xaBeWasmQInternList(xs: unknown, mc: unknown): unknown {
  if ((xs === null)) {
    return mc;
  } else if (pairp(xs)) {
    return xaBeWasmQInternList(tail(xs), xaBeWasmQIntern(head(xs), mc));
  } else {
    return xaBeWasmQIntern(xs, mc);
  }
}

/** Pre-intern all quotes of the cmod. */
export function xaBeWasmQInternAll(quos: unknown, mc: unknown): unknown {
  if ((quos === null)) {
    return mc;
  } else {
    return xaBeWasmQInternAll(tail(quos), xaBeWasmQIntern(tail(head(quos)), mc));
  }
}

/** Schedule reversed list elements without consuming one shadow slot per spine node. */
export function xaBeWasmQPairs(elems: unknown, d: unknown, tasks: unknown): unknown {
  if ((elems === null)) {
    return tasks;
  } else {
    return xaBeWasmQPairs(tail(elems), d, cons([sym("visit"), al_wrap((d + 1n)), head(elems)], cons([sym("pair"), d, null], tasks)));
  }
}

/** Schedule vector elements into consecutive, GC-visible shadow slots. */
export function xaBeWasmQVector(rev: unknown, k: unknown, tasks: unknown): unknown {
  if ((rev === null)) {
    return tasks;
  } else {
    return xaBeWasmQVector(tail(rev), al_wrap((k - 1n)), cons([sym("visit"), k, head(rev)], tasks));
  }
}

/** Emit an atomic quote value; compound values are handled by the worklist. */
export function xaBeWasmQAtom(qv: unknown, mc: unknown): unknown {
  if ((qv === null)) {
    return cons(xaObjWasmI64Const(7n, null), mc);
  } else if (stringp(qv)) {
    return xaBeWasmStrConst(qv, mc, null);
  } else if (symbolp(qv)) {
    return xaBeWasmSymConst(al_str(qv), mc, null);
  } else if (f64p(qv)) {
    return xaBeWasmStaticF64Box(xaBeA64F64ToBits(qv), mc, null);
  } else if (numberp(qv)) {
    return xaBeWasmIntVal(qv, mc, null);
  } else {
    throw new Error(("unsupported on wasm32: quoted literal " + formatSexp(qv)));
  }
}

/** Construct quote objects in postorder, leaving every intermediate rooted across calls. */
export function xaBeWasmQWork(tasks: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  if ((tasks === null)) {
    return cons(acc, mc);
  } else {
    const op = nth(0n, head(tasks));
    const d = nth(1n, head(tasks));
    const rest = tail(tasks);
    const qv = nth(2n, head(tasks));
    if (al_eq(op, sym("pair"))) {
      const call = (() => {
        const __th_1 = null;
        const __th_2 = xaBeWasmSlotGet(al_wrap((d + 1n)), fx_2, __th_1);
        const __th_3 = xaBeWasmSlotGet(d, fx_2, __th_2);
        return xaObjWasmCall(xaBeWasmFidx("rt_b_cons", mc), __th_3);
      })();
      return xaBeWasmQWork(rest, fx_2, mc, xaBeWasmSlotPut(d, call, fx_2, acc));
    } else if (al_eq(op, sym("map"))) {
      const call = xaObjWasmCall(
        xaBeWasmFidx("rt_b_map_from_pairs", mc),
        xaBeWasmSlotGet(al_wrap((d + 1n)), fx_2, null)
      );
      return xaBeWasmQWork(rest, fx_2, mc, xaBeWasmSlotPut(d, call, fx_2, acc));
    } else if (al_eq(op, sym("vec"))) {
      const call = (() => {
        const __th_1 = null;
        const __th_2 = xaObjWasmI64Const(qv, __th_1);
        const __th_3 = xaObjWasmLocalGet((fx_2.get("tsb") ?? null), __th_2);
        const __th_4 = xaObjWasmI32Const(al_wrap((8n * al_wrap((d + 1n)))), __th_3);
        const __th_5 = xaObjWasmOp(106n, __th_4);
        const __th_6 = xaObjWasmOp(173n, __th_5);
        return xaObjWasmCall(xaBeWasmFidx("rt_b_vec", mc), __th_6);
      })();
      return xaBeWasmQWork(rest, fx_2, mc, xaBeWasmSlotPut(d, call, fx_2, acc));
    } else if (al_eq(op, sym("vset"))) {
      const a1 = (() => {
        const __th_1 = acc;
        const __th_2 = xaBeWasmSlotGet(d, fx_2, __th_1);
        const __th_3 = xaObjWasmI64Const(al_wrap((11n + al_wrap((8n * qv)))), __th_2);
        const __th_4 = xaObjWasmOp(124n, __th_3);
        const __th_5 = xaBeWasmSlotGet(al_wrap((d + 1n)), fx_2, __th_4);
        return xaObjWasmCall(xaBeWasmFidx("rt_rem_slot", mc), __th_5);
      })();
      return xaBeWasmQWork(rest, fx_2, mc, a1);
    } else if ((d >= (fx_2.get("N") ?? null))) {
      throw new Error("unsupported on wasm32: quoted literal exceeds startup shadow slots");
    } else if ((pairp(qv) && al_eq(head(qv), sym("__xa_vec_lit")))) {
      if ((!al_truthy(xaAirProperListP(tail(qv))))) {
        throw new Error("Malformed vector literal: improper argument list");
      } else {
        const n = xaListLen(tail(qv));
        if ((n >= 32n)) {
          if ((al_wrap((d + 1n)) >= (fx_2.get("N") ?? null))) {
            throw new Error("unsupported on wasm32: quoted vector exceeds startup shadow slots");
          } else {
            const alloc = (() => {
              const __th_1 = null;
              const __th_2 = xaObjWasmI64Const(n, __th_1);
              return xaObjWasmCall(xaBeWasmFidx("rt_w2p_alloc_vec_nil", mc), __th_2);
            })();
            const a1 = xaBeWasmSlotPut(d, alloc, fx_2, acc);
            return xaBeWasmQWork(xaBeWasmQVecFill(reverse(tail(qv)), d, al_wrap((n - 1n)), rest), fx_2, mc, a1);
          }
        } else if ((al_wrap((d + n)) >= (fx_2.get("N") ?? null))) {
          throw new Error("unsupported on wasm32: quoted vector exceeds startup shadow slots");
        } else {
          return xaBeWasmQWork(xaBeWasmQVector(reverse(tail(qv)), al_wrap((d + n)), cons([sym("vec"), d, n], rest)), fx_2, mc, acc);
        }
      }
    } else if ((pairp(qv) && al_eq(head(qv), sym("__xa_map_lit")))) {
      return xaBeWasmQWork(cons([sym("visit"), al_wrap((d + 1n)), tail(qv)], cons([sym("map"), d, null], rest)), fx_2, mc, acc);
    } else if (pairp(qv)) {
      const sp = xaQpairSplit(qv, null);
      return xaBeWasmQWork(cons([sym("visit"), d, tail(sp)], xaBeWasmQPairs(reverse(head(sp)), d, rest)), fx_2, mc, acc);
    } else {
      const r = xaBeWasmQAtom(qv, mc);
      return xaBeWasmQWork(rest, fx_2, tail(r), xaBeWasmSlotPut(d, head(r), fx_2, acc));
    }
  }
}

/** Build a quoted value into one slot, using higher slots as rooted scratch. */
export function xaBeWasmQbuild(qv: unknown, d: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  return xaBeWasmQWork([[sym("visit"), d, qv]], fx_2, mc, acc);
}

/** Emit construction of every quoted aggregate into its xq_N slot. */
export function xaBeWasmInitQuotes(quos: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  if ((quos === null)) {
    return cons(acc, mc);
  } else {
    const ent = head(quos);
    const r = xaBeWasmQbuild(tail(ent), 0n, fx_2, mc, acc);
    const lbl = xaObjSym("xq_", head(ent), (tail(r).get("cmod") ?? null));
    const a1 = (() => {
      const __th_1 = head(r);
      const __th_2 = xaBeWasmAddr32(lbl, 0n, __th_1);
      const __th_3 = xaBeWasmSlotGet(0n, fx_2, __th_2);
      return xaObjWasmMem(55n, 3n, 0n, __th_3);
    })();
    return xaBeWasmInitQuotes(tail(quos), fx_2, tail(r), a1);
  }
}

/**
 * Generate the one-time runtime initializer (TC, shadow stack, heap via rt_init_main_tc with the --gc-size nursery
 * recorded in mc, program init).
 */
export function xaBeWasmGenRtInit(mc: unknown): unknown {
  const tc = xaBeWasmTcBase();
  const a = xaBeWasmAsm(null, gget(xaBeWasmGInited()), i32(2n), op(78n), if_(64n), ret(), end(), gget(xaBeWasmGInited()), if_(64n), xaBeWasmExitThrow(mc), end(), i32(1n), gset(xaBeWasmGInited()), i64(1152921504606846980n), gset(xaBeWasmGLeafErr()), xaBeWasmInitTry(mc), i32(tc), i64(tc), mem(55n, 3n, 0n), i32((tc + 504n)), i64((al_truthy((mc.get("mcu-nogc") ?? null)) ? 12288n : 266240n)), mem(55n, 3n, 0n), xaBeWasmInitSyncMemlim(mc), xaBeWasmAddr32("rt_wasm_mm_brk", 0n), xaBeWasmAddr64("rt_wasm_mmap_base", 0n), mem(55n, 3n, 0n), xaBeWasmInitFfiArena(mc), i64(xaBeWasmShadowHi(mc)), gset(xaBeWasmGSsp()), i64(0n), gset(xaBeWasmGFp()), i64(0n), i64(0n), i64(xaBeWasmMg(mc, "nursery")), callFn("rt_init_main_tc", mc), xaBeWasmInitCallProg(mc), xaBeWasmInitGcStress(mc), i32(2n), gset(xaBeWasmGInited()), i64(0n), gset(xaBeWasmGLeafErr()), xaBeWasmInitCatch(mc));
  return ["__wasm_rt_init", null, null, null, a];
}

/** Pre-initialize old-gen during startup only when `alien_wasm_gc_stress(1)` is armed before init. */
// local
function xaBeWasmInitGcStress(mc: unknown, acc: unknown): unknown {
  if ((al_truthy(((mc.get("caps") ?? null).get("uses-heap") ?? null)) &&
    (!(xaBeWasmFnInfo("rt_gc_run", mc) === null)))) {
    return xaBeWasmAsm(acc, gget(xaBeWasmGGcStress()), if_(64n), callFn("rt_gc_run", mc), end());
  } else {
    return acc;
  }
}

/** Emit `call xa_init_program` only when the program actually has startup symbols, BigInts, quotes, or top-level forms. */
export function xaBeWasmInitCallProg(mc: unknown, acc: unknown): unknown {
  if (al_truthy((mc.get("has-init") ?? null))) {
    return xaObjWasmCall(xaBeWasmFidx("xa_init_program", mc), acc);
  } else {
    return acc;
  }
}

/** Open the try of the runtime initializer (nothing under --wasm-no-eh, where a failed init traps with $inited at 1). */
export function xaBeWasmInitTry(mc: unknown, acc: unknown): unknown {
  if (al_truthy(xaBeWasmO(mc, "no-eh"))) {
    return acc;
  } else {
    return xaObjWasmTry(64n, acc);
  }
}

/** Close the initializer try: a host exception marks initialization failed (-1) and propagates. */
export function xaBeWasmInitCatch(mc: unknown, acc: unknown): unknown {
  if (al_truthy(xaBeWasmO(mc, "no-eh"))) {
    return acc;
  } else {
    return xaBeWasmAsm(acc, catchAll(), i32(-1n), gset(xaBeWasmGInited()), rethrow(0n), end());
  }
}

/**
 * Enter wasm from the host: refresh the linear-memory bounds-check globals after any host memory.grow(); when the
 * in-wasm flag is still set, an uncatchable trap killed the previous activation, so rt_wasm_reset_state recovers its
 * shadow stack, arenas and FFI buffers first; then mark wasm code as running.
 */
export function xaBeWasmEnter(mc: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(acc, callFn("rt_wasm_sync_memlim", mc), gget(xaBeWasmGAct()), if_(64n), callFn("rt_wasm_reset_state", mc), end(), i32(1n), gset(xaBeWasmGAct()));
}

/** Leave wasm for the host: clear the in-wasm flag. */
export function xaBeWasmLeave(acc: unknown): unknown {
  return xaObjWasmGlobalSet(xaBeWasmGAct(), xaObjWasmI32Const(0n, acc));
}

/** Restore the state xa-be-wasm-save-state stored at sv (stack-neutral, so a pending result stays on the stack). */
export function xaBeWasmRestoreState(sv: unknown, mc: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(acc, lget(sv), lget(al_wrap((sv + 1n))), lget(al_wrap((sv + 2n))), lget(al_wrap((sv + 3n))), lget(al_wrap((sv + 4n))), lget(al_wrap((sv + 5n))), callFn("rt_wasm_restore_state", mc));
}

/** Wasm valtypes of the six saved-state locals of an export-c wrapper or the entry point. */
export function xaBeWasmStateLocals(): unknown {
  return [126n, 126n, 126n, 126n, 126n, 126n];
}

/**
 * Generate the standalone entry: init + entry function, exit code from a fixnum result, exit-tag catch. Like an
 * export-c wrapper it follows the activation protocol, so exports called later start from clean state even after
 * the program exited through the exit tag, a host exception (catch_all) or an uncatchable trap.
 */
export function xaBeWasmGenMain(entry: unknown, mc: unknown): unknown {
  const scr = xaBeWasmScratch(mc);
  const wasi = (mc.get("wasi") ?? null);
  const sv = (al_truthy(wasi) ? 2n : 1n);
  const einfo = ((entry === null) ? null : xaBeWasmFnInfo(entry, mc));
  const _ = (
    (pairp(einfo) && pairp(nth(1n, einfo)))
      ? (() => { throw new Error(("unsupported on wasm32: entry function requires arguments: " + entry)); })()
      : true
  );
  const callEntry = ((einfo === null) ? xaObjWasmI64Const(7n, null) : ((xaBeWasmInfoRvt(einfo) === null) ? xaObjWasmI64Const(7n, xaObjWasmCall(nth(0n, einfo), null)) : xaBeWasmConv(
    xaBeWasmInfoRvt(einfo),
    126n,
    xaBeWasmCallLegacy(einfo, xaObjWasmCall(nth(0n, einfo), null))
  )));
  const body = xaBeWasmAsm(null, callFn("__wasm_rt_init", mc), xaBeWasmAccAppend(callEntry), ltee(0n), i64(7n), op(131n), op(80n), if_(127n), lget(0n), i64(3n), op(135n), op(167n), else_(), i32(0n), end());
  const dflt = xaBeWasmAsm(null, i32((scr + 8n)), mem(40n, 2n, 0n));
  const a0 = xaBeWasmHelperGuard(sv, 127n, body, dflt, mc);
  if (al_truthy(wasi)) {
    return [
      "_start",
      null,
      null,
      xaAppendFast([126n, 127n], xaBeWasmStateLocals()),
      xaBeWasmAsm(a0, ltee(1n), if_(64n), lget(1n), callFn("wasi_proc_exit", mc), end())
    ];
  } else {
    return ["main", null, [127n], cons(126n, xaBeWasmStateLocals()), a0];
  }
}

/**
 * Runtime routine converting an FFI parameter of type ty (wasm valtype already on stack) into a val; a bool keeps only
 * its C ABI low byte (as the native movzbq / ldrb loads do), so dirty upper bits never read as true.
 */
export function xaBeWasmFfiIn(ty: unknown, mc: unknown, acc: unknown): unknown {
  const s = al_str(ty);
  return xaBeWasmStrCase(s, "i64"("int")(xaObjWasmCall(xaBeWasmFidx("rt_ffi_i64_to_val", mc), acc)), "u64"(xaObjWasmCall(xaBeWasmFidx("rt_ffi_u64_to_val", mc), acc)), "i32"(xaObjWasmCall(xaBeWasmFidx("rt_ffi_i64_to_val", mc), cons(172n, acc))), "u32"("c-ptr")(xaObjWasmCall(xaBeWasmFidx("rt_ffi_u64_to_val", mc), cons(173n, acc))), "bool"(xaBeWasmAsm(acc, i32(255n), cons(113n), cons(173n), callFn("rt_ffi_bool_to_val", mc))), "f64"(xaObjWasmCall(xaBeWasmFidx("rt_ffi_box_f64", mc), acc)), "f32"(xaObjWasmCall(xaBeWasmFidx("rt_ffi_box_f64", mc), cons(187n, acc))), "c-str"(xaObjWasmCall(xaBeWasmFidx("rt_ffi_cstr_to_val", mc), cons(173n, acc))), else_((() => { throw new Error(("unsupported on wasm32: export-c parameter type " + s)); })()));
}

/** Convert the val on the stack to an FFI result of type ty (wasm valtype), or drop for void. */
export function xaBeWasmFfiOut(ty: unknown, mc: unknown, acc: unknown): unknown {
  const s = al_str(ty);
  return xaBeWasmStrCase(s, "i64"("int")(xaObjWasmCall(xaBeWasmFidx("rt_ffi_val_to_i64", mc), acc)), "u64"(xaObjWasmCall(xaBeWasmFidx("rt_ffi_val_to_u64", mc), acc)), "i32"(cons(167n, xaObjWasmCall(xaBeWasmFidx("rt_ffi_val_to_i32", mc), acc))), "u32"("c-ptr")(cons(167n, xaObjWasmCall(xaBeWasmFidx("rt_ffi_val_to_u32", mc), acc))), "bool"(cons(167n, xaObjWasmCall(xaBeWasmFidx("rt_ffi_val_to_bool", mc), acc))), "f64"(xaObjWasmCall(xaBeWasmFidx("rt_ffi_val_to_f64", mc), acc)), "f32"(xaObjWasmCall(xaBeWasmFidx("rt_ffi_val_to_f32", mc), acc)), "void"(xaObjWasmDrop(acc)), "c-str"((() => { throw new Error("unsupported on wasm32: export-c returning c-str (moving-heap pointers never cross wasm exports)"); })()), else_((() => { throw new Error(("unsupported on wasm32: export-c result type " + s)); })()));
}

/** Error sentinel value of an FFI result valtype for export-c error returns. */
export function xaBeWasmFfiErrVal(ty: unknown, onErr: unknown, acc: unknown): unknown {
  const vt = xaBeWasmFfiVt(ty);
  const s = al_str(ty);
  const v = ((onErr === null) ? 0n : onErr);
  if (al_equal(s, "void")) {
    return acc;
  } else if ((vt === 126n)) {
    return xaObjWasmI64Const(v, acc);
  } else if ((vt === 124n)) {
    return xaObjWasmF64ConstBits(0n, acc);
  } else if ((vt === 125n)) {
    return xaObjWasmF32ConstBits(0n, acc);
  } else {
    return xaObjWasmI32Const(v, acc);
  }
}

/** Zero/sentinel value of an FFI result valtype for error returns. */
export function xaBeWasmFfiZero(ty: unknown, acc: unknown): unknown {
  return xaBeWasmFfiErrVal(ty, 0n, acc);
}

/** Push frame slots 0..n-1. */
export function xaBeWasmPushSlots(i: unknown, n: unknown, fx_2: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaBeWasmPushSlots(al_wrap((i + 1n)), n, fx_2, xaBeWasmSlotGet(i, fx_2, acc));
  }
}

/**
 * Generate one export-c wrapper: recover from a trapped previous activation, init, marshal params into GC slots, call,
 * marshal the result. Every exit (return, the exit tag of an Alien error, or a host exception through catch_all)
 * restores the entry shadow stack, arena depth, FFI cleanup list and c-str scratch top, so a failed call leaks nothing.
 */
export function xaBeWasmGenExport(d: unknown, mc: unknown): unknown {
  const csym = xaFfiExpCSym(d);
  const afn = xaFfiExpAlienFn(d);
  const ps = xaFfiExpParams(d);
  const ret = xaFfiExpRet(d);
  const np = xaListLen(ps);
  const pvts = xaBeWasmFfiPvts(ps, null);
  const nwp = xaListLen(pvts);
  const rvt = (al_equal(al_str(ret), "void") ? null : xaBeWasmFfiVt(ret));
  const info = xaBeWasmFnInfo(afn, mc);
  const _ = (
    (info === null)
      ? (() => { throw new Error(("xa-be-wasm: export-c target not found: " + al_str(afn))); })()
      : true
  );
  if ((al_truthy(xaBeWasmO(mc, "no-eh")) &&
    al_truthy((() => {
      const imps = (mc.get("imports") ?? null);
      const caps = (mc.get("caps") ?? null);
      const nogc = (mc.get("nogc") ?? null);
      return (
        ((imps === null) || (al_len(imps) === 0n))
          ? (
            ((caps.get("uses-heap") ?? null) === null)
              ? (
                ((caps.get("uses-arena") ?? null) === null)
                  ? (
                    ((caps.get("uses-ffi-cleanup") ?? null) === null)
                      ? ((!((nogc.get(al_str(afn)) ?? null) === null)) ? xaBeWasmMcuMarshalsNogcP(nogc, mc) : null)
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
    })()) &&
    al_truthy(xaBeWasmExpNogcIntP(d)))) {
    return xaBeWasmGenExportMcu(csym, pvts, rvt, ps, info, ret, mc);
  } else {
    const fx_2 = mapPut(xaBeWasmGenFx(nwp, ((np > 0n) ? np : 1n)), "has-hnd", true);
    const sv = al_wrap((nwp + 13n));
    const bt = ((rvt === null) ? 64n : rvt);
    const call = (() => {
      const a = xaObjWasmCall(nth(0n, info), xaBeWasmPushSlots(0n, np, fx_2, null));
      if ((xaBeWasmInfoRvt(info) === null)) {
        return xaObjWasmI64Const(7n, a);
      } else {
        return xaBeWasmConv(xaBeWasmInfoRvt(info), 126n, xaBeWasmCallLegacy(info, a));
      }
    })();
    const body = xaBeWasmAsm(null, callFn("__wasm_rt_init", mc), i32((xaBeWasmScratch(mc) + 24n)), i32(0n), mem(54n, 2n, 0n), i32(xaBeWasmLasterr(mc)), i32(0n), mem(58n, 0n, 0n), i32(2n), gset(xaBeWasmGInited()), i64(0n), gset(xaBeWasmGLeafErr()), xaBeWasmPro(fx_2, mc), xaBeWasmExpParams(ps, 0n, fx_2, mc), xaBeWasmAccAppend(call), xaBeWasmFfiOut(ret, mc));
    const a0 = xaBeWasmHelperGuard(sv, bt, body, xaBeWasmFfiErrVal(ret, xaFfiExpOnError(d), null), mc);
    return [
      csym,
      pvts,
      ((rvt === null) ? null : [rvt]),
      xaAppendFast(xaBeWasmGenLocals(), xaBeWasmStateLocals()),
      a0
    ];
  }
}

/**
 * Opt-in embedded option k of the module context: the --wasm-* map the CLI stores in target descriptor slot 8
 * ("no-eh", "no-simd", "no-tail-call", "compact", "strip", "min-pages", "max-pages", "import-memory"); nil when unset.
 */
export function xaBeWasmO(mc: unknown, k: unknown): unknown {
  const o = (mc.get("wo") ?? null);
  if ((o === null)) {
    return null;
  } else {
    return (o.get(k) ?? null);
  }
}

/**
 * Wrap a host helper body under the activation protocol of export-c wrappers: recover a trapped previous activation,
 * save the state into the six locals from sv, run the reversed fragment body (leaving a bt-typed value) inside try,
 * yield the reversed fragment dflt on the exit tag, and restore the state on every exit. Under --wasm-no-eh the body
 * runs without try: an Alien error traps and the next host entry recovers through the in-wasm flag, but a host
 * exception thrown out of an extern-c import leaves its import record, so the host must call alien_wasm_reset() at
 * top level before reusing the instance (without catch_all that state looks like a legitimate reentrant call).
 */
export function xaBeWasmHelperGuard(sv: unknown, bt: unknown, body: unknown, dflt: unknown, mc: unknown): unknown {
  if (al_truthy(xaBeWasmO(mc, "no-eh"))) {
    return xaBeWasmAsm(null, xaBeWasmEnter(mc), xaBeWasmSaveState(sv, mc), xaBeWasmAccAppend(body), xaBeWasmRestoreState(sv, mc), xaBeWasmLeave());
  } else {
    return xaBeWasmAsm(null, xaBeWasmEnter(mc), xaBeWasmSaveState(sv, mc), try_(bt), xaBeWasmAccAppend(body), catch_(xaBeWasmExitTag()), xaBeWasmPoisonBusyHandles(mc), xaBeWasmAccAppend(dflt), catchAll(), xaBeWasmPoisonBusyHandles(mc), xaBeWasmRestoreState(sv, mc), xaBeWasmLeave(), rethrow(0n), end(), xaBeWasmRestoreState(sv, mc), xaBeWasmLeave());
  }
}

/** Leave through the exit tag, or trap with `unreachable` under --wasm-no-eh (which emits no exception handling). */
export function xaBeWasmExitThrow(mc: unknown, acc: unknown): unknown {
  if (al_truthy(xaBeWasmO(mc, "no-eh"))) {
    return xaObjWasmUnreachable(acc);
  } else {
    return xaObjWasmThrow(xaBeWasmExitTag(), acc);
  }
}

/**
 * Generate the host helper exports (allocator, prefixed lifecycle, last error, output capture, exit code, and the
 * alien_wasm_reset recovery call). The helpers that run wasm code follow the export-c activation protocol.
 */
export function xaBeWasmGenHelpers(mc: unknown, libPfx: unknown): unknown {
  const scr = xaBeWasmScratch(mc);
  const init = xaBeWasmFidx("__wasm_rt_init", mc);
  const pfx = (stringp(libPfx) ? libPfx : "");
  const mcu = (mc.get("mcu-nogc") ?? null);
  return [
    (
      al_truthy(mcu)
        ? ["alien_wasm_alloc", [127n], [127n], null, xaObjWasmI32Const(0n, null)]
        : [
          "alien_wasm_alloc",
          [127n],
          [127n],
          xaBeWasmStateLocals(),
          xaBeWasmHelperGuard(1n, 127n, xaBeWasmAsm(null, call(init), lget(0n), op(173n), callFn("rt_wasm_ffi_alloc", mc), op(167n)), xaObjWasmI32Const(0n, null), mc)
        ]
    ),
    (
      al_truthy(mcu)
        ? ["alien_wasm_free", [127n, 127n], null, null, null]
        : [
          "alien_wasm_free",
          [127n, 127n],
          null,
          xaBeWasmStateLocals(),
          xaBeWasmHelperGuard(2n, 64n, xaBeWasmAsm(null, call(init), lget(0n), op(173n), lget(1n), op(173n), callFn("rt_wasm_ffi_free", mc)), null, mc)
        ]
    ),
    [
      "alien_wasm_reset",
      null,
      null,
      null,
      xaBeWasmAsm(null, i64(0n), gset(xaBeWasmGImpRec()), callFn("rt_wasm_reset_state", mc))
    ],
    [(pfx + "alien_abi_version"), null, [127n], null, xaObjWasmI32Const(1n, null)],
    [(pfx + "alien_last_error"), null, [127n], null, xaBeWasmLastErrorBody(mc)],
    [
      "alien_wasm_gc_stress",
      [127n],
      null,
      null,
      xaObjWasmGlobalSet(xaBeWasmGGcStress(), xaObjWasmLocalGet(0n, null))
    ],
    [
      "alien_wasm_gc_stress_count",
      null,
      [126n],
      null,
      xaObjWasmGlobalGet(xaBeWasmGGcStressCount(), null)
    ],
    ["alien_out_ptr", null, [127n], null, xaObjWasmI32Const(xaBeWasmOutbuf(mc), null)],
    ["alien_out_len", null, [127n], null, xaObjWasmMem(40n, 2n, 0n, xaObjWasmI32Const(scr, null))],
    ["alien_out_reset", null, null, null, xaBeWasmAsm(null, i32(scr), i32(0n), mem(54n, 2n, 0n))],
    [
      "alien_exit_code",
      null,
      [127n],
      null,
      xaObjWasmMem(40n, 2n, 0n, xaObjWasmI32Const((scr + 8n), null))
    ],
    (
      (al_truthy(mcu) && al_truthy(xaBeWasmO(mc, "no-eh")))
        ? [
          (pfx + "alien_lib_init"),
          null,
          [127n],
          null,
          xaBeWasmAsm(null, xaBeWasmEnter(mc), call(init), xaBeWasmLeave(), i32(0n))
        ]
        : [
          (pfx + "alien_lib_init"),
          null,
          [127n],
          xaBeWasmStateLocals(),
          xaBeWasmHelperGuard(0n, 127n, xaBeWasmAsm(null, call(init), i32(0n)), xaObjWasmI32Const(-1n, null), mc)
        ]
    ),
    [(pfx + "alien_lib_thread_detach"), null, [127n], null, xaObjWasmI32Const(0n, null)],
    [(pfx + "alien_lib_shutdown"), null, [127n], null, xaObjWasmI32Const(0n, null)]
  ];
}

/** Pass 1: assign addresses to every data label (quad 8, ascii len, zero-bytes n, align8/16). */
export function xaBeWasmDataPass1(ins: unknown, pos: unknown, amap: unknown): unknown {
  if ((ins === null)) {
    return cons(pos, amap);
  } else {
    const x = head(ins);
    const op = head(x);
    if ((op === 0n)) {
      return xaBeWasmDataPass1(tail(ins), pos, mapPut(amap, nth(1n, x), pos));
    } else if (((op === 46n) || (op === 47n))) {
      return xaBeWasmDataPass1(tail(ins), al_wrap((pos + 8n)), amap);
    } else if ((op === 48n)) {
      return xaBeWasmDataPass1(tail(ins), al_wrap((pos + al_len(nth(1n, x)))), amap);
    } else if ((op === 49n)) {
      return xaBeWasmDataPass1(tail(ins), al_wrap((pos + nth(1n, x))), amap);
    } else if ((op === 50n)) {
      return xaBeWasmDataPass1(tail(ins), xaBeWasmAlign(pos, 8n), amap);
    } else if ((op === 51n)) {
      return xaBeWasmDataPass1(tail(ins), xaBeWasmAlign(pos, 16n), amap);
    } else {
      throw new Error(("xa-be-wasm: unsupported data IR op " + al_str(op)));
    }
  }
}

/** Pass 2: emit data bytes (reversed) resolving quad-labels to addresses or closure-thunk table slots. */
export function xaBeWasmDataPass2(ins: unknown, pos: unknown, amap: unknown, mc: unknown, acc: unknown): unknown {
  if ((ins === null)) {
    return cons(acc, mc);
  } else {
    const x = head(ins);
    const op = head(x);
    if ((op === 0n)) {
      return xaBeWasmDataPass2(tail(ins), pos, amap, mc, acc);
    } else if ((op === 46n)) {
      return xaBeWasmDataPass2(tail(ins), al_wrap((pos + 8n)), amap, mc, xaObjWasmLe(al_mod(nth(1n, x), 18446744073709551616n), 8n, acc));
    } else if ((op === 47n)) {
      const lbl = nth(1n, x);
      const fnm = xaBeWasmCodeLblName(lbl, mc);
      if ((!(fnm === null))) {
        const sr = xaBeWasmThunkSlot(fnm, mc);
        return xaBeWasmDataPass2(tail(ins), al_wrap((pos + 8n)), amap, tail(sr), xaObjWasmLe(head(sr), 8n, acc));
      } else {
        const a = (amap.get(lbl) ?? null);
        if ((a === null)) {
          throw new Error(("xa-be-wasm: unresolved data label " + al_str(lbl)));
        } else {
          return xaBeWasmDataPass2(tail(ins), al_wrap((pos + 8n)), amap, mc, xaObjWasmLe(a, 8n, acc));
        }
      }
    } else if ((op === 48n)) {
      return xaBeWasmDataPass2(tail(ins), al_wrap((pos + al_len(nth(1n, x)))), amap, mc, xaObjWasmStrBytes(nth(1n, x), 0n, al_len(nth(1n, x)), acc));
    } else if ((op === 49n)) {
      return xaBeWasmDataPass2(tail(ins), al_wrap((pos + nth(1n, x))), amap, mc, xaBeWasmRepeat(0n, nth(1n, x), acc));
    } else if ((op === 50n)) {
      const np = xaBeWasmAlign(pos, 8n);
      return xaBeWasmDataPass2(tail(ins), np, amap, mc, xaBeWasmRepeat(0n, al_wrap((np - pos)), acc));
    } else if ((op === 51n)) {
      const np = xaBeWasmAlign(pos, 16n);
      return xaBeWasmDataPass2(tail(ins), np, amap, mc, xaBeWasmRepeat(0n, al_wrap((np - pos)), acc));
    } else {
      throw new Error(("xa-be-wasm: unsupported data IR op " + al_str(op)));
    }
  }
}

/** Split zero-initialized memory into active segments without exceeding V8's 100,000-segment limit. */
export function xaBeWasmSegments(bs: unknown, pos: unknown): unknown {
  return xaBeWasmSegmentsLoop(bs, pos, null, 0n, 0n, 100000n, null);
}

/**
 * Skip zero runs of 16+ bytes while reserving one segment for the remaining payload.
 * Sixteen pays for the new offset/length header and avoids splitting common qword padding.
 */
export function xaBeWasmSegmentsLoop(bs: unknown, pos: unknown, cur: unknown, curStart: unknown, zrun: unknown, remaining: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return reverse(((cur === null) ? acc : cons([curStart, reverse(xaBeWasmDropN(cur, zrun))], acc)));
  } else if ((head(bs) === 0n)) {
    if ((cur === null)) {
      return xaBeWasmSegmentsLoop(tail(bs), al_wrap((pos + 1n)), null, curStart, 0n, remaining, acc);
    } else if (((remaining > 1n) && (al_wrap((zrun + 1n)) >= 16n))) {
      return xaBeWasmSegmentsLoop(tail(bs), al_wrap((pos + 1n)), null, 0n, 0n, al_wrap((remaining - 1n)), cons([curStart, reverse(xaBeWasmDropN(cur, zrun))], acc));
    } else {
      return xaBeWasmSegmentsLoop(tail(bs), al_wrap((pos + 1n)), cons(0n, cur), curStart, al_wrap((zrun + 1n)), remaining, acc);
    }
  } else {
    if ((cur === null)) {
      return xaBeWasmSegmentsLoop(tail(bs), al_wrap((pos + 1n)), [head(bs)], pos, 0n, remaining, acc);
    } else {
      return xaBeWasmSegmentsLoop(tail(bs), al_wrap((pos + 1n)), cons(head(bs), cur), curStart, 0n, remaining, acc);
    }
  }
}

/** Drop the first n elements of a list. */
export function xaBeWasmDropN(xs: unknown, n: unknown): unknown {
  if (((n <= 0n) || (xs === null))) {
    return xs;
  } else {
    return xaBeWasmDropN(tail(xs), al_wrap((n - 1n)));
  }
}

/**
 * Wasm-specific static cells appended to the data image (lazy CRC32C BSS table, static `t` symbol, allocator heads,
 * tail-call handoff buffer, and the messages of the frameless fatal-error stubs).
 */
export function xaBeWasmOwnData(): unknown {
  return [
    [50n],
    [0n, "rt_wasm_crc32c_init"],
    [46n, 0n],
    [0n, "rt_wasm_crc32c_tab"],
    [49n, 4096n],
    [0n, "rt_wasm_sp_nl"],
    [48n, " \n"],
    [50n],
    [0n, "rt_wasm_static_str_t"],
    [46n, 6160n],
    [46n, 1n],
    [48n, "t"],
    [49n, 7n],
    [0n, "rt_wasm_static_sym_t"],
    [46n, 8216n],
    [46n, 0n],
    [46n, 3928219553431546053n],
    [46n, 0n],
    [50n],
    [0n, "rt_wasm_mm_free"],
    [46n, 0n],
    [0n, "rt_wasm_mm_brk"],
    [46n, 0n],
    [0n, "rt_wasm_ffi_extent"],
    [46n, 0n],
    [0n, "rt_wasm_ffi_free_head"],
    [46n, 0n],
    [0n, "rt_wasm_tail_argv"],
    [49n, 8192n],
    [0n, "rt_wasm_msg_oob"],
    [48n, xaBeWasmMsgOob()],
    [0n, "rt_wasm_msg_stk"],
    [48n, xaBeWasmMsgStk()],
    [0n, "rt_wasm_msg_i64ovf"],
    [48n, xaBeWasmMsgI64ovf()],
    [49n, 1n],
    [50n],
    [0n, "rt_wasm_image_end"]
  ];
}

/** Collect the label set defined by a normalized data IR list. */
export function xaBeWasmDataLbls(ins: unknown, m: unknown): unknown {
  if ((ins === null)) {
    return m;
  } else {
    return xaBeWasmDataLbls(tail(ins), ((head(head(ins)) === 0n) ? mapPut(m, nth(1n, head(ins)), true) : m));
  }
}

/** Register AIR callables, enabling native fixed multi-results only for user code. */
export function xaBeWasmRegAir(fns: unknown, idx: unknown, mc: unknown, userP: unknown): unknown {
  if ((fns === null)) {
    return cons(mc, idx);
  } else {
    const f = head(fns);
    const rets = xaAirFnRets(f);
    const varP = xaAirVHasAttrP(xaAirFnAttrs(f), "var-results");
    const rec = [
      idx,
      xaBeWasmPtypes(xaAirFnParams(f), null),
      rets,
      varP,
      (
        al_truthy(userP)
          ? (
            (!al_truthy(varP))
              ? (
                pairp(tail(rets))
                  ? ((xaListLen(rets) <= 8n) ? xaBeWasmNativeRetsP(xaAirFnBlocks(f), 0n, xaListLen(rets)) : null)
                  : null
              )
              : null
          )
          : null
      )
    ];
    return xaBeWasmRegAir(tail(fns), al_wrap((idx + 1n)), mapPut(mc, "fns", mapPut((mc.get("fns") ?? null), xaAirFnName(f), rec)), userP);
  }
}

/** AIR parameter type names of a parameter list. */
export function xaBeWasmPtypes(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaBeWasmPtypes(tail(ps), cons(xaBeWasmTyname(xaAirVParamType(head(ps))), acc));
  }
}

/** Register named callables with explicit records (name air-params air-rets) at consecutive indices. */
export function xaBeWasmRegNamed(specs: unknown, idx: unknown, mc: unknown): unknown {
  if ((specs === null)) {
    return cons(mc, idx);
  } else {
    const s = head(specs);
    return xaBeWasmRegNamed(tail(specs), al_wrap((idx + 1n)), mapPut(mc, "fns", mapPut((mc.get("fns") ?? null), nth(0n, s), [idx, nth(1n, s), nth(2n, s), null])));
  }
}

/** Label -> AIR name map from a fn-lbl-map (flbl and clbl both resolve to the function). */
export function xaBeWasmLblMap(flm: unknown, ks: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    const h = (flm.get(head(ks)) ?? null);
    return xaBeWasmLblMap(flm, tail(ks), ((h === null) ? m : mapPut(m, nth(0n, h), head(ks))));
  }
}

/** Add identity label entries for a runtime label map (routine name -> label). */
export function xaBeWasmRtLblMap(rlm: unknown, ks: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    const l = (rlm.get(head(ks)) ?? null);
    return xaBeWasmRtLblMap(rlm, tail(ks), (stringp(l) ? mapPut(m, l, head(ks)) : m));
  }
}

/** Extern-c imports: (list import-entries imports-map) with entries (module field pvts rvts). */
export function xaBeWasmExtImports(exts: unknown, idx: unknown, ents: unknown, m: unknown): unknown {
  if ((exts === null)) {
    return [reverse(ents), m, idx];
  } else {
    const d = head(exts);
    const sym_2 = xaFfiExtCSym(d);
    const pvts = xaBeWasmFfiPvts(xaFfiExtParams(d), null);
    const rt = xaFfiExtRet(d);
    const rvt = (al_equal(al_str(rt), "void") ? null : xaBeWasmFfiVt(rt));
    const signed = (al_equal(al_str(rt), "i32") || al_equal(al_str(rt), "int"));
    if ((!((m.get(sym_2) ?? null) === null))) {
      return xaBeWasmExtImports(tail(exts), idx, ents, m);
    } else {
      return xaBeWasmExtImports(tail(exts), al_wrap((idx + 1n)), cons(["env", sym_2, pvts, ((rvt === null) ? null : [rvt])], ents), mapPut(m, sym_2, [idx, pvts, rvt, signed]));
    }
  }
}

/** Intern a function type (params . results) returning (typeidx . mc). */
export function xaBeWasmTypeIdx(pv: unknown, rv: unknown, mc: unknown): unknown {
  const key = formatSexp(cons(pv, rv));
  const hit = ((mc.get("types") ?? null).get(key) ?? null);
  if ((!(hit === null))) {
    return cons(hit, mc);
  } else {
    const k = (mc.get("ntypes") ?? null);
    return cons(
      k,
      (() => {
        const __th_1 = mc;
        const __th_2 = xaBeWasmMput("types", mapPut((mc.get("types") ?? null), key, k), __th_1);
        const __th_3 = xaBeWasmMput("ntypes", al_wrap((k + 1n)), __th_2);
        return xaBeWasmMput("typelist", cons([pv, rv], (mc.get("typelist") ?? null)), __th_3);
      })()
    );
  }
}

/** Build an inverse map `new-idx -> debug-name` for all surviving functions in `remap`. */
export function xaBeWasmNameByNew(names: unknown, i: unknown, remap: unknown, m: unknown): unknown {
  if ((names === null)) {
    return m;
  } else if (((remap.get(i) ?? null) === null)) {
    return xaBeWasmNameByNew(tail(names), al_wrap((i + 1n)), remap, m);
  } else {
    return xaBeWasmNameByNew(tail(names), al_wrap((i + 1n)), remap, mapPut(m, (remap.get(i) ?? null), xaBeWasmDebugName(head(names))));
  }
}

/** Collect debug names in consecutive new-index order `i .. n-1` from `nmap`. */
export function xaBeWasmNamesInOrder(i: unknown, n: unknown, nmap: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaBeWasmNamesInOrder(al_wrap((i + 1n)), n, nmap, cons((nmap.get(i) ?? null), acc));
  }
}

/** Keep the names of the functions that survive xa-obj-wasm-pp-shake in their final (new) index order. */
export function xaBeWasmKeepNames(names: unknown, i: unknown, remap: unknown, acc: unknown): unknown {
  const nmap = xaBeWasmNameByNew(names, i, remap, new Map());
  return xaBeWasmNamesInOrder(0n, al_len(nmap), nmap, null);
}

/**
 * Name-section name of a function: closure-entry thunks (`__thunk_<f>`, one argument-unpacking trampoline per
 * closure-callable function) stay unnamed, since the next stack frame already names their callee.
 */
export function xaBeWasmDebugName(nm: unknown): unknown {
  if ((stringp(nm) && (al_len(nm) > 8n) && al_equal(al_sub(nm, 0n, 8n), "__thunk_"))) {
    return null;
  } else {
    return nm;
  }
}

/** Renumber function export entries (name kind index) through remap. */
export function xaBeWasmRemapExports(es: unknown, remap: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return reverse(acc);
  } else if ((nth(1n, head(es)) === 0n)) {
    return xaBeWasmRemapExports(tail(es), remap, cons([nth(0n, head(es)), 0n, (remap.get(nth(2n, head(es))) ?? null)], acc));
  } else {
    return xaBeWasmRemapExports(tail(es), remap, cons(head(es), acc));
  }
}

/** Renumber a list of function indices through remap. */
export function xaBeWasmRemapIdxs(xs: unknown, remap: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaBeWasmRemapIdxs(tail(xs), remap, cons((remap.get(head(xs)) ?? null), acc));
  }
}

/** Function indices of the function exports (name kind index). */
export function xaBeWasmExportFidxs(es: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return acc;
  } else if ((nth(1n, head(es)) === 0n)) {
    return xaBeWasmExportFidxs(tail(es), cons(nth(2n, head(es)), acc));
  } else {
    return xaBeWasmExportFidxs(tail(es), acc);
  }
}

/** Build thunk records for every allocated closure slot (slot order 1..n). */
export function xaBeWasmThunkRecs(ord: unknown, mc: unknown, acc: unknown): unknown {
  if ((ord === null)) {
    return acc;
  } else {
    const nm = head(ord);
    const locals = (al_truthy(xaBeWasmVariadicP(nm, mc)) ? xaBeWasmGenLocals() : null);
    return xaBeWasmThunkRecs(tail(ord), mc, cons([("__thunk_" + nm), [126n, 127n, 127n], [126n], locals, xaBeWasmThunkBody(nm, mc)], acc));
  }
}

/** Stub records from stub specs (dead stubs with unrooted deps use a placeholder; `xa-be-wasm-verify-live-stubs` fails closed if reachable). */
export function xaBeWasmStubRecs(specs: unknown, mc: unknown, acc: unknown): unknown {
  if ((specs === null)) {
    return reverse(acc);
  } else {
    const s = head(specs);
    const nm = nth(0n, s);
    const b = (
      (xaBeWasmStubMissingDep(nm, mc) === null)
        ? xaBeWasmStubBody(nm, mc)
        : [null, xaObjWasmUnreachable(null)]
    );
    return xaBeWasmStubRecs(tail(specs), mc, cons([nm, nth(3n, s), nth(4n, s), nth(0n, b), nth(1n, b)], acc));
  }
}

/** Export entries for generated helper and entry records. */
export function xaBeWasmExportsFor(names: unknown, idx: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    return xaBeWasmExportsFor(tail(names), al_wrap((idx + 1n)), cons([head(names), 0n, idx], acc));
  }
}

/** Record names of a record list. */
export function xaBeWasmRecNames(recs: unknown, acc: unknown): unknown {
  if ((recs === null)) {
    return reverse(acc);
  } else {
    return xaBeWasmRecNames(tail(recs), cons(nth(0n, head(recs)), acc));
  }
}

/** Entry function choice (xa-cli-main, else main) among compiled user functions. */
export function xaBeWasmEntryName(mc: unknown): unknown {
  if ((!(xaBeWasmFnInfo("xa-cli-main", mc) === null))) {
    return "xa-cli-main";
  } else if ((!(xaBeWasmFnInfo("main", mc) === null))) {
    return "main";
  } else {
    return null;
  }
}

/** Specs (name air-params air-rets) of the generated functions in emission order. */
export function xaBeWasmGenSpecs(libP: unknown, exps: unknown): unknown {
  const base = [["xa_init_program", null, null], ["__wasm_rt_init", null, null]];
  const especs = xaBeWasmExpSpecs(exps, null);
  return xaAppendFast(base, (al_truthy(libP) ? especs : cons(["__wasm_main", null, null], especs)));
}

/** Specs of export-c wrappers. */
export function xaBeWasmExpSpecs(exps: unknown, acc: unknown): unknown {
  if ((exps === null)) {
    return reverse(acc);
  } else {
    return xaBeWasmExpSpecs(tail(exps), cons([("__wasm_exp_" + xaFfiExpCSym(head(exps))), null, null], acc));
  }
}

/** Generate export-c wrapper records. */
export function xaBeWasmGenExports(exps: unknown, mc: unknown, acc: unknown): unknown {
  if ((exps === null)) {
    return reverse(acc);
  } else {
    return xaBeWasmGenExports(tail(exps), mc, cons(xaBeWasmGenExport(head(exps), mc), acc));
  }
}

/** Filter function names to those whose static closure or export-name label is referenced in `ref-lbls`. */
export function xaBeWasmUsedFnclos(names: unknown, mod: unknown, refLbls: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const fname = head(names);
    const frec = tail(xaSbGet(fname, xaCmodXcmfuns(mod)));
    const fid = head(frec);
    const clbl = xaCloLblOf(fid, fname, mod);
    const elbl = xaObjSym("xen_", fid, mod);
    return xaBeWasmUsedFnclos(tail(names), mod, refLbls, (
      ((!((refLbls.get(clbl) ?? null) === null)) || (!((refLbls.get(elbl) ?? null) === null)))
        ? cons(fname, acc)
        : acc
    ));
  }
}

/** Collect every data label referenced by `(47 lbl)` quad-label directives in normalized data IR `ins`. */
export function xaBeWasmCollectDataRefs(ins: unknown, m: unknown): unknown {
  if ((ins === null)) {
    return m;
  } else {
    const x = head(ins);
    return xaBeWasmCollectDataRefs(tail(ins), ((pairp(x) && (head(x) === 47n) && stringp(nth(1n, x))) ? mapPut(m, nth(1n, x), true) : m));
  }
}

/** Filter interned string entries `(sid . sval)` to those whose `xstr_<sid>` label is in `ref-lbls`. */
export function xaBeWasmUsedStrs(strord: unknown, mod: unknown, refLbls: unknown, acc: unknown): unknown {
  if ((strord === null)) {
    return reverse(acc);
  } else {
    const ent = head(strord);
    const lbl = xaObjSym("xstr_", head(ent), mod);
    return xaBeWasmUsedStrs(tail(strord), mod, refLbls, ((!((refLbls.get(lbl) ?? null) === null)) ? cons(ent, acc) : acc));
  }
}

/** Compute least-fixpoint reachability of static closures and interned strings from initial `ref` label set. */
export function xaBeWasmDataRefFix(mod: unknown, funord: unknown, strord: unknown, ref: unknown): unknown {
  const usedClos = xaBeWasmUsedFnclos(funord, mod, ref, null);
  const usedStrs = xaBeWasmUsedStrs(strord, mod, ref, null);
  const ref1 = xaBeWasmCollectDataRefs(xaNormInsts(reverse(xaEmitDataFnclos(usedClos, mod, null))), ref);
  const ref2 = xaBeWasmCollectDataRefs(xaNormInsts(reverse(xaEmitDataStrs(usedStrs, mod, null))), ref1);
  if ((al_len(ref2) > al_len(ref))) {
    return xaBeWasmDataRefFix(mod, funord, strord, ref2);
  } else {
    return cons(usedStrs, usedClos);
  }
}

/**
 * Assemble pooled wasm32 user data: keeps all `xa-export-names-for` entries as roots and computes a fixpoint over
 * all emitted data tables (`d0..d7`, `raw-pooled`, `exports`, `prof`, `fnclos`, `strs`) for referenced strings/closures.
 */
export function xaBeWasmUserDataFor(mod: unknown, refLbls: unknown): unknown {
  const rbigs = reverse(xaCmodXcmbigord(mod));
  const rsyms = reverse(xaCmodXcmsymord(mod));
  const d0 = xaAsm(null, label("xa_user_globals_start"));
  const d1 = xaAsm(d0, label("xa_const_globals_start"));
  const d2 = xaEmitDataBigslots(rbigs, mod, d1);
  const d3 = xaEmitDataQuoslots(reverse(xaCmodXcmquos(mod)), mod, d2);
  const d4 = xaEmitDataSymslots(rsyms, mod, d3);
  const d4b = xaAsm(d4, label("xa_const_globals_end"));
  const d4c = xaAsm(d4b, label("xa_mut_globals_start"));
  const d4d = xaEmitDataGlobs(reverse(xaCmodXcmglobord(mod)), mod, d4c);
  const d4e = xaAsm(d4d, label("xa_mut_globals_end"));
  const d5 = xaAsm(d4e, label("xa_user_globals_end"));
  const d6 = xaEmitDataSymstrs(rsyms, mod, d5);
  const d7 = xaEmitDataBigstrs(rbigs, mod, d6);
  const rawPooled = xaAirPoolRawData(xaCmodXcmdata(mod));
  const allExps = xaExportNamesFor(mod);
  const tailRev = (() => {
    const __th_1 = xaAsm(null, label("xa_exports_table"));
    const __th_2 = xaEmitDataExportsBody(allExps, mod, __th_1);
    const __th_3 = xaEmitExportsTermOnto(__th_2);
    return xaEmitDataProfTable(mod, __th_3);
  })();
  const strord = reverse(xaCmodXcmstrord(mod));
  const funord = xaCmodXcmfunord(mod);
  const picked = (
    (refLbls === null)
      ? cons(strord, funord)
      : (() => {
        const __th_1 = refLbls;
        const __th_2 = xaBeWasmCollectDataRefs(xaNormInsts(reverse(d7)), __th_1);
        const __th_3 = xaBeWasmCollectDataRefs(xaNormInsts(rawPooled), __th_2);
        const __th_4 = xaBeWasmCollectDataRefs(xaNormInsts(reverse(tailRev)), __th_3);
        return xaBeWasmDataRefFix(mod, funord, strord, __th_4);
      })()
  );
  const __th_1 = d7;
  const __th_2 = xaEmitDataStrs(head(picked), mod, __th_1);
  const __th_3 = xaRevPrepend(rawPooled, __th_2);
  const __th_4 = xaEmitDataFnclos(tail(picked), mod, __th_3);
  const __th_5 = xaRevPrepend(reverse(tailRev), __th_4);
  const __th_6 = reverse(__th_5);
  return xaNormInsts(__th_6);
}

/** Keep the public export table for label discovery; emission filters to referenced closures via xa-be-wasm-user-data-for. */
export function xaBeWasmUserData(cmod: unknown): unknown {
  return xaBeWasmUserDataFor(cmod, null);
}

/**
 * Runtime `.data` forms of a wasm32 module: the portable M4b runtime data plus the PAL-only globals (perm slab head,
 * library lifecycle state) that relocatable builds keep out of the static zero-libc table.
 */
export function xaBeWasmRtData(bcloRefs: unknown): unknown {
  return xaAppendFast(xaAirM4bRtDataOpts(bcloRefs, null), xaAirM4bRtDataPal());
}

/** WASI preview1 function imports (module field params results) of a wasm32-wasi module, none for wasm32-web. */
export function xaBeWasmWasiImports(wasi: unknown): unknown {
  if (al_truthy(wasi)) {
    return [
      ["wasi_snapshot_preview1", "fd_write", [127n, 127n, 127n, 127n], [127n]],
      ["wasi_snapshot_preview1", "fd_read", [127n, 127n, 127n, 127n], [127n]],
      ["wasi_snapshot_preview1", "clock_time_get", [127n, 126n, 127n], [127n]],
      ["wasi_snapshot_preview1", "proc_exit", [127n], null]
    ];
  } else {
    return null;
  }
}

/**
 * Verify user AIR before emitting Wasm, honoring `shake-p` (nil for `--no-shake`) and `check-p` (`--verify-ir`).
 * Lowering marks modules with validated extern-c imports privileged for FFI.
 */
/** @caps (!fs-ro !exec !try) */
export function xaBeWasmCompileModOptsV(cmod: unknown, lmod: unknown, topFn: unknown, fnLblMap: unknown, dataMap: unknown, libP: unknown, libPfx: unknown, exps: unknown, exts: unknown, tgtDesc: unknown, nurseryBytes: unknown, shakeP: unknown, checkP: unknown): unknown {
  const ffiPrivP = (pairp(exts) ? xaAirVHasAttrP(xaAirModAttrs(lmod), "privileged") : null);
  const check = xaAirVerifyModOpts(lmod, ffiPrivP);
  const _ = (
    al_truthy(head(check))
      ? true
      : (() => { throw new Error(xaAirDrvJoinErrs(nth(1n, check), "")); })()
  );
  const td = tgtDesc;
  const wasi = xaTgtWasiP(td);
  const hasFfi = (al_bool((!(exps === null))) || al_bool((!(exts === null))));
  const lmod1 = (al_truthy(shakeP) ? xaBeWasmShakeUserLmod(lmod, cmod, topFn, fnLblMap, libP, exps) : lmod);
  const wlPr = xaBeWasmPrepLeafMod(lmod1, exps, td);
  const lmod2 = xaBeWasmSpecF64Mod(xaBeWasmSpecPrintMod(head(wlPr), dataMap), cmod, td);
  const bcloTbl = xaAirRtBcloTable();
  const bcloRefs0 = xaAirRtCollectBcloRefs(lmod2, cmod);
  const bcloFlbls0 = xaBeA64CollectBcloFlbls(bcloRefs0, bcloTbl, null);
  const bcloFlbls1 = (
    al_truthy(xaBeWasmExpsHasTyP(exps, "c-bytes"))
      ? cons("rt_ffi_cbytes_to_val", bcloFlbls0)
      : bcloFlbls0
  );
  const bcloFlbls = (
    al_truthy(xaBeWasmExpsHasTyP(exps, "c-mut-bytes"))
      ? cons("rt_ffi_cmutbytes_to_val", bcloFlbls1)
      : bcloFlbls1
  );
  const caps0 = xaBeWasmAnalyzeCaps(lmod2, dataMap, exps, exts, bcloFlbls);
  const rtChk = xaBeWasmBuildRtChecked(td, lmod2, cmod, dataMap, bcloFlbls, bcloRefs0, exps, exts, caps0, libP);
  const rtBuilt = head(rtChk);
  const mcuOk = tail(rtChk);
  const rfns = nth(0n, rtBuilt);
  const ownFns = nth(1n, rtBuilt);
  const rtDm = nth(2n, rtBuilt);
  const rtLblMap = nth(3n, rtBuilt);
  const rtModData = nth(4n, rtBuilt);
  const caps = nth(5n, rtBuilt);
  const bcloRefs1 = nth(6n, rtBuilt);
  const cmod1 = ((rtModData === null) ? cmod : xaAirPreinternDataLoop(rtModData, cmod));
  const ufns = xaAirModFuncs(lmod2);
  const wasiImps = xaBeWasmWasiImports(wasi);
  const nwi = xaListLen(wasiImps);
  const ei = xaBeWasmExtImports(exts, nwi, null, new Map());
  const imports = xaAppendFast(wasiImps, nth(0n, ei));
  const nimp = nth(2n, ei);
  const mc0 = (() => {
    const __th_1 = new Map();
    const __th_2 = xaBeWasmMput("cmod", cmod1, __th_1);
    const __th_3 = xaBeWasmMput("fns", new Map(), __th_2);
    const __th_4 = xaBeWasmMput("thunks", new Map(), __th_3);
    const __th_5 = xaBeWasmMput("thunk-ord", null, __th_4);
    const __th_6 = xaBeWasmMput("nthunk", 0n, __th_5);
    const __th_7 = xaBeWasmMput("raw-lbls", new Map(), __th_6);
    const __th_8 = xaBeWasmMput("f64-lbls", new Map(), __th_7);
    const __th_9 = xaBeWasmMput("caps", caps, __th_8);
    const __th_10 = xaBeWasmMput("wasi", wasi, __th_9);
    const __th_11 = xaBeWasmMput("lib-p", libP, __th_10);
    const __th_12 = xaBeWasmMput("imports", nth(1n, ei), __th_11);
    const __th_13 = xaBeWasmMput("types", mapPut(mapPut(new Map(), formatSexp(cons([126n, 127n, 127n], [126n])), 0n), formatSexp(cons(null, null)), 1n), __th_12);
    const __th_14 = xaBeWasmMput("ntypes", 2n, __th_13);
    const __th_15 = xaBeWasmMput("typelist", [[null, null], [[126n, 127n, 127n], [126n]]], __th_14);
    const __th_16 = xaBeWasmMput("flm-any", fnLblMap, __th_15);
    const __th_17 = xaBeWasmMput("wo", nth(8n, td), __th_16);
    const __th_18 = xaBeWasmMput("mcu-nogc", mcuOk, __th_17);
    const __th_19 = xaBeWasmMput("wleaf-map", tail(wlPr), __th_18);
    const __th_20 = xaBeWasmMput("par-workers", xaBeWasmReadParWorkers(), __th_19);
    return xaBeWasmMput("nursery", (numberp(nurseryBytes) ? nurseryBytes : 4194304n), __th_20);
  })();
  const mc0b = (
    al_truthy(wasi)
      ? head(xaBeWasmRegNamed([
        ["wasi_fd_write", null, null],
        ["wasi_fd_read", null, null],
        ["wasi_clock_time_get", null, null],
        ["wasi_proc_exit", null, null]
      ], 0n, mc0))
      : mc0
  );
  const allAirFns = xaAppendFast(ufns, xaAppendFast(rfns, ownFns));
  const nogc0 = xaBeWasmNogcSet(allAirFns);
  const mc0c = mapPut(mapPut(mapPut(mapPut(mc0b, "nogc", nogc0), "nogrow", xaBeWasmNogrowSet(allAirFns)), "nat-leaf", xaBeWasmNatLeafSet(allAirFns, nogc0)), "mvn-obs", xaBeWasmMvnObsSet(allAirFns, bcloFlbls, cmod1, fnLblMap, rtLblMap));
  const stubSpecs = xaBeWasmStubSpecs();
  const r0 = xaBeWasmRegNamed(stubSpecs, nimp, mc0c);
  const r1 = xaBeWasmRegAir(ufns, tail(r0), head(r0), true);
  const r2 = xaBeWasmRegAir(rfns, tail(r1), head(r1), null);
  const r3 = xaBeWasmRegAir(ownFns, tail(r2), head(r2), null);
  const gspecs = xaBeWasmGenSpecs(libP, exps);
  const r5 = xaBeWasmRegNamed(gspecs, tail(r3), head(r3));
  const helpersN = 14n;
  const genBase = tail(r3);
  const thunkBase = al_wrap((tail(r5) + helpersN));
  const lbl2 = xaBeWasmRtLblMap(rtLblMap, mapKeys(rtLblMap), xaBeWasmLblMap(fnLblMap, mapKeys(fnLblMap), mapPut(new Map(), "xa_init_program", "xa_init_program")));
  const rtdata0 = xaNormInsts(xaBeWasmRtData(bcloRefs1));
  const dlbls = xaBeWasmDataLbls(xaBeWasmUserData(cmod1), xaBeWasmDataLbls(rtdata0, xaBeWasmDataLbls(xaBeWasmOwnData(), new Map())));
  const dlbls2 = (() => {
    const __th_1 = dlbls;
    const __th_2 = xaBeWasmMput("rt_wasm_scratch_cells", true, __th_1);
    const __th_3 = xaBeWasmMput("rt_wasm_mmap_base", true, __th_2);
    const __th_4 = xaBeWasmMput("rt_wasm_ffi_base", true, __th_3);
    return xaBeWasmMput("rt_wasm_ffi_limit", true, __th_4);
  })();
  const mc1 = (() => {
    const __th_1 = head(r5);
    const __th_2 = xaBeWasmMput("noframe-nat", xaBeWasmNoframeNatSet(allAirFns, nogc0, head(r5)), __th_1);
    const __th_3 = xaBeWasmMput("lbl2name", lbl2, __th_2);
    return xaBeWasmMput("data-lbls", dlbls2, __th_3);
  })();
  const cu = xaBeWasmCompileFnsPar(ufns, dataMap, fnLblMap, null, mc1);
  const cr = xaBeWasmCompileFnsPar(rfns, rtDm, rtLblMap, true, tail(cu));
  const co = xaBeWasmCompileFnsPar(ownFns, rtDm, rtLblMap, true, tail(cr));
  const mc2 = tail(co);
  const stubs = xaBeWasmStubRecs(stubSpecs, mc2, null);
  const gi = xaBeWasmGenInitProgramDiet(topFn, xaAppendFast(head(cu), xaAppendFast(head(cr), head(co))), mc2);
  const mc3 = tail(gi);
  const rti = xaBeWasmGenRtInit(mc3);
  const expRecs = xaBeWasmGenExports(exps, xaBeWasmMput("wleaf-recs", xaBeWasmIndexWleafRecs(head(cu), new Map()), mc3), null);
  const gens = (al_truthy(libP) ? expRecs : cons(xaBeWasmGenMain(xaBeWasmEntryName(mc3), mc3), expRecs));
  const helpers = xaBeWasmGenHelpers(mc3, libPfx);
  const _hn = (
    (xaListLen(helpers) === helpersN)
      ? true
      : (() => { throw new Error(("xa-be-wasm: " + (al_str(xaListLen(helpers)) + " host helper exports, but helpers-n reserves " + al_str(helpersN)))); })()
  );
  const preRecs = xaAppendFast(
    stubs,
    xaAppendFast(
      reverse(head(cu)),
      xaAppendFast(
        reverse(head(cr)),
        xaAppendFast(reverse(head(co)), xaAppendFast([head(gi), rti], xaAppendFast(gens, helpers)))
      )
    )
  );
  const genNames = xaBeWasmRecNames(xaAppendFast(gens, helpers), null);
  const exports0 = cons(["memory", 2n, 0n], xaBeWasmExportsFor(genNames, al_wrap((genBase + 2n)), null));
  const expFidxs = xaBeWasmExportFidxs(exports0, null);
  const rootFidxs = (
    al_truthy(shakeP)
      ? expFidxs
      : xaAppendFast(expFidxs, xaBeWasmIotaFrom(tail(r0), al_wrap((tail(r1) - tail(r0))), null))
  );
  const dl = xaBeWasmLayoutDataShaken(preRecs, nimp, rootFidxs, bcloRefs1, mc3);
  const segs = nth(0n, dl);
  const amap = nth(1n, dl);
  const ffiBase = nth(2n, dl);
  const ffiLimit = nth(3n, dl);
  const mmapBase = nth(4n, dl);
  const mc4 = nth(5n, dl);
  const liveSeen = nth(6n, dl);
  const _vstubs = xaBeWasmVerifyLiveStubs(stubSpecs, liveSeen, mc4);
  const thunks = xaBeWasmThunkRecs((mc4.get("thunk-ord") ?? null), mc4, null);
  const allRecs = xaAppendFast(preRecs, thunks);
  const fin = xaBeWasmFinishFuncsLivePar(allRecs, nimp, thunkBase, liveSeen, amap, mc4);
  const mc5 = nth(1n, fin);
  const impR = xaBeWasmImportTypes(imports, mc5, null);
  const mc6 = tail(impR);
  const imagePages = al_div(mmapBase, 65536n);
  const mplan = xaBeWasmMemPlan(imagePages, wasi, imports, mc6);
  const initPages = nth(0n, mplan);
  const maxPages = nth(1n, mplan);
  const impMem = nth(2n, mplan);
  const nthunk = (mc6.get("nthunk") ?? null);
  const tslots = xaBeWasmIotaFrom(thunkBase, nthunk, null);
  const dbg = xaBeWasmO(mc6, "dbg");
  const shkRoots = xaAppendFast(tslots, rootFidxs);
  const allNms = xaAppendFast(xaBeWasmImportNames(imports, null), nth(2n, fin));
  const shk = (((!(dbg === null)) && al_truthy(xaBeWasmO(mc6, "compact"))) ? xaBeWasmShakeCompactDbg(nth(0n, fin), nimp, shkRoots, allNms) : ((!(dbg === null)) ? xaObjWasmPpShakeDbg(nth(0n, fin), nimp, shkRoots) : (al_truthy(xaBeWasmO(mc6, "compact")) ? xaBeWasmShakeCompact(nth(0n, fin), nimp, shkRoots, allNms) : xaObjWasmPpShake(nth(0n, fin), nimp, shkRoots))));
  const shkFns = head(shk);
  const remap = ((dbg === null) ? tail(shk) : nth(1n, shk));
  const dbgRows = ((dbg === null) ? null : nth(2n, shk));
  const dbgLmaps = ((dbg === null) ? null : nth(3n, shk));
  const exports = xaBeWasmRemapExports(exports0, remap, null);
  const types = xaObjWasmPpTypes(reverse((mc6.get("typelist") ?? null)), head(impR), shkFns);
  const spec = [
    cons(sym("types"), nth(0n, types)),
    cons(sym("imports"), nth(1n, types)),
    cons(sym("funcs"), nth(2n, types)),
    cons(sym("table"), [al_wrap((nthunk + 1n)), al_wrap((nthunk + 1n))]),
    cons(sym("memory"), (al_truthy(impMem) ? null : [initPages, maxPages])),
    cons(sym("mem-import"), (al_truthy(impMem) ? ["env", "memory", initPages, maxPages] : null)),
    cons(
      sym("tags"),
      (al_truthy(xaBeWasmO(mc6, "no-eh")) ? null : [xaBeWasmVoidType(), xaBeWasmVoidType()])
    ),
    cons(sym("globals"), xaBeWasmGlobals(((initPages * 65536n) - 4096n), ffiBase, ffiLimit, mc6)),
    cons(sym("exports"), exports),
    cons(sym("start"), null),
    cons(sym("elems"), ((nthunk === 0n) ? null : [[1n, xaBeWasmRemapIdxs(tslots, remap, null)]])),
    cons(sym("datas"), segs),
    cons(
      sym("names"),
      (al_truthy(xaBeWasmO(mc6, "strip")) ? null : xaBeWasmKeepNames(allNms, 0n, remap, null))
    ),
    cons(
      sym("customs"),
      xaObjWasmDwarfCustoms(
        nth(2n, types),
        allNms,
        dbgRows,
        dbgLmaps,
        nimp,
        tail(r0),
        tail(r1),
        remap,
        dbg,
        cmod,
        (mc6.get("dbg-vmaps") ?? null)
      )
    )
  ];
  const outBytes = xaObjWasmEmit(spec);
  if (al_truthy(checkP)) {
    xaBeWasmVerifyIrMod(ufns, outBytes, mc6);
  }
  return outBytes;
}

/** Compatibility wrapper over `xa-be-wasm-compile-mod-opts-v` with `check-p = nil`. */
/** @caps (!fs-ro !exec !try) */
export function xaBeWasmCompileModOpts(cmod: unknown, lmod: unknown, topFn: unknown, fnLblMap: unknown, dataMap: unknown, libP: unknown, libPfx: unknown, exps: unknown, exts: unknown, tgtDesc: unknown, nurseryBytes: unknown, shakeP: unknown): unknown {
  return xaBeWasmCompileModOptsV(cmod, lmod, topFn, fnLblMap, dataMap, libP, libPfx, exps, exts, tgtDesc, nurseryBytes, shakeP, null);
}

/** Default-shaking wrapper over `xa-be-wasm-compile-mod-opts` for existing callers. */
/** @caps (!fs-ro !exec !try) */
export function xaBeWasmCompileMod(cmod: unknown, lmod: unknown, topFn: unknown, fnLblMap: unknown, dataMap: unknown, libP: unknown, libPfx: unknown, exps: unknown, exts: unknown, tgtDesc: unknown, nurseryBytes: unknown): unknown {
  return xaBeWasmCompileModOpts(cmod, lmod, topFn, fnLblMap, dataMap, libP, libPfx, exps, exts, tgtDesc, nurseryBytes, true);
}

/** Encoder import entries with interned type indices. */
export function xaBeWasmImportTypes(imps: unknown, mc: unknown, acc: unknown): unknown {
  if ((imps === null)) {
    return cons(reverse(acc), mc);
  } else {
    const i = head(imps);
    const tr = xaBeWasmTypeIdx(nth(2n, i), nth(3n, i), mc);
    return xaBeWasmImportTypes(tail(imps), tail(tr), cons([nth(0n, i), nth(1n, i), head(tr)], acc));
  }
}

/** Debug names for imported functions. */
export function xaBeWasmImportNames(imps: unknown, acc: unknown): unknown {
  if ((imps === null)) {
    return reverse(acc);
  } else {
    return xaBeWasmImportNames(tail(imps), cons(("import:" + nth(1n, head(imps))), acc));
  }
}

/** List base, base+1, ..., base+n-1. */
export function xaBeWasmIotaFrom(base: unknown, n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return reverse(acc);
  } else {
    return xaBeWasmIotaFrom(al_wrap((base + 1n)), al_wrap((n - 1n)), cons(base, acc));
  }
}

/** AIR fixture for linear fallthrough, two arms to one block with different arguments, and compact loop dispatch. */
export function xaBeWasmCfgFixture(): unknown {
  return [
    sym("air-module"),
    sym("wasmcfg"),
    [
      sym("func"),
      sym("forward"),
      [[sym("flag"), sym("b1")], [sym("x"), sym("i64")], [sym("y"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [
        sym("block"),
        sym("entry"),
        [[sym("flag"), sym("b1")], [sym("x"), sym("i64")], [sym("y"), sym("i64")]],
        [sym("br"), sym("flag"), [sym("join"), sym("x"), sym("y")], [sym("join"), sym("y"), sym("x")]]
      ],
      [
        sym("block"),
        sym("join"),
        [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
        [sym("jump"), [sym("exit"), sym("a"), sym("b")]]
      ],
      [
        sym("block"),
        sym("exit"),
        [[sym("c"), sym("i64")], [sym("d"), sym("i64")]],
        [sym("="), [sym("r"), sym("i64")], [sym("l.sub"), sym("c"), sym("d")]],
        [sym("ret"), sym("r")]
      ]
    ],
    [
      sym("func"),
      sym("dispatch"),
      [[sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), [sym("effects"), sym("div")], [sym("caps")]],
      [
        sym("block"),
        sym("entry"),
        [[sym("n"), sym("i64")]],
        [sym("="), [sym("negative"), sym("b1")], [sym("l.lt"), sym("n"), [sym("i"), 0n]]],
        [sym("br"), sym("negative"), [sym("special"), sym("n")], [sym("prefix"), sym("n")]]
      ],
      [
        sym("block"),
        sym("prefix"),
        [[sym("normal"), sym("i64")]],
        [sym("jump"), [sym("head"), sym("normal"), [sym("i"), 7n], [sym("i"), 3n]]]
      ],
      [
        sym("block"),
        sym("special"),
        [[sym("neg"), sym("i64")]],
        [sym("jump"), [sym("head"), sym("neg"), [sym("i"), 9n], [sym("i"), 3n]]]
      ],
      [
        sym("block"),
        sym("head"),
        [[sym("left"), sym("i64")], [sym("x"), sym("i64")], [sym("y"), sym("i64")]],
        [sym("="), [sym("ready"), sym("b1")], [sym("l.le"), sym("left"), [sym("i"), 0n]]],
        [
          sym("br"),
          sym("ready"),
          [sym("exit"), sym("x"), sym("y")],
          [sym("dec"), sym("left"), sym("x"), sym("y")]
        ]
      ],
      [
        sym("block"),
        sym("dec"),
        [[sym("remain"), sym("i64")], [sym("a"), sym("i64")], [sym("b"), sym("i64")]],
        [
          sym("switch"),
          sym("remain"),
          [[sym("i"), 1n], [sym("one"), sym("a"), sym("b")]],
          [sym("default"), [sym("again"), sym("remain"), sym("a"), sym("b")]]
        ]
      ],
      [
        sym("block"),
        sym("one"),
        [[sym("u"), sym("i64")], [sym("v"), sym("i64")]],
        [sym("jump"), [sym("exit"), sym("u"), sym("v")]]
      ],
      [
        sym("block"),
        sym("again"),
        [[sym("k"), sym("i64")], [sym("p"), sym("i64")], [sym("q"), sym("i64")]],
        [sym("="), [sym("less"), sym("i64")], [sym("l.sub"), sym("k"), [sym("i"), 1n]]],
        [sym("jump"), [sym("head"), sym("less"), sym("q"), sym("p")]]
      ],
      [
        sym("block"),
        sym("exit"),
        [[sym("c"), sym("i64")], [sym("d"), sym("i64")]],
        [sym("="), [sym("r"), sym("i64")], [sym("l.sub"), sym("c"), sym("d")]],
        [sym("ret"), sym("r")]
      ]
    ],
    [
      sym("func"),
      sym("entry_loop"),
      [[sym("n"), sym("i64")], [sym("s"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), [sym("effects"), sym("div")], [sym("caps")]],
      [
        sym("block"),
        sym("entry"),
        [[sym("n"), sym("i64")], [sym("s"), sym("i64")]],
        [sym("="), [sym("ready"), sym("b1")], [sym("l.le"), sym("n"), [sym("i"), 0n]]],
        [sym("br"), sym("ready"), [sym("exit"), sym("s")], [sym("step"), sym("n"), sym("s")]]
      ],
      [
        sym("block"),
        sym("step"),
        [[sym("k"), sym("i64")], [sym("a"), sym("i64")]],
        [sym("="), [sym("less"), sym("i64")], [sym("l.sub"), sym("k"), [sym("i"), 1n]]],
        [sym("="), [sym("sum"), sym("i64")], [sym("l.add"), sym("a"), sym("k")]],
        [sym("jump"), [sym("entry"), sym("less"), sym("sum")]]
      ],
      [sym("block"), sym("exit"), [[sym("r"), sym("i64")]], [sym("ret"), sym("r")]]
    ]
  ];
}

/** Lower a verified nonallocating fixture and check how many structured labels and dispatch cases it needs. */
export function xaBeWasmOptFixtureFn(fn: unknown, typeI: unknown, expectLabels: unknown, expectDispatch: unknown): unknown {
  const mc = mapPut(new Map(), "nogc", new Map());
  const fx_2 = xaBeWasmMkFx(fn, null, null, null, mc);
  const r = xaBeWasmEmitBody(fn, fx_2, mc);
  const pv = xaBeWasmParamVts(xaAirFnParams(fn), null);
  const pp = xaObjWasmPpBody(reverse(head(r)), xaListLen(pv), reverse((fx_2.get("ltypes") ?? null)), [126n], 0n);
  if ((al_eq((fx_2.get("nlabels") ?? null), expectLabels) &&
    al_equal((fx_2.get("dispatch-depths") ?? null), expectDispatch))) {
    return [typeI, nth(2n, pp), xaObjWasmPpFix(nth(0n, pp), new Map(), nth(3n, pp), null)];
  } else {
    throw new Error(("wasm cfg fixture: incorrect label plan for " + xaAirFnName(fn)));
  }
}

/** Check zero runs below and at the split threshold, plus direct execution of structured edges in the engine. */
export function xaBeWasmOptFixtureBytes(): unknown {
  const parsed = xaAirParseMod(xaBeWasmCfgFixture());
  const m = (al_truthy(xaAirErrP(parsed)) ? (() => { throw new Error(tail(parsed)); })() : tail(parsed));
  const check = xaAirVerifyModOpts(m, true);
  const fs = (
    al_truthy(head(check))
      ? xaAirModFuncs(m)
      : (() => { throw new Error(xaAirDrvJoinErrs(nth(1n, check), "")); })()
  );
  const short = cons(5n, xaBeWasmRepeat(0n, 15n, [9n]));
  const data = [0n, 0n];
  const long = xaAppendFast(short, xaBeWasmRepeat(0n, 16n, [7n]));
  const bs = xaAppendFast(data, xaAppendFast(long, [0n, 0n, 0n]));
  const segments = xaBeWasmSegments(bs, 4096n);
  const limited = xaBeWasmSegmentsLoop(bs, 4096n, null, 0n, 0n, 1n, null);
  if ((!(al_equal(segments, [[4098n, short], [4131n, [7n]]]) && al_equal(limited, [[4098n, long]])))) {
    throw new Error("wasm zero-run fixture: unexpected segment offsets, bytes or count");
  } else {
    return xaObjWasmEmit(
      [
        cons(sym("types"), [[[127n, 126n, 126n], [126n]], [[126n], [126n]], [[126n, 126n], [126n]]]),
        cons(
          sym("funcs"),
          [
            xaBeWasmOptFixtureFn(nth(0n, fs), 0n, 0n, null),
            xaBeWasmOptFixtureFn(nth(1n, fs), 1n, 5n, null),
            xaBeWasmOptFixtureFn(nth(2n, fs), 2n, 1n, null)
          ]
        ),
        cons(sym("memory"), [1n, 1n]),
        cons(sym("datas"), segments),
        cons(sym("globals"), xaBeWasmGlobals(61440n, 0n, 0n, new Map())),
        cons(
          sym("exports"),
          [["forward", 0n, 0n], ["dispatch", 0n, 1n], ["entry_loop", 0n, 2n], ["memory", 2n, 0n]]
        )
      ]
    );
  }
}

/** Write the optimizer fixture from the test driver, which validates and runs it in a Wasm engine. */
/** @caps (!io !fs) */
export function xaBeWasmOptSelftestCli(): unknown {
  const av = xaObjCliAfterDd(sysArgv());
  xaObjWriteFile(head(av), xaBeWasmOptFixtureBytes());
  return 0n;
}

/** The six 128-bit lane shapes of the SIMD128 fixture, in slot-group order. */
export function xaBeWasmSimdFxTys(): unknown {
  return [
    [sym("vec"), sym("i8"), 16n],
    [sym("vec"), sym("i16"), 8n],
    [sym("vec"), sym("i32"), 4n],
    [sym("vec"), sym("i64"), 2n],
    [sym("vec"), sym("f32"), 4n],
    [sym("vec"), sym("f64"), 2n]
  ];
}

/** Fixture SSA name `<pfx><t>_<k>` for type group t and item k. */
export function xaBeWasmSimdFxNm(pfx: unknown, t: unknown, k: unknown): unknown {
  return stringToSymbol((pfx + (al_str(t) + ("_" + al_str(k)))));
}

/** Store a scalar fixture result r of element type ety in slot (integers sign-extended to i64 first). */
export function xaBeWasmSimdFxSstore(r: unknown, ety: unknown, t: unknown, k: unknown, slot: unknown, acc: unknown): unknown {
  if ((al_equal(ety, "f32") || al_equal(ety, "f64"))) {
    return cons(
      [
        sym("l.store"),
        [sym("type"), stringToSymbol(ety)],
        sym("po"),
        [sym("i"), al_wrap((16n * slot))],
        r
      ],
      acc
    );
  } else {
    const x = xaBeWasmSimdFxNm("x", t, k);
    const __th_1 = acc;
    const __th_2 = cons([sym("="), [x, sym("i64")], [sym("l.sext"), [sym("type"), sym("i64")], r]], __th_1);
    return cons(
      [sym("l.store"), [sym("type"), sym("i64")], sym("po"), [sym("i"), al_wrap((16n * slot))], x],
      __th_2
    );
  }
}

/** Binary ops of one lane shape (slots 16t .. 16t+9), then fma (16t+10, integer lanes or host-fma float lanes). */
export function xaBeWasmSimdFxBins(t: unknown, vty: unknown, ops: unknown, k: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    const f = xaBeWasmSimdFxNm("r", t, k);
    const a = xaBeWasmSimdFxNm("a", t, 0n);
    const __th_1 = acc;
    const __th_2 = cons(
      [sym("="), [f, vty], [sym("v.fma"), a, xaBeWasmSimdFxNm("a", t, 1n), xaBeWasmSimdFxNm("a", t, 2n)]],
      __th_1
    );
    return cons(
      [
        sym("v.store"),
        [sym("type"), vty],
        sym("po"),
        [sym("i"), al_wrap((16n * al_wrap((al_wrap((16n * t)) + k))))],
        f
      ],
      __th_2
    );
  } else {
    const r = xaBeWasmSimdFxNm("r", t, k);
    return xaBeWasmSimdFxBins(t, vty, tail(ops), al_wrap((k + 1n)), (() => {
      const __th_1 = acc;
      const __th_2 = cons(
        [sym("="), [r, vty], [head(ops), xaBeWasmSimdFxNm("a", t, 0n), xaBeWasmSimdFxNm("a", t, 1n)]],
        __th_1
      );
      return cons(
        [
          sym("v.store"),
          [sym("type"), vty],
          sym("po"),
          [sym("i"), al_wrap((16n * al_wrap((al_wrap((16n * t)) + k))))],
          r
        ],
        __th_2
      );
    })());
  }
}

/**
 * Lane-shape group t: loads, binary ops and fma, movemask (16t+11), reduce add/min/max (16t+12..14) and the last
 * lane's extract (16t+15).
 */
export function xaBeWasmSimdFxGroup(t: unknown, vty: unknown, acc: unknown): unknown {
  const ety = al_str(nth(1n, vty));
  const ty = [sym("type"), vty];
  const a = xaBeWasmSimdFxNm("a", t, 0n);
  const a0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("="), [a, vty], [sym("v.load"), ty, sym("pa"), [sym("i"), 0n]]], __th_1);
    const __th_3 = cons(
      [sym("="), [xaBeWasmSimdFxNm("a", t, 1n), vty], [sym("v.load"), ty, sym("pa"), [sym("i"), 16n]]],
      __th_2
    );
    return cons(
      [sym("="), [xaBeWasmSimdFxNm("a", t, 2n), vty], [sym("v.load"), ty, sym("pa"), [sym("i"), 32n]]],
      __th_3
    );
  })();
  const a1 = xaBeWasmSimdFxBins(t, vty, [
    sym("v.add"),
    sym("v.sub"),
    sym("v.mul"),
    sym("v.min"),
    sym("v.max"),
    sym("v.cmpeq"),
    sym("v.cmpgt"),
    sym("v.and"),
    sym("v.or"),
    sym("v.xor")
  ], 0n, a0);
  const m = xaBeWasmSimdFxNm("m", t, 0n);
  const a2 = (() => {
    const __th_1 = a1;
    const __th_2 = cons([sym("="), [m, sym("i64")], [sym("v.movemask"), ty, a]], __th_1);
    return cons(
      [
        sym("l.store"),
        [sym("type"), sym("i64")],
        sym("po"),
        [sym("i"), al_wrap((16n * al_wrap((al_wrap((16n * t)) + 11n))))],
        m
      ],
      __th_2
    );
  })();
  const a3 = xaBeWasmSimdFxReds(t, vty, a, [sym("add"), sym("min"), sym("max")], 12n, a2);
  const e = xaBeWasmSimdFxNm("e", t, 0n);
  const a4 = cons(
    [
      sym("="),
      [e, nth(1n, vty)],
      [sym("v.extract"), [sym("type"), nth(1n, vty)], a, [sym("i"), al_wrap((nth(2n, vty) - 1n))]]
    ],
    a3
  );
  return xaBeWasmSimdFxSstore(e, ety, t, 99n, al_wrap((al_wrap((16n * t)) + 15n)), a4);
}

/** v.reduce of vector a with each reduction in rops, results in consecutive slots from 16t + k. */
export function xaBeWasmSimdFxReds(t: unknown, vty: unknown, a: unknown, rops: unknown, k: unknown, acc: unknown): unknown {
  if ((rops === null)) {
    return acc;
  } else {
    const r = xaBeWasmSimdFxNm("q", t, k);
    return xaBeWasmSimdFxReds(t, vty, a, tail(rops), al_wrap((k + 1n)), xaBeWasmSimdFxSstore(r, al_str(nth(1n, vty)), t, k, ((k < 20n) ? al_wrap((al_wrap((16n * t)) + k)) : al_wrap((96n + k))), cons(
      [sym("="), [r, nth(1n, vty)], [sym("v.reduce"), [sym("sym"), head(rops)], [sym("type"), vty], a]],
      acc
    )));
  }
}

/**
 * Slots 96..: broadcast of a loaded scalar (96+t) and of an immediate (102+t), the two widenings (110, 111) and
 * integer reduce mul/and/or/xor plus float reduce mul (k 20.. maps to slot 96 + k).
 */
export function xaBeWasmSimdFxMisc(tys: unknown, t: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    const __th_1 = acc;
    const __th_2 = xaBeWasmSimdFxWiden(2n, 3n, 110n, __th_1);
    return xaBeWasmSimdFxWiden(4n, 5n, 111n, __th_2);
  } else {
    const vty = head(tys);
    const ety = nth(1n, vty);
    const fl = (al_eq(ety, sym("f32")) || al_eq(ety, sym("f64")));
    const s = xaBeWasmSimdFxNm("s", t, 0n);
    const b = xaBeWasmSimdFxNm("b", t, 0n);
    const c = xaBeWasmSimdFxNm("b", t, 1n);
    const sty = (al_truthy(fl) ? ety : sym("i64"));
    const __th_1 = (() => {
      const __th_1 = acc;
      const __th_2 = cons([sym("="), [s, sty], [sym("l.load"), [sym("type"), sty], sym("pa"), [sym("i"), 0n]]], __th_1);
      const __th_3 = cons([sym("="), [b, vty], [sym("v.broadcast"), [sym("type"), vty], s]], __th_2);
      const __th_4 = cons(
        [sym("v.store"), [sym("type"), vty], sym("po"), [sym("i"), al_wrap((16n * al_wrap((96n + t))))], b],
        __th_3
      );
      const __th_5 = cons(
        [
          sym("="),
          [c, vty],
          [sym("v.broadcast"), [sym("type"), vty], (al_truthy(fl) ? [sym("f"), 3n] : [sym("i"), -5n])]
        ],
        __th_4
      );
      return cons(
        [sym("v.store"), [sym("type"), vty], sym("po"), [sym("i"), al_wrap((16n * al_wrap((102n + t))))], c],
        __th_5
      );
    })();
    const __th_2 = xaBeWasmSimdFxReds(t, vty, xaBeWasmSimdFxNm("a", t, 0n), (al_truthy(fl) ? [sym("mul")] : [sym("mul"), sym("and"), sym("or"), sym("xor")]), al_wrap((20n + al_wrap((4n * t)))), __th_1);
    return xaBeWasmSimdFxMisc(tail(tys), al_wrap((t + 1n)), __th_2);
  }
}

/** v.widen of group ts's vector a into group td's lane shape, stored in slot. */
export function xaBeWasmSimdFxWiden(ts: unknown, td: unknown, slot: unknown, acc: unknown): unknown {
  const w = xaBeWasmSimdFxNm("w", ts, 0n);
  const vty = nth(td, xaBeWasmSimdFxTys());
  const __th_1 = acc;
  const __th_2 = cons(
    [sym("="), [w, vty], [sym("v.widen"), [sym("type"), vty], xaBeWasmSimdFxNm("a", ts, 0n)]],
    __th_1
  );
  return cons([sym("v.store"), [sym("type"), vty], sym("po"), [sym("i"), al_wrap((16n * slot))], w], __th_2);
}

/** Walk the six lane-shape groups for xa-be-wasm-simd-fixture. */
export function xaBeWasmSimdFxGroups(tys: unknown, t: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    return acc;
  } else {
    return xaBeWasmSimdFxGroups(tail(tys), al_wrap((t + 1n)), xaBeWasmSimdFxGroup(t, head(tys), acc));
  }
}

/** Distinct source/destination offsets expose wrong address folding on either SIMD memory instruction. */
export function xaBeWasmSimdCopyCases(): unknown {
  return [
    [sym("simd_copy"), 16n, 32n],
    [sym("simd_copy_zero"), 0n, 16n],
    [sym("simd_copy_neg"), -16n, 0n],
    [sym("simd_copy_wide"), 4097n, 4113n],
    [sym("simd_copy_limit"), 4096n, 4112n]
  ];
}

/** Emit one checked copy per offset pair, including both immediate fallback paths. */
export function xaBeWasmSimdCopyFns(cases: unknown, acc: unknown): unknown {
  if ((cases === null)) {
    return reverse(acc);
  } else {
    const c = head(cases);
    return xaBeWasmSimdCopyFns(tail(cases), cons(
      [
        sym("func"),
        head(c),
        [[sym("base"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), [sym("effects"), sym("read"), sym("write")]],
        [
          sym("block"),
          sym("entry"),
          [[sym("base"), sym("i64")]],
          [sym("="), [sym("ptr"), sym("ptr")], [sym("l.i64.to.ptr"), sym("base")]],
          [
            sym("="),
            [sym("x"), [sym("vec"), sym("i32"), 4n]],
            [sym("v.load"), [sym("type"), [sym("vec"), sym("i32"), 4n]], sym("ptr"), [sym("i"), nth(1n, c)]]
          ],
          [
            sym("v.store"),
            [sym("type"), [sym("vec"), sym("i32"), 4n]],
            sym("ptr"),
            [sym("i"), nth(2n, c)],
            sym("x")
          ],
          [sym("ret"), [sym("i"), 1n]]
        ]
      ],
      acc
    ));
  }
}

/** Return the wrapped product on success or 1 on overflow (not a multiple of 8). */
export function xaBeWasmSimdFxMul8(): unknown {
  return [
    sym("func"),
    sym("mul8_overflow"),
    [[sym("x"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [
      sym("block"),
      sym("entry"),
      [[sym("x"), sym("i64")]],
      [
        sym("="),
        [[sym("p"), sym("i64")], [sym("ov"), sym("b1")]],
        [sym("l.mul.ovf"), sym("x"), [sym("i"), 8n]]
      ],
      [sym("br"), sym("ov"), sym("overflow"), sym("ok")]
    ],
    [sym("block"), sym("overflow"), null, [sym("ret"), [sym("i"), 1n]]],
    [sym("block"), sym("ok"), null, [sym("ret"), sym("p")]]
  ];
}

/** The SIMD128 fixture covers every lowered v.* op plus checked copies at the memarg folding boundaries. */
export function xaBeWasmSimdFixture(): unknown {
  const pre = [
    [sym("="), [sym("pa"), sym("ptr")], [sym("l.i64.to.ptr"), [sym("i"), 4096n]]],
    [sym("="), [sym("po"), sym("ptr")], [sym("l.i64.to.ptr"), [sym("i"), 8192n]]]
  ];
  const body = xaBeWasmSimdFxMisc(xaBeWasmSimdFxTys(), 0n, xaBeWasmSimdFxGroups(xaBeWasmSimdFxTys(), 0n, reverse(pre)));
  return cons(
    sym("air-module"),
    cons(
      sym("wasmsimd"),
      cons(
        [sym("attrs"), sym("privileged")],
        cons(
          [
            sym("func"),
            sym("simd_run"),
            null,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), [sym("effects"), sym("read"), sym("write")]],
            append([sym("block"), sym("entry"), null], reverse(cons([sym("ret"), [sym("i"), 0n]], body)))
          ],
          append(xaBeWasmSimdCopyFns(xaBeWasmSimdCopyCases(), null), [xaBeWasmSimdFxMul8()])
        )
      )
    )
  );
}

/** Encode a fixture function with an identity map for its calls into the shared check stub or host. */
export function xaBeWasmSimdFn(fn: unknown, ty: unknown, np: unknown, mc: unknown): unknown {
  const fx_2 = xaBeWasmMkFx(fn, null, null, null, mc);
  const r = xaBeWasmEmitBody(fn, fx_2, mc);
  const pp = xaObjWasmPpBody(reverse(head(r)), np, reverse((fx_2.get("ltypes") ?? null)), [126n], 0n);
  return [
    ty,
    nth(2n, pp),
    xaObjWasmPpFix(nth(0n, pp), xaObjWasmPpImpMap(0n, 4n, new Map()), nth(3n, pp), null)
  ];
}

/** Append the copies and signed-overflow probe with matching export indices after the SIMD op matrix. */
export function xaBeWasmSimdCopyEncode(fs: unknown, cases: unknown, i: unknown, mc: unknown, bodies: unknown, exports: unknown): unknown {
  if ((cases === null)) {
    return cons(
      reverse(cons(xaBeWasmSimdFn(head(fs), 4n, 1n, mc), bodies)),
      reverse(cons(["mul8_overflow", 0n, i], exports))
    );
  } else {
    return xaBeWasmSimdCopyEncode(tail(fs), tail(cases), al_wrap((i + 1n)), mc, cons(xaBeWasmSimdFn(head(fs), 4n, 1n, mc), bodies), cons([al_str(head(head(cases))), 0n, i], exports));
  }
}

/**
 * Lower the SIMD128 opcode fixture with host.trap and separate f64/f32 signatures of host.fma.
 * These host stubs exercise lane assembly, not the precision of the production soft helpers.
 */
export function xaBeWasmSimdFixtureBytes(): unknown {
  const parsed = xaAirParseMod(xaBeWasmSimdFixture());
  const m = (al_truthy(xaAirErrP(parsed)) ? (() => { throw new Error(tail(parsed)); })() : tail(parsed));
  const check = xaAirVerifyModOpts(m, true);
  const fs = (
    al_truthy(head(check))
      ? xaAirModFuncs(m)
      : (() => { throw new Error(xaAirDrvJoinErrs(nth(1n, check), "")); })()
  );
  const infos = mapPut(mapPut(mapPut(mapPut(new Map(), "rt_fma_soft_f64", [1n]), "rt_fma_soft_f32", [2n]), "rt_wasm_oob_trap", [0n]), "__wasm_chk16_off", [3n]);
  const mc = mapPut(mapPut(new Map(), "nogc", new Map()), "fns", infos);
  const chk = nth(1n, xaBeWasmStubBody("__wasm_chk16_off", mc));
  const copies = xaBeWasmSimdCopyEncode(tail(fs), xaBeWasmSimdCopyCases(), 5n, mc, [xaBeWasmSimdFn(head(fs), 0n, 0n, mc), [3n, null, reverse(chk)]], [["simd_run", 0n, 4n], ["memory", 2n, 0n]]);
  return xaObjWasmEmit(
    [
      cons(
        sym("types"),
        [
          [null, [126n]],
          [[124n, 124n, 124n], [124n]],
          [null, null],
          [[126n, 126n], [127n]],
          [[126n], [126n]],
          [[125n, 125n, 125n], [125n]]
        ]
      ),
      cons(sym("imports"), [["host", "trap", 2n], ["host", "fma", 1n], ["host", "fma", 5n]]),
      cons(sym("funcs"), head(copies)),
      cons(sym("memory"), [1n, 1n]),
      cons(sym("globals"), xaBeWasmGlobals(61440n, 0n, 0n, new Map())),
      cons(sym("exports"), tail(copies))
    ]
  );
}

/** Write the SIMD128 fixture from the test driver (`--call xa-be-wasm-simd-selftest-cli -- OUT.wasm`). */
/** @caps (!io !fs) */
export function xaBeWasmSimdSelftestCli(): unknown {
  const av = xaObjCliAfterDd(sysArgv());
  xaObjWriteFile(head(av), xaBeWasmSimdFixtureBytes());
  return 0n;
}

/** Mutable i64 global declaration with constant initial value v. */
export function xaBeWasmG64(v: unknown): unknown {
  return [126n, true, reverse(xaObjWasmI64Const(v, null))];
}

/** Mutable i32 global declaration with constant initial value v. */
export function xaBeWasmG32(v: unknown): unknown {
  return [127n, true, reverse(xaObjWasmI32Const(v, null))];
}

/** Global declarations (indices match xa-be-wasm-g-*). */
export function xaBeWasmGlobals(memlim: unknown, ffiBase: unknown, ffiLimit: unknown, mc: unknown): unknown {
  return [
    xaBeWasmG64(0n),
    xaBeWasmG64(0n),
    xaBeWasmG64(0n),
    xaBeWasmG64(xaBeWasmShadowHi(mc)),
    xaBeWasmG64(0n),
    xaBeWasmG32(0n),
    xaBeWasmG64(0n),
    xaBeWasmG64(0n),
    xaBeWasmG64(0n),
    xaBeWasmG64(0n),
    xaBeWasmG64(0n),
    xaBeWasmG64(0n),
    xaBeWasmG64(0n),
    xaBeWasmG64(memlim),
    xaBeWasmG32(0n),
    xaBeWasmG64(ffiBase),
    xaBeWasmG64(ffiLimit),
    xaBeWasmG32(0n),
    xaBeWasmG64(0n),
    xaBeWasmG32(0n),
    xaBeWasmG64(0n),
    xaBeWasmG64((memlim - 1n)),
    xaBeWasmG64((memlim - 2n)),
    xaBeWasmG64((memlim - 4n)),
    xaBeWasmG64((memlim - 8n)),
    xaBeWasmG64((memlim - 16n)),
    xaBeWasmG32(0n),
    xaBeWasmG64(0n)
  ];
}

