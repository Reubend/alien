// [Alien pure view (ts) | 21 fns, 0 structs | 7 effectful]
// effects: sys-exec=1, xa-jit-call=1, spawn=1, pmap=1, io=5
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_eq = (a: any, b: any): any => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Finish pure dispatch with scalar floats, persistent vectors, aliases, and foreign-operation diagnostics. */
// local
function xaeDispatchPureTail(bname: unknown, argVals: unknown, genv: unknown): unknown {
  switch (bname) {
    case sym("f64"):
    {
      return xaeBF64(argVals, genv);
    }
    case sym("f64->int"):
    {
      return xaeBF64ToInt(argVals, genv);
    }
    case sym("f64->str"):
    {
      return xaeBF64ToStr(argVals, genv);
    }
    case sym("f64p"):
    {
      return xaeBF64p(argVals, genv);
    }
    case sym("f64+"):
    {
      return xaeBF64Add(argVals, genv);
    }
    case sym("f64-"):
    {
      return xaeBF64Sub(argVals, genv);
    }
    case sym("f64*"):
    {
      return xaeBF64Mul(argVals, genv);
    }
    case sym("f64/"):
    {
      return xaeBF64Div(argVals, genv);
    }
    case sym("f64sqrt"):
    {
      return xaeBF64sqrt(argVals, genv);
    }
    case sym("f64-floor"):
    {
      return xaeBF64Floor(argVals, genv);
    }
    case sym("f64-ceil"):
    {
      return xaeBF64Ceil(argVals, genv);
    }
    case sym("f64-trunc"):
    {
      return xaeBF64Trunc(argVals, genv);
    }
    case sym("f64-fma"):
    {
      return xaeBF64Fma(argVals, genv);
    }
    case sym("f32-fma"):
    {
      return xaeBF32Fma(argVals, genv);
    }
    case sym("f16-bits->f32"):
    {
      return xaeBF16Widen(argVals, genv);
    }
    case sym("f32->f16-bits"):
    {
      return xaeBF16Narrow(argVals, genv);
    }
    case sym("f64<"):
    {
      return xaeBF64Lt(argVals, genv);
    }
    case sym("f64>"):
    {
      return xaeBF64Gt(argVals, genv);
    }
    case sym("f64="):
    {
      return xaeBF64Eq(argVals, genv);
    }
    case sym("pvec-empty"):
    {
      return xaeBPvecEmpty(argVals, genv);
    }
    case sym("pvecp"):
    {
      return xaeBPvecp(argVals, genv);
    }
    case sym("pvec-len"):
    {
      return xaeBPvecLen(argVals, genv);
    }
    case sym("pvec-ref"):
    {
      return xaeBPvecRef(argVals, genv);
    }
    case sym("pvec-set"):
    {
      return xaeBPvecSet(argVals, genv);
    }
    case sym("pvec-push"):
    {
      return xaeBPvecPush(argVals, genv);
    }
    case sym("xa-pvec-ok-p"):
    {
      return xaeBXaPvecOkP(argVals, genv);
    }
    case sym("xa-pvec-len"):
    {
      return xaeBXaPvecLen(argVals, genv);
    }
    case sym("xa-pvec-ref"):
    {
      return xaeBXaPvecRef(argVals, genv);
    }
    case sym("map"):
    {
      return xaeBMap(argVals, genv);
    }
    case sym("len"):
    {
      return xaeBLen(argVals, genv);
    }
    case sym("at"):
    {
      return xaeBAt(argVals, genv);
    }
    case sym("put"):
    {
      return xaeBPut(argVals, genv);
    }
    case sym("str"):
    {
      return xaeBStr(argVals, genv);
    }
    case sym("sym"):
    {
      return xaeBSym(argVals, genv);
    }
    case sym("int"):
    {
      return xaeBInt(argVals, genv);
    }
    case sym("cat"):
    {
      return xaeBStringAppend(argVals, genv);
    }
    case sym("sub"):
    {
      return xaeBSubstring(argVals, genv);
    }
    case sym("byte"):
    {
      return xaeBByte(argVals, genv);
    }
    case sym("get"):
    {
      return xaeBMapGet(argVals, genv);
    }
    case sym("has"):
    {
      return xaeBMapHas(argVals, genv);
    }
    case sym("del"):
    {
      return xaeBMapDel(argVals, genv);
    }
    case sym("map-get-or"):
    {
      return xaeBMapGetOr(argVals, genv);
    }
    case sym("get-or"):
    {
      return xaeBMapGetOr(argVals, genv);
    }
    case sym("vec-get-or"):
    {
      return xaeBVecGetOr(argVals, genv);
    }
    case sym("pvec-get-or"):
    {
      return xaeBPvecGetOr(argVals, genv);
    }
    case sym("list-head-or"):
    {
      return xaeBListHeadOr(argVals, genv);
    }
    case sym("try-parse-lisp"):
    {
      return xaeBTryParseLisp(argVals, genv);
    }
    case sym("xa-std-parse-lisp-try"):
    {
      return xaeBXaStdParseLispTry(argVals, genv);
    }
    case sym("futurep"):
    {
      return xaeBFuturep(argVals, genv);
    }
    case sym("vec-append"):
    case sym("vec-push"):
    case sym("vec-sub"):
    case sym("vec-take"):
    case sym("vec-drop"):
    case sym("vec-tail"):
    {
      return xaeT21Dispatch(bname, argVals, genv);
    }
    case sym("ffi-null-ptr"):
    {
      xaeArity0(argVals, "ffi-null-ptr");
      return 0n;
    }
    case sym("ffi-ptr-null?"):
    {
      const p = xaeExpectInt(xaeArity1(argVals, "ffi-ptr-null?"), "ffi-ptr-null?");
      return al_bool((p === 0n));
    }
    case sym("ffi-ptr-add"):
    case sym("ffi-read-bytes"):
    case sym("ffi-write-bytes"):
    case sym("ffi-read-str"):
    case sym("ffi-read-cstr"):
    case sym("ffi-read-i64"):
    case sym("ffi-read-i64-fx"):
    case sym("ffi-write-i64"):
    case sym("ffi-read-i32"):
    case sym("ffi-read-u32"):
    case sym("ffi-write-i32"):
    case sym("ffi-read-f64"):
    case sym("ffi-write-f64"):
    case sym("ffi-read-f32"):
    case sym("ffi-write-f32"):
    case sym("ffi-read-u32-be"):
    case sym("ffi-write-u32-be"):
    case sym("ffi-read-u64-be"):
    case sym("ffi-write-u64-be"):
    case sym("ffi-find-json-special"):
    case sym("ffi-skip-json-ws"):
    case sym("ffi-read-u8"):
    case sym("ffi-write-u8"):
    case sym("ffi-memcpy"):
    case sym("ffi-memset"):
    case sym("ffi-span-eq"):
    case sym("ffi-memeq"):
    case sym("ffi-copy-at"):
    case sym("ffi-scan-copy-json-str"):
    case sym("ffi-parse-i64-to"):
    case sym("ffi-parse-f64-to"):
    case sym("ffi-read-leb128-to"):
    case sym("ffi-read-zigzag-to"):
    case sym("ffi-read-zigzag-array"):
    case sym("ffi-write-leb128"):
    case sym("ffi-write-zigzag"):
    case sym("ffi-write-zigzag-from"):
    case sym("ffi-write-zigzag-array"):
    case sym("ffi-write-i64-dec"):
    case sym("ffi-read-f64-vec"):
    case sym("ffi-read-f64-vec-into!"):
    case sym("ffi-write-f64-vec"):
    case sym("ffi-read-i64-vec"):
    case sym("ffi-write-i64-vec"):
    case sym("ffi-f64-dot-ptr"):
    case sym("ffi-f64-dot-norm-ptr"):
    case sym("ffi-alloc-buf"):
    case sym("ffi-free-buf"):
    case sym("ffi-state-get"):
    case sym("ffi-state-set"):
    case sym("ffi-secret-alloc"):
    case sym("ffi-zeroize!"):
    case sym("secret-slot-from-ffi"):
    case sym("ffi-aes128-gcm-seal"):
    case sym("ffi-aes128-gcm-open"):
    case sym("ffi-aes256-gcm-seal"):
    case sym("ffi-aes256-gcm-open"):
    case sym("ffi-chacha20-poly1305-seal"):
    case sym("ffi-chacha20-poly1305-open"):
    case sym("ffi-sha256"):
    case sym("ffi-hmac-sha256"):
    {
      return xaeRaise(("FFI error: cannot execute foreign memory builtin '" + al_str(bname) + "' in alien-eval interpreter (compile with --out-obj)"));
    }
    case sym("sys-fd-read-ptr"):
    case sym("sys-fd-read-exact-ptr"):
    case sym("sys-fd-write-ptr"):
    case sym("sys-fd-read-bytes"):
    case sym("sys-fd-write-bytes"):
    {
      return xaeRaise(("IO error: cannot execute raw-fd I/O builtin '" + al_str(bname) + "' in alien-eval interpreter (compile with --out-obj)"));
    }
    default:
    {
      return xaeDispatchWord(bname, argVals, genv);
    }
  }
}

/** Dispatch fixnum, byte, slice, map, and packed vector operations before the remaining pure builtins. */
export function xaeDispatchPure2(bname: unknown, argVals: unknown, genv: unknown): unknown {
  switch (bname) {
    case sym("fx+"):
    {
      return xaeBFxAdd(argVals, genv);
    }
    case sym("fx-"):
    {
      return xaeBFxSub(argVals, genv);
    }
    case sym("fx*"):
    {
      return xaeBFxMul(argVals, genv);
    }
    case sym("fx/"):
    {
      return xaeBFxDiv(argVals, genv);
    }
    case sym("fxmod"):
    {
      return xaeBFxMod(argVals, genv);
    }
    case sym("fx<"):
    {
      return xaeBFxLt(argVals, genv);
    }
    case sym("fx>"):
    {
      return xaeBFxGt(argVals, genv);
    }
    case sym("fx<="):
    {
      return xaeBFxLe(argVals, genv);
    }
    case sym("fx>="):
    {
      return xaeBFxGe(argVals, genv);
    }
    case sym("fx="):
    {
      return xaeBFxEq(argVals, genv);
    }
    case sym("fxand"):
    {
      return xaeBFxand(argVals, genv);
    }
    case sym("fxor"):
    {
      return xaeBFxor(argVals, genv);
    }
    case sym("fxxor"):
    {
      return xaeBFxxor(argVals, genv);
    }
    case sym("fxshl"):
    {
      return xaeBFxshl(argVals, genv);
    }
    case sym("fxshr"):
    {
      return xaeBFxshr(argVals, genv);
    }
    case sym("bytes-skip-ws"):
    {
      return xaeBBytesSkipWs(argVals, genv);
    }
    case sym("bytes-scan-atom"):
    {
      return xaeBBytesScanAtom(argVals, genv);
    }
    case sym("bytes-find-byte"):
    {
      return xaeBBytesFindByte(argVals, genv);
    }
    case sym("bytes-find-non-ascii"):
    {
      return xaeBBytesFindNonAscii(argVals, genv);
    }
    case sym("bytes-find-html-special"):
    {
      return xaeBBytesFindHtmlSpecial(argVals, genv);
    }
    case sym("bytes-find-byte-in"):
    {
      return xaeBBoundedScan(argVals, "bytes-find-byte-in", sym("find"));
    }
    case sym("bytes-find-json-special"):
    {
      return xaeBBoundedScan(argVals, "bytes-find-json-special", sym("special"));
    }
    case sym("bytes-skip-json-ws"):
    {
      return xaeBBoundedScan(argVals, "bytes-skip-json-ws", sym("ws"));
    }
    case sym("bytes-span-eq"):
    {
      return xaeBStringEqAt(argVals, genv);
    }
    case sym("strbuf-new"):
    {
      return xaeBStrbufNew(argVals, genv);
    }
    case sym("strbufp"):
    {
      return xaeBStrbufp(argVals, genv);
    }
    case sym("strbuf-len"):
    {
      return xaeBStrbufLen(argVals, genv);
    }
    case sym("strbuf-push-byte!"):
    {
      return xaeBStrbufPushByte(argVals, genv);
    }
    case sym("strbuf-push-str!"):
    {
      return xaeBStrbufPushStr(argVals, genv);
    }
    case sym("strbuf-push-slice!"):
    {
      return xaeBStrbufPushSlice(argVals, genv);
    }
    case sym("strbuf-push-backref!"):
    {
      return xaeBStrbufPushBackref(argVals, genv);
    }
    case sym("strbuf-push-i64!"):
    {
      return xaeBStrbufPushI64(argVals, genv);
    }
    case sym("strbuf-to-str"):
    {
      return xaeBStrbufToStr(argVals, genv);
    }
    case sym("strbuf-clear!"):
    {
      return xaeBStrbufClear(argVals, genv);
    }
    case sym("bytes-i64-at"):
    {
      return xaeBBytesI64At(argVals, genv);
    }
    case sym("slice"):
    {
      return xaeBSlice(argVals, genv);
    }
    case sym("slicep"):
    {
      return xaeBSlicep(argVals, genv);
    }
    case sym("slice-len"):
    {
      return xaeBSliceLen(argVals, genv);
    }
    case sym("slice-ref"):
    {
      return xaeBSliceRef(argVals, genv);
    }
    case sym("slice-to-string"):
    {
      return xaeBSliceToString(argVals, genv);
    }
    case sym("slice-to-symbol"):
    {
      return xaeBSliceToSymbol(argVals, genv);
    }
    case sym("slice-eq"):
    {
      return xaeBSliceEq(argVals, genv);
    }
    case sym("map-from-pairs"):
    {
      return xaeBMapFromPairs(argVals, genv);
    }
    case sym("map-merge"):
    {
      return xaeBMapMerge(argVals, genv);
    }
    case sym("f64-vec-from-list"):
    {
      return xaeBF64VecFromList(argVals, genv);
    }
    case sym("f64-vec-len"):
    {
      return xaeBF64VecLen(argVals, genv);
    }
    case sym("f64-vec-ref"):
    {
      return xaeBF64VecRef(argVals, genv);
    }
    case sym("f64-vec-set"):
    {
      return xaeBF64VecSet(argVals, genv);
    }
    case sym("f64-vec-dot"):
    {
      return xaeBF64VecDot(argVals, genv);
    }
    case sym("f64-vec-add"):
    {
      return xaeBF64VecAdd(argVals, genv);
    }
    case sym("f64-vec-mul"):
    {
      return xaeBF64VecMul(argVals, genv);
    }
    case sym("f64-vec-scale"):
    {
      return xaeBF64VecScale(argVals, genv);
    }
    case sym("f64-vec-sum"):
    {
      return xaeBF64VecSum(argVals, genv);
    }
    case sym("f64-vecp"):
    {
      return xaeBF64Vecp(argVals, genv);
    }
    case sym("f64-vec-axpy"):
    {
      return xaeBF64VecAxpy(argVals, genv);
    }
    case sym("i64-vec-make"):
    {
      return xaeBI64VecMake(argVals, genv);
    }
    case sym("i64-vec-from-list"):
    {
      return xaeBI64VecFromList(argVals, genv);
    }
    case sym("i64-vec-len"):
    {
      return xaeBI64VecLen(argVals, genv);
    }
    case sym("i64-vec-ref"):
    {
      return xaeBI64VecRef(argVals, genv);
    }
    case sym("i64-vec-set"):
    {
      return xaeBI64VecSet(argVals, genv);
    }
    case sym("i64-vec-sum"):
    {
      return xaeBI64VecSum(argVals, genv);
    }
    case sym("i64-vecp"):
    {
      return xaeBI64Vecp(argVals, genv);
    }
    case sym("f32-vec-make"):
    {
      return xaeBF32VecMake(argVals, genv);
    }
    case sym("f32-vec-from-list"):
    {
      return xaeBF32VecFromList(argVals, genv);
    }
    case sym("f32-vecp"):
    {
      return xaeBF32Vecp(argVals, genv);
    }
    case sym("f32-vec-len"):
    {
      return xaeBF32VecLen(argVals, genv);
    }
    case sym("f32-vec-ref"):
    {
      return xaeBF32VecRef(argVals, genv);
    }
    case sym("f32-vec-set"):
    {
      return xaeBF32VecSet(argVals, genv);
    }
    case sym("f32-vec-dot"):
    {
      return xaeBF32VecDot(argVals, genv);
    }
    case sym("f32-vec-add"):
    {
      return xaeBF32VecAdd(argVals, genv);
    }
    case sym("f32-vec-scale"):
    {
      return xaeBF32VecScale(argVals, genv);
    }
    case sym("f32-vec-sum"):
    {
      return xaeBF32VecSum(argVals, genv);
    }
    case sym("i32-vec-make"):
    {
      return xaeBI32VecMake(argVals, genv);
    }
    case sym("i32-vec-from-list"):
    {
      return xaeBI32VecFromList(argVals, genv);
    }
    case sym("i32-vecp"):
    {
      return xaeBI32Vecp(argVals, genv);
    }
    case sym("i32-vec-len"):
    {
      return xaeBI32VecLen(argVals, genv);
    }
    case sym("i32-vec-ref"):
    {
      return xaeBI32VecRef(argVals, genv);
    }
    case sym("i32-vec-set"):
    {
      return xaeBI32VecSet(argVals, genv);
    }
    case sym("i32-vec-add"):
    {
      return xaeBI32VecAdd(argVals, genv);
    }
    case sym("i32-vec-dot"):
    {
      return xaeBI32VecDot(argVals, genv);
    }
    case sym("i32-vec-sum"):
    {
      return xaeBI32VecSum(argVals, genv);
    }
    case sym("u8-vec-make"):
    {
      return xaeBU8VecMake(argVals, genv);
    }
    case sym("u8-vec-from-list"):
    {
      return xaeBU8VecFromList(argVals, genv);
    }
    case sym("u8-vecp"):
    {
      return xaeBU8Vecp(argVals, genv);
    }
    case sym("u8-vec-len"):
    {
      return xaeBU8VecLen(argVals, genv);
    }
    case sym("u8-vec-ref"):
    {
      return xaeBU8VecRef(argVals, genv);
    }
    case sym("u8-vec-set"):
    {
      return xaeBU8VecSet(argVals, genv);
    }
    case sym("u8-vec-copy-str"):
    {
      return xaeBU8VecCopyStr(argVals, genv);
    }
    case sym("u8-vec-copy-str-2d"):
    {
      return xaeBU8VecCopyStr2d(argVals, genv);
    }
    case sym("u8-vec-blit-2d"):
    {
      return xaeBU8VecBlit2d(argVals, genv);
    }
    case sym("u8-vec-find"):
    {
      return xaeBU8VecFind(argVals, genv);
    }
    case sym("u8-vec-sum"):
    {
      return xaeBU8VecSum(argVals, genv);
    }
    default:
    {
      return xaeDispatchPureTail(bname, argVals, genv);
    }
  }
}

/** First-stage pure builtin case dispatcher covering pairs, arithmetic, strings, vecs, maps, bytes, and formatting. */
export function xaeDispatchPure1(bname: unknown, argVals: unknown, genv: unknown): unknown {
  switch (bname) {
    case sym("cons"):
    {
      return xaeBCons(argVals, genv);
    }
    case sym("car"):
    {
      return xaeBCar(argVals, genv);
    }
    case sym("cdr"):
    {
      return xaeBCdr(argVals, genv);
    }
    case sym("cadr"):
    {
      return xaeBCadr(argVals, genv);
    }
    case sym("cddr"):
    {
      return xaeBCddr(argVals, genv);
    }
    case sym("caar"):
    {
      return xaeBCaar(argVals, genv);
    }
    case sym("cdar"):
    {
      return xaeBCdar(argVals, genv);
    }
    case sym("list"):
    {
      return xaeBList(argVals, genv);
    }
    case sym("null"):
    {
      return xaeBNull(argVals, genv);
    }
    case sym("not"):
    {
      return xaeBNot(argVals, genv);
    }
    case sym("pairp"):
    {
      return xaeBPairp(argVals, genv);
    }
    case sym("symbolp"):
    {
      return xaeBSymbolp(argVals, genv);
    }
    case sym("stringp"):
    {
      return xaeBStringp(argVals, genv);
    }
    case sym("numberp"):
    case sym("integerp"):
    {
      return xaeBNumberp(argVals, genv);
    }
    case sym("fixnump"):
    {
      return xaeBFixnump(argVals, genv);
    }
    case sym("functionp"):
    {
      return xaeBFunctionp(argVals, genv);
    }
    case sym("eq"):
    {
      return xaeBEq(argVals, genv);
    }
    case sym("equal"):
    {
      return xaeBEqual(argVals, genv);
    }
    case sym("append"):
    {
      return xaeBAppend(argVals, genv);
    }
    case sym("reverse"):
    {
      return xaeBReverse(argVals, genv);
    }
    case sym("length"):
    {
      return xaeBLength(argVals, genv);
    }
    case sym("nth"):
    {
      return xaeBNth(argVals, genv);
    }
    case sym("elt"):
    {
      return xaeBElt(argVals, genv);
    }
    case sym("assoc"):
    {
      return xaeBAssoc(argVals, genv);
    }
    case sym("member"):
    {
      return xaeBMember(argVals, genv);
    }
    case sym("+"):
    {
      return xaeBAdd(argVals, genv);
    }
    case sym("-"):
    {
      return xaeBSub(argVals, genv);
    }
    case sym("*"):
    {
      return xaeBMul(argVals, genv);
    }
    case sym("/"):
    {
      return xaeBDiv(argVals, genv);
    }
    case sym("mod"):
    {
      return xaeBMod(argVals, genv);
    }
    case sym("<"):
    {
      return xaeBLt(argVals, genv);
    }
    case sym(">"):
    {
      return xaeBGt(argVals, genv);
    }
    case sym("<="):
    {
      return xaeBLe(argVals, genv);
    }
    case sym(">="):
    {
      return xaeBGe(argVals, genv);
    }
    case sym("="):
    {
      return xaeBNumEq(argVals, genv);
    }
    case sym("string-length"):
    {
      return xaeBStringLength(argVals, genv);
    }
    case sym("string-ref"):
    {
      return xaeBStringRef(argVals, genv);
    }
    case sym("substring"):
    {
      return xaeBSubstring(argVals, genv);
    }
    case sym("string-append"):
    {
      return xaeBStringAppend(argVals, genv);
    }
    case sym("string-downcase"):
    {
      return xaeBStringDowncase(argVals, genv);
    }
    case sym("sha256"):
    {
      return xaeBSha256(argVals, genv);
    }
    case sym("hmac-sha256"):
    {
      return xaeBHmacSha256(argVals, genv);
    }
    case sym("bytes-sha256-slice"):
    {
      return xaeBBytesSha256Slice(argVals, genv);
    }
    case sym("char-code"):
    {
      return xaeBCharCode(argVals, genv);
    }
    case sym("string-to-symbol"):
    {
      return xaeBStringToSymbol(argVals, genv);
    }
    case sym("symbol-to-string"):
    {
      return xaeBSymbolToString(argVals, genv);
    }
    case sym("string-to-number"):
    {
      return xaeBStringToNumber(argVals, genv);
    }
    case sym("number-to-string"):
    {
      return xaeBNumberToString(argVals, genv);
    }
    case sym("format-sexp"):
    {
      return xaeBFormatSexp(argVals, genv);
    }
    case sym("format-program"):
    {
      return xaeBFormatProgram(argVals, genv);
    }
    case sym("parse-lisp"):
    {
      return xaeBParseLisp(argVals, genv);
    }
    case sym("error"):
    {
      return xaeBError(argVals, genv);
    }
    case sym("vec"):
    {
      return xaeBVec(argVals, genv);
    }
    case sym("vec-ref"):
    {
      return xaeBVecRef(argVals, genv);
    }
    case sym("vec-set"):
    {
      return xaeBVecSet(argVals, genv);
    }
    case sym("vec-len"):
    {
      return xaeBVecLen(argVals, genv);
    }
    case sym("vecp"):
    {
      return xaeBVecp(argVals, genv);
    }
    case sym("plain-vec-p"):
    {
      return xaePlainVecP(head(argVals));
    }
    case sym("raw-f64-struct-p"):
    {
      const v = head(argVals);
      const nf = head(tail(argVals));
      const tag = nth(2n, argVals);
      return (
        al_truthy(xaeRawStructP(v))
          ? (
            al_eq(xaeRawStructRkind(v), sym("raw-f64"))
              ? (() => {
                const iv = xaeRawStructInner(v);
                return (al_bool((al_len(iv) === al_wrap((nf + 1n)))) && al_eq(al_at(iv, 0n), tag));
              })()
              : null
          )
          : null
      );
    }
    case sym("raw-i64-struct-p"):
    {
      const v = head(argVals);
      const nf = head(tail(argVals));
      const tag = nth(2n, argVals);
      return (
        al_truthy(xaeRawStructP(v))
          ? (
            al_eq(xaeRawStructRkind(v), sym("raw-i64"))
              ? (() => {
                const iv = xaeRawStructInner(v);
                return (al_bool((al_len(iv) === al_wrap((nf + 1n)))) && al_eq(al_at(iv, 0n), tag));
              })()
              : null
          )
          : null
      );
    }
    case sym("make-map"):
    {
      return xaeBMakeMap(argVals, genv);
    }
    case sym("map-get"):
    {
      return xaeBMapGet(argVals, genv);
    }
    case sym("map-put"):
    {
      return xaeBMapPut(argVals, genv);
    }
    case sym("map-del"):
    {
      return xaeBMapDel(argVals, genv);
    }
    case sym("map-has"):
    {
      return xaeBMapHas(argVals, genv);
    }
    case sym("map-len"):
    {
      return xaeBMapLen(argVals, genv);
    }
    case sym("map-keys"):
    {
      return xaeBMapKeys(argVals, genv);
    }
    case sym("mapp"):
    {
      return xaeBMapp(argVals, genv);
    }
    case sym("bytes-byte"):
    {
      return xaeBBytesByte(argVals, genv);
    }
    case sym("bytes-u32"):
    {
      return xaeBBytesU32(argVals, genv);
    }
    case sym("bytes-u64"):
    {
      return xaeBBytesU64(argVals, genv);
    }
    case sym("bytes-concat"):
    {
      return xaeBBytesConcat(argVals, genv);
    }
    case sym("bytes-patch-u32"):
    {
      return xaeBBytesPatchU32(argVals, genv);
    }
    case sym("bytes-u32-at"):
    {
      return xaeBBytesU32At(argVals, genv);
    }
    case sym("bytes-u64-at"):
    {
      return xaeBBytesU64At(argVals, genv);
    }
    case sym("char-code-at"):
    {
      return xaeBCharCodeAt(argVals, genv);
    }
    case sym("string-eq-at"):
    {
      return xaeBStringEqAt(argVals, genv);
    }
    case sym("string-find"):
    {
      return xaeBStringFind(argVals, genv);
    }
    case sym("string-join"):
    {
      return xaeBStringJoin(argVals, genv);
    }
    case sym("pidp"):
    {
      return xaeBPidp(argVals, genv);
    }
    default:
    {
      return xaeDispatchPure2(bname, argVals, genv);
    }
  }
}

/** Unwraps a host-guarded leaf builtin result #(ok #(xae-ok-sentinel v ng)) or unwinds evaluator/host errors cleanly. */
export function xaeUnwrapGuardMv(tr: unknown): unknown {
  if ((vecp(tr) && al_eq(al_at(tr, 0n), sym("ok")))) {
    const res = al_at(tr, 1n);
    if ((vecp(res) && (al_len(res) === 3n) && al_eq(al_at(res, 0n), xaeOkSentinel))) {
      return [al_at(res, 1n), al_at(res, 2n)];
    } else {
      throw res;
    }
  } else {
    return xaeRaiseNonl(al_at(tr, 1n));
  }
}

/** Dispatches leaf effectful and host-throwing builtins returning (values result new-genv) for guarded execution. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeDispatchLeaf(bname: unknown, argVals: unknown, genv: unknown): unknown {
  switch (bname) {
    case sym("read-file"):
    {
      return [xaeBReadFile(argVals, genv), genv];
    }
    case sym("mmap-file"):
    {
      return [xaeBReadFile(argVals, genv), genv];
    }
    case sym("write-file"):
    {
      return [xaeBWriteFile(argVals, genv), genv];
    }
    case sym("write-stdout"):
    {
      return [xaeBWriteStdout(argVals, genv), genv];
    }
    case sym("append-file"):
    {
      return [xaeBAppendFile(argVals, genv), genv];
    }
    case sym("read-line"):
    {
      return [xaeBReadLine(argVals, genv), genv];
    }
    case sym("bytes-write-file"):
    {
      return [xaeBBytesWriteFile(argVals, genv), genv];
    }
    case sym("spawn"):
    {
      return [xaeBSpawn(argVals, genv), genv];
    }
    case sym("make-pid"):
    {
      return [xaeBMakePid(argVals, genv), genv];
    }
    case sym("send"):
    {
      return [xaeBSend(argVals, genv), genv];
    }
    case sym("recv"):
    {
      return xaeBRecv(argVals, genv);
    }
    case sym("recv-timeout"):
    {
      return xaeBRecvTimeout(argVals, genv);
    }
    case sym("monitor"):
    {
      return [xaeBMonitor(argVals, genv), genv];
    }
    case sym("node-listen"):
    {
      return xaeBNodeListen(argVals, genv);
    }
    case sym("node-connect"):
    {
      return xaeBNodeConnect(argVals, genv);
    }
    case sym("sys-stat"):
    {
      return [xaeBSysStat(argVals, genv), genv];
    }
    case sym("sys-lstat"):
    {
      return [xaeBSysLstat(argVals, genv), genv];
    }
    case sym("sys-readlink"):
    {
      return [xaeBSysReadlink(argVals, genv), genv];
    }
    case sym("sys-getcwd"):
    {
      return [xaeBSysGetcwd(argVals, genv), genv];
    }
    case sym("sys-mkdir"):
    {
      return [xaeBSysMkdir(argVals, genv), genv];
    }
    case sym("sys-rename"):
    {
      return [xaeBSysRename(argVals, genv), genv];
    }
    case sym("sys-unlink"):
    {
      return [xaeBSysUnlink(argVals, genv), genv];
    }
    case sym("sys-readdir"):
    {
      return [xaeBSysReaddir(argVals, genv), genv];
    }
    case sym("sys-exec"):
    {
      return [xaeBSysExec(argVals, genv), genv];
    }
    case sym("proc-spawn"):
    {
      return [xaeBProcSpawn(argVals, genv), genv];
    }
    case sym("proc-write"):
    {
      return [xaeBProcWrite(argVals, genv), genv];
    }
    case sym("proc-read-line"):
    {
      return [xaeBProcReadLine(argVals, genv), genv];
    }
    case sym("proc-wait"):
    {
      return [xaeBProcWait(argVals, genv), genv];
    }
    default:
    {
      return [xaeDispatchPure1(bname, argVals, genv), genv];
    }
  }
}

/** Preserve native builder errors, translating the host representation of interpreter-only wrapper values. */
// local
/** @caps !try */
function xaeDispatchStrbuf(bname: string, args: readonly unknown[], genv: unknown): unknown {
  const r = xaTry(
    (() => {
      try {
        return [xaeOkSentinel, xaeDispatchPure1(bname, args, genv), genv];
      } catch (_rv) {
        return _rv;
      }
    })
  );
  const prefix = "strbuf: expected builder, got ";
  if ((al_eq(al_at(r, 0n), sym("err")) && al_truthy(xaeStrPfxP(al_at(r, 1n), prefix)))) {
    return xaeRaiseNonl((prefix + xaeTypeName(head(args)) + "\n"));
  } else {
    return xaeUnwrapGuardMv(r);
  }
}

/**
 * Top-level builtin dispatcher guarding leaf effectful and host-throwing builtins with xa-try while keeping recursion
 * unclamped. An effectful builtin first checks the running function's capability context (`xae-caps-check`).
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeDispatchBuiltin(bname: unknown, argVals: unknown, genv: unknown): unknown {
  xaeCapsCheck(bname, argVals, genv);
  return xaeDispatchBuiltinGo(bname, argVals, genv);
}

/** Builtin dispatch proper, after the capability check. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeDispatchBuiltinGo(bname: unknown, argVals: unknown, genv: unknown): unknown {
  switch (bname) {
    case sym("funcall"):
    {
      return xaeBFuncall(argVals, genv);
    }
    case sym("apply"):
    {
      return xaeBApply(argVals, genv);
    }
    case sym("cli-args"):
    {
      return [xaeBCliArgs(argVals, genv), genv];
    }
    case sym("print"):
    {
      return [xaeBPrint(argVals, genv), genv];
    }
    case sym("print-err"):
    {
      return [xaeBPrintErr(argVals, genv), genv];
    }
    case sym("self"):
    {
      return [xaeBSelf(argVals, genv), genv];
    }
    case sym("sys-argv"):
    {
      return [xaeBSysArgv(argVals, genv), genv];
    }
    case sym("sys-time-ns"):
    {
      return [xaeBSysTimeNs(argVals, genv), genv];
    }
    case sym("sys-wall-seconds"):
    {
      return [xaeBSysWallSeconds(argVals, genv), genv];
    }
    case sym("xa-jit-call"):
    {
      return [xaeBXaJitCall(argVals, genv), (al_eq(al_at(genv, 17n), sym("plain-maps")) ? mapPut(genv, 17n, null) : genv)];
    }
    case sym("pmap"):
    {
      return xaeBPmap(argVals, genv);
    }
    case sym("xa-try"):
    {
      const [v, ng] = xaeBXaTry(argVals, genv);
      return [v, xaeGenvWithCaps(ng, xaeGenvCaps(genv))];
    }
    case sym("pmap-vec"):
    {
      return xaeBPmapVec(argVals, genv);
    }
    case sym("pfold"):
    {
      return xaeBPfold(argVals, genv);
    }
    case sym("map-fold"):
    {
      return xaeBMapFold(argVals, genv);
    }
    case sym("force"):
    {
      return xaeBForce(argVals, genv);
    }
    case sym("strbuf-new"):
    case sym("strbuf-len"):
    case sym("strbuf-push-byte!"):
    case sym("strbuf-push-str!"):
    case sym("strbuf-push-slice!"):
    case sym("strbuf-push-i64!"):
    case sym("strbuf-push-backref!"):
    case sym("strbuf-to-str"):
    case sym("strbuf-clear!"):
    case sym("strbuf-push-u16!"):
    case sym("strbuf-push-u32!"):
    case sym("strbuf-push-u56!"):
    case sym("strbuf-push-u64!"):
    case sym("strbuf-push-f64!"):
    case sym("strbuf-push-f32!"):
    {
      return xaeDispatchStrbuf(bname, argVals, genv);
    }
    case sym("read-file"):
    case sym("mmap-file"):
    case sym("write-file"):
    case sym("write-stdout"):
    case sym("append-file"):
    case sym("read-line"):
    case sym("bytes-write-file"):
    case sym("spawn"):
    case sym("make-pid"):
    case sym("send"):
    case sym("recv"):
    case sym("recv-timeout"):
    case sym("monitor"):
    case sym("node-listen"):
    case sym("node-connect"):
    case sym("sys-stat"):
    case sym("sys-lstat"):
    case sym("sys-readlink"):
    case sym("sys-getcwd"):
    case sym("sys-mkdir"):
    case sym("sys-rename"):
    case sym("sys-unlink"):
    case sym("sys-readdir"):
    case sym("sys-exec"):
    case sym("proc-spawn"):
    case sym("proc-write"):
    case sym("proc-read-line"):
    case sym("proc-wait"):
    case sym("f64"):
    case sym("f64->int"):
    case sym("int"):
    case sym("string-to-number"):
    case sym("f64->str"):
    case sym("f64sqrt"):
    case sym("f64-floor"):
    case sym("f64-ceil"):
    case sym("f64-trunc"):
    case sym("f64-fma"):
    case sym("f32-fma"):
    case sym("f16-bits->f32"):
    case sym("f32->f16-bits"):
    case sym("f64-vec-from-list"):
    case sym("f64-vec-dot"):
    case sym("f64-vec-add"):
    case sym("f64-vec-mul"):
    case sym("f64-vec-scale"):
    case sym("f64-vec-axpy"):
    case sym("i64-vec-make"):
    case sym("i64-vec-from-list"):
    case sym("i64-vec-sum"):
    case sym("f32-vec-make"):
    case sym("f32-vec-from-list"):
    case sym("f32-vec-dot"):
    case sym("f32-vec-add"):
    case sym("f32-vec-scale"):
    case sym("i32-vec-make"):
    case sym("i32-vec-from-list"):
    case sym("i32-vec-sum"):
    case sym("u8-vec-make"):
    case sym("u8-vec-from-list"):
    case sym("u8-vec-sum"):
    case sym("bytes-byte"):
    case sym("bytes-u32"):
    case sym("bytes-u64"):
    case sym("bytes-concat"):
    case sym("bytes-patch-u32"):
    case sym("bytes-u32-at"):
    case sym("bytes-u64-at"):
    case sym("bytes-i64-at"):
    case sym("bytes-xxh32"):
    case sym("bytes-xxh64"):
    case sym("bytes-xxh64-low"):
    case sym("f64-vec-make"):
    case sym("vec-make"):
    case sym("f64->bits"):
    case sym("bits->f64"):
    case sym("i64-popcnt"):
    case sym("i64-ctz"):
    case sym("i64-clz"):
    case sym("crc32-ieee-str"):
    case sym("crc32-ieee-u8-vec"):
    case sym("adler32-update"):
    case sym("adler32-combine"):
    case sym("u8-vec-u16-at"):
    case sym("u8-vec-u32-at"):
    case sym("u8-vec-u56-at"):
    case sym("u8-vec-set-u16"):
    case sym("u8-vec-set-u32"):
    case sym("u8-vec-set-u56"):
    case sym("u8-vec-copy"):
    case sym("u8-vec-fill"):
    case sym("u8-vec-eq-range"):
    case sym("u64"):
    case sym("u64->i64"):
    case sym("u64-not"):
    case sym("u64-bswap"):
    case sym("u64+"):
    case sym("u64-"):
    case sym("u64*"):
    case sym("u64-mulhi"):
    case sym("u64-div"):
    case sym("u64-rem"):
    case sym("u64-add-carry"):
    case sym("u64-sub-borrow"):
    case sym("u64-and"):
    case sym("u64-or"):
    case sym("u64-xor"):
    case sym("u64-shl"):
    case sym("u64-shr"):
    case sym("u64-sar"):
    case sym("u64-rotl"):
    case sym("u64-rotr"):
    case sym("u64="):
    case sym("u64<"):
    case sym("u64<="):
    case sym("u64>"):
    case sym("u64>="):
    case sym("sha256"):
    case sym("hmac-sha256"):
    case sym("bytes-sha256-slice"):
    {
      if ((xaeGenvTryDepth(genv) > 0n)) {
        return xaeDispatchLeaf(bname, argVals, genv);
      } else {
        return xaeUnwrapGuardMv(xaTry(
          (() => {
            try {
              const [v, ng] = xaeDispatchLeaf(bname, argVals, genv);
              return [xaeOkSentinel, v, ng];
            } catch (_rv) {
              return _rv;
            }
          })
        ));
      }
    }
    default:
    {
      return [xaeDispatchPure1(bname, argVals, genv), genv];
    }
  }
}

/** Registers a list of builtin symbol names as descriptor closures in the global binding map. */
export function xaeRegBuiltins(m: XaeSymMap, specs: XaeSymList): XaeSymMap {
  if ((specs === null)) {
    return m;
  } else {
    const sym_2 = head(specs);
    return xaeRegBuiltins(mapPut(m, sym_2, xaeMakeBuiltin(sym_2)), tail(specs));
  }
}

/**
 * Constructs a fresh full evaluator genv populated with all 115+ builtins and child-actor flag.
 * Populates a symbol-to-integer dispatch table from a static alternating `#(sym code ...)` vector.
 */
// local
function xaePutSymCodes(v: readonly unknown[], i: bigint, n: bigint, m: ReadonlyMap<string, bigint>): ReadonlyMap<string, bigint> {
  if ((i >= n)) {
    return m;
  } else {
    return xaePutSymCodes(v, al_wrap((i + 2n)), n, mapPut(m, al_at(v, i), al_at(v, al_wrap((i + 1n)))));
  }
}

/** Builds the O(1) symbol-to-opcode map stored in `genv` slot 19 for `xae-eval-special-d`. */
// local
function xaeMakeSpecialMap(): ReadonlyMap<string, bigint> {
  const v = cons(sym("byte"), cons(1n, cons(sym("mod"), cons(2n, cons(sym("*"), cons(3n, cons(sym("<"), cons(4n, cons(sym(">"), cons(5n, cons(sym("<="), cons(6n, cons(sym(">="), cons(7n, cons(sym("cadr"), cons(8n, cons(sym("cddr"), cons(9n, cons(sym("nth"), cons(10n, cons(sym("numberp"), cons(11n, cons(sym("symbolp"), cons(12n, cons(sym("pairp"), cons(13n, cons(sym("stringp"), cons(14n, cons(sym("equal"), cons(15n, cons(sym("map-get"), cons(16n, cons(sym("get"), cons(16n, cons(sym("map-put"), cons(17n, cons(sym("fx*"), cons(18n, cons(sym("list"), cons(19n, cons(sym("null"), cons(20n, cons(sym("not"), cons(20n, cons(sym("eq"), cons(21n, cons(sym("funcall"), cons(22n, cons(sym("apply"), cons(23n, cons(sym("f64+"), cons(24n, cons(sym("f64-"), cons(25n, cons(sym("fx>"), cons(26n, cons(sym("fx<="), cons(27n, cons(sym("fx>="), cons(28n, cons(sym("quote"), cons(29n, cons(sym("ffi-callback"), cons(30n, cons(sym("par-let"), cons(31n, cons(sym("values"), cons(32n, cons(sym("mv-let"), cons(33n, cons(sym("bind"), cons(33n, cons(sym("progn"), cons(34n, cons(sym("with-arena"), cons(35n, cons(sym("and"), cons(36n, cons(sym("or"), cons(37n, cons(sym("cond"), cons(38n, cons(sym("case"), cons(39n, cons(sym("lambda"), cons(40n, cons(sym("let*"), cons(41n, cons(sym("future"), cons(42n, cons(sym("quasiquote"), cons(43n, cons(sym("unquote"), cons(44n, cons(sym("unquote-splicing"), cons(45n, cons(sym("->>"), cons(46n, cons(sym("defvar"), cons(47n, cons(sym("setq"), cons(47n, cons(sym("while"), cons(47n, cons(sym("catch-return"), cons(48n, cons(sym("return-val"), cons(49n, cons(sym("export"), cons(50n, cons(sym("defun"), cons(51n, cons(sym("defun-local"), cons(51n, cons(sym("def"), cons(51n, cons(sym("def-"), cons(51n, cons(sym("extern-c"), cons(51n, cons(sym("export-c"), cons(51n, cons(sym("defstruct"), cons(51n, cons(sym("struct"), cons(51n, cons(sym("data"), cons(51n, cons(sym("trait"), cons(51n, cons(sym("impl"), cons(51n, cons(sym("pack-dyn"), cons(52n, cons(sym("__xae_b_tcon_chk"), cons(53n, cons(sym("__xae_b_ref_all"), cons(54n, cons(sym("__xae_b_nt_ok_p"), cons(55n, cons(sym("newtype"), cons(56n, cons(sym("match"), cons(57n, cons(sym("recv-match"), cons(58n, cons(sym("if-some"), cons(59n, cons(sym("when-some"), cons(59n, cons(sym("if-match"), cons(60n, cons(sym("when-match"), cons(60n, cons(sym("module"), cons(61n, cons(sym("import"), cons(62n, [
    63n,
    sym("__xae_b_vec"),
    64n,
    sym("__xae_b_vecp"),
    64n,
    sym("__xae_b_vec-len"),
    64n,
    sym("__xae_b_vec-ref"),
    64n,
    sym("__xae_b_vec-set"),
    64n,
    sym("__xae_b_plain-vec-p"),
    64n,
    sym("__xae_b_raw-f64-struct-p"),
    64n,
    sym("__xae_b_raw-i64-struct-p"),
    64n,
    sym("__xae_b_eq"),
    64n,
    sym("__xae_b_fx="),
    64n,
    sym("__xae_b_fx>="),
    64n,
    sym("__xae_b_fx<"),
    64n,
    sym("__xae_b_fx-"),
    64n,
    sym("__xae_b_fx+"),
    64n,
    sym("__xae_b_>="),
    64n,
    sym("__xae_b_<"),
    64n,
    sym("__xae_b_numberp"),
    64n,
    sym("fxshl"),
    65n,
    sym("fxshr"),
    65n
  ]))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))));
  return xaePutSymCodes(v, 0n, al_len(v), new Map());
}

/** Constructs a fresh evaluator environment with all builtins, capability mask, and slot-19 special-form opcode map. */
export function xaeMakeEnvEx(isChild: boolean): readonly unknown[] {
  const m0 = new Map();
  const m1 = xaeRegBuiltins(m0, [
    sym("cons"),
    sym("car"),
    sym("cdr"),
    sym("cadr"),
    sym("cddr"),
    sym("caar"),
    sym("cdar"),
    sym("list"),
    sym("null"),
    sym("not"),
    sym("pairp"),
    sym("symbolp"),
    sym("stringp"),
    sym("numberp"),
    sym("integerp"),
    sym("fixnump"),
    sym("functionp"),
    sym("eq"),
    sym("equal"),
    sym("append"),
    sym("reverse"),
    sym("length"),
    sym("nth"),
    sym("elt"),
    sym("assoc"),
    sym("member"),
    sym("+"),
    sym("-"),
    sym("*"),
    sym("/"),
    sym("mod"),
    sym("<"),
    sym(">"),
    sym("<="),
    sym(">="),
    sym("="),
    sym("string-length"),
    sym("string-ref"),
    sym("substring"),
    sym("string-append"),
    sym("string-downcase"),
    sym("sha256"),
    sym("hmac-sha256"),
    sym("bytes-sha256-slice"),
    sym("char-code"),
    sym("string-to-symbol"),
    sym("symbol-to-string"),
    sym("string-to-number"),
    sym("number-to-string"),
    sym("funcall"),
    sym("apply"),
    sym("read-file"),
    sym("mmap-file"),
    sym("write-file"),
    sym("write-stdout"),
    sym("append-file"),
    sym("read-line"),
    sym("cli-args"),
    sym("format-sexp"),
    sym("format-program"),
    sym("parse-lisp"),
    sym("print"),
    sym("print-err"),
    sym("error")
  ]);
  const m2 = xaeRegBuiltins(m1, [
    sym("vec"),
    sym("vec-ref"),
    sym("vec-set"),
    sym("vec-len"),
    sym("vecp"),
    sym("make-map"),
    sym("map-get"),
    sym("map-put"),
    sym("map-del"),
    sym("map-has"),
    sym("map-len"),
    sym("map-keys"),
    sym("mapp"),
    sym("bytes-byte"),
    sym("bytes-u32"),
    sym("bytes-u64"),
    sym("bytes-concat"),
    sym("bytes-patch-u32"),
    sym("bytes-write-file"),
    sym("bytes-u32-at"),
    sym("bytes-u64-at"),
    sym("char-code-at"),
    sym("string-eq-at"),
    sym("string-find"),
    sym("string-join"),
    sym("fx+"),
    sym("fx-"),
    sym("fx*"),
    sym("fx/"),
    sym("fxmod"),
    sym("fx<"),
    sym("fx>"),
    sym("fx<="),
    sym("fx>="),
    sym("fx="),
    sym("fxand"),
    sym("fxor"),
    sym("fxxor"),
    sym("fxshl"),
    sym("fxshr"),
    sym("spawn"),
    sym("self"),
    sym("pidp"),
    sym("make-pid"),
    sym("send"),
    sym("recv"),
    sym("recv-timeout"),
    sym("monitor"),
    sym("node-listen"),
    sym("node-connect"),
    sym("xa-jit-call"),
    sym("sys-argv"),
    sym("sys-stat"),
    sym("sys-lstat"),
    sym("sys-readlink"),
    sym("sys-getcwd"),
    sym("sys-mkdir"),
    sym("sys-rename"),
    sym("sys-unlink"),
    sym("sys-time-ns"),
    sym("sys-wall-seconds"),
    sym("sys-readdir"),
    sym("sys-exec"),
    sym("proc-spawn"),
    sym("proc-write"),
    sym("proc-read-line"),
    sym("proc-wait"),
    sym("pmap"),
    sym("pmap-vec"),
    sym("pfold"),
    sym("force"),
    sym("futurep"),
    sym("bytes-skip-ws"),
    sym("bytes-scan-atom"),
    sym("bytes-find-byte"),
    sym("bytes-find-non-ascii"),
    sym("bytes-find-html-special"),
    sym("bytes-i64-at"),
    sym("bytes-find-byte-in"),
    sym("bytes-find-json-special"),
    sym("bytes-skip-json-ws"),
    sym("bytes-span-eq"),
    sym("strbuf-new"),
    sym("strbufp"),
    sym("strbuf-len"),
    sym("strbuf-push-byte!"),
    sym("strbuf-push-str!"),
    sym("strbuf-push-slice!"),
    sym("strbuf-push-i64!"),
    sym("strbuf-push-backref!"),
    sym("strbuf-to-str"),
    sym("strbuf-clear!"),
    sym("slice"),
    sym("slicep"),
    sym("slice-len"),
    sym("slice-ref"),
    sym("slice-to-string"),
    sym("slice-to-symbol"),
    sym("slice-eq"),
    sym("map-from-pairs"),
    sym("map-merge"),
    sym("map-fold"),
    sym("f64-vec-from-list"),
    sym("f64-vec-len"),
    sym("f64-vec-ref"),
    sym("f64-vec-set"),
    sym("f64-vec-dot"),
    sym("f64-vec-add"),
    sym("f64-vec-mul"),
    sym("f64-vec-scale"),
    sym("f64-vec-sum"),
    sym("f64-vecp"),
    sym("f64-vec-axpy"),
    sym("i64-vec-make"),
    sym("i64-vec-from-list"),
    sym("i64-vec-len"),
    sym("i64-vec-ref"),
    sym("i64-vec-set"),
    sym("i64-vec-sum"),
    sym("i64-vecp"),
    sym("f32-vec-make"),
    sym("f32-vec-from-list"),
    sym("f32-vecp"),
    sym("f32-vec-len"),
    sym("f32-vec-ref"),
    sym("f32-vec-set"),
    sym("f32-vec-dot"),
    sym("f32-vec-add"),
    sym("f32-vec-scale"),
    sym("f32-vec-sum"),
    sym("i32-vec-make"),
    sym("i32-vec-from-list"),
    sym("i32-vecp"),
    sym("i32-vec-len"),
    sym("i32-vec-ref"),
    sym("i32-vec-set"),
    sym("i32-vec-add"),
    sym("i32-vec-dot"),
    sym("i32-vec-sum"),
    sym("u8-vec-make"),
    sym("u8-vec-from-list"),
    sym("u8-vecp"),
    sym("u8-vec-len"),
    sym("u8-vec-ref"),
    sym("u8-vec-set"),
    sym("u8-vec-copy-str"),
    sym("u8-vec-copy-str-2d"),
    sym("u8-vec-blit-2d"),
    sym("u8-vec-find"),
    sym("u8-vec-sum"),
    sym("f64"),
    sym("f64->int"),
    sym("f64->str"),
    sym("f64p"),
    sym("f64+"),
    sym("f64-"),
    sym("f64*"),
    sym("f64/"),
    sym("f64sqrt"),
    sym("f64-floor"),
    sym("f64-ceil"),
    sym("f64-trunc"),
    sym("f64<"),
    sym("f64>"),
    sym("f64="),
    sym("f64-fma"),
    sym("f32-fma"),
    sym("f16-bits->f32"),
    sym("f32->f16-bits"),
    sym("pvec-empty"),
    sym("pvecp"),
    sym("pvec-len"),
    sym("pvec-ref"),
    sym("pvec-set"),
    sym("pvec-push"),
    sym("xa-pvec-ok-p"),
    sym("xa-pvec-len"),
    sym("xa-pvec-ref"),
    sym("xa-std-parse-lisp-try"),
    sym("map"),
    sym("len"),
    sym("at"),
    sym("put"),
    sym("str"),
    sym("sym"),
    sym("int"),
    sym("cat"),
    sym("sub"),
    sym("byte"),
    sym("xa-try"),
    sym("get"),
    sym("has"),
    sym("del"),
    sym("map-get-or"),
    sym("get-or"),
    sym("vec-get-or"),
    sym("pvec-get-or"),
    sym("list-head-or"),
    sym("try-parse-lisp"),
    sym("ffi-null-ptr"),
    sym("ffi-ptr-null?"),
    sym("ffi-ptr-add"),
    sym("ffi-read-bytes"),
    sym("ffi-write-bytes"),
    sym("ffi-find-json-special"),
    sym("ffi-skip-json-ws"),
    sym("ffi-read-str"),
    sym("ffi-read-cstr"),
    sym("ffi-read-i64"),
    sym("ffi-read-i64-fx"),
    sym("ffi-write-i64"),
    sym("ffi-read-i32"),
    sym("ffi-read-u32"),
    sym("ffi-write-i32"),
    sym("ffi-read-f64"),
    sym("ffi-write-f64"),
    sym("ffi-read-f32"),
    sym("ffi-write-f32"),
    sym("ffi-read-u32-be"),
    sym("ffi-write-u32-be"),
    sym("ffi-read-u64-be"),
    sym("ffi-write-u64-be"),
    sym("ffi-span-eq"),
    sym("ffi-memeq"),
    sym("ffi-copy-at"),
    sym("ffi-scan-copy-json-str"),
    sym("ffi-parse-i64-to"),
    sym("ffi-parse-f64-to"),
    sym("ffi-read-leb128-to"),
    sym("ffi-read-zigzag-to"),
    sym("ffi-read-zigzag-array"),
    sym("ffi-write-leb128"),
    sym("ffi-write-zigzag"),
    sym("ffi-write-zigzag-from"),
    sym("ffi-write-zigzag-array"),
    sym("ffi-write-i64-dec"),
    sym("ffi-read-u8"),
    sym("ffi-write-u8"),
    sym("ffi-memcpy"),
    sym("ffi-memset"),
    sym("ffi-read-f64-vec"),
    sym("ffi-read-f64-vec-into!"),
    sym("ffi-write-f64-vec"),
    sym("ffi-read-i64-vec"),
    sym("ffi-write-i64-vec"),
    sym("ffi-f64-dot-ptr"),
    sym("ffi-f64-dot-norm-ptr"),
    sym("ffi-alloc-buf"),
    sym("ffi-free-buf"),
    sym("ffi-state-get"),
    sym("ffi-state-set"),
    sym("ffi-secret-alloc"),
    sym("ffi-zeroize!"),
    sym("secret-slot-from-ffi"),
    sym("ffi-aes128-gcm-seal"),
    sym("ffi-aes128-gcm-open"),
    sym("ffi-aes256-gcm-seal"),
    sym("ffi-aes256-gcm-open"),
    sym("ffi-chacha20-poly1305-seal"),
    sym("ffi-chacha20-poly1305-open"),
    sym("ffi-sha256"),
    sym("ffi-hmac-sha256"),
    sym("sys-fd-read-ptr"),
    sym("sys-fd-read-exact-ptr"),
    sym("sys-fd-write-ptr"),
    sym("sys-fd-read-bytes"),
    sym("sys-fd-write-bytes")
  ]);
  return [
    xaeT21RegBuiltins(xaeWordRegBuiltins(m2)),
    0n,
    new Map(),
    new Map(),
    isChild,
    new Map(),
    null,
    cons(sym("env-id"), isChild),
    0n,
    null,
    null,
    cons(0n, new Map()),
    null,
    0n,
    0n,
    0n,
    0n,
    null,
    xaeCapsAll(),
    xaeMakeSpecialMap()
  ];
}

/** Removes a list of keys from a map (used to strip impure builtins from macro environments). */
export function xaeDelSyms<K, V>(m: ReadonlyMap<K, V>, syms: readonly K[]): ReadonlyMap<K, V> {
  if ((syms === null)) {
    return m;
  } else {
    return xaeDelSyms(mapDel(m, head(syms)), tail(syms));
  }
}

/** Constructs a sandboxed pure evaluator environment for macro expansion by stripping all IO/FS/net/actor/JIT builtins. */
export function xaeMakePureEnv(): readonly unknown[] {
  const env = xaeMakeEnvEx(null);
  const bm = xaeDelSyms(xaeGenvBindings(env), [
    sym("read-file"),
    sym("mmap-file"),
    sym("write-file"),
    sym("write-stdout"),
    sym("append-file"),
    sym("read-line"),
    sym("cli-args"),
    sym("print"),
    sym("print-err"),
    sym("bytes-write-file"),
    sym("spawn"),
    sym("self"),
    sym("make-pid"),
    sym("send"),
    sym("recv"),
    sym("recv-timeout"),
    sym("monitor"),
    sym("node-listen"),
    sym("node-connect"),
    sym("xa-jit-call"),
    sym("sys-argv"),
    sym("sys-stat"),
    sym("sys-lstat"),
    sym("sys-readlink"),
    sym("sys-getcwd"),
    sym("sys-mkdir"),
    sym("sys-rename"),
    sym("sys-unlink"),
    sym("sys-time-ns"),
    sym("sys-wall-seconds"),
    sym("sys-readdir"),
    sym("sys-exec"),
    sym("proc-spawn"),
    sym("proc-write"),
    sym("proc-read-line"),
    sym("proc-wait"),
    sym("xa-try"),
    sym("ffi-ptr-add"),
    sym("ffi-read-bytes"),
    sym("ffi-write-bytes"),
    sym("ffi-read-str"),
    sym("ffi-read-cstr"),
    sym("ffi-find-json-special"),
    sym("ffi-skip-json-ws"),
    sym("ffi-read-i64"),
    sym("ffi-read-i64-fx"),
    sym("ffi-write-i64"),
    sym("ffi-read-i32"),
    sym("ffi-read-u32"),
    sym("ffi-write-i32"),
    sym("ffi-read-f64"),
    sym("ffi-write-f64"),
    sym("ffi-read-f32"),
    sym("ffi-write-f32"),
    sym("ffi-read-u32-be"),
    sym("ffi-write-u32-be"),
    sym("ffi-read-u64-be"),
    sym("ffi-write-u64-be"),
    sym("ffi-span-eq"),
    sym("ffi-memeq"),
    sym("ffi-copy-at"),
    sym("ffi-scan-copy-json-str"),
    sym("ffi-parse-i64-to"),
    sym("ffi-parse-f64-to"),
    sym("ffi-read-leb128-to"),
    sym("ffi-read-zigzag-to"),
    sym("ffi-read-zigzag-array"),
    sym("ffi-write-leb128"),
    sym("ffi-write-zigzag"),
    sym("ffi-write-zigzag-from"),
    sym("ffi-write-zigzag-array"),
    sym("ffi-write-i64-dec"),
    sym("ffi-read-u8"),
    sym("ffi-write-u8"),
    sym("ffi-memcpy"),
    sym("ffi-memset"),
    sym("ffi-read-f64-vec"),
    sym("ffi-read-f64-vec-into!"),
    sym("ffi-write-f64-vec"),
    sym("ffi-read-i64-vec"),
    sym("ffi-write-i64-vec"),
    sym("ffi-f64-dot-ptr"),
    sym("ffi-f64-dot-norm-ptr"),
    sym("ffi-alloc-buf"),
    sym("ffi-free-buf"),
    sym("ffi-state-get"),
    sym("ffi-state-set"),
    sym("ffi-secret-alloc"),
    sym("ffi-zeroize!"),
    sym("secret-slot-from-ffi"),
    sym("ffi-aes128-gcm-seal"),
    sym("ffi-aes128-gcm-open"),
    sym("ffi-aes256-gcm-seal"),
    sym("ffi-aes256-gcm-open"),
    sym("ffi-chacha20-poly1305-seal"),
    sym("ffi-chacha20-poly1305-open"),
    sym("ffi-sha256"),
    sym("ffi-hmac-sha256"),
    sym("sys-fd-read-ptr"),
    sym("sys-fd-read-exact-ptr"),
    sym("sys-fd-write-ptr"),
    sym("sys-fd-read-bytes"),
    sym("sys-fd-write-bytes")
  ]);
  return mapPut(xaeGenvWithBindings(env, bm), 7n, cons(sym("pure-env"), null));
}

/** Constructs a fresh top-level evaluator environment with default (non-contract-checking) settings. */
export function xaeMakeEnv(): readonly unknown[] {
  return xaeMakeEnvEx(null);
}

/**
 * Contracts (requires/ensures/decreases/refinements) are only checked when
 * enabled (CLI --check-contracts), matching the compiled default.
 */
export function xaeMakeEnvCt(): readonly unknown[] {
  return xaeGenvWithCtr(xaeMakeEnvEx(null), true);
}

/** Strips a single trailing newline from a caught host runtime error string for clean CLI reporting. */
export function xaeStripTrailingNl(s: string): string {
  const n = al_len(s);
  if (((n > 0n) && (al_at(s, al_wrap((n - 1n))) === 10n))) {
    return al_sub(s, 0n, al_wrap((n - 1n)));
  } else {
    return s;
  }
}

/** Evaluates Alien source inside catch-return with host-guarded parsing and builtins, returning (values ok-p val-or-err new-genv). */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeTryRunEx(src: string, genv: readonly unknown[]): unknown {
  const res = (() => {
    try {
      const ptr = xaTry(
        (() => {
          try {
            return [xaeOkSentinel, xaeParseLisp(src)];
          } catch (_rv) {
            return _rv;
          }
        })
      );
      const forms = (
        (vecp(ptr) && al_eq(al_at(ptr, 0n), sym("ok")))
          ? (() => {
            const pr = al_at(ptr, 1n);
            if ((vecp(pr) && (al_len(pr) === 2n) && al_eq(al_at(pr, 0n), xaeOkSentinel))) {
              return al_at(pr, 1n);
            } else {
              throw pr;
            }
          })()
          : xaeRaiseNonl(al_at(ptr, 1n))
      );
      const [v, ng] = xaeEvalProgram(forms, genv);
      return [xaeOkSentinel, v, ng];
    } catch (_rv) {
      return _rv;
    }
  })();
  if ((vecp(res) && (al_len(res) === 3n) && al_eq(al_at(res, 0n), xaeOkSentinel))) {
    return [true, al_at(res, 1n), al_at(res, 2n)];
  } else if ((pairp(res) && al_eq(head(res), xaeErrSentinel))) {
    return [null, xaeStripTrailingNl(xaeErrText(tail(res))), genv];
  } else {
    return [null, "Uncaught return-val outside catch-return", genv];
  }
}

/** Returns (cons t value) on success, or (cons nil err-msg) on interpreter error. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeTryRun(src: string, genv: readonly unknown[]): XaeTryRes {
  const [ok, v, _ng] = xaeTryRunEx(src, genv);
  return cons(ok, v);
}

/** Invokes a named global function with pre-parsed args inside catch-return, returning (t . val) or (nil . err). */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeTryCall(genv: readonly unknown[], fnName: string, callArgs: readonly unknown[]): XaeTryRes {
  const res = (() => {
    try {
      const fn = xaeEnvLookup(stringToSymbol(fnName), null, genv);
      const [v, _ng] = xaeApplyTail(fn, callArgs, genv);
      return cons(xaeOkSentinel, xaeSingle(v));
    } catch (_rv) {
      return _rv;
    }
  })();
  if ((pairp(res) && al_eq(head(res), xaeOkSentinel))) {
    return cons(true, tail(res));
  } else if ((pairp(res) && al_eq(head(res), xaeErrSentinel))) {
    return cons(null, xaeStripTrailingNl(xaeErrText(tail(res))));
  } else {
    return cons(null, "Uncaught return-val outside catch-return");
  }
}

/** Parses the CLI --args string and validates it is a single proper list S-expression. */
export function xaeTryParseArgs(argsStr: string): XaeTryRes {
  const res = (() => {
    try {
      const forms = xaeParseLisp(argsStr);
      if ((pairp(forms) && (tail(forms) === null))) {
        const al = head(forms);
        xaeCheckProperList(al, "cli --args");
        return cons(xaeOkSentinel, al);
      } else {
        return xaeRaise("--args must be a single proper list S-expression");
      }
    } catch (_rv) {
      return _rv;
    }
  })();
  if ((pairp(res) && al_eq(head(res), xaeOkSentinel))) {
    return cons(true, tail(res));
  } else {
    return cons(null, xaeErrText(tail(res)));
  }
}

