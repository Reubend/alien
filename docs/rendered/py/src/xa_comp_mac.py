# [Alien pure view (python) | 197 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# List of strings used in compiler-analysis symbol and binding passes.
type XaCompAnaStrList = list[str]

# Pair of strings used in compiler-analysis rename and alias maps.
type XaCompAnaStrPair = tuple[str, str]

# Generic list of `(a . b)` pairs for compiler-analysis association tables.
type XaCompAnaPairList[A, B] = list[tuple[A, B]]

# Constructs the 27-field compiler module state (hot/cold code streams, label counter, and 24-slot metadata vector).
def make_xa_cmod(xcmcode, xcmcold, xcmid, xcmfuns, xcmfunord, xcmglobs, xcmglobord, xcmtops, xcmlams, xcmsyms, xcmsymord, xcmstrs, xcmstrord, xcmbigs, xcmbigord, xcmquos, xcmdata, xcminline, xcmlocals, xcmexports, xcmfixparams, xcmprof, xcmobjpfx, xcmpure, xcmo2, xcmqlbls, xcmdbg):
    return cons(
        xcmcode,
        cons(
            xcmcold,
            cons(
                xcmid,
                [
                    xcmfuns,
                    xcmfunord,
                    xcmglobs,
                    xcmglobord,
                    xcmtops,
                    xcmlams,
                    xcmsyms,
                    xcmsymord,
                    xcmstrs,
                    xcmstrord,
                    xcmbigs,
                    xcmbigord,
                    xcmquos,
                    xcmdata,
                    xcminline,
                    xcmlocals,
                    xcmexports,
                    xcmfixparams,
                    xcmprof,
                    xcmobjpfx,
                    xcmpure,
                    xcmo2,
                    xcmqlbls,
                    xcmdbg
                ]
            )
        )
    )

# Functionally replaces the 24-slot metadata vector of an xa-cmod while keeping its hot/cold code lists and id counter.
def xa_cmod_with_v(mod, nv):
    r1 = tail(mod)
    r2 = tail(r1)
    return cons(head(mod), cons(head(r1), cons(head(r2), nv)))

# Returns the module's hot IR instruction stream (stored in reverse emission order).
def xa_cmod_xcmcode(item):
    return head(item)

# Returns the module's cold IR instruction stream for slow paths and runtime error traps.
def xa_cmod_xcmcold(item):
    return head(tail(item))

# Returns the module's next monotonic numeric id for labels, symbols, strings, and quoted data.
def xa_cmod_xcmid(item):
    return head(tail(tail(item)))

# Returns the module's compiled function table mapping function names to metadata.
def xa_cmod_xcmfuns(item):
    return al_at(tail(tail(tail(item))), 0)

# Returns the deterministic emission order list of compiled functions in the module.
def xa_cmod_xcmfunord(item):
    return al_at(tail(tail(tail(item))), 1)

# Returns the module's global variable table.
def xa_cmod_xcmglobs(item):
    return al_at(tail(tail(tail(item))), 2)

# Returns the deterministic declaration order list of module globals.
def xa_cmod_xcmglobord(item):
    return al_at(tail(tail(tail(item))), 3)

# Returns the list of top-level initialization expressions to emit into the module entry point.
def xa_cmod_xcmtops(item):
    return al_at(tail(tail(tail(item))), 4)

# Returns the table of closure-lifted anonymous lambda definitions in the module.
def xa_cmod_xcmlams(item):
    return al_at(tail(tail(tail(item))), 5)

# Returns the interned symbol lookup map (lowercased name -> numeric symbol id).
def xa_cmod_xcmsyms(item):
    return al_at(tail(tail(tail(item))), 6)

# Returns the deterministic registration order of interned symbols for static data emission.
def xa_cmod_xcmsymord(item):
    return al_at(tail(tail(tail(item))), 7)

# Returns the interned string literal map (string -> numeric string id).
def xa_cmod_xcmstrs(item):
    return al_at(tail(tail(tail(item))), 8)

# Returns the deterministic registration order of interned string literals.
def xa_cmod_xcmstrord(item):
    return al_at(tail(tail(tail(item))), 9)

# Returns the interned bigint literal map (decimal string -> numeric bigint id).
def xa_cmod_xcmbigs(item):
    return al_at(tail(tail(tail(item))), 10)

# Returns the deterministic registration order of interned bigint literals.
def xa_cmod_xcmbigord(item):
    return al_at(tail(tail(tail(item))), 11)

# Returns the list of registered quoted-datum constants awaiting static/init construction.
def xa_cmod_xcmquos(item):
    return al_at(tail(tail(tail(item))), 12)

# Returns the module's static data segment entries.
def xa_cmod_xcmdata(item):
    return al_at(tail(tail(tail(item))), 13)

# Returns the inline-candidate table populated for direct function inlining.
def xa_cmod_xcminline(item):
    return al_at(tail(tail(tail(item))), 14)

# Returns the set of module-local (`defun-local`/`def-`) function names.
def xa_cmod_xcmlocals(item):
    return al_at(tail(tail(tail(item))), 15)

# Returns the module's explicit export list for cross-module visibility and tree shaking.
def xa_cmod_xcmexports(item):
    return al_at(tail(tail(tail(item))), 16)

# Returns the fixnum-parameter analysis table recording parameters proven to hold tagged fixnums.
def xa_cmod_xcmfixparams(item):
    return al_at(tail(tail(tail(item))), 17)

# Returns whether compiler profiling instrumentation is enabled for the module.
def xa_cmod_xcmprof(item):
    return al_at(tail(tail(tail(item))), 18)

# Returns the symbol/label prefix used when compiling separate `.xao` object files.
def xa_cmod_xcmobjpfx(item):
    return al_at(tail(tail(tail(item))), 19)

# Returns whether `--pure` immutability semantics are enforced on the module.
def xa_cmod_xcmpure(item):
    return al_at(tail(tail(tail(item))), 20)

# Returns the `-O2` flag or extended analysis tuple `(o2-p lintbl typtbl cflags retguard extra)`.
def xa_cmod_xcmo2(item):
    return al_at(tail(tail(tail(item))), 21)

# Reports whether `-O2` optimization mode is enabled, handling both bare boolean, `'size` (`-Os`), and tuple `xcmo2` forms.
def xa_cmod_o2_p(mod):
    o2 = xa_cmod_xcmo2(mod)
    if pairp(o2):
        return head(o2)
    else:
        return al_bool((not (o2 is None)))

# Reports whether `-Os` size-aware optimization mode (`'size`) is enabled on `mod`.
def xa_cmod_opt_size_p(mod):
    o2 = xa_cmod_xcmo2(mod)
    return al_eq((head(o2) if pairp(o2) else o2), sym("size"))

# Extracts the FBIP linear-ownership table from slot 1 of the module's `xcmo2` tuple.
def xa_cmod_lintbl(mod):
    o2 = xa_cmod_xcmo2(mod)
    if pairp(o2):
        r1 = tail(o2)
        if pairp(r1):
            return head(r1)
        else:
            return r1
    else:
        return None

# Extracts the gradual type-checker table `(fntypes . stypes)` from slot 2 of `xcmo2`.
def xa_cmod_typtbl(mod):
    o2 = xa_cmod_xcmo2(mod)
    if (pairp(o2) and pairp(tail(o2)) and pairp(tail(tail(o2)))):
        return nth(2, o2)
    else:
        return None

# Extracts the compiler-flags tuple `(contracts caps sandbox trace-fn)` from slot 3 of `xcmo2`.
def xa_cmod_cflags(mod):
    o2 = xa_cmod_xcmo2(mod)
    if (pairp(o2) and pairp(tail(o2)) and pairp(tail(tail(o2))) and pairp(tail(tail(tail(o2))))):
        return nth(3, o2)
    else:
        return None

# Reports whether runtime `requires`/`ensures`/`decreases` contract checking is active.
def xa_cmod_contracts_p(mod):
    cf = xa_cmod_cflags(mod)
    if pairp(cf):
        return al_bool((not (head(cf) is None)))
    else:
        return None

# Extracts the static `--caps` capability allowlist from the module's compiler flags.
def xa_cmod_caps(mod):
    cf = xa_cmod_cflags(mod)
    if (pairp(cf) and pairp(tail(cf))):
        return nth(1, cf)
    else:
        return None

# Reports whether sandbox compilation mode is enabled (disallowing JIT and capability escapes).
def xa_cmod_sandbox_p(mod):
    cf = xa_cmod_cflags(mod)
    if (pairp(cf) and pairp(tail(cf)) and pairp(tail(tail(cf)))):
        return al_bool((not (nth(2, cf) is None)))
    else:
        return None

# Extracts the optional `--trace` target function pattern from the module's compiler flags.
def xa_cmod_trace_fn(mod):
    cf = xa_cmod_cflags(mod)
    if (pairp(cf) and pairp(tail(cf)) and pairp(tail(tail(cf))) and pairp(tail(tail(tail(cf))))):
        return nth(3, cf)
    else:
        return None

# Returns t when `fname` is an internal embedded stdlib helper excluded from `--trace "*"` (preventing recursive
# tracing when the tracer calls `xa-std-json-str` -> `xa-json-*` escapers, or traced key sorts reach `xa-u32-cmp`).
def xa_trace_std_helper_p(fname: str) -> bool:
    n = al_len(fname)
    return (
        (al_bool((n >= 7)) and al_equal(al_sub(fname, 0, 7), "xa-std-")) or
        (
            (al_bool((n >= 8)) and al_equal(al_sub(fname, 0, 8), "xa-json-")) or
            (
                (al_bool((n >= 7)) and al_equal(al_sub(fname, 0, 7), "xa-u32-")) or
                (
                    (al_bool((n >= 8)) and al_equal(al_sub(fname, 0, 8), "xa-kcmp-")) or
                    (al_bool((n >= 8)) and al_equal(al_sub(fname, 0, 8), "xa-pvec-"))
                )
            )
        )
    )

# Tests whether a function name matches the `--trace` filter; wildcard `*` excludes internal stdlib helpers.
def xa_trace_matches_p(tfn, fname: str) -> bool:
    if ((tfn is None) or al_equal(al_len(tfn), 0) or al_equal(al_len(fname), 0)):
        return None
    elif al_equal(tfn, "*"):
        return al_bool((not al_truthy(xa_trace_std_helper_p(fname))))
    else:
        return al_equal(tfn, fname)

# Bounds-safe list indexing helper for reading optional trailing slots of versioned metadata tuples.
def xa_nth_safe(n: int, xs):
    if (not pairp(xs)):
        return None
    elif al_num_eq(n, 0):
        return head(xs)
    elif (not pairp(tail(xs))):
        return None
    elif al_num_eq(n, 1):
        return head(tail(xs))
    else:
        return xa_nth_safe(al_wrap((n - 2)), tail(tail(xs)))

# Rejects incompatible `--strict-types` and `--no-typecheck` flags when both `cflags` slots 6 and 8 are set.
def xa_check_strict_notc_conflict(mod):
    cf = xa_cmod_cflags(mod)
    if ((not (xa_nth_safe(6, cf) is None)) and (not (xa_nth_safe(8, cf) is None))):
        raise RuntimeError("CLI error: --strict-types cannot be combined with --no-typecheck")
    else:
        return True

# Extracts the return-guard analysis table from slot 4 of the module's `xcmo2` tuple.
def xa_cmod_retguard(mod):
    o2 = xa_cmod_xcmo2(mod)
    if pairp(o2):
        return xa_nth_safe(4, o2)
    else:
        return None

# Extracts the extended analysis pair `(utbl fncaps)` from slot 5 of `xcmo2`.
def xa_cmod_extra(mod):
    o2 = xa_cmod_xcmo2(mod)
    if pairp(o2):
        return xa_nth_safe(5, o2)
    else:
        return None

# Functionally replaces slot 21 (`xcmo2`) inside the module's metadata vector.
def xa_cmod_set_o2(mod, o2val):
    return xa_cmod_with_v(mod, map_put(tail(tail(tail(mod))), 21, o2val))

# Updates the FBIP linear-ownership table inside `xcmo2` while preserving all sibling slots.
def xa_cmod_set_lintbl(mod, lintbl):
    return xa_cmod_set_o2(mod, [
        xa_cmod_o2_p(mod),
        lintbl,
        xa_cmod_typtbl(mod),
        xa_cmod_cflags(mod),
        xa_cmod_retguard(mod),
        xa_cmod_extra(mod)
    ])

# Updates the gradual type table inside `xcmo2` while preserving all sibling slots.
def xa_cmod_set_typtbl(mod, typtbl):
    return xa_cmod_set_o2(mod, [
        xa_cmod_o2_p(mod),
        xa_cmod_lintbl(mod),
        typtbl,
        xa_cmod_cflags(mod),
        xa_cmod_retguard(mod),
        xa_cmod_extra(mod)
    ])

# Updates the compiler-flags tuple inside `xcmo2` while preserving all sibling slots.
def xa_cmod_set_cflags(mod, cflags):
    return xa_cmod_set_o2(mod, [
        xa_cmod_o2_p(mod),
        xa_cmod_lintbl(mod),
        xa_cmod_typtbl(mod),
        cflags,
        xa_cmod_retguard(mod),
        xa_cmod_extra(mod)
    ])

# Updates the extended analysis tuple `(utbl fncaps)` in slot 5 of `xcmo2`.
def xa_cmod_set_extra(mod, extra):
    return xa_cmod_set_o2(mod, [
        xa_cmod_o2_p(mod),
        xa_cmod_lintbl(mod),
        xa_cmod_typtbl(mod),
        xa_cmod_cflags(mod),
        xa_cmod_retguard(mod),
        extra
    ])

# Extracts the affine/linear uniqueness (`!T`) ownership table from the module's extra payload.
def xa_cmod_utbl(mod):
    ex = xa_cmod_extra(mod)
    if pairp(ex):
        return head(ex)
    else:
        return None

# Updates the uniqueness-ownership table in the module's extra payload while keeping `fncaps` and `ffi`.
def xa_cmod_set_utbl(mod, utbl):
    return xa_cmod_set_extra(mod, [utbl, xa_cmod_fncaps(mod), xa_cmod_ffi(mod)])

# Extracts the per-function capability table from slot 1 of the module's extra payload.
def xa_cmod_fncaps(mod):
    ex = xa_cmod_extra(mod)
    if (pairp(ex) and pairp(tail(ex))):
        return head(tail(ex))
    else:
        return None

# Updates the per-function capability table in the module's extra payload while keeping `utbl` and `ffi`.
def xa_cmod_set_fncaps(mod, fncaps):
    return xa_cmod_set_extra(mod, [xa_cmod_utbl(mod), fncaps, xa_cmod_ffi(mod)])

# Extracts the FFI declarations pair `(externs . exports)` from slot 2 of the module's extra payload.
def xa_cmod_ffi(mod):
    ex = xa_cmod_extra(mod)
    if (pairp(ex) and pairp(tail(ex)) and pairp(tail(tail(ex)))):
        return head(tail(tail(ex)))
    else:
        return None

# Updates the FFI declarations pair `(externs . exports)` in the module's extra payload while keeping `utbl` and `fncaps`.
def xa_cmod_set_ffi(mod, ffi):
    return xa_cmod_set_extra(mod, [xa_cmod_utbl(mod), xa_cmod_fncaps(mod), ffi])

# Constructs the 14-slot per-function codegen context tracking stack layout, lexical env, TCO/leaf state, and regs.
def make_xa_fnctx(xfcfn, xfcbodylbl, xfcenv, xfcparlocs, xfcslot, xfcmaxslot, xfcboxed, xfccapt, xfcparams, xfcmut, xfcleaf, xfcfreeregs, xfcinlinedepth, xfcfix):
    return [
        xfcfn,
        xfcbodylbl,
        xfcenv,
        xfcparlocs,
        xfcslot,
        xfcmaxslot,
        xfcboxed,
        xfccapt,
        xfcparams,
        xfcmut,
        xfcleaf,
        xfcfreeregs,
        xfcinlinedepth,
        xfcfix
    ]

# Returns the name of the function currently being compiled.
def xa_fnctx_xfcfn(item):
    return al_at(item, 0)

# Returns the loop-entry label used by self-tail-call optimization (self-TCO).
def xa_fnctx_xfcbodylbl(item):
    return al_at(item, 1)

# Returns the lexical variable-to-location environment for the current function.
def xa_fnctx_xfcenv(item):
    return al_at(item, 2)

# Returns the ordered parameter storage locations used to reload arguments on self-TCO jumps.
def xa_fnctx_xfcparlocs(item):
    return al_at(item, 3)

# Returns the next available stack-frame spill slot index.
def xa_fnctx_xfcslot(item):
    return al_at(item, 4)

# Returns the high-water mark of stack slots allocated in the current function frame.
def xa_fnctx_xfcmaxslot(item):
    return al_at(item, 5)

# Returns the set of mutable captured variables allocated in heap boxes.
def xa_fnctx_xfcboxed(item):
    return al_at(item, 6)

# Returns the closure capture list for the current lambda or function.
def xa_fnctx_xfccapt(item):
    return al_at(item, 7)

# Returns the current function's formal parameter list.
def xa_fnctx_xfcparams(item):
    return al_at(item, 8)

# Returns the set of variables mutated via assignment inside the current function.
def xa_fnctx_xfcmut(item):
    return al_at(item, 9)

# Returns whether the current function is a zero-call leaf eligible for frameless/fast codegen.
def xa_fnctx_xfcleaf(item):
    return al_at(item, 10)

# Returns the list of currently unallocated callee-saved registers available for local bindings.
def xa_fnctx_xfcfreeregs(item):
    return al_at(item, 11)

# Returns the current direct-inlining recursion depth to bound code growth.
def xa_fnctx_xfcinlinedepth(item):
    return al_at(item, 12)

# Returns the set of variables statically known to hold tagged fixnums in the current function.
def xa_fnctx_xfcfix(item):
    return al_at(item, 13)

# Linear string-key alist lookup used by the `xa-cmod-upd` and `xa-fnctx-upd` record-update macros.
def xa_upd_assoc_get(k, al):
    if (al is None):
        return None
    elif al_equal(k, head(head(al))):
        return head(al)
    else:
        return xa_upd_assoc_get(k, tail(al))

# Validates keyword/value pairs for record-update macros, rejecting odd counts, unknown fields, and duplicates.
def xa_upd_parse_kvs(kvs, fields, seen):
    if (kvs is None):
        return seen
    elif (pairp(tail(kvs)) is None):
        raise RuntimeError("xa-upd: odd number of keyword/value arguments")
    elif (symbolp(head(kvs)) is None):
        raise RuntimeError("xa-upd: expected keyword symbol")
    else:
        kn = string_downcase(str(head(kvs)))
        if (xa_upd_assoc_get(kn, fields) is None):
            raise RuntimeError(("xa-upd: unknown field " + kn))
        elif (not (xa_upd_assoc_get(kn, seen) is None)):
            raise RuntimeError(("xa-upd: duplicate field " + kn))
        else:
            return xa_upd_parse_kvs(tail(tail(kvs)), fields, cons(cons(kn, head(tail(kvs))), seen))

# Builds the positional constructor argument list for a record-update macro, keeping unchanged fields via getters.
def xa_upd_build_args(fields, mvar, kvmap, acc):
    if (fields is None):
        return reverse(acc)
    else:
        f = head(fields)
        hit = xa_upd_assoc_get(head(f), kvmap)
        expr = ([tail(f), mvar] if (hit is None) else tail(hit))
        return xa_upd_build_args(tail(fields), mvar, kvmap, cons(expr, acc))

# Canonical ordered keyword-to-accessor table for all 27 `xa-cmod` fields, driving `xa-cmod-upd`.
def xa_cmod_fields_alist():
    return [
        cons(":code", sym("xa-cmod-xcmcode")),
        cons(":cold", sym("xa-cmod-xcmcold")),
        cons(":id", sym("xa-cmod-xcmid")),
        cons(":funs", sym("xa-cmod-xcmfuns")),
        cons(":funord", sym("xa-cmod-xcmfunord")),
        cons(":globs", sym("xa-cmod-xcmglobs")),
        cons(":globord", sym("xa-cmod-xcmglobord")),
        cons(":tops", sym("xa-cmod-xcmtops")),
        cons(":lams", sym("xa-cmod-xcmlams")),
        cons(":syms", sym("xa-cmod-xcmsyms")),
        cons(":symord", sym("xa-cmod-xcmsymord")),
        cons(":strs", sym("xa-cmod-xcmstrs")),
        cons(":strord", sym("xa-cmod-xcmstrord")),
        cons(":bigs", sym("xa-cmod-xcmbigs")),
        cons(":bigord", sym("xa-cmod-xcmbigord")),
        cons(":quos", sym("xa-cmod-xcmquos")),
        cons(":data", sym("xa-cmod-xcmdata")),
        cons(":inline", sym("xa-cmod-xcminline")),
        cons(":locals", sym("xa-cmod-xcmlocals")),
        cons(":exports", sym("xa-cmod-xcmexports")),
        cons(":fixparams", sym("xa-cmod-xcmfixparams")),
        cons(":prof", sym("xa-cmod-xcmprof")),
        cons(":objpfx", sym("xa-cmod-xcmobjpfx")),
        cons(":pure", sym("xa-cmod-xcmpure")),
        cons(":o2", sym("xa-cmod-xcmo2")),
        cons(":qlbls", sym("xa-cmod-xcmqlbls")),
        cons(":dbg", sym("xa-cmod-xcmdbg"))
    ]

# Canonical ordered keyword-to-accessor table for all 14 `xa-fnctx` fields, driving `xa-fnctx-upd`.
def xa_fnctx_fields_alist():
    return [
        cons(":fn", sym("xa-fnctx-xfcfn")),
        cons(":bodylbl", sym("xa-fnctx-xfcbodylbl")),
        cons(":env", sym("xa-fnctx-xfcenv")),
        cons(":parlocs", sym("xa-fnctx-xfcparlocs")),
        cons(":slot", sym("xa-fnctx-xfcslot")),
        cons(":maxslot", sym("xa-fnctx-xfcmaxslot")),
        cons(":boxed", sym("xa-fnctx-xfcboxed")),
        cons(":capt", sym("xa-fnctx-xfccapt")),
        cons(":params", sym("xa-fnctx-xfcparams")),
        cons(":mut", sym("xa-fnctx-xfcmut")),
        cons(":leaf", sym("xa-fnctx-xfcleaf")),
        cons(":freeregs", sym("xa-fnctx-xfcfreeregs")),
        cons(":inlinedepth", sym("xa-fnctx-xfcinlinedepth")),
        cons(":fix", sym("xa-fnctx-xfcfix"))
    ]

# Functional record-update macro for `xa-cmod`; binds non-symbol targets once to avoid duplicate evaluation.
# macro
def xa_cmod_upd(mod, *kvs):
    fields = xa_cmod_fields_alist()
    kvmap = xa_upd_parse_kvs(kvs, fields, None)
    if symbolp(mod):
        return cons(sym("make-xa-cmod"), xa_upd_build_args(fields, mod, kvmap, None))
    else:
        mv = sym("m#")
        return [sym("let"), [[mv, mod]], cons(sym("make-xa-cmod"), xa_upd_build_args(fields, mv, kvmap, None))]

# Functional record-update macro for `xa-fnctx`; binds non-symbol targets once to avoid duplicate evaluation.
# macro
def xa_fnctx_upd(ctx, *kvs):
    fields = xa_fnctx_fields_alist()
    kvmap = xa_upd_parse_kvs(kvs, fields, None)
    if symbolp(ctx):
        return cons(sym("make-xa-fnctx"), xa_upd_build_args(fields, ctx, kvmap, None))
    else:
        cv = sym("c#")
        return [sym("let"), [[cv, ctx]], cons(sym("make-xa-fnctx"), xa_upd_build_args(fields, cv, kvmap, None))]

# Expands a list of string keys into `(equal v ...)` test forms for `xa-str-in` and `xa-str-case`.
# local
def xa_str_eq_list(v, ks, acc):
    if (ks is None):
        return reverse(acc)
    elif (pairp(ks) and stringp(head(ks))):
        return xa_str_eq_list(v, tail(ks), cons([sym("equal"), v, head(ks)], acc))
    else:
        raise RuntimeError("xa-str-case: invalid key pattern")

# Lowers `xa-str-case` branches into `cond` clauses, validating string/list keys and requiring `else`/`t` last.
# local
def xa_str_case_clauses(v, cls, acc):
    if (cls is None):
        return reverse(acc)
    else:
        cl = head(cls)
        if ((pairp(cl) is None) or (tail(cl) is None)):
            raise RuntimeError("xa-str-case: malformed clause")
        else:
            pat = head(cl)
            body = tail(cl)
            if (symbolp(pat) and (al_eq(pat, True) or al_equal(string_downcase(str(pat)), "else"))):
                if (not (tail(cls) is None)):
                    raise RuntimeError("xa-str-case: else/t clause must be last")
                else:
                    return xa_str_case_clauses(v, tail(cls), cons(cons(True, body), acc))
            elif stringp(pat):
                return xa_str_case_clauses(v, tail(cls), cons(cons([sym("equal"), v, pat], body), acc))
            elif (pairp(pat) and (tail(pat) is None) and stringp(head(pat))):
                return xa_str_case_clauses(v, tail(cls), cons(cons([sym("equal"), v, head(pat)], body), acc))
            elif pairp(pat):
                return xa_str_case_clauses(v, tail(cls), cons(cons(cons(sym("or"), xa_str_eq_list(v, pat, None)), body), acc))
            else:
                raise RuntimeError("xa-str-case: invalid key pattern")

# Stage-0 string membership macro expanding to `equal` tests while evaluating non-atomic scrutinees once.
# macro
def xa_str_in(v, *ks):
    if (ks is None):
        if (symbolp(v) or stringp(v) or numberp(v)):
            return None
        else:
            return [sym("progn"), v, None]
    elif (tail(ks) is None):
        return [sym("equal"), v, head(ks)]
    elif (symbolp(v) and (not (v is None)) and (not al_eq(v, True))):
        return cons(sym("or"), xa_str_eq_list(v, ks, None))
    else:
        sv = sym("v#")
        return [sym("let"), [[sv, v]], cons(sym("or"), xa_str_eq_list(sv, ks, None))]

# Stage-0 string dispatch macro expanding to `cond` over `equal` tests with single scrutinee evaluation.
# macro
def xa_str_case(v, *clauses):
    if (clauses is None):
        if (symbolp(v) or stringp(v) or numberp(v)):
            return None
        else:
            return [sym("progn"), v, None]
    elif (symbolp(v) and (not (v is None)) and (not al_eq(v, True))):
        return cons(sym("cond"), xa_str_case_clauses(v, clauses, None))
    else:
        sv = sym("v#")
        return [sym("let"), [[sv, v]], cons(sym("cond"), xa_str_case_clauses(sv, clauses, None))]

# Initializes a fresh empty `xa-cmod` with label counter 1, `--pure` enabled by default, and empty tables.
def xa_cmod_new():
    return make_xa_cmod(None, None, 1, None, None, None, None, None, None, None, None, None, None, None, None, None, None, None, None, None, None, None, "", True, None, None, None)

# Allocates the next monotonic integer id from `xa-cmod` in O(1) without copying the 23-slot metadata vector.
def xa_cmod_next_id(mod):
    r1 = tail(mod)
    r2 = tail(r1)
    nid = head(r2)
    __th_1 = cons(al_wrap((nid + 1)), tail(r2))
    __th_2 = cons(head(r1), __th_1)
    __th_3 = cons(head(mod), __th_2)
    return cons(nid, __th_3)

# Allocates a fresh numeric code label id on the module.
def xa_cmod_label(pfx, mod):
    return xa_cmod_next_id(mod)

# Prepends one IR instruction to the module's hot code stream in O(1).
def xa_cmod_emit(ins, mod):
    return cons(cons(ins, head(mod)), tail(mod))

# Prepends one static data item to the module's data segment (metadata slot 13).
def xa_cmod_emit_data(ins, mod):
    v = tail(tail(tail(mod)))
    return xa_cmod_with_v(mod, map_put(v, 13, cons(ins, al_at(v, 13))))

# Case-insensitively interns a symbol in the module table, assigning a deterministic id and recording emission order.
def xa_cmod_intern_sym(sname, mod):
    low = string_downcase(sname)
    hit = xa_sb_get_val(low, xa_cmod_xcmsyms(mod))
    if (not (hit is None)):
        return cons(hit, mod)
    else:
        pair = xa_cmod_next_id(mod)
        sid = head(pair)
        mod2 = tail(pair)
        v = tail(tail(tail(mod2)))
        ntbl = xa_sb_put(low, sid, al_at(v, 6))
        __th_1 = cons(cons(sid, low), al_at(v, 7))
        __th_2 = map_put(map_put(v, 6, ntbl), 7, __th_1)
        __th_3 = xa_cmod_with_v(mod2, __th_2)
        return cons(sid, __th_3)

# Interns a string literal in the module pool, deduplicating static data while preserving emission order.
def xa_cmod_intern_str(sval, mod):
    hit = xa_sb_get_val(sval, xa_cmod_xcmstrs(mod))
    if (not (hit is None)):
        return cons(hit, mod)
    else:
        pair = xa_cmod_next_id(mod)
        sid = head(pair)
        mod2 = tail(pair)
        v = tail(tail(tail(mod2)))
        ntbl = xa_sb_put(sval, sid, al_at(v, 8))
        __th_1 = cons(cons(sid, sval), al_at(v, 9))
        __th_2 = map_put(map_put(v, 8, ntbl), 9, __th_1)
        __th_3 = xa_cmod_with_v(mod2, __th_2)
        return cons(sid, __th_3)

# Interns a decimal bigint literal string in the module pool for static initialization.
def xa_cmod_intern_big(decstr, mod):
    hit = xa_sb_get_val(decstr, xa_cmod_xcmbigs(mod))
    if (not (hit is None)):
        return cons(hit, mod)
    else:
        pair = xa_cmod_next_id(mod)
        bid = head(pair)
        mod2 = tail(pair)
        v = tail(tail(tail(mod2)))
        ntbl = xa_sb_put(decstr, bid, al_at(v, 10))
        __th_1 = cons(cons(bid, decstr), al_at(v, 11))
        __th_2 = map_put(map_put(v, 10, ntbl), 11, __th_1)
        __th_3 = xa_cmod_with_v(mod2, __th_2)
        return cons(bid, __th_3)

# Registers a quoted datum in the module's quote table under a fresh id.
def xa_cmod_add_quote(qval, mod):
    pair = xa_cmod_next_id(mod)
    qid = head(pair)
    mod2 = tail(pair)
    v = tail(tail(tail(mod2)))
    nq = cons(cons(qid, qval), al_at(v, 12))
    return cons(qid, xa_cmod_with_v(mod2, map_put(v, 12, nq)))

# Checks whether a non-f64 integer fits in Alien's 61-bit signed tagged fixnum range `[-2^60, 2^60 - 1]`.
def xa_fixnum_fits(n):
    return (
        al_bool((not f64p(n))) and
        (al_bool((n >= -1152921504606846976)) and al_bool((n <= 1152921504606846975)))
    )

# Builtin table partition (`a*`): maps name to `(arity direct-rt-label closure-rt-label)`.
def xa_builtin_info_a(name):
    if al_equal(name, "at"):
        return [2, "rt_b_at", "rt_clo_at"]
    elif al_equal(name, "append"):
        return [-1, "rt_b_append", "rt_clo_append"]
    elif al_equal(name, "append-file"):
        return [2, "rt_b_append_file", "rt_clo_append_file"]
    elif al_equal(name, "assoc"):
        return [2, "rt_b_assoc", "rt_clo_assoc"]
    elif al_equal(name, "apply"):
        return [-1, "rt_b_apply", "rt_clo_apply"]
    elif al_equal(name, "adler32-update"):
        return [4, "rt_b_adler32_update", "rt_clo_adler32_update"]
    elif al_equal(name, "adler32-combine"):
        return [3, "rt_b_adler32_combine", "rt_clo_adler32_combine"]
    else:
        return xa_word_builtin_info(name)

# Builtin table partition (`b*`): byte/bytes primitives mapped to `(arity direct-rt-label closure-rt-label)`.
def xa_builtin_info_b(name):
    if al_equal(name, "byte"):
        return [2, "rt_b_char_code_at", "rt_clo_char_code_at"]
    elif al_equal(name, "bytes-byte"):
        return [1, "rt_b_bytes_byte", "rt_clo_bytes_byte"]
    elif al_equal(name, "bytes-u32"):
        return [1, "rt_b_bytes_u32", "rt_clo_bytes_u32"]
    elif al_equal(name, "bytes-u64"):
        return [1, "rt_b_bytes_u64", "rt_clo_bytes_u64"]
    elif al_equal(name, "bytes-concat"):
        return [1, "rt_b_bytes_concat", "rt_clo_bytes_concat"]
    elif al_equal(name, "bytes-patch-u32"):
        return [3, "rt_b_bytes_patch_u32", "rt_clo_bytes_patch_u32"]
    elif al_equal(name, "bytes-write-file"):
        return [3, "rt_b_bytes_write_file", "rt_clo_bytes_write_file"]
    elif al_equal(name, "bytes-u32-at"):
        return [2, "rt_b_bytes_u32_at", "rt_clo_bytes_u32_at"]
    elif al_equal(name, "bytes-u64-at"):
        return [2, "rt_b_bytes_u64_at", "rt_clo_bytes_u64_at"]
    elif al_equal(name, "bytes-skip-ws"):
        return [2, "rt_b_bytes_skip_ws", "rt_clo_bytes_skip_ws"]
    elif al_equal(name, "bytes-scan-atom"):
        return [2, "rt_b_bytes_scan_atom", "rt_clo_bytes_scan_atom"]
    elif al_equal(name, "bytes-find-byte"):
        return [3, "rt_b_bytes_find_byte", "rt_clo_bytes_find_byte"]
    elif al_equal(name, "bytes-find-non-ascii"):
        return [2, "rt_b_bytes_find_non_ascii", "rt_clo_bytes_find_non_ascii"]
    elif al_equal(name, "bytes-find-html-special"):
        return [2, "rt_b_bytes_find_html_special", "rt_clo_bytes_find_html_special"]
    elif al_equal(name, "bytes-find-byte-in"):
        return [4, "rt_b_bytes_find_byte_in", "rt_clo_bytes_find_byte_in"]
    elif al_equal(name, "bytes-find-json-special"):
        return [3, "rt_b_bytes_find_json_special", "rt_clo_bytes_find_json_special"]
    elif al_equal(name, "bytes-skip-json-ws"):
        return [3, "rt_b_bytes_skip_json_ws", "rt_clo_bytes_skip_json_ws"]
    elif al_equal(name, "bytes-span-eq"):
        return [3, "rt_b_string_eq_at", "rt_clo_string_eq_at"]
    elif al_equal(name, "bytes-crc32c"):
        return [3, "rt_b_bytes_crc32c", "rt_clo_bytes_crc32c"]
    elif al_equal(name, "bytes-to-i64-vec"):
        return [3, "rt_b_bytes_to_i64_vec", "rt_clo_bytes_to_i64_vec"]
    elif al_equal(name, "bytes-to-f64-vec"):
        return [3, "rt_b_bytes_to_f64_vec", "rt_clo_bytes_to_f64_vec"]
    elif al_equal(name, "bytes-to-i32-vec"):
        return [3, "rt_b_bytes_to_i32_vec", "rt_clo_bytes_to_i32_vec"]
    elif al_equal(name, "bytes-to-f32-vec"):
        return [3, "rt_b_bytes_to_f32_vec", "rt_clo_bytes_to_f32_vec"]
    elif al_equal(name, "bytes-from-tvec"):
        return [3, "rt_b_bytes_from_tvec", "rt_clo_bytes_from_tvec"]
    elif al_equal(name, "bytes-i64-at"):
        return [2, "rt_b_bytes_i64_at", "rt_clo_bytes_i64_at"]
    else:
        return xa_word_builtin_info(name)

# Builtin table partition (`c*`): cons/list/char/cli primitives mapped to `(arity direct-rt-label closure-rt-label)`.
def xa_builtin_info_c(name):
    if al_equal(name, "cat"):
        return [-1, "rt_b_string_append", "rt_clo_string_append"]
    elif al_equal(name, "cons"):
        return [2, "rt_b_cons", "rt_clo_cons"]
    elif al_equal(name, "car"):
        return [1, "rt_b_car", "rt_clo_car"]
    elif al_equal(name, "cdr"):
        return [1, "rt_b_cdr", "rt_clo_cdr"]
    elif al_equal(name, "cadr"):
        return [1, "rt_b_cadr", "rt_clo_cadr"]
    elif al_equal(name, "cddr"):
        return [1, "rt_b_cddr", "rt_clo_cddr"]
    elif al_equal(name, "caar"):
        return [1, "rt_b_caar", "rt_clo_caar"]
    elif al_equal(name, "cdar"):
        return [1, "rt_b_cdar", "rt_clo_cdar"]
    elif al_equal(name, "char-code"):
        return [1, "rt_b_char_code", "rt_clo_char_code"]
    elif al_equal(name, "char-code-at"):
        return [2, "rt_b_char_code_at", "rt_clo_char_code_at"]
    elif al_equal(name, "cli-args"):
        return [0, "rt_b_cli_args", "rt_clo_cli_args"]
    elif al_equal(name, "crc32c-u8-vec"):
        return [4, "rt_b_crc32c_u8_vec", "rt_clo_crc32c_u8_vec"]
    elif al_equal(name, "crc32c-str"):
        return [4, "rt_b_crc32c_str", "rt_clo_crc32c_str"]
    elif al_equal(name, "crc32-ieee-u8-vec"):
        return [4, "rt_b_crc32_ieee_u8_vec", "rt_clo_crc32_ieee_u8_vec"]
    elif al_equal(name, "crc32-ieee-str"):
        return [4, "rt_b_crc32_ieee_str", "rt_clo_crc32_ieee_str"]
    else:
        return xa_word_builtin_info(name)

# Builtin table partition (`e*`): equality, element access, and error mapped to runtime labels.
def xa_builtin_info_e(name):
    if al_equal(name, "eq"):
        return [2, "rt_b_eq", "rt_clo_eq"]
    elif al_equal(name, "equal"):
        return [2, "rt_b_equal", "rt_clo_equal"]
    elif al_equal(name, "elt"):
        return [2, "rt_b_elt", "rt_clo_elt"]
    elif al_equal(name, "error"):
        return [-1, "rt_b_error", "rt_clo_error"]
    elif al_equal(name, "ext-bytes-p"):
        return [1, "rt_ext_bytes_p", "rt_clo_ext_bytes_p"]
    elif al_equal(name, "ext-bytes-from-str"):
        return [1, "rt_ext_bytes_from_str", "rt_clo_ext_bytes_from_str"]
    elif al_equal(name, "ext-bytes-len"):
        return [1, "rt_ext_bytes_len", "rt_clo_ext_bytes_len"]
    elif al_equal(name, "ext-bytes-u8-at"):
        return [2, "rt_ext_bytes_u8_at", "rt_clo_ext_bytes_u8_at"]
    elif al_equal(name, "ext-bytes-u16-at"):
        return [2, "rt_ext_bytes_u16_at", "rt_clo_ext_bytes_u16_at"]
    elif al_equal(name, "ext-bytes-u32-at"):
        return [2, "rt_ext_bytes_u32_at", "rt_clo_ext_bytes_u32_at"]
    elif al_equal(name, "ext-bytes-i64-at"):
        return [2, "rt_ext_bytes_i64_at", "rt_clo_ext_bytes_i64_at"]
    elif al_equal(name, "ext-bytes-u64-at"):
        return [2, "rt_ext_bytes_u64_at", "rt_clo_ext_bytes_u64_at"]
    elif al_equal(name, "ext-bytes-slice"):
        return [3, "rt_ext_bytes_slice", "rt_clo_ext_bytes_slice"]
    elif al_equal(name, "ext-bytes-to-str"):
        return [3, "rt_ext_bytes_to_str", "rt_clo_ext_bytes_to_str"]
    elif al_equal(name, "ext-bytes-crc32c"):
        return [4, "rt_ext_bytes_crc32c", "rt_clo_ext_bytes_crc32c"]
    elif al_equal(name, "ext-bytes-eq"):
        return [2, "rt_ext_bytes_eq", "rt_clo_ext_bytes_eq"]
    elif al_equal(name, "ext-bytes-eq-str-at"):
        return [3, "rt_ext_bytes_eq_str_at", "rt_clo_ext_bytes_eq_str_at"]
    elif al_equal(name, "ext-bytes-cmp-str-range"):
        return [4, "rt_ext_bytes_cmp_str_range", "rt_clo_ext_bytes_cmp_str_range"]
    elif al_equal(name, "ext-bytes-f32-dot-at"):
        return [4, "rt_ext_bytes_f32_dot_at", "rt_clo_ext_bytes_f32_dot_at"]
    elif al_equal(name, "ext-bytes-f32-l2-at"):
        return [4, "rt_ext_bytes_f32_l2_at", "rt_clo_ext_bytes_f32_l2_at"]
    elif al_equal(name, "ext-bytes-f32-dot-batch"):
        return [9, "rt_b_ext_bytes_f32_dot_batch", "rt_clo_ext_bytes_f32_dot_batch"]
    elif al_equal(name, "ext-bytes-f32-certify-slab"):
        return [5, "rt_b_ext_bytes_f32_certify_slab", "rt_clo_ext_bytes_f32_certify_slab"]
    elif al_equal(name, "ext-bytes-f32-beam-search"):
        return [4, "rt_b_ext_bytes_f32_beam_search", "rt_clo_ext_bytes_f32_beam_search"]
    else:
        return None

# Builtin table partition (`fx*`): tagged fixnum arithmetic, comparisons, and bitwise ops.
def xa_builtin_info_fx(name):
    if al_equal(name, "fx+"):
        return [2, "rt_b_fx_add", "rt_clo_fx_add"]
    elif al_equal(name, "fx-"):
        return [-1, "rt_b_fx_sub_v", "rt_clo_fx_sub"]
    elif al_equal(name, "fx*"):
        return [2, "rt_b_fx_mul", "rt_clo_fx_mul"]
    elif al_equal(name, "fx/"):
        return [2, "rt_b_fx_div", "rt_clo_fx_div"]
    elif al_equal(name, "fxmod"):
        return [2, "rt_b_fx_mod", "rt_clo_fx_mod"]
    elif al_equal(name, "fx<"):
        return [2, "rt_b_fx_lt", "rt_clo_fx_lt"]
    elif al_equal(name, "fx>"):
        return [2, "rt_b_fx_gt", "rt_clo_fx_gt"]
    elif al_equal(name, "fx<="):
        return [2, "rt_b_fx_le", "rt_clo_fx_le"]
    elif al_equal(name, "fx>="):
        return [2, "rt_b_fx_ge", "rt_clo_fx_ge"]
    elif al_equal(name, "fx="):
        return [2, "rt_b_fx_eq", "rt_clo_fx_eq"]
    elif al_equal(name, "fxand"):
        return [2, "rt_b_fxand", "rt_clo_fxand"]
    elif al_equal(name, "fxor"):
        return [2, "rt_b_fxor", "rt_clo_fxor"]
    elif al_equal(name, "fxxor"):
        return [2, "rt_b_fxxor", "rt_clo_fxxor"]
    elif al_equal(name, "fxshl"):
        return [2, "rt_b_fxshl", "rt_clo_fxshl"]
    elif al_equal(name, "fxshr"):
        return [2, "rt_b_fxshr", "rt_clo_fxshr"]
    else:
        return xa_word_builtin_info(name)

# Builtin table partition (`f64*`): scalar f64 math and unboxed f64-vec SIMD/vector ops.
def xa_builtin_info_f64(name):
    if al_equal(name, "f64-vec-from-list"):
        return [1, "rt_b_f64_vec_from_list", "rt_clo_f64_vec_from_list"]
    elif al_equal(name, "f64-vec-len"):
        return [1, "rt_b_f64_vec_len", "rt_clo_f64_vec_len"]
    elif al_equal(name, "f64-vec-ref"):
        return [2, "rt_b_f64_vec_ref", "rt_clo_f64_vec_ref"]
    elif al_equal(name, "f64-vec-dot"):
        return [2, "rt_b_f64_vec_dot", "rt_clo_f64_vec_dot"]
    elif al_equal(name, "f64-vec-add"):
        return [2, "rt_b_f64_vec_add", "rt_clo_f64_vec_add"]
    elif al_equal(name, "f64-vec-mul"):
        return [2, "rt_b_f64_vec_mul", "rt_clo_f64_vec_mul"]
    elif al_equal(name, "f64-vec-scale"):
        return [2, "rt_b_f64_vec_scale", "rt_clo_f64_vec_scale"]
    elif al_equal(name, "f64-vec-sum"):
        return [1, "rt_b_f64_vec_sum", "rt_clo_f64_vec_sum"]
    elif al_equal(name, "f64"):
        return [1, "rt_b_f64", "rt_clo_f64"]
    elif al_equal(name, "f64->int"):
        return [1, "rt_b_f64_to_int", "rt_clo_f64_to_int"]
    elif al_equal(name, "f64->str"):
        return [1, "rt_b_f64_to_str", "rt_clo_f64_to_str"]
    elif al_equal(name, "f64p"):
        return [1, "rt_b_f64p", "rt_clo_f64p"]
    elif al_equal(name, "f64+"):
        return [2, "rt_b_f64_add", "rt_clo_f64_add"]
    elif al_equal(name, "f64-"):
        return [2, "rt_b_f64_sub", "rt_clo_f64_sub"]
    elif al_equal(name, "f64*"):
        return [2, "rt_b_f64_mul", "rt_clo_f64_mul"]
    elif al_equal(name, "f64/"):
        return [2, "rt_b_f64_div", "rt_clo_f64_div"]
    elif al_equal(name, "f64sqrt"):
        return [1, "rt_b_f64_sqrt", "rt_clo_f64_sqrt"]
    elif al_equal(name, "f64-floor"):
        return [1, "rt_b_f64_floor", "rt_clo_f64_floor"]
    elif al_equal(name, "f64-ceil"):
        return [1, "rt_b_f64_ceil", "rt_clo_f64_ceil"]
    elif al_equal(name, "f64-trunc"):
        return [1, "rt_b_f64_trunc", "rt_clo_f64_trunc"]
    elif al_equal(name, "f64-fma"):
        return [3, "rt_b_f64_fma", "rt_clo_f64_fma"]
    elif al_equal(name, "f64<"):
        return [2, "rt_b_f64_lt", "rt_clo_f64_lt"]
    elif al_equal(name, "f64>"):
        return [2, "rt_b_f64_gt", "rt_clo_f64_gt"]
    elif al_equal(name, "f64="):
        return [2, "rt_b_f64_eq", "rt_clo_f64_eq"]
    elif al_equal(name, "f64-vec-axpy"):
        return [3, "rt_b_f64_vec_axpy", "rt_clo_f64_vec_axpy"]
    elif al_equal(name, "f64-vec-set"):
        return [3, "rt_b_f64_vec_set", "rt_clo_f64_vec_set"]
    elif al_equal(name, "f64-vecp"):
        return [1, "rt_b_f64_vecp", "rt_clo_f64_vecp"]
    elif al_equal(name, "f64-vec-filter-sel"):
        return [5, "rt_b_f64_vec_filter_sel", "rt_clo_f64_vec_filter_sel"]
    elif al_equal(name, "f64-vec-scatter-add"):
        return [5, "rt_b_f64_vec_scatter_add", "rt_clo_f64_vec_scatter_add"]
    elif al_equal(name, "f64-vec-mul-add1"):
        return [3, "rt_b_f64_vec_mul_add1", "rt_clo_f64_vec_mul_add1"]
    elif al_equal(name, "f64-vec-scatter-add2"):
        return [6, "rt_b_f64_vec_scatter_add2", "rt_clo_f64_vec_scatter_add2"]
    elif al_equal(name, "f64-vec-dot-sel"):
        return [3, "rt_b_f64_vec_dot_sel", "rt_clo_f64_vec_dot_sel"]
    elif al_equal(name, "f64-vec-mask-filter"):
        return [6, "rt_b_f64_vec_mask_filter", "rt_clo_f64_vec_mask_filter"]
    elif al_equal(name, "f64-vec-mask-dot"):
        return [4, "rt_b_f64_vec_mask_dot", "rt_clo_f64_vec_mask_dot"]
    elif al_equal(name, "f64-beam-reset"):
        return [4, "rt_b_f64_beam_reset", "rt_clo_f64_beam_reset"]
    elif al_equal(name, "f64-beam-merge"):
        return [7, "rt_b_f64_beam_merge", "rt_clo_f64_beam_merge"]
    elif al_equal(name, "f64-beam-pop"):
        return [2, "rt_b_f64_beam_pop", "rt_clo_f64_beam_pop"]
    elif al_equal(name, "f64-beam-sort"):
        return [3, "rt_b_f64_beam_sort", "rt_clo_f64_beam_sort"]
    else:
        return xa_word_builtin_info(name)

# Builtin table partition (`f32*`): binary32 arithmetic and unboxed vector operations.
def xa_builtin_info_f32(name):
    if al_equal(name, "f32-fma"):
        return [3, "rt_b_f32_fma", "rt_clo_f32_fma"]
    elif al_equal(name, "f32-vec-make"):
        return [2, "rt_b_f32_vec_make", "rt_clo_f32_vec_make"]
    elif al_equal(name, "f32-vec-from-list"):
        return [1, "rt_b_f32_vec_from_list", "rt_clo_f32_vec_from_list"]
    elif al_equal(name, "f32-vecp"):
        return [1, "rt_b_f32_vecp", "rt_clo_f32_vecp"]
    elif al_equal(name, "f32-vec-len"):
        return [1, "rt_b_f32_vec_len", "rt_clo_f32_vec_len"]
    elif al_equal(name, "f32-vec-ref"):
        return [2, "rt_b_f32_vec_ref", "rt_clo_f32_vec_ref"]
    elif al_equal(name, "f32-vec-set"):
        return [3, "rt_b_f32_vec_set", "rt_clo_f32_vec_set"]
    elif al_equal(name, "f32-vec-dot"):
        return [2, "rt_b_f32_vec_dot", "rt_clo_f32_vec_dot"]
    elif al_equal(name, "f32-vec-add"):
        return [2, "rt_b_f32_vec_add", "rt_clo_f32_vec_add"]
    elif al_equal(name, "f32-vec-scale"):
        return [2, "rt_b_f32_vec_scale", "rt_clo_f32_vec_scale"]
    elif al_equal(name, "f32-vec-sum"):
        return [1, "rt_b_f32_vec_sum", "rt_clo_f32_vec_sum"]
    elif al_equal(name, "f32-vec-dot-batch"):
        return [8, "rt_b_f32_vec_dot_batch", "rt_clo_f32_vec_dot_batch"]
    elif al_equal(name, "f32-vec-dot-rows"):
        return [7, "rt_b_f32_vec_dot_rows", "rt_clo_f32_vec_dot_rows"]
    elif al_equal(name, "f32-vec-dot-at"):
        return [5, "rt_b_f32_vec_dot_at", "rt_clo_f32_vec_dot_at"]
    elif al_equal(name, "f32-beam-step"):
        return [10, "rt_b_f32_beam_step", "rt_clo_f32_beam_step"]
    elif al_equal(name, "f32-beam-search"):
        return [10, "rt_b_f32_beam_search", "rt_clo_f32_beam_search"]
    elif al_equal(name, "f32-vec-rng-select"):
        return [10, "rt_b_f32_vec_rng_select", "rt_clo_f32_vec_rng_select"]
    else:
        return xa_word_builtin_info(name)

# Builtin table partition (`ffi-*`): foreign memory and null-pointer primitives.
def xa_builtin_info_ffi(name):
    if al_equal(name, "ffi-null-ptr"):
        return [0, "rt_ffi_null_ptr", "rt_clo_ffi_null_ptr"]
    elif al_equal(name, "ffi-ptr-null?"):
        return [1, "rt_ffi_ptr_null_p", "rt_clo_ffi_ptr_null_p"]
    elif al_equal(name, "ffi-ptr-add"):
        return [2, "rt_ffi_ptr_add", "rt_clo_ffi_ptr_add"]
    elif al_equal(name, "ffi-read-bytes"):
        return [2, "rt_ffi_read_bytes", "rt_clo_ffi_read_bytes"]
    elif al_equal(name, "ffi-write-bytes"):
        return [3, "rt_ffi_write_bytes", "rt_clo_ffi_write_bytes"]
    elif al_equal(name, "ffi-read-str"):
        return [2, "rt_ffi_read_str", "rt_clo_ffi_read_str"]
    elif al_equal(name, "ffi-read-cstr"):
        return [2, "rt_ffi_read_cstr", "rt_clo_ffi_read_cstr"]
    elif al_equal(name, "ffi-read-i64"):
        return [2, "rt_ffi_read_i64", "rt_clo_ffi_read_i64"]
    elif al_equal(name, "ffi-read-i64-fx"):
        return [2, "rt_ffi_read_i64_fx", "rt_clo_ffi_read_i64_fx"]
    elif al_equal(name, "ffi-write-i64"):
        return [3, "rt_ffi_write_i64", "rt_clo_ffi_write_i64"]
    elif al_equal(name, "ffi-read-i32"):
        return [2, "rt_ffi_read_i32", "rt_clo_ffi_read_i32"]
    elif al_equal(name, "ffi-read-u32"):
        return [2, "rt_ffi_read_u32", "rt_clo_ffi_read_u32"]
    elif al_equal(name, "ffi-write-i32"):
        return [3, "rt_ffi_write_i32", "rt_clo_ffi_write_i32"]
    elif al_equal(name, "ffi-read-f64"):
        return [2, "rt_ffi_read_f64", "rt_clo_ffi_read_f64"]
    elif al_equal(name, "ffi-write-f64"):
        return [3, "rt_ffi_write_f64", "rt_clo_ffi_write_f64"]
    elif al_equal(name, "ffi-read-f32"):
        return [2, "rt_ffi_read_f32", "rt_clo_ffi_read_f32"]
    elif al_equal(name, "ffi-write-f32"):
        return [3, "rt_ffi_write_f32", "rt_clo_ffi_write_f32"]
    elif al_equal(name, "ffi-read-u32-be"):
        return [2, "rt_ffi_read_u32_be", "rt_clo_ffi_read_u32_be"]
    elif al_equal(name, "ffi-write-u32-be"):
        return [3, "rt_ffi_write_u32_be", "rt_clo_ffi_write_u32_be"]
    elif al_equal(name, "ffi-read-u64-be"):
        return [2, "rt_ffi_read_u64_be", "rt_clo_ffi_read_u64_be"]
    elif al_equal(name, "ffi-write-u64-be"):
        return [3, "rt_ffi_write_u64_be", "rt_clo_ffi_write_u64_be"]
    elif al_equal(name, "ffi-alloc-buf"):
        return [1, "rt_ffi_alloc_buf", "rt_clo_ffi_alloc_buf"]
    elif al_equal(name, "ffi-free-buf"):
        return [2, "rt_ffi_free_buf", "rt_clo_ffi_free_buf"]
    elif al_equal(name, "ffi-state-get"):
        return [0, "rt_ffi_state_get", "rt_clo_ffi_state_get"]
    elif al_equal(name, "ffi-state-set"):
        return [1, "rt_ffi_state_set", "rt_clo_ffi_state_set"]
    elif al_equal(name, "ffi-handle-new"):
        return [1, "rt_ffi_handle_new", "rt_clo_ffi_handle_new"]
    elif al_equal(name, "ffi-handle-get"):
        return [1, "rt_ffi_handle_get", "rt_clo_ffi_handle_get"]
    elif al_equal(name, "ffi-handle-set"):
        return [2, "rt_ffi_handle_set", "rt_clo_ffi_handle_set"]
    elif al_equal(name, "ffi-handle-take"):
        return [1, "rt_ffi_handle_take", "rt_clo_ffi_handle_take"]
    elif al_equal(name, "ffi-handle-put"):
        return [2, "rt_ffi_handle_put", "rt_clo_ffi_handle_put"]
    elif al_equal(name, "ffi-handle-poison"):
        return [1, "rt_ffi_handle_poison", "rt_clo_ffi_handle_poison"]
    elif al_equal(name, "ffi-handle-free"):
        return [1, "rt_ffi_handle_free", "rt_clo_ffi_handle_free"]
    elif al_equal(name, "ffi-handle-valid-p"):
        return [1, "rt_ffi_handle_valid_p", "rt_clo_ffi_handle_valid_p"]
    elif al_equal(name, "ffi-ext-bytes-wrap"):
        return [1, "rt_ffi_ext_bytes_wrap", "rt_clo_ffi_ext_bytes_wrap"]
    elif al_equal(name, "ffi-secret-alloc"):
        return [1, "rt_ffi_secret_alloc", "rt_clo_ffi_secret_alloc"]
    elif al_equal(name, "ffi-zeroize!"):
        return [2, "rt_ffi_zeroize", "rt_clo_ffi_zeroize"]
    elif al_equal(name, "ffi-read-u8"):
        return [2, "rt_ffi_read_u8", "rt_clo_ffi_read_u8"]
    elif al_equal(name, "ffi-write-u8"):
        return [3, "rt_ffi_write_u8", "rt_clo_ffi_write_u8"]
    elif al_equal(name, "ffi-memcpy"):
        return [3, "rt_ffi_memcpy", "rt_clo_ffi_memcpy"]
    elif al_equal(name, "ffi-find-json-special"):
        return [3, "rt_ffi_find_json_special", "rt_clo_ffi_find_json_special"]
    elif al_equal(name, "ffi-skip-json-ws"):
        return [3, "rt_ffi_skip_json_ws", "rt_clo_ffi_skip_json_ws"]
    elif al_equal(name, "ffi-memset"):
        return [3, "rt_ffi_memset", "rt_clo_ffi_memset"]
    elif al_equal(name, "ffi-span-eq"):
        return [3, "rt_ffi_span_eq", "rt_clo_ffi_span_eq"]
    elif al_equal(name, "ffi-copy-at"):
        return [5, "rt_ffi_copy_at", "rt_clo_ffi_copy_at"]
    elif al_equal(name, "ffi-scan-copy-json-str"):
        return [6, "rt_ffi_scan_copy_json_str", "rt_clo_ffi_scan_copy_json_str"]
    elif al_equal(name, "ffi-parse-i64-to"):
        return [5, "rt_ffi_parse_i64_to", "rt_clo_ffi_parse_i64_to"]
    elif al_equal(name, "ffi-parse-f64-to"):
        return [5, "rt_ffi_parse_f64_to", "rt_clo_ffi_parse_f64_to"]
    elif al_equal(name, "ffi-memeq"):
        return [5, "rt_ffi_memeq", "rt_clo_ffi_memeq"]
    elif al_equal(name, "ffi-read-leb128-to"):
        return [5, "rt_ffi_read_leb128_to", "rt_clo_ffi_read_leb128_to"]
    elif al_equal(name, "ffi-read-zigzag-to"):
        return [5, "rt_ffi_read_zigzag_to", "rt_clo_ffi_read_zigzag_to"]
    elif al_equal(name, "ffi-read-zigzag-array"):
        return [5, "rt_ffi_read_zigzag_array", "rt_clo_ffi_read_zigzag_array"]
    elif al_equal(name, "ffi-write-leb128"):
        return [4, "rt_ffi_write_leb128", "rt_clo_ffi_write_leb128"]
    elif al_equal(name, "ffi-write-zigzag"):
        return [4, "rt_ffi_write_zigzag", "rt_clo_ffi_write_zigzag"]
    elif al_equal(name, "ffi-write-i64-dec"):
        return [4, "rt_ffi_write_i64_dec", "rt_clo_ffi_write_i64_dec"]
    elif al_equal(name, "ffi-write-zigzag-from"):
        return [5, "rt_ffi_write_zigzag_from", "rt_clo_ffi_write_zigzag_from"]
    elif al_equal(name, "ffi-write-zigzag-array"):
        return [5, "rt_ffi_write_zigzag_array", "rt_clo_ffi_write_zigzag_array"]
    elif al_equal(name, "ffi-read-f64-vec"):
        return [2, "rt_ffi_read_f64_vec", "rt_clo_ffi_read_f64_vec"]
    elif al_equal(name, "ffi-read-f64-vec-into!"):
        return [3, "rt_ffi_read_f64_vec_into", "rt_clo_ffi_read_f64_vec_into"]
    elif al_equal(name, "ffi-write-f64-vec"):
        return [3, "rt_ffi_write_f64_vec", "rt_clo_ffi_write_f64_vec"]
    elif al_equal(name, "ffi-read-i64-vec"):
        return [2, "rt_ffi_read_i64_vec", "rt_clo_ffi_read_i64_vec"]
    elif al_equal(name, "ffi-write-i64-vec"):
        return [3, "rt_ffi_write_i64_vec", "rt_clo_ffi_write_i64_vec"]
    elif al_equal(name, "ffi-f64-dot-ptr"):
        return [3, "rt_ffi_f64_dot_ptr", "rt_clo_ffi_f64_dot_ptr"]
    elif al_equal(name, "ffi-f64-dot-norm-ptr"):
        return [3, "rt_ffi_f64_dot_norm_ptr", "rt_clo_ffi_f64_dot_norm_ptr"]
    else:
        return None

# Second-char dispatcher for `f*` builtins (`fx*`, `f64*`, `f32*`, `ffi-*`, function/future/format/force).
def xa_builtin_info_f(name):
    if (al_len(name) < 2):
        return None
    else:
        __xar_case_k = al_at(name, 1)
        if al_equal(__xar_case_k, 102):
            return xa_builtin_info_ffi(name)
        elif al_equal(__xar_case_k, 120):
            return xa_builtin_info_fx(name)
        elif al_equal(__xar_case_k, 54):
            return xa_builtin_info_f64(name)
        elif al_equal(__xar_case_k, 51):
            return xa_builtin_info_f32(name)
        elif al_equal(__xar_case_k, 49):
            return xa_word_builtin_info(name)
        elif al_equal(__xar_case_k, 117):
            if al_equal(name, "functionp"):
                return [1, "rt_b_functionp", "rt_clo_functionp"]
            elif al_equal(name, "funcall"):
                return [-1, "rt_b_funcall", "rt_clo_funcall"]
            elif al_equal(name, "futurep"):
                return [1, "rt_b_futurep", "rt_clo_futurep"]
            else:
                return None
        elif al_equal(__xar_case_k, 100):
            return xa_builtin_info_fd(name)
        elif al_equal(__xar_case_k, 105):
            if al_equal(name, "fixnump"):
                return [1, "rt_b_fixnump", "rt_clo_fixnump"]
            else:
                return None
        elif al_equal(__xar_case_k, 111):
            if al_equal(name, "format-sexp"):
                return [1, "rt_b_format_sexp", "rt_clo_format_sexp"]
            elif al_equal(name, "format-program"):
                return [1, "rt_b_format_program", "rt_clo_format_program"]
            elif al_equal(name, "force"):
                return [1, "rt_b_force", "rt_clo_force"]
            else:
                return None
        else:
            return None

# Builtin table partition for `fd-*` file descriptor I/O builtins.
def xa_builtin_info_fd(name):
    if al_equal(name, "fd-open"):
        return [3, "rt_b_fd_open", "rt_clo_fd_open"]
    elif al_equal(name, "fd-close"):
        return [1, "rt_b_fd_close", "rt_clo_fd_close"]
    elif al_equal(name, "fd-size"):
        return [1, "rt_b_fd_size", "rt_clo_fd_size"]
    elif al_equal(name, "fd-pread"):
        return [3, "rt_b_fd_pread", "rt_clo_fd_pread"]
    elif al_equal(name, "fd-pwrite"):
        return [3, "rt_b_fd_pwrite", "rt_clo_fd_pwrite"]
    elif al_equal(name, "fd-write-append"):
        return [2, "rt_b_fd_write_append", "rt_clo_fd_write_append"]
    elif al_equal(name, "fd-pread-u8"):
        return [3, "rt_b_fd_pread_u8", "rt_clo_fd_pread_u8"]
    elif al_equal(name, "fd-pwrite-u8"):
        return [5, "rt_b_fd_pwrite_u8", "rt_clo_fd_pwrite_u8"]
    elif al_equal(name, "fd-pwrite-u8-slice"):
        return [5, "rt_b_fd_pwrite_u8", "rt_clo_fd_pwrite_u8_slice"]
    elif al_equal(name, "fd-fdatasync"):
        return [1, "rt_b_fd_fdatasync", "rt_clo_fd_fdatasync"]
    elif al_equal(name, "fd-ftruncate"):
        return [2, "rt_b_fd_ftruncate", "rt_clo_fd_ftruncate"]
    elif al_equal(name, "fd-fallocate"):
        return [3, "rt_b_fd_fallocate", "rt_clo_fd_fallocate"]
    elif al_equal(name, "fd-fallocate-keep-size"):
        return [3, "rt_b_fd_fallocate_keep_size", "rt_clo_fd_fallocate_keep_size"]
    elif al_equal(name, "fd-fsync-dir"):
        return [1, "rt_b_fd_fsync_dir", "rt_clo_fd_fsync_dir"]
    elif al_equal(name, "fd-flock"):
        return [2, "rt_b_fd_flock", "rt_clo_fd_flock"]
    elif al_equal(name, "fd-mmap-ro"):
        return [3, "rt_b_fd_mmap_ro", "rt_clo_fd_mmap_ro"]
    elif al_equal(name, "fd-munmap"):
        return [1, "rt_b_fd_munmap", "rt_clo_fd_munmap"]
    elif al_equal(name, "fd-mmap-len"):
        return [1, "rt_b_fd_mmap_len", "rt_clo_fd_mmap_len"]
    elif al_equal(name, "fd-mmap-read-u8"):
        return [3, "rt_b_fd_mmap_read_u8", "rt_clo_fd_mmap_read_u8"]
    elif al_equal(name, "fd-mmap-read-i64"):
        return [2, "rt_b_fd_mmap_read_i64", "rt_clo_fd_mmap_read_i64"]
    elif al_equal(name, "fd-mmap-read-i64-vec"):
        return [3, "rt_b_fd_mmap_read_i64_vec", "rt_clo_fd_mmap_read_i64_vec"]
    elif al_equal(name, "fd-mmap-read-f64-vec"):
        return [3, "rt_b_fd_mmap_read_f64_vec", "rt_clo_fd_mmap_read_f64_vec"]
    elif al_equal(name, "fd-mmap-read-i32-vec"):
        return [3, "rt_b_fd_mmap_read_i32_vec", "rt_clo_fd_mmap_read_i32_vec"]
    elif al_equal(name, "fd-mmap-read-f32-vec"):
        return [3, "rt_b_fd_mmap_read_f32_vec", "rt_clo_fd_mmap_read_f32_vec"]
    else:
        return None

# Builtin table partition (`m*`): HAMT map, actor monitor, mmap, and list member ops.
def xa_builtin_info_m(name):
    if al_equal(name, "mod"):
        return [2, "rt_mod2", "rt_clo_mod"]
    elif al_equal(name, "member"):
        return [2, "rt_b_member", "rt_clo_member"]
    elif al_equal(name, "make-map"):
        return [0, "rt_b_make_map", "rt_clo_make_map"]
    elif al_equal(name, "map"):
        return [-1, "rt_b_map_new", "rt_clo_map"]
    elif al_equal(name, "make-pid"):
        return [2, "rt_b_make_pid", "rt_clo_make_pid"]
    elif al_equal(name, "map-get"):
        return [2, "rt_b_map_get", "rt_clo_map_get"]
    elif al_equal(name, "map-put"):
        return [3, "rt_b_map_put", "rt_clo_map_put"]
    elif al_equal(name, "map-has"):
        return [2, "rt_b_map_has", "rt_clo_map_has"]
    elif al_equal(name, "map-del"):
        return [2, "rt_b_map_del", "rt_clo_map_del"]
    elif al_equal(name, "map-len"):
        return [1, "rt_b_map_len", "rt_clo_map_len"]
    elif al_equal(name, "mut-bytes-p"):
        return [1, "rt_mut_bytes_p", "rt_clo_mut_bytes_p"]
    elif al_equal(name, "mut-bytes-len"):
        return [1, "rt_mut_bytes_len", "rt_clo_mut_bytes_len"]
    elif al_equal(name, "mut-bytes-u8-at"):
        return [2, "rt_mut_bytes_u8_at", "rt_clo_mut_bytes_u8_at"]
    elif al_equal(name, "mut-bytes-u16-at"):
        return [2, "rt_mut_bytes_u16_at", "rt_clo_mut_bytes_u16_at"]
    elif al_equal(name, "mut-bytes-u32-at"):
        return [2, "rt_mut_bytes_u32_at", "rt_clo_mut_bytes_u32_at"]
    elif al_equal(name, "mut-bytes-i64-at"):
        return [2, "rt_mut_bytes_i64_at", "rt_clo_mut_bytes_i64_at"]
    elif al_equal(name, "mut-bytes-set-u8!"):
        return [3, "rt_mut_bytes_set_u8", "rt_clo_mut_bytes_set_u8"]
    elif al_equal(name, "mut-bytes-set-u16!"):
        return [3, "rt_mut_bytes_set_u16", "rt_clo_mut_bytes_set_u16"]
    elif al_equal(name, "mut-bytes-set-u32!"):
        return [3, "rt_mut_bytes_set_u32", "rt_clo_mut_bytes_set_u32"]
    elif al_equal(name, "mut-bytes-set-i64!"):
        return [3, "rt_mut_bytes_set_i64", "rt_clo_mut_bytes_set_i64"]
    elif al_equal(name, "mut-bytes-fill!"):
        return [4, "rt_mut_bytes_fill", "rt_clo_mut_bytes_fill"]
    elif al_equal(name, "mut-bytes-copy-from!"):
        return [5, "rt_mut_bytes_copy_from", "rt_clo_mut_bytes_copy_from"]
    elif al_equal(name, "mut-bytes-swizzle4!"):
        return [6, "rt_mut_bytes_swizzle4", "rt_clo_mut_bytes_swizzle4"]
    elif al_equal(name, "mut-bytes-color-conv!"):
        return [9, "rt_mut_bytes_color_conv", "rt_clo_mut_bytes_color_conv"]
    elif al_equal(name, "mut-bytes-png-unfilter-row!"):
        return [9, "rt_mut_bytes_png_unfilter", "rt_clo_mut_bytes_png_unfilter"]
    elif al_equal(name, "mut-bytes-yuv420-to-rgba!"):
        return [9, "rt_mut_bytes_yuv420_to_rgba", "rt_clo_mut_bytes_yuv420_to_rgba"]
    elif al_equal(name, "map-keys"):
        return [1, "rt_b_map_keys", "rt_clo_map_keys"]
    elif al_equal(name, "mapp"):
        return [1, "rt_b_mapp", "rt_clo_mapp"]
    elif al_equal(name, "map-from-pairs"):
        return [1, "rt_b_map_from_pairs", "rt_clo_map_from_pairs"]
    elif al_equal(name, "map-merge"):
        return [2, "rt_b_map_merge", "rt_clo_map_merge"]
    elif al_equal(name, "map-fold"):
        return [3, "rt_b_map_fold", "rt_clo_map_fold"]
    elif al_equal(name, "monitor"):
        return [1, "rt_b_monitor", "rt_clo_monitor"]
    elif al_equal(name, "mmap-file"):
        return [1, "rt_b_mmap_file", "rt_clo_mmap_file"]
    else:
        return None

# Builtin table partition (`n*`): null/not/number predicates, nth, and distributed node ops.
def xa_builtin_info_n(name):
    if al_equal(name, "null"):
        return [1, "rt_b_null", "rt_clo_null"]
    elif al_equal(name, "not"):
        return [1, "rt_b_not", "rt_clo_not"]
    elif al_equal(name, "numberp"):
        return [1, "rt_b_numberp", "rt_clo_numberp"]
    elif al_equal(name, "nth"):
        return [2, "rt_b_nth", "rt_clo_nth"]
    elif al_equal(name, "number-to-string"):
        return [1, "rt_b_number_to_string", "rt_clo_number_to_string"]
    elif al_equal(name, "node-listen"):
        return [2, "rt_b_node_listen", "rt_clo_node_listen"]
    elif al_equal(name, "node-connect"):
        return [3, "rt_b_node_connect", "rt_clo_node_connect"]
    else:
        return None

# Builtin table partition (`p*`): pair/pid predicates, I/O print, parallel map/fold, and Lisp parser.
def xa_builtin_info_p(name):
    if al_equal(name, "put"):
        return [3, "rt_b_put", "rt_clo_put"]
    elif al_equal(name, "pairp"):
        return [1, "rt_b_pairp", "rt_clo_pairp"]
    elif al_equal(name, "print"):
        return [-1, "rt_b_print", "rt_clo_print"]
    elif al_equal(name, "print-err"):
        return [-1, "rt_b_print_err", "rt_clo_print_err"]
    elif al_equal(name, "pidp"):
        return [1, "rt_b_pidp", "rt_clo_pidp"]
    elif al_equal(name, "pmap"):
        return [2, "rt_b_pmap", "rt_clo_pmap"]
    elif al_equal(name, "pmap-vec"):
        return [2, "rt_b_pmap_vec", "rt_clo_pmap_vec"]
    elif al_equal(name, "pfold"):
        return [4, "rt_b_pfold", "rt_clo_pfold"]
    elif al_equal(name, "parse-lisp"):
        return [1, "rt_b_parse_lisp", "rt_clo_parse_lisp"]
    elif al_equal(name, "proc-spawn"):
        return [1, "rt_b_proc_spawn", "rt_clo_proc_spawn"]
    elif al_equal(name, "proc-write"):
        return [2, "rt_b_proc_write", "rt_clo_proc_write"]
    elif al_equal(name, "proc-read-line"):
        return [1, "rt_b_proc_read_line", "rt_clo_proc_read_line"]
    elif al_equal(name, "proc-wait"):
        return [1, "rt_b_proc_wait", "rt_clo_proc_wait"]
    else:
        return None

# Builtin table partition (`r*`): list reverse, file/stdin reads, and actor mailbox recv.
def xa_builtin_info_r(name):
    if al_equal(name, "reverse"):
        return [1, "rt_b_reverse", "rt_clo_reverse"]
    elif al_equal(name, "read-file"):
        return [1, "rt_b_read_file", "rt_clo_read_file"]
    elif al_equal(name, "read-line"):
        return [0, "rt_b_read_line", "rt_clo_read_line"]
    elif al_equal(name, "recv"):
        return [0, "rt_b_recv", "rt_clo_recv"]
    elif al_equal(name, "recv-timeout"):
        return [1, "rt_b_recv_timeout", "rt_clo_recv_timeout"]
    else:
        return None

# Builtin table partition (`st*`): string inspection, search, join, and conversion primitives.
def xa_builtin_info_st(name):
    if al_equal(name, "strbuf-new"):
        return [1, "rt_b_strbuf_new", "rt_clo_strbuf_new"]
    elif al_equal(name, "strbufp"):
        return [1, "rt_b_strbufp", "rt_clo_strbufp"]
    elif al_equal(name, "strbuf-len"):
        return [1, "rt_b_strbuf_len", "rt_clo_strbuf_len"]
    elif al_equal(name, "strbuf-push-byte!"):
        return [2, "rt_b_strbuf_push_byte", "rt_clo_strbuf_push_byte"]
    elif al_equal(name, "strbuf-push-str!"):
        return [2, "rt_b_strbuf_push_str", "rt_clo_strbuf_push_str"]
    elif al_equal(name, "strbuf-push-slice!"):
        return [4, "rt_b_strbuf_push_slice", "rt_clo_strbuf_push_slice"]
    elif al_equal(name, "strbuf-push-backref!"):
        return [3, "rt_b_strbuf_push_backref", "rt_clo_strbuf_push_backref"]
    elif al_equal(name, "strbuf-push-i64!"):
        return [2, "rt_b_strbuf_push_i64", "rt_clo_strbuf_push_i64"]
    elif al_equal(name, "strbuf-to-str"):
        return [1, "rt_b_strbuf_to_str", "rt_clo_strbuf_to_str"]
    elif al_equal(name, "strbuf-clear!"):
        return [1, "rt_b_strbuf_clear", "rt_clo_strbuf_clear"]
    elif al_equal(name, "str"):
        return [1, "rt_b_str", "rt_clo_str"]
    elif al_equal(name, "stringp"):
        return [1, "rt_b_stringp", "rt_clo_stringp"]
    elif al_equal(name, "string-length"):
        return [1, "rt_b_string_length", "rt_clo_string_length"]
    elif al_equal(name, "string-ref"):
        return [2, "rt_b_string_ref", "rt_clo_string_ref"]
    elif al_equal(name, "string-append"):
        return [-1, "rt_b_string_append", "rt_clo_string_append"]
    elif al_equal(name, "string-downcase"):
        return [1, "rt_b_string_downcase", "rt_clo_string_downcase"]
    elif al_equal(name, "string-to-symbol"):
        return [1, "rt_b_string_to_symbol", "rt_clo_string_to_symbol"]
    elif al_equal(name, "string-to-number"):
        return [1, "rt_b_string_to_number", "rt_clo_string_to_number"]
    elif al_equal(name, "string-eq-at"):
        return [3, "rt_b_string_eq_at", "rt_clo_string_eq_at"]
    elif al_equal(name, "string-find"):
        return [3, "rt_b_string_find", "rt_clo_string_find"]
    elif al_equal(name, "string-join"):
        return [2, "rt_b_string_join", "rt_clo_string_join"]
    else:
        return xa_word_builtin_info(name)

# Builtin table partition (`sy*`): symbol conversions and Linux filesystem/process syscalls.
def xa_builtin_info_sy(name):
    if al_equal(name, "sym"):
        return [1, "rt_b_sym", "rt_clo_sym"]
    elif al_equal(name, "symbolp"):
        return [1, "rt_b_symbolp", "rt_clo_symbolp"]
    elif al_equal(name, "symbol-to-string"):
        return [1, "rt_b_symbol_to_string", "rt_clo_symbol_to_string"]
    elif al_equal(name, "sys-argv"):
        return [0, "rt_b_sys_argv", "rt_clo_sys_argv"]
    elif al_equal(name, "sys-stat"):
        return [1, "rt_b_sys_stat", "rt_clo_sys_stat"]
    elif al_equal(name, "sys-random-bytes"):
        return [1, "rt_b_sys_random_bytes", "rt_clo_sys_random_bytes"]
    elif al_equal(name, "sys-lstat"):
        return [1, "rt_b_sys_lstat", "rt_clo_sys_lstat"]
    elif al_equal(name, "sys-readlink"):
        return [1, "rt_b_sys_readlink", "rt_clo_sys_readlink"]
    elif al_equal(name, "sys-getcwd"):
        return [0, "rt_b_sys_getcwd", "rt_clo_sys_getcwd"]
    elif al_equal(name, "sys-mkdir"):
        return [1, "rt_b_sys_mkdir", "rt_clo_sys_mkdir"]
    elif al_equal(name, "sys-rename"):
        return [2, "rt_b_sys_rename", "rt_clo_sys_rename"]
    elif al_equal(name, "sys-unlink"):
        return [1, "rt_b_sys_unlink", "rt_clo_sys_unlink"]
    elif al_equal(name, "sys-time-ns"):
        return [0, "rt_b_sys_time_ns", "rt_clo_sys_time_ns"]
    elif al_equal(name, "sys-wall-seconds"):
        return [0, "rt_b_sys_wall_seconds", "rt_clo_sys_wall_seconds"]
    elif al_equal(name, "sys-readdir"):
        return [1, "rt_b_sys_readdir", "rt_clo_sys_readdir"]
    elif al_equal(name, "sys-exec"):
        return [2, "rt_b_sys_exec", "rt_clo_sys_exec"]
    elif al_equal(name, "sys-fd-read-ptr"):
        return [3, "rt_b_sys_fd_read_ptr", "rt_clo_sys_fd_read_ptr"]
    elif al_equal(name, "sys-fd-read-exact-ptr"):
        return [3, "rt_b_sys_fd_read_exact_ptr", "rt_clo_sys_fd_read_exact_ptr"]
    elif al_equal(name, "sys-fd-write-ptr"):
        return [3, "rt_b_sys_fd_write_ptr", "rt_clo_sys_fd_write_ptr"]
    elif al_equal(name, "sys-fd-read-bytes"):
        return [2, "rt_b_sys_fd_read_bytes", "rt_clo_sys_fd_read_bytes"]
    elif al_equal(name, "sys-fd-write-bytes"):
        return [4, "rt_b_sys_fd_write_bytes", "rt_clo_sys_fd_write_bytes"]
    else:
        return None

# Builtin table partition (`sl*`): zero-copy string slice primitives.
def xa_builtin_info_sl(name):
    if al_equal(name, "slice"):
        return [3, "rt_b_slice", "rt_clo_slice"]
    elif al_equal(name, "slicep"):
        return [1, "rt_b_slicep", "rt_clo_slicep"]
    elif al_equal(name, "slice-len"):
        return [1, "rt_b_slice_len", "rt_clo_slice_len"]
    elif al_equal(name, "slice-ref"):
        return [2, "rt_b_slice_ref", "rt_clo_slice_ref"]
    elif al_equal(name, "slice-to-string"):
        return [1, "rt_b_slice_to_string", "rt_clo_slice_to_string"]
    elif al_equal(name, "slice-to-symbol"):
        return [1, "rt_b_slice_to_symbol", "rt_clo_slice_to_symbol"]
    elif al_equal(name, "slice-eq"):
        return [2, "rt_b_slice_eq", "rt_clo_slice_eq"]
    else:
        return None

# Second-char dispatcher for `s*` builtins (`st*`, `sy*`, `sl*`, `sha256`, `shm-ring-*`, `sub`, `spawn`, `self`, `send`).
def xa_builtin_info_s(name):
    if (al_len(name) < 2):
        return None
    else:
        __xar_case_k = al_at(name, 1)
        if al_equal(__xar_case_k, 116):
            return xa_builtin_info_st(name)
        elif al_equal(__xar_case_k, 104):
            if al_equal(name, "sha256"):
                return [1, "rt_b_sha256", "rt_clo_sha256"]
            elif al_equal(name, "shm-ring-attach"):
                return [1, "rt_b_shm_ring_attach", "rt_clo_shm_ring_attach"]
            elif al_equal(name, "shm-ring-call"):
                return [3, "rt_b_shm_ring_call", "rt_clo_shm_ring_call"]
            elif al_equal(name, "shm-ring-close"):
                return [1, "rt_b_shm_ring_close", "rt_clo_shm_ring_close"]
            else:
                return None
        elif al_equal(__xar_case_k, 121):
            return xa_builtin_info_sy(name)
        elif al_equal(__xar_case_k, 108):
            return xa_builtin_info_sl(name)
        elif al_equal(__xar_case_k, 117):
            if (al_equal(name, "substring") or al_equal(name, "sub")):
                return [3, "rt_b_substring", "rt_clo_substring"]
            else:
                return None
        elif al_equal(__xar_case_k, 112):
            if al_equal(name, "spawn"):
                return [2, "rt_b_spawn", "rt_clo_spawn"]
            else:
                return None
        elif al_equal(__xar_case_k, 101):
            if al_equal(name, "self"):
                return [0, "rt_b_self", "rt_clo_self"]
            elif al_equal(name, "send"):
                return [2, "rt_b_send", "rt_clo_send"]
            else:
                return xa_word_builtin_info(name)
        else:
            return None

# Builtin table partition (`v*`): boxed polymorphic vector primitives and family-polymorphic vector ops.
def xa_builtin_info_v(name):
    if al_equal(name, "vec"):
        return [-1, "rt_b_vec", "rt_clo_vec"]
    elif al_equal(name, "vec-ref"):
        return [2, "rt_b_vec_ref", "rt_clo_vec_ref"]
    elif al_equal(name, "vec-set"):
        return [3, "rt_b_vec_set", "rt_clo_vec_set"]
    elif al_equal(name, "vec-len"):
        return [1, "rt_b_vec_len", "rt_clo_vec_len"]
    elif al_equal(name, "vecp"):
        return [1, "rt_b_vecp", "rt_clo_vecp"]
    elif al_equal(name, "vec-append"):
        return [2, "rt_b_vecx_append", "rt_clo_vecx_append"]
    elif al_equal(name, "vec-push"):
        return [2, "rt_b_vecx_push", "rt_clo_vecx_push"]
    elif al_equal(name, "vec-sub"):
        return [3, "rt_b_vecx_sub", "rt_clo_vecx_sub"]
    elif al_equal(name, "vec-take"):
        return [2, "rt_b_vecx_take", "rt_clo_vecx_take"]
    elif al_equal(name, "vec-drop"):
        return [2, "rt_b_vecx_drop", "rt_clo_vecx_drop"]
    elif al_equal(name, "vec-tail"):
        return [1, "rt_b_vecx_tail", "rt_clo_vecx_tail"]
    else:
        return xa_word_builtin_info(name)

# Builtin table partition (`i32*`): unboxed i32-vec constructors, element ops, and reductions.
def xa_builtin_info_i32(name):
    if al_equal(name, "i32-vec-make"):
        return [2, "rt_b_i32_vec_make", "rt_clo_i32_vec_make"]
    elif al_equal(name, "i32-vec-from-list"):
        return [1, "rt_b_i32_vec_from_list", "rt_clo_i32_vec_from_list"]
    elif al_equal(name, "i32-vecp"):
        return [1, "rt_b_i32_vecp", "rt_clo_i32_vecp"]
    elif al_equal(name, "i32-vec-len"):
        return [1, "rt_b_i32_vec_len", "rt_clo_i32_vec_len"]
    elif al_equal(name, "i32-vec-ref"):
        return [2, "rt_b_i32_vec_ref", "rt_clo_i32_vec_ref"]
    elif al_equal(name, "i32-vec-set"):
        return [3, "rt_b_i32_vec_set", "rt_clo_i32_vec_set"]
    elif al_equal(name, "i32-vec-add"):
        return [2, "rt_b_i32_vec_add", "rt_clo_i32_vec_add"]
    elif al_equal(name, "i32-vec-dot"):
        return [2, "rt_b_i32_vec_dot", "rt_clo_i32_vec_dot"]
    elif al_equal(name, "i32-vec-sum"):
        return [1, "rt_b_i32_vec_sum", "rt_clo_i32_vec_sum"]
    elif al_equal(name, "i32-vec-filter-range"):
        return [5, "rt_b_i32_vec_filter_range", "rt_clo_i32_vec_filter_range"]
    elif al_equal(name, "i32-vec-hist"):
        return [4, "rt_b_i32_vec_hist", "rt_clo_i32_vec_hist"]
    elif al_equal(name, "i32-vec-pack-cond"):
        return [7, "rt_b_i32_vec_pack_cond", "rt_clo_i32_vec_pack_cond"]
    elif al_equal(name, "i32-vec-filter-sel"):
        return [4, "rt_b_i32_vec_filter_sel", "rt_clo_i32_vec_filter_sel"]
    elif al_equal(name, "i32-vec-mask-range"):
        return [5, "rt_b_i32_vec_mask_range", "rt_clo_i32_vec_mask_range"]
    elif al_equal(name, "i32-vec-argon2-fill-block"):
        return [7, "rt_b_i32_vec_argon2_fill_block", "rt_clo_i32_vec_argon2_fill_block"]
    elif al_equal(name, "i32-vec-vp8l-xform"):
        return [6, "rt_b_i32_vec_vp8l_xform", "rt_clo_i32_vec_vp8l_xform"]
    elif al_equal(name, "i32-vec-jpeg-idct8x8"):
        return [5, "rt_b_i32_vec_jpeg_idct8x8", "rt_clo_i32_vec_jpeg_idct8x8"]
    else:
        return None

# Builtin table partition (`i*`): `int` conversion, the exact-integer predicate, unboxed `i64-vec*`, and fallback to `i32-vec*`.
def xa_builtin_info_i(name):
    if al_equal(name, "int"):
        return [1, "rt_b_int", "rt_clo_int"]
    elif al_equal(name, "integerp"):
        return [1, "rt_b_numberp", "rt_clo_numberp"]
    elif al_equal(name, "i64-vec-make"):
        return [2, "rt_b_i64_vec_make", "rt_clo_i64_vec_make"]
    elif al_equal(name, "i64-vec-from-list"):
        return [1, "rt_b_i64_vec_from_list", "rt_clo_i64_vec_from_list"]
    elif al_equal(name, "i64-vec-len"):
        return [1, "rt_b_i64_vec_len", "rt_clo_i64_vec_len"]
    elif al_equal(name, "i64-vec-ref"):
        return [2, "rt_b_i64_vec_ref", "rt_clo_i64_vec_ref"]
    elif al_equal(name, "i64-vec-set"):
        return [3, "rt_b_i64_vec_set", "rt_clo_i64_vec_set"]
    elif al_equal(name, "i64-vec-sum"):
        return [1, "rt_b_i64_vec_sum", "rt_clo_i64_vec_sum"]
    elif al_equal(name, "i64-vecp"):
        return [1, "rt_b_i64_vecp", "rt_clo_i64_vecp"]
    elif al_equal(name, "i64-vec-radix-part8"):
        return [4, "rt_b_i64_vec_radix_part8", "rt_clo_i64_vec_radix_part8"]
    elif al_equal(name, "i64-vec-count-distinct-sel"):
        return [2, "rt_b_i64_vec_count_distinct_sel", "rt_clo_i64_vec_count_distinct_sel"]
    elif al_equal(name, "i64-vec-hash-sum"):
        return [4, "rt_b_i64_vec_hash_sum", "rt_clo_i64_vec_hash_sum"]
    elif al_equal(name, "i64-vec-ntt"):
        return [4, "rt_b_i64_vec_ntt", "rt_clo_i64_vec_ntt"]
    elif al_equal(name, "i64-vec-pqmul"):
        return [4, "rt_b_i64_vec_pqmul", "rt_clo_i64_vec_pqmul"]
    elif al_equal(name, "i64-vec-ecc"):
        return [4, "rt_b_i64_vec_ecc", "rt_clo_i64_vec_ecc"]
    elif al_equal(name, "i64-vec-jpeg-fdct8x8"):
        return [7, "rt_b_i64_vec_jpeg_fdct8x8", "rt_clo_i64_vec_jpeg_fdct8x8"]
    elif al_equal(name, "i64-popcnt"):
        return [1, "rt_b_i64_popcnt", "rt_clo_i64_popcnt"]
    elif al_equal(name, "i64-ctz"):
        return [1, "rt_b_i64_ctz", "rt_clo_i64_ctz"]
    elif al_equal(name, "i64-clz"):
        return [1, "rt_b_i64_clz", "rt_clo_i64_clz"]
    else:
        return xa_builtin_info_i32(name)

# Builtin table partition (`u8*`): unboxed byte-vector (`u8-vec`) constructors, indexing, byte and 2D rectangle
# copies, find, sum, and the compact-code row scans.
def xa_builtin_info_u8(name):
    if al_equal(name, "u8-vec-make"):
        return [2, "rt_b_u8_vec_make", "rt_clo_u8_vec_make"]
    elif al_equal(name, "u8-vec-from-list"):
        return [1, "rt_b_u8_vec_from_list", "rt_clo_u8_vec_from_list"]
    elif al_equal(name, "u8-vecp"):
        return [1, "rt_b_u8_vecp", "rt_clo_u8_vecp"]
    elif al_equal(name, "u8-vec-len"):
        return [1, "rt_b_u8_vec_len", "rt_clo_u8_vec_len"]
    elif al_equal(name, "u8-vec-ref"):
        return [2, "rt_b_u8_vec_ref", "rt_clo_u8_vec_ref"]
    elif al_equal(name, "u8-vec-set"):
        return [3, "rt_b_u8_vec_set", "rt_clo_u8_vec_set"]
    elif al_equal(name, "u8-vec-copy-str"):
        return [3, "rt_b_u8_vec_copy_str", "rt_clo_u8_vec_copy_str"]
    elif al_equal(name, "u8-vec-copy-str-2d"):
        return [5, "rt_b_u8_vec_copy_str_2d", "rt_clo_u8_vec_copy_str_2d"]
    elif al_equal(name, "u8-vec-blit-2d"):
        return [8, "rt_b_u8_vec_blit_2d", "rt_clo_u8_vec_blit_2d"]
    elif al_equal(name, "u8-vec-u16-at"):
        return [2, "rt_b_u8_vec_u16_at", "rt_clo_u8_vec_u16_at"]
    elif al_equal(name, "u8-vec-u32-at"):
        return [2, "rt_b_u8_vec_u32_at", "rt_clo_u8_vec_u32_at"]
    elif al_equal(name, "u8-vec-u56-at"):
        return [2, "rt_b_u8_vec_u56_at", "rt_clo_u8_vec_u56_at"]
    elif al_equal(name, "u8-vec-set-u16"):
        return [3, "rt_b_u8_vec_set_u16", "rt_clo_u8_vec_set_u16"]
    elif al_equal(name, "u8-vec-set-u32"):
        return [3, "rt_b_u8_vec_set_u32", "rt_clo_u8_vec_set_u32"]
    elif al_equal(name, "u8-vec-set-u56"):
        return [3, "rt_b_u8_vec_set_u56", "rt_clo_u8_vec_set_u56"]
    elif al_equal(name, "u8-vec-copy"):
        return [5, "rt_b_u8_vec_copy", "rt_clo_u8_vec_copy"]
    elif al_equal(name, "u8-vec-fill"):
        return [4, "rt_b_u8_vec_fill", "rt_clo_u8_vec_fill"]
    elif al_equal(name, "u8-vec-eq-range"):
        return [5, "rt_b_u8_vec_eq_range", "rt_clo_u8_vec_eq_range"]
    elif al_equal(name, "u8-vec-byte-op"):
        return [8, "rt_b_u8_vec_byte_op", "rt_clo_u8_vec_byte_op"]
    elif al_equal(name, "u8-vec-lut256"):
        return [6, "rt_b_u8_vec_lut256", "rt_clo_u8_vec_lut256"]
    elif al_equal(name, "u8-vec-swizzle4"):
        return [6, "rt_b_u8_vec_swizzle4", "rt_clo_u8_vec_swizzle4"]
    elif al_equal(name, "u8-vec-deinterleave"):
        return [7, "rt_b_u8_vec_deinterleave", "rt_clo_u8_vec_deinterleave"]
    elif al_equal(name, "u8-vec-interleave"):
        return [7, "rt_b_u8_vec_interleave", "rt_clo_u8_vec_interleave"]
    elif al_equal(name, "u8-vec-macc-u8"):
        return [8, "rt_b_u8_vec_macc_u8", "rt_clo_u8_vec_macc_u8"]
    elif al_equal(name, "u8-vec-resample-h"):
        return [8, "rt_b_u8_vec_resample_h", "rt_clo_u8_vec_resample_h"]
    elif al_equal(name, "u8-vec-resample-v16"):
        return [8, "rt_b_u8_vec_resample_v16", "rt_clo_u8_vec_resample_v16"]
    elif al_equal(name, "u8-vec-png-unfilter-row"):
        return [9, "rt_b_u8_vec_png_unfilter_row", "rt_clo_u8_vec_png_unfilter_row"]
    elif al_equal(name, "u8-vec-vp8-lpf"):
        return [6, "rt_b_u8_vec_vp8_lpf", "rt_clo_u8_vec_vp8_lpf"]
    elif al_equal(name, "u8-vec-find"):
        return [3, "rt_b_u8_vec_find", "rt_clo_u8_vec_find"]
    elif al_equal(name, "u8-vec-sum"):
        return [1, "rt_b_u8_vec_sum", "rt_clo_u8_vec_sum"]
    elif al_equal(name, "u8-vec-hamming-rows"):
        return [6, "rt_b_u8_vec_hamming_rows", "rt_clo_u8_vec_hamming_rows"]
    elif al_equal(name, "u8-vec-adc-rows"):
        return [6, "rt_b_u8_vec_adc_rows", "rt_clo_u8_vec_adc_rows"]
    else:
        return xa_word_builtin_info(name)

# Builtin table partition (`u*`): Unix-domain socket I/O primitives with fallback to `u8-vec*`.
def xa_builtin_info_u(name):
    if al_equal(name, "unix-listen"):
        return [1, "rt_b_unix_listen", "rt_clo_unix_listen"]
    elif al_equal(name, "unix-accept"):
        return [1, "rt_b_unix_accept", "rt_clo_unix_accept"]
    elif al_equal(name, "unix-connect"):
        return [1, "rt_b_unix_connect", "rt_clo_unix_connect"]
    elif al_equal(name, "unix-read-line"):
        return [1, "rt_b_unix_read_line", "rt_clo_unix_read_line"]
    elif al_equal(name, "unix-read-line-bounded"):
        return [3, "rt_b_unix_read_line_bounded", "rt_clo_unix_read_line_bounded"]
    elif al_equal(name, "unix-write"):
        return [2, "rt_b_unix_write", "rt_clo_unix_write"]
    elif al_equal(name, "unix-write-bounded"):
        return [3, "rt_b_unix_write_bounded", "rt_clo_unix_write_bounded"]
    elif al_equal(name, "unix-close"):
        return [1, "rt_b_unix_close", "rt_clo_unix_close"]
    elif al_equal(name, "uring-probe"):
        return [0, "rt_b_uring_probe", "rt_clo_uring_probe"]
    elif al_equal(name, "uring-batch-pwrite-sync"):
        return [4, "rt_b_uring_batch_pwrite_sync", "rt_clo_uring_batch_pwrite_sync"]
    elif al_equal(name, "uring-batch-pread-u8"):
        return [3, "rt_b_uring_batch_pread_u8", "rt_clo_uring_batch_pread_u8"]
    elif al_equal(name, "uring-open"):
        return [1, "rt_b_uring_open", "rt_clo_uring_open"]
    elif al_equal(name, "uring-close"):
        return [1, "rt_b_uring_close", "rt_clo_uring_close"]
    elif al_equal(name, "uring-ring-pwrite-sync"):
        return [5, "rt_b_uring_ring_pwrite_sync", "rt_clo_uring_ring_pwrite_sync"]
    elif al_equal(name, "uring-ring-pread-u8"):
        return [4, "rt_b_uring_ring_pread_u8", "rt_clo_uring_ring_pread_u8"]
    else:
        return xa_builtin_info_u8(name)

# Builtin table partition (`__*`): internal compiler runtime hooks for `recv-match`, `par-let`, and `future`.
def xa_builtin_info_under(name):
    if al_equal(name, "__xa_recv_stash_take"):
        return [0, "rt_b_recv_stash_take", "rt_clo_recv_stash_take"]
    elif al_equal(name, "__xa_recv_stash_put"):
        return [1, "rt_b_recv_stash_put", "rt_clo_recv_stash_put"]
    elif al_equal(name, "__xa_recv_deadline"):
        return [1, "rt_b_recv_deadline", "rt_clo_recv_deadline"]
    elif al_equal(name, "__xa_recv_mbox_raw"):
        return [1, "rt_b_recv_mbox_raw", "rt_clo_recv_mbox_raw"]
    elif al_equal(name, "__xa_par_run"):
        return [1, "rt_b_par_run", "rt_clo_par_run"]
    elif al_equal(name, "__xa_par_vec"):
        return [-1, "rt_b_vec", "rt_clo_vec"]
    elif al_equal(name, "__xa_par_ref"):
        return [2, "rt_b_vec_ref", "rt_clo_vec_ref"]
    elif al_equal(name, "__xa_future"):
        return [1, "rt_b_future", "rt_clo_future"]
    else:
        return None

# First-character indexed lookup for the 142+ runtime builtins returning `(arity direct-label closure-label)` or nil.
def xa_builtin_info(name):
    if al_num_eq(al_len(name), 0):
        return None
    else:
        __xar_case_k = al_at(name, 0)
        if al_equal(__xar_case_k, 42):
            if al_equal(name, "*"):
                return [-1, "rt_b_mul", "rt_clo_mul"]
            else:
                return None
        elif al_equal(__xar_case_k, 43):
            if al_equal(name, "+"):
                return [-1, "rt_b_add", "rt_clo_add"]
            else:
                return None
        elif al_equal(__xar_case_k, 45):
            if al_equal(name, "-"):
                return [-1, "rt_b_sub", "rt_clo_sub"]
            else:
                return None
        elif al_equal(__xar_case_k, 47):
            if al_equal(name, "/"):
                return [2, "rt_div2", "rt_clo_div"]
            else:
                return None
        elif al_equal(__xar_case_k, 60):
            if al_equal(name, "<"):
                return [2, "rt_b_lt", "rt_clo_lt"]
            elif al_equal(name, "<="):
                return [2, "rt_b_le", "rt_clo_le"]
            else:
                return None
        elif al_equal(__xar_case_k, 61):
            if al_equal(name, "="):
                return [2, "rt_b_num_eq", "rt_clo_num_eq"]
            else:
                return None
        elif al_equal(__xar_case_k, 62):
            if al_equal(name, ">"):
                return [2, "rt_b_gt", "rt_clo_gt"]
            elif al_equal(name, ">="):
                return [2, "rt_b_ge", "rt_clo_ge"]
            else:
                return None
        elif al_equal(__xar_case_k, 95):
            return xa_builtin_info_under(name)
        elif al_equal(__xar_case_k, 97):
            return xa_builtin_info_a(name)
        elif al_equal(__xar_case_k, 98):
            return xa_builtin_info_b(name)
        elif al_equal(__xar_case_k, 99):
            return xa_builtin_info_c(name)
        elif al_equal(__xar_case_k, 100):
            if al_equal(name, "del"):
                return [2, "rt_b_map_del", "rt_clo_map_del"]
            else:
                return None
        elif al_equal(__xar_case_k, 101):
            return xa_builtin_info_e(name)
        elif al_equal(__xar_case_k, 102):
            return xa_builtin_info_f(name)
        elif al_equal(__xar_case_k, 103):
            if al_equal(name, "get"):
                return [2, "rt_b_map_get", "rt_clo_map_get"]
            else:
                return None
        elif al_equal(__xar_case_k, 105):
            return xa_builtin_info_i(name)
        elif al_equal(__xar_case_k, 104):
            if al_equal(name, "has"):
                return [2, "rt_b_map_has", "rt_clo_map_has"]
            elif al_equal(name, "hmac-sha256"):
                return [2, "rt_b_hmac_sha256", "rt_clo_hmac_sha256"]
            else:
                return None
        elif al_equal(__xar_case_k, 108):
            if al_equal(name, "len"):
                return [1, "rt_b_len", "rt_clo_len"]
            elif al_equal(name, "list"):
                return [-1, "rt_b_list", "rt_clo_list"]
            elif al_equal(name, "length"):
                return [1, "rt_b_length", "rt_clo_length"]
            else:
                return None
        elif al_equal(__xar_case_k, 109):
            return xa_builtin_info_m(name)
        elif al_equal(__xar_case_k, 110):
            return xa_builtin_info_n(name)
        elif al_equal(__xar_case_k, 112):
            return xa_builtin_info_p(name)
        elif al_equal(__xar_case_k, 114):
            return xa_builtin_info_r(name)
        elif al_equal(__xar_case_k, 115):
            return xa_builtin_info_s(name)
        elif al_equal(__xar_case_k, 117):
            return xa_builtin_info_u(name)
        elif al_equal(__xar_case_k, 118):
            return xa_builtin_info_v(name)
        elif al_equal(__xar_case_k, 119):
            if al_equal(name, "write-file"):
                return [2, "rt_b_write_file", "rt_clo_write_file"]
            elif al_equal(name, "write-stdout"):
                return [1, "rt_b_write_stdout", "rt_clo_write_stdout"]
            else:
                return None
        elif al_equal(__xar_case_k, 120):
            if al_equal(name, "xa-jit-call"):
                return [3, "rt_b_xa_jit_call", "rt_clo_xa_jit_call"]
            elif al_equal(name, "xa-jit-sandbox"):
                return [-1, "rt_b_xa_jit_sandbox", "rt_clo_xa_jit_sandbox"]
            elif al_equal(name, "xa-jit-sandbox-stats"):
                return [-1, "rt_b_xa_jit_sandbox_stats", "rt_clo_xa_jit_sandbox_stats"]
            elif al_equal(name, "xa-jit-sandbox-isolated"):
                return [-1, "rt_b_xa_jit_sandbox_isolated", "rt_clo_xa_jit_sandbox_isolated"]
            elif al_equal(name, "xa-write-elf-raw"):
                return [2, "rt_b_write_elf_raw", "rt_clo_write_elf_raw"]
            elif al_equal(name, "xa-try"):
                return [1, "rt_b_xa_try", "rt_clo_xa_try"]
            else:
                return None
        else:
            return None

# Accepted argument-count range (min . max, max -1 = unbounded) of a builtin. Fixed-arity entries accept exactly
# their table arity; the variadic (-1) entries are listed here from their runtime implementations.
def xa_builtin_arity_range(name, arity):
    if (arity >= 0):
        return cons(arity, arity)
    elif al_equal(name, "-"):
        return cons(1, -1)
    elif al_equal(name, "apply"):
        return cons(2, -1)
    elif al_equal(name, "funcall"):
        return cons(1, -1)
    elif al_equal(name, "fx-"):
        return cons(1, 2)
    elif (al_equal(name, "xa-jit-sandbox") or al_equal(name, "xa-jit-sandbox-stats")):
        return cons(6, 6)
    elif al_equal(name, "xa-jit-sandbox-isolated"):
        return cons(6, 7)
    else:
        return cons(0, -1)

# Formats and raises a compile-time arity mismatch error from an `(min . max)` range and actual count.
def xa_arity_error(name, rng, argc):
    raise RuntimeError(("Arity mismatch: " + (name + (" expects " + (((str(head(rng)) + (" argument" if al_equal(head(rng), 1) else " arguments")) if al_equal(head(rng), tail(rng)) else (("at least " + (str(head(rng)) + (" argument" if al_equal(head(rng), 1) else " arguments"))) if (tail(rng) < 0) else (str(head(rng)) + (" to " + (str(tail(rng)) + " arguments"))))) + (", got " + str(argc)))))))

# Verifies an argument count satisfies an `(min . max)` range (negative max = unbounded), failing on mismatch.
def xa_arity_check(name, rng, argc):
    if ((argc >= head(rng)) and ((tail(rng) < 0) or (argc <= tail(rng)))):
        return True
    else:
        return xa_arity_error(name, rng, argc)

# Recognizes container base types eligible for `!T` affine uniqueness ownership and FBIP in-place updates.
def xa_type_fbip_base_p(s):
    return (
        al_equal(s, "strbuf") or
        (
            al_equal(s, "vec") or
            (
                al_equal(s, "map") or
                (
                    al_equal(s, "i64-vec") or
                    (
                        al_equal(s, "f64-vec") or
                        (al_equal(s, "f32-vec") or (al_equal(s, "i32-vec") or al_equal(s, "u8-vec")))
                    )
                )
            )
        )
    )

# Predicate testing whether a type symbol or string carries the `!` uniqueness-ownership prefix.
def xa_type_is_unique_p(typ):
    if al_truthy(xa_nt_ntu_p(typ)):
        return True
    elif (symbolp(typ) or stringp(typ)):
        s = (typ if stringp(typ) else str(typ))
        return (al_bool((al_len(s) > 0)) and al_equal(al_at(s, 0), 33))
    elif (pairp(typ) and symbolp(head(typ))):
        s = str(head(typ))
        return (al_bool((al_len(s) > 0)) and al_equal(al_at(s, 0), 33))
    else:
        return None

# Strips the `!` prefix and enforces that only FBIP-capable container types carry uniqueness annotations.
def xa_type_unique_base(typ):
    if al_truthy(xa_nt_ntu_p(typ)):
        return xa_type_unique_base(nth(2, typ))
    elif (symbolp(typ) or stringp(typ)):
        s = (typ if stringp(typ) else str(typ))
        base = (string_downcase(al_sub(s, 1, al_len(s))) if (al_len(s) > 1) else "")
        if al_truthy(xa_type_fbip_base_p(base)):
            return base
        else:
            raise RuntimeError("Uniqueness annotation ! only supported on vec/map/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec")
    elif (pairp(typ) and symbolp(head(typ))):
        if (xa_proper_list_p(typ) is None):
            raise RuntimeError(("Type error: invalid unique parameterized type " + str(typ)))
        else:
            s = str(head(typ))
            base = (string_downcase(al_sub(s, 1, al_len(s))) if (al_len(s) > 1) else "")
            argc = xa_list_len(tail(typ))
            if al_equal(base, "record"):
                return "map"
            elif al_equal(base, "vec"):
                if al_equal(argc, 1):
                    return "vec"
                elif (al_equal(argc, 2) and (not (xa_vecn_parse(typ) is None))):
                    return "vec"
                else:
                    raise RuntimeError(("Type error: Type !vec expects 1 type argument, got " + str(argc)))
            elif al_equal(base, "map"):
                if al_equal(argc, 2):
                    return "map"
                else:
                    raise RuntimeError(("Type error: Type !map expects 2 type arguments, got " + str(argc)))
            elif (al_truthy(xa_vecn_packed_kind_p(base)) and
                al_equal(argc, 1) and
                (not (xa_vecn_parse(typ) is None))):
                return base
            else:
                raise RuntimeError(("Uniqueness annotation ! parameterized form only supported on (!vec T), (!vec T N), (!map K V) and (!f64-vec N), got " + s))
    else:
        raise RuntimeError("Uniqueness annotation ! only supported on vec/map/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec")

# Recognizes built-in parameterized type constructors (`vec`, `list`, `pvec`, `map`, `pair`, `values`, `fn`, `struct`, `?`, `tuple`, `future`, `pid`, `or`).
def xa_builtin_type_ctor_p(s):
    return (
        al_equal(s, "vec") or
        (
            al_equal(s, "list") or
            (
                al_equal(s, "pvec") or
                (
                    al_equal(s, "map") or
                    (
                        al_equal(s, "pair") or
                        (
                            al_equal(s, "values") or
                            (
                                al_equal(s, "fn") or
                                (
                                    al_equal(s, "struct") or
                                    (
                                        al_equal(s, "?") or
                                        (al_equal(s, "tuple") or (al_equal(s, "future") or (al_equal(s, "pid") or al_equal(s, "or"))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Recognizes the Wave-T11 numeric type names `num` / `number`. They are ordinary built-in types that any
# declaration may still shadow (a pre-existing `(trait (Num a) ...)` or `(type num i64)` keeps working), so
# they stay out of the reserved-name list and are recognized as atomic type arguments here instead.
def xa_numeric_type_name_p(s):
    return (al_equal(s, "num") or al_equal(s, "number"))

# Recognizes reserved built-in type names so generic declarations reject them as type parameter names.
def xa_builtin_type_name_p(s):
    return xa_str_in(s, "any", "t", "nil", "_", "i64", "int", "fixnum", "f64", "float", "bool", "boolean", "str", "string", "sym", "symbol", "slice", "strbuf", "ext-bytes", "mut-bytes", "f64-vec", "i64-vec", "f32-vec", "i32-vec", "u8-vec", "vec", "vector", "pvec", "map", "pid", "pair", "list", "fn", "function", "values", "struct", "data", "type", "module", "import", "?", "tuple", "future", "or", "record", "dyn")

# True for the two Wave-T11 numeric-tower spellings. They name the `num` primitive in every signature, but a
# user program may still declare a `Num` struct, ADT, alias or trait that shadows them, so they are kept out
# of `xa-builtin-type-name-p`, which is what guards declaration names.
def xa_num_prim_name_p(s):
    return (al_equal(s, "num") or al_equal(s, "number"))

# True for every name a type annotation resolves to a primitive: the builtin type names plus `num` and
# `number`. This is the predicate a type-parameter name is rejected against, so `(trait (Ord num) ...)`,
# `(def (pick (num Ord)) ...)` and `(impl ((num Show)) ...)` are refused exactly as `alien-eval` and
# `alien-verify` refuse them.
def xa_prim_type_name_p(s):
    return al_or(xa_builtin_type_name_p(s), lambda: xa_num_prim_name_p(s))

# True when the program declares a struct, ADT or type alias named `s`. The normalizer is handed two shapes
# of declaration table: the `__typ_decl:` map macro expansion builds, and the `struct:` / `data:` /
# ` ?typmeta:` keys of the struct-type table the later passes carry. Only `num` and `number` ever need this
# question asked, so both shapes are consulted rather than threading a flag through every caller.
def xa_tdecl_any_p(s, stbl):
    return (
        al_bool((not (stbl is None))) and
        (
            al_bool((not (xa_avl_get(("__typ_decl:" + s), stbl) is None))) or
            (
                al_bool((not (xa_sb_get_val((" ?typmeta:" + s), stbl) is None))) or
                (
                    al_bool((not (xa_sb_has_p(("data:" + s), stbl) is None))) or
                    al_bool((not (xa_sb_has_p(("struct:" + s), stbl) is None)))
                )
            )
        )
    )

# True when `s` names a primitive *here*: as `xa-prim-type-name-p`, except that a `num` or `number` the
# program declares a struct, ADT or alias for resolves to that declaration instead. Recognition sites ask
# this one so a user `(struct Num (v i64))` shadows the primitive cleanly.
def xa_prim_type_name_in_p(s, stbl, isstypes):
    return al_or(
        xa_builtin_type_name_p(s),
        lambda: (
            (
                al_bool((xa_lookup_tdecl_info(s, stbl, isstypes) is None)) and
                al_bool((xa_tdecl_any_p(s, stbl) is None))
            )
            if al_truthy(xa_num_prim_name_p(s))
            else None
        )
    )

# Tail-recursive scan locating the final `/` in a qualified name to separate module prefix from local name.
def xa_split_mod_prefix_loop(s: str, i: int, last: int) -> XaCompAnaStrPair:
    if (i >= al_len(s)):
        if (last < 0):
            return cons("", s)
        else:
            return cons(al_sub(s, 0, (last + 1)), al_sub(s, (last + 1), al_len(s)))
    else:
        return xa_split_mod_prefix_loop(s, (i + 1), (i if al_equal(al_at(s, i), 47) else last))

# Splits a qualified name into `(mod-prefix-with-slash . base-name)` so generated helpers preserve module scope.
def xa_split_mod_prefix(s: str) -> XaCompAnaStrPair:
    return xa_split_mod_prefix_loop(s, 0, -1)

# Builds an AVL membership set from a list of strings for O(log n) type-parameter and name lookups.
def xa_str_list_to_avl(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_str_list_to_avl(tail(xs), xa_avl_put(head(xs), True, acc))

# Tail-recursively checks that a list is nil-terminated (rejecting improper dotted lists).
def xa_proper_list_p(xs):
    if (xs is None):
        return True
    elif pairp(xs):
        return xa_proper_list_p(tail(xs))
    else:
        return None

# Validates generic type parameters on `struct`/`data` headers, rejecting non-symbols, `!`, `/`, builtins, and dups.
def xa_parse_tparams_loop(ps, nstr, seen, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        if (symbolp(p) is None):
            raise RuntimeError(("Type error: invalid type parameter " + (str(p) + (" in " + nstr))))
        else:
            raw = str(p)
            low = string_downcase(raw)
            if (al_equal(al_len(raw), 0) or
                al_equal(al_at(raw, 0), 33) or
                (string_find(raw, "/", 0) >= 0) or
                al_truthy(xa_prim_type_name_p(low))):
                raise RuntimeError(("Type error: invalid type parameter " + (raw + (" in " + nstr))))
            elif (not (xa_sb_has_p(low, seen) is None)):
                raise RuntimeError(("Type error: duplicate type parameter " + (low + (" in " + nstr))))
            else:
                return xa_parse_tparams_loop(tail(ps), nstr, xa_avl_put(low, True, seen), cons(low, acc))

# Validates the parameters of a `struct`/`data`/`type` header in declaration order, accepting generic type
# parameters and `!e` effect parameters (kept with their `!` prefix) while rejecting `/`-qualified names,
# builtin type names, concrete capabilities such as `!io` as binders, and duplicates in either namespace.
def xa_parse_tparams_ord_loop(ps, nstr, seen_tp, seen_eff, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        if (symbolp(p) is None):
            raise RuntimeError(("Type error: invalid type parameter " + (str(p) + (" in " + nstr))))
        else:
            raw = str(p)
            low = string_downcase(raw)
            if (al_equal(al_len(raw), 0) or (string_find(raw, "/", 0) >= 0) or al_equal(al_at(raw, 0), 32)):
                raise RuntimeError(("Type error: invalid type parameter " + (raw + (" in " + nstr))))
            elif al_equal(al_at(raw, 0), 58):
                raise RuntimeError(("Type error: keyword " + (raw + " is not a type parameter")))
            elif al_equal(al_at(raw, 0), 33):
                ename = (al_sub(low, 1, al_len(low)) if (al_len(low) > 1) else "")
                if (al_equal(al_len(ename), 0) or
                    al_equal(ename, "pure") or
                    al_equal(ename, "unique") or
                    al_truthy(xa_cap_name_valid_p(ename)) or
                    al_truthy(xa_type_fbip_base_p(ename))):
                    raise RuntimeError(("Type error: invalid effect parameter " + (raw + (" in " + nstr))))
                elif (not (xa_sb_has_p(ename, seen_eff) is None)):
                    raise RuntimeError(("Type error: duplicate effect parameter " + (raw + (" in " + nstr))))
                else:
                    return xa_parse_tparams_ord_loop(tail(ps), nstr, seen_tp, xa_avl_put(ename, True, seen_eff), cons(low, acc))
            elif al_truthy(xa_prim_type_name_p(low)):
                raise RuntimeError(("Type error: invalid type parameter " + (raw + (" in " + nstr))))
            elif (not (xa_sb_has_p(low, seen_tp) is None)):
                raise RuntimeError(("Type error: duplicate type parameter " + (low + (" in " + nstr))))
            else:
                return xa_parse_tparams_ord_loop(tail(ps), nstr, xa_avl_put(low, True, seen_tp), seen_eff, cons(low, acc))

# Keeps only the generic type parameters of an ordered header parameter list.
def xa_hdr_tparams_only(ps, acc):
    if (ps is None):
        return reverse(acc)
    elif al_equal(al_at(head(ps), 0), 33):
        return xa_hdr_tparams_only(tail(ps), acc)
    else:
        return xa_hdr_tparams_only(tail(ps), cons(head(ps), acc))

# Keeps only the effect parameters of an ordered header parameter list, without their `!` prefix.
def xa_hdr_effparams_only(ps, acc):
    if (ps is None):
        return reverse(acc)
    elif al_equal(al_at(head(ps), 0), 33):
        return xa_hdr_effparams_only(tail(ps), cons(al_sub(head(ps), 1, al_len(head(ps))), acc))
    else:
        return xa_hdr_effparams_only(tail(ps), acc)

# Wave-T15 hardening of a declared type, trait or associated type name: a keyword (`:foo`) or a name starting
# with a space (spellable only as `| x|`) is rejected, so no declaration can collide with a keyword marker or with
# the reserved space-led encodings of the checker.
def xa_decl_name_bad_p(x):
    return (
        symbolp(x) and
        (
            al_bool((not (x is None))) and
            (
                al_bool((al_len(str(x)) > 0)) and
                (al_equal(al_at(str(x), 0), 58) or al_equal(al_at(str(x), 0), 32))
            )
        )
    )

# Parses a plain or generic `(Name T1 ... !e ...)` type header (a space-led name fails with the reserved-name
# diagnostic of `xa-rec-chk-decl-name`, a keyword name as an invalid type name) into
# `(name arity ordered-params effparams)`; `ordered-params` keeps declaration order with effect parameters
# marked by their `!` prefix, so arity checks and positional type-argument binding stay uniform.
def xa_parse_type_hdr(hdr, errpfx):
    if al_truthy(xa_decl_name_bad_p((head(hdr) if pairp(hdr) else hdr))):
        _sp = xa_rec_chk_decl_name(str((head(hdr) if pairp(hdr) else hdr)))
        raise RuntimeError(("Type error: invalid type name " + str((head(hdr) if pairp(hdr) else hdr))))
    elif symbolp(hdr):
        return [string_downcase(str(hdr)), 0, None, None]
    elif (pairp(hdr) and al_truthy(xa_proper_list_p(hdr)) and symbolp(head(hdr))):
        nstr = string_downcase(str(head(hdr)))
        if (pairp(tail(hdr)) is None):
            raise RuntimeError(("Type error: generic " + (nstr + " expects at least 1 type parameter")))
        else:
            tps = xa_parse_tparams_ord_loop(tail(hdr), nstr, None, None, None)
            return [nstr, xa_list_len(tps), tps, xa_hdr_effparams_only(tps, None)]
    else:
        raise RuntimeError((errpfx + ": expected type name"))

# Tests whether a `(a Trait1 Trait2)` constraint list names only plain trait symbols.
def xa_tr_cnames_ok_p(xs):
    if (xs is None):
        return True
    elif (pairp(xs) is None):
        return None
    elif (symbolp(head(xs)) and
        (al_bool((head(xs) is None)) is None) and
        (xa_sym_bang_p(head(xs)) is None)):
        return xa_tr_cnames_ok_p(tail(xs))
    else:
        return None

# Unwraps a trait-constrained header parameter `(a Ord)` to its bare type-parameter symbol so every
# existing header consumer keeps seeing a plain parameter list; plain parameters pass through.
def xa_tr_hdr_param_sym(p, nstr):
    if (pairp(p) is None):
        return p
    elif (al_truthy(xa_proper_list_p(p)) and
        symbolp(head(p)) and
        (al_bool((head(p) is None)) is None) and
        (xa_sym_bang_p(head(p)) is None) and
        pairp(tail(p)) and
        al_truthy(xa_tr_cnames_ok_p(tail(p)))):
        return head(p)
    else:
        raise RuntimeError(("Type error: invalid type parameter " + (format_sexp(p) + (" in " + nstr))))

# Wave-T15 keyword hardening of one header element: nil for an ordinary element, `'where` for the `:where` marker
# that starts a non-empty constraint tail, and an error for an empty `:where` or any other keyword, which is never a
# type parameter (zero uses in the repository).
def xa_hdr_kw_class(ps):
    p = head(ps)
    if ((
        symbolp(p) and
        (
            al_bool((not (p is None))) and
            (al_bool((al_len(str(p)) > 0)) and al_equal(al_at(str(p), 0), 58))
        )
    ) is None):
        return None
    elif (al_equal(string_downcase(str(p)), ":where") is None):
        raise RuntimeError(("Type error: keyword " + (str(p) + " is not a type parameter")))
    elif (pairp(tail(ps)) is None):
        raise RuntimeError("Type error: :where needs at least one constraint")
    else:
        return sym("where")

# Validates generic type parameters and `!e` effect parameters on a `def`/`defun` header, separating them into `(tparams effparams)`.
# A Wave-T15 `:where` tail ends the parameter list; its constraints are read by the trait passes.
def xa_parse_fn_tparams_loop(ps, nstr, seen_tp, seen_eff, tp_acc, eff_acc):
    if ((ps is None) or (pairp(ps) and al_truthy(xa_hdr_kw_class(ps)))):
        return [reverse(tp_acc), reverse(eff_acc)]
    else:
        p = xa_tr_hdr_param_sym(head(ps), nstr)
        if (symbolp(p) is None):
            raise RuntimeError(("Type error: invalid type parameter " + (str(p) + (" in " + nstr))))
        else:
            raw = str(p)
            low = string_downcase(raw)
            if (al_equal(al_len(raw), 0) or (string_find(raw, "/", 0) >= 0) or al_equal(al_at(raw, 0), 32)):
                raise RuntimeError(("Type error: invalid type parameter " + (raw + (" in " + nstr))))
            elif al_equal(al_at(raw, 0), 33):
                ename = (al_sub(low, 1, al_len(low)) if (al_len(low) > 1) else "")
                if (al_equal(al_len(ename), 0) or
                    al_equal(ename, "pure") or
                    al_equal(ename, "unique") or
                    al_truthy(xa_cap_name_valid_p(ename)) or
                    al_truthy(xa_type_fbip_base_p(ename))):
                    raise RuntimeError(("Type error: invalid effect parameter " + (raw + (" in " + nstr))))
                elif (not (xa_sb_has_p(ename, seen_eff) is None)):
                    raise RuntimeError(("Type error: duplicate effect parameter " + (raw + (" in " + nstr))))
                else:
                    return xa_parse_fn_tparams_loop(tail(ps), nstr, seen_tp, xa_avl_put(ename, True, seen_eff), tp_acc, cons(ename, eff_acc))
            elif al_truthy(xa_prim_type_name_p(low)):
                raise RuntimeError(("Type error: invalid type parameter " + (raw + (" in " + nstr))))
            elif (not (xa_sb_has_p(low, seen_tp) is None)):
                raise RuntimeError(("Type error: duplicate type parameter " + (low + (" in " + nstr))))
            else:
                return xa_parse_fn_tparams_loop(tail(ps), nstr, xa_avl_put(low, True, seen_tp), seen_eff, cons(low, tp_acc), eff_acc)

# Parses a plain or generic `(Name T1 ... !e ...)` function header into `(name ntparams tparams effparams)`.
def xa_parse_fn_hdr(hdr, errpfx):
    if symbolp(hdr):
        return [string_downcase(str(hdr)), 0, None, None]
    elif (pairp(hdr) and al_truthy(xa_proper_list_p(hdr)) and symbolp(head(hdr))):
        nstr = string_downcase(str(head(hdr)))
        if (pairp(tail(hdr)) is None):
            raise RuntimeError(("Type error: generic " + (nstr + " expects at least 1 type parameter")))
        else:
            res = xa_parse_fn_tparams_loop(tail(hdr), nstr, None, None, None, None)
            tps = nth(0, res)
            eps = nth(1, res)
            return [nstr, xa_list_len(tps), tps, eps]
    else:
        raise RuntimeError((errpfx + ": expected function name"))

# Checks whether every element of an effect-spec list `(!c1 !e1 ...)` is a syntactically valid capability or effect var.
def xa_fn_eff_list_syntax_p(xs):
    if (xs is None):
        return True
    elif (pairp(xs) is None):
        return None
    elif symbolp(head(xs)):
        raw = str(head(xs))
        low = (string_downcase(al_sub(raw, 1, al_len(raw))) if (al_len(raw) > 1) else "")
        if ((al_len(raw) > 1) and
            al_equal(al_at(raw, 0), 33) and
            (string_find(raw, "/", 0) < 0) and
            (not al_equal(low, "pure")) and
            (al_truthy(xa_cap_name_valid_p(low)) or (xa_type_fbip_base_p(low) is None))):
            return xa_fn_eff_list_syntax_p(tail(xs))
        else:
            return None
    else:
        return None

# Classifies a bare `!x` symbol appearing in type position: `'cap` for a concrete capability or `!pure`,
# the lowercase variable name for an effect variable, and `nil` for a uniqueness annotation (`!vec`,
# `!map`, `!f64-vec`, ...) or anything that is not an effect token at all.
def xa_eff_token_name(x):
    if (symbolp(x) is None):
        return None
    else:
        raw = str(x)
        if ((al_len(raw) < 2) or (al_equal(al_at(raw, 0), 33) is None) or (string_find(raw, "/", 0) >= 0)):
            return None
        else:
            low = string_downcase(al_sub(raw, 1, al_len(raw)))
            if al_equal(low, "pure"):
                return sym("cap")
            elif al_truthy(xa_cap_name_valid_p(low)):
                return sym("cap")
            elif al_truthy(xa_type_fbip_base_p(low)):
                return None
            else:
                return low

# Predicate testing syntactic validity of a `(fn (A ...) R eff)` effect argument (`()`, `!pure`, `!cap`, `!e`, or `(!c ...)`).
def xa_fn_eff_syntax_p(eff):
    if (eff is None):
        return True
    elif symbolp(eff):
        raw = str(eff)
        low = (string_downcase(al_sub(raw, 1, al_len(raw))) if (al_len(raw) > 1) else "")
        return (
            (
                (
                    (
                        True
                        if al_equal(low, "pure")
                        else al_or(xa_cap_name_valid_p(low), lambda: al_bool((xa_type_fbip_base_p(low) is None)))
                    )
                    if (string_find(raw, "/", 0) < 0)
                    else None
                )
                if al_equal(al_at(raw, 0), 33)
                else None
            )
            if (al_len(raw) > 1)
            else None
        )
    elif (pairp(eff) and al_truthy(xa_proper_list_p(eff))):
        return xa_fn_eff_list_syntax_p(eff)
    else:
        return None

# Parses a non-empty list of `!cap`/`!e` items inside `(fn (A ...) R (!c ...))` into `("eff" mask evars)`.
def xa_parse_fn_type_eff_list(xs, effset, check_scope, mask, seen, evs):
    if (xs is None):
        return ["eff", mask, reverse(evs)]
    else:
        it = head(xs)
        if (symbolp(it) is None):
            raise RuntimeError(("Type error: invalid fn effect specifier " + str(it)))
        else:
            raw = str(it)
            if ((al_len(raw) < 2) or (not al_equal(al_at(raw, 0), 33)) or (string_find(raw, "/", 0) >= 0)):
                raise RuntimeError(("Type error: invalid fn effect specifier " + raw))
            else:
                low = string_downcase(al_sub(raw, 1, al_len(raw)))
                if al_equal(low, "pure"):
                    raise RuntimeError("Type error: !pure cannot be combined inside an effect list")
                elif al_truthy(xa_cap_name_valid_p(low)):
                    return xa_parse_fn_type_eff_list(tail(xs), effset, check_scope, (mask | xa_cap_one_mask(low)), seen, evs)
                elif al_truthy(xa_type_fbip_base_p(low)):
                    raise RuntimeError(("Type error: invalid fn effect specifier " + raw))
                elif (al_truthy(check_scope) and ((effset is None) or (xa_sb_has_p(low, effset) is None))):
                    raise RuntimeError(("Capability error: undeclared effect variable " + raw))
                elif al_truthy(xa_sb_has_p(low, seen)):
                    return xa_parse_fn_type_eff_list(tail(xs), effset, check_scope, mask, seen, evs)
                else:
                    return xa_parse_fn_type_eff_list(tail(xs), effset, check_scope, mask, xa_avl_put(low, True, seen), cons(low, evs))

# Parses and validates the optional 3rd effect argument of `(fn (A ...) R eff)` into `("eff" mask evars)`.
def xa_parse_fn_type_eff(eff, effset, check_scope):
    if (eff is None):
        return ["eff", 0, None]
    elif symbolp(eff):
        raw = str(eff)
        if ((al_len(raw) < 2) or (not al_equal(al_at(raw, 0), 33)) or (string_find(raw, "/", 0) >= 0)):
            raise RuntimeError(("Type error: invalid fn effect specifier " + raw))
        else:
            low = string_downcase(al_sub(raw, 1, al_len(raw)))
            if al_equal(low, "pure"):
                return ["eff", 0, None]
            elif al_truthy(xa_cap_name_valid_p(low)):
                return ["eff", xa_cap_one_mask(low), None]
            elif al_truthy(xa_type_fbip_base_p(low)):
                raise RuntimeError(("Type error: invalid fn effect specifier " + raw))
            elif (al_truthy(check_scope) and ((effset is None) or (xa_sb_has_p(low, effset) is None))):
                raise RuntimeError(("Capability error: undeclared effect variable " + raw))
            else:
                return ["eff", 0, [low]]
    elif (pairp(eff) and al_truthy(xa_proper_list_p(eff))):
        return xa_parse_fn_type_eff_list(eff, effset, check_scope, 0, None, None)
    else:
        raise RuntimeError(("Type error: invalid fn effect specifier " + str(eff)))

# Trait arity of an associated type name `hs` in macro-expansion `stbl` (before Pass B), or nil.
# Always nil when `isstypes` is true so post-Pass-B typechecking never defers unnormalized projections.
def xa_mac_assoc_arity(hs, stbl, isstypes):
    if (al_truthy(isstypes) or (stbl is None)):
        return None
    else:
        at = xa_avl_get("__assoc_types", stbl)
        if (at is None):
            return None
        else:
            h = xa_avl_get(hs, tail(at))
            if (h is None):
                return None
            else:
                return tail(h)

# Queries declared type existence and generic arity from either the typechecker's `stypes` or macro AVL table.
def xa_lookup_tdecl_info(nm, stbl, isstypes):
    if (stbl is None):
        return None
    elif al_truthy(isstypes):
        tm = xa_sb_get_val((" ?typmeta:" + nm), stbl)
        if (not (tm is None)):
            return [True, head(tm)]
        elif al_truthy(xa_sb_has_p(("data:" + nm), stbl)):
            return [True, 0]
        elif al_truthy(xa_sb_has_p(("struct:" + nm), stbl)):
            return [True, 0]
        else:
            return None
    else:
        th = xa_avl_get(("__typ_decl:" + nm), stbl)
        if (al_bool((th is None)) is None):
            return [True, nth(1, tail(th))]
        else:
            return None

# Non-nil members of a closed union's member list, in order. A `nil` member spells nullability, so
# `(or nil T ...)` is exactly `(? (or T ...))`; only the other members are type arguments.
def xa_or_nonnil_args(xs, acc):
    if (pairp(xs) is None):
        return reverse(acc)
    elif (head(xs) is None):
        return xa_or_nonnil_args(tail(xs), acc)
    else:
        return xa_or_nonnil_args(tail(xs), cons(head(xs), acc))

# Maps every `nil` member of a closed union's member list to the `"nil"` type the canonicalizer hoists into
# the surrounding `(? ...)`, so a raw `(or nil T)` infers as `(? T)` instead of being poisoned to `any`.
def xa_or_nil_members_as_type(xs, acc):
    if (pairp(xs) is None):
        return reverse(acc)
    elif (head(xs) is None):
        return xa_or_nil_members_as_type(tail(xs), cons("nil", acc))
    else:
        return xa_or_nil_members_as_type(tail(xs), cons(head(xs), acc))

# Checks whether a name appears in the module-wide set of declared generic type parameter names.
def xa_all_tparams_has_p(low, stbl, isstypes):
    if (stbl is None):
        return None
    elif al_truthy(isstypes):
        hit = xa_sb_get(" ?all_tparams", stbl)
        if (hit is None):
            return None
        else:
            return al_bool((not (xa_sb_has_p(low, tail(hit)) is None)))
    else:
        hit = xa_avl_get("__all_tparams", stbl)
        if (hit is None):
            return None
        else:
            return al_bool((not (xa_sb_has_p(low, tail(hit)) is None)))

# Tests whether a lowercase name is a struct, ADT or newtype the unit declares with no type parameters, so a bare
# mention of it in a type position is that declared type.
def xa_tparam_shadowed_p(low, stbl, isstypes):
    td = xa_lookup_tdecl_info(low, stbl, isstypes)
    return (al_bool((not (td is None))) and al_equal(nth(1, td), 0))

# `xa-all-tparams-has-p` for a type-name position: a generic declaration's header parameter is implicitly in scope
# outside its own header, but never over a declared nullary type of the same name (`(struct Foo ...)` next to
# `(struct (Box foo) ...)` keeps `Foo` meaning the struct); callers consult the enclosing header's own scope first.
def xa_all_tparams_type_p(low, stbl, isstypes):
    return (
        al_bool((xa_tparam_shadowed_p(low, stbl, isstypes) is None))
        if al_truthy(xa_all_tparams_has_p(low, stbl, isstypes))
        else None
    )

# Pushes type arguments onto an explicit validation worklist tagged with `intarg` context.
def xa_push_targs_tag(xs, tag, stk):
    if (xs is None):
        return stk
    else:
        return xa_push_targs_tag(tail(xs), tag, cons(cons(head(xs), tag), stk))

# Explicit-stack walk checking whether an expression contains an unquoted reference to `result`.
def xa_ret_mentions_result_loop(stk):
    if (stk is None):
        return None
    else:
        expr = head(stk)
        rem = tail(stk)
        if symbolp(expr):
            if al_equal(string_downcase(str(expr)), "result"):
                return True
            else:
                return xa_ret_mentions_result_loop(rem)
        elif pairp(expr):
            hd = head(expr)
            if (symbolp(hd) and
                (al_equal(string_downcase(str(hd)), "quote") or al_equal(str(hd), "__xa_vec_lit"))):
                return xa_ret_mentions_result_loop(rem)
            else:
                return xa_ret_mentions_result_loop(cons(head(expr), cons(tail(expr), rem)))
        else:
            return xa_ret_mentions_result_loop(rem)

# Detects whether a return-annotation subform mentions `result`, distinguishing refinement predicates from type args.
def xa_ret_mentions_result_p(expr):
    return xa_ret_mentions_result_loop([expr])

# Recognizes the list spelling of an effect type argument, `(!io !actors)`, so an effect-parameterized struct,
# ADT or alias takes several effects where a bare `!io` token supplies one; `(!vec i64)` stays a uniqueness
# annotation because its head is an FBIP base, not a capability or effect variable.
def xa_eff_list_targ_p(expr):
    return (
        (
            (xa_fn_eff_list_syntax_p(expr) if symbolp(head(expr)) else None)
            if al_truthy(xa_proper_list_p(expr))
            else None
        )
        if pairp(expr)
        else None
    )

# Explicit-stack predicate verifying syntactic well-formedness and arity of a gradual/generic type expression.
def xa_is_type_expr_loop(stk, stbl, isstypes, tpset, allow_alltp, strict):
    if (stk is None):
        return True
    else:
        expr = head(head(stk))
        intarg = tail(head(stk))
        rem = tail(stk)
        if ((intarg is None) and (al_truthy(xa_nt_ntu_p(expr)) or al_truthy(xa_nt_marker_p(expr)))):
            return xa_is_type_expr_loop(cons(cons(nth(1, expr), None), rem), stbl, isstypes, tpset, allow_alltp, strict)
        elif ((intarg is None) and al_truthy(xa_bor_type_p(expr))):
            return xa_is_type_expr_loop(cons(cons(xa_bor_erase(expr), None), rem), stbl, isstypes, tpset, allow_alltp, strict)
        elif symbolp(expr):
            s = string_downcase(str(expr))
            if ((al_len(s) > 1) and al_equal(al_at(s, 0), 33)):
                if (not (xa_eff_token_name(expr) is None)):
                    return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict)
                elif ((intarg is None) and al_truthy(xa_type_fbip_base_p(al_sub(s, 1, al_len(s))))):
                    return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict)
                else:
                    return None
            elif al_truthy(xa_prim_type_name_in_p(s, stbl, isstypes)):
                if (al_equal(s, "values") or
                    al_equal(s, "struct") or
                    al_equal(s, "data") or
                    al_equal(s, "type") or
                    al_equal(s, "module") or
                    al_equal(s, "import") or
                    al_equal(s, "t") or
                    al_equal(s, "nil") or
                    al_equal(s, "_") or
                    al_equal(s, "?") or
                    al_equal(s, "or") or
                    al_equal(s, "tuple")):
                    return None
                else:
                    return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict)
            elif ((not (tpset is None)) and (not (xa_sb_has_p(s, tpset) is None))):
                return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict)
            elif (al_truthy(allow_alltp) and al_truthy(xa_all_tparams_type_p(s, stbl, isstypes))):
                return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict)
            else:
                td = xa_lookup_tdecl_info(s, stbl, isstypes)
                if (td is None):
                    if (al_truthy(strict) or al_truthy(intarg)):
                        return None
                    else:
                        return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict)
                elif (nth(1, td) > 0):
                    return None
                else:
                    return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict)
        elif (pairp(expr) and al_truthy(xa_proper_list_p(expr)) and symbolp(head(expr))):
            s = string_downcase(str(head(expr)))
            args = tail(expr)
            argc = xa_list_len(args)
            td = xa_lookup_tdecl_info(s, stbl, isstypes)
            if al_truthy(xa_rec_type_p(expr)):
                if ((not (intarg is None)) and al_truthy(xa_rec_unique_p(expr))):
                    return None
                else:
                    return xa_is_type_expr_loop(xa_push_targs_tag(reverse(xa_rec_raw_field_types(expr)), True, rem), stbl, isstypes, tpset, allow_alltp, strict)
            elif al_truthy(xa_sym_type_quote_p(expr)):
                if (xa_sym_quote_expr_name(expr) is None):
                    return None
                else:
                    return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict)
            elif ((not (intarg is None)) and al_truthy(xa_eff_list_targ_p(expr))):
                return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict)
            elif ((not (td is None)) and (nth(1, td) > 0)):
                if al_equal(nth(1, td), argc):
                    return xa_is_type_expr_loop(xa_push_targs_tag(reverse(args), True, rem), stbl, isstypes, tpset, allow_alltp, strict)
                else:
                    return None
            elif (not (xa_vecn_parse(expr) is None)):
                pr = xa_vecn_parse(expr)
                if (xa_vecn_len_arg_ok_p(nth(2, pr), stbl, isstypes, tpset, allow_alltp) is None):
                    return None
                elif (al_equal(al_at(s, 0), 33) and (not (intarg is None))):
                    return None
                elif al_equal(nth(0, pr), "vec"):
                    return xa_is_type_expr_loop(cons(cons(nth(1, pr), True), rem), stbl, isstypes, tpset, allow_alltp, strict)
                else:
                    return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict)
            elif al_equal(s, "!vec"):
                if ((intarg is None) and al_equal(argc, 1)):
                    return xa_is_type_expr_loop(xa_push_targs_tag(reverse(args), True, rem), stbl, isstypes, tpset, allow_alltp, strict)
                else:
                    return None
            elif al_equal(s, "!map"):
                if ((intarg is None) and al_equal(argc, 2)):
                    return xa_is_type_expr_loop(xa_push_targs_tag(reverse(args), True, rem), stbl, isstypes, tpset, allow_alltp, strict)
                else:
                    return None
            elif al_truthy(xa_builtin_type_ctor_p(s)):
                if al_equal(s, "struct"):
                    if (al_equal(argc, 1) and symbolp(head(args))):
                        return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict)
                    else:
                        return None
                elif (al_equal(s, "vec") or
                    al_equal(s, "list") or
                    al_equal(s, "pvec") or
                    al_equal(s, "?") or
                    al_equal(s, "future") or
                    al_equal(s, "pid")):
                    if al_equal(argc, 1):
                        return xa_is_type_expr_loop(xa_push_targs_tag(reverse(args), True, rem), stbl, isstypes, tpset, allow_alltp, strict)
                    else:
                        return None
                elif al_equal(s, "or"):
                    nn = xa_or_nonnil_args(args, None)
                    if ((argc >= 2) and pairp(nn)):
                        return xa_is_type_expr_loop(xa_push_targs_tag(reverse(nn), True, rem), stbl, isstypes, tpset, allow_alltp, strict)
                    else:
                        return None
                elif (al_equal(s, "map") or al_equal(s, "pair")):
                    if al_equal(argc, 2):
                        return xa_is_type_expr_loop(xa_push_targs_tag(reverse(args), True, rem), stbl, isstypes, tpset, allow_alltp, strict)
                    else:
                        return None
                elif (al_equal(s, "values") or al_equal(s, "tuple")):
                    if (argc >= 1):
                        return xa_is_type_expr_loop(xa_push_targs_tag(reverse(args), True, rem), stbl, isstypes, tpset, allow_alltp, strict)
                    else:
                        return None
                elif ((al_equal(argc, 2) or (al_equal(argc, 3) and al_truthy(xa_fn_eff_syntax_p(nth(2, args))))) and
                    al_truthy(xa_proper_list_p(head(args)))):
                    return xa_is_type_expr_loop(xa_push_targs_tag(reverse(head(args)), True, cons(cons(nth(1, args), True), rem)), stbl, isstypes, tpset, allow_alltp, strict)
                else:
                    return None
            elif al_truthy((
                lambda aar:
                    (al_equal(aar, argc) if al_truthy(aar) else None)
            )(xa_mac_assoc_arity(s, stbl, isstypes))):
                return xa_is_type_expr_loop(xa_push_targs_tag(reverse(args), True, rem), stbl, isstypes, tpset, allow_alltp, strict)
            else:
                return None
        else:
            return None

# Validates a type expression, leaving a field provisional only in isolated XIF discovery.
def xa_norm_type_validate_loop(stk, stbl, isstypes, tpset, allow_alltp):
    return xa_norm_type_validate_core(stk, stbl, isstypes, tpset, allow_alltp, (
        al_bool((isstypes is None)) and
        al_bool((not (xa_avl_get("__xif_partial_fields", stbl) is None)))
    ), None)

# Explicit-stack validation; returns nil if a Phase-1 field refers to any unresolved external type argument. A nested
# `(values ...)` is rejected except in a `(fn (A ...) R)` return slot (tagged `'fnret`); it is only a return type.
def xa_norm_type_validate_core(stk, stbl, isstypes, tpset, allow_alltp, partial, pending):
    if (stk is None):
        return al_bool((pending is None))
    else:
        expr = head(head(stk))
        intarg = tail(head(stk))
        rem = tail(stk)
        if ((expr is None) or al_equal(expr, 0) or al_equal(expr, 1)):
            if al_truthy(intarg):
                raise RuntimeError(("Type error: invalid type argument " + str(expr)))
            else:
                return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
        elif stringp(expr):
            if al_truthy(intarg):
                raise RuntimeError(("Type error: invalid type argument " + expr))
            else:
                return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
        elif symbolp(expr):
            s = string_downcase(str(expr))
            if al_truthy(xa_bor_head_p(s)):
                _bb = (raise_err(xa_bor_pos_msg()) if al_truthy(intarg) else xa_bor_base(expr))
                return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
            elif ((al_len(s) > 0) and al_equal(al_at(s, 0), 33)):
                if (not (xa_eff_token_name(expr) is None)):
                    return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
                elif al_truthy(intarg):
                    raise RuntimeError("Type error: uniqueness annotation ! is only allowed at top level")
                else:
                    _ub = xa_type_unique_base(s)
                    return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
            elif al_truthy(xa_prim_type_name_in_p(s, stbl, isstypes)):
                if al_equal(s, "?"):
                    raise RuntimeError("Type error: Type ? expects 1 type argument, got 0")
                elif al_equal(s, "or"):
                    raise RuntimeError("Type error: Type or expects at least 2 type arguments, got 0")
                elif al_equal(s, "tuple"):
                    raise RuntimeError("Type error: tuple expects at least 1 type argument")
                elif ((intarg is None) and al_equal(s, "values")):
                    raise RuntimeError("Type error: invalid type expression values")
                elif (al_equal(s, "values") or
                    al_equal(s, "struct") or
                    al_equal(s, "data") or
                    al_equal(s, "type") or
                    al_equal(s, "module") or
                    al_equal(s, "import") or
                    al_equal(s, "_")):
                    raise RuntimeError((("Type error: invalid type argument " if al_truthy(intarg) else "Type error: invalid type ") + s))
                elif (al_truthy(intarg) and (al_equal(s, "t") or al_equal(s, "nil"))):
                    raise RuntimeError(("Type error: invalid type argument " + s))
                else:
                    return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
            elif (((not (tpset is None)) and (not (xa_sb_has_p(s, tpset) is None))) or
                (al_truthy(allow_alltp) and al_truthy(xa_all_tparams_type_p(s, stbl, isstypes)))):
                return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
            else:
                td = xa_lookup_tdecl_info(s, stbl, isstypes)
                if ((not (td is None)) and (nth(1, td) > 0)):
                    raise RuntimeError(("Type error: Type " + (s + (" expects " + (str(nth(1, td)) + ((" type argument" if al_equal(nth(1, td), 1) else " type arguments") + ", got 0"))))))
                elif ((td is None) and al_truthy(intarg) and al_truthy(xa_numeric_type_name_p(s))):
                    return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
                elif ((td is None) and al_truthy(intarg)):
                    if al_truthy(partial):
                        return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, True)
                    else:
                        raise RuntimeError(("Type error: unknown type argument " + s))
                else:
                    return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
        elif (pairp(expr) and al_truthy(xa_proper_list_p(expr)) and symbolp(head(expr))):
            return xa_norm_type_validate_app(expr, intarg, rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
        else:
            raise RuntimeError(("Type error: invalid type expression " + str(expr)))

# Pair arm of `xa-norm-type-validate-core`: validates one parameterized application `(head args ...)` (records,
# singleton quotes, length-indexed vectors, unique containers, declared generics and builtin constructors) and
# continues the worklist. Split out so the core walker stays under the function size cap.
def xa_norm_type_validate_app(expr, intarg, rem, stbl, isstypes, tpset, allow_alltp, partial, pending):
    hs = string_downcase(str(head(expr)))
    args = tail(expr)
    td = xa_lookup_tdecl_info(hs, stbl, isstypes)
    got = xa_list_len(args)
    if al_equal(hs, "__xa_ntbase"):
        return xa_norm_type_validate_core(cons(cons(head(args), None), rem), stbl, isstypes, tpset, allow_alltp, partial, pending)
    elif (al_truthy(intarg) and al_truthy(xa_str_in(hs, "__xa_ntu", "__xa_ntb"))):
        raise RuntimeError((
    xa_bor_pos_msg()
    if al_equal(hs, "__xa_ntb")
    else "Type error: uniqueness annotation ! is only allowed at top level"
))
    elif al_truthy(xa_str_in(hs, "__xa_ntu", "__xa_ntb")):
        return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
    elif al_truthy(xa_bor_type_p(expr)):
        _bb = (raise_err(xa_bor_pos_msg()) if al_truthy(intarg) else xa_bor_base(expr))
        return xa_norm_type_validate_core(cons(cons(xa_bor_erase(expr), None), rem), stbl, isstypes, tpset, allow_alltp, partial, pending)
    elif al_truthy(xa_rec_type_p(expr)):
        return xa_norm_type_validate_rec(expr, intarg, rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
    elif al_truthy(xa_sym_type_quote_p(expr)):
        _qn = xa_sym_type_quote_name(expr)
        return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
    elif (not (xa_vecn_parse(expr) is None)):
        pr = xa_vecn_parse(expr)
        _n = xa_vecn_norm_len(pr, expr, stbl, isstypes, tpset, allow_alltp)
        if (al_equal(al_at(hs, 0), 33) and (not (intarg is None))):
            raise RuntimeError("Type error: uniqueness annotation ! is only allowed at top level")
        elif al_equal(nth(0, pr), "vec"):
            return xa_norm_type_validate_core(cons(cons(nth(1, pr), True), rem), stbl, isstypes, tpset, allow_alltp, partial, pending)
        else:
            return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
    elif ((al_len(hs) > 0) and al_equal(al_at(hs, 0), 33)):
        if ((not (intarg is None)) and al_truthy(xa_eff_list_targ_p(expr))):
            return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
        elif al_truthy(intarg):
            raise RuntimeError("Type error: uniqueness annotation ! is only allowed at top level")
        else:
            _ub = xa_type_unique_base(expr)
            return xa_norm_type_validate_core(xa_push_targs_tag(reverse(args), True, rem), stbl, isstypes, tpset, allow_alltp, partial, pending)
    elif ((not (td is None)) and (nth(1, td) > 0)):
        want = nth(1, td)
        if (not al_equal(want, got)):
            raise RuntimeError(("Type error: Type " + (hs + (" expects " + (str(want) + ((" type argument, got " if al_equal(want, 1) else " type arguments, got ") + str(got)))))))
        else:
            return xa_norm_type_validate_core(xa_push_targs_tag(reverse(args), True, rem), stbl, isstypes, tpset, allow_alltp, partial, pending)
    elif al_truthy(xa_builtin_type_ctor_p(hs)):
        if al_equal(hs, "struct"):
            if ((not al_equal(got, 1)) or (symbolp(head(args)) is None)):
                raise RuntimeError("Type error: invalid struct type specifier")
            else:
                return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
        elif (al_equal(hs, "vec") or
            al_equal(hs, "list") or
            al_equal(hs, "pvec") or
            al_equal(hs, "?") or
            al_equal(hs, "future") or
            al_equal(hs, "pid")):
            if (not al_equal(got, 1)):
                raise RuntimeError(("Type error: Type " + (hs + (" expects 1 type argument, got " + str(got)))))
            else:
                return xa_norm_type_validate_core(xa_push_targs_tag(reverse(args), True, rem), stbl, isstypes, tpset, allow_alltp, partial, pending)
        elif al_equal(hs, "or"):
            nn = xa_or_nonnil_args(args, None)
            if (got < 2):
                raise RuntimeError(("Type error: Type or expects at least 2 type arguments, got " + str(got)))
            elif (nn is None):
                raise RuntimeError("Type error: union type or cannot contain only nil")
            else:
                return xa_norm_type_validate_core(xa_push_targs_tag(reverse(nn), True, rem), stbl, isstypes, tpset, allow_alltp, partial, pending)
        elif (al_equal(hs, "map") or al_equal(hs, "pair")):
            if (not al_equal(got, 2)):
                raise RuntimeError(("Type error: Type " + (hs + (" expects 2 type arguments, got " + str(got)))))
            else:
                return xa_norm_type_validate_core(xa_push_targs_tag(reverse(args), True, rem), stbl, isstypes, tpset, allow_alltp, partial, pending)
        elif al_equal(hs, "values"):
            if (got < 1):
                raise RuntimeError("Type error: Type values expects at least 1 type argument, got 0")
            elif (al_truthy(intarg) and (not al_eq(intarg, sym("fnret")))):
                raise RuntimeError(("Type error: (values ...) is only allowed as a return type, got " + format_sexp(expr)))
            else:
                return xa_norm_type_validate_core(xa_push_targs_tag(reverse(args), True, rem), stbl, isstypes, tpset, allow_alltp, partial, pending)
        elif al_equal(hs, "tuple"):
            if (got < 1):
                raise RuntimeError("Type error: tuple expects at least 1 type argument")
            else:
                return xa_norm_type_validate_core(xa_push_targs_tag(reverse(args), True, rem), stbl, isstypes, tpset, allow_alltp, partial, pending)
        elif al_equal(hs, "fn"):
            if (((not al_equal(got, 2)) and (not al_equal(got, 3))) or (xa_proper_list_p(head(args)) is None)):
                raise RuntimeError("Type error: invalid fn type specifier")
            else:
                _eff = (xa_parse_fn_type_eff(nth(2, args), None, None) if al_equal(got, 3) else None)
                return xa_norm_type_validate_core(xa_push_targs_tag(reverse(head(args)), True, cons(cons(nth(1, args), sym("fnret")), rem)), stbl, isstypes, tpset, allow_alltp, partial, pending)
        else:
            raise RuntimeError(("Type error: invalid type expression " + str(expr)))
    elif (td is None):
        aar = xa_mac_assoc_arity(hs, stbl, isstypes)
        if (not (aar is None)):
            if (not al_equal(aar, got)):
                raise RuntimeError(("Type error: associated type " + (hs + (" expects " + (str(aar) + ((" type argument, got " if al_equal(aar, 1) else " type arguments, got ") + str(got)))))))
            else:
                return xa_norm_type_validate_core(xa_push_targs_tag(reverse(args), True, rem), stbl, isstypes, tpset, allow_alltp, partial, pending)
        elif al_truthy(xa_prim_type_name_p(hs)):
            raise RuntimeError(("Type error: Type " + (hs + (" expects 0 type arguments, got " + str(got)))))
        elif al_truthy(partial):
            return xa_norm_type_validate_core(xa_push_targs_tag(reverse(args), True, rem), stbl, isstypes, tpset, allow_alltp, partial, True)
        else:
            raise RuntimeError(("Type error: unknown parameterized type " + hs))
    else:
        want = nth(1, td)
        if (not al_equal(want, got)):
            raise RuntimeError(("Type error: Type " + (hs + (" expects " + (str(want) + ((" type argument, got " if al_equal(want, 1) else " type arguments, got ") + str(got)))))))
        else:
            return xa_norm_type_validate_core(xa_push_targs_tag(reverse(args), True, rem), stbl, isstypes, tpset, allow_alltp, partial, pending)

# Record arm of `xa-norm-type-validate-app`: parses the field grammar (keys, duplicates, `&open` placement),
# rejects `!record` below the top level and an undeclared row variable, and queues every field type as a type
# argument.
def xa_norm_type_validate_rec(expr, intarg, rem, stbl, isstypes, tpset, allow_alltp, partial, pending):
    pr = xa_rec_parse(expr)
    rv = xa_rec_p_row(pr)
    _l = xa_vlin_check_record_fields(xa_rec_raw_field_types(expr))
    if ((not (intarg is None)) and al_truthy(xa_rec_unique_p(expr))):
        raise RuntimeError("Type error: uniqueness annotation ! is only allowed at top level")
    elif ((not (rv is None)) and
        (not (stbl is None)) and
        ((xa_sb_has_p(rv, tpset) if (not (tpset is None)) else None) is None) and
        ((xa_all_tparams_has_p(rv, stbl, isstypes) if al_truthy(allow_alltp) else None) is None)):
        raise RuntimeError(("Type error: row variable " + (rv + " is not declared in the header")))
    else:
        return xa_norm_type_validate_core(xa_push_targs_tag(reverse(xa_rec_raw_field_types(expr)), True, rem), stbl, isstypes, tpset, allow_alltp, partial, pending)

# Validates a surface type expression against declared types and normalizes it to internal gradual-type form.
def xa_norm_type_val_in(typ, stbl, isstypes, tpset, allow_alltp):
    _v = xa_norm_type_validate_loop([cons(typ, None)], stbl, isstypes, tpset, allow_alltp)
    return xa_norm_type_in(typ, stbl, isstypes, tpset, allow_alltp)

# Peels one or more `(? ...)` nullable wrappers and normalizes the inner type to its runtime guard code.
def xa_norm_opt_type_in(inner, stbl, isstypes, tpset, allow_alltp):
    if (pairp(inner) and
        symbolp(head(inner)) and
        al_equal(string_downcase(str(head(inner))), "?") and
        pairp(tail(inner))):
        return xa_norm_opt_type_in(nth(1, inner), stbl, isstypes, tpset, allow_alltp)
    else:
        c = xa_norm_type_in(inner, stbl, isstypes, tpset, allow_alltp)
        if (al_equal(c, 0) or al_equal(c, "bool") or al_equal(c, "list")):
            return c
        elif al_equal(c, 1):
            return "opt:i64"
        elif (stringp(c) and (al_len(c) >= 4) and al_equal(al_sub(c, 0, 4), "opt:")):
            return c
        elif stringp(c):
            return ("opt:" + c)
        elif (pairp(c) and al_eq(head(c), sym("opt"))):
            return c
        elif al_truthy(xa_norm_or_desc_p(c)):
            return cons(sym("opt"), c)
        else:
            return 0

# Tests whether a normalized runtime type descriptor is the closed-union form `(or m1 m2 ...)`
# (or the flow-narrowed `(or-inf m1 m2 ...)` variant the mono pass builds on false branches).
def xa_norm_or_desc_p(c):
    return (pairp(c) and (al_eq(head(c), sym("or")) or al_eq(head(c), sym("or-inf"))))

# Tests whether a normalized runtime type descriptor carries no runtime information (`any`-like), so a
# union containing it degrades to the unguarded `0` descriptor.
def xa_norm_or_trivial_p(c):
    return (al_equal(c, 0) or (al_equal(c, "any") or al_equal(c, "bool")))

# Tail-recursive membership test deduplicating normalized union members by structural equality.
def xa_norm_desc_member_p(c, xs):
    if (xs is None):
        return None
    elif al_equal(head(xs), c):
        return True
    else:
        return xa_norm_desc_member_p(c, tail(xs))

# Prepends one normalized member to a union accumulator `(reversed-members . nullable-flag)`, flattening
# nested `(or ...)` / `(opt ...)` descriptors, hoisting `"opt:<inner>"` nullability, and skipping duplicates.
def xa_norm_or_add(c, acc):
    if al_truthy(xa_norm_or_desc_p(c)):
        return xa_norm_or_add_list(tail(c), acc)
    elif (pairp(c) and al_eq(head(c), sym("opt"))):
        return xa_norm_or_add(tail(c), cons(head(acc), True))
    elif (stringp(c) and al_truthy(xa_typ_is_opt_p(c))):
        return xa_norm_or_add(xa_typ_opt_inner(c), cons(head(acc), True))
    elif al_truthy(xa_norm_desc_member_p(c, head(acc))):
        return acc
    else:
        return cons(cons(c, head(acc)), tail(acc))

# Folds a member list into a deduplicated union accumulator.
def xa_norm_or_add_list(ms, acc):
    if (ms is None):
        return acc
    else:
        return xa_norm_or_add_list(tail(ms), xa_norm_or_add(head(ms), acc))

# Finalizes normalized union members into a runtime descriptor, keeping the legacy `"opt:<inner>"` string
# form for a single nullable member so existing guard emitters stay unchanged.
def xa_norm_or_fin(rs, optp):
    if (rs is None):
        return 0
    elif ((tail(rs) is None) and (optp is None)):
        return head(rs)
    elif (tail(rs) is None):
        m = head(rs)
        if al_equal(m, 1):
            return "opt:i64"
        elif stringp(m):
            return ("opt:" + m)
        else:
            return cons(sym("opt"), m)
    elif al_truthy(optp):
        return cons(sym("opt"), cons(sym("or"), rs))
    else:
        return cons(sym("or"), rs)

# Normalizes `(or T1 T2 ...)` to its runtime descriptor: `0` when any member is trivial (`any`/`bool`),
# otherwise the deduplicated, nullability-hoisted `(or ...)` / `(opt or ...)` descriptor (a `nil` member
# only marks the union nullable).
def xa_norm_or_members(ms, stbl, isstypes, tpset, allow_alltp, acc):
    if (ms is None):
        return xa_norm_or_fin(reverse(head(acc)), tail(acc))
    elif (head(ms) is None):
        return xa_norm_or_members(tail(ms), stbl, isstypes, tpset, allow_alltp, cons(head(acc), True))
    else:
        c = xa_norm_type_in(head(ms), stbl, isstypes, tpset, allow_alltp)
        if al_truthy(xa_norm_or_trivial_p(c)):
            return 0
        else:
            return xa_norm_or_members(tail(ms), stbl, isstypes, tpset, allow_alltp, xa_norm_or_add(c, acc))

# Normalizes a closed union type expression's member list to one runtime descriptor, rejecting a repeated
# singleton symbol member first so an unreachable arm never reaches `case` exhaustiveness.
def xa_norm_or_type_in(ms, stbl, isstypes, tpset, allow_alltp):
    _d = xa_sym_chk_union_dups(ms)
    return xa_norm_or_members(ms, stbl, isstypes, tpset, allow_alltp, cons(None, None))

# Tests whether a raw type is a bare symbol naming one of the enclosing header's own type parameters, which a
# same-named newtype must not capture inside that header's scope.
def xa_norm_own_tparam_p(typ, tpset):
    return (
        symbolp(typ) and
        (
            al_bool((not (typ is None))) and
            (
                al_bool((not (tpset is None))) and
                al_bool((not (xa_sb_has_p(string_downcase(str(typ)), tpset) is None)))
            )
        )
    )

# Normalizes a type annotation to internal representation (`0`=any, `1`=i64, or canonical string), erasing type vars.
def xa_norm_type_in(typ, stbl, isstypes, tpset, allow_alltp):
    resolved = (
        True
        if (stbl is None)
        else xa_norm_type_validate_loop([cons(typ, None)], stbl, isstypes, tpset, allow_alltp)
    )
    if ((resolved is None) or (typ is None)):
        return 0
    elif (al_equal(typ, 0) or al_equal(typ, 1)):
        return typ
    elif al_truthy(xa_nt_marker_p(typ)):
        return xa_norm_type_in(nth(1, typ), stbl, isstypes, tpset, allow_alltp)
    elif (al_truthy(xa_nt_ntu_p(typ)) or al_truthy(xa_nt_ntb_p(typ))):
        return xa_norm_type_in(nth(1, typ), stbl, isstypes, tpset, allow_alltp)
    elif ((not (xa_nt_code_of_raw(typ, stbl) is None)) and (xa_norm_own_tparam_p(typ, tpset) is None)):
        return xa_nt_norm_code(typ, stbl)
    elif al_truthy(xa_bor_type_p(typ)):
        return xa_norm_type_in(xa_bor_erase(typ), stbl, isstypes, tpset, allow_alltp)
    elif (not (xa_vecn_parse(typ) is None)):
        pr = xa_vecn_parse(typ)
        return xa_vecn_desc(nth(0, pr), xa_vecn_norm_len(pr, typ, stbl, isstypes, tpset, allow_alltp))
    elif al_truthy(xa_rec_type_p(typ)):
        _l = xa_vlin_check_record_fields(xa_rec_raw_field_types(typ))
        return xa_rec_code(typ, [stbl, isstypes, tpset, allow_alltp])
    elif al_truthy(xa_type_is_unique_p(typ)):
        return xa_type_unique_base(typ)
    elif stringp(typ):
        if al_equal(typ, "any"):
            return 0
        elif (al_equal(typ, "i64") or al_equal(typ, "fixnum")):
            return 1
        elif al_equal(typ, "int"):
            return "int"
        elif (al_equal(typ, "num") or al_equal(typ, "number")):
            return "num"
        else:
            return typ
    elif symbolp(typ):
        s = string_downcase(str(typ))
        if (((not (tpset is None)) and (not (xa_sb_has_p(s, tpset) is None))) or
            (al_truthy(allow_alltp) and al_truthy(xa_all_tparams_type_p(s, stbl, isstypes)))):
            return 0
        elif (al_truthy(xa_num_prim_name_p(s)) and
            ((not (xa_lookup_tdecl_info(s, stbl, isstypes) is None)) or al_truthy(xa_tdecl_any_p(s, stbl)))):
            return ("struct:" + s)
        else:
            return xa_norm_sym_type(s)
    elif (pairp(typ) and symbolp(head(typ))):
        hs = string_downcase(str(head(typ)))
        td = xa_lookup_tdecl_info(hs, stbl, isstypes)
        if al_truthy(xa_sym_type_quote_p(typ)):
            return xa_sym_type_quote_norm(typ)
        elif ((not (td is None)) and (nth(1, td) > 0)):
            return ("struct:" + hs)
        elif al_equal(hs, "vec"):
            return "vec"
        elif al_equal(hs, "list"):
            return "list"
        elif al_equal(hs, "pvec"):
            return "pvec"
        elif al_equal(hs, "map"):
            return "map"
        elif al_equal(hs, "pair"):
            return "pair"
        elif al_equal(hs, "values"):
            return 0
        elif al_equal(hs, "fn"):
            return "fn"
        elif al_equal(hs, "future"):
            return "future"
        elif al_equal(hs, "pid"):
            return "pid"
        elif al_equal(hs, "or"):
            return xa_norm_or_type_in(tail(typ), stbl, isstypes, tpset, allow_alltp)
        elif al_equal(hs, "tuple"):
            return ("tup:" + str(xa_list_len(tail(typ))))
        elif al_equal(hs, "?"):
            return xa_norm_opt_type_in(nth(1, typ), stbl, isstypes, tpset, allow_alltp)
        elif (al_equal(hs, "struct") and pairp(tail(typ)) and symbolp(nth(1, typ))):
            return ("struct:" + string_downcase(str(nth(1, typ))))
        else:
            return ("struct:" + hs)
    else:
        return 0

# Maps a lowercased atomic type symbol to `0` (`any`), `1` (`i64`), a primitive tag, or `"struct:<name>"`.
def xa_norm_sym_type(s):
    if (al_equal(s, "any") or al_equal(s, "t") or al_equal(s, "nil")):
        return 0
    elif (al_equal(s, "i64") or al_equal(s, "fixnum")):
        return 1
    elif al_equal(s, "int"):
        return "int"
    elif (al_equal(s, "num") or al_equal(s, "number")):
        return "num"
    elif (al_equal(s, "f64") or al_equal(s, "float")):
        return "f64"
    elif (al_equal(s, "bool") or al_equal(s, "boolean")):
        return "bool"
    elif (al_equal(s, "str") or al_equal(s, "string")):
        return "str"
    elif (al_equal(s, "sym") or al_equal(s, "symbol")):
        return "sym"
    elif al_equal(s, "slice"):
        return "slice"
    elif al_equal(s, "strbuf"):
        return "strbuf"
    elif al_equal(s, "ext-bytes"):
        return "ext-bytes"
    elif al_equal(s, "mut-bytes"):
        return "mut-bytes"
    elif (al_equal(s, "f64-vec") or
        al_equal(s, "i64-vec") or
        al_equal(s, "f32-vec") or
        al_equal(s, "i32-vec") or
        al_equal(s, "u8-vec")):
        return s
    elif (al_equal(s, "vec") or al_equal(s, "vector")):
        return "vec"
    elif al_equal(s, "pvec"):
        return "pvec"
    elif al_equal(s, "map"):
        return "map"
    elif al_equal(s, "pid"):
        return "pid"
    elif al_equal(s, "pair"):
        return "pair"
    elif al_equal(s, "list"):
        return "list"
    elif (al_equal(s, "fn") or al_equal(s, "function")):
        return "fn"
    elif al_equal(s, "future"):
        return "future"
    else:
        return ("struct:" + s)

# Formats an internal gradual-type tag (`0`, `1`, string, or `(or ...)` / `(opt ...)` descriptor) back into a displayable name for error messages.
def xa_typ_name(typ):
    if al_equal(typ, 0):
        return "any"
    elif al_equal(typ, 1):
        return "i64"
    elif al_equal(typ, "i64b"):
        return "int"
    elif al_truthy(xa_nt_code_p(typ)):
        return xa_nt_code_name(typ)
    elif stringp(typ):
        if al_truthy(xa_sym_lit_p(typ)):
            return xa_sym_disp(typ)
        else:
            return typ
    elif pairp(typ):
        return xa_typ_desc_name(typ)
    else:
        return "any"

# Formats a compound runtime type descriptor (`(or m ...)`, `(or-inf m ...)`, `(opt . inner)`) for diagnostics.
def xa_typ_desc_name(typ):
    if (al_eq(head(typ), sym("or")) or al_eq(head(typ), sym("or-inf"))):
        return ("(or" + (xa_typ_name_join(tail(typ), "") + ")"))
    elif al_eq(head(typ), sym("opt")):
        return ("(? " + (xa_typ_name(tail(typ)) + ")"))
    else:
        return "any"

# Appends space-separated displayable names of every union member onto `acc`.
def xa_typ_name_join(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_typ_name_join(tail(xs), (acc + (" " + xa_typ_name(head(xs)))))

# Tests whether an internal gradual type represents a user-defined struct or ADT (`"struct:..."`).
def xa_typ_is_struct_p(tp):
    return (stringp(tp) and (al_bool((al_len(tp) >= 7)) and al_equal(al_sub(tp, 0, 7), "struct:")))

# Tests whether an internal gradual type represents a nullable wrapper (`"opt:..."`).
def xa_typ_is_opt_p(tp):
    return (stringp(tp) and (al_bool((al_len(tp) >= 4)) and al_equal(al_sub(tp, 0, 4), "opt:")))

# Unwraps an `"opt:..."` internal gradual type to its underlying non-nullable code (`"opt:i64"` -> `1`).
def xa_typ_opt_inner(tp):
    s = al_sub(tp, 4, al_len(tp))
    if al_equal(s, "i64"):
        return 1
    else:
        return s

# Tests whether an internal gradual type represents a fixed-arity tuple (`"tup:..."`).
def xa_typ_is_tup_p(tp):
    return (stringp(tp) and (al_bool((al_len(tp) >= 4)) and al_equal(al_sub(tp, 0, 4), "tup:")))

# Exact-integer and numeric widening of the mono pass's descriptors: `i64 <: int <: num` and `f64 <: num`
# hold one way only; signed 62..64-bit integer literals (`"i64b"`) widen to `i64`, `int`, and `num` (matching
# the `allowbig` codegen path) without matching non-numeric types or nominal newtypes.
def xa_typ_num_widen_ok_p(t1, t2):
    if al_equal(t2, "num"):
        return (
            al_equal(t1, 1) or
            (al_equal(t1, "i64b") or (al_equal(t1, "int") or (al_equal(t1, "f64") or al_equal(t1, "num"))))
        )
    elif al_equal(t2, "int"):
        return (al_equal(t1, 1) or (al_equal(t1, "i64b") or al_equal(t1, "int")))
    elif al_equal(t2, 1):
        return al_equal(t1, "i64b")
    else:
        return None

# Gradual type compatibility predicate for non-optional base types: `any` matches all, structs/tuples match `vec`, and `list`/`pair` interoperate.
def xa_typ_compat_core_p(t1, t2):
    if (al_equal(t1, 0) or al_equal(t2, 0)):
        return True
    elif al_equal(t1, t2):
        return True
    elif al_truthy(xa_typ_num_widen_ok_p(t1, t2)):
        return True
    elif al_truthy(xa_sym_widen_ok_p(t1, t2)):
        return True
    elif (al_truthy(xa_typ_rec_code_p(t1)) or al_truthy(xa_typ_rec_code_p(t2))):
        return (xa_typ_map_like_p(t2) if al_truthy(xa_typ_map_like_p(t1)) else None)
    elif (al_truthy(xa_typ_is_vecn_p(t1)) or al_truthy(xa_typ_is_vecn_p(t2))):
        return xa_typ_vecn_compat_p(t1, t2)
    elif (al_truthy(xa_typ_is_struct_p(t1)) and al_equal(t2, "vec")):
        return True
    elif (al_truthy(xa_typ_is_tup_p(t1)) and al_equal(t2, "vec")):
        return True
    elif (al_equal(t1, "vec") and al_truthy(xa_typ_is_tup_p(t2))):
        return True
    else:
        return (
            (al_equal(t1, "list") and al_equal(t2, "pair")) or
            (al_equal(t1, "pair") and al_equal(t2, "list"))
        )

# Coarse gradual type compatibility predicate for the legacy mono pass: enforces `"nil"` vs non-nullable
# types while unwrapping `opt:` so flow-sensitive narrowing is enforced by `xa-gtyp-check-mod-lim`. Closed-union
# descriptors stay permissive here (one matching member suffices); `xa-gtyp-check-mod-lim` applies the precise rule.
def xa_typ_compat_p(t1, t2):
    if (al_equal(t1, 0) or al_equal(t2, 0)):
        return True
    elif (al_equal(t1, "nil") and al_truthy(xa_norm_or_desc_p(t2))):
        return xa_typ_nil_ok_some_p(tail(t2))
    elif al_truthy(xa_norm_or_desc_p(t2)):
        return xa_typ_compat_into_some_p(tail(t2), t1)
    elif al_truthy(xa_norm_or_desc_p(t1)):
        return xa_typ_compat_some_p(tail(t1), t2)
    elif (pairp(t2) and al_eq(head(t2), sym("opt"))):
        return (True if al_equal(t1, "nil") else xa_typ_compat_p(t1, tail(t2)))
    elif (pairp(t1) and al_eq(head(t1), sym("opt"))):
        return xa_typ_compat_p(tail(t1), t2)
    elif al_equal(t1, "nil"):
        return (
            True
            if al_equal(t2, "nil")
            else (True if al_equal(t2, "bool") else (True if al_equal(t2, "list") else xa_typ_is_opt_p(t2)))
        )
    elif al_equal(t2, "nil"):
        return None
    elif al_equal(t1, t2):
        return True
    elif (al_truthy(xa_typ_is_opt_p(t1)) or al_truthy(xa_typ_is_opt_p(t2))):
        return xa_typ_compat_core_p((xa_typ_opt_inner(t1) if al_truthy(xa_typ_is_opt_p(t1)) else t1), (xa_typ_opt_inner(t2) if al_truthy(xa_typ_is_opt_p(t2)) else t2))
    else:
        return xa_typ_compat_core_p(t1, t2)

# Looks up a struct's `(field-count . field-types)` entry in `stypes`, adding `"struct:"` prefix if bare.
def xa_typ_struct_rec(sname, mod):
    tt = xa_cmod_typtbl(mod)
    if (tt is None):
        return None
    else:
        st = head(tail(tt))
        if (st is None):
            return None
        else:
            hit = xa_sb_get_val(sname, st)
            if (not (hit is None)):
                return hit
            elif ((al_len(sname) >= 7) and al_equal(al_sub(sname, 0, 7), "struct:")):
                return None
            else:
                return xa_sb_get_val(("struct:" + string_downcase(sname)), st)

# Looks up an ADT's metadata entry in `stypes`, normalizing bare or `"struct:"` keys to `"data:<name>"`.
def xa_typ_data_rec(dname, mod):
    tt = xa_cmod_typtbl(mod)
    if (tt is None):
        return None
    else:
        st = head(tail(tt))
        if (st is None):
            return None
        else:
            low = string_downcase(dname)
            key = (low if ((al_len(low) >= 5) and al_equal(al_sub(low, 0, 5), "data:")) else (("data:" + al_sub(low, 7, al_len(low))) if ((al_len(low) >= 7) and al_equal(al_sub(low, 0, 7), "struct:")) else ("data:" + low)))
            return xa_sb_get_val(key, st)

# Returns a struct's field count from `stypes`, or nil for unknown or negative-tagged ADT records.
def xa_typ_struct_nf(sname, mod):
    rec = xa_typ_struct_rec(sname, mod)
    if (rec is None):
        return None
    elif (head(rec) < 0):
        return None
    else:
        return head(rec)

# Verifies a struct has 1–6 fields and all are `f64`, qualifying it for unboxed raw-f64 layout.
def xa_typ_all_f64_fields_loop(ftypes, cnt):
    if (ftypes is None):
        return (al_bool((cnt > 0)) and al_bool((cnt <= 6)))
    elif (al_equal(head(ftypes), "f64") or
        (al_truthy(xa_nt_code_p(head(ftypes))) and al_equal(xa_nt_code_cls(head(ftypes)), "f"))):
        if (cnt >= 6):
            return None
        else:
            return xa_typ_all_f64_fields_loop(tail(ftypes), (cnt + 1))
    else:
        return None

# Tests whether a field-type list qualifies for unboxed raw-f64 struct representation (1–6 `f64` fields).
def xa_typ_all_f64_fields_p(ftypes):
    return xa_typ_all_f64_fields_loop(ftypes, 0)

# Checks `" ?typmeta:"` in `stypes` to see if a struct/ADT is generic (generic types stay boxed).
def xa_typ_stypes_generic_p(sname, stypes):
    if ((stringp(sname) is None) or (stypes is None)):
        return None
    else:
        base = (
            al_sub(sname, 7, al_len(sname))
            if ((al_len(sname) >= 7) and al_equal(al_sub(sname, 0, 7), "struct:"))
            else string_downcase(sname)
        )
        hit = xa_sb_get_val((" ?typmeta:" + base), stypes)
        return (al_bool((not (hit is None))) and al_bool((head(hit) > 0)))

# Reports whether a named struct/ADT in the module is parameterized, blocking raw unboxed struct lowering.
def xa_typ_struct_generic_p(sname, mod):
    tt = xa_cmod_typtbl(mod)
    if (tt is None):
        return None
    else:
        return xa_typ_stypes_generic_p(sname, head(tail(tt)))

# Reports whether a non-generic struct uses the unboxed raw-f64 struct representation.
def xa_typ_struct_all_f64_p(st, mod):
    if ((stringp(st) is None) or al_truthy(xa_typ_struct_generic_p(st, mod))):
        return None
    else:
        rec = xa_typ_struct_rec(st, mod)
        if (rec is None):
            return None
        elif (head(rec) < 0):
            return None
        else:
            return xa_typ_all_f64_fields_p(tail(rec))

# Verifies a struct has 1–6 fields and all are `i64`, qualifying it for unboxed raw-i64 layout.
def xa_typ_all_i64_fields_loop(ftypes, cnt):
    if (ftypes is None):
        return (al_bool((cnt > 0)) and al_bool((cnt <= 6)))
    elif (al_equal(head(ftypes), 1) or
        al_equal(head(ftypes), "i64") or
        (al_truthy(xa_nt_code_p(head(ftypes))) and al_equal(xa_nt_code_cls(head(ftypes)), "i"))):
        if (cnt >= 6):
            return None
        else:
            return xa_typ_all_i64_fields_loop(tail(ftypes), (cnt + 1))
    else:
        return None

# Tests whether a field-type list qualifies for unboxed raw-i64 struct representation (1–6 `i64` fields).
def xa_typ_all_i64_fields_p(ftypes):
    return xa_typ_all_i64_fields_loop(ftypes, 0)

# Reports whether a non-generic struct uses the unboxed raw-i64 struct representation.
def xa_typ_struct_all_i64_p(st, mod):
    if ((stringp(st) is None) or al_truthy(xa_typ_struct_generic_p(st, mod))):
        return None
    else:
        rec = xa_typ_struct_rec(st, mod)
        if (rec is None):
            return None
        elif (head(rec) < 0):
            return None
        else:
            return xa_typ_all_i64_fields_p(tail(rec))

# Builtin gradual-type return table partition for tagged-fixnum (`1`) returning primitives by arity.
def xa_typ_builtin_ret_fix(hname, argc):
    if al_equal(argc, 0):
        if (al_equal(hname, "ffi-null-ptr") or al_equal(hname, "sys-wall-seconds")):
            return 1
        else:
            return 0
    elif al_equal(argc, 1):
        if al_truthy(xa_str_in(hname, "fx-", "string-length", "char-code", "length", "vec-len", "len", "map-len", "pvec-len", "slice-len", "f64-vec-len", "i64-vec-len", "f32-vec-len", "i32-vec-len", "u8-vec-len", "u8-vec-sum", "strbuf-len", "ffi-alloc-buf", "ffi-secret-alloc", "ffi-handle-new", "ffi-handle-poison", "ffi-handle-free", "ffi-handle-valid-p", "ext-bytes-len", "mut-bytes-len", "i64-popcnt", "i64-ctz", "i64-clz")):
            return 1
        else:
            return 0
    elif al_equal(argc, 2):
        if (al_truthy(xa_word_pure2_p(hname)) or
            al_truthy(xa_str_in(hname, "fx-", "fx+", "fx*", "fx/", "fxmod", "fxand", "fxor", "fxxor", "fxshl", "fxshr", "char-code-at", "byte", "bytes-skip-ws", "bytes-scan-atom", "bytes-find-html-special", "slice-ref", "i32-vec-ref", "u8-vec-ref", "i64-vec-count-distinct-sel", "ffi-ptr-add", "ffi-read-i64", "ffi-read-i64-fx", "ffi-read-i32", "ffi-read-u32", "ffi-read-u32-be", "ffi-read-u8", "ffi-zeroize!", "ffi-handle-set", "ffi-handle-put", "ext-bytes-u8-at", "ext-bytes-u16-at", "ext-bytes-u32-at", "mut-bytes-u8-at", "mut-bytes-u16-at", "mut-bytes-u32-at"))):
            return 1
        else:
            return 0
    elif al_equal(argc, 3):
        if al_truthy(xa_str_in(hname, "string-find", "bytes-find-byte", "bytes-crc32c", "u8-vec-find", "ffi-write-bytes", "adler32-combine", "bytes-find-json-special", "bytes-skip-json-ws", "ffi-find-json-special", "ffi-skip-json-ws", "sys-fd-read-ptr", "sys-fd-read-exact-ptr", "sys-fd-write-ptr", "ffi-memcpy", "ffi-memset", "ffi-write-f64-vec", "ffi-write-i64-vec")):
            return 1
        else:
            return 0
    elif al_equal(argc, 4):
        if al_truthy(xa_str_in(hname, "bytes-find-byte-in", "sys-fd-write-bytes", "crc32c-u8-vec", "crc32c-str", "crc32-ieee-u8-vec", "crc32-ieee-str", "adler32-update", "ffi-write-leb128", "ffi-write-zigzag", "ffi-write-i64-dec", "ext-bytes-crc32c", "ext-bytes-cmp-str-range")):
            return 1
        else:
            return 0
    elif (al_equal(argc, 5) and
        al_truthy(xa_str_in(hname, "ffi-copy-at", "ffi-parse-i64-to", "ffi-parse-f64-to", "ffi-read-leb128-to", "ffi-read-zigzag-to", "ffi-read-zigzag-array", "ffi-write-zigzag-from", "ffi-write-zigzag-array"))):
        return 1
    elif (al_equal(argc, 6) and al_equal(hname, "ffi-scan-copy-json-str")):
        return 1
    else:
        return 0

# Builtin gradual-type return table partition for boolean (`"bool"`) predicates and comparisons by arity.
def xa_typ_builtin_ret_bool(hname, argc):
    if (al_equal(argc, 3) and
        al_truthy(xa_str_in(hname, "bytes-span-eq", "ffi-span-eq", "ext-bytes-eq-str-at"))):
        return "bool"
    elif (al_equal(argc, 5) and al_truthy(xa_str_in(hname, "ffi-memeq", "ext-bytes-f32-certify-slab"))):
        return "bool"
    elif al_equal(argc, 1):
        if al_truthy(xa_str_in(hname, "null", "not", "pairp", "numberp", "integerp", "fixnump", "stringp", "symbolp", "vecp", "pvecp", "mapp", "pidp", "slicep", "f64p", "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp", "strbufp", "ext-bytes-p", "mut-bytes-p", "functionp", "futurep", "unix-close", "ffi-ptr-null?", "shm-ring-close", "secret-slot-live-p")):
            return "bool"
        else:
            return 0
    elif al_equal(argc, 2):
        if al_truthy(xa_str_in(hname, "eq", "equal", "map-has", "has", "slice-eq", "ext-bytes-eq", "unix-write", "fx<", "fx>", "fx<=", "fx>=", "fx=", "f64<", "f64>", "f64=", "<", ">", "<=", ">=", "=")):
            return "bool"
        else:
            return 0
    elif (al_equal(argc, 5) and al_equal(hname, "u8-vec-eq-range")):
        return "bool"
    else:
        return 0

# Builtin gradual-type return table partition for string (`"str"`) primitives by arity.
def xa_typ_builtin_ret_str(hname, argc):
    if al_truthy(xa_str_in(hname, "string-append", "cat")):
        return "str"
    elif al_equal(argc, 1):
        if al_truthy(xa_str_in(hname, "string-downcase", "number-to-string", "sha256", "symbol-to-string", "slice-to-string", "f64->str", "bytes-concat", "str", "mmap-file", "strbuf-to-str")):
            return "str"
        else:
            return 0
    elif al_equal(argc, 2):
        if al_truthy(xa_str_in(hname, "hmac-sha256", "string-ref", "ffi-read-str")):
            return "str"
        else:
            return 0
    elif al_equal(argc, 3):
        if al_truthy(xa_str_in(hname, "substring", "sub", "bytes-from-tvec", "ext-bytes-to-str")):
            return "str"
        else:
            return 0
    else:
        return 0

# Infers the gradual return type of a builtin call at a given arity across scalar, typed-vec, map, slice, and pid ops.
def xa_typ_builtin_ret(hname, argc):
    fx = xa_typ_builtin_ret_fix(hname, argc)
    if (not al_equal(fx, 0)):
        return fx
    else:
        bl = xa_typ_builtin_ret_bool(hname, argc)
        if (not al_equal(bl, 0)):
            return bl
        else:
            sr = xa_typ_builtin_ret_str(hname, argc)
            if (not al_equal(sr, 0)):
                return sr
            elif (al_equal(argc, 2) and
                al_truthy(xa_str_in(hname, "ffi-read-u64-be", "ext-bytes-i64-at", "ext-bytes-u64-at", "mut-bytes-i64-at"))):
                return "int"
            elif ((al_equal(argc, 1) and al_truthy(xa_str_in(hname, "ext-bytes-from-str", "ffi-ext-bytes-wrap"))) or
                (al_equal(argc, 3) and al_equal(hname, "ext-bytes-slice"))):
                return "ext-bytes"
            elif ((al_equal(argc, 3) and
                    al_truthy(xa_str_in(hname, "mut-bytes-set-u8!", "mut-bytes-set-u16!", "mut-bytes-set-u32!", "mut-bytes-set-i64!"))) or
                (al_equal(argc, 4) and al_equal(hname, "mut-bytes-fill!")) or
                (al_equal(argc, 5) and al_equal(hname, "mut-bytes-copy-from!")) or
                (al_equal(argc, 6) and al_equal(hname, "mut-bytes-swizzle4!")) or
                (al_equal(argc, 9) and
                    al_truthy(xa_str_in(hname, "mut-bytes-color-conv!", "mut-bytes-png-unfilter-row!", "mut-bytes-yuv420-to-rgba!")))):
                return "mut-bytes"
            elif ((al_equal(argc, 1) and al_truthy(xa_str_in(hname, "strbuf-new", "strbuf-clear!"))) or
                al_truthy(xa_strbuf_update_p(hname, argc))):
                return "strbuf"
            elif ((al_equal(argc, 1) and
                    al_truthy(xa_str_in(hname, "f64", "f64sqrt", "f64-floor", "f64-ceil", "f64-trunc", "f64-vec-sum", "f32-vec-sum"))) or
                (al_equal(argc, 2) and
                    al_truthy(xa_str_in(hname, "f64+", "f64-", "f64*", "f64/", "f64-vec-ref", "f64-vec-dot", "f32-vec-ref", "f32-vec-dot", "ffi-read-f64", "ffi-read-f32"))) or
                (al_equal(argc, 3) and al_truthy(xa_str_in(hname, "ffi-f64-dot-ptr", "f64-vec-dot-sel"))) or
                (al_equal(argc, 4) and
                    al_truthy(xa_str_in(hname, "f64-vec-mask-dot", "ext-bytes-f32-dot-at", "ext-bytes-f32-l2-at"))) or
                (al_equal(argc, 5) and al_equal(hname, "f32-vec-dot-at"))):
                return "f64"
            elif ((al_equal(argc, 1) and al_equal(hname, "f64-vec-from-list")) or
                (al_equal(argc, 2) and
                    al_truthy(xa_str_in(hname, "f64-vec-add", "f64-vec-mul", "f64-vec-scale"))) or
                (al_equal(argc, 2) and al_equal(hname, "ffi-read-f64-vec")) or
                (al_equal(argc, 3) and
                    al_truthy(xa_str_in(hname, "f64-vec-axpy", "f64-vec-set", "f64-vec-mul-add1", "ffi-read-f64-vec-into!", "fd-mmap-read-f64-vec", "bytes-to-f64-vec"))) or
                (al_equal(argc, 5) and al_equal(hname, "f64-vec-scatter-add")) or
                (al_equal(argc, 8) and al_equal(hname, "f32-vec-dot-batch")) or
                (al_equal(argc, 9) and al_equal(hname, "ext-bytes-f32-dot-batch")) or
                (al_equal(argc, 7) and al_truthy(xa_str_in(hname, "f32-vec-dot-rows", "f64-beam-merge"))) or
                (al_equal(argc, 10) and al_truthy(xa_str_in(hname, "f32-beam-step", "f32-beam-search"))) or
                (al_equal(argc, 6) and al_truthy(xa_str_in(hname, "u8-vec-hamming-rows", "u8-vec-adc-rows"))) or
                (al_equal(argc, 4) and
                    al_truthy(xa_str_in(hname, "f64-beam-reset", "ext-bytes-f32-beam-search"))) or
                (al_equal(argc, 2) and al_equal(hname, "f64-beam-pop")) or
                (al_equal(argc, 3) and al_equal(hname, "f64-beam-sort"))):
                return "f64-vec"
            elif ((al_equal(argc, 1) and al_equal(hname, "f32-vec-from-list")) or
                (al_equal(argc, 2) and
                    al_truthy(xa_str_in(hname, "f32-vec-make", "f32-vec-add", "f32-vec-scale"))) or
                (al_equal(argc, 3) and
                    al_truthy(xa_str_in(hname, "f32-vec-set", "fd-mmap-read-f32-vec", "bytes-to-f32-vec")))):
                return "f32-vec"
            elif ((al_equal(argc, 2) and al_equal(hname, "i64-vec-make")) or
                (al_equal(argc, 1) and al_equal(hname, "i64-vec-from-list")) or
                (al_equal(argc, 2) and al_equal(hname, "ffi-read-i64-vec")) or
                (al_equal(argc, 3) and
                    al_truthy(xa_str_in(hname, "i64-vec-set", "fd-mmap-read-i64-vec", "bytes-to-i64-vec"))) or
                (al_equal(argc, 4) and
                    al_truthy(xa_str_in(hname, "i32-vec-hist", "i64-vec-ntt", "i64-vec-pqmul", "i64-vec-ecc"))) or
                (al_equal(argc, 7) and al_equal(hname, "i64-vec-jpeg-fdct8x8"))):
                return "i64-vec"
            elif ((al_equal(argc, 1) and al_equal(hname, "i32-vec-from-list")) or
                (al_equal(argc, 2) and al_truthy(xa_str_in(hname, "i32-vec-make", "i32-vec-add"))) or
                (al_equal(argc, 3) and
                    al_truthy(xa_str_in(hname, "i32-vec-set", "fd-mmap-read-i32-vec", "bytes-to-i32-vec"))) or
                (al_equal(argc, 4) and al_equal(hname, "i32-vec-filter-sel")) or
                (al_equal(argc, 5) and
                    al_truthy(xa_str_in(hname, "i32-vec-filter-range", "f64-vec-filter-sel", "i32-vec-jpeg-idct8x8"))) or
                (al_equal(argc, 6) and al_equal(hname, "i32-vec-vp8l-xform")) or
                (al_equal(argc, 7) and
                    al_truthy(xa_str_in(hname, "i32-vec-pack-cond", "i32-vec-argon2-fill-block"))) or
                (al_equal(argc, 8) and al_equal(hname, "u8-vec-resample-h")) or
                (al_equal(argc, 10) and al_equal(hname, "f32-vec-rng-select"))):
                return "i32-vec"
            elif ((al_equal(argc, 1) and al_equal(hname, "u8-vec-from-list")) or
                (al_equal(argc, 2) and
                    al_truthy(xa_str_in(hname, "u8-vec-make", "ffi-read-bytes", "sys-fd-read-bytes"))) or
                (al_equal(argc, 3) and
                    al_truthy(xa_str_in(hname, "u8-vec-set", "u8-vec-set-u16", "u8-vec-set-u32", "u8-vec-set-u56", "fd-mmap-read-u8"))) or
                (al_equal(argc, 4) and al_equal(hname, "u8-vec-fill")) or
                (al_equal(argc, 5) and
                    al_truthy(xa_str_in(hname, "i32-vec-mask-range", "u8-vec-copy-str-2d", "u8-vec-copy"))) or
                (al_equal(argc, 6) and
                    al_truthy(xa_str_in(hname, "f64-vec-mask-filter", "u8-vec-lut256", "u8-vec-swizzle4", "u8-vec-vp8-lpf"))) or
                (al_equal(argc, 7) and al_truthy(xa_str_in(hname, "u8-vec-deinterleave", "u8-vec-interleave"))) or
                (al_equal(argc, 8) and
                    al_truthy(xa_str_in(hname, "u8-vec-blit-2d", "u8-vec-byte-op", "u8-vec-macc-u8", "u8-vec-resample-v16"))) or
                (al_equal(argc, 9) and al_equal(hname, "u8-vec-png-unfilter-row"))):
                return "u8-vec"
            elif (al_equal(argc, 2) and al_equal(hname, "ffi-read-cstr")):
                return "opt:str"
            elif (al_equal(argc, 1) and
                al_truthy(xa_str_in(hname, "string-to-symbol", "slice-to-symbol", "sym"))):
                return "sym"
            elif (al_equal(argc, 3) and al_equal(hname, "slice")):
                return "slice"
            elif ((al_equal(argc, 0) and al_equal(hname, "make-map")) or
                (al_equal(argc, 1) and al_equal(hname, "map-from-pairs")) or
                (al_equal(argc, 2) and al_truthy(xa_str_in(hname, "map-del", "del", "map-merge"))) or
                (al_equal(argc, 3) and al_equal(hname, "map-put"))):
                return "map"
            elif ((al_equal(argc, 0) and al_equal(hname, "pvec-empty")) or
                (al_equal(argc, 2) and al_equal(hname, "pvec-push")) or
                (al_equal(argc, 3) and al_equal(hname, "pvec-set"))):
                return "pvec"
            elif (al_truthy(xa_str_in(hname, "vec", "__xa_par_vec", "xa-jit-sandbox", "xa-jit-sandbox-stats", "xa-jit-sandbox-isolated")) or
                (al_equal(argc, 1) and al_equal(hname, "try-parse-lisp")) or
                (al_equal(argc, 2) and al_equal(hname, "pmap-vec")) or
                (al_equal(argc, 1) and al_equal(hname, "__xa_par_run")) or
                (al_equal(argc, 3) and al_equal(hname, "vec-set"))):
                return "vec"
            elif ((al_equal(argc, 0) and al_equal(hname, "self")) or
                (al_equal(argc, 2) and al_truthy(xa_str_in(hname, "spawn", "make-pid")))):
                return "pid"
            else:
                return xa_word_ret_type(hname, argc)

