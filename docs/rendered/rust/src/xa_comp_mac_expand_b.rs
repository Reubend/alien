// [Alien pure view (rust) | 107 fns, 0 structs | 0 effectful]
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

/// Recognizes reserved `xa-std-*`, `xa-pvec-*`, and `__xa_*` internal names that sandboxed code may not redefine.
pub fn xa_sb_std_or_int_name_p(s: Val) -> Val {
    let low = string_downcase(s);
    (
        (
            (low.len() >= 7) &&
            ((&low[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-std-")
        ) ||
        (
            (
                (low.len() >= 8) &&
                ((&low[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-pvec-")
            ) ||
            (
                (low.len() >= 5) &&
                ((&low[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_")
            )
        )
    )
}

/// Sandbox preflight rejecting top-level definitions that attempt to shadow `xa-std-*` or `__xa_*` names.
pub fn xa_sb_check_no_std_redef(forms: Val) -> Val {
    if forms.is_none() {
        true
    } else {
        let f0 = head(forms);
        let f = if (pairp(f0) && (head(f0) == sym("__xa_mod_top")) && pairp(tail(tail(f0)))) {
            nth(2, f0)
        } else {
            f0
        };
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "defun") ||
                (hn == "defun-local") ||
                (hn == "def") ||
                (hn == "def-") ||
                (hn == "defvar")) {
                let nm = (if pairp(tail(f)) { xa_def_hdr_name(nth(1, f)) } else { None });
                if ((!nm.is_none()) && al_truthy(&(xa_sb_std_or_int_name_p(nm.to_string())))) {
                    panic!("{}", "Sandbox forbids redefining stdlib/internal functions");
                } else {
                    xa_sb_check_no_std_redef(tail(forms))
                }
            } else {
                xa_sb_check_no_std_redef(tail(forms))
            }
        } else {
            xa_sb_check_no_std_redef(tail(forms))
        }
    }
}

/// Verifies a list is proper and bounded by `lim` elements under sandbox AST resource limits.
pub fn xa_sb_check_proper_list(xs: Val, lim: Val) -> Val {
    if xs.is_none() {
        true
    } else if (lim <= 0) {
        panic!("{}", "Sandbox quoted literal too large");
    } else if pairp(xs) {
        xa_sb_check_proper_list(tail(xs), (lim - 1))
    } else {
        panic!("{}", "Sandbox improper list in code position");
    }
}

/// Explicit-stack quota checker bounding quoted-datum size (<=4096 conses) and nesting depth (<=128) in sandbox mode.
pub fn xa_sb_check_quoted_loop(qstk: Val, qcnt: Val) -> Val {
    if (qcnt > 4096) {
        panic!("{}", "Sandbox quoted literal too large");
    } else if qstk.is_none() {
        qcnt
    } else {
        let top = head(qstk);
        let rem = tail(qstk);
        let val = head(top);
        let d = tail(top);
        if (d > 128) {
            panic!("{}", "Sandbox AST depth limit exceeded");
        } else if pairp(val) {
            let s1 = cons(cons(tail(val), d), rem);
            xa_sb_check_quoted_loop(cons(cons(head(val), (d + 1)), s1), (qcnt + 1))
        } else {
            xa_sb_check_quoted_loop(rem, qcnt)
        }
    }
}

/// Validates a quoted literal against sandbox depth/size caps and charges its nodes to the 32,768 total AST budget.
pub fn xa_sb_check_quoted(datum: Val, depth: Val, nodes: Val) -> Val {
    let qcnt = xa_sb_check_quoted_loop(vec![cons(datum, depth)], 0);
    let nn = (nodes + (qcnt + 1));
    if (nn > 32768) {
        panic!("{}", "Sandbox AST node limit exceeded");
    } else {
        nn
    }
}

/// Walks a quasiquoted `__xa_vec_lit` element list under sandbox quotas, queueing depth-0 `,@` splices as code
/// and other elements individually without treating tail sublists as dotted unquote/quasiquote forms.
pub fn xa_sb_check_qq_vec(xs: Val, d: Val, qqd: Val, qstk: Val, astk: Val, nodes: Val, qcnt: Val) -> Val {
    if (qcnt > 4096) {
        panic!("{}", "Sandbox quoted literal too large");
    } else if (nodes > 32768) {
        panic!("{}", "Sandbox AST node limit exceeded");
    } else if xs.is_none() {
        xa_sb_check_qq_loop(qstk, astk, nodes, qcnt)
    } else if pairp(xs).is_none() {
        panic!("{}", "Malformed vector literal");
    } else {
        let el = head(xs);
        let rest = tail(xs);
        if ((qqd == 0) &&
            pairp(el) &&
            symbolp(head(el)) &&
            (string_downcase(head(el).to_string()) == "unquote-splicing")) {
            if xa_qq_one_arg_p(tail(el)).is_none() {
                panic!("{}", "Sandbox improper list in code position");
            } else {
                xa_sb_check_qq_vec(rest, d, qqd, qstk, cons(cons(nth(1, el), (d + 1)), astk), (nodes + 2), (qcnt + 1))
            }
        } else {
            xa_sb_check_qq_vec(rest, d, qqd, cons(vec![el, (d + 1), qqd], qstk), astk, (nodes + 1), (qcnt + 1))
        }
    }
}

/// Sandbox AST quota validator for `quasiquote` templates that bounds literal nodes while queueing depth-0 unquotes.
pub fn xa_sb_check_qq_loop(qstk: Val, astk: Val, nodes: Val, qcnt: Val) -> Val {
    if (qcnt > 4096) {
        panic!("{}", "Sandbox quoted literal too large");
    } else if (nodes > 32768) {
        panic!("{}", "Sandbox AST node limit exceeded");
    } else if qstk.is_none() {
        cons(astk, nodes)
    } else {
        let top = head(qstk);
        let rem = tail(qstk);
        let val = nth(0, top);
        let d = nth(1, top);
        let qqd = nth(2, top);
        if (d > 128) {
            panic!("{}", "Sandbox AST depth limit exceeded");
        } else if pairp(val).is_none() {
            xa_sb_check_qq_loop(rem, astk, (nodes + 1), qcnt)
        } else {
            let hd = head(val);
            let tl = tail(val);
            if (symbolp(hd) && (string_downcase(hd.to_string()) == "__xa_vec_lit")) {
                xa_sb_check_qq_vec(tl, d, qqd, rem, astk, (nodes + 1), (qcnt + 1))
            } else if (symbolp(hd) && (string_downcase(hd.to_string()) == "unquote")) {
                if xa_qq_one_arg_p(tl).is_none() {
                    panic!("{}", "Sandbox improper list in code position");
                } else if (qqd == 0) {
                    xa_sb_check_qq_loop(rem, cons(cons(head(tl), (d + 1)), astk), (nodes + 2), qcnt)
                } else {
                    xa_sb_check_qq_loop(cons(vec![head(tl), (d + 1), (qqd - 1)], rem), astk, (nodes + 1), (qcnt + 1))
                }
            } else if (symbolp(hd) && (string_downcase(hd.to_string()) == "unquote-splicing")) {
                if xa_qq_one_arg_p(tl).is_none() {
                    panic!("{}", "Sandbox improper list in code position");
                } else if (qqd == 0) {
                    panic!("{}", "unquote-splicing (,@) only valid inside list quasiquote");
                } else {
                    xa_sb_check_qq_loop(cons(vec![head(tl), (d + 1), (qqd - 1)], rem), astk, (nodes + 1), (qcnt + 1))
                }
            } else if (symbolp(hd) && (string_downcase(hd.to_string()) == "quasiquote")) {
                if xa_qq_one_arg_p(tl).is_none() {
                    panic!("{}", "Sandbox improper list in code position");
                } else {
                    xa_sb_check_qq_loop(cons(vec![head(tl), (d + 1), (qqd + 1)], rem), astk, (nodes + 1), (qcnt + 1))
                }
            } else if ((qqd == 0) &&
                pairp(hd) &&
                symbolp(head(hd)) &&
                (string_downcase(head(hd).to_string()) == "unquote-splicing")) {
                if xa_qq_one_arg_p(tail(hd)).is_none() {
                    panic!("{}", "Sandbox improper list in code position");
                } else {
                    xa_sb_check_qq_loop(cons(vec![tl, d, 0], rem), cons(cons(nth(1, hd), (d + 1)), astk), (nodes + 2), (qcnt + 1))
                }
            } else {
                let s1 = cons(vec![tl, d, qqd], rem);
                xa_sb_check_qq_loop(cons(vec![hd, (d + 1), qqd], s1), astk, (nodes + 1), (qcnt + 1))
            }
        }
    }
}

/// Pushes a proper list's elements onto the sandbox AST check stack while enforcing the 32,768-node budget.
pub fn xa_sb_push_list_checked(xs: Val, depth: Val, stk: Val, nodes: Val) -> Val {
    if (nodes > 32768) {
        panic!("{}", "Sandbox AST node limit exceeded");
    } else if xs.is_none() {
        cons(stk, nodes)
    } else if pairp(xs).is_none() {
        panic!("{}", "Sandbox improper list in code position");
    } else {
        xa_sb_push_list_checked(tail(xs), depth, cons(cons(head(xs), depth), stk), (nodes + 1))
    }
}

/// Validates type/struct declaration subtrees against sandbox proper-list, depth (<=128), and total node limits.
pub fn xa_sb_check_decl_loop(dstk: Val, nodes: Val) -> Val {
    if (nodes > 32768) {
        panic!("{}", "Sandbox AST node limit exceeded");
    } else if dstk.is_none() {
        nodes
    } else {
        let top = head(dstk);
        let rem = tail(dstk);
        let node = head(top);
        let d = tail(top);
        if (d > 128) {
            panic!("{}", "Sandbox AST depth limit exceeded");
        } else if pairp(node).is_none() {
            xa_sb_check_decl_loop(rem, (nodes + 1))
        } else {
            let pr = xa_sb_push_list_checked(node, (d + 1), rem, (nodes + 1));
            xa_sb_check_decl_loop(head(pr), tail(pr))
        }
    }
}

/// Validates `let`/`let*` bindings and optional type annotations under sandbox AST depth and node caps.
pub fn xa_sb_check_let_bnds(bnds: Val, depth: Val, stk: Val, nodes: Val) -> Val {
    if (nodes > 32768) {
        panic!("{}", "Sandbox AST node limit exceeded");
    } else if bnds.is_none() {
        cons(stk, nodes)
    } else if pairp(bnds).is_none() {
        panic!("{}", "Sandbox improper list in code position");
    } else {
        let b = head(bnds);
        if (pairp(b).is_none() || pairp(tail(b)).is_none() || (!tail(tail(b)).is_none())) {
            panic!("{}", "Sandbox improper list in code position");
        } else {
            let lhs = head(b);
            let rhs = nth(1, b);
            if symbolp(lhs) {
                xa_sb_check_let_bnds(tail(bnds), depth, cons(cons(rhs, (depth + 2)), stk), (nodes + 2))
            } else if (pairp(lhs) && symbolp(head(lhs)) && pairp(tail(lhs)) && tail(tail(lhs)).is_none()) {
                let nn = xa_sb_check_decl_loop(vec![cons(nth(1, lhs), (depth + 2))], (nodes + 2));
                xa_sb_check_let_bnds(tail(bnds), depth, cons(cons(rhs, (depth + 2)), stk), nn)
            } else {
                panic!("{}", "Sandbox improper list in code position");
            }
        }
    }
}

/// Validates `cond` clause shapes and charges their subexpressions to the sandbox AST node budget.
pub fn xa_sb_check_cond_cls(cls: Val, depth: Val, stk: Val, nodes: Val) -> Val {
    if (nodes > 32768) {
        panic!("{}", "Sandbox AST node limit exceeded");
    } else if cls.is_none() {
        cons(stk, nodes)
    } else if pairp(cls).is_none() {
        panic!("{}", "Sandbox improper list in code position");
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            panic!("{}", "Sandbox improper list in code position");
        } else {
            let pr = xa_sb_push_list_checked(cl, (depth + 2), stk, (nodes + 1));
            xa_sb_check_cond_cls(tail(cls), depth, head(pr), tail(pr))
        }
    }
}

/// Validates `case` key datums as quoted literals and queues clause bodies under sandbox AST caps.
pub fn xa_sb_check_case_cls(cls: Val, depth: Val, stk: Val, nodes: Val) -> Val {
    if (nodes > 32768) {
        panic!("{}", "Sandbox AST node limit exceeded");
    } else if cls.is_none() {
        cons(stk, nodes)
    } else if pairp(cls).is_none() {
        panic!("{}", "Sandbox improper list in code position");
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            panic!("{}", "Sandbox improper list in code position");
        } else {
            let nn = xa_sb_check_quoted(head(cl), (depth + 2), (nodes + 1));
            let pr = xa_sb_push_list_checked(tail(cl), (depth + 2), stk, nn);
            xa_sb_check_case_cls(tail(cls), depth, head(pr), tail(pr))
        }
    }
}

/// Pushes pattern constructor arguments onto the sandbox pattern-complexity stack while counting `or` arity.
pub fn xa_sb_push_pat_args(xs: Val, depth: Val, ordepth: Val, pstk: Val, nodes: Val, arms: Val) -> Val {
    if (nodes > 32768) {
        panic!("{}", "Sandbox AST node limit exceeded");
    } else if xs.is_none() {
        vec![pstk, nodes, arms]
    } else if pairp(xs).is_none() {
        panic!("{}", "Sandbox improper list in code position");
    } else {
        xa_sb_push_pat_args(tail(xs), depth, ordepth, cons(vec![head(xs), depth, ordepth], pstk), (nodes + 1), (arms + 1))
    }
}

/// Enforces sandbox limits on match patterns: depth <=128, `or` arity <=16, `or` nesting <=4, and Cartesian
/// product <=64.
pub fn xa_sb_check_pat_loop(pstk: Val, nodes: Val, orprod: Val) -> Val {
    if (nodes > 32768) {
        panic!("{}", "Sandbox AST node limit exceeded");
    } else if pstk.is_none() {
        cons(nodes, orprod)
    } else {
        let top = head(pstk);
        let rem = tail(pstk);
        let pat = nth(0, top);
        let d = nth(1, top);
        let od = nth(2, top);
        if (d > 128) {
            panic!("{}", "Sandbox AST depth limit exceeded");
        } else if pairp(pat).is_none() {
            xa_sb_check_pat_loop(rem, (nodes + 1), orprod)
        } else {
            let hd = head(pat);
            if symbolp(hd) {
                let hn = string_downcase(hd.to_string());
                if (hn == "quote") {
                    if (pairp(tail(pat)).is_none() || (!tail(tail(pat)).is_none())) {
                        panic!("{}", "Sandbox improper list in code position");
                    } else {
                        let nn = xa_sb_check_quoted(nth(1, pat), (d + 1), (nodes + 1));
                        xa_sb_check_pat_loop(rem, nn, orprod)
                    }
                } else if (hn == "__xa_vec_lit") {
                    let _ok = xa_sb_check_proper_list(tail(pat), 4096);
                    let nn = xa_sb_check_quoted(tail(pat), (d + 1), (nodes + 1));
                    xa_sb_check_pat_loop(rem, nn, orprod)
                } else if (hn == "or") {
                    let nod = (od + 1);
                    let pr = xa_sb_push_pat_args(tail(pat), (d + 1), nod, rem, (nodes + 1), 0);
                    let arms = nth(2, pr);
                    let mult = (if (arms > 1) { arms } else { 1 });
                    let nprod = (orprod * mult);
                    if ((arms > 16) || (nod > 4) || (nprod > 64)) {
                        panic!("{}", "Sandbox match complexity limit exceeded: pattern or-expansion limit exceeded");
                    } else {
                        xa_sb_check_pat_loop(head(pr), nth(1, pr), nprod)
                    }
                } else {
                    let pr = xa_sb_push_pat_args(tail(pat), (d + 1), od, rem, (nodes + 1), 0);
                    xa_sb_check_pat_loop(head(pr), nth(1, pr), orprod)
                }
            } else {
                let pr = xa_sb_push_pat_args(pat, (d + 1), od, rem, (nodes + 1), 0);
                xa_sb_check_pat_loop(head(pr), nth(1, pr), orprod)
            }
        }
    }
}

/// Validates all `match` clauses under sandbox pattern-expansion (total product <=256) and AST node caps.
pub fn xa_sb_check_match_cls(cls: Val, depth: Val, stk: Val, nodes: Val, ormult: Val) -> Val {
    if (nodes > 32768) {
        panic!("{}", "Sandbox AST node limit exceeded");
    } else if cls.is_none() {
        vec![stk, nodes, ormult]
    } else if pairp(cls).is_none() {
        panic!("{}", "Sandbox improper list in code position");
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            panic!("{}", "Sandbox improper list in code position");
        } else {
            let ppr = xa_sb_check_pat_loop(vec![vec![head(cl), (depth + 2), 0]], (nodes + 1), 1);
            let nn = head(ppr);
            let nm = (if (tail(ppr) > 1) { (ormult + tail(ppr)) } else { ormult });
            if (nm > 256) {
                panic!("{}", "Sandbox match complexity limit exceeded");
            } else {
                let pr = xa_sb_push_list_checked(tail(cl), (depth + 2), stk, nn);
                xa_sb_check_match_cls(tail(cls), depth, head(pr), tail(pr), nm)
            }
        }
    }
}

/// Validates `recv-match` patterns, `:when` guards, bodies, and `:after` arms under sandbox complexity limits.
pub fn xa_sb_check_recv_cls(cls: Val, depth: Val, stk: Val, nodes: Val, ormult: Val) -> Val {
    if (nodes > 32768) {
        panic!("{}", "Sandbox AST node limit exceeded");
    } else if cls.is_none() {
        vec![stk, nodes, ormult]
    } else if pairp(cls).is_none() {
        panic!("{}", "Sandbox improper list in code position");
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            panic!("{}", "Sandbox improper list in code position");
        } else {
            let pat = head(cl);
            if (pairp(pat) && symbolp(head(pat)) && (string_downcase(head(pat).to_string()) == ":after")) {
                let pr1 = xa_sb_push_list_checked(tail(pat), (depth + 2), stk, (nodes + 1));
                let pr2 = xa_sb_push_list_checked(tail(cl), (depth + 2), head(pr1), tail(pr1));
                xa_sb_check_recv_cls(tail(cls), depth, head(pr2), tail(pr2), ormult)
            } else {
                let ppr = xa_sb_check_pat_loop(vec![vec![pat, (depth + 2), 0]], (nodes + 1), 1);
                let nn = head(ppr);
                let nm = (if (tail(ppr) > 1) { (ormult + tail(ppr)) } else { ormult });
                if (nm > 256) {
                    panic!("{}", "Sandbox match complexity limit exceeded");
                } else {
                    let rest = tail(cl);
                    let exprs = if (pairp(rest) && symbolp(head(rest)) && (string_downcase(head(rest).to_string()) == ":when")) {
                        tail(rest)
                    } else {
                        rest
                    };
                    let pr = xa_sb_push_list_checked(exprs, (depth + 2), stk, nn);
                    xa_sb_check_recv_cls(tail(cls), depth, head(pr), tail(pr), nm)
                }
            }
        }
    }
}

/// Validates typed `lambda`/`bind`/`mv-let` binders (bare symbols or 2-element `(sym Type)` pairs) under sandbox AST limits.
pub fn xa_sb_check_lam_params(ps: Val, depth: Val, nodes: Val) -> Val {
    if (nodes > 32768) {
        panic!("{}", "Sandbox AST node limit exceeded");
    } else if ps.is_none() {
        nodes
    } else if pairp(ps).is_none() {
        panic!("{}", "Sandbox improper list in code position");
    } else {
        let p = head(ps);
        if symbolp(p) {
            xa_sb_check_lam_params(tail(ps), depth, (nodes + 1))
        } else if (pairp(p) && symbolp(head(p)) && pairp(tail(p)) && tail(tail(p)).is_none()) {
            let nn = xa_sb_check_decl_loop(vec![cons(nth(1, p), (depth + 2))], (nodes + 1));
            xa_sb_check_lam_params(tail(ps), depth, nn)
        } else {
            panic!("{}", "Sandbox improper list in code position");
        }
    }
}

/// Validates typed `defun` parameters (including optional type expressions and refinement predicates) under
/// sandbox caps.
pub fn xa_sb_check_typed_params(ps: Val, depth: Val, nodes: Val) -> Val {
    if (nodes > 32768) {
        panic!("{}", "Sandbox AST node limit exceeded");
    } else if ps.is_none() {
        nodes
    } else if pairp(ps).is_none() {
        panic!("{}", "Sandbox improper list in code position");
    } else {
        let p = head(ps);
        if symbolp(p) {
            xa_sb_check_typed_params(tail(ps), depth, (nodes + 1))
        } else if (pairp(p) && symbolp(head(p)) && pairp(tail(p))) {
            if tail(tail(p)).is_none() {
                let nn = xa_sb_check_decl_loop(vec![cons(nth(1, p), (depth + 2))], (nodes + 1));
                xa_sb_check_typed_params(tail(ps), depth, nn)
            } else if tail(tail(tail(p))).is_none() {
                let nn = xa_sb_check_decl_loop(vec![cons(nth(1, p), (depth + 2))], (nodes + 1));
                let nn2 = xa_sb_ast_loop(vec![cons(nth(2, p), (depth + 2))], nn, 0);
                xa_sb_check_typed_params(tail(ps), depth, nn2)
            } else {
                panic!("{}", "Sandbox improper list in code position");
            }
        } else {
            panic!("{}", "Sandbox improper list in code position");
        }
    }
}

/// Ensures sandboxed `data` declarations do not define ADT variants shadowing `xa-std-*` or `__xa_*` names.
pub fn xa_sb_check_data_vars(vs: Val) -> Val {
    if vs.is_none() {
        true
    } else if pairp(vs).is_none() {
        panic!("{}", "Sandbox improper list in code position");
    } else {
        let v = head(vs);
        let vn = (if symbolp(v) { v.to_string() } else { (if (pairp(v) && symbolp(head(v))) { head(v).to_string() } else { "" }) });
        if ((vn.len() > 0) && al_truthy(&(xa_sb_std_or_int_name_p(vn)))) {
            panic!("{}", "Sandbox forbids redefining stdlib/internal functions");
        } else {
            xa_sb_check_data_vars(tail(vs))
        }
    }
}

/// Per-special-form sandbox AST validator checking proper-list shapes, stdlib redefinition bans, and complexity caps.
pub fn xa_sb_ast_form(hd: Val, hn: Val, args: Val, depth: Val, rem: Val, nodes: Val, ormult: Val) -> Val {
    if (hn == "quote") {
        if (pairp(args).is_none() || (!tail(args).is_none())) {
            panic!("{}", "Sandbox improper list in code position");
        } else {
            let nn = xa_sb_check_quoted(head(args), (depth + 1), nodes);
            xa_sb_ast_loop(rem, nn, ormult)
        }
    } else if (hn == "quasiquote") {
        if (pairp(args).is_none() || (!tail(args).is_none())) {
            panic!("{}", "Sandbox improper list in code position");
        } else {
            let qpr = xa_sb_check_qq_loop(vec![vec![head(args), (depth + 1), 0]], rem, (nodes + 1), 0);
            xa_sb_ast_loop(head(qpr), tail(qpr), ormult)
        }
    } else if (hn == "__xa_vec_lit") {
        let _ok = xa_sb_check_proper_list(args, 4096);
        let nn = xa_sb_check_quoted(args, (depth + 1), nodes);
        xa_sb_ast_loop(rem, nn, ormult)
    } else if ((hn == "let") || (hn == "let*")) {
        if pairp(args).is_none() {
            panic!("{}", "Sandbox improper list in code position");
        } else {
            let bpr = xa_sb_check_let_bnds(head(args), depth, rem, nodes);
            let pr = xa_sb_push_list_checked(tail(args), (depth + 1), head(bpr), tail(bpr));
            xa_sb_ast_loop(head(pr), tail(pr), ormult)
        }
    } else if (hn == "cond") {
        let pr = xa_sb_check_cond_cls(args, depth, rem, nodes);
        xa_sb_ast_loop(head(pr), tail(pr), ormult)
    } else if (hn == "case") {
        if pairp(args).is_none() {
            panic!("{}", "Sandbox improper list in code position");
        } else {
            let cpr = xa_sb_check_case_cls(tail(args), depth, cons(cons(head(args), (depth + 1)), rem), (nodes + 1));
            xa_sb_ast_loop(head(cpr), tail(cpr), ormult)
        }
    } else if (hn == "match") {
        if pairp(args).is_none() {
            panic!("{}", "Sandbox improper list in code position");
        } else {
            let mpr = xa_sb_check_match_cls(tail(args), depth, cons(cons(head(args), (depth + 1)), rem), (nodes + 1), ormult);
            xa_sb_ast_loop(nth(0, mpr), nth(1, mpr), nth(2, mpr))
        }
    } else if (hn == "recv-match") {
        let rpr = xa_sb_check_recv_cls(args, depth, rem, (nodes + 1), ormult);
        xa_sb_ast_loop(nth(0, rpr), nth(1, rpr), nth(2, rpr))
    } else if (hn == "lambda") {
        if pairp(args).is_none() {
            panic!("{}", "Sandbox improper list in code position");
        } else {
            let nn = xa_sb_check_lam_params(head(args), depth, nodes);
            let lh = xa_parse_lambda_hdr(args);
            let rn = if al_truthy(&(nth(2, lh))) {
                xa_sb_check_decl_loop(vec![cons(nth(3, lh), (depth + 1))], nn)
            } else {
                nn
            };
            let pr = xa_sb_push_list_checked(nth(4, lh), (depth + 1), rem, rn);
            xa_sb_ast_loop(head(pr), tail(pr), ormult)
        }
    } else if ((hn == "mv-let") || (hn == "bind")) {
        if pairp(args).is_none() {
            panic!("{}", "Sandbox improper list in code position");
        } else {
            let nn = xa_sb_check_lam_params(head(args), depth, nodes);
            let pr = xa_sb_push_list_checked(tail(args), (depth + 1), rem, nn);
            xa_sb_ast_loop(head(pr), tail(pr), ormult)
        }
    } else if ((hn == "defun") || (hn == "def") || (hn == "def-") || (hn == "defun-local")) {
        let fn0 = (if pairp(args) { xa_def_hdr_name(head(args)) } else { None });
        if (pairp(args).is_none() || fn0.is_none() || pairp(tail(args)).is_none()) {
            panic!("{}", "Sandbox improper list in code position");
        } else if al_truthy(&(xa_sb_std_or_int_name_p(fn0.to_string()))) {
            panic!("{}", "Sandbox forbids redefining stdlib/internal functions");
        } else {
            let hn0 = if pairp(head(args)) {
                xa_sb_check_decl_loop(vec![cons(head(args), (depth + 1))], (nodes + 1))
            } else {
                (nodes + 1)
            };
            let pn = xa_sb_check_typed_params(nth(1, args), depth, hn0);
            let rest = tail(tail(args));
            if al_truthy(&(xa_defun_has_ret_p(rest))) {
                let rn = xa_sb_check_decl_loop(vec![cons(nth(1, rest), (depth + 1))], pn);
                let pr = xa_sb_push_list_checked(tail(tail(rest)), (depth + 1), rem, rn);
                xa_sb_ast_loop(head(pr), tail(pr), ormult)
            } else {
                let pr = xa_sb_push_list_checked(rest, (depth + 1), rem, pn);
                xa_sb_ast_loop(head(pr), tail(pr), ormult)
            }
        }
    } else if (hn == "defvar") {
        if (pairp(args).is_none() || symbolp(head(args)).is_none()) {
            panic!("{}", "Sandbox improper list in code position");
        } else if al_truthy(&(xa_sb_std_or_int_name_p(head(args).to_string()))) {
            panic!("{}", "Sandbox forbids redefining stdlib/internal functions");
        } else {
            let pr = xa_sb_push_list_checked(tail(args), (depth + 1), rem, (nodes + 1));
            xa_sb_ast_loop(head(pr), tail(pr), ormult)
        }
    } else if ((hn == "defstruct") || (hn == "struct") || (hn == "data") || (hn == "type")) {
        if (pairp(args).is_none() ||
            (symbolp(head(args)).is_none() && (!(pairp(head(args)) && symbolp(head(head(args))))))) {
            panic!("{}", "Sandbox improper list in code position");
        } else {
            let tn0 = (if symbolp(head(args)) { head(args) } else { head(head(args)) });
            if al_truthy(&(xa_sb_std_or_int_name_p(tn0.to_string()))) {
                panic!("{}", "Sandbox forbids redefining stdlib/internal functions");
            } else {
                let _dok = (if (hn == "data") { xa_sb_check_data_vars(tail(args)) } else { true });
                let dpr = xa_sb_push_list_checked((if pairp(head(args)) { args } else { tail(args) }), (depth + 1), None, (nodes + 1));
                let nn = xa_sb_check_decl_loop(head(dpr), tail(dpr));
                xa_sb_ast_loop(rem, nn, ormult)
            }
        }
    } else {
        let pr = xa_sb_push_list_checked(args, (depth + 1), rem, nodes);
        xa_sb_ast_loop(head(pr), tail(pr), ormult)
    }
}

/// Explicit-stack sandbox AST validation driver enforcing max depth (128), max nodes (32,768), and match expansion caps.
pub fn xa_sb_ast_loop(stk: Val, nodes: Val, ormult: Val) -> Val {
    if (nodes > 32768) {
        panic!("{}", "Sandbox AST node limit exceeded");
    } else if stk.is_none() {
        nodes
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let node = head(top);
        let depth = tail(top);
        if (depth > 128) {
            panic!("{}", "Sandbox AST depth limit exceeded");
        } else if pairp(node).is_none() {
            xa_sb_ast_loop(rem, nodes, ormult)
        } else {
            let hd = head(node);
            if symbolp(hd) {
                xa_sb_ast_form(hd, string_downcase(hd.to_string()), tail(node), depth, rem, nodes, ormult)
            } else {
                let pr = xa_sb_push_list_checked(node, (depth + 1), rem, nodes);
                xa_sb_ast_loop(head(pr), tail(pr), ormult)
            }
        }
    }
}

/// Entry point validating raw user forms against all sandbox AST resource and redefinition invariants.
pub fn xa_sb_validate_ast(forms: Val) -> Val {
    let init = xa_sb_push_list_checked(forms, 0, None, 0);
    xa_sb_ast_loop(head(init), tail(init), 0)
}

/// Pushes expressions tagged with lexical bound-var set and top-level flag onto the `--pure` syntax check stack.
pub fn xa_pure_push_items(xs: Val, bnd: Val, istop: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else {
        xa_pure_push_items(tail(xs), bnd, istop, cons(vec![head(xs), bnd, istop], stk))
    }
}

/// Extracts parameter symbol names (from bare or typed specs) to extend lexical scope during `--pure` checking.
pub fn xa_pure_param_names(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let sym0 = (if pairp(p) { head(p) } else { p });
        let nacc = (if symbolp(sym0) { cons(sym0, acc) } else { acc });
        xa_pure_param_names(tail(ps), nacc)
    }
}

/// Queues parameter refinement predicates onto the `--pure` syntax check stack under the function's parameter scope.
pub fn xa_pure_push_param_preds(ps: Val, bnd: Val, stk: Val) -> Val {
    if ps.is_none() {
        stk
    } else {
        let p = head(ps);
        let ns = if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) {
            cons(vec![nth(2, p), bnd, None], stk)
        } else {
            stk
        };
        xa_pure_push_param_preds(tail(ps), bnd, ns)
    }
}

/// Queues `let`/`par-let` initializer RHSs under outer scope and body forms under the extended lexical scope.
pub fn xa_pure_push_let(bnds: Val, bnd: Val, body: Val, stk: Val, acc: Val) -> Val {
    if bnds.is_none() {
        xa_pure_push_items(body, xa_sym_set_add_list(acc, bnd), None, stk)
    } else {
        let b = head(bnds);
        if (pairp(b) && pairp(tail(b))) {
            let bv = xa_mac_bnd_var(b);
            let nacc = (if symbolp(bv) { cons(bv, acc) } else { acc });
            xa_pure_push_let(tail(bnds), bnd, body, cons(vec![nth(1, b), bnd, None], stk), nacc)
        } else {
            xa_pure_push_let(tail(bnds), bnd, body, stk, acc)
        }
    }
}

/// Queues `let*` initializer RHSs sequentially with incrementally extended lexical scope before checking the body.
pub fn xa_pure_push_letstar(bnds: Val, bnd: Val, body: Val, stk: Val) -> Val {
    if bnds.is_none() {
        xa_pure_push_items(body, bnd, None, stk)
    } else {
        let b = head(bnds);
        if (pairp(b) && pairp(tail(b))) {
            let bv = xa_mac_bnd_var(b);
            let nbnd = (if symbolp(bv) { xa_avl_put(bv.to_string(), true, bnd) } else { bnd });
            xa_pure_push_letstar(tail(bnds), nbnd, body, cons(vec![nth(1, b), bnd, None], stk))
        } else {
            xa_pure_push_letstar(tail(bnds), bnd, body, stk)
        }
    }
}

/// Queues all test and body subforms of `cond` clauses onto the `--pure` syntax check stack.
pub fn xa_pure_push_cond(cls: Val, bnd: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        let ns = (if pairp(cl) { xa_pure_push_items(cl, bnd, None, stk) } else { stk });
        xa_pure_push_cond(tail(cls), bnd, ns)
    }
}

/// Queues `case` clause body expressions for `--pure` syntax checking while skipping datum keys.
pub fn xa_pure_push_case(cls: Val, bnd: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        let ns = (if pairp(cl) { xa_pure_push_items(tail(cl), bnd, None, stk) } else { stk });
        xa_pure_push_case(tail(cls), bnd, ns)
    }
}

/// Queues `match`/`recv-match` clause guards, bodies, and `:after` timeouts with pattern-bound variables in scope.
pub fn xa_pure_push_match(cls: Val, bnd: Val, isrecv: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            xa_pure_push_match(tail(cls), bnd, isrecv, stk)
        } else {
            let pat = head(cl);
            let crest = tail(cl);
            if (al_truthy(&(isrecv)) &&
                pairp(pat) &&
                symbolp(head(pat)) &&
                (string_downcase(head(pat).to_string()) == ":after")) {
                let s1 = (if pairp(tail(pat)) { cons(vec![nth(1, pat), bnd, None], stk) } else { stk });
                xa_pure_push_match(tail(cls), bnd, isrecv, xa_pure_push_items(crest, bnd, None, s1))
            } else {
                let pvs = xa_mac_avl_vals_stk(vec![xa_mac_pat_flat_vars_loop(vec![pat], None, None, None)], None);
                let pbnd = xa_sym_set_add_list(pvs, bnd);
                let exprs = if (pairp(crest) && symbolp(head(crest)) && (string_downcase(head(crest).to_string()) == ":when")) {
                    tail(crest)
                } else {
                    crest
                };
                xa_pure_push_match(tail(cls), bnd, isrecv, xa_pure_push_items(exprs, pbnd, None, stk))
            }
        }
    }
}

/// Recognizes declarative top-level forms (`import`, `export`, `struct`, `data`, internal metas) skipped by
/// `--pure` checking.
pub fn xa_pure_top_skip_p(hn: Val) -> Val {
    (
        (hn == "import") ||
        (
            (hn == "export") ||
            (
                (hn == "extern-c") ||
                (
                    (hn == "export-c") ||
                    (
                        (hn == "defstruct") ||
                        (
                            (hn == "struct") ||
                            (
                                (hn == "data") ||
                                (
                                    (hn == "type") ||
                                    (
                                        (hn == "__xa_struct_meta") ||
                                        (
                                            (hn == "__xa_data_meta") ||
                                            ((hn == "__xa_type_meta") || ((hn == "__xa_newtype_meta") || (hn == "__xa_mod_priv_meta")))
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

/// Explicit-stack `--pure` syntax gate rejecting imperative forms (`defvar`, `setq`, `while`) and typed
/// `lambda`/`bind` params.
pub fn xa_pure_syntax_loop(stk: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let expr = nth(0, it);
        let bnd = nth(1, it);
        let istop = nth(2, it);
        if pairp(expr).is_none() {
            xa_pure_syntax_loop(rem)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_pure_syntax_loop(xa_pure_push_items(expr, bnd, None, rem))
            } else {
                let raw = hd.to_string();
                let hn = string_downcase(raw);
                if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xa_pure_syntax_loop(rem)
                } else if (hn == "quasiquote") {
                    if (pairp(args) && tail(args).is_none()) {
                        xa_pure_syntax_loop(cons(vec![xa_qq_expand_args(args), bnd, None], rem))
                    } else {
                        xa_pure_syntax_loop(rem)
                    }
                } else if (al_truthy(&(istop)) && (hn == "defmacro")) {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none() || pairp(tail(tail(args))).is_none()) {
                        xa_pure_syntax_loop(rem)
                    } else {
                        xa_pure_syntax_loop(xa_pure_push_items(tail(tail(args)), bnd, None, rem))
                    }
                } else if (al_truthy(&(istop)) && (hn == "module")) {
                    if (pairp(args) && pairp(tail(args))) {
                        xa_pure_syntax_loop(xa_pure_push_items(tail(args), bnd, true, rem))
                    } else {
                        xa_pure_syntax_loop(rem)
                    }
                } else if (al_truthy(&(istop)) && (hn == "__xa_mod_top")) {
                    if (pairp(args) && pairp(tail(args))) {
                        xa_pure_syntax_loop(cons(vec![nth(1, args), bnd, true], rem))
                    } else {
                        xa_pure_syntax_loop(rem)
                    }
                } else if (al_truthy(&(istop)) && al_truthy(&(xa_pure_top_skip_p(hn)))) {
                    xa_pure_syntax_loop(rem)
                } else if (hn == "defvar") {
                    panic!("{}", "Pure error: Alien is strictly pure; defvar is not supported");
                } else if (hn == "setq") {
                    panic!("{}", "Pure error: Alien is strictly pure; setq is not supported");
                } else if (hn == "while") {
                    panic!("{}", "Pure error: Alien is strictly pure; while is not supported");
                } else if ((hn == "defun") || (hn == "defun-local") || (hn == "def") || (hn == "def-")) {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none() || pairp(tail(tail(args))).is_none()) {
                        xa_pure_syntax_loop(rem)
                    } else {
                        let ps = nth(1, args);
                        let fntps = if pairp(head(args)) {
                            xa_str_list_to_avl(nth(2, xa_parse_fn_hdr(head(args), "Function error")), None)
                        } else {
                            None
                        };
                        let nbnd = xa_sym_set_add_list(xa_pure_param_names(ps, None), bnd);
                        let sig = xa_split_defun_sig(tail(tail(args)));
                        let s1 = xa_pure_push_items(nth(4, sig), nbnd, None, xa_pure_push_param_preds(ps, nbnd, rem));
                        let sp = if (al_truthy(&(head(sig))) && pairp(nth(1, sig))) {
                            xa_split_ret_refinement_tp(nth(1, sig), None, None, fntps)
                        } else {
                            cons(None, None)
                        };
                        let s2 = if tail(sp).is_none() {
                            s1
                        } else {
                            cons(vec![tail(sp), xa_avl_put("result", true, nbnd), None], s1)
                        };
                        xa_pure_syntax_loop(s2)
                    }
                } else if ((hn == "let") || (hn == "par-let")) {
                    if pairp(args).is_none() {
                        xa_pure_syntax_loop(rem)
                    } else if al_truthy(&(xa_proper_list_p(head(args)))) {
                        xa_pure_syntax_loop(xa_pure_push_let(head(args), bnd, tail(args), rem, None))
                    } else {
                        xa_pure_syntax_loop(xa_pure_push_items(args, bnd, None, rem))
                    }
                } else if (hn == "let*") {
                    if pairp(args).is_none() {
                        xa_pure_syntax_loop(rem)
                    } else {
                        xa_pure_syntax_loop(xa_pure_push_letstar(head(args), bnd, tail(args), rem))
                    }
                } else if ((hn == "mv-let") || (hn == "bind")) {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                        xa_pure_syntax_loop(rem)
                    } else {
                        let nbnd = xa_sym_set_add_list(xa_pure_param_names(xa_pure_id_chk(head(args)), None), bnd);
                        xa_pure_syntax_loop(cons(vec![nth(1, args), bnd, None], xa_pure_push_items(tail(tail(args)), nbnd, None, rem)))
                    }
                } else if (hn == "lambda") {
                    if pairp(args).is_none() {
                        xa_pure_syntax_loop(rem)
                    } else {
                        let _idok = xa_pure_id_chk(xa_ref_lam_strip_preds(head(args)));
                        let lh = xa_parse_lambda_hdr(args);
                        let _retok = if (al_truthy(&(nth(2, lh))) && al_truthy(&(xa_lam_ret_has_uniq_p(nth(3, lh))))) {
                            panic!("{}", "Type error: uniqueness annotation ! is not supported in lambda return type")
                        } else {
                            true
                        };
                        let nbnd = xa_sym_set_add_list(nth(1, lh), bnd);
                        xa_pure_syntax_loop(xa_pure_push_items(nth(4, lh), nbnd, None, rem))
                    }
                } else if (hn == "cond") {
                    xa_pure_syntax_loop(xa_pure_push_cond(args, bnd, rem))
                } else if (hn == "case") {
                    if pairp(args).is_none() {
                        xa_pure_syntax_loop(rem)
                    } else {
                        xa_pure_syntax_loop(cons(vec![head(args), bnd, None], xa_pure_push_case(tail(args), bnd, rem)))
                    }
                } else if (hn == "match") {
                    if pairp(args).is_none() {
                        xa_pure_syntax_loop(rem)
                    } else {
                        xa_pure_syntax_loop(cons(vec![head(args), bnd, None], xa_pure_push_match(tail(args), bnd, None, rem)))
                    }
                } else if (hn == "recv-match") {
                    xa_pure_syntax_loop(xa_pure_push_match(args, bnd, true, rem))
                } else {
                    xa_pure_syntax_loop(xa_pure_push_items(args, bnd, None, rem))
                }
            }
        }
    }
}

/// Reports whether any binder in a `lambda`/`bind`/`mv-let` binder list carries a `(var Type)` annotation.
pub fn xa_pure_typed_binder_p(ps: Val) -> Val {
    if pairp(ps) {
        if pairp(head(ps)) {
            true
        } else {
            xa_pure_typed_binder_p(tail(ps))
        }
    } else {
        None
    }
}

/// Tail-recursive validator for `lambda`/`bind`/`mv-let` binder lists accepting bare non-nil symbols or 2-elem `(sym Type)` without `!` unique types.
pub fn xa_pure_id_chk_loop(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if pairp(ps).is_none() {
        panic!("{}", "Malformed lambda/bind parameter specification");
    } else {
        let p = head(ps);
        if (symbolp(p) && p.is_none().is_none()) {
            xa_pure_id_chk_loop(tail(ps))
        } else if (pairp(p) &&
            al_truthy(&(xa_proper_list_p(p))) &&
            symbolp(head(p)) &&
            head(p).is_none().is_none() &&
            pairp(tail(p)) &&
            tail(tail(p)).is_none()) {
            if al_truthy(&(xa_type_is_unique_p(nth(1, p)))) {
                panic!("{}", "Type error: uniqueness annotation ! is not supported in lambda/bind (unique typed parameters are not supported)");
            } else {
                let _b = xa_bor_chk_lambda_param(nth(1, p));
                xa_pure_id_chk_loop(tail(ps))
            }
        } else {
            panic!("{}", "Malformed lambda/bind parameter specification");
        }
    }
}

/// Validates `lambda`/`bind`/`mv-let` binder lists, allowing optional 2-elem `(var Type)` annotations while rejecting `!` unique types and malformed binders.
pub fn xa_pure_id_chk(ps: Val) -> Val {
    let _ok = xa_pure_id_chk_loop(ps);
    ps
}

/// Post-alias-expansion twin of the `!` check in `xa-pure-id-chk-loop` for `lambda`/`bind`/`mv-let` binders, so a binder
/// typed through `(type UV (!vec i64))` is rejected at every optimization level (and on every target) with the same message.
pub fn xa_chk_binder_uniq_loop(ps: Val) -> Val {
    if pairp(ps).is_none() {
        true
    } else if (pairp(head(ps)) &&
        pairp(tail(head(ps))) &&
        al_truthy(&(xa_type_is_unique_p(nth(1, head(ps)))))) {
        panic!("{}", "Type error: uniqueness annotation ! is not supported in lambda/bind (unique typed parameters are not supported)");
    } else if (pairp(head(ps)) && pairp(tail(head(ps)))) {
        let _b = xa_bor_chk_lambda_param(nth(1, head(ps)));
        xa_chk_binder_uniq_loop(tail(ps))
    } else {
        xa_chk_binder_uniq_loop(tail(ps))
    }
}

/// Post-alias-expansion check rejecting `(values ...)` annotations on `lambda`/`bind`/`mv-let` binders even under
/// `--no-typecheck`.
pub fn xa_chk_binder_not_values_loop(ps: Val) -> Val {
    if pairp(ps).is_none() {
        true
    } else if (pairp(head(ps)) && pairp(tail(head(ps)))) {
        let _ok = xa_chk_not_values_type(nth(1, head(ps)));
        xa_chk_binder_not_values_loop(tail(ps))
    } else {
        xa_chk_binder_not_values_loop(tail(ps))
    }
}

/// Post-alias-expansion validation for `lambda` headers: rejects `!` unique parameter or return annotations and
/// `(values ...)` parameter annotations uniformly across optimization levels and `--no-typecheck`.
pub fn xa_chk_lam_hdr_types(lh: Val) -> Val {
    let ps = nth(0, lh);
    let _uq = xa_chk_binder_uniq_loop(ps);
    let _nv = xa_chk_binder_not_values_loop(ps);
    if (al_truthy(&(nth(2, lh))) && al_truthy(&(xa_lam_ret_has_uniq_p(nth(3, lh))))) {
        panic!("{}", "Type error: uniqueness annotation ! is not supported in lambda/bind");
    } else if al_truthy(&(nth(2, lh))) {
        xa_bor_chk_not_here(nth(3, lh))
    } else {
        true
    }
}

/// Entry point verifying that all user forms obey Alien's pure-functional syntax subset (`--pure`).
pub fn xa_check_pure_syntax(forms: Val) -> Val {
    xa_pure_syntax_loop(xa_pure_push_items(forms, None, true, None))
}

/// True when raw AST worklist `stk` holds a vector object, `__xa_vec_lit`, `__xa_qs`, or the empty symbol `||` (failing
/// closed to sandbox: quoted vectors compile as vectors, only quasiquote `__xa_qs` binders are admitted, and the sandbox
/// types `'||` as the singleton `sym:` that never widens to `sym`).
// local
fn xa_fev_has_veclit_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if vecp(x) {
            true
        } else if symbolp(x) {
            let s = string_downcase(x.to_string());
            if ((s == "__xa_vec_lit") || (s == "__xa_qs") || (s == "")) {
                true
            } else {
                xa_fev_has_veclit_p(rem)
            }
        } else if pairp(x) {
            xa_fev_has_veclit_p(cons(head(x), cons(tail(x), rem)))
        } else {
            xa_fev_has_veclit_p(rem)
        }
    }
}

/// Verify a quasiquote template is structurally valid (and contains no vector literals) before calling `xa-qq-expand-args`.
// local
fn xa_fev_qq_ok_p(stk: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let e = head(it);
        let d = tail(it);
        if vecp(e) {
            None
        } else if (!pairp(e)) {
            xa_fev_qq_ok_p(rem)
        } else {
            let hd = head(e);
            let tl = tail(e);
            if (symbolp(hd) && (string_downcase(hd.to_string()) == "__xa_vec_lit")) {
                None
            } else if (symbolp(hd) && (string_downcase(hd.to_string()) == "unquote")) {
                if (pairp(tl) && tail(tl).is_none()) {
                    if (d == 0) {
                        xa_fev_qq_ok_p(rem)
                    } else {
                        xa_fev_qq_ok_p(cons(cons(head(tl), al_wrap((d - 1))), rem))
                    }
                } else {
                    None
                }
            } else if (symbolp(hd) && (string_downcase(hd.to_string()) == "unquote-splicing")) {
                if (pairp(tl) && tail(tl).is_none() && (d > 0)) {
                    xa_fev_qq_ok_p(cons(cons(head(tl), al_wrap((d - 1))), rem))
                } else {
                    None
                }
            } else if (symbolp(hd) && (string_downcase(hd.to_string()) == "quasiquote")) {
                if (pairp(tl) && tail(tl).is_none()) {
                    xa_fev_qq_ok_p(cons(cons(head(tl), al_wrap((d + 1))), rem))
                } else {
                    None
                }
            } else if ((d == 0) &&
                pairp(hd) &&
                symbolp(head(hd)) &&
                (string_downcase(head(hd).to_string()) == "unquote-splicing")) {
                if (pairp(tail(hd)) && tail(tail(hd)).is_none()) {
                    xa_fev_qq_ok_p(cons(cons(tl, 0), rem))
                } else {
                    None
                }
            } else {
                xa_fev_qq_ok_p(cons(cons(hd, d), cons(cons(tl, d), rem)))
            }
        }
    }
}

/// Lower a `->>` pipeline `(x step1 ...)` into nested calls; returns `(t . lowered)` or `nil` on malformed step.
// local
fn xa_fev_thread_loop(cur: Val, steps: Val) -> Val {
    if steps.is_none() {
        cons(true, cur)
    } else {
        let st = head(steps);
        if (symbolp(st) && (!st.is_none()) && (!(al_eq(st, true)))) {
            xa_fev_thread_loop(vec![st, cur], tail(steps))
        } else if (pairp(st) && (xa_fev_plen(st, 0) >= 1)) {
            xa_fev_thread_loop(xa_append_fast(st, vec![cur]), tail(steps))
        } else {
            None
        }
    }
}

/// True when `hn` is a supported direct-host builtin and `argc` matches its exact arity.
// local
fn xa_fev_bi_arity_ok_p(hn: Val, argc: Val) -> Val {
    if al_truthy(&(xa_str_in(hn, "list", "append", "cat", "string-append"))) {
        true
    } else if al_truthy(&(xa_str_in(
        hn,
        "car",
        "cdr",
        "caar",
        "cadr",
        "cdar",
        "cddr",
        "reverse",
        "null",
        "not",
        "pairp",
        "symbolp",
        "stringp",
        "numberp",
        "f64p",
        "vecp",
        "str",
        "symbol-to-string",
        "sym",
        "string-to-symbol",
        "string-downcase",
        "len",
        "length",
        "string-length",
        "bytes-concat",
        "bytes-byte",
        "bytes-u32",
        "format-sexp",
        "error",
        "__xam_spl",
        "xa-std-proper-list-p"
    ))) {
        (argc == 1)
    } else if al_truthy(&(xa_str_in(
        hn,
        "cons",
        "nth",
        "eq",
        "equal",
        "member",
        "assoc",
        "char-code-at",
        "at",
        "byte",
        "fx+",
        "fx-",
        "fx*",
        "fx/",
        "fxmod",
        "fx=",
        "fx<",
        "fx>",
        "fx<=",
        "fx>=",
        "-",
        "/",
        "mod",
        "=",
        "<",
        ">",
        "<=",
        ">=",
        "__xam_mg",
        "__xam_len",
        "__xam_drop"
    ))) {
        (argc == 2)
    } else if ((hn == "+") || (hn == "*")) {
        (argc >= 2)
    } else if al_truthy(&(xa_str_in(hn, "sub", "substring", "string-find", "string-eq-at"))) {
        (argc == 3)
    } else {
        None
    }
}

/// True when every binding in a `let`/`let*` header is a plain `(sym init)` form (rejecting duplicate binders in `let`).
// local
fn xa_fev_let_bnds_ok_p(bs: Val, is_star: Val, seen: Val) -> Val {
    if bs.is_none() {
        true
    } else if (pairp(bs) &&
        pairp(head(bs)) &&
        (xa_fev_plen(head(bs), 0) == 2) &&
        symbolp(head(head(bs))) &&
        (!head(head(bs)).is_none()) &&
        (!(al_eq(head(head(bs)), true)))) {
        let bn = string_downcase(head(head(bs)).to_string());
        if ((al_truthy(&(xa_chk_bad_bind_p(bn, None))) && (!(bn == "__xa_qs"))) ||
            ((!al_truthy(&(is_star))) && seen.contains_key(bn))) {
            None
        } else {
            xa_fev_let_bnds_ok_p(tail(bs), is_star, (if al_truthy(&(is_star)) { seen } else { map_put(seen, bn, true) }))
        }
    } else {
        None
    }
}

/// Validate plain unannotated `lambda` parameter list into `(t . lowercase-symbols)`, or `nil` on invalid/duplicate params.
// local
fn xa_fev_lam_params_ok(ps: Val, seen: Val, acc: Val) -> Val {
    if ps.is_none() {
        cons(true, reverse(acc))
    } else if (pairp(ps) && symbolp(head(ps)) && (!head(ps).is_none()) && (!(al_eq(head(ps), true)))) {
        let bn = string_downcase(head(ps).to_string());
        if ((bn == "&rest") || al_truthy(&(xa_chk_bad_bind_p(bn, None))) || seen.contains_key(bn)) {
            None
        } else {
            xa_fev_lam_params_ok(tail(ps), map_put(seen, bn, true), cons(string_to_symbol(bn), acc))
        }
    } else {
        None
    }
}

/// Bind lowercase symbols `xs` into lowercase-string lexical scope map `lex` (allowing shadowing of outer names).
// local
fn xa_fev_shadow_names(xs: Val, lex: Val) -> Val {
    if xs.is_none() {
        lex
    } else {
        xa_fev_shadow_names(tail(xs), map_put(lex, head(xs).to_string(), true))
    }
}

/// Insert a list of lowercase variable names into lexical scope map `lex`, returning `nil` on duplicates.
// local
fn xa_fev_put_names(xs: Val, lex: Val) -> Val {
    if xs.is_none() {
        lex
    } else if lex.contains_key(head(xs)) {
        None
    } else {
        xa_fev_put_names(tail(xs), map_put(lex, head(xs), true))
    }
}

/// Record one atomic `case` datum key into `seen`, returning `nil` on duplicate or unsupported key so the sandbox handles it.
// local
fn xa_fev_case_add_atom(k: Val, seen: Val) -> Val {
    if (k.is_none() || pairp(k) || vecp(k)) {
        None
    } else if (symbolp(k) || numberp(k) || f64p(k) || stringp(k)) {
        let nk = (if symbolp(k) { string_to_symbol(string_downcase(k.to_string())) } else { k });
        if seen.contains_key(nk) {
            None
        } else {
            map_put(seen, nk, true)
        }
    } else {
        None
    }
}

/// Record a list of `case` datum keys into `seen`, returning updated `seen` or `nil` on duplicate/malformed key.
// local
fn xa_fev_case_add_list(ks: Val, seen: Val) -> Val {
    if ks.is_none() {
        seen
    } else if (!pairp(ks)) {
        None
    } else {
        let s1 = xa_fev_case_add_atom(head(ks), seen);
        if s1.is_none() {
            None
        } else {
            xa_fev_case_add_list(tail(ks), s1)
        }
    }
}

/// Validate one `case` clause key spec (atom, proper key list, or last-only `t`/`else`) and update duplicate-key set `seen`.
// local
fn xa_fev_case_key_add(k: Val, is_last: Val, seen: Val) -> Val {
    if k.is_none() {
        seen
    } else if (symbolp(k) && (al_eq(k, true) || (string_downcase(k.to_string()) == "else"))) {
        if al_truthy(&(is_last)) {
            seen
        } else {
            None
        }
    } else if pairp(k) {
        xa_fev_case_add_list(k, seen)
    } else {
        xa_fev_case_add_atom(k, seen)
    }
}

/// Pre-pass one expression for the direct host macro evaluator, lowering `quasiquote` and `->>`, normalizing variable and
/// call-head symbols to lowercase interned symbols, and checking bindings, shadowing, and exact arities; returns `(t . expr)` or `nil`.
// local
fn xa_fev_prep_ev(e: Val, lex: Val, harity: Val, kstk: Val) -> Val {
    if (e.is_none() || al_eq(e, true) || numberp(e) || f64p(e) || stringp(e)) {
        xa_fev_prep_co(e, harity, kstk)
    } else if symbolp(e) {
        let nm = string_downcase(e.to_string());
        if lex.contains_key(nm) {
            xa_fev_prep_co(string_to_symbol(nm), harity, kstk)
        } else {
            None
        }
    } else if (!pairp(e)) {
        None
    } else if ((!symbolp(head(e))) || head(e).is_none() || (xa_fev_plen(e, 0) < 1)) {
        None
    } else {
        let args = tail(e);
        let hn = string_downcase(head(e).to_string());
        let hd = string_to_symbol(hn);
        if (hn == "quote") {
            if (pairp(args) && tail(args).is_none() && (!al_truthy(&(xa_fev_has_veclit_p(vec![head(args)]))))) {
                xa_fev_prep_co(cons(sym("quote"), args), harity, kstk)
            } else {
                None
            }
        } else if (hn == "quasiquote") {
            if (pairp(args) && tail(args).is_none() && al_truthy(&(xa_fev_qq_ok_p(vec![cons(head(args), 0)])))) {
                xa_fev_prep_ev(xa_qq_expand_args(args), lex, harity, kstk)
            } else {
                None
            }
        } else if (hn == "->>") {
            if pairp(args) {
                let th = xa_fev_thread_loop(head(args), tail(args));
                if th.is_none() {
                    None
                } else {
                    xa_fev_prep_ev(tail(th), lex, harity, kstk)
                }
            } else {
                None
            }
        } else if (hn == "if") {
            let n = xa_fev_plen(args, 0);
            if ((n == 2) || (n == 3)) {
                xa_fev_prep_list(args, lex, harity, cons(vec![1, hd], kstk))
            } else {
                None
            }
        } else if ((hn == "and") || (hn == "or") || (hn == "progn")) {
            xa_fev_prep_list(args, lex, harity, cons(vec![1, hd], kstk))
        } else if ((hn == "let") || (hn == "let*")) {
            let is_st = (hn == "let*");
            if (pairp(args) &&
                pairp(tail(args)) &&
                al_truthy(&(xa_fev_let_bnds_ok_p(head(args), is_st, HashMap::new())))) {
                xa_fev_prep_bnds(head(args), None, tail(args), hd, lex, lex, is_st, harity, kstk)
            } else {
                None
            }
        } else if (hn == "cond") {
            xa_fev_prep_cond(args, None, hd, lex, harity, kstk)
        } else if (hn == "case") {
            if pairp(args) {
                xa_fev_prep_ev(head(args), lex, harity, cons(vec![4, hd, tail(args), lex], kstk))
            } else {
                None
            }
        } else if (hn == "lambda") {
            if (pairp(args) &&
                pairp(tail(args)) &&
                (!(symbolp(nth(1, args)) && (string_downcase((nth(1, args)).to_string()) == "->")))) {
                let pr = xa_fev_lam_params_ok(head(args), HashMap::new(), None);
                if pr.is_none() {
                    None
                } else {
                    let pnames = tail(pr);
                    let body = tail(args);
                    let b0 = (if tail(body).is_none() { head(body) } else { cons(sym("progn"), body) });
                    xa_fev_prep_ev(b0, xa_fev_shadow_names(pnames, lex), harity, cons(vec![7, hd, pnames], kstk))
                }
            } else {
                None
            }
        } else if lex.contains_key(hn) {
            xa_fev_prep_list(args, lex, harity, cons(vec![1, hd], kstk))
        } else if harity.contains_key(hn) {
            if (xa_fev_plen(args, 0) == harity.get(hn)) {
                xa_fev_prep_list(args, lex, harity, cons(vec![1, hd], kstk))
            } else {
                None
            }
        } else if al_truthy(&(xa_fev_bi_arity_ok_p(hn, xa_fev_plen(args, 0)))) {
            xa_fev_prep_list(args, lex, harity, cons(vec![1, hd], kstk))
        } else {
            None
        }
    }
}

/// Pre-pass a list of argument/body expressions under `lex` onto continuation stack `kstk`.
// local
fn xa_fev_prep_list(xs: Val, lex: Val, harity: Val, kstk: Val) -> Val {
    if xs.is_none() {
        xa_fev_prep_co(None, harity, kstk)
    } else {
        xa_fev_prep_ev(head(xs), lex, harity, cons(vec![0, None, tail(xs), lex], kstk))
    }
}

/// Pre-pass `let`/`let*` binding initializers then body expressions tracking static lexical bindings.
// local
fn xa_fev_prep_bnds(bs: Val, done: Val, body: Val, hd: Val, olex: Val, blex: Val, is_st: Val, harity: Val, kstk: Val) -> Val {
    if bs.is_none() {
        xa_fev_prep_list(body, blex, harity, cons(vec![2, hd, reverse(done)], kstk))
    } else {
        let b = head(bs);
        let bn = string_downcase(head(b).to_string());
        let ilev = (if al_truthy(&(is_st)) { blex } else { olex });
        xa_fev_prep_ev(nth(1, b), ilev, harity, cons(
            vec![3, hd, string_to_symbol(bn), done, tail(bs), body, olex, map_put(blex, bn, true), is_st],
            kstk
        ))
    }
}

/// Pre-pass `cond` clauses validating non-empty clauses and honoring lexical shadowing of `else`.
// local
fn xa_fev_prep_cond(cls: Val, done: Val, hd: Val, lex: Val, harity: Val, kstk: Val) -> Val {
    if cls.is_none() {
        xa_fev_prep_co(cons(hd, reverse(done)), harity, kstk)
    } else {
        let cl = head(cls);
        if (pairp(cl) && (xa_fev_plen(cl, 0) >= 1)) {
            let ct = head(cl);
            if (symbolp(ct) && (string_downcase(ct.to_string()) == "else") && (!lex.contains_key("else"))) {
                if tail(cl).is_none() {
                    None
                } else {
                    xa_fev_prep_list(tail(cl), lex, harity, cons(vec![1, sym("else")], cons(vec![5, hd, done, tail(cls), lex], kstk)))
                }
            } else {
                xa_fev_prep_list(cl, lex, harity, cons(vec![5, hd, done, tail(cls), lex], kstk))
            }
        } else {
            None
        }
    }
}

/// Pre-pass `case` clauses validating key specs (rejecting duplicates) and pre-passing clause body forms under `lex`.
// local
fn xa_fev_prep_case(cls: Val, done: Val, hd: Val, scrut: Val, lex: Val, harity: Val, seen: Val, kstk: Val) -> Val {
    if cls.is_none() {
        xa_fev_prep_co(cons(hd, cons(scrut, reverse(done))), harity, kstk)
    } else {
        let cl = head(cls);
        let rest = tail(cls);
        if (pairp(cl) && (xa_fev_plen(cl, 0) >= 2)) {
            let s1 = xa_fev_case_key_add(head(cl), rest.is_none(), seen);
            if s1.is_none() {
                None
            } else {
                xa_fev_prep_list(tail(cl), lex, harity, cons(vec![6, hd, scrut, head(cl), done, rest, lex, s1], kstk))
            }
        } else {
            None
        }
    }
}

/// Continuation dispatcher for `xa-fev-prep-ev`.
// local
fn xa_fev_prep_co(val: Val, harity: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        cons(true, val)
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let k = head(fr);
        if (k == 0) {
            let nd = cons(val, nth(1, fr));
            let td = nth(2, fr);
            if td.is_none() {
                xa_fev_prep_co(reverse(nd), harity, rem)
            } else {
                xa_fev_prep_ev(head(td), nth(3, fr), harity, cons(vec![0, nd, tail(td), nth(3, fr)], rem))
            }
        } else if (k == 1) {
            xa_fev_prep_co(cons(nth(1, fr), val), harity, rem)
        } else if (k == 2) {
            xa_fev_prep_co(cons(nth(1, fr), cons(nth(2, fr), val)), harity, rem)
        } else if (k == 3) {
            xa_fev_prep_bnds(nth(4, fr), cons(vec![nth(2, fr), val], nth(3, fr)), nth(5, fr), nth(1, fr), nth(6, fr), nth(7, fr), nth(8, fr), harity, rem)
        } else if (k == 4) {
            xa_fev_prep_case(nth(2, fr), None, nth(1, fr), val, nth(3, fr), harity, HashMap::new(), rem)
        } else if (k == 5) {
            xa_fev_prep_cond(nth(3, fr), cons(val, nth(2, fr)), nth(1, fr), nth(4, fr), harity, rem)
        } else if (k == 6) {
            xa_fev_prep_case(nth(5, fr), cons(cons(nth(3, fr), val), nth(4, fr)), nth(1, fr), nth(2, fr), nth(6, fr), harity, nth(7, fr), rem)
        } else {
            xa_fev_prep_co(vec![nth(1, fr), nth(2, fr), val], harity, rem)
        }
    }
}

/// Wrap base type tag `ty` in `d` nested `(list-of ...)` constructors.
// local
fn xa_fev_wrap_list_ty(ty: Val, d: i64) -> Val {
    if (d <= 0) {
        ty
    } else {
        xa_fev_wrap_list_ty(cons(sym("list-of"), ty), al_wrap((d - 1)))
    }
}

/// Tail-recursive parser for scalar/list or nested `(list T)` type annotations (up to depth 4), else `nil`.
// local
fn xa_fev_scalar_ty_loop(rawt: Val, d: i64) -> Val {
    if (symbolp(rawt) && (!rawt.is_none())) {
        let s = string_downcase(rawt.to_string());
        if ((s == "i64") || (s == "str") || (s == "bool") || (s == "sym") || (s == "any") || (s == "list")) {
            xa_fev_wrap_list_ty(s, d)
        } else {
            None
        }
    } else if ((d < 4) &&
        pairp(rawt) &&
        (xa_fev_plen(rawt, 0) == 2) &&
        symbolp(head(rawt)) &&
        (string_downcase(head(rawt).to_string()) == "list")) {
        xa_fev_scalar_ty_loop(nth(1, rawt), al_wrap((d + 1)))
    } else {
        None
    }
}

/// Normalize a simple scalar/list or nested `(list T)` type annotation to a tag, else `nil`.
// local
fn xa_fev_scalar_ty(rawt: Val) -> Val {
    xa_fev_scalar_ty_loop(rawt, 0)
}

/// Parse helper parameter specs (bare symbols or 2-elem `(sym ScalarType)`) into `(names . tys)`, else `nil`.
// local
fn xa_fev_parse_hparams(ps: Val, nacc: Val, tacc: Val) -> Val {
    if ps.is_none() {
        cons(reverse(nacc), reverse(tacc))
    } else if (!pairp(ps)) {
        None
    } else {
        let p = head(ps);
        if (symbolp(p) &&
            (!p.is_none()) &&
            (!(al_eq(p, true))) &&
            (!(string_downcase(p.to_string()) == "&rest"))) {
            let bn = string_downcase(p.to_string());
            if al_truthy(&(xa_chk_bad_bind_p(bn, None))) {
                None
            } else {
                xa_fev_parse_hparams(tail(ps), cons(bn, nacc), cons(None, tacc))
            }
        } else if (pairp(p) &&
            (xa_fev_plen(p, 0) == 2) &&
            symbolp(head(p)) &&
            (!head(p).is_none()) &&
            (!(al_eq(head(p), true)))) {
            let bn = string_downcase(head(p).to_string());
            let ty = xa_fev_scalar_ty(nth(1, p));
            if (ty.is_none() || al_truthy(&(xa_chk_bad_bind_p(bn, None)))) {
                None
            } else {
                xa_fev_parse_hparams(tail(ps), cons(bn, nacc), cons(ty, tacc))
            }
        } else {
            None
        }
    }
}

/// True when helper form head `hhd` is a type/data/struct declaration ignored unless its ops are actually called.
// local
fn xa_fev_type_decl_p(hhd: Val) -> Val {
    ((hhd == "struct") || ((hhd == "defstruct") || ((hhd == "data") || (hhd == "type"))))
}

/// Collect eligible helper names and exact arities into `harity`, recording struct/data generated ops as `-1`
/// (so any call fails closed to sandbox) and returning `nil` on duplicate or malformed helpers.
// local
fn xa_fev_collect_hnames(helpers: Val, harity: Val) -> Val {
    if (helpers.is_none() || harity.is_none()) {
        harity
    } else {
        let hf = head(helpers);
        if (pairp(hf) && symbolp(head(hf))) {
            let hhd = string_downcase(head(hf).to_string());
            if al_truthy(&(xa_fev_type_decl_p(hhd))) {
                xa_fev_collect_hnames(tail(helpers), xa_umac_fev_add_tdecl(hhd, hf, harity))
            } else if ((xa_fev_plen(hf, 0) >= 4) &&
                symbolp(nth(1, hf)) &&
                (!((nth(1, hf)).is_none())) &&
                ((hhd == "def") || (hhd == "defun") || (hhd == "def-") || (hhd == "defun-local"))) {
                let hnm = string_downcase((nth(1, hf)).to_string());
                let np = xa_fev_plen(nth(2, hf), 0);
                if ((np < 0) || harity.contains_key(hnm)) {
                    None
                } else {
                    xa_fev_collect_hnames(tail(helpers), map_put(harity, hnm, np))
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when any helper parameter type list contains an explicit non-nil type annotation.
// local
fn xa_fev_any_ty_p(tys: Val) -> Val {
    if tys.is_none() {
        None
    } else if (!head(tys).is_none()) {
        true
    } else {
        xa_fev_any_ty_p(tail(tys))
    }
}

/// Convert a list of lowercase string names to interned symbols for zero-alloc symbol-keyed `xa-fev-eval` envs.
// local
fn xa_fev_strs_to_syms(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_fev_strs_to_syms(tail(xs), cons(string_to_symbol(head(xs)), acc))
    }
}

/// Index eligible pure helpers into `(fn-map . has-typed-p)`, checking lexical scope, arity, and rejecting vector literals.
// local
fn xa_fev_index_helpers(helpers: Val, harity: Val, fn_map: Val, typed_p: Val) -> Val {
    if helpers.is_none() {
        cons(fn_map, typed_p)
    } else {
        let hf = head(helpers);
        let hhd = string_downcase(head(hf).to_string());
        if al_truthy(&(xa_fev_type_decl_p(hhd))) {
            xa_fev_index_helpers(tail(helpers), harity, fn_map, typed_p)
        } else {
            let hnm = string_downcase((nth(1, hf)).to_string());
            let pinfo = xa_fev_parse_hparams(nth(2, hf), None, None);
            let lex0 = (if pinfo.is_none() { None } else { xa_fev_put_names(head(pinfo), HashMap::new()) });
            let sig = xa_split_defun_sig(tail(tail(tail(hf))));
            let cs = xa_split_defun_contracts(nth(4, sig), None, None, None);
            let rty = (if al_truthy(&(head(sig))) { xa_fev_scalar_ty(nth(1, sig)) } else { sym("none") });
            let body = nth(4, sig);
            if (lex0.is_none() ||
                rty.is_none() ||
                al_truthy(&(nth(2, sig))) ||
                al_truthy(&(xa_fev_has_veclit_p(body))) ||
                (!((nth(0, cs)).is_none())) ||
                (!((nth(1, cs)).is_none())) ||
                (!((nth(2, cs)).is_none())) ||
                body.is_none()) {
                None
            } else {
                let b0 = (if tail(body).is_none() { head(body) } else { cons(sym("progn"), body) });
                let bp = xa_fev_prep_ev(b0, lex0, harity, None);
                if bp.is_none() {
                    None
                } else {
                    let rty1 = (if al_eq(rty, sym("none")) { None } else { rty });
                    xa_fev_index_helpers(tail(helpers), harity, map_put(fn_map, string_to_symbol(hnm), vec![xa_fev_strs_to_syms(head(pinfo), None), tail(pinfo), rty1, tail(bp)]), if al_truthy(&(typed_p)) {
                        typed_p
                    } else {
                        (if (!rty1.is_none()) { true } else { xa_fev_any_ty_p(tail(pinfo)) })
                    })
                }
            }
        }
    }
}

/// Lower symbolic names in a `defmacro` fixed parameter list to lowercase strings.
// local
fn xa_fev_sym_names(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_fev_sym_names(tail(xs), cons(string_downcase(head(xs).to_string()), acc))
    }
}

/// Index eligible ready `defmacro` definitions into `mac-map`, rejecting empty macro names and vector literals.
// local
fn xa_fev_index_macros(ready: Val, harity: Val, mac_map: Val) -> Val {
    if ready.is_none() {
        mac_map
    } else {
        let mf = head(ready);
        let mname = string_downcase((nth(1, mf)).to_string());
        let ps = xa_umac_parse_params_loop(nth(2, mf), None, None, mname);
        let fixed = xa_fev_sym_names(head(ps), None);
        let rname = (if tail(ps).is_none() { None } else { string_downcase(tail(ps).to_string()) });
        let lex0 = xa_fev_put_names(fixed, if rname.is_none() {
            map_put(HashMap::new(), "__xam_mid", true)
        } else {
            map_put(map_put(HashMap::new(), "__xam_mid", true), rname, true)
        });
        let raw_body = tail(tail(tail(mf)));
        let b0 = (if tail(raw_body).is_none() { head(raw_body) } else { cons(sym("progn"), raw_body) });
        let b1 = xa_umac_rw_gs_eval(b0, None, 0, None);
        let bp = if ((mname.len() == 0) || lex0.is_none() || al_truthy(&(xa_fev_has_veclit_p(raw_body)))) {
            None
        } else {
            xa_fev_prep_ev(b1, lex0, harity, None)
        };
        if bp.is_none() {
            None
        } else {
            xa_fev_index_macros(tail(ready), harity, map_put(mac_map, mname, vec![
                xa_fev_strs_to_syms(fixed, None),
                (if rname.is_none() { None } else { string_to_symbol(rname) }),
                xa_fev_plen(fixed, 0),
                tail(bp)
            ]))
        }
    }
}

/// True when static type `act` is compatible with declared target type `exp` under Alien gradual typing.
/// True when static type `ty` is a `lambda` function descriptor `('fn arity . ret)`.
// local
fn xa_fev_fn_ty_p(ty: Val) -> Val {
    (pairp(ty) && al_eq(head(ty), sym("fn")))
}

/// Check whether actual static type `act` is compatible with expected `exp` (treating `"lam-p"` like `"any"` for builtins).
// local
fn xa_fev_ty_compat_p(act: Val, exp: Val) -> Val {
    if (exp.is_none() ||
        (exp == "any") ||
        (act == "any") ||
        (act == "lam-p") ||
        (act == "bot") ||
        (act == exp)) {
        true
    } else if ((act == "nil") &&
        ((exp == "bool") || (exp == "list") || (pairp(exp) && al_eq(head(exp), sym("list-of"))))) {
        true
    } else if ((act == "pair") && (exp == "list")) {
        true
    } else if (pairp(act) && al_eq(head(act), sym("list-of")) && (exp == "list")) {
        true
    } else {
        None
    }
}

/// Check helper-call argument types `atys` against `ptys`, rejecting unannotated lambda parameters (`"lam-p"`) into
/// concrete typed helper parameters so dead-branch call mismatches fall back to the sandbox compiler.
// local
fn xa_fev_tchk_uargs_p(atys: Val, ptys: Val) -> Val {
    if (atys.is_none() && ptys.is_none()) {
        true
    } else if (atys.is_none() || ptys.is_none()) {
        None
    } else if ((head(atys) == "lam-p") && (!head(ptys).is_none()) && (!(head(ptys) == "any"))) {
        None
    } else if al_truthy(&(xa_fev_ty_compat_p(head(atys), head(ptys)))) {
        xa_fev_tchk_uargs_p(tail(atys), tail(ptys))
    } else {
        None
    }
}

/// Join two branch static types conservatively, preserving `"lam-p"` polymorphism taint as `"unk"` when mixed.
// local
fn xa_fev_ty_join(t1: Val, t2: Val) -> Val {
    if (t1 == "bot") {
        t2
    } else if (t2 == "bot") {
        t1
    } else if (t1 == t2) {
        t1
    } else if ((t1 == "unk") || (t2 == "unk") || (t1 == "lam-p") || (t2 == "lam-p")) {
        "unk"
    } else if (((t1 == "pair") || (t1 == "list") || (pairp(t1) && al_eq(head(t1), sym("list-of")))) &&
        ((t2 == "pair") || (t2 == "list") || (pairp(t2) && al_eq(head(t2), sym("list-of"))))) {
        "list"
    } else if ((t1 == "nil") &&
        ((t2 == "bool") || (t2 == "list") || (pairp(t2) && al_eq(head(t2), sym("list-of"))))) {
        t2
    } else if ((t2 == "nil") &&
        ((t1 == "bool") || (t1 == "list") || (pairp(t1) && al_eq(head(t1), sym("list-of"))))) {
        t1
    } else {
        "any"
    }
}

/// Join a list of branch static types conservatively into `acc`.
// local
fn xa_fev_ty_join_all(ts: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else {
        xa_fev_ty_join_all(tail(ts), xa_fev_ty_join(acc, head(ts)))
    }
}

/// Check every argument type in `atys` against helper parameter types `ptys`.
// local
fn xa_fev_tchk_args_p(atys: Val, ptys: Val) -> Val {
    if (atys.is_none() && ptys.is_none()) {
        true
    } else if (atys.is_none() || ptys.is_none()) {
        None
    } else if al_truthy(&(xa_fev_ty_compat_p(head(atys), head(ptys)))) {
        xa_fev_tchk_args_p(tail(atys), tail(ptys))
    } else {
        None
    }
}

/// Check every argument type in `atys` against a uniform expected type `exp`.
// local
fn xa_fev_tchk_all_p(atys: Val, exp: Val) -> Val {
    if atys.is_none() {
        true
    } else if al_truthy(&(xa_fev_ty_compat_p(head(atys), exp))) {
        xa_fev_tchk_all_p(tail(atys), exp)
    } else {
        None
    }
}

/// Static result type for list/pair accessors (`car`/`cdr`/`caar`/`cadr`/`cdar`/`cddr`) preserving `(list T)` element types
/// and tainting unannotated lambda parameters (`"lam-p"`) as `"unk"` so polymorphic dead-branch mismatches fall back.
// local
fn xa_fev_bi_list_acc(hn: Val, ty: Val) -> Val {
    if (ty == "lam-p") {
        "unk"
    } else if (ty == "unk") {
        "unk"
    } else if (pairp(ty) && al_eq(head(ty), sym("list-of"))) {
        let el = tail(ty);
        if ((hn == "car") || (hn == "cadr")) {
            el
        } else if ((hn == "cdr") || (hn == "cddr")) {
            ty
        } else if (hn == "caar") {
            if (pairp(el) && al_eq(head(el), sym("list-of"))) {
                tail(el)
            } else if ((el == "any") || (el == "list") || (el == "pair") || (el == "bot")) {
                "any"
            } else {
                None
            }
        } else {
            if (pairp(el) && al_eq(head(el), sym("list-of"))) {
                el
            } else if ((el == "any") || (el == "list") || (el == "pair") || (el == "bot")) {
                "any"
            } else {
                None
            }
        }
    } else if ((ty == "any") || (ty == "list") || (ty == "pair") || (ty == "nil") || (ty == "bot")) {
        "any"
    } else {
        None
    }
}

/// Static type check + result type for builtin `hn` applied to `atys`; returns type string or `nil` on mismatch.
// local
fn xa_fev_bi_tchk(hn: Val, atys: Val) -> Val {
    if (hn == "error") {
        "bot"
    } else if al_truthy(&(xa_str_in(hn, "cat", "string-append", "string-downcase"))) {
        if al_truthy(&(xa_fev_tchk_all_p(atys, "str"))) {
            "str"
        } else {
            None
        }
    } else if al_truthy(&(xa_str_in(hn, "sub", "substring"))) {
        if al_truthy(&(xa_fev_tchk_args_p(atys, vec!["str", "i64", "i64"]))) {
            "str"
        } else {
            None
        }
    } else if (hn == "string-find") {
        if al_truthy(&(xa_fev_tchk_args_p(atys, vec!["str", "str", "i64"]))) {
            "i64"
        } else {
            None
        }
    } else if (hn == "string-eq-at") {
        if al_truthy(&(xa_fev_tchk_args_p(atys, vec!["str", "i64", "str"]))) {
            "bool"
        } else {
            None
        }
    } else if al_truthy(&(xa_str_in(hn, "char-code-at", "byte"))) {
        if al_truthy(&(xa_fev_tchk_args_p(atys, vec!["str", "i64"]))) {
            "i64"
        } else {
            None
        }
    } else if (hn == "string-length") {
        if al_truthy(&(xa_fev_tchk_args_p(atys, vec!["str"]))) {
            "i64"
        } else {
            None
        }
    } else if al_truthy(&(xa_str_in(hn, "len", "length"))) {
        if al_truthy(&(xa_fev_fn_ty_p(head(atys)))) {
            None
        } else {
            "i64"
        }
    } else if (hn == "at") {
        if ((!al_truthy(&(xa_fev_fn_ty_p(head(atys))))) &&
            al_truthy(&(xa_fev_ty_compat_p(nth(1, atys), "i64")))) {
            let a0 = head(atys);
            if (a0 == "str") {
                "i64"
            } else if (pairp(a0) && al_eq(head(a0), sym("list-of"))) {
                tail(a0)
            } else if ((a0 == "unk") || (a0 == "lam-p")) {
                "unk"
            } else {
                "any"
            }
        } else {
            None
        }
    } else if al_truthy(&(xa_str_in(hn, "str", "format-sexp"))) {
        "str"
    } else if (hn == "symbol-to-string") {
        if al_truthy(&(xa_fev_tchk_args_p(atys, vec!["sym"]))) {
            "str"
        } else {
            None
        }
    } else if al_truthy(&(xa_str_in(hn, "bytes-byte", "bytes-u32"))) {
        if al_truthy(&(xa_fev_tchk_args_p(atys, vec!["i64"]))) {
            "str"
        } else {
            None
        }
    } else if (hn == "bytes-concat") {
        if al_truthy(&(xa_fev_tchk_args_p(atys, vec!["list"]))) {
            "str"
        } else {
            None
        }
    } else if al_truthy(&(xa_str_in(hn, "sym", "string-to-symbol"))) {
        "sym"
    } else if al_truthy(&(xa_str_in(hn, "fx+", "fx-", "fx*", "fx/", "fxmod", "-", "/", "mod"))) {
        if al_truthy(&(xa_fev_tchk_args_p(atys, vec!["i64", "i64"]))) {
            "i64"
        } else {
            None
        }
    } else if ((hn == "+") || (hn == "*")) {
        if al_truthy(&(xa_fev_tchk_all_p(atys, "i64"))) {
            "i64"
        } else {
            None
        }
    } else if al_truthy(&(xa_str_in(hn, "fx=", "fx<", "fx>", "fx<=", "fx>=", "=", "<", ">", "<=", ">="))) {
        if al_truthy(&(xa_fev_tchk_args_p(atys, vec!["i64", "i64"]))) {
            "bool"
        } else {
            None
        }
    } else if al_truthy(&(xa_str_in(
        hn,
        "null",
        "not",
        "pairp",
        "symbolp",
        "stringp",
        "numberp",
        "f64p",
        "vecp",
        "eq",
        "equal",
        "xa-std-proper-list-p"
    ))) {
        "bool"
    } else if (hn == "nth") {
        if al_truthy(&(xa_fev_ty_compat_p(head(atys), "i64"))) {
            let a1 = nth(1, atys);
            if (pairp(a1) && al_eq(head(a1), sym("list-of"))) {
                tail(a1)
            } else if ((a1 == "unk") || (a1 == "lam-p")) {
                "unk"
            } else {
                "any"
            }
        } else {
            None
        }
    } else if al_truthy(&(xa_str_in(hn, "car", "cdr", "caar", "cadr", "cdar", "cddr"))) {
        xa_fev_bi_list_acc(hn, head(atys))
    } else if (hn == "__xam_mg") {
        if al_truthy(&(xa_fev_tchk_args_p(atys, vec!["i64", "str"]))) {
            "sym"
        } else {
            None
        }
    } else if (hn == "__xam_len") {
        if al_truthy(&(xa_fev_ty_compat_p(nth(1, atys), "i64"))) {
            "i64"
        } else {
            None
        }
    } else if (hn == "__xam_drop") {
        if al_truthy(&(xa_fev_ty_compat_p(head(atys), "i64"))) {
            "any"
        } else {
            None
        }
    } else if (hn == "reverse") {
        let a0 = head(atys);
        if (pairp(a0) && al_eq(head(a0), sym("list-of"))) {
            a0
        } else {
            "list"
        }
    } else if (hn == "list") {
        "list"
    } else if (hn == "cons") {
        "pair"
    } else {
        "any"
    }
}

/// Tail-recursive conservative static type checker over pre-passed expressions (invoked only when typed helpers exist
/// so dead-branch call/return mismatches fall back cleanly to the sandbox compiler).
// local
fn xa_fev_tchk_ev(e: Val, tenv: Val, fn_map: Val, req: Val, kstk: Val) -> Val {
    if e.is_none() {
        xa_fev_tchk_co("nil", fn_map, req, kstk)
    } else if al_eq(e, true) {
        xa_fev_tchk_co("bool", fn_map, req, kstk)
    } else if f64p(e) {
        xa_fev_tchk_co("f64", fn_map, req, kstk)
    } else if numberp(e) {
        xa_fev_tchk_co({
            let d = xa_typ_int_lit_type(e);
            if (d == 1) {
                "i64"
            } else if ((d == 0) || (d == "i64b")) {
                "any"
            } else {
                "int"
            }
        }, fn_map, req, kstk)
    } else if stringp(e) {
        xa_fev_tchk_co("str", fn_map, req, kstk)
    } else if symbolp(e) {
        xa_fev_tchk_co({
            let v = tenv.get(e);
            if v.is_none() {
                "any"
            } else {
                v
            }
        }, fn_map, req, kstk)
    } else {
        let hd = head(e);
        let args = tail(e);
        if al_eq(hd, sym("quote")) {
            let q = head(args);
            xa_fev_tchk_co((if (pairp(req) && al_eq(head(req), sym("list-of")) && (xa_fev_val_ty_fuel(q, req, 65536) > 0)) { req } else { (if q.is_none() { "nil" } else { (if al_eq(q, true) { "bool" } else { (if symbolp(q) { "sym" } else { (if stringp(q) { "str" } else { (if f64p(q) { "f64" } else { (if numberp(q) { {
                let d = xa_typ_int_lit_type(q);
                if (d == 1) {
                    "i64"
                } else if ((d == 0) || (d == "i64b")) {
                    "any"
                } else {
                    "int"
                }
            } } else { (if pairp(q) { "list" } else { "any" }) }) }) }) }) }) }) }), fn_map, req, kstk)
        } else if al_eq(hd, sym("lambda")) {
            let pnames = head(args);
            let body = nth(1, args);
            xa_fev_tchk_ev(body, xa_fev_tchk_lam_penv(pnames, tenv), fn_map, None, cons(vec![12, xa_fev_plen(pnames, 0), req], kstk))
        } else if al_eq(hd, sym("if")) {
            xa_fev_tchk_ev(head(args), tenv, fn_map, None, cons(
                vec![0, nth(1, args), (if pairp(tail(tail(args))) { nth(2, args) } else { None }), tenv, req],
                kstk
            ))
        } else if al_eq(hd, sym("progn")) {
            xa_fev_tchk_seq(args, tenv, fn_map, req, kstk)
        } else if (al_eq(hd, sym("and")) || al_eq(hd, sym("or"))) {
            if args.is_none() {
                xa_fev_tchk_co("bool", fn_map, req, kstk)
            } else {
                xa_fev_tchk_list(args, tenv, fn_map, cons(vec![7, al_eq(hd, sym("or")), req], kstk))
            }
        } else if (al_eq(hd, sym("let")) || al_eq(hd, sym("let*"))) {
            let bs = head(args);
            let body = tail(args);
            if bs.is_none() {
                xa_fev_tchk_seq(body, tenv, fn_map, req, kstk)
            } else {
                xa_fev_tchk_ev(nth(1, head(bs)), tenv, fn_map, None, cons(vec![2, head(head(bs)), tail(bs), body, tenv, tenv, al_eq(hd, sym("let*")), req], kstk))
            }
        } else if al_eq(hd, sym("cond")) {
            if args.is_none() {
                xa_fev_tchk_co("nil", fn_map, req, kstk)
            } else {
                xa_fev_tchk_cond(args, "bot", None, tenv, fn_map, req, kstk)
            }
        } else if al_eq(hd, sym("case")) {
            xa_fev_tchk_ev(head(args), tenv, fn_map, None, cons(vec![4, tail(args), tenv, req], kstk))
        } else if tenv.contains_key(hd) {
            let tv = tenv.get(hd);
            if ((tv == "any") || (tv == "lam-p")) {
                if args.is_none() {
                    xa_fev_tchk_co("any", fn_map, req, kstk)
                } else {
                    xa_fev_tchk_list(args, tenv, fn_map, cons(vec![13, "any", req], kstk))
                }
            } else if (pairp(tv) && al_eq(head(tv), sym("fn")) && (head(tail(tv)) == xa_fev_plen(args, 0))) {
                let rt0 = tail(tail(tv));
                let rt = (if (rt0 == "lam-p") { "unk" } else { rt0 });
                if args.is_none() {
                    xa_fev_tchk_co(rt, fn_map, req, kstk)
                } else {
                    xa_fev_tchk_list(args, tenv, fn_map, cons(vec![13, rt, req], kstk))
                }
            } else {
                None
            }
        } else if args.is_none() {
            xa_fev_tchk_call(hd, None, fn_map, req, kstk)
        } else {
            xa_fev_tchk_list(args, tenv, fn_map, cons(vec![6, hd, req], kstk))
        }
    }
}

/// Type-check a sequence of body expressions, enforcing `req` only on the tail expression.
// local
fn xa_fev_tchk_seq(xs: Val, tenv: Val, fn_map: Val, req: Val, kstk: Val) -> Val {
    if xs.is_none() {
        xa_fev_tchk_co("nil", fn_map, req, kstk)
    } else if tail(xs).is_none() {
        xa_fev_tchk_ev(head(xs), tenv, fn_map, req, kstk)
    } else {
        xa_fev_tchk_ev(head(xs), tenv, fn_map, None, cons(vec![8, tail(xs), tenv, req], kstk))
    }
}

/// Type-check a list of expressions under `tenv`, delivering reversed types to `kstk`.
// local
fn xa_fev_tchk_list(xs: Val, tenv: Val, fn_map: Val, kstk: Val) -> Val {
    if xs.is_none() {
        xa_fev_tchk_co(None, fn_map, None, kstk)
    } else {
        xa_fev_tchk_ev(head(xs), tenv, fn_map, None, cons(vec![5, None, tail(xs), tenv], kstk))
    }
}

/// Type-check `cond` clauses, checking each clause body against `req` and accounting for implicit nil fallthrough.
// local
fn xa_fev_tchk_cond(cls: Val, acc_ty: Val, has_def: Val, tenv: Val, fn_map: Val, req: Val, kstk: Val) -> Val {
    if cls.is_none() {
        if ((!al_truthy(&(has_def))) &&
            (!req.is_none()) &&
            (!(al_truthy(&(xa_fev_ty_compat_p("nil", req)))))) {
            None
        } else {
            xa_fev_tchk_co(if al_truthy(&(has_def)) {
                (if (acc_ty == "bot") { "nil" } else { acc_ty })
            } else {
                xa_fev_ty_join(acc_ty, "nil")
            }, fn_map, req, kstk)
        }
    } else {
        let cl = head(cls);
        let ct = head(cl);
        let cb = tail(cl);
        if (al_eq(ct, sym("else")) && (!tenv.contains_key(sym("else")))) {
            xa_fev_tchk_seq(cb, tenv, fn_map, req, cons(vec![3, tail(cls), acc_ty, true, tenv, req], kstk))
        } else {
            xa_fev_tchk_ev(ct, tenv, fn_map, None, cons(
                vec![
                    9,
                    cb,
                    tail(cls),
                    acc_ty,
                    (if al_truthy(&(has_def)) { has_def } else { al_eq(ct, true) }),
                    tenv,
                    req
                ],
                kstk
            ))
        }
    }
}

/// Type-check `case` clause bodies against `req` and account for implicit nil fallthrough when no default clause exists.
// local
fn xa_fev_tchk_case(cls: Val, acc_ty: Val, has_def: Val, tenv: Val, fn_map: Val, req: Val, kstk: Val) -> Val {
    if cls.is_none() {
        if ((!al_truthy(&(has_def))) &&
            (!req.is_none()) &&
            (!(al_truthy(&(xa_fev_ty_compat_p("nil", req)))))) {
            None
        } else {
            xa_fev_tchk_co(if al_truthy(&(has_def)) {
                (if (acc_ty == "bot") { "nil" } else { acc_ty })
            } else {
                xa_fev_ty_join(acc_ty, "nil")
            }, fn_map, req, kstk)
        }
    } else {
        let cl = head(cls);
        let ck = head(cl);
        let def_p = if al_truthy(&(has_def)) {
            has_def
        } else {
            (symbolp(ck) && (al_eq(ck, true) || (string_downcase(ck.to_string()) == "else")))
        };
        xa_fev_tchk_seq(tail(cl), tenv, fn_map, req, cons(vec![10, tail(cls), acc_ty, def_p, tenv, req], kstk))
    }
}

/// Verify call `(hd . atys)` against helper signature or builtin table.
// local
fn xa_fev_tchk_call(hd: Val, atys: Val, fn_map: Val, req: Val, kstk: Val) -> Val {
    if fn_map.contains_key(hd) {
        let hf = fn_map.get(hd);
        if al_truthy(&(xa_fev_tchk_uargs_p(atys, nth(1, hf)))) {
            xa_fev_tchk_co({
                let rt = nth(2, hf);
                if rt.is_none() {
                    let it = nth(4, hf);
                    if it.is_none() {
                        "bot"
                    } else {
                        it
                    }
                } else {
                    rt
                }
            }, fn_map, req, kstk)
        } else {
            None
        }
    } else {
        let rt = xa_fev_bi_tchk(hd.to_string(), atys);
        if rt.is_none() {
            None
        } else {
            xa_fev_tchk_co(rt, fn_map, req, kstk)
        }
    }
}

/// Continuation dispatcher for `xa-fev-tchk-ev`, failing closed (`nil`) on any type mismatch against `req`.
// local
fn xa_fev_tchk_co(ty: Val, fn_map: Val, req: Val, kstk: Val) -> Val {
    if ((!req.is_none()) && (!(al_truthy(&(xa_fev_ty_compat_p(ty, req)))))) {
        None
    } else if kstk.is_none() {
        ty
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let k = head(fr);
        if (k == 0) {
            xa_fev_tchk_ev(nth(1, fr), nth(3, fr), fn_map, nth(4, fr), cons(vec![1, nth(2, fr), nth(3, fr), nth(4, fr)], rem))
        } else if (k == 1) {
            xa_fev_tchk_ev(nth(1, fr), nth(2, fr), fn_map, nth(3, fr), cons(vec![11, ty, nth(3, fr)], rem))
        } else if (k == 2) {
            let is_st = nth(6, fr);
            let td = nth(2, fr);
            let nenv = map_put(nth(5, fr), nth(1, fr), ty);
            if td.is_none() {
                xa_fev_tchk_seq(nth(3, fr), nenv, fn_map, nth(7, fr), rem)
            } else {
                xa_fev_tchk_ev(nth(1, head(td)), (if al_truthy(&(is_st)) { nenv } else { nth(4, fr) }), fn_map, None, cons(vec![2, head(head(td)), tail(td), nth(3, fr), nth(4, fr), nenv, is_st, nth(7, fr)], rem))
            }
        } else if (k == 3) {
            xa_fev_tchk_cond(nth(1, fr), xa_fev_ty_join(nth(2, fr), ty), nth(3, fr), nth(4, fr), fn_map, nth(5, fr), rem)
        } else if (k == 4) {
            xa_fev_tchk_case(nth(1, fr), "bot", None, nth(2, fr), fn_map, nth(3, fr), rem)
        } else if (k == 5) {
            let nd = cons(ty, nth(1, fr));
            let td = nth(2, fr);
            if td.is_none() {
                xa_fev_tchk_co(reverse(nd), fn_map, None, rem)
            } else {
                xa_fev_tchk_ev(head(td), nth(3, fr), fn_map, None, cons(vec![5, nd, tail(td), nth(3, fr)], rem))
            }
        } else if (k == 6) {
            xa_fev_tchk_call(nth(1, fr), ty, fn_map, nth(2, fr), rem)
        } else if (k == 7) {
            xa_fev_tchk_co((if al_truthy(&(nth(1, fr))) { xa_fev_ty_join_all(ty, "bot") } else { (if (head(reverse(ty)) == "bool") { "bool" } else { "any" }) }), fn_map, nth(2, fr), rem)
        } else if (k == 8) {
            xa_fev_tchk_seq(nth(1, fr), nth(2, fr), fn_map, nth(3, fr), rem)
        } else if (k == 9) {
            if (nth(1, fr)).is_none() {
                xa_fev_tchk_cond(nth(2, fr), xa_fev_ty_join(nth(3, fr), ty), nth(4, fr), nth(5, fr), fn_map, nth(6, fr), rem)
            } else {
                xa_fev_tchk_seq(nth(1, fr), nth(5, fr), fn_map, nth(6, fr), cons(vec![3, nth(2, fr), nth(3, fr), nth(4, fr), nth(5, fr), nth(6, fr)], rem))
            }
        } else if (k == 10) {
            xa_fev_tchk_case(nth(1, fr), xa_fev_ty_join(nth(2, fr), ty), nth(3, fr), nth(4, fr), fn_map, nth(5, fr), rem)
        } else if (k == 11) {
            xa_fev_tchk_co(xa_fev_ty_join(nth(1, fr), ty), fn_map, nth(2, fr), rem)
        } else if (k == 12) {
            xa_fev_tchk_co(cons(sym("fn"), cons(nth(1, fr), ty)), fn_map, nth(2, fr), rem)
        } else {
            xa_fev_tchk_co(nth(1, fr), fn_map, nth(2, fr), rem)
        }
    }
}

/// Bind unannotated `lambda` parameters to `"lam-p"` in `tenv` so typed user helper calls on them fall back cleanly.
// local
fn xa_fev_tchk_lam_penv(pnames: Val, env: Val) -> Val {
    if pnames.is_none() {
        env
    } else {
        xa_fev_tchk_lam_penv(tail(pnames), map_put(env, head(pnames), "lam-p"))
    }
}

/// Push every element of list `xs` onto stack `stk` (elements only, never list tails).
// local
fn xa_fev_push_elems(xs: Val, stk: Val) -> Val {
    if pairp(xs) {
        xa_fev_push_elems(tail(xs), cons(head(xs), stk))
    } else {
        stk
    }
}

/// True when any non-quoted subexpression in element stack `stk` is a `(lambda ...)` form.
// local
fn xa_fev_expr_has_lam_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if (!pairp(e)) {
            xa_fev_expr_has_lam_p(rem)
        } else if al_eq(head(e), sym("quote")) {
            xa_fev_expr_has_lam_p(rem)
        } else if al_eq(head(e), sym("lambda")) {
            true
        } else {
            xa_fev_expr_has_lam_p(xa_fev_push_elems(e, rem))
        }
    }
}

/// True when any indexed helper or macro body contains a `(lambda ...)` form.
// local
fn xa_fev_env_has_lam_p(fks: Val, fn_map: Val, mks: Val, mac_map: Val) -> Val {
    if pairp(fks) {
        if al_truthy(&(xa_fev_expr_has_lam_p(vec![nth(3, fn_map.get(head(fks)))]))) {
            true
        } else {
            xa_fev_env_has_lam_p(tail(fks), fn_map, mks, mac_map)
        }
    } else if pairp(mks) {
        if al_truthy(&(xa_fev_expr_has_lam_p(vec![nth(3, mac_map.get(head(mks)))]))) {
            true
        } else {
            xa_fev_env_has_lam_p(None, fn_map, tail(mks), mac_map)
        }
    } else {
        None
    }
}

/// Build initial parameter type map for `xa-fev-tchk-ev`.
// local
fn xa_fev_tchk_penv(pnames: Val, ptys: Val, env: Val) -> Val {
    if pnames.is_none() {
        env
    } else {
        xa_fev_tchk_penv(tail(pnames), (if ptys.is_none() { None } else { tail(ptys) }), map_put(env, head(pnames), (if (ptys.is_none() || head(ptys).is_none()) { "any" } else { head(ptys) })))
    }
}

/// Type-check every indexed helper body in `fn-map`.
// local
fn xa_fev_tchk_helpers(ks: Val, fn_map: Val) -> Val {
    if ks.is_none() {
        true
    } else {
        let hf = fn_map.get(head(ks));
        let tenv = xa_fev_tchk_penv(nth(0, hf), nth(1, hf), HashMap::new());
        if (xa_fev_tchk_ev(nth(3, hf), tenv, fn_map, nth(2, hf), None)).is_none() {
            None
        } else {
            xa_fev_tchk_helpers(tail(ks), fn_map)
        }
    }
}

/// Type-check every indexed macro body in `mac-map` against `fn-map`.
// local
fn xa_fev_tchk_macros(ks: Val, mac_map: Val, fn_map: Val) -> Val {
    if ks.is_none() {
        true
    } else {
        let mf = mac_map.get(head(ks));
        let t0 = map_put(HashMap::new(), sym("__xam_mid"), "i64");
        let t1 = (if (nth(1, mf)).is_none() { t0 } else { map_put(t0, nth(1, mf), "list") });
        let tenv = xa_fev_tchk_penv(nth(0, mf), None, t1);
        if (xa_fev_tchk_ev(nth(3, mf), tenv, fn_map, None, None)).is_none() {
            None
        } else {
            xa_fev_tchk_macros(tail(ks), mac_map, fn_map)
        }
    }
}

/// One untyped-helper inference pass: slot 4 := body type under `src` (`unk` on error; uninferred callees read `bot`).
// local
fn xa_fev_infer_pass(ks: Val, src: Val, fm: Val, chg: Val) -> Val {
    if ks.is_none() {
        cons(fm, chg)
    } else {
        let hf = src.get(head(ks));
        let ty = if (nth(2, hf)).is_none() {
            xa_fev_tchk_ev(nth(3, hf), xa_fev_tchk_penv(nth(0, hf), nth(1, hf), HashMap::new()), src, None, None)
        } else {
            true
        };
        let it = (if ty.is_none() { "unk" } else { ty });
        if al_eq(ty, true) {
            xa_fev_infer_pass(tail(ks), src, fm, chg)
        } else {
            xa_fev_infer_pass(tail(ks), src, map_put(fm, head(ks), vec![nth(0, hf), nth(1, hf), None, nth(3, hf), it]), (if al_truthy(&(chg)) { chg } else { (!(it == nth(4, hf))) }))
        }
    }
}

/// Infer untyped helper result types (the sandbox compiler infers them) to a fixpoint within `n` passes, else `nil`.
// local
fn xa_fev_infer_rtys(fm: Val, n: Val) -> Val {
    let r = xa_fev_infer_pass(map_keys(fm), fm, fm, None);
    if (!al_truthy(&(tail(r)))) {
        head(r)
    } else if (n > 0) {
        xa_fev_infer_rtys(head(r), al_wrap((n - 1)))
    } else {
        None
    }
}

/// Build `(fn-map . mac-map)` for direct host macro evaluation when no builtins are shadowed, all ready macros and
/// helpers lie inside the pure Stage-0 subset, and static checks pass; returns `nil` to fall back to sandbox JIT.
pub fn xa_fev_build_env(ready: Val, helpers: Val, forms: Val) -> Val {
    if (!((xa_prep_shadow_names(forms, None)).is_none())) {
        None
    } else {
        let hset = xa_fev_collect_hnames(helpers, HashMap::new());
        if hset.is_none() {
            None
        } else {
            let hres = xa_fev_index_helpers(helpers, hset, HashMap::new(), None);
            if hres.is_none() {
                None
            } else {
                let typed_p = tail(hres);
                let fn_map = (if al_truthy(&(typed_p)) { xa_fev_infer_rtys(head(hres), 6) } else { head(hres) });
                let mac_map = xa_fev_index_macros(ready, hset, HashMap::new());
                if (fn_map.is_none() || mac_map.is_none()) {
                    None
                } else if ((al_truthy(&(typed_p)) ||
                        al_truthy(&(xa_fev_env_has_lam_p(map_keys(fn_map), fn_map, map_keys(mac_map), mac_map)))) &&
                    ((xa_fev_tchk_helpers(map_keys(fn_map), fn_map)).is_none() ||
                        (xa_fev_tchk_macros(map_keys(mac_map), mac_map, fn_map)).is_none())) {
                    None
                } else {
                    cons(fn_map, mac_map)
                }
            }
        }
    }
}

/// Iterative fuel-charged runtime value guard supporting scalar, `list`, and nested `(list-of T)` specs; returns remaining fuel or -1.
// local
fn xa_fev_val_ty_stk(stk: Val, fuel: Val) -> Val {
    if (fuel <= 0) {
        -1
    } else if stk.is_none() {
        fuel
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let v = head(it);
        let ty = tail(it);
        if (ty.is_none() || (ty == "any")) {
            xa_fev_val_ty_stk(rem, fuel)
        } else if (ty == "bool") {
            if (v.is_none() || al_eq(v, true)) {
                xa_fev_val_ty_stk(rem, fuel)
            } else {
                -1
            }
        } else if (ty == "i64") {
            if (numberp(v) && (!f64p(v)) && al_truthy(&(xa_fixnum_fits(v)))) {
                xa_fev_val_ty_stk(rem, fuel)
            } else {
                -1
            }
        } else if (ty == "str") {
            if stringp(v) {
                xa_fev_val_ty_stk(rem, fuel)
            } else {
                -1
            }
        } else if (ty == "sym") {
            if symbolp(v) {
                xa_fev_val_ty_stk(rem, fuel)
            } else {
                -1
            }
        } else if (ty == "list") {
            let pl = xa_fev_plen_lim(v, 0, fuel);
            if (pl >= 0) {
                xa_fev_val_ty_stk(rem, al_wrap((fuel - al_wrap((pl + 1)))))
            } else {
                -1
            }
        } else if (pairp(ty) && al_eq(head(ty), sym("list-of"))) {
            if v.is_none() {
                xa_fev_val_ty_stk(rem, al_wrap((fuel - 1)))
            } else if pairp(v) {
                xa_fev_val_ty_stk(cons(cons(head(v), tail(ty)), cons(cons(tail(v), ty), rem)), al_wrap((fuel - 1)))
            } else {
                -1
            }
        } else {
            -1
        }
    }
}

/// Check whether runtime value `v` satisfies scalar/list/`(list T)` guard `ty`, charging fuel; returns remaining fuel or -1.
// local
fn xa_fev_val_ty_fuel(v: Val, ty: Val, fuel: Val) -> Val {
    if (ty.is_none() || (ty == "any")) {
        fuel
    } else if pairp(ty) {
        xa_fev_val_ty_stk(vec![cons(v, ty)], fuel)
    } else if (ty == "bool") {
        if (v.is_none() || al_eq(v, true)) {
            fuel
        } else {
            -1
        }
    } else if (ty == "i64") {
        if (numberp(v) && (!f64p(v)) && al_truthy(&(xa_fixnum_fits(v)))) {
            fuel
        } else {
            -1
        }
    } else if (ty == "str") {
        if stringp(v) {
            fuel
        } else {
            -1
        }
    } else if (ty == "sym") {
        if symbolp(v) {
            fuel
        } else {
            -1
        }
    } else if (ty == "list") {
        let pl = xa_fev_plen_lim(v, 0, fuel);
        if (pl >= 0) {
            al_wrap((fuel - al_wrap((pl + 1))))
        } else {
            -1
        }
    } else {
        -1
    }
}

/// Fast pointer-`eq` lookup of interned symbol `sy` in alist `env`, returning the `(sy . val)` cell or `nil`.
// local
fn xa_fev_env_find(sy: Val, env: Val) -> Val {
    if env.is_none() {
        None
    } else if al_eq(head(head(env)), sy) {
        head(env)
    } else {
        xa_fev_env_find(sy, tail(env))
    }
}

/// Bind helper arguments `vals` to `pnames` checking scalar/list guards and charging fuel; returns `(cons env rem-fuel)` or `nil`.
// local
fn xa_fev_bind_hargs(pnames: Val, ptys: Val, vals: Val, env: Val, fuel: Val) -> Val {
    if (pnames.is_none() && vals.is_none()) {
        cons(env, fuel)
    } else if (pnames.is_none() || vals.is_none()) {
        None
    } else {
        let f1 = xa_fev_val_ty_fuel(head(vals), head(ptys), fuel);
        if (f1 <= 0) {
            None
        } else {
            xa_fev_bind_hargs(tail(pnames), tail(ptys), tail(vals), cons(cons(head(pnames), head(vals)), env), f1)
        }
    }
}

/// Bind macro call arguments `args` against `(fixed-names rest-name)` plus `__xam_mid`, returning alist env or `'bad` on arity error.
// local
fn xa_fev_bind_margs(fixed: Val, rest_name: Val, args: Val, env: Val) -> Val {
    if fixed.is_none() {
        if (!rest_name.is_none()) {
            cons(cons(rest_name, args), env)
        } else if args.is_none() {
            env
        } else {
            sym("bad")
        }
    } else if pairp(args).is_none() {
        sym("bad")
    } else {
        xa_fev_bind_margs(tail(fixed), rest_name, tail(args), cons(cons(head(fixed), head(args)), env))
    }
}

/// Fuel-charged `case` key match: returns `(list t matched-bool rem-fuel)` or `nil` on fuel exhaustion (NEVER silently returns miss!).
// local
fn xa_fev_case_match(k: Val, v: Val, fuel: Val) -> Val {
    if (fuel <= 0) {
        None
    } else if k.is_none() {
        vec![true, None, al_wrap((fuel - 1))]
    } else if (symbolp(k) && (al_eq(k, true) || (string_downcase(k.to_string()) == "else"))) {
        vec![true, true, al_wrap((fuel - 1))]
    } else if pairp(k) {
        let m = xa_fev_safe_member(v, k, fuel);
        if m.is_none() {
            None
        } else {
            vec![true, (!((nth(1, m)).is_none())), nth(2, m)]
        }
    } else {
        xa_fev_safe_equal(vec![cons(k, v)], fuel)
    }
}

/// Dispatch a `case` scrutinee value `v` against `clauses` in the CESK evaluator, bailing to sandbox on fuel exhaustion.
// local
fn xa_fev_case_step(v: Val, cls: Val, env: Val, fn_map: Val, fuel: Val, mem: Val, depth: Val, kstk: Val) -> Val {
    if cls.is_none() {
        xa_fev_co(None, fn_map, fuel, mem, depth, kstk)
    } else {
        let cl = head(cls);
        let mr = xa_fev_case_match(head(cl), v, fuel);
        if mr.is_none() {
            None
        } else if al_truthy(&(nth(1, mr))) {
            xa_fev_eval_seq(tail(cl), env, fn_map, nth(2, mr), mem, depth, kstk)
        } else {
            xa_fev_case_step(v, tail(cls), env, fn_map, nth(2, mr), mem, depth, kstk)
        }
    }
}

/// Evaluate a non-empty sequence of body expressions in tail position (only the last expression is in tail position).
// local
fn xa_fev_eval_seq(xs: Val, env: Val, fn_map: Val, fuel: Val, mem: Val, depth: Val, kstk: Val) -> Val {
    if xs.is_none() {
        xa_fev_co(None, fn_map, fuel, mem, depth, kstk)
    } else if tail(xs).is_none() {
        xa_fev_eval(head(xs), env, fn_map, fuel, mem, depth, kstk)
    } else {
        xa_fev_eval(head(xs), env, fn_map, fuel, mem, depth, cons(vec![4, tail(xs), env], kstk))
    }
}

/// Tail-recursive fuel- and memory-bounded CESK expression evaluator for pure Stage-0 macro bodies and helpers.
// local
fn xa_fev_eval(e: Val, env: Val, fn_map: Val, fuel: Val, mem: Val, depth: Val, kstk: Val) -> Val {
    if ((fuel <= 0) || (mem <= 0)) {
        None
    } else {
        let f1 = al_wrap((fuel - 1));
        if (e.is_none() || al_eq(e, true) || numberp(e) || f64p(e) || stringp(e)) {
            xa_fev_co(e, fn_map, f1, mem, depth, kstk)
        } else if symbolp(e) {
            let hit = xa_fev_env_find(e, env);
            if (!hit.is_none()) {
                xa_fev_co(tail(hit), fn_map, f1, mem, depth, kstk)
            } else {
                None
            }
        } else if (!pairp(e)) {
            None
        } else {
            let hd = head(e);
            let args = tail(e);
            if al_eq(hd, sym("quote")) {
                xa_fev_co(head(args), fn_map, f1, mem, depth, kstk)
            } else if al_eq(hd, sym("lambda")) {
                let m1 = al_wrap((mem - 64));
                if (m1 <= 0) {
                    None
                } else {
                    xa_fev_co(vec![sym("__fev_clo"), head(args), nth(1, args), env], fn_map, f1, m1, depth, kstk)
                }
            } else if al_eq(hd, sym("if")) {
                xa_fev_eval(head(args), env, fn_map, f1, mem, depth, cons(vec![0, nth(1, args), (if pairp(tail(tail(args))) { nth(2, args) } else { None }), env], kstk))
            } else if al_eq(hd, sym("cond")) {
                if args.is_none() {
                    xa_fev_co(None, fn_map, f1, mem, depth, kstk)
                } else {
                    let ct = head(head(args));
                    let cb = tail(head(args));
                    if (al_eq(ct, sym("else")) && (xa_fev_env_find(sym("else"), env)).is_none()) {
                        xa_fev_eval_seq(cb, env, fn_map, f1, mem, depth, kstk)
                    } else {
                        xa_fev_eval(ct, env, fn_map, f1, mem, depth, cons(vec![1, cb, tail(args), env], kstk))
                    }
                }
            } else if al_eq(hd, sym("and")) {
                if args.is_none() {
                    xa_fev_co(true, fn_map, f1, mem, depth, kstk)
                } else if tail(args).is_none() {
                    xa_fev_eval(head(args), env, fn_map, f1, mem, depth, kstk)
                } else {
                    xa_fev_eval(head(args), env, fn_map, f1, mem, depth, cons(vec![2, tail(args), env], kstk))
                }
            } else if al_eq(hd, sym("or")) {
                if args.is_none() {
                    xa_fev_co(None, fn_map, f1, mem, depth, kstk)
                } else if tail(args).is_none() {
                    xa_fev_eval(head(args), env, fn_map, f1, mem, depth, kstk)
                } else {
                    xa_fev_eval(head(args), env, fn_map, f1, mem, depth, cons(vec![3, tail(args), env], kstk))
                }
            } else if al_eq(hd, sym("progn")) {
                xa_fev_eval_seq(args, env, fn_map, f1, mem, depth, kstk)
            } else if (al_eq(hd, sym("let")) || al_eq(hd, sym("let*"))) {
                let bs = head(args);
                let body = tail(args);
                if bs.is_none() {
                    xa_fev_eval_seq(body, env, fn_map, f1, mem, depth, kstk)
                } else {
                    xa_fev_eval(nth(1, head(bs)), env, fn_map, f1, al_wrap((mem - 64)), depth, cons(vec![5, head(head(bs)), None, tail(bs), body, env, env, al_eq(hd, sym("let*"))], kstk))
                }
            } else if al_eq(hd, sym("case")) {
                xa_fev_eval(head(args), env, fn_map, f1, mem, depth, cons(vec![6, tail(args), env], kstk))
            } else if args.is_none() {
                xa_fev_apply_call(hd, None, env, fn_map, f1, mem, depth, kstk)
            } else {
                xa_fev_eval(head(args), env, fn_map, f1, mem, depth, cons(vec![7, hd, None, tail(args), env], kstk))
            }
        }
    }
}

/// Bind parallel `let` results `(name . val)` onto alist `env`.
// local
fn xa_fev_bind_pairs(ps: Val, env: Val) -> Val {
    if ps.is_none() {
        env
    } else {
        xa_fev_bind_pairs(tail(ps), cons(head(ps), env))
    }
}

/// Bind unannotated lambda parameter list `pnames` to `vals` on captured alist `env`, returning `'bad` on arity mismatch.
// local
fn xa_fev_bind_cargs(pnames: Val, vals: Val, env: Val) -> Val {
    if (pnames.is_none() && vals.is_none()) {
        env
    } else if (pnames.is_none() || vals.is_none()) {
        sym("bad")
    } else {
        xa_fev_bind_cargs(tail(pnames), tail(vals), cons(cons(head(pnames), head(vals)), env))
    }
}

/// Apply evaluated call `(hd . vals)` to a lexical closure, helper in `fn-map`, or pure builtin with tail-call frame reuse.
// local
fn xa_fev_apply_call(hd: Val, vals: Val, env: Val, fn_map: Val, fuel: Val, mem: Val, depth: Val, kstk: Val) -> Val {
    let ehit = xa_fev_env_find(hd, env);
    if (!ehit.is_none()) {
        let clo = tail(ehit);
        if (!al_truthy(&(xa_fev_clo_p(clo)))) {
            None
        } else {
            let nenv = xa_fev_bind_cargs(clo[1], vals, clo[3]);
            if al_eq(nenv, sym("bad")) {
                None
            } else if (kstk.is_none() || (head(head(kstk)) == 8)) {
                xa_fev_eval(clo[2], nenv, fn_map, fuel, mem, depth, kstk)
            } else if ((depth >= 256) || (mem <= 64)) {
                None
            } else {
                xa_fev_eval(clo[2], nenv, fn_map, fuel, al_wrap((mem - 64)), al_wrap((depth + 1)), cons(vec![8, None, depth], kstk))
            }
        }
    } else if fn_map.contains_key(hd) {
        let hf = fn_map.get(hd);
        let br = xa_fev_bind_hargs(nth(0, hf), nth(1, hf), vals, None, fuel);
        if br.is_none() {
            None
        } else {
            let nenv = head(br);
            let f1 = tail(br);
            let rty = nth(2, hf);
            let tail_ok = (rty.is_none() || (pairp(kstk) && ((head(head(kstk)) == 8) && (nth(1, head(kstk)) == rty))));
            if (al_truthy(&(tail_ok)) && (kstk.is_none() || (head(head(kstk)) == 8))) {
                xa_fev_eval(nth(3, hf), nenv, fn_map, f1, mem, depth, kstk)
            } else if ((depth >= 256) || (mem <= 64)) {
                None
            } else {
                xa_fev_eval(nth(3, hf), nenv, fn_map, f1, al_wrap((mem - 64)), al_wrap((depth + 1)), cons(vec![8, rty, depth], kstk))
            }
        }
    } else {
        let r = xa_fev_apply_bi_sym(hd, vals, fuel, mem);
        if r.is_none() {
            None
        } else {
            xa_fev_co(nth(1, r), fn_map, nth(2, r), nth(3, r), depth, kstk)
        }
    }
}

/// Continuation dispatcher for `xa-fev-eval`; returns `(list t val rem-fuel rem-mem)` on success or `nil` on fallback.
// local
fn xa_fev_co(val: Val, fn_map: Val, fuel: Val, mem: Val, depth: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        vec![true, val, fuel, mem]
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let k = head(fr);
        if (k == 0) {
            xa_fev_eval((if val.is_none() { nth(2, fr) } else { nth(1, fr) }), nth(3, fr), fn_map, fuel, mem, depth, rem)
        } else if (k == 1) {
            if (!val.is_none()) {
                let cb = nth(1, fr);
                if cb.is_none() {
                    xa_fev_co(val, fn_map, fuel, mem, depth, rem)
                } else {
                    xa_fev_eval_seq(cb, nth(3, fr), fn_map, fuel, mem, depth, rem)
                }
            } else {
                let rc = nth(2, fr);
                if rc.is_none() {
                    xa_fev_co(None, fn_map, fuel, mem, depth, rem)
                } else {
                    let ct = head(head(rc));
                    let cb = tail(head(rc));
                    if (al_eq(ct, sym("else")) && (xa_fev_env_find(sym("else"), nth(3, fr))).is_none()) {
                        xa_fev_eval_seq(cb, nth(3, fr), fn_map, fuel, mem, depth, rem)
                    } else {
                        xa_fev_eval(ct, nth(3, fr), fn_map, fuel, mem, depth, cons(vec![1, cb, tail(rc), nth(3, fr)], rem))
                    }
                }
            }
        } else if (k == 2) {
            if val.is_none() {
                xa_fev_co(None, fn_map, fuel, mem, depth, rem)
            } else {
                let rs = nth(1, fr);
                if tail(rs).is_none() {
                    xa_fev_eval(head(rs), nth(2, fr), fn_map, fuel, mem, depth, rem)
                } else {
                    xa_fev_eval(head(rs), nth(2, fr), fn_map, fuel, mem, depth, cons(vec![2, tail(rs), nth(2, fr)], rem))
                }
            }
        } else if (k == 3) {
            if (!val.is_none()) {
                xa_fev_co(val, fn_map, fuel, mem, depth, rem)
            } else {
                let rs = nth(1, fr);
                if tail(rs).is_none() {
                    xa_fev_eval(head(rs), nth(2, fr), fn_map, fuel, mem, depth, rem)
                } else {
                    xa_fev_eval(head(rs), nth(2, fr), fn_map, fuel, mem, depth, cons(vec![3, tail(rs), nth(2, fr)], rem))
                }
            }
        } else if (k == 4) {
            xa_fev_eval_seq(nth(1, fr), nth(2, fr), fn_map, fuel, mem, depth, rem)
        } else if (k == 5) {
            let is_st = nth(7, fr);
            let td = nth(3, fr);
            let nenv = (if al_truthy(&(is_st)) { cons(cons(nth(1, fr), val), nth(6, fr)) } else { nth(6, fr) });
            let nd = (if al_truthy(&(is_st)) { None } else { cons(cons(nth(1, fr), val), nth(2, fr)) });
            if td.is_none() {
                xa_fev_eval_seq(nth(4, fr), (if al_truthy(&(is_st)) { nenv } else { xa_fev_bind_pairs(reverse(nd), nth(5, fr)) }), fn_map, fuel, mem, depth, rem)
            } else {
                let b = head(td);
                xa_fev_eval(nth(1, b), (if al_truthy(&(is_st)) { nenv } else { nth(5, fr) }), fn_map, fuel, mem, depth, cons(vec![5, head(b), nd, tail(td), nth(4, fr), nth(5, fr), nenv, is_st], rem))
            }
        } else if (k == 6) {
            xa_fev_case_step(val, nth(1, fr), nth(2, fr), fn_map, fuel, mem, depth, rem)
        } else if (k == 7) {
            let nd = cons(val, nth(2, fr));
            let td = nth(3, fr);
            if td.is_none() {
                xa_fev_apply_call(nth(1, fr), reverse(nd), nth(4, fr), fn_map, fuel, mem, depth, rem)
            } else {
                xa_fev_eval(head(td), nth(4, fr), fn_map, fuel, mem, depth, cons(vec![7, nth(1, fr), nd, tail(td), nth(4, fr)], rem))
            }
        } else {
            let f1 = xa_fev_val_ty_fuel(val, nth(1, fr), fuel);
            if (f1 <= 0) {
                None
            } else {
                xa_fev_co(val, fn_map, f1, mem, nth(2, fr), rem)
            }
        }
    }
}

/// Invoke macro `mname` directly on raw unevaluated `args` at gensym id `mid` under step budget `fuel` and allocation
/// byte cap `mem`; returns `(list t expanded-form rem-fuel rem-mem)` on success or `nil` to fall back to sandbox JIT.
pub fn xa_fev_call_macro(mname: Val, args: Val, mid: Val, fenv: Val, fuel: Val, mem: Val) -> Val {
    let fn_map = head(fenv);
    let mac_map = tail(fenv);
    let mspec = mac_map.get(mname);
    if mspec.is_none() {
        None
    } else {
        let menv = xa_fev_bind_margs(nth(0, mspec), nth(1, mspec), args, vec![cons(sym("__xam_mid"), mid)]);
        if al_eq(menv, sym("bad")) {
            None
        } else {
            let r = xa_fev_eval(nth(3, mspec), menv, fn_map, fuel, mem, 0, None);
            if (r.is_none() || al_truthy(&(xa_fev_has_clo_p(vec![nth(1, r)])))) {
                None
            } else {
                r
            }
        }
    }
}

