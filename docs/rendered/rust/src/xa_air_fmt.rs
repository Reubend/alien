// [Alien pure view (rust) | 228 fns, 0 structs | 0 effectful]
// effects: pmap=1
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Parses an S-expression scalar or (v/vec elem lanes) vector type into canonical AIR representation.
pub fn xa_air_parse_type(form: Val) -> Val {
    if symbolp(form) {
        let s = symbol_to_string(form);
        if al_truthy(&(xa_air_type_valid_p(s))) {
            xa_air_ok(s)
        } else {
            xa_air_err(concat("air-parse: invalid type ", s))
        }
    } else if stringp(form) {
        if al_truthy(&(xa_air_type_valid_p(form))) {
            xa_air_ok(form)
        } else {
            xa_air_err(concat("air-parse: invalid type ", form))
        }
    } else if (pairp(form) && al_truthy(&(xa_air_proper_list_p(form))) && (xa_list_len(form) == 3)) {
        let hd = xa_air_ident_str(head(form));
        let el = xa_air_ident_str(nth(1, form));
        let lanes = nth(2, form);
        if (((hd == "v") || (hd == "vec")) && stringp(el)) {
            let vty = vec![sym("vec"), el, lanes];
            if al_truthy(&(xa_air_type_valid_p(vty))) {
                xa_air_ok(vty)
            } else {
                xa_air_err("air-parse: invalid vector type")
            }
        } else {
            xa_air_err("air-parse: invalid type form")
        }
    } else {
        xa_air_err("air-parse: invalid type form")
    }
}

/// Parses an S-expression refinement fact (fix, kind, tag, range, len-of, len-is, len-class, the W13-C claims
/// `len-lin` / `shape`, etc.) with domain validation; the internal `cert` wrapper is rejected.
pub fn xa_air_parse_fact(form: Val) -> Val {
    if symbolp(form) {
        let s = symbol_to_string(form);
        if al_truthy(&(xa_air_fact_valid_p(s))) {
            xa_air_ok(s)
        } else {
            xa_air_err(concat("air-parse: invalid fact ", s))
        }
    } else if stringp(form) {
        if al_truthy(&(xa_air_fact_valid_p(form))) {
            xa_air_ok(form)
        } else {
            xa_air_err(concat("air-parse: invalid fact ", form))
        }
    } else if (pairp(form) && al_truthy(&(xa_air_proper_list_p(form)))) {
        let hd = xa_air_ident_str(head(form));
        let n = xa_list_len(form);
        if ((hd == "kind") && (n == 2)) {
            let k = xa_air_ident_str(nth(1, form));
            if (stringp(k) && ((k == "list") || (!xa_air_kind_info(k).is_none()))) {
                xa_air_ok(vec!["kind", k])
            } else {
                xa_air_err("air-parse: invalid kind in fact")
            }
        } else if ((hd == "tag") && (n == 2)) {
            let tg = nth(1, form);
            if (numberp(tg) && (tg >= 0) && (tg <= 7)) {
                xa_air_ok(vec!["tag", tg])
            } else {
                xa_air_err("air-parse: invalid tag in fact")
            }
        } else if ((hd == "range") && (n == 3)) {
            let lo = nth(1, form);
            let hi = nth(2, form);
            if (numberp(lo) && numberp(hi) && (lo <= hi)) {
                xa_air_ok(vec!["range", lo, hi])
            } else {
                xa_air_err("air-parse: invalid range in fact")
            }
        } else if ((hd == "len-of") && (n == 2)) {
            let vn = xa_air_val_ident_str(nth(1, form));
            if stringp(vn) {
                xa_air_ok(vec!["len-of", vn])
            } else {
                xa_air_err("air-parse: invalid len-of in fact")
            }
        } else if (((hd == "len-is") || (hd == "len-class")) && (n == 2)) {
            let f = vec![hd, (if (hd == "len-is") { nth(1, form) } else { xa_air_ident_str(nth(1, form)) })];
            if al_truthy(&(xa_air_fact_valid_p(f))) {
                xa_air_ok(f)
            } else {
                xa_air_err(concat("air-parse: invalid ", concat(hd, " in fact")))
            }
        } else if ((hd == "len-lin") || (hd == "shape") || (hd == "cert")) {
            xa_air_wproof_parse_fact(hd, form)
        } else {
            xa_air_err("air-parse: invalid fact form")
        }
    } else {
        xa_air_err("air-parse: invalid fact form")
    }
}

/// Tail-recursively parses a list of refinement facts, short-circuiting on the first error.
pub fn xa_air_parse_facts_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_air_ok(reverse(acc))
    } else {
        let fr = xa_air_parse_fact(head(xs));
        if al_truthy(&(xa_air_err_p(fr))) {
            fr
        } else {
            xa_air_parse_facts_loop(tail(xs), cons(tail(fr), acc))
        }
    }
}

/// Parses a function or block parameter (bare name defaulting to val, or typed with optional facts).
pub fn xa_air_parse_param(form: Val) -> Val {
    if symbolp(form) {
        let nm = xa_air_val_ident_str(form);
        if nm.is_none() {
            xa_air_err("air-parse: invalid param name")
        } else {
            xa_air_ok(vec![nm, "val", None])
        }
    } else if (pairp(form) && al_truthy(&(xa_air_proper_list_p(form))) && (xa_list_len(form) >= 2)) {
        let nm = xa_air_val_ident_str(head(form));
        if nm.is_none() {
            xa_air_err("air-parse: param name must be non-empty symbol or string (not t)")
        } else {
            let tr = xa_air_parse_type(nth(1, form));
            if al_truthy(&(xa_air_err_p(tr))) {
                tr
            } else {
                let rest = tail(tail(form));
                if rest.is_none() {
                    xa_air_ok(vec![nm, tail(tr), None])
                } else if tail(rest).is_none() {
                    let f1 = head(rest);
                    if f1.is_none() {
                        xa_air_ok(vec![nm, tail(tr), None])
                    } else {
                        let sfr = xa_air_parse_fact(f1);
                        if (!al_truthy(&(xa_air_err_p(sfr)))) {
                            xa_air_ok(vec![nm, tail(tr), vec![tail(sfr)]])
                        } else if (pairp(f1) && al_truthy(&(xa_air_proper_list_p(f1)))) {
                            let lfr = xa_air_parse_facts_loop(f1, None);
                            if al_truthy(&(xa_air_err_p(lfr))) {
                                lfr
                            } else {
                                xa_air_ok(vec![nm, tail(tr), tail(lfr)])
                            }
                        } else {
                            sfr
                        }
                    }
                } else {
                    let fr = xa_air_parse_facts_loop(rest, None);
                    if al_truthy(&(xa_air_err_p(fr))) {
                        fr
                    } else {
                        xa_air_ok(vec![nm, tail(tr), tail(fr)])
                    }
                }
            }
        }
    } else {
        xa_air_err("air-parse: malformed parameter")
    }
}

/// Tail-recursively parses a parameter list into canonical (name type facts) entries.
pub fn xa_air_parse_params_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_air_ok(reverse(acc))
    } else {
        let pr = xa_air_parse_param(head(xs));
        if al_truthy(&(xa_air_err_p(pr))) {
            pr
        } else {
            xa_air_parse_params_loop(tail(xs), cons(tail(pr), acc))
        }
    }
}

/// Rejects duplicate SSA value names within a parameter list using a balanced string map.
pub fn xa_air_check_dup_params_loop(ps: Val, seen: Val) -> Val {
    if ps.is_none() {
        xa_air_ok(true)
    } else {
        let nm = nth(0, head(ps));
        if al_truthy(&(xa_sb_has_p(nm, seen))) {
            xa_air_err(concat("air-parse: duplicate SSA value ", nm))
        } else {
            xa_air_check_dup_params_loop(tail(ps), xa_sb_put(nm, true, seen))
        }
    }
}

/// Tail-recursively parses a function's return type signature list.
pub fn xa_air_parse_rets_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_air_ok(reverse(acc))
    } else {
        let tr = xa_air_parse_type(head(xs));
        if al_truthy(&(xa_air_err_p(tr))) {
            tr
        } else {
            xa_air_parse_rets_loop(tail(xs), cons(tail(tr), acc))
        }
    }
}

/// Folds a list of effect names or integer masks into a validated 9-bit effect bitmask.
pub fn xa_air_parse_effs_loop(xs: Val, mask: Val) -> Val {
    if xs.is_none() {
        xa_air_ok(mask)
    } else {
        let x = head(xs);
        if numberp(x) {
            if ((x >= 0) && (x <= 511)) {
                xa_air_parse_effs_loop(tail(xs), (mask | x))
            } else {
                xa_air_err("air-parse: effect mask out of range 0..511")
            }
        } else {
            let s = xa_air_ident_str(x);
            if s.is_none() {
                xa_air_err("air-parse: invalid effect entry")
            } else {
                let b = xa_air_eff_bit(s);
                if (b == 0) {
                    xa_air_err(concat("air-parse: unknown effect ", s))
                } else {
                    xa_air_parse_effs_loop(tail(xs), (mask | b))
                }
            }
        }
    }
}

/// Folds a list of capability names or integer masks into a validated 10-bit capability bitmask (0..1023).
pub fn xa_air_parse_caps_loop(xs: Val, mask: Val) -> Val {
    if xs.is_none() {
        xa_air_ok(mask)
    } else {
        let x = head(xs);
        if numberp(x) {
            if ((x >= 0) && (x <= 1023)) {
                xa_air_parse_caps_loop(tail(xs), (mask | x))
            } else {
                xa_air_err("air-parse: cap mask out of range 0..1023")
            }
        } else {
            let s = xa_air_ident_str(x);
            if s.is_none() {
                xa_air_err("air-parse: invalid cap entry")
            } else {
                let b = xa_air_cap_bit(s);
                if (b == 0) {
                    xa_air_err(concat("air-parse: unknown cap ", s))
                } else {
                    xa_air_parse_caps_loop(tail(xs), (mask | b))
                }
            }
        }
    }
}

/// Canonicalizes textual special floating-point literals (inf, +inf, -inf, nan).
pub fn xa_air_special_float_str(s: Val) -> Val {
    let low = string_downcase(s);
    if ((low == "inf") || (low == "+inf")) {
        "inf"
    } else if (low == "-inf") {
        "-inf"
    } else if (low == "nan") {
        "nan"
    } else {
        None
    }
}

/// Parses an (f ...) float immediate payload, accepting numbers, hex bit patterns, and special floats.
pub fn xa_air_parse_operand_f(v: Val) -> Val {
    if f64p(v) {
        xa_air_ok(vec![sym("imm-f"), f64_to_str(v)])
    } else if numberp(v) {
        xa_air_ok(vec![sym("imm-f"), f64_to_str(f64(v))])
    } else if symbolp(v) {
        let s = symbol_to_string(v);
        if al_truthy(&(xa_air_hex_imm_p(s))) {
            xa_air_ok(vec![sym("imm-f"), s])
        } else {
            let sp = xa_air_special_float_str(s);
            if stringp(sp) {
                xa_air_ok(vec![sym("imm-f"), sp])
            } else {
                xa_air_err(concat("air-parse: invalid (f ...) float literal ", s))
            }
        }
    } else if stringp(v) {
        if al_truthy(&(xa_air_hex_imm_p(v))) {
            xa_air_ok(vec![sym("imm-f"), v])
        } else if al_truthy(&(xa_std_fl_lit_p(v))) {
            xa_air_ok(vec![sym("imm-f"), f64_to_str(f64(v))])
        } else {
            let sp = xa_air_special_float_str(v);
            if stringp(sp) {
                xa_air_ok(vec![sym("imm-f"), sp])
            } else {
                xa_air_err(concat("air-parse: invalid (f ...) float literal ", v))
            }
        }
    } else {
        xa_air_err("air-parse: invalid (f ...) operand")
    }
}

/// Parses a non-block-ref AIR operand (literals, SSA vars, and tagged immediate forms).
pub fn xa_air_parse_simple_operand(form: Val) -> Val {
    if form.is_none() {
        xa_air_ok(vec![sym("imm-nil")])
    } else if (form == true) {
        xa_air_ok(vec![sym("imm-t")])
    } else if symbolp(form) {
        let s = symbol_to_string(form);
        if (s.len() > 0) {
            xa_air_ok(vec![sym("var"), s])
        } else {
            xa_air_err("air-parse: empty var name")
        }
    } else if numberp(form) {
        xa_air_ok(vec![sym("imm-i"), form])
    } else if f64p(form) {
        xa_air_ok(vec![sym("imm-f"), f64_to_str(form)])
    } else if stringp(form) {
        xa_air_ok(vec![sym("imm-str"), form])
    } else if (pairp(form) && al_truthy(&(xa_air_proper_list_p(form)))) {
        let hd = xa_air_ident_str(head(form));
        let n = xa_list_len(form);
        if ((hd == "i") && (n == 2) && numberp(nth(1, form))) {
            xa_air_ok(vec![sym("imm-i"), nth(1, form)])
        } else if ((hd == "f") && (n == 2)) {
            xa_air_parse_operand_f(nth(1, form))
        } else if ((hd == "sym") && (n == 2)) {
            let v = nth(1, form);
            if symbolp(v) {
                xa_air_ok(vec![sym("imm-sym"), symbol_to_string(v)])
            } else if stringp(v) {
                xa_air_ok(vec![sym("imm-sym"), string_downcase(v)])
            } else {
                xa_air_err("air-parse: invalid (sym ...) operand")
            }
        } else if ((hd == "str") && (n == 2) && stringp(nth(1, form))) {
            xa_air_ok(vec![sym("imm-str"), nth(1, form)])
        } else if ((hd == "data") && (n == 2)) {
            let lbl = xa_air_ident_str(nth(1, form));
            if lbl.is_none() {
                xa_air_err("air-parse: invalid (data ...) operand")
            } else {
                xa_air_ok(vec![sym("imm-data"), lbl])
            }
        } else if ((hd == "type") && (n == 2)) {
            let tr = xa_air_parse_type(nth(1, form));
            if al_truthy(&(xa_air_err_p(tr))) {
                tr
            } else {
                xa_air_ok(vec![sym("imm-type"), tail(tr)])
            }
        } else if ((hd == "kind") && (n == 2)) {
            let k = xa_air_ident_str(nth(1, form));
            if al_truthy(&(xa_air_guard_kind_p(k))) {
                xa_air_ok(vec![sym("imm-kind"), k])
            } else {
                xa_air_err("air-parse: unknown kind in (kind ...)")
            }
        } else if ((hd == "fact") && (n == 2)) {
            let fr = xa_air_parse_fact(nth(1, form));
            if al_truthy(&(xa_air_err_p(fr))) {
                fr
            } else {
                xa_air_ok(vec![sym("imm-fact"), tail(fr)])
            }
        } else if (hd == "blk") {
            xa_air_err("air-parse: nested (blk ...) not allowed inside block-ref args")
        } else if ((hd == "v") || (hd == "vec")) {
            let tr = xa_air_parse_type(form);
            if al_truthy(&(xa_air_err_p(tr))) {
                tr
            } else {
                xa_air_ok(vec![sym("imm-type"), tail(tr)])
            }
        } else {
            xa_air_err("air-parse: malformed operand form")
        }
    } else {
        xa_air_err("air-parse: malformed operand")
    }
}

/// Tail-recursively parses the argument operands passed to a block target reference.
pub fn xa_air_parse_blk_ref_args(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_air_ok(reverse(acc))
    } else {
        let or1 = xa_air_parse_simple_operand(head(xs));
        if al_truthy(&(xa_air_err_p(or1))) {
            or1
        } else {
            xa_air_parse_blk_ref_args(tail(xs), cons(tail(or1), acc))
        }
    }
}

/// Parses a block jump target as either a bare label or (label arg...) carrying block arguments.
pub fn xa_air_parse_blk_ref(form: Val) -> Val {
    if (symbolp(form) || stringp(form)) {
        let bn = xa_air_ident_str(form);
        if bn.is_none() {
            xa_air_err("air-parse: block ref name must be non-empty symbol or string")
        } else {
            xa_air_ok(vec![sym("blk-ref"), bn, None])
        }
    } else if (pairp(form) && al_truthy(&(xa_air_proper_list_p(form)))) {
        let bn = xa_air_ident_str(head(form));
        if bn.is_none() {
            xa_air_err("air-parse: block ref name must be non-empty symbol or string")
        } else {
            let ar = xa_air_parse_blk_ref_args(tail(form), None);
            if al_truthy(&(xa_air_err_p(ar))) {
                ar
            } else {
                xa_air_ok(vec![sym("blk-ref"), bn, tail(ar)])
            }
        }
    } else {
        xa_air_err("air-parse: malformed block ref")
    }
}

/// Parses any instruction operand, routing (blk ...) forms to block-ref parsing and others to simple operands.
pub fn xa_air_parse_operand(form: Val) -> Val {
    if (pairp(form) &&
        al_truthy(&(xa_air_proper_list_p(form))) &&
        (xa_list_len(form) >= 2) &&
        (xa_air_ident_str(head(form)) == "blk")) {
        xa_air_parse_blk_ref(tail(form))
    } else {
        xa_air_parse_simple_operand(form)
    }
}

/// Tests whether an S-expression is a trailing metadata clause (facts, src, ord, reuse, cap, eff, attr).
pub fn xa_air_clause_head_p(x: Val) -> Val {
    if (pairp(x) && al_truthy(&(xa_air_proper_list_p(x)))) {
        let hd = xa_air_ident_str(head(x));
        if (hd == "facts") {
            true
        } else {
            if (hd == "src") {
                true
            } else {
                if (hd == "ord") {
                    true
                } else {
                    if (hd == "reuse") {
                        true
                    } else {
                        if (hd == "cap") {
                            true
                        } else {
                            if (hd == "eff") {
                                true
                            } else {
                                (if (hd == "attr") { true } else { xa_air_reserved_clause_p(hd) })
                            }
                        }
                    }
                }
            }
        }
    } else {
        None
    }
}

/// Wave-13 internal trailing clauses: only the compiler creates them in memory, so parsed input must not carry them.
pub fn xa_air_reserved_clause_p(hd: Val) -> bool {
    (
        (hd == "wproof") ||
        (
            (hd == "wproof-body") ||
            (
                (hd == "wproof-calls") ||
                (
                    (hd == "abi") ||
                    (
                        (hd == "fma3") ||
                        ((hd == "f16c") || ((hd == "sse41") || ((hd == "fpre") || ((hd == "nz") || (hd == "u32")))))
                    )
                )
            )
        )
    )
}

/// Internal function attributes (`wproof-body`, `wproof-calls`, `fpre`, `h-final`, `mod-local`, `raw-mv`, `raw-f64-v2`,
/// `closed-world`, and the leaf clone compile's `leaf-nojt`), rejected in parsed input as atoms and as list heads since
/// `xa-air-v-has-tag-p` matches both shapes.
pub fn xa_air_reserved_fn_attr_p(x: Val) -> bool {
    let k = (if (pairp(x) && al_truthy(&(xa_air_proper_list_p(x)))) { xa_air_ident_str(head(x)) } else { (if (symbolp(x) || stringp(x)) { xa_air_ident_str(x) } else { None }) });
    (
        (k == "h-final") ||
        (
            (k == "wproof-body") ||
            (
                (k == "wproof-calls") ||
                (
                    (k == "fpre") ||
                    (
                        (k == "mod-local") ||
                        ((k == "raw-mv") || ((k == "raw-f64-v2") || ((k == "closed-world") || (k == "leaf-nojt"))))
                    )
                )
            )
        )
    )
}

/// Rejects (attr k v) keys that have dedicated first-class clause syntax.
pub fn xa_air_reserved_attr_key_p(k: Val) -> Val {
    if (k == "ord") {
        true
    } else {
        if (k == "reuse") {
            true
        } else {
            if (k == "cap") {
                true
            } else {
                if (k == "eff") {
                    true
                } else {
                    if (k == "facts") {
                        true
                    } else {
                        (if (k == "src") { true } else { xa_air_reserved_clause_p(k) })
                    }
                }
            }
        }
    }
}

/// Checks whether an attribute alist already contains a key to detect duplicate clauses.
pub fn xa_air_attr_has_key_p(attrs: Val, k: Val) -> Val {
    if attrs.is_none() {
        None
    } else if (nth(0, head(attrs)) == k) {
        true
    } else {
        xa_air_attr_has_key_p(tail(attrs), k)
    }
}

/// Strips trailing metadata clauses off a reversed raw argument list, separating operands from clauses.
pub fn xa_air_split_tail_clauses_loop(rev_xs: Val, clauses: Val) -> Val {
    if (pairp(rev_xs) && al_truthy(&(xa_air_clause_head_p(head(rev_xs))))) {
        xa_air_split_tail_clauses_loop(tail(rev_xs), cons(head(rev_xs), clauses))
    } else {
        cons(reverse(rev_xs), clauses)
    }
}

/// Parses trailing instruction/terminator clauses into (facts src attrs), enforcing uniqueness and domains.
pub fn xa_air_parse_clauses_loop(xs: Val, facts: Val, src: Val, attrs: Val) -> Val {
    if xs.is_none() {
        xa_air_ok(vec![facts, src, reverse(attrs)])
    } else {
        let cl = head(xs);
        if (!(pairp(cl) && al_truthy(&(xa_air_proper_list_p(cl))))) {
            xa_air_err("air-parse: malformed trailing clause")
        } else {
            let hd = xa_air_ident_str(head(cl));
            let n = xa_list_len(cl);
            if al_truthy(&(xa_air_reserved_clause_p(hd))) {
                xa_air_err(xa_cat3("air-parse: reserved (", hd, " ...) clause"))
            } else if (hd == "facts") {
                let fr = xa_air_parse_facts_loop(tail(cl), None);
                if al_truthy(&(xa_air_err_p(fr))) {
                    fr
                } else {
                    xa_air_parse_clauses_loop(tail(xs), xa_append_fast(facts, tail(fr)), src, attrs)
                }
            } else if ((hd == "src") && (n == 2)) {
                let v = nth(1, cl);
                if (v.is_none() || (numberp(v) && (v >= 0) && (v <= 2305843009213693951))) {
                    xa_air_parse_clauses_loop(tail(xs), facts, v, attrs)
                } else {
                    xa_air_err("air-parse: (src ...) expects non-negative fixnum or nil")
                }
            } else if ((hd == "ord") && (n == 2)) {
                let o = xa_air_ident_str(nth(1, cl));
                if ((!stringp(o)) || (!al_truthy(&(xa_air_ord_valid_p(o))))) {
                    xa_air_err("air-parse: invalid (ord ...) clause")
                } else if al_truthy(&(xa_air_attr_has_key_p(attrs, "ord"))) {
                    xa_air_err("air-parse: duplicate (ord ...) clause")
                } else {
                    xa_air_parse_clauses_loop(tail(xs), facts, src, cons(vec!["ord", o], attrs))
                }
            } else if ((hd == "reuse") && (n <= 2)) {
                let rv = (if (n == 2) { nth(1, cl) } else { true });
                if ((!rv.is_none()) && (!(rv == true))) {
                    xa_air_err("air-parse: (reuse ...) expects boolean or no args")
                } else if al_truthy(&(xa_air_attr_has_key_p(attrs, "reuse"))) {
                    xa_air_err("air-parse: duplicate (reuse ...) clause")
                } else {
                    xa_air_parse_clauses_loop(tail(xs), facts, src, cons(vec!["reuse", (if rv.is_none() { None } else { true })], attrs))
                }
            } else if ((hd == "cap") && (n == 2)) {
                let cp = xa_air_ident_str(nth(1, cl));
                if ((!stringp(cp)) || (xa_air_cap_bit(cp) == 0)) {
                    xa_air_err(concat("air-parse: invalid (cap ...) clause ", (if stringp(cp) { cp } else { "" })))
                } else if al_truthy(&(xa_air_attr_has_key_p(attrs, "cap"))) {
                    xa_air_err("air-parse: duplicate (cap ...) clause")
                } else {
                    xa_air_parse_clauses_loop(tail(xs), facts, src, cons(vec!["cap", cp], attrs))
                }
            } else if ((hd == "eff") && (n >= 2)) {
                if al_truthy(&(xa_air_attr_has_key_p(attrs, "eff"))) {
                    xa_air_err("air-parse: duplicate (eff ...) clause")
                } else {
                    let er = xa_air_parse_effs_loop(tail(cl), 0);
                    if al_truthy(&(xa_air_err_p(er))) {
                        er
                    } else {
                        xa_air_parse_clauses_loop(tail(xs), facts, src, cons(vec!["eff", tail(er)], attrs))
                    }
                }
            } else if ((hd == "attr") && (n == 3)) {
                let ak = xa_air_ident_str(nth(1, cl));
                if (!stringp(ak)) {
                    xa_air_err("air-parse: invalid (attr ...) key")
                } else if al_truthy(&(xa_air_reserved_attr_key_p(ak))) {
                    xa_air_err(concat("air-parse: reserved attr key ", ak))
                } else {
                    xa_air_parse_clauses_loop(tail(xs), facts, src, cons(vec![ak, nth(2, cl)], attrs))
                }
            } else {
                xa_air_err(concat("air-parse: invalid or unknown clause ", (if stringp(hd) { hd } else { "" })))
            }
        }
    }
}

/// Tail-recursively parses a homogeneous list of general AIR operands.
pub fn xa_air_parse_op_list_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_air_ok(reverse(acc))
    } else {
        let or1 = xa_air_parse_operand(head(xs));
        if al_truthy(&(xa_air_err_p(or1))) {
            or1
        } else {
            xa_air_parse_op_list_loop(tail(xs), cons(tail(or1), acc))
        }
    }
}

/// Identifies memory and atomic ops whose first argument is a type token rather than a regular operand.
pub fn xa_air_op_takes_type0_p(op: Val) -> Val {
    (
        (op == "l.load") ||
        (
            (op == "l.load.imm") ||
            (
                (op == "l.load.vol") ||
                (
                    (op == "l.store") ||
                    (
                        (op == "l.store.vol") ||
                        (
                            (op == "l.loadx") ||
                            (
                                (op == "l.storex") ||
                                (
                                    (op == "l.load.acq") ||
                                    (
                                        (op == "l.load.sc") ||
                                        (
                                            (op == "l.store.rel") ||
                                            (
                                                (op == "l.store.sc") ||
                                                (
                                                    (op == "l.cas") ||
                                                    ((op == "l.xchg") || ((op == "l.xadd") || ((op == "v.load") || (op == "v.store"))))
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
}

/// Identifies call, trap, syscall, and symbol ops whose first argument is a bare symbol name.
pub fn xa_air_op_takes_sym0_p(op: Val) -> Val {
    (
        (op == "call") ||
        (
            (op == "call.u") ||
            (
                (op == "call.rt") ||
                (
                    (op == "call.ext") ||
                    (
                        (op == "call.ext.raw") ||
                        (
                            (op == "tailcall") ||
                            (
                                (op == "tailcall.u") ||
                                (
                                    (op == "tailcall.rt") ||
                                    (
                                        (op == "h.clo.new") ||
                                        ((op == "l.cpu.has") || ((op == "l.sys") || ((op == "l.sym.addr") || (op == "trap"))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Identifies guard ops (h.is, h.check) whose first argument is a runtime kind tag.
pub fn xa_air_op_takes_kind0_p(op: Val) -> Val {
    ((op == "h.is") || (op == "h.check"))
}

/// Tests whether a raw argument parses as an explicit (type ...) form or a bare AIR type name.
pub fn xa_air_type_form_p(x: Val) -> Val {
    al_or(
        if pairp(x) {
            if al_truthy(&(xa_air_proper_list_p(x))) {
                (xa_air_ident_str(head(x)) == "type")
            } else {
                None
            }
        } else {
            None
        },
        || (!al_truthy(&(xa_air_err_p(xa_air_parse_type(x)))))
    )
}

/// Parses a leading type argument, accepting either bare type syntax or explicit (type ...).
pub fn xa_air_parse_type_arg0(a0: Val) -> Val {
    if (pairp(a0) && al_truthy(&(xa_air_proper_list_p(a0))) && (xa_air_ident_str(head(a0)) == "type")) {
        xa_air_parse_simple_operand(a0)
    } else {
        let tr = xa_air_parse_type(a0);
        if al_truthy(&(xa_air_err_p(tr))) {
            tr
        } else {
            xa_air_ok(vec![sym("imm-type"), tail(tr)])
        }
    }
}

/// Parses a leading symbol argument, promoting bare symbols or strings to (imm-sym ...) immediates.
pub fn xa_air_parse_sym_arg0(a0: Val) -> Val {
    if (symbolp(a0) && (!(a0 == true))) {
        let s = symbol_to_string(a0);
        if (s.len() > 0) {
            xa_air_ok(vec![sym("imm-sym"), s])
        } else {
            xa_air_err("air-parse: empty symbol arg")
        }
    } else if stringp(a0) {
        if (a0.len() > 0) {
            xa_air_ok(vec![sym("imm-sym"), a0])
        } else {
            xa_air_err("air-parse: empty string arg")
        }
    } else {
        xa_air_parse_operand(a0)
    }
}

/// Checks whether a string is a valid runtime guard kind (header kinds plus fix, nil, number, and list).
pub fn xa_air_guard_kind_p(k: Val) -> Val {
    (
        stringp(k) &&
        (
            (!(k == "t")) &&
            (
                (k == "fix") ||
                ((k == "nil") || ((k == "number") || ((k == "list") || (!xa_air_kind_info(k).is_none()))))
            )
        )
    )
}

/// Parses a leading kind argument for h.is/h.check, accepting bare names or (kind ...).
pub fn xa_air_parse_kind_arg0(a0: Val) -> Val {
    if (pairp(a0) && al_truthy(&(xa_air_proper_list_p(a0))) && (xa_air_ident_str(head(a0)) == "kind")) {
        xa_air_parse_simple_operand(a0)
    } else {
        let k = xa_air_ident_str(a0);
        if al_truthy(&(xa_air_guard_kind_p(k))) {
            xa_air_ok(vec![sym("imm-kind"), k])
        } else {
            xa_air_err(concat("air-parse: unknown kind ", (if stringp(k) { k } else { "" })))
        }
    }
}

/// Parses the refinement fact argument of h.refine, accepting bare fact syntax or (fact ...).
pub fn xa_air_parse_fact_arg(a1: Val) -> Val {
    if (pairp(a1) && al_truthy(&(xa_air_proper_list_p(a1))) && (xa_air_ident_str(head(a1)) == "fact")) {
        xa_air_parse_simple_operand(a1)
    } else {
        let fr = xa_air_parse_fact(a1);
        if al_truthy(&(xa_air_err_p(fr))) {
            fr
        } else {
            xa_air_ok(vec![sym("imm-fact"), tail(fr)])
        }
    }
}

/// Parses a switch or h.case arm key (integer, symbol, string, (i ...), or (sym ...)).
pub fn xa_air_parse_sw_key(k: Val) -> Val {
    if numberp(k) {
        xa_air_ok(k)
    } else if symbolp(k) {
        let s = symbol_to_string(k);
        if (s.len() > 0) {
            xa_air_ok(s)
        } else {
            xa_air_err("air-parse: empty switch key")
        }
    } else if stringp(k) {
        if (k.len() > 0) {
            xa_air_ok(k)
        } else {
            xa_air_err("air-parse: empty switch key")
        }
    } else if (pairp(k) &&
        al_truthy(&(xa_air_proper_list_p(k))) &&
        (xa_air_ident_str(head(k)) == "sym") &&
        (xa_list_len(k) == 2)) {
        let s = xa_air_ident_str(nth(1, k));
        if stringp(s) {
            xa_air_ok(s)
        } else {
            xa_air_err("air-parse: invalid switch key")
        }
    } else if (pairp(k) &&
        al_truthy(&(xa_air_proper_list_p(k))) &&
        (xa_air_ident_str(head(k)) == "i") &&
        (xa_list_len(k) == 2) &&
        numberp(nth(1, k))) {
        xa_air_ok(nth(1, k))
    } else {
        xa_air_err("air-parse: invalid switch key")
    }
}

/// Parses a single (key target) branch arm into a (sw-arm key blk-ref) record.
pub fn xa_air_parse_sw_arm(arm: Val) -> Val {
    if (!(pairp(arm) && al_truthy(&(xa_air_proper_list_p(arm))) && (xa_list_len(arm) == 2))) {
        xa_air_err("air-parse: malformed switch arm")
    } else {
        let kr = xa_air_parse_sw_key(head(arm));
        if al_truthy(&(xa_air_err_p(kr))) {
            kr
        } else {
            let br1 = xa_air_parse_blk_ref(nth(1, arm));
            if al_truthy(&(xa_air_err_p(br1))) {
                br1
            } else {
                xa_air_ok(vec![sym("sw-arm"), tail(kr), tail(br1)])
            }
        }
    }
}

/// Tail-recursively parses a list of switch arms into sw-arm records.
pub fn xa_air_parse_sw_arms_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_air_ok(reverse(acc))
    } else {
        let ar = xa_air_parse_sw_arm(head(xs));
        if al_truthy(&(xa_air_err_p(ar))) {
            ar
        } else {
            xa_air_parse_sw_arms_loop(tail(xs), cons(tail(ar), acc))
        }
    }
}

/// Checks whether an element has the 2-item proper-list shape of a grouped switch arm.
pub fn xa_air_grouped_sw_arm_elem_p(a: Val) -> Val {
    if pairp(a) {
        (if al_truthy(&(xa_air_proper_list_p(a))) { (xa_list_len(a) == 2) } else { None })
    } else {
        None
    }
}

/// Verifies that every entry in a candidate grouped switch-arm list has valid 2-item arm shape.
pub fn xa_air_all_sw_arms_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if al_truthy(&(xa_air_grouped_sw_arm_elem_p(head(xs)))) {
        xa_air_all_sw_arms_p(tail(xs))
    } else {
        None
    }
}

/// Distinguishes grouped ((k blk) ...) switch syntax from flat arm lists or tagged (i/sym ...) operands.
pub fn xa_air_grouped_sw_arms_p(r1: Val) -> Val {
    if r1.is_none() {
        true
    } else if (pairp(r1) && al_truthy(&(xa_air_proper_list_p(r1))) && al_truthy(&(xa_air_all_sw_arms_p(r1)))) {
        let a0 = head(r1);
        let hd = xa_air_ident_str(head(a0));
        (((!(hd == "i")) && (!(hd == "sym"))) || pairp(nth(1, a0)))
    } else {
        None
    }
}

/// Recognizes a (default target) clause in switch and h.case forms.
pub fn xa_air_default_clause_p(x: Val) -> Val {
    if pairp(x) {
        if al_truthy(&(xa_air_proper_list_p(x))) {
            ((xa_list_len(x) == 2) && (xa_air_ident_str(head(x)) == "default"))
        } else {
            None
        }
    } else {
        None
    }
}

/// Identifies S-expression heads that denote tagged AIR operands rather than h.case dispatch arms.
pub fn xa_air_operand_tag_hd_p(hd: Val) -> Val {
    (
        (hd == "i") ||
        (
            (hd == "f") ||
            (
                (hd == "sym") ||
                (
                    (hd == "str") ||
                    ((hd == "data") || ((hd == "type") || ((hd == "kind") || ((hd == "fact") || (hd == "blk")))))
                )
            )
        )
    )
}

/// Parses flat h.case arguments, disambiguating (default ...), tagged operands, and (key target) arms.
pub fn xa_air_parse_hcase_flat_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_air_ok(reverse(acc))
    } else {
        let x = head(xs);
        if (pairp(x) && al_truthy(&(xa_air_proper_list_p(x))) && (xa_list_len(x) == 2)) {
            let hd = xa_air_ident_str(head(x));
            let x1 = nth(1, x);
            if (hd == "default") {
                let dr = xa_air_parse_blk_ref(x1);
                if al_truthy(&(xa_air_err_p(dr))) {
                    dr
                } else {
                    xa_air_parse_hcase_flat_loop(tail(xs), cons(tail(dr), acc))
                }
            } else if (al_truthy(&(xa_air_operand_tag_hd_p(hd))) && (!pairp(x1))) {
                let or1 = xa_air_parse_operand(x);
                if al_truthy(&(xa_air_err_p(or1))) {
                    or1
                } else {
                    xa_air_parse_hcase_flat_loop(tail(xs), cons(tail(or1), acc))
                }
            } else {
                let ar = xa_air_parse_sw_arm(x);
                if al_truthy(&(xa_air_err_p(ar))) {
                    ar
                } else {
                    xa_air_parse_hcase_flat_loop(tail(xs), cons(tail(ar), acc))
                }
            }
        } else {
            let or1 = xa_air_parse_operand(x);
            if al_truthy(&(xa_air_err_p(or1))) {
                or1
            } else {
                xa_air_parse_hcase_flat_loop(tail(xs), cons(tail(or1), acc))
            }
        }
    }
}

/// Parses h.case arms and optional default target in either grouped or flat textual syntax.
pub fn xa_air_parse_hcase_tail(rest: Val) -> Val {
    if rest.is_none() {
        xa_air_ok(None)
    } else {
        let r1 = head(rest);
        let tail_2 = tail(rest);
        if (al_truthy(&(xa_air_grouped_sw_arms_p(r1))) &&
            (tail_2.is_none() || al_truthy(&(xa_air_default_clause_p(head(tail_2)))))) {
            let ar = xa_air_parse_sw_arms_loop(r1, None);
            if al_truthy(&(xa_air_err_p(ar))) {
                ar
            } else if tail_2.is_none() {
                xa_air_ok(tail(ar))
            } else {
                let dr = xa_air_parse_blk_ref(nth(1, head(tail_2)));
                let rr = xa_air_parse_op_list_loop(tail(tail_2), None);
                if al_truthy(&(xa_air_err_p(dr))) {
                    dr
                } else if al_truthy(&(xa_air_err_p(rr))) {
                    rr
                } else {
                    xa_air_ok(xa_append_fast(tail(ar), cons(tail(dr), tail(rr))))
                }
            }
        } else {
            xa_air_parse_hcase_flat_loop(rest, None)
        }
    }
}

/// Parses a leading type argument followed by standard operands for typed memory and cast ops.
pub fn xa_air_parse_typed0_and_rest(a0: Val, rest: Val) -> Val {
    let r0 = xa_air_parse_type_arg0(a0);
    if al_truthy(&(xa_air_err_p(r0))) {
        r0
    } else {
        let rr = xa_air_parse_op_list_loop(rest, None);
        if al_truthy(&(xa_air_err_p(rr))) {
            rr
        } else {
            xa_air_ok(cons(tail(r0), tail(rr)))
        }
    }
}

/// Parses a leading symbol argument followed by standard operands for calls, traps, and intrinsics.
pub fn xa_air_parse_sym0_and_rest(a0: Val, rest: Val) -> Val {
    let r0 = xa_air_parse_sym_arg0(a0);
    if al_truthy(&(xa_air_err_p(r0))) {
        r0
    } else {
        let rr = xa_air_parse_op_list_loop(rest, None);
        if al_truthy(&(xa_air_err_p(rr))) {
            rr
        } else {
            xa_air_ok(cons(tail(r0), tail(rr)))
        }
    }
}

/// Parses l.tc.load/l.tc.store arguments, handling the optional leading type before the TC slot name.
pub fn xa_air_parse_tc_args(op: Val, a0: Val, rest: Val, n: Val) -> Val {
    if (((op == "l.tc.load") && ((n == 2) || (n == 3))) ||
        ((op == "l.tc.store") && ((n == 3) || (n == 4)))) {
        if al_truthy(&(xa_air_type_form_p(a0))) {
            let r0 = xa_air_parse_type_arg0(a0);
            let r1 = xa_air_parse_sym_arg0(head(rest));
            let rr = xa_air_parse_op_list_loop(tail(rest), None);
            if al_truthy(&(xa_air_err_p(r0))) {
                r0
            } else if al_truthy(&(xa_air_err_p(r1))) {
                r1
            } else if al_truthy(&(xa_air_err_p(rr))) {
                rr
            } else {
                xa_air_ok(cons(tail(r0), cons(tail(r1), tail(rr))))
            }
        } else {
            xa_air_parse_sym0_and_rest(a0, rest)
        }
    } else {
        xa_air_parse_sym0_and_rest(a0, rest)
    }
}

/// Identifies conversion and broadcast ops that accept an optional leading target-type argument.
pub fn xa_air_parse_opt_width_op_p(op: Val) -> Val {
    (
        (op == "l.zext") ||
        (
            (op == "l.sext") ||
            (
                (op == "l.trunc") ||
                (
                    (op == "l.bitcast") ||
                    (
                        ((op == "v.broadcast") || ((op == "v.pack") || (op == "v.packh"))) ||
                        ((op == "v.movemask") || ((op == "v.widen") || (op == "v.extract")))
                    )
                )
            )
        )
    )
}

/// Dispatches op-specific argument parsing so bare types, symbols, kinds, facts, and h.case arms normalize cleanly.
pub fn xa_air_parse_op_args(op: Val, raw_args: Val) -> Val {
    if raw_args.is_none() {
        xa_air_ok(None)
    } else {
        let a0 = head(raw_args);
        let rest = tail(raw_args);
        let n = xa_list_len(raw_args);
        if al_truthy(&(xa_air_op_takes_type0_p(op))) {
            xa_air_parse_typed0_and_rest(a0, rest)
        } else if ((op == "l.tc.load") || (op == "l.tc.store")) {
            xa_air_parse_tc_args(op, a0, rest, n)
        } else if ((op == "l.store.wb") && (n == 4) && al_truthy(&(xa_air_type_form_p(a0)))) {
            xa_air_parse_typed0_and_rest(a0, rest)
        } else if (al_truthy(&(xa_air_parse_opt_width_op_p(op))) &&
            (n == 2) &&
            al_truthy(&(xa_air_type_form_p(a0)))) {
            xa_air_parse_typed0_and_rest(a0, rest)
        } else if al_truthy(&(xa_air_op_takes_sym0_p(op))) {
            xa_air_parse_sym0_and_rest(a0, rest)
        } else if al_truthy(&(xa_air_op_takes_kind0_p(op))) {
            let r0 = xa_air_parse_kind_arg0(a0);
            if al_truthy(&(xa_air_err_p(r0))) {
                r0
            } else {
                let rr = xa_air_parse_op_list_loop(rest, None);
                if al_truthy(&(xa_air_err_p(rr))) {
                    rr
                } else {
                    xa_air_ok(cons(tail(r0), tail(rr)))
                }
            }
        } else if ((op == "h.refine") && (n == 2)) {
            let r0 = xa_air_parse_operand(a0);
            if al_truthy(&(xa_air_err_p(r0))) {
                r0
            } else {
                let r1 = xa_air_parse_fact_arg(nth(1, raw_args));
                if al_truthy(&(xa_air_err_p(r1))) {
                    r1
                } else {
                    xa_air_ok(vec![tail(r0), tail(r1)])
                }
            }
        } else if ((op == "h.catch.enter") && (n == 1)) {
            let br1 = if (pairp(a0) && al_truthy(&(xa_air_proper_list_p(a0))) && (xa_air_ident_str(head(a0)) == "blk")) {
                xa_air_parse_blk_ref(tail(a0))
            } else {
                xa_air_parse_blk_ref(a0)
            };
            if al_truthy(&(xa_air_err_p(br1))) {
                br1
            } else {
                xa_air_ok(vec![tail(br1)])
            }
        } else if ((op == "l.fcmp") &&
            (n == 3) &&
            (symbolp(a0) ||
                stringp(a0) ||
                (pairp(a0) && al_truthy(&(xa_air_proper_list_p(a0))) && (xa_air_ident_str(head(a0)) == "sym")))) {
            xa_air_parse_sym0_and_rest(a0, rest)
        } else if ((op == "v.reduce") &&
            ((n == 2) || (n == 3)) &&
            (symbolp(a0) ||
                stringp(a0) ||
                (pairp(a0) && al_truthy(&(xa_air_proper_list_p(a0))) && (xa_air_ident_str(head(a0)) == "sym")))) {
            xa_air_parse_sym0_and_rest(a0, rest)
        } else if ((op == "l.fence") && (n == 1) && symbolp(a0)) {
            let s = xa_air_ident_str(a0);
            if s.is_none() {
                xa_air_err("air-parse: empty fence ordering")
            } else {
                xa_air_ok(vec![vec![sym("imm-sym"), s]])
            }
        } else if (op == "h.struct.new") {
            let k0 = xa_air_ident_str(a0);
            if (stringp(k0) && (!xa_air_kind_info(k0).is_none())) {
                let rr = xa_air_parse_op_list_loop(rest, None);
                if al_truthy(&(xa_air_err_p(rr))) {
                    rr
                } else {
                    xa_air_ok(cons(vec![sym("imm-kind"), k0], tail(rr)))
                }
            } else {
                xa_air_parse_op_list_loop(raw_args, None)
            }
        } else if ((op == "h.struct.get") && (n == 3)) {
            let k0 = xa_air_ident_str(a0);
            if (stringp(k0) && (!xa_air_kind_info(k0).is_none())) {
                let rr = xa_air_parse_op_list_loop(rest, None);
                if al_truthy(&(xa_air_err_p(rr))) {
                    rr
                } else {
                    xa_air_ok(cons(vec![sym("imm-kind"), k0], tail(rr)))
                }
            } else {
                xa_air_parse_op_list_loop(raw_args, None)
            }
        } else if (op == "h.case") {
            let r0 = xa_air_parse_operand(a0);
            if al_truthy(&(xa_air_err_p(r0))) {
                r0
            } else {
                let rr = xa_air_parse_hcase_tail(rest);
                if al_truthy(&(xa_air_err_p(rr))) {
                    rr
                } else {
                    xa_air_ok(cons(tail(r0), tail(rr)))
                }
            }
        } else {
            xa_air_parse_op_list_loop(raw_args, None)
        }
    }
}

/// Parses a single SSA destination as either a bare name (defaulting to val) or (name type).
pub fn xa_air_parse_dst_spec(spec: Val) -> Val {
    if symbolp(spec) {
        let nm = xa_air_val_ident_str(spec);
        if nm.is_none() {
            xa_air_err("air-parse: invalid dst name")
        } else {
            xa_air_ok(vec![nm, "val"])
        }
    } else if stringp(spec) {
        let nm = xa_air_val_ident_str(spec);
        if nm.is_none() {
            xa_air_err("air-parse: invalid dst name")
        } else {
            xa_air_ok(vec![nm, "val"])
        }
    } else if (pairp(spec) && al_truthy(&(xa_air_proper_list_p(spec))) && (xa_list_len(spec) == 2)) {
        let nm = xa_air_val_ident_str(head(spec));
        if nm.is_none() {
            xa_air_err("air-parse: dst name must be non-empty symbol or string (not t)")
        } else {
            let tr = xa_air_parse_type(nth(1, spec));
            if al_truthy(&(xa_air_err_p(tr))) {
                tr
            } else {
                xa_air_ok(vec![nm, tail(tr)])
            }
        }
    } else {
        xa_air_err("air-parse: malformed dst spec")
    }
}

/// Tail-recursively parses a multi-destination list for instructions returning multiple SSA values.
pub fn xa_air_parse_dsts_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_air_ok(reverse(acc))
    } else {
        let dr = xa_air_parse_dst_spec(head(xs));
        if al_truthy(&(xa_air_err_p(dr))) {
            dr
        } else {
            xa_air_parse_dsts_loop(tail(xs), cons(tail(dr), acc))
        }
    }
}

/// Disambiguates a single typed destination (v i64) from a 2-element list of untyped destinations.
pub fn xa_air_single_typed_dst_p(dst_form: Val) -> Val {
    if (pairp(dst_form) &&
        al_truthy(&(xa_air_proper_list_p(dst_form))) &&
        (xa_list_len(dst_form) == 2)) {
        let nm = head(dst_form);
        let ty = nth(1, dst_form);
        ((!xa_air_val_ident_str(nm).is_none()) && (!al_truthy(&(xa_air_err_p(xa_air_parse_type(ty))))))
    } else {
        None
    }
}

/// Parses the destination clause of (= dst ...) for bare, single-typed, or multi-value bindings.
pub fn xa_air_parse_dsts(dst_form: Val) -> Val {
    if dst_form.is_none() {
        xa_air_ok(None)
    } else if symbolp(dst_form) {
        let nm = xa_air_val_ident_str(dst_form);
        if nm.is_none() {
            xa_air_err("air-parse: invalid dst name")
        } else {
            xa_air_ok(vec![vec![nm, "val"]])
        }
    } else if al_truthy(&(xa_air_single_typed_dst_p(dst_form))) {
        let tr = xa_air_parse_type(nth(1, dst_form));
        xa_air_ok(vec![vec![xa_air_val_ident_str(head(dst_form)), tail(tr)]])
    } else if (pairp(dst_form) && al_truthy(&(xa_air_proper_list_p(dst_form)))) {
        xa_air_parse_dsts_loop(dst_form, None)
    } else {
        xa_air_err("air-parse: malformed dst list")
    }
}

/// Parses a single AIR instruction in either (= dst (op ...)) or void (op ...) form with trailing clauses.
pub fn xa_air_parse_inst(form: Val) -> Val {
    if (!(pairp(form) && al_truthy(&(xa_air_proper_list_p(form))))) {
        xa_air_err("air-parse: malformed instruction")
    } else {
        let hd = xa_air_ident_str(head(form));
        if (hd == "=") {
            if (xa_list_len(form) < 3) {
                xa_air_err("air-parse: (= dst (op ...)) requires dst and op form")
            } else {
                let dr = xa_air_parse_dsts(nth(1, form));
                let opform = nth(2, form);
                let clauses = tail(tail(tail(form)));
                if al_truthy(&(xa_air_err_p(dr))) {
                    dr
                } else if tail(dr).is_none() {
                    xa_air_err("air-parse: = requires at least one destination")
                } else if (!(pairp(opform) && al_truthy(&(xa_air_proper_list_p(opform))))) {
                    xa_air_err("air-parse: expected (op args...) in =")
                } else {
                    let op = xa_air_ident_str(head(opform));
                    if op.is_none() {
                        xa_air_err("air-parse: op must be non-empty symbol or string")
                    } else {
                        let ar = xa_air_parse_op_args(op, tail(opform));
                        let cr = xa_air_parse_clauses_loop(clauses, None, None, None);
                        if al_truthy(&(xa_air_err_p(ar))) {
                            ar
                        } else if al_truthy(&(xa_air_err_p(cr))) {
                            cr
                        } else {
                            let cinfo = tail(cr);
                            xa_air_ok(xa_air_mk_inst(tail(dr), op, tail(ar), nth(0, cinfo), nth(1, cinfo), nth(2, cinfo)))
                        }
                    }
                }
            }
        } else {
            let split = xa_air_split_tail_clauses_loop(reverse(tail(form)), None);
            let raw_args = head(split);
            let clauses = tail(split);
            if hd.is_none() {
                xa_air_err("air-parse: op must be non-empty symbol or string")
            } else {
                let ar = xa_air_parse_op_args(hd, raw_args);
                let cr = xa_air_parse_clauses_loop(clauses, None, None, None);
                if al_truthy(&(xa_air_err_p(ar))) {
                    ar
                } else if al_truthy(&(xa_air_err_p(cr))) {
                    cr
                } else {
                    let cinfo = tail(cr);
                    xa_air_ok(xa_air_mk_inst(None, hd, tail(ar), nth(0, cinfo), nth(1, cinfo), nth(2, cinfo)))
                }
            }
        }
    }
}

/// Parses a jump terminator supporting both (jump (blk args...)) and shorthand (jump blk args...).
pub fn xa_air_parse_jump_term(raw_args: Val) -> Val {
    if raw_args.is_none() {
        xa_air_err("air-parse: jump requires target block")
    } else if ((xa_list_len(raw_args) == 1) && pairp(head(raw_args))) {
        let br1 = xa_air_parse_blk_ref(head(raw_args));
        if al_truthy(&(xa_air_err_p(br1))) {
            br1
        } else {
            xa_air_ok(vec![tail(br1)])
        }
    } else {
        let bn = xa_air_ident_str(head(raw_args));
        if bn.is_none() {
            xa_air_err("air-parse: jump target must be block name")
        } else {
            let ar = xa_air_parse_blk_ref_args(tail(raw_args), None);
            if al_truthy(&(xa_air_err_p(ar))) {
                ar
            } else {
                xa_air_ok(vec![vec![sym("blk-ref"), bn, tail(ar)]])
            }
        }
    }
}

/// Parses a conditional br terminator's condition operand and true/false block references.
pub fn xa_air_parse_br_term(raw_args: Val) -> Val {
    if (!(xa_list_len(raw_args) == 3)) {
        xa_air_err("air-parse: br requires cond and 2 branch targets")
    } else {
        let cnd = xa_air_parse_operand(nth(0, raw_args));
        let b1 = xa_air_parse_blk_ref(nth(1, raw_args));
        let b2 = xa_air_parse_blk_ref(nth(2, raw_args));
        if al_truthy(&(xa_air_err_p(cnd))) {
            cnd
        } else if al_truthy(&(xa_air_err_p(b1))) {
            b1
        } else if al_truthy(&(xa_air_err_p(b2))) {
            b2
        } else {
            xa_air_ok(vec![tail(cnd), tail(b1), tail(b2)])
        }
    }
}

/// Splits flat switch arguments at the (default ...) clause into arms, default, and trailing clauses.
pub fn xa_air_split_switch_flat(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_air_err("air-parse: switch missing (default ...) clause")
    } else if al_truthy(&(xa_air_default_clause_p(head(xs)))) {
        xa_air_ok(vec![reverse(acc), head(xs), tail(xs)])
    } else {
        xa_air_split_switch_flat(tail(xs), cons(head(xs), acc))
    }
}

/// Parses a switch terminator in grouped or flat arm syntax along with its default target and clauses.
pub fn xa_air_parse_switch_term(raw_args: Val) -> Val {
    if (xa_list_len(raw_args) < 2) {
        xa_air_err("air-parse: switch requires value, arms, and default")
    } else {
        let vr = xa_air_parse_operand(head(raw_args));
        let rest = tail(raw_args);
        if al_truthy(&(xa_air_err_p(vr))) {
            vr
        } else {
            let r1 = head(rest);
            if (al_truthy(&(xa_air_grouped_sw_arms_p(r1))) &&
                (xa_list_len(rest) >= 2) &&
                al_truthy(&(xa_air_default_clause_p(nth(1, rest))))) {
                let ar = xa_air_parse_sw_arms_loop(r1, None);
                let dr = xa_air_parse_blk_ref(nth(1, nth(1, rest)));
                let cr = xa_air_parse_clauses_loop(tail(tail(rest)), None, None, None);
                if al_truthy(&(xa_air_err_p(ar))) {
                    ar
                } else if al_truthy(&(xa_air_err_p(dr))) {
                    dr
                } else if al_truthy(&(xa_air_err_p(cr))) {
                    cr
                } else {
                    xa_air_ok(vec![cons(tail(vr), xa_append_fast(tail(ar), vec![tail(dr)])), tail(cr)])
                }
            } else {
                let sr = xa_air_split_switch_flat(rest, None);
                if al_truthy(&(xa_air_err_p(sr))) {
                    sr
                } else {
                    let sinfo = tail(sr);
                    let ar = xa_air_parse_sw_arms_loop(nth(0, sinfo), None);
                    let dr = xa_air_parse_blk_ref(nth(1, nth(1, sinfo)));
                    let cr = xa_air_parse_clauses_loop(nth(2, sinfo), None, None, None);
                    if al_truthy(&(xa_air_err_p(ar))) {
                        ar
                    } else if al_truthy(&(xa_air_err_p(dr))) {
                        dr
                    } else if al_truthy(&(xa_air_err_p(cr))) {
                        cr
                    } else {
                        xa_air_ok(vec![cons(tail(vr), xa_append_fast(tail(ar), vec![tail(dr)])), tail(cr)])
                    }
                }
            }
        }
    }
}

/// Validates that a parsed terminator carries no (facts ...) clause and constructs the air-term record.
pub fn xa_air_finish_term(op: Val, args: Val, ci: Val) -> Val {
    if (!((nth(0, ci)).is_none())) {
        xa_air_err("air-parse: terminators cannot have (facts ...) clause")
    } else {
        xa_air_ok(xa_air_mk_term(op, args, nth(1, ci), nth(2, ci)))
    }
}

/// Parses a basic block's final terminator form (br, switch, jump, ret, tailcall, trap, unreachable, h.catch-ret).
pub fn xa_air_parse_term(form: Val) -> Val {
    if (!(pairp(form) && al_truthy(&(xa_air_proper_list_p(form))))) {
        xa_air_err("air-parse: malformed terminator")
    } else {
        let op = xa_air_ident_str(head(form));
        if op.is_none() {
            xa_air_err("air-parse: terminator op must be symbol or string")
        } else if (op == "=") {
            xa_air_err("air-parse: block cannot end with = instruction")
        } else if (op == "br") {
            let raw = tail(form);
            if (xa_list_len(raw) < 3) {
                xa_air_err("air-parse: br requires cond and 2 targets")
            } else {
                let fixed = vec![nth(0, raw), nth(1, raw), nth(2, raw)];
                let clauses = tail(tail(tail(raw)));
                let brr = xa_air_parse_br_term(fixed);
                let cr = xa_air_parse_clauses_loop(clauses, None, None, None);
                if al_truthy(&(xa_air_err_p(brr))) {
                    brr
                } else if al_truthy(&(xa_air_err_p(cr))) {
                    cr
                } else {
                    xa_air_finish_term(op, tail(brr), tail(cr))
                }
            }
        } else if (op == "switch") {
            let swr = xa_air_parse_switch_term(tail(form));
            if al_truthy(&(xa_air_err_p(swr))) {
                swr
            } else {
                let swi = tail(swr);
                xa_air_finish_term(op, nth(0, swi), nth(1, swi))
            }
        } else if (op == "jump") {
            let raw = tail(form);
            if raw.is_none() {
                xa_air_err("air-parse: jump requires target block")
            } else {
                let split = xa_air_split_tail_clauses_loop(reverse(tail(raw)), None);
                let raw_args = cons(head(raw), head(split));
                let clauses = tail(split);
                let ar = xa_air_parse_jump_term(raw_args);
                let cr = xa_air_parse_clauses_loop(clauses, None, None, None);
                if al_truthy(&(xa_air_err_p(ar))) {
                    ar
                } else if al_truthy(&(xa_air_err_p(cr))) {
                    cr
                } else {
                    xa_air_finish_term(op, tail(ar), tail(cr))
                }
            }
        } else {
            let split = xa_air_split_tail_clauses_loop(reverse(tail(form)), None);
            let raw_args = head(split);
            let clauses = tail(split);
            let ar = xa_air_parse_op_args(op, raw_args);
            let cr = xa_air_parse_clauses_loop(clauses, None, None, None);
            if al_truthy(&(xa_air_err_p(ar))) {
                ar
            } else if al_truthy(&(xa_air_err_p(cr))) {
                cr
            } else {
                xa_air_finish_term(op, tail(ar), tail(cr))
            }
        }
    }
}

/// Tests whether an opcode mnemonic names a block terminator rather than an ordinary instruction.
pub fn xa_air_term_op_p(op: Val) -> Val {
    let info = xa_air_op_info_term(op);
    (!info.is_none())
}

/// Tail-recursively parses a list of non-empty symbol or string attribute tags.
pub fn xa_air_parse_str_attrs_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_air_ok(reverse(acc))
    } else {
        let s = xa_air_ident_str(head(xs));
        if stringp(s) {
            xa_air_parse_str_attrs_loop(tail(xs), cons(s, acc))
        } else {
            xa_air_err("air-parse: attr must be non-empty symbol or string")
        }
    }
}

/// Parses a block's body forms into sequential instructions and requires the final form to be a terminator.
pub fn xa_air_parse_blk_insts_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_air_err("air-parse: block missing terminator")
    } else if tail(xs).is_none() {
        let lastf = head(xs);
        if (!(pairp(lastf) && al_truthy(&(xa_air_proper_list_p(lastf))))) {
            xa_air_err("air-parse: malformed block terminator")
        } else {
            let hd = xa_air_ident_str(head(lastf));
            if (hd == "=") {
                xa_air_err("air-parse: block cannot end with = instruction")
            } else if (stringp(hd) && (!al_truthy(&(xa_air_term_op_p(hd)))) && (!xa_air_op_info(hd).is_none())) {
                xa_air_err(concat("air-parse: block missing terminator after ", hd))
            } else {
                let tr = xa_air_parse_term(lastf);
                if al_truthy(&(xa_air_err_p(tr))) {
                    tr
                } else {
                    xa_air_ok(cons(reverse(acc), tail(tr)))
                }
            }
        }
    } else {
        let ir = xa_air_parse_inst(head(xs));
        if al_truthy(&(xa_air_err_p(ir))) {
            ir
        } else {
            xa_air_parse_blk_insts_loop(tail(xs), cons(tail(ir), acc))
        }
    }
}

/// Parses a (block name (params...) [(attrs ...)] insts... term) form into an air-blk record.
pub fn xa_air_parse_block(form: Val, blk_id: Val) -> Val {
    if (!(pairp(form) && al_truthy(&(xa_air_proper_list_p(form))) && (xa_list_len(form) >= 4))) {
        xa_air_err("air-parse: malformed block form")
    } else {
        let hd = xa_air_ident_str(head(form));
        let bname = xa_air_ident_str(nth(1, form));
        let pforms = nth(2, form);
        let rest = tail(tail(tail(form)));
        if (!(hd == "block")) {
            xa_air_err("air-parse: expected (block ...)")
        } else if bname.is_none() {
            xa_air_err("air-parse: block name must be non-empty symbol or string")
        } else if (!al_truthy(&(xa_air_proper_list_p(pforms)))) {
            xa_air_err("air-parse: block params must be a proper list")
        } else {
            let pr = xa_air_parse_params_loop(pforms, None);
            if al_truthy(&(xa_air_err_p(pr))) {
                pr
            } else {
                let has_attrs = if pairp(rest) {
                    if pairp(head(rest)) {
                        if al_truthy(&(xa_air_proper_list_p(head(rest)))) {
                            (xa_air_ident_str(head(head(rest))) == "attrs")
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                };
                let ar = if al_truthy(&(has_attrs)) {
                    xa_air_parse_str_attrs_loop(tail(head(rest)), None)
                } else {
                    xa_air_ok(None)
                };
                let body = (if al_truthy(&(has_attrs)) { tail(rest) } else { rest });
                if al_truthy(&(xa_air_err_p(ar))) {
                    ar
                } else {
                    let br1 = xa_air_parse_blk_insts_loop(body, None);
                    if al_truthy(&(xa_air_err_p(br1))) {
                        br1
                    } else {
                        let ilist = head(tail(br1));
                        let term = tail(tail(br1));
                        xa_air_ok(xa_air_mk_blk(blk_id, bname, tail(pr), xa_air_list_to_vec(ilist), term, tail(ar)))
                    }
                }
            }
        }
    }
}

/// Registers block parameter SSA bindings into the function value table, rejecting duplicate names.
pub fn xa_air_reg_params_valtbl(params: Val, blk_id: Val, valtbl: Val, valord_rev: Val, vid: Val) -> Val {
    if params.is_none() {
        xa_air_ok(vec![valtbl, valord_rev, vid])
    } else {
        let p = head(params);
        let pname = nth(0, p);
        let pty = nth(1, p);
        let pfacts = nth(2, p);
        if al_truthy(&(xa_sb_has_p(pname, valtbl))) {
            xa_air_err(concat("air-parse: duplicate SSA value ", pname))
        } else {
            xa_air_reg_params_valtbl(tail(params), blk_id, xa_sb_put(pname, vec![vid, pty, pfacts, blk_id, -1, "param"], valtbl), cons(pname, valord_rev), al_wrap((vid + 1)))
        }
    }
}

/// Registers an instruction's SSA destination bindings into the value table, rejecting duplicate names.
pub fn xa_air_reg_dsts_valtbl(dsts: Val, op: Val, facts: Val, blk_id: Val, idx: Val, valtbl: Val, valord_rev: Val, vid: Val) -> Val {
    if dsts.is_none() {
        xa_air_ok(vec![valtbl, valord_rev, vid])
    } else {
        let d = head(dsts);
        let dname = nth(0, d);
        let dty = nth(1, d);
        if al_truthy(&(xa_sb_has_p(dname, valtbl))) {
            xa_air_err(concat("air-parse: duplicate SSA value ", dname))
        } else {
            xa_air_reg_dsts_valtbl(tail(dsts), op, facts, blk_id, idx, xa_sb_put(dname, vec![vid, dty, facts, blk_id, idx, op], valtbl), cons(dname, valord_rev), al_wrap((vid + 1)))
        }
    }
}

/// Walks all instructions in a block to populate the function's SSA value table and definition order.
pub fn xa_air_reg_insts_valtbl(insts: Val, i: Val, n: Val, blk_id: Val, valtbl: Val, valord_rev: Val, vid: Val) -> Val {
    if (i >= n) {
        xa_air_ok(vec![valtbl, valord_rev, vid])
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let op = xa_air_inst_op(ins);
        let facts = xa_air_inst_facts(ins);
        let str_2 = xa_air_reg_dsts_valtbl(dsts, op, facts, blk_id, i, valtbl, valord_rev, vid);
        if al_truthy(&(xa_air_err_p(str_2))) {
            str_2
        } else {
            let st = tail(str_2);
            xa_air_reg_insts_valtbl(insts, al_wrap((i + 1)), n, blk_id, nth(0, st), nth(1, st), nth(2, st))
        }
    }
}

/// Parses all blocks in a function while building its value table, definition order, and block-name index.
pub fn xa_air_parse_blocks_loop(bforms: Val, blk_id: Val, blk_acc: Val, valtbl: Val, valord_rev: Val, vid: Val, blkidx: Val) -> Val {
    if bforms.is_none() {
        xa_air_ok(vec![reverse(blk_acc), valtbl, reverse(valord_rev), blkidx])
    } else {
        let br1 = xa_air_parse_block(head(bforms), blk_id);
        if al_truthy(&(xa_air_err_p(br1))) {
            br1
        } else {
            let blk = tail(br1);
            let bname = xa_air_blk_name(blk);
            let nblkidx = if (!(al_truthy(&(xa_sb_has_p(bname, blkidx))))) {
                xa_sb_put(bname, blk_id, blkidx)
            } else {
                blkidx
            };
            let stpr = xa_air_reg_params_valtbl(xa_air_blk_params(blk), blk_id, valtbl, valord_rev, vid);
            if al_truthy(&(xa_air_err_p(stpr))) {
                stpr
            } else {
                let stp = tail(stpr);
                let insts = xa_air_blk_insts(blk);
                let stir = xa_air_reg_insts_valtbl(insts, 0, insts.len(), blk_id, nth(0, stp), nth(1, stp), nth(2, stp));
                if al_truthy(&(xa_air_err_p(stir))) {
                    stir
                } else {
                    let sti = tail(stir);
                    xa_air_parse_blocks_loop(tail(bforms), al_wrap((blk_id + 1)), cons(blk, blk_acc), nth(0, sti), nth(1, sti), nth(2, sti), nblkidx)
                }
            }
        }
    }
}

/// Validates that an (entry ...) function attribute lists at least one valid exported alias.
pub fn xa_air_entry_attr_valid_p(xs: Val) -> Val {
    (if pairp(xs) { xa_air_entry_aliases_ok_p(xs) } else { None })
}

/// Checks that every entry-point alias in an (entry ...) attribute is a non-empty string or non-t symbol.
pub fn xa_air_entry_aliases_ok_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let a = head(xs);
        if ((stringp(a) && (a.len() > 0)) ||
            (symbolp(a) && (!(a == true)) && (symbol_to_string(a).len() > 0))) {
            xa_air_entry_aliases_ok_p(tail(xs))
        } else {
            None
        }
    }
}

/// Parses a function's (attrs ...) clause, folding effects/caps bitmasks and preserving extra attributes.
pub fn xa_air_parse_fn_attrs_loop(xs: Val, effs: Val, caps: Val, attrs: Val) -> Val {
    if xs.is_none() {
        xa_air_ok(vec![effs, caps, reverse(attrs)])
    } else {
        let x = head(xs);
        if al_truthy(&(xa_air_reserved_fn_attr_p(x))) {
            xa_air_err(
                xa_cat3(
                    "air-parse: reserved (",
                    xa_air_ident_str((if pairp(x) { head(x) } else { x })),
                    " ...) clause"
                )
            )
        } else if (pairp(x) && al_truthy(&(xa_air_proper_list_p(x))) && (xa_air_ident_str(head(x)) == "effects")) {
            let er = xa_air_parse_effs_loop(tail(x), effs);
            if al_truthy(&(xa_air_err_p(er))) {
                er
            } else {
                xa_air_parse_fn_attrs_loop(tail(xs), tail(er), caps, attrs)
            }
        } else if (pairp(x) && al_truthy(&(xa_air_proper_list_p(x))) && (xa_air_ident_str(head(x)) == "caps")) {
            let cr = xa_air_parse_caps_loop(tail(x), caps);
            if al_truthy(&(xa_air_err_p(cr))) {
                cr
            } else {
                xa_air_parse_fn_attrs_loop(tail(xs), effs, tail(cr), attrs)
            }
        } else if (pairp(x) && al_truthy(&(xa_air_proper_list_p(x))) && (xa_air_ident_str(head(x)) == "entry")) {
            if al_truthy(&(xa_air_entry_attr_valid_p(tail(x)))) {
                xa_air_parse_fn_attrs_loop(tail(xs), effs, caps, cons(cons(sym("entry"), tail(x)), attrs))
            } else {
                xa_air_err("air-parse: (entry ...) requires non-empty string or symbol aliases")
            }
        } else if (symbolp(x) || stringp(x)) {
            let s = xa_air_ident_str(x);
            if stringp(s) {
                xa_air_parse_fn_attrs_loop(tail(xs), effs, caps, cons(s, attrs))
            } else {
                xa_air_err("air-parse: empty function attr")
            }
        } else if (pairp(x) && al_truthy(&(xa_air_proper_list_p(x)))) {
            xa_air_parse_fn_attrs_loop(tail(xs), effs, caps, cons(x, attrs))
        } else {
            xa_air_err("air-parse: invalid function attr")
        }
    }
}

/// Parses a (func name (params) [-> (rets)] [(attrs ...)] blocks...) form into an air-fn record.
pub fn xa_air_parse_func(form: Val) -> Val {
    if (!(pairp(form) && al_truthy(&(xa_air_proper_list_p(form))) && (xa_list_len(form) >= 4))) {
        xa_air_err("air-parse: malformed func form")
    } else {
        let hd = xa_air_ident_str(head(form));
        let fname = xa_air_ident_str(nth(1, form));
        let pforms = nth(2, form);
        let after_p = tail(tail(tail(form)));
        if (!(hd == "func")) {
            xa_air_err("air-parse: expected (func ...)")
        } else if fname.is_none() {
            xa_air_err("air-parse: func name must be non-empty symbol or string")
        } else if (!al_truthy(&(xa_air_proper_list_p(pforms)))) {
            xa_air_err("air-parse: func params must be a proper list")
        } else {
            let pr = xa_air_parse_params_loop(pforms, None);
            if al_truthy(&(xa_air_err_p(pr))) {
                pr
            } else {
                let dpr = xa_air_check_dup_params_loop(tail(pr), None);
                if al_truthy(&(xa_air_err_p(dpr))) {
                    dpr
                } else {
                    let has_arrow = (pairp(after_p) && (xa_air_ident_str(head(after_p)) == "->"));
                    let rr = if al_truthy(&(has_arrow)) {
                        if (pairp(tail(after_p)) && al_truthy(&(xa_air_proper_list_p(nth(1, after_p))))) {
                            xa_air_parse_rets_loop(nth(1, after_p), None)
                        } else {
                            xa_air_err("air-parse: -> must be followed by proper return type list")
                        }
                    } else {
                        xa_air_ok(None)
                    };
                    let body0 = (if al_truthy(&(has_arrow)) { tail(tail(after_p)) } else { after_p });
                    if al_truthy(&(xa_air_err_p(rr))) {
                        rr
                    } else {
                        let has_attrs = if pairp(body0) {
                            if pairp(head(body0)) {
                                if al_truthy(&(xa_air_proper_list_p(head(body0)))) {
                                    (xa_air_ident_str(head(head(body0))) == "attrs")
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        };
                        let ar = if al_truthy(&(has_attrs)) {
                            xa_air_parse_fn_attrs_loop(tail(head(body0)), 0, 0, None)
                        } else {
                            xa_air_ok(vec![0, 0, None])
                        };
                        let bforms = (if al_truthy(&(has_attrs)) { tail(body0) } else { body0 });
                        if al_truthy(&(xa_air_err_p(ar))) {
                            ar
                        } else if bforms.is_none() {
                            xa_air_err("air-parse: func requires at least one block")
                        } else {
                            let br1 = xa_air_parse_blocks_loop(bforms, 0, None, None, None, 0, None);
                            if al_truthy(&(xa_air_err_p(br1))) {
                                br1
                            } else {
                                let ai = tail(ar);
                                let bi = tail(br1);
                                xa_air_ok(
                                    xa_air_mk_fn(
                                        fname,
                                        tail(pr),
                                        tail(rr),
                                        nth(0, ai),
                                        nth(1, ai),
                                        xa_air_list_to_vec(nth(0, bi)),
                                        nth(1, bi),
                                        nth(2, bi),
                                        nth(3, bi),
                                        nth(2, ai)
                                    )
                                )
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Tests whether a value is a non-float integer in the unsigned byte range 0..255.
pub fn xa_air_v_byte_int_p(x: Val) -> Val {
    (numberp(x) && ((!f64p(x)) && ((x >= 0) && (x <= 255))))
}

/// Validates that a proper list contains only unsigned byte integers (0..255) for static data payloads.
pub fn xa_air_v_byte_list_ok_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        if al_truthy(&(xa_air_v_byte_int_p(head(xs)))) {
            xa_air_v_byte_list_ok_p(tail(xs))
        } else {
            None
        }
    } else {
        None
    }
}

/// Tail-recursively verifies that every element of a vector is an unsigned byte (0..255).
pub fn xa_air_v_byte_vec_ok_loop(v: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&(xa_air_v_byte_int_p(al_vec_ref(v, i)))) {
        xa_air_v_byte_vec_ok_loop(v, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// Tests whether a value is a vector of valid unsigned bytes (0..255).
pub fn xa_air_v_byte_vec_ok_p(v: Val) -> Val {
    (if vecp(v) { xa_air_v_byte_vec_ok_loop(v, 0, v.len()) } else { None })
}

/// Validates static (data ...) payload shapes for bytes (string/byte-list/byte-vec) and raw (plus integers).
pub fn xa_air_v_data_payload_ok_p(kind: Val, payload: Val) -> Val {
    if (kind == "bytes") {
        if stringp(payload) {
            true
        } else {
            al_or(xa_air_v_byte_list_ok_p(payload), || xa_air_v_byte_vec_ok_p(payload))
        }
    } else if (kind == "raw") {
        if (numberp(payload) && (!f64p(payload))) {
            true
        } else {
            if stringp(payload) {
                true
            } else {
                al_or(xa_air_v_byte_list_ok_p(payload), || xa_air_v_byte_vec_ok_p(payload))
            }
        }
    } else {
        true
    }
}

/// Checks whether a static data kind is a known heap header kind, bytes, or raw.
pub fn xa_air_data_kind_valid_p(k: Val) -> Val {
    ((!xa_air_kind_info(k).is_none()) || ((k == "bytes") || (k == "raw")))
}

/// Parses a module-level (data label kind payload) declaration after validating its kind and payload.
pub fn xa_air_parse_data(form: Val) -> Val {
    if (!(pairp(form) && al_truthy(&(xa_air_proper_list_p(form))) && (xa_list_len(form) == 4))) {
        xa_air_err("air-parse: (data LABEL KIND PAYLOAD) expects 3 arguments")
    } else {
        let lbl = xa_air_ident_str(nth(1, form));
        let kind = xa_air_ident_str(nth(2, form));
        let payload = nth(3, form);
        if ((!stringp(lbl)) || (!stringp(kind))) {
            xa_air_err("air-parse: data label and kind must be non-empty symbols or strings")
        } else if (!al_truthy(&(xa_air_data_kind_valid_p(kind)))) {
            xa_air_err(concat("air-parse: invalid data kind ", kind))
        } else if (!(al_truthy(&(xa_air_v_data_payload_ok_p(kind, payload))))) {
            xa_air_err(xa_cat4("air-parse: invalid ", kind, " data payload on ", lbl))
        } else {
            xa_air_ok(vec![lbl, kind, payload])
        }
    }
}

/// Partitions top-level module body forms into (attrs ...), (data ...), and (func ...) lists.
pub fn xa_air_parse_mod_items(items: Val, data_acc: Val, fn_acc: Val, attr_acc: Val) -> Val {
    if items.is_none() {
        xa_air_ok(vec![reverse(data_acc), reverse(fn_acc), reverse(attr_acc)])
    } else {
        let it = head(items);
        if (!(pairp(it) && al_truthy(&(xa_air_proper_list_p(it))))) {
            xa_air_err("air-parse: malformed module item")
        } else {
            let hd = xa_air_ident_str(head(it));
            if (hd == "attrs") {
                let ar = xa_air_parse_str_attrs_loop(tail(it), None);
                if al_truthy(&(xa_air_err_p(ar))) {
                    ar
                } else {
                    xa_air_parse_mod_items(tail(items), data_acc, fn_acc, xa_rev_prepend(tail(ar), attr_acc))
                }
            } else if (hd == "data") {
                let dr = xa_air_parse_data(it);
                if al_truthy(&(xa_air_err_p(dr))) {
                    dr
                } else {
                    xa_air_parse_mod_items(tail(items), cons(tail(dr), data_acc), fn_acc, attr_acc)
                }
            } else if (hd == "func") {
                let fr = xa_air_parse_func(it);
                if al_truthy(&(xa_air_err_p(fr))) {
                    fr
                } else {
                    xa_air_parse_mod_items(tail(items), data_acc, cons(tail(fr), fn_acc), attr_acc)
                }
            } else {
                xa_air_err(concat("air-parse: unknown module item ", (if stringp(hd) { hd } else { "" })))
            }
        }
    }
}

/// Parses an (air-module name ...) S-expression into a complete air-mod record.
pub fn xa_air_parse_mod(form: Val) -> Val {
    if (!(pairp(form) && al_truthy(&(xa_air_proper_list_p(form))) && (xa_list_len(form) >= 2))) {
        xa_air_err("air-parse: expected (air-module NAME ...)")
    } else {
        let hd = xa_air_ident_str(head(form));
        let mname = xa_air_ident_str(nth(1, form));
        if (!(hd == "air-module")) {
            xa_air_err("air-parse: expected air-module")
        } else if mname.is_none() {
            xa_air_err("air-parse: module name must be non-empty symbol or string")
        } else {
            let ir = xa_air_parse_mod_items(tail(tail(form)), None, None, None);
            if al_truthy(&(xa_air_err_p(ir))) {
                ir
            } else {
                let info = tail(ir);
                xa_air_ok(xa_air_mk_mod(mname, nth(0, info), nth(1, info), nth(2, info)))
            }
        }
    }
}

/// Reads textual AIR source via xa-std-parse-lisp and parses its single top-level air-module.
pub fn xa_air_parse_str(src: Val) -> Val {
    if (!stringp(src)) {
        xa_air_err("air-parse: expected string source")
    } else {
        let forms = xa_std_parse_lisp(src);
        if forms.is_none() {
            xa_air_err("air-parse: empty input")
        } else if (!al_truthy(&(xa_air_proper_list_p(forms)))) {
            xa_air_err("air-parse: malformed top-level forms")
        } else if pairp(tail(forms)) {
            xa_air_err("air-parse: expected single air-module form")
        } else {
            xa_air_parse_mod(head(forms))
        }
    }
}

/// Renders a normalized scalar or SIMD vector AIR type to its canonical S-expression string.
pub fn xa_air_fmt_type(ty: Val) -> String {
    if stringp(ty) {
        xa_air_sym_repr(ty)
    } else if (pairp(ty) && (head(ty) == sym("vec"))) {
        xa_cat5("(v ", xa_air_sym_repr(nth(1, ty)), " ", number_to_string(nth(2, ty)), ")")
    } else {
        "val"
    }
}

/// Renders an atomic or structured AIR refinement fact (kind, tag, range, len-of, len-is, len-class) to canonical text.
pub fn xa_air_fmt_fact(f: Val) -> String {
    if stringp(f) {
        xa_air_sym_repr(f)
    } else if pairp(f) {
        let hd = head(f);
        if (hd == "kind") {
            concat("(kind ", concat(xa_air_sym_repr(nth(1, f)), ")"))
        } else if (hd == "tag") {
            concat("(tag ", concat(number_to_string(nth(1, f)), ")"))
        } else if (hd == "range") {
            xa_cat5("(range ", number_to_string(nth(1, f)), " ", number_to_string(nth(2, f)), ")")
        } else if (hd == "len-of") {
            concat("(len-of ", concat(xa_air_sym_repr(nth(1, f)), ")"))
        } else if (hd == "len-is") {
            concat("(len-is ", concat(number_to_string(nth(1, f)), ")"))
        } else if (hd == "len-class") {
            concat("(len-class ", concat(xa_air_sym_repr(nth(1, f)), ")"))
        } else if ((hd == "len-lin") || (hd == "shape") || (hd == "cert")) {
            xa_air_wproof_fmt_fact(f)
        } else {
            xa_std_format_sexp(f)
        }
    } else {
        xa_std_format_sexp(f)
    }
}

/// Tail-recursively formats a list of refinement facts into printable strings.
pub fn xa_air_fmt_facts_loop(fs: Vec<Val>, acc: XaAirStrList) -> XaAirStrList {
    xa_air_map_list_loop(xa_air_fmt_fact, fs, acc)
}

/// Formats a function or block parameter as (name type) or (name type (facts...)).
pub fn xa_air_fmt_param(p: Vec<Val>) -> String {
    let nm = xa_air_sym_repr(nth(0, p));
    let ty = xa_air_fmt_type(nth(1, p));
    let fs = nth(2, p);
    if fs.is_none() {
        xa_cat5("(", nm, " ", ty, ")")
    } else {
        xa_cat5("(", nm, " ", ty, xa_cat3(" (", xa_air_join_sp(xa_air_fmt_facts_loop(fs, None)), "))"))
    }
}

/// Formats a parameter list as a parenthesized, space-separated sequence.
pub fn xa_air_fmt_params_loop(ps: Vec<Val>, acc: XaAirStrList) -> String {
    if ps.is_none() {
        xa_cat3("(", xa_air_join_sp(reverse(acc)), ")")
    } else {
        xa_air_fmt_params_loop(tail(ps), cons(xa_air_fmt_param(head(ps)), acc))
    }
}

/// Formats a function's return type list as a parenthesized, space-separated sequence.
pub fn xa_air_fmt_rets_loop(rs: Vec<Val>, acc: XaAirStrList) -> String {
    if rs.is_none() {
        xa_cat3("(", xa_air_join_sp(reverse(acc)), ")")
    } else {
        xa_air_fmt_rets_loop(tail(rs), cons(xa_air_fmt_type(head(rs)), acc))
    }
}

/// Renders a float immediate as (f literal) for hex/numeric literals or (f "str") for special values.
pub fn xa_air_fmt_imm_f(s: String) -> String {
    if (al_truthy(&(xa_air_hex_imm_p(s))) || al_truthy(&(xa_std_fl_lit_p(s)))) {
        xa_cat3("(f ", s, ")")
    } else {
        xa_cat3("(f ", xa_std_escape_str(s), ")")
    }
}

/// Renders a non-block-ref AIR operand (SSA var or tagged immediate) into canonical syntax.
pub fn xa_air_fmt_simple_operand(opnd: Val) -> String {
    if (!pairp(opnd)) {
        xa_std_format_sexp(opnd)
    } else {
        let tag = head(opnd);
        if (tag == sym("var")) {
            xa_air_sym_repr(nth(1, opnd))
        } else if (tag == sym("imm-i")) {
            xa_cat3("(i ", number_to_string(nth(1, opnd)), ")")
        } else if (tag == sym("imm-f")) {
            xa_air_fmt_imm_f(nth(1, opnd))
        } else if (tag == sym("imm-nil")) {
            "nil"
        } else if (tag == sym("imm-t")) {
            "t"
        } else if (tag == sym("imm-sym")) {
            xa_cat3("(sym ", xa_air_sym_repr(nth(1, opnd)), ")")
        } else if (tag == sym("imm-str")) {
            xa_cat3("(str ", xa_std_escape_str(nth(1, opnd)), ")")
        } else if (tag == sym("imm-data")) {
            xa_cat3("(data ", xa_air_sym_repr(nth(1, opnd)), ")")
        } else if (tag == sym("imm-type")) {
            xa_cat3("(type ", xa_air_fmt_type(nth(1, opnd)), ")")
        } else if (tag == sym("imm-kind")) {
            xa_cat3("(kind ", xa_air_sym_repr(nth(1, opnd)), ")")
        } else if (tag == sym("imm-fact")) {
            xa_cat3("(fact ", xa_air_fmt_fact(nth(1, opnd)), ")")
        } else if (tag == sym("blk-ref")) {
            panic!("{}", "air-print: nested blk-ref not allowed in block-ref args");
        } else {
            xa_std_format_sexp(opnd)
        }
    }
}

/// Tail-recursively formats a list of simple operands into canonical text fragments.
pub fn xa_air_fmt_simple_op_list_loop(xs: Vec<Val>, acc: XaAirStrList) -> XaAirStrList {
    xa_air_map_list_loop(xa_air_fmt_simple_operand, xs, acc)
}

/// Renders a block reference as a parenthesized (label args...) form (used in switch and h.case arms).
pub fn xa_air_fmt_blk_ref_list(br1: Vec<Val>) -> String {
    let bn = xa_air_sym_repr(nth(1, br1));
    let args = nth(2, br1);
    if args.is_none() {
        xa_cat3("(", bn, ")")
    } else {
        xa_cat4("(", bn, " ", concat(xa_air_join_sp(xa_air_fmt_simple_op_list_loop(args, None)), ")"))
    }
}

/// Renders a br target as bare label when nullary or (label args...) when passing block arguments.
pub fn xa_air_fmt_blk_ref_br(br1: Vec<Val>) -> String {
    let bn = xa_air_sym_repr(nth(1, br1));
    let args = nth(2, br1);
    if args.is_none() {
        bn
    } else {
        xa_cat4("(", bn, " ", concat(xa_air_join_sp(xa_air_fmt_simple_op_list_loop(args, None)), ")"))
    }
}

/// Renders a switch arm key as a decimal integer or canonical AIR symbol.
pub fn xa_air_fmt_sw_key(k: Val) -> String {
    if numberp(k) {
        number_to_string(k)
    } else {
        xa_air_sym_repr(k)
    }
}

/// Renders a (sw-arm key blk-ref) entry as (key (label args...)).
pub fn xa_air_fmt_sw_arm(arm: Vec<Val>) -> String {
    let k = xa_air_fmt_sw_key(nth(1, arm));
    let br1 = xa_air_fmt_blk_ref_list(nth(2, arm));
    xa_cat5("(", k, " ", br1, ")")
}

/// Renders any instruction operand, including (blk label args...) references and sw-arm entries.
pub fn xa_air_fmt_operand(opnd: Val) -> String {
    if (!pairp(opnd)) {
        xa_std_format_sexp(opnd)
    } else {
        let tag = head(opnd);
        if (tag == sym("blk-ref")) {
            let bn = xa_air_sym_repr(nth(1, opnd));
            let args = nth(2, opnd);
            if args.is_none() {
                xa_cat3("(blk ", bn, ")")
            } else {
                xa_cat3(
                    "(blk ",
                    bn,
                    concat(" ", concat(xa_air_join_sp(xa_air_fmt_simple_op_list_loop(args, None)), ")"))
                )
            }
        } else if (tag == sym("sw-arm")) {
            xa_air_fmt_sw_arm(opnd)
        } else {
            xa_air_fmt_simple_operand(opnd)
        }
    }
}

/// Tail-recursively formats a list of general AIR operands into canonical strings.
pub fn xa_air_fmt_op_list_loop(xs: Vec<Val>, acc: XaAirStrList) -> XaAirStrList {
    xa_air_map_list_loop(xa_air_fmt_operand, xs, acc)
}

/// Renders an attribute entry as its dedicated clause (ord/reuse/cap/eff) or generic (attr k v).
pub fn xa_air_fmt_attr(kv: Val) -> Val {
    if (!(pairp(kv) && pairp(tail(kv)))) {
        xa_cat3("(attr unknown ", xa_std_format_sexp(kv), ")")
    } else {
        let k = nth(0, kv);
        let v = nth(1, kv);
        if (k == "ord") {
            xa_cat3("(ord ", (if stringp(v) { xa_air_sym_repr(v) } else { xa_std_format_sexp(v) }), ")")
        } else if (k == "reuse") {
            if v.is_none() {
                "(reuse nil)"
            } else {
                "(reuse t)"
            }
        } else if (k == "wproof") {
            xa_air_wproof_fmt_clause(v)
        } else if (k == "cap") {
            xa_cat3("(cap ", (if stringp(v) { xa_air_sym_repr(v) } else { xa_std_format_sexp(v) }), ")")
        } else if (k == "eff") {
            if numberp(v) {
                let names = xa_air_eff_names(v);
                if names.is_none() {
                    "(eff 0)"
                } else {
                    xa_cat3("(eff ", xa_air_join_sp(names), ")")
                }
            } else {
                xa_cat3("(eff ", (if stringp(v) { xa_air_sym_repr(v) } else { xa_std_format_sexp(v) }), ")")
            }
        } else {
            xa_cat5(
                "(attr ",
                (if stringp(k) { xa_air_sym_repr(k) } else { xa_std_format_sexp(k) }),
                " ",
                xa_std_format_sexp(v),
                ")"
            )
        }
    }
}

/// Tail-recursively formats an instruction or terminator attribute list into trailing clause strings.
pub fn xa_air_fmt_attrs_clauses(attrs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else {
        xa_air_fmt_attrs_clauses(tail(attrs), cons(xa_air_fmt_attr(head(attrs)), acc))
    }
}

/// Extracts the integer source position from a plain fixnum or an inlined `#(inl pos chain)` tag.
pub fn xa_air_fmt_src_pos(src: Val) -> Val {
    if numberp(src) {
        src
    } else if (vecp(src) && (src.len() >= 2) && al_eq(src[0], sym("inl"))) {
        src[1]
    } else {
        None
    }
}

/// Assembles trailing (facts ...), (src ...), and attribute clauses for canonical printing.
pub fn xa_air_fmt_tail_clauses(facts: Val, src: Val, attrs: Val) -> Val {
    let c1 = if facts.is_none() {
        None
    } else {
        vec![xa_cat3("(facts ", xa_air_join_sp(xa_air_fmt_facts_loop(facts, None)), ")")]
    };
    let spos = xa_air_fmt_src_pos(src);
    let c2 = if spos.is_none() {
        c1
    } else {
        xa_append_fast(c1, vec![xa_cat3("(src ", number_to_string(spos), ")")])
    };
    let c3 = (if attrs.is_none() { c2 } else { xa_append_fast(c2, xa_air_fmt_attrs_clauses(attrs, None)) });
    c3
}

/// Formats a single SSA destination binding as (name type).
pub fn xa_air_fmt_dst(d: Val) -> Val {
    xa_cat5("(", xa_air_sym_repr(nth(0, d)), " ", xa_air_fmt_type(nth(1, d)), ")")
}

/// Formats a multi-value SSA destination list as ((v1 t1) (v2 t2) ...).
pub fn xa_air_fmt_dsts_loop(ds: Val, acc: Val) -> Val {
    if ds.is_none() {
        xa_cat3("(", xa_air_join_sp(reverse(acc)), ")")
    } else {
        xa_air_fmt_dsts_loop(tail(ds), cons(xa_air_fmt_dst(head(ds)), acc))
    }
}

/// Formats an instruction's destination list, omitting outer parens for single-result bindings.
pub fn xa_air_fmt_dsts(ds: Val) -> Val {
    if tail(ds).is_none() {
        xa_air_fmt_dst(head(ds))
    } else {
        xa_air_fmt_dsts_loop(ds, None)
    }
}

/// Separates h.case arguments into formatted arms, the optional default block ref, and trailing operands.
pub fn xa_air_split_hcase_args(xs: Val, arms_acc: Val, def_blk: Val, extra_acc: Val) -> Val {
    if xs.is_none() {
        vec![reverse(arms_acc), def_blk, reverse(extra_acc)]
    } else {
        let x = head(xs);
        if (pairp(x) && (head(x) == sym("sw-arm")) && def_blk.is_none() && extra_acc.is_none()) {
            xa_air_split_hcase_args(tail(xs), cons(xa_air_fmt_sw_arm(x), arms_acc), def_blk, extra_acc)
        } else if (pairp(x) && (head(x) == sym("blk-ref")) && def_blk.is_none() && extra_acc.is_none()) {
            xa_air_split_hcase_args(tail(xs), arms_acc, x, extra_acc)
        } else {
            xa_air_split_hcase_args(tail(xs), arms_acc, def_blk, cons(xa_air_fmt_operand(x), extra_acc))
        }
    }
}

/// Formats h.case into its canonical grouped-arms and (default ...) token sequence.
pub fn xa_air_fmt_hcase_parts(args: Val) -> Val {
    if args.is_none() {
        vec!["h.case"]
    } else {
        let vstr = xa_air_fmt_operand(head(args));
        let hc = xa_air_split_hcase_args(tail(args), None, None, None);
        let arms = nth(0, hc);
        let def_blk = nth(1, hc);
        let extras = nth(2, hc);
        let arms_str = xa_cat3("(", xa_air_join_sp(arms), ")");
        let p1 = vec!["h.case", vstr, arms_str];
        let p2 = if def_blk.is_none() {
            p1
        } else {
            xa_append_fast(p1, vec![xa_cat3("(default ", xa_air_fmt_blk_ref_list(def_blk), ")")])
        };
        xa_append_fast(p2, extras)
    }
}

/// Renders the (op args...) RHS expression of an assignment instruction, special-casing h.case.
pub fn xa_air_fmt_call_str(op: Val, args: Val) -> Val {
    if (op == "h.case") {
        xa_cat3("(", xa_air_join_sp(xa_air_fmt_hcase_parts(args)), ")")
    } else {
        let sop = xa_air_sym_repr(op);
        if args.is_none() {
            xa_cat3("(", sop, ")")
        } else {
            xa_cat5("(", sop, " ", xa_air_join_sp(xa_air_fmt_op_list_loop(args, None)), ")")
        }
    }
}

/// Renders a single AIR instruction line (assignment or void form) with 6-space indentation and clauses.
pub fn xa_air_fmt_inst(ins: Val) -> Val {
    let dsts = xa_air_inst_dsts(ins);
    let op = xa_air_inst_op(ins);
    let args = xa_air_inst_args(ins);
    let facts = xa_air_inst_facts(ins);
    let src = xa_air_inst_src(ins);
    let attrs = xa_air_inst_attrs(ins);
    let clauses = xa_air_fmt_tail_clauses(facts, src, attrs);
    if dsts.is_none() {
        let base_parts = if (op == "h.case") {
            xa_air_fmt_hcase_parts(args)
        } else {
            cons(xa_air_sym_repr(op), xa_air_fmt_op_list_loop(args, None))
        };
        let parts = xa_append_fast(base_parts, clauses);
        xa_cat3("      (", xa_air_join_sp(parts), ")")
    } else {
        let dstr = xa_air_fmt_dsts(dsts);
        let cstr = xa_air_fmt_call_str(op, args);
        if clauses.is_none() {
            xa_cat5("      (= ", dstr, " ", cstr, ")")
        } else {
            xa_cat5("      (= ", dstr, concat(" ", cstr), concat(" ", xa_air_join_sp(clauses)), ")")
        }
    }
}

/// Splits a switch terminator's argument tail into formatted arms and the final default block ref.
pub fn xa_air_fmt_switch_arms(xs: Val, arms_acc: Val) -> Val {
    if xs.is_none() {
        cons(reverse(arms_acc), None)
    } else if tail(xs).is_none() {
        cons(reverse(arms_acc), head(xs))
    } else {
        xa_air_fmt_switch_arms(tail(xs), cons(xa_air_fmt_sw_arm(head(xs)), arms_acc))
    }
}

/// Renders a block's terminator line with canonical syntax for jump, br, switch, and general terminators.
pub fn xa_air_fmt_term(tm: Val) -> Val {
    let op = xa_air_term_op(tm);
    let args = xa_air_term_args(tm);
    let src = xa_air_term_src(tm);
    let attrs = xa_air_term_attrs(tm);
    let clauses = xa_air_fmt_tail_clauses(None, src, attrs);
    let core = (if ((op == "jump") && pairp(args) && pairp(head(args)) && (head(head(args)) == sym("blk-ref"))) { {
        let br1 = head(args);
        let bn = xa_air_sym_repr(nth(1, br1));
        let bargs = nth(2, br1);
        cons("jump", cons(bn, xa_air_fmt_simple_op_list_loop(bargs, None)))
    } } else { (if ((op == "br") && (xa_list_len(args) == 3)) { vec![
        "br",
        xa_air_fmt_operand(nth(0, args)),
        xa_air_fmt_blk_ref_br(nth(1, args)),
        xa_air_fmt_blk_ref_br(nth(2, args))
    ] } else { (if ((op == "switch") && (xa_list_len(args) >= 2)) { {
        let vstr = xa_air_fmt_operand(head(args));
        let sa = xa_air_fmt_switch_arms(tail(args), None);
        let arms_str = xa_cat3("(", xa_air_join_sp(head(sa)), ")");
        let def_str = xa_cat3("(default ", xa_air_fmt_blk_ref_list(tail(sa)), ")");
        vec!["switch", vstr, arms_str, def_str]
    } } else { cons(xa_air_sym_repr(op), xa_air_fmt_op_list_loop(args, None)) }) }) });
    xa_cat3("      (", xa_air_join_sp(xa_append_fast(core, clauses)), ")")
}

/// Tail-recursively formats a list of attribute symbol names using canonical escaping.
pub fn xa_air_fmt_sym_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_air_fmt_sym_list(tail(xs), cons(xa_air_sym_repr(head(xs)), acc))
    }
}

/// Appends all formatted instructions of a basic block onto a reversed string accumulator.
pub fn xa_air_fmt_blk_insts(insts: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_fmt_blk_insts(insts, al_wrap((i + 1)), n, cons("\n", cons(xa_air_fmt_inst(al_vec_ref(insts, i)), acc)))
    }
}

/// Appends a formatted (block ...) form (header, attrs, instructions, terminator) onto a reversed accumulator.
pub fn xa_air_fmt_block(blk: Val, acc: Val) -> Val {
    let bname = xa_air_sym_repr(xa_air_blk_name(blk));
    let pstr = xa_air_fmt_params_loop(xa_air_blk_params(blk), None);
    let attrs = xa_air_blk_attrs(blk);
    let insts = xa_air_blk_insts(blk);
    let term = xa_air_blk_term(blk);
    let acc1 = cons("\n", cons(xa_cat4("    (block ", bname, " ", pstr), acc));
    let acc2 = if attrs.is_none() {
        acc1
    } else {
        cons(
            "\n",
            cons(xa_cat3("      (attrs ", xa_air_join_sp(xa_air_fmt_sym_list(attrs, None)), ")"), acc1)
        )
    };
    let acc3 = xa_air_fmt_blk_insts(insts, 0, insts.len(), acc2);
    let acc4 = cons(")", cons(xa_air_fmt_term(term), acc3));
    acc4
}

/// Appends all formatted basic blocks of a function onto a reversed string accumulator.
pub fn xa_air_fmt_fn_blocks(blocks: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_fmt_fn_blocks(blocks, al_wrap((i + 1)), n, xa_air_fmt_block(al_vec_ref(blocks, i), cons("\n", acc)))
    }
}

/// Formats non-effects/non-caps function attributes for inclusion in a function's (attrs ...) clause.
pub fn xa_air_fmt_fn_extra_attrs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let x = head(xs);
        if (x == "mod-local") {
            xa_air_fmt_fn_extra_attrs(tail(xs), acc)
        } else {
            xa_air_fmt_fn_extra_attrs(tail(xs), cons(
                (if stringp(x) { xa_air_sym_repr(x) } else { (if (pairp(x) && (head(x) == "wproof-body")) { xa_air_wproof_fmt_body(x) } else { xa_std_format_sexp(x) }) }),
                acc
            ))
        }
    }
}

/// Collects formatted (effects ...), (caps ...), and extra attribute entries for a function header.
pub fn xa_air_fmt_fn_attrs(fn_: Val) -> Val {
    let effs = xa_air_fn_effects(fn_);
    let caps = xa_air_fn_caps(fn_);
    let extra = xa_air_fn_attrs(fn_);
    let p1 = if (effs == 0) {
        None
    } else {
        vec![xa_cat3("(effects ", xa_air_join_sp(xa_air_eff_names(effs)), ")")]
    };
    let p2 = if (caps == 0) {
        p1
    } else {
        xa_append_fast(p1, vec![xa_cat3("(caps ", xa_air_join_sp(xa_air_cap_names(caps)), ")")])
    };
    let p3 = (if extra.is_none() { p2 } else { xa_append_fast(p2, xa_air_fmt_fn_extra_attrs(extra, None)) });
    p3
}

/// Appends a complete formatted (func ...) definition onto a reversed string accumulator.
pub fn xa_air_fmt_fn_into(fn_: Val, acc: Val) -> Val {
    let fname = xa_air_sym_repr(xa_air_fn_name(fn_));
    let pstr = xa_air_fmt_params_loop(xa_air_fn_params(fn_), None);
    let rstr = xa_air_fmt_rets_loop(xa_air_fn_rets(fn_), None);
    let fattrs = xa_air_fmt_fn_attrs(fn_);
    let blocks = xa_air_fn_blocks(fn_);
    let hdr = xa_cat5("  (func ", fname, " ", pstr, concat(" -> ", rstr));
    let acc1 = cons(hdr, acc);
    let __th_1 = if fattrs.is_none() {
        acc1
    } else {
        cons(xa_cat3("    (attrs ", xa_air_join_sp(fattrs), ")"), cons("\n", acc1))
    };
    let __th_2 = xa_air_fmt_fn_blocks(blocks, 0, blocks.len(), __th_1);
    cons(")", __th_2)
}

/// Renders a single air-fn record to a canonical S-expression string.
pub fn xa_air_print_fn(fn_: Val) -> Val {
    xa_join_rev(xa_air_fmt_fn_into(fn_, None))
}

/// Appends all formatted (data ...) declarations of a module onto a reversed string accumulator.
pub fn xa_air_fmt_mod_data(ds: Val, acc: Val) -> Val {
    if ds.is_none() {
        acc
    } else {
        let d = head(ds);
        let line = xa_cat5(
            "  (data ",
            xa_air_sym_repr(nth(0, d)),
            " ",
            xa_air_sym_repr(nth(1, d)),
            concat(" ", concat(xa_std_format_sexp(nth(2, d)), ")"))
        );
        xa_air_fmt_mod_data(tail(ds), cons(line, cons("\n", acc)))
    }
}

/// Appends all formatted (func ...) definitions of a module onto a reversed string accumulator.
pub fn xa_air_fmt_mod_funcs(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        xa_air_fmt_mod_funcs(tail(fns), xa_air_fmt_fn_into(head(fns), cons("\n", acc)))
    }
}

/// Renders a complete air-mod record to a canonical round-trippable S-expression string.
pub fn xa_air_print_mod(mod_: Val) -> Val {
    let mname = xa_air_sym_repr(xa_air_mod_name(mod_));
    let attrs = xa_air_mod_attrs(mod_);
    let data = xa_air_mod_data(mod_);
    let funcs = xa_air_mod_funcs(mod_);
    let acc0 = vec![concat("(air-module ", mname)];
    let __th_1 = if attrs.is_none() {
        acc0
    } else {
        cons(xa_cat3("  (attrs ", xa_air_join_sp(xa_air_fmt_sym_list(attrs, None)), ")"), cons("\n", acc0))
    };
    let __th_2 = xa_air_fmt_mod_data(data, __th_1);
    let __th_3 = xa_air_fmt_mod_funcs(funcs, __th_2);
    let __th_4 = cons(")", __th_3);
    xa_join_rev(__th_4)
}

/// Claim-fact errors of function `fn` (consed onto `acc`): C-F1 `len-lin` / `shape` only on entry and `body_0` loop
/// parameters with peers among the same parameters and never on an instruction; C-F2 no `cert` wrapper anywhere and
/// no claim in AIR-L (a function with no AIR-H operation beyond `h.const` / `h.refine`); C-F3 a `shape` names a
/// `__struct_` symbol; C-N1 no `nt:` string in an attribute, a fact or an `h.const` type.
pub fn xa_air_wproof_fact_errs(fn_: Val, fname: Val, acc: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let l_p = (!(al_truthy(&(xa_air_wproof_h_ops_p(blocks, 0)))));
    let e0 = xa_air_wproof_ps_errs(xa_air_fn_params(fn_), xa_air_fn_params(fn_), true, l_p, fname, acc);
    let e1 = if al_truthy(&(xa_air_wproof_nt_p(xa_air_fn_attrs(fn_), 4096))) {
        cons(concat("[AIR verify] ", concat(fname, ": nt: string survives (C-N1)")), e0)
    } else {
        e0
    };
    xa_air_wproof_blk_errs(blocks, 0, l_p, fname, e1)
}

/// True when a block of `blocks` from `b` holds an AIR-H operation other than `h.const` / `h.refine`.
pub fn xa_air_wproof_h_ops_p(blocks: Val, b: Val) -> Val {
    if (b >= blocks.len()) {
        None
    } else if al_truthy(&(xa_air_wproof_h_insts_p(xa_air_blk_insts(al_vec_ref(blocks, b)), 0))) {
        true
    } else {
        xa_air_wproof_h_ops_p(blocks, al_wrap((b + 1)))
    }
}

/// Scan of instructions `i..` for xa-air-wproof-h-ops-p.
pub fn xa_air_wproof_h_insts_p(insts: Val, i: Val) -> Val {
    if (i >= insts.len()) {
        None
    } else if al_truthy(&({
        let o = (xa_air_inst_op(al_vec_ref(insts, i))).to_string();
        if al_truthy(&(string_eq_at(o, 0, "h."))) {
            ((!(o == "h.const")) && (!(o == "h.refine")))
        } else {
            None
        }
    })) {
        true
    } else {
        xa_air_wproof_h_insts_p(insts, al_wrap((i + 1)))
    }
}

/// Errors of blocks `b..`: their parameters (claims allowed only on block 0 and `body_0` of AIR-H) and instructions.
pub fn xa_air_wproof_blk_errs(blocks: Val, b: Val, l_p: Val, fname: Val, acc: Val) -> Val {
    if (b >= blocks.len()) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        let ps = xa_air_blk_params(blk);
        let e1 = xa_air_wproof_ps_errs(ps, ps, ((b == 0) || (xa_air_blk_name(blk) == "body_0")), l_p, fname, acc);
        xa_air_wproof_blk_errs(blocks, al_wrap((b + 1)), l_p, fname, xa_air_wproof_inst_errs(xa_air_blk_insts(blk), 0, fname, e1))
    }
}

/// Errors of parameters `ps` (peer scope `all`, claims placed legally when `ok-place` and not AIR-L `l-p`).
pub fn xa_air_wproof_ps_errs(ps: Val, all: Val, ok_place: Val, l_p: Val, fname: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        xa_air_wproof_ps_errs(tail(ps), all, ok_place, l_p, fname, xa_air_wproof_fs_errs(xa_air_v_param_facts(head(ps)), all, ok_place, l_p, fname, acc))
    }
}

/// Errors of the fact list `fs` of one parameter.
pub fn xa_air_wproof_fs_errs(fs: Val, all: Val, ok_place: Val, l_p: Val, fname: Val, acc: Val) -> Val {
    if fs.is_none() {
        acc
    } else {
        let f = head(fs);
        let h = (if pairp(f) { head(f).to_string() } else { "" });
        let e = (if al_truthy(&(xa_air_wproof_nt_p(f, 256))) { "nt: string survives (C-N1)" } else { (if (h == "cert") { "internal (cert ...) fact (C-F2)" } else { (if (!((h == "len-lin") || (h == "shape"))) { None } else { (if al_truthy(&(l_p)) { "len-lin / shape claim survives into AIR-L (C-F2)" } else { (if (!al_truthy(&(ok_place))) { "len-lin / shape claim off an entry or body_0 parameter (C-F1)" } else { (if ((h == "shape") && (!(al_truthy(&(string_eq_at((nth(1, f)).to_string(), 0, "__struct_")))))) { "shape names no struct symbol (C-F3)" } else { (if ((h == "len-lin") && (!(al_truthy(&(xa_air_wproof_peers_in_p(tail(tail(f)), all)))))) { "len-lin peer is no parameter of the same list (C-F1)" } else { None }) }) }) }) }) }) });
        xa_air_wproof_fs_errs(tail(fs), all, ok_place, l_p, fname, if e.is_none() {
            acc
        } else {
            cons(concat("[AIR verify] ", concat(fname, concat(": ", e))), acc)
        })
    }
}

/// True when every `(C P)` term of `ts` names a parameter of `ps`.
pub fn xa_air_wproof_peers_in_p(ts: Val, ps: Val) -> Val {
    if ts.is_none() {
        true
    } else if (pairp(head(ts)) &&
        al_truthy(&(xa_air_wproof_param_named_p(ps, (nth(1, head(ts))).to_string())))) {
        xa_air_wproof_peers_in_p(tail(ts), ps)
    } else {
        None
    }
}

/// True when a parameter of `ps` is named `n`.
pub fn xa_air_wproof_param_named_p(ps: Val, n: Val) -> Val {
    if ps.is_none() {
        None
    } else if (xa_air_v_param_name(head(ps)) == n) {
        true
    } else {
        xa_air_wproof_param_named_p(tail(ps), n)
    }
}

/// Errors of instructions `i..`: a claim or `cert` in instruction facts (C-F1 / C-F2) and `nt:` strings (C-N1).
pub fn xa_air_wproof_inst_errs(insts: Val, i: Val, fname: Val, acc: Val) -> Val {
    if (i >= insts.len()) {
        acc
    } else {
        let x = al_vec_ref(insts, i);
        let e = (if al_truthy(&(xa_air_wproof_facts_claim_p(xa_air_inst_facts(x)))) { "claim or (cert ...) fact on an instruction (C-F1/C-F2)" } else { (if (al_truthy(&(xa_air_wproof_nt_p(xa_air_inst_facts(x), 256))) ||
            al_truthy(&(xa_air_wproof_nt_p(xa_air_inst_attrs(x), 256))) ||
            ((xa_air_inst_op(x).to_string() == "h.const") &&
                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(x))), sym("imm-type")) &&
                al_truthy(&(xa_air_wproof_nt_p(xa_air_inst_args(x), 64))))) { "nt: string survives (C-N1)" } else { None }) });
        xa_air_wproof_inst_errs(insts, al_wrap((i + 1)), fname, if e.is_none() {
            acc
        } else {
            cons(concat("[AIR verify] ", concat(fname, concat(": ", e))), acc)
        })
    }
}

/// True when the tree `x` (at most `k` nodes visited) holds a string or symbol starting with `nt:`.
pub fn xa_air_wproof_nt_p(x: Val, k: Val) -> Val {
    xa_air_wproof_nt_loop(vec![x], k)
}

/// Worklist loop of xa-air-wproof-nt-p.
pub fn xa_air_wproof_nt_loop(stk: Val, k: Val) -> Val {
    if (stk.is_none() || (k <= 0)) {
        None
    } else if pairp(head(stk)) {
        xa_air_wproof_nt_loop(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), al_wrap((k - 1)))
    } else if ((stringp(head(stk)) || (symbolp(head(stk)) && (!head(stk).is_none()))) &&
        al_truthy(&(string_eq_at(head(stk).to_string(), 0, "nt:")))) {
        true
    } else {
        xa_air_wproof_nt_loop(tail(stk), al_wrap((k - 1)))
    }
}

/// Defensive peer drop (Section 7.1) at the start of the AIR-L pipeline: every `len-of` fact on a parameter that names
/// no value of `fn`, and every `len-lin` / `shape` / `cert` claim, is removed; `fn` itself when none is present.
pub fn xa_air_wproof_peer_drop(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    if (!(vecp(blocks) &&
        (al_truthy(&(xa_air_wproof_pd_ps_p(xa_air_fn_params(fn_), xa_air_fn_valtbl(fn_)))) ||
            al_truthy(&(xa_air_wproof_pd_blks_p(blocks, 0, xa_air_fn_valtbl(fn_))))))) {
        fn_
    } else {
        xa_air_mk_fn(
            xa_air_fn_name(fn_),
            xa_air_wproof_pd_ps(xa_air_fn_params(fn_), xa_air_fn_valtbl(fn_), None),
            xa_air_fn_rets(fn_),
            xa_air_fn_effects(fn_),
            xa_air_fn_caps(fn_),
            xa_air_list_to_vec(xa_air_wproof_pd_blks(blocks, 0, xa_air_fn_valtbl(fn_), None)),
            xa_air_fn_valtbl(fn_),
            xa_air_fn_valord(fn_),
            xa_air_fn_blkidx(fn_),
            xa_air_fn_attrs(fn_)
        )
    }
}

/// True for a parameter fact the peer drop removes.
pub fn xa_air_wproof_pd_fact_p(f: Val, vt: Val) -> Val {
    al_or(
        xa_air_wproof_claim_p(f),
        || (
            pairp(f) &&
            (
                (head(f).to_string() == "len-of") &&
                (pairp(tail(f)) && (xa_air_v_val_entry((nth(1, f)).to_string(), vt)).is_none())
            )
        )
    )
}

/// True when a parameter of `ps` carries a fact the peer drop removes.
pub fn xa_air_wproof_pd_ps_p(ps: Val, vt: Val) -> Val {
    if ps.is_none() {
        None
    } else if al_truthy(&(xa_air_wproof_pd_fs_p(xa_air_v_param_facts(head(ps)), vt))) {
        true
    } else {
        xa_air_wproof_pd_ps_p(tail(ps), vt)
    }
}

/// True when the fact list `fs` holds a fact the peer drop removes.
pub fn xa_air_wproof_pd_fs_p(fs: Val, vt: Val) -> Val {
    if fs.is_none() {
        None
    } else if al_truthy(&(xa_air_wproof_pd_fact_p(head(fs), vt))) {
        true
    } else {
        xa_air_wproof_pd_fs_p(tail(fs), vt)
    }
}

/// True when the function or a block of `blocks` (from `b`) carries a fact the peer drop removes.
pub fn xa_air_wproof_pd_blks_p(blocks: Val, b: Val, vt: Val) -> Val {
    if (b >= blocks.len()) {
        None
    } else if al_truthy(&(xa_air_wproof_pd_ps_p(xa_air_blk_params(al_vec_ref(blocks, b)), vt))) {
        true
    } else {
        xa_air_wproof_pd_blks_p(blocks, al_wrap((b + 1)), vt)
    }
}

/// Parameters `ps` with the dropped facts removed.
pub fn xa_air_wproof_pd_ps(ps: Val, vt: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let fs = xa_air_wproof_pd_fs(xa_air_v_param_facts(p), vt, None);
        xa_air_wproof_pd_ps(tail(ps), vt, cons((if fs.is_none() { vec![nth(0, p), nth(1, p)] } else { vec![nth(0, p), nth(1, p), fs] }), acc))
    }
}

/// Fact list `fs` without the dropped facts.
pub fn xa_air_wproof_pd_fs(fs: Val, vt: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_air_wproof_pd_fact_p(head(fs), vt))) {
        xa_air_wproof_pd_fs(tail(fs), vt, acc)
    } else {
        xa_air_wproof_pd_fs(tail(fs), vt, cons(head(fs), acc))
    }
}

/// Blocks `b..` with the dropped parameter facts removed.
pub fn xa_air_wproof_pd_blks(blocks: Val, b: Val, vt: Val, acc: Val) -> Val {
    if (b >= blocks.len()) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, b);
        xa_air_wproof_pd_blks(blocks, al_wrap((b + 1)), vt, cons(
            if al_truthy(&(xa_air_wproof_pd_ps_p(xa_air_blk_params(blk), vt))) {
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_wproof_pd_ps(xa_air_blk_params(blk), vt, None),
                    xa_air_blk_insts(blk),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
            } else {
                blk
            },
            acc
        ))
    }
}

/// Parse a W13-C claim fact form `(len-lin K (C P) ...)` or `(shape NAME)` (head `hd`) into its validated fact; the
/// internal `(cert ...)` wrapper is never accepted from input.
pub fn xa_air_wproof_parse_fact(hd: Val, form: Val) -> Val {
    if (hd == "cert") {
        xa_air_err("air-parse: reserved (cert ...) fact")
    } else if (hd == "shape") {
        let f = vec!["shape", xa_air_ident_str(nth(1, form))];
        if ((xa_list_len(form) == 2) && al_truthy(&(xa_air_fact_valid_p(f)))) {
            xa_air_ok(f)
        } else {
            xa_air_err("air-parse: invalid shape in fact")
        }
    } else {
        let ts = xa_air_wproof_parse_terms(tail(tail(form)), None);
        let f = (if al_eq(ts, sym("bad")) { None } else { cons("len-lin", cons(nth(1, form), ts)) });
        if (pairp(f) && al_truthy(&(xa_air_fact_valid_p(f)))) {
            xa_air_ok(f)
        } else {
            xa_air_err("air-parse: invalid len-lin in fact")
        }
    }
}

/// `(C "P")` terms of a parsed `len-lin` form, or 'bad.
pub fn xa_air_wproof_parse_terms(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (pairp(head(xs)) &&
        al_truthy(&(xa_air_proper_list_p(head(xs)))) &&
        (xa_list_len(head(xs)) == 2) &&
        numberp(nth(0, head(xs)))) {
        let p = xa_air_val_ident_str(nth(1, head(xs)));
        if stringp(p) {
            xa_air_wproof_parse_terms(tail(xs), cons(vec![nth(0, head(xs)), p], acc))
        } else {
            sym("bad")
        }
    } else {
        sym("bad")
    }
}

/// Canonical text of a claim fact (`len-lin`, `shape`) or of the internal `cert` wrapper (dumps only).
pub fn xa_air_wproof_fmt_fact(f: Val) -> Val {
    if (head(f) == "cert") {
        concat("(cert ", concat(xa_air_wproof_fmt_claim(nth(1, f)), ")"))
    } else {
        xa_air_wproof_fmt_claim(f)
    }
}

/// Canonical text of a `len-lin` or `shape` claim.
pub fn xa_air_wproof_fmt_claim(f: Val) -> Val {
    if (!pairp(f)) {
        xa_std_format_sexp(f)
    } else if (head(f) == "shape") {
        concat("(shape ", concat(xa_air_sym_repr((nth(1, f)).to_string()), ")"))
    } else {
        concat("(len-lin ", concat((nth(1, f)).to_string(), concat(xa_air_wproof_fmt_named(tail(tail(f)), None), ")")))
    }
}

/// ` (C P)` texts of named `len-lin` terms.
pub fn xa_air_wproof_fmt_named(ts: Val, acc: Val) -> Val {
    if ts.is_none() {
        xa_join_rev(acc)
    } else {
        xa_air_wproof_fmt_named(tail(ts), cons(
            concat(" (", concat((nth(0, head(ts))).to_string(), concat(" ", concat(xa_air_sym_repr((nth(1, head(ts))).to_string()), ")")))),
            acc
        ))
    }
}

/// Text `(len-lin K (C J) ...)` of a canonical fact `(K . ((J . C) ...))`, peers named by parameter index, or
/// `(shape S)` of a `shape` fact.
pub fn xa_air_wproof_fmt_canon(cn: Val) -> Val {
    if al_truthy(&(xa_air_wproof_shape_p(cn))) {
        concat("(shape ", concat(xa_air_sym_repr((nth(1, cn)).to_string()), ")"))
    } else {
        concat("(len-lin ", concat(head(cn).to_string(), concat(xa_air_wproof_fmt_idx(tail(cn), None), ")")))
    }
}

/// ` (C J)` texts of canonical terms.
pub fn xa_air_wproof_fmt_idx(ts: Val, acc: Val) -> Val {
    if ts.is_none() {
        xa_join_rev(acc)
    } else {
        xa_air_wproof_fmt_idx(tail(ts), cons(
            concat(" (", concat(tail(head(ts)).to_string(), concat(" ", concat(head(head(ts)).to_string(), ")")))),
            acc
        ))
    }
}

/// Text of a `wproof` clause `(ID ("ops" V ...) ("wit" (I KIND canon) ...))`: `(attr wproof (ID (ops V ...) (wit (I KIND
/// FACT) ...)))`, printed for dumps only. The compiler parser rejects the reserved `wproof` attribute key, and the
/// generic `(attr ...)` shape keeps the dump readable by `alien-ir-verify`, which treats it as an untrusted claim.
pub fn xa_air_wproof_fmt_clause(v: Val) -> Val {
    if (!(pairp(v) && pairp(tail(v)) && pairp(tail(tail(v))))) {
        "(attr wproof ?)"
    } else {
        concat("(attr wproof (", concat(xa_air_sym_repr(head(v).to_string()), concat(" (ops", concat(xa_air_wproof_fmt_ops(tail(nth(1, v)), None), concat(") (wit", concat(xa_air_wproof_fmt_wits(tail(nth(2, v)), None), ")))"))))))
    }
}

/// ` V` texts of clause operands (`_` for a non-variable operand).
pub fn xa_air_wproof_fmt_ops(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_join_rev(acc)
    } else {
        xa_air_wproof_fmt_ops(tail(xs), cons(concat(" ", (if stringp(head(xs)) { xa_air_sym_repr(head(xs)) } else { "_" })), acc))
    }
}

/// ` (I KIND FACT)` texts of clause witnesses.
pub fn xa_air_wproof_fmt_wits(ws: Val, acc: Val) -> Val {
    if ws.is_none() {
        xa_join_rev(acc)
    } else {
        let w = head(ws);
        xa_air_wproof_fmt_wits(tail(ws), cons(
            if (pairp(w) && pairp(tail(w)) && pairp(tail(tail(w))) && pairp(nth(2, w))) {
                concat(" (", concat((nth(0, w)).to_string(), concat(" ", concat((nth(1, w)).to_string(), concat(" ", concat(xa_air_wproof_fmt_canon(nth(2, w)), ")"))))))
            } else {
                " ?"
            },
            acc
        ))
    }
}

/// Text of the internal function attribute `("wproof-body" ("twin" ("entry" (I . canon) ...)))` (or `checked`).
pub fn xa_air_wproof_fmt_body(x: Val) -> Val {
    let b = (if pairp(tail(x)) { nth(1, x) } else { None });
    let k = (if pairp(b) { head(b).to_string() } else { "checked" });
    let es = (if (pairp(b) && pairp(tail(b))) { tail(nth(1, b)) } else { None });
    if (k == "twin") {
        concat("(wproof-body twin (entry", concat(xa_air_wproof_fmt_entry(es, None), "))"))
    } else {
        concat("(wproof-body ", concat(k, ")"))
    }
}

/// ` (I FACT)` texts of a twin's entry facts.
pub fn xa_air_wproof_fmt_entry(es: Val, acc: Val) -> Val {
    if es.is_none() {
        xa_join_rev(acc)
    } else {
        xa_air_wproof_fmt_entry(tail(es), cons(
            concat(" (", concat(head(head(es)).to_string(), concat(" ", concat(xa_air_wproof_fmt_canon(tail(head(es))), ")")))),
            acc
        ))
    }
}

/// AIR-L caller text of the self-test: `len(a) = len(b) + 1` guarded by the value-word `l.eq` H2L emits (compare word
/// `cmp`, success branch order `ord`), then `pre` instructions and the site `site` in block `ok`.
pub fn xa_air_wproof_st_src(cmp: Val, ord: Val, pre: Val, site: Val) -> Val {
    concat("(air-module st (attrs target-independent)\n  (func c ((a val) (b val) (d val)) -> (val)\n    (block entry ((a val) (b val) (d val))\n", concat("      (= (r0 val) (call.rt (sym rt_b_len) a))\n      (= (r1 val) (call.rt (sym rt_b_len) b))\n", concat("      (= (v2 val) (h.const (i 1)))\n      (= (s val) (call.rt (sym rt_add2) r1 v2))\n", concat("      (= (x0 i64) (l.val.bits r0))\n      (= (x1 i64) (l.val.bits ", concat(cmp, concat("))\n      (= (c0 b1) (l.eq x0 x1))\n      (br c0 ", concat(ord, concat("))\n    (block ok ()\n", concat(pre, concat(site, "\n    (block bad ()\n      (trap (sym type)))))\n"))))))))))
}

/// First function of parsed AIR text `src`, or nil.
pub fn xa_air_wproof_st_fn(src: Val) -> Val {
    let pr = xa_air_parse_str(src);
    if head(pr).is_none() {
        None
    } else {
        head(xa_air_mod_funcs(tail(pr)))
    }
}

/// `fn` with the `wproof` clause `wits` attached to every worker call (instructions and terminators).
pub fn xa_air_wproof_st_attach(fn_: Val, wits: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let sm = xa_air_wproof_st_sites(blocks, 0, wits, HashMap::new());
    xa_air_wproof_retarget_fn(fn_, sm)
}

/// Retarget map naming each worker call of blocks `b..` with itself as the target and the claimed `wits`.
pub fn xa_air_wproof_st_sites(blocks: Val, b: Val, wits: Val, acc: Val) -> Val {
    if (b >= blocks.len()) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let a1 = if ((!term.is_none()) &&
                al_truthy(&(xa_air_wproof_st_call_p(xa_air_term_op(term).to_string(), xa_air_term_args(term))))) {
            map_put(acc, xa_air_wproof_site_key(b, -1), vec![xa_air_v_callee_name(xa_air_term_args(term)), wits])
        } else {
            acc
        };
        xa_air_wproof_st_sites(blocks, al_wrap((b + 1)), wits, xa_air_wproof_st_isites(xa_air_blk_insts(blk), 0, b, wits, a1))
    }
}

/// Instruction part of xa-air-wproof-st-sites.
pub fn xa_air_wproof_st_isites(insts: Val, i: Val, b: Val, wits: Val, acc: Val) -> Val {
    if (i >= insts.len()) {
        acc
    } else {
        let x = al_vec_ref(insts, i);
        xa_air_wproof_st_isites(insts, al_wrap((i + 1)), b, wits, if al_truthy(&(xa_air_wproof_st_call_p(xa_air_inst_op(x).to_string(), xa_air_inst_args(x)))) {
            map_put(acc, xa_air_wproof_site_key(b, i), vec![xa_air_v_callee_name(xa_air_inst_args(x)), wits])
        } else {
            acc
        })
    }
}

/// True for a self-test call whose callee has a worker prefix (fixtures only; production uses worker sets).
pub fn xa_air_wproof_st_call_p(op: Val, args: Val) -> Val {
    if ((op == "call") || (op == "tailcall")) {
        (if pairp(args) { xa_air_wproof_worker_sym_p(xa_air_v_callee_name(args)) } else { None })
    } else {
        None
    }
}

/// `fn` with every `wproof` clause dropped (its `wproof-calls` attribute kept): a pass that lost the clauses.
pub fn xa_air_wproof_st_strip(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    xa_air_mk_fn(
        xa_air_fn_name(fn_),
        xa_air_fn_params(fn_),
        xa_air_fn_rets(fn_),
        xa_air_fn_effects(fn_),
        xa_air_fn_caps(fn_),
        xa_air_list_to_vec(xa_air_wproof_st_strip_blks(blocks, 0, None)),
        xa_air_fn_valtbl(fn_),
        xa_air_fn_valord(fn_),
        xa_air_fn_blkidx(fn_),
        xa_air_fn_attrs(fn_)
    )
}

/// Blocks `b..` with clause-free terminators.
pub fn xa_air_wproof_st_strip_blks(blocks: Val, b: Val, acc: Val) -> Val {
    if (b >= blocks.len()) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        xa_air_wproof_st_strip_blks(blocks, al_wrap((b + 1)), cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                if term.is_none() {
                    term
                } else {
                    xa_air_mk_term(
                        xa_air_term_op(term),
                        xa_air_term_args(term),
                        xa_air_term_src(term),
                        xa_air_wproof_drop_clause(xa_air_term_attrs(term), None)
                    )
                },
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// `fn` carrying the twin attribute with entry facts `efs` (in memory; no parser accepts it).
pub fn xa_air_wproof_st_twin(fn_: Val, efs: Val) -> Val {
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
        cons(vec!["wproof-body", vec!["twin", cons("entry", efs)]], xa_air_fn_attrs(fn_))
    )
}

/// Callee of the terminator call of `fn`'s block named `bname`, else of its first call instruction, else nil.
pub fn xa_air_wproof_st_callee(fn_: Val, bname: Val) -> Val {
    let b = xa_air_fn_blkidx(fn_).get(bname);
    let blk = (if b.is_none() { None } else { al_vec_ref(xa_air_fn_blocks(fn_), b) });
    if blk.is_none() {
        None
    } else {
        xa_air_wproof_st_first_call(cons(
            vec![xa_air_term_op(xa_air_blk_term(blk)), xa_air_term_args(xa_air_blk_term(blk)), None],
            reverse(xa_air_wproof_triples_insts(xa_air_blk_insts(blk), 0, None))
        ))
    }
}

/// Callee of the first call triple of `ts`.
pub fn xa_air_wproof_st_first_call(ts: Val) -> Val {
    if ts.is_none() {
        None
    } else if al_truthy(&({
        let o = head(head(ts)).to_string();
        ((o == "call") || (o == "tailcall"))
    })) {
        xa_air_v_callee_name(nth(1, head(ts)))
    } else {
        xa_air_wproof_st_first_call(tail(ts))
    }
}

/// True when AIR-L function `fn` (with `wits` attached unless `bare`) keeps its site in block `ok` on the worker when
/// `keep`, or demotes it to `partner` otherwise, and the strict backstop agrees (no error exactly when kept).
pub fn xa_air_wproof_st_case_p(fn_: Val, wits: Val, bare: Val, keep: Val, partner: Val) -> Val {
    if fn_.is_none() {
        None
    } else {
        let f1 = (if al_truthy(&(bare)) { fn_ } else { xa_air_wproof_st_attach(fn_, wits) });
        let l = xa_air_wproof_l_check(f1);
        let errs = xa_air_wproof_verify_mod(vec![f1, xa_air_wproof_st_callee_twin()], None);
        let cn = xa_air_wproof_st_callee(l, "ok");
        if al_truthy(&(keep)) {
            (if al_truthy(&(xa_air_wproof_worker_sym_p(cn))) { errs.is_none() } else { None })
        } else {
            (
                (cn == partner) &&
                (pairp(errs) && xa_air_wproof_clause_of(xa_air_wproof_st_site_attrs(l)).is_none())
            )
        }
    }
}

/// The self-test callee twin `__air_u_f` (entry fact `len(a) = 1 + len(b)`), so the backstop knows it is a worker.
pub fn xa_air_wproof_st_callee_twin() -> Val {
    xa_air_wproof_st_twin(xa_air_wproof_st_fn("(air-module st (attrs target-independent)\n  (func __air_u_f ((a val) (b val) (d val)) -> (val)\n    (block entry ((a val) (b val) (d val))\n      (ret a))))\n"), vec![cons(0, cons(1, vec![cons(1, 1)]))])
}

/// Attributes of the site in block `ok` of `fn` (terminator first, else the first call instruction).
pub fn xa_air_wproof_st_site_attrs(fn_: Val) -> Val {
    let b = xa_air_fn_blkidx(fn_).get("ok");
    let term = (if b.is_none() { None } else { xa_air_blk_term(al_vec_ref(xa_air_fn_blocks(fn_), b)) });
    if term.is_none() {
        None
    } else {
        xa_air_term_attrs(term)
    }
}

/// Pillar C arithmetic bound pins: `x + (2^28 - 2)` and `(-200000000) + 3 * 100000000 + x` normalize, while a literal
/// `2^28` and an accumulator `c0 + sc*k = 2^28 - 1` do not.
pub fn xa_air_wproof_st_bounds_p() -> Val {
    let fn_ = xa_air_wproof_st_fn(concat("(air-module st (attrs target-independent)\n  (func h ((x val)) -> (val)\n    (block entry ((x val))\n", concat("      (= (n val) (call.rt (sym rt_b_len) x))\n      (= (k1 val) (h.const (i 268435454)))\n", concat("      (= (e1 val) (h.add n k1))\n      (= (m val) (h.const (i -200000000)))\n      (= (k3 val) (h.const (i 3)))\n", concat("      (= (h8 val) (h.const (i 100000000)))\n      (= (p val) (h.mul k3 h8))\n      (= (q val) (h.add m p))\n", concat("      (= (e2 val) (h.add q n))\n      (= (big val) (h.const (i 268435456)))\n      (= (e3 val) (h.add n big))\n", concat("      (= (one val) (h.const (i 1)))\n      (= (w val) (h.add e1 one))\n", "      (ret n))))\n")))))));
    if fn_.is_none() {
        None
    } else {
        let fi = xa_air_wproof_h_info(fn_);
        (
            pairp(xa_air_wproof_h_eval(fi, vec![sym("var"), "e1"])) &&
            (
                pairp(xa_air_wproof_h_eval(fi, vec![sym("var"), "e2"])) &&
                (
                    (xa_air_wproof_h_eval(fi, vec![sym("var"), "e3"])).is_none() &&
                    (
                        (xa_air_wproof_h_eval(fi, vec![sym("var"), "w"])).is_none() &&
                        (xa_air_wproof_lin_canon(
                            cons(1, vec![cons("q", 2), cons("p", 1)]),
                            xa_sb_put("q", 1, xa_sb_put("p", 0, HashMap::new()))
                        ) == cons(1, vec![cons(0, 1), cons(1, 2)]))
                    )
                )
            )
        )
    }
}

/// Self-test entry: certify the parsed AIR-H module `src`, then lower its first relied-upon base body after an extra
/// function attribute changed its text; the gate must stop with `wproof: <fn> changed after certification`.
pub fn xa_air_wproof_st_changed(src: Val) -> Val {
    let pr = xa_air_parse_str(src);
    let fns = (if head(pr).is_none() { None } else { xa_air_mod_funcs(tail(pr)) });
    let dk = if fns.is_none() {
        HashMap::new()
    } else {
        xa_air_h2l_build_data_kinds(xa_air_mod_data(tail(pr)), HashMap::new())
    };
    let wcr = xa_air_wproof_certify_fns(fns, dk);
    let tbl = xa_air_wproof_tbl(tail(wcr));
    let fn_ = xa_air_wproof_st_relied(head(wcr), tbl);
    if fn_.is_none() {
        "no certified body"
    } else {
        let m = xa_air_mk_fn(
            xa_air_fn_name(fn_),
            xa_air_fn_params(fn_),
            xa_air_fn_rets(fn_),
            xa_air_fn_effects(fn_),
            xa_air_fn_caps(fn_),
            xa_air_fn_blocks(fn_),
            xa_air_fn_valtbl(fn_),
            xa_air_fn_valord(fn_),
            xa_air_fn_blkidx(fn_),
            cons("no-loop-vec", xa_air_fn_attrs(fn_))
        );
        xa_air_print_fn(xa_air_h2l_fn_with_data(m, tail(wcr)))
    }
}

/// First function of `fns` whose table entry pins its text (a base or twin something relies on), else nil.
pub fn xa_air_wproof_st_relied(fns: Val, tbl: Val) -> Val {
    if (fns.is_none() || tbl.is_none()) {
        None
    } else if al_truthy(&({
        let e = xa_sb_get_val(xa_air_fn_name(head(fns)), tbl);
        ((!e.is_none()) && stringp(e[1]))
    })) {
        head(fns)
    } else {
        xa_air_wproof_st_relied(tail(fns), tbl)
    }
}

/// Self-test entry over AIR-L text `src` (driven by tests/compiler/w13c_wproof_airl_test.aln): the first function,
/// marked a twin with entry facts `efs` when given, gets the `wproof` clause `wits` on every worker call; then
/// xa-air-wproof-l-check runs, and the backstop verifies the clause beside the second function marked a twin with
/// entry facts `cefs`. Returns `(callee-of-block-ok backstop-error-count)`, or `("parse-error" -1)`.
pub fn xa_air_wproof_st_l(src: Val, wits: Val, efs: Val, cefs: Val) -> Val {
    let pr = xa_air_parse_str(src);
    let fs = (if head(pr).is_none() { None } else { xa_air_mod_funcs(tail(pr)) });
    if fs.is_none() {
        vec!["parse-error", -1]
    } else {
        let f0 = (if efs.is_none() { head(fs) } else { xa_air_wproof_st_twin(head(fs), efs) });
        let f1 = xa_air_wproof_st_attach(f0, wits);
        let l = xa_air_wproof_l_check(f1);
        let tw = (if pairp(tail(fs)) { vec![xa_air_wproof_st_twin(nth(1, fs), cefs)] } else { None });
        vec![xa_air_wproof_st_callee(l, "ok"), xa_list_len(xa_air_wproof_verify_mod(cons(f1, tw), None))]
    }
}

/// Peer-drop pin (Section 7.1): a block parameter `len-of` fact naming a value the function lacks is removed by
/// xa-air-wproof-peer-drop while one naming a live value stays, and a function without such facts comes back `eq`.
pub fn xa_air_wproof_st_peer_drop_p() -> Val {
    let fn_ = xa_air_wproof_st_fn(concat("(air-module st (attrs target-independent)\n  (func h ((a val)) -> (val)\n    (block entry ((a val))\n", "      (jump k a a))\n    (block k ((x val ((len-of zz))) (y val ((len-of a))))\n      (ret x))))\n"));
    let d = (if fn_.is_none() { None } else { xa_air_wproof_peer_drop(fn_) });
    let ps = (if d.is_none() { None } else { xa_air_blk_params(xa_air_fn_blocks(d)[1]) });
    (
        pairp(ps) &&
        (
            (xa_air_v_param_facts(nth(0, ps))).is_none() &&
            (
                (xa_air_v_param_facts(nth(1, ps)) == vec![vec!["len-of", "a"]]) &&
                al_eq(xa_air_wproof_peer_drop(d), d)
            )
        )
    )
}

/// Self-test helper: verify AIR-L len/range IPA (call + tailcall), AIR-H plist IPA, x86-64 sv-nomv promotion,
/// and KD constant seeding all propagate W13-C worker (`__air_u_*`) call sites into their checked fallback partners.
pub fn xa_air_wproof_ipa_st_p() -> Val {
    let lr_src = concat("(air-module st_wp_lr\n", "  (func f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((w val (fix))) (ret w)))\n", "  (func __air_u_f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((w val (fix))) (ret w)))\n", "  (func main ((k val)) -> (val) (attrs entry)\n", "    (block entry ((k val)) (= (z val) (h.const (i 0)) (facts fix))\n", "      (= (o val) (h.const (i 1)) (facts fix)) (= (r0 val) (call (sym __air_u_f) z))\n", "      (= (r1 val) (call (sym f) o)) (ret r1))))");
    let tc_src = concat("(air-module st_wp_tc\n", "  (func f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((w val (fix))) (ret w)))\n", "  (func __air_u_f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((w val (fix))) (ret w)))\n", "  (func main ((k val)) -> (val) (attrs entry)\n", "    (block entry ((k val)) (= (z val) (h.const (i 0)) (facts fix))\n", "      (= (o val) (h.const (i 2)) (facts fix)) (= (r1 val) (call (sym f) o))\n", "      (tailcall (sym __air_u_f) z))))");
    let pl_src = concat("(air-module st_wp_pl\n", "  (func f ((x val)) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((x val)) (ret x)))\n", "  (func __air_u_f ((x val)) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((x val)) (ret x)))\n", "  (func main ((k val)) -> (val) (attrs entry)\n", "    (block entry ((k val)) (= (n val) (h.const (i 42)) (facts fix))\n", "      (= (e val) (h.const nil) (facts (tag 7))) (= (r0 val) (call (sym __air_u_f) n))\n", "      (= (r1 val) (call (sym f) e)) (ret r1))))");
    let sv_src = concat("(air-module st_wp_sv\n", "  (func f ((x val)) -> (val) (attrs (effects read write alloc))\n", "    (block entry ((x val)) (= (r val) (call.rt (sym rt_b_apply) x x)) (ret r)))\n", "  (func __air_u_f ((x val)) -> (val)\n", "    (block entry ((x val)) (ret x)))\n", "  (func caller ((x val)) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((x val)) (= (r val) (call (sym __air_u_f) x)) (ret r))))");
    let kd_src = concat("(air-module st_wp_kd\n", "  (func f ((w val (fix))) -> (val) (block entry ((w val (fix))) (ret w)))\n", "  (func __air_u_f ((w val (fix))) -> (val) (block entry ((w val (fix))) (ret w)))\n", "  (func main ((k val)) -> (val) (attrs entry)\n", "    (block entry ((k val)) (= (a val) (h.const (i -5)) (facts fix))\n", "      (= (b val) (h.const (i 10)) (facts fix)) (= (r0 val) (call (sym __air_u_f) a))\n", "      (= (r1 val) (call (sym f) b)) (ret r1))))");
    let lr_p = xa_air_parse_str(lr_src);
    let tc_p = xa_air_parse_str(tc_src);
    let pl_p = xa_air_parse_str(pl_src);
    let sv_p = xa_air_parse_str(sv_src);
    let kd_p = xa_air_parse_str(kd_src);
    let lr_fns = if al_truthy(&(xa_air_err_p(lr_p))) {
        None
    } else {
        xa_air_ipa_len_range_l_mod(xa_air_mod_funcs(tail(lr_p)), None)
    };
    let tc_fns = if al_truthy(&(xa_air_err_p(tc_p))) {
        None
    } else {
        xa_air_ipa_len_range_l_mod(xa_air_mod_funcs(tail(tc_p)), None)
    };
    let pl_fns = if al_truthy(&(xa_air_err_p(pl_p))) {
        None
    } else {
        xa_air_ipa_plist_mod(xa_air_mod_funcs(tail(pl_p)), HashMap::new())
    };
    let sv_fns0 = (if al_truthy(&(xa_air_err_p(sv_p))) { None } else { xa_air_mod_funcs(tail(sv_p)) });
    let sv_c0 = if (pairp(sv_fns0) && pairp(tail(sv_fns0)) && pairp(tail(tail(sv_fns0)))) {
        nth(2, sv_fns0)
    } else {
        None
    };
    let sv_c1 = if sv_c0.is_none() {
        None
    } else {
        xa_air_mk_fn(
            xa_air_fn_name(sv_c0),
            xa_air_fn_params(sv_c0),
            xa_air_fn_rets(sv_c0),
            xa_air_fn_effects(sv_c0),
            xa_air_fn_caps(sv_c0),
            xa_air_fn_blocks(sv_c0),
            xa_air_fn_valtbl(sv_c0),
            xa_air_fn_valord(sv_c0),
            xa_air_fn_blkidx(sv_c0),
            cons("sv-nomv-a64", xa_air_fn_attrs(sv_c0))
        )
    };
    let sv_fns = if sv_c1.is_none() {
        None
    } else {
        xa_air_ipa_svnm_promote_x64(vec![nth(0, sv_fns0), nth(1, sv_fns0), sv_c1])
    };
    let kd_sr = if al_truthy(&(xa_air_err_p(kd_p))) {
        None
    } else {
        xa_air_opt_kd_collect_seeds(xa_air_mod_funcs(tail(kd_p)), None)
    };
    let lr_r = if pairp(lr_fns) {
        xa_air_opt_kb_param_rng(xa_air_v_param_facts(head(xa_air_fn_params(head(lr_fns)))))
    } else {
        None
    };
    let tc_r = if pairp(tc_fns) {
        xa_air_opt_kb_param_rng(xa_air_v_param_facts(head(xa_air_fn_params(head(tc_fns)))))
    } else {
        None
    };
    let pl_fs = (if pairp(pl_fns) { xa_air_v_param_facts(head(xa_air_fn_params(head(pl_fns)))) } else { None });
    let sv_ok = (
        pairp(sv_fns) &&
        (
            pairp(tail(tail(sv_fns))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(nth(2, sv_fns)), "sv-nomv")))))
        )
    );
    let kd_tup = (if pairp(kd_sr) { tail(kd_sr).get("f") } else { None });
    let kd_ok = (pairp(kd_tup) && (pairp(head(kd_tup)) && (head(head(kd_tup)) <= -40)));
    if pairp(lr_r) {
        if (head(lr_r) <= 0) {
            if (tail(lr_r) >= 1) {
                if pairp(tc_r) {
                    if (head(tc_r) <= 0) {
                        if (tail(tc_r) >= 2) {
                            (if pl_fs.is_none() { (if al_truthy(&(sv_ok)) { kd_ok } else { None }) } else { None })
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

/// True when `pred` is a valid IEEE-754 floating-point comparison predicate for `l.fcmp`.
pub fn xa_air_v_fcmp_pred_ok_p(pred: Val) -> bool {
    let p = string_downcase(pred.to_string());
    (
        (p == "eq") ||
        (
            (p == "ne") ||
            (
                (p == "lt") ||
                (
                    (p == "le") ||
                    (
                        (p == "gt") ||
                        (
                            (p == "ge") ||
                            (
                                (p == "oeq") ||
                                (
                                    (p == "one") ||
                                    (
                                        (p == "olt") ||
                                        (
                                            (p == "ole") ||
                                            (
                                                (p == "ogt") ||
                                                (
                                                    (p == "oge") ||
                                                    (
                                                        (p == "ueq") ||
                                                        (
                                                            (p == "une") ||
                                                            (
                                                                (p == "ult") ||
                                                                (
                                                                    (p == "ule") ||
                                                                    (
                                                                        (p == "ugt") ||
                                                                        (
                                                                            (p == "uge") ||
                                                                            (
                                                                                (p == "ord") ||
                                                                                (
                                                                                    (p == "uno") ||
                                                                                    ((p == "==") || ((p == "!=") || ((p == "<") || ((p == "<=") || ((p == ">") || (p == ">="))))))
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
}

/// Validate optional `scale` and `off` operands of `l.loadx` (`has-val-p` nil) / `l.storex` (`has-val-p` t) are i64.
pub fn xa_air_v_check_idx_tail(rem: Val, has_val_p: Val, valtbl: Val, fn_name: Val, blk_name: Val, src: Val, opstr: Val, errs: Val) -> Val {
    let nrem = xa_list_len(rem);
    let has_sc = (nrem >= (if al_truthy(&(has_val_p)) { 4 } else { 3 }));
    let has_off = (nrem >= (if al_truthy(&(has_val_p)) { 5 } else { 4 }));
    let sty = (if al_truthy(&(has_sc)) { xa_air_v_op_type(nth(2, rem), valtbl) } else { None });
    let oty = (if al_truthy(&(has_off)) { xa_air_v_op_type(nth(3, rem), valtbl) } else { None });
    let e1 = if ((!al_truthy(&(has_sc))) || ((!sty.is_none()) && al_truthy(&(xa_air_v_type_is_p(sty, "i64"))))) {
        errs
    } else {
        xa_air_v_push_err(errs, fn_name, blk_name, src, concat(opstr, " scale must be i64"))
    };
    if ((!al_truthy(&(has_off))) || ((!oty.is_none()) && al_truthy(&(xa_air_v_type_is_p(oty, "i64"))))) {
        e1
    } else {
        xa_air_v_push_err(e1, fn_name, blk_name, src, concat(opstr, " offset must be i64"))
    }
}

/// Reject writes or atomic RMWs targeting static read-only `(data ...)` in unprivileged AIR modules.
pub fn xa_air_v_check_mut_base(base_op: Val, priv_p: Val, fn_name: Val, blk_name: Val, src: Val, opstr: Val, errs: Val) -> Val {
    if (priv_p.is_none() && al_eq(xa_air_v_op_tag(base_op), sym("imm-data"))) {
        xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            concat(opstr, " illegal on immutable static data base")
        )
    } else {
        errs
    }
}

/// Check typing of `l.fcmp` (valid IEEE-754 predicate, 1 b1 dst, matching float operands).
pub fn xa_air_v_check_fcmp(args: Val, ndsts: Val, d0ty: Val, valtbl: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    let has_p = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")));
    let rem = (if al_truthy(&(has_p)) { tail(args) } else { args });
    let a0ty = (if pairp(rem) { xa_air_v_op_type(nth(0, rem), valtbl) } else { None });
    let a1ty = (if (pairp(rem) && pairp(tail(rem))) { xa_air_v_op_type(nth(1, rem), valtbl) } else { None });
    let e0 = if ((!al_truthy(&(has_p))) || al_truthy(&(xa_air_v_fcmp_pred_ok_p(xa_air_v_op_arg1(head(args)))))) {
        errs
    } else {
        xa_air_v_push_err(errs, fn_name, blk_name, src, "l.fcmp unknown predicate")
    };
    let e1 = if ((ndsts == 1) && al_truthy(&(xa_air_v_type_is_p(d0ty, "b1")))) {
        e0
    } else {
        xa_air_v_push_err(e0, fn_name, blk_name, src, "l.fcmp must produce 1 b1 dst")
    };
    if (al_truthy(&(xa_air_v_float_type_p(a0ty))) &&
        al_truthy(&(xa_air_v_float_type_p(a1ty))) &&
        al_truthy(&(xa_air_type_eq_p(a0ty, a1ty)))) {
        e1
    } else {
        xa_air_v_push_err(e1, fn_name, blk_name, src, "l.fcmp expects matching float operands")
    }
}

/// Rename ops/insts/blocks of one unrolled copy `k` (blocks in `lset` get suffix `sfx`; header back-edges target `nxt-h`).
// local
fn xa_air_r2u_ren_bargs(ops: Val, vren: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let op = head(ops);
        let nv = (if al_eq(xa_air_v_op_tag(op), sym("var")) { vren.get(xa_air_v_op_arg1(op)) } else { None });
        xa_air_r2u_ren_bargs(tail(ops), vren, cons((if nv.is_none() { op } else { vec![sym("var"), nv] }), acc))
    }
}

// local
fn xa_air_r2u_ren_bref(op: Val, vren: Val, lset_n: Val, hname: Val, nxt_h: Val, sfx: Val) -> Val {
    let bn = xa_air_v_op_arg1(op).to_string();
    let nbn = (if (bn == hname) { nxt_h } else { (if lset_n.contains_key(bn) { concat(bn, sfx) } else { bn }) });
    vec![sym("blk-ref"), nbn, xa_air_r2u_ren_bargs(xa_air_v_op_arg2(op), vren, None)]
}

pub fn xa_air_r2u_ren_ops(ops: Val, vren: Val, lset_n: Val, hname: Val, nxt_h: Val, sfx: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        let nop = (if al_eq(tg, sym("var")) { {
            let nv = vren.get(xa_air_v_op_arg1(op));
            if nv.is_none() {
                op
            } else {
                vec![sym("var"), nv]
            }
        } } else { (if al_eq(tg, sym("blk-ref")) { xa_air_r2u_ren_bref(op, vren, lset_n, hname, nxt_h, sfx) } else { (if al_eq(tg, sym("sw-arm")) { {
            let br = nth(2, op);
            vec![
                sym("sw-arm"),
                nth(1, op),
                if al_eq(xa_air_v_op_tag(br), sym("blk-ref")) {
                    xa_air_r2u_ren_bref(br, vren, lset_n, hname, nxt_h, sfx)
                } else {
                    br
                }
            ]
        } } else { op }) }) });
        xa_air_r2u_ren_ops(tail(ops), vren, lset_n, hname, nxt_h, sfx, cons(nop, acc))
    }
}

pub fn xa_air_r2u_ren_dsts(ds: Val, vren: Val, acc: Val) -> Val {
    if ds.is_none() {
        reverse(acc)
    } else {
        let d = head(ds);
        let nm = xa_air_v_dst_name(d);
        let nv = vren.get(nm);
        xa_air_r2u_ren_dsts(tail(ds), vren, cons((if nv.is_none() { d } else { cons(nv, tail(d)) }), acc))
    }
}

pub fn xa_air_r2u_ren_insts(insts: Vec<Val>, i: i64, n: i64, vren: Val, lset_n: Val, hname: Val, nxt_h: Val, sfx: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        xa_air_r2u_ren_insts(insts, al_wrap((i + 1)), n, vren, lset_n, hname, nxt_h, sfx, cons(
            xa_air_mk_inst(
                xa_air_r2u_ren_dsts(xa_air_inst_dsts(ins), vren, None),
                xa_air_inst_op(ins),
                xa_air_r2u_ren_ops(xa_air_inst_args(ins), vren, lset_n, hname, nxt_h, sfx, None),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))
    }
}

pub fn xa_air_r2u_strip_lh(at: Val, acc: Val) -> Val {
    if at.is_none() {
        reverse(acc)
    } else {
        xa_air_r2u_strip_lh(tail(at), (if (head(at).to_string() == "loop-header") { acc } else { cons(head(at), acc) }))
    }
}

pub fn xa_air_r2u_build_vren(keys: Val, sfx: Val, m: Val) -> Val {
    if keys.is_none() {
        m
    } else {
        xa_air_r2u_build_vren(tail(keys), sfx, map_put(m, head(keys), concat(head(keys), sfx)))
    }
}

// local
fn xa_air_r2u_pin_iv(insts: Vec<Val>, i: i64, n: i64, ivb_nm: Val, vk: i64, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let hit = (
            pairp(ds) &&
            (
                tail(ds).is_none() &&
                ((xa_air_v_dst_name(head(ds)) == ivb_nm) && (xa_air_inst_op(ins).to_string() == "l.val.bits"))
            )
        );
        let nins = if al_truthy(&(hit)) {
            xa_air_mk_inst(
                ds,
                "l.add",
                vec![vec![sym("imm-i"), vk], vec![sym("imm-i"), 0]],
                None,
                xa_air_inst_src(ins),
                None
            )
        } else {
            ins
        };
        xa_air_r2u_pin_iv(insts, al_wrap((i + 1)), n, ivb_nm, vk, cons(nins, acc))
    }
}

// local
fn xa_air_r2u_clone_copy(lbids: Val, hbid: i64, blocks: Val, hname: Val, nxt_h: Val, lset_n: Val, sfx: Val, vren: Val, exit_on_true: Val, ivb_nm: Val, vk: i64, pin_p: Val, acc: Val) -> Val {
    if lbids.is_none() {
        reverse(acc)
    } else {
        let b = head(lbids);
        let blk = al_vec_ref(blocks, b);
        let bn = concat(xa_air_blk_name(blk).to_string(), sfx);
        let nps = xa_air_r2u_ren_dsts(xa_air_blk_params(blk), vren, None);
        let nis0 = xa_air_r2u_ren_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), vren, lset_n, hname, nxt_h, sfx, None);
        let nis = if (al_truthy(&(pin_p)) && (b == hbid) && (!ivb_nm.is_none())) {
            xa_air_r2u_pin_iv(nis0, 0, nis0.len(), concat(ivb_nm, sfx), vk, None)
        } else {
            nis0
        };
        let tm = xa_air_blk_term(blk);
        let ntm = (if tm.is_none() { None } else { (if (b == hbid) { {
            let tas = xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, lset_n, hname, nxt_h, sfx, None);
            xa_air_mk_term(
                "jump",
                vec![(if al_truthy(&(exit_on_true)) { nth(2, tas) } else { nth(1, tas) })],
                xa_air_term_src(tm),
                None
            )
        } } else { xa_air_mk_term(
            xa_air_term_op(tm),
            xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, lset_n, hname, nxt_h, sfx, None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        ) }) });
        let nat = if (b == hbid) {
            xa_air_r2u_strip_lh(xa_air_blk_attrs(blk), None)
        } else {
            xa_air_blk_attrs(blk)
        };
        xa_air_r2u_clone_copy(tail(lbids), hbid, blocks, hname, nxt_h, lset_n, sfx, vren, exit_on_true, ivb_nm, vk, pin_p, cons(xa_air_mk_blk(-1, bn, nps, nis, ntm, nat), acc))
    }
}

pub fn xa_air_r2u_clone_all(k: i64, trip: i64, lbids: Val, hbid: i64, blocks: Val, hname: Val, lset_n: Val, defkeys: Val, pfx: Val, exit_on_true: Val, ivb_nm: Val, start: i64, stp: i64, pin_p: Val, acc: Val) -> Val {
    if (k >= trip) {
        acc
    } else {
        let sfx = concat(pfx, number_to_string(k));
        let nxt = concat(hname, concat(pfx, number_to_string(al_wrap((k + 1)))));
        let vren = xa_air_r2u_build_vren(defkeys, sfx, HashMap::new());
        let cl = xa_air_r2u_clone_copy(lbids, hbid, blocks, hname, nxt, lset_n, sfx, vren, exit_on_true, ivb_nm, (start + (k * stp)), pin_p, None);
        xa_air_r2u_clone_all(al_wrap((k + 1)), trip, lbids, hbid, blocks, hname, lset_n, defkeys, pfx, exit_on_true, ivb_nm, start, stp, pin_p, xa_append_fast(acc, cl))
    }
}

// local
fn xa_air_r2_no_frefs_p(ks: Val, frefs: Val) -> Val {
    if ks.is_none() {
        true
    } else if frefs.contains_key(head(ks)) {
        None
    } else {
        xa_air_r2_no_frefs_p(tail(ks), frefs)
    }
}

pub fn xa_air_r2u_facts_clean_p(fn_: Val, blocks: Val, defset: Val) -> Val {
    xa_air_r2_no_frefs_p(map_keys(defset), xa_air_uiv_fact_refs(
        fn_,
        blocks,
        0,
        blocks.len(),
        xa_air_dbp_mark_pfacts(xa_air_fn_params(fn_), HashMap::new())
    ))
}

pub fn xa_air_r2u_try_header(fn_: Val, blocks: Val, hbid: i64, preds_m: Val, idom: Val, inst_tgts: Val, def_m: Val, vt: Val) -> Val {
    let nb = blocks.len();
    let hblk = al_vec_ref(blocks, hbid);
    let hname = xa_air_blk_name(hblk).to_string();
    let ps = preds_m.get(hbid);
    if ((!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(hblk), "loop-header"))))) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(hblk), "handler"))) ||
        inst_tgts.contains_key(hname) ||
        ps.is_none()) {
        None
    } else {
        let pp = xa_air_r2u_part_preds(ps, hbid, idom, nb, None, None);
        let exts = head(pp);
        let lats = tail(pp);
        if (exts.is_none() || pairp(tail(exts)) || lats.is_none()) {
            None
        } else {
            let pre_bid = head(exts);
            let pblk = al_vec_ref(blocks, pre_bid);
            let ptm = xa_air_blk_term(pblk);
            let lset_raw = xa_air_r2u_bfs(lats, hbid, preds_m, idom, nb, map_put(HashMap::new(), hbid, true));
            let htm = xa_air_blk_term(hblk);
            let htas = (if htm.is_none() { None } else { xa_air_term_args(htm) });
            let blkidx = xa_air_fn_blkidx(fn_);
            let hexit = if ((!lset_raw.is_none()) &&
                    (!htm.is_none()) &&
                    (xa_air_term_op(htm).to_string() == "br") &&
                    (xa_list_len(htas) >= 3) &&
                    al_eq(xa_air_v_op_tag(nth(1, htas)), sym("blk-ref")) &&
                    al_eq(xa_air_v_op_tag(nth(2, htas)), sym("blk-ref"))) {
                {
                    let tb = blkidx.get(xa_air_v_op_arg1(nth(1, htas)));
                    let fb = blkidx.get(xa_air_v_op_arg1(nth(2, htas)));
                    if ((!tb.is_none()) && (!lset_raw.contains_key(tb))) {
                        tb
                    } else if ((!fb.is_none()) && (!lset_raw.contains_key(fb))) {
                        fb
                    } else {
                        -1
                    }
                }
            } else {
                -1
            };
            let lset0 = if lset_raw.is_none() {
                None
            } else {
                xa_air_r2u_add_exits(blocks, 0, nb, hbid, hexit, preds_m, idom, lset_raw)
            };
            let he_blk = (if (hexit >= 0) { al_vec_ref(blocks, hexit) } else { None });
            let he_ok = (
                (!he_blk.is_none()) &&
                (
                    (xa_list_len(preds_m.get(hexit)) == 1) &&
                    (
                        (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(he_blk), "handler"))))) &&
                        (
                            (!inst_tgts.contains_key(xa_air_blk_name(he_blk).to_string())) &&
                            (lset0.is_none() || (!(al_truthy(&(xa_air_r2u_he_reenters_p(he_blk, lset0, blkidx))))))
                        )
                    )
                )
            );
            let esc_set = (if ((!lset0.is_none()) && al_truthy(&(he_ok))) { map_put(lset0, hexit, true) } else { lset0 });
            if (lset0.is_none() ||
                ptm.is_none() ||
                (!(xa_air_term_op(ptm).to_string() == "jump")) ||
                (!xa_air_term_attrs(htm).is_none())) {
                None
            } else {
                let lbids = map_keys(lset0);
                let ck = xa_air_r2u_check_body(lbids, hbid, blocks, preds_m, lset0, inst_tgts, 0, 0, HashMap::new());
                if ck.is_none() {
                    None
                } else {
                    let nins = nth(0, ck);
                    let ninner = nth(1, ck);
                    let defset = nth(2, ck);
                    let he_clone = if al_truthy(&(he_ok)) {
                        (!(al_truthy(&(xa_air_r2u_no_esc(blocks, hexit, al_wrap((hexit + 1)), HashMap::new(), defset)))))
                    } else {
                        None
                    };
                    let esc_set1 = (if al_truthy(&(he_clone)) { esc_set } else { lset0 });
                    let max_t = (if (ninner == 0) { 8 } else { (if (ninner <= 2) { 4 } else { 0 }) });
                    let sz_ok = if (max_t > 0) {
                        if (ninner == 0) {
                            ((xa_list_len(lbids) <= 12) && (nins <= 52))
                        } else {
                            ((xa_list_len(lbids) <= 22) && (nins <= 205))
                        }
                    } else {
                        None
                    };
                    if ((!al_truthy(&(sz_ok))) ||
                        (!(al_truthy(&(xa_air_r2u_no_esc(blocks, 0, nb, esc_set1, defset))))) ||
                        (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, defset)))))) {
                        None
                    } else {
                        xa_air_r2u_match_iv(fn_, blocks, hbid, pre_bid, lbids, lset0, defset, max_t, def_m, vt)
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r2u_lset_names(lbids: Val, blocks: Val, m: Val) -> Val {
    if lbids.is_none() {
        m
    } else {
        xa_air_r2u_lset_names(tail(lbids), blocks, map_put(m, (xa_air_blk_name(al_vec_ref(blocks, head(lbids)))).to_string(), true))
    }
}

// local
fn xa_air_r2u_pick_base(vkeys: Val, bkeys: Val, vt: Val, bi: Val, k: i64, trip: i64) -> Val {
    let pfx = concat("_u", concat(number_to_string(k), "_"));
    if al_truthy(&(xa_air_r2u_base_free_p(0, al_wrap((trip + 1)), pfx, vkeys, bkeys, vt, bi))) {
        pfx
    } else {
        xa_air_r2u_pick_base(vkeys, bkeys, vt, bi, al_wrap((k + 1)), trip)
    }
}

// local
fn xa_air_r2u_base_free_p(j: i64, lim: i64, pfx: Val, vkeys: Val, bkeys: Val, vt: Val, bi: Val) -> Val {
    if (j >= lim) {
        true
    } else {
        let sfx = concat(pfx, number_to_string(j));
        if (al_truthy(&(xa_air_r2_sfx_free_p(vkeys, sfx, vt))) &&
            al_truthy(&(xa_air_r2_sfx_free_p(bkeys, sfx, bi)))) {
            xa_air_r2u_base_free_p(al_wrap((j + 1)), lim, pfx, vkeys, bkeys, vt, bi)
        } else {
            None
        }
    }
}

pub fn xa_air_r2u_emit(fn_: Val, blocks: Val, hbid: i64, pre_bid: i64, lbids: Val, lset: Val, defset: Val, trip: i64, pos: i64, ic: Val, stp: i64, iv_bits: Val, exit_on_true: Val, hexit: i64, vt: Val) -> Val {
    let nb = blocks.len();
    let bi = xa_air_fn_blkidx(fn_);
    let hblk = al_vec_ref(blocks, hbid);
    let hname = xa_air_blk_name(hblk).to_string();
    let pblk = al_vec_ref(blocks, pre_bid);
    let ptm = xa_air_blk_term(pblk);
    let lset_n = xa_air_r2u_lset_names(lbids, blocks, HashMap::new());
    let he_blk = (if ((hexit >= 0) && (!lset.contains_key(hexit))) { al_vec_ref(blocks, hexit) } else { None });
    let he_clone_p = (
        (!he_blk.is_none()) &&
        (!(al_truthy(&(xa_air_r2u_no_esc(blocks, hexit, al_wrap((hexit + 1)), HashMap::new(), defset)))))
    );
    let defkeys = map_keys(defset);
    let pfx = xa_air_r2u_pick_base(defkeys, map_keys(lset_n), vt, bi, hbid, trip);
    let tsfx = concat(pfx, number_to_string(trip));
    let h0_nm = concat(hname, concat(pfx, "0"));
    let ht_nm = concat(hname, tsfx);
    let pin_p = (!head(ic).is_none());
    let clones = xa_air_r2u_clone_all(0, trip, lbids, hbid, blocks, hname, lset_n, defkeys, pfx, exit_on_true, iv_bits, tail(ic), stp, pin_p, None);
    let vren_t = xa_air_r2u_build_vren(defkeys, tsfx, HashMap::new());
    let ht_tas = xa_air_r2u_ren_ops(xa_air_term_args(xa_air_blk_term(hblk)), vren_t, lset_n, hname, ht_nm, tsfx, None);
    let ht_ntm = xa_air_mk_term(
        "jump",
        vec![(if al_truthy(&(exit_on_true)) { nth(1, ht_tas) } else { nth(2, ht_tas) })],
        xa_air_term_src(xa_air_blk_term(hblk)),
        None
    );
    let ht_blk = xa_air_mk_blk(
        -1,
        ht_nm,
        xa_air_r2u_ren_dsts(xa_air_blk_params(hblk), vren_t, None),
        xa_air_r2u_ren_insts(xa_air_blk_insts(hblk), 0, xa_air_blk_insts(hblk).len(), vren_t, lset_n, hname, ht_nm, tsfx, None),
        ht_ntm,
        xa_air_r2u_strip_lh(xa_air_blk_attrs(hblk), None)
    );
    let he_cl = if (!al_truthy(&(he_clone_p))) {
        None
    } else {
        {
            let he_is = xa_air_r2u_ren_he_insts(xa_air_blk_insts(he_blk), 0, xa_air_blk_insts(he_blk).len(), vren_t, None);
            let he_tm = xa_air_blk_term(he_blk);
            let he_ntm = if he_tm.is_none() {
                None
            } else {
                xa_air_mk_term(
                    xa_air_term_op(he_tm),
                    xa_air_r2u_ren_ops(xa_air_term_args(he_tm), vren_t, HashMap::new(), "", "", "", None),
                    xa_air_term_src(he_tm),
                    xa_air_term_attrs(he_tm)
                )
            };
            vec![
                xa_air_mk_blk(
                    -1,
                    xa_air_blk_name(he_blk),
                    xa_air_blk_params(he_blk),
                    he_is,
                    he_ntm,
                    xa_air_blk_attrs(he_blk)
                )
            ]
        }
    };
    let need_hc = al_eq(head(ic), sym("range"));
    let hc_nm = if al_truthy(&(need_hc)) {
        xa_air_opt_loop_fresh_blk("_r2u_c", "", hbid, vt, HashMap::new())
    } else {
        None
    };
    let pinsts = if al_truthy(&(need_hc)) {
        {
            let kv = (tail(ic) >> 3);
            xa_air_list_to_vec(
                xa_append_fast(
                    reverse(xa_air_opt_gvn_prefix(xa_air_blk_insts(pblk), 0, xa_air_blk_insts(pblk).len(), None)),
                    vec![
                        xa_air_mk_inst(
                            vec![vec![hc_nm, "val"]],
                            "h.const",
                            vec![vec![sym("imm-i"), kv]],
                            vec!["fix", vec!["range", kv, kv]],
                            None,
                            None
                        )
                    ]
                )
            )
        }
    } else {
        xa_air_blk_insts(pblk)
    };
    let p_bref = head(xa_air_term_args(ptm));
    let p_args = if al_truthy(&(need_hc)) {
        xa_air_uiv_set_nth(nth(2, p_bref), pos, vec![sym("var"), hc_nm], None)
    } else {
        nth(2, p_bref)
    };
    let npblk = xa_air_mk_blk(
        pre_bid,
        xa_air_blk_name(pblk),
        xa_air_blk_params(pblk),
        pinsts,
        xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), h0_nm, p_args]],
            xa_air_term_src(ptm),
            xa_air_term_attrs(ptm)
        ),
        xa_air_blk_attrs(pblk)
    );
    let drop_m = (if al_truthy(&(he_clone_p)) { map_put(lset, hexit, true) } else { lset });
    let blks1 = xa_air_r2u_keep_blks(blocks, 0, nb, pre_bid, npblk, drop_m, None);
    let blks2 = xa_air_opt_l_append_blks(blks1, 0, blks1.len(), xa_append_fast(clones, cons(ht_blk, he_cl)), None);
    xa_air_opt_l_fn_core(xa_air_opt_l_alg_fold_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, blks2))))
}

// local
fn xa_air_r2u_keep_blks(blocks: Vec<Val>, b: i64, nb: i64, pre_bid: i64, npblk: Val, drop_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        if (b == pre_bid) {
            xa_air_r2u_keep_blks(blocks, al_wrap((b + 1)), nb, pre_bid, npblk, drop_m, cons(npblk, acc))
        } else if drop_m.contains_key(b) {
            xa_air_r2u_keep_blks(blocks, al_wrap((b + 1)), nb, pre_bid, npblk, drop_m, acc)
        } else {
            xa_air_r2u_keep_blks(blocks, al_wrap((b + 1)), nb, pre_bid, npblk, drop_m, cons(al_vec_ref(blocks, b), acc))
        }
    }
}

/// Constant-offset `v.load`/`v.store` & `l.load`/`l.store` forwarding + self-store DSE.
/// Caps store->load forwarding distance at `<= 160` insts on large blocks (`> 64` insts) to avoid extending live ranges across hundreds of FP ops and causing XMM stack spills.
// local
fn xa_air_r2m_fwd_insts(insts: Vec<Val>, i: i64, n: i64, vt: Val, ents: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), sub_m, chg]
    } else {
        let ins0 = al_vec_ref(insts, i);
        let ins = if (sub_m.len() == 0) {
            ins0
        } else {
            xa_air_mk_inst(
                xa_air_inst_dsts(ins0),
                xa_air_inst_op(ins0),
                xa_air_opt_subst_ops(xa_air_inst_args(ins0), sub_m, None),
                xa_air_inst_facts(ins0),
                xa_air_inst_src(ins0),
                xa_air_inst_attrs(ins0)
            )
        };
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        if (((op == "l.load") || (op == "v.load")) &&
            (xa_list_len(as_) == 3) &&
            pairp(ds) &&
            tail(ds).is_none() &&
            xa_air_inst_attrs(ins).is_none() &&
            xa_air_inst_facts(ins).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))) &&
            (xa_air_v_op_arg1(nth(2, as_)) >= 0)) {
            let ty0 = xa_air_v_op_arg1(nth(0, as_));
            let tk = xa_air_r2m_ty_key(ty0);
            let sz = xa_air_r2m_ty_sz(ty0);
            let base = xa_air_v_op_arg1(nth(1, as_));
            let d = xa_air_v_op_arg1(nth(2, as_));
            let hit = (if (sz > 0) { xa_air_r2m_find(ents, base, tk, d) } else { None });
            let dist_ok = if (!hit.is_none()) {
                if (n <= 64) {
                    true
                } else {
                    {
                        let hp = nth(6, hit);
                        (numberp(hp) && (al_wrap((i - hp)) <= 160))
                    }
                }
            } else {
                None
            };
            let hit_ok = if al_truthy(&(dist_ok)) {
                if al_eq(nth(5, hit), sym("ld")) {
                    true
                } else {
                    if ((sz == 8) || (sz == 16)) {
                        xa_air_type_eq_p(xa_air_v_op_type(nth(4, hit), vt), xa_air_v_dst_type(head(ds)))
                    } else {
                        None
                    }
                }
            } else {
                None
            };
            if al_truthy(&(hit_ok)) {
                xa_air_r2m_fwd_insts(insts, al_wrap((i + 1)), n, vt, ents, map_put(sub_m, xa_air_v_dst_name(head(ds)), nth(4, hit)), acc, true)
            } else {
                let e1 = if ((n <= 40) && (sz > 0)) {
                    cons(vec![base, tk, d, sz, vec![sym("var"), xa_air_v_dst_name(head(ds))], sym("ld"), i], ents)
                } else {
                    ents
                };
                xa_air_r2m_fwd_insts(insts, al_wrap((i + 1)), n, vt, e1, sub_m, cons(ins, acc), chg)
            }
        } else if (((op == "l.store") || (op == "v.store")) &&
            (xa_list_len(as_) == 4) &&
            xa_air_inst_attrs(ins).is_none() &&
            xa_air_inst_facts(ins).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))) &&
            (xa_air_v_op_arg1(nth(2, as_)) >= 0)) {
            let ty0 = xa_air_v_op_arg1(nth(0, as_));
            let tk = xa_air_r2m_ty_key(ty0);
            let sz = xa_air_r2m_ty_sz(ty0);
            let base = xa_air_v_op_arg1(nth(1, as_));
            let d = xa_air_v_op_arg1(nth(2, as_));
            let val = nth(3, as_);
            let cur = (if (sz > 0) { xa_air_r2m_find(ents, base, tk, d) } else { None });
            if (sz <= 0) {
                xa_air_r2m_fwd_insts(insts, al_wrap((i + 1)), n, vt, None, sub_m, cons(ins, acc), chg)
            } else if ((!cur.is_none()) && al_eq(nth(5, cur), sym("st")) && (nth(4, cur) == val)) {
                xa_air_r2m_fwd_insts(insts, al_wrap((i + 1)), n, vt, ents, sub_m, acc, true)
            } else {
                let e1 = if al_eq(xa_air_v_op_tag(val), sym("var")) {
                    cons(vec![base, tk, d, sz, val, sym("st"), i], xa_air_r2m_kill(ents, base, d, sz, None))
                } else {
                    xa_air_r2m_kill(ents, base, d, sz, None)
                };
                xa_air_r2m_fwd_insts(insts, al_wrap((i + 1)), n, vt, e1, sub_m, cons(ins, acc), chg)
            }
        } else if ((op == "l.loadx") ||
            (op == "l.val.bits") ||
            (op == "l.fix.word") ||
            (op == "l.bitcast") ||
            (op == "l.fadd") ||
            (op == "l.fsub") ||
            (op == "l.fmul") ||
            (op == "l.fdiv") ||
            (op == "l.fsqrt") ||
            (op == "l.ffloor") ||
            (op == "l.fceil") ||
            (op == "l.ftrunc") ||
            (op == "v.add") ||
            (op == "v.sub") ||
            (op == "v.mul") ||
            (op == "v.div") ||
            (op == "v.sqrt") ||
            (op == "v.broadcast") ||
            (op == "v.pack") ||
            (op == "v.packh") ||
            (op == "v.extract") ||
            (op == "l.add") ||
            (op == "l.sub") ||
            (op == "l.mul") ||
            (op == "l.sar") ||
            (op == "l.shl") ||
            (op == "l.sext") ||
            (op == "l.zext") ||
            (op == "l.trunc") ||
            (op == "l.and") ||
            (op == "l.or") ||
            (op == "l.xor") ||
            (op == "l.eq") ||
            (op == "l.ne") ||
            (op == "l.lt") ||
            (op == "l.le") ||
            (op == "l.gt") ||
            (op == "l.ge") ||
            (op == "l.ult") ||
            (op == "l.ule") ||
            (op == "l.select") ||
            (op == "h.const")) {
            xa_air_r2m_fwd_insts(insts, al_wrap((i + 1)), n, vt, ents, sub_m, cons(ins, acc), chg)
        } else {
            xa_air_r2m_fwd_insts(insts, al_wrap((i + 1)), n, vt, None, sub_m, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r2m_dse_insts(insts: Vec<Val>, i: i64, live_st: Val, acc: Val, chg: Val) -> Val {
    if (i < 0) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(acc) } else { insts }), chg)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if (((op == "l.store") || (op == "v.store")) &&
            (xa_list_len(as_) == 4) &&
            xa_air_inst_attrs(ins).is_none() &&
            xa_air_inst_facts(ins).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))) &&
            (xa_air_v_op_arg1(nth(2, as_)) >= 0)) {
            let ty0 = xa_air_v_op_arg1(nth(0, as_));
            let tk = xa_air_r2m_ty_key(ty0);
            let sz = xa_air_r2m_ty_sz(ty0);
            let base = xa_air_v_op_arg1(nth(1, as_));
            let d = xa_air_v_op_arg1(nth(2, as_));
            if (sz <= 0) {
                xa_air_r2m_dse_insts(insts, al_wrap((i - 1)), None, cons(ins, acc), chg)
            } else if (!((xa_air_r2m_find(live_st, base, tk, d)).is_none())) {
                xa_air_r2m_dse_insts(insts, al_wrap((i - 1)), live_st, acc, true)
            } else {
                xa_air_r2m_dse_insts(insts, al_wrap((i - 1)), cons(vec![base, tk, d, sz, true], xa_air_r2m_kill(live_st, base, d, sz, None)), cons(ins, acc), chg)
            }
        } else if (((op == "l.load") || (op == "v.load")) &&
            (xa_list_len(as_) == 3) &&
            xa_air_inst_attrs(ins).is_none() &&
            xa_air_inst_facts(ins).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))))) {
            let sz = xa_air_r2m_ty_sz(xa_air_v_op_arg1(nth(0, as_)));
            let base = xa_air_v_op_arg1(nth(1, as_));
            let d = xa_air_v_op_arg1(nth(2, as_));
            xa_air_r2m_dse_insts(insts, al_wrap((i - 1)), (if (sz > 0) { xa_air_r2m_kill(live_st, base, d, sz, None) } else { None }), cons(ins, acc), chg)
        } else if ((op == "l.val.bits") ||
            (op == "l.fix.word") ||
            (op == "l.bitcast") ||
            (op == "l.fadd") ||
            (op == "l.fsub") ||
            (op == "l.fmul") ||
            (op == "l.fdiv") ||
            (op == "l.fsqrt") ||
            (op == "l.ffloor") ||
            (op == "l.fceil") ||
            (op == "l.ftrunc") ||
            (op == "v.add") ||
            (op == "v.sub") ||
            (op == "v.mul") ||
            (op == "v.div") ||
            (op == "v.sqrt") ||
            (op == "v.broadcast") ||
            (op == "v.pack") ||
            (op == "v.packh") ||
            (op == "v.extract") ||
            (op == "l.add") ||
            (op == "l.sub") ||
            (op == "l.mul") ||
            (op == "l.sar") ||
            (op == "l.shl") ||
            (op == "l.sext") ||
            (op == "l.zext") ||
            (op == "l.trunc") ||
            (op == "l.and") ||
            (op == "l.or") ||
            (op == "l.xor") ||
            (op == "l.eq") ||
            (op == "l.ne") ||
            (op == "l.lt") ||
            (op == "l.le") ||
            (op == "l.gt") ||
            (op == "l.ge") ||
            (op == "l.ult") ||
            (op == "l.ule") ||
            (op == "l.select") ||
            (op == "h.const")) {
            xa_air_r2m_dse_insts(insts, al_wrap((i - 1)), live_st, cons(ins, acc), chg)
        } else {
            xa_air_r2m_dse_insts(insts, al_wrap((i - 1)), None, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r2m_blks(blocks: Vec<Val>, b: i64, nb: i64, vt: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![xa_air_list_to_vec(reverse(acc)), sub_m, chg]
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let fr = xa_air_r2m_fwd_insts(iv, 0, iv.len(), vt, None, HashMap::new(), None, None);
        let dr = xa_air_r2m_dse_insts(nth(0, fr), al_wrap(((nth(0, fr)).len() - 1)), None, None, None);
        let bchg = al_or(nth(2, fr), || tail(dr));
        let nblk = if al_truthy(&(bchg)) {
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(dr),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        let sm1 = if ((nth(1, fr)).len() == 0) {
            sub_m
        } else {
            xa_air_r2m_merge_map(map_keys(nth(1, fr)), nth(1, fr), sub_m)
        };
        xa_air_r2m_blks(blocks, al_wrap((b + 1)), nb, vt, sm1, cons(nblk, acc), (if al_truthy(&(chg)) { chg } else { bchg }))
    }
}

pub fn xa_air_r2m_merge_map(ks: Val, src: Val, dst: Val) -> Val {
    if ks.is_none() {
        dst
    } else {
        xa_air_r2m_merge_map(tail(ks), src, map_put(dst, head(ks), src.get(head(ks))))
    }
}

pub fn xa_air_opt_r2_memfwd_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let vt = xa_air_fn_valtbl(fn_);
        let r = xa_air_r2m_blks(blocks, 0, nb, vt, HashMap::new(), None, None);
        if (!(al_truthy(&(nth(2, r))))) {
            fn_
        } else {
            let blks1 = nth(0, r);
            let sm0 = nth(1, r);
            let n0 = sm0.len();
            let sm = if (n0 == 0) {
                sm0
            } else {
                xa_air_r2m_flatten(map_keys(sm0), sm0, al_wrap((n0 + 2)), HashMap::new())
            };
            if (sm.is_none() ||
                ((sm.len() > 0) && (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, sm))))))) {
                fn_
            } else {
                let blks2 = (if (sm.len() == 0) { blks1 } else { xa_air_opt_apply_subst_blks(blks1, 0, nb, sm, None) });
                xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, blks2))
            }
        }
    }
}

pub fn xa_air_r2j_bind_params(ps: Val, args: Val, sm: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        sm
    } else {
        xa_air_r2j_bind_params(tail(ps), tail(args), map_put(sm, xa_air_v_param_name(head(ps)), head(args)))
    }
}

/// Preserve `handler`, `loop-header`, `lv-avx2`, `lv-wdisp`, `pwf-cold`, `cold` (unless `cur-cold`), and `lv-wfh`
/// whenever the function has any `lv-wdisp` ACR-revocable dispatch block; allow benign unrolled metadata attrs.
// local
fn xa_air_r2j_attrs_ok_p(tat: Val, cur_cold: Val, has_wdisp: Val) -> Val {
    if tat.is_none() {
        true
    } else if al_truthy(&({
        let s = (if pairp(head(tat)) { head(head(tat)) } else { head(tat) }).to_string();
        if (s == "r3wg-done") {
            true
        } else {
            if (s == "lv-bce-fh") {
                true
            } else {
                al_or(
                    (if al_truthy(&(cur_cold)) { (s == "cold") } else { None }),
                    || ((!al_truthy(&(has_wdisp))) && (s == "lv-wfh"))
                )
            }
        }
    })) {
        xa_air_r2j_attrs_ok_p(tail(tat), cur_cold, has_wdisp)
    } else {
        None
    }
}

// local
fn xa_air_r2j_has_wdisp_p(blocks: Vec<Val>, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "lv-wdisp"))) {
        true
    } else {
        xa_air_r2j_has_wdisp_p(blocks, al_wrap((b + 1)), nb)
    }
}

/// Find a single-pred jump target `tid` safe to merge into `b`, preserving target block attributes (`lv-avx2`, `cold`, etc.).
// local
fn xa_air_r2j_find(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, pred_cnt: Val, inst_tgts: Val, frefs: Val, max_bi: i64, has_wdisp: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        if (tm.is_none() ||
            (!(xa_air_term_op(tm).to_string() == "jump")) ||
            (!xa_air_term_attrs(tm).is_none())) {
            xa_air_r2j_find(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, inst_tgts, frefs, max_bi, has_wdisp)
        } else {
            let tas = xa_air_term_args(tm);
            let bref = if (pairp(tas) && tail(tas).is_none() && al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref"))) {
                head(tas)
            } else {
                None
            };
            let tnm = (if bref.is_none() { None } else { xa_air_v_op_arg1(bref).to_string() });
            let tid = (if tnm.is_none() { None } else { blkidx.get(tnm) });
            if (tid.is_none() ||
                (tid == 0) ||
                (tid == b) ||
                (!(pred_cnt.get(tid) == 1)) ||
                inst_tgts.contains_key(tnm)) {
                xa_air_r2j_find(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, inst_tgts, frefs, max_bi, has_wdisp)
            } else {
                let tblk = al_vec_ref(blocks, tid);
                let tat = xa_air_blk_attrs(tblk);
                let tps = xa_air_blk_params(tblk);
                if ((!(al_truthy(&(xa_air_r2j_attrs_ok_p(tat, xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"), has_wdisp))))) ||
                    al_truthy(&(xa_air_opt_l_sc_starts_pinned_p(xa_air_blk_insts(tblk)))) ||
                    ((max_bi >= 0) && (xa_air_blk_insts(tblk).len() > max_bi)) ||
                    (!(xa_list_len(tps) == xa_list_len(nth(2, bref)))) ||
                    (!(al_truthy(&(xa_air_r2_no_frefs_p(map_keys(xa_air_opt_loop_dset(tps, HashMap::new())), frefs)))))) {
                    xa_air_r2j_find(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, inst_tgts, frefs, max_bi, has_wdisp)
                } else {
                    vec![b, tid, nth(2, bref)]
                }
            }
        }
    }
}

// local
fn xa_air_r2j_apply(fn_: Val, blocks: Vec<Val>, nb: i64, hit: Val) -> Val {
    let aid = nth(0, hit);
    let bid = nth(1, hit);
    let eargs = nth(2, hit);
    let ablk = al_vec_ref(blocks, aid);
    let bblk = al_vec_ref(blocks, bid);
    let sm = xa_air_r2j_bind_params(xa_air_blk_params(bblk), eargs, HashMap::new());
    let ai = xa_air_blk_insts(ablk);
    let bi = xa_air_blk_insts(bblk);
    let comb = xa_air_list_to_vec(
        xa_append_fast(
            reverse(xa_air_opt_gvn_prefix(ai, 0, ai.len(), None)),
            reverse(xa_air_opt_gvn_prefix(bi, 0, bi.len(), None))
        )
    );
    let nablk = xa_air_mk_blk(
        aid,
        xa_air_blk_name(ablk),
        xa_air_blk_params(ablk),
        comb,
        xa_air_blk_term(bblk),
        xa_air_blk_attrs(ablk)
    );
    let blks1 = xa_air_r2u_keep_blks(blocks, 0, nb, aid, nablk, map_put(HashMap::new(), bid, true), None);
    let blks2 = if (sm.len() == 0) {
        blks1
    } else {
        xa_air_opt_apply_subst_blks(blks1, 0, blks1.len(), sm, None)
    };
    xa_air_opt_rebuild_fn(fn_, blks2)
}

pub fn xa_air_r2j_loop_ex(fn_: Val, rem: i64, max_bi: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        if (nb < 2) {
            fn_
        } else {
            let blkidx = xa_air_fn_blkidx(fn_);
            let pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, HashMap::new());
            let inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
            let frefs = xa_air_uiv_fact_refs(
                fn_,
                blocks,
                0,
                nb,
                xa_air_dbp_mark_pfacts(xa_air_fn_params(fn_), HashMap::new())
            );
            let has_wdisp = xa_air_r2j_has_wdisp_p(blocks, 0, nb);
            let hit = xa_air_r2j_find(blocks, 0, nb, blkidx, pred_cnt, inst_tgts, frefs, max_bi, has_wdisp);
            if hit.is_none() {
                fn_
            } else {
                xa_air_r2j_loop_ex(xa_air_r2j_apply(fn_, blocks, nb, hit), al_wrap((rem - 1)), max_bi)
            }
        }
    }
}

pub fn xa_air_r2j_loop(fn_: Val, rem: i64) -> Val {
    xa_air_r2j_loop_ex(fn_, rem, -1)
}

/// Recognize a self-recursive call/alloc-free leaf base case at entry (stores allowed; cloned faithfully):
///   entry -> [optional cold-trap-guarded fallthrough b1] -> br (l.eq (l.val.bits p_k) (i C)) base_blk rec_blk
/// where `base_blk` is call/alloc-free (<= 6 insts) ending in `(ret rv)`.
// local
fn xa_air_r2rl_pure_insts_p(insts: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else {
        let op = (xa_air_inst_op(al_vec_ref(insts, i))).to_string();
        if (al_truthy(&(xa_air_v_any_call_op_p(op))) ||
            (op == "h.refine") ||
            (op == "l.alloc") ||
            (op == "l.alloc.clo") ||
            (op == "h.arena.enter") ||
            (op == "h.arena.exit") ||
            (op == "h.catch.enter") ||
            (op == "h.catch.exit")) {
            None
        } else {
            xa_air_r2rl_pure_insts_p(insts, al_wrap((i + 1)), n)
        }
    }
}

pub fn xa_air_r2rl_cold_trap_p(blk: Val) -> Val {
    let tm = xa_air_blk_term(blk);
    (
        (!tm.is_none()) &&
        (
            (
                (xa_air_term_op(tm).to_string() == "trap") ||
                (xa_air_term_op(tm).to_string() == "unreachable")
            ) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))))
        )
    )
}

// local
fn xa_air_r2rl_blk_plain_p(blk: Val, inst_tgts: Val) -> Val {
    let at = xa_air_blk_attrs(blk);
    (
        (!(al_truthy(&(xa_air_v_has_attr_p(at, "handler"))))) &&
        (
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "loop-header"))))) &&
            (!inst_tgts.contains_key(xa_air_blk_name(blk).to_string()))
        )
    )
}

// local
fn xa_air_r2rl_match_base(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let blkidx = xa_air_fn_blkidx(fn_);
    if ((nb < 4) ||
        (!(xa_list_len(xa_air_fn_rets(fn_)) == 1)) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "opt-size"))) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "wproof-body")))) {
        None
    } else {
        let inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
        let b0 = blocks[0];
        let tm0 = xa_air_blk_term(b0);
        let i0 = xa_air_blk_insts(b0);
        if (tm0.is_none() ||
            (!(xa_air_term_op(tm0).to_string() == "br")) ||
            (!xa_air_term_attrs(tm0).is_none()) ||
            (!(al_truthy(&(xa_air_r2rl_blk_plain_p(b0, inst_tgts))))) ||
            (!(al_truthy(&(xa_air_r2rl_pure_insts_p(i0, 0, i0.len()))))) ||
            (i0.len() > 8)) {
            None
        } else {
            let tas0 = xa_air_term_args(tm0);
            let t0 = if ((xa_list_len(tas0) >= 3) && al_eq(xa_air_v_op_tag(nth(1, tas0)), sym("blk-ref"))) {
                blkidx.get(xa_air_v_op_arg1(nth(1, tas0)))
            } else {
                None
            };
            let f0 = if ((xa_list_len(tas0) >= 3) && al_eq(xa_air_v_op_tag(nth(2, tas0)), sym("blk-ref"))) {
                blkidx.get(xa_air_v_op_arg1(nth(2, tas0)))
            } else {
                None
            };
            let step1 = (if ((!t0.is_none()) &&
                (!f0.is_none()) &&
                al_truthy(&(xa_air_r2rl_cold_trap_p(al_vec_ref(blocks, f0)))) &&
                (nth(2, nth(1, tas0))).is_none() &&
                (nth(2, nth(2, tas0))).is_none()) { vec![t0, f0, true] } else { (if ((!t0.is_none()) &&
                (!f0.is_none()) &&
                al_truthy(&(xa_air_r2rl_cold_trap_p(al_vec_ref(blocks, t0)))) &&
                (nth(2, nth(1, tas0))).is_none() &&
                (nth(2, nth(2, tas0))).is_none()) { vec![f0, t0, None] } else { None }) });
            let chk_bid = (if step1.is_none() { 0 } else { nth(0, step1) });
            let trap_bid = (if step1.is_none() { -1 } else { nth(1, step1) });
            let bchk = al_vec_ref(blocks, chk_bid);
            let ichk = xa_air_blk_insts(bchk);
            let tmc = xa_air_blk_term(bchk);
            if (tmc.is_none() ||
                (!(xa_air_term_op(tmc).to_string() == "br")) ||
                (!xa_air_term_attrs(tmc).is_none()) ||
                (!(al_truthy(&(xa_air_r2rl_blk_plain_p(bchk, inst_tgts))))) ||
                ((trap_bid >= 0) &&
                    inst_tgts.contains_key((xa_air_blk_name(al_vec_ref(blocks, trap_bid))).to_string())) ||
                (!(al_truthy(&(xa_air_r2rl_pure_insts_p(ichk, 0, ichk.len()))))) ||
                (ichk.len() > 8)) {
                None
            } else {
                let tasc = xa_air_term_args(tmc);
                let nc = ichk.len();
                let cins = (if (nc >= 1) { al_vec_ref(ichk, al_wrap((nc - 1))) } else { None });
                let cop = (if cins.is_none() { "" } else { xa_air_inst_op(cins).to_string() });
                let cas = (if cins.is_none() { None } else { xa_air_inst_args(cins) });
                let cond_ok = (
                    (!cins.is_none()) &&
                    (
                        ((cop == "l.eq") || (cop == "l.ne")) &&
                        (
                            (xa_list_len(cas) == 2) &&
                            (
                                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
                                    (
                                        al_eq(xa_air_v_op_tag(nth(0, tasc)), sym("var")) &&
                                        (xa_air_v_op_arg1(nth(0, tasc)) == xa_air_v_dst_name(head(xa_air_inst_dsts(cins))))
                                    )
                                )
                            )
                        )
                    )
                );
                let base_ref = if (!al_truthy(&(cond_ok))) {
                    None
                } else {
                    (if (cop == "l.eq") { nth(1, tasc) } else { nth(2, tasc) })
                };
                let base_id = if ((!base_ref.is_none()) &&
                        al_eq(xa_air_v_op_tag(base_ref), sym("blk-ref")) &&
                        (nth(2, base_ref)).is_none()) {
                    blkidx.get(xa_air_v_op_arg1(base_ref))
                } else {
                    None
                };
                let bbase = (if base_id.is_none() { None } else { al_vec_ref(blocks, base_id) });
                let tmb = (if bbase.is_none() { None } else { xa_air_blk_term(bbase) });
                let rv = if ((!tmb.is_none()) &&
                        (xa_air_term_op(tmb).to_string() == "ret") &&
                        xa_air_term_attrs(tmb).is_none() &&
                        al_truthy(&(xa_air_r2rl_blk_plain_p(bbase, inst_tgts))) &&
                        (xa_list_len(xa_air_term_args(tmb)) == 1) &&
                        al_truthy(&(xa_air_r2rl_pure_insts_p(xa_air_blk_insts(bbase), 0, xa_air_blk_insts(bbase).len()))) &&
                        (xa_air_blk_insts(bbase).len() <= 6)) {
                    head(xa_air_term_args(tmb))
                } else {
                    None
                };
                let vb_p = (
                    (!rv.is_none()) &&
                    (!(al_truthy(&(xa_air_r2rl_is_param_p(xa_air_v_op_arg1(nth(0, cas)), xa_air_blk_params(b0))))))
                );
                let pidx = if rv.is_none() {
                    -1
                } else {
                    xa_air_r2rl_param_of(xa_air_v_op_arg1(nth(0, cas)), xa_air_blk_params(b0), i0, ichk, 0)
                };
                if (pidx < 0) {
                    None
                } else {
                    vec![
                        pidx,
                        xa_air_v_op_arg1(nth(1, cas)),
                        chk_bid,
                        trap_bid,
                        base_id,
                        rv,
                        (if step1.is_none() { None } else { nth(2, step1) }),
                        vb_p
                    ]
                }
            }
        }
    }
}

// local
fn xa_air_r2rl_is_param_p(vnm: Val, ps: Val) -> Val {
    if ps.is_none() {
        None
    } else if (xa_air_v_param_name(head(ps)) == vnm) {
        true
    } else {
        xa_air_r2rl_is_param_p(vnm, tail(ps))
    }
}

pub fn xa_air_r2rl_param_of(vnm: Val, ps: Val, i0: Val, ichk: Val, i: i64) -> i64 {
    if ps.is_none() {
        -1
    } else {
        let pn = xa_air_v_param_name(head(ps));
        if ((pn == vnm) ||
            (xa_air_uiv_find_vbits(i0, 0, i0.len(), pn) == vnm) ||
            (xa_air_uiv_find_vbits(ichk, 0, ichk.len(), pn) == vnm)) {
            i
        } else {
            xa_air_r2rl_param_of(vnm, tail(ps), i0, ichk, al_wrap((i + 1)))
        }
    }
}

pub fn xa_air_r2rl_no_reg_p(iv: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else {
        let op = (xa_air_inst_op(al_vec_ref(iv, i))).to_string();
        if (((op.len() >= 8) && al_truthy(&(string_eq_at(op, 0, "h.catch.")))) ||
            ((op.len() >= 8) && al_truthy(&(string_eq_at(op, 0, "h.arena."))))) {
            None
        } else {
            xa_air_r2rl_no_reg_p(iv, al_wrap((i + 1)), n)
        }
    }
}

// local
fn xa_air_r2rl_find_inst(insts: Vec<Val>, i: i64, n: i64, fname: Val, np: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if (((op == "call") || (op == "call.u")) &&
            pairp(ds) &&
            tail(ds).is_none() &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
            (xa_air_v_op_arg1(head(as_)).to_string() == fname) &&
            (xa_list_len(tail(as_)) == np)) {
            vec![i, ins]
        } else {
            xa_air_r2rl_find_inst(insts, al_wrap((i + 1)), n, fname, np)
        }
    }
}

// local
fn xa_air_r2rl_find_site(blocks: Vec<Val>, b: i64, lim: i64, fname: Val, np: i64, skip_m: Val, inst_tgts: Val) -> Val {
    if (b >= lim) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        if (skip_m.contains_key(b) ||
            al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) ||
            inst_tgts.contains_key(xa_air_blk_name(blk).to_string()) ||
            (!(al_truthy(&(xa_air_r2rl_no_reg_p(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len())))))) {
            xa_air_r2rl_find_site(blocks, al_wrap((b + 1)), lim, fname, np, skip_m, inst_tgts)
        } else {
            let iv = xa_air_blk_insts(blk);
            let hit = xa_air_r2rl_find_inst(iv, 0, iv.len(), fname, np);
            if hit.is_none() {
                xa_air_r2rl_find_site(blocks, al_wrap((b + 1)), lim, fname, np, skip_m, inst_tgts)
            } else {
                cons(b, hit)
            }
        }
    }
}

/// Inline the matched leaf base case at self-call site `(bid idx call-ins)` in `fn`.
// local
fn xa_air_r2rl_apply(fn_: Val, spec: Val, site: Val, seq: i64) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let vt = xa_air_fn_valtbl(fn_);
    let bi = xa_air_fn_blkidx(fn_);
    let pidx = nth(0, spec);
    let kval = nth(1, spec);
    let chk_bid = nth(2, spec);
    let trap_bid = nth(3, spec);
    let base_id = nth(4, spec);
    let rv = nth(5, spec);
    let t_is_chk = nth(6, spec);
    let vb_p = nth(7, spec);
    let bid = nth(0, site);
    let idx = nth(1, site);
    let cins = nth(2, site);
    let cdst = head(xa_air_inst_dsts(cins));
    let rty = xa_air_v_dst_type(cdst);
    let cargs = tail(xa_air_inst_args(cins));
    let blk = al_vec_ref(blocks, bid);
    let iv = xa_air_blk_insts(blk);
    let ni = iv.len();
    let b0 = blocks[0];
    let bchk = al_vec_ref(blocks, chk_bid);
    let bbase = al_vec_ref(blocks, base_id);
    let ps0 = xa_air_blk_params(b0);
    let pmap = xa_air_r2j_bind_params(ps0, cargs, HashMap::new());
    let dset0 = xa_air_opt_loop_dset_insts(xa_air_blk_insts(b0), 0, xa_air_blk_insts(b0).len(), HashMap::new());
    let dset1 = if (chk_bid == 0) {
        dset0
    } else {
        xa_air_opt_loop_dset_insts(xa_air_blk_insts(bchk), 0, xa_air_blk_insts(bchk).len(), dset0)
    };
    let dset2 = xa_air_opt_loop_dset_insts(xa_air_blk_insts(bbase), 0, xa_air_blk_insts(bbase).len(), dset1);
    let dset3 = if (trap_bid < 0) {
        dset2
    } else {
        xa_air_opt_loop_dset_insts(
            xa_air_blk_insts(al_vec_ref(blocks, trap_bid)),
            0,
            (xa_air_blk_insts(al_vec_ref(blocks, trap_bid))).len(),
            dset2
        )
    };
    let rv_sub = if (al_eq(xa_air_v_op_tag(rv), sym("var")) && pmap.contains_key(xa_air_v_op_arg1(rv))) {
        pmap.get(xa_air_v_op_arg1(rv))
    } else {
        rv
    };
    let c_fs = xa_air_inst_facts(cins);
    if ((!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, dset3))))) ||
        (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, pmap))))) ||
        ((!c_fs.is_none()) &&
            (!(((!(al_eq(xa_air_v_op_tag(rv), sym("var")))) || pmap.contains_key(xa_air_v_op_arg1(rv))) &&
                al_truthy(&(xa_air_opt_ll_facts_cover_p(c_fs, xa_air_opt_ll_arg_facts(rv_sub, vt, blocks)))))))) {
        fn_
    } else {
        let sfx = xa_air_r2_pick_sfx("_rl", map_keys(dset3), None, vt, bi, seq);
        let vren = xa_air_r2u_build_vren(map_keys(dset3), sfx, HashMap::new());
        let lset_n = HashMap::new();
        let argk = nth(pidx, cargs);
        let vb_nm = xa_air_opt_loop_fresh_blk("_rlb_", "", seq, vt, HashMap::new());
        let cmp_nm = xa_air_opt_loop_fresh_blk("_rlc_", "", seq, vt, map_put(HashMap::new(), vb_nm, true));
        let rsl_nm = xa_air_opt_loop_fresh_blk(
            "_rls_",
            "",
            seq,
            vt,
            map_put(map_put(HashMap::new(), vb_nm, true), cmp_nm, true)
        );
        let fast_nm = xa_air_opt_loop_fresh_blk("rl_fast_", "", seq, bi, HashMap::new());
        let fchk_nm = xa_air_opt_loop_fresh_blk("rl_fchk_", "", seq, bi, map_put(HashMap::new(), fast_nm, true));
        let ftrap_nm = xa_air_opt_loop_fresh_blk(
            "rl_ftrap_",
            "",
            seq,
            bi,
            map_put(map_put(HashMap::new(), fast_nm, true), fchk_nm, true)
        );
        let slow_nm = xa_air_opt_loop_fresh_blk(
            "rl_slow_",
            "",
            seq,
            bi,
            map_put(map_put(map_put(HashMap::new(), fast_nm, true), fchk_nm, true), ftrap_nm, true)
        );
        let cont_nm = xa_air_opt_loop_fresh_blk(
            "rl_cont_",
            "",
            seq,
            bi,
            map_put(map_put(map_put(map_put(HashMap::new(), fast_nm, true), fchk_nm, true), ftrap_nm, true), slow_nm, true)
        );
        let pre_is = reverse(xa_air_opt_gvn_prefix(iv, 0, idx, None));
        let chk_is = if al_truthy(&(vb_p)) {
            vec![
                xa_air_mk_inst(vec![vec![vb_nm, "i64"]], "l.val.bits", vec![argk], None, None, None),
                xa_air_mk_inst(
                    vec![vec![cmp_nm, "b1"]],
                    "l.eq",
                    vec![vec![sym("var"), vb_nm], vec![sym("imm-i"), kval]],
                    None,
                    None,
                    None
                )
            ]
        } else {
            vec![
                xa_air_mk_inst(
                    vec![vec![cmp_nm, "b1"]],
                    "l.eq",
                    vec![argk, vec![sym("imm-i"), kval]],
                    None,
                    None,
                    None
                )
            ]
        };
        let nb_head = xa_air_mk_blk(
            bid,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_list_to_vec(xa_append_fast(pre_is, chk_is)),
            xa_air_mk_term(
                "br",
                vec![
                    vec![sym("var"), cmp_nm],
                    vec![sym("blk-ref"), fast_nm, None],
                    vec![sym("blk-ref"), slow_nm, None]
                ],
                None,
                None
            ),
            xa_air_blk_attrs(blk)
        );
        let post_is = xa_air_r1_vec_slice(iv, al_wrap((idx + 1)), ni, None);
        let cdst_p = if xa_air_inst_facts(cins).is_none() {
            vec![xa_air_v_dst_name(cdst), rty]
        } else {
            vec![xa_air_v_dst_name(cdst), rty, xa_air_inst_facts(cins)]
        };
        let nb_cont = xa_air_mk_blk(
            -1,
            cont_nm,
            vec![cdst_p],
            post_is,
            xa_air_blk_term(blk),
            xa_air_r2u_strip_lh(xa_air_blk_attrs(blk), None)
        );
        let cins2 = xa_air_mk_inst(
            vec![vec![rsl_nm, rty]],
            xa_air_inst_op(cins),
            xa_air_inst_args(cins),
            xa_air_inst_facts(cins),
            xa_air_inst_src(cins),
            xa_air_inst_attrs(cins)
        );
        let nb_slow = xa_air_mk_blk(
            -1,
            slow_nm,
            None,
            xa_air_list_to_vec(vec![cins2]),
            xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), cont_nm, vec![vec![sym("var"), rsl_nm]]]],
                None,
                None
            ),
            None
        );
        let rv_r = head(xa_air_opt_subst_ops(xa_air_r2u_ren_ops(vec![rv], vren, lset_n, "", "", sfx, None), pmap, None));
        let i0_r = xa_air_r2rl_sub_insts(xa_air_r2u_ren_insts(xa_air_blk_insts(b0), 0, xa_air_blk_insts(b0).len(), vren, lset_n, "", "", sfx, None), pmap);
        let ib_r = xa_air_r2rl_sub_insts(xa_air_r2u_ren_insts(xa_air_blk_insts(bbase), 0, xa_air_blk_insts(bbase).len(), vren, lset_n, "", "", sfx, None), pmap);
        let extra = if (chk_bid == 0) {
            {
                let fi = xa_air_list_to_vec(
                    xa_append_fast(
                        reverse(xa_air_opt_gvn_prefix(i0_r, 0, i0_r.len(), None)),
                        reverse(xa_air_opt_gvn_prefix(ib_r, 0, ib_r.len(), None))
                    )
                );
                let nb_fast = xa_air_mk_blk(
                    -1,
                    fast_nm,
                    None,
                    fi,
                    xa_air_mk_term("jump", vec![vec![sym("blk-ref"), cont_nm, vec![rv_r]]], None, None),
                    None
                );
                vec![nb_fast, nb_slow, nb_cont]
            }
        } else {
            {
                let ic_r = xa_air_r2rl_sub_insts(xa_air_r2u_ren_insts(xa_air_blk_insts(bchk), 0, xa_air_blk_insts(bchk).len(), vren, lset_n, "", "", sfx, None), pmap);
                let c0_op = head(xa_air_opt_subst_ops(
                    xa_air_r2u_ren_ops(vec![nth(0, xa_air_term_args(xa_air_blk_term(b0)))], vren, lset_n, "", "", sfx, None),
                    pmap,
                    None
                ));
                let nb_fast = xa_air_mk_blk(
                    -1,
                    fast_nm,
                    None,
                    i0_r,
                    xa_air_mk_term(
                        "br",
                        if al_truthy(&(t_is_chk)) {
                            vec![c0_op, vec![sym("blk-ref"), fchk_nm, None], vec![sym("blk-ref"), ftrap_nm, None]]
                        } else {
                            vec![c0_op, vec![sym("blk-ref"), ftrap_nm, None], vec![sym("blk-ref"), fchk_nm, None]]
                        },
                        None,
                        None
                    ),
                    None
                );
                let fc_is = xa_air_list_to_vec(
                    xa_append_fast(
                        reverse(xa_air_opt_gvn_prefix(ic_r, 0, ic_r.len(), None)),
                        reverse(xa_air_opt_gvn_prefix(ib_r, 0, ib_r.len(), None))
                    )
                );
                let nb_fchk = xa_air_mk_blk(
                    -1,
                    fchk_nm,
                    None,
                    fc_is,
                    xa_air_mk_term("jump", vec![vec![sym("blk-ref"), cont_nm, vec![rv_r]]], None, None),
                    None
                );
                let btr = al_vec_ref(blocks, trap_bid);
                let tr_tm = xa_air_blk_term(btr);
                let tr_is = xa_air_r2rl_sub_insts(xa_air_r2u_ren_insts(xa_air_blk_insts(btr), 0, xa_air_blk_insts(btr).len(), vren, lset_n, "", "", sfx, None), pmap);
                let tr_tm1 = xa_air_mk_term(
                    xa_air_term_op(tr_tm),
                    xa_air_opt_subst_ops(
                        xa_air_r2u_ren_ops(xa_air_term_args(tr_tm), vren, lset_n, "", "", sfx, None),
                        pmap,
                        None
                    ),
                    xa_air_term_src(tr_tm),
                    xa_air_term_attrs(tr_tm)
                );
                let nb_ftrap = xa_air_mk_blk(-1, ftrap_nm, None, tr_is, tr_tm1, vec!["cold"]);
                vec![nb_fast, nb_fchk, nb_ftrap, nb_slow, nb_cont]
            }
        };
        let blks1 = xa_air_r2_apply_edits(blocks, 0, nb, map_put(HashMap::new(), bid, nb_head), None);
        let blks2 = xa_air_opt_l_append_blks(blks1, 0, nb, extra, None);
        xa_air_opt_rebuild_fn(fn_, blks2)
    }
}

pub fn xa_air_r2rl_sub_insts(insts: Vec<Val>, sm: Val) -> Val {
    xa_air_r2rl_sub_loop(insts, 0, insts.len(), sm, None)
}

// local
fn xa_air_r2rl_sub_loop(insts: Vec<Val>, i: i64, n: i64, sm: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        xa_air_r2rl_sub_loop(insts, al_wrap((i + 1)), n, sm, cons(
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, None),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))
    }
}

// local
fn xa_air_r2rl_rounds(fn_: Val, spec: Val, orig_nb: i64, seq: i64, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let skip_m = map_put(map_put(map_put(map_put(HashMap::new(), 0, true), nth(2, spec), true), nth(3, spec), true), nth(4, spec), true);
        let inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, blocks.len(), HashMap::new());
        let site = xa_air_r2rl_find_site(blocks, 1, orig_nb, xa_air_fn_name(fn_).to_string(), xa_list_len(xa_air_fn_params(fn_)), skip_m, inst_tgts);
        if site.is_none() {
            fn_
        } else {
            let fn1 = xa_air_r2rl_apply(fn_, spec, site, seq);
            if al_eq(fn1, fn_) {
                fn_
            } else {
                xa_air_r2rl_rounds(fn1, spec, orig_nb, al_wrap((seq + 1)), al_wrap((rem - 1)))
            }
        }
    }
}

pub fn xa_air_opt_r2_rec_leaf_fn(fn_: Val) -> Val {
    let at = xa_air_fn_attrs(fn_);
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "opt-size"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body")))) {
        fn_
    } else {
        let spec = xa_air_r2rl_match_base(fn_);
        if spec.is_none() {
            fn_
        } else {
            let f1 = xa_air_r2rl_rounds(fn_, spec, xa_air_fn_blocks(fn_).len(), 0, 3);
            if al_eq(f1, fn_) {
                fn_
            } else {
                xa_air_opt_l_fn_core(f1)
            }
        }
    }
}

// local
fn xa_air_r2eq_reach(wl: Val, blocks: Val, blkidx: Val, seen: Val) -> Val {
    if wl.is_none() {
        seen
    } else {
        let b = head(wl);
        if seen.contains_key(b) {
            xa_air_r2eq_reach(tail(wl), blocks, blkidx, seen)
        } else {
            let tm = xa_air_blk_term(al_vec_ref(blocks, b));
            let nx = (if tm.is_none() { None } else { xa_air_r2eq_targs(xa_air_term_args(tm), blkidx, None) });
            xa_air_r2eq_reach(xa_rev_prepend(nx, tail(wl)), blocks, blkidx, map_put(seen, b, true))
        }
    }
}

pub fn xa_air_r2eq_targs(ops: Val, bi: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if al_eq(tg, sym("blk-ref")) {
            let id = bi.get(xa_air_v_op_arg1(a).to_string());
            xa_air_r2eq_targs(tail(ops), bi, (if id.is_none() { acc } else { cons(id, acc) }))
        } else if al_eq(tg, sym("sw-arm")) {
            let br = nth(2, a);
            let id = if al_eq(xa_air_v_op_tag(br), sym("blk-ref")) {
                bi.get(xa_air_v_op_arg1(br).to_string())
            } else {
                None
            };
            xa_air_r2eq_targs(tail(ops), bi, (if id.is_none() { acc } else { cons(id, acc) }))
        } else {
            xa_air_r2eq_targs(tail(ops), bi, acc)
        }
    }
}

// local
fn xa_air_r2eq_has_eq(bids: Val, blocks: Val, v: Val, k: i64) -> Val {
    if bids.is_none() {
        None
    } else if al_truthy(&(xa_air_r2eq_insts_has(xa_air_blk_insts(al_vec_ref(blocks, head(bids))), 0, (xa_air_blk_insts(al_vec_ref(blocks, head(bids)))).len(), v, k))) {
        true
    } else {
        xa_air_r2eq_has_eq(tail(bids), blocks, v, k)
    }
}

// local
fn xa_air_r2eq_insts_has(insts: Vec<Val>, i: i64, n: i64, v: Val, k: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let as_ = xa_air_inst_args(ins);
        if ((xa_air_inst_op(ins).to_string() == "l.eq") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == v) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == k)) {
            true
        } else {
            xa_air_r2eq_insts_has(insts, al_wrap((i + 1)), n, v, k)
        }
    }
}

// local
fn xa_air_r2eq_find_fast_jmp(b: i64, blocks: Val, blkidx: Val, pred_cnt: Val, fuel: i64) -> Val {
    if (fuel <= 0) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        if (top == "jump") {
            let jid = blkidx.get(xa_air_v_op_arg1(head(xa_air_term_args(tm))).to_string());
            if ((!jid.is_none()) && (!(pred_cnt.get(jid) == 1))) {
                cons(b, jid)
            } else {
                None
            }
        } else if (top == "br") {
            let tas = xa_air_term_args(tm);
            let t1 = blkidx.get((xa_air_v_op_arg1(nth(1, tas))).to_string());
            let f1 = blkidx.get((xa_air_v_op_arg1(nth(2, tas))).to_string());
            if ((!t1.is_none()) &&
                (!f1.is_none()) &&
                al_truthy(&(xa_air_r2rl_cold_trap_p(al_vec_ref(blocks, f1)))) &&
                (pred_cnt.get(t1) == 1)) {
                xa_air_r2eq_find_fast_jmp(t1, blocks, blkidx, pred_cnt, al_wrap((fuel - 1)))
            } else if ((!t1.is_none()) &&
                (!f1.is_none()) &&
                al_truthy(&(xa_air_r2rl_cold_trap_p(al_vec_ref(blocks, t1)))) &&
                (pred_cnt.get(f1) == 1)) {
                xa_air_r2eq_find_fast_jmp(f1, blocks, blkidx, pred_cnt, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else {
            None
        }
    }
}

// local
fn xa_air_r2eq_scan(blocks: Vec<Val>, b: i64, nb: i64, bi: Val, pred_cnt: Val, def_m: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        if (tm.is_none() ||
            (!(xa_air_term_op(tm).to_string() == "br")) ||
            al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header")))) {
            xa_air_r2eq_scan(blocks, al_wrap((b + 1)), nb, bi, pred_cnt, def_m)
        } else {
            let tas = xa_air_term_args(tm);
            let ci = if ((xa_list_len(tas) >= 3) && al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))) {
                def_m.get(xa_air_v_op_arg1(nth(0, tas)))
            } else {
                None
            };
            let cas = if ((!ci.is_none()) && (xa_air_inst_op(ci).to_string() == "l.eq")) {
                xa_air_inst_args(ci)
            } else {
                None
            };
            let tid = if ((xa_list_len(cas) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))) &&
                    al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))) {
                bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string())
            } else {
                None
            };
            let fj = if ((!tid.is_none()) && (pred_cnt.get(tid) == 1)) {
                xa_air_r2eq_find_fast_jmp(tid, blocks, bi, pred_cnt, 3)
            } else {
                None
            };
            if fj.is_none() {
                xa_air_r2eq_scan(blocks, al_wrap((b + 1)), nb, bi, pred_cnt, def_m)
            } else {
                let v = xa_air_v_op_arg1(nth(0, cas));
                let k = xa_air_v_op_arg1(nth(1, cas));
                let rset = xa_air_r2eq_reach(vec![tail(fj)], blocks, bi, HashMap::new());
                let rbids = map_keys(rset);
                if ((xa_list_len(rbids) <= 12) &&
                    (!rset.contains_key(b)) &&
                    (!rset.contains_key(head(fj))) &&
                    al_truthy(&(xa_air_r2eq_has_eq(rbids, blocks, v, k)))) {
                    vec![head(fj), tail(fj), v, k, rset, rbids]
                } else {
                    xa_air_r2eq_scan(blocks, al_wrap((b + 1)), nb, bi, pred_cnt, def_m)
                }
            }
        }
    }
}

pub fn xa_air_r2eq_dset(bids: Val, blocks: Val, dset: Val, bset_n: Val) -> Val {
    if bids.is_none() {
        cons(dset, bset_n)
    } else {
        let blk = al_vec_ref(blocks, head(bids));
        let iv = xa_air_blk_insts(blk);
        let d1 = xa_air_opt_loop_dset(xa_air_blk_params(blk), xa_air_opt_loop_dset_insts(iv, 0, iv.len(), dset));
        xa_air_r2eq_dset(tail(bids), blocks, d1, map_put(bset_n, xa_air_blk_name(blk).to_string(), true))
    }
}

// local
fn xa_air_r2eq_clone(bids: Val, blocks: Val, vren: Val, bset_n: Val, sfx: Val, v: Val, k: i64, acc: Val) -> Val {
    if bids.is_none() {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, head(bids));
        let bn = concat(xa_air_blk_name(blk).to_string(), sfx);
        let nps = xa_air_r2u_ren_dsts(xa_air_blk_params(blk), vren, None);
        let is0 = xa_air_r2u_ren_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), vren, bset_n, "", "", sfx, None);
        let nis = xa_air_r2rl_sub_insts(is0, map_put(HashMap::new(), v, vec![sym("imm-i"), k]));
        let tm = xa_air_blk_term(blk);
        let ntm = if tm.is_none() {
            None
        } else {
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_opt_subst_ops(
                    xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, None),
                    map_put(HashMap::new(), v, vec![sym("imm-i"), k]),
                    None
                ),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        };
        xa_air_r2eq_clone(tail(bids), blocks, vren, bset_n, sfx, v, k, cons(xa_air_mk_blk(-1, bn, nps, nis, ntm, xa_air_blk_attrs(blk)), acc))
    }
}

pub fn xa_air_r2eq_no_tgts_p(ks: Val, inst_tgts: Val) -> Val {
    if ks.is_none() {
        true
    } else if inst_tgts.contains_key(head(ks)) {
        None
    } else {
        xa_air_r2eq_no_tgts_p(tail(ks), inst_tgts)
    }
}

pub fn xa_air_opt_r2_split_dom_eq_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let at = xa_air_fn_attrs(fn_);
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "opt-size"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))) ||
        (nb < 4) ||
        (nb > 24) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb)))) {
        fn_
    } else {
        let bi = xa_air_fn_blkidx(fn_);
        let vt = xa_air_fn_valtbl(fn_);
        let pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, HashMap::new());
        let def_m = nth(
            0,
            xa_air_r1_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
        );
        let inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
        let hit = xa_air_r2eq_scan(blocks, 0, nb, bi, pred_cnt, def_m);
        if hit.is_none() {
            fn_
        } else {
            let fbid = nth(0, hit);
            let jbid = nth(1, hit);
            let v = nth(2, hit);
            let k = nth(3, hit);
            let rset = nth(4, hit);
            let rbids = nth(5, hit);
            let db = xa_air_r2eq_dset(rbids, blocks, HashMap::new(), HashMap::new());
            if ((!((xa_air_v_val_type(v, vt)).to_string() == "i64")) ||
                (!(al_truthy(&(xa_air_r2eq_no_tgts_p(map_keys(tail(db)), inst_tgts))))) ||
                (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blocks, map_put(head(db), v, true))))))) {
                fn_
            } else {
                let sfx = xa_air_r2_pick_sfx("_eq", map_keys(head(db)), map_keys(tail(db)), vt, bi, 1);
                let vren = xa_air_r2u_build_vren(map_keys(head(db)), sfx, HashMap::new());
                let clones = xa_air_r2eq_clone(rbids, blocks, vren, tail(db), sfx, v, k, None);
                let fblk = al_vec_ref(blocks, fbid);
                let ftm = xa_air_blk_term(fblk);
                let fbref = head(xa_air_term_args(ftm));
                let nfblk = xa_air_mk_blk(
                    fbid,
                    xa_air_blk_name(fblk),
                    xa_air_blk_params(fblk),
                    xa_air_blk_insts(fblk),
                    xa_air_mk_term(
                        "jump",
                        vec![vec![sym("blk-ref"), concat(xa_air_v_op_arg1(fbref).to_string(), sfx), nth(2, fbref)]],
                        xa_air_term_src(ftm),
                        xa_air_term_attrs(ftm)
                    ),
                    xa_air_blk_attrs(fblk)
                );
                let blks1 = xa_air_r2_apply_edits(blocks, 0, nb, map_put(HashMap::new(), fbid, nfblk), None);
                xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, xa_air_opt_l_append_blks(blks1, 0, nb, clones, None)))
            }
        }
    }
}

