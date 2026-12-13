// [Alien pure view (ts) | 164 fns, 0 structs | 0 effectful]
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** True when leading byte `c0` can begin a special form dispatched by `xa-air-l-eval-call`. */
export function xaAirLSpecialC0P(c0: unknown): unknown {
  return (
    al_bool((c0 === 45n)) ||
    (
      al_bool((c0 >= 95n)) &&
      (al_bool((c0 <= 119n)) && al_bool((((26174493n >> (al_wrap((c0 - 95n)) & 63n)) & 1n) === 1n)))
    )
  );
}

/**
 * Rewrite a closure call with more than 1030 arguments (past the register + 1024-qword call ABI) into
 * `(apply f (list a...))`, spelled with the shadow-proof `__xa_b_` builtin aliases.
 */
export function xaAirLWideCallForm(fexpr: unknown, args: unknown): unknown {
  return [stringToSymbol("__xa_b_apply"), fexpr, cons(stringToSymbol("__xa_b_list"), args)];
}

/** Lower list expressions, sending special forms and ordinary calls through separate dispatchers. */
export function xaAirLEvalCall(expr: unknown, env: unknown, inTail: unknown, wantMv: unknown, kstk: unknown, st: unknown): unknown {
  const hd = head(expr);
  const args = tail(expr);
  const argc = xaAirLCwPlen(args, 0n);
  if ((argc < 0n)) {
    return xaAirLCont([sym("err"), "air-lower: improper list in call"], kstk, st);
  } else if ((!symbolp(hd))) {
    if ((argc > 1030n)) {
      return xaAirLEval(xaAirLWideCallForm(hd, args), env, inTail, wantMv, kstk, st);
    } else {
      return xaAirLEvalArgs(cons(hd, args), env, sym("call-clo"), [inTail, wantMv], kstk, st);
    }
  } else {
    const fnSigs = xaAirLStFnsigs(st);
    return xaAirLEvalCallControl(expr, hd, argc, args, env, fnSigs, inTail, wantMv, kstk, st);
  }
}

/**
 * Lower literals, lambdas and internal forms before falling through to region/planned calls.
 * Preserves the original `expr` cons identity for `__xa_vec_lit` data-label deduplication.
 */
export function xaAirLEvalCallLiteral(expr: unknown, hd: unknown, argc: unknown, args: unknown, env: unknown, fnSigs: unknown, inTail: unknown, wantMv: unknown, kstk: unknown, st: unknown): unknown {
  if (al_eq(hd, sym("quote"))) {
    if ((!(argc === 1n))) {
      return xaAirLCont([sym("err"), "air-lower: quote expects 1 arg"], kstk, st);
    } else {
      const qr = xaAirLQuoteEval(head(args), st);
      return xaAirLReturn([sym("ok"), head(qr)], inTail, wantMv, kstk, tail(qr));
    }
  } else if ((al_eq(hd, sym("__xa_vec_lit")) &&
    al_truthy((() => {
      const hn = "__xa_vec_lit";
      return al_equal(hn, "__xa_vec_lit");
    })()))) {
    const r = xaAirLEmitVecDataSrc(expr, xaAirListToVec(args), st);
    return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, tail(r));
  } else if (al_eq(hd, sym("__xa_ffi_cb"))) {
    return xaAirLLowerFfiCb(expr, inTail, wantMv, kstk, st);
  } else if (al_eq(hd, sym("__xa_uniq"))) {
    if ((argc < 2n)) {
      return xaAirLCont([sym("err"), "air-lower: malformed __xa_uniq"], kstk, st);
    } else if ((al_truthy(inTail) ||
      (!(al_equal(wantMv, 1n))) ||
      (!stringp(head(args))) ||
      al_truthy(xaCcBorrowReadP(nth(1n, args))))) {
      return xaAirLEval(nth(1n, args), env, inTail, wantMv, kstk, st);
    } else {
      return xaAirLEval(nth(1n, args), env, null, 1n, cons([sym("uniq-mark"), head(args)], kstk), st);
    }
  } else if (al_eq(hd, sym("lambda"))) {
    if ((argc < 2n)) {
      return xaAirLCont([sym("err"), "air-lower: lambda requires params and body"], kstk, st);
    } else {
      const lr = xaAirLLowerLambda(head(args), tail(args), env, st);
      if (al_truthy(xaAirErrP(head(lr)))) {
        return xaAirLCont([sym("err"), tail(head(lr))], kstk, tail(lr));
      } else {
        return xaAirLReturn([sym("ok"), tail(head(lr))], inTail, wantMv, kstk, tail(lr));
      }
    }
  } else if (al_eq(hd, sym("__xa_while"))) {
    if ((argc < 1n)) {
      return xaAirLCont([sym("err"), "air-lower: __xa_while requires condition"], kstk, st);
    } else {
      const brh = xaAirLFreshBlk("wh_", st);
      const hdrB = head(brh);
      const brb = xaAirLFreshBlk("wb_", tail(brh));
      const bodyB = head(brb);
      const brx = xaAirLFreshBlk("wx_", tail(brb));
      const exitB = head(brx);
      const st1 = tail(brx);
      const __th_1 = st1;
      const __th_2 = xaAirLCloseBlk(xaAirLJumpTerm(hdrB, null, st1), __th_1);
      const __th_3 = xaAirLOpenBlkMut(hdrB, null, ["loop-header"], __th_2);
      return xaAirLEvalCond(
        head(args),
        env,
        bodyB,
        exitB,
        true,
        true,
        cons([sym("while-after-cond"), bodyB, exitB, tail(args), env, inTail, wantMv, hdrB], kstk),
        __th_3
      );
    }
  } else if (al_eq(hd, sym("__xa_setq"))) {
    if ((!((argc === 2n) && symbolp(head(args))))) {
      return xaAirLCont([sym("err"), "air-lower: __xa_setq requires var and expr"], kstk, st);
    } else {
      const nm = symbolToString(head(args));
      const vh = xaSbGetVal(nm, env);
      if ((!(pairp(vh) && al_eq(head(vh), sym("mut"))))) {
        return xaAirLCont([sym("err"), ("air-lower: __xa_setq on non-mutable or unbound var " + nm)], kstk, st);
      } else {
        return xaAirLEval(nth(1n, args), env, null, 1n, cons([sym("setq-val"), nth(1n, vh), inTail, wantMv], kstk), st);
      }
    }
  } else if (al_eq(hd, sym("__xa_raw_f64_struct"))) {
    if ((argc < 1n)) {
      return xaAirLCont([sym("err"), "air-lower: __xa_raw_f64_struct expects tag"], kstk, st);
    } else {
      return xaAirLEvalArgs(tail(args), env, sym("raw-f64-struct"), [head(args), inTail, wantMv], kstk, st);
    }
  } else if (al_eq(hd, sym("__xa_raw_i64_struct"))) {
    if ((argc < 1n)) {
      return xaAirLCont([sym("err"), "air-lower: __xa_raw_i64_struct expects tag"], kstk, st);
    } else {
      return xaAirLEvalArgs(tail(args), env, sym("raw-i64-struct"), [head(args), inTail, wantMv], kstk, st);
    }
  } else if (al_eq(hd, sym("__xa_raw_f64_ref"))) {
    if ((!(argc === 2n))) {
      return xaAirLCont([sym("err"), "air-lower: __xa_raw_f64_ref expects 2 args"], kstk, st);
    } else {
      const idxE = nth(1n, args);
      const ci = ((numberp(idxE) && (idxE >= 1n) && (idxE <= 6n)) ? idxE : null);
      const knf = ((ci === null) ? null : xaAirLKnownRawStructNf(120n, head(args), env, st));
      const evalList = ((ci === null) ? args : [head(args)]);
      return xaAirLEvalArgs(
        evalList,
        env,
        sym("raw-f64-ref"),
        [ci, inTail, wantMv, (numberp(knf) && al_bool((ci <= knf)))],
        kstk,
        st
      );
    }
  } else if (al_eq(hd, sym("__xa_raw_i64_ref"))) {
    if ((!(argc === 2n))) {
      return xaAirLCont([sym("err"), "air-lower: __xa_raw_i64_ref expects 2 args"], kstk, st);
    } else {
      const idxE = nth(1n, args);
      const ci = ((numberp(idxE) && (idxE >= 1n) && (idxE <= 6n)) ? idxE : null);
      const knf = ((ci === null) ? null : xaAirLKnownRawStructNf(152n, head(args), env, st));
      const evalList = ((ci === null) ? args : [head(args)]);
      return xaAirLEvalArgs(
        evalList,
        env,
        sym("raw-i64-ref"),
        [ci, inTail, wantMv, (numberp(knf) && al_bool((ci <= knf)))],
        kstk,
        st
      );
    }
  } else if ((al_eq(hd, sym("__xa_self_hdr")) && (argc === 1n))) {
    return xaAirLS1Open(head(args), env, inTail, wantMv, kstk, st);
  } else if (al_eq(hd, sym("__xa_lam_ret"))) {
    const nr = xaAirLEmitNil(st);
    return xaAirLReturn([sym("ok"), head(nr)], inTail, wantMv, kstk, tail(nr));
  } else if (al_eq(hd, sym("__xa_plain_vec_p"))) {
    if ((!(argc === 1n))) {
      return xaAirLCont([sym("err"), "air-lower: __xa_plain_vec_p expects 1 arg"], kstk, st);
    } else {
      return xaAirLEval(nth(0n, args), env, null, 1n, cons([sym("plain-vec-p"), inTail, wantMv], kstk), st);
    }
  } else if ((al_eq(hd, sym("__xa_raw_f64_struct_p")) || al_eq(hd, sym("__xa_raw_i64_struct_p")))) {
    const sub = (al_eq(hd, sym("__xa_raw_f64_struct_p")) ? 120n : 152n);
    const hn = symbolToString(hd);
    if ((!(argc === 3n))) {
      return xaAirLCont([sym("err"), ("air-lower: " + (hn + " expects 3 args"))], kstk, st);
    } else {
      const nf = nth(1n, args);
      const tagSym = xaAirLUnwrapTagSym(nth(2n, args));
      if (((!numberp(nf)) || f64p(nf) || (nf < 0n) || (!(al_truthy(xaAirLFixnumFits((nf + 1n))))))) {
        return xaAirLCont([sym("err"), ("air-lower: " + (hn + " expects valid field count"))], kstk, st);
      } else if ((!symbolp(tagSym))) {
        return xaAirLCont([sym("err"), ("air-lower: " + (hn + " expects quoted symbol tag"))], kstk, st);
      } else {
        return xaAirLEval(nth(0n, args), env, null, 1n, cons([sym("raw-struct-p"), sub, nf, tagSym, inTail, wantMv], kstk), st);
      }
    }
  } else {
    return xaAirLEvalCallRegion(hd, argc, args, env, fnSigs, inTail, wantMv, kstk, st);
  }
}

/** Lower lexical bindings, branches, sequencing and multiple-value forms via pointer-`eq` symbol dispatch. */
export function xaAirLEvalCallControl(expr: unknown, hd: unknown, argc: unknown, args: unknown, env: unknown, fnSigs: unknown, inTail: unknown, wantMv: unknown, kstk: unknown, st: unknown): unknown {
  if (al_eq(hd, sym("if"))) {
    if (((argc < 2n) || (argc > 3n))) {
      return xaAirLCont([sym("err"), "air-lower: if expects 2 or 3 arguments"], kstk, st);
    } else {
      const tst = nth(0n, args);
      const thn = nth(1n, args);
      const els = ((argc === 3n) ? nth(2n, args) : null);
      const brt = xaAirLFreshBlk("thn_", st);
      const thnB = head(brt);
      const bre = xaAirLFreshBlk("els_", tail(brt));
      const elsB = head(bre);
      const st1 = xaAirOptKbSpGuard(tst, env, thnB, tail(bre));
      const vg = xaVlinSvIfGuard(tst, env, fnSigs, st1);
      return xaAirLEvalCond(
        tst,
        env,
        thnB,
        elsB,
        true,
        true,
        cons([sym("if-after-test"), thnB, elsB, thn, els, env, inTail, wantMv, vg], kstk),
        st1
      );
    }
  } else if (al_eq(hd, sym("let"))) {
    if ((argc < 1n)) {
      return xaAirLCont([sym("err"), "air-lower: let requires bindings"], kstk, st);
    } else if ((!al_truthy(xaAirProperListP(head(args))))) {
      return xaAirLCont([sym("err"), "air-lower: let bindings must be proper list"], kstk, st);
    } else {
      const cr = xaAirLCheckLetBinds(head(args), new Map());
      if (al_truthy(xaAirErrP(cr))) {
        return xaAirLCont([sym("err"), tail(cr)], kstk, st);
      } else if ((head(args) === null)) {
        return xaAirLEvalSeq(tail(args), env, inTail, wantMv, kstk, st);
      } else {
        const b0 = xaAirLLetBindName(head(head(args)));
        return xaAirLEval(nth(1n, b0), env, null, 1n, cons([sym("let-rhs"), head(b0), tail(head(args)), null, tail(args), env, inTail, wantMv], kstk), st);
      }
    }
  } else if (al_eq(hd, sym("let*"))) {
    if ((argc < 1n)) {
      return xaAirLCont([sym("err"), "air-lower: let* requires bindings"], kstk, st);
    } else if ((!al_truthy(xaAirProperListP(head(args))))) {
      return xaAirLCont([sym("err"), "air-lower: let* bindings must be proper list"], kstk, st);
    } else if ((head(args) === null)) {
      return xaAirLEvalSeq(tail(args), env, inTail, wantMv, kstk, st);
    } else {
      const b0 = xaAirLLetBindName(head(head(args)));
      if ((b0 === null)) {
        return xaAirLCont([sym("err"), "air-lower: malformed let* binding"], kstk, st);
      } else {
        const k1 = (
          (xaAirLStSetqnames(st) === null)
            ? kstk
            : cons([sym("restore-mkeys"), xaAirLStMutkeys(st)], kstk)
        );
        return xaAirLEval(nth(1n, b0), env, null, 1n, cons([sym("letstar-rhs"), head(b0), tail(head(args)), tail(args), env, inTail, wantMv], k1), st);
      }
    }
  } else if (al_eq(hd, sym("cond"))) {
    if ((args === null)) {
      const nr = xaAirLEmitNil(st);
      return xaAirLReturn([sym("ok"), head(nr)], inTail, wantMv, kstk, tail(nr));
    } else {
      const brj = xaAirLFreshBlk("cdj_", st);
      const jblk = head(brj);
      const st1 = tail(brj);
      return xaAirLStepCondClause(args, env, inTail, wantMv, jblk, 0n, kstk, st1);
    }
  } else if (al_eq(hd, sym("and"))) {
    if ((args === null)) {
      const tr = xaAirLEmitT(st);
      return xaAirLReturn([sym("ok"), head(tr)], inTail, wantMv, kstk, tail(tr));
    } else if ((tail(args) === null)) {
      return xaAirLEval(head(args), env, inTail, wantMv, kstk, st);
    } else {
      const brj = xaAirLFreshBlk("anj_", st);
      const jblk = head(brj);
      const st1 = tail(brj);
      return xaAirLEval(head(args), env, null, 1n, cons([sym("and-next"), tail(args), env, inTail, wantMv, jblk, 0n], kstk), st1);
    }
  } else if (al_eq(hd, sym("or"))) {
    if ((args === null)) {
      const nr = xaAirLEmitNil(st);
      return xaAirLReturn([sym("ok"), head(nr)], inTail, wantMv, kstk, tail(nr));
    } else if ((tail(args) === null)) {
      return xaAirLEval(head(args), env, inTail, wantMv, kstk, st);
    } else {
      const brj = xaAirLFreshBlk("orj_", st);
      const jblk = head(brj);
      const st1 = tail(brj);
      return xaAirLEval(head(args), env, null, 1n, cons([sym("or-next"), tail(args), env, inTail, wantMv, jblk, 0n], kstk), st1);
    }
  } else if (al_eq(hd, sym("progn"))) {
    return xaAirLEvalSeq(args, env, inTail, wantMv, kstk, st);
  } else if (al_eq(hd, sym("case"))) {
    if ((argc < 1n)) {
      return xaAirLCont([sym("err"), "air-lower: case expects subject"], kstk, st);
    } else {
      return xaAirLEval(head(args), env, null, 1n, cons([sym("case-subj"), tail(args), env, inTail, wantMv], kstk), st);
    }
  } else if (al_eq(hd, sym("->>"))) {
    if ((argc < 1n)) {
      return xaAirLCont([sym("err"), "air-lower: ->> requires at least 1 argument"], kstk, st);
    } else {
      const vr = xaAirLValidateThreadSteps(tail(args));
      if (al_truthy(xaAirErrP(vr))) {
        return xaAirLCont([sym("err"), tail(vr)], kstk, st);
      } else if ((tail(args) === null)) {
        return xaAirLEval(head(args), env, inTail, wantMv, kstk, st);
      } else {
        return xaAirLEval(head(args), env, null, 1n, cons([sym("thread-step"), tail(args), env, inTail, wantMv], kstk), st);
      }
    }
  } else if (al_eq(hd, sym("values"))) {
    if ((argc > 8n)) {
      return xaAirLCont([sym("err"), "values: more than 8 return values not supported"], kstk, st);
    } else {
      return xaAirLEvalArgs(args, env, sym("values"), [inTail, wantMv], kstk, st);
    }
  } else if ((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind")))) {
    if (((argc < 2n) || (!al_truthy(xaAirProperListP(head(args)))))) {
      return xaAirLCont([sym("err"), "air-lower: mv-let requires var list and producer"], kstk, st);
    } else {
      const vars = head(args);
      const vr = xaAirLCheckMvVars(vars, new Map());
      if (al_truthy(xaAirErrP(vr))) {
        return xaAirLCont([sym("err"), tail(vr)], kstk, st);
      } else {
        const nv = xaListLen(vars);
        const prod = nth(1n, args);
        const body = tail(tail(args));
        return xaAirLEval(prod, env, null, ((nv > 8n) ? 8n : ((nv > 0n) ? nv : 1n)), cons([sym("mvlet-prod"), vars, nv, body, env, inTail, wantMv], kstk), st);
      }
    }
  } else {
    return xaAirLEvalCallLiteral(expr, hd, argc, args, env, fnSigs, inTail, wantMv, kstk, st);
  }
}

/** Lower regions and nonlocal returns, preserving ordinary call precedence when no special form matches. */
export function xaAirLEvalCallRegion(hd: unknown, argc: unknown, args: unknown, env: unknown, fnSigs: unknown, inTail: unknown, wantMv: unknown, kstk: unknown, st: unknown): unknown {
  if (al_eq(hd, sym("with-arena"))) {
    if ((args === null)) {
      const nr = xaAirLEmitNil(st);
      return xaAirLReturn([sym("ok"), head(nr)], inTail, wantMv, kstk, tail(nr));
    } else {
      const oldAd = xaAirLStAdepth(st);
      const st1 = xaAirLEmit0("h.arena.enter", null, st);
      const st2 = xaAirLStSetAdepth(st1, al_wrap((oldAd + 1n)));
      const bmv = (al_truthy(inTail) ? xaAirLRetcntCapacity(xaAirLStRetcnt(st2)) : wantMv);
      return xaAirLEvalSeq(args, env, null, bmv, cons([sym("arena-end"), oldAd, inTail, wantMv], kstk), st2);
    }
  } else if (al_eq(hd, sym("catch-return"))) {
    if ((args === null)) {
      const nr = xaAirLEmitNil(st);
      return xaAirLReturn([sym("ok"), head(nr)], inTail, wantMv, kstk, tail(nr));
    } else {
      const bmv = (al_truthy(inTail) ? xaAirLRetcntCapacity(xaAirLStRetcnt(st)) : wantMv);
      if ((bmv > 8n)) {
        return xaAirLCont([sym("err"), "air-lower: catch-return exceeds max 8 values"], kstk, st);
      } else {
        const brh = xaAirLFreshBlk("ch_", st);
        const hblk = head(brh);
        const brj = xaAirLFreshBlk("cj_", tail(brh));
        const jblk = head(brj);
        const st1 = tail(brj);
        const oldCs = xaAirLStCstack(st1);
        const curAd = xaAirLStAdepth(st1);
        const catchMkeys = xaAirLStMutkeys(st1);
        const preMvals = xaAirLStMutvals(st1);
        const st2 = xaAirLEmit0("h.catch.enter", [[sym("blk-ref"), hblk, null]], st1);
        const handler = ((bmv > 1n) ? hblk : null);
        const st3 = xaAirLStSetCstack(st2, cons([jblk, curAd, bmv, catchMkeys, handler], oldCs));
        return xaAirLEvalSeq(
          args,
          env,
          null,
          bmv,
          cons([sym("catch-end"), hblk, jblk, bmv, oldCs, inTail, wantMv, catchMkeys, preMvals], kstk),
          st3
        );
      }
    }
  } else if (al_eq(hd, sym("return-val"))) {
    const cs = xaAirLStCstack(st);
    if ((argc > 1n)) {
      return xaAirLCont([sym("err"), "air-lower: return-val expects at most 1 arg"], kstk, st);
    } else if ((args === null)) {
      const nr = xaAirLEmitNil(st);
      return xaAirLCont([sym("ok"), head(nr)], cons([sym("ret-val-done")], kstk), tail(nr));
    } else if ((!(cs === null))) {
      const cmv = nth(2n, head(cs));
      return xaAirLEval(head(args), env, null, cmv, cons([sym("ret-val-done")], kstk), st);
    } else {
      const rmv = xaAirLRetcntCapacity(xaAirLInferExprRetcnt(head(args), env, cons(fnSigs, true)));
      if ((rmv > 8n)) {
        return xaAirLCont([sym("err"), "air-lower: return-val exceeds max 8 return values"], kstk, st);
      } else {
        return xaAirLEval(head(args), env, null, rmv, cons([sym("ret-val-done")], kstk), st);
      }
    }
  } else {
    return xaAirLEvalCallPlanned(hd, symbolToString(hd), argc, args, env, fnSigs, inTail, wantMv, kstk, st);
  }
}

/** Plan and lower a non-special-form symbol-headed call (direct function, builtin, FBIP, or closure). */
export function xaAirLEvalCallPlanned(hd: unknown, hn: unknown, argc: unknown, args: unknown, env: unknown, fnSigs: unknown, inTail: unknown, wantMv: unknown, kstk: unknown, st: unknown): unknown {
  if (((argc > 1030n) && (!al_truthy(xaBiAliasP(hn))) && al_truthy(xaSbHasP(hn, env)))) {
    return xaAirLEval(xaAirLWideCallForm(hd, args), env, inTail, wantMv, kstk, st);
  } else if (((argc > 1031n) &&
    (al_equal(hn, "__xa_b_funcall") ||
      (al_equal(hn, "funcall") && (xaSbHasP(hn, env) === null) && (xaSbHasP(hn, fnSigs) === null))))) {
    return xaAirLEval(xaAirLWideCallForm(head(args), tail(args)), env, inTail, wantMv, kstk, st);
  } else {
    const pr = xaAirLPlanCallOpts(hn, argc, args, env, fnSigs, inTail, wantMv, xaAirLPureCloOkP(st));
    if (al_truthy(xaAirErrP(pr))) {
      return xaAirLCont([sym("err"), tail(pr)], kstk, st);
    } else {
      const plan = tail(pr);
      const tag = nth(0n, plan);
      const data = nth(1n, plan);
      if (al_eq(tag, sym("call-clo-sym"))) {
        return xaAirLEvalArgs(cons(hd, args), env, sym("call-clo"), data, kstk, st);
      } else if ((al_eq(tag, sym("prim-call-rt")) &&
        al_equal(nth(0n, data), "rt_b_funcall") &&
        pairp(args) &&
        symbolp(head(args)) &&
        (!(head(args) === null)) &&
        (!(al_eq(head(args), true))) &&
        al_truthy((() => {
          const fnm = symbolToString(head(args));
          const sig = ((al_truthy(xaBiAliasP(fnm)) || al_truthy(xaSbHasP(fnm, env))) ? null : xaSbGetVal(fnm, fnSigs));
          return (al_bool((!(sig === null))) && al_bool((xaListLen(tail(args)) === nth(0n, sig))));
        })()))) {
        const fnm = symbolToString(head(args));
        const sig = xaSbGetVal(fnm, fnSigs);
        return xaAirLEvalArgs(
          tail(args),
          env,
          sym("call-fn"),
          [fnm, nth(1n, sig), nth(2n, sig), inTail, wantMv, nth(3n, sig), nth(4n, sig)],
          kstk,
          st
        );
      } else if ((al_eq(tag, sym("prim-call-rt")) &&
        al_equal(nth(0n, data), "rt_b_apply") &&
        al_truthy(inTail) &&
        al_truthy(xaAirLApplySpreadP(args, env, fnSigs)))) {
        return xaAirLEval(cons(stringToSymbol("__xa_b_funcall"), xaAirLApplySpreadArgs(args, null)), env, inTail, wantMv, kstk, st);
      } else if ((al_eq(tag, sym("prim-call-rt")) &&
        al_equal(nth(0n, data), "rt_b_apply") &&
        (argc === 2n) &&
        al_truthy(xaAirLApplyVecP("apply", args, env, st)))) {
        return xaAirLEvalArgs(
          tail(args),
          env,
          sym("prim-call-rt"),
          ["rt_b_list_to_vec", null, inTail, wantMv],
          kstk,
          st
        );
      } else if ((al_eq(tag, sym("prim-call-rt")) &&
        al_equal(hn, "apply") &&
        al_truthy(inTail) &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_truthy(xaAirProperListP(args)) &&
        (xaListLen(args) <= 7n) &&
        (xaAirLStAdepth(st) === 0n) &&
        (xaAirLStCstack(st) === null) &&
        (al_truthy(xaAirLPureCloOkP(st)) ||
          (!(nth(1n, data) === null)) ||
          al_truthy(xaAirLDirectCalleeSymP(head(args), env, fnSigs))) &&
        al_truthy((() => {
          const tg = xaAirLTailRetguardKind(st);
          return (al_bool((tg === null)) || stringp(tg));
        })()))) {
        return xaAirLEval(xaAirLApplyDispatch(args, env, fnSigs), env, inTail, wantMv, kstk, st);
      } else if ((al_eq(tag, sym("prim-call-rt")) &&
        al_equal(nth(0n, data), "rt_b_f64") &&
        (argc === 1n) &&
        al_truthy((() => {
          const a0 = head(args);
          return (f64p(a0) ? true : (numberp(a0) ? xaAirLFixnumFits(a0) : null));
        })()))) {
        const a0 = head(args);
        const r = xaAirLEmitF64((f64p(a0) ? a0 : f64(a0)), st);
        return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, tail(r));
      } else if ((al_eq(tag, sym("prim-h")) &&
        (al_equal(nth(0n, data), "h.fx.shl") || al_equal(nth(0n, data), "h.fx.shr")) &&
        (argc === 2n) &&
        numberp(nth(1n, args)) &&
        (!(f64p(nth(1n, args)))) &&
        (!(al_equal(nth(1n, args), al_mod(nth(1n, args), 64n)))))) {
        return xaAirLEvalArgs([head(args), al_mod(nth(1n, args), 64n)], env, tag, data, kstk, st);
      } else if ((al_eq(tag, sym("prim-call-rt")) &&
        al_equal(nth(0n, data), "rt_b_reverse") &&
        (argc === 1n) &&
        al_truthy(xaAirLFbipVarP(0n, head(args), env, st)))) {
        return xaAirLEvalArgs(args, env, sym("prim-call-rt"), ["rt_fbip_reverse", null, inTail, wantMv], kstk, st);
      } else if ((al_eq(tag, sym("prim-h")) &&
        al_equal(nth(0n, data), "h.map.put") &&
        (argc === 3n) &&
        al_truthy(xaAirLFbipVarP(1n, head(args), env, st)))) {
        return xaAirLEvalArgs(args, env, sym("prim-call-rt"), ["rt_fbip_map_put", null, inTail, wantMv], kstk, st);
      } else if (((argc === 1n) &&
        ((al_eq(tag, sym("prim-h")) && al_equal(nth(0n, data), "h.vec.len")) ||
          (al_eq(tag, sym("prim-call-rt")) && al_equal(nth(0n, data), "rt_b_len"))) &&
        numberp(xaAirLKnownRawStructNf(104n, head(args), env, st)))) {
        const r = xaAirLEmitInt(xaAirLKnownRawStructNf(104n, head(args), env, st), st);
        return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, tail(r));
      } else if (((argc === 2n) &&
        ((al_eq(tag, sym("prim-h")) && al_equal(nth(0n, data), "h.vec.ref")) ||
          (al_eq(tag, sym("prim-call-rt")) && al_equal(nth(0n, data), "rt_b_at"))) &&
        numberp(nth(1n, args)) &&
        (!(f64p(nth(1n, args)))) &&
        al_truthy((() => {
          const kn = xaAirLKnownRawStructNf(104n, head(args), env, st);
          const idx = nth(1n, args);
          const isAt = al_eq(tag, sym("prim-call-rt"));
          return (
            numberp(kn)
              ? (
                ((idx >= 0n) && (idx < kn))
                  ? true
                  : (al_truthy(isAt) ? (al_bool((idx < 0n)) && al_bool(((kn + idx) >= 0n))) : null)
              )
              : null
          );
        })()))) {
        const kn = xaAirLKnownRawStructNf(104n, head(args), env, st);
        const idx = nth(1n, args);
        const slot = ((idx < 0n) ? al_wrap((kn + idx)) : idx);
        const vn = xaSbGetVal(symbolToString(head(args)), env);
        const r = xaAirLEmit1(
          "tv",
          "val",
          "l.load",
          [[sym("imm-type"), "val"], [sym("var"), vn], [sym("imm-i"), al_wrap((11n + al_wrap((8n * slot))))]],
          st
        );
        return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, tail(r));
      } else if (((al_eq(tag, sym("prim-h")) || al_eq(tag, sym("prim-call-rt"))) &&
        ((argc === 3n) ||
          al_truthy(stringEqAt(xaBiName(hn), 0n, "strbuf-")) ||
          (xaAirLRoUpdIdx(xaBiName(hn), argc) >= 0n) ||
          ((argc === 4n) && al_equal(xaBiName(hn), "u8-vec-fill")) ||
          ((argc === 5n) && al_equal(xaBiName(hn), "u8-vec-copy-str-2d"))) &&
        (!(xaAirLFbipUpdLbl(hn, args, env, st) === null)))) {
        return xaAirLEvalArgs(
          args,
          env,
          sym("prim-call-rt"),
          [
            xaAirLFbipUpdLbl(hn, args, env, st),
            (al_eq(tag, sym("prim-call-rt")) ? nth(1n, data) : null),
            inTail,
            wantMv
          ],
          kstk,
          st
        );
      } else if ((al_eq(tag, sym("prim-call-rt")) &&
        al_equal(nth(0n, data), "rt_b_send") &&
        (argc === 2n) &&
        (!(xaAirLSendMoveKind(nth(1n, args), env, st) === null)))) {
        return xaAirLEvalArgs(
          args,
          env,
          sym("prim-call-rt"),
          [
            "rt_b_send",
            nth(1n, data),
            inTail,
            wantMv,
            [["send-move", xaAirLSendMoveKind(nth(1n, args), env, st)]]
          ],
          kstk,
          st
        );
      } else {
        return xaAirLEvalArgs(args, env, tag, data, kstk, st);
      }
    }
  }
}

/**
 * Packed vector kind ("i64-vec" or "f64-vec") of a uniquely owned `send` message, else nil. Only stock-inert
 * metadata: the `send-move` attr it yields is read solely by the opt-in ACR pass (`rt_acr_send_move`).
 */
export function xaAirLSendMoveKind(e: unknown, env: unknown, st: unknown): unknown {
  const ub = xaAirLUniqExprBase(e, env, st);
  if ((al_equal(ub, "i64-vec") || al_equal(ub, "f64-vec"))) {
    return ub;
  } else {
    return null;
  }
}

/**
 * Test whether symbol expression `arg-expr` resolves in `env` to an unshadowed FBIP linear-ownership parameter
 * in slot `kind-idx` (0=rlin, 1=mlin) of the current function's FBIP table.
 */
export function xaAirLFbipVarP(kindIdx: unknown, argExpr: unknown, env: unknown, st: unknown): unknown {
  const fb = xaAirLStFbip(st);
  if (((fb === null) || (!symbolp(argExpr)))) {
    return null;
  } else {
    const fm = nth(kindIdx, fb);
    if ((fm === null)) {
      return null;
    } else {
      const vh = xaSbGetVal(symbolToString(argExpr), env);
      return (stringp(vh) ? xaSbHasP(vh, fm) : null);
    }
  }
}

/** Element `i` of a list, or nil past its end. */
export function xaAirLNthOrNil(xs: unknown, i: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if ((i <= 0n)) {
    return head(xs);
  } else {
    return xaAirLNthOrNil(tail(xs), al_wrap((i - 1n)));
  }
}

/**
 * The function's FBIP slot `(rlin-map mlin-map known-struct-map uniq-map uniq-pending uret-tbl)` with element `i`
 * replaced.
 */
export function xaAirLStSetFbipAt(st: unknown, i: unknown, v: unknown): unknown {
  const fb = xaAirLStFbip(st);
  return xaAirLStSetFbip(
    st,
    [
      ((i === 0n) ? v : xaAirLNthOrNil(fb, 0n)),
      ((i === 1n) ? v : xaAirLNthOrNil(fb, 1n)),
      ((i === 2n) ? v : xaAirLNthOrNil(fb, 2n)),
      ((i === 3n) ? v : xaAirLNthOrNil(fb, 3n)),
      ((i === 4n) ? v : xaAirLNthOrNil(fb, 4n)),
      ((i === 5n) ? v : xaAirLNthOrNil(fb, 5n))
    ]
  );
}

/**
 * Key of a uniquely owned binding: the variable name and the SSA value it is bound to (so an alias under another
 * name, or a rebinding, never inherits the ownership).
 */
export function xaAirLUniqKey(nm: unknown, v: unknown): unknown {
  return (nm + (" " + v));
}

/**
 * Record that the `__xa_uniq` (`!T` let initializer) result `v` owns a container of `base` at the current arena
 * depth; the binding that receives it (`xa-air-l-uniq-bind`) claims the ownership.
 */
export function xaAirLUniqPend(st: unknown, v: unknown, base: unknown): unknown {
  const pm = xaAirLNthOrNil(xaAirLStFbip(st), 4n);
  return xaAirLStSetFbipAt(st, 4n, xaSbPut(v, cons(base, xaAirLStAdepth(st)), ((pm === null) ? new Map() : pm)));
}

/**
 * Track unique ownership through a lexical binding of `nm` to `v`, mirroring the `__u:` entries: binding a
 * pending `__xa_uniq` result makes `nm` its owner; any other binding of `nm` to `v` drops a stale ownership.
 */
export function xaAirLUniqBind(st: unknown, nm: unknown, v: unknown): unknown {
  const fb = xaAirLStFbip(st);
  const um = xaAirLNthOrNil(fb, 3n);
  const pm = xaAirLNthOrNil(fb, 4n);
  if ((!stringp(v))) {
    return st;
  } else if (((!(pm === null)) && al_truthy(xaSbHasP(v, pm)))) {
    return xaAirLStSetFbipAt(xaAirLStSetFbipAt(st, 4n, mapDel(pm, v)), 3n, xaSbPut(xaAirLUniqKey(nm, v), xaSbGetVal(v, pm), ((um === null) ? new Map() : um)));
  } else if (((!(um === null)) && al_truthy(xaSbHasP(xaAirLUniqKey(nm, v), um)))) {
    return xaAirLStSetFbipAt(st, 3n, mapDel(um, xaAirLUniqKey(nm, v)));
  } else {
    return st;
  }
}

/**
 * Carry the ownership facts of SSA value `v` bound to `sym` onto its flow refinement `nv` (the same object, which the
 * branch now binds to `sym` instead): `-O2` linear-ownership membership (slots 0 and 1) and a `!T` owner entry (slot 3),
 * so a guarded record parameter refined to kind `map` still updates in place.
 */
export function xaAirLRefineOwnCopy(sym_2: unknown, v: unknown, nv: unknown, st: unknown): unknown {
  const fb = xaAirLStFbip(st);
  const rm = xaAirLNthOrNil(fb, 0n);
  const mm = xaAirLNthOrNil(fb, 1n);
  const um = xaAirLNthOrNil(fb, 3n);
  const uk = xaAirLUniqKey(sym_2, v);
  const st1 = (
    ((!(rm === null)) && al_truthy(xaSbHasP(v, rm)))
      ? xaAirLStSetFbipAt(st, 0n, xaSbPut(nv, true, rm))
      : st
  );
  const st2 = (
    ((!(mm === null)) && al_truthy(xaSbHasP(v, mm)))
      ? xaAirLStSetFbipAt(st1, 1n, xaSbPut(nv, true, mm))
      : st1
  );
  if (((!(um === null)) && al_truthy(xaSbHasP(uk, um)))) {
    return xaAirLStSetFbipAt(st2, 3n, xaSbPut(xaAirLUniqKey(sym_2, nv), xaSbGetVal(uk, um), um));
  } else {
    return st2;
  }
}

/** Container kind owned by the immutable variable `e` names in `env`, when it was created at the current arena depth. */
export function xaAirLUniqSymBase(e: unknown, env: unknown, st: unknown): unknown {
  const um = xaAirLNthOrNil(xaAirLStFbip(st), 3n);
  if (((um === null) || (!symbolp(e)) || (e === null) || al_eq(e, true))) {
    return null;
  } else {
    const nm = symbolToString(e);
    const vh = xaSbGetVal(nm, env);
    const ent = (stringp(vh) ? xaSbGetVal(xaAirLUniqKey(nm, vh), um) : null);
    if ((pairp(ent) && al_equal(tail(ent), xaAirLStAdepth(st)))) {
      return head(ent);
    } else {
      return null;
    }
  }
}

/**
 * Builtins always allocating a fresh container (any even-arity `map` literal, as xa-uq-fresh-prod-type), mapped to its
 * kind, else nil.
 */
export function xaAirLUniqFreshBase(bn: unknown, argc: unknown): unknown {
  if (((argc === 1n) && al_equal(bn, "strbuf-new"))) {
    return "strbuf";
  } else if ((al_equal(bn, "vec") || ((argc === 2n) && al_equal(bn, "vec-make")))) {
    return "vec";
  } else if (((al_equal(bn, "make-map") && (argc === 0n)) ||
    (al_equal(bn, "map") && (al_mod(argc, 2n) === 0n)))) {
    return "map";
  } else if ((((argc === 2n) && (al_equal(bn, "i64-vec-make") || al_equal(bn, "ffi-read-i64-vec"))) ||
    ((argc === 1n) && al_equal(bn, "i64-vec-from-list")))) {
    return "i64-vec";
  } else if ((((argc === 1n) && al_equal(bn, "f64-vec-from-list")) ||
    ((argc === 2n) &&
      (al_equal(bn, "f64-vec-make") ||
        al_equal(bn, "f64-vec-add") ||
        al_equal(bn, "f64-vec-mul") ||
        al_equal(bn, "f64-vec-scale") ||
        al_equal(bn, "ffi-read-f64-vec"))))) {
    return "f64-vec";
  } else if ((((argc === 1n) && al_equal(bn, "f32-vec-from-list")) ||
    ((argc === 2n) &&
      (al_equal(bn, "f32-vec-make") || al_equal(bn, "f32-vec-add") || al_equal(bn, "f32-vec-scale"))))) {
    return "f32-vec";
  } else if ((((argc === 1n) && al_equal(bn, "i32-vec-from-list")) ||
    ((argc === 2n) && (al_equal(bn, "i32-vec-make") || al_equal(bn, "i32-vec-add"))))) {
    return "i32-vec";
  } else if ((((argc === 1n) && al_equal(bn, "u8-vec-from-list")) ||
    ((argc === 2n) &&
      (al_equal(bn, "u8-vec-make") ||
        al_equal(bn, "ffi-read-bytes") ||
        al_equal(bn, "sys-fd-read-bytes"))))) {
    return "u8-vec";
  } else {
    return null;
  }
}

/**
 * Index of the packed vector an in-place SIMD builtin updates and returns (the trailing out f64-vec of the f32
 * gather-dot builtins, the leading f64-vec of the f64 beam builtins and beam step, the leading i32-vec of the
 * diversity selection, the destination u8-vec of `u8-vec-blit-2d`), else -1.
 */
export function xaAirLRoUpdIdx(bn: unknown, argc: unknown): unknown {
  if (((argc === 8n) && al_equal(bn, "f32-vec-dot-batch"))) {
    return 7n;
  } else if (((argc === 9n) && al_equal(bn, "ext-bytes-f32-dot-batch"))) {
    return 8n;
  } else if (((argc === 4n) && al_equal(bn, "ext-bytes-f32-beam-search"))) {
    return 3n;
  } else if (((argc === 9n) && al_equal(bn, "u8-vec-png-unfilter-row"))) {
    return 2n;
  } else if ((((argc === 8n) && al_equal(bn, "u8-vec-byte-op")) ||
    ((argc === 6n) && (al_equal(bn, "i32-vec-vp8l-xform") || al_equal(bn, "u8-vec-vp8-lpf"))))) {
    return 1n;
  } else if ((((argc === 8n) &&
      (al_equal(bn, "u8-vec-blit-2d") ||
        al_equal(bn, "u8-vec-macc-u8") ||
        al_equal(bn, "u8-vec-resample-h") ||
        al_equal(bn, "u8-vec-resample-v16"))) ||
    ((argc === 7n) &&
      (al_equal(bn, "u8-vec-deinterleave") ||
        al_equal(bn, "u8-vec-interleave") ||
        al_equal(bn, "secret-slot-aead-seal-into") ||
        al_equal(bn, "secret-slot-aead-open-into") ||
        al_equal(bn, "i32-vec-argon2-fill-block") ||
        al_equal(bn, "i64-vec-jpeg-fdct8x8"))) ||
    ((argc === 6n) && (al_equal(bn, "u8-vec-lut256") || al_equal(bn, "u8-vec-swizzle4"))) ||
    ((argc === 5n) && (al_equal(bn, "u8-vec-copy") || al_equal(bn, "i32-vec-jpeg-idct8x8"))))) {
    return 0n;
  } else if (((argc === 7n) && al_equal(bn, "f32-vec-dot-rows"))) {
    return 6n;
  } else if (((argc === 6n) && (al_equal(bn, "u8-vec-hamming-rows") || al_equal(bn, "u8-vec-adc-rows")))) {
    return 5n;
  } else if ((((argc === 4n) && al_equal(bn, "f64-beam-reset")) ||
    ((argc === 7n) && al_equal(bn, "f64-beam-merge")) ||
    ((argc === 2n) && al_equal(bn, "f64-beam-pop")) ||
    ((argc === 3n) && al_equal(bn, "f64-beam-sort")) ||
    ((argc === 10n) && al_equal(bn, "f32-vec-rng-select")) ||
    ((argc === 10n) && al_equal(bn, "f32-beam-step")) ||
    ((argc === 10n) && al_equal(bn, "f32-beam-search")) ||
    ((argc === 4n) &&
      (al_equal(bn, "i64-vec-ntt") || al_equal(bn, "i64-vec-pqmul") || al_equal(bn, "i64-vec-ecc"))))) {
    return 0n;
  } else {
    return -1n;
  }
}

/**
 * Packed vector kind an xa-air-l-ro-upd-idx builtin updates: i32-vec for the diversity selection, i64-vec for
 * `i64-vec-ntt`, `i64-vec-pqmul` and `i64-vec-ecc`, u8-vec for `u8-vec-blit-2d` and `u8-vec-copy`, else f64-vec.
 */
export function xaAirLRoUpdBase(bn: unknown): unknown {
  if ((al_equal(bn, "f32-vec-rng-select") ||
    al_equal(bn, "u8-vec-resample-h") ||
    al_equal(bn, "i32-vec-argon2-fill-block") ||
    al_equal(bn, "i32-vec-vp8l-xform") ||
    al_equal(bn, "i32-vec-jpeg-idct8x8"))) {
    return "i32-vec";
  } else if ((al_equal(bn, "u8-vec-blit-2d") ||
    al_equal(bn, "u8-vec-copy") ||
    al_equal(bn, "u8-vec-byte-op") ||
    al_equal(bn, "u8-vec-lut256") ||
    al_equal(bn, "u8-vec-swizzle4") ||
    al_equal(bn, "u8-vec-deinterleave") ||
    al_equal(bn, "u8-vec-interleave") ||
    al_equal(bn, "u8-vec-macc-u8") ||
    al_equal(bn, "u8-vec-resample-v16") ||
    al_equal(bn, "u8-vec-png-unfilter-row") ||
    al_equal(bn, "u8-vec-vp8-lpf") ||
    al_equal(bn, "secret-slot-aead-seal-into") ||
    al_equal(bn, "secret-slot-aead-open-into"))) {
    return "u8-vec";
  } else if ((al_equal(bn, "i64-vec-ntt") ||
    al_equal(bn, "i64-vec-pqmul") ||
    al_equal(bn, "i64-vec-ecc") ||
    al_equal(bn, "i64-vec-jpeg-fdct8x8"))) {
    return "i64-vec";
  } else {
    return "f64-vec";
  }
}

/** Argument index of the container an ownership-preserving update builtin returns, else -1. */
export function xaAirLUniqUpdIdx(bn: unknown, argc: unknown): unknown {
  if ((al_truthy(xaStrbufUpdateP(bn, argc)) || ((argc === 1n) && al_equal(bn, "strbuf-clear!")))) {
    return 0n;
  } else if (((argc === 3n) && al_equal(bn, "f64-vec-axpy"))) {
    return 2n;
  } else if ((xaAirLRoUpdIdx(bn, argc) >= 0n)) {
    return xaAirLRoUpdIdx(bn, argc);
  } else if (((argc === 3n) &&
    (al_equal(bn, "put") ||
      al_equal(bn, "vec-set") ||
      al_equal(bn, "i64-vec-set") ||
      al_equal(bn, "f64-vec-set") ||
      al_equal(bn, "f32-vec-set") ||
      al_equal(bn, "i32-vec-set") ||
      al_equal(bn, "u8-vec-set") ||
      al_equal(bn, "u8-vec-set-u16") ||
      al_equal(bn, "u8-vec-set-u32") ||
      al_equal(bn, "u8-vec-set-u56") ||
      al_equal(bn, "u8-vec-copy-str") ||
      al_equal(bn, "map-put") ||
      al_equal(bn, "ffi-read-f64-vec-into!")))) {
    return 0n;
  } else if (((argc === 4n) && al_equal(bn, "u8-vec-fill"))) {
    return 0n;
  } else if (((argc === 5n) && al_equal(bn, "u8-vec-copy-str-2d"))) {
    return 0n;
  } else {
    return -1n;
  }
}

/**
 * Container kind of a uniquely owned value an expression yields: an owning variable, a `__xa_uniq` initializer, a
 * fresh-container builtin, a direct call of a `!T`-returning module function, an update chain on one, or an
 * `if`/`cond`/`case`/`progn`/`let`/`let*`/`mv-let` join (an ADT `match` expansion included) whose every value arm
 * yields that kind (the uniqueness checker's `ufresh` join, where each arm consumes its owner); else nil.
 */
export function xaAirLUniqExprBase(e: unknown, env: unknown, st: unknown): unknown {
  return xaAirLUniqWalk([cons(e, null)], null, env, st);
}

/**
 * `(apply vec ...)` calling the builtin `vec` (its `__xa_b_vec` alias, or a bare `vec` no binding or module function
 * shadows): rt_b_apply then always returns a freshly allocated vector, matching xa-uq-apply-vec-p.
 */
export function xaAirLApplyVecP(bn: unknown, args: unknown, env: unknown, st: unknown): unknown {
  return (
    al_equal(bn, "apply")
      ? (
        pairp(args)
          ? (
            pairp(tail(args))
              ? (
                symbolp(head(args))
                  ? (
                    (!(head(args) === null))
                      ? (() => {
                        const fnm = symbolToString(head(args));
                        return (
                          al_equal(fnm, "__xa_b_vec") ||
                          (
                            al_equal(fnm, "vec") &&
                            (
                              al_bool((!(al_truthy(xaSbHasP(fnm, env))))) &&
                              al_bool((!(al_truthy(xaSbHasP(fnm, xaAirLStFnsigs(st))))))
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
      )
      : null
  );
}

/**
 * Container kind a direct call of module function `hn` returns uniquely: its declared `!T` return base in the
 * uniqueness table (FBIP slot 5), whose checker proved every result of that body an unaliased unique value, else nil.
 */
export function xaAirLUniqCallBase(hn: unknown, st: unknown): unknown {
  const ut = xaAirLNthOrNil(xaAirLStFbip(st), 5n);
  if ((ut === null)) {
    return null;
  } else {
    const uhit = xaUqUtblGet(hn, ut);
    const ru = ((pairp(uhit) && pairp(tail(uhit))) ? tail(tail(uhit)) : null);
    if ((stringp(ru) && al_truthy(xaTypeFbipBaseP(ru)))) {
      return ru;
    } else {
      return null;
    }
  }
}

/**
 * Lambda lowering state `st-lam` given the enclosing function's uniqueness table, so a `!T`-returning call result
 * inside the closure body also updates in place (the closure's own ownership maps start empty).
 */
export function xaAirLStInheritUret(st: unknown, stLam: unknown): unknown {
  const ut = xaAirLNthOrNil(xaAirLStFbip(st), 5n);
  const km = (al_truthy(xaVlinSvNotcP(st)) ? xaSbPut(" ?notc", true, new Map()) : null);
  if (((ut === null) && (km === null))) {
    return stLam;
  } else {
    return xaAirLStSetFbip(stLam, [null, null, km, null, null, ut]);
  }
}

/**
 * In-place `rt_fbip_*` routine for an update on a uniquely owned container, else nil. A uniquely owned builder's
 * `strbuf-to-str` gets the consuming `rt_fbip_strbuf_to_str`, which xa-air-sbf-fn keeps only where the builder is
 * dead after the call.
 */
export function xaAirLFbipUpdLbl(hn: unknown, args: unknown, env: unknown, st: unknown): unknown {
  const bn = xaBiName(hn);
  if ((al_truthy(stringEqAt(bn, 0n, "strbuf-")) &&
    (al_truthy(xaStrbufUpdateP(bn, xaListLen(args))) ||
      ((al_equal(bn, "strbuf-clear!") || al_equal(bn, "strbuf-to-str")) && (xaListLen(args) === 1n))))) {
    if (al_equal(xaAirLUniqExprBase(head(args), env, st), "strbuf")) {
      return ("rt_fbip" + al_sub((nth(1n, xaBuiltinInfo(bn))), 4n, al_len(nth(1n, xaBuiltinInfo(bn)))));
    } else {
      return null;
    }
  } else if (al_equal(bn, "put")) {
    const ub = xaAirLUniqExprBase(head(args), env, st);
    if (al_equal(ub, "map")) {
      return "rt_fbip_map_put";
    } else if (al_equal(ub, "i64-vec")) {
      return "rt_fbip_i64_vec_set";
    } else if (al_equal(ub, "f64-vec")) {
      return "rt_fbip_f64_vec_set";
    } else if (al_equal(ub, "f32-vec")) {
      return "rt_fbip_f32_vec_set";
    } else if (al_equal(ub, "i32-vec")) {
      return "rt_fbip_i32_vec_set";
    } else if (al_equal(ub, "u8-vec")) {
      return "rt_fbip_u8_vec_set";
    } else if (al_equal(ub, "vec")) {
      return "rt_fbip_vec_set";
    } else {
      return null;
    }
  } else if (al_equal(bn, "f64-vec-axpy")) {
    if ((xaAirLUniqExprBase(nth(2n, args), env, st) === null)) {
      return null;
    } else {
      return "rt_fbip_f64_vec_axpy";
    }
  } else if ((xaAirLRoUpdIdx(bn, xaListLen(args)) >= 0n)) {
    if (al_equal(xaAirLUniqExprBase(nth(xaAirLRoUpdIdx(bn, xaListLen(args)), args), env, st), xaAirLRoUpdBase(bn))) {
      return ("rt_fbip_" + al_sub((nth(1n, xaBuiltinInfo(bn))), 5n, al_len(nth(1n, xaBuiltinInfo(bn)))));
    } else {
      return null;
    }
  } else if (al_equal(bn, "u8-vec-copy-str")) {
    if (al_equal(xaAirLUniqExprBase(head(args), env, st), "u8-vec")) {
      return "rt_fbip_u8_vec_copy_str";
    } else {
      return null;
    }
  } else if (al_equal(bn, "u8-vec-copy-str-2d")) {
    if (al_equal(xaAirLUniqExprBase(head(args), env, st), "u8-vec")) {
      return "rt_fbip_u8_vec_copy_str_2d";
    } else {
      return null;
    }
  } else if (al_equal(bn, "u8-vec-fill")) {
    if (al_equal(xaAirLUniqExprBase(head(args), env, st), "u8-vec")) {
      return "rt_fbip_u8_vec_fill";
    } else {
      return null;
    }
  } else if ((al_equal(bn, "u8-vec-set-u16") ||
    al_equal(bn, "u8-vec-set-u32") ||
    al_equal(bn, "u8-vec-set-u56"))) {
    if (al_equal(xaAirLUniqExprBase(head(args), env, st), "u8-vec")) {
      return ("rt_fbip_" + al_sub((nth(1n, xaBuiltinInfo(bn))), 5n, al_len(nth(1n, xaBuiltinInfo(bn)))));
    } else {
      return null;
    }
  } else if (al_equal(bn, "ffi-read-f64-vec-into!")) {
    if (al_equal(xaAirLUniqExprBase(head(args), env, st), "f64-vec")) {
      return "rt_fbip_ffi_read_f64_vec_into";
    } else {
      return null;
    }
  } else if ((!(al_equal(bn, "vec-set") ||
    al_equal(bn, "i64-vec-set") ||
    al_equal(bn, "f64-vec-set") ||
    al_equal(bn, "f32-vec-set") ||
    al_equal(bn, "i32-vec-set") ||
    al_equal(bn, "u8-vec-set") ||
    al_equal(bn, "map-put")))) {
    return null;
  } else if ((xaAirLUniqExprBase(head(args), env, st) === null)) {
    return null;
  } else if (al_equal(bn, "vec-set")) {
    return "rt_fbip_vec_set";
  } else if (al_equal(bn, "map-put")) {
    return "rt_fbip_map_put";
  } else {
    return ("rt_fbip_" + (al_sub(bn, 0n, al_wrap((al_len(bn) - 8n))) + "_vec_set"));
  }
}

/** Map a list of certified FBIP parameter names through the function's entry environment into SSA-name lookup maps. */
export function xaAirLFbipBindMap(pnames: unknown, env: unknown, acc: unknown): unknown {
  if ((pnames === null)) {
    return acc;
  } else {
    const vh = xaSbGetVal(head(pnames), env);
    return xaAirLFbipBindMap(tail(pnames), env, (stringp(vh) ? xaSbPut(vh, true, acc) : acc));
  }
}

/** Collect certified FBIP linear-ownership parameter names `(rlin-names mlin-names)` for `fname` from `-O2` `lintbl`. */
export function xaAirLCmodFbipPnamesLoop(fname: unknown, pnames: unknown, cmod: unknown, rAcc: unknown, mAcc: unknown): unknown {
  if ((pnames === null)) {
    if (((rAcc === null) && (mAcc === null))) {
      return null;
    } else {
      return [rAcc, mAcc];
    }
  } else {
    const pn = head(pnames);
    return xaAirLCmodFbipPnamesLoop(fname, tail(pnames), cmod, (al_truthy(xaO2ParamRlinP(fname, pn, cmod)) ? cons(pn, rAcc) : rAcc), (al_truthy(xaO2ParamMlinP(fname, pn, cmod)) ? cons(pn, mAcc) : mAcc));
  }
}

/**
 * Desugar of a tail (apply f p1..pk L) with runtime list L. f/p/L are evaluated once, in order.
 * Synthesize a numbered temporary symbol (`pfx + i`) used in tail `apply` desugaring.
 */
export function xaAirLApSym(pfx: unknown, i: unknown): unknown {
  return stringToSymbol((pfx + numberToString(i)));
}

/** Generate a list of `n` numbered temporary parameter symbols for tail `apply` prefix arguments. */
export function xaAirLApNames(pfx: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaAirLApNames(pfx, al_wrap((i + 1n)), n, cons(xaAirLApSym(pfx, i), acc));
  }
}

/** Pair temporary symbols with prefix argument expressions into `let*` binding forms. */
export function xaAirLApBinds(names: unknown, exprs: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    return xaAirLApBinds(tail(names), tail(exprs), cons([head(names), head(exprs)], acc));
  }
}

/**
 * (cdr^i lv)
 * Build nested `__xa_b_cdr` calls indexing the i-th tail of a runtime `apply` argument list.
 */
export function xaAirLApTailExpr(lv: unknown, i: unknown): unknown {
  if ((i === 0n)) {
    return lv;
  } else {
    return xaAirLApTailExpr([stringToSymbol("__xa_b_cdr"), lv], al_wrap((i - 1n)));
  }
}

/** Build `(__xa_b_car (cdr^i lv))` extraction forms for elements `0..n-1` of a runtime `apply` list. */
export function xaAirLApElems(lv: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaAirLApElems(lv, al_wrap((i + 1n)), n, cons([stringToSymbol("__xa_b_car"), xaAirLApTailExpr(lv, i)], acc));
  }
}

/** Build `(__xa_b_pairp (cdr^i lv))` guards verifying a runtime `apply` list has at least `n` cons cells. */
export function xaAirLApPairs(lv: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaAirLApPairs(lv, al_wrap((i + 1n)), n, cons([stringToSymbol("__xa_b_pairp"), xaAirLApTailExpr(lv, i)], acc));
  }
}

/** Construct one `cond` branch matching an exact `n`-element runtime list and tail-calling via `__xa_b_funcall`. */
export function xaAirLApClause(fv: unknown, pnames: unknown, lv: unknown, n: unknown): unknown {
  return [
    cons(
      stringToSymbol("and"),
      append(xaAirLApPairs(lv, 0n, n, null), [[stringToSymbol("__xa_b_null"), xaAirLApTailExpr(lv, n)]])
    ),
    cons(stringToSymbol("__xa_b_funcall"), cons(fv, append(pnames, xaAirLApElems(lv, 0n, n, null))))
  ];
}

/** Generate `cond` dispatch clauses for runtime `apply` list lengths from `n` up to `max`. */
export function xaAirLApClauses(fv: unknown, pnames: unknown, lv: unknown, n: unknown, max_2: unknown, acc: unknown): unknown {
  if ((n > max_2)) {
    return reverse(acc);
  } else {
    return xaAirLApClauses(fv, pnames, lv, al_wrap((n + 1n)), max_2, cons(xaAirLApClause(fv, pnames, lv, n), acc));
  }
}

/**
 * Desugar a tail `(apply f p1..pk L)` into a `let*` + `cond` dispatching list lengths up to 6 total args
 * to guaranteed tail `__xa_b_funcall` calls.
 */
export function xaAirLApplyDispatch(args: unknown, env: unknown, fnSigs: unknown): unknown {
  const f = head(args);
  const k = al_wrap((xaListLen(args) - 2n));
  const ps = tail(reverse(tail(reverse(args))));
  const lexpr = head(reverse(args));
  const direct = xaAirLDirectCalleeSymP(f, env, fnSigs);
  const fsym = stringToSymbol("__xa_ap_f");
  const fv = (al_truthy(direct) ? f : fsym);
  const pnames = xaAirLApNames("__xa_ap_a", 0n, k, null);
  const lv = stringToSymbol("__xa_ap_l");
  const binds = append(
    (al_truthy(direct) ? null : [[fsym, f]]),
    append(xaAirLApBinds(pnames, ps, null), [[lv, lexpr]])
  );
  const clauses = xaAirLApClauses(fv, pnames, lv, 0n, al_wrap((6n - k)), null);
  const fallback = [1n, cons(stringToSymbol("__xa_b_apply"), cons(fv, append(pnames, [lv])))];
  return [stringToSymbol("let*"), binds, cons(stringToSymbol("cond"), append(clauses, [fallback]))];
}

/** (apply f p... (list e...)) whose last argument is a literal (list ...) call of the builtin list */
export function xaAirLApplySpreadP(args: unknown, env: unknown, fnSigs: unknown): unknown {
  return (
    pairp(args)
      ? (
        pairp(tail(args))
          ? (
            al_truthy(xaAirProperListP(args))
              ? (() => {
                const l = head(reverse(args));
                return (
                  pairp(l)
                    ? (
                      al_truthy(xaAirProperListP(l))
                        ? (
                          symbolp(head(l)) &&
                          (
                            al_equal(symbolToString(head(l)), "list") &&
                            (
                              al_bool((xaSbHasP("list", env) === null)) &&
                              (
                                al_bool((xaSbHasP("list", fnSigs) === null)) &&
                                al_bool((al_wrap((xaListLen(args) + xaListLen(tail(l)))) <= 1031n))
                              )
                            )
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
  );
}

/** Splice the trailing literal `(list ...)` elements directly into the preceding `apply` argument list. */
export function xaAirLApplySpreadArgs(args: unknown, acc: unknown): unknown {
  if ((tail(args) === null)) {
    return append(reverse(acc), tail(head(args)));
  } else {
    return xaAirLApplySpreadArgs(tail(args), cons(head(args), acc));
  }
}

/** Populate a `name -> retcnt` map by iterating over all keys of the module function signature table. */
export function xaAirLFnsigsRetmapKeys(ks: unknown, fnSigs: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    const k = head(ks);
    const sig = xaSbGetVal(k, fnSigs);
    return xaAirLFnsigsRetmapKeys(tail(ks), fnSigs, (pairp(sig) ? xaSbPut(k, nth(1n, sig), m) : m));
  }
}

/** Project the module `fn-sigs` table down to a `name -> retcnt` map for return-arity inference. */
export function xaAirLFnsigsToRetmap(fnSigs: unknown): unknown {
  return xaAirLFnsigsRetmapKeys(mapKeys(fnSigs), fnSigs, new Map());
}

/**
 * Check whether a symbol name denotes any recognized builtin or primitive (used for first-class builtin
 * closure references and purity checks).
 */
export function xaAirLBuiltinSymP(hn: unknown): unknown {
  return (
    al_bool((!(xaAirLPredKind(hn) === null))) ||
    (
      al_bool((!(xaAirLCmpOp(hn) === null))) ||
      (
        al_bool((!(xaAirLUnaryHOp(hn) === null))) ||
        (
          al_bool((!(xaAirLCompoundPairOps(hn) === null))) ||
          (
            al_bool((!(xaAirLBinaryHOp(hn) === null))) ||
            (
              al_bool((!(xaAirLTernaryHOp(hn) === null))) ||
              (
                al_bool((!(xaAirLRtBuiltin(hn) === null))) ||
                (
                  al_equal(hn, "+") ||
                  (
                    al_equal(hn, "-") ||
                    (
                      al_equal(hn, "*") ||
                      (
                        al_equal(hn, "/") ||
                        (
                          al_equal(hn, "fx-") ||
                          (
                            al_equal(hn, "list") ||
                            (
                              al_equal(hn, "vec") ||
                              (
                                al_equal(hn, "map") ||
                                (
                                  al_equal(hn, "cat") ||
                                  (
                                    al_equal(hn, "string-append") ||
                                    (
                                      al_equal(hn, "not") ||
                                      (al_equal(hn, "null") || (al_equal(hn, "error") || al_equal(hn, "__xa_contract_fail")))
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
  );
}

/**
 * Main AST expression lowering entry: emit constants, resolve variables/functions/builtins as values, or
 * dispatch list forms to `xa-air-l-eval-call`.
 */
export function xaAirLEval(expr: unknown, env: unknown, inTail: unknown, wantMv: unknown, kstk: unknown, st: unknown): unknown {
  if ((expr === null)) {
    const r = xaAirLEmitNil(st);
    return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, tail(r));
  } else if ((al_eq(expr, true) && (xaSbHasP("t", env) === null))) {
    const r = xaAirLEmitT(st);
    return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, tail(r));
  } else if (numberp(expr)) {
    const r = xaAirLEmitInt(expr, st);
    return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, tail(r));
  } else if (f64p(expr)) {
    const r = xaAirLEmitF64(expr, st);
    return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, tail(r));
  } else if (stringp(expr)) {
    const r = xaAirLEmitStrConst(expr, st);
    return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, tail(r));
  } else if (vecp(expr)) {
    const r = xaAirLEmitVecData(expr, st);
    return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, tail(r));
  } else if (symbolp(expr)) {
    const nm = symbolToString(expr);
    const isAlias = ((al_len(nm) > 0n) ? ((al_at(nm, 0n) === 95n) ? xaBiAliasP(nm) : null) : null);
    const vh = (al_truthy(isAlias) ? null : xaSbGetVal(nm, env));
    if ((!(vh === null))) {
      return xaAirLReturn([sym("ok"), xaAirLLookupVar(vh, st)], inTail, wantMv, kstk, st);
    } else {
      const bnm = (al_truthy(isAlias) ? xaBiName(nm) : nm);
      const fh = (al_truthy(isAlias) ? null : xaSbGetVal(nm, xaAirLStFnsigs(st)));
      if ((!(fh === null))) {
        const fcaps = (al_truthy(xaAirVDynThunkP(nm)) ? 0n : nth(2n, fh));
        const attrs = xaAirLCapsAttrs(fcaps);
        const st0 = xaAirLStAddCap(st, fcaps);
        const r = xaAirLEmit1Attrs("clo", "val", "h.clo.new", [[sym("imm-sym"), nm]], attrs, st0);
        return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, tail(r));
      } else if ((al_truthy(xaAirLBuiltinSymP(bnm)) && al_truthy(xaAirLInlineOnlyBuiltinP(bnm)))) {
        const lr = xaAirLLowerLambda(
          [sym("__xa_fp_x")],
          [[stringToSymbol(("__xa_b_" + bnm)), sym("__xa_fp_x")]],
          null,
          st
        );
        if (al_truthy(xaAirErrP(head(lr)))) {
          return xaAirLCont([sym("err"), tail(head(lr))], kstk, tail(lr));
        } else {
          return xaAirLReturn([sym("ok"), tail(head(lr))], inTail, wantMv, kstk, tail(lr));
        }
      } else if ((al_truthy(xaAirLBuiltinSymP(bnm)) &&
        al_equal(bnm, "ffi-ext-bytes-wrap") &&
        al_truthy(xaSbHasP(" ?wasm", xaAirLStFnsigs(st))))) {
        return xaAirLCont([sym("err"), "ffi-ext-bytes-wrap is not supported on wasm32"], kstk, st);
      } else if (al_truthy(xaAirLBuiltinSymP(bnm))) {
        const bi = xaAirLRtBuiltin(bnm);
        const cap0 = ((bi === null) ? xaOpRequiredCap(bnm) : nth(3n, bi));
        const cap = ((al_equal(cap0, "dyn") && al_truthy(xaAirLPureCloOkP(st))) ? null : cap0);
        const attrs = ((cap === null) ? null : [["cap", cap]]);
        const st0 = ((cap === null) ? st : xaAirLStAddCap(st, xaAirCapBit(cap)));
        const r = xaAirLEmit1Attrs("clo", "val", "h.clo.new", [[sym("imm-sym"), nm]], attrs, st0);
        return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, tail(r));
      } else if (al_equal(nm, "t")) {
        const r = xaAirLEmitT(st);
        return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, tail(r));
      } else if (al_equal(nm, "nil")) {
        const r = xaAirLEmitNil(st);
        return xaAirLReturn([sym("ok"), head(r)], inTail, wantMv, kstk, tail(r));
      } else {
        return xaAirLCont([sym("err"), ("Unbound variable: " + nm)], kstk, st);
      }
    }
  } else if (pairp(expr)) {
    if ((xaAirLStDbg(st) === null)) {
      return xaAirLEvalCall(expr, env, inTail, wantMv, kstk, st);
    } else {
      return xaDwsLEvalCall(expr, env, inTail, wantMv, kstk, st);
    }
  } else {
    return xaAirLCont([sym("err"), "air-lower: unsupported expression form"], kstk, st);
  }
}

/**
 * Identify continuation frame tags that simply propagate an already-terminated (`term`) control-flow
 * result upward without emitting dead code.
 */
export function xaAirLContTermPassP(tag: unknown): unknown {
  return (
    al_eq(tag, sym("seq")) ||
    (
      al_eq(tag, sym("args-next")) ||
      (
        al_eq(tag, sym("thread-step")) ||
        (
          al_eq(tag, sym("let-rhs")) ||
          (
            al_eq(tag, sym("letstar-rhs")) ||
            (
              al_eq(tag, sym("mvlet-prod")) ||
              (
                al_eq(tag, sym("setq-val")) ||
                (
                  al_eq(tag, sym("cond-val")) ||
                  (
                    al_eq(tag, sym("cond-null")) ||
                    (
                      al_eq(tag, sym("cond-cmp-l")) ||
                      (
                        al_eq(tag, sym("cond-cmp-r")) ||
                        (
                          al_eq(tag, sym("cond-is")) ||
                          (
                            al_eq(tag, sym("cond-plain-vec-p")) ||
                            (
                              al_eq(tag, sym("cond-raw-struct-p")) ||
                              (
                                al_eq(tag, sym("cond-seq")) ||
                                (
                                  al_eq(tag, sym("cond-env-exit")) ||
                                  (
                                    al_eq(tag, sym("cond-let-rhs")) ||
                                    (
                                      al_eq(tag, sym("cond-letstar-rhs")) ||
                                      (
                                        al_eq(tag, sym("case-subj")) ||
                                        (
                                          al_eq(tag, sym("ret-val-done")) ||
                                          (
                                            al_eq(tag, sym("val-null")) ||
                                            (
                                              al_eq(tag, sym("val-is")) ||
                                              (
                                                al_eq(tag, sym("val-cmp")) ||
                                                (
                                                  al_eq(tag, sym("bin-with-val")) ||
                                                  (
                                                    al_eq(tag, sym("pair2")) ||
                                                    (al_eq(tag, sym("plain-vec-p")) || al_eq(tag, sym("raw-struct-p")))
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
      )
    )
  );
}

/**
 * Lower `__xa_plain_vec_p`: return `t` iff `v` is a tag-5 boxed vector with subtag 104 (excluding raw structs
 * 120/152). The vec-family test uses `h.is` and the subtag read goes through an `h.refine (kind vec)` justified
 * by it, so the `-5` header offset stays inside a verified AIR-H kind window.
 */
export function xaAirLEmitPlainVecP(v: unknown, inTail: unknown, wantMv: unknown, rem: unknown, st: unknown): unknown {
  const kr = xaAirLEmit1("pvk", "b1", "h.is", [[sym("imm-kind"), "vec"], [sym("var"), v]], st);
  const bh = xaAirLFreshBlk("pvh_", tail(kr));
  const bok = xaAirLFreshBlk("pvo_", tail(bh));
  const bf = xaAirLFreshBlk("pvf_", tail(bok));
  const bj = xaAirLFreshBlk("pvj_", tail(bf));
  const st1 = xaAirLCloseBlk(xaAirLBrTerm(head(kr), head(bh), head(bf), tail(bj)), tail(bj));
  const st2 = xaAirLOpenBlkMut(head(bh), null, null, st1);
  const vvr = xaAirLEmit1("pvv", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), ["kind", "vec"]]], st2);
  const hdr = xaAirLEmit1(
    "pvhd",
    "i64",
    "l.load",
    [[sym("imm-type"), "i64"], [sym("var"), head(vvr)], [sym("imm-i"), -5n]],
    tail(vvr)
  );
  const subr = xaAirLEmit1("pvsb", "i64", "l.and", [[sym("var"), head(hdr)], [sym("imm-i"), 248n]], tail(hdr));
  const i104 = xaAirLEmit1("pv104", "b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 104n]], tail(subr));
  const st3 = xaAirLCloseBlk(xaAirLBrTerm(head(i104), head(bok), head(bf), tail(i104)), tail(i104));
  const st4 = xaAirLOpenBlkMut(head(bok), null, null, st3);
  const tvr = xaAirLEmitT(st4);
  const st5 = xaAirLCloseBlk(xaAirLJumpTerm(head(bj), [head(tvr)], tail(tvr)), tail(tvr));
  const st6 = xaAirLOpenBlkMut(head(bf), null, null, st5);
  const nvr = xaAirLEmitNil(st6);
  const st7 = xaAirLCloseBlk(xaAirLJumpTerm(head(bj), [head(nvr)], tail(nvr)), tail(nvr));
  const vr = xaAirLFreshValsLoop("mr_", 1n, st7, null);
  const pnames = head(vr);
  const jparams = xaAirLParamsAddNilFacts(xaAirLMkDstSpecs(pnames, null), null);
  const st8 = xaAirLOpenBlkMut(head(bj), jparams, null, tail(vr));
  return xaAirLReturn([sym("ok"), head(pnames)], inTail, wantMv, rem, st8);
}

/**
 * Lower `__xa_raw_{f64,i64}_struct_p`: emit short-circuiting kind (`h.is`, foldable by facts), exact header size
 * (`8 * (nf + 2)` bytes, i.e. `nf + 1` slots) and slot-0 tag checks, reading the object directly; returns `t` or `nil`.
 * The header and slot reads go through an `h.refine` justified by the kind test just branched on, so their negative
 * and positive offsets stay in bounds for `xa-air-verify-mod` even when `v` still carries a disjoint static kind.
 */
export function xaAirLEmitRawStructP(v: unknown, sub: unknown, nf: unknown, tagSym: unknown, inTail: unknown, wantMv: unknown, rem: unknown, st: unknown): unknown {
  const kindStr = ((sub === 120n) ? "raw-f64-struct" : "raw-i64-struct");
  const kr = xaAirLEmit1("rk", "b1", "h.is", [[sym("imm-kind"), kindStr], [sym("var"), v]], st);
  const bl = xaAirLFreshBlk("rsl_", tail(kr));
  const bt = xaAirLFreshBlk("rst_", tail(bl));
  const bok = xaAirLFreshBlk("rso_", tail(bt));
  const bf = xaAirLFreshBlk("rsf_", tail(bok));
  const bj = xaAirLFreshBlk("rsj_", tail(bf));
  const st1 = xaAirLCloseBlk(xaAirLBrTerm(head(kr), head(bl), head(bf), tail(bj)), tail(bj));
  const st2 = xaAirLOpenBlkMut(head(bl), null, null, st1);
  const vvr = xaAirLEmit1("rsv", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), ["kind", kindStr]]], st2);
  const sv = head(vvr);
  const hdr = xaAirLEmit1(
    "rhd",
    "i64",
    "l.load",
    [[sym("imm-type"), "i64"], [sym("var"), sv], [sym("imm-i"), -5n]],
    tail(vvr)
  );
  const szr = xaAirLEmit1("rsz", "i64", "l.shr", [[sym("var"), head(hdr)], [sym("imm-i"), 8n]], tail(hdr));
  const lck = xaAirLEmit1(
    "rlk",
    "b1",
    "l.eq",
    [[sym("var"), head(szr)], [sym("imm-i"), al_wrap((8n * al_wrap((nf + 2n))))]],
    tail(szr)
  );
  const st3 = xaAirLCloseBlk(xaAirLBrTerm(head(lck), head(bt), head(bf), tail(lck)), tail(lck));
  const st4 = xaAirLOpenBlkMut(head(bt), null, null, st3);
  const t0r = xaAirLEmit1(
    "rt0_",
    "val",
    "l.load",
    [[sym("imm-type"), "val"], [sym("var"), sv], [sym("imm-i"), 3n]],
    st4
  );
  const tgr = xaAirLQuoteEval(tagSym, tail(t0r));
  const tck = xaAirLEmit1("rtk", "b1", "h.eq", [[sym("var"), head(t0r)], [sym("var"), head(tgr)]], tail(tgr));
  const st5 = xaAirLCloseBlk(xaAirLBrTerm(head(tck), head(bok), head(bf), tail(tck)), tail(tck));
  const st6 = xaAirLOpenBlkMut(head(bok), null, null, st5);
  const tvr = xaAirLEmitT(st6);
  const st7 = xaAirLCloseBlk(xaAirLJumpTerm(head(bj), [head(tvr)], tail(tvr)), tail(tvr));
  const st8 = xaAirLOpenBlkMut(head(bf), null, null, st7);
  const nvr = xaAirLEmitNil(st8);
  const st9 = xaAirLCloseBlk(xaAirLJumpTerm(head(bj), [head(nvr)], tail(nvr)), tail(nvr));
  const vr = xaAirLFreshValsLoop("mr_", 1n, st9, null);
  const pnames = head(vr);
  const jparams = xaAirLParamsAddNilFacts(xaAirLMkDstSpecs(pnames, null), null);
  const st10 = xaAirLOpenBlkMut(head(bj), jparams, null, tail(vr));
  return xaAirLReturn([sym("ok"), head(pnames)], inTail, wantMv, rem, st10);
}

/** Resume left-to-right argument evaluation, or emit the planned call once all values are available. */
// local
function xaAirLContArgsNext(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const todo = nth(1n, fr);
  const env = nth(2n, fr);
  const done = cons(nth(1n, vres), nth(3n, fr));
  const ctag = nth(4n, fr);
  const cdata = nth(5n, fr);
  const lastVs = nth(6n, fr);
  if ((todo === null)) {
    return xaAirOptKbSpCall(ctag, cdata, xaAppendFast(reverse(done), lastVs), env, rem, st);
  } else {
    return xaAirLEval(head(todo), env, null, 1n, cons([sym("args-next"), tail(todo), env, done, ctag, cdata, lastVs], rem), st);
  }
}

/** Pass the previous result to the next pipeline step, preserving tail context only for the final step. */
// local
function xaAirLContThreadStep(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const steps = nth(1n, fr);
  const env = nth(2n, fr);
  const inTail = nth(3n, fr);
  const wantMv = nth(4n, fr);
  const step = head(steps);
  const rsteps = tail(steps);
  if ((rsteps === null)) {
    return xaAirLEvalThreadStep(step, nth(1n, vres), env, inTail, wantMv, rem, st);
  } else {
    return xaAirLEvalThreadStep(
      step,
      nth(1n, vres),
      env,
      null,
      1n,
      cons([sym("thread-step"), rsteps, env, inTail, wantMv], rem),
      st
    );
  }
}

/** Collect parallel binding values before extending the environment and entering the body. */
// local
function xaAirLContLetRhs(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const nm = nth(1n, fr);
  const todo = nth(2n, fr);
  const done = cons(cons(nm, nth(1n, vres)), nth(3n, fr));
  const body = nth(4n, fr);
  const env = nth(5n, fr);
  const inTail = nth(6n, fr);
  const wantMv = nth(7n, fr);
  if ((todo === null)) {
    const oldMkeys = xaAirLStMutkeys(st);
    const br = xaAirLBindParallelEnvSt(reverse(done), env, st);
    const nenv = head(br);
    const st1 = tail(br);
    const rem1 = (
      (xaListLen(xaAirLStMutkeys(st1)) === xaListLen(oldMkeys))
        ? rem
        : cons([sym("restore-mkeys"), oldMkeys], rem)
    );
    return xaAirLEvalSeq(body, nenv, inTail, wantMv, rem1, st1);
  } else {
    const bn = xaAirLLetBindName(head(todo));
    return xaAirLEval(nth(1n, bn), env, null, 1n, cons([sym("let-rhs"), head(bn), tail(todo), done, body, env, inTail, wantMv], rem), st);
  }
}

/** Bind the latest value before evaluating the next sequential initializer or the body. */
// local
function xaAirLContLetstarRhs(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const nm = nth(1n, fr);
  const todo = nth(2n, fr);
  const body = nth(3n, fr);
  const br = xaAirLBindLex(nm, nth(1n, vres), nth(4n, fr), st);
  const nenv = head(br);
  const st1 = tail(br);
  const inTail = nth(5n, fr);
  const wantMv = nth(6n, fr);
  if ((todo === null)) {
    return xaAirLEvalSeq(body, nenv, inTail, wantMv, rem, st1);
  } else {
    const bn = xaAirLLetBindName(head(todo));
    if ((bn === null)) {
      return xaAirLCont([sym("err"), "air-lower: malformed let* binding"], rem, st1);
    } else {
      return xaAirLEval(nth(1n, bn), nenv, null, 1n, cons([sym("letstar-rhs"), head(bn), tail(todo), body, nenv, inTail, wantMv], rem), st1);
    }
  }
}

/** Bind the requested results of a multiple-value producer before lowering the body. */
// local
function xaAirLContMvletProd(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const vars = nth(1n, fr);
  const nv = nth(2n, fr);
  const body = nth(3n, fr);
  const env = nth(4n, fr);
  const inTail = nth(5n, fr);
  const wantMv = nth(6n, fr);
  const pr = xaAirLResToVars(vres, nv, st);
  const oldMkeys = xaAirLStMutkeys(tail(pr));
  const br = xaAirLBindMvEnvSt(vars, head(pr), env, tail(pr));
  const nenv = head(br);
  const st1 = tail(br);
  const rem1 = (
    (xaListLen(xaAirLStMutkeys(st1)) === xaListLen(oldMkeys))
      ? rem
      : cons([sym("restore-mkeys"), oldMkeys], rem)
  );
  return xaAirLEvalSeq(body, nenv, inTail, wantMv, rem1, st1);
}

/** Record the assigned SSA value in the mutable environment and return it. */
// local
function xaAirLContSetqVal(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const mkey = nth(1n, fr);
  const inTail = nth(2n, fr);
  const wantMv = nth(3n, fr);
  const v = nth(1n, vres);
  const st1 = xaAirLStSetMut(st, xaAirLStMutkeys(st), xaSbPut(mkey, v, xaAirLStMutvals(st)), xaAirLStMutid(st));
  return xaAirLReturn([sym("ok"), v], inTail, wantMv, rem, st1);
}

/** Lower the reachable loop body or exit after the condition has emitted its branches. */
// local
function xaAirLContWhileAfterCond(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  if (al_eq(head(vres), sym("term"))) {
    return xaAirLCont(vres, rem, st);
  } else {
    const bodyB = nth(1n, fr);
    const exitB = nth(2n, fr);
    const body = nth(3n, fr);
    const inTail = nth(5n, fr);
    const wantMv = nth(6n, fr);
    const hdrB = nth(7n, fr);
    const rinfo = nth(1n, vres);
    const ht = nth(2n, vres);
    const hf = nth(3n, vres);
    const tenv = nth(4n, vres);
    const fenv = nth(5n, vres);
    if (al_truthy(ht)) {
      const st1 = xaAirLOpenBlkMut(bodyB, null, null, st);
      const ar = xaAirLApplyRefine(bodyB, rinfo, tenv, st1);
      return xaAirLEvalSeq(
        body,
        head(ar),
        null,
        1n,
        cons([sym("while-after-body"), hdrB, exitB, hf, inTail, wantMv, fenv, rinfo], rem),
        tail(ar)
      );
    } else if (al_truthy(hf)) {
      const st1 = xaAirLOpenBlkMut(exitB, null, null, st);
      const ar = xaAirLApplyRefine(exitB, rinfo, fenv, st1);
      const nr = xaAirLEmitNil(tail(ar));
      return xaAirLReturn([sym("ok"), head(nr)], inTail, wantMv, rem, tail(nr));
    } else {
      return xaAirLCont([sym("term")], rem, st);
    }
  }
}

/** Close the loop back edge unless the body terminated, then open any reachable exit. */
// local
function xaAirLContWhileAfterBody(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const hdrB = nth(1n, fr);
  const exitB = nth(2n, fr);
  const hf = nth(3n, fr);
  const inTail = nth(4n, fr);
  const wantMv = nth(5n, fr);
  const st1 = (al_eq(head(vres), sym("term")) ? st : xaAirLCloseBlk(xaAirLJumpTerm(hdrB, null, st), st));
  if ((hf === null)) {
    return xaAirLCont([sym("term")], rem, st1);
  } else {
    const st2 = xaAirLOpenBlkMut(exitB, null, null, st1);
    const nr = xaAirLEmitNil(st2);
    return xaAirLReturn([sym("ok"), head(nr)], inTail, wantMv, rem, tail(nr));
  }
}

/** Test a value for truthiness and refine its kind on the true edge when justified. */
// local
function xaAirLContCondVal(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const tv = nth(1n, vres);
  const tb = nth(1n, fr);
  const fb = nth(2n, fr);
  const env = nth(3n, fr);
  const rsym = ((xaListLen(fr) > 4n) ? nth(4n, fr) : null);
  const okind = ((xaListLen(fr) > 5n) ? nth(5n, fr) : null);
  const rc = xaAirLEmit1("c", "b1", "h.null?", [[sym("var"), tv]], xaAirOptKbSpNarrow(tv, tb, fb, st));
  const st1 = xaAirLCloseBlk(xaAirLBrTerm(head(rc), fb, tb, tail(rc)), tail(rc));
  const rinfo = (((!(rsym === null)) && (!(okind === null))) ? [tb, rsym, tv, okind] : null);
  return xaAirLCont([sym("cond-done"), rinfo, true, true, env, env], rem, st1);
}

/** Branch on nil and refine the non-nil value on the false edge when justified. */
// local
function xaAirLContCondNull(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const tv = nth(1n, vres);
  const tb = nth(1n, fr);
  const fb = nth(2n, fr);
  const env = nth(3n, fr);
  const rsym = ((xaListLen(fr) > 4n) ? nth(4n, fr) : null);
  const okind = ((xaListLen(fr) > 5n) ? nth(5n, fr) : null);
  const rc = xaAirLEmit1("c", "b1", "h.null?", [[sym("var"), tv]], xaAirOptKbSpNarrow(tv, fb, tb, st));
  const st1 = xaAirLCloseBlk(xaAirLBrTerm(head(rc), tb, fb, tail(rc)), tail(rc));
  const rinfo = (((!(rsym === null)) && (!(okind === null))) ? [fb, rsym, tv, okind] : null);
  return xaAirLCont([sym("cond-done"), rinfo, true, true, env, env], rem, st1);
}

/** Branch on a verified vector header subtag and propagate the kind on the true edge. */
// local
function xaAirLContCondPlainVecP(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const refSym = nth(1n, fr);
  const tb = nth(2n, fr);
  const fb = nth(3n, fr);
  const env = nth(4n, fr);
  const va = nth(1n, vres);
  const kr = xaAirLEmit1("pvk", "b1", "h.is", [[sym("imm-kind"), "vec"], [sym("var"), va]], st);
  const bh = xaAirLFreshBlk("pvh_", tail(kr));
  const st1 = xaAirLCloseBlk(xaAirLBrTerm(head(kr), head(bh), fb, tail(bh)), tail(bh));
  const st2 = xaAirLOpenBlkMut(head(bh), null, null, st1);
  const vvr = xaAirLEmit1("pvv", "val", "h.refine", [[sym("var"), va], [sym("imm-fact"), ["kind", "vec"]]], st2);
  const hdr = xaAirLEmit1(
    "pvhd",
    "i64",
    "l.load",
    [[sym("imm-type"), "i64"], [sym("var"), head(vvr)], [sym("imm-i"), -5n]],
    tail(vvr)
  );
  const subr = xaAirLEmit1("pvsb", "i64", "l.and", [[sym("var"), head(hdr)], [sym("imm-i"), 248n]], tail(hdr));
  const i104 = xaAirLEmit1("pv104", "b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 104n]], tail(subr));
  const st3 = xaAirLCloseBlk(xaAirLBrTerm(head(i104), tb, fb, tail(i104)), tail(i104));
  const rinfo = ((refSym === null) ? null : [tb, refSym, va, "vec"]);
  return xaAirLCont([sym("cond-done"), rinfo, true, true, env, env], rem, st3);
}

/** Branch on the raw struct kind, size, and tag before publishing its true-edge refinement. */
// local
function xaAirLContCondRawStructP(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const sub = nth(1n, fr);
  const nf = nth(2n, fr);
  const tagSym = nth(3n, fr);
  const refSym = nth(4n, fr);
  const tb = nth(5n, fr);
  const fb = nth(6n, fr);
  const env = nth(7n, fr);
  const va = nth(1n, vres);
  const kindStr = ((sub === 120n) ? "raw-f64-struct" : "raw-i64-struct");
  const kr = xaAirLEmit1("rk", "b1", "h.is", [[sym("imm-kind"), kindStr], [sym("var"), va]], st);
  const bl = xaAirLFreshBlk("rsl_", tail(kr));
  const bt = xaAirLFreshBlk("rst_", tail(bl));
  const st1 = xaAirLCloseBlk(xaAirLBrTerm(head(kr), head(bl), fb, tail(bt)), tail(bt));
  const st2 = xaAirLOpenBlkMut(head(bl), null, null, st1);
  const vvr = xaAirLEmit1("rsv", "val", "h.refine", [[sym("var"), va], [sym("imm-fact"), ["kind", kindStr]]], st2);
  const sv = head(vvr);
  const hdr = xaAirLEmit1(
    "rhd",
    "i64",
    "l.load",
    [[sym("imm-type"), "i64"], [sym("var"), sv], [sym("imm-i"), -5n]],
    tail(vvr)
  );
  const szr = xaAirLEmit1("rsz", "i64", "l.shr", [[sym("var"), head(hdr)], [sym("imm-i"), 8n]], tail(hdr));
  const lck = xaAirLEmit1(
    "rlk",
    "b1",
    "l.eq",
    [[sym("var"), head(szr)], [sym("imm-i"), al_wrap((8n * al_wrap((nf + 2n))))]],
    tail(szr)
  );
  const st3 = xaAirLCloseBlk(xaAirLBrTerm(head(lck), head(bt), fb, tail(lck)), tail(lck));
  const st4 = xaAirLOpenBlkMut(head(bt), null, null, st3);
  const t0r = xaAirLEmit1(
    "rt0_",
    "val",
    "l.load",
    [[sym("imm-type"), "val"], [sym("var"), sv], [sym("imm-i"), 3n]],
    st4
  );
  const tgr = xaAirLQuoteEval(tagSym, tail(t0r));
  const tck = xaAirLEmit1("rtk", "b1", "h.eq", [[sym("var"), head(t0r)], [sym("var"), head(tgr)]], tail(tgr));
  const st5 = xaAirLCloseBlk(xaAirLBrTerm(head(tck), tb, fb, tail(tck)), tail(tck));
  const rinfo = ((refSym === null) ? null : [tb, refSym, va, kindStr]);
  return xaAirLCont([sym("cond-done"), rinfo, true, true, env, env], rem, st5);
}

/** Evaluate the right operand of a condition comparison with the left result saved in its frame. */
// local
function xaAirLContCondCmpL(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const cop = nth(1n, fr);
  const e2 = nth(2n, fr);
  const env = nth(3n, fr);
  const tb = nth(4n, fr);
  const fb = nth(5n, fr);
  return xaAirLEval(e2, env, null, 1n, cons([sym("cond-cmp-r"), cop, nth(1n, vres), tb, fb, env], rem), st);
}

/** Emit the comparison and close its conditional branch once both operands are available. */
// local
function xaAirLContCondCmpR(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const cop = nth(1n, fr);
  const v1 = nth(2n, fr);
  const v2 = nth(1n, vres);
  const tb = nth(3n, fr);
  const fb = nth(4n, fr);
  const env = nth(5n, fr);
  const rc = xaAirLEmit1("c", "b1", cop, [[sym("var"), v1], [sym("var"), v2]], st);
  const st1 = xaAirLCloseBlk(xaAirLBrTerm(head(rc), tb, fb, tail(rc)), tail(rc));
  return xaAirLCont([sym("cond-done"), null, true, true, env, env], rem, st1);
}

/** Emit a kind-test branch and propagate its true-edge refinement. */
// local
function xaAirLContCondIs(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const pk = nth(1n, fr);
  const refSym = nth(2n, fr);
  const tb = nth(3n, fr);
  const fb = nth(4n, fr);
  const env = nth(5n, fr);
  const va = nth(1n, vres);
  const rc = xaAirLEmit1("c", "b1", "h.is", [[sym("imm-kind"), pk], [sym("var"), va]], st);
  const st1 = xaAirLCloseBlk(xaAirLBrTerm(head(rc), tb, fb, tail(rc)), tail(rc));
  const rinfo = ((refSym === null) ? null : [tb, refSym, va, pk]);
  return xaAirLCont([sym("cond-done"), rinfo, true, true, env, env], rem, st1);
}

/** Lower the next test on the true edge while retaining previously reachable false edges. */
// local
function xaAirLContCondAndNext(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  if (al_eq(head(vres), sym("term"))) {
    return xaAirLCont(vres, rem, st);
  } else if ((nth(2n, vres) === null)) {
    return xaAirLCont([sym("cond-done"), null, null, nth(3n, vres), nth(3n, fr), nth(3n, fr)], rem, st);
  } else {
    const nxt = nth(1n, fr);
    const args = nth(2n, fr);
    const env = nth(3n, fr);
    const tb = nth(4n, fr);
    const fb = nth(5n, fr);
    const at = nth(6n, fr);
    const af = nth(7n, fr);
    const rinfo = nth(1n, vres);
    const hadF = nth(3n, vres);
    const st1 = xaAirLOpenBlkMut(nxt, null, null, st);
    const ar = xaAirLApplyRefine(nxt, rinfo, nth(4n, vres), st1);
    const env1 = head(ar);
    const st2 = tail(ar);
    if ((tail(args) === null)) {
      return xaAirLEvalCond(head(args), env1, tb, fb, at, null, cons([sym("cond-join-hf"), hadF, env], rem), st2);
    } else {
      const br = xaAirLFreshBlk("and_", st2);
      const nxt2 = head(br);
      return xaAirLEvalCond(
        head(args),
        env1,
        nxt2,
        fb,
        true,
        null,
        cons(
          [sym("cond-and-next"), nxt2, tail(args), env1, tb, fb, at, af],
          cons([sym("cond-join-hf"), hadF, env], rem)
        ),
        tail(br)
      );
    }
  }
}

/** Lower the next test on the false edge while retaining previously reachable true edges. */
// local
function xaAirLContCondOrNext(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  if (al_eq(head(vres), sym("term"))) {
    return xaAirLCont(vres, rem, st);
  } else if ((nth(3n, vres) === null)) {
    return xaAirLCont([sym("cond-done"), null, nth(2n, vres), null, nth(3n, fr), nth(3n, fr)], rem, st);
  } else {
    const nxt = nth(1n, fr);
    const args = nth(2n, fr);
    const env = nth(3n, fr);
    const tb = nth(4n, fr);
    const fb = nth(5n, fr);
    const at = nth(6n, fr);
    const af = nth(7n, fr);
    const rinfo = nth(1n, vres);
    const hadT = nth(2n, vres);
    const st1 = xaAirLOpenBlkMut(nxt, null, null, st);
    const ar = xaAirLApplyRefine(nxt, rinfo, nth(5n, vres), st1);
    const env1 = head(ar);
    const st2 = tail(ar);
    if ((tail(args) === null)) {
      return xaAirLEvalCond(head(args), env1, tb, fb, null, af, cons([sym("cond-join-ht"), hadT, env], rem), st2);
    } else {
      const br = xaAirLFreshBlk("or_", st2);
      const nxt2 = head(br);
      return xaAirLEvalCond(
        head(args),
        env1,
        tb,
        nxt2,
        null,
        true,
        cons(
          [sym("cond-or-next"), nxt2, tail(args), env1, tb, fb, at, af],
          cons([sym("cond-join-ht"), hadT, env], rem)
        ),
        tail(br)
      );
    }
  }
}

/** Merge the false-edge reachability from the preceding test, discarding branch-local bindings. */
// local
function xaAirLContCondJoinHf(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const hadF = nth(1n, fr);
  const origEnv = nth(2n, fr);
  if (al_eq(head(vres), sym("term"))) {
    if (al_truthy(hadF)) {
      return xaAirLCont([sym("cond-done"), null, null, true, origEnv, origEnv], rem, st);
    } else {
      return xaAirLCont(vres, rem, st);
    }
  } else {
    return xaAirLCont([
      sym("cond-done"),
      nth(1n, vres),
      nth(2n, vres),
      (al_truthy(hadF) ? hadF : nth(3n, vres)),
      nth(4n, vres),
      origEnv
    ], rem, st);
  }
}

/** Merge the true-edge reachability from the preceding test, discarding branch-local bindings. */
// local
function xaAirLContCondJoinHt(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const hadT = nth(1n, fr);
  const origEnv = nth(2n, fr);
  if (al_eq(head(vres), sym("term"))) {
    if (al_truthy(hadT)) {
      return xaAirLCont([sym("cond-done"), null, true, null, origEnv, origEnv], rem, st);
    } else {
      return xaAirLCont(vres, rem, st);
    }
  } else {
    return xaAirLCont([
      sym("cond-done"),
      nth(1n, vres),
      (al_truthy(hadT) ? hadT : nth(2n, vres)),
      nth(3n, vres),
      origEnv,
      nth(5n, vres)
    ], rem, st);
  }
}

/** Collect parallel initializers before evaluating a binding body in condition position. */
// local
function xaAirLContCondLetRhs(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const todo = nth(2n, fr);
  const done = cons(cons(nth(1n, fr), nth(1n, vres)), nth(3n, fr));
  const env = nth(5n, fr);
  if ((todo === null)) {
    const br = xaAirLBindParallelEnvSt(reverse(done), env, st);
    return xaAirLEvalCondBody(
      nth(4n, fr),
      head(br),
      nth(6n, fr),
      nth(7n, fr),
      nth(8n, fr),
      nth(9n, fr),
      env,
      rem,
      tail(br)
    );
  } else {
    const bn = xaAirLLetBindName(head(todo));
    return xaAirLEval(nth(1n, bn), env, null, 1n, cons(
      [
        sym("cond-let-rhs"),
        head(bn),
        tail(todo),
        done,
        nth(4n, fr),
        env,
        nth(6n, fr),
        nth(7n, fr),
        nth(8n, fr),
        nth(9n, fr)
      ],
      rem
    ), st);
  }
}

/** Extend the condition environment before the next sequential initializer or body test. */
// local
function xaAirLContCondLetstarRhs(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const todo = nth(2n, fr);
  const br = xaAirLBindLex(nth(1n, fr), nth(1n, vres), nth(4n, fr), st);
  const nenv = head(br);
  const st1 = tail(br);
  if ((todo === null)) {
    return xaAirLEvalCondBody(
      nth(3n, fr),
      nenv,
      nth(5n, fr),
      nth(6n, fr),
      nth(7n, fr),
      nth(8n, fr),
      nth(9n, fr),
      rem,
      st1
    );
  } else {
    const bn = xaAirLLetBindName(head(todo));
    return xaAirLEval(nth(1n, bn), nenv, null, 1n, cons(
      [
        sym("cond-letstar-rhs"),
        head(bn),
        tail(todo),
        nth(3n, fr),
        nenv,
        nth(5n, fr),
        nth(6n, fr),
        nth(7n, fr),
        nth(8n, fr),
        nth(9n, fr)
      ],
      rem
    ), st1);
  }
}

/** Enter the reachable if arms with their condition-edge refinements. */
// local
function xaAirLContIfAfterTest(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  if (al_eq(head(vres), sym("term"))) {
    return xaAirLCont(vres, rem, st);
  } else {
    const thnB = nth(1n, fr);
    const elsB = nth(2n, fr);
    const thn = nth(3n, fr);
    const els = nth(4n, fr);
    const inTail = nth(6n, fr);
    const wantMv = nth(7n, fr);
    const rinfo = nth(1n, vres);
    const ht = nth(2n, vres);
    const hf = nth(3n, vres);
    const tenv = nth(4n, vres);
    const fenv = nth(5n, vres);
    if ((al_truthy(ht) && al_truthy(hf))) {
      const st1 = xaAirLOpenBlkMut(thnB, null, null, st);
      const ar0 = xaAirLApplyRefine(thnB, rinfo, tenv, st1);
      const ar = xaVlinSvApplyIfGuard(xaAirLNthOrNil(fr, 8n), head(ar0), tail(ar0));
      return xaAirLEval(thn, head(ar), inTail, wantMv, cons([sym("if-after-then"), elsB, els, fenv, rinfo, inTail, wantMv], rem), tail(ar));
    } else if (al_truthy(ht)) {
      const st1 = xaAirLOpenBlkMut(thnB, null, null, st);
      const ar0 = xaAirLApplyRefine(thnB, rinfo, tenv, st1);
      const ar = xaVlinSvApplyIfGuard(xaAirLNthOrNil(fr, 8n), head(ar0), tail(ar0));
      return xaAirLEval(thn, head(ar), inTail, wantMv, rem, tail(ar));
    } else if (al_truthy(hf)) {
      const st1 = xaAirLOpenBlkMut(elsB, null, null, st);
      const ar = xaAirLApplyRefine(elsB, rinfo, fenv, st1);
      return xaAirLEval(els, head(ar), inTail, wantMv, rem, tail(ar));
    } else {
      return xaAirLCont([sym("term")], rem, st);
    }
  }
}

/** Save the then result if it needs a join, and lower the else arm. */
// local
function xaAirLContIfAfterThen(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const elsB = nth(1n, fr);
  const els = nth(2n, fr);
  const env = nth(3n, fr);
  const rinfo = nth(4n, fr);
  const inTail = nth(5n, fr);
  const wantMv = nth(6n, fr);
  if ((al_truthy(inTail) || al_eq(head(vres), sym("term")))) {
    const st1 = xaAirLOpenBlkMut(elsB, null, null, st);
    const ar = xaAirLApplyRefine(elsB, rinfo, env, st1);
    return xaAirLEval(els, head(ar), inTail, wantMv, cons([sym("if-after-else"), null, null, wantMv], rem), tail(ar));
  } else {
    const brj = xaAirLFreshBlk("ifj_", st);
    const jblk = head(brj);
    const pr = xaAirLResToVars(vres, wantMv, tail(brj));
    const tvs = head(pr);
    const st1 = xaAirLCloseBlk(xaAirLJumpResult(jblk, tvs, vres, wantMv, tail(pr)), tail(pr));
    const st2 = xaAirLOpenBlkMut(elsB, null, null, st1);
    const ar = xaAirLApplyRefine(elsB, rinfo, env, st2);
    return xaAirLEval(els, head(ar), null, wantMv, cons([sym("if-after-else"), jblk, true, wantMv], rem), tail(ar));
  }
}

/** Return the standalone else result or open the join for the reachable if results. */
// local
function xaAirLContIfAfterElse(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const jblk = nth(1n, fr);
  const thnJoined = nth(2n, fr);
  const wantMv = nth(3n, fr);
  if ((thnJoined === null)) {
    return xaAirLCont(vres, rem, st);
  } else if (al_eq(head(vres), sym("term"))) {
    return xaAirLOpenJoinReturn(jblk, wantMv, null, rem, st);
  } else {
    const pr = xaAirLResToVars(vres, wantMv, st);
    const evs = head(pr);
    const st1 = xaAirLCloseBlk(xaAirLJumpResult(jblk, evs, vres, wantMv, tail(pr)), tail(pr));
    return xaAirLOpenJoinReturn(jblk, wantMv, null, rem, st1);
  }
}

/** Lower a reachable cond body or proceed to the next clause using the false-edge refinement. */
// local
function xaAirLContCondAfterTest(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  if (al_eq(head(vres), sym("term"))) {
    const inTail = nth(6n, fr);
    const wantMv = nth(7n, fr);
    const jblk = nth(8n, fr);
    const jcnt = nth(9n, fr);
    if (((inTail === null) && (jcnt > 0n))) {
      return xaAirLOpenJoinReturn(jblk, wantMv, null, rem, st);
    } else {
      return xaAirLCont(vres, rem, st);
    }
  } else {
    const thnB = nth(1n, fr);
    const elsB = nth(2n, fr);
    const body = nth(3n, fr);
    const remcls = nth(4n, fr);
    const inTail = nth(6n, fr);
    const wantMv = nth(7n, fr);
    const jblk = nth(8n, fr);
    const jcnt = nth(9n, fr);
    const rinfo = nth(1n, vres);
    const ht = nth(2n, vres);
    const hf = nth(3n, vres);
    const tenv = nth(4n, vres);
    const fenv = nth(5n, vres);
    if ((al_truthy(ht) && al_truthy(hf))) {
      const st1 = xaAirLOpenBlkMut(thnB, null, null, st);
      const ar = xaAirLApplyRefine(thnB, rinfo, tenv, st1);
      return xaAirLEvalSeq(
        body,
        head(ar),
        inTail,
        wantMv,
        cons([sym("cond-after-body"), elsB, remcls, fenv, rinfo, inTail, wantMv, jblk, jcnt], rem),
        tail(ar)
      );
    } else if (al_truthy(ht)) {
      const st1 = xaAirLOpenBlkMut(thnB, null, null, st);
      const ar = xaAirLApplyRefine(thnB, rinfo, tenv, st1);
      return xaAirLEvalSeq(
        body,
        head(ar),
        inTail,
        wantMv,
        cons([sym("cond-def-end"), inTail, wantMv, jblk, jcnt], rem),
        tail(ar)
      );
    } else if (al_truthy(hf)) {
      const st1 = xaAirLOpenBlkMut(elsB, null, null, st);
      const ar = xaAirLApplyRefine(elsB, rinfo, fenv, st1);
      return xaAirLStepCondClause(remcls, head(ar), inTail, wantMv, jblk, jcnt, rem, tail(ar));
    } else {
      return xaAirLCont([sym("term")], rem, st);
    }
  }
}

/** Send a non-tail clause result to the join, then lower the remaining cond clauses. */
// local
function xaAirLContCondAfterBody(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const elsB = nth(1n, fr);
  const remcls = nth(2n, fr);
  const env = nth(3n, fr);
  const rinfo = nth(4n, fr);
  const inTail = nth(5n, fr);
  const wantMv = nth(6n, fr);
  const jblk = nth(7n, fr);
  const jcnt = nth(8n, fr);
  if ((al_truthy(inTail) || al_eq(head(vres), sym("term")))) {
    const st1 = xaAirLOpenBlkMut(elsB, null, null, st);
    const ar = xaAirLApplyRefine(elsB, rinfo, env, st1);
    return xaAirLStepCondClause(remcls, head(ar), inTail, wantMv, jblk, jcnt, rem, tail(ar));
  } else {
    const pr = xaAirLResToVars(vres, wantMv, st);
    const st1 = xaAirLCloseBlk(xaAirLJumpResult(jblk, head(pr), vres, wantMv, tail(pr)), tail(pr));
    const st2 = xaAirLOpenBlkMut(elsB, null, null, st1);
    const ar = xaAirLApplyRefine(elsB, rinfo, env, st2);
    return xaAirLStepCondClause(remcls, head(ar), null, wantMv, jblk, al_wrap((jcnt + 1n)), rem, tail(ar));
  }
}

/** Return a successful single-test clause value or continue with the remaining clauses. */
// local
function xaAirLContCond1test(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const remcls = nth(1n, fr);
  const env = nth(2n, fr);
  const inTail = nth(3n, fr);
  const wantMv = nth(4n, fr);
  const jblk = nth(5n, fr);
  const jcnt = nth(6n, fr);
  if (al_eq(head(vres), sym("term"))) {
    if (((inTail === null) && (jcnt > 0n))) {
      return xaAirLOpenJoinReturn(jblk, wantMv, null, rem, st);
    } else {
      return xaAirLCont(vres, rem, st);
    }
  } else {
    const tv = nth(1n, vres);
    const brh = xaAirLFreshBlk("ch1_", st);
    const hblk = head(brh);
    const brn = xaAirLFreshBlk("cn1_", tail(brh));
    const nblk = head(brn);
    const rc = xaAirLEmit1("c", "b1", "h.null?", [[sym("var"), tv]], tail(brn));
    const st1 = xaAirLCloseBlk(xaAirLBrTerm(head(rc), nblk, hblk, tail(rc)), tail(rc));
    const st2 = xaAirLOpenBlkMut(hblk, null, null, st1);
    if (al_truthy(inTail)) {
      const __th_1 = st2;
      const __th_2 = xaAirLFinishVal([sym("ok"), tv], true, wantMv, __th_1);
      const __th_3 = tail(__th_2);
      const __th_4 = xaAirLOpenBlkMut(nblk, null, null, __th_3);
      return xaAirLStepCondClause(remcls, env, true, wantMv, jblk, jcnt, rem, __th_4);
    } else {
      const pr = xaAirLResToVars([sym("ok"), tv], wantMv, st2);
      const __th_1 = xaAirLCloseBlk(xaAirLJumpResult(jblk, head(pr), [sym("ok"), tv], wantMv, tail(pr)), tail(pr));
      const __th_2 = xaAirLOpenBlkMut(nblk, null, null, __th_1);
      return xaAirLStepCondClause(remcls, env, null, wantMv, jblk, al_wrap((jcnt + 1n)), rem, __th_2);
    }
  }
}

/** Finish the last cond or case arm, opening the result join only when earlier arms reach it. */
// local
function xaAirLContArmEnd(tag: unknown, vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const inTail = (al_eq(tag, sym("cond-arm-end")) ? nth(3n, fr) : nth(1n, fr));
  const wantMv = (al_eq(tag, sym("cond-arm-end")) ? nth(4n, fr) : nth(2n, fr));
  const jblk = (al_eq(tag, sym("cond-arm-end")) ? nth(5n, fr) : nth(3n, fr));
  const jcnt = (al_eq(tag, sym("cond-arm-end")) ? nth(6n, fr) : nth(4n, fr));
  const res = (al_eq(tag, sym("cond-arm-end")) ? nth(1n, fr) : vres);
  if (al_eq(head(res), sym("term"))) {
    if ((jcnt === 0n)) {
      return xaAirLCont(res, rem, st);
    } else {
      return xaAirLOpenJoinReturn(jblk, wantMv, inTail, rem, st);
    }
  } else if ((jcnt === 0n)) {
    return xaAirLReturn(res, inTail, wantMv, rem, st);
  } else {
    const pr = xaAirLResToVars(res, wantMv, st);
    const st1 = xaAirLCloseBlk(xaAirLJumpResult(jblk, head(pr), res, wantMv, tail(pr)), tail(pr));
    return xaAirLOpenJoinReturn(jblk, wantMv, inTail, rem, st1);
  }
}

/** Choose a case dispatch plan after the scrutinee is available, falling back to the linear chain. */
// local
function xaAirLContCaseSubj(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const cls = nth(1n, fr);
  const env = nth(2n, fr);
  const inTail = nth(3n, fr);
  const wantMv = nth(4n, fr);
  const subj = nth(1n, vres);
  if ((cls === null)) {
    const nr = xaAirLEmitNil(st);
    return xaAirLReturn([sym("ok"), head(nr)], inTail, wantMv, rem, tail(nr));
  } else {
    const plan = xaAirLCasePlan(cls);
    if ((!(plan === null))) {
      return xaAirLEmitCasePlan(subj, plan, env, inTail, wantMv, rem, st);
    } else {
      const brj = xaAirLFreshBlk("csj_", st);
      return xaAirLStepCaseClause(cls, subj, env, inTail, wantMv, head(brj), 0n, rem, tail(brj));
    }
  }
}

/** Join a non-tail switch arm result and advance to the remaining arms. */
// local
function xaAirLContSwitchAfterArm(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const remArms = nth(1n, fr);
  const defB = nth(2n, fr);
  const defBody = nth(3n, fr);
  const env = nth(4n, fr);
  const inTail = nth(5n, fr);
  const wantMv = nth(6n, fr);
  const jblk = nth(7n, fr);
  const jcnt = nth(8n, fr);
  if ((al_truthy(inTail) || al_eq(head(vres), sym("term")))) {
    return xaAirLStepSwArm(remArms, defB, defBody, env, inTail, wantMv, jblk, jcnt, rem, st);
  } else {
    const pr = xaAirLResToVars(vres, wantMv, st);
    const st1 = xaAirLCloseBlk(xaAirLJumpResult(jblk, head(pr), vres, wantMv, tail(pr)), tail(pr));
    return xaAirLStepSwArm(remArms, defB, defBody, env, null, wantMv, jblk, al_wrap((jcnt + 1n)), rem, st1);
  }
}

/** Open the matching case body, supplying nil for a clause with no body. */
// local
function xaAirLContCaseAfterKeys(fr: unknown, rem: unknown, st: unknown): unknown {
  const hitB = nth(1n, fr);
  const nxtB = nth(2n, fr);
  const body = nth(3n, fr);
  const remcls = nth(4n, fr);
  const subj = nth(5n, fr);
  const env = nth(6n, fr);
  const inTail = nth(7n, fr);
  const wantMv = nth(8n, fr);
  const jblk = nth(9n, fr);
  const jcnt = nth(10n, fr);
  const st1 = xaAirLOpenBlkMut(hitB, null, null, st);
  if ((body === null)) {
    const nr = xaAirLEmitNil(st1);
    return xaAirLReturn(
      [sym("ok"), head(nr)],
      inTail,
      wantMv,
      cons([sym("case-after-body"), nxtB, remcls, subj, env, inTail, wantMv, jblk, jcnt], rem),
      tail(nr)
    );
  } else {
    return xaAirLEvalSeq(
      body,
      env,
      inTail,
      wantMv,
      cons([sym("case-after-body"), nxtB, remcls, subj, env, inTail, wantMv, jblk, jcnt], rem),
      st1
    );
  }
}

/** Join the completed case result if needed and lower the next clause. */
// local
function xaAirLContCaseAfterBody(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const nxtB = nth(1n, fr);
  const remcls = nth(2n, fr);
  const subj = nth(3n, fr);
  const env = nth(4n, fr);
  const inTail = nth(5n, fr);
  const wantMv = nth(6n, fr);
  const jblk = nth(7n, fr);
  const jcnt = nth(8n, fr);
  if ((al_truthy(inTail) || al_eq(head(vres), sym("term")))) {
    const st1 = xaAirLOpenBlkMut(nxtB, null, null, st);
    return xaAirLStepCaseClause(remcls, subj, env, inTail, wantMv, jblk, jcnt, rem, st1);
  } else {
    const pr = xaAirLResToVars(vres, wantMv, st);
    const __th_1 = xaAirLCloseBlk(xaAirLJumpResult(jblk, head(pr), vres, wantMv, tail(pr)), tail(pr));
    const __th_2 = xaAirLOpenBlkMut(nxtB, null, null, __th_1);
    return xaAirLStepCaseClause(remcls, subj, env, null, wantMv, jblk, al_wrap((jcnt + 1n)), rem, __th_2);
  }
}

/** Short-circuit on nil or continue lowering the remaining conjunction operands. */
// local
function xaAirLContAndNext(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const todo = nth(1n, fr);
  const env = nth(2n, fr);
  const inTail = nth(3n, fr);
  const wantMv = nth(4n, fr);
  const jblk = nth(5n, fr);
  const jcnt = nth(6n, fr);
  if (al_eq(head(vres), sym("term"))) {
    if ((al_truthy(inTail) || (jcnt === 0n))) {
      return xaAirLCont(vres, rem, st);
    } else {
      return xaAirLOpenJoinReturn(jblk, wantMv, null, rem, st);
    }
  } else {
    const v = nth(1n, vres);
    const rc = xaAirLEmit1("c", "b1", "h.null?", [[sym("var"), v]], st);
    const brf = xaAirLFreshBlk("af_", tail(rc));
    const fblk = head(brf);
    const brn = xaAirLFreshBlk("an_", tail(brf));
    const nblk = head(brn);
    const st1 = xaAirLCloseBlk(xaAirLBrTerm(head(rc), fblk, nblk, tail(brn)), tail(brn));
    const st2 = xaAirLOpenBlkMut(fblk, null, null, st1);
    if (al_truthy(inTail)) {
      const fr1 = xaAirLFinishVal([sym("ok"), v], true, wantMv, st2);
      const st3 = xaAirLOpenBlkMut(nblk, null, null, tail(fr1));
      if ((tail(todo) === null)) {
        return xaAirLEval(head(todo), env, true, wantMv, rem, st3);
      } else {
        return xaAirLEval(head(todo), env, null, 1n, cons([sym("and-next"), tail(todo), env, true, wantMv, jblk, jcnt], rem), st3);
      }
    } else {
      const pr = xaAirLResToVars([sym("ok"), v], wantMv, st2);
      const st3 = xaAirLCloseBlk(xaAirLJumpResult(jblk, head(pr), [sym("ok"), v], wantMv, tail(pr)), tail(pr));
      const st4 = xaAirLOpenBlkMut(nblk, null, null, st3);
      if ((tail(todo) === null)) {
        return xaAirLEval(head(todo), env, null, wantMv, cons([sym("cond-def-end"), null, wantMv, jblk, al_wrap((jcnt + 1n))], rem), st4);
      } else {
        return xaAirLEval(head(todo), env, null, 1n, cons([sym("and-next"), tail(todo), env, null, wantMv, jblk, al_wrap((jcnt + 1n))], rem), st4);
      }
    }
  }
}

/** Short-circuit on a non-nil value or continue lowering the remaining disjunction operands. */
// local
function xaAirLContOrNext(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const todo = nth(1n, fr);
  const env = nth(2n, fr);
  const inTail = nth(3n, fr);
  const wantMv = nth(4n, fr);
  const jblk = nth(5n, fr);
  const jcnt = nth(6n, fr);
  if (al_eq(head(vres), sym("term"))) {
    if ((al_truthy(inTail) || (jcnt === 0n))) {
      return xaAirLCont(vres, rem, st);
    } else {
      return xaAirLOpenJoinReturn(jblk, wantMv, null, rem, st);
    }
  } else {
    const v = nth(1n, vres);
    const rc = xaAirLEmit1("c", "b1", "h.null?", [[sym("var"), v]], st);
    const brh = xaAirLFreshBlk("oh_", tail(rc));
    const hblk = head(brh);
    const brn = xaAirLFreshBlk("on_", tail(brh));
    const nblk = head(brn);
    const st1 = xaAirLCloseBlk(xaAirLBrTerm(head(rc), nblk, hblk, tail(brn)), tail(brn));
    const st2 = xaAirLOpenBlkMut(hblk, null, null, st1);
    if (al_truthy(inTail)) {
      const fr1 = xaAirLFinishVal([sym("ok"), v], true, wantMv, st2);
      const st3 = xaAirLOpenBlkMut(nblk, null, null, tail(fr1));
      if ((tail(todo) === null)) {
        return xaAirLEval(head(todo), env, true, wantMv, rem, st3);
      } else {
        return xaAirLEval(head(todo), env, null, 1n, cons([sym("or-next"), tail(todo), env, true, wantMv, jblk, jcnt], rem), st3);
      }
    } else {
      const pr = xaAirLResToVars([sym("ok"), v], wantMv, st2);
      const st3 = xaAirLCloseBlk(xaAirLJumpResult(jblk, head(pr), [sym("ok"), v], wantMv, tail(pr)), tail(pr));
      const st4 = xaAirLOpenBlkMut(nblk, null, null, st3);
      if ((tail(todo) === null)) {
        return xaAirLEval(head(todo), env, null, wantMv, cons([sym("cond-def-end"), null, wantMv, jblk, al_wrap((jcnt + 1n))], rem), st4);
      } else {
        return xaAirLEval(head(todo), env, null, 1n, cons([sym("or-next"), tail(todo), env, null, wantMv, jblk, al_wrap((jcnt + 1n))], rem), st4);
      }
    }
  }
}

/** Restore the enclosing arena depth and preserve results across the arena exit. */
// local
function xaAirLContArenaEnd(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const oldAd = nth(1n, fr);
  const inTail = nth(2n, fr);
  const wantMv = nth(3n, fr);
  const st1 = xaAirLStSetAdepth(st, oldAd);
  if (al_eq(head(vres), sym("term"))) {
    return xaAirLCont(vres, rem, st1);
  } else {
    const vs = (al_eq(head(vres), sym("ok")) ? [nth(1n, vres)] : nth(1n, vres));
    const nvs = xaListLen(vs);
    if ((nvs === 0n)) {
      const nr = xaAirLEmitNil(st1);
      const er = xaAirLEmit1("ev", "val", "h.arena.exit", [[sym("var"), head(nr)]], tail(nr));
      return xaAirLReturn([sym("mv"), null], inTail, wantMv, rem, tail(er));
    } else {
      const attrs = ((nvs > 1n) ? [["catch-result-count", xaAirLResultCount(vres)]] : null);
      const er = xaAirLEmitMv("ev", nvs, "h.arena.exit", xaAirLMapVars(vs, null), attrs, st1);
      return xaAirLReturn(
        ((nvs === 1n) ? [sym("ok"), head(head(er))] : [sym("mv"), head(er), null, "call"]),
        inTail,
        wantMv,
        rem,
        tail(er)
      );
    }
  }
}

/** Restore the enclosing handler stack and join normal completion with the catch handler results. */
// local
function xaAirLContCatchEnd(vres: unknown, fr: unknown, rem: unknown, st: unknown): unknown {
  const hblk = nth(1n, fr);
  const jblk = nth(2n, fr);
  const bmv = nth(3n, fr);
  const oldCs = nth(4n, fr);
  const inTail = nth(5n, fr);
  const wantMv = nth(6n, fr);
  const catchMkeys = nth(7n, fr);
  const preMvals = nth(8n, fr);
  const st1 = xaAirLStSetCstack(st, oldCs);
  const st2 = (
    al_eq(head(vres), sym("term"))
      ? st1
      : (() => {
        const pr = xaAirLResToVars(vres, bmv, st1);
        const handler = ((bmv > 1n) ? hblk : null);
        const stEx = xaAirLEmitCatchExit(handler, vres, tail(pr));
        const vargs = xaAirLMapVars(head(pr), null);
        const margs = ((catchMkeys === null) ? null : xaAirLMutBlkArgsKeys(catchMkeys, xaAirLStMutvals(stEx), null));
        const jargs = ((margs === null) ? vargs : xaAppendFast(vargs, margs));
        return xaAirLCloseBlk(xaAirMkTerm("jump", [[sym("blk-ref"), jblk, jargs]], null, null), stEx);
      })()
  );
  const hvr = xaAirLFreshValsLoop("ch_", bmv, st2, null);
  const hpnames = head(hvr);
  const hparams = xaAirLParamsAddNilFacts(xaAirLMkDstSpecs(hpnames, null), null);
  const st3 = xaAirLOpenBlk(hblk, hparams, ["handler"], tail(hvr));
  const hvargs = xaAirLMapVars(hpnames, null);
  const hmargs = ((catchMkeys === null) ? null : xaAirLMutBlkArgsKeys(catchMkeys, preMvals, null));
  const hjargs = ((hmargs === null) ? hvargs : xaAppendFast(hvargs, hmargs));
  const st4 = xaAirLCloseBlk(xaAirMkTerm("jump", [[sym("blk-ref"), jblk, hjargs]], null, null), st3);
  const st4m = xaAirLStSetMut(st4, catchMkeys, xaAirLStMutvals(st4), xaAirLStMutid(st4));
  const vr = xaAirLFreshValsLoop("cr_", bmv, st4m, null);
  const pnames = head(vr);
  const jparams = xaAirLParamsAddNilFacts(xaAirLMkDstSpecs(pnames, null), null);
  const st5 = xaAirLOpenBlkMut(jblk, jparams, null, tail(vr));
  return xaAirLReturn(
    (
      (bmv === 1n)
        ? [sym("ok"), head(pnames)]
        : [sym("mv"), pnames, [["catch-result-handler", hblk]], ["handler", hblk]]
    ),
    inTail,
    wantMv,
    rem,
    st5
  );
}

/** Unwind to a lexical catch join or emit a dynamic return to a caller's handler. */
// local
function xaAirLContRetValDone(vres: unknown, rem: unknown, st: unknown): unknown {
  const cs = xaAirLStCstack(st);
  if ((cs === null)) {
    const vs = (al_eq(head(vres), sym("ok")) ? [nth(1n, vres)] : nth(1n, vres));
    if ((xaListLen(vs) > 8n)) {
      return xaAirLCont([sym("err"), "air-lower: h.catch-ret exceeds max 8 return values"], rem, st);
    } else {
      const st1 = xaAirLCloseBlk(
        xaAirMkTerm(
          "h.catch-ret",
          xaAirLMapVars(vs, null),
          null,
          ((nth(3n, vres) === null) ? null : [["catch-result-count", nth(3n, vres)]])
        ),
        st
      );
      return xaAirLCont([sym("term")], rem, st1);
    }
  } else {
    const cf = head(cs);
    const jblk = nth(0n, cf);
    const catchAd = nth(1n, cf);
    const catchMv = nth(2n, cf);
    const catchMkeys = nth(3n, cf);
    const curAd = xaAirLStAdepth(st);
    const unwindCnt = al_wrap((curAd - catchAd));
    const pr = xaAirLResToVars(vres, catchMv, st);
    const ur = xaAirLUnwindArenasLoop(unwindCnt, head(pr), tail(pr));
    const st1 = xaAirLEmitCatchExit(nth(4n, cf), vres, tail(ur));
    const vargs = xaAirLMapVars(head(ur), null);
    const margs = ((catchMkeys === null) ? null : xaAirLMutBlkArgsKeys(catchMkeys, xaAirLStMutvals(st1), null));
    const jargs = ((margs === null) ? vargs : xaAppendFast(vargs, margs));
    const st2 = xaAirLCloseBlk(xaAirMkTerm("jump", [[sym("blk-ref"), jblk, jargs]], null, null), st1);
    return xaAirLCont([sym("term")], rem, st2);
  }
}

/** Resume the top continuation frame without growing the host stack. */
export function xaAirLCont(vres: unknown, kstk: unknown, st: unknown): unknown {
  if ((kstk === null)) {
    return cons(vres, st);
  } else if (al_eq(head(vres), sym("err"))) {
    return cons(vres, st);
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const tag = head(fr);
    if (al_eq(tag, sym("dbg-src"))) {
      return xaAirLCont(vres, rem, xaDwsLRestore(st, nth(1n, fr)));
    } else if ((al_eq(head(vres), sym("term")) && al_truthy(xaAirLContTermPassP(tag)))) {
      return xaAirLCont(vres, rem, st);
    } else if (al_eq(tag, sym("restore-mkeys"))) {
      const st1 = xaAirLStSetMut(st, nth(1n, fr), xaAirLStMutvals(st), xaAirLStMutid(st));
      return xaAirLCont(vres, rem, st1);
    } else if (al_eq(tag, sym("uniq-mark"))) {
      return xaAirLCont(vres, rem, (
        (al_eq(head(vres), sym("ok")) && stringp(nth(1n, vres)))
          ? xaAirLUniqPend(st, nth(1n, vres), nth(1n, fr))
          : st
      ));
    } else if (al_eq(tag, sym("seq"))) {
      return xaAirLEvalSeq(nth(1n, fr), nth(2n, fr), nth(3n, fr), nth(4n, fr), rem, st);
    } else if (al_eq(tag, sym("args-next"))) {
      return xaAirLContArgsNext(vres, fr, rem, st);
    } else if (al_eq(tag, sym("thread-step"))) {
      return xaAirLContThreadStep(vres, fr, rem, st);
    } else if (al_eq(tag, sym("let-rhs"))) {
      return xaAirLContLetRhs(vres, fr, rem, st);
    } else if (al_eq(tag, sym("letstar-rhs"))) {
      return xaAirLContLetstarRhs(vres, fr, rem, st);
    } else if (al_eq(tag, sym("mvlet-prod"))) {
      return xaAirLContMvletProd(vres, fr, rem, st);
    } else if (al_eq(tag, sym("setq-val"))) {
      return xaAirLContSetqVal(vres, fr, rem, st);
    } else if (al_eq(tag, sym("while-after-cond"))) {
      return xaAirLContWhileAfterCond(vres, fr, rem, st);
    } else if (al_eq(tag, sym("while-after-body"))) {
      return xaAirLContWhileAfterBody(vres, fr, rem, st);
    } else if (al_eq(tag, sym("cond-swap"))) {
      if (al_eq(head(vres), sym("term"))) {
        return xaAirLCont(vres, rem, st);
      } else {
        return xaAirLCont([sym("cond-done"), nth(1n, vres), nth(3n, vres), nth(2n, vres), nth(5n, vres), nth(4n, vres)], rem, st);
      }
    } else if (al_eq(tag, sym("cond-val"))) {
      return xaAirLContCondVal(vres, fr, rem, st);
    } else if (al_eq(tag, sym("cond-null"))) {
      return xaAirLContCondNull(vres, fr, rem, st);
    } else if (al_eq(tag, sym("cond-plain-vec-p"))) {
      return xaAirLContCondPlainVecP(vres, fr, rem, st);
    } else if (al_eq(tag, sym("cond-raw-struct-p"))) {
      return xaAirLContCondRawStructP(vres, fr, rem, st);
    } else if (al_eq(tag, sym("cond-cmp-l"))) {
      return xaAirLContCondCmpL(vres, fr, rem, st);
    } else if (al_eq(tag, sym("cond-cmp-r"))) {
      return xaAirLContCondCmpR(vres, fr, rem, st);
    } else if (al_eq(tag, sym("cond-is"))) {
      return xaAirLContCondIs(vres, fr, rem, st);
    } else if (al_eq(tag, sym("cond-and-next"))) {
      return xaAirLContCondAndNext(vres, fr, rem, st);
    } else if (al_eq(tag, sym("cond-or-next"))) {
      return xaAirLContCondOrNext(vres, fr, rem, st);
    } else if (al_eq(tag, sym("cond-join-hf"))) {
      return xaAirLContCondJoinHf(vres, fr, rem, st);
    } else if (al_eq(tag, sym("cond-join-ht"))) {
      return xaAirLContCondJoinHt(vres, fr, rem, st);
    } else if (al_eq(tag, sym("cond-seq"))) {
      return xaAirLEvalCondBody(
        nth(1n, fr),
        nth(2n, fr),
        nth(3n, fr),
        nth(4n, fr),
        nth(5n, fr),
        nth(6n, fr),
        nth(7n, fr),
        rem,
        st
      );
    } else if (al_eq(tag, sym("cond-env-exit"))) {
      return xaAirLCont([sym("cond-done"), null, nth(2n, vres), nth(3n, vres), nth(1n, fr), nth(1n, fr)], rem, st);
    } else if (al_eq(tag, sym("cond-let-rhs"))) {
      return xaAirLContCondLetRhs(vres, fr, rem, st);
    } else if (al_eq(tag, sym("cond-letstar-rhs"))) {
      return xaAirLContCondLetstarRhs(vres, fr, rem, st);
    } else if (al_eq(tag, sym("if-after-test"))) {
      return xaAirLContIfAfterTest(vres, fr, rem, st);
    } else if (al_eq(tag, sym("if-after-then"))) {
      return xaAirLContIfAfterThen(vres, fr, rem, st);
    } else if (al_eq(tag, sym("if-after-else"))) {
      return xaAirLContIfAfterElse(vres, fr, rem, st);
    } else if (al_eq(tag, sym("cond-after-test"))) {
      return xaAirLContCondAfterTest(vres, fr, rem, st);
    } else if (al_eq(tag, sym("cond-after-body"))) {
      return xaAirLContCondAfterBody(vres, fr, rem, st);
    } else if (al_eq(tag, sym("cond-1test"))) {
      return xaAirLContCond1test(vres, fr, rem, st);
    } else if ((al_eq(tag, sym("cond-arm-end")) ||
      al_eq(tag, sym("cond-def-end")) ||
      al_eq(tag, sym("case-arm-end")))) {
      return xaAirLContArmEnd(tag, vres, fr, rem, st);
    } else if (al_eq(tag, sym("case-subj"))) {
      return xaAirLContCaseSubj(vres, fr, rem, st);
    } else if (al_eq(tag, sym("switch-after-arm"))) {
      return xaAirLContSwitchAfterArm(vres, fr, rem, st);
    } else if (al_eq(tag, sym("case-after-keys"))) {
      return xaAirLContCaseAfterKeys(fr, rem, st);
    } else if (al_eq(tag, sym("case-after-body"))) {
      return xaAirLContCaseAfterBody(vres, fr, rem, st);
    } else if (al_eq(tag, sym("and-next"))) {
      return xaAirLContAndNext(vres, fr, rem, st);
    } else if (al_eq(tag, sym("or-next"))) {
      return xaAirLContOrNext(vres, fr, rem, st);
    } else if (al_eq(tag, sym("arena-end"))) {
      return xaAirLContArenaEnd(vres, fr, rem, st);
    } else if (al_eq(tag, sym("catch-end"))) {
      return xaAirLContCatchEnd(vres, fr, rem, st);
    } else if (al_eq(tag, sym("ret-val-done"))) {
      return xaAirLContRetValDone(vres, rem, st);
    } else if (al_eq(tag, sym("sp-call"))) {
      return xaAirOptKbSpCallDone(vres, fr, rem, st);
    } else if (al_eq(tag, sym("plain-vec-p"))) {
      return xaAirLEmitPlainVecP(nth(1n, vres), nth(1n, fr), nth(2n, fr), rem, st);
    } else if (al_eq(tag, sym("raw-struct-p"))) {
      return xaAirLEmitRawStructP(nth(1n, vres), nth(1n, fr), nth(2n, fr), nth(3n, fr), nth(4n, fr), nth(5n, fr), rem, st);
    } else {
      return xaAirLCont([sym("err"), "air-lower: unknown continuation frame"], rem, st);
    }
  }
}

/** Upgrade `(name type)` destination specs into `(name type nil)` block-parameter triples with empty fact lists. */
export function xaAirLParamsAddNilFacts(dsts: unknown, acc: unknown): unknown {
  if ((dsts === null)) {
    return reverse(acc);
  } else {
    const d = head(dsts);
    return xaAirLParamsAddNilFacts(tail(dsts), cons([nth(0n, d), nth(1n, d), null], acc));
  }
}

/**
 * Register a basic block's SSA parameters into the function value table (`valtbl`) and definition-order
 * list (`valord`).
 */
export function xaAirLRegParamsVt(params: unknown, blkId: unknown, valtbl: unknown, valordRev: unknown, vid: unknown): unknown {
  if ((params === null)) {
    return [valtbl, valordRev, vid];
  } else {
    const p = head(params);
    const pname = nth(0n, p);
    const pty = nth(1n, p);
    const pfacts = nth(2n, p);
    return xaAirLRegParamsVt(tail(params), blkId, mapPut(valtbl, pname, [vid, pty, pfacts, blkId, -1n, "param"]), cons(pname, valordRev), al_wrap((vid + 1n)));
  }
}

/** Register an instruction's SSA destinations into the function value table and definition-order list. */
export function xaAirLRegDstsVt(dsts: unknown, op: unknown, facts: unknown, blkId: unknown, idx: unknown, valtbl: unknown, valordRev: unknown, vid: unknown): unknown {
  if ((dsts === null)) {
    return [valtbl, valordRev, vid];
  } else {
    const d = head(dsts);
    const dname = nth(0n, d);
    const dty = nth(1n, d);
    return xaAirLRegDstsVt(tail(dsts), op, facts, blkId, idx, mapPut(valtbl, dname, [vid, dty, facts, blkId, idx, op]), cons(dname, valordRev), al_wrap((vid + 1n)));
  }
}

/**
 * Iterate over a block's instruction vector to populate `valtbl` and `valord`, inlining the common 0-dst and
 * 1-dst cases directly without tuple allocation and walking the air-inst spine once for dsts, op and facts.
 */
export function xaAirLRegInstsVt(insts: unknown, i: unknown, n: unknown, blkId: unknown, valtbl: unknown, valordRev: unknown, vid: unknown): unknown {
  if ((i >= n)) {
    return [valtbl, valordRev, vid];
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    if ((dsts === null)) {
      return xaAirLRegInstsVt(insts, al_wrap((i + 1n)), n, blkId, valtbl, valordRev, vid);
    } else {
      const op = xaAirInstOp(ins);
      const facts = xaAirInstFacts(ins);
      if ((tail(dsts) === null)) {
        const d = head(dsts);
        const dname = head(d);
        return xaAirLRegInstsVt(insts, al_wrap((i + 1n)), n, blkId, mapPut(valtbl, dname, [vid, head(tail(d)), facts, blkId, i, op]), cons(dname, valordRev), al_wrap((vid + 1n)));
      } else {
        const st = xaAirLRegDstsVt(dsts, op, facts, blkId, i, valtbl, valordRev, vid);
        return xaAirLRegInstsVt(insts, al_wrap((i + 1n)), n, blkId, nth(0n, st), nth(1n, st), nth(2n, st));
      }
    }
  }
}

/** Drain multi-destination instruction `dsts` into `!map` `valtbl` and `valord-rev`, then resume `xa-air-l-build-blks-u`. */
// local
/** @unique valtbl: !map, blkidx: !map */
function xaAirLBuildBlksMd(rawBlks: unknown, blkId: bigint, lhTgt: unknown, blkAcc: unknown, curB: bigint, insts: unknown, i: bigint, ni: bigint, dsts: unknown, iop: unknown, ifacts: unknown, valtbl: ReadonlyMap<unknown, unknown>, valordRev: unknown, vid: bigint, blkidx: ReadonlyMap<unknown, unknown>): unknown {
  if (pairp(dsts)) {
    const d = head(dsts);
    return xaAirLBuildBlksMd(rawBlks, blkId, lhTgt, blkAcc, curB, insts, i, ni, tail(dsts), iop, ifacts, mapPut(valtbl, head(d), [vid, head(tail(d)), ifacts, curB, al_wrap((i - 1n)), iop]), cons(head(d), valordRev), al_wrap((vid + 1n)), blkidx);
  } else {
    return xaAirLBuildBlksU(rawBlks, blkId, lhTgt, blkAcc, curB, insts, i, ni, valtbl, valordRev, vid, blkidx);
  }
}

/** Drain block parameters `bparams` into `!map` `valtbl` and `valord-rev`, then resume `xa-air-l-build-blks-u`. */
// local
/** @unique valtbl: !map, blkidx: !map */
function xaAirLBuildBlksBp(rawBlks: unknown, blkId: bigint, lhTgt: unknown, blkAcc: unknown, bparams: unknown, curB: bigint, insts: unknown, ni: bigint, valtbl: ReadonlyMap<unknown, unknown>, valordRev: unknown, vid: bigint, blkidx: ReadonlyMap<unknown, unknown>): unknown {
  if (pairp(bparams)) {
    const p = head(bparams);
    return xaAirLBuildBlksBp(rawBlks, blkId, lhTgt, blkAcc, tail(bparams), curB, insts, ni, mapPut(valtbl, head(p), [vid, head(tail(p)), nth(2n, p), curB, -1n, "param"]), cons(head(p), valordRev), al_wrap((vid + 1n)), blkidx);
  } else {
    return xaAirLBuildBlksU(rawBlks, blkId, lhTgt, blkAcc, curB, insts, 0n, ni, valtbl, valordRev, vid, blkidx);
  }
}

/**
 * Unified in-place `!map` builder for `xa-air-l-build-blks-loop`: 12-arg hot per-instruction loop (`(fx< i ni)` first)
 * with `bparams` and rare multi-dst split to sibling tail-recursive helpers to cut stack spills and branches.
 */
// local
/** @unique valtbl: !map, blkidx: !map */
function xaAirLBuildBlksU(rawBlks: unknown, blkId: bigint, lhTgt: unknown, blkAcc: unknown, curB: bigint, insts: unknown, i: bigint, ni: bigint, valtbl: ReadonlyMap<unknown, unknown>, valordRev: unknown, vid: bigint, blkidx: ReadonlyMap<unknown, unknown>): unknown {
  if ((i < ni)) {
    const ins = al_vec_ref(insts, i);
    const isv = vecp(ins);
    const ds = (al_truthy(isv) ? al_vec_ref(ins, 1n) : xaAirInstDsts(ins));
    if ((ds === null)) {
      return xaAirLBuildBlksU(rawBlks, blkId, lhTgt, blkAcc, curB, insts, al_wrap((i + 1n)), ni, valtbl, valordRev, vid, blkidx);
    } else {
      const op = (al_truthy(isv) ? al_vec_ref(ins, 2n) : xaAirInstOp(ins));
      const facts = (al_truthy(isv) ? al_vec_ref(ins, 4n) : xaAirInstFacts(ins));
      const d0 = head(ds);
      if ((tail(ds) === null)) {
        return xaAirLBuildBlksU(rawBlks, blkId, lhTgt, blkAcc, curB, insts, al_wrap((i + 1n)), ni, mapPut(valtbl, head(d0), [vid, head(tail(d0)), facts, curB, i, op]), cons(head(d0), valordRev), al_wrap((vid + 1n)), blkidx);
      } else {
        return xaAirLBuildBlksMd(rawBlks, blkId, lhTgt, blkAcc, curB, insts, al_wrap((i + 1n)), ni, ds, op, facts, valtbl, valordRev, vid, blkidx);
      }
    }
  } else if ((rawBlks === null)) {
    return [reverse(blkAcc), valtbl, reverse(valordRev), blkidx];
  } else {
    const rb = head(rawBlks);
    const r1 = (pairp(rb) ? tail(rb) : null);
    const r2 = (pairp(r1) ? tail(r1) : null);
    const r3 = (pairp(r2) ? tail(r2) : null);
    const r4 = (pairp(r3) ? tail(r3) : null);
    const bname = (pairp(rb) ? head(rb) : null);
    const bps = (pairp(r1) ? head(r1) : null);
    const instsVec = xaAirListToVec((pairp(r2) ? head(r2) : null));
    const term = (pairp(r3) ? head(r3) : null);
    const battrs0 = head(r4);
    const battrs = (((!(lhTgt === null)) && al_equal(bname, lhTgt)) ? cons("loop-header", battrs0) : battrs0);
    const blk = xaAirMkBlk(blkId, bname, bps, instsVec, term, battrs);
    const nv = al_len(instsVec);
    const bidx1: ReadonlyMap<unknown, unknown> = mapPut(blkidx, bname, blkId); // !unique
    if (pairp(bps)) {
      return xaAirLBuildBlksBp(tail(rawBlks), al_wrap((blkId + 1n)), lhTgt, cons(blk, blkAcc), bps, blkId, instsVec, nv, valtbl, valordRev, vid, bidx1);
    } else {
      return xaAirLBuildBlksU(tail(rawBlks), al_wrap((blkId + 1n)), lhTgt, cons(blk, blkAcc), blkId, instsVec, 0n, nv, valtbl, valordRev, vid, bidx1);
    }
  }
}

/**
 * Finalize raw lowered blocks into indexed AIR block records, attaching `loop-header` where needed and
 * building `valtbl`, `valord`, and `blkidx`.
 */
export function xaAirLBuildBlksLoop(rawBlks: unknown, blkId: unknown, loophdr: unknown, selfTgt: unknown, blkAcc: unknown, valtbl: unknown, valordRev: unknown, vid: unknown, blkidx: unknown): unknown {
  return xaAirLBuildBlksU(rawBlks, blkId, (al_truthy(loophdr) ? selfTgt : null), blkAcc, blkId, null, 0n, 0n, ((al_len(valtbl) === 0n) ? new Map() : xaAirCopyToUmap(mapKeys(valtbl), valtbl, new Map())), valordRev, vid, ((al_len(blkidx) === 0n) ? new Map() : xaAirCopyToUmap(mapKeys(blkidx), blkidx, new Map())));
}

/** Populate an identity lexical environment and reserved-name set from a function's SSA parameter specs. */
export function xaAirLSeedParamEnv(params: unknown, env: unknown, used: unknown): unknown {
  if ((params === null)) {
    return cons(env, used);
  } else {
    const nm = nth(0n, head(params));
    return xaAirLSeedParamEnv(tail(params), mapPut(env, nm, nm), mapPut(used, nm, true));
  }
}

/** Check whether a guard-kind list contains at least one non-nil runtime check. */
export function xaAirLHasNonnilP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((!(head(xs) === null))) {
    return true;
  } else {
    return xaAirLHasNonnilP(tail(xs));
  }
}

/**
 * Emit `h.check` instructions in the entry block for each typed parameter guard, passing checked SSA
 * values into `body_0`. A descriptor with no single AIR kind (the `int` union) lowers to the same
 * short-circuiting member chain a return guard uses, trapping `type` when no member accepts the value.
 */
export function xaAirLEmitParamGuardsLoop(params: unknown, pguards: unknown, st: unknown, argAcc: unknown): unknown {
  if ((params === null)) {
    return cons(reverse(argAcc), st);
  } else {
    const pnm = nth(0n, head(params));
    const gk = xaAirLGkExpand(head(pguards));
    if ((gk === null)) {
      return xaAirLEmitParamGuardsLoop(tail(params), tail(pguards), st, cons(pnm, argAcc));
    } else if (stringp(gk)) {
      const r = xaAirLEmit1((pnm + "_g"), "val", "h.check", [[sym("imm-kind"), gk], [sym("var"), pnm]], st);
      return xaAirLEmitParamGuardsLoop(tail(params), tail(pguards), tail(r), cons(head(r), argAcc));
    } else {
      const r = xaAirLEmitOneRetguardNonopt(pnm, gk, st);
      return xaAirLEmitParamGuardsLoop(tail(params), tail(pguards), tail(r), cons(head(r), argAcc));
    }
  }
}

/**
 * Map original parameter names to post-guard `body_0` SSA parameter names and construct `body_0`'s
 * block-parameter specs.
 */
export function xaAirLBindBodyParamsLoop(params: unknown, bnames: unknown, env: unknown, bparamsAcc: unknown): unknown {
  if ((params === null)) {
    return cons(env, reverse(bparamsAcc));
  } else {
    const pnm = nth(0n, head(params));
    const bnm = head(bnames);
    return xaAirLBindBodyParamsLoop(tail(params), tail(bnames), xaSbPut(pnm, bnm, env), cons([bnm, "val", null], bparamsAcc));
  }
}

/**
 * True when some parameter carries an imported `f64` fact (a closed-world elided guard); such a function keeps a
 * separate `body_0` self-tail-call header so the loop-carried f64 stays an unboxable block parameter.
 */
export function xaAirLParamsHaveFactsP(params: unknown): unknown {
  if ((params === null)) {
    return null;
  } else if (al_truthy(xaAirVInListP(["kind", "f64"], nth(2n, head(params))))) {
    return true;
  } else {
    return xaAirLParamsHaveFactsP(tail(params));
  }
}

/** Copy each function parameter's imported facts (closed-world elided guards) onto the matching `body_0` parameter. */
export function xaAirLCopyParamFacts(bparams: unknown, params: unknown, acc: unknown): unknown {
  if ((bparams === null)) {
    return reverse(acc);
  } else {
    const bp = head(bparams);
    const pf = (pairp(params) ? nth(2n, head(params)) : null);
    return xaAirLCopyParamFacts(tail(bparams), (pairp(params) ? tail(params) : null), cons(((pf === null) ? bp : [nth(0n, bp), nth(1n, bp), pf]), acc));
  }
}

/** Parameter specs with each raw-`f64` position (per `ptys`) retyped `f64` (facts dropped: the value is raw). */
export function xaAirLRccParamSpecs(params: unknown, ptys: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return reverse(acc);
  } else {
    const p = head(params);
    return xaAirLRccParamSpecs(tail(params), (pairp(ptys) ? tail(ptys) : null), cons(((pairp(ptys) && al_equal(head(ptys), "f64")) ? [nth(0n, p), "f64", null] : p), acc));
  }
}

/** `body_0` parameter specs under the original `bp_*` names (the bound names differ for raw positions). */
export function xaAirLRccBpSpecs(bpnames: unknown, bspecs: unknown, acc: unknown): unknown {
  if ((bpnames === null)) {
    return reverse(acc);
  } else {
    return xaAirLRccBpSpecs(tail(bpnames), (pairp(bspecs) ? tail(bspecs) : null), cons([head(bpnames), "val", (pairp(bspecs) ? nth(2n, head(bspecs)) : null)], acc));
  }
}

/**
 * Names the body binds to `body_0` parameters: a fresh `pb_*` box name for each raw-`f64` position, else the
 * parameter itself. Returns `(names . st)`.
 */
export function xaAirLRccBoxNames(bpnames: unknown, ptys: unknown, st: unknown, acc: unknown): unknown {
  if ((bpnames === null)) {
    return cons(reverse(acc), st);
  } else if ((pairp(ptys) && al_equal(head(ptys), "f64"))) {
    const r = xaAirLFreshVal("pb_", st);
    return xaAirLRccBoxNames(tail(bpnames), tail(ptys), tail(r), cons(head(r), acc));
  } else {
    return xaAirLRccBoxNames(tail(bpnames), (pairp(ptys) ? tail(ptys) : null), st, cons(head(bpnames), acc));
  }
}

/** Box each raw-`f64` `body_0` parameter into its bound name at the top of `body_0` (a known boxed f64). */
export function xaAirLRccEmitBoxes(bpnames: unknown, bxnames: unknown, ptys: unknown, st: unknown): unknown {
  if ((bpnames === null)) {
    return st;
  } else if ((pairp(ptys) && al_equal(head(ptys), "f64"))) {
    return xaAirLRccEmitBoxes(tail(bpnames), tail(bxnames), tail(ptys), xaAirLEmitInst(
      xaAirMkInst(
        [[head(bxnames), "val"]],
        "h.f64.box",
        [[sym("var"), head(bpnames)]],
        [["kind", "f64"]],
        null,
        null
      ),
      st
    ));
  } else {
    return xaAirLRccEmitBoxes(tail(bpnames), tail(bxnames), (pairp(ptys) ? tail(ptys) : null), st);
  }
}

/**
 * Convert call arguments to a callee's representations: `h.f64.unbox` each raw-`f64` position. Returns
 * `(arg-operands . st)`.
 */
export function xaAirLRccConvArgs(vnames: unknown, ptys: unknown, st: unknown, acc: unknown): unknown {
  if ((vnames === null)) {
    return cons(reverse(acc), st);
  } else if ((pairp(ptys) && al_equal(head(ptys), "f64"))) {
    const r = xaAirLEmit1("ua", "f64", "h.f64.unbox", [[sym("var"), head(vnames)]], st);
    return xaAirLRccConvArgs(tail(vnames), tail(ptys), tail(r), cons([sym("var"), head(r)], acc));
  } else {
    return xaAirLRccConvArgs(tail(vnames), (pairp(ptys) ? tail(ptys) : null), st, cons([sym("var"), head(vnames)], acc));
  }
}

/** Return representation of the function being lowered ("f64" for a raw `f64` return, else "val"). */
export function xaAirLRccCurRty(st: unknown): unknown {
  const rcc = xaAirLRccOf(xaAirLStFn(st), xaAirLStFnsigs(st));
  if ((rcc === null)) {
    return "val";
  } else {
    return tail(rcc);
  }
}

/** Populate reserved SSA parameter-name set using in-place `!map` without allocating an unused identity env map. */
// local
/** @unique used: !map, -> !map */
function xaAirLSeedParamUsed(params: unknown, used: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((params === null)) {
    return used;
  } else {
    return xaAirLSeedParamUsed(tail(params), mapPut(used, head(head(params)), true));
  }
}

/**
 * Lower one top-level function definition into a complete AIR-H function record, including parameter
 * guards, body lowering, and block finalization.
 */
export function xaAirLLowerDef(defItem: unknown, st: unknown): unknown {
  const fname = nth(0n, defItem);
  const params = nth(1n, defItem);
  const retcnt = nth(2n, defItem);
  const caps = nth(3n, defItem);
  const body = nth(4n, defItem);
  const isMain = nth(5n, defItem);
  const pguards = nth(6n, defItem);
  const rguards = nth(7n, defItem);
  const rawPnames = nth(9n, defItem);
  const dlen = xaListLen(defItem);
  const plen = xaListLen(params);
  const fbipPnames = ((dlen > 10n) ? nth(10n, defItem) : null);
  const kst = ((dlen > 11n) ? nth(11n, defItem) : null);
  if ((plen > 1030n)) {
    return cons(xaAirErr(("air-lower: Too many function parameters (max 1030) in " + fname)), st);
  } else if ((retcnt > 8n)) {
    return cons(xaAirErr("values: more than 8 return values not supported"), st);
  } else {
    const rcc = xaAirLRccOf(fname, xaAirLStFnsigs(st));
    const ptys = ((rcc === null) ? null : head(rcc));
    const rawP = xaAirLRccAnyF64P(ptys);
    const eparams = (al_truthy(rawP) ? xaAirLRccParamSpecs(params, ptys, null) : params);
    const hasPguards = xaAirLHasNonnilP(pguards);
    const useBody0 = (al_truthy(hasPguards) ? hasPguards : (al_truthy(rawP) ? rawP : xaAirLParamsHaveFactsP(params)));
    const selfTgt = (al_truthy(useBody0) ? "body_0" : "entry");
    const sqm = (xaAirLStFnsigs(st).get(0n) ?? null);
    const sqh = (mapp(sqm) ? xaSbGetVal(fname, sqm) : null);
    const sq = (al_eq(sqh, true) ? null : ((!(sqh === null)) ? sqh : xaAirLScanSetqNames(body)));
    const root = xaAirLDualRoot(fname, xaAirLStFnsigs(st));
    const s1 = xaAirLS1Plan(root, body, params, rawPnames, ptys, sq, isMain);
    const used0 = xaAirLSeedParamUsed(params, new Map());
    const st0 = xaAirLStResetFn(
      st,
      fname,
      plen,
      retcnt,
      used0,
      caps,
      rguards,
      selfTgt,
      (al_truthy(hasPguards) ? pguards : null)
    );
    const st0b = xaAirLStSetOpts(st0, xaAirLStPureclop(st0), isMain, sq, root);
    const st0a = ((dlen > 13n) ? xaAirLStSetDbg(st0b, nth(13n, defItem)) : st0b);
    const stEnt = xaAirLOpenBlk("entry", eparams, null, st0a);
    const prep = (
      (!al_truthy(useBody0))
        ? (() => {
          const eu = xaAirLSeedParamEnvMut(params, rawPnames, new Map(), used0, stEnt);
          return cons(nth(0n, eu), nth(2n, eu));
        })()
        : (() => {
          const gr = xaAirLEmitParamGuardsLoop(params, pguards, stEnt, null);
          const gvars = head(gr);
          const st1 = xaAirLCloseBlk(
            xaAirMkTerm("jump", [[sym("blk-ref"), "body_0", xaAirLMapVars(gvars, null)]], null, null),
            tail(gr)
          );
          const bvr = xaAirLFreshValsLoop("bp_", plen, st1, null);
          const bpnames = head(bvr);
          const bxr = (al_truthy(rawP) ? xaAirLRccBoxNames(bpnames, ptys, tail(bvr), null) : cons(bpnames, tail(bvr)));
          const st2 = tail(bxr);
          const bb = xaAirLBindBodyParamsMut(rawPnames, head(bxr), new Map(), null, st2);
          const bspecs = xaAirLCopyParamFacts(nth(1n, bb), params, null);
          const st3 = xaAirLOpenBlk(
            "body_0",
            (
              al_truthy(rawP)
                ? xaAirLRccParamSpecs(xaAirLRccBpSpecs(bpnames, bspecs, null), ptys, null)
                : bspecs
            ),
            null,
            nth(2n, bb)
          );
          const st4 = (al_truthy(rawP) ? xaAirLRccEmitBoxes(bpnames, head(bxr), ptys, st3) : st3);
          return cons(nth(0n, bb), st4);
        })()
    );
    const stBody = (
      ((fbipPnames === null) && (kst === null))
        ? tail(prep)
        : (() => {
          const env0 = head(prep);
          const rm = (
            (nth(0n, fbipPnames) === null)
              ? null
              : xaAirLFbipBindMap(nth(0n, fbipPnames), env0, new Map())
          );
          const mm = (
            (nth(1n, fbipPnames) === null)
              ? null
              : xaAirLFbipBindMap(nth(1n, fbipPnames), env0, new Map())
          );
          const km = ((kst === null) ? null : xaAirLKnownStructMap(kst, env0, new Map()));
          const um = ((kst === null) ? null : xaAirLUniqParamMap(kst, env0, new Map()));
          return xaAirLStSetFbip(tail(prep), [rm, mm, km, um, null, xaAirLNthOrNil(fbipPnames, 2n)]);
        })()
    );
    const res = xaAirLEvalSeq(
      ((s1 === null) ? body : head(s1)),
      head(prep),
      true,
      xaAirLRetcntCapacity(retcnt),
      null,
      ((s1 === null) ? stBody : xaAirLStSetSelf1(stBody, tail(s1)))
    );
    const vres = head(res);
    const st2 = tail(res);
    if (al_eq(head(vres), sym("err"))) {
      return cons(xaAirErr(nth(1n, vres)), st2);
    } else {
      const rawBlks = xaAirLS1MarkHdr(reverse(xaAirLStFblks(st2)), xaAirLStSelf1(st2));
      const bi = xaAirLBuildBlksLoop(rawBlks, 0n, xaAirLStLoophdr(st2), selfTgt, null, new Map(), null, 0n, new Map());
      const rets = (
        ((!(rcc === null)) && al_equal(tail(rcc), "f64"))
          ? ["f64"]
          : xaAirLNVals(xaAirLRetcntCapacity(retcnt), null)
      );
      const finalCaps = (al_truthy(isMain) ? xaAirLStRcaps(st2) : caps);
      const fn = xaAirMkFn(
        fname,
        eparams,
        rets,
        0n,
        finalCaps,
        xaAirListToVec(nth(0n, bi)),
        nth(1n, bi),
        nth(2n, bi),
        nth(3n, bi),
        xaDwsLAttachLocals(
          st2,
          xaAirW13bDefAttrs(fname, xaAirLStFnsigs(st), xaAirLDefFnAttrs(defItem, retcnt))
        )
      );
      return cons(xaAirOk(fn), st2);
    }
  }
}

/**
 * Function attributes of a lowered definition: `var-results` for a callee-forwarded return arity, and `loop-opt`
 * (plus `no-loop-vec` for a `'no-vec` mark, `acr-preempt` under preemptive ACR) when `-O2` marked field 14.
 */
export function xaAirLDefFnAttrs(defItem: unknown, retcnt: unknown): unknown {
  const tag = ((xaListLen(defItem) > 14n) ? nth(14n, defItem) : null);
  const fast = (pairp(tag) && al_eq(head(tag), sym("fp-contract-fast")));
  const lo1 = (al_truthy(fast) ? tail(tag) : tag);
  const sz = (pairp(lo1) && al_eq(head(lo1), sym("size")));
  const lo = (al_truthy(sz) ? tail(lo1) : lo1);
  const a0 = (al_eq(lo, sym("no-vec")) ? ["loop-opt", "no-loop-vec"] : (al_eq(lo, sym("acr-preempt")) ? ["loop-opt", "acr-preempt"] : ((!(lo === null)) ? ["loop-opt"] : null)));
  const a1 = (al_truthy(sz) ? cons("opt-size", a0) : a0);
  const a = (al_truthy(fast) ? cons("fp-contract-fast", a1) : a1);
  if ((retcnt < 0n)) {
    return cons("var-results", a);
  } else {
    return a;
  }
}

/**
 * Lower all top-level module definitions in order, appending any lifted lambda functions and finalized
 * module data entries.
 */
export function xaAirLLowerDefsLoop(defs: unknown, st: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    const lifted = reverse(xaAirLStLifted(st));
    const allFns = xaAppendFast(reverse(acc), lifted);
    return xaAirOk(cons(allFns, reverse(xaAirLStDatarev(st))));
  } else {
    const r = xaAirLLowerDef(head(defs), st);
    const fres = head(r);
    const st1 = tail(r);
    if (al_truthy(xaAirErrP(fres))) {
      return fres;
    } else {
      return xaAirLLowerDefsLoop(tail(defs), st1, cons(tail(fres), acc));
    }
  }
}

/** True for the failure arm every synthesized parameter guard ends in. */
export function xaAirLS1ErrP(e: unknown): unknown {
  return al_equal(e, [sym("__xa_b_error"), "Runtime type error\n"]);
}

/** Push the initializer of each `(name init)` binding of a synthesized guard `let` onto worklist `stk`. */
export function xaAirLS1PushBinds(bs: unknown, stk: unknown): unknown {
  if ((!pairp(bs))) {
    return stk;
  } else if ((pairp(head(bs)) && pairp(tail(head(bs))))) {
    return xaAirLS1PushBinds(tail(bs), cons(nth(1n, head(bs)), stk));
  } else {
    return xaAirLS1PushBinds(tail(bs), stk);
  }
}

/**
 * True when every call head in the guard expressions of worklist `stk` is a synthesized guard operator (a
 * `xa-air-l-cmod-guard-reserved-names` entry other than `__xa_b_error`, or a unit record predicate `__xa_recg_*`), so the
 * guards are pure tests of their operands that may be skipped for unchanged operands.
 */
export function xaAirLS1PureP(stk: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else if ((!pairp(head(stk)))) {
    return xaAirLS1PureP(tail(stk));
  } else {
    const e = head(stk);
    const hd = head(e);
    const hn = ((symbolp(hd) && (!(hd === null))) ? symbolToString(hd) : "");
    if ((!al_truthy(xaAirProperListP(e)))) {
      return null;
    } else if (al_equal(hn, "quote")) {
      return xaAirLS1PureP(tail(stk));
    } else if (al_equal(hn, "let")) {
      if (pairp(tail(e))) {
        return xaAirLS1PureP(xaAirLS1PushBinds(nth(1n, e), xaAppendFast(tail(tail(e)), tail(stk))));
      } else {
        return null;
      }
    } else if ((al_equal(hn, "") || al_equal(hn, "__xa_b_error"))) {
      return null;
    } else if ((al_truthy(xaAirLCmodInStrListP(hn, xaAirLCmodGuardReservedNames())) ||
      ((al_len(hn) > 10n) && al_equal(al_sub(hn, 0n, 10n), "__xa_recg_")))) {
      return xaAirLS1PureP(xaAppendFast(tail(e), tail(stk)));
    } else {
      return null;
    }
  }
}

/** True when symbol `sym` occurs anywhere in the trees of worklist `stk`. */
export function xaAirLS1MentionsP(stk: unknown, sym_2: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if (al_eq(head(stk), sym_2)) {
    return true;
  } else if (pairp(head(stk))) {
    return xaAirLS1MentionsP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), sym_2);
  } else {
    return xaAirLS1MentionsP(tail(stk), sym_2);
  }
}

/** Peel the synthesized guard chain off a body form: `(guards-outermost-first . core)`. */
export function xaAirLS1Peel(e: unknown, acc: unknown): unknown {
  if ((pairp(e) &&
    al_truthy(xaAirProperListP(e)) &&
    (xaListLen(e) === 4n) &&
    al_eq(head(e), sym("if")) &&
    al_truthy(xaAirLS1ErrP(nth(3n, e))))) {
    return xaAirLS1Peel(nth(2n, e), cons(nth(1n, e), acc));
  } else {
    return cons(reverse(acc), e);
  }
}

/** Rewrap guards (innermost first) around `core` exactly as the parameter guard synthesis nests them. */
export function xaAirLS1Wrap(rgs: unknown, core: unknown): unknown {
  if ((rgs === null)) {
    return core;
  } else {
    return xaAirLS1Wrap(tail(rgs), [sym("if"), head(rgs), core, [sym("__xa_b_error"), "Runtime type error\n"]]);
  }
}

/** Per-parameter flags: the parameter's name occurs in some guard. */
export function xaAirLS1Mask(names: unknown, gs: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    return xaAirLS1Mask(tail(names), gs, cons(xaAirLS1MentionsP(gs, stringToSymbol(head(names))), acc));
  }
}

/** Elements of `xs` at the positions `mask` leaves unset (`xs` may be shorter: missing elements read as nil). */
export function xaAirLS1Pick(xs: unknown, mask: unknown, acc: unknown): unknown {
  if ((mask === null)) {
    return reverse(acc);
  } else if (al_truthy(head(mask))) {
    return xaAirLS1Pick((pairp(xs) ? tail(xs) : null), tail(mask), acc);
  } else {
    return xaAirLS1Pick((pairp(xs) ? tail(xs) : null), tail(mask), cons((pairp(xs) ? head(xs) : null), acc));
  }
}

/** Source names of a definition's parameters (the environment keys): the raw names when complete, else the SSA names. */
export function xaAirLS1Names(params: unknown, rawPnames: unknown): unknown {
  if ((pairp(rawPnames) && (xaListLen(rawPnames) === xaListLen(params)))) {
    return rawPnames;
  } else {
    return xaAirLS1Col(params, 0n, null);
  }
}

/** Column `i` of a list of parameter specs `(name type facts)` (nil where absent). */
export function xaAirLS1Col(ps: unknown, i: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaAirLS1Col(tail(ps), i, cons(xaAirLNthOrNil(head(ps), i), acc));
  }
}

/**
 * Self-tail guard-bypass plan of a definition, or nil: `(new-body . plan)`, where the new body is the guard chain around
 * `(__xa_self_hdr core)` and the plan is `(self1 gmask names ptys pfacts label gvals used)` with the header label, the
 * guarded SSA values and the use flag filled in during lowering. Needs a single-form guarded body that mentions the
 * definition's name, pure guards, and no `__xa_setq` (no threaded mutable variables).
 */
export function xaAirLS1Plan(fname: unknown, body: unknown, params: unknown, rawPnames: unknown, ptys: unknown, sq: unknown, isMain: unknown): unknown {
  if ((al_truthy(isMain) ||
    (!((sq === null) || (al_len(sq) === 0n))) ||
    (!pairp(body)) ||
    (!(tail(body) === null)))) {
    return null;
  } else {
    const pc = xaAirLS1Peel(head(body), null);
    const gs = head(pc);
    const names = xaAirLS1Names(params, rawPnames);
    const gmask = ((gs === null) ? null : xaAirLS1Mask(names, gs, null));
    if (((gs === null) ||
      (!al_truthy(xaAirLHasNonnilP(gmask))) ||
      (!al_truthy(xaAirLS1PureP(gs))) ||
      (!(al_truthy(xaAirLS1MentionsP([tail(pc)], stringToSymbol(fname))))))) {
      return null;
    } else {
      return cons(
        [xaAirLS1Wrap(reverse(gs), [sym("__xa_self_hdr"), tail(pc)])],
        [sym("self1"), gmask, names, ptys, xaAirLS1Col(params, 2n, null), null, null, null]
      );
    }
  }
}

/** SSA values the environment binds to `names`, or `'bad` when one is unbound or a mutable cell. */
export function xaAirLS1EnvVals(names: unknown, env: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const v = xaSbGetVal(head(names), env);
    if (stringp(v)) {
      return xaAirLS1EnvVals(tail(names), env, cons(v, acc));
    } else {
      return sym("bad");
    }
  }
}

/** `s1_*` block parameter specs: raw `f64` positions typed `f64`, the others `val` with the parameter's imported facts. */
export function xaAirLS1Specs(names: unknown, ptys: unknown, facts: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    return xaAirLS1Specs(tail(names), (pairp(ptys) ? tail(ptys) : null), (pairp(facts) ? tail(facts) : null), cons(
      (
        (pairp(ptys) && al_equal(head(ptys), "f64"))
          ? [head(names), "f64", null]
          : [head(names), "val", (pairp(facts) ? head(facts) : null)]
      ),
      acc
    ));
  }
}

/** Carry the known-struct entries of SSA value `v` (`xa-air-l-known-struct-map`) onto `nv`. */
export function xaAirLS1KmCopy(v: unknown, nv: unknown, st: unknown): unknown {
  const km = xaAirLNthOrNil(xaAirLStFbip(st), 2n);
  const hit = ((km === null) ? null : xaSbGetVal(v, km));
  return xaVlinSvCopyVs(
    v,
    nv,
    xaAirLSaccCopy(v, nv, ((hit === null) ? st : xaAirLStSetFbipAt(st, 2n, xaSbPut(nv, hit, km))))
  );
}

/**
 * Carry every ownership and known-struct fact of the unguarded parameters' incoming values onto the header's values:
 * the header receives exactly the values `body_0` receives (the same calls feed both), so the facts hold there too.
 */
export function xaAirLS1OwnCopy(names: unknown, olds: unknown, news: unknown, st: unknown): unknown {
  if (((names === null) || (olds === null) || (news === null))) {
    return st;
  } else {
    return xaAirLS1OwnCopy(tail(names), tail(olds), tail(news), xaAirLS1KmCopy(head(olds), head(news), xaAirLRefineOwnCopy(head(names), head(olds), head(news), st)));
  }
}

/** Environment with each name rebound to its new SSA value. */
export function xaAirLS1Rebind(names: unknown, news: unknown, env: unknown): unknown {
  if (((names === null) || (news === null))) {
    return env;
  } else {
    return xaAirLS1Rebind(tail(names), tail(news), xaSbPut(head(names), head(news), env));
  }
}

/**
 * Lower the `(__xa_self_hdr core)` marker: jump to a fresh `s1_*` header taking the unguarded parameters (raw `f64` ones
 * unboxed, as `body_0` takes them), rebind those, record the guarded parameters' SSA values in the plan, and lower `core`
 * in tail position there. Without an installed plan, outside a constant-stack tail position, or for a second marker,
 * `core` lowers in place.
 */
export function xaAirLS1Open(x: unknown, env: unknown, inTail: unknown, wantMv: unknown, kstk: unknown, st: unknown): unknown {
  const plan = xaAirLStSelf1(st);
  const vals = ((plan === null) ? sym("bad") : xaAirLS1EnvVals(nth(2n, plan), env, null));
  if ((al_eq(vals, sym("bad")) ||
    (!al_truthy(inTail)) ||
    (xaAirLStAdepth(st) > 0n) ||
    (!(xaAirLStCstack(st) === null)) ||
    (!(nth(5n, plan) === null)))) {
    return xaAirLEval(x, env, inTail, wantMv, kstk, st);
  } else {
    const gm = nth(1n, plan);
    const ngv = xaAirLS1Pick(vals, gm, null);
    const ngt = xaAirLS1Pick(nth(3n, plan), gm, null);
    const ngn = xaAirLS1Pick(nth(2n, plan), gm, null);
    const cr = xaAirLRccConvArgs(ngv, ngt, st, null);
    const br = xaAirLFreshBlk("s1_", tail(cr));
    const st1 = xaAirLCloseBlk(xaAirMkTerm("jump", [[sym("blk-ref"), head(br), head(cr)]], null, null), tail(br));
    const pr = xaAirLFreshValsLoop("s1p_", xaListLen(ngv), st1, null);
    const bxr = xaAirLRccBoxNames(head(pr), ngt, tail(pr), null);
    const st2 = xaAirLOpenBlk(
      head(br),
      xaAirLS1Specs(head(pr), ngt, xaAirLS1Pick(nth(4n, plan), gm, null), null),
      null,
      tail(bxr)
    );
    const st3 = xaAirLS1OwnCopy(ngn, ngv, head(bxr), xaAirLRccEmitBoxes(head(pr), head(bxr), ngt, st2));
    const gvals = xaAirLS1PickSet(vals, gm, null);
    return xaAirLEval(x, xaAirLS1Rebind(ngn, head(bxr), env), inTail, wantMv, kstk, xaAirLStSetSelf1(
      st3,
      [sym("self1"), gm, nth(2n, plan), nth(3n, plan), nth(4n, plan), head(br), gvals, null]
    ));
  }
}

/** Elements of `xs` at the positions `mask` sets, nil at the others. */
export function xaAirLS1PickSet(xs: unknown, mask: unknown, acc: unknown): unknown {
  if ((mask === null)) {
    return reverse(acc);
  } else {
    return xaAirLS1PickSet((pairp(xs) ? tail(xs) : null), tail(mask), cons(((al_truthy(head(mask)) && pairp(xs)) ? head(xs) : null), acc));
  }
}

/** True when the argument SSA names `vnames` repeat the recorded guarded values at every guarded position. */
export function xaAirLS1VerbatimP(vnames: unknown, gvals: unknown, mask: unknown): unknown {
  if ((mask === null)) {
    return true;
  } else if ((!pairp(vnames))) {
    return null;
  } else if ((al_truthy(head(mask)) && (!(stringp(head(vnames)) && al_equal(head(vnames), head(gvals)))))) {
    return null;
  } else {
    return xaAirLS1VerbatimP(tail(vnames), (pairp(gvals) ? tail(gvals) : null), tail(mask));
  }
}

/**
 * Close a self tail call: a jump to the plan's `s1_*` header with only the unguarded (converted) arguments when every
 * guarded argument is the value that passed the guards, else the ordinary back edge to `self-tgt` with all arguments.
 */
export function xaAirLS1SelfJump(vnames: unknown, cvargs: unknown, selfTgt: unknown, st: unknown): unknown {
  const plan = xaAirLStSelf1(st);
  if (((!(plan === null)) &&
    stringp(nth(5n, plan)) &&
    al_truthy(xaAirLS1VerbatimP(vnames, nth(6n, plan), nth(1n, plan))))) {
    return xaAirLCloseBlk(
      xaAirMkTerm(
        "jump",
        [[sym("blk-ref"), nth(5n, plan), xaAirLS1Pick(cvargs, nth(1n, plan), null)]],
        null,
        null
      ),
      xaAirLStSetSelf1(st, xaAppendFast(xaAirLCwFirstN(plan, 7n, null), [true]))
    );
  } else {
    return xaAirLCloseBlk(
      xaAirMkTerm("jump", [[sym("blk-ref"), selfTgt, cvargs]], null, null),
      xaAirLStSetLoophdr(st)
    );
  }
}

/** Raw blocks with `loop-header` added to the plan's `s1_*` header once some self tail call jumped to it. */
export function xaAirLS1MarkHdr(rawBlks: unknown, plan: unknown): unknown {
  if (((plan === null) || (!(al_truthy(nth(7n, plan)))))) {
    return rawBlks;
  } else {
    return xaAirLS1MarkLoop(rawBlks, nth(5n, plan), null);
  }
}

/** Worker of `xa-air-l-s1-mark-hdr` over raw `(name params insts term attrs)` blocks. */
export function xaAirLS1MarkLoop(bs: unknown, nm: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return reverse(acc);
  } else {
    const b = head(bs);
    return xaAirLS1MarkLoop(tail(bs), nm, cons(
      (
        al_equal(nth(0n, b), nm)
          ? [nth(0n, b), nth(1n, b), nth(2n, b), nth(3n, b), cons("loop-header", nth(4n, b))]
          : b
      ),
      acc
    ));
  }
}

/**
 * Accumulate the local effect bitmask of one AIR op/terminator (including non-tail call trap bit 32 and
 * self-recursion divergence bit 64) and record intra-module callees.
 * Read the effect attribute once: `call.rt`/`tailcall.rt` honor an explicit override only when
 * `priv-p` is true, matching `xa-air-v-check-op-caps-eff`.
 */
export function xaAirLOpLocalEff(op: unknown, args: unknown, attrs: unknown, fnName: unknown, fnMap: unknown, privP: unknown, accEff: unknown, callees: unknown): unknown {
  const opstr = al_str(op);
  const info = xaAirOpInfo(op);
  const opEff = xaAirVOpEff(info);
  const ae = ((attrs === null) ? cons(null, 0n) : xaAirVAttrEffMask(attrs, 0n, null));
  const attrEff = tail(ae);
  const rgAttr = ((attrs === null) ? null : xaAirVGetAttr(attrs, "ret-guard"));
  const rgTrap = (((!(rgAttr === null)) && (!(al_equal(tail(rgAttr), "any")))) ? 32n : 0n);
  if (al_truthy(xaAirVCallOpP(opstr))) {
    const cname = xaAirVCalleeName(args);
    const isNontail = (al_equal(opstr, "call") || al_equal(opstr, "call.u"));
    const callTrap = ((al_truthy(isNontail) ? 32n : 0n) | rgTrap);
    const recDiv = (al_equal(cname, fnName) ? 64n : 0n);
    const ch = ((cname === null) ? null : xaSbHasP(cname, fnMap));
    if ((ch === null)) {
      return cons((((accEff | opEff) | attrEff) | callTrap), callees);
    } else {
      return cons((((accEff | attrEff) | callTrap) | recDiv), cons(cname, callees));
    }
  } else if ((al_equal(opstr, "call.rt") || al_equal(opstr, "tailcall.rt"))) {
    const callTrap = ((al_equal(opstr, "call.rt") ? 32n : 0n) | rgTrap);
    const useEff = ((al_truthy(privP) && al_truthy(head(ae))) ? attrEff : (opEff | attrEff));
    return cons(((accEff | useEff) | callTrap), callees);
  } else if ((al_equal(opstr, "call.clo") || al_equal(opstr, "h.mv.call"))) {
    return cons((((accEff | opEff) | attrEff) | 32n), callees);
  } else {
    return cons((((accEff | opEff) | attrEff) | rgTrap), callees);
  }
}

/** Scan a block's instruction vector to aggregate local effects and intra-module call targets. */
export function xaAirLScanInstsEff(insts: unknown, i: unknown, n: unknown, fnName: unknown, fnMap: unknown, privP: unknown, eff: unknown, callees: unknown): unknown {
  if ((i >= n)) {
    return cons(eff, callees);
  } else {
    const ins = al_vec_ref(insts, i);
    const r = xaAirLOpLocalEff(xaAirInstOp(ins), xaAirInstArgs(ins), xaAirInstAttrs(ins), fnName, fnMap, privP, eff, callees);
    return xaAirLScanInstsEff(insts, al_wrap((i + 1n)), n, fnName, fnMap, privP, head(r), tail(r));
  }
}

/** Scan all blocks and terminators of a function to collect its local effect bitmask and intra-module callee list. */
export function xaAirLScanBlksEff(blocks: unknown, b: unknown, nb: unknown, fnName: unknown, fnMap: unknown, privP: unknown, eff: unknown, callees: unknown): unknown {
  if ((b >= nb)) {
    return cons(eff, callees);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const r1 = xaAirLScanInstsEff(insts, 0n, al_len(insts), fnName, fnMap, privP, eff, callees);
    const term = xaAirBlkTerm(blk);
    const r2 = (
      (term === null)
        ? r1
        : xaAirLOpLocalEff(xaAirTermOp(term), xaAirTermArgs(term), xaAirTermAttrs(term), fnName, fnMap, privP, head(r1), tail(r1))
    );
    return xaAirLScanBlksEff(blocks, al_wrap((b + 1n)), nb, fnName, fnMap, privP, head(r2), tail(r2));
  }
}

/** Extract successor block indices referenced by `blk-ref` and `sw-arm` operands of a block terminator. */
export function xaAirLTermSuccs(args: unknown, blkidx: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else {
    const a = head(args);
    const tag = xaAirVOpTag(a);
    if (al_eq(tag, sym("blk-ref"))) {
      const b = xaSbGetVal(xaAirVOpArg1(a), blkidx);
      return xaAirLTermSuccs(tail(args), blkidx, ((b === null) ? acc : cons(b, acc)));
    } else if (al_eq(tag, sym("sw-arm"))) {
      const bref = xaAirVOpArg2(a);
      if (al_eq(xaAirVOpTag(bref), sym("blk-ref"))) {
        const b = xaSbGetVal(xaAirVOpArg1(bref), blkidx);
        return xaAirLTermSuccs(tail(args), blkidx, ((b === null) ? acc : cons(b, acc)));
      } else {
        return xaAirLTermSuccs(tail(args), blkidx, acc);
      }
    } else {
      return xaAirLTermSuccs(tail(args), blkidx, acc);
    }
  }
}

/**
 * Extract exceptional CFG successors from `h.catch.enter` instructions in a block.
 * It is the only instruction that carries the catch-entry flag used by the opcode table.
 */
export function xaAirLCatchSuccs(insts: unknown, i: unknown, n: unknown, blkidx: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const inst = al_vec_ref(insts, i);
    const op = xaAirInstOp(inst);
    if (al_equal((stringp(op) ? op : al_str(op)), "h.catch.enter")) {
      const args = xaAirInstArgs(inst);
      const a0 = (pairp(args) ? head(args) : null);
      const b = (
        ((!(a0 === null)) && al_eq(xaAirVOpTag(a0), sym("blk-ref")))
          ? xaSbGetVal(xaAirVOpArg1(a0), blkidx)
          : null
      );
      return xaAirLCatchSuccs(insts, al_wrap((i + 1n)), n, blkidx, ((b === null) ? acc : cons(b, acc)));
    } else {
      return xaAirLCatchSuccs(insts, al_wrap((i + 1n)), n, blkidx, acc);
    }
  }
}

/** Collect all CFG successor block indices of a block from both `h.catch.enter` handlers and its terminator. */
export function xaAirLBlkSuccs(blk: unknown, blkidx: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const term = xaAirBlkTerm(blk);
  const acc0 = xaAirLCatchSuccs(insts, 0n, al_len(insts), blkidx, null);
  if ((term === null)) {
    return acc0;
  } else {
    return xaAirLTermSuccs(xaAirTermArgs(term), blkidx, acc0);
  }
}

/** Iterative DFS over a function's CFG detecting any cycle/back-edge (which implies potential divergence). */
export function xaAirLHasBackEdgeDfs(stk: unknown, vis: unknown, onStk: unknown, blocks: unknown, blkidx: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const top = head(stk);
    const b = head(top);
    const rem = tail(top);
    if ((rem === null)) {
      return xaAirLHasBackEdgeDfs(tail(stk), vis, mapDel(onStk, b), blocks, blkidx);
    } else {
      const s = head(rem);
      const nstk = cons(cons(b, tail(rem)), tail(stk));
      if (al_truthy(xaSbHasP(s, onStk))) {
        return true;
      } else if ((xaSbHasP(s, vis) === null)) {
        return xaAirLHasBackEdgeDfs(cons(cons(s, xaAirLBlkSuccs(al_vec_ref(blocks, s), blkidx)), nstk), xaSbPut(s, true, vis), xaSbPut(s, true, onStk), blocks, blkidx);
      } else {
        return xaAirLHasBackEdgeDfs(nstk, vis, onStk, blocks, blkidx);
      }
    }
  }
}

/** Test whether a function's CFG reachable from block 0 contains a loop back-edge. */
export function xaAirLHasBackEdgeFastP(blocks: unknown, blkidx: unknown): unknown {
  const s0 = xaAirLBlkSuccs(al_vec_ref(blocks, 0n), blkidx);
  if ((s0 === null)) {
    return null;
  } else {
    return xaAirLHasBackEdgeDfs([cons(0n, s0)], xaSbPut(0n, true, new Map()), xaSbPut(0n, true, new Map()), blocks, blkidx);
  }
}

/**
 * Compute `(fn-name local-eff callees)` for one AIR function, adding divergence bit 64 when its CFG has
 * a back-edge.
 */
export function xaAirLFnLocalInfo(fn: unknown, fnMap: unknown, privP: unknown): unknown {
  const fname = xaAirFnName(fn);
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const blkidx = xaAirFnBlkidx(fn);
  const r = xaAirLScanBlksEff(blocks, 0n, nb, fname, fnMap, privP, 0n, null);
  const leff0 = head(r);
  const loopDiv = (((nb <= 0n) || (!((leff0 & 64n) === 0n))) ? 0n : (al_truthy(xaAirLHasBackEdgeFastP(blocks, blkidx)) ? 64n : 0n));
  return [fname, (leff0 | loopDiv), tail(r)];
}

/** Index all AIR functions in a module by name for intra-module call lookup during effect analysis. */
export function xaAirLBuildFnMap(fns: unknown, m: unknown): unknown {
  if ((fns === null)) {
    return m;
  } else {
    const fn = head(fns);
    return xaAirLBuildFnMap(tail(fns), xaSbPut(xaAirFnName(fn), fn, m));
  }
}

/** Compute local effect masks and callee lists for every function in the module. */
export function xaAirLCollectLocalInfos(fns: unknown, fnMap: unknown, privP: unknown, infoAcc: unknown): unknown {
  if ((fns === null)) {
    return reverse(infoAcc);
  } else {
    return xaAirLCollectLocalInfos(tail(fns), fnMap, privP, cons(xaAirLFnLocalInfo(head(fns), fnMap, privP), infoAcc));
  }
}

/** Split per-function local info records into separate `name -> local-eff` and call-graph adjacency maps. */
export function xaAirLBuildLeffAdj(infos: unknown, leffM: unknown, adjM: unknown): unknown {
  if ((infos === null)) {
    return cons(leffM, adjM);
  } else {
    const info = head(infos);
    return xaAirLBuildLeffAdj(tail(infos), xaSbPut(nth(0n, info), nth(1n, info), leffM), xaSbPut(nth(0n, info), nth(2n, info), adjM));
  }
}

/** Linear membership test for a string in a callee list (used to detect direct self-recursion cycles). */
export function xaAirLHasStrP(xs: XaAirLStrList, target: string): boolean {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), target)) {
    return true;
  } else {
    return xaAirLHasStrP(tail(xs), target);
  }
}

/** Pop nodes off Tarjan's SCC stack down to the component root and remove them from the on-stack set. */
export function xaAirLTarjanPopScc(sccStk: XaAirLStrList, onScc: XaAirLStrSet, root: string, sccAcc: XaAirLStrList): readonly unknown[] {
  if ((sccStk === null)) {
    return [sccAcc, null, onScc];
  } else {
    const x = head(sccStk);
    const remStk = tail(sccStk);
    const on1 = mapDel(onScc, x);
    const acc1 = cons(x, sccAcc);
    if (al_equal(x, root)) {
      return [acc1, remStk, on1];
    } else {
      return xaAirLTarjanPopScc(remStk, on1, root, acc1);
    }
  }
}

/** Bitwise-OR the already-solved effect summaries of all outgoing callees from a node in an SCC. */
export function xaAirLSccCalleesEff(callees: XaAirLStrList, effM: XaAirLEffMap, acc: bigint): bigint {
  if ((callees === null)) {
    return acc;
  } else {
    const e = xaSbGetVal(head(callees), effM);
    return xaAirLSccCalleesEff(tail(callees), effM, ((e === null) ? acc : (acc | e)));
  }
}

/**
 * Compute the combined effect bitmask for an entire strongly connected component from its local effects
 * and outgoing callee summaries.
 */
export function xaAirLSccComputeEff(nodes: unknown, leffM: unknown, adjM: unknown, effM: unknown, acc: unknown): unknown {
  if ((nodes === null)) {
    return acc;
  } else {
    const u = head(nodes);
    const le = xaSbGetVal(u, leffM);
    const ah = xaSbGet(u, adjM);
    const acc1 = ((le === null) ? acc : (acc | le));
    const acc2 = ((ah === null) ? acc1 : xaAirLSccCalleesEff(tail(ah), effM, acc1));
    return xaAirLSccComputeEff(tail(nodes), leffM, adjM, effM, acc2);
  }
}

/** Record the solved SCC effect summary for every function belonging to the component. */
export function xaAirLSccStoreEff(nodes: unknown, sccEff: unknown, effM: unknown): unknown {
  if ((nodes === null)) {
    return effM;
  } else {
    return xaAirLSccStoreEff(tail(nodes), sccEff, xaSbPut(head(nodes), sccEff, effM));
  }
}

/**
 * Iterative Tarjan's SCC traversal over the call graph, solving effect summaries bottom-up and marking
 * cyclic SCCs with divergence bit 64.
 */
export function xaAirLTarjanDfs(dfsStk: unknown, leffM: unknown, adjM: unknown, idxM: unknown, lowM: unknown, nextIdx: unknown, sccStk: unknown, onScc: unknown, effM: unknown): unknown {
  if ((dfsStk === null)) {
    return [idxM, lowM, nextIdx, sccStk, onScc, effM];
  } else {
    const top = head(dfsStk);
    const u = nth(0n, top);
    const rem = nth(1n, top);
    if (pairp(rem)) {
      const v = head(rem);
      const dfs1 = cons([u, tail(rem)], tail(dfsStk));
      const vIdx = xaSbGetVal(v, idxM);
      if ((vIdx === null)) {
        const ah = xaSbGet(v, adjM);
        const vc = ((ah === null) ? null : tail(ah));
        return xaAirLTarjanDfs(cons([v, vc], dfs1), leffM, adjM, xaSbPut(v, nextIdx, idxM), xaSbPut(v, nextIdx, lowM), al_wrap((nextIdx + 1n)), cons(v, sccStk), xaSbPut(v, true, onScc), effM);
      } else if (al_truthy(xaSbHasP(v, onScc))) {
        const uLow = xaSbGetVal(u, lowM);
        const low1 = ((vIdx < uLow) ? xaSbPut(u, vIdx, lowM) : lowM);
        return xaAirLTarjanDfs(dfs1, leffM, adjM, idxM, low1, nextIdx, sccStk, onScc, effM);
      } else {
        return xaAirLTarjanDfs(dfs1, leffM, adjM, idxM, lowM, nextIdx, sccStk, onScc, effM);
      }
    } else {
      const remDfs = tail(dfsStk);
      const uIdx = xaSbGetVal(u, idxM);
      const uLow = xaSbGetVal(u, lowM);
      const low1 = (
        pairp(remDfs)
          ? (() => {
            const p = nth(0n, head(remDfs));
            const pLow = xaSbGetVal(p, lowM);
            if ((uLow < pLow)) {
              return xaSbPut(p, uLow, lowM);
            } else {
              return lowM;
            }
          })()
          : lowM
      );
      if ((!(uLow === uIdx))) {
        return xaAirLTarjanDfs(remDfs, leffM, adjM, idxM, low1, nextIdx, sccStk, onScc, effM);
      } else {
        const pr = xaAirLTarjanPopScc(sccStk, onScc, u, null);
        const nodes = nth(0n, pr);
        const sccStk1 = nth(1n, pr);
        const onScc1 = nth(2n, pr);
        const cycP = (
          pairp(tail(nodes))
            ? true
            : (() => {
              const ah = xaSbGet(u, adjM);
              return ((!(ah === null)) ? xaAirLHasStrP(tail(ah), u) : null);
            })()
        );
        const baseEff = (al_truthy(cycP) ? 64n : 0n);
        const sccEff = xaAirLSccComputeEff(nodes, leffM, adjM, effM, baseEff);
        const effM1 = xaAirLSccStoreEff(nodes, sccEff, effM);
        return xaAirLTarjanDfs(remDfs, leffM, adjM, idxM, low1, nextIdx, sccStk1, onScc1, effM1);
      }
    }
  }
}

/** Drive Tarjan's SCC effect propagation across all unvisited functions in the module. */
export function xaAirLTarjanOuter(infos: unknown, leffM: unknown, adjM: unknown, idxM: unknown, lowM: unknown, nextIdx: unknown, sccStk: unknown, onScc: unknown, effM: unknown): unknown {
  if ((infos === null)) {
    return effM;
  } else {
    const u = nth(0n, head(infos));
    if (al_truthy(xaSbHasP(u, idxM))) {
      return xaAirLTarjanOuter(tail(infos), leffM, adjM, idxM, lowM, nextIdx, sccStk, onScc, effM);
    } else {
      const ah = xaSbGet(u, adjM);
      const uc = ((ah === null) ? null : tail(ah));
      const st = xaAirLTarjanDfs([[u, uc]], leffM, adjM, xaSbPut(u, nextIdx, idxM), xaSbPut(u, nextIdx, lowM), al_wrap((nextIdx + 1n)), cons(u, sccStk), xaSbPut(u, true, onScc), effM);
      return xaAirLTarjanOuter(tail(infos), leffM, adjM, nth(0n, st), nth(1n, st), nth(2n, st), nth(3n, st), nth(4n, st), nth(5n, st));
    }
  }
}

/** Rebuild each AIR function record with its converged interprocedural effect summary bitmask. */
export function xaAirLApplyEffs(fns: unknown, effM: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const fname = xaAirFnName(fn);
    const eff = xaSbGetVal(fname, effM);
    const nfn = xaAirMkFn(
      fname,
      xaAirFnParams(fn),
      xaAirFnRets(fn),
      eff,
      xaAirFnCaps(fn),
      xaAirFnBlocks(fn),
      xaAirFnValtbl(fn),
      xaAirFnValord(fn),
      xaAirFnBlkidx(fn),
      xaAirFnAttrs(fn)
    );
    return xaAirLApplyEffs(tail(fns), effM, cons(nfn, acc));
  }
}

/** Run the call-graph SCC effect summary fixpoint pass with explicit privilege flag (`priv-p`). */
export function xaAirLFixEffectsOpts(fns: unknown, privP: unknown): unknown {
  const fns0 = (al_truthy(privP) ? fns : xaAirRtR5SplitFns(fns));
  const fnMap = xaAirLBuildFnMap(fns0, new Map());
  const infos = xaAirLCollectLocalInfos(fns0, fnMap, privP, null);
  const maps = xaAirLBuildLeffAdj(infos, new Map(), new Map());
  const effM = xaAirLTarjanOuter(infos, head(maps), tail(maps), new Map(), new Map(), 0n, null, new Map(), new Map());
  return xaAirLApplyEffs(fns0, effM, null);
}

/** Run the call-graph SCC effect summary fixpoint pass (unprivileged default) and attach effect masks to all functions. */
export function xaAirLFixEffects(fns: unknown): unknown {
  return xaAirLFixEffectsOpts(fns, null);
}

/** Marshal one evaluated Alien `val` argument into its raw C-ABI AIR scalar for `call.ext`. */
export function xaAirLExtMarshalOne(v: unknown, ty: unknown, st: unknown): unknown {
  if (al_equal(ty, "i64")) {
    return xaAirLEmit1("fa", "i64", "call.rt", [[sym("imm-sym"), "rt_ffi_val_to_i64"], [sym("var"), v]], st);
  } else if ((al_equal(ty, "u64") || al_equal(ty, "c-ptr"))) {
    return xaAirLEmit1("fa", "i64", "call.rt", [[sym("imm-sym"), "rt_ffi_val_to_u64"], [sym("var"), v]], st);
  } else if (al_equal(ty, "i32")) {
    return xaAirLEmit1("fa", "i64", "call.rt", [[sym("imm-sym"), "rt_ffi_val_to_i32"], [sym("var"), v]], st);
  } else if (al_equal(ty, "u32")) {
    return xaAirLEmit1("fa", "i64", "call.rt", [[sym("imm-sym"), "rt_ffi_val_to_u32"], [sym("var"), v]], st);
  } else if (al_equal(ty, "f64")) {
    return xaAirLEmit1("fa", "f64", "call.rt", [[sym("imm-sym"), "rt_ffi_val_to_f64"], [sym("var"), v]], st);
  } else if (al_equal(ty, "f32")) {
    return xaAirLEmit1("fa", "f32", "call.rt", [[sym("imm-sym"), "rt_ffi_val_to_f32"], [sym("var"), v]], st);
  } else if (al_equal(ty, "bool")) {
    return xaAirLEmit1("fa", "i64", "call.rt", [[sym("imm-sym"), "rt_ffi_val_to_bool"], [sym("var"), v]], st);
  } else if (al_equal(ty, "c-str")) {
    return xaAirLEmit1(
      "fa",
      "i64",
      "call.rt",
      [[sym("imm-sym"), "rt_ffi_val_to_cstr_buf"], [sym("var"), v]],
      st
    );
  } else if (al_truthy(xaFfiCFnTyP(ty))) {
    return xaAirLEmit1("fa", "i64", "call.rt", [[sym("imm-sym"), "rt_ffi_val_to_u64"], [sym("var"), v]], st);
  } else {
    return xaAirLEmit1("fa", "i64", "call.rt", [[sym("imm-sym"), "rt_ffi_val_to_i64"], [sym("var"), v]], st);
  }
}

/**
 * Lower a canonical `(__xa_ffi_cb "afn" "names" "sig")` form, behind the Tier-1 gate, to the address of its static C-ABI
 * trampoline label (`l.sym.addr`, privileged) boxed as a `c-ptr` value; the label comes from the module callback table.
 */
export function xaAirLLowerFfiCb(expr: unknown, inTail: unknown, wantMv: unknown, kstk: unknown, st: unknown): unknown {
  if ((!al_truthy(xaFfiCbCanonP(expr)))) {
    return xaAirLCont([sym("err"), "air-lower: malformed internal ffi-callback form"], kstk, st);
  } else {
    const cb = xaFfiCbDecode(expr);
    const lbl = (xaAirLStDatatbl(st).get(("CB:" + xaFfiCbSigKey(nth(1n, cb), nth(2n, cb), nth(3n, cb)))) ?? null);
    if ((!stringp(lbl))) {
      return xaAirLCont([sym("err"), ("air-lower: ffi-callback trampoline label not registered for " + nth(1n, cb))], kstk, st);
    } else {
      const st0 = xaAirLEmitFfiSbGate(xaAirLStAddCap(st, 512n));
      const ra = xaAirLEmit1Attrs("cba", "i64", "l.sym.addr", [[sym("imm-sym"), lbl]], [["cap", "ffi"]], st0);
      const rv = xaAirLEmit1(
        "cbv",
        "val",
        "call.rt",
        [[sym("imm-sym"), "rt_ffi_u64_to_val"], [sym("var"), head(ra)]],
        tail(ra)
      );
      return xaAirLReturn([sym("ok"), head(rv)], inTail, wantMv, kstk, tail(rv));
    }
  }
}

/** Seed a lowering data table with `"CB:<sig-key>" -> "__alien_cb_<N>_<fn>"` entries from a callback key map. */
export function xaAirLSeedCbTbl(ks: unknown, cbMap: unknown, tbl: unknown): unknown {
  if ((ks === null)) {
    return tbl;
  } else {
    return xaAirLSeedCbTbl(tail(ks), cbMap, mapPut(tbl, ("CB:" + head(ks)), (cbMap.get(head(ks)) ?? null)));
  }
}

/** Build the initial lowering data table holding the module's callback labels (empty map when there are none). */
export function xaAirLCbDataTbl(cbMap: unknown): unknown {
  if (((cbMap === null) || (al_len(cbMap) === 0n))) {
    return new Map();
  } else {
    return xaAirLSeedCbTbl(mapKeys(cbMap), cbMap, new Map());
  }
}

/** Tail-recursively marshal all evaluated Alien arguments of an `extern-c` call into raw AIR operands, counting `c-str` args. */
export function xaAirLExtMarshalArgs(vnames: unknown, params: unknown, acc: unknown, cstrCnt: unknown, st: unknown): unknown {
  if (((vnames === null) || (params === null))) {
    return [reverse(acc), cstrCnt, st];
  } else {
    const ty = tail(head(params));
    const r = xaAirLExtMarshalOne(head(vnames), ty, st);
    const nc = (al_equal(ty, "c-str") ? al_wrap((cstrCnt + 1n)) : cstrCnt);
    return xaAirLExtMarshalArgs(tail(vnames), tail(params), cons([sym("var"), head(r)], acc), nc, tail(r));
  }
}

/** Emit the `call.ext` instruction with raw return type matching `rty` (or 0 dsts for `"void"`). */
export function xaAirLExtEmitCall(rty: unknown, cargs: unknown, attrs: unknown, st: unknown): unknown {
  if (al_equal(rty, "void")) {
    return cons(null, xaAirLEmitInst(xaAirMkInst(null, "call.ext", cargs, null, null, attrs), st));
  } else if (al_equal(rty, "f64")) {
    return xaAirLEmit1Attrs("er", "f64", "call.ext", cargs, attrs, st);
  } else if (al_equal(rty, "f32")) {
    return xaAirLEmit1Attrs("er", "f32", "call.ext", cargs, attrs, st);
  } else {
    return xaAirLEmit1Attrs("er", "i64", "call.ext", cargs, attrs, st);
  }
}

/** Emit `cnt` calls to `rt_ffi_cleanup_pop_one` to unwind temporary `c-str` argument buffers after `call.ext`. */
export function xaAirLExtEmitCleanups(cnt: unknown, st: unknown): unknown {
  if ((cnt <= 0n)) {
    return st;
  } else {
    return xaAirLExtEmitCleanups(al_wrap((cnt - 1n)), xaAirLEmit0("call.rt", [[sym("imm-sym"), "rt_ffi_cleanup_pop_one"]], st));
  }
}

/**
 * Unmarshal the raw C-ABI return value of `call.ext` back into a tagged Alien `val` (a C `bool` keeps only its
 * ABI-defined low byte, so garbage above bit 7 in x0/rax never reads as true).
 */
export function xaAirLExtUnmarshalRet(rty: unknown, rawV: unknown, st: unknown): unknown {
  if (al_equal(rty, "void")) {
    return xaAirLEmitNil(st);
  } else if (al_equal(rty, "i64")) {
    return xaAirLEmit1("rv", "val", "call.rt", [[sym("imm-sym"), "rt_ffi_i64_to_val"], [sym("var"), rawV]], st);
  } else if ((al_equal(rty, "u64") || al_equal(rty, "c-ptr"))) {
    return xaAirLEmit1("rv", "val", "call.rt", [[sym("imm-sym"), "rt_ffi_u64_to_val"], [sym("var"), rawV]], st);
  } else if (al_equal(rty, "i32")) {
    const r1 = xaAirLEmit1("s1", "i64", "l.shl", [[sym("var"), rawV], [sym("imm-i"), 32n]], st);
    const r2 = xaAirLEmit1("s2", "i64", "l.sar", [[sym("var"), head(r1)], [sym("imm-i"), 32n]], tail(r1));
    return xaAirLEmit1(
      "rv",
      "val",
      "call.rt",
      [[sym("imm-sym"), "rt_ffi_i64_to_val"], [sym("var"), head(r2)]],
      tail(r2)
    );
  } else if (al_equal(rty, "u32")) {
    const r1 = xaAirLEmit1("u1", "i64", "l.and", [[sym("var"), rawV], [sym("imm-i"), 4294967295n]], st);
    return xaAirLEmit1(
      "rv",
      "val",
      "call.rt",
      [[sym("imm-sym"), "rt_ffi_u64_to_val"], [sym("var"), head(r1)]],
      tail(r1)
    );
  } else if (al_equal(rty, "f64")) {
    return xaAirLEmit1("rv", "val", "call.rt", [[sym("imm-sym"), "rt_ffi_box_f64"], [sym("var"), rawV]], st);
  } else if (al_equal(rty, "f32")) {
    const r1 = xaAirLEmit1("fd", "f64", "l.cvt.f64.f32", [[sym("var"), rawV]], st);
    return xaAirLEmit1(
      "rv",
      "val",
      "call.rt",
      [[sym("imm-sym"), "rt_ffi_box_f64"], [sym("var"), head(r1)]],
      tail(r1)
    );
  } else if (al_equal(rty, "bool")) {
    const r1 = xaAirLEmit1("b8", "i64", "l.and", [[sym("var"), rawV], [sym("imm-i"), 255n]], st);
    return xaAirLEmit1(
      "rv",
      "val",
      "call.rt",
      [[sym("imm-sym"), "rt_ffi_bool_to_val"], [sym("var"), head(r1)]],
      tail(r1)
    );
  } else {
    return xaAirLEmitNil(st);
  }
}

/** Test whether any signature entry in `fn-sigs` represents an `(extern-c ...)` declaration. */
export function xaAirLHasExternCSigsLoop(ks: unknown, fnSigs: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else {
    const sig = xaSbGetVal(head(ks), fnSigs);
    if ((pairp(sig) && (xaListLen(sig) > 6n) && al_eq(nth(6n, sig), sym("extern-c")))) {
      return true;
    } else {
      return xaAirLHasExternCSigsLoop(tail(ks), fnSigs);
    }
  }
}

/** Return true when `fn-sigs` contains at least one `(extern-c ...)` declaration. */
export function xaAirLHasExternCSigsP(fnSigs: unknown): unknown {
  if ((fnSigs === null)) {
    return null;
  } else {
    return xaAirLHasExternCSigsLoop(mapKeys(fnSigs), fnSigs);
  }
}

/** Seed `fn-sigs` with `(extern-c ...)` declarations collected on `cmod`. */
export function xaAirLCmodAddExterns(exts: unknown, fnSigs: unknown): unknown {
  if ((exts === null)) {
    return fnSigs;
  } else {
    const d = head(exts);
    const anm = xaFfiExtAlienName(d);
    const csym = xaFfiExtCSym(d);
    const ps = xaFfiExtParams(d);
    const rty = xaFfiExtRet(d);
    return xaAirLCmodAddExterns(tail(exts), xaSbPut(anm, [xaFfiListLen(ps), 1n, 512n, null, null, null, sym("extern-c"), csym, ps, rty], fnSigs));
  }
}

/**
 * Lower a module's top-level S-expression forms into an AIR-H module, supporting custom entry name,
 * pure-closure flag, and external function signatures.
 */
export function xaAirLowerModFormsExt(modName: unknown, forms0: unknown, topFnName: unknown, pureCloVerified: unknown, extSigs: unknown): unknown {
  const mn = (() => {
    const s = xaAirIdentStr(modName);
    if (stringp(s)) {
      return s;
    } else {
      return "module";
    }
  })();
  const tfn = ((topFnName === null) ? "xa_main" : ((stringp(topFnName) && (al_len(topFnName) > 0n)) ? topFnName : (() => {
    const ts = xaAirIdentStr(topFnName);
    if (stringp(ts)) {
      return ts;
    } else {
      return "xa_main";
    }
  })()));
  if ((!al_truthy(xaAirProperListP(forms0)))) {
    return xaAirErr("air-lower: forms must be a proper list");
  } else {
    const forms = head(xaFfiCbRewriteBody(forms0));
    const cbMap = tail(xaFfiCollectCallbacksForms(forms));
    const sr = xaAirLScanTopLoop(forms, ((extSigs === null) ? new Map() : extSigs), null, null, tfn);
    if (al_truthy(xaAirErrP(sr))) {
      return sr;
    } else {
      const fnSigs = nth(0n, tail(sr));
      const defs = nth(1n, tail(sr));
      const hasExt = al_or(xaAirLHasExternCSigsP(fnSigs), () => al_bool((al_len(cbMap) > 0n)));
      const st0 = xaAirLMkSt(fnSigs, xaAirLCbDataTbl(cbMap), null, 0n);
      const st0a = xaAirLStSetOpts(st0, pureCloVerified, null, null, tfn);
      const lr = xaAirLLowerDefsLoop(defs, st0a, null);
      if (al_truthy(xaAirErrP(lr))) {
        return lr;
      } else {
        const fns0 = head(tail(lr));
        const data = tail(tail(lr));
        const fns = xaAirLFixEffectsOpts(fns0, null);
        const mattrs = ["target-independent"];
        return xaAirOk(xaAirMkMod(mn, data, fns, mattrs));
      }
    }
  }
}

/** Internal wrapper forwarding module-form lowering with no external signatures. */
export function xaAirLLowerModFormsOpts(modName: unknown, forms: unknown, topFnName: unknown, pureCloVerified: unknown): unknown {
  return xaAirLowerModFormsExt(modName, forms, topFnName, pureCloVerified, null);
}

