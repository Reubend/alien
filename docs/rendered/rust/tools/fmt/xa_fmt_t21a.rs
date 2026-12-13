// [Alien pure view (rust) | 6 fns, 0 structs | 1 effectful]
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

/// Construct a rebuilt newtype CST list node tagged `'t21a-newtype` for custom layout emission.
// local
fn xaf_t21a_mk_node(items: Val, trail: Val) -> Val {
    vec![sym("list"), items, trail, -1, -1, -1, sym("t21a-newtype")]
}

/// Register a newtype's type name and generated helper names (`make-<n>`, `<n>-p`, `<n>-<field>`, `<n>-with-<field>`) in topdefs.
pub fn xaf_t21a_add_newtype_defs(sn: String, r2: Val, topdefs: XafStrset) -> XafStrset {
    let f_str = if (pairp(r2) && pairp(tail(r2))) {
        {
            let fn_ = xaf_sym_low(xaf_item_node(head(tail(r2))));
            if fn_.is_none() {
                "val"
            } else {
                fn_
            }
        }
    } else {
        "val"
    };
    let t1 = map_put(map_put(map_put(topdefs, sn, true), concat("make-", sn), true), concat(sn, "-p"), true);
    map_put(map_put(t1, concat(sn, "-", f_str), true), concat(sn, "-with-", f_str), true)
}

/// Render a comment-free item inline at `col` within bounded single-line budget, or nil when multiline or over budget.
// local
fn xaf_t21a_inline_item(src: String, it: Vec<Val>, col: i64) -> Val {
    if ((!xaf_item_triv(it).is_none()) || (xaf_item_eol(it).len() > 0)) {
        None
    } else {
        xaf_try_emit_single(src, xaf_item_node(it), col, -1)
    }
}

/// Emit a `(newtype Hdr Base [field])` node: one line when it fits (<= 88 cols), else header + base then field.
pub fn xaf_t21a_emit_newtype(src: String, nd: Vec<Val>, hd_s: String, args: Vec<Vec<Val>>, trail: Val, col: i64) -> String {
    let n = xaf_list_len(args);
    if ((n < 2) || (n > 3)) {
        xaf_emit_close(
            concat("(", hd_s, if args.is_none() {
                ""
            } else {
                concat("\n", xaf_emit_lines_loop(src, args, al_wrap((col + 2)), None))
            }),
            trail,
            al_wrap((col + 2))
        )
    } else {
        let hdr_it = head(args);
        let base_it = head(tail(args));
        let has_f = (n == 3);
        let f_it = (if al_truthy(&(has_f)) { nth(2, args) } else { None });
        let hcol = al_wrap((col + al_wrap((hd_s.len() + 2))));
        let hdr_inl = xaf_t21a_inline_item(src, hdr_it, hcol);
        let bcol = if hdr_inl.is_none() {
            al_wrap((col + 2))
        } else {
            al_wrap((hcol + al_wrap((hdr_inl.len() + 1))))
        };
        let base_inl = (if hdr_inl.is_none() { None } else { xaf_t21a_inline_item(src, base_it, bcol) });
        let fcol = if base_inl.is_none() {
            al_wrap((col + 2))
        } else {
            al_wrap((bcol + al_wrap((base_inl.len() + 1))))
        };
        let f_inl = if (al_truthy(&(has_f)) && (!base_inl.is_none())) {
            xaf_t21a_inline_item(src, f_it, fcol)
        } else {
            None
        };
        let one_line = (if (!trail.is_none()) { None } else { (if (hdr_inl.is_none() || base_inl.is_none()) { None } else { (if (al_truthy(&(has_f)) && f_inl.is_none()) { None } else { {
            let s = if al_truthy(&(has_f)) {
                concat("(", hd_s, " ", hdr_inl, " ", base_inl, " ", f_inl, ")")
            } else {
                concat("(", hd_s, " ", hdr_inl, " ", base_inl, ")")
            };
            if (al_wrap((col + s.len())) <= 88) {
                s
            } else {
                None
            }
        } }) }) });
        if (!one_line.is_none()) {
            one_line
        } else if (al_truthy(&(has_f)) &&
            (!hdr_inl.is_none()) &&
            (!base_inl.is_none()) &&
            (al_wrap((col + al_wrap((hd_s.len() + al_wrap((hdr_inl.len() + al_wrap((base_inl.len() + 4)))))))) <= 88)) {
            xaf_emit_close(
                concat("(", hd_s, " ", hdr_inl, " ", base_inl, "\n", xaf_emit_lines_loop(src, vec![f_it], al_wrap((col + 2)), None)),
                trail,
                al_wrap((col + 2))
            )
        } else if (!hdr_inl.is_none()) {
            xaf_emit_close(
                concat("(", hd_s, " ", hdr_inl, "\n", xaf_emit_lines_loop(src, tail(args), al_wrap((col + 2)), None)),
                trail,
                al_wrap((col + 2))
            )
        } else {
            xaf_emit_close(
                concat("(", hd_s, "\n", xaf_emit_lines_loop(src, args, al_wrap((col + 2)), None)),
                trail,
                al_wrap((col + 2))
            )
        }
    }
}

/// Transform a `(newtype Hdr Base [field])` declaration: transform its base type and canonicalize layout when needed.
pub fn xaf_t21a_xform_newtype(nd: Vec<Val>, items: Vec<Vec<Val>>, bound: HashMap<Val, Val>, flags: Vec<Val>) -> Val {
    let n = xaf_list_len(items);
    if ((n < 3) || (n > 4)) {
        (None, nd)
    } else {
        let hd_it = head(items);
        let hdr_it = head(tail(items));
        let base_it = nth(2, items);
        let hdr_nd = xaf_item_node(hdr_it);
        let b1 = if (al_eq(al_at(hdr_nd, 0), sym("list")) &&
                pairp(al_at(hdr_nd, 1)) &&
                pairp(tail(al_at(hdr_nd, 1)))) {
            map_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(
                tail(al_at(hdr_nd, 1)),
                al_map_get_or(bound, "__xaf_fn_tparams__", HashMap::new())
            ))
        } else {
            bound
        };
        let (bchg, bnd2) = xaf_xform_type_node(xaf_item_node(base_it), b1, flags);
        let base_it2 = (if al_truthy(&(bchg)) { xaf_item_with_node(base_it, bnd2) } else { base_it });
        let items2 = if (n == 4) {
            vec![hd_it, hdr_it, base_it2, nth(3, items)]
        } else {
            vec![hd_it, hdr_it, base_it2]
        };
        let cand = xaf_t21a_mk_node(items2, al_at(nd, 2));
        let src = al_map_get_or(bound, "__xaf_src__", "");
        let st = xaf_node_start(nd);
        let en = xaf_node_end(nd);
        if (al_truthy(&(bchg)) || (st < 0) || (src.len() == 0)) {
            (true, cand)
        } else {
            let col = xaf_node_col(nd);
            let hd_s = xaf_emit_node(src, xaf_item_node(hd_it), al_wrap((col + 1)));
            let emitted = xaf_t21a_emit_newtype(src, cand, hd_s, tail(items2), al_at(nd, 2), col);
            if (emitted == (&src[st..en] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) {
                (None, nd)
            } else {
                (true, cand)
            }
        }
    }
}

/// Exercise one-line fitting, header+base then field wrapping, module nesting, `->>` guard, and idempotence for newtype.
// !caps: (!io !fs !exec)
pub fn xaf_run_wave_t21a_self_tests() -> Val {
    let flags = vec![true, true, true, true, None, None];
    xaf_all_pass(
        xaf_st_case(
            "t21a-newtype-collapse-short",
            concat("(newtype UserId\n", "  i64)\n", "(newtype Price\n", "  f64\n", "  amount)\n"),
            concat("(newtype UserId i64)\n", "(newtype Price f64 amount)\n"),
            flags
        ),
        xaf_st_unchanged(
            "t21a-newtype-one-line-and-module",
            concat("(newtype UserId i64)\n", "(newtype (Id a) i64)\n", "(newtype (Cb !e) (fn (i64) i64 !e))\n", "(newtype Port (i64 p (and (>= p 1) (<= p 65535))))\n", "(newtype Buf (!vec i64))\n", "(module acct\n", "  (export UserId make-userid userid-val)\n", "  (newtype UserId i64))\n"),
            flags
        ),
        xaf_st_case(
            "t21a-newtype-wrap-field-over-88",
            "(newtype AccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999))) transaction-id)\n",
            concat("(newtype AccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999)))\n", "  transaction-id)\n"),
            flags
        ),
        xaf_st_case(
            "t21a-newtype-wrap-base-and-field-over-88",
            "(newtype VeryLongAccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999999))) transaction-id)\n",
            concat("(newtype VeryLongAccountTransactionIdentifier\n", "  (i64 p (and (>= p 1) (<= p 999999999999)))\n", "  transaction-id)\n"),
            flags
        ),
        {
            let s1 = concat("(newtype AccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999)))\n", "  transaction-id)\n");
            let ok_idem = xaf_st_unchanged("t21a-newtype-wrap-idempotent", s1, flags);
            let ok_bad = xaf_thread_bad_head_p("newtype");
            print(concat((if al_truthy(&(ok_bad)) { "  [PASS] " } else { "[FAIL] " }), "t21a-newtype-thread-bad-head"));
            (if al_truthy(&(ok_idem)) { ok_bad } else { None })
        }
    )
}

