# [Alien pure view (python) | 54 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Every capability, outside any `!dyn` region: the context of top-level code, `--call`, actors and jit units.
def xae_caps_all() -> int:
    return 767

# Bit marking a `!dyn` trust region, in which calls keep the `!dyn` function's capabilities.
def xae_caps_dyn_bit() -> int:
    return 256

# Mask of one capability name without its `!` (`io`=1, `fs-ro`=2, `fs-rw`=4, `fs`=6, `net`=8, `exec`=16, `actors`=32,
# `jit`=64, `try`=128, `dyn`=256, `ffi`=512 and the composites), or -1 for a name it does not know.
def xae_cap_name_mask(c: str) -> int:
    if al_equal(c, "io"):
        return 1
    elif al_equal(c, "fs-ro"):
        return 2
    elif al_equal(c, "fs-rw"):
        return 4
    elif al_equal(c, "fs"):
        return 6
    elif al_equal(c, "net"):
        return 8
    elif al_equal(c, "exec"):
        return 16
    elif al_equal(c, "actors"):
        return 32
    elif al_equal(c, "jit"):
        return 64
    elif al_equal(c, "try"):
        return 128
    elif al_equal(c, "dyn"):
        return 256
    elif al_equal(c, "ffi"):
        return 512
    elif al_equal(c, "io+ffi"):
        return 513
    elif al_equal(c, "io+fs-ro"):
        return 3
    elif al_equal(c, "io+fs-rw"):
        return 5
    elif al_equal(c, "pure"):
        return 0
    else:
        return -1

# Mask of one capability-clause symbol: a capability, or -1 for an effect variable, an unknown name or a non-symbol.
def xae_cap_sym_mask(x, effset) -> int:
    if (not (symbolp(x) and (not (x is None)) and al_truthy(xae_sym_bang_p(x)))):
        return -1
    else:
        s = string_downcase(str(x))
        if (s in effset):
            return -1
        else:
            return xae_cap_name_mask(al_sub(s, 1, al_len(s)))

# OR of the masks of a capability list, or -1 when any element is not a known capability.
def xae_cap_list_mask(xs, effset, acc: int) -> int:
    if (xs is None):
        return acc
    elif (not pairp(xs)):
        return -1
    else:
        m = xae_cap_sym_mask(head(xs), effset)
        if (m < 0):
            return -1
        else:
            return xae_cap_list_mask(tail(xs), effset, (acc | m))

# True when some parameter of a parameter list carries a type annotation.
def xae_caps_typed_params_p(ps) -> bool:
    if (not pairp(ps)):
        return None
    elif (pairp(head(ps)) and pairp(tail(head(ps)))):
        return True
    else:
        return xae_caps_typed_params_p(tail(ps))

# Capability mask of a capability clause (a `!cap` symbol or a list of them), or `typed`'s default when there is no
# clause: 0 (pure) for typed code, -1 (keep the caller's context) for wholly untyped code. A clause naming an effect
# variable or an unknown capability is -1.
def xae_caps_spec_mask(spec, effset, typed: bool) -> int:
    if (spec is None):
        if al_truthy(typed):
            return 0
        else:
            return -1
    elif symbolp(spec):
        return xae_cap_sym_mask(spec, effset)
    else:
        return xae_cap_list_mask(spec, effset, 0)

# Capability clause at the head of a definition tail (after any `-> RetType`), or nil.
def xae_caps_clause(after1):
    if (pairp(after1) and
        pairp(tail(after1)) and
        (al_truthy(xae_sym_bang_p(head(after1))) or
            (pairp(head(after1)) and al_truthy(xae_sym_bang_p(head(head(after1))))))):
        return head(after1)
    else:
        return None

# Subset of header effect variables `effset` that actually appear in capability clause list `xs`.
def xae_caps_spec_effset(xs, effset, acc):
    if (not pairp(xs)):
        return acc
    elif (symbolp(head(xs)) and (not (head(xs) is None))):
        s = string_downcase(str(head(xs)))
        return xae_caps_spec_effset(tail(xs), effset, (map_put(acc, s, True) if (s in effset) else acc))
    else:
        return xae_caps_spec_effset(tail(xs), effset, acc)

# Capability narrowing a `def` carries: its declared clause's mask, 0 (pure) for a typed or effect-polymorphic
# definition without one, -1 (keep the caller's context) for a wholly untyped definition without one (gradual code,
# which alien-eval runs without capability checks) or a clause naming an unknown capability. An effect-polymorphic
# header yields `#(concrete-mask effect-param-indices)` restricted to the effect variables actually named in `spec`.
def xae_caps_of_def(after1, effset, eps, typed: bool, params, wcons):
    spec = xae_caps_clause(after1)
    if (eps is None):
        return xae_caps_spec_mask(spec, {}, typed)
    elif (spec is None):
        return 0
    else:
        conc = xae_caps_concrete(spec, effset)
        slist = (spec if pairp(spec) else [spec])
        seff = xae_caps_spec_effset(slist, effset, {})
        idxs = xae_caps_eff_idxs(params, seff, 0, None)
        if (conc < 0):
            return -1
        elif al_truthy(xae_caps_unbound_var_p(slist, params, seff)):
            return [conc, idxs, xae_t18b_caps_wspec(wcons, params, seff, None)]
        elif (idxs is None):
            return conc
        else:
            return [conc, idxs]

# True when a clause names an effect variable no parameter annotation mentions: one a Wave-T18 `:where` constraint
# determines from the instance's effects (`(def (f a !e :where (Store a !e)) ...)`). The call then narrows to the
# clause's concrete capabilities plus the effects of the instances the constraints select for the arguments
# (`xae-t18b-caps-wspec-ub`), never to the caller's whole context.
def xae_caps_unbound_var_p(xs, params, effset) -> bool:
    if (not pairp(xs)):
        return None
    elif (symbolp(head(xs)) and
        (not (head(xs) is None)) and
        (string_downcase(str(head(xs))) in effset) and
        (not al_truthy(xae_caps_params_mention_p(params, string_downcase(str(head(xs))))))):
        return True
    else:
        return xae_caps_unbound_var_p(tail(xs), params, effset)

# True when some parameter annotation mentions the effect variable named `v`.
def xae_caps_params_mention_p(ps, v: str) -> bool:
    if (not pairp(ps)):
        return None
    elif (pairp(head(ps)) and
        pairp(tail(head(ps))) and
        al_truthy(xae_caps_mentions_p([head(tail(head(ps)))], map_put({}, v, True)))):
        return True
    else:
        return xae_caps_params_mention_p(tail(ps), v)

# OR of the concrete capabilities of a clause, skipping its effect variables, or -1 for an unknown capability.
def xae_caps_concrete(spec, effset) -> int:
    if (spec is None):
        return 0
    elif symbolp(spec):
        if (string_downcase(str(spec)) in effset):
            return 0
        else:
            return xae_cap_sym_mask(spec, effset)
    else:
        return xae_caps_concrete_list(spec, effset, 0)

# Worker of `xae-caps-concrete` over a clause list.
def xae_caps_concrete_list(xs, effset, acc: int) -> int:
    if (xs is None):
        return acc
    elif (not pairp(xs)):
        return -1
    elif (symbolp(head(xs)) and (not (head(xs) is None)) and (string_downcase(str(head(xs))) in effset)):
        return xae_caps_concrete_list(tail(xs), effset, acc)
    else:
        m = xae_cap_sym_mask(head(xs), effset)
        if (m < 0):
            return -1
        else:
            return xae_caps_concrete_list(tail(xs), effset, (acc | m))

# Indices of the parameters whose annotation mentions one of the header's effect variables.
def xae_caps_eff_idxs(ps, effset, i: int, acc):
    if (not pairp(ps)):
        return reverse(acc)
    elif (pairp(head(ps)) and
        pairp(tail(head(ps))) and
        al_truthy(xae_caps_mentions_p([head(tail(head(ps)))], effset))):
        return xae_caps_eff_idxs(tail(ps), effset, al_wrap((i + 1)), cons(i, acc))
    else:
        return xae_caps_eff_idxs(tail(ps), effset, al_wrap((i + 1)), acc)

# True when a type expression mentions a name of `effset`.
def xae_caps_mentions_p(stk, effset) -> bool:
    if (not pairp(stk)):
        return None
    elif symbolp(head(stk)):
        if ((not (head(stk) is None)) and (string_downcase(str(head(stk))) in effset)):
            return True
        else:
            return xae_caps_mentions_p(tail(stk), effset)
    elif pairp(head(stk)):
        return xae_caps_mentions_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), effset)
    else:
        return xae_caps_mentions_p(tail(stk), effset)

# Effective capabilities of a context: `!fs-rw` implies `!fs-ro`, as in the compiler's `xa-cap-allowed-p` and
# `xa-air-cap-allowed-p`.
def xae_caps_eff(ctx: int) -> int:
    if al_num_eq((ctx & 4), 0):
        return ctx
    else:
        return (ctx | 2)

# Context a call runs in: unchanged for a callee that does not narrow (-1) and inside a `!dyn` region (whose dynamic
# calls run with the `!dyn` function's own capabilities, the documented trust boundary), else the intersection of the
# caller's effective context with the callee's capabilities, marked as a `!dyn` region when the callee declares
# `!dyn`. A definition whose own body uses an undeclared capability is refused statically
# (`xae-t12c-chk-direct`), so a `!dyn` region only runs what reaches it through first-class values.
def xae_caps_narrow(ctx: int, c: int) -> int:
    if (c < 0):
        return ctx
    elif (not al_num_eq((ctx & xae_caps_dyn_bit()), 0)):
        return ctx
    elif (not al_num_eq((c & xae_caps_dyn_bit()), 0)):
        return ((xae_caps_eff(ctx) & c) | xae_caps_dyn_bit())
    else:
        return (xae_caps_eff(ctx) & c)

# True when a callee's capability narrowing `c` (an int, or an effect-polymorphic record) certainly keeps `ctx`.
def xae_caps_keeps_p(ctx: int, c) -> bool:
    return (al_bool((not vecp(c))) and al_bool(al_num_eq(xae_caps_narrow(ctx, c), ctx)))

# Narrowing of a call: an int stays itself; an effect-polymorphic record `#(concrete idxs)` becomes its concrete
# capabilities plus the effect upper bounds of the arguments at `idxs`, or -1 when one of them is unknown.
def xae_caps_resolve(c, arg_vals, genv) -> int:
    if (not vecp(c)):
        return c
    elif (al_len(c) > 2):
        u = xae_caps_resolve_idxs(al_at(c, 1), arg_vals, 0, genv, al_at(c, 0))
        if (u < 0):
            return (al_at(c, 0) | xae_t18b_caps_wspec_ub(al_at(c, 2), arg_vals, genv))
        else:
            return (u | xae_t18b_caps_wspec_ub(al_at(c, 2), arg_vals, genv))
    else:
        return xae_caps_resolve_idxs(al_at(c, 1), arg_vals, 0, genv, al_at(c, 0))

# Worker of `xae-caps-resolve` over the effect-parameter indices.
def xae_caps_resolve_idxs(idxs, args, i: int, genv, acc: int) -> int:
    if (idxs is None):
        return acc
    elif (not pairp(args)):
        return -1
    elif (i < head(idxs)):
        return xae_caps_resolve_idxs(idxs, tail(args), al_wrap((i + 1)), genv, acc)
    else:
        u = xae_caps_val_ub(head(args), genv)
        if (u < 0):
            return -1
        else:
            return xae_caps_resolve_idxs(tail(idxs), tail(args), al_wrap((i + 1)), genv, (acc | u))

# Upper bound on the capabilities calling a function value can use, or -1 when unknown: a builtin's table entry, 0
# for a constructor, a typed definition's declared capabilities, a lambda's direct effects (`xae-caps-lam-ub`).
def xae_caps_val_ub(v, genv) -> int:
    if (not al_truthy(functionp(v))):
        return -1
    else:
        desc = v()
        k = al_at(desc, 0)
        if al_eq(k, sym("xae-builtin")):
            return xae_caps_bi_ub(str(al_at(desc, 1)))
        elif al_eq(k, sym("xae-raw-ctor")):
            return 0
        elif (not al_eq(k, sym("xae-clo"))):
            return -1
        else:
            c = al_vec_get_or(desc, 13, -1)
            if vecp(c):
                return -1
            elif (c >= xae_caps_dyn_bit()):
                if al_num_eq((c & xae_caps_dyn_bit()), 0):
                    return c
                else:
                    return -1
            elif (c >= 0):
                return c
            elif al_equal(al_at(desc, 5), "<lambda>"):
                return xae_caps_lam_ub(desc, genv)
            else:
                return -1

# Capability mask a builtin's call needs, or -1 for `funcall` / `apply` (which run another function).
def xae_caps_bi_ub(nm: str) -> int:
    if (al_equal(nm, "funcall") or al_equal(nm, "apply")):
        return -1
    else:
        cn = xae_bi_cap_name(nm)
        if (cn is None):
            return 0
        else:
            return xae_cap_name_mask(cn)

# Upper bound on the capabilities a lambda's body uses directly, or -1 when it calls anything this scan cannot bound
# (a local or captured function, an unmodeled form) or is larger than the scan budget.
def xae_caps_lam_ub(desc, genv) -> int:
    return xae_caps_scan(xae_caps_push_forms(al_at(desc, 2), xae_caps_param_names(al_at(desc, 1), None), None), al_at(desc, 3), genv, 0, 0)

# Lowercase-insensitive names a parameter or binder list introduces.
def xae_caps_param_names(ps, acc):
    if (not pairp(ps)):
        return acc
    elif symbolp(head(ps)):
        return xae_caps_param_names(tail(ps), cons(head(ps), acc))
    elif (pairp(head(ps)) and symbolp(head(head(ps)))):
        return xae_caps_param_names(tail(ps), cons(head(head(ps)), acc))
    else:
        return xae_caps_param_names(tail(ps), acc)

# Pushes each form of a body as a `(form . locals)` scan item.
def xae_caps_push_forms(fs, locals, rem):
    if (not pairp(fs)):
        return rem
    else:
        return xae_caps_push_forms(tail(fs), locals, cons(cons(head(fs), locals), rem))

# True when `h` names a local of the scan or a binding of the closure's captured environment.
def xae_caps_local_p(h, locals, clenv) -> bool:
    return al_or(xae_memq(h, locals), lambda: al_bool((not (xae_lenv_find(h, clenv) is None))))

# Special forms the lambda scan reads through (their operands are expressions).
def xae_caps_plain_form_p(s: str) -> bool:
    return (
        al_equal(s, "if") or
        (
            al_equal(s, "progn") or
            (
                al_equal(s, "and") or
                (
                    al_equal(s, "or") or
                    (
                        al_equal(s, "values") or
                        (
                            al_equal(s, "with-arena") or
                            (
                                al_equal(s, "catch-return") or
                                (al_equal(s, "return-val") or (al_equal(s, "__xa_vec_lit") or al_equal(s, "future")))
                            )
                        )
                    )
                )
            )
        )
    )

# Worklist scan of a lambda body for `xae-caps-lam-ub` (budget 64 compound forms).
def xae_caps_scan(stk, clenv, genv, n: int, acc: int) -> int:
    if (not pairp(stk)):
        return acc
    elif (n > 64):
        return -1
    else:
        e = head(head(stk))
        locals = tail(head(stk))
        rem = tail(stk)
        if (not pairp(e)):
            return xae_caps_scan(rem, clenv, genv, n, acc)
        elif (not (symbolp(head(e)) and (not (head(e) is None)))):
            return -1
        elif al_truthy(xae_caps_local_p(head(e), locals, clenv)):
            return -1
        else:
            return xae_caps_scan_form(head(e), string_downcase(str(head(e))), e, locals, rem, clenv, genv, n, acc)

# One compound form of the lambda scan, by head.
def xae_caps_scan_form(h, s: str, e, locals, rem, clenv, genv, n: int, acc: int) -> int:
    if al_equal(s, "quote"):
        return xae_caps_scan(rem, clenv, genv, al_wrap((n + 1)), acc)
    elif al_truthy(xae_caps_plain_form_p(s)):
        return xae_caps_scan(xae_caps_push_forms(tail(e), locals, rem), clenv, genv, al_wrap((n + 1)), acc)
    elif al_equal(s, "cond"):
        return xae_caps_scan(xae_caps_push_clauses(tail(e), locals, rem), clenv, genv, al_wrap((n + 1)), acc)
    elif (al_equal(s, "lambda") and pairp(tail(e))):
        return xae_caps_scan(xae_caps_push_forms(xae_t12s_body(tail(tail(e))), xae_caps_param_names(head(tail(e)), locals), rem), clenv, genv, al_wrap((n + 1)), acc)
    elif (al_equal(s, "let") and pairp(tail(e))):
        l2 = xae_caps_param_names(head(tail(e)), locals)
        return xae_caps_scan(xae_caps_push_inits(head(tail(e)), locals, xae_caps_push_forms(tail(tail(e)), l2, rem)), clenv, genv, al_wrap((n + 1)), acc)
    elif (al_equal(s, "let*") and pairp(tail(e))):
        pr = xae_caps_push_letstar_inits(head(tail(e)), locals, rem)
        return xae_caps_scan(xae_caps_push_forms(tail(tail(e)), head(pr), tail(pr)), clenv, genv, al_wrap((n + 1)), acc)
    else:
        g = xae_genv_bindings(genv).get(h)
        u = (-1 if (g is None) else (xae_caps_callee_ub(head(tail(e)), locals, clenv, genv) if ((al_equal(s, "funcall") or al_equal(s, "apply")) and pairp(tail(e))) else xae_caps_val_ub_flat(g)))
        if (u < 0):
            return -1
        else:
            return xae_caps_scan(xae_caps_push_forms((tail(tail(e)) if (al_equal(s, "funcall") or al_equal(s, "apply")) else tail(e)), locals, rem), clenv, genv, al_wrap((n + 1)), (acc | u))

# Upper bound of a global function value without scanning further lambdas.
def xae_caps_val_ub_flat(g) -> int:
    if (al_truthy(functionp(g)) and
        al_eq(al_at(g(), 0), sym("xae-clo")) and
        (vecp(al_vec_get_or(g(), 13, -1)) or (al_vec_get_or(g(), 13, -1) < 0))):
        return -1
    else:
        return xae_caps_val_ub(g, None)

# Upper bound of the callee operand of `funcall` / `apply` in a lambda scan: a global function name, else unknown.
def xae_caps_callee_ub(f, locals, clenv, genv) -> int:
    if (symbolp(f) and (not (f is None)) and (not al_truthy(xae_caps_local_p(f, locals, clenv)))):
        g = xae_genv_bindings(genv).get(f)
        if (g is None):
            return -1
        else:
            return xae_caps_val_ub_flat(g)
    else:
        return -1

# Pushes the elements of every `cond` clause.
def xae_caps_push_clauses(cls, locals, rem):
    if (not pairp(cls)):
        return rem
    else:
        return xae_caps_push_clauses(tail(cls), locals, (xae_caps_push_forms(head(cls), locals, rem) if pairp(head(cls)) else rem))

# Pushes every binding initializer of a `let` binding list.
def xae_caps_push_inits(bnds, locals, rem):
    if (not pairp(bnds)):
        return rem
    else:
        return xae_caps_push_inits(tail(bnds), locals, (
            cons(cons(head(tail(head(bnds))), locals), rem)
            if (pairp(head(bnds)) and pairp(tail(head(bnds))))
            else rem
        ))

# Pushes `let*` binding initializers sequentially, each seeing only earlier bindings, returning `(final-locals . stk)`.
def xae_caps_push_letstar_inits(bnds, locals, rem):
    if (not pairp(bnds)):
        return cons(locals, rem)
    else:
        b = head(bnds)
        nrem = (cons(cons(head(tail(b)), locals), rem) if (pairp(b) and pairp(tail(b))) else rem)
        nl = xae_caps_param_names([b], locals)
        return xae_caps_push_letstar_inits(tail(bnds), nl, nrem)

# Capability a builtin requires, mirroring `xa-op-required-cap` in src/xa_comp_traits_prepass.aln (keep in sync), or
# nil for a pure builtin.
def xae_bi_cap_name(nm: str):
    if (al_len(nm) < 4):
        return None
    elif (al_equal(nm, "print") or
        al_equal(nm, "print-err") or
        al_equal(nm, "read-line") or
        al_equal(nm, "cli-args") or
        al_equal(nm, "sys-argv") or
        al_equal(nm, "sys-time-ns") or
        al_equal(nm, "sys-wall-seconds") or
        al_equal(nm, "write-stdout")):
        return "io"
    elif (al_equal(nm, "read-file") or
        al_equal(nm, "mmap-file") or
        al_equal(nm, "sys-stat") or
        al_equal(nm, "sys-readdir") or
        al_equal(nm, "sys-lstat") or
        al_equal(nm, "sys-readlink") or
        al_equal(nm, "sys-getcwd") or
        al_equal(nm, "sys-random-bytes")):
        return "fs-ro"
    elif (al_equal(nm, "write-file") or
        al_equal(nm, "append-file") or
        al_equal(nm, "bytes-write-file") or
        al_equal(nm, "sys-mkdir") or
        al_equal(nm, "sys-rename") or
        al_equal(nm, "sys-unlink") or
        al_equal(nm, "xa-write-elf-raw")):
        return "fs-rw"
    elif (al_equal(nm, "spawn") or
        al_equal(nm, "self") or
        al_equal(nm, "send") or
        al_equal(nm, "recv") or
        al_equal(nm, "recv-timeout") or
        al_equal(nm, "monitor") or
        al_equal(nm, "pmap")):
        return "actors"
    elif (al_equal(nm, "make-pid") or al_equal(nm, "node-listen") or al_equal(nm, "node-connect")):
        return "net"
    elif (al_equal(nm, "sys-exec") or
        al_equal(nm, "proc-spawn") or
        al_equal(nm, "proc-write") or
        al_equal(nm, "proc-read-line") or
        al_equal(nm, "proc-wait")):
        return "exec"
    elif al_equal(nm, "xa-try"):
        return "try"
    elif (al_equal(nm, "xa-jit-call") or
        al_equal(nm, "xa-jit-sandbox") or
        al_equal(nm, "xa-jit-sandbox-stats") or
        al_equal(nm, "xa-jit-sandbox-isolated")):
        return "jit"
    else:
        return xae_bi_cap_name_2(nm)

# Second half of `xae-bi-cap-name`: the prefix families (`ffi-`, `fd-`, `unix-`, `uring-`, `shm-ring-`) and the
# raw-fd builtins.
def xae_bi_cap_name_2(nm: str):
    if al_equal(nm, "sys-fd-read-bytes"):
        return "io+fs-ro"
    elif al_equal(nm, "sys-fd-write-bytes"):
        return "io+fs-rw"
    elif (al_equal(nm, "sys-fd-read-ptr") or
        al_equal(nm, "sys-fd-read-exact-ptr") or
        al_equal(nm, "sys-fd-write-ptr")):
        return "io+ffi"
    elif (al_truthy(xae_str_pfx_p(nm, "ffi-")) and
        (not al_equal(nm, "ffi-null-ptr")) and
        (not al_equal(nm, "ffi-ptr-null?")) and
        (not al_equal(nm, "ffi-callback"))):
        return "ffi"
    elif (al_equal(nm, "fd-pread") or
        al_equal(nm, "fd-pread-u8") or
        al_equal(nm, "fd-size") or
        al_truthy(xae_str_pfx_p(nm, "fd-mmap")) or
        al_equal(nm, "fd-munmap")):
        return "fs-ro"
    elif al_truthy(xae_str_pfx_p(nm, "fd-")):
        return "fs-rw"
    elif (al_truthy(xae_str_pfx_p(nm, "unix-")) or al_truthy(xae_str_pfx_p(nm, "shm-ring-"))):
        return "net"
    elif (al_equal(nm, "uring-batch-pwrite-sync") or al_equal(nm, "uring-ring-pwrite-sync")):
        return "fs-rw"
    elif al_truthy(xae_str_pfx_p(nm, "uring-")):
        return "fs-ro"
    else:
        return None

# True for a raw-fd byte builtin call on a literal stdio fd (0, 1 or 2), which needs only `io`, as the compiler's
# `xa-op-call-required-cap` reads it.
def xae_bi_stdio_call_p(nm: str, args) -> bool:
    return (
        (al_equal(nm, "sys-fd-read-bytes") or al_equal(nm, "sys-fd-write-bytes")) and
        (
            pairp(args) and
            (
                numberp(head(args)) and
                (
                    al_bool((not f64p(head(args)))) and
                    (al_bool((head(args) >= 0)) and al_bool((head(args) <= 2)))
                )
            )
        )
    )

# Raises the capability error when the running function's context does not allow builtin `bname`'s capability, so
# the effect never runs; returns t otherwise. Pure builtins and an unrestricted context pass at once; `!fs-rw`
# grants `!fs-ro` (`xae-caps-eff`).
def xae_caps_check(bname, args, genv):
    ctx = xae_caps_eff(xae_genv_caps(genv))
    if al_num_eq(ctx, xae_caps_all()):
        return True
    else:
        nm = str(bname)
        cn = ("io" if al_truthy(xae_bi_stdio_call_p(nm, args)) else xae_bi_cap_name(nm))
        m = (0 if (cn is None) else xae_cap_name_mask(cn))
        if ((m <= 0) or al_num_eq((ctx & m), m)):
            return True
        else:
            return xae_raise(("Capability error: " + nm + " requires !" + cn + ", which the running function does not declare (functions are pure by default; an effect" + " reached through a first-class value is charged to the function that runs it)"))

# Display of a capability clause as the compiler prints it (`!dyn`, `(!actors !try)`).
def xae_t12c_clause_disp(spec) -> str:
    return string_downcase(xae_format_sexp(spec))

# Raises the compiler's capability diagnostic for a definition whose own body needs capability `cn`.
def xae_t12c_fail(fname: str, cn: str, spec):
    return xae_raise(
        (
            ("Capability error in " + fname + ": requires !" + cn + " (functions are pure by default; annotate !" + cn + " if intended)")
            if (spec is None)
            else ("Capability error in " + fname + ": requires !" + cn + " not in " + xae_t12c_clause_disp(spec))
        )
    )

# First part of capability name `cn` (`io`, or the parts of a composite such as `io+fs-rw`) that effective mask
# `m` does not grant, or nil when it grants every part.
def xae_t12c_missing_part(cn: str, m: int):
    parts = xae_t12e_cap_parts(cn, 0, 0, None)
    return xae_t12c_missing_loop(parts, m)

# Worker of `xae-t12c-missing-part` over `!`-prefixed part names.
def xae_t12c_missing_loop(ps, m: int):
    if (not pairp(ps)):
        return None
    else:
        nm = al_sub(head(ps), 1, al_len(head(ps)))
        pm = xae_cap_name_mask(nm)
        if ((pm >= 0) and al_num_eq((m & pm), pm)):
            return xae_t12c_missing_loop(tail(ps), m)
        else:
            return nm

# Capability an unshadowed call head needs (with the stdio raw-fd rule), or nil.
def xae_t12c_head_cap(hn: str, args, shadow, cx):
    if ((hn in shadow) or
        (al_map_get_or(xae_t12s_cx_counts(cx), hn, 0) > 0) or
        (hn in xae_t12s_cx_sigs(cx))):
        return None
    elif al_truthy(xae_bi_stdio_call_p(hn, args)):
        return "io"
    elif ((al_equal(hn, "funcall") or al_equal(hn, "apply")) and
        pairp(args) and
        symbolp(head(args)) and
        (not (head(args) is None))):
        return xae_t12c_head_cap(string_downcase(str(head(args))), None, shadow, cx)
    else:
        return xae_bi_cap_name(hn)

# Scope extended with every name a binder list introduces.
def xae_t12c_shadow_binders(bs, shadow):
    if (not pairp(bs)):
        return shadow
    elif al_truthy(xae_t12s_nm(head(bs))):
        return xae_t12c_shadow_binders(tail(bs), map_put(shadow, xae_t12s_nm(head(bs)), True))
    elif pairp(head(bs)):
        return xae_t12c_shadow_binders(tail(bs), xae_t12s_bind_all_syms([head(head(bs))], shadow))
    else:
        return xae_t12c_shadow_binders(tail(bs), shadow)

# Pushes each form with scope `shadow` onto the direct-effect scan worklist.
def xae_t12c_push(fs, shadow, rem):
    if (not pairp(fs)):
        return rem
    else:
        return xae_t12c_push(tail(fs), shadow, cons(cons(head(fs), shadow), rem))

# Pushes the bodies of `case` / `match` clauses (never `case` keys); `pat` binds each clause's pattern symbols.
def xae_t12c_push_arms(cls, shadow, pat: bool, rem):
    if (not pairp(cls)):
        return rem
    else:
        return xae_t12c_push_arms(tail(cls), shadow, pat, (
            xae_t12c_push(tail(head(cls)), (xae_t12s_bind_all_syms([head(head(cls))], shadow) if al_truthy(pat) else shadow), rem)
            if pairp(head(cls))
            else rem
        ))

# Worklist scan of a definition body for the capabilities it needs directly (lambda bodies and `xa-try` thunks
# included, as the compiler charges them to the enclosing definition); calls the checker `k` on each one.
def xae_t12c_scan(stk, cx, fname: str, m: int, spec):
    if (not pairp(stk)):
        return True
    else:
        e = head(head(stk))
        sh = tail(head(stk))
        rem = tail(stk)
        hn = xae_t12s_hd(e)
        if (not pairp(e)):
            return xae_t12c_scan(rem, cx, fname, m, spec)
        elif (hn is None):
            return xae_t12c_scan(xae_t12c_push(e, sh, rem), cx, fname, m, spec)
        elif (hn in sh):
            return xae_t12c_scan(xae_t12c_push(tail(e), sh, rem), cx, fname, m, spec)
        else:
            return xae_t12c_scan(xae_t12c_step(hn, e, sh, rem, cx, fname, m, spec), cx, fname, m, spec)

# One form of `xae-t12c-scan`: returns the new worklist, raising on a capability the definition does not declare.
def xae_t12c_step(hn: str, e, sh, rem, cx, fname: str, m: int, spec):
    if (al_truthy(xae_t12s_opaque_p(hn)) or
        al_truthy(xae_t12s_def_head_p(hn)) or
        al_equal(hn, "requires") or
        al_equal(hn, "ensures") or
        al_equal(hn, "decreases")):
        return rem
    elif (al_equal(hn, "lambda") and pairp(tail(e))):
        return xae_t12c_push(xae_t12s_body(tail(tail(e))), xae_t12c_shadow_binders(head(tail(e)), sh), rem)
    elif ((al_equal(hn, "let") or al_equal(hn, "par-let")) and pairp(tail(e))):
        s2 = xae_t12c_shadow_binders(head(tail(e)), sh)
        return xae_t12c_push(tail(tail(e)), s2, xae_t12c_push(xae_t12c_inits(head(tail(e)), None), sh, rem))
    elif (al_equal(hn, "let*") and pairp(tail(e))):
        pr = xae_t12c_push_letstar_inits(head(tail(e)), sh, rem)
        return xae_t12c_push(tail(tail(e)), head(pr), tail(pr))
    elif ((al_equal(hn, "bind") or al_equal(hn, "mv-let")) and pairp(tail(e)) and pairp(tail(tail(e)))):
        return cons(
            cons(nth(2, e), sh),
            xae_t12c_push(tail(tail(tail(e))), xae_t12c_shadow_binders(head(tail(e)), sh), rem)
        )
    elif (al_equal(hn, "case") and pairp(tail(e))):
        return cons(cons(head(tail(e)), sh), xae_t12c_push_arms(tail(tail(e)), sh, None, rem))
    elif (al_equal(hn, "match") and pairp(tail(e))):
        return cons(cons(head(tail(e)), sh), xae_t12c_push_arms(tail(tail(e)), sh, True, rem))
    elif al_equal(hn, "recv-match"):
        return xae_t12c_push_arms(tail(e), sh, True, rem)
    else:
        cn = xae_t12c_head_cap(hn, tail(e), sh, cx)
        miss = (None if (cn is None) else xae_t12c_missing_part(cn, m))
        if (miss is None):
            return xae_t12c_push(tail(e), sh, rem)
        else:
            return xae_t12c_fail(fname, miss, spec)

# Initializer expressions of a binding list.
def xae_t12c_inits(bnds, acc):
    if (not pairp(bnds)):
        return acc
    else:
        return xae_t12c_inits(tail(bnds), (cons(head(tail(head(bnds))), acc) if (pairp(head(bnds)) and pairp(tail(head(bnds)))) else acc))

# Pushes `let*` initializers sequentially so each initializer sees only earlier binders, returning `(final-sh . stk)`.
def xae_t12c_push_letstar_inits(bnds, sh, rem):
    if (not pairp(bnds)):
        return cons(sh, rem)
    else:
        b = head(bnds)
        nrem = (cons(cons(head(tail(b)), sh), rem) if (pairp(b) and pairp(tail(b))) else rem)
        nsh = xae_t12c_shadow_binders([b], sh)
        return xae_t12c_push_letstar_inits(tail(bnds), nsh, nrem)

# Static check of one definition's own body: a typed or capability-annotated definition that directly uses an
# effectful builtin its clause does not grant (effect variables grant nothing concrete, `!dyn` grants no
# capability, `!fs-rw` grants `!fs-ro`) is refused with the compiler's diagnostic. Wholly untyped definitions
# without a clause (gradual code), names defined more than once and clauses naming unknown capabilities are skipped.
def xae_t12c_chk_def(fname: str, params, tail_2, effset, typed: bool, cx):
    rest = xae_t12s_body(tail_2)
    spec = xae_caps_clause(rest)
    conc = xae_caps_concrete(spec, effset)
    if (((spec is None) and (not al_truthy(typed))) or
        (conc < 0) or
        (al_map_get_or(xae_t12s_cx_counts(cx), string_downcase(fname), 0) > 1)):
        return True
    else:
        return xae_t12c_scan(xae_t12c_push((rest if (spec is None) else tail(rest)), xae_t12c_shadow_binders(params, {}), None), cx, fname, xae_caps_eff((conc & (xae_caps_all() ^ xae_caps_dyn_bit()))), spec)

# Static check of a concrete single-type `(impl (Trait Type) (def m ...) ...)`: each method's own body, named as
# the compiler names the lowered method (`__xat_impl_<trait>_<type>_<m>`).
def xae_t12c_chk_impl(args, cx):
    hdr = (head(args) if pairp(args) else None)
    if (pairp(hdr) and
        al_truthy(xae_t12s_nm(head(hdr))) and
        pairp(tail(hdr)) and
        al_truthy(xae_t12s_nm(head(tail(hdr)))) and
        (tail(tail(hdr)) is None)):
        return xae_t12c_chk_impl_defs(tail(args), ("__xat_impl_" + xae_t12s_nm(head(hdr)) + "_" + xae_t12s_nm(head(tail(hdr))) + "_"), cx)
    else:
        return True

# Checks every `def` member of an impl body.
def xae_t12c_chk_impl_defs(ds, pfx: str, cx):
    if (not pairp(ds)):
        return True
    else:
        d = head(ds)
        if (al_truthy(xae_t12s_def_head_p(xae_t12s_hd(d))) and
            pairp(tail(d)) and
            al_truthy(xae_t12s_nm(head(tail(d)))) and
            pairp(tail(tail(d)))):
            xae_t12c_chk_def((pfx + xae_t12s_nm(head(tail(d)))), nth(2, d), tail(tail(tail(d))), {}, True, cx)
        else:
            True
        return xae_t12c_chk_impl_defs(tail(ds), pfx, cx)

