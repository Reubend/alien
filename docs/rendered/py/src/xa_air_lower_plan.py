# [Alien pure view (python) | 160 fns, 0 structs | 0 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Finalize a lowered expression value for the current tail/multi-value context and invoke the
# continuation machine.
def xa_air_l_return(vres, in_tail, want_mv, kstk, st):
    fr = xa_air_l_finish_val(vres, in_tail, want_mv, st)
    return xa_air_l_cont(head(fr), kstk, tail(fr))

# Emit a `jump` to a control-flow join block, attaching `catch-result-count` when joining multi-value results.
def xa_air_l_jump_result(jblk, vals, vres, want_mv, st):
    jump = xa_air_l_jump_term(jblk, vals, st)
    if (want_mv <= 1):
        return jump
    else:
        return xa_air_mk_term(
            "jump",
            xa_air_term_args(jump),
            None,
            [["catch-result-count", xa_air_l_result_count(vres)]]
        )

# Open a control-flow join block with fresh result parameters (plus mutable threads) and continue with
# its merged value(s).
def xa_air_l_open_join_return(jblk, want_mv, in_tail, rem, st):
    vr = xa_air_l_fresh_vals_loop("mr_", want_mv, st, None)
    pnames = head(vr)
    jparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(pnames, None), None)
    st1 = xa_air_l_open_blk_mut(jblk, jparams, None, tail(vr))
    return xa_air_l_return((
        [sym("ok"), head(pnames)]
        if al_num_eq(want_mv, 1)
        else [sym("mv"), pnames, None, ["join", jblk]]
    ), in_tail, want_mv, rem, st1)

# Normalize an `(ok v)` or `(mv vs ...)` result to an exact list of `want-n` SSA variables, padding with
# `nil` or truncating.
def xa_air_l_res_to_vars(vres, want_n, st):
    vs = ([nth(1, vres)] if al_eq(head(vres), sym("ok")) else nth(1, vres))
    n = xa_list_len(vs)
    if al_num_eq(n, want_n):
        return cons(vs, st)
    elif (n < want_n):
        return xa_air_l_pad_vals_loop(vs, want_n, st, None)
    else:
        return cons(xa_air_l_take_n(vs, want_n, None), st)

# Check whether indirect closure calls may be marked `pure`: the per-function declared caps lack `!dyn`
# (bit 256) AND either the module-wide pure-clo flag is set or the capability checker already verified
# this module (pureclop = `'caps-verified`), so per-function declared caps are authoritative.
def xa_air_l_pure_clo_ok_p(st):
    return (
        al_bool((not (xa_air_l_st_pureclop(st) is None))) and
        al_bool(al_num_eq((xa_air_l_st_fncaps(st) & 256), 0))
    )

# Return `((pure t))` when closure calls are statically known pure, otherwise `nil`.
def xa_air_l_clo_call_attrs(st):
    if al_truthy(xa_air_l_pure_clo_ok_p(st)):
        return [["pure", True]]
    else:
        return None

# Recognize a `case` catch-all clause key (`t` or `else`).
def xa_air_l_is_case_default_p(hd):
    return (al_eq(hd, True) or (symbolp(hd) and al_equal(symbol_to_string(hd), "else")))

# Recognize an unshadowed `cond` default clause test (`t`, `else`, or `otherwise`).
def xa_air_l_is_cond_default_p(tst, env, fn_sigs):
    return al_or(
        (xa_air_l_kw_free_p("t", env, fn_sigs) if al_eq(tst, True) else None),
        lambda: al_or(
            (
                (xa_air_l_kw_free_p("else", env, fn_sigs) if al_equal(symbol_to_string(tst), "else") else None)
                if symbolp(tst)
                else None
            ),
            lambda: (
                (
                    xa_air_l_kw_free_p("otherwise", env, fn_sigs)
                    if al_equal(symbol_to_string(tst), "otherwise")
                    else None
                )
                if symbolp(tst)
                else None
            )
        )
    )

# Emit `n` nested `h.arena.exit` instructions along a local `return-val` exit, promoting surviving
# result values out of each arena.
def xa_air_l_unwind_arenas_loop(n, vars, st):
    if (n <= 0):
        return cons(vars, st)
    elif (vars is None):
        nr = xa_air_l_emit_nil(st)
        er = xa_air_l_emit1("ev", "val", "h.arena.exit", [[sym("var"), head(nr)]], tail(nr))
        return xa_air_l_unwind_arenas_loop(al_wrap((n - 1)), None, tail(er))
    else:
        er = xa_air_l_emit_mv("ev", xa_list_len(vars), "h.arena.exit", xa_air_l_map_vars(vars, None), None, st)
        return xa_air_l_unwind_arenas_loop(al_wrap((n - 1)), head(er), tail(er))

# Lower a sequential expression list (`progn`/body), discarding non-final results and forwarding tail/MV
# context to the last form.
def xa_air_l_eval_seq(exprs, env, in_tail, want_mv, kstk, st):
    if (exprs is None):
        nr = xa_air_l_emit_nil(st)
        return xa_air_l_return([sym("ok"), head(nr)], in_tail, want_mv, kstk, tail(nr))
    elif (tail(exprs) is None):
        return xa_air_l_eval(head(exprs), env, in_tail, want_mv, kstk, st)
    else:
        return xa_air_l_eval(
            head(exprs),
            env,
            None,
            1,
            cons([sym("seq"), tail(exprs), env, in_tail, want_mv], kstk),
            st
        )

# Check whether `args` of an `and` condition is the exact shadow-proof 61-bit fixnum guard pattern
# `((__xa_b_numberp x) (__xa_b_not (__xa_b_f64p x)) (__xa_b_>= x -2^60) (__xa_b_<= x 2^60-1))`, returning `x` or nil.
def xa_air_l_cond_fixnum_and_sym(args):
    if (not al_num_eq(xa_list_len(args), 4)):
        return None
    else:
        c0 = nth(0, args)
        if (not (pairp(c0) and
            al_truthy(xa_air_proper_list_p(c0)) and
            al_num_eq(xa_list_len(c0), 2) and
            al_truthy(xa_air_l_sym_eq(head(c0), "__xa_b_numberp")) and
            symbolp(nth(1, c0)) and
            (not (nth(1, c0) is None)) and
            (not al_eq(nth(1, c0), True)))):
            return None
        else:
            vs = nth(1, c0)
            c_nf = nth(1, args)
            c_lo = nth(2, args)
            c_hi = nth(3, args)
            if (pairp(c_nf) and
                al_truthy(xa_air_proper_list_p(c_nf)) and
                al_num_eq(xa_list_len(c_nf), 2) and
                al_truthy(xa_air_l_sym_eq(head(c_nf), "__xa_b_not")) and
                al_truthy((
                    lambda nf1:
                        (
                            (
                                (
                                    (al_eq(nth(1, nf1), vs) if al_truthy(xa_air_l_sym_eq(head(nf1), "__xa_b_f64p")) else None)
                                    if al_num_eq(xa_list_len(nf1), 2)
                                    else None
                                )
                                if al_truthy(xa_air_proper_list_p(nf1))
                                else None
                            )
                            if pairp(nf1)
                            else None
                        )
                )(nth(1, c_nf))) and
                pairp(c_lo) and
                al_truthy(xa_air_proper_list_p(c_lo)) and
                al_num_eq(xa_list_len(c_lo), 3) and
                al_truthy(xa_air_l_sym_eq(head(c_lo), "__xa_b_>=")) and
                al_eq(nth(1, c_lo), vs) and
                al_equal(nth(2, c_lo), -1152921504606846976) and
                pairp(c_hi) and
                al_truthy(xa_air_proper_list_p(c_hi)) and
                al_num_eq(xa_list_len(c_hi), 3) and
                al_truthy(xa_air_l_sym_eq(head(c_hi), "__xa_b_<=")) and
                al_eq(nth(1, c_hi), vs) and
                al_equal(nth(2, c_hi), 1152921504606846975)):
                return vs
            else:
                return None

# Return the immutable lexical variable name of symbol expression `e` when `allow` is true, else nil.
def xa_air_l_cond_ref_sym(allow, e, env):
    if (al_truthy(allow) and symbolp(e) and (not (e is None)) and (not al_eq(e, True))):
        sn = symbol_to_string(e)
        vh = xa_sb_get_val(sn, env)
        if stringp(vh):
            return sn
        else:
            return None
    else:
        return None

# Return the proven non-nil refinement kind of an elided `opt:<inner>` parameter named by symbol `e`, else nil.
def xa_air_l_known_opt_kind(e, env, st):
    fb = xa_air_l_st_fbip(st)
    if ((not pairp(fb)) or
        (not pairp(tail(fb))) or
        (not pairp(tail(tail(fb)))) or
        (not symbolp(e)) or
        (e is None) or
        al_eq(e, True)):
        return None
    else:
        km = nth(2, fb)
        vh = xa_sb_get_val(symbol_to_string(e), env)
        hit = (xa_sb_get_val(vh, km) if (stringp(vh) and (not (km is None))) else None)
        if (pairp(hit) and al_eq(head(hit), sym("opt"))):
            return tail(hit)
        else:
            return None

# Lower a boolean condition directly into control-flow branches; under `-g` at the condition's own source line.
def xa_air_l_eval_cond(test, env, true_blk, false_blk, allow_t, allow_f, kstk, st):
    if (xa_air_l_st_dbg(st) is None):
        return xa_air_l_eval_cond_at(test, env, true_blk, false_blk, allow_t, allow_f, kstk, st)
    else:
        return xa_dws_l_eval_cond(test, env, true_blk, false_blk, allow_t, allow_f, kstk, st)

# Lower a boolean condition directly into control-flow branches
# (`and`/`or`/`not`/`null`/comparisons/`h.is`/plain-vec/raw-struct) with type-refinement propagation.
def xa_air_l_eval_cond_at(test, env, true_blk, false_blk, allow_t, allow_f, kstk, st):
    if (not (pairp(test) and al_truthy(xa_air_proper_list_p(test)) and symbolp(head(test)))):
        okind = (xa_air_l_known_opt_kind(test, env, st) if al_truthy(allow_t) else None)
        rsym = (None if (okind is None) else xa_air_l_cond_ref_sym(allow_t, test, env))
        return xa_air_l_eval(
            test,
            env,
            None,
            1,
            cons([sym("cond-val"), true_blk, false_blk, env, rsym, okind], kstk),
            st
        )
    else:
        hn0 = symbol_to_string(head(test))
        is_alias = xa_bi_alias_p(hn0)
        hn = (xa_bi_name(hn0) if al_truthy(is_alias) else hn0)
        args = tail(test)
        fn_sigs = xa_air_l_st_fnsigs(st)
        if ((not al_truthy(is_alias)) and al_equal(hn, "and")):
            fx_sym = xa_air_l_cond_fixnum_and_sym(args)
            if (not (fx_sym is None)):
                ref_sym = xa_air_l_cond_ref_sym(allow_t, fx_sym, env)
                return xa_air_l_eval(
                    fx_sym,
                    env,
                    None,
                    1,
                    cons([sym("cond-is"), "fix", ref_sym, true_blk, false_blk, env], kstk),
                    st
                )
            elif (args is None):
                st1 = xa_air_l_close_blk(xa_air_l_jump_term(true_blk, None, st), st)
                return xa_air_l_cont([sym("cond-done"), None, True, None, env, env], kstk, st1)
            elif (tail(args) is None):
                return xa_air_l_eval_cond(head(args), env, true_blk, false_blk, allow_t, allow_f, kstk, st)
            else:
                br = xa_air_l_fresh_blk("and_", st)
                nxt = head(br)
                st1 = tail(br)
                return xa_air_l_eval_cond(head(args), env, nxt, false_blk, True, None, cons([sym("cond-and-next"), nxt, tail(args), env, true_blk, false_blk, allow_t, allow_f], kstk), st1)
        elif ((not al_truthy(is_alias)) and al_equal(hn, "or")):
            if (args is None):
                st1 = xa_air_l_close_blk(xa_air_l_jump_term(false_blk, None, st), st)
                return xa_air_l_cont([sym("cond-done"), None, None, True, env, env], kstk, st1)
            elif (tail(args) is None):
                return xa_air_l_eval_cond(head(args), env, true_blk, false_blk, allow_t, allow_f, kstk, st)
            else:
                br = xa_air_l_fresh_blk("or_", st)
                nxt = head(br)
                st1 = tail(br)
                return xa_air_l_eval_cond(head(args), env, true_blk, nxt, None, True, cons([sym("cond-or-next"), nxt, tail(args), env, true_blk, false_blk, allow_t, allow_f], kstk), st1)
        elif ((not al_truthy(is_alias)) and al_equal(hn, "progn")):
            return xa_air_l_eval_cond_body(args, env, true_blk, false_blk, allow_t, allow_f, None, kstk, st)
        elif ((not al_truthy(is_alias)) and
            (al_equal(hn, "let") or al_equal(hn, "let*")) and
            al_truthy(xa_air_l_cond_let_ok_p(al_equal(hn, "let*"), args, st))):
            return xa_air_l_eval_cond_let(al_equal(hn, "let*"), args, env, true_blk, false_blk, allow_t, allow_f, kstk, st)
        elif ((not al_truthy(is_alias)) and
            al_equal(hn, "__xa_plain_vec_p") and
            al_num_eq(xa_list_len(args), 1)):
            a0 = head(args)
            ref_sym = xa_air_l_cond_ref_sym(allow_t, a0, env)
            return xa_air_l_eval(
                a0,
                env,
                None,
                1,
                cons([sym("cond-plain-vec-p"), ref_sym, true_blk, false_blk, env], kstk),
                st
            )
        elif ((not al_truthy(is_alias)) and
            (al_equal(hn, "__xa_raw_f64_struct_p") or al_equal(hn, "__xa_raw_i64_struct_p")) and
            al_num_eq(xa_list_len(args), 3) and
            al_truthy((
                lambda nf, tag_sym:
                    (
                        (
                            (
                                (symbolp(tag_sym) if al_truthy(xa_air_l_fixnum_fits((nf + 1))) else None)
                                if (nf >= 0)
                                else None
                            )
                            if (not f64p(nf))
                            else None
                        )
                        if numberp(nf)
                        else None
                    )
            )(nth(1, args), xa_air_l_unwrap_tag_sym(nth(2, args))))):
            sub = (120 if al_equal(hn, "__xa_raw_f64_struct_p") else 152)
            a0 = head(args)
            nf = nth(1, args)
            tag_sym = xa_air_l_unwrap_tag_sym(nth(2, args))
            ref_sym = xa_air_l_cond_ref_sym(allow_t, a0, env)
            return xa_air_l_eval(
                a0,
                env,
                None,
                1,
                cons([sym("cond-raw-struct-p"), sub, nf, tag_sym, ref_sym, true_blk, false_blk, env], kstk),
                st
            )
        elif ((not al_truthy(is_alias)) and (not al_truthy(xa_air_l_kw_free_p(hn, env, fn_sigs)))):
            return xa_air_l_eval(
                test,
                env,
                None,
                1,
                cons([sym("cond-val"), true_blk, false_blk, env, None, None], kstk),
                st
            )
        elif (al_equal(hn, "not") and al_num_eq(xa_list_len(args), 1)):
            return xa_air_l_eval_cond(head(args), env, false_blk, true_blk, allow_f, allow_t, cons([sym("cond-swap")], kstk), st)
        elif (al_equal(hn, "null") and al_num_eq(xa_list_len(args), 1)):
            a0 = head(args)
            okind = (xa_air_l_known_opt_kind(a0, env, st) if al_truthy(allow_f) else None)
            rsym = (None if (okind is None) else xa_air_l_cond_ref_sym(allow_f, a0, env))
            return xa_air_l_eval(
                a0,
                env,
                None,
                1,
                cons([sym("cond-null"), true_blk, false_blk, env, rsym, okind], kstk),
                st
            )
        elif ((not (xa_air_l_cmp_op(hn) is None)) and al_num_eq(xa_list_len(args), 2)):
            cop = xa_air_l_cmp_op(hn)
            return xa_air_l_eval(
                head(args),
                env,
                None,
                1,
                cons([sym("cond-cmp-l"), cop, nth(1, args), env, true_blk, false_blk], kstk),
                st
            )
        elif ((not (xa_air_l_pred_kind(hn) is None)) and al_num_eq(xa_list_len(args), 1)):
            pk = xa_air_l_pred_kind(hn)
            a0 = head(args)
            ref_sym = (xa_air_l_cond_ref_sym(allow_t, a0, env) if (not al_equal(pk, "number")) else None)
            return xa_air_l_eval(
                a0,
                env,
                None,
                1,
                cons([sym("cond-is"), pk, ref_sym, true_blk, false_blk, env], kstk),
                st
            )
        else:
            return xa_air_l_eval(
                test,
                env,
                None,
                1,
                cons([sym("cond-val"), true_blk, false_blk, env, None, None], kstk),
                st
            )

# Lower a `progn`/`let` body in test position: earlier forms as discarded values, the final form as the condition.
# `outer-env` is nil when the body binds nothing (its branch scopes then stand), else the scope of the `let` itself:
# the condition's scopes and refinement mention the `let` names, so the `cond-env-exit` frame reports `outer-env`.
def xa_air_l_eval_cond_body(body, env, true_blk, false_blk, allow_t, allow_f, outer_env, kstk, st):
    if (body is None):
        st1 = xa_air_l_close_blk(xa_air_l_jump_term(false_blk, None, st), st)
        oe = (env if (outer_env is None) else outer_env)
        return xa_air_l_cont([sym("cond-done"), None, None, True, oe, oe], kstk, st1)
    elif (tail(body) is None):
        return xa_air_l_eval_cond(head(body), env, true_blk, false_blk, allow_t, allow_f, (kstk if (outer_env is None) else cons([sym("cond-env-exit"), outer_env], kstk)), st)
    else:
        return xa_air_l_eval(
            head(body),
            env,
            None,
            1,
            cons([sym("cond-seq"), tail(body), env, true_blk, false_blk, allow_t, allow_f, outer_env], kstk),
            st
        )

# True for a well-formed `let`/`let*` (proper binding list, every binding parseable, no duplicate `let` names) that
# binds no `__xa_setq`-assigned name (whose mutable slot would add block arguments to the condition's edges).
def xa_air_l_cond_let_ok_p(seq_p, args, st):
    return (
        (
            (
                (
                    seq_p
                    if al_truthy(seq_p)
                    else al_bool((not al_truthy(xa_air_err_p(xa_air_l_check_let_binds(head(args), {})))))
                )
                if al_truthy(xa_air_l_cond_let_binds_ok_p(head(args), xa_air_l_st_setqnames(st)))
                else None
            )
            if al_truthy(xa_air_proper_list_p(head(args)))
            else None
        )
        if pairp(args)
        else None
    )

# True when every binding parses and none of the bound names is in the setq name set `sq`.
def xa_air_l_cond_let_binds_ok_p(bs, sq):
    if (bs is None):
        return True
    else:
        bn = xa_air_l_let_bind_name(head(bs))
        return (
            (
                xa_air_l_cond_let_binds_ok_p(tail(bs), sq)
                if ((sq is None) or (xa_sb_has_p(head(bn), sq) is None))
                else None
            )
            if (not (bn is None))
            else None
        )

# Lower a well-formed `let`/`let*` in test position: bindings evaluate exactly as in value position, then the body
# runs in test position (`xa-air-l-eval-cond-body`) and the branch scopes revert to `env`.
def xa_air_l_eval_cond_let(seq_p, args, env, true_blk, false_blk, allow_t, allow_f, kstk, st):
    bs = head(args)
    body = tail(args)
    if (bs is None):
        return xa_air_l_eval_cond_body(body, env, true_blk, false_blk, allow_t, allow_f, None, kstk, st)
    else:
        b0 = xa_air_l_let_bind_name(head(bs))
        return xa_air_l_eval(
            nth(1, b0),
            env,
            None,
            1,
            cons(
                (
                    [sym("cond-letstar-rhs"), head(b0), tail(bs), body, env, true_blk, false_blk, allow_t, allow_f, env]
                    if al_truthy(seq_p)
                    else [sym("cond-let-rhs"), head(b0), tail(bs), None, body, env, true_blk, false_blk, allow_t, allow_f]
                ),
                kstk
            ),
            st
        )

# Emit a chain of `h.null?`/`h.eq`/`h.equal` branches testing a `case` subject against one clause's literal keys.
def xa_air_l_eval_case_keys(keys, subj, hit_blk, next_blk, env, kstk, st):
    if (keys is None):
        st1 = xa_air_l_close_blk(xa_air_l_jump_term(next_blk, None, st), st)
        return xa_air_l_cont([sym("case-keys-done")], kstk, st1)
    else:
        k = head(keys)
        rem = tail(keys)
        kr = (xa_air_l_emit1("c", "b1", "h.null?", [[sym("var"), subj]], st) if (k is None) else ((
            lambda r0:
                (
                    lambda r1:
                        r1
                )(xa_air_l_emit1("c", "b1", "h.eq", [[sym("var"), subj], [sym("var"), head(r0)]], tail(r0)))
        )(xa_air_l_emit_t(st)) if al_eq(k, True) else ((
            lambda r0:
                (
                    lambda r1:
                        r1
                )(xa_air_l_emit1("c", "b1", "h.eq", [[sym("var"), subj], [sym("var"), head(r0)]], tail(r0)))
        )(xa_air_l_emit_int(k, st)) if (numberp(k) and al_truthy(xa_air_l_fixnum_fits(k))) else ((
            lambda r0:
                (
                    lambda r1:
                        r1
                )(xa_air_l_emit1("c", "b1", "h.eq", [[sym("var"), subj], [sym("var"), head(r0)]], tail(r0)))
        )(xa_air_l_emit_sym(symbol_to_string(k), st)) if symbolp(k) else (
            lambda r0:
                (
                    lambda r1:
                        r1
                )(xa_air_l_emit1("c", "b1", "h.equal", [[sym("var"), subj], [sym("var"), head(r0)]], tail(r0)))
        )(xa_air_l_quote_eval(k, st))))))
        cvar = head(kr)
        st1 = tail(kr)
        if (rem is None):
            st2 = xa_air_l_close_blk(xa_air_l_br_term(cvar, hit_blk, next_blk, st1), st1)
            return xa_air_l_cont([sym("case-keys-done")], kstk, st2)
        else:
            br = xa_air_l_fresh_blk("ck_", st1)
            nk = head(br)
            __th_1 = br
            __th_2 = tail(__th_1)
            __th_3 = xa_air_l_close_blk(xa_air_l_br_term(cvar, hit_blk, nk, tail(br)), __th_2)
            __th_4 = xa_air_l_open_blk_mut(nk, None, None, __th_3)
            return xa_air_l_eval_case_keys(rem, subj, hit_blk, next_blk, env, kstk, __th_4)

# Advance lowering through `case` clauses one by one, dispatching key tests or default/fallback `nil` arms.
def xa_air_l_step_case_clause(cls, subj, env, in_tail, want_mv, jblk, jcnt, kstk, st):
    if (cls is None):
        nr = xa_air_l_emit_nil(st)
        return xa_air_l_return([sym("ok"), head(nr)], in_tail, want_mv, cons([sym("cond-def-end"), in_tail, want_mv, jblk, jcnt], kstk), tail(nr))
    else:
        cl = head(cls)
        rem = tail(cls)
        if (not (pairp(cl) and al_truthy(xa_air_proper_list_p(cl)))):
            return xa_air_l_cont([sym("err"), "air-lower: malformed case clause"], kstk, st)
        else:
            hd = head(cl)
            body = tail(cl)
            if al_truthy(xa_air_l_is_case_default_p(hd)):
                return xa_air_l_eval_seq(body, env, in_tail, want_mv, cons([sym("cond-def-end"), in_tail, want_mv, jblk, jcnt], kstk), st)
            elif (pairp(hd) and (not al_truthy(xa_air_proper_list_p(hd)))):
                return xa_air_l_cont([sym("err"), "air-lower: malformed case key list"], kstk, st)
            else:
                keys = (None if (hd is None) else (hd if pairp(hd) else [hd]))
                if (keys is None):
                    return xa_air_l_step_case_clause(rem, subj, env, in_tail, want_mv, jblk, jcnt, kstk, st)
                else:
                    brh = xa_air_l_fresh_blk("chit_", st)
                    hit_b = head(brh)
                    brn = xa_air_l_fresh_blk("cnxt_", tail(brh))
                    nxt_b = head(brn)
                    st1 = tail(brn)
                    return xa_air_l_eval_case_keys(keys, subj, hit_b, nxt_b, env, cons(
                        [sym("case-after-keys"), hit_b, nxt_b, body, rem, subj, env, in_tail, want_mv, jblk, jcnt],
                        kstk
                    ), st1)

# Advance lowering through `cond` clauses, handling default clauses, 1-element value-returning tests,
# and guarded test/body arms.
def xa_air_l_step_cond_clause(cls, env, in_tail, want_mv, jblk, jcnt, kstk, st):
    if (cls is None):
        nr = xa_air_l_emit_nil(st)
        return xa_air_l_return([sym("ok"), head(nr)], in_tail, want_mv, cons([sym("cond-def-end"), in_tail, want_mv, jblk, jcnt], kstk), tail(nr))
    else:
        cl = head(cls)
        rem = tail(cls)
        if (not (pairp(cl) and al_truthy(xa_air_proper_list_p(cl)))):
            return xa_air_l_cont([sym("err"), "air-lower: malformed cond clause"], kstk, st)
        else:
            tst = head(cl)
            body = tail(cl)
            if al_truthy(xa_air_l_is_cond_default_p(tst, env, xa_air_l_st_fnsigs(st))):
                if (body is None):
                    tr = xa_air_l_emit_t(st)
                    return xa_air_l_return([sym("ok"), head(tr)], in_tail, want_mv, cons([sym("cond-def-end"), in_tail, want_mv, jblk, jcnt], kstk), tail(tr))
                else:
                    return xa_air_l_eval_seq(body, env, in_tail, want_mv, cons([sym("cond-def-end"), in_tail, want_mv, jblk, jcnt], kstk), st)
            elif ((not (body is None)) and (numberp(tst) or stringp(tst))):
                return xa_air_l_eval_seq(body, env, in_tail, want_mv, cons([sym("cond-def-end"), in_tail, want_mv, jblk, jcnt], kstk), st)
            elif (body is None):
                return xa_air_l_eval(
                    tst,
                    env,
                    None,
                    1,
                    cons([sym("cond-1test"), rem, env, in_tail, want_mv, jblk, jcnt], kstk),
                    st
                )
            else:
                brt = xa_air_l_fresh_blk("cth_", st)
                thn_b = head(brt)
                bre = xa_air_l_fresh_blk("cel_", tail(brt))
                els_b = head(bre)
                st1 = tail(bre)
                return xa_air_l_eval_cond(tst, env, thn_b, els_b, True, True, cons([sym("cond-after-test"), thn_b, els_b, body, rem, env, in_tail, want_mv, jblk, jcnt], kstk), st1)

# Return t when `rt-name` is one of the 13 scalar FFI builtins lowered inline to AIR-L.
def xa_air_l_ffi_inline_p(rt_name):
    return (
        al_equal(rt_name, "rt_ffi_ptr_add") or
        (
            al_equal(rt_name, "rt_ffi_read_i64") or
            (
                al_equal(rt_name, "rt_ffi_read_i64_fx") or
                (
                    al_equal(rt_name, "rt_ffi_write_i64") or
                    (
                        al_equal(rt_name, "rt_ffi_read_i32") or
                        (
                            al_equal(rt_name, "rt_ffi_read_u32") or
                            (
                                al_equal(rt_name, "rt_ffi_write_i32") or
                                (
                                    al_equal(rt_name, "rt_ffi_read_u8") or
                                    (
                                        al_equal(rt_name, "rt_ffi_write_u8") or
                                        (
                                            al_equal(rt_name, "rt_ffi_read_u32_be") or
                                            (
                                                al_equal(rt_name, "rt_ffi_write_u32_be") or
                                                (al_equal(rt_name, "rt_ffi_read_u64_be") or al_equal(rt_name, "rt_ffi_write_u64_be"))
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

# Shared helper: convert the fixnum-sum result `(sum . st)` from `xa-air-l-emit-ffi-addr-guard` into a
# cap-ffi-tagged raw foreign pointer; returns `(ptr-var . st)` for the open fast block.
def xa_air_l_emit_ffi_addr_ptr(gr):
    addr = xa_air_l_emit1("ffa", "i64", "l.shr", [[sym("var"), head(gr)], [sym("imm-i"), 3]], tail(gr))
    return xa_air_l_emit1_attrs(
        "ffp",
        "ptr",
        "l.i64.to.ptr",
        [[sym("var"), head(addr)]],
        [["cap", "ffi"]],
        tail(addr)
    )

# Shared helper: from `(sum wp wo st)` produced by `xa-air-l-emit-ffi-addr-guard`, emit base `ptr`
# (`(l.i64.to.ptr (l.shr wp 3))`) and signed byte offset `(l.sar wo 3)` returning `(list ptr off st)`.
# local
def xa_air_l_emit_ffi_base_off(wp, wo, st):
    base = xa_air_l_emit1("ffb", "i64", "l.shr", [[sym("var"), wp], [sym("imm-i"), 3]], st)
    ptr = xa_air_l_emit1_attrs(
        "ffp",
        "ptr",
        "l.i64.to.ptr",
        [[sym("var"), head(base)]],
        [["cap", "ffi"]],
        tail(base)
    )
    off = xa_air_l_emit1("ffo", "i64", "l.sar", [[sym("var"), wo], [sym("imm-i"), 3]], tail(ptr))
    return [head(ptr), head(off), tail(off)]

# Guard inline scalar FFI base pointer and offset as fixnums with `wp > 0` and non-wrapping sum; branch to
# `b-cold` on any edge case and leave the fast block open returning `(list sum wp wo st)`.
def xa_air_l_emit_ffi_addr_guard(pv, offv, allow_zero_sum_p, b_cold, st):
    wpr = xa_air_l_emit1("fpw", "i64", "l.val.bits", [[sym("var"), pv]], st)
    wp = head(wpr)
    ptg = xa_air_l_emit1("fpt", "i64", "l.and", [[sym("var"), wp], [sym("imm-i"), 7]], tail(wpr))
    pfix = xa_air_l_emit1("fpf", "b1", "l.eq", [[sym("var"), head(ptg)], [sym("imm-i"), 0]], tail(ptg))
    bp1 = xa_air_l_fresh_blk("ffp_", tail(pfix))
    st1 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            [[sym("var"), head(pfix)], [sym("blk-ref"), head(bp1), None], [sym("blk-ref"), b_cold, None]],
            None,
            None
        ),
        tail(bp1)
    )
    st1o = xa_air_l_open_blk(head(bp1), None, None, st1)
    ppos = xa_air_l_emit1("fpp", "b1", "l.gt", [[sym("var"), wp], [sym("imm-i"), 0]], st1o)
    bp2 = xa_air_l_fresh_blk("ffo_", tail(ppos))
    st2 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            [[sym("var"), head(ppos)], [sym("blk-ref"), head(bp2), None], [sym("blk-ref"), b_cold, None]],
            None,
            None
        ),
        tail(bp2)
    )
    st2o = xa_air_l_open_blk(head(bp2), None, None, st2)
    wor = xa_air_l_emit1("fow", "i64", "l.val.bits", [[sym("var"), offv]], st2o)
    wo = head(wor)
    otg = xa_air_l_emit1("fot", "i64", "l.and", [[sym("var"), wo], [sym("imm-i"), 7]], tail(wor))
    ofix = xa_air_l_emit1("fof", "b1", "l.eq", [[sym("var"), head(otg)], [sym("imm-i"), 0]], tail(otg))
    bp3 = xa_air_l_fresh_blk("ffs_", tail(ofix))
    st3 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            [[sym("var"), head(ofix)], [sym("blk-ref"), head(bp3), None], [sym("blk-ref"), b_cold, None]],
            None,
            None
        ),
        tail(bp3)
    )
    st3o = xa_air_l_open_blk(head(bp3), None, None, st3)
    sumr = xa_air_l_emit1("fsu", "i64", "l.add", [[sym("var"), wp], [sym("var"), wo]], st3o)
    sum_2 = head(sumr)
    sok = xa_air_l_emit1(
        "fsk",
        "b1",
        ("l.ge" if al_truthy(allow_zero_sum_p) else "l.gt"),
        [[sym("var"), sum_2], [sym("imm-i"), 0]],
        tail(sumr)
    )
    bfast = xa_air_l_fresh_blk("fff_", tail(sok))
    st4 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            [[sym("var"), head(sok)], [sym("blk-ref"), head(bfast), None], [sym("blk-ref"), b_cold, None]],
            None,
            None
        ),
        tail(bfast)
    )
    return [sum_2, wp, wo, xa_air_l_open_blk(head(bfast), None, None, st4)]

# Guard an inline FFI write value as a fixnum (and in `[0..255]` when `u8-p` is true), branching to
# `b-cold` on failure and returning `(wv . st)` in the open fast block.
def xa_air_l_emit_ffi_val_guard(vv, u8_p, b_cold, st):
    wvr = xa_air_l_emit1("fvw", "i64", "l.val.bits", [[sym("var"), vv]], st)
    wv = head(wvr)
    vtg = xa_air_l_emit1("fvt", "i64", "l.and", [[sym("var"), wv], [sym("imm-i"), 7]], tail(wvr))
    vfix = xa_air_l_emit1("fvf", "b1", "l.eq", [[sym("var"), head(vtg)], [sym("imm-i"), 0]], tail(vtg))
    bv1 = xa_air_l_fresh_blk("ffv_", tail(vfix))
    st1 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            [[sym("var"), head(vfix)], [sym("blk-ref"), head(bv1), None], [sym("blk-ref"), b_cold, None]],
            None,
            None
        ),
        tail(bv1)
    )
    st1o = xa_air_l_open_blk(head(bv1), None, None, st1)
    if (u8_p is None):
        return cons(wv, st1o)
    else:
        vok = xa_air_l_emit1("fvu", "b1", "l.ule", [[sym("var"), wv], [sym("imm-i"), 2040]], st1o)
        bv2 = xa_air_l_fresh_blk("ffb_", tail(vok))
        st2 = xa_air_l_close_blk(
            xa_air_mk_term(
                "br",
                [[sym("var"), head(vok)], [sym("blk-ref"), head(bv2), None], [sym("blk-ref"), b_cold, None]],
                None,
                None
            ),
            tail(bv2)
        )
        return cons(wv, xa_air_l_open_blk(head(bv2), None, None, st2))

# Emit the cold `call.rt` fallback block for an inline scalar FFI op and open `b-join` with its `val` result.
def xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, st):
    stc = xa_air_l_open_blk(b_cold, None, ["cold"], st)
    cargs = cons([sym("imm-sym"), rt_name], xa_air_l_map_vars(vnames, None))
    cr = xa_air_l_emit1_attrs("ffc", "val", "call.rt", cargs, [["cap", "ffi"]], stc)
    st1 = xa_air_l_close_blk(
        xa_air_mk_term("jump", [[sym("blk-ref"), b_join, [[sym("var"), head(cr)]]]], None, None),
        tail(cr)
    )
    resr = xa_air_l_fresh_val("ffr_", st1)
    return cons(head(resr), xa_air_l_open_blk(b_join, [[head(resr), "val", None]], None, tail(resr)))

# Lower 32-bit scalar FFI ops (`rt_ffi_read_i32`, `rt_ffi_read_u32`, `rt_ffi_read_u32_be`, `rt_ffi_write_i32`, `rt_ffi_write_u32_be`) to inline AIR-L.
# local
def xa_air_l_emit_ffi_i32(rt_name, pv, offv, vnames, b_cold, b_join, st0):
    if (al_equal(rt_name, "rt_ffi_write_i32") or al_equal(rt_name, "rt_ffi_write_u32_be")):
        be_p = al_equal(rt_name, "rt_ffi_write_u32_be")
        gr = xa_air_l_emit_ffi_addr_guard(pv, offv, None, b_cold, st0)
        vr = xa_air_l_emit_ffi_val_guard(nth(2, vnames), None, b_cold, nth(3, gr))
        iv = xa_air_l_emit1("ffi", "i64", "l.sar", [[sym("var"), head(vr)], [sym("imm-i"), 3]], tail(vr))
        ok = (
            xa_air_l_emit1("ffq", "b1", "l.ule", [[sym("var"), head(iv)], [sym("imm-i"), 4294967295]], tail(iv))
            if al_truthy(be_p)
            else (
                lambda adj:
                    xa_air_l_emit1(
                        "ffq",
                        "b1",
                        "l.ule",
                        [[sym("var"), head(adj)], [sym("imm-i"), 6442450943]],
                        tail(adj)
                    )
            )(xa_air_l_emit1(
                    "ffa",
                    "i64",
                    "l.add",
                    [[sym("var"), head(iv)], [sym("imm-i"), 2147483648]],
                    tail(iv)
                ))
        )
        bok = xa_air_l_fresh_blk("ffok_", tail(ok))
        st1 = xa_air_l_close_blk(
            xa_air_mk_term(
                "br",
                [[sym("var"), head(ok)], [sym("blk-ref"), head(bok), None], [sym("blk-ref"), b_cold, None]],
                None,
                None
            ),
            tail(bok)
        )
        bo = xa_air_l_emit_ffi_base_off(nth(1, gr), nth(2, gr), xa_air_l_open_blk(head(bok), None, None, st1))
        wv0 = xa_air_l_emit1(
            "ffw",
            "i32",
            "l.trunc",
            [[sym("imm-type"), "i32"], [sym("var"), head(iv)]],
            nth(2, bo)
        )
        wv = (
            xa_air_l_emit1("ffbs", "i32", "l.bswap", [[sym("var"), head(wv0)]], tail(wv0))
            if al_truthy(be_p)
            else wv0
        )
        sts = xa_air_l_emit_0(
            "l.storex",
            [
                [sym("imm-type"), "i32"],
                [sym("var"), nth(0, bo)],
                [sym("var"), nth(1, bo)],
                [sym("imm-i"), 1],
                [sym("imm-i"), 0],
                [sym("var"), head(wv)]
            ],
            tail(wv)
        )
        nr = xa_air_l_emit_nil(sts)
        stf = xa_air_l_close_blk(
            xa_air_mk_term("jump", [[sym("blk-ref"), b_join, [[sym("var"), head(nr)]]]], None, None),
            tail(nr)
        )
        return xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf)
    else:
        be_p = al_equal(rt_name, "rt_ffi_read_u32_be")
        gr = xa_air_l_emit_ffi_addr_guard(pv, offv, None, b_cold, st0)
        bo = xa_air_l_emit_ffi_base_off(nth(1, gr), nth(2, gr), nth(3, gr))
        wr0 = xa_air_l_emit1(
            "ffw",
            "i32",
            "l.loadx",
            [
                [sym("imm-type"), "i32"],
                [sym("var"), nth(0, bo)],
                [sym("var"), nth(1, bo)],
                [sym("imm-i"), 1],
                [sym("imm-i"), 0]
            ],
            nth(2, bo)
        )
        wr = (
            xa_air_l_emit1("ffbs", "i32", "l.bswap", [[sym("var"), head(wr0)]], tail(wr0))
            if al_truthy(be_p)
            else wr0
        )
        exop = ("l.sext" if al_equal(rt_name, "rt_ffi_read_i32") else "l.zext")
        xr = xa_air_l_emit1("ffz", "i64", exop, [[sym("imm-type"), "i64"], [sym("var"), head(wr)]], tail(wr))
        sh = xa_air_l_emit1("ffh", "i64", "l.shl", [[sym("var"), head(xr)], [sym("imm-i"), 3]], tail(xr))
        fwr = xa_air_l_emit1_attrs(
            "ffx",
            "val",
            "l.fix.word",
            [[sym("var"), head(sh)]],
            [["tag0", True]],
            tail(sh)
        )
        stf = xa_air_l_close_blk(
            xa_air_mk_term("jump", [[sym("blk-ref"), b_join, [[sym("var"), head(fwr)]]]], None, None),
            tail(fwr)
        )
        return xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf)

# Lower big-endian 64-bit unsigned FFI ops (`rt_ffi_read_u64_be`, `rt_ffi_write_u64_be`) to inline AIR-L with `l.bswap`.
# local
def xa_air_l_emit_ffi_u64_be(rt_name, pv, offv, vnames, b_cold, b_join, st0):
    if al_equal(rt_name, "rt_ffi_write_u64_be"):
        gr = xa_air_l_emit_ffi_addr_guard(pv, offv, None, b_cold, st0)
        vr = xa_air_l_emit_ffi_val_guard(nth(2, vnames), None, b_cold, nth(3, gr))
        ok = xa_air_l_emit1("ffq", "b1", "l.ge", [[sym("var"), head(vr)], [sym("imm-i"), 0]], tail(vr))
        bok = xa_air_l_fresh_blk("ffok_", tail(ok))
        st1 = xa_air_l_close_blk(
            xa_air_mk_term(
                "br",
                [[sym("var"), head(ok)], [sym("blk-ref"), head(bok), None], [sym("blk-ref"), b_cold, None]],
                None,
                None
            ),
            tail(bok)
        )
        bo = xa_air_l_emit_ffi_base_off(nth(1, gr), nth(2, gr), xa_air_l_open_blk(head(bok), None, None, st1))
        iv = xa_air_l_emit1("ffi", "i64", "l.shr", [[sym("var"), head(vr)], [sym("imm-i"), 3]], nth(2, bo))
        sw = xa_air_l_emit1("ffbs", "i64", "l.bswap", [[sym("var"), head(iv)]], tail(iv))
        sts = xa_air_l_emit_0(
            "l.storex",
            [
                [sym("imm-type"), "i64"],
                [sym("var"), nth(0, bo)],
                [sym("var"), nth(1, bo)],
                [sym("imm-i"), 1],
                [sym("imm-i"), 0],
                [sym("var"), head(sw)]
            ],
            tail(sw)
        )
        nr = xa_air_l_emit_nil(sts)
        stf = xa_air_l_close_blk(
            xa_air_mk_term("jump", [[sym("blk-ref"), b_join, [[sym("var"), head(nr)]]]], None, None),
            tail(nr)
        )
        return xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf)
    else:
        gr = xa_air_l_emit_ffi_addr_guard(pv, offv, None, b_cold, st0)
        bo = xa_air_l_emit_ffi_base_off(nth(1, gr), nth(2, gr), nth(3, gr))
        raw0 = xa_air_l_emit1(
            "ffv",
            "i64",
            "l.loadx",
            [
                [sym("imm-type"), "i64"],
                [sym("var"), nth(0, bo)],
                [sym("var"), nth(1, bo)],
                [sym("imm-i"), 1],
                [sym("imm-i"), 0]
            ],
            nth(2, bo)
        )
        raw = xa_air_l_emit1("ffbs", "i64", "l.bswap", [[sym("var"), head(raw0)]], tail(raw0))
        fits = xa_air_l_emit1(
            "ffq",
            "b1",
            "l.ult",
            [[sym("var"), head(raw)], [sym("imm-i"), 1152921504606846976]],
            tail(raw)
        )
        bok = xa_air_l_fresh_blk("ffok_", tail(fits))
        st1 = xa_air_l_close_blk(
            xa_air_mk_term(
                "br",
                [[sym("var"), head(fits)], [sym("blk-ref"), head(bok), None], [sym("blk-ref"), b_cold, None]],
                None,
                None
            ),
            tail(bok)
        )
        sh = xa_air_l_emit1(
            "ffh",
            "i64",
            "l.shl",
            [[sym("var"), head(raw)], [sym("imm-i"), 3]],
            xa_air_l_open_blk(head(bok), None, None, st1)
        )
        fwr = xa_air_l_emit1_attrs(
            "ffx",
            "val",
            "l.fix.word",
            [[sym("var"), head(sh)]],
            [["tag0", True]],
            tail(sh)
        )
        stf = xa_air_l_close_blk(
            xa_air_mk_term("jump", [[sym("blk-ref"), b_join, [[sym("var"), head(fwr)]]]], None, None),
            tail(fwr)
        )
        return xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf)

# Lower scalar integer FFI builtins (`ffi-ptr-add`, `ffi-read/write-i64`, `ffi-read-i64-fx`, `ffi-read/write-i32/u32`, `ffi-read/write-u32/u64-be`, `ffi-read/write-u8`) to inline AIR-L fast paths,
# using `call.rt rt_ffi_*` on edge cases and, for memory accesses, in a Tier-1 sandbox (its entry gate refuses).
def xa_air_l_emit_ffi_scalar(rt_name, vnames, st):
    bc = xa_air_l_fresh_blk("ffcl_", st)
    bj = xa_air_l_fresh_blk("ffjn_", tail(bc))
    b_cold = head(bc)
    b_join = head(bj)
    st0 = (tail(bj) if al_equal(rt_name, "rt_ffi_ptr_add") else xa_air_l_emit_sb2_br(b_cold, tail(bj)))
    pv = nth(0, vnames)
    offv = nth(1, vnames)
    if (al_equal(rt_name, "rt_ffi_read_i32") or
        al_equal(rt_name, "rt_ffi_read_u32") or
        al_equal(rt_name, "rt_ffi_write_i32") or
        al_equal(rt_name, "rt_ffi_read_u32_be") or
        al_equal(rt_name, "rt_ffi_write_u32_be")):
        return xa_air_l_emit_ffi_i32(rt_name, pv, offv, vnames, b_cold, b_join, st0)
    elif (al_equal(rt_name, "rt_ffi_read_u64_be") or al_equal(rt_name, "rt_ffi_write_u64_be")):
        return xa_air_l_emit_ffi_u64_be(rt_name, pv, offv, vnames, b_cold, b_join, st0)
    elif al_equal(rt_name, "rt_ffi_ptr_add"):
        gr = xa_air_l_emit_ffi_addr_guard(pv, offv, True, b_cold, st0)
        fwr = xa_air_l_emit1_attrs(
            "ffx",
            "val",
            "l.fix.word",
            [[sym("var"), head(gr)]],
            [["tag0", True]],
            nth(3, gr)
        )
        stf = xa_air_l_close_blk(
            xa_air_mk_term("jump", [[sym("blk-ref"), b_join, [[sym("var"), head(fwr)]]]], None, None),
            tail(fwr)
        )
        return xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf)
    elif (al_equal(rt_name, "rt_ffi_read_i64") or al_equal(rt_name, "rt_ffi_read_i64_fx")):
        gr = xa_air_l_emit_ffi_addr_guard(pv, offv, None, b_cold, st0)
        bo = xa_air_l_emit_ffi_base_off(nth(1, gr), nth(2, gr), nth(3, gr))
        raw = xa_air_l_emit1(
            "ffv",
            "i64",
            "l.loadx",
            [
                [sym("imm-type"), "i64"],
                [sym("var"), nth(0, bo)],
                [sym("var"), nth(1, bo)],
                [sym("imm-i"), 1],
                [sym("imm-i"), 0]
            ],
            nth(2, bo)
        )
        sh = xa_air_l_emit1("ffh", "i64", "l.shl", [[sym("var"), head(raw)], [sym("imm-i"), 3]], tail(raw))
        chk = xa_air_l_emit1("ffk", "i64", "l.sar", [[sym("var"), head(sh)], [sym("imm-i"), 3]], tail(sh))
        fits = xa_air_l_emit1("ffq", "b1", "l.eq", [[sym("var"), head(chk)], [sym("var"), head(raw)]], tail(chk))
        bok = xa_air_l_fresh_blk("ffok_", tail(fits))
        st1 = xa_air_l_close_blk(
            xa_air_mk_term(
                "br",
                [[sym("var"), head(fits)], [sym("blk-ref"), head(bok), None], [sym("blk-ref"), b_cold, None]],
                None,
                None
            ),
            tail(bok)
        )
        fwr = xa_air_l_emit1_attrs(
            "ffx",
            "val",
            "l.fix.word",
            [[sym("var"), head(sh)]],
            [["tag0", True]],
            xa_air_l_open_blk(head(bok), None, None, st1)
        )
        stf = xa_air_l_close_blk(
            xa_air_mk_term("jump", [[sym("blk-ref"), b_join, [[sym("var"), head(fwr)]]]], None, None),
            tail(fwr)
        )
        return xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf)
    elif al_equal(rt_name, "rt_ffi_write_i64"):
        gr = xa_air_l_emit_ffi_addr_guard(pv, offv, None, b_cold, st0)
        vr = xa_air_l_emit_ffi_val_guard(nth(2, vnames), None, b_cold, nth(3, gr))
        bo = xa_air_l_emit_ffi_base_off(nth(1, gr), nth(2, gr), tail(vr))
        iv = xa_air_l_emit1("ffi", "i64", "l.sar", [[sym("var"), head(vr)], [sym("imm-i"), 3]], nth(2, bo))
        sts = xa_air_l_emit_0(
            "l.storex",
            [
                [sym("imm-type"), "i64"],
                [sym("var"), nth(0, bo)],
                [sym("var"), nth(1, bo)],
                [sym("imm-i"), 1],
                [sym("imm-i"), 0],
                [sym("var"), head(iv)]
            ],
            tail(iv)
        )
        nr = xa_air_l_emit_nil(sts)
        stf = xa_air_l_close_blk(
            xa_air_mk_term("jump", [[sym("blk-ref"), b_join, [[sym("var"), head(nr)]]]], None, None),
            tail(nr)
        )
        return xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf)
    elif al_equal(rt_name, "rt_ffi_read_u8"):
        gr = xa_air_l_emit_ffi_addr_guard(pv, offv, None, b_cold, st0)
        bo = xa_air_l_emit_ffi_base_off(nth(1, gr), nth(2, gr), nth(3, gr))
        br = xa_air_l_emit1(
            "ffb",
            "i8",
            "l.loadx",
            [
                [sym("imm-type"), "i8"],
                [sym("var"), nth(0, bo)],
                [sym("var"), nth(1, bo)],
                [sym("imm-i"), 1],
                [sym("imm-i"), 0]
            ],
            nth(2, bo)
        )
        zr = xa_air_l_emit1("ffz", "i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(br)]], tail(br))
        sh = xa_air_l_emit1("ffh", "i64", "l.shl", [[sym("var"), head(zr)], [sym("imm-i"), 3]], tail(zr))
        fwr = xa_air_l_emit1_attrs(
            "ffx",
            "val",
            "l.fix.word",
            [[sym("var"), head(sh)]],
            [["tag0", True]],
            tail(sh)
        )
        stf = xa_air_l_close_blk(
            xa_air_mk_term("jump", [[sym("blk-ref"), b_join, [[sym("var"), head(fwr)]]]], None, None),
            tail(fwr)
        )
        return xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf)
    else:
        gr = xa_air_l_emit_ffi_addr_guard(pv, offv, None, b_cold, st0)
        vr = xa_air_l_emit_ffi_val_guard(nth(2, vnames), True, b_cold, nth(3, gr))
        bo = xa_air_l_emit_ffi_base_off(nth(1, gr), nth(2, gr), tail(vr))
        iv = xa_air_l_emit1("ffi", "i64", "l.shr", [[sym("var"), head(vr)], [sym("imm-i"), 3]], nth(2, bo))
        bv = xa_air_l_emit1("ffb", "i8", "l.trunc", [[sym("imm-type"), "i8"], [sym("var"), head(iv)]], tail(iv))
        sts = xa_air_l_emit_0(
            "l.storex",
            [
                [sym("imm-type"), "i8"],
                [sym("var"), nth(0, bo)],
                [sym("var"), nth(1, bo)],
                [sym("imm-i"), 1],
                [sym("imm-i"), 0],
                [sym("var"), head(bv)]
            ],
            tail(bv)
        )
        nr = xa_air_l_emit_nil(sts)
        stf = xa_air_l_close_blk(
            xa_air_mk_term("jump", [[sym("blk-ref"), b_join, [[sym("var"), head(nr)]]]], None, None),
            tail(nr)
        )
        return xa_air_l_emit_ffi_cold_join(rt_name, vnames, b_cold, b_join, stf)

# Finish basic primitives or pass all produced values to the continuation.
# local
def xa_air_l_finish_args_simple(tag, data, vnames, kstk, st):
    if al_eq(tag, sym("values")):
        in_tail = nth(0, data)
        want_mv = nth(1, data)
        return xa_air_l_return([sym("mv"), vnames], in_tail, want_mv, kstk, st)
    elif al_eq(tag, sym("prim-h")):
        op = nth(0, data)
        r = xa_air_l_emit1("v", "val", op, xa_air_l_map_vars(vnames, None), st)
        st1 = (
            xa_vlin_sv_put_vs(head(r), 104, xa_list_len(vnames), tail(r))
            if al_equal(op, "h.vec.new")
            else tail(r)
        )
        return xa_air_l_return([sym("ok"), head(r)], nth(1, data), nth(2, data), kstk, st1)
    elif al_eq(tag, sym("prim-pair2")):
        r1 = xa_air_l_emit1("v", "val", nth(0, data), [[sym("var"), head(vnames)]], st)
        r2 = xa_air_l_emit1("v", "val", nth(1, data), [[sym("var"), head(r1)]], tail(r1))
        return xa_air_l_return([sym("ok"), head(r2)], nth(2, data), nth(3, data), kstk, tail(r2))
    elif al_eq(tag, sym("prim-null")):
        rc = xa_air_l_emit1("c", "b1", "h.null?", [[sym("var"), head(vnames)]], st)
        rb = xa_air_l_b1_to_val(head(rc), tail(rc))
        return xa_air_l_return([sym("ok"), head(rb)], nth(0, data), nth(1, data), kstk, tail(rb))
    elif al_eq(tag, sym("prim-is")):
        rc = xa_air_l_emit1("c", "b1", "h.is", [[sym("imm-kind"), nth(0, data)], [sym("var"), head(vnames)]], st)
        rb = xa_air_l_b1_to_val(head(rc), tail(rc))
        return xa_air_l_return([sym("ok"), head(rb)], nth(1, data), nth(2, data), kstk, tail(rb))
    elif al_eq(tag, sym("val-cmp")):
        rc = xa_air_l_emit1("c", "b1", nth(0, data), xa_air_l_map_vars(vnames, None), st)
        rb = xa_air_l_b1_to_val(head(rc), tail(rc))
        return xa_air_l_return([sym("ok"), head(rb)], nth(1, data), nth(2, data), kstk, tail(rb))
    else:
        return None

# Arithmetic primitive completion for finished call arguments, folding empty and singleton argument lists.
# local
def xa_air_l_finish_args_arith(tag, data, vnames, kstk, st):
    if al_eq(tag, sym("prim-add")):
        if (vnames is None):
            r = xa_air_l_emit_int(0, st)
            return xa_air_l_return([sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        elif (tail(vnames) is None):
            rz = xa_air_l_emit_int(0, st)
            r = xa_air_l_emit1("v", "val", "h.add", [[sym("var"), head(vnames)], [sym("var"), head(rz)]], tail(rz))
            return xa_air_l_return([sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        else:
            r = xa_air_l_fold_arith("h.add", vnames, st)
            return xa_air_l_return([sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
    elif al_eq(tag, sym("prim-sub")):
        if (tail(vnames) is None):
            rz = xa_air_l_emit_int(0, st)
            r = xa_air_l_emit1("v", "val", "h.sub", [[sym("var"), head(rz)], [sym("var"), head(vnames)]], tail(rz))
            return xa_air_l_return([sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        else:
            r = xa_air_l_fold_arith("h.sub", vnames, st)
            return xa_air_l_return([sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
    elif al_eq(tag, sym("prim-mul")):
        if (vnames is None):
            r = xa_air_l_emit_int(1, st)
            return xa_air_l_return([sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        elif (tail(vnames) is None):
            ro = xa_air_l_emit_int(1, st)
            r = xa_air_l_emit1("v", "val", "h.mul", [[sym("var"), head(vnames)], [sym("var"), head(ro)]], tail(ro))
            return xa_air_l_return([sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        else:
            r = xa_air_l_fold_arith("h.mul", vnames, st)
            return xa_air_l_return([sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
    elif al_eq(tag, sym("prim-div")):
        r = xa_air_l_fold_binop_loop("h.div", head(vnames), tail(vnames), st)
        return xa_air_l_return([sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
    elif al_eq(tag, sym("prim-fxsub")):
        if (tail(vnames) is None):
            rz = xa_air_l_emit_int(0, st)
            r = xa_air_l_emit1(
                "v",
                "val",
                "h.fx.sub",
                [[sym("var"), head(rz)], [sym("var"), head(vnames)]],
                tail(rz)
            )
            return xa_air_l_return([sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        else:
            r = xa_air_l_emit1("v", "val", "h.fx.sub", xa_air_l_map_vars(vnames, None), st)
            return xa_air_l_return([sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
    else:
        return None

# Collection primitive completion for finished call arguments, building lists, strings, and maps.
# local
def xa_air_l_finish_args_coll(tag, data, vnames, kstk, st):
    if al_eq(tag, sym("prim-list")):
        if (vnames is None):
            rn = xa_air_l_emit_nil(st)
            return xa_air_l_return([sym("ok"), head(rn)], nth(0, data), nth(1, data), kstk, tail(rn))
        else:
            rn = xa_air_l_emit_nil(st)
            rl = xa_air_l_build_list_loop(reverse(vnames), head(rn), tail(rn))
            return xa_air_l_return([sym("ok"), head(rl)], nth(0, data), nth(1, data), kstk, tail(rl))
    elif al_eq(tag, sym("prim-cat")):
        if (vnames is None):
            r = xa_air_l_emit_str_const("", st)
            return xa_air_l_return([sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
        elif (tail(vnames) is None):
            re = xa_air_l_emit_str_const("", st)
            rc = xa_air_l_emit1(
                "s",
                "val",
                "h.str.cat",
                [[sym("var"), head(vnames)], [sym("var"), head(re)]],
                tail(re)
            )
            return xa_air_l_return([sym("ok"), head(rc)], nth(0, data), nth(1, data), kstk, tail(rc))
        else:
            r = xa_air_l_emit1("v", "val", "h.str.cat", xa_air_l_map_vars(vnames, None), st)
            return xa_air_l_return([sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
    elif al_eq(tag, sym("prim-map")):
        rm = xa_air_l_emit1("m", "val", "call.rt", [[sym("imm-sym"), "rt_b_make_map"]], st)
        rp = xa_air_l_build_map_loop(vnames, head(rm), tail(rm))
        return xa_air_l_return([sym("ok"), head(rp)], nth(0, data), nth(1, data), kstk, tail(rp))
    else:
        return None

# Foreign and external call completion for finished call arguments, including error traps.
# local
def xa_air_l_finish_args_ffi_ext(tag, data, vnames, kstk, st):
    if al_eq(tag, sym("prim-ffi-null-ptr")):
        r = xa_air_l_emit_int(0, st)
        return xa_air_l_return([sym("ok"), head(r)], nth(0, data), nth(1, data), kstk, tail(r))
    elif al_eq(tag, sym("prim-ffi-ptr-null-p")):
        rz = xa_air_l_emit_int(0, st)
        rc = xa_air_l_emit1("c", "b1", "h.eq", [[sym("var"), head(vnames)], [sym("var"), head(rz)]], tail(rz))
        rb = xa_air_l_b1_to_val(head(rc), tail(rc))
        return xa_air_l_return([sym("ok"), head(rb)], nth(0, data), nth(1, data), kstk, tail(rb))
    elif al_eq(tag, sym("call-ext")):
        csym = nth(0, data)
        params = nth(1, data)
        rty = nth(2, data)
        in_tail = nth(3, data)
        want_mv = nth(4, data)
        st0 = xa_air_l_emit_ffi_sb_gate(xa_air_l_st_add_cap(st, 512))
        mr = xa_air_l_ext_marshal_args(vnames, params, None, 0, st0)
        raw_ops = nth(0, mr)
        cstr_cnt = nth(1, mr)
        st1 = nth(2, mr)
        cargs = cons([sym("imm-sym"), csym], cons([sym("imm-i"), 0], raw_ops))
        attrs = [["cap", "ffi"]]
        cr = xa_air_l_ext_emit_call(rty, cargs, attrs, st1)
        raw_ret = head(cr)
        st2 = xa_air_l_ext_emit_cleanups(cstr_cnt, tail(cr))
        ur = xa_air_l_ext_unmarshal_ret(rty, raw_ret, st2)
        return xa_air_l_return([sym("ok"), head(ur)], in_tail, want_mv, kstk, tail(ur))
    elif al_eq(tag, sym("prim-error")):
        if (vnames is None):
            rm = xa_air_l_emit_str_const("error", st)
            st1 = xa_air_l_close_blk(
                xa_air_mk_term("trap", [[sym("imm-sym"), "user"], [sym("var"), head(rm)]], None, None),
                tail(rm)
            )
            return xa_air_l_cont([sym("term")], kstk, st1)
        else:
            st1 = xa_air_l_close_blk(
                xa_air_mk_term("trap", cons([sym("imm-sym"), "user"], xa_air_l_map_vars(vnames, None)), None, None),
                st
            )
            return xa_air_l_cont([sym("term")], kstk, st1)
    else:
        return None

# Raw struct and element reference completion for finished call arguments, using checked or known offsets.
# local
def xa_air_l_finish_args_raw(tag, data, vnames, kstk, st):
    if al_eq(tag, sym("raw-f64-struct")):
        r = xa_air_l_emit_raw_f64_struct(nth(0, data), vnames, st)
        return xa_air_l_return([sym("ok"), head(r)], nth(1, data), nth(2, data), kstk, tail(r))
    elif al_eq(tag, sym("raw-i64-struct")):
        r = xa_air_l_emit_raw_i64_struct(nth(0, data), vnames, st)
        return xa_air_l_return([sym("ok"), head(r)], nth(1, data), nth(2, data), kstk, tail(r))
    elif al_eq(tag, sym("raw-f64-ref")):
        ci = nth(0, data)
        if numberp(ci):
            r = (
                xa_air_l_emit_raw_known_f64_ref(nth(0, vnames), ci, st)
                if al_truthy(nth(3, data))
                else xa_air_l_emit_raw_checked_ref(120, nth(0, vnames), ci, st)
            )
            return xa_air_l_return([sym("ok"), head(r)], nth(1, data), nth(2, data), kstk, tail(r))
        else:
            r = xa_air_l_emit1(
                "rr",
                "val",
                "call.rt",
                cons([sym("imm-sym"), "rt_b_vec_ref"], xa_air_l_map_vars(vnames, None)),
                st
            )
            return xa_air_l_return([sym("ok"), head(r)], nth(1, data), nth(2, data), kstk, tail(r))
    elif al_eq(tag, sym("raw-i64-ref")):
        ci = nth(0, data)
        if numberp(ci):
            r = (
                xa_air_l_emit_raw_known_i64_ref(nth(0, vnames), ci, st)
                if al_truthy(nth(3, data))
                else xa_air_l_emit_raw_checked_ref(152, nth(0, vnames), ci, st)
            )
            return xa_air_l_return([sym("ok"), head(r)], nth(1, data), nth(2, data), kstk, tail(r))
        else:
            r = xa_air_l_emit1(
                "rr",
                "val",
                "call.rt",
                cons([sym("imm-sym"), "rt_b_vec_ref"], xa_air_l_map_vars(vnames, None)),
                st
            )
            return xa_air_l_return([sym("ok"), head(r)], nth(1, data), nth(2, data), kstk, tail(r))
    else:
        return None

# True when `rt-name` is a provably non-allocating `ext-bytes` or `mut-bytes` runtime leaf eligible for `(attr nogc t)`.
# local
def xa_air_l_ext_bytes_nogc_rt_p(rt_name):
    return (
        al_equal(rt_name, "rt_ext_bytes_len") or
        (
            al_equal(rt_name, "rt_ext_bytes_u8_at") or
            (
                al_equal(rt_name, "rt_ext_bytes_u16_at") or
                (
                    al_equal(rt_name, "rt_ext_bytes_u32_at") or
                    (
                        al_equal(rt_name, "rt_ext_bytes_eq") or
                        (
                            al_equal(rt_name, "rt_ext_bytes_eq_str_at") or
                            (
                                al_equal(rt_name, "rt_ext_bytes_cmp_str_range") or
                                (
                                    al_equal(rt_name, "rt_ext_bytes_crc32c") or
                                    (
                                        al_equal(rt_name, "rt_mut_bytes_len") or
                                        (
                                            al_equal(rt_name, "rt_mut_bytes_u8_at") or
                                            (
                                                al_equal(rt_name, "rt_mut_bytes_u16_at") or
                                                (
                                                    al_equal(rt_name, "rt_mut_bytes_u32_at") or
                                                    (
                                                        al_equal(rt_name, "rt_mut_bytes_set_u8") or
                                                        (
                                                            al_equal(rt_name, "rt_mut_bytes_set_u16") or
                                                            (
                                                                al_equal(rt_name, "rt_mut_bytes_set_u32") or
                                                                (
                                                                    al_equal(rt_name, "rt_mut_bytes_set_i64") or
                                                                    (
                                                                        al_equal(rt_name, "rt_mut_bytes_fill") or
                                                                        (
                                                                            al_equal(rt_name, "rt_mut_bytes_copy_from") or
                                                                            (
                                                                                al_equal(rt_name, "rt_mut_bytes_swizzle4") or
                                                                                (
                                                                                    al_equal(rt_name, "rt_mut_bytes_color_conv") or
                                                                                    (
                                                                                        al_equal(rt_name, "rt_mut_bytes_png_unfilter") or
                                                                                        al_equal(rt_name, "rt_mut_bytes_yuv420_to_rgba")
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

# Runtime call completion for finished call arguments, choosing tail, multi-value, FFI, and plain call emission.
# local
def xa_air_l_finish_args_call_rt(data, vnames, kstk, st):
    rt_name = nth(0, data)
    cap = nth(1, data)
    in_tail = nth(2, data)
    want_mv = nth(3, data)
    xattrs0 = xa_air_l_nth_or_nil(data, 4)
    xattrs = (cons(["nogc", True], xattrs0) if al_truthy(xa_air_l_ext_bytes_nogc_rt_p(rt_name)) else xattrs0)
    attrs = (xattrs if (cap is None) else cons(["cap", cap], xattrs))
    st1 = (st if (cap is None) else xa_air_l_st_add_cap(st, xa_air_cap_bit(cap)))
    mv_rt_p = (
        al_equal(rt_name, "rt_b_apply") or
        (al_equal(rt_name, "rt_b_funcall") or al_equal(rt_name, "rt_ffi_f64_dot_norm_ptr"))
    )
    rcnt = xa_air_l_st_retcnt(st1)
    eff_mv0 = (
        xa_air_l_retcnt_capacity(rcnt)
        if (al_truthy(in_tail) and (xa_air_l_retcnt_capacity(rcnt) > want_mv))
        else want_mv
    )
    eff_mv = (2 if (al_equal(rt_name, "rt_ffi_f64_dot_norm_ptr") and (eff_mv0 < 2)) else eff_mv0)
    call_args = cons([sym("imm-sym"), rt_name], xa_air_l_map_vars(vnames, None))
    tg = xa_air_l_tail_retguard_kind(st1)
    tg_ok = (al_bool((tg is None)) or stringp(tg))
    if (al_equal(rt_name, "rt_ffi_ext_bytes_wrap") and
        al_truthy(xa_sb_has_p(" ?wasm", xa_air_l_st_fnsigs(st1)))):
        return xa_air_l_cont([sym("err"), "ffi-ext-bytes-wrap is not supported on wasm32"], kstk, st1)
    elif (al_equal(rt_name, "rt_b_funcall") and pairp(vnames) and (xa_list_len(tail(vnames)) > 1030)):
        return xa_air_l_cont([sym("err"), "Too many call arguments (max 1030)"], kstk, st1)
    elif (al_equal(rt_name, "rt_b_funcall") and
        pairp(vnames) and
        al_truthy(in_tail) and
        al_truthy(tg_ok) and
        al_num_eq(xa_air_l_st_adepth(st1), 0) and
        (xa_air_l_st_cstack(st1) is None)):
        a0 = ([["pure", True]] if (cap is None) else None)
        a1 = (cons(["ret-guard", tg], a0) if stringp(tg) else a0)
        st2 = xa_air_l_close_blk(xa_air_mk_term("tailcall.clo", xa_air_l_map_vars(vnames, None), None, a1), st1)
        return xa_air_l_cont([sym("term")], kstk, st2)
    elif (al_truthy(mv_rt_p) and
        al_truthy(in_tail) and
        al_truthy(tg_ok) and
        al_num_eq(xa_air_l_st_adepth(st1), 0) and
        (xa_air_l_st_cstack(st1) is None)):
        a1 = (cons(["ret-guard", tg], attrs) if stringp(tg) else attrs)
        st2 = xa_air_l_close_blk(xa_air_mk_term("tailcall.rt", call_args, None, a1), st1)
        return xa_air_l_cont([sym("term")], kstk, st2)
    elif (al_truthy(mv_rt_p) and (eff_mv > 8)):
        return xa_air_l_cont([sym("err"), "air-lower: call.rt exceeds max 8 return values"], kstk, st1)
    elif (al_truthy(mv_rt_p) and (eff_mv > 1)):
        r = xa_air_l_emit_mv("r", eff_mv, "call.rt", call_args, attrs, st1)
        return xa_air_l_return([sym("mv"), head(r), None, "call"], in_tail, want_mv, kstk, tail(r))
    elif (al_truthy(xa_air_l_ffi_inline_p(rt_name)) and
        (not (al_equal(rt_name, "rt_ffi_ptr_add") and
            al_truthy(xa_sb_has_p(" ?wasm", xa_air_l_st_fnsigs(st1)))))):
        r = xa_air_l_emit_ffi_scalar(rt_name, vnames, st1)
        return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    else:
        svr = xa_vlin_sv_try_call_rt(rt_name, vnames, st1)
        if (not (svr is None)):
            return xa_air_l_return([sym("ok"), head(svr)], in_tail, want_mv, kstk, tail(svr))
        else:
            r = xa_air_l_emit1_attrs("r", "val", "call.rt", call_args, attrs, st1)
            st2 = xa_vlin_sv_note_rt_res(rt_name, vnames, head(r), tail(r))
            return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, st2)

# Direct function call completion for finished call arguments, covering self tail calls, guarded tail calls, and multi-value returns.
# local
def xa_air_l_finish_args_call_fn(data, vnames, kstk, st):
    fname = nth(0, data)
    retcnt = nth(1, data)
    fcaps = nth(2, data)
    in_tail = nth(3, data)
    want_mv = nth(4, data)
    callee_rg = nth(5, data)
    rcc = nth(7, data)
    st00 = xa_air_l_st_add_cap(st, fcaps)
    eff_tail = (
        (
            al_bool(al_num_eq(xa_air_l_st_adepth(st00), 0)) and
            al_bool((xa_air_l_st_cstack(st00) is None))
        )
        if al_truthy(in_tail)
        else None
    )
    has_rg = al_bool((not al_truthy(xa_air_l_ret_guards_covered_p(xa_air_l_st_retguards(st00), callee_rg))))
    self_tgt = xa_air_l_st_selftgt(st00)
    self_p = (
        (
            al_equal(fname, xa_air_l_st_fn(st00)) and
            al_bool(al_num_eq(xa_list_len(vnames), xa_air_l_st_arity(st00)))
        )
        if al_truthy(eff_tail)
        else None
    )
    cvr = (
        cons(xa_air_l_map_vars(vnames, None), st00)
        if ((rcc is None) or al_truthy(self_p))
        else xa_air_l_rcc_conv_args(vnames, head(rcc), st00, None)
    )
    vargs = head(cvr)
    st0 = tail(cvr)
    callee_rty = ("val" if (rcc is None) else tail(rcc))
    rty_ok = al_equal(callee_rty, xa_air_l_rcc_cur_rty(st0))
    tg = xa_air_l_tail_retguard_kind(st0)
    bm = xa_bor_utbl_bmask(
        xa_air_l_dual_root(fname, xa_air_l_st_fnsigs(st0)),
        xa_air_l_nth_or_nil(xa_air_l_st_fbip(st0), 5)
    )
    battrs = ([["bmask", bm]] if (bm > 0) else None)
    if (xa_list_len(vnames) > 1030):
        return xa_air_l_cont([sym("err"), "Too many call arguments (max 1030)"], kstk, st0)
    elif (retcnt > 8):
        return xa_air_l_cont(
            [sym("err"), ("air-lower: call exceeds max 8 return values calling " + fname)],
            kstk,
            st0
        )
    elif al_truthy(self_p):
        pguards = xa_air_l_st_pguards(st0)
        pgr = (
            cons(vnames, st0)
            if (pguards is None)
            else xa_air_l_apply_pguards_loop(vnames, pguards, st0, None)
        )
        sr = (
            cons(xa_air_l_map_vars(head(pgr), None), tail(pgr))
            if (rcc is None)
            else xa_air_l_rcc_conv_args(head(pgr), head(rcc), tail(pgr), None)
        )
        cvargs = head(sr)
        return xa_air_l_cont([sym("term")], kstk, xa_air_l_s1_self_jump(vnames, cvargs, self_tgt, tail(sr)))
    elif (pairp(xa_air_l_nth_or_nil(data, 8)) and
        al_num_eq(retcnt, 1) and
        (rcc is None) and
        al_num_eq(xa_list_len(vnames), 1)):
        r = xa_air_l_emit_sacc_inline(fname, xa_air_l_nth_or_nil(data, 8), head(vnames), st0)
        return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    elif (al_num_eq(retcnt, 1) and
        (rcc is None) and
        al_num_eq(xa_list_len(vnames), 3) and
        al_truthy(xa_air_l_std_getor_call_p(fname, xa_air_l_st_fnsigs(st0)))):
        r = xa_air_l_emit1_attrs(
            "r",
            "val",
            "call",
            cons([sym("imm-sym"), fname], vargs),
            [["std-getor", True]],
            st0
        )
        return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    elif (al_truthy(eff_tail) and
        (not al_truthy(has_rg)) and
        al_truthy(rty_ok) and
        (al_num_eq(retcnt, xa_air_l_st_retcnt(st0)) or
            ((retcnt >= 0) and ((xa_air_l_st_retcnt(st0) < 0) or (retcnt <= xa_air_l_st_retcnt(st0)))))):
        st1 = xa_air_l_close_blk(
            xa_air_mk_term("tailcall", cons([sym("imm-sym"), fname], vargs), None, None),
            st0
        )
        return xa_air_l_cont([sym("term")], kstk, st1)
    elif (al_truthy(eff_tail) and stringp(tg) and al_truthy(rty_ok)):
        st1 = xa_air_l_close_blk(
            xa_air_mk_term("tailcall", cons([sym("imm-sym"), fname], vargs), None, [["ret-guard", tg]]),
            st0
        )
        return xa_air_l_cont([sym("term")], kstk, st1)
    elif al_num_eq(retcnt, 0):
        st1 = (
            xa_air_l_emit_0("call", cons([sym("imm-sym"), fname], vargs), st0)
            if (battrs is None)
            else xa_air_l_emit_inst(
                xa_air_mk_inst(None, "call", cons([sym("imm-sym"), fname], vargs), None, None, battrs),
                st0
            )
        )
        return xa_air_l_return([sym("mv"), None], in_tail, want_mv, kstk, st1)
    elif (al_num_eq(retcnt, 1) and al_equal(callee_rty, "f64")):
        r = xa_air_l_emit1_attrs("rf", "f64", "call", cons([sym("imm-sym"), fname], vargs), battrs, st0)
        b = xa_air_l_emit1_facts("r", "val", "h.f64.box", [[sym("var"), head(r)]], [["kind", "f64"]], tail(r))
        return xa_air_l_return([sym("ok"), head(b)], in_tail, want_mv, kstk, tail(b))
    elif al_num_eq(retcnt, 1):
        rg0 = (head(callee_rg) if (pairp(callee_rg) and (tail(callee_rg) is None)) else None)
        r = xa_air_l_emit_call1_attrs(fname, vargs, rg0, battrs, st0)
        return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, xa_vlin_sv_note_retguard(head(r), rg0, xa_air_l_sacc_note(head(r), rg0, tail(r))))
    else:
        r = xa_air_l_emit_mv(
            "r",
            xa_air_l_retcnt_capacity(retcnt),
            "call",
            cons([sym("imm-sym"), fname], vargs),
            (cons(["mv-exact", True], battrs) if (al_truthy(nth(6, data)) and (retcnt >= 2)) else battrs),
            st0
        )
        return xa_air_l_return([sym("mv"), head(r), None, ("call" if (retcnt < 0) else None)], in_tail, want_mv, kstk, tail(r))

# Verifier-valid fact a single-value return guard descriptor proves for every value its callee returns, or nil.
def xa_air_l_retguard_fact(rg0):
    if stringp(rg0):
        if al_equal(rg0, "fix"):
            return "fix"
        elif al_truthy(xa_air_l_gk_int_p(rg0)):
            return None
        elif (not (xa_air_kind_info(rg0) is None)):
            return ["kind", rg0]
        else:
            return None
    elif pairp(rg0):
        if (al_eq(head(rg0), sym("tup")) or
            al_eq(head(rg0), sym("struct")) or
            al_eq(head(rg0), sym("adt")) or
            al_eq(head(rg0), sym("pvec"))):
            return ["kind", "vec"]
        elif al_eq(head(rg0), sym("tvec")):
            return ["kind", nth(1, rg0)]
        elif al_truthy(xa_air_l_gk_rec_p(rg0)):
            return ["kind", "map"]
        elif al_eq(head(rg0), sym("raw-f64-struct")):
            return ["kind", "raw-f64-struct"]
        elif al_eq(head(rg0), sym("raw-i64-struct")):
            return ["kind", "raw-i64-struct"]
        elif (al_truthy(xa_air_l_gk_symlit_p(rg0)) or
            (al_truthy(xa_air_l_gk_or_p(rg0)) and al_truthy(xa_air_l_cw_all_symlit_p(tail(rg0))))):
            return ["kind", "symbol"]
        else:
            return None
    else:
        return None

# Emit a direct single-value `call` whose result carries the fact its callee's return guard `rg0` proves, plus `attrs`.
def xa_air_l_emit_call1_attrs(fname, vargs, rg0, attrs, st):
    rfact = xa_air_l_retguard_fact(rg0)
    cargs = cons([sym("imm-sym"), fname], vargs)
    if (attrs is None):
        if (rfact is None):
            return xa_air_l_emit1("r", "val", "call", cargs, st)
        else:
            return xa_air_l_emit1_facts("r", "val", "call", cargs, [rfact], st)
    elif (rfact is None):
        return xa_air_l_emit1_attrs("r", "val", "call", cargs, attrs, st)
    else:
        vr = xa_air_l_fresh_val_loop("r", xa_air_l_st_vid(st), xa_air_l_st_used(st))
        vn = head(vr)
        ins = xa_air_mk_inst([[vn, "val"]], "call", cargs, [rfact], None, attrs)
        return cons(vn, xa_air_l_st_set_vid_inst(st, tail(vr), ins))

# Emit a direct single-value `call` whose result carries the fact its callee's return guard `rg0` proves.
def xa_air_l_emit_call1(fname, vargs, rg0, st):
    return xa_air_l_emit_call1_attrs(fname, vargs, rg0, None, st)

# Key of the known-struct map entry proving that SSA value `v` is an exact boxed struct `(nf . tag)`.
def xa_air_l_sacc_key(v):
    return (v + " st")

# Record that SSA value `v` passed the boxed struct guard `rg0` (a `(struct nf tag)` descriptor), so later -O2
# accessor inlining on `v` skips its shape test; any other descriptor leaves the state unchanged.
def xa_air_l_sacc_note(v, rg0, st):
    if (stringp(v) and pairp(rg0) and al_eq(head(rg0), sym("struct"))):
        km = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 2)
        return xa_air_l_st_set_fbip_at(
            st,
            2,
            xa_sb_put(xa_air_l_sacc_key(v), cons(nth(1, rg0), nth(2, rg0)), ({} if (km is None) else km))
        )
    else:
        return st

# True when SSA value `v` is proven to be a boxed struct with `nf` fields and tag `tag` in the current function.
def xa_air_l_sacc_proven_p(v, nf, tag, st):
    km = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 2)
    hit = (None if ((km is None) or (not stringp(v))) else xa_sb_get_val(xa_air_l_sacc_key(v), km))
    return (pairp(hit) and (al_equal(head(hit), nf) and al_equal(tail(hit), tag)))

# Refine field value `v` at the head of the block its return-guard test `rg0` passed into with the fact that guard
# proves (pinned `h.refine`), so the accessor's join keeps it. Returns `(value . st)`.
def xa_air_l_sacc_refine_field(v, rg0, st):
    f = xa_air_l_retguard_fact(rg0)
    if (f is None):
        return cons(v, st)
    else:
        return xa_air_l_emit1("sarf", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), f]], st)

# Load field slot `k` of `obj` (a value of `vec` kind) into a fresh block: the current block jumps to it and its
# leading pinned `h.refine` gives the constant-offset load an in-bounds `vec` base. Returns `(field . st)`.
def xa_air_l_sacc_load(obj, k, st):
    bf = xa_air_l_fresh_blk("safl_", st)
    st1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_l_open_blk(head(bf), None, None, __th_2)
            )(xa_air_l_close_blk(xa_air_mk_term("jump", [[sym("blk-ref"), head(bf), None]], None, None), __th_1))
    )(tail(bf))
    rr = xa_air_l_emit1(
        "sar",
        "val",
        "h.refine",
        [[sym("var"), obj], [sym("imm-fact"), ["kind", "vec"]]],
        st1
    )
    return xa_air_l_emit1(
        "saf",
        "val",
        "l.load",
        [[sym("imm-type"), "val"], [sym("var"), head(rr)], [sym("imm-i"), al_wrap((11 + al_wrap((8 * k))))]],
        tail(rr)
    )

# Inline an accessor call on an `obj` proven to be its exact struct: a constant-offset load checked by the accessor's
# own return guard, whose failure raises the same `Type error` in place. Returns `(result . st)`.
def xa_air_l_emit_sacc_proven(k, rg0, obj, st):
    fr = xa_air_l_sacc_load(obj, k, st)
    gr = (fr if (rg0 is None) else xa_air_l_emit_one_retguard_nonopt(head(fr), rg0, tail(fr)))
    return cons(head(gr), xa_air_l_sacc_note(head(gr), rg0, tail(gr)))

# Inline an accessor call on an unproven `obj`: the accessor's struct shape test, a constant-offset load and its
# return-guard test; any failing test calls the accessor itself on a cold path, which raises exactly its own error.
# Returns `(result . st)`.
def xa_air_l_emit_sacc_checked(fname, k, nf, tag, rg0, obj, st):
    bfld = xa_air_l_fresh_blk("sash_", st)
    bok = xa_air_l_fresh_blk("saok_", tail(bfld))
    bslow = xa_air_l_fresh_blk("sasl_", tail(bok))
    bj = xa_air_l_fresh_blk("saj_", tail(bslow))
    sr = xa_air_l_emit_struct_retguard(obj, [sym("struct"), nf, tag], head(bfld), head(bslow), tail(bj))
    fr = xa_air_l_sacc_load(head(sr), k, xa_air_l_open_blk(head(bfld), None, None, tail(sr)))
    gr = (
        xa_air_l_emit_guard_jump(head(fr), head(bok), tail(fr))
        if (rg0 is None)
        else xa_air_l_emit_guard_test_br(head(fr), rg0, head(bok), head(bslow), tail(fr))
    )
    vr = xa_air_l_sacc_refine_field(head(fr), rg0, xa_air_l_open_blk(head(bok), None, None, tail(gr)))
    st1 = xa_air_l_close_blk(
        xa_air_mk_term("jump", [[sym("blk-ref"), head(bj), [[sym("var"), head(vr)]]]], None, None),
        tail(vr)
    )
    cr = xa_air_l_emit_call1(fname, [[sym("var"), obj]], rg0, xa_air_l_open_blk(head(bslow), None, ["cold"], st1))
    st2 = xa_air_l_close_blk(
        xa_air_mk_term("jump", [[sym("blk-ref"), head(bj), [[sym("var"), head(cr)]]]], None, None),
        tail(cr)
    )
    resr = xa_air_l_fresh_val("sav_", st2)
    st3 = xa_air_l_open_blk(head(bj), [[head(resr), "val", None]], None, tail(resr))
    return cons(head(resr), xa_air_l_sacc_note(head(resr), rg0, st3))

# Inline an -O2 call to the boxed struct field accessor `fname` described by `sacc` `(k nf tag rguards)` on `obj`,
# skipping the struct shape test when `obj` is proven to be that struct. Returns `(result . st)`.
def xa_air_l_emit_sacc_inline(fname, sacc, obj, st):
    k = nth(0, sacc)
    nf = nth(1, sacc)
    tag = nth(2, sacc)
    rgs = nth(3, sacc)
    rg0 = (head(rgs) if pairp(rgs) else None)
    if al_truthy(xa_air_l_sacc_proven_p(obj, nf, tag, st)):
        return xa_air_l_emit_sacc_proven(k, rg0, obj, st)
    else:
        return xa_air_l_emit_sacc_checked(fname, k, nf, tag, rg0, obj, st)

# Closure call completion for finished call arguments, choosing tail, multi-value, and plain closure call emission.
# local
def xa_air_l_finish_args_call_clo(data, vnames, kstk, st):
    in_tail = nth(0, data)
    want_mv = nth(1, data)
    pure_ok = xa_air_l_pure_clo_ok_p(st)
    st0 = (st if al_truthy(pure_ok) else xa_air_l_st_add_cap(st, 256))
    eff_tail = (
        (al_bool(al_num_eq(xa_air_l_st_adepth(st0), 0)) and al_bool((xa_air_l_st_cstack(st0) is None)))
        if al_truthy(in_tail)
        else None
    )
    tg = xa_air_l_tail_retguard_kind(st0)
    vargs = xa_air_l_map_vars(vnames, None)
    cattrs = xa_air_l_clo_call_attrs(st0)
    if (pairp(vnames) and (xa_list_len(tail(vnames)) > 1030)):
        return xa_air_l_cont([sym("err"), "Too many call arguments (max 1030)"], kstk, st0)
    elif (want_mv > 8):
        return xa_air_l_cont([sym("err"), "air-lower: h.mv.call exceeds max 8 return values"], kstk, st0)
    elif (al_truthy(eff_tail) and ((tg is None) or stringp(tg))):
        tattrs = (cons(["ret-guard", tg], cattrs) if stringp(tg) else cattrs)
        st1 = xa_air_l_close_blk(xa_air_mk_term("tailcall.clo", vargs, None, tattrs), st0)
        return xa_air_l_cont([sym("term")], kstk, st1)
    elif (want_mv > 1):
        r = xa_air_l_emit_mv("r", want_mv, "h.mv.call", vargs, cattrs, st0)
        return xa_air_l_return([sym("mv"), head(r), None, "call"], in_tail, want_mv, kstk, tail(r))
    else:
        r = xa_air_l_emit1_attrs("r", "val", "call.clo", vargs, cattrs, st0)
        return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))

# Emit the AIR-H instruction or terminator for a planned primitive, raw-struct op, direct call, runtime
# call, or closure call after all arguments are evaluated.
def xa_air_l_finish_args(tag, data, vnames, env, kstk, st):
    if (al_eq(tag, sym("values")) or
        al_eq(tag, sym("prim-h")) or
        al_eq(tag, sym("prim-pair2")) or
        al_eq(tag, sym("prim-null")) or
        al_eq(tag, sym("prim-is")) or
        al_eq(tag, sym("val-cmp"))):
        return xa_air_l_finish_args_simple(tag, data, vnames, kstk, st)
    elif (al_eq(tag, sym("prim-add")) or
        al_eq(tag, sym("prim-sub")) or
        al_eq(tag, sym("prim-mul")) or
        al_eq(tag, sym("prim-div")) or
        al_eq(tag, sym("prim-fxsub"))):
        return xa_air_l_finish_args_arith(tag, data, vnames, kstk, st)
    elif (al_eq(tag, sym("prim-list")) or al_eq(tag, sym("prim-cat")) or al_eq(tag, sym("prim-map"))):
        return xa_air_l_finish_args_coll(tag, data, vnames, kstk, st)
    elif al_eq(tag, sym("prim-call-rt")):
        return xa_air_l_finish_args_call_rt(data, vnames, kstk, st)
    elif (al_eq(tag, sym("prim-ffi-null-ptr")) or
        al_eq(tag, sym("prim-ffi-ptr-null-p")) or
        al_eq(tag, sym("call-ext")) or
        al_eq(tag, sym("prim-error"))):
        return xa_air_l_finish_args_ffi_ext(tag, data, vnames, kstk, st)
    elif (al_eq(tag, sym("raw-f64-struct")) or
        al_eq(tag, sym("raw-i64-struct")) or
        al_eq(tag, sym("raw-f64-ref")) or
        al_eq(tag, sym("raw-i64-ref"))):
        return xa_air_l_finish_args_raw(tag, data, vnames, kstk, st)
    elif al_eq(tag, sym("call-fn")):
        return xa_air_l_finish_args_call_fn(data, vnames, kstk, st)
    else:
        return xa_air_l_finish_args_call_clo(data, vnames, kstk, st)

# Evaluate call argument expressions left-to-right via the continuation stack and append pre-evaluated
# trailing values (used by `->>`).
def xa_air_l_eval_args_last(exprs, last_vs, env, tag, data, kstk, st):
    if (exprs is None):
        return xa_air_l_finish_args(tag, data, last_vs, env, kstk, st)
    else:
        return xa_air_l_eval(
            head(exprs),
            env,
            None,
            1,
            cons([sym("args-next"), tail(exprs), env, None, tag, data, last_vs], kstk),
            st
        )

# Evaluate call argument expressions left-to-right before dispatching to `xa-air-l-finish-args`.
def xa_air_l_eval_args(exprs, env, tag, data, kstk, st):
    return xa_air_l_eval_args_last(exprs, None, env, tag, data, kstk, st)

# Check whether a symbol passed as the callee to `apply`/`funcall` resolves to a statically known user
# function or non-higher-order builtin whose exact capabilities are verified directly on `h.clo.new`.
def xa_air_l_direct_callee_sym_p(s, env, fn_sigs):
    if ((not symbolp(s)) or al_eq(s, True)):
        return None
    else:
        raw = symbol_to_string(s)
        is_alias = xa_bi_alias_p(raw)
        nm = (xa_bi_name(raw) if al_truthy(is_alias) else raw)
        if al_truthy(is_alias):
            return (al_bool((xa_fncap_ho_kind(nm) is None)) if al_truthy(xa_air_l_builtin_sym_p(nm)) else None)
        elif al_truthy(xa_sb_has_p(nm, env)):
            return None
        elif al_truthy(xa_sb_has_p(nm, fn_sigs)):
            return True
        elif al_truthy(xa_air_l_builtin_sym_p(nm)):
            return al_bool((xa_fncap_ho_kind(nm) is None))
        else:
            return None

# Check whether a `funcall`/`apply` callee expression is a statically known non-HO symbol or unshadowed inline
# `lambda` whose capabilities are checked directly on its `h.clo.new`.
def xa_air_l_direct_callee_p(s, env, fn_sigs):
    return al_or(
        xa_air_l_direct_callee_sym_p(s, env, fn_sigs),
        lambda: (
            (
                (
                    (xa_air_l_kw_free_p("lambda", env, fn_sigs) if pairp(tail(s)) else None)
                    if al_truthy(xa_air_l_sym_eq(head(s), "lambda"))
                    else None
                )
                if al_truthy(xa_air_proper_list_p(s))
                else None
            )
            if pairp(s)
            else None
        )
    )

# Format a compile-time call arity mismatch error.
def xa_air_l_arity_err(name, lo, hi, argc):
    return xa_air_err(("Arity mismatch: " + (name + (" expects " + (((number_to_string(lo) + (" argument" if al_num_eq(lo, 1) else " arguments")) if al_num_eq(lo, hi) else (("at least " + (number_to_string(lo) + (" argument" if al_num_eq(lo, 1) else " arguments"))) if (hi < 0) else (number_to_string(lo) + (" to " + (number_to_string(hi) + " arguments"))))) + (", got " + number_to_string(argc)))))))

# Validate arity and select the AIR-H lowering plan (tag + metadata) for a builtin or runtime primitive call.
def xa_air_l_plan_builtin_opts(fn_name, argc, args, env, fn_sigs, in_tail, want_mv, pure_clo_ok):
    if (al_equal(fn_name, "not") or al_equal(fn_name, "null")):
        if (not al_num_eq(argc, 1)):
            return xa_air_l_arity_err(fn_name, 1, 1, argc)
        else:
            return xa_air_ok([sym("prim-null"), [in_tail, want_mv]])
    elif (not (xa_air_l_pred_kind(fn_name) is None)):
        if (not al_num_eq(argc, 1)):
            return xa_air_l_arity_err(fn_name, 1, 1, argc)
        else:
            return xa_air_ok([sym("prim-is"), [xa_air_l_pred_kind(fn_name), in_tail, want_mv]])
    elif (not (xa_air_l_cmp_op(fn_name) is None)):
        if (not al_num_eq(argc, 2)):
            return xa_air_l_arity_err(fn_name, 2, 2, argc)
        else:
            return xa_air_ok([sym("val-cmp"), [xa_air_l_cmp_op(fn_name), in_tail, want_mv]])
    elif al_equal(fn_name, "+"):
        return xa_air_ok([sym("prim-add"), [in_tail, want_mv]])
    elif al_equal(fn_name, "-"):
        if al_num_eq(argc, 0):
            return xa_air_l_arity_err(fn_name, 1, -1, argc)
        else:
            return xa_air_ok([sym("prim-sub"), [in_tail, want_mv]])
    elif al_equal(fn_name, "*"):
        return xa_air_ok([sym("prim-mul"), [in_tail, want_mv]])
    elif al_equal(fn_name, "/"):
        if (not al_num_eq(argc, 2)):
            return xa_air_l_arity_err(fn_name, 2, 2, argc)
        else:
            return xa_air_ok([sym("prim-div"), [in_tail, want_mv]])
    elif al_equal(fn_name, "fx-"):
        if ((argc < 1) or (argc > 2)):
            return xa_air_l_arity_err(fn_name, 1, 2, argc)
        else:
            return xa_air_ok([sym("prim-fxsub"), [in_tail, want_mv]])
    elif (not (xa_air_l_unary_h_op(fn_name) is None)):
        if (not al_num_eq(argc, 1)):
            return xa_air_l_arity_err(fn_name, 1, 1, argc)
        else:
            return xa_air_ok([sym("prim-h"), [xa_air_l_unary_h_op(fn_name), in_tail, want_mv]])
    elif (not (xa_air_l_compound_pair_ops(fn_name) is None)):
        if (not al_num_eq(argc, 1)):
            return xa_air_l_arity_err(fn_name, 1, 1, argc)
        else:
            ops = xa_air_l_compound_pair_ops(fn_name)
            return xa_air_ok([sym("prim-pair2"), [head(ops), tail(ops), in_tail, want_mv]])
    elif (not (xa_air_l_binary_h_op(fn_name) is None)):
        if (not al_num_eq(argc, 2)):
            return xa_air_l_arity_err(fn_name, 2, 2, argc)
        else:
            return xa_air_ok([sym("prim-h"), [xa_air_l_binary_h_op(fn_name), in_tail, want_mv]])
    elif (not (xa_air_l_ternary_h_op(fn_name) is None)):
        if (not al_num_eq(argc, 3)):
            return xa_air_l_arity_err(fn_name, 3, 3, argc)
        else:
            return xa_air_ok([sym("prim-h"), [xa_air_l_ternary_h_op(fn_name), in_tail, want_mv]])
    elif al_equal(fn_name, "list"):
        return xa_air_ok([sym("prim-list"), [in_tail, want_mv]])
    elif al_equal(fn_name, "vec"):
        return xa_air_ok([sym("prim-h"), ["h.vec.new", in_tail, want_mv]])
    elif (al_equal(fn_name, "cat") or al_equal(fn_name, "string-append")):
        return xa_air_ok([sym("prim-cat"), [in_tail, want_mv]])
    elif al_equal(fn_name, "map"):
        if (not al_num_eq((argc % 2), 0)):
            return xa_air_err("air-lower: map literal requires even number of args")
        else:
            return xa_air_ok([sym("prim-map"), [in_tail, want_mv]])
    elif al_equal(fn_name, "ffi-null-ptr"):
        if (not al_num_eq(argc, 0)):
            return xa_air_l_arity_err(fn_name, 0, 0, argc)
        else:
            return xa_air_ok([sym("prim-ffi-null-ptr"), [in_tail, want_mv]])
    elif al_equal(fn_name, "ffi-ptr-null?"):
        if (not al_num_eq(argc, 1)):
            return xa_air_l_arity_err(fn_name, 1, 1, argc)
        else:
            return xa_air_ok([sym("prim-ffi-ptr-null-p"), [in_tail, want_mv]])
    elif (al_equal(fn_name, "error") or al_equal(fn_name, "__xa_contract_fail")):
        return xa_air_ok([sym("prim-error"), None])
    elif (not (xa_air_l_rt_builtin(fn_name) is None)):
        bi = xa_air_l_rt_builtin(fn_name)
        mn = nth(0, bi)
        mx = nth(1, bi)
        rtn = nth(2, bi)
        cap0 = ("io" if al_truthy(xa_op_stdio_fd_call_p(fn_name, args)) else nth(3, bi))
        cap = (
            None
            if (al_equal(cap0, "dyn") and
                (al_truthy(pure_clo_ok) or
                    (pairp(args) and al_truthy(xa_air_l_direct_callee_p(head(args), env, fn_sigs)))))
            else cap0
        )
        if ((argc < mn) or ((mx >= 0) and (argc > mx))):
            return xa_air_l_arity_err(fn_name, mn, mx, argc)
        elif (al_equal(rtn, "rt_b_funcall") and (al_wrap((argc - 1)) > 1030)):
            return xa_air_err("Too many call arguments (max 1030)")
        else:
            return xa_air_ok([sym("prim-call-rt"), [rtn, cap, in_tail, want_mv]])
    else:
        if (xa_builtin_info(fn_name) is None):
            return xa_air_err(("Unbound variable: " + fn_name))
        else:
            return xa_air_err(("air-lower: unknown function " + fn_name))

# Plan a builtin call with `pure-clo-ok` disabled.
def xa_air_l_plan_builtin(fn_name, argc, args, env, fn_sigs, in_tail, want_mv):
    return xa_air_l_plan_builtin_opts(fn_name, argc, args, env, fn_sigs, in_tail, want_mv, None)

# Resolve a symbol call following Lisp-1 precedence: `__xa_b_` aliases, lexical bindings (closure call),
# user functions, then builtins.
def xa_air_l_plan_call_opts(fn_name, argc, args, env, fn_sigs, in_tail, want_mv, pure_clo_ok):
    if ((al_len(fn_name) > 0) and
        al_num_eq(al_at(fn_name, 0), 95) and
        al_truthy(xa_bi_alias_p(fn_name))):
        return xa_air_l_plan_builtin_opts(xa_bi_name(fn_name), argc, args, env, fn_sigs, in_tail, want_mv, pure_clo_ok)
    elif al_truthy(xa_sb_has_p(fn_name, env)):
        if (argc > 1030):
            return xa_air_err("Too many call arguments (max 1030)")
        else:
            return xa_air_ok([sym("call-clo-sym"), [in_tail, want_mv]])
    else:
        sig = xa_sb_get_val(fn_name, fn_sigs)
        if pairp(sig):
            arity = head(sig)
            t1 = tail(sig)
            retcnt = head(t1)
            t2 = tail(t1)
            fcaps = head(t2)
            t3 = tail(t2)
            t4 = (tail(t3) if pairp(t3) else None)
            t5 = (tail(t4) if pairp(t4) else None)
            t6 = (tail(t5) if pairp(t5) else None)
            if (not al_num_eq(argc, arity)):
                return xa_air_l_arity_err(fn_name, arity, arity, argc)
            elif (pairp(t6) and al_eq(head(t6), sym("extern-c"))):
                t7 = tail(t6)
                t8 = tail(t7)
                return xa_air_ok([sym("call-ext"), [head(t7), head(t8), head(tail(t8)), in_tail, want_mv]])
            elif (argc > 1030):
                return xa_air_err("Too many call arguments (max 1030)")
            else:
                wn = (head(tail(t6)) if (pairp(t6) and al_eq(head(t6), sym("dual")) and pairp(tail(t6))) else None)
                s3 = (t3 if (wn is None) else tail(tail(tail(xa_sb_get_val(wn, fn_sigs)))))
                s4 = tail(s3)
                s5 = tail(s4)
                s6 = (tail(s5) if pairp(s5) else None)
                return xa_air_ok(
                    [
                        sym("call-fn"),
                        [
                            (fn_name if (wn is None) else wn),
                            retcnt,
                            fcaps,
                            in_tail,
                            want_mv,
                            head(s3),
                            head(s4),
                            (head(s5) if pairp(s5) else None),
                            (head(tail(s6)) if (pairp(s6) and al_eq(head(s6), sym("sacc")) and pairp(tail(s6))) else None)
                        ]
                    ]
                )
        elif (al_equal(fn_name, "t") or al_equal(fn_name, "nil")):
            if (argc > 1030):
                return xa_air_err("Too many call arguments (max 1030)")
            else:
                return xa_air_ok([sym("call-clo-sym"), [in_tail, want_mv]])
        else:
            return xa_air_l_plan_builtin_opts(fn_name, argc, args, env, fn_sigs, in_tail, want_mv, pure_clo_ok)

# Plan a symbol call with `pure-clo-ok` disabled.
def xa_air_l_plan_call(fn_name, argc, args, env, fn_sigs, in_tail, want_mv):
    return xa_air_l_plan_call_opts(fn_name, argc, args, env, fn_sigs, in_tail, want_mv, None)

# Lower one `->>` pipeline step by planning the step callee with the threaded value appended as its
# final argument.
def xa_air_l_eval_thread_step(step, last_v, env, in_tail, want_mv, kstk, st):
    hd = (step if symbolp(step) else head(step))
    explicit_args = (None if symbolp(step) else tail(step))
    argc = al_wrap((xa_list_len(explicit_args) + 1))
    if (not symbolp(hd)):
        return xa_air_l_eval_args_last(cons(hd, explicit_args), [last_v], env, sym("call-clo"), [in_tail, want_mv], kstk, st)
    else:
        fn_name = symbol_to_string(hd)
        pr = xa_air_l_plan_call_opts(fn_name, argc, explicit_args, env, xa_air_l_st_fnsigs(st), in_tail, want_mv, xa_air_l_pure_clo_ok_p(st))
        if al_truthy(xa_air_err_p(pr)):
            return xa_air_l_cont([sym("err"), tail(pr)], kstk, st)
        else:
            plan = tail(pr)
            tag = nth(0, plan)
            data = nth(1, plan)
            if al_eq(tag, sym("call-clo-sym")):
                return xa_air_l_eval_args_last(cons(hd, explicit_args), [last_v], env, sym("call-clo"), data, kstk, st)
            else:
                return xa_air_l_eval_args_last(explicit_args, [last_v], env, tag, data, kstk, st)

# Push all elements of a list onto an iterative AST scan worklist, optionally pairing each with an extra
# tag/context.
def xa_air_l_push_list_items(xs, item_tag, extra, acc):
    if (xs is None):
        return acc
    else:
        return xa_air_l_push_list_items(tail(xs), item_tag, extra, cons((head(xs) if (item_tag is None) else [head(xs), extra]), acc))

# Queue pair children of `xs` while validating proper-list termination in one pass, returning `orig` if improper.
# local
def xa_air_l_push_setq_proper(xs, orig, acc):
    if (xs is None):
        return acc
    elif (not pairp(xs)):
        return orig
    else:
        e = head(xs)
        return xa_air_l_push_setq_proper(tail(xs), orig, (cons(e, acc) if pairp(e) else acc))

# Queue all `cond` clause test and body forms onto the `__xa_setq` scanner worklist.
def xa_air_l_push_cond_scan(cls, acc):
    if (cls is None):
        return acc
    else:
        cl = head(cls)
        return xa_air_l_push_cond_scan(tail(cls), (xa_air_l_push_setq_proper(cl, acc, acc) if pairp(cl) else acc))

# Queue all `case` clause body forms onto the `__xa_setq` scanner worklist.
def xa_air_l_push_case_scan(cls, acc):
    if (cls is None):
        return acc
    else:
        cl = head(cls)
        return xa_air_l_push_case_scan(tail(cls), (xa_air_l_push_setq_proper(tail(cl), acc, acc) if pairp(cl) else acc))

# Find `__xa_setq` targets without descending into quoted data or nested lambdas.
def xa_air_l_scan_setq_loop(stk, acc):
    if (stk is None):
        return acc
    else:
        e = head(stk)
        rem = tail(stk)
        if (not pairp(e)):
            return xa_air_l_scan_setq_loop(rem, acc)
        elif (not symbolp(head(e))):
            return xa_air_l_scan_setq_loop(xa_air_l_push_setq_proper(e, rem, rem), acc)
        else:
            hn = head(e)
            args = tail(e)
            if (al_eq(hn, sym("quote")) or al_eq(hn, sym("lambda")) or al_eq(hn, sym("__xa_vec_lit"))):
                return xa_air_l_scan_setq_loop(rem, acc)
            elif al_eq(hn, sym("__xa_setq")):
                if (not al_truthy(xa_air_proper_list_p(args))):
                    return xa_air_l_scan_setq_loop(rem, acc)
                else:
                    nm = (symbol_to_string(head(args)) if (pairp(args) and symbolp(head(args))) else None)
                    nacc = (acc if (nm is None) else xa_sb_put(nm, True, acc))
                    rhs = nth(1, args)
                    return xa_air_l_scan_setq_loop((cons(rhs, rem) if pairp(rhs) else rem), nacc)
            elif al_eq(hn, sym("case")):
                if (not al_truthy(xa_air_proper_list_p(args))):
                    return xa_air_l_scan_setq_loop(rem, acc)
                else:
                    tail_2 = xa_air_l_push_case_scan(tail(args), rem)
                    return xa_air_l_scan_setq_loop((cons(head(args), tail_2) if pairp(head(args)) else tail_2), acc)
            elif al_eq(hn, sym("cond")):
                if (not al_truthy(xa_air_proper_list_p(args))):
                    return xa_air_l_scan_setq_loop(rem, acc)
                else:
                    return xa_air_l_scan_setq_loop(xa_air_l_push_cond_scan(args, rem), acc)
            else:
                return xa_air_l_scan_setq_loop(xa_air_l_push_setq_proper(args, rem, rem), acc)

# Pre-scan a function or lambda body (which may be entirely immutable) for `__xa_setq` targets.
def xa_air_l_scan_setq_names(body):
    return xa_air_l_scan_setq_loop(body, None)

# Push every expression in a list onto a scope-aware AST worklist paired with the current bound-names set.
def xa_air_l_push_bound_all(xs, bnd, acc):
    if (xs is None):
        return acc
    else:
        return xa_air_l_push_bound_all(tail(xs), bnd, cons([head(xs), bnd], acc))

# Queue `let`/`let*` RHS expressions with their active bound-name set and return the extended sequential
# binding set.
def xa_air_l_push_let_bnd(bs, seq_p, bnd, acc):
    if (bs is None):
        return cons(bnd, acc)
    else:
        bn = xa_air_l_let_bind_name(head(bs))
        if (bn is None):
            return xa_air_l_push_let_bnd(tail(bs), seq_p, bnd, acc)
        else:
            s1 = cons([nth(1, bn), bnd], acc)
            nb = (xa_sb_put(head(bn), True, bnd) if al_truthy(seq_p) else bnd)
            return xa_air_l_push_let_bnd(tail(bs), seq_p, nb, s1)

# Queue `cond` clause test and body forms paired with the current lexical bound-name set.
def xa_air_l_push_cond_bnd(cls, bnd, acc):
    if (cls is None):
        return acc
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xa_air_proper_list_p(cl)))):
            return xa_air_l_push_cond_bnd(tail(cls), bnd, acc)
        else:
            return xa_air_l_push_cond_bnd(tail(cls), bnd, xa_air_l_push_bound_all(tail(cl), bnd, cons([head(cl), bnd], acc)))

# Queue `case` clause body forms paired with the current lexical bound-name set.
def xa_air_l_push_case_bnd(cls, bnd, acc):
    if (cls is None):
        return acc
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xa_air_proper_list_p(cl)))):
            return xa_air_l_push_case_bnd(tail(cls), bnd, acc)
        else:
            return xa_air_l_push_case_bnd(tail(cls), bnd, xa_air_l_push_bound_all(tail(cl), bnd, acc))

# Walk expressions tracking lexical shadowing to find outer mutable-variable keys written by `__xa_setq`.
def xa_air_l_collect_mkeys_loop(stk, env, seen, acc_rev):
    if (stk is None):
        return reverse(acc_rev)
    else:
        it = head(stk)
        rem = tail(stk)
        e = nth(0, it)
        bnd = nth(1, it)
        if (not (pairp(e) and al_truthy(xa_air_proper_list_p(e)))):
            return xa_air_l_collect_mkeys_loop(rem, env, seen, acc_rev)
        elif (not symbolp(head(e))):
            return xa_air_l_collect_mkeys_loop(xa_air_l_push_bound_all(e, bnd, rem), env, seen, acc_rev)
        else:
            hn = symbol_to_string(head(e))
            args = tail(e)
            if (al_equal(hn, "quote") or al_equal(hn, "lambda") or al_equal(hn, "__xa_vec_lit")):
                return xa_air_l_collect_mkeys_loop(rem, env, seen, acc_rev)
            elif al_equal(hn, "__xa_setq"):
                nm = (symbol_to_string(head(args)) if (pairp(args) and symbolp(head(args))) else None)
                vh = (xa_sb_get_val(nm, env) if ((not (nm is None)) and (xa_sb_has_p(nm, bnd) is None)) else None)
                mkey = (nth(1, vh) if (pairp(vh) and al_eq(head(vh), sym("mut"))) else None)
                add_p = (al_bool((not (mkey is None))) and al_bool((xa_sb_has_p(mkey, seen) is None)))
                nseen = (xa_sb_put(mkey, True, seen) if al_truthy(add_p) else seen)
                nacc = (cons(mkey, acc_rev) if al_truthy(add_p) else acc_rev)
                nstk = (cons([nth(1, args), bnd], rem) if pairp(tail(args)) else rem)
                return xa_air_l_collect_mkeys_loop(nstk, env, nseen, nacc)
            elif (al_equal(hn, "let") or al_equal(hn, "let*")):
                if ((args is None) or (not al_truthy(xa_air_proper_list_p(head(args))))):
                    return xa_air_l_collect_mkeys_loop(rem, env, seen, acc_rev)
                else:
                    seq_p = al_equal(hn, "let*")
                    pr = xa_air_l_push_let_bnd(head(args), seq_p, bnd, rem)
                    nbnd = (head(pr) if al_truthy(seq_p) else xa_air_l_bind_let_names(head(args), bnd))
                    return xa_air_l_collect_mkeys_loop(xa_air_l_push_bound_all(tail(args), nbnd, tail(pr)), env, seen, acc_rev)
            elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
                if ((args is None) or (tail(args) is None) or (not al_truthy(xa_air_proper_list_p(head(args))))):
                    return xa_air_l_collect_mkeys_loop(rem, env, seen, acc_rev)
                else:
                    nbnd = xa_air_l_bind_sym_names(head(args), bnd)
                    s1 = cons([nth(1, args), bnd], rem)
                    return xa_air_l_collect_mkeys_loop(xa_air_l_push_bound_all(tail(tail(args)), nbnd, s1), env, seen, acc_rev)
            elif al_equal(hn, "case"):
                nstk = (cons([head(args), bnd], xa_air_l_push_case_bnd(tail(args), bnd, rem)) if pairp(args) else rem)
                return xa_air_l_collect_mkeys_loop(nstk, env, seen, acc_rev)
            elif al_equal(hn, "cond"):
                return xa_air_l_collect_mkeys_loop(xa_air_l_push_cond_bnd(args, bnd, rem), env, seen, acc_rev)
            else:
                return xa_air_l_collect_mkeys_loop(xa_air_l_push_bound_all(args, bnd, rem), env, seen, acc_rev)

# Deduplicate and append mutable-variable keys while preserving first-seen order.
def xa_air_l_union_mkeys_loop(xs, seen, acc_rev):
    if (xs is None):
        return reverse(acc_rev)
    else:
        k = head(xs)
        if al_truthy(xa_sb_has_p(k, seen)):
            return xa_air_l_union_mkeys_loop(tail(xs), seen, acc_rev)
        else:
            return xa_air_l_union_mkeys_loop(tail(xs), xa_sb_put(k, True, seen), cons(k, acc_rev))

# Collect the ordered union of outer mutable-variable keys and any keys mutated within a list of expressions.
def xa_air_l_collect_setq_mkeys(exprs, env, outer_mkeys):
    init_stk = xa_air_l_push_bound_all(exprs, {}, None)
    found = xa_air_l_collect_mkeys_loop(init_stk, env, {}, None)
    return xa_air_l_union_mkeys_loop(found, {}, reverse(xa_air_l_union_mkeys_loop(outer_mkeys, {}, None)))

# Queue `->>` step symbols and subexpressions paired with the current lexical bound-name set for
# free-variable analysis.
def xa_air_l_push_thread_bnd(steps, bnd, acc):
    if (steps is None):
        return acc
    else:
        s = head(steps)
        s1 = (cons([s, bnd], acc) if symbolp(s) else (xa_air_l_push_bound_all(s, bnd, acc) if (pairp(s) and al_truthy(xa_air_proper_list_p(s))) else acc))
        return xa_air_l_push_thread_bnd(tail(steps), bnd, s1)

# Compute the ordered list of captured `(name . outer-ssa)` free variables referenced inside a `lambda` body.
def xa_air_l_free_vars_loop(stk, env, st, seen, acc_rev):
    if (stk is None):
        return reverse(acc_rev)
    else:
        it = head(stk)
        rem = tail(stk)
        e = nth(0, it)
        bnd = nth(1, it)
        if symbolp(e):
            nm = symbol_to_string(e)
            if ((not al_truthy(xa_bi_alias_p(nm))) and
                (xa_sb_has_p(nm, bnd) is None) and
                (xa_sb_has_p(nm, seen) is None)):
                ev = xa_sb_get_val(nm, env)
                if (not (ev is None)):
                    ssa = xa_air_l_lookup_var(ev, st)
                    return xa_air_l_free_vars_loop(rem, env, st, xa_sb_put(nm, True, seen), cons(cons(nm, ssa), acc_rev))
                else:
                    return xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev)
            else:
                return xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev)
        elif (not (pairp(e) and al_truthy(xa_air_proper_list_p(e)))):
            return xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev)
        elif (not symbolp(head(e))):
            return xa_air_l_free_vars_loop(xa_air_l_push_bound_all(e, bnd, rem), env, st, seen, acc_rev)
        else:
            hn = symbol_to_string(head(e))
            args = tail(e)
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev)
            elif al_equal(hn, "lambda"):
                if ((args is None) or (not al_truthy(xa_air_proper_list_p(head(args))))):
                    return xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev)
                else:
                    pr = xa_air_l_parse_params_full(head(args))
                    if al_truthy(xa_air_err_p(pr)):
                        return xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev)
                    else:
                        rns = nth(2, tail(pr))
                        nbnd = xa_air_l_seed_param_names_set(rns, bnd)
                        return xa_air_l_free_vars_loop(xa_air_l_push_bound_all(tail(args), nbnd, rem), env, st, seen, acc_rev)
            elif (al_equal(hn, "let") or al_equal(hn, "let*")):
                if ((args is None) or (not al_truthy(xa_air_proper_list_p(head(args))))):
                    return xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev)
                else:
                    seq_p = al_equal(hn, "let*")
                    pr = xa_air_l_push_let_bnd(head(args), seq_p, bnd, rem)
                    nbnd = (head(pr) if al_truthy(seq_p) else xa_air_l_bind_let_names(head(args), bnd))
                    return xa_air_l_free_vars_loop(xa_air_l_push_bound_all(tail(args), nbnd, tail(pr)), env, st, seen, acc_rev)
            elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
                if ((args is None) or (tail(args) is None) or (not al_truthy(xa_air_proper_list_p(head(args))))):
                    return xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev)
                else:
                    nbnd = xa_air_l_bind_sym_names(head(args), bnd)
                    s1 = cons([nth(1, args), bnd], rem)
                    return xa_air_l_free_vars_loop(xa_air_l_push_bound_all(tail(tail(args)), nbnd, s1), env, st, seen, acc_rev)
            elif al_equal(hn, "case"):
                nstk = (cons([head(args), bnd], xa_air_l_push_case_bnd(tail(args), bnd, rem)) if pairp(args) else rem)
                return xa_air_l_free_vars_loop(nstk, env, st, seen, acc_rev)
            elif al_equal(hn, "cond"):
                return xa_air_l_free_vars_loop(xa_air_l_push_cond_bnd(args, bnd, rem), env, st, seen, acc_rev)
            elif al_equal(hn, "->>"):
                if (args is None):
                    return xa_air_l_free_vars_loop(rem, env, st, seen, acc_rev)
                else:
                    return xa_air_l_free_vars_loop(cons([head(args), bnd], xa_air_l_push_thread_bnd(tail(args), bnd, rem)), env, st, seen, acc_rev)
            elif (al_truthy(xa_air_l_special_form_p(hn)) or al_truthy(xa_bi_alias_p(hn))):
                return xa_air_l_free_vars_loop(xa_air_l_push_bound_all(args, bnd, rem), env, st, seen, acc_rev)
            else:
                return xa_air_l_free_vars_loop(xa_air_l_push_bound_all(e, bnd, rem), env, st, seen, acc_rev)

# Seed a function or lambda entry environment from parameters, allocating mutable slots for any
# parameter mutated by `__xa_setq`.
def xa_air_l_seed_param_env_mut(params, raw_pnames, env, used, st):
    if (params is None):
        return [env, used, st]
    else:
        ssa_nm = nth(0, head(params))
        raw_nm = (head(raw_pnames) if pairp(raw_pnames) else ssa_nm)
        br = xa_air_l_bind_lex(raw_nm, ssa_nm, env, st)
        return xa_air_l_seed_param_env_mut(tail(params), (tail(raw_pnames) if pairp(raw_pnames) else None), head(br), xa_sb_put(ssa_nm, True, used), tail(br))

# Bind post-guard `body_0` SSA block parameters back to source parameter names, creating mutable slots
# where needed.
def xa_air_l_bind_body_params_mut(raw_pnames, bnames, env, bparams_acc, st):
    if (raw_pnames is None):
        return [env, reverse(bparams_acc), st]
    else:
        raw_nm = head(raw_pnames)
        bnm = head(bnames)
        br = xa_air_l_bind_lex(raw_nm, bnm, env, st)
        return xa_air_l_bind_body_params_mut(tail(raw_pnames), tail(bnames), head(br), cons([bnm, "val", None], bparams_acc), tail(br))

# Emit `l.load` instructions at offsets `36 + 8*i` from `l.clo.self` to unpack captured closure
# variables into the lambda entry environment.
def xa_air_l_emit_lam_caps_loop(caps, self_clo, idx, env, st):
    if (caps is None):
        return cons(env, st)
    else:
        orig_nm = head(head(caps))
        off = al_wrap((36 + al_wrap((8 * idx))))
        lr = xa_air_l_emit1(
            "cap",
            "val",
            "l.load",
            [[sym("imm-type"), "val"], [sym("var"), self_clo], [sym("imm-i"), off]],
            st
        )
        br = xa_air_l_bind_lex(orig_nm, head(lr), env, tail(lr))
        return xa_air_l_emit_lam_caps_loop(tail(caps), self_clo, al_wrap((idx + 1)), head(br), tail(br))

# Mint a unique lifted lambda function name `__air_lam_<root>_<id>` avoiding collisions with existing signatures.
def xa_air_l_fresh_lam_name(root_fn, lam_id, fn_sigs):
    cand = xa_cat4("__air_lam_", root_fn, "_", number_to_string(lam_id))
    if (xa_sb_has_p(cand, fn_sigs) is None):
        return cons(cand, al_wrap((lam_id + 1)))
    else:
        return xa_air_l_fresh_lam_name(root_fn, al_wrap((lam_id + 1)), fn_sigs)

# Extract `(var <ssa>)` operands for captured outer values to pass into `h.clo.new`.
def xa_air_l_cap_vars_loop(caps, acc):
    if (caps is None):
        return reverse(acc)
    else:
        return xa_air_l_cap_vars_loop(tail(caps), cons([sym("var"), tail(head(caps))], acc))

# Extract a compiler-injected leading `(__xa_lam_ret "<kind>")` return-guard directive from a lambda body,
# returning `(cons kind-str remaining-body)` or `(cons nil body0)` when absent.
def xa_air_l_extract_lam_ret(body0):
    if (pairp(body0) and pairp(tail(body0))):
        hd = head(body0)
        if (pairp(hd) and
            al_truthy(xa_air_proper_list_p(hd)) and
            al_num_eq(xa_list_len(hd), 2) and
            al_truthy(xa_air_l_sym_eq(head(hd), "__xa_lam_ret")) and
            stringp(nth(1, hd))):
            return cons(nth(1, hd), tail(body0))
        else:
            return cons(None, body0)
    else:
        return cons(None, body0)

# Lambda-lift an anonymous `(lambda params body...)` into a top-level AIR function, record it in module
# state, and emit `h.clo.new` with its captures.
def xa_air_l_lower_lambda(pforms, body0, env, st):
    if (not al_truthy(xa_air_proper_list_p(pforms))):
        return cons(xa_air_err("air-lower: lambda params must be proper list"), st)
    else:
        pr = xa_air_l_parse_params_full(pforms)
        if al_truthy(xa_air_err_p(pr)):
            return cons(pr, st)
        else:
            pinfo = tail(pr)
            params = nth(0, pinfo)
            pguards = nth(1, pinfo)
            raw_pnames = nth(2, pinfo)
            lret = xa_air_l_extract_lam_ret(body0)
            lam_ret_gk = head(lret)
            body = xa_air_l_strip_contracts(tail(lret))
            if (xa_list_len(params) > 1030):
                return cons(xa_air_err("air-lower: Too many function parameters (max 1030)"), st)
            elif (body is None):
                return cons(xa_air_err("air-lower: empty lambda body"), st)
            else:
                bnd0 = xa_air_l_seed_param_names_set(raw_pnames, {})
                caps = xa_air_l_free_vars_loop(xa_air_l_push_bound_all(body, bnd0, None), env, st, {}, None)
                fn_sigs0 = xa_air_l_st_fnsigs(st)
                root0 = (
                    lambda rf:
                        (
                            rf
                            if (stringp(rf) and (al_len(rf) > 0))
                            else (lambda cf: (cf if stringp(cf) else "fn"))(xa_air_l_st_fn(st))
                        )
                )(xa_air_l_st_rootfn(st))
                lnr = xa_air_l_fresh_lam_name(root0, xa_air_l_st_lamid(st), fn_sigs0)
                lam_name = head(lnr)
                nlam_id = tail(lnr)
                retcnt = (
                    1
                    if (not (lam_ret_gk is None))
                    else xa_air_l_infer_fn_retcnt(body, xa_append_fast(raw_pnames, caps), cons(fn_sigs0, True))
                )
                rguards = (
                    None
                    if ((lam_ret_gk is None) or al_equal(lam_ret_gk, "any"))
                    else (lambda gk: (None if (gk is None) else [gk]))(xa_air_l_guard_kind_sym(lam_ret_gk))
                )
                if (retcnt > 8):
                    return cons(xa_air_err("values: more than 8 return values not supported"), st)
                else:
                    has_pguards = xa_air_l_has_nonnil_p(pguards)
                    self_tgt = ("body_0" if al_truthy(has_pguards) else "entry")
                    sq = xa_air_l_scan_setq_names(body)
                    eu = xa_air_l_seed_param_env(params, {}, {})
                    used0 = tail(eu)
                    st_lam1 = xa_air_l_st_inherit_uret(
                        st,
                        xa_air_l_st_mk_lam(
                            st,
                            lam_name,
                            xa_list_len(params),
                            retcnt,
                            fn_sigs0,
                            rguards,
                            self_tgt,
                            (pguards if al_truthy(has_pguards) else None),
                            nlam_id,
                            sq,
                            root0,
                            used0
                        )
                    )
                    st_ent0 = xa_air_l_open_blk("entry", params, None, st_lam1)
                    cap_res = (
                        cons({}, st_ent0)
                        if (caps is None)
                        else (
                            lambda scr:
                                xa_air_l_emit_lam_caps_loop(caps, head(scr), 0, {}, tail(scr))
                        )(xa_air_l_emit1("sclo", "val", "l.clo.self", None, st_ent0))
                    )
                    env1 = head(cap_res)
                    st_ent1 = tail(cap_res)
                    prep = (
                        (
                            lambda se:
                                cons(nth(0, se), nth(2, se))
                        )(xa_air_l_seed_param_env_mut(params, raw_pnames, env1, used0, st_ent1))
                        if (not al_truthy(has_pguards))
                        else (
                            lambda gr:
                                (
                                    lambda gvars:
                                        (
                                            lambda st1:
                                                (
                                                    lambda bvr:
                                                        (
                                                            lambda bpnames:
                                                                (
                                                                    lambda bp_specs:
                                                                        (
                                                                            lambda st2:
                                                                                (
                                                                                    lambda bb:
                                                                                        cons(nth(0, bb), nth(2, bb))
                                                                                )(xa_air_l_bind_body_params_mut(raw_pnames, bpnames, env1, None, st2))
                                                                        )(xa_air_l_open_blk_mut("body_0", bp_specs, None, tail(bvr)))
                                                                )(xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(bpnames, None), None))
                                                        )(head(bvr))
                                                )(xa_air_l_fresh_vals_loop("bp_", xa_list_len(params), st1, None))
                                        )(xa_air_l_close_blk(xa_air_l_jump_term("body_0", gvars, tail(gr)), tail(gr)))
                                )(head(gr))
                        )(xa_air_l_emit_param_guards_loop(params, pguards, st_ent1, None))
                    )
                    res = xa_air_l_eval_seq(body, head(prep), True, xa_air_l_retcnt_capacity(retcnt), None, tail(prep))
                    vres = head(res)
                    st_end = tail(res)
                    if al_eq(head(vres), sym("err")):
                        return cons(xa_air_err(nth(1, vres)), st)
                    else:
                        raw_blks = reverse(xa_air_l_st_fblks(st_end))
                        bi = xa_air_l_build_blks_loop(raw_blks, 0, xa_air_l_st_loophdr(st_end), self_tgt, None, {}, None, 0, {})
                        rets = xa_air_l_n_vals(xa_air_l_retcnt_capacity(retcnt), None)
                        lam_caps = xa_air_l_st_rcaps(st_end)
                        lam_fn = xa_air_mk_fn(
                            lam_name,
                            params,
                            rets,
                            0,
                            lam_caps,
                            xa_air_list_to_vec(nth(0, bi)),
                            nth(1, bi),
                            nth(2, bi),
                            nth(3, bi),
                            (["var-results"] if (retcnt < 0) else None)
                        )
                        fn_sigs1 = xa_sb_put(lam_name, [xa_list_len(params), retcnt, lam_caps, rguards], xa_air_l_st_fnsigs(st_end))
                        nlifted = cons(lam_fn, xa_air_l_st_lifted(st_end))
                        st_back = xa_air_l_st_restore_lam(st, st_end, fn_sigs1, nlifted)
                        cattrs = xa_air_l_caps_attrs(lam_caps)
                        st_cap = xa_air_l_st_add_cap(st_back, lam_caps)
                        clo_args = cons([sym("imm-sym"), lam_name], xa_air_l_cap_vars_loop(caps, None))
                        cr = xa_air_l_emit1_attrs("clo", "val", "h.clo.new", clo_args, cattrs, st_cap)
                        return cons(xa_air_ok(head(cr)), tail(cr))

# Unbox raw-f64-struct constructor fields: an `h.check` of kind `f64` (trapping with `type` like a field type guard;
# dropped when the field is proven f64) then `h.f64.unbox`, which reuses the raw register of a same-block f64 result
# whose box H->L lowering then elides.
def xa_air_l_unbox_f64_loop(vnames, st, acc):
    if (vnames is None):
        return cons(reverse(acc), st)
    else:
        v = head(vnames)
        cr = xa_air_l_emit1("fc", "val", "h.check", [[sym("imm-kind"), "f64"], [sym("var"), v]], st)
        ur = xa_air_l_emit1("fu", "f64", "h.f64.unbox", [[sym("var"), head(cr)]], tail(cr))
        return xa_air_l_unbox_f64_loop(tail(vnames), tail(ur), cons(head(ur), acc))

# Store unboxed `f64` or `i64` field values sequentially at byte offsets `16 + 8*i` of a freshly
# allocated raw struct.
def xa_air_l_store_raw_fields(mty, p, uvars, idx, st):
    if (uvars is None):
        return st
    else:
        st1 = xa_air_l_emit_0(
            "l.store",
            [
                [sym("imm-type"), mty],
                [sym("var"), p],
                [sym("imm-i"), al_wrap((16 + al_wrap((idx * 8))))],
                [sym("var"), head(uvars)]
            ],
            st
        )
        return xa_air_l_store_raw_fields(mty, p, tail(uvars), al_wrap((idx + 1)), st1)

# Strip an outer `(quote sym)` wrapper from a raw-struct tag argument if present.
def xa_air_l_unwrap_tag_sym(tag_q):
    if (pairp(tag_q) and
        al_truthy(xa_air_proper_list_p(tag_q)) and
        al_truthy(xa_air_l_sym_eq(head(tag_q), "quote")) and
        pairp(tail(tag_q))):
        return nth(1, tag_q)
    else:
        return tag_q

# Lower `__xa_raw_f64_struct`: unbox f64 fields, allocate a subtag-120 object, store its tag and unboxed
# fields, and tag as pointer 5.
def xa_air_l_emit_raw_f64_struct(tag_q, vnames, st):
    ur = xa_air_l_unbox_f64_loop(vnames, st, None)
    uvars = head(ur)
    st1 = tail(ur)
    tr = xa_air_l_quote_eval(xa_air_l_unwrap_tag_sym(tag_q), st1)
    tag_v = head(tr)
    st2 = tail(tr)
    k = xa_list_len(uvars)
    totb = al_wrap((16 + al_wrap((k * 8))))
    hdr = al_wrap((al_wrap((totb * 256)) + 120))
    pr = xa_air_l_emit1("rs", "ptr", "l.alloc", [[sym("imm-i"), totb], [sym("imm-i"), hdr]], st2)
    p = head(pr)
    __th_1 = xa_air_l_emit_0(
        "l.store",
        [[sym("imm-type"), "val"], [sym("var"), p], [sym("imm-i"), 8], [sym("var"), tag_v]],
        tail(pr)
    )
    __th_2 = xa_air_l_store_raw_fields("f64", p, uvars, 0, __th_1)
    return xa_air_l_emit1("rfs", "val", "l.tag", [[sym("var"), p], [sym("imm-i"), 5]], __th_2)

# Emit inline fixnum-shift fast paths plus bignum `rt_val_to_raw_i64` / `trap i64` slow paths to unbox
# raw-i64-struct fields.
def xa_air_l_unbox_i64_loop(vnames, st, acc):
    if (vnames is None):
        return cons(reverse(acc), st)
    else:
        v = head(vnames)
        wr = xa_air_l_emit1("iw", "i64", "l.val.bits", [[sym("var"), v]], st)
        w = head(wr)
        tgr = xa_air_l_emit1("itg", "i64", "l.and", [[sym("var"), w], [sym("imm-i"), 7]], tail(wr))
        isf = xa_air_l_emit1("ifx", "b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 0]], tail(tgr))
        bf = xa_air_l_fresh_blk("rif_", tail(isf))
        bs = xa_air_l_fresh_blk("ris_", tail(bf))
        bd = xa_air_l_fresh_blk("rid_", tail(bs))
        bt = xa_air_l_fresh_blk("rit_", tail(bd))
        bb = xa_air_l_fresh_blk("rib_", tail(bt))
        st1 = xa_air_l_close_blk(
            xa_air_mk_term(
                "br",
                [[sym("var"), head(isf)], [sym("blk-ref"), head(bf), None], [sym("blk-ref"), head(bs), None]],
                None,
                None
            ),
            tail(bb)
        )
        st2 = xa_air_l_open_blk(head(bf), None, None, st1)
        rfr = xa_air_l_emit1("irf", "i64", "l.sar", [[sym("var"), w], [sym("imm-i"), 3]], st2)
        st3 = xa_air_l_close_blk(
            xa_air_mk_term("jump", [[sym("blk-ref"), head(bd), [[sym("var"), head(rfr)]]]], None, None),
            tail(rfr)
        )
        st4 = xa_air_l_open_blk(head(bs), None, ["cold"], st3)
        is6 = xa_air_l_emit1("ib6", "b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 6]], st4)
        st4a = xa_air_l_close_blk(
            xa_air_mk_term(
                "br",
                [[sym("var"), head(is6)], [sym("blk-ref"), head(bb), None], [sym("blk-ref"), head(bt), None]],
                None,
                None
            ),
            tail(is6)
        )
        st4b = xa_air_l_open_blk(head(bt), None, ["cold"], st4a)
        st4c = xa_air_l_close_blk(
            xa_air_mk_term("trap", [[sym("imm-sym"), "i64"], [sym("var"), v]], None, None),
            st4b
        )
        st4d = xa_air_l_open_blk(head(bb), None, ["cold"], st4c)
        rsr = xa_air_l_emit1(
            "irs",
            "i64",
            "call.rt",
            [[sym("imm-sym"), "rt_val_to_raw_i64"], [sym("var"), v]],
            st4d
        )
        st5 = xa_air_l_close_blk(
            xa_air_mk_term("jump", [[sym("blk-ref"), head(bd), [[sym("var"), head(rsr)]]]], None, None),
            tail(rsr)
        )
        rvr = xa_air_l_fresh_val("iru_", st5)
        st6 = xa_air_l_open_blk(head(bd), [[head(rvr), "i64", None]], None, tail(rvr))
        return xa_air_l_unbox_i64_loop(tail(vnames), st6, cons(head(rvr), acc))

# Lower `__xa_raw_i64_struct`: unbox i64 fields, allocate a subtag-152 object, store its tag and unboxed
# fields, and tag as pointer 5.
def xa_air_l_emit_raw_i64_struct(tag_q, vnames, st):
    ur = xa_air_l_unbox_i64_loop(vnames, st, None)
    rvars = head(ur)
    st1 = tail(ur)
    tr = xa_air_l_quote_eval(xa_air_l_unwrap_tag_sym(tag_q), st1)
    tag_v = head(tr)
    st2 = tail(tr)
    k = xa_list_len(rvars)
    totb = al_wrap((16 + al_wrap((k * 8))))
    hdr = al_wrap((al_wrap((totb * 256)) + 152))
    pr = xa_air_l_emit1("rs", "ptr", "l.alloc", [[sym("imm-i"), totb], [sym("imm-i"), hdr]], st2)
    p = head(pr)
    __th_1 = xa_air_l_emit_0(
        "l.store",
        [[sym("imm-type"), "val"], [sym("var"), p], [sym("imm-i"), 8], [sym("var"), tag_v]],
        tail(pr)
    )
    __th_2 = xa_air_l_store_raw_fields("i64", p, rvars, 0, __th_1)
    return xa_air_l_emit1("ris", "val", "l.tag", [[sym("var"), p], [sym("imm-i"), 5]], __th_2)

# Lower constant-index `__xa_raw_f64_ref` on a raw f64 struct known to hold field `ci`: load the field and box it with
# `h.f64.box` (elided by H->L lowering when only same-block f64 consumers use it).
def xa_air_l_emit_raw_known_f64_ref(obj_v, ci, st):
    fvr = xa_air_l_emit1(
        "rfv",
        "f64",
        "l.load",
        [
            [sym("imm-type"), "f64"],
            [sym("var"), obj_v],
            [sym("imm-i"), al_wrap((11 + al_wrap((al_wrap((ci - 1)) * 8))))]
        ],
        st
    )
    return xa_air_l_emit1("rfb", "val", "h.f64.box", [[sym("var"), head(fvr)]], tail(fvr))

# Lower constant-index `__xa_raw_i64_ref` on a raw i64 struct known to hold field `ci`: load the field and box it as a
# fixnum, or as a bignum through cold `rt_i64_to_val` when it does not fit.
def xa_air_l_emit_raw_known_i64_ref(obj_v, ci, st):
    rvr = xa_air_l_emit1(
        "rrv",
        "i64",
        "l.load",
        [
            [sym("imm-type"), "i64"],
            [sym("var"), obj_v],
            [sym("imm-i"), al_wrap((11 + al_wrap((al_wrap((ci - 1)) * 8))))]
        ],
        st
    )
    rv = head(rvr)
    shr = xa_air_l_fresh_val("rsh_", tail(rvr))
    ovfr = xa_air_l_fresh_val("rov_", tail(shr))
    st1 = xa_air_l_emit_inst(
        xa_air_mk_inst(
            [[head(shr), "i64"], [head(ovfr), "b1"]],
            "l.mul.ovf",
            [[sym("var"), rv], [sym("imm-i"), 8]],
            None,
            None,
            None
        ),
        tail(ovfr)
    )
    bo = xa_air_l_fresh_blk("rso_", st1)
    bv = xa_air_l_fresh_blk("rsv_", tail(bo))
    bj = xa_air_l_fresh_blk("rsj_", tail(bv))
    st2 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            [[sym("var"), head(ovfr)], [sym("blk-ref"), head(bv), None], [sym("blk-ref"), head(bo), None]],
            None,
            None
        ),
        tail(bj)
    )
    fwr = xa_air_l_emit1(
        "rfx",
        "val",
        "l.fix.word",
        [[sym("var"), head(shr)]],
        xa_air_l_open_blk(head(bo), None, None, st2)
    )
    st3 = xa_air_l_close_blk(
        xa_air_mk_term("jump", [[sym("blk-ref"), head(bj), [[sym("var"), head(fwr)]]]], None, None),
        tail(fwr)
    )
    bvr = xa_air_l_emit1(
        "rbg",
        "val",
        "call.rt",
        [[sym("imm-sym"), "rt_i64_to_val"], [sym("var"), rv]],
        xa_air_l_open_blk(head(bv), None, ["cold"], st3)
    )
    st4 = xa_air_l_close_blk(
        xa_air_mk_term("jump", [[sym("blk-ref"), head(bj), [[sym("var"), head(bvr)]]]], None, None),
        tail(bvr)
    )
    resr = xa_air_l_fresh_val("rr_", st4)
    return cons(head(resr), xa_air_l_open_blk(head(bj), [[head(resr), "val", None]], None, tail(resr)))

# Field count of the raw struct (subtag `sub`) that symbol `e` names in `env` when it is a struct parameter whose
# guard dominates the whole body (or was elided as proven): the third table of the function's FBIP slot. Else nil.
def xa_air_l_known_raw_struct_nf(sub, e, env, st):
    fb = xa_air_l_st_fbip(st)
    if ((not pairp(fb)) or (not pairp(tail(fb))) or (not pairp(tail(tail(fb)))) or (not symbolp(e))):
        return None
    else:
        km = nth(2, fb)
        vh = xa_sb_get_val(symbol_to_string(e), env)
        hit = (xa_sb_get_val(vh, km) if (stringp(vh) and (not (km is None))) else None)
        if (pairp(hit) and al_equal(head(hit), sub)):
            return tail(hit)
        else:
            return None

# Map `(pname sub nf)` struct/tuple, `(pname 'opt kind)` optional and `(pname 'st (nf . tag))` exact boxed struct
# parameter entries through the entry environment to SSA name -> `(sub . nf)` or `('opt . kind)`, and
# `xa-air-l-sacc-key` of the SSA name -> `(nf . tag)`.
def xa_air_l_known_struct_map(kst, env, acc):
    if (kst is None):
        return acc
    else:
        it = head(kst)
        vh = xa_sb_get_val(nth(0, it), env)
        tag = nth(1, it)
        return xa_air_l_known_struct_map(tail(kst), env, (xa_sb_put(" ?notc", True, acc) if al_eq(tag, sym("notc")) else (acc if (not stringp(vh)) else (xa_sb_put(xa_air_l_sacc_key(vh), nth(2, it), acc) if al_eq(tag, sym("st")) else (xa_sb_put(xa_vlin_sv_vs_key(vh), nth(2, it), acc) if al_eq(tag, sym("vs")) else (xa_sb_put(vh, cons(tag, nth(2, it)), acc) if (numberp(tag) or al_eq(tag, sym("opt"))) else acc))))))

# Map `(pname uniq base)` unique (`!T`) parameter entries through the entry environment to ownership entries at arena
# depth 0 (the `__u:<param>` seeds).
def xa_air_l_uniq_param_map(kst, env, acc):
    if (kst is None):
        return acc
    else:
        vh = xa_sb_get_val(nth(0, head(kst)), env)
        return xa_air_l_uniq_param_map(tail(kst), env, (
            xa_sb_put(xa_air_l_uniq_key(nth(0, head(kst)), vh), cons(nth(2, head(kst)), 0), acc)
            if (stringp(vh) and al_eq(nth(1, head(kst)), sym("uniq")))
            else acc
        ))

# Explicit-stack walk behind xa-air-l-uniq-expr-base over `(expr . shadow)` items; `shadow` maps each name a walked
# `let`/`let*`/`mv-let` binds to its `!T` kind ("" for a plain binder). Every value leaf must yield the one kind `acc`: a leaf
# with no unique kind, or a second kind, fails the walk with nil, and a diverging leaf (`error`) adds no kind.
def xa_air_l_uniq_walk(stk, acc, env, st):
    if (stk is None):
        return acc
    else:
        step = xa_air_l_uniq_step(head(head(stk)), tail(head(stk)), env, st)
        if (step is None):
            return None
        elif al_eq(step, sym("div")):
            return xa_air_l_uniq_walk(tail(stk), acc, env, st)
        elif stringp(step):
            if ((acc is None) or al_equal(acc, step)):
                return xa_air_l_uniq_walk(tail(stk), step, env, st)
            else:
                return None
        else:
            return xa_air_l_uniq_walk(xa_append_fast(step, tail(stk)), acc, env, st)

# One xa-air-l-uniq-walk step: the unique container kind leaf `e` yields, `'div` for a form that never returns, the
# `(expr . shadow)` items (join arms, an update target, a `__xa_uniq` initializer) that decide its kind, or nil.
def xa_air_l_uniq_step(e, sh, env, st):
    if symbolp(e):
        return xa_air_l_uniq_sym_sh(e, sh, env, st)
    elif (not (pairp(e) and
        symbolp(head(e)) and
        (not (head(e) is None)) and
        al_truthy(xa_air_proper_list_p(e)))):
        return None
    else:
        return xa_air_l_uniq_form_step(symbol_to_string(head(e)), tail(e), sh, env, st)

# Kind a symbol leaf owns: a walked `let` binder shadows the function scope (a `!T` binder owns its kind, a plain
# binder none); any other name owns what xa-air-l-uniq-sym-base finds for it in the function scope.
def xa_air_l_uniq_sym_sh(e, sh, env, st):
    nm = ("" if ((e is None) or al_eq(e, True)) else symbol_to_string(e))
    if ((not al_equal(nm, "")) and al_truthy(xa_sb_has_p(nm, sh))):
        k = xa_sb_get_val(nm, sh)
        if al_equal(k, ""):
            return None
        else:
            return k
    else:
        return xa_air_l_uniq_sym_base(e, env, st)

# Step for a call form `(hn . args)`: a join yields its value arms (a two-armed `if`, which falls through to a shared
# nil, yields none), `__xa_uniq` its initializer (a contract `cc-borrow` read, or the nil-based marker of a typed match,
# whose third slot is not `cc-borrow`, is entered or refused accordingly), `return-val` diverges, a local head yields no
# kind and a module function head its `!T` return kind, else the builtin step.
def xa_air_l_uniq_form_step(hn, args, sh, env, st):
    argc = xa_list_len(args)
    if al_equal(hn, "if"):
        if al_num_eq(argc, 3):
            return [cons(nth(1, args), sh), cons(nth(2, args), sh)]
        else:
            return None
    elif al_equal(hn, "cond"):
        return xa_air_l_uniq_cond_arms(args, sh, env, st, None)
    elif al_equal(hn, "case"):
        if (argc >= 2):
            return xa_air_l_uniq_case_arms(tail(args), sh, None)
        else:
            return None
    elif al_equal(hn, "progn"):
        if (argc >= 1):
            return [cons(xa_air_l_uniq_last(args), sh)]
        else:
            return None
    elif (al_equal(hn, "let") or al_equal(hn, "let*")):
        return xa_air_l_uniq_let_arm(args, sh, st)
    elif al_equal(hn, "mv-let"):
        return xa_air_l_uniq_mvlet_arm(args, sh)
    elif al_equal(hn, "__xa_uniq"):
        if ((argc >= 2) and (not ((argc >= 3) and al_eq(nth(2, args), sym("cc-borrow"))))):
            return [cons(nth(1, args), sh)]
        else:
            return None
    elif al_equal(hn, "return-val"):
        return sym("div")
    elif ((not al_truthy(xa_bi_alias_p(hn))) and
        (al_truthy(xa_sb_has_p(hn, sh)) or al_truthy(xa_sb_has_p(hn, env)))):
        return None
    elif ((not al_truthy(xa_bi_alias_p(hn))) and al_truthy(xa_sb_has_p(hn, xa_air_l_st_fnsigs(st)))):
        return xa_air_l_uniq_call_base(hn, st)
    else:
        return xa_air_l_uniq_bi_step(xa_bi_name(hn), args, argc, sh, env, st)

# Builtin step: a fresh container's kind, an ownership-preserving update's target arm, `'div` for `error` (also its
# `__xa_b_error` alias, the `match` fallthrough), or nil.
def xa_air_l_uniq_bi_step(bn, args, argc, sh, env, st):
    fp = xa_air_l_uniq_fresh_base(bn, argc)
    ui = (xa_air_l_uniq_upd_idx(bn, argc) if (fp is None) else -1)
    if (not (fp is None)):
        return fp
    elif (ui >= 0):
        return [cons(nth(ui, args), sh)]
    elif (al_equal(bn, "error") or al_equal(bn, "__xa_contract_fail")):
        return sym("div")
    elif (al_truthy(xa_air_l_apply_vec_p(bn, args, env, st)) and
        (not al_truthy(xa_sb_has_p(symbol_to_string(head(args)), sh)))):
        return "vec"
    else:
        return None

# Value arms of a `cond` whose every clause has a body and whose last test is an unshadowed `t`, `else` or
# `otherwise` (a catch-all for codegen and the uniqueness checker alike, so no fallthrough yields nil), else nil.
def xa_air_l_uniq_cond_arms(cls, sh, env, st, acc):
    if (not (pairp(cls) and
        pairp(head(cls)) and
        al_truthy(xa_air_proper_list_p(head(cls))) and
        pairp(tail(head(cls))))):
        return None
    elif pairp(tail(cls)):
        return xa_air_l_uniq_cond_arms(tail(cls), sh, env, st, cons(cons(xa_air_l_uniq_last(tail(head(cls))), sh), acc))
    elif al_truthy(xa_air_l_uniq_catch_all_p(head(head(cls)), sh, env, st)):
        return cons(cons(xa_air_l_uniq_last(tail(head(cls))), sh), acc)
    else:
        return None

# True for a `cond` test codegen (xa-air-l-is-cond-default-p) and the uniqueness checker both take as unconditional,
# with no walked `let` binder shadowing the keyword.
def xa_air_l_uniq_catch_all_p(tst, sh, env, st):
    return (
        (
            (
                al_bool((not al_truthy(xa_sb_has_p(symbol_to_string(tst), sh))))
                if al_truthy(xa_air_l_is_cond_default_p(tst, env, xa_air_l_st_fnsigs(st)))
                else None
            )
            if (not (tst is None))
            else None
        )
        if symbolp(tst)
        else None
    )

# Value arms of `case` clauses that all have a body, the last one a `t`/`else` default, else nil.
def xa_air_l_uniq_case_arms(cls, sh, acc):
    if (not (pairp(cls) and
        pairp(head(cls)) and
        al_truthy(xa_air_proper_list_p(head(cls))) and
        pairp(tail(head(cls))))):
        return None
    elif pairp(tail(cls)):
        return xa_air_l_uniq_case_arms(tail(cls), sh, cons(cons(xa_air_l_uniq_last(tail(head(cls))), sh), acc))
    elif al_truthy(xa_air_l_is_case_default_p(head(head(cls)))):
        return cons(cons(xa_air_l_uniq_last(tail(head(cls))), sh), acc)
    else:
        return None

# Body value of a walked `let`/`let*` as one arm whose shadow adds the binders, else nil for a malformed form.
def xa_air_l_uniq_let_arm(args, sh, st):
    if (pairp(args) and pairp(tail(args)) and al_truthy(xa_air_proper_list_p(head(args)))):
        sh2 = xa_air_l_uniq_let_shadow(head(args), sh, xa_air_l_st_setqnames(st))
        if al_eq(sh2, sym("bad")):
            return None
        else:
            return [cons(xa_air_l_uniq_last(tail(args)), sh2)]
    else:
        return None

# Last body form of a walked `mv-let` as one arm whose shadow adds its binders as plain names (the uniqueness checker
# binds them shared), else nil for a malformed form or an empty body.
def xa_air_l_uniq_mvlet_arm(args, sh):
    if (pairp(args) and
        pairp(tail(args)) and
        pairp(tail(tail(args))) and
        al_truthy(xa_air_proper_list_p(head(args)))):
        sh2 = xa_air_l_uniq_plain_shadow(head(args), sh)
        if al_eq(sh2, sym("bad")):
            return None
        else:
            return [cons(xa_air_l_uniq_last(tail(tail(args))), sh2)]
    else:
        return None

# Shadow map extended with symbol binders that own nothing (""), or `'bad` for a non-symbol binder.
def xa_air_l_uniq_plain_shadow(vars, sh):
    if (vars is None):
        return sh
    elif ((not symbolp(head(vars))) or (head(vars) is None)):
        return sym("bad")
    else:
        return xa_air_l_uniq_plain_shadow(tail(vars), xa_sb_put(symbol_to_string(head(vars)), "", sh))

# Shadow map extended with a binding list in order: a binder whose initializer is a `(__xa_uniq "kind" ...)` cast (a
# `!T` binding the uniqueness checker verified) owns that kind; any other binder, or a name `__xa_setq` mutates, owns
# none (""); `'bad` for a malformed binding.
def xa_air_l_uniq_let_shadow(bnds, sh, sq):
    if (bnds is None):
        return sh
    else:
        b0 = xa_air_l_let_bind_name(head(bnds))
        if (b0 is None):
            return sym("bad")
        else:
            return xa_air_l_uniq_let_shadow(tail(bnds), xa_sb_put(
                head(b0),
                ("" if al_truthy(xa_sb_has_p(head(b0), sq)) else xa_air_l_uniq_init_kind(nth(1, b0))),
                sh
            ), sq)

# Kind a `!T` binder's `(__xa_uniq "kind" init ...)` initializer casts to, else "" (a contract's non-copying rebind of
# a `cc-borrow` read owns nothing, see xa-cc-borrow-read-p).
def xa_air_l_uniq_init_kind(rhs):
    if (pairp(rhs) and
        symbolp(head(rhs)) and
        (not (head(rhs) is None)) and
        al_equal(symbol_to_string(head(rhs)), "__xa_uniq") and
        pairp(tail(rhs)) and
        pairp(tail(tail(rhs))) and
        stringp(nth(1, rhs)) and
        (not al_truthy(xa_cc_borrow_read_p(nth(2, rhs))))):
        return nth(1, rhs)
    else:
        return ""

# Last element of a non-empty proper list.
def xa_air_l_uniq_last(xs):
    if pairp(tail(xs)):
        return xa_air_l_uniq_last(tail(xs))
    else:
        return head(xs)

# Lower constant-index `__xa_raw_{f64,i64}_ref`: check tag/subtag via `h.is`, refine to the exact raw-struct kind
# after the subtag check, verify header size, load and box the raw field (with overflow-to-bignum for i64), or
# fall back to `rt_b_vec_ref`.
def xa_air_l_emit_raw_checked_ref(sub, obj_v, ci, st):
    reqb = al_wrap((16 + al_wrap((ci * 8))))
    off = al_wrap((11 + al_wrap((al_wrap((ci - 1)) * 8))))
    kstr = ("raw-f64-struct" if al_num_eq(sub, 120) else "raw-i64-struct")
    kr = xa_air_l_emit1("rsk", "b1", "h.is", [[sym("imm-kind"), kstr], [sym("var"), obj_v]], st)
    bl = xa_air_l_fresh_blk("rsl_", tail(kr))
    bf = xa_air_l_fresh_blk("rsf_", tail(bl))
    bs = xa_air_l_fresh_blk("rss_", tail(bf))
    bj = xa_air_l_fresh_blk("rsj_", tail(bs))
    st1 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            [[sym("var"), head(kr)], [sym("blk-ref"), head(bl), None], [sym("blk-ref"), head(bs), None]],
            None,
            None
        ),
        tail(bj)
    )
    st2 = xa_air_l_open_blk(head(bl), None, None, st1)
    vrv = xa_air_l_emit1(
        "rsr",
        "val",
        "h.refine",
        [[sym("var"), obj_v], [sym("imm-fact"), ["kind", kstr]]],
        st2
    )
    rv = head(vrv)
    hdrr = xa_air_l_emit1(
        "rhdr",
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], [sym("var"), rv], [sym("imm-i"), -5]],
        tail(vrv)
    )
    szr = xa_air_l_emit1("rsz", "i64", "l.shr", [[sym("var"), head(hdrr)], [sym("imm-i"), 8]], tail(hdrr))
    szok = xa_air_l_emit1("rlen", "b1", "l.uge", [[sym("var"), head(szr)], [sym("imm-i"), reqb]], tail(szr))
    st3 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            [[sym("var"), head(szok)], [sym("blk-ref"), head(bf), None], [sym("blk-ref"), head(bs), None]],
            None,
            None
        ),
        tail(szok)
    )
    st4 = xa_air_l_open_blk(head(bf), None, None, st3)
    st5 = (
        (
            lambda fvr:
                (
                    lambda bpr:
                        (
                            lambda st4a:
                                (
                                    lambda bxr:
                                        xa_air_l_close_blk(
                                            xa_air_mk_term("jump", [[sym("blk-ref"), head(bj), [[sym("var"), head(bxr)]]]], None, None),
                                            tail(bxr)
                                        )
                                )(xa_air_l_emit1("fbx", "val", "l.tag", [[sym("var"), head(bpr)], [sym("imm-i"), 5]], st4a))
                        )(xa_air_l_emit_0(
                                "l.store",
                                [[sym("imm-type"), "f64"], [sym("var"), head(bpr)], [sym("imm-i"), 8], [sym("var"), head(fvr)]],
                                tail(bpr)
                            ))
                )(xa_air_l_emit1("fbp", "ptr", "l.alloc", [[sym("imm-i"), 16], [sym("imm-i"), 4312]], tail(fvr)))
        )(xa_air_l_emit1(
                "rfv",
                "f64",
                "l.load",
                [[sym("imm-type"), "f64"], [sym("var"), rv], [sym("imm-i"), off]],
                st4
            ))
        if al_num_eq(sub, 120)
        else (
            lambda rvr:
                (
                    lambda iv:
                        (
                            lambda shr:
                                (
                                    lambda ovfr:
                                        (
                                            lambda st4a:
                                                (
                                                    lambda bo:
                                                        (
                                                            lambda bv:
                                                                (
                                                                    lambda st4b:
                                                                        (
                                                                            lambda st4c:
                                                                                (
                                                                                    lambda fwr:
                                                                                        (
                                                                                            lambda st4d:
                                                                                                (
                                                                                                    lambda st4e:
                                                                                                        (
                                                                                                            lambda bvr:
                                                                                                                xa_air_l_close_blk(
                                                                                                                    xa_air_mk_term("jump", [[sym("blk-ref"), head(bj), [[sym("var"), head(bvr)]]]], None, None),
                                                                                                                    tail(bvr)
                                                                                                                )
                                                                                                        )(xa_air_l_emit1("rbg", "val", "call.rt", [[sym("imm-sym"), "rt_i64_to_val"], [sym("var"), iv]], st4e))
                                                                                                )(xa_air_l_open_blk(head(bv), None, ["cold"], st4d))
                                                                                        )(xa_air_l_close_blk(
                                                                                                xa_air_mk_term("jump", [[sym("blk-ref"), head(bj), [[sym("var"), head(fwr)]]]], None, None),
                                                                                                tail(fwr)
                                                                                            ))
                                                                                )(xa_air_l_emit1("rfx", "val", "l.fix.word", [[sym("var"), head(shr)]], st4c))
                                                                        )(xa_air_l_open_blk(head(bo), None, None, st4b))
                                                                )(xa_air_l_close_blk(
                                                                        xa_air_mk_term(
                                                                            "br",
                                                                            [[sym("var"), head(ovfr)], [sym("blk-ref"), head(bv), None], [sym("blk-ref"), head(bo), None]],
                                                                            None,
                                                                            None
                                                                        ),
                                                                        tail(bv)
                                                                    ))
                                                        )(xa_air_l_fresh_blk("rsv_", tail(bo)))
                                                )(xa_air_l_fresh_blk("rso_", st4a))
                                        )(xa_air_l_emit_inst(
                                                xa_air_mk_inst(
                                                    [[head(shr), "i64"], [head(ovfr), "b1"]],
                                                    "l.mul.ovf",
                                                    [[sym("var"), iv], [sym("imm-i"), 8]],
                                                    None,
                                                    None,
                                                    None
                                                ),
                                                tail(ovfr)
                                            ))
                                )(xa_air_l_fresh_val("rov_", tail(shr)))
                        )(xa_air_l_fresh_val("rsh_", tail(rvr)))
                )(head(rvr))
        )(xa_air_l_emit1(
                "rrv",
                "i64",
                "l.load",
                [[sym("imm-type"), "i64"], [sym("var"), rv], [sym("imm-i"), off]],
                st4
            ))
    )
    st6 = xa_air_l_open_blk(head(bs), None, ["cold"], st5)
    cir = xa_air_l_emit_int(ci, st6)
    svr = xa_air_l_emit1(
        "rsv",
        "val",
        "call.rt",
        [[sym("imm-sym"), "rt_b_vec_ref"], [sym("var"), obj_v], [sym("var"), head(cir)]],
        tail(cir)
    )
    st7 = xa_air_l_close_blk(
        xa_air_mk_term("jump", [[sym("blk-ref"), head(bj), [[sym("var"), head(svr)]]]], None, None),
        tail(svr)
    )
    resr = xa_air_l_fresh_val("rr_", st7)
    st8 = xa_air_l_open_blk(head(bj), [[head(resr), "val", None]], None, tail(resr))
    return cons(head(resr), st8)

# Return true when every byte of `s` from index `i` through `n - 1` is 7-bit ASCII (< 128).
def xa_air_l_symcase_ascii_p(s, i, n):
    if (i >= n):
        return True
    elif (al_at(s, i) >= 128):
        return None
    else:
        return xa_air_l_symcase_ascii_p(s, al_wrap((i + 1)), n)

# Sample one discriminating byte from a symbol name (`>= 0` fixed offset, `-1` last, `-2` mid, `<= -100` clamped).
def xa_air_l_symcase_byte_at(s, sel):
    if (sel >= 0):
        return al_at(s, sel)
    elif al_num_eq(sel, -1):
        return al_at(s, al_wrap((al_len(s) - 1)))
    elif (sel <= -100):
        k = al_wrap((-100 - sel))
        lst = al_wrap((al_len(s) - 1))
        return al_at(s, (k if (k < lst) else lst))
    else:
        return al_at(s, (al_len(s) >> 1))

# Pack symbol length and up to two sampled bytes into a compact hash pre-key.
def xa_air_l_symcase_key(s, sel1, sel2):
    n = al_len(s)
    b1 = (0 if (sel1 is None) else xa_air_l_symcase_byte_at(s, sel1))
    b2 = (0 if (sel2 is None) else xa_air_l_symcase_byte_at(s, sel2))
    return al_wrap((al_wrap((n << 16)) + al_wrap((al_wrap((b1 << 8)) + b2))))

# Combine symbol length and three sampled bytes via shifts and XOR when two bytes cannot disambiguate all keys.
def xa_air_l_symcase_key3(s, sel1, sel2, sel3):
    n = al_len(s)
    b1 = xa_air_l_symcase_byte_at(s, sel1)
    b2 = xa_air_l_symcase_byte_at(s, sel2)
    b3 = xa_air_l_symcase_byte_at(s, sel3)
    return (((al_wrap((n << 18)) ^ al_wrap((b1 << 11))) ^ al_wrap((b2 << 5))) ^ b3)

# Build candidate byte-offset selectors `0..lim-1` plus `-1` (last byte) and `-2` (midpoint).
def xa_air_l_symcase_cands_loop(cur, lim, acc):
    if (cur >= lim):
        return reverse(cons(-2, cons(-1, acc)))
    else:
        return xa_air_l_symcase_cands_loop(al_wrap((cur + 1)), lim, cons(cur, acc))

# Build clamped byte-offset selectors `-100 - k` for offsets `k` in `cur..lim-1` to distinguish mixed-length names.
def xa_air_l_symcase_clamp_cands_loop(cur, lim, acc):
    if (cur >= lim):
        return reverse(acc)
    else:
        return xa_air_l_symcase_clamp_cands_loop(al_wrap((cur + 1)), lim, cons(al_wrap((-100 - cur)), acc))

# Take at most `n` leading elements of `xs` to bound the 3-byte selector triple search.
def xa_air_l_symcase_take(xs, n, acc):
    if ((xs is None) or (n <= 0)):
        return reverse(acc)
    else:
        return xa_air_l_symcase_take(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))

# Test whether a 0-, 1-, or 2-byte selector tuple assigns a unique pre-key to every symbol entry.
def xa_air_l_symcase_pair_keys(syms, sel1, sel2, seen, acc):
    if (syms is None):
        return reverse(acc)
    else:
        it = head(syms)
        k = xa_air_l_symcase_key(head(it), sel1, sel2)
        if al_truthy(xa_sb_has_p(k, seen)):
            return None
        else:
            return xa_air_l_symcase_pair_keys(tail(syms), sel1, sel2, xa_sb_put(k, True, seen), cons(cons(k, it), acc))

# Test whether a 3-byte selector triple assigns a unique pre-key to every symbol entry.
def xa_air_l_symcase_pair_keys3(syms, sel1, sel2, sel3, seen, acc):
    if (syms is None):
        return reverse(acc)
    else:
        it = head(syms)
        k = xa_air_l_symcase_key3(head(it), sel1, sel2, sel3)
        if al_truthy(xa_sb_has_p(k, seen)):
            return None
        else:
            return xa_air_l_symcase_pair_keys3(tail(syms), sel1, sel2, sel3, xa_sb_put(k, True, seen), cons(cons(k, it), acc))

# Search pairs of byte-offset selectors for a collision-free symbol pre-key.
def xa_air_l_symcase_find_sels2(syms, c1, rem2, allc):
    if (c1 is None):
        return None
    elif (rem2 is None):
        nx = tail(c1)
        if ((nx is None) or (tail(nx) is None)):
            return None
        else:
            return xa_air_l_symcase_find_sels2(syms, nx, tail(nx), allc)
    else:
        res = xa_air_l_symcase_pair_keys(syms, head(c1), head(rem2), None, None)
        if (not (res is None)):
            return [head(c1), head(rem2), res]
        else:
            return xa_air_l_symcase_find_sels2(syms, c1, tail(rem2), allc)

# Try single byte-offset selectors first before falling back to 2-byte selector pairs.
def xa_air_l_symcase_find_sels1(syms, cands, allc):
    if (cands is None):
        return xa_air_l_symcase_find_sels2(syms, allc, (tail(allc) if pairp(allc) else None), allc)
    else:
        res = xa_air_l_symcase_pair_keys(syms, head(cands), None, None, None)
        if (not (res is None)):
            return [head(cands), None, res]
        else:
            return xa_air_l_symcase_find_sels1(syms, tail(cands), allc)

# Search ordered selector triples from the candidate list for a collision-free 3-byte pre-key.
def xa_air_l_symcase_find_sels3(syms, c1, c2, c3):
    if (c1 is None):
        return None
    elif ((c2 is None) or (tail(c2) is None)):
        if (tail(c1) is None):
            return None
        else:
            n2 = tail(tail(c1))
            return xa_air_l_symcase_find_sels3(syms, tail(c1), n2, (tail(n2) if pairp(n2) else None))
    elif (c3 is None):
        return xa_air_l_symcase_find_sels3(syms, c1, tail(c2), tail(tail(c2)))
    else:
        r = xa_air_l_symcase_pair_keys3(syms, head(c1), head(c2), head(c3), None, None)
        if (not (r is None)):
            return [head(c1), head(c2), head(c3), r]
        else:
            return xa_air_l_symcase_find_sels3(syms, c1, c2, tail(c3))

# Find the simplest collision-free byte-selector tuple (0, 1, 2, or 3 bytes) distinguishing all case symbols.
def xa_air_l_symcase_find_sels(syms, minlen, maxlen):
    res0 = xa_air_l_symcase_pair_keys(syms, None, None, None, None)
    if (not (res0 is None)):
        return [None, None, None, res0]
    else:
        lim = (minlen if (minlen < 16) else 16)
        clim = (maxlen if (maxlen < 16) else 16)
        cands = xa_append_fast(
            xa_air_l_symcase_cands_loop(0, lim, None),
            xa_air_l_symcase_clamp_cands_loop(lim, clim, None)
        )
        r12 = xa_air_l_symcase_find_sels1(syms, cands, cands)
        if (not (r12 is None)):
            return [head(r12), nth(1, r12), None, nth(2, r12)]
        else:
            r3 = xa_air_l_symcase_pair_keys3(syms, 0, -2, -1, None, None)
            if (not (r3 is None)):
                return [0, -2, -1, r3]
            else:
                tc = xa_air_l_symcase_take(cands, 12, None)
                return xa_air_l_symcase_find_sels3(syms, tc, (tail(tc) if pairp(tc) else None), (tail(tail(tc)) if (pairp(tc) and pairp(tail(tc))) else None))

# Round a symbol count up to the next power of two (minimum `p`) for perfect-hash table sizing.
def xa_air_l_symcase_next_pow2(n, p):
    if (p >= n):
        return p
    else:
        return xa_air_l_symcase_next_pow2(n, al_wrap((p * 2)))

# Test whether `((key * mult) >> sh) & mask` maps every symbol pre-key to a distinct table slot.
def xa_air_l_symcase_try_slots(klist, mask, mult, sh, smap):
    if (klist is None):
        return smap
    else:
        it = head(klist)
        key = head(it)
        slot = ((al_wrap((key * mult)) >> (sh & 63)) & mask)
        if al_truthy(xa_sb_has_p(slot, smap)):
            return None
        else:
            return xa_air_l_symcase_try_slots(tail(klist), mask, mult, sh, xa_sb_put(slot, tail(it), smap))

# Search candidate right-shift amounts for a collision-free multiplicative perfect hash.
def xa_air_l_symcase_try_shifts(klist, mask, mult, shifts):
    if (shifts is None):
        return None
    else:
        sh = head(shifts)
        hit = xa_air_l_symcase_try_slots(klist, mask, mult, sh, None)
        if (not (hit is None)):
            return cons(sh, hit)
        else:
            return xa_air_l_symcase_try_shifts(klist, mask, mult, tail(shifts))

# Search candidate hash multipliers for a collision-free slot mapping.
def xa_air_l_symcase_try_mults(klist, mask, mults, shifts):
    if (mults is None):
        return None
    else:
        mult = head(mults)
        hit = xa_air_l_symcase_try_shifts(klist, mask, mult, shifts)
        if (not (hit is None)):
            return cons(mult, hit)
        else:
            return xa_air_l_symcase_try_mults(klist, mask, tail(mults), shifts)

# Search candidate power-of-two table sizes (up to 256) for a minimal collision-free perfect hash.
def xa_air_l_symcase_try_ms(klist, ms, mults, shifts):
    if (ms is None):
        return None
    else:
        m = head(ms)
        hit = xa_air_l_symcase_try_mults(klist, al_wrap((m - 1)), mults, shifts)
        if (not (hit is None)):
            return [m, head(hit), head(tail(hit)), tail(tail(hit))]
        else:
            return xa_air_l_symcase_try_ms(klist, tail(ms), mults, shifts)

# Solve an O(1) multiplicative perfect hash `(sel1 sel2 msz mult sh smap sel3)` for a symbol `case`, or nil.
def xa_air_l_symcase_solve(syms, cnt, minlen, maxlen):
    sels = xa_air_l_symcase_find_sels(syms, minlen, maxlen)
    if (sels is None):
        return None
    else:
        sel1 = head(sels)
        sel2 = nth(1, sels)
        sel3 = nth(2, sels)
        klist = nth(3, sels)
        m0 = xa_air_l_symcase_next_pow2(cnt, 4)
        m1 = (al_wrap((m0 * 2)) if (al_wrap((m0 * 2)) < 256) else 256)
        m2 = (al_wrap((m0 * 4)) if (al_wrap((m0 * 4)) < 256) else 256)
        ms = (None if (m0 > 256) else ([256] if al_num_eq(m0, 256) else ([m0, m1] if al_num_eq(m1, m2) else [m0, m1, m2])))
        s1 = [16, 8, 0, 12, 4, 20, 24, 28, 22, 18, 14, 10, 6, 2, 26, 30, 32, 34, 36]
        h1 = xa_air_l_symcase_try_ms(klist, ms, [1], [0, 8, 16, 1, 2, 4, 12, 20])
        sol = (
            h1
            if (not (h1 is None))
            else xa_air_l_symcase_try_ms(klist, ms, [
                1103515245,
                1664525,
                2147483629,
                1597334677,
                2050157723,
                1839767929,
                134775813,
                2000000033,
                1013904223,
                48271
            ], s1)
        )
        if (sol is None):
            return None
        else:
            return [sel1, sel2, head(sol), nth(1, sol), nth(2, sol), nth(3, sol), sel3]

# Bucket canonical symbol names by first byte and length. Reject skewed tables rather than growing a linear search.
def xa_air_l_symcase_prefix_slots(syms, mask, slots):
    if (syms is None):
        return slots
    else:
        it = head(syms)
        s = head(it)
        k = (al_wrap((al_at(s, 0) + al_wrap((al_len(s) << 2)))) & mask)
        bucket = xa_sb_get_val(k, slots)
        if (pairp(bucket) and pairp(tail(bucket)) and pairp(tail(tail(bucket)))):
            return None
        else:
            return xa_air_l_symcase_prefix_slots(tail(syms), mask, xa_sb_put(k, cons(tail(it), bucket), slots))

# Prefer a cheap bounded prefix dispatch on medium-sized, well-distributed cases; keep the PHF for skewed names.
def xa_air_l_symcase_prefix(syms, cnt):
    if ((cnt >= 12) and (cnt <= 64)):
        n = xa_air_l_symcase_next_pow2(al_wrap((cnt * 2)), 32)
        slots = xa_air_l_symcase_prefix_slots(syms, al_wrap((n - 1)), {})
        if (slots is None):
            return None
        else:
            return [sym("prefix"), n, slots]
    else:
        return None

# Classify and deduplicate one `case` clause's keys (nil, t, PHF/non-PHF symbol, fixnum, other), keeping first match.
def xa_air_l_case_scan_keys(keys, arm_idx, pst, kept_p):
    if (keys is None):
        return cons(kept_p, pst)
    else:
        k = head(keys)
        rem = tail(keys)
        seen_sym = nth(0, pst)
        seen_fx = nth(1, pst)
        seen_nil = nth(2, pst)
        t_arm = nth(3, pst)
        pi = nth(4, pst)
        nonphf = nth(5, pst)
        fi = nth(6, pst)
        all_rev = nth(7, pst)
        if (k is None):
            if al_truthy(seen_nil):
                return xa_air_l_case_scan_keys(rem, arm_idx, pst, kept_p)
            else:
                return xa_air_l_case_scan_keys(rem, arm_idx, [seen_sym, seen_fx, True, t_arm, pi, nonphf, fi, cons([None, None, arm_idx], all_rev)], True)
        elif (al_eq(k, True) or (symbolp(k) and al_equal(string_downcase(symbol_to_string(k)), "t"))):
            if (not (t_arm is None)):
                return xa_air_l_case_scan_keys(rem, arm_idx, pst, kept_p)
            else:
                return xa_air_l_case_scan_keys(rem, arm_idx, [seen_sym, seen_fx, seen_nil, arm_idx, pi, nonphf, fi, cons([True, True, arm_idx], all_rev)], True)
        elif symbolp(k):
            orig = symbol_to_string(k)
            low = string_downcase(orig)
            if al_truthy(xa_sb_has_p(low, seen_sym)):
                return xa_air_l_case_scan_keys(rem, arm_idx, pst, kept_p)
            else:
                nsym = xa_sb_put(low, True, seen_sym)
                slen = al_len(low)
                if ((slen >= 1) and (slen < 256) and al_truthy(xa_air_l_symcase_ascii_p(low, 0, slen))):
                    pc = nth(1, pi)
                    nmin = (slen if al_num_eq(pc, 0) else (slen if (slen < nth(2, pi)) else nth(2, pi)))
                    nmax = (slen if al_num_eq(pc, 0) else (slen if (slen > nth(3, pi)) else nth(3, pi)))
                    npi = [cons([low, orig, arm_idx], nth(0, pi)), al_wrap((pc + 1)), nmin, nmax]
                    return xa_air_l_case_scan_keys(rem, arm_idx, [nsym, seen_fx, seen_nil, t_arm, npi, nonphf, fi, cons([sym("phf-sym"), orig, arm_idx], all_rev)], True)
                else:
                    return xa_air_l_case_scan_keys(rem, arm_idx, [
                        nsym,
                        seen_fx,
                        seen_nil,
                        t_arm,
                        pi,
                        cons([orig, arm_idx], nonphf),
                        fi,
                        cons([sym("nonphf-sym"), orig, arm_idx], all_rev)
                    ], True)
        elif (numberp(k) and (not f64p(k)) and al_truthy(xa_air_l_fixnum_fits(k))):
            if al_truthy(xa_sb_has_p(k, seen_fx)):
                return xa_air_l_case_scan_keys(rem, arm_idx, pst, kept_p)
            else:
                nfx = xa_sb_put(k, True, seen_fx)
                fc = nth(1, fi)
                nmin = (k if al_num_eq(fc, 0) else (k if (k < nth(2, fi)) else nth(2, fi)))
                nmax = (k if al_num_eq(fc, 0) else (k if (k > nth(3, fi)) else nth(3, fi)))
                nfi = [cons(cons(k, arm_idx), nth(0, fi)), al_wrap((fc + 1)), nmin, nmax]
                return xa_air_l_case_scan_keys(rem, arm_idx, [seen_sym, nfx, seen_nil, t_arm, pi, nonphf, nfi, cons([sym("fix"), k, arm_idx], all_rev)], True)
        else:
            return xa_air_l_case_scan_keys(rem, arm_idx, [seen_sym, seen_fx, seen_nil, t_arm, pi, nonphf, fi, cons([sym("other"), k, arm_idx], all_rev)], True)

# Scan `case` clauses up to the first default clause; return `(pst arms def-body)` or nil on malformed syntax.
def xa_air_l_case_scan_clauses(cls, pst, arms_rev, next_arm):
    if (cls is None):
        return [pst, reverse(arms_rev), None]
    else:
        cl = head(cls)
        rem = tail(cls)
        if (not (pairp(cl) and al_truthy(xa_air_proper_list_p(cl)))):
            return None
        else:
            hd = head(cl)
            body = tail(cl)
            if al_truthy(xa_air_l_is_case_default_p(hd)):
                return [pst, reverse(arms_rev), body]
            elif (pairp(hd) and (not al_truthy(xa_air_proper_list_p(hd)))):
                return None
            else:
                keys = (None if (hd is None) else (hd if pairp(hd) else [hd]))
                if (keys is None):
                    return xa_air_l_case_scan_clauses(rem, pst, arms_rev, next_arm)
                else:
                    kr = xa_air_l_case_scan_keys(keys, next_arm, pst, None)
                    if al_truthy(head(kr)):
                        return xa_air_l_case_scan_clauses(rem, tail(kr), cons(cons(next_arm, body), arms_rev), al_wrap((next_arm + 1)))
                    else:
                        return xa_air_l_case_scan_clauses(rem, tail(kr), arms_rev, next_arm)

# Keep only keys that can still match in the fallback chain after tag-partitioned symbol PHF and/or fixnum dispatch.
def xa_air_l_case_filter_rem(items, use_sym, use_fx, acc):
    if (items is None):
        return reverse(acc)
    else:
        it = head(items)
        kd = nth(0, it)
        rem = tail(items)
        if (al_eq(kd, sym("phf-sym")) or al_eq(kd, sym("nonphf-sym"))):
            if al_truthy(use_sym):
                return xa_air_l_case_filter_rem(rem, use_sym, use_fx, acc)
            else:
                return xa_air_l_case_filter_rem(rem, use_sym, use_fx, cons([sym("sym"), nth(1, it), nth(2, it)], acc))
        elif al_eq(kd, True):
            if al_truthy(use_sym):
                return xa_air_l_case_filter_rem(rem, use_sym, use_fx, acc)
            else:
                return xa_air_l_case_filter_rem(rem, use_sym, use_fx, cons(it, acc))
        elif al_eq(kd, sym("fix")):
            if al_truthy(use_fx):
                return xa_air_l_case_filter_rem(rem, use_sym, use_fx, acc)
            else:
                return xa_air_l_case_filter_rem(rem, use_sym, use_fx, cons(it, acc))
        else:
            return xa_air_l_case_filter_rem(rem, use_sym, use_fx, cons(it, acc))

# Plan fast-path `case` lowering (symbol PHF and/or fixnum switch/BST plus remaining chain), or nil to use the linear chain.
def xa_air_l_case_plan(cls):
    init_pst = [{}, {}, None, None, [None, 0, 0, 0], None, [None, 0, 0, 0], None]
    sc = xa_air_l_case_scan_clauses(cls, init_pst, None, 0)
    if (sc is None):
        return None
    else:
        pst = nth(0, sc)
        arms = nth(1, sc)
        def_body = nth(2, sc)
        t_arm = nth(3, pst)
        pi = nth(4, pst)
        phf_syms = reverse(nth(0, pi))
        phf_cnt = nth(1, pi)
        phf_min = nth(2, pi)
        phf_max = nth(3, pi)
        nonphf = reverse(nth(5, pst))
        fi = nth(6, pst)
        fx_items = reverse(nth(0, fi))
        fx_cnt = nth(1, fi)
        fx_min = nth(2, fi)
        fx_max = nth(3, fi)
        all_items = reverse(nth(7, pst))
        prefix = xa_air_l_symcase_prefix(phf_syms, phf_cnt)
        sol = (prefix if al_truthy(prefix) else (xa_air_l_symcase_solve(phf_syms, phf_cnt, phf_min, phf_max) if ((phf_cnt >= 4) and (phf_cnt <= 256)) else None))
        use_sym = al_bool((not (sol is None)))
        use_fx = al_bool((fx_cnt >= 4))
        if ((not al_truthy(use_sym)) and (not al_truthy(use_fx))):
            return None
        else:
            sym_spec = ([sol, phf_min, phf_max, t_arm, nonphf] if al_truthy(use_sym) else None)
            fx_spec = ([fx_items, fx_cnt, fx_min, fx_max] if al_truthy(use_fx) else None)
            rem_items = xa_air_l_case_filter_rem(all_items, use_sym, use_fx, None)
            return [arms, def_body, sym_spec, fx_spec, rem_items]

# Allocate one shared arm block per reachable `case` clause and return `(arm-blk-map arm-blks st)`.
def xa_air_l_case_alloc_arms(arms, ab_map, ab_acc, st):
    if (arms is None):
        return [ab_map, reverse(ab_acc), st]
    else:
        a = head(arms)
        br = xa_air_l_fresh_blk("csa_", st)
        ab = head(br)
        return xa_air_l_case_alloc_arms(tail(arms), xa_sb_put(head(a), ab, ab_map), cons(cons(ab, tail(a)), ab_acc), tail(br))

# Emit AIR-L instructions loading and zero-extending one discriminating byte from symbol name `nm` (length `ln`).
def xa_air_l_symcase_emit_byte(nm, ln, lm1_opt, sel, st):
    if (sel >= 0):
        rb = xa_air_l_emit1(
            "csb",
            "i8",
            "l.load",
            [[sym("imm-type"), "i8"], [sym("var"), nm], [sym("imm-i"), al_wrap((14 + sel))]],
            st
        )
        return xa_air_l_emit1(
            "csbz",
            "i64",
            "l.zext",
            [[sym("imm-type"), "i64"], [sym("var"), head(rb)]],
            tail(rb)
        )
    elif al_num_eq(sel, -1):
        ri = (
            xa_air_l_emit1("csi", "i64", "l.sub", [[sym("var"), ln], [sym("imm-i"), 1]], st)
            if (lm1_opt is None)
            else cons(lm1_opt, st)
        )
        rb = xa_air_l_emit1(
            "csb",
            "i8",
            "l.loadx",
            [
                [sym("imm-type"), "i8"],
                [sym("var"), nm],
                [sym("var"), head(ri)],
                [sym("imm-i"), 1],
                [sym("imm-i"), 14]
            ],
            tail(ri)
        )
        return xa_air_l_emit1(
            "csbz",
            "i64",
            "l.zext",
            [[sym("imm-type"), "i64"], [sym("var"), head(rb)]],
            tail(rb)
        )
    elif (sel <= -100):
        k = al_wrap((-100 - sel))
        rl = (
            xa_air_l_emit1("csl", "i64", "l.sub", [[sym("var"), ln], [sym("imm-i"), 1]], st)
            if (lm1_opt is None)
            else cons(lm1_opt, st)
        )
        rc = xa_air_l_emit1("csc", "b1", "l.ult", [[sym("var"), head(rl)], [sym("imm-i"), k]], tail(rl))
        ri = xa_air_l_emit1(
            "csi",
            "i64",
            "l.select",
            [[sym("var"), head(rc)], [sym("var"), head(rl)], [sym("imm-i"), k]],
            tail(rc)
        )
        rb = xa_air_l_emit1(
            "csb",
            "i8",
            "l.loadx",
            [
                [sym("imm-type"), "i8"],
                [sym("var"), nm],
                [sym("var"), head(ri)],
                [sym("imm-i"), 1],
                [sym("imm-i"), 14]
            ],
            tail(ri)
        )
        return xa_air_l_emit1(
            "csbz",
            "i64",
            "l.zext",
            [[sym("imm-type"), "i64"], [sym("var"), head(rb)]],
            tail(rb)
        )
    else:
        ri = xa_air_l_emit1("csi", "i64", "l.shr", [[sym("var"), ln], [sym("imm-i"), 1]], st)
        rb = xa_air_l_emit1(
            "csb",
            "i8",
            "l.loadx",
            [
                [sym("imm-type"), "i8"],
                [sym("var"), nm],
                [sym("var"), head(ri)],
                [sym("imm-i"), 1],
                [sym("imm-i"), 14]
            ],
            tail(ri)
        )
        return xa_air_l_emit1(
            "csbz",
            "i64",
            "l.zext",
            [[sym("imm-type"), "i64"], [sym("var"), head(rb)]],
            tail(rb)
        )

# Emit AIR-L instructions computing the packed length+bytes hash pre-key matching `xa-air-l-symcase-key`/`key3`.
def xa_air_l_symcase_emit_key(nm, ln, lm1_opt, sel1, sel2, sel3, st):
    if (not (sel3 is None)):
        k0 = xa_air_l_emit1("csk", "i64", "l.shl", [[sym("var"), ln], [sym("imm-i"), 18]], st)
        b1 = xa_air_l_symcase_emit_byte(nm, ln, lm1_opt, sel1, tail(k0))
        s1 = xa_air_l_emit1("css", "i64", "l.shl", [[sym("var"), head(b1)], [sym("imm-i"), 11]], tail(b1))
        k1 = xa_air_l_emit1("csk", "i64", "l.xor", [[sym("var"), head(k0)], [sym("var"), head(s1)]], tail(s1))
        b2 = xa_air_l_symcase_emit_byte(nm, ln, lm1_opt, sel2, tail(k1))
        s2 = xa_air_l_emit1("css", "i64", "l.shl", [[sym("var"), head(b2)], [sym("imm-i"), 5]], tail(b2))
        k2 = xa_air_l_emit1("csk", "i64", "l.xor", [[sym("var"), head(k1)], [sym("var"), head(s2)]], tail(s2))
        b3 = xa_air_l_symcase_emit_byte(nm, ln, lm1_opt, sel3, tail(k2))
        return xa_air_l_emit1("csk", "i64", "l.xor", [[sym("var"), head(k2)], [sym("var"), head(b3)]], tail(b3))
    else:
        k0 = xa_air_l_emit1("csk", "i64", "l.shl", [[sym("var"), ln], [sym("imm-i"), 16]], st)
        k1 = (
            k0
            if (sel1 is None)
            else (
                lambda b1:
                    (
                        lambda s1:
                            xa_air_l_emit1("csk", "i64", "l.or", [[sym("var"), head(k0)], [sym("var"), head(s1)]], tail(s1))
                    )(xa_air_l_emit1("css", "i64", "l.shl", [[sym("var"), head(b1)], [sym("imm-i"), 8]], tail(b1)))
            )(xa_air_l_symcase_emit_byte(nm, ln, lm1_opt, sel1, tail(k0)))
        )
        if (sel2 is None):
            return k1
        else:
            b2 = xa_air_l_symcase_emit_byte(nm, ln, lm1_opt, sel2, tail(k1))
            return xa_air_l_emit1("csk", "i64", "l.or", [[sym("var"), head(k1)], [sym("var"), head(b2)]], tail(b2))

# Build dense `sw-arm` entries for all `0..lim-1` PHF slots, allocating a verification block for each occupied slot.
def xa_air_l_symcase_build_slots(idx, lim, smap, ab_map, miss_b, margs, sw_acc, sb_acc, st):
    if (idx >= lim):
        return [reverse(sw_acc), reverse(sb_acc), st]
    else:
        hit = xa_sb_get_val(idx, smap)
        if (hit is None):
            return xa_air_l_symcase_build_slots(al_wrap((idx + 1)), lim, smap, ab_map, miss_b, margs, cons([sym("sw-arm"), idx, [sym("blk-ref"), miss_b, margs]], sw_acc), sb_acc, st)
        else:
            br = xa_air_l_fresh_blk("css_", st)
            sb = head(br)
            ab = xa_sb_get_val(nth(2, hit), ab_map)
            return xa_air_l_symcase_build_slots(al_wrap((idx + 1)), lim, smap, ab_map, miss_b, margs, cons([sym("sw-arm"), idx, [sym("blk-ref"), sb, margs]], sw_acc), cons([sb, nth(1, hit), ab], sb_acc), tail(br))

# Emit exact `h.eq` symbol verification blocks for every occupied PHF slot.
def xa_air_l_symcase_emit_slot_blks(sblks, subj, miss_b, st):
    if (sblks is None):
        return st
    else:
        it = head(sblks)
        sb = nth(0, it)
        orig = nth(1, it)
        ab = nth(2, it)
        st1 = xa_air_l_open_blk_mut(sb, None, None, st)
        sr = xa_air_l_emit_sym(orig, st1)
        er = xa_air_l_emit1("cse", "b1", "h.eq", [[sym("var"), subj], [sym("var"), head(sr)]], tail(sr))
        st2 = xa_air_l_close_blk(xa_air_l_br_term(head(er), ab, miss_b, tail(er)), tail(er))
        return xa_air_l_symcase_emit_slot_blks(tail(sblks), subj, miss_b, st2)

# Emit the linear `h.eq` tail chain for excluded non-PHF symbol keys (empty, >= 256 bytes, or non-ASCII).
def xa_air_l_symcase_emit_nonphf(items, subj, ab_map, def_b, st):
    it = head(items)
    rem = tail(items)
    ab = xa_sb_get_val(nth(1, it), ab_map)
    sr = xa_air_l_emit_sym(nth(0, it), st)
    er = xa_air_l_emit1("csne", "b1", "h.eq", [[sym("var"), subj], [sym("var"), head(sr)]], tail(sr))
    if (rem is None):
        return xa_air_l_close_blk(xa_air_l_br_term(head(er), ab, def_b, tail(er)), tail(er))
    else:
        br = xa_air_l_fresh_blk("csnt_", tail(er))
        nb = head(br)
        __th_1 = br
        __th_2 = tail(__th_1)
        __th_3 = xa_air_l_close_blk(xa_air_l_br_term(head(er), ab, nb, tail(br)), __th_2)
        __th_4 = xa_air_l_open_blk_mut(nb, None, None, __th_3)
        return xa_air_l_symcase_emit_nonphf(rem, subj, ab_map, def_b, __th_4)

# Build a dense switch with one exact-match chain per nonempty bucket; misses keep the non-PHF fallback.
def xa_air_l_symcase_prefix_arms(idx, n, slots, miss_b, margs, arms, checks, st):
    if (idx >= n):
        return [reverse(arms), checks, st]
    else:
        bucket = xa_sb_get_val(idx, slots)
        b = (cons(miss_b, st) if (bucket is None) else xa_air_l_fresh_blk("csp_", st))
        return xa_air_l_symcase_prefix_arms(al_wrap((idx + 1)), n, slots, miss_b, margs, cons([sym("sw-arm"), idx, [sym("blk-ref"), head(b), margs]], arms), (checks if (bucket is None) else cons(cons(head(b), bucket), checks)), tail(b))

# Compare the interned symbol, not just the hash, so an unlisted name can never select a case body.
def xa_air_l_symcase_prefix_checks(checks, subj, ab_map, miss_b, st):
    if (checks is None):
        return st
    else:
        entry = head(checks)
        __th_1 = st
        __th_2 = xa_air_l_open_blk_mut(head(entry), None, None, __th_1)
        __th_3 = xa_air_l_symcase_emit_nonphf(reverse(tail(entry)), subj, ab_map, miss_b, __th_2)
        return xa_air_l_symcase_prefix_checks(tail(checks), subj, ab_map, miss_b, __th_3)

# Dispatch on a canonical name's first byte and length. Even an empty name has a NUL byte at offset zero.
def xa_air_l_symcase_emit_prefix(nm, ln, subj, sol, ab_map, miss_b, st):
    n = nth(1, sol)
    br = xa_air_l_symcase_emit_byte(nm, ln, None, 0, st)
    lr = xa_air_l_emit1("cspl", "i64", "l.shl", [[sym("var"), ln], [sym("imm-i"), 2]], tail(br))
    kr = xa_air_l_emit1("cspk", "i64", "l.add", [[sym("var"), head(br)], [sym("var"), head(lr)]], tail(lr))
    sr = xa_air_l_emit1(
        "csps",
        "i64",
        "l.and",
        [[sym("var"), head(kr)], [sym("imm-i"), al_wrap((n - 1))]],
        tail(kr)
    )
    margs = xa_air_l_mut_blk_args(tail(sr))
    ar = xa_air_l_symcase_prefix_arms(0, n, nth(2, sol), miss_b, margs, None, None, tail(sr))
    sw = xa_air_mk_term(
        "switch",
        cons([sym("var"), head(sr)], xa_append_fast(nth(0, ar), [[sym("blk-ref"), miss_b, margs]])),
        None,
        None
    )
    st1 = xa_air_l_close_blk(sw, nth(2, ar))
    return xa_air_l_symcase_prefix_checks(nth(1, ar), subj, ab_map, miss_b, st1)

# Emit the O(1) symbol dispatch subgraph and check its candidate names by identity.
def xa_air_l_symcase_emit(sym_b, subj, sym_spec, ab_map, def_b, st):
    sol = nth(0, sym_spec)
    t_arm = nth(3, sym_spec)
    nonphf = nth(4, sym_spec)
    mr = (cons(def_b, st) if (nonphf is None) else xa_air_l_fresh_blk("csnp_", st))
    miss_b = head(mr)
    st0 = xa_air_l_open_blk_mut(sym_b, None, None, tail(mr))
    st1 = (
        st0
        if (t_arm is None)
        else (
            lambda tab:
                (
                    lambda tv:
                        (
                            lambda te:
                                (
                                    lambda bp:
                                        (
                                            lambda __th_1:
                                                (
                                                    lambda __th_2:
                                                        (
                                                            lambda __th_3:
                                                                xa_air_l_open_blk_mut(head(bp), None, None, __th_3)
                                                        )(xa_air_l_close_blk(xa_air_l_br_term(head(te), tab, head(bp), tail(bp)), __th_2))
                                                )(tail(__th_1))
                                        )(bp)
                                )(xa_air_l_fresh_blk("csph_", tail(te)))
                        )(xa_air_l_emit1("cst", "b1", "h.eq", [[sym("var"), subj], [sym("var"), head(tv)]], tail(tv)))
                )(xa_air_l_emit_t(st0))
        )(xa_sb_get_val(t_arm, ab_map))
    )
    subjr = xa_air_l_emit1(
        "cssr",
        "val",
        "h.refine",
        [[sym("var"), subj], [sym("imm-fact"), ["kind", "symbol"]]],
        st1
    )
    nmr = xa_air_l_emit1(
        "csnm",
        "val",
        "l.load",
        [[sym("imm-type"), "val"], [sym("var"), head(subjr)], [sym("imm-i"), 5]],
        tail(subjr)
    )
    nm = head(nmr)
    lnr = xa_air_l_emit1(
        "csln",
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], [sym("var"), nm], [sym("imm-i"), 6]],
        tail(nmr)
    )
    ln = head(lnr)
    st2 = (
        xa_air_l_symcase_emit_prefix(nm, ln, subj, sol, ab_map, miss_b, tail(lnr))
        if al_eq(head(sol), sym("prefix"))
        else xa_air_l_symcase_emit_phf(nm, ln, subj, sym_spec, ab_map, miss_b, tail(lnr))
    )
    if (nonphf is None):
        return st2
    else:
        return xa_air_l_symcase_emit_nonphf(nonphf, subj, ab_map, def_b, xa_air_l_open_blk_mut(miss_b, None, None, st2))

# Emit the multiplicative PHF when the bounded prefix buckets are unsuitable.
def xa_air_l_symcase_emit_phf(nm, ln, subj, sym_spec, ab_map, miss_b, st):
    sol = nth(0, sym_spec)
    minlen = nth(1, sym_spec)
    maxlen = nth(2, sym_spec)
    sel1 = nth(0, sol)
    sel2 = nth(1, sol)
    msz = nth(2, sol)
    mult = nth(3, sol)
    sh = nth(4, sol)
    smap = nth(5, sol)
    sel3 = nth(6, sol)
    lres = (
        (
            lambda r:
                [None, head(r), tail(r)]
        )(xa_air_l_emit1("cslk", "b1", "l.eq", [[sym("var"), ln], [sym("imm-i"), minlen]], st))
        if al_num_eq(minlen, maxlen)
        else (
            lambda dr:
                (
                    lambda r:
                        [(head(dr) if al_num_eq(minlen, 1) else None), head(r), tail(r)]
                )(xa_air_l_emit1(
                        "cslk",
                        "b1",
                        "l.ule",
                        [[sym("var"), head(dr)], [sym("imm-i"), al_wrap((maxlen - minlen))]],
                        tail(dr)
                    ))
        )(xa_air_l_emit1("csld", "i64", "l.sub", [[sym("var"), ln], [sym("imm-i"), minlen]], st))
    )
    lm1_opt = nth(0, lres)
    lok_v = nth(1, lres)
    bh = xa_air_l_fresh_blk("csh_", nth(2, lres))
    st2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_air_l_open_blk_mut(head(bh), None, None, __th_3)
                    )(xa_air_l_close_blk(xa_air_l_br_term(lok_v, head(bh), miss_b, tail(bh)), __th_2))
            )(tail(__th_1))
    )(bh)
    sr = (
        cons(ln, st2)
        if ((sel1 is None) and
            (sel2 is None) and
            (sel3 is None) and
            al_num_eq(mult, 1) and
            al_num_eq(sh, 16))
        else (
            lambda kr:
                (
                    lambda pr:
                        (
                            pr
                            if al_num_eq(sh, 0)
                            else xa_air_l_emit1("csh", "i64", "l.shr", [[sym("var"), head(pr)], [sym("imm-i"), sh]], tail(pr))
                        )
                )((
                        kr
                        if al_num_eq(mult, 1)
                        else xa_air_l_emit1("csm", "i64", "l.mul", [[sym("var"), head(kr)], [sym("imm-i"), mult]], tail(kr))
                    ))
        )(xa_air_l_symcase_emit_key(nm, ln, lm1_opt, sel1, sel2, sel3, st2))
    )
    slr = xa_air_l_emit1(
        "cssl",
        "i64",
        "l.and",
        [[sym("var"), head(sr)], [sym("imm-i"), al_wrap((msz - 1))]],
        tail(sr)
    )
    margs = xa_air_l_mut_blk_args(tail(slr))
    slb = xa_air_l_symcase_build_slots(0, msz, smap, ab_map, miss_b, margs, None, None, tail(slr))
    sw_arms = nth(0, slb)
    sblks = nth(1, slb)
    sw_term = xa_air_mk_term(
        "switch",
        cons([sym("var"), head(slr)], xa_append_fast(sw_arms, [[sym("blk-ref"), miss_b, margs]])),
        None,
        None
    )
    st3 = xa_air_l_close_blk(sw_term, nth(2, slb))
    return xa_air_l_symcase_emit_slot_blks(sblks, subj, miss_b, st3)

# Wrap each `(key . arm-idx)` pair into a singleton sorted run for bottom-up tail-recursive merge sort.
def xa_air_l_case_fx_runs(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_air_l_case_fx_runs(tail(xs), cons([head(xs)], acc))

# Merge two sorted lists of `(key . arm-idx)` pairs by ascending fixnum key.
def xa_air_l_case_fx_merge(a, b, acc):
    if (a is None):
        return xa_rev_prepend(acc, b)
    elif (b is None):
        return xa_rev_prepend(acc, a)
    elif (head(head(a)) < head(head(b))):
        return xa_air_l_case_fx_merge(tail(a), b, cons(head(a), acc))
    else:
        return xa_air_l_case_fx_merge(a, tail(b), cons(head(b), acc))

# Perform one pairwise merge pass over a list of sorted fixnum-key runs.
def xa_air_l_case_fx_merge_pass(runs, acc):
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        return xa_air_l_case_fx_merge_pass(tail(tail(runs)), cons(xa_air_l_case_fx_merge(head(runs), head(tail(runs)), None), acc))

# Sort `(key . arm-idx)` runs to a single ascending list using bottom-up merge sort.
def xa_air_l_case_fx_sort_loop(runs):
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return xa_air_l_case_fx_sort_loop(xa_air_l_case_fx_merge_pass(runs, None))

# Build `sw-arm` operands mapping each fixnum `(key . arm-idx)` entry to its shared arm block.
def xa_air_l_case_fx_mk_arms(items, ab_map, margs, acc):
    if (items is None):
        return reverse(acc)
    else:
        it = head(items)
        ab = xa_sb_get_val(tail(it), ab_map)
        return xa_air_l_case_fx_mk_arms(tail(items), ab_map, margs, cons([sym("sw-arm"), head(it), [sym("blk-ref"), ab, margs]], acc))

# Emit a balanced binary search tree of `l.lt`/`l.eq` compares over sorted vector `arr` using an explicit worklist.
def xa_air_l_case_fx_emit_bst(work, arr, kv, ab_map, def_b, st):
    if (work is None):
        return st
    else:
        item = head(work)
        rem = tail(work)
        blk = nth(0, item)
        lo = nth(1, item)
        hi = nth(2, item)
        open_p = nth(3, item)
        n = al_wrap((hi - lo))
        st0 = (st if al_truthy(open_p) else xa_air_l_open_blk_mut(blk, None, None, st))
        if al_num_eq(n, 1):
            e0 = al_vec_ref(arr, lo)
            ab0 = xa_sb_get_val(tail(e0), ab_map)
            cr = xa_air_l_emit1("csbe", "b1", "l.eq", [[sym("var"), kv], [sym("imm-i"), head(e0)]], st0)
            st1 = xa_air_l_close_blk(xa_air_l_br_term(head(cr), ab0, def_b, tail(cr)), tail(cr))
            return xa_air_l_case_fx_emit_bst(rem, arr, kv, ab_map, def_b, st1)
        elif al_num_eq(n, 2):
            e0 = al_vec_ref(arr, lo)
            ab0 = xa_sb_get_val(tail(e0), ab_map)
            br1 = xa_air_l_fresh_blk("csb_", st0)
            cr = xa_air_l_emit1("csbe", "b1", "l.eq", [[sym("var"), kv], [sym("imm-i"), head(e0)]], tail(br1))
            st1 = xa_air_l_close_blk(xa_air_l_br_term(head(cr), ab0, head(br1), tail(cr)), tail(cr))
            return xa_air_l_case_fx_emit_bst(cons([head(br1), al_wrap((lo + 1)), hi, None], rem), arr, kv, ab_map, def_b, st1)
        else:
            mid = al_wrap((lo + (n >> 1)))
            piv = head(al_vec_ref(arr, mid))
            brl = xa_air_l_fresh_blk("csbl_", st0)
            brr = xa_air_l_fresh_blk("csbr_", tail(brl))
            cr = xa_air_l_emit1("csbl", "b1", "l.lt", [[sym("var"), kv], [sym("imm-i"), piv]], tail(brr))
            st1 = xa_air_l_close_blk(xa_air_l_br_term(head(cr), head(brl), head(brr), tail(cr)), tail(cr))
            return xa_air_l_case_fx_emit_bst(cons([head(brl), lo, mid, None], cons([head(brr), mid, hi, None], rem)), arr, kv, ab_map, def_b, st1)

# Emit fixnum `case` dispatch inside `int-b`: unbox `k`, then emit a dense/small `switch` or O(log n) balanced BST.
def xa_air_l_case_fx_emit(int_b, subj, bits_opt, fx_spec, ab_map, def_b, st):
    fx_items = nth(0, fx_spec)
    fx_cnt = nth(1, fx_spec)
    fx_min = nth(2, fx_spec)
    fx_max = nth(3, fx_spec)
    span = ((fx_max - fx_min) + 1)
    dense_p = (
        al_bool((span > 0)) and
        (al_bool((span <= 256)) and al_bool((span <= (al_wrap((2 * fx_cnt)) + 8))))
    )
    st0 = xa_air_l_open_blk_mut(int_b, None, None, st)
    wr = (
        xa_air_l_emit1("sww", "i64", "l.val.bits", [[sym("var"), subj]], st0)
        if (bits_opt is None)
        else cons(bits_opt, st0)
    )
    kr = xa_air_l_emit1("swk", "i64", "l.sar", [[sym("var"), head(wr)], [sym("imm-i"), 3]], tail(wr))
    if (al_truthy(dense_p) or (fx_cnt < 8)):
        margs = xa_air_l_mut_blk_args(tail(kr))
        sw_arms = xa_air_l_case_fx_mk_arms(fx_items, ab_map, margs, None)
        sw_term = xa_air_mk_term(
            "switch",
            cons([sym("var"), head(kr)], xa_append_fast(sw_arms, [[sym("blk-ref"), def_b, margs]])),
            None,
            None
        )
        return xa_air_l_close_blk(sw_term, tail(kr))
    else:
        sorted = xa_air_l_case_fx_sort_loop(xa_air_l_case_fx_runs(fx_items, None))
        arr = xa_air_list_to_vec(sorted)
        return xa_air_l_case_fx_emit_bst([[int_b, 0, fx_cnt, True]], arr, head(kr), ab_map, def_b, tail(kr))

# Emit one condition check (`h.null?`, `h.eq`, or `h.equal`) for a fallback-chain `case` key item.
def xa_air_l_case_emit_rem_test(it, subj, st):
    kd = nth(0, it)
    k = nth(1, it)
    if al_eq(kd, None):
        return xa_air_l_emit1("c", "b1", "h.null?", [[sym("var"), subj]], st)
    elif al_eq(kd, True):
        r0 = xa_air_l_emit_t(st)
        return xa_air_l_emit1("c", "b1", "h.eq", [[sym("var"), subj], [sym("var"), head(r0)]], tail(r0))
    elif al_eq(kd, sym("sym")):
        r0 = xa_air_l_emit_sym(k, st)
        return xa_air_l_emit1("c", "b1", "h.eq", [[sym("var"), subj], [sym("var"), head(r0)]], tail(r0))
    elif al_eq(kd, sym("fix")):
        r0 = xa_air_l_emit_int(k, st)
        return xa_air_l_emit1("c", "b1", "h.eq", [[sym("var"), subj], [sym("var"), head(r0)]], tail(r0))
    else:
        r0 = xa_air_l_quote_eval(k, st)
        return xa_air_l_emit1("c", "b1", "h.equal", [[sym("var"), subj], [sym("var"), head(r0)]], tail(r0))

# Emit the remaining linear chain over keys not handled by symbol PHF or fixnum dispatch, falling through to `def-b`.
def xa_air_l_case_emit_rem_chain(items, subj, ab_map, def_b, st):
    it = head(items)
    rem = tail(items)
    ab = xa_sb_get_val(nth(2, it), ab_map)
    cr = xa_air_l_case_emit_rem_test(it, subj, st)
    if (rem is None):
        return xa_air_l_close_blk(xa_air_l_br_term(head(cr), ab, def_b, tail(cr)), tail(cr))
    else:
        br = xa_air_l_fresh_blk("csr_", tail(cr))
        nb = head(br)
        __th_1 = br
        __th_2 = tail(__th_1)
        __th_3 = xa_air_l_close_blk(xa_air_l_br_term(head(cr), ab, nb, tail(br)), __th_2)
        __th_4 = xa_air_l_open_blk_mut(nb, None, None, __th_3)
        return xa_air_l_case_emit_rem_chain(rem, subj, ab_map, def_b, __th_4)

# Lower each fast-path `case` arm block sequentially, finishing with the default block once all arms are emitted.
def xa_air_l_step_sw_arm(arm_blks, def_b, def_body, env, in_tail, want_mv, jblk, jcnt, kstk, st):
    if (arm_blks is None):
        st1 = xa_air_l_open_blk_mut(def_b, None, None, st)
        if (def_body is None):
            nr = xa_air_l_emit_nil(st1)
            return xa_air_l_return([sym("ok"), head(nr)], in_tail, want_mv, cons([sym("cond-def-end"), in_tail, want_mv, jblk, jcnt], kstk), tail(nr))
        else:
            return xa_air_l_eval_seq(def_body, env, in_tail, want_mv, cons([sym("cond-def-end"), in_tail, want_mv, jblk, jcnt], kstk), st1)
    else:
        arm = head(arm_blks)
        ab = head(arm)
        body = tail(arm)
        rem = tail(arm_blks)
        st1 = xa_air_l_open_blk_mut(ab, None, None, st)
        if (body is None):
            nr = xa_air_l_emit_nil(st1)
            return xa_air_l_return([sym("ok"), head(nr)], in_tail, want_mv, cons([sym("switch-after-arm"), rem, def_b, def_body, env, in_tail, want_mv, jblk, jcnt], kstk), tail(nr))
        else:
            return xa_air_l_eval_seq(body, env, in_tail, want_mv, cons([sym("switch-after-arm"), rem, def_b, def_body, env, in_tail, want_mv, jblk, jcnt], kstk), st1)

# Lower a planned fast-path `case`: partition by scrutinee tag into symbol PHF, fixnum switch/BST, and remaining chain.
# The symbol branch tests `h.is (kind symbol)`, so a constant scrutinee such as an inlined `nil` folds it away instead
# of leaving the symbol name loads in a dead block that the AIR verifier rejects.
def xa_air_l_emit_case_plan(subj, plan, env, in_tail, want_mv, kstk, st):
    arms = nth(0, plan)
    def_body = nth(1, plan)
    sym_spec = nth(2, plan)
    fx_spec = nth(3, plan)
    rem_items = nth(4, plan)
    has_sym = al_bool((not (sym_spec is None)))
    has_fx = al_bool((not (fx_spec is None)))
    has_rem = al_bool((not (rem_items is None)))
    ar = xa_air_l_case_alloc_arms(arms, {}, None, st)
    ab_map = nth(0, ar)
    arm_blks = nth(1, ar)
    brd = xa_air_l_fresh_blk("csd_", nth(2, ar))
    def_b = head(brd)
    brj = xa_air_l_fresh_blk("csj_", tail(brd))
    jblk = head(brj)
    brn = (xa_air_l_fresh_blk("csn_", tail(brj)) if al_truthy(has_rem) else cons(def_b, tail(brj)))
    next_b = head(brn)
    brs = (xa_air_l_fresh_blk("cssy_", tail(brn)) if al_truthy(has_sym) else cons(None, tail(brn)))
    sym_b = head(brs)
    bri = (xa_air_l_fresh_blk("csi_", tail(brs)) if al_truthy(has_fx) else cons(None, tail(brs)))
    int_b = head(bri)
    st1 = tail(bri)
    st2 = ((
        lambda brc:
            (
                lambda chk_b:
                    (
                        lambda wr:
                            (
                                lambda tgr:
                                    (
                                        lambda iss:
                                            (
                                                lambda sa:
                                                    (
                                                        lambda sb:
                                                            (
                                                                lambda sc:
                                                                    (
                                                                        lambda isf:
                                                                            (
                                                                                lambda sd:
                                                                                    xa_air_l_case_fx_emit(int_b, subj, head(wr), fx_spec, ab_map, def_b, sd)
                                                                            )(xa_air_l_close_blk(xa_air_l_br_term(head(isf), int_b, next_b, tail(isf)), tail(isf)))
                                                                    )(xa_air_l_emit1("csfx", "b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 0]], sc))
                                                            )(xa_air_l_open_blk_mut(chk_b, None, None, sb))
                                                    )(xa_air_l_symcase_emit(sym_b, subj, sym_spec, ab_map, def_b, sa))
                                            )(xa_air_l_close_blk(xa_air_l_br_term(head(iss), sym_b, chk_b, tail(iss)), tail(iss)))
                                    )(xa_air_l_emit1("cssm", "b1", "h.is", [[sym("imm-kind"), "symbol"], [sym("var"), subj]], tail(tgr)))
                            )(xa_air_l_emit1("cstg", "i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr)))
                    )(xa_air_l_emit1("csw", "i64", "l.val.bits", [[sym("var"), subj]], tail(brc)))
            )(head(brc))
    )(xa_air_l_fresh_blk("csci_", st1)) if (al_truthy(has_sym) and al_truthy(has_fx)) else ((
        lambda iss:
            (
                lambda sa:
                    xa_air_l_symcase_emit(sym_b, subj, sym_spec, ab_map, def_b, sa)
            )(xa_air_l_close_blk(xa_air_l_br_term(head(iss), sym_b, next_b, tail(iss)), tail(iss)))
    )(xa_air_l_emit1("cssm", "b1", "h.is", [[sym("imm-kind"), "symbol"], [sym("var"), subj]], st1)) if al_truthy(has_sym) else (
        lambda isf:
            (
                lambda sa:
                    xa_air_l_case_fx_emit(int_b, subj, None, fx_spec, ab_map, def_b, sa)
            )(xa_air_l_close_blk(xa_air_l_br_term(head(isf), int_b, next_b, tail(isf)), tail(isf)))
    )(xa_air_l_emit1("csfx", "b1", "h.is", [[sym("imm-kind"), "fix"], [sym("var"), subj]], st1))))
    st3 = (
        xa_air_l_case_emit_rem_chain(rem_items, subj, ab_map, def_b, xa_air_l_open_blk_mut(next_b, None, None, st2))
        if al_truthy(has_rem)
        else st2
    )
    return xa_air_l_step_sw_arm(arm_blks, def_b, def_body, env, in_tail, want_mv, jblk, 0, kstk, st3)

# Test TC `sandbox` == 2, the Tier-1 mode in which AOT code runs for a host closure handed to `xa-jit-sandbox`;
# no sandbox holds `ffi`, so foreign code must not run there. Returns `(b1-var . st)`.
def xa_air_l_emit_sb2_test(st):
    sr = xa_air_l_emit1(
        "sbm",
        "i64",
        "l.tc.load",
        [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
        st
    )
    return xa_air_l_emit1("sbc", "b1", "l.eq", [[sym("var"), head(sr)], [sym("imm-i"), 2]], tail(sr))

# Emit the Tier-1 gate ahead of an `extern-c` call or an `ffi-callback` address: under a Tier-1 sandbox a cold block
# traps "Capability violation" (trap kind `cap`). The normal path is one TC load, a compare and a not-taken branch;
# returns the state positioned in the passing block.
def xa_air_l_emit_ffi_sb_gate(st):
    cr = xa_air_l_emit_sb2_test(st)
    bt = xa_air_l_fresh_blk("sbt_", tail(cr))
    bo = xa_air_l_fresh_blk("sbo_", tail(bt))
    __th_1 = tail(bo)
    __th_2 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(cr), head(bt), head(bo)), __th_1)
    __th_3 = xa_air_l_open_blk(head(bt), None, ["cold"], __th_2)
    __th_4 = xa_air_l_close_blk(xa_air_mk_term("trap", [[sym("imm-sym"), "cap"]], None, None), __th_3)
    return xa_air_l_open_blk(head(bo), None, None, __th_4)

# Under a Tier-1 sandbox, branch to block `b-tier1` (an inline FFI op's cold `call.rt` path, whose runtime entry gate
# raises "Capability violation"); returns the state positioned in a fresh fall-through block.
def xa_air_l_emit_sb2_br(b_tier1, st):
    cr = xa_air_l_emit_sb2_test(st)
    bo = xa_air_l_fresh_blk("sbo_", tail(cr))
    __th_1 = tail(bo)
    __th_2 = xa_air_l_close_blk(xa_air_l_emit_br_plain(head(cr), b_tier1, head(bo)), __th_1)
    return xa_air_l_open_blk(head(bo), None, None, __th_2)

