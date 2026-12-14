// [Alien pure view (ts) | 152 fns, 0 structs | 0 effectful]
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
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_list_head_or(xs: any, d: any): any { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Build 2-space indentation strings in 8-space chunks for C++20 nesting depths beyond the fast-path cache. */
export function xarCppSpacesLoop(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return bytesConcat(acc);
  } else if ((n >= 4n)) {
    return xarCppSpacesLoop(al_wrap((n - 4n)), cons("        ", acc));
  } else {
    return xarCppSpacesLoop(al_wrap((n - 1n)), cons("  ", acc));
  }
}

/** Return 2-space indentation for a C++20 nesting level, fast-pathing depths 0..8 and capping at 256 levels. */
export function xarCppIndent(lvl: unknown): unknown {
  const clvl = ((lvl > 256n) ? 256n : lvl);
  switch (clvl) {
    case 0n:
    {
      return "";
    }
    case 1n:
    {
      return "  ";
    }
    case 2n:
    {
      return "    ";
    }
    case 3n:
    {
      return "      ";
    }
    case 4n:
    {
      return "        ";
    }
    case 5n:
    {
      return "          ";
    }
    case 6n:
    {
      return "            ";
    }
    case 7n:
    {
      return "              ";
    }
    case 8n:
    {
      return "                ";
    }
    default:
    {
      return xarCppSpacesLoop(clvl, null);
    }
  }
}

/** Format a byte as a 3-digit C++ octal escape `\NNN` (immune to greedy hex-escape continuation). */
export function xarCppOctByte(cc: unknown): unknown {
  return ("\\" + bytesByte(al_wrap((48n + ((cc >> 6n) & 7n)))) + bytesByte(al_wrap((48n + ((cc >> 3n) & 7n)))) + bytesByte(al_wrap((48n + (cc & 7n)))));
}

/** Check whether byte sequence at `i` in `s` is a UTF-8 bidirectional control character (`-Wbidi-chars`). */
export function xarCppBidiLen(s: unknown, i: unknown, n: unknown): unknown {
  const c0 = al_at(s, i);
  if (((c0 === 216n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 156n))) {
    return 2n;
  } else if (((c0 === 226n) && (al_wrap((i + 2n)) < n))) {
    const c1 = al_at(s, al_wrap((i + 1n)));
    const c2 = al_at(s, al_wrap((i + 2n)));
    if (((c1 === 128n) && ((c2 === 142n) || (c2 === 143n) || ((c2 >= 170n) && (c2 <= 174n))))) {
      return 3n;
    } else if (((c1 === 129n) && (c2 >= 166n) && (c2 <= 169n))) {
      return 3n;
    } else {
      return 0n;
    }
  } else {
    return 0n;
  }
}

/** Format `k` consecutive raw bytes starting at `i` as 3-digit C++ octal escapes (used for UTF-8 bidi chars). */
export function xarCppOctSpan(s: unknown, i: unknown, k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return bytesConcat(reverse(acc));
  } else {
    return xarCppOctSpan(s, al_wrap((i + 1n)), al_wrap((k - 1n)), cons(xarCppOctByte(al_at(s, i)), acc));
  }
}

/** Tail-recursively escape a byte string into a lossless C++20 double-quoted literal, escaping `??` and bidi chars and tracking embedded NUL bytes. */
export function xarCppEscapeStrLoop(s: unknown, i: unknown, n: unknown, seg: unknown, acc: unknown, hasNul: unknown): unknown {
  if ((i >= n)) {
    const acc2 = xarCgeFlush(s, seg, i, acc);
    const lit = bytesConcat(cons("\"", reverse(cons("\"", acc2))));
    if (al_truthy(hasNul)) {
      return ("std::string(" + lit + ", " + al_str(n) + ")");
    } else {
      return lit;
    }
  } else {
    const cc = al_at(s, i);
    if ((cc < 128n)) {
      if (((cc === 34n) || (cc === 92n) || (cc < 32n) || (cc === 127n))) {
        return xarCppEscapeStrLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(xarCppEscAscii(cc), xarCgeFlush(s, seg, i, acc)), (al_truthy(hasNul) ? hasNul : al_bool((cc === 0n))));
      } else if (((cc === 63n) && (i > 0n) && (al_at(s, al_wrap((i - 1n))) === 63n))) {
        return xarCppEscapeStrLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons("\\?", xarCgeFlush(s, seg, i, acc)), hasNul);
      } else {
        return xarCppEscapeStrLoop(s, al_wrap((i + 1n)), n, seg, acc, hasNul);
      }
    } else {
      const bk = xarCppBidiLen(s, i, n);
      if ((bk > 0n)) {
        return xarCppEscapeStrLoop(s, al_wrap((i + bk)), n, al_wrap((i + bk)), cons(xarCppOctSpan(s, i, bk, null), xarCgeFlush(s, seg, i, acc)), hasNul);
      } else {
        const k = xarUtf8SeqLen(s, i, n);
        if ((k > 0n)) {
          return xarCppEscapeStrLoop(s, al_wrap((i + k)), n, seg, acc, hasNul);
        } else {
          return xarCppEscapeStrLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(xarCppOctByte(cc), xarCgeFlush(s, seg, i, acc)), hasNul);
        }
      }
    }
  }
}

/** Wrap a byte string in a lossless C++20 string literal (`std::string("...", len)` when NUL is present). */
export function xarCppEscapeStr(s: unknown): unknown {
  return xarCppEscapeStrLoop(s, 0n, al_len(s), 0n, null, null);
}

/** Test whether `s` ends with `\` optionally followed by horizontal spaces/tabs (C++20 Phase-2 line splice trigger). */
export function xarCppEndsWithBsP(s: unknown, i: unknown): unknown {
  if ((i < 0n)) {
    return null;
  } else if (al_truthy((() => {
    const c = al_at(s, i);
    return (
      al_bool((c === 32n)) ||
      (al_bool((c === 9n)) || (al_bool((c === 11n)) || al_bool((c === 12n))))
    );
  })())) {
    return xarCppEndsWithBsP(s, al_wrap((i - 1n)));
  } else {
    return al_bool((al_at(s, i) === 92n));
  }
}

/** Sanitize C++20 comment text: strip line breaks/NUL/bad UTF-8/bidi chars, break `??` trigraphs and block delimiters. */
export function xarCppSanitizeCommentLoop(s: unknown, i: unknown, n: unknown, seg: unknown, isBlock: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    const out = (((acc === null) && (seg === 0n)) ? s : bytesConcat(reverse(xarCgeFlush(s, seg, i, acc))));
    if (((!al_truthy(isBlock)) && al_truthy(xarCppEndsWithBsP(out, al_wrap((al_len(out) - 1n)))))) {
      return (out + " //");
    } else {
      return out;
    }
  } else {
    const cc = al_at(s, i);
    if ((cc === 0n)) {
      return xarCppSanitizeCommentLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), isBlock, cons("?", xarCgeFlush(s, seg, i, acc)));
    } else if (((cc === 10n) || (cc === 13n))) {
      return xarCppSanitizeCommentLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), isBlock, cons(" ", xarCgeFlush(s, seg, i, acc)));
    } else if (((cc === 63n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 63n))) {
      return xarCppSanitizeCommentLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), isBlock, cons("? ", xarCgeFlush(s, seg, i, acc)));
    } else if ((al_truthy(isBlock) &&
      (al_wrap((i + 1n)) < n) &&
      al_truthy((() => {
        const d = al_at(s, al_wrap((i + 1n)));
        return (
          (al_bool((cc === 42n)) && al_bool((d === 47n))) ||
          (al_bool((cc === 47n)) && al_bool((d === 42n)))
        );
      })()))) {
      return xarCppSanitizeCommentLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), isBlock, cons(" ", xarCgeFlush(s, seg, al_wrap((i + 1n)), acc)));
    } else if (((cc === 226n) &&
      (al_wrap((i + 2n)) < n) &&
      (al_at(s, al_wrap((i + 1n))) === 128n) &&
      ((al_at(s, al_wrap((i + 2n))) === 168n) || (al_at(s, al_wrap((i + 2n))) === 169n)))) {
      return xarCppSanitizeCommentLoop(s, al_wrap((i + 3n)), n, al_wrap((i + 3n)), isBlock, cons(" ", xarCgeFlush(s, seg, i, acc)));
    } else if ((cc >= 128n)) {
      const bk = xarCppBidiLen(s, i, n);
      if ((bk > 0n)) {
        return xarCppSanitizeCommentLoop(s, al_wrap((i + bk)), n, al_wrap((i + bk)), isBlock, cons("?", xarCgeFlush(s, seg, i, acc)));
      } else {
        const k = xarUtf8SeqLen(s, i, n);
        if ((k > 0n)) {
          return xarCppSanitizeCommentLoop(s, al_wrap((i + k)), n, seg, isBlock, acc);
        } else {
          return xarCppSanitizeCommentLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), isBlock, cons("?", xarCgeFlush(s, seg, i, acc)));
        }
      }
    } else {
      return xarCppSanitizeCommentLoop(s, al_wrap((i + 1n)), n, seg, isBlock, acc);
    }
  }
}

/** Make arbitrary text safe inside a C++20 single-line or block comment, preventing Phase-2 `\` line splicing and `-Werror` warnings. */
export function xarCppSanitizeComment(s: unknown, isBlock: unknown): unknown {
  return xarCppSanitizeCommentLoop(s, 0n, al_len(s), 0n, isBlock, null);
}

/** Format sanitized docblock lines with `/// ` prefixes for C++20 while neutralizing trailing `\` splices, trigraphs, and bidi chars. */
export function xarCppRenderDocPrefixLoop(lines: unknown, acc: unknown): unknown {
  if ((lines === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const clean = xarCppSanitizeComment(head(lines), null);
    const ln = (al_truthy(xarDocBlankLineP(clean)) ? "///\n" : ("/// " + clean + "\n"));
    return xarCppRenderDocPrefixLoop(tail(lines), cons(ln, acc));
  }
}

/** Look up and render the scanned C++20 `///` docblock for an indexed declaration when present. */
export function xarCppRenderDocblockFor(f: unknown, docmap: unknown, docPfx: unknown, idx: unknown): unknown {
  if (((docmap === null) || (al_len(docPfx) === 0n) || (!al_truthy(xarDocblockFormP(f))))) {
    return "";
  } else {
    const lines = (docmap.get((docPfx + al_str(idx))) ?? null);
    if ((lines === null)) {
      return "";
    } else {
      return xarCppRenderDocPrefixLoop(lines, null);
    }
  }
}

/** Format a C++20 `--annotate` line comment safely neutralized against Phase-2 `\` line splicing and `-Werror` warnings. */
export function xarCppAnnotateLine(form: unknown): unknown {
  if (al_truthy(xarT11SynthDefP(form))) {
    return "";
  } else {
    const raw = formatSexp(xarT11SrcView(form));
    const cmp = xarCompactStrLoop(raw, 0n, al_len(raw), 0n, null, null);
    return ("// Alien: " + xarCppSanitizeComment(cmp, null) + "\n");
  }
}

/** Replace raw NUL and invalid UTF-8 bytes outside string literals with `?` so g++ accepts all comments cleanly. */
export function xarCppFixUtf8(s: unknown): unknown {
  return xarGoFixUtf8(s);
}

/** Return the set of C++20 reserved keywords, alternative operator tokens, prelude/std names, and standard C macros that identifiers must avoid. */
export function xarCppKwMap(): ReadonlyMap<unknown, unknown> {
  return xarListToSet(
    [
      "alignas",
      "alignof",
      "and",
      "and_eq",
      "asm",
      "auto",
      "bitand",
      "bitor",
      "bool",
      "break",
      "case",
      "catch",
      "char",
      "char8_t",
      "char16_t",
      "char32_t",
      "class",
      "compl",
      "concept",
      "const",
      "consteval",
      "constexpr",
      "constinit",
      "const_cast",
      "continue",
      "co_await",
      "co_return",
      "co_yield",
      "decltype",
      "default",
      "delete",
      "do",
      "double",
      "dynamic_cast",
      "else",
      "enum",
      "explicit",
      "export",
      "extern",
      "false",
      "final",
      "float",
      "for",
      "friend",
      "goto",
      "if",
      "import",
      "inline",
      "int",
      "long",
      "module",
      "mutable",
      "namespace",
      "new",
      "noexcept",
      "not",
      "not_eq",
      "nullptr",
      "operator",
      "or",
      "or_eq",
      "override",
      "private",
      "protected",
      "public",
      "register",
      "reinterpret_cast",
      "requires",
      "return",
      "short",
      "signed",
      "sizeof",
      "static",
      "static_assert",
      "static_cast",
      "struct",
      "switch",
      "template",
      "this",
      "thread_local",
      "throw",
      "true",
      "try",
      "typedef",
      "typeid",
      "typename",
      "union",
      "unsigned",
      "using",
      "virtual",
      "void",
      "volatile",
      "wchar_t",
      "while",
      "xor",
      "xor_eq",
      "main",
      "std",
      "AlVal",
      "AlSym",
      "AlPid",
      "AlPair",
      "AlMap",
      "AlBox",
      "errno",
      "NULL",
      "EOF",
      "stdin",
      "stdout",
      "stderr",
      "INT8_MIN",
      "INT8_MAX",
      "UINT8_MAX",
      "INT16_MIN",
      "INT16_MAX",
      "UINT16_MAX",
      "INT32_MIN",
      "INT32_MAX",
      "UINT32_MAX",
      "INT64_MIN",
      "INT64_MAX",
      "UINT64_MAX",
      "INT64_C",
      "UINT64_C",
      "SIZE_MAX",
      "PTRDIFF_MIN",
      "PTRDIFF_MAX",
      "INTPTR_MIN",
      "INTPTR_MAX",
      "UINTPTR_MAX",
      "NAN",
      "INFINITY",
      "HUGE_VAL",
      "linux",
      "unix",
      "major",
      "minor",
      "assert",
      "offsetof",
      "exp"
    ]
  );
}

/** List all `al_*` and `sexp` C++20 runtime helper functions emitted selectively on demand. */
export function xarCppHelperNames(): XarStrlist {
  return [
    "sexp",
    "al_sym",
    "al_list",
    "al_is_null",
    "al_list_empty",
    "al_truthy",
    "al_and",
    "al_or",
    "al_if",
    "al_first_val",
    "al_unbox",
    "al_div",
    "al_mod",
    "al_shl",
    "al_shr",
    "al_f64_fma",
    "al_f32_fma",
    "al_f64_floor",
    "al_f64_ceil",
    "al_f64_trunc",
    "al_f16_widen",
    "al_f16_narrow",
    "al_fx_add",
    "al_fx_sub",
    "al_fx_mul",
    "al_fx_div",
    "al_fx_neg",
    "al_neg",
    "al_eq",
    "al_equal",
    "al_cons",
    "al_head",
    "al_tail",
    "al_list_head_or",
    "al_is_pair",
    "al_is_vec",
    "al_is_sym",
    "al_is_str",
    "al_is_int",
    "al_is_f64",
    "al_is_map",
    "al_is_list",
    "al_is_future",
    "al_is_pid",
    "al_is_fn",
    "al_at",
    "al_at_c",
    "al_nth",
    "al_vec_ref",
    "al_vec_get_or",
    "al_vec_from_list",
    "al_vec_sum",
    "al_i64_vec_from_list",
    "al_f64_vec_from_list",
    "al_f32_vec_from_list",
    "al_i32_vec_from_list",
    "al_u8_vec_from_list",
    "al_vec_set",
    "al_vec_push",
    "al_vec_dot",
    "al_vec_make",
    "al_i32_vec_make",
    "al_i64_vec_make",
    "al_f64_vec_make",
    "al_f32_vec_make",
    "al_u8_vec_make",
    "al_u8_vec_find",
    "al_append",
    "al_member",
    "al_assoc",
    "al_len",
    "al_sub",
    "al_int",
    "al_f64",
    "al_str",
    "al_cat",
    "al_get",
    "al_map_get_or",
    "al_map_fold",
    "al_put",
    "al_has",
    "al_del",
    "al_map_keys",
    "al_map_vals",
    "al_apply",
    "al_assert",
    "al_error",
    "al_big_int",
    "al_nan",
    "al_inf",
    "al_catch_return",
    "al_return_val",
    "al_future",
    "al_force",
    "al_recv",
    "al_recv_timeout",
    "al_quasiquote",
    "al_unquote",
    "al_unquote_splice",
    "al_values",
    "al_reverse",
    "al_format_sexp",
    "al_string_join",
    "al_string_downcase",
    "al_string_find",
    "al_string_eq_at",
    "al_string_ref",
    "al_print",
    "al_get_if",
    "al_is",
    "al_narrow",
    "al_sha256",
    "al_hmac_sha256",
    "al_bytes_concat",
    "al_bytes_byte",
    "al_bytes_find_byte",
    "al_bytes_skip_ws",
    "al_bytes_scan_atom",
    "al_bytes_u32_at",
    "al_bytes_u32",
    "al_bytes_u64",
    "al_bytes_u16",
    "al_bytes_i64",
    "al_bytes_write_file",
    "al_bytes_read_file",
    "al_try",
    "al_parse_lisp",
    "al_try_parse_lisp",
    "al_read_file",
    "al_write_file",
    "al_write_stdout",
    "al_write_stderr",
    "al_print_err",
    "al_sys_exec",
    "al_sys_time_ns",
    "al_sys_wall_seconds",
    "al_sys_stat",
    "al_sys_argv",
    "al_sys_env",
    "al_sys_mkdir",
    "al_sys_unlink",
    "al_sys_rmdir",
    "al_sys_exit",
    "al_sys_getpid",
    "al_sys_sleep_ms",
    "al_self",
    "al_make_pid",
    "al_spawn",
    "al_send",
    "al_monitor",
    "al_node_listen",
    "al_node_connect",
    "al_node_send",
    "al_pmap",
    "al_pfold",
    "al_abs",
    "al_min",
    "al_max",
    "al_sqrt",
    "al_floor",
    "al_ceil",
    "al_round",
    "al_jit_call"
  ];
}

/** Return C++20 standard types, prelude types, and runtime helper names that user definitions must not shadow. */
export function xarCppInternalNames(): XarStrset {
  return xarListToSet(
    xarAppendFast(
      [
        "AlVal",
        "AlSym",
        "AlPid",
        "AlPair",
        "AlMap",
        "AlBox",
        "std",
        "main",
        "int8_t",
        "int16_t",
        "int32_t",
        "int64_t",
        "uint8_t",
        "uint16_t",
        "uint32_t",
        "uint64_t",
        "size_t",
        "ptrdiff_t",
        "nullptr_t"
      ],
      xarCppHelperNames()
    )
  );
}

/** Eliminate reserved `__` double-underscore sequences inside a C++20 identifier candidate (`[lex.name]`). */
export function xarCppNoDunderLoop(s: unknown, i: unknown, n: unknown, seg: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    if (((acc === null) && (seg === 0n))) {
      return s;
    } else {
      return bytesConcat(reverse(xarCgeFlush(s, seg, i, acc)));
    }
  } else if (((al_at(s, i) === 95n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 95n))) {
    return xarCppNoDunderLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons("_x", xarCgeFlush(s, seg, i, acc)));
  } else {
    return xarCppNoDunderLoop(s, al_wrap((i + 1n)), n, seg, acc);
  }
}

/** Ensure a C++ identifier is non-empty, avoids reserved `__` / `_[A-Z]` / leading digits, and avoids C++ keywords and C macros. */
export function xarCppFixHead(s: unknown, kw: unknown): unknown {
  const s0 = (((al_len(s) === 0n) || al_truthy(xarCppAllUnderP(s, 0n, al_len(s)))) ? "v_" : s);
  const s1 = ((stringFind(s0, "__", 0n) >= 0n) ? xarCppNoDunderLoop(s0, 0n, al_len(s0), 0n, null) : s0);
  const c0 = al_at(s1, 0n);
  const s2 = (((c0 >= 48n) && (c0 <= 57n)) ? ("v_" + s1) : (((c0 === 95n) &&
    (al_len(s1) > 1n) &&
    al_truthy((() => {
      const c1 = al_at(s1, 1n);
      return (al_bool((c1 >= 65n)) && al_bool((c1 <= 90n)));
    })())) ? ("v" + s1) : s1));
  if (kw.has(s2)) {
    return (s2 + "_");
  } else {
    return s2;
  }
}

/** Compute the base snake_case C++ identifier for a raw symbol, preserving qualified `mod/member` as `mod::member`. */
export function xarCppSanitizeIdentBase(raw: unknown, kw: unknown): unknown {
  if (al_equal(raw, "_")) {
    return "_";
  } else {
    const n = al_len(raw);
    const sl = (
      (al_equal(raw, "/") ||
        al_equal(raw, "fx/") ||
        al_equal(raw, "f64/") ||
        al_equal(raw, "/=") ||
        (bytesFindByte(raw, 0n, 47n) < 0n))
        ? -1n
        : xarLastSlashLoop(raw, 0n, n, -1n)
    );
    if (((sl > 0n) &&
      (al_wrap((sl + 1n)) < n) &&
      al_truthy(xarQualPrefixOk(raw, al_sub(raw, 0n, sl), kw)))) {
      const pfx = al_sub(raw, 0n, sl);
      const mem = al_sub(raw, al_wrap((sl + 1n)), n);
      return (xarCppFmtModPath(pfx, kw) + "::" + xarCppSanitizeIdent(mem, kw));
    } else {
      return xarCppFixHead(xarSanLoop(raw, 0n, n, 0n, null, null, null), kw);
    }
  }
}

/** Look up the scanned original PascalCase declaration name for `raw` in `curmod` (preserving `IntList`, `GirKernel`, etc.). */
export function xarCppDeclPascal(raw: unknown, curmod: unknown, stbl: unknown, kw: unknown): unknown {
  const low = stringDowncase(raw);
  const qkey = ((curmod === null) ? low : (curmod + "/" + low));
  const hit = ((stbl === null) ? null : (stbl.get(("__pascal_" + qkey)) ?? null));
  const hit2 = (((hit === null) && (!(stbl === null))) ? (stbl.get(("__pascal_" + low)) ?? null) : hit);
  const base = (stringp(hit2) ? hit2 : xarPascalLoop(raw, 0n, al_len(raw), true, null));
  return xarCppFixHead(base, kw);
}

/** Collect user-defined function, macro, and `defvar` names across top-level and module forms to guard C++ prelude names. */
export function xarCppUserDefsLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const f = head(stk);
    const rest = tail(stk);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xarCppUserDefsLoop(rest, acc);
    } else if (((al_eq(head(f), sym("def")) ||
        al_eq(head(f), sym("defun")) ||
        al_eq(head(f), sym("def-")) ||
        al_eq(head(f), sym("defun-local"))) &&
      pairp(tail(f)) &&
      al_truthy(xarFnHdrP(head(tail(f)))))) {
      const [_fsym, fraw, _tps] = xarSplitFnHdr(head(tail(f)));
      return xarCppUserDefsLoop(rest, mapPut(acc, fraw, true));
    } else if (((al_eq(head(f), sym("defmacro")) || al_eq(head(f), sym("defvar"))) &&
      pairp(tail(f)) &&
      symbolp(head(tail(f))))) {
      return xarCppUserDefsLoop(rest, mapPut(acc, al_str(head(tail(f))), true));
    } else if ((al_eq(head(f), sym("module")) && pairp(tail(f)))) {
      return xarCppUserDefsLoop(xarAppendFast(tail(tail(f)), rest), acc);
    } else {
      return xarCppUserDefsLoop(rest, acc);
    }
  }
}

/** Mark slash-bearing top-level `def`/`defmacro`/`defvar` declarations with `tl:` so they never split as `mod::member`. */
export function xarCppTopSlashDefsLoop(forms: unknown, stbl: unknown, kw: unknown): unknown {
  if ((forms === null)) {
    return kw;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((!(pairp(f) && symbolp(head(f)) && pairp(tail(f))))) {
      return xarCppTopSlashDefsLoop(rem, stbl, kw);
    } else if (((al_eq(head(f), sym("def")) ||
        al_eq(head(f), sym("defun")) ||
        al_eq(head(f), sym("def-")) ||
        al_eq(head(f), sym("defun-local"))) &&
      al_truthy(xarFnHdrP(head(tail(f)))))) {
      const [_fsym, fraw, _tps] = xarSplitFnHdr(head(tail(f)));
      return xarCppTopSlashDefsLoop(rem, stbl, ((bytesFindByte(fraw, 0n, 47n) >= 0n) ? xarTopSlashMarkOne(fraw, stbl, kw) : kw));
    } else if (((al_eq(head(f), sym("defmacro")) || al_eq(head(f), sym("defvar"))) && symbolp(head(tail(f))))) {
      const raw = al_str(head(tail(f)));
      return xarCppTopSlashDefsLoop(rem, stbl, ((bytesFindByte(raw, 0n, 47n) >= 0n) ? xarTopSlashMarkOne(raw, stbl, kw) : kw));
    } else {
      return xarCppTopSlashDefsLoop(rem, stbl, kw);
    }
  }
}

/** Build the per-program C++20 keyword, `tl:` slash-def, `scache`, and injective mangling table. */
export function xarCppBuildMangle(forms: unknown, stbl: unknown): unknown {
  const kw00 = mapPut(xarCppKwMap(), "qm-on", true);
  const kw01 = xarTopSlashMarks(stbl, xarMergeMap(kw00, xarQualModsLoop(forms, new Map())));
  const kw0 = xarCppTopSlashDefsLoop(forms, stbl, kw01);
  const names0 = xarCollectSyms(forms, null, new Map(), null);
  const names = xarAppendFast(names0, xarSynthCtorNames(forms, xarNameSet(names0, new Map()), null));
  const udefs = xarCppUserDefsLoop(forms, new Map());
  const inames = xarCppInternalNames();
  const res0 = mapPut(xarListToSet(xarCppHelperNames()), "_", true);
  const taken0 = xarMarkInternal(mapKeys(inames), res0);
  const kw1 = xarMangleMarksPfx(mapKeys(inames), "int: ", kw0);
  const [bases, bmap] = xarCppMangleBasesAndMap(names, kw0, new Map(), new Map());
  const [taken, ov, scache] = xarCppMangleAssign2(names, kw0, bases, bmap, taken0, new Map(), new Map(), udefs);
  return mapPut(xarMangleMarks(mapKeys(taken), xarMergeMap(kw1, ov)), sym("scache"), scache);
}

/** Format a top-level function name for C++20 (`main` is already reserved to `main_` via `xar-cpp-kw-map`). */
export function xarCppFnNameFor(raw: unknown, _curmod: unknown, kw: unknown): unknown {
  return xarCppSanitizeIdent(raw, kw);
}

/** Resolve a type or ADT variant name to its C++20 PascalCase identifier, qualifying cross-namespace inline modules with `::`. */
export function xarCppLookupPascal(raw: unknown, env: unknown, stbl: unknown, kw: unknown): unknown {
  const cm = ((env === null) ? null : xarEnvCurmod(env));
  const [tmod, mem] = xarResolveModSym(raw, true, env, stbl);
  if ((!(tmod === null))) {
    const qlow = (tmod + "/" + stringDowncase(mem));
    const hit = ((stbl === null) ? null : (stbl.get(("__pascal_" + qlow)) ?? null));
    const mbase = xarCppFixHead(((hit === null) ? xarPascalLoop(mem, 0n, al_len(mem), true, null) : hit), kw);
    if ((al_equal(cm, tmod) && (!(al_truthy((stbl.get("__cpp_erasure") ?? null)))))) {
      return mbase;
    } else {
      return (xarCppFmtModPath(tmod, kw) + "::" + mbase);
    }
  } else {
    const n = al_len(raw);
    const sl = (
      (al_equal(raw, "/") ||
        al_equal(raw, "fx/") ||
        al_equal(raw, "f64/") ||
        al_equal(raw, "/=") ||
        (bytesFindByte(raw, 0n, 47n) < 0n))
        ? -1n
        : xarLastSlashLoop(raw, 0n, n, -1n)
    );
    if (((sl > 0n) &&
      (al_wrap((sl + 1n)) < n) &&
      al_truthy(xarQualPrefixOk(raw, al_sub(raw, 0n, sl), kw)))) {
      const pfx = al_sub(raw, 0n, sl);
      const mem_2 = al_sub(raw, al_wrap((sl + 1n)), n);
      const low = stringDowncase(raw);
      const hit = ((stbl === null) ? null : (stbl.get(("__pascal_" + low)) ?? null));
      const mbase = ((hit === null) ? xarPascalLoop(mem_2, 0n, al_len(mem_2), true, null) : hit);
      return (xarCppFmtModPath(pfx, kw) + "::" + xarCppFixHead(mbase, kw));
    } else {
      const low = stringDowncase(raw);
      const hit = ((stbl === null) ? null : (stbl.get(("__pascal_" + low)) ?? null));
      const base = ((hit === null) ? xarPascalLoop(raw, 0n, al_len(raw), true, null) : hit);
      return xarCppFixHead(base, kw);
    }
  }
}

/** Resolve a symbol reference in C++20 by checking local bindings, inline namespaces (`mod::fn`), and injective mangling. */
export function xarCppEnvLookup(raw: unknown, env: unknown, stbl: unknown): unknown {
  const hit = (xarEnvRmap(env).get(raw) ?? null);
  if (al_truthy(hit)) {
    return hit;
  } else {
    const kw = xarEnvKw(env);
    const cm = xarEnvCurmod(env);
    if (((bytesFindByte(raw, 0n, 47n) < 0n) &&
      al_truthy((() => {
        const uq = xarEnvUnqual(env);
        return (al_bool((uq === null)) || al_bool((!uq.has(stringDowncase(raw)))));
      })()))) {
      return xarCppSanitizeIdent(raw, kw);
    } else {
      const [tmod, mem] = xarResolveModSym(raw, null, env, stbl);
      if ((!(tmod === null))) {
        const mfn = xarCppSanitizeIdent(mem, kw);
        if (((!(cm === null)) && al_equal(cm, tmod))) {
          return mfn;
        } else {
          return (xarCppFmtModPath(tmod, kw) + "::" + mfn);
        }
      } else {
        return xarCppSanitizeIdent(raw, kw);
      }
    }
  }
}

/** Pre-register top-level or module function names in the C++20 used-identifier set before rendering bodies. */
export function xarCppCollectTopDefs(forms: unknown, kw: unknown, curmod: unknown, used: unknown): unknown {
  if ((forms === null)) {
    return used;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      (xarProperListLen(f) >= 3n) &&
      (((al_eq(head(f), sym("defun")) ||
            al_eq(head(f), sym("defun-local")) ||
            al_eq(head(f), sym("def")) ||
            al_eq(head(f), sym("def-"))) &&
          al_truthy(xarFnHdrP(head(tail(f))))) ||
        (al_eq(head(f), sym("defmacro")) && symbolp(head(tail(f))))))) {
      const [_fsym, fraw, _tps] = xarSplitFnHdr(head(tail(f)));
      return xarCppCollectTopDefs(rem, kw, curmod, mapPut(used, xarCppFnNameFor(fraw, curmod, kw), true));
    } else {
      return xarCppCollectTopDefs(rem, kw, curmod, used);
    }
  }
}

/** Populate the C++20 lexical rename map with top-level/module function and macro bindings. */
export function xarCppSeedDefNames(forms: unknown, rmap: unknown, kw: unknown, curmod: unknown): unknown {
  if ((forms === null)) {
    return rmap;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      (xarProperListLen(f) >= 3n) &&
      (((al_eq(head(f), sym("def")) ||
            al_eq(head(f), sym("defun")) ||
            al_eq(head(f), sym("def-")) ||
            al_eq(head(f), sym("defun-local"))) &&
          al_truthy(xarFnHdrP(head(tail(f))))) ||
        (al_eq(head(f), sym("defmacro")) && symbolp(head(tail(f))))))) {
      const [_fsym, raw, _tps] = xarSplitFnHdr(head(tail(f)));
      return xarCppSeedDefNames(tail(forms), mapPut(rmap, raw, xarCppFnNameFor(raw, curmod, kw)), kw, curmod);
    } else {
      return xarCppSeedDefNames(tail(forms), rmap, kw, curmod);
    }
  }
}

/** Seed a C++20 scope environment with top-level or namespace definition names and used-identifier reservations. */
export function xarCppEnvSeedTopDefs(forms: unknown, env: unknown): unknown {
  const kw = xarEnvKw(env);
  const cm = xarEnvCurmod(env);
  const u1 = xarCppCollectTopDefs(forms, kw, cm, xarEnvUsed(env));
  const rm = xarCppSeedDefNames(forms, xarEnvRmap(env), kw, cm);
  return [rm, u1, kw, cm, xarEnvAliases(env), xarEnvUnqual(env)];
}

/** Pick a collision-free C++20 template parameter name, preferring `<Base>T` (e.g. `OkT`, `ErrT`) before numeric suffixes. */
export function xarCppTparamFresh(base: unknown, taken: unknown): unknown {
  const candT = (base + "T");
  if ((!taken.has(candT))) {
    return candT;
  } else {
    return xarTparamFresh(base, 2n, taken);
  }
}

/** Insert a list of string names into a `taken` set map. */
export function xarCppAddStrSet(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    return xarCppAddStrSet(tail(xs), mapPut(m, head(xs), true));
  }
}

/** Disambiguate C++20 template type parameters against prelude types, scope type declarations, and declaring struct/variant names. */
export function xarCppDisambigTparamsLoop(tps: unknown, kw: unknown, taken: unknown, accVs: unknown, tpmap: unknown): unknown {
  if ((tps === null)) {
    return [reverse(accVs), tpmap];
  } else {
    const tp = head(tps);
    const base = xarCppPascalIdent(tp, kw);
    const chosen = (taken.has(base) ? xarCppTparamFresh(base, taken) : base);
    const ntaken = mapPut(taken, chosen, true);
    const ntpmap = (tpmap.has(tp) ? tpmap : mapPut(tpmap, tp, chosen));
    return xarCppDisambigTparamsLoop(tail(tps), kw, ntaken, cons(chosen, accVs), ntpmap);
  }
}

/** Convert C++20 generic header parameters into distinct `typename` names that never shadow declared structs, ADTs, or variants. */
export function xarCppDisambigTparams(tps: unknown, kw: unknown, env: unknown, stbl: unknown, extraNames: unknown): unknown {
  const [vtps, _evs] = xarPartitionTparams(tps);
  if ((vtps === null)) {
    return [null, null];
  } else {
    const cm = ((env === null) ? null : xarEnvCurmod(env));
    const topTs = ((stbl === null) ? null : (stbl.get("__cpp_decl_types_top") ?? null));
    const modTs = (((stbl === null) || (cm === null)) ? null : (stbl.get(("__cpp_decl_types_" + cm)) ?? null));
    const t0 = ((topTs === null) ? new Map() : topTs);
    const t1 = ((modTs === null) ? t0 : xarMergeMap(t0, modTs));
    const t2 = xarCppAddStrSet(["AlVal", "AlSym", "AlPid", "AlPair", "AlMap", "AlBox", "Std"], t1);
    const taken = xarCppAddStrSet(extraNames, t2);
    return xarCppDisambigTparamsLoop(vtps, kw, taken, null, new Map());
  }
}

/** Resolve explicitly qualified projection owners through module import aliases. */
// local
function xarCppProjectionOwner(ty: unknown, env: unknown, stbl: unknown): unknown {
  if ((al_truthy(stbl) && pairp(ty) && symbolp(head(ty)))) {
    const raw = stringDowncase(al_str(head(ty)));
    const home = xarKeyMod(raw);
    if (al_truthy(home)) {
      const aliases = (al_truthy(env) ? xarEnvAliases(env) : null);
      return (stbl.get(("__t15_assoc_" + (al_truthy(aliases) ? al_map_get_or(aliases, home, home) : home) + "/" + xarKeyBase(raw))) ?? null);
    } else {
      return xarT15ProjectionTrait(ty, stbl);
    }
  } else {
    return null;
  }
}

/** Spell a projection as a member of its owning trait specialization. */
// local
function xarCppRenderProjection(ty: unknown, owner: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown): string {
  const tname = xarCppTraitNameIn(al_str(owner), env, stbl, kw);
  const aname = xarCppPascalIdent(xarKeyBase(al_str(head(ty))), kw);
  const targs = xarStripBlkCmtsList(xarCppRenderTypeList(tail(ty), kw, env, stbl, tpset, null), null);
  return ("typename " + tname + "<" + stringJoin(targs, ", ") + ">::" + aname);
}

/** Compare specialization arguments after resolving source aliases in the impl's scope. */
export function xarCppErasedT15ImplKey(rec: unknown, owner: string, st: unknown): string {
  const f = xarImplRecForm(rec);
  const kw = xarCppKwMap();
  const env = xarImplRecEnv(rec, [new Map(), new Map(), kw]);
  const inner = mapPut(mapPut(mapPut(st, "scope", al_or(xarImplRecMod(rec), () => "")), "imports", xarEnvToModCtx(env)), "match-impl", true);
  const stbl = mapPut(mapPut((st.get("renderer-stbl") ?? null), "__cpp_erasure", true), "__t11_int_name", "int64_t");
  const vars = xarT15BindingSet(xarImplCons(f));
  const types = xarMapList(
    xarT15ImplTypes(f),
    ((ty) => {
      return xarT15ResolveType(ty, inner, 0n);
    })
  );
  return (owner + "/" + stringJoin(xarStripBlkCmtsList(xarCppRenderTypeList(types, kw, env, stbl, vars, null), null), ","));
}

/** Compare unjoined constructor names to distinguish a label clash from shared generic heads. */
// local
function xarCppT15LabelHeads(types: unknown): unknown {
  return xarMapList(
    types,
    ((ty) => {
      return stringDowncase(al_str((pairp(ty) ? head(ty) : ty)));
    })
  );
}

/** Reject different impl labels that collapse to the same shared witness name. */
export function xarCppCheckT15Labels(f: unknown, owner: string, st: unknown, seen: unknown): unknown {
  const types = xarT15ImplTypes(f);
  const key = ("witness/" + owner + "/" + xarT15WitnessRaw(owner, types));
  const old = (seen.get(key) ?? null);
  if ((al_truthy(old) &&
    (!(al_equal(xarCppT15LabelHeads(types), xarCppT15LabelHeads(xarT15ImplTypes(old))))))) {
    return xarT15ErasureError(f, old, owner, st);
  } else {
    return mapPut(seen, key, f);
  }
}

/** Translate an Alien gradual type into idiomatic C++20 type syntax (`int64_t`, `double`, `std::vector`, `std::optional`, `AlBox`, etc.). */
export function xarCppRenderTypeTp(ty0: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown): unknown {
  const ty = xarCanonOrNilTy(ty0);
  const owner = xarCppProjectionOwner(ty, env, stbl);
  const effTp = xarEffTpset(tpset, stbl);
  const boxSet = ((stbl === null) ? null : (stbl.get("__cpp_box_types") ?? null));
  if (al_truthy(xarT12SymLitP(ty))) {
    return xarT12SymUnionAlsym([xarT12SymLitName(ty)]);
  } else if (al_truthy(xarT12RefineP(ty, stbl, xarEnvToModCtx(env)))) {
    return xarT12RefineDecorate(
      xarCppRenderTypeTp(xarT12RefineBase(ty), kw, env, stbl, tpset),
      xarT12RefineNote(ty),
      "cpp"
    );
  } else if (al_truthy(xarT15RecordP(ty))) {
    return xarT15RenderRecord(ty, "cpp", kw, env, stbl, effTp);
  } else if (al_truthy(xarT18bDynTypeP(ty))) {
    return xarT18bRenderDynType(ty, "cpp", kw, env, stbl, effTp);
  } else if (al_truthy(owner)) {
    return xarCppRenderProjection(ty, owner, kw, env, stbl, effTp);
  } else if (symbolp(ty)) {
    const [isb, nm] = xarStripBang(stringDowncase(al_str(ty)));
    const rawSym = (al_truthy(isb) ? al_sub(al_str(ty), 1n, al_len(al_str(ty))) : al_str(ty));
    if (((!(effTp === null)) && effTp.has(nm))) {
      const hit = (effTp.get(nm) ?? null);
      if (stringp(hit)) {
        return hit;
      } else {
        return xarCppPascalIdent(nm, kw);
      }
    } else if (al_truthy(xarStrEq2(nm, "i64", "fixnum"))) {
      return "int64_t";
    } else if (al_equal(nm, "int")) {
      return xarT11IntName(stbl, "cpp");
    } else if (al_truthy(xarStrEq2(nm, "num", "number"))) {
      return "AlVal";
    } else if (al_equal(nm, "i32")) {
      return "int32_t";
    } else if (al_equal(nm, "u32")) {
      return "uint32_t";
    } else if (al_equal(nm, "u64")) {
      return "uint64_t";
    } else if (al_equal(nm, "u8")) {
      return "uint8_t";
    } else if (al_truthy(xarStrEq2(nm, "f64", "float"))) {
      return "double";
    } else if (al_equal(nm, "f32")) {
      return "float";
    } else if (al_truthy(xarStrEq2(nm, "bool", "boolean"))) {
      return "bool";
    } else if ((al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice"))) {
      return "std::string";
    } else if (al_truthy(xarStrEq2(nm, "sym", "symbol"))) {
      return "AlSym";
    } else if (al_equal(nm, "f64-vec")) {
      return "std::vector<double>";
    } else if (al_equal(nm, "i64-vec")) {
      return "std::vector<int64_t>";
    } else if (al_equal(nm, "f32-vec")) {
      return "std::vector<float>";
    } else if (al_equal(nm, "i32-vec")) {
      return "std::vector<int32_t>";
    } else if (al_equal(nm, "u8-vec")) {
      return "std::vector<uint8_t>";
    } else if (al_equal(nm, "pid")) {
      return "AlPid<>";
    } else if ((al_equal(nm, "any") || al_equal(nm, "val") || al_equal(nm, "t"))) {
      return "AlVal";
    } else if ((al_equal(nm, "list") || al_equal(nm, "vec") || al_equal(nm, "vector") || al_equal(nm, "pvec"))) {
      return "std::vector<AlVal>";
    } else if (al_equal(nm, "map")) {
      return "AlMap";
    } else if (al_equal(nm, "pair")) {
      return "AlPair";
    } else if (al_equal(nm, "tuple")) {
      return "std::vector<AlVal>";
    } else if (al_equal(nm, "future")) {
      return "AlVal";
    } else {
      const res = xarCppLookupPascal(rawSym, env, stbl, kw);
      if (((!(boxSet === null)) && boxSet.has(nm))) {
        return ("AlBox<" + res + ">");
      } else {
        return res;
      }
    }
  } else if ((pairp(ty) && symbolp(head(ty)))) {
    const [_isb, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
    const args = xarStripEffTypeArgs(tail(ty), hn, stbl, xarEnvToModCtx(env));
    const stblNobox = ((boxSet === null) ? stbl : mapPut(stbl, "__cpp_box_types", null));
    if (al_equal(hn, "?")) {
      const inner = (pairp(args) ? xarCppRenderTypeTp(head(args), kw, env, stbl, tpset) : "AlVal");
      return ("std::optional<" + inner + ">");
    } else if (al_equal(hn, "tuple")) {
      const ts = xarCppRenderTypeList(args, kw, env, stbl, tpset, null);
      if ((ts === null)) {
        return "std::vector<AlVal>";
      } else {
        return ("std::tuple<" + stringJoin(ts, ", ") + ">");
      }
    } else if (al_equal(hn, "future")) {
      return "AlVal";
    } else if ((al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "pvec"))) {
      const elem = (pairp(args) ? xarCppRenderTypeTp(head(args), kw, env, stblNobox, tpset) : "AlVal");
      const vlen = (al_equal(hn, "list") ? -1n : xarVecTailLen(args));
      const slen = xarT12LenIdent((al_equal(hn, "list") ? "" : xarT12VecTailLenSym(args, stbl, effTp)), kw);
      if ((al_len(slen) > 0n)) {
        return ("std::vector<" + elem + ">" + xarT12LenCmtS(slen));
      } else if ((vlen < 0n)) {
        return ("std::vector<" + elem + ">");
      } else {
        return ("std::vector<" + elem + ">" + xarLenCmt(vlen));
      }
    } else if (al_truthy(xarPrimVecHeadP(hn))) {
      const vlen = xarPrimVecLen(args);
      const slen = xarT12LenIdent(xarT12PrimVecLenSym(args, stbl, effTp), kw);
      if ((al_len(slen) > 0n)) {
        return ("std::vector<" + xarCppPrimVecElem(hn) + ">" + xarT12LenCmtS(slen));
      } else if ((vlen < 0n)) {
        return xarCppRenderTypeTp(head(ty), kw, env, stbl, tpset);
      } else {
        return ("std::vector<" + xarCppPrimVecElem(hn) + ">" + xarLenCmt(vlen));
      }
    } else if (al_equal(hn, "map")) {
      const kt = (pairp(args) ? xarCppRenderTypeTp(head(args), kw, env, stblNobox, tpset) : "AlVal");
      const vt = (
        (pairp(args) && pairp(tail(args)))
          ? xarCppRenderTypeTp(head(tail(args)), kw, env, stblNobox, tpset)
          : "AlVal"
      );
      return ("std::unordered_map<" + kt + ", " + vt + ">");
    } else if (al_equal(hn, "pair")) {
      const at = (pairp(args) ? xarCppRenderTypeTp(head(args), kw, env, stbl, tpset) : "AlVal");
      const bt = (
        (pairp(args) && pairp(tail(args)))
          ? xarCppRenderTypeTp(head(tail(args)), kw, env, stbl, tpset)
          : "AlVal"
      );
      return ("std::pair<" + at + ", " + bt + ">");
    } else if (al_equal(hn, "values")) {
      const ts = xarCppRenderTypeList(args, kw, env, stbl, tpset, null);
      if ((ts === null)) {
        return "AlVal";
      } else if ((tail(ts) === null)) {
        return head(ts);
      } else {
        return ("std::tuple<" + stringJoin(ts, ", ") + ">");
      }
    } else if (al_truthy(xarStrEq2(hn, "fn", "function"))) {
      const ps = (
        (pairp(args) && al_truthy(xarProperListP(head(args))))
          ? xarCppRenderTypeList(head(args), kw, env, stblNobox, tpset, null)
          : null
      );
      const rt = (
        (pairp(args) && pairp(tail(args)))
          ? xarCppRenderRetTypeTp(head(tail(args)), kw, env, stblNobox, tpset)
          : "AlVal"
      );
      return ("std::function<" + rt + "(" + stringJoin(ps, ", ") + ")>");
    } else if (al_equal(hn, "struct")) {
      if ((pairp(args) && (tail(args) === null))) {
        return xarCppRenderTypeTp(head(args), kw, env, stbl, tpset);
      } else {
        return "AlVal";
      }
    } else if (al_equal(hn, "or")) {
      const sn = xarT12SymUnionNames(xarFlattenOrArgs(args));
      if ((!(sn === null))) {
        return xarT12SymUnionAlsym(sn);
      } else {
        const ts = xarDedupStrs(xarStripBlkCmtsList(xarCppRenderTypeList(xarFlattenOrArgs(args), kw, env, stbl, tpset, null), null));
        if ((ts === null)) {
          return "AlVal";
        } else if ((tail(ts) === null)) {
          return head(ts);
        } else {
          return ("AlVal /* " + stringJoin(ts, " | ") + " */");
        }
      }
    } else if (al_equal(hn, "pid")) {
      if (pairp(args)) {
        return ("AlPid<" + xarCppRenderTypeTp(head(args), kw, env, stbl, tpset) + ">");
      } else {
        return "AlPid<>";
      }
    } else {
      const cname = xarCppLookupPascal(al_str(head(ty)), env, stbl, kw);
      const ts = xarCppRenderTypeList(args, kw, env, stblNobox, effTp, null);
      const res = ((ts === null) ? cname : (cname + "<" + stringJoin(ts, ", ") + ">"));
      if (((!(boxSet === null)) && boxSet.has(hn))) {
        return ("AlBox<" + res + ">");
      } else {
        return res;
      }
    }
  } else {
    return "AlVal";
  }
}

/** Format a C++20 function return type, mapping `(values ...)` annotations to `std::tuple<...>`. */
export function xarCppRenderRetTypeTp(ty: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown): unknown {
  return xarCppRenderTypeTp(ty, kw, env, stbl, tpset);
}

/** Build a concrete `std::tuple<AlVal, ...>` return type of arity `n` so inferred multi-return functions never emit deduced `auto` prototypes. */
export function xarCppTupleAlvalLoop(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return ("std::tuple<" + stringJoin(acc, ", ") + ">");
  } else {
    return xarCppTupleAlvalLoop(al_wrap((n - 1n)), cons("AlVal", acc));
  }
}

/** C++ name of a trait concept resolved in `env`, qualifying cross-namespace traits as `m::Ord`. */
export function xarCppTraitNameIn(traw: string, env: unknown, stbl: unknown, kw: unknown): string {
  const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
  const tmod = xarTraitKeyMod(tkey, stbl);
  const tbase = xarTraitKeyBase(tkey, stbl);
  const pbase = xarPascalIdent(al_map_get_or(stbl, ("__trait_pascal_" + tkey), tbase), kw);
  const cm = ((env === null) ? null : xarEnvCurmod(env));
  if (((!(tmod === null)) && (!(al_equal(cm, tmod))))) {
    return (xarCppFmtModPath(tmod, kw) + "::" + pbase);
  } else {
    return pbase;
  }
}

/** C++ name of a trait concept without module scope. */
export function xarCppTraitName(traw: string, stbl: unknown, kw: unknown): string {
  return xarCppTraitNameIn(traw, null, stbl, kw);
}

/**
 * Per-method parameter name of a concept requirement (`m2_y`), so two methods declaring the same
 * parameter name with different types never collapse into one unsatisfiable requirement.
 */
export function xarCppConceptPname(mraw: string, pname: string, kw: unknown): string {
  return xarCppSanitizeIdent((stringDowncase(mraw) + "-" + pname), kw);
}

/** Collect the `Type name` parameters one trait method contributes to a concept's `requires` clause. */
export function xarCppConceptParamsOne(params: unknown, mraw: string, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: unknown): unknown {
  if ((!pairp(params))) {
    return acc;
  } else {
    const [psym, hasTy, ty] = xarSplitTypedItem(head(params));
    return xarCppConceptParamsOne(tail(params), mraw, env, stbl, kw, tpset, cons(
      ((al_truthy(hasTy) ? xarCppRenderTypeTp(ty, kw, env, stbl, tpset) : "AlVal") + " " + xarCppConceptPname(mraw, al_str(psym), kw)),
      acc
    ));
  }
}

/** Walk every trait method, gathering the `requires` parameter list of the generated concept. */
export function xarCppConceptParams(ms: unknown, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, seen: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const [mraw, params, _hr, _rt] = xarTraitMethodParts(head(ms));
    return xarCppConceptParams(tail(ms), env, stbl, kw, tpset, seen, xarCppConceptParamsOne(params, mraw, env, stbl, kw, tpset, acc));
  }
}

/**
 * Alien name a C++ impl method is rendered under: its own name, which the overload set keys on, or
 * a trait-qualified name when an ordinary function in that module already owns that name.
 */
export function xarCppMethodRaw(tkey: string, mraw: string, stbl: unknown): string {
  const mlow = stringDowncase(mraw);
  if (al_truthy(xarTraitOwnsMethodP(tkey, mlow, stbl))) {
    return mraw;
  } else {
    return (xarSlashToDash(tkey) + "-" + mlow);
  }
}

/**
 * Render one C++20 impl member's comment-stripped parameter-type list so overloads whose C++ types
 * collapse (zero-arg methods, different-length `std::vector<T>` impls, or `int` beside `i64`, both
 * `int64_t`) can be detected.
 */
export function xarCppMemberPtysLoop(params: unknown, kw: unknown, env: unknown, stbl: unknown, acc: XarStrlist): string {
  if ((!pairp(params))) {
    return stringJoin(reverse(acc), ",");
  } else {
    const [_ps, hasTy, ty] = xarSplitTypedItem(head(params));
    const ts0 = (al_truthy(hasTy) ? xarStripBlkCmts(xarCppRenderType(ty, kw, env, stbl)) : "auto");
    const ts = (al_equal(ts0, xarT11IntName(stbl, "cpp")) ? "int64_t" : ts0);
    return xarCppMemberPtysLoop(tail(params), kw, env, stbl, cons(ts, acc));
  }
}

/** Canonical C++ overload signature key of an impl member (`name(T1,T2)` with `/ * len=N * /` stripped). */
export function xarCppMemberSigKey(d: unknown, tkey: string, env: unknown, stbl: unknown): string {
  const base = xarCppMethodRaw(tkey, xarImplMemberName(d), stbl);
  const kw = xarEnvKw(env);
  const [params, _hr, _rt] = xarDefSigParts(d);
  return (stringDowncase(base) + "(" + xarCppMemberPtysLoop(params, kw, env, stbl, null) + ")");
}

/** Check whether any member of one impl shares the given C++ overload signature key. */
export function xarCppImplHasSigP(ds: unknown, sig: string, tkey: string, env: unknown, stbl: unknown): boolean {
  if ((ds === null)) {
    return null;
  } else if (al_equal(xarCppMemberSigKey(head(ds), tkey, env, stbl), sig)) {
    return true;
  } else {
    return xarCppImplHasSigP(tail(ds), sig, tkey, env, stbl);
  }
}

/**
 * Effective C++ namespace module for an impl written in `imod` for trait `tkey`: top-level caller
 * impls reopen the trait's module namespace so they share overload resolution with its own impls.
 */
export function xarCppEffImplMod(imod: unknown, tkey: string, stbl: unknown): unknown {
  const tmod = xarTraitKeyMod(tkey, stbl);
  if (((imod === null) && (!(tmod === null)))) {
    return tmod;
  } else {
    return imod;
  }
}

/**
 * True when an earlier impl record of trait `tkey` in the same effective C++ namespace (before
 * `(target, target-mod)`) already defines an overload with the same C++ parameter signature `sig`.
 */
export function xarCppEarlierHasSigP(recs: unknown, target: unknown, targetMod: unknown, sig: string, tkey: string, env: unknown, stbl: unknown): boolean {
  if ((recs === null)) {
    return null;
  } else {
    const rec = head(recs);
    const rf = xarImplRecForm(rec);
    const rm = xarImplRecMod(rec);
    const renv = xarImplRecEnv(rec, env);
    const sameNs = al_equal(xarCppEffImplMod(rm, tkey, stbl), xarCppEffImplMod(targetMod, tkey, stbl));
    if ((al_equal(rf, target) && al_equal(rm, targetMod))) {
      return null;
    } else if ((al_truthy(sameNs) && al_truthy(xarCppImplHasSigP(xarImplMembers(rf), sig, tkey, renv, stbl)))) {
      return true;
    } else {
      return xarCppEarlierHasSigP(tail(recs), target, targetMod, sig, tkey, env, stbl);
    }
  }
}

/** Test whether a C++20 parameter-type list contains at least one plain `bool` parameter. */
export function xarCppHasBoolPtyP(ptypes: unknown): boolean {
  if ((!pairp(ptypes))) {
    return null;
  } else if (al_equal(xarStripBlkCmts(head(ptypes)), "bool")) {
    return true;
  } else {
    return xarCppHasBoolPtyP(tail(ptypes));
  }
}

/**
 * True when a `bool` impl member should render its body under a per-impl helper and expose a
 * C++20 `std::same_as<bool> || std::same_as<std::nullptr_t>` forwarding template on the trait
 * method name, so string literals (`const char*`) bind to `std::string` instead of `bool` and
 * `nullptr` (`nil`) binds to `bool` instead of `std::string(nullptr)`.
 */
export function xarCppBoolWrapP(f: unknown, d: unknown, tkey: string, env: unknown, stbl: unknown): boolean {
  const [_traw, ty] = xarImplHdr(f);
  if ((!(al_equal(xarTyHeadLabel(ty), "bool")))) {
    return null;
  } else {
    const cm = xarEnvCurmod(env);
    const sig = xarCppMemberSigKey(d, tkey, env, stbl);
    const collides = xarCppEarlierHasSigP(xarTraitImplRecs(tkey, stbl), f, cm, sig, tkey, env, stbl);
    if (al_truthy(collides)) {
      return null;
    } else {
      const params = head(tail(tail(d)));
      if ((!((params === null) || pairp(params)))) {
        return null;
      } else {
        const [_pns, ptypes, hasRest, _pr, _up, _e1] = xarCppBindParams(params, null, env, stbl);
        return ((!al_truthy(hasRest)) ? xarCppHasBoolPtyP(ptypes) : null);
      }
    }
  }
}

/**
 * Assemble template parameters, `requires` clauses, wrapper parameters, and forwarding arguments
 * for a C++20 constrained `bool` trait overload.
 */
export function xarCppBoolWrapParts(pnames: unknown, ptypes: unknown, idx: bigint, accTp: unknown, accReq: unknown, accP: unknown, accArg: unknown): unknown {
  if (((!pairp(pnames)) || (!pairp(ptypes)))) {
    return [reverse(accTp), reverse(accReq), reverse(accP), reverse(accArg)];
  } else {
    const pn = head(pnames);
    const pt = head(ptypes);
    const isBool = al_equal(xarStripBlkCmts(pt), "bool");
    if (al_truthy(isBool)) {
      const tv = ("XarB" + al_str(idx));
      return xarCppBoolWrapParts(tail(pnames), tail(ptypes), al_wrap((idx + 1n)), cons(("typename " + tv), accTp), cons(
        ("(std::same_as<std::decay_t<" + tv + ">, bool> || std::same_as<std::decay_t<" + tv + ">, std::nullptr_t>)"),
        accReq
      ), cons((tv + " " + pn), accP), cons(("static_cast<bool>(" + pn + ")"), accArg));
    } else {
      return xarCppBoolWrapParts(tail(pnames), tail(ptypes), al_wrap((idx + 1n)), accTp, accReq, cons((pt + " " + pn), accP), cons(("std::move(" + pn + ")"), accArg));
    }
  }
}

/**
 * Emit the constrained inline forwarding template overload of one `bool` impl member so `const char*`
 * never beats `std::string` via pointer-to-bool conversion and `nullptr` dispatches to `bool`.
 */
export function xarCppBoolWrapDecl(f: unknown, d: unknown, tkey: string, env: unknown, stbl: unknown): string {
  const [_traw, ty] = xarImplHdr(f);
  const kw = xarEnvKw(env);
  const cm = xarEnvCurmod(env);
  const mraw = xarImplMemberName(d);
  const ovName = xarCppFnNameFor(xarCppMethodRaw(tkey, mraw, stbl), cm, kw);
  const helperName = xarCppFnNameFor((xarImplBaseRawIn(tkey, cm, ty) + "-" + stringDowncase(mraw)), cm, kw);
  const params = head(tail(tail(d)));
  const rest = tail(tail(tail(d)));
  const modCtx = xarEnvToModCtx(env);
  const [hasRet, rawRet, _hc, _cs, _rq, _en, _dc, body] = xarSplitDefunPartsEv(rest, null);
  const [retTyExpr, _hrp, _rpred] = (al_truthy(hasRet) ? xarSplitRetRefinementTp(rawRet, stbl, null, modCtx) : [null, null, null]);
  const [pnames, ptypes, _hasRest, _pr, _up, env1] = xarCppBindParams(params, null, env, stbl);
  const inferredMv = (al_truthy(hasRet) ? 0n : xarCppBodyValuesArity(body));
  const retAnn = (al_truthy(hasRet) ? xarCppRenderRetTypeTp(retTyExpr, kw, env1, stbl, null) : ((inferredMv >= 2n) ? xarCppTupleAlvalLoop(inferredMv, null) : "AlVal"));
  const [tps, reqs, wps, wargs] = xarCppBoolWrapParts(pnames, ptypes, 0n, null, null, null, null);
  return ("template <" + stringJoin(tps, ", ") + ">\n" + "requires (" + stringJoin(reqs, " && ") + ")\n" + "[[nodiscard]] inline " + retAnn + " " + ovName + "(" + stringJoin(wps, ", ") + ") {\n" + "  return " + helperName + "(" + stringJoin(wargs, ", ") + ");\n" + "}\n");
}

/**
 * Rename one C++20 impl member when its trait does not own the bare method name, when an earlier
 * impl in the same namespace claims the same overload signature, when a cross-namespace impl lives
 * in another module's namespace, or when a `bool` impl member is fronted by a forwarding template;
 * a parameterized impl's own type variables ride along on every shape.
 */
export function xarCppImplMemberFor(f: unknown, d: unknown, tkey: string, env: unknown, stbl: unknown): unknown {
  const cm = xarEnvCurmod(env);
  const tmod = xarTraitKeyMod(tkey, stbl);
  const crossNs = (al_bool((!(cm === null))) && (al_bool((!(tmod === null))) && al_bool((!(al_equal(cm, tmod))))));
  const mraw = xarImplMemberName(d);
  const cs = xarMapList(
    xarImplCons(f),
    ((c) => {
      return head(c);
    })
  );
  const sig = xarCppMemberSigKey(d, tkey, env, stbl);
  const collides = xarCppEarlierHasSigP(xarTraitImplRecs(tkey, stbl), f, cm, sig, tkey, env, stbl);
  if ((al_truthy(crossNs) || al_truthy(collides) || al_truthy(xarCppBoolWrapP(f, d, tkey, env, stbl)))) {
    const [_traw, ty] = xarImplHdr(f);
    return xarImplMemberRename(xarImplBaseRawIn(tkey, cm, ty), d, cs);
  } else if (al_truthy(xarTraitOwnsMethodP(tkey, stringDowncase(mraw), stbl))) {
    return xarImplMemberGeneric(d, cs);
  } else {
    return xarImplMemberGeneric(
      cons(head(d), cons(stringToSymbol(xarCppMethodRaw(tkey, mraw, stbl)), tail(tail(d)))),
      cs
    );
  }
}

/** Rename every member of an impl that needs a trait-qualified or collision-disambiguated C++ name. */
export function xarCppImplMembersNamed(f: unknown, tkey: string, env: unknown, stbl: unknown): unknown {
  return xarMapList(
    xarImplMembers(f),
    ((d) => {
      return xarCppImplMemberFor(f, d, tkey, env, stbl);
    })
  );
}

/** Emit one `{ m(x, y) } -> std::convertible_to<R>;` requirement per trait method. */
export function xarCppConceptReqs(ms: unknown, tkey: string, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: XarStrlist): string {
  if ((ms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const [mraw, params, hasRet, ret] = xarTraitMethodParts(head(ms));
    const call = (xarCppFnNameFor(xarCppMethodRaw(tkey, mraw, stbl), xarEnvCurmod(env), kw) + "(" + xarCppConceptArgs(params, mraw, kw, null) + ")");
    return xarCppConceptReqs(tail(ms), tkey, env, stbl, kw, tpset, cons(
      (
        al_truthy(hasRet)
          ? ("  { " + call + " } -> std::convertible_to<" + xarCppRenderRetTypeTp(ret, kw, env, stbl, tpset) + ">;\n")
          : ("  { " + call + " };\n")
      ),
      acc
    ));
  }
}

/** Argument names of one trait method, as the concept's requirement spells them. */
export function xarCppConceptArgs(params: unknown, mraw: string, kw: unknown, acc: XarStrlist): string {
  if ((!pairp(params))) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const [psym, _ht, _ty] = xarSplitTypedItem(head(params));
    return xarCppConceptArgs(tail(params), mraw, kw, cons(xarCppConceptPname(mraw, al_str(psym), kw), acc));
  }
}

/** Emit prototypes (and constrained `bool` forwarding templates) for every member of one impl. */
export function xarCppImplProtosFor(f: unknown, ds: unknown, tkey: string, env: unknown, stbl: unknown, acc: XarStrlist): string {
  if ((ds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const d = head(ds);
    const named = xarCppImplMemberFor(f, d, tkey, env, stbl);
    const proto = xarCppRenderDefunProto(named, "pub", env, stbl);
    const wrap = (
      al_truthy(xarCppBoolWrapP(f, d, tkey, env, stbl))
        ? xarCppBoolWrapDecl(f, d, tkey, env, stbl)
        : ""
    );
    return xarCppImplProtosFor(f, tail(ds), tkey, env, stbl, cons((proto + wrap), acc));
  }
}

/** Emit constrained `bool` forwarding templates for an orphan impl whose trait was not declared here. */
export function xarCppImplBoolWraps(f: unknown, ds: unknown, tkey: string, env: unknown, stbl: unknown, acc: XarStrlist): string {
  if ((ds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const d = head(ds);
    const wrap = (
      al_truthy(xarCppBoolWrapP(f, d, tkey, env, stbl))
        ? (xarCppBoolWrapDecl(f, d, tkey, env, stbl) + "\n")
        : ""
    );
    return xarCppImplBoolWraps(f, tail(ds), tkey, env, stbl, ((al_len(wrap) === 0n) ? acc : cons(wrap, acc)));
  }
}

/**
 * Hoist prototypes of every impl record of a trait that lives in `want-mod` (including top-level
 * caller-side impls that reopen `namespace want-mod`) above its concept so constrained generics
 * inside the module see caller-side overloads during phase-1 lookup.
 */
export function xarCppTraitImplProtos(recs: unknown, tkey: string, wantMod: unknown, env: unknown, stbl: unknown, acc: XarStrlist): string {
  if ((recs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const rec = head(recs);
    const rf = xarImplRecForm(rec);
    const rm = xarImplRecMod(rec);
    const renv = xarImplRecEnv(rec, env);
    return xarCppTraitImplProtos(tail(recs), tkey, wantMod, env, stbl, (
      (al_equal(rm, wantMod) || ((rm === null) && (!(wantMod === null))))
        ? cons(xarCppImplProtosFor(rf, xarImplMembers(rf), tkey, renv, stbl, null), acc)
        : acc
    ));
  }
}

/** Prototypes of one impl's members. */
export function xarCppImplProtos(ds: unknown, env: unknown, stbl: unknown, acc: XarStrlist): string {
  if ((ds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xarCppImplProtos(tail(ds), env, stbl, cons(xarCppRenderDefunProto(head(ds), "pub", env, stbl), acc));
  }
}

/**
 * Render a Wave-T9C trait as a C++20 concept conjoined with its `:super` concepts: the impls provide
 * plain overloads, so the concept states exactly the call expressions a conforming type must support.
 */
export function xarCppRenderTraitEnv(f: unknown, env: unknown, stbl: unknown): unknown {
  if (al_truthy(xarT15TraitP(f))) {
    return (xarT18bTraitEffComment(f, "// ") + xarT15CppRenderTrait(f, env, stbl) + xarT18bCppDynCompanion(f, env, stbl));
  } else {
    const [traw, tyvar] = xarTraitHdr(f);
    const kw = xarEnvKw(env);
    const cm = xarEnvCurmod(env);
    const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
    const cname = xarCppTraitNameIn(traw, env, stbl, kw);
    const tvlow = (al_equal(tyvar, "") ? "a" : tyvar);
    const tv = xarPascalIdent(tvlow, kw);
    const tpset = mapPut(new Map(), tvlow, tv);
    const stblTp = xarStblWithTpset(stbl, tpset);
    const ms = xarTraitMethods(f);
    const protos = xarCppTraitImplProtos(xarTraitImplRecs(tkey, stbl), tkey, cm, env, stbl, null);
    const ps = xarCppConceptParams(ms, env, stblTp, kw, tpset, new Map(), null);
    const reqs = xarCppConceptReqs(ms, tkey, env, stblTp, kw, tpset, null);
    const sups = xarMapList(
      xarTraitSuperRaws(f),
      ((r) => {
        return (xarCppTraitNameIn(r, env, stbl, kw) + "<" + tv + ">");
      })
    );
    const supPfx = ((sups === null) ? "" : (stringJoin(sups, " && ") + ((al_len(reqs) === 0n) ? "" : " && ")));
    return (((al_len(protos) === 0n) ? "" : (protos + "\n")) + "// " + xarCppSanitizeComment(xarTraitNote(cname), null) + "\n" + xarT18bTraitEffComment(f, "// ") + (
      (sups === null)
        ? ""
        : ("// Supertraits: every " + cname + " type also satisfies " + stringJoin(sups, ", ") + ".\n")
    ) + "template <typename " + tv + ">\n" + (((al_len(reqs) === 0n) && (sups === null)) ? ("concept " + cname + " = true;\n\n") : ((al_len(reqs) === 0n) ? ("concept " + cname + " = " + supPfx + ";\n\n") : ("concept " + cname + " = " + supPfx + "requires" + ((al_len(ps) === 0n) ? "" : ("(" + ps + ")")) + " {\n" + reqs + "};\n\n"))) + (
      (xarTraitDefaults(f) === null)
        ? ""
        : ("// Default methods " + stringJoin(xarTraitDefaultLows(f), ", ") + ": an impl omitting one forwards to its shared constrained template.\n\n")
    ) + xarT18bCppDynCompanion(f, env, stbl));
  }
}

/** Spell a parameterized impl's constraints as `Eq<A> && Show<B>` for its requires note. */
export function xarCppConsNote(cs: unknown, stbl: unknown, kw: unknown): string {
  return stringJoin(
    xarFilter(
      xarMapList(
        cs,
        ((c) => {
          const tv = xarPascalIdent(stringDowncase(al_str(head(c))), kw);
          return stringJoin(
            xarMapList(
              tail(c),
              ((b) => {
                return (xarCppTraitName(al_str(b), stbl, kw) + "<" + tv + ">");
              })
            ),
            " && "
          );
        })
      ),
      ((x) => {
        return al_bool((al_len(x) > 0n));
      })
    ),
    " && "
  );
}

/**
 * Render a Wave-T9C impl in C++20: each member becomes a plain overload of the trait method; a
 * top-level impl for an inline module's trait reopens that namespace so `m::cmp` finds the overload.
 */
export function xarCppRenderImplEnv(f: unknown, env: unknown, stbl: unknown): unknown {
  if (al_truthy(xarT15ImplP(f, env, stbl))) {
    return xarT15CppRenderImpl(f, env, stbl);
  } else {
    const [traw, ty] = xarImplHdr(f);
    const kw = xarEnvKw(env);
    const cm = xarEnvCurmod(env);
    const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
    const tmod = xarTraitKeyMod(tkey, stbl);
    const cname = xarCppTraitNameIn(traw, env, stbl, kw);
    const wraps = (
      (xarTraitFormOf(tkey, stbl) === null)
        ? xarCppImplBoolWraps(f, xarImplMembers(f), tkey, env, stbl, null)
        : ""
    );
    const defs = xarCppRenderImplDefs(xarCppImplMembersNamed(f, tkey, env, stbl), env, stbl, null);
    const body = ("// " + xarCppSanitizeComment(("Alien impl (" + cname + " " + xarTyExprLabel(ty) + ")"), null) + "\n" + (
      al_truthy(xarImplParamP(f))
        ? ("// requires: " + xarCppSanitizeComment(xarCppConsNote(xarImplCons(f), stbl, kw), null) + " (checked by Alien; these overloads are declared unconstrained above the concept so it can see them)\n")
        : ""
    ) + defs + wraps);
    if (((cm === null) && (!(tmod === null)))) {
      const ns = xarCppFmtModPath(tmod, kw);
      return ("namespace " + ns + " {\n\n" + body + "}  // namespace " + ns + "\n\n");
    } else {
      return body;
    }
  }
}

/** Render the member definitions of a C++20 impl as overloads of the trait method name. */
export function xarCppRenderImplDefs(ds: unknown, env: unknown, stbl: unknown, acc: XarStrlist): string {
  if ((ds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xarCppRenderImplDefs(tail(ds), env, stbl, cons(xarCppRenderDefunEnv(head(ds), "pub", env, stbl), acc));
  }
}

/** Format C++20 template header `template <typename A, typename B>\n` (or with `= AlVal` defaults on class/alias templates). */
export function xarCppFmtTparamsDeclOpts(tvars: unknown, withDefaults: unknown, acc: unknown): unknown {
  if ((tvars === null)) {
    if ((acc === null)) {
      return "";
    } else {
      return ("template <" + stringJoin(reverse(acc), ", ") + ">\n");
    }
  } else {
    const entry = (
      al_truthy(withDefaults)
        ? ("typename " + head(tvars) + " = AlVal")
        : ("typename " + head(tvars))
    );
    return xarCppFmtTparamsDeclOpts(tail(tvars), withDefaults, cons(entry, acc));
  }
}

/** Format C++20 template header `template <typename A, typename B>\n` without default template arguments. */
export function xarCppFmtTparamsDecl(tvars: unknown, acc: unknown): unknown {
  return xarCppFmtTparamsDeclOpts(tvars, null, acc);
}

/**
 * Format one constrained C++20 template parameter: the terse `Ord A` form for a single constraint,
 * plain `typename A` when several constraints move to the trailing `requires` clause.
 */
export function xarCppTparamEntry(tv: unknown, cs: unknown, env: unknown, stbl: unknown, kw: unknown, withDefaults: unknown, multi: unknown): string {
  const head_2 = (
    (al_truthy(multi) || (cs === null))
      ? ("typename " + tv)
      : (xarCppTraitNameIn(head(cs), env, stbl, kw) + " " + tv)
  );
  if (al_truthy(withDefaults)) {
    return (head_2 + " = AlVal");
  } else {
    return head_2;
  }
}

/** Build the trailing `requires (Ord<A> && Eq<A>)` clause for parameters carrying several constraints. */
export function xarCppRequiresTerms(tvars: unknown, bounds: unknown, env: unknown, stbl: unknown, kw: unknown, acc: XarStrlist): XarStrlist {
  if ((tvars === null)) {
    return reverse(acc);
  } else {
    const cs = ((bounds === null) ? null : head(bounds));
    return xarCppRequiresTerms(tail(tvars), ((bounds === null) ? null : tail(bounds)), env, stbl, kw, xarRevAppend(
      xarMapList(
        cs,
        ((c) => {
          return (xarCppTraitNameIn(c, env, stbl, kw) + "<" + head(tvars) + ">");
        })
      ),
      acc
    ));
  }
}

/**
 * True when some bound names a trait declared outside the namespace this declaration is emitted in.
 * A concept is checked by unqualified lookup at its own definition context, which cannot see a
 * namespace's impl overloads (and a fundamental type such as `int64_t` brings no ADL), so such a
 * bound is kept as a comment instead of a constraint that can never be satisfied.
 */
export function xarCppBoundOutOfNsP(bounds: unknown, env: unknown, stbl: unknown): boolean {
  const cm = ((env === null) ? null : xarEnvCurmod(env));
  return ((!(cm === null)) ? xarCppBoundsOutsideP(bounds, cm, env, stbl) : null);
}

/** True when any parameter's constraint list names a trait homed outside `cm`. */
// local
function xarCppBoundsOutsideP(bounds: unknown, cm: string, env: unknown, stbl: unknown): boolean {
  if ((bounds === null)) {
    return null;
  } else if (al_truthy(xarCppCsOutsideP(head(bounds), cm, env, stbl))) {
    return true;
  } else {
    return xarCppBoundsOutsideP(tail(bounds), cm, env, stbl);
  }
}

/** True when any trait of one constraint list is homed outside `cm`. */
// local
function xarCppCsOutsideP(cs: unknown, cm: string, env: unknown, stbl: unknown): boolean {
  if ((cs === null)) {
    return null;
  } else if ((!(al_equal(xarTraitKeyMod(xarResolveTraitKeyEnv(head(cs), env, stbl), stbl), cm)))) {
    return true;
  } else {
    return xarCppCsOutsideP(tail(cs), cm, env, stbl);
  }
}

/**
 * Format the C++20 template header of a Wave-T9C constrained declaration, keeping declaration and
 * definition textually identical so the two agree on their constraints.
 */
export function xarCppTparamsDeclB(tvars: unknown, bounds: unknown, env: unknown, stbl: unknown, kw: unknown, withDefaults: unknown, acc: XarStrlist): string {
  const multi = xarMultiBoundP(bounds);
  if ((tvars === null)) {
    return "";
  } else if (al_truthy(xarCppBoundOutOfNsP(bounds, env, stbl))) {
    return ("// requires: " + stringJoin(xarCppRequiresTerms(tvars, bounds, env, stbl, kw, null), " && ") + " (checked by Alien; a concept declared outside this namespace cannot see its impl overloads)\n" + xarCppFmtTparamsDeclOpts(tvars, withDefaults, null));
  } else {
    return ("template <" + stringJoin(xarCppTparamEntries(tvars, bounds, env, stbl, kw, withDefaults, multi, null), ", ") + ">\n" + (
      al_truthy(multi)
        ? ("requires (" + stringJoin(xarCppRequiresTerms(tvars, bounds, env, stbl, kw, null), " && ") + ")\n")
        : ""
    ));
  }
}

/** Format every constrained template parameter of a declaration in order. */
export function xarCppTparamEntries(tvars: unknown, bounds: unknown, env: unknown, stbl: unknown, kw: unknown, withDefaults: unknown, multi: unknown, acc: XarStrlist): XarStrlist {
  if ((tvars === null)) {
    return reverse(acc);
  } else {
    return xarCppTparamEntries(tail(tvars), ((bounds === null) ? null : tail(bounds)), env, stbl, kw, withDefaults, multi, cons(
      xarCppTparamEntry(head(tvars), ((bounds === null) ? null : head(bounds)), env, stbl, kw, withDefaults, multi),
      acc
    ));
  }
}

/** Format C++20 template argument list `<A, B>` when type params are non-empty. */
export function xarCppFmtTparamsUse(tvars: unknown): unknown {
  if ((tvars === null)) {
    return "";
  } else {
    return ("<" + stringJoin(tvars, ", ") + ">");
  }
}

/** Follow prescanned C++20 `type` alias expansions up to 8 hops so `OptScore`/`StrList`/`ScoreCard` resolve to `std::optional`/`std::vector`/`std::tuple`. */
export function xarCppResolveAliasLoop(ty: unknown, cm: unknown, aliases: unknown, depth: unknown): unknown {
  if (((!stringp(ty)) || (aliases === null) || (depth <= 0n))) {
    return ty;
  } else {
    const q = ((cm === null) ? null : (aliases.get((cm + "::" + ty)) ?? null));
    const hit = (stringp(q) ? q : (aliases.get(ty) ?? null));
    if ((stringp(hit) && (!(al_equal(hit, ty))))) {
      return xarCppResolveAliasLoop(hit, cm, aliases, al_wrap((depth - 1n)));
    } else {
      return ty;
    }
  }
}

/** Resolve a rendered C++20 type string through any prescanned `type` aliases in scope. */
export function xarCppResolveAlias(ty: unknown, env: unknown, stbl: unknown): unknown {
  if (((!stringp(ty)) || (stbl === null))) {
    return ty;
  } else {
    const aliases = (stbl.get("__cpp_aliases") ?? null);
    const cm = ((env === null) ? null : xarEnvCurmod(env));
    if ((aliases === null)) {
      return ty;
    } else {
      return xarCppResolveAliasLoop(ty, cm, aliases, 8n);
    }
  }
}

/** Split top-level comma-separated template arguments inside `<...>` respecting nested angle brackets. */
export function xarCppSplitTargsLoop(s: unknown, i: unknown, n: unknown, start: unknown, depth: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    const part = xarCppTrimSpaces(al_sub(s, start, n));
    return reverse(((al_len(part) > 0n) ? cons(part, acc) : acc));
  } else {
    const c = al_at(s, i);
    if ((c === 60n)) {
      return xarCppSplitTargsLoop(s, al_wrap((i + 1n)), n, start, al_wrap((depth + 1n)), acc);
    } else if ((c === 62n)) {
      return xarCppSplitTargsLoop(s, al_wrap((i + 1n)), n, start, ((depth > 0n) ? al_wrap((depth - 1n)) : 0n), acc);
    } else if (((c === 44n) && (depth === 0n))) {
      const part = xarCppTrimSpaces(al_sub(s, start, i));
      return xarCppSplitTargsLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), 0n, cons(part, acc));
    } else {
      return xarCppSplitTargsLoop(s, al_wrap((i + 1n)), n, start, depth, acc);
    }
  }
}

/** Strip leading and trailing ASCII spaces from a template argument slice. */
export function xarCppTrimSpacesL(s: unknown, i: unknown, n: unknown): unknown {
  if (((i < n) && (al_at(s, i) === 32n))) {
    return xarCppTrimSpacesL(s, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** Strip trailing ASCII spaces from a template argument slice. */
export function xarCppTrimSpacesR(s: unknown, i: unknown, lo: unknown): unknown {
  if (((i > lo) && (al_at(s, al_wrap((i - 1n))) === 32n))) {
    return xarCppTrimSpacesR(s, al_wrap((i - 1n)), lo);
  } else {
    return i;
  }
}

/** Trim ASCII spaces around a C++20 type argument string. */
export function xarCppTrimSpaces(s: unknown): unknown {
  const n = al_len(s);
  const lo = xarCppTrimSpacesL(s, 0n, n);
  const hi = xarCppTrimSpacesR(s, n, lo);
  if (((lo === 0n) && (hi === n))) {
    return s;
  } else {
    return al_sub(s, lo, hi);
  }
}

/** Extract the list of top-level template argument strings from `"<T1, T2>"`. */
export function xarCppSplitTargs(targsStr: unknown): unknown {
  const n = al_len(targsStr);
  if (((n >= 2n) && (al_at(targsStr, 0n) === 60n) && (al_at(targsStr, al_wrap((n - 1n))) === 62n))) {
    return xarCppSplitTargsLoop(targsStr, 1n, al_wrap((n - 1n)), 1n, 0n, null);
  } else {
    return null;
  }
}

/** Extract element type strings from a `std::tuple<T1, T2, ...>` string, or `nil` if not a tuple. */
export function xarCppTupleElemTys(tyRes: unknown): unknown {
  if ((stringp(tyRes) && (al_len(tyRes) > 12n) && al_truthy(stringEqAt(tyRes, 0n, "std::tuple<")))) {
    return xarCppSplitTargs(al_sub(tyRes, 10n, al_len(tyRes)));
  } else {
    return null;
  }
}

/** Return true when `stbl` indicates we are currently emitting inside a function or lambda body (so local captures are legal). */
export function xarCppInFnP(stbl: unknown): unknown {
  return (al_bool((!(stbl === null))) && al_bool((!((stbl.get("__cpp_in_fn") ?? null) === null))));
}

/** Return `"[&]"` inside a function/lambda body and `"[]"` at namespace scope (C++20 forbids capture-defaults on non-local lambdas). */
export function xarCppCapRef(stbl: unknown): unknown {
  if (al_truthy(xarCppInFnP(stbl))) {
    return "[&]";
  } else {
    return "[]";
  }
}

/** Return `"[=]"` inside a function/lambda body and `"[]"` at namespace scope for escaping closures and futures. */
export function xarCppCapVal(stbl: unknown): unknown {
  if (al_truthy(xarCppInFnP(stbl))) {
    return "[=]";
  } else {
    return "[]";
  }
}

/** Return `stbl` marked with `__cpp_in_fn = t` for rendering inside a function or lambda body. */
export function xarCppStblInFn(stbl: unknown): unknown {
  return mapPut(((stbl === null) ? new Map() : stbl), "__cpp_in_fn", true);
}

/** Test whether raw symbol string `s` is a self-evaluating Alien keyword symbol (`:code`, `:ok`, etc.). */
export function xarCppKeywordSymP(s: unknown): unknown {
  return (stringp(s) && (al_bool((al_len(s) >= 2n)) && al_bool((al_at(s, 0n) === 58n))));
}

/** Render an integer literal for C++20 as exact `int64_t{...}` (never 32-bit `int`), wrapping values outside 64-bit range in `al_big_int("...")`. */
export function xarCppIntLit(q: unknown): unknown {
  if (((q > 9223372036854775807n) || (q < -9223372036854775808n))) {
    return ("al_big_int(\"" + al_str(q) + "\")");
  } else if ((q === -9223372036854775808n)) {
    return "int64_t{-9223372036854775807LL-1}";
  } else if (((q > 2147483647n) || (q < -2147483648n))) {
    return ("int64_t{" + al_str(q) + "LL}");
  } else {
    return ("int64_t{" + al_str(q) + "}");
  }
}

/** Render a quoted list as a readable C++20 `sexp(...)` AST builder expression, or `al_cons` for dotted tails. */
export function xarCppRenderQuoteList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xarFmtDelim("sexp(", ")", reverse(acc), "  ", null, 88n);
  } else if ((pairp(xs) && (!(symbolp(head(xs)) && al_eq(head(xs), sym("__xa_vec_lit")))))) {
    return xarCppRenderQuoteList(tail(xs), cons(xarCppRenderQuote(head(xs)), acc));
  } else {
    return xarCppFoldCons(acc, xarCppRenderQuote(xs));
  }
}

/** Render a quasiquoted list via `sexp(...)` or `al_cons` chains while threading quasiquote nesting depth. */
export function xarCppRenderQqList(xs: unknown, env: unknown, stbl: unknown, depth: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xarFmtDelim("sexp(", ")", reverse(acc), "  ", null, 88n);
  } else if (pairp(xs)) {
    return xarCppRenderQqList(tail(xs), env, stbl, depth, cons(xarCppRenderQq(head(xs), env, stbl, depth), acc));
  } else {
    return xarCppFoldCons(acc, xarCppRenderQq(xs, env, stbl, depth));
  }
}

/** Parenthesize a C++20 subexpression when needed so unary operators, member access, or calls bind safely. */
export function xarCppWrapRecv(s: unknown): unknown {
  const n = al_len(s);
  if ((n === 0n)) {
    return "nullptr";
  } else {
    const c0 = al_at(s, 0n);
    if (((c0 === 45n) ||
      (c0 === 33n) ||
      (c0 === 126n) ||
      (al_truthy(xarStrContainsP(s, " ")) &&
        (!(al_truthy(xarBalancedWrapP(s, 40n, 41n)))) &&
        (!(al_truthy(xarBalancedWrapP(s, 91n, 93n))))))) {
      return ("(" + s + ")");
    } else {
      return s;
    }
  }
}

/** Check whether an expression statically yields C++20 `bool` (including `string-eq-at`, `mapp`, `futurep`, and prescanned `-> bool` calls). */
export function xarCppStaticBoolP(expr: unknown, env: unknown, stbl: unknown): unknown {
  if (al_truthy(xarStaticBoolP(expr, env))) {
    return al_bool((!(pairp(expr) &&
      symbolp(head(expr)) &&
      al_equal(al_str(head(expr)), "or") &&
      (tail(expr) === null))));
  } else if ((!(pairp(expr) && symbolp(head(expr))))) {
    return null;
  } else {
    const hn = al_str(head(expr));
    const local = al_bool((!((xarEnvRmap(env).get(hn) ?? null) === null)));
    if (((!al_truthy(local)) &&
      (al_equal(hn, "string-eq-at") ||
        al_equal(hn, "mapp") ||
        al_equal(hn, "listp") ||
        al_equal(hn, "futurep") ||
        al_equal(hn, "pidp") ||
        al_equal(hn, "fnp") ||
        al_equal(hn, "!=") ||
        al_equal(hn, "fx!=") ||
        al_equal(hn, "f64!=") ||
        al_equal(hn, "/=")))) {
      return true;
    } else if (((!(stbl === null)) && (!((stbl.get("__cpp_fn_bool") ?? null) === null)))) {
      const bfns = (stbl.get("__cpp_fn_bool") ?? null);
      const cm = xarEnvCurmod(env);
      const low = stringDowncase(hn);
      return ((al_bool((!(cm === null))) && al_bool(bfns.has((cm + "/" + low)))) || al_bool(bfns.has(low)));
    } else {
      return null;
    }
  }
}

/** Check whether every expression in a list statically yields C++20 `bool`. */
export function xarCppAllStaticBoolP(xs: unknown, env: unknown, stbl: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xarCppStaticBoolP(head(xs), env, stbl))) {
    return xarCppAllStaticBoolP(tail(xs), env, stbl);
  } else {
    return null;
  }
}

/** Return true iff an Alien type expression resolves through aliases and optional `?` to a `list` type. */
export function xarCppAlienTyIsListP(ty: unknown, env: unknown, stbl: unknown): unknown {
  const t1 = xarCanonOrNilTy(xarExpandTyAlias(ty, env, stbl, 8n));
  if (symbolp(t1)) {
    const [_b, nm] = xarStripBang(stringDowncase(al_str(t1)));
    return al_equal(nm, "list");
  } else if ((pairp(t1) && symbolp(head(t1)))) {
    const [_b, hn] = xarStripBang(stringDowncase(al_str(head(t1))));
    if (al_equal(hn, "list")) {
      return true;
    } else if ((al_equal(hn, "?") && pairp(tail(t1)))) {
      return xarCppAlienTyIsListP(head(tail(t1)), env, stbl);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Return true iff an Alien expression statically yields a `list`-typed value (distinct from `vec`/`pvec`). */
export function xarCppExprIsListP(expr: unknown, env: unknown, stbl: unknown): unknown {
  if ((stbl === null)) {
    return null;
  } else if ((expr === null)) {
    return null;
  } else if (symbolp(expr)) {
    const nm = xarCppEnvLookup(al_str(expr), env, stbl);
    return al_bool((!((stbl.get(("__cpp_is_list_" + nm)) ?? null) === null)));
  } else if ((pairp(expr) && symbolp(head(expr)))) {
    const hn = al_str(head(expr));
    const args = tail(expr);
    const n = xarProperListLen(args);
    const local = al_bool((!((xarEnvRmap(env).get(hn) ?? null) === null)));
    if (((!al_truthy(local)) && al_equal(hn, "list"))) {
      return true;
    } else if (((!al_truthy(local)) && (al_equal(hn, "map-keys") || al_equal(hn, "map-vals")) && (n === 1n))) {
      return true;
    } else if (((!al_truthy(local)) &&
      (al_equal(hn, "cdr") || al_equal(hn, "cddr") || al_equal(hn, "cdar") || al_equal(hn, "reverse")) &&
      (n === 1n))) {
      return xarCppExprIsListP(head(args), env, stbl);
    } else if (((!al_truthy(local)) && al_equal(hn, "cons") && (n === 2n))) {
      return xarCppExprIsListP(head(tail(args)), env, stbl);
    } else if (((!al_truthy(local)) && al_equal(hn, "append") && (n >= 2n))) {
      return xarCppExprIsListP(head(args), env, stbl);
    } else if (((!al_truthy(local)) && al_equal(hn, "if") && (n >= 2n))) {
      const th = head(tail(args));
      const el = ((n >= 3n) ? head(tail(tail(args))) : null);
      return al_or(
        (
          al_truthy(xarCppExprIsListP(th, env, stbl))
            ? ((el === null) ? true : xarCppExprIsListP(el, env, stbl))
            : null
        ),
        () => ((th === null) ? xarCppExprIsListP(el, env, stbl) : null)
      );
    } else {
      const lfns = (stbl.get("__cpp_fn_list") ?? null);
      if ((lfns === null)) {
        return null;
      } else {
        const cm = xarEnvCurmod(env);
        const low = stringDowncase(hn);
        return ((al_bool((!(cm === null))) && al_bool(lfns.has((cm + "/" + low)))) || al_bool(lfns.has(low)));
      }
    }
  } else {
    return null;
  }
}

/** Render an expression in C++20 boolean context using native `!`/`&&`/`||` and `al_truthy(...)` when non-boolean. */
export function xarCppRenderCond(expr: unknown, env: unknown, stbl: unknown): unknown {
  const hn = ((pairp(expr) && symbolp(head(expr))) ? al_str(head(expr)) : "");
  const local = al_bool((!((xarEnvRmap(env).get(hn) ?? null) === null)));
  const args = (pairp(expr) ? tail(expr) : null);
  const n = xarProperListLen(args);
  if (al_truthy(xarT18PredicateP(expr))) {
    return xarT18Expr(expr, env, stbl, "cpp");
  } else if ((expr === null)) {
    return "false";
  } else if (((!al_truthy(local)) && al_equal(hn, "not") && (n === 1n))) {
    return ("(!" + xarCppWrapRecv(xarCppRenderCond(head(args), env, stbl)) + ")");
  } else if (((!al_truthy(local)) && al_equal(hn, "and") && (n === 0n))) {
    return "true";
  } else if (((!al_truthy(local)) && al_equal(hn, "or") && (n === 0n))) {
    return "false";
  } else if (((!al_truthy(local)) && al_truthy(xarStrEq2(hn, "and", "or")) && (n === 1n))) {
    return xarCppRenderCond(head(args), env, stbl);
  } else if (((!al_truthy(local)) && al_truthy(xarStrEq2(hn, "and", "or")) && (n >= 2n))) {
    return xarFmtBinChain(
      xarCppRenderCondList(args, env, stbl, null),
      (al_equal(hn, "and") ? "&&" : "||"),
      "  ",
      92n
    );
  } else {
    const s = xarCppRenderExpr(expr, env, stbl);
    if ((al_truthy(xarCppStaticBoolP(expr, env, stbl)) ||
      (symbolp(expr) &&
        (!(stbl === null)) &&
        al_equal((stbl.get(("__cpp_ltype_" + s)) ?? null), "bool")))) {
      return s;
    } else if (al_truthy(xarCppExprIsListP(expr, env, stbl))) {
      return ("(!al_list_empty(" + s + "))");
    } else {
      return ("al_truthy(" + s + ")");
    }
  }
}

/** Return capped C++20 2-space indentation (<= 200 levels) for chained `al_and`/`al_or` assembly. */
// local
function xarCppAndorPad(depth: bigint): string {
  return xarCppIndent(((depth > 200n) ? 200n : depth));
}

/** Find the index right after the last non-static-bool operand for C++20 `and`/`or` (O(N), tail-recursive). */
// local
function xarCppAndorBtStart(xs: unknown, env: unknown, stbl: unknown, idx: bigint, lastNb: bigint): bigint {
  if ((!pairp(xs))) {
    return al_wrap((lastNb + 1n));
  } else {
    const nxt = (al_truthy(xarCppStaticBoolP(head(xs), env, stbl)) ? lastNb : idx);
    return xarCppAndorBtStart(tail(xs), env, stbl, al_wrap((idx + 1n)), nxt);
  }
}

/** Assemble outer multiline C++20 `al_and`/`al_or` frames in O(N) with a single `bytes-concat`. */
// local
function xarCppAndorMl(fn: string, frames: unknown, acc: string, depth: bigint, revPfxs: XarStrlist, sfxs: XarStrlist): string {
  if ((frames === null)) {
    const mid = xarIndentCont(acc, xarCppAndorPad(depth));
    return bytesConcat(xarChainRevAppend(revPfxs, cons(mid, sfxs)));
  } else {
    const fr = head(frames);
    const firstS = al_vec_ref(fr, 0n);
    const cap = al_vec_ref(fr, 1n);
    const p0 = xarCppAndorPad(depth);
    const p1 = xarCppAndorPad(al_wrap((depth + 1n)));
    const p2 = xarCppAndorPad(al_wrap((depth + 2n)));
    const pfx = (fn + "(\n" + p1 + xarIndentCont(firstS, p1) + ",\n" + p1 + cap + "() -> AlVal {\n" + p2 + "return ");
    const sfx = (";\n" + p1 + "}\n" + p0 + ")");
    return xarCppAndorMl(fn, tail(frames), acc, al_wrap((depth + 2n)), cons(pfx, revPfxs), cons(sfx, sfxs));
  }
}

/** Fold inner C++20 `al_and`/`al_or` frames inline while <= 92 chars with no newline, then assemble in O(N). */
// local
function xarCppAndorFold(fn: string, frames: unknown, acc: string): string {
  if ((frames === null)) {
    return acc;
  } else {
    const fr = head(frames);
    const firstS = al_vec_ref(fr, 0n);
    const cap = al_vec_ref(fr, 1n);
    const canIn = (al_bool((al_len(acc) <= 92n)) && al_bool((stringFind(acc, "\n", 0n) < 0n)));
    const inline = (
      al_truthy(canIn)
        ? (fn + "(" + firstS + ", " + cap + "() -> AlVal { return " + acc + "; })")
        : ""
    );
    if ((al_truthy(canIn) && (al_len(inline) <= 92n) && (stringFind(inline, "\n", 0n) < 0n))) {
      return xarCppAndorFold(fn, tail(frames), inline);
    } else {
      return xarCppAndorMl(fn, reverse(frames), acc, 0n, null, null);
    }
  }
}

/** Tail-recursively collect C++20 `al_and`/`al_or` operand frames left-to-right up to any static-bool suffix. */
// local
function xarCppAndorCollect(hn: unknown, fn: string, args: unknown, env: unknown, stbl: unknown, idx: bigint, btStart: bigint, frames: unknown): string {
  if ((!pairp(tail(args)))) {
    return xarCppAndorFold(fn, frames, xarCppRenderExpr(head(args), env, stbl));
  } else if ((idx >= btStart)) {
    const vals = xarCppRenderExprList(args, env, stbl, null);
    const tailS = xarFmtBinChain(vals, (al_equal(hn, "and") ? "&&" : "||"), "  ", 92n);
    return xarCppAndorFold(fn, frames, tailS);
  } else {
    const cap = xarCppCapRef(stbl);
    const stblIn = xarCppStblInFn(stbl);
    const firstS = xarCppRenderExpr(head(args), env, stbl);
    return xarCppAndorCollect(hn, fn, tail(args), env, stblIn, al_wrap((idx + 1n)), btStart, cons([firstS, cap], frames));
  }
}

/** Render value-producing `and`/`or` in C++20, using native `&&`/`||` when statically boolean and lazy `al_and`/`al_or` otherwise. */
export function xarCppRenderAndor(hn: unknown, args: unknown, env: unknown, stbl: unknown): unknown {
  if ((!pairp(args))) {
    if (al_equal(hn, "and")) {
      return "true";
    } else {
      return "nullptr";
    }
  } else if ((!pairp(tail(args)))) {
    return xarCppRenderExpr(head(args), env, stbl);
  } else {
    const stblIn = xarCppStblInFn(stbl);
    const btIn = xarCppAndorBtStart(tail(args), env, stblIn, 1n, 0n);
    const btStart = (((btIn === 1n) && al_truthy(xarCppStaticBoolP(head(args), env, stbl))) ? 0n : btIn);
    return xarCppAndorCollect(hn, (al_equal(hn, "and") ? "al_and" : "al_or"), args, env, stbl, 0n, btStart, null);
  }
}

/** Map Alien arithmetic, bitwise, and comparison primitives to their corresponding C++20 infix operator tokens. */
export function xarCppInfixOp(hn: unknown): unknown {
  if ((al_equal(hn, "+") || al_equal(hn, "fx+") || al_equal(hn, "f64+"))) {
    return "+";
  } else if ((al_equal(hn, "-") || al_equal(hn, "fx-") || al_equal(hn, "f64-"))) {
    return "-";
  } else if ((al_equal(hn, "*") || al_equal(hn, "fx*") || al_equal(hn, "f64*"))) {
    return "*";
  } else if ((al_equal(hn, "/") || al_equal(hn, "fx/") || al_equal(hn, "f64/"))) {
    return "/";
  } else if ((al_equal(hn, "mod") || al_equal(hn, "fxmod") || al_equal(hn, "rem") || al_equal(hn, "%"))) {
    return "%";
  } else if ((al_equal(hn, "fxand") || al_equal(hn, "bit-and"))) {
    return "&";
  } else if ((al_equal(hn, "fxor") || al_equal(hn, "bit-or"))) {
    return "|";
  } else if ((al_equal(hn, "fxxor") || al_equal(hn, "bit-xor"))) {
    return "^";
  } else if ((al_equal(hn, "fxshl") || al_equal(hn, "shl") || al_equal(hn, "bit-shl"))) {
    return "<<";
  } else if ((al_equal(hn, "fxshr") || al_equal(hn, "shr") || al_equal(hn, "bit-shr"))) {
    return ">>";
  } else if ((al_equal(hn, "<") || al_equal(hn, "fx<") || al_equal(hn, "f64<"))) {
    return "<";
  } else if ((al_equal(hn, "<=") || al_equal(hn, "fx<=") || al_equal(hn, "f64<="))) {
    return "<=";
  } else if ((al_equal(hn, ">") || al_equal(hn, "fx>") || al_equal(hn, "f64>"))) {
    return ">";
  } else if ((al_equal(hn, ">=") || al_equal(hn, "fx>=") || al_equal(hn, "f64>="))) {
    return ">=";
  } else if ((al_equal(hn, "=") || al_equal(hn, "fx=") || al_equal(hn, "f64="))) {
    return "==";
  } else if ((al_equal(hn, "!=") || al_equal(hn, "fx!=") || al_equal(hn, "f64!=") || al_equal(hn, "/="))) {
    return "!=";
  } else {
    return null;
  }
}

/** Check whether a C++20 infix operator is a comparison requiring chained `&&` expansion for 3+ operands. */
export function xarCppCmpOpP(op: unknown): unknown {
  return (
    al_equal(op, "<") ||
    (
      al_equal(op, "<=") ||
      (al_equal(op, ">") || (al_equal(op, ">=") || (al_equal(op, "==") || al_equal(op, "!="))))
    )
  );
}

/** Check whether every AST argument in a list is a side-effect-free atom (literal or symbol). */
export function xarCppAllAtomsP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else if (al_truthy((() => {
    const a = head(xs);
    return (
      al_bool((a === null)) ||
      (al_eq(a, true) || (numberp(a) || (f64p(a) || (stringp(a) || symbolp(a)))))
    );
  })())) {
    return xarCppAllAtomsP(tail(xs));
  } else {
    return null;
  }
}

/** Bind each operand of a 3+ arg comparison once into `xar_cN` temporaries so non-trivial operands are never evaluated twice. */
export function xarCppCmpBindLoop(vals: unknown, idx: unknown, env: unknown, accDecls: unknown, accNms: unknown): unknown {
  if ((vals === null)) {
    return [bytesConcat(reverse(accDecls)), reverse(accNms)];
  } else {
    const [nm, env2] = xarCppEnvAlloc(stringToSymbol(("xar_c" + al_str(idx))), env);
    return xarCppCmpBindLoop(tail(vals), al_wrap((idx + 1n)), env2, cons(("const auto " + nm + " = " + head(vals) + "; "), accDecls), cons(nm, accNms));
  }
}

/** Render a 3+ operand comparison, evaluating non-trivial operands once inside a single-eval IIFE. */
export function xarCppRenderCmpChainSafe(op: unknown, args: unknown, vals: unknown, env: unknown, stbl: unknown): unknown {
  if (al_truthy(xarCppAllAtomsP(args))) {
    return xarCppRenderCmpChain(op, vals, null);
  } else {
    const [decls, nms] = xarCppCmpBindLoop(vals, 0n, env, null, null);
    return (xarCppCapRef(stbl) + "() -> bool { " + decls + "return " + xarCppRenderCmpChain(op, nms, null) + "; }()");
  }
}

/** Render an Alien infix call in C++20 with UB-free floored `al_div`/`al_mod`, masked `al_shl`/`al_shr`, unsigned-wrapping `fx*`, and single-eval comparisons. */
export function xarCppRenderInfix(hn: unknown, args: unknown, env: unknown, stbl: unknown): unknown {
  const op = xarCppInfixOp(hn);
  const n = xarProperListLen(args);
  if ((n === 0n)) {
    if ((al_equal(hn, "+") || al_equal(hn, "fx+"))) {
      return "int64_t{0}";
    } else if (al_equal(hn, "f64+")) {
      return "0.0";
    } else if ((al_equal(hn, "*") || al_equal(hn, "fx*"))) {
      return "int64_t{1}";
    } else if (al_equal(hn, "f64*")) {
      return "1.0";
    } else {
      return (xarCppSanitizeIdent(hn, xarEnvKw(env)) + "()");
    }
  } else if ((n === 1n)) {
    const a0 = xarCppRenderExpr(head(args), env, stbl);
    if (al_equal(hn, "f64-")) {
      return ("(-" + xarCppWrapRecv(a0) + ")");
    } else if (al_equal(hn, "fx-")) {
      return ("al_fx_neg(" + a0 + ")");
    } else if (al_equal(hn, "-")) {
      return ("al_neg(" + a0 + ")");
    } else if ((al_equal(hn, "+") ||
      al_equal(hn, "fx+") ||
      al_equal(hn, "f64+") ||
      al_equal(hn, "*") ||
      al_equal(hn, "fx*") ||
      al_equal(hn, "f64*"))) {
      return a0;
    } else {
      return (xarCppSanitizeIdent(hn, xarEnvKw(env)) + "(" + a0 + ")");
    }
  } else if (al_equal(hn, "/")) {
    const vals = xarCppRenderExprList(args, env, stbl, null);
    return xarRenderHelperFold("al_div", tail(vals), head(vals));
  } else if (al_equal(hn, "fx/")) {
    const vals = xarCppRenderExprList(args, env, stbl, null);
    return xarRenderHelperFold("al_fx_div", tail(vals), head(vals));
  } else if ((al_equal(hn, "mod") || al_equal(hn, "fxmod") || al_equal(hn, "%"))) {
    const vals = xarCppRenderExprList(args, env, stbl, null);
    return xarRenderHelperFold("al_mod", tail(vals), head(vals));
  } else if ((al_equal(hn, "fxshl") || al_equal(hn, "shl") || al_equal(hn, "bit-shl"))) {
    const vals = xarCppRenderExprList(args, env, stbl, null);
    return xarRenderHelperFold("al_shl", tail(vals), head(vals));
  } else if ((al_equal(hn, "fxshr") || al_equal(hn, "shr") || al_equal(hn, "bit-shr"))) {
    const vals = xarCppRenderExprList(args, env, stbl, null);
    return xarRenderHelperFold("al_shr", tail(vals), head(vals));
  } else if (al_equal(hn, "fx+")) {
    const vals = xarCppRenderExprList(args, env, stbl, null);
    return xarRenderHelperFold("al_fx_add", tail(vals), head(vals));
  } else if (al_equal(hn, "fx-")) {
    const vals = xarCppRenderExprList(args, env, stbl, null);
    return xarRenderHelperFold("al_fx_sub", tail(vals), head(vals));
  } else if (al_equal(hn, "fx*")) {
    const vals = xarCppRenderExprList(args, env, stbl, null);
    return xarRenderHelperFold("al_fx_mul", tail(vals), head(vals));
  } else if ((al_truthy(xarCppCmpOpP(op)) && (n >= 3n))) {
    return xarCppRenderCmpChainSafe(op, args, xarCppRenderExprList(args, env, stbl, null), env, stbl);
  } else {
    const vals = xarCppRenderExprList(args, env, stbl, null);
    return ("(" + stringJoin(vals, (" " + op + " ")) + ")");
  }
}

/** Pair alternating key/value C++20 expressions into `{k, v}` entries for a map initializer list. */
export function xarCppRenderMapPairs(vals: XarStrlist, acc: XarStrlist): XarStrlist {
  if ((vals === null)) {
    return reverse(acc);
  } else {
    const k = head(vals);
    const v = al_list_head_or(tail(vals), "nullptr");
    const rem = (pairp(tail(vals)) ? tail(tail(vals)) : null);
    return xarCppRenderMapPairs(rem, cons(("{" + k + ", " + v + "}"), acc));
  }
}

/** Render `(map k1 v1 ...)` as a C++20 `AlMap{{k1, v1}, ...}` initializer expression. */
export function xarCppRenderMapExpr(args: unknown, env: unknown, stbl: unknown): unknown {
  if ((args === null)) {
    return "AlMap{}";
  } else {
    const vals = xarCppRenderExprList(args, env, stbl, null);
    const pairs = xarCppRenderMapPairs(vals, null);
    return xarFmtDelim("AlMap{", "}", pairs, "  ", true, 88n);
  }
}

/** Return the unqualified trailing identifier after the last `::` in a C++20 qualified name. */
export function xarCppShortTypeName(s: unknown): unknown {
  if ((!stringp(s))) {
    return "";
  } else {
    const pos = xarCppLastColons(s, 0n, al_len(s), -1n);
    if ((pos < 0n)) {
      return s;
    } else {
      return al_sub(s, al_wrap((pos + 2n)), al_len(s));
    }
  }
}

/** Find the last `::` offset in string `s`, or -1 if absent. */
export function xarCppLastColons(s: unknown, i: unknown, n: unknown, last: unknown): unknown {
  if ((al_wrap((i + 1n)) >= n)) {
    return last;
  } else if (((al_at(s, i) === 58n) && (al_at(s, al_wrap((i + 1n))) === 58n))) {
    return xarCppLastColons(s, al_wrap((i + 2n)), n, i);
  } else {
    return xarCppLastColons(s, al_wrap((i + 1n)), n, last);
  }
}

/** Test whether C++20 type string `lt` matches `tname` (qualified or unqualified, optionally instantiated with `<...>`). */
export function xarCppTypeMatchesP(lt: unknown, tname: unknown): unknown {
  if ((!(stringp(lt) && stringp(tname)))) {
    return null;
  } else {
    const short = xarCppShortTypeName(tname);
    return (
      al_equal(lt, tname)
        ? true
        : al_or(
          ((al_len(lt) > al_len(tname)) ? stringEqAt(lt, 0n, (tname + "<")) : null),
          () => (
            al_equal(lt, short)
              ? true
              : ((al_len(lt) > al_len(short)) ? stringEqAt(lt, 0n, (short + "<")) : null)
          )
        )
    );
  }
}

/** Extract `<T1, ...>` from `lt` against either qualified `tname` or its unqualified short name. */
export function xarCppExtractTargsAny(lt: unknown, tname: unknown): unknown {
  const t1 = xarCppExtractTargs(lt, tname);
  if ((al_len(t1) > 0n)) {
    return t1;
  } else {
    return xarCppExtractTargs(lt, xarCppShortTypeName(tname));
  }
}

/** Build a default `<AlVal, ...>` template argument list of arity `n` for uninstantiated zero-field generic variants. */
export function xarCppDefaultTargsLoop(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return ("<" + stringJoin(acc, ", ") + ">");
  } else {
    return xarCppDefaultTargsLoop(al_wrap((n - 1n)), cons("AlVal", acc));
  }
}

/** Map generic ADT type parameter names (`tps`) to concrete C++20 type argument strings (`targs`). */
export function xarCppZipTmap(tps: unknown, targs: unknown, acc: unknown): unknown {
  if (((tps === null) || (targs === null))) {
    return acc;
  } else {
    return xarCppZipTmap(tail(tps), tail(targs), mapPut(acc, head(tps), head(targs)));
  }
}

/** Render ADT constructor field expressions while propagating substituted concrete field types into nested constructors and `if`s, preventing move-ctor hijacking on 1-field self-nested variants. */
export function xarCppRenderAdtFields(ctorHn: unknown, isUnary: unknown, args: unknown, ftys: unknown, tmap: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else if (pairp(args)) {
    const a = head(args);
    const ft = (pairp(ftys) ? head(ftys) : null);
    const remFt = (pairp(ftys) ? tail(ftys) : null);
    const expF = ((ft === null) ? null : ((symbolp(ft) && (!(tmap === null)) && tmap.has(stringDowncase(al_str(ft)))) ? (tmap.get(stringDowncase(al_str(ft))) ?? null) : ((!(tmap === null)) ? xarCppRenderTypeTp(ft, xarEnvKw(env), env, stbl, tmap) : xarCppRenderType(ft, xarEnvKw(env), env, stbl))));
    const s0 = (
      (stringp(expF) && (al_len(expF) > 0n))
        ? xarCppRenderTypedExpr(a, expF, env, stbl)
        : xarCppRenderExpr(a, env, stbl)
    );
    const s = (
      (al_truthy(isUnary) &&
        stringp(expF) &&
        (al_len(expF) > 0n) &&
        pairp(a) &&
        symbolp(head(a)) &&
        al_equal(al_str(head(a)), ctorHn))
        ? (expF + "(" + s0 + ")")
        : s0
    );
    return xarCppRenderAdtFields(ctorHn, null, tail(args), remFt, tmap, env, stbl, cons(s, acc));
  } else {
    return reverse(cons(xarCppRenderExpr(args, env, stbl), acc));
  }
}

/** Render an ADT variant constructor call as a C++20 aggregate brace initialization `Variant<T>{args...}`. */
export function xarCppRenderAdtLitTy(hn: unknown, args: unknown, env: unknown, stbl: unknown, expTy: unknown): unknown {
  const [ak, _bk, _m, _tm] = xarResolveAdtVar(hn, env, stbl);
  const kw = xarEnvKw(env);
  const vname0 = xarCppAdtVname(hn, env, stbl, kw);
  const adtTname = (((!(ak === null)) && (!(stbl === null))) ? (stbl.get(("__cpp_vgeneric_" + ak)) ?? null) : null);
  const tarity = (((!(ak === null)) && (!(stbl === null))) ? (stbl.get(("__cpp_vtarity_" + ak)) ?? null) : null);
  const targs0 = (
    (!(adtTname === null))
      ? xarCppExtractTargsAny(expTy, adtTname)
      : xarCppExtractTargsAny(expTy, vname0)
  );
  const vinfo = (((!(ak === null)) && (!(stbl === null))) ? (stbl.get(("__cpp_vinfo_" + ak)) ?? null) : null);
  const tmap = (
    ((!(vinfo === null)) && (al_len(targs0) > 0n))
      ? xarCppZipTmap(head(vinfo), xarCppSplitTargs(targs0), new Map())
      : null
  );
  const ftys = ((vinfo === null) ? null : tail(vinfo));
  const isU = (pairp(args) && al_bool((tail(args) === null)));
  const vals = (
    ((!(ftys === null)) && (!(args === null)))
      ? xarCppRenderAdtFields(hn, isU, args, ftys, tmap, env, stbl, null)
      : xarCppRenderExprList(args, env, stbl, null)
  );
  const targs = (
    ((al_len(targs0) === 0n) && (vals === null) && numberp(tarity) && (tarity > 0n))
      ? xarCppDefaultTargsLoop(tarity, null)
      : targs0
  );
  const vname = (vname0 + targs);
  if ((vals === null)) {
    return (vname + "{}");
  } else {
    return (vname + "{" + stringJoin(vals, ", ") + "}");
  }
}

/** Overlay a callee module's declared names into `env`'s unqualified import map so cross-module parameter types qualify properly. */
export function xarCppEnvForCalleeMod(env: unknown, calleeMod: unknown, stbl: unknown): unknown {
  if (((calleeMod === null) || (stbl === null) || al_equal(calleeMod, xarEnvCurmod(env)))) {
    return env;
  } else {
    const mdefs = (stbl.get(("__mod_defs_" + calleeMod)) ?? null);
    if ((mdefs === null)) {
      return env;
    } else {
      const uq0 = (() => {
        const m = xarEnvUnqual(env);
        if ((m === null)) {
          return new Map();
        } else {
          return m;
        }
      })();
      const uq1 = xarEnvAddKeys(uq0, calleeMod, mapKeys(mdefs));
      return xarEnvWithMod(env, xarEnvCurmod(env), xarEnvAliases(env), uq1);
    }
  }
}

/** Test whether a type AST expression mentions any generic type parameter in `tpset` (so call sites never emit unbound callee type params). */
export function xarCppTyMentionsTpsetP(ty: unknown, tpset: unknown): unknown {
  if ((tpset === null)) {
    return null;
  } else if (symbolp(ty)) {
    const [_b, nm] = xarStripBang(stringDowncase(al_str(ty)));
    return al_bool(tpset.has(nm));
  } else if (pairp(ty)) {
    return al_or(xarCppTyMentionsTpsetP(head(ty), tpset), () => xarCppTyMentionsTpsetP(tail(ty), tpset));
  } else {
    return null;
  }
}

/** Render function call arguments in C++20 while propagating expected parameter types into `nil`, tuples, lists, and generic ADT constructors. */
export function xarCppRenderCallArgs(xs: unknown, ptys: unknown, calleeTpset: unknown, env: unknown, tyEnv: unknown, stbl: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(xs)) {
    const a = head(xs);
    const et0 = (pairp(ptys) ? head(ptys) : null);
    const remPt = (pairp(ptys) ? tail(ptys) : null);
    const etHead = ((pairp(et0) && symbolp(head(et0))) ? stringDowncase(al_str(head(et0))) : "");
    const etIsTup = al_equal(etHead, "tuple");
    const nilGeneric = (
      (a === null)
        ? (
          (!(et0 === null))
            ? (
              al_truthy(xarCppTyMentionsTpsetP(et0, calleeTpset))
                ? ((al_equal(etHead, "list") ||
                  al_equal(etHead, "vec") ||
                  al_equal(etHead, "pvec") ||
                  al_equal(etHead, "map")) ? "{}" : (al_equal(etHead, "?") ? "std::nullopt" : null))
                : null
            )
            : null
        )
        : null
    );
    const strToTparam = (stringp(a) ? ((!(et0 === null)) ? xarCppTyMentionsTpsetP(et0, calleeTpset) : null) : null);
    const et = (
      ((!(et0 === null)) &&
        (!al_truthy(etIsTup)) &&
        al_truthy(xarCppTyMentionsTpsetP(et0, calleeTpset)))
        ? null
        : et0
    );
    const etStr = ((et === null) ? null : xarCppRenderType(et, xarEnvKw(env), tyEnv, stbl));
    const s = (stringp(nilGeneric) ? nilGeneric : (al_truthy(strToTparam) ? ("std::string(" + xarCppEscapeStr(a) + ")") : ((stringp(etStr) && (al_len(etStr) > 0n)) ? xarCppRenderTypedExpr(a, etStr, env, stbl) : xarCppRenderExpr(a, env, stbl))));
    return xarCppRenderCallArgs(tail(xs), remPt, calleeTpset, env, tyEnv, stbl, cons(s, acc));
  } else {
    return reverse(cons(xarCppRenderExpr(xs, env, stbl), acc));
  }
}

/** Check whether an expression produces a boxed `AlBox<T>` value (either a boxed struct accessor call or a local var with `AlBox<` type). */
export function xarCppExprIsBoxedP(arg: unknown, env: unknown, stbl: unknown): unknown {
  if ((stbl === null)) {
    return null;
  } else if (symbolp(arg)) {
    const s = xarCppEnvLookup(al_str(arg), env, stbl);
    const lt = (stbl.get(("__cpp_ltype_" + s)) ?? null);
    return (
      stringp(lt)
        ? al_or(stringEqAt(lt, 0n, "AlBox<"), () => stringEqAt(lt, 0n, "std::shared_ptr<"))
        : null
    );
  } else if ((pairp(arg) && symbolp(head(arg)) && (xarProperListLen(tail(arg)) === 1n))) {
    const bx = (stbl.get("__cpp_acc_boxed") ?? null);
    const hn = al_str(head(arg));
    if (((bx === null) || (!((xarEnvRmap(env).get(hn) ?? null) === null)))) {
      return null;
    } else {
      const [tmod, mem] = xarResolveModSym(hn, null, env, stbl);
      const low = (
        (!(tmod === null))
          ? (tmod + "/" + stringDowncase(mem))
          : (() => {
            const cm = xarEnvCurmod(env);
            const l0 = stringDowncase(hn);
            if (((!(cm === null)) && bx.has((cm + "/" + l0)))) {
              return (cm + "/" + l0);
            } else {
              return l0;
            }
          })()
      );
      return al_bool(bx.has(low));
    }
  } else {
    return null;
  }
}

/** Try to resolve a 1-arg `(struct-field x)` call into idiomatic C++20 member access `x.field` (or `x->field` for `AlBox<T>`). */
export function xarCppTryStructAcc(hn: unknown, arg: unknown, env: unknown, stbl: unknown): unknown {
  if (((stbl === null) || (!((xarEnvRmap(env).get(hn) ?? null) === null)))) {
    return null;
  } else {
    const accs = (stbl.get("__cpp_accs") ?? null);
    if ((accs === null)) {
      return null;
    } else {
      const [tmod, mem] = xarResolveModSym(hn, null, env, stbl);
      const low = (
        (!(tmod === null))
          ? (tmod + "/" + stringDowncase(mem))
          : (() => {
            const cm = xarEnvCurmod(env);
            const l0 = stringDowncase(hn);
            if (((!(cm === null)) && accs.has((cm + "/" + l0)))) {
              return (cm + "/" + l0);
            } else {
              return l0;
            }
          })()
      );
      const fld = (accs.get(low) ?? null);
      if (stringp(fld)) {
        const op = (al_truthy(xarCppExprIsBoxedP(arg, env, stbl)) ? "->" : ".");
        return (xarCppWrapRecv(xarCppRenderExpr(arg, env, stbl)) + op + fld);
      } else {
        return null;
      }
    }
  }
}

/** Try to resolve a 1-arg `(struct-p x)` or `(variant-p x)` predicate call into `al_is<Type>(x)` with proper namespace qualification. */
export function xarCppTryTypePred(hn: unknown, arg: unknown, env: unknown, stbl: unknown): unknown {
  if (((stbl === null) || (!((xarEnvRmap(env).get(hn) ?? null) === null)))) {
    return null;
  } else {
    const preds = (stbl.get("__cpp_preds") ?? null);
    if ((preds === null)) {
      return null;
    } else {
      const [tmod, mem] = xarResolveModSym(hn, null, env, stbl);
      const cm = xarEnvCurmod(env);
      const low = (
        (!(tmod === null))
          ? (tmod + "/" + stringDowncase(mem))
          : (() => {
            const l0 = stringDowncase(hn);
            if (((!(cm === null)) && preds.has((cm + "/" + l0)))) {
              return (cm + "/" + l0);
            } else {
              return l0;
            }
          })()
      );
      const entry = (preds.get(low) ?? null);
      if (pairp(entry)) {
        const pm = head(entry);
        const pshort = tail(entry);
        const tname = (
          ((pm === null) || ((!(cm === null)) && al_equal(cm, pm)))
            ? pshort
            : (xarCppFmtModPath(pm, xarEnvKw(env)) + "::" + pshort)
        );
        return ("al_is<" + tname + ">(" + xarCppRenderExpr(arg, env, stbl) + ")");
      } else {
        return null;
      }
    }
  }
}

/** Wrap a statement-oriented Alien form in an immediately invoked C++20 lambda returning `ret-ty` (`AlVal` or `std::tuple<AlVal, ...>`). */
export function xarCppRenderIifeRet(expr: unknown, retTy: unknown, multiRet: unknown, env: unknown, stbl: unknown): unknown {
  const cap = xarCppCapRef(stbl);
  const rmode = (al_truthy(multiRet) ? "ret-typed" : "ret");
  const stblAny = mapPut(xarCppStblInFn(stbl), "__cpp_cur_ret_ty", (al_truthy(multiRet) ? retTy : null));
  const bstr = xarCppRenderStmts([expr], rmode, 1n, env, stblAny, multiRet, null);
  return (cap + "() -> " + retTy + " {\n" + bstr + "}()");
}

/** Wrap a statement-oriented Alien form in an immediately invoked C++20 lambda (`[&]` locally, `[]` at namespace scope). */
export function xarCppRenderIife(expr: unknown, env: unknown, stbl: unknown): unknown {
  return xarCppRenderIifeRet(expr, "AlVal", null, env, stbl);
}

/** Check whether any `setq` inside `forms` mutates a symbol in `outer-rmap` that is not shadowed by `local-set`. */
export function xarCppMutatesOuterP(forms: unknown, outerRmap: unknown, localSet: unknown): unknown {
  if ((!pairp(forms))) {
    return null;
  } else if ((symbolp(head(forms)) &&
    (al_eq(head(forms), sym("quote")) || al_eq(head(forms), sym("quasiquote"))))) {
    return null;
  } else if ((symbolp(head(forms)) &&
    al_eq(head(forms), sym("setq")) &&
    pairp(tail(forms)) &&
    symbolp(head(tail(forms))))) {
    const nm = al_str(head(tail(forms)));
    if ((outerRmap.has(nm) && (!localSet.has(nm)))) {
      return true;
    } else {
      return xarCppMutatesOuterP(tail(tail(forms)), outerRmap, localSet);
    }
  } else {
    return al_or(
      xarCppMutatesOuterP(head(forms), outerRmap, localSet),
      () => xarCppMutatesOuterP(tail(forms), outerRmap, localSet)
    );
  }
}

/** Extract raw parameter name strings into a set for checking whether a lambda mutates outer captured variables. */
export function xarCppParamRawSet(ps: unknown, isMacro: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else if ((pairp(ps) && symbolp(head(ps)) && al_equal(stringDowncase(al_str(head(ps))), "&rest"))) {
    if (pairp(tail(ps))) {
      const [sym_2, _ht, _ty, _hp, _pr] = xarSplitTypedParam(head(tail(ps)));
      if (symbolp(sym_2)) {
        return mapPut(acc, al_str(sym_2), true);
      } else {
        return acc;
      }
    } else {
      return acc;
    }
  } else if (pairp(ps)) {
    const [sym_2, _ht, _ty, _hp, _pr] = xarSplitTypedParam(head(ps));
    return xarCppParamRawSet(tail(ps), isMacro, (symbolp(sym_2) ? mapPut(acc, al_str(sym_2), true) : acc));
  } else if (symbolp(ps)) {
    return mapPut(acc, al_str(ps), true);
  } else {
    return acc;
  }
}

/** Render a `(lambda ((x T) y) [-> RetType] body...)` form as a C++20 `[=](...)` lambda (`[]` at namespace scope, `[&]` only when mutating outer vars via `setq`). */
export function xarCppRenderLambdaExpr(params: unknown, rest: unknown, env: unknown, stbl: unknown): unknown {
  const [hasRet, rawRet, body] = xarSplitDefunBody(rest);
  const [pnames, ptypes, hasRest, _preqs, _uniqs, env2] = xarCppBindParams(params, null, env, stbl);
  const [retTyExpr, _hrp, _rpred] = (
  al_truthy(hasRet)
    ? xarSplitRetRefinementTp(rawRet, stbl, xarEffTpset(null, stbl), xarEnvToModCtx(env))
    : [null, null, null]
);
  const kw = xarEnvKw(env);
  const b1 = ((body === null) ? [null] : body);
  const muts0 = ((stbl === null) ? null : (stbl.get("__cpp_muts") ?? null));
  const lamMuts = ((muts0 === null) ? xarCppCollectMuts(b1, new Map()) : muts0);
  const pmSet = ((params === null) ? null : xarCppParamRawSet(params, null, new Map()));
  const needRef = (
    al_truthy(xarCppInFnP(stbl))
      ? (
        (!(lamMuts === null))
          ? (
            (al_len(mapKeys(lamMuts)) > 0n)
              ? xarCppMutatesOuterP(b1, xarEnvRmap(env), ((pmSet === null) ? new Map() : pmSet))
              : null
          )
          : null
      )
      : null
  );
  const cap = ((!al_truthy(xarCppInFnP(stbl))) ? "[]" : (al_truthy(needRef) ? "[&]" : "[=]"));
  const usedSyms = ((pmSet === null) ? new Map() : xarCppCollectFormRefsIn(b1, pmSet, new Map()));
  const pstr = xarCppFmtParamsDef(pnames, ptypes, params, hasRest, usedSyms, null);
  const multiRet = (al_truthy(hasRet) ? xarCppMultiRetTyP(retTyExpr) : null);
  const retAnn = (al_truthy(hasRet) ? xarCppRenderRetTypeTp(retTyExpr, kw, env2, stbl, null) : "AlVal");
  const retMode = ((al_equal(retAnn, "AlVal") || (al_len(retAnn) === 0n)) ? "ret" : "ret-typed");
  const stblFn0 = xarCppRecordParamTypes(pnames, ptypes, xarCppStblInFn(stbl));
  const stblFn = xarCppRecordParamLists(pnames, params, null, env2, stblFn0);
  const stblM = mapPut(stblFn, "__cpp_muts", ((al_len(mapKeys(lamMuts)) === 0n) ? null : lamMuts));
  const stblBody = (
    (al_equal(retMode, "ret-typed") && (!al_truthy(multiRet)))
      ? mapPut(stblM, "__cpp_cur_ret_ty", retAnn)
      : mapPut(stblM, "__cpp_cur_ret_ty", null)
  );
  const bstr = xarCppRenderStmts(b1, retMode, 1n, env2, stblBody, multiRet, null);
  return (cap + "(" + pstr + ") -> " + retAnn + " {\n" + bstr + "}");
}

/** Check whether an expression unconditionally yields `int64_t` regardless of operand types so matching `if` branches can emit bare `?:`. */
export function xarCppStaticIntExprP(e: unknown, env: unknown): unknown {
  if (numberp(e)) {
    return (al_bool((e <= 9223372036854775807n)) && al_bool((e >= -9223372036854775808n)));
  } else if ((pairp(e) && symbolp(head(e)))) {
    const hn = al_str(head(e));
    return (
      al_bool(((xarEnvRmap(env).get(hn) ?? null) === null)) &&
      (
        al_equal(hn, "len") ||
        (
          al_equal(hn, "string-length") ||
          (
            al_equal(hn, "vec-len") ||
            (
              al_equal(hn, "i64-vec-len") ||
              (
                al_equal(hn, "i32-vec-len") ||
                (
                  al_equal(hn, "u8-vec-len") ||
                  (
                    al_equal(hn, "string-find") ||
                    (
                      al_equal(hn, "bytes-find-byte") ||
                      (
                        al_equal(hn, "bytes-skip-ws") ||
                        (al_equal(hn, "bytes-u32-at") || (al_equal(hn, "int") || al_equal(hn, "f64->int")))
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
  } else {
    return null;
  }
}

/** Infer a statically known non-`AlVal` C++20 type for `e` when guaranteed identical across branches (preventing `AlVal` ternary ambiguity). */
export function xarCppStaticTy(e: unknown, env: unknown, stbl: unknown): unknown {
  if (al_truthy(xarCppStaticIntExprP(e, env))) {
    return "int64_t";
  } else if (al_truthy(xarCppStaticBoolP(e, env, stbl))) {
    return "bool";
  } else if (f64p(e)) {
    return "double";
  } else if ((pairp(e) && al_eq(head(e), sym("quote")) && symbolp(head(tail(e))))) {
    return "AlSym";
  } else if ((symbolp(e) && (!(e === null)) && (!(al_eq(e, true))) && (!(stbl === null)))) {
    const lt = xarCppResolveAlias((stbl.get(("__cpp_ltype_" + xarCppEnvLookup(al_str(e), env, stbl))) ?? null), env, stbl);
    if ((stringp(lt) &&
      (!(al_equal(lt, "AlVal"))) &&
      (!(al_equal(lt, "auto"))) &&
      (!(al_truthy(stringEqAt(lt, 0n, "AlBox<")))))) {
      return lt;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Check whether two simple inline `if` branches have guaranteed-identical non-`AlVal` C++20 types safe for bare `?:`. */
export function xarCppTernarySameKindP(a: unknown, b: unknown, env: unknown, stbl: unknown): unknown {
  return (
    (stringp(a) && stringp(b))
      ? true
      : (() => {
        const ta = xarCppStaticTy(a, env, stbl);
        const tb = xarCppStaticTy(b, env, stbl);
        return (stringp(ta) && (stringp(tb) && al_equal(ta, tb)));
      })()
  );
}

/** Render each element of a `(vec ...)` expression using matching tuple element types when known. */
export function xarCppRenderTupleArgs(xs: unknown, etys: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(xs)) {
    const et = (pairp(etys) ? head(etys) : null);
    const remEt = (pairp(etys) ? tail(etys) : null);
    const s = (
      (stringp(et) && (al_len(et) > 0n))
        ? xarCppRenderTypedExpr(head(xs), et, env, stbl)
        : xarCppRenderExpr(head(xs), env, stbl)
    );
    return xarCppRenderTupleArgs(tail(xs), remEt, env, stbl, cons(s, acc));
  } else {
    return reverse(cons(xarCppRenderExpr(xs, env, stbl), acc));
  }
}

/** Render a C++20 expression in typed value/return position, adapting `nil`, `bool`, strings, lists, tuples, pairs, optional narrowing, and generic ADT constructors. */
export function xarCppRenderTypedExpr(expr: unknown, rty: unknown, env: unknown, stbl: unknown): unknown {
  const rtyRes = xarCppResolveAlias(rty, env, stbl);
  const isOpt = (stringp(rtyRes) ? stringEqAt(rtyRes, 0n, "std::optional<") : null);
  const isVec = (stringp(rtyRes) ? stringEqAt(rtyRes, 0n, "std::vector<") : null);
  const isMap = (
    stringp(rtyRes)
      ? (al_equal(rtyRes, "AlMap") ? true : stringEqAt(rtyRes, 0n, "std::unordered_map<"))
      : null
  );
  const isPair = (stringp(rtyRes) ? stringEqAt(rtyRes, 0n, "std::pair<") : null);
  const tupEts = xarCppTupleElemTys(rtyRes);
  if (((expr === null) && al_truthy(isOpt))) {
    return "std::nullopt";
  } else if (((expr === null) && al_equal(rtyRes, "bool"))) {
    return "false";
  } else if (((expr === null) && (al_truthy(isVec) || al_truthy(isMap)))) {
    return "{}";
  } else if ((al_truthy(isMap) &&
    pairp(expr) &&
    symbolp(head(expr)) &&
    ((al_equal(al_str(head(expr)), "make-map") && (tail(expr) === null)) ||
      (al_equal(al_str(head(expr)), "map") && (tail(expr) === null))))) {
    return "{}";
  } else if ((al_equal(rtyRes, "bool") &&
    (!(pairp(expr) && symbolp(head(expr)) && al_truthy(xarCppCompoundFormP(expr)))))) {
    return xarCppRenderCond(expr, env, stbl);
  } else if (((!(tupEts === null)) &&
    pairp(expr) &&
    symbolp(head(expr)) &&
    al_truthy(xarStrEq2(al_str(head(expr)), "vec", "__xa_vec_lit")))) {
    const vals = xarCppRenderTupleArgs(tail(expr), tupEts, env, stbl, null);
    return xarFmtDelim("std::make_tuple(", ")", vals, "  ", null, 88n);
  } else if ((al_truthy(isPair) &&
    pairp(expr) &&
    symbolp(head(expr)) &&
    al_equal(al_str(head(expr)), "cons") &&
    (xarProperListLen(tail(expr)) === 2n))) {
    return (rty + "{" + xarCppRenderExpr(head(tail(expr)), env, stbl) + ", " + xarCppRenderExpr(head(tail(tail(expr))), env, stbl) + "}");
  } else if ((al_truthy(isVec) &&
    pairp(expr) &&
    symbolp(head(expr)) &&
    (al_equal(al_str(head(expr)), "list") ||
      al_equal(al_str(head(expr)), "vec") ||
      al_equal(al_str(head(expr)), "__xa_vec_lit")))) {
    const vals = xarCppRenderExprList(tail(expr), env, stbl, null);
    if ((vals === null)) {
      return (rty + "{}");
    } else {
      return xarFmtDelim((rty + "{"), "}", vals, "  ", true, 88n);
    }
  } else if ((al_equal(rtyRes, "std::string") &&
    pairp(expr) &&
    symbolp(head(expr)) &&
    al_equal(al_str(head(expr)), "if") &&
    (xarProperListLen(tail(expr)) >= 2n))) {
    const args = tail(expr);
    const aTh = head(tail(args));
    const aEl = (pairp(tail(tail(args))) ? head(tail(tail(args))) : null);
    const c = xarCppRenderCond(head(args), env, stbl);
    const th = xarCppRenderExpr(aTh, env, stbl);
    const el = (pairp(tail(tail(args))) ? xarCppRenderExpr(aEl, env, stbl) : "\"\"");
    if ((al_truthy(xarStrContainsP(c, "\n")) ||
      al_truthy(xarStrContainsP(th, "\n")) ||
      al_truthy(xarStrContainsP(el, "\n")) ||
      al_truthy(xarCppCompoundFormP(aTh)) ||
      al_truthy(xarCppCompoundFormP(aEl)))) {
      return xarCppRenderExpr(expr, env, stbl);
    } else {
      return ("(" + c + " ? al_str(" + th + ") : al_str(" + el + "))");
    }
  } else if ((stringp(rtyRes) &&
    (al_len(rtyRes) > 0n) &&
    pairp(expr) &&
    symbolp(head(expr)) &&
    al_truthy(xarAdtCtorHeadP(al_str(head(expr)), env, stbl)))) {
    return xarCppRenderAdtLitTy(al_str(head(expr)), tail(expr), env, stbl, rtyRes);
  } else if ((stringp(rtyRes) &&
    (al_len(rtyRes) > 0n) &&
    symbolp(expr) &&
    ((xarEnvRmap(env).get(al_str(expr)) ?? null) === null) &&
    al_truthy(xarAdtZeroFieldInP(expr, env, stbl)))) {
    return xarCppRenderAdtLitTy(al_str(expr), null, env, stbl, rtyRes);
  } else if ((stringp(rtyRes) &&
    (al_len(rtyRes) > 0n) &&
    pairp(expr) &&
    symbolp(head(expr)) &&
    (!(xarT15CppGenericTargs(al_str(head(expr)), rtyRes, env, stbl) === null)))) {
    const hn = al_str(head(expr));
    const targs = xarT15CppGenericTargs(hn, rtyRes, env, stbl);
    const fn = xarCppEnvLookup(hn, env, stbl);
    const vals = xarCppRenderExprList(tail(expr), env, stbl, null);
    return xarFmtDelim((fn + targs + "("), ")", vals, "  ", null, 88n);
  } else if ((stringp(rtyRes) &&
    (al_len(rtyRes) > 0n) &&
    pairp(expr) &&
    symbolp(head(expr)) &&
    al_truthy((() => {
      const hn = al_str(head(expr));
      const rc = xarStripBlkCmts(rtyRes);
      return (
        al_truthy(al_or(xarStrEq2(hn, "get", "map-get"), () => xarStrEq2(hn, "get-or", "map-get-or")))
          ? (
            al_bool((!(al_equal(rc, "AlVal")))) &&
            (al_bool((!(al_equal(rc, "auto")))) && al_bool((!(al_equal(rc, "void")))))
          )
          : null
      );
    })()))) {
    return ("al_narrow<" + xarStripBlkCmts(rtyRes) + ">(" + xarCppRenderExpr(expr, env, stbl) + ")");
  } else if ((symbolp(expr) && stringp(rtyRes) && (al_len(rtyRes) > 0n) && (!(stbl === null)))) {
    const v = xarCppRenderExpr(expr, env, stbl);
    const lt0 = xarCppBindingTy(v, stbl);
    const lt = xarCppResolveAlias(lt0, env, stbl);
    const rtyC = xarStripBlkCmts(rtyRes);
    const ltC = (stringp(lt) ? xarStripBlkCmts(lt) : null);
    if (((!al_truthy(isOpt)) &&
      (!(al_equal(rtyC, "AlVal"))) &&
      stringp(ltC) &&
      al_truthy(stringEqAt(ltC, 0n, "std::optional<")))) {
      if ((al_equal(ltC, "std::optional<>") || al_equal(ltC, ("std::optional<" + rtyC + ">")))) {
        return ("(*" + v + ")");
      } else {
        return ("al_narrow<" + rty + ">(" + v + ")");
      }
    } else if ((al_truthy(isVec) &&
      stringp(ltC) &&
      al_truthy(stringEqAt(ltC, 0n, "std::vector<")) &&
      (!(al_equal(ltC, rtyC))))) {
      return ("al_narrow<" + rty + ">(" + v + ")");
    } else if ((al_truthy(isOpt) &&
      stringp(ltC) &&
      ((al_truthy(stringEqAt(ltC, 0n, "std::optional<")) &&
          (!(al_equal(ltC, "std::optional<>"))) &&
          (!(al_equal(ltC, rtyC)))) ||
        al_equal(ltC, "AlVal") ||
        al_equal(ltC, "auto")))) {
      return ("al_narrow<" + rty + ">(" + v + ")");
    } else if ((al_equal(ltC, "auto") &&
      (!(al_equal(rtyC, "auto"))) &&
      (!(al_equal(rtyC, "void"))) &&
      (!(al_equal(rtyC, "AlVal"))))) {
      return ("al_narrow<" + rty + ">(" + v + ")");
    } else {
      return v;
    }
  } else {
    return xarCppRenderExpr(expr, env, stbl);
  }
}

/** Render a C++20 expression in tail return position, propagating the enclosing function's concrete return type. */
export function xarCppRenderRetExpr(expr: unknown, env: unknown, stbl: unknown): unknown {
  const rty = ((stbl === null) ? null : (stbl.get("__cpp_cur_ret_ty") ?? null));
  const s = xarCppRenderTypedExpr(expr, rty, env, stbl);
  if (al_truthy(xarCppRetNeedsNarrowP(expr, rty, s, env, stbl))) {
    return ("al_narrow<" + rty + ">(" + s + ")");
  } else {
    return s;
  }
}

/**
 * Declared C++20 type of a bound name, preferring the `match`-visible local type and falling back to
 * the parameter type recorded for the dynamic `AlVal` bindings `match` deliberately skips.
 */
export function xarCppBindingTy(nm: unknown, stbl: unknown): unknown {
  if (((stbl === null) || (!stringp(nm)))) {
    return null;
  } else {
    const lt = (stbl.get(("__cpp_ltype_" + nm)) ?? null);
    if (stringp(lt)) {
      return lt;
    } else {
      return (stbl.get(("__cpp_vty_" + nm)) ?? null);
    }
  }
}

/**
 * True when a rendered C++20 type name is a declared alias of a closed union, so its spelling is an
 * `AlVal` whose scalar conversions are `explicit` even though the alias name hides that.
 */
export function xarCppDynAliasP(lt: unknown, stbl: unknown): unknown {
  return (
    stringp(lt)
      ? (
        (!(stbl === null))
          ? (() => {
            const tgt = (stbl.get(("__type_target_" + stringDowncase(lt))) ?? null);
            return (
              (!(tgt === null))
                ? (() => {
                  const c = xarCanonOrNilTy(tgt);
                  return al_or(
                    xarTyOptP(c),
                    () => (
                      pairp(c) &&
                      (
                        symbolp(head(c)) &&
                        (al_bool((!(head(c) === null))) && al_equal(stringDowncase(al_str(head(c))), "or"))
                      )
                    )
                  );
                })()
                : null
            );
          })()
          : null
      )
      : null
  );
}

/**
 * True when a tail `return <name>;` needs an explicit `al_narrow<R>` conversion: C++20 declares the
 * `AlVal` scalar conversions `explicit` and `std::optional<T>` never converts to `T` at all, so a
 * union or nullable binding that a preceding predicate test narrowed would not compile bare.
 */
export function xarCppRetNeedsNarrowP(expr: unknown, rty: unknown, s: unknown, env: unknown, stbl: unknown): unknown {
  return (
    stringp(rty)
      ? (
        (al_len(rty) > 0n)
          ? (
            (!(al_equal(rty, "auto")))
              ? (
                (!(al_equal(rty, "void")))
                  ? (
                    (!(al_truthy(stringEqAt(rty, 0n, "AlVal"))))
                      ? (
                        (!(expr === null))
                          ? (
                            symbolp(expr)
                              ? (
                                al_equal(s, xarCppEnvLookup(al_str(expr), env, stbl))
                                  ? (() => {
                                    const lt = xarCppBindingTy(s, stbl);
                                    return (
                                      stringp(lt)
                                        ? (
                                          (!(al_equal(lt, rty)))
                                            ? (
                                              al_equal(lt, "auto")
                                                ? true
                                                : al_or(
                                                  stringEqAt(lt, 0n, "AlVal"),
                                                  () => al_or(stringEqAt(lt, 0n, "std::optional<"), () => xarCppDynAliasP(lt, stbl))
                                                )
                                            )
                                            : null
                                        )
                                        : null
                                    );
                                  })()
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
}

/**
 * Split rendered C++20 call arguments into `k` fixed leading arguments plus one braced
 * `{...}` tail, so a call to a variadic `&rest` function matches the single
 * `const std::vector<T>&` parameter its rendered signature declares.
 */
export function xarCppPackArgsLoop(vals: unknown, k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return reverse(cons(("{" + stringJoin(vals, ", ") + "}"), acc));
  } else {
    return xarCppPackArgsLoop(tail(vals), al_wrap((k - 1n)), cons(head(vals), acc));
  }
}

/**
 * Pack a C++20 call's variadic tail, leaving the arguments untouched for fixed-arity callees and for
 * calls that supply fewer arguments than the callee's fixed parameters.
 */
export function xarCppPackArgs(vals: unknown, k: unknown): unknown {
  if (((k < 0n) || (xarProperListLen(vals) < k))) {
    return vals;
  } else {
    return xarCppPackArgsLoop(vals, k, null);
  }
}

/**
 * Render a call to a user-defined function, resolving the callee's prescanned parameter types (in
 * callee module scope) so bare ADT variant arguments and variadic `&rest` tails render against the
 * signature they target.
 */
export function xarCppRenderUserCall(hn: unknown, args: unknown, env: unknown, stbl: unknown): unknown {
  const fn = xarCppEnvLookup(hn, env, stbl);
  const ptmap = ((stbl === null) ? null : (stbl.get("__cpp_fn_ptys") ?? null));
  const entry = (
    (ptmap === null)
      ? null
      : (() => {
        const cm = xarEnvCurmod(env);
        if (((bytesFindByte(hn, 0n, 47n) < 0n) &&
          al_truthy((() => {
            const uq = xarEnvUnqual(env);
            return (al_bool((uq === null)) || al_bool((!uq.has(stringDowncase(hn)))));
          })()))) {
          const low = stringDowncase(hn);
          const h1 = ((cm === null) ? null : (ptmap.get((cm + "/" + low)) ?? null));
          if ((!(h1 === null))) {
            return h1;
          } else {
            return (ptmap.get(low) ?? null);
          }
        } else {
          const [tmod, mem] = xarResolveModSym(hn, null, env, stbl);
          if ((!(tmod === null))) {
            return (ptmap.get((tmod + "/" + stringDowncase(mem))) ?? null);
          } else {
            const low = stringDowncase(hn);
            const h1 = ((cm === null) ? null : (ptmap.get((cm + "/" + low)) ?? null));
            if ((!(h1 === null))) {
              return h1;
            } else {
              return (ptmap.get(low) ?? null);
            }
          }
        }
      })()
  );
  const vals0 = (
    (entry === null)
      ? xarCppRenderExprList(args, env, stbl, null)
      : (() => {
        const tyEnv = xarCppEnvForCalleeMod(env, al_at(entry, 0n), stbl);
        return xarCppRenderCallArgs(args, al_at(entry, 2n), al_at(entry, 1n), env, tyEnv, stbl, null);
      })()
  );
  const vals = xarCppPackArgs(vals0, xarVarfnCallK(hn, env, stbl, "cpp"));
  return xarFmtDelim((fn + "("), ")", vals, "  ", null, 88n);
}

/** Render an indexed lookup (`at`/`vec-ref`/`nth`), emitting compile-time `al_at_c<K>(c)` for non-negative integer literals (supporting `std::tuple`). */
export function xarCppRenderIndexCall(fnDyn: unknown, cAst: unknown, iAst: unknown, env: unknown, stbl: unknown): unknown {
  const cs = xarCppRenderExpr(cAst, env, stbl);
  if ((numberp(iAst) && (iAst >= 0n) && (iAst <= 64n))) {
    return ("al_at_c<" + al_str(iAst) + ">(" + cs + ")");
  } else {
    return (fnDyn + "(" + cs + ", " + xarCppRenderExpr(iAst, env, stbl) + ")");
  }
}

/** Render indexed access and primitive runtime calls before compound expressions. */
// local
function xarCppRenderPrimitiveCall(expr: unknown, hn: string, args: unknown, n: bigint, env: unknown, stbl: unknown): string {
  return xarCgeMCond(
    hn,
    n,
    xarCppMCall(args, env, stbl),
    (
      (
        al_equal(hn, "at") ||
        (al_equal(hn, "char-code-at") || (al_equal(hn, "byte") || al_equal(hn, "elt")))
      ) &&
      al_bool((n === 2n))
    )(xarCppRenderIndexCall("al_at", head(args), head(tail(args)), env, stbl)),
    "al_at_c<0>"(1n, "char-code"),
    "al_string_ref"(2n, "string-ref"),
    (al_equal(hn, "nth") && al_bool((n === 2n)))(xarCppRenderIndexCall("al_nth", head(args), head(tail(args)), env, stbl)),
    (
      (
        al_equal(hn, "vec-ref") ||
        (
          al_equal(hn, "pvec-ref") ||
          (
            al_equal(hn, "xa-pvec-ref") ||
            (
              al_equal(hn, "i64-vec-ref") ||
              (
                al_equal(hn, "f64-vec-ref") ||
                (al_equal(hn, "f32-vec-ref") || (al_equal(hn, "i32-vec-ref") || al_equal(hn, "u8-vec-ref")))
              )
            )
          )
        )
      ) &&
      al_bool((n === 2n))
    )(xarCppRenderIndexCall("al_vec_ref", head(args), head(tail(args)), env, stbl)),
    "al_i64_vec_from_list"(1n, "i64-vec-from-list"),
    "al_f64_vec_from_list"(1n, "f64-vec-from-list"),
    "al_f32_vec_from_list"(1n, "f32-vec-from-list"),
    "al_i32_vec_from_list"(1n, "i32-vec-from-list"),
    "al_u8_vec_from_list"(1n, "u8-vec-from-list"),
    "al_vec_sum"(1n, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum"),
    "al_i32_vec_make"(2n, "i32-vec-make"),
    "al_i64_vec_make"(2n, "i64-vec-make"),
    "al_f64_vec_make"(2n, "f64-vec-make"),
    "al_f32_vec_make"(2n, "f32-vec-make"),
    "al_u8_vec_make"(2n, "u8-vec-make"),
    "al_vec_make"(2n, "vec-make"),
    "al_vec_set"(
      3n,
      "vec-set",
      "pvec-set",
      "i32-vec-set",
      "i64-vec-set",
      "f64-vec-set",
      "f32-vec-set",
      "u8-vec-set"
    ),
    "al_vec_push"(2n, "vec-push", "pvec-push"),
    "al_vec_dot"(2n, "i32-vec-dot", "i64-vec-dot", "f64-vec-dot", "f32-vec-dot"),
    "al_u8_vec_find"(3n, "u8-vec-find"),
    "al_get"(2n, "map-get", "get"),
    "al_map_get_or"(3n, "map-get-or", "get-or"),
    "al_map_fold"(3n, "map-fold"),
    "al_vec_get_or"(3n, "vec-get-or", "pvec-get-or"),
    "al_list_head_or"(2n, "list-head-or"),
    "al_has"(2n, "map-has", "has"),
    "al_put"(3n, "map-put", "put"),
    "al_del"(2n, "map-del", "del"),
    "al_map_keys"(1n, "map-keys"),
    "al_map_vals"(1n, "map-vals"),
    "al_sub"(3n, "slice", "substring", "sub", "vec-slice"),
    "al_len"(
      1n,
      "string-length",
      "vec-len",
      "pvec-len",
      "xa-pvec-len",
      "map-len",
      "length",
      "slice-len",
      "bytes-len",
      "i64-vec-len",
      "f64-vec-len",
      "f32-vec-len",
      "i32-vec-len",
      "u8-vec-len",
      "len"
    ),
    (xarStrEq2(hn, "string-append", "cat"))(
      (() => {
        const vals = xarCppRenderExprList(args, env, stbl, null);
        if ((vals === null)) {
          return "std::string{}";
        } else if ((tail(vals) === null)) {
          return head(vals);
        } else {
          return ("al_cat(" + stringJoin(vals, ", ") + ")");
        }
      })()
    ),
    "al_str"(1n, "str", "number-to-string", "symbol-to-string", "f64->str", "f64-to-str"),
    "al_sym"(1n, "string-to-symbol", "sym"),
    "al_int"(1n, "int", "string-to-number", "f64->int", "f64-to-int"),
    "al_f64"(1n, "f64", "int->f64", "int-to-f64"),
    "al_is_pair"(1n, "pairp"),
    "al_is_vec"(1n, "vecp", "pvecp", "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"),
    "al_is_sym"(1n, "symbolp"),
    "al_is_str"(1n, "stringp"),
    "al_is_int"(1n, "numberp"),
    "al_is_f64"(1n, "f64p"),
    "al_is_map"(1n, "mapp"),
    "al_is_list"(1n, "listp"),
    "al_is_future"(1n, "futurep"),
    "al_is_pid"(1n, "pidp"),
    "al_is_fn"(1n, "fnp"),
    "al_reverse"(1n, "reverse"),
    (al_equal(hn, "append") && al_bool((n >= 2n)))(
      (() => {
        const vals = xarCppRenderExprList(args, env, stbl, null);
        return xarRenderHelperFold("al_append", tail(vals), head(vals));
      })()
    ),
    "al_sha256"(1n, "sha256"),
    "al_hmac_sha256"(2n, "hmac-sha256"),
    "al_member"(2n, "member"),
    "al_assoc"(2n, "assoc"),
    "al_format_sexp"(1n, "format-sexp"),
    "al_string_join"(2n, "string-join"),
    "al_string_downcase"(1n, "string-downcase"),
    "al_string_find"(3n, "string-find"),
    "al_string_eq_at"(3n, "string-eq-at"),
    "al_bytes_concat"(1n, "bytes-concat"),
    "al_bytes_byte"(1n, "bytes-byte"),
    "al_bytes_find_byte"(3n, "bytes-find-byte"),
    "al_bytes_skip_ws"(2n, "bytes-skip-ws"),
    "al_bytes_scan_atom"(2n, "bytes-scan-atom"),
    "al_bytes_u32_at"(2n, "bytes-u32-at"),
    "al_bytes_u32"(1n, "bytes-u32"),
    "al_bytes_u64"(1n, "bytes-u64"),
    "al_bytes_u16"(1n, "bytes-u16"),
    "al_bytes_i64"(1n, "bytes-i64"),
    "al_bytes_write_file"(2n, "bytes-write-file"),
    "al_bytes_read_file"(1n, "bytes-read-file"),
    "al_try"(1n, "xa-try"),
    "al_parse_lisp"(1n, "parse-lisp"),
    "al_try_parse_lisp"(1n, "try-parse-lisp", "xa-std-parse-lisp-try"),
    "al_read_file"(1n, "read-file", "mmap-file"),
    "al_jit_call"(GtEq(2n), "xa-jit-call"),
    "al_write_file"(2n, "write-file"),
    "al_write_stdout"(1n, "write-stdout"),
    "al_write_stderr"(1n, "write-stderr"),
    "al_print_err"(1n, "print-err"),
    "al_sys_exec"(2n, "sys-exec"),
    "al_sys_time_ns"(0n, "sys-time-ns"),
    "al_sys_wall_seconds"(0n, "sys-wall-seconds"),
    "al_sys_stat"(1n, "sys-stat"),
    "al_sys_argv"(0n, "sys-argv"),
    "al_sys_env"(1n, "sys-env"),
    "al_sys_mkdir"(1n, "sys-mkdir"),
    "al_sys_unlink"(1n, "sys-unlink"),
    "al_sys_rmdir"(1n, "sys-rmdir"),
    "al_sys_exit"(1n, "sys-exit"),
    "al_sys_getpid"(0n, "sys-getpid"),
    "al_sys_sleep_ms"(1n, "sys-sleep-ms"),
    "al_self"(0n, "self"),
    "al_make_pid"(2n, "make-pid"),
    "al_spawn"(GtEq(1n), "spawn"),
    "al_send"(2n, "send"),
    "al_recv"(0n, "recv"),
    "al_monitor"(1n, "monitor"),
    "al_node_listen"(GtEq(1n), "node-listen"),
    "al_node_connect"(GtEq(1n), "node-connect"),
    "al_node_send"(GtEq(2n), "node-send"),
    "al_pmap"(2n, "pmap", "pmap-vec"),
    "al_pfold"(3n, "pfold"),
    "al_abs"(1n, "abs"),
    "al_min"(2n, "min"),
    "al_max"(2n, "max"),
    "al_sqrt"(1n, "sqrt"),
    "al_floor"(1n, "floor"),
    "al_ceil"(1n, "ceil"),
    "al_round"(1n, "round"),
    "al_print"(1n, "print"),
    t(xarCppRenderCompoundCall(expr, hn, args, n, env, stbl))
  );
}

/** Render constructors and compound expressions, falling back to scoped user calls. */
// local
function xarCppRenderCompoundCall(expr: unknown, hn: string, args: unknown, n: bigint, env: unknown, stbl: unknown): string {
  return xarCgeMCond(
    hn,
    n,
    xarCppMCall(args, env, stbl),
    "al_cons"(2n, "cons"),
    "al_head"(1n, "car"),
    "al_tail"(1n, "cdr"),
    "al_head(al_tail("("))")(1n, "cadr"),
    "al_tail(al_tail("("))")(1n, "cddr"),
    "al_head(al_head("("))")(1n, "caar"),
    "al_tail(al_head("("))")(1n, "cdar"),
    "al_head(al_tail(al_tail("(")))")(1n, "caddr"),
    (al_equal(hn, "list") && al_bool((n === 0n)))("nullptr"),
    (al_equal(hn, "list"))(
      (() => {
        const de = xarT18bCppDynListElem(args, env, stbl);
        if ((!(de === null))) {
          return xarFmtDelim(
            ("std::vector<" + de + ">{"),
            "}",
            xarCppRenderExprList(args, env, stbl, null),
            "  ",
            true,
            88n
          );
        } else {
          return xarFmtDelim("al_list(", ")", xarCppRenderExprList(args, env, stbl, null), "  ", null, 88n);
        }
      })()
    ),
    (al_equal(hn, "vec") || al_equal(hn, "pvec"))(
      (() => {
        const de = xarT18bCppDynListElem(args, env, stbl);
        return xarFmtDelim(
          ("std::vector<" + ((de === null) ? "AlVal" : de) + ">{"),
          "}",
          xarCppRenderExprList(args, env, stbl, null),
          "  ",
          true,
          88n
        );
      })()
    ),
    (al_equal(hn, "make-map") && al_bool((n === 0n)))("AlMap{}"),
    (al_equal(hn, "map"))(xarCppRenderMapExpr(args, env, stbl)),
    (al_equal(hn, "funcall") && al_bool((n >= 1n)))(
      (() => {
        const f = xarCppWrapRecv(xarCppRenderExpr(head(args), env, stbl));
        const vals0 = xarCppRenderExprList(tail(args), env, stbl, null);
        const restVals = xarCppPackArgs(vals0, xarLamvarCallK(head(args), stbl));
        return (f + "(" + stringJoin(restVals, ", ") + ")");
      })()
    ),
    (al_equal(hn, "apply") && al_bool((n === 2n)))(
      (
        (symbolp(head(args)) &&
          al_equal(al_str(head(args)), "vec") &&
          ((xarEnvRmap(env).get("vec") ?? null) === null))
          ? ("al_vec_from_list(" + xarCppRenderExpr(head(tail(args)), env, stbl) + ")")
          : ("al_apply(" + xarCppRenderExpr(head(args), env, stbl) + ", " + xarCppRenderExpr(head(tail(args)), env, stbl) + ")")
      )
    ),
    (al_equal(hn, "future") && al_bool((n >= 1n)))(
      (() => {
        const cap = xarCppCapVal(stbl);
        const stblIn = mapPut(xarCppStblInFn(stbl), "__cpp_cur_ret_ty", null);
        const bstr = xarCppRenderStmts(args, "ret", 1n, env, stblIn, null, null);
        return ("al_future(" + cap + "() -> AlVal {\n" + bstr + "})");
      })()
    ),
    "al_force"(1n, "force"),
    (al_equal(hn, "values"))(
      (() => {
        const vals = xarCppRenderExprList(args, env, stbl, null);
        if ((vals === null)) {
          return "nullptr";
        } else if ((tail(vals) === null)) {
          return head(vals);
        } else {
          return ("al_values(" + stringJoin(vals, ", ") + ")");
        }
      })()
    ),
    (al_equal(hn, "lambda"))(
      (
        pairp(args)
          ? xarCppRenderLambdaExpr(head(args), tail(args), env, stbl)
          : xarCppRenderLambdaExpr(null, null, env, stbl)
      )
    ),
    (al_equal(hn, "catch-return"))(
      (() => {
        const cap = xarCppCapRef(stbl);
        const stblIn = mapPut(xarCppStblInFn(stbl), "__cpp_cur_ret_ty", null);
        const bstr = xarCppRenderStmts(((args === null) ? [null] : args), "ret", 1n, env, stblIn, null, null);
        return ("al_catch_return(" + cap + "() -> AlVal {\n" + bstr + "})");
      })()
    ),
    (al_equal(hn, "return-val"))(("al_return_val(" + ((args === null) ? "nullptr" : xarCppRenderExpr(head(args), env, stbl)) + ")")),
    (al_equal(hn, "error"))(
      (() => {
        const vals = xarCppRenderExprList(args, env, stbl, null);
        return ("al_error(" + al_list_head_or(vals, "\"error\"") + ")");
      })()
    ),
    (
      al_equal(hn, "let") ||
      (
        al_equal(hn, "par-let") ||
        (
          al_equal(hn, "let*") ||
          (
            al_equal(hn, "mv-let") ||
            (
              al_equal(hn, "bind") ||
              (
                al_equal(hn, "progn") ||
                (
                  al_equal(hn, "with-arena") ||
                  (
                    al_equal(hn, "cond") ||
                    (
                      al_equal(hn, "case") ||
                      (
                        al_equal(hn, "match") ||
                        (al_equal(hn, "recv-match") || (al_equal(hn, "setq") || al_equal(hn, "while")))
                      )
                    )
                  )
                )
              )
            )
          )
        )
      )
    )(
      ((al_equal(hn, "setq") && (!((xarProperListLen(args) === 2n) && symbolp(head(args))))) ? "nullptr" : ((al_truthy(xarStrEq2(hn, "mv-let", "bind")) && (!(pairp(args) && pairp(tail(args))))) ? "nullptr" : (((al_equal(hn, "let") ||
          al_equal(hn, "par-let") ||
          al_equal(hn, "let*") ||
          al_equal(hn, "case") ||
          al_equal(hn, "match") ||
          al_equal(hn, "recv-match") ||
          al_equal(hn, "while")) &&
        (!pairp(args))) ? "nullptr" : xarCppRenderIife(expr, env, stbl))))
    ),
    (xarT21aCallP(hn, env, stbl))(xarT21aCppCall(hn, args, env, stbl)),
    (xarAdtCtorHeadP(hn, env, stbl))(xarCppRenderAdtLit(hn, args, env, stbl)),
    t(
      (() => {
        const accHit = ((n === 1n) ? xarCppTryStructAcc(hn, head(args), env, stbl) : null);
        if ((!(accHit === null))) {
          return accHit;
        } else {
          const predHit = ((n === 1n) ? xarCppTryTypePred(hn, head(args), env, stbl) : null);
          if ((!(predHit === null))) {
            return predHit;
          } else {
            return xarCppRenderUserCall(hn, args, env, stbl);
          }
        }
      })()
    )
  );
}

/** Resolve shadowed calls, quotation, and operators before dispatching other C++20 calls. */
export function xarCppRenderBuiltinExpr(expr: unknown, env: unknown, stbl: unknown): unknown {
  const hd = head(expr);
  const args = tail(expr);
  const hn = al_str(hd);
  const n = xarProperListLen(args);
  return xarCgeMCond(
    hn,
    n,
    xarCppMCall(args, env, stbl),
    (al_equal(hn, "__xar_t15_call"))(xarT15CppRenderCall(args, env, stbl)),
    (al_equal(hn, "__xar_t18b_dyn_pack"))(xarT18bCppDynPack(args, env, stbl)),
    (al_equal(hn, "__xar_t18b_dyn_call"))(xarT18bCppDynCall(args, env, stbl)),
    (al_equal(hn, "__xar_t21_vecop"))(xarT21RenderCpp(args, env, stbl)),
    (
      al_bool((!al_truthy(xarCppSpecialHeadP(hn)))) &&
      al_bool((!((xarEnvRmap(env).get(hn) ?? null) === null)))
    )(xarCppRenderUserCall(hn, args, env, stbl)),
    xarFpxBuiltinP(hn)(xarCppMCall((xarFpxHelper(hn, n, "cpp") + "("), ")", args, env, stbl)),
    (al_equal(hn, "quote"))((pairp(args) ? xarCppRenderQuote(head(args)) : "nullptr")),
    (al_equal(hn, "quasiquote"))((pairp(args) ? ("al_quasiquote(" + xarCppRenderQq(head(args), env, stbl, 1n) + ")") : "nullptr")),
    "al_unquote"(1n, "unquote"),
    "al_unquote_splice"(1n, "unquote-splicing"),
    (al_equal(hn, "->>"))(xarCppRenderExpr(xarDesugarThread(args, env), env, stbl)),
    (al_equal(hn, "__xa_vec_lit"))(
      xarFmtDelim(
        "std::vector<AlVal>{",
        "}",
        xarCppRenderExprList(args, env, stbl, null),
        "  ",
        true,
        88n
      )
    ),
    (xarStrEq2(hn, "and", "or"))(xarCppRenderAndor(hn, args, env, stbl)),
    "al_eq"(2n, "eq"),
    "al_equal"(2n, "equal"),
    (al_truthy(xarStrEq2(hn, "fxnot", "bit-not")) ? al_bool((n === 1n)) : null)(("(~" + xarCppWrapRecv(xarCppRenderExpr(head(args), env, stbl)) + ")")),
    xarCppInfixOp(hn)(xarCppRenderInfix(hn, args, env, stbl)),
    (al_equal(hn, "not") && al_bool((n === 1n)))(xarCppRenderCond(expr, env, stbl)),
    (al_equal(hn, "null") && al_bool((n === 1n)))(
      (() => {
        const arg = head(args);
        return ((al_truthy(xarCppExprIsListP(arg, env, stbl)) ? "al_list_empty(" : "al_is_null(") + xarCppRenderExpr(arg, env, stbl) + ")");
      })()
    ),
    (al_equal(hn, "if") && al_bool((n >= 2n)))(
      (() => {
        const aTh = head(tail(args));
        const aEl = ((n >= 3n) ? head(tail(tail(args))) : null);
        const c = xarCppRenderCond(head(args), env, stbl);
        const th = xarCppRenderExpr(aTh, env, stbl);
        const el = ((n >= 3n) ? xarCppRenderExpr(aEl, env, stbl) : "nullptr");
        if ((al_truthy(xarStrContainsP(c, "\n")) ||
          al_truthy(xarStrContainsP(th, "\n")) ||
          al_truthy(xarStrContainsP(el, "\n")) ||
          al_truthy(xarCppCompoundFormP(aTh)) ||
          al_truthy(xarCppCompoundFormP(aEl)))) {
          return xarCppRenderIife(expr, env, stbl);
        } else if (((n >= 3n) && al_truthy(xarCppTernarySameKindP(aTh, aEl, env, stbl)))) {
          return ("(" + c + " ? " + th + " : " + el + ")");
        } else {
          const cap = xarCppCapRef(stbl);
          return ("al_if(" + c + ", " + cap + "() { return " + th + "; }, " + cap + "() { return " + el + "; })");
        }
      })()
    ),
    t(xarCppRenderPrimitiveCall(expr, hn, args, n, env, stbl))
  );
}

/** Render any Alien expression in value position to a C++20 expression string. */
export function xarCppRenderExpr(expr: unknown, env: unknown, stbl: unknown): unknown {
  if (al_truthy(xarT18MarkerP(expr))) {
    return xarT18Expr(expr, env, stbl, "cpp");
  } else if ((expr === null)) {
    return "nullptr";
  } else if ((al_eq(expr, true) && ((xarEnvRmap(env).get("t") ?? null) === null))) {
    return "true";
  } else if (numberp(expr)) {
    return xarCppIntLit(expr);
  } else if (f64p(expr)) {
    return xarCppF64Lit(expr);
  } else if (stringp(expr)) {
    return xarCppEscapeStr(expr);
  } else if (symbolp(expr)) {
    const raw = al_str(expr);
    if ((al_truthy(xarCppKeywordSymP(raw)) && ((xarEnvRmap(env).get(raw) ?? null) === null))) {
      return ("al_sym(" + xarCppEscapeStr(raw) + ")");
    } else if ((((xarEnvRmap(env).get(raw) ?? null) === null) &&
      al_truthy(xarAdtZeroFieldInP(expr, env, stbl)))) {
      return xarCppRenderAdtLit(raw, null, env, stbl);
    } else {
      return xarCppEnvLookup(raw, env, stbl);
    }
  } else if (vecp(expr)) {
    return xarFmtDelim(
      "std::vector<AlVal>{",
      "}",
      xarCppRenderExprList(xarVecToList(expr), env, stbl, null),
      "  ",
      true,
      88n
    );
  } else if (pairp(expr)) {
    const hd = head(expr);
    if (symbolp(hd)) {
      return xarCppRenderBuiltinExpr(expr, env, stbl);
    } else {
      const f = xarCppWrapRecv(xarCppRenderExpr(hd, env, stbl));
      const vals = xarCppRenderExprList(tail(expr), env, stbl, null);
      return (f + "(" + stringJoin(vals, ", ") + ")");
    }
  } else {
    return xarCppEscapeStr(formatSexp(expr));
  }
}

/** Compile a fixed-length `(list ...)` match pattern into nested C++20 `al_is_pair`/`al_head`/`al_tail` checks. */
export function xarCppPatList(pats: unknown, scrut: unknown, env: unknown, stbl: unknown): unknown {
  if ((!pairp(pats))) {
    return ("al_is_null(" + scrut + ")");
  } else {
    const c0 = xarCppPatCond(head(pats), ("al_head(" + scrut + ")"), env, stbl);
    const c1 = xarCppPatList(tail(pats), ("al_tail(" + scrut + ")"), env, stbl);
    const parts = (
      al_equal(c0, "true")
        ? [("al_is_pair(" + scrut + ")"), c1]
        : [("al_is_pair(" + scrut + ")"), c0, c1]
    );
    return xarFmtBinChain(parts, "&&", "  ", 92n);
  }
}

