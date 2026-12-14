// [Alien pure view (rust) | 193 fns, 0 structs | 0 effectful]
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
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Key of AIR position `(bid, idx)`.
// local
fn xav_a64_csp_pk(bid: i64, idx: i64) -> i64 {
    al_wrap((al_wrap((al_wrap((bid + 1)) * 65536)) + al_wrap((idx + 1))))
}

/// True when `call.clo` instruction `pi` (val-ty `vt`) takes the two-path lowering of xa-be-a64-emit-call-clo-ex: at
/// most 8 arguments after the closure, at most one destination and only GPR arguments.
// local
fn xav_a64_csp_clo_two_p(pi: Vec<Val>, vt: HashMap<Val, Val>) -> bool {
    let args = (if pairp(nth(2, pi)) { tail(nth(2, pi)) } else { None });
    if (xav_list_len(args) <= 8) {
        if (xav_list_len(nth(0, pi)) <= 1) {
            xav_list_fold(
                (|ok: bool, a| -> bool {
                    if al_truthy(&(ok)) {
                        {
                            let ty = (if symbolp(a) { al_map_get_or(vt, a.to_string(), "val") } else { "val" });
                            (!(al_truthy(&(member(ty, vec!["f64", "f32", "vec"])))))
                        }
                    } else {
                        None
                    }
                }),
                true,
                args
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Expected hot path of AIR instruction `pi`: "fast" for a two-path `call.clo`, else "main".
// local
fn xav_a64_csp_hot_path(pi: Val, vt: HashMap<Val, Val>) -> String {
    if (pairp(pi) && (nth(1, pi) == "call.clo") && al_truthy(&(xav_a64_csp_clo_two_p(pi, vt)))) {
        "fast"
    } else {
        "main"
    }
}

/// Total number of AIR positions (instructions and terminators) of `af`.
// local
fn xav_a64_csp_npos(af: Vec<Val>) -> i64 {
    xav_list_fold(
        (|acc: i64, b| -> i64 {
            al_wrap((acc + al_wrap(((al_at(b, 6)).len() + 1))))
        }),
        0,
        al_at(af, 1)
    )
}

/// Walk of A-CSP-0 over the imap entries `es` in order: `(values err S0 hot-map cold-map)`. The ranges are contiguous from
/// the first start to `n` (hot, cold and duplicate ranges may interleave: a pass can place out-of-line code between hot
/// blocks or copy a block's code elsewhere); each AIR position has one hot range on its lowering's hot path, each
/// block's hot ranges come in instruction order from 0 to its terminator as one group among the hot ranges, each cold
/// range has an owner with a hot range (or the prologue, `(-1 -1)`), at most one per owner, on `slow` exactly for a
/// two-path `call.clo`, and any number of duplicate ranges may name a hot position (xav-a64-csp-dup-ent-err; `dg` maps
/// `(bid . K)` to the next position of copy `K`). `cur` is
/// `(bid . next-idx)` of the open hot block, `seen` the finished blocks; the duplicate ranges are kept in the cold map
/// under xav-a64-csp-dup-key.
// local
fn xav_a64_csp_imap_walk(es: Vec<Val>, af: Vec<Val>, n: i64, cur: Val, seen: HashMap<Val, Val>, s0: i64, pe: i64, hm: HashMap<Val, Val>, cm: HashMap<Val, Val>, k: i64, dg: HashMap<Val, Val>) -> (Option<String>, i64, HashMap<Val, Val>, HashMap<Val, Val>) {
    if es.is_none() {
        if (!(pe == n)) {
            ("imap ranges do not reach the end of the function", s0, hm, cm)
        } else if (!(k == xav_a64_csp_npos(af))) {
            ("imap does not hold one hot range per AIR instruction", s0, hm, cm)
        } else if (pairp(cur) &&
            (!(tail(cur) == al_wrap(((al_at(al_at(al_at(af, 10), head(cur)), 6)).len() + 1))))) {
            (concat("imap block ", head(cur).to_string(), " ends before its terminator"), s0, hm, cm)
        } else {
            xav_a64_csp_cold_owners_err(af, hm, cm, s0)
        }
    } else {
        let e = head(es);
        let path = xav_a64_csp_path(nth(2, e));
        let cold = ((path == "slow") || (path == "rt-cold"));
        let dup = (path == "dup");
        let pro = (path == "pro");
        let err = (if (!((nth(3, e) <= nth(4, e)) && (nth(4, e) <= n))) { concat("imap range out of order: ", e.to_string()) } else { (if ((pe >= 0) && (!(nth(3, e) == pe))) { concat("imap ranges leave a gap or overlap at ", e.to_string()) } else { (if al_truthy(&(cold)) { xav_a64_csp_cold_ent_err(af, e, cm) } else { (if al_truthy(&(dup)) { xav_a64_csp_dup_ent_err(af, e, dg) } else { (if al_truthy(&(pro)) { if ((nth(0, e) == -1) && (nth(1, e) == -1) && (nth(3, e) < nth(4, e))) {
            None
        } else {
            concat("malformed imap prologue range: ", e.to_string())
        } } else { xav_a64_csp_hot_ent_err(af, e, cur, seen) }) }) }) }) });
        if (!err.is_none()) {
            (err, s0, hm, cm)
        } else if al_truthy(&(pro)) {
            xav_a64_csp_imap_walk(tail(es), af, n, cur, seen, (if (s0 < 0) { nth(3, e) } else { s0 }), nth(4, e), hm, map_put(cm, al_wrap((-1099511627776 - nth(3, e))), vec![nth(3, e), nth(4, e)]), k, dg)
        } else if al_truthy(&(cold)) {
            xav_a64_csp_imap_walk(tail(es), af, n, cur, seen, (if (s0 < 0) { nth(3, e) } else { s0 }), nth(4, e), hm, {
                let ck = if ((nth(0, e) == -1) && (nth(1, e) == -1)) {
                    al_wrap((-2199023255552 - nth(3, e)))
                } else {
                    xav_a64_csp_pk(nth(0, e), nth(1, e))
                };
                map_put(cm, ck, vec![nth(3, e), nth(4, e), nth(2, e)])
            }, k, dg)
        } else if al_truthy(&(dup)) {
            xav_a64_csp_imap_walk(tail(es), af, n, cur, seen, (if (s0 < 0) { nth(3, e) } else { s0 }), nth(4, e), hm, {
                let dk = xav_a64_csp_dup_key(nth(0, e), nth(1, e));
                map_put(cm, dk, cons(vec![nth(3, e), nth(4, e), nth(1, nth(2, e))], al_map_get_or(cm, dk, None)))
            }, k, map_put(dg, cons(nth(0, e), nth(1, nth(2, e))), al_wrap((nth(1, e) + 1))))
        } else {
            let newb = (cur.is_none() || (!(head(cur) == nth(0, e))));
            xav_a64_csp_imap_walk(tail(es), af, n, cons(nth(0, e), al_wrap((nth(1, e) + 1))), (if (al_truthy(&(newb)) && pairp(cur)) { map_put(seen, head(cur), true) } else { seen }), (if (s0 < 0) { nth(3, e) } else { s0 }), nth(4, e), map_put(hm, xav_a64_csp_pk(nth(0, e), nth(1, e)), vec![nth(3, e), nth(4, e), nth(2, e)]), cm, al_wrap((k + 1)), dg)
        }
    }
}

/// Cold-map key of the duplicate ranges `((s e K) ...)` of AIR position `(bid, idx)` (negative: no cold range key).
// local
fn xav_a64_csp_dup_key(bid: i64, idx: i64) -> i64 {
    al_wrap((-1 - xav_a64_csp_pk(bid, idx)))
}

/// Diagnostic for the duplicate imap entry `e` = `(bid idx (dup K) s e)`, or nil: an AIR position on the lowering's
/// `main` hot path (no two-path `call.clo`). A duplicate carries no call (xav-a64-csp-dup-call-err) and no def anchor
/// (its owner path `dup` matches none), so its code only moves and computes words; the edges leaving it rename like its
/// position's (xav-a64-csp-edge-ren).
// local
fn xav_a64_csp_dup_ent_err(af: Vec<Val>, e: Vec<Val>, dg: HashMap<Val, Val>) -> Option<String> {
    let pi = xav_a64_csp_air_ins(af, nth(0, e), nth(1, e));
    if pi.is_none() {
        concat("imap names no AIR instruction: ", e.to_string())
    } else if (!(xav_a64_csp_hot_path(pi, al_at(af, 3)) == "main")) {
        concat("imap duplicate of a two-path instruction: ", e.to_string())
    } else {
        None
    }
}

/// Diagnostic for the hot imap entry `e` under the open block `cur` and the finished blocks `seen`, or nil.
// local
fn xav_a64_csp_hot_ent_err(af: Vec<Val>, e: Vec<Val>, cur: Val, seen: HashMap<Val, Val>) -> Option<String> {
    let bid = nth(0, e);
    let idx = nth(1, e);
    let pi = xav_a64_csp_air_ins(af, bid, idx);
    let newb = (cur.is_none() || (!(head(cur) == bid)));
    if pi.is_none() {
        concat("imap names no AIR instruction: ", e.to_string())
    } else if (!(xav_a64_csp_path(nth(2, e)) == xav_a64_csp_hot_path(pi, al_at(af, 3)))) {
        concat("imap hot path of ", e.to_string(), " is not the lowering path of ", nth(1, pi))
    } else if (al_truthy(&(newb)) &&
        pairp(cur) &&
        (!(tail(cur) == al_wrap(((al_at(al_at(al_at(af, 10), head(cur)), 6)).len() + 1))))) {
        concat("imap block ", head(cur).to_string(), " ends before its terminator")
    } else if (al_truthy(&(newb)) && seen.contains_key(bid)) {
        concat("imap block ", bid.to_string(), " is not contiguous")
    } else if (!(idx == (if al_truthy(&(newb)) { 0 } else { tail(cur) }))) {
        concat("imap ranges of block ", bid.to_string(), " are not in AIR order at ", e.to_string())
    } else {
        None
    }
}

/// Diagnostic for the cold imap entry `e` (cold ranges so far `cm`), or nil: a non-empty range, at most one per owner, on
/// the `slow` path exactly for a two-path `call.clo`.
// local
fn xav_a64_csp_cold_ent_err(af: Vec<Val>, e: Vec<Val>, cm: HashMap<Val, Val>) -> Option<String> {
    let pi = xav_a64_csp_air_ins(af, nth(0, e), nth(1, e));
    let two = if pairp(pi) {
        (if (nth(1, pi) == "call.clo") { xav_a64_csp_clo_two_p(pi, al_at(af, 3)) } else { None })
    } else {
        None
    };
    if (!(nth(3, e) < nth(4, e))) {
        concat("imap cold range is empty: ", e.to_string())
    } else if ((!((nth(0, e) == -1) && (nth(1, e) == -1))) &&
        cm.contains_key(xav_a64_csp_pk(nth(0, e), nth(1, e)))) {
        concat("imap owner has two cold ranges: ", e.to_string())
    } else if (!(al_eq((xav_a64_csp_path(nth(2, e)) == "slow"), two))) {
        concat("imap cold path of ", e.to_string(), " does not match its lowering")
    } else {
        None
    }
}

/// Final A-CSP-0 walk result: every cold range's owner has a hot range (or is the prologue).
// local
fn xav_a64_csp_cold_owners_err(af: Vec<Val>, hm: HashMap<Val, Val>, cm: HashMap<Val, Val>, s0: i64) -> (Option<String>, i64, HashMap<Val, Val>, HashMap<Val, Val>) {
    let bad = al_map_fold((|acc: Val, key: i64, r| -> Val {
        if ((!acc.is_none()) || (key < 0) || hm.contains_key(key) || (key == xav_a64_csp_pk(-1, -1))) {
            acc
        } else {
            concat("imap cold range has no owner: ", r.to_string())
        }
    }), None, cm);
    (bad, s0, hm, cm)
}

/// Map `label -> defining index` of `v`.
// local
fn xav_a64_csp_lbl_map(v: Vec<Val>, i: i64, n: i64, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i >= n) {
        m
    } else if al_eq(head(al_at(v, i)), sym("lbl")) {
        xav_a64_csp_lbl_map(v, al_wrap((i + 1)), n, map_put(m, xav_i1(al_at(v, i)), i))
    } else {
        xav_a64_csp_lbl_map(v, al_wrap((i + 1)), n, m)
    }
}

/// Diagnostic for a cold range `(s e)` of owner hot range `(hs he)`: its first instruction is a label targeted from the
/// owner's hot range and from nowhere outside the two ranges, and it ends in `b` back into the owner's hot range (or a
/// direct AIR successor block of its owner when jump-threading folded a trivial jump), or in a noreturn trap (`brk #0`),
/// or (`falls-p`) falls through into a duplicate of code after its owner.
/// True when v[j, e) contains only straight-line non-branching non-label ops (and calls only to noreturn traps).
// local
fn xav_a64_csp_pure_trap_p(v: Vec<Val>, j: i64, e: i64) -> bool {
    if (j >= e) {
        true
    } else {
        let ins = al_at(v, j);
        if (al_eq(head(ins), sym("lbl")) ||
            al_eq(head(ins), sym("ret")) ||
            al_eq(head(ins), sym("br")) ||
            al_eq(head(ins), sym("blr")) ||
            al_truthy(&(xav_a64_csp_br_p(ins)))) {
            None
        } else if (al_eq(head(ins), sym("bl")) && (!al_truthy(&(xav_a64_trap_lbl_p(xav_i1(ins)))))) {
            None
        } else {
            xav_a64_csp_pure_trap_p(v, al_wrap((j + 1)), e)
        }
    }
}

// local
fn xav_a64_csp_cold_shape_err(af: Vec<Val>, v: Vec<Val>, s: i64, e: i64, hs: i64, he: i64, lm: HashMap<Val, Val>, falls_p: bool, ok: i64, hm: HashMap<Val, Val>) -> Option<String> {
    let l0 = al_at(v, s);
    let lbl = (if al_eq(head(l0), sym("lbl")) { xav_i1(l0) } else { None });
    let last = al_at(v, al_wrap((e - 1)));
    let tgt = xav_a64_csp_br_tgt(last);
    let ti = (if tgt.is_none() { -1 } else { al_map_get_or(lm, tgt, -1) });
    let refs = xav_a64_csp_lbl_refs(v, 0, v.len(), lbl, None);
    if lbl.is_none() {
        concat("@", s.to_string(), ": cold range does not begin with a label")
    } else if (!(al_truthy(&(xav_list_fold(
        (|acc: bool, j| -> bool {
            (if al_truthy(&(acc)) { acc } else { ((j >= hs) && (j < he)) })
        }),
        None,
        refs
    ))))) {
        concat("@", s.to_string(), ": cold range is not entered from its owner's hot range")
    } else if ((!(al_eq(head(last), sym("brk")) &&
            (al_wrap((e - s)) <= 7) &&
            al_truthy(&(xav_a64_csp_pure_trap_p(v, al_wrap((s + 1)), al_wrap((e - 1))))))) &&
        (!(al_truthy(&(xav_list_fold(
            (|ok2: bool, j| -> bool {
                (if al_truthy(&(ok2)) { (((j >= hs) && (j < he)) || ((j >= s) && (j < e))) } else { None })
            }),
            true,
            refs
        )))))) {
        concat("@", s.to_string(), ": cold range is entered from outside its owner")
    } else if al_eq(head(last), sym("brk")) {
        None
    } else if (al_truthy(&(member(head(last), vec![sym("b"), sym("b-far")]))) && (ti >= hs) && (ti < he)) {
        None
    } else if (al_truthy(&(member(head(last), vec![sym("b"), sym("b-far")]))) &&
        (ti >= 0) &&
        al_truthy(&(xav_a64_csp_cold_rejoin_succ_p(af, v, hm, ti, ok)))) {
        None
    } else if (al_truthy(&(falls_p)) && (!al_truthy(&(xav_a64_csp_br_p(last))))) {
        None
    } else {
        concat("@", (al_wrap((e - 1))).to_string(), ": cold range neither rejoins its owner's hot range nor ends in a noreturn trap")
    }
}

/// True when branch target index `ti` is at the start (ignoring leading labels) of a direct AIR successor block of the
/// owner block encoded in `ok`.
// local
fn xav_a64_csp_cold_rejoin_succ_p(af: Vec<Val>, v: Vec<Val>, hm: HashMap<Val, Val>, ti: i64, ok: i64) -> bool {
    let ob = al_wrap(((ok >> 16) - 1));
    if ((ob < 0) || (ob >= al_at(af, 6))) {
        None
    } else {
        xav_list_fold(
            (|hit: bool, e| -> bool {
                if al_truthy(&(hit)) {
                    true
                } else {
                    let h = al_map_get_or(hm, xav_a64_csp_pk(head(e), 0), None);
                    if pairp(h) {
                        if (ti >= nth(0, h)) {
                            (if (ti <= nth(1, h)) { xav_a64_csp_nocode_p(v, nth(0, h), ti) } else { None })
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }
            }),
            None,
            al_at(al_at(af, 7), ob)
        )
    }
}

/// Diagnostic for a prologue-owned cold range v[s, e) (stack-guard, fuel and shrink-wrap stub code), or nil: it holds
/// no call other than a noreturn trap.
// local
fn xav_a64_csp_stub_err(v: Vec<Val>, s: i64, e: i64) -> Option<String> {
    if (s >= e) {
        None
    } else if (al_truthy(&(member(head(al_at(v, s)), vec![sym("bl"), sym("blr")]))) &&
        (!(al_truthy(&(xav_a64_csp_noreturn_p(xav_i1(al_at(v, s))))) &&
            (al_wrap((s + 1)) < e) &&
            al_eq(head(al_at(v, al_wrap((s + 1)))), sym("brk"))))) {
        concat("@", s.to_string(), ": call in a prologue-owned cold range")
    } else {
        xav_a64_csp_stub_err(v, al_wrap((s + 1)), e)
    }
}

/// Indices of the branches of v[i, n) targeting `lbl`, on `acc`.
// local
fn xav_a64_csp_lbl_refs(v: Vec<Val>, i: i64, n: i64, lbl: Val, acc: Vec<Val>) -> Vec<Val> {
    if ((i >= n) || lbl.is_none()) {
        acc
    } else if (xav_a64_csp_br_tgt(al_at(v, i)) == lbl) {
        xav_a64_csp_lbl_refs(v, al_wrap((i + 1)), n, lbl, cons(i, acc))
    } else {
        xav_a64_csp_lbl_refs(v, al_wrap((i + 1)), n, lbl, acc)
    }
}

/// Owner vector of `n` instructions: `(vec bid idx path cold-p)` for every index of a hot, cold or duplicate range, nil in
/// the prologue region and a `(pro)` range.
// local
fn xav_a64_csp_owners(es: Vec<Val>, n: i64) -> Vec<Val> {
    xav_a64_csp_range_vec(reverse(
        xav_list_fold(
            (|a: Vec<Val>, e| -> Vec<Val> {
                cons(
                    vec![
                        nth(3, e),
                        nth(4, e),
                        if (xav_a64_csp_path(nth(2, e)) == "pro") {
                            None
                        } else {
                            vec![
                                nth(0, e),
                                nth(1, e),
                                xav_a64_csp_path(nth(2, e)),
                                member(xav_a64_csp_path(nth(2, e)), vec!["slow", "rt-cold"])
                            ]
                        }
                    ],
                    a
                )
            }),
            None,
            es
        )
    ), n)
}

/// `k` nils on `acc`.
// local
fn xav_a64_csp_nils(k: i64, acc: Vec<Val>) -> Vec<Val> {
    if (k <= 0) {
        acc
    } else {
        xav_a64_csp_nils(al_wrap((k - 1)), cons(None, acc))
    }
}

/// Vector of `n` entries holding `o` at every index of each `(s e o)` of the ascending disjoint ranges `rs`, nil
/// elsewhere (built as one list, linear in `n`).
// local
fn xav_a64_csp_range_vec(rs: Vec<Val>, n: i64) -> Vec<Val> {
    apply(vec, xav_a64_csp_range_list(reverse(rs), n, None))
}

/// Entries [0, p) of xav-a64-csp-range-vec for the descending ranges `rs`, onto `acc`.
// local
fn xav_a64_csp_range_list(rs: Vec<Val>, p: i64, acc: Vec<Val>) -> Vec<Val> {
    if rs.is_none() {
        xav_a64_csp_reps(al_wrap((p - 0)), None, acc)
    } else {
        let r = head(rs);
        let s = nth(0, r);
        let e = (if (nth(1, r) < p) { nth(1, r) } else { p });
        xav_a64_csp_range_list(tail(rs), (if (s < p) { s } else { p }), xav_a64_csp_reps(al_wrap((e - (if (s < e) { s } else { e }))), nth(2, r), xav_a64_csp_reps(al_wrap((p - e)), None, acc)))
    }
}

/// `k` copies of `x` on `acc`.
// local
fn xav_a64_csp_reps(k: i64, x: Val, acc: Vec<Val>) -> Vec<Val> {
    if (k <= 0) {
        acc
    } else {
        xav_a64_csp_reps(al_wrap((k - 1)), x, cons(x, acc))
    }
}

/// A-CSP-0 imap check of entry ranges `es` against `af`: `(values err bind)` with
/// `bind = (vec owners hot-map cold-map S0 H)` (S0 the body start, H the hot end).
// local
fn xav_a64_csp_imap_check(es: Vec<Val>, af: Vec<Val>, v: Vec<Val>) -> (Option<String>, Val) {
    let n = v.len();
    let (e1, s0, hm, cm0) = xav_a64_csp_imap_walk(es, af, n, None, HashMap::new(), -1, -1, HashMap::new(), HashMap::new(), 0, HashMap::new());
    if (!e1.is_none()) {
        (e1, None)
    } else {
        let cm = al_map_fold((|m: HashMap<Val, Val>, k: i64, r| -> HashMap<Val, Val> {
            if ((k < 0) && (k > -2199023255552)) {
                m
            } else {
                map_put(m, k, r)
            }
        }), HashMap::new(), cm0);
        let dm = al_map_fold((|m: HashMap<Val, Val>, k: i64, r| -> HashMap<Val, Val> {
            if ((k < 0) && (k > -1099511627776)) {
                map_put(m, al_wrap((-1 - k)), r)
            } else {
                m
            }
        }), HashMap::new(), cm0);
        let pm = xav_a64_csp_pro_map(v, 0, n, None, -1, -1);
        let e5 = al_map_fold((|acc: Val, k: i64, r| -> Val {
            if ((!acc.is_none()) || (k > -1099511627776) || (k <= -2199023255552)) {
                acc
            } else {
                xav_a64_csp_pro_rng_err(v, pm, nth(0, r), nth(1, r))
            }
        }), None, cm0);
        let ds = al_map_fold((|m: HashMap<Val, Val>, k: i64, rs| -> HashMap<Val, Val> {
            xav_list_fold(
                (|m2: HashMap<Val, Val>, r| -> HashMap<Val, Val> {
                    map_put(m2, nth(0, r), k)
                }),
                m,
                rs
            )
        }), HashMap::new(), dm);
        let lm = xav_a64_csp_lbl_map(v, 0, n, HashMap::new());
        let e3 = al_map_fold((|acc: Val, k: i64, r| -> Val {
            if (!acc.is_none()) {
                acc
            } else if ((k <= -2199023255552) || (k == xav_a64_csp_pk(-1, -1))) {
                xav_a64_csp_stub_err(v, nth(0, r), nth(1, r))
            } else {
                let hr = al_map_get_or(hm, k, vec![0, s0, "main"]);
                xav_a64_csp_cold_shape_err(af, v, nth(0, r), nth(1, r), nth(0, hr), nth(1, hr), lm, xav_a64_csp_dup_falls_p(af, ds, nth(1, r), k), k, hm)
            }
        }), None, cm);
        let e4 = al_map_fold((|acc: Val, k: i64, rs| -> Val {
            if acc.is_none() {
                xav_list_fold(
                    (|a: Val, r| -> Val {
                        if (!a.is_none()) {
                            a
                        } else if al_truthy(&(xav_a64_csp_dup_call_err(v, nth(0, r), nth(1, r)))) {
                            xav_a64_csp_dup_call_err(v, nth(0, r), nth(1, r))
                        } else {
                            xav_a64_csp_dup_shape_err(v, nth(0, r), nth(1, r), al_map_get_or(hm, k, None))
                        }
                    }),
                    None,
                    rs
                )
            } else {
                acc
            }
        }), None, dm);
        if (!e5.is_none()) {
            (e5, None)
        } else if (!e3.is_none()) {
            (e3, None)
        } else if (!e4.is_none()) {
            (e4, None)
        } else if al_truthy(&(al_map_fold((|acc: bool, k: i64, r| -> bool {
            if al_truthy(&(acc)) {
                acc
            } else {
                ((xav_a64_csp_path(nth(2, r)) == "fast") && (!cm.contains_key(k)))
            }
        }), None, hm))) {
            ("imap: a two-path call.clo has no slow cold range", None)
        } else {
            (None, vec![xav_a64_csp_owners(es, n), hm, cm, s0, n, dm])
        }
    }
}

/// Diagnostic for a `(pro)` range v[s, e), or nil: code of no AIR owner (the frame push of a shrink-wrapped path into
/// the body, glue a pass placed in a shrink-wrapped prefix) holding no call. It binds no def anchor and renames on no
/// edge (its values are fresh words), while every token rule (stores, clobbers, frame words) still checks it.
// local
fn xav_a64_csp_pro_rng_err(v: Vec<Val>, pm: Vec<Val>, s: i64, e: i64) -> Option<String> {
    if al_truthy(&(xav_a64_csp_pro_rng_ok_p(v, s, e))) {
        None
    } else {
        concat("@", s.to_string(), ": imap prologue range holds a call")
    }
}

/// True when v[j, e) holds no call.
// local
fn xav_a64_csp_pro_rng_ok_p(v: Vec<Val>, j: i64, e: i64) -> bool {
    if (j >= e) {
        true
    } else if al_truthy(&(member(head(al_at(v, j)), vec![sym("bl"), sym("blr")]))) {
        None
    } else {
        xav_a64_csp_pro_rng_ok_p(v, al_wrap((j + 1)), e)
    }
}

/// True when index `e` (the end of a cold range of owner key `ok`) starts a duplicate range (`ds`: start -> position key)
/// of a later position of the owner's block or of a direct AIR successor block of the owner's block.
// local
fn xav_a64_csp_dup_falls_p(af: Vec<Val>, ds: HashMap<Val, Val>, e: i64, ok: i64) -> bool {
    let dk = al_map_get_or(ds, e, -1);
    if (dk < 0) {
        None
    } else {
        let ob = al_wrap(((ok >> 16) - 1));
        let db = al_wrap(((dk >> 16) - 1));
        (
            ((db == ob) && ((dk & 65535) > (ok & 65535))) ||
            ((ob >= 0) && ((ob < al_at(af, 6)) && pairp(xav_a64_csp_alist(db, al_at(al_at(af, 7), ob)))))
        )
    }
}

/// Diagnostic for the duplicate range v[s, e) of a position with hot range `h` = `(hs he path)`, or nil: its
/// instructions but labels, branches and register moves have, in order, the opcodes of the first ones of the hot range
/// (a copy of the start of the position's code: registers may be renamed and moved, branches retargeted, inverted or
/// added), and a duplicate holding a branch copies some computation (its edges are its position's).
// local
fn xav_a64_csp_dup_shape_err(v: Vec<Val>, s: i64, e: i64, h: Val) -> Option<String> {
    let d = reverse(xav_a64_csp_ops_of(v, s, e, None));
    let m = (if pairp(h) { reverse(xav_a64_csp_ops_of(v, nth(0, h), nth(1, h), None)) } else { None });
    if (pairp(h) &&
        al_truthy(&(xav_a64_csp_prefix_p(d, m))) &&
        (pairp(d) || (!(al_truthy(&(xav_a64_csp_has_br_p(v, s, e))))))) {
        None
    } else {
        concat("@", s.to_string(), ": duplicate range is no copy of its instruction's hot range")
    }
}

/// True when list `a` is a prefix of list `b` (`equal` elements).
// local
fn xav_a64_csp_prefix_p(a: Vec<Val>, b: Vec<Val>) -> bool {
    if a.is_none() {
        true
    } else if b.is_none() {
        None
    } else if (head(a) == head(b)) {
        xav_a64_csp_prefix_p(tail(a), tail(b))
    } else {
        None
    }
}

/// True when v[s, e) holds a branch.
// local
fn xav_a64_csp_has_br_p(v: Vec<Val>, s: i64, e: i64) -> bool {
    if (s >= e) {
        None
    } else if al_truthy(&(xav_a64_csp_br_p(al_at(v, s)))) {
        true
    } else {
        xav_a64_csp_has_br_p(v, al_wrap((s + 1)), e)
    }
}

/// Opcodes of v[s, e) but labels, branches and register moves, in order (reversed on `acc`).
// local
fn xav_a64_csp_ops_of(v: Vec<Val>, s: i64, e: i64, acc: Vec<Val>) -> Vec<Val> {
    if (s >= e) {
        acc
    } else if (al_truthy(&(member(head(al_at(v, s)), vec![sym("lbl"), sym("mov-rr"), sym("fmov-dd"), sym("v-mov")]))) ||
        al_truthy(&(xav_a64_csp_br_p(al_at(v, s))))) {
        xav_a64_csp_ops_of(v, al_wrap((s + 1)), e, acc)
    } else {
        xav_a64_csp_ops_of(v, al_wrap((s + 1)), e, cons(head(al_at(v, s)), acc))
    }
}

/// Diagnostic for a call in the duplicate range v[s, e), or nil (a copy of a call would break the call bijection).
// local
fn xav_a64_csp_dup_call_err(v: Vec<Val>, s: i64, e: i64) -> Option<String> {
    if (s >= e) {
        None
    } else if al_truthy(&(member(head(al_at(v, s)), vec![sym("bl"), sym("blr")]))) {
        concat("@", s.to_string(), ": call in a duplicate range")
    } else {
        xav_a64_csp_dup_call_err(v, al_wrap((s + 1)), e)
    }
}

/// Index after the stage-slot scrub that follows `bl rt_b_error` at `k - 1`: `movz x16, #7`, X stores of x16 to frame
/// words (single, pair, or the far-offset `sub x17, x29, #k` address and its store).
// local
fn xav_a64_csp_scrub_end(v: Vec<Val>, k: i64, n: i64) -> i64 {
    if (k >= n) {
        k
    } else {
        let ins = al_at(v, k);
        if (ins == vec![sym("movz"), 16, 7, 0]) {
            xav_a64_csp_scrub_end(v, al_wrap((k + 1)), n)
        } else if (al_truthy(&(member(head(ins), vec![sym("stur-x"), sym("str-x")]))) &&
            (xav_i1(ins) == 16) &&
            (xav_i2(ins) == 29)) {
            xav_a64_csp_scrub_end(v, al_wrap((k + 1)), n)
        } else if (al_eq(head(ins), sym("stp-off")) &&
            (xav_i1(ins) == 16) &&
            (xav_i2(ins) == 16) &&
            (xav_i3(ins) == 29)) {
            xav_a64_csp_scrub_end(v, al_wrap((k + 1)), n)
        } else if (al_truthy(&(member(head(ins), vec![sym("sub-i"), sym("sub-i12")]))) &&
            (xav_i1(ins) == 17) &&
            (xav_i2(ins) == 29) &&
            (al_wrap((k + 1)) < n) &&
            al_truthy(&({
                let nx = al_at(v, al_wrap((k + 1)));
                if al_truthy(&(member(head(nx), vec![sym("stur-x"), sym("str-x")]))) {
                    ((xav_i1(nx) == 16) && (xav_i2(nx) == 17))
                } else {
                    None
                }
            }))) {
            xav_a64_csp_scrub_end(v, al_wrap((k + 2)), n)
        } else {
            k
        }
    }
}

/// True when the instructions after a `bl rt_b_error` at `k - 1` are the stage scrub and the exact forwarding epilogue
/// of xa-be-a64-emit-mv-fwd-epilogue: `ldr x16, [x28, #224]`, `cmp x16, x29`, `b.ne L`, the marker forward
/// `ldr x16, [x29]` / `str x16, [x28, #224]`, `L:` and straight-line code to `ret` (no call, trap, branch or label).
// local
fn xav_a64_csp_fwd_p(v: Vec<Val>, k: i64, n: i64) -> bool {
    let j = xav_a64_csp_scrub_end(v, k, n);
    if (al_wrap((j + 5)) < n) {
        if (al_at(v, j) == vec![sym("ldr-x"), 16, 28, 224]) {
            if (al_at(v, al_wrap((j + 1))) == vec![sym("cmp-r"), 16, 29]) {
                if al_eq(head(al_at(v, al_wrap((j + 2)))), sym("bcond")) {
                    if (xav_i1(al_at(v, al_wrap((j + 2)))) == "ne") {
                        if (al_at(v, al_wrap((j + 3))) == vec![sym("ldr-x"), 16, 29, 0]) {
                            if (al_at(v, al_wrap((j + 4))) == vec![sym("str-x"), 16, 28, 224]) {
                                if (al_at(v, al_wrap((j + 5))) == vec![sym("lbl"), xav_i2(al_at(v, al_wrap((j + 2))))]) {
                                    xav_a64_csp_ret_ahead_p(v, al_wrap((j + 6)), n)
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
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

/// True when v[i, ...) reaches `ret` through straight-line code with no call, trap, branch or label.
// local
fn xav_a64_csp_ret_ahead_p(v: Vec<Val>, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if al_eq(head(al_at(v, i)), sym("ret")) {
        true
    } else if al_truthy(&(xav_a64_csp_cut_p(al_at(v, i)))) {
        None
    } else {
        xav_a64_csp_ret_ahead_p(v, al_wrap((i + 1)), n)
    }
}

/// Expected `(origin-text . sp)` of the call at `k`, re-derived from its machine shape.
pub fn xav_a64_csp_origin(v: Vec<Val>, k: i64, n: i64) -> Val {
    let ins = al_at(v, k);
    let tgt = xav_i1(ins);
    if al_eq(head(ins), sym("blr")) {
        cons("(icall)", 1)
    } else if (al_truthy(&(xav_a64_csp_noreturn_p(tgt))) &&
        (al_wrap((k + 1)) < n) &&
        al_eq(head(al_at(v, al_wrap((k + 1)))), sym("brk"))) {
        cons("(rt trap)", 0)
    } else if ((tgt == "rt_b_error") && al_truthy(&(xav_a64_csp_fwd_p(v, al_wrap((k + 1)), n)))) {
        cons("(rt trap-user)", 0)
    } else if (tgt == "rt_alloc") {
        cons("(rt alloc)", 1)
    } else if stringp(tgt) {
        cons(concat("(call \"", tgt, "\")"), 1)
    } else {
        cons("(icall)", 1)
    }
}

/// Canonical text of a parsed origin form.
// local
fn xav_a64_csp_origin_text(o: Val) -> String {
    let h = xav_a64_csp_head(o);
    if ((h == "call") && (xav_list_len(o) == 2) && stringp(nth(1, o))) {
        concat("(call \"", nth(1, o), "\")")
    } else if ((h == "rt") && (xav_list_len(o) == 2)) {
        concat("(rt ", xav_a64_csp_atom(nth(1, o)), ")")
    } else if ((h == "icall") && (xav_list_len(o) == 1)) {
        "(icall)"
    } else {
        concat("?", o.to_string())
    }
}

/// Map `idx -> record` of call records, or a diagnostic for a duplicate index.
// local
fn xav_a64_csp_calls_map(recs: Val, m: HashMap<Val, Val>) -> Val {
    if recs.is_none() {
        m
    } else if m.contains_key(nth(0, head(recs))) {
        concat("duplicate call record at ", (nth(0, head(recs))).to_string())
    } else {
        xav_a64_csp_calls_map(tail(recs), map_put(m, nth(0, head(recs)), head(recs)))
    }
}

/// Diagnostic for the machine call `m` at `j` claimed as path `path` of AIR call `pi`, or nil: `call` / `call.u` is a
/// `bl` to the callee's entry label, `call.rt` a `bl` to its runtime routine, `call.clo` `bl rt_call_clo` on its slow
/// path and a `blr` or `bl rt_call_clo` on its hot path, `call.ext*` any `bl` / `blr`.
// local
fn xav_a64_csp_air_tgt_err(prep: Vec<Val>, pi: Vec<Val>, m: Vec<Val>, path: String, j: i64) -> Option<String> {
    let op = nth(1, pi);
    let c = xav_a64_csp_callee(nth(2, pi));
    let lbl = al_map_get_or(al_at(prep, 5), c, None);
    let ok = (if al_truthy(&(member(op, vec!["call", "call.u"]))) { (
        al_eq(head(m), sym("bl")) &&
        (
            stringp(xav_i1(m)) &&
            (
                (lbl.is_none() || (xav_i1(m) == lbl)) &&
                (!(al_truthy(&(xav_str_starts_with_p(xav_i1(m), "rt_")))))
            )
        )
    ) } else { (if (op == "call.rt") { (al_eq(head(m), sym("bl")) && (xav_i1(m) == c)) } else { (if ((op == "call.clo") || (op == "h.mv.call")) { if (path == "slow") {
        (al_eq(head(m), sym("bl")) && (xav_i1(m) == "rt_call_clo"))
    } else {
        (al_eq(head(m), sym("blr")) || (al_eq(head(m), sym("bl")) && (xav_i1(m) == "rt_call_clo")))
    } } else { (if al_truthy(&(member(op, vec!["call.ext", "call.ext.raw"]))) { true } else { None }) }) }) });
    if al_truthy(&(ok)) {
        None
    } else {
        concat("@", j.to_string(), ": ", head(m).to_string(), " ", xav_i1(m).to_string(), " is not the ", path, " call of AIR ", op, " ", c)
    }
}

/// Diagnostic for an `(air BLK IDX PATH)` record `rec` of the call at `j` (owner vector `ov`), or nil.
// local
fn xav_a64_csp_air_rec_err(prep: Vec<Val>, af: Val, v: Vec<Val>, j: i64, rec: Vec<Val>, ov: Vec<Val>) -> Option<String> {
    let o = nth(1, rec);
    let ok_shape = if (xav_list_len(o) == 4) {
        if al_truthy(&(fixnump(nth(1, o)))) {
            (if al_truthy(&(fixnump(nth(2, o)))) { (!(xav_a64_csp_path(nth(3, o)) == "")) } else { None })
        } else {
            None
        }
    } else {
        None
    };
    let path = (if al_truthy(&(ok_shape)) { xav_a64_csp_path(nth(3, o)) } else { "" });
    let pi = if (al_truthy(&(ok_shape)) && vecp(af)) {
        xav_a64_csp_air_ins(af, nth(1, o), nth(2, o))
    } else {
        None
    };
    let ow = al_at(ov, j);
    if (!vecp(af)) {
        concat("@", j.to_string(), ": (air ...) call origin in a dump without AIR-L")
    } else if (!al_truthy(&(ok_shape))) {
        concat("@", j.to_string(), ": malformed (air BLK IDX PATH) origin")
    } else if pi.is_none() {
        concat("@", j.to_string(), ": call origin names no AIR instruction")
    } else if (!(al_truthy(&(xav_a64_csp_call_op_p(nth(1, pi)))))) {
        concat("@", j.to_string(), ": call origin names AIR ", nth(1, pi), ", which is no call")
    } else if ((!(al_eq(ow, sym("any")))) &&
        (!(vecp(ow) &&
            (al_at(ow, 0) == nth(1, o)) &&
            (al_at(ow, 1) == nth(2, o)) &&
            (al_at(ow, 2) == path)))) {
        concat("@", j.to_string(), ": call lies outside the ", path, " range of its AIR call")
    } else if (!((xav_a64_csp_air_tgt_err(prep, pi, al_at(v, j), path, j)).is_none())) {
        xav_a64_csp_air_tgt_err(prep, pi, al_at(v, j), path, j)
    } else if (!(nth(2, rec) == xav_a64_csp_air_sp(prep, pi))) {
        concat("@", j.to_string(), ": recorded safepoint bit ", (nth(2, rec)).to_string(), " differs from the recomputed ", (xav_a64_csp_air_sp(prep, pi)).to_string())
    } else {
        None
    }
}

/// True when `v[j+1, min(j+8, n))` holds `(bl "rt_tail_guard_chk")` (the slow path of a guarded `tailcall.clo`).
// local
fn xav_a64_csp_tail_guard_chk_p(v: Vec<Val>, j: i64, n: i64, k: i64) -> bool {
    if ((j >= n) || (k <= 0)) {
        None
    } else if (al_eq(head(al_at(v, j)), sym("bl")) && (xav_i1(al_at(v, j)) == "rt_tail_guard_chk")) {
        true
    } else {
        xav_a64_csp_tail_guard_chk_p(v, al_wrap((j + 1)), n, al_wrap((k - 1)))
    }
}

/// Diagnostic for a backend-origin record `rec` of the call at `j`, or nil: its origin and safepoint bit are the ones
/// its machine shape re-derives; with AIR-L, `(rt trap-user)` belongs to the hot range of a `trap user` terminator and
/// the machine call of an AIR call may not carry a backend origin.
// local
fn xav_a64_csp_rt_rec_err(prep: Vec<Val>, af: Val, v: Vec<Val>, j: i64, n: i64, rec: Vec<Val>, ov: Vec<Val>) -> Option<String> {
    let exp = xav_a64_csp_origin(v, j, n);
    let txt = xav_a64_csp_origin_text(nth(1, rec));
    let ow = (if vecp(af) { al_at(ov, j) } else { None });
    let pi = (if vecp(ow) { xav_a64_csp_air_ins(af, al_at(ow, 0), al_at(ow, 1)) } else { None });
    let op = (if pairp(pi) { nth(1, pi) } else { "" });
    if (!(txt == head(exp))) {
        concat("@", j.to_string(), ": call origin ", txt, " does not match its machine shape ", head(exp))
    } else if (!(nth(2, rec) == tail(exp))) {
        concat("@", j.to_string(), ": recorded safepoint bit ", (nth(2, rec)).to_string(), " differs from the recomputed ", tail(exp).to_string())
    } else if (!vecp(af)) {
        None
    } else if ((txt == "(rt trap-user)") &&
        vecp(ow) &&
        (!((op == "trap") &&
            (xav_a64_csp_callee(nth(2, pi)) == "user") &&
            (!(al_truthy(&(al_at(ow, 3)))))))) {
        concat("@", j.to_string(), ": (rt trap-user) call outside the hot range of a trap user terminator")
    } else if (pairp(pi) &&
        al_truthy(&(xav_a64_csp_call_op_p(op))) &&
        (xav_a64_csp_air_tgt_err(prep, pi, al_at(v, j), al_at(ow, 2), j)).is_none() &&
        (!((txt == "(call \"rt_call_clo\")") &&
            al_truthy(&(xav_a64_csp_tail_guard_chk_p(v, al_wrap((j + 1)), n, 8)))))) {
        concat("@", j.to_string(), ": the machine call of AIR ", op, " carries the backend origin ", txt)
    } else if (al_truthy(&(xav_str_starts_with_p(txt, "(call "))) &&
        (!(al_truthy(&(xav_str_starts_with_p(txt, "(call \"rt_"))))) &&
        vecp(ow)) {
        concat("@", j.to_string(), ": direct call ", txt, " has no AIR origin")
    } else {
        None
    }
}

/// A-CSP-1 over v[i, n): every `bl`/`blr` has its record (AIR or backend origin checked) and no record names any other
/// instruction; returns `(values err bound)` with `bound` mapping an AIR position key to its `(j . path)` calls.
// local
fn xav_a64_csp_calls_loop(prep: Vec<Val>, af: Val, v: Vec<Val>, i: i64, n: i64, cm: HashMap<Val, Val>, ov: Vec<Val>, k: i64, bound: HashMap<Val, Val>) -> (Option<String>, HashMap<Val, Val>) {
    if (i >= n) {
        ((if (k == cm.len()) { None } else { "call record names an instruction that is no bl or blr" }), bound)
    } else {
        let op = head(al_at(v, i));
        if (!(al_eq(op, sym("bl")) || al_eq(op, sym("blr")))) {
            xav_a64_csp_calls_loop(prep, af, v, al_wrap((i + 1)), n, cm, ov, k, bound)
        } else {
            let rec = al_map_get_or(cm, i, None);
            let air_p = (pairp(rec) && (xav_a64_csp_head(nth(1, rec)) == "air"));
            let err = (if rec.is_none() { concat("@", i.to_string(), ": ", op.to_string(), " has no call record (expected ", head(xav_a64_csp_origin(v, i, n)), ")") } else { (if al_truthy(&(air_p)) { xav_a64_csp_air_rec_err(prep, af, v, i, rec, ov) } else { xav_a64_csp_rt_rec_err(prep, af, v, i, n, rec, ov) }) });
            let key = (if al_truthy(&(air_p)) { xav_a64_csp_pk(nth(1, nth(1, rec)), nth(2, nth(1, rec))) } else { 0 });
            let path = (if al_truthy(&(air_p)) { xav_a64_csp_path(nth(3, nth(1, rec))) } else { "" });
            let prev = al_map_get_or(bound, key, None);
            if (!err.is_none()) {
                (err, bound)
            } else if (al_truthy(&(air_p)) && pairp(xav_a64_csp_alist_v(path, prev))) {
                (concat("@", i.to_string(), ": second ", path, " call record of one AIR call"), bound)
            } else {
                xav_a64_csp_calls_loop(prep, af, v, al_wrap((i + 1)), n, cm, ov, al_wrap((k + 1)), (if al_truthy(&(air_p)) { map_put(bound, key, cons(cons(i, path), prev)) } else { bound }))
            }
        }
    }
}

/// Entry of `(j . path)` list `xs` whose path is `p`, or nil.
// local
fn xav_a64_csp_alist_v(p: String, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (tail(head(xs)) == p) {
        head(xs)
    } else {
        xav_a64_csp_alist_v(p, tail(xs))
    }
}

/// End of block `bi`'s terminator hot range (its last position `ni`), or `dflt`.
// local
fn xav_a64_csp_blk_end(hm: HashMap<Val, Val>, bi: i64, ni: i64, dflt: i64) -> i64 {
    let h = al_map_get_or(hm, xav_a64_csp_pk(bi, ni), None);
    if pairp(h) {
        nth(1, h)
    } else {
        dflt
    }
}

/// True when the hot range `(s e)` holds a sibling tail call (`b` / `b-far` to a function label).
// local
fn xav_a64_csp_tail_in_p(v: Vec<Val>, s: i64, e: i64) -> bool {
    if (s >= e) {
        None
    } else if (al_truthy(&(member(head(al_at(v, s)), vec![sym("b"), sym("b-far")]))) &&
        stringp(xav_i1(al_at(v, s))) &&
        (!(al_truthy(&(xav_str_starts_with_p(xav_i1(al_at(v, s)), ".L")))))) {
        true
    } else {
        xav_a64_csp_tail_in_p(v, al_wrap((s + 1)), e)
    }
}

/// Bijection rest of A-CSP-1: every eligible AIR call with a non-empty hot range has its machine call on every path its
/// lowering requires (a sibling tail call excused), from block `bi`.
// local
fn xav_a64_csp_missing_calls(prep: Vec<Val>, af: Vec<Val>, v: Vec<Val>, hm: HashMap<Val, Val>, cm_cold: HashMap<Val, Val>, bound: HashMap<Val, Val>, bi: i64) -> Option<String> {
    if (bi >= al_at(af, 6)) {
        None
    } else {
        let b = al_at(al_at(af, 10), bi);
        let err = xav_a64_csp_missing_blk(prep, af, v, hm, cm_cold, bound, bi, al_at(b, 6), 0);
        if (!err.is_none()) {
            err
        } else {
            xav_a64_csp_missing_calls(prep, af, v, hm, cm_cold, bound, al_wrap((bi + 1)))
        }
    }
}

/// xav-a64-csp-missing-calls over the instructions iv[i, ...) of block `bi`.
// local
fn xav_a64_csp_missing_blk(prep: Vec<Val>, af: Vec<Val>, v: Vec<Val>, hm: HashMap<Val, Val>, cm_cold: HashMap<Val, Val>, bound: HashMap<Val, Val>, bi: i64, iv: Vec<Val>, i: i64) -> Option<String> {
    if (i >= iv.len()) {
        None
    } else {
        let pi = al_at(iv, i);
        let key = xav_a64_csp_pk(bi, i);
        let hr = al_map_get_or(hm, key, None);
        let bs = al_map_get_or(bound, key, None);
        let hp = xav_a64_csp_hot_path(pi, al_at(af, 3));
        let miss = (if (!(al_truthy(&(xav_a64_csp_eligible_p(prep, af, bi, i))))) { None } else { (if (hr.is_none() || (nth(0, hr) >= nth(1, hr))) { None } else { (if ((xav_a64_csp_alist_v(hp, bs)).is_none() &&
            (!(al_truthy(&(xav_a64_csp_tail_in_p(v, nth(0, hr), xav_a64_csp_blk_end(hm, bi, iv.len(), nth(1, hr)))))))) { hp } else { (if ((hp == "fast") && (xav_a64_csp_alist_v("slow", bs)).is_none()) { "slow" } else { None }) }) }) });
        if miss.is_none() {
            xav_a64_csp_missing_blk(prep, af, v, hm, cm_cold, bound, bi, iv, al_wrap((i + 1)))
        } else {
            concat("AIR ", nth(1, pi), " at (", bi.to_string(), " ", i.to_string(), ") has no ", miss, " call record")
        }
    }
}

/// True when `x` is a proven tag-000 word (`tag0`, `(f0 . ns)`, fixnum constant with low 3 bits clear, `csel` of two
/// tag-000 words, or a value token whose names all map to `tag0` in `gcs`).
// local
fn xav_a64_csp_tag0_p(x: Val, gcs: HashMap<Val, Val>) -> bool {
    if al_eq(x, sym("tag0")) {
        true
    } else if (!pairp(x)) {
        None
    } else if al_eq(head(x), sym("f0")) {
        true
    } else if al_eq(head(x), sym("k")) {
        ((tail(x) & 7) == 0)
    } else if al_eq(head(x), sym("csel")) {
        if al_truthy(&(xav_a64_csp_tag0_p(nth(1, x), gcs))) {
            xav_a64_csp_tag0_p(nth(2, x), gcs)
        } else {
            None
        }
    } else if al_truthy(&(member(head(x), vec![sym("v"), sym("w")]))) {
        let ns = xav_a64_csp_tnames(x);
        if pairp(ns) {
            if al_truthy(&(xav_list_fold(
                    (|acc: bool, nm| -> bool {
                        (if al_truthy(&(acc)) { acc } else { al_eq(al_map_get_or(gcs, nm, None), sym("tag0")) })
                    }),
                    None,
                    ns
                ))) {
                xav_list_fold(
                    (|acc: bool, nm| -> bool {
                        if al_truthy(&(acc)) {
                            (!(al_truthy(&(member(al_map_get_or(gcs, nm, None), vec![true, sym("b1")])))))
                        } else {
                            None
                        }
                    }),
                    true,
                    ns
                )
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

/// Step pure tag-000-preserving bitwise/multiply-add ops (`orr-r`, `eor-r`, `and-r`, `madd`, `msub`, `neg-r`, `lslv`)
/// into `tag0` when operands mathematically guarantee low 3 bits == 000 and none holds a pointer-bearing token, else nil.
// local
fn xav_a64_csp_step_tag0(st: Vec<Val>, ins: Vec<Val>, d: Val, vt: Val, gcs: HashMap<Val, Val>) -> Val {
    let op = head(ins);
    let a = xav_a64_csp_gtok(st, xav_i2(ins), None);
    let b = if al_eq(op, sym("neg-r")) {
        cons(sym("k"), 0)
    } else {
        xav_a64_csp_gtok(st, xav_i3(ins), None)
    };
    if (al_truthy(&(xav_a64_csp_frame_tok_p(a))) ||
        al_truthy(&(xav_a64_csp_frame_tok_p(b))) ||
        al_truthy(&(xav_a64_csp_tc_tok_p(a))) ||
        al_truthy(&(xav_a64_csp_tc_tok_p(b))) ||
        al_truthy(&(xav_a64_csp_ptr_src_p(a, vt, gcs))) ||
        al_truthy(&(xav_a64_csp_ptr_src_p(b, vt, gcs)))) {
        None
    } else if al_truthy(&(member(op, vec![sym("orr-r"), sym("eor-r")]))) {
        if (al_truthy(&(xav_a64_csp_tag0_p(a, gcs))) && al_truthy(&(xav_a64_csp_tag0_p(b, gcs)))) {
            xav_a64_csp_gset(st, d, sym("tag0"))
        } else {
            None
        }
    } else if al_eq(op, sym("and-r")) {
        if (al_truthy(&(xav_a64_csp_tag0_p(a, gcs))) || al_truthy(&(xav_a64_csp_tag0_p(b, gcs)))) {
            xav_a64_csp_gset(st, d, sym("tag0"))
        } else {
            None
        }
    } else if al_truthy(&(member(op, vec![sym("neg-r"), sym("lslv")]))) {
        if al_truthy(&(xav_a64_csp_tag0_p(a, gcs))) {
            xav_a64_csp_gset(st, d, sym("tag0"))
        } else {
            None
        }
    } else if al_truthy(&(member(op, vec![sym("madd"), sym("msub")]))) {
        let c = xav_a64_csp_gtok(st, xav_i4(ins), None);
        if ((!al_truthy(&(xav_a64_csp_frame_tok_p(c)))) &&
            (!al_truthy(&(xav_a64_csp_tc_tok_p(c)))) &&
            (!(al_truthy(&(xav_a64_csp_ptr_src_p(c, vt, gcs))))) &&
            al_truthy(&(xav_a64_csp_tag0_p(c, gcs))) &&
            (al_truthy(&(xav_a64_csp_tag0_p(a, gcs))) || al_truthy(&(xav_a64_csp_tag0_p(b, gcs))))) {
            xav_a64_csp_gset(st, d, sym("tag0"))
        } else {
            None
        }
    } else {
        None
    }
}

/// Propagate edge-renamed SSA names from `dst` back to `src` when predecessor block `p` ends with `(mov-rr dst src)`
/// (right before fallthrough or branch): both registers hold the exact same machine word on exit from `p`.
// local
fn xav_a64_csp_edge_mov_sync(st: Vec<Val>, v: Vec<Val>, cfg: Vec<Val>, p: i64) -> Vec<Val> {
    let ps = al_at(al_at(cfg, 0), p);
    let pe = al_at(al_at(cfg, 1), p);
    let k = if ((pe > ps) && al_truthy(&(xav_a64_csp_br_p(al_at(v, al_wrap((pe - 1))))))) {
        al_wrap((pe - 2))
    } else {
        al_wrap((pe - 1))
    };
    let ins = (if (k >= ps) { al_at(v, k) } else { None });
    if (pairp(ins) &&
        al_eq(head(ins), sym("mov-rr")) &&
        al_truthy(&(fixnump(xav_i1(ins)))) &&
        al_truthy(&(fixnump(xav_i2(ins))))) {
        let dst = xav_i1(ins);
        let src = xav_i2(ins);
        if ((dst >= 0) && (dst < 31) && (src >= 0) && (src < 31) && (!(dst == src))) {
            let dt = al_at(st, dst);
            let srct = al_at(st, src);
            if (pairp(xav_a64_csp_tnames(dt)) &&
                (!(al_truthy(&(xav_a64_csp_frame_tok_p(srct))) ||
                    al_eq(srct, sym("clob")) ||
                    al_eq(srct, sym("stale"))))) {
                map_put(st, src, xav_list_fold(
                    (|t1, nm| -> Val {
                        xav_a64_csp_tok_add(t1, nm)
                    }),
                    srct,
                    xav_a64_csp_tnames(dt)
                ))
            } else {
                st
            }
        } else {
            st
        }
    } else {
        st
    }
}

/// Refine GPR `r` in `st` to a proven tag-000 word: named tokens upgrade losslessly to `(f0 . ns)` across every GPR
/// and stack slot holding the exact same token, unnamed non-frame non-clob/stale tokens become `tag0`.
// local
fn xav_a64_csp_refine_tag0(st: Vec<Val>, r: i64, gcs: HashMap<Val, Val>) -> Vec<Val> {
    if ((r < 0) || (r >= 31)) {
        st
    } else {
        let cur = al_at(st, r);
        if (al_truthy(&(xav_a64_csp_frame_tok_p(cur))) ||
            al_eq(cur, sym("clob")) ||
            al_eq(cur, sym("stale"))) {
            st
        } else if pairp(xav_a64_csp_tnames(cur)) {
            let nw = cons(sym("f0"), tail(cur));
            let s1 = xav_a64_csp_st_map_regs(
                st,
                0,
                (|x| -> Val {
                    if (x == cur) {
                        nw
                    } else {
                        x
                    }
                })
            );
            let sm = al_at(s1, 64);
            let sm1 = al_map_fold((|m: HashMap<Val, Val>, k: i64, v| -> HashMap<Val, Val> {
                if (v == cur) {
                    map_put(m, k, nw)
                } else {
                    m
                }
            }), sm, sm);
            map_put(s1, 64, sm1)
        } else if al_truthy(&(xav_a64_csp_tag0_p(cur, gcs))) {
            st
        } else {
            map_put(st, r, sym("tag0"))
        }
    }
}

/// True when none of the SSA names in `cur` are live-in to AIR block `bid` (checked via `ax` slot 10 `li` and slot 3 `eqv`).
// local
fn xav_a64_csp_tok_dead_at_p(cur: Val, ax: Vec<Val>, bid: i64) -> bool {
    let li = al_at(ax, 10);
    let eqv = al_at(ax, 3);
    let ns = xav_a64_csp_tnames(cur);
    if ns.is_none() {
        true
    } else if (li.is_none() || (bid < 0) || (bid >= li.len())) {
        None
    } else {
        let lv = al_at(li, bid);
        (!(al_truthy(&(al_map_fold((|hit: bool, nm: String, _v| -> bool {
            if al_truthy(&(hit)) {
                hit
            } else {
                (!((member(xav_a64_csp_root(eqv, nm, 16), ns)).is_none()))
            }
        }), None, lv)))))
    }
}

/// Add in-block post-call availability watches for block `bid` instructions `iv[p, ni)` after call at `(j, idx)`:
/// for every operand whose canonical root `rt` is in `want`, watch `rt` at `xav-a64-csp-use-point`.
// local
fn xav_a64_csp_blk_watches(iv: Vec<Val>, p: i64, ni: i64, hm: HashMap<Val, Val>, bid: i64, idx: i64, j: i64, al: HashMap<Val, Val>, want: HashMap<Val, Val>, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (p >= ni) {
        m
    } else {
        let hr = al_map_get_or(hm, xav_a64_csp_pk(bid, p), None);
        let wp = (if pairp(hr) { xav_a64_csp_use_point(hm, bid, p, idx, j, nth(0, hr)) } else { -1 });
        let m1 = if (pairp(hr) && (wp > j)) {
            xav_list_fold(
                (|m2: HashMap<Val, Val>, nm| -> HashMap<Val, Val> {
                    let rt = xav_a64_csp_root(al, nm, 16);
                    if want.contains_key(rt) {
                        map_put(m2, wp, cons(vec![sym("avail"), rt], al_map_get_or(m2, wp, None)))
                    } else {
                        m2
                    }
                }),
                m,
                xav_a64_csp_uses(al_at(iv, p), None)
            )
        } else {
            m
        };
        xav_a64_csp_blk_watches(iv, al_wrap((p + 1)), ni, hm, bid, idx, j, al, want, m1)
    }
}

/// Slot of a parameter location name: register `0..63` via xav-a64-csp-loc-slot, or GC frame slot `"g-OFF"` (`OFF >= 16`,
/// 8-byte aligned) returning `-OFF`, else `-1`.
// local
fn xav_a64_csp_param_loc_slot(s: String) -> i64 {
    let r = xav_a64_csp_loc_slot(s);
    if (r >= 0) {
        r
    } else if ((s.len() >= 4) &&
        ((&s[0..2] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "g-")) {
        let ds = (&s[2..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if al_truthy(&(xav_a64_csp_digits_p(ds, 0))) {
            let off = (ds as i64);
            if ((off >= 16) && ((off & 7) == 0)) {
                al_wrap((0 - off))
            } else {
                -1
            }
        } else {
            -1
        }
    } else {
        -1
    }
}

/// True when `ins` is a closure-env capture load `(ldur-x 16 base off)` from the entry closure pointer `(e . 9)` at a
/// valid GC-traced closure-env slot offset (`off >= 36` and `(off - 36) % 8 == 0`).
// local
fn xav_a64_csp_clo_env_load_p(st: Vec<Val>, ins: Vec<Val>) -> bool {
    if al_eq(head(ins), sym("ldur-x")) {
        if (xav_i1(ins) == 16) {
            if al_truthy(&(fixnump(xav_i2(ins)))) {
                if al_truthy(&(fixnump(xav_i3(ins)))) {
                    (
                        (xav_i3(ins) >= 36) &&
                        (
                            ((al_wrap((xav_i3(ins) - 36)) & 7) == 0) &&
                            (xav_a64_csp_gtok(st, xav_i2(ins), None) == cons(sym("e"), 9))
                        )
                    )
                } else {
                    None
                }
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

/// True when runtime helper `sym` is in the exact allowlist of routines whose declared return type in `src/xa_air_rt*.aln`
/// is `(val)` in `x0` (excludes raw `i64`/`f64`/`ptr`/`void` helpers such as `rt_b_i64_bit_raw`, `rt_b_f64_vec_sum_u`,
/// `rt_b_f64_vec_dot_u`, `rt_b_error`, and `rt_alloc`).
// local
fn xav_a64_csp_rt_val_ret_p(sym_2: Val) -> bool {
    (
        stringp(sym_2) &&
        (!((member(
            sym_2,
            vec![
                "rt_add2",
                "rt_alloc_clo",
                "rt_b_add",
                "rt_b_adler32_combine",
                "rt_b_adler32_update",
                "rt_b_append",
                "rt_b_append_file",
                "rt_b_apply",
                "rt_b_assoc",
                "rt_b_at",
                "rt_b_bits_to_f64",
                "rt_b_bytes_aes128_cbc_mac",
                "rt_b_bytes_aes128_ctr32be",
                "rt_b_bytes_aes128_ecb_block",
                "rt_b_bytes_aes128_ecb_decrypt_block",
                "rt_b_bytes_aes128_gcm_open",
                "rt_b_bytes_aes128_gcm_seal",
                "rt_b_bytes_aes256_ecb_block",
                "rt_b_bytes_aes256_ecb_decrypt_block",
                "rt_b_bytes_aes256_gcm_open",
                "rt_b_bytes_aes256_gcm_seal",
                "rt_b_bytes_ascii_downcase",
                "rt_b_bytes_ascii_upcase",
                "rt_b_bytes_byte",
                "rt_b_bytes_chacha20_poly1305_open",
                "rt_b_bytes_chacha20_poly1305_seal",
                "rt_b_bytes_concat",
                "rt_b_bytes_crc32c",
                "rt_b_bytes_f32_at",
                "rt_b_bytes_f64_at",
                "rt_b_bytes_f64be_at",
                "rt_b_bytes_find_byte",
                "rt_b_bytes_find_byte_in",
                "rt_b_bytes_find_html_special",
                "rt_b_bytes_find_json_special",
                "rt_b_bytes_find_non_ascii",
                "rt_b_bytes_from_tvec",
                "rt_b_bytes_i64_at",
                "rt_b_bytes_keccak_absorb",
                "rt_b_bytes_keccak_f1600",
                "rt_b_bytes_keccak_f1600_4x",
                "rt_b_bytes_keccak_sponge",
                "rt_b_bytes_keccak_xof4x",
                "rt_b_bytes_patch_u32",
                "rt_b_bytes_scan_atom",
                "rt_b_bytes_sha256_from_midstate",
                "rt_b_bytes_sha256_midstate",
                "rt_b_bytes_sha256_slice",
                "rt_b_bytes_sha384",
                "rt_b_bytes_sha512",
                "rt_b_bytes_skip_json_ws",
                "rt_b_bytes_skip_ws",
                "rt_b_bytes_to_f32_vec",
                "rt_b_bytes_to_f64_vec",
                "rt_b_bytes_to_i32_vec",
                "rt_b_bytes_to_i64_vec",
                "rt_b_bytes_u16_at",
                "rt_b_bytes_u16be_at",
                "rt_b_bytes_u32",
                "rt_b_bytes_u32_at",
                "rt_b_bytes_u32be_at",
                "rt_b_bytes_u56_at",
                "rt_b_bytes_u64",
                "rt_b_bytes_u64_at",
                "rt_b_bytes_write_file",
                "rt_b_bytes_xxh32",
                "rt_b_bytes_xxh64",
                "rt_b_bytes_xxh64_low",
                "rt_b_caar",
                "rt_b_cadr",
                "rt_b_car",
                "rt_b_cdar",
                "rt_b_cddr",
                "rt_b_cdr",
                "rt_b_char_code",
                "rt_b_char_code_at",
                "rt_b_cli_args",
                "rt_b_cons",
                "rt_b_crc32_ieee_str",
                "rt_b_crc32_ieee_u8_vec",
                "rt_b_crc32c_str",
                "rt_b_crc32c_u8_vec",
                "rt_b_elt",
                "rt_b_eq",
                "rt_b_equal",
                "rt_b_f32_beam_search",
                "rt_b_f32_beam_step",
                "rt_b_f32_vec_add",
                "rt_b_f32_vec_dot",
                "rt_b_f32_vec_dot_at",
                "rt_b_f32_vec_dot_batch",
                "rt_b_f32_vec_dot_rows",
                "rt_b_f32_vec_from_list",
                "rt_b_f32_vec_len",
                "rt_b_f32_vec_make",
                "rt_b_f32_vec_ref",
                "rt_b_f32_vec_rng_select",
                "rt_b_f32_vec_scale",
                "rt_b_f32_vec_set",
                "rt_b_f32_vec_sum",
                "rt_b_f32_vecp",
                "rt_b_f64",
                "rt_b_f64_i64",
                "rt_b_f64_add",
                "rt_b_f64_beam_merge",
                "rt_b_f64_beam_pop",
                "rt_b_f64_beam_reset",
                "rt_b_f64_beam_sort",
                "rt_b_f64_div",
                "rt_b_f64_eq",
                "rt_b_f64_gt",
                "rt_b_f64_lt",
                "rt_b_f64_mul",
                "rt_b_f64_sqrt",
                "rt_b_f64_floor",
                "rt_b_f64_ceil",
                "rt_b_f64_trunc",
                "rt_b_f64_sub",
                "rt_b_f64_to_bits",
                "rt_b_f64_to_int",
                "rt_b_f64_to_str",
                "rt_b_f64_vec_add",
                "rt_b_f64_vec_axpy",
                "rt_b_f64_vec_axpy_u",
                "rt_b_f64_vec_dot",
                "rt_b_f64_vec_dot_sel",
                "rt_b_f64_vec_filter_sel",
                "rt_b_f64_vec_from_list",
                "rt_b_f64_vec_len",
                "rt_b_f64_vec_make",
                "rt_b_f64_vec_mask_dot",
                "rt_b_f64_vec_mask_filter",
                "rt_b_f64_vec_mul",
                "rt_b_f64_vec_mul_add1",
                "rt_b_f64_vec_ref",
                "rt_b_f64_vec_scale",
                "rt_b_f64_vec_scale_u",
                "rt_b_f64_vec_scatter_add",
                "rt_b_f64_vec_scatter_add2",
                "rt_b_f64_vec_set",
                "rt_b_f64_vec_sum",
                "rt_b_f64_vecp",
                "rt_b_f64p",
                "rt_b_fd_close",
                "rt_b_fd_fallocate",
                "rt_b_fd_fallocate_keep_size",
                "rt_b_fd_fdatasync",
                "rt_b_fd_flock",
                "rt_b_fd_fsync_dir",
                "rt_b_fd_ftruncate",
                "rt_b_fd_mmap_len",
                "rt_b_fd_mmap_read_f32_vec",
                "rt_b_fd_mmap_read_f64_vec",
                "rt_b_fd_mmap_read_i32_vec",
                "rt_b_fd_mmap_read_i64",
                "rt_b_fd_mmap_read_i64_vec",
                "rt_b_fd_mmap_read_u8",
                "rt_b_fd_mmap_ro",
                "rt_b_fd_munmap",
                "rt_b_fd_open",
                "rt_b_fd_pread",
                "rt_b_fd_pread_u8",
                "rt_b_fd_pwrite",
                "rt_b_fd_pwrite_u8",
                "rt_b_fd_size",
                "rt_b_fd_write_append",
                "rt_b_force",
                "rt_b_format_program",
                "rt_b_format_sexp",
                "rt_b_funcall",
                "rt_b_functionp",
                "rt_b_future",
                "rt_b_futurep",
                "rt_b_fx_add",
                "rt_b_fx_div",
                "rt_b_fx_eq",
                "rt_b_fx_ge",
                "rt_b_fx_gt",
                "rt_b_fx_le",
                "rt_b_fx_lt",
                "rt_b_fx_mod",
                "rt_b_fx_mul",
                "rt_b_fx_sub",
                "rt_b_fx_sub_v",
                "rt_b_fxand",
                "rt_b_fxmulhi",
                "rt_b_fxor",
                "rt_b_fxshl",
                "rt_b_fxshr",
                "rt_b_fxxor",
                "rt_b_ge",
                "rt_b_gt",
                "rt_b_hmac_sha256",
                "rt_b_i32_vec_add",
                "rt_b_i32_vec_dot",
                "rt_b_i32_vec_filter_range",
                "rt_b_i32_vec_filter_sel",
                "rt_b_i32_vec_from_list",
                "rt_b_i32_vec_hist",
                "rt_b_i32_vec_len",
                "rt_b_i32_vec_make",
                "rt_b_i32_vec_mask_range",
                "rt_b_i32_vec_pack_cond",
                "rt_b_i32_vec_ref",
                "rt_b_i32_vec_set",
                "rt_b_i32_vec_sum",
                "rt_b_i32_vecp",
                "rt_b_i64_clz",
                "rt_b_i64_ctz",
                "rt_b_i64_popcnt",
                "rt_b_i64_vec_count_distinct_sel",
                "rt_b_i64_vec_ecc",
                "rt_b_i64_vec_from_list",
                "rt_b_i64_vec_hash_sum",
                "rt_b_i64_vec_len",
                "rt_b_i64_vec_make",
                "rt_b_i64_vec_ntt",
                "rt_b_i64_vec_pqmul",
                "rt_b_i64_vec_radix_part8",
                "rt_b_i64_vec_ref",
                "rt_b_i64_vec_set",
                "rt_b_i64_vec_sum",
                "rt_b_i64_vecp",
                "rt_b_int",
                "rt_b_le",
                "rt_b_len",
                "rt_b_length",
                "rt_b_list",
                "rt_b_list_to_vec",
                "rt_b_lt",
                "rt_b_make_map",
                "rt_b_make_pid",
                "rt_b_map_del",
                "rt_b_map_fold",
                "rt_b_map_from_pairs",
                "rt_b_map_get",
                "rt_b_map_get_id_sub",
                "rt_b_map_get_raw",
                "rt_b_map_get_str_sub",
                "rt_b_map_get_sym_raw",
                "rt_b_map_has",
                "rt_b_map_has_raw",
                "rt_b_map_has_sym_raw",
                "rt_b_map_keys",
                "rt_b_map_len",
                "rt_b_map_merge",
                "rt_b_map_new",
                "rt_b_map_put",
                "rt_b_mapp",
                "rt_b_member",
                "rt_b_mmap_file",
                "rt_b_monitor",
                "rt_b_mul",
                "rt_b_node_connect",
                "rt_b_node_listen",
                "rt_b_not",
                "rt_b_nth",
                "rt_b_null",
                "rt_b_num_eq",
                "rt_b_number_to_string",
                "rt_b_numberp",
                "rt_b_pairp",
                "rt_b_par_run",
                "rt_b_parse_lisp",
                "rt_b_pfold",
                "rt_b_pidp",
                "rt_b_pmap",
                "rt_b_pmap_vec",
                "rt_b_print",
                "rt_b_print_err",
                "rt_b_print_str",
                "rt_b_print_err_str",
                "rt_b_proc_read_line",
                "rt_b_proc_spawn",
                "rt_b_proc_wait",
                "rt_b_proc_write",
                "rt_b_put",
                "rt_b_read_file",
                "rt_b_read_line",
                "rt_b_recv",
                "rt_b_recv_deadline",
                "rt_b_recv_mbox_raw",
                "rt_b_recv_stash_put",
                "rt_b_recv_stash_take",
                "rt_b_recv_timeout",
                "rt_b_reverse",
                "rt_b_secret_slot_tls13_open",
                "rt_b_secret_slot_tls13_seal",
                "rt_b_self",
                "rt_b_send",
                "rt_b_sha256",
                "rt_b_shm_ring_attach",
                "rt_b_shm_ring_call",
                "rt_b_shm_ring_close",
                "rt_b_slice",
                "rt_b_slice_eq",
                "rt_b_slice_len",
                "rt_b_slice_ref",
                "rt_b_slice_to_string",
                "rt_b_slice_to_symbol",
                "rt_b_slicep",
                "rt_b_spawn",
                "rt_b_str",
                "rt_b_strbuf_clear",
                "rt_b_strbuf_len",
                "rt_b_strbuf_new",
                "rt_b_strbuf_push_backref",
                "rt_b_strbuf_push_byte",
                "rt_b_strbuf_push_f32",
                "rt_b_strbuf_push_f64",
                "rt_b_strbuf_push_i64",
                "rt_b_strbuf_push_slice",
                "rt_b_strbuf_push_str",
                "rt_b_strbuf_push_u16",
                "rt_b_strbuf_push_u32",
                "rt_b_strbuf_push_u56",
                "rt_b_strbuf_push_u64",
                "rt_b_strbuf_to_str",
                "rt_b_strbufp",
                "rt_b_string_append",
                "rt_b_string_downcase",
                "rt_b_string_eq_at",
                "rt_b_string_find",
                "rt_b_string_join",
                "rt_b_string_length",
                "rt_b_string_ref",
                "rt_b_string_to_number",
                "rt_b_string_to_symbol",
                "rt_b_stringp",
                "rt_b_sub",
                "rt_b_substring",
                "rt_b_sym",
                "rt_b_symbol_to_string",
                "rt_b_symbolp",
                "rt_b_sys_argv",
                "rt_b_sys_exec",
                "rt_b_sys_fd_read_bytes",
                "rt_b_sys_fd_read_exact_ptr",
                "rt_b_sys_fd_read_ptr",
                "rt_b_sys_fd_write_bytes",
                "rt_b_sys_fd_write_ptr",
                "rt_b_sys_getcwd",
                "rt_b_sys_lstat",
                "rt_b_sys_mkdir",
                "rt_b_sys_random_bytes",
                "rt_b_sys_readdir",
                "rt_b_sys_readlink",
                "rt_b_sys_rename",
                "rt_b_sys_stat",
                "rt_b_sys_time_ns",
                "rt_b_sys_unlink",
                "rt_b_sys_wall_seconds",
                "rt_b_u64",
                "rt_b_u64_to_i64",
                "rt_b_u64_not",
                "rt_b_u64_bswap",
                "rt_b_u64_add",
                "rt_b_u64_sub",
                "rt_b_u64_mul",
                "rt_b_u64_mulhi",
                "rt_b_u64_div",
                "rt_b_u64_rem",
                "rt_b_u64_add_carry",
                "rt_b_u64_sub_borrow",
                "rt_b_u64_and",
                "rt_b_u64_or",
                "rt_b_u64_xor",
                "rt_b_u64_shl",
                "rt_b_u64_shr",
                "rt_b_u64_sar",
                "rt_b_u64_rotl",
                "rt_b_u64_rotr",
                "rt_b_u64_eq",
                "rt_b_u64_lt",
                "rt_b_u64_le",
                "rt_b_u64_gt",
                "rt_b_u64_ge",
                "rt_w1d_u64_to_val",
                "rt_w1d_i64_to_val",
                "rt_b_u8_vec_adc_rows",
                "rt_b_u8_vec_copy_str",
                "rt_b_u8_vec_find",
                "rt_b_u8_vec_from_list",
                "rt_b_u8_vec_hamming_rows",
                "rt_b_u8_vec_len",
                "rt_b_u8_vec_make",
                "rt_b_u8_vec_ref",
                "rt_b_u8_vec_set",
                "rt_b_u8_vec_sum",
                "rt_b_u8_vec_u16_at",
                "rt_b_u8_vec_u32_at",
                "rt_b_u8_vec_u56_at",
                "rt_b_u8_vecp",
                "rt_b_unix_accept",
                "rt_b_unix_close",
                "rt_b_unix_connect",
                "rt_b_unix_listen",
                "rt_b_unix_read_line",
                "rt_b_unix_read_line_bounded",
                "rt_b_unix_write",
                "rt_b_unix_write_bounded",
                "rt_b_uring_batch_pread_u8",
                "rt_b_uring_batch_pwrite_sync",
                "rt_b_uring_close",
                "rt_b_uring_open",
                "rt_b_uring_probe",
                "rt_b_uring_ring_pread_u8",
                "rt_b_uring_ring_pwrite_sync",
                "rt_b_vec",
                "rt_b_vec_len",
                "rt_b_vec_make",
                "rt_b_vec_ref",
                "rt_b_vec_set",
                "rt_b_vecp",
                "rt_b_vecx_append",
                "rt_b_vecx_drop",
                "rt_b_vecx_push",
                "rt_b_vecx_sub",
                "rt_b_vecx_tail",
                "rt_b_vecx_take",
                "rt_b_write_elf_raw",
                "rt_b_write_file",
                "rt_b_write_stdout",
                "rt_b_xa_jit_call",
                "rt_b_xa_jit_sandbox",
                "rt_b_xa_jit_sandbox_isolated",
                "rt_b_xa_jit_sandbox_stats",
                "rt_b_xa_try",
                "rt_call_clo",
                "rt_div2",
                "rt_ext_bytes_cmp_str_range",
                "rt_ext_bytes_crc32c",
                "rt_ext_bytes_eq",
                "rt_ext_bytes_eq_str_at",
                "rt_ext_bytes_len",
                "rt_ext_bytes_u16_at",
                "rt_ext_bytes_u32_at",
                "rt_ext_bytes_u8_at",
                "rt_i64_to_val",
                "rt_mod2",
                "rt_mul2",
                "rt_mut_bytes_color_conv",
                "rt_mut_bytes_copy_from",
                "rt_mut_bytes_fill",
                "rt_mut_bytes_len",
                "rt_mut_bytes_png_unfilter",
                "rt_mut_bytes_set_i64",
                "rt_mut_bytes_set_u16",
                "rt_mut_bytes_set_u32",
                "rt_mut_bytes_set_u8",
                "rt_mut_bytes_swizzle4",
                "rt_mut_bytes_u16_at",
                "rt_mut_bytes_u32_at",
                "rt_mut_bytes_u8_at",
                "rt_mut_bytes_yuv420_to_rgba",
                "rt_neg",
                "rt_sub2"
            ]
        )).is_none()))
    )
}

/// True when `r` is caller-saved (`< 19`) and every SSA name in `ns` is also held in a root register (`x19..x22`) of `st`
/// (so refining `r` to constant nil/t cannot lose any live root).
// local
fn xav_a64_csp_held_elsewhere_p(st: Vec<Val>, r: i64, ns: Vec<Val>) -> bool {
    if (r < 19) {
        xav_list_fold(
            (|ok: bool, nm| -> bool {
                (if al_truthy(&(ok)) { xav_a64_csp_reg_has_other_p(st, 19, 23, -1, nm) } else { None })
            }),
            true,
            ns
        )
    } else {
        None
    }
}

/// True when any GPR in `[i, e)` other than `skip` holds SSA name `nm`.
// local
fn xav_a64_csp_reg_has_other_p(st: Vec<Val>, i: i64, e: i64, skip: i64, nm: Val) -> bool {
    if (i >= e) {
        None
    } else if ((!(i == skip)) && al_truthy(&(xav_a64_csp_tok_has_p(al_at(st, i), nm)))) {
        true
    } else {
        xav_a64_csp_reg_has_other_p(st, al_wrap((i + 1)), e, skip, nm)
    }
}

/// True when machine block `b` is a short edge-store/trampoline block (`<= 3` instructions ending in unconditional `b`).
// local
fn xav_a64_csp_edge_blk_p(v: Vec<Val>, cfg: Vec<Val>, b: i64) -> bool {
    let bs = al_at(al_at(cfg, 0), b);
    let be = al_at(al_at(cfg, 1), b);
    ((be > bs) && ((al_wrap((be - bs)) <= 3) && al_eq(head(al_at(v, al_wrap((be - 1)))), sym("b"))))
}

/// Refine GPR `r` in `st` to constant `(k . k)` along a proven equality edge when `r` is not a frame address or
/// clobbered/stale, and either `r` is unnamed/non-GC-safe or (`edge-p` and `r < 19`) `k` is nil/t (`7`/`15`) and
/// `r`'s SSA names are dead at `bid` or still held in a root register.
// local
fn xav_a64_csp_refine_const(st: Vec<Val>, r: i64, k: i64, ax: Vec<Val>, bid: i64, edge_p: bool) -> Vec<Val> {
    if ((r < 0) || (r >= 31)) {
        st
    } else {
        let cur = al_at(st, r);
        let gcs = al_at(ax, 8);
        if (al_truthy(&(xav_a64_csp_frame_tok_p(cur))) ||
            al_eq(cur, sym("clob")) ||
            al_eq(cur, sym("stale"))) {
            st
        } else if (!(al_truthy(&(xav_a64_csp_gc_safe_p(cur, gcs))))) {
            map_put(st, r, cons(sym("k"), k))
        } else if (al_truthy(&(edge_p)) &&
            (r < 19) &&
            ((k == 7) || (k == 15)) &&
            (al_truthy(&(xav_a64_csp_tok_dead_at_p(cur, ax, bid))) ||
                al_truthy(&(xav_a64_csp_held_elsewhere_p(st, r, xav_a64_csp_tnames(cur)))))) {
            map_put(st, r, cons(sym("k"), k))
        } else {
            st
        }
    }
}

/// Refine a register (and both inputs of a preceding `orr-r`, skipping pure stores) on a proven zero-tag (`(r & 7) == 0`) edge.
// local
fn xav_a64_csp_refine_tag0_pair(st: Vec<Val>, v: Vec<Val>, ps: i64, idx: i64, r: i64, gcs: HashMap<Val, Val>) -> Vec<Val> {
    let s1 = xav_a64_csp_refine_tag0(st, r, gcs);
    let j0 = if ((idx > al_wrap((ps + 1))) &&
            al_truthy(&(member(head(al_at(v, al_wrap((idx - 1)))), vec![sym("stur-x"), sym("str-x"), sym("stp-off")])))) {
        al_wrap((idx - 2))
    } else {
        al_wrap((idx - 1))
    };
    if (j0 >= ps) {
        let p2 = al_at(v, j0);
        if (al_eq(head(p2), sym("orr-r")) &&
            (xav_i1(p2) == r) &&
            al_truthy(&(fixnump(xav_i2(p2)))) &&
            al_truthy(&(fixnump(xav_i3(p2))))) {
            xav_a64_csp_refine_tag0(xav_a64_csp_refine_tag0(s1, xav_i2(p2), gcs), xav_i3(p2), gcs)
        } else {
            s1
        }
    } else {
        s1
    }
}

/// Target AIR block id of `b` (or of its single unconditional `(b L)` target when `b` is a 1-instruction trampoline).
// local
fn xav_a64_csp_tramp_bid(v: Vec<Val>, cfg: Vec<Val>, ax: Vec<Val>, b: i64, bid: i64) -> i64 {
    let bs = al_at(al_at(cfg, 0), b);
    let be = al_at(al_at(cfg, 1), b);
    let su = al_at(al_at(cfg, 3), b);
    if ((al_wrap((be - bs)) == 1) &&
        al_eq(head(al_at(v, bs)), sym("b")) &&
        pairp(su) &&
        tail(su).is_none()) {
        let s2 = al_at(al_at(cfg, 0), head(su));
        let tw = al_at(al_at(ax, 2), s2);
        if vecp(tw) {
            al_at(tw, 0)
        } else {
            bid
        }
    } else {
        bid
    }
}

/// Path-sensitive constant and tag-000 refinement on CFG edge `p -> b` from predecessor `p`'s terminating branch:
/// `cbz`/`cbnz` proves `r == 0` on the zero edge (and `(src & 7) == 0` after `and-bm r src 0 2`); `cmp-i r K` +
/// `bcond eq/ne` proves `r == K` on the equal edge; `tst-bm r 0 2` + `bcond eq/ne` proves `(r & 7) == 0` on the
/// zero-tag edge (and both inputs of a preceding `orr-r`).
// local
fn xav_a64_csp_edge_refine(st: Vec<Val>, v: Vec<Val>, cfg: Vec<Val>, p: i64, b: i64, ax: Vec<Val>, bid: i64) -> Vec<Val> {
    let ps = al_at(al_at(cfg, 0), p);
    let pe = al_at(al_at(cfg, 1), p);
    let bs = al_at(al_at(cfg, 0), b);
    let li = (if (pe > ps) { al_at(v, al_wrap((pe - 1))) } else { None });
    let op = (if pairp(li) { head(li) } else { None });
    let tgt = (if pairp(li) { xav_a64_csp_br_tgt(li) } else { None });
    let blbl = (if al_eq(head(al_at(v, bs)), sym("lbl")) { xav_i1(al_at(v, bs)) } else { None });
    let taken = ((!tgt.is_none()) && ((!blbl.is_none()) && (tgt == blbl)));
    let fall = (b == al_wrap((p + 1)));
    let bid2 = xav_a64_csp_tramp_bid(v, cfg, ax, b, bid);
    let gcs = al_at(ax, 8);
    if (li.is_none() || (al_truthy(&(taken)) && al_truthy(&(fall)))) {
        st
    } else if (((al_eq(op, sym("cbz")) && al_truthy(&(taken))) ||
            (al_eq(op, sym("cbnz")) && al_truthy(&(fall)))) &&
        al_truthy(&(fixnump(xav_i1(li))))) {
        let r = xav_i1(li);
        let s1 = xav_a64_csp_refine_const(st, r, 0, ax, bid2, xav_a64_csp_edge_blk_p(v, cfg, b));
        if (al_wrap((pe - 1)) > ps) {
            let prev = al_at(v, al_wrap((pe - 2)));
            if (al_eq(head(prev), sym("and-bm")) &&
                (xav_i1(prev) == r) &&
                al_truthy(&(fixnump(xav_i2(prev)))) &&
                (xav_i3(prev) == 0) &&
                (xav_i4(prev) == 2)) {
                xav_a64_csp_refine_tag0_pair(s1, v, ps, al_wrap((pe - 2)), xav_i2(prev), gcs)
            } else {
                s1
            }
        } else {
            s1
        }
    } else if (al_eq(op, sym("bcond")) && (al_wrap((pe - 1)) > ps)) {
        let prev = al_at(v, al_wrap((pe - 2)));
        let cc = xav_i1(li);
        if (al_eq(head(prev), sym("cmp-i")) &&
            al_truthy(&(fixnump(xav_i1(prev)))) &&
            al_truthy(&(fixnump(xav_i2(prev)))) &&
            ((al_truthy(&(taken)) && (cc == "eq")) || (al_truthy(&(fall)) && (cc == "ne")))) {
            let r = xav_i1(prev);
            let k = xav_i2(prev);
            let s1 = xav_a64_csp_refine_const(st, r, k, ax, bid2, xav_a64_csp_edge_blk_p(v, cfg, b));
            if ((k == 0) && (al_wrap((pe - 2)) > ps)) {
                let p2 = al_at(v, al_wrap((pe - 3)));
                if (al_eq(head(p2), sym("and-bm")) &&
                    (xav_i1(p2) == r) &&
                    al_truthy(&(fixnump(xav_i2(p2)))) &&
                    (xav_i3(p2) == 0) &&
                    (xav_i4(p2) == 2)) {
                    xav_a64_csp_refine_tag0_pair(s1, v, ps, al_wrap((pe - 3)), xav_i2(p2), gcs)
                } else {
                    s1
                }
            } else {
                s1
            }
        } else if (al_eq(head(prev), sym("tst-bm")) &&
            al_truthy(&(fixnump(xav_i1(prev)))) &&
            (xav_i2(prev) == 0) &&
            (xav_i3(prev) == 2) &&
            ((al_truthy(&(taken)) && (cc == "eq")) || (al_truthy(&(fall)) && (cc == "ne")))) {
            xav_a64_csp_refine_tag0_pair(st, v, ps, al_wrap((pe - 2)), xav_i1(prev), gcs)
        } else {
            st
        }
    } else {
        st
    }
}

/// True when AIR block `bid` is a pure trap block (terminator is `trap`).
// local
fn xav_a64_csp_trap_blk_p(af: Vec<Val>, bid: i64) -> bool {
    let b = al_at(al_at(af, 10), bid);
    let term = al_at(b, 4);
    (pairp(term) && (nth(1, term) == "trap"))
}

/// Find the single source variable of `(l.eq (l.and (l.val.bits X) (i 7)) (i 0))` defining `cond-nm` in block `b`, or nil.
// local
fn xav_a64_csp_fix_guard_var(b: Vec<Val>, cond_nm: String, want_op: String) -> Val {
    let defs = xav_list_fold(
        (|m: HashMap<Val, Val>, pi: Vec<Val>| -> HashMap<Val, Val> {
            if (pairp(nth(0, pi)) && pairp(head(nth(0, pi)))) {
                map_put(m, head(head(nth(0, pi))), pi)
            } else {
                m
            }
        }),
        HashMap::new(),
        al_at(b, 3)
    );
    let p1 = al_map_get_or(defs, cond_nm, None);
    if (pairp(p1) &&
        (nth(1, p1) == want_op) &&
        (xav_list_len(nth(2, p1)) == 2) &&
        symbolp(nth(0, nth(2, p1))) &&
        (nth(1, nth(2, p1)) == vec![sym("i"), 0])) {
        let p2 = al_map_get_or(defs, (nth(0, nth(2, p1))).to_string(), None);
        if (pairp(p2) &&
            (nth(1, p2) == "l.and") &&
            (xav_list_len(nth(2, p2)) == 2) &&
            symbolp(nth(0, nth(2, p2))) &&
            (nth(1, nth(2, p2)) == vec![sym("i"), 7])) {
            let p3 = al_map_get_or(defs, (nth(0, nth(2, p2))).to_string(), None);
            if (pairp(p3) &&
                (nth(1, p3) == "l.val.bits") &&
                (xav_list_len(nth(2, p3)) == 1) &&
                symbolp(nth(0, nth(2, p3)))) {
                (nth(0, nth(2, p3))).to_string()
            } else {
                (nth(0, nth(2, p2))).to_string()
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Walk the straight-line dominator guard chain from block `bid` (at most `fuel` steps) and mark every value proven
/// `(X & 7) == 0` by a trap guard as `b1` (pointer-free fixnum) in `m`.
// local
fn xav_a64_csp_entry_fix_names(af: Vec<Val>, eqv: HashMap<Val, Val>, bid: i64, fuel: i64, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ((fuel <= 0) || (bid < 0) || (bid >= al_at(af, 6))) {
        m
    } else {
        let b = al_at(al_at(af, 10), bid);
        let term = al_at(b, 4);
        let es = al_at(al_at(af, 7), bid);
        if (pairp(term) &&
            (nth(1, term) == "br") &&
            (xav_list_len(es) == 2) &&
            pairp(nth(2, term)) &&
            symbolp(nth(0, nth(2, term)))) {
            let t0 = head(nth(0, es));
            let t1 = head(nth(1, es));
            let cn = (nth(0, nth(2, term))).to_string();
            if (al_truthy(&(xav_a64_csp_trap_blk_p(af, t1))) &&
                (!(al_truthy(&(xav_a64_csp_trap_blk_p(af, t0)))))) {
                let v = xav_a64_csp_fix_guard_var(b, cn, "l.eq");
                xav_a64_csp_entry_fix_names(af, eqv, t0, al_wrap((fuel - 1)), (if stringp(v) { map_put(m, xav_a64_csp_root(eqv, v, 16), sym("tag0")) } else { m }))
            } else if (al_truthy(&(xav_a64_csp_trap_blk_p(af, t0))) &&
                (!(al_truthy(&(xav_a64_csp_trap_blk_p(af, t1)))))) {
                let v = xav_a64_csp_fix_guard_var(b, cn, "l.ne");
                xav_a64_csp_entry_fix_names(af, eqv, t1, al_wrap((fuel - 1)), (if stringp(v) { map_put(m, xav_a64_csp_root(eqv, v, 16), sym("tag0")) } else { m }))
            } else {
                m
            }
        } else {
            m
        }
    }
}

/// Token of `(csel rd rn rm cc)` from operand tokens `a` and `b` (depth-1 `csel` token only when at least one operand
/// carries a value name, else `tjoin` so loop fixpoints cannot oscillate).
// local
fn xav_a64_csp_csel_tok(a: Val, b: Val, gcs: HashMap<Val, Val>) -> Val {
    if (al_truthy(&(xav_a64_csp_frame_tok_p(a))) || al_truthy(&(xav_a64_csp_frame_tok_p(b)))) {
        sym("fpu")
    } else if (al_truthy(&(xav_a64_csp_tc_tok_p(a))) || al_truthy(&(xav_a64_csp_tc_tok_p(b)))) {
        sym("tcu")
    } else if (al_eq(a, sym("clob")) || al_eq(b, sym("clob"))) {
        sym("clob")
    } else if (al_eq(a, sym("stale")) || al_eq(b, sym("stale"))) {
        sym("stale")
    } else if (a == b) {
        a
    } else if ((pairp(a) && al_eq(head(a), sym("csel"))) || (pairp(b) && al_eq(head(b), sym("csel")))) {
        xav_a64_csp_tjoin(a, b, gcs)
    } else if (pairp(xav_a64_csp_tnames(a)) || pairp(xav_a64_csp_tnames(b))) {
        vec![sym("csel"), a, b]
    } else {
        xav_a64_csp_tjoin(a, b, gcs)
    }
}

/// Def-map entries for `dup` ranges (and shrink-wrapped loop-header copies of `[4, pp)`) that copy a single-result
/// `l.load (type val)` instruction: the copied `ldur-x`/`ldr-x` defines a weak token of the AIR load's destination so
/// joins with the hot path preserve GC-safety.
// local
fn xav_a64_csp_dup_val_defs(af: Vec<Val>, v: Vec<Val>, ov: Vec<Val>, eqv: HashMap<Val, Val>, dm: HashMap<Val, Val>, j: i64, n: i64) -> HashMap<Val, Val> {
    let dm1 = xav_a64_csp_dup_val_defs_loop(af, v, ov, eqv, dm, j, n);
    xav_a64_csp_sw_val_defs(af, v, dm1, n)
}

/// Loop of xav-a64-csp-dup-val-defs over `dup` ranges in v[j, n).
// local
fn xav_a64_csp_dup_val_defs_loop(af: Vec<Val>, v: Vec<Val>, ov: Vec<Val>, eqv: HashMap<Val, Val>, dm: HashMap<Val, Val>, j: i64, n: i64) -> HashMap<Val, Val> {
    if (j >= n) {
        dm
    } else {
        let ow = al_at(ov, j);
        let ins = al_at(v, j);
        let pi = if (vecp(ow) &&
                (al_at(ow, 2) == "dup") &&
                al_truthy(&(member(head(ins), vec![sym("ldur-x"), sym("ldr-x")])))) {
            xav_a64_csp_air_ins(af, al_at(ow, 0), al_at(ow, 1))
        } else {
            None
        };
        xav_a64_csp_dup_val_defs_loop(af, v, ov, eqv, if (pairp(pi) &&
                (nth(1, pi) == "l.load") &&
                pairp(nth(0, pi)) &&
                (tail(nth(0, pi))).is_none() &&
                (tail(head(nth(0, pi))) == "val") &&
                al_truthy(&(fixnump(xav_i1(ins)))) &&
                (xav_i1(ins) >= 0) &&
                (xav_i1(ins) < 31) &&
                (!dm.contains_key(j))) {
            {
                let rt = xav_a64_csp_root(eqv, head(head(nth(0, pi))), 16);
                map_put(dm, j, vec![cons(cons(sym("w"), rt), cons(xav_i1(ins), None))])
            }
        } else {
            dm
        }, al_wrap((j + 1)), n)
    }
}

/// Index of the first `(stp-pre 29 30 31 -2)` in v[i, n), or -1.
// local
fn xav_a64_csp_find_push(v: Vec<Val>, i: i64, n: i64) -> i64 {
    if (i >= n) {
        -1
    } else if (al_at(v, i) == vec![sym("stp-pre"), 29, 30, 31, -2]) {
        i
    } else {
        xav_a64_csp_find_push(v, al_wrap((i + 1)), n)
    }
}

/// Index of the first unconditional `(b L)` in v[i, hi), or -1.
// local
fn xav_a64_csp_find_b(v: Vec<Val>, i: i64, hi: i64) -> i64 {
    if (i >= hi) {
        -1
    } else if al_eq(head(al_at(v, i)), sym("b")) {
        i
    } else {
        xav_a64_csp_find_b(v, al_wrap((i + 1)), hi)
    }
}

/// Index of `(lbl L)` in v[i, n), or -1.
// local
fn xav_a64_csp_find_lbl(v: Vec<Val>, i: i64, n: i64, lbl: Val) -> i64 {
    if (i >= n) {
        -1
    } else if (al_eq(head(al_at(v, i)), sym("lbl")) && (xav_i1(al_at(v, i)) == lbl)) {
        i
    } else {
        xav_a64_csp_find_lbl(v, al_wrap((i + 1)), n, lbl)
    }
}

/// Map `offset -> val-root-name` for every `val`-anchored `(ldur-x r base off)` in the shrink-wrap prefix v[i, pp).
// local
fn xav_a64_csp_sw_prefix_loads(af: Vec<Val>, v: Vec<Val>, dm: HashMap<Val, Val>, i: i64, pp: i64, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i >= pp) {
        m
    } else {
        let ins = al_at(v, i);
        let ws = al_map_get_or(dm, i, None);
        let vt = al_at(af, 3);
        xav_a64_csp_sw_prefix_loads(af, v, dm, al_wrap((i + 1)), pp, if (al_eq(head(ins), sym("ldur-x")) &&
                al_truthy(&(fixnump(xav_i3(ins)))) &&
                pairp(ws) &&
                pairp(head(head(ws))) &&
                (al_map_get_or(vt, tail(head(head(ws))), "") == "val")) {
            map_put(m, xav_i3(ins), tail(head(head(ws))))
        } else {
            m
        })
    }
}

/// Bind unanchored `(ldur-x r base off)` instructions in a shrink-wrapped loop header v[i, ji) whose offset matches a
/// `val`-anchored load in `[4, pp)` (the loop header is a shrink-wrap copy of `[4, pp)` jumping into `join_lbl`).
// local
fn xav_a64_csp_sw_hdr_loads(v: Vec<Val>, om: HashMap<Val, Val>, dm: HashMap<Val, Val>, i: i64, ji: i64) -> HashMap<Val, Val> {
    if (i >= ji) {
        dm
    } else {
        let ins = al_at(v, i);
        let rt = if (al_eq(head(ins), sym("ldur-x")) &&
                al_truthy(&(fixnump(xav_i3(ins)))) &&
                (!dm.contains_key(i)) &&
                al_truthy(&(fixnump(xav_i1(ins)))) &&
                (xav_i1(ins) >= 0) &&
                (xav_i1(ins) < 31)) {
            al_map_get_or(om, xav_i3(ins), None)
        } else {
            None
        };
        xav_a64_csp_sw_hdr_loads(v, om, if stringp(rt) {
            map_put(dm, i, vec![cons(cons(sym("w"), rt), cons(xav_i1(ins), None))])
        } else {
            dm
        }, al_wrap((i + 1)), ji)
    }
}

/// Add weak `val` defs symmetrically between the shrink-wrap prefix `[4, pp)` and loop-header copy `[bi+1, ji)`.
// local
fn xav_a64_csp_sw_val_defs(af: Vec<Val>, v: Vec<Val>, dm: HashMap<Val, Val>, n: i64) -> HashMap<Val, Val> {
    let pp = xav_a64_csp_find_push(v, 0, n);
    if (pp <= 4) {
        dm
    } else {
        let bi = xav_a64_csp_find_b(v, pp, (if (al_wrap((pp + 100)) < n) { al_wrap((pp + 100)) } else { n }));
        let ji = if (bi >= 0) {
            xav_a64_csp_find_lbl(v, al_wrap((bi + 1)), n, xav_i1(al_at(v, bi)))
        } else {
            -1
        };
        if ((bi >= 0) && (ji > al_wrap((bi + 1))) && (al_wrap((ji - bi)) < 256)) {
            let om1 = xav_a64_csp_sw_prefix_loads(af, v, dm, 4, pp, HashMap::new());
            let om2 = xav_a64_csp_sw_prefix_loads(af, v, dm, al_wrap((bi + 1)), ji, HashMap::new());
            let dm1 = (if (om1.len() > 0) { xav_a64_csp_sw_hdr_loads(v, om1, dm, al_wrap((bi + 1)), ji) } else { dm });
            if (om2.len() > 0) {
                xav_a64_csp_sw_hdr_loads(v, om2, dm1, 4, pp)
            } else {
                dm1
            }
        } else {
            dm
        }
    }
}

/// Collect all rename chains from block `x` to `bid` (both direct edges and paths through codeless/0-inst blocks):
/// fast path when `x` has a direct edge to `bid` (instant `nil` when `bid` has no params; 1-hop codeless check else),
/// else BFS up to 16 visits.
// local
fn xav_a64_csp_edge_paths(ax: Vec<Val>, x: i64, bid: i64) -> Val {
    let af = al_at(ax, 0);
    let es = al_at(al_at(af, 7), x);
    let hit = xav_a64_csp_alist(bid, es);
    let bps = al_at(al_at(al_at(af, 10), bid), 2);
    if (pairp(hit) && bps.is_none()) {
        vec![None]
    } else if pairp(hit) {
        let d1 = vec![xav_a64_csp_edges_ren(ax, es, bid)];
        let found = xav_list_fold(
            (|acc: Vec<Val>, e2| -> Vec<Val> {
                let u = head(e2);
                if ((u == bid) ||
                    (!(al_truthy(&(xav_a64_csp_codeless_p(ax, u, 0))) ||
                        ((al_at(al_at(al_at(af, 10), u), 6)).len() == 0)))) {
                    acc
                } else {
                    let es2 = al_at(al_at(af, 7), u);
                    if pairp(xav_a64_csp_alist(bid, es2)) {
                        cons(vec![xav_a64_csp_edges_ren(ax, es, u), xav_a64_csp_edges_ren(ax, es2, bid)], acc)
                    } else {
                        acc
                    }
                }
            }),
            vec![d1],
            es
        );
        if tail(found).is_none() {
            d1
        } else {
            vec![xav_a64_csp_merge_ren_chains(found, None)]
        }
    } else {
        let found0 = xav_a64_csp_edge_bfs_all(ax, bid, vec![x], None, map_put(HashMap::new(), x, cons(-1, None)), 0, None, None);
        let found = if found0.is_none() {
            xav_a64_csp_edge_bfs_all(ax, bid, vec![x], None, map_put(HashMap::new(), x, cons(-1, None)), 0, None, true)
        } else {
            found0
        };
        if found.is_none() {
            sym("none")
        } else if tail(found).is_none() {
            head(found)
        } else {
            vec![xav_a64_csp_merge_ren_chains(found, None)]
        }
    }
}

/// True when AIR block `u` is a pure branch-only block (only pure comparison/bit-test/const ops and `br`/`jump`
/// terminator) that jump-threading can legally skip on an edge.
// local
fn xav_a64_csp_pure_br_blk_p(af: Vec<Val>, u: i64) -> bool {
    let b = al_at(al_at(af, 10), u);
    let term = al_at(b, 4);
    if pairp(term) {
        if al_truthy(&(member(nth(1, term), vec!["br", "jump"]))) {
            xav_list_fold(
                (|ok: bool, pi: Vec<Val>| -> bool {
                    if al_truthy(&(ok)) {
                        member(
                            nth(1, pi),
                            vec![
                                "l.val.bits",
                                "l.fix.word",
                                "l.and",
                                "l.or",
                                "l.xor",
                                "l.eq",
                                "l.ne",
                                "l.lt",
                                "l.le",
                                "l.gt",
                                "l.ge",
                                "l.ult",
                                "l.ule",
                                "l.ugt",
                                "l.uge",
                                "h.is",
                                "h.const"
                            ]
                        )
                    } else {
                        None
                    }
                }),
                true,
                al_at(b, 3)
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// BFS collecting all paths from `cur` to `bid` through codeless (or when `br-ok`, pure branch-only) blocks onto `acc`.
// local
fn xav_a64_csp_edge_bfs_all(ax: Vec<Val>, bid: i64, cur: Vec<Val>, nxt: Vec<Val>, par: HashMap<Val, Val>, k: i64, acc: Vec<Val>, br_ok: bool) -> Vec<Val> {
    if (cur.is_none() && nxt.is_none()) {
        acc
    } else if cur.is_none() {
        xav_a64_csp_edge_bfs_all(ax, bid, reverse(nxt), None, par, k, acc, br_ok)
    } else if (k > (if al_truthy(&(br_ok)) { 8 } else { 16 })) {
        acc
    } else {
        let af = al_at(ax, 0);
        let u = head(cur);
        let es = al_at(al_at(af, 7), u);
        let hit = xav_a64_csp_alist(bid, es);
        let acc1 = if pairp(hit) {
            cons(xav_a64_csp_edge_chain(ax, par, u, vec![xav_a64_csp_edges_ren(ax, es, bid)]), acc)
        } else {
            acc
        };
        let r = xav_list_fold(
            (|a, e2| -> Val {
                let v2 = head(e2);
                if ((v2 == bid) ||
                    head(a).contains_key(v2) ||
                    (!(al_truthy(&(xav_a64_csp_codeless_p(ax, v2, 0))) ||
                        ((al_at(al_at(al_at(af, 10), v2), 6)).len() == 0) ||
                        (al_truthy(&(br_ok)) &&
                            pairp(al_at(al_at(al_at(af, 10), v2), 2)) &&
                            al_truthy(&(xav_a64_csp_pure_br_blk_p(af, v2))))))) {
                    a
                } else {
                    cons(map_put(head(a), v2, cons(u, tail(e2))), cons(v2, tail(a)))
                }
            }),
            cons(par, nxt),
            es
        );
        xav_a64_csp_edge_bfs_all(ax, bid, tail(cur), tail(r), head(r), al_wrap((k + 1)), acc1, br_ok)
    }
}

/// Merge multiple rename chains into one rename alist (keeping both slot-specific and spilled-param pairs, plus
/// `(slot (sel . specs) . to)` carrying the exact edge-argument specs for each slot-bound parameter).
// local
fn xav_a64_csp_merge_ren_chains(chains: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if chains.is_none() {
        xav_a64_csp_add_sel_pairs(acc)
    } else {
        let last_al = head(reverse(head(chains)));
        xav_a64_csp_merge_ren_chains(tail(chains), append(last_al, acc))
    }
}

/// Attach `(slot (sel . specs) . (w . tp))` to rename alist `al` for each `(slot . tp)` with slot-bound incoming edge
/// arguments, where `specs` lists only the exact `(v . fa)` names and `(k . kw)` constants passed to `tp` across `al`.
// local
fn xav_a64_csp_add_sel_pairs(al: Vec<Val>) -> Vec<Val> {
    let km = xav_list_fold(
        (|m: HashMap<Val, Val>, pr| -> HashMap<Val, Val> {
            if ((!al_truthy(&(fixnump(head(pr))))) &&
                pairp(head(pr)) &&
                al_eq(head(head(pr)), sym("k")) &&
                pairp(tail(pr))) {
                let tp = tail(tail(pr));
                map_put(m, tp, cons(head(pr), al_map_get_or(m, tp, None)))
            } else {
                m
            }
        }),
        HashMap::new(),
        al
    );
    let sm = xav_list_fold(
        (|m: HashMap<Val, Val>, pr| -> HashMap<Val, Val> {
            if (al_truthy(&(fixnump(head(pr)))) &&
                pairp(head(tail(pr))) &&
                al_eq(head(head(tail(pr))), sym("v")) &&
                pairp(tail(tail(pr)))) {
                let k = concat(head(pr).to_string(), ":", tail(tail(tail(pr))));
                let cur = al_map_get_or(m, k, vec![head(pr), tail(tail(tail(pr))), None]);
                map_put(m, k, vec![nth(0, cur), nth(1, cur), cons(head(tail(pr)), nth(2, cur))])
            } else {
                m
            }
        }),
        HashMap::new(),
        al
    );
    al_map_fold((|acc: Vec<Val>, _k: String, ent| -> Vec<Val> {
        let specs = append(nth(2, ent), al_map_get_or(km, nth(1, ent), None));
        if pairp(specs) {
            cons(cons(nth(0, ent), cons(cons(sym("sel"), specs), cons(sym("w"), nth(1, ent)))), acc)
        } else {
            acc
        }
    }), al, sm)
}

/// True when `x` is a `(csel op1 op2)` whose two operands each match an edge argument spec in `specs`
/// (`(v . nm)` by token name or `(k . kw)` by exact constant).
// local
fn xav_a64_csp_sel_match_p(x: Val, specs: Vec<Val>, gcs: HashMap<Val, Val>) -> bool {
    if pairp(x) {
        if al_eq(head(x), sym("csel")) {
            if al_truthy(&(xav_a64_csp_sel_op_ok_p(nth(1, x), specs, gcs))) {
                xav_a64_csp_sel_op_ok_p(nth(2, x), specs, gcs)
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

/// True when operand token `op` matches some `(v . nm)` or `(k . kw)` spec in `specs` (`tag0` matches only `tag0` specs).
// local
fn xav_a64_csp_sel_op_ok_p(op: Val, specs: Vec<Val>, gcs: HashMap<Val, Val>) -> bool {
    if specs.is_none() {
        None
    } else if (al_eq(head(head(specs)), sym("v")) &&
        (al_truthy(&(xav_a64_csp_tok_has_p(op, tail(head(specs))))) ||
            (al_eq(op, sym("tag0")) && al_eq(al_map_get_or(gcs, tail(head(specs)), None), sym("tag0"))))) {
        true
    } else if (al_eq(head(head(specs)), sym("k")) && (op == head(specs))) {
        true
    } else {
        xav_a64_csp_sel_op_ok_p(op, tail(specs), gcs)
    }
}

/// True when token `x` is a derived-pointer token (`dp` or `(dp . N)`).
// local
fn xav_a64_csp_dp_tok_p(x: Val) -> bool {
    (al_eq(x, sym("dp")) || (pairp(x) && al_eq(head(x), sym("dp"))))
}

/// True when token `x` can hold a GC-managed heap pointer (or a pointer derived from one).
// local
fn xav_a64_csp_ptr_src_p(x: Val, vt: Val, gcs: HashMap<Val, Val>) -> bool {
    if (al_eq(x, sym("gcok")) || al_eq(x, sym("eroot")) || al_truthy(&(xav_a64_csp_dp_tok_p(x)))) {
        true
    } else if (pairp(x) && al_eq(head(x), sym("e")) && (tail(x) >= 19) && (tail(x) <= 22)) {
        true
    } else if (pairp(x) && al_eq(head(x), sym("csel"))) {
        al_or(xav_a64_csp_ptr_src_p(nth(1, x), vt, gcs), || xav_a64_csp_ptr_src_p(nth(2, x), vt, gcs))
    } else if (pairp(xav_a64_csp_tnames(x)) && (!(al_eq(head(x), sym("f0"))))) {
        if mapp(vt) {
            xav_list_fold(
                (|acc: bool, nm| -> bool {
                    let g = al_map_get_or(gcs, nm, None);
                    if al_truthy(&(acc)) {
                        acc
                    } else {
                        (
                            al_eq(g, true) ||
                            (
                                (al_map_get_or(vt, nm, "val") == "val") &&
                                (!(al_truthy(&(member(g, vec![sym("b1"), sym("tag0")])))))
                            )
                        )
                    }
                }),
                None,
                xav_a64_csp_tnames(x)
            )
        } else {
            (!(al_truthy(&(xav_a64_csp_fxk_p(x, gcs)))))
        }
    } else {
        None
    }
}

/// True when joining `x` with an unknown/non-GC-safe token must preserve pointer staleness as `dp`.
// local
fn xav_a64_csp_dp_join_p(x: Val, gcs: HashMap<Val, Val>) -> bool {
    if (al_eq(x, sym("gcok")) || al_eq(x, sym("eroot")) || al_truthy(&(xav_a64_csp_dp_tok_p(x)))) {
        true
    } else if (pairp(x) && al_eq(head(x), sym("e")) && (tail(x) >= 19) && (tail(x) <= 22)) {
        true
    } else if (pairp(x) && al_eq(head(x), sym("csel"))) {
        al_or(xav_a64_csp_dp_join_p(nth(1, x), gcs), || xav_a64_csp_dp_join_p(nth(2, x), gcs))
    } else if pairp(xav_a64_csp_tnames(x)) {
        if (!(al_eq(head(x), sym("f0")))) {
            xav_list_fold(
                (|acc: bool, nm| -> bool {
                    (if al_truthy(&(acc)) { acc } else { al_eq(al_map_get_or(gcs, nm, None), true) })
                }),
                None,
                xav_a64_csp_tnames(x)
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// True when any GPR in bitmask `m` (from `r`) holds a pointer-bearing token in `st`.
// local
fn xav_a64_csp_mask_ptr_p(st: Vec<Val>, m: i64, r: i64, vt: Val, gcs: HashMap<Val, Val>) -> bool {
    if ((r >= 31) || (m == 0)) {
        None
    } else if ((!((m & xav_bit(r)) == 0)) && al_truthy(&(xav_a64_csp_ptr_src_p(al_at(st, r), vt, gcs)))) {
        true
    } else {
        xav_a64_csp_mask_ptr_p(st, m, al_wrap((r + 1)), vt, gcs)
    }
}

/// True when any FP/SIMD register in bitmask `m` (from `r`) holds a pointer-bearing or stale token in `st`.
// local
fn xav_a64_csp_fp_mask_ptr_p(st: Vec<Val>, m: i64, r: i64, vt: Val, gcs: HashMap<Val, Val>) -> bool {
    if ((r >= 32) || (m == 0)) {
        None
    } else if ((!((m & xav_bit(r)) == 0)) &&
        al_truthy(&({
            let t1 = al_at(st, al_wrap((32 + r)));
            (if al_eq(t1, sym("stale")) { true } else { xav_a64_csp_ptr_src_p(t1, vt, gcs) })
        }))) {
        true
    } else {
        xav_a64_csp_fp_mask_ptr_p(st, m, al_wrap((r + 1)), vt, gcs)
    }
}

/// Token a Q store writes into each word: a vector constant keeps it, stale stays stale, pointer-bearing words become
/// derived pointers `(dp . N)`, else fresh.
// local
fn xav_a64_csp_qtok(q: Val, fr: Val, vt: Val, gcs: HashMap<Val, Val>) -> Val {
    if (pairp(q) && al_eq(head(q), sym("k"))) {
        q
    } else if al_eq(q, sym("stale")) {
        sym("stale")
    } else if al_truthy(&(xav_a64_csp_ptr_src_p(q, vt, gcs))) {
        cons(sym("dp"), tail(fr))
    } else {
        fr
    }
}

/// Token kind (`stale`, `dp`, or nil) for a non-8B frame load of bytes [lo, hi) overlapping tracked 8B words in `fm`.
// local
fn xav_a64_csp_load_ov_tok(fm: HashMap<Val, Val>, lo: i64, hi: i64, vt: Val, gcs: HashMap<Val, Val>) -> Val {
    al_map_fold((|acc, k: i64, t1| -> Val {
        if al_eq(acc, sym("stale")) {
            sym("stale")
        } else if ((k < hi) && (al_wrap((k + 8)) > lo)) {
            if al_eq(t1, sym("stale")) {
                sym("stale")
            } else if al_truthy(&(xav_a64_csp_ptr_src_p(t1, vt, gcs))) {
                sym("dp")
            } else {
                acc
            }
        } else {
            acc
        }
    }), None, fm)
}

/// State after load `ins` at `j` through a frame base of offset `o`: 8-byte X and D loads copy their word's token;
/// non-8B frame loads overlapping a stale or pointer-bearing tracked frame word propagate `stale` or `(dp . j)`, else fresh.
// local
fn xav_a64_csp_step_load(st: Vec<Val>, ins: Vec<Val>, j: i64, o: i64, cx: Vec<Val>) -> Vec<Val> {
    let op = head(ins);
    let ls = xav_a64_csp_load_span(ins);
    let w = al_wrap((o + head(tail(ls))));
    let wt = (|k: i64| -> Val {
        al_map_get_or(al_at(st, 64), k, (if (k >= 16) { vec![sym("f"), j, 0] } else { al_at(st, 65) }))
    });
    let __xar_case_k = op;
    if __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") {
        xav_a64_csp_gset(st, xav_i1(ins), wt(w))
    } else if __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-d") {
        map_put(st, al_wrap((32 + xav_i1(ins))), wt(w))
    } else if __xar_case_k == sym("ldp-off") {
        xav_a64_csp_gset(xav_a64_csp_gset(st, xav_i1(ins), wt(w)), xav_i2(ins), wt(al_wrap((w + 8))))
    } else if __xar_case_k == sym("ldp-d-off") {
        map_put(map_put(st, al_wrap((32 + xav_i1(ins))), wt(w)), al_wrap((32 + xav_i2(ins))), wt(al_wrap((w + 8))))
    } else {
        let wm = xav_a64_gpr_write_mask(ins);
        let fm = xav_a64_fp_dest_mask(ins);
        let ov = xav_a64_csp_load_ov_tok(al_at(st, 64), w, al_wrap((w + tail(tail(ls)))), al_at(cx, 2), al_at(cx, 6));
        if al_eq(ov, sym("stale")) {
            xav_a64_csp_fresh_loop(
                xav_a64_csp_fresh_loop(st, wm, 0, 31, 0, sym("stale")),
                fm,
                0,
                32,
                32,
                sym("stale")
            )
        } else {
            xav_a64_csp_write_fresh(st, wm, fm, j, 0, al_eq(ov, sym("dp")))
        }
    }
}

/// True when `ins` provably extracts only small non-pointer scalar bits (low <=8-bit mask/bitfield, `clz`, or `crc32c*`).
// local
fn xav_a64_csp_non_ptr_op_p(ins: Vec<Val>) -> bool {
    let op = head(ins);
    if al_truthy(&(member(op, vec![sym("clz"), sym("crc32cb"), sym("crc32ch"), sym("crc32cw"), sym("crc32cx")]))) {
        true
    } else if al_truthy(&(member(op, vec![sym("and-bm"), sym("and-bm0")]))) {
        if (xav_i3(ins) == 0) {
            if al_truthy(&(fixnump(xav_i4(ins)))) {
                ((xav_i4(ins) >= 0) && (xav_i4(ins) <= 7))
            } else {
                None
            }
        } else {
            None
        }
    } else if al_truthy(&(member(op, vec![sym("ubfm"), sym("sbfm")]))) {
        if al_truthy(&(fixnump(xav_i3(ins)))) {
            if al_truthy(&(fixnump(xav_i4(ins)))) {
                ((xav_i3(ins) <= xav_i4(ins)) && (al_wrap((xav_i4(ins) - xav_i3(ins))) <= 7))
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

/// Stale any explicit ALU-derived pointer `(dp . N)` in root registers `[r, e)` at a safepoint.
// local
fn xav_a64_csp_stale_dp_regs(st: Vec<Val>, r: i64, e: i64) -> Vec<Val> {
    if (r >= e) {
        st
    } else if (pairp(al_at(st, r)) && al_eq(head(al_at(st, r)), sym("dp"))) {
        xav_a64_csp_stale_dp_regs(map_put(st, r, sym("stale")), al_wrap((r + 1)), e)
    } else {
        xav_a64_csp_stale_dp_regs(st, al_wrap((r + 1)), e)
    }
}

/// True when token `x` can hold a GC-managed heap pointer that becomes stale if kept outside roots/GC slots across a
/// safepoint (`gcok`, entry root `(e . 19..22)`, a derived pointer `dp`/`(dp . N)`, a `val` token, or a `csel` with any
/// such operand).
// local
fn xav_a64_csp_stale_tok_p(x: Val, vt: HashMap<Val, Val>, raw: HashMap<Val, Val>) -> bool {
    if (al_eq(x, sym("gcok")) || al_eq(x, sym("eroot")) || al_truthy(&(xav_a64_csp_dp_tok_p(x)))) {
        true
    } else if (pairp(x) && al_eq(head(x), sym("e")) && (tail(x) >= 19) && (tail(x) <= 22)) {
        true
    } else if (pairp(x) && al_eq(head(x), sym("csel"))) {
        al_or(
            xav_a64_csp_stale_tok_p(nth(1, x), vt, raw),
            || xav_a64_csp_stale_tok_p(nth(2, x), vt, raw)
        )
    } else {
        xav_a64_csp_val_tok_p(x, vt, raw)
    }
}

/// Map of label ids defined inside `v[k, ce)` to their instruction index, so cold-tail exit reachability resolves
/// internal forward and backward branches.
// local
fn xav_a64_csp_cold_lbls(v: Vec<Val>, k: i64, ce: i64, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (k >= ce) {
        m
    } else if al_eq(head(al_at(v, k)), sym("lbl")) {
        xav_a64_csp_cold_lbls(v, al_wrap((k + 1)), ce, map_put(m, xav_i1(al_at(v, k)), k))
    } else {
        xav_a64_csp_cold_lbls(v, al_wrap((k + 1)), ce, m)
    }
}

/// Worklist reachability over cold tail `v[j+1, ce)` after a cold safepoint: attaches an `avail` watch for `res-live`
/// at every reachable exiting branch (`b`/`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz` outside `[j+1, ce)`), `ret`, `br`, and on
/// fallthrough past `ce - 1`, following internal branches in `il` in either direction.
// local
fn xav_a64_csp_cold_exits(v: Vec<Val>, ce: i64, il: HashMap<Val, Val>, wl: Vec<Val>, vis: HashMap<Val, Val>, res_live: Vec<Val>, w: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if wl.is_none() {
        w
    } else {
        let k = head(wl);
        let rest = tail(wl);
        if (k >= ce) {
            let wk = al_wrap((-2 - al_wrap((ce - 1))));
            xav_a64_csp_cold_exits(v, ce, il, rest, map_put(vis, ce, true), res_live, if vis.contains_key(ce) {
                w
            } else {
                map_put(w, wk, cons(cons(sym("avail"), res_live), al_map_get_or(w, wk, None)))
            })
        } else if vis.contains_key(k) {
            xav_a64_csp_cold_exits(v, ce, il, rest, vis, res_live, w)
        } else {
            let ins = al_at(v, k);
            let op = head(ins);
            let vis1 = map_put(vis, k, true);
            if al_eq(op, sym("brk")) {
                xav_a64_csp_cold_exits(v, ce, il, rest, vis1, res_live, w)
            } else if al_truthy(&(member(op, vec![sym("ret"), sym("br")]))) {
                xav_a64_csp_cold_exits(v, ce, il, rest, vis1, res_live, map_put(w, k, cons(cons(sym("avail"), res_live), al_map_get_or(w, k, None))))
            } else if al_truthy(&(xav_a64_csp_br_p(ins))) {
                let tgt = xav_a64_csp_br_tgt(ins);
                let int_p = ((!tgt.is_none()) && il.contains_key(tgt));
                let wl1 = (if al_truthy(&(int_p)) { cons(il.get(tgt), rest) } else { rest });
                let wl2 = (if al_truthy(&(xav_a64_csp_uncond_p(ins))) { wl1 } else { cons(al_wrap((k + 1)), wl1) });
                let w1 = if al_truthy(&(int_p)) {
                    w
                } else {
                    map_put(w, k, cons(cons(sym("avail"), res_live), al_map_get_or(w, k, None)))
                };
                xav_a64_csp_cold_exits(v, ce, il, wl2, vis1, res_live, w1)
            } else {
                xav_a64_csp_cold_exits(v, ce, il, cons(al_wrap((k + 1)), rest), vis1, res_live, w)
            }
        }
    }
}

/// Add cold-tail rejoin `avail` watches when safepoint `j` lies inside cold range `(cs ce)` of `(bid, idx)`: every live
/// value in `lc` (plus any live result of `res`) must still be held at every exit/rejoin reachable from `j` in `(j, ce)`.
// local
fn xav_a64_csp_cold_watch(v: Vec<Val>, cm_cold: HashMap<Val, Val>, bid: i64, idx: i64, j: i64, lc: Vec<Val>, res: Vec<Val>, lco: Vec<Val>, iv: Vec<Val>, ni: i64, al: HashMap<Val, Val>, w: HashMap<Val, Val>) -> HashMap<Val, Val> {
    let cr = al_map_get_or(cm_cold, xav_a64_csp_pk(bid, idx), None);
    if (!(pairp(cr) && (j >= nth(0, cr)) && (j < nth(1, cr)))) {
        w
    } else {
        let ce = nth(1, cr);
        let res_live = xav_list_fold(
            (|acc: Vec<Val>, r| -> Vec<Val> {
                if (al_truthy(&(member(r, lco))) ||
                    al_truthy(&(xav_a64_csp_used_in_blk_p(iv, al_wrap((idx + 1)), ni, al, r)))) {
                    cons(r, acc)
                } else {
                    acc
                }
            }),
            lc,
            res
        );
        if res_live.is_none() {
            w
        } else {
            xav_a64_csp_cold_exits(v, ce, xav_a64_csp_cold_lbls(v, al_wrap((j + 1)), ce, HashMap::new()), vec![al_wrap((j + 1))], HashMap::new(), res_live, w)
        }
    }
}

/// True when canonical root `rt` is read by some AIR instruction in `iv[p, ni)`.
// local
fn xav_a64_csp_used_in_blk_p(iv: Vec<Val>, p: i64, ni: i64, al: HashMap<Val, Val>, rt: String) -> bool {
    if (p >= ni) {
        None
    } else if al_truthy(&(xav_list_fold(
        (|hit: bool, nm| -> bool {
            (if al_truthy(&(hit)) { hit } else { (xav_a64_csp_root(al, nm, 16) == rt) })
        }),
        None,
        xav_a64_csp_uses(al_at(iv, p), None)
    ))) {
        true
    } else {
        xav_a64_csp_used_in_blk_p(iv, al_wrap((p + 1)), ni, al, rt)
    }
}

/// True when `specs` contains any `(k . _)` constant edge-argument spec.
// local
fn xav_a64_csp_specs_has_k_p(specs: Vec<Val>) -> bool {
    if specs.is_none() {
        None
    } else if (pairp(head(specs)) && al_eq(head(head(specs)), sym("k"))) {
        true
    } else {
        xav_a64_csp_specs_has_k_p(tail(specs))
    }
}

/// True when `csel` operand `op` is a definite wrong operand for `specs`: a constant `(k . _)` or a non-`tag0` GC `val`
/// token that does not match any spec in `specs` (ignores imprecise join tokens and `i64`/`tag0` shrink-wrap aliases).
// local
fn xav_a64_csp_def_wrong_sel_op_p(op: Val, specs: Vec<Val>, gcs: HashMap<Val, Val>) -> bool {
    if al_truthy(&(if (pairp(op) && al_eq(head(op), sym("k"))) {
            true
        } else {
            if pairp(xav_a64_csp_tnames(op)) {
                if al_truthy(&(xav_a64_csp_gc_safe_p(op, gcs))) {
                    (!(al_truthy(&(xav_a64_csp_tag0_p(op, gcs)))))
                } else {
                    None
                }
            } else {
                None
            }
        })) {
        (!(al_truthy(&(xav_a64_csp_sel_op_ok_p(op, specs, gcs)))))
    } else {
        None
    }
}

/// True when some pure-variable `(sl (sel . specs) . _)` entry in `ch` proves `tok` = `(csel op1 op2)` has a definite
/// wrong operand (constant or non-`tag0` `val` not in `specs`).
// local
fn xav_a64_csp_chain_wrong_sel_p(sl: i64, tok: Val, ch: Vec<Val>, gcs: HashMap<Val, Val>) -> bool {
    if ch.is_none() {
        None
    } else if al_truthy(&(xav_a64_csp_pairs_wrong_sel_p(sl, tok, head(ch), gcs))) {
        true
    } else {
        xav_a64_csp_chain_wrong_sel_p(sl, tok, tail(ch), gcs)
    }
}

/// True when `pairs` has a pure-variable `(sl (sel . specs) . (w . tp))` entry (where `tp` is a heap-pointer `val` in
/// `gcs`, not `tag0`/`b1`, and `specs` has no `(k . _)`) that proves `tok` = `(csel op1 op2)` has a definite wrong operand.
// local
fn xav_a64_csp_pairs_wrong_sel_p(sl: i64, tok: Val, pairs: Vec<Val>, gcs: HashMap<Val, Val>) -> bool {
    if pairs.is_none() {
        None
    } else if (al_truthy(&(fixnump(head(head(pairs))))) &&
        (head(head(pairs)) == sl) &&
        pairp(head(tail(head(pairs)))) &&
        al_eq(head(head(tail(head(pairs)))), sym("sel")) &&
        pairp(tail(tail(head(pairs)))) &&
        al_eq(al_map_get_or(gcs, tail(tail(tail(head(pairs)))), None), true) &&
        al_truthy(&({
            let specs = tail(head(tail(head(pairs))));
            if (!al_truthy(&(xav_a64_csp_specs_has_k_p(specs)))) {
                if (!(al_truthy(&(xav_a64_csp_sel_match_p(tok, specs, gcs))))) {
                    al_or(
                        xav_a64_csp_def_wrong_sel_op_p(nth(1, tok), specs, gcs),
                        || xav_a64_csp_def_wrong_sel_op_p(nth(2, tok), specs, gcs)
                    )
                } else {
                    None
                }
            } else {
                None
            }
        }))) {
        true
    } else {
        xav_a64_csp_pairs_wrong_sel_p(sl, tok, tail(pairs), gcs)
    }
}

/// Clobber register `sl` in `r0` when `ins` is `(csel sl ...)` for a pure-variable heap-`val` `(sl (sel . specs) . (w . tp))`
/// merge edge in `ch` and pre-rename `o1[sl]` holds a `(csel ...)` with a definite wrong operand.
// local
fn xav_a64_csp_bad_sel_clob_ins(o1: Vec<Val>, r0: Vec<Val>, ins: Val, ch: Vec<Val>, gcs: HashMap<Val, Val>) -> Vec<Val> {
    if (pairp(ins) &&
        al_eq(head(ins), sym("csel")) &&
        al_truthy(&(fixnump(xav_i1(ins)))) &&
        (xav_i1(ins) >= 0) &&
        (xav_i1(ins) < 31)) {
        let sl = xav_i1(ins);
        let tok = al_at(o1, sl);
        if (pairp(tok) &&
            al_eq(head(tok), sym("csel")) &&
            al_truthy(&(xav_a64_csp_chain_wrong_sel_p(sl, tok, ch, gcs)))) {
            map_put(r0, sl, sym("clob"))
        } else {
            r0
        }
    } else {
        r0
    }
}

/// Clobber register `sl` in `r0` if predecessor `p`'s last non-branch instruction is a wrong-operand `(csel sl ...)` for
/// a pure-variable heap-`val` merge edge in `ch`.
// local
fn xav_a64_csp_bad_sel_clob(o1: Vec<Val>, r0: Vec<Val>, v: Vec<Val>, cfg: Vec<Val>, p: i64, ch: Vec<Val>, gcs: HashMap<Val, Val>) -> Vec<Val> {
    let ps = al_at(al_at(cfg, 0), p);
    let pe = al_at(al_at(cfg, 1), p);
    let k = if ((pe > ps) && al_truthy(&(xav_a64_csp_br_p(al_at(v, al_wrap((pe - 1))))))) {
        al_wrap((pe - 2))
    } else {
        al_wrap((pe - 1))
    };
    if (k >= ps) {
        xav_a64_csp_bad_sel_clob_ins(o1, r0, al_at(v, k), ch, gcs)
    } else {
        r0
    }
}

/// Propagate known constant machine words from `cm` to block parameters whose incoming edge arguments all resolve to the
/// exact same fixnum constant `K` (2 sweeps via prebuilt incoming-edge map).
// local
fn xav_a64_csp_const_phis(af: Vec<Val>, cm: HashMap<Val, Val>) -> HashMap<Val, Val> {
    let pm = xav_a64_csp_in_edges_map(al_at(af, 7), 0, al_at(af, 6), HashMap::new());
    xav_a64_csp_const_phis_sweep(af, pm, xav_a64_csp_const_phis_sweep(af, pm, cm, 0, al_at(af, 6)), 0, al_at(af, 6))
}

/// One sweep of xav-a64-csp-const-phis over blocks `[bi, nb)`.
// local
fn xav_a64_csp_const_phis_sweep(af: Vec<Val>, pm: HashMap<Val, Val>, cm: HashMap<Val, Val>, bi: i64, nb: i64) -> HashMap<Val, Val> {
    if (bi >= nb) {
        cm
    } else {
        let ps = al_at(al_at(al_at(af, 10), bi), 2);
        let ies = al_map_get_or(pm, bi, None);
        xav_a64_csp_const_phis_sweep(af, pm, (if (ps.is_none() || ies.is_none()) { cm } else { xav_a64_csp_const_blk_phis(ies, cm, ps, 0) }), al_wrap((bi + 1)), nb)
    }
}

/// Check each block parameter of `ps` at index `pi` against incoming edge-arg lists `ies`: if all non-self incoming args
/// map to the same fixnum constant `K` in `cm`, bind the parameter to `K` in `cm`.
// local
fn xav_a64_csp_const_blk_phis(ies: Vec<Val>, cm: HashMap<Val, Val>, ps: Vec<Val>, pi: i64) -> HashMap<Val, Val> {
    if ps.is_none() {
        cm
    } else {
        let pnm = head(head(ps));
        let cm1 = if cm.contains_key(pnm) {
            cm
        } else {
            {
                let kw = xav_list_fold(
                    (|acc, as_| -> Val {
                        if al_eq(acc, sym("bad")) {
                            sym("bad")
                        } else {
                            let a = (if (pairp(as_) && (pi < xav_list_len(as_))) { nth(pi, as_) } else { None });
                            let an = (if symbolp(a) { a.to_string() } else { "" });
                            let v = (if symbolp(a) { al_map_get_or(cm, an, None) } else { None });
                            if (an == pnm) {
                                acc
                            } else if (!al_truthy(&(fixnump(v)))) {
                                sym("bad")
                            } else if al_eq(acc, sym("none")) {
                                v
                            } else if (acc == v) {
                                acc
                            } else {
                                sym("bad")
                            }
                        }
                    }),
                    sym("none"),
                    ies
                );
                if al_truthy(&(fixnump(kw))) {
                    map_put(cm, pnm, kw)
                } else {
                    cm
                }
            }
        };
        xav_a64_csp_const_blk_phis(ies, cm1, tail(ps), al_wrap((pi + 1)))
    }
}

/// Exact tagged machine word of a constant AIR instruction `pi` (`(h.const (i N))` -> `N << 3`, `nil` -> `7`, `t` ->
/// `15`), or `t` for any other constant.
// local
fn xav_a64_csp_const_word(pi: Vec<Val>) -> Val {
    if ((nth(1, pi) == "h.const") && pairp(nth(2, pi))) {
        let arg = nth(0, nth(2, pi));
        if (pairp(arg) && (xav_a64_csp_head(arg) == "i") && al_truthy(&(fixnump(nth(1, arg))))) {
            al_wrap((nth(1, arg) << 3))
        } else if arg.is_none() {
            7
        } else if al_eq(arg, true) {
            15
        } else {
            true
        }
    } else {
        true
    }
}

/// True when AIR instruction `pi` produces a tag-000 word (`(l.shl _ (i k))` with `k >= 3`, or `(l.and _ (i -8))`).
// local
fn xav_a64_csp_air_tag0_p(pi: Vec<Val>) -> bool {
    let op = nth(1, pi);
    let args = nth(2, pi);
    if pairp(args) {
        if (xav_list_len(args) == 2) {
            if pairp(nth(1, args)) {
                if (xav_a64_csp_head(nth(1, args)) == "i") {
                    if al_truthy(&(fixnump(nth(1, nth(1, args))))) {
                        (
                            ((op == "l.shl") && (nth(1, nth(1, args)) >= 3)) ||
                            ((op == "l.and") && ((nth(1, nth(1, args)) & 7) == 0))
                        )
                    } else {
                        None
                    }
                } else {
                    None
                }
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

/// Propagate tag-000 (`b1`) through pure integer arithmetic and block parameters (phis whose non-self incoming args are
/// all tag-000) in `af`, `rounds` sweeps.
// local
fn xav_a64_csp_tag0_prop(af: Vec<Val>, eqv: HashMap<Val, Val>, m: HashMap<Val, Val>, rounds: i64) -> HashMap<Val, Val> {
    let pm = xav_a64_csp_in_edges_map(al_at(af, 7), 0, al_at(af, 6), HashMap::new());
    xav_a64_csp_tag0_prop_loop(af, eqv, pm, m, rounds)
}

/// Build map `target-bid -> list of incoming edge-arg lists` in O(nb + E).
// local
fn xav_a64_csp_in_edges_map(succs: Vec<Val>, u: i64, nb: i64, pm: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (u >= nb) {
        pm
    } else {
        xav_a64_csp_in_edges_map(succs, al_wrap((u + 1)), nb, xav_list_fold(
            (|m: HashMap<Val, Val>, e| -> HashMap<Val, Val> {
                map_put(m, head(e), cons(tail(e), al_map_get_or(m, head(e), None)))
            }),
            pm,
            al_at(succs, u)
        ))
    }
}

/// Sweep loop of xav-a64-csp-tag0-prop with prebuilt incoming-edge map `pm`.
// local
fn xav_a64_csp_tag0_prop_loop(af: Vec<Val>, eqv: HashMap<Val, Val>, pm: HashMap<Val, Val>, m: HashMap<Val, Val>, rounds: i64) -> HashMap<Val, Val> {
    if (rounds <= 0) {
        m
    } else {
        let m1 = xav_list_fold(
            (|acc: HashMap<Val, Val>, b| -> HashMap<Val, Val> {
                xav_list_fold(
                    (|m2: HashMap<Val, Val>, pi: Vec<Val>| -> HashMap<Val, Val> {
                        if (pairp(nth(0, pi)) &&
                            pairp(head(nth(0, pi))) &&
                            al_truthy(&(xav_a64_csp_air_tag0_op_p(pi, eqv, m2)))) {
                            map_put(m2, xav_a64_csp_root(eqv, head(head(nth(0, pi))), 16), sym("tag0"))
                        } else {
                            m2
                        }
                    }),
                    acc,
                    al_at(b, 3)
                )
            }),
            m,
            al_at(af, 1)
        );
        let m2 = xav_a64_csp_tag0_phis(af, eqv, pm, m1, 0, al_at(af, 6));
        xav_a64_csp_tag0_prop_loop(af, eqv, pm, m2, al_wrap((rounds - 1)))
    }
}

/// Mark every block parameter of blocks `[bi, nb)` in `af` whose incoming edge arguments (ignoring self-edges) are all
/// proven tag-000 under `eqv` and `m` as `b1`.
// local
fn xav_a64_csp_tag0_phis(af: Vec<Val>, eqv: HashMap<Val, Val>, pm: HashMap<Val, Val>, m: HashMap<Val, Val>, bi: i64, nb: i64) -> HashMap<Val, Val> {
    if (bi >= nb) {
        m
    } else {
        let ps = al_at(al_at(al_at(af, 10), bi), 2);
        let ies = al_map_get_or(pm, bi, None);
        xav_a64_csp_tag0_phis(af, eqv, pm, if (ps.is_none() || ies.is_none()) {
            m
        } else {
            xav_a64_csp_tag0_blk_phis(eqv, ies, m, ps, 0)
        }, al_wrap((bi + 1)), nb)
    }
}

/// Check each block parameter at index `pi` against incoming edge-arg lists `ies` and mark its canonical root as `b1`
/// when all non-self incoming args are tag-000.
// local
fn xav_a64_csp_tag0_blk_phis(eqv: HashMap<Val, Val>, ies: Vec<Val>, m: HashMap<Val, Val>, ps: Vec<Val>, pi: i64) -> HashMap<Val, Val> {
    if ps.is_none() {
        m
    } else {
        let pnm = xav_a64_csp_root(eqv, head(head(ps)), 16);
        let m1 = if al_eq(al_map_get_or(m, pnm, None), sym("tag0")) {
            m
        } else {
            {
                let ok = xav_list_fold(
                    (|acc: bool, as_| -> bool {
                        if (!al_truthy(&(acc))) {
                            None
                        } else {
                            let a = (if (pairp(as_) && (pi < xav_list_len(as_))) { nth(pi, as_) } else { None });
                            let ar = (if symbolp(a) { xav_a64_csp_root(eqv, a.to_string(), 16) } else { "" });
                            (if (symbolp(a) && (ar == pnm)) { true } else { xav_a64_csp_arg_tag0_p(a, eqv, m) })
                        }
                    }),
                    true,
                    ies
                );
                if al_truthy(&(ok)) {
                    map_put(m, pnm, sym("tag0"))
                } else {
                    m
                }
            }
        };
        xav_a64_csp_tag0_blk_phis(eqv, ies, m1, tail(ps), al_wrap((pi + 1)))
    }
}

/// True when AIR operand `a` is proven tag-000 under `eqv` and `m` (an `(i k)` multiple of 8, or a `tag0`-marked var).
// local
fn xav_a64_csp_arg_tag0_p(a: Val, eqv: HashMap<Val, Val>, m: HashMap<Val, Val>) -> bool {
    if (pairp(a) && (xav_a64_csp_head(a) == "i") && al_truthy(&(fixnump(nth(1, a))))) {
        ((nth(1, a) & 7) == 0)
    } else if symbolp(a) {
        al_eq(al_map_get_or(m, xav_a64_csp_root(eqv, a.to_string(), 16), None), sym("tag0"))
    } else {
        None
    }
}

/// True when AIR instruction `pi` produces a tag-000 word given known tag-000 map `m`.
// local
fn xav_a64_csp_air_tag0_op_p(pi: Vec<Val>, eqv: HashMap<Val, Val>, m: HashMap<Val, Val>) -> bool {
    let op = nth(1, pi);
    let args = nth(2, pi);
    if al_truthy(&(xav_a64_csp_air_tag0_p(pi))) {
        true
    } else if (!(pairp(args) && (xav_list_len(args) == 2))) {
        None
    } else if al_truthy(&(member(op, vec!["l.add", "l.sub", "l.add.ovf", "l.sub.ovf", "l.or", "l.xor"]))) {
        if al_truthy(&(xav_a64_csp_arg_tag0_p(nth(0, args), eqv, m))) {
            xav_a64_csp_arg_tag0_p(nth(1, args), eqv, m)
        } else {
            None
        }
    } else if (op == "l.mul") {
        al_or(
            xav_a64_csp_arg_tag0_p(nth(0, args), eqv, m),
            || xav_a64_csp_arg_tag0_p(nth(1, args), eqv, m)
        )
    } else {
        None
    }
}

/// If block `b` has a single AIR predecessor `p` (from `af[7]`) that has a direct edge to `bid`, return `p -> bid`'s
/// rename chain, else nil (handles a peephole hoisting an instruction from `b` ahead of `p`'s branch to `bid`).
// local
fn xav_a64_csp_pred_edge_ren(ax: Vec<Val>, b: i64, bid: i64) -> Vec<Val> {
    if (b == bid) {
        None
    } else {
        let af = al_at(ax, 0);
        let nb = al_at(af, 6);
        let ps = xav_a64_csp_air_preds(al_at(af, 7), b, 0, nb, None);
        if (pairp(ps) && tail(ps).is_none()) {
            let es = al_at(al_at(af, 7), head(ps));
            if pairp(xav_a64_csp_alist(bid, es)) {
                vec![xav_a64_csp_edges_ren(ax, es, bid)]
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// AIR predecessor block ids of `target` in `succs[i, nb)`, onto `acc`.
// local
fn xav_a64_csp_air_preds(succs: Vec<Val>, target: i64, i: i64, nb: i64, acc: Vec<Val>) -> Vec<Val> {
    if (i >= nb) {
        acc
    } else if pairp(xav_a64_csp_alist(target, al_at(succs, i))) {
        xav_a64_csp_air_preds(succs, target, al_wrap((i + 1)), nb, cons(i, acc))
    } else {
        xav_a64_csp_air_preds(succs, target, al_wrap((i + 1)), nb, acc)
    }
}

/// True when `(str-x 16 31 0)` at `j` is the backend's 6-instruction far-offset scratch-save sequence
/// `(sub-i 31 31 16); (str-x 16 31 0); (sub-i/sub-i12 16 29 ...); (str-x _ 16 0); (ldr-x 16 31 0); (add-i 31 31 16)`.
// local
fn xav_a64_csp_far_x16_save_p(v: Vec<Val>, j: i64) -> bool {
    let n = v.len();
    if (j > 0) {
        if (al_wrap((j + 4)) < n) {
            if (al_at(v, al_wrap((j - 1))) == vec![sym("sub-i"), 31, 31, 16]) {
                if (al_at(v, j) == vec![sym("str-x"), 16, 31, 0]) {
                    if al_truthy(&(member(head(al_at(v, al_wrap((j + 1)))), vec![sym("sub-i"), sym("sub-i12")]))) {
                        if (xav_i1(al_at(v, al_wrap((j + 1)))) == 16) {
                            if (xav_i2(al_at(v, al_wrap((j + 1)))) == 29) {
                                if al_truthy(&(member(
                                        head(al_at(v, al_wrap((j + 2)))),
                                        vec![
                                            sym("str-x"),
                                            sym("stur-x"),
                                            sym("str-d"),
                                            sym("stur-d"),
                                            sym("str-w"),
                                            sym("stur-w"),
                                            sym("str-b"),
                                            sym("stur-b"),
                                            sym("str-h"),
                                            sym("stur-h")
                                        ]
                                    ))) {
                                    (
                                        (xav_i2(al_at(v, al_wrap((j + 2)))) == 16) &&
                                        (
                                            (al_at(v, al_wrap((j + 3))) == vec![sym("ldr-x"), 16, 31, 0]) &&
                                            (al_at(v, al_wrap((j + 4))) == vec![sym("add-i"), 31, 31, 16])
                                        )
                                    )
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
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

/// True when `(ldr-x 16 31 0)` at `j` is the matching scratch reload of xav-a64-csp-far-x16-save-p.
// local
fn xav_a64_csp_far_x16_reload_p(v: Vec<Val>, j: i64) -> bool {
    (if (j >= 3) { xav_a64_csp_far_x16_save_p(v, al_wrap((j - 3))) } else { None })
}

/// State after a load `ins` at `j` through an unknown-offset frame base `fpu`: never propagates `fpu` to the loaded
/// word; propagates `stale` if any tracked frame slot (< 1000000) is stale, `(dp . j)` if any is pointer-bearing, else fresh.
// local
fn xav_a64_csp_step_fpu_load(st: Vec<Val>, ins: Vec<Val>, j: i64, cx: Vec<Val>) -> Vec<Val> {
    let wm = xav_a64_gpr_write_mask(ins);
    let fm_d = xav_a64_fp_dest_mask(ins);
    let ov = al_map_fold((|acc, k: i64, t1| -> Val {
        if (al_eq(acc, sym("stale")) || (k >= 1000000)) {
            acc
        } else if al_eq(t1, sym("stale")) {
            sym("stale")
        } else if al_truthy(&(xav_a64_csp_ptr_src_p(t1, al_at(cx, 2), al_at(cx, 6)))) {
            sym("dp")
        } else {
            acc
        }
    }), None, al_at(st, 64));
    if al_eq(ov, sym("stale")) {
        xav_a64_csp_fresh_loop(
            xav_a64_csp_fresh_loop(st, wm, 0, 31, 0, sym("stale")),
            fm_d,
            0,
            32,
            32,
            sym("stale")
        )
    } else {
        xav_a64_csp_write_fresh(st, wm, fm_d, j, 0, al_eq(ov, sym("dp")))
    }
}

/// `'clob` or `'stale` if any 8-byte TC extra-argument word overlapping `[lo, hi)` holds it, else nil.
// local
fn xav_a64_csp_tc_ov_tok(fm: HashMap<Val, Val>, lo: i64, hi: i64, def: Val) -> Val {
    if (lo >= hi) {
        None
    } else {
        let k = xav_a64_csp_tc_key((lo & -8));
        let t1 = (if (k >= 0) { al_map_get_or(fm, k, def) } else { None });
        let rest = xav_a64_csp_tc_ov_tok(fm, al_wrap(((lo & -8) + 8)), hi, def);
        if (al_eq(t1, sym("clob")) || al_eq(rest, sym("clob"))) {
            sym("clob")
        } else if (al_eq(t1, sym("stale")) || al_eq(rest, sym("stale"))) {
            sym("stale")
        } else {
            None
        }
    }
}

/// State after a load `ins` at `j` from the thread-context extra-argument area `[x28 + 512 .. 8704)`: reads tracked TC
/// words or the post-call TC default at key 1000000 (`stale` / `clob` after a call, `unk` before).
// local
fn xav_a64_csp_step_tc_load(st: Vec<Val>, ins: Vec<Val>, j: i64, lo: i64, hi: i64) -> Vec<Val> {
    let op = head(ins);
    let fm = al_at(st, 64);
    let def = al_map_get_or(fm, 1000000, sym("unk"));
    let k = xav_a64_csp_tc_key(lo);
    if (al_truthy(&(member(op, vec![sym("ldr-x"), sym("ldur-x"), sym("ldar-x"), sym("ldaxr-x")]))) &&
        (k >= 0)) {
        xav_a64_csp_gset(st, xav_i1(ins), al_map_get_or(fm, k, def))
    } else if (al_truthy(&(member(op, vec![sym("ldr-d"), sym("ldur-d")]))) && (k >= 0)) {
        map_put(st, al_wrap((32 + xav_i1(ins))), al_map_get_or(fm, k, def))
    } else if (al_eq(op, sym("ldp-off")) && (k >= 0)) {
        xav_a64_csp_gset(
            xav_a64_csp_gset(st, xav_i1(ins), al_map_get_or(fm, k, def)),
            xav_i2(ins),
            al_map_get_or(fm, al_wrap((k + 8)), def)
        )
    } else if (al_eq(op, sym("ldp-d-off")) && (k >= 0)) {
        map_put(map_put(st, al_wrap((32 + xav_i1(ins))), al_map_get_or(fm, k, def)), al_wrap((32 + xav_i2(ins))), al_map_get_or(fm, al_wrap((k + 8)), def))
    } else {
        let wm = xav_a64_gpr_write_mask(ins);
        let fm_d = xav_a64_fp_dest_mask(ins);
        let ov = xav_a64_csp_tc_ov_tok(fm, lo, hi, def);
        if al_truthy(&(member(ov, vec![sym("clob"), sym("stale")]))) {
            xav_a64_csp_fresh_loop(xav_a64_csp_fresh_loop(st, wm, 0, 31, 0, ov), fm_d, 0, 32, 32, ov)
        } else {
            xav_a64_csp_write_fresh(st, wm, fm_d, j, 0, None)
        }
    }
}

/// True for a thread-context address token `(tc . OFF)` or `tcu`.
// local
fn xav_a64_csp_tc_tok_p(x: Val) -> bool {
    (al_eq(x, sym("tcu")) || (pairp(x) && al_eq(head(x), sym("tc"))))
}

/// True when a GPR of mask `m` (from `r`) holds a thread-context address token.
// local
fn xav_a64_csp_mask_tc_p(st: Vec<Val>, m: i64, r: i64) -> bool {
    if (r >= 31) {
        None
    } else if ((!((m & xav_bit(r)) == 0)) && al_truthy(&(xav_a64_csp_tc_tok_p(al_at(st, r))))) {
        true
    } else {
        xav_a64_csp_mask_tc_p(st, m, al_wrap((r + 1)))
    }
}

/// True when register `r` (`sp-p`: 31 is sp, else xzr) or its token in `st` is a frame, stack, or TC address.
// local
fn xav_a64_csp_addr_reg_p(st: Vec<Val>, r: Val, sp_p: bool) -> bool {
    if al_truthy(&(fixnump(r))) {
        if (r == 29) {
            true
        } else {
            if (r == 28) {
                true
            } else {
                al_or(
                    (if al_truthy(&(sp_p)) { (r == 31) } else { None }),
                    || {
                        let t1 = xav_a64_csp_gtok(st, r, sp_p);
                        al_or(xav_a64_csp_frame_tok_p(t1), || xav_a64_csp_tc_tok_p(t1))
                    }
                )
            }
        }
    } else {
        None
    }
}

/// Diagnostic when a register-offset (`ldr-r*`/`str-r*`) or atomic store (`stlr-*`/`stlxr-*`/LSE) instruction uses a
/// frame, stack, or thread-context address register, or nil.
// local
fn xav_a64_csp_dyn_addr_err(st: Vec<Val>, ins: Vec<Val>, j: i64) -> Option<String> {
    let di = xav_a64_dyn_index(ins);
    let dsb = xav_a64_dyn_store_base(ins);
    if ((di >= 0) &&
        (al_truthy(&(xav_a64_csp_addr_reg_p(st, xav_i2(ins), true))) ||
            al_truthy(&(xav_a64_csp_addr_reg_p(st, di, None))))) {
        concat("@", j.to_string(), ": register-offset memory access through frame/stack/TC")
    } else if ((dsb >= 0) && (di < 0) && al_truthy(&(xav_a64_csp_addr_reg_p(st, dsb, true)))) {
        concat("@", j.to_string(), ": atomic store through frame/stack/TC")
    } else {
        None
    }
}

/// Drop tracked TC extra-argument keys in `[512, 8704)` whose 8-byte word overlaps `[lo, hi)`.
// local
fn xav_a64_csp_tc_drop_ov(fm: HashMap<Val, Val>, lo: i64, hi: i64) -> HashMap<Val, Val> {
    if (lo >= hi) {
        fm
    } else {
        let k = xav_a64_csp_tc_key((lo & -8));
        xav_a64_csp_tc_drop_ov((if ((k >= 0) && fm.contains_key(k)) { map_del(fm, k) } else { fm }), al_wrap(((lo & -8) + 8)), hi)
    }
}

/// State after a store `ins` to the thread-context extra-argument area `[x28 + lo .. hi)` overlapping `[512, 8704)`:
/// tracks 8-byte X/D words (single and pair) and drops overlapped TC keys on partial or other stores.
// local
fn xav_a64_csp_step_tc_store(st: Vec<Val>, ins: Vec<Val>, lo: i64, hi: i64) -> Vec<Val> {
    let op = head(ins);
    let fm = al_at(st, 64);
    let k = xav_a64_csp_tc_key(lo);
    let k2 = xav_a64_csp_tc_key(al_wrap((lo + 8)));
    map_put(st, 64, (if (al_truthy(&(member(op, vec![sym("str-x"), sym("stur-x")]))) && (k >= 0)) { map_put(fm, k, xav_a64_csp_gtok(st, xav_i1(ins), None)) } else { (if (al_truthy(&(member(op, vec![sym("str-d"), sym("stur-d")]))) && (k >= 0)) { map_put(fm, k, al_at(st, al_wrap((32 + xav_i1(ins))))) } else { (if (al_eq(op, sym("stp-off")) && (k >= 0)) { {
        let m1 = map_put(fm, k, xav_a64_csp_gtok(st, xav_i1(ins), None));
        if (k2 >= 0) {
            map_put(m1, k2, xav_a64_csp_gtok(st, xav_i2(ins), None))
        } else {
            m1
        }
    } } else { (if (al_eq(op, sym("stp-d-off")) && (k >= 0)) { {
        let m1 = map_put(fm, k, al_at(st, al_wrap((32 + xav_i1(ins)))));
        if (k2 >= 0) {
            map_put(m1, k2, al_at(st, al_wrap((32 + xav_i2(ins)))))
        } else {
            m1
        }
    } } else { xav_a64_csp_tc_drop_ov(fm, lo, hi) }) }) }) }))
}

/// State after a load `ins` at `j` through an unknown-offset TC base `tcu`: propagates `clob`/`stale` if the post-call
/// TC default or any tracked TC word (`>= 1000000`) holds it, else fresh.
// local
fn xav_a64_csp_step_tcu_load(st: Vec<Val>, ins: Vec<Val>, j: i64) -> Vec<Val> {
    let wm = xav_a64_gpr_write_mask(ins);
    let fm_d = xav_a64_fp_dest_mask(ins);
    let ov = al_map_fold((|acc, k: i64, t1| -> Val {
        if (al_eq(acc, sym("clob")) || (k < 1000000)) {
            acc
        } else if al_eq(t1, sym("clob")) {
            sym("clob")
        } else if al_eq(t1, sym("stale")) {
            sym("stale")
        } else {
            acc
        }
    }), None, al_at(st, 64));
    if al_truthy(&(member(ov, vec![sym("clob"), sym("stale")]))) {
        xav_a64_csp_fresh_loop(xav_a64_csp_fresh_loop(st, wm, 0, 31, 0, ov), fm_d, 0, 32, 32, ov)
    } else {
        xav_a64_csp_write_fresh(st, wm, fm_d, j, 0, None)
    }
}

/// Memory and generic instructions of xav-a64-csp-step-raw: frame stores and loads through a frame address base, the
/// 8-byte words of the thread-context extra-argument area (`[x28 + 512 ..]`, kept in the frame map under
/// xav-a64-csp-tc-key until a call), register-offset and unknown-base frame/TC accesses, any other write fresh.
// local
fn xav_a64_csp_step_mem(st: Vec<Val>, ins: Vec<Val>, j: i64, cx: Vec<Val>) -> Vec<Val> {
    let ss = xav_a64_csp_store_span(ins);
    let ls = (if pairp(ss) { None } else { xav_a64_csp_load_span(ins) });
    let bt = (if pairp(ss) { xav_a64_csp_gtok(st, head(ss), true) } else { (if pairp(ls) { xav_a64_csp_gtok(st, head(ls), true) } else { None }) });
    let fo = (if (pairp(bt) && al_eq(head(bt), sym("f"))) { tail(bt) } else { None });
    let tco = (if (pairp(bt) && al_eq(head(bt), sym("tc"))) { tail(bt) } else { (if ((pairp(ss) && (head(ss) == 28)) || (pairp(ls) && (head(ls) == 28))) { 0 } else { None }) });
    let di = xav_a64_dyn_index(ins);
    if ((di >= 0) &&
        (al_truthy(&(xav_a64_csp_addr_reg_p(st, xav_i2(ins), true))) ||
            al_truthy(&(xav_a64_csp_addr_reg_p(st, di, None))))) {
        xav_a64_csp_fresh_loop(
            xav_a64_csp_fresh_loop(st, xav_a64_gpr_write_mask(ins), 0, 31, 0, sym("stale")),
            xav_a64_fp_dest_mask(ins),
            0,
            32,
            32,
            sym("stale")
        )
    } else if (pairp(ss) && al_truthy(&(fixnump(fo)))) {
        xav_a64_csp_step_store(st, ins, j, fo, cx)
    } else if (pairp(ss) &&
        al_truthy(&(fixnump(tco))) &&
        (al_wrap((tco + head(tail(ss)))) < 8704) &&
        (al_wrap((tco + tail(tail(ss)))) > 512)) {
        xav_a64_csp_step_tc_store(st, ins, al_wrap((tco + head(tail(ss)))), al_wrap((tco + tail(tail(ss)))))
    } else if (pairp(ls) &&
        al_truthy(&(fixnump(tco))) &&
        (al_wrap((tco + head(tail(ls)))) < 8704) &&
        (al_wrap((tco + al_wrap((head(tail(ls)) + tail(tail(ls)))))) > 512)) {
        xav_a64_csp_step_tc_load(st, ins, j, al_wrap((tco + head(tail(ls)))), al_wrap((tco + al_wrap((head(tail(ls)) + tail(tail(ls)))))))
    } else if pairp(ss) {
        if (al_eq(bt, sym("fpu")) && (!(ins == vec![sym("str-x"), 16, 31, 0]))) {
            map_put(st, 64, HashMap::new())
        } else {
            st
        }
    } else if (pairp(ls) && al_truthy(&(fixnump(fo)))) {
        xav_a64_csp_step_load(st, ins, j, fo, cx)
    } else if (pairp(ls) && al_eq(bt, sym("fpu"))) {
        xav_a64_csp_step_fpu_load(st, ins, j, cx)
    } else if (pairp(ls) && al_eq(bt, sym("tcu"))) {
        xav_a64_csp_step_tcu_load(st, ins, j)
    } else if al_truthy(&(xav_a64_csp_clo_env_load_p(st, ins))) {
        xav_a64_csp_gset(st, xav_i1(ins), sym("gcok"))
    } else {
        let src = xav_a64_gpr_val_read_mask(ins);
        let fsrc = xav_a64_fp_src_mask(ins);
        xav_a64_csp_write_fresh(
            st,
            xav_a64_gpr_write_mask(ins),
            xav_a64_fp_dest_mask(ins),
            j,
            (if pairp(ls) { 0 } else { src }),
            if (!al_truthy(&(xav_a64_csp_non_ptr_op_p(ins)))) {
                al_or(
                    xav_a64_csp_mask_ptr_p(st, src, 0, al_at(cx, 2), al_at(cx, 6)),
                    || xav_a64_csp_fp_mask_ptr_p(st, fsrc, 0, al_at(cx, 2), al_at(cx, 6))
                )
            } else {
                None
            }
        )
    }
}

/// State after `stp-pre rt1 rt2 base imm`: canonical frame prologue `(stp-pre 29 30 31 -2)` resets the frame map,
/// keeping TC words; any other `stp-pre` computes `new-base = tadd(base, imm*8)`, records the stored pair into the
/// frame map (for `(f . o)`), drops the frame map on `fpu`, or tracks TC extra-arg words for `(tc . o)` / `x28`, then
/// writes `new-base` back into `base`.
// local
fn xav_a64_csp_step_stp_pre(st: Vec<Val>, ins: Vec<Val>) -> Vec<Val> {
    if (ins == vec![sym("stp-pre"), 29, 30, 31, -2]) {
        map_put(map_put(map_put(st, 31, sym("unk")), 64, xav_a64_csp_tc_words(al_at(st, 64))), 65, sym("undef"))
    } else {
        let base = xav_i3(ins);
        let off = al_wrap((8 * xav_i4(ins)));
        let nb = xav_a64_csp_tadd(xav_a64_csp_gtok(st, base, true), off, sym("unk"));
        let t1 = xav_a64_csp_gtok(st, xav_i1(ins), None);
        let t2 = xav_a64_csp_gtok(st, xav_i2(ins), None);
        let tco = (if (pairp(nb) && al_eq(head(nb), sym("tc"))) { tail(nb) } else { (if (base == 28) { off } else { None }) });
        let s1 = (if (pairp(nb) && al_eq(head(nb), sym("f"))) { {
            let lo = tail(nb);
            map_put(st, 64, xav_a64_csp_fm_store(
                al_at(st, 64),
                lo,
                al_wrap((lo + 16)),
                vec![cons(lo, t1), cons(al_wrap((lo + 8)), t2)]
            ))
        } } else { (if al_eq(nb, sym("fpu")) { map_put(st, 64, HashMap::new()) } else { (if (al_truthy(&(fixnump(tco))) && (tco < 8704) && (al_wrap((tco + 16)) > 512)) { {
            let fm = al_at(st, 64);
            let k1 = xav_a64_csp_tc_key(tco);
            let k2 = xav_a64_csp_tc_key(al_wrap((tco + 8)));
            let m1 = (if (k1 >= 0) { map_put(fm, k1, t1) } else { fm });
            map_put(st, 64, (if (k2 >= 0) { map_put(m1, k2, t2) } else { m1 }))
        } } else { st }) }) });
        if (base == 31) {
            map_put(s1, 31, nb)
        } else if (al_truthy(&(fixnump(base))) && (base >= 0) && (base < 31)) {
            xav_a64_csp_gset(s1, base, nb)
        } else {
            s1
        }
    }
}

/// State after `ldp-post rt1 rt2 base imm`: canonical epilogue `(ldp-post 29 30 31 2)` resets the frame map, keeping TC
/// words; any other `ldp-post` reads `base` before writeback, loads `rt1`/`rt2` from the tracked frame/TC words (or via
/// `fpu`/`tcu` load semantics so post-safepoint pops propagate `stale`/`clob`), and writes `tadd(base, imm*8)` to `base`.
// local
fn xav_a64_csp_step_ldp_post(st: Vec<Val>, ins: Vec<Val>, j: i64, cx: Vec<Val>) -> Vec<Val> {
    if (ins == vec![sym("ldp-post"), 29, 30, 31, 2]) {
        map_put(map_put(map_put(map_put(map_put(st, 29, cons(sym("f"), 0)), 30, cons(sym("i"), j)), 31, sym("unk")), 64, xav_a64_csp_tc_words(al_at(st, 64))), 65, sym("unk"))
    } else {
        let base = xav_i3(ins);
        let off = al_wrap((8 * xav_i4(ins)));
        let b = xav_a64_csp_gtok(st, base, true);
        let nb = xav_a64_csp_tadd(b, off, sym("unk"));
        let r1 = xav_i1(ins);
        let r2 = xav_i2(ins);
        let tco = (if (pairp(b) && al_eq(head(b), sym("tc"))) { tail(b) } else { (if (base == 28) { 0 } else { None }) });
        let s1 = (if (pairp(b) && al_eq(head(b), sym("f"))) { {
            let w = tail(b);
            let fm = al_at(st, 64);
            let def = al_at(st, 65);
            xav_a64_csp_gset(
                xav_a64_csp_gset(st, r1, al_map_get_or(fm, w, def)),
                r2,
                al_map_get_or(fm, al_wrap((w + 8)), def)
            )
        } } else { (if al_eq(b, sym("fpu")) { xav_a64_csp_step_fpu_load(st, ins, j, cx) } else { (if (al_truthy(&(fixnump(tco))) && (tco < 8704) && (al_wrap((tco + 16)) > 512)) { {
            let fm = al_at(st, 64);
            let def = al_map_get_or(fm, 1000000, sym("unk"));
            let k1 = xav_a64_csp_tc_key(tco);
            let k2 = xav_a64_csp_tc_key(al_wrap((tco + 8)));
            xav_a64_csp_gset(
                xav_a64_csp_gset(st, r1, (if (k1 >= 0) { al_map_get_or(fm, k1, def) } else { cons(sym("i"), j) })),
                r2,
                (if (k2 >= 0) { al_map_get_or(fm, k2, def) } else { cons(sym("i"), j) })
            )
        } } else { (if al_eq(b, sym("tcu")) { xav_a64_csp_step_tcu_load(st, ins, j) } else { (if (base == 31) { xav_a64_csp_step_fpu_load(st, ins, j, cx) } else { xav_a64_csp_write_fresh(st, xav_a64_gpr_write_mask(ins), 0, j, 0, None) }) }) }) }) });
        if (base == 31) {
            map_put(s1, 31, nb)
        } else if (al_truthy(&(fixnump(base))) && (base >= 0) && (base < 31)) {
            xav_a64_csp_gset(s1, base, nb)
        } else {
            s1
        }
    }
}

/// Diagnostic for non-canonical `stp-pre` / `ldp-post` through an unknown-offset frame (`fpu`) or TC (`tcu`) base, or
/// a non-canonical `ldp-post` reading an uninitialized frame slot below `x29`, or nil.
// local
fn xav_a64_csp_pp_err(st: Vec<Val>, ins: Vec<Val>, j: i64, nn: i64) -> Option<String> {
    let op = head(ins);
    if (al_eq(op, sym("stp-pre")) && (!(ins == vec![sym("stp-pre"), 29, 30, 31, -2]))) {
        let nb = xav_a64_csp_tadd(xav_a64_csp_gtok(st, xav_i3(ins), true), al_wrap((8 * xav_i4(ins))), sym("unk"));
        if al_eq(nb, sym("fpu")) {
            concat("@", j.to_string(), ": store through an x29-derived register of unknown offset")
        } else if al_eq(nb, sym("tcu")) {
            concat("@", j.to_string(), ": store through a thread-context register of unknown offset")
        } else {
            None
        }
    } else if (al_eq(op, sym("ldp-post")) && (!(ins == vec![sym("ldp-post"), 29, 30, 31, 2]))) {
        let b = xav_a64_csp_gtok(st, xav_i3(ins), true);
        if (al_eq(b, sym("fpu")) && (!(ins == vec![sym("ldp-post"), 9, 30, 31, 2]))) {
            concat("@", j.to_string(), ": load through an x29-derived register of unknown offset")
        } else if al_eq(b, sym("tcu")) {
            concat("@", j.to_string(), ": load through a thread-context register of unknown offset")
        } else if (pairp(b) &&
            al_eq(head(b), sym("f")) &&
            (tail(b) < 0) &&
            (al_eq(al_map_get_or(al_at(st, 64), tail(b), al_at(st, 65)), sym("undef")) ||
                ((al_wrap((tail(b) + 8)) < 0) &&
                    al_eq(al_map_get_or(al_at(st, 64), al_wrap((tail(b) + 8)), al_at(st, 65)), sym("undef"))))) {
            concat("@", j.to_string(), ": load of ", (if al_truthy(&(xav_a64_csp_in_fp_p(tail(b), nn))) { "a GC" } else { "a raw" }), " frame slot [x29 - ", (al_wrap((0 - tail(b)))).to_string(), "] that no store on some path to it writes")
        } else {
            None
        }
    } else {
        None
    }
}

/// Scan `imap[i+1..min(n,i+6))` for `(movz 1 K 0) ... (bl "rt_alloc_clo")` with no intervening write to `x0`/`x1`;
/// returns exact closure arity `K >= 0`, or `-1` (wildcard) if the allocation arity is not statically known.
pub fn xav_a64_sa_alloc_clo_arity(imap: Vec<Val>, i: i64, n: i64, ar: i64) -> i64 {
    if (i >= n) {
        -1
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        if (al_eq(op, sym("bl")) && (xav_i1(ins) == "rt_alloc_clo")) {
            ar
        } else if (al_eq(op, sym("movz")) &&
            (xav_i1(ins) == 1) &&
            (xav_i3(ins) == 0) &&
            al_truthy(&(fixnump(xav_i2(ins))))) {
            xav_a64_sa_alloc_clo_arity(imap, al_wrap((i + 1)), n, xav_i2(ins))
        } else if (al_eq(op, sym("bl")) ||
            al_eq(op, sym("blr")) ||
            al_eq(op, sym("b")) ||
            al_eq(op, sym("bcond")) ||
            al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("ret")) ||
            (!((xav_a64_gpr_write_mask(ins) & 3) == 0))) {
            -1
        } else {
            xav_a64_sa_alloc_clo_arity(imap, al_wrap((i + 1)), n, ar)
        }
    }
}

/// Scan backward up to 16 instructions before an indirect call (`blr`, closure tail `br`, or closure `rt_tail_guard`)
/// for the compiler's arity guard `(ldur-x 17 _ 12) (cmp-i 17 K) (bcond "ne" _)` (stopping on any label or call);
/// returns exact arity `K >= 0`, or `-1` (unknown -> full `clo-stin` union).
pub fn xav_a64_sa_ind_call_arity(imap: Vec<Val>, j: i64, lim: i64) -> i64 {
    if (j < al_wrap((lim + 2))) {
        -1
    } else {
        let ins = al_at(imap, j);
        if (al_eq(head(ins), sym("bcond")) && (xav_i1(ins) == "ne")) {
            let p1 = al_at(imap, al_wrap((j - 1)));
            let p2 = al_at(imap, al_wrap((j - 2)));
            if (al_eq(head(p1), sym("cmp-i")) &&
                (xav_i1(p1) == 17) &&
                al_truthy(&(fixnump(xav_i2(p1)))) &&
                (xav_i2(p1) >= 0) &&
                al_eq(head(p2), sym("ldur-x")) &&
                (xav_i1(p2) == 17) &&
                (xav_i3(p2) == 12)) {
                xav_i2(p1)
            } else {
                xav_a64_sa_ind_call_arity(imap, al_wrap((j - 1)), lim)
            }
        } else if (al_eq(head(ins), sym("lbl")) || al_eq(head(ins), sym("bl")) || al_eq(head(ins), sym("blr"))) {
            -1
        } else {
            xav_a64_sa_ind_call_arity(imap, al_wrap((j - 1)), lim)
        }
    }
}

/// Return the effective `clo-stin` mask for an indirect call of proven arity `ar` (`>= 0`: exact arity `ar` plus wildcard
/// `-1` closures; `< 0`: fail-closed union `clo-stin` across all arities).
pub fn xav_a64_sa_cstin_for(clo_stin: i64, clo_astin: XaiIntIntMap, ar: i64) -> i64 {
    if (ar < 0) {
        clo_stin
    } else {
        (al_map_get_or(clo_astin, ar, 0) | al_map_get_or(clo_astin, -1, 0))
    }
}

/// Merge closure arity `ar` into `ataken[fn]` (`-1` on conflict / wildcard).
pub fn xav_a64_sa_ataken_put(ataken: HashMap<Val, Val>, fn_: String, ar: i64) -> HashMap<Val, Val> {
    if (!ataken.contains_key(fn_)) {
        map_put(ataken, fn_, ar)
    } else if (ataken.get(fn_) == ar) {
        ataken
    } else {
        map_put(ataken, fn_, -1)
    }
}

/// Return 2 if block `b` traps (`brk` / `rt_err_*` / `rt_b_error`), 1 if it returns constant `7` (`nil`), else 0.
// local
fn xav_a64_sa_blk_ret7_kind(imap: Vec<Val>, i: i64, e: i64, has7: bool) -> i64 {
    if (i >= e) {
        0
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        if al_eq(op, sym("ret")) {
            if al_truthy(&(has7)) {
                1
            } else {
                0
            }
        } else if (al_eq(op, sym("brk")) ||
            (al_eq(op, sym("bl")) && stringp(xav_i1(ins)) && al_truthy(&(xav_a64_trap_lbl_p(xav_i1(ins)))))) {
            2
        } else if (al_eq(op, sym("movz")) && (xav_i1(ins) == 0) && (xav_i2(ins) == 7) && (xav_i3(ins) == 0)) {
            xav_a64_sa_blk_ret7_kind(imap, al_wrap((i + 1)), e, true)
        } else if (al_eq(op, sym("bl")) ||
            al_eq(op, sym("blr")) ||
            al_eq(op, sym("b")) ||
            al_eq(op, sym("bcond")) ||
            al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz"))) {
            0
        } else {
            xav_a64_sa_blk_ret7_kind(imap, al_wrap((i + 1)), e, (if ((xav_a64_gpr_write_mask(ins) & 1) == 0) { has7 } else { None }))
        }
    }
}

/// Scan `imap[j..lim]` backward for `(movz sr lo 0)` / `(movz sr lo 0) + (movk sr hi 1)` defining register `sr` with no
/// intervening write to `sr` or call; returns the exact 48-bit constant or `-281474976710657`.
pub fn xav_a64_sa_find_k48(imap: Vec<Val>, j: i64, lim: i64, sr: i64) -> i64 {
    if (j < lim) {
        -281474976710657
    } else {
        let ins = al_at(imap, j);
        let op = head(ins);
        if (al_eq(op, sym("movz")) && (xav_i1(ins) == sr) && (xav_i3(ins) <= 2)) {
            al_wrap((xav_i2(ins) << (al_wrap((xav_i3(ins) * 16)) & 63)))
        } else if (al_eq(op, sym("movk")) && (xav_i1(ins) == sr) && (xav_i3(ins) <= 2) && (j > lim)) {
            let p = al_at(imap, al_wrap((j - 1)));
            if (al_eq(head(p), sym("movz")) && (xav_i1(p) == sr) && (xav_i3(p) <= 2)) {
                let lo = al_wrap((xav_i2(p) << (al_wrap((xav_i3(p) * 16)) & 63)));
                let hw = xav_i3(ins);
                ((lo & (al_wrap((65535 << (al_wrap((hw * 16)) & 63))) ^ 281474976710655)) | al_wrap((xav_i2(ins) << (al_wrap((hw * 16)) & 63))))
            } else {
                -281474976710657
            }
        } else if (al_eq(op, sym("lbl")) ||
            al_eq(op, sym("bl")) ||
            al_eq(op, sym("blr")) ||
            (!((xav_a64_gpr_write_mask(ins) & xav_a64_reg_bit(sr, None)) == 0))) {
            -281474976710657
        } else {
            xav_a64_sa_find_k48(imap, al_wrap((j - 1)), lim, sr)
        }
    }
}

/// Return 2 if block `b` traps on `(x0 & 7) != 5`, 1 if it returns `7` (`nil`), else 0.
// local
fn xav_a64_sa_t5_pred_blk_kind(imap: Vec<Val>, bmap: Vec<Val>, l2b: HashMap<Val, Val>, b: i64) -> i64 {
    let br = al_at(bmap, b);
    let s = head(br);
    let e = tail(br);
    let i0 = al_wrap((e - 1));
    if (i0 < al_wrap((s + 2))) {
        0
    } else {
        let b0 = al_at(imap, i0);
        let p1 = al_at(imap, al_wrap((i0 - 1)));
        let p2 = al_at(imap, al_wrap((i0 - 2)));
        if (al_eq(head(b0), sym("bcond")) &&
            (xav_i1(b0) == "ne") &&
            al_eq(head(p1), sym("cmp-i")) &&
            (xav_i2(p1) == 5) &&
            al_eq(head(p2), sym("and-bm")) &&
            (xav_i1(p2) == xav_i1(p1)) &&
            (xav_i2(p2) == 0) &&
            (xav_i3(p2) == 0) &&
            (xav_i4(p2) == 2) &&
            al_truthy(&(xav_a64_sa_no_x0_wr_p(imap, s, al_wrap((i0 - 2)))))) {
            let k = xav_lbl_key(xav_i2(b0));
            if l2b.contains_key(k) {
                let nbr = al_at(bmap, l2b.get(k));
                xav_a64_sa_blk_ret7_kind(imap, head(nbr), tail(nbr), None)
            } else {
                0
            }
        } else {
            0
        }
    }
}

/// Return 2 if `cfg` unconditionally traps when `(x0 & 7) != 5`, 1 if it returns `7` (`nil`), else 0.
pub fn xav_a64_sa_t5_pred_kind(cfg: Vec<Val>) -> i64 {
    if ((!pairp(cfg)) || (nth(2, cfg) < 2)) {
        0
    } else {
        let imap = nth(0, cfg);
        let bmap = nth(1, cfg);
        let l2b = nth(3, cfg);
        let k0 = xav_a64_sa_t5_pred_blk_kind(imap, bmap, l2b, 0);
        if (!(k0 == 0)) {
            k0
        } else {
            let br0 = al_at(bmap, 0);
            let e0 = tail(br0);
            let l0 = al_at(imap, al_wrap((e0 - 1)));
            if ((nth(2, cfg) >= 3) &&
                al_eq(head(l0), sym("bcond")) &&
                (xav_i2(l0) == "rt_sb_stack_err") &&
                al_truthy(&(xav_a64_sa_no_x0_wr_p(imap, head(br0), e0)))) {
                xav_a64_sa_t5_pred_blk_kind(imap, bmap, l2b, 1)
            } else {
                0
            }
        }
    }
}

/// True when `imap[i..e)` contains no write to `x0` and no call.
// local
fn xav_a64_sa_no_x0_wr_p(imap: Vec<Val>, i: i64, e: i64) -> bool {
    if (i >= e) {
        true
    } else {
        let ins = al_at(imap, i);
        if (al_eq(head(ins), sym("bl")) ||
            al_eq(head(ins), sym("blr")) ||
            (!((xav_a64_gpr_write_mask(ins) & 1) == 0))) {
            None
        } else {
            xav_a64_sa_no_x0_wr_p(imap, al_wrap((i + 1)), e)
        }
    }
}

/// Scan `imap[j..lim]` backward before `(bl pred)` to find the register `r` copied into `x0` (`mov-rr 0 r`) or from
/// `x0` (`mov-rr r 0`) with no intervening write to `x0` or `r`, or `-1`.
pub fn xav_a64_t5_pred_arg_reg(imap: Vec<Val>, j: i64, lim: i64, wr_m: i64) -> i64 {
    if (j < lim) {
        -1
    } else {
        let ins = al_at(imap, j);
        let op = head(ins);
        if (al_eq(op, sym("mov-rr")) &&
            (xav_i1(ins) == 0) &&
            al_truthy(&(fixnump(xav_i2(ins)))) &&
            (xav_i2(ins) >= 0) &&
            (xav_i2(ins) < 30) &&
            ((wr_m & xav_bit(xav_i2(ins))) == 0)) {
            xav_i2(ins)
        } else if (al_eq(op, sym("mov-rr")) &&
            (xav_i2(ins) == 0) &&
            al_truthy(&(fixnump(xav_i1(ins)))) &&
            (xav_i1(ins) >= 0) &&
            (xav_i1(ins) < 30) &&
            ((wr_m & xav_bit(xav_i1(ins))) == 0)) {
            xav_i1(ins)
        } else if (al_eq(op, sym("bl")) || al_eq(op, sym("blr")) || (!((xav_a64_gpr_write_mask(ins) & 1) == 0))) {
            -1
        } else {
            xav_a64_t5_pred_arg_reg(imap, al_wrap((j - 1)), lim, (wr_m | (xav_a64_gpr_write_mask(ins) & 1073741823)))
        }
    }
}

/// True when a stack load `ins` overlaps a stack word carrying `hi`-only static taint (`eslots` bit 16).
pub fn xav_a64_load_reads_hi_p(ins: Vec<Val>, st: Vec<Val>) -> bool {
    let op = head(ins);
    let w = xav_a64_load_width(op);
    if ((w == 0) || ((al_at(st, 23)).len() == 0) || (xav_a64_dyn_index(ins) >= 0)) {
        None
    } else {
        let b = if (al_eq(op, sym("ldp-off")) ||
                al_eq(op, sym("ldp-post")) ||
                al_eq(op, sym("ldp-d-off")) ||
                al_eq(op, sym("ldp-q-off"))) {
            xav_i3(ins)
        } else {
            xav_i2(ins)
        };
        let (is_stk, boff) = xav_a64_stk_base_off(b, st);
        if al_truthy(&(is_stk)) {
            {
                let lo = al_wrap((boff + xav_a64_load_off(ins)));
                xav_a64_word_bit_overlap_p(al_at(st, 23), lo, al_wrap((lo + w)), 16)
            }
        } else {
            None
        }
    }
}

/// Fold the keys of word map `src` (one of `a`/`b`) into `acc` at a CFG join: a bit in `and-m` holds only when it holds
/// on both edges (a missing key reads 0), every other bit when it holds on either edge; zero values are dropped. Each
/// key's result depends on that key alone, so the unordered zero-allocation map-fold replaces a sorted key list.
pub fn xav_a64_word_merge(src: XaiIntIntMap, a: XaiIntIntMap, b: XaiIntIntMap, and_m: i64, acc: XaiIntIntMap) -> XaiIntIntMap {
    al_map_fold((|m: XaiIntIntMap, k: i64, _v| -> XaiIntIntMap {
        let va = al_map_get_or(a, k, 0);
        let vb = al_map_get_or(b, k, 0);
        let v = (((va & vb) & and_m) | ((va | vb) & (and_m ^ 31)));
        if (v == 0) {
            if m.contains_key(k) {
                map_del(m, k)
            } else {
                m
            }
        } else if (al_map_get_or(m, k, -1) == v) {
            m
        } else {
            map_put(m, k, v)
        }
    }), acc, src)
}

/// Merge closure provenance at a CFG join: eligible registers and eligible stack words must hold on both edges, while a
/// forged or static-address-tainted word on either edge stays so.
pub fn xav_a64_elig_merge(a: Vec<Val>, b: Vec<Val>) -> (i64, XaiIntIntMap, XaiIntIntMap) {
    let ea = al_at(a, 23);
    let eb = al_at(b, 23);
    let ta = al_at(a, 24);
    let tb = al_at(b, 24);
    ((al_at(a, 22) & al_at(b, 22)), if al_eq(ea, eb) {
        ea
    } else {
        xav_a64_word_merge(eb, ea, eb, 1, xav_a64_word_merge(ea, ea, eb, 1, ea))
    }, if al_eq(ta, tb) {
        ta
    } else {
        xav_a64_word_merge(tb, ta, tb, 16, xav_a64_word_merge(ta, ta, tb, 16, ta))
    })
}

/// Re-mark each 8-byte word in `[w, ehi)` overwritten by a store spanning `[elo, ehi)` (`m` has the overlapped keys
/// removed, `old` is the map before the store, `dsa` whether the stored data is tainted): a whole word written by GPR
/// `src` takes its eligibility and taint (preserving `hi`-only taint in bit 16 on `es-p` stack words), a whole FP/SIMD
/// word only `dsa`, and a partial write keeps old taint + `dsa` + old stack-word bits 4,8,16.
pub fn xav_a64_word_mark_loop(ins: Vec<Val>, m: XaiIntIntMap, old: XaiIntIntMap, w: i64, elo: i64, ehi: i64, em: i64, sa_raw: i64, dsa: bool, es_p: bool) -> XaiIntIntMap {
    if (w >= ehi) {
        m
    } else {
        let whole = ((elo <= w) && (ehi >= al_wrap((w + 8))));
        let src = (if al_truthy(&(whole)) { xav_a64_word_src(ins, w, elo) } else { -1 });
        let fpw = (if al_truthy(&(whole)) { xav_a64_fp_store_op_p(head(ins)) } else { None });
        let e = xav_a64_elig_reg_p(src, em);
        let sa_lo = (sa_raw & 1073741823);
        let sa_hi = (sa_raw >> 30);
        let sa_all = (sa_lo | sa_hi);
        let s_lo = (if (src >= 0) { ((src < 30) && (!(((if al_truthy(&(es_p)) { sa_lo } else { sa_all }) & xav_bit(src)) == 0))) } else { (if al_truthy(&(fpw)) { dsa } else { (if ((al_map_get_or(old, w, 0) & 2) == 2) { true } else { dsa }) }) });
        let s_hi = if al_truthy(&(es_p)) {
            (if (src >= 0) { ((src < 30) && (!((sa_hi & xav_bit(src)) == 0))) } else { (if al_truthy(&(fpw)) { None } else { (!((al_map_get_or(old, w, 0) & 16) == 0)) }) })
        } else {
            None
        };
        let v = (((if al_eq(e, es_p) { 1 } else { 0 }) | ((if al_truthy(&(s_lo)) { 2 } else { 0 }) | (if al_truthy(&(s_hi)) { 16 } else { 0 }))) | (if al_truthy(&(whole)) { 0 } else { (al_map_get_or(old, w, 0) & 12) }));
        xav_a64_word_mark_loop(ins, (if (v == 0) { m } else { map_put(m, w, v) }), old, al_wrap((w + 8)), elo, ehi, em, sa_raw, dsa, es_p)
    }
}

/// True when `op` stores an FP/SIMD register (its words are never eligible; their taint comes from `fsa-m`).
pub fn xav_a64_fp_store_op_p(op: Val) -> bool {
    let __xar_case_k = op;
    if __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") {
        true
    } else {
        None
    }
}

/// Advance the eligible stack-slot set `eslots` and the forged TC-word set `tcf` across one store, call or sp change:
/// stores re-mark every word they overlap (xav-a64-word-mark-loop), while a call (the callee's frame) and raising sp
/// release the stack words below sp (xav-a64-del-below: no longer eligible, still tainted); a call with `csa` bit 40
/// (`tc-out`) marks sentinel `-16` in `tcf` so subsequent reloads from TC extra-arg words stay static-address tainted.
pub fn xav_a64_step_words(ins: Vec<Val>, st: Vec<Val>, nsp: i64, csa: i64, tco_p: bool) -> (XaiIntIntMap, XaiIntIntMap) {
    let op = head(ins);
    let es = al_at(st, 23);
    let tcf = al_at(st, 24);
    let __xar_case_k = op;
    if __xar_case_k == sym("movz") || __xar_case_k == sym("mov-rr") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("lbl") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("cset") || __xar_case_k == sym("movk") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") {
        if ((nsp > al_at(st, 0)) && (es.len() > 0)) {
            (xav_a64_del_below(es, nsp), tcf)
        } else {
            (es, tcf)
        }
    } else {
        let em = al_at(st, 22);
        let (is_st, base, lo, hi) = xav_a64_store_span(ins);
        let (is_stk, boff) = (if al_truthy(&(is_st)) { xav_a64_stk_base_off(base, st) } else { (None, 0) });
        let (is_tc, toff) = if (al_truthy(&(is_st)) && (!al_truthy(&(is_stk)))) {
    xav_a64_tc_base_off(base, al_at(st, 14))
} else {
    (None, 0)
};
        let sa_raw = al_at(st, 25);
        let sa = ((sa_raw & 1073741823) | (sa_raw >> 30));
        let dsa = if al_truthy(&(xav_a64_fp_store_op_p(op))) {
            (!((al_at(st, 28) & (xav_a64_vbit(xav_i1(ins)) | if (al_eq(op, sym("stp-d-off")) || al_eq(op, sym("stp-q-off"))) {
                xav_a64_vbit(xav_i2(ins))
            } else {
                0
            })) == 0))
        } else {
            xav_a64_store_data_sa_p(ins, sa)
        };
        let es1 = if al_truthy(&(is_stk)) {
            {
                let elo = al_wrap((boff + lo));
                let ehi = al_wrap((boff + hi));
                xav_a64_word_mark_loop(ins, xav_a64_del_overlap(es, elo, ehi), es, (elo & -8), elo, ehi, em, sa_raw, dsa, true)
            }
        } else {
            es
        };
        let tcf0 = if al_truthy(&(is_tc)) {
            {
                let elo = al_wrap((toff + lo));
                let ehi = al_wrap((toff + hi));
                let m0 = xav_a64_word_mark_loop(ins, xav_a64_del_overlap(tcf, elo, ehi), tcf, (elo & -8), elo, ehi, em, sa_raw, dsa, None);
                if (al_truthy(&(tco_p)) &&
                    (!al_truthy(&(dsa))) &&
                    (elo >= 512) &&
                    (elo < 768) &&
                    ((elo & 7) == 0) &&
                    (ehi == al_wrap((elo + 8)))) {
                    map_put(m0, elo, (al_map_get_or(m0, elo, 0) | 16))
                } else {
                    m0
                }
            }
        } else {
            tcf
        };
        let tcf1 = if ((al_eq(op, sym("bl")) || al_eq(op, sym("blr"))) && (!((csa & 1099511627776) == 0))) {
            map_put(xav_a64_tcf_clr_ovr(tcf0), -16, 2)
        } else {
            tcf0
        };
        let lim = (if (al_eq(op, sym("bl")) || al_eq(op, sym("blr"))) { al_at(st, 0) } else { (if (nsp > al_at(st, 0)) { nsp } else { 1 }) });
        ((if ((lim > 0) || (es1.len() == 0)) { es1 } else { xav_a64_del_below(es1, lim) }), tcf1)
    }
}

/// Accumulate return summary at `ret` from `(p0, p1, fp0, fp1, fph, tc, x0k, x0-nt5, x1-nt5)` for GPR lanes in `ret-m`
/// into 8-vec `acc`; sets `gen` bit 41 (`may-t5`) / bit 42 (`x1-may-t5`) when `x0`/`x1` carries generated static taint
/// not proven `(x & 7) != 5`.
pub fn xav_a64_sa_acc_ret(p0: i64, p1: i64, fp0: i64, fp1: i64, fph: i64, tc: Val, x0k: i64, x0_nt5: bool, x1_nt5: bool, ret_m: i64, acc: Vec<Val>) -> Vec<Val> {
    let gen0a = al_at(acc, 0);
    let gen0b = if ((!((ret_m & 1) == 0)) && (!((p0 & 1024) == 0)) && (!al_truthy(&(x0_nt5)))) {
        (gen0a | 2199023255552)
    } else {
        gen0a
    };
    let gen0 = if ((!((ret_m & 2) == 0)) && (!(((p0 >> 12) & 1024) == 0)) && (!al_truthy(&(x1_nt5)))) {
        (gen0b | 4398046511104)
    } else {
        gen0b
    };
    let g00 = al_at(acc, 1);
    let g10 = al_at(acc, 2);
    let f00 = al_at(acc, 3);
    let f10 = al_at(acc, 4);
    let meta0 = al_at(acc, 5);
    let ek0 = al_at(acc, 6);
    let tco = xav_a64_sa_tc_out(tc);
    let mv_used = (
        (!((tco & 2048) == 0)) ||
        (
            (!((p0 & 576601524159907840) == 0)) ||
            (
                (!((p1 & 34368129024) == 0)) ||
                ((!((fp0 & 576601524159907840) == 0)) || (!((fp1 & 140771856484352) == 0)))
            )
        )
    );
    let tcr0 = (if al_truthy(&(mv_used)) { (al_at(acc, 7) | 4294967296) } else { al_at(acc, 7) });
    let ek1 = if ((!((ret_m & 2) == 0)) && (!(((p0 >> 12) & 1024) == 0))) {
        xav_a64_sa_errk_join(ek0, x0k)
    } else {
        ek0
    };
    let (gn1, g01, g11) = if ((ret_m & 1) == 0) {
    (gen0, g00, g10)
} else {
    xav_a64_sa_acc_gpr(0, (p0 & 4095), gen0, g00, g10)
};
    let (gn2, g02, g12) = if ((ret_m & 2) == 0) {
    (gn1, g01, g11)
} else {
    xav_a64_sa_acc_gpr(1, ((p0 >> 12) & 4095), gn1, g01, g11)
};
    let (gn3, g03, g13) = if ((ret_m & 4) == 0) {
    (gn2, g02, g12)
} else {
    xav_a64_sa_acc_gpr(2, ((p0 >> 24) & 4095), gn2, g02, g12)
};
    let (gn4, g04, g14) = if ((ret_m & 8) == 0) {
    (gn3, g03, g13)
} else {
    xav_a64_sa_acc_gpr(3, ((p0 >> 36) & 4095), gn3, g03, g13)
};
    let (gn5, g05, g15) = if ((ret_m & 16) == 0) {
    (gn4, g04, g14)
} else {
    xav_a64_sa_acc_gpr(4, ((p0 >> 48) & 4095), gn4, g04, g14)
};
    let (gn6, g06, g16) = if ((ret_m & 32) == 0) {
    (gn5, g05, g15)
} else {
    xav_a64_sa_acc_gpr(5, (p1 & 4095), gn5, g05, g15)
};
    let (gn7, g07, g17) = if ((ret_m & 64) == 0) {
    (gn6, g06, g16)
} else {
    xav_a64_sa_acc_gpr(6, ((p1 >> 12) & 4095), gn6, g06, g16)
};
    let (gn8, g08, g18) = if ((ret_m & 128) == 0) {
    (gn7, g07, g17)
} else {
    xav_a64_sa_acc_gpr(7, ((p1 >> 24) & 4095), gn7, g07, g17)
};
    if ((fp0 == 0) && (fp1 == 0) && (fph == 0)) {
        let gn18 = (if ((tco & 1024) == 0) { gn8 } else { (gn8 | 1099511627776) });
        let meta1 = (if ((tco & 1023) == 0) { meta0 } else { (meta0 | al_wrap(((tco & 1023) << 10))) });
        vec![gn18, g08, g18, f00, f10, meta1, ek1, tcr0]
    } else {
        let (gn9, f01, f11) = xav_a64_sa_acc_fp(0, (fp0 & 4095), gn8, f00, f10);
        let (gn10, f02, f12) = xav_a64_sa_acc_fp(1, ((fp0 >> 12) & 4095), gn9, f01, f11);
        let (gn11, f03, f13) = xav_a64_sa_acc_fp(2, ((fp0 >> 24) & 4095), gn10, f02, f12);
        let (gn12, f04, f14) = xav_a64_sa_acc_fp(3, ((fp0 >> 36) & 4095), gn11, f03, f13);
        let (gn13, f05, f15) = xav_a64_sa_acc_fp(4, ((fp0 >> 48) & 4095), gn12, f04, f14);
        let (gn14, f06, f16) = xav_a64_sa_acc_fp(5, (fp1 & 4095), gn13, f05, f15);
        let (gn15, f07, f17) = xav_a64_sa_acc_fp(6, ((fp1 >> 12) & 4095), gn14, f06, f16);
        let (gn16, f08, f18) = xav_a64_sa_acc_fp(7, ((fp1 >> 24) & 4095), gn15, f07, f17);
        let fg = (fph & 65535);
        let fi = (fph >> 16);
        let up = ((fp1 >> 36) & 4095);
        let gn17 = (if ((!(fg == 0)) && (!((up & 1024) == 0))) { (gn16 | al_wrap((fg << 24))) } else { gn16 });
        let gn18 = (if ((tco & 1024) == 0) { gn17 } else { (gn17 | 1099511627776) });
        let fhi_pt = ((if (fg == 0) { 0 } else { (up & 1023) }) | (if (fi == 0) { 0 } else { 256 }));
        let fhi_m = ((if ((up & 1023) == 0) { 0 } else { fg }) | fi);
        let meta1 = (meta0 | (al_wrap(((tco & 1023) << 10)) | (al_wrap((fhi_pt << 20)) | al_wrap((fhi_m << 30)))));
        vec![gn18, g08, g18, f08, f18, meta1, ek1, tcr0]
    }
}

/// Resolve summary `(values is-user sv rt-pm)` for direct target `tgt` (handling `rt_tail_guard`, `rt_*`, and arity-scoped
/// `clo-gen`/`clo-stin`).
pub fn xav_a64_sa_resolve_tgt(tgt: Val, sums: HashMap<Val, Val>, clo_gen: i64, clo_stin: i64, clo_astin: XaiIntIntMap, imap: Val, idx: i64) -> (bool, Val, i64) {
    let ar = (if (vecp(imap) && (tgt == "rt_call_clo")) { {
        let k = xav_a64_sa_find_movz(
            imap,
            al_wrap((idx - 1)),
            (if (al_wrap((idx - 8)) > 0) { al_wrap((idx - 8)) } else { 0 }),
            1
        );
        if (k >= 0) {
            k
        } else {
            -1
        }
    } } else { (if (vecp(imap) && (tgt == "rt_b_funcall")) { {
        let k = xav_a64_sa_find_movz(
            imap,
            al_wrap((idx - 1)),
            (if (al_wrap((idx - 8)) > 0) { al_wrap((idx - 8)) } else { 0 }),
            0
        );
        if (k >= 1) {
            al_wrap((k - 1))
        } else {
            -1
        }
    } } else { (if (vecp(imap) && (tgt == "rt_tail_guard")) { xav_a64_sa_ind_call_arity(imap, al_wrap((idx - 1)), (if (al_wrap((idx - 16)) > 0) { al_wrap((idx - 16)) } else { 0 })) } else { -1 }) }) });
    let cs = xav_a64_sa_cstin_for(clo_stin, clo_astin, ar);
    let ind_sv = vec![clo_gen, 0, 0, 0, 0, cs, -281474976710657, (if ((cs & 512) == 0) { 0 } else { 8589934591 })];
    if (!stringp(tgt)) {
        (None, ind_sv, 0)
    } else if ((tgt == "rt_call_clo") || (tgt == "rt_b_funcall") || (tgt == "rt_b_apply")) {
        (None, ind_sv, 0)
    } else if (tgt == "rt_tail_guard") {
        let tg = if (vecp(imap) && (idx > 0)) {
            xav_a64_blk_reg_src(imap, al_wrap((idx - 1)), 10, 256, true)
        } else {
            None
        };
        if stringp(tg) {
            if al_truthy(&(xav_str_starts_with_p(tg, "rt_"))) {
                if ((tg == "rt_call_clo") || (tg == "rt_b_funcall") || (tg == "rt_b_apply")) {
                    (None, ind_sv, 0)
                } else {
                    (None, None, xav_a64_rt_sa_pass_mask(tg))
                }
            } else {
                (true, al_map_get_or(sums, tg, None), 0)
            }
        } else {
            (None, ind_sv, 0)
        }
    } else if al_truthy(&(xav_str_starts_with_p(tgt, "rt_"))) {
        (None, None, xav_a64_rt_sa_pass_mask(tgt))
    } else {
        (true, al_map_get_or(sums, tgt, None), 0)
    }
}

/// Pick the first register in `(0..7)` that carries a 48-bit constant on the side(s) required by `want-a`/`want-b` and
/// differs from the other edge (when `both-p`, require both edges to hold distinct 48-bit constants).
// local
fn xav_a64_disc_pick_reg(ca: XaiIntIntMap, cb: XaiIntIntMap, r: i64, want_a: bool, want_b: bool, both_p: bool) -> (i64, bool, bool) {
    if (r > 7) {
        (-1, None, None)
    } else {
        let ha = (if ca.contains_key(r) { xav_a64_k48_p(ca.get(r)) } else { None });
        let hb = (if cb.contains_key(r) { xav_a64_k48_p(cb.get(r)) } else { None });
        if (al_truthy(&(if al_truthy(&(both_p)) {
                (if al_truthy(&(ha)) { hb } else { None })
            } else {
                al_or(
                    (if al_truthy(&(want_a)) { ha } else { None }),
                    || (if al_truthy(&(want_b)) { hb } else { None })
                )
            })) &&
            (!(al_truthy(&(ha)) && al_truthy(&(hb)) && (ca.get(r) == cb.get(r))))) {
            (r, ha, hb)
        } else {
            xav_a64_disc_pick_reg(ca, cb, al_wrap((r + 1)), want_a, want_b, both_p)
        }
    }
}

/// Remove all discriminant-correlation keys (`100..104`) from `consts` map `c`.
pub fn xav_a64_del_disc_consts(c: XaiIntIntMap) -> XaiIntIntMap {
    let c0 = (if c.contains_key(100) { map_del(c, 100) } else { c });
    let c1 = (if c0.contains_key(101) { map_del(c0, 101) } else { c0 });
    let c2 = (if c1.contains_key(102) { map_del(c1, 102) } else { c1 });
    let c3 = (if c2.contains_key(103) { map_del(c2, 103) } else { c2 });
    if c3.contains_key(104) {
        map_del(c3, 104)
    } else {
        c3
    }
}

/// Record or preserve diamond discriminant correlation `(100 -> k-err, 101 -> tgt, 102 -> dreg, optional 103 -> sw)` in
/// `consts`: `tgt < 0` or `sw < 0` names a unique `eslots` word and `tgt > 0` names a 30-bit GPR `sa-m` mask whose taint
/// holds only when `dreg == k-err`.
pub fn xav_a64_merge_disc_consts(c0: XaiIntIntMap, ca: XaiIntIntMap, cb: XaiIntIntMap, ea: XaiIntIntMap, eb: XaiIntIntMap, saa: i64, sab: i64) -> XaiIntIntMap {
    if ((ca.len() == 0) && (cb.len() == 0)) {
        c0
    } else {
        let c1 = xav_a64_del_disc_consts(c0);
        let sa_a = ((saa & 1073741823) | (saa >> 30));
        let sa_b = ((sab & 1073741823) | (sab >> 30));
        let ka = xav_a64_merge_disc_keep(c1, ca, cb, eb, sa_b);
        let kb = (if ka.is_none() { xav_a64_merge_disc_keep(c1, cb, ca, ea, sa_a) } else { None });
        if (!ka.is_none()) {
            ka
        } else if (!kb.is_none()) {
            kb
        } else {
            let wa = xav_a64_disc_uniq_slot(ea, eb);
            let wb = xav_a64_disc_uniq_slot(eb, ea);
            let ra = (sa_a & (sa_b ^ 1073741823));
            let rb = (sa_b & (sa_a ^ 1073741823));
            let need_a = (((wa < 0) && (wb == 0)) || ((ra > 0) && (rb == 0)));
            let need_b = (((wb < 0) && (wa == 0)) || ((rb > 0) && (ra == 0)));
            if ((!al_truthy(&(need_a))) && (!al_truthy(&(need_b)))) {
                c1
            } else {
                let (dr0, ha0, hb0) = xav_a64_disc_pick_reg(ca, cb, 0, need_a, need_b, true);
                let (dr, ha, hb) = if (dr0 >= 0) {
    (dr0, ha0, hb0)
} else {
    xav_a64_disc_pick_reg(ca, cb, 0, need_a, need_b, None)
};
                if (dr < 0) {
                    c1
                } else if (al_truthy(&(ha)) && (wa < 0) && (wb == 0)) {
                    map_put(map_put(map_put(c1, 100, ca.get(dr)), 101, wa), 102, dr)
                } else if (al_truthy(&(hb)) && (wb < 0) && (wa == 0)) {
                    map_put(map_put(map_put(c1, 100, cb.get(dr)), 101, wb), 102, dr)
                } else if (al_truthy(&(ha)) && (ra > 0) && (rb == 0)) {
                    map_put(map_put(map_put(c1, 100, ca.get(dr)), 101, ra), 102, dr)
                } else if (al_truthy(&(hb)) && (rb > 0) && (ra == 0)) {
                    map_put(map_put(map_put(c1, 100, cb.get(dr)), 101, rb), 102, dr)
                } else {
                    c1
                }
            }
        }
    }
}

/// Invalidate `(100 -> k-err, 101 -> tgt, 102 -> dreg, 103 -> sw, 104 -> dmask)` in `consts` when all discriminant copies
/// are written (tracking `mov-rr` copies of `dreg` in `104`), a tracked GPR in `tgt > 0` is written (preserving `mov-rr`/
/// `csel` aliases and recording frame spills into `103`), or `sp`/a store invalidates `tgt < 0` or `103`.
pub fn xav_a64_inval_disc_consts(c: XaiIntIntMap, ins: Vec<Val>, st: Vec<Val>, wmask: i64, nsp: i64) -> XaiIntIntMap {
    let w = c.get(101);
    let dr = al_map_get_or(c, 102, 0);
    let dm0 = al_map_get_or(c, 104, xav_bit(dr));
    let op = head(ins);
    let mv_ok = if al_eq(op, sym("mov-rr")) {
        if al_truthy(&(fixnump(xav_i1(ins)))) {
            if al_truthy(&(fixnump(xav_i2(ins)))) {
                ((xav_i1(ins) >= 0) && ((xav_i1(ins) < 30) && ((xav_i2(ins) >= 0) && (xav_i2(ins) < 30))))
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let dm = if (al_truthy(&(mv_ok)) && (!((dm0 & xav_bit(xav_i2(ins))) == 0))) {
        (dm0 | xav_bit(xav_i1(ins)))
    } else {
        (dm0 & (wmask ^ 1073741823))
    };
    if (dm == 0) {
        xav_a64_del_disc_consts(c)
    } else {
        let dr1 = (if (!((dm & xav_bit(dr)) == 0)) { dr } else { xav_a64_first_bit(dm, 0) });
        let c0a = (if (dr1 == dr) { c } else { map_put(c, 102, dr1) });
        let c0 = (if (!(dm == xav_bit(dr1))) { map_put(c0a, 104, dm) } else { (if c0a.contains_key(104) { map_del(c0a, 104) } else { c0a }) });
        let c1 = if (c0.contains_key(103) &&
                al_truthy(&({
                    let sw = c0.get(103);
                    if (nsp > sw) {
                        true
                    } else {
                        {
                            let (is_st, base, lo, hi) = xav_a64_store_span(ins);
                            if al_truthy(&(is_st)) {
                                {
                                    let (is_stk, boff) = xav_a64_stk_base_off(base, st);
                                    if al_truthy(&(is_stk)) {
                                        ((al_wrap((boff + lo)) < al_wrap((sw + 8))) && (al_wrap((boff + hi)) > sw))
                                    } else {
                                        None
                                    }
                                }
                            } else {
                                None
                            }
                        }
                    }
                }))) {
            map_del(c0, 103)
        } else {
            c0
        };
        let c2 = if ((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) &&
                (w > 0) &&
                al_truthy(&(al_at(st, 1))) &&
                (xav_i2(ins) == 29) &&
                al_truthy(&(fixnump(xav_i3(ins)))) &&
                (xav_i3(ins) < 0) &&
                al_truthy(&(fixnump(xav_i1(ins)))) &&
                (xav_i1(ins) >= 0) &&
                (xav_i1(ins) < 30) &&
                (!((w & xav_bit(xav_i1(ins))) == 0))) {
            map_put(c1, 103, al_wrap((al_at(st, 3) + xav_i3(ins))))
        } else {
            c1
        };
        if (al_truthy(&(mv_ok)) && (w > 0) && (!((w & xav_bit(xav_i2(ins))) == 0))) {
            map_put(c2, 101, (w | xav_bit(xav_i1(ins))))
        } else if (al_eq(op, sym("csel")) &&
            (w > 0) &&
            al_truthy(&(fixnump(xav_i1(ins)))) &&
            al_truthy(&(fixnump(xav_i2(ins)))) &&
            al_truthy(&(fixnump(xav_i3(ins)))) &&
            (xav_i1(ins) >= 0) &&
            (xav_i1(ins) < 30) &&
            (xav_i2(ins) >= 0) &&
            (xav_i2(ins) < 30) &&
            (xav_i3(ins) >= 0) &&
            (xav_i3(ins) < 30) &&
            al_truthy(&({
                let sa = ((al_at(st, 25) & 1073741823) | (al_at(st, 25) >> 30));
                (
                    ((!((w & xav_bit(xav_i2(ins))) == 0)) && ((sa & xav_bit(xav_i3(ins))) == 0)) ||
                    ((!((w & xav_bit(xav_i3(ins))) == 0)) && ((sa & xav_bit(xav_i2(ins))) == 0))
                )
            }))) {
            map_put(c2, 101, (w | xav_bit(xav_i1(ins))))
        } else if (w > 0) {
            if ((wmask & w) == 0) {
                c2
            } else {
                let nw = (w & (wmask ^ 1073741823));
                if (nw > 0) {
                    map_put(c2, 101, nw)
                } else if c2.contains_key(103) {
                    map_put(map_del(c2, 103), 101, c2.get(103))
                } else {
                    xav_a64_del_disc_consts(c2)
                }
            }
        } else if ((nsp > w) ||
            al_truthy(&({
                let (is_st, base, lo, hi) = xav_a64_store_span(ins);
                if al_truthy(&(is_st)) {
                    {
                        let (is_stk, boff) = xav_a64_stk_base_off(base, st);
                        if al_truthy(&(is_stk)) {
                            ((al_wrap((boff + lo)) < al_wrap((w + 8))) && (al_wrap((boff + hi)) > w))
                        } else {
                            None
                        }
                    }
                } else {
                    None
                }
            }))) {
            xav_a64_del_disc_consts(c2)
        } else {
            c2
        }
    }
}

/// Drop both `sa-m` halves for every register in `rm` and clear `eslots` bit 2 on `slot-w` (when `< 0`) on `st`.
pub fn xav_a64_st_drop_sa_mask(st: Vec<Val>, rm: i64, slot_w: i64) -> Vec<Val> {
    let sa = al_at(st, 25);
    let m = (rm & 1073741823);
    let k = (m ^ 1073741823);
    let ns = (if ((sa == 0) || (m == 0)) { sa } else { ((sa & k) | al_wrap((((sa >> 30) & k) << 30))) });
    let es = al_at(st, 23);
    let ov = (if (slot_w < 0) { al_map_get_or(es, slot_w, 0) } else { 0 });
    let clr_es = (!((ov & 18) == 0));
    if ((ns == sa) && (!al_truthy(&(clr_es)))) {
        st
    } else {
        let st1 = map_put(xav_a64_st_clone(st), 25, ns);
        let nv = (ov & 13);
        let es1 = if al_truthy(&(clr_es)) {
            (if (nv == 0) { map_del(es, slot_w) } else { map_put(es, slot_w, nv) })
        } else {
            es
        };
        map_put(st1, 23, es1)
    }
}

/// Scan backwards from `j` down to `lim` for the last `(bl tgt)` before a `cmp-r 0 rc` branch without any intervening
/// write to `x0` or `blr`; returns the `bl` index or -1.
// local
fn xav_a64_sa_disc_find_bl(imap: Vec<Val>, j: i64, lim: i64) -> i64 {
    if (j < lim) {
        -1
    } else {
        let ins = al_at(imap, j);
        let op = head(ins);
        if al_eq(op, sym("bl")) {
            j
        } else if (al_eq(op, sym("blr")) || (!((xav_a64_gpr_write_mask(ins) & 1) == 0))) {
            -1
        } else {
            xav_a64_sa_disc_find_bl(imap, al_wrap((j - 1)), lim)
        }
    }
}

/// Walk forward `imap[p..end)` after a discriminant-checked `(bl tgt)`, tracking `smask` (registers holding only `tgt`'s
/// `x1` return lane or clean constants), `cmask` (clean constants), and optional `x29` spill offset `soff < 0`.
pub fn xav_a64_sa_disc_fwd(imap: Vec<Val>, p: i64, end: i64, smask: i64, cmask: i64, soff: i64) -> (i64, i64) {
    if ((p >= end) || ((smask == 0) && (soff == 0))) {
        (smask, soff)
    } else {
        let ins = al_at(imap, p);
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") {
            let d = xav_i1(ins);
            let b = (if (al_truthy(&(fixnump(d))) && (d >= 0) && (d < 30)) { xav_bit(d) } else { 0 });
            xav_a64_sa_disc_fwd(imap, al_wrap((p + 1)), end, (smask & (b ^ 1073741823)), (cmask | b), soff)
        } else if __xar_case_k == sym("mov-rr") {
            let d = xav_i1(ins);
            let sr = xav_i2(ins);
            let b = (if (al_truthy(&(fixnump(d))) && (d >= 0) && (d < 30)) { xav_bit(d) } else { 0 });
            let sb = (if (al_truthy(&(fixnump(sr))) && (sr >= 0) && (sr < 30)) { xav_bit(sr) } else { 0 });
            let k = (b ^ 1073741823);
            if (!((smask & sb) == 0)) {
                xav_a64_sa_disc_fwd(imap, al_wrap((p + 1)), end, (smask | b), (cmask & k), soff)
            } else if (!((cmask & sb) == 0)) {
                xav_a64_sa_disc_fwd(imap, al_wrap((p + 1)), end, (smask & k), (cmask | b), soff)
            } else {
                xav_a64_sa_disc_fwd(imap, al_wrap((p + 1)), end, (smask & k), (cmask & k), soff)
            }
        } else if __xar_case_k == sym("csel") {
            let d = xav_i1(ins);
            let a = xav_i2(ins);
            let c = xav_i3(ins);
            let b = (if (al_truthy(&(fixnump(d))) && (d >= 0) && (d < 30)) { xav_bit(d) } else { 0 });
            let ab = (if (al_truthy(&(fixnump(a))) && (a >= 0) && (a < 30)) { xav_bit(a) } else { 0 });
            let cb = (if (al_truthy(&(fixnump(c))) && (c >= 0) && (c < 30)) { xav_bit(c) } else { 0 });
            let k = (b ^ 1073741823);
            let as_ = (!((smask & ab) == 0));
            let ac = (!((cmask & ab) == 0));
            let cs = (!((smask & cb) == 0));
            let cc = (!((cmask & cb) == 0));
            if ((al_truthy(&(as_)) && al_truthy(&(cs))) ||
                (al_truthy(&(as_)) && al_truthy(&(cc))) ||
                (al_truthy(&(cs)) && al_truthy(&(ac)))) {
                xav_a64_sa_disc_fwd(imap, al_wrap((p + 1)), end, (smask | b), (cmask & k), soff)
            } else if (al_truthy(&(ac)) && al_truthy(&(cc))) {
                xav_a64_sa_disc_fwd(imap, al_wrap((p + 1)), end, (smask & k), (cmask | b), soff)
            } else {
                xav_a64_sa_disc_fwd(imap, al_wrap((p + 1)), end, (smask & k), (cmask & k), soff)
            }
        } else if __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") {
            let r = xav_i1(ins);
            let b = xav_i2(ins);
            let o = xav_i3(ins);
            let rb = (if (al_truthy(&(fixnump(r))) && (r >= 0) && (r < 30)) { xav_bit(r) } else { 0 });
            let ns = (if ((b == 29) && (o < 0) && (!((smask & rb) == 0))) { o } else { (if ((b == 29) && (o == soff)) { 0 } else { soff }) });
            xav_a64_sa_disc_fwd(imap, al_wrap((p + 1)), end, smask, cmask, ns)
        } else {
            let k = ((xav_a64_gpr_write_mask(ins) & 1073741823) ^ 1073741823);
            xav_a64_sa_disc_fwd(imap, al_wrap((p + 1)), end, (smask & k), (cmask & k), soff)
        }
    }
}

/// When `imap[s..e)` ends in `(cmp-r 0 rc) (bcond "eq"/"ne" _)` testing `x0 == k-test` against either a diamond
/// discriminant `(100 -> k-err, 101 -> w)` or a same-block `(bl tgt)` whose summary proves `x1` has generated static
/// taint only at `x0 == k-err != k-test` (with bit 25 `x1-gen-only` set), return `(values reg-mask slot-w)` to clear.
pub fn xav_a64_sa_disc_clear(imap: Vec<Val>, s: i64, i0: i64, st: Vec<Val>, sums: HashMap<Val, Val>) -> (i64, i64) {
    if (i0 < al_wrap((s + 2))) {
        (0, 0)
    } else {
        let ins1 = al_at(imap, al_wrap((i0 - 1)));
        if (!(al_eq(head(ins1), sym("cmp-r")))) {
            (0, 0)
        } else {
            let a = xav_i1(ins1);
            let b = xav_i2(ins1);
            let consts = al_at(st, 13);
            let dm_dr = if (consts.contains_key(100) && consts.contains_key(101)) {
                al_map_get_or(consts, 104, xav_bit(al_map_get_or(consts, 102, 0)))
            } else {
                0
            };
            let a_dr = if al_truthy(&(fixnump(a))) {
                ((a >= 0) && ((a < 30) && (!((dm_dr & xav_bit(a)) == 0))))
            } else {
                None
            };
            let b_dr = if al_truthy(&(fixnump(b))) {
                ((b >= 0) && ((b < 30) && (!((dm_dr & xav_bit(b)) == 0))))
            } else {
                None
            };
            let rc = (if al_truthy(&(a_dr)) { b } else { (if al_truthy(&(b_dr)) { a } else { (if (a == 0) { b } else { (if (b == 0) { a } else { -1 }) }) }) });
            if ((rc < 0) || (!consts.contains_key(rc)) || (!al_truthy(&(xav_a64_k48_p(consts.get(rc)))))) {
                (0, 0)
            } else {
                let k_test = consts.get(rc);
                let from_c = if consts.contains_key(100) {
                    if consts.contains_key(101) {
                        if al_truthy(&((if al_truthy(&(a_dr)) { a_dr } else { b_dr }))) {
                            (!(consts.get(100) == k_test))
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                };
                let t1 = (if al_truthy(&(from_c)) { consts.get(101) } else { 0 });
                let rm0 = (if (al_truthy(&(from_c)) && (t1 > 0)) { t1 } else { 0 });
                let so0 = (if (al_truthy(&(from_c)) && (t1 < 0)) { t1 } else { (if (al_truthy(&(from_c)) && consts.contains_key(103)) { consts.get(103) } else { 0 }) });
                if ((al_at(st, 25) == 0) && ((al_at(st, 23)).len() == 0)) {
                    (0, 0)
                } else {
                    let lim = (if (al_wrap((i0 - 18)) > s) { al_wrap((i0 - 18)) } else { s });
                    let bi = xav_a64_sa_disc_find_bl(imap, al_wrap((i0 - 2)), lim);
                    let tgt = (if (bi >= 0) { xav_i1(al_at(imap, bi)) } else { None });
                    let sv = (if stringp(tgt) { al_map_get_or(sums, tgt, None) } else { None });
                    if (vecp(sv) &&
                        (sv.len() >= 7) &&
                        al_truthy(&(xav_a64_k48_p(al_at(sv, 6)))) &&
                        (!(al_at(sv, 6) == k_test)) &&
                        (!((al_at(st, 20) & 33554432) == 0))) {
                        let (rm, soff) = xav_a64_sa_disc_fwd(imap, al_wrap((bi + 1)), al_wrap((i0 - 1)), 2, 0, 0);
                        ((rm0 | rm), (if (al_truthy(&(al_at(st, 1))) && (soff < 0)) { al_wrap((al_at(st, 3) + soff)) } else { so0 }))
                    } else {
                        (rm0, so0)
                    }
                }
            }
        }
    }
}

/// If `imap[j]` (or `imap[j-2]` across a single `cmp-i`/`bcond` guard with no intervening write to `r` or `[x29+off]`)
/// is `(ldur-x r 29 off)` / `(ldr-x r 29 off)` with `off < 0` and `st` is framed, drop `hi`-only taint (bit 16) -- or
/// both bits (`18`) when `both-p` -- from the corresponding `eslots` word `fpo + off`.
pub fn xav_a64_st_drop_slot_from_ld(st: Vec<Val>, imap: Vec<Val>, j: i64, r: i64, both_p: bool) -> Vec<Val> {
    if ((!(al_truthy(&(al_at(st, 1))))) || (j < 0) || (r < 0) || (r >= 30)) {
        st
    } else {
        let ins0 = al_at(imap, j);
        let ins = (if ((al_eq(head(ins0), sym("ldur-x")) || al_eq(head(ins0), sym("ldr-x"))) &&
            (xav_i1(ins0) == r) &&
            (xav_i2(ins0) == 29)) { ins0 } else { (if ((j >= 2) &&
            al_eq(head(ins0), sym("bcond")) &&
            al_eq(head(al_at(imap, al_wrap((j - 1)))), sym("cmp-i"))) { al_at(imap, al_wrap((j - 2))) } else { ins0 }) });
        if ((al_eq(head(ins), sym("ldur-x")) || al_eq(head(ins), sym("ldr-x"))) &&
            (xav_i1(ins) == r) &&
            (xav_i2(ins) == 29) &&
            al_truthy(&(fixnump(xav_i3(ins)))) &&
            (xav_i3(ins) < 0)) {
            let w = al_wrap((al_at(st, 3) + xav_i3(ins)));
            let es = al_at(st, 23);
            let ov = al_map_get_or(es, w, 0);
            let clr = (if al_truthy(&(both_p)) { 18 } else { 16 });
            if ((ov & clr) == 0) {
                st
            } else {
                let nv = (ov & (clr ^ 31));
                map_put(xav_a64_st_clone(st), 23, (if (nv == 0) { map_del(es, w) } else { map_put(es, w, nv) }))
            }
        } else {
            st
        }
    }
}

/// Drop each spilled `4000+off` consts marker whose `x29` word `[off, off + 8)` store `ins` may overwrite (any span on a
/// stack base, every key on a frame pointer of unknown offset), skipping in O(1) when no `4000` spill sentinel is present.
pub fn xav_a64_consts_slot_inval(c: XaiIntIntMap, ins: Vec<Val>, st: Vec<Val>) -> XaiIntIntMap {
    if (!c.contains_key(4000)) {
        c
    } else {
        let (is_st, base, lo, hi) = xav_a64_store_span(ins);
        if (!al_truthy(&(is_st))) {
            c
        } else {
            let (is_stk, boff) = xav_a64_stk_base_off(base, st);
            let fpo = al_at(st, 3);
            let alo = al_wrap((boff + lo));
            let ahi = al_wrap((boff + hi));
            let all = if (!al_truthy(&(is_stk))) {
                (if (base < 31) { xav_a64_frame_ptr_reg_p(base, st) } else { None })
            } else {
                None
            };
            if ((!al_truthy(&(is_stk))) && (!al_truthy(&(all)))) {
                c
            } else {
                al_map_fold((|m: XaiIntIntMap, k: i64, _v| -> XaiIntIntMap {
                    if ((k >= 3000) &&
                        (k < 4000) &&
                        (al_truthy(&(all)) ||
                            ((al_wrap((fpo + al_wrap((k - 4000)))) < ahi) && (al_wrap((fpo + al_wrap((k - 3992)))) > alo)))) {
                        map_del(m, k)
                    } else {
                        m
                    }
                }), c, c)
            }
        }
    }
}

/// Track MV `:ok`/`:err` discriminant keys (`100..101`) and `rt_alloc_clo` exact target markers after `bl`, `cset`
/// unsigned-bound flags (`5000`), static-closure markers on `adr-lbl-add`, and `4000+off` frame spills/reloads.
pub fn xav_a64_step_consts_extra(op: Symbol, ins: Vec<Val>, st: Vec<Val>, ctx: Vec<Val>, csa: i64, nconsts1: XaiIntIntMap, idx: i64) -> XaiIntIntMap {
    let __xar_case_k = op;
    if __xar_case_k == sym("bl") {
        if ((xav_i1(ins) == "rt_alloc_clo") && (idx > 0) && vecp(al_at(ctx, 3))) {
            let cl = xav_a64_blk_reg_src(al_at(ctx, 3), al_wrap((idx - 1)), 0, 256, true);
            if (stringp(cl) && (al_at(ctx, 2)).contains_key(cl)) {
                let sv = al_map_get_or(al_at(al_at(ctx, 9), 0), cl, None);
                let sm = (if sv.is_none() { 0 } else { (al_at(sv, 5) & 1023) });
                map_put(nconsts1, 0, al_wrap((-281474976711000 - sm)))
            } else {
                nconsts1
            }
        } else if (stringp(xav_i1(ins)) && (!((csa & 2199023255552) == 0))) {
            let sv = al_map_get_or(al_at(al_at(ctx, 9), 0), xav_i1(ins), None);
            if (vecp(sv) && (sv.len() >= 7) && al_truthy(&(xav_a64_k48_p(al_at(sv, 6))))) {
                map_put(map_put(xav_a64_del_disc_consts(nconsts1), 100, al_at(sv, 6)), 101, 2)
            } else {
                nconsts1
            }
        } else {
            nconsts1
        }
    } else if __xar_case_k == sym("csel") {
        xav_a64_csel_disc_consts(ins, st, ctx, nconsts1, idx)
    } else if __xar_case_k == sym("cset") {
        let d = xav_i1(ins);
        let cc = xav_i2(ins);
        if (al_truthy(&(fixnump(d))) &&
            (d >= 0) &&
            (d < 30) &&
            ((cc == "cc") || (cc == "lo") || (cc == "b")) &&
            (idx > 0) &&
            vecp(al_at(ctx, 3))) {
            let p1 = al_at(al_at(ctx, 3), al_wrap((idx - 1)));
            if (al_eq(head(p1), sym("cmp-i")) &&
                al_truthy(&(fixnump(xav_i1(p1)))) &&
                (xav_i1(p1) >= 0) &&
                (xav_i1(p1) < 30) &&
                (!(xav_i1(p1) == d)) &&
                al_truthy(&(fixnump(xav_i2(p1)))) &&
                (xav_i2(p1) >= 1) &&
                (xav_i2(p1) < 4096)) {
                map_put(map_put(nconsts1, al_wrap((5000 + d)), (al_wrap((xav_i1(p1) << 12)) | xav_i2(p1))), 5030, 1)
            } else {
                nconsts1
            }
        } else {
            nconsts1
        }
    } else if __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") {
        if (((al_at(st, 13)).len() > 0) &&
            (xav_i2(ins) == 29) &&
            al_truthy(&(fixnump(xav_i3(ins)))) &&
            (xav_i3(ins) < 0) &&
            (xav_i3(ins) >= -1000) &&
            al_truthy(&(fixnump(xav_i1(ins)))) &&
            (xav_i1(ins) >= 0) &&
            (xav_i1(ins) < 30)) {
            let k = al_wrap((4000 + xav_i3(ins)));
            let v = al_map_get_or(al_at(st, 13), xav_i1(ins), 0);
            if al_truthy(&(xav_a64_ro_mark_p(v))) {
                map_put(map_put(nconsts1, k, v), 4000, 1)
            } else if nconsts1.contains_key(k) {
                map_del(nconsts1, k)
            } else {
                nconsts1
            }
        } else {
            nconsts1
        }
    } else if __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") {
        if (nconsts1.contains_key(4000) &&
            (xav_i2(ins) == 29) &&
            al_truthy(&(fixnump(xav_i3(ins)))) &&
            (xav_i3(ins) < 0) &&
            (xav_i3(ins) >= -1000) &&
            al_truthy(&(fixnump(xav_i1(ins)))) &&
            (xav_i1(ins) >= 0) &&
            (xav_i1(ins) < 30) &&
            nconsts1.contains_key(al_wrap((4000 + xav_i3(ins))))) {
            map_put(nconsts1, xav_i1(ins), nconsts1.get(al_wrap((4000 + xav_i3(ins)))))
        } else {
            nconsts1
        }
    } else if __xar_case_k == sym("stp-off") {
        if (((al_at(st, 13)).len() > 0) &&
            (xav_i3(ins) == 29) &&
            al_truthy(&(fixnump(xav_i4(ins)))) &&
            (xav_i4(ins) < 0) &&
            (xav_i4(ins) >= -125)) {
            let o1 = al_wrap((8 * xav_i4(ins)));
            let o2 = al_wrap((o1 + 8));
            let k1 = al_wrap((4000 + o1));
            let k2 = al_wrap((4000 + o2));
            let r1 = xav_i1(ins);
            let r2 = xav_i2(ins);
            let v1 = if (al_truthy(&(fixnump(r1))) && (r1 >= 0) && (r1 < 30)) {
                al_map_get_or(al_at(st, 13), r1, 0)
            } else {
                0
            };
            let v2 = if (al_truthy(&(fixnump(r2))) && (r2 >= 0) && (r2 < 30)) {
                al_map_get_or(al_at(st, 13), r2, 0)
            } else {
                0
            };
            let m1 = (if al_truthy(&(xav_a64_ro_mark_p(v1))) { map_put(map_put(nconsts1, k1, v1), 4000, 1) } else { (if nconsts1.contains_key(k1) { map_del(nconsts1, k1) } else { nconsts1 }) });
            if al_truthy(&(xav_a64_ro_mark_p(v2))) {
                map_put(map_put(m1, k2, v2), 4000, 1)
            } else if m1.contains_key(k2) {
                map_del(m1, k2)
            } else {
                m1
            }
        } else {
            nconsts1
        }
    } else if __xar_case_k == sym("ldp-off") {
        if ((nconsts1.len() > 0) &&
            (xav_i3(ins) == 29) &&
            al_truthy(&(fixnump(xav_i4(ins)))) &&
            (xav_i4(ins) < 0) &&
            (xav_i4(ins) >= -125)) {
            let o1 = al_wrap((8 * xav_i4(ins)));
            let o2 = al_wrap((o1 + 8));
            let k1 = al_wrap((4000 + o1));
            let k2 = al_wrap((4000 + o2));
            let r1 = xav_i1(ins);
            let r2 = xav_i2(ins);
            let m1 = if (al_truthy(&(fixnump(r1))) && (r1 >= 0) && (r1 < 30) && nconsts1.contains_key(k1)) {
                map_put(nconsts1, r1, nconsts1.get(k1))
            } else {
                nconsts1
            };
            if (al_truthy(&(fixnump(r2))) && (r2 >= 0) && (r2 < 30) && m1.contains_key(k2)) {
                map_put(m1, r2, m1.get(k2))
            } else {
                m1
            }
        } else {
            nconsts1
        }
    } else if __xar_case_k == sym("adr-lbl-add") {
        if ((xav_i3(ins) == 4) &&
            al_truthy(&(fixnump(xav_i1(ins)))) &&
            (xav_i1(ins) >= 0) &&
            (xav_i1(ins) < 30) &&
            stringp(xav_i2(ins)) &&
            al_truthy(&(xav_sclo_lbl_p(xav_i2(ins))))) {
            let ls = xav_sclo_code_lbls(xav_i2(ins));
            let fe = al_at(ctx, 5);
            let sums = al_at(al_at(ctx, 9), 0);
            let ok = if pairp(ls) {
                xav_list_fold(
                    (|a: bool, f: String| -> bool {
                        (if al_truthy(&(a)) { a } else { fe.contains_key(f) })
                    }),
                    None,
                    ls
                )
            } else {
                None
            };
            if (!al_truthy(&(ok))) {
                nconsts1
            } else {
                let sm = xav_list_fold(
                    (|m: i64, f: String| -> i64 {
                        let sv = al_map_get_or(sums, f, None);
                        if sv.is_none() {
                            m
                        } else {
                            (m | (al_at(sv, 5) & 1023))
                        }
                    }),
                    0,
                    ls
                );
                map_put(nconsts1, xav_i1(ins), al_wrap((-281474976711000 - sm)))
            }
        } else {
            nconsts1
        }
    } else {
        nconsts1
    }
}

/// Insert block id `b` into ascending deduplicated list `q` (O(1) on 1-2 element diamond frontiers, zero HAMT overhead).
pub fn xav_a64_sa_ins_blk(b: i64, q: Vec<Val>) -> Vec<Val> {
    if q.is_none() {
        vec![b]
    } else if (b == head(q)) {
        q
    } else if (b < head(q)) {
        cons(b, q)
    } else {
        cons(head(q), xav_a64_sa_ins_blk(b, tail(q)))
    }
}

/// Test whether GPR `r` (`0..28`) has its unboxed `nt5` bit (bits `30..58` of `tcm`) set.
pub fn xav_a64_tcm_nt5_p(tcm: i64, r: i64) -> bool {
    ((r >= 0) && ((r < 29) && (!(((tcm >> 30) & xav_bit(r)) == 0))))
}

/// Set or clear GPR `r`'s `nt5` bit (`30+r`) in packed `tcm` without altering low 30 TC-derived bits.
pub fn xav_a64_tcm_set_nt5(tcm: i64, r: i64, on: bool) -> i64 {
    if ((r < 0) || (r >= 29)) {
        tcm
    } else {
        let b = al_wrap((1 << (al_wrap((30 + r)) & 63)));
        if al_truthy(&(on)) {
            (tcm | b)
        } else {
            (tcm & (b ^ 576460752303423487))
        }
    }
}

/// Compute 5-bit non-zero lane mask of a 60-bit packed 5x12-bit provenance word `w` in O(1) without loops.
// local
fn xav_a64_p5_nz(w: i64) -> i64 {
    if (w == 0) {
        0
    } else {
        ((if ((w & 4095) == 0) { 0 } else { 1 }) | ((if ((w & 16773120) == 0) { 0 } else { 2 }) | ((if ((w & 68702699520) == 0) { 0 } else { 4 }) | ((if ((w & 281406257233920) == 0) { 0 } else { 8 }) | (if ((w & 1152640029630136320) == 0) { 0 } else { 16 })))))
    }
}

/// Compute 29-bit mask of GPRs `0..28` with non-zero provenance in packed summary state `sv` in O(1).
// local
fn xav_a64_sa_nz29(sv: Vec<Val>, _r: i64, _acc: i64) -> i64 {
    (xav_a64_p5_nz(al_at(sv, 0)) | (al_wrap((xav_a64_p5_nz(al_at(sv, 1)) << 5)) | (al_wrap((xav_a64_p5_nz(al_at(sv, 2)) << 10)) | (al_wrap((xav_a64_p5_nz(al_at(sv, 3)) << 15)) | (al_wrap((xav_a64_p5_nz(al_at(sv, 4)) << 20)) | al_wrap(((xav_a64_p5_nz(al_at(sv, 5)) & 15) << 25)))))))
}

/// Join packed `tcm` (`bits 0..29` = OR of TC-derived GPRs; `bits 30..58` = `nt5` intersection with clean-reg vacuity).
pub fn xav_a64_tcm_join(ov: Vec<Val>, sv: Vec<Val>) -> i64 {
    let ta = al_at(ov, 10);
    let tb = al_at(sv, 10);
    let tlo = ((ta & 1073741823) | (tb & 1073741823));
    let na = (ta >> 30);
    let nb = (tb >> 30);
    if (na == nb) {
        (tlo | al_wrap((na << 30)))
    } else {
        let nza = xav_a64_sa_nz29(ov, 0, 0);
        let nzb = xav_a64_sa_nz29(sv, 0, 0);
        let nj = ((na | (nza ^ 536870911)) & (nb | (nzb ^ 536870911)));
        (tlo | al_wrap((nj << 30)))
    }
}

/// Update `sp-off` across `movk d imm hw` (maintaining 48-bit `x1` constant in key `390`).
pub fn xav_a64_sa_movk_spoff(ins: Vec<Val>, d: Val, sp_off: Val) -> Val {
    let so0 = (if sp_off.is_none() { None } else { xav_a64_spoff_del(sp_off, d) });
    if ((d == 1) && (!sp_off.is_none()) && sp_off.contains_key(390) && (xav_i3(ins) <= 2)) {
        let ok = sp_off.get(390);
        let hw = xav_i3(ins);
        let lo = (ok & 281474976710655);
        let nk = ((lo & (al_wrap((65535 << (al_wrap((hw * 16)) & 63))) ^ 281474976710655)) | al_wrap((xav_i2(ins) << (al_wrap((hw * 16)) & 63))));
        map_put((if so0.is_none() { HashMap::new() } else { so0 }), 390, nk)
    } else {
        so0
    }
}

/// Compute updated `nt5` bit for `d` on a 2-source ALU/csel op (preserving `nt5` on `csel` when both operands are clean
/// or `nt5`), returning updated packed `tcm`.
pub fn xav_a64_sa_csel_tcm(op: Symbol, d: i64, s1: Val, s2: Val, p0: i64, p1: i64, p2: i64, p3: i64, p4: i64, p5: i64, nt: i64) -> i64 {
    let on = if al_eq(op, sym("csel")) {
        if al_truthy(&(if (xav_a64_p_get(s1, p0, p1, p2, p3, p4, p5) == 0) {
                true
            } else {
                (if al_truthy(&(fixnump(s1))) { xav_a64_tcm_nt5_p(nt, s1) } else { None })
            })) {
            if (xav_a64_p_get(s2, p0, p1, p2, p3, p4, p5) == 0) {
                true
            } else {
                (if al_truthy(&(fixnump(s2))) { xav_a64_tcm_nt5_p(nt, s2) } else { None })
            }
        } else {
            None
        }
    } else {
        None
    };
    xav_a64_tcm_set_nt5(nt, d, on)
}

/// Update `tcm` across a 1-source ALU op (`mov-rr`, `and-bm`, `add-i`, etc.), preserving low TC bits and high `nt5` bits.
pub fn xav_a64_sa_alu1_tcm(op: Symbol, ins: Vec<Val>, d: i64, sr: Val, v: i64, is_bm: bool, tcm: i64) -> i64 {
    let db = xav_bit(d);
    let k = (db ^ 2147483647);
    let sb = (if (al_truthy(&(fixnump(sr))) && (sr >= 0) && (sr < 31)) { xav_bit(sr) } else { 0 });
    let nt0 = (((tcm & 1073741823) & k) | (268435456 | (tcm & 576460751229681664)));
    let nt1 = (if ((!(((tcm & 1073741823) & sb) == 0)) && (!al_truthy(&(is_bm)))) { (nt0 | db) } else { nt0 });
    xav_a64_tcm_set_nt5(nt1, d, al_or(
        if al_eq(op, sym("mov-rr")) {
            (if al_truthy(&(fixnump(sr))) { xav_a64_tcm_nt5_p(tcm, sr) } else { None })
        } else {
            None
        },
        || ((al_eq(op, sym("and-bm")) && ((xav_i3(ins) == 61) && (xav_i4(ins) == 60))) || (v == 0))
    ))
}

/// Refine `sp-off` after a 1-source ALU op: record 48-bit `x1` constant on `mov-rr 1 sr`.
pub fn xav_a64_sa_alu1_spoff(op: Symbol, imap: Vec<Val>, i: i64, d: Val, sr: Val, so1a: Val) -> Val {
    if (al_eq(op, sym("mov-rr")) && (d == 1) && al_truthy(&(fixnump(sr))) && (sr >= 0) && (sr < 30)) {
        let k1 = xav_a64_sa_find_k48(imap, al_wrap((i - 1)), (if (al_wrap((i - 12)) > 0) { al_wrap((i - 12)) } else { 0 }), sr);
        if al_truthy(&(xav_a64_k48_p(k1))) {
            map_put((if so1a.is_none() { HashMap::new() } else { so1a }), 390, k1)
        } else {
            so1a
        }
    } else {
        so1a
    }
}

/// Advance the AArch64 unwritten stack byte set (state slot 32, entry-SP-relative ascending disjoint ranges via `xav-us-*`):
/// lowering sp adds newly allocated bytes as unwritten, raising sp drops freed bytes, `stp-pre` writes `[nsp, nsp+16)`
/// (except the frame-record and catch-top spills, which stay protected separately) and any own-frame store cuts its span.
pub fn xav_a64_step_us(ins: Vec<Val>, st: Vec<Val>, nsp: i64) -> Val {
    let op = head(ins);
    let old_sp = al_at(st, 0);
    let u0 = al_at(st, 32);
    if (al_eq(op, sym("stp-pre")) && (xav_i3(ins) == 31)) {
        let u1 = if (al_wrap((nsp + 16)) < old_sp) {
            xav_us_add(u0, al_wrap((nsp + 16)), old_sp, None)
        } else {
            u0
        };
        if ((ins == vec![sym("stp-pre"), 29, 30, 31, -2]) || (ins == vec![sym("stp-pre"), 9, 30, 31, -2])) {
            u1
        } else {
            xav_us_cut(u1, nsp, al_wrap((nsp + 16)))
        }
    } else if (nsp < old_sp) {
        xav_us_add(u0, nsp, old_sp, None)
    } else if (nsp > old_sp) {
        xav_us_drop_below(u0, nsp)
    } else if u0.is_none() {
        None
    } else {
        let __xar_case_k = op;
        if __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") {
            let (_s, base, lo, hi) = xav_a64_store_span(ins);
            let (is_stk, boff) = xav_a64_stk_base_off(base, st);
            if al_truthy(&(is_stk)) {
                xav_us_cut(u0, al_wrap((boff + lo)), al_wrap((boff + hi)))
            } else {
                u0
            }
        } else {
            u0
        }
    }
}

/// Update `sp-off` across `ldp-off r1 r2 29 off` for spilled `4000+off` (`xstr_*` / `xba_dfk_*`) markers.
pub fn xav_a64_sa_ldp_spoff(op: Symbol, ins: Vec<Val>, so0: Val, sp_off: Val) -> Val {
    if (al_eq(op, sym("ldp-off")) &&
        (!sp_off.is_none()) &&
        (xav_i3(ins) == 29) &&
        al_truthy(&(fixnump(xav_i4(ins)))) &&
        (xav_i4(ins) < 0) &&
        (xav_i4(ins) >= -125)) {
        let o1 = al_wrap((8 * xav_i4(ins)));
        let o2 = al_wrap((o1 + 8));
        let k1 = al_wrap((4000 + o1));
        let k2 = al_wrap((4000 + o2));
        let r1 = xav_i1(ins);
        let r2 = xav_i2(ins);
        let s1 = if (al_truthy(&(fixnump(r1))) && (r1 >= 0) && (r1 < 30) && sp_off.contains_key(k1)) {
            map_put((if so0.is_none() { HashMap::new() } else { so0 }), al_wrap((300 + r1)), sp_off.get(k1))
        } else {
            so0
        };
        if (al_truthy(&(fixnump(r2))) && (r2 >= 0) && (r2 < 30) && sp_off.contains_key(k2)) {
            map_put((if s1.is_none() { HashMap::new() } else { s1 }), al_wrap((300 + r2)), sp_off.get(k2))
        } else {
            s1
        }
    } else {
        so0
    }
}

/// Update `(values sp-off spm tcm)` across a single-register load `(ldur-x/ldr-x/...)` into `d` from `(b, off)`,
/// preserving `100+d` alias slots (only when `has-wr`), `4000+off` `xstr_*` spills, and `380` `may-t5 == 0` spills.
pub fn xav_a64_sa_ld_spoff(op: Symbol, ins: Vec<Val>, d: i64, off: i64, sp_off: Val, spm1a: i64, tcm1a: i64, has_wr: bool) -> (Val, i64, i64) {
    let is_x = ((al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x"))) && (xav_i2(ins) == 29));
    let so0 = (if sp_off.is_none() { None } else { xav_a64_spoff_del(sp_off, d) });
    let so1a = if (al_truthy(&(has_wr)) && al_truthy(&(is_x)) && (d < 19) && (off < 0)) {
        map_put((if so0.is_none() { HashMap::new() } else { so0 }), al_wrap((100 + d)), off)
    } else {
        so0
    };
    let so1 = if (al_truthy(&(is_x)) &&
            (off < 0) &&
            (off >= -1000) &&
            (!sp_off.is_none()) &&
            sp_off.contains_key(al_wrap((4000 + off)))) {
        map_put((if so1a.is_none() { HashMap::new() } else { so1a }), al_wrap((300 + d)), sp_off.get(al_wrap((4000 + off))))
    } else {
        so1a
    };
    let hit380 = if al_truthy(&(is_x)) {
        ((!sp_off.is_none()) && (sp_off.contains_key(380) && (off == sp_off.get(380))))
    } else {
        None
    };
    let tcm1 = xav_a64_tcm_set_nt5(tcm1a, d, hit380);
    let spm1 = (if (al_truthy(&(hit380)) && (d == 0)) { (spm1a | 8796093022208) } else { (if (al_truthy(&(hit380)) && (d == 1)) { (spm1a | 17592186044416) } else { spm1a }) });
    (so1, spm1, tcm1)
}

/// Update `tcm[30..58]` across `(ldp-off/ldp-post r1 r2 b imm)`, clearing overwritten `r1`/`r2` bits and restoring `380`.
pub fn xav_a64_sa_ldp_tcm(op: Symbol, r1: i64, r2: i64, b: i64, off: i64, sp_off: Val, tcm0: i64) -> i64 {
    let t1 = xav_a64_tcm_set_nt5(xav_a64_tcm_set_nt5(tcm0, r1, None), r2, None);
    if (al_eq(op, sym("ldp-off")) && (b == 29) && (!sp_off.is_none()) && sp_off.contains_key(380)) {
        if (sp_off.get(380) == off) {
            xav_a64_tcm_set_nt5(t1, r1, true)
        } else if (sp_off.get(380) == al_wrap((off + 8))) {
            xav_a64_tcm_set_nt5(t1, r2, true)
        } else {
            t1
        }
    } else {
        t1
    }
}

/// Scan backward from `j` down to `s` (stopping at any label, call, or write to `x1`) to find a spill `(stur-x 1 29 off)`
/// matching `off < 0` so a `:ok`/`:err` MV-discriminant clearing `x1` also clears its spilled frame copy.
pub fn xav_a64_sa_find_x1_spill(imap: Vec<Val>, s: i64, j: i64) -> i64 {
    if (j < s) {
        0
    } else {
        let ins = al_at(imap, j);
        let op = head(ins);
        if ((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) &&
            (xav_i1(ins) == 1) &&
            (xav_i2(ins) == 29) &&
            al_truthy(&(fixnump(xav_i3(ins)))) &&
            (xav_i3(ins) < 0)) {
            xav_i3(ins)
        } else if (al_eq(op, sym("lbl")) ||
            al_eq(op, sym("bl")) ||
            al_eq(op, sym("blr")) ||
            al_eq(op, sym("b")) ||
            al_eq(op, sym("br")) ||
            al_eq(op, sym("ret"))) {
            0
        } else if (!((xav_a64_gpr_write_mask(ins) & 2) == 0)) {
            0
        } else {
            xav_a64_sa_find_x1_spill(imap, s, al_wrap((j - 1)))
        }
    }
}

/// Apply callee summary `sv` (returns, FP, TC-out, store sinks) to caller's provenance state, or runtime field-reader mask
/// `rt-pm`; when `staged-p` holds (`rt_call_clo`, `rt_b_funcall`, `rt_b_apply`), GPR args come from `sp-staged`.
pub fn xav_a64_sa_call_effect(sv: Val, rt_pm: i64, p0: i64, p1: i64, fp0: i64, fp1: i64, fph: i64, tc: Val, staged_p: bool, sp_staged: i64, tc_probe: i64) -> (i64, i64, i64, i64, i64, Val, i64, i64) {
    let d815 = (fp1 & 1152640029630136320);
    if (!(rt_pm == 0)) {
        (xav_a64_sa_apply_dep(rt_pm, p0, p1, 0, 0), 0, 0, d815, 0, tc, 0, 0)
    } else if sv.is_none() {
        (0, 0, 0, d815, 0, tc, 0, 0)
    } else {
        let afp = xav_a64_fp_caller_union(fp0, fp1, fph);
        let tr_raw = (if (sv.len() >= 8) { al_at(sv, 7) } else { 8589934591 });
        let tcrd = ((tr_raw & 8589934591) | al_wrap((((tr_raw >> 51) & 255) << 51)));
        let tsink = xav_a64_sa_tsink_mask(tr_raw);
        let (atc, ptcr) = xav_a64_sa_tc_arg_for(tc, tcrd, 0, 0, tc_probe);
        let (atc_st, _ps) = (if (tsink == tcrd) { (atc, ptcr) } else { xav_a64_sa_tc_arg_for(tc, tsink, 0, 0, tc_probe) });
        let gen = al_at(sv, 0);
        let g0 = al_at(sv, 1);
        let g1 = al_at(sv, 2);
        let f0 = al_at(sv, 3);
        let f1 = al_at(sv, 4);
        let meta = al_at(sv, 5);
        let r0 = ((if ((gen & 1) == 0) { 0 } else { 1024 }) | xav_a64_sa_apply_dep((g0 & 1023), p0, p1, afp, atc));
        let r1 = ((if ((gen & 2) == 0) { 0 } else { 1024 }) | xav_a64_sa_apply_dep(((g0 >> 10) & 1023), p0, p1, afp, atc));
        let r2 = ((if ((gen & 4) == 0) { 0 } else { 1024 }) | xav_a64_sa_apply_dep(((g0 >> 20) & 1023), p0, p1, afp, atc));
        let r3 = ((if ((gen & 8) == 0) { 0 } else { 1024 }) | xav_a64_sa_apply_dep(((g0 >> 30) & 1023), p0, p1, afp, atc));
        let r4 = ((if ((gen & 16) == 0) { 0 } else { 1024 }) | xav_a64_sa_apply_dep((g1 & 1023), p0, p1, afp, atc));
        let r5 = ((if ((gen & 32) == 0) { 0 } else { 1024 }) | xav_a64_sa_apply_dep(((g1 >> 10) & 1023), p0, p1, afp, atc));
        let r6 = ((if ((gen & 64) == 0) { 0 } else { 1024 }) | xav_a64_sa_apply_dep(((g1 >> 20) & 1023), p0, p1, afp, atc));
        let r7 = ((if ((gen & 128) == 0) { 0 } else { 1024 }) | xav_a64_sa_apply_dep(((g1 >> 30) & 1023), p0, p1, afp, atc));
        let np0 = (r0 | (al_wrap((r1 << 12)) | (al_wrap((r2 << 24)) | (al_wrap((r3 << 36)) | al_wrap((r4 << 48))))));
        let np1 = (r5 | (al_wrap((r6 << 12)) | al_wrap((r7 << 24))));
        let d0 = ((if ((gen & 256) == 0) { 0 } else { 1024 }) | xav_a64_sa_apply_dep((f0 & 1023), p0, p1, afp, atc));
        let d1 = ((if ((gen & 512) == 0) { 0 } else { 1024 }) | xav_a64_sa_apply_dep(((f0 >> 10) & 1023), p0, p1, afp, atc));
        let d2 = ((if ((gen & 1024) == 0) { 0 } else { 1024 }) | xav_a64_sa_apply_dep(((f0 >> 20) & 1023), p0, p1, afp, atc));
        let d3 = ((if ((gen & 2048) == 0) { 0 } else { 1024 }) | xav_a64_sa_apply_dep(((f0 >> 30) & 1023), p0, p1, afp, atc));
        let d4 = ((if ((gen & 4096) == 0) { 0 } else { 1024 }) | xav_a64_sa_apply_dep((f1 & 1023), p0, p1, afp, atc));
        let d5 = ((if ((gen & 8192) == 0) { 0 } else { 1024 }) | xav_a64_sa_apply_dep(((f1 >> 10) & 1023), p0, p1, afp, atc));
        let d6 = ((if ((gen & 16384) == 0) { 0 } else { 1024 }) | xav_a64_sa_apply_dep(((f1 >> 20) & 1023), p0, p1, afp, atc));
        let d7 = ((if ((gen & 32768) == 0) { 0 } else { 1024 }) | xav_a64_sa_apply_dep(((f1 >> 30) & 1023), p0, p1, afp, atc));
        let nfp0 = (d0 | (al_wrap((d1 << 12)) | (al_wrap((d2 << 24)) | (al_wrap((d3 << 36)) | al_wrap((d4 << 48))))));
        let fhi_g = ((gen >> 24) & 65535);
        let fhi_m = ((meta >> 30) & 65535);
        let fhi_p = xav_a64_sa_apply_dep(((meta >> 20) & 1023), p0, p1, afp, atc);
        let fhi_v = ((if (fhi_g == 0) { 0 } else { 1024 }) | fhi_p);
        let nfph = (fhi_g | (if (fhi_p == 0) { 0 } else { fhi_m }));
        let nfp1 = (d5 | (al_wrap((d6 << 12)) | (al_wrap((d7 << 24)) | (al_wrap((fhi_v << 36)) | d815))));
        let tcv = ((if ((gen & 1099511627776) == 0) { 0 } else { 1024 }) | xav_a64_sa_apply_dep(((meta >> 10) & 1023), p0, p1, afp, atc));
        let ntc = xav_a64_sa_tc_or_unk(tc, tcv);
        let m10 = (meta & 1023);
        let nstin0 = if al_truthy(&(staged_p)) {
            (sp_staged | xav_a64_sa_apply_dep((m10 & 768), 0, 0, afp, atc_st))
        } else {
            xav_a64_sa_apply_dep(m10, p0, p1, afp, atc_st)
        };
        let nstin = ((nstin0 & 1023) | (if ((nstin0 & 2048) == 0) { 0 } else { 512 }));
        let ptcr1 = (if ((nstin0 & 2048) == 0) { ptcr } else { (ptcr | 4294967296) });
        (np0, np1, nfp0, nfp1, nfph, ntc, nstin, ptcr1)
    }
}

/// Remove `r` (its literal marker `300+r`, upper bound `500+r`, `cset` flag `5000`, and any `100+r` / `100+k -> r` alias)
/// from `sp-off`.
pub fn xav_a64_spoff_del(so: Val, r: i64) -> Val {
    if so.is_none() {
        None
    } else {
        let s0a = (if so.contains_key(al_wrap((300 + r))) { map_del(so, al_wrap((300 + r))) } else { so });
        let s0b0 = (if s0a.contains_key(al_wrap((500 + r))) { map_del(s0a, al_wrap((500 + r))) } else { s0a });
        let s0b1 = if (!s0b0.contains_key(5030)) {
            s0b0
        } else {
            al_map_fold((|m: HashMap<Val, Val>, k: i64, v: i64| -> HashMap<Val, Val> {
                if ((k >= 5000) && (k < 5030) && ((r == al_wrap((k - 5000))) || (r == ((v >> 12) & 31)))) {
                    map_del(m, k)
                } else {
                    m
                }
            }), s0b0, s0b0)
        };
        let s0b = (if (r == 1) { (if s0b1.contains_key(390) { map_del(s0b1, 390) } else { s0b1 }) } else { s0b1 });
        let s0c = if (s0b.contains_key(391) && s0b.contains_key(392)) {
            {
                let rm = s0b.get(392);
                let rb = xav_bit(r);
                if (r == al_map_get_or(s0b, 393, 1)) {
                    map_del(map_del((if s0b.contains_key(393) { map_del(s0b, 393) } else { s0b }), 391), 392)
                } else if (!((rm & rb) == 0)) {
                    let rm1 = (rm & (rb ^ 1073741823));
                    if (rm1 == 0) {
                        map_del(map_del((if s0b.contains_key(393) { map_del(s0b, 393) } else { s0b }), 391), 392)
                    } else {
                        map_put(s0b, 392, rm1)
                    }
                } else {
                    s0b
                }
            }
        } else {
            s0b
        };
        let s1 = (if s0c.contains_key(r) { map_del(s0c, r) } else { s0c });
        let s2 = if ((r < 19) && s1.contains_key(al_wrap((100 + r)))) {
            map_del(s1, al_wrap((100 + r)))
        } else {
            s1
        };
        let s3 = if (r == 0) {
            map_del((if s2.contains_key(200) { map_del(s2, 200) } else { s2 }), 201)
        } else {
            s2
        };
        let s4 = if ((r >= 19) && (r <= 25)) {
            al_map_fold((|m: HashMap<Val, Val>, k: i64, v: i64| -> HashMap<Val, Val> {
                if ((k >= 100) && (k < 119) && (v == r)) {
                    map_del(m, k)
                } else {
                    m
                }
            }), s3, s3)
        } else {
            s3
        };
        if (s4.len() == 0) {
            None
        } else {
            s4
        }
    }
}

/// Drop `sp-off` alias keys (`100..200`) and spilled-marker keys (`3000..3999`, encoding `4000+off`) whose `x29` word
/// overlaps `[lo, hi)` (or every such key when `drop-all` is set for an unknown-offset frame alias).
pub fn xav_a64_spoff_inval_slot(so: Val, lo: i64, hi: i64, drop_all: bool) -> Val {
    if so.is_none() {
        None
    } else {
        let s1 = al_map_fold((|m: HashMap<Val, Val>, k: i64, v: i64| -> HashMap<Val, Val> {
            if ((k >= 3000) &&
                (k < 4000) &&
                (al_truthy(&(drop_all)) || ((al_wrap((k - 4000)) < hi) && (al_wrap((k - 3992)) > lo)))) {
                map_del(m, k)
            } else if ((k >= 100) &&
                (k < 210) &&
                (v < 0) &&
                (al_truthy(&(drop_all)) || ((v < hi) && (al_wrap((v + 8)) > lo)))) {
                map_del(m, k)
            } else {
                m
            }
        }), so, so);
        if (s1.len() == 0) {
            None
        } else {
            s1
        }
    }
}

/// Remove all registers in 30-bit mask `wm` (and caller-saved `100..118`/`200` on calls) from `sp-off`.
pub fn xav_a64_spoff_del_mask(so: Val, wm: i64) -> Val {
    if (so.is_none() || (wm == 0)) {
        so
    } else {
        let r = xav_a64_first_bit(wm, 0);
        xav_a64_spoff_del_mask(xav_a64_spoff_del(so, r), (wm & al_wrap((wm - 1))))
    }
}

/// Join two `sp-off` maps: exact agreement on offsets/markers and `max` on `500..529` unsigned upper bounds.
pub fn xav_a64_spoff_join(a: Val, b: Val) -> Val {
    if al_eq(a, b) {
        a
    } else if (a.is_none() || b.is_none()) {
        None
    } else {
        let m = al_map_fold((|acc: HashMap<Val, Val>, k: i64, v: i64| -> HashMap<Val, Val> {
            if (!b.contains_key(k)) {
                acc
            } else {
                let vb = b.get(k);
                if (vb == v) {
                    map_put(acc, k, v)
                } else if ((k >= 500) && (k < 530) && (v < 2147483648) && (vb < 2147483648)) {
                    map_put(acc, k, (if (v > vb) { v } else { vb }))
                } else {
                    acc
                }
            }
        }), HashMap::new(), a);
        if (m.len() == 0) {
            None
        } else {
            m
        }
    }
}

/// Extract the effective TC store-sink mask from summary slot `tr` (using probed `tsink[0..7]` when bit 41 is set,
/// probed `tsink[8..15]` when bit 50 is set, preserving high slot count `hi-n` in bits 51..58, and falling back otherwise).
pub fn xav_a64_sa_tsink_mask(tr: i64) -> i64 {
    let lo = (if (!((tr & 2199023255552) == 0)) { ((tr >> 33) & 255) } else { (tr & 255) });
    let hi = if (!((tr & 1125899906842624) == 0)) {
        al_wrap((((tr >> 42) & 255) << 8))
    } else {
        (tr & 65280)
    };
    let hn = al_wrap((((tr >> 51) & 255) << 51));
    (lo | (hi | (hn | (tr & 8589869056))))
}

/// Update `sp-off` across generic `stp-off` frame-slot spills for `380` (`may-t5 == 0` slot), only recording `380` when
/// the spilled register actually carries `gen` (bit 10) AND `nt5` in `tcm`.
pub fn xav_a64_sa_generic_spoff(op: Symbol, ins: Vec<Val>, sp_off: Val, tcm: i64, p0: i64, p1: i64, p2: i64, p3: i64, p4: i64, p5: i64) -> Val {
    if (al_eq(op, sym("stp-off")) &&
        (xav_i3(ins) == 29) &&
        al_truthy(&(fixnump(xav_i4(ins)))) &&
        (xav_i4(ins) < 0)) {
        let o1 = al_wrap((8 * xav_i4(ins)));
        let o2 = al_wrap((o1 + 8));
        let r1 = xav_i1(ins);
        let r2 = xav_i2(ins);
        let k2 = if al_truthy(&(fixnump(r2))) {
            if al_truthy(&(xav_a64_tcm_nt5_p(tcm, r2))) {
                (!((xav_a64_p_get(r2, p0, p1, p2, p3, p4, p5) & 1024) == 0))
            } else {
                None
            }
        } else {
            None
        };
        let k1 = if al_truthy(&(fixnump(r1))) {
            if al_truthy(&(xav_a64_tcm_nt5_p(tcm, r1))) {
                (!((xav_a64_p_get(r1, p0, p1, p2, p3, p4, p5) & 1024) == 0))
            } else {
                None
            }
        } else {
            None
        };
        if al_truthy(&(k2)) {
            map_put((if sp_off.is_none() { HashMap::new() } else { sp_off }), 380, o2)
        } else if al_truthy(&(k1)) {
            map_put((if sp_off.is_none() { HashMap::new() } else { sp_off }), 380, o1)
        } else if ((!sp_off.is_none()) &&
            sp_off.contains_key(380) &&
            ((sp_off.get(380) == o1) || (sp_off.get(380) == o2))) {
            map_del(sp_off, 380)
        } else {
            sp_off
        }
    } else {
        sp_off
    }
}

/// When `eq-p` holds after `(cmp-i r k)` with `0 <= r < 30` and `0 <= k < 4096`, `r` equals small integer `k` and cannot
/// hold any static label or pointer: clear `r`'s provenance and set `tcm`'s unboxed `nt5` bit `30+r`.
pub fn xav_a64_sa_eq_small_clear(st: Vec<Val>, imap: Vec<Val>, s: i64, i0: i64, eq_p: bool) -> Vec<Val> {
    if ((!al_truthy(&(eq_p))) || (i0 < al_wrap((s + 1)))) {
        st
    } else {
        let p1 = al_at(imap, al_wrap((i0 - 1)));
        if (al_eq(head(p1), sym("cmp-i")) &&
            al_truthy(&(fixnump(xav_i1(p1)))) &&
            (xav_i1(p1) >= 0) &&
            (xav_i1(p1) < 30) &&
            al_truthy(&(fixnump(xav_i2(p1)))) &&
            (xav_i2(p1) >= 0) &&
            (xav_i2(p1) < 4096)) {
            let r = xav_i1(p1);
            if ((xav_a64_p_get(r, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), al_at(st, 4), al_at(st, 5)) == 0) &&
                al_truthy(&(xav_a64_tcm_nt5_p(al_at(st, 10), r)))) {
                st
            } else {
                let (q0, q1, q2, q3, q4, q5) = xav_a64_p_set(
    r,
    0,
    al_at(st, 0),
    al_at(st, 1),
    al_at(st, 2),
    al_at(st, 3),
    al_at(st, 4),
    al_at(st, 5)
);
                vec![
                    q0,
                    q1,
                    q2,
                    q3,
                    q4,
                    q5,
                    al_at(st, 6),
                    al_at(st, 7),
                    al_at(st, 8),
                    al_at(st, 9),
                    xav_a64_tcm_set_nt5(al_at(st, 10), r, true),
                    al_at(st, 11),
                    al_at(st, 12),
                    al_at(st, 13),
                    al_at(st, 14),
                    al_at(st, 15),
                    al_at(st, 16)
                ]
            }
        } else {
            st
        }
    }
}

/// Check whether every caller GPR `0..7` carrying `gen` (bit 10) into callee `dep0` (`0..1023`) has `nt5` set in `tcm`
/// (and neither FP nor TC `gen` enters `dep0`), so a callee with `may-t15 == 0` preserves `may-t15 == 0` on its result.
pub fn xav_a64_sa_in_nt5_p(dep0: i64, p0: i64, p1: i64, fp0: i64, fp1: i64, fph: i64, tc: Val, tcm: i64) -> bool {
    if (((!((dep0 & 256) == 0)) && (!((xav_a64_fp_caller_union(fp0, fp1, fph) & 1024) == 0))) ||
        ((!((dep0 & 512) == 0)) && (!((xav_a64_sa_tc_out(tc) & 1024) == 0)))) {
        None
    } else {
        let d8 = (dep0 & 255);
        let nm = (tcm >> 30);
        if (d8 == 0) {
            true
        } else {
            (
                (((d8 & 1) == 0) || (((p0 & 1024) == 0) || (!((nm & 1) == 0)))) &&
                (
                    (((d8 & 2) == 0) || ((((p0 >> 12) & 1024) == 0) || (!((nm & 2) == 0)))) &&
                    (
                        (((d8 & 4) == 0) || ((((p0 >> 24) & 1024) == 0) || (!((nm & 4) == 0)))) &&
                        (
                            (((d8 & 8) == 0) || ((((p0 >> 36) & 1024) == 0) || (!((nm & 8) == 0)))) &&
                            (
                                (((d8 & 16) == 0) || ((((p0 >> 48) & 1024) == 0) || (!((nm & 16) == 0)))) &&
                                (
                                    (((d8 & 32) == 0) || (((p1 & 1024) == 0) || (!((nm & 32) == 0)))) &&
                                    (
                                        (((d8 & 64) == 0) || ((((p1 >> 12) & 1024) == 0) || (!((nm & 64) == 0)))) &&
                                        (((d8 & 128) == 0) || ((((p1 >> 24) & 1024) == 0) || (!((nm & 128) == 0))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        }
    }
}

/// Compute 30-bit mask of GPRs `0..29` whose bit 10 (`gen`) is set in packed summary state `sv`.
// local
fn xav_a64_sa_gen30(sv: Vec<Val>, r: i64, acc: i64) -> i64 {
    if (r >= 30) {
        acc
    } else {
        let v = xav_a64_p_get(r, al_at(sv, 0), al_at(sv, 1), al_at(sv, 2), al_at(sv, 3), al_at(sv, 4), al_at(sv, 5));
        xav_a64_sa_gen30(sv, al_wrap((r + 1)), (if ((v & 1024) == 0) { acc } else { (acc | xav_bit(r)) }))
    }
}

/// Compute preserved `392` mask for `(k, rm, dr)` from one side against the other side's `(g-oth, h0-oth, x0-oth, h1-oth, x1-oth, p1-oth, so-oth)`.
// local
fn xav_a64_sa_x1d_keep(k: i64, rm: i64, dr: i64, g_oth: i64, h0_oth: bool, x0_oth: i64, h1_oth: bool, p1_oth: bool, so_oth: Val) -> i64 {
    if al_truthy(&(if (dr == 0) {
        (if al_truthy(&(h0_oth)) { (x0_oth == k) } else { None })
    } else {
        if (dr == 1) {
            (if al_truthy(&(h1_oth)) { (so_oth.get(390) == k) } else { None })
        } else {
            None
        }
    })) {
        rm
    } else if (al_truthy(&(p1_oth)) && (so_oth.get(391) == k) && (al_map_get_or(so_oth, 393, 1) == dr)) {
        (rm & (so_oth.get(392) | (g_oth ^ 1073741823)))
    } else {
        (rm & (g_oth ^ 1073741823))
    }
}

/// Preserve or create `x0`/`x1`-discriminant diamond correlation `(391 -> k-err, 392 -> gen-rm, 393 -> dreg)` in
/// `sp-off` across a summary CFG join of `ov` and `sv` (`soj` = key-wise join; a triple whose `393` disagreed is dropped).
pub fn xav_a64_sa_merge_x1d(soj: Val, soa: Val, sob: Val, ov: Vec<Val>, sv: Vec<Val>) -> Val {
    let so0 = if ((!soj.is_none()) && soj.contains_key(392) && (!soj.contains_key(393))) {
        {
            let m = map_del((if soj.contains_key(391) { map_del(soj, 391) } else { soj }), 392);
            if (m.len() == 0) {
                None
            } else {
                m
            }
        }
    } else {
        soj
    };
    let h0a = xav_a64_k48_p(al_at(ov, 16));
    let h0b = xav_a64_k48_p(al_at(sv, 16));
    let h1a = ((!soa.is_none()) && soa.contains_key(390));
    let h1b = ((!sob.is_none()) && sob.contains_key(390));
    let p1a = ((!soa.is_none()) && (soa.contains_key(391) && soa.contains_key(392)));
    let p1b = ((!sob.is_none()) && (sob.contains_key(391) && sob.contains_key(392)));
    if ((!(al_truthy(&(h0a)) ||
            al_truthy(&(h0b)) ||
            al_truthy(&(h1a)) ||
            al_truthy(&(h1b)) ||
            al_truthy(&(p1a)) ||
            al_truthy(&(p1b)))) ||
        (al_truthy(&(h0a)) && al_truthy(&(h0b)) && (al_at(ov, 16) == al_at(sv, 16)))) {
        so0
    } else {
        let ga = xav_a64_sa_gen30(ov, 0, 0);
        let gb = xav_a64_sa_gen30(sv, 0, 0);
        let ra = (ga & (gb ^ 1073741823));
        let rb = (gb & (ga ^ 1073741823));
        let ka = if al_truthy(&(p1a)) {
            {
                let k = soa.get(391);
                let dr = al_map_get_or(soa, 393, 1);
                let rm = if ((dr == 0) && al_truthy(&(h0a)) && (al_at(ov, 16) == k)) {
                    (soa.get(392) | ga)
                } else {
                    soa.get(392)
                };
                xav_a64_sa_x1d_keep(k, rm, dr, gb, h0b, al_at(sv, 16), h1b, p1b, sob)
            }
        } else {
            0
        };
        let kb = if (al_truthy(&(p1b)) && (ka == 0)) {
            {
                let k = sob.get(391);
                let dr = al_map_get_or(sob, 393, 1);
                let rm = if ((dr == 0) && al_truthy(&(h0b)) && (al_at(sv, 16) == k)) {
                    (sob.get(392) | gb)
                } else {
                    sob.get(392)
                };
                xav_a64_sa_x1d_keep(k, rm, dr, ga, h0a, al_at(ov, 16), h1a, p1a, soa)
            }
        } else {
            0
        };
        let base = (if so0.is_none() { HashMap::new() } else { so0 });
        if (ka > 0) {
            map_put(map_put(map_put(base, 391, soa.get(391)), 392, ka), 393, al_map_get_or(soa, 393, 1))
        } else if (kb > 0) {
            map_put(map_put(map_put(base, 391, sob.get(391)), 392, kb), 393, al_map_get_or(sob, 393, 1))
        } else if (al_truthy(&(h0a)) && (ra > 0) && ((!al_truthy(&(h0b))) || (rb == 0) || (!((ra & 2) == 0)))) {
            map_put(map_put(map_put(base, 391, al_at(ov, 16)), 392, ra), 393, 0)
        } else if (al_truthy(&(h0b)) && (rb > 0)) {
            map_put(map_put(map_put(base, 391, al_at(sv, 16)), 392, rb), 393, 0)
        } else if (al_truthy(&(h0a)) && (ra > 0)) {
            map_put(map_put(map_put(base, 391, al_at(ov, 16)), 392, ra), 393, 0)
        } else if (al_truthy(&(h1a)) && (ra > 0) && (rb == 0)) {
            map_put(map_put(map_put(base, 391, soa.get(390)), 392, ra), 393, 1)
        } else if (al_truthy(&(h1b)) && (rb > 0) && (ra == 0)) {
            map_put(map_put(map_put(base, 391, sob.get(390)), 392, rb), 393, 1)
        } else {
            so0
        }
    }
}

/// Drop ONLY the high half (`clo-gen`, bits 30..59) of `sa-m` for register `r` (0..29) on `st`, keeping low `sa-m` intact.
pub fn xav_a64_st_drop_hi(st: Vec<Val>, r: i64) -> Vec<Val> {
    if ((r < 0) || (r >= 30)) {
        st
    } else {
        let sa = al_at(st, 25);
        let b = xav_bit(al_wrap((r + 30)));
        if ((sa & b) == 0) {
            st
        } else {
            map_put(xav_a64_st_clone(st), 25, (sa & (b ^ 1152921504606846975)))
        }
    }
}

/// When `imap[s..i0]` ends in `(and-bm t r 0 2) (cmp-i t k) (bcond "eq"/"ne" _)` testing `(r & 7) == k`, return
/// `(values r k)`; else `(values -1 -1)`.
/// Scan backward up to 4 instructions from `j` (stopping at any label, call, or write to `tr`/`src`) to find
/// `(and-bm tr src 0 2)` feeding `(cmp-i tr k) (bcond ...)`.
// local
fn xav_a64_find_tag_and(imap: Vec<Val>, s: i64, j: i64, tr: i64, rem: i64) -> i64 {
    if ((j < s) || (rem < 0)) {
        -1
    } else {
        let ins = al_at(imap, j);
        let op = head(ins);
        if (al_eq(op, sym("and-bm")) &&
            (xav_i1(ins) == tr) &&
            (xav_i3(ins) == 0) &&
            (xav_i4(ins) == 2) &&
            al_truthy(&(fixnump(xav_i2(ins))))) {
            xav_i2(ins)
        } else if (al_eq(op, sym("lbl")) ||
            al_eq(op, sym("bl")) ||
            al_eq(op, sym("blr")) ||
            al_eq(op, sym("b")) ||
            al_eq(op, sym("br")) ||
            al_eq(op, sym("ret"))) {
            -1
        } else if (!((xav_a64_gpr_write_mask(ins) & xav_bit(tr)) == 0)) {
            -1
        } else {
            let sr = xav_a64_find_tag_and(imap, s, al_wrap((j - 1)), tr, al_wrap((rem - 1)));
            if ((sr >= 0) && ((xav_a64_gpr_write_mask(ins) & xav_bit(sr)) == 0)) {
                sr
            } else {
                -1
            }
        }
    }
}

/// If `(at imap i0)` is a `bcond` preceded by `(cmp-i tr k)` whose `tr` comes from `(and-bm tr src 0 2)` within 4
/// straight-line instructions (allowing fallthrough `bcond` with no intervening `lbl`, call, or write to `tr`/`src`),
/// return `(values src k)`, else `(values -1 -1)`.
pub fn xav_a64_tag_test_info(imap: Vec<Val>, s: i64, i0: i64) -> (i64, i64) {
    if (i0 < al_wrap((s + 1))) {
        (-1, -1)
    } else {
        let p1 = al_at(imap, al_wrap((i0 - 1)));
        if (al_eq(head(p1), sym("cmp-i")) &&
            al_truthy(&(fixnump(xav_i1(p1)))) &&
            (xav_i1(p1) >= 0) &&
            (xav_i1(p1) < 30) &&
            al_truthy(&(fixnump(xav_i2(p1))))) {
            let sr = xav_a64_find_tag_and(imap, 0, al_wrap((i0 - 2)), xav_i1(p1), 4);
            if (sr >= 0) {
                (sr, xav_i2(p1))
            } else {
                (-1, -1)
            }
        } else {
            (-1, -1)
        }
    }
}

/// Per-register `sa-m` (both halves) reload transfer for `ldp-off` / `ldp-post` so taint on one 8-byte stack/TC word
/// never smears onto its pair neighbor and `eslots` bit 16 restores into `hi` half.
pub fn xav_a64_step_sa_ldp(ins: Vec<Val>, st: Vec<Val>, sa0: i64, sa: i64, hi0: i64, hi: i64, w30: i64) -> i64 {
    let op = head(ins);
    let b = xav_i3(ins);
    let bb = (if ((b >= 0) && (b < 30)) { xav_bit(b) } else { 0 });
    let nhi_b = (if (!((bb & hi) == 0)) { (hi0 | w30) } else { hi0 });
    if (!((bb & sa) == 0)) {
        ((sa0 | w30) | al_wrap((nhi_b << 30)))
    } else {
        let r1 = xav_i1(ins);
        let r2 = xav_i2(ins);
        let m1 = (if ((r1 >= 0) && (r1 < 30)) { xav_bit(r1) } else { 0 });
        let m2 = (if ((r2 >= 0) && (r2 < 30)) { xav_bit(r2) } else { 0 });
        let off = (if al_eq(op, sym("ldp-off")) { al_wrap((8 * xav_i4(ins))) } else { 0 });
        let (is_stk, boff) = xav_a64_stk_base_off(b, st);
        if al_truthy(&(is_stk)) {
            let lo = al_wrap((boff + off));
            let es = al_at(st, 23);
            let s1 = if (lo < al_at(st, 0)) {
                true
            } else {
                xav_a64_word_bit_overlap_p(es, lo, al_wrap((lo + 8)), 2)
            };
            let s2 = if (al_wrap((lo + 8)) < al_at(st, 0)) {
                true
            } else {
                xav_a64_word_bit_overlap_p(es, al_wrap((lo + 8)), al_wrap((lo + 16)), 2)
            };
            let h1 = xav_a64_word_bit_overlap_p(es, lo, al_wrap((lo + 8)), 16);
            let h2 = xav_a64_word_bit_overlap_p(es, al_wrap((lo + 8)), al_wrap((lo + 16)), 16);
            ((sa0 | ((if al_truthy(&(s1)) { m1 } else { 0 }) | (if al_truthy(&(s2)) { m2 } else { 0 }))) | al_wrap(((nhi_b | ((if al_truthy(&(h1)) { m1 } else { 0 }) | (if al_truthy(&(h2)) { m2 } else { 0 }))) << 30)))
        } else {
            let (is_tc, toff) = xav_a64_tc_base_off(b, al_at(st, 14));
            if al_truthy(&(is_tc)) {
                let lo = al_wrap((toff + off));
                let tcf = al_at(st, 24);
                let sent = tcf.contains_key(-16);
                let s1 = al_or(
                    xav_a64_word_bit_overlap_p(tcf, lo, al_wrap((lo + 8)), 2),
                    || (if al_truthy(&(sent)) { xav_a64_tc_wr_overlap_p(lo, al_wrap((lo + 8))) } else { None })
                );
                let s2 = al_or(
                    xav_a64_word_bit_overlap_p(tcf, al_wrap((lo + 8)), al_wrap((lo + 16)), 2),
                    || if al_truthy(&(sent)) {
                        xav_a64_tc_wr_overlap_p(al_wrap((lo + 8)), al_wrap((lo + 16)))
                    } else {
                        None
                    }
                );
                ((sa0 | ((if al_truthy(&(s1)) { m1 } else { 0 }) | (if al_truthy(&(s2)) { m2 } else { 0 }))) | al_wrap((nhi_b << 30)))
            } else {
                (sa0 | al_wrap((nhi_b << 30)))
            }
        }
    }
}

/// Evaluate a precomputed 6-element summary `sv` at a call site with caller's 10-bit `sa` input mask `in10` in O(1),
/// returning packed 41-bit `(g-ret-8 | (f-ret-32 << 8) | (tc-out << 40))`.
// local
fn xav_a64_sa_eval_sum(sv: Vec<Val>, in10: i64) -> i64 {
    let gen = al_at(sv, 0);
    if (in10 == 0) {
        gen
    } else {
        let g0 = al_at(sv, 1);
        let g1 = al_at(sv, 2);
        let f0 = al_at(sv, 3);
        let f1 = al_at(sv, 4);
        let meta = al_at(sv, 5);
        let gr = ((if (((g0 & 1023) & in10) == 0) { 0 } else { 1 }) | ((if ((((g0 >> 10) & 1023) & in10) == 0) { 0 } else { 2 }) | ((if ((((g0 >> 20) & 1023) & in10) == 0) { 0 } else { 4 }) | ((if ((((g0 >> 30) & 1023) & in10) == 0) { 0 } else { 8 }) | ((if (((g1 & 1023) & in10) == 0) { 0 } else { 16 }) | ((if ((((g1 >> 10) & 1023) & in10) == 0) { 0 } else { 32 }) | ((if ((((g1 >> 20) & 1023) & in10) == 0) { 0 } else { 64 }) | (if ((((g1 >> 30) & 1023) & in10) == 0) { 0 } else { 128 }))))))));
        let fr0 = ((if (((f0 & 1023) & in10) == 0) { 0 } else { 1 }) | ((if ((((f0 >> 10) & 1023) & in10) == 0) { 0 } else { 2 }) | ((if ((((f0 >> 20) & 1023) & in10) == 0) { 0 } else { 4 }) | ((if ((((f0 >> 30) & 1023) & in10) == 0) { 0 } else { 8 }) | ((if (((f1 & 1023) & in10) == 0) { 0 } else { 16 }) | ((if ((((f1 >> 10) & 1023) & in10) == 0) { 0 } else { 32 }) | ((if ((((f1 >> 20) & 1023) & in10) == 0) { 0 } else { 64 }) | (if ((((f1 >> 30) & 1023) & in10) == 0) { 0 } else { 128 }))))))));
        let fhi = if ((((meta >> 20) & 1023) & in10) == 0) {
            0
        } else {
            al_wrap((((meta >> 30) & 65535) << 16))
        };
        let tco = (if ((((meta >> 10) & 1023) & in10) == 0) { 0 } else { 1099511627776 });
        (gen | (gr | (al_wrap(((fr0 | fhi) << 8)) | tco)))
    }
}

