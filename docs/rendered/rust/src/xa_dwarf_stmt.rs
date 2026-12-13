// [Alien pure view (rust) | 125 fns, 0 structs | 2 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Pack a file index and a 1-based line into a source position.
pub fn xa_dws_src(file: Val, line: Val) -> Val {
    al_wrap((al_wrap((file * 16777216)) + line))
}

/// Raw packed position of a plain fixnum `src` or an inlined `#(inl pos chain)` vector.
pub fn xa_dws_src_pos(src: Val) -> Val {
    if numberp(src) {
        src
    } else if (vecp(src) && al_eq(al_at(src, 0), sym("inl"))) {
        al_at(src, 1)
    } else {
        0
    }
}

/// Outermost-to-innermost inline chain `((callee . call-pos) ...)` of `src`, or nil when not inlined.
pub fn xa_dws_src_chain(src: Val) -> Val {
    if (vecp(src) && al_eq(al_at(src, 0), sym("inl"))) {
        al_at(src, 2)
    } else {
        None
    }
}

/// File index of a source position.
pub fn xa_dws_src_file(src: Val) -> Val {
    (xa_dws_src_pos(src) >> 24)
}

/// Line of a source position.
pub fn xa_dws_src_line(src: Val) -> Val {
    (xa_dws_src_pos(src) & 16777215)
}

/// Wrap call-site `call-src` with `callee-name` and per-site `site-id` for AIR-H inlining; skips compiler-internal
/// wrapper names (`__*`) and returns nil when `-g` is off.
pub fn xa_dws_inl_ctx(call_src: Val, callee_name: Val, site_id: Val) -> Val {
    if call_src.is_none() {
        None
    } else if ((!stringp(callee_name)) ||
        al_truthy(&(xa_dw_prefix_p(callee_name, "__air_lam_"))) ||
        al_truthy(&(xa_dw_prefix_p(callee_name, "__")))) {
        call_src
    } else {
        vec![sym("inl-site"), callee_name, call_src, site_id]
    }
}

/// Merge a cloned callee instruction's `inst-src` with `call-src` (nil, plain pos, or `#(inl-site callee orig site)`).
pub fn xa_dws_inl_merge(inst_src: Val, call_src: Val) -> Val {
    if call_src.is_none() {
        inst_src
    } else if (vecp(call_src) && al_eq(al_at(call_src, 0), sym("inl-site"))) {
        let callee = al_at(call_src, 1);
        let orig = al_at(call_src, 2);
        let sid = (if (call_src.len() > 3) { al_at(call_src, 3) } else { 0 });
        let cpos = xa_dws_src_pos(orig);
        let outer = xa_dws_src_chain(orig);
        let ipos = (if inst_src.is_none() { cpos } else { xa_dws_src_pos(inst_src) });
        let __th_1 = (if inst_src.is_none() { None } else { xa_dws_src_chain(inst_src) });
        let __th_2 = cons(vec![callee, cpos, sid], __th_1);
        let __th_3 = append(outer, __th_2);
        vec![sym("inl"), ipos, __th_3]
    } else {
        if inst_src.is_none() {
            call_src
        } else {
            inst_src
        }
    }
}

/// Number of elements of the proper part of a list.
pub fn xa_dws_plen(xs: Val, n: Val) -> Val {
    if pairp(xs) {
        xa_dws_plen(tail(xs), al_wrap((n + 1)))
    } else {
        n
    }
}

/// Bucket key of a list form: `(head-name length signature)`, head-name "" for a non-symbol head, the signature
/// summarizing its first four arguments (symbols by name, numbers, a marker for anything else), so the structurally
/// equal forms the lookup needs share a key while unrelated forms of one shape (a deep `(fx+ (fx+ ...) v)` chain)
/// mostly do not.
pub fn xa_dws_key(form: Val) -> Val {
    vec![
        (if symbolp(head(form)) { symbol_to_string(head(form)) } else { "" }),
        xa_dws_plen(form, 0),
        xa_dws_sig(tail(form), 4, None)
    ]
}

/// Signature string of up to `k` elements of `xs`.
pub fn xa_dws_sig(xs: Val, k: Val, acc: Val) -> Val {
    if ((k <= 0) || (!pairp(xs))) {
        xa_dw_join(reverse(acc))
    } else {
        let x = head(xs);
        xa_dws_sig(tail(xs), al_wrap((k - 1)), cons(
            (if symbolp(x) { concat(symbol_to_string(x), " ") } else { (if numberp(x) { concat(x.to_string(), " ") } else { (if pairp(x) { "( " } else { (if x.is_none() { "n " } else { "? " }) }) }) }),
            acc
        ))
    }
}

/// True when forms `a` and `b` are structurally equal, compared level by level (the atoms of a list before its
/// sublists, so unrelated deep chains differ at once) with an explicit worklist and at most 4096 compared nodes
/// (nil beyond that: such a form keeps the enclosing position). Never recurses on the depth of the forms.
pub fn xa_dws_same_p(a: Val, b: Val) -> Val {
    xa_dws_same_loop(vec![cons(a, b)], 4096)
}

/// Compare the pairs of the worklist `wl` within `budget` nodes.
pub fn xa_dws_same_loop(wl: Val, budget: Val) -> Val {
    if wl.is_none() {
        true
    } else if (budget <= 0) {
        None
    } else {
        let x = head(head(wl));
        let y = tail(head(wl));
        if al_eq(x, y) {
            xa_dws_same_loop(tail(wl), al_wrap((budget - 1)))
        } else if (pairp(x) && pairp(y)) {
            let r = xa_dws_same_level(x, y, tail(wl), al_wrap((budget - 1)));
            if r.is_none() {
                None
            } else {
                xa_dws_same_loop(head(r), tail(r))
            }
        } else if (pairp(x) || pairp(y) || vecp(x) || vecp(y)) {
            None
        } else if (x == y) {
            xa_dws_same_loop(tail(wl), al_wrap((budget - 1)))
        } else {
            None
        }
    }
}

/// Match the elements of lists `x` and `y` one level deep: atoms now, sublist pairs queued onto `wl`. Returns
/// `(worklist . budget)`, or nil on a mismatch (different lengths, an atom against a list, unequal atoms).
pub fn xa_dws_same_level(x: Val, y: Val, wl: Val, budget: Val) -> Val {
    if (budget < 0) {
        None
    } else if (pairp(x) && pairp(y)) {
        let a = head(x);
        let b = head(y);
        if (pairp(a) && pairp(b)) {
            xa_dws_same_level(tail(x), tail(y), cons(cons(a, b), wl), al_wrap((budget - 1)))
        } else if (pairp(a) || pairp(b) || vecp(a) || vecp(b)) {
            if (vecp(a) && vecp(b) && (a == b)) {
                xa_dws_same_level(tail(x), tail(y), wl, al_wrap((budget - 1)))
            } else {
                None
            }
        } else if (al_eq(a, b) || (a == b)) {
            xa_dws_same_level(tail(x), tail(y), wl, al_wrap((budget - 1)))
        } else {
            None
        }
    } else if (pairp(x) || pairp(y)) {
        None
    } else if (al_eq(x, y) || (x == y)) {
        cons(wl, budget)
    } else {
        None
    }
}

/// Line of offset `to` given that offset `from` is on line `line` (counts the newlines in between).
pub fn xa_dws_line_at(s: Val, from: Val, to: Val, line: Val) -> Val {
    let nl = string_find(s, "\n", from);
    if ((nl < 0) || (nl >= to)) {
        line
    } else {
        xa_dws_line_at(s, al_wrap((nl + 1)), to, al_wrap((line + 1)))
    }
}

/// Lowercased name of a symbol, or nil.
pub fn xa_dws_sym_name(x: Val) -> Val {
    if symbolp(x) {
        string_downcase(symbol_to_string(x))
    } else {
        None
    }
}

/// The defined name of a `def`-like form: its plain symbol, or the first symbol of a generic header list.
pub fn xa_dws_def_name(form: Val) -> Val {
    let h = (if pairp(tail(form)) { head(tail(form)) } else { None });
    if symbolp(h) {
        xa_dws_sym_name(h)
    } else if pairp(h) {
        xa_dws_sym_name(head(h))
    } else {
        None
    }
}

/// Context for the elements of list form `form` met in context `ctx`: inside a function (a name string) everything
/// stays in it; at top level, or in a module or impl body (`#(mod pfx)` / `#(impl tr ty)`), a definition opens its
/// function, `module` and `impl` forms open their bodies, and anything else records nothing.
pub fn xa_dws_child_ctx(form: Val, ctx: Val) -> Val {
    let hd = xa_dws_sym_name(head(form));
    if stringp(ctx) {
        ctx
    } else if hd.is_none() {
        None
    } else if al_truthy(&(xa_dw_def_head_p(hd))) {
        let nm = xa_dws_def_name(form);
        if nm.is_none() {
            None
        } else if ctx.is_none() {
            nm
        } else if al_eq(al_at(ctx, 0), sym("mod")) {
            concat(al_at(ctx, 1), nm)
        } else {
            xa_tr_impl_name(al_at(ctx, 1), al_at(ctx, 2), nm)
        }
    } else if ((hd == "module") && ctx.is_none()) {
        let m = xa_dws_def_name(form);
        if m.is_none() {
            None
        } else {
            vec![sym("mod"), concat(m, "/")]
        }
    } else if ((hd == "impl") &&
        pairp(tail(form)) &&
        pairp(head(tail(form))) &&
        pairp(tail(head(tail(form))))) {
        let tr = xa_dws_sym_name(head(head(tail(form))));
        let ty = xa_dws_sym_name(head(tail(head(tail(form)))));
        if (al_truthy(&(tr)) && al_truthy(&(ty))) {
            vec![sym("impl"), tr, ty]
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `form` is the reader's expansion of the quote prefix at `q` (`'x`, backquote, `,x`, `,@x`).
pub fn xa_dws_quote_p(form: Val, c: Val) -> Val {
    let hd = xa_dws_sym_name(head(form));
    (
        pairp(tail(form)) &&
        (
            tail(tail(form)).is_none() &&
            (
                ((c == 39) && (hd == "quote")) ||
                (
                    ((c == 96) && (hd == "quasiquote")) ||
                    ((c == 44) && ((hd == "unquote") || (hd == "unquote-splicing")))
                )
            )
        )
    )
}

/// Visit datum `form` of context `ctx` whose text starts at or after `p` (`stk` the open frames, `lp`/`ln` the last
/// offset whose line is known, `acc` the reversed records `(owner form src)`, a def's own record having form nil).
/// Returns `#(end lp ln acc)` once the frames close, or nil when the text and the forms disagree.
pub fn xa_dws_visit(form: Val, ctx: Val, s: Val, n: Val, fi: Val, p: Val, stk: Val, lp: Val, ln: Val, acc: Val) -> Val {
    let q = xa_dw_skip_ws(s, p, n);
    if (q >= n) {
        None
    } else {
        let c = al_at(s, q);
        if (!pairp(form)) {
            xa_dws_step(s, n, fi, xa_dw_skip_datum(s, q, n, 0), stk, lp, ln, acc)
        } else if (c == 40) {
            let ln2 = xa_dws_line_at(s, lp, q, ln);
            let src = xa_dws_src(fi, ln2);
            let cctx = xa_dws_child_ctx(form, ctx);
            let acc1 = (if stringp(ctx) { cons(vec![ctx, form, src], acc) } else { acc });
            let acc2 = (if (stringp(cctx) && (!stringp(ctx))) { cons(vec![cctx, None, src], acc1) } else { acc1 });
            xa_dws_step(s, n, fi, al_wrap((q + 1)), cons(vec![0, form, cctx], stk), q, ln2, acc2)
        } else if al_truthy(&(xa_dws_quote_p(form, c))) {
            let ln2 = xa_dws_line_at(s, lp, q, ln);
            let acc1 = (if stringp(ctx) { cons(vec![ctx, form, xa_dws_src(fi, ln2)], acc) } else { acc });
            let w = if ((c == 44) && (al_wrap((q + 1)) < n) && (al_at(s, al_wrap((q + 1))) == 64)) {
                2
            } else {
                1
            };
            xa_dws_visit(head(tail(form)), ctx, s, n, fi, al_wrap((q + w)), cons(vec![1, None, ctx], stk), q, ln2, acc1)
        } else {
            None
        }
    }
}

/// Continue the walk after a datum ends at `p`: the next element of the innermost open list, its closing
/// parenthesis, the dotted tail before it, or the end of a quote wrapper. A bare `.` is checked first: the reader
/// folds `(a . nil)` into `(a)`, `(a . (b c))` into `(a b c)` and `(a . ,x)` into `(a unquote x)`, so the datum after
/// the dot is the whole remaining list (or atom), whatever shape it now has.
pub fn xa_dws_step(s: Val, n: Val, fi: Val, p: Val, stk: Val, lp: Val, ln: Val, acc: Val) -> Val {
    if stk.is_none() {
        vec![p, lp, ln, acc]
    } else {
        let fr = head(stk);
        if (al_at(fr, 0) == 1) {
            xa_dws_step(s, n, fi, p, tail(stk), lp, ln, acc)
        } else {
            let rest = al_at(fr, 1);
            let q = xa_dw_skip_ws(s, p, n);
            if (q >= n) {
                None
            } else if al_truthy(&(xa_dws_bare_dot_p(s, q, n))) {
                xa_dws_visit(rest, al_at(fr, 2), s, n, fi, al_wrap((q + 1)), cons(vec![0, None, al_at(fr, 2)], tail(stk)), lp, ln, acc)
            } else if pairp(rest) {
                xa_dws_visit(head(rest), al_at(fr, 2), s, n, fi, p, cons(vec![0, tail(rest), al_at(fr, 2)], tail(stk)), lp, ln, acc)
            } else if rest.is_none() {
                if (al_at(s, q) == 41) {
                    xa_dws_step(s, n, fi, al_wrap((q + 1)), tail(stk), lp, ln, acc)
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// True when the token at `q` is a bare `.` (the dotted-pair marker): a dot followed by a delimiter or the end.
pub fn xa_dws_bare_dot_p(s: Val, q: Val, n: Val) -> Val {
    if (al_at(s, q) == 46) {
        if (al_wrap((q + 1)) >= n) {
            true
        } else {
            {
                let c = al_at(s, al_wrap((q + 1)));
                (
                    (c <= 32) ||
                    (
                        (c == 40) ||
                        ((c == 41) || ((c == 34) || ((c == 59) || ((c == 39) || ((c == 96) || (c == 44))))))
                    )
                )
            }
        }
    } else {
        None
    }
}

/// Walk the top-level forms of one source text from offset `p`; the reversed records. A top-level form the walk
/// cannot follow keeps no records of its own and the text is skipped one datum ahead, so the other forms keep theirs.
pub fn xa_dws_walk_top(forms: Val, s: Val, n: Val, fi: Val, p: Val, lp: Val, ln: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let r = xa_dws_visit(head(forms), None, s, n, fi, p, None, lp, ln, acc);
        if r.is_none() {
            let q = xa_dw_skip_ws(s, p, n);
            if (q >= n) {
                acc
            } else {
                xa_dws_walk_top(tail(forms), s, n, fi, xa_dw_skip_datum(s, q, n, 0), lp, ln, acc)
            }
        } else {
            xa_dws_walk_top(tail(forms), s, n, fi, al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))
        }
    }
}

/// Position records of source text `s` (file index `fi`): reversed `(owner form src)`, nil when unreadable.
pub fn xa_dws_source_recs(s: Val, fi: Val) -> Val {
    let n = s.len();
    let start = if ((n >= 2) && al_truthy(&(string_eq_at(s, 0, "#!")))) {
        xa_std_tok_comment(s, 2, n)
    } else {
        0
    };
    let pr = xa_std_parse_lisp_try(s);
    if (!(al_eq(pr[0], sym("ok")))) {
        None
    } else {
        xa_dws_walk_top(pr[1], s, n, fi, start, 0, 1, None)
    }
}

/// Add the records `recs` (latest first) to the tables `tb`: a def record sets the function's def position (the
/// earliest record wins, i.e. the later definition, as the compiler keeps it), a form record joins its bucket.
pub fn xa_dws_add_recs(recs: Val, tb: Val) -> Val {
    if recs.is_none() {
        tb
    } else {
        let r = head(recs);
        let owner = head(r);
        let form = head(tail(r));
        let src = nth(2, r);
        let cur = tb.get(owner);
        let dsrc = (if cur.is_none() { None } else { al_at(cur, 0) });
        let km = (if cur.is_none() { HashMap::new() } else { al_at(cur, 1) });
        xa_dws_add_recs(tail(recs), map_put(tb, owner, if form.is_none() {
            vec![(if dsrc.is_none() { src } else { dsrc }), km]
        } else {
            {
                let k = xa_dws_key(form);
                vec![dsrc, map_put(km, k, cons(cons(form, src), km.get(k)))]
            }
        }))
    }
}

/// Read every program source of `paths` (file indices from 1) into the function -> `#(def-src keymap)` tables.
// !caps: (!fs-ro !try)
pub fn xa_dws_tables(paths: Val, fi: Val, tb: Val) -> Val {
    if paths.is_none() {
        tb
    } else {
        let r = xa_try(
            (|| {
                read_file(head(paths))
            })
        );
        let txt = (if (al_eq(al_at(r, 0), sym("ok")) && stringp(al_at(r, 1))) { al_at(r, 1) } else { None });
        xa_dws_tables(tail(paths), al_wrap((fi + 1)), (if txt.is_none() { tb } else { xa_dws_add_recs(xa_dws_source_recs(txt, fi), tb) }))
    }
}

/// The `-g` debug context stored on the compiler module: `#(xa-dwarf tables checkpoints inl-ctx fn-locals)` for `paths`.
// !caps: (!fs-ro !try)
pub fn xa_dws_ctx(paths: Val) -> Val {
    vec![
        sym("xa-dwarf"),
        xa_dws_tables(paths, 1, HashMap::new()),
        None,
        vec![1, HashMap::new(), HashMap::new()],
        HashMap::new()
    ]
}

/// Rebuild the 5-slot `:dbg` vector preserving slots 3 (`inl-ctx`) and 4 (`fn-locals`) when present.
pub fn xa_dws_dbg_with_ckpts(d: Val, ckpts: Val) -> Val {
    vec![
        al_at(d, 0),
        al_at(d, 1),
        ckpts,
        (if (d.len() > 3) { al_at(d, 3) } else { vec![1, HashMap::new(), HashMap::new()] }),
        (if (d.len() > 4) { al_at(d, 4) } else { HashMap::new() })
    ]
}

/// Initialize a worker chunk's `:dbg` vector with a disjoint `inl-ctx` id range starting at `base-id + 1`.
pub fn xa_dws_dbg_worker(d: Val, base_id: Val) -> Val {
    if (!vecp(d)) {
        d
    } else {
        vec![
            al_at(d, 0),
            al_at(d, 1),
            None,
            vec![al_wrap((base_id + 1)), HashMap::new(), HashMap::new()],
            HashMap::new()
        ]
    }
}

/// Copy all key/value pairs from map `src` into map `dst`.
pub fn xa_dws_merge_map_loop(ks: Val, src: Val, dst: Val) -> Val {
    if ks.is_none() {
        dst
    } else {
        xa_dws_merge_map_loop(tail(ks), src, map_put(dst, head(ks), src.get(head(ks))))
    }
}

/// Merge map `src` into map `dst` (nil-safe).
pub fn xa_dws_merge_map(src: Val, dst: Val) -> Val {
    if ((!mapp(src)) || (src.len() == 0)) {
        if mapp(dst) {
            dst
        } else {
            HashMap::new()
        }
    } else {
        xa_dws_merge_map_loop(map_keys(src), src, (if mapp(dst) { dst } else { HashMap::new() }))
    }
}

/// True when `d` is a genuine `'xa-dwarf` `:dbg` metadata vector.
pub fn xa_dws_dbg_vec_p(d: Val) -> Val {
    (vecp(d) && ((d.len() > 0) && al_eq(al_at(d, 0), sym("xa-dwarf"))))
}

/// Merge worker `:dbg` vector `d2` (slots 3 `id->chain` and 4 `fn-locals`) into master `:dbg` vector `d1`.
pub fn xa_dws_merge_dbg(d1: Val, d2: Val) -> Val {
    if ((!al_truthy(&(xa_dws_dbg_vec_p(d1)))) || (!al_truthy(&(xa_dws_dbg_vec_p(d2))))) {
        d1
    } else {
        let ic1 = (if (d1.len() > 3) { al_at(d1, 3) } else { vec![1, HashMap::new(), HashMap::new()] });
        let ic2 = (if (d2.len() > 3) { al_at(d2, 3) } else { None });
        let icm = if vecp(ic2) {
            vec![
                (if (al_at(ic2, 0) > al_at(ic1, 0)) { al_at(ic2, 0) } else { al_at(ic1, 0) }),
                xa_dws_merge_map(al_at(ic2, 1), al_at(ic1, 1)),
                xa_dws_merge_map(al_at(ic2, 2), al_at(ic1, 2))
            ]
        } else {
            ic1
        };
        let fl1 = (if (d1.len() > 4) { al_at(d1, 4) } else { HashMap::new() });
        let fl2 = (if (d2.len() > 4) { al_at(d2, 4) } else { None });
        vec![al_at(d1, 0), al_at(d1, 1), al_at(d1, 2), icm, xa_dws_merge_map(fl2, fl1)]
    }
}

/// Merge worker `cmod`'s `:dbg` into master `mod` (no-op when `-g` is off).
pub fn xa_dws_merge_dbg_cm(mod_: Val, cm: Val) -> Val {
    let d1 = xa_cmod_xcmdbg(mod_);
    let d2 = xa_cmod_xcmdbg(cm);
    if ((!al_truthy(&(xa_dws_dbg_vec_p(d1)))) || (!al_truthy(&(xa_dws_dbg_vec_p(d2))))) {
        mod_
    } else {
        xa_cmod_upd(mod_, _dbg, xa_dws_merge_dbg(d1, d2))
    }
}

/// Merge element `idx` (worker `:dbg`) of chunk result `cres` into master `mod` (no-op when `-g` is off).
pub fn xa_dws_merge_dbg_cmod(mod_: Val, cres: Val, idx: Val) -> Val {
    if ((!al_truthy(&(xa_dws_dbg_vec_p(xa_cmod_xcmdbg(mod_))))) || (xa_list_len(cres) <= idx)) {
        mod_
    } else {
        let d2 = nth(idx, cres);
        if (!al_truthy(&(xa_dws_dbg_vec_p(d2)))) {
            mod_
        } else {
            xa_cmod_upd(mod_, _dbg, xa_dws_merge_dbg(xa_cmod_xcmdbg(mod_), d2))
        }
    }
}

/// Intern an inline chain `chain` in `inl-ctx` (`#(next-id id->chain chain->id)`), returning `(id . new-inl-ctx)`.
pub fn xa_dws_intern_inl(chain: Val, inl_ctx: Val) -> Val {
    let hit = (al_at(inl_ctx, 2)).get(chain);
    if (!hit.is_none()) {
        cons(hit, inl_ctx)
    } else {
        let id = al_at(inl_ctx, 0);
        cons(
            id,
            vec![
                al_wrap((id + 1)),
                map_put(al_at(inl_ctx, 1), id, chain),
                map_put(al_at(inl_ctx, 2), chain, id)
            ]
        )
    }
}

/// True when lexical binding name `nm` is a user-authored local variable (not a compiler-generated temp or gensym).
pub fn xa_dws_l_user_local_p(nm: Val) -> Val {
    (
        stringp(nm) &&
        (
            (nm.len() > 0) &&
            (
                (!(nm == "_")) &&
                (
                    (!(al_truthy(&(xa_dw_prefix_p(nm, "__"))))) &&
                    (
                        (!(al_truthy(&(xa_dw_prefix_p(nm, "_xa_"))))) &&
                        (
                            (!(al_truthy(&(xa_dw_prefix_p(nm, "tcd_"))))) &&
                            ((string_find(nm, "#", 0) < 0) && (string_find(nm, "@", 0) < 0))
                        )
                    )
                )
            )
        )
    )
}

/// Record a named `let`/`let*`/`mv-let` binding on the lowering state's `-g` debug slot (no-op without `-g`),
/// using the just-finished binding initializer's line when available.
pub fn xa_dws_l_record_local(st: Val, nm: Val, ssa_var: Val) -> Val {
    let d = xa_air_l_st_dbg(st);
    if (d.is_none() || (!stringp(ssa_var)) || (!al_truthy(&(xa_dws_l_user_local_p(nm))))) {
        st
    } else {
        let locs = (if (d.len() > 2) { al_at(d, 2) } else { None });
        let dsrc = (if ((d.len() > 3) && numberp(al_at(d, 3))) { al_at(d, 3) } else { al_at(d, 0) });
        xa_air_l_st_set_dbg(
            st,
            vec![al_at(d, 0), al_at(d, 1), cons(vec![nm, dsrc, ssa_var, "val"], locs), None]
        )
    }
}

/// Remap `"dbg-locals"` SSA names through H2L's `f64map` so unboxed `f64` locals track their `f64` vreg.
pub fn xa_dws_h2l_remap_locs(locs: Val, f64map: Val, acc: Val) -> Val {
    if locs.is_none() {
        reverse(acc)
    } else {
        let it = head(locs);
        let v = al_at(it, 2);
        let hit = f64map.get(v);
        xa_dws_h2l_remap_locs(tail(locs), f64map, cons((if stringp(hit) { vec![al_at(it, 0), al_at(it, 1), hit, "f64"] } else { it }), acc))
    }
}

/// Update the `"dbg-locals"` attribute in `attrs` using H2L's `f64map` (O(1) no-op when `-g` is off or `f64map` empty).
pub fn xa_dws_h2l_remap_attrs(attrs: Val, f64map: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else {
        let a = head(attrs);
        if (pairp(a) && (head(a) == "dbg-locals") && pairp(tail(a))) {
            xa_dws_h2l_remap_attrs(tail(attrs), f64map, cons(vec!["dbg-locals", xa_dws_h2l_remap_locs(head(tail(a)), f64map, None)], acc))
        } else {
            xa_dws_h2l_remap_attrs(tail(attrs), f64map, cons(a, acc))
        }
    }
}

/// Remap `"dbg-locals"` function attribute entries when `f64map` is non-empty (no-op without `-g`).
pub fn xa_dws_h2l_remap_locals(attrs: Val, f64map: Val) -> Val {
    if (attrs.is_none() ||
        (!mapp(f64map)) ||
        (f64map.len() == 0) ||
        (xa_air_v_get_attr(attrs, "dbg-locals")).is_none()) {
        attrs
    } else {
        xa_dws_h2l_remap_attrs(attrs, f64map, None)
    }
}

/// Deduplicate recorded `(name, ssa-var)` local entries in program order, keeping the first declaration per pair.
pub fn xa_dws_l_dedup_locals(xs: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let it = head(xs);
        let k = cons(al_at(it, 0), al_at(it, 2));
        if seen.contains_key(k) {
            xa_dws_l_dedup_locals(tail(xs), seen, acc)
        } else {
            xa_dws_l_dedup_locals(tail(xs), map_put(seen, k, true), cons(it, acc))
        }
    }
}

/// Attach recorded `-g` local bindings as a `"dbg-locals"` function attribute when present (unchanged without `-g`).
pub fn xa_dws_l_attach_locals(st: Val, attrs: Val) -> Val {
    let d = xa_air_l_st_dbg(st);
    if (d.is_none() || (d.len() <= 2) || (al_at(d, 2)).is_none()) {
        attrs
    } else {
        cons(vec!["dbg-locals", xa_dws_l_dedup_locals(reverse(al_at(d, 2)), HashMap::new(), None)], attrs)
    }
}

/// Debug info of definition `fname` under `-g`: its own table, else that of its source owner (lambda owner or generic
/// function of a trait specialization); nil without `-g` or when the function has no table.
pub fn xa_dws_def_info(fname: Val, cmod: Val) -> Val {
    let d = xa_cmod_xcmdbg(cmod);
    if (!vecp(d)) {
        None
    } else {
        let hit = (al_at(d, 1)).get(fname);
        if hit.is_none() {
            (al_at(d, 1)).get(xa_dw_line_key(fname))
        } else {
            hit
        }
    }
}

/// Definition record `def` with field 13 set to the `-g` debug info of `fname` (unchanged when there is none).
pub fn xa_dws_def_with_info(def: Val, fname: Val, cmod: Val) -> Val {
    let info = xa_dws_def_info(fname, cmod);
    if (info.is_none() || (al_at(info, 0)).is_none()) {
        def
    } else {
        append(def, vec![info])
    }
}

/// Rebuilt definition record `nd` with the debug field 13 of the original record `d` carried over (fields up to 12
/// padded with nil), for the passes that keep only the first fields.
pub fn xa_dws_def_keep(d: Val, nd: Val) -> Val {
    if (xa_list_len(d) > 13) {
        xa_dws_pad13(nd, 0, nth(13, d), None)
    } else {
        nd
    }
}

/// The first 13 fields of `xs` (nil-padded) followed by `info`.
pub fn xa_dws_pad13(xs: Val, i: Val, info: Val, acc: Val) -> Val {
    if (i >= 13) {
        reverse(cons(info, acc))
    } else {
        xa_dws_pad13((if pairp(xs) { tail(xs) } else { None }), al_wrap((i + 1)), info, cons((if pairp(xs) { head(xs) } else { None }), acc))
    }
}

/// Best candidate position of `form` among `cs`: the nearest at or after the current position `cur`, else the
/// nearest before it; nil when no candidate is structurally equal.
pub fn xa_dws_pick(cs: Val, form: Val, cur: Val, after: Val, before: Val) -> Val {
    if cs.is_none() {
        if after.is_none() {
            before
        } else {
            after
        }
    } else {
        let c = head(cs);
        if (!(al_truthy(&(xa_dws_same_p(head(c), form))))) {
            xa_dws_pick(tail(cs), form, cur, after, before)
        } else {
            let s = tail(c);
            if (s >= cur) {
                xa_dws_pick(tail(cs), form, cur, (if (after.is_none() || (s < after)) { s } else { after }), before)
            } else {
                xa_dws_pick(tail(cs), form, cur, after, (if (before.is_none() || (s > before)) { s } else { before }))
            }
        }
    }
}

/// Source position of list form `form` for the debug slot `d`, or nil when it has no different known line.
pub fn xa_dws_l_src(form: Val, d: Val) -> Val {
    let cs = (al_at(d, 1)).get(xa_dws_key(form));
    let s = (if cs.is_none() { None } else { xa_dws_pick(cs, form, al_at(d, 0), None, None) });
    if (s.is_none() || (s == al_at(d, 0))) {
        None
    } else {
        s
    }
}

/// `-g` twin of the list arm of `xa-air-l-eval`: lower `expr` at its own line when it has one.
pub fn xa_dws_l_eval_call(expr: Val, env: Val, in_tail: Val, want_mv: Val, kstk: Val, st: Val) -> Val {
    let d = xa_air_l_st_dbg(st);
    let s = xa_dws_l_src(expr, d);
    if s.is_none() {
        xa_air_l_eval_call(expr, env, in_tail, want_mv, kstk, st)
    } else {
        xa_air_l_eval_call(
            expr,
            env,
            in_tail,
            want_mv,
            cons(vec![sym("dbg-src"), al_at(d, 0)], kstk),
            xa_air_l_st_set_dbg(
                st,
                vec![s, al_at(d, 1), (if (d.len() > 2) { al_at(d, 2) } else { None }), None]
            )
        )
    }
}

/// `-g` twin of `xa-air-l-eval-cond`: lower a branch condition at its own line when it has one.
pub fn xa_dws_l_eval_cond(test: Val, env: Val, true_blk: Val, false_blk: Val, allow_t: Val, allow_f: Val, kstk: Val, st: Val) -> Val {
    let d = xa_air_l_st_dbg(st);
    let s = (if pairp(test) { xa_dws_l_src(test, d) } else { None });
    if s.is_none() {
        xa_air_l_eval_cond_at(test, env, true_blk, false_blk, allow_t, allow_f, kstk, st)
    } else {
        xa_air_l_eval_cond_at(
            test,
            env,
            true_blk,
            false_blk,
            allow_t,
            allow_f,
            cons(vec![sym("dbg-src"), al_at(d, 0)], kstk),
            xa_air_l_st_set_dbg(
                st,
                vec![s, al_at(d, 1), (if (d.len() > 2) { al_at(d, 2) } else { None }), None]
            )
        )
    }
}

/// Restore the current source position `src` saved by a `dbg-src` frame, remembering the popped child line in slot 3.
pub fn xa_dws_l_restore(st: Val, src: Val) -> Val {
    let d = xa_air_l_st_dbg(st);
    if d.is_none() {
        st
    } else {
        xa_air_l_st_set_dbg(
            st,
            vec![src, al_at(d, 1), (if (d.len() > 2) { al_at(d, 2) } else { None }), al_at(d, 0)]
        )
    }
}

/// Instruction `ins` stamped with the current position of debug slot `d` when it has no `src` yet.
pub fn xa_dws_l_stamp(ins: Val, d: Val) -> Val {
    let is_inst = if vecp(ins) {
        al_eq(ins[0], sym("air-inst"))
    } else {
        (pairp(ins) && al_eq(head(ins), sym("air-inst")))
    };
    if ((!al_truthy(&(is_inst))) || (al_at(d, 0)).is_none() || (!xa_air_inst_src(ins).is_none())) {
        ins
    } else {
        xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            xa_air_inst_op(ins),
            xa_air_inst_args(ins),
            xa_air_inst_facts(ins),
            al_at(d, 0),
            xa_air_inst_attrs(ins)
        )
    }
}

/// Terminator `term` stamped with the current position of debug slot `d` when it has no `src` yet.
pub fn xa_dws_l_stamp_term(term: Val, d: Val) -> Val {
    let is_term = if vecp(term) {
        al_eq(term[0], sym("air-term"))
    } else {
        (pairp(term) && al_eq(head(term), sym("air-term")))
    };
    if ((!al_truthy(&(is_term))) || (al_at(d, 0)).is_none() || (!xa_air_term_src(term).is_none())) {
        term
    } else {
        xa_air_mk_term(xa_air_term_op(term), xa_air_term_args(term), al_at(d, 0), xa_air_term_attrs(term))
    }
}

/// Compiler module `cmod` with an empty checkpoint list (unchanged when `-g` is off or the list is empty).
pub fn xa_dws_x64_reset(cmod: Val) -> Val {
    let d = xa_cmod_xcmdbg(cmod);
    if ((!vecp(d)) || (al_at(d, 2)).is_none()) {
        cmod
    } else {
        xa_cmod_upd(cmod, _dbg, xa_dws_dbg_with_ckpts(d, None))
    }
}

/// Destination vreg names of an AIR-L instruction's `dsts` list.
pub fn xa_dws_dst_names(dsts: Val, acc: Val) -> Val {
    if dsts.is_none() {
        reverse(acc)
    } else {
        let nm = xa_air_v_dst_name(head(dsts));
        xa_dws_dst_names(tail(dsts), (if stringp(nm) { cons(nm, acc) } else { acc }))
    }
}

/// Codegen state `st` with a checkpoint for AIR-L instruction `i` of `insts` (unchanged without `-g`).
pub fn xa_dws_x64_ckpt_at(insts: Val, i: Val, st: Val) -> Val {
    let d = xa_cmod_xcmdbg(nth(2, st));
    if (!vecp(d)) {
        st
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let src = xa_air_inst_src(ins);
        let dns = xa_dws_dst_names(xa_air_inst_dsts(ins), None);
        if (src.is_none() && dns.is_none()) {
            st
        } else {
            vec![
                nth(0, st),
                nth(1, st),
                xa_cmod_upd(
                    nth(2, st),
                    _dbg,
                    xa_dws_dbg_with_ckpts(d, cons(vec![nth(0, st), nth(1, st), src, dns], al_at(d, 2)))
                )
            ]
        }
    }
}

/// Checkpoint at the end of a block's separately lowered instructions: the first instruction fused into the
/// terminator, when there is one.
pub fn xa_dws_x64_ckpt_end(insts: Val, n: Val, st: Val) -> Val {
    if ((!(vecp(xa_cmod_xcmdbg(nth(2, st))))) || (n >= xa_air_v_ninsts(insts))) {
        st
    } else {
        xa_dws_x64_ckpt_at(insts, n, st)
    }
}

/// `(instruction . (src . dst-names))` pairs of the reversed IR list `pos`, split by the checkpoints `ks` (latest
/// first) whose list `w` (0 hot, 1 cold) marks where each one began; prepended to `acc` in program order.
/// Cold slow-path stubs (`w = 1`) keep `src` for lines/inlines but drop `dst-names` so they never hijack hot local defs.
pub fn xa_dws_x64_assign(pos: Val, ks: Val, w: Val, acc: Val) -> Val {
    if (ks.is_none() || (!pairp(pos))) {
        acc
    } else if al_eq(pos, nth(w, head(ks))) {
        xa_dws_x64_assign(pos, tail(ks), w, acc)
    } else {
        xa_dws_x64_assign(tail(pos), ks, w, cons(cons(head(pos), cons(nth(2, head(ks)), (if (w == 0) { nth(3, head(ks)) } else { None }))), acc))
    }
}

/// Bucket the `(instruction . info)` pairs `rev` (reverse program order) by instruction content.
pub fn xa_dws_x64_bucket(rev: Val, m: Val) -> Val {
    if rev.is_none() {
        m
    } else {
        let ins = head(head(rev));
        xa_dws_x64_bucket(tail(rev), map_put(m, ins, cons(head(rev), m.get(ins))))
    }
}

/// The content -> `(object . (src . dst-names))` map of one function's freshly lowered IR `st3`, or nil without `-g`.
pub fn xa_dws_x64_map(st3: Val) -> Val {
    let d = xa_cmod_xcmdbg(nth(2, st3));
    if ((!vecp(d)) || (al_at(d, 2)).is_none()) {
        None
    } else {
        let hot = xa_dws_x64_assign(nth(0, st3), al_at(d, 2), 0, None);
        let cold = xa_dws_x64_assign(nth(1, st3), al_at(d, 2), 1, None);
        xa_dws_x64_bucket(reverse(append(hot, cold)), HashMap::new())
    }
}

/// Remove the entry for object `ins` from bucket `es`: `(info . remaining)`, or nil when absent.
pub fn xa_dws_take_eq(es: Val, ins: Val, pre: Val) -> Val {
    if es.is_none() {
        None
    } else if al_eq(head(head(es)), ins) {
        cons(tail(head(es)), xa_rev_prepend(pre, tail(es)))
    } else {
        xa_dws_take_eq(tail(es), ins, cons(head(es), pre))
    }
}

/// True when GPR id `r` is callee-saved on `a64` (x19..x25, x28) or x86-64 (rbx=3, r14=14, r15=15).
pub fn xa_dws_cs_gpr_p(r: Val, a64: Val) -> Val {
    if al_truthy(&(a64)) {
        (((r >= 19) && (r <= 25)) || (r == 28))
    } else {
        ((r == 3) || ((r == 14) || (r == 15)))
    }
}

/// True when final backend IR instruction `ins` does not fall through (jump, branch-reg, return, trap).
pub fn xa_dws_nofall_ir_p(ins: Val, a64: Val) -> Val {
    if (!pairp(ins)) {
        None
    } else {
        let op = head(ins);
        if al_truthy(&(a64)) {
            (
                al_eq(op, sym("b")) ||
                (
                    al_eq(op, sym("b-far")) ||
                    (
                        al_eq(op, sym("br")) ||
                        (al_eq(op, sym("ret")) || (al_eq(op, sym("brk")) || al_eq(op, sym("udf"))))
                    )
                )
            )
        } else {
            (numberp(op) && ((op == 7) || ((op == 8) || ((op == 21) || ((op == 60) || (op == 115))))))
        }
    }
}

/// Scan one AIR-L block's instructions for `f64` boxing (`l.store f64` + `l.tag 5`), `i64` fixnum tagging
/// (`l.shl 3` + `l.fix.word`), and tagged-fixnum `l.fix.word` aliases, recording `boxed-var -> (var ty primary-p)` in `ubm`.
pub fn xa_dws_unbox_scan_insts(insts: Val, i: Val, n: Val, f64p: Val, shl3: Val, ubm: Val) -> Val {
    if (i >= n) {
        vec![f64p, shl3, ubm]
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let d0 = (if pairp(dsts) { xa_air_v_dst_name(head(dsts)) } else { None });
        if ((op == "l.store") &&
            (xa_list_len(args) == 4) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, args))).to_string() == "f64") &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(3, args)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, args)) == 8)) {
            xa_dws_unbox_scan_insts(insts, al_wrap((i + 1)), n, map_put(f64p, xa_air_v_op_arg1(nth(1, args)), xa_air_v_op_arg1(nth(3, args))), shl3, ubm)
        } else if ((op == "l.tag") &&
            stringp(d0) &&
            (xa_list_len(args) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, args)) == 5) &&
            f64p.contains_key(xa_air_v_op_arg1(nth(0, args)))) {
            xa_dws_unbox_scan_insts(insts, al_wrap((i + 1)), n, f64p, shl3, map_put(ubm, d0, vec![f64p.get(xa_air_v_op_arg1(nth(0, args))), "f64", true]))
        } else if ((op == "l.shl") &&
            stringp(d0) &&
            (xa_list_len(args) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, args)) == 3)) {
            xa_dws_unbox_scan_insts(insts, al_wrap((i + 1)), n, f64p, map_put(shl3, d0, xa_air_v_op_arg1(nth(0, args))), ubm)
        } else if ((op == "l.fix.word") &&
            stringp(d0) &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
            let srcv = xa_air_v_op_arg1(head(args));
            xa_dws_unbox_scan_insts(insts, al_wrap((i + 1)), n, f64p, shl3, if shl3.contains_key(srcv) {
                map_put(ubm, d0, vec![shl3.get(srcv), "i64", true])
            } else {
                map_put(ubm, d0, vec![srcv, "val", None])
            })
        } else {
            xa_dws_unbox_scan_insts(insts, al_wrap((i + 1)), n, f64p, shl3, ubm)
        }
    }
}

/// Scan all blocks of AIR-L function `fn` to recover unboxed `f64`/`i64` and tagged-fixnum SSA vars for boxed `val` locals.
pub fn xa_dws_unbox_scan_blks(blocks: Val, b: Val, nb: Val, f64p: Val, shl3: Val, ubm: Val) -> Val {
    if (b >= nb) {
        ubm
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, b));
        let r = xa_dws_unbox_scan_insts(insts, 0, xa_air_v_ninsts(insts), f64p, shl3, ubm);
        xa_dws_unbox_scan_blks(blocks, al_wrap((b + 1)), nb, al_at(r, 0), al_at(r, 1), al_at(r, 2))
    }
}

/// Build `boxed-vname -> (unboxed-vname ty primary-p)` map for an AIR-L function.
pub fn xa_dws_unbox_scan(air_l_fn: Val) -> Val {
    let blocks = xa_air_fn_blocks(air_l_fn);
    xa_dws_unbox_scan_blks(blocks, 0, xa_air_v_nblks(blocks), HashMap::new(), HashMap::new(), HashMap::new())
}

/// Remap `"dbg-locals"` entries with pre-DCE `ubm` so dead `l.tag`/`l.fix.word` boxing never drops `-g` local bindings.
pub fn xa_dws_airl_remap_locs(locs: Val, ubm: Val, acc: Val, chg: Val) -> Val {
    if locs.is_none() {
        cons(reverse(acc), chg)
    } else {
        let it = head(locs);
        let v = al_at(it, 2);
        let hit = ubm.get(v);
        if (pairp(hit) && stringp(head(hit)) && (!(head(hit) == v))) {
            let u = head(hit);
            let uty = head(tail(hit));
            let pri = nth(2, hit);
            let nit = (if al_truthy(&(pri)) { vec![al_at(it, 0), al_at(it, 1), u, uty, v, al_at(it, 3)] } else { (if (it.len() > 4) { it } else { vec![al_at(it, 0), al_at(it, 1), v, al_at(it, 3), u, uty] }) });
            xa_dws_airl_remap_locs(tail(locs), ubm, cons(nit, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(nit, it))) }))
        } else {
            xa_dws_airl_remap_locs(tail(locs), ubm, cons(it, acc), chg)
        }
    }
}

/// Follow `ret-subst` (`vname -> (var next)`) up to `lim` hops to find the surviving SSA variable name.
pub fn xa_dws_h_subst_one(v: Val, ret_subst: Val, lim: Val) -> Val {
    if ((lim <= 0) || (!stringp(v))) {
        v
    } else {
        let hit = ret_subst.get(v);
        if (pairp(hit) &&
            al_eq(head(hit), sym("var")) &&
            stringp(head(tail(hit))) &&
            (!(head(tail(hit)) == v))) {
            xa_dws_h_subst_one(head(tail(hit)), ret_subst, al_wrap((lim - 1)))
        } else {
            v
        }
    }
}

/// Remap `"dbg-locals"` SSA names through AIR-H inliner `ret-subst`: `(new-locs . chg-p)`.
pub fn xa_dws_h_subst_locs(locs: Val, ret_subst: Val, acc: Val, chg: Val) -> Val {
    if locs.is_none() {
        cons(reverse(acc), chg)
    } else {
        let it = head(locs);
        let v = al_at(it, 2);
        let nv = xa_dws_h_subst_one(v, ret_subst, 8);
        if (nv == v) {
            xa_dws_h_subst_locs(tail(locs), ret_subst, cons(it, acc), chg)
        } else {
            xa_dws_h_subst_locs(tail(locs), ret_subst, cons(vec![al_at(it, 0), al_at(it, 1), nv, al_at(it, 3)], acc), true)
        }
    }
}

/// Preserve `-g` `"dbg-locals"` bindings across AIR-H single-block inlining `ret-subst` (O(1) no-op without `-g`).
pub fn xa_dws_h_subst_locals(fn_: Val, ret_subst: Val) -> Val {
    let attrs = xa_air_fn_attrs(fn_);
    let dl = if (attrs.is_none() || (!mapp(ret_subst)) || (ret_subst.len() == 0)) {
        None
    } else {
        xa_air_v_get_attr(attrs, "dbg-locals")
    };
    if (dl.is_none() || (!pairp(tail(dl)))) {
        fn_
    } else {
        let r = xa_dws_h_subst_locs(tail(dl), ret_subst, None, None);
        if (!al_truthy(&(tail(r)))) {
            fn_
        } else {
            xa_air_mk_fn(
                xa_air_fn_name(fn_),
                xa_air_fn_params(fn_),
                xa_air_fn_rets(fn_),
                xa_air_fn_effects(fn_),
                xa_air_fn_caps(fn_),
                xa_air_fn_blocks(fn_),
                xa_air_fn_valtbl(fn_),
                xa_air_fn_valord(fn_),
                xa_air_fn_blkidx(fn_),
                xa_dws_airl_set_locs(attrs, head(r), None)
            )
        }
    }
}

/// Replace the `"dbg-locals"` attribute in `attrs` with `nlocs`.
pub fn xa_dws_airl_set_locs(attrs: Val, nlocs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else {
        let a = head(attrs);
        if (pairp(a) && (head(a) == "dbg-locals")) {
            xa_dws_airl_set_locs(tail(attrs), nlocs, cons(vec!["dbg-locals", nlocs], acc))
        } else {
            xa_dws_airl_set_locs(tail(attrs), nlocs, cons(a, acc))
        }
    }
}

/// Preserve `-g` `"dbg-locals"` bindings across AIR-L DCE by recording unboxed `f64`/`i64` and tagged-fixnum aliases
/// before dead `l.tag`/`l.fix.word` instructions are removed; O(1) no-op when `-g` is off.
pub fn xa_dws_airl_unbox_locals(fn_: Val) -> Val {
    let attrs = xa_air_fn_attrs(fn_);
    let dl = (if attrs.is_none() { None } else { xa_air_v_get_attr(attrs, "dbg-locals") });
    if (dl.is_none() || (!pairp(tail(dl)))) {
        fn_
    } else {
        let ubm = xa_dws_unbox_scan(fn_);
        let r = if (ubm.len() == 0) {
            cons(None, None)
        } else {
            xa_dws_airl_remap_locs(tail(dl), ubm, None, None)
        };
        if (!al_truthy(&(tail(r)))) {
            fn_
        } else {
            xa_air_mk_fn(
                xa_air_fn_name(fn_),
                xa_air_fn_params(fn_),
                xa_air_fn_rets(fn_),
                xa_air_fn_effects(fn_),
                xa_air_fn_caps(fn_),
                xa_air_fn_blocks(fn_),
                xa_air_fn_valtbl(fn_),
                xa_air_fn_valord(fn_),
                xa_air_fn_blkidx(fn_),
                xa_dws_airl_set_locs(attrs, head(r), None)
            )
        }
    }
}

/// True when AIR type string `ty` is a supported DWARF base type (`val`, `i64`, `f64`, `b1`).
pub fn xa_dws_dwarf_type(ty: Val) -> Val {
    if (ty == "i64") {
        "i64"
    } else if (ty == "f64") {
        "f64"
    } else if (ty == "b1") {
        "b1"
    } else {
        "val"
    }
}

/// Resolve one SSA variable `vname` of DWARF type `vty` to a backend location `xloc`, or nil when ineligible.
pub fn xa_dws_resolve_one_xloc(vname: Val, vty: Val, loc_map: Val, vmap: Val, fr: Val, a64: Val, skip_cs_p: Val, skip_raw_p: Val) -> Val {
    let vid = (if mapp(vmap) { xa_air_ra_vmap_get(vmap, vname) } else { None });
    let loc = (if (numberp(vid) && mapp(loc_map)) { loc_map.get(vid) } else { None });
    let frameless = (if al_truthy(&(a64)) { xa_be_a64_fr_frameless_p(fr) } else { xa_be_x64_fr_frameless_p(fr) });
    let raw_p = (pairp(loc) && al_eq(head(loc), sym("raw-slot")));
    let ok0 = (
        (!loc.is_none()) &&
        (
            (!(al_truthy(&(skip_raw_p)) && al_truthy(&(raw_p)))) &&
            (!(pairp(loc) &&
                (al_eq(head(loc), sym("simd-slot")) ||
                    al_eq(head(loc), sym("scratch-slot")) ||
                    al_eq(head(loc), sym("fp-tmp")) ||
                    al_eq(head(loc), sym("fp-tmp2")) ||
                    al_eq(head(loc), sym("simd-tmp")) ||
                    al_eq(head(loc), sym("simd-tmp2")) ||
                    al_eq(head(loc), sym("ymm-tmp")))))
        )
    );
    let xloc = if al_truthy(&(ok0)) {
        if al_truthy(&(a64)) {
            xa_be_a64_resolve_loc(loc, fr)
        } else {
            xa_be_x64_resolve_loc(loc, fr)
        }
    } else {
        None
    };
    if (pairp(xloc) &&
        (!(al_eq(head(xloc), sym("mem")) && al_truthy(&(frameless)))) &&
        (!(al_eq(head(xloc), sym("gpr")) &&
            al_truthy(&(skip_cs_p)) &&
            al_truthy(&(xa_dws_cs_gpr_p(tail(xloc), a64))))) &&
        (!(al_eq(head(xloc), sym("ymm")))) &&
        (al_eq(head(xloc), sym("gpr")) ||
            al_eq(head(xloc), sym("mem")) ||
            ((vty == "f64") && (al_eq(head(xloc), sym("xmm")) || al_eq(head(xloc), sym("fpr")))))) {
        xloc
    } else {
        None
    }
}

/// Pick primary and fallback `(var . ty)` pair for one `"dbg-locals"` item using `ubm` and any pre-DCE slot 4/5 fallback.
pub fn xa_dws_local_cands(it: Val, v0: Val, vty0: Val, ubm: Val) -> Val {
    let uh = (if mapp(ubm) { ubm.get(v0) } else { None });
    let pri_u = if pairp(uh) {
        (if al_truthy(&(nth(2, uh))) { (!(head(uh) == v0)) } else { None })
    } else {
        None
    };
    let fb_u = (pairp(uh) && ((!(al_truthy(&(nth(2, uh))))) && (!(head(uh) == v0))));
    let has_s4 = ((it.len() > 5) && (stringp(al_at(it, 4)) && (!(al_at(it, 4) == v0))));
    if al_truthy(&(pri_u)) {
        vec![head(uh), head(tail(uh)), v0, vty0]
    } else if al_truthy(&(fb_u)) {
        vec![v0, vty0, head(uh), head(tail(uh))]
    } else if al_truthy(&(has_s4)) {
        vec![v0, vty0, al_at(it, 4), xa_dws_dwarf_type(al_at(it, 5))]
    } else {
        vec![v0, vty0, None, None]
    }
}

/// Resolve a function's recorded `"dbg-locals"` against RA `loc-map`, `vmap`, and frame `fr`.
/// Returns `(resolved-list . vname->idxs-map)` where each resolved entry is `#(idx nm file line vty xloc ssa-var fb)`.
pub fn xa_dws_resolve_locals(locs: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, ubm: Val, a64: Val, skip_cs_p: Val, skip_raw_p: Val, idx: Val, acc: Val, vm: Val) -> Val {
    if locs.is_none() {
        cons(reverse(acc), vm)
    } else {
        let it = head(locs);
        let nm = al_at(it, 0);
        let dsrc = al_at(it, 1);
        let fi = xa_dws_src_file(dsrc);
        let ln = xa_dws_src_line(dsrc);
        let v0 = al_at(it, 2);
        let vty00 = (if mapp(valtbl) { xa_air_v_val_type(v0, valtbl) } else { al_at(it, 3) });
        let vty0 = xa_dws_dwarf_type((if stringp(vty00) { vty00 } else { al_at(it, 3) }));
        let cs = xa_dws_local_cands(it, v0, vty0, ubm);
        let vp = nth(0, cs);
        let tp = nth(1, cs);
        let vf = nth(2, cs);
        let tf = nth(3, cs);
        let xp = xa_dws_resolve_one_xloc(vp, tp, loc_map, vmap, fr, a64, skip_cs_p, skip_raw_p);
        let xf = if stringp(vf) {
            xa_dws_resolve_one_xloc(vf, tf, loc_map, vmap, fr, a64, skip_cs_p, skip_raw_p)
        } else {
            None
        };
        if (!xp.is_none()) {
            let has_fb = (!xf.is_none());
            let fb_idx = al_wrap((idx + 1));
            let fb = (if al_truthy(&(has_fb)) { vec![fb_idx, nm, fi, ln, tf, xf, vf, None] } else { None });
            let rec = vec![idx, nm, fi, ln, tp, xp, vp, fb];
            let vm1 = map_put(vm, vp, cons(idx, vm.get(vp)));
            let vm2 = (if al_truthy(&(has_fb)) { map_put(vm1, vf, cons(fb_idx, vm1.get(vf))) } else { vm1 });
            xa_dws_resolve_locals(tail(locs), loc_map, vmap, fr, valtbl, ubm, a64, skip_cs_p, skip_raw_p, (if al_truthy(&(has_fb)) { al_wrap((idx + 2)) } else { al_wrap((idx + 1)) }), cons(rec, acc), vm2)
        } else if (!xf.is_none()) {
            let rec = vec![idx, nm, fi, ln, tf, xf, vf, None];
            xa_dws_resolve_locals(tail(locs), loc_map, vmap, fr, valtbl, ubm, a64, skip_cs_p, skip_raw_p, al_wrap((idx + 1)), cons(rec, acc), map_put(vm, vf, cons(idx, vm.get(vf))))
        } else {
            xa_dws_resolve_locals(tail(locs), loc_map, vmap, fr, valtbl, ubm, a64, skip_cs_p, skip_raw_p, idx, acc, vm)
        }
    }
}

/// Update `last-def` map (`vname -> seq`) for all names in `dnames` that appear in `vm`.
pub fn xa_dws_mark_defs(dnames: Val, vm: Val, seq: Val, last_def: Val) -> Val {
    if dnames.is_none() {
        last_def
    } else {
        let v = head(dnames);
        xa_dws_mark_defs(tail(dnames), vm, seq, (if vm.contains_key(v) { map_put(last_def, v, seq) } else { last_def }))
    }
}

/// Match every instruction in `xs` against `dm`, producing `(list matched-list last-def-map rem-dm)` in program order.
pub fn xa_dws_match_ir_ex(xs: Val, dm: Val, vm: Val, a64: Val, seq: Val, acc: Val, last_def: Val) -> Val {
    if xs.is_none() {
        vec![reverse(acc), last_def, dm]
    } else {
        let ins = head(xs);
        if al_truthy(&(if al_truthy(&(a64)) {
            xa_dws_a64_non_ins_p(ins)
        } else {
            ((!pairp(ins)) || al_eq(head(ins), 0))
        })) {
            xa_dws_match_ir_ex(tail(xs), dm, vm, a64, al_wrap((seq + 1)), cons(cons(ins, None), acc), last_def)
        } else {
            let hit = xa_dws_take_eq(dm.get(ins), ins, None);
            let info = (if hit.is_none() { None } else { head(hit) });
            let dm1 = (if hit.is_none() { dm } else { map_put(dm, ins, tail(hit)) });
            let ld1 = if (pairp(info) &&
                    pairp(tail(info)) &&
                    (!vm.is_none()) &&
                    (!(al_truthy(&(xa_dws_nofall_ir_p(ins, a64)))))) {
                xa_dws_mark_defs(tail(info), vm, seq, last_def)
            } else {
                last_def
            };
            xa_dws_match_ir_ex(tail(xs), dm1, vm, a64, al_wrap((seq + 1)), cons(cons(ins, info), acc), ld1)
        }
    }
}

/// Match every instruction in `xs` against `dm`, producing `(matched-list . last-def-map)` in program order.
pub fn xa_dws_match_ir(xs: Val, dm: Val, vm: Val, a64: Val, seq: Val, acc: Val, last_def: Val) -> Val {
    let r = xa_dws_match_ir_ex(xs, dm, vm, a64, seq, acc, last_def);
    cons(nth(0, r), nth(1, r))
}

/// Return destination register key `(kind . reg)` (`'gpr` or `'fpr`) of an AArch64 IR instruction, or nil.
pub fn xa_dws_a64_dst_reg(ins: Val) -> Val {
    if ((!pairp(ins)) || (!pairp(tail(ins))) || (!(numberp(nth(1, ins))))) {
        None
    } else {
        let op = head(ins);
        let rd = nth(1, ins);
        if (al_eq(op, sym("ldur-d")) ||
            al_eq(op, sym("ldr-d")) ||
            al_eq(op, sym("ldr-d-rx")) ||
            al_eq(op, sym("ldr-d-sx")) ||
            al_eq(op, sym("fmov-dd")) ||
            al_eq(op, sym("fmov-dx")) ||
            al_eq(op, sym("fadd-d")) ||
            al_eq(op, sym("fsub-d")) ||
            al_eq(op, sym("fmul-d")) ||
            al_eq(op, sym("fdiv-d")) ||
            al_eq(op, sym("fsqrt-d")) ||
            al_eq(op, sym("fneg-d")) ||
            al_eq(op, sym("fabs-d")) ||
            al_eq(op, sym("fmadd-d")) ||
            al_eq(op, sym("fmsub-d")) ||
            al_eq(op, sym("scvtf-dx")) ||
            al_eq(op, sym("fcsel-d")) ||
            al_eq(op, sym("fcvt-ds"))) {
            cons(sym("fpr"), rd)
        } else if (al_eq(op, sym("add-r")) ||
            al_eq(op, sym("sub-r")) ||
            al_eq(op, sym("and-r")) ||
            al_eq(op, sym("orr-r")) ||
            al_eq(op, sym("eor-r")) ||
            al_eq(op, sym("add-i")) ||
            al_eq(op, sym("sub-i")) ||
            al_eq(op, sym("mov-rr")) ||
            al_eq(op, sym("movz")) ||
            al_eq(op, sym("movn")) ||
            al_eq(op, sym("mul")) ||
            al_eq(op, sym("madd")) ||
            al_eq(op, sym("msub")) ||
            al_eq(op, sym("ubfm")) ||
            al_eq(op, sym("sbfm")) ||
            al_eq(op, sym("ldur-x")) ||
            al_eq(op, sym("ldr-x")) ||
            al_eq(op, sym("ldursw")) ||
            al_eq(op, sym("ldrsw-rx")) ||
            al_eq(op, sym("ldr-rx")) ||
            al_eq(op, sym("add-r-lsl")) ||
            al_eq(op, sym("add-r-lsr")) ||
            al_eq(op, sym("add-r-asr")) ||
            al_eq(op, sym("sub-r-lsl")) ||
            al_eq(op, sym("sub-r-lsr")) ||
            al_eq(op, sym("sub-r-asr")) ||
            al_eq(op, sym("and-r-lsl")) ||
            al_eq(op, sym("and-r-lsr")) ||
            al_eq(op, sym("and-r-asr")) ||
            al_eq(op, sym("orr-r-lsl")) ||
            al_eq(op, sym("orr-r-lsr")) ||
            al_eq(op, sym("orr-r-asr")) ||
            al_eq(op, sym("eor-r-lsl")) ||
            al_eq(op, sym("eor-r-lsr")) ||
            al_eq(op, sym("eor-r-asr"))) {
            cons(sym("gpr"), rd)
        } else {
            None
        }
    }
}

/// Return destination location key `(kind . loc)` (`'mem`, `'gpr`, or `'xmm`) of an x86-64 IR instruction, or nil.
pub fn xa_dws_x64_dst_loc(ins: Val) -> Val {
    if ((!pairp(ins)) || (!numberp(head(ins))) || (!pairp(tail(ins)))) {
        None
    } else {
        let op = head(ins);
        let a1 = nth(1, ins);
        if (((op == 3) || (op == 96) || (op == 115) || (op == 136) || (op == 142)) &&
            numberp(a1) &&
            (a1 == 5) &&
            pairp(tail(tail(ins))) &&
            numberp(nth(2, ins))) {
            cons(sym("mem"), nth(2, ins))
        } else if ((op == 76) && pairp(tail(tail(ins))) && numberp(nth(2, ins))) {
            cons(sym("gpr"), nth(2, ins))
        } else if (!numberp(a1)) {
            None
        } else if ((op == 79) ||
            (op == 86) ||
            (op == 87) ||
            (op == 88) ||
            (op == 89) ||
            (op == 90) ||
            (op == 92) ||
            (op == 94) ||
            (op == 95) ||
            (op == 114) ||
            (op == 116) ||
            (op == 117) ||
            (op == 118) ||
            (op == 119) ||
            (op == 152) ||
            (op == 161) ||
            (op == 168) ||
            (op == 184) ||
            (op == 185) ||
            (op == 215)) {
            cons(sym("xmm"), a1)
        } else if ((op == 1) ||
            (op == 2) ||
            (op == 4) ||
            (op == 11) ||
            (op == 12) ||
            (op == 14) ||
            (op == 15) ||
            (op == 16) ||
            (op == 23) ||
            (op == 24) ||
            (op == 25) ||
            (op == 26) ||
            (op == 27) ||
            (op == 31) ||
            (op == 32) ||
            (op == 33) ||
            (op == 34) ||
            (op == 35) ||
            (op == 36) ||
            (op == 37) ||
            (op == 38) ||
            (op == 56) ||
            (op == 61) ||
            (op == 62) ||
            (op == 77) ||
            (op == 80) ||
            (op == 93) ||
            (op == 120) ||
            (op == 135) ||
            (op == 141) ||
            (op == 145) ||
            (op == 148)) {
            cons(sym("gpr"), a1)
        } else {
            None
        }
    }
}

/// Return target-appropriate destination location key for `ins` (`a64` selects AArch64 vs x86-64).
pub fn xa_dws_dst_key(ins: Val, a64: Val) -> Val {
    if al_truthy(&(a64)) {
        xa_dws_a64_dst_reg(ins)
    } else {
        xa_dws_x64_dst_loc(ins)
    }
}

/// Build `vname -> xloc` map from resolved local records `rlocs` (including slot-7 fallbacks) so fused-def recovery
/// only matches instructions writing a variable's actual resolved home (`(mem . off)` / `(gpr . r)` / `(fpr|xmm . r)`).
pub fn xa_dws_vloc_map(rlocs: Val, m: Val) -> Val {
    if rlocs.is_none() {
        m
    } else {
        let rec = head(rlocs);
        let m1 = map_put(m, al_at(rec, 6), al_at(rec, 5));
        let fb = (if (rec.len() > 7) { al_at(rec, 7) } else { None });
        let m2 = (if vecp(fb) { map_put(m1, al_at(fb, 6), al_at(fb, 5)) } else { m1 });
        xa_dws_vloc_map(tail(rlocs), m2)
    }
}

/// Collect missing `(src . vname)` pairs from `dnames` (in `vm`, absent from `last-def`, matching `rk`) onto `acc`.
pub fn xa_dws_a64_miss_dnames(dnames: Val, src: Val, vm: Val, last_def: Val, vloc_m: Val, rk: Val, acc: Val) -> Val {
    if dnames.is_none() {
        acc
    } else {
        let v = head(dnames);
        xa_dws_a64_miss_dnames(tail(dnames), src, vm, last_def, vloc_m, rk, if (vm.contains_key(v) &&
                (!last_def.contains_key(v)) &&
                (vloc_m.is_none() || (vloc_m.get(v) == rk))) {
            cons(cons(src, v), acc)
        } else {
            acc
        })
    }
}

/// Collect missing `(src . vname)` entries from remaining unmatched `dm` bucket `es` onto `acc`.
pub fn xa_dws_a64_rem_bucket(es: Val, vm: Val, last_def: Val, vloc_m: Val, rk: Val, acc: Val) -> Val {
    if es.is_none() {
        acc
    } else {
        let info = tail(head(es));
        let src = (if pairp(info) { head(info) } else { None });
        let ms = if (pairp(info) && pairp(tail(info))) {
            xa_dws_a64_miss_dnames(tail(info), src, vm, last_def, vloc_m, rk, None)
        } else {
            None
        };
        xa_dws_a64_rem_bucket(tail(es), vm, last_def, vloc_m, rk, append(ms, acc))
    }
}

/// Index remaining unmatched defining instructions in `rem-dm` by destination key `(kind . loc)`.
pub fn xa_dws_a64_rem_by_reg(ks: Val, rem_dm: Val, vm: Val, last_def: Val, vloc_m: Val, a64: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let ins = head(ks);
        let es = rem_dm.get(ins);
        let rk = (if pairp(es) { xa_dws_dst_key(ins, a64) } else { None });
        if (!rk.is_none()) {
            let ms = xa_dws_a64_rem_bucket(es, vm, last_def, vloc_m, rk, None);
            xa_dws_a64_rem_by_reg(tail(ks), rem_dm, vm, last_def, vloc_m, a64, (if ms.is_none() { m } else { map_put(m, rk, append(ms, m.get(rk))) }))
        } else {
            xa_dws_a64_rem_by_reg(tail(ks), rem_dm, vm, last_def, vloc_m, a64, m)
        }
    }
}

/// Collect variable names from `(src . vname)` list `ms` whose `src` falls in same file and `[lo-ln, hi-ln]` inclusive.
pub fn xa_dws_a64_pick_in_span(ms: Val, cur_src: Val, next_src: Val, acc: Val) -> Val {
    if (ms.is_none() || cur_src.is_none() || next_src.is_none()) {
        acc
    } else {
        let it = head(ms);
        let s = head(it);
        let cf = xa_dws_src_file(cur_src);
        let nf = xa_dws_src_file(next_src);
        let cl = xa_dws_src_line(cur_src);
        let nl = xa_dws_src_line(next_src);
        let ok = (
            (!s.is_none()) &&
            (
                (cf == nf) &&
                (
                    (xa_dws_src_file(s) == cf) &&
                    ((cl <= nl) && ((xa_dws_src_line(s) >= cl) && (xa_dws_src_line(s) <= nl)))
                )
            )
        );
        xa_dws_a64_pick_in_span(tail(ms), cur_src, next_src, (if al_truthy(&(ok)) { cons(tail(it), acc) } else { acc }))
    }
}

/// Pick a unique matching variable from `(src . vname)` candidates `ms` using surrounding source locations `cur-src`
/// and `next-src`, preferring an exact file+line match, else a unique candidate within `[cur-line, next-line]`.
pub fn xa_dws_a64_pick_miss(ms: Val, cur_src: Val, next_src: Val) -> Val {
    if ms.is_none() {
        None
    } else if tail(ms).is_none() {
        tail(head(ms))
    } else {
        let h1 = xa_dws_a64_pick_by_src(ms, cur_src, None);
        if (pairp(h1) && tail(h1).is_none()) {
            head(h1)
        } else {
            let h2 = xa_dws_a64_pick_by_src(ms, next_src, None);
            if (pairp(h2) && tail(h2).is_none()) {
                head(h2)
            } else {
                let h3 = xa_dws_a64_pick_in_span(ms, cur_src, next_src, None);
                if (pairp(h3) && tail(h3).is_none()) {
                    head(h3)
                } else {
                    None
                }
            }
        }
    }
}

/// Collect variable names from `(src . vname)` list `ms` whose `src` matches `want` (same file and line).
pub fn xa_dws_a64_pick_by_src(ms: Val, want: Val, acc: Val) -> Val {
    if (ms.is_none() || want.is_none()) {
        acc
    } else {
        let it = head(ms);
        let s = head(it);
        let ok = (
            (!s.is_none()) &&
            ((xa_dws_src_file(s) == xa_dws_src_file(want)) && (xa_dws_src_line(s) == xa_dws_src_line(want)))
        );
        xa_dws_a64_pick_by_src(tail(ms), want, (if al_truthy(&(ok)) { cons(tail(it), acc) } else { acc }))
    }
}

/// Nearest non-nil statement `src` within the next `k` matched pairs.
pub fn xa_dws_a64_next_src(pairs: Val, k: Val) -> Val {
    if (pairs.is_none() || (k <= 0)) {
        None
    } else if (pairp(tail(head(pairs))) && (!head(tail(head(pairs))).is_none())) {
        head(tail(head(pairs)))
    } else {
        xa_dws_a64_next_src(tail(pairs), al_wrap((k - 1)))
    }
}

/// Walk matched `(ins . info)` pairs to recover `last-def` entries for peephole-rewritten/fused defining ops.
pub fn xa_dws_a64_fused_walk(pairs: Val, by_reg: Val, cur_src: Val, seq: Val, a64: Val, last_def: Val) -> Val {
    if pairs.is_none() {
        last_def
    } else {
        let p = head(pairs);
        let ins = head(p);
        let info = tail(p);
        let cur1 = (if (pairp(info) && (!head(info).is_none())) { head(info) } else { cur_src });
        let rk = (if info.is_none() { xa_dws_dst_key(ins, a64) } else { None });
        let ms = (if rk.is_none() { None } else { by_reg.get(rk) });
        let v = if ms.is_none() {
            None
        } else {
            xa_dws_a64_pick_miss(ms, cur1, xa_dws_a64_next_src(tail(pairs), 4))
        };
        let ld1 = (if stringp(v) { map_put(last_def, v, seq) } else { last_def });
        xa_dws_a64_fused_walk(tail(pairs), by_reg, cur1, al_wrap((seq + 1)), a64, ld1)
    }
}

/// Recover `last-def` positions for locals whose defining instruction was copy-forwarded or fused by peephole.
pub fn xa_dws_recover_fused(pairs: Val, rem_dm: Val, vm: Val, last_def: Val, rlocs: Val, a64: Val) -> Val {
    if (vm.is_none() || (!mapp(rem_dm)) || (rem_dm.len() == 0)) {
        last_def
    } else {
        let vloc_m = (if rlocs.is_none() { None } else { xa_dws_vloc_map(rlocs, HashMap::new()) });
        let by_reg = xa_dws_a64_rem_by_reg(map_keys(rem_dm), rem_dm, vm, last_def, vloc_m, a64, HashMap::new());
        if (by_reg.len() == 0) {
            last_def
        } else {
            xa_dws_a64_fused_walk(pairs, by_reg, None, 0, a64, last_def)
        }
    }
}

/// Recover `last-def` positions for AArch64 locals whose defining instruction was copy-forwarded or fused by peephole.
pub fn xa_dws_a64_recover_fused(pairs: Val, rem_dm: Val, vm: Val, last_def: Val) -> Val {
    xa_dws_recover_fused(pairs, rem_dm, vm, last_def, None, true)
}

/// Build `seq -> (list of var-idxs)` map from `last-def` (`vname -> seq`) and `vm` (`vname -> idxs`).
pub fn xa_dws_seq_vars(vnames: Val, vm: Val, last_def: Val, m: Val) -> Val {
    if vnames.is_none() {
        m
    } else {
        let v = head(vnames);
        let s = last_def.get(v);
        xa_dws_seq_vars(tail(vnames), vm, last_def, (if s.is_none() { m } else { map_put(m, s, append(vm.get(v), m.get(s))) }))
    }
}

/// Prepend `xdbg_vs_<fl>_<idx>` label instructions for each index in `idxs` onto reversed `acc`.
pub fn xa_dws_emit_vs_lbls(idxs: Val, fl: Val, a64: Val, acc: Val) -> Val {
    if idxs.is_none() {
        acc
    } else {
        let lbl = xa_dw_join(vec!["xdbg_vs_", fl, "_", number_to_string(head(idxs))]);
        xa_dws_emit_vs_lbls(tail(idxs), fl, a64, cons((if al_truthy(&(a64)) { vec![sym("lbl"), lbl] } else { vec![0, lbl] }), acc))
    }
}

/// Build a statement or inline-site label name for `src`, updating `inl-ctx`: `(label-name . new-inl-ctx)`.
pub fn xa_dws_mk_stmt_lbl(fl: Val, k: Val, src: Val, inl_ctx: Val) -> Val {
    let chain = xa_dws_src_chain(src);
    if chain.is_none() {
        cons(
            xa_dw_join(vec!["xdbg_", fl, "_", number_to_string(k), "_", number_to_string(xa_dws_src_pos(src))]),
            inl_ctx
        )
    } else {
        let ir = xa_dws_intern_inl(chain, inl_ctx);
        cons(
            xa_dw_join(
                vec![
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
    }
}

/// Walk matched `(ins . info)` pairs, emitting statement/inline labels before instructions and `xdbg_vs_*` labels
/// after fall-through defining instructions. Resets inline chain when a real AIR-L instruction has `src = nil`
/// or when an unlabeled backend stub (`info = nil`) follows a no-fall-through terminator (`after-nf`).
pub fn xa_dws_emit_labels(pairs: Val, fl: Val, cur: Val, k: Val, seq: Val, sv_m: Val, inl_ctx: Val, a64: Val, after_nf: Val, acc: Val) -> Val {
    if pairs.is_none() {
        cons(reverse(acc), inl_ctx)
    } else {
        let p = head(pairs);
        let ins = head(p);
        let info = tail(p);
        let is_non = if al_truthy(&(a64)) {
            xa_dws_a64_non_ins_p(ins)
        } else {
            ((!pairp(ins)) || al_eq(head(ins), 0))
        };
        let src0 = (if pairp(info) { head(info) } else { None });
        let cur_ch = xa_dws_src_chain(cur);
        let close_inl = if (!al_truthy(&(is_non))) {
            if pairp(cur_ch) {
                if (pairp(info) && src0.is_none()) {
                    true
                } else {
                    (if al_truthy(&(after_nf)) { info.is_none() } else { None })
                }
            } else {
                None
            }
        } else {
            None
        };
        let src = (if al_truthy(&(close_inl)) { nth(1, head(cur_ch)) } else { src0 });
        let skip_pre = ((!al_truthy(&(a64))) && (pairp(ins) && al_eq(head(ins), 150)));
        let emit_s = ((!al_truthy(&(skip_pre))) && ((!src.is_none()) && (!(src == cur))));
        let sr = (if al_truthy(&(emit_s)) { xa_dws_mk_stmt_lbl(fl, k, src, inl_ctx) } else { None });
        let acc1 = if al_truthy(&(emit_s)) {
            cons(
                ins,
                cons((if al_truthy(&(a64)) { vec![sym("lbl"), head(sr)] } else { vec![0, head(sr)] }), acc)
            )
        } else {
            cons(ins, acc)
        };
        let inl1 = (if al_truthy(&(emit_s)) { tail(sr) } else { inl_ctx });
        let cur1 = (if al_truthy(&(emit_s)) { src } else { cur });
        let k1 = (if al_truthy(&(emit_s)) { al_wrap((k + 1)) } else { k });
        let nf_p = (if (!al_truthy(&(is_non))) { xa_dws_nofall_ir_p(ins, a64) } else { None });
        let vidxs = (if (sv_m.is_none() || al_truthy(&(nf_p))) { None } else { sv_m.get(seq) });
        let next_150 = (
            (!al_truthy(&(a64))) &&
            (
                pairp(tail(pairs)) &&
                (pairp(head(head(tail(pairs)))) && al_eq(head(head(head(tail(pairs)))), 150))
            )
        );
        let acc2 = if (pairp(vidxs) && (!al_truthy(&(next_150)))) {
            xa_dws_emit_vs_lbls(vidxs, fl, a64, acc1)
        } else {
            acc1
        };
        xa_dws_emit_labels(tail(pairs), fl, cur1, k1, al_wrap((seq + 1)), sv_m, inl1, a64, (if al_truthy(&(is_non)) { after_nf } else { nf_p }), acc2)
    }
}

/// Final x86-64 IR labeling & `-g` metadata capture for one function: emits statement, inline-site, and local-var
/// start labels, stores resolved locals and interned inline chains in `cmod`'s `:dbg`, and resets checkpoints.
pub fn xa_dws_x64_finish_fn(ir: Val, dm: Val, fn_lbl: Val, air_l_fn: Val, loc_map: Val, vmap: Val, fr: Val, skip_cs_p: Val, skip_raw_p: Val, cmod: Val) -> Val {
    let d = xa_cmod_xcmdbg(cmod);
    if ((!vecp(d)) || dm.is_none() || (!pairp(ir))) {
        cons(ir, xa_dws_x64_reset(cmod))
    } else {
        let fl = (if stringp(fn_lbl) { fn_lbl } else { format_sexp(fn_lbl) });
        let lattr = xa_air_v_get_attr(xa_air_fn_attrs(air_l_fn), "dbg-locals");
        let ubm = (if lattr.is_none() { None } else { xa_dws_unbox_scan(air_l_fn) });
        let lr = if lattr.is_none() {
            cons(None, None)
        } else {
            xa_dws_resolve_locals(tail(lattr), loc_map, vmap, fr, xa_air_fn_valtbl(air_l_fn), ubm, None, skip_cs_p, skip_raw_p, 0, None, HashMap::new())
        };
        let rlocs = head(lr);
        let vm = tail(lr);
        let mr = xa_dws_match_ir_ex(tail(ir), dm, vm, None, 0, None, HashMap::new());
        let ld = xa_dws_recover_fused(nth(0, mr), nth(2, mr), vm, nth(1, mr), rlocs, None);
        let sv_m = (if vm.is_none() { None } else { xa_dws_seq_vars(map_keys(vm), vm, ld, HashMap::new()) });
        let inl0 = (if (d.len() > 3) { al_at(d, 3) } else { vec![1, HashMap::new(), HashMap::new()] });
        let er = xa_dws_emit_labels(nth(0, mr), fl, None, 0, 0, sv_m, inl0, None, None, None);
        let flm0 = (if (d.len() > 4) { al_at(d, 4) } else { HashMap::new() });
        let flm1 = (if rlocs.is_none() { flm0 } else { map_put(flm0, fl, rlocs) });
        let cmod1 = xa_cmod_upd(cmod, _dbg, vec![al_at(d, 0), al_at(d, 1), None, tail(er), flm1]);
        cons(cons(head(ir), cons(vec![0, xa_dw_join(vec!["xdbg_", fl, "_m"])], head(er))), cmod1)
    }
}

/// Final AArch64 IR labeling & `-g` metadata capture for one function (twin of `xa-dws-x64-finish-fn`).
pub fn xa_dws_a64_finish_fn(ir: Val, dm_cmod: Val, fn_lbl: Val, air_l_fn: Val, loc_map: Val, vmap: Val, fr: Val, skip_cs_p: Val, skip_raw_p: Val, cmod: Val, ev_p: Val) -> Val {
    let d0 = xa_cmod_xcmdbg(dm_cmod);
    let dm = (if (vecp(d0) && mapp(al_at(d0, 2))) { al_at(d0, 2) } else { None });
    let d = xa_cmod_xcmdbg(cmod);
    if (al_truthy(&(ev_p)) || (!vecp(d)) || dm.is_none() || (!pairp(ir))) {
        cons(ir, xa_dws_x64_reset(cmod))
    } else {
        let fl = (if stringp(fn_lbl) { fn_lbl } else { format_sexp(fn_lbl) });
        let lattr = xa_air_v_get_attr(xa_air_fn_attrs(air_l_fn), "dbg-locals");
        let ubm = (if lattr.is_none() { None } else { xa_dws_unbox_scan(air_l_fn) });
        let lr = if lattr.is_none() {
            cons(None, None)
        } else {
            xa_dws_resolve_locals(tail(lattr), loc_map, vmap, fr, xa_air_fn_valtbl(air_l_fn), ubm, true, skip_cs_p, skip_raw_p, 0, None, HashMap::new())
        };
        let rlocs = head(lr);
        let vm = tail(lr);
        let mr = xa_dws_match_ir_ex(tail(ir), dm, vm, true, 0, None, HashMap::new());
        let ld = xa_dws_recover_fused(nth(0, mr), nth(2, mr), vm, nth(1, mr), rlocs, true);
        let sv_m = (if vm.is_none() { None } else { xa_dws_seq_vars(map_keys(vm), vm, ld, HashMap::new()) });
        let inl0 = (if (d.len() > 3) { al_at(d, 3) } else { vec![1, HashMap::new(), HashMap::new()] });
        let er = xa_dws_emit_labels(nth(0, mr), fl, None, 0, 0, sv_m, inl0, true, None, None);
        let flm0 = (if (d.len() > 4) { al_at(d, 4) } else { HashMap::new() });
        let flm1 = (if rlocs.is_none() { flm0 } else { map_put(flm0, fl, rlocs) });
        let cmod1 = xa_cmod_upd(cmod, _dbg, vec![al_at(d, 0), al_at(d, 1), None, tail(er), flm1]);
        cons(cons(head(ir), head(er)), cmod1)
    }
}

/// True for a `-g` statement or marker label instruction.
pub fn xa_dws_dbg_label_p(ins: Val) -> Val {
    if pairp(ins) {
        if al_eq(head(ins), 0) {
            if pairp(tail(ins)) {
                (if stringp(head(tail(ins))) { xa_dw_prefix_p(head(tail(ins)), "xdbg_") } else { None })
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when function IR `insts` carries `-g` statement labels (the marker label right after its entry label, which
/// may follow an entry align16/align32).
pub fn xa_dws_ir_marked_p(insts: Val) -> Val {
    if (pairp(insts) &&
        pairp(head(insts)) &&
        ((head(insts) == vec![51]) || (head(insts) == vec![191]))) {
        xa_dws_ir_marked_p(tail(insts))
    } else {
        if pairp(insts) {
            (if pairp(tail(insts)) { xa_dws_dbg_label_p(head(tail(insts))) } else { None })
        } else {
            None
        }
    }
}

/// True when the first non-`xdbg_*` item in `xs` is label `(0 lbl)`.
pub fn xa_dws_next_is_lbl_p(xs: Val, lbl: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(xa_dws_dbg_label_p(head(xs)))) {
        xa_dws_next_is_lbl_p(tail(xs), lbl)
    } else {
        (
            pairp(head(xs)) &&
            (al_eq(head(head(xs)), 0) && (pairp(tail(head(xs))) && (head(tail(head(xs))) == lbl)))
        )
    }
}

/// True when `ins` is a fallthrough jump `(7|8 L)` targeting the immediately following label `(0 L)`,
/// which `xa-peephole` / `xa-peephole-o2` elides so `-g` labels must anchor to the post-label instruction instead.
pub fn xa_dws_fall_jmp_p(ins: Val, rest: Val) -> Val {
    if pairp(ins) {
        if (al_eq(head(ins), 7) || al_eq(head(ins), 8)) {
            (if pairp(tail(ins)) { xa_dws_next_is_lbl_p(rest, head(tail(ins))) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Remove the statement labels of `xs`: `(stripped . anchors)`, anchors mapping instruction content to the
/// `(object . labels)` entries (program order) of the instructions they preceded.
pub fn xa_dws_split(xs: Val, pend: Val, acc: Val, m: Val) -> Val {
    if xs.is_none() {
        cons(reverse(acc), m)
    } else if al_truthy(&(xa_dws_dbg_label_p(head(xs)))) {
        xa_dws_split(tail(xs), cons(head(xs), pend), acc, m)
    } else if (pend.is_none() ||
        (!pairp(head(xs))) ||
        al_eq(head(head(xs)), 0) ||
        al_truthy(&(xa_dws_fall_jmp_p(head(xs), tail(xs))))) {
        xa_dws_split(tail(xs), pend, cons(head(xs), acc), m)
    } else {
        let ins = head(xs);
        xa_dws_split(tail(xs), None, cons(ins, acc), map_put(m, ins, append(m.get(ins), vec![cons(ins, reverse(pend))])))
    }
}

/// Put the anchored labels of `m` back before their instruction objects in the peephole output `xs`.
pub fn xa_dws_merge(xs: Val, m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        if ((!pairp(ins)) || al_eq(head(ins), 0)) {
            xa_dws_merge(tail(xs), m, cons(ins, acc))
        } else {
            let hit = xa_dws_take_eq(m.get(ins), ins, None);
            if hit.is_none() {
                xa_dws_merge(tail(xs), m, cons(ins, acc))
            } else {
                xa_dws_merge(tail(xs), map_put(m, ins, tail(hit)), cons(ins, xa_rev_prepend(head(hit), acc)))
            }
        }
    }
}

/// Split leading `(51)`/`(191)` alignment ops off `insts`, returning `(rev-lead . rest)`.
pub fn xa_dws_split_align_prefix(insts: Val, acc: Val) -> Val {
    if (pairp(insts) &&
        pairp(head(insts)) &&
        ((head(insts) == vec![51]) || (head(insts) == vec![191]))) {
        xa_dws_split_align_prefix(tail(insts), cons(head(insts), acc))
    } else {
        cons(acc, insts)
    }
}

/// The `-O2` (`o2` true) or `-O1` production peephole of marked IR `insts`, statement labels kept in place.
pub fn xa_dws_peep(insts: Val, o2: Val) -> Val {
    let ap = xa_dws_split_align_prefix(insts, None);
    let lead = head(ap);
    let body = tail(ap);
    let sp = xa_dws_split(tail(tail(body)), None, None, HashMap::new());
    let plain = cons(head(body), head(sp));
    let res = (if al_truthy(&(o2)) { xa_peephole_o2(plain) } else { xa_peephole(plain) });
    let out = if pairp(res) {
        cons(head(res), cons(head(tail(body)), xa_dws_merge(tail(res), tail(sp), None)))
    } else {
        res
    };
    xa_rev_prepend(lead, out)
}

/// Checkpoint at the end of an AArch64 block's separately lowered instructions: the first instruction fused into the
/// terminator when present, else the terminator's own position.
pub fn xa_dws_a64_ckpt_end(insts: Val, n: Val, term: Val, st: Val) -> Val {
    let d = xa_cmod_xcmdbg(nth(2, st));
    if (!vecp(d)) {
        st
    } else {
        let in_b = (n < xa_air_v_ninsts(insts));
        let ins = (if al_truthy(&(in_b)) { xa_air_v_inst_at(insts, n) } else { None });
        let src = (if (al_truthy(&(in_b)) && (!xa_air_inst_src(ins).is_none())) { xa_air_inst_src(ins) } else { (if ((!term.is_none()) && (!xa_air_term_src(term).is_none())) { xa_air_term_src(term) } else { None }) });
        let dns = (if al_truthy(&(in_b)) { xa_dws_dst_names(xa_air_inst_dsts(ins), None) } else { None });
        if (src.is_none() && dns.is_none()) {
            st
        } else {
            vec![
                nth(0, st),
                nth(1, st),
                xa_cmod_upd(
                    nth(2, st),
                    _dbg,
                    xa_dws_dbg_with_ckpts(d, cons(vec![nth(0, st), nth(1, st), src, dns], al_at(d, 2)))
                )
            ]
        }
    }
}

/// Store the freshly lowered AArch64 instruction -> position map `dm` in slot 2 of `cmod`'s `:dbg` vector so the
/// post-peephole pass can attach `xdbg_*` labels without changing `xa-be-a64-emit-fn-body-ex`'s return shape.
pub fn xa_dws_a64_save_map(cmod: Val, dm: Val) -> Val {
    let d = xa_cmod_xcmdbg(cmod);
    if (!vecp(d)) {
        cmod
    } else {
        xa_cmod_upd(cmod, _dbg, xa_dws_dbg_with_ckpts(d, dm))
    }
}

/// True for an AArch64 IR entry that is a label, alignment directive or inline data word rather than an instruction.
pub fn xa_dws_a64_non_ins_p(ins: Val) -> Val {
    if (!pairp(ins)) {
        true
    } else {
        {
            let op = head(ins);
            (
                al_eq(op, sym("lbl")) ||
                (
                    al_eq(op, sym("align8")) ||
                    (
                        al_eq(op, sym("align16")) ||
                        (
                            al_eq(op, sym("align32")) ||
                            (
                                al_eq(op, sym("zeros")) ||
                                (
                                    al_eq(op, sym("u64")) ||
                                    (al_eq(op, sym("u64-lbl")) || (al_eq(op, sym("bytes")) || al_eq(op, sym("air-mark"))))
                                )
                            )
                        )
                    )
                )
            )
        }
    }
}

/// Parse `xdbg_<fn>_<k>_<src>` or `xdbg_<fn>_<k>_<src>_i<id>`: `#(k src inl-id)`, or nil for any other label.
pub fn xa_dws_parse_label(l: Val) -> Val {
    if ((!(stringp(l) && al_truthy(&(xa_dw_prefix_p(l, "xdbg_"))))) ||
        al_truthy(&(xa_dw_prefix_p(l, "xdbg_vs_")))) {
        None
    } else {
        let u2 = xa_dws_last_us(l, al_wrap((l.len() - 1)));
        let has_i = ((u2 > 5) && ((al_wrap((u2 + 2)) < l.len()) && (al_at(l, al_wrap((u2 + 1))) == 105)));
        let inl_id = (if al_truthy(&(has_i)) { xa_dw_digits(l, al_wrap((u2 + 2))) } else { 0 });
        let end_s = (if al_truthy(&(has_i)) { u2 } else { l.len() });
        let us = (if al_truthy(&(has_i)) { xa_dws_last_us(l, al_wrap((u2 - 1))) } else { u2 });
        let uk = (if (us > 0) { xa_dws_last_us(l, al_wrap((us - 1))) } else { -1 });
        if (inl_id.is_none() || (uk < 5)) {
            None
        } else {
            let k = xa_dw_digits(
                (&l[al_wrap((uk + 1))..us] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                0
            );
            let src = xa_dw_digits(
                (&l[al_wrap((us + 1))..end_s] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                0
            );
            if (k.is_none() || src.is_none()) {
                None
            } else {
                vec![k, src, inl_id]
            }
        }
    }
}

/// Parse `xdbg_vs_<fn>_<idx>`: `(fn . idx)`, or nil for any other label.
pub fn xa_dws_parse_vs_label(l: Val) -> Val {
    if (!(stringp(l) && al_truthy(&(xa_dw_prefix_p(l, "xdbg_vs_"))))) {
        None
    } else {
        let u = xa_dws_last_us(l, al_wrap((l.len() - 1)));
        if (u <= 8) {
            None
        } else {
            let idx = xa_dw_digits(l, al_wrap((u + 1)));
            if idx.is_none() {
                None
            } else {
                cons((&l[8..u] /* approximate: byte-string sub, panics off a UTF-8 boundary */), idx)
            }
        }
    }
}

/// Index of the last `_` at or before `i`, or -1.
pub fn xa_dws_last_us(s: Val, i: Val) -> Val {
    if (i < 0) {
        -1
    } else if (al_at(s, i) == 95) {
        i
    } else {
        xa_dws_last_us(s, al_wrap((i - 1)))
    }
}

/// Address -> `#(k src inl-id)` map of the `xdbg_*` statement labels of `lbls` in `[lo, hi)`; at one address the
/// label with the larger k (the later one, which the following bytes belong to) wins.
pub fn xa_dws_label_map(lbls: Val, tbl: Val, lo: Val, hi: Val, m: Val) -> Val {
    if lbls.is_none() {
        m
    } else {
        let l = head(lbls);
        let ks = xa_dws_parse_label(l);
        let a = (if ks.is_none() { None } else { xa_dw_lbl_addr(tbl.get(l)) });
        let old = (if numberp(a) { m.get(a) } else { None });
        xa_dws_label_map(tail(lbls), tbl, lo, hi, if (numberp(a) && (a >= lo) && (a < hi) && (old.is_none() || (al_at(ks, 0) > al_at(old, 0)))) {
            map_put(m, a, ks)
        } else {
            m
        })
    }
}

/// Ascending `(addr . src)` statement rows from the final label table `tbl`, code range `[lo, hi)`.
pub fn xa_dws_label_rows(tbl: Val, lo: Val, hi: Val) -> Val {
    let m = xa_dws_label_map(map_keys(tbl), tbl, lo, hi, HashMap::new());
    xa_dws_rows_of(xa_dwc_isort(map_keys(m)), m, None)
}

/// `(addr . src)` of the ascending addresses `as` from the address -> `#(k src inl-id)` map `m`.
pub fn xa_dws_rows_of(as_: Val, m: Val, acc: Val) -> Val {
    if as_.is_none() {
        reverse(acc)
    } else {
        xa_dws_rows_of(tail(as_), m, cons(cons(head(as_), al_at(m.get(head(as_)), 1)), acc))
    }
}

/// Collect `fn-lbl -> (idx -> addr)` map from `xdbg_vs_<fn>_<idx>` labels in `tbl` within `[lo, hi)`.
pub fn xa_dws_var_starts(lbls: Val, tbl: Val, lo: Val, hi: Val, m: Val) -> Val {
    if lbls.is_none() {
        m
    } else {
        let l = head(lbls);
        let vs = xa_dws_parse_vs_label(l);
        let a = (if vs.is_none() { None } else { xa_dw_lbl_addr(tbl.get(l)) });
        if (numberp(a) && (a >= lo) && (a < hi)) {
            let fn_ = head(vs);
            let sub = m.get(fn_);
            let sub1 = map_put((if mapp(sub) { sub } else { HashMap::new() }), tail(vs), a);
            xa_dws_var_starts(tail(lbls), tbl, lo, hi, map_put(m, fn_, sub1))
        } else {
            xa_dws_var_starts(tail(lbls), tbl, lo, hi, m)
        }
    }
}

/// Build per-function inline span trees from `tbl` and `id->chain` (`inl-map`): returns `fn-start-addr -> tree-list`.
/// Each tree node is `#(callee call-file call-line low-pc high-pc children)`.
pub fn xa_dws_inline_spans(tbl: Val, inl_map: Val, ufs: Val, lo: Val, hi: Val) -> Val {
    if (inl_map.is_none() || (inl_map.len() == 0)) {
        HashMap::new()
    } else {
        let m = xa_dws_label_map(map_keys(tbl), tbl, lo, hi, HashMap::new());
        let as_ = xa_dwc_isort(map_keys(m));
        xa_dws_inl_fns(ufs, as_, m, inl_map, HashMap::new())
    }
}

/// Build inline span trees for each user function record `fs`, advancing through ascending label addresses `as`.
pub fn xa_dws_inl_fns(fs: Val, as_: Val, m: Val, inl_map: Val, acc: Val) -> Val {
    if fs.is_none() {
        acc
    } else {
        let f = head(fs);
        let flo = al_at(f, 0);
        let fhi = al_at(f, 1);
        let as1 = xa_dws_skip_below(as_, flo);
        let segs = xa_dws_fn_inl_segs(as1, fhi, m, inl_map, None);
        let tree = xa_dws_inl_build_level(segs, 0, None);
        xa_dws_inl_fns(tail(fs), as1, m, inl_map, (if tree.is_none() { acc } else { map_put(acc, flo, tree) }))
    }
}

/// Skip addresses strictly below `lo`.
pub fn xa_dws_skip_below(as_: Val, lo: Val) -> Val {
    if (pairp(as_) && (head(as_) < lo)) {
        xa_dws_skip_below(tail(as_), lo)
    } else {
        as_
    }
}

/// Collect `(seg-lo seg-hi chain)` segments inside one function `[flo, fhi)` from ascending label addresses `as`.
pub fn xa_dws_fn_inl_segs(as_: Val, fhi: Val, m: Val, inl_map: Val, acc: Val) -> Val {
    if (as_.is_none() || (head(as_) >= fhi)) {
        reverse(acc)
    } else {
        let a = head(as_);
        let nxt = (if (pairp(tail(as_)) && (head(tail(as_)) < fhi)) { head(tail(as_)) } else { fhi });
        let id = al_at(m.get(a), 2);
        let ch = (if (id > 0) { inl_map.get(id) } else { None });
        xa_dws_fn_inl_segs(tail(as_), fhi, m, inl_map, (if (a < nxt) { cons(vec![a, nxt, ch], acc) } else { acc }))
    }
}

/// Build nested inline children at `depth` (capped at depth 8 so nesting always terminates cleanly).
pub fn xa_dws_inl_build_kids(gsegs: Val, depth: Val) -> Val {
    if (depth >= 8) {
        None
    } else {
        xa_dws_inl_build_level(gsegs, depth, None)
    }
}

/// Group contiguous segments at inline depth `depth` into `#(callee call-file call-line lo hi children)` nodes.
pub fn xa_dws_inl_build_level(segs: Val, depth: Val, acc: Val) -> Val {
    if segs.is_none() {
        reverse(acc)
    } else {
        let s = head(segs);
        let ch = al_at(s, 2);
        let frame = xa_dws_nth_or_nil(ch, depth);
        if frame.is_none() {
            xa_dws_inl_build_level(tail(segs), depth, acc)
        } else {
            let grp = xa_dws_take_same_frame(segs, depth, frame, None);
            let gsegs = head(grp);
            let rest = tail(grp);
            let glo = al_at(head(gsegs), 0);
            let ghi = al_at(xa_dw_last(gsegs), 1);
            let kids = xa_dws_inl_build_kids(gsegs, al_wrap((depth + 1)));
            let cpos = nth(1, frame);
            xa_dws_inl_build_level(rest, depth, if (glo < ghi) {
                cons(vec![head(frame), xa_dws_src_file(cpos), xa_dws_src_line(cpos), glo, ghi, kids], acc)
            } else {
                acc
            })
        }
    }
}

/// Element `n` of list `xs`, or nil if out of range.
pub fn xa_dws_nth_or_nil(xs: Val, n: Val) -> Val {
    if xs.is_none() {
        None
    } else if (n == 0) {
        head(xs)
    } else {
        xa_dws_nth_or_nil(tail(xs), al_wrap((n - 1)))
    }
}

/// Take leading contiguous segments in `segs` whose frame at `depth` equals `frame`: `(taken . remaining)`.
pub fn xa_dws_take_same_frame(segs: Val, depth: Val, frame: Val, acc: Val) -> Val {
    if segs.is_none() {
        cons(reverse(acc), None)
    } else {
        let s = head(segs);
        if ((xa_dws_nth_or_nil(al_at(s, 2), depth) == frame) &&
            (acc.is_none() || (al_at(head(acc), 1) == al_at(s, 0)))) {
            xa_dws_take_same_frame(tail(segs), depth, frame, cons(s, acc))
        } else {
            cons(reverse(acc), segs)
        }
    }
}

