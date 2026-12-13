# [Alien pure view (python) | 164 fns, 0 structs | 0 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True when leading byte `c0` can begin a special form dispatched by `xa-air-l-eval-call`.
def xa_air_l_special_c0_p(c0):
    return (
        al_bool(al_num_eq(c0, 45)) or
        (
            al_bool((c0 >= 95)) and
            (al_bool((c0 <= 119)) and al_bool(al_num_eq(((26174493 >> (al_wrap((c0 - 95)) & 63)) & 1), 1)))
        )
    )

# Rewrite a closure call with more than 1030 arguments (past the register + 1024-qword call ABI) into
# `(apply f (list a...))`, spelled with the shadow-proof `__xa_b_` builtin aliases.
def xa_air_l_wide_call_form(fexpr, args):
    return [string_to_symbol("__xa_b_apply"), fexpr, cons(string_to_symbol("__xa_b_list"), args)]

# Lower list expressions, sending special forms and ordinary calls through separate dispatchers.
def xa_air_l_eval_call(expr, env, in_tail, want_mv, kstk, st):
    hd = head(expr)
    args = tail(expr)
    argc = xa_air_l_cw_plen(args, 0)
    if (argc < 0):
        return xa_air_l_cont([sym("err"), "air-lower: improper list in call"], kstk, st)
    elif (not symbolp(hd)):
        if (argc > 1030):
            return xa_air_l_eval(xa_air_l_wide_call_form(hd, args), env, in_tail, want_mv, kstk, st)
        else:
            return xa_air_l_eval_args(cons(hd, args), env, sym("call-clo"), [in_tail, want_mv], kstk, st)
    else:
        fn_sigs = xa_air_l_st_fnsigs(st)
        return xa_air_l_eval_call_control(expr, hd, argc, args, env, fn_sigs, in_tail, want_mv, kstk, st)

# Lower literals, lambdas and internal forms before falling through to region/planned calls.
# Preserves the original `expr` cons identity for `__xa_vec_lit` data-label deduplication.
def xa_air_l_eval_call_literal(expr, hd, argc, args, env, fn_sigs, in_tail, want_mv, kstk, st):
    if al_eq(hd, sym("quote")):
        if (not al_num_eq(argc, 1)):
            return xa_air_l_cont([sym("err"), "air-lower: quote expects 1 arg"], kstk, st)
        else:
            qr = xa_air_l_quote_eval(head(args), st)
            return xa_air_l_return([sym("ok"), head(qr)], in_tail, want_mv, kstk, tail(qr))
    elif (al_eq(hd, sym("__xa_vec_lit")) and
        al_truthy((lambda hn: al_equal(hn, "__xa_vec_lit"))("__xa_vec_lit"))):
        r = xa_air_l_emit_vec_data_src(expr, xa_air_list_to_vec(args), st)
        return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    elif al_eq(hd, sym("__xa_ffi_cb")):
        return xa_air_l_lower_ffi_cb(expr, in_tail, want_mv, kstk, st)
    elif al_eq(hd, sym("__xa_uniq")):
        if (argc < 2):
            return xa_air_l_cont([sym("err"), "air-lower: malformed __xa_uniq"], kstk, st)
        elif (al_truthy(in_tail) or
            (not al_equal(want_mv, 1)) or
            (not stringp(head(args))) or
            al_truthy(xa_cc_borrow_read_p(nth(1, args)))):
            return xa_air_l_eval(nth(1, args), env, in_tail, want_mv, kstk, st)
        else:
            return xa_air_l_eval(nth(1, args), env, None, 1, cons([sym("uniq-mark"), head(args)], kstk), st)
    elif al_eq(hd, sym("lambda")):
        if (argc < 2):
            return xa_air_l_cont([sym("err"), "air-lower: lambda requires params and body"], kstk, st)
        else:
            lr = xa_air_l_lower_lambda(head(args), tail(args), env, st)
            if al_truthy(xa_air_err_p(head(lr))):
                return xa_air_l_cont([sym("err"), tail(head(lr))], kstk, tail(lr))
            else:
                return xa_air_l_return([sym("ok"), tail(head(lr))], in_tail, want_mv, kstk, tail(lr))
    elif al_eq(hd, sym("__xa_while")):
        if (argc < 1):
            return xa_air_l_cont([sym("err"), "air-lower: __xa_while requires condition"], kstk, st)
        else:
            brh = xa_air_l_fresh_blk("wh_", st)
            hdr_b = head(brh)
            brb = xa_air_l_fresh_blk("wb_", tail(brh))
            body_b = head(brb)
            brx = xa_air_l_fresh_blk("wx_", tail(brb))
            exit_b = head(brx)
            st1 = tail(brx)
            __th_1 = st1
            __th_2 = xa_air_l_close_blk(xa_air_l_jump_term(hdr_b, None, st1), __th_1)
            __th_3 = xa_air_l_open_blk_mut(hdr_b, None, ["loop-header"], __th_2)
            return xa_air_l_eval_cond(
                head(args),
                env,
                body_b,
                exit_b,
                True,
                True,
                cons([sym("while-after-cond"), body_b, exit_b, tail(args), env, in_tail, want_mv, hdr_b], kstk),
                __th_3
            )
    elif al_eq(hd, sym("__xa_setq")):
        if (not (al_num_eq(argc, 2) and symbolp(head(args)))):
            return xa_air_l_cont([sym("err"), "air-lower: __xa_setq requires var and expr"], kstk, st)
        else:
            nm = symbol_to_string(head(args))
            vh = xa_sb_get_val(nm, env)
            if (not (pairp(vh) and al_eq(head(vh), sym("mut")))):
                return xa_air_l_cont([sym("err"), ("air-lower: __xa_setq on non-mutable or unbound var " + nm)], kstk, st)
            else:
                return xa_air_l_eval(nth(1, args), env, None, 1, cons([sym("setq-val"), nth(1, vh), in_tail, want_mv], kstk), st)
    elif al_eq(hd, sym("__xa_raw_f64_struct")):
        if (argc < 1):
            return xa_air_l_cont([sym("err"), "air-lower: __xa_raw_f64_struct expects tag"], kstk, st)
        else:
            return xa_air_l_eval_args(tail(args), env, sym("raw-f64-struct"), [head(args), in_tail, want_mv], kstk, st)
    elif al_eq(hd, sym("__xa_raw_i64_struct")):
        if (argc < 1):
            return xa_air_l_cont([sym("err"), "air-lower: __xa_raw_i64_struct expects tag"], kstk, st)
        else:
            return xa_air_l_eval_args(tail(args), env, sym("raw-i64-struct"), [head(args), in_tail, want_mv], kstk, st)
    elif al_eq(hd, sym("__xa_raw_f64_ref")):
        if (not al_num_eq(argc, 2)):
            return xa_air_l_cont([sym("err"), "air-lower: __xa_raw_f64_ref expects 2 args"], kstk, st)
        else:
            idx_e = nth(1, args)
            ci = (idx_e if (numberp(idx_e) and (idx_e >= 1) and (idx_e <= 6)) else None)
            knf = (None if (ci is None) else xa_air_l_known_raw_struct_nf(120, head(args), env, st))
            eval_list = (args if (ci is None) else [head(args)])
            return xa_air_l_eval_args(
                eval_list,
                env,
                sym("raw-f64-ref"),
                [ci, in_tail, want_mv, (numberp(knf) and al_bool((ci <= knf)))],
                kstk,
                st
            )
    elif al_eq(hd, sym("__xa_raw_i64_ref")):
        if (not al_num_eq(argc, 2)):
            return xa_air_l_cont([sym("err"), "air-lower: __xa_raw_i64_ref expects 2 args"], kstk, st)
        else:
            idx_e = nth(1, args)
            ci = (idx_e if (numberp(idx_e) and (idx_e >= 1) and (idx_e <= 6)) else None)
            knf = (None if (ci is None) else xa_air_l_known_raw_struct_nf(152, head(args), env, st))
            eval_list = (args if (ci is None) else [head(args)])
            return xa_air_l_eval_args(
                eval_list,
                env,
                sym("raw-i64-ref"),
                [ci, in_tail, want_mv, (numberp(knf) and al_bool((ci <= knf)))],
                kstk,
                st
            )
    elif (al_eq(hd, sym("__xa_self_hdr")) and al_num_eq(argc, 1)):
        return xa_air_l_s1_open(head(args), env, in_tail, want_mv, kstk, st)
    elif al_eq(hd, sym("__xa_lam_ret")):
        nr = xa_air_l_emit_nil(st)
        return xa_air_l_return([sym("ok"), head(nr)], in_tail, want_mv, kstk, tail(nr))
    elif al_eq(hd, sym("__xa_plain_vec_p")):
        if (not al_num_eq(argc, 1)):
            return xa_air_l_cont([sym("err"), "air-lower: __xa_plain_vec_p expects 1 arg"], kstk, st)
        else:
            return xa_air_l_eval(nth(0, args), env, None, 1, cons([sym("plain-vec-p"), in_tail, want_mv], kstk), st)
    elif (al_eq(hd, sym("__xa_raw_f64_struct_p")) or al_eq(hd, sym("__xa_raw_i64_struct_p"))):
        sub = (120 if al_eq(hd, sym("__xa_raw_f64_struct_p")) else 152)
        hn = symbol_to_string(hd)
        if (not al_num_eq(argc, 3)):
            return xa_air_l_cont([sym("err"), ("air-lower: " + (hn + " expects 3 args"))], kstk, st)
        else:
            nf = nth(1, args)
            tag_sym = xa_air_l_unwrap_tag_sym(nth(2, args))
            if ((not numberp(nf)) or f64p(nf) or (nf < 0) or (not al_truthy(xa_air_l_fixnum_fits((nf + 1))))):
                return xa_air_l_cont([sym("err"), ("air-lower: " + (hn + " expects valid field count"))], kstk, st)
            elif (not symbolp(tag_sym)):
                return xa_air_l_cont([sym("err"), ("air-lower: " + (hn + " expects quoted symbol tag"))], kstk, st)
            else:
                return xa_air_l_eval(nth(0, args), env, None, 1, cons([sym("raw-struct-p"), sub, nf, tag_sym, in_tail, want_mv], kstk), st)
    else:
        return xa_air_l_eval_call_region(hd, argc, args, env, fn_sigs, in_tail, want_mv, kstk, st)

# Lower lexical bindings, branches, sequencing and multiple-value forms via pointer-`eq` symbol dispatch.
def xa_air_l_eval_call_control(expr, hd, argc, args, env, fn_sigs, in_tail, want_mv, kstk, st):
    if al_eq(hd, sym("if")):
        if ((argc < 2) or (argc > 3)):
            return xa_air_l_cont([sym("err"), "air-lower: if expects 2 or 3 arguments"], kstk, st)
        else:
            tst = nth(0, args)
            thn = nth(1, args)
            els = (nth(2, args) if al_num_eq(argc, 3) else None)
            brt = xa_air_l_fresh_blk("thn_", st)
            thn_b = head(brt)
            bre = xa_air_l_fresh_blk("els_", tail(brt))
            els_b = head(bre)
            st1 = xa_air_opt_kb_sp_guard(tst, env, thn_b, tail(bre))
            vg = xa_vlin_sv_if_guard(tst, env, fn_sigs, st1)
            return xa_air_l_eval_cond(
                tst,
                env,
                thn_b,
                els_b,
                True,
                True,
                cons([sym("if-after-test"), thn_b, els_b, thn, els, env, in_tail, want_mv, vg], kstk),
                st1
            )
    elif al_eq(hd, sym("let")):
        if (argc < 1):
            return xa_air_l_cont([sym("err"), "air-lower: let requires bindings"], kstk, st)
        elif (not al_truthy(xa_air_proper_list_p(head(args)))):
            return xa_air_l_cont([sym("err"), "air-lower: let bindings must be proper list"], kstk, st)
        else:
            cr = xa_air_l_check_let_binds(head(args), {})
            if al_truthy(xa_air_err_p(cr)):
                return xa_air_l_cont([sym("err"), tail(cr)], kstk, st)
            elif (head(args) is None):
                return xa_air_l_eval_seq(tail(args), env, in_tail, want_mv, kstk, st)
            else:
                b0 = xa_air_l_let_bind_name(head(head(args)))
                return xa_air_l_eval(nth(1, b0), env, None, 1, cons([sym("let-rhs"), head(b0), tail(head(args)), None, tail(args), env, in_tail, want_mv], kstk), st)
    elif al_eq(hd, sym("let*")):
        if (argc < 1):
            return xa_air_l_cont([sym("err"), "air-lower: let* requires bindings"], kstk, st)
        elif (not al_truthy(xa_air_proper_list_p(head(args)))):
            return xa_air_l_cont([sym("err"), "air-lower: let* bindings must be proper list"], kstk, st)
        elif (head(args) is None):
            return xa_air_l_eval_seq(tail(args), env, in_tail, want_mv, kstk, st)
        else:
            b0 = xa_air_l_let_bind_name(head(head(args)))
            if (b0 is None):
                return xa_air_l_cont([sym("err"), "air-lower: malformed let* binding"], kstk, st)
            else:
                k1 = (
                    kstk
                    if (xa_air_l_st_setqnames(st) is None)
                    else cons([sym("restore-mkeys"), xa_air_l_st_mutkeys(st)], kstk)
                )
                return xa_air_l_eval(nth(1, b0), env, None, 1, cons([sym("letstar-rhs"), head(b0), tail(head(args)), tail(args), env, in_tail, want_mv], k1), st)
    elif al_eq(hd, sym("cond")):
        if (args is None):
            nr = xa_air_l_emit_nil(st)
            return xa_air_l_return([sym("ok"), head(nr)], in_tail, want_mv, kstk, tail(nr))
        else:
            brj = xa_air_l_fresh_blk("cdj_", st)
            jblk = head(brj)
            st1 = tail(brj)
            return xa_air_l_step_cond_clause(args, env, in_tail, want_mv, jblk, 0, kstk, st1)
    elif al_eq(hd, sym("and")):
        if (args is None):
            tr = xa_air_l_emit_t(st)
            return xa_air_l_return([sym("ok"), head(tr)], in_tail, want_mv, kstk, tail(tr))
        elif (tail(args) is None):
            return xa_air_l_eval(head(args), env, in_tail, want_mv, kstk, st)
        else:
            brj = xa_air_l_fresh_blk("anj_", st)
            jblk = head(brj)
            st1 = tail(brj)
            return xa_air_l_eval(head(args), env, None, 1, cons([sym("and-next"), tail(args), env, in_tail, want_mv, jblk, 0], kstk), st1)
    elif al_eq(hd, sym("or")):
        if (args is None):
            nr = xa_air_l_emit_nil(st)
            return xa_air_l_return([sym("ok"), head(nr)], in_tail, want_mv, kstk, tail(nr))
        elif (tail(args) is None):
            return xa_air_l_eval(head(args), env, in_tail, want_mv, kstk, st)
        else:
            brj = xa_air_l_fresh_blk("orj_", st)
            jblk = head(brj)
            st1 = tail(brj)
            return xa_air_l_eval(head(args), env, None, 1, cons([sym("or-next"), tail(args), env, in_tail, want_mv, jblk, 0], kstk), st1)
    elif al_eq(hd, sym("progn")):
        return xa_air_l_eval_seq(args, env, in_tail, want_mv, kstk, st)
    elif al_eq(hd, sym("case")):
        if (argc < 1):
            return xa_air_l_cont([sym("err"), "air-lower: case expects subject"], kstk, st)
        else:
            return xa_air_l_eval(head(args), env, None, 1, cons([sym("case-subj"), tail(args), env, in_tail, want_mv], kstk), st)
    elif al_eq(hd, sym("->>")):
        if (argc < 1):
            return xa_air_l_cont([sym("err"), "air-lower: ->> requires at least 1 argument"], kstk, st)
        else:
            vr = xa_air_l_validate_thread_steps(tail(args))
            if al_truthy(xa_air_err_p(vr)):
                return xa_air_l_cont([sym("err"), tail(vr)], kstk, st)
            elif (tail(args) is None):
                return xa_air_l_eval(head(args), env, in_tail, want_mv, kstk, st)
            else:
                return xa_air_l_eval(head(args), env, None, 1, cons([sym("thread-step"), tail(args), env, in_tail, want_mv], kstk), st)
    elif al_eq(hd, sym("values")):
        if (argc > 8):
            return xa_air_l_cont([sym("err"), "values: more than 8 return values not supported"], kstk, st)
        else:
            return xa_air_l_eval_args(args, env, sym("values"), [in_tail, want_mv], kstk, st)
    elif (al_eq(hd, sym("mv-let")) or al_eq(hd, sym("bind"))):
        if ((argc < 2) or (not al_truthy(xa_air_proper_list_p(head(args))))):
            return xa_air_l_cont([sym("err"), "air-lower: mv-let requires var list and producer"], kstk, st)
        else:
            vars = head(args)
            vr = xa_air_l_check_mv_vars(vars, {})
            if al_truthy(xa_air_err_p(vr)):
                return xa_air_l_cont([sym("err"), tail(vr)], kstk, st)
            else:
                nv = xa_list_len(vars)
                prod = nth(1, args)
                body = tail(tail(args))
                return xa_air_l_eval(prod, env, None, (8 if (nv > 8) else (nv if (nv > 0) else 1)), cons([sym("mvlet-prod"), vars, nv, body, env, in_tail, want_mv], kstk), st)
    else:
        return xa_air_l_eval_call_literal(expr, hd, argc, args, env, fn_sigs, in_tail, want_mv, kstk, st)

# Lower regions and nonlocal returns, preserving ordinary call precedence when no special form matches.
def xa_air_l_eval_call_region(hd, argc, args, env, fn_sigs, in_tail, want_mv, kstk, st):
    if al_eq(hd, sym("with-arena")):
        if (args is None):
            nr = xa_air_l_emit_nil(st)
            return xa_air_l_return([sym("ok"), head(nr)], in_tail, want_mv, kstk, tail(nr))
        else:
            old_ad = xa_air_l_st_adepth(st)
            st1 = xa_air_l_emit_0("h.arena.enter", None, st)
            st2 = xa_air_l_st_set_adepth(st1, al_wrap((old_ad + 1)))
            bmv = (xa_air_l_retcnt_capacity(xa_air_l_st_retcnt(st2)) if al_truthy(in_tail) else want_mv)
            return xa_air_l_eval_seq(
                args,
                env,
                None,
                bmv,
                cons([sym("arena-end"), old_ad, in_tail, want_mv], kstk),
                st2
            )
    elif al_eq(hd, sym("catch-return")):
        if (args is None):
            nr = xa_air_l_emit_nil(st)
            return xa_air_l_return([sym("ok"), head(nr)], in_tail, want_mv, kstk, tail(nr))
        else:
            bmv = (xa_air_l_retcnt_capacity(xa_air_l_st_retcnt(st)) if al_truthy(in_tail) else want_mv)
            if (bmv > 8):
                return xa_air_l_cont([sym("err"), "air-lower: catch-return exceeds max 8 values"], kstk, st)
            else:
                brh = xa_air_l_fresh_blk("ch_", st)
                hblk = head(brh)
                brj = xa_air_l_fresh_blk("cj_", tail(brh))
                jblk = head(brj)
                st1 = tail(brj)
                old_cs = xa_air_l_st_cstack(st1)
                cur_ad = xa_air_l_st_adepth(st1)
                catch_mkeys = xa_air_l_st_mutkeys(st1)
                pre_mvals = xa_air_l_st_mutvals(st1)
                st2 = xa_air_l_emit_0("h.catch.enter", [[sym("blk-ref"), hblk, None]], st1)
                handler = (hblk if (bmv > 1) else None)
                st3 = xa_air_l_st_set_cstack(st2, cons([jblk, cur_ad, bmv, catch_mkeys, handler], old_cs))
                return xa_air_l_eval_seq(
                    args,
                    env,
                    None,
                    bmv,
                    cons([sym("catch-end"), hblk, jblk, bmv, old_cs, in_tail, want_mv, catch_mkeys, pre_mvals], kstk),
                    st3
                )
    elif al_eq(hd, sym("return-val")):
        cs = xa_air_l_st_cstack(st)
        if (argc > 1):
            return xa_air_l_cont([sym("err"), "air-lower: return-val expects at most 1 arg"], kstk, st)
        elif (args is None):
            nr = xa_air_l_emit_nil(st)
            return xa_air_l_cont([sym("ok"), head(nr)], cons([sym("ret-val-done")], kstk), tail(nr))
        elif (not (cs is None)):
            cmv = nth(2, head(cs))
            return xa_air_l_eval(head(args), env, None, cmv, cons([sym("ret-val-done")], kstk), st)
        else:
            rmv = xa_air_l_retcnt_capacity(xa_air_l_infer_expr_retcnt(head(args), env, cons(fn_sigs, True)))
            if (rmv > 8):
                return xa_air_l_cont([sym("err"), "air-lower: return-val exceeds max 8 return values"], kstk, st)
            else:
                return xa_air_l_eval(head(args), env, None, rmv, cons([sym("ret-val-done")], kstk), st)
    else:
        return xa_air_l_eval_call_planned(hd, symbol_to_string(hd), argc, args, env, fn_sigs, in_tail, want_mv, kstk, st)

# Plan and lower a non-special-form symbol-headed call (direct function, builtin, FBIP, or closure).
def xa_air_l_eval_call_planned(hd, hn, argc, args, env, fn_sigs, in_tail, want_mv, kstk, st):
    if ((argc > 1030) and (not al_truthy(xa_bi_alias_p(hn))) and al_truthy(xa_sb_has_p(hn, env))):
        return xa_air_l_eval(xa_air_l_wide_call_form(hd, args), env, in_tail, want_mv, kstk, st)
    elif ((argc > 1031) and
        (al_equal(hn, "__xa_b_funcall") or
            (al_equal(hn, "funcall") and
                (xa_sb_has_p(hn, env) is None) and
                (xa_sb_has_p(hn, fn_sigs) is None)))):
        return xa_air_l_eval(xa_air_l_wide_call_form(head(args), tail(args)), env, in_tail, want_mv, kstk, st)
    else:
        pr = xa_air_l_plan_call_opts(hn, argc, args, env, fn_sigs, in_tail, want_mv, xa_air_l_pure_clo_ok_p(st))
        if al_truthy(xa_air_err_p(pr)):
            return xa_air_l_cont([sym("err"), tail(pr)], kstk, st)
        else:
            plan = tail(pr)
            tag = nth(0, plan)
            data = nth(1, plan)
            if al_eq(tag, sym("call-clo-sym")):
                return xa_air_l_eval_args(cons(hd, args), env, sym("call-clo"), data, kstk, st)
            elif (al_eq(tag, sym("prim-call-rt")) and
                al_equal(nth(0, data), "rt_b_funcall") and
                pairp(args) and
                symbolp(head(args)) and
                (not (head(args) is None)) and
                (not al_eq(head(args), True)) and
                al_truthy((
                    lambda fnm:
                        (
                            lambda sig:
                                (al_bool((not (sig is None))) and al_bool(al_num_eq(xa_list_len(tail(args)), nth(0, sig))))
                        )((
                                None
                                if (al_truthy(xa_bi_alias_p(fnm)) or al_truthy(xa_sb_has_p(fnm, env)))
                                else xa_sb_get_val(fnm, fn_sigs)
                            ))
                )(symbol_to_string(head(args))))):
                fnm = symbol_to_string(head(args))
                sig = xa_sb_get_val(fnm, fn_sigs)
                return xa_air_l_eval_args(
                    tail(args),
                    env,
                    sym("call-fn"),
                    [fnm, nth(1, sig), nth(2, sig), in_tail, want_mv, nth(3, sig), nth(4, sig)],
                    kstk,
                    st
                )
            elif (al_eq(tag, sym("prim-call-rt")) and
                al_equal(nth(0, data), "rt_b_apply") and
                al_truthy(in_tail) and
                al_truthy(xa_air_l_apply_spread_p(args, env, fn_sigs))):
                return xa_air_l_eval(cons(string_to_symbol("__xa_b_funcall"), xa_air_l_apply_spread_args(args, None)), env, in_tail, want_mv, kstk, st)
            elif (al_eq(tag, sym("prim-call-rt")) and
                al_equal(nth(0, data), "rt_b_apply") and
                al_num_eq(argc, 2) and
                al_truthy(xa_air_l_apply_vec_p("apply", args, env, st))):
                return xa_air_l_eval_args(
                    tail(args),
                    env,
                    sym("prim-call-rt"),
                    ["rt_b_list_to_vec", None, in_tail, want_mv],
                    kstk,
                    st
                )
            elif (al_eq(tag, sym("prim-call-rt")) and
                al_equal(hn, "apply") and
                al_truthy(in_tail) and
                pairp(args) and
                pairp(tail(args)) and
                al_truthy(xa_air_proper_list_p(args)) and
                (xa_list_len(args) <= 7) and
                al_num_eq(xa_air_l_st_adepth(st), 0) and
                (xa_air_l_st_cstack(st) is None) and
                (al_truthy(xa_air_l_pure_clo_ok_p(st)) or
                    (not (nth(1, data) is None)) or
                    al_truthy(xa_air_l_direct_callee_sym_p(head(args), env, fn_sigs))) and
                al_truthy((lambda tg: (al_bool((tg is None)) or stringp(tg)))(xa_air_l_tail_retguard_kind(st)))):
                return xa_air_l_eval(xa_air_l_apply_dispatch(args, env, fn_sigs), env, in_tail, want_mv, kstk, st)
            elif (al_eq(tag, sym("prim-call-rt")) and
                al_equal(nth(0, data), "rt_b_f64") and
                al_num_eq(argc, 1) and
                al_truthy((
                    lambda a0:
                        (True if f64p(a0) else (xa_air_l_fixnum_fits(a0) if numberp(a0) else None))
                )(head(args)))):
                a0 = head(args)
                r = xa_air_l_emit_f64((a0 if f64p(a0) else f64(a0)), st)
                return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
            elif (al_eq(tag, sym("prim-h")) and
                (al_equal(nth(0, data), "h.fx.shl") or al_equal(nth(0, data), "h.fx.shr")) and
                al_num_eq(argc, 2) and
                numberp(nth(1, args)) and
                (not f64p(nth(1, args))) and
                (not al_equal(nth(1, args), (nth(1, args) % 64)))):
                return xa_air_l_eval_args([head(args), (nth(1, args) % 64)], env, tag, data, kstk, st)
            elif (al_eq(tag, sym("prim-call-rt")) and
                al_equal(nth(0, data), "rt_b_reverse") and
                al_num_eq(argc, 1) and
                al_truthy(xa_air_l_fbip_var_p(0, head(args), env, st))):
                return xa_air_l_eval_args(
                    args,
                    env,
                    sym("prim-call-rt"),
                    ["rt_fbip_reverse", None, in_tail, want_mv],
                    kstk,
                    st
                )
            elif (al_eq(tag, sym("prim-h")) and
                al_equal(nth(0, data), "h.map.put") and
                al_num_eq(argc, 3) and
                al_truthy(xa_air_l_fbip_var_p(1, head(args), env, st))):
                return xa_air_l_eval_args(
                    args,
                    env,
                    sym("prim-call-rt"),
                    ["rt_fbip_map_put", None, in_tail, want_mv],
                    kstk,
                    st
                )
            elif (al_num_eq(argc, 1) and
                ((al_eq(tag, sym("prim-h")) and al_equal(nth(0, data), "h.vec.len")) or
                    (al_eq(tag, sym("prim-call-rt")) and al_equal(nth(0, data), "rt_b_len"))) and
                numberp(xa_air_l_known_raw_struct_nf(104, head(args), env, st))):
                r = xa_air_l_emit_int(xa_air_l_known_raw_struct_nf(104, head(args), env, st), st)
                return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
            elif (al_num_eq(argc, 2) and
                ((al_eq(tag, sym("prim-h")) and al_equal(nth(0, data), "h.vec.ref")) or
                    (al_eq(tag, sym("prim-call-rt")) and al_equal(nth(0, data), "rt_b_at"))) and
                numberp(nth(1, args)) and
                (not f64p(nth(1, args))) and
                al_truthy((
                    lambda kn, idx, is_at:
                        (
                            (
                                True
                                if ((idx >= 0) and (idx < kn))
                                else ((al_bool((idx < 0)) and al_bool(((kn + idx) >= 0))) if al_truthy(is_at) else None)
                            )
                            if numberp(kn)
                            else None
                        )
                )(xa_air_l_known_raw_struct_nf(104, head(args), env, st), nth(1, args), al_eq(tag, sym("prim-call-rt"))))):
                kn = xa_air_l_known_raw_struct_nf(104, head(args), env, st)
                idx = nth(1, args)
                slot = (al_wrap((kn + idx)) if (idx < 0) else idx)
                vn = xa_sb_get_val(symbol_to_string(head(args)), env)
                r = xa_air_l_emit1(
                    "tv",
                    "val",
                    "l.load",
                    [[sym("imm-type"), "val"], [sym("var"), vn], [sym("imm-i"), al_wrap((11 + al_wrap((8 * slot))))]],
                    st
                )
                return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
            elif ((al_eq(tag, sym("prim-h")) or al_eq(tag, sym("prim-call-rt"))) and
                (al_num_eq(argc, 3) or
                    al_truthy(string_eq_at(xa_bi_name(hn), 0, "strbuf-")) or
                    (xa_air_l_ro_upd_idx(xa_bi_name(hn), argc) >= 0) or
                    (al_num_eq(argc, 4) and al_equal(xa_bi_name(hn), "u8-vec-fill")) or
                    (al_num_eq(argc, 5) and al_equal(xa_bi_name(hn), "u8-vec-copy-str-2d"))) and
                (not (xa_air_l_fbip_upd_lbl(hn, args, env, st) is None))):
                return xa_air_l_eval_args(
                    args,
                    env,
                    sym("prim-call-rt"),
                    [
                        xa_air_l_fbip_upd_lbl(hn, args, env, st),
                        (nth(1, data) if al_eq(tag, sym("prim-call-rt")) else None),
                        in_tail,
                        want_mv
                    ],
                    kstk,
                    st
                )
            elif (al_eq(tag, sym("prim-call-rt")) and
                al_equal(nth(0, data), "rt_b_send") and
                al_num_eq(argc, 2) and
                (not (xa_air_l_send_move_kind(nth(1, args), env, st) is None))):
                return xa_air_l_eval_args(
                    args,
                    env,
                    sym("prim-call-rt"),
                    [
                        "rt_b_send",
                        nth(1, data),
                        in_tail,
                        want_mv,
                        [["send-move", xa_air_l_send_move_kind(nth(1, args), env, st)]]
                    ],
                    kstk,
                    st
                )
            else:
                return xa_air_l_eval_args(args, env, tag, data, kstk, st)

# Packed vector kind ("i64-vec" or "f64-vec") of a uniquely owned `send` message, else nil. Only stock-inert
# metadata: the `send-move` attr it yields is read solely by the opt-in ACR pass (`rt_acr_send_move`).
def xa_air_l_send_move_kind(e, env, st):
    ub = xa_air_l_uniq_expr_base(e, env, st)
    if (al_equal(ub, "i64-vec") or al_equal(ub, "f64-vec")):
        return ub
    else:
        return None

# Test whether symbol expression `arg-expr` resolves in `env` to an unshadowed FBIP linear-ownership parameter
# in slot `kind-idx` (0=rlin, 1=mlin) of the current function's FBIP table.
def xa_air_l_fbip_var_p(kind_idx, arg_expr, env, st):
    fb = xa_air_l_st_fbip(st)
    if ((fb is None) or (not symbolp(arg_expr))):
        return None
    else:
        fm = nth(kind_idx, fb)
        if (fm is None):
            return None
        else:
            vh = xa_sb_get_val(symbol_to_string(arg_expr), env)
            return (xa_sb_has_p(vh, fm) if stringp(vh) else None)

# Element `i` of a list, or nil past its end.
def xa_air_l_nth_or_nil(xs, i):
    if (not pairp(xs)):
        return None
    elif (i <= 0):
        return head(xs)
    else:
        return xa_air_l_nth_or_nil(tail(xs), al_wrap((i - 1)))

# The function's FBIP slot `(rlin-map mlin-map known-struct-map uniq-map uniq-pending uret-tbl)` with element `i`
# replaced.
def xa_air_l_st_set_fbip_at(st, i, v):
    fb = xa_air_l_st_fbip(st)
    return xa_air_l_st_set_fbip(
        st,
        [
            (v if al_num_eq(i, 0) else xa_air_l_nth_or_nil(fb, 0)),
            (v if al_num_eq(i, 1) else xa_air_l_nth_or_nil(fb, 1)),
            (v if al_num_eq(i, 2) else xa_air_l_nth_or_nil(fb, 2)),
            (v if al_num_eq(i, 3) else xa_air_l_nth_or_nil(fb, 3)),
            (v if al_num_eq(i, 4) else xa_air_l_nth_or_nil(fb, 4)),
            (v if al_num_eq(i, 5) else xa_air_l_nth_or_nil(fb, 5))
        ]
    )

# Key of a uniquely owned binding: the variable name and the SSA value it is bound to (so an alias under another
# name, or a rebinding, never inherits the ownership).
def xa_air_l_uniq_key(nm, v):
    return (nm + (" " + v))

# Record that the `__xa_uniq` (`!T` let initializer) result `v` owns a container of `base` at the current arena
# depth; the binding that receives it (`xa-air-l-uniq-bind`) claims the ownership.
def xa_air_l_uniq_pend(st, v, base):
    pm = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 4)
    return xa_air_l_st_set_fbip_at(st, 4, xa_sb_put(v, cons(base, xa_air_l_st_adepth(st)), ({} if (pm is None) else pm)))

# Track unique ownership through a lexical binding of `nm` to `v`, mirroring the `__u:` entries: binding a
# pending `__xa_uniq` result makes `nm` its owner; any other binding of `nm` to `v` drops a stale ownership.
def xa_air_l_uniq_bind(st, nm, v):
    fb = xa_air_l_st_fbip(st)
    um = xa_air_l_nth_or_nil(fb, 3)
    pm = xa_air_l_nth_or_nil(fb, 4)
    if (not stringp(v)):
        return st
    elif ((not (pm is None)) and al_truthy(xa_sb_has_p(v, pm))):
        return xa_air_l_st_set_fbip_at(xa_air_l_st_set_fbip_at(st, 4, map_del(pm, v)), 3, xa_sb_put(xa_air_l_uniq_key(nm, v), xa_sb_get_val(v, pm), ({} if (um is None) else um)))
    elif ((not (um is None)) and al_truthy(xa_sb_has_p(xa_air_l_uniq_key(nm, v), um))):
        return xa_air_l_st_set_fbip_at(st, 3, map_del(um, xa_air_l_uniq_key(nm, v)))
    else:
        return st

# Carry the ownership facts of SSA value `v` bound to `sym` onto its flow refinement `nv` (the same object, which the
# branch now binds to `sym` instead): `-O2` linear-ownership membership (slots 0 and 1) and a `!T` owner entry (slot 3),
# so a guarded record parameter refined to kind `map` still updates in place.
def xa_air_l_refine_own_copy(sym_2, v, nv, st):
    fb = xa_air_l_st_fbip(st)
    rm = xa_air_l_nth_or_nil(fb, 0)
    mm = xa_air_l_nth_or_nil(fb, 1)
    um = xa_air_l_nth_or_nil(fb, 3)
    uk = xa_air_l_uniq_key(sym_2, v)
    st1 = (
        xa_air_l_st_set_fbip_at(st, 0, xa_sb_put(nv, True, rm))
        if ((not (rm is None)) and al_truthy(xa_sb_has_p(v, rm)))
        else st
    )
    st2 = (
        xa_air_l_st_set_fbip_at(st1, 1, xa_sb_put(nv, True, mm))
        if ((not (mm is None)) and al_truthy(xa_sb_has_p(v, mm)))
        else st1
    )
    if ((not (um is None)) and al_truthy(xa_sb_has_p(uk, um))):
        return xa_air_l_st_set_fbip_at(st2, 3, xa_sb_put(xa_air_l_uniq_key(sym_2, nv), xa_sb_get_val(uk, um), um))
    else:
        return st2

# Container kind owned by the immutable variable `e` names in `env`, when it was created at the current arena depth.
def xa_air_l_uniq_sym_base(e, env, st):
    um = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 3)
    if ((um is None) or (not symbolp(e)) or (e is None) or al_eq(e, True)):
        return None
    else:
        nm = symbol_to_string(e)
        vh = xa_sb_get_val(nm, env)
        ent = (xa_sb_get_val(xa_air_l_uniq_key(nm, vh), um) if stringp(vh) else None)
        if (pairp(ent) and al_equal(tail(ent), xa_air_l_st_adepth(st))):
            return head(ent)
        else:
            return None

# Builtins always allocating a fresh container (any even-arity `map` literal, as xa-uq-fresh-prod-type), mapped to its
# kind, else nil.
def xa_air_l_uniq_fresh_base(bn, argc):
    if (al_num_eq(argc, 1) and al_equal(bn, "strbuf-new")):
        return "strbuf"
    elif (al_equal(bn, "vec") or (al_num_eq(argc, 2) and al_equal(bn, "vec-make"))):
        return "vec"
    elif ((al_equal(bn, "make-map") and al_num_eq(argc, 0)) or
        (al_equal(bn, "map") and al_num_eq((argc % 2), 0))):
        return "map"
    elif ((al_num_eq(argc, 2) and (al_equal(bn, "i64-vec-make") or al_equal(bn, "ffi-read-i64-vec"))) or
        (al_num_eq(argc, 1) and al_equal(bn, "i64-vec-from-list"))):
        return "i64-vec"
    elif ((al_num_eq(argc, 1) and al_equal(bn, "f64-vec-from-list")) or
        (al_num_eq(argc, 2) and
            (al_equal(bn, "f64-vec-make") or
                al_equal(bn, "f64-vec-add") or
                al_equal(bn, "f64-vec-mul") or
                al_equal(bn, "f64-vec-scale") or
                al_equal(bn, "ffi-read-f64-vec")))):
        return "f64-vec"
    elif ((al_num_eq(argc, 1) and al_equal(bn, "f32-vec-from-list")) or
        (al_num_eq(argc, 2) and
            (al_equal(bn, "f32-vec-make") or al_equal(bn, "f32-vec-add") or al_equal(bn, "f32-vec-scale")))):
        return "f32-vec"
    elif ((al_num_eq(argc, 1) and al_equal(bn, "i32-vec-from-list")) or
        (al_num_eq(argc, 2) and (al_equal(bn, "i32-vec-make") or al_equal(bn, "i32-vec-add")))):
        return "i32-vec"
    elif ((al_num_eq(argc, 1) and al_equal(bn, "u8-vec-from-list")) or
        (al_num_eq(argc, 2) and
            (al_equal(bn, "u8-vec-make") or
                al_equal(bn, "ffi-read-bytes") or
                al_equal(bn, "sys-fd-read-bytes")))):
        return "u8-vec"
    else:
        return None

# Index of the packed vector an in-place SIMD builtin updates and returns (the trailing out f64-vec of the f32
# gather-dot builtins, the leading f64-vec of the f64 beam builtins and beam step, the leading i32-vec of the
# diversity selection, the destination u8-vec of `u8-vec-blit-2d`), else -1.
def xa_air_l_ro_upd_idx(bn, argc):
    if (al_num_eq(argc, 8) and al_equal(bn, "f32-vec-dot-batch")):
        return 7
    elif (al_num_eq(argc, 9) and al_equal(bn, "ext-bytes-f32-dot-batch")):
        return 8
    elif (al_num_eq(argc, 4) and al_equal(bn, "ext-bytes-f32-beam-search")):
        return 3
    elif (al_num_eq(argc, 9) and al_equal(bn, "u8-vec-png-unfilter-row")):
        return 2
    elif ((al_num_eq(argc, 8) and al_equal(bn, "u8-vec-byte-op")) or
        (al_num_eq(argc, 6) and (al_equal(bn, "i32-vec-vp8l-xform") or al_equal(bn, "u8-vec-vp8-lpf")))):
        return 1
    elif ((al_num_eq(argc, 8) and
            (al_equal(bn, "u8-vec-blit-2d") or
                al_equal(bn, "u8-vec-macc-u8") or
                al_equal(bn, "u8-vec-resample-h") or
                al_equal(bn, "u8-vec-resample-v16"))) or
        (al_num_eq(argc, 7) and
            (al_equal(bn, "u8-vec-deinterleave") or
                al_equal(bn, "u8-vec-interleave") or
                al_equal(bn, "secret-slot-aead-seal-into") or
                al_equal(bn, "secret-slot-aead-open-into") or
                al_equal(bn, "i32-vec-argon2-fill-block") or
                al_equal(bn, "i64-vec-jpeg-fdct8x8"))) or
        (al_num_eq(argc, 6) and (al_equal(bn, "u8-vec-lut256") or al_equal(bn, "u8-vec-swizzle4"))) or
        (al_num_eq(argc, 5) and (al_equal(bn, "u8-vec-copy") or al_equal(bn, "i32-vec-jpeg-idct8x8")))):
        return 0
    elif (al_num_eq(argc, 7) and al_equal(bn, "f32-vec-dot-rows")):
        return 6
    elif (al_num_eq(argc, 6) and
        (al_equal(bn, "u8-vec-hamming-rows") or al_equal(bn, "u8-vec-adc-rows"))):
        return 5
    elif ((al_num_eq(argc, 4) and al_equal(bn, "f64-beam-reset")) or
        (al_num_eq(argc, 7) and al_equal(bn, "f64-beam-merge")) or
        (al_num_eq(argc, 2) and al_equal(bn, "f64-beam-pop")) or
        (al_num_eq(argc, 3) and al_equal(bn, "f64-beam-sort")) or
        (al_num_eq(argc, 10) and al_equal(bn, "f32-vec-rng-select")) or
        (al_num_eq(argc, 10) and al_equal(bn, "f32-beam-step")) or
        (al_num_eq(argc, 10) and al_equal(bn, "f32-beam-search")) or
        (al_num_eq(argc, 4) and
            (al_equal(bn, "i64-vec-ntt") or al_equal(bn, "i64-vec-pqmul") or al_equal(bn, "i64-vec-ecc")))):
        return 0
    else:
        return -1

# Packed vector kind an xa-air-l-ro-upd-idx builtin updates: i32-vec for the diversity selection, i64-vec for
# `i64-vec-ntt`, `i64-vec-pqmul` and `i64-vec-ecc`, u8-vec for `u8-vec-blit-2d` and `u8-vec-copy`, else f64-vec.
def xa_air_l_ro_upd_base(bn):
    if (al_equal(bn, "f32-vec-rng-select") or
        al_equal(bn, "u8-vec-resample-h") or
        al_equal(bn, "i32-vec-argon2-fill-block") or
        al_equal(bn, "i32-vec-vp8l-xform") or
        al_equal(bn, "i32-vec-jpeg-idct8x8")):
        return "i32-vec"
    elif (al_equal(bn, "u8-vec-blit-2d") or
        al_equal(bn, "u8-vec-copy") or
        al_equal(bn, "u8-vec-byte-op") or
        al_equal(bn, "u8-vec-lut256") or
        al_equal(bn, "u8-vec-swizzle4") or
        al_equal(bn, "u8-vec-deinterleave") or
        al_equal(bn, "u8-vec-interleave") or
        al_equal(bn, "u8-vec-macc-u8") or
        al_equal(bn, "u8-vec-resample-v16") or
        al_equal(bn, "u8-vec-png-unfilter-row") or
        al_equal(bn, "u8-vec-vp8-lpf") or
        al_equal(bn, "secret-slot-aead-seal-into") or
        al_equal(bn, "secret-slot-aead-open-into")):
        return "u8-vec"
    elif (al_equal(bn, "i64-vec-ntt") or
        al_equal(bn, "i64-vec-pqmul") or
        al_equal(bn, "i64-vec-ecc") or
        al_equal(bn, "i64-vec-jpeg-fdct8x8")):
        return "i64-vec"
    else:
        return "f64-vec"

# Argument index of the container an ownership-preserving update builtin returns, else -1.
def xa_air_l_uniq_upd_idx(bn, argc):
    if (al_truthy(xa_strbuf_update_p(bn, argc)) or
        (al_num_eq(argc, 1) and al_equal(bn, "strbuf-clear!"))):
        return 0
    elif (al_num_eq(argc, 3) and al_equal(bn, "f64-vec-axpy")):
        return 2
    elif (xa_air_l_ro_upd_idx(bn, argc) >= 0):
        return xa_air_l_ro_upd_idx(bn, argc)
    elif (al_num_eq(argc, 3) and
        (al_equal(bn, "put") or
            al_equal(bn, "vec-set") or
            al_equal(bn, "i64-vec-set") or
            al_equal(bn, "f64-vec-set") or
            al_equal(bn, "f32-vec-set") or
            al_equal(bn, "i32-vec-set") or
            al_equal(bn, "u8-vec-set") or
            al_equal(bn, "u8-vec-set-u16") or
            al_equal(bn, "u8-vec-set-u32") or
            al_equal(bn, "u8-vec-set-u56") or
            al_equal(bn, "u8-vec-copy-str") or
            al_equal(bn, "map-put") or
            al_equal(bn, "ffi-read-f64-vec-into!"))):
        return 0
    elif (al_num_eq(argc, 4) and al_equal(bn, "u8-vec-fill")):
        return 0
    elif (al_num_eq(argc, 5) and al_equal(bn, "u8-vec-copy-str-2d")):
        return 0
    else:
        return -1

# Container kind of a uniquely owned value an expression yields: an owning variable, a `__xa_uniq` initializer, a
# fresh-container builtin, a direct call of a `!T`-returning module function, an update chain on one, or an
# `if`/`cond`/`case`/`progn`/`let`/`let*`/`mv-let` join (an ADT `match` expansion included) whose every value arm
# yields that kind (the uniqueness checker's `ufresh` join, where each arm consumes its owner); else nil.
def xa_air_l_uniq_expr_base(e, env, st):
    return xa_air_l_uniq_walk([cons(e, None)], None, env, st)

# `(apply vec ...)` calling the builtin `vec` (its `__xa_b_vec` alias, or a bare `vec` no binding or module function
# shadows): rt_b_apply then always returns a freshly allocated vector, matching xa-uq-apply-vec-p.
def xa_air_l_apply_vec_p(bn, args, env, st):
    return (
        (
            (
                (
                    (
                        (
                            lambda fnm:
                                (
                                    al_equal(fnm, "__xa_b_vec") or
                                    (
                                        al_equal(fnm, "vec") and
                                        (
                                            al_bool((not al_truthy(xa_sb_has_p(fnm, env)))) and
                                            al_bool((not al_truthy(xa_sb_has_p(fnm, xa_air_l_st_fnsigs(st)))))
                                        )
                                    )
                                )
                        )(symbol_to_string(head(args)))
                        if (not (head(args) is None))
                        else None
                    )
                    if symbolp(head(args))
                    else None
                )
                if pairp(tail(args))
                else None
            )
            if pairp(args)
            else None
        )
        if al_equal(bn, "apply")
        else None
    )

# Container kind a direct call of module function `hn` returns uniquely: its declared `!T` return base in the
# uniqueness table (FBIP slot 5), whose checker proved every result of that body an unaliased unique value, else nil.
def xa_air_l_uniq_call_base(hn, st):
    ut = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 5)
    if (ut is None):
        return None
    else:
        uhit = xa_uq_utbl_get(hn, ut)
        ru = (tail(tail(uhit)) if (pairp(uhit) and pairp(tail(uhit))) else None)
        if (stringp(ru) and al_truthy(xa_type_fbip_base_p(ru))):
            return ru
        else:
            return None

# Lambda lowering state `st-lam` given the enclosing function's uniqueness table, so a `!T`-returning call result
# inside the closure body also updates in place (the closure's own ownership maps start empty).
def xa_air_l_st_inherit_uret(st, st_lam):
    ut = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 5)
    km = (xa_sb_put(" ?notc", True, {}) if al_truthy(xa_vlin_sv_notc_p(st)) else None)
    if ((ut is None) and (km is None)):
        return st_lam
    else:
        return xa_air_l_st_set_fbip(st_lam, [None, None, km, None, None, ut])

# In-place `rt_fbip_*` routine for an update on a uniquely owned container, else nil. A uniquely owned builder's
# `strbuf-to-str` gets the consuming `rt_fbip_strbuf_to_str`, which xa-air-sbf-fn keeps only where the builder is
# dead after the call.
def xa_air_l_fbip_upd_lbl(hn, args, env, st):
    bn = xa_bi_name(hn)
    if (al_truthy(string_eq_at(bn, 0, "strbuf-")) and
        (al_truthy(xa_strbuf_update_p(bn, xa_list_len(args))) or
            ((al_equal(bn, "strbuf-clear!") or al_equal(bn, "strbuf-to-str")) and
                al_num_eq(xa_list_len(args), 1)))):
        if al_equal(xa_air_l_uniq_expr_base(head(args), env, st), "strbuf"):
            return ("rt_fbip" + al_sub((nth(1, xa_builtin_info(bn))), 4, al_len(nth(1, xa_builtin_info(bn)))))
        else:
            return None
    elif al_equal(bn, "put"):
        ub = xa_air_l_uniq_expr_base(head(args), env, st)
        if al_equal(ub, "map"):
            return "rt_fbip_map_put"
        elif al_equal(ub, "i64-vec"):
            return "rt_fbip_i64_vec_set"
        elif al_equal(ub, "f64-vec"):
            return "rt_fbip_f64_vec_set"
        elif al_equal(ub, "f32-vec"):
            return "rt_fbip_f32_vec_set"
        elif al_equal(ub, "i32-vec"):
            return "rt_fbip_i32_vec_set"
        elif al_equal(ub, "u8-vec"):
            return "rt_fbip_u8_vec_set"
        elif al_equal(ub, "vec"):
            return "rt_fbip_vec_set"
        else:
            return None
    elif al_equal(bn, "f64-vec-axpy"):
        if (xa_air_l_uniq_expr_base(nth(2, args), env, st) is None):
            return None
        else:
            return "rt_fbip_f64_vec_axpy"
    elif (xa_air_l_ro_upd_idx(bn, xa_list_len(args)) >= 0):
        if al_equal(xa_air_l_uniq_expr_base(nth(xa_air_l_ro_upd_idx(bn, xa_list_len(args)), args), env, st), xa_air_l_ro_upd_base(bn)):
            return ("rt_fbip_" + al_sub((nth(1, xa_builtin_info(bn))), 5, al_len(nth(1, xa_builtin_info(bn)))))
        else:
            return None
    elif al_equal(bn, "u8-vec-copy-str"):
        if al_equal(xa_air_l_uniq_expr_base(head(args), env, st), "u8-vec"):
            return "rt_fbip_u8_vec_copy_str"
        else:
            return None
    elif al_equal(bn, "u8-vec-copy-str-2d"):
        if al_equal(xa_air_l_uniq_expr_base(head(args), env, st), "u8-vec"):
            return "rt_fbip_u8_vec_copy_str_2d"
        else:
            return None
    elif al_equal(bn, "u8-vec-fill"):
        if al_equal(xa_air_l_uniq_expr_base(head(args), env, st), "u8-vec"):
            return "rt_fbip_u8_vec_fill"
        else:
            return None
    elif (al_equal(bn, "u8-vec-set-u16") or
        al_equal(bn, "u8-vec-set-u32") or
        al_equal(bn, "u8-vec-set-u56")):
        if al_equal(xa_air_l_uniq_expr_base(head(args), env, st), "u8-vec"):
            return ("rt_fbip_" + al_sub((nth(1, xa_builtin_info(bn))), 5, al_len(nth(1, xa_builtin_info(bn)))))
        else:
            return None
    elif al_equal(bn, "ffi-read-f64-vec-into!"):
        if al_equal(xa_air_l_uniq_expr_base(head(args), env, st), "f64-vec"):
            return "rt_fbip_ffi_read_f64_vec_into"
        else:
            return None
    elif (not (al_equal(bn, "vec-set") or
        al_equal(bn, "i64-vec-set") or
        al_equal(bn, "f64-vec-set") or
        al_equal(bn, "f32-vec-set") or
        al_equal(bn, "i32-vec-set") or
        al_equal(bn, "u8-vec-set") or
        al_equal(bn, "map-put"))):
        return None
    elif (xa_air_l_uniq_expr_base(head(args), env, st) is None):
        return None
    elif al_equal(bn, "vec-set"):
        return "rt_fbip_vec_set"
    elif al_equal(bn, "map-put"):
        return "rt_fbip_map_put"
    else:
        return ("rt_fbip_" + (al_sub(bn, 0, al_wrap((al_len(bn) - 8))) + "_vec_set"))

# Map a list of certified FBIP parameter names through the function's entry environment into SSA-name lookup maps.
def xa_air_l_fbip_bind_map(pnames, env, acc):
    if (pnames is None):
        return acc
    else:
        vh = xa_sb_get_val(head(pnames), env)
        return xa_air_l_fbip_bind_map(tail(pnames), env, (xa_sb_put(vh, True, acc) if stringp(vh) else acc))

# Collect certified FBIP linear-ownership parameter names `(rlin-names mlin-names)` for `fname` from `-O2` `lintbl`.
def xa_air_l_cmod_fbip_pnames_loop(fname, pnames, cmod, r_acc, m_acc):
    if (pnames is None):
        if ((r_acc is None) and (m_acc is None)):
            return None
        else:
            return [r_acc, m_acc]
    else:
        pn = head(pnames)
        return xa_air_l_cmod_fbip_pnames_loop(fname, tail(pnames), cmod, (cons(pn, r_acc) if al_truthy(xa_o2_param_rlin_p(fname, pn, cmod)) else r_acc), (cons(pn, m_acc) if al_truthy(xa_o2_param_mlin_p(fname, pn, cmod)) else m_acc))

# Desugar of a tail (apply f p1..pk L) with runtime list L. f/p/L are evaluated once, in order.
# Synthesize a numbered temporary symbol (`pfx + i`) used in tail `apply` desugaring.
def xa_air_l_ap_sym(pfx, i):
    return string_to_symbol((pfx + number_to_string(i)))

# Generate a list of `n` numbered temporary parameter symbols for tail `apply` prefix arguments.
def xa_air_l_ap_names(pfx, i, n, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_air_l_ap_names(pfx, al_wrap((i + 1)), n, cons(xa_air_l_ap_sym(pfx, i), acc))

# Pair temporary symbols with prefix argument expressions into `let*` binding forms.
def xa_air_l_ap_binds(names, exprs, acc):
    if (names is None):
        return reverse(acc)
    else:
        return xa_air_l_ap_binds(tail(names), tail(exprs), cons([head(names), head(exprs)], acc))

# (cdr^i lv)
# Build nested `__xa_b_cdr` calls indexing the i-th tail of a runtime `apply` argument list.
def xa_air_l_ap_tail_expr(lv, i):
    if al_num_eq(i, 0):
        return lv
    else:
        return xa_air_l_ap_tail_expr([string_to_symbol("__xa_b_cdr"), lv], al_wrap((i - 1)))

# Build `(__xa_b_car (cdr^i lv))` extraction forms for elements `0..n-1` of a runtime `apply` list.
def xa_air_l_ap_elems(lv, i, n, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_air_l_ap_elems(lv, al_wrap((i + 1)), n, cons([string_to_symbol("__xa_b_car"), xa_air_l_ap_tail_expr(lv, i)], acc))

# Build `(__xa_b_pairp (cdr^i lv))` guards verifying a runtime `apply` list has at least `n` cons cells.
def xa_air_l_ap_pairs(lv, i, n, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_air_l_ap_pairs(lv, al_wrap((i + 1)), n, cons([string_to_symbol("__xa_b_pairp"), xa_air_l_ap_tail_expr(lv, i)], acc))

# Construct one `cond` branch matching an exact `n`-element runtime list and tail-calling via `__xa_b_funcall`.
def xa_air_l_ap_clause(fv, pnames, lv, n):
    return [
        cons(
            string_to_symbol("and"),
            append(
                xa_air_l_ap_pairs(lv, 0, n, None),
                [[string_to_symbol("__xa_b_null"), xa_air_l_ap_tail_expr(lv, n)]]
            )
        ),
        cons(
            string_to_symbol("__xa_b_funcall"),
            cons(fv, append(pnames, xa_air_l_ap_elems(lv, 0, n, None)))
        )
    ]

# Generate `cond` dispatch clauses for runtime `apply` list lengths from `n` up to `max`.
def xa_air_l_ap_clauses(fv, pnames, lv, n, max_2, acc):
    if (n > max_2):
        return reverse(acc)
    else:
        return xa_air_l_ap_clauses(fv, pnames, lv, al_wrap((n + 1)), max_2, cons(xa_air_l_ap_clause(fv, pnames, lv, n), acc))

# Desugar a tail `(apply f p1..pk L)` into a `let*` + `cond` dispatching list lengths up to 6 total args
# to guaranteed tail `__xa_b_funcall` calls.
def xa_air_l_apply_dispatch(args, env, fn_sigs):
    f = head(args)
    k = al_wrap((xa_list_len(args) - 2))
    ps = tail(reverse(tail(reverse(args))))
    lexpr = head(reverse(args))
    direct = xa_air_l_direct_callee_sym_p(f, env, fn_sigs)
    fsym = string_to_symbol("__xa_ap_f")
    fv = (f if al_truthy(direct) else fsym)
    pnames = xa_air_l_ap_names("__xa_ap_a", 0, k, None)
    lv = string_to_symbol("__xa_ap_l")
    binds = append(
        (None if al_truthy(direct) else [[fsym, f]]),
        append(xa_air_l_ap_binds(pnames, ps, None), [[lv, lexpr]])
    )
    clauses = xa_air_l_ap_clauses(fv, pnames, lv, 0, al_wrap((6 - k)), None)
    fallback = [1, cons(string_to_symbol("__xa_b_apply"), cons(fv, append(pnames, [lv])))]
    return [string_to_symbol("let*"), binds, cons(string_to_symbol("cond"), append(clauses, [fallback]))]

# (apply f p... (list e...)) whose last argument is a literal (list ...) call of the builtin list
def xa_air_l_apply_spread_p(args, env, fn_sigs):
    return (
        (
            (
                (
                    lambda l:
                        (
                            (
                                (
                                    symbolp(head(l)) and
                                    (
                                        al_equal(symbol_to_string(head(l)), "list") and
                                        (
                                            al_bool((xa_sb_has_p("list", env) is None)) and
                                            (
                                                al_bool((xa_sb_has_p("list", fn_sigs) is None)) and
                                                al_bool((al_wrap((xa_list_len(args) + xa_list_len(tail(l)))) <= 1031))
                                            )
                                        )
                                    )
                                )
                                if al_truthy(xa_air_proper_list_p(l))
                                else None
                            )
                            if pairp(l)
                            else None
                        )
                )(head(reverse(args)))
                if al_truthy(xa_air_proper_list_p(args))
                else None
            )
            if pairp(tail(args))
            else None
        )
        if pairp(args)
        else None
    )

# Splice the trailing literal `(list ...)` elements directly into the preceding `apply` argument list.
def xa_air_l_apply_spread_args(args, acc):
    if (tail(args) is None):
        return append(reverse(acc), tail(head(args)))
    else:
        return xa_air_l_apply_spread_args(tail(args), cons(head(args), acc))

# Populate a `name -> retcnt` map by iterating over all keys of the module function signature table.
def xa_air_l_fnsigs_retmap_keys(ks, fn_sigs, m):
    if (ks is None):
        return m
    else:
        k = head(ks)
        sig = xa_sb_get_val(k, fn_sigs)
        return xa_air_l_fnsigs_retmap_keys(tail(ks), fn_sigs, (xa_sb_put(k, nth(1, sig), m) if pairp(sig) else m))

# Project the module `fn-sigs` table down to a `name -> retcnt` map for return-arity inference.
def xa_air_l_fnsigs_to_retmap(fn_sigs):
    return xa_air_l_fnsigs_retmap_keys(map_keys(fn_sigs), fn_sigs, {})

# Check whether a symbol name denotes any recognized builtin or primitive (used for first-class builtin
# closure references and purity checks).
def xa_air_l_builtin_sym_p(hn):
    return (
        al_bool((not (xa_air_l_pred_kind(hn) is None))) or
        (
            al_bool((not (xa_air_l_cmp_op(hn) is None))) or
            (
                al_bool((not (xa_air_l_unary_h_op(hn) is None))) or
                (
                    al_bool((not (xa_air_l_compound_pair_ops(hn) is None))) or
                    (
                        al_bool((not (xa_air_l_binary_h_op(hn) is None))) or
                        (
                            al_bool((not (xa_air_l_ternary_h_op(hn) is None))) or
                            (
                                al_bool((not (xa_air_l_rt_builtin(hn) is None))) or
                                (
                                    al_equal(hn, "+") or
                                    (
                                        al_equal(hn, "-") or
                                        (
                                            al_equal(hn, "*") or
                                            (
                                                al_equal(hn, "/") or
                                                (
                                                    al_equal(hn, "fx-") or
                                                    (
                                                        al_equal(hn, "list") or
                                                        (
                                                            al_equal(hn, "vec") or
                                                            (
                                                                al_equal(hn, "map") or
                                                                (
                                                                    al_equal(hn, "cat") or
                                                                    (
                                                                        al_equal(hn, "string-append") or
                                                                        (
                                                                            al_equal(hn, "not") or
                                                                            (al_equal(hn, "null") or (al_equal(hn, "error") or al_equal(hn, "__xa_contract_fail")))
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

# Main AST expression lowering entry: emit constants, resolve variables/functions/builtins as values, or
# dispatch list forms to `xa-air-l-eval-call`.
def xa_air_l_eval(expr, env, in_tail, want_mv, kstk, st):
    if (expr is None):
        r = xa_air_l_emit_nil(st)
        return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    elif (al_eq(expr, True) and (xa_sb_has_p("t", env) is None)):
        r = xa_air_l_emit_t(st)
        return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    elif numberp(expr):
        r = xa_air_l_emit_int(expr, st)
        return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    elif f64p(expr):
        r = xa_air_l_emit_f64(expr, st)
        return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    elif stringp(expr):
        r = xa_air_l_emit_str_const(expr, st)
        return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    elif vecp(expr):
        r = xa_air_l_emit_vec_data(expr, st)
        return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
    elif symbolp(expr):
        nm = symbol_to_string(expr)
        is_alias = ((xa_bi_alias_p(nm) if al_num_eq(al_at(nm, 0), 95) else None) if (al_len(nm) > 0) else None)
        vh = (None if al_truthy(is_alias) else xa_sb_get_val(nm, env))
        if (not (vh is None)):
            return xa_air_l_return([sym("ok"), xa_air_l_lookup_var(vh, st)], in_tail, want_mv, kstk, st)
        else:
            bnm = (xa_bi_name(nm) if al_truthy(is_alias) else nm)
            fh = (None if al_truthy(is_alias) else xa_sb_get_val(nm, xa_air_l_st_fnsigs(st)))
            if (not (fh is None)):
                fcaps = (0 if al_truthy(xa_air_v_dyn_thunk_p(nm)) else nth(2, fh))
                attrs = xa_air_l_caps_attrs(fcaps)
                st0 = xa_air_l_st_add_cap(st, fcaps)
                r = xa_air_l_emit1_attrs("clo", "val", "h.clo.new", [[sym("imm-sym"), nm]], attrs, st0)
                return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
            elif (al_truthy(xa_air_l_builtin_sym_p(bnm)) and al_truthy(xa_air_l_inline_only_builtin_p(bnm))):
                lr = xa_air_l_lower_lambda(
                    [sym("__xa_fp_x")],
                    [[string_to_symbol(("__xa_b_" + bnm)), sym("__xa_fp_x")]],
                    None,
                    st
                )
                if al_truthy(xa_air_err_p(head(lr))):
                    return xa_air_l_cont([sym("err"), tail(head(lr))], kstk, tail(lr))
                else:
                    return xa_air_l_return([sym("ok"), tail(head(lr))], in_tail, want_mv, kstk, tail(lr))
            elif (al_truthy(xa_air_l_builtin_sym_p(bnm)) and
                al_equal(bnm, "ffi-ext-bytes-wrap") and
                al_truthy(xa_sb_has_p(" ?wasm", xa_air_l_st_fnsigs(st)))):
                return xa_air_l_cont([sym("err"), "ffi-ext-bytes-wrap is not supported on wasm32"], kstk, st)
            elif al_truthy(xa_air_l_builtin_sym_p(bnm)):
                bi = xa_air_l_rt_builtin(bnm)
                cap0 = (xa_op_required_cap(bnm) if (bi is None) else nth(3, bi))
                cap = (None if (al_equal(cap0, "dyn") and al_truthy(xa_air_l_pure_clo_ok_p(st))) else cap0)
                attrs = (None if (cap is None) else [["cap", cap]])
                st0 = (st if (cap is None) else xa_air_l_st_add_cap(st, xa_air_cap_bit(cap)))
                r = xa_air_l_emit1_attrs("clo", "val", "h.clo.new", [[sym("imm-sym"), nm]], attrs, st0)
                return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
            elif al_equal(nm, "t"):
                r = xa_air_l_emit_t(st)
                return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
            elif al_equal(nm, "nil"):
                r = xa_air_l_emit_nil(st)
                return xa_air_l_return([sym("ok"), head(r)], in_tail, want_mv, kstk, tail(r))
            else:
                return xa_air_l_cont([sym("err"), ("Unbound variable: " + nm)], kstk, st)
    elif pairp(expr):
        if (xa_air_l_st_dbg(st) is None):
            return xa_air_l_eval_call(expr, env, in_tail, want_mv, kstk, st)
        else:
            return xa_dws_l_eval_call(expr, env, in_tail, want_mv, kstk, st)
    else:
        return xa_air_l_cont([sym("err"), "air-lower: unsupported expression form"], kstk, st)

# Identify continuation frame tags that simply propagate an already-terminated (`term`) control-flow
# result upward without emitting dead code.
def xa_air_l_cont_term_pass_p(tag):
    return (
        al_eq(tag, sym("seq")) or
        (
            al_eq(tag, sym("args-next")) or
            (
                al_eq(tag, sym("thread-step")) or
                (
                    al_eq(tag, sym("let-rhs")) or
                    (
                        al_eq(tag, sym("letstar-rhs")) or
                        (
                            al_eq(tag, sym("mvlet-prod")) or
                            (
                                al_eq(tag, sym("setq-val")) or
                                (
                                    al_eq(tag, sym("cond-val")) or
                                    (
                                        al_eq(tag, sym("cond-null")) or
                                        (
                                            al_eq(tag, sym("cond-cmp-l")) or
                                            (
                                                al_eq(tag, sym("cond-cmp-r")) or
                                                (
                                                    al_eq(tag, sym("cond-is")) or
                                                    (
                                                        al_eq(tag, sym("cond-plain-vec-p")) or
                                                        (
                                                            al_eq(tag, sym("cond-raw-struct-p")) or
                                                            (
                                                                al_eq(tag, sym("cond-seq")) or
                                                                (
                                                                    al_eq(tag, sym("cond-env-exit")) or
                                                                    (
                                                                        al_eq(tag, sym("cond-let-rhs")) or
                                                                        (
                                                                            al_eq(tag, sym("cond-letstar-rhs")) or
                                                                            (
                                                                                al_eq(tag, sym("case-subj")) or
                                                                                (
                                                                                    al_eq(tag, sym("ret-val-done")) or
                                                                                    (
                                                                                        al_eq(tag, sym("val-null")) or
                                                                                        (
                                                                                            al_eq(tag, sym("val-is")) or
                                                                                            (
                                                                                                al_eq(tag, sym("val-cmp")) or
                                                                                                (
                                                                                                    al_eq(tag, sym("bin-with-val")) or
                                                                                                    (
                                                                                                        al_eq(tag, sym("pair2")) or
                                                                                                        (al_eq(tag, sym("plain-vec-p")) or al_eq(tag, sym("raw-struct-p")))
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
    )

# Lower `__xa_plain_vec_p`: return `t` iff `v` is a tag-5 boxed vector with subtag 104 (excluding raw structs
# 120/152). The vec-family test uses `h.is` and the subtag read goes through an `h.refine (kind vec)` justified
# by it, so the `-5` header offset stays inside a verified AIR-H kind window.
def xa_air_l_emit_plain_vec_p(v, in_tail, want_mv, rem, st):
    kr = xa_air_l_emit1("pvk", "b1", "h.is", [[sym("imm-kind"), "vec"], [sym("var"), v]], st)
    bh = xa_air_l_fresh_blk("pvh_", tail(kr))
    bok = xa_air_l_fresh_blk("pvo_", tail(bh))
    bf = xa_air_l_fresh_blk("pvf_", tail(bok))
    bj = xa_air_l_fresh_blk("pvj_", tail(bf))
    st1 = xa_air_l_close_blk(xa_air_l_br_term(head(kr), head(bh), head(bf), tail(bj)), tail(bj))
    st2 = xa_air_l_open_blk_mut(head(bh), None, None, st1)
    vvr = xa_air_l_emit1("pvv", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), ["kind", "vec"]]], st2)
    hdr = xa_air_l_emit1(
        "pvhd",
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], [sym("var"), head(vvr)], [sym("imm-i"), -5]],
        tail(vvr)
    )
    subr = xa_air_l_emit1("pvsb", "i64", "l.and", [[sym("var"), head(hdr)], [sym("imm-i"), 248]], tail(hdr))
    i104 = xa_air_l_emit1("pv104", "b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 104]], tail(subr))
    st3 = xa_air_l_close_blk(xa_air_l_br_term(head(i104), head(bok), head(bf), tail(i104)), tail(i104))
    st4 = xa_air_l_open_blk_mut(head(bok), None, None, st3)
    tvr = xa_air_l_emit_t(st4)
    st5 = xa_air_l_close_blk(xa_air_l_jump_term(head(bj), [head(tvr)], tail(tvr)), tail(tvr))
    st6 = xa_air_l_open_blk_mut(head(bf), None, None, st5)
    nvr = xa_air_l_emit_nil(st6)
    st7 = xa_air_l_close_blk(xa_air_l_jump_term(head(bj), [head(nvr)], tail(nvr)), tail(nvr))
    vr = xa_air_l_fresh_vals_loop("mr_", 1, st7, None)
    pnames = head(vr)
    jparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(pnames, None), None)
    st8 = xa_air_l_open_blk_mut(head(bj), jparams, None, tail(vr))
    return xa_air_l_return([sym("ok"), head(pnames)], in_tail, want_mv, rem, st8)

# Lower `__xa_raw_{f64,i64}_struct_p`: emit short-circuiting kind (`h.is`, foldable by facts), exact header size
# (`8 * (nf + 2)` bytes, i.e. `nf + 1` slots) and slot-0 tag checks, reading the object directly; returns `t` or `nil`.
# The header and slot reads go through an `h.refine` justified by the kind test just branched on, so their negative
# and positive offsets stay in bounds for `xa-air-verify-mod` even when `v` still carries a disjoint static kind.
def xa_air_l_emit_raw_struct_p(v, sub, nf, tag_sym, in_tail, want_mv, rem, st):
    kind_str = ("raw-f64-struct" if al_num_eq(sub, 120) else "raw-i64-struct")
    kr = xa_air_l_emit1("rk", "b1", "h.is", [[sym("imm-kind"), kind_str], [sym("var"), v]], st)
    bl = xa_air_l_fresh_blk("rsl_", tail(kr))
    bt = xa_air_l_fresh_blk("rst_", tail(bl))
    bok = xa_air_l_fresh_blk("rso_", tail(bt))
    bf = xa_air_l_fresh_blk("rsf_", tail(bok))
    bj = xa_air_l_fresh_blk("rsj_", tail(bf))
    st1 = xa_air_l_close_blk(xa_air_l_br_term(head(kr), head(bl), head(bf), tail(bj)), tail(bj))
    st2 = xa_air_l_open_blk_mut(head(bl), None, None, st1)
    vvr = xa_air_l_emit1(
        "rsv",
        "val",
        "h.refine",
        [[sym("var"), v], [sym("imm-fact"), ["kind", kind_str]]],
        st2
    )
    sv = head(vvr)
    hdr = xa_air_l_emit1(
        "rhd",
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], [sym("var"), sv], [sym("imm-i"), -5]],
        tail(vvr)
    )
    szr = xa_air_l_emit1("rsz", "i64", "l.shr", [[sym("var"), head(hdr)], [sym("imm-i"), 8]], tail(hdr))
    lck = xa_air_l_emit1(
        "rlk",
        "b1",
        "l.eq",
        [[sym("var"), head(szr)], [sym("imm-i"), al_wrap((8 * al_wrap((nf + 2))))]],
        tail(szr)
    )
    st3 = xa_air_l_close_blk(xa_air_l_br_term(head(lck), head(bt), head(bf), tail(lck)), tail(lck))
    st4 = xa_air_l_open_blk_mut(head(bt), None, None, st3)
    t0r = xa_air_l_emit1(
        "rt0_",
        "val",
        "l.load",
        [[sym("imm-type"), "val"], [sym("var"), sv], [sym("imm-i"), 3]],
        st4
    )
    tgr = xa_air_l_quote_eval(tag_sym, tail(t0r))
    tck = xa_air_l_emit1("rtk", "b1", "h.eq", [[sym("var"), head(t0r)], [sym("var"), head(tgr)]], tail(tgr))
    st5 = xa_air_l_close_blk(xa_air_l_br_term(head(tck), head(bok), head(bf), tail(tck)), tail(tck))
    st6 = xa_air_l_open_blk_mut(head(bok), None, None, st5)
    tvr = xa_air_l_emit_t(st6)
    st7 = xa_air_l_close_blk(xa_air_l_jump_term(head(bj), [head(tvr)], tail(tvr)), tail(tvr))
    st8 = xa_air_l_open_blk_mut(head(bf), None, None, st7)
    nvr = xa_air_l_emit_nil(st8)
    st9 = xa_air_l_close_blk(xa_air_l_jump_term(head(bj), [head(nvr)], tail(nvr)), tail(nvr))
    vr = xa_air_l_fresh_vals_loop("mr_", 1, st9, None)
    pnames = head(vr)
    jparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(pnames, None), None)
    st10 = xa_air_l_open_blk_mut(head(bj), jparams, None, tail(vr))
    return xa_air_l_return([sym("ok"), head(pnames)], in_tail, want_mv, rem, st10)

# Resume left-to-right argument evaluation, or emit the planned call once all values are available.
# local
def xa_air_l_cont_args_next(vres, fr, rem, st):
    todo = nth(1, fr)
    env = nth(2, fr)
    done = cons(nth(1, vres), nth(3, fr))
    ctag = nth(4, fr)
    cdata = nth(5, fr)
    last_vs = nth(6, fr)
    if (todo is None):
        return xa_air_opt_kb_sp_call(ctag, cdata, xa_append_fast(reverse(done), last_vs), env, rem, st)
    else:
        return xa_air_l_eval(head(todo), env, None, 1, cons([sym("args-next"), tail(todo), env, done, ctag, cdata, last_vs], rem), st)

# Pass the previous result to the next pipeline step, preserving tail context only for the final step.
# local
def xa_air_l_cont_thread_step(vres, fr, rem, st):
    steps = nth(1, fr)
    env = nth(2, fr)
    in_tail = nth(3, fr)
    want_mv = nth(4, fr)
    step = head(steps)
    rsteps = tail(steps)
    if (rsteps is None):
        return xa_air_l_eval_thread_step(step, nth(1, vres), env, in_tail, want_mv, rem, st)
    else:
        return xa_air_l_eval_thread_step(
            step,
            nth(1, vres),
            env,
            None,
            1,
            cons([sym("thread-step"), rsteps, env, in_tail, want_mv], rem),
            st
        )

# Collect parallel binding values before extending the environment and entering the body.
# local
def xa_air_l_cont_let_rhs(vres, fr, rem, st):
    nm = nth(1, fr)
    todo = nth(2, fr)
    done = cons(cons(nm, nth(1, vres)), nth(3, fr))
    body = nth(4, fr)
    env = nth(5, fr)
    in_tail = nth(6, fr)
    want_mv = nth(7, fr)
    if (todo is None):
        old_mkeys = xa_air_l_st_mutkeys(st)
        br = xa_air_l_bind_parallel_env_st(reverse(done), env, st)
        nenv = head(br)
        st1 = tail(br)
        rem1 = (
            rem
            if al_num_eq(xa_list_len(xa_air_l_st_mutkeys(st1)), xa_list_len(old_mkeys))
            else cons([sym("restore-mkeys"), old_mkeys], rem)
        )
        return xa_air_l_eval_seq(body, nenv, in_tail, want_mv, rem1, st1)
    else:
        bn = xa_air_l_let_bind_name(head(todo))
        return xa_air_l_eval(nth(1, bn), env, None, 1, cons([sym("let-rhs"), head(bn), tail(todo), done, body, env, in_tail, want_mv], rem), st)

# Bind the latest value before evaluating the next sequential initializer or the body.
# local
def xa_air_l_cont_letstar_rhs(vres, fr, rem, st):
    nm = nth(1, fr)
    todo = nth(2, fr)
    body = nth(3, fr)
    br = xa_air_l_bind_lex(nm, nth(1, vres), nth(4, fr), st)
    nenv = head(br)
    st1 = tail(br)
    in_tail = nth(5, fr)
    want_mv = nth(6, fr)
    if (todo is None):
        return xa_air_l_eval_seq(body, nenv, in_tail, want_mv, rem, st1)
    else:
        bn = xa_air_l_let_bind_name(head(todo))
        if (bn is None):
            return xa_air_l_cont([sym("err"), "air-lower: malformed let* binding"], rem, st1)
        else:
            return xa_air_l_eval(nth(1, bn), nenv, None, 1, cons([sym("letstar-rhs"), head(bn), tail(todo), body, nenv, in_tail, want_mv], rem), st1)

# Bind the requested results of a multiple-value producer before lowering the body.
# local
def xa_air_l_cont_mvlet_prod(vres, fr, rem, st):
    vars = nth(1, fr)
    nv = nth(2, fr)
    body = nth(3, fr)
    env = nth(4, fr)
    in_tail = nth(5, fr)
    want_mv = nth(6, fr)
    pr = xa_air_l_res_to_vars(vres, nv, st)
    old_mkeys = xa_air_l_st_mutkeys(tail(pr))
    br = xa_air_l_bind_mv_env_st(vars, head(pr), env, tail(pr))
    nenv = head(br)
    st1 = tail(br)
    rem1 = (
        rem
        if al_num_eq(xa_list_len(xa_air_l_st_mutkeys(st1)), xa_list_len(old_mkeys))
        else cons([sym("restore-mkeys"), old_mkeys], rem)
    )
    return xa_air_l_eval_seq(body, nenv, in_tail, want_mv, rem1, st1)

# Record the assigned SSA value in the mutable environment and return it.
# local
def xa_air_l_cont_setq_val(vres, fr, rem, st):
    mkey = nth(1, fr)
    in_tail = nth(2, fr)
    want_mv = nth(3, fr)
    v = nth(1, vres)
    st1 = xa_air_l_st_set_mut(
        st,
        xa_air_l_st_mutkeys(st),
        xa_sb_put(mkey, v, xa_air_l_st_mutvals(st)),
        xa_air_l_st_mutid(st)
    )
    return xa_air_l_return([sym("ok"), v], in_tail, want_mv, rem, st1)

# Lower the reachable loop body or exit after the condition has emitted its branches.
# local
def xa_air_l_cont_while_after_cond(vres, fr, rem, st):
    if al_eq(head(vres), sym("term")):
        return xa_air_l_cont(vres, rem, st)
    else:
        body_b = nth(1, fr)
        exit_b = nth(2, fr)
        body = nth(3, fr)
        in_tail = nth(5, fr)
        want_mv = nth(6, fr)
        hdr_b = nth(7, fr)
        rinfo = nth(1, vres)
        ht = nth(2, vres)
        hf = nth(3, vres)
        tenv = nth(4, vres)
        fenv = nth(5, vres)
        if al_truthy(ht):
            st1 = xa_air_l_open_blk_mut(body_b, None, None, st)
            ar = xa_air_l_apply_refine(body_b, rinfo, tenv, st1)
            return xa_air_l_eval_seq(
                body,
                head(ar),
                None,
                1,
                cons([sym("while-after-body"), hdr_b, exit_b, hf, in_tail, want_mv, fenv, rinfo], rem),
                tail(ar)
            )
        elif al_truthy(hf):
            st1 = xa_air_l_open_blk_mut(exit_b, None, None, st)
            ar = xa_air_l_apply_refine(exit_b, rinfo, fenv, st1)
            nr = xa_air_l_emit_nil(tail(ar))
            return xa_air_l_return([sym("ok"), head(nr)], in_tail, want_mv, rem, tail(nr))
        else:
            return xa_air_l_cont([sym("term")], rem, st)

# Close the loop back edge unless the body terminated, then open any reachable exit.
# local
def xa_air_l_cont_while_after_body(vres, fr, rem, st):
    hdr_b = nth(1, fr)
    exit_b = nth(2, fr)
    hf = nth(3, fr)
    in_tail = nth(4, fr)
    want_mv = nth(5, fr)
    st1 = (
        st
        if al_eq(head(vres), sym("term"))
        else xa_air_l_close_blk(xa_air_l_jump_term(hdr_b, None, st), st)
    )
    if (hf is None):
        return xa_air_l_cont([sym("term")], rem, st1)
    else:
        st2 = xa_air_l_open_blk_mut(exit_b, None, None, st1)
        nr = xa_air_l_emit_nil(st2)
        return xa_air_l_return([sym("ok"), head(nr)], in_tail, want_mv, rem, tail(nr))

# Test a value for truthiness and refine its kind on the true edge when justified.
# local
def xa_air_l_cont_cond_val(vres, fr, rem, st):
    tv = nth(1, vres)
    tb = nth(1, fr)
    fb = nth(2, fr)
    env = nth(3, fr)
    rsym = (nth(4, fr) if (xa_list_len(fr) > 4) else None)
    okind = (nth(5, fr) if (xa_list_len(fr) > 5) else None)
    rc = xa_air_l_emit1("c", "b1", "h.null?", [[sym("var"), tv]], xa_air_opt_kb_sp_narrow(tv, tb, fb, st))
    st1 = xa_air_l_close_blk(xa_air_l_br_term(head(rc), fb, tb, tail(rc)), tail(rc))
    rinfo = ([tb, rsym, tv, okind] if ((not (rsym is None)) and (not (okind is None))) else None)
    return xa_air_l_cont([sym("cond-done"), rinfo, True, True, env, env], rem, st1)

# Branch on nil and refine the non-nil value on the false edge when justified.
# local
def xa_air_l_cont_cond_null(vres, fr, rem, st):
    tv = nth(1, vres)
    tb = nth(1, fr)
    fb = nth(2, fr)
    env = nth(3, fr)
    rsym = (nth(4, fr) if (xa_list_len(fr) > 4) else None)
    okind = (nth(5, fr) if (xa_list_len(fr) > 5) else None)
    rc = xa_air_l_emit1("c", "b1", "h.null?", [[sym("var"), tv]], xa_air_opt_kb_sp_narrow(tv, fb, tb, st))
    st1 = xa_air_l_close_blk(xa_air_l_br_term(head(rc), tb, fb, tail(rc)), tail(rc))
    rinfo = ([fb, rsym, tv, okind] if ((not (rsym is None)) and (not (okind is None))) else None)
    return xa_air_l_cont([sym("cond-done"), rinfo, True, True, env, env], rem, st1)

# Branch on a verified vector header subtag and propagate the kind on the true edge.
# local
def xa_air_l_cont_cond_plain_vec_p(vres, fr, rem, st):
    ref_sym = nth(1, fr)
    tb = nth(2, fr)
    fb = nth(3, fr)
    env = nth(4, fr)
    va = nth(1, vres)
    kr = xa_air_l_emit1("pvk", "b1", "h.is", [[sym("imm-kind"), "vec"], [sym("var"), va]], st)
    bh = xa_air_l_fresh_blk("pvh_", tail(kr))
    st1 = xa_air_l_close_blk(xa_air_l_br_term(head(kr), head(bh), fb, tail(bh)), tail(bh))
    st2 = xa_air_l_open_blk_mut(head(bh), None, None, st1)
    vvr = xa_air_l_emit1(
        "pvv",
        "val",
        "h.refine",
        [[sym("var"), va], [sym("imm-fact"), ["kind", "vec"]]],
        st2
    )
    hdr = xa_air_l_emit1(
        "pvhd",
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], [sym("var"), head(vvr)], [sym("imm-i"), -5]],
        tail(vvr)
    )
    subr = xa_air_l_emit1("pvsb", "i64", "l.and", [[sym("var"), head(hdr)], [sym("imm-i"), 248]], tail(hdr))
    i104 = xa_air_l_emit1("pv104", "b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 104]], tail(subr))
    st3 = xa_air_l_close_blk(xa_air_l_br_term(head(i104), tb, fb, tail(i104)), tail(i104))
    rinfo = (None if (ref_sym is None) else [tb, ref_sym, va, "vec"])
    return xa_air_l_cont([sym("cond-done"), rinfo, True, True, env, env], rem, st3)

# Branch on the raw struct kind, size, and tag before publishing its true-edge refinement.
# local
def xa_air_l_cont_cond_raw_struct_p(vres, fr, rem, st):
    sub = nth(1, fr)
    nf = nth(2, fr)
    tag_sym = nth(3, fr)
    ref_sym = nth(4, fr)
    tb = nth(5, fr)
    fb = nth(6, fr)
    env = nth(7, fr)
    va = nth(1, vres)
    kind_str = ("raw-f64-struct" if al_num_eq(sub, 120) else "raw-i64-struct")
    kr = xa_air_l_emit1("rk", "b1", "h.is", [[sym("imm-kind"), kind_str], [sym("var"), va]], st)
    bl = xa_air_l_fresh_blk("rsl_", tail(kr))
    bt = xa_air_l_fresh_blk("rst_", tail(bl))
    st1 = xa_air_l_close_blk(xa_air_l_br_term(head(kr), head(bl), fb, tail(bt)), tail(bt))
    st2 = xa_air_l_open_blk_mut(head(bl), None, None, st1)
    vvr = xa_air_l_emit1(
        "rsv",
        "val",
        "h.refine",
        [[sym("var"), va], [sym("imm-fact"), ["kind", kind_str]]],
        st2
    )
    sv = head(vvr)
    hdr = xa_air_l_emit1(
        "rhd",
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], [sym("var"), sv], [sym("imm-i"), -5]],
        tail(vvr)
    )
    szr = xa_air_l_emit1("rsz", "i64", "l.shr", [[sym("var"), head(hdr)], [sym("imm-i"), 8]], tail(hdr))
    lck = xa_air_l_emit1(
        "rlk",
        "b1",
        "l.eq",
        [[sym("var"), head(szr)], [sym("imm-i"), al_wrap((8 * al_wrap((nf + 2))))]],
        tail(szr)
    )
    st3 = xa_air_l_close_blk(xa_air_l_br_term(head(lck), head(bt), fb, tail(lck)), tail(lck))
    st4 = xa_air_l_open_blk_mut(head(bt), None, None, st3)
    t0r = xa_air_l_emit1(
        "rt0_",
        "val",
        "l.load",
        [[sym("imm-type"), "val"], [sym("var"), sv], [sym("imm-i"), 3]],
        st4
    )
    tgr = xa_air_l_quote_eval(tag_sym, tail(t0r))
    tck = xa_air_l_emit1("rtk", "b1", "h.eq", [[sym("var"), head(t0r)], [sym("var"), head(tgr)]], tail(tgr))
    st5 = xa_air_l_close_blk(xa_air_l_br_term(head(tck), tb, fb, tail(tck)), tail(tck))
    rinfo = (None if (ref_sym is None) else [tb, ref_sym, va, kind_str])
    return xa_air_l_cont([sym("cond-done"), rinfo, True, True, env, env], rem, st5)

# Evaluate the right operand of a condition comparison with the left result saved in its frame.
# local
def xa_air_l_cont_cond_cmp_l(vres, fr, rem, st):
    cop = nth(1, fr)
    e2 = nth(2, fr)
    env = nth(3, fr)
    tb = nth(4, fr)
    fb = nth(5, fr)
    return xa_air_l_eval(e2, env, None, 1, cons([sym("cond-cmp-r"), cop, nth(1, vres), tb, fb, env], rem), st)

# Emit the comparison and close its conditional branch once both operands are available.
# local
def xa_air_l_cont_cond_cmp_r(vres, fr, rem, st):
    cop = nth(1, fr)
    v1 = nth(2, fr)
    v2 = nth(1, vres)
    tb = nth(3, fr)
    fb = nth(4, fr)
    env = nth(5, fr)
    rc = xa_air_l_emit1("c", "b1", cop, [[sym("var"), v1], [sym("var"), v2]], st)
    st1 = xa_air_l_close_blk(xa_air_l_br_term(head(rc), tb, fb, tail(rc)), tail(rc))
    return xa_air_l_cont([sym("cond-done"), None, True, True, env, env], rem, st1)

# Emit a kind-test branch and propagate its true-edge refinement.
# local
def xa_air_l_cont_cond_is(vres, fr, rem, st):
    pk = nth(1, fr)
    ref_sym = nth(2, fr)
    tb = nth(3, fr)
    fb = nth(4, fr)
    env = nth(5, fr)
    va = nth(1, vres)
    rc = xa_air_l_emit1("c", "b1", "h.is", [[sym("imm-kind"), pk], [sym("var"), va]], st)
    st1 = xa_air_l_close_blk(xa_air_l_br_term(head(rc), tb, fb, tail(rc)), tail(rc))
    rinfo = (None if (ref_sym is None) else [tb, ref_sym, va, pk])
    return xa_air_l_cont([sym("cond-done"), rinfo, True, True, env, env], rem, st1)

# Lower the next test on the true edge while retaining previously reachable false edges.
# local
def xa_air_l_cont_cond_and_next(vres, fr, rem, st):
    if al_eq(head(vres), sym("term")):
        return xa_air_l_cont(vres, rem, st)
    elif (nth(2, vres) is None):
        return xa_air_l_cont([sym("cond-done"), None, None, nth(3, vres), nth(3, fr), nth(3, fr)], rem, st)
    else:
        nxt = nth(1, fr)
        args = nth(2, fr)
        env = nth(3, fr)
        tb = nth(4, fr)
        fb = nth(5, fr)
        at = nth(6, fr)
        af = nth(7, fr)
        rinfo = nth(1, vres)
        had_f = nth(3, vres)
        st1 = xa_air_l_open_blk_mut(nxt, None, None, st)
        ar = xa_air_l_apply_refine(nxt, rinfo, nth(4, vres), st1)
        env1 = head(ar)
        st2 = tail(ar)
        if (tail(args) is None):
            return xa_air_l_eval_cond(
                head(args),
                env1,
                tb,
                fb,
                at,
                None,
                cons([sym("cond-join-hf"), had_f, env], rem),
                st2
            )
        else:
            br = xa_air_l_fresh_blk("and_", st2)
            nxt2 = head(br)
            return xa_air_l_eval_cond(
                head(args),
                env1,
                nxt2,
                fb,
                True,
                None,
                cons(
                    [sym("cond-and-next"), nxt2, tail(args), env1, tb, fb, at, af],
                    cons([sym("cond-join-hf"), had_f, env], rem)
                ),
                tail(br)
            )

# Lower the next test on the false edge while retaining previously reachable true edges.
# local
def xa_air_l_cont_cond_or_next(vres, fr, rem, st):
    if al_eq(head(vres), sym("term")):
        return xa_air_l_cont(vres, rem, st)
    elif (nth(3, vres) is None):
        return xa_air_l_cont([sym("cond-done"), None, nth(2, vres), None, nth(3, fr), nth(3, fr)], rem, st)
    else:
        nxt = nth(1, fr)
        args = nth(2, fr)
        env = nth(3, fr)
        tb = nth(4, fr)
        fb = nth(5, fr)
        at = nth(6, fr)
        af = nth(7, fr)
        rinfo = nth(1, vres)
        had_t = nth(2, vres)
        st1 = xa_air_l_open_blk_mut(nxt, None, None, st)
        ar = xa_air_l_apply_refine(nxt, rinfo, nth(5, vres), st1)
        env1 = head(ar)
        st2 = tail(ar)
        if (tail(args) is None):
            return xa_air_l_eval_cond(
                head(args),
                env1,
                tb,
                fb,
                None,
                af,
                cons([sym("cond-join-ht"), had_t, env], rem),
                st2
            )
        else:
            br = xa_air_l_fresh_blk("or_", st2)
            nxt2 = head(br)
            return xa_air_l_eval_cond(
                head(args),
                env1,
                tb,
                nxt2,
                None,
                True,
                cons(
                    [sym("cond-or-next"), nxt2, tail(args), env1, tb, fb, at, af],
                    cons([sym("cond-join-ht"), had_t, env], rem)
                ),
                tail(br)
            )

# Merge the false-edge reachability from the preceding test, discarding branch-local bindings.
# local
def xa_air_l_cont_cond_join_hf(vres, fr, rem, st):
    had_f = nth(1, fr)
    orig_env = nth(2, fr)
    if al_eq(head(vres), sym("term")):
        if al_truthy(had_f):
            return xa_air_l_cont([sym("cond-done"), None, None, True, orig_env, orig_env], rem, st)
        else:
            return xa_air_l_cont(vres, rem, st)
    else:
        return xa_air_l_cont([
            sym("cond-done"),
            nth(1, vres),
            nth(2, vres),
            (had_f if al_truthy(had_f) else nth(3, vres)),
            nth(4, vres),
            orig_env
        ], rem, st)

# Merge the true-edge reachability from the preceding test, discarding branch-local bindings.
# local
def xa_air_l_cont_cond_join_ht(vres, fr, rem, st):
    had_t = nth(1, fr)
    orig_env = nth(2, fr)
    if al_eq(head(vres), sym("term")):
        if al_truthy(had_t):
            return xa_air_l_cont([sym("cond-done"), None, True, None, orig_env, orig_env], rem, st)
        else:
            return xa_air_l_cont(vres, rem, st)
    else:
        return xa_air_l_cont([
            sym("cond-done"),
            nth(1, vres),
            (had_t if al_truthy(had_t) else nth(2, vres)),
            nth(3, vres),
            orig_env,
            nth(5, vres)
        ], rem, st)

# Collect parallel initializers before evaluating a binding body in condition position.
# local
def xa_air_l_cont_cond_let_rhs(vres, fr, rem, st):
    todo = nth(2, fr)
    done = cons(cons(nth(1, fr), nth(1, vres)), nth(3, fr))
    env = nth(5, fr)
    if (todo is None):
        br = xa_air_l_bind_parallel_env_st(reverse(done), env, st)
        return xa_air_l_eval_cond_body(
            nth(4, fr),
            head(br),
            nth(6, fr),
            nth(7, fr),
            nth(8, fr),
            nth(9, fr),
            env,
            rem,
            tail(br)
        )
    else:
        bn = xa_air_l_let_bind_name(head(todo))
        return xa_air_l_eval(nth(1, bn), env, None, 1, cons(
            [
                sym("cond-let-rhs"),
                head(bn),
                tail(todo),
                done,
                nth(4, fr),
                env,
                nth(6, fr),
                nth(7, fr),
                nth(8, fr),
                nth(9, fr)
            ],
            rem
        ), st)

# Extend the condition environment before the next sequential initializer or body test.
# local
def xa_air_l_cont_cond_letstar_rhs(vres, fr, rem, st):
    todo = nth(2, fr)
    br = xa_air_l_bind_lex(nth(1, fr), nth(1, vres), nth(4, fr), st)
    nenv = head(br)
    st1 = tail(br)
    if (todo is None):
        return xa_air_l_eval_cond_body(
            nth(3, fr),
            nenv,
            nth(5, fr),
            nth(6, fr),
            nth(7, fr),
            nth(8, fr),
            nth(9, fr),
            rem,
            st1
        )
    else:
        bn = xa_air_l_let_bind_name(head(todo))
        return xa_air_l_eval(nth(1, bn), nenv, None, 1, cons(
            [
                sym("cond-letstar-rhs"),
                head(bn),
                tail(todo),
                nth(3, fr),
                nenv,
                nth(5, fr),
                nth(6, fr),
                nth(7, fr),
                nth(8, fr),
                nth(9, fr)
            ],
            rem
        ), st1)

# Enter the reachable if arms with their condition-edge refinements.
# local
def xa_air_l_cont_if_after_test(vres, fr, rem, st):
    if al_eq(head(vres), sym("term")):
        return xa_air_l_cont(vres, rem, st)
    else:
        thn_b = nth(1, fr)
        els_b = nth(2, fr)
        thn = nth(3, fr)
        els = nth(4, fr)
        in_tail = nth(6, fr)
        want_mv = nth(7, fr)
        rinfo = nth(1, vres)
        ht = nth(2, vres)
        hf = nth(3, vres)
        tenv = nth(4, vres)
        fenv = nth(5, vres)
        if (al_truthy(ht) and al_truthy(hf)):
            st1 = xa_air_l_open_blk_mut(thn_b, None, None, st)
            ar0 = xa_air_l_apply_refine(thn_b, rinfo, tenv, st1)
            ar = xa_vlin_sv_apply_if_guard(xa_air_l_nth_or_nil(fr, 8), head(ar0), tail(ar0))
            return xa_air_l_eval(thn, head(ar), in_tail, want_mv, cons([sym("if-after-then"), els_b, els, fenv, rinfo, in_tail, want_mv], rem), tail(ar))
        elif al_truthy(ht):
            st1 = xa_air_l_open_blk_mut(thn_b, None, None, st)
            ar0 = xa_air_l_apply_refine(thn_b, rinfo, tenv, st1)
            ar = xa_vlin_sv_apply_if_guard(xa_air_l_nth_or_nil(fr, 8), head(ar0), tail(ar0))
            return xa_air_l_eval(thn, head(ar), in_tail, want_mv, rem, tail(ar))
        elif al_truthy(hf):
            st1 = xa_air_l_open_blk_mut(els_b, None, None, st)
            ar = xa_air_l_apply_refine(els_b, rinfo, fenv, st1)
            return xa_air_l_eval(els, head(ar), in_tail, want_mv, rem, tail(ar))
        else:
            return xa_air_l_cont([sym("term")], rem, st)

# Save the then result if it needs a join, and lower the else arm.
# local
def xa_air_l_cont_if_after_then(vres, fr, rem, st):
    els_b = nth(1, fr)
    els = nth(2, fr)
    env = nth(3, fr)
    rinfo = nth(4, fr)
    in_tail = nth(5, fr)
    want_mv = nth(6, fr)
    if (al_truthy(in_tail) or al_eq(head(vres), sym("term"))):
        st1 = xa_air_l_open_blk_mut(els_b, None, None, st)
        ar = xa_air_l_apply_refine(els_b, rinfo, env, st1)
        return xa_air_l_eval(els, head(ar), in_tail, want_mv, cons([sym("if-after-else"), None, None, want_mv], rem), tail(ar))
    else:
        brj = xa_air_l_fresh_blk("ifj_", st)
        jblk = head(brj)
        pr = xa_air_l_res_to_vars(vres, want_mv, tail(brj))
        tvs = head(pr)
        st1 = xa_air_l_close_blk(xa_air_l_jump_result(jblk, tvs, vres, want_mv, tail(pr)), tail(pr))
        st2 = xa_air_l_open_blk_mut(els_b, None, None, st1)
        ar = xa_air_l_apply_refine(els_b, rinfo, env, st2)
        return xa_air_l_eval(els, head(ar), None, want_mv, cons([sym("if-after-else"), jblk, True, want_mv], rem), tail(ar))

# Return the standalone else result or open the join for the reachable if results.
# local
def xa_air_l_cont_if_after_else(vres, fr, rem, st):
    jblk = nth(1, fr)
    thn_joined = nth(2, fr)
    want_mv = nth(3, fr)
    if (thn_joined is None):
        return xa_air_l_cont(vres, rem, st)
    elif al_eq(head(vres), sym("term")):
        return xa_air_l_open_join_return(jblk, want_mv, None, rem, st)
    else:
        pr = xa_air_l_res_to_vars(vres, want_mv, st)
        evs = head(pr)
        st1 = xa_air_l_close_blk(xa_air_l_jump_result(jblk, evs, vres, want_mv, tail(pr)), tail(pr))
        return xa_air_l_open_join_return(jblk, want_mv, None, rem, st1)

# Lower a reachable cond body or proceed to the next clause using the false-edge refinement.
# local
def xa_air_l_cont_cond_after_test(vres, fr, rem, st):
    if al_eq(head(vres), sym("term")):
        in_tail = nth(6, fr)
        want_mv = nth(7, fr)
        jblk = nth(8, fr)
        jcnt = nth(9, fr)
        if ((in_tail is None) and (jcnt > 0)):
            return xa_air_l_open_join_return(jblk, want_mv, None, rem, st)
        else:
            return xa_air_l_cont(vres, rem, st)
    else:
        thn_b = nth(1, fr)
        els_b = nth(2, fr)
        body = nth(3, fr)
        remcls = nth(4, fr)
        in_tail = nth(6, fr)
        want_mv = nth(7, fr)
        jblk = nth(8, fr)
        jcnt = nth(9, fr)
        rinfo = nth(1, vres)
        ht = nth(2, vres)
        hf = nth(3, vres)
        tenv = nth(4, vres)
        fenv = nth(5, vres)
        if (al_truthy(ht) and al_truthy(hf)):
            st1 = xa_air_l_open_blk_mut(thn_b, None, None, st)
            ar = xa_air_l_apply_refine(thn_b, rinfo, tenv, st1)
            return xa_air_l_eval_seq(
                body,
                head(ar),
                in_tail,
                want_mv,
                cons([sym("cond-after-body"), els_b, remcls, fenv, rinfo, in_tail, want_mv, jblk, jcnt], rem),
                tail(ar)
            )
        elif al_truthy(ht):
            st1 = xa_air_l_open_blk_mut(thn_b, None, None, st)
            ar = xa_air_l_apply_refine(thn_b, rinfo, tenv, st1)
            return xa_air_l_eval_seq(
                body,
                head(ar),
                in_tail,
                want_mv,
                cons([sym("cond-def-end"), in_tail, want_mv, jblk, jcnt], rem),
                tail(ar)
            )
        elif al_truthy(hf):
            st1 = xa_air_l_open_blk_mut(els_b, None, None, st)
            ar = xa_air_l_apply_refine(els_b, rinfo, fenv, st1)
            return xa_air_l_step_cond_clause(remcls, head(ar), in_tail, want_mv, jblk, jcnt, rem, tail(ar))
        else:
            return xa_air_l_cont([sym("term")], rem, st)

# Send a non-tail clause result to the join, then lower the remaining cond clauses.
# local
def xa_air_l_cont_cond_after_body(vres, fr, rem, st):
    els_b = nth(1, fr)
    remcls = nth(2, fr)
    env = nth(3, fr)
    rinfo = nth(4, fr)
    in_tail = nth(5, fr)
    want_mv = nth(6, fr)
    jblk = nth(7, fr)
    jcnt = nth(8, fr)
    if (al_truthy(in_tail) or al_eq(head(vres), sym("term"))):
        st1 = xa_air_l_open_blk_mut(els_b, None, None, st)
        ar = xa_air_l_apply_refine(els_b, rinfo, env, st1)
        return xa_air_l_step_cond_clause(remcls, head(ar), in_tail, want_mv, jblk, jcnt, rem, tail(ar))
    else:
        pr = xa_air_l_res_to_vars(vres, want_mv, st)
        st1 = xa_air_l_close_blk(xa_air_l_jump_result(jblk, head(pr), vres, want_mv, tail(pr)), tail(pr))
        st2 = xa_air_l_open_blk_mut(els_b, None, None, st1)
        ar = xa_air_l_apply_refine(els_b, rinfo, env, st2)
        return xa_air_l_step_cond_clause(remcls, head(ar), None, want_mv, jblk, al_wrap((jcnt + 1)), rem, tail(ar))

# Return a successful single-test clause value or continue with the remaining clauses.
# local
def xa_air_l_cont_cond_1test(vres, fr, rem, st):
    remcls = nth(1, fr)
    env = nth(2, fr)
    in_tail = nth(3, fr)
    want_mv = nth(4, fr)
    jblk = nth(5, fr)
    jcnt = nth(6, fr)
    if al_eq(head(vres), sym("term")):
        if ((in_tail is None) and (jcnt > 0)):
            return xa_air_l_open_join_return(jblk, want_mv, None, rem, st)
        else:
            return xa_air_l_cont(vres, rem, st)
    else:
        tv = nth(1, vres)
        brh = xa_air_l_fresh_blk("ch1_", st)
        hblk = head(brh)
        brn = xa_air_l_fresh_blk("cn1_", tail(brh))
        nblk = head(brn)
        rc = xa_air_l_emit1("c", "b1", "h.null?", [[sym("var"), tv]], tail(brn))
        st1 = xa_air_l_close_blk(xa_air_l_br_term(head(rc), nblk, hblk, tail(rc)), tail(rc))
        st2 = xa_air_l_open_blk_mut(hblk, None, None, st1)
        if al_truthy(in_tail):
            __th_1 = st2
            __th_2 = xa_air_l_finish_val([sym("ok"), tv], True, want_mv, __th_1)
            __th_3 = tail(__th_2)
            __th_4 = xa_air_l_open_blk_mut(nblk, None, None, __th_3)
            return xa_air_l_step_cond_clause(remcls, env, True, want_mv, jblk, jcnt, rem, __th_4)
        else:
            pr = xa_air_l_res_to_vars([sym("ok"), tv], want_mv, st2)
            __th_1 = xa_air_l_close_blk(
                xa_air_l_jump_result(jblk, head(pr), [sym("ok"), tv], want_mv, tail(pr)),
                tail(pr)
            )
            __th_2 = xa_air_l_open_blk_mut(nblk, None, None, __th_1)
            return xa_air_l_step_cond_clause(remcls, env, None, want_mv, jblk, al_wrap((jcnt + 1)), rem, __th_2)

# Finish the last cond or case arm, opening the result join only when earlier arms reach it.
# local
def xa_air_l_cont_arm_end(tag, vres, fr, rem, st):
    in_tail = (nth(3, fr) if al_eq(tag, sym("cond-arm-end")) else nth(1, fr))
    want_mv = (nth(4, fr) if al_eq(tag, sym("cond-arm-end")) else nth(2, fr))
    jblk = (nth(5, fr) if al_eq(tag, sym("cond-arm-end")) else nth(3, fr))
    jcnt = (nth(6, fr) if al_eq(tag, sym("cond-arm-end")) else nth(4, fr))
    res = (nth(1, fr) if al_eq(tag, sym("cond-arm-end")) else vres)
    if al_eq(head(res), sym("term")):
        if al_num_eq(jcnt, 0):
            return xa_air_l_cont(res, rem, st)
        else:
            return xa_air_l_open_join_return(jblk, want_mv, in_tail, rem, st)
    elif al_num_eq(jcnt, 0):
        return xa_air_l_return(res, in_tail, want_mv, rem, st)
    else:
        pr = xa_air_l_res_to_vars(res, want_mv, st)
        st1 = xa_air_l_close_blk(xa_air_l_jump_result(jblk, head(pr), res, want_mv, tail(pr)), tail(pr))
        return xa_air_l_open_join_return(jblk, want_mv, in_tail, rem, st1)

# Choose a case dispatch plan after the scrutinee is available, falling back to the linear chain.
# local
def xa_air_l_cont_case_subj(vres, fr, rem, st):
    cls = nth(1, fr)
    env = nth(2, fr)
    in_tail = nth(3, fr)
    want_mv = nth(4, fr)
    subj = nth(1, vres)
    if (cls is None):
        nr = xa_air_l_emit_nil(st)
        return xa_air_l_return([sym("ok"), head(nr)], in_tail, want_mv, rem, tail(nr))
    else:
        plan = xa_air_l_case_plan(cls)
        if (not (plan is None)):
            return xa_air_l_emit_case_plan(subj, plan, env, in_tail, want_mv, rem, st)
        else:
            brj = xa_air_l_fresh_blk("csj_", st)
            return xa_air_l_step_case_clause(cls, subj, env, in_tail, want_mv, head(brj), 0, rem, tail(brj))

# Join a non-tail switch arm result and advance to the remaining arms.
# local
def xa_air_l_cont_switch_after_arm(vres, fr, rem, st):
    rem_arms = nth(1, fr)
    def_b = nth(2, fr)
    def_body = nth(3, fr)
    env = nth(4, fr)
    in_tail = nth(5, fr)
    want_mv = nth(6, fr)
    jblk = nth(7, fr)
    jcnt = nth(8, fr)
    if (al_truthy(in_tail) or al_eq(head(vres), sym("term"))):
        return xa_air_l_step_sw_arm(rem_arms, def_b, def_body, env, in_tail, want_mv, jblk, jcnt, rem, st)
    else:
        pr = xa_air_l_res_to_vars(vres, want_mv, st)
        st1 = xa_air_l_close_blk(xa_air_l_jump_result(jblk, head(pr), vres, want_mv, tail(pr)), tail(pr))
        return xa_air_l_step_sw_arm(
            rem_arms,
            def_b,
            def_body,
            env,
            None,
            want_mv,
            jblk,
            al_wrap((jcnt + 1)),
            rem,
            st1
        )

# Open the matching case body, supplying nil for a clause with no body.
# local
def xa_air_l_cont_case_after_keys(fr, rem, st):
    hit_b = nth(1, fr)
    nxt_b = nth(2, fr)
    body = nth(3, fr)
    remcls = nth(4, fr)
    subj = nth(5, fr)
    env = nth(6, fr)
    in_tail = nth(7, fr)
    want_mv = nth(8, fr)
    jblk = nth(9, fr)
    jcnt = nth(10, fr)
    st1 = xa_air_l_open_blk_mut(hit_b, None, None, st)
    if (body is None):
        nr = xa_air_l_emit_nil(st1)
        return xa_air_l_return(
            [sym("ok"), head(nr)],
            in_tail,
            want_mv,
            cons([sym("case-after-body"), nxt_b, remcls, subj, env, in_tail, want_mv, jblk, jcnt], rem),
            tail(nr)
        )
    else:
        return xa_air_l_eval_seq(
            body,
            env,
            in_tail,
            want_mv,
            cons([sym("case-after-body"), nxt_b, remcls, subj, env, in_tail, want_mv, jblk, jcnt], rem),
            st1
        )

# Join the completed case result if needed and lower the next clause.
# local
def xa_air_l_cont_case_after_body(vres, fr, rem, st):
    nxt_b = nth(1, fr)
    remcls = nth(2, fr)
    subj = nth(3, fr)
    env = nth(4, fr)
    in_tail = nth(5, fr)
    want_mv = nth(6, fr)
    jblk = nth(7, fr)
    jcnt = nth(8, fr)
    if (al_truthy(in_tail) or al_eq(head(vres), sym("term"))):
        st1 = xa_air_l_open_blk_mut(nxt_b, None, None, st)
        return xa_air_l_step_case_clause(remcls, subj, env, in_tail, want_mv, jblk, jcnt, rem, st1)
    else:
        pr = xa_air_l_res_to_vars(vres, want_mv, st)
        __th_1 = xa_air_l_close_blk(xa_air_l_jump_result(jblk, head(pr), vres, want_mv, tail(pr)), tail(pr))
        __th_2 = xa_air_l_open_blk_mut(nxt_b, None, None, __th_1)
        return xa_air_l_step_case_clause(remcls, subj, env, None, want_mv, jblk, al_wrap((jcnt + 1)), rem, __th_2)

# Short-circuit on nil or continue lowering the remaining conjunction operands.
# local
def xa_air_l_cont_and_next(vres, fr, rem, st):
    todo = nth(1, fr)
    env = nth(2, fr)
    in_tail = nth(3, fr)
    want_mv = nth(4, fr)
    jblk = nth(5, fr)
    jcnt = nth(6, fr)
    if al_eq(head(vres), sym("term")):
        if (al_truthy(in_tail) or al_num_eq(jcnt, 0)):
            return xa_air_l_cont(vres, rem, st)
        else:
            return xa_air_l_open_join_return(jblk, want_mv, None, rem, st)
    else:
        v = nth(1, vres)
        rc = xa_air_l_emit1("c", "b1", "h.null?", [[sym("var"), v]], st)
        brf = xa_air_l_fresh_blk("af_", tail(rc))
        fblk = head(brf)
        brn = xa_air_l_fresh_blk("an_", tail(brf))
        nblk = head(brn)
        st1 = xa_air_l_close_blk(xa_air_l_br_term(head(rc), fblk, nblk, tail(brn)), tail(brn))
        st2 = xa_air_l_open_blk_mut(fblk, None, None, st1)
        if al_truthy(in_tail):
            fr1 = xa_air_l_finish_val([sym("ok"), v], True, want_mv, st2)
            st3 = xa_air_l_open_blk_mut(nblk, None, None, tail(fr1))
            if (tail(todo) is None):
                return xa_air_l_eval(head(todo), env, True, want_mv, rem, st3)
            else:
                return xa_air_l_eval(head(todo), env, None, 1, cons([sym("and-next"), tail(todo), env, True, want_mv, jblk, jcnt], rem), st3)
        else:
            pr = xa_air_l_res_to_vars([sym("ok"), v], want_mv, st2)
            st3 = xa_air_l_close_blk(
                xa_air_l_jump_result(jblk, head(pr), [sym("ok"), v], want_mv, tail(pr)),
                tail(pr)
            )
            st4 = xa_air_l_open_blk_mut(nblk, None, None, st3)
            if (tail(todo) is None):
                return xa_air_l_eval(head(todo), env, None, want_mv, cons([sym("cond-def-end"), None, want_mv, jblk, al_wrap((jcnt + 1))], rem), st4)
            else:
                return xa_air_l_eval(head(todo), env, None, 1, cons([sym("and-next"), tail(todo), env, None, want_mv, jblk, al_wrap((jcnt + 1))], rem), st4)

# Short-circuit on a non-nil value or continue lowering the remaining disjunction operands.
# local
def xa_air_l_cont_or_next(vres, fr, rem, st):
    todo = nth(1, fr)
    env = nth(2, fr)
    in_tail = nth(3, fr)
    want_mv = nth(4, fr)
    jblk = nth(5, fr)
    jcnt = nth(6, fr)
    if al_eq(head(vres), sym("term")):
        if (al_truthy(in_tail) or al_num_eq(jcnt, 0)):
            return xa_air_l_cont(vres, rem, st)
        else:
            return xa_air_l_open_join_return(jblk, want_mv, None, rem, st)
    else:
        v = nth(1, vres)
        rc = xa_air_l_emit1("c", "b1", "h.null?", [[sym("var"), v]], st)
        brh = xa_air_l_fresh_blk("oh_", tail(rc))
        hblk = head(brh)
        brn = xa_air_l_fresh_blk("on_", tail(brh))
        nblk = head(brn)
        st1 = xa_air_l_close_blk(xa_air_l_br_term(head(rc), nblk, hblk, tail(brn)), tail(brn))
        st2 = xa_air_l_open_blk_mut(hblk, None, None, st1)
        if al_truthy(in_tail):
            fr1 = xa_air_l_finish_val([sym("ok"), v], True, want_mv, st2)
            st3 = xa_air_l_open_blk_mut(nblk, None, None, tail(fr1))
            if (tail(todo) is None):
                return xa_air_l_eval(head(todo), env, True, want_mv, rem, st3)
            else:
                return xa_air_l_eval(head(todo), env, None, 1, cons([sym("or-next"), tail(todo), env, True, want_mv, jblk, jcnt], rem), st3)
        else:
            pr = xa_air_l_res_to_vars([sym("ok"), v], want_mv, st2)
            st3 = xa_air_l_close_blk(
                xa_air_l_jump_result(jblk, head(pr), [sym("ok"), v], want_mv, tail(pr)),
                tail(pr)
            )
            st4 = xa_air_l_open_blk_mut(nblk, None, None, st3)
            if (tail(todo) is None):
                return xa_air_l_eval(head(todo), env, None, want_mv, cons([sym("cond-def-end"), None, want_mv, jblk, al_wrap((jcnt + 1))], rem), st4)
            else:
                return xa_air_l_eval(head(todo), env, None, 1, cons([sym("or-next"), tail(todo), env, None, want_mv, jblk, al_wrap((jcnt + 1))], rem), st4)

# Restore the enclosing arena depth and preserve results across the arena exit.
# local
def xa_air_l_cont_arena_end(vres, fr, rem, st):
    old_ad = nth(1, fr)
    in_tail = nth(2, fr)
    want_mv = nth(3, fr)
    st1 = xa_air_l_st_set_adepth(st, old_ad)
    if al_eq(head(vres), sym("term")):
        return xa_air_l_cont(vres, rem, st1)
    else:
        vs = ([nth(1, vres)] if al_eq(head(vres), sym("ok")) else nth(1, vres))
        nvs = xa_list_len(vs)
        if al_num_eq(nvs, 0):
            nr = xa_air_l_emit_nil(st1)
            er = xa_air_l_emit1("ev", "val", "h.arena.exit", [[sym("var"), head(nr)]], tail(nr))
            return xa_air_l_return([sym("mv"), None], in_tail, want_mv, rem, tail(er))
        else:
            attrs = ([["catch-result-count", xa_air_l_result_count(vres)]] if (nvs > 1) else None)
            er = xa_air_l_emit_mv("ev", nvs, "h.arena.exit", xa_air_l_map_vars(vs, None), attrs, st1)
            return xa_air_l_return(
                ([sym("ok"), head(head(er))] if al_num_eq(nvs, 1) else [sym("mv"), head(er), None, "call"]),
                in_tail,
                want_mv,
                rem,
                tail(er)
            )

# Restore the enclosing handler stack and join normal completion with the catch handler results.
# local
def xa_air_l_cont_catch_end(vres, fr, rem, st):
    hblk = nth(1, fr)
    jblk = nth(2, fr)
    bmv = nth(3, fr)
    old_cs = nth(4, fr)
    in_tail = nth(5, fr)
    want_mv = nth(6, fr)
    catch_mkeys = nth(7, fr)
    pre_mvals = nth(8, fr)
    st1 = xa_air_l_st_set_cstack(st, old_cs)
    st2 = (
        st1
        if al_eq(head(vres), sym("term"))
        else (
            lambda pr:
                (
                    lambda handler:
                        (
                            lambda st_ex:
                                (
                                    lambda vargs:
                                        (
                                            lambda margs:
                                                (
                                                    lambda jargs:
                                                        xa_air_l_close_blk(xa_air_mk_term("jump", [[sym("blk-ref"), jblk, jargs]], None, None), st_ex)
                                                )((vargs if (margs is None) else xa_append_fast(vargs, margs)))
                                        )((
                                                None
                                                if (catch_mkeys is None)
                                                else xa_air_l_mut_blk_args_keys(catch_mkeys, xa_air_l_st_mutvals(st_ex), None)
                                            ))
                                )(xa_air_l_map_vars(head(pr), None))
                        )(xa_air_l_emit_catch_exit(handler, vres, tail(pr)))
                )((hblk if (bmv > 1) else None))
        )(xa_air_l_res_to_vars(vres, bmv, st1))
    )
    hvr = xa_air_l_fresh_vals_loop("ch_", bmv, st2, None)
    hpnames = head(hvr)
    hparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(hpnames, None), None)
    st3 = xa_air_l_open_blk(hblk, hparams, ["handler"], tail(hvr))
    hvargs = xa_air_l_map_vars(hpnames, None)
    hmargs = (None if (catch_mkeys is None) else xa_air_l_mut_blk_args_keys(catch_mkeys, pre_mvals, None))
    hjargs = (hvargs if (hmargs is None) else xa_append_fast(hvargs, hmargs))
    st4 = xa_air_l_close_blk(xa_air_mk_term("jump", [[sym("blk-ref"), jblk, hjargs]], None, None), st3)
    st4m = xa_air_l_st_set_mut(st4, catch_mkeys, xa_air_l_st_mutvals(st4), xa_air_l_st_mutid(st4))
    vr = xa_air_l_fresh_vals_loop("cr_", bmv, st4m, None)
    pnames = head(vr)
    jparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(pnames, None), None)
    st5 = xa_air_l_open_blk_mut(jblk, jparams, None, tail(vr))
    return xa_air_l_return(
        (
            [sym("ok"), head(pnames)]
            if al_num_eq(bmv, 1)
            else [sym("mv"), pnames, [["catch-result-handler", hblk]], ["handler", hblk]]
        ),
        in_tail,
        want_mv,
        rem,
        st5
    )

# Unwind to a lexical catch join or emit a dynamic return to a caller's handler.
# local
def xa_air_l_cont_ret_val_done(vres, rem, st):
    cs = xa_air_l_st_cstack(st)
    if (cs is None):
        vs = ([nth(1, vres)] if al_eq(head(vres), sym("ok")) else nth(1, vres))
        if (xa_list_len(vs) > 8):
            return xa_air_l_cont([sym("err"), "air-lower: h.catch-ret exceeds max 8 return values"], rem, st)
        else:
            st1 = xa_air_l_close_blk(
                xa_air_mk_term(
                    "h.catch-ret",
                    xa_air_l_map_vars(vs, None),
                    None,
                    (None if (nth(3, vres) is None) else [["catch-result-count", nth(3, vres)]])
                ),
                st
            )
            return xa_air_l_cont([sym("term")], rem, st1)
    else:
        cf = head(cs)
        jblk = nth(0, cf)
        catch_ad = nth(1, cf)
        catch_mv = nth(2, cf)
        catch_mkeys = nth(3, cf)
        cur_ad = xa_air_l_st_adepth(st)
        unwind_cnt = al_wrap((cur_ad - catch_ad))
        pr = xa_air_l_res_to_vars(vres, catch_mv, st)
        ur = xa_air_l_unwind_arenas_loop(unwind_cnt, head(pr), tail(pr))
        st1 = xa_air_l_emit_catch_exit(nth(4, cf), vres, tail(ur))
        vargs = xa_air_l_map_vars(head(ur), None)
        margs = (
            None
            if (catch_mkeys is None)
            else xa_air_l_mut_blk_args_keys(catch_mkeys, xa_air_l_st_mutvals(st1), None)
        )
        jargs = (vargs if (margs is None) else xa_append_fast(vargs, margs))
        st2 = xa_air_l_close_blk(xa_air_mk_term("jump", [[sym("blk-ref"), jblk, jargs]], None, None), st1)
        return xa_air_l_cont([sym("term")], rem, st2)

# Resume the top continuation frame without growing the host stack.
def xa_air_l_cont(vres, kstk, st):
    if (kstk is None):
        return cons(vres, st)
    elif al_eq(head(vres), sym("err")):
        return cons(vres, st)
    else:
        fr = head(kstk)
        rem = tail(kstk)
        tag = head(fr)
        if al_eq(tag, sym("dbg-src")):
            return xa_air_l_cont(vres, rem, xa_dws_l_restore(st, nth(1, fr)))
        elif (al_eq(head(vres), sym("term")) and al_truthy(xa_air_l_cont_term_pass_p(tag))):
            return xa_air_l_cont(vres, rem, st)
        elif al_eq(tag, sym("restore-mkeys")):
            st1 = xa_air_l_st_set_mut(st, nth(1, fr), xa_air_l_st_mutvals(st), xa_air_l_st_mutid(st))
            return xa_air_l_cont(vres, rem, st1)
        elif al_eq(tag, sym("uniq-mark")):
            return xa_air_l_cont(vres, rem, (
                xa_air_l_uniq_pend(st, nth(1, vres), nth(1, fr))
                if (al_eq(head(vres), sym("ok")) and stringp(nth(1, vres)))
                else st
            ))
        elif al_eq(tag, sym("seq")):
            return xa_air_l_eval_seq(nth(1, fr), nth(2, fr), nth(3, fr), nth(4, fr), rem, st)
        elif al_eq(tag, sym("args-next")):
            return xa_air_l_cont_args_next(vres, fr, rem, st)
        elif al_eq(tag, sym("thread-step")):
            return xa_air_l_cont_thread_step(vres, fr, rem, st)
        elif al_eq(tag, sym("let-rhs")):
            return xa_air_l_cont_let_rhs(vres, fr, rem, st)
        elif al_eq(tag, sym("letstar-rhs")):
            return xa_air_l_cont_letstar_rhs(vres, fr, rem, st)
        elif al_eq(tag, sym("mvlet-prod")):
            return xa_air_l_cont_mvlet_prod(vres, fr, rem, st)
        elif al_eq(tag, sym("setq-val")):
            return xa_air_l_cont_setq_val(vres, fr, rem, st)
        elif al_eq(tag, sym("while-after-cond")):
            return xa_air_l_cont_while_after_cond(vres, fr, rem, st)
        elif al_eq(tag, sym("while-after-body")):
            return xa_air_l_cont_while_after_body(vres, fr, rem, st)
        elif al_eq(tag, sym("cond-swap")):
            if al_eq(head(vres), sym("term")):
                return xa_air_l_cont(vres, rem, st)
            else:
                return xa_air_l_cont([sym("cond-done"), nth(1, vres), nth(3, vres), nth(2, vres), nth(5, vres), nth(4, vres)], rem, st)
        elif al_eq(tag, sym("cond-val")):
            return xa_air_l_cont_cond_val(vres, fr, rem, st)
        elif al_eq(tag, sym("cond-null")):
            return xa_air_l_cont_cond_null(vres, fr, rem, st)
        elif al_eq(tag, sym("cond-plain-vec-p")):
            return xa_air_l_cont_cond_plain_vec_p(vres, fr, rem, st)
        elif al_eq(tag, sym("cond-raw-struct-p")):
            return xa_air_l_cont_cond_raw_struct_p(vres, fr, rem, st)
        elif al_eq(tag, sym("cond-cmp-l")):
            return xa_air_l_cont_cond_cmp_l(vres, fr, rem, st)
        elif al_eq(tag, sym("cond-cmp-r")):
            return xa_air_l_cont_cond_cmp_r(vres, fr, rem, st)
        elif al_eq(tag, sym("cond-is")):
            return xa_air_l_cont_cond_is(vres, fr, rem, st)
        elif al_eq(tag, sym("cond-and-next")):
            return xa_air_l_cont_cond_and_next(vres, fr, rem, st)
        elif al_eq(tag, sym("cond-or-next")):
            return xa_air_l_cont_cond_or_next(vres, fr, rem, st)
        elif al_eq(tag, sym("cond-join-hf")):
            return xa_air_l_cont_cond_join_hf(vres, fr, rem, st)
        elif al_eq(tag, sym("cond-join-ht")):
            return xa_air_l_cont_cond_join_ht(vres, fr, rem, st)
        elif al_eq(tag, sym("cond-seq")):
            return xa_air_l_eval_cond_body(
                nth(1, fr),
                nth(2, fr),
                nth(3, fr),
                nth(4, fr),
                nth(5, fr),
                nth(6, fr),
                nth(7, fr),
                rem,
                st
            )
        elif al_eq(tag, sym("cond-env-exit")):
            return xa_air_l_cont([sym("cond-done"), None, nth(2, vres), nth(3, vres), nth(1, fr), nth(1, fr)], rem, st)
        elif al_eq(tag, sym("cond-let-rhs")):
            return xa_air_l_cont_cond_let_rhs(vres, fr, rem, st)
        elif al_eq(tag, sym("cond-letstar-rhs")):
            return xa_air_l_cont_cond_letstar_rhs(vres, fr, rem, st)
        elif al_eq(tag, sym("if-after-test")):
            return xa_air_l_cont_if_after_test(vres, fr, rem, st)
        elif al_eq(tag, sym("if-after-then")):
            return xa_air_l_cont_if_after_then(vres, fr, rem, st)
        elif al_eq(tag, sym("if-after-else")):
            return xa_air_l_cont_if_after_else(vres, fr, rem, st)
        elif al_eq(tag, sym("cond-after-test")):
            return xa_air_l_cont_cond_after_test(vres, fr, rem, st)
        elif al_eq(tag, sym("cond-after-body")):
            return xa_air_l_cont_cond_after_body(vres, fr, rem, st)
        elif al_eq(tag, sym("cond-1test")):
            return xa_air_l_cont_cond_1test(vres, fr, rem, st)
        elif (al_eq(tag, sym("cond-arm-end")) or
            al_eq(tag, sym("cond-def-end")) or
            al_eq(tag, sym("case-arm-end"))):
            return xa_air_l_cont_arm_end(tag, vres, fr, rem, st)
        elif al_eq(tag, sym("case-subj")):
            return xa_air_l_cont_case_subj(vres, fr, rem, st)
        elif al_eq(tag, sym("switch-after-arm")):
            return xa_air_l_cont_switch_after_arm(vres, fr, rem, st)
        elif al_eq(tag, sym("case-after-keys")):
            return xa_air_l_cont_case_after_keys(fr, rem, st)
        elif al_eq(tag, sym("case-after-body")):
            return xa_air_l_cont_case_after_body(vres, fr, rem, st)
        elif al_eq(tag, sym("and-next")):
            return xa_air_l_cont_and_next(vres, fr, rem, st)
        elif al_eq(tag, sym("or-next")):
            return xa_air_l_cont_or_next(vres, fr, rem, st)
        elif al_eq(tag, sym("arena-end")):
            return xa_air_l_cont_arena_end(vres, fr, rem, st)
        elif al_eq(tag, sym("catch-end")):
            return xa_air_l_cont_catch_end(vres, fr, rem, st)
        elif al_eq(tag, sym("ret-val-done")):
            return xa_air_l_cont_ret_val_done(vres, rem, st)
        elif al_eq(tag, sym("sp-call")):
            return xa_air_opt_kb_sp_call_done(vres, fr, rem, st)
        elif al_eq(tag, sym("plain-vec-p")):
            return xa_air_l_emit_plain_vec_p(nth(1, vres), nth(1, fr), nth(2, fr), rem, st)
        elif al_eq(tag, sym("raw-struct-p")):
            return xa_air_l_emit_raw_struct_p(nth(1, vres), nth(1, fr), nth(2, fr), nth(3, fr), nth(4, fr), nth(5, fr), rem, st)
        else:
            return xa_air_l_cont([sym("err"), "air-lower: unknown continuation frame"], rem, st)

# Upgrade `(name type)` destination specs into `(name type nil)` block-parameter triples with empty fact lists.
def xa_air_l_params_add_nil_facts(dsts, acc):
    if (dsts is None):
        return reverse(acc)
    else:
        d = head(dsts)
        return xa_air_l_params_add_nil_facts(tail(dsts), cons([nth(0, d), nth(1, d), None], acc))

# Register a basic block's SSA parameters into the function value table (`valtbl`) and definition-order
# list (`valord`).
def xa_air_l_reg_params_vt(params, blk_id, valtbl, valord_rev, vid):
    if (params is None):
        return [valtbl, valord_rev, vid]
    else:
        p = head(params)
        pname = nth(0, p)
        pty = nth(1, p)
        pfacts = nth(2, p)
        return xa_air_l_reg_params_vt(tail(params), blk_id, map_put(valtbl, pname, [vid, pty, pfacts, blk_id, -1, "param"]), cons(pname, valord_rev), al_wrap((vid + 1)))

# Register an instruction's SSA destinations into the function value table and definition-order list.
def xa_air_l_reg_dsts_vt(dsts, op, facts, blk_id, idx, valtbl, valord_rev, vid):
    if (dsts is None):
        return [valtbl, valord_rev, vid]
    else:
        d = head(dsts)
        dname = nth(0, d)
        dty = nth(1, d)
        return xa_air_l_reg_dsts_vt(tail(dsts), op, facts, blk_id, idx, map_put(valtbl, dname, [vid, dty, facts, blk_id, idx, op]), cons(dname, valord_rev), al_wrap((vid + 1)))

# Iterate over a block's instruction vector to populate `valtbl` and `valord`, inlining the common 0-dst and
# 1-dst cases directly without tuple allocation and walking the air-inst spine once for dsts, op and facts.
def xa_air_l_reg_insts_vt(insts, i, n, blk_id, valtbl, valord_rev, vid):
    if (i >= n):
        return [valtbl, valord_rev, vid]
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        if (dsts is None):
            return xa_air_l_reg_insts_vt(insts, al_wrap((i + 1)), n, blk_id, valtbl, valord_rev, vid)
        else:
            op = xa_air_inst_op(ins)
            facts = xa_air_inst_facts(ins)
            if (tail(dsts) is None):
                d = head(dsts)
                dname = head(d)
                return xa_air_l_reg_insts_vt(insts, al_wrap((i + 1)), n, blk_id, map_put(valtbl, dname, [vid, head(tail(d)), facts, blk_id, i, op]), cons(dname, valord_rev), al_wrap((vid + 1)))
            else:
                st = xa_air_l_reg_dsts_vt(dsts, op, facts, blk_id, i, valtbl, valord_rev, vid)
                return xa_air_l_reg_insts_vt(insts, al_wrap((i + 1)), n, blk_id, nth(0, st), nth(1, st), nth(2, st))

# Drain multi-destination instruction `dsts` into `!map` `valtbl` and `valord-rev`, then resume `xa-air-l-build-blks-u`.
# local
# !unique: valtbl: !map, blkidx: !map
def xa_air_l_build_blks_md(raw_blks, blk_id: int, lh_tgt, blk_acc, cur_b: int, insts, i: int, ni: int, dsts, iop, ifacts, valtbl: dict[Any, Any], valord_rev, vid: int, blkidx: dict[Any, Any]):
    if pairp(dsts):
        d = head(dsts)
        return xa_air_l_build_blks_md(raw_blks, blk_id, lh_tgt, blk_acc, cur_b, insts, i, ni, tail(dsts), iop, ifacts, map_put(valtbl, head(d), [vid, head(tail(d)), ifacts, cur_b, al_wrap((i - 1)), iop]), cons(head(d), valord_rev), al_wrap((vid + 1)), blkidx)
    else:
        return xa_air_l_build_blks_u(raw_blks, blk_id, lh_tgt, blk_acc, cur_b, insts, i, ni, valtbl, valord_rev, vid, blkidx)

# Drain block parameters `bparams` into `!map` `valtbl` and `valord-rev`, then resume `xa-air-l-build-blks-u`.
# local
# !unique: valtbl: !map, blkidx: !map
def xa_air_l_build_blks_bp(raw_blks, blk_id: int, lh_tgt, blk_acc, bparams, cur_b: int, insts, ni: int, valtbl: dict[Any, Any], valord_rev, vid: int, blkidx: dict[Any, Any]):
    if pairp(bparams):
        p = head(bparams)
        return xa_air_l_build_blks_bp(raw_blks, blk_id, lh_tgt, blk_acc, tail(bparams), cur_b, insts, ni, map_put(valtbl, head(p), [vid, head(tail(p)), nth(2, p), cur_b, -1, "param"]), cons(head(p), valord_rev), al_wrap((vid + 1)), blkidx)
    else:
        return xa_air_l_build_blks_u(raw_blks, blk_id, lh_tgt, blk_acc, cur_b, insts, 0, ni, valtbl, valord_rev, vid, blkidx)

# Unified in-place `!map` builder for `xa-air-l-build-blks-loop`: 12-arg hot per-instruction loop (`(fx< i ni)` first)
# with `bparams` and rare multi-dst split to sibling tail-recursive helpers to cut stack spills and branches.
# local
# !unique: valtbl: !map, blkidx: !map
def xa_air_l_build_blks_u(raw_blks, blk_id: int, lh_tgt, blk_acc, cur_b: int, insts, i: int, ni: int, valtbl: dict[Any, Any], valord_rev, vid: int, blkidx: dict[Any, Any]):
    if (i < ni):
        ins = al_vec_ref(insts, i)
        isv = vecp(ins)
        ds = (ins[1] if al_truthy(isv) else xa_air_inst_dsts(ins))
        if (ds is None):
            return xa_air_l_build_blks_u(raw_blks, blk_id, lh_tgt, blk_acc, cur_b, insts, al_wrap((i + 1)), ni, valtbl, valord_rev, vid, blkidx)
        else:
            op = (ins[2] if al_truthy(isv) else xa_air_inst_op(ins))
            facts = (ins[4] if al_truthy(isv) else xa_air_inst_facts(ins))
            d0 = head(ds)
            if (tail(ds) is None):
                return xa_air_l_build_blks_u(raw_blks, blk_id, lh_tgt, blk_acc, cur_b, insts, al_wrap((i + 1)), ni, map_put(valtbl, head(d0), [vid, head(tail(d0)), facts, cur_b, i, op]), cons(head(d0), valord_rev), al_wrap((vid + 1)), blkidx)
            else:
                return xa_air_l_build_blks_md(raw_blks, blk_id, lh_tgt, blk_acc, cur_b, insts, al_wrap((i + 1)), ni, ds, op, facts, valtbl, valord_rev, vid, blkidx)
    elif (raw_blks is None):
        return [reverse(blk_acc), valtbl, reverse(valord_rev), blkidx]
    else:
        rb = head(raw_blks)
        r1 = (tail(rb) if pairp(rb) else None)
        r2 = (tail(r1) if pairp(r1) else None)
        r3 = (tail(r2) if pairp(r2) else None)
        r4 = (tail(r3) if pairp(r3) else None)
        bname = (head(rb) if pairp(rb) else None)
        bps = (head(r1) if pairp(r1) else None)
        insts_vec = xa_air_list_to_vec((head(r2) if pairp(r2) else None))
        term = (head(r3) if pairp(r3) else None)
        battrs0 = head(r4)
        battrs = (
            cons("loop-header", battrs0)
            if ((not (lh_tgt is None)) and al_equal(bname, lh_tgt))
            else battrs0
        )
        blk = xa_air_mk_blk(blk_id, bname, bps, insts_vec, term, battrs)
        nv = al_len(insts_vec)
        bidx1: dict[Any, Any] = map_put(blkidx, bname, blk_id)  # !unique
        if pairp(bps):
            return xa_air_l_build_blks_bp(tail(raw_blks), al_wrap((blk_id + 1)), lh_tgt, cons(blk, blk_acc), bps, blk_id, insts_vec, nv, valtbl, valord_rev, vid, bidx1)
        else:
            return xa_air_l_build_blks_u(tail(raw_blks), al_wrap((blk_id + 1)), lh_tgt, cons(blk, blk_acc), blk_id, insts_vec, 0, nv, valtbl, valord_rev, vid, bidx1)

# Finalize raw lowered blocks into indexed AIR block records, attaching `loop-header` where needed and
# building `valtbl`, `valord`, and `blkidx`.
def xa_air_l_build_blks_loop(raw_blks, blk_id, loophdr, self_tgt, blk_acc, valtbl, valord_rev, vid, blkidx):
    return xa_air_l_build_blks_u(raw_blks, blk_id, (self_tgt if al_truthy(loophdr) else None), blk_acc, blk_id, None, 0, 0, ({} if al_num_eq(al_len(valtbl), 0) else xa_air_copy_to_umap(map_keys(valtbl), valtbl, {})), valord_rev, vid, ({} if al_num_eq(al_len(blkidx), 0) else xa_air_copy_to_umap(map_keys(blkidx), blkidx, {})))

# Populate an identity lexical environment and reserved-name set from a function's SSA parameter specs.
def xa_air_l_seed_param_env(params, env, used):
    if (params is None):
        return cons(env, used)
    else:
        nm = nth(0, head(params))
        return xa_air_l_seed_param_env(tail(params), map_put(env, nm, nm), map_put(used, nm, True))

# Check whether a guard-kind list contains at least one non-nil runtime check.
def xa_air_l_has_nonnil_p(xs):
    if (xs is None):
        return None
    elif (not (head(xs) is None)):
        return True
    else:
        return xa_air_l_has_nonnil_p(tail(xs))

# Emit `h.check` instructions in the entry block for each typed parameter guard, passing checked SSA
# values into `body_0`. A descriptor with no single AIR kind (the `int` union) lowers to the same
# short-circuiting member chain a return guard uses, trapping `type` when no member accepts the value.
def xa_air_l_emit_param_guards_loop(params, pguards, st, arg_acc):
    if (params is None):
        return cons(reverse(arg_acc), st)
    else:
        pnm = nth(0, head(params))
        gk = xa_air_l_gk_expand(head(pguards))
        if (gk is None):
            return xa_air_l_emit_param_guards_loop(tail(params), tail(pguards), st, cons(pnm, arg_acc))
        elif stringp(gk):
            r = xa_air_l_emit1((pnm + "_g"), "val", "h.check", [[sym("imm-kind"), gk], [sym("var"), pnm]], st)
            return xa_air_l_emit_param_guards_loop(tail(params), tail(pguards), tail(r), cons(head(r), arg_acc))
        else:
            r = xa_air_l_emit_one_retguard_nonopt(pnm, gk, st)
            return xa_air_l_emit_param_guards_loop(tail(params), tail(pguards), tail(r), cons(head(r), arg_acc))

# Map original parameter names to post-guard `body_0` SSA parameter names and construct `body_0`'s
# block-parameter specs.
def xa_air_l_bind_body_params_loop(params, bnames, env, bparams_acc):
    if (params is None):
        return cons(env, reverse(bparams_acc))
    else:
        pnm = nth(0, head(params))
        bnm = head(bnames)
        return xa_air_l_bind_body_params_loop(tail(params), tail(bnames), xa_sb_put(pnm, bnm, env), cons([bnm, "val", None], bparams_acc))

# True when some parameter carries an imported `f64` fact (a closed-world elided guard); such a function keeps a
# separate `body_0` self-tail-call header so the loop-carried f64 stays an unboxable block parameter.
def xa_air_l_params_have_facts_p(params):
    if (params is None):
        return None
    elif al_truthy(xa_air_v_in_list_p(["kind", "f64"], nth(2, head(params)))):
        return True
    else:
        return xa_air_l_params_have_facts_p(tail(params))

# Copy each function parameter's imported facts (closed-world elided guards) onto the matching `body_0` parameter.
def xa_air_l_copy_param_facts(bparams, params, acc):
    if (bparams is None):
        return reverse(acc)
    else:
        bp = head(bparams)
        pf = (nth(2, head(params)) if pairp(params) else None)
        return xa_air_l_copy_param_facts(tail(bparams), (tail(params) if pairp(params) else None), cons((bp if (pf is None) else [nth(0, bp), nth(1, bp), pf]), acc))

# Parameter specs with each raw-`f64` position (per `ptys`) retyped `f64` (facts dropped: the value is raw).
def xa_air_l_rcc_param_specs(params, ptys, acc):
    if (params is None):
        return reverse(acc)
    else:
        p = head(params)
        return xa_air_l_rcc_param_specs(tail(params), (tail(ptys) if pairp(ptys) else None), cons(([nth(0, p), "f64", None] if (pairp(ptys) and al_equal(head(ptys), "f64")) else p), acc))

# `body_0` parameter specs under the original `bp_*` names (the bound names differ for raw positions).
def xa_air_l_rcc_bp_specs(bpnames, bspecs, acc):
    if (bpnames is None):
        return reverse(acc)
    else:
        return xa_air_l_rcc_bp_specs(tail(bpnames), (tail(bspecs) if pairp(bspecs) else None), cons([head(bpnames), "val", (nth(2, head(bspecs)) if pairp(bspecs) else None)], acc))

# Names the body binds to `body_0` parameters: a fresh `pb_*` box name for each raw-`f64` position, else the
# parameter itself. Returns `(names . st)`.
def xa_air_l_rcc_box_names(bpnames, ptys, st, acc):
    if (bpnames is None):
        return cons(reverse(acc), st)
    elif (pairp(ptys) and al_equal(head(ptys), "f64")):
        r = xa_air_l_fresh_val("pb_", st)
        return xa_air_l_rcc_box_names(tail(bpnames), tail(ptys), tail(r), cons(head(r), acc))
    else:
        return xa_air_l_rcc_box_names(tail(bpnames), (tail(ptys) if pairp(ptys) else None), st, cons(head(bpnames), acc))

# Box each raw-`f64` `body_0` parameter into its bound name at the top of `body_0` (a known boxed f64).
def xa_air_l_rcc_emit_boxes(bpnames, bxnames, ptys, st):
    if (bpnames is None):
        return st
    elif (pairp(ptys) and al_equal(head(ptys), "f64")):
        return xa_air_l_rcc_emit_boxes(tail(bpnames), tail(bxnames), tail(ptys), xa_air_l_emit_inst(
            xa_air_mk_inst(
                [[head(bxnames), "val"]],
                "h.f64.box",
                [[sym("var"), head(bpnames)]],
                [["kind", "f64"]],
                None,
                None
            ),
            st
        ))
    else:
        return xa_air_l_rcc_emit_boxes(tail(bpnames), tail(bxnames), (tail(ptys) if pairp(ptys) else None), st)

# Convert call arguments to a callee's representations: `h.f64.unbox` each raw-`f64` position. Returns
# `(arg-operands . st)`.
def xa_air_l_rcc_conv_args(vnames, ptys, st, acc):
    if (vnames is None):
        return cons(reverse(acc), st)
    elif (pairp(ptys) and al_equal(head(ptys), "f64")):
        r = xa_air_l_emit1("ua", "f64", "h.f64.unbox", [[sym("var"), head(vnames)]], st)
        return xa_air_l_rcc_conv_args(tail(vnames), tail(ptys), tail(r), cons([sym("var"), head(r)], acc))
    else:
        return xa_air_l_rcc_conv_args(tail(vnames), (tail(ptys) if pairp(ptys) else None), st, cons([sym("var"), head(vnames)], acc))

# Return representation of the function being lowered ("f64" for a raw `f64` return, else "val").
def xa_air_l_rcc_cur_rty(st):
    rcc = xa_air_l_rcc_of(xa_air_l_st_fn(st), xa_air_l_st_fnsigs(st))
    if (rcc is None):
        return "val"
    else:
        return tail(rcc)

# Populate reserved SSA parameter-name set using in-place `!map` without allocating an unused identity env map.
# local
# !unique: used: !map, -> !map
def xa_air_l_seed_param_used(params, used: dict[Any, Any]) -> dict[Any, Any]:
    if (params is None):
        return used
    else:
        return xa_air_l_seed_param_used(tail(params), map_put(used, head(head(params)), True))

# Lower one top-level function definition into a complete AIR-H function record, including parameter
# guards, body lowering, and block finalization.
def xa_air_l_lower_def(def_item, st):
    fname = nth(0, def_item)
    params = nth(1, def_item)
    retcnt = nth(2, def_item)
    caps = nth(3, def_item)
    body = nth(4, def_item)
    is_main = nth(5, def_item)
    pguards = nth(6, def_item)
    rguards = nth(7, def_item)
    raw_pnames = nth(9, def_item)
    dlen = xa_list_len(def_item)
    plen = xa_list_len(params)
    fbip_pnames = (nth(10, def_item) if (dlen > 10) else None)
    kst = (nth(11, def_item) if (dlen > 11) else None)
    if (plen > 1030):
        return cons(xa_air_err(("air-lower: Too many function parameters (max 1030) in " + fname)), st)
    elif (retcnt > 8):
        return cons(xa_air_err("values: more than 8 return values not supported"), st)
    else:
        rcc = xa_air_l_rcc_of(fname, xa_air_l_st_fnsigs(st))
        ptys = (None if (rcc is None) else head(rcc))
        raw_p = xa_air_l_rcc_any_f64_p(ptys)
        eparams = (xa_air_l_rcc_param_specs(params, ptys, None) if al_truthy(raw_p) else params)
        has_pguards = xa_air_l_has_nonnil_p(pguards)
        use_body0 = (
            has_pguards
            if al_truthy(has_pguards)
            else (raw_p if al_truthy(raw_p) else xa_air_l_params_have_facts_p(params))
        )
        self_tgt = ("body_0" if al_truthy(use_body0) else "entry")
        sqm = xa_air_l_st_fnsigs(st).get(0)
        sqh = (xa_sb_get_val(fname, sqm) if mapp(sqm) else None)
        sq = (None if al_eq(sqh, True) else (sqh if (not (sqh is None)) else xa_air_l_scan_setq_names(body)))
        root = xa_air_l_dual_root(fname, xa_air_l_st_fnsigs(st))
        s1 = xa_air_l_s1_plan(root, body, params, raw_pnames, ptys, sq, is_main)
        used0 = xa_air_l_seed_param_used(params, {})
        st0 = xa_air_l_st_reset_fn(
            st,
            fname,
            plen,
            retcnt,
            used0,
            caps,
            rguards,
            self_tgt,
            (pguards if al_truthy(has_pguards) else None)
        )
        st0b = xa_air_l_st_set_opts(st0, xa_air_l_st_pureclop(st0), is_main, sq, root)
        st0a = (xa_air_l_st_set_dbg(st0b, nth(13, def_item)) if (dlen > 13) else st0b)
        st_ent = xa_air_l_open_blk("entry", eparams, None, st0a)
        prep = (
            (
                lambda eu:
                    cons(nth(0, eu), nth(2, eu))
            )(xa_air_l_seed_param_env_mut(params, raw_pnames, {}, used0, st_ent))
            if (not al_truthy(use_body0))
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
                                                        lambda bxr:
                                                            (
                                                                lambda st2:
                                                                    (
                                                                        lambda bb:
                                                                            (
                                                                                lambda bspecs:
                                                                                    (
                                                                                        lambda st3:
                                                                                            (
                                                                                                lambda st4:
                                                                                                    cons(nth(0, bb), st4)
                                                                                            )((xa_air_l_rcc_emit_boxes(bpnames, head(bxr), ptys, st3) if al_truthy(raw_p) else st3))
                                                                                    )(xa_air_l_open_blk(
                                                                                            "body_0",
                                                                                            (
                                                                                                xa_air_l_rcc_param_specs(xa_air_l_rcc_bp_specs(bpnames, bspecs, None), ptys, None)
                                                                                                if al_truthy(raw_p)
                                                                                                else bspecs
                                                                                            ),
                                                                                            None,
                                                                                            nth(2, bb)
                                                                                        ))
                                                                            )(xa_air_l_copy_param_facts(nth(1, bb), params, None))
                                                                    )(xa_air_l_bind_body_params_mut(raw_pnames, head(bxr), {}, None, st2))
                                                            )(tail(bxr))
                                                    )((
                                                            xa_air_l_rcc_box_names(bpnames, ptys, tail(bvr), None)
                                                            if al_truthy(raw_p)
                                                            else cons(bpnames, tail(bvr))
                                                        ))
                                            )(head(bvr))
                                    )(xa_air_l_fresh_vals_loop("bp_", plen, st1, None))
                            )(xa_air_l_close_blk(
                                    xa_air_mk_term("jump", [[sym("blk-ref"), "body_0", xa_air_l_map_vars(gvars, None)]], None, None),
                                    tail(gr)
                                ))
                    )(head(gr))
            )(xa_air_l_emit_param_guards_loop(params, pguards, st_ent, None))
        )
        st_body = (
            tail(prep)
            if ((fbip_pnames is None) and (kst is None))
            else (
                lambda env0:
                    (
                        lambda rm:
                            (
                                lambda mm:
                                    (
                                        lambda km:
                                            (
                                                lambda um:
                                                    xa_air_l_st_set_fbip(tail(prep), [rm, mm, km, um, None, xa_air_l_nth_or_nil(fbip_pnames, 2)])
                                            )((None if (kst is None) else xa_air_l_uniq_param_map(kst, env0, {})))
                                    )((None if (kst is None) else xa_air_l_known_struct_map(kst, env0, {})))
                            )((
                                    None
                                    if (nth(1, fbip_pnames) is None)
                                    else xa_air_l_fbip_bind_map(nth(1, fbip_pnames), env0, {})
                                ))
                    )((
                            None
                            if (nth(0, fbip_pnames) is None)
                            else xa_air_l_fbip_bind_map(nth(0, fbip_pnames), env0, {})
                        ))
            )(head(prep))
        )
        res = xa_air_l_eval_seq(
            (body if (s1 is None) else head(s1)),
            head(prep),
            True,
            xa_air_l_retcnt_capacity(retcnt),
            None,
            (st_body if (s1 is None) else xa_air_l_st_set_self1(st_body, tail(s1)))
        )
        vres = head(res)
        st2 = tail(res)
        if al_eq(head(vres), sym("err")):
            return cons(xa_air_err(nth(1, vres)), st2)
        else:
            raw_blks = xa_air_l_s1_mark_hdr(reverse(xa_air_l_st_fblks(st2)), xa_air_l_st_self1(st2))
            bi = xa_air_l_build_blks_loop(raw_blks, 0, xa_air_l_st_loophdr(st2), self_tgt, None, {}, None, 0, {})
            rets = (
                ["f64"]
                if ((not (rcc is None)) and al_equal(tail(rcc), "f64"))
                else xa_air_l_n_vals(xa_air_l_retcnt_capacity(retcnt), None)
            )
            final_caps = (xa_air_l_st_rcaps(st2) if al_truthy(is_main) else caps)
            fn = xa_air_mk_fn(
                fname,
                eparams,
                rets,
                0,
                final_caps,
                xa_air_list_to_vec(nth(0, bi)),
                nth(1, bi),
                nth(2, bi),
                nth(3, bi),
                xa_dws_l_attach_locals(
                    st2,
                    xa_air_w13b_def_attrs(fname, xa_air_l_st_fnsigs(st), xa_air_l_def_fn_attrs(def_item, retcnt))
                )
            )
            return cons(xa_air_ok(fn), st2)

# Function attributes of a lowered definition: `var-results` for a callee-forwarded return arity, and `loop-opt`
# (plus `no-loop-vec` for a `'no-vec` mark, `acr-preempt` under preemptive ACR) when `-O2` marked field 14.
def xa_air_l_def_fn_attrs(def_item, retcnt):
    tag = (nth(14, def_item) if (xa_list_len(def_item) > 14) else None)
    fast = (pairp(tag) and al_eq(head(tag), sym("fp-contract-fast")))
    lo1 = (tail(tag) if al_truthy(fast) else tag)
    sz = (pairp(lo1) and al_eq(head(lo1), sym("size")))
    lo = (tail(lo1) if al_truthy(sz) else lo1)
    a0 = (["loop-opt", "no-loop-vec"] if al_eq(lo, sym("no-vec")) else (["loop-opt", "acr-preempt"] if al_eq(lo, sym("acr-preempt")) else (["loop-opt"] if (not (lo is None)) else None)))
    a1 = (cons("opt-size", a0) if al_truthy(sz) else a0)
    a = (cons("fp-contract-fast", a1) if al_truthy(fast) else a1)
    if (retcnt < 0):
        return cons("var-results", a)
    else:
        return a

# Lower all top-level module definitions in order, appending any lifted lambda functions and finalized
# module data entries.
def xa_air_l_lower_defs_loop(defs, st, acc):
    if (defs is None):
        lifted = reverse(xa_air_l_st_lifted(st))
        all_fns = xa_append_fast(reverse(acc), lifted)
        return xa_air_ok(cons(all_fns, reverse(xa_air_l_st_datarev(st))))
    else:
        r = xa_air_l_lower_def(head(defs), st)
        fres = head(r)
        st1 = tail(r)
        if al_truthy(xa_air_err_p(fres)):
            return fres
        else:
            return xa_air_l_lower_defs_loop(tail(defs), st1, cons(tail(fres), acc))

# True for the failure arm every synthesized parameter guard ends in.
def xa_air_l_s1_err_p(e):
    return al_equal(e, [sym("__xa_b_error"), "Runtime type error\n"])

# Push the initializer of each `(name init)` binding of a synthesized guard `let` onto worklist `stk`.
def xa_air_l_s1_push_binds(bs, stk):
    if (not pairp(bs)):
        return stk
    elif (pairp(head(bs)) and pairp(tail(head(bs)))):
        return xa_air_l_s1_push_binds(tail(bs), cons(nth(1, head(bs)), stk))
    else:
        return xa_air_l_s1_push_binds(tail(bs), stk)

# True when every call head in the guard expressions of worklist `stk` is a synthesized guard operator (a
# `xa-air-l-cmod-guard-reserved-names` entry other than `__xa_b_error`, or a unit record predicate `__xa_recg_*`), so the
# guards are pure tests of their operands that may be skipped for unchanged operands.
def xa_air_l_s1_pure_p(stk):
    if (stk is None):
        return True
    elif (not pairp(head(stk))):
        return xa_air_l_s1_pure_p(tail(stk))
    else:
        e = head(stk)
        hd = head(e)
        hn = (symbol_to_string(hd) if (symbolp(hd) and (not (hd is None))) else "")
        if (not al_truthy(xa_air_proper_list_p(e))):
            return None
        elif al_equal(hn, "quote"):
            return xa_air_l_s1_pure_p(tail(stk))
        elif al_equal(hn, "let"):
            if pairp(tail(e)):
                return xa_air_l_s1_pure_p(xa_air_l_s1_push_binds(nth(1, e), xa_append_fast(tail(tail(e)), tail(stk))))
            else:
                return None
        elif (al_equal(hn, "") or al_equal(hn, "__xa_b_error")):
            return None
        elif (al_truthy(xa_air_l_cmod_in_str_list_p(hn, xa_air_l_cmod_guard_reserved_names())) or
            ((al_len(hn) > 10) and al_equal(al_sub(hn, 0, 10), "__xa_recg_"))):
            return xa_air_l_s1_pure_p(xa_append_fast(tail(e), tail(stk)))
        else:
            return None

# True when symbol `sym` occurs anywhere in the trees of worklist `stk`.
def xa_air_l_s1_mentions_p(stk, sym_2):
    if (stk is None):
        return None
    elif al_eq(head(stk), sym_2):
        return True
    elif pairp(head(stk)):
        return xa_air_l_s1_mentions_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), sym_2)
    else:
        return xa_air_l_s1_mentions_p(tail(stk), sym_2)

# Peel the synthesized guard chain off a body form: `(guards-outermost-first . core)`.
def xa_air_l_s1_peel(e, acc):
    if (pairp(e) and
        al_truthy(xa_air_proper_list_p(e)) and
        al_num_eq(xa_list_len(e), 4) and
        al_eq(head(e), sym("if")) and
        al_truthy(xa_air_l_s1_err_p(nth(3, e)))):
        return xa_air_l_s1_peel(nth(2, e), cons(nth(1, e), acc))
    else:
        return cons(reverse(acc), e)

# Rewrap guards (innermost first) around `core` exactly as the parameter guard synthesis nests them.
def xa_air_l_s1_wrap(rgs, core):
    if (rgs is None):
        return core
    else:
        return xa_air_l_s1_wrap(tail(rgs), [sym("if"), head(rgs), core, [sym("__xa_b_error"), "Runtime type error\n"]])

# Per-parameter flags: the parameter's name occurs in some guard.
def xa_air_l_s1_mask(names, gs, acc):
    if (names is None):
        return reverse(acc)
    else:
        return xa_air_l_s1_mask(tail(names), gs, cons(xa_air_l_s1_mentions_p(gs, string_to_symbol(head(names))), acc))

# Elements of `xs` at the positions `mask` leaves unset (`xs` may be shorter: missing elements read as nil).
def xa_air_l_s1_pick(xs, mask, acc):
    if (mask is None):
        return reverse(acc)
    elif al_truthy(head(mask)):
        return xa_air_l_s1_pick((tail(xs) if pairp(xs) else None), tail(mask), acc)
    else:
        return xa_air_l_s1_pick((tail(xs) if pairp(xs) else None), tail(mask), cons((head(xs) if pairp(xs) else None), acc))

# Source names of a definition's parameters (the environment keys): the raw names when complete, else the SSA names.
def xa_air_l_s1_names(params, raw_pnames):
    if (pairp(raw_pnames) and al_num_eq(xa_list_len(raw_pnames), xa_list_len(params))):
        return raw_pnames
    else:
        return xa_air_l_s1_col(params, 0, None)

# Column `i` of a list of parameter specs `(name type facts)` (nil where absent).
def xa_air_l_s1_col(ps, i, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_air_l_s1_col(tail(ps), i, cons(xa_air_l_nth_or_nil(head(ps), i), acc))

# Self-tail guard-bypass plan of a definition, or nil: `(new-body . plan)`, where the new body is the guard chain around
# `(__xa_self_hdr core)` and the plan is `(self1 gmask names ptys pfacts label gvals used)` with the header label, the
# guarded SSA values and the use flag filled in during lowering. Needs a single-form guarded body that mentions the
# definition's name, pure guards, and no `__xa_setq` (no threaded mutable variables).
def xa_air_l_s1_plan(fname, body, params, raw_pnames, ptys, sq, is_main):
    if (al_truthy(is_main) or
        (not ((sq is None) or al_num_eq(al_len(sq), 0))) or
        (not pairp(body)) or
        (not (tail(body) is None))):
        return None
    else:
        pc = xa_air_l_s1_peel(head(body), None)
        gs = head(pc)
        names = xa_air_l_s1_names(params, raw_pnames)
        gmask = (None if (gs is None) else xa_air_l_s1_mask(names, gs, None))
        if ((gs is None) or
            (not al_truthy(xa_air_l_has_nonnil_p(gmask))) or
            (not al_truthy(xa_air_l_s1_pure_p(gs))) or
            (not al_truthy(xa_air_l_s1_mentions_p([tail(pc)], string_to_symbol(fname))))):
            return None
        else:
            return cons(
                [xa_air_l_s1_wrap(reverse(gs), [sym("__xa_self_hdr"), tail(pc)])],
                [sym("self1"), gmask, names, ptys, xa_air_l_s1_col(params, 2, None), None, None, None]
            )

# SSA values the environment binds to `names`, or `'bad` when one is unbound or a mutable cell.
def xa_air_l_s1_env_vals(names, env, acc):
    if (names is None):
        return reverse(acc)
    else:
        v = xa_sb_get_val(head(names), env)
        if stringp(v):
            return xa_air_l_s1_env_vals(tail(names), env, cons(v, acc))
        else:
            return sym("bad")

# `s1_*` block parameter specs: raw `f64` positions typed `f64`, the others `val` with the parameter's imported facts.
def xa_air_l_s1_specs(names, ptys, facts, acc):
    if (names is None):
        return reverse(acc)
    else:
        return xa_air_l_s1_specs(tail(names), (tail(ptys) if pairp(ptys) else None), (tail(facts) if pairp(facts) else None), cons(
            (
                [head(names), "f64", None]
                if (pairp(ptys) and al_equal(head(ptys), "f64"))
                else [head(names), "val", (head(facts) if pairp(facts) else None)]
            ),
            acc
        ))

# Carry the known-struct entries of SSA value `v` (`xa-air-l-known-struct-map`) onto `nv`.
def xa_air_l_s1_km_copy(v, nv, st):
    km = xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 2)
    hit = (None if (km is None) else xa_sb_get_val(v, km))
    return xa_vlin_sv_copy_vs(
        v,
        nv,
        xa_air_l_sacc_copy(
            v,
            nv,
            (st if (hit is None) else xa_air_l_st_set_fbip_at(st, 2, xa_sb_put(nv, hit, km)))
        )
    )

# Carry every ownership and known-struct fact of the unguarded parameters' incoming values onto the header's values:
# the header receives exactly the values `body_0` receives (the same calls feed both), so the facts hold there too.
def xa_air_l_s1_own_copy(names, olds, news, st):
    if ((names is None) or (olds is None) or (news is None)):
        return st
    else:
        return xa_air_l_s1_own_copy(tail(names), tail(olds), tail(news), xa_air_l_s1_km_copy(head(olds), head(news), xa_air_l_refine_own_copy(head(names), head(olds), head(news), st)))

# Environment with each name rebound to its new SSA value.
def xa_air_l_s1_rebind(names, news, env):
    if ((names is None) or (news is None)):
        return env
    else:
        return xa_air_l_s1_rebind(tail(names), tail(news), xa_sb_put(head(names), head(news), env))

# Lower the `(__xa_self_hdr core)` marker: jump to a fresh `s1_*` header taking the unguarded parameters (raw `f64` ones
# unboxed, as `body_0` takes them), rebind those, record the guarded parameters' SSA values in the plan, and lower `core`
# in tail position there. Without an installed plan, outside a constant-stack tail position, or for a second marker,
# `core` lowers in place.
def xa_air_l_s1_open(x, env, in_tail, want_mv, kstk, st):
    plan = xa_air_l_st_self1(st)
    vals = (sym("bad") if (plan is None) else xa_air_l_s1_env_vals(nth(2, plan), env, None))
    if (al_eq(vals, sym("bad")) or
        (not al_truthy(in_tail)) or
        (xa_air_l_st_adepth(st) > 0) or
        (not (xa_air_l_st_cstack(st) is None)) or
        (not (nth(5, plan) is None))):
        return xa_air_l_eval(x, env, in_tail, want_mv, kstk, st)
    else:
        gm = nth(1, plan)
        ngv = xa_air_l_s1_pick(vals, gm, None)
        ngt = xa_air_l_s1_pick(nth(3, plan), gm, None)
        ngn = xa_air_l_s1_pick(nth(2, plan), gm, None)
        cr = xa_air_l_rcc_conv_args(ngv, ngt, st, None)
        br = xa_air_l_fresh_blk("s1_", tail(cr))
        st1 = xa_air_l_close_blk(
            xa_air_mk_term("jump", [[sym("blk-ref"), head(br), head(cr)]], None, None),
            tail(br)
        )
        pr = xa_air_l_fresh_vals_loop("s1p_", xa_list_len(ngv), st1, None)
        bxr = xa_air_l_rcc_box_names(head(pr), ngt, tail(pr), None)
        st2 = xa_air_l_open_blk(
            head(br),
            xa_air_l_s1_specs(head(pr), ngt, xa_air_l_s1_pick(nth(4, plan), gm, None), None),
            None,
            tail(bxr)
        )
        st3 = xa_air_l_s1_own_copy(ngn, ngv, head(bxr), xa_air_l_rcc_emit_boxes(head(pr), head(bxr), ngt, st2))
        gvals = xa_air_l_s1_pick_set(vals, gm, None)
        return xa_air_l_eval(x, xa_air_l_s1_rebind(ngn, head(bxr), env), in_tail, want_mv, kstk, xa_air_l_st_set_self1(
            st3,
            [sym("self1"), gm, nth(2, plan), nth(3, plan), nth(4, plan), head(br), gvals, None]
        ))

# Elements of `xs` at the positions `mask` sets, nil at the others.
def xa_air_l_s1_pick_set(xs, mask, acc):
    if (mask is None):
        return reverse(acc)
    else:
        return xa_air_l_s1_pick_set((tail(xs) if pairp(xs) else None), tail(mask), cons((head(xs) if (al_truthy(head(mask)) and pairp(xs)) else None), acc))

# True when the argument SSA names `vnames` repeat the recorded guarded values at every guarded position.
def xa_air_l_s1_verbatim_p(vnames, gvals, mask):
    if (mask is None):
        return True
    elif (not pairp(vnames)):
        return None
    elif (al_truthy(head(mask)) and
        (not (stringp(head(vnames)) and al_equal(head(vnames), head(gvals))))):
        return None
    else:
        return xa_air_l_s1_verbatim_p(tail(vnames), (tail(gvals) if pairp(gvals) else None), tail(mask))

# Close a self tail call: a jump to the plan's `s1_*` header with only the unguarded (converted) arguments when every
# guarded argument is the value that passed the guards, else the ordinary back edge to `self-tgt` with all arguments.
def xa_air_l_s1_self_jump(vnames, cvargs, self_tgt, st):
    plan = xa_air_l_st_self1(st)
    if ((not (plan is None)) and
        stringp(nth(5, plan)) and
        al_truthy(xa_air_l_s1_verbatim_p(vnames, nth(6, plan), nth(1, plan)))):
        return xa_air_l_close_blk(
            xa_air_mk_term(
                "jump",
                [[sym("blk-ref"), nth(5, plan), xa_air_l_s1_pick(cvargs, nth(1, plan), None)]],
                None,
                None
            ),
            xa_air_l_st_set_self1(st, xa_append_fast(xa_air_l_cw_first_n(plan, 7, None), [True]))
        )
    else:
        return xa_air_l_close_blk(
            xa_air_mk_term("jump", [[sym("blk-ref"), self_tgt, cvargs]], None, None),
            xa_air_l_st_set_loophdr(st)
        )

# Raw blocks with `loop-header` added to the plan's `s1_*` header once some self tail call jumped to it.
def xa_air_l_s1_mark_hdr(raw_blks, plan):
    if ((plan is None) or (not al_truthy(nth(7, plan)))):
        return raw_blks
    else:
        return xa_air_l_s1_mark_loop(raw_blks, nth(5, plan), None)

# Worker of `xa-air-l-s1-mark-hdr` over raw `(name params insts term attrs)` blocks.
def xa_air_l_s1_mark_loop(bs, nm, acc):
    if (bs is None):
        return reverse(acc)
    else:
        b = head(bs)
        return xa_air_l_s1_mark_loop(tail(bs), nm, cons(
            (
                [nth(0, b), nth(1, b), nth(2, b), nth(3, b), cons("loop-header", nth(4, b))]
                if al_equal(nth(0, b), nm)
                else b
            ),
            acc
        ))

# Accumulate the local effect bitmask of one AIR op/terminator (including non-tail call trap bit 32 and
# self-recursion divergence bit 64) and record intra-module callees.
# Read the effect attribute once: `call.rt`/`tailcall.rt` honor an explicit override only when
# `priv-p` is true, matching `xa-air-v-check-op-caps-eff`.
def xa_air_l_op_local_eff(op, args, attrs, fn_name, fn_map, priv_p, acc_eff, callees):
    opstr = str(op)
    info = xa_air_op_info(op)
    op_eff = xa_air_v_op_eff(info)
    ae = (cons(None, 0) if (attrs is None) else xa_air_v_attr_eff_mask(attrs, 0, None))
    attr_eff = tail(ae)
    rg_attr = (None if (attrs is None) else xa_air_v_get_attr(attrs, "ret-guard"))
    rg_trap = (32 if ((not (rg_attr is None)) and (not al_equal(tail(rg_attr), "any"))) else 0)
    if al_truthy(xa_air_v_call_op_p(opstr)):
        cname = xa_air_v_callee_name(args)
        is_nontail = (al_equal(opstr, "call") or al_equal(opstr, "call.u"))
        call_trap = ((32 if al_truthy(is_nontail) else 0) | rg_trap)
        rec_div = (64 if al_equal(cname, fn_name) else 0)
        ch = (None if (cname is None) else xa_sb_has_p(cname, fn_map))
        if (ch is None):
            return cons((((acc_eff | op_eff) | attr_eff) | call_trap), callees)
        else:
            return cons((((acc_eff | attr_eff) | call_trap) | rec_div), cons(cname, callees))
    elif (al_equal(opstr, "call.rt") or al_equal(opstr, "tailcall.rt")):
        call_trap = ((32 if al_equal(opstr, "call.rt") else 0) | rg_trap)
        use_eff = (attr_eff if (al_truthy(priv_p) and al_truthy(head(ae))) else (op_eff | attr_eff))
        return cons(((acc_eff | use_eff) | call_trap), callees)
    elif (al_equal(opstr, "call.clo") or al_equal(opstr, "h.mv.call")):
        return cons((((acc_eff | op_eff) | attr_eff) | 32), callees)
    else:
        return cons((((acc_eff | op_eff) | attr_eff) | rg_trap), callees)

# Scan a block's instruction vector to aggregate local effects and intra-module call targets.
def xa_air_l_scan_insts_eff(insts, i, n, fn_name, fn_map, priv_p, eff, callees):
    if (i >= n):
        return cons(eff, callees)
    else:
        ins = al_vec_ref(insts, i)
        r = xa_air_l_op_local_eff(xa_air_inst_op(ins), xa_air_inst_args(ins), xa_air_inst_attrs(ins), fn_name, fn_map, priv_p, eff, callees)
        return xa_air_l_scan_insts_eff(insts, al_wrap((i + 1)), n, fn_name, fn_map, priv_p, head(r), tail(r))

# Scan all blocks and terminators of a function to collect its local effect bitmask and intra-module callee list.
def xa_air_l_scan_blks_eff(blocks, b, nb, fn_name, fn_map, priv_p, eff, callees):
    if (b >= nb):
        return cons(eff, callees)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        r1 = xa_air_l_scan_insts_eff(insts, 0, al_len(insts), fn_name, fn_map, priv_p, eff, callees)
        term = xa_air_blk_term(blk)
        r2 = (
            r1
            if (term is None)
            else xa_air_l_op_local_eff(xa_air_term_op(term), xa_air_term_args(term), xa_air_term_attrs(term), fn_name, fn_map, priv_p, head(r1), tail(r1))
        )
        return xa_air_l_scan_blks_eff(blocks, al_wrap((b + 1)), nb, fn_name, fn_map, priv_p, head(r2), tail(r2))

# Extract successor block indices referenced by `blk-ref` and `sw-arm` operands of a block terminator.
def xa_air_l_term_succs(args, blkidx, acc):
    if (args is None):
        return acc
    else:
        a = head(args)
        tag = xa_air_v_op_tag(a)
        if al_eq(tag, sym("blk-ref")):
            b = xa_sb_get_val(xa_air_v_op_arg1(a), blkidx)
            return xa_air_l_term_succs(tail(args), blkidx, (acc if (b is None) else cons(b, acc)))
        elif al_eq(tag, sym("sw-arm")):
            bref = xa_air_v_op_arg2(a)
            if al_eq(xa_air_v_op_tag(bref), sym("blk-ref")):
                b = xa_sb_get_val(xa_air_v_op_arg1(bref), blkidx)
                return xa_air_l_term_succs(tail(args), blkidx, (acc if (b is None) else cons(b, acc)))
            else:
                return xa_air_l_term_succs(tail(args), blkidx, acc)
        else:
            return xa_air_l_term_succs(tail(args), blkidx, acc)

# Extract exceptional CFG successors from `h.catch.enter` instructions in a block.
# It is the only instruction that carries the catch-entry flag used by the opcode table.
def xa_air_l_catch_succs(insts, i, n, blkidx, acc):
    if (i >= n):
        return acc
    else:
        inst = al_vec_ref(insts, i)
        op = xa_air_inst_op(inst)
        if al_equal((op if stringp(op) else str(op)), "h.catch.enter"):
            args = xa_air_inst_args(inst)
            a0 = (head(args) if pairp(args) else None)
            b = (
                xa_sb_get_val(xa_air_v_op_arg1(a0), blkidx)
                if ((not (a0 is None)) and al_eq(xa_air_v_op_tag(a0), sym("blk-ref")))
                else None
            )
            return xa_air_l_catch_succs(insts, al_wrap((i + 1)), n, blkidx, (acc if (b is None) else cons(b, acc)))
        else:
            return xa_air_l_catch_succs(insts, al_wrap((i + 1)), n, blkidx, acc)

# Collect all CFG successor block indices of a block from both `h.catch.enter` handlers and its terminator.
def xa_air_l_blk_succs(blk, blkidx):
    insts = xa_air_blk_insts(blk)
    term = xa_air_blk_term(blk)
    acc0 = xa_air_l_catch_succs(insts, 0, al_len(insts), blkidx, None)
    if (term is None):
        return acc0
    else:
        return xa_air_l_term_succs(xa_air_term_args(term), blkidx, acc0)

# Iterative DFS over a function's CFG detecting any cycle/back-edge (which implies potential divergence).
def xa_air_l_has_back_edge_dfs(stk, vis, on_stk, blocks, blkidx):
    if (stk is None):
        return None
    else:
        top = head(stk)
        b = head(top)
        rem = tail(top)
        if (rem is None):
            return xa_air_l_has_back_edge_dfs(tail(stk), vis, map_del(on_stk, b), blocks, blkidx)
        else:
            s = head(rem)
            nstk = cons(cons(b, tail(rem)), tail(stk))
            if al_truthy(xa_sb_has_p(s, on_stk)):
                return True
            elif (xa_sb_has_p(s, vis) is None):
                return xa_air_l_has_back_edge_dfs(cons(cons(s, xa_air_l_blk_succs(al_vec_ref(blocks, s), blkidx)), nstk), xa_sb_put(s, True, vis), xa_sb_put(s, True, on_stk), blocks, blkidx)
            else:
                return xa_air_l_has_back_edge_dfs(nstk, vis, on_stk, blocks, blkidx)

# Test whether a function's CFG reachable from block 0 contains a loop back-edge.
def xa_air_l_has_back_edge_fast_p(blocks, blkidx):
    s0 = xa_air_l_blk_succs(blocks[0], blkidx)
    if (s0 is None):
        return None
    else:
        return xa_air_l_has_back_edge_dfs([cons(0, s0)], xa_sb_put(0, True, {}), xa_sb_put(0, True, {}), blocks, blkidx)

# Compute `(fn-name local-eff callees)` for one AIR function, adding divergence bit 64 when its CFG has
# a back-edge.
def xa_air_l_fn_local_info(fn, fn_map, priv_p):
    fname = xa_air_fn_name(fn)
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    blkidx = xa_air_fn_blkidx(fn)
    r = xa_air_l_scan_blks_eff(blocks, 0, nb, fname, fn_map, priv_p, 0, None)
    leff0 = head(r)
    loop_div = (0 if ((nb <= 0) or (not al_num_eq((leff0 & 64), 0))) else (64 if al_truthy(xa_air_l_has_back_edge_fast_p(blocks, blkidx)) else 0))
    return [fname, (leff0 | loop_div), tail(r)]

# Index all AIR functions in a module by name for intra-module call lookup during effect analysis.
def xa_air_l_build_fn_map(fns, m):
    if (fns is None):
        return m
    else:
        fn = head(fns)
        return xa_air_l_build_fn_map(tail(fns), xa_sb_put(xa_air_fn_name(fn), fn, m))

# Compute local effect masks and callee lists for every function in the module.
def xa_air_l_collect_local_infos(fns, fn_map, priv_p, info_acc):
    if (fns is None):
        return reverse(info_acc)
    else:
        return xa_air_l_collect_local_infos(tail(fns), fn_map, priv_p, cons(xa_air_l_fn_local_info(head(fns), fn_map, priv_p), info_acc))

# Split per-function local info records into separate `name -> local-eff` and call-graph adjacency maps.
def xa_air_l_build_leff_adj(infos, leff_m, adj_m):
    if (infos is None):
        return cons(leff_m, adj_m)
    else:
        info = head(infos)
        return xa_air_l_build_leff_adj(tail(infos), xa_sb_put(nth(0, info), nth(1, info), leff_m), xa_sb_put(nth(0, info), nth(2, info), adj_m))

# Linear membership test for a string in a callee list (used to detect direct self-recursion cycles).
def xa_air_l_has_str_p(xs: XaAirLStrList, target: str) -> bool:
    if (xs is None):
        return None
    elif al_equal(head(xs), target):
        return True
    else:
        return xa_air_l_has_str_p(tail(xs), target)

# Pop nodes off Tarjan's SCC stack down to the component root and remove them from the on-stack set.
def xa_air_l_tarjan_pop_scc(scc_stk: XaAirLStrList, on_scc: XaAirLStrSet, root: str, scc_acc: XaAirLStrList) -> list[Any]:
    if (scc_stk is None):
        return [scc_acc, None, on_scc]
    else:
        x = head(scc_stk)
        rem_stk = tail(scc_stk)
        on1 = map_del(on_scc, x)
        acc1 = cons(x, scc_acc)
        if al_equal(x, root):
            return [acc1, rem_stk, on1]
        else:
            return xa_air_l_tarjan_pop_scc(rem_stk, on1, root, acc1)

# Bitwise-OR the already-solved effect summaries of all outgoing callees from a node in an SCC.
def xa_air_l_scc_callees_eff(callees: XaAirLStrList, eff_m: XaAirLEffMap, acc: int) -> int:
    if (callees is None):
        return acc
    else:
        e = xa_sb_get_val(head(callees), eff_m)
        return xa_air_l_scc_callees_eff(tail(callees), eff_m, (acc if (e is None) else (acc | e)))

# Compute the combined effect bitmask for an entire strongly connected component from its local effects
# and outgoing callee summaries.
def xa_air_l_scc_compute_eff(nodes, leff_m, adj_m, eff_m, acc):
    if (nodes is None):
        return acc
    else:
        u = head(nodes)
        le = xa_sb_get_val(u, leff_m)
        ah = xa_sb_get(u, adj_m)
        acc1 = (acc if (le is None) else (acc | le))
        acc2 = (acc1 if (ah is None) else xa_air_l_scc_callees_eff(tail(ah), eff_m, acc1))
        return xa_air_l_scc_compute_eff(tail(nodes), leff_m, adj_m, eff_m, acc2)

# Record the solved SCC effect summary for every function belonging to the component.
def xa_air_l_scc_store_eff(nodes, scc_eff, eff_m):
    if (nodes is None):
        return eff_m
    else:
        return xa_air_l_scc_store_eff(tail(nodes), scc_eff, xa_sb_put(head(nodes), scc_eff, eff_m))

# Iterative Tarjan's SCC traversal over the call graph, solving effect summaries bottom-up and marking
# cyclic SCCs with divergence bit 64.
def xa_air_l_tarjan_dfs(dfs_stk, leff_m, adj_m, idx_m, low_m, next_idx, scc_stk, on_scc, eff_m):
    if (dfs_stk is None):
        return [idx_m, low_m, next_idx, scc_stk, on_scc, eff_m]
    else:
        top = head(dfs_stk)
        u = nth(0, top)
        rem = nth(1, top)
        if pairp(rem):
            v = head(rem)
            dfs1 = cons([u, tail(rem)], tail(dfs_stk))
            v_idx = xa_sb_get_val(v, idx_m)
            if (v_idx is None):
                ah = xa_sb_get(v, adj_m)
                vc = (None if (ah is None) else tail(ah))
                return xa_air_l_tarjan_dfs(cons([v, vc], dfs1), leff_m, adj_m, xa_sb_put(v, next_idx, idx_m), xa_sb_put(v, next_idx, low_m), al_wrap((next_idx + 1)), cons(v, scc_stk), xa_sb_put(v, True, on_scc), eff_m)
            elif al_truthy(xa_sb_has_p(v, on_scc)):
                u_low = xa_sb_get_val(u, low_m)
                low1 = (xa_sb_put(u, v_idx, low_m) if (v_idx < u_low) else low_m)
                return xa_air_l_tarjan_dfs(dfs1, leff_m, adj_m, idx_m, low1, next_idx, scc_stk, on_scc, eff_m)
            else:
                return xa_air_l_tarjan_dfs(dfs1, leff_m, adj_m, idx_m, low_m, next_idx, scc_stk, on_scc, eff_m)
        else:
            rem_dfs = tail(dfs_stk)
            u_idx = xa_sb_get_val(u, idx_m)
            u_low = xa_sb_get_val(u, low_m)
            low1 = (
                (
                    lambda p:
                        (
                            lambda p_low:
                                (xa_sb_put(p, u_low, low_m) if (u_low < p_low) else low_m)
                        )(xa_sb_get_val(p, low_m))
                )(nth(0, head(rem_dfs)))
                if pairp(rem_dfs)
                else low_m
            )
            if (not al_num_eq(u_low, u_idx)):
                return xa_air_l_tarjan_dfs(rem_dfs, leff_m, adj_m, idx_m, low1, next_idx, scc_stk, on_scc, eff_m)
            else:
                pr = xa_air_l_tarjan_pop_scc(scc_stk, on_scc, u, None)
                nodes = nth(0, pr)
                scc_stk1 = nth(1, pr)
                on_scc1 = nth(2, pr)
                cyc_p = (
                    True
                    if pairp(tail(nodes))
                    else (
                        lambda ah:
                            (xa_air_l_has_str_p(tail(ah), u) if (not (ah is None)) else None)
                    )(xa_sb_get(u, adj_m))
                )
                base_eff = (64 if al_truthy(cyc_p) else 0)
                scc_eff = xa_air_l_scc_compute_eff(nodes, leff_m, adj_m, eff_m, base_eff)
                eff_m1 = xa_air_l_scc_store_eff(nodes, scc_eff, eff_m)
                return xa_air_l_tarjan_dfs(rem_dfs, leff_m, adj_m, idx_m, low1, next_idx, scc_stk1, on_scc1, eff_m1)

# Drive Tarjan's SCC effect propagation across all unvisited functions in the module.
def xa_air_l_tarjan_outer(infos, leff_m, adj_m, idx_m, low_m, next_idx, scc_stk, on_scc, eff_m):
    if (infos is None):
        return eff_m
    else:
        u = nth(0, head(infos))
        if al_truthy(xa_sb_has_p(u, idx_m)):
            return xa_air_l_tarjan_outer(tail(infos), leff_m, adj_m, idx_m, low_m, next_idx, scc_stk, on_scc, eff_m)
        else:
            ah = xa_sb_get(u, adj_m)
            uc = (None if (ah is None) else tail(ah))
            st = xa_air_l_tarjan_dfs([[u, uc]], leff_m, adj_m, xa_sb_put(u, next_idx, idx_m), xa_sb_put(u, next_idx, low_m), al_wrap((next_idx + 1)), cons(u, scc_stk), xa_sb_put(u, True, on_scc), eff_m)
            return xa_air_l_tarjan_outer(tail(infos), leff_m, adj_m, nth(0, st), nth(1, st), nth(2, st), nth(3, st), nth(4, st), nth(5, st))

# Rebuild each AIR function record with its converged interprocedural effect summary bitmask.
def xa_air_l_apply_effs(fns, eff_m, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        fname = xa_air_fn_name(fn)
        eff = xa_sb_get_val(fname, eff_m)
        nfn = xa_air_mk_fn(
            fname,
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            eff,
            xa_air_fn_caps(fn),
            xa_air_fn_blocks(fn),
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            xa_air_fn_attrs(fn)
        )
        return xa_air_l_apply_effs(tail(fns), eff_m, cons(nfn, acc))

# Run the call-graph SCC effect summary fixpoint pass with explicit privilege flag (`priv-p`).
def xa_air_l_fix_effects_opts(fns, priv_p):
    fns0 = (fns if al_truthy(priv_p) else xa_air_rt_r5_split_fns(fns))
    fn_map = xa_air_l_build_fn_map(fns0, {})
    infos = xa_air_l_collect_local_infos(fns0, fn_map, priv_p, None)
    maps = xa_air_l_build_leff_adj(infos, {}, {})
    eff_m = xa_air_l_tarjan_outer(infos, head(maps), tail(maps), {}, {}, 0, None, {}, {})
    return xa_air_l_apply_effs(fns0, eff_m, None)

# Run the call-graph SCC effect summary fixpoint pass (unprivileged default) and attach effect masks to all functions.
def xa_air_l_fix_effects(fns):
    return xa_air_l_fix_effects_opts(fns, None)

# Marshal one evaluated Alien `val` argument into its raw C-ABI AIR scalar for `call.ext`.
def xa_air_l_ext_marshal_one(v, ty, st):
    if al_equal(ty, "i64"):
        return xa_air_l_emit1("fa", "i64", "call.rt", [[sym("imm-sym"), "rt_ffi_val_to_i64"], [sym("var"), v]], st)
    elif (al_equal(ty, "u64") or al_equal(ty, "c-ptr")):
        return xa_air_l_emit1("fa", "i64", "call.rt", [[sym("imm-sym"), "rt_ffi_val_to_u64"], [sym("var"), v]], st)
    elif al_equal(ty, "i32"):
        return xa_air_l_emit1("fa", "i64", "call.rt", [[sym("imm-sym"), "rt_ffi_val_to_i32"], [sym("var"), v]], st)
    elif al_equal(ty, "u32"):
        return xa_air_l_emit1("fa", "i64", "call.rt", [[sym("imm-sym"), "rt_ffi_val_to_u32"], [sym("var"), v]], st)
    elif al_equal(ty, "f64"):
        return xa_air_l_emit1("fa", "f64", "call.rt", [[sym("imm-sym"), "rt_ffi_val_to_f64"], [sym("var"), v]], st)
    elif al_equal(ty, "f32"):
        return xa_air_l_emit1("fa", "f32", "call.rt", [[sym("imm-sym"), "rt_ffi_val_to_f32"], [sym("var"), v]], st)
    elif al_equal(ty, "bool"):
        return xa_air_l_emit1(
            "fa",
            "i64",
            "call.rt",
            [[sym("imm-sym"), "rt_ffi_val_to_bool"], [sym("var"), v]],
            st
        )
    elif al_equal(ty, "c-str"):
        return xa_air_l_emit1(
            "fa",
            "i64",
            "call.rt",
            [[sym("imm-sym"), "rt_ffi_val_to_cstr_buf"], [sym("var"), v]],
            st
        )
    elif al_truthy(xa_ffi_c_fn_ty_p(ty)):
        return xa_air_l_emit1("fa", "i64", "call.rt", [[sym("imm-sym"), "rt_ffi_val_to_u64"], [sym("var"), v]], st)
    else:
        return xa_air_l_emit1("fa", "i64", "call.rt", [[sym("imm-sym"), "rt_ffi_val_to_i64"], [sym("var"), v]], st)

# Lower a canonical `(__xa_ffi_cb "afn" "names" "sig")` form, behind the Tier-1 gate, to the address of its static C-ABI
# trampoline label (`l.sym.addr`, privileged) boxed as a `c-ptr` value; the label comes from the module callback table.
def xa_air_l_lower_ffi_cb(expr, in_tail, want_mv, kstk, st):
    if (not al_truthy(xa_ffi_cb_canon_p(expr))):
        return xa_air_l_cont([sym("err"), "air-lower: malformed internal ffi-callback form"], kstk, st)
    else:
        cb = xa_ffi_cb_decode(expr)
        lbl = xa_air_l_st_datatbl(st).get(("CB:" + xa_ffi_cb_sig_key(nth(1, cb), nth(2, cb), nth(3, cb))))
        if (not stringp(lbl)):
            return xa_air_l_cont([sym("err"), ("air-lower: ffi-callback trampoline label not registered for " + nth(1, cb))], kstk, st)
        else:
            st0 = xa_air_l_emit_ffi_sb_gate(xa_air_l_st_add_cap(st, 512))
            ra = xa_air_l_emit1_attrs("cba", "i64", "l.sym.addr", [[sym("imm-sym"), lbl]], [["cap", "ffi"]], st0)
            rv = xa_air_l_emit1(
                "cbv",
                "val",
                "call.rt",
                [[sym("imm-sym"), "rt_ffi_u64_to_val"], [sym("var"), head(ra)]],
                tail(ra)
            )
            return xa_air_l_return([sym("ok"), head(rv)], in_tail, want_mv, kstk, tail(rv))

# Seed a lowering data table with `"CB:<sig-key>" -> "__alien_cb_<N>_<fn>"` entries from a callback key map.
def xa_air_l_seed_cb_tbl(ks, cb_map, tbl):
    if (ks is None):
        return tbl
    else:
        return xa_air_l_seed_cb_tbl(tail(ks), cb_map, map_put(tbl, ("CB:" + head(ks)), cb_map.get(head(ks))))

# Build the initial lowering data table holding the module's callback labels (empty map when there are none).
def xa_air_l_cb_data_tbl(cb_map):
    if ((cb_map is None) or al_num_eq(al_len(cb_map), 0)):
        return {}
    else:
        return xa_air_l_seed_cb_tbl(map_keys(cb_map), cb_map, {})

# Tail-recursively marshal all evaluated Alien arguments of an `extern-c` call into raw AIR operands, counting `c-str` args.
def xa_air_l_ext_marshal_args(vnames, params, acc, cstr_cnt, st):
    if ((vnames is None) or (params is None)):
        return [reverse(acc), cstr_cnt, st]
    else:
        ty = tail(head(params))
        r = xa_air_l_ext_marshal_one(head(vnames), ty, st)
        nc = (al_wrap((cstr_cnt + 1)) if al_equal(ty, "c-str") else cstr_cnt)
        return xa_air_l_ext_marshal_args(tail(vnames), tail(params), cons([sym("var"), head(r)], acc), nc, tail(r))

# Emit the `call.ext` instruction with raw return type matching `rty` (or 0 dsts for `"void"`).
def xa_air_l_ext_emit_call(rty, cargs, attrs, st):
    if al_equal(rty, "void"):
        return cons(None, xa_air_l_emit_inst(xa_air_mk_inst(None, "call.ext", cargs, None, None, attrs), st))
    elif al_equal(rty, "f64"):
        return xa_air_l_emit1_attrs("er", "f64", "call.ext", cargs, attrs, st)
    elif al_equal(rty, "f32"):
        return xa_air_l_emit1_attrs("er", "f32", "call.ext", cargs, attrs, st)
    else:
        return xa_air_l_emit1_attrs("er", "i64", "call.ext", cargs, attrs, st)

# Emit `cnt` calls to `rt_ffi_cleanup_pop_one` to unwind temporary `c-str` argument buffers after `call.ext`.
def xa_air_l_ext_emit_cleanups(cnt, st):
    if (cnt <= 0):
        return st
    else:
        return xa_air_l_ext_emit_cleanups(al_wrap((cnt - 1)), xa_air_l_emit_0("call.rt", [[sym("imm-sym"), "rt_ffi_cleanup_pop_one"]], st))

# Unmarshal the raw C-ABI return value of `call.ext` back into a tagged Alien `val` (a C `bool` keeps only its
# ABI-defined low byte, so garbage above bit 7 in x0/rax never reads as true).
def xa_air_l_ext_unmarshal_ret(rty, raw_v, st):
    if al_equal(rty, "void"):
        return xa_air_l_emit_nil(st)
    elif al_equal(rty, "i64"):
        return xa_air_l_emit1(
            "rv",
            "val",
            "call.rt",
            [[sym("imm-sym"), "rt_ffi_i64_to_val"], [sym("var"), raw_v]],
            st
        )
    elif (al_equal(rty, "u64") or al_equal(rty, "c-ptr")):
        return xa_air_l_emit1(
            "rv",
            "val",
            "call.rt",
            [[sym("imm-sym"), "rt_ffi_u64_to_val"], [sym("var"), raw_v]],
            st
        )
    elif al_equal(rty, "i32"):
        r1 = xa_air_l_emit1("s1", "i64", "l.shl", [[sym("var"), raw_v], [sym("imm-i"), 32]], st)
        r2 = xa_air_l_emit1("s2", "i64", "l.sar", [[sym("var"), head(r1)], [sym("imm-i"), 32]], tail(r1))
        return xa_air_l_emit1(
            "rv",
            "val",
            "call.rt",
            [[sym("imm-sym"), "rt_ffi_i64_to_val"], [sym("var"), head(r2)]],
            tail(r2)
        )
    elif al_equal(rty, "u32"):
        r1 = xa_air_l_emit1("u1", "i64", "l.and", [[sym("var"), raw_v], [sym("imm-i"), 4294967295]], st)
        return xa_air_l_emit1(
            "rv",
            "val",
            "call.rt",
            [[sym("imm-sym"), "rt_ffi_u64_to_val"], [sym("var"), head(r1)]],
            tail(r1)
        )
    elif al_equal(rty, "f64"):
        return xa_air_l_emit1(
            "rv",
            "val",
            "call.rt",
            [[sym("imm-sym"), "rt_ffi_box_f64"], [sym("var"), raw_v]],
            st
        )
    elif al_equal(rty, "f32"):
        r1 = xa_air_l_emit1("fd", "f64", "l.cvt.f64.f32", [[sym("var"), raw_v]], st)
        return xa_air_l_emit1(
            "rv",
            "val",
            "call.rt",
            [[sym("imm-sym"), "rt_ffi_box_f64"], [sym("var"), head(r1)]],
            tail(r1)
        )
    elif al_equal(rty, "bool"):
        r1 = xa_air_l_emit1("b8", "i64", "l.and", [[sym("var"), raw_v], [sym("imm-i"), 255]], st)
        return xa_air_l_emit1(
            "rv",
            "val",
            "call.rt",
            [[sym("imm-sym"), "rt_ffi_bool_to_val"], [sym("var"), head(r1)]],
            tail(r1)
        )
    else:
        return xa_air_l_emit_nil(st)

# Test whether any signature entry in `fn-sigs` represents an `(extern-c ...)` declaration.
def xa_air_l_has_extern_c_sigs_loop(ks, fn_sigs):
    if (ks is None):
        return None
    else:
        sig = xa_sb_get_val(head(ks), fn_sigs)
        if (pairp(sig) and (xa_list_len(sig) > 6) and al_eq(nth(6, sig), sym("extern-c"))):
            return True
        else:
            return xa_air_l_has_extern_c_sigs_loop(tail(ks), fn_sigs)

# Return true when `fn-sigs` contains at least one `(extern-c ...)` declaration.
def xa_air_l_has_extern_c_sigs_p(fn_sigs):
    if (fn_sigs is None):
        return None
    else:
        return xa_air_l_has_extern_c_sigs_loop(map_keys(fn_sigs), fn_sigs)

# Seed `fn-sigs` with `(extern-c ...)` declarations collected on `cmod`.
def xa_air_l_cmod_add_externs(exts, fn_sigs):
    if (exts is None):
        return fn_sigs
    else:
        d = head(exts)
        anm = xa_ffi_ext_alien_name(d)
        csym = xa_ffi_ext_c_sym(d)
        ps = xa_ffi_ext_params(d)
        rty = xa_ffi_ext_ret(d)
        return xa_air_l_cmod_add_externs(tail(exts), xa_sb_put(
            anm,
            [xa_ffi_list_len(ps), 1, 512, None, None, None, sym("extern-c"), csym, ps, rty],
            fn_sigs
        ))

# Lower a module's top-level S-expression forms into an AIR-H module, supporting custom entry name,
# pure-closure flag, and external function signatures.
def xa_air_lower_mod_forms_ext(mod_name, forms0, top_fn_name, pure_clo_verified, ext_sigs):
    mn = (lambda s: (s if stringp(s) else "module"))(xa_air_ident_str(mod_name))
    tfn = ("xa_main" if (top_fn_name is None) else (top_fn_name if (stringp(top_fn_name) and (al_len(top_fn_name) > 0)) else (lambda ts: (ts if stringp(ts) else "xa_main"))(xa_air_ident_str(top_fn_name))))
    if (not al_truthy(xa_air_proper_list_p(forms0))):
        return xa_air_err("air-lower: forms must be a proper list")
    else:
        forms = head(xa_ffi_cb_rewrite_body(forms0))
        cb_map = tail(xa_ffi_collect_callbacks_forms(forms))
        sr = xa_air_l_scan_top_loop(forms, ({} if (ext_sigs is None) else ext_sigs), None, None, tfn)
        if al_truthy(xa_air_err_p(sr)):
            return sr
        else:
            fn_sigs = nth(0, tail(sr))
            defs = nth(1, tail(sr))
            has_ext = al_or(xa_air_l_has_extern_c_sigs_p(fn_sigs), lambda: al_bool((al_len(cb_map) > 0)))
            st0 = xa_air_l_mk_st(fn_sigs, xa_air_l_cb_data_tbl(cb_map), None, 0)
            st0a = xa_air_l_st_set_opts(st0, pure_clo_verified, None, None, tfn)
            lr = xa_air_l_lower_defs_loop(defs, st0a, None)
            if al_truthy(xa_air_err_p(lr)):
                return lr
            else:
                fns0 = head(tail(lr))
                data = tail(tail(lr))
                fns = xa_air_l_fix_effects_opts(fns0, None)
                mattrs = ["target-independent"]
                return xa_air_ok(xa_air_mk_mod(mn, data, fns, mattrs))

# Internal wrapper forwarding module-form lowering with no external signatures.
def xa_air_l_lower_mod_forms_opts(mod_name, forms, top_fn_name, pure_clo_verified):
    return xa_air_lower_mod_forms_ext(mod_name, forms, top_fn_name, pure_clo_verified, None)

