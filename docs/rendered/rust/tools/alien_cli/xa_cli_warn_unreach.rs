// [Alien pure view (rust) | 81 fns, 0 structs | 3 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// True when byte `c` is a Lisp delimiter matching `xa-std-is-delim` in `src/xa_stdlib.aln`.
// local
fn xac_wu_delim_p(c: i64) -> bool {
    (
        (c == 9) ||
        (
            (c == 10) ||
            (
                (c == 13) ||
                (
                    (c == 32) ||
                    (
                        (c == 34) ||
                        ((c == 39) || ((c == 40) || ((c == 41) || ((c == 44) || ((c == 59) || (c == 96))))))
                    )
                )
            )
        )
    )
}

/// Advance to the end of a bare atom starting at `i` in `s`, matching `xa-std-scan-atom`.
// local
fn xac_wu_tok_end(s: String, i: i64, n: i64) -> i64 {
    if ((i < n) && (!(al_truthy(&(xac_wu_delim_p(al_at(s, i))))))) {
        xac_wu_tok_end(s, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Skip a double-quoted string literal starting right after `"`, returning `(vec next-i next-ln next-ls)` or nil on EOF.
// local
fn xac_wu_skip_str(s: String, i: i64, n: i64, ln: i64, ls: i64) -> Val {
    if (i >= n) {
        None
    } else if (al_at(s, i) == 92) {
        if (al_wrap((i + 1)) >= n) {
            None
        } else {
            let nc = al_at(s, al_wrap((i + 1)));
            xac_wu_skip_str(s, al_wrap((i + 2)), n, (if (nc == 10) { al_wrap((ln + 1)) } else { ln }), (if (nc == 10) { al_wrap((i + 2)) } else { ls }))
        }
    } else if (al_at(s, i) == 34) {
        vec![al_wrap((i + 1)), ln, ls]
    } else if (al_at(s, i) == 10) {
        xac_wu_skip_str(s, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)))
    } else {
        xac_wu_skip_str(s, al_wrap((i + 1)), n, ln, ls)
    }
}

/// Decode a single backslash escape character inside a `|...|` bar-quoted symbol, matching `xa-std-unesc`.
// local
fn xac_wu_unesc(c: i64) -> String {
    if (c == 110) {
        "\n"
    } else if (c == 116) {
        "\t"
    } else if (c == 114) {
        "\r"
    } else if (c == 34) {
        "\""
    } else if (c == 92) {
        "\\"
    } else {
        bytes_byte(c)
    }
}

/// Scan a `|...|` bar-quoted symbol starting right after `|`, returning `(vec next-i next-ln next-ls text)` or nil on EOF.
// local
fn xac_wu_read_bar(s: String, i: i64, n: i64, ln: i64, ls: i64, acc: XacStrlist) -> Val {
    if (i >= n) {
        None
    } else {
        let c = al_at(s, i);
        if (c == 92) {
            if (al_wrap((i + 1)) >= n) {
                None
            } else {
                let nc = al_at(s, al_wrap((i + 1)));
                let nln = (if (nc == 10) { al_wrap((ln + 1)) } else { ln });
                let nls = (if (nc == 10) { al_wrap((i + 2)) } else { ls });
                xac_wu_read_bar(s, al_wrap((i + 2)), n, nln, nls, cons(xac_wu_unesc(nc), acc))
            }
        } else if (c == 124) {
            vec![al_wrap((i + 1)), ln, ls, bytes_concat(reverse(acc))]
        } else if (c == 10) {
            xac_wu_read_bar(s, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)), cons("\n", acc))
        } else {
            xac_wu_read_bar(s, al_wrap((i + 1)), n, ln, ls, cons(bytes_byte(c), acc))
        }
    }
}

/// Advance past contiguous ASCII decimal digits in `s` starting at `i`.
// local
fn xac_wu_scan_digits(s: String, i: i64, n: i64) -> i64 {
    if ((i < n) && (al_at(s, i) >= 48) && (al_at(s, i) <= 57)) {
        xac_wu_scan_digits(s, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// True when bare token `tok` matches Alien's base-10 integer or f64 literal grammar (`xa-std-parse-atom`).
// local
fn xac_wu_num_tok_p(tok: String) -> bool {
    let n = tok.len();
    if (n == 0) {
        None
    } else {
        let c0 = al_at(tok, 0);
        let signed = ((c0 == 45) || (c0 == 43));
        let i1 = (if al_truthy(&(signed)) { 1 } else { 0 });
        let e1 = xac_wu_scan_digits(tok, i1, n);
        if (e1 == i1) {
            None
        } else if (e1 == n) {
            (!(c0 == 43))
        } else {
            let dot = ((e1 < n) && (al_at(tok, e1) == 46));
            let e2 = (if al_truthy(&(dot)) { xac_wu_scan_digits(tok, al_wrap((e1 + 1)), n) } else { e1 });
            if (al_truthy(&(dot)) && (e2 == al_wrap((e1 + 1)))) {
                None
            } else {
                let e3 = if ((e2 < n) && ((al_at(tok, e2) == 101) || (al_at(tok, e2) == 69))) {
                    {
                        let j = if ((al_wrap((e2 + 1)) < n) &&
                                ((al_at(tok, al_wrap((e2 + 1))) == 45) || (al_at(tok, al_wrap((e2 + 1))) == 43))) {
                            al_wrap((e2 + 2))
                        } else {
                            al_wrap((e2 + 1))
                        };
                        let k = xac_wu_scan_digits(tok, j, n);
                        if (k == j) {
                            -1
                        } else {
                            k
                        }
                    }
                } else {
                    e2
                };
                (if (e3 == n) { (if al_truthy(&(dot)) { dot } else { (e3 > e2) }) } else { None })
            }
        }
    }
}

/// Convert any stray `'dot` marker node back to an ordinary `'sym` `"."` node.
// local
fn xac_wu_undot(nd: Vec<Val>) -> Vec<Val> {
    if al_eq(al_at(nd, 0), sym("dot")) {
        vec![sym("sym"), ".", al_at(nd, 2), al_at(nd, 3), al_at(nd, 4), al_at(nd, 5)]
    } else {
        nd
    }
}

/// Reverse accumulated frame elements while normalizing any stray `'dot` markers to `'sym` `"."`.
// local
fn xac_wu_fix_dots(rxs: Vec<Vec<Val>>, acc: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if rxs.is_none() {
        acc
    } else {
        xac_wu_fix_dots(tail(rxs), cons(xac_wu_undot(head(rxs)), acc))
    }
}

/// True when reversed frame elements `rxs` have a bare `'dot` marker in penultimate position.
// local
fn xac_wu_dot_penult_p(rxs: Vec<Vec<Val>>) -> bool {
    (
        pairp(rxs) &&
        (pairp(tail(rxs)) && (pairp(tail(tail(rxs))) && al_eq(al_at(nth(1, rxs), 0), sym("dot"))))
    )
}

/// Attach finished spanned node `nd` onto pending prefix frames and the enclosing list/vector or top-level list.
// local
fn xac_wu_attach(nd: Vec<Val>, open: Vec<Vec<Val>>, tops: Vec<Vec<Val>>) -> (Vec<Vec<Val>>, Vec<Vec<Val>>) {
    if open.is_none() {
        cons(None, cons(nd, tops))
    } else if al_eq(al_at(head(open), 0), sym("pfx")) {
        let pf = head(open);
        xac_wu_attach(vec![al_at(pf, 1), nd, al_at(pf, 2), al_at(pf, 3), al_at(pf, 4), al_at(nd, 5)], tail(open), tops)
    } else {
        let fr = head(open);
        cons(
            cons(
                vec![al_at(fr, 0), cons(nd, al_at(fr, 1)), al_at(fr, 2), al_at(fr, 3), al_at(fr, 4)],
                tail(open)
            ),
            tops
        )
    }
}

/// Close the active `'list` or `'vec` frame on `)` at byte `i`, returning `(cons open tops)` or nil on syntax error.
// local
fn xac_wu_close_paren(i: i64, open: Vec<Vec<Val>>, tops: Vec<Vec<Val>>) -> Val {
    if (open.is_none() || al_eq(al_at(head(open), 0), sym("pfx"))) {
        None
    } else {
        let fr = head(open);
        let fkind = al_at(fr, 0);
        let ritems = al_at(fr, 1);
        let ln = al_at(fr, 2);
        let col = al_at(fr, 3);
        let s0 = al_at(fr, 4);
        if al_eq(fkind, sym("vec")) {
            if al_truthy(&(xac_wu_dot_penult_p(ritems))) {
                None
            } else {
                xac_wu_attach(vec![sym("vec"), xac_wu_fix_dots(ritems, None), ln, col, s0, al_wrap((i + 1))], tail(open), tops)
            }
        } else if al_truthy(&(xac_wu_dot_penult_p(ritems))) {
            let nd = vec![
                sym("dlist"),
                cons(xac_wu_fix_dots(tail(tail(ritems)), None), xac_wu_undot(head(ritems))),
                ln,
                col,
                s0,
                al_wrap((i + 1))
            ];
            xac_wu_attach(nd, tail(open), tops)
        } else {
            xac_wu_attach(vec![sym("list"), xac_wu_fix_dots(ritems, None), ln, col, s0, al_wrap((i + 1))], tail(open), tops)
        }
    }
}

/// Explicit-stack spanned S-expression reader matching `xa-std-parse-lisp` (shebang, `#(...)`, `|...|`, dotted pairs).
// local
fn xac_wu_parse_loop(s: String, i: i64, n: i64, ln: i64, ls: i64, open: Vec<Vec<Val>>, tops: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if (i >= n) {
        if open.is_none() {
            xac_wu_fix_dots(tops, None)
        } else {
            None
        }
    } else {
        let c = al_at(s, i);
        if ((i == 0) && (c == 35) && (1 < n) && (al_at(s, 1) == 33)) {
            let nl = string_find(s, "\n", 0);
            if (nl < 0) {
                None
            } else {
                xac_wu_parse_loop(s, al_wrap((nl + 1)), n, 2, al_wrap((nl + 1)), open, tops)
            }
        } else if (c == 10) {
            xac_wu_parse_loop(s, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)), open, tops)
        } else if ((c == 32) || (c == 9) || (c == 13)) {
            xac_wu_parse_loop(s, al_wrap((i + 1)), n, ln, ls, open, tops)
        } else if (c == 59) {
            let nl = string_find(s, "\n", i);
            if (nl < 0) {
                if open.is_none() {
                    xac_wu_fix_dots(tops, None)
                } else {
                    None
                }
            } else {
                xac_wu_parse_loop(s, al_wrap((nl + 1)), n, al_wrap((ln + 1)), al_wrap((nl + 1)), open, tops)
            }
        } else if (c == 40) {
            xac_wu_parse_loop(s, al_wrap((i + 1)), n, ln, ls, cons(vec![sym("list"), None, ln, al_wrap((al_wrap((i - ls)) + 1)), i], open), tops)
        } else if ((c == 35) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 40)) {
            xac_wu_parse_loop(s, al_wrap((i + 2)), n, ln, ls, cons(vec![sym("vec"), None, ln, al_wrap((al_wrap((i - ls)) + 1)), i], open), tops)
        } else if (c == 41) {
            let at_r = xac_wu_close_paren(i, open, tops);
            if at_r.is_none() {
                None
            } else {
                xac_wu_parse_loop(s, al_wrap((i + 1)), n, ln, ls, head(at_r), tail(at_r))
            }
        } else if (c == 39) {
            xac_wu_parse_loop(s, al_wrap((i + 1)), n, ln, ls, cons(vec![sym("pfx"), sym("quote"), ln, al_wrap((al_wrap((i - ls)) + 1)), i], open), tops)
        } else if (c == 96) {
            xac_wu_parse_loop(s, al_wrap((i + 1)), n, ln, ls, cons(vec![sym("pfx"), sym("qq"), ln, al_wrap((al_wrap((i - ls)) + 1)), i], open), tops)
        } else if (c == 44) {
            let sp = ((al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 64));
            xac_wu_parse_loop(s, al_wrap((i + (if al_truthy(&(sp)) { 2 } else { 1 }))), n, ln, ls, cons(
                vec![
                    sym("pfx"),
                    (if al_truthy(&(sp)) { sym("unqs") } else { sym("unq") }),
                    ln,
                    al_wrap((al_wrap((i - ls)) + 1)),
                    i
                ],
                open
            ), tops)
        } else if (c == 34) {
            let r = xac_wu_skip_str(s, al_wrap((i + 1)), n, ln, ls);
            if r.is_none() {
                None
            } else {
                let at_r = xac_wu_attach(vec![sym("str"), "", ln, al_wrap((al_wrap((i - ls)) + 1)), i, al_at(r, 0)], open, tops);
                xac_wu_parse_loop(s, al_at(r, 0), n, al_at(r, 1), al_at(r, 2), head(at_r), tail(at_r))
            }
        } else if (c == 124) {
            let r = xac_wu_read_bar(s, al_wrap((i + 1)), n, ln, ls, None);
            if r.is_none() {
                None
            } else {
                let at_r = xac_wu_attach(vec![sym("bsym"), al_at(r, 3), ln, al_wrap((al_wrap((i - ls)) + 1)), i, al_at(r, 0)], open, tops);
                xac_wu_parse_loop(s, al_at(r, 0), n, al_at(r, 1), al_at(r, 2), head(at_r), tail(at_r))
            }
        } else {
            let e = xac_wu_tok_end(s, al_wrap((i + 1)), n);
            let tok = (&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let pfx_p = (pairp(open) && al_eq(al_at(head(open), 0), sym("pfx")));
            let kind = (if ((!al_truthy(&(pfx_p))) && (tok == ".")) { sym("dot") } else { (if al_truthy(&(xac_wu_num_tok_p(tok))) { sym("num") } else { sym("sym") }) });
            let at_r = xac_wu_attach(vec![kind, tok, ln, al_wrap((al_wrap((i - ls)) + 1)), i, e], open, tops);
            xac_wu_parse_loop(s, e, n, ln, ls, head(at_r), tail(at_r))
        }
    }
}

/// Push paired `(cons span-elem real-elem)` entries for a proper list, returning updated worklist or nil on mismatch.
// local
fn xac_wu_pair_list(ses: Vec<Vec<Val>>, r: Val, stk: Vec<Val>) -> Val {
    if ses.is_none() {
        if r.is_none() {
            cons(true, stk)
        } else {
            None
        }
    } else if (!pairp(r)) {
        None
    } else {
        xac_wu_pair_list(tail(ses), tail(r), cons(cons(head(ses), head(r)), stk))
    }
}

/// Push paired `(cons span-elem real-elem)` entries for a dotted list, returning `(cons t stk)` or nil on mismatch.
// local
fn xac_wu_pair_dlist(ses: Vec<Vec<Val>>, tl: Vec<Val>, r: Val, stk: Vec<Val>) -> Val {
    if ses.is_none() {
        cons(true, cons(cons(tl, r), stk))
    } else if (!pairp(r)) {
        None
    } else {
        xac_wu_pair_dlist(tail(ses), tl, tail(r), cons(cons(head(ses), head(r)), stk))
    }
}

/// Push paired `(cons span-elem real-elem)` entries for a vector literal, returning `(cons t stk)` or nil on mismatch.
// local
fn xac_wu_pair_vec(ses: Vec<Vec<Val>>, rv: Val, idx: i64, stk: Vec<Val>) -> Val {
    if ses.is_none() {
        cons(true, stk)
    } else {
        xac_wu_pair_vec(tail(ses), rv, al_wrap((idx + 1)), cons(cons(head(ses), al_vec_ref(rv, idx)), stk))
    }
}

/// Iterative fail-closed structural parity check verifying a spanned AST matches `xa-std-parse-lisp` output exactly.
// local
fn xac_wu_parity_stk(stk: Vec<Val>) -> bool {
    if stk.is_none() {
        true
    } else {
        let it = head(stk);
        let nd = head(it);
        let r = tail(it);
        let rest = tail(stk);
        let k = al_at(nd, 0);
        if al_eq(k, sym("sym")) {
            let low = string_downcase(al_at(nd, 1));
            if (low == "nil") {
                (if r.is_none() { xac_wu_parity_stk(rest) } else { None })
            } else {
                if symbolp(r) {
                    if (!r.is_none()) {
                        (if (symbol_to_string(r) == low) { xac_wu_parity_stk(rest) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
        } else if al_eq(k, sym("bsym")) {
            let low = string_downcase(al_at(nd, 1));
            if symbolp(r) {
                if (!r.is_none()) {
                    (if (symbol_to_string(r) == low) { xac_wu_parity_stk(rest) } else { None })
                } else {
                    None
                }
            } else {
                None
            }
        } else if al_eq(k, sym("str")) {
            (if stringp(r) { xac_wu_parity_stk(rest) } else { None })
        } else if al_eq(k, sym("num")) {
            (if (numberp(r) || f64p(r)) { xac_wu_parity_stk(rest) } else { None })
        } else if (al_eq(k, sym("quote")) || al_eq(k, sym("qq")) || al_eq(k, sym("unq")) || al_eq(k, sym("unqs"))) {
            let qsym = (if al_eq(k, sym("quote")) { sym("quote") } else { (if al_eq(k, sym("qq")) { sym("quasiquote") } else { (if al_eq(k, sym("unq")) { sym("unquote") } else { sym("unquote-splicing") }) }) });
            if pairp(r) {
                if al_eq(head(r), qsym) {
                    if pairp(tail(r)) {
                        if tail(tail(r)).is_none() {
                            xac_wu_parity_stk(cons(cons(al_at(nd, 1), nth(1, r)), rest))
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
        } else if al_eq(k, sym("vec")) {
            if vecp(r) {
                if ((al_at(nd, 1)).len() == r.len()) {
                    {
                        let pr = xac_wu_pair_vec(al_at(nd, 1), r, 0, rest);
                        (if (!pr.is_none()) { xac_wu_parity_stk(tail(pr)) } else { None })
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else if al_eq(k, sym("list")) {
            let pr = xac_wu_pair_list(al_at(nd, 1), r, rest);
            (if (!pr.is_none()) { xac_wu_parity_stk(tail(pr)) } else { None })
        } else if al_eq(k, sym("dlist")) {
            let pr = xac_wu_pair_dlist(head(al_at(nd, 1)), tail(al_at(nd, 1)), r, rest);
            (if (!pr.is_none()) { xac_wu_parity_stk(tail(pr)) } else { None })
        } else {
            None
        }
    }
}

/// Keep only top-level spanned forms whose structure agrees 100% with the corresponding `xa-std-parse-lisp` form.
// local
fn xac_wu_filter_parity(sfs: Vec<Vec<Val>>, rfs: Vec<Val>, acc: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if (sfs.is_none() && rfs.is_none()) {
        reverse(acc)
    } else if (sfs.is_none() || rfs.is_none()) {
        None
    } else if al_truthy(&(xac_wu_parity_stk(vec![cons(head(sfs), head(rfs))]))) {
        xac_wu_filter_parity(tail(sfs), tail(rfs), cons(head(sfs), acc))
    } else {
        xac_wu_filter_parity(tail(sfs), tail(rfs), acc)
    }
}

/// Back up byte index `e` past any UTF-8 continuation bytes (`0x80..0xBF`) so truncation never splits a character.
// local
fn xac_wu_trim_utf8(src: String, s0: i64, e: i64) -> i64 {
    if ((e > s0) && (al_at(src, e) >= 128) && (al_at(src, e) < 192)) {
        xac_wu_trim_utf8(src, s0, al_wrap((e - 1)))
    } else {
        e
    }
}

/// Extract a UTF-8-safe single-line source snippet (at most 64 bytes) for spanned node `nd`.
// local
fn xac_wu_snippet(src: String, nd: Vec<Val>) -> String {
    let s0 = al_at(nd, 4);
    let e0 = al_at(nd, 5);
    let nl = string_find(src, "\n", s0);
    let e1 = (if ((nl >= 0) && (nl < e0)) { nl } else { e0 });
    let e2 = (if ((e1 > s0) && (al_at(src, al_wrap((e1 - 1))) == 13)) { al_wrap((e1 - 1)) } else { e1 });
    let e3 = (if (al_wrap((e2 - s0)) > 64) { xac_wu_trim_utf8(src, s0, al_wrap((s0 + 64))) } else { e2 });
    if (e3 > s0) {
        (&src[s0..e3] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        ""
    }
}

/// Lowercased symbol name of spanned node `nd`, or "" if not a `'sym` or `'bsym` node.
// local
fn xac_wu_sym_low(nd: Vec<Val>) -> String {
    if (al_eq(al_at(nd, 0), sym("sym")) || al_eq(al_at(nd, 0), sym("bsym"))) {
        string_downcase(al_at(nd, 1))
    } else {
        ""
    }
}

/// Lowercased head symbol of spanned `'list` node `nd`, or "".
// local
fn xac_wu_head(nd: Vec<Val>) -> String {
    if (al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1))) {
        xac_wu_sym_low(head(al_at(nd, 1)))
    } else {
        ""
    }
}

/// Extract lowercased binder name from a spanned parameter or let-binding LHS node.
// local
fn xac_wu_binder_name(nd: Vec<Val>) -> String {
    if (al_eq(al_at(nd, 0), sym("sym")) || al_eq(al_at(nd, 0), sym("bsym"))) {
        string_downcase(al_at(nd, 1))
    } else if (al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1))) {
        xac_wu_sym_low(head(al_at(nd, 1)))
    } else {
        ""
    }
}

/// Bind all parameter names of a spanned parameter list node into `env`.
// local
fn xac_wu_bind_params(ps: Val, env: XacStrset) -> XacStrset {
    if (!pairp(ps)) {
        env
    } else {
        let nm = xac_wu_binder_name(head(ps));
        xac_wu_bind_params(tail(ps), (if ((nm == "") || (nm == "_")) { env } else { map_put(env, nm, true) }))
    }
}

/// Skip optional `-> Type` and effect tag clauses at the start of a spanned body list.
// local
fn xac_wu_skip_ret_eff(body: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    let b1 = if (pairp(body) && (xac_wu_sym_low(head(body)) == "->") && pairp(tail(body))) {
        tail(tail(body))
    } else {
        body
    };
    let h = (if pairp(b1) { head(b1) } else { None });
    let hs = (if al_truthy(&(h)) { xac_wu_sym_low(h) } else { "" });
    let hcs = (if al_truthy(&(h)) { xac_wu_head(h) } else { "" });
    if (pairp(b1) &&
        pairp(tail(b1)) &&
        (al_truthy(&(xac_starts_with_p(hs, "!"))) || al_truthy(&(xac_starts_with_p(hcs, "!"))))) {
        tail(b1)
    } else {
        b1
    }
}

/// Insert variant constructor names from one `(data ...)` variant list into `acc`.
// local
fn xac_wu_add_data_variants(vs: Vec<Vec<Val>>, acc: XacStrset) -> XacStrset {
    if vs.is_none() {
        acc
    } else {
        let v = head(vs);
        let nm = (if (al_eq(al_at(v, 0), sym("sym")) || al_eq(al_at(v, 0), sym("bsym"))) { string_downcase(al_at(v, 1)) } else { (if (al_eq(al_at(v, 0), sym("list")) && pairp(al_at(v, 1))) { xac_wu_sym_low(head(al_at(v, 1))) } else { "" }) });
        xac_wu_add_data_variants(tail(vs), (if (nm == "") { acc } else { map_put(acc, nm, true) }))
    }
}

/// Insert symbol names from an `(import mod :only (...))` list into `acc`.
// local
fn xac_wu_add_only_syms(xs: Vec<Vec<Val>>, acc: XacStrset) -> XacStrset {
    if xs.is_none() {
        acc
    } else {
        let nm = xac_wu_sym_low(head(xs));
        xac_wu_add_only_syms(tail(xs), (if (nm == "") { acc } else { map_put(acc, nm, true) }))
    }
}

/// Scan `(import mod opts...)` clauses, adding `:only` names to `dvars` and flagging unqualified imports.
// local
fn xac_wu_scan_import_opts(opts: Vec<Vec<Val>>, dvars: XacStrset, has_as: bool, has_only: bool) -> (XacStrset, bool) {
    if opts.is_none() {
        cons(dvars, (!(al_truthy(&(has_as)) || al_truthy(&(has_only)))))
    } else {
        let kw = xac_wu_sym_low(head(opts));
        if ((kw == ":as") && pairp(tail(opts))) {
            xac_wu_scan_import_opts(tail(tail(opts)), dvars, true, has_only)
        } else if ((kw == ":only") && pairp(tail(opts)) && al_eq(al_at(nth(1, opts), 0), sym("list"))) {
            xac_wu_scan_import_opts(tail(tail(opts)), xac_wu_add_only_syms(al_at(nth(1, opts), 1), dvars), has_as, true)
        } else {
            cons(dvars, true)
        }
    }
}

/// Collect `(vec dvars has-unqual-imp macs)` across top-level and `(module ...)` forms.
// local
fn xac_wu_collect_top_info(forms: Vec<Vec<Val>>, dvars: XacStrset, unqual: bool, macs: XacStrset) -> Vec<Val> {
    if forms.is_none() {
        vec![dvars, unqual, macs]
    } else {
        let f = head(forms);
        let h = xac_wu_head(f);
        if ((h == "module") && pairp(al_at(f, 1)) && pairp(tail(al_at(f, 1)))) {
            xac_wu_collect_top_info(append(tail(tail(al_at(f, 1))), tail(forms)), dvars, unqual, macs)
        } else if ((h == "data") && pairp(al_at(f, 1)) && pairp(tail(al_at(f, 1)))) {
            xac_wu_collect_top_info(tail(forms), xac_wu_add_data_variants(tail(tail(al_at(f, 1))), dvars), unqual, macs)
        } else if ((h == "import") && pairp(al_at(f, 1)) && pairp(tail(al_at(f, 1)))) {
            let ir = xac_wu_scan_import_opts(tail(tail(al_at(f, 1))), dvars, None, None);
            xac_wu_collect_top_info(tail(forms), head(ir), (if al_truthy(&(unqual)) { unqual } else { tail(ir) }), macs)
        } else if ((h == "defmacro") && pairp(al_at(f, 1)) && pairp(tail(al_at(f, 1)))) {
            let mn = xac_wu_sym_low(nth(1, al_at(f, 1)));
            xac_wu_collect_top_info(tail(forms), dvars, unqual, (if (mn == "") { macs } else { map_put(macs, mn, true) }))
        } else {
            xac_wu_collect_top_info(tail(forms), dvars, unqual, macs)
        }
    }
}

/// Bind pattern variables from a spanned `match` pattern (list, dotted pair, or vector) into `env`.
// local
fn xac_wu_bind_pat_stk(stk: Vec<Vec<Val>>, env: XacStrset) -> XacStrset {
    if stk.is_none() {
        env
    } else {
        let p = head(stk);
        let rest = tail(stk);
        if (al_eq(al_at(p, 0), sym("sym")) || al_eq(al_at(p, 0), sym("bsym"))) {
            let nm = string_downcase(al_at(p, 1));
            xac_wu_bind_pat_stk(rest, if ((nm == "_") ||
                    (nm == "nil") ||
                    (nm == "t") ||
                    (nm == ".") ||
                    al_truthy(&(xac_starts_with_p(nm, ":")))) {
                env
            } else {
                map_put(env, nm, true)
            })
        } else if al_eq(al_at(p, 0), sym("list")) {
            let h = xac_wu_head(p);
            if ((h == "quote") || (h == "quasiquote")) {
                xac_wu_bind_pat_stk(rest, env)
            } else {
                xac_wu_bind_pat_stk((if pairp(al_at(p, 1)) { append(tail(al_at(p, 1)), rest) } else { rest }), env)
            }
        } else if al_eq(al_at(p, 0), sym("dlist")) {
            xac_wu_bind_pat_stk(append(head(al_at(p, 1)), cons(tail(al_at(p, 1)), rest)), env)
        } else if al_eq(al_at(p, 0), sym("vec")) {
            xac_wu_bind_pat_stk(append(al_at(p, 1), rest), env)
        } else {
            xac_wu_bind_pat_stk(rest, env)
        }
    }
}

/// True when spanned `cond` test node `tst` is an unshadowed unconditional catch-all (`t`, `else`, or `otherwise`).
// local
fn xac_wu_cond_catchall_p(tst: Vec<Val>, env: XacStrset) -> bool {
    if (!(al_eq(al_at(tst, 0), sym("sym")) || al_eq(al_at(tst, 0), sym("bsym")))) {
        None
    } else {
        let nm = string_downcase(al_at(tst, 1));
        (((nm == "t") || ((nm == "else") || (nm == "otherwise"))) && (!env.contains_key(nm)))
    }
}

/// True when any pattern in worklist `ps` (expanding `(or ...)` iteratively) is an unconditional catch-all.
// local
fn xac_wu_any_catchall_p(ps: Vec<Vec<Val>>, dvars: XacStrset, unqual: bool) -> bool {
    if ps.is_none() {
        None
    } else {
        let pat = head(ps);
        let rest = tail(ps);
        let pk = al_at(pat, 0);
        if (al_eq(pk, sym("sym")) || al_eq(pk, sym("bsym"))) {
            let raw = al_at(pat, 1);
            let low = string_downcase(raw);
            let c0 = (if (raw.len() > 0) { al_at(raw, 0) } else { 0 });
            if ((low == "_") || (low == "else")) {
                true
            } else if ((low == "nil") || (low == "t") || (low == ".")) {
                xac_wu_any_catchall_p(rest, dvars, unqual)
            } else if (al_truthy(&(xac_starts_with_p(low, ":"))) || (string_find(raw, "/", 0) >= 0)) {
                xac_wu_any_catchall_p(rest, dvars, unqual)
            } else if dvars.contains_key(low) {
                xac_wu_any_catchall_p(rest, dvars, unqual)
            } else if ((c0 >= 65) && (c0 <= 90)) {
                xac_wu_any_catchall_p(rest, dvars, unqual)
            } else if al_truthy(&(unqual)) {
                xac_wu_any_catchall_p(rest, dvars, unqual)
            } else {
                true
            }
        } else if (al_eq(pk, sym("list")) && (xac_wu_head(pat) == "or")) {
            xac_wu_any_catchall_p(append(tail(al_at(pat, 1)), rest), dvars, unqual)
        } else {
            xac_wu_any_catchall_p(rest, dvars, unqual)
        }
    }
}

/// True when a spanned `match` pattern is an unconditional catch-all (`_`, `else`, safe bare variable, or `or` with one).
// local
fn xac_wu_match_catchall_p(pat: Vec<Val>, dvars: XacStrset, unqual: bool) -> bool {
    xac_wu_any_catchall_p(vec![pat], dvars, unqual)
}

/// Push `(vec node env qq)` frames for reversed spanned nodes `rxs` onto `stk`.
// local
fn xac_wu_push_nodes_rev(rxs: Vec<Vec<Val>>, env: XacStrset, qq: i64, stk: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if rxs.is_none() {
        stk
    } else {
        xac_wu_push_nodes_rev(tail(rxs), env, qq, cons(vec![head(rxs), env, qq], stk))
    }
}

/// Push `(vec node env qq)` frames for spanned nodes `xs` onto `stk` preserving source order.
// local
fn xac_wu_push_nodes(xs: Vec<Vec<Val>>, env: XacStrset, qq: i64, stk: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    xac_wu_push_nodes_rev(reverse(xs), env, qq, stk)
}

/// Check `cond` clauses for arms after an unconditional catch-all, pushing reachable arms onto `stk`.
// local
fn xac_wu_check_cond(cls: Vec<Vec<Val>>, seen: bool, src: String, env: XacStrset, stk: Vec<Vec<Val>>, ws: Vec<Vec<Val>>) -> Vec<Val> {
    if cls.is_none() {
        vec![stk, ws]
    } else {
        let cl = head(cls);
        if al_truthy(&(seen)) {
            let w = vec![
                "unreachable",
                xac_wu_snippet(src, cl),
                "unreachable cond arm after unconditional catch-all",
                al_at(cl, 2),
                al_at(cl, 3)
            ];
            xac_wu_check_cond(tail(cls), true, src, env, stk, cons(w, ws))
        } else if (al_eq(al_at(cl, 0), sym("list")) && pairp(al_at(cl, 1))) {
            let elems = al_at(cl, 1);
            let tst = head(elems);
            let ca = xac_wu_cond_catchall_p(tst, env);
            let stk2 = xac_wu_push_nodes(elems, env, 0, stk);
            xac_wu_check_cond(tail(cls), ca, src, env, stk2, ws)
        } else {
            xac_wu_check_cond(tail(cls), None, src, env, stk, ws)
        }
    }
}

/// Check `match` clauses for arms after an unguarded catch-all, pushing reachable guards/bodies onto `stk`.
// local
fn xac_wu_check_match(cls: Vec<Vec<Val>>, seen: bool, src: String, env: XacStrset, dvars: XacStrset, unqual: bool, stk: Vec<Vec<Val>>, ws: Vec<Vec<Val>>) -> Vec<Val> {
    if cls.is_none() {
        vec![stk, ws]
    } else {
        let cl = head(cls);
        if al_truthy(&(seen)) {
            let w = vec![
                "unreachable",
                xac_wu_snippet(src, cl),
                "unreachable match arm after unguarded catch-all pattern",
                al_at(cl, 2),
                al_at(cl, 3)
            ];
            xac_wu_check_match(tail(cls), true, src, env, dvars, unqual, stk, cons(w, ws))
        } else if (al_eq(al_at(cl, 0), sym("list")) && pairp(al_at(cl, 1))) {
            let elems = al_at(cl, 1);
            let pat = head(elems);
            let crest = tail(elems);
            let guarded = (pairp(crest) && (xac_wu_sym_low(head(crest)) == ":when"));
            let env2 = (if (xac_wu_sym_low(pat) == "else") { env } else { xac_wu_bind_pat_stk(vec![pat], env) });
            let body_nodes = (if al_truthy(&(guarded)) { tail(crest) } else { crest });
            let stk2 = xac_wu_push_nodes(body_nodes, env2, 0, stk);
            let ca = (if (!al_truthy(&(guarded))) { xac_wu_match_catchall_p(pat, dvars, unqual) } else { None });
            xac_wu_check_match(tail(cls), ca, src, env, dvars, unqual, stk2, ws)
        } else {
            xac_wu_check_match(tail(cls), None, src, env, dvars, unqual, stk, ws)
        }
    }
}

/// Check `(if test then [else])` for constant `nil`/`t` conditions with dead branches.
// local
fn xac_wu_check_if(args: Vec<Vec<Val>>, src: String, env: XacStrset, stk: Vec<Vec<Val>>, ws: Vec<Vec<Val>>) -> Vec<Val> {
    if (args.is_none() || tail(args).is_none()) {
        vec![xac_wu_push_nodes(args, env, 0, stk), ws]
    } else {
        let tst = head(args);
        let thn = nth(1, args);
        let has_els = pairp(tail(tail(args)));
        let els = (if al_truthy(&(has_els)) { nth(2, args) } else { None });
        let tlow = xac_wu_sym_low(tst);
        if (al_eq(al_at(tst, 0), sym("sym")) && (tlow == "nil") && (!env.contains_key("nil"))) {
            let w = vec![
                "unreachable",
                xac_wu_snippet(src, thn),
                "dead then-branch in constant (if nil ...)",
                al_at(thn, 2),
                al_at(thn, 3)
            ];
            vec![(if al_truthy(&(has_els)) { cons(vec![els, env, 0], stk) } else { stk }), cons(w, ws)]
        } else if ((al_eq(al_at(tst, 0), sym("sym")) || al_eq(al_at(tst, 0), sym("bsym"))) &&
            (tlow == "t") &&
            (!env.contains_key("t"))) {
            let stk2 = cons(vec![thn, env, 0], stk);
            if al_truthy(&(has_els)) {
                vec![
                    stk2,
                    cons(
                        vec![
                            "unreachable",
                            xac_wu_snippet(src, els),
                            "dead else-branch in constant (if t ...)",
                            al_at(els, 2),
                            al_at(els, 3)
                        ],
                        ws
                    )
                ]
            } else {
                vec![stk2, ws]
            }
        } else {
            vec![xac_wu_push_nodes(args, env, 0, stk), ws]
        }
    }
}

/// Push `let` binding init expressions and body onto `stk` with bound names added to `benv`.
// local
fn xac_wu_push_let(bnds: Vec<Vec<Val>>, body: Vec<Vec<Val>>, env: XacStrset, benv: XacStrset, stk: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if bnds.is_none() {
        xac_wu_push_nodes(body, benv, 0, stk)
    } else {
        let b = head(bnds);
        if (al_eq(al_at(b, 0), sym("list")) && pairp(al_at(b, 1)) && pairp(tail(al_at(b, 1)))) {
            let nm = xac_wu_binder_name(head(al_at(b, 1)));
            let benv2 = (if ((nm == "") || (nm == "_")) { benv } else { map_put(benv, nm, true) });
            xac_wu_push_let(tail(bnds), body, env, benv2, cons(vec![nth(1, al_at(b, 1)), env, 0], stk))
        } else {
            xac_wu_push_let(tail(bnds), body, env, benv, stk)
        }
    }
}

/// Push `let*` (or `let-some`/`let-result`) binding init expressions sequentially and body onto `stk`.
// local
fn xac_wu_push_letstar(bnds: Vec<Vec<Val>>, body: Vec<Vec<Val>>, env: XacStrset, stk: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if bnds.is_none() {
        xac_wu_push_nodes(body, env, 0, stk)
    } else {
        let b = head(bnds);
        if (al_eq(al_at(b, 0), sym("list")) && pairp(al_at(b, 1)) && pairp(tail(al_at(b, 1)))) {
            let nm = xac_wu_binder_name(head(al_at(b, 1)));
            let env2 = (if ((nm == "") || (nm == "_")) { env } else { map_put(env, nm, true) });
            xac_wu_push_letstar(tail(bnds), body, env2, cons(vec![nth(1, al_at(b, 1)), env, 0], stk))
        } else {
            xac_wu_push_letstar(tail(bnds), body, env, stk)
        }
    }
}

/// Push executable bodies of `(case scrut ((d1 ...) body...) (else body...))` without walking datum lists.
// local
fn xac_wu_push_case(cls: Vec<Vec<Val>>, env: XacStrset, stk: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        if (al_eq(al_at(cl, 0), sym("list")) && pairp(al_at(cl, 1))) {
            xac_wu_push_case(tail(cls), env, xac_wu_push_nodes(tail(al_at(cl, 1)), env, 0, stk))
        } else {
            xac_wu_push_case(tail(cls), env, stk)
        }
    }
}

/// Dispatch one live (`qq == 0`) spanned `'list` node for unreachable-branch analysis.
// local
fn xac_wu_step_list(nd: Vec<Val>, src: String, env: XacStrset, info: Vec<Val>, rest: Vec<Vec<Val>>, ws: Vec<Vec<Val>>) -> Vec<Val> {
    let elems = al_at(nd, 1);
    let h = (if pairp(elems) { xac_wu_sym_low(head(elems)) } else { "" });
    let args = (if pairp(elems) { tail(elems) } else { None });
    let dvars = al_at(info, 0);
    let unqual = al_at(info, 1);
    let macs = al_at(info, 2);
    if ((h == "quote") ||
        (h == "type") ||
        (h == "struct") ||
        (h == "defstruct") ||
        (h == "data") ||
        (h == "newtype") ||
        (h == "import") ||
        (h == "export") ||
        (h == "trait") ||
        (h == "extern-c") ||
        (h == "export-c") ||
        macs.contains_key(h)) {
        vec![rest, ws]
    } else if (h == "quasiquote") {
        vec![xac_wu_push_nodes(args, env, 1, rest), ws]
    } else if ((h == "case") && pairp(args)) {
        vec![xac_wu_push_case(tail(args), env, cons(vec![head(args), env, 0], rest)), ws]
    } else if (h == "cond") {
        xac_wu_check_cond(args, None, src, env, rest, ws)
    } else if ((h == "match") && pairp(args)) {
        xac_wu_check_match(tail(args), None, src, env, dvars, unqual, cons(vec![head(args), env, 0], rest), ws)
    } else if (h == "if") {
        xac_wu_check_if(args, src, env, rest, ws)
    } else if ((h == "module") && pairp(args)) {
        vec![xac_wu_push_nodes(tail(args), env, 0, rest), ws]
    } else if ((h == "impl") && pairp(args)) {
        vec![xac_wu_push_nodes(tail(args), env, 0, rest), ws]
    } else if (((h == "def") || (h == "def-") || (h == "defun") || (h == "defun-local") || (h == "defmacro")) &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(al_at(nth(1, args), 0), sym("list"))) {
        let env2 = xac_wu_bind_params(al_at(nth(1, args), 1), HashMap::new());
        let body = xac_wu_skip_ret_eff(tail(tail(args)));
        vec![xac_wu_push_nodes(body, env2, 0, rest), ws]
    } else if ((h == "lambda") && pairp(args) && al_eq(al_at(head(args), 0), sym("list"))) {
        let env2 = xac_wu_bind_params(al_at(head(args), 1), env);
        let body = xac_wu_skip_ret_eff(tail(args));
        vec![xac_wu_push_nodes(body, env2, 0, rest), ws]
    } else if ((h == "let") && pairp(args)) {
        let named = (
            (al_eq(al_at(head(args), 0), sym("sym")) || al_eq(al_at(head(args), 0), sym("bsym"))) &&
            (pairp(tail(args)) && al_eq(al_at(nth(1, args), 0), sym("list")))
        );
        let bnds_nd = (if al_truthy(&(named)) { nth(1, args) } else { head(args) });
        let body = (if al_truthy(&(named)) { tail(tail(args)) } else { tail(args) });
        let benv0 = (if al_truthy(&(named)) { map_put(env, xac_wu_sym_low(head(args)), true) } else { env });
        if al_eq(al_at(bnds_nd, 0), sym("list")) {
            vec![xac_wu_push_let(al_at(bnds_nd, 1), body, env, benv0, rest), ws]
        } else {
            vec![xac_wu_push_nodes(args, env, 0, rest), ws]
        }
    } else if (((h == "let*") || (h == "and-let*")) &&
        pairp(args) &&
        al_eq(al_at(head(args), 0), sym("list"))) {
        vec![xac_wu_push_letstar(al_at(head(args), 1), tail(args), env, rest), ws]
    } else if (((h == "let-some") || (h == "let-result")) &&
        pairp(args) &&
        al_eq(al_at(head(args), 0), sym("list"))) {
        let a0 = al_at(head(args), 1);
        let has_ctors = (
            pairp(a0) &&
            (
                (!(al_eq(al_at(head(a0), 0), sym("list")))) &&
                (pairp(tail(args)) && al_eq(al_at(nth(1, args), 0), sym("list")))
            )
        );
        let bnds = (if al_truthy(&(has_ctors)) { al_at(nth(1, args), 1) } else { a0 });
        let body = (if al_truthy(&(has_ctors)) { tail(tail(args)) } else { tail(args) });
        vec![xac_wu_push_letstar(bnds, body, env, rest), ws]
    } else if (((h == "if-some") || (h == "if-let") || (h == "when-let")) &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(al_at(head(args), 0), sym("list")) &&
        pairp(al_at(head(args), 1)) &&
        pairp(tail(al_at(head(args), 1)))) {
        let spec = al_at(head(args), 1);
        let nm = xac_wu_binder_name(head(spec));
        let env2 = (if ((nm == "") || (nm == "_")) { env } else { map_put(env, nm, true) });
        let s1 = (if pairp(tail(tail(args))) { cons(vec![nth(2, args), env, 0], rest) } else { rest });
        vec![cons(vec![nth(1, spec), env, 0], cons(vec![nth(1, args), env2, 0], s1)), ws]
    } else if (((h == "dolist") || (h == "dotimes")) &&
        pairp(args) &&
        al_eq(al_at(head(args), 0), sym("list")) &&
        pairp(al_at(head(args), 1)) &&
        pairp(tail(al_at(head(args), 1)))) {
        let spec = al_at(head(args), 1);
        let nm = xac_wu_binder_name(head(spec));
        let env2 = (if ((nm == "") || (nm == "_")) { env } else { map_put(env, nm, true) });
        vec![cons(vec![nth(1, spec), env, 0], xac_wu_push_nodes(tail(args), env2, 0, rest)), ws]
    } else if (((h == "bind") || (h == "mv-let")) &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(al_at(head(args), 0), sym("list"))) {
        let env2 = xac_wu_bind_params(al_at(head(args), 1), env);
        vec![cons(vec![nth(1, args), env, 0], xac_wu_push_nodes(tail(tail(args)), env2, 0, rest)), ws]
    } else {
        vec![xac_wu_push_nodes(elems, env, 0, rest), ws]
    }
}

/// Explicit-stack walker collecting located unreachable warnings across spanned AST nodes.
// local
fn xac_wu_walk(stk: Vec<Vec<Val>>, src: String, info: Vec<Val>, ws: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if stk.is_none() {
        reverse(ws)
    } else {
        let fr = head(stk);
        let nd = al_at(fr, 0);
        let env = al_at(fr, 1);
        let qq = al_at(fr, 2);
        let rest = tail(stk);
        let k = al_at(nd, 0);
        if (al_eq(k, sym("sym")) ||
            al_eq(k, sym("bsym")) ||
            al_eq(k, sym("str")) ||
            al_eq(k, sym("num")) ||
            al_eq(k, sym("quote"))) {
            xac_wu_walk(rest, src, info, ws)
        } else if al_eq(k, sym("vec")) {
            if (qq > 0) {
                xac_wu_walk(xac_wu_push_nodes(al_at(nd, 1), env, qq, rest), src, info, ws)
            } else {
                xac_wu_walk(rest, src, info, ws)
            }
        } else if al_eq(k, sym("dlist")) {
            if (qq > 0) {
                xac_wu_walk(xac_wu_push_nodes(head(al_at(nd, 1)), env, qq, cons(vec![tail(al_at(nd, 1)), env, qq], rest)), src, info, ws)
            } else {
                xac_wu_walk(rest, src, info, ws)
            }
        } else if al_eq(k, sym("qq")) {
            xac_wu_walk(cons(vec![al_at(nd, 1), env, al_wrap((qq + 1))], rest), src, info, ws)
        } else if (al_eq(k, sym("unq")) || al_eq(k, sym("unqs"))) {
            if (qq > 0) {
                xac_wu_walk(cons(vec![al_at(nd, 1), env, al_wrap((qq - 1))], rest), src, info, ws)
            } else {
                xac_wu_walk(rest, src, info, ws)
            }
        } else if (qq > 0) {
            let h = xac_wu_head(nd);
            if (h == "quasiquote") {
                xac_wu_walk(xac_wu_push_nodes(tail(al_at(nd, 1)), env, al_wrap((qq + 1)), rest), src, info, ws)
            } else if ((h == "unquote") || (h == "unquote-splicing")) {
                xac_wu_walk(xac_wu_push_nodes(tail(al_at(nd, 1)), env, al_wrap((qq - 1)), rest), src, info, ws)
            } else {
                xac_wu_walk(xac_wu_push_nodes(al_at(nd, 1), env, qq, rest), src, info, ws)
            }
        } else {
            let r = xac_wu_step_list(nd, src, env, info, rest, ws);
            xac_wu_walk(al_at(r, 0), src, info, al_at(r, 1))
        }
    }
}

/// Run `--warn=unreachable` analysis directly on user source `src` with fail-closed `xa-std-parse-lisp` parity checking.
// !caps: !try
pub fn xac_warn_analyze_unreachable(src: String) -> Vec<Vec<Val>> {
    let pr = xa_try(
        (|| {
            xa_std_parse_lisp(src)
        })
    );
    if (!(al_eq(al_at(pr, 0), sym("ok")))) {
        None
    } else {
        let rtops = al_at(pr, 1);
        let stops = xac_wu_parse_loop(src, 0, src.len(), 1, 0, None, None);
        let verified = if (stops.is_none() || (!(stops.len() == rtops.len()))) {
            None
        } else {
            xac_wu_filter_parity(stops, rtops, None)
        };
        if verified.is_none() {
            None
        } else {
            let info = xac_wu_collect_top_info(stops, HashMap::new(), None, HashMap::new());
            xac_wu_walk(xac_wu_push_nodes(verified, HashMap::new(), 0, None), src, info, None)
        }
    }
}

/// Extract declared lowercased field type names (`""` when untyped or non-atomic) from variant field specs `fs`.
// local
fn xac_wne_field_types(fs: Vec<Vec<Val>>, acc: Vec<String>) -> Vec<String> {
    if fs.is_none() {
        reverse(acc)
    } else {
        let f = head(fs);
        let ft = if (al_eq(al_at(f, 0), sym("list")) && pairp(al_at(f, 1)) && pairp(tail(al_at(f, 1)))) {
            xac_wu_sym_low(nth(1, al_at(f, 1)))
        } else {
            ""
        };
        xac_wne_field_types(tail(fs), cons(ft, acc))
    }
}

/// Extract constructor descriptors `(vec low-name orig-name arity ftypes)` from `(data TypeName (Ctor ...) ...)`,
/// skipping `:keyword` option pairs (e.g. `:derive (...)`).
// local
fn xac_wne_data_ctors(vs: Vec<Vec<Val>>, acc: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if vs.is_none() {
        reverse(acc)
    } else {
        let v = head(vs);
        let k = al_at(v, 0);
        if ((al_eq(k, sym("sym")) || al_eq(k, sym("bsym"))) &&
            ((al_at(v, 1)).len() > 0) &&
            (al_at(al_at(v, 1), 0) == 58)) {
            xac_wne_data_ctors((if pairp(tail(vs)) { tail(tail(vs)) } else { None }), acc)
        } else if (al_eq(k, sym("list")) &&
            pairp(al_at(v, 1)) &&
            (al_eq(al_at(head(al_at(v, 1)), 0), sym("sym")) ||
                al_eq(al_at(head(al_at(v, 1)), 0), sym("bsym"))) &&
            ((al_at(head(al_at(v, 1)), 1)).len() > 0) &&
            (al_at(al_at(head(al_at(v, 1)), 1), 0) == 58)) {
            xac_wne_data_ctors(tail(vs), acc)
        } else if (al_eq(k, sym("sym")) || al_eq(k, sym("bsym"))) {
            let orig = al_at(v, 1);
            xac_wne_data_ctors(tail(vs), (if (orig.len() > 0) { cons(vec![string_downcase(orig), orig, 0, None], acc) } else { acc }))
        } else if (al_eq(k, sym("list")) &&
            pairp(al_at(v, 1)) &&
            (al_eq(al_at(head(al_at(v, 1)), 0), sym("sym")) ||
                al_eq(al_at(head(al_at(v, 1)), 0), sym("bsym")))) {
            let elems = al_at(v, 1);
            let orig = al_at(head(elems), 1);
            let ar = tail(elems).len();
            let fts = xac_wne_field_types(tail(elems), None);
            xac_wne_data_ctors(tail(vs), (if (orig.len() > 0) { cons(vec![string_downcase(orig), orig, ar, fts], acc) } else { acc }))
        } else {
            xac_wne_data_ctors(tail(vs), acc)
        }
    }
}

/// Register lowercased constructor names from `ctors` for `tlow` into `ctor-adt` (marking collisions as `""`).
// local
fn xac_wne_reg_ctors(ctors: Vec<Vec<Val>>, tlow: String, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ctors.is_none() {
        m
    } else {
        let c = al_at(head(ctors), 0);
        let prev = m.get(c);
        let val = (if prev.is_none() { tlow } else { (if (prev == tlow) { tlow } else { "" }) });
        xac_wne_reg_ctors(tail(ctors), tlow, map_put(m, c, val))
    }
}

/// Explicit-stack collector over top-level and `(module ...)` forms building `(cons adt-m c2a)` in O(1) call stack.
// local
fn xac_wne_collect_adts_stk(forms: Vec<Vec<Val>>, stk: Vec<Vec<Vec<Val>>>, adt_m: HashMap<Val, Val>, c2a: HashMap<Val, Val>) -> (HashMap<Val, Val>, HashMap<Val, Val>) {
    if forms.is_none() {
        if stk.is_none() {
            cons(adt_m, c2a)
        } else {
            xac_wne_collect_adts_stk(head(stk), tail(stk), adt_m, c2a)
        }
    } else {
        let nd = head(forms);
        let rem = tail(forms);
        let h = xac_wu_head(nd);
        if ((h == "module") && al_eq(al_at(nd, 0), sym("list")) && pairp(tail(al_at(nd, 1)))) {
            xac_wne_collect_adts_stk(tail(tail(al_at(nd, 1))), (if rem.is_none() { stk } else { cons(rem, stk) }), adt_m, c2a)
        } else if ((h == "data") &&
            al_eq(al_at(nd, 0), sym("list")) &&
            pairp(tail(al_at(nd, 1))) &&
            pairp(tail(tail(al_at(nd, 1))))) {
            let tn_nd = nth(1, al_at(nd, 1));
            let orig = (if (al_eq(al_at(tn_nd, 0), sym("sym")) || al_eq(al_at(tn_nd, 0), sym("bsym"))) { al_at(tn_nd, 1) } else { (if (al_eq(al_at(tn_nd, 0), sym("list")) &&
                pairp(al_at(tn_nd, 1)) &&
                (al_eq(al_at(head(al_at(tn_nd, 1)), 0), sym("sym")) ||
                    al_eq(al_at(head(al_at(tn_nd, 1)), 0), sym("bsym")))) { al_at(head(al_at(tn_nd, 1)), 1) } else { "" }) });
            let tlow = string_downcase(orig);
            let ctors = xac_wne_data_ctors(tail(tail(al_at(nd, 1))), None);
            if ((tlow.len() > 0) && pairp(ctors)) {
                let dup = adt_m.contains_key(tlow);
                xac_wne_collect_adts_stk(rem, stk, map_put(adt_m, tlow, (if al_truthy(&(dup)) { None } else { vec![orig, ctors] })), xac_wne_reg_ctors(ctors, (if al_truthy(&(dup)) { "" } else { tlow }), c2a))
            } else {
                xac_wne_collect_adts_stk(rem, stk, adt_m, c2a)
            }
        } else {
            xac_wne_collect_adts_stk(rem, stk, adt_m, c2a)
        }
    }
}

/// Collect `(cons adt-m c2a)` from top-level `(data ...)` forms (descending into `(module ...)` bodies);
/// `adt-m` maps lowercased type name -> `(vec orig-tname ctors)` (or `nil` on cross-module duplicate).
// local
fn xac_wne_collect_adts(forms: Vec<Vec<Val>>, adt_m: HashMap<Val, Val>, c2a: HashMap<Val, Val>) -> (HashMap<Val, Val>, HashMap<Val, Val>) {
    xac_wne_collect_adts_stk(forms, None, adt_m, c2a)
}

/// True when match arm `elems` carries a `:when` guard keyword (case-insensitive) at position 1.
// local
fn xac_wne_guarded_p(elems: Vec<Vec<Val>>) -> bool {
    (pairp(tail(elems)) && (xac_wu_sym_low(nth(1, elems)) == ":when"))
}

/// True when spanned pattern `pat` is an irrefutable wildcard or variable binder (not a literal, keyword, bool, or ADT ctor).
// local
fn xac_wne_irrefut_p(pat: Vec<Val>, c2a: HashMap<Val, Val>) -> bool {
    let pk = al_at(pat, 0);
    if (!(al_eq(pk, sym("sym")) || al_eq(pk, sym("bsym")))) {
        None
    } else {
        let nm = string_downcase(al_at(pat, 1));
        if ((nm == "_") || (nm == "else") || (nm == "otherwise")) {
            true
        } else if (!c2a.get(nm).is_none()) {
            None
        } else if ((nm == "nil") ||
            (nm == "t") ||
            (nm == "true") ||
            (nm == "false") ||
            ((nm.len() > 0) && (al_at(nm, 0) == 58))) {
            None
        } else {
            true
        }
    }
}

/// True when every subpattern in `ps` is irrefutable.
// local
fn xac_wne_all_irrefut_p(ps: Vec<Vec<Val>>, c2a: HashMap<Val, Val>) -> bool {
    if ps.is_none() {
        true
    } else if al_truthy(&(xac_wne_irrefut_p(head(ps), c2a))) {
        xac_wne_all_irrefut_p(tail(ps), c2a)
    } else {
        None
    }
}

/// Prepend a field-pattern row `row` onto constructor `cn`'s row list in `rows-m`.
// local
fn xac_wne_add_row(rows_m: HashMap<Val, Val>, cn: String, row: Vec<Vec<Val>>) -> HashMap<Val, Val> {
    map_put(rows_m, cn, cons(row, al_map_get_or(rows_m, cn, None)))
}

/// Fold pattern worklist `pats` (expanding `(or ...)` case-insensitively) into `(vec wild refs seen rows-m)`.
/// When `guarded` is true, only `refs` is updated so guarded arms identify the ADT without claiming coverage.
// local
fn xac_wne_scan_pats(pats: Vec<Vec<Val>>, c2a: HashMap<Val, Val>, guarded: bool, wild: bool, refs: HashMap<Val, Val>, seen: HashMap<Val, Val>, rows_m: HashMap<Val, Val>) -> Vec<Val> {
    if (pats.is_none() || ((!al_truthy(&(guarded))) && al_truthy(&(wild)))) {
        vec![wild, refs, seen, rows_m]
    } else {
        let pat = head(pats);
        let pk = al_at(pat, 0);
        if (al_eq(pk, sym("sym")) || al_eq(pk, sym("bsym"))) {
            let nm = string_downcase(al_at(pat, 1));
            if ((nm == "_") || (nm == "else") || (nm == "otherwise")) {
                xac_wne_scan_pats(tail(pats), c2a, guarded, (if al_truthy(&(guarded)) { wild } else { true }), refs, seen, rows_m)
            } else if (!c2a.get(nm).is_none()) {
                xac_wne_scan_pats(tail(pats), c2a, guarded, wild, map_put(refs, nm, true), (if al_truthy(&(guarded)) { seen } else { map_put(seen, nm, true) }), rows_m)
            } else if ((nm == "nil") ||
                (nm == "t") ||
                (nm == "true") ||
                (nm == "false") ||
                ((nm.len() > 0) && (al_at(nm, 0) == 58))) {
                xac_wne_scan_pats(tail(pats), c2a, guarded, wild, refs, seen, rows_m)
            } else {
                xac_wne_scan_pats(tail(pats), c2a, guarded, (if al_truthy(&(guarded)) { wild } else { true }), refs, seen, rows_m)
            }
        } else if (al_eq(pk, sym("list")) &&
            pairp(al_at(pat, 1)) &&
            (al_eq(al_at(head(al_at(pat, 1)), 0), sym("sym")) ||
                al_eq(al_at(head(al_at(pat, 1)), 0), sym("bsym")))) {
            let elems = al_at(pat, 1);
            let cn = string_downcase(al_at(head(elems), 1));
            let fargs = tail(elems);
            if (cn == "or") {
                xac_wne_scan_pats(append(fargs, tail(pats)), c2a, guarded, wild, refs, seen, rows_m)
            } else if (!c2a.get(cn).is_none()) {
                let refs1 = map_put(refs, cn, true);
                let irref = (if (!al_truthy(&(guarded))) { xac_wne_all_irrefut_p(fargs, c2a) } else { None });
                let seen1 = (if al_truthy(&(irref)) { map_put(seen, cn, true) } else { seen });
                let rows1 = if (al_truthy(&(guarded)) || al_truthy(&(irref))) {
                    rows_m
                } else {
                    xac_wne_add_row(rows_m, cn, fargs)
                };
                xac_wne_scan_pats(tail(pats), c2a, guarded, wild, refs1, seen1, rows1)
            } else {
                xac_wne_scan_pats(tail(pats), c2a, guarded, wild, refs, seen, rows_m)
            }
        } else {
            xac_wne_scan_pats(tail(pats), c2a, guarded, wild, refs, seen, rows_m)
        }
    }
}

/// True when spanned top-level arm pattern `pat` is bare `t` (an ADT match catch-all wildcard in Alien).
// local
fn xac_wne_top_t_p(pat: Vec<Val>) -> bool {
    (
        (al_eq(al_at(pat, 0), sym("sym")) || al_eq(al_at(pat, 0), sym("bsym"))) &&
        (string_downcase(al_at(pat, 1)) == "t")
    )
}

/// Scan match arms `(pat [:when g] body...)` returning `(vec has-catchall refs seen rows-m)`.
// local
fn xac_wne_scan_arms(arms: Vec<Vec<Val>>, c2a: HashMap<Val, Val>, wild: bool, refs: HashMap<Val, Val>, seen: HashMap<Val, Val>, rows_m: HashMap<Val, Val>) -> Vec<Val> {
    if (arms.is_none() || al_truthy(&(wild))) {
        vec![wild, refs, seen, rows_m]
    } else {
        let arm = head(arms);
        if ((!(al_eq(al_at(arm, 0), sym("list")))) || (al_at(arm, 1)).is_none()) {
            xac_wne_scan_arms(tail(arms), c2a, wild, refs, seen, rows_m)
        } else {
            let elems = al_at(arm, 1);
            let guarded = xac_wne_guarded_p(elems);
            let pat0 = head(elems);
            if ((!al_truthy(&(guarded))) && al_truthy(&(xac_wne_top_t_p(pat0)))) {
                vec![true, refs, seen, rows_m]
            } else {
                let st = xac_wne_scan_pats(vec![pat0], c2a, guarded, wild, refs, seen, rows_m);
                xac_wne_scan_arms(tail(arms), c2a, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3))
            }
        }
    }
}

/// Return element at 0-based index `idx` of pattern row `row`, or nil.
// local
fn xac_wne_row_at(row: Vec<Vec<Val>>, idx: i64) -> Val {
    if row.is_none() {
        None
    } else if (idx == 0) {
        head(row)
    } else {
        xac_wne_row_at(tail(row), al_wrap((idx - 1)))
    }
}

/// Find the first column index in `row` holding a refutable pattern, or -1 if all irrefutable.
// local
fn xac_wne_row_refut_col(row: Vec<Vec<Val>>, c2a: HashMap<Val, Val>, idx: i64) -> i64 {
    if row.is_none() {
        -1
    } else if (!(al_truthy(&(xac_wne_irrefut_p(head(row), c2a))))) {
        idx
    } else {
        xac_wne_row_refut_col(tail(row), c2a, al_wrap((idx + 1)))
    }
}

/// True when any row in `rows` has all irrefutable patterns.
// local
fn xac_wne_any_wild_row_p(rows: Vec<Vec<Vec<Val>>>, c2a: HashMap<Val, Val>) -> bool {
    if rows.is_none() {
        None
    } else if al_truthy(&(xac_wne_all_irrefut_p(head(rows), c2a))) {
        true
    } else {
        xac_wne_any_wild_row_p(tail(rows), c2a)
    }
}

/// Find the smallest column index across `rows` holding a refutable pattern, or -1.
// local
fn xac_wne_first_refut_col(rows: Vec<Vec<Vec<Val>>>, c2a: HashMap<Val, Val>, best: i64) -> i64 {
    if rows.is_none() {
        best
    } else {
        let c = xac_wne_row_refut_col(head(rows), c2a, 0);
        xac_wne_first_refut_col(tail(rows), c2a, (if ((c >= 0) && ((best < 0) || (c < best))) { c } else { best }))
    }
}

/// Inspect pattern `p` (expanding `(or ...)`) to update `(vec adt-name has-bool has-other)` for column classification.
// local
fn xac_wne_pat_col_info(ps: Vec<Vec<Val>>, c2a: HashMap<Val, Val>, adt: String, hbool: bool, hoth: bool) -> Vec<Val> {
    if (ps.is_none() || al_truthy(&(hoth))) {
        vec![adt, hbool, hoth]
    } else {
        let p = head(ps);
        let pk = al_at(p, 0);
        if al_truthy(&(xac_wne_irrefut_p(p, c2a))) {
            xac_wne_pat_col_info(tail(ps), c2a, adt, hbool, hoth)
        } else if (al_eq(pk, sym("sym")) || al_eq(pk, sym("bsym"))) {
            let nm = string_downcase(al_at(p, 1));
            if ((nm == "t") || (nm == "true") || (nm == "nil") || (nm == "false")) {
                xac_wne_pat_col_info(tail(ps), c2a, adt, true, hoth)
            } else if (!c2a.get(nm).is_none()) {
                let tn = al_map_get_or(c2a, nm, "");
                if ((tn == "") || ((!(adt == "")) && (!(adt == tn)))) {
                    vec!["", hbool, true]
                } else {
                    xac_wne_pat_col_info(tail(ps), c2a, tn, hbool, hoth)
                }
            } else {
                vec!["", hbool, true]
            }
        } else if (al_eq(pk, sym("list")) &&
            pairp(al_at(p, 1)) &&
            (al_eq(al_at(head(al_at(p, 1)), 0), sym("sym")) ||
                al_eq(al_at(head(al_at(p, 1)), 0), sym("bsym")))) {
            let cn = string_downcase(al_at(head(al_at(p, 1)), 1));
            if (cn == "or") {
                xac_wne_pat_col_info(append(tail(al_at(p, 1)), tail(ps)), c2a, adt, hbool, hoth)
            } else if (!c2a.get(cn).is_none()) {
                let tn = al_map_get_or(c2a, cn, "");
                if ((tn == "") || ((!(adt == "")) && (!(adt == tn)))) {
                    vec!["", hbool, true]
                } else {
                    xac_wne_pat_col_info(tail(ps), c2a, tn, hbool, hoth)
                }
            } else {
                vec!["", hbool, true]
            }
        } else {
            vec!["", hbool, true]
        }
    }
}

/// Classify column `col` across all `rows` as `(vec adt-name has-bool has-other)`.
// local
fn xac_wne_col_info(rows: Vec<Vec<Vec<Val>>>, col: i64, c2a: HashMap<Val, Val>, adt: String, hbool: bool, hoth: bool) -> Vec<Val> {
    if (rows.is_none() || al_truthy(&(hoth))) {
        vec![adt, hbool, hoth]
    } else {
        let p = xac_wne_row_at(head(rows), col);
        if p.is_none() {
            xac_wne_col_info(tail(rows), col, c2a, adt, hbool, hoth)
        } else {
            let st = xac_wne_pat_col_info(vec![p], c2a, adt, hbool, hoth);
            xac_wne_col_info(tail(rows), col, c2a, al_at(st, 0), al_at(st, 1), al_at(st, 2))
        }
    }
}

/// Build `n` synthetic wildcard pattern nodes.
// local
fn xac_wne_wild_n(n: i64, acc: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if (n <= 0) {
        acc
    } else {
        xac_wne_wild_n(al_wrap((n - 1)), cons(vec![sym("sym"), "_", 0, 0, 0, 0], acc))
    }
}

/// Replace column `col` in `row` with replacement pattern list `rep`.
// local
fn xac_wne_splice_col(row: Vec<Vec<Val>>, col: i64, rep: Vec<Vec<Val>>, acc: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if row.is_none() {
        reverse(acc)
    } else if (col == 0) {
        append(reverse(acc), append(rep, tail(row)))
    } else {
        xac_wne_splice_col(tail(row), al_wrap((col - 1)), rep, cons(head(row), acc))
    }
}

/// Collect subpattern lists matching constructor `(clow, arity)` from pattern worklist `ps` (expanding `(or ...)`),
/// deduplicating 0-arity matches and returning `'overflow` if expansion exceeds `cap` to prevent exponential DoS.
// local
fn xac_wne_match_ctor_pats(ps: Vec<Vec<Val>>, clow: String, arity: i64, c2a: HashMap<Val, Val>, cap: i64, cnt: i64, acc: Vec<Vec<Vec<Val>>>) -> Val {
    if (cnt > cap) {
        sym("overflow")
    } else if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let pk = al_at(p, 0);
        if al_truthy(&(xac_wne_irrefut_p(p, c2a))) {
            if ((arity == 0) && pairp(acc)) {
                xac_wne_match_ctor_pats(tail(ps), clow, arity, c2a, cap, cnt, acc)
            } else {
                xac_wne_match_ctor_pats(tail(ps), clow, arity, c2a, cap, al_wrap((cnt + 1)), cons(xac_wne_wild_n(arity, None), acc))
            }
        } else if (al_eq(pk, sym("sym")) || al_eq(pk, sym("bsym"))) {
            let nm = string_downcase(al_at(p, 1));
            if ((nm == clow) && (arity == 0)) {
                if pairp(acc) {
                    xac_wne_match_ctor_pats(tail(ps), clow, arity, c2a, cap, cnt, acc)
                } else {
                    xac_wne_match_ctor_pats(tail(ps), clow, arity, c2a, cap, al_wrap((cnt + 1)), cons(None, acc))
                }
            } else {
                xac_wne_match_ctor_pats(tail(ps), clow, arity, c2a, cap, cnt, acc)
            }
        } else if (al_eq(pk, sym("list")) &&
            pairp(al_at(p, 1)) &&
            (al_eq(al_at(head(al_at(p, 1)), 0), sym("sym")) ||
                al_eq(al_at(head(al_at(p, 1)), 0), sym("bsym")))) {
            let elems = al_at(p, 1);
            let cn = string_downcase(al_at(head(elems), 1));
            let fargs = tail(elems);
            if (cn == "or") {
                xac_wne_match_ctor_pats(append(fargs, tail(ps)), clow, arity, c2a, cap, cnt, acc)
            } else if ((cn == clow) && (fargs.len() == arity)) {
                if ((arity == 0) && pairp(acc)) {
                    xac_wne_match_ctor_pats(tail(ps), clow, arity, c2a, cap, cnt, acc)
                } else {
                    xac_wne_match_ctor_pats(tail(ps), clow, arity, c2a, cap, al_wrap((cnt + 1)), cons(fargs, acc))
                }
            } else {
                xac_wne_match_ctor_pats(tail(ps), clow, arity, c2a, cap, cnt, acc)
            }
        } else {
            xac_wne_match_ctor_pats(tail(ps), clow, arity, c2a, cap, cnt, acc)
        }
    }
}

/// Append spliced rows for each replacement subpattern list in `reps`, tracking row count against `cap`.
// local
fn xac_wne_push_spliced(row: Vec<Vec<Val>>, col: i64, reps: Vec<Vec<Vec<Val>>>, cap: i64, cnt: i64, acc: Vec<Vec<Vec<Val>>>) -> Val {
    if (cnt > cap) {
        sym("overflow")
    } else if reps.is_none() {
        cons(cnt, acc)
    } else {
        xac_wne_push_spliced(row, col, tail(reps), cap, al_wrap((cnt + 1)), cons(xac_wne_splice_col(row, col, head(reps), None), acc))
    }
}

/// Specialize pattern matrix `rows` on column `col` for ADT constructor `(clow, arity)`, returning `'overflow` past `cap` rows.
// local
fn xac_wne_spec_ctor(rows: Vec<Vec<Vec<Val>>>, col: i64, clow: String, arity: i64, c2a: HashMap<Val, Val>, cap: i64, cnt: i64, acc: Vec<Vec<Vec<Val>>>) -> Val {
    if (cnt > cap) {
        sym("overflow")
    } else if rows.is_none() {
        reverse(acc)
    } else {
        let row = head(rows);
        let p = xac_wne_row_at(row, col);
        let reps = if p.is_none() {
            None
        } else {
            xac_wne_match_ctor_pats(vec![p], clow, arity, c2a, cap, 0, None)
        };
        if al_eq(reps, sym("overflow")) {
            sym("overflow")
        } else {
            let pr = xac_wne_push_spliced(row, col, reps, cap, cnt, acc);
            if al_eq(pr, sym("overflow")) {
                sym("overflow")
            } else {
                xac_wne_spec_ctor(tail(rows), col, clow, arity, c2a, cap, head(pr), tail(pr))
            }
        }
    }
}

/// True when pattern worklist `ps` (expanding `(or ...)`) matches boolean value `want-t`.
// local
fn xac_wne_match_bool_p(ps: Vec<Vec<Val>>, want_t: bool, c2a: HashMap<Val, Val>) -> bool {
    if ps.is_none() {
        None
    } else {
        let p = head(ps);
        let pk = al_at(p, 0);
        if al_truthy(&(xac_wne_irrefut_p(p, c2a))) {
            true
        } else if (al_eq(pk, sym("sym")) || al_eq(pk, sym("bsym"))) {
            let nm = string_downcase(al_at(p, 1));
            if al_truthy(&(if al_truthy(&(want_t)) {
                ((nm == "t") || (nm == "true"))
            } else {
                ((nm == "nil") || (nm == "false"))
            })) {
                true
            } else {
                xac_wne_match_bool_p(tail(ps), want_t, c2a)
            }
        } else if (al_eq(pk, sym("list")) && pairp(al_at(p, 1)) && (xac_wu_sym_low(head(al_at(p, 1))) == "or")) {
            xac_wne_match_bool_p(append(tail(al_at(p, 1)), tail(ps)), want_t, c2a)
        } else {
            xac_wne_match_bool_p(tail(ps), want_t, c2a)
        }
    }
}

/// Specialize pattern matrix `rows` on column `col` for boolean `want-t`, returning `'overflow` past `cap` rows.
// local
fn xac_wne_spec_bool(rows: Vec<Vec<Vec<Val>>>, col: i64, want_t: bool, c2a: HashMap<Val, Val>, cap: i64, cnt: i64, acc: Vec<Vec<Vec<Val>>>) -> Val {
    if (cnt > cap) {
        sym("overflow")
    } else if rows.is_none() {
        reverse(acc)
    } else {
        let row = head(rows);
        let p = xac_wne_row_at(row, col);
        if ((!p.is_none()) && al_truthy(&(xac_wne_match_bool_p(vec![p], want_t, c2a)))) {
            xac_wne_spec_bool(tail(rows), col, want_t, c2a, cap, al_wrap((cnt + 1)), cons(xac_wne_splice_col(row, col, None, None), acc))
        } else {
            xac_wne_spec_bool(tail(rows), col, want_t, c2a, cap, cnt, acc)
        }
    }
}

/// Return string element at 0-based index `idx` of `xs`, or "".
// local
fn xac_wne_str_at(xs: Vec<String>, idx: i64) -> String {
    if xs.is_none() {
        ""
    } else if (idx == 0) {
        head(xs)
    } else {
        xac_wne_str_at(tail(xs), al_wrap((idx - 1)))
    }
}

/// Replace column `col` in field-type list `fts` with replacement type list `rep`.
// local
fn xac_wne_splice_fts(fts: Vec<String>, col: i64, rep: Vec<String>, acc: Vec<String>) -> Vec<String> {
    if fts.is_none() {
        reverse(acc)
    } else if (col == 0) {
        append(reverse(acc), append(rep, tail(fts)))
    } else {
        xac_wne_splice_fts(tail(fts), al_wrap((col - 1)), rep, cons(head(fts), acc))
    }
}

/// Check whether all ADT constructors `ctors` are exhausted by `rows` at column `col`, threading work `fuel`.
// local
fn xac_wne_ctors_exhaust_p(ctors: Vec<Vec<Val>>, rows: Vec<Vec<Vec<Val>>>, fts: Vec<String>, col: i64, adt_m: HashMap<Val, Val>, c2a: HashMap<Val, Val>, depth: i64, fuel: i64) -> (bool, i64) {
    if ctors.is_none() {
        cons(true, fuel)
    } else if (fuel <= 0) {
        cons(None, 0)
    } else {
        let cd = head(ctors);
        let spec = xac_wne_spec_ctor(rows, col, al_at(cd, 0), al_at(cd, 2), c2a, 256, 0, None);
        if (al_eq(spec, sym("overflow")) || (!pairp(spec))) {
            cons(None, al_wrap((fuel - 1)))
        } else {
            let fts1 = xac_wne_splice_fts(fts, col, al_at(cd, 3), None);
            let r1 = xac_wne_rows_exhaust_p(spec, fts1, adt_m, c2a, al_wrap((depth - 1)), al_wrap((fuel - 1)));
            if (!al_truthy(&(head(r1)))) {
                r1
            } else {
                xac_wne_ctors_exhaust_p(tail(ctors), rows, fts, col, adt_m, c2a, depth, tail(r1))
            }
        }
    }
}

/// Bounded Maranget matrix exhaustiveness check over unguarded refutable field-pattern rows for one variant,
/// returning `(cons exhausted-p rem-fuel)` capped at 256 rows/step and bounded total work `fuel`.
// local
fn xac_wne_rows_exhaust_p(rows: Vec<Vec<Vec<Val>>>, fts: Vec<String>, adt_m: HashMap<Val, Val>, c2a: HashMap<Val, Val>, depth: i64, fuel: i64) -> (bool, i64) {
    if rows.is_none() {
        cons(None, fuel)
    } else if al_truthy(&(xac_wne_any_wild_row_p(rows, c2a))) {
        cons(true, fuel)
    } else if ((depth <= 0) || (fuel <= 0)) {
        cons(None, 0)
    } else {
        let col = xac_wne_first_refut_col(rows, c2a, -1);
        if (col < 0) {
            cons(true, fuel)
        } else {
            let ci = xac_wne_col_info(rows, col, c2a, "", None, None);
            let adt = al_at(ci, 0);
            let hbool = al_at(ci, 1);
            let hoth = al_at(ci, 2);
            let ft = xac_wne_str_at(fts, col);
            if al_truthy(&(hoth)) {
                cons(None, al_wrap((fuel - 1)))
            } else if ((!(adt == "")) && (!al_truthy(&(hbool))) && (ft == adt)) {
                let rec = al_map_get_or(adt_m, adt, None);
                if rec.is_none() {
                    cons(None, al_wrap((fuel - 1)))
                } else {
                    xac_wne_ctors_exhaust_p(al_at(rec, 1), rows, fts, col, adt_m, c2a, depth, al_wrap((fuel - 1)))
                }
            } else if (al_truthy(&(hbool)) && (adt == "") && (ft == "bool")) {
                let fts1 = xac_wne_splice_fts(fts, col, None, None);
                let st = xac_wne_spec_bool(rows, col, true, c2a, 256, 0, None);
                if al_eq(st, sym("overflow")) {
                    cons(None, 0)
                } else {
                    let r1 = xac_wne_rows_exhaust_p(st, fts1, adt_m, c2a, al_wrap((depth - 1)), al_wrap((fuel - 1)));
                    if (!al_truthy(&(head(r1)))) {
                        r1
                    } else {
                        let sf = xac_wne_spec_bool(rows, col, None, c2a, 256, 0, None);
                        if al_eq(sf, sym("overflow")) {
                            cons(None, 0)
                        } else {
                            xac_wne_rows_exhaust_p(sf, fts1, adt_m, c2a, al_wrap((depth - 1)), tail(r1))
                        }
                    }
                }
            } else {
                cons(None, al_wrap((fuel - 1)))
            }
        }
    }
}

/// Resolve referenced constructor keys to a single unambiguous lowercased ADT type name, or "".
// local
fn xac_wne_match_adt(ks: Vec<String>, c2a: HashMap<Val, Val>, cur: String) -> String {
    if ks.is_none() {
        cur
    } else {
        let tn = al_map_get_or(c2a, head(ks), "");
        if (tn == "") {
            ""
        } else if (cur == "") {
            xac_wne_match_adt(tail(ks), c2a, tn)
        } else if (cur == tn) {
            xac_wne_match_adt(tail(ks), c2a, cur)
        } else {
            ""
        }
    }
}

/// Filter ADT constructor descriptors `ctors` keeping original names of variants not exhausted by `seen` or `rows-m`.
// local
fn xac_wne_missing(ctors: Vec<Vec<Val>>, seen: HashMap<Val, Val>, rows_m: HashMap<Val, Val>, adt_m: HashMap<Val, Val>, c2a: HashMap<Val, Val>, acc: Vec<String>) -> Vec<String> {
    if ctors.is_none() {
        reverse(acc)
    } else {
        let cd = head(ctors);
        let clow = al_at(cd, 0);
        let orig = al_at(cd, 1);
        let cov = if (!seen.get(clow).is_none()) {
            true
        } else {
            {
                let rs = al_map_get_or(rows_m, clow, None);
                if pairp(rs) {
                    head(xac_wne_rows_exhaust_p(rs, al_at(cd, 3), adt_m, c2a, 8, 1024))
                } else {
                    None
                }
            }
        };
        xac_wne_missing(tail(ctors), seen, rows_m, adt_m, c2a, (if al_truthy(&(cov)) { acc } else { cons(orig, acc) }))
    }
}

/// Push executable bodies of `(case scrut ((d1 ...) body...) ...)` onto the non-exhaustive walk stack without datum lists.
// local
fn xac_wne_push_case(cls: Vec<Vec<Val>>, stk: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        if (al_eq(al_at(cl, 0), sym("list")) && pairp(al_at(cl, 1))) {
            xac_wne_push_case(tail(cls), append(tail(al_at(cl, 1)), stk))
        } else {
            xac_wne_push_case(tail(cls), stk)
        }
    }
}

/// Walk spanned AST stack checking `(match ...)` forms for non-exhaustive ADT coverage (skipping quoted/decl/case datum bodies).
// local
fn xac_wne_walk(stk: Vec<Vec<Val>>, adt_m: HashMap<Val, Val>, c2a: HashMap<Val, Val>, ws: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if stk.is_none() {
        reverse(ws)
    } else {
        let nd = head(stk);
        let rest = tail(stk);
        let k = al_at(nd, 0);
        if (!(al_eq(k, sym("list")))) {
            xac_wne_walk(rest, adt_m, c2a, ws)
        } else {
            let elems = al_at(nd, 1);
            let h = xac_wu_head(nd);
            if ((h == "quote") ||
                (h == "quasiquote") ||
                (h == "defmacro") ||
                (h == "type") ||
                (h == "struct") ||
                (h == "defstruct") ||
                (h == "data") ||
                (h == "newtype") ||
                (h == "trait") ||
                (h == "import") ||
                (h == "export") ||
                (h == "extern-c") ||
                (h == "export-c")) {
                xac_wne_walk(rest, adt_m, c2a, ws)
            } else if ((h == "case") && pairp(tail(elems))) {
                xac_wne_walk(cons(head(tail(elems)), xac_wne_push_case(tail(tail(elems)), rest)), adt_m, c2a, ws)
            } else {
                let ws1 = if ((h == "match") && pairp(tail(elems)) && pairp(tail(tail(elems)))) {
                    {
                        let sr = xac_wne_scan_arms(tail(tail(elems)), c2a, None, HashMap::new(), HashMap::new(), HashMap::new());
                        let tlow = if al_truthy(&(al_at(sr, 0))) {
                            ""
                        } else {
                            xac_wne_match_adt(map_keys(al_at(sr, 1)), c2a, "")
                        };
                        let rec = (if (tlow == "") { None } else { al_map_get_or(adt_m, tlow, None) });
                        let miss = if rec.is_none() {
                            None
                        } else {
                            xac_wne_missing(al_at(rec, 1), al_at(sr, 2), al_at(sr, 3), adt_m, c2a, None)
                        };
                        if pairp(miss) {
                            cons(
                                vec![
                                    "non-exhaustive",
                                    al_at(rec, 0),
                                    concat("non-exhaustive match on ", al_at(rec, 0), ": missing ", string_join(miss, ", ")),
                                    al_at(nd, 2),
                                    al_at(nd, 3)
                                ],
                                ws
                            )
                        } else {
                            ws
                        }
                    }
                } else {
                    ws
                };
                xac_wne_walk(append(elems, rest), adt_m, c2a, ws1)
            }
        }
    }
}

/// Run `--warn=non-exhaustive` static ADT match exhaustiveness check on user source `src`.
// !caps: !try
pub fn xac_warn_analyze_non_exhaustive(src: String) -> Vec<Vec<Val>> {
    let pr = xa_try(
        (|| {
            xa_std_parse_lisp(src)
        })
    );
    if (!(al_eq(al_at(pr, 0), sym("ok")))) {
        None
    } else {
        let rtops = al_at(pr, 1);
        let stops = xac_wu_parse_loop(src, 0, src.len(), 1, 0, None, None);
        let verified = if (stops.is_none() || (!(stops.len() == rtops.len()))) {
            None
        } else {
            xac_wu_filter_parity(stops, rtops, None)
        };
        if verified.is_none() {
            None
        } else {
            let adts = xac_wne_collect_adts(verified, HashMap::new(), HashMap::new());
            if (head(adts).len() == 0) {
                None
            } else {
                xac_wne_walk(verified, head(adts), tail(adts), None)
            }
        }
    }
}

/// Check parameter list `ps` of function `fname` for untyped or explicit `any` parameters (case-insensitive).
// local
fn xac_wia_params(ps: Vec<Vec<Val>>, fname: String, ws: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if ps.is_none() {
        ws
    } else {
        let p = head(ps);
        let pk = al_at(p, 0);
        if (al_eq(pk, sym("sym")) || al_eq(pk, sym("bsym"))) {
            let nm = al_at(p, 1);
            let low = string_downcase(nm);
            if ((low == "&rest") ||
                (low == "&optional") ||
                (low == "&key") ||
                (low == "&body") ||
                ((nm.len() > 0) && (al_at(nm, 0) == 95))) {
                xac_wia_params(tail(ps), fname, ws)
            } else {
                xac_wia_params(tail(ps), fname, cons(
                    vec![
                        "implicit-any",
                        nm,
                        concat("parameter '", nm, "' in '", fname, "' has implicit any type"),
                        al_at(p, 2),
                        al_at(p, 3)
                    ],
                    ws
                ))
            }
        } else if (al_eq(pk, sym("list")) &&
            pairp(al_at(p, 1)) &&
            pairp(tail(al_at(p, 1))) &&
            (al_eq(al_at(head(al_at(p, 1)), 0), sym("sym")) ||
                al_eq(al_at(head(al_at(p, 1)), 0), sym("bsym")))) {
            let nm = al_at(head(al_at(p, 1)), 1);
            let ty = nth(1, al_at(p, 1));
            let is_any = (xac_wu_sym_low(ty) == "any");
            xac_wia_params(tail(ps), fname, if al_truthy(&(is_any)) {
                cons(
                    vec![
                        "implicit-any",
                        nm,
                        concat("parameter '", nm, "' in '", fname, "' has explicit any type"),
                        al_at(ty, 2),
                        al_at(ty, 3)
                    ],
                    ws
                )
            } else {
                ws
            })
        } else {
            xac_wia_params(tail(ps), fname, ws)
        }
    }
}

/// Check top-level `def`/`def-` forms (descending into `(module ...)` bodies) for implicit/explicit `any` signatures.
// local
fn xac_wia_walk(forms: Vec<Vec<Val>>, ws: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if forms.is_none() {
        reverse(ws)
    } else {
        let nd = head(forms);
        let h = xac_wu_head(nd);
        if ((h == "module") && al_eq(al_at(nd, 0), sym("list")) && pairp(tail(al_at(nd, 1)))) {
            xac_wia_walk(append(tail(tail(al_at(nd, 1))), tail(forms)), ws)
        } else if (((h == "def") || (h == "def-")) &&
            al_eq(al_at(nd, 0), sym("list")) &&
            pairp(tail(al_at(nd, 1))) &&
            pairp(tail(tail(al_at(nd, 1)))) &&
            pairp(tail(tail(tail(al_at(nd, 1)))))) {
            let elems = al_at(nd, 1);
            let nm_nd = nth(1, elems);
            let fname = (if (al_eq(al_at(nm_nd, 0), sym("sym")) || al_eq(al_at(nm_nd, 0), sym("bsym"))) { al_at(nm_nd, 1) } else { (if (al_eq(al_at(nm_nd, 0), sym("list")) &&
                pairp(al_at(nm_nd, 1)) &&
                (al_eq(al_at(head(al_at(nm_nd, 1)), 0), sym("sym")) ||
                    al_eq(al_at(head(al_at(nm_nd, 1)), 0), sym("bsym")))) { al_at(head(al_at(nm_nd, 1)), 1) } else { "" }) });
            let p_nd = nth(2, elems);
            let after = tail(tail(tail(elems)));
            if ((fname == "") || (al_at(fname, 0) == 95) || (!(al_eq(al_at(p_nd, 0), sym("list"))))) {
                xac_wia_walk(tail(forms), ws)
            } else {
                let ws1 = xac_wia_params(al_at(p_nd, 1), fname, ws);
                let has_arrow = (pairp(after) && (pairp(tail(after)) && (xac_wu_sym_low(head(after)) == "->")));
                let ret_any = (if al_truthy(&(has_arrow)) { (xac_wu_sym_low(nth(1, after)) == "any") } else { None });
                let ws2 = (if (!al_truthy(&(has_arrow))) { cons(
                    vec![
                        "implicit-any",
                        fname,
                        concat("function '", fname, "' omits return type annotation (implicit any)"),
                        al_at(nd, 2),
                        al_at(nd, 3)
                    ],
                    ws1
                ) } else { (if al_truthy(&(ret_any)) { cons(
                    vec![
                        "implicit-any",
                        fname,
                        concat("function '", fname, "' returns explicit any"),
                        al_at(nth(1, after), 2),
                        al_at(nth(1, after), 3)
                    ],
                    ws1
                ) } else { ws1 }) });
                xac_wia_walk(tail(forms), ws2)
            }
        } else {
            xac_wia_walk(tail(forms), ws)
        }
    }
}

/// Run `--warn=implicit-any` static check on user source `src` with fail-closed `xa-std-parse-lisp` parity checking.
// !caps: !try
pub fn xac_warn_analyze_implicit_any(src: String) -> Vec<Vec<Val>> {
    let pr = xa_try(
        (|| {
            xa_std_parse_lisp(src)
        })
    );
    if (!(al_eq(al_at(pr, 0), sym("ok")))) {
        None
    } else {
        let rtops = al_at(pr, 1);
        let stops = xac_wu_parse_loop(src, 0, src.len(), 1, 0, None, None);
        let verified = if (stops.is_none() || (!(stops.len() == rtops.len()))) {
            None
        } else {
            xac_wu_filter_parity(stops, rtops, None)
        };
        if verified.is_none() {
            None
        } else {
            xac_wia_walk(verified, None)
        }
    }
}

