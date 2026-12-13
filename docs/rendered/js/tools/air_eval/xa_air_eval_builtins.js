// [Alien pure view (js) | 93 fns, 0 structs | 45 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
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
function al_vec_ref(v, i) { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_list_head_or(xs, d) { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}
function al_div(a, b) { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Tests whether a dereferenced scrutinee matches a parsed `switch` / `h.case` key descriptor. */
/** @param {unknown} v @param {XaaeAnyList} kdesc @returns {boolean} */
function xaireMatchSwKeyP(v, kdesc) {
  const ktag = head(kdesc);
  if (al_eq(ktag, sym("k-int"))) {
    const nv = xaireUnwrapStrictInt(v);
    return (numberp(nv) && al_bool((nv === nth(1n, kdesc))));
  } else if (al_eq(ktag, sym("k-sym"))) {
    return (
      al_bool((!(v === null))) &&
      (al_bool((!(al_eq(v, true)))) && (symbolp(v) && al_equal(symbolToString(v), nth(1n, kdesc))))
    );
  } else if (al_eq(ktag, sym("k-str"))) {
    return (stringp(v) && al_equal(v, nth(1n, kdesc)));
  } else if (al_eq(ktag, sym("k-nil"))) {
    return al_bool((v === null));
  } else if (al_eq(ktag, sym("k-t"))) {
    return al_eq(v, true);
  } else {
    return null;
  }
}

/** Scans `switch` / `h.case` arms in order, returning the first matching target block or trailing default `blk-ref`. */
/** @param {unknown} v @param {XaaeAnyList} arms @param {XaaeGenSet} deadGens */
function xaireMatchCaseArms(v, arms, deadGens) {
  if ((arms === null)) {
    return null;
  } else {
    const arm = head(arms);
    if (al_eq(head(arm), sym("sw-arm"))) {
      if (al_truthy(xaireMatchSwKeyP(v, nth(1n, arm)))) {
        return nth(2n, arm);
      } else {
        return xaireMatchCaseArms(v, tail(arms), deadGens);
      }
    } else if (al_eq(head(arm), sym("blk-ref"))) {
      return arm;
    } else {
      return xaireMatchCaseArms(v, tail(arms), deadGens);
    }
  }
}

/** Checks a function's attribute list for `var-results`, indicating variable-arity multi-value return padding. */
/** @param {XaaeAnyList} attrs @returns {boolean} */
function xaireVarResultsP(attrs) {
  if ((attrs === null)) {
    return null;
  } else if (al_equal(xaireIdentStr(head(attrs)), "var-results")) {
    return true;
  } else {
    return xaireVarResultsP(tail(attrs));
  }
}

/** Determines whether a call site should pad/truncate multi-value returns (indirect/MV/builtin calls or `var-results` callees). */
/** @param {readonly unknown[]} calleeFn @param {XaaeState} st @returns {boolean} */
function xaireCallFillsResultsP(calleeFn, st) {
  const ins = al_vec_ref(al_at(xaireStBlk(st), 3n), xaireStPc(st));
  const op = nth(2n, ins);
  const args = nth(3n, ins);
  const rname = ((al_equal(op, "call.rt") && pairp(args)) ? nth(1n, head(args)) : null);
  return (
    al_equal(op, "call.clo")
      ? true
      : (
        al_equal(op, "h.mv.call")
          ? true
          : (
            al_equal(rname, "rt_b_funcall")
              ? true
              : (
                al_equal(rname, "rt_b_apply")
                  ? true
                  : al_or(
                    xaireVarResultsP(al_at(calleeFn, 7n)),
                    () => al_bool((xaireListLen(al_at(calleeFn, 3n)) >= 1n))
                  )
              )
          )
      )
  );
}

/** Removes any existing occurrence of guard kind `k` from a pending ret-guard list before move-to-front insertion. */
function xaireRgRemove(k, rgs, acc) {
  if ((rgs === null)) {
    return reverse(acc);
  } else if (al_equal(k, head(rgs))) {
    return xaireRgRemove(k, tail(rgs), acc);
  } else {
    return xaireRgRemove(k, tail(rgs), cons(head(rgs), acc));
  }
}

/** Inserts guard kind `k` at the front of the active frame's pending ret-guard list (preserving inner-to-outer order). */
function xaireRgAdd(k, rgs) {
  if ((k === null)) {
    return rgs;
  } else {
    return cons(k, xaireRgRemove(k, rgs, null));
  }
}

/** Extracts the string kind from a terminator's `(attr ret-guard <kind>)` attribute, or nil when absent. */
function xaireTermRetguard(attrs) {
  if ((attrs === null)) {
    return null;
  } else if ((pairp(head(attrs)) &&
    al_equal(xaireIdentStr(head(head(attrs))), "ret-guard") &&
    pairp(tail(head(attrs))))) {
    const v = nth(1n, head(attrs));
    if (stringp(v)) {
      return v;
    } else if (symbolp(v)) {
      return symbolToString(v);
    } else {
      return null;
    }
  } else {
    return xaireTermRetguard(tail(attrs));
  }
}

/** Records a tailcall's ret-guard kind in O(1) space on the top call-stack frame (or a single `'root-rg` frame). */
function xairePushTailRg(rg, st) {
  if ((rg === null)) {
    return st;
  } else {
    const cstk = xaireStCstk(st);
    const ncstk = ((cstk === null) ? [[sym("root-rg"), null, null, null, null, -1n, null, null, [rg]]] : (al_eq(head(head(cstk)), sym("root-rg")) ? (() => {
      const fr = head(cstk);
      return cons(
        [sym("root-rg"), null, null, null, null, -1n, null, null, xaireRgAdd(rg, nth(8n, fr))],
        tail(cstk)
      );
    })() : (al_eq(head(head(cstk)), sym("try-frame")) ? (() => {
      const fr = head(cstk);
      return cons(
        [
          sym("try-frame"),
          nth(1n, fr),
          nth(2n, fr),
          nth(3n, fr),
          nth(4n, fr),
          nth(5n, fr),
          nth(6n, fr),
          nth(7n, fr),
          xaireRgAdd(rg, nth(8n, fr)),
          nth(9n, fr),
          nth(10n, fr),
          nth(11n, fr)
        ],
        tail(cstk)
      );
    })() : (al_eq(head(head(cstk)), sym("fold-frame")) ? (() => {
      const fr = head(cstk);
      return cons(
        [
          sym("fold-frame"),
          nth(1n, fr),
          nth(2n, fr),
          nth(3n, fr),
          nth(4n, fr),
          nth(5n, fr),
          nth(6n, fr),
          nth(7n, fr),
          xaireRgAdd(rg, nth(8n, fr)),
          nth(9n, fr),
          nth(10n, fr),
          nth(11n, fr),
          nth(12n, fr),
          nth(13n, fr)
        ],
        tail(cstk)
      );
    })() : (() => {
      const fr = head(cstk);
      return cons(
        [
          nth(0n, fr),
          nth(1n, fr),
          nth(2n, fr),
          nth(3n, fr),
          nth(4n, fr),
          nth(5n, fr),
          nth(6n, fr),
          nth(7n, fr),
          xaireRgAdd(rg, nth(8n, fr))
        ],
        tail(cstk)
      );
    })()))));
    return [
      al_vec_ref(st, 0n),
      al_vec_ref(st, 1n),
      al_vec_ref(st, 2n),
      al_vec_ref(st, 3n),
      ncstk,
      al_vec_ref(st, 5n),
      al_vec_ref(st, 6n),
      al_vec_ref(st, 7n),
      al_vec_ref(st, 8n),
      al_vec_ref(st, 9n),
      al_vec_ref(st, 10n),
      al_vec_ref(st, 11n),
      al_vec_ref(st, 12n),
      al_vec_ref(st, 13n),
      al_vec_ref(st, 14n),
      al_vec_ref(st, 15n),
      al_vec_ref(st, 16n),
      al_vec_ref(st, 17n),
      al_vec_ref(st, 18n),
      al_vec_ref(st, 19n),
      al_vec_ref(st, 20n),
      al_vec_ref(st, 21n)
    ];
  }
}

/** Checks a single return value against a pending list of ret-guard kinds in inner-to-outer order, trapping on mismatch. */
function xaireCheckRgsLoop(rgs, v, dgen, mem) {
  if ((rgs === null)) {
    return [true, true];
  } else if (al_equal(head(rgs), "any")) {
    return xaireCheckRgsLoop(tail(rgs), v, dgen, mem);
  } else {
    const [okm, hit] = xaireValIsKindP(v, head(rgs), dgen, mem);
    if ((okm === null)) {
      return [null, hit];
    } else if ((hit === null)) {
      return [null, [sym("trap"), "type", ("ret-guard failed: expected " + head(rgs))]];
    } else {
      return xaireCheckRgsLoop(tail(rgs), v, dgen, mem);
    }
  }
}

/** Truncates multi-value results to one value and runs any pending frame ret-guards before resuming the caller. */
function xaireApplyFrameRgs(rgs, rvals, dgen, mem) {
  if ((rgs === null)) {
    return [true, rvals];
  } else {
    const v0 = (pairp(rvals) ? head(rvals) : null);
    const [ok, err] = xaireCheckRgsLoop(rgs, v0, dgen, mem);
    if ((ok === null)) {
      return [null, err];
    } else {
      return [true, [v0]];
    }
  }
}

/**
 * Invokes an AIR function (with optional active closure), performing O(1) TCO frame replacement
 * on tail calls and trapping if a tail call occurs inside an active catch or arena region.
 */
/** @param {readonly unknown[]} calleeFn @param {XaaeAnyList} argVals @param {unknown} cloV @param {XaaeAnyList} dsts @param {boolean} isTail @param {XaaeState} st */
function xaireExecCallClo(calleeFn, argVals, cloV, dsts, isTail, st) {
  const cfid = xaireStCfid(st);
  const kstk = xaireStKstk(st);
  const astk = xaireStAstk(st);
  if ((al_truthy(isTail) &&
    ((pairp(kstk) && (nth(0n, head(kstk)) === cfid)) ||
      (pairp(astk) && (tail(head(astk)) === cfid))))) {
    return [null, [sym("trap"), "user", "tailcall illegal inside active catch or arena region"]];
  } else {
    const [cfn, fmap1] = xaireEnsureFn(calleeFn, xaireStFmap(st));
    const fparams = al_at(cfn, 2n);
    const eblk = al_at(cfn, 8n);
    const [ok, env1] = xaireBindParamsLoop(
  fparams,
  argVals,
  xaireNewRegs(al_at(cfn, 9n), al_at(cfn, 10n)),
  xaireStChkf(st),
  xaireStDgen(st),
  xaireStMem(st),
  al_at(cfn, 1n)
);
    if ((ok === null)) {
      return [null, env1];
    } else {
      const [ok2, env2] = xaireBindParamsLoop(
  al_at(eblk, 2n),
  argVals,
  env1,
  xaireStChkf(st),
  xaireStDgen(st),
  xaireStMem(st),
  (al_at(cfn, 1n) + ":entry")
);
      if ((ok2 === null)) {
        return [null, env2];
      } else if (al_truthy(isTail)) {
        return [true, [
          cfn,
          eblk,
          0n,
          env2,
          al_vec_ref(st, 4n),
          kstk,
          astk,
          al_vec_ref(st, 7n),
          al_vec_ref(st, 8n),
          al_vec_ref(st, 9n),
          al_vec_ref(st, 10n),
          al_vec_ref(st, 11n),
          al_vec_ref(st, 12n),
          (al_vec_ref(st, 13n) - 1n),
          (al_vec_ref(st, 14n) + 1n),
          al_vec_ref(st, 15n),
          fmap1,
          al_vec_ref(st, 17n),
          al_vec_ref(st, 18n),
          cfid,
          al_vec_ref(st, 20n),
          cloV
        ]];
      } else {
        const nfid = al_vec_ref(st, 18n);
        const retFrame = [
          xaireStFn(st),
          xaireStBlk(st),
          al_wrap((xaireStPc(st) + 1n)),
          xaireStEnv(st),
          dsts,
          cfid,
          xaireStCurClo(st),
          xaireCallFillsResultsP(cfn, st),
          null
        ];
        return [true, [
          cfn,
          eblk,
          0n,
          env2,
          cons(retFrame, al_vec_ref(st, 4n)),
          kstk,
          astk,
          al_vec_ref(st, 7n),
          al_vec_ref(st, 8n),
          al_vec_ref(st, 9n),
          al_vec_ref(st, 10n),
          al_vec_ref(st, 11n),
          al_vec_ref(st, 12n),
          (al_vec_ref(st, 13n) - 1n),
          (al_vec_ref(st, 14n) + 1n),
          al_vec_ref(st, 15n),
          fmap1,
          al_vec_ref(st, 17n),
          (nfid + 1n),
          nfid,
          al_vec_ref(st, 20n),
          cloV
        ]];
      }
    }
  }
}

/** Direct non-closure wrapper around `xaire-exec-call-clo` for `call`, `call.u`, `tailcall`, and `tailcall.u`. */
/** @param {readonly unknown[]} calleeFn @param {XaaeAnyList} argVals @param {XaaeAnyList} dsts @param {boolean} isTail @param {XaaeState} st */
function xaireExecCall(calleeFn, argVals, dsts, isTail, st) {
  return xaireExecCallClo(calleeFn, argVals, null, dsts, isTail, st);
}

/** Left-folds variadic builtin arithmetic (`+`, `-`, `*`) through two-argument runtime routines. */
/** @param {string} rname @param {unknown} acc @param {XaaeAnyList} rest @param {XaaeState} st @caps !try */
function xaireFoldRtBinop(rname, acc, rest, st) {
  if ((rest === null)) {
    return [true, [acc]];
  } else {
    const [ok, r] = xaireCallRt(rname, [acc, head(rest)], st);
    if ((ok === null)) {
      return [null, r];
    } else {
      return xaireFoldRtBinop(rname, head(r), tail(rest), st);
    }
  }
}

/** Puts flat alternating key/value closure arguments into acc for the first-class `map` builtin (rt_b_map_new). */
/** @param {unknown} acc @param {XaaeAnyList} kvs @param {XaaeState} st @caps !try */
function xaireMapNewLoop(acc, kvs, st) {
  if ((kvs === null)) {
    return [true, [acc]];
  } else {
    const [ok, r] = xaireCallRt("rt_b_map_put", [acc, head(kvs), head(tail(kvs))], st);
    if ((ok === null)) {
      return [null, r];
    } else {
      return xaireMapNewLoop(head(r), tail(tail(kvs)), st);
    }
  }
}

/** Translate the spelling of a first-class builtin to a packed runtime label, if it is supported. */
/** @param {string} name @param {bigint} i @param {XaaeStrList} acc @returns {string} */
function xairePackedBuiltinLabel(name, i, acc) {
  if ((i >= al_len(name))) {
    return ("rt_b_" + bytesConcat(reverse(acc)));
  } else {
    const ch = al_at(name, i);
    return xairePackedBuiltinLabel(name, al_wrap((i + 1n)), cons(bytesByte(((ch === 45n) ? 95n : ch)), acc));
  }
}

/** Maps a first-class Alien builtin name to its direct `rt_b_*` / `rt_*` runtime routine target, or `nil`. */
// local
/** @param {string} bname @returns {(string | null)} */
function xaireBuiltinRtAlias(bname) {
  switch (bname) {
    case "vec":
    {
      return "rt_b_vec";
    }
    case "/":
    {
      return "rt_div2";
    }
    case "mod":
    {
      return "rt_mod2";
    }
    case "<":
    {
      return "rt_b_lt";
    }
    case "<=":
    {
      return "rt_b_le";
    }
    case ">":
    {
      return "rt_b_gt";
    }
    case ">=":
    {
      return "rt_b_ge";
    }
    case "=":
    {
      return "rt_b_num_eq";
    }
    case "equal":
    {
      return "rt_b_equal";
    }
    case "cons":
    {
      return "rt_b_cons";
    }
    case "numberp":
    case "integerp":
    {
      return "rt_b_numberp";
    }
    case "strbufp":
    {
      return "rt_b_strbufp";
    }
    case "strbuf-push-byte!":
    {
      return "rt_b_strbuf_push_byte";
    }
    case "strbuf-push-str!":
    {
      return "rt_b_strbuf_push_str";
    }
    case "strbuf-push-slice!":
    {
      return "rt_b_strbuf_push_slice";
    }
    case "strbuf-push-i64!":
    {
      return "rt_b_strbuf_push_i64";
    }
    case "strbuf-push-backref!":
    {
      return "rt_b_strbuf_push_backref";
    }
    case "strbuf-push-u16!":
    {
      return "rt_b_strbuf_push_u16";
    }
    case "strbuf-push-u32!":
    {
      return "rt_b_strbuf_push_u32";
    }
    case "strbuf-push-u56!":
    {
      return "rt_b_strbuf_push_u56";
    }
    case "strbuf-push-u64!":
    {
      return "rt_b_strbuf_push_u64";
    }
    case "strbuf-push-f64!":
    {
      return "rt_b_strbuf_push_f64";
    }
    case "strbuf-push-f32!":
    {
      return "rt_b_strbuf_push_f32";
    }
    case "f64-vec-make":
    {
      return "rt_b_f64_vec_make";
    }
    case "vec-make":
    {
      return "rt_b_vec_make";
    }
    case "bytes-ascii-upcase":
    {
      return "rt_b_bytes_ascii_upcase";
    }
    case "bytes-ascii-downcase":
    {
      return "rt_b_bytes_ascii_downcase";
    }
    case "f64->bits":
    {
      return "rt_b_f64_to_bits";
    }
    case "bits->f64":
    {
      return "rt_b_bits_to_f64";
    }
    case "i64-popcnt":
    {
      return "rt_b_i64_popcnt";
    }
    case "i64-ctz":
    {
      return "rt_b_i64_ctz";
    }
    case "i64-clz":
    {
      return "rt_b_i64_clz";
    }
    case "strbuf-clear!":
    {
      return "rt_b_strbuf_clear";
    }
    case "vec-len":
    {
      return "rt_b_vec_len";
    }
    case "length":
    {
      return "rt_b_length";
    }
    case "vec-ref":
    {
      return "rt_b_vec_ref";
    }
    case "vec-set":
    {
      return "rt_b_vec_set";
    }
    case "vec-append":
    {
      return "rt_b_vecx_append";
    }
    case "vec-push":
    {
      return "rt_b_vecx_push";
    }
    case "vec-sub":
    {
      return "rt_b_vecx_sub";
    }
    case "vec-take":
    {
      return "rt_b_vecx_take";
    }
    case "vec-drop":
    {
      return "rt_b_vecx_drop";
    }
    case "vec-tail":
    {
      return "rt_b_vecx_tail";
    }
    case "string-eq-at":
    case "bytes-span-eq":
    {
      return "rt_b_string_eq_at";
    }
    case "string-join":
    {
      return "rt_b_string_join";
    }
    case "string-length":
    {
      return "rt_b_string_length";
    }
    case "string-find":
    {
      return "rt_b_string_find";
    }
    case "string-ref":
    {
      return "rt_b_string_ref";
    }
    case "char-code":
    {
      return "rt_b_char_code";
    }
    case "sub":
    case "substring":
    {
      return "rt_b_substring";
    }
    case "string-downcase":
    {
      return "rt_b_string_downcase";
    }
    case "string-to-number":
    {
      return "rt_b_string_to_number";
    }
    case "string-to-symbol":
    {
      return "rt_b_string_to_symbol";
    }
    case "sym":
    {
      return "rt_b_sym";
    }
    case "int":
    {
      return "rt_b_int";
    }
    case "f64":
    {
      return "rt_b_f64";
    }
    case "f64->int":
    {
      return "rt_b_f64_to_int";
    }
    case "f64->str":
    {
      return "rt_b_f64_to_str";
    }
    case "nth":
    {
      return "rt_b_nth";
    }
    case "char-code-at":
    case "byte":
    {
      return "rt_b_char_code_at";
    }
    case "cat":
    case "string-append":
    {
      return "rt_b_string_append";
    }
    case "make-map":
    {
      return "rt_b_make_map";
    }
    case "map-len":
    {
      return "rt_b_map_len";
    }
    case "get":
    case "map-get":
    {
      return "rt_b_map_get";
    }
    case "has":
    case "map-has":
    {
      return "rt_b_map_has";
    }
    case "map-put":
    {
      return "rt_b_map_put";
    }
    case "put":
    {
      return "rt_b_put";
    }
    case "len":
    {
      return "rt_b_len";
    }
    case "at":
    {
      return "rt_b_at";
    }
    case "elt":
    {
      return "rt_b_elt";
    }
    case "append":
    {
      return "rt_b_append";
    }
    case "assoc":
    {
      return "rt_b_assoc";
    }
    case "member":
    {
      return "rt_b_member";
    }
    case "map-keys":
    {
      return "rt_b_map_keys";
    }
    case "del":
    case "map-del":
    {
      return "rt_b_map_del";
    }
    case "map-from-pairs":
    {
      return "rt_b_map_from_pairs";
    }
    case "map-merge":
    {
      return "rt_b_map_merge";
    }
    case "map-fold":
    {
      return "rt_b_map_fold";
    }
    case "str":
    {
      return "rt_b_str";
    }
    case "format-sexp":
    {
      return "rt_b_format_sexp";
    }
    case "format-program":
    {
      return "rt_b_format_program";
    }
    case "parse-lisp":
    {
      return "rt_b_parse_lisp";
    }
    case "number-to-string":
    {
      return "rt_b_number_to_string";
    }
    case "symbol-to-string":
    {
      return "rt_b_symbol_to_string";
    }
    case "sha256":
    {
      return "rt_b_sha256";
    }
    case "hmac-sha256":
    {
      return "rt_b_hmac_sha256";
    }
    case "f64+":
    {
      return "rt_b_f64_add";
    }
    case "f64-":
    {
      return "rt_b_f64_sub";
    }
    case "f64*":
    {
      return "rt_b_f64_mul";
    }
    case "f64/":
    {
      return "rt_b_f64_div";
    }
    case "f64<":
    {
      return "rt_b_f64_lt";
    }
    case "f64>":
    {
      return "rt_b_f64_gt";
    }
    case "f64=":
    {
      return "rt_b_f64_eq";
    }
    case "f64sqrt":
    {
      return "rt_b_f64_sqrt";
    }
    case "f64-floor":
    {
      return "rt_b_f64_floor";
    }
    case "f64-ceil":
    {
      return "rt_b_f64_ceil";
    }
    case "f64-trunc":
    {
      return "rt_b_f64_trunc";
    }
    case "f64-fma":
    {
      return "rt_b_f64_fma";
    }
    case "f32-fma":
    {
      return "rt_b_f32_fma";
    }
    case "f16-bits->f32":
    {
      return "rt_b_f16_bits_to_f32";
    }
    case "f32->f16-bits":
    {
      return "rt_b_f32_to_f16_bits";
    }
    case "u64->i64":
    {
      return "rt_b_u64_to_i64";
    }
    case "u64+":
    {
      return "rt_b_u64_add";
    }
    case "u64-":
    {
      return "rt_b_u64_sub";
    }
    case "u64*":
    {
      return "rt_b_u64_mul";
    }
    case "u64=":
    {
      return "rt_b_u64_eq";
    }
    case "u64<":
    {
      return "rt_b_u64_lt";
    }
    case "u64<=":
    {
      return "rt_b_u64_le";
    }
    case "u64>":
    {
      return "rt_b_u64_gt";
    }
    case "u64>=":
    {
      return "rt_b_u64_ge";
    }
    case "reverse":
    {
      return "rt_b_reverse";
    }
    default:
    {
      return null;
    }
  }
}

/** Dispatches `__xa_b_*` first-class builtin closures inside `call.clo`. */
/** @param {string} bname @param {XaaeAnyList} vals @param {XaaeState} st @caps !try */
function xaireCallBuiltinVals(bname, vals, st) {
  const dgen = xaireStDgen(st);
  const astk = xaireStAstk(st);
  const mem = xaireStMem(st);
  const rtAlias = xaireBuiltinRtAlias(bname);
  if ((!(rtAlias === null))) {
    return xaireCallRt(rtAlias, vals, st);
  } else {
    switch (bname) {
      case "map":
      {
        if (((xaireListLen(vals) & 1n) === 1n)) {
          return xaireTrap("user", "map expects even number of key/value arguments\n");
        } else {
          return xaireOkStar((r0(xaireCallRt("rt_b_make_map", null, st)))(), xaireMapNewLoop(head(r0), vals, st));
        }
      }
      case "error":
      {
        if ((vals === null)) {
          return xaireTrap("user", "error");
        } else {
          return xaireOkStar(
            (parts(xaireFmtTrapVals(vals, dgen, mem, null)))(),
            xaireTrap("user", xaireJoinSp(parts))
          );
        }
      }
      case "+":
      {
        if ((vals === null)) {
          return [true, [0n]];
        } else if ((tail(vals) === null)) {
          return xaireCallRt("rt_add2", [head(vals), 0n], st);
        } else {
          return xaireFoldRtBinop("rt_add2", head(vals), tail(vals), st);
        }
      }
      case "-":
      {
        if ((vals === null)) {
          return xaireTrap("arity", "- expects at least 1 arg");
        } else if ((tail(vals) === null)) {
          return xaireCallRt("rt_sub2", [0n, head(vals)], st);
        } else {
          return xaireFoldRtBinop("rt_sub2", head(vals), tail(vals), st);
        }
      }
      case "*":
      {
        if ((vals === null)) {
          return [true, [1n]];
        } else if ((tail(vals) === null)) {
          return xaireCallRt("rt_mul2", [head(vals), 1n], st);
        } else {
          return xaireFoldRtBinop("rt_mul2", head(vals), tail(vals), st);
        }
      }
      case "eq":
      {
        return xaireReqArity(
          2n,
          "eq",
          vals,
          xaireOkStar(
            (da(xaireDerefMem(nth(0n, vals), dgen, mem)))(db(xaireDerefMem(nth(1n, vals), dgen, mem))),
            [true, [
              ((al_truthy(xaireTagHeadP(da, sym("xaire-href"))) &&
                al_truthy(xaireTagHeadP(db, sym("xaire-href")))) ? (((nth(1n, da) === nth(1n, db)) && (nth(2n, da) === nth(2n, db))) ? true : null) : (al_eq(da, db) ? true : null))
            ]]
          )
        );
      }
      case "car":
      case "cdr":
      case "caar":
      case "cadr":
      case "cdar":
      case "cddr":
      {
        return xaireRtAccessor(("rt_b_" + bname), vals, dgen, mem);
      }
      case "list":
      {
        return [true, [xaireWrapArena(vals, astk)]];
      }
      case "not":
      case "null":
      {
        return xaireReqArity(
          1n,
          bname,
          vals,
          xaireOkStar(
            (dv(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            [true, [((dv === null) ? true : null)]]
          )
        );
      }
      case "pairp":
      case "stringp":
      case "symbolp":
      case "vecp":
      case "mapp":
      case "f64p":
      case "slicep":
      case "functionp":
      case "pidp":
      case "futurep":
      case "fixnump":
      {
        return xaireReqArity(
          1n,
          bname,
          vals,
          (() => {
            const k = (() => {
              switch (bname) {
                case "functionp":
                {
                  return "closure";
                }
                case "stringp":
                {
                  return "string";
                }
                case "mapp":
                {
                  return "map";
                }
                case "fixnump":
                {
                  return "fix";
                }
                default:
                {
                  return al_sub(bname, 0n, al_wrap((al_len(bname) - 1n)));
                }
              }
            })();
            return xaireOkStar(
              (res(xaireValIsKindP(nth(0n, vals), k, dgen, mem)))(),
              [true, [(al_truthy(res) ? true : null)]]
            );
          })()
        );
      }
      case "fx+":
      case "fx-":
      case "fx*":
      case "fx/":
      case "fxmod":
      case "fx<":
      case "fx>":
      case "fx<=":
      case "fx>=":
      case "fx=":
      case "fxand":
      case "fxor":
      case "fxxor":
      case "fxshl":
      case "fxshr":
      case "fxmulhi":
      {
        return xaireRtFx(bname, vals, dgen);
      }
      default:
      {
        const rname = xairePackedBuiltinLabel(bname, 0n, null);
        const pspec = xairePackedRtSpec(rname);
        if ((!(pspec === null))) {
          return xaireCallPackedRt(rname, pspec, vals, st);
        } else {
          const bspec = xaireByteOp(bname);
          if ((bspec === null)) {
            return [sym("unknown"), null];
          } else {
            return xaireCallByteOp(bspec, vals, st);
          }
        }
      }
    }
  }
}

/**
 * AIR SSA identifiers are strings. Symbol keys keep the result-count
 * tables separate from every identifier the parser can introduce.
 */
/** @param {XaaeEnvMap} env @param {string} kind @param {string} name @param {unknown} count @returns {XaaeEnvMap} */
function xaireSaveResultCount(env, kind, name, count) {
  if (vecp(env)) {
    const rc0 = al_at(env, 0n);
    const rc = ((rc0 === null) ? new Map() : rc0);
    const counts = al_map_get_or(rc, kind, new Map());
    return vecSet(env, 0n, mapPut(rc, kind, mapPut(counts, name, count)));
  } else {
    const counts = al_map_get_or(env, kind, new Map());
    return mapPut(env, kind, mapPut(counts, name, count));
  }
}

/** Looks up a recorded dynamic multi-value result count from slot 0 (`vec` env) or symbol key `kind` (`map` env). */
/** @param {XaaeEnvMap} env @param {string} kind @param {string} name */
function xaireReadResultCount(env, kind, name) {
  const counts = (
    vecp(env)
      ? (() => {
        const rc = al_at(env, 0n);
        if ((rc === null)) {
          return null;
        } else {
          return (rc.get(kind) ?? null);
        }
      })()
      : (env.get(kind) ?? null)
  );
  if ((counts === null)) {
    return null;
  } else {
    return (counts.get(name) ?? null);
  }
}

/** Records the actual returned MV count for multi-destination calls so downstream `catch-result-count` attrs preserve arity. */
/** @param {XaaeAnyList} dsts @param {XaaeAnyList} rvals @param {XaaeEnvMap} env @returns {XaaeEnvMap} */
function xaireSaveCallResultCount(dsts, rvals, env) {
  if (((dsts === null) || (tail(dsts) === null))) {
    return env;
  } else {
    return xaireSaveResultCount(env, sym("xaire-call-results"), nth(0n, head(dsts)), xaireListLen(rvals));
  }
}

/** Returns engine state with its Thread Context slot map replaced, preserving all other fields. */
// local
/** @param {XaaeState} st @param {XaaeMemMap} ntc @returns {XaaeState} */
function xaireStWithTc(st, ntc) {
  return [
    al_vec_ref(st, 0n),
    al_vec_ref(st, 1n),
    al_vec_ref(st, 2n),
    al_vec_ref(st, 3n),
    al_vec_ref(st, 4n),
    al_vec_ref(st, 5n),
    al_vec_ref(st, 6n),
    al_vec_ref(st, 7n),
    al_vec_ref(st, 8n),
    al_vec_ref(st, 9n),
    al_vec_ref(st, 10n),
    al_vec_ref(st, 11n),
    ntc,
    al_vec_ref(st, 13n),
    al_vec_ref(st, 14n),
    al_vec_ref(st, 15n),
    al_vec_ref(st, 16n),
    al_vec_ref(st, 17n),
    al_vec_ref(st, 18n),
    al_vec_ref(st, 19n),
    al_vec_ref(st, 20n),
    al_vec_ref(st, 21n)
  ];
}

/** Scans a block's instruction vector for `l.clo.self` so `call.clo` distinguishes capture-loading lambdas from legacy arg-prepended ones. */
/** @param {XaaeAnyVec} insts @param {bigint} i @param {bigint} n @returns {boolean} */
function xaireInstsHasCloSelfP(insts, i, n) {
  if ((i >= n)) {
    return null;
  } else if (al_equal(nth(2n, al_vec_ref(insts, i)), "l.clo.self")) {
    return true;
  } else {
    return xaireInstsHasCloSelfP(insts, al_wrap((i + 1n)), n);
  }
}

/** Checks whether a parsed AIR function's entry block accesses its closure via `l.clo.self`. */
/** @param {readonly unknown[]} fn @returns {boolean} */
function xaireFnUsesCloSelfP(fn) {
  const eblk = al_at(fn, 8n);
  if ((eblk === null)) {
    return null;
  } else {
    const insts = al_at(eblk, 3n);
    return xaireInstsHasCloSelfP(insts, 0n, al_len(insts));
  }
}

/** Extracts the string error payload from a `(trap kind msg)` tuple for `xa-try`'s `#(err msg)` result. */
/** @param {XaaeAnyList} trapRes @returns {string} */
function xaireTrapErrMsg(trapRes) {
  const m = nth(2n, trapRes);
  if (stringp(m)) {
    return m;
  } else {
    return xaireFormatVal(m);
  }
}

/** Walks the call stack to locate the nearest enclosing `'try-frame` and its outer remainder. */
/** @param {XaaeAnyList} cstk */
function xaireFindTryFrame(cstk) {
  if ((cstk === null)) {
    return [null, null];
  } else if (al_eq(head(head(cstk)), sym("try-frame"))) {
    return [head(cstk), tail(cstk)];
  } else {
    return xaireFindTryFrame(tail(cstk));
  }
}

/** Restores saved caller state from a `'try-frame` while preserving live heap, TC, fuel, and cycle updates. */
/** @param {XaaeAnyList} tf @param {XaaeAnyList} outerCstk @param {XaaeArenaStack} nastk @param {XaaeGenSet} ndgen @param {XaaeState} st @returns {XaaeState} */
function xaireRestoreTrySt(tf, outerCstk, nastk, ndgen, st) {
  return [
    nth(1n, tf),
    nth(2n, tf),
    nth(3n, tf),
    nth(4n, tf),
    outerCstk,
    nth(10n, tf),
    nastk,
    xaireStNgen(st),
    ndgen,
    xaireStAgen(st),
    xaireStMem(st),
    xaireStHp(st),
    xaireStTc(st),
    xaireStFuel(st),
    xaireStCyc(st),
    xaireStData(st),
    xaireStFmap(st),
    xaireStChkf(st),
    xaireStNfid(st),
    nth(5n, tf),
    xaireStAsize(st),
    nth(6n, tf)
  ];
}

/** Unwinds arenas to a specific `'try-frame`'s saved depth and delivers `#(err msg)` to its continuation. */
/** @param {XaaeAnyList} trapRes @param {XaaeAnyList} tf @param {XaaeAnyList} outerCstk @param {XaaeState} st @caps (!io !try) */
function xaireUnwindTrapFrame(trapRes, tf, outerCstk, st) {
  const ua = xaireUnwindArenasTo(xaireStAstk(st), nth(11n, tf), xaireStDgen(st));
  const nastk = head(ua);
  const ndgen = tail(ua);
  const stOut = xaireRestoreTrySt(tf, outerCstk, nastk, ndgen, st);
  const errVec = xaireWrapArena([sym("err"), xaireTrapErrMsg(trapRes)], nastk);
  return xaireReturnRvals([errVec], nth(7n, tf), nth(9n, tf), stOut);
}

/** Catches non-fuel `'trap` outcomes into the nearest enclosing `'try-frame`; passes through `'done`, `'fact-fail`, `"fuel"`, and uncaught traps. */
/** @param {XaaeAnyList} res @param {XaaeState} st @caps (!io !try) */
function xaireUnwindTrap(res, st) {
  if ((pairp(res) && al_eq(head(res), sym("trap")) && (!(al_equal(nth(1n, res), "fuel"))))) {
    const [tf, outerCstk] = xaireFindTryFrame(xaireStCstk(st));
    if ((tf === null)) {
      return [null, res];
    } else {
      return xaireUnwindTrapFrame(res, tf, outerCstk, st);
    }
  } else {
    return [null, res];
  }
}

/**
 * Delivers runtime/builtin return values to the current call's destinations, or directly
 * to the caller frame (popping stale catches and unwinding `'try-frame` boundaries) on tail calls.
 */
/** @param {XaaeAnyList} rvals @param {XaaeAnyList} dsts @param {boolean} isTail @param {XaaeState} st @caps (!io !try) */
function xaireReturnRvals(rvals, dsts, isTail, st) {
  const fn = xaireStFn(st);
  const blk = xaireStBlk(st);
  const pc = xaireStPc(st);
  const env = xaireStEnv(st);
  const dgen = xaireStDgen(st);
  const mem = xaireStMem(st);
  const chkf = xaireStChkf(st);
  if ((!al_truthy(isTail))) {
    const ins = al_vec_ref(al_at(blk, 3n), pc);
    const facts = nth(4n, ins);
    const [ok2, nenv] = xaireBindDstsLoop(
  dsts,
  xaireFitMvVals(rvals, xaireListLen(dsts), null),
  xaireSaveCallResultCount(dsts, rvals, env),
  facts,
  chkf,
  dgen,
  mem,
  al_at(fn, 1n)
);
    if ((ok2 === null)) {
      return xaireUnwindTrap(nenv, st);
    } else {
      return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
    }
  } else {
    const cstk = xaireStCstk(st);
    if ((cstk === null)) {
      return [null, cons(sym("done"), xaireReifyMemList(rvals, mem, dgen, null))];
    } else {
      const fr = head(cstk);
      const rgs = nth(8n, fr);
      const [okrg, rvals1] = xaireApplyFrameRgs(rgs, rvals, dgen, mem);
      if (al_eq(head(fr), sym("try-frame"))) {
        if ((okrg === null)) {
          return xaireUnwindTrapFrame(rvals1, fr, tail(cstk), st);
        } else {
          const ua = xaireUnwindArenasTo(xaireStAstk(st), nth(11n, fr), dgen);
          const nastk = head(ua);
          const ndgen = tail(ua);
          const stOut = xaireRestoreTrySt(fr, tail(cstk), nastk, ndgen, st);
          const v0 = (pairp(rvals1) ? head(rvals1) : null);
          const okVec = xaireWrapArena([sym("ok"), v0], nastk);
          return xaireReturnRvals([okVec], nth(7n, fr), nth(9n, fr), stOut);
        }
      } else if (al_eq(head(fr), sym("fold-frame"))) {
        if ((okrg === null)) {
          return xaireUnwindTrap(rvals1, st);
        } else {
          const ua = xaireUnwindArenasTo(xaireStAstk(st), nth(11n, fr), dgen);
          const stOut = xaireRestoreTrySt(fr, tail(cstk), head(ua), tail(ua), st);
          const accV = (pairp(rvals1) ? head(rvals1) : null);
          const remEs = nth(13n, fr);
          if ((remEs === null)) {
            return xaireReturnRvals([accV], nth(7n, fr), nth(9n, fr), stOut);
          } else {
            return xaireStepMapFold(nth(12n, fr), accV, remEs, nth(7n, fr), nth(9n, fr), stOut);
          }
        }
      } else if ((okrg === null)) {
        return xaireUnwindTrap(rvals1, st);
      } else if (al_eq(head(fr), sym("root-rg"))) {
        return [null, cons(sym("done"), xaireReifyMemList(rvals1, mem, dgen, null))];
      } else {
        const rfn = nth(0n, fr);
        const rblk = nth(1n, fr);
        const rpc = nth(2n, fr);
        const renv = nth(3n, fr);
        const rdsts = nth(4n, fr);
        const rfid = nth(5n, fr);
        const rclo = nth(6n, fr);
        const nkstk = xaireDropCatchesForFrame(xaireStKstk(st), rfid);
        const rins = al_vec_ref(al_at(rblk, 3n), al_wrap((rpc - 1n)));
        const rfacts = nth(4n, rins);
        const [ok2, nenv] = (
  (rdsts === null)
    ? [true, renv]
    : xaireBindDstsLoop(
      rdsts,
      (al_truthy(nth(7n, fr)) ? xaireFitMvVals(rvals1, xaireListLen(rdsts), null) : rvals1),
      xaireSaveCallResultCount(rdsts, rvals1, renv),
      rfacts,
      chkf,
      dgen,
      mem,
      al_at(rfn, 1n)
    )
);
        if ((ok2 === null)) {
          return xaireUnwindTrap(nenv, st);
        } else {
          return [true, [
            rfn,
            rblk,
            rpc,
            nenv,
            tail(cstk),
            nkstk,
            xaireStAstk(st),
            xaireStNgen(st),
            dgen,
            xaireStAgen(st),
            mem,
            xaireStHp(st),
            xaireStTc(st),
            (xaireStFuel(st) - 1n),
            (xaireStCyc(st) + 1n),
            xaireStData(st),
            xaireStFmap(st),
            chkf,
            al_vec_ref(st, 18n),
            rfid,
            xaireStAsize(st),
            rclo
          ]];
        }
      }
    }
  }
}

/**
 * Updates a raw-f64-struct (hk=120) or raw-i64-struct (hk=152) heap href per rt_vec_set_raw: preserves raw storage
 * in a fresh virtual-heap copy for representable field writes (idx > 0), or materializes a boxed vector otherwise.
 */
/** @param {unknown} addr @param {bigint} hk @param {unknown} idxV @param {unknown} repV @param {string} opname @param {XaaeState} st */
function xaireRawStructSet(addr, hk, idxV, repV, opname, st) {
  const mem = xaireStMem(st);
  const dgen = xaireStDgen(st);
  const astk = xaireStAstk(st);
  const totb = xaireHrefTotb(addr, mem);
  const nfields = al_div((totb - 8n), 8n);
  if ((totb < 16n)) {
    return [null, [sym("trap"), "type", (opname + " expects vec or struct")], st];
  } else {
    const [oki, idx] = xaireResolveIdx(idxV, nfields, opname);
    if ((oki === null)) {
      return [null, idx, st];
    } else {
      const [okv, drep] = xaireDerefMem(repV, dgen, mem);
      if ((okv === null)) {
        return [null, drep, st];
      } else {
        const isF64 = al_bool((hk === 120n));
        const rawOk = (
          (idx > 0n)
            ? (
              al_truthy(isF64)
                ? f64p(drep)
                : (
                  numberp(drep) &&
                  (
                    al_bool((!f64p(drep))) &&
                    (al_bool((drep >= xaireI64Min())) && al_bool((drep <= xaireI64Max())))
                  )
                )
            )
            : null
        );
        if (al_truthy(rawOk)) {
          const base = xaireStHp(st);
          const nhp = (base + totb);
          const m1 = xaireMemcpyWordsLoop(mem, base, addr, 0n, totb);
          const m2 = xaireMemStore(
            m1,
            (base + 8n + (idx * 8n)),
            (al_truthy(isF64) ? "f64" : "i64"),
            (al_truthy(isF64) ? xaireMkF64(drep) : xaireMkI64(drep))
          );
          const agen0 = xaireStAgen(st);
          const agen1 = ((astk === null) ? agen0 : xaireRecordAllocGen(agen0, base, 0n, totb, head(head(astk))));
          const asize1 = mapPut(xaireStAsize(st), base, totb);
          const st1 = xaireStWithMem(st, xaireStPc(st), xaireStEnv(st), agen1, m2, nhp, xaireStTc(st), 0n, asize1);
          return [true, xaireMkHref(base, 5n), st1];
        } else {
          const tagV = xaireMemLoad(mem, (addr + 8n), "val");
          const fs = cons(tagV, xaireHrefRawStructFields(mem, addr, 16n, totb, isF64, null));
          const nv = xaireListToVec(xaireListSet(fs, idx, repV));
          return [true, xaireWrapArena(nv, astk), st];
        }
      }
    }
  }
}

/**
 * Executes rt_b_vec_set / rt_fbip_vec_set / rt_b_put with virtual-heap state updates for raw-struct hrefs,
 * delegating all other receivers to xaire-call-rt.
 */
/** @param {string} rname @param {XaaeAnyList} vals @param {XaaeAnyList} dsts @param {boolean} isTail @param {XaaeState} st @caps (!io !try) */
function xaireExecVecSetOrPut(rname, vals, dsts, isTail, st) {
  if ((xaireListLen(vals) === 3n)) {
    const [okd, dv] = xaireDerefLiveHref(nth(0n, vals), xaireStDgen(st), xaireStAgen(st));
    if ((okd === null)) {
      return [null, dv];
    } else if ((al_truthy(xaireTagHeadP(dv, sym("xaire-href"))) &&
      (nth(2n, dv) === 5n) &&
      (!(xaireStMem(st) === null)))) {
      const addr = nth(1n, dv);
      const hk = xaireHrefHdrKind(addr, xaireStMem(st));
      if ((al_equal(hk, 120n) || al_equal(hk, 152n))) {
        const [oks, res, st1] = xaireRawStructSet(addr, hk, nth(1n, vals), nth(2n, vals), rname, st);
        if ((oks === null)) {
          return [null, res];
        } else {
          return xaireReturnRvals([res], dsts, isTail, st1);
        }
      } else {
        const [okr, rvals] = xaireCallRt(rname, vals, st);
        if ((okr === null)) {
          return [null, rvals];
        } else {
          return xaireReturnRvals(rvals, dsts, isTail, st);
        }
      }
    } else {
      const [okr, rvals] = xaireCallRt(rname, vals, st);
      if ((okr === null)) {
        return [null, rvals];
      } else {
        return xaireReturnRvals(rvals, dsts, isTail, st);
      }
    }
  } else {
    const [okr, rvals] = xaireCallRt(rname, vals, st);
    if ((okr === null)) {
      return [null, rvals];
    } else {
      return xaireReturnRvals(rvals, dsts, isTail, st);
    }
  }
}

/** Executes `rt_b_write_stdout` / `__xa_b_write-stdout`, emitting raw bytes to stdout (or capturing into TC slot -3 in self-tests) and returning `t`. */
/** @param {XaaeAnyList} vals @param {XaaeAnyList} dsts @param {boolean} isTail @param {XaaeState} st @caps (!io !try) */
function xaireExecWriteStdout(vals, dsts, isTail, st) {
  if ((!(xaireListLen(vals) === 1n))) {
    return [null, [sym("trap"), "arity", "rt_b_write_stdout expects 1 arg"]];
  } else {
    const [okd, dv] = xaireDeref(nth(0n, vals), xaireStDgen(st));
    if ((okd === null)) {
      return [null, dv];
    } else if ((!stringp(dv))) {
      return [null, [sym("trap"), "type", "rt_b_write_stdout expects string"]];
    } else {
      const tc = xaireStTc(st);
      const cap = (tc.get(-3n) ?? null);
      const st1 = (
        (pairp(cap) && al_eq(head(cap), sym("capture")))
          ? xaireStWithTc(st, mapPut(tc, -3n, cons(sym("capture"), cons(dv, tail(cap)))))
          : (() => {
            writeStdout(dv);
            return st;
          })()
      );
      const [okr, res] = xaireReturnRvals([true], dsts, isTail, st1);
      if ((!(okr === null))) {
        return [true, res];
      } else {
        return [null, [sym("xaire-halt"), res, xaireStTc(st1)]];
      }
    }
  }
}

/** Executes `rt_b_xa_try` / `__xa_b_xa-try`: validates closure before installing a `'try-frame` catch barrier and invokes the 0-arg thunk. */
/** @param {XaaeAnyList} vals @param {XaaeAnyList} dsts @param {boolean} isTail @param {XaaeState} st @caps (!io !try) */
function xaireExecXaTry(vals, dsts, isTail, st) {
  if ((!(xaireListLen(vals) === 1n))) {
    return [null, [sym("trap"), "arity", "rt_b_xa_try expects 1 arg"]];
  } else {
    const cloV = nth(0n, vals);
    const [ok, dc] = xaireDeref(cloV, xaireStDgen(st));
    if ((ok === null)) {
      return [null, dc];
    } else if ((!(al_truthy(xaireTagHeadP(dc, sym("xaire-clo")))))) {
      return [null, [sym("trap"), "type", "xa-try expects a 0-arg function"]];
    } else {
      const nfid = xaireStNfid(st);
      const tryFid = nfid;
      const astk = xaireStAstk(st);
      const tf = [
        sym("try-frame"),
        xaireStFn(st),
        xaireStBlk(st),
        xaireStPc(st),
        xaireStEnv(st),
        xaireStCfid(st),
        xaireStCurClo(st),
        dsts,
        null,
        isTail,
        xaireStKstk(st),
        xaireListLen(astk)
      ];
      const stTry = [
        xaireStFn(st),
        xaireStBlk(st),
        xaireStPc(st),
        xaireStEnv(st),
        cons(tf, xaireStCstk(st)),
        null,
        astk,
        xaireStNgen(st),
        xaireStDgen(st),
        xaireStAgen(st),
        xaireStMem(st),
        xaireStHp(st),
        xaireStTc(st),
        xaireStFuel(st),
        xaireStCyc(st),
        xaireStData(st),
        xaireStFmap(st),
        xaireStChkf(st),
        (nfid + 1n),
        tryFid,
        xaireStAsize(st),
        xaireStCurClo(st)
      ];
      const [okc, res] = xaireExecCloCall(cloV, null, null, true, stTry);
      if ((!(okc === null))) {
        return [true, res];
      } else {
        return xaireUnwindTrap(res, stTry);
      }
    }
  }
}

/** Unboxes `(orig-key . val)` entry pairs from a host map for `rt_b_map_fold`. */
// local
/** @param {XaaePairList<unknown, unknown>} es @param {XaaePairList<unknown, unknown>} acc @returns {XaaePairList<unknown, unknown>} */
function xaireMapFoldOrigPairs(es, acc) {
  if ((es === null)) {
    return reverse(acc);
  } else {
    const e = head(es);
    return xaireMapFoldOrigPairs(tail(es), cons(cons(xaireMkvKey(head(e), tail(e)), xaireMkvVal(tail(e))), acc));
  }
}

/** Pushes a `'fold-frame` continuation for remaining entries and invokes `(fn acc k v)` on the head entry. */
// local
/** @param {unknown} cloV @param {unknown} accV @param {XaaePairList<unknown, unknown>} entries @param {XaaeAnyList} dsts @param {boolean} isTail @param {XaaeState} st @caps (!io !try) */
function xaireStepMapFold(cloV, accV, entries, dsts, isTail, st) {
  const e = head(entries);
  const nfid = xaireStNfid(st);
  const astk = xaireStAstk(st);
  const ff = [
    sym("fold-frame"),
    xaireStFn(st),
    xaireStBlk(st),
    xaireStPc(st),
    xaireStEnv(st),
    xaireStCfid(st),
    xaireStCurClo(st),
    dsts,
    null,
    isTail,
    xaireStKstk(st),
    xaireListLen(astk),
    cloV,
    tail(entries)
  ];
  const stFold = [
    xaireStFn(st),
    xaireStBlk(st),
    xaireStPc(st),
    xaireStEnv(st),
    cons(ff, xaireStCstk(st)),
    xaireStKstk(st),
    astk,
    xaireStNgen(st),
    xaireStDgen(st),
    xaireStAgen(st),
    xaireStMem(st),
    xaireStHp(st),
    xaireStTc(st),
    xaireStFuel(st),
    xaireStCyc(st),
    xaireStData(st),
    xaireStFmap(st),
    xaireStChkf(st),
    (nfid + 1n),
    nfid,
    xaireStAsize(st),
    xaireStCurClo(st)
  ];
  return xaireExecCloCall(cloV, [accV, head(e), tail(e)], null, true, stFold);
}

/** Executes `rt_b_map_fold` / `__xa_b_map-fold`: validates closure and map before folding entries via `'fold-frame`. */
/** @param {XaaeAnyList} vals @param {XaaeAnyList} dsts @param {boolean} isTail @param {XaaeState} st @caps (!io !try) */
function xaireExecMapFold(vals, dsts, isTail, st) {
  if ((!(xaireListLen(vals) === 3n))) {
    return [null, [sym("trap"), "arity", "rt_b_map_fold expects 3 args"]];
  } else {
    const cloV = nth(0n, vals);
    const initV = nth(1n, vals);
    const mapV = nth(2n, vals);
    const [okc, dc] = xaireDeref(cloV, xaireStDgen(st));
    if ((okc === null)) {
      return [null, dc];
    } else if ((!(al_truthy(xaireTagHeadP(dc, sym("xaire-clo")))))) {
      return [null, [sym("trap"), "type", "Expected function"]];
    } else {
      const [okm, dm] = xaireDerefMem(mapV, xaireStDgen(st), xaireStMem(st));
      if ((okm === null)) {
        return [null, dm];
      } else if ((!mapp(dm))) {
        return [null, [sym("trap"), "type", "Expected map\n"]];
      } else {
        const entries = xaireMapFoldOrigPairs(xaireMapEntries(dm), null);
        if ((entries === null)) {
          return xaireReturnRvals([initV], dsts, isTail, st);
        } else {
          return xaireStepMapFold(cloV, initV, entries, dsts, isTail, st);
        }
      }
    }
  }
}

/** Evaluates `rt_b_force` by invoking the future's wrapped closure thunk in either tail or non-tail position. */
/** @param {XaaeAnyList} vals @param {XaaeAnyList} dsts @param {boolean} isTail @param {XaaeState} st @caps (!io !try) */
function xaireExecForce(vals, dsts, isTail, st) {
  if ((!(xaireListLen(vals) === 1n))) {
    return [null, [sym("trap"), "arity", "rt_b_force expects 1 arg"]];
  } else {
    const [okd, dv] = xaireDeref(nth(0n, vals), xaireStDgen(st));
    if ((okd === null)) {
      return [null, dv];
    } else if ((!(al_truthy(xaireTagHeadP(dv, sym("xaire-fut")))))) {
      return [null, [sym("trap"), "type", ("rt_b_force: expected future, got " + xaireFormatVal(nth(0n, vals)))]];
    } else {
      const cstk0 = xaireStCstk(st);
      const fid0 = (al_truthy(isTail) ? xaireStCfid(st) : xaireStNfid(st));
      const [okc, nst] = xaireExecCloCall(nth(1n, dv), null, dsts, isTail, st);
      if ((okc === null)) {
        return [okc, nst];
      } else if (al_truthy(isTail)) {
        return [true, xairePushTaskRec(nst, (pairp(cstk0) ? head(cstk0) : null), fid0)];
      } else if ((pairp(xaireStCstk(nst)) &&
        (!(al_eq(xaireStCstk(nst), cstk0))) &&
        al_eq(tail(xaireStCstk(nst)), cstk0))) {
        return [true, xairePushTaskRec(nst, head(xaireStCstk(nst)), fid0)];
      } else {
        return [true, nst];
      }
    }
  }
}

/**
 * True when frame record fr is still on the call stack (compared by identity), i.e. the task returning through it
 * has not returned or unwound yet; a nil record (a tail-forced task of the entry frame) stays live.
 */
/** @param {XaaeAnyList} cstk @returns {boolean} */
function xaireFrameLiveP(fr, cstk) {
  if ((fr === null)) {
    return true;
  } else if ((cstk === null)) {
    return null;
  } else if (al_eq(head(cstk), fr)) {
    return true;
  } else {
    return xaireFrameLiveP(fr, tail(cstk));
  }
}

/** Drops task records (innermost first) whose task already returned or unwound. */
/** @param {XaaeAnyList} recs @param {XaaeAnyList} cstk @returns {XaaeAnyList} */
function xaireLiveTaskRecs(recs, cstk) {
  if ((recs === null)) {
    return null;
  } else if (al_truthy(xaireFrameLiveP(head(head(recs)), cstk))) {
    return recs;
  } else {
    return xaireLiveTaskRecs(tail(recs), cstk);
  }
}

/**
 * Records a forced future body as a task in TC slot -4: (return-frame . first-frame-id), so arenas it opens get the
 * compiled runtime's fresh per-task with-arena budget (xaire-task-arena-depth).
 */
/** @param {XaaeState} st @param {bigint} fid @returns {XaaeState} */
function xairePushTaskRec(st, fr, fid) {
  const tc = xaireStTc(st);
  const live = xaireLiveTaskRecs(al_map_get_or(tc, -4n, null), xaireStCstk(st));
  return xaireStWithTc(st, mapPut(tc, -4n, cons(cons(fr, fid), live)));
}

/** Counts arena entries opened by frames with id >= fid (the frames of the innermost live task). */
/** @param {XaaeArenaStack} astk @param {bigint} fid @param {bigint} acc @returns {bigint} */
function xaireCountArenasFrom(astk, fid, acc) {
  if ((astk === null)) {
    return acc;
  } else if ((tail(head(astk)) >= fid)) {
    return xaireCountArenasFrom(tail(astk), fid, al_wrap((acc + 1n)));
  } else {
    return xaireCountArenasFrom(tail(astk), fid, acc);
  }
}

/**
 * Depth that counts toward the 64-level with-arena limit: all open arenas, or inside a forced future body only the
 * ones opened since that task began (the compiled runtime gives every task a fresh budget).
 */
/** @param {XaaeArenaStack} astk @param {XaaeAnyList} cstk @param {XaaeMemMap} tc @returns {bigint} */
function xaireTaskArenaDepth(astk, cstk, tc) {
  const n = xaireListLen(astk);
  if ((n < 64n)) {
    return n;
  } else {
    const recs = xaireLiveTaskRecs(al_map_get_or(tc, -4n, null), cstk);
    if ((recs === null)) {
      return n;
    } else {
      return xaireCountArenasFrom(astk, tail(head(recs)), 0n);
    }
  }
}

/**
 * Dispatches closure calls to AIR module functions (matching explicit, captured, or self-passing
 * arity) or to `__xa_b_*` builtin routines.
 */
/** @param {unknown} cloV @param {XaaeAnyList} callArgs @param {XaaeAnyList} dsts @param {boolean} isTail @param {XaaeState} st @caps (!io !try) */
function xaireExecCloCall(cloV, callArgs, dsts, isTail, st) {
  const [ok, dc] = xaireDeref(cloV, xaireStDgen(st));
  if ((ok === null)) {
    return [null, dc];
  } else if ((!(al_truthy(xaireTagHeadP(dc, sym("xaire-clo")))))) {
    return [null, [sym("trap"), "type", ("call.clo: expected closure, got " + xaireFormatVal(cloV))]];
  } else {
    const cname = nth(1n, dc);
    const caps = nth(2n, dc);
    const isBclo = (pairp(tail(tail(tail(dc)))) && al_eq(nth(3n, dc), sym("builtin")));
    const callee = (al_truthy(isBclo) ? null : (xaireStFmap(st).get(cname) ?? null));
    if ((!(callee === null))) {
      const [callee1, fmap1] = xaireEnsureFn(callee, xaireStFmap(st));
      const st1 = (al_eq(fmap1, xaireStFmap(st)) ? st : mapPut(st, 16n, fmap1));
      const nparams = xaireListLen(al_at(callee1, 2n));
      const ncaps = xaireListLen(caps);
      const nargs = xaireListLen(callArgs);
      if ((nparams === nargs)) {
        return xaireExecCallClo(callee1, callArgs, cloV, dsts, isTail, st1);
      } else if (((ncaps > 0n) && (!al_truthy(xaireFnUsesCloSelfP(callee1))) && (nparams === (ncaps + nargs)))) {
        return xaireExecCallClo(callee1, xaireAppend(caps, callArgs), cloV, dsts, isTail, st1);
      } else if (((ncaps > 0n) && (!al_truthy(xaireFnUsesCloSelfP(callee1))) && (nparams === (1n + nargs)))) {
        return xaireExecCallClo(callee1, cons(dc, callArgs), cloV, dsts, isTail, st1);
      } else {
        return [null, [sym("trap"), "arity", ("call.clo arity mismatch to " + cname)]];
      }
    } else {
      const bargs = xaireAppend(caps, callArgs);
      if (al_equal(cname, "write-stdout")) {
        return xaireExecWriteStdout(bargs, dsts, isTail, st);
      } else if (al_equal(cname, "xa-try")) {
        return xaireExecXaTry(bargs, dsts, isTail, st);
      } else if (al_equal(cname, "map-fold")) {
        return xaireExecMapFold(bargs, dsts, isTail, st);
      } else if (al_equal(cname, "force")) {
        return xaireExecForce(bargs, dsts, isTail, st);
      } else if (al_equal(cname, "vec-set")) {
        return xaireExecVecSetOrPut("rt_b_vec_set", bargs, dsts, isTail, st);
      } else if (al_equal(cname, "put")) {
        return xaireExecVecSetOrPut("rt_b_put", bargs, dsts, isTail, st);
      } else if (al_equal(cname, "funcall")) {
        if ((bargs === null)) {
          return [null, [sym("trap"), "arity", "rt_b_funcall expects closure"]];
        } else {
          return xaireExecCloCall(head(bargs), tail(bargs), dsts, isTail, st);
        }
      } else if (al_equal(cname, "apply")) {
        if (((bargs === null) || (tail(bargs) === null))) {
          return [null, [sym("trap"), "arity", "rt_b_apply expects closure and args"]];
        } else {
          const [oka, args] = xaireFlattenApplyArgs(tail(bargs), xaireStDgen(st), xaireStMem(st), null);
          if (al_truthy(oka)) {
            return xaireExecCloCall(head(bargs), args, dsts, isTail, st);
          } else {
            return [null, args];
          }
        }
      } else {
        const [okb, rvals] = xaireCallBuiltinVals(cname, bargs, st);
        if (al_eq(okb, sym("unknown"))) {
          return [null, [sym("trap"), "user", ("call.clo: unknown closure target " + cname)]];
        } else if ((okb === null)) {
          return [null, rvals];
        } else {
          return xaireReturnRvals(rvals, dsts, isTail, st);
        }
      }
    }
  }
}

/** Dereferences and flattens the trailing proper-list argument of `rt_b_apply` into individual call arguments. */
/** @param {unknown} xs @param {XaaeGenSet} dgen @param {XaaeMemMap} mem @param {XaaeAnyList} acc */
function xaireFlattenApplyTail(xs, dgen, mem, acc) {
  const [ok, dv] = xaireDerefMem(xs, dgen, mem);
  if ((ok === null)) {
    return [null, dv];
  } else if ((dv === null)) {
    return [true, reverse(acc)];
  } else if ((pairp(dv) && (!al_truthy(xaireRawP(dv))) && (!al_truthy(xaireSpecialValP(dv))))) {
    const [ok1, el] = xaireDeref(head(dv), dgen);
    if ((ok1 === null)) {
      return [null, el];
    } else {
      return xaireFlattenApplyTail(tail(dv), dgen, mem, cons(el, acc));
    }
  } else {
    return [null, [sym("trap"), "type", "rt_b_apply expects proper list"]];
  }
}

/** Collects leading positional arguments and appends the flattened final list argument for `rt_b_apply`. */
/** @param {XaaeAnyList} args @param {XaaeGenSet} dgen @param {XaaeMemMap} mem @param {XaaeAnyList} acc */
function xaireFlattenApplyArgs(args, dgen, mem, acc) {
  if ((args === null)) {
    return [null, [sym("trap"), "arity", "rt_b_apply expects closure and list"]];
  } else if ((tail(args) === null)) {
    return xaireFlattenApplyTail(head(args), dgen, mem, acc);
  } else {
    return xaireFlattenApplyArgs(tail(args), dgen, mem, cons(head(args), acc));
  }
}

/**
 * Binds the instruction operands and interpreter state fields shared by the `xaire-exec-*`
 * opcode-group handlers (expects `inst` and `st` in scope).
 */
// macro
function xaireWithInstCtx(...body) {
  return [sym("let*"), [[sym("dsts"), [sym("nth"), 1n, sym("inst")]], [sym("op"), [sym("nth"), 2n, sym("inst")]], [sym("args"), [sym("nth"), 3n, sym("inst")]], [sym("facts"), [sym("nth"), 4n, sym("inst")]], [sym("fn"), [sym("xaire-st-fn"), sym("st")]], [sym("blk"), [sym("xaire-st-blk"), sym("st")]], [sym("pc"), [sym("xaire-st-pc"), sym("st")]], [sym("env"), [sym("xaire-st-env"), sym("st")]], [sym("vt"), [sym("at"), sym("fn"), 6n]], [sym("astk"), [sym("xaire-st-astk"), sym("st")]], [sym("ngen"), [sym("xaire-st-ngen"), sym("st")]], [sym("dgen"), [sym("xaire-st-dgen"), sym("st")]], [sym("mem"), [sym("xaire-st-mem"), sym("st")]], [sym("chkf"), [sym("xaire-st-chkf"), sym("st")]], [sym("mdata"), [sym("xaire-st-data"), sym("st")]], [sym("fmap"), [sym("xaire-st-fmap"), sym("st")]]], ...body];
}

/** AIR-H constants, `h.null?`/`h.is` kind predicates, `h.check` and `h.refine` fact checks. */
// local
/** @param {XaaeAnyList} inst @param {XaaeState} st @caps (!io !try) */
function xaireExecHPred(inst, st) {
  return xaireWithInstCtx((() => {
    switch (head(inst)) {
      case sym("h.const"):
      {
        if ((args === null)) {
          return [null, [sym("trap"), "arity", "h.const expects 1 arg"]];
        } else {
          const op0 = nth(0n, args);
          const t0 = head(op0);
          if (al_eq(t0, sym("imm-i"))) {
            const [ok2, nenv] = xaireBindDstsLoop(dsts, [nth(1n, op0)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
            if ((ok2 === null)) {
              return [null, nenv];
            } else {
              return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
            }
          } else if (al_eq(t0, sym("imm-f"))) {
            const [ok2, nenv] = xaireBindDstsLoop(dsts, [nth(1n, op0)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
            if ((ok2 === null)) {
              return [null, nenv];
            } else {
              return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
            }
          } else {
            const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
            if ((ok === null)) {
              return [null, vals];
            } else {
              const [ok2, nenv] = xaireBindDstsLoop(dsts, vals, env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            }
          }
        }
      }
      case sym("h.null?"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "h.null? expects 1 arg"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [okd, dv] = xaireDerefMem(nth(0n, vals), dgen, mem);
            if ((okd === null)) {
              return [null, dv];
            } else {
              const [ok2, nenv] = xaireBindDstsLoop(
    dsts,
    [xaireMkB1(al_bool((dv === null)))],
    env,
    facts,
    chkf,
    dgen,
    mem,
    al_at(fn, 1n)
  );
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            }
          }
        }
      }
      case sym("h.is"):
      {
        if (((xaireListLen(args) < 2n) || (!(al_eq(head(nth(0n, args)), sym("imm-kind")))))) {
          return [null, [sym("trap"), "arity", "h.is expects kind and val"]];
        } else {
          const kname = nth(1n, nth(0n, args));
          const [ok, vals] = xaireEvalOps(tail(args), env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [okk, res] = xaireValIsKindP(nth(0n, vals), kname, dgen, mem);
            if ((okk === null)) {
              return [null, res];
            } else {
              const [ok2, nenv] = xaireBindDstsLoop(dsts, [xaireMkB1(res)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            }
          }
        }
      }
      case sym("h.check"):
      {
        if (((xaireListLen(args) < 2n) || (!(al_eq(head(nth(0n, args)), sym("imm-kind")))))) {
          return [null, [sym("trap"), "arity", "h.check expects kind and val"]];
        } else {
          const kname = nth(1n, nth(0n, args));
          const [ok, vals] = xaireEvalOps(tail(args), env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [okk, res] = xaireValIsKindP(nth(0n, vals), kname, dgen, mem);
            if ((okk === null)) {
              return [null, res];
            } else if ((res === null)) {
              return [null, [sym("trap"), "type", ("h.check failed: expected " + kname)]];
            } else {
              const [ok2, nenv] = xaireBindDstsLoop(dsts, vals, env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            }
          }
        }
      }
      case sym("h.refine"):
      {
        if (((xaireListLen(args) < 2n) || (!(al_eq(head(nth(1n, args)), sym("imm-fact")))))) {
          return [null, [sym("trap"), "arity", "h.refine expects val and fact"]];
        } else {
          const rfact = nth(1n, nth(1n, args));
          const [ok, val0] = xaireEvalOp(nth(0n, args), env, mdata, vt);
          if ((ok === null)) {
            return [null, val0];
          } else {
            const [okc, err] = (
    al_truthy(chkf)
      ? xaireCheckFact(val0, rfact, env, dgen, mem, (al_at(fn, 1n) + " h.refine"))
      : [true, null]
  );
            if ((okc === null)) {
              return [null, err];
            } else {
              const [ok2, nenv] = xaireBindDstsLoop(dsts, [val0], env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            }
          }
        }
      }
      default:
      {
        return [null, [sym("trap"), "user", ("unsupported instruction: " + op)]];
      }
    }
  })());
}

/** AIR-H generic/fixnum arithmetic, comparisons, f64 boxing and `h.cons`/`h.car`/`h.cdr`. */
// local
/** @param {XaaeAnyList} inst @param {XaaeState} st @caps (!io !try) */
function xaireExecHArith(inst, st) {
  return xaireWithInstCtx((() => {
    switch (head(inst)) {
      case sym("h.add"):
      case sym("h.sub"):
      case sym("h.mul"):
      case sym("h.div"):
      case sym("h.mod"):
      {
        if ((xaireListLen(args) < 2n)) {
          return [null, [sym("trap"), "arity", (op + " expects 2 args")]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [ok1, dv0] = xaireDerefMem(nth(0n, vals), dgen, mem);
            if ((ok1 === null)) {
              return [null, dv0];
            } else {
              const [ok2, dv1] = xaireDerefMem(nth(1n, vals), dgen, mem);
              if ((ok2 === null)) {
                return [null, dv1];
              } else {
                const [ok3, res] = xaireEvalHNumOp(op, dv0, dv1, astk);
                if ((ok3 === null)) {
                  return [null, res];
                } else {
                  const [ok4, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                  if ((ok4 === null)) {
                    return [null, nenv];
                  } else {
                    return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                  }
                }
              }
            }
          }
        }
      }
      case sym("h.fx.add"):
      case sym("h.fx.sub"):
      case sym("h.fx.mul"):
      case sym("h.fx.div"):
      case sym("h.fx.mod"):
      case sym("h.fx.and"):
      case sym("h.fx.or"):
      case sym("h.fx.xor"):
      case sym("h.fx.shl"):
      case sym("h.fx.shr"):
      {
        if ((xaireListLen(args) < 2n)) {
          return [null, [sym("trap"), "arity", (op + " expects 2 args")]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [okd, dvals] = xaireDerefList(vals, dgen, null);
            if ((okd === null)) {
              return [null, dvals];
            } else {
              const [ok3, res] = xaireEvalHFxOp(op, nth(0n, dvals), nth(1n, dvals));
              if ((ok3 === null)) {
                return [null, res];
              } else {
                const [ok4, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                if ((ok4 === null)) {
                  return [null, nenv];
                } else {
                  return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                }
              }
            }
          }
        }
      }
      case sym("h.lt"):
      case sym("h.le"):
      case sym("h.gt"):
      case sym("h.ge"):
      case sym("h.num.eq"):
      case sym("h.fx.eq"):
      case sym("h.fx.lt"):
      case sym("h.fx.le"):
      case sym("h.fx.gt"):
      case sym("h.fx.ge"):
      case sym("h.eq"):
      case sym("h.ne"):
      case sym("h.equal"):
      {
        if ((xaireListLen(args) < 2n)) {
          return [null, [sym("trap"), "arity", (op + " expects 2 args")]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [okd, dvals] = xaireDerefList(vals, dgen, null);
            if ((okd === null)) {
              return [null, dvals];
            } else {
              const [ok3, res] = xaireEvalHCmp(op, nth(0n, dvals), nth(1n, dvals), dgen, mem);
              if ((ok3 === null)) {
                return [null, res];
              } else {
                const [ok4, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                if ((ok4 === null)) {
                  return [null, nenv];
                } else {
                  return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                }
              }
            }
          }
        }
      }
      case sym("h.f64.box"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "h.f64.box expects 1 arg"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const fv = xaireUnwrapF64(nth(0n, vals));
            if ((!f64p(fv))) {
              return [null, [sym("trap"), "type", "h.f64.box expects f64"]];
            } else {
              const res = xaireWrapArena(fv, astk);
              const [ok2, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            }
          }
        }
      }
      case sym("h.f64.unbox"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "h.f64.unbox expects 1 arg"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [okd, dv] = xaireDerefMem(nth(0n, vals), dgen, mem);
            if ((okd === null)) {
              return [null, dv];
            } else {
              const fv = (f64p(dv) ? dv : (numberp(dv) ? f64(dv) : null));
              if ((!f64p(fv))) {
                return [null, [sym("trap"), "type", "h.f64.unbox expects boxed f64 or int"]];
              } else {
                const [ok2, nenv] = xaireBindDstsLoop(dsts, [xaireMkF64(fv)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                if ((ok2 === null)) {
                  return [null, nenv];
                } else {
                  return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                }
              }
            }
          }
        }
      }
      case sym("h.cons"):
      {
        if ((xaireListLen(args) < 2n)) {
          return [null, [sym("trap"), "arity", "h.cons expects 2 args"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const res = xaireWrapArena(cons(nth(0n, vals), nth(1n, vals)), astk);
            const [ok2, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
            if ((ok2 === null)) {
              return [null, nenv];
            } else {
              return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
            }
          }
        }
      }
      case sym("h.car"):
      case sym("h.cdr"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", (op + " expects 1 arg")]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [okd, dv] = xaireDerefMem(nth(0n, vals), dgen, mem);
            if ((okd === null)) {
              return [null, dv];
            } else if ((dv === null)) {
              const [ok2, nenv] = xaireBindDstsLoop(dsts, [null], env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            } else if (((!pairp(dv)) || al_truthy(xaireRawP(dv)) || al_truthy(xaireSpecialValP(dv)))) {
              return [null, [sym("trap"), "type", (op + ": expected pair")]];
            } else {
              const res = (al_equal(op, "h.car") ? head(dv) : tail(dv));
              const [ok2, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            }
          }
        }
      }
      default:
      {
        return [null, [sym("trap"), "user", ("unsupported instruction: " + op)]];
      }
    }
  })());
}

/** AIR-H vector construction, `h.vec.len` and bounds-checked `h.vec.ref` (host and AIR-L heap vectors). */
// local
/** @param {XaaeAnyList} inst @param {XaaeState} st @caps (!io !try) */
function xaireExecHVec(inst, st) {
  return xaireWithInstCtx((() => {
    switch (head(inst)) {
      case sym("h.vec.new"):
      {
        const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
        if ((ok === null)) {
          return [null, vals];
        } else {
          const res = xaireWrapArena(xaireListToVec(vals), astk);
          const [ok2, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
          if ((ok2 === null)) {
            return [null, nenv];
          } else {
            return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
          }
        }
      }
      case sym("h.vec.len"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "h.vec.len expects 1 arg"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [okd, dv] = xaireDeref(nth(0n, vals), dgen);
            if ((okd === null)) {
              return [null, dv];
            } else if (vecp(dv)) {
              const [ok2, nenv] = xaireBindDstsLoop(dsts, [al_len(dv)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            } else if (al_truthy(xaireTagHeadP(dv, sym("xaire-struct")))) {
              const [ok2, nenv] = xaireBindDstsLoop(dsts, [xaireListLen(nth(2n, dv))], env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            } else if ((al_truthy(xaireTagHeadP(dv, sym("xaire-href"))) && (nth(2n, dv) === 5n))) {
              const addr = nth(1n, dv);
              const hk = xaireHrefHdrKind(addr, mem);
              const vlen = ((numberp(hk) && (hk === 104n)) ? xaireUnwrapInt(xaireMemLoad(mem, (addr + 8n), "i64")) : ((numberp(hk) && ((hk === 120n) || (hk === 152n))) ? al_div((xaireHrefTotb(addr, mem) - 8n), 8n) : null));
              if ((vlen === null)) {
                return [null, [sym("trap"), "type", "h.vec.len expects vec or struct"]];
              } else {
                const [ok2, nenv] = xaireBindDstsLoop(dsts, [vlen], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                if ((ok2 === null)) {
                  return [null, nenv];
                } else {
                  return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                }
              }
            } else {
              return [null, [sym("trap"), "type", "h.vec.len expects vec or struct"]];
            }
          }
        }
      }
      case sym("h.vec.ref"):
      {
        if ((xaireListLen(args) < 2n)) {
          return [null, [sym("trap"), "arity", "h.vec.ref expects 2 args"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [okd, dv] = xaireDeref(nth(0n, vals), dgen);
            if ((okd === null)) {
              return [null, dv];
            } else if (vecp(dv)) {
              const [oki, idx] = xaireResolveIdx(nth(1n, vals), al_len(dv), "h.vec.ref");
              if ((oki === null)) {
                return [null, idx];
              } else {
                const [ok2, nenv] = xaireBindDstsLoop(dsts, [al_vec_ref(dv, idx)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                if ((ok2 === null)) {
                  return [null, nenv];
                } else {
                  return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                }
              }
            } else if (al_truthy(xaireTagHeadP(dv, sym("xaire-struct")))) {
              const fs = nth(2n, dv);
              const [oki, idx] = xaireResolveIdx(nth(1n, vals), xaireListLen(fs), "h.vec.ref");
              if ((oki === null)) {
                return [null, idx];
              } else {
                const [ok2, nenv] = xaireBindDstsLoop(dsts, [nth(idx, fs)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                if ((ok2 === null)) {
                  return [null, nenv];
                } else {
                  return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                }
              }
            } else if ((al_truthy(xaireTagHeadP(dv, sym("xaire-href"))) && (nth(2n, dv) === 5n))) {
              const addr = nth(1n, dv);
              const hk = xaireHrefHdrKind(addr, mem);
              if ((numberp(hk) && (hk === 104n))) {
                const vlen = xaireUnwrapInt(xaireMemLoad(mem, (addr + 8n), "i64"));
                const [oki, idx] = xaireResolveIdx(nth(1n, vals), vlen, "h.vec.ref");
                if ((oki === null)) {
                  return [null, idx];
                } else {
                  const [ok2, nenv] = xaireBindDstsLoop(
    dsts,
    [xaireMemLoad(mem, (addr + 16n + (idx * 8n)), "val")],
    env,
    facts,
    chkf,
    dgen,
    mem,
    al_at(fn, 1n)
  );
                  if ((ok2 === null)) {
                    return [null, nenv];
                  } else {
                    return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                  }
                }
              } else if ((numberp(hk) && ((hk === 120n) || (hk === 152n)))) {
                const nfields = al_div((xaireHrefTotb(addr, mem) - 8n), 8n);
                const [oki, idx] = xaireResolveIdx(nth(1n, vals), nfields, "h.vec.ref");
                if ((oki === null)) {
                  return [null, idx];
                } else {
                  const rv = ((idx === 0n) ? xaireMemLoad(mem, (addr + 8n), "val") : ((hk === 120n) ? xaireWrapArena(xaireUnwrapF64(xaireMemLoad(mem, (addr + 16n + ((idx - 1n) * 8n)), "f64")), astk) : (() => {
                    const iv = xaireUnwrapInt(xaireMemLoad(mem, (addr + 16n + ((idx - 1n) * 8n)), "i64"));
                    if (al_truthy(xaireFixnumP(iv))) {
                      return iv;
                    } else {
                      return xaireWrapArena(iv, astk);
                    }
                  })()));
                  const [ok2, nenv] = xaireBindDstsLoop(dsts, [rv], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                  if ((ok2 === null)) {
                    return [null, nenv];
                  } else {
                    return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                  }
                }
              } else {
                return [null, [sym("trap"), "type", "h.vec.ref expects vec or struct"]];
              }
            } else {
              return [null, [sym("trap"), "type", "h.vec.ref expects vec or struct"]];
            }
          }
        }
      }
      default:
      {
        return [null, [sym("trap"), "user", ("unsupported instruction: " + op)]];
      }
    }
  })());
}

/** AIR-H `h.vec.set[.reuse]` across host, struct and heap vectors, plus `h.str.len`/`h.str.byte`/`h.str.cat`. */
// local
/** @param {XaaeAnyList} inst @param {XaaeState} st @caps (!io !try) */
function xaireExecHVecSetStr(inst, st) {
  return xaireWithInstCtx((() => {
    switch (head(inst)) {
      case sym("h.vec.set"):
      case sym("h.vec.set.reuse"):
      {
        if ((xaireListLen(args) < 3n)) {
          return [null, [sym("trap"), "arity", (op + " expects 3 args")]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [okd, dv] = xaireDerefLiveHref(nth(0n, vals), dgen, xaireStAgen(st));
            if ((okd === null)) {
              return [null, dv];
            } else if (vecp(dv)) {
              const [oki, idx] = xaireResolveIdx(nth(1n, vals), al_len(dv), op);
              if ((oki === null)) {
                return [null, idx];
              } else {
                const res = xaireWrapArena(vecSet(dv, idx, nth(2n, vals)), astk);
                const [ok2, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                if ((ok2 === null)) {
                  return [null, nenv];
                } else {
                  return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                }
              }
            } else if (al_truthy(xaireTagHeadP(dv, sym("xaire-struct")))) {
              const fs = nth(2n, dv);
              const sk = nth(1n, dv);
              const [oki, idx] = xaireResolveIdx(nth(1n, vals), xaireListLen(fs), op);
              if ((oki === null)) {
                return [null, idx];
              } else {
                const [okv, drep] = xaireDerefMem(nth(2n, vals), dgen, mem);
                if ((okv === null)) {
                  return [null, drep];
                } else {
                  const keepRaw = (al_equal(sk, "raw-f64-struct") ? (al_bool((idx > 0n)) && f64p(drep)) : (al_equal(sk, "raw-i64-struct") ? (
                    al_bool((idx > 0n)) &&
                    (
                      numberp(drep) &&
                      (
                        al_bool((!f64p(drep))) &&
                        (al_bool((drep >= xaireI64Min())) && al_bool((drep <= xaireI64Max())))
                      )
                    )
                  ) : true));
                  const nfs = xaireListSet(fs, idx, nth(2n, vals));
                  const res = xaireWrapArena((al_truthy(keepRaw) ? xaireMkStruct(sk, nfs) : xaireListToVec(nfs)), astk);
                  const [ok2, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                  if ((ok2 === null)) {
                    return [null, nenv];
                  } else {
                    return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                  }
                }
              }
            } else if ((al_truthy(xaireTagHeadP(dv, sym("xaire-href"))) && (nth(2n, dv) === 5n) && (!(mem === null)))) {
              const addr = nth(1n, dv);
              const hk = xaireHrefHdrKind(addr, mem);
              if ((numberp(hk) && (hk === 104n))) {
                const vlen = xaireUnwrapInt(xaireMemLoad(mem, (addr + 8n), "i64"));
                const [oki, idx] = xaireResolveIdx(nth(1n, vals), vlen, op);
                if ((oki === null)) {
                  return [null, idx];
                } else {
                  const nv = xaireListToVec(xaireHrefVecToList(mem, addr, 0n, vlen, null));
                  const res = xaireWrapArena(vecSet(nv, idx, nth(2n, vals)), astk);
                  const [ok2, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                  if ((ok2 === null)) {
                    return [null, nenv];
                  } else {
                    return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                  }
                }
              } else if ((numberp(hk) && ((hk === 120n) || (hk === 152n)))) {
                const [oks, res, st1] = xaireRawStructSet(addr, hk, nth(1n, vals), nth(2n, vals), op, st);
                if ((oks === null)) {
                  return [null, res];
                } else {
                  const [ok2, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, xaireStMem(st1), al_at(fn, 1n));
                  if ((ok2 === null)) {
                    return [null, nenv];
                  } else {
                    return [true, xaireStWithPc(st1, fn, blk, al_wrap((pc + 1n)), nenv)];
                  }
                }
              } else {
                return [null, [sym("trap"), "type", (op + " expects vec or struct")]];
              }
            } else {
              return [null, [sym("trap"), "type", (op + " expects vec or struct")]];
            }
          }
        }
      }
      case sym("h.str.len"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "h.str.len expects 1 arg"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [okd, dv] = xaireDeref(nth(0n, vals), dgen);
            if ((okd === null)) {
              return [null, dv];
            } else if ((!stringp(dv))) {
              return [null, [sym("trap"), "type", "h.str.len expects string"]];
            } else {
              const [ok2, nenv] = xaireBindDstsLoop(dsts, [al_len(dv)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            }
          }
        }
      }
      case sym("h.str.byte"):
      {
        if ((xaireListLen(args) < 2n)) {
          return [null, [sym("trap"), "arity", "h.str.byte expects 2 args"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [okd, dv] = xaireDeref(nth(0n, vals), dgen);
            if ((okd === null)) {
              return [null, dv];
            } else if ((!stringp(dv))) {
              return [null, [sym("trap"), "type", "h.str.byte expects string"]];
            } else {
              const [oki, idx] = xaireResolveIdx(nth(1n, vals), al_len(dv), "h.str.byte");
              if ((oki === null)) {
                return [null, idx];
              } else {
                const [ok2, nenv] = xaireBindDstsLoop(dsts, [al_at(dv, idx)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                if ((ok2 === null)) {
                  return [null, nenv];
                } else {
                  return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                }
              }
            }
          }
        }
      }
      case sym("h.str.cat"):
      {
        const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
        if ((ok === null)) {
          return [null, vals];
        } else {
          const [okd, dvals] = xaireDerefList(vals, dgen, null);
          if ((okd === null)) {
            return [null, dvals];
          } else if ((!al_truthy(xaireAllStrsP(dvals)))) {
            return [null, [sym("trap"), "type", "h.str.cat expects strings"]];
          } else {
            const res = xaireWrapArena(bytesConcat(dvals), astk);
            const [ok2, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
            if ((ok2 === null)) {
              return [null, nenv];
            } else {
              return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
            }
          }
        }
      }
      default:
      {
        return [null, [sym("trap"), "user", ("unsupported instruction: " + op)]];
      }
    }
  })());
}

/** AIR-H map get/put, `h.rev.reuse`, struct construction/access and closure creation. */
// local
/** @param {XaaeAnyList} inst @param {XaaeState} st @caps (!io !try) */
function xaireExecHMapStruct(inst, st) {
  return xaireWithInstCtx((() => {
    switch (head(inst)) {
      case sym("h.map.get"):
      {
        if ((xaireListLen(args) < 2n)) {
          return [null, [sym("trap"), "arity", "h.map.get expects 2 args"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [okd, dm] = xaireDeref(nth(0n, vals), dgen);
            if ((okd === null)) {
              return [null, dm];
            } else {
              const [okc, err] = xaireCheckNoDeadWl([nth(1n, vals)], dgen, xaireStAgen(st));
              if ((okc === null)) {
                return [null, err];
              } else {
                const [okd2, dk] = xaireDeref(nth(1n, vals), dgen);
                if ((okd2 === null)) {
                  return [null, dk];
                } else if ((!mapp(dm))) {
                  return [null, [sym("trap"), "type", "h.map.get expects map"]];
                } else {
                  const [ok2, nenv] = xaireBindDstsLoop(dsts, [xaireMapGetKey(dm, dk, mem)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                  if ((ok2 === null)) {
                    return [null, nenv];
                  } else {
                    return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                  }
                }
              }
            }
          }
        }
      }
      case sym("h.map.put"):
      case sym("h.map.put.reuse"):
      {
        if ((xaireListLen(args) < 3n)) {
          return [null, [sym("trap"), "arity", (op + " expects 3 args")]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [okd, dm] = xaireDeref(nth(0n, vals), dgen);
            if ((okd === null)) {
              return [null, dm];
            } else {
              const [okc, err] = xaireCheckNoDeadWl([nth(1n, vals)], dgen, xaireStAgen(st));
              if ((okc === null)) {
                return [null, err];
              } else {
                const [okd2, dk] = xaireDeref(nth(1n, vals), dgen);
                if ((okd2 === null)) {
                  return [null, dk];
                } else if ((!mapp(dm))) {
                  return [null, [sym("trap"), "type", (op + " expects map")]];
                } else {
                  const res = xaireWrapArena(xaireMapPutKey(dm, dk, nth(2n, vals), mem), astk);
                  const [ok2, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                  if ((ok2 === null)) {
                    return [null, nenv];
                  } else {
                    return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                  }
                }
              }
            }
          }
        }
      }
      case sym("h.rev.reuse"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "h.rev.reuse expects 1 or 2 args"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const tail_2 = ((xaireListLen(vals) >= 2n) ? nth(1n, vals) : null);
            const [okr, revl] = xaireRevAppendDeref(nth(0n, vals), tail_2, dgen, mem);
            if ((okr === null)) {
              return [null, revl];
            } else {
              const res = xaireWrapArena(revl, astk);
              const [ok2, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            }
          }
        }
      }
      case sym("h.struct.new"):
      {
        const hasK = (pairp(args) && al_eq(head(nth(0n, args)), sym("imm-kind")));
        const kname = (al_truthy(hasK) ? nth(1n, nth(0n, args)) : "vec");
        const fargs = (al_truthy(hasK) ? tail(args) : args);
        const [ok, vals] = xaireEvalOps(fargs, env, mdata, vt);
        if ((ok === null)) {
          return [null, vals];
        } else {
          const res = xaireWrapArena(xaireMkStruct(kname, vals), astk);
          const [ok2, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
          if ((ok2 === null)) {
            return [null, nenv];
          } else {
            return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
          }
        }
      }
      case sym("h.struct.get"):
      {
        const hasK = (pairp(args) && al_eq(head(nth(0n, args)), sym("imm-kind")));
        const kname = (al_truthy(hasK) ? nth(1n, nth(0n, args)) : null);
        const rem = (al_truthy(hasK) ? tail(args) : args);
        if ((xaireListLen(rem) < 2n)) {
          return [null, [sym("trap"), "arity", "h.struct.get expects struct and index"]];
        } else {
          const [ok, vals] = xaireEvalOps(rem, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [okd, ds] = xaireDeref(nth(0n, vals), dgen);
            if ((okd === null)) {
              return [null, ds];
            } else {
              const idx = xaireUnwrapStrictInt(nth(1n, vals));
              if ((idx === null)) {
                return [null, [sym("trap"), "type", "h.struct.get expects int index"]];
              } else if (al_truthy(xaireTagHeadP(ds, sym("xaire-struct")))) {
                if (((!(kname === null)) && (!(al_equal(kname, nth(1n, ds)))))) {
                  return [null, [sym("trap"), "type", ("h.struct.get kind mismatch: expected " + kname)]];
                } else {
                  const fs = nth(2n, ds);
                  if (((idx < 0n) || (idx >= xaireListLen(fs)))) {
                    return [null, [sym("trap"), "bounds", "h.struct.get index out of bounds"]];
                  } else {
                    const [ok2, nenv] = xaireBindDstsLoop(dsts, [nth(idx, fs)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                    if ((ok2 === null)) {
                      return [null, nenv];
                    } else {
                      return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                    }
                  }
                }
              } else if (vecp(ds)) {
                if (((idx < 0n) || (idx >= al_len(ds)))) {
                  return [null, [sym("trap"), "bounds", "h.struct.get index out of bounds"]];
                } else {
                  const [ok2, nenv] = xaireBindDstsLoop(dsts, [al_vec_ref(ds, idx)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                  if ((ok2 === null)) {
                    return [null, nenv];
                  } else {
                    return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                  }
                }
              } else {
                return [null, [sym("trap"), "type", "h.struct.get expects struct or vec"]];
              }
            }
          }
        }
      }
      case sym("h.clo.new"):
      {
        if (((xaireListLen(args) < 1n) || (nth(1n, nth(0n, args)) === null))) {
          return [null, [sym("trap"), "arity", "h.clo.new expects closure fn name"]];
        } else {
          const cname = nth(1n, nth(0n, args));
          const [ok, caps] = xaireEvalOps(tail(args), env, mdata, vt);
          if ((ok === null)) {
            return [null, caps];
          } else {
            const clo = (
              (stringp(cname) && (al_len(cname) > 7n) && al_equal(al_sub(cname, 0n, 7n), "__xa_b_"))
                ? [sym("xaire-clo"), al_sub(cname, 7n, al_len(cname)), caps, sym("builtin")]
                : xaireMkClo(cname, caps)
            );
            const res = xaireWrapArena(clo, astk);
            const [ok2, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
            if ((ok2 === null)) {
              return [null, nenv];
            } else {
              return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
            }
          }
        }
      }
      default:
      {
        return [null, [sym("trap"), "user", ("unsupported instruction: " + op)]];
      }
    }
  })());
}

/** AIR-H catch frames, generational arena enter/exit with evacuation, and `h.fuel` accounting. */
// local
/** @param {XaaeAnyList} inst @param {XaaeState} st @caps (!io !try) */
function xaireExecHRegion(inst, st) {
  return xaireWithInstCtx((() => {
    switch (head(inst)) {
      case sym("h.catch.enter"):
      {
        if (((xaireListLen(args) < 1n) || (!(al_eq(head(nth(0n, args)), sym("blk-ref")))))) {
          return [null, [sym("trap"), "arity", "h.catch.enter expects handler block"]];
        } else {
          const bref = nth(0n, args);
          const hname = nth(1n, bref);
          const hargOps = nth(2n, bref);
          const [ok, hargs] = xaireEvalOps(hargOps, env, mdata, vt);
          if ((ok === null)) {
            return [null, hargs];
          } else {
            const nenv = xaireSaveResultCount(env, sym("xaire-catch-results"), hname, null);
            const cf = [xaireStCfid(st), fn, hname, nenv, xaireListLen(astk), hargs, xaireStCurClo(st)];
            const nkstk = cons(cf, xaireStKstk(st));
            return [true, [
              fn,
              blk,
              al_wrap((pc + 1n)),
              nenv,
              al_vec_ref(st, 4n),
              nkstk,
              astk,
              ngen,
              dgen,
              al_vec_ref(st, 9n),
              mem,
              al_vec_ref(st, 11n),
              al_vec_ref(st, 12n),
              (al_vec_ref(st, 13n) - 1n),
              (al_vec_ref(st, 14n) + 1n),
              mdata,
              fmap,
              chkf,
              al_vec_ref(st, 18n),
              al_vec_ref(st, 19n),
              al_vec_ref(st, 20n),
              al_vec_ref(st, 21n)
            ]];
          }
        }
      }
      case sym("h.catch.exit"):
      {
        const kstk = xaireStKstk(st);
        if (((kstk === null) || (!(nth(0n, head(kstk)) === xaireStCfid(st))))) {
          return [null, [sym("trap"), "user", "h.catch.exit without active catch frame in current call"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [ok2, nenv] = (
    (dsts === null)
      ? [true, env]
      : xaireBindDstsLoop(dsts, vals, env, facts, chkf, dgen, mem, al_at(fn, 1n))
  );
            if ((ok2 === null)) {
              return [null, nenv];
            } else {
              return [true, [
                fn,
                blk,
                al_wrap((pc + 1n)),
                xaireSaveResultCount(nenv, sym("xaire-catch-results"), nth(2n, head(kstk)), xaireResultCountAttr(nth(6n, inst), args, env)),
                al_vec_ref(st, 4n),
                tail(kstk),
                astk,
                ngen,
                dgen,
                al_vec_ref(st, 9n),
                mem,
                al_vec_ref(st, 11n),
                al_vec_ref(st, 12n),
                (al_vec_ref(st, 13n) - 1n),
                (al_vec_ref(st, 14n) + 1n),
                mdata,
                fmap,
                chkf,
                al_vec_ref(st, 18n),
                al_vec_ref(st, 19n),
                al_vec_ref(st, 20n),
                al_vec_ref(st, 21n)
              ]];
            }
          }
        }
      }
      case sym("h.arena.enter"):
      {
        if ((xaireTaskArenaDepth(astk, al_vec_ref(st, 4n), al_vec_ref(st, 12n)) >= 64n)) {
          return [null, [sym("trap"), "user", "with-arena nesting depth exceeded"]];
        } else {
          const nastk = cons(cons(ngen, xaireStCfid(st)), astk);
          return [true, [
            fn,
            blk,
            al_wrap((pc + 1n)),
            env,
            al_vec_ref(st, 4n),
            al_vec_ref(st, 5n),
            nastk,
            (ngen + 1n),
            dgen,
            al_vec_ref(st, 9n),
            mem,
            al_vec_ref(st, 11n),
            al_vec_ref(st, 12n),
            (al_vec_ref(st, 13n) - 1n),
            (al_vec_ref(st, 14n) + 1n),
            mdata,
            fmap,
            chkf,
            al_vec_ref(st, 18n),
            al_vec_ref(st, 19n),
            al_vec_ref(st, 20n),
            al_vec_ref(st, 21n)
          ]];
        }
      }
      case sym("h.arena.exit"):
      {
        if (((astk === null) || (!(tail(head(astk)) === xaireStCfid(st))))) {
          return [null, [sym("trap"), "user", "h.arena.exit without active arena in current frame"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const curGen = head(head(astk));
            const restAstk = tail(astk);
            const outerGen = ((restAstk === null) ? 0n : head(head(restAstk)));
            const evst = [mem, xaireStHp(st), xaireStAgen(st), xaireStAsize(st)];
            const [oke, eres] = xaireEvacuateList(vals, dgen, outerGen, evst, null);
            if ((oke === null)) {
              return [null, eres];
            } else {
              const evacVals = head(eres);
              const nev = tail(eres);
              const nmem = nth(0n, nev);
              const nhp = nth(1n, nev);
              const nagen = nth(2n, nev);
              const nasize = nth(3n, nev);
              const ndgen = mapPut(dgen, curGen, true);
              const count = xaireResultCountAttr(nth(6n, inst), args, env);
              const renv = (
                (pairp(dsts) && pairp(tail(dsts)))
                  ? xaireSaveResultCount(env, sym("xaire-call-results"), nth(0n, head(dsts)), count)
                  : env
              );
              const [ok2, nenv] = xaireBindDstsLoop(dsts, evacVals, renv, facts, chkf, ndgen, nmem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, [
                  fn,
                  blk,
                  al_wrap((pc + 1n)),
                  nenv,
                  al_vec_ref(st, 4n),
                  al_vec_ref(st, 5n),
                  restAstk,
                  ngen,
                  ndgen,
                  nagen,
                  nmem,
                  nhp,
                  al_vec_ref(st, 12n),
                  (al_vec_ref(st, 13n) - 1n),
                  (al_vec_ref(st, 14n) + 1n),
                  mdata,
                  fmap,
                  chkf,
                  al_vec_ref(st, 18n),
                  al_vec_ref(st, 19n),
                  nasize,
                  al_vec_ref(st, 21n)
                ]];
              }
            }
          }
        }
      }
      case sym("h.fuel"):
      {
        const [ok1, amt] = (
    (args === null)
      ? [true, 1n]
      : (() => {
        const [okv, fv] = xaireEvalOp(nth(0n, args), env, mdata, vt);
        if ((okv === null)) {
          return [null, fv];
        } else {
          const iv = xaireUnwrapStrictInt(fv);
          if (numberp(iv)) {
            return [true, iv];
          } else {
            return [null, [sym("trap"), "type", "h.fuel expects integer amount"]];
          }
        }
      })()
  );
        if ((ok1 === null)) {
          return [null, amt];
        } else if ((amt < 0n)) {
          return [null, [sym("trap"), "bounds", "h.fuel negative amount"]];
        } else {
          const cost = ((amt > 0n) ? amt : 1n);
          const nf = (xaireStFuel(st) - cost);
          if ((nf < 0n)) {
            return [null, [sym("trap"), "fuel", "h.fuel exhausted"]];
          } else {
            return [true, [
              fn,
              blk,
              al_wrap((pc + 1n)),
              env,
              al_vec_ref(st, 4n),
              al_vec_ref(st, 5n),
              astk,
              ngen,
              dgen,
              al_vec_ref(st, 9n),
              mem,
              al_vec_ref(st, 11n),
              al_vec_ref(st, 12n),
              nf,
              (al_vec_ref(st, 14n) + cost),
              mdata,
              fmap,
              chkf,
              al_vec_ref(st, 18n),
              al_vec_ref(st, 19n),
              al_vec_ref(st, 20n),
              al_vec_ref(st, 21n)
            ]];
          }
        }
      }
      default:
      {
        return [null, [sym("trap"), "user", ("unsupported instruction: " + op)]];
      }
    }
  })());
}

/** AIR-H `h.case` dispatch and the `call`/`call.clo`/`call.ext`/`call.rt`/`h.mv.call` call family. */
// local
/** @param {XaaeAnyList} inst @param {XaaeState} st @caps (!io !try) */
function xaireExecHCalls(inst, st) {
  return xaireWithInstCtx((() => {
    switch (head(inst)) {
      case sym("h.case"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "h.case expects scrutinee"]];
        } else {
          const [ok, v0] = xaireEvalOp(nth(0n, args), env, mdata, vt);
          if ((ok === null)) {
            return [null, v0];
          } else {
            const [okd, dv] = xaireDeref(v0, dgen);
            if ((okd === null)) {
              return [null, dv];
            } else {
              const bref = xaireMatchCaseArms(dv, tail(args), dgen);
              if ((bref === null)) {
                return [null, [sym("trap"), "bounds", "h.case: no matching arm and no default"]];
              } else {
                return xaireJumpToBlk(st, fn, nth(1n, bref), nth(2n, bref));
              }
            }
          }
        }
      }
      case sym("call"):
      case sym("call.u"):
      {
        if (((xaireListLen(args) < 1n) || (nth(1n, nth(0n, args)) === null))) {
          return [null, [sym("trap"), "arity", (op + " expects callee")]];
        } else {
          const cname = nth(1n, nth(0n, args));
          const callee = (fmap.get(cname) ?? null);
          if ((callee === null)) {
            return [null, [sym("trap"), "user", ("unknown function: " + cname)]];
          } else {
            const [ok, vals] = xaireEvalOps(tail(args), env, mdata, vt);
            if ((ok === null)) {
              return [null, vals];
            } else {
              return xaireExecCall(callee, vals, dsts, null, st);
            }
          }
        }
      }
      case sym("call.clo"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "call.clo expects closure"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            return xaireExecCloCall(head(vals), tail(vals), dsts, null, st);
          }
        }
      }
      case sym("call.ext"):
      case sym("call.ext.raw"):
      {
        if (((xaireListLen(args) < 2n) ||
          (!(al_eq(head(nth(0n, args)), sym("imm-sym")))) ||
          (!(al_eq(head(nth(1n, args)), sym("imm-i")))) ||
          (nth(1n, nth(1n, args)) < 0n))) {
          return [null, [sym("trap"), "arity", (op + " expects (sym C_NAME) (i nfixed) metadata operands")]];
        } else {
          const cname = nth(1n, nth(0n, args));
          return [null, [sym("trap"), "cap", (op + " not supported in alien-air-eval interpreter: " + cname)]];
        }
      }
      case sym("call.rt"):
      {
        if (((xaireListLen(args) < 1n) || (nth(1n, nth(0n, args)) === null))) {
          return [null, [sym("trap"), "arity", "call.rt expects runtime fn"]];
        } else {
          const rname = nth(1n, nth(0n, args));
          const cfn = (fmap.get(nth(1n, nth(0n, args))) ?? null);
          const [ok, vals] = xaireEvalOps(tail(args), env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else if ((!(cfn === null))) {
            return xaireExecCall(cfn, vals, dsts, null, st);
          } else if (al_equal(rname, "rt_b_funcall")) {
            if ((xaireListLen(vals) < 1n)) {
              return [null, [sym("trap"), "arity", "rt_b_funcall expects closure"]];
            } else {
              return xaireExecCloCall(head(vals), tail(vals), dsts, null, st);
            }
          } else if (al_equal(rname, "rt_b_apply")) {
            if ((xaireListLen(vals) < 2n)) {
              return [null, [sym("trap"), "arity", "rt_b_apply expects closure and args"]];
            } else {
              const [oka, fargs] = xaireFlattenApplyArgs(tail(vals), dgen, mem, null);
              if ((oka === null)) {
                return [null, fargs];
              } else {
                return xaireExecCloCall(head(vals), fargs, dsts, null, st);
              }
            }
          } else if (al_equal(rname, "rt_b_write_stdout")) {
            return xaireExecWriteStdout(vals, dsts, null, st);
          } else if (al_equal(rname, "rt_b_xa_try")) {
            return xaireExecXaTry(vals, dsts, null, st);
          } else if (al_equal(rname, "rt_b_map_fold")) {
            return xaireExecMapFold(vals, dsts, null, st);
          } else if (al_equal(rname, "rt_b_force")) {
            return xaireExecForce(vals, dsts, null, st);
          } else if ((al_equal(rname, "rt_b_vec_set") ||
            al_equal(rname, "rt_fbip_vec_set") ||
            al_equal(rname, "rt_b_put"))) {
            return xaireExecVecSetOrPut(rname, vals, dsts, null, st);
          } else {
            const [okr, rvals] = xaireCallRt(rname, vals, st);
            if ((okr === null)) {
              return [null, rvals];
            } else {
              const [ok2, nenv] = xaireBindDstsLoop(dsts, rvals, env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            }
          }
        }
      }
      case sym("h.mv.call"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "h.mv.call expects target"]];
        } else {
          const a0 = nth(0n, args);
          if ((al_eq(head(a0), sym("imm-sym")) || al_eq(head(a0), sym("imm-str")))) {
            const cname = nth(1n, a0);
            const callee = (fmap.get(cname) ?? null);
            if ((callee === null)) {
              return [null, [sym("trap"), "user", ("h.mv.call unknown fn: " + cname)]];
            } else {
              const [ok, vals] = xaireEvalOps(tail(args), env, mdata, vt);
              if ((ok === null)) {
                return [null, vals];
              } else {
                return xaireExecCall(callee, vals, dsts, null, st);
              }
            }
          } else {
            const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
            if ((ok === null)) {
              return [null, vals];
            } else {
              return xaireExecCloCall(head(vals), tail(vals), dsts, null, st);
            }
          }
        }
      }
      default:
      {
        return [null, [sym("trap"), "user", ("unsupported instruction: " + op)]];
      }
    }
  })());
}

/** AIR-L integer binary/overflow/unary ops, integer comparisons, `l.select` and width conversions. */
// local
/** @param {XaaeAnyList} inst @param {XaaeState} st @caps (!io !try) */
function xaireExecLInt(inst, st) {
  return xaireWithInstCtx((() => {
    switch (head(inst)) {
      case sym("l.add"):
      case sym("l.sub"):
      case sym("l.mul"):
      case sym("l.and"):
      case sym("l.or"):
      case sym("l.xor"):
      case sym("l.shl"):
      case sym("l.shr"):
      case sym("l.sar"):
      case sym("l.sdiv"):
      case sym("l.udiv"):
      case sym("l.srem"):
      case sym("l.urem"):
      case sym("l.mulh"):
      case sym("l.umulh"):
      case sym("l.rotr32"):
      {
        if ((xaireListLen(args) < 2n)) {
          return [null, [sym("trap"), "arity", (op + " expects 2 args")]];
        } else {
          const w = (pairp(dsts) ? xaireTypeBits(nth(1n, head(dsts))) : 64n);
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [ok1, ia] = xaireReqInt(nth(0n, vals), op);
            if ((ok1 === null)) {
              return [null, ia];
            } else {
              const [ok2, ib] = xaireReqInt(nth(1n, vals), op);
              if ((ok2 === null)) {
                return [null, ib];
              } else {
                const [ok3, res] = xaireEvalLInt2(op, ia, ib, w);
                if ((ok3 === null)) {
                  return [null, res];
                } else {
                  const [ok4, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                  if ((ok4 === null)) {
                    return [null, nenv];
                  } else {
                    return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                  }
                }
              }
            }
          }
        }
      }
      case sym("l.add.ovf"):
      case sym("l.sub.ovf"):
      case sym("l.mul.ovf"):
      case sym("l.add.c"):
      case sym("l.sub.c"):
      {
        if ((xaireListLen(args) < 2n)) {
          return [null, [sym("trap"), "arity", (op + " expects 2 args")]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [ok1, ia] = xaireReqInt(nth(0n, vals), op);
            if ((ok1 === null)) {
              return [null, ia];
            } else {
              const [ok2, ib] = xaireReqInt(nth(1n, vals), op);
              if ((ok2 === null)) {
                return [null, ib];
              } else {
                const [ok3, res] = xaireEvalLOvf(op, ia, ib);
                if ((ok3 === null)) {
                  return [null, res];
                } else {
                  const [ok4, nenv] = xaireBindDstsLoop(dsts, res, env, facts, chkf, dgen, mem, al_at(fn, 1n));
                  if ((ok4 === null)) {
                    return [null, nenv];
                  } else {
                    return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                  }
                }
              }
            }
          }
        }
      }
      case sym("l.not"):
      case sym("l.neg"):
      case sym("l.popcnt"):
      case sym("l.clz"):
      case sym("l.ctz"):
      case sym("l.bswap"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", (op + " expects 1 arg")]];
        } else {
          const w = (pairp(dsts) ? xaireTypeBits(nth(1n, head(dsts))) : 64n);
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [ok1, a] = xaireReqInt(nth(0n, vals), op);
            if ((ok1 === null)) {
              return [null, a];
            } else {
              const rv = (al_equal(op, "l.not") ? xaireIntWrap(xaireU64Not(a, w), w) : (al_equal(op, "l.neg") ? xaireIntWrap((0n - a), w) : (al_equal(op, "l.popcnt") ? xairePopcnt(a, w) : (al_equal(op, "l.clz") ? xaireClz64(a) : (al_equal(op, "l.ctz") ? xaireCtz64(a) : xaireBswap(a, w))))));
              const res = xaireMkIntTyped(rv, (pairp(dsts) ? nth(1n, head(dsts)) : "i64"));
              const [ok2, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            }
          }
        }
      }
      case sym("l.eq"):
      case sym("l.ne"):
      case sym("l.lt"):
      case sym("l.le"):
      case sym("l.gt"):
      case sym("l.ge"):
      case sym("l.ult"):
      case sym("l.ule"):
      case sym("l.ugt"):
      case sym("l.uge"):
      {
        if ((xaireListLen(args) < 2n)) {
          return [null, [sym("trap"), "arity", (op + " expects 2 args")]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [ok1, ia] = xaireReqInt(nth(0n, vals), op);
            if ((ok1 === null)) {
              return [null, ia];
            } else {
              const [ok2, ib] = xaireReqInt(nth(1n, vals), op);
              if ((ok2 === null)) {
                return [null, ib];
              } else {
                const res = xaireEvalLCmp(op, ia, ib);
                const [ok3, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                if ((ok3 === null)) {
                  return [null, nenv];
                } else {
                  return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                }
              }
            }
          }
        }
      }
      case sym("l.select"):
      {
        if ((xaireListLen(args) < 3n)) {
          return [null, [sym("trap"), "arity", "l.select expects 3 args"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const res = (al_truthy(xaireB1TrueP(nth(0n, vals))) ? nth(1n, vals) : nth(2n, vals));
            const [ok2, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
            if ((ok2 === null)) {
              return [null, nenv];
            } else {
              return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
            }
          }
        }
      }
      case sym("l.zext"):
      case sym("l.sext"):
      case sym("l.trunc"):
      {
        const dty = (pairp(dsts) ? nth(1n, head(dsts)) : "i64");
        const mr = xaireExtractMtyAndRest(args, dty);
        const mty = head(mr);
        const rem = tail(mr);
        if ((xaireListLen(rem) < 1n)) {
          return [null, [sym("trap"), "arity", (op + " expects 1 operand")]];
        } else {
          const sty = xaireOpValType(head(rem), vt);
          const [ok, vals] = xaireEvalOps(rem, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [ok1, raw] = xaireReqInt(nth(0n, vals), op);
            if ((ok1 === null)) {
              return [null, raw];
            } else {
              const sw = xaireTypeBits(sty);
              const dw = xaireTypeBits(mty);
              const rv = (al_equal(op, "l.zext") ? xaireIntWrap(xaireUwrap(raw, sw), dw) : (al_equal(op, "l.sext") ? xaireIntWrap(xaireIntWrap(raw, sw), dw) : xaireIntWrap(xaireUwrap(raw, dw), dw)));
              const res = xaireMkIntTyped(rv, mty);
              const [ok2, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            }
          }
        }
      }
      default:
      {
        return [null, [sym("trap"), "user", ("unsupported instruction: " + op)]];
      }
    }
  })());
}

/** AIR-L `l.bitcast`, `l.val.bits` tagged-word hashing, `l.fix.word` and the float arithmetic/conversion ops. */
// local
/** @param {XaaeAnyList} inst @param {XaaeState} st @caps (!io !try) */
function xaireExecLConv(inst, st) {
  return xaireWithInstCtx((() => {
    switch (head(inst)) {
      case sym("l.bitcast"):
      {
        const dty = (pairp(dsts) ? nth(1n, head(dsts)) : "i64");
        const mr = xaireExtractMtyAndRest(args, dty);
        const mty = head(mr);
        const rem = tail(mr);
        if ((xaireListLen(rem) < 1n)) {
          return [null, [sym("trap"), "arity", "l.bitcast expects 1 operand"]];
        } else {
          const sty = xaireOpValType(head(rem), vt);
          const [ok, vals] = xaireEvalOps(rem, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const v0 = nth(0n, vals);
            const [okr, res] = ((al_equal(mty, "f64") &&
    (al_equal(sty, "i64") || al_truthy(xaireTagHeadP(v0, sym("xaire-i64"))))) ? (() => {
    const [oki, iv] = xaireReqInt(v0, op);
    if ((oki === null)) {
      return [null, iv];
    } else {
      return [true, xaireMkF64(xaireBitsToF64(iv))];
    }
  })() : ((al_equal(mty, "i64") &&
    (al_equal(sty, "f64") || al_truthy(xaireTagHeadP(v0, sym("xaire-f64"))))) ? (() => {
    const [okf, fv] = xaireReqF64(v0, op);
    if ((okf === null)) {
      return [null, fv];
    } else {
      return [true, xaireMkI64(xaireF64ToBits(fv))];
    }
  })() : ((al_equal(mty, "f32") &&
    (al_equal(sty, "i32") || al_truthy(xaireTagHeadP(v0, sym("xaire-i64"))))) ? (() => {
    const [oki, iv] = xaireReqInt(v0, op);
    if ((oki === null)) {
      return [null, iv];
    } else {
      return [true, xaireMkF64(xaireBits32ToF64(iv))];
    }
  })() : ((al_equal(mty, "i32") &&
    (al_equal(sty, "f32") || al_truthy(xaireTagHeadP(v0, sym("xaire-f64"))))) ? (() => {
    const [okf, fv] = xaireReqF64(v0, op);
    if ((okf === null)) {
      return [null, fv];
    } else {
      return [true, xaireMkIntTyped(xaireF64ToBits32(fv), "i32")];
    }
  })() : ((al_equal(mty, "ptr") &&
    (al_equal(sty, "i64") || al_truthy(xaireTagHeadP(v0, sym("xaire-i64"))))) ? (() => {
    const [oki, iv] = xaireReqInt(v0, op);
    if ((oki === null)) {
      return [null, iv];
    } else {
      return [true, xaireMkPtr(iv)];
    }
  })() : ((al_equal(mty, "i64") &&
    (al_equal(sty, "ptr") || al_truthy(xaireTagHeadP(v0, sym("xaire-ptr"))))) ? (() => {
    const [oki, iv] = xaireReqInt(v0, op);
    if ((oki === null)) {
      return [null, iv];
    } else {
      return [true, xaireMkI64(iv)];
    }
  })() : ((al_equal(mty, "i64") && (al_equal(sty, "val") || (!al_truthy(xaireRawP(v0))))) ? (() => {
    const [okd, dv] = xaireDeref(v0, dgen);
    if ((okd === null)) {
      return [null, dv];
    } else {
      return [true, xaireMkI64(xaireValToWord64(dv))];
    }
  })() : ((al_equal(mty, "val") &&
    (al_equal(sty, "i64") ||
      al_truthy(xaireTagHeadP(v0, sym("xaire-i64"))) ||
      al_truthy(xaireTagHeadP(v0, sym("xaire-ptr"))))) ? (() => {
    const [oki, iv] = xaireReqInt(v0, op);
    if ((oki === null)) {
      return [null, iv];
    } else {
      return [true, xaireWord64ToVal(xaireUwrap(iv, 64n))];
    }
  })() : [true, v0]))))))));
            if ((okr === null)) {
              return [null, res];
            } else {
              const [ok2, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            }
          }
        }
      }
      case sym("l.val.bits"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "l.val.bits expects 1 operand"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [okd, dv] = xaireDeref(nth(0n, vals), dgen);
            if ((okd === null)) {
              return [null, dv];
            } else {
              const w64 = ((al_truthy(xaireTagHeadP(dv, sym("xaire-href"))) ||
                al_truthy(xaireTagHeadP(dv, sym("xaire-ptr"))) ||
                al_truthy(xaireTagHeadP(dv, sym("xaire-i64"))) ||
                al_truthy(xaireTagHeadP(dv, sym("xaire-f64"))) ||
                al_truthy(xaireTagHeadP(dv, sym("xaire-b1"))) ||
                (dv === null) ||
                al_eq(dv, true) ||
                al_truthy(xaireFixnumP(dv))) ? xaireValToWord64(dv) : (numberp(dv) ? ((xaireStrHash56(("B:" + al_str(dv))) * 8n) + 6n) : (symbolp(dv) ? ((xaireStrHash56(("S:" + symbolToString(dv))) * 8n) + 3n) : (stringp(dv) ? ((xaireStrHash56(("T:" + dv)) * 8n) + 2n) : (al_truthy(xaireTagHeadP(dv, sym("xaire-clo"))) ? ((xaireStrHash56(("C:" + formatSexp(dv))) * 8n) + 4n) : (al_truthy(xaireTagHeadP(dv, sym("xaire-hamt-fallback"))) ? 341n : (f64p(dv) ? ((xaireStrHash56(("F:" + al_str(xaireF64ToBits(dv)))) * 8n) + 5n) : ((pairp(dv) && (!al_truthy(xaireRawP(dv))) && (!al_truthy(xaireSpecialValP(dv)))) ? ((xaireStrHash56(("P:" + xaireFormatVal(dv))) * 8n) + 1n) : (() => {
                const [okt, tg] = xaireValTag(dv, dgen, mem);
                if ((al_truthy(okt) && numberp(tg) && (tg >= 1n) && (tg <= 6n))) {
                  return ((xaireStrHash56(("V:" + xaireFormatVal(dv))) * 8n) + tg);
                } else {
                  return 0n;
                }
              })()))))))));
              const [ok2, nenv] = xaireBindDstsLoop(dsts, [xaireMkI64(w64)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            }
          }
        }
      }
      case sym("l.fix.word"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "l.fix.word expects 1 operand"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [oki, w] = xaireReqInt(nth(0n, vals), op);
            if ((oki === null)) {
              return [null, w];
            } else {
              const [ok2, nenv] = xaireBindDstsLoop(dsts, [xaireFixWordToVal(w)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            }
          }
        }
      }
      case sym("l.fadd"):
      case sym("l.fsub"):
      case sym("l.fmul"):
      case sym("l.fdiv"):
      case sym("l.fsqrt"):
      case sym("l.ffloor"):
      case sym("l.fceil"):
      case sym("l.ftrunc"):
      case sym("l.fma"):
      case sym("l.fmsub"):
      case sym("l.fmin"):
      case sym("l.fmax"):
      case sym("l.cvt.i64.f64"):
      case sym("l.cvt.f64.i64"):
      case sym("l.cvt.f32.f64"):
      case sym("l.cvt.f64.f32"):
      case sym("l.f16.widen"):
      case sym("l.f16.narrow"):
      {
        const d0ty = (pairp(dsts) ? nth(1n, head(dsts)) : "f64");
        const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
        if ((ok === null)) {
          return [null, vals];
        } else {
          const [ok3, res] = xaireEvalLFloat(op, vals, d0ty);
          if ((ok3 === null)) {
            return [null, res];
          } else {
            const [ok4, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
            if ((ok4 === null)) {
              return [null, nenv];
            } else {
              return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
            }
          }
        }
      }
      default:
      {
        return [null, [sym("trap"), "user", ("unsupported instruction: " + op)]];
      }
    }
  })());
}

/** AIR-L float compare, cycle counter, closure self, CPU feature probe and raw pointer/word conversions. */
// local
/** @param {XaaeAnyList} inst @param {XaaeState} st @caps (!io !try) */
function xaireExecLWord(inst, st) {
  return xaireWithInstCtx((() => {
    switch (head(inst)) {
      case sym("l.fcmp"):
      {
        const hasP = (pairp(args) && al_eq(head(head(args)), sym("imm-sym")));
        const pred = (al_truthy(hasP) ? nth(1n, head(args)) : "eq");
        const rem = (al_truthy(hasP) ? tail(args) : args);
        if ((xaireListLen(rem) < 2n)) {
          return [null, [sym("trap"), "arity", "l.fcmp expects 2 float args"]];
        } else {
          const [ok, vals] = xaireEvalOps(rem, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [ok1, fa] = xaireReqF64(nth(0n, vals), op);
            if ((ok1 === null)) {
              return [null, fa];
            } else {
              const [ok2, fb] = xaireReqF64(nth(1n, vals), op);
              if ((ok2 === null)) {
                return [null, fb];
              } else {
                const res = xaireMkB1(xaireFcmp(pred, fa, fb));
                const [ok3, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                if ((ok3 === null)) {
                  return [null, nenv];
                } else {
                  return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                }
              }
            }
          }
        }
      }
      case sym("l.cycles"):
      {
        const [ok2, nenv] = xaireBindDstsLoop(dsts, [xaireMkI64(xaireStCyc(st))], env, facts, chkf, dgen, mem, al_at(fn, 1n));
        if ((ok2 === null)) {
          return [null, nenv];
        } else {
          return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
        }
      }
      case sym("l.clo.self"):
      {
        const cclo = xaireStCurClo(st);
        if ((cclo === null)) {
          return [null, [sym("trap"), "type", "l.clo.self called outside closure invocation"]];
        } else {
          const [ok2, nenv] = xaireBindDstsLoop(dsts, [cclo], env, facts, chkf, dgen, mem, al_at(fn, 1n));
          if ((ok2 === null)) {
            return [null, nenv];
          } else {
            return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
          }
        }
      }
      case sym("l.cpu.has"):
      {
        if (((xaireListLen(args) < 1n) || (nth(1n, nth(0n, args)) === null))) {
          return [null, [sym("trap"), "arity", "l.cpu.has expects feature name"]];
        } else {
          const feat = nth(1n, nth(0n, args));
          const [ok2, nenv] = xaireBindDstsLoop(dsts, [xaireMkB1(xaireCpuHasP(feat))], env, facts, chkf, dgen, mem, al_at(fn, 1n));
          if ((ok2 === null)) {
            return [null, nenv];
          } else {
            return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
          }
        }
      }
      case sym("l.ptr.to.i64"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "l.ptr.to.i64 expects 1 operand"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [oki, iv] = xaireReqInt(nth(0n, vals), op);
            if ((oki === null)) {
              return [null, iv];
            } else {
              const [ok2, nenv] = xaireBindDstsLoop(dsts, [xaireMkI64(iv)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            }
          }
        }
      }
      case sym("l.i64.to.ptr"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "l.i64.to.ptr expects 1 operand"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [oki, iv] = xaireReqInt(nth(0n, vals), op);
            if ((oki === null)) {
              return [null, iv];
            } else {
              const [ok2, nenv] = xaireBindDstsLoop(dsts, [xaireMkPtr(iv)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            }
          }
        }
      }
      case sym("l.ptr.add"):
      {
        if ((xaireListLen(args) < 2n)) {
          return [null, [sym("trap"), "arity", "l.ptr.add expects 2 operands"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [okb, b] = xaireReqInt(nth(0n, vals), op);
            if ((okb === null)) {
              return [null, b];
            } else {
              const [oko, off] = xaireReqInt(nth(1n, vals), op);
              if ((oko === null)) {
                return [null, off];
              } else {
                const [ok2, nenv] = xaireBindDstsLoop(dsts, [xaireMkPtr((b + off))], env, facts, chkf, dgen, mem, al_at(fn, 1n));
                if ((ok2 === null)) {
                  return [null, nenv];
                } else {
                  return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
                }
              }
            }
          }
        }
      }
      case sym("l.val.from.i64"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "l.val.from.i64 expects 1 operand"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [oki, w] = xaireReqInt(nth(0n, vals), op);
            if ((oki === null)) {
              return [null, w];
            } else {
              const [ok2, nenv] = xaireBindDstsLoop(
    dsts,
    [xaireWord64ToVal(xaireUwrap(w, 64n))],
    env,
    facts,
    chkf,
    dgen,
    mem,
    al_at(fn, 1n)
  );
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
              }
            }
          }
        }
      }
      default:
      {
        return [null, [sym("trap"), "user", ("unsupported instruction: " + op)]];
      }
    }
  })());
}

/**
 * AIR-L heap pointer/limit and frame pointer access, symbol addresses, `l.alloca`, icache flush,
 * fences and the trapping `l.sys`.
 */
// local
/** @param {XaaeAnyList} inst @param {XaaeState} st @caps (!io !try) */
function xaireExecLRt(inst, st) {
  return xaireWithInstCtx((() => {
    switch (head(inst)) {
      case sym("l.hp.get"):
      {
        const [ok2, nenv] = xaireBindDstsLoop(dsts, [xaireMkI64(xaireStHp(st))], env, facts, chkf, dgen, mem, al_at(fn, 1n));
        if ((ok2 === null)) {
          return [null, nenv];
        } else {
          return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
        }
      }
      case sym("l.hp.set"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "l.hp.set expects 1 operand"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [oki, nhp] = xaireReqInt(nth(0n, vals), op);
            if ((oki === null)) {
              return [null, nhp];
            } else {
              return [true, xaireStWithMem(
                st,
                al_wrap((pc + 1n)),
                env,
                xaireStAgen(st),
                mem,
                xaireUwrap(nhp, 64n),
                xaireStTc(st),
                1n,
                xaireStAsize(st)
              )];
            }
          }
        }
      }
      case sym("l.hl.get"):
      {
        const tc = xaireStTc(st);
        const hl0 = (tc.get(-1n) ?? null);
        const hl = (
          numberp(hl0)
            ? hl0
            : (() => {
              const ne = (tc.get(24n) ?? null);
              if (numberp(ne)) {
                return ne;
              } else {
                return 268500992n;
              }
            })()
        );
        const [ok2, nenv] = xaireBindDstsLoop(dsts, [xaireMkI64(hl)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
        if ((ok2 === null)) {
          return [null, nenv];
        } else {
          return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
        }
      }
      case sym("l.hl.set"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "l.hl.set expects 1 operand"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [oki, nhl] = xaireReqInt(nth(0n, vals), op);
            if ((oki === null)) {
              return [null, nhl];
            } else {
              const ntc = mapPut(xaireStTc(st), -1n, xaireUwrap(nhl, 64n));
              return [true, xaireStWithMem(
                st,
                al_wrap((pc + 1n)),
                env,
                xaireStAgen(st),
                mem,
                xaireStHp(st),
                ntc,
                1n,
                xaireStAsize(st)
              )];
            }
          }
        }
      }
      case sym("l.fp.get"):
      {
        const fp = (140737488355328n - ((1n + xaireStCfid(st)) * 64n));
        const [ok2, nenv] = xaireBindDstsLoop(dsts, [xaireMkI64(fp)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
        if ((ok2 === null)) {
          return [null, nenv];
        } else {
          return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
        }
      }
      case sym("l.sym.addr"):
      {
        if (((xaireListLen(args) < 1n) ||
          (!(al_eq(head(nth(0n, args)), sym("imm-sym")))) ||
          (!(stringp(nth(1n, nth(0n, args))))))) {
          return [null, [sym("trap"), "arity", "l.sym.addr expects (sym LABEL)"]];
        } else {
          const sname = nth(1n, nth(0n, args));
          const addr = (4194304n + (xaireStrHash56(("SYM:" + sname)) * 8n));
          const [ok2, nenv] = xaireBindDstsLoop(dsts, [xaireMkI64(addr)], env, facts, chkf, dgen, mem, al_at(fn, 1n));
          if ((ok2 === null)) {
            return [null, nenv];
          } else {
            return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), nenv)];
          }
        }
      }
      case sym("l.alloca"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "l.alloca expects 1 operand"]];
        } else {
          const a0 = nth(0n, args);
          if ((!(al_eq(head(a0), sym("imm-i"))))) {
            return [null, [sym("trap"), "type", "l.alloca expects immediate integer size"]];
          } else {
            const sz = nth(1n, a0);
            if (((!numberp(sz)) || f64p(sz) || (sz < 1n) || (sz > 65536n))) {
              return [null, [sym("trap"), "bounds", "l.alloca size must be in 1..65536"]];
            } else if (((xaireStFuel(st) - 1n) < 0n)) {
              return [null, [sym("trap"), "fuel", "l.alloca fuel limit exhausted"]];
            } else {
              const asz = (al_div((sz + 15n), 16n) * 16n);
              const tc = xaireStTc(st);
              const base = al_map_get_or(tc, -2n, 536870912n);
              const nsp = (base + asz);
              const m1 = xaireZeroMemLoop(mem, base, 0n, asz);
              const ntc = mapPut(tc, -2n, nsp);
              const res = xaireMkPtr(base);
              const [ok2, nenv] = xaireBindDstsLoop(dsts, [res], env, facts, chkf, dgen, m1, al_at(fn, 1n));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, xaireStWithMem(
                  st,
                  al_wrap((pc + 1n)),
                  nenv,
                  xaireStAgen(st),
                  m1,
                  xaireStHp(st),
                  ntc,
                  1n,
                  xaireStAsize(st)
                )];
              }
            }
          }
        }
      }
      case sym("l.icache.flush"):
      {
        if ((xaireListLen(args) < 2n)) {
          return [null, [sym("trap"), "arity", "l.icache.flush expects 2 operands"]];
        } else {
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            const [ok0, _b] = xaireReqInt(nth(0n, vals), op);
            if ((ok0 === null)) {
              return [null, _b];
            } else {
              const [ok1, _l] = xaireReqInt(nth(1n, vals), op);
              if ((ok1 === null)) {
                return [null, _l];
              } else {
                return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), env)];
              }
            }
          }
        }
      }
      case sym("l.fence"):
      case sym("l.spin-hint"):
      {
        return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), env)];
      }
      case sym("l.sys"):
      {
        const sname = ((pairp(args) && stringp(nth(1n, nth(0n, args)))) ? nth(1n, nth(0n, args)) : "");
        return [null, [sym("trap"), "cap", ("l.sys syscall not permitted in interpreter: " + sname)]];
      }
      default:
      {
        return [null, [sym("trap"), "user", ("unsupported instruction: " + op)]];
      }
    }
  })());
}

/**
 * Main instruction dispatcher: routes one AIR-H or AIR-L non-terminator instruction to its opcode-group
 * handler, returning updated state or a trap (unknown opcodes trap as `user`).
 */
// local
/** @param {XaaeAnyList} inst @param {XaaeState} st @caps (!io !try) */
function xaireExecInst(inst, st) {
  switch (head(inst)) {
    case sym("h.const"):
    case sym("h.null?"):
    case sym("h.is"):
    case sym("h.check"):
    case sym("h.refine"):
    {
      return xaireExecHPred(inst, st);
    }
    case sym("h.add"):
    case sym("h.sub"):
    case sym("h.mul"):
    case sym("h.div"):
    case sym("h.mod"):
    case sym("h.fx.add"):
    case sym("h.fx.sub"):
    case sym("h.fx.mul"):
    case sym("h.fx.div"):
    case sym("h.fx.mod"):
    case sym("h.fx.and"):
    case sym("h.fx.or"):
    case sym("h.fx.xor"):
    case sym("h.fx.shl"):
    case sym("h.fx.shr"):
    case sym("h.lt"):
    case sym("h.le"):
    case sym("h.gt"):
    case sym("h.ge"):
    case sym("h.num.eq"):
    case sym("h.fx.eq"):
    case sym("h.fx.lt"):
    case sym("h.fx.le"):
    case sym("h.fx.gt"):
    case sym("h.fx.ge"):
    case sym("h.eq"):
    case sym("h.ne"):
    case sym("h.equal"):
    case sym("h.f64.box"):
    case sym("h.f64.unbox"):
    case sym("h.cons"):
    case sym("h.car"):
    case sym("h.cdr"):
    {
      return xaireExecHArith(inst, st);
    }
    case sym("h.vec.new"):
    case sym("h.vec.len"):
    case sym("h.vec.ref"):
    {
      return xaireExecHVec(inst, st);
    }
    case sym("h.vec.set"):
    case sym("h.vec.set.reuse"):
    case sym("h.str.len"):
    case sym("h.str.byte"):
    case sym("h.str.cat"):
    {
      return xaireExecHVecSetStr(inst, st);
    }
    case sym("h.map.get"):
    case sym("h.map.put"):
    case sym("h.map.put.reuse"):
    case sym("h.rev.reuse"):
    case sym("h.struct.new"):
    case sym("h.struct.get"):
    case sym("h.clo.new"):
    {
      return xaireExecHMapStruct(inst, st);
    }
    case sym("h.catch.enter"):
    case sym("h.catch.exit"):
    case sym("h.arena.enter"):
    case sym("h.arena.exit"):
    case sym("h.fuel"):
    {
      return xaireExecHRegion(inst, st);
    }
    case sym("h.case"):
    case sym("call"):
    case sym("call.u"):
    case sym("call.clo"):
    case sym("call.ext"):
    case sym("call.ext.raw"):
    case sym("call.rt"):
    case sym("h.mv.call"):
    {
      return xaireExecHCalls(inst, st);
    }
    case sym("l.add"):
    case sym("l.sub"):
    case sym("l.mul"):
    case sym("l.and"):
    case sym("l.or"):
    case sym("l.xor"):
    case sym("l.shl"):
    case sym("l.shr"):
    case sym("l.sar"):
    case sym("l.sdiv"):
    case sym("l.udiv"):
    case sym("l.srem"):
    case sym("l.urem"):
    case sym("l.mulh"):
    case sym("l.umulh"):
    case sym("l.rotr32"):
    case sym("l.add.ovf"):
    case sym("l.sub.ovf"):
    case sym("l.mul.ovf"):
    case sym("l.add.c"):
    case sym("l.sub.c"):
    case sym("l.not"):
    case sym("l.neg"):
    case sym("l.popcnt"):
    case sym("l.clz"):
    case sym("l.ctz"):
    case sym("l.bswap"):
    case sym("l.eq"):
    case sym("l.ne"):
    case sym("l.lt"):
    case sym("l.le"):
    case sym("l.gt"):
    case sym("l.ge"):
    case sym("l.ult"):
    case sym("l.ule"):
    case sym("l.ugt"):
    case sym("l.uge"):
    case sym("l.select"):
    case sym("l.zext"):
    case sym("l.sext"):
    case sym("l.trunc"):
    {
      return xaireExecLInt(inst, st);
    }
    case sym("l.bitcast"):
    case sym("l.val.bits"):
    case sym("l.fix.word"):
    case sym("l.fadd"):
    case sym("l.fsub"):
    case sym("l.fmul"):
    case sym("l.fdiv"):
    case sym("l.fsqrt"):
    case sym("l.ffloor"):
    case sym("l.fceil"):
    case sym("l.ftrunc"):
    case sym("l.fma"):
    case sym("l.fmsub"):
    case sym("l.fmin"):
    case sym("l.fmax"):
    case sym("l.cvt.i64.f64"):
    case sym("l.cvt.f64.i64"):
    case sym("l.cvt.f32.f64"):
    case sym("l.cvt.f64.f32"):
    case sym("l.f16.widen"):
    case sym("l.f16.narrow"):
    {
      return xaireExecLConv(inst, st);
    }
    case sym("l.fcmp"):
    case sym("l.cycles"):
    case sym("l.clo.self"):
    case sym("l.cpu.has"):
    case sym("l.ptr.to.i64"):
    case sym("l.i64.to.ptr"):
    case sym("l.ptr.add"):
    case sym("l.val.from.i64"):
    {
      return xaireExecLWord(inst, st);
    }
    case sym("l.hp.get"):
    case sym("l.hp.set"):
    case sym("l.hl.get"):
    case sym("l.hl.set"):
    case sym("l.fp.get"):
    case sym("l.sym.addr"):
    case sym("l.alloca"):
    case sym("l.icache.flush"):
    case sym("l.fence"):
    case sym("l.spin-hint"):
    case sym("l.sys"):
    {
      return xaireExecLRt(inst, st);
    }
    case sym("l.alloc"):
    case sym("l.alloc.fill"):
    case sym("l.tag"):
    case sym("l.addr"):
    case sym("l.load"):
    case sym("l.load.imm"):
    case sym("l.load.vol"):
    case sym("l.store"):
    case sym("l.store.vol"):
    case sym("l.loadx"):
    case sym("l.storex"):
    case sym("l.store.wb"):
    case sym("l.memcpy"):
    case sym("l.memset"):
    case sym("l.tc.load"):
    case sym("l.tc.store"):
    case sym("l.load.acq"):
    case sym("l.load.sc"):
    case sym("l.store.rel"):
    case sym("l.store.sc"):
    case sym("l.cas"):
    case sym("l.xchg"):
    case sym("l.xadd"):
    {
      return xaireEvalLMem(inst, st);
    }
    case sym("v.load"):
    case sym("v.store"):
    case sym("v.add"):
    case sym("v.sub"):
    case sym("v.mul"):
    case sym("v.div"):
    case sym("v.sqrt"):
    case sym("v.min"):
    case sym("v.max"):
    case sym("v.fma"):
    case sym("v.sdot"):
    case sym("v.f16.widen"):
    case sym("v.f16.narrow"):
    case sym("v.broadcast"):
    case sym("v.cmpeq"):
    case sym("v.cmpgt"):
    case sym("v.movemask"):
    case sym("v.reduce"):
    case sym("v.or"):
    case sym("v.and"):
    case sym("v.xor"):
    case sym("v.widen"):
    case sym("v.extract"):
    case sym("v.zeroupper"):
    {
      return xaireEvalSimd(inst, st);
    }
    default:
    {
      return [null, [sym("trap"), "user", ("unsupported instruction: " + nth(2n, inst))]];
    }
  }
}

/** Truncates excess multi-value results or pads missing slots with `nil` to match an exact target arity. */
/** @param {XaaeAnyList} xs @param {bigint} n @param {XaaeAnyList} acc @returns {XaaeAnyList} */
function xaireFitMvVals(xs, n, acc) {
  if ((n <= 0n)) {
    return reverse(acc);
  } else if ((xs === null)) {
    return xaireFitMvVals(null, (n - 1n), cons(null, acc));
  } else {
    return xaireFitMvVals(tail(xs), (n - 1n), cons(head(xs), acc));
  }
}

/** Pops any arenas owned by a returning call frame and marks their generations dead in `dead-gens`. */
/** @param {XaaeArenaStack} astk @param {XaaeGenSet} dgen @param {bigint} cfid @returns {[XaaeArenaStack, XaaeGenSet]} */
function xaireDropArenasForFrame(astk, dgen, cfid) {
  if ((pairp(astk) && (tail(head(astk)) === cfid))) {
    return xaireDropArenasForFrame(tail(astk), mapPut(dgen, head(head(astk)), true), cfid);
  } else {
    return cons(astk, dgen);
  }
}

/** Resolves a `catch-result-count` attribute (literal count, prior `call`, `handler`, or `join`) for exact MV propagation. */
/** @param {XaaeAnyList} attrs @param {XaaeAnyList} args @param {XaaeEnvMap} env */
function xaireResultCountAttr(attrs, args, env) {
  if ((attrs === null)) {
    return null;
  } else {
    const a = head(attrs);
    if (al_equal(head(a), "catch-result-count")) {
      const v = nth(1n, a);
      if ((numberp(v) && (!f64p(v)) && (v >= 0n) && (v <= 8n))) {
        return v;
      } else if ((al_equal(v, "call") && pairp(args) && al_eq(head(head(args)), sym("var")))) {
        return xaireReadResultCount(env, sym("xaire-call-results"), nth(1n, head(args)));
      } else if ((pairp(v) && pairp(tail(v)) && stringp(nth(1n, v)))) {
        if (al_equal(head(v), "handler")) {
          return xaireReadResultCount(env, sym("xaire-catch-results"), nth(1n, v));
        } else if (al_equal(head(v), "join")) {
          return xaireReadResultCount(env, sym("xaire-join-results"), nth(1n, v));
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else {
      return xaireResultCountAttr(tail(attrs), args, env);
    }
  }
}

/** Slices a returned value list down to the dynamic result count when fewer values were produced than static slots. */
/** @param {XaaeAnyList} vals @param {unknown} count @returns {XaaeAnyList} */
function xaireTakeResultCount(vals, count) {
  const n = xaireListLen(vals);
  if (((count === null) || (count >= n))) {
    return vals;
  } else {
    return xaireFitMvVals(vals, count, null);
  }
}

/** Reads a `catch-result-handler` attribute on `ret` to forward the dynamic MV count delivered to that catch handler. */
/** @param {XaaeAnyList} attrs @param {XaaeEnvMap} env */
function xaireRetResultCount(attrs, env) {
  if ((attrs === null)) {
    return null;
  } else {
    const a = head(attrs);
    if (al_equal(head(a), "catch-result-handler")) {
      const handler = nth(1n, a);
      if (stringp(handler)) {
        return xaireReadResultCount(env, sym("xaire-catch-results"), handler);
      } else {
        return null;
      }
    } else {
      return xaireRetResultCount(tail(attrs), env);
    }
  }
}

/**
 * Binds the terminator operands and interpreter state fields shared by `xaire-exec-term` and
 * its extracted terminator handlers (expects `term` and `st` in scope).
 */
// macro
function xaireWithTermCtx(...body) {
  return [sym("let*"), [[sym("op"), [sym("nth"), 1n, sym("term")]], [sym("args"), [sym("nth"), 2n, sym("term")]], [sym("fn"), [sym("xaire-st-fn"), sym("st")]], [sym("env"), [sym("xaire-st-env"), sym("st")]], [sym("vt"), [sym("at"), sym("fn"), 6n]], [sym("dgen"), [sym("xaire-st-dgen"), sym("st")]], [sym("mem"), [sym("xaire-st-mem"), sym("st")]], [sym("chkf"), [sym("xaire-st-chkf"), sym("st")]], [sym("mdata"), [sym("xaire-st-data"), sym("st")]], [sym("fmap"), [sym("xaire-st-fmap"), sym("st")]]], ...body];
}

/**
 * `ret` terminator: forwards dynamic MV counts, applies frame return guards and resumes the
 * caller frame (dropping its catches and arenas) or finishes the program.
 */
// local
/** @param {XaaeAnyList} term @param {XaaeState} st @caps (!io !try) */
function xaireTermRet(term, st) {
  return xaireWithTermCtx((() => {
    const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
    if ((ok === null)) {
      return [null, vals];
    } else {
      const attrs = nth(3n, term);
      const count = al_or(xaireResultCountAttr(attrs, args, env), () => xaireRetResultCount(attrs, env));
      const rvals = xaireTakeResultCount(vals, count);
      const cstk = xaireStCstk(st);
      if ((cstk === null)) {
        return [null, cons(sym("done"), xaireReifyMemList(rvals, mem, dgen, null))];
      } else {
        const fr = head(cstk);
        const rgs = nth(8n, fr);
        if ((al_eq(head(fr), sym("try-frame")) || al_eq(head(fr), sym("fold-frame")))) {
          return xaireReturnRvals(rvals, null, true, st);
        } else {
          const [okrg, rvals1] = xaireApplyFrameRgs(rgs, rvals, dgen, mem);
          if ((okrg === null)) {
            return [null, rvals1];
          } else if (al_eq(head(fr), sym("root-rg"))) {
            return [null, cons(sym("done"), xaireReifyMemList(rvals1, mem, dgen, null))];
          } else {
            const rfn = nth(0n, fr);
            const rblk = nth(1n, fr);
            const rpc = nth(2n, fr);
            const renv = nth(3n, fr);
            const rdsts = nth(4n, fr);
            const rfid = nth(5n, fr);
            const rclo = nth(6n, fr);
            const nkstk = xaireDropCatchesForFrame(xaireStKstk(st), rfid);
            const ad = xaireDropArenasForFrame(xaireStAstk(st), dgen, xaireStCfid(st));
            const nastk = head(ad);
            const ndgen = tail(ad);
            const rins = al_vec_ref(al_at(rblk, 3n), al_wrap((rpc - 1n)));
            const rfacts = nth(4n, rins);
            const [ok2, nenv] = (
    (rdsts === null)
      ? [true, renv]
      : xaireBindDstsLoop(
        rdsts,
        (al_truthy(nth(7n, fr)) ? xaireFitMvVals(rvals1, xaireListLen(rdsts), null) : rvals1),
        xaireSaveCallResultCount(rdsts, rvals1, renv),
        rfacts,
        chkf,
        ndgen,
        mem,
        al_at(rfn, 1n)
      )
  );
            if ((ok2 === null)) {
              return [null, nenv];
            } else {
              return [true, [
                rfn,
                rblk,
                rpc,
                nenv,
                tail(cstk),
                nkstk,
                nastk,
                al_vec_ref(st, 7n),
                ndgen,
                al_vec_ref(st, 9n),
                mem,
                al_vec_ref(st, 11n),
                al_vec_ref(st, 12n),
                (al_vec_ref(st, 13n) - 1n),
                (al_vec_ref(st, 14n) + 1n),
                mdata,
                fmap,
                chkf,
                al_vec_ref(st, 18n),
                rfid,
                al_vec_ref(st, 20n),
                rclo
              ]];
            }
          }
        }
      }
    }
  })());
}

/**
 * `tailcall.rt` terminator: rejects tail calls inside active catch/arena regions, then
 * dispatches to a defined fn, closure helper or runtime routine in tail position.
 */
// local
/** @param {XaaeAnyList} term @param {XaaeState} st @caps (!io !try) */
function xaireTermTailcallRt(term, st) {
  return xaireWithTermCtx((
    ((xaireListLen(args) < 1n) || (nth(1n, nth(0n, args)) === null))
      ? [null, [sym("trap"), "arity", "tailcall.rt expects runtime fn"]]
      : (() => {
        const cfid = xaireStCfid(st);
        const kstk = xaireStKstk(st);
        const astk = xaireStAstk(st);
        const rg = xaireTermRetguard(nth(3n, term));
        if (((pairp(kstk) && (nth(0n, head(kstk)) === cfid)) ||
          (pairp(astk) && (tail(head(astk)) === cfid)))) {
          return [null, [sym("trap"), "user", "tailcall.rt illegal inside active catch or arena region"]];
        } else {
          const rname = nth(1n, nth(0n, args));
          const cfn = (fmap.get(nth(1n, nth(0n, args))) ?? null);
          const st1 = xairePushTailRg(rg, st);
          const [ok, vals] = xaireEvalOps(tail(args), env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else if ((!(cfn === null))) {
            return xaireExecCall(cfn, vals, null, true, st1);
          } else if (al_equal(rname, "rt_b_funcall")) {
            if ((xaireListLen(vals) < 1n)) {
              return [null, [sym("trap"), "arity", "rt_b_funcall expects closure"]];
            } else {
              return xaireExecCloCall(head(vals), tail(vals), null, true, st1);
            }
          } else if (al_equal(rname, "rt_b_apply")) {
            if ((xaireListLen(vals) < 2n)) {
              return [null, [sym("trap"), "arity", "rt_b_apply expects closure and args"]];
            } else {
              const [oka, fargs] = xaireFlattenApplyArgs(tail(vals), dgen, mem, null);
              if ((oka === null)) {
                return [null, fargs];
              } else {
                return xaireExecCloCall(head(vals), fargs, null, true, st1);
              }
            }
          } else if (al_equal(rname, "rt_b_write_stdout")) {
            return xaireExecWriteStdout(vals, null, true, st1);
          } else if (al_equal(rname, "rt_b_xa_try")) {
            return xaireExecXaTry(vals, null, true, st1);
          } else if (al_equal(rname, "rt_b_map_fold")) {
            return xaireExecMapFold(vals, null, true, st1);
          } else if (al_equal(rname, "rt_b_force")) {
            return xaireExecForce(vals, null, true, st1);
          } else if ((al_equal(rname, "rt_b_vec_set") ||
            al_equal(rname, "rt_fbip_vec_set") ||
            al_equal(rname, "rt_b_put"))) {
            return xaireExecVecSetOrPut(rname, vals, null, true, st1);
          } else {
            const [okr, rvals] = xaireCallRt(rname, vals, st1);
            if ((okr === null)) {
              return [null, rvals];
            } else {
              return xaireReturnRvals(rvals, null, true, st1);
            }
          }
        }
      })()
  ));
}

/**
 * `h.catch-ret` terminator: unwinds calls and arenas to the innermost catch frame, evacuates
 * the values and enters its handler block with exact MV binding.
 */
// local
/** @param {XaaeAnyList} term @param {XaaeState} st @caps (!io !try) */
function xaireTermCatchRet(term, st) {
  return xaireWithTermCtx((
    (xaireStKstk(st) === null)
      ? [null, [sym("trap"), "user", "h.catch-ret with no active catch frame"]]
      : (() => {
        const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
        if ((ok === null)) {
          return [null, vals];
        } else {
          const rvals = xaireTakeResultCount(vals, xaireResultCountAttr(nth(3n, term), args, env));
          const cf = head(xaireStKstk(st));
          const nkstk = tail(xaireStKstk(st));
          const targetFid = nth(0n, cf);
          const targetFn = nth(1n, cf);
          const hname = nth(2n, cf);
          const senv = nth(3n, cf);
          const sadepth = nth(4n, cf);
          const extra = nth(5n, cf);
          const sclo = nth(6n, cf);
          const ncstk = xaireUnwindCstkTo(xaireStCstk(st), targetFid);
          const outerAstk = xaireUnwindArenasTo(xaireStAstk(st), sadepth, dgen);
          const nastk = head(outerAstk);
          const ndgen = tail(outerAstk);
          const outerGen = ((nastk === null) ? 0n : head(head(nastk)));
          const evst = [mem, xaireStHp(st), xaireStAgen(st), xaireStAsize(st)];
          const [oke, eres] = xaireEvacuateList(rvals, dgen, outerGen, evst, null);
          if ((oke === null)) {
            return [null, eres];
          } else {
            const evacVals = head(eres);
            const nev = tail(eres);
            const nmem = nth(0n, nev);
            const nhp = nth(1n, nev);
            const nagen = nth(2n, nev);
            const nasize = nth(3n, nev);
            const hblk = ((al_at(targetFn, 4n)).get(hname) ?? null);
            if ((hblk === null)) {
              return [null, [sym("trap"), "user", ("catch handler block not found: " + hname)]];
            } else {
              const hparams = al_at(hblk, 2n);
              const np = xaireListLen(hparams);
              const nv = xaireListLen(evacVals);
              const ne = xaireListLen(extra);
              const cand = ((np === 0n) ? null : (((ne > 0n) && (np === nv)) ? evacVals : ((ne > 0n) ? xaireAppend(extra, evacVals) : evacVals)));
              const bindVals = ((np === 0n) ? null : xaireFitMvVals(cand, np, null));
              const henv = xaireSaveResultCount(senv, sym("xaire-catch-results"), hname, nv);
              const [ok2, nenv] = xaireBindParamsLoop(hparams, bindVals, henv, chkf, ndgen, nmem, (al_at(targetFn, 1n) + ":" + hname));
              if ((ok2 === null)) {
                return [null, nenv];
              } else {
                return [true, [
                  targetFn,
                  hblk,
                  0n,
                  nenv,
                  ncstk,
                  nkstk,
                  nastk,
                  al_vec_ref(st, 7n),
                  ndgen,
                  nagen,
                  nmem,
                  nhp,
                  al_vec_ref(st, 12n),
                  (al_vec_ref(st, 13n) - 1n),
                  (al_vec_ref(st, 14n) + 1n),
                  mdata,
                  fmap,
                  chkf,
                  al_vec_ref(st, 18n),
                  targetFid,
                  nasize,
                  sclo
                ]];
              }
            }
          }
        }
      })()
  ));
}

/**
 * Main terminator dispatcher for `jump`, `br`, `switch`, `tailcall`/`tailcall.clo`, `trap`, `h.case` and
 * `unreachable`, routing `ret`, `tailcall.rt` and `h.catch-ret` to their `xaire-term-*` handlers.
 */
// local
/** @param {XaaeAnyList} term @param {XaaeState} st @caps (!io !try) */
function xaireExecTerm(term, st) {
  return xaireWithTermCtx((() => {
    switch (head(term)) {
      case sym("jump"):
      {
        if (((xaireListLen(args) < 1n) || (!(al_eq(head(nth(0n, args)), sym("blk-ref")))))) {
          return [null, [sym("trap"), "arity", "jump expects block ref"]];
        } else {
          const bref = nth(0n, args);
          const bname = nth(1n, bref);
          const bargs = nth(2n, bref);
          const attrs = nth(3n, term);
          const count = ((attrs === null) ? null : xaireResultCountAttr(attrs, bargs, env));
          const nst = (
            ((count === null) && (xaireReadResultCount(env, sym("xaire-join-results"), bname) === null))
              ? st
              : xaireStWithPc(
                st,
                fn,
                xaireStBlk(st),
                xaireStPc(st),
                xaireSaveResultCount(env, sym("xaire-join-results"), bname, count)
              )
          );
          return xaireJumpToBlk(nst, fn, bname, bargs);
        }
      }
      case sym("br"):
      {
        if ((xaireListLen(args) < 3n)) {
          return [null, [sym("trap"), "arity", "br expects cond and 2 targets"]];
        } else {
          const [ok, cnd] = xaireEvalOp(nth(0n, args), env, mdata, vt);
          if ((ok === null)) {
            return [null, cnd];
          } else {
            const bref = (al_truthy(xaireB1TrueP(cnd)) ? nth(1n, args) : nth(2n, args));
            return xaireJumpToBlk(st, fn, nth(1n, bref), nth(2n, bref));
          }
        }
      }
      case sym("switch"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "switch expects scrutinee"]];
        } else {
          const [ok, v0] = xaireEvalOp(nth(0n, args), env, mdata, vt);
          if ((ok === null)) {
            return [null, v0];
          } else {
            const [okd, dv] = xaireDeref(v0, dgen);
            if ((okd === null)) {
              return [null, dv];
            } else {
              const bref = xaireMatchCaseArms(dv, tail(args), dgen);
              if ((bref === null)) {
                return [null, [sym("trap"), "bounds", "switch: no default block"]];
              } else {
                return xaireJumpToBlk(st, fn, nth(1n, bref), nth(2n, bref));
              }
            }
          }
        }
      }
      case sym("ret"):
      {
        return xaireTermRet(term, st);
      }
      case sym("tailcall"):
      case sym("tailcall.u"):
      {
        if (((xaireListLen(args) < 1n) || (nth(1n, nth(0n, args)) === null))) {
          return [null, [sym("trap"), "arity", (op + " expects callee")]];
        } else {
          const cname = nth(1n, nth(0n, args));
          const callee = (fmap.get(cname) ?? null);
          const rg = xaireTermRetguard(nth(3n, term));
          if ((callee === null)) {
            return [null, [sym("trap"), "user", ("tailcall unknown fn: " + cname)]];
          } else {
            const [ok, vals] = xaireEvalOps(tail(args), env, mdata, vt);
            if ((ok === null)) {
              return [null, vals];
            } else {
              return xaireExecCall(callee, vals, null, true, xairePushTailRg(rg, st));
            }
          }
        }
      }
      case sym("tailcall.clo"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "tailcall.clo expects closure"]];
        } else {
          const rg = xaireTermRetguard(nth(3n, term));
          const [ok, vals] = xaireEvalOps(args, env, mdata, vt);
          if ((ok === null)) {
            return [null, vals];
          } else {
            return xaireExecCloCall(head(vals), tail(vals), null, true, xairePushTailRg(rg, st));
          }
        }
      }
      case sym("tailcall.rt"):
      {
        return xaireTermTailcallRt(term, st);
      }
      case sym("h.catch-ret"):
      {
        return xaireTermCatchRet(term, st);
      }
      case sym("trap"):
      {
        const kind = ((pairp(args) && stringp(nth(1n, nth(0n, args)))) ? nth(1n, nth(0n, args)) : "user");
        const [ok, rvals] = (pairp(args) ? xaireEvalOps(tail(args), env, mdata, vt) : [true, null]);
        if ((ok === null)) {
          return [null, rvals];
        } else if ((rvals === null)) {
          return [null, [sym("trap"), kind, kind]];
        } else {
          const [okf, parts] = xaireFmtTrapVals(rvals, dgen, mem, null);
          if ((okf === null)) {
            return [null, parts];
          } else {
            return [null, [sym("trap"), kind, xaireJoinSp(parts)]];
          }
        }
      }
      case sym("h.case"):
      {
        if ((xaireListLen(args) < 1n)) {
          return [null, [sym("trap"), "arity", "h.case expects scrutinee"]];
        } else {
          const [ok, v0] = xaireEvalOp(nth(0n, args), env, mdata, vt);
          if ((ok === null)) {
            return [null, v0];
          } else {
            const [okd, dv] = xaireDeref(v0, dgen);
            if ((okd === null)) {
              return [null, dv];
            } else {
              const bref = xaireMatchCaseArms(dv, tail(args), dgen);
              if ((bref === null)) {
                return [null, [sym("trap"), "bounds", "h.case: no matching arm and no default"]];
              } else {
                return xaireJumpToBlk(st, fn, nth(1n, bref), nth(2n, bref));
              }
            }
          }
        }
      }
      case sym("unreachable"):
      {
        return [null, [sym("trap"), "user", "reached unreachable"]];
      }
      default:
      {
        return [null, [sym("trap"), "user", ("unsupported terminator: " + op)]];
      }
    }
  })());
}

/** Unwinds the call stack down to the frame owning a `h.catch-ret` target handler, never crossing a `'try-frame`. */
/** @param {XaaeAnyList} cstk @param {bigint} targetFid @returns {XaaeAnyList} */
function xaireUnwindCstkTo(cstk, targetFid) {
  if ((cstk === null)) {
    return null;
  } else {
    const fr = head(cstk);
    if ((al_eq(head(fr), sym("root-rg")) ||
      al_eq(head(fr), sym("try-frame")) ||
      (nth(5n, fr) < targetFid))) {
      return cstk;
    } else {
      return xaireUnwindCstkTo(tail(cstk), targetFid);
    }
  }
}

/** Formats a list of runtime values via `xaire-format-val` for multi-value output and trap messages. */
/** @param {XaaeAnyList} vals @param {XaaeStrList} acc @returns {XaaeStrList} */
function xaireFmtValsList(vals, acc) {
  return xaireListMapLoop(xaireFormatVal, vals, acc);
}

/** Formats `(trap kind arg...)` operands with strings unquoted (matching `error` / `xa-try`) and arena/href deref. */
/** @param {XaaeAnyList} vals @param {XaaeGenSet} dgen @param {XaaeMemMap} mem @param {XaaeStrList} acc */
function xaireFmtTrapVals(vals, dgen, mem, acc) {
  if ((vals === null)) {
    return [true, reverse(acc)];
  } else {
    const [ok, dv] = xaireDeref(head(vals), dgen);
    if ((ok === null)) {
      return [null, dv];
    } else {
      const s = (stringp(dv) ? dv : xaireFormatVal(xaireReifyMemVal(dv, mem)));
      return xaireFmtTrapVals(tail(vals), dgen, mem, cons(s, acc));
    }
  }
}

/** Syncs unpacked hot-loop registers `(fn, blk, pc, env, fuel, cyc)` back into the 22-slot engine state vector. */
// local
/** @param {XaaeState} st @param {readonly unknown[]} fn @param {readonly unknown[]} blk @param {bigint} pc @param {XaaeEnvMap} env @param {bigint} fuel @param {bigint} cyc @returns {XaaeState} */
function xaireSyncSt(st, fn, blk, pc, env, fuel, cyc) {
  return [
    fn,
    blk,
    pc,
    env,
    al_vec_ref(st, 4n),
    al_vec_ref(st, 5n),
    al_vec_ref(st, 6n),
    al_vec_ref(st, 7n),
    al_vec_ref(st, 8n),
    al_vec_ref(st, 9n),
    al_vec_ref(st, 10n),
    al_vec_ref(st, 11n),
    al_vec_ref(st, 12n),
    fuel,
    cyc,
    al_vec_ref(st, 15n),
    al_vec_ref(st, 16n),
    al_vec_ref(st, 17n),
    al_vec_ref(st, 18n),
    al_vec_ref(st, 19n),
    al_vec_ref(st, 20n),
    al_vec_ref(st, 21n)
  ];
}

/** Fast-path lookup macro for an SSA variable operand in string-keyed map `env`. */
// macro
function xaireMapVar(op, env) {
  return [sym("let"), [[sym("_xmv_op"), op]], [sym("if"), [sym("eq"), [sym("car"), sym("_xmv_op")], [sym("quote"), sym("var")]], [sym("get-or"), env, [sym("cadr"), sym("_xmv_op")], sym("xaire-missing-operand")], sym("xaire-missing-operand")]];
}

/** Fast-path 0..3 edge parameter binder for string-keyed map `env` (`nregs > 48`), reading all operands before writes. */
// local
/** @param {XaaeAnyList} bps @param {XaaeAnyList} eops @param {ReadonlyMap<unknown, unknown>} env @param {XaaeStrMap} mdata @param {XaaeStrMap} vt */
function xaireBindEdgeMap(bps, eops, env, mdata, vt) {
  if (((bps === null) && (eops === null))) {
    return [true, env];
  } else if (((bps === null) || (eops === null))) {
    return [null, null];
  } else if (((tail(bps) === null) && (tail(eops) === null))) {
    const [ok0, rv0] = xaireEvalOp(head(eops), env, mdata, vt);
    if ((ok0 === null)) {
      return [null, null];
    } else {
      return [true, mapPut(env, head(head(bps)), rv0)];
    }
  } else if ((pairp(tail(bps)) &&
    (tail(tail(bps)) === null) &&
    pairp(tail(eops)) &&
    (tail(tail(eops)) === null))) {
    const [ok0, rv0] = xaireEvalOp(head(eops), env, mdata, vt);
    if ((ok0 === null)) {
      return [null, null];
    } else {
      const [ok1, rv1] = xaireEvalOp(head(tail(eops)), env, mdata, vt);
      if ((ok1 === null)) {
        return [null, null];
      } else {
        return [true, mapPut(mapPut(env, head(head(bps)), rv0), head(head(tail(bps))), rv1)];
      }
    }
  } else {
    return [null, null];
  }
}

/** Fast-path pure AIR-H binary arithmetic and comparison step on string-keyed map `env` (`nregs > 48`). */
// local
/** @param {string} tag @param {string} dnm @param {XaaeAnyList} args @param {XaaeAnyList} inst @param {readonly unknown[]} fn @param {readonly unknown[]} blk @param {readonly unknown[]} insts @param {bigint} ninsts @param {bigint} pc @param {ReadonlyMap<unknown, unknown>} env @param {bigint} fuel @param {bigint} cyc @param {XaaeState} st @caps (!io !try) */
function xaireStepMapBinop(tag, dnm, args, inst, fn, blk, insts, ninsts, pc, env, fuel, cyc, st) {
  if ((!(pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null)))) {
    return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st);
  } else {
    const v0 = xaireMapVar(head(args), env);
    const v1 = xaireMapVar(head(tail(args)), env);
    switch (tag) {
      case sym("h.add"):
      case sym("h.sub"):
      case sym("h.mul"):
      case sym("h.div"):
      case sym("h.mod"):
      {
        if ((numberp(v0) &&
          numberp(v1) &&
          (((!(al_eq(tag, sym("h.div")))) && (!(al_eq(tag, sym("h.mod"))))) || (!(v1 === 0n))))) {
          const r = (() => {
            switch (tag) {
              case sym("h.add"):
              {
                return (v0 + v1);
              }
              case sym("h.sub"):
              {
                return (v0 - v1);
              }
              case sym("h.mul"):
              {
                return (v0 * v1);
              }
              case sym("h.div"):
              {
                return al_div(v0, v1);
              }
              default:
              {
                return al_mod(v0, v1);
              }
            }
          })();
          if (((xaireStAstk(st) === null) || al_truthy(xaireFixnumP(r)))) {
            return xaireStepMapInst(fn, blk, insts, ninsts, al_wrap((pc + 1n)), mapPut(env, dnm, r), al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
          } else {
            return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st);
          }
        } else {
          return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st);
        }
      }
      case sym("h.lt"):
      case sym("h.le"):
      case sym("h.gt"):
      case sym("h.ge"):
      case sym("h.num.eq"):
      {
        if ((numberp(v0) && numberp(v1))) {
          const b = (() => {
            switch (tag) {
              case sym("h.lt"):
              {
                return al_bool((v0 < v1));
              }
              case sym("h.le"):
              {
                return al_bool((v0 <= v1));
              }
              case sym("h.gt"):
              {
                return al_bool((v0 > v1));
              }
              case sym("h.ge"):
              {
                return al_bool((v0 >= v1));
              }
              default:
              {
                return al_bool((v0 === v1));
              }
            }
          })();
          return xaireStepMapInst(fn, blk, insts, ninsts, al_wrap((pc + 1n)), mapPut(env, dnm, (al_truthy(b) ? [sym("xaire-b1"), true] : [sym("xaire-b1"), null])), al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
        } else {
          return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st);
        }
      }
      case sym("h.fx.add"):
      case sym("h.fx.sub"):
      case sym("h.fx.mul"):
      case sym("h.fx.and"):
      case sym("h.fx.or"):
      case sym("h.fx.xor"):
      case sym("h.fx.shl"):
      case sym("h.fx.shr"):
      {
        if ((al_truthy(xaireFixnumP(v0)) && al_truthy(xaireFixnumP(v1)))) {
          const r = (() => {
            switch (tag) {
              case sym("h.fx.add"):
              {
                return al_wrap((v0 + v1));
              }
              case sym("h.fx.sub"):
              {
                return al_wrap((v0 - v1));
              }
              case sym("h.fx.mul"):
              {
                return al_wrap((v0 * v1));
              }
              case sym("h.fx.and"):
              {
                return (v0 & v1);
              }
              case sym("h.fx.or"):
              {
                return (v0 | v1);
              }
              case sym("h.fx.xor"):
              {
                return (v0 ^ v1);
              }
              case sym("h.fx.shl"):
              {
                return al_wrap((v0 << ((v1 & 63n) & 63n)));
              }
              default:
              {
                return (v0 >> ((v1 & 63n) & 63n));
              }
            }
          })();
          return xaireStepMapInst(fn, blk, insts, ninsts, al_wrap((pc + 1n)), mapPut(env, dnm, r), al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
        } else {
          return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st);
        }
      }
      case sym("h.fx.eq"):
      case sym("h.fx.lt"):
      case sym("h.fx.le"):
      case sym("h.fx.gt"):
      case sym("h.fx.ge"):
      {
        if ((al_truthy(xaireFixnumP(v0)) && al_truthy(xaireFixnumP(v1)))) {
          const b = (() => {
            switch (tag) {
              case sym("h.fx.eq"):
              {
                return al_bool((v0 === v1));
              }
              case sym("h.fx.lt"):
              {
                return al_bool((v0 < v1));
              }
              case sym("h.fx.le"):
              {
                return al_bool((v0 <= v1));
              }
              case sym("h.fx.gt"):
              {
                return al_bool((v0 > v1));
              }
              default:
              {
                return al_bool((v0 >= v1));
              }
            }
          })();
          return xaireStepMapInst(fn, blk, insts, ninsts, al_wrap((pc + 1n)), mapPut(env, dnm, (al_truthy(b) ? [sym("xaire-b1"), true] : [sym("xaire-b1"), null])), al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
        } else {
          return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st);
        }
      }
      case sym("h.eq"):
      case sym("h.ne"):
      {
        if (((!(al_eq(v0, xaireMissingOperand))) &&
          (!(al_eq(v1, xaireMissingOperand))) &&
          (!pairp(v0)) &&
          (!pairp(v1)))) {
          const b = (al_eq(tag, sym("h.eq")) ? al_eq(v0, v1) : al_bool((!(al_eq(v0, v1)))));
          return xaireStepMapInst(fn, blk, insts, ninsts, al_wrap((pc + 1n)), mapPut(env, dnm, (al_truthy(b) ? [sym("xaire-b1"), true] : [sym("xaire-b1"), null])), al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
        } else {
          return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st);
        }
      }
      default:
      {
        return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st);
      }
    }
  }
}

/** Fast-path terminator step on string-keyed map `env` (`nregs > 48`) for `br` and `jump` with zero `st` copies. */
// local
/** @param {readonly unknown[]} fn @param {readonly unknown[]} blk @param {bigint} pc @param {ReadonlyMap<unknown, unknown>} env @param {bigint} fuel @param {bigint} cyc @param {XaaeState} st @caps (!io !try) */
function xaireStepMapTerm(fn, blk, pc, env, fuel, cyc, st) {
  const term = al_at(blk, 4n);
  const ttag = head(term);
  const targs = head(tail(tail(term)));
  if ((!(xaireStChkf(st) === null))) {
    return xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st);
  } else {
    switch (ttag) {
      case sym("br"):
      {
        if ((pairp(targs) && pairp(tail(targs)) && pairp(tail(tail(targs))))) {
          const cnd = xaireMapVar(head(targs), env);
          if (al_eq(cnd, xaireMissingOperand)) {
            return xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st);
          } else {
            const bref = (al_truthy(xaireB1TrueP(cnd)) ? head(tail(targs)) : head(tail(tail(targs))));
            const tblk = ((al_at(fn, 4n)).get(head(tail(bref))) ?? null);
            if ((tblk === null)) {
              return xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st);
            } else {
              const [ok, nenv] = xaireBindEdgeMap(al_at(tblk, 2n), head(tail(tail(bref))), env, xaireStData(st), al_at(fn, 6n));
              if ((ok === null)) {
                return xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st);
              } else {
                const ni = al_at(tblk, 3n);
                return xaireStepMapInst(fn, tblk, ni, al_len(ni), 0n, nenv, al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
              }
            }
          }
        } else {
          return xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st);
        }
      }
      case sym("jump"):
      {
        if (((head(tail(tail(tail(term)))) === null) &&
          pairp(targs) &&
          al_eq(head(head(targs)), sym("blk-ref")) &&
          (al_map_get_or(env, sym("xaire-join-results"), null) === null))) {
          const bref = head(targs);
          const tblk = ((al_at(fn, 4n)).get(head(tail(bref))) ?? null);
          if ((tblk === null)) {
            return xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st);
          } else {
            const [ok, nenv] = xaireBindEdgeMap(al_at(tblk, 2n), head(tail(tail(bref))), env, xaireStData(st), al_at(fn, 6n));
            if ((ok === null)) {
              return xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st);
            } else {
              const ni = al_at(tblk, 3n);
              return xaireStepMapInst(fn, tblk, ni, al_len(ni), 0n, nenv, al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
            }
          }
        } else {
          return xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st);
        }
      }
      default:
      {
        return xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st);
      }
    }
  }
}

/**
 * Unpacked tail-recursive hot step loop for large functions (`nregs > 48`) on string-keyed map `env`
 * with zero `st` copies on fast ops and zero vector copies on slow ops.
 */
// local
/** @param {readonly unknown[]} fn @param {readonly unknown[]} blk @param {readonly unknown[]} insts @param {bigint} ninsts @param {bigint} pc @param {ReadonlyMap<unknown, unknown>} env @param {bigint} fuel @param {bigint} cyc @param {XaaeState} st @caps (!io !try) */
function xaireStepMapInst(fn, blk, insts, ninsts, pc, env, fuel, cyc, st) {
  if ((fuel <= 0n)) {
    return [[sym("trap"), "fuel", "fuel limit exhausted"], xaireStTc(st)];
  } else if ((pc >= ninsts)) {
    return xaireStepMapTerm(fn, blk, pc, env, fuel, cyc, st);
  } else {
    const inst = al_at(insts, pc);
    const tag = head(inst);
    const dsts = head(tail(inst));
    const args = head(tail(tail(tail(inst))));
    const facts = head(tail(tail(tail(tail(inst)))));
    if ((pairp(dsts) && (tail(dsts) === null) && ((xaireStChkf(st) === null) || (facts === null)))) {
      const dnm = head(head(dsts));
      if (al_eq(tag, sym("h.const"))) {
        if ((pairp(args) && (tail(args) === null))) {
          const op0 = head(args);
          const t0 = head(op0);
          if ((al_eq(t0, sym("imm-i")) || al_eq(t0, sym("imm-f")))) {
            return xaireStepMapInst(fn, blk, insts, ninsts, al_wrap((pc + 1n)), mapPut(env, dnm, head(tail(op0))), al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
          } else {
            return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st);
          }
        } else {
          return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st);
        }
      } else if (al_eq(tag, sym("h.null?"))) {
        if ((pairp(args) && (tail(args) === null))) {
          const v0 = xaireMapVar(head(args), env);
          if (((!(al_eq(v0, xaireMissingOperand))) && (!pairp(v0)))) {
            return xaireStepMapInst(fn, blk, insts, ninsts, al_wrap((pc + 1n)), mapPut(env, dnm, ((v0 === null) ? [sym("xaire-b1"), true] : [sym("xaire-b1"), null])), al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
          } else {
            return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st);
          }
        } else {
          return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st);
        }
      } else {
        return xaireStepMapBinop(tag, dnm, args, inst, fn, blk, insts, ninsts, pc, env, fuel, cyc, st);
      }
    } else {
      return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st);
    }
  }
}

/** Re-enters the `!vec` (`nregs <= 48`) or map (`nregs > 48`) fast step loop from an updated state vector `res`. */
// local
/** @param {XaaeState} res @caps (!io !try) */
function xaireResumeFast(res) {
  const nfn = al_vec_ref(res, 0n);
  const nblk = al_vec_ref(res, 1n);
  const env = al_vec_ref(res, 3n);
  if (vecp(env)) {
    const nfinsts = al_at(nblk, 5n);
    return xaireStepFastInst(nfn, nblk, nfinsts, al_len(nfinsts), al_vec_ref(res, 2n), xaireThawRegs(env), al_at(nfn, 12n), al_vec_ref(res, 13n), al_vec_ref(res, 14n), res);
  } else {
    const ni = al_at(nblk, 3n);
    return xaireStepMapInst(nfn, nblk, ni, al_len(ni), al_vec_ref(res, 2n), env, al_vec_ref(res, 13n), al_vec_ref(res, 14n), res);
  }
}

/** Cold fallback for instructions that mutate memory, stack, check facts, or take slow/trapping paths. */
// local
/** @param {XaaeAnyList} inst @param {readonly unknown[]} fn @param {readonly unknown[]} blk @param {bigint} pc @param {XaaeEnvMap} env @param {bigint} fuel @param {bigint} cyc @param {XaaeState} st @caps (!io !try) */
function xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st) {
  const st1 = xaireSyncSt(st, fn, blk, pc, env, fuel, cyc);
  const [ok, res] = xaireExecInst(inst, st1);
  if ((!(ok === null))) {
    return xaireResumeFast(res);
  } else {
    const [ok2, res2] = xaireUnwindTrap(res, st1);
    if ((!(ok2 === null))) {
      return xaireResumeFast(res2);
    } else if ((pairp(res2) && al_eq(head(res2), sym("xaire-halt")))) {
      return [nth(1n, res2), nth(2n, res2)];
    } else {
      return [res2, xaireStTc(st1)];
    }
  }
}

/** Cold fallback for terminators not handled inline by `xaire-step-fast-term`. */
// local
/** @param {XaaeAnyList} term @param {readonly unknown[]} fn @param {readonly unknown[]} blk @param {bigint} pc @param {XaaeEnvMap} env @param {bigint} fuel @param {bigint} cyc @param {XaaeState} st @caps (!io !try) */
function xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st) {
  const st1 = xaireSyncSt(st, fn, blk, pc, env, fuel, cyc);
  const [ok, res] = xaireExecTerm(term, st1);
  if ((!(ok === null))) {
    return xaireResumeFast(res);
  } else {
    const [ok2, res2] = xaireUnwindTrap(res, st1);
    if ((!(ok2 === null))) {
      return xaireResumeFast(res2);
    } else if ((pairp(res2) && al_eq(head(res2), sym("xaire-halt")))) {
      return [nth(1n, res2), nth(2n, res2)];
    } else {
      return [res2, xaireStTc(st1)];
    }
  }
}

/** Fast-path 64-bit AIR-L integer ALU and comparison step writing in place into `!vec` `regs`. */
// local
/** @param {readonly unknown[]} fi @param {readonly unknown[]} fn @param {readonly unknown[]} blk @param {readonly unknown[]} finsts @param {bigint} ninsts @param {bigint} pc @param {readonly unknown[]} regs @param {readonly unknown[]} blks @param {bigint} fuel @param {bigint} cyc @param {XaaeState} st @caps (!io !try) @unique regs: (!vec any) */
function xaireStepFastLInst(fi, fn, blk, finsts, ninsts, pc, regs, blks, fuel, cyc, st) {
  const fop = al_at(fi, 0n);
  const dsl = al_at(fi, 1n);
  const o0 = al_at(fi, 2n);
  const o1 = al_at(fi, 3n);
  const v0 = (al_truthy(fixnump(o0)) ? al_at(regs, o0) : o0);
  const v1 = (al_truthy(fixnump(o1)) ? al_at(regs, o1) : o1);
  if ((pairp(v0) &&
    al_eq(head(v0), sym("xaire-i64")) &&
    pairp(v1) &&
    al_eq(head(v1), sym("xaire-i64")))) {
    const ia = head(tail(v0));
    const ib = head(tail(v1));
    if ((fop <= 30n)) {
      const r = (() => {
        switch (fop) {
          case 28n:
          {
            return xaireMkI64((ia + ib));
          }
          case 29n:
          {
            return xaireMkI64((ia - ib));
          }
          default:
          {
            return xaireMkI64((ia * ib));
          }
        }
      })();
      return xaireStepFastInst(fn, blk, finsts, ninsts, al_wrap((pc + 1n)), mapPut(regs, dsl, r), blks, al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
    } else {
      const b = (() => {
        switch (fop) {
          case 31n:
          {
            return al_bool((ia === ib));
          }
          case 32n:
          {
            return al_bool((!(ia === ib)));
          }
          case 33n:
          {
            return al_bool((ia < ib));
          }
          case 34n:
          {
            return al_bool((ia <= ib));
          }
          case 35n:
          {
            return al_bool((ia > ib));
          }
          default:
          {
            return al_bool((ia >= ib));
          }
        }
      })();
      return xaireStepFastInst(fn, blk, finsts, ninsts, al_wrap((pc + 1n)), mapPut(regs, dsl, (al_truthy(b) ? [sym("xaire-b1"), true] : [sym("xaire-b1"), null])), blks, al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
    }
  } else {
    return xaireStepSlowInst(al_at(al_at(blk, 3n), pc), fn, blk, pc, regs, fuel, cyc, st);
  }
}

/** Self-tail-recursive hot instruction loop: charges fuel and executes pre-compiled dense opcodes in place on `!vec` `regs`. */
// local
/** @param {readonly unknown[]} fn @param {readonly unknown[]} blk @param {readonly unknown[]} finsts @param {bigint} ninsts @param {bigint} pc @param {readonly unknown[]} regs @param {readonly unknown[]} blks @param {bigint} fuel @param {bigint} cyc @param {XaaeState} st @caps (!io !try) @unique regs: (!vec any) */
function xaireStepFastInst(fn, blk, finsts, ninsts, pc, regs, blks, fuel, cyc, st) {
  if ((fuel <= 0n)) {
    return [[sym("trap"), "fuel", "fuel limit exhausted"], xaireStTc(st)];
  } else if ((pc >= ninsts)) {
    return xaireStepFastTerm(fn, blk, pc, regs, blks, fuel, cyc, st);
  } else {
    const fi = al_at(finsts, pc);
    if ((fi === null)) {
      return xaireStepSlowInst(al_at(al_at(blk, 3n), pc), fn, blk, pc, regs, fuel, cyc, st);
    } else {
      const fop = al_at(fi, 0n);
      if ((fop >= 28n)) {
        return xaireStepFastLInst(fi, fn, blk, finsts, ninsts, pc, regs, blks, fuel, cyc, st);
      } else {
        const dsl = al_at(fi, 1n);
        const a0 = al_at(fi, 2n);
        const a1 = al_at(fi, 3n);
        switch (fop) {
          case 1n:
          {
            return xaireStepFastInst(fn, blk, finsts, ninsts, al_wrap((pc + 1n)), mapPut(regs, dsl, a0), blks, al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
          }
          case 2n:
          case 3n:
          case 4n:
          case 5n:
          case 6n:
          {
            const v0 = al_at(regs, a0);
            const v1 = al_at(regs, a1);
            if ((numberp(v0) && numberp(v1) && ((fop < 5n) || (!(v1 === 0n))))) {
              const r = (() => {
                switch (fop) {
                  case 2n:
                  {
                    return (v0 + v1);
                  }
                  case 3n:
                  {
                    return (v0 - v1);
                  }
                  case 4n:
                  {
                    return (v0 * v1);
                  }
                  case 5n:
                  {
                    return al_div(v0, v1);
                  }
                  default:
                  {
                    return al_mod(v0, v1);
                  }
                }
              })();
              if (((xaireStAstk(st) === null) || al_truthy(xaireFixnumP(r)))) {
                return xaireStepFastInst(fn, blk, finsts, ninsts, al_wrap((pc + 1n)), mapPut(regs, dsl, r), blks, al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
              } else {
                return xaireStepSlowInst(al_at(al_at(blk, 3n), pc), fn, blk, pc, regs, fuel, cyc, st);
              }
            } else {
              return xaireStepSlowInst(al_at(al_at(blk, 3n), pc), fn, blk, pc, regs, fuel, cyc, st);
            }
          }
          case 7n:
          case 8n:
          case 9n:
          case 10n:
          case 11n:
          {
            const v0 = al_at(regs, a0);
            const v1 = al_at(regs, a1);
            if ((numberp(v0) && numberp(v1))) {
              const b = (() => {
                switch (fop) {
                  case 7n:
                  {
                    return al_bool((v0 < v1));
                  }
                  case 8n:
                  {
                    return al_bool((v0 <= v1));
                  }
                  case 9n:
                  {
                    return al_bool((v0 > v1));
                  }
                  case 10n:
                  {
                    return al_bool((v0 >= v1));
                  }
                  default:
                  {
                    return al_bool((v0 === v1));
                  }
                }
              })();
              return xaireStepFastInst(fn, blk, finsts, ninsts, al_wrap((pc + 1n)), mapPut(regs, dsl, (al_truthy(b) ? [sym("xaire-b1"), true] : [sym("xaire-b1"), null])), blks, al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
            } else {
              return xaireStepSlowInst(al_at(al_at(blk, 3n), pc), fn, blk, pc, regs, fuel, cyc, st);
            }
          }
          case 12n:
          case 13n:
          case 14n:
          case 15n:
          case 16n:
          case 17n:
          case 18n:
          case 19n:
          {
            const v0 = al_at(regs, a0);
            const v1 = al_at(regs, a1);
            if ((al_truthy(xaireFixnumP(v0)) && al_truthy(xaireFixnumP(v1)))) {
              const r = (() => {
                switch (fop) {
                  case 12n:
                  {
                    return al_wrap((v0 + v1));
                  }
                  case 13n:
                  {
                    return al_wrap((v0 - v1));
                  }
                  case 14n:
                  {
                    return al_wrap((v0 * v1));
                  }
                  case 15n:
                  {
                    return (v0 & v1);
                  }
                  case 16n:
                  {
                    return (v0 | v1);
                  }
                  case 17n:
                  {
                    return (v0 ^ v1);
                  }
                  case 18n:
                  {
                    return al_wrap((v0 << ((v1 & 63n) & 63n)));
                  }
                  default:
                  {
                    return (v0 >> ((v1 & 63n) & 63n));
                  }
                }
              })();
              return xaireStepFastInst(fn, blk, finsts, ninsts, al_wrap((pc + 1n)), mapPut(regs, dsl, r), blks, al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
            } else {
              return xaireStepSlowInst(al_at(al_at(blk, 3n), pc), fn, blk, pc, regs, fuel, cyc, st);
            }
          }
          case 20n:
          case 21n:
          case 22n:
          case 23n:
          case 24n:
          {
            const v0 = al_at(regs, a0);
            const v1 = al_at(regs, a1);
            if ((al_truthy(xaireFixnumP(v0)) && al_truthy(xaireFixnumP(v1)))) {
              const b = (() => {
                switch (fop) {
                  case 20n:
                  {
                    return al_bool((v0 === v1));
                  }
                  case 21n:
                  {
                    return al_bool((v0 < v1));
                  }
                  case 22n:
                  {
                    return al_bool((v0 <= v1));
                  }
                  case 23n:
                  {
                    return al_bool((v0 > v1));
                  }
                  default:
                  {
                    return al_bool((v0 >= v1));
                  }
                }
              })();
              return xaireStepFastInst(fn, blk, finsts, ninsts, al_wrap((pc + 1n)), mapPut(regs, dsl, (al_truthy(b) ? [sym("xaire-b1"), true] : [sym("xaire-b1"), null])), blks, al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
            } else {
              return xaireStepSlowInst(al_at(al_at(blk, 3n), pc), fn, blk, pc, regs, fuel, cyc, st);
            }
          }
          case 25n:
          case 26n:
          {
            const v0 = al_at(regs, a0);
            const v1 = al_at(regs, a1);
            if (((!(al_eq(v0, xaireMissingOperand))) &&
              (!(al_eq(v1, xaireMissingOperand))) &&
              (!pairp(v0)) &&
              (!pairp(v1)))) {
              const b = ((fop === 25n) ? al_eq(v0, v1) : al_bool((!(al_eq(v0, v1)))));
              return xaireStepFastInst(fn, blk, finsts, ninsts, al_wrap((pc + 1n)), mapPut(regs, dsl, (al_truthy(b) ? [sym("xaire-b1"), true] : [sym("xaire-b1"), null])), blks, al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
            } else {
              return xaireStepSlowInst(al_at(al_at(blk, 3n), pc), fn, blk, pc, regs, fuel, cyc, st);
            }
          }
          default:
          {
            const v0 = al_at(regs, a0);
            if (((!(al_eq(v0, xaireMissingOperand))) && (!pairp(v0)))) {
              return xaireStepFastInst(fn, blk, finsts, ninsts, al_wrap((pc + 1n)), mapPut(regs, dsl, ((v0 === null) ? [sym("xaire-b1"), true] : [sym("xaire-b1"), null])), blks, al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
            } else {
              return xaireStepSlowInst(al_at(al_at(blk, 3n), pc), fn, blk, pc, regs, fuel, cyc, st);
            }
          }
        }
      }
    }
  }
}

/** Transfers control along a pre-resolved `br`/`jump` edge, binding 0..3 edge parameters in parallel on `!vec` `regs`. */
// local
/** @param {readonly unknown[]} fn @param {readonly unknown[]} blk @param {bigint} pc @param {readonly unknown[]} regs @param {readonly unknown[]} blks @param {bigint} fuel @param {bigint} cyc @param {XaaeState} st @param {bigint} bid @param {readonly unknown[]} ps @param {readonly unknown[]} as @caps (!io !try) @unique regs: (!vec any) */
function xaireStepFastEdge(fn, blk, pc, regs, blks, fuel, cyc, st, bid, ps, as) {
  const np = al_len(ps);
  const tblk = al_at(blks, bid);
  switch (np) {
    case 0n:
    {
      const nf = al_at(tblk, 5n);
      return xaireStepFastInst(fn, tblk, nf, al_len(nf), 0n, regs, blks, al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
    }
    case 1n:
    {
      const v0 = al_at(regs, al_at(as, 0n));
      if (al_eq(v0, xaireMissingOperand)) {
        return xaireStepSlowTerm(al_at(blk, 4n), fn, blk, pc, regs, fuel, cyc, st);
      } else {
        const nf = al_at(tblk, 5n);
        return xaireStepFastInst(fn, tblk, nf, al_len(nf), 0n, mapPut(regs, al_at(ps, 0n), v0), blks, al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
      }
    }
    case 2n:
    {
      const v0 = al_at(regs, al_at(as, 0n));
      const v1 = al_at(regs, al_at(as, 1n));
      if ((al_eq(v0, xaireMissingOperand) || al_eq(v1, xaireMissingOperand))) {
        return xaireStepSlowTerm(al_at(blk, 4n), fn, blk, pc, regs, fuel, cyc, st);
      } else {
        const nf = al_at(tblk, 5n);
        return xaireStepFastInst(fn, tblk, nf, al_len(nf), 0n, mapPut(mapPut(regs, al_at(ps, 0n), v0), al_at(ps, 1n), v1), blks, al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
      }
    }
    default:
    {
      const v0 = al_at(regs, al_at(as, 0n));
      const v1 = al_at(regs, al_at(as, 1n));
      const v2 = al_at(regs, al_at(as, 2n));
      if ((al_eq(v0, xaireMissingOperand) ||
        al_eq(v1, xaireMissingOperand) ||
        al_eq(v2, xaireMissingOperand))) {
        return xaireStepSlowTerm(al_at(blk, 4n), fn, blk, pc, regs, fuel, cyc, st);
      } else {
        const nf = al_at(tblk, 5n);
        return xaireStepFastInst(fn, tblk, nf, al_len(nf), 0n, mapPut(mapPut(mapPut(regs, al_at(ps, 0n), v0), al_at(ps, 1n), v1), al_at(ps, 2n), v2), blks, al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st);
      }
    }
  }
}

/** Binds 0..3 tail-call arguments into callee's fresh or reused register file `!vec` for both func and entry params. */
// local
/** @param {readonly unknown[]} r0 @param {readonly unknown[]} fps @param {readonly unknown[]} eps @param {bigint} na @param {unknown} v0 @param {unknown} v1 @param {unknown} v2 @unique r0: (!vec any), -> (!vec any) @returns {readonly unknown[]} */
function xaireWriteTcallRegs(r0, fps, eps, na, v0, v1, v2) {
  switch (na) {
    case 0n:
    {
      return r0;
    }
    case 1n:
    {
      const f0 = al_at(fps, 0n);
      const e0 = al_at(eps, 0n);
      if ((f0 === e0)) {
        return mapPut(r0, f0, v0);
      } else {
        return mapPut(mapPut(r0, f0, v0), e0, v0);
      }
    }
    case 2n:
    {
      const f0 = al_at(fps, 0n);
      const f1 = al_at(fps, 1n);
      const e0 = al_at(eps, 0n);
      const e1 = al_at(eps, 1n);
      const r1 = mapPut(mapPut(r0, f0, v0), f1, v1); // !unique
      const r2 = ((f0 === e0) ? r1 : mapPut(r1, e0, v0)); // !unique
      if ((f1 === e1)) {
        return r2;
      } else {
        return mapPut(r2, e1, v1);
      }
    }
    default:
    {
      const f0 = al_at(fps, 0n);
      const f1 = al_at(fps, 1n);
      const f2 = al_at(fps, 2n);
      const e0 = al_at(eps, 0n);
      const e1 = al_at(eps, 1n);
      const e2 = al_at(eps, 2n);
      const r1 = mapPut(mapPut(mapPut(r0, f0, v0), f1, v1), f2, v2); // !unique
      const r2 = ((f0 === e0) ? r1 : mapPut(r1, e0, v0)); // !unique
      const r3 = ((f1 === e1) ? r2 : mapPut(r2, e1, v1)); // !unique
      if ((f2 === e2)) {
        return r3;
      } else {
        return mapPut(r3, e2, v2);
      }
    }
  }
}

/** Executes a pre-compiled `tailcall`/`tailcall.u` with zero-allocation `!vec` reuse on self-tailcalls. */
// local
/** @param {readonly unknown[]} fn @param {readonly unknown[]} blk @param {bigint} pc @param {readonly unknown[]} regs @param {bigint} fuel @param {bigint} cyc @param {XaaeState} st @param {boolean} selfP @param {string} cname @param {readonly unknown[]} as @caps (!io !try) @unique regs: (!vec any) */
function xaireStepFastTcall(fn, blk, pc, regs, fuel, cyc, st, selfP, cname, as) {
  if (((!(xaireStKstk(st) === null)) || (!(xaireStAstk(st) === null)))) {
    return xaireStepSlowTerm(al_at(blk, 4n), fn, blk, pc, regs, fuel, cyc, st);
  } else {
    const callee0 = (al_truthy(selfP) ? fn : (xaireStFmap(st).get(cname) ?? null));
    if ((callee0 === null)) {
      return xaireStepSlowTerm(al_at(blk, 4n), fn, blk, pc, regs, fuel, cyc, st);
    } else {
      const [callee, fmap1] = (al_truthy(selfP) ? [fn, xaireStFmap(st)] : xaireEnsureFn(callee0, xaireStFmap(st)));
      const stM = (al_eq(fmap1, xaireStFmap(st)) ? st : mapPut(st, 16n, fmap1));
      if (((!al_truthy(selfP)) && (al_at(callee, 9n) === 0n))) {
        return xaireStepSlowTerm(al_at(blk, 4n), fn, blk, pc, regs, fuel, cyc, stM);
      } else {
        const eblk = al_at(callee, 8n);
        const fps = al_at(callee, 11n);
        const eps = al_at(eblk, 7n);
        const na = al_len(as);
        if (((!(na === al_len(fps))) || (!(na === al_len(eps))))) {
          return xaireStepSlowTerm(al_at(blk, 4n), fn, blk, pc, regs, fuel, cyc, stM);
        } else {
          const v0 = ((na >= 1n) ? al_at(regs, al_at(as, 0n)) : null);
          const v1 = ((na >= 2n) ? al_at(regs, al_at(as, 1n)) : null);
          const v2 = ((na >= 3n) ? al_at(regs, al_at(as, 2n)) : null);
          const miss = (
            (al_bool((na >= 1n)) && al_eq(v0, xaireMissingOperand)) ||
            (
              (al_bool((na >= 2n)) && al_eq(v1, xaireMissingOperand)) ||
              (al_bool((na >= 3n)) && al_eq(v2, xaireMissingOperand))
            )
          );
          if (al_truthy(miss)) {
            return xaireStepSlowTerm(al_at(blk, 4n), fn, blk, pc, regs, fuel, cyc, stM);
          } else {
            const nf = al_at(eblk, 5n);
            const st2 = ((xaireStCurClo(stM) === null) ? stM : mapPut(stM, 21n, null));
            const r2 = xaireWriteTcallRegs((
              al_truthy(selfP)
                ? xaireClearRegs(regs, al_at(callee, 9n))
                : xaireNewRegsMut(al_at(callee, 9n), al_at(callee, 10n))
            ), fps, eps, na, v0, v1, v2); // !unique
            return xaireStepFastInst(callee, eblk, nf, al_len(nf), 0n, r2, al_at(callee, 12n), al_wrap((fuel - 1n)), al_wrap((cyc + 1n)), st2);
          }
        }
      }
    }
  }
}

/** Fast-path terminator step: follows pre-compiled `br`, `jump` and `tailcall*` edges directly via block IDs. */
// local
/** @param {readonly unknown[]} fn @param {readonly unknown[]} blk @param {bigint} pc @param {readonly unknown[]} regs @param {readonly unknown[]} blks @param {bigint} fuel @param {bigint} cyc @param {XaaeState} st @caps (!io !try) @unique regs: (!vec any) */
function xaireStepFastTerm(fn, blk, pc, regs, blks, fuel, cyc, st) {
  const ft = al_at(blk, 6n);
  if (((ft === null) || (!(xaireStChkf(st) === null)))) {
    return xaireStepSlowTerm(al_at(blk, 4n), fn, blk, pc, regs, fuel, cyc, st);
  } else {
    switch (al_at(ft, 0n)) {
      case 1n:
      {
        const cnd = al_at(regs, al_at(ft, 1n));
        if (al_eq(cnd, xaireMissingOperand)) {
          return xaireStepSlowTerm(al_at(blk, 4n), fn, blk, pc, regs, fuel, cyc, st);
        } else if (al_truthy(xaireB1TrueP(cnd))) {
          return xaireStepFastEdge(fn, blk, pc, regs, blks, fuel, cyc, st, al_at(ft, 2n), al_at(ft, 3n), al_at(ft, 4n));
        } else {
          return xaireStepFastEdge(fn, blk, pc, regs, blks, fuel, cyc, st, al_at(ft, 5n), al_at(ft, 6n), al_at(ft, 7n));
        }
      }
      case 2n:
      {
        if ((al_at(regs, 0n) === null)) {
          return xaireStepFastEdge(fn, blk, pc, regs, blks, fuel, cyc, st, al_at(ft, 1n), al_at(ft, 2n), al_at(ft, 3n));
        } else {
          return xaireStepSlowTerm(al_at(blk, 4n), fn, blk, pc, regs, fuel, cyc, st);
        }
      }
      case 4n:
      {
        return xaireStepFastTcall(fn, blk, pc, regs, fuel, cyc, st, true, al_at(ft, 1n), al_at(ft, 2n));
      }
      default:
      {
        return xaireStepFastTcall(fn, blk, pc, regs, fuel, cyc, st, null, al_at(ft, 1n), al_at(ft, 2n));
      }
    }
  }
}

/** Main trampoline step loop (100% tail-recursive), returning (values outcome final-tc) with `xa-try` trap unwinding. */
// local
/** @param {XaaeState} st @caps (!io !try) */
function xaireStepLoop(st) {
  return xaireResumeFast(st);
}

/** Coerces a parsed CLI literal argument into the raw AIR-L wrapper expected by an entry parameter's declared type. */
/** @param {unknown} arg @param {unknown} pty */
function xaireCoerceCliArg(arg, pty) {
  if (al_equal(pty, "i64")) {
    return xaireMkI64((numberp(arg) ? arg : 0n));
  } else if (al_equal(pty, "i32")) {
    return xaireMkIntTyped((numberp(arg) ? arg : 0n), "i32");
  } else if (al_equal(pty, "i16")) {
    return xaireMkIntTyped((numberp(arg) ? arg : 0n), "i16");
  } else if (al_equal(pty, "i8")) {
    return xaireMkIntTyped((numberp(arg) ? arg : 0n), "i8");
  } else if (al_equal(pty, "f64")) {
    return xaireMkF64((f64p(arg) ? arg : (numberp(arg) ? f64(arg) : f64(0n))));
  } else if (al_equal(pty, "f32")) {
    return xaireMkF64(xaireRoundF32((f64p(arg) ? arg : (numberp(arg) ? f64(arg) : f64(0n)))));
  } else if (al_equal(pty, "b1")) {
    return xaireMkB1(al_bool((!(arg === null))));
  } else if (al_equal(pty, "ptr")) {
    return xaireMkPtr((numberp(arg) ? arg : 0n));
  } else {
    return arg;
  }
}

/** Coerces CLI arguments pairwise against the entry function's parameter list. */
/** @param {XaaeAnyList} args @param {XaaeAnyList} params @param {XaaeAnyList} acc @returns {XaaeAnyList} */
function xaireCoerceCliArgs(args, params, acc) {
  if ((args === null)) {
    return reverse(acc);
  } else if ((params === null)) {
    return xaireAppend(reverse(acc), args);
  } else {
    return xaireCoerceCliArgs(tail(args), tail(params), cons(xaireCoerceCliArg(head(args), nth(1n, head(params))), acc));
  }
}

/** Writes a `raw` data section's byte sequence into virtual memory and yields the updated memory and byte length. */
/** @param {XaaeMemMap} mem @param {unknown} addr @param {XaaeIntList} bs @param {bigint} i */
function xaireWriteRawBytesLoop(mem, addr, bs, i) {
  if ((bs === null)) {
    return [mem, i];
  } else {
    return xaireWriteRawBytesLoop(xaireWriteByte(mem, (addr + i), head(bs)), addr, tail(bs), al_wrap((i + 1n)));
  }
}

/**
 * Allocates all `xaire-raw-bytes` module data buffers into virtual memory (8-byte aligned from
 * 0x08000000) and rebinds their data labels to raw pointers.
 */
/** @param {XaaeStrList} keys @param {XaaeStrMap} mdata @param {XaaeMemMap} mem @param {unknown} dptr */
function xaireMaterializeRawDataLoop(keys, mdata, mem, dptr) {
  if ((keys === null)) {
    return [mdata, mem];
  } else {
    const k = head(keys);
    const v = (mdata.get(k) ?? null);
    if (al_truthy(xaireTagHeadP(v, sym("xaire-raw-bytes")))) {
      const [nmem, nbytes] = xaireWriteRawBytesLoop(mem, dptr, nth(1n, v), 0n);
      const step = ((nbytes <= 0n) ? 8n : (al_div((nbytes + 7n), 8n) * 8n));
      const nmdata = mapPut(mdata, k, xaireMkPtr(dptr));
      return xaireMaterializeRawDataLoop(tail(keys), nmdata, nmem, (dptr + step));
    } else {
      return xaireMaterializeRawDataLoop(tail(keys), mdata, mem, dptr);
    }
  }
}

/** Extracts the concatenated stdout string recorded in TC slot -3 when running with I/O capture enabled. */
/** @param {XaaeMemMap} tc @returns {string} */
function xaireTcCapturedStdout(tc) {
  const cap = (tc.get(-3n) ?? null);
  if ((pairp(cap) && al_eq(head(cap), sym("capture")))) {
    return bytesConcat(reverse(tail(cap)));
  } else {
    return "";
  }
}

/**
 * Materializes raw data, selects the entry function, binds coerced CLI args, and runs the step loop
 * with optional stdout capture into TC slot -3 (returning `(values outcome captured-stdout)`).
 */
/** @param {XaaeAnyList} mod @param {(string | null)} fnNameOpt @param {XaaeAnyList} cliArgs @param {unknown} fuel @param {boolean} checkFacts @param {boolean} captureIo @caps (!io !try) @returns {[XaaeAnyList, string]} */
function xaireEvalModuleOpts(mod, fnNameOpt, cliArgs, fuel, checkFacts, captureIo) {
  const mdata0 = nth(2n, mod);
  const fmap = nth(3n, mod);
  const forder = nth(4n, mod);
  const fname = ((!(fnNameOpt === null)) ? fnNameOpt : (fmap.has("xa_main") ? "xa_main" : (fmap.has("main") ? "main" : al_list_head_or(forder, "xa_main"))));
  const entryFn0 = (fmap.get(fname) ?? null);
  if ((entryFn0 === null)) {
    return [[sym("trap"), "user", ("function not found: " + fname)], ""];
  } else {
    const [entryFn, fmap1] = xaireEnsureFn(entryFn0, fmap);
    const [mdata, mem] = xaireMaterializeRawDataLoop(mapKeys(mdata0), mdata0, new Map(), 134217728n);
    const fparams = al_at(entryFn, 2n);
    const cargs = xaireCoerceCliArgs(cliArgs, fparams, null);
    const eblk = al_at(entryFn, 8n);
    const tc0 = xaireTcInit();
    const tc = (al_truthy(captureIo) ? mapPut(tc0, -3n, cons(sym("capture"), null)) : tc0);
    const [ok, env1] = xaireBindParamsLoop(
  fparams,
  cargs,
  xaireNewRegs(al_at(entryFn, 9n), al_at(entryFn, 10n)),
  checkFacts,
  new Map(),
  mem,
  fname
);
    if ((ok === null)) {
      return [env1, ""];
    } else {
      const [ok2, env2] = xaireBindParamsLoop(al_at(eblk, 2n), cargs, env1, checkFacts, new Map(), mem, (fname + ":entry"));
      if ((ok2 === null)) {
        return [env2, ""];
      } else {
        const [res, finalTc] = xaireStepLoop([
  entryFn,
  eblk,
  0n,
  env2,
  null,
  null,
  null,
  1n,
  new Map(),
  new Map(),
  mem,
  xaireHpInit(),
  tc,
  fuel,
  0n,
  mdata,
  fmap1,
  checkFacts,
  1n,
  0n,
  new Map(),
  null
]);
        const erets = al_at(entryFn, 3n);
        const en = xaireListLen(erets);
        const fres = (
          (pairp(res) &&
            al_eq(head(res), sym("done")) &&
            (!(al_truthy(xaireVarResultsP(al_at(entryFn, 7n))))) &&
            (en >= 1n) &&
            (xaireListLen(tail(res)) < en))
            ? cons(sym("done"), xaireFitMvVals(tail(res), en, null))
            : res
        );
        return [fres, xaireTcCapturedStdout(finalTc)];
      }
    }
  }
}

/**
 * Materializes raw data, selects the entry function (`--call`, `xa_main`, `main`, or first func),
 * binds coerced CLI args, and starts the trampoline step loop.
 */
/** @param {XaaeAnyList} mod @param {(string | null)} fnNameOpt @param {XaaeAnyList} cliArgs @param {unknown} fuel @param {boolean} checkFacts @caps (!io !try) @returns {XaaeAnyList} */
function xaireEvalModule(mod, fnNameOpt, cliArgs, fuel, checkFacts) {
  const [res, _out] = xaireEvalModuleOpts(mod, fnNameOpt, cliArgs, fuel, checkFacts, null);
  return res;
}

/** Parses an AIR module source string and executes it, turning parse failures into `(trap "parse" ...)` results. */
/** @param {unknown} src @param {(string | null)} fnName @param {XaaeAnyList} args @param {unknown} fuel @param {boolean} checkFacts @caps (!io !try) @returns {XaaeAnyList} */
function xaireRunSrc(src, fnName, args, fuel, checkFacts) {
  const mr = xaireParseModule(src);
  if (al_truthy(xaireErrP(mr))) {
    return [sym("trap"), "parse", tail(mr)];
  } else {
    return xaireEvalModule(tail(mr), fnName, args, fuel, checkFacts);
  }
}

/** Parses and runs an AIR module with stdout capture enabled, returning `(values outcome captured-stdout)`. */
/** @param {unknown} src @param {(string | null)} fnName @param {XaaeAnyList} args @param {unknown} fuel @param {boolean} checkFacts @caps (!io !try) @returns {[XaaeAnyList, string]} */
function xaireRunSrcIo(src, fnName, args, fuel, checkFacts) {
  const mr = xaireParseModule(src);
  if (al_truthy(xaireErrP(mr))) {
    return [[sym("trap"), "parse", tail(mr)], ""];
  } else {
    return xaireEvalModuleOpts(tail(mr), fnName, args, fuel, checkFacts, true);
  }
}

