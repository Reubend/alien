// [Alien pure view (rust) | 84 fns, 0 structs | 0 effectful]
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

/// Scan string literal state across [i, end)
/// Tail-recursive counter for leading ASCII spaces on a line.
// local
fn xaf_count_lead_spaces_loop(s: String, i: i64, n: i64, acc: i64) -> i64 {
    if (i >= n) {
        acc
    } else if (al_at(s, i) == 32) {
        xaf_count_lead_spaces_loop(s, al_wrap((i + 1)), n, al_wrap((acc + 1)))
    } else {
        acc
    }
}

/// Count leading ASCII space characters on a line to compute relative indentation shifts.
pub fn xaf_count_lead_spaces(s: Val, i: Val, n: Val) -> Val {
    xaf_count_lead_spaces_loop(s, i, n, 0)
}

/// Shift indentation of subsequent lines in a verbatim span while leaving multi-line string/|symbol| bodies
/// and blank/whitespace-only (including CRLF) lines untouched.
pub fn xaf_reindent_lines(s: Val, i: Val, n: Val, delta: Val, instr: Val, acc: Val) -> Val {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        let nl = bytes_find_byte(s, i, 10);
        let lend = (if (nl < 0) { n } else { nl });
        let nxt = (if (nl < 0) { n } else { al_wrap((nl + 1)) });
        let line = (&s[i..lend] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let nl_s = (if (nl < 0) { "" } else { "\n" });
        let instr2 = xaf_scan_mode(s, i, lend, instr, None);
        let hws_end = xaf_skip_horiz_ws(s, i, lend);
        if (al_truthy(&(xaf_lit_p(instr))) || (hws_end >= lend)) {
            xaf_reindent_lines(s, nxt, n, delta, instr2, cons(concat(line, nl_s), acc))
        } else {
            let lsp = xaf_count_lead_spaces(s, i, lend);
            let nind = al_wrap((lsp + delta));
            let cind = (if (nind < 0) { 0 } else { nind });
            let rest = (&s[al_wrap((i + lsp))..lend] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            xaf_reindent_lines(s, nxt, n, delta, instr2, cons(concat(xaf_spaces(cind), rest, nl_s), acc))
        }
    }
}

/// Emit an untouched source span verbatim, reindenting continuation lines only when its starting column changed.
pub fn xaf_reindent_span(src: Val, st: Val, en: Val, old_col: Val, new_col: Val) -> Val {
    let raw = (&src[st..en] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    if ((old_col == new_col) || (!al_truthy(&(xaf_has_nl(raw))))) {
        raw
    } else {
        let nl = bytes_find_byte(raw, 0, 10);
        let first = (&raw[0..al_wrap((nl + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let instr1 = xaf_scan_mode(raw, 0, nl, None, None);
        let delta = al_wrap((new_col - old_col));
        concat(first, xaf_reindent_lines(raw, al_wrap((nl + 1)), raw.len(), delta, instr1, None))
    }
}

/// Push a non-empty fragment onto reversed output list `acc`.
// local
fn xaf_push(s: String, acc: XafStrlist) -> XafStrlist {
    if (s.len() > 0) {
        cons(s, acc)
    } else {
        acc
    }
}

/// True when the last non-empty fragment in `acc` ends with a live `;` line comment (O(1) leaf check).
// local
fn xaf_acc_ends_with_cmt_p(acc: Val) -> bool {
    (if (!acc.is_none()) { xaf_has_trailing_line_cmt(head(acc)) } else { None })
}

/// Stream leading blank lines and `;` comments aligned to `col` directly onto reversed fragment list `acc`.
// local
fn xaf_emit_triv_acc(triv: Val, col: Val, acc: Val) -> Val {
    if triv.is_none() {
        acc
    } else {
        let t0 = head(triv);
        if al_eq(head(t0), sym("blank")) {
            xaf_emit_triv_acc(tail(triv), col, cons("\n", acc))
        } else {
            xaf_emit_triv_acc(tail(triv), col, cons("\n", cons(tail(t0), xaf_push(xaf_spaces(col), acc))))
        }
    }
}

/// Render leading blank lines and `;` comments aligned to the target column.
pub fn xaf_emit_triv(triv: Val, col: Val, acc: Val) -> Val {
    bytes_concat(reverse(xaf_emit_triv_acc(triv, col, acc)))
}

/// Close a streamed S-expression in `acc`, breaking onto a new indented line if trailing comments are present.
// local
fn xaf_emit_close_acc(acc: Val, trail: Val, col: Val) -> Val {
    let tr = xaf_strip_blank_triv(trail, None);
    let need_nl = (if (!tr.is_none()) { true } else { xaf_acc_ends_with_cmt_p(acc) });
    if al_truthy(&(need_nl)) {
        cons(")", xaf_push(xaf_spaces(col), xaf_emit_triv_acc(tr, col, cons("\n", acc))))
    } else {
        cons(")", acc)
    }
}

/// Close a formatted S-expression, breaking onto a new indented line if trailing comments are present.
pub fn xaf_emit_close(body_s: Val, trail: Val, col: Val) -> Val {
    bytes_concat(reverse(xaf_emit_close_acc(xaf_push(body_s, None), trail, col)))
}

/// Stream a CST item's node followed by any attached same-line EOL comment onto `acc`.
// local
fn xaf_emit_item_body_acc(src: Val, it: Val, col: Val, acc: Val) -> Val {
    let acc1 = xaf_emit_node_acc(src, xaf_item_node(it), col, acc);
    let eol = xaf_item_eol(it);
    if (eol.len() > 0) {
        cons(eol, cons(" ", acc1))
    } else {
        acc1
    }
}

/// Emit a CST item's node followed by any attached same-line EOL comment.
pub fn xaf_emit_item_body(src: Val, it: Val, col: Val) -> Val {
    bytes_concat(reverse(xaf_emit_item_body_acc(src, it, col, None)))
}

/// Stream a sequence of CST items one per line aligned to `col` onto `acc` without quadratic string copying.
// local
fn xaf_emit_lines_acc(src: Val, items: Val, col: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        let it = head(items);
        let acc1 = xaf_push(xaf_spaces(col), xaf_emit_triv_acc(xaf_item_triv(it), col, acc));
        let acc2 = xaf_emit_item_body_acc(src, it, col, acc1);
        let acc3 = (if tail(items).is_none() { acc2 } else { cons("\n", acc2) });
        xaf_emit_lines_acc(src, tail(items), col, acc3)
    }
}

/// Render a sequence of CST items one per line aligned to a common column.
pub fn xaf_emit_lines_loop(src: Val, items: Val, col: Val, acc: Val) -> Val {
    bytes_concat(reverse(xaf_emit_lines_acc(src, items, col, acc)))
}

/// Stream `let`/`let*` binding pairs aligned under the opening binding paren onto `acc`, keeping comments intact.
// local
fn xaf_emit_let_bnds_acc(src: Val, bitems: Val, bcol: Val, acc: Val, firstp: Val) -> Val {
    if bitems.is_none() {
        acc
    } else {
        let it = head(bitems);
        let tr = xaf_item_triv(it);
        let acc1 = if (al_truthy(&(firstp)) && tr.is_none()) {
            acc
        } else {
            xaf_push(xaf_spaces(bcol), xaf_emit_triv_acc(tr, bcol, (if al_truthy(&(firstp)) { cons("\n", acc) } else { acc })))
        };
        let acc2 = xaf_emit_item_body_acc(src, it, bcol, acc1);
        let acc3 = (if tail(bitems).is_none() { acc2 } else { cons("\n", acc2) });
        xaf_emit_let_bnds_acc(src, tail(bitems), bcol, acc3, None)
    }
}

/// Return the tighter of two column caps, where a negative cap means unbounded.
// local
fn xaf_min_end(a: i64, b: i64) -> i64 {
    if (a < 0) {
        b
    } else if (b < 0) {
        a
    } else if (a < b) {
        a
    } else {
        b
    }
}

/// Return true when `end-col` fits within optional column cap `max-end` (negative means unbounded).
// local
fn xaf_fits_end_p(end_col: i64, max_end: i64) -> bool {
    ((max_end < 0) || (end_col <= max_end))
}

/// Render a single CST item onto one line within `max-end`, or nil if multiline, over budget, or disallowed EOL comment.
pub fn xaf_try_emit_item_single(src: Val, it: Val, col: i64, max_end: i64, allow_eol: bool) -> Val {
    let eol = xaf_item_eol(it);
    let el = eol.len();
    if ((!al_truthy(&(allow_eol))) && (el > 0)) {
        None
    } else {
        let nd_max = (if ((max_end < 0) || (el == 0)) { max_end } else { al_wrap((max_end - al_wrap((el + 1)))) });
        let s = xaf_try_emit_single(src, xaf_item_node(it), col, nd_max);
        if s.is_none() {
            None
        } else if (el > 0) {
            concat(s, " ", eol)
        } else {
            s
        }
    }
}

/// Render call arguments onto one line with bounded column budget `max-end`, returning nil in O(1) once exceeded.
pub fn xaf_try_emit_inline_args(src: Val, items: Val, col: i64, max_end: i64, acc: Val) -> Val {
    if items.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let it = head(items);
        let tr = xaf_item_triv(it);
        let eol = xaf_item_eol(it);
        if ((!tr.is_none()) || (eol.len() > 0) || ((max_end >= 0) && (col >= max_end))) {
            None
        } else {
            let item_max = (if (max_end < 0) { -1 } else { al_wrap((max_end - 1)) });
            let s = xaf_try_emit_single(src, xaf_item_node(it), col, item_max);
            if s.is_none() {
                None
            } else {
                xaf_try_emit_inline_args(src, tail(items), (col + 1 + s.len()), max_end, cons(concat(" ", s), acc))
            }
        }
    }
}

/// True when a synthetic list node's special-form layout always emits at least one newline.
// local
fn xaf_list_always_ml_p(hn: Val, args: Val) -> bool {
    if hn.is_none() {
        None
    } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(al_at(xaf_item_node(head(args)), 0), sym("list"))) {
        true
    } else if ((hn == "->>") && pairp(args) && pairp(tail(args))) {
        true
    } else if ((hn == "cond") && pairp(args)) {
        true
    } else if ((hn == "if") && (xaf_list_len(args) >= 2)) {
        true
    } else if (al_truthy(&(xaf_defun_head_p(hn))) &&
        (xaf_list_len(args) >= 3) &&
        (!al_truthy(&(xaf_item_has_cmts_p(head(args))))) &&
        (!al_truthy(&(xaf_item_has_cmts_p(head(tail(args))))))) {
        true
    } else if (((hn == "mv-let") || (hn == "bind")) &&
        (xaf_list_len(args) >= 3) &&
        (!al_truthy(&(xaf_item_has_cmts_p(head(args)))))) {
        true
    } else if ((hn == "lambda") && pairp(args) && (!al_truthy(&(xaf_item_has_cmts_p(head(args)))))) {
        let (_lhdr, lbody) = xaf_skip_lambda_header(tail(args));
        (!lbody.is_none())
    } else if (pairp(args) &&
        pairp(tail(args)) &&
        ((hn == "case") || (hn == "match") || (hn == "module")) &&
        (!al_truthy(&(xaf_item_has_cmts_p(head(args)))))) {
        true
    } else if (pairp(args) &&
        al_truthy(&(xaf_trait_impl_head_p(hn))) &&
        al_eq(al_at(xaf_item_node(head(args)), 0), sym("list"))) {
        let (_hdr, members) = xaf_split_trait_impl_hdr(hn, args);
        (!members.is_none())
    } else if (pairp(args) && ((hn == "progn") || (hn == "with-arena") || (hn == "recv-match"))) {
        true
    } else if al_truthy(&({
        let bn = xaf_base_sym_name(hn);
        (
            pairp(args) &&
            (
                (xaf_list_len(args) >= 3) &&
                ((bn == "if-let") || ((bn == "when") || ((bn == "unless") || (bn == "when-let"))))
            )
        )
    })) {
        true
    } else {
        None
    }
}

/// Emit a synthetic `(hd arg ...)` list onto one line within `lim`, or nil if it wraps or exceeds budget.
// local
fn xaf_try_emit_list_inline(src: Val, hd_nd: Val, args: Val, trail: Val, col: i64, lim: i64) -> Val {
    if ((lim >= 0) && (al_wrap((col + 2)) >= lim)) {
        None
    } else {
        let hd_max = (if (lim < 0) { -1 } else { al_wrap((lim - (if args.is_none() { 1 } else { 2 }))) });
        let hd_s = xaf_try_emit_single(src, hd_nd, al_wrap((col + 1)), hd_max);
        if hd_s.is_none() {
            None
        } else if args.is_none() {
            if ((!((xaf_strip_blank_triv(trail, None)).is_none())) ||
                al_truthy(&(xaf_has_trailing_line_cmt(hd_s))) ||
                (!(al_truthy(&(xaf_fits_end_p((col + 2 + hd_s.len()), lim)))))) {
                None
            } else {
                concat("(", hd_s, ")")
            }
        } else if (!trail.is_none()) {
            None
        } else {
            let inl = xaf_try_emit_inline_args(src, args, (col + 1 + hd_s.len()), (if (lim < 0) { -1 } else { al_wrap((lim - 1)) }), None);
            if ((!inl.is_none()) && al_truthy(&(xaf_fits_end_p((col + 2 + hd_s.len() + inl.len()), lim)))) {
                concat("(", hd_s, inl, ")")
            } else {
                None
            }
        }
    }
}

/// Emit a synthetic list CST node onto one line within `max-end`, returning nil in O(1) when multiline.
// local
fn xaf_try_emit_list_single(src: Val, nd: Val, col: i64, max_end: i64) -> Val {
    let items = al_at(nd, 1);
    let trail = al_at(nd, 2);
    if items.is_none() {
        if ((xaf_strip_blank_triv(trail, None)).is_none() &&
            al_truthy(&(xaf_fits_end_p(al_wrap((col + 2)), max_end)))) {
            "()"
        } else {
            None
        }
    } else {
        let hd_it = head(items);
        let hd_nd = xaf_item_node(hd_it);
        let hn = xaf_sym_low(hd_nd);
        let args = tail(items);
        let tag = al_vec_get_or(nd, 6, None);
        if (al_truthy(&(xaf_item_has_cmts_p(hd_it))) || al_truthy(&(xaf_list_always_ml_p(hn, args)))) {
            None
        } else if ((hn == "->>") && pairp(args)) {
            let init_it = head(args);
            if ((!((xaf_strip_blank_triv(xaf_item_triv(init_it), None)).is_none())) ||
                (!((xaf_strip_blank_triv(trail, None)).is_none()))) {
                None
            } else {
                let is = xaf_try_emit_item_single(src, init_it, al_wrap((col + 5)), (if (max_end < 0) { -1 } else { al_wrap((max_end - 1)) }), None);
                if ((!is.is_none()) &&
                    (!al_truthy(&(xaf_has_trailing_line_cmt(is)))) &&
                    al_truthy(&(xaf_fits_end_p((col + 6 + is.len()), max_end)))) {
                    concat("(->> ", is, ")")
                } else {
                    None
                }
            }
        } else if ((hn == "cond") && args.is_none()) {
            if ((xaf_strip_blank_triv(trail, None)).is_none() &&
                al_truthy(&(xaf_fits_end_p(al_wrap((col + 6)), max_end)))) {
                "(cond)"
            } else {
                None
            }
        } else if (((hn == "progn") || (hn == "with-arena") || (hn == "recv-match")) && args.is_none()) {
            xaf_try_emit_list_inline(src, hd_nd, None, trail, col, max_end)
        } else if (pairp(args) &&
            tail(args).is_none() &&
            ((hn == "case") || (hn == "match") || (hn == "module") || (hn == "lambda")) &&
            (!al_truthy(&(xaf_item_has_cmts_p(head(args)))))) {
            if (!((xaf_strip_blank_triv(trail, None)).is_none())) {
                None
            } else {
                let hd_s = xaf_try_emit_single(src, hd_nd, al_wrap((col + 1)), (if (max_end < 0) { -1 } else { al_wrap((max_end - 2)) }));
                let a0_s = if hd_s.is_none() {
                    None
                } else {
                    xaf_try_emit_item_single(src, head(args), (col + hn.len() + 2), (if (max_end < 0) { -1 } else { al_wrap((max_end - 1)) }), None)
                };
                if ((!a0_s.is_none()) &&
                    (!al_truthy(&(xaf_has_trailing_line_cmt(a0_s)))) &&
                    al_truthy(&(xaf_fits_end_p((col + 3 + hd_s.len() + a0_s.len()), max_end)))) {
                    concat("(", hd_s, " ", a0_s, ")")
                } else {
                    None
                }
            }
        } else if (pairp(args) &&
            al_truthy(&(xaf_trait_impl_head_p(hn))) &&
            al_eq(al_at(xaf_item_node(head(args)), 0), sym("list"))) {
            None
        } else if al_eq(tag, sym("type-rec")) {
            xaf_try_emit_list_inline(src, hd_nd, args, trail, col, xaf_min_end(max_end, 88))
        } else if al_eq(tag, sym("t15-where-hdr")) {
            let lim = xaf_min_end(max_end, 80);
            let flat = xaf_t18b_flat_effect_header(src, nd, col);
            if ((!flat.is_none()) &&
                (!al_truthy(&(xaf_has_nl(flat)))) &&
                al_truthy(&(xaf_fits_end_p(al_wrap((col + flat.len())), lim)))) {
                flat
            } else if (!trail.is_none()) {
                None
            } else {
                let inl = xaf_try_emit_inline_args(src, items, al_wrap((col + 1)), lim, None);
                if ((!inl.is_none()) && al_truthy(&(xaf_fits_end_p((col + 1 + inl.len()), lim)))) {
                    concat("(", (&inl[1..inl.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), ")")
                } else {
                    None
                }
            }
        } else if al_eq(tag, sym("t18-ty-pat")) {
            xaf_try_emit_list_inline(src, hd_nd, args, trail, col, max_end)
        } else if al_eq(tag, sym("t18-bind-form")) {
            xaf_try_emit_list_inline(src, hd_nd, args, trail, col, xaf_min_end(max_end, 80))
        } else if al_eq(tag, sym("t21-len")) {
            let flat = xaf_t21_flat_len_node(src, nd, col);
            if (!flat.is_none()) {
                if ((!al_truthy(&(xaf_has_nl(flat)))) &&
                    al_truthy(&(xaf_fits_end_p(al_wrap((col + flat.len())), max_end)))) {
                    flat
                } else {
                    None
                }
            } else {
                xaf_try_emit_list_inline(src, hd_nd, args, trail, col, xaf_min_end(max_end, 80))
            }
        } else if al_eq(tag, sym("t21a-newtype")) {
            let lim = xaf_min_end(max_end, 88);
            let n = xaf_list_len(args);
            if (trail.is_none() && ((n == 2) || (n == 3))) {
                xaf_try_emit_list_inline(src, hd_nd, args, None, col, lim)
            } else {
                None
            }
        } else {
            let budget = (if al_eq(tag, sym("type-or")) { 88 } else { 80 });
            xaf_try_emit_list_inline(src, hd_nd, args, trail, col, xaf_min_end(max_end, budget))
        }
    }
}

/// Emit a synthetic dotted-pair CST node onto one line within `max-end`, or nil if multiline or over budget.
// local
fn xaf_try_emit_dot_single(src: Val, nd: Val, col: i64, max_end: i64) -> Val {
    let items = al_at(nd, 1);
    let tail_it = al_at(nd, 2);
    let trail = al_at(nd, 3);
    if ((!trail.is_none()) || (!xaf_item_triv(tail_it).is_none()) || (xaf_item_eol(tail_it).len() > 0)) {
        None
    } else {
        let dot_lim = xaf_min_end((if (max_end < 0) { 80 } else { al_wrap((max_end + 1)) }), 80);
        let inl_hd = xaf_try_emit_inline_args(src, items, al_wrap((col + 1)), al_wrap((dot_lim - 4)), None);
        if inl_hd.is_none() {
            None
        } else {
            let t_col = (col + 4 + inl_hd.len());
            let t_s = xaf_try_emit_single(src, xaf_item_node(tail_it), t_col, al_wrap((dot_lim - 1)));
            if ((!t_s.is_none()) &&
                ((col + 5 + inl_hd.len() + t_s.len()) <= 80) &&
                al_truthy(&(xaf_fits_end_p((col + 4 + inl_hd.len() + t_s.len()), max_end)))) {
                concat("(", (&inl_hd[1..inl_hd.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), " . ", t_s, ")")
            } else {
                None
            }
        }
    }
}

/// Emit a CST node onto a single line within optional column cap `max-end`, or return nil in O(<=88) steps.
pub fn xaf_try_emit_single(src: Val, nd: Val, col: i64, max_end: i64) -> Val {
    let st = xaf_node_start(nd);
    if (st >= 0) {
        let en = xaf_node_end(nd);
        let n = al_wrap((en - st));
        if ((!(al_truthy(&(xaf_fits_end_p(al_wrap((col + n)), max_end))))) ||
            (bytes_find_byte_in(src, st, en, 10) >= 0)) {
            None
        } else {
            (&src[st..en] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    } else {
        let k = al_at(nd, 0);
        if al_eq(k, sym("atom")) {
            let raw = al_at(nd, 1);
            if ((!(al_truthy(&(xaf_fits_end_p(al_wrap((col + raw.len())), max_end))))) ||
                al_truthy(&(xaf_has_nl(raw)))) {
                None
            } else {
                raw
            }
        } else if al_eq(k, sym("quote")) {
            let qi = al_at(nd, 2);
            let qstr = al_at(nd, 1);
            let qtr = xaf_strip_blank_triv(xaf_item_triv(qi), None);
            if (!qtr.is_none()) {
                None
            } else {
                let s = xaf_try_emit_item_single(src, qi, al_wrap((col + qstr.len())), max_end, true);
                if s.is_none() {
                    None
                } else {
                    concat(qstr, s)
                }
            }
        } else if al_eq(k, sym("dot")) {
            xaf_try_emit_dot_single(src, nd, col, max_end)
        } else if al_eq(k, sym("vec")) {
            let items = al_at(nd, 1);
            let trail = al_at(nd, 2);
            if items.is_none() {
                if ((xaf_strip_blank_triv(trail, None)).is_none() &&
                    al_truthy(&(xaf_fits_end_p(al_wrap((col + 3)), max_end)))) {
                    "#()"
                } else {
                    None
                }
            } else if (!trail.is_none()) {
                None
            } else {
                let lim = xaf_min_end(max_end, 78);
                let inl = xaf_try_emit_inline_args(src, items, al_wrap((col + 2)), lim, None);
                if ((!inl.is_none()) && al_truthy(&(xaf_fits_end_p((col + 2 + inl.len()), lim)))) {
                    concat("#(", (&inl[1..inl.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), ")")
                } else {
                    None
                }
            }
        } else if al_eq(k, sym("list")) {
            xaf_try_emit_list_single(src, nd, col, max_end)
        } else {
            None
        }
    }
}

/// Stream one `cond` clause inline if short and comment-free, otherwise as a multi-line indented block onto `acc`.
// local
fn xaf_emit_cond_clause_acc(src: Val, ci: Val, col: Val, acc: Val) -> Val {
    let cnd = xaf_item_node(ci);
    let acc0 = xaf_push(xaf_spaces(col), xaf_emit_triv_acc(xaf_item_triv(ci), col, acc));
    let eol = xaf_item_eol(ci);
    let add_eol = (|a| {
        if (eol.len() > 0) {
            cons(eol, cons(" ", a))
        } else {
            a
        }
    });
    if (!(al_eq(al_at(cnd, 0), sym("list")))) {
        add_eol(xaf_emit_node_acc(src, cnd, col, acc0))
    } else {
        let citems = al_at(cnd, 1);
        if (citems.is_none() || (xaf_node_start(cnd) >= 0)) {
            add_eol(xaf_emit_node_acc(src, cnd, col, acc0))
        } else if (xaf_list_len(citems) == 2) {
            let t_it = head(citems);
            let b_it = head(tail(citems));
            let t_tr = xaf_strip_blank_triv(xaf_item_triv(t_it), None);
            let b_tr = xaf_item_triv(b_it);
            let ts_inl = if (t_tr.is_none() && b_tr.is_none() && (al_at(cnd, 2)).is_none()) {
                xaf_try_emit_item_single(src, t_it, al_wrap((col + 1)), 77, None)
            } else {
                None
            };
            let bs_inline = if ((!ts_inl.is_none()) && (!al_truthy(&(xaf_has_trailing_line_cmt(ts_inl))))) {
                xaf_try_emit_item_single(src, b_it, (col + 2 + ts_inl.len()), 77, None)
            } else {
                None
            };
            if ((!bs_inline.is_none()) &&
                (!al_truthy(&(xaf_has_trailing_line_cmt(bs_inline)))) &&
                ((col + 3 + ts_inl.len() + bs_inline.len()) <= 78)) {
                add_eol(cons(")", cons(bs_inline, cons(" ", cons(ts_inl, cons("(", acc0))))))
            } else {
                let bcol = al_wrap((col + 1));
                let acc1 = if t_tr.is_none() {
                    xaf_emit_item_body_acc(src, t_it, bcol, cons("(", acc0))
                } else {
                    xaf_emit_item_body_acc(src, t_it, bcol, xaf_push(xaf_spaces(bcol), xaf_emit_triv_acc(t_tr, bcol, cons("(\n", acc0))))
                };
                let acc2 = xaf_push(xaf_spaces(bcol), xaf_emit_triv_acc(b_tr, bcol, cons("\n", acc1)));
                let acc3 = xaf_emit_item_body_acc(src, b_it, bcol, acc2);
                add_eol(xaf_emit_close_acc(acc3, al_at(cnd, 2), bcol))
            }
        } else {
            let t_it = head(citems);
            let t_tr = xaf_strip_blank_triv(xaf_item_triv(t_it), None);
            let bcol = al_wrap((col + 1));
            let acc1 = if t_tr.is_none() {
                xaf_emit_item_body_acc(src, t_it, bcol, cons("(", acc0))
            } else {
                xaf_emit_item_body_acc(src, t_it, bcol, xaf_push(xaf_spaces(bcol), xaf_emit_triv_acc(t_tr, bcol, cons("(\n", acc0))))
            };
            let acc2 = xaf_emit_lines_acc(src, tail(citems), bcol, cons("\n", acc1));
            add_eol(xaf_emit_close_acc(acc2, al_at(cnd, 2), bcol))
        }
    }
}

/// Stream all clauses of a `cond` form separated by newlines onto `acc`.
// local
fn xaf_emit_cond_clauses_acc(src: Val, cls: Val, col: Val, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else {
        let acc1 = xaf_emit_cond_clause_acc(src, head(cls), col, acc);
        let acc2 = (if tail(cls).is_none() { acc1 } else { cons("\n", acc1) });
        xaf_emit_cond_clauses_acc(src, tail(cls), col, acc2)
    }
}

/// Scan backward for `/` to separate module prefixes from base symbol names.
pub fn xaf_find_last_slash(s: Val, i: Val) -> Val {
    if (i < 0) {
        -1
    } else if (al_at(s, i) == 47) {
        i
    } else {
        xaf_find_last_slash(s, al_wrap((i - 1)))
    }
}

/// Strip any `mod/` qualifier from a symbol to recognize aliased Tier 1 layout forms.
pub fn xaf_base_sym_name(hn: Val) -> Val {
    if hn.is_none() {
        None
    } else {
        let sl = xaf_find_last_slash(hn, al_wrap((hn.len() - 1)));
        if (sl < 0) {
            hn
        } else {
            (&hn[al_wrap((sl + 1))..hn.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }
}

/// Compute the ending column of the final line of a rendered string that starts at `start-col`.
// local
fn xaf_last_line_col(s: String, start_col: i64) -> i64 {
    let nl = xaf_find_last_nl(s, al_wrap((s.len() - 1)));
    if (nl < 0) {
        al_wrap((start_col + s.len()))
    } else {
        al_wrap((al_wrap((s.len() - nl)) - 1))
    }
}

/// Stream a function definition's optional `-> RetType` and `!cap` annotations onto `acc`.
// local
fn xaf_emit_defun_hdr_acc(src: Val, hdr: Val, col: Val, hdr_col: Val, acc: Val) -> Val {
    if hdr.is_none() {
        acc
    } else {
        let lim = (if al_eq(al_vec_get_or(xaf_item_node(head(hdr)), 7, None), sym("t12-ret")) { 88 } else { -1 });
        let hs = xaf_try_emit_inline_args(src, hdr, hdr_col, lim, None);
        if ((!hs.is_none()) && ((lim < 0) || (al_wrap((hdr_col + hs.len())) <= 88))) {
            xaf_push(hs, acc)
        } else {
            let hcol = al_wrap((col + 2));
            let a_it = head(hdr);
            if (pairp(tail(hdr)) &&
                (xaf_sym_low(xaf_item_node(a_it)) == "->") &&
                (xaf_item_eol(a_it).len() == 0) &&
                xaf_item_triv(head(tail(hdr))).is_none()) {
                let acc1 = cons(
                    "-> ",
                    xaf_push(xaf_spaces(hcol), xaf_emit_triv_acc(xaf_item_triv(a_it), hcol, cons("\n", acc)))
                );
                let acc2 = xaf_emit_item_body_acc(src, head(tail(hdr)), al_wrap((hcol + 3)), acc1);
                let rest = tail(tail(hdr));
                if rest.is_none() {
                    acc2
                } else {
                    xaf_emit_lines_acc(src, rest, hcol, cons("\n", acc2))
                }
            } else {
                xaf_emit_lines_acc(src, hdr, hcol, cons("\n", acc))
            }
        }
    }
}

/// Render additional `trait` (`:super <arg>`) or parameterized `impl` (`<trait-app>`) header items
/// on the opening line when comment-free, breaking to `col + 2` only for leading trivia or prior EOL comments.
// local
fn xaf_emit_trait_hdr_rest(src: String, items: Vec<Vec<Val>>, col: i64, cur_col: i64, acc: XafStrlist) -> String {
    if items.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let it = head(items);
        let tr = xaf_item_triv(it);
        let eol = xaf_item_eol(it);
        let need_nl = ((cur_col < 0) || (!tr.is_none()));
        let icol = (if al_truthy(&(need_nl)) { al_wrap((col + 2)) } else { al_wrap((cur_col + 1)) });
        let pfx = if al_truthy(&(need_nl)) {
            concat("\n", xaf_emit_triv(tr, icol, None), xaf_spaces(icol))
        } else {
            " "
        };
        let bs = xaf_t18b_emit_trait_hdr_item(src, it, icol);
        let next_col = if ((eol.len() > 0) || al_truthy(&(xaf_has_nl(bs)))) {
            -1
        } else {
            al_wrap((icol + bs.len()))
        };
        xaf_emit_trait_hdr_rest(src, tail(items), col, next_col, cons(concat(pfx, bs), acc))
    }
}

/// Wave-T11 trait and impl arm of `xaf-emit-node-acc`: streams a `trait`/`impl` form's header and members onto `acc`.
// local
fn xaf_emit_trait_impl_acc(src: Val, hn: Val, args: Val, hd_s: Val, trail: Val, col: Val, acc: Val) -> Val {
    let (hdr, members) = xaf_split_trait_impl_hdr(hn, args);
    let a0 = head(hdr);
    let hdr_s = if xaf_item_triv(a0).is_none() {
        {
            let a0_col = (col + hn.len() + 2);
            let a0_s = xaf_t18b_emit_trait_hdr_item(src, a0, a0_col);
            let end_col = if ((xaf_item_eol(a0).len() > 0) || al_truthy(&(xaf_has_nl(a0_s)))) {
                -1
            } else {
                al_wrap((a0_col + a0_s.len()))
            };
            concat(" ", a0_s, xaf_emit_trait_hdr_rest(src, tail(hdr), col, end_col, None))
        }
    } else {
        xaf_emit_trait_hdr_rest(src, hdr, col, -1, None)
    };
    let acc1 = xaf_push(hdr_s, xaf_push(hd_s, cons("(", acc)));
    let acc2 = if members.is_none() {
        acc1
    } else {
        xaf_emit_lines_acc(src, members, al_wrap((col + 2)), cons("\n", acc1))
    };
    xaf_emit_close_acc(acc2, trail, al_wrap((col + 2)))
}

/// Stream a dotted-pair CST node inline when short and comment-free, else multi-line onto `acc`.
// local
fn xaf_emit_dot_node_acc(src: Val, nd: Val, col: Val, acc: Val) -> Val {
    let inl = xaf_try_emit_dot_single(src, nd, col, 80);
    if (!inl.is_none()) {
        cons(inl, acc)
    } else {
        let items = al_at(nd, 1);
        let tail_it = al_at(nd, 2);
        let trail = al_at(nd, 3);
        let bcol = al_wrap((col + 2));
        let acc1 = xaf_emit_lines_acc(src, items, bcol, cons("(\n", acc));
        let acc2 = cons(
            ". ",
            xaf_push(xaf_spaces(bcol), xaf_emit_triv_acc(xaf_item_triv(tail_it), bcol, cons("\n", acc1)))
        );
        let acc3 = xaf_emit_item_body_acc(src, tail_it, al_wrap((bcol + 2)), acc2);
        xaf_emit_close_acc(acc3, trail, bcol)
    }
}

/// Stream a `let`/`let*`/`par-let` list node with aligned bindings and body lines onto `acc`.
// local
fn xaf_emit_list_let_acc(src: Val, hd_s: Val, hn: Val, args: Val, trail: Val, col: Val, acc: Val) -> Val {
    let bnds_it = head(args);
    let bnds_nd = xaf_item_node(bnds_it);
    let bitems = al_at(bnds_nd, 1);
    let bnds_tr = xaf_strip_blank_triv(xaf_item_triv(bnds_it), None);
    let bnds_eol = xaf_item_eol(bnds_it);
    let bcol = (if bnds_tr.is_none() { (col + hn.len() + 3) } else { al_wrap((col + 3)) });
    let acc1 = if bnds_tr.is_none() {
        cons(" ", xaf_push(hd_s, cons("(", acc)))
    } else {
        xaf_push(xaf_spaces(al_wrap((col + 2))), xaf_emit_triv_acc(bnds_tr, al_wrap((col + 2)), cons("\n", xaf_push(hd_s, cons("(", acc)))))
    };
    let acc2 = if bitems.is_none() {
        xaf_emit_close_acc(cons("(", acc1), al_at(bnds_nd, 2), bcol)
    } else {
        xaf_emit_close_acc(xaf_emit_let_bnds_acc(src, bitems, bcol, cons("(", acc1), true), al_at(bnds_nd, 2), bcol)
    };
    let acc3 = if (bnds_eol.len() > 0) {
        cons("\n", cons(bnds_eol, cons(" ", acc2)))
    } else {
        cons("\n", acc2)
    };
    let acc4 = xaf_emit_lines_acc(src, tail(args), al_wrap((col + 2)), acc3);
    xaf_emit_close_acc(acc4, trail, al_wrap((col + 2)))
}

/// Stream a `(->> init step ...)` thread form with one step per indented line onto `acc`.
// local
fn xaf_emit_list_thread_acc(src: Val, args: Val, trail: Val, col: Val, acc: Val) -> Val {
    let init_it = head(args);
    let steps = tail(args);
    let init_tr = xaf_strip_blank_triv(xaf_item_triv(init_it), None);
    if steps.is_none() {
        let acc1 = if init_tr.is_none() {
            xaf_emit_item_body_acc(src, init_it, al_wrap((col + 5)), cons("(->> ", acc))
        } else {
            xaf_emit_item_body_acc(src, init_it, al_wrap((col + 2)), xaf_push(xaf_spaces(al_wrap((col + 2))), xaf_emit_triv_acc(init_tr, al_wrap((col + 2)), cons("(->>\n", acc))))
        };
        xaf_emit_close_acc(acc1, trail, al_wrap((col + 2)))
    } else {
        let init_inl = if init_tr.is_none() {
            xaf_try_emit_item_single(src, init_it, al_wrap((col + 5)), -1, true)
        } else {
            None
        };
        let acc1 = if (!init_inl.is_none()) {
            cons("\n", cons(init_inl, cons("(->> ", acc)))
        } else {
            cons(
                "\n",
                xaf_emit_item_body_acc(src, init_it, al_wrap((col + 2)), xaf_push(xaf_spaces(al_wrap((col + 2))), xaf_emit_triv_acc(init_tr, al_wrap((col + 2)), cons("(->>\n", acc))))
            )
        };
        let acc2 = xaf_emit_lines_acc(src, steps, al_wrap((col + 2)), acc1);
        xaf_emit_close_acc(acc2, trail, al_wrap((col + 2)))
    }
}

/// Stream a `def`/`def-`/`defun`/`defun-local` form with its header, return type, and body onto `acc`.
// local
fn xaf_emit_list_defun_acc(src: Val, hd_s: Val, hn: Val, args: Val, trail: Val, col: Val, acc: Val) -> Val {
    let (hdr, body) = xaf_skip_defun_header(tail(tail(args)));
    let nm_col = (col + hn.len() + 2);
    let nm_s = xaf_emit_item_body(src, head(args), nm_col);
    let nm_ml = xaf_has_nl(nm_s);
    let ps_col = if al_truthy(&(nm_ml)) {
        al_wrap((col + 2))
    } else {
        al_wrap((al_wrap((nm_col + nm_s.len())) + 1))
    };
    let ps_sep = (if al_truthy(&(nm_ml)) { concat("\n", xaf_spaces(ps_col)) } else { " " });
    let ps_s = xaf_emit_item_body(src, head(tail(args)), ps_col);
    let hdr_col = al_wrap((xaf_last_line_col(ps_s, ps_col) + 1));
    let acc1 = xaf_push(ps_s, xaf_push(ps_sep, xaf_push(nm_s, cons(" ", xaf_push(hd_s, cons("(", acc))))));
    let acc2 = xaf_emit_defun_hdr_acc(src, hdr, col, hdr_col, acc1);
    let acc3 = xaf_emit_lines_acc(src, body, al_wrap((col + 2)), cons("\n", acc2));
    xaf_emit_close_acc(acc3, trail, al_wrap((col + 2)))
}

/// Stream a `mv-let` or `bind` form onto `acc`, breaking the producer onto its own line when wide.
// local
fn xaf_emit_list_mvlet_acc(src: Val, hd_s: Val, hn: Val, args: Val, trail: Val, col: Val, acc: Val) -> Val {
    let vs_s = xaf_emit_item_body(src, head(args), (col + hn.len() + 2));
    let pr_it = head(tail(args));
    let pr_col = (col + hn.len() + 3 + vs_s.len());
    let pr_inl = if xaf_item_triv(pr_it).is_none() {
        xaf_try_emit_item_single(src, pr_it, pr_col, 83, true)
    } else {
        None
    };
    let acc0 = xaf_push(vs_s, cons(" ", xaf_push(hd_s, cons("(", acc))));
    let acc1 = if ((!pr_inl.is_none()) && ((pr_col + 1 + pr_inl.len()) <= 84)) {
        cons("\n", cons(pr_inl, cons(" ", acc0)))
    } else {
        cons(
            "\n",
            xaf_emit_item_body_acc(src, pr_it, al_wrap((col + 2)), xaf_push(xaf_spaces(al_wrap((col + 2))), xaf_emit_triv_acc(xaf_item_triv(pr_it), al_wrap((col + 2)), cons("\n", acc0))))
        )
    };
    let acc2 = xaf_emit_lines_acc(src, tail(tail(args)), al_wrap((col + 2)), acc1);
    xaf_emit_close_acc(acc2, trail, al_wrap((col + 2)))
}

/// Stream a general call list inline when within budget (88 cols for tagged type-position singleton unions, 80 otherwise),
/// else one arg per line onto `acc`, streaming deep non-atom heads directly without materializing quadratic copies.
// local
fn xaf_emit_list_default_acc(src: Val, nd: Val, hd_nd: Val, args: Val, trail: Val, col: Val, acc: Val) -> Val {
    let budget = (if al_eq(al_vec_get_or(nd, 6, None), sym("type-or")) { 88 } else { 80 });
    let hd_inl = xaf_try_emit_single(src, hd_nd, al_wrap((col + 1)), al_wrap((budget - 1)));
    let hd_s = (if (!hd_inl.is_none()) { hd_inl } else { (if (args.is_none() || (col >= 73)) { None } else { xaf_emit_node(src, hd_nd, al_wrap((col + 1))) }) });
    if hd_s.is_none() {
        let acc1 = xaf_emit_node_acc(src, hd_nd, al_wrap((col + 1)), cons("(", acc));
        let acc2 = if args.is_none() {
            acc1
        } else {
            xaf_emit_lines_acc(src, args, al_wrap((col + 2)), cons("\n", acc1))
        };
        xaf_emit_close_acc(acc2, trail, al_wrap((col + 2)))
    } else {
        let inl = if (trail.is_none() && (!al_truthy(&(xaf_has_nl(hd_s))))) {
            xaf_try_emit_inline_args(src, args, (col + 1 + hd_s.len()), al_wrap((budget - 1)), None)
        } else {
            None
        };
        if ((!inl.is_none()) && ((col + 2 + hd_s.len() + inl.len()) <= budget)) {
            cons(")", xaf_push(inl, xaf_push(hd_s, cons("(", acc))))
        } else if args.is_none() {
            xaf_emit_close_acc(xaf_push(hd_s, cons("(", acc)), trail, al_wrap((col + 2)))
        } else {
            let a0_it = head(args);
            let a0_col = (col + 2 + hd_s.len());
            let a0_s = if xaf_item_triv(a0_it).is_none() {
                xaf_try_emit_item_single(src, a0_it, a0_col, 75, true)
            } else {
                None
            };
            if ((!a0_s.is_none()) && ((col + 3 + hd_s.len() + a0_s.len()) <= 76)) {
                let acc1 = cons(a0_s, cons(" ", xaf_push(hd_s, cons("(", acc))));
                let acc2 = if tail(args).is_none() {
                    acc1
                } else {
                    xaf_emit_lines_acc(src, tail(args), al_wrap((col + 2)), cons("\n", acc1))
                };
                xaf_emit_close_acc(acc2, trail, al_wrap((col + 2)))
            } else {
                xaf_emit_close_acc(xaf_emit_lines_acc(src, args, al_wrap((col + 2)), cons("\n", xaf_push(hd_s, cons("(", acc)))), trail, al_wrap((col + 2)))
            }
        }
    }
}

/// Render a general call list using the streaming accumulator emitter (compatibility wrapper for shard callers).
pub fn xaf_emit_list_default(src: Val, nd: Val, hd_s: Val, args: Val, trail: Val, col: Val) -> Val {
    let hd_nd = vec![sym("atom"), hd_s, string_downcase(hd_s), -1, -1, -1, None];
    bytes_concat(reverse(xaf_emit_list_default_acc(src, nd, hd_nd, args, trail, col, None)))
}

/// Stream a tagged special-layout list node (`type-rec`, `t15-where-hdr`, `t18-*`, `t21*`) onto `acc`.
// local
fn xaf_emit_list_tagged_acc(src: Val, nd: Val, hd_nd: Val, hn: Val, args: Val, trail: Val, col: Val, acc: Val) -> Val {
    let tag = al_vec_get_or(nd, 6, None);
    if al_eq(tag, sym("t15-where-hdr")) {
        xaf_push(xaf_t15_emit_where_hdr(src, nd, col), acc)
    } else if al_eq(tag, sym("t21-len")) {
        let flat = xaf_t21_flat_len_node(src, nd, col);
        if (!flat.is_none()) {
            xaf_push(flat, acc)
        } else {
            xaf_emit_list_default_acc(src, nd, hd_nd, args, trail, col, acc)
        }
    } else if (al_eq(tag, sym("type-rec")) ||
        al_eq(tag, sym("t18-ty-pat")) ||
        al_eq(tag, sym("t18-bind-form")) ||
        al_eq(tag, sym("t21a-newtype"))) {
        let hd_s = xaf_emit_node(src, hd_nd, al_wrap((col + 1)));
        xaf_push((if al_eq(tag, sym("type-rec")) { xaf_t15_emit_record(src, nd, hd_s, args, trail, col) } else { (if al_eq(tag, sym("t18-ty-pat")) { xaf_t18_emit_ty_pat(src, nd, hd_s, args, trail, col) } else { (if al_eq(tag, sym("t18-bind-form")) { xaf_t18_emit_bind_form(src, nd, hd_s, hn, args, trail, col) } else { xaf_t21a_emit_newtype(src, nd, hd_s, args, trail, col) }) }) }), acc)
    } else {
        xaf_emit_list_default_acc(src, nd, hd_nd, args, trail, col, acc)
    }
}

/// Stream a list CST node onto `acc` by dispatching special forms and macro layouts to focused streaming emitters.
// local
fn xaf_emit_list_node_acc(src: Val, nd: Val, col: Val, acc: Val) -> Val {
    let items = al_at(nd, 1);
    let trail = al_at(nd, 2);
    if items.is_none() {
        xaf_emit_close_acc(cons("(", acc), trail, al_wrap((col + 2)))
    } else {
        let hd_it = head(items);
        let hd_nd = xaf_item_node(hd_it);
        let hn = xaf_sym_low(hd_nd);
        let args = tail(items);
        if al_truthy(&(xaf_item_has_cmts_p(hd_it))) {
            let hd_tr = xaf_strip_blank_triv(xaf_item_triv(hd_it), None);
            let acc1 = if hd_tr.is_none() {
                xaf_emit_item_body_acc(src, hd_it, al_wrap((col + 1)), cons("(", acc))
            } else {
                xaf_emit_item_body_acc(src, hd_it, al_wrap((col + 2)), xaf_push(xaf_spaces(al_wrap((col + 2))), xaf_emit_triv_acc(hd_tr, al_wrap((col + 2)), cons("(\n", acc))))
            };
            let acc2 = if args.is_none() {
                acc1
            } else {
                xaf_emit_lines_acc(src, args, al_wrap((col + 2)), cons("\n", acc1))
            };
            xaf_emit_close_acc(acc2, trail, al_wrap((col + 2)))
        } else if hn.is_none() {
            xaf_emit_list_tagged_acc(src, nd, hd_nd, hn, args, trail, col, acc)
        } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(al_at(xaf_item_node(head(args)), 0), sym("list"))) {
            xaf_emit_list_let_acc(src, al_at(hd_nd, 1), hn, args, trail, col, acc)
        } else if ((hn == "->>") && pairp(args)) {
            xaf_emit_list_thread_acc(src, args, trail, col, acc)
        } else if (hn == "cond") {
            if args.is_none() {
                xaf_emit_close_acc(cons("(cond", acc), trail, al_wrap((col + 2)))
            } else {
                xaf_emit_close_acc(xaf_emit_cond_clauses_acc(src, args, al_wrap((col + 2)), cons("(cond\n", acc)), trail, al_wrap((col + 2)))
            }
        } else if ((hn == "if") && (xaf_list_len(args) >= 2)) {
            let t_it = head(args);
            let t_tr = xaf_strip_blank_triv(xaf_item_triv(t_it), None);
            let acc1 = if t_tr.is_none() {
                cons("\n", xaf_emit_item_body_acc(src, t_it, al_wrap((col + 4)), cons("(if ", acc)))
            } else {
                cons(
                    "\n",
                    xaf_emit_item_body_acc(src, t_it, al_wrap((col + 2)), xaf_push(xaf_spaces(al_wrap((col + 2))), xaf_emit_triv_acc(t_tr, al_wrap((col + 2)), cons("(if\n", acc))))
                )
            };
            let acc2 = xaf_emit_lines_acc(src, tail(args), al_wrap((col + 2)), acc1);
            xaf_emit_close_acc(acc2, trail, al_wrap((col + 2)))
        } else if (al_truthy(&(xaf_defun_head_p(hn))) &&
            (xaf_list_len(args) >= 3) &&
            (!al_truthy(&(xaf_item_has_cmts_p(head(args))))) &&
            (!al_truthy(&(xaf_item_has_cmts_p(head(tail(args))))))) {
            xaf_emit_list_defun_acc(src, al_at(hd_nd, 1), hn, args, trail, col, acc)
        } else if (((hn == "mv-let") || (hn == "bind")) &&
            (xaf_list_len(args) >= 3) &&
            (!al_truthy(&(xaf_item_has_cmts_p(head(args)))))) {
            xaf_emit_list_mvlet_acc(src, al_at(hd_nd, 1), hn, args, trail, col, acc)
        } else if ((hn == "lambda") && pairp(args) && (!al_truthy(&(xaf_item_has_cmts_p(head(args)))))) {
            let (lhdr, lbody) = xaf_skip_lambda_header(tail(args));
            let ps_col = (col + hn.len() + 2);
            let ps_s = xaf_emit_item_body(src, head(args), ps_col);
            let hdr_col = al_wrap((xaf_last_line_col(ps_s, ps_col) + 1));
            let acc1 = xaf_push(ps_s, cons(" ", xaf_push(al_at(hd_nd, 1), cons("(", acc))));
            let acc2 = xaf_emit_defun_hdr_acc(src, lhdr, col, hdr_col, acc1);
            let acc3 = if lbody.is_none() {
                acc2
            } else {
                xaf_emit_lines_acc(src, lbody, al_wrap((col + 2)), cons("\n", acc2))
            };
            xaf_emit_close_acc(acc3, trail, al_wrap((col + 2)))
        } else if (pairp(args) &&
            ((hn == "case") || (hn == "match") || (hn == "module")) &&
            (!al_truthy(&(xaf_item_has_cmts_p(head(args)))))) {
            let acc1 = xaf_emit_item_body_acc(src, head(args), (col + hn.len() + 2), cons(" ", xaf_push(al_at(hd_nd, 1), cons("(", acc))));
            let acc2 = if tail(args).is_none() {
                acc1
            } else {
                xaf_emit_lines_acc(src, tail(args), al_wrap((col + 2)), cons("\n", acc1))
            };
            xaf_emit_close_acc(acc2, trail, al_wrap((col + 2)))
        } else if (pairp(args) &&
            al_truthy(&(xaf_trait_impl_head_p(hn))) &&
            al_eq(al_at(xaf_item_node(head(args)), 0), sym("list"))) {
            xaf_emit_trait_impl_acc(src, hn, args, al_at(hd_nd, 1), trail, col, acc)
        } else if ((hn == "progn") || (hn == "with-arena") || (hn == "recv-match")) {
            if args.is_none() {
                xaf_emit_close_acc(xaf_push(al_at(hd_nd, 1), cons("(", acc)), trail, al_wrap((col + 2)))
            } else {
                xaf_emit_close_acc(xaf_emit_lines_acc(src, args, al_wrap((col + 2)), cons("\n", xaf_push(al_at(hd_nd, 1), cons("(", acc)))), trail, al_wrap((col + 2)))
            }
        } else if al_truthy(&({
            let bn = xaf_base_sym_name(hn);
            (
                pairp(args) &&
                (
                    (xaf_list_len(args) >= 3) &&
                    ((bn == "if-let") || ((bn == "when") || ((bn == "unless") || (bn == "when-let"))))
                )
            )
        })) {
            let hd_s = al_at(hd_nd, 1);
            let a0_it = head(args);
            let a0_s = if xaf_item_triv(a0_it).is_none() {
                xaf_try_emit_item_single(src, a0_it, (col + 2 + hd_s.len()), 75, true)
            } else {
                None
            };
            if ((!a0_s.is_none()) && ((col + 3 + hd_s.len() + a0_s.len()) <= 76)) {
                xaf_emit_close_acc(xaf_emit_lines_acc(src, tail(args), al_wrap((col + 2)), cons("\n", cons(a0_s, cons(" ", xaf_push(hd_s, cons("(", acc)))))), trail, al_wrap((col + 2)))
            } else {
                xaf_emit_close_acc(xaf_emit_lines_acc(src, args, al_wrap((col + 2)), cons("\n", xaf_push(hd_s, cons("(", acc)))), trail, al_wrap((col + 2)))
            }
        } else {
            xaf_emit_list_tagged_acc(src, nd, hd_nd, hn, args, trail, col, acc)
        }
    }
}

/// Stream a CST node onto `acc`: verbatim-reindent unmodified spans and lay out rewritten forms in O(output_size).
// local
fn xaf_emit_node_acc(src: Val, nd: Val, col: Val, acc: Val) -> Val {
    let st = xaf_node_start(nd);
    if (st >= 0) {
        xaf_push(xaf_reindent_span(src, st, xaf_node_end(nd), xaf_node_col(nd), col), acc)
    } else {
        let k = al_at(nd, 0);
        if al_eq(k, sym("atom")) {
            xaf_push(al_at(nd, 1), acc)
        } else if al_eq(k, sym("quote")) {
            let qi = al_at(nd, 2);
            let qtr = xaf_strip_blank_triv(xaf_item_triv(qi), None);
            if qtr.is_none() {
                xaf_emit_item_body_acc(src, qi, al_wrap((col + (al_at(nd, 1)).len())), xaf_push(al_at(nd, 1), acc))
            } else {
                xaf_emit_item_body_acc(src, qi, col, xaf_push(xaf_spaces(col), xaf_emit_triv_acc(qtr, col, cons("\n", xaf_push(al_at(nd, 1), acc)))))
            }
        } else if al_eq(k, sym("dot")) {
            xaf_emit_dot_node_acc(src, nd, col, acc)
        } else if al_eq(k, sym("vec")) {
            let items = al_at(nd, 1);
            let trail = al_at(nd, 2);
            if items.is_none() {
                xaf_emit_close_acc(cons("#(", acc), trail, al_wrap((col + 2)))
            } else {
                let inl = if trail.is_none() {
                    xaf_try_emit_inline_args(src, items, al_wrap((col + 2)), 78, None)
                } else {
                    None
                };
                if ((!inl.is_none()) && ((col + 2 + inl.len()) <= 78)) {
                    cons(
                        ")",
                        xaf_push((&inl[1..inl.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), cons("#(", acc))
                    )
                } else {
                    xaf_emit_close_acc(xaf_emit_lines_acc(src, items, al_wrap((col + 2)), cons("#(\n", acc)), trail, al_wrap((col + 2)))
                }
            }
        } else if al_eq(k, sym("list")) {
            xaf_emit_list_node_acc(src, nd, col, acc)
        } else {
            acc
        }
    }
}

/// Pretty-print a CST node: verbatim-reindent unmodified spans and lay out rewritten forms cleanly.
pub fn xaf_emit_node(src: Val, nd: Val, col: Val) -> Val {
    bytes_concat(reverse(xaf_emit_node_acc(src, nd, col, None)))
}

/// Render top-level CST items directly onto reversed fragment list `acc` for a single final `bytes-concat`.
pub fn xaf_emit_top_loop(src: Val, items: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        let it = head(items);
        let acc1 = xaf_emit_triv_acc(xaf_item_triv(it), 0, acc);
        let acc2 = xaf_emit_item_body_acc(src, it, 0, acc1);
        xaf_emit_top_loop(src, tail(items), cons("\n", acc2))
    }
}

/// Join formatted fragments once before checking the output against the compiler reader.
pub fn xaf_emit_checked(src: String, sb_pfx: String, items: Val, trail: Val) -> Val {
    let gitems = xaf_guard_lead_shebang(sb_pfx, items);
    let body = xaf_emit_top_loop(src, gitems, vec![sb_pfx]);
    let tail_s = xaf_emit_triv(trail, 0, None);
    xaf_checked_out(sb_pfx, bytes_concat(reverse(cons(tail_s, body))))
}

/// The compiler's own reader (pure builtin try-parse-lisp) is the oracle for what is valid source. Run it inside
/// an arena and drop the parsed AST immediately on ok so large files never pin tens of MB on the GC heap.
pub fn xaf_ref_parse(src: String) -> XafParseres {
    {
        // with-arena
        let r = try_parse_lisp(src);
        if al_eq(al_at(r, 0), sym("ok")) {
            cons(true, None)
        } else {
            cons(None, al_at(r, 1))
        }
    }
}

/// Bar-quote a bare atom (escaping '|' and '\') so a leading `#!` symbol cannot become a byte-0 shebang.
pub fn xaf_bar_escape_atom(s: String, i: i64, n: i64, acc: XafStrlist) -> String {
    if (i >= n) {
        bytes_concat(reverse(cons("|", acc)))
    } else {
        let c = al_at(s, i);
        if (c == 124) {
            xaf_bar_escape_atom(s, al_wrap((i + 1)), n, cons("\\|", acc))
        } else if (c == 92) {
            xaf_bar_escape_atom(s, al_wrap((i + 1)), n, cons("\\\\", acc))
        } else {
            xaf_bar_escape_atom(s, al_wrap((i + 1)), n, cons((&s[i..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
        }
    }
}

/// Guard the first top-level item against starting at byte offset 0 with `#!` when the input had no shebang.
pub fn xaf_guard_lead_shebang(sb_pfx: String, items: Val) -> Val {
    if ((sb_pfx.len() > 0) || items.is_none()) {
        items
    } else {
        let it = head(items);
        let nd = xaf_item_node(it);
        if (xaf_item_triv(it).is_none() &&
            al_eq(al_at(nd, 0), sym("atom")) &&
            al_truthy(&({
                let raw = al_at(nd, 1);
                ((raw.len() >= 2) && ((al_at(raw, 0) == 35) && (al_at(raw, 1) == 33)))
            }))) {
            let raw = al_at(nd, 1);
            let qraw = xaf_bar_escape_atom(raw, 0, raw.len(), vec!["|"]);
            let nnd = vec![sym("atom"), qraw, al_at(nd, 2), -1, -1, 0, true];
            cons(xaf_mk_item(None, nnd, xaf_item_eol(it)), tail(items))
        } else {
            items
        }
    }
}

/// Advance past ASCII whitespace and `;`-to-newline comments during zero-CST raw prescanning.
// local
fn xaf_raw_skip_ws(src: String, i: i64, n: i64) -> i64 {
    let p = bytes_skip_ws(src, i);
    if (p >= n) {
        n
    } else if (al_at(src, p) == 59) {
        let nl = bytes_find_byte(src, al_wrap((p + 1)), 10);
        if (nl < 0) {
            n
        } else {
            xaf_raw_skip_ws(src, al_wrap((nl + 1)), n)
        }
    } else {
        p
    }
}

/// Skip a balanced S-expression starting with `depth >= 1`, returning `(values 'fb p)` early if it passes `limit`.
// local
fn xaf_raw_skip_balanced_lim(src: String, i: i64, n: i64, limit: i64, depth: i64) -> Val {
    if (i >= n) {
        (None, n)
    } else {
        let c0 = al_at(src, i);
        let p = (if ((c0 == 41) || (c0 == 40)) { i } else { (if (c0 == 32) { {
            let j = al_wrap((i + 1));
            if ((j < n) &&
                al_truthy(&({
                    let c1 = al_at(src, j);
                    ((c1 > 32) && (!(c1 == 59)))
                }))) {
                j
            } else {
                xaf_raw_skip_ws(src, j, n)
            }
        } } else { (if ((c0 > 32) && (!(c0 == 59))) { i } else { xaf_raw_skip_ws(src, i, n) }) }) });
        if (p >= n) {
            (None, n)
        } else if (p > limit) {
            (sym("fb"), p)
        } else {
            let c = al_at(src, p);
            if (c == 41) {
                if (depth <= 1) {
                    (true, al_wrap((p + 1)))
                } else {
                    xaf_raw_skip_balanced_lim(src, al_wrap((p + 1)), n, limit, al_wrap((depth - 1)))
                }
            } else if (c == 40) {
                xaf_raw_skip_balanced_lim(src, al_wrap((p + 1)), n, limit, al_wrap((depth + 1)))
            } else if ((c == 35) && (al_wrap((p + 1)) < n) && (al_at(src, al_wrap((p + 1))) == 40)) {
                xaf_raw_skip_balanced_lim(src, al_wrap((p + 2)), n, limit, al_wrap((depth + 1)))
            } else if ((c == 34) || (c == 124)) {
                let (ok, end_pos, _ls) = xaf_skip_lit_loop(src, al_wrap((p + 1)), n, c, -1);
                if ok.is_none() {
                    (None, n)
                } else {
                    xaf_raw_skip_balanced_lim(src, end_pos, n, limit, depth)
                }
            } else if ((c == 39) || (c == 96)) {
                xaf_raw_skip_balanced_lim(src, al_wrap((p + 1)), n, limit, depth)
            } else if (c == 44) {
                let step = (if ((al_wrap((p + 1)) < n) && (al_at(src, al_wrap((p + 1))) == 64)) { 2 } else { 1 });
                xaf_raw_skip_balanced_lim(src, al_wrap((p + step)), n, limit, depth)
            } else {
                let end = bytes_scan_atom(src, p);
                xaf_raw_skip_balanced_lim(src, (if (end <= p) { al_wrap((p + 1)) } else { end }), n, limit, depth)
            }
        }
    }
}

/// Skip a balanced S-expression starting with `depth >= 1` after `(` or `#(`, returning `(values ok next-pos)` without CST allocation.
// local
fn xaf_raw_skip_balanced(src: String, i: i64, n: i64, depth: i64) -> Val {
    if (i >= n) {
        (None, n)
    } else {
        let c0 = al_at(src, i);
        let p = (if ((c0 == 41) || (c0 == 40)) { i } else { (if (c0 == 32) { {
            let j = al_wrap((i + 1));
            if ((j < n) &&
                al_truthy(&({
                    let c1 = al_at(src, j);
                    ((c1 > 32) && (!(c1 == 59)))
                }))) {
                j
            } else {
                xaf_raw_skip_ws(src, j, n)
            }
        } } else { (if ((c0 > 32) && (!(c0 == 59))) { i } else { xaf_raw_skip_ws(src, i, n) }) }) });
        if (p >= n) {
            (None, n)
        } else {
            let c = al_at(src, p);
            if (c == 41) {
                if (depth <= 1) {
                    (true, al_wrap((p + 1)))
                } else {
                    xaf_raw_skip_balanced(src, al_wrap((p + 1)), n, al_wrap((depth - 1)))
                }
            } else if (c == 40) {
                xaf_raw_skip_balanced(src, al_wrap((p + 1)), n, al_wrap((depth + 1)))
            } else if ((c == 35) && (al_wrap((p + 1)) < n) && (al_at(src, al_wrap((p + 1))) == 40)) {
                xaf_raw_skip_balanced(src, al_wrap((p + 2)), n, al_wrap((depth + 1)))
            } else if ((c == 34) || (c == 124)) {
                let (ok, end_pos, _ls) = xaf_skip_lit_loop(src, al_wrap((p + 1)), n, c, -1);
                if ok.is_none() {
                    (None, n)
                } else {
                    xaf_raw_skip_balanced(src, end_pos, n, depth)
                }
            } else if ((c == 39) || (c == 96)) {
                xaf_raw_skip_balanced(src, al_wrap((p + 1)), n, depth)
            } else if (c == 44) {
                let step = (if ((al_wrap((p + 1)) < n) && (al_at(src, al_wrap((p + 1))) == 64)) { 2 } else { 1 });
                xaf_raw_skip_balanced(src, al_wrap((p + step)), n, depth)
            } else {
                let end = bytes_scan_atom(src, p);
                xaf_raw_skip_balanced(src, (if (end <= p) { al_wrap((p + 1)) } else { end }), n, depth)
            }
        }
    }
}

/// Skip one single raw datum (used for quoted forms that `xaf-items-have-uq-or-imp-loop` does not descend into).
// local
fn xaf_raw_skip_datum(src: String, i: i64, n: i64) -> Val {
    let p = xaf_raw_skip_ws(src, i, n);
    if (p >= n) {
        (None, n)
    } else {
        let c = al_at(src, p);
        if (c == 41) {
            (None, p)
        } else if (c == 40) {
            xaf_raw_skip_balanced(src, al_wrap((p + 1)), n, 1)
        } else if ((c == 35) && (al_wrap((p + 1)) < n) && (al_at(src, al_wrap((p + 1))) == 40)) {
            xaf_raw_skip_balanced(src, al_wrap((p + 2)), n, 1)
        } else if ((c == 34) || (c == 124)) {
            let (ok, end_pos, _ls) = xaf_skip_lit_loop(src, al_wrap((p + 1)), n, c, -1);
            if ok.is_none() {
                (None, n)
            } else {
                (true, end_pos)
            }
        } else if ((c == 39) || (c == 96)) {
            xaf_raw_skip_datum(src, al_wrap((p + 1)), n)
        } else if (c == 44) {
            let step = (if ((al_wrap((p + 1)) < n) && (al_at(src, al_wrap((p + 1))) == 64)) { 2 } else { 1 });
            xaf_raw_skip_datum(src, al_wrap((p + step)), n)
        } else {
            let end = bytes_scan_atom(src, p);
            (true, (if (end <= p) { al_wrap((p + 1)) } else { end }))
        }
    }
}

/// Scan a balanced list body (`depth >= 1`) without building CST nodes, tracking whether any unquoted `(import ...)` or non-cap `!Type` appears.
// local
fn xaf_scan_uq_and_skip(src: String, i: i64, n: i64, depth: i64, at_head: bool, has_uq: bool) -> Val {
    let p = xaf_raw_skip_ws(src, i, n);
    if (p >= n) {
        (None, n, has_uq)
    } else {
        let c = al_at(src, p);
        if (c == 41) {
            if (depth <= 1) {
                (true, al_wrap((p + 1)), has_uq)
            } else {
                xaf_scan_uq_and_skip(src, al_wrap((p + 1)), n, al_wrap((depth - 1)), None, has_uq)
            }
        } else if (c == 40) {
            if al_truthy(&(has_uq)) {
                let (ok, end) = xaf_raw_skip_balanced(src, al_wrap((p + 1)), n, al_wrap((depth + 1)));
                (ok, end, true)
            } else {
                xaf_scan_uq_and_skip(src, al_wrap((p + 1)), n, al_wrap((depth + 1)), true, None)
            }
        } else if ((c == 35) && (al_wrap((p + 1)) < n) && (al_at(src, al_wrap((p + 1))) == 40)) {
            let (ok, end) = xaf_raw_skip_balanced(src, al_wrap((p + 2)), n, 1);
            if ok.is_none() {
                (None, n, has_uq)
            } else {
                xaf_scan_uq_and_skip(src, end, n, depth, None, has_uq)
            }
        } else if ((c == 39) || (c == 96) || (c == 44)) {
            let step = if ((c == 44) && (al_wrap((p + 1)) < n) && (al_at(src, al_wrap((p + 1))) == 64)) {
                2
            } else {
                1
            };
            let (ok, end) = xaf_raw_skip_datum(src, al_wrap((p + step)), n);
            if ok.is_none() {
                (None, n, has_uq)
            } else {
                xaf_scan_uq_and_skip(src, end, n, depth, None, has_uq)
            }
        } else if (c == 34) {
            let (ok, end, _ls) = xaf_skip_lit_loop(src, al_wrap((p + 1)), n, 34, -1);
            if ok.is_none() {
                (None, n, has_uq)
            } else {
                xaf_scan_uq_and_skip(src, end, n, depth, None, has_uq)
            }
        } else if (c == 124) {
            let (ok, end, _ls) = xaf_skip_lit_loop(src, al_wrap((p + 1)), n, 124, -1);
            if ok.is_none() {
                (None, n, has_uq)
            } else {
                let nuq = if al_truthy(&(has_uq)) {
                    true
                } else {
                    {
                        let low = xaf_bar_low((&src[p..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                        al_or(
                            (if al_truthy(&(at_head)) { (low == "import") } else { None }),
                            || ((low.len() > 1) && ((al_at(low, 0) == 33) && (!al_truthy(&(xaf_cap_sym_p(low))))))
                        )
                    }
                };
                if al_truthy(&(nuq)) {
                    let (ok2, end2) = xaf_raw_skip_balanced(src, end, n, depth);
                    (ok2, end2, true)
                } else {
                    xaf_scan_uq_and_skip(src, end, n, depth, None, None)
                }
            }
        } else {
            let end = bytes_scan_atom(src, p);
            let nuq = (if al_truthy(&(has_uq)) { true } else { (if ((c == 33) && (al_wrap((end - p)) > 1)) { (!(al_truthy(&(xaf_cap_sym_p(string_downcase((&src[p..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))))) } else { (if (al_truthy(&(at_head)) && (al_wrap((end - p)) == 6) && ((c == 105) || (c == 73))) { (string_downcase((&src[p..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) == "import") } else { None }) }) });
            if al_truthy(&(nuq)) {
                let (ok2, end2) = xaf_raw_skip_balanced(src, end, n, depth);
                (ok2, end2, true)
            } else {
                xaf_scan_uq_and_skip(src, end, n, depth, None, None)
            }
        }
    }
}

/// Extract the lowercased function name (second token or `(name ...)` head) from a raw `(def* ...)` header.
// local
fn xaf_raw_peek_defun_name(src: String, i: i64, n: i64) -> Val {
    let p0 = xaf_raw_skip_ws(src, i, n);
    if (p0 >= n) {
        None
    } else {
        let c0 = al_at(src, p0);
        let p = (if (c0 == 40) { xaf_raw_skip_ws(src, al_wrap((p0 + 1)), n) } else { p0 });
        if (p >= n) {
            None
        } else {
            let c = al_at(src, p);
            if ((c == 40) || (c == 41) || (c == 34) || (c == 39) || (c == 96) || (c == 44)) {
                None
            } else if (c == 124) {
                let (ok, end, _ls) = xaf_skip_lit_loop(src, al_wrap((p + 1)), n, 124, -1);
                if al_truthy(&(ok)) {
                    xaf_bar_low((&src[p..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
                } else {
                    None
                }
            } else {
                let end = bytes_scan_atom(src, p);
                let raw = (&src[p..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                if ((c <= 57) && ((c >= 48) || (c == 45) || (c == 43)) && al_truthy(&(xaf_atom_is_num_p(raw)))) {
                    None
                } else {
                    string_downcase(raw)
                }
            }
        }
    }
}

/// Confirm a raw `has-uq` hit on one top-level form at offset `p` via exact CST `xaf-items-have-uq-or-imp-loop` inside an arena.
// local
fn xaf_stream_confirm_uq(src: String, p: i64, n: i64) -> Symbol {
    {
        // with-arena
        let (st, it, _end, _ls) = xaf_parse_one_loop(src, p, n, 0, None, None, None);
        if (!(al_eq(st, sym("ok")))) {
            sym("err")
        } else if al_truthy(&(xaf_items_have_uq_or_imp_loop(vec![it], None))) {
            sym("yes")
        } else {
            sym("no")
        }
    }
}

/// Preserve declarations for scope analysis instead of skipping them as raw data.
// local
fn xaf_prescan_decl(src: String, pos: i64, n: i64, decls: Vec<Vec<Val>>, ldefs: HashMap<Val, Val>, has_uq: bool) -> Val {
    let (st, item, end, _ls) = xaf_parse_one_loop(src, pos, n, 0, None, None, None);
    if al_eq(st, sym("ok")) {
        xaf_stream_prescan(src, end, n, cons(item, decls), ldefs, has_uq)
    } else {
        (sym("err"), None, ldefs, has_uq)
    }
}

/// Skip a non-declaration list, confirming the first suspected unique type or import against exact CST syntax.
// local
fn xaf_prescan_list_body(src: String, start: i64, body: i64, n: i64, decls: Vec<Vec<Val>>, ldefs: HashMap<Val, Val>, has_uq: bool, scan_uq: bool) -> Val {
    if al_truthy(&(scan_uq)) {
        let (ok, end) = xaf_raw_skip_balanced(src, body, n, 1);
        if ok.is_none() {
            (sym("err"), None, ldefs, has_uq)
        } else if (!al_truthy(&(has_uq))) {
            let cf = xaf_stream_confirm_uq(src, start, n);
            if al_eq(cf, sym("err")) {
                (sym("err"), None, ldefs, has_uq)
            } else {
                xaf_stream_prescan(src, end, n, decls, ldefs, al_eq(cf, sym("yes")))
            }
        } else {
            xaf_stream_prescan(src, end, n, decls, ldefs, true)
        }
    } else {
        let (ok, end, found_uq) = xaf_scan_uq_and_skip(src, body, n, 1, None, None);
        if ok.is_none() {
            (sym("err"), None, ldefs, has_uq)
        } else if ((!al_truthy(&(has_uq))) && al_truthy(&(found_uq))) {
            let cf = xaf_stream_confirm_uq(src, start, n);
            if al_eq(cf, sym("err")) {
                (sym("err"), None, ldefs, has_uq)
            } else {
                xaf_stream_prescan(src, end, n, decls, ldefs, al_eq(cf, sym("yes")))
            }
        } else {
            xaf_stream_prescan(src, end, n, decls, ldefs, has_uq)
        }
    }
}

/// Pass 1 of streaming formatter: scan top-level forms collecting declaration CST items, local def names, and `!Type`/`import` presence.
// local
fn xaf_stream_prescan(src: String, i: i64, n: i64, decls: Vec<Vec<Val>>, ldefs: HashMap<Val, Val>, has_uq: bool) -> Val {
    let p = xaf_raw_skip_ws(src, i, n);
    if (p >= n) {
        (sym("ok"), reverse(decls), ldefs, has_uq)
    } else {
        let c = al_at(src, p);
        if (c == 41) {
            (sym("err"), None, ldefs, has_uq)
        } else if ((c == 39) || (c == 96) || (c == 44)) {
            let step = if ((c == 44) && (al_wrap((p + 1)) < n) && (al_at(src, al_wrap((p + 1))) == 64)) {
                2
            } else {
                1
            };
            let (ok, end) = xaf_raw_skip_datum(src, al_wrap((p + step)), n);
            if ok.is_none() {
                (sym("err"), None, ldefs, has_uq)
            } else {
                xaf_stream_prescan(src, end, n, decls, ldefs, has_uq)
            }
        } else if ((c == 35) && (al_wrap((p + 1)) < n) && (al_at(src, al_wrap((p + 1))) == 40)) {
            let (ok, end) = xaf_raw_skip_balanced(src, al_wrap((p + 2)), n, 1);
            if ok.is_none() {
                (sym("err"), None, ldefs, has_uq)
            } else {
                xaf_stream_prescan(src, end, n, decls, ldefs, has_uq)
            }
        } else if (c == 34) {
            let (ok, end, _ls) = xaf_skip_lit_loop(src, al_wrap((p + 1)), n, 34, -1);
            if ok.is_none() {
                (sym("err"), None, ldefs, has_uq)
            } else {
                xaf_stream_prescan(src, end, n, decls, ldefs, has_uq)
            }
        } else if (c == 124) {
            let (ok, end, _ls) = xaf_skip_lit_loop(src, al_wrap((p + 1)), n, 124, -1);
            if ok.is_none() {
                (sym("err"), None, ldefs, has_uq)
            } else {
                let nuq = if al_truthy(&(has_uq)) {
                    has_uq
                } else {
                    {
                        let low = xaf_bar_low((&src[p..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                        ((low.len() > 1) && ((al_at(low, 0) == 33) && (!al_truthy(&(xaf_cap_sym_p(low))))))
                    }
                };
                xaf_stream_prescan(src, end, n, decls, ldefs, nuq)
            }
        } else if (c == 40) {
            let hp = xaf_raw_skip_ws(src, al_wrap((p + 1)), n);
            if (hp >= n) {
                (sym("err"), None, ldefs, has_uq)
            } else {
                let hc = al_at(src, hp);
                if (hc == 41) {
                    xaf_stream_prescan(src, al_wrap((hp + 1)), n, decls, ldefs, has_uq)
                } else if (hc == 124) {
                    xaf_prescan_decl(src, p, n, decls, ldefs, has_uq)
                } else if ((hc == 40) ||
                    (hc == 34) ||
                    (hc == 39) ||
                    (hc == 96) ||
                    (hc == 44) ||
                    ((hc == 35) && (al_wrap((hp + 1)) < n) && (al_at(src, al_wrap((hp + 1))) == 40))) {
                    xaf_prescan_list_body(src, p, hp, n, decls, ldefs, has_uq, has_uq)
                } else {
                    let hend = bytes_scan_atom(src, hp);
                    let hlen = al_wrap((hend - hp));
                    let hn = string_downcase((&src[hp..hend] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                    if (hn == "module") {
                        let (ok, end) = xaf_raw_skip_balanced_lim(src, hend, n, al_wrap((p + (n >> 2))), 1);
                        if ok.is_none() {
                            (sym("err"), None, ldefs, has_uq)
                        } else if (al_eq(ok, sym("fb")) || (al_wrap((al_wrap((end - p)) * 4)) > n)) {
                            (sym("fallback"), None, ldefs, has_uq)
                        } else {
                            xaf_prescan_decl(src, p, n, decls, ldefs, has_uq)
                        }
                    } else if ((hn == "defmacro") ||
                        (hn == "import") ||
                        (hn == "type") ||
                        (hn == "struct") ||
                        (hn == "defstruct") ||
                        (hn == "data") ||
                        (hn == "newtype") ||
                        (hn == "trait") ||
                        (hn == "impl")) {
                        xaf_prescan_decl(src, p, n, decls, ldefs, has_uq)
                    } else if al_truthy(&(xaf_defun_head_p(hn))) {
                        let hp2 = xaf_raw_skip_ws(src, hend, n);
                        let poly_hdr = ((hp2 < n) && (al_at(src, hp2) == 40));
                        let fn_ = xaf_raw_peek_defun_name(src, hend, n);
                        let ldefs2 = (if fn_.is_none() { ldefs } else { map_put(ldefs, fn_, true) });
                        if al_truthy(&(poly_hdr)) {
                            xaf_prescan_decl(src, p, n, decls, ldefs2, has_uq)
                        } else {
                            xaf_prescan_list_body(src, p, hend, n, decls, ldefs2, has_uq, has_uq)
                        }
                    } else {
                        let nuq0 = if al_truthy(&(has_uq)) {
                            has_uq
                        } else {
                            ((hc == 33) && ((hlen > 1) && (!al_truthy(&(xaf_cap_sym_p(hn))))))
                        };
                        xaf_prescan_list_body(src, p, hend, n, decls, ldefs, has_uq, nuq0)
                    }
                }
            }
        } else {
            let end = bytes_scan_atom(src, p);
            let nuq = if al_truthy(&(has_uq)) {
                has_uq
            } else {
                (
                    (c == 33) &&
                    (
                        (al_wrap((end - p)) > 1) &&
                        (!(al_truthy(&(xaf_cap_sym_p(string_downcase((&src[p..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))))))
                    )
                )
            };
            xaf_stream_prescan(src, end, n, decls, ldefs, nuq)
        }
    }
}

/// Pass 2 of streaming formatter: parse, check structural indentation (when `chk-ind`), and check flattening one top-level form at a time inside its own arena.
// local
fn xaf_stream_check_loop(src: String, pos: i64, n: i64, ls: i64, b0: HashMap<Val, Val>, flags: Vec<Val>, chk_ind: bool) -> Symbol {
    let step = {
        let (st, it, next_pos, next_ls) = xaf_parse_one_loop(src, pos, n, ls, None, None, None);
        if al_eq(st, sym("eof")) {
            if (al_truthy(&(chk_ind)) && (!((xaf_ind_gap_edits(src, pos, n, 0, 0, None)).is_none()))) {
                vec![sym("changed"), next_pos, next_ls]
            } else {
                vec![sym("eof"), next_pos, next_ls]
            }
        } else if al_eq(st, sym("err")) {
            vec![sym("err"), 0, 0]
        } else {
            let nd = xaf_item_node(it);
            if (al_truthy(&(chk_ind)) &&
                ((!((xaf_ind_gap_edits(src, pos, xaf_node_start(nd), 0, 0, None)).is_none())) ||
                    (!((xaf_ind_top_edits(src, nd)).is_none())))) {
                vec![sym("changed"), next_pos, next_ls]
            } else if al_truthy(&(xaf_node_depth_gt_p(nd, 2048))) {
                vec![sym("ok"), next_pos, next_ls]
            } else if (xaf_list_head_low(nd) == "type") {
                let (chg, _nd2) = xaf_xform_type_decl_node(nd, b0, flags);
                vec![(if al_truthy(&(chg)) { sym("changed") } else { sym("ok") }), next_pos, next_ls]
            } else {
                let (chg, _nd2) = xaf_xform_node(nd, b0, flags);
                vec![(if al_truthy(&(chg)) { sym("changed") } else { sym("ok") }), next_pos, next_ls]
            }
        }
    };
    let st = al_at(step, 0);
    if al_eq(st, sym("ok")) {
        xaf_stream_check_loop(src, al_at(step, 1), n, al_at(step, 2), b0, flags, chk_ind)
    } else if al_eq(st, sym("eof")) {
        sym("clean")
    } else if al_eq(st, sym("changed")) {
        sym("changed")
    } else {
        sym("err")
    }
}

/// Format already-parsed CST items (building scope tables, transforming, emitting, and checking rewritten output).
// local
fn xaf_format_parsed(src: String, flags: Vec<Val>, items: Val, trail: Val) -> Val {
    let sb_pfx = (&src[0..xaf_shebang_end(src)] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    let has_uq = xaf_items_have_uq_or_imp_loop(items, None);
    let init_b0 = map_put(HashMap::new(), "__xaf_src__", src);
    let init_b = (if al_truthy(&(has_uq)) { map_put(init_b0, "__xaf_uq_file__", true) } else { init_b0 });
    let (b0, mmods, mexports) = xaf_collect_macros_with_mods(items, init_b);
    if al_truthy(&(al_vec_get_or(flags, 4, None))) {
        let fctx0 = xaf_build_fold_ctx_init(items, None, None);
        let aconf = xaf_collect_alias_conflicts(items, mmods, HashMap::new());
        let tim = xaf_collect_trait_impl_defs(items, HashMap::new());
        let b0t = (if (tim.len() == 0) { b0 } else { map_put(b0, "__xaf_tim_defs__", tim) });
        let b1 = map_put(map_put(map_put(map_put(b0t, "__xaf_mmods__", mmods), "__xaf_mexports__", mexports), "__xaf_file_topdefs__", al_at(fctx0, 2)), "__xaf_fold_ctx__", fctx0);
        let (chg, items2) = xaf_xform_scope_items(items, b1, flags, mmods, mexports, aconf, None, None);
        if (!al_truthy(&(chg))) {
            (true, None, src)
        } else {
            xaf_emit_checked(src, sb_pfx, items2, trail)
        }
    } else {
        let (chg, items2) = xaf_xform_decl_items(items, b0, flags, None, None);
        if (!al_truthy(&(chg))) {
            (true, None, src)
        } else {
            xaf_emit_checked(src, sb_pfx, items2, trail)
        }
    }
}

/// Re-run formatting up to `rem` times on rewritten output so any Wave-T12 type shifted past 88 cols
/// by an outer rewrite (such as `let` -> `let*`) wraps in the same call and guarantees fixed-point idempotence.
// local
fn xaf_stabilize_out(orig: String, cur: String, flags: Vec<Val>, rem: i64) -> Val {
    if ((rem <= 0) || al_truthy(&(al_vec_get_or(flags, 5, None)))) {
        (true, (!(orig == cur)), cur)
    } else {
        let res = {
            let (ok, items, trail) = xaf_parse_cst(cur);
            if ok.is_none() {
                vec![sym("err"), items, None]
            } else {
                let (fok, chg, out) = xaf_format_parsed(cur, flags, items, trail);
                vec![fok, chg, out]
            }
        };
        if (al_eq(al_at(res, 0), sym("err")) || (al_at(res, 0)).is_none()) {
            (None, al_at(res, 1), None)
        } else if (al_at(res, 1)).is_none() {
            (true, (!(orig == cur)), cur)
        } else {
            xaf_stabilize_out(orig, al_at(res, 2), flags, al_wrap((rem - 1)))
        }
    }
}

/// Run full-file CST formatting inside an arena, deferring `xaf-ref-parse` to syntax-error fallback and rewritten-output validation.
// local
fn xaf_format_full(src: String, flags: Vec<Val>) -> Val {
    let res = {
        let (ok, items, trail) = xaf_parse_cst(src);
        if ok.is_none() {
            vec![sym("parse-err"), items, None]
        } else {
            let (fok, chg, out) = xaf_format_parsed(src, flags, items, trail);
            vec![fok, chg, out]
        }
    };
    if al_eq(al_at(res, 0), sym("parse-err")) {
        let ref_ = xaf_ref_parse(src);
        if al_truthy(&(head(ref_))) {
            (None, concat("internal reader disagreement (parse-lisp accepts this source): ", al_at(res, 1)), None)
        } else {
            (None, tail(ref_), None)
        }
    } else if (al_truthy(&(al_at(res, 0))) && al_truthy(&(al_at(res, 1)))) {
        xaf_stabilize_out(src, al_at(res, 2), flags, 3)
    } else {
        (al_at(res, 0), al_at(res, 1), al_at(res, 2))
    }
}

/// Verify rewritten output still parses and preserves the exact byte-0 shebang prefix (fail closed).
pub fn xaf_checked_out(sb_pfx: String, out: String) -> Val {
    let chk = xaf_ref_parse(out);
    let out_sb = (&out[0..xaf_shebang_end(out)] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    if head(chk).is_none() {
        (None, concat("internal error: rewritten output does not parse: ", tail(chk)), None)
    } else if (!(out_sb == sb_pfx)) {
        (None, "internal error: rewritten output altered byte-0 shebang prefix", None)
    } else {
        (true, true, out)
    }
}

/// Leading horizontal whitespace bytes (space, tab, CR) that indentation replaces.
// local
fn xaf_ind_hws_p(c: i64) -> bool {
    ((c == 32) || ((c == 9) || (c == 13)))
}

/// True when only horizontal whitespace separates offset `pos` from the start of its line.
// local
fn xaf_ind_lead_p(src: String, pos: i64) -> bool {
    if (pos <= 0) {
        true
    } else if (al_at(src, al_wrap((pos - 1))) == 10) {
        true
    } else if al_truthy(&(xaf_ind_hws_p(al_at(src, al_wrap((pos - 1)))))) {
        xaf_ind_lead_p(src, al_wrap((pos - 1)))
    } else {
        None
    }
}

/// First offset in [i, end) that is not horizontal whitespace, or `end`.
// local
fn xaf_ind_skip_hws(src: String, i: i64, end: i64) -> i64 {
    if ((i < end) && al_truthy(&(xaf_ind_hws_p(al_at(src, i))))) {
        xaf_ind_skip_hws(src, al_wrap((i + 1)), end)
    } else {
        i
    }
}

/// Return column of `pos` when only horizontal whitespace precedes it on its line, or -1 otherwise.
// local
fn xaf_ind_lead_col_loop(src: String, i: i64, pos: i64) -> i64 {
    if (i <= 0) {
        pos
    } else if (al_at(src, al_wrap((i - 1))) == 10) {
        al_wrap((pos - i))
    } else if al_truthy(&(xaf_ind_hws_p(al_at(src, al_wrap((i - 1)))))) {
        xaf_ind_lead_col_loop(src, al_wrap((i - 1)), pos)
    } else {
        -1
    }
}

/// Shift spans for the line-leading `;` comments in the gap [i, end) between items: each moves to `target` unless the
/// shift `pd` of the enclosing span already puts it there. Uses bounded SIMD scan to skip comment-free gaps immediately.
// local
fn xaf_ind_gap_edits(src: String, i: i64, end: i64, target: i64, pd: i64, acc: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    let p = bytes_find_byte_in(src, i, end, 59);
    if (p < 0) {
        if acc.is_none() {
            None
        } else {
            reverse(acc)
        }
    } else {
        let nl = bytes_find_byte_in(src, p, end, 10);
        let eol = (if (nl < 0) { end } else { nl });
        let col = xaf_ind_lead_col_loop(src, p, p);
        let delta = al_wrap((target - col));
        let rec = ((col >= 0) && (!(delta == pd)));
        xaf_ind_gap_edits(src, eol, end, target, pd, (if al_truthy(&(rec)) { cons(vec![p, eol, delta], acc) } else { acc }))
    }
}

/// Shift spans for the body items of a module (`mod-p`) or definition and the comments around them, in source order:
/// each line-leading item goes to `target` unless the enclosing shift `pd` already puts it there, and a module's
/// definitions recurse with their own shift. `prev` ends the preceding item; `close` is the closing paren.
// local
fn xaf_ind_items_loop(src: String, items: Val, prev: i64, close: i64, target: i64, pd: i64, mod_p: bool, acc: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if items.is_none() {
        xaf_rev_append(acc, xaf_ind_gap_edits(src, prev, close, target, pd, None))
    } else {
        let nd = xaf_item_node(head(items));
        let st = xaf_node_start(nd);
        let cm = xaf_ind_gap_edits(src, prev, st, target, pd, None);
        let lead = xaf_ind_lead_p(src, st);
        let delta = al_wrap((target - xaf_node_col(nd)));
        let own = if (al_truthy(&(lead)) && (!(delta == pd))) {
            vec![vec![st, xaf_node_end(nd), delta]]
        } else {
            None
        };
        let inner = if (al_truthy(&(lead)) && al_truthy(&(mod_p))) {
            xaf_ind_body_edits(src, nd, target, delta, None)
        } else {
            None
        };
        xaf_ind_items_loop(src, tail(items), xaf_node_end(nd), close, target, pd, mod_p, xaf_rev_append(xaf_append(own, inner), xaf_rev_append(cm, acc)))
    }
}

/// Shift spans for the body of a definition, or of a `(module ...)` when `top-p`, whose head now starts at column
/// `ncol` after its own lines moved by `pd`; any other form yields none.
// local
fn xaf_ind_body_edits(src: String, nd: Vec<Val>, ncol: i64, pd: i64, top_p: bool) -> Vec<Vec<Val>> {
    let hn = xaf_list_head_low(nd);
    let items = (if hn.is_none() { None } else { al_at(nd, 1) });
    let close = al_wrap((xaf_node_end(nd) - 1));
    if (items.is_none() || tail(items).is_none() || tail(tail(items)).is_none()) {
        None
    } else if (hn == "module") {
        if al_truthy(&(top_p)) {
            xaf_ind_items_loop(src, tail(tail(items)), xaf_node_end(xaf_item_node(head(tail(items)))), close, al_wrap((ncol + 2)), pd, true, None)
        } else {
            None
        }
    } else if (al_truthy(&(xaf_defun_head_p(hn))) || (hn == "defmacro")) {
        let params = head(tail(tail(items)));
        let rest = tail(tail(tail(items)));
        let (hdr, body) = (if (hn == "defmacro") { (None, rest) } else { xaf_skip_defun_header(rest) });
        let last_hdr = (if hdr.is_none() { params } else { head(reverse(hdr)) });
        xaf_ind_items_loop(src, body, xaf_node_end(xaf_item_node(last_hdr)), close, al_wrap((ncol + 2)), pd, None, None)
    } else {
        None
    }
}

/// Shift spans for one top-level item that starts its line: the item moves to column 0, then its body is checked. An
/// atom on the first line that starts with `#!` stays put, since at byte 0 it would become a shebang.
// local
fn xaf_ind_top_edits(src: String, nd: Vec<Val>) -> Vec<Vec<Val>> {
    let st = xaf_node_start(nd);
    let col = xaf_node_col(nd);
    if ((!(al_truthy(&(xaf_ind_lead_p(src, st))))) ||
        ((st == col) &&
            (al_wrap((st + 1)) < src.len()) &&
            (al_at(src, st) == 35) &&
            (al_at(src, al_wrap((st + 1))) == 33))) {
        None
    } else {
        xaf_append(
            (if (col == 0) { None } else { vec![vec![st, xaf_node_end(nd), al_wrap((0 - col))]] }),
            xaf_ind_body_edits(src, nd, 0, al_wrap((0 - col)), true)
        )
    }
}

/// Record `delta` for every line that starts in [ls, end).
// local
fn xaf_ind_mark_lines(src: String, ls: i64, end: i64, delta: i64, m: HashMap<i64, i64>) -> HashMap<i64, i64> {
    if (ls >= end) {
        m
    } else {
        let nl = bytes_find_byte(src, ls, 10);
        if (nl < 0) {
            map_put(m, ls, delta)
        } else {
            xaf_ind_mark_lines(src, al_wrap((nl + 1)), end, delta, map_put(m, ls, delta))
        }
    }
}

/// Fold shift spans (outer before inner, so a nested span wins) into a map from line start offset to delta.
// local
fn xaf_ind_line_map(src: String, spans: Vec<Vec<Val>>, m: HashMap<i64, i64>) -> HashMap<i64, i64> {
    if spans.is_none() {
        m
    } else {
        let sp = head(spans);
        xaf_ind_line_map(src, tail(spans), xaf_ind_mark_lines(src, al_wrap((xaf_find_last_nl(src, al_wrap((al_at(sp, 0) - 1))) + 1)), al_at(sp, 1), al_at(sp, 2), m))
    }
}

/// Collect the line deltas of every top-level form and comment, parsing one form at a time inside its own arena so
/// large files never hold a whole CST; the symbol err on a reader error.
// local
fn xaf_ind_scan_loop(src: String, pos: i64, n: i64, ls: i64, m: HashMap<i64, i64>) -> Val {
    let step = {
        let (st, it, next_pos, next_ls) = xaf_parse_one_loop(src, pos, n, ls, None, None, None);
        if al_eq(st, sym("eof")) {
            vec![sym("eof"), xaf_ind_gap_edits(src, pos, n, 0, 0, None), 0, 0]
        } else if al_eq(st, sym("err")) {
            vec![sym("err"), None, 0, 0]
        } else {
            let nd = xaf_item_node(it);
            vec![
                sym("ok"),
                xaf_append(xaf_ind_gap_edits(src, pos, xaf_node_start(nd), 0, 0, None), xaf_ind_top_edits(src, nd)),
                next_pos,
                next_ls
            ]
        }
    };
    if al_eq(al_at(step, 0), sym("err")) {
        sym("err")
    } else if al_eq(al_at(step, 0), sym("eof")) {
        xaf_ind_line_map(src, al_at(step, 1), m)
    } else {
        xaf_ind_scan_loop(src, al_at(step, 2), n, al_at(step, 3), xaf_ind_line_map(src, al_at(step, 1), m))
    }
}

/// Rewrite the leading whitespace of each line in `m` by its delta (clamped at column 0). Lines that start inside a
/// multi-line string or |symbol| literal and whitespace-only lines stay byte-identical.
// local
fn xaf_ind_apply_loop(src: String, i: i64, n: i64, m: HashMap<i64, i64>, instr: Val, acc: XafStrlist) -> String {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        let nl = bytes_find_byte(src, i, 10);
        let lend = (if (nl < 0) { n } else { nl });
        let nxt = (if (nl < 0) { n } else { al_wrap((nl + 1)) });
        let instr2 = xaf_scan_mode(src, i, lend, instr, None);
        let d = (if al_truthy(&(xaf_lit_p(instr))) { 0 } else { al_map_get_or(m, i, 0) });
        let p = (if (d == 0) { lend } else { xaf_ind_skip_hws(src, i, lend) });
        if (p >= lend) {
            xaf_ind_apply_loop(src, nxt, n, m, instr2, cons((&src[i..nxt] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
        } else {
            let w = al_wrap((al_wrap((p - i)) + d));
            xaf_ind_apply_loop(src, nxt, n, m, instr2, cons(
                concat(xaf_spaces((if (w < 0) { 0 } else { w })), (&src[p..nxt] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                acc
            ))
        }
    }
}

/// Push element pairs of equal-length vectors `a` and `b` onto explicit structural-equality worklist `stk`.
// local
fn xaf_ast_eq_push_vec(a: Val, b: Val, i: i64, n: i64, stk: Val) -> Val {
    if (i >= n) {
        stk
    } else {
        xaf_ast_eq_push_vec(a, b, al_wrap((i + 1)), n, cons(cons(al_at(a, i), al_at(b, i)), stk))
    }
}

/// Explicit-stack O(1)-call-stack structural equality over reader ASTs (pairs, vectors, atoms) so deep nesting never traps.
// local
fn xaf_ast_eq_loop(stk: Val) -> bool {
    if stk.is_none() {
        true
    } else {
        let pr = head(stk);
        let a = head(pr);
        let b = tail(pr);
        let rem = tail(stk);
        if al_eq(a, b) {
            xaf_ast_eq_loop(rem)
        } else if (pairp(a) && pairp(b)) {
            xaf_ast_eq_loop(cons(cons(head(a), head(b)), cons(cons(tail(a), tail(b)), rem)))
        } else if (vecp(a) && vecp(b)) {
            let na = a.len();
            if (!(na == b.len())) {
                None
            } else {
                xaf_ast_eq_loop(xaf_ast_eq_push_vec(a, b, 0, na, rem))
            }
        } else if (pairp(a) || pairp(b) || vecp(a) || vecp(b)) {
            None
        } else {
            if (a == b) {
                xaf_ast_eq_loop(rem)
            } else {
                None
            }
        }
    }
}

/// One-Reader backstop for Section 5c: true when the re-indented text reads to exactly the forms of the source under the
/// builtin reader (both parse, same AST), so a scanner/reader disagreement can never silently change a literal.
pub fn xaf_ind_same_forms_p(a: String, b: String) -> bool {
    {
        // with-arena
        let ra = try_parse_lisp(a);
        let rb = try_parse_lisp(b);
        if al_eq(al_at(ra, 0), sym("ok")) {
            if al_eq(al_at(rb, 0), sym("ok")) {
                xaf_ast_eq_loop(vec![cons(al_at(ra, 1), al_at(rb, 1))])
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Canonicalize structural indentation: nil when `src` already conforms (no byte would change), the symbol err when it
/// does not parse, the symbol drift when re-indenting would change what the reader sees (fail closed), else the
/// re-indented text (identical tokens, comments and literals; only line-leading whitespace changes).
pub fn xaf_indent_normalize(src: String) -> Val {
    let n = src.len();
    let sb_end = xaf_shebang_end(src);
    let start = if ((sb_end > 0) && (al_at(src, al_wrap((sb_end - 1))) == 10)) {
        al_wrap((sb_end - 1))
    } else {
        sb_end
    };
    let m = xaf_ind_scan_loop(src, start, n, sb_end, HashMap::new());
    if al_eq(m, sym("err")) {
        sym("err")
    } else if (m.len() == 0) {
        None
    } else {
        let out = xaf_ind_apply_loop(src, sb_end, n, m, None, vec![(&src[0..sb_end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)]);
        if (out == src) {
            None
        } else if al_truthy(&(xaf_ind_same_forms_p(src, out))) {
            out
        } else {
            sym("drift")
        }
    }
}

/// Check whether every top-level item and comment gap in already-parsed `items` already conforms to structural indentation.
// local
fn xaf_ind_items_clean_p(src: String, pos: i64, n: i64, items: Vec<Vec<Val>>) -> bool {
    if items.is_none() {
        (xaf_ind_gap_edits(src, pos, n, 0, 0, None)).is_none()
    } else {
        let nd = xaf_item_node(head(items));
        if ((!((xaf_ind_gap_edits(src, pos, xaf_node_start(nd), 0, 0, None)).is_none())) ||
            (!((xaf_ind_top_edits(src, nd)).is_none()))) {
            None
        } else {
            xaf_ind_items_clean_p(src, xaf_node_end(nd), n, tail(items))
        }
    }
}

/// Full two-phase fallback: canonicalize structural indentation, then flatten the normalized text.
// local
fn xaf_format_source_slow(src: String, flags: Vec<Val>) -> Val {
    let norm = xaf_indent_normalize(src);
    if al_eq(norm, sym("drift")) {
        (None, "internal error: indentation normalization would change the program (scanner/reader disagreement)", None)
    } else if (norm.is_none() || al_eq(norm, sym("err"))) {
        xaf_format_flatten(src, flags)
    } else {
        let (ok, chg, out) = xaf_format_flatten(norm, flags);
        if ok.is_none() {
            (ok, chg, out)
        } else {
            (true, (!(src == out)), out)
        }
    }
}

/// Single-parse fast path for small or `--fold-macros` inputs: check indentation on the parsed CST before formatting.
// local
fn xaf_format_source_small(src: String, flags: Vec<Val>) -> Val {
    let n = src.len();
    let sb_end = xaf_shebang_end(src);
    let start = if ((sb_end > 0) && (al_at(src, al_wrap((sb_end - 1))) == 10)) {
        al_wrap((sb_end - 1))
    } else {
        sb_end
    };
    let res = {
        let (ok, items, trail) = xaf_parse_cst(src);
        if ok.is_none() {
            vec![sym("parse-err"), items, None]
        } else if (!(al_truthy(&(xaf_ind_items_clean_p(src, start, n, items))))) {
            vec![sym("ind-dirty"), None, None]
        } else {
            let (fok, chg, out) = xaf_format_parsed(src, flags, items, trail);
            vec![fok, chg, out]
        }
    };
    if al_eq(al_at(res, 0), sym("ind-dirty")) {
        xaf_format_source_slow(src, flags)
    } else if al_eq(al_at(res, 0), sym("parse-err")) {
        let ref_ = xaf_ref_parse(src);
        if al_truthy(&(head(ref_))) {
            (None, concat("internal reader disagreement (parse-lisp accepts this source): ", al_at(res, 1)), None)
        } else {
            (None, tail(ref_), None)
        }
    } else if (al_truthy(&(al_at(res, 0))) && al_truthy(&(al_at(res, 1)))) {
        xaf_stabilize_out(src, al_at(res, 2), flags, 3)
    } else {
        (al_at(res, 0), al_at(res, 1), al_at(res, 2))
    }
}

/// Public formatting pipeline: fuse structural indentation checks with the single streaming/full CST pass on clean inputs,
/// falling back to full two-phase indent normalization + flattening whenever any indentation or flattening edit triggers.
pub fn xaf_format_source(src: String, flags: Vec<Val>) -> Val {
    let n = src.len();
    if (al_truthy(&(al_vec_get_or(flags, 4, None))) || (n <= 4096)) {
        xaf_format_source_small(src, flags)
    } else {
        let sb_end = xaf_shebang_end(src);
        let start = if ((sb_end > 0) && (al_at(src, al_wrap((sb_end - 1))) == 10)) {
            al_wrap((sb_end - 1))
        } else {
            sb_end
        };
        let (pst, decls, ldefs, has_uq0) = xaf_stream_prescan(src, sb_end, n, None, HashMap::new(), None);
        if al_eq(pst, sym("fallback")) {
            xaf_format_source_small(src, flags)
        } else if al_eq(pst, sym("err")) {
            xaf_format_source_slow(src, flags)
        } else {
            let has_uq = (if al_truthy(&(has_uq0)) { has_uq0 } else { xaf_items_have_uq_or_imp_loop(decls, None) });
            let init_b00 = map_put(HashMap::new(), "__xaf_src__", src);
            let init_b0 = (if al_truthy(&(has_uq)) { map_put(init_b00, "__xaf_uq_file__", true) } else { init_b00 });
            let init_b = (if (ldefs.len() > 0) { map_put(init_b0, "__xaf_ldef_set__", ldefs) } else { init_b0 });
            let (b0, _mm, _me) = xaf_collect_macros_with_mods(decls, init_b);
            let res = xaf_stream_check_loop(src, start, n, sb_end, b0, flags, true);
            if al_eq(res, sym("clean")) {
                (true, None, src)
            } else {
                xaf_format_source_slow(src, flags)
            }
        }
    }
}

/// Flattening pipeline: use per-form arena streaming on large standard-mode inputs, falling back to full-file CST emit on edits or `try-parse-lisp` on parse errors.
// local
fn xaf_format_flatten(src: String, flags: Vec<Val>) -> Val {
    let n = src.len();
    if (al_truthy(&(al_vec_get_or(flags, 4, None))) || (n <= 4096)) {
        xaf_format_full(src, flags)
    } else {
        let sb_end = xaf_shebang_end(src);
        let start = if ((sb_end > 0) && (al_at(src, al_wrap((sb_end - 1))) == 10)) {
            al_wrap((sb_end - 1))
        } else {
            sb_end
        };
        let (pst, decls, ldefs, has_uq0) = xaf_stream_prescan(src, sb_end, n, None, HashMap::new(), None);
        if al_eq(pst, sym("err")) {
            xaf_format_full(src, flags)
        } else if al_eq(pst, sym("fallback")) {
            xaf_format_full(src, flags)
        } else {
            let has_uq = (if al_truthy(&(has_uq0)) { has_uq0 } else { xaf_items_have_uq_or_imp_loop(decls, None) });
            let init_b00 = map_put(HashMap::new(), "__xaf_src__", src);
            let init_b0 = (if al_truthy(&(has_uq)) { map_put(init_b00, "__xaf_uq_file__", true) } else { init_b00 });
            let init_b = (if (ldefs.len() > 0) { map_put(init_b0, "__xaf_ldef_set__", ldefs) } else { init_b0 });
            let (b0, _mm, _me) = xaf_collect_macros_with_mods(decls, init_b);
            let res = xaf_stream_check_loop(src, start, n, sb_end, b0, flags, None);
            if al_eq(res, sym("clean")) {
                (true, None, src)
            } else {
                xaf_format_full(src, flags)
            }
        }
    }
}

