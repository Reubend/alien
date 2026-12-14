// [Alien pure view (rust) | 95 fns, 0 structs | 0 effectful]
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
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Parse AIR module text src and return its function named fname (or the first function when fname is "").
pub fn xa_be_leaf_st_fn(src: Val, fname: Val) -> Val {
    let pr = xa_air_parse_str(src);
    if al_truthy(&(xa_air_err_p(pr))) {
        panic!("{}", concat("xa-be-leaf-st-fn: AIR parse failed: ", tail(pr).to_string()));
    } else {
        xa_be_leaf_st_pick(xa_air_mod_funcs(tail(pr)), fname)
    }
}

pub fn xa_be_leaf_st_pick(fs: Val, fname: Val) -> Val {
    if fs.is_none() {
        panic!("{}", concat("xa-be-leaf-st-fn: no function ", fname));
    } else if ((fname == "") || (xa_air_fn_name(head(fs)).to_string() == fname)) {
        head(fs)
    } else {
        xa_be_leaf_st_pick(tail(fs), fname)
    }
}

/// Seeds map from an alist `((pname . tag) ...)`.
pub fn xa_be_leaf_st_seeds(al: Val, m: Val) -> Val {
    if al.is_none() {
        m
    } else {
        xa_be_leaf_st_seeds(tail(al), map_put(m, head(head(al)), xa_be_leaf_iv_seed(tail(head(al)))))
    }
}

/// Development probe: analyze function fname of AIR text src under seeds alist; returns one row per block
/// `(name reached decision)` followed by the AV of every key in keys.
pub fn xa_be_leaf_st_iv_probe(src: Val, fname: Val, seeds: Val, keys: Val) -> Val {
    let fn_ = xa_be_leaf_st_fn(src, fname);
    let st = xa_be_leaf_iv_analyze(fn_, xa_be_leaf_st_seeds(seeds, HashMap::new()));
    if al_eq(st, sym("fail")) {
        sym("fail")
    } else {
        vec![xa_be_leaf_st_rows(st, st.get("cfg").get("blks"), 0, None), xa_be_leaf_st_keys(st, keys, None)]
    }
}

pub fn xa_be_leaf_st_rows(st: Val, blks: Val, b: Val, acc: Val) -> Val {
    if (b >= xa_air_v_nblks(blks)) {
        reverse(acc)
    } else {
        xa_be_leaf_st_rows(st, blks, al_wrap((b + 1)), cons(
            vec![
                xa_air_blk_name(xa_air_v_blk_at(blks, b)),
                xa_be_leaf_iv_reached_p(st, b),
                xa_be_leaf_iv_decision(st, b)
            ],
            acc
        ))
    }
}

pub fn xa_be_leaf_st_keys(st: Val, ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        xa_be_leaf_st_keys(st, tail(ks), cons(cons(head(ks), xa_be_leaf_iv_base(st, head(ks))), acc))
    }
}

/// Check each case `(name actual expected)`, raising on the first mismatch; returns the number checked.
pub fn xa_be_leaf_st_loop(who: Val, cases: Val, n: Val) -> Val {
    if cases.is_none() {
        n
    } else if (nth(1, head(cases)) == nth(2, head(cases))) {
        xa_be_leaf_st_loop(who, tail(cases), al_wrap((n + 1)))
    } else {
        panic!("{}", concat(who, ": case ", nth(0, head(cases)), " got ", (nth(1, head(cases))).to_string(), " want ", (nth(2, head(cases))).to_string()));
    }
}

/// Run the unified pipeline on fixture text src (first function) for C params cps and C return cret.
pub fn xa_be_leaf_st_unify(src: Val, cps: Val, cret: Val) -> Val {
    xa_be_leaf_unify(xa_be_leaf_st_fn(src, ""), cps, cret)
}

/// Number of `(trap "leaf_bail")` blocks of AIR function f.
pub fn xa_be_leaf_st_nbail(f: Val) -> Val {
    xa_be_leaf_st_nbail_b(xa_air_fn_blocks(f), 0, 0)
}

pub fn xa_be_leaf_st_nbail_b(bs: Val, i: Val, n: Val) -> Val {
    if (i >= xa_air_v_nblks(bs)) {
        n
    } else {
        xa_be_leaf_st_nbail_b(bs, al_wrap((i + 1)), if al_truthy(&(xa_be_leaf_rw_bail_term_p(xa_air_blk_term(xa_air_v_blk_at(bs, i))))) {
            al_wrap((n + 1))
        } else {
            n
        })
    }
}

/// True when AIR function f contains opcode op (and, when attr is non-nil, carrying that instruction attribute).
pub fn xa_be_leaf_st_has_op_p(f: Val, op: Val, attr: Val) -> Val {
    xa_be_leaf_st_has_op_b(xa_air_fn_blocks(f), 0, op, attr)
}

pub fn xa_be_leaf_st_has_op_b(bs: Val, i: Val, op: Val, attr: Val) -> Val {
    if (i >= xa_air_v_nblks(bs)) {
        None
    } else if al_truthy(&(xa_be_leaf_st_has_op_is(xa_air_blk_insts(xa_air_v_blk_at(bs, i)), 0, op, attr))) {
        true
    } else {
        xa_be_leaf_st_has_op_b(bs, al_wrap((i + 1)), op, attr)
    }
}

pub fn xa_be_leaf_st_has_op_is(is: Val, k: Val, op: Val, attr: Val) -> Val {
    if (k >= xa_air_v_ninsts(is)) {
        None
    } else if al_truthy(&({
        let x = xa_air_v_inst_at(is, k);
        (
            (xa_air_inst_op(x).to_string() == op) &&
            (attr.is_none() || (!((xa_air_v_get_attr(xa_air_inst_attrs(x), attr)).is_none())))
        )
    })) {
        true
    } else {
        xa_be_leaf_st_has_op_is(is, al_wrap((k + 1)), op, attr)
    }
}

/// Rules of a script, in order.
pub fn xa_be_leaf_st_rules(sc: Val) -> Val {
    xa_be_leaf_st_rules_acc(sc, None)
}

pub fn xa_be_leaf_st_rules_acc(sc: Val, acc: Val) -> Val {
    if sc.is_none() {
        reverse(acc)
    } else {
        xa_be_leaf_st_rules_acc(tail(sc), cons((nth(1, head(sc))).to_string(), acc))
    }
}

/// Summary of a unified result: `(tags rets nbail)` or 'decline.
pub fn xa_be_leaf_st_sum(r: Val) -> Val {
    if r.is_none() {
        sym("decline")
    } else {
        vec![
            xa_be_leaf_ub_tag_list(xa_air_fn_params(nth(1, r)), nth(3, r)),
            xa_air_fn_rets(nth(1, r)),
            xa_be_leaf_st_nbail(nth(1, r))
        ]
    }
}

/// Fixture text with every occurrence of old replaced by new (exactly one occurrence required).
pub fn xa_be_leaf_st_mut(src: Val, old: Val, new: Val) -> Val {
    let k = string_find(src, old, 0);
    if ((k < 0) || (string_find(src, old, al_wrap((k + 1))) >= 0)) {
        panic!("{}", concat("xa-be-leaf-st-mut: pattern not unique: ", old));
    } else {
        concat((&src[0..k] /* approximate: byte-string sub, panics off a UTF-8 boundary */), new, (&src[al_wrap((k + old.len()))..src.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    }
}

/// Loop fixture: header hd with val word x from init (h.const k0), step (i 8), bound (l.lt w (i 800)), and an `i64`
/// lockstep parameter q from (i 0) stepping (i 32).
pub fn xa_be_leaf_st_loop_src(k0: Val) -> Val {
    concat("(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i ", k0.to_string(), ")))", " (jump hd z (i 0))) (block hd ((x val) (q i64)) (= (w i64) (l.val.bits x)) (= (c b1) (l.lt w (i 800)))", " (br c body done)) (block body () (= (w2 i64) (l.add w (i 8))) (= (x2 val) (l.fix.word w2))", " (= (q2 i64) (l.add q (i 32))) (= (qq i64) (l.add q (i 1))) (jump hd x2 q2)) (block done () (ret x))))")
}

/// Self-tail loop into the entry block (synthetic entry edge): parameter x enters from the C call and steps by 8.
pub fn xa_be_leaf_st_entry_loop_src() -> Val {
    concat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))", " (= (c b1) (l.lt w (i 800))) (br c body done)) (block body () (= (w2 i64) (l.add w (i 8)))", " (= (x2 val) (l.fix.word w2)) (jump entry x2)) (block done () (ret x))))")
}

/// Decreasing counted loop: x from 800 stepping -8 while `(l.gt w 0)`.
pub fn xa_be_leaf_st_dec_loop_src() -> Val {
    concat("(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i 100))) (jump hd z))", " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.gt w (i 0))) (br c body done))", " (block body () (= (w2 i64) (l.add w (i -8))) (= (x2 val) (l.fix.word w2)) (jump hd x2)) (block done () (ret x))))")
}

/// Unmatched loop (multiplicative step): the header parameter widens to top under the budget.
pub fn xa_be_leaf_st_mul_loop_src() -> Val {
    concat("(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (jump hd (i 1)))", " (block hd ((x i64)) (= (c b1) (l.lt x (i 800))) (br c body done))", " (block body () (= (x2 i64) (l.mul x (i 3))) (jump hd x2)) (block done () (ret n))))")
}

/// Irreducible CFG: two blocks a/b each entered from entry and from each other.
pub fn xa_be_leaf_st_irred_src() -> Val {
    concat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))", " (= (c b1) (l.eq w (i 0))) (br c a b)) (block a () (= (c2 b1) (l.eq w (i 8))) (br c2 b out))", " (block b () (= (c3 b1) (l.eq w (i 16))) (br c3 a out)) (block out () (ret x))))")
}

/// AV of key k at block named bn of analysis st, as `(lo hi z)`.
pub fn xa_be_leaf_st_av(st: Val, bn: Val, k: Val) -> Val {
    let v = xa_be_leaf_iv_at(st, xa_be_leaf_iv_bidx(st, bn), vec![sym("var"), k]);
    vec![xa_be_leaf_iv_lo(v), xa_be_leaf_iv_hi(v), xa_be_leaf_iv_z(v)]
}

/// Analyze AIR text src with seeds alist.
pub fn xa_be_leaf_st_an(src: Val, seeds: Val) -> Val {
    xa_be_leaf_iv_analyze(xa_be_leaf_st_fn(src, ""), xa_be_leaf_st_seeds(seeds, HashMap::new()))
}

/// Interval-domain unit cases.
pub fn xa_be_leaf_st_iv_cases_a() -> Val {
    let two63 = 9223372036854775808i128;
    let two64 = 18446744073709551616i128;
    let top = xa_be_leaf_iv_top();
    vec![
        vec!["4k-imm-2^63-s", xa_be_leaf_iv_lo(xa_be_leaf_iv_const(two63)), (0 - two63)],
        vec!["4k-imm-2^63-u", xa_be_leaf_iv_ulo(xa_be_leaf_iv_const(two63)), two63],
        vec![
            "4k-imm-2^64-zero-word",
            vec![xa_be_leaf_iv_lo(xa_be_leaf_iv_const(two64)), xa_be_leaf_iv_z(xa_be_leaf_iv_const(two64))],
            vec![0, true]
        ],
        vec![
            "4k-raw-lt-2^63-0-folds-true",
            xa_be_leaf_iv_cmp_eval("l.lt", xa_be_leaf_iv_const(two63), xa_be_leaf_iv_const(0)),
            sym("true")
        ],
        vec![
            "4k-ult-2^63-0-folds-false",
            xa_be_leaf_iv_cmp_eval("l.ult", xa_be_leaf_iv_const(two63), xa_be_leaf_iv_const(0)),
            sym("false")
        ],
        vec![
            "4h-shl-count-64-top",
            xa_be_leaf_iv_top_p(
                xa_be_leaf_iv_xfer(
                    "l.shl",
                    xa_be_leaf_iv_const(1),
                    None,
                    vec![sym("var"), "x"],
                    vec![sym("imm-i"), 64],
                    "i64"
                )
            ),
            true
        ],
        vec![
            "4h-shl-count-65-top",
            xa_be_leaf_iv_top_p(
                xa_be_leaf_iv_xfer(
                    "l.shl",
                    xa_be_leaf_iv_const(1),
                    None,
                    vec![sym("var"), "x"],
                    vec![sym("imm-i"), 65],
                    "i64"
                )
            ),
            true
        ],
        vec![
            "4h-shr-count-neg64-top",
            xa_be_leaf_iv_top_p(
                xa_be_leaf_iv_xfer(
                    "l.shr",
                    xa_be_leaf_iv_const(8),
                    None,
                    vec![sym("var"), "x"],
                    vec![sym("imm-i"), -64],
                    "i64"
                )
            ),
            true
        ],
        vec![
            "shl-3-low3-zero",
            xa_be_leaf_iv_z(
                xa_be_leaf_iv_xfer(
                    "l.shl",
                    xa_be_leaf_iv_const(5),
                    None,
                    vec![sym("var"), "x"],
                    vec![sym("imm-i"), 3],
                    "i64"
                )
            ),
            true
        ],
        vec![
            "shl-2-no-z",
            xa_be_leaf_iv_z(
                xa_be_leaf_iv_xfer(
                    "l.shl",
                    xa_be_leaf_iv_const(5),
                    None,
                    vec![sym("var"), "x"],
                    vec![sym("imm-i"), 2],
                    "i64"
                )
            ),
            None
        ],
        vec![
            "hconst-2^60-bigint-top",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_hconst(vec![sym("imm-i"), 1152921504606846976], "val")),
            true
        ],
        vec![
            "hconst-in-range-8n",
            xa_be_leaf_iv_lo(xa_be_leaf_iv_hconst(vec![sym("imm-i"), -5], "val")),
            -40
        ],
        vec![
            "hconst-imm-t-sym-t",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_hconst(vec![sym("imm-t")], "val")),
            true
        ],
        vec!["hconst-nil-word-7", xa_be_leaf_iv_lo(xa_be_leaf_iv_hconst(vec![sym("imm-nil")], "val")), 7],
        vec![
            "add-signed-wrap-top",
            xa_be_leaf_iv_hi(
                xa_be_leaf_iv_xfer(
                    "l.add",
                    xa_be_leaf_iv_const((two63 - 1)),
                    xa_be_leaf_iv_const(1),
                    vec![sym("var"), "a"],
                    vec![sym("var"), "b"],
                    "i64"
                )
            ),
            (two63 - 1)
        ],
        vec![
            "add-unsigned-exact",
            xa_be_leaf_iv_uhi(
                xa_be_leaf_iv_xfer(
                    "l.add",
                    xa_be_leaf_iv_const((two63 - 1)),
                    xa_be_leaf_iv_const(1),
                    vec![sym("var"), "a"],
                    vec![sym("var"), "b"],
                    "i64"
                )
            ),
            two63
        ],
        vec![
            "and-z-mask-7-zero",
            xa_be_leaf_iv_hi(
                xa_be_leaf_iv_xfer(
                    "l.and",
                    xa_be_leaf_iv_seed("tagged-61-signed"),
                    xa_be_leaf_iv_const(7),
                    vec![sym("var"), "a"],
                    vec![sym("imm-i"), 7],
                    "i64"
                )
            ),
            0
        ],
        vec![
            "mul-const-range",
            vec![
                xa_be_leaf_iv_lo(
                    xa_be_leaf_iv_mul(
                        xa_be_leaf_iv_norm(1, 3, 1, 3, None),
                        xa_be_leaf_iv_const(8),
                        vec![sym("var"), "x"],
                        vec![sym("imm-i"), 8]
                    )
                ),
                xa_be_leaf_iv_hi(
                    xa_be_leaf_iv_mul(
                        xa_be_leaf_iv_norm(1, 3, 1, 3, None),
                        xa_be_leaf_iv_const(8),
                        vec![sym("var"), "x"],
                        vec![sym("imm-i"), 8]
                    )
                )
            ],
            vec![8, 24]
        ],
        vec![
            "ovf-fits-flag-false",
            xa_be_leaf_iv_ovf_fits_p(
                "l.add.ovf",
                xa_be_leaf_iv_norm(0, 2040, 0, 2040, true),
                xa_be_leaf_iv_norm(0, (xa_be_leaf_iv_pow2(35) - 8), 0, (xa_be_leaf_iv_pow2(35) - 8), true)
            ),
            true
        ],
        vec![
            "ovf-tagged-61-plus-8-unknown",
            xa_be_leaf_iv_ovf_fits_p(
                "l.add.ovf",
                xa_be_leaf_iv_seed("tagged-61-signed"),
                xa_be_leaf_iv_const(8)
            ),
            None
        ],
        vec![
            "sar-floor-negative",
            xa_be_leaf_iv_lo(
                xa_be_leaf_iv_xfer(
                    "l.sar",
                    xa_be_leaf_iv_norm(-9, -1, 0, xa_be_leaf_iv_umax(), None),
                    None,
                    vec![sym("var"), "x"],
                    vec![sym("imm-i"), 3],
                    "i64"
                )
            ),
            -2
        ],
        vec![
            "bridge-signed-nonneg-to-u",
            xa_be_leaf_iv_uhi(xa_be_leaf_iv_norm(0, 5, 0, xa_be_leaf_iv_umax(), None)),
            5
        ],
        vec![
            "bridge-unsigned-small-to-s",
            xa_be_leaf_iv_lo(xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), 3, 9, None)),
            3
        ],
        vec![
            "z-eq-6-folds-false",
            xa_be_leaf_iv_cmp_eval("l.eq", xa_be_leaf_iv_seed("tagged-56-ptr"), xa_be_leaf_iv_const(6)),
            sym("false")
        ],
        vec!["seed-raw-u64-mod-no-z", xa_be_leaf_iv_z(xa_be_leaf_iv_seed("raw-u64-mod")), None],
        vec![
            "umulh-bound",
            xa_be_leaf_iv_uhi(
                xa_be_leaf_iv_xfer(
                    "l.umulh",
                    xa_be_leaf_iv_norm(0, 3, 0, 3, None),
                    xa_be_leaf_iv_norm(0, 5, 0, 5, None),
                    vec![sym("var"), "a"],
                    vec![sym("var"), "b"],
                    "i64"
                )
            ),
            0
        ],
        vec![
            "zext-i8",
            xa_be_leaf_iv_hi(xa_be_leaf_iv_xfer("l.zext", top, None, vec![sym("var"), "b"], None, "i8")),
            255
        ],
        vec![
            "sext-i32",
            xa_be_leaf_iv_lo(xa_be_leaf_iv_xfer("l.sext", top, None, vec![sym("var"), "b"], None, "i32")),
            (0 - xa_be_leaf_iv_pow2(31))
        ]
    ]
}

/// Interval-domain CFG cases: counted loop (f), lockstep (g), zero-trip guard, synthetic entry edge, reducibility,
/// and the containment-checked post-fixpoint against forged states.
pub fn xa_be_leaf_st_iv_cases_b() -> Val {
    let st = xa_be_leaf_st_an(xa_be_leaf_st_loop_src(0), vec![cons("n", "tagged-61-signed")]);
    let zt = xa_be_leaf_st_an(xa_be_leaf_st_loop_src(1000), vec![cons("n", "tagged-61-signed")]);
    let se = xa_be_leaf_st_an(xa_be_leaf_st_entry_loop_src(), vec![cons("x", "tagged-61-signed")]);
    let hd = xa_be_leaf_iv_bidx(st, "hd");
    vec![
        vec!["f-header-word", xa_be_leaf_st_av(st, "hd", "x"), vec![0, 800, true]],
        vec!["f-continuation-edge", xa_be_leaf_st_av(st, "body", "w"), vec![0, 792, true]],
        vec!["g-lockstep-header", xa_be_leaf_st_av(st, "hd", "q"), vec![0, 3200, true]],
        vec!["g-lockstep-continuation", xa_be_leaf_st_av(st, "body", "q"), vec![0, 3168, true]],
        vec!["g-step-1-derived", xa_be_leaf_st_av(st, "body", "qq"), vec![1, 3169, None]],
        vec!["f-exit-refined", xa_be_leaf_st_av(st, "done", "x"), vec![800, 800, true]],
        vec![
            "zero-trip-decision-exit",
            xa_be_leaf_iv_decision(zt, xa_be_leaf_iv_bidx(zt, "hd")),
            sym("false")
        ],
        vec![
            "zero-trip-body-unreachable",
            xa_be_leaf_iv_reached_p(zt, xa_be_leaf_iv_bidx(zt, "body")),
            None
        ],
        vec!["zero-trip-header-entry-hull", xa_be_leaf_st_av(zt, "hd", "x"), vec![8000, 8000, true]],
        vec!["zero-trip-q-entry-hull", xa_be_leaf_st_av(zt, "hd", "q"), vec![0, 0, true]],
        vec![
            "synthetic-entry-edge-header",
            xa_be_leaf_st_av(se, "entry", "x"),
            vec![xa_be_leaf_iv_smin(), (xa_be_leaf_iv_p63() - 8), true]
        ],
        vec![
            "synthetic-entry-edge-cont",
            xa_be_leaf_iv_hi(xa_be_leaf_iv_at(se, xa_be_leaf_iv_bidx(se, "body"), vec![sym("var"), "w"])),
            792
        ],
        vec![
            "irreducible-declines",
            xa_be_leaf_st_an(xa_be_leaf_st_irred_src(), vec![cons("x", "tagged-61-signed")]),
            sym("fail")
        ],
        vec!["post-fixpoint-accepts-converged", xa_be_leaf_iv_chk_all(st, st.get("rpo")), true],
        vec![
            "post-fixpoint-rejects-narrowed-header",
            xa_be_leaf_iv_chk_all(
                map_put(st, "vals", map_put(st.get("vals"), "x", xa_be_leaf_iv_norm(0, 792, 0, 792, true))),
                st.get("rpo")
            ),
            None
        ],
        vec![
            "post-fixpoint-rejects-missing-latch",
            xa_be_leaf_iv_chk_all(
                map_put(st, "vals", map_put(st.get("vals"), "q", xa_be_leaf_iv_norm(0, 0, 0, 0, true))),
                st.get("rpo")
            ),
            None
        ],
        vec![
            "post-fixpoint-rejects-bot-header",
            xa_be_leaf_iv_chk_all(map_put(st, "vals", map_put(st.get("vals"), "x", sym("bot"))), st.get("rpo")),
            None
        ],
        vec![
            "norm-never-forms-inverted",
            xa_be_leaf_iv_norm(9, 3, 0, xa_be_leaf_iv_umax(), None),
            sym("bot")
        ],
        vec!["reach-header", xa_be_leaf_iv_reached_p(st, hd), true],
        vec![
            "f-decreasing-header",
            xa_be_leaf_st_av(xa_be_leaf_st_an(xa_be_leaf_st_dec_loop_src(), vec![cons("n", "tagged-61-signed")]), "hd", "x"),
            vec![0, 800, true]
        ],
        vec![
            "f-decreasing-continuation",
            xa_be_leaf_st_av(xa_be_leaf_st_an(xa_be_leaf_st_dec_loop_src(), vec![cons("n", "tagged-61-signed")]), "body", "w"),
            vec![8, 800, true]
        ],
        vec![
            "unmatched-loop-widens-top-s",
            xa_be_leaf_iv_hi(
                xa_be_leaf_iv_base(
                    xa_be_leaf_st_an(xa_be_leaf_st_mul_loop_src(), vec![cons("n", "tagged-61-signed")]),
                    "x"
                )
            ),
            xa_be_leaf_iv_smax()
        ]
    ]
}

/// Item 1 (ctz/clz/popcnt bounds) and Item 2 (l.sar/l.shr 3 back-propagation under Z=true) unit cases.
pub fn xa_be_leaf_st_p2b_iv_cases() -> Val {
    let top = xa_be_leaf_iv_top();
    let z0 = xa_be_leaf_iv_const(0);
    let pos = xa_be_leaf_iv_norm(1, 100, 1, 100, None);
    let neg = xa_be_leaf_iv_norm(-10, -1, 0, xa_be_leaf_iv_umax(), None);
    let sar_src = concat("(air-module m (func f ((p val)) -> (val)", " (block entry ((p val)) (= (w i64) (l.val.bits p)) (= (s i64) (l.sar w (i 3))) (jump j s))", " (block j ((u i64)) (= (c b1) (l.eq u (i 0))) (br c tz nz))", " (block tz () (ret p)) (block nz () (ret p))))");
    let shr_src = concat("(air-module m (func f ((p val)) -> (val)", " (block entry ((p val)) (= (w i64) (l.val.bits p)) (= (s i64) (l.shr w (i 3)))", " (= (c b1) (l.eq s (i 0))) (br c tz nz))", " (block tz () (ret p)) (block nz () (ret p))))");
    let noz_src = concat("(air-module m (func f ((w i64)) -> (i64)", " (block entry ((w i64)) (= (s i64) (l.sar w (i 3))) (= (c b1) (l.eq s (i 0))) (br c tz nz))", " (block tz () (ret w)) (block nz () (ret w))))");
    let st_sar = xa_be_leaf_st_an(sar_src, vec![cons("p", "tagged-56-ptr")]);
    let st_shr = xa_be_leaf_st_an(shr_src, vec![cons("p", "tagged-56-ptr")]);
    let st_noz = xa_be_leaf_st_an(noz_src, vec![cons("w", "raw-u64-mod")]);
    let ctz_top = xa_be_leaf_iv_xfer("l.ctz", top, None, vec![sym("var"), "x"], None, "i64");
    let ctz_z0 = xa_be_leaf_iv_xfer("l.ctz", z0, None, vec![sym("var"), "x"], None, "i64");
    let ctz_pos = xa_be_leaf_iv_xfer("l.ctz", pos, None, vec![sym("var"), "x"], None, "i64");
    let ctz_neg = xa_be_leaf_iv_xfer("l.ctz", neg, None, vec![sym("var"), "x"], None, "i64");
    let clz_top = xa_be_leaf_iv_xfer("l.clz", top, None, vec![sym("var"), "x"], None, "i64");
    let clz_z0 = xa_be_leaf_iv_xfer("l.clz", z0, None, vec![sym("var"), "x"], None, "i64");
    let clz_pos = xa_be_leaf_iv_xfer("l.clz", pos, None, vec![sym("var"), "x"], None, "i64");
    let pop_top = xa_be_leaf_iv_xfer("l.popcnt", top, None, vec![sym("var"), "x"], None, "i64");
    let pop_z0 = xa_be_leaf_iv_xfer("l.popcnt", z0, None, vec![sym("var"), "x"], None, "i64");
    let pop_pos = xa_be_leaf_iv_xfer("l.popcnt", pos, None, vec![sym("var"), "x"], None, "i64");
    let pop_neg = xa_be_leaf_iv_xfer("l.popcnt", neg, None, vec![sym("var"), "x"], None, "i64");
    vec![
        vec![
            "ctz-top-0-64",
            vec![xa_be_leaf_iv_lo(ctz_top), xa_be_leaf_iv_hi(ctz_top), xa_be_leaf_iv_uhi(ctz_top)],
            vec![0, 64, 64]
        ],
        vec![
            "ctz-zero-64",
            vec![xa_be_leaf_iv_lo(ctz_z0), xa_be_leaf_iv_hi(ctz_z0), xa_be_leaf_iv_z(ctz_z0)],
            vec![64, 64, true]
        ],
        vec!["ctz-pos-0-63", vec![xa_be_leaf_iv_lo(ctz_pos), xa_be_leaf_iv_hi(ctz_pos)], vec![0, 63]],
        vec!["ctz-neg-0-63", vec![xa_be_leaf_iv_lo(ctz_neg), xa_be_leaf_iv_hi(ctz_neg)], vec![0, 63]],
        vec![
            "ctz-i32-top",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_xfer("l.ctz", top, None, vec![sym("var"), "x"], None, "i32")),
            true
        ],
        vec!["clz-top-0-64", vec![xa_be_leaf_iv_lo(clz_top), xa_be_leaf_iv_hi(clz_top)], vec![0, 64]],
        vec!["clz-zero-64", vec![xa_be_leaf_iv_lo(clz_z0), xa_be_leaf_iv_hi(clz_z0)], vec![64, 64]],
        vec!["clz-pos-0-63", vec![xa_be_leaf_iv_lo(clz_pos), xa_be_leaf_iv_hi(clz_pos)], vec![0, 63]],
        vec![
            "clz-i32-top",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_xfer("l.clz", top, None, vec![sym("var"), "x"], None, "i32")),
            true
        ],
        vec!["popcnt-top-0-64", vec![xa_be_leaf_iv_lo(pop_top), xa_be_leaf_iv_hi(pop_top)], vec![0, 64]],
        vec!["popcnt-zero-0", vec![xa_be_leaf_iv_lo(pop_z0), xa_be_leaf_iv_hi(pop_z0)], vec![0, 0]],
        vec!["popcnt-pos-1-64", vec![xa_be_leaf_iv_lo(pop_pos), xa_be_leaf_iv_hi(pop_pos)], vec![1, 64]],
        vec!["popcnt-neg-1-64", vec![xa_be_leaf_iv_lo(pop_neg), xa_be_leaf_iv_hi(pop_neg)], vec![1, 64]],
        vec![
            "popcnt-i32-top",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_xfer("l.popcnt", top, None, vec![sym("var"), "x"], None, "i32")),
            true
        ],
        vec![
            "sar3-join-nz-refines-ptr",
            xa_be_leaf_iv_lo(xa_be_leaf_iv_at(st_sar, xa_be_leaf_iv_bidx(st_sar, "nz"), vec![sym("var"), "p"])),
            8
        ],
        vec!["sar3-join-tz-refines-zero", xa_be_leaf_st_av(st_sar, "tz", "p"), vec![0, 0, true]],
        vec![
            "shr3-nz-refines-ptr",
            xa_be_leaf_iv_lo(xa_be_leaf_iv_at(st_shr, xa_be_leaf_iv_bidx(st_shr, "nz"), vec![sym("var"), "p"])),
            8
        ],
        vec![
            "sar3-without-z-does-not-refine",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_at(st_noz, xa_be_leaf_iv_bidx(st_noz, "tz"), vec![sym("var"), "w"])),
            true
        ]
    ]
}

/// Interval-domain self-test entry: "OK <n>" or raises.
pub fn xa_be_leaf_iv_selftest() -> Val {
    concat("OK ", (xa_be_leaf_st_loop("xa-be-leaf-iv-selftest", xa_append_fast(
        xa_be_leaf_st_iv_cases_a(),
        xa_append_fast(
            xa_be_leaf_st_iv_cases_b(),
            xa_append_fast(xa_be_leaf_st_r2_iv_cases(), xa_be_leaf_st_p2b_iv_cases())
        )
    ), 0)).to_string())
}

/// C parameter lists of the fixtures.
pub fn xa_be_leaf_st_pp() -> Val {
    vec![cons("p", "c-ptr"), cons("out", "c-ptr")]
}

pub fn xa_be_leaf_st_uu() -> Val {
    vec![cons("a", "u64"), cons("b", "u64")]
}

pub fn xa_be_leaf_st_ff() -> Val {
    vec![cons("a", "f64"), cons("b", "f64")]
}

/// Unified-pipeline positive cases (tier, tags, uniform return, collapsed builtins, witnesses).
pub fn xa_be_leaf_st_unify_cases_a() -> Val {
    let pkt = xa_be_leaf_st_unify(xa_be_leaf_fx_pkt(), xa_be_leaf_st_pp(), "int");
    let mix = xa_be_leaf_st_unify(xa_be_leaf_fx_u64mix(), xa_be_leaf_st_uu(), "u64");
    let add1 = xa_be_leaf_st_unify(xa_be_leaf_fx_add1(), vec![cons("x", "i64")], "i64");
    let rd8 = xa_be_leaf_st_unify(xa_be_leaf_fx_readu8(), vec![cons("p", "c-ptr")], "i64");
    let wr32 = xa_be_leaf_st_unify(xa_be_leaf_fx_writei32(), vec![cons("p", "c-ptr"), cons("v", "i64")], "i64");
    let rd64 = xa_be_leaf_st_unify(xa_be_leaf_fx_rdi64(), vec![cons("p", "c-ptr")], "int");
    let rdbe = xa_be_leaf_st_unify(xa_be_leaf_fx_rdu64be(), vec![cons("p", "c-ptr")], "u64");
    vec![
        vec![
            "pkt-parse-tier1",
            xa_be_leaf_st_sum(pkt),
            vec![vec!["tagged-56-ptr", "tagged-56-ptr"], vec!["i64"], 0]
        ],
        vec!["pkt-parse-store-kept", xa_be_leaf_st_has_op_p(nth(1, pkt), "l.store", None), true],
        vec!["pkt-parse-no-tc-load", xa_be_leaf_st_has_op_p(nth(1, pkt), "l.tc.load", None), None],
        vec![
            "pkt-parse-lfn-attrs",
            if al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(nth(0, pkt)), "no-tc"))) {
                xa_air_v_has_attr_p(xa_air_fn_attrs(nth(0, pkt)), "noguard")
            } else {
                None
            },
            true
        ],
        vec![
            "pkt-parse-unpriv-attrs",
            al_or(
                xa_air_v_has_attr_p(xa_air_fn_attrs(nth(1, pkt)), "no-tc"),
                || xa_air_v_has_attr_p(xa_air_fn_attrs(nth(1, pkt)), "noguard")
            ),
            None
        ],
        vec![
            "u64-mix-raw-carriers",
            xa_be_leaf_st_sum(mix),
            vec![vec!["raw-u64-mod", "raw-u64-mod"], vec!["i64"], 0]
        ],
        vec![
            "u64-mix-script",
            xa_be_leaf_st_rules(nth(2, mix)),
            vec!["r11u", "r11u", "r5", "r6", "r6final"]
        ],
        vec!["add1-tier2-one-bail", xa_be_leaf_st_sum(add1), vec![vec!["tagged-61-signed"], vec!["i64"], 1]],
        vec!["read-u8-tier1", xa_be_leaf_st_sum(rd8), vec![vec!["tagged-56-ptr"], vec!["i64"], 0]],
        vec![
            "write-i32-tier2-two-bails",
            xa_be_leaf_st_sum(wr32),
            vec![vec!["tagged-56-ptr", "tagged-61-signed"], vec!["i64"], 2]
        ],
        vec![
            "read-i64-collapsed-tier1",
            xa_be_leaf_st_sum(rd64),
            vec![vec!["tagged-56-ptr"], vec!["i64"], 0]
        ],
        vec!["read-i64-r3", (!((member("r3", xa_be_leaf_st_rules(nth(2, rd64)))).is_none())), true],
        vec!["read-i64-no-cold-call", xa_be_leaf_st_has_op_p(nth(1, rd64), "call.rt", None), None],
        vec![
            "read-u64-be-r3-unsigned",
            (!((member("r3", xa_be_leaf_st_rules(nth(2, rdbe)))).is_none())),
            true
        ],
        vec![
            "read-u64-be-neg-ret-pre-check",
            xa_be_leaf_st_sum(rdbe),
            vec![vec!["tagged-56-ptr"], vec!["i64"], 1]
        ]
    ]
}

/// Second batch: division witnesses, `f64`/`bool` carriers, controls that must decline.
pub fn xa_be_leaf_st_unify_cases_b() -> Val {
    let divs = xa_be_leaf_st_unify(xa_be_leaf_fx_divs(), vec![cons("a", "i64"), cons("b", "i64")], "i64");
    let divg = xa_be_leaf_st_unify(xa_be_leaf_fx_divg(), xa_be_leaf_st_uu(), "u64");
    let fadd = xa_be_leaf_st_unify(xa_be_leaf_fx_f64add(), xa_be_leaf_st_ff(), "f64");
    let flt = xa_be_leaf_st_unify(xa_be_leaf_fx_f64lt(), xa_be_leaf_st_ff(), "bool");
    let fmax = xa_be_leaf_st_unify(xa_be_leaf_fx_f64max(), xa_be_leaf_st_ff(), "f64");
    let mix4 = xa_be_leaf_st_unify(xa_be_leaf_fx_mix4(), vec![cons("a", "f64"), cons("n", "i64"), cons("b", "f64"), cons("c", "bool")], "f64");
    let mri = xa_be_leaf_st_unify(xa_be_leaf_fx_mixreti64(), vec![cons("a", "f64"), cons("b", "f64"), cons("n", "i64")], "i64");
    vec![
        vec!["div-s-w2-nz", xa_be_leaf_st_has_op_p(nth(1, divs), "l.sdiv", "nz"), true],
        vec!["div-u64-w2-nz-through-param", xa_be_leaf_st_has_op_p(nth(1, divg), "l.udiv", "nz"), true],
        vec!["div-u64-no-u32", xa_be_leaf_st_has_op_p(nth(1, divg), "l.udiv", "u32"), None],
        vec!["f64-add-raw", xa_be_leaf_st_sum(fadd), vec![vec!["raw-f64", "raw-f64"], vec!["f64"], 0]],
        vec!["f64-add-box-gone", xa_be_leaf_st_has_op_p(nth(1, fadd), "l.alloc", None), None],
        vec!["f64-add-fadd-kept", xa_be_leaf_st_has_op_p(nth(1, fadd), "l.fadd", None), true],
        vec!["f64-lt-bool-ret", xa_be_leaf_st_sum(flt), vec![vec!["raw-f64", "raw-f64"], vec!["i64"], 0]],
        vec![
            "f64-max-select-promoted",
            xa_be_leaf_st_sum(fmax),
            vec![vec!["raw-f64", "raw-f64"], vec!["f64"], 0]
        ],
        vec![
            "mix-4-carriers",
            xa_be_leaf_st_sum(mix4),
            vec![vec!["raw-f64", "tagged-61-signed", "raw-f64", "raw-bool"], vec!["f64"], 0]
        ],
        vec![
            "mix-ret-i64",
            xa_be_leaf_st_sum(mri),
            vec![vec!["raw-f64", "raw-f64", "tagged-61-signed"], vec!["i64"], 0]
        ],
        vec![
            "e-s3-f64-truthiness-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_s3(), vec![cons("x", "f64")], "i64"),
            None
        ],
        vec![
            "noop-alloc-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_noop(), vec![cons("x", "i64")], "i64"),
            None
        ],
        vec![
            "read-i64-fx-never-collapses",
            xa_be_leaf_st_unify(xa_be_leaf_fx_rdi64fx(), vec![cons("p", "c-ptr")], "i64"),
            None
        ],
        vec![
            "f32-param-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_f64add(), vec![cons("a", "f32"), cons("b", "f32")], "f32"),
            None
        ]
    ]
}

/// Unified-pipeline self-test entry: "OK <n>" or raises.
pub fn xa_be_leaf_unify_selftest() -> Val {
    concat("OK ", (xa_be_leaf_st_loop("xa-be-leaf-unify-selftest", xa_append_fast(xa_be_leaf_st_unify_cases_a(), xa_be_leaf_st_unify_cases_b()), 0)).to_string())
}

/// Rebuild AIR function f with function attributes attrs.
pub fn xa_be_leaf_st_with_attrs(f: Val, attrs: Val) -> Val {
    xa_air_mk_fn(
        xa_air_fn_name(f),
        xa_air_fn_params(f),
        xa_air_fn_rets(f),
        xa_air_fn_effects(f),
        xa_air_fn_caps(f),
        xa_air_fn_blocks(f),
        xa_air_fn_valtbl(f),
        xa_air_fn_valord(f),
        xa_air_fn_blkidx(f),
        attrs
    )
}

/// A forged clone from replay-state ref keeping f's effect mask (only the mutation differs).
pub fn xa_be_leaf_st_forge(f: Val, ref_: Val) -> Val {
    let g = xa_be_leaf_rw_to_fn(ref_);
    xa_air_mk_fn(
        xa_air_fn_name(g),
        xa_air_fn_params(g),
        xa_air_fn_rets(g),
        xa_air_fn_effects(f),
        xa_air_fn_caps(g),
        xa_air_fn_blocks(g),
        xa_air_fn_valtbl(g),
        xa_air_fn_valord(g),
        xa_air_fn_blkidx(g),
        xa_air_fn_attrs(g)
    )
}

/// Clone f with the first instruction of opcode op in block bn deleted.
pub fn xa_be_leaf_st_drop_op(f: Val, bn: Val, op: Val) -> Val {
    let ref_ = xa_be_leaf_rw_of_fn(f, None, None);
    let b = xa_be_leaf_rw_blk(ref_, bn);
    xa_be_leaf_st_forge(f, xa_be_leaf_rw_put_blk(
        ref_,
        xa_be_leaf_rb_mk(
            bn,
            xa_be_leaf_rb_params(b),
            xa_be_leaf_st_rm_op(xa_be_leaf_rb_insts(b), op),
            xa_be_leaf_rb_term(b),
            xa_be_leaf_rb_attrs(b)
        )
    ))
}

pub fn xa_be_leaf_st_rm_op(is: Val, op: Val) -> Val {
    xa_be_leaf_st_rm_op_acc(is, op, None)
}

pub fn xa_be_leaf_st_rm_op_acc(is: Val, op: Val, acc: Val) -> Val {
    if is.is_none() {
        reverse(acc)
    } else if (xa_be_leaf_rw_op(head(is)) == op) {
        xa_rev_prepend(acc, tail(is))
    } else {
        xa_be_leaf_st_rm_op_acc(tail(is), op, cons(head(is), acc))
    }
}

/// Clone f with the instructions k and k+1 of block bn swapped.
pub fn xa_be_leaf_st_swap2(f: Val, bn: Val, k: Val) -> Val {
    let ref_ = xa_be_leaf_rw_of_fn(f, None, None);
    let b = xa_be_leaf_rw_blk(ref_, bn);
    xa_be_leaf_st_forge(f, xa_be_leaf_rw_put_blk(
        ref_,
        xa_be_leaf_rb_mk(
            bn,
            xa_be_leaf_rb_params(b),
            xa_be_leaf_st_swap_at(xa_be_leaf_rb_insts(b), k),
            xa_be_leaf_rb_term(b),
            xa_be_leaf_rb_attrs(b)
        )
    ))
}

pub fn xa_be_leaf_st_swap_at(is: Val, k: Val) -> Val {
    xa_be_leaf_st_swap_at_acc(is, k, None)
}

pub fn xa_be_leaf_st_swap_at_acc(is: Val, k: Val, acc: Val) -> Val {
    if (k == 0) {
        xa_rev_prepend(acc, cons(nth(1, is), cons(head(is), tail(tail(is)))))
    } else {
        xa_be_leaf_st_swap_at_acc(tail(is), al_wrap((k - 1)), cons(head(is), acc))
    }
}

/// Clone f with block bn's terminator replaced by tm, or its parameters dropped.
pub fn xa_be_leaf_st_set_term(f: Val, bn: Val, tm: Val) -> Val {
    xa_be_leaf_st_forge(f, xa_be_leaf_rw_set_term(xa_be_leaf_rw_of_fn(f, None, None), bn, tm))
}

pub fn xa_be_leaf_st_drop_params(f: Val, bn: Val) -> Val {
    let ref_ = xa_be_leaf_rw_of_fn(f, None, None);
    let b = xa_be_leaf_rw_blk(ref_, bn);
    xa_be_leaf_st_forge(f, xa_be_leaf_rw_put_blk(
        ref_,
        xa_be_leaf_rb_mk(bn, None, xa_be_leaf_rb_insts(b), xa_be_leaf_rb_term(b), xa_be_leaf_rb_attrs(b))
    ))
}

/// Validator verdict on fixture src with clone u and script sc.
pub fn xa_be_leaf_st_val(src: Val, cps: Val, cret: Val, u: Val, sc: Val) -> Val {
    xa_be_leaf_ub_verify_fn(xa_be_leaf_st_fn(src, ""), u, cps, cret, sc)
}

/// Script without its k-th step / with its last two steps swapped / with an extra step.
pub fn xa_be_leaf_st_drop_nth(xs: Val, k: Val) -> Val {
    xa_be_leaf_rw_drop_nth(xs, k)
}

pub fn xa_be_leaf_st_swap_last2(xs: Val) -> Val {
    let r = reverse(xs);
    reverse(cons(nth(1, r), cons(head(r), tail(tail(r)))))
}

/// Forged-clone and forged-script rejections on real kernels.
pub fn xa_be_leaf_st_replay_cases_a() -> Val {
    let pk = xa_be_leaf_fx_pkt();
    let pp = xa_be_leaf_st_pp();
    let r = xa_be_leaf_st_unify(pk, pp, "int");
    let u = nth(1, r);
    let sc = nth(2, r);
    let fm = xa_be_leaf_fx_mix4();
    let fcp = vec![cons("a", "f64"), cons("n", "i64"), cons("b", "f64"), cons("c", "bool")];
    let rm = xa_be_leaf_st_unify(fm, fcp, "f64");
    let fpre = xa_be_leaf_st_fn(fm, "");
    vec![
        vec!["sanity-pkt-validates", xa_be_leaf_st_val(pk, pp, "int", u, sc), true],
        vec!["sanity-mix4-validates", xa_be_leaf_st_val(fm, fcp, "f64", nth(1, rm), nth(2, rm)), true],
        vec![
            "missing-step-rejects",
            xa_be_leaf_st_val(pk, pp, "int", u, xa_be_leaf_st_drop_nth(sc, 4)),
            None
        ],
        vec![
            "reordered-steps-reject",
            xa_be_leaf_st_val(pk, pp, "int", u, xa_append_fast(tail(sc), vec![head(sc)])),
            None
        ],
        vec![
            "commuting-r10-steps-still-validate",
            xa_be_leaf_st_val(pk, pp, "int", u, xa_be_leaf_st_swap_last2(sc)),
            true
        ],
        vec![
            "extra-step-rejects",
            xa_be_leaf_st_val(pk, pp, "int", u, xa_append_fast(sc, vec![vec![99, sym("r1"), "entry"]])),
            None
        ],
        vec![
            "unproven-fold-rejects",
            xa_be_leaf_st_val(pk, pp, "int", u, cons(vec![1, sym("r1"), "lb_0"], tail(tail(tail(tail(sc)))))),
            None
        ],
        vec![
            "no-tc-on-unpriv-rejects",
            xa_be_leaf_st_val(pk, pp, "int", xa_be_leaf_st_with_attrs(u, cons("no-tc", xa_air_fn_attrs(u))), sc),
            None
        ],
        vec![
            "noguard-on-unpriv-rejects",
            xa_be_leaf_st_val(pk, pp, "int", xa_be_leaf_st_with_attrs(u, cons("noguard", xa_air_fn_attrs(u))), sc),
            None
        ],
        vec![
            "deleted-store-rejects",
            xa_be_leaf_st_val(pk, pp, "int", xa_be_leaf_st_drop_op(u, "ffv_34", "l.store"), sc),
            None
        ],
        vec![
            "deleted-store-effects-check",
            xa_be_leaf_ub_effects_ok_p(
                xa_be_leaf_st_fn(pk, ""),
                xa_be_leaf_st_drop_op(u, "ffv_34", "l.store"),
                (xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(pk, ""), pp, "int"), sc)).get("log")
            ),
            None
        ],
        vec![
            "reordered-fp-effects-check",
            xa_be_leaf_ub_effects_ok_p(
                fpre,
                xa_be_leaf_st_swap2(nth(1, rm), "thn_0", 1),
                (xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(fpre, fcp, "f64"), nth(2, rm))).get("log")
            ),
            None
        ],
        vec![
            "reordered-fp-rejects",
            xa_be_leaf_st_val(fm, fcp, "f64", xa_be_leaf_st_swap2(nth(1, rm), "thn_0", 1), nth(2, rm)),
            None
        ],
        vec![
            "dropped-ret-for-bail-rejects",
            xa_be_leaf_st_val(pk, pp, "int", xa_be_leaf_st_set_term(u, "els_11", xa_be_leaf_rw_bail_term()), sc),
            None
        ],
        vec![
            "dropped-ret-exits-check",
            xa_be_leaf_ub_exits_ok_p(
                xa_be_leaf_st_fn(pk, ""),
                xa_be_leaf_st_set_term(u, "els_11", xa_be_leaf_rw_bail_term()),
                (xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(pk, ""), pp, "int"), sc)).get("log")
            ),
            None
        ],
        vec![
            "exits-check-accepts-real-clone",
            xa_be_leaf_ub_exits_ok_p(
                xa_be_leaf_st_fn(pk, ""),
                u,
                (xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(pk, ""), pp, "int"), sc)).get("log")
            ),
            true
        ],
        vec![
            "param-pruned-arg-kept-rejects",
            xa_be_leaf_st_val(pk, pp, "int", xa_be_leaf_st_drop_params(u, "ffjn_14"), sc),
            None
        ]
    ]
}

/// Hostile reference IR: each mutation removes a proof obligation, so the transaction rejects and cloning declines (or
/// the carrier falls back to its tagged tag).
pub fn xa_be_leaf_st_replay_cases_b() -> Val {
    let rd = xa_be_leaf_fx_rdi64();
    let p1 = vec![cons("p", "c-ptr")];
    let mx = xa_be_leaf_fx_u64mix();
    let uu = xa_be_leaf_st_uu();
    let fa = xa_be_leaf_fx_f64add();
    vec![
        vec![
            "r3-wrong-offset-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_mut(rd, "(= (v8 val) (h.const (i 0)) (facts fix))", "(= (v8 val) (h.const (i 1)) (facts fix))"), p1, "int"),
            None
        ],
        vec![
            "r3-other-builtin-fits-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_mut(rd, "rt_ffi_read_i64", "rt_ffi_read_u64_be"), p1, "int"),
            None
        ],
        vec![
            "r3-missing-base-positive-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_mut(xa_be_leaf_st_mut(rd, "(br l_7 thn_5 orfx_20)", "(jump thn_5)"), "(= (fpp14 b1) (l.gt fpw11 (i 0)))", "(= (fpp14 b1) (l.ge fpw11 (i 0)))"), p1, "int"),
            None
        ],
        vec![
            "r3-ffok-store-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_mut(rd, "(jump ffjn_8 ffx27)", "(l.store (type i64) ffp21 (i 8) ffv23) (jump ffjn_8 ffx27)"), p1, "int"),
            None
        ],
        vec![
            "r3-narrow-ret-guard-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_mut(rd, "(br mgk31 orok_18 orn_16)", "(br mgk31 orok_18 ortr_19)"), p1, "int"),
            None
        ],
        vec!["r3-u64-ret-of-signed-post-effect-declines", xa_be_leaf_st_unify(rd, p1, "u64"), None],
        vec![
            "r3-cold-sunk-offset-const-collapses",
            {
                let sunk = xa_be_leaf_st_mut(xa_be_leaf_st_mut(rd, "(= (v8 val) (h.const (i 0)) (facts fix))", ""), "(= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))", "(= (v8 val) (h.const (i 0)) (facts fix)) (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))");
                xa_be_leaf_st_sum(xa_be_leaf_st_unify(sunk, p1, "int"))
            },
            vec![vec!["tagged-56-ptr"], vec!["i64"], 0]
        ],
        vec![
            "r3-cold-sunk-extra-store-declines",
            {
                let bad = xa_be_leaf_st_mut(rd, "(= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))", "(l.store (type i64) ffp21 (i 8) ffv23) (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))");
                xa_be_leaf_st_unify(bad, p1, "int")
            },
            None
        ],
        vec![
            "r3-cold-sunk-wrong-offset-declines",
            {
                let bad = xa_be_leaf_st_mut(xa_be_leaf_st_mut(rd, "(= (v8 val) (h.const (i 0)) (facts fix))", ""), "(= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))", "(= (v8 val) (h.const (i 8)) (facts fix)) (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))");
                xa_be_leaf_st_unify(bad, p1, "int")
            },
            None
        ],
        vec![
            "r4-shr-fast-arm-no-raw",
            head(head(xa_be_leaf_st_sum(xa_be_leaf_st_unify(xa_be_leaf_st_mut(mx, "(l.sar l_0 (i 3))", "(l.shr l_0 (i 3))"), uu, "u64")))),
            "tagged-60-unsigned"
        ],
        vec![
            "r4-swapped-polarity-no-raw",
            xa_be_leaf_st_raw_a_p(xa_be_leaf_st_unify(xa_be_leaf_st_mut(mx, "(br l_11 lb_0 lb_1)", "(br l_11 lb_1 lb_0)"), uu, "u64")),
            None
        ],
        vec![
            "r11-leftover-use-no-raw",
            xa_be_leaf_st_raw_a_p(xa_be_leaf_st_unify(xa_be_leaf_st_mut(mx, "(l.add l_8 l_14)", "(l.add l_0 l_14)"), uu, "u64")),
            None
        ],
        vec![
            "r5f-box-escapes-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_mut(fa, "(ret r4)", "(= (esc val) (call.rt (sym rt_b_cons) r4 r4)) (ret r4)"), xa_be_leaf_st_ff(), "f64"),
            None
        ],
        vec![
            "hconst-out-of-range-declines",
            xa_be_leaf_st_unify("(air-module m (func f ((x val)) -> (val) (attrs (effects trap)) (block entry ((x val)) (= (v val) (h.const (i 1152921504606846976))) (ret v))))", vec![cons("x", "i64")], "i64"),
            None
        ]
    ]
}

pub fn xa_be_leaf_st_raw_a_p(r: Val) -> Val {
    (pairp(r) && (head(head(xa_be_leaf_st_sum(r))) == "raw-u64-mod"))
}

/// Replay-validator self-test entry: "OK <n>" or raises.
pub fn xa_be_leaf_replay_selftest() -> Val {
    concat("OK ", (xa_be_leaf_st_loop("xa-be-leaf-replay-selftest", xa_append_fast(
        xa_be_leaf_st_replay_cases_a(),
        xa_append_fast(xa_be_leaf_st_replay_cases_b(), xa_be_leaf_st_r2_rw_cases())
    ), 0)).to_string())
}

/// `(ok . joined-errors)` of the compiler verifier on the first function of AIR text src through the 5-argument
/// `xa-air-v-verify-fn-opts` (unprivileged) or `xa-air-v-verify-fn-opts2` with allow-leaf-bail-p.
pub fn xa_be_leaf_st_v5(src: Val) -> Val {
    let f = xa_be_leaf_st_fn(src, "");
    let r = xa_air_v_verify_fn_opts(
        f,
        None,
        map_put(HashMap::new(), xa_air_fn_name(f), f),
        HashMap::new(),
        None
    );
    cons(head(r), xa_be_leaf_st_join(nth(1, r), ""))
}

pub fn xa_be_leaf_st_v6(src: Val, lb: Val) -> Val {
    let f = xa_be_leaf_st_fn(src, "");
    let r = xa_air_v_verify_fn_opts2(
        f,
        None,
        map_put(HashMap::new(), xa_air_fn_name(f), f),
        HashMap::new(),
        None,
        lb
    );
    cons(head(r), xa_be_leaf_st_join(nth(1, r), ""))
}

pub fn xa_be_leaf_st_join(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_be_leaf_st_join(tail(xs), concat(acc, head(xs).to_string(), "; "))
    }
}

pub fn xa_be_leaf_st_says_p(r: Val, needle: Val) -> Val {
    ((!al_truthy(&(head(r)))) && (string_find(tail(r), needle, 0) >= 0))
}

/// Number of errors the trap-kind checker pushes for terminator operands targs under allow-leaf-bail-p.
pub fn xa_be_leaf_st_trap_errs(targs: Val, lb: Val) -> Val {
    xa_list_len(xa_air_v_check_trap_term(targs, "f", "b", None, lb, None))
}

/// Verifier rejection cases: separate unprivileged `"noguard"` and `"no-tc"` fixtures, and the normalized `leaf_bail`
/// deny rule through the public parse path and injected at the checker for spellings the parser cannot express.
pub fn xa_be_leaf_st_verify_cases() -> Val {
    let ng = "(air-module m (func f ((x val)) -> (val) (attrs noguard) (block entry ((x val)) (ret x))))";
    let nt = "(air-module m (func f ((x val)) -> (val) (attrs no-tc) (block entry ((x val)) (ret x))))";
    let lb = "(air-module m (func f ((x val)) -> (val) (attrs (effects trap noreturn)) (block entry ((x val)) (trap \"leaf_bail\"))))";
    let lbx = "(air-module m (func f ((x val)) -> (val) (attrs (effects trap noreturn)) (block entry ((x val)) (trap \"leaf_bail\" x))))";
    let ok = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (ret x))))";
    vec![
        vec![
            "noguard-only-opts",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v5(ng), "noguard requires privileged module"),
            true
        ],
        vec![
            "noguard-only-opts2",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v6(ng, true), "noguard requires privileged module"),
            true
        ],
        vec![
            "no-tc-only-opts",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v5(nt), "no-tc requires privileged module"),
            true
        ],
        vec![
            "no-tc-only-opts2",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v6(nt, true), "no-tc requires privileged module"),
            true
        ],
        vec!["no-tc-only-no-noguard-msg", xa_be_leaf_st_says_p(xa_be_leaf_st_v5(nt), "noguard"), None],
        vec!["plain-fn-accepted", head(xa_be_leaf_st_v5(ok)), true],
        vec![
            "leaf-bail-opts-5arg-rejects",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v5(lb), "leaf_bail is reserved"),
            true
        ],
        vec![
            "leaf-bail-opts2-nil-rejects",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v6(lb, None), "leaf_bail is reserved"),
            true
        ],
        vec!["leaf-bail-opts2-t-accepts", head(xa_be_leaf_st_v6(lb, true)), true],
        vec![
            "leaf-bail-extra-operand-rejects",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v6(lbx, true), "takes no extra operands"),
            true
        ],
        vec!["inject-imm-kind", xa_be_leaf_st_trap_errs(vec![vec![sym("imm-kind"), "leaf_bail"]], None), 1],
        vec!["inject-imm-sym", xa_be_leaf_st_trap_errs(vec![vec![sym("imm-sym"), "leaf_bail"]], None), 1],
        vec!["inject-imm-str", xa_be_leaf_st_trap_errs(vec![vec![sym("imm-str"), "leaf_bail"]], None), 1],
        vec!["inject-bare-string", xa_be_leaf_st_trap_errs(vec!["leaf_bail"], None), 1],
        vec!["inject-bare-symbol", xa_be_leaf_st_trap_errs(vec![sym("leaf_bail")], None), 1],
        vec![
            "inject-allowed-imm-str",
            xa_be_leaf_st_trap_errs(vec![vec![sym("imm-str"), "leaf_bail"]], true),
            0
        ],
        vec!["inject-allowed-bare-symbol", xa_be_leaf_st_trap_errs(vec![sym("leaf_bail")], true), 0],
        vec![
            "inject-type-trap-unchanged",
            xa_be_leaf_st_trap_errs(vec![vec![sym("imm-sym"), "type"]], None),
            0
        ]
    ]
}

/// Verifier self-test entry: "OK <n>" or raises.
pub fn xa_be_leaf_verify_selftest() -> Val {
    concat("OK ", (xa_be_leaf_st_loop("xa-be-leaf-verify-selftest", xa_be_leaf_st_verify_cases(), 0)).to_string())
}

/// A `no-tc` function holding `(trap "leaf_bail")` (the attribute alone is never a clone context).
pub fn xa_be_leaf_st_bail_fn() -> Val {
    xa_be_leaf_st_fn("(air-module m (func f ((x val)) -> (val) (attrs no-tc (effects trap noreturn)) (block entry ((x val)) (trap \"leaf_bail\"))))", "")
}

/// Compile it for x86-64 (must raise the hard compiler error).
pub fn xa_be_leaf_st_bail_lower_x64() -> Val {
    let f = xa_be_leaf_st_bail_fn();
    xa_be_x64_compile_fn_ra_sv_td_nhr(
        f,
        map_put(HashMap::new(), xa_air_fn_name(f), vec!["f", ""]),
        HashMap::new(),
        xa_cmod_new(),
        None,
        true,
        xa_be_x64_leaf_ra_tgt_sysv(),
        HashMap::new(),
        None,
        None,
        None
    )
}

/// Compile it for AArch64 (must raise the hard compiler error).
pub fn xa_be_leaf_st_bail_lower_a64() -> Val {
    let f = xa_be_leaf_st_bail_fn();
    xa_be_a64_compile_fn_with_tgt_sv_nhr(
        f,
        map_put(HashMap::new(), xa_air_fn_name(f), vec!["f", ""]),
        HashMap::new(),
        xa_cmod_new(),
        None,
        true,
        xa_be_a64_leaf_ra_tgt(),
        HashMap::new(),
        None
    )
}

/// Neon R1 CRITICAL-1: `x != y` against a COMPUTED negative singleton (`l.sub 0 8` on a c-ptr word, `l.neg 8` on a
/// non-negative int word) keeps `U(y) = top_u`, so the stripped unsigned point must be the word of the signed singleton.
pub fn xa_be_leaf_st_ne_ptr_src() -> Val {
    concat("(air-module m (func f ((p val)) -> (val) (block entry ((p val)) (= (w i64) (l.val.bits p))", " (= (n1 i64) (l.sub (i 0) (i 8))) (= (c b1) (l.eq w n1)) (br c yes no)) (block yes () (ret p))", " (block no () (= (c2 b1) (l.eq w (i 0))) (br c2 z nz)) (block z () (ret p)) (block nz () (ret p))))")
}

pub fn xa_be_leaf_st_ne_int_src() -> Val {
    concat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))", " (= (g b1) (l.ge w (i 0))) (br g pos out)) (block pos () (= (n1 i64) (l.neg (i 8))) (= (c b1) (l.ne w n1))", " (br c yes out)) (block yes () (= (c2 b1) (l.eq w (i 0))) (br c2 z nz)) (block z () (ret x)) (block nz () (ret x))", " (block out () (ret x))))")
}

/// Neon R1 CRITICAL-2 / Sol R1 A1: a high product with bit 63 set takes the negative edge; the clone keeps the -2 return.
pub fn xa_be_leaf_st_umulh_src() -> Val {
    concat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (h i64) (l.umulh (i -1) (i -1)))", " (= (c b1) (l.lt h (i 0))) (br c neg pos)) (block neg () (= (m val) (h.const (i -2))) (ret m))", " (block pos () (= (z val) (h.const (i 0))) (ret z))))")
}

/// Neon R1 CRITICAL-3: a self-comparison `(l.le x x)` is never a loop bound, and a nested inner loop whose invariant
/// bound widens from -1 to top loses its stale zero-trip `bottom` continuation fact.
pub fn xa_be_leaf_st_le_self_src() -> Val {
    concat("(air-module m (func f ((n val)) -> (val) (block b0 ((n val)) (jump h (i 0)))", " (block h ((x i64)) (= (c b1) (l.le x x)) (br c body exit)) (block body () (= (c2 b1) (l.lt x (i 10))) (br c2 step exit))", " (block step () (= (x1 i64) (l.add x (i 1))) (jump h x1)) (block exit () (ret n))))")
}

pub fn xa_be_leaf_st_nested_src() -> Val {
    concat("(air-module m (func f ((n val)) -> (val) (block b0 ((n val)) (= (w i64) (l.val.bits n)) (jump oh (i -1)))", " (block oh ((m i64)) (= (oc b1) (l.lt w (i 800))) (br oc obody exit)) (block obody () (= (nv i64) (l.add m (i 0))) (jump ih (i 0)))", " (block ih ((i i64)) (= (ic b1) (l.lt i nv)) (br ic ibody ostep)) (block ibody () (= (i2 i64) (l.add i (i 3))) (jump ih i2))", " (block ostep () (= (m2 i64) (l.mul m (i 2))) (jump oh m2)) (block exit () (ret n))))")
}

/// Neon R1 LOW-1: a narrow `l.select` over immediates is opaque top at its declared width.
pub fn xa_be_leaf_st_sel32_src() -> Val {
    concat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.eq w (i 0)))", " (= (s i32) (l.select c (i 1) (i 2))) (ret x))))")
}

/// Values `(imm-i v)` returned by the `ret` terminators of AIR function f.
pub fn xa_be_leaf_st_ret_imms(f: Val) -> Val {
    xa_be_leaf_st_ret_imms_b(xa_air_fn_blocks(f), 0, None)
}

pub fn xa_be_leaf_st_ret_imms_b(bs: Val, i: Val, acc: Val) -> Val {
    if (i >= xa_air_v_nblks(bs)) {
        reverse(acc)
    } else {
        let tm = xa_air_blk_term(xa_air_v_blk_at(bs, i));
        let a = xa_air_term_args(tm);
        xa_be_leaf_st_ret_imms_b(bs, al_wrap((i + 1)), if ((xa_air_term_op(tm).to_string() == "ret") &&
                pairp(a) &&
                pairp(head(a)) &&
                al_eq(head(head(a)), sym("imm-i"))) {
            cons(nth(1, head(a)), acc)
        } else {
            acc
        })
    }
}

/// Round-2 interval-domain cases.
pub fn xa_be_leaf_st_r2_iv_cases() -> Val {
    let top = xa_be_leaf_iv_top();
    let umax = xa_be_leaf_iv_umax();
    let np = xa_be_leaf_st_an(xa_be_leaf_st_ne_ptr_src(), vec![cons("p", "tagged-56-ptr")]);
    let ni = xa_be_leaf_st_an(xa_be_leaf_st_ne_int_src(), vec![cons("x", "tagged-61-signed")]);
    let ls = xa_be_leaf_st_an(xa_be_leaf_st_le_self_src(), vec![cons("n", "tagged-61-signed")]);
    let ns = xa_be_leaf_st_an(xa_be_leaf_st_nested_src(), vec![cons("n", "tagged-61-signed")]);
    let sl = xa_be_leaf_st_an(xa_be_leaf_st_sel32_src(), vec![cons("x", "tagged-61-signed")]);
    let mh = xa_be_leaf_iv_xfer("l.umulh", top, top, vec![sym("var"), "a"], vec![sym("var"), "b"], "i64");
    let mm = xa_be_leaf_iv_xfer(
        "l.umulh",
        xa_be_leaf_iv_const(-1),
        xa_be_leaf_iv_const(-1),
        vec![sym("imm-i"), -1],
        vec![sym("imm-i"), -1],
        "i64"
    );
    let rf = xa_be_leaf_iv_refine(
        "l.ne",
        xa_be_leaf_iv_norm(0, 576460752303423480, 0, 576460752303423480, true),
        xa_be_leaf_iv_norm(-8, -8, 0, umax, true),
        true
    );
    let ru = xa_be_leaf_iv_refine(
        "l.ne",
        xa_be_leaf_iv_norm(-1, 10, 0, umax, None),
        xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), umax, umax, None),
        true
    );
    let ub = xa_be_leaf_st_unify(xa_be_leaf_st_umulh_src(), vec![cons("x", "i64")], "i64");
    vec![
        vec!["r2-ne-computed-neg-singleton-keeps-zero", xa_be_leaf_iv_lo(head(rf)), 0],
        vec![
            "r2-ne-unsigned-singleton-strips-its-signed-word",
            vec![xa_be_leaf_iv_lo(head(ru)), xa_be_leaf_iv_uhi(head(ru))],
            vec![0, 10]
        ],
        vec![
            "r2-ne-cptr-l-sub-neg-branch-undecided",
            xa_be_leaf_iv_decision(np, xa_be_leaf_iv_bidx(np, "no")),
            None
        ],
        vec![
            "r2-ne-cptr-zero-arm-reachable",
            xa_be_leaf_iv_reached_p(np, xa_be_leaf_iv_bidx(np, "z")),
            true
        ],
        vec![
            "r2-ne-int-l-neg-branch-undecided",
            xa_be_leaf_iv_decision(ni, xa_be_leaf_iv_bidx(ni, "yes")),
            None
        ],
        vec!["r2-ne-int-zero-arm-reachable", xa_be_leaf_iv_reached_p(ni, xa_be_leaf_iv_bidx(ni, "z")), true],
        vec![
            "r2-umulh-top-top-s-full",
            vec![xa_be_leaf_iv_lo(mh), xa_be_leaf_iv_hi(mh)],
            vec![xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax()]
        ],
        vec!["r2-umulh-top-top-u", vec![xa_be_leaf_iv_ulo(mh), xa_be_leaf_iv_uhi(mh)], vec![0, (umax - 1)]],
        vec![
            "r2-umulh-max-max-not-nonneg",
            vec![xa_be_leaf_iv_lo(mm), xa_be_leaf_iv_uhi(mm)],
            vec![xa_be_leaf_iv_smin(), (umax - 1)]
        ],
        vec![
            "r2-umulh-small-bridges-to-s",
            xa_be_leaf_iv_hi(
                xa_be_leaf_iv_xfer(
                    "l.umulh",
                    xa_be_leaf_iv_norm(0, 3, 0, 3, None),
                    xa_be_leaf_iv_norm(0, 5, 0, 5, None),
                    vec![sym("var"), "a"],
                    vec![sym("var"), "b"],
                    "i64"
                )
            ),
            0
        ],
        vec![
            "r2-umulh-negative-branch-replay-keeps-minus-2",
            (pairp(ub) && (!((member(-2, xa_be_leaf_st_ret_imms(nth(1, ub)))).is_none()))),
            true
        ],
        vec![
            "r2-le-self-not-a-loop-bound",
            (ls.get("loops").get(xa_be_leaf_iv_bidx(ls, "h"))).get("f"),
            None
        ],
        vec!["r2-le-self-body-undecided", xa_be_leaf_iv_decision(ls, xa_be_leaf_iv_bidx(ls, "body")), None],
        vec!["r2-le-self-step-reachable", xa_be_leaf_iv_reached_p(ls, xa_be_leaf_iv_bidx(ls, "step")), true],
        vec![
            "r2-nested-inner-body-reachable",
            xa_be_leaf_iv_reached_p(ns, xa_be_leaf_iv_bidx(ns, "ibody")),
            true
        ],
        vec![
            "r2-nested-inner-header-undecided",
            xa_be_leaf_iv_decision(ns, xa_be_leaf_iv_bidx(ns, "ih")),
            None
        ],
        vec![
            "r2-nested-no-stale-ef",
            xa_be_leaf_iv_ef_stale(ns.get("ef"), xa_be_leaf_iv_bidx(ns, "ih"), None),
            None
        ],
        vec![
            "r2-chk-rejects-stale-bot-ef",
            xa_be_leaf_iv_chk_all(
                map_put(ns, "ef", map_put(ns.get("ef"), concat((xa_be_leaf_iv_bidx(ns, "ih")).to_string(), ":1"), sym("bot"))),
                ns.get("rpo")
            ),
            None
        ],
        vec!["r2-select-i32-top", xa_be_leaf_iv_top_p(xa_be_leaf_iv_base(sl, "s")), true]
    ]
}

/// Neon R1 CRITICAL-4: P4C reads `p + off` on the `off <= 0` arm while the only `wp + wo` sum (with `S lo = 16`) lives
/// in the sibling `off > 0` arm, which does not dominate the load; R3 must decline. `p4` (the real `-O2` shape with its
/// dominating `(l.gt sum 0)` guard) stays a positive control.
pub fn xa_be_leaf_st_p4_head() -> Val {
    vec![
        "  (func p4c ((p val) (o val)) -> (val)",
        "    (attrs (effects read write alloc move hp trap div noreturn) (caps ffi) loop-opt)",
        "    (block entry ((p val) (o val)) (= (l_0 i64) (l.val.bits p)) (= (l_1 i64) (l.and l_0 (i 7))) (= (mgk1 b1) (l.eq l_1 (i 0)))",
        "      (br mgk1 orok_3 orn_1))",
        "    (block orn_1 () (= (mgk3 b1) (l.eq l_1 (i 6))) (br mgk3 orok_3 ortr_4))",
        "    (block ortr_4 () (attrs cold) (trap (sym type)))",
        "    (block orok_3 () (= (l_4 i64) (l.val.bits o)) (= (l_5 i64) (l.and l_4 (i 7))) (= (mgk6 b1) (l.eq l_5 (i 0))) (br mgk6 orok_8 orn_6))",
        "    (block orn_6 () (= (mgk8 b1) (l.eq l_5 (i 6))) (br mgk8 orok_8 ortr_9))",
        "    (block ortr_9 () (attrs cold) (trap (sym type)))",
        "    (block orok_8 () (= (v12 val) (h.const (i 0)) (facts fix)) (= (l_10 b1) (l.eq l_1 (i 0))) (br l_10 lb_0 lb_1))",
        "    (block lb_0 () (= (l_11 b1) (l.gt l_0 (i 0))) (br l_11 thn_10 orfx_25))",
        "    (block lb_1 () (attrs cold) (= (l_12 val) (call.rt (sym rt_b_gt) p v12)) (= (l_13 i64) (l.val.bits l_12))",
        "      (= (l_14 b1) (l.ne l_13 (i 7))) (br l_14 thn_10 orfx_25))",
        "    (block thn_10 () (= (sbm14 i64) (l.tc.load (type i64) (sym sandbox))) (= (sbc15 b1) (l.eq sbm14 (i 2))) (br sbc15 ffcl_12 sbo_14))",
        "    (block sbo_14 () (= (fpw16 i64) (l.val.bits p)) (= (fpt17 i64) (l.and fpw16 (i 7))) (= (fpf18 b1) (l.eq fpt17 (i 0)))",
        "      (br fpf18 ffp_15 ffcl_12))",
        "    (block ffp_15 () (= (fpp19 b1) (l.gt fpw16 (i 0))) (br fpp19 ffo_16 ffcl_12))",
        "    (block ffo_16 () (= (fow20 i64) (l.val.bits o)) (= (fot21 i64) (l.and fow20 (i 7))) (= (fof22 b1) (l.eq fot21 (i 0)))"
    ]
}

pub fn xa_be_leaf_st_p4_tail() -> Val {
    vec![
        "    (block fff_18 () (= (ffb25 i64) (l.shr fpw16 (i 3))) (= (ffp26 ptr) (l.i64.to.ptr ffb25) (cap ffi)) (= (ffo27 i64) (l.sar fow20 (i 3)))",
        "      (= (ffv28 i64) (l.loadx (type i64) ffp26 ffo27 (i 1) (i 0))) (= (ffh29 i64) (l.shl ffv28 (i 3))) (= (ffk30 i64) (l.sar ffh29 (i 3)))",
        "      (= (ffq31 b1) (l.eq ffk30 ffv28)) (br ffq31 ffok_19 ffcl_12))",
        "    (block ffok_19 () (= (ffx32 val) (l.fix.word ffh29) (attr tag0 t)) (jump ffjn_13 ffx32))",
        "    (block ffcl_12 () (attrs cold) (= (ffc33 val) (call.rt (sym rt_ffi_read_i64) p o) (cap ffi)) (jump ffjn_13 ffc33))",
        "    (block ffjn_13 ((ffr_34 val)) (= (l_15 i64) (l.val.bits ffr_34)) (= (l_16 i64) (l.and l_15 (i 7))) (= (mgk36 b1) (l.eq l_16 (i 0)))",
        "      (br mgk36 orok_23 orn_21))",
        "    (block orn_21 () (= (mgk38 b1) (l.eq l_16 (i 6))) (br mgk38 orok_23 ortr_24))",
        "    (block ortr_24 () (attrs cold) (trap (sym type)))",
        "    (block orok_23 () (ret ffr_34))",
        "    (block orfx_25 () (= (rfx43 val) (h.const (i -1)) (facts fix)) (ret rfx43)))"
    ]
}

pub fn xa_be_leaf_st_p4c_src() -> Val {
    xa_be_leaf_fx_mod(
        xa_append_fast(
            xa_be_leaf_st_p4_head(),
            xa_append_fast(
                vec![
                    "      (br fof22 okp ffcl_12))",
                    "    (block okp () (= (opos b1) (l.gt fow20 (i 0))) (br opos sib fff_18))",
                    "    (block sib () (= (fsu23 i64) (l.add fpw16 fow20)) (= (r5 val) (h.const (i 5)) (facts fix)) (ret r5))"
                ],
                xa_be_leaf_st_p4_tail()
            )
        )
    )
}

pub fn xa_be_leaf_st_p4_src() -> Val {
    xa_be_leaf_fx_mod(
        xa_append_fast(
            xa_be_leaf_st_p4_head(),
            xa_append_fast(
                vec![
                    "      (br fof22 ffs_17 ffcl_12))",
                    "    (block ffs_17 () (= (fsu23 i64) (l.add fpw16 fow20)) (= (fsk24 b1) (l.gt fsu23 (i 0))) (br fsk24 fff_18 ffcl_12))"
                ],
                xa_be_leaf_st_p4_tail()
            )
        )
    )
}

/// Sol R1 A2: unused effectful AIR-L results that R10 must never delete and the replay must never let a clone drop.
pub fn xa_be_leaf_st_eff_src(inst: Val) -> Val {
    concat("(air-module m (func f ((p val)) -> (val) (attrs (effects read write alloc trap sync) (caps ffi))", " (block entry ((p val)) (= (w i64) (l.val.bits p)) (= (b i64) (l.shr w (i 3))) (= (cp ptr) (l.i64.to.ptr b) (cap ffi))", " ", inst, " (= (r val) (h.const (i 1)) (facts fix)) (ret r))))")
}

pub fn xa_be_leaf_st_eff_insts() -> Val {
    vec![
        vec!["o", "l.xadd", "(= (o i64) (l.xadd (type i64) cp (i 0) (i 1)) (ord sc))"],
        vec!["q", "l.alloc.fill", "(= (q ptr) (l.alloc.fill (i 24) (i 6152) (i 1)))"],
        vec!["o", "l.cas", "(= (o i64) (l.cas (type i64) cp (i 8) (i 0) (i 1)) (ord sc))"],
        vec!["s", "l.sys", "(= (s i64) (l.sys getpid))"]
    ]
}

/// Per effectful fixture: R10 refuses the dead result, and a clone with the instruction dropped fails effect accounting.
pub fn xa_be_leaf_st_eff_cases(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let x = head(xs);
        let f = xa_be_leaf_st_fn(xa_be_leaf_st_eff_src(nth(2, x)), "");
        let ref_ = xa_be_leaf_rw_of_fn(f, vec![cons("p", "c-ptr")], "i64");
        xa_be_leaf_st_eff_cases(tail(xs), cons(
            vec![
                concat("r2-replay-rejects-dropped-unused-", nth(1, x)),
                xa_be_leaf_ub_effects_ok_p(f, xa_be_leaf_st_drop_op(f, "entry", nth(1, x)), None),
                None
            ],
            cons(
                vec![concat("r2-r10-refuses-unused-", nth(1, x)), xa_be_leaf_rw_r10(ref_, nth(0, x)), sym("fail")],
                cons(vec![concat("r2-effect-class-", nth(1, x)), xa_be_leaf_rw_effect_op_p(nth(1, x)), true], acc)
            )
        ))
    }
}

/// Sol R1 A3 / Sol R2-M1: R8 cold-block footprints; positive dead boxing and negatives (an effect after a non-terminal
/// call, a PURE instruction after the call, a second call, a box stored as a VALUE into a non-box destination, a box
/// escaping through the terminator). The single slow call must be the block's last instruction (Sections 3.4-3.5).
pub fn xa_be_leaf_st_r8_src(cold_body: Val) -> Val {
    concat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc trap) (caps ffi))", " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.eq w (i 0))) (br c ok cl)) (block ok () (ret x))", " (block cl () (attrs cold) ", cold_body, ") (block sink ((v val)) (ret v))))")
}

pub fn xa_be_leaf_st_r8(cold_body: Val) -> Val {
    xa_be_leaf_rw_r8(
        xa_be_leaf_rw_of_fn(
            xa_be_leaf_st_fn(xa_be_leaf_st_r8_src(cold_body), ""),
            vec![cons("x", "i64")],
            "i64"
        ),
        "cl"
    )
}

pub fn xa_be_leaf_st_r8_cases() -> Val {
    let box_ = "(= (p ptr) (l.alloc (i 16) (i 4312))) (l.store (type i64) p (i 8) w) (= (b val) (l.tag p (i 5)))";
    let q = "(= (qb i64) (l.shr w (i 3))) (= (q ptr) (l.i64.to.ptr qb) (cap ffi))";
    vec![
        vec![
            "r2-r8-dead-boxing-accepted",
            al_eq(xa_be_leaf_st_r8(concat(box_, " (= (r val) (call.rt (sym rt_ffi_write_f64) x b)) (ret r)")), sym("fail")),
            None
        ],
        vec![
            "r2-r8-trap-block-accepted",
            al_eq(xa_be_leaf_st_r8("(= (k i64) (l.add w (i 8))) (trap (sym type))"), sym("fail")),
            None
        ],
        vec![
            "r2-r8-effect-after-call-declines",
            xa_be_leaf_st_r8(concat(q, " (= (r val) (call.rt (sym rt_b_gt) x x)) (l.store (type i64) q (i 0) w) (ret r)")),
            sym("fail")
        ],
        vec![
            "r2-r8-second-call-declines",
            xa_be_leaf_st_r8("(= (r val) (call.rt (sym rt_b_gt) x x)) (= (r2 val) (call.rt (sym rt_b_gt) r x)) (ret r2)"),
            sym("fail")
        ],
        vec![
            "r2-r8-box-stored-as-value-declines",
            xa_be_leaf_st_r8(concat(box_, " ", q, " (l.store (type i64) q (i 0) b) (= (r val) (call.rt (sym rt_b_gt) x x)) (ret r)")),
            sym("fail")
        ],
        vec![
            "r2-r8-box-escapes-terminator-declines",
            xa_be_leaf_st_r8(concat(box_, " (= (r val) (call.rt (sym rt_b_gt) x b)) (jump sink b)")),
            sym("fail")
        ],
        vec![
            "r2-r8-no-call-no-trap-declines",
            xa_be_leaf_st_r8("(= (k i64) (l.add w (i 8))) (jump ok)"),
            sym("fail")
        ],
        vec![
            "r3-r8-pure-add-after-call-declines",
            xa_be_leaf_st_r8("(= (r val) (call.rt (sym rt_b_gt) x x)) (= (k i64) (l.add w (i 8))) (ret r)"),
            sym("fail")
        ],
        vec![
            "r3-r8-pure-after-call-then-jump-declines",
            xa_be_leaf_st_r8("(= (r val) (call.rt (sym rt_b_gt) x x)) (= (k i64) (l.shr w (i 3))) (jump sink r)"),
            sym("fail")
        ],
        vec![
            "r3-r8-pure-before-terminal-call-accepted",
            al_eq(xa_be_leaf_st_r8("(= (k i64) (l.add w (i 8))) (= (r val) (call.rt (sym rt_b_gt) x x)) (ret r)"), sym("fail")),
            None
        ],
        vec![
            "r3-r8-terminal-call-then-jump-accepted",
            al_eq(xa_be_leaf_st_r8("(= (r val) (call.rt (sym rt_b_gt) x x)) (jump sink r)"), sym("fail")),
            None
        ]
    ]
}

/// Sol R1 C4: a chain of nb blocks whose entry holds ni dead pure instructions and whose last block returns a constant
/// (ni + 1 AIR-L instructions in all).
pub fn xa_be_leaf_st_chain_src(nb: Val, ni: Val) -> Val {
    concat("(air-module m (func f ((x val)) -> (val) (block entry ((x val))", xa_be_leaf_st_dead_insts(ni, 0, ""), (if (nb > 1) { " (jump c1))" } else { " (= (r val) (h.const (i 1))) (ret r))" }), xa_be_leaf_st_chain_blks(1, nb, ""), "))")
}

pub fn xa_be_leaf_st_dead_insts(n: Val, k: Val, acc: Val) -> Val {
    if (k >= n) {
        acc
    } else {
        xa_be_leaf_st_dead_insts(n, al_wrap((k + 1)), concat(acc, " (= (d", k.to_string(), " i64) (l.add (i ", k.to_string(), ") (i 1)))"))
    }
}

pub fn xa_be_leaf_st_chain_blks(k: Val, nb: Val, acc: Val) -> Val {
    if (k >= nb) {
        acc
    } else if (k == al_wrap((nb - 1))) {
        concat(acc, " (block c", k.to_string(), " () (= (r val) (h.const (i 1))) (ret r))")
    } else {
        xa_be_leaf_st_chain_blks(al_wrap((k + 1)), nb, concat(acc, " (block c", k.to_string(), " () (jump c", (al_wrap((k + 1))).to_string(), "))"))
    }
}

pub fn xa_be_leaf_st_chain(nb: Val, ni: Val) -> Val {
    xa_be_leaf_st_unify(xa_be_leaf_st_chain_src(nb, ni), vec![cons("x", "i64")], "i64")
}

/// Wave 4C post-unbox size-cap helpers: `k` data-dependent non-collapsible `br` steps (`2k + 1` live blocks) and
/// `n` live chained `l.add` instructions (`n + 2` live AIR-L insts in 1 block).
pub fn xa_be_leaf_st_brchain_src(k: Val) -> Val {
    concat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))", " (jump b0))", xa_be_leaf_st_brchain_blks(0, k, ""), "))")
}

pub fn xa_be_leaf_st_brchain_blks(i: Val, k: Val, acc: Val) -> Val {
    if (i >= k) {
        concat(acc, " (block b", i.to_string(), " () (ret x))")
    } else {
        xa_be_leaf_st_brchain_blks(al_wrap((i + 1)), k, concat(acc, " (block b", i.to_string(), " () (= (c", i.to_string(), " b1) (l.eq w (i ", (al_wrap((al_wrap((i + 1)) * 8))).to_string(), ")))", " (br c", i.to_string(), " t", i.to_string(), " b", (al_wrap((i + 1))).to_string(), "))", " (block t", i.to_string(), " () (= (r", i.to_string(), " val) (h.const (i ", i.to_string(), "))) (ret r", i.to_string(), "))"))
    }
}

pub fn xa_be_leaf_st_liveinst_src(n: Val) -> Val {
    concat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (a0 i64) (l.val.bits x))", xa_be_leaf_st_live_adds(1, n, ""), " (= (r val) (l.fix.word a", n.to_string(), ")) (ret r))))")
}

pub fn xa_be_leaf_st_live_adds(i: Val, n: Val, acc: Val) -> Val {
    if (i > n) {
        acc
    } else {
        xa_be_leaf_st_live_adds(al_wrap((i + 1)), n, concat(acc, " (= (a", i.to_string(), " i64) (l.add a", (al_wrap((i - 1))).to_string(), " (i 8)))"))
    }
}

pub fn xa_be_leaf_st_size_cases() -> Val {
    let c96 = xa_be_leaf_st_chain(96, 0);
    let f385 = xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(385, 0), "");
    let f769 = xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(769, 0), "");
    let md_str_mod = tail(xa_air_parse_str("(air-module m (data s0 bytes \"abc\") (func f ((x val)) -> (val) (block entry ((x val)) (= (k val) (h.const (data s0))) (ret x))))"));
    let md_str_fn = head(xa_air_mod_funcs(md_str_mod));
    let md_str_md = xa_be_leaf_mod_data_pack(xa_air_mod_data(md_str_mod));
    let md_live_mod = tail(xa_air_parse_str("(air-module m (data s0 bytes \"abc\") (func f ((x val)) -> (val) (block entry ((x val)) (= (k val) (h.const (data s0))) (ret k))))"));
    let md_live_fn = head(xa_air_mod_funcs(md_live_mod));
    let md_live_md = xa_be_leaf_mod_data_pack(xa_air_mod_data(md_live_mod));
    let c512 = xa_be_leaf_st_chain(512, 0);
    let mref = if pairp(c512) {
        xa_be_leaf_ub_replay(
            xa_be_leaf_rw_of_fn(
                xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(512, 0), ""),
                vec![cons("x", "i64")],
                "i64"
            ),
            nth(2, c512)
        )
    } else {
        None
    };
    vec![
        vec!["r2-cap-96-blocks-accepted", pairp(c96), true],
        vec!["w4c-cap-pre-512-blocks-collapses-accepted", pairp(c512), true],
        vec![
            "w4c-cap-pre-512-idx-clean",
            (mapp(mref) && ((xa_list_len(mref.get("order")) == 1) && (mref.get("pc").len() == 0))),
            true
        ],
        vec!["w4e-cap-pre-768-blocks-collapses-accepted", pairp(xa_be_leaf_st_chain(768, 0)), true],
        vec!["w4e-cap-pre-769-blocks-declines", xa_be_leaf_st_chain(769, 0), None],
        vec!["w4e-cap-pre-4096-insts-dce-accepted", pairp(xa_be_leaf_st_chain(2, 4095)), true],
        vec!["w4e-cap-pre-4097-insts-declines", xa_be_leaf_st_chain(2, 4096), None],
        vec![
            "w4d-cap-post-383-live-blocks-accepted",
            pairp(xa_be_leaf_st_unify(xa_be_leaf_st_brchain_src(191), vec![cons("x", "i64")], "i64")),
            true
        ],
        vec![
            "w4d-cap-post-385-live-blocks-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_brchain_src(192), vec![cons("x", "i64")], "i64"),
            None
        ],
        vec![
            "w4d-cap-post-3000-live-insts-accepted",
            pairp(xa_be_leaf_st_unify(xa_be_leaf_st_liveinst_src(3000), vec![cons("x", "i64")], "i64")),
            true
        ],
        vec![
            "w4d-cap-post-3073-live-insts-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_liveinst_src(3073), vec![cons("x", "i64")], "i64"),
            None
        ],
        vec![
            "w4c-r3-dead-nonbigint-data-accepted",
            pairp(xa_be_leaf_unify_data(md_str_fn, vec![cons("x", "i64")], "i64", md_str_md)),
            true
        ],
        vec![
            "w4c-r3-live-nonbigint-data-declines",
            xa_be_leaf_unify_data(md_live_fn, vec![cons("x", "i64")], "i64", md_live_md),
            None
        ],
        vec!["r2-cap-size-ok-385-blocks", xa_be_leaf_ub_size_ok_p(f385), None],
        vec!["w4e-cap-pre-size-ok-769-blocks", xa_be_leaf_ub_pre_size_ok_p(f769), None],
        vec![
            "r2-cap-validator-rejects-oversize-fn-pre",
            if pairp(c96) {
                xa_be_leaf_ub_verify_fn(f769, nth(1, c96), vec![cons("x", "i64")], "i64", nth(2, c96))
            } else {
                sym("no-clone")
            },
            None
        ],
        vec![
            "w4c-cap-validator-rejects-oversize-lfn",
            if pairp(c96) {
                xa_be_leaf_ub_verify_fn(
                    xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(96, 0), ""),
                    f385,
                    vec![cons("x", "i64")],
                    "i64",
                    nth(2, c96)
                )
            } else {
                sym("no-clone")
            },
            None
        ],
        vec![
            "r2-cap-validator-accepts-96",
            if pairp(c96) {
                xa_be_leaf_ub_verify_fn(
                    xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(96, 0), ""),
                    nth(1, c96),
                    vec![cons("x", "i64")],
                    "i64",
                    nth(2, c96)
                )
            } else {
                sym("no-clone")
            },
            true
        ]
    ]
}

/// Scaling guards: linear iv visits on a 301-block multi-`l.val.bits` DAG, and `"r6-an"` invalidation on non-R6 steps.
pub fn xa_be_leaf_st_alias_dag_blks(i: Val, k: Val, acc: Val) -> Val {
    if (i >= k) {
        concat(acc, " (block b", i.to_string(), " () (ret x))")
    } else {
        xa_be_leaf_st_alias_dag_blks(al_wrap((i + 1)), k, concat(acc, " (block b", i.to_string(), " () (= (w", i.to_string(), " i64) (l.val.bits x)) (= (c", i.to_string(), " b1) (l.eq w", i.to_string(), " (i ", (al_wrap((al_wrap((i + 1)) * 8))).to_string(), ")))", " (br c", i.to_string(), " t", i.to_string(), " b", (al_wrap((i + 1))).to_string(), "))", " (block t", i.to_string(), " () (= (r", i.to_string(), " val) (h.const (i ", i.to_string(), "))) (ret r", i.to_string(), "))"))
    }
}

pub fn xa_be_leaf_st_scale_cases() -> Val {
    let dag_src = concat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump b0))", xa_be_leaf_st_alias_dag_blks(0, 150, ""), "))");
    let dag_fn = xa_be_leaf_st_fn(dag_src, "");
    let dag_an = xa_be_leaf_iv_analyze(dag_fn, map_put(HashMap::new(), "x", xa_be_leaf_iv_seed("tagged-61-signed")));
    let r6_src = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (dead i64) (l.add w (i 8))) (= (c b1) (l.eq w (i 8))) (br c t0 b1)) (block t0 () (= (r0 val) (h.const (i 1))) (ret r0)) (block b1 () (ret x))))";
    let r0 = xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(r6_src, ""), vec![cons("x", "i64")], "i64");
    let r1 = xa_be_leaf_ub_step(r0, vec![1, sym("r6"), "t0"]);
    let r2 = if al_eq(r1, sym("fail")) {
        sym("fail")
    } else {
        xa_be_leaf_ub_step(r1, vec![1, sym("r10"), "dead"])
    };
    let r3 = if al_eq(r2, sym("fail")) {
        sym("fail")
    } else {
        xa_be_leaf_ub_step(r2, vec![1, sym("r6"), "b1"])
    };
    vec![
        vec![
            "iv-dependents-ck-301-lvalbits-dag-succeeds",
            ((!(al_eq(dag_an, sym("fail")))) && mapp(dag_an)),
            true
        ],
        vec![
            "r6-an-cached-after-inplace-r6",
            ((!(al_eq(r1, sym("fail")))) && (!r1.get("r6-an").is_none())),
            true
        ],
        vec![
            "r6-an-cleared-by-non-r6-step",
            ((!(al_eq(r2, sym("fail")))) && r2.get("r6-an").is_none()),
            true
        ],
        vec![
            "r6-after-non-r6-step-reproves",
            ((!(al_eq(r3, sym("fail")))) && (!r3.get("r6-an").is_none())),
            true
        ]
    ]
}

/// Self-compare rf-map 'bot normalization (l.lt x x on [0, 1]) and R6 post-effect block rejection.
pub fn xa_be_leaf_st_r735_cases() -> Val {
    let sc_src = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (y i64) (l.and w (i 1))) (= (c b1) (l.lt y y)) (br c bad ok)) (block bad () (ret x)) (block ok () (= (r val) (h.const (i 1))) (ret r))))";
    let sc_fn = xa_be_leaf_st_fn(sc_src, "");
    let sc_an = xa_be_leaf_iv_analyze(sc_fn, map_put(HashMap::new(), "x", xa_be_leaf_iv_seed("tagged-61-signed")));
    let sc_bi = (if al_eq(sc_an, sym("fail")) { None } else { xa_be_leaf_iv_br_info(sc_an, 0) });
    let r6_src = "(air-module m (func f ((p val) (x val)) -> (val) (attrs (effects write) (caps ffi)) (block entry ((p val) (x val)) (= (wp i64) (l.val.bits p)) (= (b i64) (l.shr wp (i 3))) (= (q ptr) (l.i64.to.ptr b) (cap ffi)) (l.store (type i32) q (i 0) wp) (ret x))))";
    let r6_ref = xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(r6_src, ""), vec![cons("p", "c-ptr"), cons("x", "i64")], "u32");
    vec![
        vec!["rf-map-same-key-bot-normalized", (pairp(sc_bi) && al_eq(nth(1, sc_bi), sym("bot"))), true],
        vec!["rf-map-same-key-proves-false", (pairp(sc_bi) && al_eq(nth(0, sc_bi), sym("false"))), true],
        vec!["r6-rejects-chk-bail-after-own-block-store", xa_be_leaf_rw_r6(r6_ref, "entry"), sym("fail")]
    ]
}

/// Wave 4E adversarial regression pins (R5u64a fake head / unchecked fast-arm / nc==4 side effect / maybe-rebox cm /
/// non-deleted head l.select; R5s aliased mutable subtag-104 vector).
pub fn xa_be_leaf_st_w4e_rt_cases() -> Val {
    let md = xa_be_leaf_mod_data_pack(
        vec![
            vec!["bg_u64max", "bigint", 18446744073709551615i128],
            vec!["bg_smin", "bigint", -9223372036854775808]
        ]
    );
    let p_fa = concat("(air-module m (data bg_u64max bigint 18446744073709551615) (data bg_smin bigint -9223372036854775808)", " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))", "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (ks val) (h.const (data bg_smin)))", "   (= (u val) (call.rt (sym rt_div2) ku n)) (= (xw i64) (l.val.bits x)) (= (xs i64) (l.sar xw (i 3)))", "   (= (xt i64) (l.and xs (i 7))) (= (xc b1) (l.eq xt (i 0))) (br xc fn cn))", "  (block fn () (= (k0 val) (h.const (i 0))) (jump jn k0))", "  (block cn () (attrs cold) (= (ad val) (call.rt (sym rt_add2) ks u)) (jump jn ad))", "  (block jn ((rv val)) (= (rw i64) (l.val.bits rv)) (= (rt i64) (l.and rw (i 7))) (= (rc b1) (l.eq rt (i 0))) (br rc cf cc))", "  (block cf () (= (fc b1) (l.lt rw (i 0))) (br fc r1 r0))", "  (block cc () (attrs cold) (= (z1 val) (h.const (i 0))) (= (cr val) (call.rt (sym rt_b_lt) rv z1))", "   (= (cw i64) (l.val.bits cr)) (= (cc0 b1) (l.ne cw (i 7))) (br cc0 r1 r0))", "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))", "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))");
    let p_fc = concat("(air-module m (data bg_u64max bigint 18446744073709551615)", " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))", "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))", "   (= (xw i64) (l.val.bits x)) (= (xs i64) (l.sar xw (i 3))) (= (xt i64) (l.and xs (i 7))) (= (xc b1) (l.eq xt (i 0))) (br xc cf cc))", "  (block cf () (= (fc b1) (l.eq xw (i 80))) (br fc r1 r0))", "  (block cc () (attrs cold) (= (cr val) (call.rt (sym rt_b_lt) u n))", "   (= (cw i64) (l.val.bits cr)) (= (cc0 b1) (l.ne cw (i 7))) (br cc0 r1 r0))", "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))", "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))");
    let p_rc = concat("(air-module m (data bg_u64max bigint 18446744073709551615)", " (func f ((n val) (m val) (b val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((n val) (m val) (b val)) (= (nw i64) (l.val.bits n)) (= (mw i64) (l.val.bits m))", "   (= (bw i64) (l.val.bits b)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b0 bad))", "  (block b0 () (= (c1 b1) (l.gt mw (i 0))) (br c1 b0b bad))", "  (block b0b () (= (c2 b1) (l.ge bw (i 0))) (br c2 b1 bad))", "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u1 val) (call.rt (sym rt_div2) ku n)) (jump b2))", "  (block b2 () (= (u2 val) (call.rt (sym rt_div2) ku m)) (= (uw i64) (l.val.bits u1)) (= (orw i64) (l.or uw bw))", "   (= (tg i64) (l.and orw (i 7))) (= (tc b1) (l.eq tg (i 0))) (br tc cf cc))", "  (block cf () (= (fc b1) (l.lt uw bw)) (br fc (jn u1) (jn u2)))", "  (block cc () (attrs cold) (= (cr val) (call.rt (sym rt_b_lt) u1 b)) (= (cw i64) (l.val.bits cr))", "   (= (cc0 b1) (l.ne cw (i 7))) (br cc0 (jn u1) (jn u2)))", "  (block jn ((c val)) (= (cw2 i64) (l.val.bits c)) (= (orw2 i64) (l.or cw2 bw)) (= (tg2 i64) (l.and orw2 (i 7)))", "   (= (tc2 b1) (l.eq tg2 (i 0))) (br tc2 cf2 cc2))", "  (block cf2 () (= (fc2 b1) (l.lt cw2 bw)) (br fc2 r1 r0))", "  (block cc2 () (attrs cold) (= (cr2 val) (call.rt (sym rt_b_lt) c b)) (= (cw3 i64) (l.val.bits cr2))", "   (= (cc20 b1) (l.ne cw3 (i 7))) (br cc20 r1 r0))", "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))", "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))");
    let p_hs = concat("(air-module m (data bg_u64max bigint 18446744073709551615)", " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))", "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))", "   (= (s val) (l.select c0 u x)) (ret s))", "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))");
    let p_vm = concat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val)) (= (p ptr) (l.alloc (i 32) (i 8296))) (l.store (type i64) p (i 8) (i 2))", "  (l.store (type val) p (i 16) x) (l.store (type val) p (i 24) x) (= (b val) (l.tag p (i 5))) (jump b1 b))", " (block b1 ((al val)) (= (k99 val) (h.const (i 99))) (l.store (type val) al (i 11) k99)", "  (= (v val) (l.load (type val) b (i 11))) (ret v))))");
    let p_nc4 = concat("(air-module m (data bg_u64max bigint 18446744073709551615)", " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))", "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))", "   (= (uw i64) (l.val.bits u)) (= (ow i64) (l.or uw nw)) (= (tg i64) (l.and ow (i 7))) (= (tc b1) (l.eq tg (i 0))) (br tc cf cc))", "  (block cf () (= (fc b1) (l.lt uw nw)) (br fc r1 r0))", "  (block cc () (attrs cold) (= (sd val) (call.rt (sym rt_b_println) x)) (= (cr val) (call.rt (sym rt_b_lt) u n))", "   (= (cw i64) (l.val.bits cr)) (= (cc0 b1) (l.ne cw (i 7))) (br cc0 r1 r0))", "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))", "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))");
    let p_ge = concat("(air-module m (data bg_u64max bigint 18446744073709551615)", " (func f ((n val) (b val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((n val) (b val)) (= (nw i64) (l.val.bits n)) (= (bw i64) (l.val.bits b))", "   (= (c0 b1) (l.gt nw (i 0))) (br c0 b0 bad))", "  (block b0 () (= (c1 b1) (l.ge bw (i 0))) (br c1 b1 bad))", "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))", "   (= (uw i64) (l.val.bits u)) (= (ow i64) (l.or uw bw)) (= (tg i64) (l.and ow (i 7))) (= (tc b1) (l.eq tg (i 0))) (br tc cf cc))", "  (block cf () (= (fc b1) (l.ge uw bw)) (br fc (jn u) (jn b)))", "  (block cc () (attrs cold) (= (cr val) (call.rt (sym rt_b_ge) u b)) (= (cw i64) (l.val.bits cr))", "   (= (cc0 b1) (l.ne cw (i 7))) (br cc0 (jn u) (jn b)))", "  (block jn ((rv val)) (ret rv)) (block bad () (= (vb val) (h.const (i -1))) (ret vb))))");
    vec![
        vec![
            "w4e-rt-r5u64a-fake-head-arith-declines",
            xa_be_leaf_rw_r5u64a(
                xa_be_leaf_rw_of_fn_ex(
                    xa_be_leaf_st_fn(p_fa, ""),
                    vec![cons("n", "int"), cons("x", "int")],
                    "i64",
                    xa_be_leaf_md_bigs(md)
                )
            ),
            sym("fail")
        ],
        vec![
            "w4e-rt-r5u64a-fake-head-cmp-declines",
            xa_be_leaf_rw_r5u64a(
                xa_be_leaf_rw_of_fn_ex(
                    xa_be_leaf_st_fn(p_fc, ""),
                    vec![cons("n", "int"), cons("x", "int")],
                    "i64",
                    xa_be_leaf_md_bigs(md)
                )
            ),
            sym("fail")
        ],
        vec![
            "w4e-rt-r5u64a-cmp-nc4-sideeff-declines",
            xa_be_leaf_rw_r5u64a(
                xa_be_leaf_rw_of_fn_ex(
                    xa_be_leaf_st_fn(p_nc4, ""),
                    vec![cons("n", "int"), cons("x", "int")],
                    "i64",
                    xa_be_leaf_md_bigs(md)
                )
            ),
            sym("fail")
        ],
        vec![
            "w4e-rt-r5u64a-cmp-nonrebox-arm-escape-declines",
            xa_be_leaf_rw_r5u64a(
                xa_be_leaf_rw_of_fn_ex(
                    xa_be_leaf_st_fn(p_ge, ""),
                    vec![cons("n", "int"), cons("b", "int")],
                    "i64",
                    xa_be_leaf_md_bigs(md)
                )
            ),
            sym("fail")
        ],
        vec![
            "w4e-rt-r5u64a-rebox-cm-param-accepts-clean",
            pairp(
                xa_be_leaf_unify_data(
                    xa_be_leaf_st_fn(p_rc, ""),
                    vec![cons("n", "int"), cons("m", "int"), cons("b", "int")],
                    "i64",
                    md
                )
            ),
            true
        ],
        vec![
            "w4e-rt-r5u64a-head-select-escape-declines",
            xa_be_leaf_rw_r5u64a(
                xa_be_leaf_rw_of_fn_ex(
                    xa_be_leaf_st_fn(p_hs, ""),
                    vec![cons("n", "int"), cons("x", "int")],
                    "i64",
                    xa_be_leaf_md_bigs(md)
                )
            ),
            sym("fail")
        ],
        vec![
            "w4e-rt-r5s-aliased-vec-mut-declines",
            xa_be_leaf_rw_r5s(
                xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(p_vm, ""), vec![cons("x", "int")], "i64", HashMap::new()),
                "p"
            ),
            sym("fail")
        ]
    ]
}

/// Round-2 rewrite / replay / admission cases.
pub fn xa_be_leaf_st_r2_rw_cases() -> Val {
    let p4 = xa_be_leaf_st_unify(xa_be_leaf_st_p4_src(), vec![cons("p", "c-ptr"), cons("o", "i32")], "int");
    let p4c = xa_be_leaf_st_unify(xa_be_leaf_st_p4c_src(), vec![cons("p", "c-ptr"), cons("o", "i32")], "int");
    let xadd = xa_be_leaf_st_unify(xa_be_leaf_st_eff_src(nth(2, head(xa_be_leaf_st_eff_insts()))), vec![cons("p", "c-ptr")], "i64");
    xa_append_fast(
        vec![
            vec![
                "r2-p4-dominating-sum-guard-r3",
                (pairp(p4) && (!((member("r3", xa_be_leaf_st_rules(nth(2, p4)))).is_none()))),
                true
            ],
            vec!["r2-p4c-sibling-sum-declines", p4c, None],
            vec!["r2-live-unused-xadd-declines", xadd, None],
            vec![
                "r2-effects-ok-identity",
                {
                    let f = xa_be_leaf_st_fn(xa_be_leaf_st_eff_src(nth(2, head(xa_be_leaf_st_eff_insts()))), "");
                    xa_be_leaf_ub_effects_ok_p(f, f, None)
                },
                true
            ],
            vec!["r2-pure-op-whitelist-l-add", xa_be_leaf_rw_pure_op_p("l.add"), true],
            vec!["r2-unknown-op-effectful", xa_be_leaf_rw_effect_op_p("l.future.op"), true],
            vec!["r2-fp-op-effectful", xa_be_leaf_rw_effect_op_p("l.fadd"), true]
        ],
        xa_append_fast(
            xa_be_leaf_st_eff_cases(xa_be_leaf_st_eff_insts(), None),
            xa_append_fast(
                xa_be_leaf_st_r8_cases(),
                xa_append_fast(
                    xa_be_leaf_st_size_cases(),
                    xa_append_fast(
                        xa_be_leaf_st_scale_cases(),
                        xa_append_fast(xa_be_leaf_st_r735_cases(), xa_be_leaf_st_w4e_rt_cases())
                    )
                )
            )
        )
    )
}

/// All Part A and Part B self-tests: "OK <n>" or raises.
pub fn xa_be_leaf_selftest_all() -> Val {
    let a = xa_be_leaf_iv_selftest();
    let b = xa_be_leaf_unify_selftest();
    let c = xa_be_leaf_replay_selftest();
    let d = xa_be_leaf_verify_selftest();
    let e = xa_be_leaf_backend_selftest();
    let f = xa_be_leaf_partc_selftest();
    concat("OK iv=", a, " unify=", b, " replay=", c, " verify=", d, " backend=", e, " partc=", f)
}

