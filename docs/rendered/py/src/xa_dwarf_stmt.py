# [Alien pure view (python) | 125 fns, 0 structs | 2 effectful]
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

# Pack a file index and a 1-based line into a source position.
def xa_dws_src(file, line):
    return al_wrap((al_wrap((file * 16777216)) + line))

# Raw packed position of a plain fixnum `src` or an inlined `#(inl pos chain)` vector.
def xa_dws_src_pos(src):
    if numberp(src):
        return src
    elif (vecp(src) and al_eq(al_at(src, 0), sym("inl"))):
        return al_at(src, 1)
    else:
        return 0

# Outermost-to-innermost inline chain `((callee . call-pos) ...)` of `src`, or nil when not inlined.
def xa_dws_src_chain(src):
    if (vecp(src) and al_eq(al_at(src, 0), sym("inl"))):
        return al_at(src, 2)
    else:
        return None

# File index of a source position.
def xa_dws_src_file(src):
    return (xa_dws_src_pos(src) >> 24)

# Line of a source position.
def xa_dws_src_line(src):
    return (xa_dws_src_pos(src) & 16777215)

# Wrap call-site `call-src` with `callee-name` and per-site `site-id` for AIR-H inlining; skips compiler-internal
# wrapper names (`__*`) and returns nil when `-g` is off.
def xa_dws_inl_ctx(call_src, callee_name, site_id):
    if (call_src is None):
        return None
    elif ((not stringp(callee_name)) or
        al_truthy(xa_dw_prefix_p(callee_name, "__air_lam_")) or
        al_truthy(xa_dw_prefix_p(callee_name, "__"))):
        return call_src
    else:
        return [sym("inl-site"), callee_name, call_src, site_id]

# Merge a cloned callee instruction's `inst-src` with `call-src` (nil, plain pos, or `#(inl-site callee orig site)`).
def xa_dws_inl_merge(inst_src, call_src):
    if (call_src is None):
        return inst_src
    elif (vecp(call_src) and al_eq(al_at(call_src, 0), sym("inl-site"))):
        callee = al_at(call_src, 1)
        orig = al_at(call_src, 2)
        sid = (al_at(call_src, 3) if (al_len(call_src) > 3) else 0)
        cpos = xa_dws_src_pos(orig)
        outer = xa_dws_src_chain(orig)
        ipos = (cpos if (inst_src is None) else xa_dws_src_pos(inst_src))
        __th_1 = (None if (inst_src is None) else xa_dws_src_chain(inst_src))
        __th_2 = cons([callee, cpos, sid], __th_1)
        __th_3 = append(outer, __th_2)
        return [sym("inl"), ipos, __th_3]
    else:
        if (inst_src is None):
            return call_src
        else:
            return inst_src

# Number of elements of the proper part of a list.
def xa_dws_plen(xs, n):
    if pairp(xs):
        return xa_dws_plen(tail(xs), al_wrap((n + 1)))
    else:
        return n

# Bucket key of a list form: `(head-name length signature)`, head-name "" for a non-symbol head, the signature
# summarizing its first four arguments (symbols by name, numbers, a marker for anything else), so the structurally
# equal forms the lookup needs share a key while unrelated forms of one shape (a deep `(fx+ (fx+ ...) v)` chain)
# mostly do not.
def xa_dws_key(form):
    return [
        (symbol_to_string(head(form)) if symbolp(head(form)) else ""),
        xa_dws_plen(form, 0),
        xa_dws_sig(tail(form), 4, None)
    ]

# Signature string of up to `k` elements of `xs`.
def xa_dws_sig(xs, k, acc):
    if ((k <= 0) or (not pairp(xs))):
        return xa_dw_join(reverse(acc))
    else:
        x = head(xs)
        return xa_dws_sig(tail(xs), al_wrap((k - 1)), cons(
            ((symbol_to_string(x) + " ") if symbolp(x) else ((str(x) + " ") if numberp(x) else ("( " if pairp(x) else ("n " if (x is None) else "? ")))),
            acc
        ))

# True when forms `a` and `b` are structurally equal, compared level by level (the atoms of a list before its
# sublists, so unrelated deep chains differ at once) with an explicit worklist and at most 4096 compared nodes
# (nil beyond that: such a form keeps the enclosing position). Never recurses on the depth of the forms.
def xa_dws_same_p(a, b):
    return xa_dws_same_loop([cons(a, b)], 4096)

# Compare the pairs of the worklist `wl` within `budget` nodes.
def xa_dws_same_loop(wl, budget):
    if (wl is None):
        return True
    elif (budget <= 0):
        return None
    else:
        x = head(head(wl))
        y = tail(head(wl))
        if al_eq(x, y):
            return xa_dws_same_loop(tail(wl), al_wrap((budget - 1)))
        elif (pairp(x) and pairp(y)):
            r = xa_dws_same_level(x, y, tail(wl), al_wrap((budget - 1)))
            if (r is None):
                return None
            else:
                return xa_dws_same_loop(head(r), tail(r))
        elif (pairp(x) or pairp(y) or vecp(x) or vecp(y)):
            return None
        elif al_equal(x, y):
            return xa_dws_same_loop(tail(wl), al_wrap((budget - 1)))
        else:
            return None

# Match the elements of lists `x` and `y` one level deep: atoms now, sublist pairs queued onto `wl`. Returns
# `(worklist . budget)`, or nil on a mismatch (different lengths, an atom against a list, unequal atoms).
def xa_dws_same_level(x, y, wl, budget):
    if (budget < 0):
        return None
    elif (pairp(x) and pairp(y)):
        a = head(x)
        b = head(y)
        if (pairp(a) and pairp(b)):
            return xa_dws_same_level(tail(x), tail(y), cons(cons(a, b), wl), al_wrap((budget - 1)))
        elif (pairp(a) or pairp(b) or vecp(a) or vecp(b)):
            if (vecp(a) and vecp(b) and al_equal(a, b)):
                return xa_dws_same_level(tail(x), tail(y), wl, al_wrap((budget - 1)))
            else:
                return None
        elif (al_eq(a, b) or al_equal(a, b)):
            return xa_dws_same_level(tail(x), tail(y), wl, al_wrap((budget - 1)))
        else:
            return None
    elif (pairp(x) or pairp(y)):
        return None
    elif (al_eq(x, y) or al_equal(x, y)):
        return cons(wl, budget)
    else:
        return None

# Line of offset `to` given that offset `from` is on line `line` (counts the newlines in between).
def xa_dws_line_at(s, from_, to, line):
    nl = string_find(s, "\n", from_)
    if ((nl < 0) or (nl >= to)):
        return line
    else:
        return xa_dws_line_at(s, al_wrap((nl + 1)), to, al_wrap((line + 1)))

# Lowercased name of a symbol, or nil.
def xa_dws_sym_name(x):
    if symbolp(x):
        return string_downcase(symbol_to_string(x))
    else:
        return None

# The defined name of a `def`-like form: its plain symbol, or the first symbol of a generic header list.
def xa_dws_def_name(form):
    h = (head(tail(form)) if pairp(tail(form)) else None)
    if symbolp(h):
        return xa_dws_sym_name(h)
    elif pairp(h):
        return xa_dws_sym_name(head(h))
    else:
        return None

# Context for the elements of list form `form` met in context `ctx`: inside a function (a name string) everything
# stays in it; at top level, or in a module or impl body (`#(mod pfx)` / `#(impl tr ty)`), a definition opens its
# function, `module` and `impl` forms open their bodies, and anything else records nothing.
def xa_dws_child_ctx(form, ctx):
    hd = xa_dws_sym_name(head(form))
    if stringp(ctx):
        return ctx
    elif (hd is None):
        return None
    elif al_truthy(xa_dw_def_head_p(hd)):
        nm = xa_dws_def_name(form)
        if (nm is None):
            return None
        elif (ctx is None):
            return nm
        elif al_eq(al_at(ctx, 0), sym("mod")):
            return (al_at(ctx, 1) + nm)
        else:
            return xa_tr_impl_name(al_at(ctx, 1), al_at(ctx, 2), nm)
    elif (al_equal(hd, "module") and (ctx is None)):
        m = xa_dws_def_name(form)
        if (m is None):
            return None
        else:
            return [sym("mod"), (m + "/")]
    elif (al_equal(hd, "impl") and
        pairp(tail(form)) and
        pairp(head(tail(form))) and
        pairp(tail(head(tail(form))))):
        tr = xa_dws_sym_name(head(head(tail(form))))
        ty = xa_dws_sym_name(head(tail(head(tail(form)))))
        if (al_truthy(tr) and al_truthy(ty)):
            return [sym("impl"), tr, ty]
        else:
            return None
    else:
        return None

# True when `form` is the reader's expansion of the quote prefix at `q` (`'x`, backquote, `,x`, `,@x`).
def xa_dws_quote_p(form, c):
    hd = xa_dws_sym_name(head(form))
    return (
        pairp(tail(form)) and
        (
            al_bool((tail(tail(form)) is None)) and
            (
                (al_bool(al_num_eq(c, 39)) and al_equal(hd, "quote")) or
                (
                    (al_bool(al_num_eq(c, 96)) and al_equal(hd, "quasiquote")) or
                    (al_bool(al_num_eq(c, 44)) and (al_equal(hd, "unquote") or al_equal(hd, "unquote-splicing")))
                )
            )
        )
    )

# Visit datum `form` of context `ctx` whose text starts at or after `p` (`stk` the open frames, `lp`/`ln` the last
# offset whose line is known, `acc` the reversed records `(owner form src)`, a def's own record having form nil).
# Returns `#(end lp ln acc)` once the frames close, or nil when the text and the forms disagree.
def xa_dws_visit(form, ctx, s, n, fi, p, stk, lp, ln, acc):
    q = xa_dw_skip_ws(s, p, n)
    if (q >= n):
        return None
    else:
        c = al_at(s, q)
        if (not pairp(form)):
            return xa_dws_step(s, n, fi, xa_dw_skip_datum(s, q, n, 0), stk, lp, ln, acc)
        elif al_num_eq(c, 40):
            ln2 = xa_dws_line_at(s, lp, q, ln)
            src = xa_dws_src(fi, ln2)
            cctx = xa_dws_child_ctx(form, ctx)
            acc1 = (cons([ctx, form, src], acc) if stringp(ctx) else acc)
            acc2 = (cons([cctx, None, src], acc1) if (stringp(cctx) and (not stringp(ctx))) else acc1)
            return xa_dws_step(s, n, fi, al_wrap((q + 1)), cons([0, form, cctx], stk), q, ln2, acc2)
        elif al_truthy(xa_dws_quote_p(form, c)):
            ln2 = xa_dws_line_at(s, lp, q, ln)
            acc1 = (cons([ctx, form, xa_dws_src(fi, ln2)], acc) if stringp(ctx) else acc)
            w = (
                2
                if (al_num_eq(c, 44) and (al_wrap((q + 1)) < n) and al_num_eq(al_at(s, al_wrap((q + 1))), 64))
                else 1
            )
            return xa_dws_visit(head(tail(form)), ctx, s, n, fi, al_wrap((q + w)), cons([1, None, ctx], stk), q, ln2, acc1)
        else:
            return None

# Continue the walk after a datum ends at `p`: the next element of the innermost open list, its closing
# parenthesis, the dotted tail before it, or the end of a quote wrapper. A bare `.` is checked first: the reader
# folds `(a . nil)` into `(a)`, `(a . (b c))` into `(a b c)` and `(a . ,x)` into `(a unquote x)`, so the datum after
# the dot is the whole remaining list (or atom), whatever shape it now has.
def xa_dws_step(s, n, fi, p, stk, lp, ln, acc):
    if (stk is None):
        return [p, lp, ln, acc]
    else:
        fr = head(stk)
        if al_num_eq(al_at(fr, 0), 1):
            return xa_dws_step(s, n, fi, p, tail(stk), lp, ln, acc)
        else:
            rest = al_at(fr, 1)
            q = xa_dw_skip_ws(s, p, n)
            if (q >= n):
                return None
            elif al_truthy(xa_dws_bare_dot_p(s, q, n)):
                return xa_dws_visit(rest, al_at(fr, 2), s, n, fi, al_wrap((q + 1)), cons([0, None, al_at(fr, 2)], tail(stk)), lp, ln, acc)
            elif pairp(rest):
                return xa_dws_visit(head(rest), al_at(fr, 2), s, n, fi, p, cons([0, tail(rest), al_at(fr, 2)], tail(stk)), lp, ln, acc)
            elif (rest is None):
                if al_num_eq(al_at(s, q), 41):
                    return xa_dws_step(s, n, fi, al_wrap((q + 1)), tail(stk), lp, ln, acc)
                else:
                    return None
            else:
                return None

# True when the token at `q` is a bare `.` (the dotted-pair marker): a dot followed by a delimiter or the end.
def xa_dws_bare_dot_p(s, q, n):
    return (
        (
            True
            if (al_wrap((q + 1)) >= n)
            else (
                lambda c:
                    (
                        al_bool((c <= 32)) or
                        (
                            al_bool(al_num_eq(c, 40)) or
                            (
                                al_bool(al_num_eq(c, 41)) or
                                (
                                    al_bool(al_num_eq(c, 34)) or
                                    (
                                        al_bool(al_num_eq(c, 59)) or
                                        (al_bool(al_num_eq(c, 39)) or (al_bool(al_num_eq(c, 96)) or al_bool(al_num_eq(c, 44))))
                                    )
                                )
                            )
                        )
                    )
            )(al_at(s, al_wrap((q + 1))))
        )
        if al_num_eq(al_at(s, q), 46)
        else None
    )

# Walk the top-level forms of one source text from offset `p`; the reversed records. A top-level form the walk
# cannot follow keeps no records of its own and the text is skipped one datum ahead, so the other forms keep theirs.
def xa_dws_walk_top(forms, s, n, fi, p, lp, ln, acc):
    if (forms is None):
        return acc
    else:
        r = xa_dws_visit(head(forms), None, s, n, fi, p, None, lp, ln, acc)
        if (r is None):
            q = xa_dw_skip_ws(s, p, n)
            if (q >= n):
                return acc
            else:
                return xa_dws_walk_top(tail(forms), s, n, fi, xa_dw_skip_datum(s, q, n, 0), lp, ln, acc)
        else:
            return xa_dws_walk_top(tail(forms), s, n, fi, al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))

# Position records of source text `s` (file index `fi`): reversed `(owner form src)`, nil when unreadable.
def xa_dws_source_recs(s, fi):
    n = al_len(s)
    start = (xa_std_tok_comment(s, 2, n) if ((n >= 2) and al_truthy(string_eq_at(s, 0, "#!"))) else 0)
    pr = xa_std_parse_lisp_try(s)
    if (not al_eq(pr[0], sym("ok"))):
        return None
    else:
        return xa_dws_walk_top(pr[1], s, n, fi, start, 0, 1, None)

# Add the records `recs` (latest first) to the tables `tb`: a def record sets the function's def position (the
# earliest record wins, i.e. the later definition, as the compiler keeps it), a form record joins its bucket.
def xa_dws_add_recs(recs, tb):
    if (recs is None):
        return tb
    else:
        r = head(recs)
        owner = head(r)
        form = head(tail(r))
        src = nth(2, r)
        cur = tb.get(owner)
        dsrc = (None if (cur is None) else al_at(cur, 0))
        km = ({} if (cur is None) else al_at(cur, 1))
        return xa_dws_add_recs(tail(recs), map_put(tb, owner, (
            [(src if (dsrc is None) else dsrc), km]
            if (form is None)
            else (lambda k: [dsrc, map_put(km, k, cons(cons(form, src), km.get(k)))])(xa_dws_key(form))
        )))

# Read every program source of `paths` (file indices from 1) into the function -> `#(def-src keymap)` tables.
# !caps: (!fs-ro !try)
def xa_dws_tables(paths, fi, tb):
    if (paths is None):
        return tb
    else:
        r = xa_try((lambda : read_file(head(paths))))
        txt = (al_at(r, 1) if (al_eq(al_at(r, 0), sym("ok")) and stringp(al_at(r, 1))) else None)
        return xa_dws_tables(tail(paths), al_wrap((fi + 1)), (tb if (txt is None) else xa_dws_add_recs(xa_dws_source_recs(txt, fi), tb)))

# The `-g` debug context stored on the compiler module: `#(xa-dwarf tables checkpoints inl-ctx fn-locals)` for `paths`.
# !caps: (!fs-ro !try)
def xa_dws_ctx(paths):
    return [sym("xa-dwarf"), xa_dws_tables(paths, 1, {}), None, [1, {}, {}], {}]

# Rebuild the 5-slot `:dbg` vector preserving slots 3 (`inl-ctx`) and 4 (`fn-locals`) when present.
def xa_dws_dbg_with_ckpts(d, ckpts):
    return [
        al_at(d, 0),
        al_at(d, 1),
        ckpts,
        (al_at(d, 3) if (al_len(d) > 3) else [1, {}, {}]),
        (al_at(d, 4) if (al_len(d) > 4) else {})
    ]

# Initialize a worker chunk's `:dbg` vector with a disjoint `inl-ctx` id range starting at `base-id + 1`.
def xa_dws_dbg_worker(d, base_id):
    if (not vecp(d)):
        return d
    else:
        return [al_at(d, 0), al_at(d, 1), None, [al_wrap((base_id + 1)), {}, {}], {}]

# Copy all key/value pairs from map `src` into map `dst`.
def xa_dws_merge_map_loop(ks, src, dst):
    if (ks is None):
        return dst
    else:
        return xa_dws_merge_map_loop(tail(ks), src, map_put(dst, head(ks), src.get(head(ks))))

# Merge map `src` into map `dst` (nil-safe).
def xa_dws_merge_map(src, dst):
    if ((not mapp(src)) or al_num_eq(al_len(src), 0)):
        if mapp(dst):
            return dst
        else:
            return {}
    else:
        return xa_dws_merge_map_loop(map_keys(src), src, (dst if mapp(dst) else {}))

# True when `d` is a genuine `'xa-dwarf` `:dbg` metadata vector.
def xa_dws_dbg_vec_p(d):
    return (vecp(d) and (al_bool((al_len(d) > 0)) and al_eq(al_at(d, 0), sym("xa-dwarf"))))

# Merge worker `:dbg` vector `d2` (slots 3 `id->chain` and 4 `fn-locals`) into master `:dbg` vector `d1`.
def xa_dws_merge_dbg(d1, d2):
    if ((not al_truthy(xa_dws_dbg_vec_p(d1))) or (not al_truthy(xa_dws_dbg_vec_p(d2)))):
        return d1
    else:
        ic1 = (al_at(d1, 3) if (al_len(d1) > 3) else [1, {}, {}])
        ic2 = (al_at(d2, 3) if (al_len(d2) > 3) else None)
        icm = (
            [
                (al_at(ic2, 0) if (al_at(ic2, 0) > al_at(ic1, 0)) else al_at(ic1, 0)),
                xa_dws_merge_map(al_at(ic2, 1), al_at(ic1, 1)),
                xa_dws_merge_map(al_at(ic2, 2), al_at(ic1, 2))
            ]
            if vecp(ic2)
            else ic1
        )
        fl1 = (al_at(d1, 4) if (al_len(d1) > 4) else {})
        fl2 = (al_at(d2, 4) if (al_len(d2) > 4) else None)
        return [al_at(d1, 0), al_at(d1, 1), al_at(d1, 2), icm, xa_dws_merge_map(fl2, fl1)]

# Merge worker `cmod`'s `:dbg` into master `mod` (no-op when `-g` is off).
def xa_dws_merge_dbg_cm(mod, cm):
    d1 = xa_cmod_xcmdbg(mod)
    d2 = xa_cmod_xcmdbg(cm)
    if ((not al_truthy(xa_dws_dbg_vec_p(d1))) or (not al_truthy(xa_dws_dbg_vec_p(d2)))):
        return mod
    else:
        return xa_cmod_upd(mod, _dbg, xa_dws_merge_dbg(d1, d2))

# Merge element `idx` (worker `:dbg`) of chunk result `cres` into master `mod` (no-op when `-g` is off).
def xa_dws_merge_dbg_cmod(mod, cres, idx):
    if ((not al_truthy(xa_dws_dbg_vec_p(xa_cmod_xcmdbg(mod)))) or (xa_list_len(cres) <= idx)):
        return mod
    else:
        d2 = nth(idx, cres)
        if (not al_truthy(xa_dws_dbg_vec_p(d2))):
            return mod
        else:
            return xa_cmod_upd(mod, _dbg, xa_dws_merge_dbg(xa_cmod_xcmdbg(mod), d2))

# Intern an inline chain `chain` in `inl-ctx` (`#(next-id id->chain chain->id)`), returning `(id . new-inl-ctx)`.
def xa_dws_intern_inl(chain, inl_ctx):
    hit = (al_at(inl_ctx, 2)).get(chain)
    if (not (hit is None)):
        return cons(hit, inl_ctx)
    else:
        id = al_at(inl_ctx, 0)
        return cons(
            id,
            [al_wrap((id + 1)), map_put(al_at(inl_ctx, 1), id, chain), map_put(al_at(inl_ctx, 2), chain, id)]
        )

# True when lexical binding name `nm` is a user-authored local variable (not a compiler-generated temp or gensym).
def xa_dws_l_user_local_p(nm):
    return (
        stringp(nm) and
        (
            al_bool((al_len(nm) > 0)) and
            (
                al_bool((not al_equal(nm, "_"))) and
                (
                    al_bool((not al_truthy(xa_dw_prefix_p(nm, "__")))) and
                    (
                        al_bool((not al_truthy(xa_dw_prefix_p(nm, "_xa_")))) and
                        (
                            al_bool((not al_truthy(xa_dw_prefix_p(nm, "tcd_")))) and
                            (al_bool((string_find(nm, "#", 0) < 0)) and al_bool((string_find(nm, "@", 0) < 0)))
                        )
                    )
                )
            )
        )
    )

# Record a named `let`/`let*`/`mv-let` binding on the lowering state's `-g` debug slot (no-op without `-g`),
# using the just-finished binding initializer's line when available.
def xa_dws_l_record_local(st, nm, ssa_var):
    d = xa_air_l_st_dbg(st)
    if ((d is None) or (not stringp(ssa_var)) or (not al_truthy(xa_dws_l_user_local_p(nm)))):
        return st
    else:
        locs = (al_at(d, 2) if (al_len(d) > 2) else None)
        dsrc = (al_at(d, 3) if ((al_len(d) > 3) and numberp(al_at(d, 3))) else al_at(d, 0))
        return xa_air_l_st_set_dbg(st, [al_at(d, 0), al_at(d, 1), cons([nm, dsrc, ssa_var, "val"], locs), None])

# Remap `"dbg-locals"` SSA names through H2L's `f64map` so unboxed `f64` locals track their `f64` vreg.
def xa_dws_h2l_remap_locs(locs, f64map, acc):
    if (locs is None):
        return reverse(acc)
    else:
        it = head(locs)
        v = al_at(it, 2)
        hit = f64map.get(v)
        return xa_dws_h2l_remap_locs(tail(locs), f64map, cons(([al_at(it, 0), al_at(it, 1), hit, "f64"] if stringp(hit) else it), acc))

# Update the `"dbg-locals"` attribute in `attrs` using H2L's `f64map` (O(1) no-op when `-g` is off or `f64map` empty).
def xa_dws_h2l_remap_attrs(attrs, f64map, acc):
    if (attrs is None):
        return reverse(acc)
    else:
        a = head(attrs)
        if (pairp(a) and al_equal(head(a), "dbg-locals") and pairp(tail(a))):
            return xa_dws_h2l_remap_attrs(tail(attrs), f64map, cons(["dbg-locals", xa_dws_h2l_remap_locs(head(tail(a)), f64map, None)], acc))
        else:
            return xa_dws_h2l_remap_attrs(tail(attrs), f64map, cons(a, acc))

# Remap `"dbg-locals"` function attribute entries when `f64map` is non-empty (no-op without `-g`).
def xa_dws_h2l_remap_locals(attrs, f64map):
    if ((attrs is None) or
        (not mapp(f64map)) or
        al_num_eq(al_len(f64map), 0) or
        (xa_air_v_get_attr(attrs, "dbg-locals") is None)):
        return attrs
    else:
        return xa_dws_h2l_remap_attrs(attrs, f64map, None)

# Deduplicate recorded `(name, ssa-var)` local entries in program order, keeping the first declaration per pair.
def xa_dws_l_dedup_locals(xs, seen, acc):
    if (xs is None):
        return reverse(acc)
    else:
        it = head(xs)
        k = cons(al_at(it, 0), al_at(it, 2))
        if (k in seen):
            return xa_dws_l_dedup_locals(tail(xs), seen, acc)
        else:
            return xa_dws_l_dedup_locals(tail(xs), map_put(seen, k, True), cons(it, acc))

# Attach recorded `-g` local bindings as a `"dbg-locals"` function attribute when present (unchanged without `-g`).
def xa_dws_l_attach_locals(st, attrs):
    d = xa_air_l_st_dbg(st)
    if ((d is None) or (al_len(d) <= 2) or (al_at(d, 2) is None)):
        return attrs
    else:
        return cons(["dbg-locals", xa_dws_l_dedup_locals(reverse(al_at(d, 2)), {}, None)], attrs)

# Debug info of definition `fname` under `-g`: its own table, else that of its source owner (lambda owner or generic
# function of a trait specialization); nil without `-g` or when the function has no table.
def xa_dws_def_info(fname, cmod):
    d = xa_cmod_xcmdbg(cmod)
    if (not vecp(d)):
        return None
    else:
        hit = (al_at(d, 1)).get(fname)
        if (hit is None):
            return (al_at(d, 1)).get(xa_dw_line_key(fname))
        else:
            return hit

# Definition record `def` with field 13 set to the `-g` debug info of `fname` (unchanged when there is none).
def xa_dws_def_with_info(def_, fname, cmod):
    info = xa_dws_def_info(fname, cmod)
    if ((info is None) or (al_at(info, 0) is None)):
        return def_
    else:
        return append(def_, [info])

# Rebuilt definition record `nd` with the debug field 13 of the original record `d` carried over (fields up to 12
# padded with nil), for the passes that keep only the first fields.
def xa_dws_def_keep(d, nd):
    if (xa_list_len(d) > 13):
        return xa_dws_pad13(nd, 0, nth(13, d), None)
    else:
        return nd

# The first 13 fields of `xs` (nil-padded) followed by `info`.
def xa_dws_pad13(xs, i, info, acc):
    if (i >= 13):
        return reverse(cons(info, acc))
    else:
        return xa_dws_pad13((tail(xs) if pairp(xs) else None), al_wrap((i + 1)), info, cons((head(xs) if pairp(xs) else None), acc))

# Best candidate position of `form` among `cs`: the nearest at or after the current position `cur`, else the
# nearest before it; nil when no candidate is structurally equal.
def xa_dws_pick(cs, form, cur, after, before):
    if (cs is None):
        if (after is None):
            return before
        else:
            return after
    else:
        c = head(cs)
        if (not al_truthy(xa_dws_same_p(head(c), form))):
            return xa_dws_pick(tail(cs), form, cur, after, before)
        else:
            s = tail(c)
            if (s >= cur):
                return xa_dws_pick(tail(cs), form, cur, (s if ((after is None) or (s < after)) else after), before)
            else:
                return xa_dws_pick(tail(cs), form, cur, after, (s if ((before is None) or (s > before)) else before))

# Source position of list form `form` for the debug slot `d`, or nil when it has no different known line.
def xa_dws_l_src(form, d):
    cs = (al_at(d, 1)).get(xa_dws_key(form))
    s = (None if (cs is None) else xa_dws_pick(cs, form, al_at(d, 0), None, None))
    if ((s is None) or al_num_eq(s, al_at(d, 0))):
        return None
    else:
        return s

# `-g` twin of the list arm of `xa-air-l-eval`: lower `expr` at its own line when it has one.
def xa_dws_l_eval_call(expr, env, in_tail, want_mv, kstk, st):
    d = xa_air_l_st_dbg(st)
    s = xa_dws_l_src(expr, d)
    if (s is None):
        return xa_air_l_eval_call(expr, env, in_tail, want_mv, kstk, st)
    else:
        return xa_air_l_eval_call(
            expr,
            env,
            in_tail,
            want_mv,
            cons([sym("dbg-src"), al_at(d, 0)], kstk),
            xa_air_l_st_set_dbg(st, [s, al_at(d, 1), (al_at(d, 2) if (al_len(d) > 2) else None), None])
        )

# `-g` twin of `xa-air-l-eval-cond`: lower a branch condition at its own line when it has one.
def xa_dws_l_eval_cond(test, env, true_blk, false_blk, allow_t, allow_f, kstk, st):
    d = xa_air_l_st_dbg(st)
    s = (xa_dws_l_src(test, d) if pairp(test) else None)
    if (s is None):
        return xa_air_l_eval_cond_at(test, env, true_blk, false_blk, allow_t, allow_f, kstk, st)
    else:
        return xa_air_l_eval_cond_at(
            test,
            env,
            true_blk,
            false_blk,
            allow_t,
            allow_f,
            cons([sym("dbg-src"), al_at(d, 0)], kstk),
            xa_air_l_st_set_dbg(st, [s, al_at(d, 1), (al_at(d, 2) if (al_len(d) > 2) else None), None])
        )

# Restore the current source position `src` saved by a `dbg-src` frame, remembering the popped child line in slot 3.
def xa_dws_l_restore(st, src):
    d = xa_air_l_st_dbg(st)
    if (d is None):
        return st
    else:
        return xa_air_l_st_set_dbg(st, [src, al_at(d, 1), (al_at(d, 2) if (al_len(d) > 2) else None), al_at(d, 0)])

# Instruction `ins` stamped with the current position of debug slot `d` when it has no `src` yet.
def xa_dws_l_stamp(ins, d):
    is_inst = (
        al_eq(ins[0], sym("air-inst"))
        if vecp(ins)
        else (pairp(ins) and al_eq(head(ins), sym("air-inst")))
    )
    if ((not al_truthy(is_inst)) or (al_at(d, 0) is None) or (not (xa_air_inst_src(ins) is None))):
        return ins
    else:
        return xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            xa_air_inst_op(ins),
            xa_air_inst_args(ins),
            xa_air_inst_facts(ins),
            al_at(d, 0),
            xa_air_inst_attrs(ins)
        )

# Terminator `term` stamped with the current position of debug slot `d` when it has no `src` yet.
def xa_dws_l_stamp_term(term, d):
    is_term = (
        al_eq(term[0], sym("air-term"))
        if vecp(term)
        else (pairp(term) and al_eq(head(term), sym("air-term")))
    )
    if ((not al_truthy(is_term)) or (al_at(d, 0) is None) or (not (xa_air_term_src(term) is None))):
        return term
    else:
        return xa_air_mk_term(xa_air_term_op(term), xa_air_term_args(term), al_at(d, 0), xa_air_term_attrs(term))

# Compiler module `cmod` with an empty checkpoint list (unchanged when `-g` is off or the list is empty).
def xa_dws_x64_reset(cmod):
    d = xa_cmod_xcmdbg(cmod)
    if ((not vecp(d)) or (al_at(d, 2) is None)):
        return cmod
    else:
        return xa_cmod_upd(cmod, _dbg, xa_dws_dbg_with_ckpts(d, None))

# Destination vreg names of an AIR-L instruction's `dsts` list.
def xa_dws_dst_names(dsts, acc):
    if (dsts is None):
        return reverse(acc)
    else:
        nm = xa_air_v_dst_name(head(dsts))
        return xa_dws_dst_names(tail(dsts), (cons(nm, acc) if stringp(nm) else acc))

# Codegen state `st` with a checkpoint for AIR-L instruction `i` of `insts` (unchanged without `-g`).
def xa_dws_x64_ckpt_at(insts, i, st):
    d = xa_cmod_xcmdbg(nth(2, st))
    if (not vecp(d)):
        return st
    else:
        ins = xa_air_v_inst_at(insts, i)
        src = xa_air_inst_src(ins)
        dns = xa_dws_dst_names(xa_air_inst_dsts(ins), None)
        if ((src is None) and (dns is None)):
            return st
        else:
            return [
                nth(0, st),
                nth(1, st),
                xa_cmod_upd(
                    nth(2, st),
                    _dbg,
                    xa_dws_dbg_with_ckpts(d, cons([nth(0, st), nth(1, st), src, dns], al_at(d, 2)))
                )
            ]

# Checkpoint at the end of a block's separately lowered instructions: the first instruction fused into the
# terminator, when there is one.
def xa_dws_x64_ckpt_end(insts, n, st):
    if ((not vecp(xa_cmod_xcmdbg(nth(2, st)))) or (n >= xa_air_v_ninsts(insts))):
        return st
    else:
        return xa_dws_x64_ckpt_at(insts, n, st)

# `(instruction . (src . dst-names))` pairs of the reversed IR list `pos`, split by the checkpoints `ks` (latest
# first) whose list `w` (0 hot, 1 cold) marks where each one began; prepended to `acc` in program order.
# Cold slow-path stubs (`w = 1`) keep `src` for lines/inlines but drop `dst-names` so they never hijack hot local defs.
def xa_dws_x64_assign(pos, ks, w, acc):
    if ((ks is None) or (not pairp(pos))):
        return acc
    elif al_eq(pos, nth(w, head(ks))):
        return xa_dws_x64_assign(pos, tail(ks), w, acc)
    else:
        return xa_dws_x64_assign(tail(pos), ks, w, cons(cons(head(pos), cons(nth(2, head(ks)), (nth(3, head(ks)) if al_num_eq(w, 0) else None))), acc))

# Bucket the `(instruction . info)` pairs `rev` (reverse program order) by instruction content.
def xa_dws_x64_bucket(rev, m):
    if (rev is None):
        return m
    else:
        ins = head(head(rev))
        return xa_dws_x64_bucket(tail(rev), map_put(m, ins, cons(head(rev), m.get(ins))))

# The content -> `(object . (src . dst-names))` map of one function's freshly lowered IR `st3`, or nil without `-g`.
def xa_dws_x64_map(st3):
    d = xa_cmod_xcmdbg(nth(2, st3))
    if ((not vecp(d)) or (al_at(d, 2) is None)):
        return None
    else:
        hot = xa_dws_x64_assign(nth(0, st3), al_at(d, 2), 0, None)
        cold = xa_dws_x64_assign(nth(1, st3), al_at(d, 2), 1, None)
        return xa_dws_x64_bucket(reverse(append(hot, cold)), {})

# Remove the entry for object `ins` from bucket `es`: `(info . remaining)`, or nil when absent.
def xa_dws_take_eq(es, ins, pre):
    if (es is None):
        return None
    elif al_eq(head(head(es)), ins):
        return cons(tail(head(es)), xa_rev_prepend(pre, tail(es)))
    else:
        return xa_dws_take_eq(tail(es), ins, cons(head(es), pre))

# True when GPR id `r` is callee-saved on `a64` (x19..x25, x28) or x86-64 (rbx=3, r14=14, r15=15).
def xa_dws_cs_gpr_p(r, a64):
    if al_truthy(a64):
        return ((al_bool((r >= 19)) and al_bool((r <= 25))) or al_bool(al_num_eq(r, 28)))
    else:
        return (al_bool(al_num_eq(r, 3)) or (al_bool(al_num_eq(r, 14)) or al_bool(al_num_eq(r, 15))))

# True when final backend IR instruction `ins` does not fall through (jump, branch-reg, return, trap).
def xa_dws_nofall_ir_p(ins, a64):
    if (not pairp(ins)):
        return None
    else:
        op = head(ins)
        if al_truthy(a64):
            return (
                al_eq(op, sym("b")) or
                (
                    al_eq(op, sym("b-far")) or
                    (
                        al_eq(op, sym("br")) or
                        (al_eq(op, sym("ret")) or (al_eq(op, sym("brk")) or al_eq(op, sym("udf"))))
                    )
                )
            )
        else:
            return (
                numberp(op) and
                (
                    al_bool(al_num_eq(op, 7)) or
                    (
                        al_bool(al_num_eq(op, 8)) or
                        (al_bool(al_num_eq(op, 21)) or (al_bool(al_num_eq(op, 60)) or al_bool(al_num_eq(op, 115))))
                    )
                )
            )

# Scan one AIR-L block's instructions for `f64` boxing (`l.store f64` + `l.tag 5`), `i64` fixnum tagging
# (`l.shl 3` + `l.fix.word`), and tagged-fixnum `l.fix.word` aliases, recording `boxed-var -> (var ty primary-p)` in `ubm`.
def xa_dws_unbox_scan_insts(insts, i, n, f64p, shl3, ubm):
    if (i >= n):
        return [f64p, shl3, ubm]
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        d0 = (xa_air_v_dst_name(head(dsts)) if pairp(dsts) else None)
        if (al_equal(op, "l.store") and
            al_num_eq(xa_list_len(args), 4) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, args))), "f64") and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(3, args)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i")) and
            al_num_eq(xa_air_v_op_arg1(nth(2, args)), 8)):
            return xa_dws_unbox_scan_insts(insts, al_wrap((i + 1)), n, map_put(f64p, xa_air_v_op_arg1(nth(1, args)), xa_air_v_op_arg1(nth(3, args))), shl3, ubm)
        elif (al_equal(op, "l.tag") and
            stringp(d0) and
            al_num_eq(xa_list_len(args), 2) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
            al_num_eq(xa_air_v_op_arg1(nth(1, args)), 5) and
            (xa_air_v_op_arg1(nth(0, args)) in f64p)):
            return xa_dws_unbox_scan_insts(insts, al_wrap((i + 1)), n, f64p, shl3, map_put(ubm, d0, [f64p.get(xa_air_v_op_arg1(nth(0, args))), "f64", True]))
        elif (al_equal(op, "l.shl") and
            stringp(d0) and
            al_num_eq(xa_list_len(args), 2) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
            al_num_eq(xa_air_v_op_arg1(nth(1, args)), 3)):
            return xa_dws_unbox_scan_insts(insts, al_wrap((i + 1)), n, f64p, map_put(shl3, d0, xa_air_v_op_arg1(nth(0, args))), ubm)
        elif (al_equal(op, "l.fix.word") and
            stringp(d0) and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("var"))):
            srcv = xa_air_v_op_arg1(head(args))
            return xa_dws_unbox_scan_insts(insts, al_wrap((i + 1)), n, f64p, shl3, (
                map_put(ubm, d0, [shl3.get(srcv), "i64", True])
                if (srcv in shl3)
                else map_put(ubm, d0, [srcv, "val", None])
            ))
        else:
            return xa_dws_unbox_scan_insts(insts, al_wrap((i + 1)), n, f64p, shl3, ubm)

# Scan all blocks of AIR-L function `fn` to recover unboxed `f64`/`i64` and tagged-fixnum SSA vars for boxed `val` locals.
def xa_dws_unbox_scan_blks(blocks, b, nb, f64p, shl3, ubm):
    if (b >= nb):
        return ubm
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, b))
        r = xa_dws_unbox_scan_insts(insts, 0, xa_air_v_ninsts(insts), f64p, shl3, ubm)
        return xa_dws_unbox_scan_blks(blocks, al_wrap((b + 1)), nb, al_at(r, 0), al_at(r, 1), al_at(r, 2))

# Build `boxed-vname -> (unboxed-vname ty primary-p)` map for an AIR-L function.
def xa_dws_unbox_scan(air_l_fn):
    blocks = xa_air_fn_blocks(air_l_fn)
    return xa_dws_unbox_scan_blks(blocks, 0, xa_air_v_nblks(blocks), {}, {}, {})

# Remap `"dbg-locals"` entries with pre-DCE `ubm` so dead `l.tag`/`l.fix.word` boxing never drops `-g` local bindings.
def xa_dws_airl_remap_locs(locs, ubm, acc, chg):
    if (locs is None):
        return cons(reverse(acc), chg)
    else:
        it = head(locs)
        v = al_at(it, 2)
        hit = ubm.get(v)
        if (pairp(hit) and stringp(head(hit)) and (not al_equal(head(hit), v))):
            u = head(hit)
            uty = head(tail(hit))
            pri = nth(2, hit)
            nit = ([al_at(it, 0), al_at(it, 1), u, uty, v, al_at(it, 3)] if al_truthy(pri) else (it if (al_len(it) > 4) else [al_at(it, 0), al_at(it, 1), v, al_at(it, 3), u, uty]))
            return xa_dws_airl_remap_locs(tail(locs), ubm, cons(nit, acc), (chg if al_truthy(chg) else al_bool((not al_eq(nit, it)))))
        else:
            return xa_dws_airl_remap_locs(tail(locs), ubm, cons(it, acc), chg)

# Follow `ret-subst` (`vname -> (var next)`) up to `lim` hops to find the surviving SSA variable name.
def xa_dws_h_subst_one(v, ret_subst, lim):
    if ((lim <= 0) or (not stringp(v))):
        return v
    else:
        hit = ret_subst.get(v)
        if (pairp(hit) and
            al_eq(head(hit), sym("var")) and
            stringp(head(tail(hit))) and
            (not al_equal(head(tail(hit)), v))):
            return xa_dws_h_subst_one(head(tail(hit)), ret_subst, al_wrap((lim - 1)))
        else:
            return v

# Remap `"dbg-locals"` SSA names through AIR-H inliner `ret-subst`: `(new-locs . chg-p)`.
def xa_dws_h_subst_locs(locs, ret_subst, acc, chg):
    if (locs is None):
        return cons(reverse(acc), chg)
    else:
        it = head(locs)
        v = al_at(it, 2)
        nv = xa_dws_h_subst_one(v, ret_subst, 8)
        if al_equal(nv, v):
            return xa_dws_h_subst_locs(tail(locs), ret_subst, cons(it, acc), chg)
        else:
            return xa_dws_h_subst_locs(tail(locs), ret_subst, cons([al_at(it, 0), al_at(it, 1), nv, al_at(it, 3)], acc), True)

# Preserve `-g` `"dbg-locals"` bindings across AIR-H single-block inlining `ret-subst` (O(1) no-op without `-g`).
def xa_dws_h_subst_locals(fn, ret_subst):
    attrs = xa_air_fn_attrs(fn)
    dl = (
        None
        if ((attrs is None) or (not mapp(ret_subst)) or al_num_eq(al_len(ret_subst), 0))
        else xa_air_v_get_attr(attrs, "dbg-locals")
    )
    if ((dl is None) or (not pairp(tail(dl)))):
        return fn
    else:
        r = xa_dws_h_subst_locs(tail(dl), ret_subst, None, None)
        if (not al_truthy(tail(r))):
            return fn
        else:
            return xa_air_mk_fn(
                xa_air_fn_name(fn),
                xa_air_fn_params(fn),
                xa_air_fn_rets(fn),
                xa_air_fn_effects(fn),
                xa_air_fn_caps(fn),
                xa_air_fn_blocks(fn),
                xa_air_fn_valtbl(fn),
                xa_air_fn_valord(fn),
                xa_air_fn_blkidx(fn),
                xa_dws_airl_set_locs(attrs, head(r), None)
            )

# Replace the `"dbg-locals"` attribute in `attrs` with `nlocs`.
def xa_dws_airl_set_locs(attrs, nlocs, acc):
    if (attrs is None):
        return reverse(acc)
    else:
        a = head(attrs)
        if (pairp(a) and al_equal(head(a), "dbg-locals")):
            return xa_dws_airl_set_locs(tail(attrs), nlocs, cons(["dbg-locals", nlocs], acc))
        else:
            return xa_dws_airl_set_locs(tail(attrs), nlocs, cons(a, acc))

# Preserve `-g` `"dbg-locals"` bindings across AIR-L DCE by recording unboxed `f64`/`i64` and tagged-fixnum aliases
# before dead `l.tag`/`l.fix.word` instructions are removed; O(1) no-op when `-g` is off.
def xa_dws_airl_unbox_locals(fn):
    attrs = xa_air_fn_attrs(fn)
    dl = (None if (attrs is None) else xa_air_v_get_attr(attrs, "dbg-locals"))
    if ((dl is None) or (not pairp(tail(dl)))):
        return fn
    else:
        ubm = xa_dws_unbox_scan(fn)
        r = (
            cons(None, None)
            if al_num_eq(al_len(ubm), 0)
            else xa_dws_airl_remap_locs(tail(dl), ubm, None, None)
        )
        if (not al_truthy(tail(r))):
            return fn
        else:
            return xa_air_mk_fn(
                xa_air_fn_name(fn),
                xa_air_fn_params(fn),
                xa_air_fn_rets(fn),
                xa_air_fn_effects(fn),
                xa_air_fn_caps(fn),
                xa_air_fn_blocks(fn),
                xa_air_fn_valtbl(fn),
                xa_air_fn_valord(fn),
                xa_air_fn_blkidx(fn),
                xa_dws_airl_set_locs(attrs, head(r), None)
            )

# True when AIR type string `ty` is a supported DWARF base type (`val`, `i64`, `f64`, `b1`).
def xa_dws_dwarf_type(ty):
    if al_equal(ty, "i64"):
        return "i64"
    elif al_equal(ty, "f64"):
        return "f64"
    elif al_equal(ty, "b1"):
        return "b1"
    else:
        return "val"

# Resolve one SSA variable `vname` of DWARF type `vty` to a backend location `xloc`, or nil when ineligible.
def xa_dws_resolve_one_xloc(vname, vty, loc_map, vmap, fr, a64, skip_cs_p, skip_raw_p):
    vid = (xa_air_ra_vmap_get(vmap, vname) if mapp(vmap) else None)
    loc = (loc_map.get(vid) if (numberp(vid) and mapp(loc_map)) else None)
    frameless = (xa_be_a64_fr_frameless_p(fr) if al_truthy(a64) else xa_be_x64_fr_frameless_p(fr))
    raw_p = (pairp(loc) and al_eq(head(loc), sym("raw-slot")))
    ok0 = (
        al_bool((not (loc is None))) and
        (
            al_bool((not (al_truthy(skip_raw_p) and al_truthy(raw_p)))) and
            al_bool((not (pairp(loc) and
                (al_eq(head(loc), sym("simd-slot")) or
                    al_eq(head(loc), sym("scratch-slot")) or
                    al_eq(head(loc), sym("fp-tmp")) or
                    al_eq(head(loc), sym("fp-tmp2")) or
                    al_eq(head(loc), sym("simd-tmp")) or
                    al_eq(head(loc), sym("simd-tmp2")) or
                    al_eq(head(loc), sym("ymm-tmp"))))))
        )
    )
    xloc = (
        (xa_be_a64_resolve_loc(loc, fr) if al_truthy(a64) else xa_be_x64_resolve_loc(loc, fr))
        if al_truthy(ok0)
        else None
    )
    if (pairp(xloc) and
        (not (al_eq(head(xloc), sym("mem")) and al_truthy(frameless))) and
        (not (al_eq(head(xloc), sym("gpr")) and
            al_truthy(skip_cs_p) and
            al_truthy(xa_dws_cs_gpr_p(tail(xloc), a64)))) and
        (not al_eq(head(xloc), sym("ymm"))) and
        (al_eq(head(xloc), sym("gpr")) or
            al_eq(head(xloc), sym("mem")) or
            (al_equal(vty, "f64") and (al_eq(head(xloc), sym("xmm")) or al_eq(head(xloc), sym("fpr")))))):
        return xloc
    else:
        return None

# Pick primary and fallback `(var . ty)` pair for one `"dbg-locals"` item using `ubm` and any pre-DCE slot 4/5 fallback.
def xa_dws_local_cands(it, v0, vty0, ubm):
    uh = (ubm.get(v0) if mapp(ubm) else None)
    pri_u = (
        (al_bool((not al_equal(head(uh), v0))) if al_truthy(nth(2, uh)) else None)
        if pairp(uh)
        else None
    )
    fb_u = (pairp(uh) and (al_bool((not al_truthy(nth(2, uh)))) and al_bool((not al_equal(head(uh), v0)))))
    has_s4 = (
        al_bool((al_len(it) > 5)) and
        (stringp(al_at(it, 4)) and al_bool((not al_equal(al_at(it, 4), v0))))
    )
    if al_truthy(pri_u):
        return [head(uh), head(tail(uh)), v0, vty0]
    elif al_truthy(fb_u):
        return [v0, vty0, head(uh), head(tail(uh))]
    elif al_truthy(has_s4):
        return [v0, vty0, al_at(it, 4), xa_dws_dwarf_type(al_at(it, 5))]
    else:
        return [v0, vty0, None, None]

# Resolve a function's recorded `"dbg-locals"` against RA `loc-map`, `vmap`, and frame `fr`.
# Returns `(resolved-list . vname->idxs-map)` where each resolved entry is `#(idx nm file line vty xloc ssa-var fb)`.
def xa_dws_resolve_locals(locs, loc_map, vmap, fr, valtbl, ubm, a64, skip_cs_p, skip_raw_p, idx, acc, vm):
    if (locs is None):
        return cons(reverse(acc), vm)
    else:
        it = head(locs)
        nm = al_at(it, 0)
        dsrc = al_at(it, 1)
        fi = xa_dws_src_file(dsrc)
        ln = xa_dws_src_line(dsrc)
        v0 = al_at(it, 2)
        vty00 = (xa_air_v_val_type(v0, valtbl) if mapp(valtbl) else al_at(it, 3))
        vty0 = xa_dws_dwarf_type((vty00 if stringp(vty00) else al_at(it, 3)))
        cs = xa_dws_local_cands(it, v0, vty0, ubm)
        vp = nth(0, cs)
        tp = nth(1, cs)
        vf = nth(2, cs)
        tf = nth(3, cs)
        xp = xa_dws_resolve_one_xloc(vp, tp, loc_map, vmap, fr, a64, skip_cs_p, skip_raw_p)
        xf = (
            xa_dws_resolve_one_xloc(vf, tf, loc_map, vmap, fr, a64, skip_cs_p, skip_raw_p)
            if stringp(vf)
            else None
        )
        if (not (xp is None)):
            has_fb = al_bool((not (xf is None)))
            fb_idx = al_wrap((idx + 1))
            fb = ([fb_idx, nm, fi, ln, tf, xf, vf, None] if al_truthy(has_fb) else None)
            rec = [idx, nm, fi, ln, tp, xp, vp, fb]
            vm1 = map_put(vm, vp, cons(idx, vm.get(vp)))
            vm2 = (map_put(vm1, vf, cons(fb_idx, vm1.get(vf))) if al_truthy(has_fb) else vm1)
            return xa_dws_resolve_locals(tail(locs), loc_map, vmap, fr, valtbl, ubm, a64, skip_cs_p, skip_raw_p, (al_wrap((idx + 2)) if al_truthy(has_fb) else al_wrap((idx + 1))), cons(rec, acc), vm2)
        elif (not (xf is None)):
            rec = [idx, nm, fi, ln, tf, xf, vf, None]
            return xa_dws_resolve_locals(tail(locs), loc_map, vmap, fr, valtbl, ubm, a64, skip_cs_p, skip_raw_p, al_wrap((idx + 1)), cons(rec, acc), map_put(vm, vf, cons(idx, vm.get(vf))))
        else:
            return xa_dws_resolve_locals(tail(locs), loc_map, vmap, fr, valtbl, ubm, a64, skip_cs_p, skip_raw_p, idx, acc, vm)

# Update `last-def` map (`vname -> seq`) for all names in `dnames` that appear in `vm`.
def xa_dws_mark_defs(dnames, vm, seq, last_def):
    if (dnames is None):
        return last_def
    else:
        v = head(dnames)
        return xa_dws_mark_defs(tail(dnames), vm, seq, (map_put(last_def, v, seq) if (v in vm) else last_def))

# Match every instruction in `xs` against `dm`, producing `(list matched-list last-def-map rem-dm)` in program order.
def xa_dws_match_ir_ex(xs, dm, vm, a64, seq, acc, last_def):
    if (xs is None):
        return [reverse(acc), last_def, dm]
    else:
        ins = head(xs)
        if al_truthy((
            xa_dws_a64_non_ins_p(ins)
            if al_truthy(a64)
            else (al_bool((not pairp(ins))) or al_eq(head(ins), 0))
        )):
            return xa_dws_match_ir_ex(tail(xs), dm, vm, a64, al_wrap((seq + 1)), cons(cons(ins, None), acc), last_def)
        else:
            hit = xa_dws_take_eq(dm.get(ins), ins, None)
            info = (None if (hit is None) else head(hit))
            dm1 = (dm if (hit is None) else map_put(dm, ins, tail(hit)))
            ld1 = (
                xa_dws_mark_defs(tail(info), vm, seq, last_def)
                if (pairp(info) and
                    pairp(tail(info)) and
                    (not (vm is None)) and
                    (not al_truthy(xa_dws_nofall_ir_p(ins, a64))))
                else last_def
            )
            return xa_dws_match_ir_ex(tail(xs), dm1, vm, a64, al_wrap((seq + 1)), cons(cons(ins, info), acc), ld1)

# Match every instruction in `xs` against `dm`, producing `(matched-list . last-def-map)` in program order.
def xa_dws_match_ir(xs, dm, vm, a64, seq, acc, last_def):
    r = xa_dws_match_ir_ex(xs, dm, vm, a64, seq, acc, last_def)
    return cons(nth(0, r), nth(1, r))

# Return destination register key `(kind . reg)` (`'gpr` or `'fpr`) of an AArch64 IR instruction, or nil.
def xa_dws_a64_dst_reg(ins):
    if ((not pairp(ins)) or (not pairp(tail(ins))) or (not numberp(nth(1, ins)))):
        return None
    else:
        op = head(ins)
        rd = nth(1, ins)
        if (al_eq(op, sym("ldur-d")) or
            al_eq(op, sym("ldr-d")) or
            al_eq(op, sym("ldr-d-rx")) or
            al_eq(op, sym("ldr-d-sx")) or
            al_eq(op, sym("fmov-dd")) or
            al_eq(op, sym("fmov-dx")) or
            al_eq(op, sym("fadd-d")) or
            al_eq(op, sym("fsub-d")) or
            al_eq(op, sym("fmul-d")) or
            al_eq(op, sym("fdiv-d")) or
            al_eq(op, sym("fsqrt-d")) or
            al_eq(op, sym("fneg-d")) or
            al_eq(op, sym("fabs-d")) or
            al_eq(op, sym("fmadd-d")) or
            al_eq(op, sym("fmsub-d")) or
            al_eq(op, sym("scvtf-dx")) or
            al_eq(op, sym("fcsel-d")) or
            al_eq(op, sym("fcvt-ds"))):
            return cons(sym("fpr"), rd)
        elif (al_eq(op, sym("add-r")) or
            al_eq(op, sym("sub-r")) or
            al_eq(op, sym("and-r")) or
            al_eq(op, sym("orr-r")) or
            al_eq(op, sym("eor-r")) or
            al_eq(op, sym("add-i")) or
            al_eq(op, sym("sub-i")) or
            al_eq(op, sym("mov-rr")) or
            al_eq(op, sym("movz")) or
            al_eq(op, sym("movn")) or
            al_eq(op, sym("mul")) or
            al_eq(op, sym("madd")) or
            al_eq(op, sym("msub")) or
            al_eq(op, sym("ubfm")) or
            al_eq(op, sym("sbfm")) or
            al_eq(op, sym("ldur-x")) or
            al_eq(op, sym("ldr-x")) or
            al_eq(op, sym("ldursw")) or
            al_eq(op, sym("ldrsw-rx")) or
            al_eq(op, sym("ldr-rx")) or
            al_eq(op, sym("add-r-lsl")) or
            al_eq(op, sym("add-r-lsr")) or
            al_eq(op, sym("add-r-asr")) or
            al_eq(op, sym("sub-r-lsl")) or
            al_eq(op, sym("sub-r-lsr")) or
            al_eq(op, sym("sub-r-asr")) or
            al_eq(op, sym("and-r-lsl")) or
            al_eq(op, sym("and-r-lsr")) or
            al_eq(op, sym("and-r-asr")) or
            al_eq(op, sym("orr-r-lsl")) or
            al_eq(op, sym("orr-r-lsr")) or
            al_eq(op, sym("orr-r-asr")) or
            al_eq(op, sym("eor-r-lsl")) or
            al_eq(op, sym("eor-r-lsr")) or
            al_eq(op, sym("eor-r-asr"))):
            return cons(sym("gpr"), rd)
        else:
            return None

# Return destination location key `(kind . loc)` (`'mem`, `'gpr`, or `'xmm`) of an x86-64 IR instruction, or nil.
def xa_dws_x64_dst_loc(ins):
    if ((not pairp(ins)) or (not numberp(head(ins))) or (not pairp(tail(ins)))):
        return None
    else:
        op = head(ins)
        a1 = nth(1, ins)
        if ((al_num_eq(op, 3) or
                al_num_eq(op, 96) or
                al_num_eq(op, 115) or
                al_num_eq(op, 136) or
                al_num_eq(op, 142)) and
            numberp(a1) and
            al_num_eq(a1, 5) and
            pairp(tail(tail(ins))) and
            numberp(nth(2, ins))):
            return cons(sym("mem"), nth(2, ins))
        elif (al_num_eq(op, 76) and pairp(tail(tail(ins))) and numberp(nth(2, ins))):
            return cons(sym("gpr"), nth(2, ins))
        elif (not numberp(a1)):
            return None
        elif (al_num_eq(op, 79) or
            al_num_eq(op, 86) or
            al_num_eq(op, 87) or
            al_num_eq(op, 88) or
            al_num_eq(op, 89) or
            al_num_eq(op, 90) or
            al_num_eq(op, 92) or
            al_num_eq(op, 94) or
            al_num_eq(op, 95) or
            al_num_eq(op, 114) or
            al_num_eq(op, 116) or
            al_num_eq(op, 117) or
            al_num_eq(op, 118) or
            al_num_eq(op, 119) or
            al_num_eq(op, 152) or
            al_num_eq(op, 161) or
            al_num_eq(op, 168) or
            al_num_eq(op, 184) or
            al_num_eq(op, 185) or
            al_num_eq(op, 215)):
            return cons(sym("xmm"), a1)
        elif (al_num_eq(op, 1) or
            al_num_eq(op, 2) or
            al_num_eq(op, 4) or
            al_num_eq(op, 11) or
            al_num_eq(op, 12) or
            al_num_eq(op, 14) or
            al_num_eq(op, 15) or
            al_num_eq(op, 16) or
            al_num_eq(op, 23) or
            al_num_eq(op, 24) or
            al_num_eq(op, 25) or
            al_num_eq(op, 26) or
            al_num_eq(op, 27) or
            al_num_eq(op, 31) or
            al_num_eq(op, 32) or
            al_num_eq(op, 33) or
            al_num_eq(op, 34) or
            al_num_eq(op, 35) or
            al_num_eq(op, 36) or
            al_num_eq(op, 37) or
            al_num_eq(op, 38) or
            al_num_eq(op, 56) or
            al_num_eq(op, 61) or
            al_num_eq(op, 62) or
            al_num_eq(op, 77) or
            al_num_eq(op, 80) or
            al_num_eq(op, 93) or
            al_num_eq(op, 120) or
            al_num_eq(op, 135) or
            al_num_eq(op, 141) or
            al_num_eq(op, 145) or
            al_num_eq(op, 148)):
            return cons(sym("gpr"), a1)
        else:
            return None

# Return target-appropriate destination location key for `ins` (`a64` selects AArch64 vs x86-64).
def xa_dws_dst_key(ins, a64):
    if al_truthy(a64):
        return xa_dws_a64_dst_reg(ins)
    else:
        return xa_dws_x64_dst_loc(ins)

# Build `vname -> xloc` map from resolved local records `rlocs` (including slot-7 fallbacks) so fused-def recovery
# only matches instructions writing a variable's actual resolved home (`(mem . off)` / `(gpr . r)` / `(fpr|xmm . r)`).
def xa_dws_vloc_map(rlocs, m):
    if (rlocs is None):
        return m
    else:
        rec = head(rlocs)
        m1 = map_put(m, al_at(rec, 6), al_at(rec, 5))
        fb = (al_at(rec, 7) if (al_len(rec) > 7) else None)
        m2 = (map_put(m1, al_at(fb, 6), al_at(fb, 5)) if vecp(fb) else m1)
        return xa_dws_vloc_map(tail(rlocs), m2)

# Collect missing `(src . vname)` pairs from `dnames` (in `vm`, absent from `last-def`, matching `rk`) onto `acc`.
def xa_dws_a64_miss_dnames(dnames, src, vm, last_def, vloc_m, rk, acc):
    if (dnames is None):
        return acc
    else:
        v = head(dnames)
        return xa_dws_a64_miss_dnames(tail(dnames), src, vm, last_def, vloc_m, rk, (
            cons(cons(src, v), acc)
            if ((v in vm) and (not (v in last_def)) and ((vloc_m is None) or al_equal(vloc_m.get(v), rk)))
            else acc
        ))

# Collect missing `(src . vname)` entries from remaining unmatched `dm` bucket `es` onto `acc`.
def xa_dws_a64_rem_bucket(es, vm, last_def, vloc_m, rk, acc):
    if (es is None):
        return acc
    else:
        info = tail(head(es))
        src = (head(info) if pairp(info) else None)
        ms = (
            xa_dws_a64_miss_dnames(tail(info), src, vm, last_def, vloc_m, rk, None)
            if (pairp(info) and pairp(tail(info)))
            else None
        )
        return xa_dws_a64_rem_bucket(tail(es), vm, last_def, vloc_m, rk, append(ms, acc))

# Index remaining unmatched defining instructions in `rem-dm` by destination key `(kind . loc)`.
def xa_dws_a64_rem_by_reg(ks, rem_dm, vm, last_def, vloc_m, a64, m):
    if (ks is None):
        return m
    else:
        ins = head(ks)
        es = rem_dm.get(ins)
        rk = (xa_dws_dst_key(ins, a64) if pairp(es) else None)
        if (not (rk is None)):
            ms = xa_dws_a64_rem_bucket(es, vm, last_def, vloc_m, rk, None)
            return xa_dws_a64_rem_by_reg(tail(ks), rem_dm, vm, last_def, vloc_m, a64, (m if (ms is None) else map_put(m, rk, append(ms, m.get(rk)))))
        else:
            return xa_dws_a64_rem_by_reg(tail(ks), rem_dm, vm, last_def, vloc_m, a64, m)

# Collect variable names from `(src . vname)` list `ms` whose `src` falls in same file and `[lo-ln, hi-ln]` inclusive.
def xa_dws_a64_pick_in_span(ms, cur_src, next_src, acc):
    if ((ms is None) or (cur_src is None) or (next_src is None)):
        return acc
    else:
        it = head(ms)
        s = head(it)
        cf = xa_dws_src_file(cur_src)
        nf = xa_dws_src_file(next_src)
        cl = xa_dws_src_line(cur_src)
        nl = xa_dws_src_line(next_src)
        ok = (
            al_bool((not (s is None))) and
            (
                al_bool(al_num_eq(cf, nf)) and
                (
                    al_bool(al_num_eq(xa_dws_src_file(s), cf)) and
                    (
                        al_bool((cl <= nl)) and
                        (al_bool((xa_dws_src_line(s) >= cl)) and al_bool((xa_dws_src_line(s) <= nl)))
                    )
                )
            )
        )
        return xa_dws_a64_pick_in_span(tail(ms), cur_src, next_src, (cons(tail(it), acc) if al_truthy(ok) else acc))

# Pick a unique matching variable from `(src . vname)` candidates `ms` using surrounding source locations `cur-src`
# and `next-src`, preferring an exact file+line match, else a unique candidate within `[cur-line, next-line]`.
def xa_dws_a64_pick_miss(ms, cur_src, next_src):
    if (ms is None):
        return None
    elif (tail(ms) is None):
        return tail(head(ms))
    else:
        h1 = xa_dws_a64_pick_by_src(ms, cur_src, None)
        if (pairp(h1) and (tail(h1) is None)):
            return head(h1)
        else:
            h2 = xa_dws_a64_pick_by_src(ms, next_src, None)
            if (pairp(h2) and (tail(h2) is None)):
                return head(h2)
            else:
                h3 = xa_dws_a64_pick_in_span(ms, cur_src, next_src, None)
                if (pairp(h3) and (tail(h3) is None)):
                    return head(h3)
                else:
                    return None

# Collect variable names from `(src . vname)` list `ms` whose `src` matches `want` (same file and line).
def xa_dws_a64_pick_by_src(ms, want, acc):
    if ((ms is None) or (want is None)):
        return acc
    else:
        it = head(ms)
        s = head(it)
        ok = (
            al_bool((not (s is None))) and
            (
                al_bool(al_num_eq(xa_dws_src_file(s), xa_dws_src_file(want))) and
                al_bool(al_num_eq(xa_dws_src_line(s), xa_dws_src_line(want)))
            )
        )
        return xa_dws_a64_pick_by_src(tail(ms), want, (cons(tail(it), acc) if al_truthy(ok) else acc))

# Nearest non-nil statement `src` within the next `k` matched pairs.
def xa_dws_a64_next_src(pairs, k):
    if ((pairs is None) or (k <= 0)):
        return None
    elif (pairp(tail(head(pairs))) and (not (head(tail(head(pairs))) is None))):
        return head(tail(head(pairs)))
    else:
        return xa_dws_a64_next_src(tail(pairs), al_wrap((k - 1)))

# Walk matched `(ins . info)` pairs to recover `last-def` entries for peephole-rewritten/fused defining ops.
def xa_dws_a64_fused_walk(pairs, by_reg, cur_src, seq, a64, last_def):
    if (pairs is None):
        return last_def
    else:
        p = head(pairs)
        ins = head(p)
        info = tail(p)
        cur1 = (head(info) if (pairp(info) and (not (head(info) is None))) else cur_src)
        rk = (xa_dws_dst_key(ins, a64) if (info is None) else None)
        ms = (None if (rk is None) else by_reg.get(rk))
        v = (None if (ms is None) else xa_dws_a64_pick_miss(ms, cur1, xa_dws_a64_next_src(tail(pairs), 4)))
        ld1 = (map_put(last_def, v, seq) if stringp(v) else last_def)
        return xa_dws_a64_fused_walk(tail(pairs), by_reg, cur1, al_wrap((seq + 1)), a64, ld1)

# Recover `last-def` positions for locals whose defining instruction was copy-forwarded or fused by peephole.
def xa_dws_recover_fused(pairs, rem_dm, vm, last_def, rlocs, a64):
    if ((vm is None) or (not mapp(rem_dm)) or al_num_eq(al_len(rem_dm), 0)):
        return last_def
    else:
        vloc_m = (None if (rlocs is None) else xa_dws_vloc_map(rlocs, {}))
        by_reg = xa_dws_a64_rem_by_reg(map_keys(rem_dm), rem_dm, vm, last_def, vloc_m, a64, {})
        if al_num_eq(al_len(by_reg), 0):
            return last_def
        else:
            return xa_dws_a64_fused_walk(pairs, by_reg, None, 0, a64, last_def)

# Recover `last-def` positions for AArch64 locals whose defining instruction was copy-forwarded or fused by peephole.
def xa_dws_a64_recover_fused(pairs, rem_dm, vm, last_def):
    return xa_dws_recover_fused(pairs, rem_dm, vm, last_def, None, True)

# Build `seq -> (list of var-idxs)` map from `last-def` (`vname -> seq`) and `vm` (`vname -> idxs`).
def xa_dws_seq_vars(vnames, vm, last_def, m):
    if (vnames is None):
        return m
    else:
        v = head(vnames)
        s = last_def.get(v)
        return xa_dws_seq_vars(tail(vnames), vm, last_def, (m if (s is None) else map_put(m, s, append(vm.get(v), m.get(s)))))

# Prepend `xdbg_vs_<fl>_<idx>` label instructions for each index in `idxs` onto reversed `acc`.
def xa_dws_emit_vs_lbls(idxs, fl, a64, acc):
    if (idxs is None):
        return acc
    else:
        lbl = xa_dw_join(["xdbg_vs_", fl, "_", number_to_string(head(idxs))])
        return xa_dws_emit_vs_lbls(tail(idxs), fl, a64, cons(([sym("lbl"), lbl] if al_truthy(a64) else [0, lbl]), acc))

# Build a statement or inline-site label name for `src`, updating `inl-ctx`: `(label-name . new-inl-ctx)`.
def xa_dws_mk_stmt_lbl(fl, k, src, inl_ctx):
    chain = xa_dws_src_chain(src)
    if (chain is None):
        return cons(
            xa_dw_join(["xdbg_", fl, "_", number_to_string(k), "_", number_to_string(xa_dws_src_pos(src))]),
            inl_ctx
        )
    else:
        ir = xa_dws_intern_inl(chain, inl_ctx)
        return cons(
            xa_dw_join(
                [
                    "xdbg_",
                    fl,
                    "_",
                    number_to_string(k),
                    "_",
                    number_to_string(xa_dws_src_pos(src)),
                    "_i",
                    number_to_string(head(ir))
                ]
            ),
            tail(ir)
        )

# Walk matched `(ins . info)` pairs, emitting statement/inline labels before instructions and `xdbg_vs_*` labels
# after fall-through defining instructions. Resets inline chain when a real AIR-L instruction has `src = nil`
# or when an unlabeled backend stub (`info = nil`) follows a no-fall-through terminator (`after-nf`).
def xa_dws_emit_labels(pairs, fl, cur, k, seq, sv_m, inl_ctx, a64, after_nf, acc):
    if (pairs is None):
        return cons(reverse(acc), inl_ctx)
    else:
        p = head(pairs)
        ins = head(p)
        info = tail(p)
        is_non = (
            xa_dws_a64_non_ins_p(ins)
            if al_truthy(a64)
            else (al_bool((not pairp(ins))) or al_eq(head(ins), 0))
        )
        src0 = (head(info) if pairp(info) else None)
        cur_ch = xa_dws_src_chain(cur)
        close_inl = (
            (
                (
                    True
                    if (pairp(info) and (src0 is None))
                    else (al_bool((info is None)) if al_truthy(after_nf) else None)
                )
                if pairp(cur_ch)
                else None
            )
            if (not al_truthy(is_non))
            else None
        )
        src = (nth(1, head(cur_ch)) if al_truthy(close_inl) else src0)
        skip_pre = (al_bool((not al_truthy(a64))) and (pairp(ins) and al_eq(head(ins), 150)))
        emit_s = (
            al_bool((not al_truthy(skip_pre))) and
            (al_bool((not (src is None))) and al_bool((not al_equal(src, cur))))
        )
        sr = (xa_dws_mk_stmt_lbl(fl, k, src, inl_ctx) if al_truthy(emit_s) else None)
        acc1 = (
            cons(ins, cons(([sym("lbl"), head(sr)] if al_truthy(a64) else [0, head(sr)]), acc))
            if al_truthy(emit_s)
            else cons(ins, acc)
        )
        inl1 = (tail(sr) if al_truthy(emit_s) else inl_ctx)
        cur1 = (src if al_truthy(emit_s) else cur)
        k1 = (al_wrap((k + 1)) if al_truthy(emit_s) else k)
        nf_p = (xa_dws_nofall_ir_p(ins, a64) if (not al_truthy(is_non)) else None)
        vidxs = (None if ((sv_m is None) or al_truthy(nf_p)) else sv_m.get(seq))
        next_150 = (
            al_bool((not al_truthy(a64))) and
            (
                pairp(tail(pairs)) and
                (pairp(head(head(tail(pairs)))) and al_eq(head(head(head(tail(pairs)))), 150))
            )
        )
        acc2 = (
            xa_dws_emit_vs_lbls(vidxs, fl, a64, acc1)
            if (pairp(vidxs) and (not al_truthy(next_150)))
            else acc1
        )
        return xa_dws_emit_labels(tail(pairs), fl, cur1, k1, al_wrap((seq + 1)), sv_m, inl1, a64, (after_nf if al_truthy(is_non) else nf_p), acc2)

# Final x86-64 IR labeling & `-g` metadata capture for one function: emits statement, inline-site, and local-var
# start labels, stores resolved locals and interned inline chains in `cmod`'s `:dbg`, and resets checkpoints.
def xa_dws_x64_finish_fn(ir, dm, fn_lbl, air_l_fn, loc_map, vmap, fr, skip_cs_p, skip_raw_p, cmod):
    d = xa_cmod_xcmdbg(cmod)
    if ((not vecp(d)) or (dm is None) or (not pairp(ir))):
        return cons(ir, xa_dws_x64_reset(cmod))
    else:
        fl = (fn_lbl if stringp(fn_lbl) else format_sexp(fn_lbl))
        lattr = xa_air_v_get_attr(xa_air_fn_attrs(air_l_fn), "dbg-locals")
        ubm = (None if (lattr is None) else xa_dws_unbox_scan(air_l_fn))
        lr = (
            cons(None, None)
            if (lattr is None)
            else xa_dws_resolve_locals(tail(lattr), loc_map, vmap, fr, xa_air_fn_valtbl(air_l_fn), ubm, None, skip_cs_p, skip_raw_p, 0, None, {})
        )
        rlocs = head(lr)
        vm = tail(lr)
        mr = xa_dws_match_ir_ex(tail(ir), dm, vm, None, 0, None, {})
        ld = xa_dws_recover_fused(nth(0, mr), nth(2, mr), vm, nth(1, mr), rlocs, None)
        sv_m = (None if (vm is None) else xa_dws_seq_vars(map_keys(vm), vm, ld, {}))
        inl0 = (al_at(d, 3) if (al_len(d) > 3) else [1, {}, {}])
        er = xa_dws_emit_labels(nth(0, mr), fl, None, 0, 0, sv_m, inl0, None, None, None)
        flm0 = (al_at(d, 4) if (al_len(d) > 4) else {})
        flm1 = (flm0 if (rlocs is None) else map_put(flm0, fl, rlocs))
        cmod1 = xa_cmod_upd(cmod, _dbg, [al_at(d, 0), al_at(d, 1), None, tail(er), flm1])
        return cons(cons(head(ir), cons([0, xa_dw_join(["xdbg_", fl, "_m"])], head(er))), cmod1)

# Final AArch64 IR labeling & `-g` metadata capture for one function (twin of `xa-dws-x64-finish-fn`).
def xa_dws_a64_finish_fn(ir, dm_cmod, fn_lbl, air_l_fn, loc_map, vmap, fr, skip_cs_p, skip_raw_p, cmod, ev_p):
    d0 = xa_cmod_xcmdbg(dm_cmod)
    dm = (al_at(d0, 2) if (vecp(d0) and mapp(al_at(d0, 2))) else None)
    d = xa_cmod_xcmdbg(cmod)
    if (al_truthy(ev_p) or (not vecp(d)) or (dm is None) or (not pairp(ir))):
        return cons(ir, xa_dws_x64_reset(cmod))
    else:
        fl = (fn_lbl if stringp(fn_lbl) else format_sexp(fn_lbl))
        lattr = xa_air_v_get_attr(xa_air_fn_attrs(air_l_fn), "dbg-locals")
        ubm = (None if (lattr is None) else xa_dws_unbox_scan(air_l_fn))
        lr = (
            cons(None, None)
            if (lattr is None)
            else xa_dws_resolve_locals(tail(lattr), loc_map, vmap, fr, xa_air_fn_valtbl(air_l_fn), ubm, True, skip_cs_p, skip_raw_p, 0, None, {})
        )
        rlocs = head(lr)
        vm = tail(lr)
        mr = xa_dws_match_ir_ex(tail(ir), dm, vm, True, 0, None, {})
        ld = xa_dws_recover_fused(nth(0, mr), nth(2, mr), vm, nth(1, mr), rlocs, True)
        sv_m = (None if (vm is None) else xa_dws_seq_vars(map_keys(vm), vm, ld, {}))
        inl0 = (al_at(d, 3) if (al_len(d) > 3) else [1, {}, {}])
        er = xa_dws_emit_labels(nth(0, mr), fl, None, 0, 0, sv_m, inl0, True, None, None)
        flm0 = (al_at(d, 4) if (al_len(d) > 4) else {})
        flm1 = (flm0 if (rlocs is None) else map_put(flm0, fl, rlocs))
        cmod1 = xa_cmod_upd(cmod, _dbg, [al_at(d, 0), al_at(d, 1), None, tail(er), flm1])
        return cons(cons(head(ir), head(er)), cmod1)

# True for a `-g` statement or marker label instruction.
def xa_dws_dbg_label_p(ins):
    return (
        (
            (
                (xa_dw_prefix_p(head(tail(ins)), "xdbg_") if stringp(head(tail(ins))) else None)
                if pairp(tail(ins))
                else None
            )
            if al_eq(head(ins), 0)
            else None
        )
        if pairp(ins)
        else None
    )

# True when function IR `insts` carries `-g` statement labels (the marker label right after its entry label, which
# may follow an entry align16/align32).
def xa_dws_ir_marked_p(insts):
    if (pairp(insts) and
        pairp(head(insts)) and
        (al_equal(head(insts), [51]) or al_equal(head(insts), [191]))):
        return xa_dws_ir_marked_p(tail(insts))
    else:
        return (
            (xa_dws_dbg_label_p(head(tail(insts))) if pairp(tail(insts)) else None)
            if pairp(insts)
            else None
        )

# True when the first non-`xdbg_*` item in `xs` is label `(0 lbl)`.
def xa_dws_next_is_lbl_p(xs, lbl):
    if (xs is None):
        return None
    elif al_truthy(xa_dws_dbg_label_p(head(xs))):
        return xa_dws_next_is_lbl_p(tail(xs), lbl)
    else:
        return (
            pairp(head(xs)) and
            (al_eq(head(head(xs)), 0) and (pairp(tail(head(xs))) and al_equal(head(tail(head(xs))), lbl)))
        )

# True when `ins` is a fallthrough jump `(7|8 L)` targeting the immediately following label `(0 L)`,
# which `xa-peephole` / `xa-peephole-o2` elides so `-g` labels must anchor to the post-label instruction instead.
def xa_dws_fall_jmp_p(ins, rest):
    return (
        (
            (xa_dws_next_is_lbl_p(rest, head(tail(ins))) if pairp(tail(ins)) else None)
            if (al_eq(head(ins), 7) or al_eq(head(ins), 8))
            else None
        )
        if pairp(ins)
        else None
    )

# Remove the statement labels of `xs`: `(stripped . anchors)`, anchors mapping instruction content to the
# `(object . labels)` entries (program order) of the instructions they preceded.
def xa_dws_split(xs, pend, acc, m):
    if (xs is None):
        return cons(reverse(acc), m)
    elif al_truthy(xa_dws_dbg_label_p(head(xs))):
        return xa_dws_split(tail(xs), cons(head(xs), pend), acc, m)
    elif ((pend is None) or
        (not pairp(head(xs))) or
        al_eq(head(head(xs)), 0) or
        al_truthy(xa_dws_fall_jmp_p(head(xs), tail(xs)))):
        return xa_dws_split(tail(xs), pend, cons(head(xs), acc), m)
    else:
        ins = head(xs)
        return xa_dws_split(tail(xs), None, cons(ins, acc), map_put(m, ins, append(m.get(ins), [cons(ins, reverse(pend))])))

# Put the anchored labels of `m` back before their instruction objects in the peephole output `xs`.
def xa_dws_merge(xs, m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        if ((not pairp(ins)) or al_eq(head(ins), 0)):
            return xa_dws_merge(tail(xs), m, cons(ins, acc))
        else:
            hit = xa_dws_take_eq(m.get(ins), ins, None)
            if (hit is None):
                return xa_dws_merge(tail(xs), m, cons(ins, acc))
            else:
                return xa_dws_merge(tail(xs), map_put(m, ins, tail(hit)), cons(ins, xa_rev_prepend(head(hit), acc)))

# Split leading `(51)`/`(191)` alignment ops off `insts`, returning `(rev-lead . rest)`.
def xa_dws_split_align_prefix(insts, acc):
    if (pairp(insts) and
        pairp(head(insts)) and
        (al_equal(head(insts), [51]) or al_equal(head(insts), [191]))):
        return xa_dws_split_align_prefix(tail(insts), cons(head(insts), acc))
    else:
        return cons(acc, insts)

# The `-O2` (`o2` true) or `-O1` production peephole of marked IR `insts`, statement labels kept in place.
def xa_dws_peep(insts, o2):
    ap = xa_dws_split_align_prefix(insts, None)
    lead = head(ap)
    body = tail(ap)
    sp = xa_dws_split(tail(tail(body)), None, None, {})
    plain = cons(head(body), head(sp))
    res = (xa_peephole_o2(plain) if al_truthy(o2) else xa_peephole(plain))
    out = (
        cons(head(res), cons(head(tail(body)), xa_dws_merge(tail(res), tail(sp), None)))
        if pairp(res)
        else res
    )
    return xa_rev_prepend(lead, out)

# Checkpoint at the end of an AArch64 block's separately lowered instructions: the first instruction fused into the
# terminator when present, else the terminator's own position.
def xa_dws_a64_ckpt_end(insts, n, term, st):
    d = xa_cmod_xcmdbg(nth(2, st))
    if (not vecp(d)):
        return st
    else:
        in_b = al_bool((n < xa_air_v_ninsts(insts)))
        ins = (xa_air_v_inst_at(insts, n) if al_truthy(in_b) else None)
        src = (xa_air_inst_src(ins) if (al_truthy(in_b) and (not (xa_air_inst_src(ins) is None))) else (xa_air_term_src(term) if ((not (term is None)) and (not (xa_air_term_src(term) is None))) else None))
        dns = (xa_dws_dst_names(xa_air_inst_dsts(ins), None) if al_truthy(in_b) else None)
        if ((src is None) and (dns is None)):
            return st
        else:
            return [
                nth(0, st),
                nth(1, st),
                xa_cmod_upd(
                    nth(2, st),
                    _dbg,
                    xa_dws_dbg_with_ckpts(d, cons([nth(0, st), nth(1, st), src, dns], al_at(d, 2)))
                )
            ]

# Store the freshly lowered AArch64 instruction -> position map `dm` in slot 2 of `cmod`'s `:dbg` vector so the
# post-peephole pass can attach `xdbg_*` labels without changing `xa-be-a64-emit-fn-body-ex`'s return shape.
def xa_dws_a64_save_map(cmod, dm):
    d = xa_cmod_xcmdbg(cmod)
    if (not vecp(d)):
        return cmod
    else:
        return xa_cmod_upd(cmod, _dbg, xa_dws_dbg_with_ckpts(d, dm))

# True for an AArch64 IR entry that is a label, alignment directive or inline data word rather than an instruction.
def xa_dws_a64_non_ins_p(ins):
    return (
        True
        if (not pairp(ins))
        else (
            lambda op:
                (
                    al_eq(op, sym("lbl")) or
                    (
                        al_eq(op, sym("align8")) or
                        (
                            al_eq(op, sym("align16")) or
                            (
                                al_eq(op, sym("align32")) or
                                (
                                    al_eq(op, sym("zeros")) or
                                    (
                                        al_eq(op, sym("u64")) or
                                        (al_eq(op, sym("u64-lbl")) or (al_eq(op, sym("bytes")) or al_eq(op, sym("air-mark"))))
                                    )
                                )
                            )
                        )
                    )
                )
        )(head(ins))
    )

# Parse `xdbg_<fn>_<k>_<src>` or `xdbg_<fn>_<k>_<src>_i<id>`: `#(k src inl-id)`, or nil for any other label.
def xa_dws_parse_label(l):
    if ((not (stringp(l) and al_truthy(xa_dw_prefix_p(l, "xdbg_")))) or
        al_truthy(xa_dw_prefix_p(l, "xdbg_vs_"))):
        return None
    else:
        u2 = xa_dws_last_us(l, al_wrap((al_len(l) - 1)))
        has_i = (
            al_bool((u2 > 5)) and
            (
                al_bool((al_wrap((u2 + 2)) < al_len(l))) and
                al_bool(al_num_eq(al_at(l, al_wrap((u2 + 1))), 105))
            )
        )
        inl_id = (xa_dw_digits(l, al_wrap((u2 + 2))) if al_truthy(has_i) else 0)
        end_s = (u2 if al_truthy(has_i) else al_len(l))
        us = (xa_dws_last_us(l, al_wrap((u2 - 1))) if al_truthy(has_i) else u2)
        uk = (xa_dws_last_us(l, al_wrap((us - 1))) if (us > 0) else -1)
        if ((inl_id is None) or (uk < 5)):
            return None
        else:
            k = xa_dw_digits(al_sub(l, al_wrap((uk + 1)), us), 0)
            src = xa_dw_digits(al_sub(l, al_wrap((us + 1)), end_s), 0)
            if ((k is None) or (src is None)):
                return None
            else:
                return [k, src, inl_id]

# Parse `xdbg_vs_<fn>_<idx>`: `(fn . idx)`, or nil for any other label.
def xa_dws_parse_vs_label(l):
    if (not (stringp(l) and al_truthy(xa_dw_prefix_p(l, "xdbg_vs_")))):
        return None
    else:
        u = xa_dws_last_us(l, al_wrap((al_len(l) - 1)))
        if (u <= 8):
            return None
        else:
            idx = xa_dw_digits(l, al_wrap((u + 1)))
            if (idx is None):
                return None
            else:
                return cons(al_sub(l, 8, u), idx)

# Index of the last `_` at or before `i`, or -1.
def xa_dws_last_us(s, i):
    if (i < 0):
        return -1
    elif al_num_eq(al_at(s, i), 95):
        return i
    else:
        return xa_dws_last_us(s, al_wrap((i - 1)))

# Address -> `#(k src inl-id)` map of the `xdbg_*` statement labels of `lbls` in `[lo, hi)`; at one address the
# label with the larger k (the later one, which the following bytes belong to) wins.
def xa_dws_label_map(lbls, tbl, lo, hi, m):
    if (lbls is None):
        return m
    else:
        l = head(lbls)
        ks = xa_dws_parse_label(l)
        a = (None if (ks is None) else xa_dw_lbl_addr(tbl.get(l)))
        old = (m.get(a) if numberp(a) else None)
        return xa_dws_label_map(tail(lbls), tbl, lo, hi, (
            map_put(m, a, ks)
            if (numberp(a) and (a >= lo) and (a < hi) and ((old is None) or (al_at(ks, 0) > al_at(old, 0))))
            else m
        ))

# Ascending `(addr . src)` statement rows from the final label table `tbl`, code range `[lo, hi)`.
def xa_dws_label_rows(tbl, lo, hi):
    m = xa_dws_label_map(map_keys(tbl), tbl, lo, hi, {})
    return xa_dws_rows_of(xa_dwc_isort(map_keys(m)), m, None)

# `(addr . src)` of the ascending addresses `as` from the address -> `#(k src inl-id)` map `m`.
def xa_dws_rows_of(as_, m, acc):
    if (as_ is None):
        return reverse(acc)
    else:
        return xa_dws_rows_of(tail(as_), m, cons(cons(head(as_), al_at(m.get(head(as_)), 1)), acc))

# Collect `fn-lbl -> (idx -> addr)` map from `xdbg_vs_<fn>_<idx>` labels in `tbl` within `[lo, hi)`.
def xa_dws_var_starts(lbls, tbl, lo, hi, m):
    if (lbls is None):
        return m
    else:
        l = head(lbls)
        vs = xa_dws_parse_vs_label(l)
        a = (None if (vs is None) else xa_dw_lbl_addr(tbl.get(l)))
        if (numberp(a) and (a >= lo) and (a < hi)):
            fn = head(vs)
            sub = m.get(fn)
            sub1 = map_put((sub if mapp(sub) else {}), tail(vs), a)
            return xa_dws_var_starts(tail(lbls), tbl, lo, hi, map_put(m, fn, sub1))
        else:
            return xa_dws_var_starts(tail(lbls), tbl, lo, hi, m)

# Build per-function inline span trees from `tbl` and `id->chain` (`inl-map`): returns `fn-start-addr -> tree-list`.
# Each tree node is `#(callee call-file call-line low-pc high-pc children)`.
def xa_dws_inline_spans(tbl, inl_map, ufs, lo, hi):
    if ((inl_map is None) or al_num_eq(al_len(inl_map), 0)):
        return {}
    else:
        m = xa_dws_label_map(map_keys(tbl), tbl, lo, hi, {})
        as_ = xa_dwc_isort(map_keys(m))
        return xa_dws_inl_fns(ufs, as_, m, inl_map, {})

# Build inline span trees for each user function record `fs`, advancing through ascending label addresses `as`.
def xa_dws_inl_fns(fs, as_, m, inl_map, acc):
    if (fs is None):
        return acc
    else:
        f = head(fs)
        flo = al_at(f, 0)
        fhi = al_at(f, 1)
        as1 = xa_dws_skip_below(as_, flo)
        segs = xa_dws_fn_inl_segs(as1, fhi, m, inl_map, None)
        tree = xa_dws_inl_build_level(segs, 0, None)
        return xa_dws_inl_fns(tail(fs), as1, m, inl_map, (acc if (tree is None) else map_put(acc, flo, tree)))

# Skip addresses strictly below `lo`.
def xa_dws_skip_below(as_, lo):
    if (pairp(as_) and (head(as_) < lo)):
        return xa_dws_skip_below(tail(as_), lo)
    else:
        return as_

# Collect `(seg-lo seg-hi chain)` segments inside one function `[flo, fhi)` from ascending label addresses `as`.
def xa_dws_fn_inl_segs(as_, fhi, m, inl_map, acc):
    if ((as_ is None) or (head(as_) >= fhi)):
        return reverse(acc)
    else:
        a = head(as_)
        nxt = (head(tail(as_)) if (pairp(tail(as_)) and (head(tail(as_)) < fhi)) else fhi)
        id = al_at(m.get(a), 2)
        ch = (inl_map.get(id) if (id > 0) else None)
        return xa_dws_fn_inl_segs(tail(as_), fhi, m, inl_map, (cons([a, nxt, ch], acc) if (a < nxt) else acc))

# Build nested inline children at `depth` (capped at depth 8 so nesting always terminates cleanly).
def xa_dws_inl_build_kids(gsegs, depth):
    if (depth >= 8):
        return None
    else:
        return xa_dws_inl_build_level(gsegs, depth, None)

# Group contiguous segments at inline depth `depth` into `#(callee call-file call-line lo hi children)` nodes.
def xa_dws_inl_build_level(segs, depth, acc):
    if (segs is None):
        return reverse(acc)
    else:
        s = head(segs)
        ch = al_at(s, 2)
        frame = xa_dws_nth_or_nil(ch, depth)
        if (frame is None):
            return xa_dws_inl_build_level(tail(segs), depth, acc)
        else:
            grp = xa_dws_take_same_frame(segs, depth, frame, None)
            gsegs = head(grp)
            rest = tail(grp)
            glo = al_at(head(gsegs), 0)
            ghi = al_at(xa_dw_last(gsegs), 1)
            kids = xa_dws_inl_build_kids(gsegs, al_wrap((depth + 1)))
            cpos = nth(1, frame)
            return xa_dws_inl_build_level(rest, depth, (
                cons([head(frame), xa_dws_src_file(cpos), xa_dws_src_line(cpos), glo, ghi, kids], acc)
                if (glo < ghi)
                else acc
            ))

# Element `n` of list `xs`, or nil if out of range.
def xa_dws_nth_or_nil(xs, n):
    if (xs is None):
        return None
    elif al_num_eq(n, 0):
        return head(xs)
    else:
        return xa_dws_nth_or_nil(tail(xs), al_wrap((n - 1)))

# Take leading contiguous segments in `segs` whose frame at `depth` equals `frame`: `(taken . remaining)`.
def xa_dws_take_same_frame(segs, depth, frame, acc):
    if (segs is None):
        return cons(reverse(acc), None)
    else:
        s = head(segs)
        if (al_equal(xa_dws_nth_or_nil(al_at(s, 2), depth), frame) and
            ((acc is None) or al_num_eq(al_at(head(acc), 1), al_at(s, 0)))):
            return xa_dws_take_same_frame(tail(segs), depth, frame, cons(s, acc))
        else:
            return cons(reverse(acc), segs)

