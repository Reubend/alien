# [Alien pure view (python) | 250 fns, 0 structs | 0 effectful]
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

# True for a reserved record term name (`" rec:<shape>"`).
def xa_gtrec_name_p(nm):
    return ((string_eq_at(nm, 0, " rec:") if (al_len(nm) >= 6) else None) if stringp(nm) else None)

# True for a record term `("g" " rec:<shape>" args)`.
def xa_gtrec_term_p(t0):
    return (
        (
            (xa_gtrec_name_p(nth(1, t0)) if pairp(tail(t0)) else None)
            if al_equal(head(t0), "g")
            else None
        )
        if pairp(t0)
        else None
    )

# Mode leaf of a record built from an annotation (rigid: unknown keys are errors).
def xa_gtrec_rigid():
    return " rec-rigid"

# Mode leaf of a record inferred from a literal (growable by `put`).
def xa_gtrec_lit():
    return " rec-lit"

# Appends the `:<len>:<key>:<r|o>` segment of every sorted field to the shape string `acc`.
def xa_gtrec_shape_loop(fields, acc):
    if (fields is None):
        return acc
    else:
        k = head(head(fields))
        return xa_gtrec_shape_loop(tail(fields), (acc + (":" + (str(al_len(k)) + (":" + (k + xa_gtrec_req_tag(nth(1, head(fields)))))))))

# Shape tag of a field's requiredness: `:r` required, `:h` required only by `has` narrowing (still deletable),
# `:o` optional.
def xa_gtrec_req_tag(rq):
    if al_eq(rq, sym("has")):
        return ":h"
    elif al_truthy(rq):
        return ":r"
    else:
        return ":o"

# Injective shape name of a record: open flag, then each sorted key length-prefixed with its requiredness.
def xa_gtrec_shape(fields, open_p):
    return xa_gtrec_shape_loop(fields, (" rec:" + ("o" if al_truthy(open_p) else "c")))

# Field types of a field list, in order.
def xa_gtrec_field_types(fields, acc):
    if (fields is None):
        return reverse(acc)
    else:
        return xa_gtrec_field_types(tail(fields), cons(nth(2, head(fields)), acc))

# Builds a record term from sorted fields `((key req type) ...)`, the open flag, the row (nil when none) and
# the mode leaf. A row variable makes the record open.
def xa_gtrec_mk(fields, open_p, row, mode):
    return [
        "g",
        xa_gtrec_shape(fields, (open_p if al_truthy(open_p) else al_bool((not (row is None))))),
        xa_append_fast(xa_gtrec_field_types(fields, None), [(" rec-nil" if (row is None) else row), mode])
    ]

# Parses the `:<len>:<key>:<r|o>` segments of a shape name from index `i` into `((key req) ...)`.
def xa_gtrec_shape_fields(nm, i, acc):
    if (i >= al_len(nm)):
        return reverse(acc)
    else:
        j = string_find(nm, ":", (i + 1))
        kl = xa_parse_uint_str(al_sub(nm, (i + 1), j), 0, 0)
        k = al_sub(nm, (j + 1), (j + (1 + kl)))
        rq = al_at(nm, (j + (2 + kl)))
        return xa_gtrec_shape_fields(nm, (j + (3 + kl)), cons([k, (True if al_equal(rq, 114) else (sym("has") if al_equal(rq, 104) else None))], acc))

# Zips parsed `(key req)` pairs with their argument types into fields; returns `(fields . rest-args)`.
def xa_gtrec_zip(krs, args, acc):
    if (krs is None):
        return cons(reverse(acc), args)
    else:
        return xa_gtrec_zip(tail(krs), tail(args), cons([head(head(krs)), nth(1, head(krs)), head(args)], acc))

# Unflattened view `(fields open-p row mode)` of a record term (`row` nil when the slot holds `" rec-nil"`).
def xa_gtrec_view(t0):
    nm = nth(1, t0)
    z = xa_gtrec_zip(xa_gtrec_shape_fields(nm, 6, None), nth(2, t0), None)
    rest = tail(z)
    row = (head(rest) if pairp(rest) else None)
    mode = (nth(1, rest) if (pairp(rest) and pairp(tail(rest))) else xa_gtrec_rigid())
    return [head(z), al_equal(al_at(nm, 5), 111), (None if al_equal(row, " rec-nil") else row), mode]

# Display name of a row variable term for diagnostics.
def xa_gtrec_row_name(row):
    if (pairp(row) and al_equal(head(row), "tp")):
        return str(nth(1, row))
    else:
        return "r"

# Inserts field `f` into sorted fields `xs`, raising the row-label clash when the key is already present.
def xa_gtrec_merge_one(f, xs, pre, row):
    if (xs is None):
        return xa_rev_prepend(pre, [f])
    elif al_equal(head(f), head(head(xs))):
        raise RuntimeError(("Type error: row " + (xa_gtrec_row_name(row) + (" already lacks key " + head(f)))))
    elif al_truthy(xa_rec_str_lt(head(f), head(head(xs)))):
        return xa_rev_prepend(pre, cons(f, xs))
    else:
        return xa_gtrec_merge_one(f, tail(xs), cons(head(xs), pre), row)

# Merges the fields a bound row contributes into the outer fields (duplicate labels rejected).
def xa_gtrec_merge_fields(fields, extra, row):
    if (extra is None):
        return fields
    else:
        return xa_gtrec_merge_fields(xa_gtrec_merge_one(head(extra), fields, None, row), tail(extra), row)

# Flattening worker: follows bound rows, merging their fields, until an unbound row variable, a rigid row, an
# anonymous open tail (`any`), or the end of a closed record.
def xa_gtrec_flat_loop(fields, open_p, row, mode, subst, n):
    if (row is None):
        return [fields, open_p, None, mode]
    else:
        d = xa_gtyp_deref(row, subst)
        if (n > 64):
            raise RuntimeError("Type error: record row chain exceeds the type size budget")
        elif al_truthy(xa_gtrec_term_p(d)):
            v = xa_gtrec_view(d)
            return xa_gtrec_flat_loop(xa_gtrec_merge_fields(fields, nth(0, v), row), nth(1, v), nth(2, v), mode, subst, (n + 1))
        elif ((d is None) or stringp(d)):
            return [fields, True, None, mode]
        else:
            return [fields, True, d, mode]

# Flattened view `(fields open-p row mode)` of a record term under `subst`: bound rows are merged in, so `row` is
# nil (closed or anonymous open) or an unbound / rigid row variable.
def xa_gtrec_flat(t0, subst):
    v = xa_gtrec_view(t0)
    return xa_gtrec_flat_loop(nth(0, v), nth(1, v), nth(2, v), nth(3, v), subst, 0)

# Fields of a flattened view.
def xa_gtrec_f_fields(fv):
    return nth(0, fv)

# True when a flattened view is open (an anonymous tail or a row variable).
def xa_gtrec_f_open(fv):
    return al_or(nth(1, fv), lambda: al_bool((not (nth(2, fv) is None))))

# Row variable of a flattened view, or nil.
def xa_gtrec_f_row(fv):
    return nth(2, fv)

# True when a flattened view comes from an annotation (rigid mode).
def xa_gtrec_f_rigid_p(fv):
    return al_bool((not al_equal(nth(3, fv), " rec-lit")))

# Rebuilds a term from a flattened view.
def xa_gtrec_of_flat(fv):
    return xa_gtrec_mk(nth(0, fv), nth(1, fv), nth(2, fv), nth(3, fv))

# Normalizes a resolved record term (every row already substituted) into one flat term, so `xa-gtyp-resolve-eval`
# never leaves a record nested in another's row slot; any other term is returned unchanged.
def xa_gtrec_resolved_fix(t0):
    if (al_truthy(xa_gtrec_term_p(t0)) and al_truthy(xa_gtrec_term_p(nth(2, xa_gtrec_view(t0))))):
        return xa_gtrec_of_flat(xa_gtrec_flat(t0, None))
    else:
        return t0

# Fields with the entry of key `k` replaced (or inserted) by `(k req tp)`.
def xa_gtrec_field_put(fields, k, req, tp, pre):
    if (fields is None):
        return xa_rev_prepend(pre, [[k, req, tp]])
    elif al_equal(head(head(fields)), k):
        return xa_rev_prepend(pre, cons([k, req, tp], tail(fields)))
    elif al_truthy(xa_rec_str_lt(k, head(head(fields)))):
        return xa_rev_prepend(pre, cons([k, req, tp], fields))
    else:
        return xa_gtrec_field_put(tail(fields), k, req, tp, cons(head(fields), pre))

# Fields without key `k`.
def xa_gtrec_field_del(fields, k, acc):
    if (fields is None):
        return reverse(acc)
    elif al_equal(head(head(fields)), k):
        return xa_rev_prepend(acc, tail(fields))
    else:
        return xa_gtrec_field_del(tail(fields), k, cons(head(fields), acc))

# Row term of a raw row variable name: its binding in `tmap` (an instantiated variable at a call site, a skolem in
# its own body, `xa-gtyp-lr-get`), else a rigid `("tp" r)` when it is a declared type parameter, else nil (anonymous).
def xa_gtrec_raw_row(rv, tmap, st0):
    if (rv is None):
        return None
    else:
        hit = xa_gtyp_lr_get(rv, tmap)
        if (not (hit is None)):
            return tail(hit)
        elif al_truthy(xa_sb_has_p(rv, xa_sb_get_val(" ?all_tparams", st0))):
            return ["tp", rv]
        else:
            return None

# Starts evaluating a raw record annotation: parses it, then evaluates each field type through the raw
# evaluator's frame kind 11 (`xa-gtrec-raw-cont`), building `("g" " rec:<shape>" ...)` in rigid mode.
def xa_gtrec_raw_start(rawt, tmap, st0, kstk):
    pr = xa_rec_parse(rawt)
    fields = xa_rec_p_fields(pr)
    row = xa_gtrec_raw_row(xa_rec_p_row(pr), tmap, st0)
    open_p = xa_rec_p_open(pr)
    if (fields is None):
        return xa_gtyp_raw_cont(xa_gtrec_mk(None, open_p, row, xa_gtrec_rigid()), tmap, st0, kstk)
    else:
        return xa_gtyp_raw_eval(
            nth(2, head(fields)),
            tmap,
            st0,
            cons([11, fields, None, tail(fields), open_p, row], kstk)
        )

# Frame kind 11 of `xa-gtyp-raw-cont`: records the evaluated type of the current field and either evaluates the
# next field type or assembles the record term.
def xa_gtrec_raw_cont(val, tmap, st0, fr, rem):
    done = cons(val, nth(2, fr))
    todo = nth(3, fr)
    if (todo is None):
        return xa_gtyp_raw_cont(
            xa_gtrec_mk(xa_gtrec_zip_types(nth(1, fr), reverse(done), None), nth(4, fr), nth(5, fr), xa_gtrec_rigid()),
            tmap,
            st0,
            rem
        )
    else:
        return xa_gtyp_raw_eval(
            nth(2, head(todo)),
            tmap,
            st0,
            cons([11, nth(1, fr), done, tail(todo), nth(4, fr), nth(5, fr)], rem)
        )

# Pairs parsed raw fields `(key req rawT)` with their evaluated types.
def xa_gtrec_zip_types(fields, ts, acc):
    if (fields is None):
        return reverse(acc)
    else:
        return xa_gtrec_zip_types(tail(fields), tail(ts), cons([head(head(fields)), nth(1, head(fields)), head(ts)], acc))

# Generic term of a record mono code (`"rec:<canon>"`), for signatures the checker reads from the mono table.
def xa_gtrec_from_code(c):
    return xa_gtyp_raw_eval(xa_rec_code_tree(c), None, None, None)

# Walks two sorted field lists (actual `as`, expected `es`) into `(ok pairs extra-actual missing-expected)`;
# `ok` turns nil when an expected required key is only optional in the actual.
def xa_gtrec_cmp(as_, es, ok, pairs, extra, missing):
    if ((as_ is None) and (es is None)):
        return [ok, pairs, reverse(extra), reverse(missing)]
    elif ((es is None) or
        ((not (as_ is None)) and al_truthy(xa_rec_str_lt(head(head(as_)), head(head(es)))))):
        return xa_gtrec_cmp(tail(as_), es, ok, pairs, cons(head(as_), extra), missing)
    elif ((as_ is None) or al_truthy(xa_rec_str_lt(head(head(es)), head(head(as_))))):
        return xa_gtrec_cmp(as_, tail(es), ok, pairs, extra, cons(head(es), missing))
    else:
        a = head(as_)
        e = head(es)
        return xa_gtrec_cmp(tail(as_), tail(es), ((True if (nth(1, e) is None) else nth(1, a)) if al_truthy(ok) else None), cons(cons(nth(2, a), nth(2, e)), pairs), extra, missing)

# True when every field of `fs` is optional.
def xa_gtrec_all_opt_p(fs):
    if (fs is None):
        return True
    elif al_truthy(nth(1, head(fs))):
        return None
    else:
        return xa_gtrec_all_opt_p(tail(fs))

# True when unbound row variable `rv` occurs in the actual's field types or row.
def xa_gtrec_row_occurs_p(rv, fa, subst):
    return (
        (
            xa_gtyp_occurs_p(
                nth(1, rv),
                cons(
                    (" rec-nil" if (xa_gtrec_f_row(fa) is None) else xa_gtrec_f_row(fa)),
                    xa_gtrec_field_types(xa_gtrec_f_fields(fa), None)
                ),
                subst
            )
            if al_equal(head(rv), "uv")
            else None
        )
        if pairp(rv)
        else None
    )

# Record-against-record subtyping (Section 4.3): width rules for closed / open / row-polymorphic expected
# records, optional-key rules, row binding (a rigid row absorbs no label), then covariant field pairs. An extra
# actual field owing a negative effect claim is never forgotten: neither an anonymous `&open` tail nor a row
# variable (whose generic body may widen it to a map) may absorb it, so the tail of every open record owes none.
def xa_gtrec_unify_rr(fa, fe, rem, subst, n):
    c = xa_gtrec_cmp(xa_gtrec_f_fields(fa), xa_gtrec_f_fields(fe), True, None, None, None)
    extra = nth(2, c)
    missing = nth(3, c)
    a_open = xa_gtrec_f_open(fa)
    erow = xa_gtrec_f_row(fe)
    arow = xa_gtrec_f_row(fa)
    if (nth(0, c) is None):
        return cons(None, subst)
    elif (xa_gtrec_all_opt_p(missing) is None):
        return cons(None, subst)
    elif ((not (missing is None)) and al_truthy(a_open)):
        return cons(None, subst)
    elif ((xa_gtrec_f_open(fe) is None) and (al_truthy(a_open) or (not (extra is None)))):
        return cons(None, subst)
    elif al_truthy(xa_gtrec_neg_claim_p(extra, subst)):
        return cons(None, subst)
    elif (erow is None):
        return xa_gtyp_unify_loop_n(xa_obj_wasm_bs(nth(1, c), rem), subst, n)
    elif al_equal(head(erow), "uv"):
        if al_truthy(xa_gtrec_row_occurs_p(erow, fa, subst)):
            return cons(None, subst)
        else:
            return xa_gtyp_unify_loop_n(
                xa_obj_wasm_bs(nth(1, c), rem),
                xa_avl_put(xa_gtyp_uv_key(nth(1, erow)), xa_gtrec_mk(extra, nth(1, fa), arow, nth(3, fa)), subst),
                n
            )
    elif ((extra is None) and (not (arow is None)) and al_equal(xa_gtyp_deref(arow, subst), erow)):
        return xa_gtyp_unify_loop_n(xa_obj_wasm_bs(nth(1, c), rem), subst, n)
    else:
        return cons(None, subst)

# True when some field type of a record makes a NEGATIVE effect claim, which widening to a map would erase.
def xa_gtrec_neg_claim_p(fields, subst):
    if (fields is None):
        return None
    elif al_truthy(xa_gtyp_eff_claim_neg_p(nth(2, head(fields)), subst)):
        return True
    else:
        return xa_gtrec_neg_claim_p(tail(fields), subst)

# Common type of all field types when they are equal, closing heterogeneous closed records carrying typed `(pid M)`
# protocols to `(or ...)` so widening to `(map sym V)` cannot erase them, else nil (gradual `any`).
def xa_gtrec_common_type(fields, subst, acc):
    if (fields is None):
        return acc
    elif al_eq(acc, sym("none")):
        return xa_gtrec_common_type_close(fields, subst)
    else:
        return xa_gtrec_common_type_loop(fields, subst, acc)

# Pushes `(field-type . v)` for every field.
def xa_gtrec_push_to_one(fields, v, rem):
    if (fields is None):
        return rem
    else:
        return xa_gtrec_push_to_one(tail(fields), v, cons(cons(nth(2, head(fields)), v), rem))

# True when a type is unknown or an unbound unification variable.
def xa_gtrec_open_or_any_p(d):
    return (al_bool((d is None)) or (pairp(d) and al_equal(head(d), "uv")))

# Record actual against a non-record expected type: widening to bare `map` (and `any`), to `(map K V)` for closed
# records (`sym <: K`, fields `<: V`), to `(map any any)` only for open ones, never when a field makes a negative
# effect claim.
def xa_gtrec_unify_rm(t1, t2, rem, subst, n):
    fa = xa_gtrec_flat(t1, subst)
    fs = xa_gtrec_f_fields(fa)
    if al_truthy(xa_gtrec_neg_claim_p(fs, subst)):
        return cons(None, subst)
    elif al_equal(t2, "map"):
        return xa_gtyp_unify_loop_n(rem, subst, n)
    elif (pairp(t2) and
        (al_equal(head(t2), "g") or al_equal(head(t2), "m")) and
        al_equal(nth(1, t2), "map") and
        al_equal(xa_list_len(nth(2, t2)), 2)):
        dk = xa_gtyp_deref(nth(0, nth(2, t2)), subst)
        dv = xa_gtyp_deref(nth(1, nth(2, t2)), subst)
        if al_truthy(xa_gtrec_f_open(fa)):
            if (al_truthy(xa_gtrec_open_or_any_p(dk)) and al_truthy(xa_gtrec_open_or_any_p(dv))):
                return xa_gtyp_unify_loop_n(cons(cons(None, dk), cons(cons(None, dv), rem)), subst, n)
            else:
                return cons(None, subst)
        elif (pairp(dv) and al_equal(head(dv), "uv")):
            ct = xa_gtrec_common_type(fs, subst, sym("none"))
            return xa_gtyp_unify_loop_n(
                cons(cons("sym", dk), rem),
                xa_avl_put(xa_gtyp_uv_key(nth(1, dv)), (None if al_eq(ct, sym("none")) else ct), subst),
                n
            )
        else:
            return xa_gtyp_unify_loop_n(cons(cons("sym", dk), xa_gtrec_push_to_one(fs, dv, rem)), subst, n)
    else:
        return cons(None, subst)

# True for an empty inferred map builder `("m" "map" (uv uv))` (a fresh `(make-map)`), which is exactly the
# closed empty record.
def xa_gtrec_empty_builder_p(t1, subst):
    return (
        (
            (
                (
                    (
                        xa_gtrec_open_or_any_p(xa_gtyp_deref(nth(1, nth(2, t1)), subst))
                        if al_truthy(xa_gtrec_open_or_any_p(xa_gtyp_deref(nth(0, nth(2, t1)), subst)))
                        else None
                    )
                    if al_equal(xa_list_len(nth(2, t1)), 2)
                    else None
                )
                if al_equal(nth(1, t1), "map")
                else None
            )
            if al_equal(head(t1), "m")
            else None
        )
        if pairp(t1)
        else None
    )

# Non-record actual against an expected record nested inside a type: an empty builder is the closed empty record;
# anything else (a bare or typed map) proves no key and is rejected. A bare `map` is accepted only at a top-level
# guarded boundary (`xa-gtrec-map-boundary-p`, from `xa-gtyp-unify-one`).
def xa_gtrec_unify_mr(t1, t2, rem, subst, n):
    if al_truthy(xa_gtrec_empty_builder_p(t1, subst)):
        return xa_gtrec_unify_rr([None, None, None, " rec-lit"], xa_gtrec_flat(t2, subst), rem, subst, n)
    else:
        return cons(None, subst)

# Entry of `xa-gtyp-unify-loop-n` when either side is a record (`t1` actual, `t2` expected, both dereferenced).
def xa_gtrec_unify(t1, t2, rem, subst, n):
    if (al_truthy(xa_gtrec_term_p(t1)) and al_truthy(xa_gtrec_term_p(t2))):
        return xa_gtrec_unify_rr(xa_gtrec_flat(t1, subst), xa_gtrec_flat(t2, subst), rem, subst, n)
    elif al_truthy(xa_gtrec_term_p(t1)):
        return xa_gtrec_unify_rm(t1, t2, rem, subst, n)
    else:
        return xa_gtrec_unify_mr(t1, t2, rem, subst, n)

# Key-paired children of two record terms for the any-against-claim walk (`xa-gtyp-any-claim-push`): records of
# different shapes pair field types by key, never by position, and share their row slots.
def xa_gtrec_claim_pairs(a, b, rem):
    va = xa_gtrec_view(a)
    vb = xa_gtrec_view(b)
    c = xa_gtrec_cmp(nth(0, va), nth(0, vb), True, None, None, None)
    rows = (
        cons(cons(nth(2, va), nth(2, vb)), rem)
        if ((not (nth(2, va) is None)) and (not (nth(2, vb) is None)))
        else rem
    )
    return xa_obj_wasm_bs(nth(1, c), rows)

# Invariant (`(pid ...)`) equality of two records: same keys, requiredness and openness, identical row, field
# types compared pairwise; returns the extended worklist or `'fail`. The mode leaf is ignored, so a literal record
# meets the same declared record.
def xa_gtrec_inv_eq_push(a, b, subst, rem):
    fa = xa_gtrec_flat(a, subst)
    fb = xa_gtrec_flat(b, subst)
    c = xa_gtrec_cmp(xa_gtrec_f_fields(fa), xa_gtrec_f_fields(fb), True, None, None, None)
    ra = xa_gtrec_f_row(fa)
    rb = xa_gtrec_f_row(fb)
    if (al_truthy(nth(0, c)) and
        (nth(2, c) is None) and
        (nth(3, c) is None) and
        al_equal(xa_gtrec_f_open(fa), xa_gtrec_f_open(fb)) and
        al_truthy(xa_gtrec_req_eq_p(xa_gtrec_f_fields(fa), xa_gtrec_f_fields(fb))) and
        (al_equal(ra, rb) or
            (pairp(ra) and al_equal(head(ra), "uv")) or
            (pairp(rb) and al_equal(head(rb), "uv")))):
        return xa_obj_wasm_bs(nth(1, c), rem)
    else:
        return sym("fail")

# True when two key-equal sorted field lists agree on requiredness.
def xa_gtrec_req_eq_p(as_, bs):
    if ((as_ is None) or (bs is None)):
        return True
    elif (not al_equal(al_bool((nth(1, head(as_)) is None)), al_bool((nth(1, head(bs)) is None)))):
        return None
    else:
        return xa_gtrec_req_eq_p(tail(as_), tail(bs))

# Explicit-stack test that a type holds a record somewhere an unchecked value would forge it: a record with a
# named row (at any depth, even directly at a guarded boundary), or any record nested inside a container (whose
# shallow guard never checks elements, length-indexed vectors included) or returned by a function type (a `functionp`
# guard never checks results). `(? record)` at the top keeps the boundary guard and is allowed, and a `(pid M)` holds
# no message value (its senders are checked), so it is not a container here.
def xa_gtrec_cast_bad_loop(stk, subst, n):
    if ((stk is None) or (n > 4096)):
        return None
    else:
        t0 = xa_gtyp_deref(head(head(stk)), subst)
        inside = tail(head(stk))
        rem = tail(stk)
        if al_truthy(xa_gtrec_term_p(t0)):
            fv = xa_gtrec_flat(t0, subst)
            if (al_truthy(inside) or
                al_truthy(xa_gtrec_row_var_p(nth(2, xa_gtrec_view(t0)))) or
                (not (xa_gtrec_f_row(fv) is None))):
                return True
            else:
                return xa_gtrec_cast_bad_loop(xa_nt_gref_push_pol(xa_gtrec_field_types(xa_gtrec_f_fields(fv), None), None, rem), subst, (n + 1))
        elif (pairp(t0) and al_equal(head(t0), "?")):
            return xa_gtrec_cast_bad_loop(cons(cons(nth(1, t0), inside), rem), subst, (n + 1))
        elif (pairp(t0) and al_equal(head(t0), "g") and al_equal(nth(1, t0), "pid")):
            return xa_gtrec_cast_bad_loop(rem, subst, (n + 1))
        elif (pairp(t0) and al_equal(head(t0), "vn")):
            return xa_gtrec_cast_bad_loop(cons(cons(nth(2, t0), True), rem), subst, (n + 1))
        elif (pairp(t0) and al_equal(head(t0), "fn")):
            return xa_gtrec_cast_bad_loop(cons(cons(nth(2, t0), True), rem), subst, (n + 1))
        elif (pairp(t0) and (al_equal(head(t0), "g") or al_equal(head(t0), "m") or al_equal(head(t0), "h"))):
            return xa_gtrec_cast_bad_loop(xa_nt_gref_push_pol((xa_gtyp_het_elems(t0) if al_equal(head(t0), "h") else nth(2, t0)), True, rem), subst, (n + 1))
        elif (pairp(t0) and (al_equal(head(t0), "or") or al_equal(head(t0), "values"))):
            return xa_gtrec_cast_bad_loop(xa_nt_gref_push_pol(nth(1, t0), inside, rem), subst, (n + 1))
        else:
            return xa_gtrec_cast_bad_loop(rem, subst, (n + 1))

# True when a record's row slot holds a row variable term (instantiated or rigid), whatever it is bound to: the
# cast checks run after an unknown actual already bound open variables to `any`.
def xa_gtrec_row_var_p(row):
    return (pairp(row) and (al_equal(head(row), "uv") or al_equal(head(row), "tp")))

# True when no unknown value may be cast to `t2` even at a guarded boundary (a named row, or a record nested in
# a container); joined into `xa-gtyp-eff-cast-bad-p`.
def xa_gtrec_cast_bad_p(t2, subst):
    return xa_gtrec_cast_bad_loop([cons(t2, None)], subst, 0)

# True when a declared type holds a record at the top (directly, nullable, or as a union member), the binder
# positions that reject an implicit cast.
def xa_gtrec_top_rec_p(declt, subst):
    return xa_gtrec_top_any_p([declt], subst, sym("rec"), 0)

# Explicit-stack test that some member of the types in `stk`, looking through `?` and `or`, is a record (`what`
# `'rec`) or an unchecked map-like actual (`'unchecked`: unknown, bare `map`, or a typed/inferred map).
def xa_gtrec_top_any_p(stk, subst, what, n):
    if ((stk is None) or (n > 256)):
        return None
    else:
        d = xa_gtyp_deref(head(stk), subst)
        if (al_eq(what, sym("rec")) and al_truthy(xa_gtrec_term_p(d))):
            return True
        elif (al_eq(what, sym("unchecked")) and
            ((d is None) or
                al_equal(d, "map") or
                (pairp(d) and (al_equal(head(d), "g") or al_equal(head(d), "m")) and al_equal(nth(1, d), "map")))):
            return True
        elif (pairp(d) and al_equal(head(d), "?")):
            return xa_gtrec_top_any_p(cons(nth(1, d), tail(stk)), subst, what, (n + 1))
        elif al_truthy(xa_gtyp_or_p(d)):
            return xa_gtrec_top_any_p(xa_append_fast(nth(1, d), tail(stk)), subst, what, (n + 1))
        else:
            return xa_gtrec_top_any_p(tail(stk), subst, what, (n + 1))

# True when a bare `map` (or `(? map)`) actual meets a record (or `(? record)`) at a top-level guarded boundary
# (parameter, return or struct field): the runtime predicate checks it, so the gradual cast is allowed there.
def xa_gtrec_map_boundary_p(t1, t2, subst):
    d1 = xa_gtyp_deref(t1, subst)
    d2 = xa_gtyp_deref(t2, subst)
    return (
        (
            al_bool((xa_gtyp_eff_cast_bad_p(d2, subst) is None))
            if al_truthy(al_or(
                xa_gtrec_term_p(d2),
                lambda: (
                    (xa_gtrec_term_p(xa_gtyp_deref(nth(1, d2), subst)) if al_equal(head(d2), "?") else None)
                    if pairp(d2)
                    else None
                )
            ))
            else None
        )
        if (al_equal(d1, "map") or
            (pairp(d1) and al_equal(head(d1), "?") and al_equal(xa_gtyp_deref(nth(1, d1), subst), "map")))
        else None
    )

# True for an actual a record binder cannot accept without a runtime guard: unknown, a bare `map`, or a typed or
# inferred non-record map, also as a nullable or union member.
def xa_gtrec_uncheck_actual_p(cval, subst):
    return (
        True
        if (xa_gtyp_deref(cval, subst) is None)
        else xa_gtrec_top_any_p([cval], subst, sym("unchecked"), 0)
    )

# Rejects an implicit cast of an unchecked value into a record at an unguarded binder (`let`, `bind`, `setq`):
# only parameters, returns and struct fields carry the runtime guard a cast needs.
def xa_gtrec_chk_binder_cast(cval, declt, subst, what):
    if (al_truthy(xa_gtrec_top_rec_p(declt, subst)) and
        al_truthy(xa_gtrec_uncheck_actual_p(cval, subst))):
        raise RuntimeError(("Type error: cannot cast an untyped value into (record ...) at a " + (what + "; pass it through a typed function parameter")))
    else:
        return True

# Joins the fields of two closed records: union of keys, a key on one side only (or optional on either) optional,
# field types joined. Returns `(fields . dyn)`.
def xa_gtrec_join_closed(as_, bs, dyn, strict_p, acc):
    if ((as_ is None) and (bs is None)):
        return cons(reverse(acc), dyn)
    elif ((bs is None) or
        ((not (as_ is None)) and al_truthy(xa_rec_str_lt(head(head(as_)), head(head(bs)))))):
        return xa_gtrec_join_closed(tail(as_), bs, dyn, strict_p, cons([head(head(as_)), None, nth(2, head(as_))], acc))
    elif ((as_ is None) or al_truthy(xa_rec_str_lt(head(head(bs)), head(head(as_))))):
        return xa_gtrec_join_closed(as_, tail(bs), dyn, strict_p, cons([head(head(bs)), None, nth(2, head(bs))], acc))
    else:
        jr = xa_gtyp_join2_strict(nth(2, head(as_)), nth(2, head(bs)), dyn, strict_p)
        return xa_gtrec_join_closed(tail(as_), tail(bs), tail(jr), strict_p, cons(
            [
                head(head(as_)),
                (True if (al_truthy(nth(1, head(as_))) and al_truthy(nth(1, head(bs)))) else None),
                head(jr)
            ],
            acc
        ))

# Joins the common explicit keys of two records with an open side (keys on one side only drop into the open tail).
def xa_gtrec_join_common(as_, bs, dyn, strict_p, acc):
    if ((as_ is None) or (bs is None)):
        return cons(reverse(acc), dyn)
    elif al_truthy(xa_rec_str_lt(head(head(as_)), head(head(bs)))):
        return xa_gtrec_join_common(tail(as_), bs, dyn, strict_p, acc)
    elif al_truthy(xa_rec_str_lt(head(head(bs)), head(head(as_)))):
        return xa_gtrec_join_common(as_, tail(bs), dyn, strict_p, acc)
    else:
        jr = xa_gtyp_join2_strict(nth(2, head(as_)), nth(2, head(bs)), dyn, strict_p)
        return xa_gtrec_join_common(tail(as_), tail(bs), tail(jr), strict_p, cons(
            [
                head(head(as_)),
                (True if (al_truthy(nth(1, head(as_))) and al_truthy(nth(1, head(bs)))) else None),
                head(jr)
            ],
            acc
        ))

# Join of two records (Section 4.3): closed with closed over the union of keys; with an open side over the common
# keys, keeping a row only when both rows are the same variable and no key was dropped (a dropped key would let the
# shared row later claim it at another type). Mode is rigid iff both are rigid. Never fails.
def xa_gtrec_join_rr(d1, d2, dyn, strict_p):
    f1 = xa_gtrec_flat(d1, head(dyn))
    f2 = xa_gtrec_flat(d2, head(dyn))
    mode = (
        xa_gtrec_rigid()
        if (al_truthy(xa_gtrec_f_rigid_p(f1)) and al_truthy(xa_gtrec_f_rigid_p(f2)))
        else xa_gtrec_lit()
    )
    if ((xa_gtrec_f_open(f1) is None) and (xa_gtrec_f_open(f2) is None)):
        jr = xa_gtrec_join_closed(xa_gtrec_f_fields(f1), xa_gtrec_f_fields(f2), dyn, strict_p, None)
        return cons(xa_gtrec_mk(head(jr), None, None, mode), tail(jr))
    else:
        jr = xa_gtrec_join_common(xa_gtrec_f_fields(f1), xa_gtrec_f_fields(f2), dyn, strict_p, None)
        r1 = xa_gtrec_f_row(f1)
        nj = xa_list_len(head(jr))
        row = (
            r1
            if ((not (r1 is None)) and
                al_equal(r1, xa_gtrec_f_row(f2)) and
                al_equal(nj, xa_list_len(xa_gtrec_f_fields(f1))) and
                al_equal(nj, xa_list_len(xa_gtrec_f_fields(f2))))
            else None
        )
        return cons(xa_gtrec_mk(head(jr), True, row, mode), tail(jr))

# Join of a record with any other type: two records join structurally; a record with a map widens to bare `map`;
# with a closed union it joins into the union (as does a record whose fields make a negative effect claim, which
# widening would erase); anything else is gradual `any`, exactly as the map literal a record
# literal replaces joined before Wave-T15 (so `(if c 'streamed (map ':streamed t))` keeps compiling).
def xa_gtrec_join(d1, d2, dyn, strict_p):
    if (al_truthy(xa_gtrec_term_p(d1)) and al_truthy(xa_gtrec_term_p(d2))):
        return xa_gtrec_join_rr(d1, d2, dyn, strict_p)
    elif al_truthy(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(xa_gtrec_flat((d1 if al_truthy(xa_gtrec_term_p(d1)) else d2), head(dyn))), head(dyn))):
        return cons(xa_gtyp_mk_or_in([d1, d2], head(dyn)), dyn)
    elif (al_equal(d1, "map") or al_equal(d2, "map")):
        return cons("map", dyn)
    elif ((pairp(d1) and
            (al_equal(head(d1), "g") or al_equal(head(d1), "m")) and
            al_equal(nth(1, d1), "map")) or
        (pairp(d2) and
            (al_equal(head(d2), "g") or al_equal(head(d2), "m")) and
            al_equal(nth(1, d2), "map"))):
        return cons("map", dyn)
    elif (al_truthy(xa_gtyp_or_p(d1)) or al_truthy(xa_gtyp_or_p(d2))):
        return cons(xa_gtyp_mk_or_in([d1, d2], head(dyn)), dyn)
    else:
        return cons(None, dyn)

# Record operation a (builtin-resolved) call name denotes, or nil.
def xa_gtrec_op_name(hn):
    if al_truthy(xa_str_in(hn, "get", "map-get")):
        return "get"
    elif al_truthy(xa_str_in(hn, "get-or", "map-get-or")):
        return "get-or"
    elif al_truthy(xa_str_in(hn, "has", "map-has")):
        return "has"
    elif al_truthy(xa_str_in(hn, "put", "map-put")):
        return "put"
    elif al_truthy(xa_str_in(hn, "del", "map-del")):
        return "del"
    elif al_truthy(xa_str_in(hn, "len", "map-len")):
        return "len"
    elif al_equal(hn, "map-keys"):
        return "keys"
    elif al_equal(hn, "map-merge"):
        return "merge"
    else:
        return None

# Arity each record operation takes.
def xa_gtrec_op_arity(op):
    if al_truthy(xa_str_in(op, "get", "has", "del", "merge")):
        return 2
    elif al_truthy(xa_str_in(op, "get-or", "put")):
        return 3
    else:
        return 1

# Keyword name a key's type pins (`"sym::host"` -> `":host"`), else nil.
def xa_gtrec_key_lit(kt, subst):
    d = xa_gtyp_deref(kt, subst)
    if (al_truthy(xa_sym_lit_p(d)) and
        (al_len(xa_sym_lit_name(d)) > 1) and
        al_equal(al_at(xa_sym_lit_name(d), 0), 58)):
        return xa_sym_lit_name(d)
    else:
        return None

# True for an empty map literal `(make-map)` / `(map)` (unshadowed spelling), the start of a literal chain.
def xa_gtrec_empty_map_expr_p(e):
    return (
        (
            (xa_str_in(xa_bi_name(str(head(e))), "make-map", "map") if symbolp(head(e)) else None)
            if (tail(e) is None)
            else None
        )
        if pairp(e)
        else None
    )

# True when a call is a record operation site: a record operation of the right arity whose map argument is a
# record, or the first `put` of a keyword-key literal chain. `user-p` marks a user definition of the name.
def xa_gtrec_op_site_p(hn, argc, args_orig, arg_vals, user_p, subst):
    op = xa_gtrec_op_name(xa_bi_name(hn))
    return (
        (
            (
                al_or(
                    xa_gtrec_term_p(xa_gtyp_deref(head(arg_vals), subst)),
                    lambda: al_or(
                        (xa_gtrec_term_p(xa_gtyp_deref(nth(1, arg_vals), subst)) if al_equal(op, "merge") else None),
                        lambda: (
                            (
                                (
                                    al_bool((not (xa_gtrec_key_lit(nth(1, arg_vals), subst) is None)))
                                    if al_truthy(xa_gtrec_empty_map_expr_p(head(args_orig)))
                                    else None
                                )
                                if pairp(args_orig)
                                else None
                            )
                            if al_equal(op, "put")
                            else None
                        )
                    )
                )
                if al_equal(argc, xa_gtrec_op_arity(op))
                else None
            )
            if (user_p is None)
            else None
        )
        if (not (op is None))
        else None
    )

# Raises a record diagnostic inside function `fn`.
def xa_gtrec_err(state, msg):
    raise RuntimeError(("Type error in " + (state[0] + (": " + msg))))

# `record has no key :k (declared keys: ...)`.
def xa_gtrec_no_key(state, k, fields):
    return xa_gtrec_err(state, ("record has no key " + (k + (" (declared keys: " + (xa_rec_join_keys(xa_air_wproof_term_idxs(fields, None), "") + ")")))))

# Value type of a field read: the field type, nullable when the key is optional.
def xa_gtrec_read_type(f):
    if al_truthy(nth(1, f)):
        return nth(2, f)
    else:
        return xa_gtyp_mk_opt(nth(2, f))

# Join of every field's read type plus `acc` (`'none` when nothing joined yet); returns `(type . dyn)`.
def xa_gtrec_join_all(fields, acc, dyn, strict_p):
    if (fields is None):
        return cons(("nil" if al_eq(acc, sym("none")) else acc), dyn)
    elif al_eq(acc, sym("none")):
        return xa_gtrec_join_all(tail(fields), nth(2, head(fields)), dyn, strict_p)
    else:
        jr = xa_gtyp_join2_strict(acc, nth(2, head(fields)), dyn, strict_p)
        return xa_gtrec_join_all(tail(fields), head(jr), tail(jr), strict_p)

# Keyword names of a closed union of keyword singletons (`(or ':a ':b)`), else nil.
def xa_gtrec_key_union(kt, subst):
    d = xa_gtyp_deref(kt, subst)
    ms = xa_sym_members_gen(d)
    if (al_truthy(xa_gtyp_or_p(d)) and pairp(ms)):
        return xa_gtrec_lit_names(ms, None)
    else:
        return None

# Names of singleton members.
def xa_gtrec_lit_names(ms, acc):
    if (ms is None):
        return reverse(acc)
    else:
        return xa_gtrec_lit_names(tail(ms), cons(xa_sym_lit_name(head(ms)), acc))

# `get` over a union of keys: the join of the named fields' read types; an undeclared member is an error on a
# rigid record and contributes `nil` on a literal one.
def xa_gtrec_get_union(ks, fv, acc, state, dyn):
    if (ks is None):
        return cons(("nil" if al_eq(acc, sym("none")) else acc), dyn)
    else:
        f = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), head(ks))
        tp = (xa_gtrec_read_type(f) if (not (f is None)) else (xa_gtrec_no_key(state, head(ks), xa_gtrec_f_fields(fv)) if al_truthy(xa_gtrec_f_rigid_p(fv)) else "nil"))
        jr = (cons(tp, dyn) if al_eq(acc, sym("none")) else xa_gtyp_join2_strict(acc, tp, dyn, True))
        return xa_gtrec_get_union(tail(ks), fv, head(jr), state, tail(jr))

# Types `(get r k)` (Section 4.4).
def xa_gtrec_op_get(fv, kt, state, dyn):
    k = xa_gtrec_key_lit(kt, head(dyn))
    ks = (xa_gtrec_key_union(kt, head(dyn)) if (k is None) else None)
    fs = xa_gtrec_f_fields(fv)
    if (not (k is None)):
        f = xa_air_opt_bw_head_group(fs, k)
        if (not (f is None)):
            return cons(xa_gtrec_read_type(f), dyn)
        elif al_truthy(xa_gtrec_f_rigid_p(fv)):
            return xa_gtrec_no_key(state, k, fs)
        else:
            return cons("nil", dyn)
    elif (not (ks is None)):
        return xa_gtrec_get_union(ks, fv, sym("none"), state, dyn)
    elif (al_truthy(xa_gtrec_f_open(fv)) and al_truthy(state[10])):
        return xa_gtrec_err(state, "dynamic-key read of an open record is any, rejected under --strict-types")
    elif al_truthy(xa_gtrec_f_open(fv)):
        return cons(None, dyn)
    else:
        jr = xa_gtrec_join_all(fs, sym("none"), dyn, state[10])
        return cons(xa_gtyp_mk_opt(head(jr)), tail(jr))

# Checks that a value of type `vt` fits field type `ft`, returning the updated dyn or nil. `put` and `get-or` carry
# no runtime guard, so an unchecked value never fits a record-typed field, and an unknown one never fits a type
# making an effect claim, a named row or a record inside a container (`xa-gtyp-eff-cast-bad-p`).
def xa_gtrec_fits(vt, ft, dyn):
    d = xa_gtyp_deref(vt, head(dyn))
    if al_equal(d, "__err__"):
        return dyn
    elif (al_truthy(xa_gtrec_top_rec_p(ft, head(dyn))) and
        al_truthy(xa_gtrec_uncheck_actual_p(vt, head(dyn)))):
        return None
    elif (d is None):
        if al_truthy(xa_gtyp_eff_cast_bad_p(ft, head(dyn))):
            return None
        else:
            return dyn
    else:
        ur = xa_gtyp_compat_one(vt, ft, dyn)
        if al_truthy(head(ur)):
            return tail(ur)
        else:
            return None

# Types `(get-or r k d)` (Section 4.4): presence-based, the default must fit the field's type on a declared record;
# on an inferred literal record (pre-Wave-T15 map code such as a `'not-found` sentinel) the two types join.
def xa_gtrec_op_get_or(fv, kt, dt, state, dyn):
    k = xa_gtrec_key_lit(kt, head(dyn))
    fs = xa_gtrec_f_fields(fv)
    dd = xa_gtyp_deref(dt, head(dyn))
    sp = state[10]
    if ((k is None) and al_truthy(xa_gtrec_f_open(fv)) and al_truthy(sp)):
        return xa_gtrec_err(state, "dynamic-key read of an open record is any, rejected under --strict-types")
    elif (k is None):
        if al_truthy(xa_gtrec_f_open(fv)):
            return cons(None, dyn)
        else:
            return xa_gtrec_join_all(fs, dt, dyn, sp)
    elif (xa_air_opt_bw_head_group(fs, k) is None):
        if al_truthy(xa_gtrec_f_rigid_p(fv)):
            return xa_gtrec_no_key(state, k, fs)
        else:
            return cons(dt, dyn)
    else:
        f = xa_air_opt_bw_head_group(fs, k)
        ft = nth(2, f)
        fit = (dyn if al_equal(dd, "nil") else xa_gtrec_fits(dt, ft, dyn))
        if ((nth(1, f) is None) and al_truthy(xa_gtyp_ja_wash_p(dt, ft, head(dyn)))):
            return xa_gtyp_join2_strict(xa_gtrec_read_type(f), dt, dyn, sp)
        elif ((fit is None) and
            (xa_gtrec_f_rigid_p(fv) is None) and
            (xa_gtyp_eff_cast_bad_p(ft, head(dyn)) is None)):
            return xa_gtyp_join2_strict(xa_gtrec_read_type(f), dt, dyn, sp)
        elif (fit is None):
            return xa_gtrec_err(state, ("default for record key " + (k + (" expects " + (xa_gtyp_fmt_eval(ft, head(dyn), None) + (", got " + xa_gtyp_fmt_eval(dt, head(dyn), None)))))))
        elif (al_equal(dd, "nil") and (nth(1, f) is None)):
            return cons(xa_gtyp_mk_opt(ft), fit)
        else:
            return cons(ft, fit)

# `record key :k expects T, got V`.
def xa_gtrec_bad_val(state, k, ft, vt, subst):
    return xa_gtrec_err(state, ("record key " + (k + (" expects " + (xa_gtyp_fmt_eval(ft, subst, None) + (", got " + xa_gtyp_fmt_eval(vt, subst, None)))))))

# Checks `put` of value type `vt` into every named key of a rigid record (a literal or a union key).
def xa_gtrec_put_rigid_keys(ks, fv, vt, state, dyn):
    if (ks is None):
        return dyn
    else:
        f = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), head(ks))
        if (f is None):
            return xa_gtrec_no_key(state, head(ks), xa_gtrec_f_fields(fv))
        else:
            d1 = xa_gtrec_fits(vt, nth(2, f), dyn)
            if (d1 is None):
                return xa_gtrec_bad_val(state, head(ks), nth(2, f), vt, head(dyn))
            else:
                return xa_gtrec_put_rigid_keys(tail(ks), fv, vt, state, d1)

# Map type a literal record widens to once a non-literal key is written: `(map (K join sym) (V join fields))`.
def xa_gtrec_widen_map(fs, kt, vt, dyn, strict_p):
    if al_truthy(xa_gtrec_neg_claim_p(fs, head(dyn))):
        raise RuntimeError("Type error: a record whose fields make a negative effect claim cannot widen to a map")
    else:
        jk = xa_gtyp_join2_strict(kt, "sym", dyn, strict_p)
        jv = (
            xa_gtrec_join_all(fs, sym("none"), tail(jk), strict_p)
            if al_eq(vt, sym("none"))
            else xa_gtrec_join_all(fs, vt, tail(jk), strict_p)
        )
        return cons(["g", "map", [head(jk), head(jv)]], tail(jv))

# Types `(put r k v)` (Section 4.4): rigid records keep their type and check the value; literal records grow or
# replace the field; a non-literal key widens a literal record to a map.
def xa_gtrec_op_put(t0, fv, kt, vt, state, dyn):
    k = xa_gtrec_key_lit(kt, head(dyn))
    ks = (xa_gtrec_key_union(kt, head(dyn)) if (k is None) else [k])
    pv = xa_gtyp_primary_type(vt, head(dyn))
    if al_truthy(xa_gtrec_f_rigid_p(fv)):
        if (ks is None):
            return xa_gtrec_err(state, ("put on a record needs a declared key, got " + xa_gtyp_fmt_eval(kt, head(dyn), None)))
        else:
            return cons(xa_gtyp_resolve_eval(t0, head(dyn), None), xa_gtrec_put_rigid_keys(ks, fv, pv, state, dyn))
    elif (not (k is None)):
        return cons(
            xa_gtrec_mk(xa_gtrec_field_put(xa_gtrec_f_fields(fv), k, True, pv, None), nth(1, fv), nth(2, fv), nth(3, fv)),
            dyn
        )
    else:
        return xa_gtrec_widen_map(xa_gtrec_f_fields(fv), kt, pv, dyn, state[10])

# Types `(del r k)` (Section 4.4): a rigid record may drop only an optional declared key; a literal record removes
# the field functionally.
def xa_gtrec_op_del(t0, fv, kt, state, dyn):
    k = xa_gtrec_key_lit(kt, head(dyn))
    fs = xa_gtrec_f_fields(fv)
    f = (None if (k is None) else xa_air_opt_bw_head_group(fs, k))
    if ((k is None) and al_truthy(xa_gtrec_f_rigid_p(fv))):
        return xa_gtrec_err(state, ("del on a record needs a declared key, got " + xa_gtyp_fmt_eval(kt, head(dyn), None)))
    elif (k is None):
        return xa_gtrec_widen_map(fs, kt, sym("none"), dyn, state[10])
    elif ((f is None) and al_truthy(xa_gtrec_f_rigid_p(fv))):
        return xa_gtrec_no_key(state, k, fs)
    elif (f is None):
        return cons(t0, dyn)
    elif (al_truthy(xa_gtrec_f_rigid_p(fv)) and al_eq(nth(1, f), sym("has"))):
        return cons(
            xa_gtrec_mk(xa_gtrec_field_put(fs, k, None, nth(2, f), None), nth(1, fv), nth(2, fv), nth(3, fv)),
            dyn
        )
    elif al_truthy(xa_gtrec_f_rigid_p(fv)):
        if al_truthy(nth(1, f)):
            return xa_gtrec_err(state, ("cannot delete required record key " + k))
        else:
            return cons(xa_gtyp_resolve_eval(t0, head(dyn), None), dyn)
    else:
        return cons(xa_gtrec_mk(xa_gtrec_field_del(fs, k, None), nth(1, fv), nth(2, fv), nth(3, fv)), dyn)

# Singleton key types of a field list.
def xa_gtrec_key_types(fields, acc):
    if (fields is None):
        return reverse(acc)
    else:
        return xa_gtrec_key_types(tail(fields), cons(xa_sym_mk(head(head(fields))), acc))

# Types `(map-keys r)`: a closed record lists the closed union of its keys (marked inferred for a literal record,
# so the Wave-T12 open-dispatch rule applies under a catch-all); an open record lists `any`.
def xa_gtrec_op_keys(fv, dyn):
    if al_truthy(xa_gtrec_f_open(fv)):
        return cons(["g", "list", [None]], dyn)
    elif (xa_gtrec_f_fields(fv) is None):
        return cons("nil", dyn)
    else:
        return cons(
            [
                "g",
                "list",
                [
                    xa_gtyp_mk_or_k(
                        xa_gtrec_key_types(xa_gtrec_f_fields(fv), None),
                        (None if al_truthy(xa_gtrec_f_rigid_p(fv)) else sym("inf"))
                    )
                ]
            ],
            dyn
        )

# Merges two closed records' fields (Section 4.4): a key in one side keeps that side's field; in both with a
# required right field takes the right field; with an optional right field joins both value types and is
# required iff it is required in either input.
def xa_gtrec_merge_closed(as_, bs, dyn, acc):
    if ((as_ is None) and (bs is None)):
        return cons(reverse(acc), dyn)
    elif ((bs is None) or
        ((not (as_ is None)) and al_truthy(xa_rec_str_lt(head(head(as_)), head(head(bs)))))):
        return xa_gtrec_merge_closed(tail(as_), bs, dyn, cons(head(as_), acc))
    elif ((as_ is None) or al_truthy(xa_rec_str_lt(head(head(bs)), head(head(as_))))):
        return xa_gtrec_merge_closed(as_, tail(bs), dyn, cons(head(bs), acc))
    elif al_truthy(nth(1, head(bs))):
        return xa_gtrec_merge_closed(tail(as_), tail(bs), dyn, cons(head(bs), acc))
    else:
        jr = xa_gtyp_join2_strict(nth(2, head(as_)), nth(2, head(bs)), dyn, True)
        return xa_gtrec_merge_closed(tail(as_), tail(bs), tail(jr), cons([head(head(as_)), nth(1, head(as_)), head(jr)], acc))

# True when every optional key of `bs` is already declared in `as` (so merging closed `bs` onto open `as`
# cannot expose an untyped extra key from `as` under an optional field of `bs`).
def xa_gtrec_opt_in_fields_p(bs, as_):
    if (bs is None):
        return True
    elif (al_truthy(nth(1, head(bs))) or (not (xa_air_opt_bw_head_group(as_, head(head(bs))) is None))):
        return xa_gtrec_opt_in_fields_p(tail(bs), as_)
    else:
        return None

# Types `(map-merge r1 r2)`: two closed records merge per key; an open left record merged with a closed right
# record (whose optional keys are all declared on the left) stays an open record; otherwise delegates to
# `xa-gtrec-merge-widen`.
def xa_gtrec_op_merge(t1, t2, state, dyn):
    d1 = xa_gtyp_deref(t1, head(dyn))
    d2 = xa_gtyp_deref(t2, head(dyn))
    if (al_truthy(xa_gtrec_term_p(d1)) and al_truthy(xa_gtrec_term_p(d2))):
        f1 = xa_gtrec_flat(d1, head(dyn))
        f2 = xa_gtrec_flat(d2, head(dyn))
        o1 = xa_gtrec_f_open(f1)
        o2 = xa_gtrec_f_open(f2)
        if ((o1 is None) and (o2 is None)):
            mr = xa_gtrec_merge_closed(xa_gtrec_f_fields(f1), xa_gtrec_f_fields(f2), dyn, None)
            return cons(
                xa_gtrec_mk(head(mr), None, None, (
                    xa_gtrec_rigid()
                    if (al_truthy(xa_gtrec_f_rigid_p(f1)) and al_truthy(xa_gtrec_f_rigid_p(f2)))
                    else xa_gtrec_lit()
                )),
                tail(mr)
            )
        elif ((o2 is None) and
            al_truthy(xa_gtrec_opt_in_fields_p(xa_gtrec_f_fields(f2), xa_gtrec_f_fields(f1)))):
            mr = xa_gtrec_merge_closed(xa_gtrec_f_fields(f1), xa_gtrec_f_fields(f2), dyn, None)
            return cons(xa_gtrec_mk(head(mr), True, None, xa_gtrec_rigid()), tail(mr))
        else:
            return xa_gtrec_merge_widen(d1, d2, state, dyn)
    else:
        return xa_gtrec_merge_widen(d1, d2, state, dyn)

# `map-merge` fallback when operands are not a closed-record merge: merges a closed record with a typed/inferred
# map cleanly, preserves negative-claim checks, and forbids widening records to untyped `map` under `--strict-types`.
def xa_gtrec_merge_widen(d1, d2, state, dyn):
    strict_p = state[10]
    if ((al_truthy(xa_gtrec_term_p(d1)) and
            al_truthy(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(xa_gtrec_flat(d1, head(dyn))), head(dyn)))) or
        (al_truthy(xa_gtrec_term_p(d2)) and
            al_truthy(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(xa_gtrec_flat(d2, head(dyn))), head(dyn))))):
        raise RuntimeError("Type error: a record whose fields make a negative effect claim cannot widen to a map")
    elif (al_truthy(xa_gtrec_term_p(d1)) and
        pairp(d2) and
        al_truthy(xa_str_in(head(d2), "g", "m")) and
        al_equal(nth(1, d2), "map") and
        al_equal(xa_list_len(nth(2, d2)), 2)):
        rm = xa_gtyp_rec_merge_map(d1, d2, dyn, strict_p)
        if (not (rm is None)):
            return rm
        elif al_truthy(strict_p):
            raise RuntimeError(("Type error in " + (state[0] + ": map-merge cannot widen open record to untyped map under --strict-types")))
        else:
            return cons("map", dyn)
    elif (al_truthy(xa_gtrec_term_p(d2)) and
        pairp(d1) and
        al_truthy(xa_str_in(head(d1), "g", "m")) and
        al_equal(nth(1, d1), "map") and
        al_equal(xa_list_len(nth(2, d1)), 2)):
        rm = xa_gtyp_rec_merge_map(d2, d1, dyn, strict_p)
        if (not (rm is None)):
            return rm
        elif al_truthy(strict_p):
            raise RuntimeError(("Type error in " + (state[0] + ": map-merge cannot widen open record to untyped map under --strict-types")))
        else:
            return cons("map", dyn)
    elif al_truthy(strict_p):
        raise RuntimeError(("Type error in " + (state[0] + ": map-merge cannot widen open record to untyped map under --strict-types")))
    else:
        return cons("map", dyn)

# Type a unification variable binds to for actual `t1`: a closed literal record (inferred from `(map ':k v ...)`)
# widens to `(map sym V)` like the map literal it replaces, so generic code over keyword maps (`(pick (map ':a 1)
# (map ':b 2))`, a fold accumulator) keeps typing as before Wave-T15; declared records and negative claims stay.
def xa_gtrec_bind_widen(t1, subst):
    if (xa_gtrec_term_p(t1) is None):
        return t1
    else:
        fv = xa_gtrec_flat(t1, subst)
        if (al_truthy(xa_gtrec_f_rigid_p(fv)) or
            al_truthy(xa_gtrec_f_open(fv)) or
            al_truthy(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(fv), subst))):
            return t1
        else:
            ct = xa_gtrec_common_type(xa_gtrec_f_fields(fv), subst, sym("none"))
            return ["g", "map", ["sym", (None if al_eq(ct, sym("none")) else ct)]]

# Types a record operation site (`xa-gtrec-op-site-p`); returns `(type . dyn)`. The first `put` of a literal
# chain `(map ':k v ...)` starts a closed literal record.
def xa_gtrec_op(hn, args_orig, arg_vals, state, dyn):
    op = xa_gtrec_op_name(xa_bi_name(hn))
    t0 = xa_gtyp_deref(head(arg_vals), head(dyn))
    if al_equal(op, "merge"):
        return xa_gtrec_op_merge(nth(0, arg_vals), nth(1, arg_vals), state, dyn)
    elif (al_equal(op, "put") and (xa_gtrec_term_p(t0) is None)):
        return cons(
            xa_gtrec_mk([
                [
                    xa_gtrec_key_lit(nth(1, arg_vals), head(dyn)),
                    True,
                    xa_gtyp_primary_type(nth(2, arg_vals), head(dyn))
                ]
            ], None, None, xa_gtrec_lit()),
            dyn
        )
    else:
        fv = xa_gtrec_flat(t0, head(dyn))
        if al_equal(op, "get"):
            return xa_gtrec_op_get(fv, nth(1, arg_vals), state, dyn)
        elif al_equal(op, "get-or"):
            return xa_gtrec_op_get_or(fv, nth(1, arg_vals), nth(2, arg_vals), state, dyn)
        elif al_equal(op, "has"):
            return cons("bool", dyn)
        elif al_equal(op, "put"):
            return xa_gtrec_op_put(t0, fv, nth(1, arg_vals), nth(2, arg_vals), state, dyn)
        elif al_equal(op, "del"):
            return xa_gtrec_op_del(t0, fv, nth(1, arg_vals), state, dyn)
        elif al_equal(op, "len"):
            return cons("i64", dyn)
        else:
            return xa_gtrec_op_keys(fv, dyn)

# `has` narrowing (Section 4.4.1): in the true branch of `(has r ':k)` on a local record `r`, an optional `:k`
# becomes required (tagged `'has`, so `del` may still drop it). Returns the narrowed type, or nil when nothing narrows.
def xa_gtrec_narrow_has(cur, k, subst):
    d = xa_gtyp_deref(cur, subst)
    if (xa_gtrec_term_p(d) is None):
        return None
    else:
        fv = xa_gtrec_flat(d, subst)
        f = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), k)
        if ((f is None) or al_truthy(nth(1, f))):
            return None
        else:
            return xa_gtrec_mk(xa_gtrec_field_put(xa_gtrec_f_fields(fv), k, sym("has"), nth(2, f), None), nth(1, fv), nth(2, fv), nth(3, fv))

# Formats the fields of a record for diagnostics (`(:host str) (:timeout :opt i64)`).
def xa_gtrec_fmt_fields(fields, subst, acc):
    if (fields is None):
        return acc
    else:
        f = head(fields)
        s = ("(" + (head(f) + ((" " if al_truthy(nth(1, f)) else " :opt ") + (xa_gtyp_fmt_eval(nth(2, f), subst, None) + ")"))))
        return xa_gtrec_fmt_fields(tail(fields), subst, (s if al_equal(acc, "") else (acc + (" " + s))))

# Surface spelling of a record term (`(record (:host str) (:port i64) &open)`).
def xa_gtrec_fmt(t0, subst):
    fv = xa_gtrec_flat(t0, subst)
    body = xa_gtrec_fmt_fields(xa_gtrec_f_fields(fv), subst, "")
    tail_2 = (("&open " + xa_gtrec_row_name(xa_gtrec_f_row(fv))) if (not (xa_gtrec_f_row(fv) is None)) else ("&open" if al_truthy(xa_gtrec_f_open(fv)) else ""))
    return ("(record" + (("" if al_equal(body, "") else (" " + body)) + (("" if al_equal(tail_2, "") else (" " + tail_2)) + ")")))

# First field type mismatch between paired actual/expected field types, as a `record key :k expects ...` message.
def xa_gtrec_why_pairs(as_, es, subst):
    if ((as_ is None) or (es is None)):
        return None
    elif al_truthy(xa_rec_str_lt(head(head(as_)), head(head(es)))):
        return xa_gtrec_why_pairs(tail(as_), es, subst)
    elif al_truthy(xa_rec_str_lt(head(head(es)), head(head(as_)))):
        return xa_gtrec_why_pairs(as_, tail(es), subst)
    elif (head(xa_gtyp_unify_loop([cons(nth(2, head(as_)), nth(2, head(es)))], subst)) is None):
        return al_or(
            xa_gtrec_why(nth(2, head(as_)), nth(2, head(es)), subst),
            lambda: ("record key " + (head(head(es)) + (" expects " + (xa_gtyp_fmt_eval(nth(2, head(es)), subst, None) + (", got " + xa_gtyp_fmt_eval(nth(2, head(as_)), subst, None))))))
        )
    else:
        return xa_gtrec_why_pairs(tail(as_), tail(es), subst)

# First required expected field missing from the actual, or an optional one an open actual cannot rule out.
def xa_gtrec_why_missing(missing, a_open):
    if (missing is None):
        return None
    elif al_truthy(nth(1, head(missing))):
        return ("record is missing required key " + head(head(missing)))
    elif al_truthy(a_open):
        return ("open record may hold key " + (head(head(missing)) + " at another type"))
    else:
        return xa_gtrec_why_missing(tail(missing), a_open)

# First expected required key that is only optional in the actual.
def xa_gtrec_why_optreq(as_, es):
    if ((as_ is None) or (es is None)):
        return None
    elif al_truthy(xa_rec_str_lt(head(head(as_)), head(head(es)))):
        return xa_gtrec_why_optreq(tail(as_), es)
    elif al_truthy(xa_rec_str_lt(head(head(es)), head(head(as_)))):
        return xa_gtrec_why_optreq(as_, tail(es))
    elif (al_truthy(nth(1, head(es))) and (nth(1, head(as_)) is None)):
        return ("optional record key " + (head(head(as_)) + (" cannot satisfy required key " + head(head(es)))))
    else:
        return xa_gtrec_why_optreq(tail(as_), tail(es))

# Explanation of why actual record `fa` does not fit expected record `fe`, or nil.
def xa_gtrec_why_rr(fa, fe, subst):
    c = xa_gtrec_cmp(xa_gtrec_f_fields(fa), xa_gtrec_f_fields(fe), True, None, None, None)
    a_open = xa_gtrec_f_open(fa)
    return al_or(
        xa_gtrec_why_optreq(xa_gtrec_f_fields(fa), xa_gtrec_f_fields(fe)),
        lambda: al_or(
            xa_gtrec_why_missing(nth(3, c), a_open),
            lambda: al_or(
                (
                    ("closed record does not accept key " + head(head(nth(2, c))))
                    if ((xa_gtrec_f_open(fe) is None) and pairp(nth(2, c)))
                    else None
                ),
                lambda: al_or(
                    (
                        ("open record " + (xa_gtrec_fmt(xa_gtrec_of_flat(fa), subst) + " does not fit a closed record"))
                        if ((xa_gtrec_f_open(fe) is None) and al_truthy(a_open))
                        else None
                    ),
                    lambda: al_or(
                        (
                            ("row " + (xa_gtrec_row_name(xa_gtrec_f_row(fe)) + (" is rigid and absorbs no key; got " + head(head(nth(2, c))))))
                            if (pairp(xa_gtrec_f_row(fe)) and al_equal(head(xa_gtrec_f_row(fe)), "tp") and pairp(nth(2, c)))
                            else None
                        ),
                        lambda: al_or(
                            xa_gtrec_why_neg_extra(nth(2, c), subst),
                            lambda: xa_gtrec_why_pairs(xa_gtrec_f_fields(fa), xa_gtrec_f_fields(fe), subst)
                        )
                    )
                )
            )
        )
    )

# First extra actual field owing a negative effect claim, which an open expected record or row would forget.
def xa_gtrec_why_neg_extra(extra, subst):
    if (extra is None):
        return None
    elif al_truthy(xa_gtyp_eff_claim_neg_p(nth(2, head(extra)), subst)):
        return ("record key " + (head(head(extra)) + " carries a negative effect claim and cannot be forgotten by an open record or row"))
    else:
        return xa_gtrec_why_neg_extra(tail(extra), subst)

# Explanation of a record-related mismatch between an actual and an expected type (or nil when neither side is a
# record): missing / extra / optional keys, wrong field types, and maps that prove no record key.
def xa_gtrec_why(ta, te, subst):
    a = xa_gtyp_deref(ta, subst)
    e = xa_gtyp_deref(te, subst)
    if (pairp(e) and
        al_equal(head(e), "?") and
        al_truthy(xa_gtrec_term_p(xa_gtyp_deref(nth(1, e), subst)))):
        return xa_gtrec_why(a, nth(1, e), subst)
    elif (al_truthy(xa_gtrec_term_p(a)) and al_truthy(xa_gtrec_term_p(e))):
        return xa_gtrec_why_rr(xa_gtrec_flat(a, subst), xa_gtrec_flat(e, subst), subst)
    elif (al_truthy(xa_gtrec_term_p(e)) and
        pairp(a) and
        (al_equal(head(a), "g") or al_equal(head(a), "m")) and
        al_equal(nth(1, a), "map")):
        return (xa_gtyp_fmt_eval(a, subst, None) + (" does not prove the keys of " + xa_gtrec_fmt(e, subst)))
    elif (al_truthy(xa_gtrec_term_p(a)) and
        al_truthy(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(xa_gtrec_flat(a, subst)), subst))):
        return ("record " + (xa_gtrec_fmt(a, subst) + " carries a negative effect claim and cannot widen to a map"))
    else:
        return None

# Raises the precise record mismatch message for an actual/expected pair when one applies (prefixed by the
# checker's usual `Type error in <fn>:`), else returns nil so the caller raises its generic mismatch.
def xa_gtrec_raise_why(state, ta, te, subst):
    w = xa_gtrec_why(ta, te, subst)
    if (w is None):
        return None
    else:
        return xa_gtrec_err(state, w)

# Rebinds local `vnm` to its `has`-narrowed record type in `env` (unchanged when nothing narrows).
def xa_gtrec_narrow_has_env(vnm, k, env, dyn):
    hit = xa_avl_get(vnm, head(env))
    if (hit is None):
        return env
    else:
        nt = xa_gtrec_narrow_has(tail(hit), k, head(dyn))
        if (nt is None):
            return env
        else:
            return xa_gtyp_env_put(vnm, nt, env)

# True when `fs` does not statically rule out a tag-5 PTW packed-vector / strbuf container.
# local
def xa_air_ptw_param_facts_ok_p(fs):
    if (fs is None):
        return True
    else:
        f = head(fs)
        if (al_equal(str(f), "fix") or al_equal(str(f), "non-ptr")):
            return None
        elif (pairp(f) and
            al_equal(str(head(f)), "tag") and
            pairp(tail(f)) and
            (not al_num_eq(nth(1, f), 5))):
            return None
        elif (pairp(f) and al_equal(str(head(f)), "kind") and pairp(tail(f))):
            k = str(nth(1, f))
            if (al_equal(k, "f64-vec") or
                al_equal(k, "f32-vec") or
                al_equal(k, "i64-vec") or
                al_equal(k, "i32-vec") or
                al_equal(k, "u8-vec") or
                al_equal(k, "strbuf")):
                return xa_air_ptw_param_facts_ok_p(tail(fs))
            else:
                return None
        else:
            return xa_air_ptw_param_facts_ok_p(tail(fs))

# True when fact list `fs` carries an explicit packed-vector `(kind ...)` fact.
# local
def xa_air_ptw_param_has_pvec_kind_p(fs):
    if (fs is None):
        return None
    elif (pairp(head(fs)) and al_equal(str(head(head(fs))), "kind") and pairp(tail(head(fs)))):
        k = str(nth(1, head(fs)))
        return (
            al_equal(k, "f64-vec") or
            (
                al_equal(k, "f32-vec") or
                (
                    al_equal(k, "i64-vec") or
                    (al_equal(k, "i32-vec") or (al_equal(k, "u8-vec") or al_equal(k, "strbuf")))
                )
            )
        )
    else:
        return xa_air_ptw_param_has_pvec_kind_p(tail(fs))

# Partition eligible `val` params into `(kind-annotated-rev . unannotated-rev)` in parameter order.
# local
def xa_air_ptw_pick_part(params, idx: int, kacc, uacc):
    if (params is None):
        return cons(reverse(kacc), reverse(uacc))
    else:
        p = head(params)
        fs = xa_air_v_param_facts(p)
        ok = (xa_air_ptw_param_facts_ok_p(fs) if al_equal(str(xa_air_v_param_type(p)), "val") else None)
        if (not al_truthy(ok)):
            return xa_air_ptw_pick_part(tail(params), al_wrap((idx + 1)), kacc, uacc)
        else:
            ent = cons(idx, xa_air_v_param_name(p))
            if al_truthy(xa_air_ptw_param_has_pvec_kind_p(fs)):
                return xa_air_ptw_pick_part(tail(params), al_wrap((idx + 1)), cons(ent, kacc), uacc)
            else:
                return xa_air_ptw_pick_part(tail(params), al_wrap((idx + 1)), kacc, cons(ent, uacc))

# Merge two ascending-by-index param lists `a` and `b` in ascending parameter-index order.
# local
def xa_air_ptw_pick_merge(a, b, acc):
    if (a is None):
        return xa_rev_prepend(acc, b)
    elif (b is None):
        return xa_rev_prepend(acc, a)
    elif (head(head(a)) < head(head(b))):
        return xa_air_ptw_pick_merge(tail(a), b, cons(head(a), acc))
    else:
        return xa_air_ptw_pick_merge(a, tail(b), cons(head(b), acc))

# Multi-param PTW param picker: prioritizes explicit packed-vector `(kind ...)` params over unannotated `val` params
# (such as `bool`) before applying `limit`, keeping the selected list in ascending parameter-index order.
def xa_air_ptw_pick_params(params, idx, limit, acc):
    _ = acc
    pr = xa_air_ptw_pick_part(params, idx, None, None)
    ks = xa_air_ptw_take_n(head(pr), limit, None)
    rem = al_wrap((limit - xa_list_len(ks)))
    us = (xa_air_ptw_take_n(tail(pr), rem, None) if (rem > 0) else None)
    return xa_air_ptw_pick_merge(ks, us, None)

# Extract kind symbol and object-provenance root from a PTW state entry `(kind . root)` (or nil).
def xa_air_ptw_vk(v):
    if pairp(v):
        return head(v)
    else:
        return v

def xa_air_ptw_vroot(v):
    if pairp(v):
        return tail(v)
    else:
        return None

# Lattice meet of two PTW entries `(kind . root)`: keeps kind when equal, and keeps root only when equal & non-nil.
def xa_air_ptw_meet_val(v1, v2):
    k1 = xa_air_ptw_vk(v1)
    k2 = xa_air_ptw_vk(v2)
    if ((k1 is None) or (not al_eq(k1, k2))):
        return None
    else:
        r1 = xa_air_ptw_vroot(v1)
        r2 = xa_air_ptw_vroot(v2)
        return cons(k1, (r1 if ((not (r1 is None)) and al_equal(r1, r2)) else None))

# Resolve the required PTW kind symbol for param index `pidx` from either a single kind symbol or a `pidx -> kind` map.
def xa_air_ptw_param_kind(sk, pidx):
    if (sk is None):
        return None
    elif (symbolp(sk) and al_truthy(xa_air_ptw_kind_ok_p(sk))):
        return sk
    elif mapp(sk):
        return sk.get(pidx)
    else:
        return None

# Seed entry PTW state `pnm -> (kind . pnm)` for each `(pidx . pnm)` in `plist` using per-param kind `sk`.
def xa_air_ptw_seed_est(plist, sk, acc):
    if (plist is None):
        return acc
    else:
        p = head(plist)
        pk = xa_air_ptw_param_kind(sk, head(p))
        return xa_air_ptw_seed_est(tail(plist), sk, (acc if (pk is None) else map_put(acc, tail(p), cons(pk, tail(p)))))

# local
def xa_air_ptw_local_xfer(insts, i, n, st):
    if (i >= n):
        return st
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_air_pwf_op(ins)
        args = xa_air_inst_args(ins)
        dst = xa_air_pwf_dst(ins)
        if (al_equal(op, "l.copy") or al_equal(op, "h.refine")):
            v = (xa_air_pwf_var(head(args)) if pairp(args) else None)
            vk = (None if (v is None) else st.get(v))
            st1 = (st if (dst is None) else (xa_air_pwf_kill(st, dst) if (vk is None) else map_put(st, dst, vk)))
            return xa_air_ptw_local_xfer(insts, al_wrap((i + 1)), n, st1)
        elif (al_equal(op, "l.select") and al_num_eq(xa_list_len(args), 3) and (not (dst is None))):
            va = xa_air_pwf_var(nth(1, args))
            vb = xa_air_pwf_var(nth(2, args))
            mv = (None if ((va is None) or (vb is None)) else xa_air_ptw_meet_val(st.get(va), st.get(vb)))
            st1 = (xa_air_pwf_kill(st, dst) if (mv is None) else map_put(st, dst, mv))
            return xa_air_ptw_local_xfer(insts, al_wrap((i + 1)), n, st1)
        elif (al_equal(op, "call.rt") and al_truthy(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(args)))):
            fk = xa_air_pwf_rt_kind(xa_air_v_callee_name(args))
            v = (xa_air_pwf_var(nth(1, args)) if (pairp(args) and pairp(tail(args))) else None)
            ve = (None if (v is None) else st.get(v))
            st1 = (
                map_put(st, dst, ve)
                if ((not (v is None)) and al_eq(xa_air_ptw_vk(ve), fk) and (not (dst is None)))
                else xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st)
            )
            return xa_air_ptw_local_xfer(insts, al_wrap((i + 1)), n, st1)
        else:
            return xa_air_ptw_local_xfer(insts, al_wrap((i + 1)), n, xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st))

# local
def xa_air_ptw_local_pass(rpo, blocks, preds, deadf, exits, entry_st, strict_p):
    if (rpo is None):
        return exits
    else:
        b = head(rpo)
        if (b in deadf):
            return xa_air_ptw_local_pass(tail(rpo), blocks, preds, deadf, exits, entry_st, strict_p)
        else:
            blk = al_vec_ref(blocks, b)
            es = preds.get(b)
            bps = xa_air_blk_params(blk)
            st0 = (entry_st if (al_num_eq(b, 0) and (es is None)) else (tail(xa_air_ptw_join_edges(es, exits, bps, entry_st, {}, None, strict_p, deadf)) if al_num_eq(b, 0) else (
                lambda jr:
                    xa_air_r2m_merge_map(map_keys(tail(jr)), tail(jr), xa_air_ptw_kill_params(bps, head(jr)))
            )(xa_air_ptw_join_edges(es, exits, bps, {}, {}, True, strict_p, deadf))))
            insts = xa_air_blk_insts(blk)
            st1 = xa_air_ptw_local_xfer(insts, 0, xa_air_v_ninsts(insts), st0)
            return xa_air_ptw_local_pass(tail(rpo), blocks, preds, deadf, map_put(exits, b, st1), entry_st, strict_p)

# local
def xa_air_ptw_local_fp(rpo, blocks, preds, deadf, est, exits, prev, rounds):
    if (rounds <= 0):
        return None
    else:
        nex = xa_air_ptw_local_pass(rpo, blocks, preds, deadf, exits, est, al_bool((not (prev is None))))
        if ((not (prev is None)) and al_equal(nex, prev)):
            return nex
        else:
            return xa_air_ptw_local_fp(rpo, blocks, preds, deadf, est, nex, nex, al_wrap((rounds - 1)))

def xa_air_ptw_local_sites_ok_p(rpo, blocks, preds, deadf, sites, plist, sk):
    est = xa_air_ptw_seed_est(plist, sk, {})
    ex = xa_air_ptw_local_fp(rpo, blocks, preds, deadf, est, {}, None, 8)
    return (xa_air_ptw_sites_ok_p(sites, ex) if (not (ex is None)) else None)

# Append pairwise pointer-disjointness checks `v-vb != ptw_vb[_j]` for all `0 <= j < k`; returns `(final-cond . rev-insts)`.
# local
def xa_air_ptw_wrap_disj_ins(v_vb, cur_c, ks, k: int, j: int, acc):
    if (j >= k):
        return cons(cur_c, reverse(acc))
    else:
        js = ("" if al_num_eq(j, 0) else ("_" + str(j)))
        vj = ("ptw_vb" + js)
        v_dx = ("ptw_dx" + (ks + js))
        v_ds = ("ptw_ds" + (ks + js))
        v_td = ("ptw_td" + (ks + js))
        i0 = xa_air_mk_inst([[v_dx, "i64"]], "l.xor", [[sym("var"), v_vb], [sym("var"), vj]], None, None, None)
        i1 = xa_air_mk_inst(
            [[v_ds, "i64"]],
            "l.select",
            [[sym("var"), cur_c], [sym("var"), v_dx], [sym("imm-i"), 0]],
            None,
            None,
            None
        )
        i2 = xa_air_mk_inst([[v_td, "b1"]], "l.ne", [[sym("var"), v_ds], [sym("imm-i"), 0]], None, None, None)
        return xa_air_ptw_wrap_disj_ins(v_vb, v_td, ks, k, al_wrap((j + 1)), cons(i2, cons(i1, cons(i0, acc))))

# Emit chained `(tag==5, pairwise disjoint, subtag==sub_k, rt_w1d_vec_writable)` guard blocks for each `(pidx . _)` in `plist`.
def xa_air_ptw_wrap_checks(plist, k, bid, wvs, sk, fbref, acc):
    if (plist is None):
        return reverse(acc)
    else:
        pidx = head(head(plist))
        sub = xa_air_pwf_subtag(xa_air_ptw_param_kind(sk, pidx))
        vp = nth(pidx, wvs)
        ks = ("" if al_num_eq(k, 0) else ("_" + str(k)))
        nxt = ("ptw_go" if (tail(plist) is None) else ("ptw_tg_" + str(al_wrap((k + 1)))))
        v_vb = ("ptw_vb" + ks)
        v_t = ("ptw_t" + ks)
        v_tc = ("ptw_tc" + ks)
        v_h = ("ptw_h" + ks)
        v_st = ("ptw_st" + ks)
        v_hc = ("ptw_hc" + ks)
        v_ob = ("ptw_ob" + ks)
        v_ow = ("ptw_ow" + ks)
        v_oc = ("ptw_oc" + ks)
        tg_base = [
            xa_air_mk_inst([[v_vb, "i64"]], "l.val.bits", [vp], None, None, None),
            xa_air_mk_inst([[v_t, "i64"]], "l.and", [[sym("var"), v_vb], [sym("imm-i"), 7]], None, None, None),
            xa_air_mk_inst([[v_tc, "b1"]], "l.eq", [[sym("var"), v_t], [sym("imm-i"), 5]], None, None, None)
        ]
        dj = (cons(v_tc, None) if al_num_eq(k, 0) else xa_air_ptw_wrap_disj_ins(v_vb, v_tc, ks, k, 0, None))
        tg_ins = (tg_base if al_num_eq(k, 0) else xa_append_fast(tg_base, tail(dj)))
        tg_c = head(dj)
        b_tg = xa_air_mk_blk(
            bid,
            ("ptw_tg" + ks),
            None,
            xa_air_list_to_vec(tg_ins),
            xa_air_mk_term(
                "br",
                [[sym("var"), tg_c], [sym("blk-ref"), ("ptw_hd" + ks), None], fbref],
                None,
                None
            ),
            None
        )
        b_hd = xa_air_mk_blk(
            al_wrap((bid + 1)),
            ("ptw_hd" + ks),
            None,
            xa_air_list_to_vec(
                [
                    xa_air_mk_inst(
                        [[v_h, "i64"]],
                        "l.load",
                        [[sym("imm-type"), "i64"], vp, [sym("imm-i"), -5]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst([[v_st, "i64"]], "l.and", [[sym("var"), v_h], [sym("imm-i"), 248]], None, None, None),
                    xa_air_mk_inst([[v_hc, "b1"]], "l.eq", [[sym("var"), v_st], [sym("imm-i"), sub]], None, None, None)
                ]
            ),
            xa_air_mk_term(
                "br",
                [[sym("var"), v_hc], [sym("blk-ref"), ("ptw_ow" + ks), None], fbref],
                None,
                None
            ),
            None
        )
        b_ow = xa_air_mk_blk(
            al_wrap((bid + 2)),
            ("ptw_ow" + ks),
            None,
            xa_air_list_to_vec(
                [
                    xa_air_mk_inst([[v_ob, "i64"]], "l.sub", [[sym("var"), v_vb], [sym("imm-i"), 5]], None, None, None),
                    xa_air_mk_inst(
                        [[v_ow, "i64"]],
                        "call.rt",
                        [[sym("imm-sym"), "rt_w1d_vec_writable"], [sym("var"), v_ob]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst([[v_oc, "b1"]], "l.ne", [[sym("var"), v_ow], [sym("imm-i"), 0]], None, None, None)
                ]
            ),
            xa_air_mk_term("br", [[sym("var"), v_oc], [sym("blk-ref"), nxt, None], fbref], None, None),
            None
        )
        return xa_air_ptw_wrap_checks(tail(plist), al_wrap((k + 1)), al_wrap((bid + 3)), wvs, sk, fbref, cons(b_ow, cons(b_hd, cons(b_tg, acc))))

# True when any callee in `cs` is an external tailcall or reaches a candidate already in `ext-tc`.
# local
def xa_air_ptw_has_ext_tc_p(cs, cands, ro_fns, ext_tc):
    if (cs is None):
        return None
    else:
        c = head(cs)
        tag = head(c)
        cn = head(tail(c))
        if ((cn in ext_tc) or (al_eq(tag, sym("tc")) and (not (cn in cands)) and (not (cn in ro_fns)))):
            return True
        else:
            return xa_air_ptw_has_ext_tc_p(tail(cs), cands, ro_fns, ext_tc)

# One fixpoint pass marking candidates in `ks` that can exit via an external `tailcall`.
# local
def xa_air_ptw_ext_tc_step(ks, cands, ro_fns, ext_tc, chg):
    if (ks is None):
        return cons(ext_tc, chg)
    else:
        nm = head(ks)
        if (nm in ext_tc):
            return xa_air_ptw_ext_tc_step(tail(ks), cands, ro_fns, ext_tc, chg)
        else:
            r = cands.get(nm)
            if al_truthy(xa_air_ptw_has_ext_tc_p(r[5], cands, ro_fns, ext_tc)):
                return xa_air_ptw_ext_tc_step(tail(ks), cands, ro_fns, map_put(ext_tc, nm, True), True)
            else:
                return xa_air_ptw_ext_tc_step(tail(ks), cands, ro_fns, ext_tc, chg)

# Compute the closed set of candidates in `cands` that may transitively exit via an external `tailcall` (fails closed).
def xa_air_ptw_ext_tc_set(cands, ro_fns, ext_tc, rounds):
    if (rounds <= 0):
        return cands
    else:
        pr = xa_air_ptw_ext_tc_step(map_keys(cands), cands, ro_fns, ext_tc, None)
        if al_truthy(tail(pr)):
            return xa_air_ptw_ext_tc_set(cands, ro_fns, head(pr), al_wrap((rounds - 1)))
        else:
            return head(pr)

# Collect all parameter and instruction destination names in `blocks` into map `taken` for fresh SSA naming.
# local
def xa_air_brs_taken_insts(insts, i: int, n: int, taken):
    if (i >= n):
        return taken
    else:
        ds = xa_air_inst_dsts(xa_air_v_inst_at(insts, i))
        return xa_air_brs_taken_insts(insts, al_wrap((i + 1)), n, (xa_air_pwf_gc_def_dsts(ds, taken) if pairp(ds) else taken))

# Collect all block parameter and instruction destination names across `blocks[i..nb-1]`.
# local
def xa_air_brs_taken_blks(blocks, i: int, nb: int, taken):
    if (i >= nb):
        return taken
    else:
        blk = al_vec_ref(blocks, i)
        t1 = xa_air_pwf_gc_def_dsts(xa_air_blk_params(blk), taken)
        insts = xa_air_blk_insts(blk)
        return xa_air_brs_taken_blks(blocks, al_wrap((i + 1)), nb, xa_air_brs_taken_insts(insts, 0, xa_air_v_ninsts(insts), t1))

# Build a map from block name to block vector for `blocks[i..nb-1]`.
# local
def xa_air_brs_blk_map(blocks, i: int, nb: int, m):
    if (i >= nb):
        return m
    else:
        blk = al_vec_ref(blocks, i)
        return xa_air_brs_blk_map(blocks, al_wrap((i + 1)), nb, map_put(m, xa_air_blk_name(blk), blk))

# Pick a fresh SSA name `brc_<k>` not in `taken`: returns `(name k1 taken1)`.
# local
def xa_air_brs_fresh(k: int, taken):
    nm = ("brc_" + number_to_string(k))
    if (nm in taken):
        return xa_air_brs_fresh(al_wrap((k + 1)), taken)
    else:
        return [nm, al_wrap((k + 1)), map_put(taken, nm, True)]

# True when `op` is a valid typed operand for an `l.select` arm of type `ty` (`val` or `i64`).
# local
def xa_air_brs_arm_ok_p(op, ty):
    tag = xa_air_v_op_tag(op)
    if al_eq(tag, sym("var")):
        return True
    elif al_equal(ty, "i64"):
        return al_eq(tag, sym("imm-i"))
    elif al_equal(ty, "val"):
        return (al_eq(tag, sym("imm-nil")) or al_eq(tag, sym("imm-t")))
    else:
        return None

# True when `ins` is a pure zero-effect scalar `h.const` (`(i N)`, `nil`, or `t`) safe to hoist into a dominating `br`.
# local
def xa_air_brs_simple_const_p(ins):
    op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    dsts = xa_air_inst_dsts(ins)
    args = xa_air_inst_args(ins)
    return (
        (
            (
                (
                    (
                        (
                            (
                                lambda tag:
                                    (al_eq(tag, sym("imm-i")) or (al_eq(tag, sym("imm-nil")) or al_eq(tag, sym("imm-t"))))
                            )(xa_air_v_op_tag(head(args)))
                            if (tail(args) is None)
                            else None
                        )
                        if pairp(args)
                        else None
                    )
                    if (tail(dsts) is None)
                    else None
                )
                if pairp(dsts)
                else None
            )
            if (xa_air_inst_attrs(ins) is None)
            else None
        )
        if al_equal(op, "h.const")
        else None
    )

# Replace occurrences of `(var old-nm)` with `(var new-nm)` across jump argument list `args`.
# local
def xa_air_brs_subst_args(args, old_nm, new_nm, acc):
    if (args is None):
        return reverse(acc)
    else:
        a = head(args)
        return xa_air_brs_subst_args(tail(args), old_nm, new_nm, cons(
            (
                [sym("var"), new_nm]
                if (al_truthy(xa_air_opt_licm_var_p(a)) and al_equal(xa_air_v_op_arg1(a), old_nm))
                else a
            ),
            acc
        ))

# Count occurrences of `(var nm)` inside operand list `ops` (Stage-0 tail-only worklist).
# local
def xa_air_brs_count_in_ops(ops, nm, acc: int) -> int:
    if (ops is None):
        return acc
    else:
        a = head(ops)
        t0 = xa_air_v_op_tag(a)
        if (al_eq(t0, sym("var")) and al_equal(xa_air_v_op_arg1(a), nm)):
            return xa_air_brs_count_in_ops(tail(ops), nm, al_wrap((acc + 1)))
        elif al_eq(t0, sym("blk-ref")):
            return xa_air_brs_count_in_ops(xa_append_fast(nth(2, a), tail(ops)), nm, acc)
        elif al_eq(t0, sym("sw-arm")):
            return xa_air_brs_count_in_ops(cons(nth(2, a), tail(ops)), nm, acc)
        else:
            return xa_air_brs_count_in_ops(tail(ops), nm, acc)

# Accumulate SSA variable uses across instructions `insts[i..n-1]`.
# local
def xa_air_brs_add_uses_insts(insts, i: int, n: int, uses_m):
    if (i >= n):
        return uses_m
    else:
        return xa_air_brs_add_uses_insts(insts, al_wrap((i + 1)), n, xa_air_r2u64_ucnt_ops(xa_air_inst_args(xa_air_v_inst_at(insts, i)), uses_m))

# Build a function-wide map from SSA variable name to total use count across `blocks[i..nb-1]`.
# local
def xa_air_brs_count_uses_blks(blocks, i: int, nb: int, uses_m):
    if (i >= nb):
        return uses_m
    else:
        blk = al_vec_ref(blocks, i)
        insts = xa_air_blk_insts(blk)
        u1 = xa_air_brs_add_uses_insts(insts, 0, xa_air_v_ninsts(insts), uses_m)
        tm = xa_air_blk_term(blk)
        return xa_air_brs_count_uses_blks(blocks, al_wrap((i + 1)), nb, (u1 if (tm is None) else xa_air_r2u64_ucnt_ops(xa_air_term_args(tm), u1)))

# Resolve branch target `bref` through at most one 0-param non-handler empty or 1-const `(jump J ...)` block,
# refusing to bypass any 1-const block whose defined SSA value is referenced outside its own jump args.
# Returns `(target-name hoisted-insts jump-args k1 taken1)`.
# local
def xa_air_brs_resolve_arm(bref, blk_name, bmap, uses_m, k: int, taken):
    tgt = nth(1, bref)
    args = nth(2, bref)
    b = (bmap.get(tgt) if ((args is None) and (not al_equal(tgt, blk_name))) else None)
    tm = (None if (b is None) else xa_air_blk_term(b))
    tas = (None if (tm is None) else xa_air_term_args(tm))
    if ((not (b is None)) and
        (xa_air_blk_params(b) is None) and
        (not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(b), "handler"))) and
        (not (tm is None)) and
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "jump") and
        pairp(tas) and
        (tail(tas) is None) and
        pairp(head(tas)) and
        al_eq(head(head(tas)), sym("blk-ref")) and
        (not al_equal(nth(1, head(tas)), tgt)) and
        (not al_equal(nth(1, head(tas)), blk_name))):
        jref = head(tas)
        jnm = nth(1, jref)
        jargs = nth(2, jref)
        insts = xa_air_blk_insts(b)
        ni = xa_air_v_ninsts(insts)
        if al_num_eq(ni, 0):
            return [jnm, None, jargs, k, taken]
        elif (al_num_eq(ni, 1) and al_truthy(xa_air_brs_simple_const_p(xa_air_v_inst_at(insts, 0)))):
            ins0 = xa_air_v_inst_at(insts, 0)
            d0 = head(xa_air_inst_dsts(ins0))
            old_nm = xa_air_v_dst_name(d0)
            tot_u = (lambda u: (0 if (u is None) else u))(uses_m.get(old_nm))
            j_u = xa_air_brs_count_in_ops(jargs, old_nm, 0)
            if (not al_num_eq(tot_u, j_u)):
                return [tgt, None, args, k, taken]
            else:
                fr = xa_air_brs_fresh(k, taken)
                nm = nth(0, fr)
                cins = xa_air_mk_inst(
                    [cons(nm, tail(d0))],
                    "h.const",
                    xa_air_inst_args(ins0),
                    xa_air_inst_facts(ins0),
                    xa_air_inst_src(ins0),
                    None
                )
                nargs = xa_air_brs_subst_args(jargs, old_nm, nm, None)
                return [jnm, [cins], nargs, nth(1, fr), nth(2, fr)]
        else:
            return [tgt, None, args, k, taken]
    else:
        return [tgt, None, args, k, taken]

# True when `fs` is a single `fix` fact list (`'(fix)` or `'("fix")`).
# local
def xa_air_brs_fix_only_p(fs):
    return (pairp(fs) and (al_bool((tail(fs) is None)) and al_equal(str(head(fs)), "fix")))

# True when `op` is a `var` in `fix-m` (freshly hoisted `h.const (i N)` with `fix` fact).
# local
def xa_air_brs_is_fix_op_p(op, fix_m):
    return (al_bool((xa_air_v_op_arg1(op) in fix_m)) if al_truthy(xa_air_opt_licm_var_p(op)) else None)

# Record hoisted `(h.const (i N))` var names into `fix-m` so `l.select` safely preserves `(facts fix)`.
# local
def xa_air_brs_mark_fix(cinsts, fix_m):
    if (cinsts is None):
        return fix_m
    else:
        ins = head(cinsts)
        a0 = head(xa_air_inst_args(ins))
        nm = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
        return xa_air_brs_mark_fix(tail(cinsts), (
            map_put(fix_m, nm, True)
            if (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "fix")))
            else fix_m
        ))

# Match `(tps, targs, fargs)` of a same-target `br cond (T targs) (T fargs)` into `(sels rargs k taken)` or nil.
# local
def xa_air_brs_match(cond_op, tps, targs, fargs, ndiff: int, k: int, taken, fix_m, sels, rargs):
    if ((tps is None) and (targs is None) and (fargs is None)):
        return [reverse(sels), reverse(rargs), k, taken]
    elif ((tps is None) or (targs is None) or (fargs is None)):
        return None
    elif al_equal(head(targs), head(fargs)):
        return xa_air_brs_match(cond_op, tail(tps), tail(targs), tail(fargs), ndiff, k, taken, fix_m, sels, cons(head(targs), rargs))
    elif (ndiff >= 2):
        return None
    else:
        p = head(tps)
        ty = xa_air_opt_licm_opstr(nth(1, p))
        pfs = (nth(2, p) if (xa_list_len(p) >= 3) else None)
        ta = head(targs)
        fa = head(fargs)
        both_fix = (
            (xa_air_brs_is_fix_op_p(fa, fix_m) if al_truthy(xa_air_brs_is_fix_op_p(ta, fix_m)) else None)
            if al_equal(ty, "val")
            else None
        )
        facts_ok = (True if (pfs is None) else (xa_air_brs_fix_only_p(pfs) if al_truthy(both_fix) else None))
        if (al_truthy(facts_ok) and
            (al_equal(ty, "val") or al_equal(ty, "i64")) and
            al_truthy(xa_air_brs_arm_ok_p(ta, ty)) and
            al_truthy(xa_air_brs_arm_ok_p(fa, ty))):
            fr = xa_air_brs_fresh(k, taken)
            nm = nth(0, fr)
            sfs = (["fix"] if al_truthy(both_fix) else None)
            ins = xa_air_mk_inst([[nm, ty]], "l.select", [cond_op, ta, fa], sfs, None, None)
            return xa_air_brs_match(cond_op, tail(tps), tail(targs), tail(fargs), al_wrap((ndiff + 1)), nth(1, fr), nth(2, fr), fix_m, cons(ins, sels), cons([sym("var"), nm], rargs))
        else:
            return None

# Append a small list of `h.const`/`l.select` instructions onto `insts` (vector).
# local
def xa_air_brs_append_insts(insts, extra):
    if (extra is None):
        return insts
    else:
        n = xa_air_v_ninsts(insts)
        lst = xa_air_brs_insts_to_list(insts, 0, n, None)
        return xa_air_list_to_vec(xa_append_fast(lst, extra))

# Convert instruction vector `insts[i..n-1]` into a list.
# local
def xa_air_brs_insts_to_list(insts, i: int, n: int, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_air_brs_insts_to_list(insts, al_wrap((i + 1)), n, cons(xa_air_v_inst_at(insts, i), acc))

# Rewrite same-target and 1-const-diamond `(br c T E)` blocks in `blocks[i..nb-1]` to `l.select` + `(jump (J r...))`.
# Same-target `(br c T T)` folds directly to `T` without bypassing `T` (preserving SSA defs inside `T`).
# local
def xa_air_brs_rewrite_blks(blocks, i: int, nb: int, bmap, uses_m, k: int, taken, acc, changed):
    if (i >= nb):
        return cons(changed, xa_air_list_to_vec(reverse(acc)))
    else:
        blk = al_vec_ref(blocks, i)
        bnm = xa_air_blk_name(blk)
        term = xa_air_blk_term(blk)
        targs = (None if (term is None) else xa_air_term_args(term))
        is_br = (
            (
                (
                    (
                        (
                            pairp(nth(1, targs)) and
                            (
                                al_eq(head(nth(1, targs)), sym("blk-ref")) and
                                (pairp(nth(2, targs)) and al_eq(head(nth(2, targs)), sym("blk-ref")))
                            )
                        )
                        if al_truthy(xa_air_opt_licm_var_p(nth(0, targs)))
                        else None
                    )
                    if al_num_eq(xa_list_len(targs), 3)
                    else None
                )
                if al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br")
                else None
            )
            if (not (term is None))
            else None
        )
        raw_same = (al_equal(nth(1, nth(1, targs)), nth(1, nth(2, targs))) if al_truthy(is_br) else None)
        r1 = (None if (not al_truthy(is_br)) else ([nth(1, nth(1, targs)), None, nth(2, nth(1, targs)), k, taken] if al_truthy(raw_same) else xa_air_brs_resolve_arm(nth(1, targs), bnm, bmap, uses_m, k, taken)))
        r2 = (None if (not al_truthy(is_br)) else ([nth(1, nth(2, targs)), None, nth(2, nth(2, targs)), k, taken] if al_truthy(raw_same) else xa_air_brs_resolve_arm(nth(2, targs), bnm, bmap, uses_m, nth(3, r1), nth(4, r1))))
        same_j = (
            (al_equal(nth(0, r1), nth(0, r2)) and al_bool((not al_equal(nth(0, r1), bnm))))
            if al_truthy(is_br)
            else None
        )
        tblk = (bmap.get(nth(0, r1)) if al_truthy(same_j) else None)
        tblk_ok = (
            al_bool((not (tblk is None))) and
            al_bool((not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(tblk), "handler"))))
        )
        fix_m = (
            {}
            if (not al_truthy(tblk_ok))
            else xa_air_brs_mark_fix(nth(1, r2), xa_air_brs_mark_fix(nth(1, r1), {}))
        )
        m = (
            None
            if (not al_truthy(tblk_ok))
            else xa_air_brs_match(nth(0, targs), xa_air_blk_params(tblk), nth(2, r1), nth(2, r2), 0, nth(3, r2), nth(4, r2), fix_m, None, None)
        )
        if (m is None):
            return xa_air_brs_rewrite_blks(blocks, al_wrap((i + 1)), nb, bmap, uses_m, k, taken, cons(blk, acc), changed)
        else:
            extra = xa_append_fast(nth(1, r1), xa_append_fast(nth(1, r2), nth(0, m)))
            ninsts = xa_air_brs_append_insts(xa_air_blk_insts(blk), extra)
            nterm = xa_air_mk_term("jump", [[sym("blk-ref"), nth(0, r1), nth(1, m)]], xa_air_term_src(term), None)
            nblk = xa_air_mk_blk(xa_air_blk_id(blk), bnm, xa_air_blk_params(blk), ninsts, nterm, xa_air_blk_attrs(blk))
            return xa_air_brs_rewrite_blks(blocks, al_wrap((i + 1)), nb, bmap, uses_m, nth(2, m), nth(3, m), cons(nblk, acc), True)

# Fast O(nb) zero-allocation pre-check: true iff `blocks[i..nb-1]` contains at least one `br` terminator.
# local
def xa_air_brs_has_br_p(blocks, i: int, nb: int) -> bool:
    if (i >= nb):
        return None
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, i))
        if ((not (tm is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br")):
            return True
        else:
            return xa_air_brs_has_br_p(blocks, al_wrap((i + 1)), nb)

# Bounded fixpoint driver collapsing cascading same-target and 1-const-diamond branches to `l.select` + `jump`.
# local
def xa_air_opt_br_select_loop(fn, rem: int, any_chg):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if ((rem <= 0) or (nb < 2) or (not al_truthy(xa_air_brs_has_br_p(blocks, 0, nb)))):
        return cons(any_chg, fn)
    else:
        bmap = xa_air_brs_blk_map(blocks, 0, nb, {})
        uses_m = xa_air_brs_count_uses_blks(blocks, 0, nb, {})
        taken = xa_air_brs_taken_blks(blocks, 0, nb, xa_air_pwf_gc_def_dsts(xa_air_fn_params(fn), {}))
        res = xa_air_brs_rewrite_blks(blocks, 0, nb, bmap, uses_m, 0, taken, None, None)
        if al_truthy(head(res)):
            return xa_air_opt_br_select_loop(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, tail(res))), al_wrap((rem - 1)), True)
        else:
            return cons(any_chg, fn)

# Same-target and 1-const-diamond `br` -> `l.select` + `jump` if-conversion so `cmp + l.select` fuses to `cmovcc`/`csel`/`select`.
def xa_air_opt_br_select_fn(fn):
    r1 = xa_air_opt_br_select_loop(fn, 6, None)
    if (not al_truthy(head(r1))):
        return tail(r1)
    else:
        return tail(xa_air_opt_br_select_loop(xa_air_opt_l_fn_core(tail(r1)), 2, None))

# Stage-0 predicate: true when `x` is a 61-bit signed fixnum safe for `fx*` operations.
def xa_air_s3_fixnum_p(x):
    return (
        numberp(x) and
        (
            al_bool((not f64p(x))) and
            (al_bool((x >= -1152921504606846976)) and al_bool((x <= 1152921504606846975)))
        )
    )

# True when `nm` is a parameter of the function entry block (guaranteed to dominate every block including `eb`).
# local
def xa_air_usv_in_params_p(ps, nm):
    if (ps is None):
        return None
    elif al_equal(xa_air_v_dst_name(head(ps)), nm):
        return True
    else:
        return xa_air_usv_in_params_p(tail(ps), nm)

# Scan all cloned blocks `cblks` to verify raw-IV unboxing of `(ivp val (fix))` -> `(sar0 i64)` is 100% closed.
# local
def xa_air_usv_check(cblks, fh, pidx: int, ivp, ivx, sar0, c: int, valtbl, eps):
    fblk = xa_air_opt_loop_find_named(cblks, fh)
    fi = (None if (fblk is None) else xa_air_blk_insts(fblk))
    cmp_r = (None if (fi is None) else xa_air_usv_find_hdr_cmp(fi, 0, al_len(fi), ivx, valtbl, eps))
    m0 = (
        None
        if (cmp_r is None)
        else xa_air_usv_collect_roles(cblks, ivp, c, map_put({}, ivx, True), {}, {})
    )
    if ((cmp_r is None) or (m0 is None)):
        return None
    else:
        bm = nth(0, m0)
        am = nth(1, m0)
        fm = nth(2, m0)
        cid = nth(0, cmp_r)
        if al_truthy(xa_air_usv_all_uses_ok_p(cblks, fh, pidx, ivp, ivx, sar0, cid, bm, am, fm)):
            return [bm, am, fm, cid, nth(1, cmp_r), nth(2, cmp_r), nth(3, cmp_r)]
        else:
            return None

# Find `(l.ge|gt|lt|le ivx lim)` in header `fi` where `lim` is `(i 8*K)` or `(l.val.bits lim_src)` with `lim_src` entry fix param.
# local
def xa_air_usv_find_hdr_cmp(fi: list[Any], i: int, n: int, ivx, valtbl, eps):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(fi, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        if ((al_equal(op, "l.ge") or al_equal(op, "l.gt") or al_equal(op, "l.lt") or al_equal(op, "l.le")) and
            pairp(ds) and
            (tail(ds) is None) and
            al_num_eq(xa_list_len(as_), 2)):
            a0 = nth(0, as_)
            a1 = nth(1, as_)
            sw = (None if (al_eq(xa_air_v_op_tag(a0), sym("var")) and al_equal(xa_air_v_op_arg1(a0), ivx)) else (True if (al_eq(xa_air_v_op_tag(a1), sym("var")) and al_equal(xa_air_v_op_arg1(a1), ivx)) else sym("no")))
            lo = (None if al_eq(sw, sym("no")) else (a0 if al_truthy(sw) else a1))
            if al_eq(sw, sym("no")):
                return xa_air_usv_find_hdr_cmp(fi, al_wrap((i + 1)), n, ivx, valtbl, eps)
            elif (al_eq(xa_air_v_op_tag(lo), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(lo))) and
                al_num_eq((xa_air_v_op_arg1(lo) & 7), 0)):
                return [xa_air_v_dst_name(head(ds)), [sym("imm"), (xa_air_v_op_arg1(lo) >> 3)], sw, op]
            elif al_eq(xa_air_v_op_tag(lo), sym("var")):
                ls = xa_air_usv_find_vbits(fi, 0, i, xa_air_v_op_arg1(lo), valtbl, eps)
                if (ls is None):
                    return xa_air_usv_find_hdr_cmp(fi, al_wrap((i + 1)), n, ivx, valtbl, eps)
                else:
                    return [xa_air_v_dst_name(head(ds)), [sym("val"), ls], sw, op]
            else:
                return xa_air_usv_find_hdr_cmp(fi, al_wrap((i + 1)), n, ivx, valtbl, eps)
        else:
            return xa_air_usv_find_hdr_cmp(fi, al_wrap((i + 1)), n, ivx, valtbl, eps)

# Find `(= (ln i64) (l.val.bits src))` in `fi[0..lim)` where `src` is a function-entry `fix` param.
# local
def xa_air_usv_find_vbits(fi: list[Any], i: int, lim: int, ln, valtbl, eps):
    if (i >= lim):
        return None
    else:
        ins = al_vec_ref(fi, i)
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if (al_equal(str(xa_air_inst_op(ins)), "l.val.bits") and
            pairp(ds) and
            al_equal(xa_air_v_dst_name(head(ds)), ln) and
            pairp(as_) and
            (tail(as_) is None) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            al_truthy(xa_air_usv_in_params_p(eps, xa_air_v_op_arg1(head(as_)))) and
            al_truthy(xa_air_opt_licm_tag_p(xa_air_v_val_facts(xa_air_v_op_arg1(head(as_)), valtbl), "fix"))):
            return xa_air_v_op_arg1(head(as_))
        else:
            return xa_air_usv_find_vbits(fi, al_wrap((i + 1)), lim, ln, valtbl, eps)

# Collect `bits-m` (`l.val.bits ivp`), `add-m` (`l.add b (i c)`), `fix-m` (`l.fix.word n` -> `n`) across `cblks`.
# local
def xa_air_usv_collect_roles(cblks, ivp, c: int, bm, am, fm):
    if (cblks is None):
        return [bm, am, fm]
    else:
        insts = xa_air_blk_insts(head(cblks))
        r = xa_air_usv_col_insts(insts, 0, al_len(insts), ivp, c, bm, am, fm)
        return xa_air_usv_collect_roles(tail(cblks), ivp, c, nth(0, r), nth(1, r), nth(2, r))

# local
def xa_air_usv_col_insts(insts: list[Any], i: int, n: int, ivp, c: int, bm, am, fm):
    if (i >= n):
        return [bm, am, fm]
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        d0 = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        if ((not (d0 is None)) and
            al_equal(op, "l.val.bits") and
            pairp(as_) and
            (tail(as_) is None) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(as_)), ivp)):
            return xa_air_usv_col_insts(insts, al_wrap((i + 1)), n, ivp, c, map_put(bm, d0, True), am, fm)
        elif ((not (d0 is None)) and
            al_equal(op, "l.add") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in bm) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), c)):
            return xa_air_usv_col_insts(insts, al_wrap((i + 1)), n, ivp, c, bm, map_put(am, d0, True), fm)
        elif ((not (d0 is None)) and
            al_equal(op, "l.fix.word") and
            pairp(as_) and
            (tail(as_) is None) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            (xa_air_v_op_arg1(head(as_)) in am)):
            return xa_air_usv_col_insts(insts, al_wrap((i + 1)), n, ivp, c, bm, am, map_put(fm, d0, xa_air_v_op_arg1(head(as_))))
        else:
            return xa_air_usv_col_insts(insts, al_wrap((i + 1)), n, ivp, c, bm, am, fm)

# Verify every use of `ivp`, `bm`, `am`, `fm` in `cblks` is strictly inside allowed IV-unboxing roles.
# local
def xa_air_usv_all_uses_ok_p(cblks, fh, pidx: int, ivp, ivx, sar0, cid, bm, am, fm):
    if (cblks is None):
        return True
    else:
        blk = head(cblks)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        if (al_truthy(xa_air_usv_insts_ok_p(insts, 0, al_len(insts), ivp, sar0, cid, bm, am, fm)) and
            al_truthy(xa_air_usv_term_ok_p(tm, fh, pidx, ivp, bm, am, fm))):
            return xa_air_usv_all_uses_ok_p(tail(cblks), fh, pidx, ivp, ivx, sar0, cid, bm, am, fm)
        else:
            return None

# local
def xa_air_usv_insts_ok_p(insts: list[Any], i: int, n: int, ivp, sar0, cid, bm, am, fm):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        d0 = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        ok = (True if ((not (d0 is None)) and
            ((d0 in bm) or (d0 in am) or (d0 in fm) or al_equal(d0, sar0) or al_equal(d0, cid))) else xa_air_usv_ops_free_p(xa_air_inst_args(ins), ivp, bm, am, fm))
        if al_truthy(ok):
            return xa_air_usv_insts_ok_p(insts, al_wrap((i + 1)), n, ivp, sar0, cid, bm, am, fm)
        else:
            return None

# local
def xa_air_usv_bref_free_p(as_, ivp, bm, am, fm):
    if (as_ is None):
        return True
    elif (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
        al_truthy((
            lambda v:
                (al_equal(v, ivp) or (al_bool((v in bm)) or (al_bool((v in am)) or al_bool((v in fm)))))
        )(xa_air_v_op_arg1(head(as_))))):
        return None
    else:
        return xa_air_usv_bref_free_p(tail(as_), ivp, bm, am, fm)

# local
def xa_air_usv_ops_free_p(as_, ivp, bm, am, fm):
    if (as_ is None):
        return True
    elif (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
        al_truthy((
            lambda v:
                (al_equal(v, ivp) or (al_bool((v in bm)) or (al_bool((v in am)) or al_bool((v in fm)))))
        )(xa_air_v_op_arg1(head(as_))))):
        return None
    elif (al_eq(xa_air_v_op_tag(head(as_)), sym("blk-ref")) and
        (not al_truthy(xa_air_usv_bref_free_p(xa_air_v_op_arg2(head(as_)), ivp, bm, am, fm)))):
        return None
    elif (al_eq(xa_air_v_op_tag(head(as_)), sym("sw-arm")) and
        al_truthy((
            lambda bref:
                al_bool((not (al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) and
                    al_truthy(xa_air_usv_bref_free_p(xa_air_v_op_arg2(bref), ivp, bm, am, fm)))))
        )(xa_air_v_op_arg2(head(as_))))):
        return None
    else:
        return xa_air_usv_ops_free_p(tail(as_), ivp, bm, am, fm)

# local
def xa_air_usv_term_ok_p(tm, fh, pidx: int, ivp, bm, am, fm):
    if (tm is None):
        return True
    else:
        top = str(xa_air_term_op(tm))
        tas = xa_air_term_args(tm)
        if (al_equal(top, "jump") and
            pairp(tas) and
            (tail(tas) is None) and
            al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref")) and
            al_equal(xa_air_v_op_arg1(head(tas)), fh)):
            jargs = xa_air_v_op_arg2(head(tas))
            return (
                (
                    (
                        xa_air_usv_ops_free_p(xa_word_ziv_list_set(jargs, pidx, [sym("imm-i"), 0], None), ivp, bm, am, fm)
                        if (xa_air_v_op_arg1(nth(pidx, jargs)) in fm)
                        else None
                    )
                    if al_eq(xa_air_v_op_tag(nth(pidx, jargs)), sym("var"))
                    else None
                )
                if (pidx < xa_list_len(jargs))
                else None
            )
        else:
            return xa_air_usv_ops_free_p(tas, ivp, bm, am, fm)

# Rewrite cloned loop blocks `cblks` to carry raw `(sar0 i64)` instead of tagged `(ivp val (fix))`.
# local
def xa_air_usv_rw_blks(cblks, fh, pidx: int, sar0, cu: int, cid, lm_op, sw, cmp_op, bm, am, fm, acc):
    if (cblks is None):
        return reverse(acc)
    else:
        blk = head(cblks)
        bn = xa_air_blk_name(blk)
        is_h = al_equal(bn, fh)
        ps = (
            xa_word_ziv_list_set(xa_air_blk_params(blk), pidx, [sar0, "i64"], None)
            if al_truthy(is_h)
            else xa_air_blk_params(blk)
        )
        insts = xa_air_blk_insts(blk)
        ni = xa_air_usv_rw_insts(insts, 0, al_len(insts), sar0, cu, cid, lm_op, sw, cmp_op, bm, am, fm, None)
        tm = xa_air_blk_term(blk)
        ntm = (
            (
                lambda jref:
                    (
                        lambda jargs:
                            (
                                lambda fv:
                                    xa_air_mk_term(
                                        "jump",
                                        [[sym("blk-ref"), fh, xa_word_ziv_list_set(jargs, pidx, [sym("var"), fm.get(fv)], None)]],
                                        xa_air_term_src(tm),
                                        xa_air_term_attrs(tm)
                                    )
                            )(xa_air_v_op_arg1(nth(pidx, jargs)))
                    )(xa_air_v_op_arg2(jref))
            )(head(xa_air_term_args(tm)))
            if ((not (tm is None)) and
                al_equal(str(xa_air_term_op(tm)), "jump") and
                al_truthy((
                    lambda tas:
                        (
                            pairp(tas) and
                            (
                                al_bool((tail(tas) is None)) and
                                (
                                    al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref")) and
                                    al_equal(xa_air_v_op_arg1(head(tas)), fh)
                                )
                            )
                        )
                )(xa_air_term_args(tm))))
            else tm
        )
        return xa_air_usv_rw_blks(tail(cblks), fh, pidx, sar0, cu, cid, lm_op, sw, cmp_op, bm, am, fm, cons(xa_air_mk_blk(xa_air_blk_id(blk), bn, ps, ni, ntm, xa_air_blk_attrs(blk)), acc))

# local
def xa_air_usv_rw_insts(insts: list[Any], i: int, n: int, sar0, cu: int, cid, lm_op, sw, cmp_op, bm, am, fm, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        d0 = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        if ((not (d0 is None)) and ((d0 in bm) or (d0 in fm) or al_equal(d0, sar0))):
            return xa_air_usv_rw_insts(insts, al_wrap((i + 1)), n, sar0, cu, cid, lm_op, sw, cmp_op, bm, am, fm, acc)
        elif ((not (d0 is None)) and (d0 in am)):
            return xa_air_usv_rw_insts(insts, al_wrap((i + 1)), n, sar0, cu, cid, lm_op, sw, cmp_op, bm, am, fm, cons(
                xa_air_mk_inst(
                    ds,
                    "l.add",
                    [[sym("var"), sar0], [sym("imm-i"), cu]],
                    None,
                    xa_air_inst_src(ins),
                    None
                ),
                acc
            ))
        elif ((not (d0 is None)) and al_equal(d0, cid)):
            na = ([lm_op, [sym("var"), sar0]] if al_truthy(sw) else [[sym("var"), sar0], lm_op])
            return xa_air_usv_rw_insts(insts, al_wrap((i + 1)), n, sar0, cu, cid, lm_op, sw, cmp_op, bm, am, fm, cons(xa_air_mk_inst(ds, cmp_op, na, xa_air_inst_facts(ins), xa_air_inst_src(ins), None), acc))
        else:
            return xa_air_usv_rw_insts(insts, al_wrap((i + 1)), n, sar0, cu, cid, lm_op, sw, cmp_op, bm, am, fm, cons(ins, acc))

# local
def xa_air_usv_find_sar0(fi: list[Any], i: int, n: int, ivx):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(fi, i)
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if (al_equal(str(xa_air_inst_op(ins)), "l.sar") and
            pairp(ds) and
            (tail(ds) is None) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), ivx) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            return xa_air_v_dst_name(head(ds))
        else:
            return xa_air_usv_find_sar0(fi, al_wrap((i + 1)), n, ivx)

# Replace `xa-air-opt-loop-unbox-iv-sar` with post-DCE whole-function `xa-air-opt-unbox-sar-fn` that scans every
# `loop-header` block carrying `(ivp val (fix))` with a hoisted `sar0 = (l.sar (l.val.bits ivp) 3)` and single
# dominating entry edge (e.g. BCE fast clone `entry_lf0`), unboxing `(ivp val)` -> `(sar0 i64)` with zero dead-block interference.
# local
def xa_air_usv_collect_preds(blocks: list[Any], b: int, nb: int, hnm, ent_acc, back_acc):
    if (b >= nb):
        return cons(ent_acc, back_acc)
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        tas = (None if (tm is None) else xa_air_term_args(tm))
        hits = xa_air_usv_brefs_to(tas, hnm, 0, None)
        if (hits is None):
            return xa_air_usv_collect_preds(blocks, al_wrap((b + 1)), nb, hnm, ent_acc, back_acc)
        elif (al_equal(str(xa_air_term_op(tm)), "jump") and al_num_eq(xa_list_len(hits), 1)):
            return xa_air_usv_collect_preds(blocks, al_wrap((b + 1)), nb, hnm, ent_acc, cons(cons(b, head(hits)), back_acc))
        else:
            return xa_air_usv_collect_preds(blocks, al_wrap((b + 1)), nb, hnm, cons(cons(b, hits), ent_acc), back_acc)

# Collect all incoming edges targeting `hnm`, including nested `sw-arm` targets (which mark `'sw` so the pass rejects).
# local
def xa_air_usv_brefs_to(tas, hnm, idx: int, acc):
    if (tas is None):
        return reverse(acc)
    else:
        a = head(tas)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("blk-ref")) and al_equal(xa_air_v_op_arg1(a), hnm)):
            return xa_air_usv_brefs_to(tail(tas), hnm, al_wrap((idx + 1)), cons(cons(idx, xa_air_v_op_arg2(a)), acc))
        elif al_eq(tg, sym("sw-arm")):
            bref = xa_air_v_op_arg2(a)
            return xa_air_usv_brefs_to(tail(tas), hnm, al_wrap((idx + 1)), (
                cons(cons(-1, None), acc)
                if ((not al_eq(xa_air_v_op_tag(bref), sym("blk-ref"))) or al_equal(xa_air_v_op_arg1(bref), hnm))
                else acc
            ))
        else:
            return xa_air_usv_brefs_to(tail(tas), hnm, al_wrap((idx + 1)), acc)

# Infer constant positive multiple-of-8 stride `c` across all back-edge jump args at `pidx`, else -1.
# local
def xa_air_usv_infer_stride(backs, blocks: list[Any], pidx: int, ivp, c: int) -> int:
    if (backs is None):
        return c
    else:
        b = head(head(backs))
        jargs = tail(tail(head(backs)))
        arg = (nth(pidx, jargs) if (pidx < xa_list_len(jargs)) else None)
        if ((arg is None) or (not al_eq(xa_air_v_op_tag(arg), sym("var")))):
            return -1
        else:
            st = xa_air_usv_back_step(xa_air_blk_insts(al_vec_ref(blocks, b)), xa_air_v_op_arg1(arg), ivp)
            if ((st <= 8) or (not al_num_eq((st & 7), 0))):
                return -1
            elif ((c > 0) and (not al_num_eq(st, c))):
                return -1
            else:
                return xa_air_usv_infer_stride(tail(backs), blocks, pidx, ivp, st)

# local
def xa_air_usv_back_step(insts: list[Any], fv, ivp) -> int:
    n = al_len(insts)
    fi = xa_word_l_find_def(insts, 0, n, fv)
    fop = ("" if (fi is None) else str(xa_air_inst_op(fi)))
    fas = (None if (fi is None) else xa_air_inst_args(fi))
    if (not (al_equal(fop, "l.fix.word") and
        pairp(fas) and
        (tail(fas) is None) and
        al_eq(xa_air_v_op_tag(head(fas)), sym("var")))):
        return -1
    else:
        ai = xa_word_l_find_def(insts, 0, n, xa_air_v_op_arg1(head(fas)))
        aop = ("" if (ai is None) else str(xa_air_inst_op(ai)))
        aas = (None if (ai is None) else xa_air_inst_args(ai))
        if (not (al_equal(aop, "l.add") and
            al_num_eq(xa_list_len(aas), 2) and
            al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas)))))):
            return -1
        else:
            bi = xa_word_l_find_def(insts, 0, n, xa_air_v_op_arg1(nth(0, aas)))
            bop = ("" if (bi is None) else str(xa_air_inst_op(bi)))
            bas = (None if (bi is None) else xa_air_inst_args(bi))
            if (al_equal(bop, "l.val.bits") and
                pairp(bas) and
                (tail(bas) is None) and
                al_eq(xa_air_v_op_tag(head(bas)), sym("var")) and
                al_equal(xa_air_v_op_arg1(head(bas)), ivp)):
                return xa_air_v_op_arg1(nth(1, aas))
            else:
                return -1

# Scan all `loop-header` blocks post-DCE and unbox `(ivp val (fix))` -> `(sar0 i64)` when safe.
# local
def xa_air_usv_try_hdr(blocks: list[Any], h: int, nb: int, blkidx, valtbl):
    hblk = al_vec_ref(blocks, h)
    hnm = xa_air_blk_name(hblk)
    hps = xa_air_blk_params(hblk)
    hi = xa_air_blk_insts(hblk)
    return xa_air_usv_try_params(blocks, h, nb, hnm, hps, 0, hi, blkidx, valtbl)

# True when block `enm` terminates immediately (`ret` / `tailcall*`) and cannot reach `hnm`.
# local
def xa_air_usv_exit_blk_p(blocks: list[Any], blkidx, enm):
    bid = blkidx.get(enm)
    tm = (None if (bid is None) else xa_air_blk_term(al_vec_ref(blocks, bid)))
    op = ("" if (tm is None) else str(xa_air_term_op(tm)))
    return (
        al_equal(op, "ret") or
        (al_equal(op, "tailcall") or (al_equal(op, "tailcall.u") or al_equal(op, "tailcall.rt")))
    )

# True when `lv` is defined in `blocks` as `(l.val.bits ls)` (matching `lspec = ('val ls)`).
# local
def xa_air_usv_lv_matches_p(blocks: list[Any], b: int, nb: int, lv, lspec):
    if al_eq(head(lspec), sym("imm")):
        return None
    elif (b >= nb):
        return None
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        di = xa_word_l_find_def(insts, 0, al_len(insts), lv)
        if (di is None):
            return xa_air_usv_lv_matches_p(blocks, al_wrap((b + 1)), nb, lv, lspec)
        else:
            as_ = xa_air_inst_args(di)
            return (
                al_equal(str(xa_air_inst_op(di)), "l.val.bits") and
                (
                    pairp(as_) and
                    (
                        al_bool((tail(as_) is None)) and
                        (
                            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
                            al_equal(xa_air_v_op_arg1(head(as_)), nth(1, lspec))
                        )
                    )
                )
            )

# Compute the set of `i64`/`b1` vars in `einsts` whose non-zero/true value is required by `ok` being true
# (unwraps `ok = (l.ne a 0)`, `a = (l.and x y)`, `z = (l.zext i64 b)` in a bounded tail-recursive worklist).
# local
def xa_air_usv_req_set(einsts: list[Any], n: int, wl, seen, fuel: int):
    if ((wl is None) or (fuel <= 0)):
        return seen
    else:
        v = head(wl)
        if (v in seen):
            return xa_air_usv_req_set(einsts, n, tail(wl), seen, fuel)
        else:
            seen1 = map_put(seen, v, True)
            ins = xa_word_l_find_def(einsts, 0, n, v)
            op = ("" if (ins is None) else str(xa_air_inst_op(ins)))
            as_ = (None if (ins is None) else xa_air_inst_args(ins))
            wl1 = (cons(xa_air_v_op_arg1(nth(0, as_)), tail(wl)) if (al_equal(op, "l.ne") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, as_)), 0)) else (cons(xa_air_v_op_arg1(nth(1, as_)), tail(wl)) if (al_equal(op, "l.zext") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) else ((
                lambda w0:
                    (
                        lambda w1:
                            w1
                    )((
                            cons(xa_air_v_op_arg1(nth(1, as_)), w0)
                            if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))
                            else w0
                        ))
            )((
                    cons(xa_air_v_op_arg1(nth(0, as_)), tail(wl))
                    if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))
                    else tail(wl)
                )) if (al_equal(op, "l.and") and al_num_eq(xa_list_len(as_), 2)) else tail(wl))))
            return xa_air_usv_req_set(einsts, n, wl1, seen1, al_wrap((fuel - 1)))

# Verify `hblk` carries `"lv-bce-fh"`, its header branch exits immediately on `iv >= lim` (`ret`/`tailcall*`),
# and `eblk`'s true-arm `br` condition strictly requires `lc = (l.add lv (i c)); cg = (l.gt lc lv)` on the exact
# same `lspec` limit — proving `iv < lim <= INT64_MAX - c`, so tagged `iv + c` can NEVER wrap signed `i64`.
# local
def xa_air_usv_no_ovf_p(blocks: list[Any], blkidx, hblk, eblk, earg_idx: int, cid, lspec, cmp_op, sw, c: int):
    htm = xa_air_blk_term(hblk)
    etm = xa_air_blk_term(eblk)
    htas = (None if (htm is None) else xa_air_term_args(htm))
    etas = (None if (etm is None) else xa_air_term_args(etm))
    ex_arm = (1 if ((not al_truthy(sw)) and al_equal(cmp_op, "l.ge")) else (2 if ((not al_truthy(sw)) and al_equal(cmp_op, "l.lt")) else (1 if (al_truthy(sw) and al_equal(cmp_op, "l.le")) else (2 if (al_truthy(sw) and al_equal(cmp_op, "l.gt")) else -1))))
    cmp_ok = (
        (
            (
                (
                    (
                        (
                            (
                                xa_air_usv_exit_blk_p(blocks, blkidx, xa_air_v_op_arg1(nth(ex_arm, htas)))
                                if al_eq(xa_air_v_op_tag(nth(ex_arm, htas)), sym("blk-ref"))
                                else None
                            )
                            if al_equal(xa_air_v_op_arg1(nth(0, htas)), cid)
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(nth(0, htas)), sym("var"))
                        else None
                    )
                    if al_num_eq(xa_list_len(htas), 3)
                    else None
                )
                if al_equal(str(xa_air_term_op(htm)), "br")
                else None
            )
            if (not (htm is None))
            else None
        )
        if (ex_arm > 0)
        else None
    )
    einsts = xa_air_blk_insts(eblk)
    en = al_len(einsts)
    ok_v = (
        xa_air_v_op_arg1(nth(0, etas))
        if ((not (etm is None)) and
            al_equal(str(xa_air_term_op(etm)), "br") and
            al_num_eq(earg_idx, 1) and
            al_num_eq(xa_list_len(etas), 3) and
            al_eq(xa_air_v_op_tag(nth(0, etas)), sym("var")))
        else None
    )
    req = (None if (ok_v is None) else xa_air_usv_req_set(einsts, en, [ok_v], {}, 64))
    eb_ok = (
        xa_air_usv_eb_has_ovf_chk_p(blocks, einsts, 0, en, c, lspec, req)
        if (not (req is None))
        else None
    )
    return (
        (eb_ok if al_truthy(cmp_ok) else None)
        if al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(hblk), "lv-bce-fh"))
        else None
    )

# True when `einsts` contains `lc = (l.add lv (i c))` followed by `cg = (l.gt lc lv)` with `cg` in `req` and `lv` == `lspec`.
# local
def xa_air_usv_eb_has_ovf_chk_p(blocks: list[Any], einsts: list[Any], i: int, n: int, c: int, lspec, req):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(einsts, i)
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if (al_equal(str(xa_air_inst_op(ins)), "l.add") and
            pairp(ds) and
            (tail(ds) is None) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), c) and
            al_truthy(xa_air_usv_lv_matches_p(blocks, 0, al_len(blocks), xa_air_v_op_arg1(nth(0, as_)), lspec)) and
            al_truthy(xa_air_usv_eb_has_gt_p(einsts, al_wrap((i + 1)), n, xa_air_v_dst_name(head(ds)), xa_air_v_op_arg1(nth(0, as_)), req))):
            return True
        else:
            return xa_air_usv_eb_has_ovf_chk_p(blocks, einsts, al_wrap((i + 1)), n, c, lspec, req)

# local
def xa_air_usv_eb_has_gt_p(einsts: list[Any], i: int, n: int, lc, lv, req):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(einsts, i)
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if (al_equal(str(xa_air_inst_op(ins)), "l.gt") and
            pairp(ds) and
            (tail(ds) is None) and
            (xa_air_v_dst_name(head(ds)) in req) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), lc) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), lv)):
            return True
        else:
            return xa_air_usv_eb_has_gt_p(einsts, al_wrap((i + 1)), n, lc, lv, req)

# local
def xa_air_usv_try_params(blocks: list[Any], h: int, nb: int, hnm, ps, pidx: int, hi: list[Any], blkidx, valtbl):
    if (ps is None):
        return None
    else:
        p = head(ps)
        ivp = xa_air_v_dst_name(p)
        is_fix = (
            xa_air_opt_licm_tag_p(xa_air_v_param_facts(p), "fix")
            if al_equal(str(xa_air_v_param_type(p)), "val")
            else None
        )
        ivx = (xa_air_opt_loop_find_ivx(hi, 0, al_len(hi), ivp) if al_truthy(is_fix) else None)
        sar0 = (None if (ivx is None) else xa_air_usv_find_sar0(hi, 0, al_len(hi), ivx))
        if ((sar0 is None) or
            (not al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, h)), "lv-bce-fh")))):
            return xa_air_usv_try_params(blocks, h, nb, hnm, tail(ps), al_wrap((pidx + 1)), hi, blkidx, valtbl)
        else:
            pr = xa_air_usv_collect_preds(blocks, 0, nb, hnm, None, None)
            ents = head(pr)
            backs = tail(pr)
            c = (
                xa_air_usv_infer_stride(backs, blocks, pidx, ivp, 0)
                if (al_num_eq(xa_list_len(ents), 1) and
                    al_num_eq(xa_list_len(tail(head(ents))), 1) and
                    (head(head(tail(head(ents)))) >= 0) and
                    pairp(backs))
                else -1
            )
            if (c <= 8):
                return xa_air_usv_try_params(blocks, h, nb, hnm, tail(ps), al_wrap((pidx + 1)), hi, blkidx, valtbl)
            else:
                eb = head(head(ents))
                ehit = head(tail(head(ents)))
                earg_idx = head(ehit)
                edps = tail(ehit)
                eblk = al_vec_ref(blocks, eb)
                blist = xa_air_usv_vec_to_list(blocks, 0, nb, eb, None)
                ck = xa_air_usv_check(blist, hnm, pidx, ivp, ivx, sar0, c, valtbl, xa_air_blk_params(blocks[0]))
                if ((ck is None) or
                    (not al_truthy(xa_air_usv_no_ovf_p(blocks, blkidx, al_vec_ref(blocks, h), eblk, earg_idx, nth(3, ck), nth(4, ck), nth(6, ck), nth(5, ck), c))) or
                    (not al_truthy(xa_air_usv_ops_free_p(xa_air_blk_insts_args_all(eblk), ivp, nth(0, ck), nth(1, ck), nth(2, ck))))):
                    return xa_air_usv_try_params(blocks, h, nb, hnm, tail(ps), al_wrap((pidx + 1)), hi, blkidx, valtbl)
                else:
                    b0_b = xa_air_opt_loop_fresh_blk("lv_ub", "", 0, valtbl, {})
                    b0_u = xa_air_opt_loop_fresh_blk("lv_u0", "", 0, valtbl, map_put({}, b0_b, True))
                    tk1 = map_put(map_put({}, b0_b, True), b0_u, True)
                    init_op = nth(pidx, edps)
                    i0 = xa_air_mk_inst([[b0_b, "i64"]], "l.val.bits", [init_op], None, None, None)
                    i1 = xa_air_mk_inst([[b0_u, "i64"]], "l.sar", [[sym("var"), b0_b], [sym("imm-i"), 3]], None, None, None)
                    lspec = nth(4, ck)
                    lm_r = (
                        [[sym("imm-i"), nth(1, lspec)], [i0, i1]]
                        if al_eq(head(lspec), sym("imm"))
                        else (
                            lambda lb:
                                (
                                    lambda lu:
                                        [
                                            [sym("var"), lu],
                                            [
                                                i0,
                                                i1,
                                                xa_air_mk_inst([[lb, "i64"]], "l.val.bits", [[sym("var"), nth(1, lspec)]], None, None, None),
                                                xa_air_mk_inst([[lu, "i64"]], "l.sar", [[sym("var"), lb], [sym("imm-i"), 3]], None, None, None)
                                            ]
                                        ]
                                )(xa_air_opt_loop_fresh_blk("lv_lu", "", 0, valtbl, map_put(tk1, lb, True)))
                        )(xa_air_opt_loop_fresh_blk("lv_lb", "", 0, valtbl, tk1))
                    )
                    etm = xa_air_blk_term(eblk)
                    etas = xa_word_ziv_list_set(
                        xa_air_term_args(etm),
                        earg_idx,
                        [sym("blk-ref"), hnm, xa_word_ziv_list_set(edps, pidx, [sym("var"), b0_u], None)],
                        None
                    )
                    neblk = xa_air_mk_blk(
                        eb,
                        xa_air_blk_name(eblk),
                        xa_air_blk_params(eblk),
                        xa_air_list_to_vec(
                            append(
                                reverse(xa_air_opt_gvn_prefix(xa_air_blk_insts(eblk), 0, al_len(xa_air_blk_insts(eblk)), None)),
                                nth(1, lm_r)
                            )
                        ),
                        xa_air_mk_term(xa_air_term_op(etm), etas, xa_air_term_src(etm), xa_air_term_attrs(etm)),
                        xa_air_blk_attrs(eblk)
                    )
                    rblks = xa_air_usv_rw_blks(blist, hnm, pidx, sar0, (c >> 3), nth(3, ck), nth(0, lm_r), nth(5, ck), nth(6, ck), nth(0, ck), nth(1, ck), nth(2, ck), None)
                    return xa_air_usv_repack_blks(rblks, eb, neblk, 0, nb, None)

# local
def xa_air_usv_vec_to_list(blocks: list[Any], i: int, nb: int, skip: int, acc):
    if (i >= nb):
        return reverse(acc)
    else:
        return xa_air_usv_vec_to_list(blocks, al_wrap((i + 1)), nb, skip, (acc if al_num_eq(i, skip) else cons(al_vec_ref(blocks, i), acc)))

# local
def xa_air_usv_repack_blks(rblks, eb: int, neblk, i: int, nb: int, acc):
    if (i >= nb):
        return xa_air_list_to_vec(reverse(acc))
    elif al_num_eq(i, eb):
        return xa_air_usv_repack_blks(rblks, eb, neblk, al_wrap((i + 1)), nb, cons(neblk, acc))
    else:
        return xa_air_usv_repack_blks(tail(rblks), eb, neblk, al_wrap((i + 1)), nb, cons(head(rblks), acc))

# local
def xa_air_blk_insts_args_all(blk):
    return xa_air_usv_insts_args_loop(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), None)

# local
def xa_air_usv_insts_args_loop(insts: list[Any], i: int, n: int, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_usv_insts_args_loop(insts, al_wrap((i + 1)), n, xa_rev_prepend(xa_air_inst_args(al_vec_ref(insts, i)), acc))

# Public entry: Post-DCE raw-IV unboxing for BCE fast-clone loop headers with hoisted `lv_s* = (l.sar iv 3)`.
def xa_air_opt_unbox_sar_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        blkidx = xa_air_fn_blkidx(fn)
        vt = xa_air_fn_valtbl(fn)
        nb2 = xa_air_usv_scan_hdrs(blocks, 0, nb, blkidx, vt)
        if (nb2 is None):
            return fn
        else:
            return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, nb2))

# local
def xa_air_usv_scan_hdrs(blocks: list[Any], b: int, nb: int, blkidx, vt):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        hit = (
            xa_air_usv_try_hdr(blocks, b, nb, blkidx, vt)
            if al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "loop-header"))
            else None
        )
        if (not (hit is None)):
            return hit
        else:
            return xa_air_usv_scan_hdrs(blocks, al_wrap((b + 1)), nb, blkidx, vt)

# True when no block outside `bset` uses any variable in `dset` (traverses `var`, `blk-ref`, and `sw-arm`).
def xa_air_sbb_no_escape_p(blocks: list[Any], b: int, nb: int, bset, dset):
    if (b >= nb):
        return True
    elif (b in bset):
        return xa_air_sbb_no_escape_p(blocks, al_wrap((b + 1)), nb, bset, dset)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        if (al_truthy(xa_air_sbb_insts_uses_any_p(insts, 0, al_len(insts), dset)) or
            ((not (tm is None)) and al_truthy(xa_air_sbb_ops_uses_any_p(xa_air_term_args(tm), dset)))):
            return None
        else:
            return xa_air_sbb_no_escape_p(blocks, al_wrap((b + 1)), nb, bset, dset)

# local
def xa_air_sbb_ops_uses_any_p(as_, dset):
    if (as_ is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and (xa_air_v_op_arg1(head(as_)) in dset)):
        return True
    elif (al_eq(xa_air_v_op_tag(head(as_)), sym("blk-ref")) and
        al_truthy(xa_air_opt_shl3_any_watched_flat_p(xa_air_v_op_arg2(head(as_)), dset))):
        return True
    elif (al_eq(xa_air_v_op_tag(head(as_)), sym("sw-arm")) and
        al_truthy((
            lambda bref:
                (
                    True
                    if (not al_eq(xa_air_v_op_tag(bref), sym("blk-ref")))
                    else xa_air_opt_shl3_any_watched_flat_p(xa_air_v_op_arg2(bref), dset)
                )
        )(xa_air_v_op_arg2(head(as_))))):
        return True
    else:
        return xa_air_sbb_ops_uses_any_p(tail(as_), dset)

def xa_air_sbb_insts_uses_any_p(insts: list[Any], i: int, n: int, dset):
    if (i >= n):
        return None
    elif al_truthy(xa_air_sbb_ops_uses_any_p(xa_air_inst_args(al_vec_ref(insts, i)), dset)):
        return True
    else:
        return xa_air_sbb_insts_uses_any_p(insts, al_wrap((i + 1)), n, dset)

# Count distinct `(data sym)` LUTs among optional `dconst` moves in `us`.
def xa_air_opt_licm_cnt_opt_dconst(us, opt, seen) -> int:
    if (us is None):
        return al_len(seen)
    else:
        ins = head(us)
        ds = xa_air_inst_dsts(ins)
        dn = (nth(0, head(ds)) if pairp(ds) else None)
        return xa_air_opt_licm_cnt_opt_dconst(tail(us), opt, (
            map_put(seen, xa_air_v_op_arg1(head(xa_air_inst_args(ins))), True)
            if ((not (dn is None)) and (dn in opt) and al_truthy(xa_air_opt_licm_dconst_p(ins)))
            else seen
        ))

# Drop optional `dconst` instructions when a safepoint-bearing loop has > 2 distinct LUTs.
def xa_air_opt_licm_drop_opt_dconst(us, opt, dropped, acc):
    if (us is None):
        return reverse(acc)
    else:
        ins = head(us)
        dn = nth(0, head(xa_air_inst_dsts(ins)))
        drop = al_or(
            (xa_air_opt_licm_dconst_p(ins) if (dn in opt) else None),
            lambda: xa_air_opt_licm_uses_dropped_p(ins, dropped)
        )
        return xa_air_opt_licm_drop_opt_dconst(tail(us), opt, (map_put(dropped, dn, True) if al_truthy(drop) else dropped), (acc if al_truthy(drop) else cons(ins, acc)))

# Depth-0 leaf `(l.sar opnd (i 3))` rewrite: `(i K)`, `(l.shl x 3)` when `fits60(x)`, `(l.shl x K)` when `uw+K <= 63`,
# or safe constant `l.add`/`l.sub` of `(l.shl x 3)` (`uw <= 55`, `|K| <= 2^20`, `(K & 7) == 0`).
# local
def xa_air_s3_try_op0(opnd, def_m, uw_m, valtbl):
    if al_eq(xa_air_v_op_tag(opnd), sym("imm-i")):
        k = xa_air_v_op_arg1(opnd)
        if al_truthy(xa_air_s3_fixnum_p(k)):
            return [sym("imm"), (k >> 3)]
        else:
            return None
    elif al_eq(xa_air_v_op_tag(opnd), sym("var")):
        v = xa_air_v_op_arg1(opnd)
        r0 = xa_air_s3_try_rw(v, def_m, uw_m, valtbl)
        if (not (r0 is None)):
            return r0
        else:
            ins = def_m.get(v)
            if (ins is None):
                return None
            else:
                op = str(xa_air_inst_op(ins))
                as_ = xa_air_inst_args(ins)
                if ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and
                    pairp(as_) and
                    pairp(tail(as_)) and
                    (tail(tail(as_)) is None) and
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                    al_num_eq((xa_air_v_op_arg1(nth(1, as_)) & 7), 0) and
                    (xa_air_v_op_arg1(nth(1, as_)) >= -1048576) and
                    (xa_air_v_op_arg1(nth(1, as_)) <= 1048576)):
                    x = xa_air_s3_shl3_fit(xa_air_v_op_arg1(nth(0, as_)), def_m, uw_m, valtbl)
                    ux = (None if (x is None) else uw_m.get(x))
                    if ((not (ux is None)) and (ux <= 55)):
                        return [sym("bw"), op, [sym("copy"), x], [sym("imm"), (xa_air_v_op_arg1(nth(1, as_)) >> 3)]]
                    else:
                        return None
                else:
                    return None
    else:
        return None

# local
def xa_air_s3_try_op1(opnd, def_m, uw_m, valtbl):
    r0 = xa_air_s3_try_op0(opnd, def_m, uw_m, valtbl)
    if (not (r0 is None)):
        return r0
    elif (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        ins = def_m.get(xa_air_v_op_arg1(opnd))
        if (ins is None):
            return None
        else:
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            if ((al_equal(op, "l.or") or al_equal(op, "l.and") or al_equal(op, "l.xor")) and
                pairp(as_) and
                pairp(tail(as_)) and
                (tail(tail(as_)) is None)):
                ra = xa_air_s3_try_op0(nth(0, as_), def_m, uw_m, valtbl)
                if (ra is None):
                    return None
                else:
                    rb = xa_air_s3_try_op0(nth(1, as_), def_m, uw_m, valtbl)
                    if (rb is None):
                        return None
                    else:
                        return [sym("bw"), op, ra, rb]
            else:
                return None

# Depth-2 non-recursive `(l.sar opnd (i 3))` rewriter.
def xa_air_s3_try_op(opnd, def_m, uw_m, valtbl, depth: int):
    r0 = (
        xa_air_s3_try_op1(opnd, def_m, uw_m, valtbl)
        if (depth <= 1)
        else xa_air_s3_try_op0(opnd, def_m, uw_m, valtbl)
    )
    if ((not (r0 is None)) or (depth <= 1) or (not al_eq(xa_air_v_op_tag(opnd), sym("var")))):
        return r0
    else:
        ins = def_m.get(xa_air_v_op_arg1(opnd))
        if (ins is None):
            return None
        else:
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            if ((al_equal(op, "l.or") or al_equal(op, "l.and") or al_equal(op, "l.xor")) and
                pairp(as_) and
                pairp(tail(as_)) and
                (tail(tail(as_)) is None)):
                ra = xa_air_s3_try_op1(nth(0, as_), def_m, uw_m, valtbl)
                if (ra is None):
                    return None
                else:
                    rb = xa_air_s3_try_op1(nth(1, as_), def_m, uw_m, valtbl)
                    if (rb is None):
                        return None
                    else:
                        return [sym("bw"), op, ra, rb]
            else:
                return None

# Non-recursive depth-2 emitter for rewritten `(l.sar _ 3)` operand `r`.
# local
def xa_air_s3_emit_r0(r, pfx, valtbl, taken, acc):
    if al_eq(head(r), sym("copy")):
        return [[sym("var"), nth(1, r)], acc, taken]
    elif al_eq(head(r), sym("imm")):
        return [[sym("imm-i"), nth(1, r)], acc, taken]
    elif al_eq(head(r), sym("shl")):
        t0 = xa_air_opt_loop_fresh_blk(pfx, "_s", 0, valtbl, taken)
        i0 = xa_air_mk_inst(
            [[t0, "i64"]],
            "l.shl",
            [[sym("var"), nth(1, r)], [sym("imm-i"), nth(2, r)]],
            None,
            None,
            None
        )
        return [[sym("var"), t0], cons(i0, acc), map_put(taken, t0, True)]
    else:
        return None

# local
def xa_air_s3_emit_r1(r, pfx, valtbl, taken, acc):
    if (not al_eq(head(r), sym("bw"))):
        return xa_air_s3_emit_r0(r, pfx, valtbl, taken, acc)
    else:
        ea = xa_air_s3_emit_r0(nth(2, r), (pfx + "l"), valtbl, taken, acc)
        eb = xa_air_s3_emit_r0(nth(3, r), (pfx + "r"), valtbl, nth(2, ea), nth(1, ea))
        t0 = xa_air_opt_loop_fresh_blk(pfx, "_b", 0, valtbl, nth(2, eb))
        i0 = xa_air_mk_inst([[t0, "i64"]], nth(1, r), [nth(0, ea), nth(0, eb)], None, None, None)
        return [[sym("var"), t0], cons(i0, nth(1, eb)), map_put(nth(2, eb), t0, True)]

def xa_air_s3_emit_r(r, pfx, valtbl, taken, acc):
    if (not al_eq(head(r), sym("bw"))):
        return xa_air_s3_emit_r0(r, pfx, valtbl, taken, acc)
    else:
        ea = xa_air_s3_emit_r1(nth(2, r), (pfx + "l"), valtbl, taken, acc)
        eb = xa_air_s3_emit_r1(nth(3, r), (pfx + "r"), valtbl, nth(2, ea), nth(1, ea))
        t0 = xa_air_opt_loop_fresh_blk(pfx, "_b", 0, valtbl, nth(2, eb))
        i0 = xa_air_mk_inst([[t0, "i64"]], nth(1, r), [nth(0, ea), nth(0, eb)], None, None, None)
        return [[sym("var"), t0], cons(i0, nth(1, eb)), map_put(nth(2, eb), t0, True)]

# Non-recursive depth-2 `shl 3`-cancelled operand tree builder & emitter for `xa-air-s3-try-cmp`.
# local
def xa_air_s3_cmp_tree0(v, def_m, uw_m, valtbl):
    s0 = xa_air_s3_shl3_fit(v, def_m, uw_m, valtbl)
    if (not (s0 is None)):
        return [sym("var"), s0]
    else:
        return None

# local
def xa_air_s3_cmp_tree1(v, def_m, uw_m, valtbl):
    s0 = xa_air_s3_cmp_tree0(v, def_m, uw_m, valtbl)
    if (not (s0 is None)):
        return s0
    else:
        ins = def_m.get(v)
        if (ins is None):
            return None
        else:
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            if ((al_equal(op, "l.or") or al_equal(op, "l.and") or al_equal(op, "l.xor")) and
                pairp(as_) and
                pairp(tail(as_)) and
                (tail(tail(as_)) is None) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
                ra = xa_air_s3_cmp_tree0(xa_air_v_op_arg1(nth(0, as_)), def_m, uw_m, valtbl)
                if (ra is None):
                    return None
                else:
                    rb = xa_air_s3_cmp_tree0(xa_air_v_op_arg1(nth(1, as_)), def_m, uw_m, valtbl)
                    if (rb is None):
                        return None
                    else:
                        return [sym("bw"), op, ra, rb]
            else:
                return None

# local
def xa_air_s3_cmp_tree(v, def_m, uw_m, valtbl, depth: int):
    s0 = (
        xa_air_s3_cmp_tree1(v, def_m, uw_m, valtbl)
        if (depth <= 1)
        else xa_air_s3_cmp_tree0(v, def_m, uw_m, valtbl)
    )
    if ((not (s0 is None)) or (depth <= 1)):
        return s0
    else:
        ins = def_m.get(v)
        if (ins is None):
            return None
        else:
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            if ((al_equal(op, "l.or") or al_equal(op, "l.and") or al_equal(op, "l.xor")) and
                pairp(as_) and
                pairp(tail(as_)) and
                (tail(tail(as_)) is None) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
                ra = xa_air_s3_cmp_tree1(xa_air_v_op_arg1(nth(0, as_)), def_m, uw_m, valtbl)
                if (ra is None):
                    return None
                else:
                    rb = xa_air_s3_cmp_tree1(xa_air_v_op_arg1(nth(1, as_)), def_m, uw_m, valtbl)
                    if (rb is None):
                        return None
                    else:
                        return [sym("bw"), op, ra, rb]
            else:
                return None

# local
def xa_air_s3_emit_ct1(ct, pfx, valtbl, taken, acc):
    if al_eq(head(ct), sym("var")):
        return [ct, acc, taken]
    else:
        t0 = xa_air_opt_loop_fresh_blk(pfx, "_c", 0, valtbl, taken)
        i0 = xa_air_mk_inst([[t0, "i64"]], nth(1, ct), [nth(2, ct), nth(3, ct)], None, None, None)
        return [[sym("var"), t0], cons(i0, acc), map_put(taken, t0, True)]

# local
def xa_air_s3_emit_ct(ct, pfx, valtbl, taken, acc):
    if al_eq(head(ct), sym("var")):
        return [ct, acc, taken]
    else:
        ea = xa_air_s3_emit_ct1(nth(2, ct), (pfx + "l"), valtbl, taken, acc)
        eb = xa_air_s3_emit_ct1(nth(3, ct), (pfx + "r"), valtbl, nth(2, ea), nth(1, ea))
        t0 = xa_air_opt_loop_fresh_blk(pfx, "_c", 0, valtbl, nth(2, eb))
        i0 = xa_air_mk_inst([[t0, "i64"]], nth(1, ct), [nth(0, ea), nth(0, eb)], None, None, None)
        return [[sym("var"), t0], cons(i0, nth(1, eb)), map_put(nth(2, eb), t0, True)]

# Try bit-exact `shl 3` cancellation on a `b1` comparison `(l.eq/ne/lt/le/gt/ge a b)`.
def xa_air_s3_try_cmp(ins, op, ds, as_, def_m, uw_m, valtbl, pfx, taken, acc):
    if (not (al_truthy(xa_air_s3_cmp_op_p(op)) and
        pairp(ds) and
        (tail(ds) is None) and
        al_equal(str(xa_air_v_param_type(head(ds))), "b1") and
        pairp(as_) and
        pairp(tail(as_)) and
        (tail(tail(as_)) is None))):
        return None
    else:
        a0 = nth(0, as_)
        a1 = nth(1, as_)
        t0 = xa_air_v_op_tag(a0)
        t1 = xa_air_v_op_tag(a1)
        s0 = (
            xa_air_s3_shl3_fit(xa_air_v_op_arg1(a0), def_m, uw_m, valtbl)
            if al_eq(t0, sym("var"))
            else None
        )
        s1 = (
            xa_air_s3_shl3_fit(xa_air_v_op_arg1(a1), def_m, uw_m, valtbl)
            if al_eq(t1, sym("var"))
            else None
        )
        if ((not (s0 is None)) and (not (s1 is None))):
            return [
                cons(
                    xa_air_mk_inst(
                        ds,
                        op,
                        [[sym("var"), s0], [sym("var"), s1]],
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        None
                    ),
                    acc
                ),
                taken
            ]
        elif ((not (s0 is None)) and
            al_eq(t1, sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) and
            al_num_eq((xa_air_v_op_arg1(a1) & 7), 0)):
            return [
                cons(
                    xa_air_mk_inst(
                        ds,
                        op,
                        [[sym("var"), s0], [sym("imm-i"), (xa_air_v_op_arg1(a1) >> 3)]],
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        None
                    ),
                    acc
                ),
                taken
            ]
        elif ((not (s1 is None)) and
            al_eq(t0, sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))) and
            al_num_eq((xa_air_v_op_arg1(a0) & 7), 0)):
            return [
                cons(
                    xa_air_mk_inst(
                        ds,
                        op,
                        [[sym("imm-i"), (xa_air_v_op_arg1(a0) >> 3)], [sym("var"), s1]],
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        None
                    ),
                    acc
                ),
                taken
            ]
        elif (al_eq(t0, sym("var")) and
            al_eq(t1, sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) and
            (xa_air_v_op_arg1(a1) >= 0) and
            al_num_eq((xa_air_v_op_arg1(a1) & 7), 0)):
            ap = xa_air_s3_and_shl3(xa_air_v_op_arg1(a0), def_m)
            if (not (ap is None)):
                ta = xa_air_opt_loop_fresh_blk(pfx, "_m", 0, valtbl, taken)
                ia = xa_air_mk_inst(
                    [[ta, "i64"]],
                    "l.and",
                    [[sym("var"), head(ap)], [sym("imm-i"), tail(ap)]],
                    None,
                    None,
                    None
                )
                ic = xa_air_mk_inst(
                    ds,
                    op,
                    [[sym("var"), ta], [sym("imm-i"), (xa_air_v_op_arg1(a1) >> 3)]],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    None
                )
                return [cons(ic, cons(ia, acc)), map_put(taken, ta, True)]
            else:
                ct = xa_air_s3_cmp_tree(xa_air_v_op_arg1(a0), def_m, uw_m, valtbl, 2)
                if (ct is None):
                    return None
                else:
                    ec = xa_air_s3_emit_ct(ct, pfx, valtbl, taken, acc)
                    ic = xa_air_mk_inst(
                        ds,
                        op,
                        [nth(0, ec), [sym("imm-i"), (xa_air_v_op_arg1(a1) >> 3)]],
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        None
                    )
                    return [cons(ic, nth(1, ec)), nth(2, ec)]
        else:
            return None

# Map every proven immutable object-length load `(l.load i64 base 3/6)` (guaranteed `0 <= len < 2^56`) to its defining block index `b`.
def xa_air_bp_objlen_def_blk(blocks: list[Any], b: int, nb: int, valtbl, m):
    if (b >= nb):
        return m
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_bp_objlen_def_blk(blocks, al_wrap((b + 1)), nb, valtbl, xa_air_bp_objlen_insts(insts, 0, al_len(insts), b, valtbl, m))

# local
def xa_air_bp_objlen_insts(insts: list[Any], i: int, n: int, b: int, valtbl, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        ok = (
            (
                (
                    (
                        xa_air_opt_licm_vec_len_args_p(as_, valtbl)
                        if al_equal(str(xa_air_v_param_type(head(ds))), "i64")
                        else None
                    )
                    if (tail(ds) is None)
                    else None
                )
                if pairp(ds)
                else None
            )
            if al_equal(str(xa_air_inst_op(ins)), "l.load")
            else None
        )
        return xa_air_bp_objlen_insts(insts, al_wrap((i + 1)), n, b, valtbl, (map_put(m, xa_air_v_dst_name(head(ds)), b) if al_truthy(ok) else m))

# Match single-pred `B2` with no params and exactly `(x2 = l.add x K; c2 = l.ult x2 ln; br c2 B3 Trap)` (`1 <= K <= 16`).
# local
def xa_air_bp_match_b2(blk, x, ln, trap):
    ps = xa_air_blk_params(blk)
    insts = xa_air_blk_insts(blk)
    tm = xa_air_blk_term(blk)
    if (pairp(ps) or
        (not al_num_eq(al_len(insts), 2)) or
        (tm is None) or
        (not al_equal(str(xa_air_term_op(tm)), "br"))):
        return None
    else:
        i0 = insts[0]
        i1 = insts[1]
        d0 = xa_air_inst_dsts(i0)
        d1 = xa_air_inst_dsts(i1)
        a0 = xa_air_inst_args(i0)
        a1 = xa_air_inst_args(i1)
        tas = xa_air_term_args(tm)
        if (al_equal(str(xa_air_inst_op(i0)), "l.add") and
            pairp(d0) and
            (tail(d0) is None) and
            al_num_eq(xa_list_len(a0), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a0)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, a0)), x) and
            al_eq(xa_air_v_op_tag(nth(1, a0)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, a0)))) and
            (xa_air_v_op_arg1(nth(1, a0)) >= 1) and
            (xa_air_v_op_arg1(nth(1, a0)) <= 16) and
            al_equal(str(xa_air_inst_op(i1)), "l.ult") and
            pairp(d1) and
            (tail(d1) is None) and
            al_num_eq(xa_list_len(a1), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, a1)), xa_air_v_dst_name(head(d0))) and
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, a1)), ln) and
            al_num_eq(xa_list_len(tas), 3) and
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, tas)), xa_air_v_dst_name(head(d1))) and
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
            (xa_air_v_op_arg2(nth(1, tas)) is None) and
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
            (xa_air_v_op_arg2(nth(2, tas)) is None) and
            al_equal(xa_air_v_op_arg1(nth(2, tas)), trap)):
            return [
                xa_air_v_op_arg1(nth(1, a0)),
                xa_air_v_dst_name(head(d0)),
                xa_air_v_dst_name(head(d1)),
                xa_air_v_op_arg1(nth(1, tas))
            ]
        else:
            return None

# Insert forward-ordered `extras` (`(list ge dm lm)`) right after `ln`'s definition inside `insts`.
# local
def xa_air_bp_ins_after(insts: list[Any], i: int, n: int, ln, extras, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        hit = (pairp(ds) and (al_bool((tail(ds) is None)) and al_equal(xa_air_v_dst_name(head(ds)), ln)))
        return xa_air_bp_ins_after(insts, al_wrap((i + 1)), n, ln, extras, (xa_rev_prepend(extras, cons(ins, acc)) if al_truthy(hit) else cons(ins, acc)))

# Merge `(x <u len) && (x+K <u len)` same-trap checks (`len` from proven object-length load) into `(x <u max(len-K,0))`.
# local
def xa_air_bp_scan(blocks: list[Any], b: int, nb: int, blkidx, pred_cnt, len_m, valtbl, taken, lim_m, ins_m, edits, chg):
    if (b >= nb):
        return [edits, ins_m, chg]
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        n = al_len(insts)
        tm = xa_air_blk_term(blk)
        if ((n < 1) or (tm is None) or (not al_equal(str(xa_air_term_op(tm)), "br"))):
            return xa_air_bp_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, len_m, valtbl, taken, lim_m, ins_m, edits, chg)
        else:
            last = al_vec_ref(insts, al_wrap((n - 1)))
            ld = xa_air_inst_dsts(last)
            la = xa_air_inst_args(last)
            tas = xa_air_term_args(tm)
            ok1 = (
                al_equal(str(xa_air_inst_op(last)), "l.ult") and
                (
                    pairp(ld) and
                    (
                        al_bool((tail(ld) is None)) and
                        (
                            al_bool(al_num_eq(xa_list_len(la), 2)) and
                            (
                                al_eq(xa_air_v_op_tag(nth(0, la)), sym("var")) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, la)), sym("var")) and
                                    (
                                        al_bool((xa_air_v_op_arg1(nth(1, la)) in len_m)) and
                                        (
                                            al_bool(al_num_eq(xa_list_len(tas), 3)) and
                                            (
                                                al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                                                (
                                                    al_equal(xa_air_v_op_arg1(nth(0, tas)), xa_air_v_dst_name(head(ld))) and
                                                    (
                                                        al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                                                        (
                                                            al_bool((xa_air_v_op_arg2(nth(1, tas)) is None)) and
                                                            (
                                                                al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
                                                                al_bool((xa_air_v_op_arg2(nth(2, tas)) is None))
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
            b2id = (blkidx.get(xa_air_v_op_arg1(nth(1, tas))) if al_truthy(ok1) else None)
            x = (xa_air_v_op_arg1(nth(0, la)) if al_truthy(ok1) else None)
            ln = (xa_air_v_op_arg1(nth(1, la)) if al_truthy(ok1) else None)
            trap = (xa_air_v_op_arg1(nth(2, tas)) if al_truthy(ok1) else None)
            m2 = (
                xa_air_bp_match_b2(al_vec_ref(blocks, b2id), x, ln, trap)
                if ((not (b2id is None)) and (not al_num_eq(b2id, b)) and al_equal(pred_cnt.get(b2id), 1))
                else None
            )
            if ((m2 is None) or
                (not al_truthy(xa_air_sbb_no_escape_p(blocks, 0, nb, map_put({}, b2id, True), map_put(map_put({}, nth(1, m2), True), nth(2, m2), True))))):
                return xa_air_bp_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, len_m, valtbl, taken, lim_m, ins_m, edits, chg)
            else:
                k = nth(0, m2)
                b3nm = nth(3, m2)
                lkey = (ln + ":" + number_to_string(k))
                hit = lim_m.get(lkey)
                lm_nm = (
                    hit
                    if (not (hit is None))
                    else xa_air_opt_loop_fresh_blk(("_bpl_" + ln + "_"), "", k, valtbl, taken)
                )
                ge_nm = (
                    None
                    if (not (hit is None))
                    else xa_air_opt_loop_fresh_blk(("_bpg_" + ln + "_"), "", k, valtbl, map_put(taken, lm_nm, True))
                )
                dm_nm = (
                    None
                    if (not (hit is None))
                    else xa_air_opt_loop_fresh_blk(
                        ("_bpd_" + ln + "_"),
                        "",
                        k,
                        valtbl,
                        map_put(map_put(taken, lm_nm, True), ge_nm, True)
                    )
                )
                tk0 = (
                    taken
                    if (not (hit is None))
                    else map_put(map_put(map_put(taken, lm_nm, True), ge_nm, True), dm_nm, True)
                )
                nc_nm = xa_air_opt_loop_fresh_blk(("_bpc_" + number_to_string(b) + "_"), "", k, valtbl, tk0)
                tk1 = map_put(tk0, nc_nm, True)
                ex = (
                    None
                    if (not (hit is None))
                    else [
                        xa_air_mk_inst([[ge_nm, "b1"]], "l.uge", [[sym("var"), ln], [sym("imm-i"), k]], None, None, None),
                        xa_air_mk_inst([[dm_nm, "i64"]], "l.sub", [[sym("var"), ln], [sym("imm-i"), k]], None, None, None),
                        xa_air_mk_inst(
                            [[lm_nm, "i64"]],
                            "l.select",
                            [[sym("var"), ge_nm], [sym("var"), dm_nm], [sym("imm-i"), 0]],
                            None,
                            None,
                            None
                        )
                    ]
                )
                db = len_m.get(ln)
                ins_m1 = (ins_m if (ex is None) else map_put(ins_m, db, cons(cons(ln, ex), ins_m.get(db))))
                nlast = xa_air_mk_inst(
                    [[nc_nm, "b1"]],
                    "l.ult",
                    [[sym("var"), x], [sym("var"), lm_nm]],
                    xa_air_inst_facts(last),
                    xa_air_inst_src(last),
                    xa_air_inst_attrs(last)
                )
                ninsts = xa_air_list_to_vec(reverse(cons(nlast, xa_air_opt_gvn_prefix(insts, 0, al_wrap((n - 1)), None))))
                ntm = xa_air_mk_term(
                    "br",
                    [[sym("var"), nc_nm], [sym("blk-ref"), b3nm, None], nth(2, tas)],
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                )
                nblk = xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), ninsts, ntm, xa_air_blk_attrs(blk))
                return xa_air_bp_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, len_m, valtbl, tk1, (map_put(lim_m, lkey, lm_nm) if (hit is None) else lim_m), ins_m1, map_put(edits, b, nblk), True)

def xa_air_bp_apply_ins(insts, pairs):
    if (pairs is None):
        return insts
    else:
        return xa_air_bp_apply_ins(xa_air_bp_ins_after(insts, 0, al_len(insts), head(head(pairs)), tail(head(pairs)), None), tail(pairs))

# local
def xa_air_bp_merge(blocks: list[Any], b: int, nb: int, edits, ins_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        b0 = (edits.get(b) if (b in edits) else al_vec_ref(blocks, b))
        ps = ins_m.get(b)
        b1 = (
            b0
            if (ps is None)
            else xa_air_mk_blk(
                xa_air_blk_id(b0),
                xa_air_blk_name(b0),
                xa_air_blk_params(b0),
                xa_air_bp_apply_ins(xa_air_blk_insts(b0), ps),
                xa_air_blk_term(b0),
                xa_air_blk_attrs(b0)
            )
        )
        return xa_air_bp_merge(blocks, al_wrap((b + 1)), nb, edits, ins_m, cons(b1, acc))

# Public entry: Merge consecutive `(x <u len) && (x+K <u len)` same-trap bounds checks on `-O2` functions.
def xa_air_opt_bce_pair_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        if (nb < 3):
            return fn
        else:
            blkidx = xa_air_fn_blkidx(fn)
            vt = xa_air_fn_valtbl(fn)
            len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, {})
            if al_num_eq(al_len(len_m), 0):
                return fn
            else:
                pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, {})
                r = xa_air_bp_scan(blocks, 0, nb, blkidx, pred_cnt, len_m, vt, {}, {}, {}, {}, None)
                if (not al_truthy(nth(2, r))):
                    return fn
                else:
                    return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, xa_air_bp_merge(blocks, 0, nb, nth(0, r), nth(1, r), None)))

# Also expose `xa-air-r1-dom-p`, `xa-air-r1-pure-sink-op-p`, `xa-air-r1-no-val-args-p` for `xa_comp_mod_m4b_b.aln`.
def xa_air_r1_dom_p(a: int, b: int, idom, fuel: int):
    if al_num_eq(a, b):
        return True
    elif ((fuel <= 0) or (b <= 0)):
        return None
    else:
        p = idom.get(b)
        if ((p is None) or al_num_eq(p, b)):
            return None
        else:
            return xa_air_r1_dom_p(a, p, idom, al_wrap((fuel - 1)))

# Minimum signed bit-width `w` (`1..61`) such that `k` lies in `[-2^(w-1), 2^(w-1)-1]` (requires fixnum `k`).
# local
def xa_air_r1_ubits(u: int, w: int) -> int:
    if ((u <= 0) or (w >= 62)):
        return w
    else:
        return xa_air_r1_ubits((u >> 1), al_wrap((w + 1)))

# local
def xa_air_r1_imm_sw(k: int) -> int:
    if al_num_eq(k, 0):
        return 1
    elif (k > 0):
        return al_wrap((xa_air_r1_ubits(k, 0) + 1))
    elif al_num_eq(k, -1):
        return 1
    else:
        return al_wrap((xa_air_r1_ubits(al_wrap((-1 - k)), 0) + 1))

# Operand signed bit-width (`1..63`, or `64` if unknown/unbounded).
# local
def xa_air_r1_op_sw(opnd, sw_m) -> int:
    if al_eq(xa_air_v_op_tag(opnd), sym("imm-i")):
        k = xa_air_v_op_arg1(opnd)
        if al_truthy(xa_air_s3_fixnum_p(k)):
            return xa_air_r1_imm_sw(k)
        else:
            return 64
    elif al_eq(xa_air_v_op_tag(opnd), sym("var")):
        w = sw_m.get(xa_air_v_op_arg1(opnd))
        if (w is None):
            return 64
        else:
            return w
    else:
        return 64

# True when operand is a proven multiple of 8 (`(val & 7) == 0`).
# local
def xa_air_r1_op_m8_p(opnd, m8_m):
    if al_eq(xa_air_v_op_tag(opnd), sym("imm-i")):
        k = xa_air_v_op_arg1(opnd)
        return (al_bool(al_num_eq((k & 7), 0)) if al_truthy(xa_air_s3_fixnum_p(k)) else None)
    elif al_eq(xa_air_v_op_tag(opnd), sym("var")):
        return al_bool((xa_air_v_op_arg1(opnd) in m8_m))
    else:
        return None

# Collect single-dst defs (`def-m`), `(blk . idx)` (`dpos-m`), existing `(l.sar v 3)` lists (`s3e-m`), and shifted
# `(l.sar (l.add b 8*K) 3)` lists (`s3a-m`: `b -> (list (dn K blk idx) ...)`).
# local
def xa_air_r1_scan_blk(insts: list[Any], i: int, n: int, b: int, def_m, dpos_m, s3e_m, s3a_m):
    if (i >= n):
        return [def_m, dpos_m, s3e_m, s3a_m]
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if (not (pairp(ds) and (tail(ds) is None))):
            return xa_air_r1_scan_blk(insts, al_wrap((i + 1)), n, b, def_m, dpos_m, s3e_m, s3a_m)
        else:
            dn = xa_air_v_dst_name(head(ds))
            op = str(xa_air_inst_op(ins))
            is_s3 = (
                al_equal(op, "l.sar") and
                (
                    al_bool(al_num_eq(xa_list_len(as_), 2)) and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                        (
                            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)
                        )
                    )
                )
            )
            v0 = (xa_air_v_op_arg1(nth(0, as_)) if al_truthy(is_s3) else None)
            s3e1 = (map_put(s3e_m, v0, cons([dn, b, i], s3e_m.get(v0))) if al_truthy(is_s3) else s3e_m)
            ai = (def_m.get(v0) if al_truthy(is_s3) else None)
            aas = (
                xa_air_inst_args(ai)
                if ((not (ai is None)) and al_equal(str(xa_air_inst_op(ai)), "l.add"))
                else None
            )
            s3a1 = (
                (
                    lambda bv:
                        map_put(s3a_m, bv, cons([dn, (xa_air_v_op_arg1(nth(1, aas)) >> 3), b, i], s3a_m.get(bv)))
                )(xa_air_v_op_arg1(nth(0, aas)))
                if (al_num_eq(xa_list_len(aas), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas)))) and
                    al_num_eq((xa_air_v_op_arg1(nth(1, aas)) & 7), 0) and
                    (xa_air_v_op_arg1(nth(1, aas)) >= -1024) and
                    (xa_air_v_op_arg1(nth(1, aas)) <= 1024))
                else s3a_m
            )
            return xa_air_r1_scan_blk(insts, al_wrap((i + 1)), n, b, map_put(def_m, dn, ins), map_put(dpos_m, dn, cons(b, i)), s3e1, s3a1)

def xa_air_r1_scan_blks(blocks: list[Any], b: int, nb: int, def_m, dpos_m, s3e_m, s3a_m):
    if (b >= nb):
        return [def_m, dpos_m, s3e_m, s3a_m]
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        r = xa_air_r1_scan_blk(insts, 0, al_len(insts), b, def_m, dpos_m, s3e_m, s3a_m)
        return xa_air_r1_scan_blks(blocks, al_wrap((b + 1)), nb, nth(0, r), nth(1, r), nth(2, r), nth(3, r))

# Compute signed bit-width `sw` (`1..63`, else `64`) and `m8` flag for one `i64` instruction.
# local
def xa_air_r1_inst_sw_m8(op, as_, sw_m, m8_m, vt):
    na = xa_list_len(as_)
    if (al_equal(op, "l.sext") and
        al_num_eq(na, 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
        ty = str(xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), vt))
        return cons(
            (32 if al_equal(ty, "i32") else (16 if al_equal(ty, "i16") else (8 if al_equal(ty, "i8") else 64))),
            None
        )
    elif (al_equal(op, "l.zext") and
        al_num_eq(na, 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
        ty = str(xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), vt))
        return cons(
            (33 if al_equal(ty, "i32") else (17 if al_equal(ty, "i16") else (9 if al_equal(ty, "i8") else (2 if al_equal(ty, "b1") else 64)))),
            None
        )
    elif (al_equal(op, "l.sar") and
        al_num_eq(na, 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))):
        k = xa_air_v_op_arg1(nth(1, as_))
        w0 = xa_air_r1_op_sw(nth(0, as_), sw_m)
        return cons(
            ((lambda w1: (1 if (w1 < 1) else w1))(al_wrap((w0 - k))) if ((k >= 1) and (k <= 63)) else 64),
            None
        )
    elif (al_equal(op, "l.shr") and
        al_num_eq(na, 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))):
        k = xa_air_v_op_arg1(nth(1, as_))
        return cons((al_wrap((65 - k)) if ((k >= 2) and (k <= 63)) else 64), None)
    elif (al_equal(op, "l.val.bits") and
        al_num_eq(na, 1) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))):
        fs = xa_air_v_val_facts(xa_air_v_op_arg1(nth(0, as_)), vt)
        is_fix = xa_air_opt_tags_has_p(fs, "fix")
        rg = (xa_air_opt_bw_range_fact(fs) if al_truthy(is_fix) else None)
        sw = (
            (
                lambda wa, wb:
                    (wa if (wa >= wb) else wb)
            )(xa_air_r1_imm_sw(al_wrap((head(rg) * 8))), xa_air_r1_imm_sw(al_wrap((tail(rg) * 8))))
            if ((not (rg is None)) and
                al_truthy(xa_air_s3_fixnum_p(head(rg))) and
                al_truthy(xa_air_s3_fixnum_p(tail(rg))) and
                (head(rg) >= -1000000000000) and
                (tail(rg) <= 1000000000000))
            else 64
        )
        return cons(sw, is_fix)
    elif (al_equal(op, "l.mul") and
        al_num_eq(na, 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))):
        k = xa_air_v_op_arg1(nth(1, as_))
        wk = xa_air_r1_imm_sw(k)
        wa = xa_air_r1_op_sw(nth(0, as_), sw_m)
        return cons(
            (al_wrap((wa + wk)) if ((wa <= 62) and (al_wrap((wa + wk)) <= 63)) else 64),
            (True if al_num_eq((k & 7), 0) else xa_air_r1_op_m8_p(nth(0, as_), m8_m))
        )
    elif ((al_equal(op, "l.rem") or al_equal(op, "l.urem")) and
        al_num_eq(na, 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))):
        d = xa_air_v_op_arg1(nth(1, as_))
        return cons((xa_air_r1_imm_sw(d) if ((d >= 1) and (d <= 1073741823)) else 64), None)
    elif (al_equal(op, "l.select") and al_num_eq(na, 3)):
        wa = xa_air_r1_op_sw(nth(1, as_), sw_m)
        wb = xa_air_r1_op_sw(nth(2, as_), sw_m)
        m8 = (
            xa_air_r1_op_m8_p(nth(2, as_), m8_m)
            if al_truthy(xa_air_r1_op_m8_p(nth(1, as_), m8_m))
            else None
        )
        return cons(((wa if (wa >= wb) else wb) if ((wa <= 63) and (wb <= 63)) else 64), m8)
    elif (al_equal(op, "l.shl") and
        al_num_eq(na, 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))):
        k = xa_air_v_op_arg1(nth(1, as_))
        w0 = xa_air_r1_op_sw(nth(0, as_), sw_m)
        return cons(
            (al_wrap((w0 + k)) if ((k >= 1) and (k <= 30) and (al_wrap((w0 + k)) <= 63)) else 64),
            (al_bool((k >= 3)) and al_bool((k <= 63)))
        )
    elif (al_equal(op, "l.and") and al_num_eq(na, 2)):
        m8 = al_or(xa_air_r1_op_m8_p(nth(0, as_), m8_m), lambda: xa_air_r1_op_m8_p(nth(1, as_), m8_m))
        k1 = (
            xa_air_v_op_arg1(nth(1, as_))
            if (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))
            else -1
        )
        w = (
            xa_air_r1_imm_sw(k1)
            if (k1 >= 0)
            else (
                lambda wa, wb:
                    ((wa if (wa >= wb) else wb) if ((wa <= 63) and (wb <= 63)) else 64)
            )(xa_air_r1_op_sw(nth(0, as_), sw_m), xa_air_r1_op_sw(nth(1, as_), sw_m))
        )
        return cons(w, m8)
    elif ((al_equal(op, "l.or") or al_equal(op, "l.xor")) and al_num_eq(na, 2)):
        wa = xa_air_r1_op_sw(nth(0, as_), sw_m)
        wb = xa_air_r1_op_sw(nth(1, as_), sw_m)
        m8 = (
            xa_air_r1_op_m8_p(nth(1, as_), m8_m)
            if al_truthy(xa_air_r1_op_m8_p(nth(0, as_), m8_m))
            else None
        )
        return cons(((wa if (wa >= wb) else wb) if ((wa <= 63) and (wb <= 63)) else 64), m8)
    elif ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and al_num_eq(na, 2)):
        wa = xa_air_r1_op_sw(nth(0, as_), sw_m)
        wb = xa_air_r1_op_sw(nth(1, as_), sw_m)
        m8 = (
            xa_air_r1_op_m8_p(nth(1, as_), m8_m)
            if al_truthy(xa_air_r1_op_m8_p(nth(0, as_), m8_m))
            else None
        )
        return cons((al_wrap(((wa if (wa >= wb) else wb) + 1)) if ((wa <= 61) and (wb <= 61)) else 64), m8)
    else:
        return cons(64, None)

# local
def xa_air_r1_prop_blk(insts: list[Any], i: int, n: int, sw_m, m8_m, vt):
    if (i >= n):
        return cons(sw_m, m8_m)
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        if (not (pairp(ds) and (tail(ds) is None) and al_equal(str(xa_air_v_param_type(head(ds))), "i64"))):
            return xa_air_r1_prop_blk(insts, al_wrap((i + 1)), n, sw_m, m8_m, vt)
        else:
            dn = xa_air_v_dst_name(head(ds))
            r = xa_air_r1_inst_sw_m8(str(xa_air_inst_op(ins)), xa_air_inst_args(ins), sw_m, m8_m, vt)
            w = head(r)
            m8 = tail(r)
            old = sw_m.get(dn)
            sw1 = (map_put(sw_m, dn, w) if ((w < 64) and ((old is None) or (w < old))) else sw_m)
            m81 = (map_put(m8_m, dn, True) if al_truthy(m8) else m8_m)
            return xa_air_r1_prop_blk(insts, al_wrap((i + 1)), n, sw1, m81, vt)

def xa_air_r1_prop_blks(blocks: list[Any], b: int, nb: int, sw_m, m8_m, vt):
    if (b >= nb):
        return cons(sw_m, m8_m)
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        r = xa_air_r1_prop_blk(insts, 0, al_len(insts), sw_m, m8_m, vt)
        return xa_air_r1_prop_blks(blocks, al_wrap((b + 1)), nb, head(r), tail(r), vt)

# Collect per-block incoming `blk-ref` edge arg lists (`in-m`: `bid -> (list args ...)`), marking `'sw` if `sw-arm`.
# local
def xa_air_r1_in_ops(tas, blkidx, in_m):
    if (tas is None):
        return in_m
    else:
        a = head(tas)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("blk-ref")):
            tid = blkidx.get(xa_air_v_op_arg1(a))
            return xa_air_r1_in_ops(tail(tas), blkidx, (
                in_m
                if ((tid is None) or al_eq(in_m.get(tid), sym("sw")))
                else map_put(in_m, tid, cons(xa_air_v_op_arg2(a), in_m.get(tid)))
            ))
        elif al_eq(tg, sym("sw-arm")):
            br = xa_air_v_op_arg2(a)
            tid = (blkidx.get(xa_air_v_op_arg1(br)) if al_eq(xa_air_v_op_tag(br), sym("blk-ref")) else None)
            return xa_air_r1_in_ops(tail(tas), blkidx, (in_m if (tid is None) else map_put(in_m, tid, sym("sw"))))
        else:
            return xa_air_r1_in_ops(tail(tas), blkidx, in_m)

def xa_air_r1_collect_in(blocks: list[Any], b: int, nb: int, blkidx, in_m):
    if (b >= nb):
        return in_m
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, b))
        return xa_air_r1_collect_in(blocks, al_wrap((b + 1)), nb, blkidx, (in_m if (tm is None) else xa_air_r1_in_ops(xa_air_term_args(tm), blkidx, in_m)))

# Compute max signed width across all incoming edge args at param index `pi` (ignoring self-loops `arg == pnm`).
# local
def xa_air_r1_bparam_sw(edges, pi: int, pnm, sw_m, mx: int) -> int:
    if (edges is None):
        return mx
    else:
        as_ = head(edges)
        a = (nth(pi, as_) if (pi < xa_list_len(as_)) else None)
        if (a is None):
            return 64
        elif (al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(xa_air_v_op_arg1(a), pnm)):
            return xa_air_r1_bparam_sw(tail(edges), pi, pnm, sw_m, mx)
        else:
            w = xa_air_r1_op_sw(a, sw_m)
            if (w >= 64):
                return 64
            else:
                return xa_air_r1_bparam_sw(tail(edges), pi, pnm, sw_m, (w if (w > mx) else mx))

# local
def xa_air_r1_prop_bps_one(ps, pi: int, edges, sw_m):
    if (ps is None):
        return sw_m
    else:
        p = head(ps)
        pnm = xa_air_v_dst_name(p)
        pty = str(xa_air_v_param_type(p))
        if (not al_equal(pty, "i64")):
            return xa_air_r1_prop_bps_one(tail(ps), al_wrap((pi + 1)), edges, sw_m)
        else:
            w = xa_air_r1_bparam_sw(edges, pi, pnm, sw_m, 0)
            return xa_air_r1_prop_bps_one(tail(ps), al_wrap((pi + 1)), edges, (map_put(sw_m, pnm, w) if ((w >= 1) and (w <= 63)) else sw_m))

def xa_air_r1_prop_bparams(blocks: list[Any], b: int, nb: int, in_m, sw_m):
    if (b >= nb):
        return sw_m
    else:
        ps = xa_air_blk_params(al_vec_ref(blocks, b))
        es = in_m.get(b)
        if (al_num_eq(b, 0) or (ps is None) or (es is None) or al_eq(es, sym("sw"))):
            return xa_air_r1_prop_bparams(blocks, al_wrap((b + 1)), nb, in_m, sw_m)
        else:
            return xa_air_r1_prop_bparams(blocks, al_wrap((b + 1)), nb, in_m, xa_air_r1_prop_bps_one(ps, 0, es, sw_m))

# Count total var uses (`1` vs `2` = multi-use) and per-block var use sets (`buse-m`: `bid -> map(var -> t)`).
# local
def xa_air_r1_ucnt_bargs(as_, ucnt, bm):
    if (as_ is None):
        return cons(ucnt, bm)
    else:
        a = head(as_)
        if al_eq(xa_air_v_op_tag(a), sym("var")):
            v = xa_air_v_op_arg1(a)
            c = ucnt.get(v)
            return xa_air_r1_ucnt_bargs(tail(as_), map_put(ucnt, v, (1 if (c is None) else 2)), map_put(bm, v, True))
        else:
            return xa_air_r1_ucnt_bargs(tail(as_), ucnt, bm)

# local
def xa_air_r1_ucnt_ops(as_, ucnt, bm):
    if (as_ is None):
        return cons(ucnt, bm)
    else:
        a = head(as_)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("var")):
            v = xa_air_v_op_arg1(a)
            c = ucnt.get(v)
            return xa_air_r1_ucnt_ops(tail(as_), map_put(ucnt, v, (1 if (c is None) else 2)), map_put(bm, v, True))
        elif al_eq(tg, sym("blk-ref")):
            r = xa_air_r1_ucnt_bargs(xa_air_v_op_arg2(a), ucnt, bm)
            return xa_air_r1_ucnt_ops(tail(as_), head(r), tail(r))
        elif al_eq(tg, sym("sw-arm")):
            br = xa_air_v_op_arg2(a)
            r = (
                xa_air_r1_ucnt_bargs(xa_air_v_op_arg2(br), ucnt, bm)
                if al_eq(xa_air_v_op_tag(br), sym("blk-ref"))
                else cons(ucnt, bm)
            )
            return xa_air_r1_ucnt_ops(tail(as_), head(r), tail(r))
        else:
            return xa_air_r1_ucnt_ops(tail(as_), ucnt, bm)

# local
def xa_air_r1_ucnt_insts(insts: list[Any], i: int, n: int, ucnt, bm):
    if (i >= n):
        return cons(ucnt, bm)
    else:
        r = xa_air_r1_ucnt_ops(xa_air_inst_args(al_vec_ref(insts, i)), ucnt, bm)
        return xa_air_r1_ucnt_insts(insts, al_wrap((i + 1)), n, head(r), tail(r))

def xa_air_r1_ucnt_blks(blocks: list[Any], b: int, nb: int, ucnt, buse_m):
    if (b >= nb):
        return cons(ucnt, buse_m)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        r0 = xa_air_r1_ucnt_insts(insts, 0, al_len(insts), ucnt, {})
        r1 = (r0 if (tm is None) else xa_air_r1_ucnt_ops(xa_air_term_args(tm), head(r0), tail(r0)))
        return xa_air_r1_ucnt_blks(blocks, al_wrap((b + 1)), nb, head(r1), map_put(buse_m, b, tail(r1)))

# Map `var -> single-pred true-branch block id` for `(br (l.ult var L) T F)` where `0 < L < 2^56` (`len-m` or imm).
# NOTE: `ult-m` is used strictly to prove `0 <= var < 2^56` (no 64-bit signed overflow on small `+k`), NEVER as an object bound!
# local
def xa_air_r1_collect_ult(blocks: list[Any], b: int, nb: int, blkidx, pred_cnt, len_m, ult_m):
    if (b >= nb):
        return ult_m
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        n = al_len(insts)
        tm = xa_air_blk_term(blk)
        if ((n < 1) or (tm is None) or (not al_equal(str(xa_air_term_op(tm)), "br"))):
            return xa_air_r1_collect_ult(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, len_m, ult_m)
        else:
            last = al_vec_ref(insts, al_wrap((n - 1)))
            ld = xa_air_inst_dsts(last)
            la = xa_air_inst_args(last)
            tas = xa_air_term_args(tm)
            lim_ok = (
                (
                    True
                    if (al_eq(xa_air_v_op_tag(nth(1, la)), sym("var")) and (xa_air_v_op_arg1(nth(1, la)) in len_m))
                    else (
                        (
                            (
                                al_bool((xa_air_v_op_arg1(nth(1, la)) > 0)) and
                                al_bool((xa_air_v_op_arg1(nth(1, la)) < 72057594037927936))
                            )
                            if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, la))))
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(nth(1, la)), sym("imm-i"))
                        else None
                    )
                )
                if al_num_eq(xa_list_len(la), 2)
                else None
            )
            ok = (
                (
                    (
                        (
                            (
                                (
                                    (
                                        al_bool(al_num_eq(xa_list_len(tas), 3)) and
                                        (
                                            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                                            (
                                                al_equal(xa_air_v_op_arg1(nth(0, tas)), xa_air_v_dst_name(head(ld))) and
                                                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))
                                            )
                                        )
                                    )
                                    if al_truthy(lim_ok)
                                    else None
                                )
                                if al_eq(xa_air_v_op_tag(nth(0, la)), sym("var"))
                                else None
                            )
                            if al_num_eq(xa_list_len(la), 2)
                            else None
                        )
                        if (tail(ld) is None)
                        else None
                    )
                    if pairp(ld)
                    else None
                )
                if al_equal(str(xa_air_inst_op(last)), "l.ult")
                else None
            )
            tid = (blkidx.get(xa_air_v_op_arg1(nth(1, tas))) if al_truthy(ok) else None)
            vx = (xa_air_v_op_arg1(nth(0, la)) if al_truthy(ok) else None)
            ult1 = (
                map_put(ult_m, vx, tid)
                if ((not (tid is None)) and al_equal(pred_cnt.get(tid), 1) and (not (vx in ult_m)))
                else ult_m
            )
            return xa_air_r1_collect_ult(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, len_m, ult1)

# True when `v` is proven `0 <= v < obj_len < 2^56` at block `b` via a dominating single-pred `l.ult` true branch.
# local
def xa_air_r1_ult_dom_p(v, b: int, ult_m, idom, nb: int):
    tb = ult_m.get(v)
    return (xa_air_r1_dom_p(tb, b, idom, nb) if (not (tb is None)) else None)

# Look up an existing dominating `(l.sar v 3)` result before `(b, idx)` without extending live ranges across unrelated blocks.
# local
def xa_air_r1_dom_s3_list(es, b: int, idx: int, self_dn, ctx):
    if (es is None):
        return None
    else:
        e = head(es)
        dn = nth(0, e)
        db = nth(1, e)
        di = nth(2, e)
        idom = ctx[4]
        nb = ctx[6]
        buse_m = ctx[8]
        pred_cnt = ctx[9]
        dom_ok = (
            (al_bool((di < idx)) if al_num_eq(db, b) else xa_air_r1_dom_p(db, b, idom, nb))
            if (not al_equal(dn, self_dn))
            else None
        )
        near_ok = (
            al_bool(al_num_eq(db, b)) or
            (
                al_bool(al_num_eq(db, 0)) or
                (al_bool((dn in buse_m.get(b))) or (al_equal(idom.get(b), db) and al_equal(pred_cnt.get(b), 1)))
            )
        )
        if (al_truthy(dom_ok) and al_truthy(near_ok)):
            return dn
        else:
            return xa_air_r1_dom_s3_list(tail(es), b, idx, self_dn, ctx)

# local
def xa_air_r1_dom_s3(v, b: int, idx: int, self_dn, ctx):
    return xa_air_r1_dom_s3_list(ctx[3].get(v), b, idx, self_dn, ctx)

# local
def xa_air_r1_dom_s3a_list(es, k: int, b: int, idx: int, self_dn, ctx):
    if (es is None):
        return None
    else:
        e = head(es)
        s1 = nth(0, e)
        k1 = nth(1, e)
        db = nth(2, e)
        di = nth(3, e)
        dk = al_wrap((k - k1))
        dom_ok = (
            (al_bool((di < idx)) if al_num_eq(db, b) else xa_air_r1_dom_p(db, b, ctx[4], ctx[6]))
            if (not al_equal(s1, self_dn))
            else None
        )
        if (al_truthy(dom_ok) and
            (dk >= 1) and
            (dk <= 16) and
            al_truthy(xa_air_r1_ult_dom_p(s1, b, ctx[5], ctx[4], ctx[6]))):
            return [sym("bin"), "l.add", [sym("var"), s1], [sym("imm"), dk]]
        else:
            return xa_air_r1_dom_s3a_list(tail(es), k, b, idx, self_dn, ctx)

# Non-recursive depth-3 `(l.sar opnd 3)` planner (`ctx = [def-m sw-m m8-m s3e-m idom ult-m nb ucnt buse-m pred-cnt]`).
# local
def xa_air_r1_plan0(opnd, b: int, idx: int, self_dn, ctx, allow_dom: int):
    if al_eq(xa_air_v_op_tag(opnd), sym("imm-i")):
        k = xa_air_v_op_arg1(opnd)
        if al_truthy(xa_air_s3_fixnum_p(k)):
            return [sym("imm"), (k >> 3)]
        else:
            return None
    elif al_eq(xa_air_v_op_tag(opnd), sym("var")):
        v = xa_air_v_op_arg1(opnd)
        def_m = ctx[0]
        sw_m = ctx[1]
        ins = def_m.get(v)
        op = ("" if (ins is None) else str(xa_air_inst_op(ins)))
        as_ = (None if (ins is None) else xa_air_inst_args(ins))
        if (al_equal(op, "l.shl") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))):
            x = xa_air_v_op_arg1(nth(0, as_))
            k = xa_air_v_op_arg1(nth(1, as_))
            wx = xa_air_r1_op_sw(nth(0, as_), sw_m)
            if (al_num_eq(k, 3) and (wx <= 61)):
                return [sym("var"), x]
            elif ((k > 3) and (k <= 60) and (al_wrap((wx + k)) <= 64)):
                return [sym("shl"), x, al_wrap((k - 3))]
            else:
                return None
        elif ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and
            al_num_eq(xa_list_len(as_), 2) and
            al_equal(ctx[7].get(v), 1) and
            ((al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) or
                (al_equal(op, "l.add") and
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))))):
            swp = al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i"))
            vop = (nth(1, as_) if al_truthy(swp) else nth(0, as_))
            iop = (nth(0, as_) if al_truthy(swp) else nth(1, as_))
            ik = xa_air_v_op_arg1(iop)
            if (not (al_truthy(xa_air_s3_fixnum_p(ik)) and
                al_num_eq((ik & 7), 0) and
                (ik >= -8388608) and
                (ik <= 8388608))):
                return None
            else:
                bv = xa_air_v_op_arg1(vop)
                k = (ik >> 3)
                s = xa_air_r1_dom_s3(bv, b, idx, self_dn, ctx)
                narrow_ok = (al_bool((bv in ctx[2])) and al_bool((xa_air_r1_op_sw(vop, ctx[1]) <= 61)))
                if ((not (s is None)) and
                    (al_truthy(narrow_ok) or al_truthy(xa_air_r1_ult_dom_p(s, b, ctx[5], ctx[4], ctx[6])))):
                    return [sym("bin"), op, [sym("var"), s], [sym("imm"), k]]
                elif al_equal(op, "l.add"):
                    return xa_air_r1_dom_s3a_list(ctx[10].get(bv), k, b, idx, self_dn, ctx)
                else:
                    return None
        elif al_num_eq(allow_dom, 1):
            s = xa_air_r1_dom_s3(v, b, idx, self_dn, ctx)
            if (s is None):
                return None
            else:
                return [sym("var"), s]
        else:
            return None
    else:
        return None

# Allow 1-op bitwise `l.and`/`l.or`/`l.xor` of `(l.shl x 3)` + `(i 8*M)` unconditionally (even multi-use: same cost
# as `l.sar` and kills `l.shl`/`l.and` once all `l.sar`s fold!); multi-op / arithmetic trees require single-use `ucnt == 1`.
# local
def xa_air_r1_cheap_bw_p(op, as_, ctx):
    return (
        (
            (
                (
                    al_bool((not (xa_air_r1_shl3_var(nth(0, as_), ctx[0], ctx[1]) is None)))
                    if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))
                    else None
                )
                if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))
                else None
            )
            if al_num_eq(xa_list_len(as_), 2)
            else None
        )
        if (al_equal(op, "l.and") or al_equal(op, "l.or") or al_equal(op, "l.xor"))
        else None
    )

# local
def xa_air_r1_bin_ok_p(v, op, as_, ctx):
    u = ctx[7].get(v)
    return (
        al_or(
            xa_air_r1_cheap_bw_p(op, as_, ctx),
            lambda: al_or(
                ((xa_air_r1_shl_imm_add_p(op, as_, ctx) if (u <= 4) else None) if (not (u is None)) else None),
                lambda: (
                    True
                    if ((not (u is None)) and
                        (u <= 4) and
                        (al_equal(op, "l.add") or al_equal(op, "l.sub")) and
                        (not (xa_air_r1_shl3_var(nth(0, as_), ctx[0], ctx[1]) is None)) and
                        (not (xa_air_r1_shl3_var(nth(1, as_), ctx[0], ctx[1]) is None)) and
                        (xa_air_r1_op_sw(nth(0, as_), ctx[1]) <= 62) and
                        (xa_air_r1_op_sw(nth(1, as_), ctx[1]) <= 62))
                    else (
                        (
                            True
                            if al_equal(op, "l.and")
                            else (
                                True
                                if al_equal(op, "l.or")
                                else (
                                    True
                                    if al_equal(op, "l.xor")
                                    else (
                                        (
                                            (
                                                (
                                                    al_bool((xa_air_r1_op_sw(nth(0, as_), ctx[1]) <= 62)) and
                                                    al_bool((xa_air_r1_op_sw(nth(1, as_), ctx[1]) <= 62))
                                                )
                                                if al_truthy(xa_air_r1_op_m8_p(nth(1, as_), ctx[2]))
                                                else None
                                            )
                                            if al_truthy(xa_air_r1_op_m8_p(nth(0, as_), ctx[2]))
                                            else None
                                        )
                                        if (al_equal(op, "l.add") or al_equal(op, "l.sub"))
                                        else None
                                    )
                                )
                            )
                        )
                        if al_equal(u, 1)
                        else None
                    )
                )
            )
        )
        if al_num_eq(xa_list_len(as_), 2)
        else None
    )

# local
def xa_air_r1_plan1(opnd, b: int, idx: int, self_dn, ctx, allow_dom: int):
    p0 = xa_air_r1_plan0(opnd, b, idx, self_dn, ctx, allow_dom)
    if ((not (p0 is None)) or (not al_eq(xa_air_v_op_tag(opnd), sym("var")))):
        return p0
    else:
        v = xa_air_v_op_arg1(opnd)
        ins = ctx[0].get(v)
        if (ins is None):
            return None
        else:
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            if (not al_truthy(xa_air_r1_bin_ok_p(v, op, as_, ctx))):
                return None
            else:
                pa = xa_air_r1_plan0(nth(0, as_), b, idx, self_dn, ctx, 1)
                if (pa is None):
                    return None
                else:
                    pb = xa_air_r1_plan0(nth(1, as_), b, idx, self_dn, ctx, 1)
                    if (pb is None):
                        return None
                    else:
                        return [sym("bin"), op, pa, pb]

# local
def xa_air_r1_plan2(opnd, b: int, idx: int, self_dn, ctx, allow_dom: int):
    p0 = xa_air_r1_plan1(opnd, b, idx, self_dn, ctx, allow_dom)
    if ((not (p0 is None)) or (not al_eq(xa_air_v_op_tag(opnd), sym("var")))):
        return p0
    else:
        v = xa_air_v_op_arg1(opnd)
        ins = ctx[0].get(v)
        if (ins is None):
            return None
        else:
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            if (not al_truthy(xa_air_r1_bin_ok_p(v, op, as_, ctx))):
                return None
            else:
                pa = xa_air_r1_plan1(nth(0, as_), b, idx, self_dn, ctx, 1)
                if (pa is None):
                    return None
                else:
                    pb = xa_air_r1_plan1(nth(1, as_), b, idx, self_dn, ctx, 1)
                    if (pb is None):
                        return None
                    else:
                        return [sym("bin"), op, pa, pb]

# local
def xa_air_r1_plan3(opnd, b: int, idx: int, self_dn, ctx):
    p0 = xa_air_r1_plan2(opnd, b, idx, self_dn, ctx, 0)
    if ((not (p0 is None)) or (not al_eq(xa_air_v_op_tag(opnd), sym("var")))):
        return p0
    else:
        v = xa_air_v_op_arg1(opnd)
        ins = ctx[0].get(v)
        if (ins is None):
            return None
        else:
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            if (not al_truthy(xa_air_r1_bin_ok_p(v, op, as_, ctx))):
                return None
            else:
                pa = xa_air_r1_plan2(nth(0, as_), b, idx, self_dn, ctx, 1)
                if (pa is None):
                    return None
                else:
                    pb = xa_air_r1_plan2(nth(1, as_), b, idx, self_dn, ctx, 1)
                    if (pb is None):
                        return None
                    else:
                        return [sym("bin"), op, pa, pb]

# Non-recursive depth-3 plan emitter.
# local
def xa_air_r1_emit0(p, pfx, vt, taken, acc):
    if al_eq(head(p), sym("var")):
        return [[sym("var"), nth(1, p)], acc, taken]
    elif al_eq(head(p), sym("imm")):
        return [[sym("imm-i"), nth(1, p)], acc, taken]
    elif al_eq(head(p), sym("shl")):
        t0 = xa_air_opt_loop_fresh_blk(pfx, "_s", 0, vt, taken)
        i0 = xa_air_mk_inst(
            [[t0, "i64"]],
            "l.shl",
            [[sym("var"), nth(1, p)], [sym("imm-i"), nth(2, p)]],
            None,
            None,
            None
        )
        return [[sym("var"), t0], cons(i0, acc), map_put(taken, t0, True)]
    else:
        return None

# local
def xa_air_r1_emit1(p, pfx, vt, taken, acc):
    if (not al_eq(head(p), sym("bin"))):
        return xa_air_r1_emit0(p, pfx, vt, taken, acc)
    else:
        ea = xa_air_r1_emit0(nth(2, p), (pfx + "a"), vt, taken, acc)
        eb = xa_air_r1_emit0(nth(3, p), (pfx + "b"), vt, nth(2, ea), nth(1, ea))
        t0 = xa_air_opt_loop_fresh_blk(pfx, "_r", 0, vt, nth(2, eb))
        i0 = xa_air_mk_inst([[t0, "i64"]], nth(1, p), [nth(0, ea), nth(0, eb)], None, None, None)
        return [[sym("var"), t0], cons(i0, nth(1, eb)), map_put(nth(2, eb), t0, True)]

# local
def xa_air_r1_emit2(p, pfx, vt, taken, acc):
    if (not al_eq(head(p), sym("bin"))):
        return xa_air_r1_emit0(p, pfx, vt, taken, acc)
    else:
        ea = xa_air_r1_emit1(nth(2, p), (pfx + "a"), vt, taken, acc)
        eb = xa_air_r1_emit1(nth(3, p), (pfx + "b"), vt, nth(2, ea), nth(1, ea))
        t0 = xa_air_opt_loop_fresh_blk(pfx, "_r", 0, vt, nth(2, eb))
        i0 = xa_air_mk_inst([[t0, "i64"]], nth(1, p), [nth(0, ea), nth(0, eb)], None, None, None)
        return [[sym("var"), t0], cons(i0, nth(1, eb)), map_put(nth(2, eb), t0, True)]

# local
def xa_air_r1_emit3(p, pfx, vt, taken, acc):
    if (not al_eq(head(p), sym("bin"))):
        return xa_air_r1_emit0(p, pfx, vt, taken, acc)
    else:
        ea = xa_air_r1_emit2(nth(2, p), (pfx + "a"), vt, taken, acc)
        eb = xa_air_r1_emit2(nth(3, p), (pfx + "b"), vt, nth(2, ea), nth(1, ea))
        t0 = xa_air_opt_loop_fresh_blk(pfx, "_r", 0, vt, nth(2, eb))
        i0 = xa_air_mk_inst([[t0, "i64"]], nth(1, p), [nth(0, ea), nth(0, eb)], None, None, None)
        return [[sym("var"), t0], cons(i0, nth(1, eb)), map_put(nth(2, eb), t0, True)]

# Emit top-level plan (up to 4 binary levels matching `plan3` wrapping `plan0`'s 1-level `bin`) into `ds`.
# local
def xa_air_r1_emit_top(p, ds, ins, pfx, vt, taken, acc):
    if al_eq(head(p), sym("var")):
        return [
            cons(
                xa_air_mk_inst(
                    ds,
                    "l.add",
                    [[sym("var"), nth(1, p)], [sym("imm-i"), 0]],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                ),
                acc
            ),
            taken
        ]
    elif al_eq(head(p), sym("imm")):
        return [
            cons(
                xa_air_mk_inst(
                    ds,
                    "l.add",
                    [[sym("imm-i"), nth(1, p)], [sym("imm-i"), 0]],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                ),
                acc
            ),
            taken
        ]
    elif al_eq(head(p), sym("shl")):
        return [
            cons(
                xa_air_mk_inst(
                    ds,
                    "l.shl",
                    [[sym("var"), nth(1, p)], [sym("imm-i"), nth(2, p)]],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                ),
                acc
            ),
            taken
        ]
    elif al_eq(head(p), sym("bin")):
        ea = xa_air_r1_emit3(nth(2, p), (pfx + "a"), vt, taken, acc)
        eb = xa_air_r1_emit3(nth(3, p), (pfx + "b"), vt, nth(2, ea), nth(1, ea))
        i0 = xa_air_mk_inst(
            ds,
            nth(1, p),
            [nth(0, ea), nth(0, eb)],
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        )
        return [cons(i0, nth(1, eb)), nth(2, eb)]
    else:
        return None

# Match `v = (l.shl x (i 3))` where `sw(x) <= 61`, returning `x` else nil.
def xa_air_r1_shl3_var(opnd, def_m, sw_m):
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        ins = def_m.get(xa_air_v_op_arg1(opnd))
        if (ins is None):
            return None
        else:
            as_ = xa_air_inst_args(ins)
            if (al_equal(str(xa_air_inst_op(ins)), "l.shl") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, as_)), 3) and
                (xa_air_r1_op_sw(nth(0, as_), sw_m) <= 61)):
                return xa_air_v_op_arg1(nth(0, as_))
            else:
                return None

# Try folding constant positive index offset `(l.add x (i K))` into `l.loadx`/`l.storex` `disp` (`0 <= disp+S*K <= 255`).
# local
def xa_air_r1_try_memdisp(ins, op, as_, b: int, ctx):
    is_ld = al_equal(op, "l.loadx")
    is_st = al_equal(op, "l.storex")
    na = xa_list_len(as_)
    if (not ((al_truthy(is_ld) and al_num_eq(na, 5)) or (al_truthy(is_st) and al_num_eq(na, 6)))):
        return None
    else:
        idx = nth(2, as_)
        sc = nth(3, as_)
        dp = nth(4, as_)
        if (not (al_eq(xa_air_v_op_tag(idx), sym("var")) and
            al_eq(xa_air_v_op_tag(sc), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(sc))) and
            al_eq(xa_air_v_op_tag(dp), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(dp))))):
            return None
        else:
            s = xa_air_v_op_arg1(sc)
            d0 = xa_air_v_op_arg1(dp)
            dins = ctx[0].get(xa_air_v_op_arg1(idx))
            dop = ("" if (dins is None) else str(xa_air_inst_op(dins)))
            if ((dins is None) or
                (not (al_equal(dop, "l.add") or al_equal(dop, "l.sub"))) or
                (not (al_num_eq(s, 1) or al_num_eq(s, 2) or al_num_eq(s, 4) or al_num_eq(s, 8))) or
                (d0 < 0)):
                return None
            else:
                das = xa_air_inst_args(dins)
                if (not (al_num_eq(xa_list_len(das), 2) and
                    ((al_eq(xa_air_v_op_tag(nth(0, das)), sym("var")) and
                            al_eq(xa_air_v_op_tag(nth(1, das)), sym("imm-i")) and
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, das))))) or
                        (al_equal(dop, "l.add") and
                            al_eq(xa_air_v_op_tag(nth(0, das)), sym("imm-i")) and
                            al_eq(xa_air_v_op_tag(nth(1, das)), sym("var")) and
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, das)))))))):
                    return None
                else:
                    swp = al_eq(xa_air_v_op_tag(nth(0, das)), sym("imm-i"))
                    x = xa_air_v_op_arg1((nth(1, das) if al_truthy(swp) else nth(0, das)))
                    kraw = xa_air_v_op_arg1((nth(0, das) if al_truthy(swp) else nth(1, das)))
                    k = (al_wrap((0 - kraw)) if al_equal(dop, "l.sub") else kraw)
                    d1 = al_wrap((d0 + al_wrap((s * k))))
                    if ((k >= -64) and
                        (k <= 128) and
                        (not al_num_eq(k, 0)) and
                        (d1 >= 0) and
                        (d1 <= 255) and
                        ((xa_air_r1_op_sw([sym("var"), x], ctx[1]) <= 61) or
                            al_truthy(xa_air_r1_ult_dom_p(x, b, ctx[5], ctx[4], ctx[6])))):
                        return xa_air_mk_inst(
                            xa_air_inst_dsts(ins),
                            op,
                            (
                                [nth(0, as_), nth(1, as_), [sym("var"), x], sc, [sym("imm-i"), d1]]
                                if al_truthy(is_ld)
                                else [nth(0, as_), nth(1, as_), [sym("var"), x], sc, [sym("imm-i"), d1], nth(5, as_)]
                            ),
                            xa_air_inst_facts(ins),
                            xa_air_inst_src(ins),
                            xa_air_inst_attrs(ins)
                        )
                    else:
                        return None

# Match `(l.shl x (i 3))` for ANY `i64` var `x` (mod-2^64 factor-of-8 extraction; no width guard needed when
# the outer `(l.shl ... 3)` + `(l.sar ... 3)` preserves exact 61-bit signed wrap).
# local
def xa_air_r1_raw_shl3(opnd, def_m):
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        ins = def_m.get(xa_air_v_op_arg1(opnd))
        if ((ins is None) or (not al_equal(str(xa_air_inst_op(ins)), "l.shl"))):
            return None
        else:
            as_ = xa_air_inst_args(ins)
            if (al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
                return nth(0, as_)
            else:
                return None

# Match single-use `(l.mul p (l.shl b 3))` or `(l.mul (l.shl b 3) p)` -> `(cons p b)`, else nil.
# local
def xa_air_r1_mul_shl3(opnd, def_m, ucnt):
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        v = xa_air_v_op_arg1(opnd)
        ins = (def_m.get(v) if al_equal(ucnt.get(v), 1) else None)
        if ((ins is None) or (not al_equal(str(xa_air_inst_op(ins)), "l.mul"))):
            return None
        else:
            as_ = xa_air_inst_args(ins)
            if (not al_num_eq(xa_list_len(as_), 2)):
                return None
            else:
                s1 = xa_air_r1_raw_shl3(nth(1, as_), def_m)
                s0 = xa_air_r1_raw_shl3(nth(0, as_), def_m)
                if (not (s1 is None)):
                    return cons(nth(0, as_), s1)
                elif (not (s0 is None)):
                    return cons(nth(1, as_), s0)
                else:
                    return None

# True when every reference to `v` in `blocks` is `(l.sar (var v) (i 3))` (so rewriting every `(l.sar v 3)` kills `v`).
# local
def xa_air_r1_op_uses_v_p(ops, v) -> bool:
    if (ops is None):
        return None
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        if (al_eq(tg, sym("var")) and al_equal(xa_air_v_op_arg1(o), v)):
            return True
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r1_op_uses_v_p(xa_append_fast(xa_air_v_op_arg2(o), tail(ops)), v)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r1_op_uses_v_p(cons(xa_air_v_op_arg2(o), tail(ops)), v)
        else:
            return xa_air_r1_op_uses_v_p(tail(ops), v)

# local
def xa_air_r1_all_sar3_iv(iv: list[Any], i: int, n: int, v) -> bool:
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        as_ = xa_air_inst_args(ins)
        if (not al_truthy(xa_air_r1_op_uses_v_p(as_, v))):
            return xa_air_r1_all_sar3_iv(iv, al_wrap((i + 1)), n, v)
        elif (al_equal(str(xa_air_inst_op(ins)), "l.sar") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), v) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            return xa_air_r1_all_sar3_iv(iv, al_wrap((i + 1)), n, v)
        else:
            return None

# local
def xa_air_r1_all_sar3_blks(blocks: list[Any], b: int, nb: int, v, buse_m) -> bool:
    if (b >= nb):
        return True
    else:
        bm = buse_m.get(b)
        if ((bm is None) or (not (v in bm))):
            return xa_air_r1_all_sar3_blks(blocks, al_wrap((b + 1)), nb, v, buse_m)
        else:
            blk = al_vec_ref(blocks, b)
            iv = xa_air_blk_insts(blk)
            tm = xa_air_blk_term(blk)
            if (al_truthy(xa_air_r1_all_sar3_iv(iv, 0, al_len(iv), v)) and
                ((tm is None) or (not al_truthy(xa_air_r1_op_uses_v_p(xa_air_term_args(tm), v))))):
                return xa_air_r1_all_sar3_blks(blocks, al_wrap((b + 1)), nb, v, buse_m)
            else:
                return None

# Factor `(l.add/l.sub (l.mul p (l.shl b 3)) (l.shl c 3))` IN PLACE into `(l.shl (l.add/l.sub (l.mul p b) c) 3)`
# whenever every use of the destination is `(l.sar v 3)`. Unconditionally bit-exact mod 2^64, keeps `b`/`c` live
# ranges local (zero added register pressure across blocks!), and eliminates both inner `l.shl 3`s.
# local
def xa_air_r1_try_fma_shl3(op, as_, ds, ins, pfx, blocks: list[Any], ctx, vt, taken, acc):
    if (not ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and
        al_num_eq(xa_list_len(as_), 2) and
        pairp(ds) and
        (tail(ds) is None) and
        (xa_air_inst_facts(ins) is None))):
        return None
    else:
        def_m = ctx[0]
        ucnt = ctx[7]
        v = xa_air_v_dst_name(head(ds))
        m0 = xa_air_r1_mul_shl3(nth(0, as_), def_m, ucnt)
        c1 = (xa_air_r1_raw_shl3(nth(1, as_), def_m) if (not (m0 is None)) else None)
        m1 = (
            xa_air_r1_mul_shl3(nth(1, as_), def_m, ucnt)
            if ((c1 is None) and al_equal(op, "l.add"))
            else None
        )
        c0 = (xa_air_r1_raw_shl3(nth(0, as_), def_m) if (not (m1 is None)) else None)
        m = (m0 if (not (c1 is None)) else m1)
        c = (c1 if (not (c1 is None)) else c0)
        if ((c is None) or (not al_truthy(xa_air_r1_all_sar3_blks(blocks, 0, ctx[6], v, ctx[8])))):
            return None
        else:
            tm = xa_air_opt_loop_fresh_blk(pfx, "_fm", 0, vt, taken)
            t1 = map_put(taken, tm, True)
            ta = xa_air_opt_loop_fresh_blk(pfx, "_fa", 0, vt, t1)
            t2 = map_put(t1, ta, True)
            im = xa_air_mk_inst([[tm, "i64"]], "l.mul", [head(m), tail(m)], None, None, None)
            ia = xa_air_mk_inst([[ta, "i64"]], op, [[sym("var"), tm], c], None, None, None)
            is_ = xa_air_mk_inst(
                ds,
                "l.shl",
                [[sym("var"), ta], [sym("imm-i"), 3]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return [cons(is_, cons(ia, cons(im, acc))), t2]

# Rewrite instructions of one block for R1-A (`sar3`, `fma-shl3`, `cmp-shl3`, `loadx/storex` disp fold).
# local
def xa_air_r1_rw_insts(insts: list[Any], i: int, n: int, b: int, blocks: list[Any], ctx, vt, taken, sub_m, acc, chg):
    if (i >= n):
        return [xa_air_list_to_vec(reverse(acc)), taken, sub_m, chg]
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        md = xa_air_r1_try_memdisp(ins, op, as_, b, ctx)
        if (not (md is None)):
            return xa_air_r1_rw_insts(insts, al_wrap((i + 1)), n, b, blocks, ctx, vt, taken, sub_m, cons(md, acc), True)
        elif ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and
            pairp(ds) and
            (tail(ds) is None) and
            al_num_eq(xa_list_len(as_), 2)):
            fma = xa_air_r1_try_fma_shl3(op, as_, ds, ins, ("_r1f_" + number_to_string(b) + "_" + number_to_string(i)), blocks, ctx, vt, taken, acc)
            if (fma is None):
                return xa_air_r1_rw_insts(insts, al_wrap((i + 1)), n, b, blocks, ctx, vt, taken, sub_m, cons(ins, acc), chg)
            else:
                return xa_air_r1_rw_insts(insts, al_wrap((i + 1)), n, b, blocks, ctx, vt, nth(1, fma), sub_m, nth(0, fma), True)
        elif (al_equal(op, "l.sar") and
            pairp(ds) and
            (tail(ds) is None) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            plan = xa_air_r1_plan3(nth(0, as_), b, i, xa_air_v_dst_name(head(ds)), ctx)
            if (plan is None):
                return xa_air_r1_rw_insts(insts, al_wrap((i + 1)), n, b, blocks, ctx, vt, taken, sub_m, cons(ins, acc), chg)
            else:
                em = xa_air_r1_emit_top(plan, ds, ins, ("_r1s_" + number_to_string(b) + "_" + number_to_string(i)), vt, taken, acc)
                sm1 = (
                    map_put(sub_m, xa_air_v_dst_name(head(ds)), [sym("var"), nth(1, plan)])
                    if al_eq(head(plan), sym("var"))
                    else sub_m
                )
                return xa_air_r1_rw_insts(insts, al_wrap((i + 1)), n, b, blocks, ctx, vt, nth(1, em), sm1, nth(0, em), True)
        elif (al_truthy(xa_air_s3_cmp_op_p(op)) and
            pairp(ds) and
            (tail(ds) is None) and
            al_num_eq(xa_list_len(as_), 2)):
            a0 = nth(0, as_)
            a1 = nth(1, as_)
            def_m = ctx[0]
            sw_m = ctx[1]
            m8_m = ctx[2]
            s0 = xa_air_r1_shl3_var(a0, def_m, sw_m)
            s1 = xa_air_r1_shl3_var(a1, def_m, sw_m)
            d1 = (
                xa_air_r1_dom_s3(xa_air_v_op_arg1(a1), b, i, "", ctx)
                if ((not (s0 is None)) and
                    (s1 is None) and
                    al_eq(xa_air_v_op_tag(a1), sym("var")) and
                    (xa_air_v_op_arg1(a1) in m8_m))
                else None
            )
            d0 = (
                xa_air_r1_dom_s3(xa_air_v_op_arg1(a0), b, i, "", ctx)
                if ((not (s1 is None)) and
                    (s0 is None) and
                    al_eq(xa_air_v_op_tag(a0), sym("var")) and
                    (xa_air_v_op_arg1(a0) in m8_m))
                else None
            )
            nins = (xa_air_mk_inst(
                ds,
                op,
                [[sym("var"), s0], [sym("var"), s1]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                None
            ) if ((not (s0 is None)) and (not (s1 is None))) else (xa_air_mk_inst(
                ds,
                op,
                [[sym("var"), s0], [sym("var"), d1]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                None
            ) if (not (d1 is None)) else (xa_air_mk_inst(
                ds,
                op,
                [[sym("var"), d0], [sym("var"), s1]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                None
            ) if (not (d0 is None)) else (xa_air_mk_inst(
                ds,
                op,
                [[sym("var"), s0], [sym("imm-i"), (xa_air_v_op_arg1(a1) >> 3)]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                None
            ) if ((not (s0 is None)) and
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) and
                al_num_eq((xa_air_v_op_arg1(a1) & 7), 0)) else (xa_air_mk_inst(
                ds,
                op,
                [[sym("imm-i"), (xa_air_v_op_arg1(a0) >> 3)], [sym("var"), s1]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                None
            ) if ((not (s1 is None)) and
                al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))) and
                al_num_eq((xa_air_v_op_arg1(a0) & 7), 0)) else None)))))
            if (nins is None):
                return xa_air_r1_rw_insts(insts, al_wrap((i + 1)), n, b, blocks, ctx, vt, taken, sub_m, cons(ins, acc), chg)
            else:
                return xa_air_r1_rw_insts(insts, al_wrap((i + 1)), n, b, blocks, ctx, vt, taken, sub_m, cons(nins, acc), True)
        else:
            return xa_air_r1_rw_insts(insts, al_wrap((i + 1)), n, b, blocks, ctx, vt, taken, sub_m, cons(ins, acc), chg)

# local
def xa_air_r1_rw_blks(blocks: list[Any], b: int, nb: int, ctx, vt, taken, sub_m, acc, chg):
    if (b >= nb):
        return [xa_air_list_to_vec(reverse(acc)), sub_m, chg]
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        r = xa_air_r1_rw_insts(insts, 0, al_len(insts), b, blocks, ctx, vt, taken, sub_m, None, None)
        nblk = (
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
            if al_truthy(nth(3, r))
            else blk
        )
        return xa_air_r1_rw_blks(blocks, al_wrap((b + 1)), nb, ctx, vt, nth(1, r), nth(2, r), cons(nblk, acc), (chg if al_truthy(chg) else nth(3, r)))

# Public entry R1-A: Signed-width-aware depth-3 sar3/shl3/cmp/loadx-disp optimizer (2 rounds to expose disp folds).
# local
def xa_air_opt_r1_sar3_once(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    blkidx = xa_air_fn_blkidx(fn)
    vt = xa_air_fn_valtbl(fn)
    pri = ([{}, [0], map_put({}, 0, 0)] if (nb <= 1) else xa_air_opt_blks_pri(blocks, blkidx))
    idom = nth(2, pri)
    sc = xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {})
    in_m = xa_air_r1_collect_in(blocks, 0, nb, blkidx, {})
    p1 = xa_air_r1_prop_blks(blocks, 0, nb, {}, {}, vt)
    sw1b = xa_air_r1_prop_bparams(blocks, 0, nb, in_m, head(p1))
    p2 = xa_air_r1_prop_blks(blocks, 0, nb, sw1b, tail(p1), vt)
    sw2b = xa_air_r1_prop_bparams(blocks, 0, nb, in_m, head(p2))
    len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, {})
    pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, {})
    ult_m = xa_air_r1_collect_ult(blocks, 0, nb, blkidx, pred_cnt, len_m, {})
    ur = xa_air_r1_ucnt_blks(blocks, 0, nb, {}, {})
    ctx = [nth(0, sc), sw2b, tail(p2), nth(2, sc), idom, ult_m, nb, head(ur), tail(ur), pred_cnt, nth(3, sc)]
    res = xa_air_r1_rw_blks(blocks, 0, nb, ctx, vt, {}, {}, None, None)
    if (not al_truthy(nth(2, res))):
        return fn
    else:
        blks1 = nth(0, res)
        sm = nth(1, res)
        blks2 = (blks1 if al_num_eq(al_len(sm), 0) else xa_air_opt_apply_subst_blks(blks1, 0, nb, sm, None))
        return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, blks2))

# Factor `(l.sar (l.add/l.sub v (i 8*K)) 3)` when `sw(v) <= 61` and `m8(v)` and `v` has `>= 2` such shifted uses
# and no dominating `(l.sar v 3)` yet: insert ONE `(= _r2s_v (l.sar v 3))` right after `v`'s definition so R1-A
# immediately collapses every `lea + sar` into constant `l.loadx`/`l.storex` displacements!
# local
def xa_air_r2_s3f_in_blk_p(es, db):
    if ((es is None) or (db is None)):
        return None
    elif al_num_eq(nth(1, head(es)), db):
        return True
    else:
        return xa_air_r2_s3f_in_blk_p(tail(es), db)

# local
def xa_air_r2_s3f_count(blocks: list[Any], b: int, nb: int, def_m, sw_m, m8_m, s3e_m, defb_m, post_p, cnt_m):
    if (b >= nb):
        return cnt_m
    else:
        return xa_air_r2_s3f_count(blocks, al_wrap((b + 1)), nb, def_m, sw_m, m8_m, s3e_m, defb_m, post_p, xa_air_r2_s3f_cinsts(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, al_len(xa_air_blk_insts(al_vec_ref(blocks, b))), def_m, sw_m, m8_m, s3e_m, defb_m, post_p, cnt_m))

# local
def xa_air_r2_s3f_cmp_var(op, as_, def_m, sw_m, m8_m):
    if (not (al_truthy(xa_air_s3_cmp_op_p(op)) and al_num_eq(xa_list_len(as_), 2))):
        return None
    else:
        a0 = nth(0, as_)
        a1 = nth(1, as_)
        if ((not (xa_air_r1_shl3_var(a0, def_m, sw_m) is None)) and
            al_eq(xa_air_v_op_tag(a1), sym("var")) and
            (xa_air_v_op_arg1(a1) in m8_m) and
            al_truthy((
                lambda di:
                    (al_bool((not (di is None))) and al_equal(str(xa_air_inst_op(di)), "l.val.bits"))
            )(def_m.get(xa_air_v_op_arg1(a1))))):
            return xa_air_v_op_arg1(a1)
        elif ((not (xa_air_r1_shl3_var(a1, def_m, sw_m) is None)) and
            al_eq(xa_air_v_op_tag(a0), sym("var")) and
            (xa_air_v_op_arg1(a0) in m8_m) and
            al_truthy((
                lambda di:
                    (al_bool((not (di is None))) and al_equal(str(xa_air_inst_op(di)), "l.val.bits"))
            )(def_m.get(xa_air_v_op_arg1(a0))))):
            return xa_air_v_op_arg1(a0)
        else:
            return None

# local
def xa_air_r2_s3f_cinsts(insts: list[Any], i: int, n: int, def_m, sw_m, m8_m, s3e_m, defb_m, post_p, cnt_m):
    if (i >= n):
        return cnt_m
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ok = (
            al_equal(op, "l.sar") and
            (
                al_bool(al_num_eq(xa_list_len(as_), 2)) and
                (
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                    (
                        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                        al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)
                    )
                )
            )
        )
        di = (def_m.get(xa_air_v_op_arg1(nth(0, as_))) if al_truthy(ok) else None)
        dop = ("" if (di is None) else str(xa_air_inst_op(di)))
        das = (None if (di is None) else xa_air_inst_args(di))
        bv = (xa_air_v_op_arg1(nth(0, das)) if ((al_equal(dop, "l.add") or al_equal(dop, "l.sub")) and
            al_num_eq(xa_list_len(das), 2) and
            al_eq(xa_air_v_op_tag(nth(0, das)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, das)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, das)))) and
            al_num_eq((xa_air_v_op_arg1(nth(1, das)) & 7), 0)) else (xa_air_v_op_arg1(nth(1, das)) if (al_equal(dop, "l.add") and
            al_num_eq(xa_list_len(das), 2) and
            al_eq(xa_air_v_op_tag(nth(0, das)), sym("imm-i")) and
            al_eq(xa_air_v_op_tag(nth(1, das)), sym("var")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, das)))) and
            al_num_eq((xa_air_v_op_arg1(nth(0, das)) & 7), 0)) else None))
        bv2 = (
            (xa_air_v_op_arg1(nth(0, das)) if (al_eq(xa_air_v_op_tag(nth(0, das)), sym("var")) and
                (not (xa_air_r1_shl3_var(nth(1, das), def_m, sw_m) is None)) and
                al_truthy((
                    lambda bi:
                        (al_bool((not (bi is None))) and al_equal(str(xa_air_inst_op(bi)), "l.val.bits"))
                )(def_m.get(xa_air_v_op_arg1(nth(0, das)))))) else (xa_air_v_op_arg1(nth(1, das)) if (al_equal(dop, "l.add") and
                al_eq(xa_air_v_op_tag(nth(1, das)), sym("var")) and
                (not (xa_air_r1_shl3_var(nth(0, das), def_m, sw_m) is None)) and
                al_truthy((
                    lambda bi:
                        (al_bool((not (bi is None))) and al_equal(str(xa_air_inst_op(bi)), "l.val.bits"))
                )(def_m.get(xa_air_v_op_arg1(nth(1, das)))))) else None))
            if ((bv is None) and
                (al_equal(dop, "l.add") or al_equal(dop, "l.sub")) and
                al_num_eq(xa_list_len(das), 2))
            else None
        )
        cv = (
            xa_air_r2_s3f_cmp_var(op, as_, def_m, sw_m, m8_m)
            if ((bv is None) and (bv2 is None))
            else None
        )
        tv = (bv if (not (bv is None)) else (bv2 if (not (bv2 is None)) else cv))
        dp = (None if (tv is None) else defb_m.get(tv))
        no_s3 = (
            (pairp(dp) and al_bool((not al_truthy(xa_air_r2_s3f_in_blk_p(s3e_m.get(tv), head(dp))))))
            if al_truthy(post_p)
            else al_bool((s3e_m.get(tv) is None))
        )
        good = (
            (
                (
                    al_bool((tv in m8_m)) and
                    (al_bool((not (cv is None))) or al_bool((xa_air_r1_op_sw([sym("var"), tv], sw_m) <= 61)))
                )
                if al_truthy(no_s3)
                else None
            )
            if (not (tv is None))
            else None
        )
        w = (2 if (bv is None) else 1)
        c1 = (
            (lambda old: map_put(cnt_m, tv, (w if (old is None) else al_wrap((old + w)))))(cnt_m.get(tv))
            if al_truthy(good)
            else cnt_m
        )
        return xa_air_r2_s3f_cinsts(insts, al_wrap((i + 1)), n, def_m, sw_m, m8_m, s3e_m, defb_m, post_p, c1)

# local
def xa_air_r2_s3f_ins_blk(insts: list[Any], i: int, n: int, want_m, vt, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), chg)
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        hit = (al_bool((not (dn is None))) and al_bool((dn in want_m)))
        if (not al_truthy(hit)):
            return xa_air_r2_s3f_ins_blk(insts, al_wrap((i + 1)), n, want_m, vt, cons(ins, acc), chg)
        else:
            snm = want_m.get(dn)
            sins = xa_air_mk_inst([[snm, "i64"]], "l.sar", [[sym("var"), dn], [sym("imm-i"), 3]], None, None, None)
            return xa_air_r2_s3f_ins_blk(insts, al_wrap((i + 1)), n, want_m, vt, cons(sins, cons(ins, acc)), True)

# local
def xa_air_r2_s3f_blks(blocks: list[Any], b: int, nb: int, want_m, vt, acc, chg):
    if (b >= nb):
        return cons(xa_air_list_to_vec(reverse(acc)), chg)
    else:
        blk = al_vec_ref(blocks, b)
        r = xa_air_r2_s3f_ins_blk(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), want_m, vt, None, None)
        nbk = (
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
            if al_truthy(tail(r))
            else blk
        )
        return xa_air_r2_s3f_blks(blocks, al_wrap((b + 1)), nb, want_m, vt, cons(nbk, acc), (chg if al_truthy(chg) else tail(r)))

# local
def xa_air_r2_s3f_want(ks, cnt_m, vt, taken, m):
    if (ks is None):
        return m
    else:
        k = head(ks)
        if (cnt_m.get(k) >= 2):
            snm = xa_air_opt_loop_fresh_blk(("_r2s_" + k), "", 0, vt, taken)
            return xa_air_r2_s3f_want(tail(ks), cnt_m, vt, map_put(taken, snm, True), map_put(m, k, snm))
        else:
            return xa_air_r2_s3f_want(tail(ks), cnt_m, vt, taken, m)

# local
def xa_air_r2_s3_factor_fn(fn, post_p):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    vt = xa_air_fn_valtbl(fn)
    sc = xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {})
    p1 = xa_air_r1_prop_blks(blocks, 0, nb, {}, {}, vt)
    cnt_m = xa_air_r2_s3f_count(blocks, 0, nb, nth(0, sc), head(p1), tail(p1), nth(2, sc), nth(1, sc), post_p, {})
    want_m = xa_air_r2_s3f_want(map_keys(cnt_m), cnt_m, vt, {}, {})
    if al_num_eq(al_len(want_m), 0):
        return fn
    else:
        r = xa_air_r2_s3f_blks(blocks, 0, nb, want_m, vt, None, None)
        if al_truthy(tail(r)):
            return xa_air_opt_rebuild_fn(fn, head(r))
        else:
            return fn

def xa_air_opt_r1_sar3_fn_ex(fn, post_p):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        f0 = xa_air_r2_s3_factor_fn(fn, post_p)
        f1 = xa_air_opt_r1_sar3_once(f0)
        if (al_eq(f1, f0) and al_eq(f0, fn)):
            return fn
        else:
            return xa_air_opt_r1_sar3_once(f1)

def xa_air_opt_r1_sar3_fn(fn):
    return xa_air_opt_r1_sar3_fn_ex(fn, None)

