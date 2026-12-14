// [Alien pure view (rust) | 59 fns, 0 structs | 0 effectful]
fn _al_vec_append_max<T: Clone>(a: &[T], b: &[T], max_len: usize) -> Vec<T> { if a.len().checked_add(b.len()).map_or(true, |n| n > max_len) { panic!("vector size limit exceeded"); } [a, b].concat() }
fn al_vec_append<T: Clone>(a: &[T], b: &[T]) -> Vec<T> { _al_vec_append_max(a, b, 33554432) }
fn al_vec_append_u8(a: &[u8], b: &[u8]) -> Vec<u8> { _al_vec_append_max(a, b, 268435456) }
fn al_vec_push<T: Clone>(v: &[T], x: T) -> Vec<T> { if v.len() >= 33554432 { panic!("vector size limit exceeded"); } let mut out = v.to_vec(); out.push(x); out }
fn al_vec_push_i32(v: &[i32], x: i64) -> Vec<i32> { let e = i32::try_from(x).expect("i32 out of range"); if v.len() >= 134217724 { panic!("vector size limit exceeded"); } let mut out = v.to_vec(); out.push(e); out }
fn al_vec_push_u8(v: &[u8], x: i64) -> Vec<u8> { let e = u8::try_from(x).expect("u8 out of range"); if v.len() >= 268435456 { panic!("vector size limit exceeded"); } let mut out = v.to_vec(); out.push(e); out }
fn al_vec_push_f32(v: &[f32], x: f64) -> Vec<f32> { if v.len() >= 134217724 { panic!("vector size limit exceeded"); } let mut out = v.to_vec(); out.push(x as f32); out }
fn al_vec_sub<T: Clone>(v: &[T], lo: i64, hi: i64) -> Vec<T> { if lo < 0 || hi < lo || (hi as usize) > v.len() { panic!("Index out of bounds"); } v[lo as usize..hi as usize].to_vec() }
fn al_vec_take<T: Clone>(v: &[T], k: i64) -> Vec<T> { al_vec_sub(v, 0, k) }
fn al_vec_drop<T: Clone>(v: &[T], k: i64) -> Vec<T> { al_vec_sub(v, k, v.len() as i64) }
fn al_vec_tail<T: Clone>(v: &[T]) -> Vec<T> { al_vec_sub(v, 1, v.len() as i64) }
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

/// Recognize an exact non-negative surface length integer literal in 0..1048576.
// local
fn xar_t21_len_lit_p(x: Val) -> bool {
    (numberp(x) && ((!f64p(x)) && ((x >= 0) && (x <= 1048576))))
}

/// Recognize a linear length arithmetic operator head (`+`, `-`, or `*`).
// local
fn xar_t21_len_op_p(x: Val) -> bool {
    if symbolp(x) {
        if (!x.is_none()) {
            if (!(al_eq(x, true))) {
                {
                    let s = string_downcase(x.to_string());
                    ((s == "+") || ((s == "-") || (s == "*")))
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

/// Syntactic shape check for a compound length slot (`(+ ...)`, `(- ...)`, or `(* ...)`), used during header pre-scan.
pub fn xar_t21_len_shape_p(x: Val) -> bool {
    if pairp(x) {
        if al_truthy(&(xar_proper_list_p(x))) {
            if al_truthy(&(xar_t21_len_op_p(head(x)))) {
                (pairp(tail(x)) && pairp(tail(tail(x))))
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

/// Collect every symbol inside a compound length expression into the length-parameter set `lens`.
pub fn xar_t21_collect_len_vars(x: Val, lens: Val) -> Val {
    xar_t21_collect_len_vars_loop(vec![x], lens, 64)
}

/// Explicit-stack walk recording every variable symbol occurring inside a compound length slot into `lens`.
// local
fn xar_t21_collect_len_vars_loop(stk: Val, lens: Val, fuel: i64) -> Val {
    if (stk.is_none() || (fuel <= 0)) {
        lens
    } else {
        let cur = head(stk);
        let rem = tail(stk);
        if (symbolp(cur) && (!cur.is_none()) && (!(al_eq(cur, true)))) {
            xar_t21_collect_len_vars_loop(rem, map_put(lens, string_downcase(cur.to_string()), true), al_wrap((fuel - 1)))
        } else if (pairp(cur) &&
            al_truthy(&(xar_proper_list_p(cur))) &&
            al_truthy(&(xar_t21_len_op_p(head(cur))))) {
            xar_t21_collect_len_vars_loop(xar_push_list_rev(tail(cur), rem), lens, al_wrap((fuel - 1)))
        } else {
            xar_t21_collect_len_vars_loop(rem, lens, al_wrap((fuel - 1)))
        }
    }
}

/// Validate a list of operands of a `(+ ...)` compound length expression within depth/node budgets.
// local
fn xar_t21_len_args_ok_p(xs: Val, stbl: Val, tpset: Val, depth: i64, budget: i64) -> (bool, i64) {
    if xs.is_none() {
        cons(true, budget)
    } else {
        let r = xar_t21_len_node_ok_p(head(xs), stbl, tpset, depth, budget);
        if head(r).is_none() {
            r
        } else {
            xar_t21_len_args_ok_p(tail(xs), stbl, tpset, depth, tail(r))
        }
    }
}

/// Validate one length AST node against Section 4.1 grammar (`n`, `N`, `(+ ...)`, `(- l1 l2)`, `(* k l)` / `(* l k)`).
// local
fn xar_t21_len_node_ok_p(x: Val, stbl: Val, tpset: Val, depth: i64, budget: i64) -> (bool, i64) {
    let b1 = al_wrap((budget - 1));
    if ((depth > 8) || (b1 < 0)) {
        cons(None, b1)
    } else if al_truthy(&(xar_t21_len_lit_p(x))) {
        cons(true, b1)
    } else if al_truthy(&(xar_t12_len_var_p(x, stbl, tpset))) {
        cons(true, b1)
    } else if (pairp(x) && al_truthy(&(xar_proper_list_p(x))) && al_truthy(&(xar_t21_len_op_p(head(x))))) {
        let op = string_downcase(head(x).to_string());
        let args = tail(x);
        let n = xar_proper_list_len(args);
        let d1 = al_wrap((depth + 1));
        if ((op == "+") && (n >= 2) && (n <= 8)) {
            xar_t21_len_args_ok_p(args, stbl, tpset, d1, b1)
        } else if ((op == "-") && (n == 2)) {
            xar_t21_len_args_ok_p(args, stbl, tpset, d1, b1)
        } else if ((op == "*") && (n == 2)) {
            let a = head(args);
            let b = head(tail(args));
            if al_truthy(&(xar_t21_len_lit_p(a))) {
                xar_t21_len_node_ok_p(b, stbl, tpset, d1, al_wrap((b1 - 1)))
            } else if al_truthy(&(xar_t21_len_lit_p(b))) {
                xar_t21_len_node_ok_p(a, stbl, tpset, d1, al_wrap((b1 - 1)))
            } else {
                cons(None, b1)
            }
        } else {
            cons(None, b1)
        }
    } else {
        cons(None, b1)
    }
}

/// Return true when `x` is a compound linear length expression (`+`/`-`/`*`) valid under `stbl`/`tpset`.
pub fn xar_t21_compound_len_p(x: Val, stbl: Val, tpset: Val) -> bool {
    if al_truthy(&(xar_t21_len_shape_p(x))) {
        head(xar_t21_len_node_ok_p(x, stbl, tpset, 0, 32))
    } else {
        None
    }
}

/// Print a compound length expression in lowercase canonical S-exp form (`(+ m n)`) for `xar-t12-len-ident`.
pub fn xar_t21_len_raw_str(x: Val) -> String {
    if al_truthy(&(xar_t21_len_lit_p(x))) {
        x.to_string()
    } else if (symbolp(x) && (!x.is_none()) && (!(al_eq(x, true)))) {
        string_downcase(x.to_string())
    } else if (pairp(x) && al_truthy(&(xar_proper_list_p(x)))) {
        concat("(", string_downcase(head(x).to_string()), " ", string_join(xar_map_list(tail(x), xar_t21_len_raw_str), " "), ")")
    } else {
        ""
    }
}

/// Check whether byte `b` is an ASCII identifier character inside a printed compound length string.
// local
fn xar_t21_ident_byte_p(b: i64) -> bool {
    (
        ((b >= 97) && (b <= 122)) ||
        (((b >= 65) && (b <= 90)) || (((b >= 48) && (b <= 57)) || ((b == 95) || (b == 45))))
    )
}

/// Advance past one identifier token inside a printed compound length string.
// local
fn xar_t21_scan_ident_end(s: String, i: i64, n: i64) -> i64 {
    if ((i < n) && al_truthy(&(xar_t21_ident_byte_p(al_at(s, i))))) {
        xar_t21_scan_ident_end(s, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Pascal-case every variable identifier token inside a printed compound length string `(+ m n)` -> `(+ M N)`.
// local
fn xar_t21_len_ident_loop(s: String, i: i64, n: i64, kw: Val, acc: Vec<String>) -> String {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        let b = al_at(s, i);
        if (((b >= 97) && (b <= 122)) || ((b >= 65) && (b <= 90)) || (b == 95)) {
            let j = xar_t21_scan_ident_end(s, i, n);
            let tok = (&s[i..j] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            xar_t21_len_ident_loop(s, j, n, kw, cons(xar_pascal_ident(tok, kw), acc))
        } else {
            xar_t21_len_ident_loop(s, al_wrap((i + 1)), n, kw, cons((&s[i..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
        }
    }
}

/// Format a symbolic or compound length string for target provenance comments, keeping compound structure intact.
pub fn xar_t21_len_ident(s: String, kw: Val) -> String {
    if ((s.len() > 0) && (al_at(s, 0) == 40)) {
        xar_t21_len_ident_loop(s, 0, s.len(), kw, None)
    } else if (s.len() == 0) {
        s
    } else {
        xar_pascal_ident(s, kw)
    }
}

/// Recognize the six Pillar C vector builtins and return their fixed arity, or -1 for any other head.
// local
fn xar_t21_vecop_arity(hn: String) -> i64 {
    if ((hn == "vec-append") || (hn == "vec-push") || (hn == "vec-take") || (hn == "vec-drop")) {
        2
    } else if (hn == "vec-sub") {
        3
    } else if (hn == "vec-tail") {
        1
    } else {
        -1
    }
}

/// Fast O(N) scan checking whether `forms` mentions any of the six Pillar C vector builtins outside quotes.
// local
fn xar_t21_forms_has_vecop_p(stk: Val) -> bool {
    if stk.is_none() {
        None
    } else {
        let cur = head(stk);
        let rem = tail(stk);
        if (symbolp(cur) && (!cur.is_none()) && (!(al_eq(cur, true)))) {
            if (xar_t21_vecop_arity(string_downcase(cur.to_string())) > 0) {
                true
            } else {
                xar_t21_forms_has_vecop_p(rem)
            }
        } else if pairp(cur) {
            if (symbolp(head(cur)) &&
                (!head(cur).is_none()) &&
                ((string_downcase(head(cur).to_string()) == "quote") ||
                    (string_downcase(head(cur).to_string()) == "quasiquote"))) {
                xar_t21_forms_has_vecop_p(rem)
            } else {
                xar_t21_forms_has_vecop_p(cons(head(cur), cons(tail(cur), rem)))
            }
        } else {
            xar_t21_forms_has_vecop_p(rem)
        }
    }
}

/// Qualify a lowercased declaration name with the enclosing module scope when inside a `(module ...)` body.
// local
fn xar_t21_scope_key(scope: String, nm: String) -> String {
    if (scope == "") {
        nm
    } else {
        concat(scope, "/", nm)
    }
}

/// Look up an indexed key (`"alias/"`, `"ret/"`, `"def/"`) in current module scope first, then top level.
// local
fn xar_t21_idx_get(idx: Val, pfx: String, nm: String, scope: String) -> Val {
    let hit = if ((scope == "") || (bytes_find_byte(nm, 0, 47) >= 0)) {
        None
    } else {
        idx.get(concat(pfx, scope, "/", nm))
    };
    if (!hit.is_none()) {
        hit
    } else {
        idx.get(concat(pfx, nm))
    }
}

/// Register struct field accessors (`<skey>-<field> -> fty`) in `idx` for family inference on field reads.
// local
fn xar_t21_index_struct_fields(fields: Val, skey: String, idx: Val) -> Val {
    if (!pairp(fields)) {
        idx
    } else {
        let (fsym, has_ty, ty) = xar_split_typed_item(head(fields));
        let fl = string_downcase(fsym.to_string());
        let i1 = (if al_truthy(&(has_ty)) { map_put(idx, concat("ret/", skey, "-", fl), ty) } else { idx });
        xar_t21_index_struct_fields(tail(fields), skey, i1)
    }
}

/// Index top-level and module declarations (`type` aliases, `def` return types & shadow defs, `struct` fields, `trait` methods).
// local
fn xar_t21_build_idx(forms: Val, scope: String, idx: Val) -> Val {
    if (!pairp(forms)) {
        idx
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (!(pairp(f) && symbolp(head(f)) && (!head(f).is_none()))) {
            xar_t21_build_idx(rem, scope, idx)
        } else {
            let hn = string_downcase(head(f).to_string());
            let flen = xar_proper_list_len(f);
            if ((hn == "module") && (flen >= 2) && symbolp(head(tail(f)))) {
                xar_t21_build_idx(rem, scope, xar_t21_build_idx(tail(tail(f)), string_downcase(head(tail(f)).to_string()), idx))
            } else if ((hn == "type") && (flen == 3)) {
                let (_ts, traw, _tps) = xar_split_type_hdr(head(tail(f)));
                xar_t21_build_idx(rem, scope, map_put(idx, concat("alias/", xar_t21_scope_key(scope, string_downcase(traw))), nth(2, f)))
            } else if ((flen >= 3) &&
                ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) &&
                al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) {
                let (_fs, fraw, _tps) = xar_split_fn_hdr(head(tail(f)));
                let (has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, _bd) = xar_split_defun_parts_ev(tail(tail(tail(f))), None);
                let fk = xar_t21_scope_key(scope, string_downcase(fraw));
                let i1 = map_put(idx, concat("def/", fk), true);
                let i2 = (if al_truthy(&(has_ret)) { map_put(i1, concat("ret/", fk), raw_ret) } else { i1 });
                xar_t21_build_idx(rem, scope, i2)
            } else if (((hn == "struct") || (hn == "defstruct")) &&
                (flen >= 2) &&
                (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
                let (_ss, sraw, _tps) = xar_split_type_hdr(head(tail(f)));
                let sk = xar_t21_scope_key(scope, string_downcase(sraw));
                xar_t21_build_idx(rem, scope, xar_t21_index_struct_fields(tail(tail(f)), sk, idx))
            } else if al_truthy(&(xar_impl_form_p(f))) {
                xar_t21_build_idx(rem, scope, xar_t21_build_idx(xar_impl_members(f), scope, idx))
            } else {
                xar_t21_build_idx(rem, scope, idx)
            }
        }
    }
}

/// Strip a leading `!` or `&` qualifier sigil from a lowercased type name.
// local
fn xar_t21_strip_sigil(s: String) -> String {
    if ((s.len() > 1) && ((al_at(s, 0) == 33) || (al_at(s, 0) == 38))) {
        (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        s
    }
}

/// Map a bare lowercased type head (after stripping `!`/`&`) to one of the six vector family names, or nil.
// local
fn xar_t21_head_to_family(nm: String) -> Val {
    if ((nm == "vec") || (nm == "vector")) {
        "vec"
    } else if ((nm == "i64-vec") ||
        (nm == "f64-vec") ||
        (nm == "f32-vec") ||
        (nm == "i32-vec") ||
        (nm == "u8-vec")) {
        nm
    } else {
        None
    }
}

/// Resolve a raw Alien type expression (following aliases and unwrapping refinements) to one of the six vector families, or nil.
// local
fn xar_t21_type_family(ty: Val, idx: Val, scope: String, depth: i64) -> Val {
    if (ty.is_none() || (depth >= 8)) {
        None
    } else if (symbolp(ty) && (!(al_eq(ty, true)))) {
        let low = xar_t21_strip_sigil(string_downcase(ty.to_string()));
        let fam = xar_t21_head_to_family(low);
        if (!fam.is_none()) {
            fam
        } else {
            let al = xar_t21_idx_get(idx, "alias/", low, scope);
            if (!al.is_none()) {
                xar_t21_type_family(al, idx, scope, al_wrap((depth + 1)))
            } else {
                None
            }
        }
    } else if (pairp(ty) && symbolp(head(ty)) && (!head(ty).is_none())) {
        let low = xar_t21_strip_sigil(string_downcase(head(ty).to_string()));
        let fam = xar_t21_head_to_family(low);
        if (!fam.is_none()) {
            fam
        } else {
            let al = xar_t21_idx_get(idx, "alias/", low, scope);
            if (!al.is_none()) {
                xar_t21_type_family(al, idx, scope, al_wrap((depth + 1)))
            } else if (pairp(tail(ty)) &&
                pairp(tail(tail(ty))) &&
                symbolp(head(tail(ty))) &&
                pairp(head(tail(tail(ty))))) {
                xar_t21_type_family(head(ty), idx, scope, al_wrap((depth + 1)))
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Human-readable label for a non-vector or unknown operand type in fail-closed diagnostics.
// local
fn xar_t21_nonvec_label(ty: Val, idx: Val, scope: String, depth: i64) -> String {
    if (ty.is_none() || (depth >= 8)) {
        "unknown"
    } else if (symbolp(ty) && (!(al_eq(ty, true)))) {
        let low = string_downcase(ty.to_string());
        if ((low == "any") || (low == "val")) {
            "unknown"
        } else {
            let al = xar_t21_idx_get(idx, "alias/", xar_t21_strip_sigil(low), scope);
            if (!al.is_none()) {
                xar_t21_nonvec_label(al, idx, scope, al_wrap((depth + 1)))
            } else {
                low
            }
        }
    } else if (pairp(ty) && symbolp(head(ty)) && (!head(ty).is_none())) {
        string_downcase(head(ty).to_string())
    } else {
        "unknown"
    }
}

/// Infer the vector family produced by a built-in vector constructor or vector-preserving builtin head, or nil.
// local
fn xar_t21_builtin_ret_ty(hn: String) -> Val {
    if ((hn == "vec") ||
        (hn == "__xa_vec_lit") ||
        (hn == "vec-make") ||
        (hn == "vec-set") ||
        (hn == "list->vec") ||
        (hn == "list-to-vec")) {
        sym("vec")
    } else if ((hn == "i64-vec-make") || (hn == "i64-vec-from-list") || (hn == "i64-vec-set")) {
        sym("i64-vec")
    } else if ((hn == "f64-vec-make") ||
        (hn == "f64-vec-from-list") ||
        (hn == "f64-vec-set") ||
        (hn == "f64-vec-add") ||
        (hn == "f64-vec-mul") ||
        (hn == "f64-vec-scale") ||
        (hn == "f64-vec-axpy")) {
        sym("f64-vec")
    } else if ((hn == "f32-vec-make") ||
        (hn == "f32-vec-from-list") ||
        (hn == "f32-vec-set") ||
        (hn == "f32-vec-add") ||
        (hn == "f32-vec-scale")) {
        sym("f32-vec")
    } else if ((hn == "i32-vec-make") ||
        (hn == "i32-vec-from-list") ||
        (hn == "i32-vec-set") ||
        (hn == "i32-vec-add")) {
        sym("i32-vec")
    } else if ((hn == "u8-vec-make") || (hn == "u8-vec-from-list") || (hn == "u8-vec-set")) {
        sym("u8-vec")
    } else {
        None
    }
}

/// Bind a list of `bind`/`mv-let` variables (possibly typed) into `vmap`.
// local
fn xar_t21_bind_vars(vs: Val, vmap: Val) -> Val {
    if (!pairp(vs)) {
        vmap
    } else {
        let (sym_2, ht, ty) = xar_split_let_lhs(head(vs));
        xar_t21_bind_vars(tail(vs), map_put(vmap, string_downcase(sym_2.to_string()), (if al_truthy(&(ht)) { ty } else { None })))
    }
}

/// Clear pattern-bound symbols from `vmap` (setting them to nil so they shadow outer names cleanly).
// local
fn xar_t21_shadow_pat(pat: Val, vmap: Val) -> Val {
    if (symbolp(pat) && (!pat.is_none()) && (!(al_eq(pat, true)))) {
        let s = string_downcase(pat.to_string());
        if ((s == "_") || (s == "else") || (al_at(s, 0) == 58)) {
            vmap
        } else {
            map_put(vmap, s, None)
        }
    } else if pairp(pat) {
        if (symbolp(head(pat)) &&
            (!head(pat).is_none()) &&
            (string_downcase(head(pat).to_string()) == "quote")) {
            vmap
        } else {
            xar_t21_shadow_pat_list(tail(pat), vmap)
        }
    } else {
        vmap
    }
}

/// Shadow every pattern variable across a sub-pattern list.
// local
fn xar_t21_shadow_pat_list(ps: Val, vmap: Val) -> Val {
    if (!pairp(ps)) {
        vmap
    } else {
        xar_t21_shadow_pat_list(tail(ps), xar_t21_shadow_pat(head(ps), vmap))
    }
}

/// Walk a list of expressions under `vmap`, returning `(values new-exprs inferred-types)`.
// local
fn xar_t21_walk_exprs(xs: Val, vmap: Val, idx: Val, scope: String, lang: String, acc_e: Val, acc_t: Val) -> Val {
    if (!pairp(xs)) {
        (reverse(acc_e), reverse(acc_t))
    } else {
        let (e, ty) = xar_t21_walk_expr(head(xs), vmap, idx, scope, lang);
        xar_t21_walk_exprs(tail(xs), vmap, idx, scope, lang, cons(e, acc_e), cons(ty, acc_t))
    }
}

/// Walk `let` / `let*` / `par-let` bindings, propagating declared or inferred RHS types into `inner`.
// local
fn xar_t21_walk_let(bs: Val, outer: Val, inner: Val, star: bool, idx: Val, scope: String, lang: String, acc: Val) -> Val {
    if (!pairp(bs)) {
        (reverse(acc), inner)
    } else {
        let b = head(bs);
        if (!(pairp(b) && pairp(tail(b)))) {
            xar_t21_walk_let(tail(bs), outer, inner, star, idx, scope, lang, cons(b, acc))
        } else {
            let (sym_2, ht, dty) = xar_split_let_lhs(head(b));
            let (e, ity) = xar_t21_walk_expr(head(tail(b)), (if al_truthy(&(star)) { inner } else { outer }), idx, scope, lang);
            let ty = (if al_truthy(&(ht)) { dty } else { ity });
            xar_t21_walk_let(tail(bs), outer, map_put(inner, string_downcase(sym_2.to_string()), ty), star, idx, scope, lang, cons(cons(head(b), cons(e, tail(tail(b)))), acc))
        }
    }
}

/// Walk `cond`, `case`, or `match` clauses, respecting pattern binder shadowing in `match`.
// local
fn xar_t21_walk_clauses(cls: Val, mode: String, vmap: Val, idx: Val, scope: String, lang: String, acc: Val) -> Val {
    if (!pairp(cls)) {
        reverse(acc)
    } else {
        let c = head(cls);
        if (!pairp(c)) {
            xar_t21_walk_clauses(tail(cls), mode, vmap, idx, scope, lang, cons(c, acc))
        } else {
            let vm1 = (if (mode == "match") { xar_t21_shadow_pat(head(c), vmap) } else { vmap });
            let (hd, _ht) = if (mode == "cond") {
    xar_t21_walk_expr(head(c), vmap, idx, scope, lang)
} else {
    (head(c), None)
};
            let (bs, _ts) = xar_t21_walk_exprs(tail(c), vm1, idx, scope, lang, None, None);
            xar_t21_walk_clauses(tail(cls), mode, vmap, idx, scope, lang, cons(cons(hd, bs), acc))
        }
    }
}

/// Unwrap a nullable `(? T)` type when passing through `__xar_t18_nonnil`.
// local
fn xar_t21_unwrap_opt(ty: Val) -> Val {
    if (pairp(ty) &&
        symbolp(head(ty)) &&
        (string_downcase(head(ty).to_string()) == "?") &&
        pairp(tail(ty))) {
        head(tail(ty))
    } else {
        ty
    }
}

/// Lower an unshadowed Pillar C vector builtin call into `(__xar_t21_vecop op fam args...)`, failing closed when unknown or mismatched.
// local
fn xar_t21_lower_vecop(hn: String, es: Val, ts: Val, idx: Val, scope: String, lang: String) -> Val {
    let want = xar_t21_vecop_arity(hn);
    let got = xar_proper_list_len(es);
    if (!(got == want)) {
        panic!("{}", concat("render: ", hn, " arity mismatch is not supported in ", lang));
    } else {
        let t0 = (if pairp(ts) { head(ts) } else { None });
        let fam0 = xar_t21_type_family(t0, idx, scope, 0);
        if fam0.is_none() {
            panic!("{}", concat("render: ", hn, " on ", xar_t21_nonvec_label(t0, idx, scope, 0), " is not supported in ", lang));
        } else if (hn == "vec-append") {
            let t1 = head(tail(ts));
            let fam1 = xar_t21_type_family(t1, idx, scope, 0);
            if fam1.is_none() {
                panic!("{}", concat("render: vec-append on ", xar_t21_nonvec_label(t1, idx, scope, 0), " is not supported in ", lang));
            } else if (!(fam0 == fam1)) {
                panic!("{}", concat("render: vec-append on ", fam0, " and ", fam1, " is not supported in ", lang));
            } else {
                (cons(sym("__xar_t21_vecop"), cons(hn, cons(fam0, es))), t0)
            }
        } else {
            (cons(sym("__xar_t21_vecop"), cons(hn, cons(fam0, es))), t0)
        }
    }
}

/// Walk one expression for Pillar C vector builtins, preserving all metadata slots of T15/T18/T18B markers.
// local
fn xar_t21_walk_expr(x: Val, vmap: Val, idx: Val, scope: String, lang: String) -> Val {
    if x.is_none() {
        (None, None)
    } else if al_eq(x, true) {
        (true, sym("bool"))
    } else if numberp(x) {
        (x, (if f64p(x) { sym("f64") } else { sym("i64") }))
    } else if stringp(x) {
        (x, sym("str"))
    } else if symbolp(x) {
        (x, vmap.get(string_downcase(x.to_string())))
    } else if (!(pairp(x) && al_truthy(&(xar_proper_list_p(x))) && symbolp(head(x)) && (!head(x).is_none()))) {
        if pairp(x) {
            let (es, _ts) = xar_t21_walk_exprs(x, vmap, idx, scope, lang, None, None);
            (es, None)
        } else {
            (x, None)
        }
    } else {
        let hd = head(x);
        let hn = string_downcase(head(x).to_string());
        if ((hn == "quote") || (hn == "quasiquote")) {
            (x, None)
        } else if ((hn == "->>") &&
            (!vmap.contains_key("->>")) &&
            al_truthy(&(xar_t21_forms_has_vecop_p(vec![tail(x)])))) {
            xar_t21_walk_expr(xar_desugar_thread(tail(x), None), vmap, idx, scope, lang)
        } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) && pairp(tail(x))) {
            let (bs, vm2) = xar_t21_walk_let(head(tail(x)), vmap, vmap, (hn == "let*"), idx, scope, lang, None);
            let (es, ts) = xar_t21_walk_exprs(tail(tail(x)), vm2, idx, scope, lang, None, None);
            (cons(hd, cons(bs, es)), (if ts.is_none() { None } else { head(reverse(ts)) }))
        } else if (((hn == "bind") || (hn == "mv-let")) && pairp(tail(x)) && pairp(tail(tail(x)))) {
            let (rhs, _rt) = xar_t21_walk_expr(nth(2, x), vmap, idx, scope, lang);
            let vm2 = xar_t21_bind_vars(head(tail(x)), vmap);
            let (es, ts) = xar_t21_walk_exprs(tail(tail(tail(x))), vm2, idx, scope, lang, None, None);
            (cons(hd, cons(head(tail(x)), cons(rhs, es))), (if ts.is_none() { None } else { head(reverse(ts)) }))
        } else if ((hn == "lambda") && pairp(tail(x))) {
            let vm2 = xar_t18b_bind_params(head(tail(x)), vmap);
            let (es, _ts) = xar_t21_walk_exprs(tail(tail(x)), vm2, idx, scope, lang, None, None);
            (cons(hd, cons(head(tail(x)), es)), None)
        } else if ((hn == "if") && (xar_proper_list_len(x) >= 3)) {
            let (es, ts) = xar_t21_walk_exprs(tail(x), vmap, idx, scope, lang, None, None);
            let ft = (if pairp(tail(ts)) { xar_t21_type_family(head(tail(ts)), idx, scope, 0) } else { None });
            let fe = (if pairp(tail(tail(ts))) { xar_t21_type_family(nth(2, ts), idx, scope, 0) } else { None });
            let rt = (if ((!ft.is_none()) && (ft == fe)) { head(tail(ts)) } else { None });
            (cons(hd, es), rt)
        } else if ((hn == "progn") || (hn == "with-arena")) {
            let (es, ts) = xar_t21_walk_exprs(tail(x), vmap, idx, scope, lang, None, None);
            (cons(hd, es), (if ts.is_none() { None } else { head(reverse(ts)) }))
        } else if (hn == "cond") {
            (cons(hd, xar_t21_walk_clauses(tail(x), "cond", vmap, idx, scope, lang, None)), None)
        } else if (((hn == "case") || (hn == "match")) && pairp(tail(x))) {
            let (sc, _st) = xar_t21_walk_expr(head(tail(x)), vmap, idx, scope, lang);
            (cons(hd, cons(sc, xar_t21_walk_clauses(tail(tail(x)), hn, vmap, idx, scope, lang, None))), None)
        } else if ((hn == "__xar_t18_nonnil") && pairp(tail(x))) {
            let (e2, t2) = xar_t21_walk_expr(head(tail(x)), vmap, idx, scope, lang);
            (vec![hd, e2], xar_t21_unwrap_opt(t2))
        } else if ((hn == "__xar_t18_as") && pairp(tail(x)) && pairp(tail(tail(x)))) {
            let (e2, _t2) = xar_t21_walk_expr(nth(2, x), vmap, idx, scope, lang);
            (vec![hd, head(tail(x)), e2], head(tail(x)))
        } else if ((hn == "__xar_t18b_dyn_pack") ||
            (hn == "__xar_t18b_dyn_call") ||
            (hn == "__xar_t15_call") ||
            (hn == "__xar_t15_generic") ||
            (hn == "__xar_t18_kind") ||
            (hn == "__xar_t18_nominal")) {
            if pairp(tail(x)) {
                let (es, _ts) = xar_t21_walk_exprs(tail(tail(x)), vmap, idx, scope, lang, None, None);
                (cons(hd, cons(head(tail(x)), es)), None)
            } else {
                (x, None)
            }
        } else if ((hn == "__xar_t18_field") && (xar_proper_list_len(x) == 4)) {
            let (e2, _t2) = xar_t21_walk_expr(nth(2, x), vmap, idx, scope, lang);
            (vec![hd, head(tail(x)), e2, nth(3, x)], None)
        } else {
            let (es, ts) = xar_t21_walk_exprs(tail(x), vmap, idx, scope, lang, None, None);
            let is_vecop = (
                (xar_t21_vecop_arity(hn) > 0) &&
                ((!vmap.contains_key(hn)) && (xar_t21_idx_get(idx, "def/", hn, scope)).is_none())
            );
            if al_truthy(&(is_vecop)) {
                xar_t21_lower_vecop(hn, es, ts, idx, scope, lang)
            } else {
                let bty = (if vmap.contains_key(hn) { None } else { xar_t21_builtin_ret_ty(hn) });
                (cons(hd, es), (if (!bty.is_none()) { bty } else { (if vmap.contains_key(hn) { None } else { xar_t21_idx_get(idx, "ret/", hn, scope) }) }))
            }
        }
    }
}

/// Split a `def` tail past optional `-> ret`, `!caps`, and `requires`/`ensures`/`decreases` clauses into `(values pre body)`.
// local
fn xar_t21_split_def_prefix(rest: Val, acc: Val) -> Val {
    if (!pairp(rest)) {
        (reverse(acc), None)
    } else if (symbolp(head(rest)) &&
        al_eq(head(rest), sym("->")) &&
        pairp(tail(rest)) &&
        pairp(tail(tail(rest)))) {
        xar_t21_split_def_prefix(tail(tail(rest)), cons(head(tail(rest)), cons(head(rest), acc)))
    } else if (pairp(tail(rest)) &&
        ((symbolp(head(rest)) &&
                (!head(rest).is_none()) &&
                (head(rest).to_string().len() > 1) &&
                (al_at(head(rest).to_string(), 0) == 33)) ||
            (pairp(head(rest)) &&
                symbolp(head(head(rest))) &&
                (!head(head(rest)).is_none()) &&
                (head(head(rest)).to_string().len() > 1) &&
                (al_at(head(head(rest)).to_string(), 0) == 33)))) {
        xar_t21_split_def_prefix(tail(rest), cons(head(rest), acc))
    } else if (pairp(tail(rest)) &&
        pairp(head(rest)) &&
        symbolp(head(head(rest))) &&
        (!head(head(rest)).is_none()) &&
        al_truthy(&({
            let ch = string_downcase(head(head(rest)).to_string());
            ((ch == "requires") || ((ch == "ensures") || (ch == "decreases")))
        }))) {
        xar_t21_split_def_prefix(tail(rest), cons(head(rest), acc))
    } else {
        (reverse(acc), rest)
    }
}

/// Walk a `def`/`def-`/`defun`/`defun-local` body under its declared parameter types.
// local
fn xar_t21_walk_def(f: Val, idx: Val, scope: String, lang: String) -> Val {
    let params = nth(2, f);
    let vmap = xar_t18b_bind_params(params, HashMap::new());
    let rest = tail(tail(tail(f)));
    let (pre, body) = xar_t21_split_def_prefix(rest, None);
    let (b2, _ts) = xar_t21_walk_exprs(body, vmap, idx, scope, lang, None, None);
    cons(head(f), cons(head(tail(f)), cons(params, xar_append_fast(pre, b2))))
}

/// Walk top-level and inline-module forms for Pillar C vector builtins.
// local
fn xar_t21_walk_forms(forms: Val, idx: Val, scope: String, lang: String, acc: Val) -> Val {
    if (!pairp(forms)) {
        reverse(acc)
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (!(pairp(f) && symbolp(head(f)) && (!head(f).is_none()))) {
            let (e2, _t) = xar_t21_walk_expr(f, HashMap::new(), idx, scope, lang);
            xar_t21_walk_forms(rem, idx, scope, lang, cons(e2, acc))
        } else {
            let hn = string_downcase(head(f).to_string());
            let flen = xar_proper_list_len(f);
            if ((hn == "module") && (flen >= 2) && symbolp(head(tail(f)))) {
                let body2 = xar_t21_walk_forms(tail(tail(f)), idx, string_downcase(head(tail(f)).to_string()), lang, None);
                xar_t21_walk_forms(rem, idx, scope, lang, cons(cons(head(f), cons(head(tail(f)), body2)), acc))
            } else if ((flen >= 3) &&
                ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) &&
                al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) {
                xar_t21_walk_forms(rem, idx, scope, lang, cons(xar_t21_walk_def(f, idx, scope, lang), acc))
            } else if al_truthy(&(xar_impl_form_p(f))) {
                let mems = xar_impl_members(f);
                let mems2 = xar_t21_walk_forms(mems, idx, scope, lang, None);
                let nf = if al_eq(tail(tail(f)), mems) {
                    cons(head(f), cons(head(tail(f)), mems2))
                } else {
                    cons(head(f), cons(head(tail(f)), cons(nth(2, f), mems2)))
                };
                xar_t21_walk_forms(rem, idx, scope, lang, cons(nf, acc))
            } else if ((hn == "struct") ||
                (hn == "defstruct") ||
                (hn == "data") ||
                (hn == "type") ||
                (hn == "trait") ||
                (hn == "import") ||
                (hn == "export") ||
                (hn == "defmacro")) {
                xar_t21_walk_forms(rem, idx, scope, lang, cons(f, acc))
            } else {
                let (e2, _t) = xar_t21_walk_expr(f, HashMap::new(), idx, scope, lang);
                xar_t21_walk_forms(rem, idx, scope, lang, cons(e2, acc))
            }
        }
    }
}

/// Entry point called by `xar-t11-prepare`: lower Pillar C vector builtins with six-family checking and fail-closed diagnostics.
pub fn xar_t21_prepare_vecops(forms: Val, lang: String) -> Val {
    if (!al_truthy(&(xar_t21_forms_has_vecop_p(vec![forms])))) {
        forms
    } else {
        let idx = xar_t21_build_idx(forms, "", HashMap::new());
        xar_t21_walk_forms(forms, idx, "", lang, None)
    }
}

/// Map `(op, fam)` to the checked Python or Erlang helper function name.
// local
fn xar_t21_snake_helper(op: String, fam: String, is_erl: bool) -> String {
    if (op == "vec-append") {
        if al_truthy(&(is_erl)) {
            if (fam == "u8-vec") {
                "al_vec_append_u8"
            } else if ((fam == "i32-vec") || (fam == "f32-vec")) {
                "al_vec_append32"
            } else {
                "al_vec_append"
            }
        } else if (fam == "i64-vec") {
            "al_i64_vec_append"
        } else if (fam == "f64-vec") {
            "al_f64_vec_append"
        } else if (fam == "f32-vec") {
            "al_f32_vec_append"
        } else if (fam == "i32-vec") {
            "al_i32_vec_append"
        } else if (fam == "u8-vec") {
            "al_u8_vec_append"
        } else {
            "al_vec_append"
        }
    } else if (op == "vec-push") {
        if (fam == "i64-vec") {
            "al_i64_vec_push"
        } else if (fam == "f64-vec") {
            "al_f64_vec_push"
        } else if (fam == "f32-vec") {
            "al_f32_vec_push"
        } else if (fam == "i32-vec") {
            "al_i32_vec_push"
        } else if (fam == "u8-vec") {
            "al_u8_vec_push"
        } else {
            "al_vec_push"
        }
    } else if (op == "vec-sub") {
        "al_vec_sub"
    } else if (op == "vec-take") {
        "al_vec_take"
    } else if (op == "vec-drop") {
        "al_vec_drop"
    } else {
        "al_vec_tail"
    }
}

/// Map `(op, fam)` to the checked Rust helper function name.
// local
fn xar_t21_rust_helper(op: String, fam: String) -> String {
    if (op == "vec-append") {
        if (fam == "u8-vec") {
            "al_vec_append_u8"
        } else if ((fam == "i32-vec") || (fam == "f32-vec")) {
            "al_vec_append_32"
        } else {
            "al_vec_append"
        }
    } else if (op == "vec-push") {
        if (fam == "i32-vec") {
            "al_vec_push_i32"
        } else if (fam == "u8-vec") {
            "al_vec_push_u8"
        } else if (fam == "f32-vec") {
            "al_vec_push_f32"
        } else {
            "al_vec_push"
        }
    } else if (op == "vec-sub") {
        "al_vec_sub"
    } else if (op == "vec-take") {
        "al_vec_take"
    } else if (op == "vec-drop") {
        "al_vec_drop"
    } else {
        "al_vec_tail"
    }
}

/// Map `(op, fam)` to the checked camelCase helper name for JS/TS, Go, Swift, or Kotlin.
// local
fn xar_t21_camel_helper(op: String, fam: String, lang: String) -> String {
    if (op == "vec-append") {
        "alVecAppend"
    } else if (op == "vec-push") {
        if (((lang == "js") || (lang == "ts")) && (fam == "i64-vec")) {
            "alVecPushI64"
        } else if (((lang == "go") || (lang == "swift")) && (fam == "i32-vec")) {
            "alVecPushI32"
        } else if (((lang == "go") || (lang == "swift")) && (fam == "u8-vec")) {
            "alVecPushU8"
        } else if (((lang == "go") || (lang == "swift")) && (fam == "f32-vec")) {
            "alVecPushF32"
        } else {
            "alVecPush"
        }
    } else if (op == "vec-sub") {
        "alVecSub"
    } else if (op == "vec-take") {
        "alVecTake"
    } else if (op == "vec-drop") {
        "alVecDrop"
    } else {
        "alVecTail"
    }
}

/// Render `(__xar_t21_vecop op fam args...)` for Python, JavaScript, TypeScript, and Rust.
pub fn xar_t21_render_pjtr(args: Val, env: Val, stbl: Val, lang: String) -> String {
    let op = head(args);
    let fam = head(tail(args));
    let vals = xar_render_expr_list(tail(tail(args)), env, stbl, lang, None);
    if (lang == "py") {
        concat(xar_t21_snake_helper(op, fam, None), "(", string_join(vals, ", "), ")")
    } else if ((lang == "js") || (lang == "ts")) {
        concat(xar_t21_camel_helper(op, fam, lang), "(", string_join(vals, ", "), ")")
    } else {
        let fn_ = xar_t21_rust_helper(op, fam);
        let raws = tail(tail(args));
        let a0 = if al_truthy(&(xar_t21_rust_is_bor_var_p(head(raws), stbl))) {
            head(vals)
        } else {
            concat("&(", head(vals), ")")
        };
        if (op == "vec-append") {
            let a1 = if al_truthy(&(xar_t21_rust_is_bor_var_p(head(tail(raws)), stbl))) {
                head(tail(vals))
            } else {
                concat("&(", head(tail(vals)), ")")
            };
            concat(fn_, "(", a0, ", ", a1, ")")
        } else if (op == "vec-tail") {
            concat(fn_, "(", a0, ")")
        } else {
            concat(fn_, "(", a0, ", ", string_join(tail(vals), ", "), ")")
        }
    }
}

/// Render `(__xar_t21_vecop op fam args...)` for Go.
pub fn xar_t21_render_go(args: Val, env: Val, stbl: Val) -> String {
    let op = head(args);
    let fam = head(tail(args));
    let vals = xar_go_render_expr_list(tail(tail(args)), env, stbl, None);
    concat(xar_t21_camel_helper(op, fam, "go"), "(", string_join(vals, ", "), ")")
}

/// Render `(__xar_t21_vecop op fam args...)` for C++20.
pub fn xar_t21_render_cpp(args: Val, env: Val, stbl: Val) -> String {
    let op = head(args);
    let vals = xar_cpp_render_expr_list(tail(tail(args)), env, stbl, None);
    let fn_ = (if (op == "vec-append") { "al_vec_append" } else { (if (op == "vec-push") { "al_vec_push" } else { (if (op == "vec-sub") { "al_vec_sub" } else { (if (op == "vec-take") { "al_vec_take" } else { (if (op == "vec-drop") { "al_vec_drop" } else { "al_vec_tail" }) }) }) }) });
    concat(fn_, "(", string_join(vals, ", "), ")")
}

/// Render `(__xar_t21_vecop op fam args...)` for Erlang, returning `(values code used)`.
pub fn xar_t21_render_erl(args: Val, env: Val, stbl: Val) -> Val {
    let op = head(args);
    let fam = head(tail(args));
    let (vals, u1) = xar_erl_expr_list(tail(tail(args)), env, stbl, None);
    (concat(xar_t21_snake_helper(op, fam, true), "(", string_join(vals, ", "), ")"), u1)
}

/// Render `(__xar_t21_vecop op fam args...)` for Swift.
pub fn xar_t21_render_swift(args: Val, env: Val, stbl: Val) -> String {
    let op = head(args);
    let fam = head(tail(args));
    let vals = xar_sw_render_expr_list(tail(tail(args)), env, stbl, None);
    concat(xar_t21_camel_helper(op, fam, "swift"), "(", string_join(vals, ", "), ")")
}

/// Render `(__xar_t21_vecop op fam args...)` for Kotlin.
pub fn xar_t21_render_kotlin(args: Val, env: Val, stbl: Val) -> String {
    let op = head(args);
    let fam = head(tail(args));
    let vals = xar_kt_render_expr_list(tail(tail(args)), env, stbl, None);
    concat(xar_t21_camel_helper(op, fam, "kotlin"), "(", string_join(vals, ", "), ")")
}

/// Test whether `body` calls helper `name(` so preludes emit only referenced helpers.
// local
fn xar_t21_uses_p(body: String, name: String) -> bool {
    xar_str_contains_p(body, concat(name, "("))
}

/// Emit checked Python prelude helpers for all six vector families used in `body`.
// local
fn xar_t21_py_prelude(body: String) -> String {
    let u_app = xar_t21_uses_p(body, "al_vec_append");
    let u_ai64 = xar_t21_uses_p(body, "al_i64_vec_append");
    let u_af64 = xar_t21_uses_p(body, "al_f64_vec_append");
    let u_af32 = xar_t21_uses_p(body, "al_f32_vec_append");
    let u_ai32 = xar_t21_uses_p(body, "al_i32_vec_append");
    let u_au8 = xar_t21_uses_p(body, "al_u8_vec_append");
    let u_p = xar_t21_uses_p(body, "al_vec_push");
    let u_pi64 = xar_t21_uses_p(body, "al_i64_vec_push");
    let u_pf64 = xar_t21_uses_p(body, "al_f64_vec_push");
    let u_pf32 = xar_t21_uses_p(body, "al_f32_vec_push");
    let u_pi32 = xar_t21_uses_p(body, "al_i32_vec_push");
    let u_pu8 = xar_t21_uses_p(body, "al_u8_vec_push");
    let u_tk = xar_t21_uses_p(body, "al_vec_take");
    let u_dr = xar_t21_uses_p(body, "al_vec_drop");
    let u_tl = xar_t21_uses_p(body, "al_vec_tail");
    let u_sub = al_or(
        xar_t21_uses_p(body, "al_vec_sub"),
        || (if al_truthy(&(u_tk)) { u_tk } else { (if al_truthy(&(u_dr)) { u_dr } else { u_tl }) })
    );
    let u_any_app = if al_truthy(&(u_app)) {
        u_app
    } else {
        if al_truthy(&(u_ai64)) {
            u_ai64
        } else {
            if al_truthy(&(u_af64)) {
                u_af64
            } else {
                if al_truthy(&(u_af32)) {
                    u_af32
                } else {
                    (if al_truthy(&(u_ai32)) { u_ai32 } else { u_au8 })
                }
            }
        }
    };
    concat(if al_truthy(&(u_any_app)) {
        concat("def _al_vec_append_max(a, b, max_len):\n", "    if not isinstance(a, list) or not isinstance(b, list): raise TypeError(\"vec-append: expected vector\")\n", "    if len(a) + len(b) > max_len: raise IndexError(\"vector size limit exceeded\")\n", "    return [*a, *b]\n")
    } else {
        ""
    }, if al_truthy(&(u_app)) {
        "def al_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)\n"
    } else {
        ""
    }, if al_truthy(&(u_ai64)) {
        "def al_i64_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)\n"
    } else {
        ""
    }, if al_truthy(&(u_af64)) {
        "def al_f64_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)\n"
    } else {
        ""
    }, if al_truthy(&(u_af32)) {
        "def al_f32_vec_append(a, b): return _al_vec_append_max(a, b, 134217724)\n"
    } else {
        ""
    }, if al_truthy(&(u_ai32)) {
        "def al_i32_vec_append(a, b): return _al_vec_append_max(a, b, 134217724)\n"
    } else {
        ""
    }, if al_truthy(&(u_au8)) {
        "def al_u8_vec_append(a, b): return _al_vec_append_max(a, b, 268435456)\n"
    } else {
        ""
    }, if al_truthy(&(u_p)) {
        concat("def al_vec_push(v, x):\n", "    if not isinstance(v, list): raise TypeError(\"vec-push: expected vector\")\n", "    if len(v) >= 33554432: raise IndexError(\"vector size limit exceeded\")\n", "    return [*v, x]\n")
    } else {
        ""
    }, if al_truthy(&(u_pi64)) {
        concat("def al_i64_vec_push(v, x):\n", "    if not isinstance(v, list): raise TypeError(\"vec-push: expected i64-vec\")\n", "    if type(x) is not int or x < -(1 << 63) or x > (1 << 63) - 1: raise ValueError(\"i64 out of range\")\n", "    if len(v) >= 33554432: raise IndexError(\"vector size limit exceeded\")\n", "    return [*v, x]\n")
    } else {
        ""
    }, if al_truthy(&(u_pf64)) {
        concat("def al_f64_vec_push(v, x):\n", "    if not isinstance(v, list): raise TypeError(\"vec-push: expected f64-vec\")\n", "    if type(x) not in (int, float): raise TypeError(\"f64-vec: expected number\")\n", "    if len(v) >= 33554432: raise IndexError(\"vector size limit exceeded\")\n", "    return [*v, float(x)]\n")
    } else {
        ""
    }, if al_truthy(&(u_pf32)) {
        concat("def al_f32_vec_push(v, x):\n", "    import math, struct\n", "    if not isinstance(v, list): raise TypeError(\"vec-push: expected f32-vec\")\n", "    if type(x) not in (int, float): raise TypeError(\"f32-vec: expected number\")\n", "    fx = float(x)\n", "    try: fx = struct.unpack(\"f\", struct.pack(\"f\", fx))[0]\n", "    except OverflowError: fx = math.copysign(float(\"inf\"), fx)\n", "    if len(v) >= 134217724: raise IndexError(\"vector size limit exceeded\")\n", "    return [*v, fx]\n")
    } else {
        ""
    }, if al_truthy(&(u_pi32)) {
        concat("def al_i32_vec_push(v, x):\n", "    if not isinstance(v, list): raise TypeError(\"vec-push: expected i32-vec\")\n", "    if type(x) is not int or x < -2147483648 or x > 2147483647: raise ValueError(\"i32 out of range\")\n", "    if len(v) >= 134217724: raise IndexError(\"vector size limit exceeded\")\n", "    return [*v, x]\n")
    } else {
        ""
    }, if al_truthy(&(u_pu8)) {
        concat("def al_u8_vec_push(v, x):\n", "    if not isinstance(v, list): raise TypeError(\"vec-push: expected u8-vec\")\n", "    if type(x) is not int or x < 0 or x > 255: raise ValueError(\"u8 out of range\")\n", "    if len(v) >= 268435456: raise IndexError(\"vector size limit exceeded\")\n", "    return [*v, x]\n")
    } else {
        ""
    }, if al_truthy(&(u_sub)) {
        concat("def al_vec_sub(v, lo, hi):\n", "    if not isinstance(v, list): raise TypeError(\"vec-sub: expected vector\")\n", "    if type(lo) is not int or type(hi) is not int: raise TypeError(\"vec-sub: expected integer bounds\")\n", "    if lo < 0 or hi < lo or hi > len(v): raise IndexError(\"Index out of bounds\")\n", "    return v[lo:hi]\n")
    } else {
        ""
    }, if al_truthy(&(u_tk)) {
        concat("def al_vec_take(v, k):\n", "    if not isinstance(v, list): raise TypeError(\"vec-take: expected vector\")\n", "    if type(k) is not int: raise TypeError(\"vec-take: expected integer\")\n", "    return al_vec_sub(v, 0, k)\n")
    } else {
        ""
    }, if al_truthy(&(u_dr)) {
        concat("def al_vec_drop(v, k):\n", "    if not isinstance(v, list): raise TypeError(\"vec-drop: expected vector\")\n", "    if type(k) is not int: raise TypeError(\"vec-drop: expected integer\")\n", "    return al_vec_sub(v, k, len(v))\n")
    } else {
        ""
    }, if al_truthy(&(u_tl)) {
        concat("def al_vec_tail(v):\n", "    if not isinstance(v, list): raise TypeError(\"vec-tail: expected vector\")\n", "    return al_vec_sub(v, 1, len(v))\n")
    } else {
        ""
    })
}

/// Emit checked family-preserving JavaScript or TypeScript prelude helpers for `alVecAppend` / `alVecPush*` / `alVecSub*`.
// local
fn xar_t21_jsts_prelude(body: String, ts: bool) -> String {
    let u_app = xar_t21_uses_p(body, "alVecAppend");
    let u_p = xar_t21_uses_p(body, "alVecPush");
    let u_pi64 = xar_t21_uses_p(body, "alVecPushI64");
    let u_tk = xar_t21_uses_p(body, "alVecTake");
    let u_dr = xar_t21_uses_p(body, "alVecDrop");
    let u_tl = xar_t21_uses_p(body, "alVecTail");
    let u_sub = al_or(
        xar_t21_uses_p(body, "alVecSub"),
        || (if al_truthy(&(u_tk)) { u_tk } else { (if al_truthy(&(u_dr)) { u_dr } else { u_tl }) })
    );
    let u_max = (if al_truthy(&(u_app)) { u_app } else { (if al_truthy(&(u_p)) { u_p } else { u_sub }) });
    let a = (if al_truthy(&(ts)) { ": any" } else { "" });
    let r = (if al_truthy(&(ts)) { ": any" } else { "" });
    concat(if al_truthy(&(u_max)) {
        concat("function _alVecMax(v", a, ")", (if al_truthy(&(ts)) { ": number" } else { "" }), " {\n", "  if (Array.isArray(v) || v instanceof Float64Array) return 33554432;\n", "  if (v instanceof Float32Array || v instanceof Int32Array) return 134217724;\n", "  if (v instanceof Uint8Array) return 268435456;\n", "  return -1;\n", "}\n")
    } else {
        ""
    }, if al_truthy(&(u_app)) {
        concat(if al_truthy(&(ts)) {
            concat("function alVecAppend(a: Readonly<Float64Array>, b: Readonly<Float64Array>): Float64Array;\n", "function alVecAppend(a: Readonly<Float32Array>, b: Readonly<Float32Array>): Float32Array;\n", "function alVecAppend(a: Readonly<Int32Array>, b: Readonly<Int32Array>): Int32Array;\n", "function alVecAppend(a: Readonly<Uint8Array>, b: Readonly<Uint8Array>): Uint8Array;\n", "function alVecAppend<T>(a: readonly T[], b: readonly T[]): T[];\n")
        } else {
            ""
        }, "function alVecAppend(a", a, ", b", a, ")", r, " {\n", "  const maxLen = _alVecMax(a);\n", "  if (maxLen < 0) throw new TypeError(\"vec-append: expected vector\");\n", "  if (_alVecMax(b) < 0 || a.constructor !== b.constructor) throw new TypeError(\"vec-append: vector family mismatch\");\n", "  if (a.length + b.length > maxLen) throw new RangeError(\"vector size limit exceeded\");\n", "  if (Array.isArray(a)) return [...a, ...b];\n", "  const out = new a.constructor(a.length + b.length);\n", "  out.set(a, 0); out.set(b, a.length); return out;\n", "}\n")
    } else {
        ""
    }, if al_truthy(&(u_p)) {
        concat(if al_truthy(&(ts)) {
            concat("function alVecPush(v: Readonly<Float64Array>, x: number | bigint): Float64Array;\n", "function alVecPush(v: Readonly<Float32Array>, x: number | bigint): Float32Array;\n", "function alVecPush(v: Readonly<Int32Array>, x: bigint): Int32Array;\n", "function alVecPush(v: Readonly<Uint8Array>, x: bigint): Uint8Array;\n", "function alVecPush<T>(v: readonly T[], x: T): T[];\n")
        } else {
            ""
        }, "function alVecPush(v", a, ", x", a, ")", r, " {\n", "  const maxLen = _alVecMax(v);\n", "  if (maxLen < 0) throw new TypeError(\"vec-push: expected vector\");\n", "  if (Array.isArray(v)) {\n", "    if (v.length >= maxLen) throw new RangeError(\"vector size limit exceeded\");\n", "    return [...v, x];\n", "  }\n", "  let elem", (if al_truthy(&(ts)) { ": number" } else { "" }), ";\n", "  if (v instanceof Float64Array) {\n", "    if (typeof x !== \"number\" && typeof x !== \"bigint\") throw new TypeError(\"f64-vec: expected number\");\n", "    elem = Number(x);\n", "  } else if (v instanceof Float32Array) {\n", "    if (typeof x !== \"number\" && typeof x !== \"bigint\") throw new TypeError(\"f32-vec: expected number\");\n", "    elem = Math.fround(Number(x));\n", "  } else if (v instanceof Int32Array) {\n", "    if (typeof x !== \"bigint\" || x < -2147483648n || x > 2147483647n) throw new RangeError(\"i32 out of range\");\n", "    elem = Number(x);\n", "  } else {\n", "    if (typeof x !== \"bigint\" || x < 0n || x > 255n) throw new RangeError(\"u8 out of range\");\n", "    elem = Number(x);\n", "  }\n", "  if (v.length >= maxLen) throw new RangeError(\"vector size limit exceeded\");\n", "  const out = new v.constructor(v.length + 1);\n", "  out.set(v, 0); out[v.length] = elem; return out;\n", "}\n")
    } else {
        ""
    }, if al_truthy(&(u_pi64)) {
        concat("function alVecPushI64(v", (if al_truthy(&(ts)) { ": readonly bigint[]" } else { "" }), ", x", (if al_truthy(&(ts)) { ": bigint" } else { "" }), ")", (if al_truthy(&(ts)) { ": bigint[]" } else { "" }), " {\n", "  if (!Array.isArray(v)) throw new TypeError(\"vec-push: expected i64-vec\");\n", "  if (typeof x !== \"bigint\" || x < -9223372036854775808n || x > 9223372036854775807n) throw new RangeError(\"i64 out of range\");\n", "  if (v.length >= 33554432) throw new RangeError(\"vector size limit exceeded\");\n", "  return [...v, x];\n", "}\n")
    } else {
        ""
    }, if al_truthy(&(u_sub)) {
        concat(if al_truthy(&(ts)) {
            concat("function alVecSub(v: Readonly<Float64Array>, lo: bigint, hi: bigint): Float64Array;\n", "function alVecSub(v: Readonly<Float32Array>, lo: bigint, hi: bigint): Float32Array;\n", "function alVecSub(v: Readonly<Int32Array>, lo: bigint, hi: bigint): Int32Array;\n", "function alVecSub(v: Readonly<Uint8Array>, lo: bigint, hi: bigint): Uint8Array;\n", "function alVecSub<T>(v: readonly T[], lo: bigint, hi: bigint): T[];\n")
        } else {
            ""
        }, "function alVecSub(v", a, ", lo", a, ", hi", a, ")", r, " {\n", "  if (_alVecMax(v) < 0) throw new TypeError(\"vec-sub: expected vector\");\n", "  if (typeof lo !== \"bigint\" || typeof hi !== \"bigint\") throw new TypeError(\"index must be an integer\");\n", "  const i = Number(lo), j = Number(hi);\n", "  if (i < 0 || j < i || j > v.length) throw new RangeError(\"Index out of bounds\");\n", "  return Array.isArray(v) ? v.slice(i, j) : new v.constructor(v.subarray(i, j));\n", "}\n")
    } else {
        ""
    }, if al_truthy(&(u_tk)) {
        concat(if al_truthy(&(ts)) {
            concat("function alVecTake(v: Readonly<Float64Array>, k: bigint): Float64Array;\n", "function alVecTake(v: Readonly<Float32Array>, k: bigint): Float32Array;\n", "function alVecTake(v: Readonly<Int32Array>, k: bigint): Int32Array;\n", "function alVecTake(v: Readonly<Uint8Array>, k: bigint): Uint8Array;\n", "function alVecTake<T>(v: readonly T[], k: bigint): T[];\n")
        } else {
            ""
        }, "function alVecTake(v", a, ", k", a, ")", r, " { return alVecSub(v, 0n, k); }\n")
    } else {
        ""
    }, if al_truthy(&(u_dr)) {
        concat(if al_truthy(&(ts)) {
            concat("function alVecDrop(v: Readonly<Float64Array>, k: bigint): Float64Array;\n", "function alVecDrop(v: Readonly<Float32Array>, k: bigint): Float32Array;\n", "function alVecDrop(v: Readonly<Int32Array>, k: bigint): Int32Array;\n", "function alVecDrop(v: Readonly<Uint8Array>, k: bigint): Uint8Array;\n", "function alVecDrop<T>(v: readonly T[], k: bigint): T[];\n")
        } else {
            ""
        }, "function alVecDrop(v", a, ", k", a, ")", r, " {\n", "  if (_alVecMax(v) < 0) throw new TypeError(\"vec-drop: expected vector\");\n", "  return alVecSub(v, k, BigInt(v.length));\n", "}\n")
    } else {
        ""
    }, if al_truthy(&(u_tl)) {
        concat(if al_truthy(&(ts)) {
            concat("function alVecTail(v: Readonly<Float64Array>): Float64Array;\n", "function alVecTail(v: Readonly<Float32Array>): Float32Array;\n", "function alVecTail(v: Readonly<Int32Array>): Int32Array;\n", "function alVecTail(v: Readonly<Uint8Array>): Uint8Array;\n", "function alVecTail<T>(v: readonly T[]): T[];\n")
        } else {
            ""
        }, "function alVecTail(v", a, ")", r, " {\n", "  if (_alVecMax(v) < 0) throw new TypeError(\"vec-tail: expected vector\");\n", "  return alVecSub(v, 1n, BigInt(v.length));\n", "}\n")
    } else {
        ""
    })
}

/// Emit checked family-preserving Rust prelude helpers for `al_vec_*` used in `body`.
// local
fn xar_t21_rust_prelude(body: String) -> String {
    let u_a = xar_t21_uses_p(body, "al_vec_append");
    let u_a32 = xar_t21_uses_p(body, "al_vec_append_32");
    let u_au8 = xar_t21_uses_p(body, "al_vec_append_u8");
    let u_p = xar_t21_uses_p(body, "al_vec_push");
    let u_pi32 = xar_t21_uses_p(body, "al_vec_push_i32");
    let u_pu8 = xar_t21_uses_p(body, "al_vec_push_u8");
    let u_pf32 = xar_t21_uses_p(body, "al_vec_push_f32");
    let u_tk = xar_t21_uses_p(body, "al_vec_take");
    let u_dr = xar_t21_uses_p(body, "al_vec_drop");
    let u_tl = xar_t21_uses_p(body, "al_vec_tail");
    let u_sub = al_or(
        xar_t21_uses_p(body, "al_vec_sub"),
        || (if al_truthy(&(u_tk)) { u_tk } else { (if al_truthy(&(u_dr)) { u_dr } else { u_tl }) })
    );
    concat(if (al_truthy(&(u_a)) || al_truthy(&(u_a32)) || al_truthy(&(u_au8))) {
        "fn _al_vec_append_max<T: Clone>(a: &[T], b: &[T], max_len: usize) -> Vec<T> { if a.len().checked_add(b.len()).map_or(true, |n| n > max_len) { panic!(\"vector size limit exceeded\"); } [a, b].concat() }\n"
    } else {
        ""
    }, if al_truthy(&(u_a)) {
        "fn al_vec_append<T: Clone>(a: &[T], b: &[T]) -> Vec<T> { _al_vec_append_max(a, b, 33554432) }\n"
    } else {
        ""
    }, if al_truthy(&(u_a32)) {
        "fn al_vec_append_32<T: Clone>(a: &[T], b: &[T]) -> Vec<T> { _al_vec_append_max(a, b, 134217724) }\n"
    } else {
        ""
    }, if al_truthy(&(u_au8)) {
        "fn al_vec_append_u8(a: &[u8], b: &[u8]) -> Vec<u8> { _al_vec_append_max(a, b, 268435456) }\n"
    } else {
        ""
    }, if al_truthy(&(u_p)) {
        "fn al_vec_push<T: Clone>(v: &[T], x: T) -> Vec<T> { if v.len() >= 33554432 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(x); out }\n"
    } else {
        ""
    }, if al_truthy(&(u_pi32)) {
        "fn al_vec_push_i32(v: &[i32], x: i64) -> Vec<i32> { let e = i32::try_from(x).expect(\"i32 out of range\"); if v.len() >= 134217724 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(e); out }\n"
    } else {
        ""
    }, if al_truthy(&(u_pu8)) {
        "fn al_vec_push_u8(v: &[u8], x: i64) -> Vec<u8> { let e = u8::try_from(x).expect(\"u8 out of range\"); if v.len() >= 268435456 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(e); out }\n"
    } else {
        ""
    }, if al_truthy(&(u_pf32)) {
        "fn al_vec_push_f32(v: &[f32], x: f64) -> Vec<f32> { if v.len() >= 134217724 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(x as f32); out }\n"
    } else {
        ""
    }, if al_truthy(&(u_sub)) {
        "fn al_vec_sub<T: Clone>(v: &[T], lo: i64, hi: i64) -> Vec<T> { if lo < 0 || hi < lo || (hi as usize) > v.len() { panic!(\"Index out of bounds\"); } v[lo as usize..hi as usize].to_vec() }\n"
    } else {
        ""
    }, if al_truthy(&(u_tk)) {
        "fn al_vec_take<T: Clone>(v: &[T], k: i64) -> Vec<T> { al_vec_sub(v, 0, k) }\n"
    } else {
        ""
    }, if al_truthy(&(u_dr)) {
        "fn al_vec_drop<T: Clone>(v: &[T], k: i64) -> Vec<T> { al_vec_sub(v, k, v.len() as i64) }\n"
    } else {
        ""
    }, if al_truthy(&(u_tl)) {
        "fn al_vec_tail<T: Clone>(v: &[T]) -> Vec<T> { al_vec_sub(v, 1, v.len() as i64) }\n"
    } else {
        ""
    })
}

/// Dispatch Pillar C prelude emission for Python, JavaScript, TypeScript, and Rust.
pub fn xar_t21_pjtr_prelude(body: String, lang: String) -> String {
    if (lang == "py") {
        xar_t21_py_prelude(body)
    } else if (lang == "js") {
        xar_t21_jsts_prelude(body, None)
    } else if (lang == "ts") {
        xar_t21_jsts_prelude(body, true)
    } else {
        xar_t21_rust_prelude(body)
    }
}

/// Emit checked family-preserving Go prelude helpers for `alVecAppend`, `alVecPush*`, and `alVecSub*`.
pub fn xar_t21_go_prelude(body: String) -> String {
    let u_app = xar_t21_uses_p(body, "alVecAppend");
    let u_p = xar_t21_uses_p(body, "alVecPush");
    let u_pi32 = xar_t21_uses_p(body, "alVecPushI32");
    let u_pu8 = xar_t21_uses_p(body, "alVecPushU8");
    let u_pf32 = xar_t21_uses_p(body, "alVecPushF32");
    let u_tk = xar_t21_uses_p(body, "alVecTake");
    let u_dr = xar_t21_uses_p(body, "alVecDrop");
    let u_tl = xar_t21_uses_p(body, "alVecTail");
    let u_sub = al_or(
        xar_t21_uses_p(body, "alVecSub"),
        || (if al_truthy(&(u_tk)) { u_tk } else { (if al_truthy(&(u_dr)) { u_dr } else { u_tl }) })
    );
    concat(if al_truthy(&(u_app)) {
        concat("func alVecMaxLen[T any](v []T) int {\n", "\tswitch any(v).(type) {\n", "\tcase []uint8:\n\t\treturn 268435456\n", "\tcase []int32, []float32:\n\t\treturn 134217724\n", "\tdefault:\n\t\treturn 33554432\n", "\t}\n}\n", "func alVecAppend[T any](a, b []T) []T {\n", "\tif len(a)+len(b) > alVecMaxLen(a) {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n", "\tout := make([]T, len(a)+len(b))\n", "\tcopy(out, a)\n\tcopy(out[len(a):], b)\n\treturn out\n}\n")
    } else {
        ""
    }, if al_truthy(&(u_p)) {
        concat("func alVecPush[T any](v []T, x T) []T {\n", "\tif len(v) >= 33554432 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n", "\tout := make([]T, len(v)+1)\n", "\tcopy(out, v)\n\tout[len(v)] = x\n\treturn out\n}\n")
    } else {
        ""
    }, if al_truthy(&(u_pi32)) {
        concat("func alVecPushI32(v []int32, x int64) []int32 {\n", "\tif x < -2147483648 || x > 2147483647 {\n\t\tpanic(\"i32 out of range\")\n\t}\n", "\tif len(v) >= 134217724 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n", "\tout := make([]int32, len(v)+1)\n", "\tcopy(out, v)\n\tout[len(v)] = int32(x)\n\treturn out\n}\n")
    } else {
        ""
    }, if al_truthy(&(u_pu8)) {
        concat("func alVecPushU8(v []uint8, x int64) []uint8 {\n", "\tif x < 0 || x > 255 {\n\t\tpanic(\"u8 out of range\")\n\t}\n", "\tif len(v) >= 268435456 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n", "\tout := make([]uint8, len(v)+1)\n", "\tcopy(out, v)\n\tout[len(v)] = uint8(x)\n\treturn out\n}\n")
    } else {
        ""
    }, if al_truthy(&(u_pf32)) {
        concat("func alVecPushF32(v []float32, x float64) []float32 {\n", "\tif len(v) >= 134217724 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n", "\tout := make([]float32, len(v)+1)\n", "\tcopy(out, v)\n\tout[len(v)] = float32(x)\n\treturn out\n}\n")
    } else {
        ""
    }, if al_truthy(&(u_sub)) {
        concat("func alVecSub[T any](v []T, lo, hi int64) []T {\n", "\tif lo < 0 || hi < lo || hi > int64(len(v)) {\n\t\tpanic(\"Index out of bounds\")\n\t}\n", "\tout := make([]T, hi-lo)\n", "\tcopy(out, v[lo:hi])\n\treturn out\n}\n")
    } else {
        ""
    }, if al_truthy(&(u_tk)) {
        "func alVecTake[T any](v []T, k int64) []T { return alVecSub(v, 0, k) }\n"
    } else {
        ""
    }, if al_truthy(&(u_dr)) {
        "func alVecDrop[T any](v []T, k int64) []T { return alVecSub(v, k, int64(len(v))) }\n"
    } else {
        ""
    }, if al_truthy(&(u_tl)) {
        "func alVecTail[T any](v []T) []T { return alVecSub(v, 1, int64(len(v))) }\n"
    } else {
        ""
    })
}

/// Checked C++20 `al_vec_push` definition validating six-family lane conversions, types, and max sizes.
pub fn xar_t21_cpp_vec_push_def() -> String {
    concat("template <typename C, typename V> inline C al_vec_push(C c, const V& v) {\n", "  using DC = std::decay_t<C>;\n", "  if constexpr (requires { typename DC::value_type; c.size(); c.push_back(std::declval<typename DC::value_type>()); } && !std::is_same_v<DC, std::string>) {\n", "    using E = typename DC::value_type;\n", "    using DV = std::decay_t<V>;\n", "    constexpr std::size_t max_len = std::is_same_v<E, uint8_t> ? 268435456u : ((std::is_same_v<E, int32_t> || std::is_same_v<E, float>) ? 134217724u : 33554432u);\n", "    if constexpr (std::is_same_v<E, uint8_t>) {\n", "      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"u8-vec: expected integer\");\n", "      const int64_t iv = static_cast<int64_t>(v);\n", "      if (iv < 0 || iv > 255) throw std::runtime_error(\"u8 out of range\");\n", "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n", "      c.push_back(static_cast<uint8_t>(iv));\n", "    } else if constexpr (std::is_same_v<E, int32_t>) {\n", "      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"i32-vec: expected integer\");\n", "      const int64_t iv = static_cast<int64_t>(v);\n", "      if (iv < -2147483648LL || iv > 2147483647LL) throw std::runtime_error(\"i32 out of range\");\n", "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n", "      c.push_back(static_cast<int32_t>(iv));\n", "    } else if constexpr (std::is_same_v<E, int64_t>) {\n", "      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"i64-vec: expected integer\");\n", "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n", "      c.push_back(static_cast<int64_t>(v));\n", "    } else if constexpr (std::is_same_v<E, float> || std::is_same_v<E, double>) {\n", "      if constexpr (!std::is_arithmetic_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"float-vec: expected number\");\n", "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n", "      c.push_back(static_cast<E>(v));\n", "    } else {\n", "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n", "      c.push_back(static_cast<E>(v));\n", "    }\n", "    return c;\n", "  } else { (void)v; throw std::runtime_error(\"vec-push: expected vector\"); }\n", "}\n")
}

/// Emit checked C++20 prelude helpers for `al_vec_append`, `al_vec_sub`, `al_vec_take`, `al_vec_drop`, and `al_vec_tail`.
pub fn xar_t21_cpp_prelude(body: String) -> String {
    let u_app = xar_t21_uses_p(body, "al_vec_append");
    let u_tk = xar_t21_uses_p(body, "al_vec_take");
    let u_dr = xar_t21_uses_p(body, "al_vec_drop");
    let u_tl = xar_t21_uses_p(body, "al_vec_tail");
    let u_sub = al_or(
        xar_t21_uses_p(body, "al_vec_sub"),
        || (if al_truthy(&(u_tk)) { u_tk } else { (if al_truthy(&(u_dr)) { u_dr } else { u_tl }) })
    );
    concat(if al_truthy(&(u_app)) {
        concat("template <typename E> inline std::vector<E> al_vec_append(const std::vector<E>& a, const std::vector<E>& b) {\n", "  constexpr std::size_t max_len = std::is_same_v<E, uint8_t> ? 268435456u : ((std::is_same_v<E, int32_t> || std::is_same_v<E, float>) ? 134217724u : 33554432u);\n", "  if (a.size() > max_len || b.size() > max_len - a.size()) throw std::out_of_range(\"vector size limit exceeded\");\n", "  std::vector<E> out; out.reserve(a.size() + b.size());\n", "  out.insert(out.end(), a.begin(), a.end());\n", "  out.insert(out.end(), b.begin(), b.end());\n", "  return out;\n", "}\n")
    } else {
        ""
    }, if al_truthy(&(u_sub)) {
        concat("template <typename E> inline std::vector<E> al_vec_sub(const std::vector<E>& v, int64_t lo, int64_t hi) {\n", "  if (lo < 0 || hi < lo || static_cast<std::size_t>(hi) > v.size()) throw std::out_of_range(\"Index out of bounds\");\n", "  return std::vector<E>(v.begin() + lo, v.begin() + hi);\n", "}\n")
    } else {
        ""
    }, if al_truthy(&(u_tk)) {
        "template <typename E> inline std::vector<E> al_vec_take(const std::vector<E>& v, int64_t k) { return al_vec_sub(v, 0, k); }\n"
    } else {
        ""
    }, if al_truthy(&(u_dr)) {
        "template <typename E> inline std::vector<E> al_vec_drop(const std::vector<E>& v, int64_t k) { return al_vec_sub(v, k, static_cast<int64_t>(v.size())); }\n"
    } else {
        ""
    }, if al_truthy(&(u_tl)) {
        "template <typename E> inline std::vector<E> al_vec_tail(const std::vector<E>& v) { return al_vec_sub(v, 1, static_cast<int64_t>(v.size())); }\n"
    } else {
        ""
    })
}

/// Emit checked Erlang prelude helpers for all six vector families used in `body`.
pub fn xar_t21_erl_prelude(body: String) -> String {
    let u_a = xar_t21_uses_p(body, "al_vec_append");
    let u_a32 = xar_t21_uses_p(body, "al_vec_append32");
    let u_au8 = xar_t21_uses_p(body, "al_vec_append_u8");
    let u_p = xar_t21_uses_p(body, "al_vec_push");
    let u_pi64 = xar_t21_uses_p(body, "al_i64_vec_push");
    let u_pi32 = xar_t21_uses_p(body, "al_i32_vec_push");
    let u_pu8 = xar_t21_uses_p(body, "al_u8_vec_push");
    let u_pf64 = xar_t21_uses_p(body, "al_f64_vec_push");
    let u_pf32 = xar_t21_uses_p(body, "al_f32_vec_push");
    let u_tk = xar_t21_uses_p(body, "al_vec_take");
    let u_dr = xar_t21_uses_p(body, "al_vec_drop");
    let u_tl = xar_t21_uses_p(body, "al_vec_tail");
    let u_sub = al_or(
        xar_t21_uses_p(body, "al_vec_sub"),
        || (if al_truthy(&(u_tk)) { u_tk } else { (if al_truthy(&(u_dr)) { u_dr } else { u_tl }) })
    );
    concat(if (al_truthy(&(u_a)) || al_truthy(&(u_a32)) || al_truthy(&(u_au8))) {
        concat("al_vec_append_max({al_vec, A}, {al_vec, B}, Max) when is_list(A), is_list(B) ->\n", "    case length(A) + length(B) =< Max of true -> {al_vec, A ++ B}; false -> erlang:error(badarg) end;\n", "al_vec_append_max(_, _, _) -> erlang:error(badarg).\n\n")
    } else {
        ""
    }, if al_truthy(&(u_a)) {
        "al_vec_append(A, B) -> al_vec_append_max(A, B, 33554432).\n\n"
    } else {
        ""
    }, if al_truthy(&(u_a32)) {
        "al_vec_append32(A, B) -> al_vec_append_max(A, B, 134217724).\n\n"
    } else {
        ""
    }, if al_truthy(&(u_au8)) {
        "al_vec_append_u8(A, B) -> al_vec_append_max(A, B, 268435456).\n\n"
    } else {
        ""
    }, if al_truthy(&(u_p)) {
        concat("al_vec_push({al_vec, V}, X) when is_list(V) ->\n", "    case length(V) < 33554432 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n", "al_vec_push(_, _) -> erlang:error(badarg).\n\n")
    } else {
        ""
    }, if al_truthy(&(u_pi64)) {
        concat("al_i64_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= -9223372036854775808, X =< 9223372036854775807 ->\n", "    case length(V) < 33554432 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n", "al_i64_vec_push(_, _) -> erlang:error(badarg).\n\n")
    } else {
        ""
    }, if al_truthy(&(u_pi32)) {
        concat("al_i32_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= -2147483648, X =< 2147483647 ->\n", "    case length(V) < 134217724 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n", "al_i32_vec_push(_, _) -> erlang:error(badarg).\n\n")
    } else {
        ""
    }, if al_truthy(&(u_pu8)) {
        concat("al_u8_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= 0, X =< 255 ->\n", "    case length(V) < 268435456 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n", "al_u8_vec_push(_, _) -> erlang:error(badarg).\n\n")
    } else {
        ""
    }, if al_truthy(&(u_pf64)) {
        concat("al_f64_vec_push({al_vec, V}, X) when is_list(V), is_number(X) ->\n", "    case length(V) < 33554432 of true -> {al_vec, V ++ [float(X)]}; false -> erlang:error(badarg) end;\n", "al_f64_vec_push(_, _) -> erlang:error(badarg).\n\n")
    } else {
        ""
    }, if al_truthy(&(u_pf32)) {
        concat("al_f32_vec_push({al_vec, V}, X) when is_list(V), is_number(X) ->\n", "    <<F:32/float>> = <<(float(X)):32/float>>,\n", "    case length(V) < 134217724 of true -> {al_vec, V ++ [F]}; false -> erlang:error(badarg) end;\n", "al_f32_vec_push(_, _) -> erlang:error(badarg).\n\n")
    } else {
        ""
    }, if al_truthy(&(u_sub)) {
        concat("al_vec_sub({al_vec, V}, Lo, Hi) when is_list(V), is_integer(Lo), is_integer(Hi), Lo >= 0, Lo =< Hi ->\n", "    case Hi =< length(V) of true -> {al_vec, lists:sublist(V, Lo + 1, Hi - Lo)}; false -> erlang:error(badarg) end;\n", "al_vec_sub(_, _, _) -> erlang:error(badarg).\n\n")
    } else {
        ""
    }, if al_truthy(&(u_tk)) {
        concat("al_vec_take({al_vec, V}, K) when is_list(V), is_integer(K) -> al_vec_sub({al_vec, V}, 0, K);\n", "al_vec_take(_, _) -> erlang:error(badarg).\n\n")
    } else {
        ""
    }, if al_truthy(&(u_dr)) {
        concat("al_vec_drop({al_vec, V}, K) when is_list(V), is_integer(K) -> al_vec_sub({al_vec, V}, K, length(V));\n", "al_vec_drop(_, _) -> erlang:error(badarg).\n\n")
    } else {
        ""
    }, if al_truthy(&(u_tl)) {
        concat("al_vec_tail({al_vec, V}) when is_list(V) -> al_vec_sub({al_vec, V}, 1, length(V));\n", "al_vec_tail(_) -> erlang:error(badarg).\n\n")
    } else {
        ""
    })
}

/// Emit checked family-preserving Swift prelude helpers for `alVecAppend`, `alVecPush*`, and `alVecSub*`.
pub fn xar_t21_swift_prelude(body: String) -> String {
    let u_app = xar_t21_uses_p(body, "alVecAppend");
    let u_p = xar_t21_uses_p(body, "alVecPush");
    let u_pi32 = xar_t21_uses_p(body, "alVecPushI32");
    let u_pu8 = xar_t21_uses_p(body, "alVecPushU8");
    let u_pf32 = xar_t21_uses_p(body, "alVecPushF32");
    let u_tk = xar_t21_uses_p(body, "alVecTake");
    let u_dr = xar_t21_uses_p(body, "alVecDrop");
    let u_tl = xar_t21_uses_p(body, "alVecTail");
    let u_sub = al_or(
        xar_t21_uses_p(body, "alVecSub"),
        || (if al_truthy(&(u_tk)) { u_tk } else { (if al_truthy(&(u_dr)) { u_dr } else { u_tl }) })
    );
    let code = concat(if al_truthy(&(u_app)) {
        concat("private func alVecAppend<T>(_ a: [T], _ b: [T]) -> [T] {\n", "    let maxLen = T.self == UInt8.self ? 268435456 : ((T.self == Int32.self || T.self == Float.self) ? 134217724 : 33554432)\n", "    if a.count + b.count > maxLen { fatalError(\"vector size limit exceeded\") }\n", "    return a + b\n}\n")
    } else {
        ""
    }, if al_truthy(&(u_p)) {
        concat("private func alVecPush<T>(_ v: [T], _ x: T) -> [T] {\n", "    if v.count >= 33554432 { fatalError(\"vector size limit exceeded\") }\n", "    return v + [x]\n}\n")
    } else {
        ""
    }, if al_truthy(&(u_pi32)) {
        concat("private func alVecPushI32(_ v: [Int32], _ x: Int64) -> [Int32] {\n", "    guard let e = Int32(exactly: x) else { fatalError(\"i32 out of range\") }\n", "    if v.count >= 134217724 { fatalError(\"vector size limit exceeded\") }\n", "    return v + [e]\n}\n")
    } else {
        ""
    }, if al_truthy(&(u_pu8)) {
        concat("private func alVecPushU8(_ v: [UInt8], _ x: Int64) -> [UInt8] {\n", "    guard let e = UInt8(exactly: x) else { fatalError(\"u8 out of range\") }\n", "    if v.count >= 268435456 { fatalError(\"vector size limit exceeded\") }\n", "    return v + [e]\n}\n")
    } else {
        ""
    }, if al_truthy(&(u_pf32)) {
        concat("private func alVecPushF32(_ v: [Float], _ x: Double) -> [Float] {\n", "    if v.count >= 134217724 { fatalError(\"vector size limit exceeded\") }\n", "    return v + [Float(x)]\n}\n")
    } else {
        ""
    }, if al_truthy(&(u_sub)) {
        concat("private func alVecSub<T>(_ v: [T], _ lo: Int64, _ hi: Int64) -> [T] {\n", "    if lo < 0 || hi < lo || hi > Int64(v.count) { fatalError(\"Index out of bounds\") }\n", "    return Array(v[Int(lo)..<Int(hi)])\n}\n")
    } else {
        ""
    }, if al_truthy(&(u_tk)) {
        "private func alVecTake<T>(_ v: [T], _ k: Int64) -> [T] { alVecSub(v, 0, k) }\n"
    } else {
        ""
    }, if al_truthy(&(u_dr)) {
        "private func alVecDrop<T>(_ v: [T], _ k: Int64) -> [T] { alVecSub(v, k, Int64(v.count)) }\n"
    } else {
        ""
    }, if al_truthy(&(u_tl)) {
        "private func alVecTail<T>(_ v: [T]) -> [T] { alVecSub(v, 1, Int64(v.count)) }\n"
    } else {
        ""
    });
    if (code.len() == 0) {
        ""
    } else {
        concat(code, "\n")
    }
}

/// Emit Kotlin six-family overloads for `alVecAppend` and `alVecPush`.
// local
fn xar_t21_kotlin_prelude_ap(u_app: bool, u_p: bool) -> String {
    concat(if al_truthy(&(u_app)) {
        concat("private fun <T> alVecAppend(a: List<T>, b: List<T>): List<T> { if (a.size + b.size > 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n", "private fun alVecAppend(a: LongArray, b: LongArray): LongArray { if (a.size + b.size > 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n", "private fun alVecAppend(a: DoubleArray, b: DoubleArray): DoubleArray { if (a.size + b.size > 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n", "private fun alVecAppend(a: FloatArray, b: FloatArray): FloatArray { if (a.size + b.size > 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n", "private fun alVecAppend(a: IntArray, b: IntArray): IntArray { if (a.size + b.size > 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n", "private fun alVecAppend(a: ByteArray, b: ByteArray): ByteArray { if (a.size + b.size > 268435456) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n")
    } else {
        ""
    }, if al_truthy(&(u_p)) {
        concat("private fun <T> alVecPush(v: List<T>, x: T): List<T> { if (v.size >= 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x }\n", "private fun alVecPush(v: LongArray, x: Long): LongArray { if (v.size >= 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x }\n", "private fun alVecPush(v: DoubleArray, x: Double): DoubleArray { if (v.size >= 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x }\n", "private fun alVecPush(v: FloatArray, x: Double): FloatArray { if (v.size >= 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x.toFloat() }\n", "private fun alVecPush(v: IntArray, x: Long): IntArray { if (x < Int.MIN_VALUE || x > Int.MAX_VALUE) throw IllegalArgumentException(\"i32 out of range\"); if (v.size >= 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x.toInt() }\n", "private fun alVecPush(v: ByteArray, x: Long): ByteArray { if (x < 0L || x > 255L) throw IllegalArgumentException(\"u8 out of range\"); if (v.size >= 268435456) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x.toByte() }\n")
    } else {
        ""
    })
}

/// Emit Kotlin six-family overloads for `alVecSub`, `alVecTake`, `alVecDrop`, and `alVecTail`.
// local
fn xar_t21_kotlin_prelude_slice(u_sub: bool, u_tk: bool, u_dr: bool, u_tl: bool) -> String {
    concat(if al_truthy(&(u_sub)) {
        concat("private fun <T> alVecSub(v: List<T>, lo: Long, hi: Long): List<T> { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.subList(lo.toInt(), hi.toInt()).toList() }\n", "private fun alVecSub(v: LongArray, lo: Long, hi: Long): LongArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n", "private fun alVecSub(v: DoubleArray, lo: Long, hi: Long): DoubleArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n", "private fun alVecSub(v: FloatArray, lo: Long, hi: Long): FloatArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n", "private fun alVecSub(v: IntArray, lo: Long, hi: Long): IntArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n", "private fun alVecSub(v: ByteArray, lo: Long, hi: Long): ByteArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n")
    } else {
        ""
    }, if al_truthy(&(u_tk)) {
        concat("private fun <T> alVecTake(v: List<T>, k: Long): List<T> = alVecSub(v, 0L, k)\n", "private fun alVecTake(v: LongArray, k: Long): LongArray = alVecSub(v, 0L, k)\n", "private fun alVecTake(v: DoubleArray, k: Long): DoubleArray = alVecSub(v, 0L, k)\n", "private fun alVecTake(v: FloatArray, k: Long): FloatArray = alVecSub(v, 0L, k)\n", "private fun alVecTake(v: IntArray, k: Long): IntArray = alVecSub(v, 0L, k)\n", "private fun alVecTake(v: ByteArray, k: Long): ByteArray = alVecSub(v, 0L, k)\n")
    } else {
        ""
    }, if al_truthy(&(u_dr)) {
        concat("private fun <T> alVecDrop(v: List<T>, k: Long): List<T> = alVecSub(v, k, v.size.toLong())\n", "private fun alVecDrop(v: LongArray, k: Long): LongArray = alVecSub(v, k, v.size.toLong())\n", "private fun alVecDrop(v: DoubleArray, k: Long): DoubleArray = alVecSub(v, k, v.size.toLong())\n", "private fun alVecDrop(v: FloatArray, k: Long): FloatArray = alVecSub(v, k, v.size.toLong())\n", "private fun alVecDrop(v: IntArray, k: Long): IntArray = alVecSub(v, k, v.size.toLong())\n", "private fun alVecDrop(v: ByteArray, k: Long): ByteArray = alVecSub(v, k, v.size.toLong())\n")
    } else {
        ""
    }, if al_truthy(&(u_tl)) {
        concat("private fun <T> alVecTail(v: List<T>): List<T> = alVecSub(v, 1L, v.size.toLong())\n", "private fun alVecTail(v: LongArray): LongArray = alVecSub(v, 1L, v.size.toLong())\n", "private fun alVecTail(v: DoubleArray): DoubleArray = alVecSub(v, 1L, v.size.toLong())\n", "private fun alVecTail(v: FloatArray): FloatArray = alVecSub(v, 1L, v.size.toLong())\n", "private fun alVecTail(v: IntArray): IntArray = alVecSub(v, 1L, v.size.toLong())\n", "private fun alVecTail(v: ByteArray): ByteArray = alVecSub(v, 1L, v.size.toLong())\n")
    } else {
        ""
    })
}

/// Emit checked six-family Kotlin prelude helpers referenced by `body`.
pub fn xar_t21_kotlin_prelude(body: String) -> String {
    let u_app = xar_t21_uses_p(body, "alVecAppend");
    let u_p = xar_t21_uses_p(body, "alVecPush");
    let u_tk = xar_t21_uses_p(body, "alVecTake");
    let u_dr = xar_t21_uses_p(body, "alVecDrop");
    let u_tl = xar_t21_uses_p(body, "alVecTail");
    let u_sub = al_or(
        xar_t21_uses_p(body, "alVecSub"),
        || (if al_truthy(&(u_tk)) { u_tk } else { (if al_truthy(&(u_dr)) { u_dr } else { u_tl }) })
    );
    let code = concat(xar_t21_kotlin_prelude_ap(u_app, u_p), xar_t21_kotlin_prelude_slice(u_sub, u_tk, u_dr, u_tl));
    if (code.len() == 0) {
        ""
    } else {
        concat(code, "\n")
    }
}

