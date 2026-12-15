// [Alien pure view (rust) | 108 fns, 0 structs | 11 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Hygienic Result short-circuiting binders for (cons t val) / (cons nil err).
// macro
pub fn xao_let_ok(bnds: Val, body: Val) -> Val {
    if bnds.is_none() {
        if body.is_none() {
            None
        } else if tail(body).is_none() {
            head(body)
        } else {
            vec![sym("progn"), unquote_splicing(body)]
        }
    } else {
        let b = head(bnds);
        vec![sym("let"), vec![vec![sym("res#"), nth(1, b)]], vec![sym("if"), vec![sym("null"), vec![sym("car"), sym("res#")]], sym("res#"), vec![sym("let"), vec![vec![head(b), vec![sym("cdr"), sym("res#")]]], vec![sym("xao-let-ok"), tail(bnds), unquote_splicing(body)]]]]
    }
}

/// Hygienic Result short-circuiting binder that invokes a custom error handler on failure.
// macro
pub fn xao_let_ok_or(err_fn: Val, bnds: Val, body: Val) -> Val {
    if bnds.is_none() {
        if body.is_none() {
            None
        } else if tail(body).is_none() {
            head(body)
        } else {
            vec![sym("progn"), unquote_splicing(body)]
        }
    } else {
        let b = head(bnds);
        vec![sym("let"), vec![vec![sym("res#"), nth(1, b)]], vec![sym("if"), vec![sym("null"), vec![sym("car"), sym("res#")]], vec![err_fn, vec![sym("cdr"), sym("res#")]], vec![sym("let"), vec![vec![head(b), vec![sym("cdr"), sym("res#")]]], vec![sym("xao-let-ok-or"), err_fn, tail(bnds), unquote_splicing(body)]]]]
    }
}

/// Checked fixnum binary constant-folding helper (single-eval, zero capture).
// macro
pub fn xao_fold_fx_bin(op: Val, a: Val, b: Val) -> Val {
    vec![sym("let"), vec![vec![sym("a#"), a], vec![sym("b#"), b]], vec![sym("if"), vec![sym("and"), vec![sym("xao-fixnum-fits"), sym("a#")], vec![sym("xao-fixnum-fits"), sym("b#")]], vec![sym("xao-fold-fixnum-result"), vec![op, sym("a#"), sym("b#")]], vec![sym("cons"), None, None]]]
}

/// Concise law builder: quotes name, vars, lhs, rhs, fwd-pure, bwd-pure.
// macro
pub fn xao_def_law(name: Val, is_bidi: Val, vars: Val, lhs: Val, rhs: Val, opts: Val) -> Val {
    let fp = al_list_head_or(opts, None);
    let bp = (if (pairp(opts) && pairp(tail(opts))) { head(tail(opts)) } else { None });
    let fr = if (pairp(opts) && pairp(tail(opts)) && pairp(tail(tail(opts)))) {
        nth(2, opts)
    } else {
        None
    };
    let br = if (pairp(opts) && pairp(tail(opts)) && pairp(tail(tail(opts))) && pairp(tail(tail(tail(opts))))) {
        nth(3, opts)
    } else {
        None
    };
    vec![sym("xao-make-law-ex"), vec![sym("quote"), name], is_bidi, vec![sym("quote"), vars], vec![sym("quote"), lhs], vec![sym("quote"), rhs], vec![sym("quote"), fp], vec![sym("quote"), bp], fr, br]
}

/// Eager self-test runner (runs every form without short-circuiting) + kept check.
// macro
pub fn xao_all_pass(forms: Val) -> Val {
    if forms.is_none() {
        vec![sym("not"), None]
    } else if tail(forms).is_none() {
        head(forms)
    } else {
        vec![sym("let"), vec![vec![sym("ok#"), head(forms)], vec![sym("rest#"), vec![sym("xao-all-pass"), unquote_splicing(tail(forms))]]], vec![sym("and"), sym("ok#"), sym("rest#")]]
    }
}

/// Self-test helper asserting that an expression survives optimization unchanged.
// macro
pub fn xao_st_kept(name: Val, expr: Val, laws: Val) -> Val {
    vec![sym("let"), vec![vec![sym("e#"), expr]], vec![sym("xao-st-check-opt"), name, sym("e#"), sym("e#"), laws]]
}

/// Discovered pure macro (via alien-fmt --discover-macros)
/// Check that a form is a proper list of an exact length.
// macro
pub fn xao_list_len_eq(xs: Val, n: Val) -> Val {
    vec![sym("fx="), vec![sym("xao-proper-list-len"), xs], n]
}

/// List of strings.
pub type XaoStrList = Vec<String>;

/// List of symbols.
pub type XaoSymList = Vec<Symbol>;

/// List of integer e-node / e-class IDs.
pub type XaoIntList = Vec<i64>;

/// List of rewrite guard requirements ((var . kind) pairs).
pub type XaoReqList = Vec<(Symbol, Symbol)>;

/// Set of string keys (type parameter scopes, seen theorem/binder names, visited module paths).
pub type XaoStrSet = HashMap<String, bool>;

/// Unique linear builder for string sets.
pub type XaoUniqStrSet = HashMap<String, bool>;

/// Set of symbol keys (built-in law names, relevant ops, impure functions, macro names).
pub type XaoSymSet = HashMap<Symbol, bool>;

/// Unique linear builder for symbol sets.
pub type XaoUniqSymSet = HashMap<Symbol, bool>;

/// Lexical/top-level shadow set: key present means the name is not the builtin; value `t` marks a genuine value
/// binding, `'type` a struct/ADT type name that names no runtime value (referencing it traps).
pub type XaoShadowSet = HashMap<Val, Val>;

/// Unique linear builder for lexical/top-level shadow sets (same `t` vs `'type` value convention).
pub type XaoUniqShadowSet = HashMap<Val, Val>;

/// Set of integer node/class IDs (reduced markers, visited extraction classes).
pub type XaoIntSet = HashMap<i64, bool>;

/// Unique linear builder for integer ID sets.
pub type XaoUniqIntSet = HashMap<i64, bool>;

/// Union-find parent table mapping e-node/e-class IDs to parent IDs.
pub type XaoIntMap = HashMap<i64, i64>;

/// Unique linear builder for union-find parent tables.
pub type XaoUniqIntMap = HashMap<i64, i64>;

/// Substitution environment mapping pattern variable symbols to e-class/e-node IDs.
pub type XaoSymIntMap = HashMap<Symbol, i64>;

/// Unique linear builder for pattern-variable-to-ID environments.
pub type XaoUniqSymIntMap = HashMap<Symbol, i64>;

/// Symbol-keyed map to strings (Lean 4 certificate variable-to-term environment).
pub type XaoSymStrMap = HashMap<Symbol, String>;

/// Symbol-keyed map to arbitrary values (known int/fix/list var info, sexp substitution envs, pred envs).
pub type XaoSymAnyMap = HashMap<Symbol, Val>;

/// Name-indexed map of compiled rewrite law vectors.
pub type XaoLawMap = HashMap<Symbol, Vec<Val>>;

/// Unique linear builder for name-indexed law maps.
pub type XaoUniqLawMap = HashMap<Symbol, Vec<Val>>;

/// E-graph raw node table mapping e-node IDs to node-data vectors.
pub type XaoRawTable = HashMap<i64, Vec<Val>>;

/// E-graph hash-cons table mapping canonical e-nodes to canonical e-node IDs.
pub type XaoHconsMap = HashMap<Val, i64>;

/// Unique linear builder for e-graph hash-cons tables.
pub type XaoUniqHconsMap = HashMap<Val, i64>;

/// E-graph class membership table mapping root class IDs to member node ID lists.
pub type XaoClassMap = HashMap<i64, XaoIntList>;

/// Unique linear builder for e-graph class membership tables.
pub type XaoUniqClassMap = HashMap<i64, XaoIntList>;

/// Operator index mapping operator symbols to lists of canonical e-node IDs.
pub type XaoOpnidsMap = HashMap<Symbol, XaoIntList>;

/// Unique linear builder for operator-to-node-ID indices.
pub type XaoUniqOpnidsMap = HashMap<Symbol, XaoIntList>;

/// Operator index mapping operator symbols to lists of directed rewrite rule vectors.
pub type XaoOpRulesMap = HashMap<Symbol, Vec<Vec<Val>>>;

/// Sparse extraction costs for graphs too large for the packed table.
pub type XaoSparseCosts = HashMap<i64, (i64, i64)>;

/// Unique builder preserves the same cost and node tie-breaks beyond the packed capacity.
pub type XaoUniqSparseCosts = HashMap<i64, (i64, i64)>;

/// Proof-graph adjacency table mapping e-node IDs to incident edge records.
pub type XaoAdjMap = HashMap<i64, Vec<Vec<Val>>>;

/// Unique linear builder for proof-graph adjacency tables.
pub type XaoUniqAdjMap = HashMap<i64, Vec<Vec<Val>>>;

/// BFS parent table mapping visited e-node IDs to (parent-nid . (fwd-p . edge)) records.
pub type XaoBfsParMap = HashMap<i64, (i64, (bool, Vec<Val>))>;

/// Unique linear builder for BFS parent tables.
pub type XaoUniqBfsParMap = HashMap<i64, (i64, (bool, Vec<Val>))>;

/// Module export table mapping lowercased module names to exported shadow symbol sets.
pub type XaoModExports = HashMap<String, XaoShadowSet>;

/// CLI options map keyed by option name strings.
pub type XaoOptsMap = HashMap<String, Val>;

/// Write text to stdout without duplicating a trailing newline.
// !caps: !io
pub fn xao_write_stdout(s: String) -> Val {
    let n = s.len();
    if (n == 0) {
        None
    } else if (al_at(s, -1) == 10) {
        print((&s[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        print(s)
    }
}

/// Write text to stderr, falling back to stdout if /dev/stderr is absent.
// !caps: (!io !fs)
pub fn xao_write_stderr(s: String) -> Val {
    let n = s.len();
    if (n == 0) {
        None
    } else if (!sys_stat("/dev/stderr").is_none()) {
        if (al_at(s, -1) == 10) {
            print_err((&s[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            print_err(s)
        }
    } else {
        xao_write_stdout(s)
    }
}

/// Report a fatal xa_opt CLI error to stderr and return exit code 1.
// !caps: (!io !fs)
pub fn xao_err(msg: String) -> i64 {
    xao_write_stderr(concat("xa_opt: error: ", msg, "\n"));
    1
}

/// Tail-recursively prepend reversed list elements onto a tail (proper list or dotted atom) without stack growth.
pub fn xao_rev_append(rxs: Val, tail_2: Val) -> Val {
    if rxs.is_none() {
        tail_2
    } else {
        xao_rev_append(tail(rxs), cons(head(rxs), tail_2))
    }
}

/// Concatenate two proper lists in O(n) via tail-recursive reverse-append.
pub fn xao_append_fast<A>(xs: Vec<A>, ys: Vec<A>) -> Vec<A> {
    xao_rev_append(reverse(xs), ys)
}

/// Check that a value is a proper list whose every element satisfies a checked predicate.
pub fn xao_proper_list_all_p(xs: Val, pred: impl Fn(Val) -> bool) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(xs) && al_truthy(&(pred(head(xs))))) {
        xao_proper_list_all_p(tail(xs), pred)
    } else {
        None
    }
}

/// Tail-recursive proper-list length counter returning -1 on dotted lists.
pub fn xao_proper_list_len_loop(xs: Val, acc: i64) -> i64 {
    if xs.is_none() {
        acc
    } else if pairp(xs) {
        xao_proper_list_len_loop(tail(xs), al_wrap((acc + 1)))
    } else {
        -1
    }
}

/// Return the length of a proper list, or -1 if the value is improper/dotted.
pub fn xao_proper_list_len(xs: Val) -> i64 {
    xao_proper_list_len_loop(xs, 0)
}

/// Return true if a value is a non-nil symbol.
pub fn xao_non_nil_sym_p(x: Val) -> bool {
    (symbolp(x) && (!x.is_none()))
}

/// Verify that every element of a proper list is a symbol (used for law variable lists).
pub fn xao_all_symbols_p(xs: Val) -> bool {
    xao_proper_list_all_p(xs, symbolp)
}

/// Return true if a symbol is a valid effect parameter (!e, not a builtin cap, !pure, unique base, or containing '/').
pub fn xao_eparam_sym_p(x: Val) -> bool {
    if al_truthy(&(xao_non_nil_sym_p(x))) {
        {
            let raw = x.to_string();
            if (raw.len() > 1) {
                if (al_at(raw, 0) == 33) {
                    if (!al_truthy(&(xao_str_has_slash(raw)))) {
                        {
                            let low = string_downcase((&raw[1..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                            (
                                (!al_truthy(&(xao_cap_name_valid_p(low)))) &&
                                ((!(low == "pure")) && (!al_truthy(&(xao_type_fbip_base_p(low)))))
                            )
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
    } else {
        None
    }
}

/// Trait names name a Wave-T9C trait, never a builtin type, effect sigil or module-qualified symbol, so a constraint
/// naming one of those is malformed and must fail closed rather than silently type-check.
pub fn xao_trait_name_p(x: Val) -> bool {
    if al_truthy(&(xao_non_nil_sym_p(x))) {
        {
            let low = string_downcase(x.to_string());
            (
                (low.len() > 0) &&
                (
                    (!(al_at(low, 0) == 33)) &&
                    (
                        (!al_truthy(&(xao_str_has_slash(low)))) &&
                        (!al_truthy(&(xao_reserved_type_alias_name_p(low))))
                    )
                )
            )
        }
    } else {
        None
    }
}

/// Validate every trait name in a constrained generic binder `(tyvar Trait1 Trait2 ...)`, rejecting
/// non-trait names and duplicate trait bounds on the same type variable.
// local
fn xao_trait_names_valid_loop(xs: Val, seen: Val) -> bool {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else if (!al_truthy(&(xao_trait_name_p(head(xs))))) {
        None
    } else {
        let low = string_downcase(head(xs).to_string());
        if seen.contains_key(low) {
            None
        } else {
            xao_trait_names_valid_loop(tail(xs), map_put(seen, low, true))
        }
    }
}

/// Recognize a Wave-T9C constrained generic binder `(tyvar Trait1 ...)` in a def header tail; empty or
/// 1-element lists, non-symbol members, builtin types in trait position, or duplicate trait bounds are rejected.
pub fn xao_fn_hdr_constraint_p(x: Val) -> bool {
    if pairp(x) {
        if al_truthy(&(xao_proper_list_p(x))) {
            if pairp(tail(x)) {
                if al_truthy(&(xao_non_nil_sym_p(head(x)))) {
                    xao_trait_names_valid_loop(tail(x), HashMap::new())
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

/// Reduce a header-tail entry to the binder it introduces: the tyvar of a `(tyvar TraitName)` constraint, else itself.
pub fn xao_fn_hdr_param_binder(p: Val) -> Val {
    if pairp(p) {
        head(p)
    } else {
        p
    }
}

/// Validate generic type, constrained `(tyvar TraitName)`, and effect parameter symbols in a function header,
/// rejecting empty, duplicate, and invalid ! names.
pub fn xao_fn_hdr_params_valid_loop(xs: Val, seen: Val) -> bool {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else {
        let p0 = head(xs);
        let cstr = pairp(p0);
        let p = xao_fn_hdr_param_binder(p0);
        if ((al_truthy(&(cstr)) && (!al_truthy(&(xao_fn_hdr_constraint_p(p0))))) ||
            (!al_truthy(&(xao_non_nil_sym_p(p))))) {
            None
        } else {
            let low = string_downcase(p.to_string());
            if (low.len() == 0) {
                None
            } else if (al_at(low, 0) == 58) {
                None
            } else if al_truthy(&(xao_str_has_slash(low))) {
                None
            } else if seen.contains_key(low) {
                None
            } else if (al_at(low, 0) == 33) {
                if ((!al_truthy(&(cstr))) && al_truthy(&(xao_eparam_sym_p(p)))) {
                    xao_fn_hdr_params_valid_loop(tail(xs), map_put(seen, low, true))
                } else {
                    None
                }
            } else if al_truthy(&(xao_reserved_type_alias_name_p(low))) {
                None
            } else {
                xao_fn_hdr_params_valid_loop(tail(xs), map_put(seen, low, true))
            }
        }
    }
}

/// Tail-recursively extract either value type params (want-eff=nil) or effect params (want-eff=t) from a header tail,
/// reporting a constrained `(tyvar TraitName)` binder as the plain value type param `tyvar`.
pub fn xao_fn_hdr_filter_params_loop(xs: Val, want_eff: bool, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let p0 = head(xs);
        let is_eff = (if (!pairp(p0)) { xao_sym_bang_p(p0) } else { None });
        xao_fn_hdr_filter_params_loop(tail(xs), want_eff, (if al_eq(is_eff, want_eff) { cons(xao_fn_hdr_param_binder(p0), acc) } else { acc }))
    }
}

/// Validate a def/def-/defun/defun-local header: a non-empty symbol or (name p1 ...) of unique type, constrained
/// `(tyvar TraitName)`, and effect params, optionally followed by a non-empty Wave-T15 `:where` constraint tail.
pub fn xao_fn_hdr_valid_p(hdr: Val) -> Val {
    if (al_truthy(&(xao_non_nil_sym_p(hdr))) && (hdr.to_string().len() > 0)) {
        true
    } else if (pairp(hdr) &&
        al_truthy(&(xao_proper_list_p(hdr))) &&
        al_truthy(&(xao_non_nil_sym_p(head(hdr)))) &&
        (head(hdr).to_string().len() > 0) &&
        pairp(tail(hdr)) &&
        pairp(xao_t15_hdr_pre(tail(hdr))) &&
        al_truthy(&(xao_fn_hdr_params_valid_loop(xao_t15_hdr_pre(tail(hdr)), HashMap::new()))) &&
        al_truthy(&(xao_t15_hdr_where_ok_p(tail(hdr))))) {
        true
    } else {
        None
    }
}

/// Extract the function name symbol from a plain or parameterized (name p1 ...) function header, or nil if invalid.
pub fn xao_fn_hdr_name(hdr: Val) -> Val {
    if al_truthy(&(xao_fn_hdr_valid_p(hdr))) {
        if pairp(hdr) {
            head(hdr)
        } else {
            hdr
        }
    } else {
        None
    }
}

/// Extract value type parameters (excluding !e effect params, constrained binders reduced to their tyvar) from a
/// parameterized function header, or nil.
pub fn xao_fn_hdr_tparams(hdr: Val) -> Val {
    if (pairp(hdr) && al_truthy(&(xao_fn_hdr_valid_p(hdr)))) {
        xao_fn_hdr_filter_params_loop(xao_t15_hdr_pre(tail(hdr)), None, None)
    } else {
        None
    }
}

/// Extract !e effect parameters from a parameterized function header, or nil.
pub fn xao_fn_hdr_eparams(hdr: Val) -> Val {
    if (pairp(hdr) && al_truthy(&(xao_fn_hdr_valid_p(hdr)))) {
        xao_fn_hdr_filter_params_loop(xao_t15_hdr_pre(tail(hdr)), true, None)
    } else {
        None
    }
}

/// Prepend an element onto a list only if not already present (preserving membership uniqueness).
pub fn xao_add_uniq_elem<A>(x: A, xs: Vec<A>) -> Vec<A> {
    if al_truthy(&(member(x, xs))) {
        xs
    } else {
        cons(x, xs)
    }
}

/// Prepend a symbol onto a list only if not already present.
pub fn xao_add_uniq_sym(s: Symbol, xs: XaoSymList) -> XaoSymList {
    xao_add_uniq_elem(s, xs)
}

/// Check whether an integer falls within Alien's signed 61-bit tagged fixnum range.
pub fn xao_fixnum_fits(n: Val) -> Val {
    (numberp(n) && ((n >= -1152921504606846976) && (n <= 1152921504606846975)))
}

/// Compute clamped non-negative elapsed milliseconds since a sys-time-ns timestamp.
// !caps: !io
pub fn xao_ms_since(t0: Val) -> Val {
    let dt = (sys_time_ns() - t0);
    if (dt < 0) {
        0
    } else {
        al_div(dt, 1000000)
    }
}

/// Format a nanosecond duration as milliseconds with one decimal place.
pub fn xao_format_ms(dt_ns: Val) -> Val {
    let safe_dt = (if (dt_ns < 0) { 0 } else { dt_ns });
    let tenths = al_div((safe_dt + 50000), 100000);
    let whole = al_div(tenths, 10);
    let frac = al_mod(tenths, 10);
    concat(whole.to_string(), ".", frac.to_string())
}

/// Accumulate an unsigned decimal integer in signed 61-bit fixnum range, returning nil on invalid bytes or overflow.
pub fn xao_parse_uint_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            let d = al_wrap((c - 48));
            if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
                None
            } else {
                xao_parse_uint_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
            }
        } else {
            None
        }
    }
}

/// Parse a non-empty unsigned decimal string for CLI integer flags (--iters, --node-cap).
pub fn xao_parse_uint(s: Val) -> Val {
    let n = s.len();
    if (n == 0) {
        None
    } else {
        xao_parse_uint_loop(s, 0, n, 0)
    }
}

/// Find the index of the final '/' byte in a path string, or -1 if none.
pub fn xao_last_slash(s: Val, i: Val) -> Val {
    if (i < 0) {
        -1
    } else if (al_at(s, i) == 47) {
        i
    } else {
        xao_last_slash(s, al_wrap((i - 1)))
    }
}

/// Return the parent directory of a file path (used to locate sibling imported modules).
pub fn xao_dirname(path: Val) -> Val {
    let n = path.len();
    let idx = xao_last_slash(path, al_wrap((n - 1)));
    if (idx < 0) {
        "."
    } else if (idx == 0) {
        "/"
    } else {
        (&path[0..idx] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Join a directory path and filename with a single slash separator.
pub fn xao_path_join(dir: Val, name: Val) -> Val {
    let n = dir.len();
    if (n == 0) {
        name
    } else if (al_at(dir, -1) == 47) {
        concat(dir, name)
    } else {
        concat(dir, "/", name)
    }
}

/// Return true if path exists and is not a directory according to sys-stat.
// !caps: !fs-ro
pub fn xao_regular_file_p(path: Val) -> Val {
    let st = sys_stat(path);
    ((!st.is_none()) && (!(al_truthy(&(nth(3, st))))))
}

/// Stat a path safely under xa-try, returning #(ok stat) on success or #(err msg) on I/O errors (EACCES/ELOOP).
// !caps: (!fs-ro !try)
pub fn xao_try_stat(path: String) -> Val {
    xa_try(
        (|| {
            sys_stat(path)
        })
    )
}

/// Probe whether path is an existing regular file, returning t, nil, or 'err on a stat I/O failure.
// !caps: (!fs-ro !try)
pub fn xao_mod_file_probe(path: String) -> Val {
    let r = xao_try_stat(path);
    if (!(al_eq(al_at(r, 0), sym("ok")))) {
        sym("err")
    } else {
        let st = al_at(r, 1);
        ((!st.is_none()) && ((nth(2, st) & 61440) == 32768))
    }
}

/// Return true if path exists and is a regular file (S_IFREG) according to sys-stat.
// !caps: (!fs-ro !try)
pub fn xao_mod_file_p(path: String) -> bool {
    al_eq(xao_mod_file_probe(path), true)
}

/// Return true if path exists and is a directory according to sys-stat, failing closed on stat I/O errors.
// !caps: (!fs-ro !try)
pub fn xao_dir_p(path: String) -> bool {
    let r = xao_try_stat(path);
    if (!(al_eq(al_at(r, 0), sym("ok")))) {
        None
    } else {
        let st = al_at(r, 1);
        ((!st.is_none()) && (!((nth(3, st)).is_none())))
    }
}

/// Byte-scan loop checking for ASCII control bytes (< 32 or 127) in CLI paths.
pub fn xao_has_bad_path_ctrl_loop(s: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else {
        let c = al_at(s, i);
        if ((c < 32) || (c == 127)) {
            true
        } else {
            xao_has_bad_path_ctrl_loop(s, al_wrap((i + 1)), n)
        }
    }
}

/// Return true if a CLI path contains ASCII control bytes.
pub fn xao_has_bad_path_ctrl_p(s: String) -> bool {
    xao_has_bad_path_ctrl_loop(s, 0, s.len())
}

/// Validate every --lib-dir entry is non-empty, control-char-free, and an existing directory; return nil or an error message.
// !caps: (!fs-ro !try)
pub fn xao_validate_lib_dirs(dirs: XaoStrList) -> Val {
    if dirs.is_none() {
        None
    } else {
        let ld = head(dirs);
        if ((ld.len() == 0) || al_truthy(&(xao_has_bad_path_ctrl_p(ld)))) {
            concat("--lib-dir is invalid: ", ld)
        } else if (!al_truthy(&(xao_dir_p(ld)))) {
            concat("--lib-dir is not an existing directory: ", ld)
        } else {
            xao_validate_lib_dirs(tail(dirs))
        }
    }
}

/// Return true if path is a regular file with at least one execute permission bit set.
// !caps: !fs-ro
pub fn xao_executable_p(path: Val) -> Val {
    let st = sys_stat(path);
    ((!st.is_none()) && ((!(al_truthy(&(nth(3, st))))) && (!((nth(2, st) & 73) == 0))))
}

/// Push vector elements in reverse index order onto an explicit traversal stack.
pub fn xao_push_vec_elems<A>(v: Vec<A>, idx: i64, stk: Vec<A>) -> Vec<A> {
    if (idx < 0) {
        stk
    } else {
        xao_push_vec_elems(v, al_wrap((idx - 1)), cons(al_at(v, idx), stk))
    }
}

/// Count atom children directly and queue only nested lists, treating a dotted tail as another atom.
pub fn xao_ast_size_spine(xs: Val, stk: Val, acc: i64) -> i64 {
    if xs.is_none() {
        xao_ast_size_loop(stk, acc)
    } else if (!pairp(xs)) {
        xao_ast_size_loop(stk, al_wrap((acc + 1)))
    } else {
        let e = head(xs);
        if (pairp(e) && (!(al_eq(head(e), sym("quote"))))) {
            xao_ast_size_spine(tail(xs), cons(e, stk), acc)
        } else {
            xao_ast_size_spine(tail(xs), stk, al_wrap((acc + 1)))
        }
    }
}

/// Count queued, unquoted lists without allocating worklist cells for their atoms.
pub fn xao_ast_size_loop(stk: Val, acc: i64) -> i64 {
    if stk.is_none() {
        acc
    } else {
        xao_ast_size_spine(head(stk), tail(stk), acc)
    }
}

/// Compute the AST node count of a single expression for cost and stats reporting.
pub fn xao_ast_size(expr: Val) -> i64 {
    if (pairp(expr) && (!(al_eq(head(expr), sym("quote"))))) {
        xao_ast_size_spine(expr, None, 0)
    } else {
        1
    }
}

/// Sum AST node counts across a list of top-level forms.
pub fn xao_prog_ast_size_loop(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        xao_prog_ast_size_loop(tail(forms), al_wrap((acc + xao_ast_size(head(forms)))))
    }
}

/// Compute total AST node count across an entire program for --stats.
pub fn xao_prog_ast_size(forms: Val) -> Val {
    xao_prog_ast_size_loop(forms, 0)
}

/// f64 literals. The e-graph hash-conses leaves with `equal`, which identifies 0.0 with -0.0 (and never matches NaN), so
/// a raw f64 atom would let two different literals share one e-class. Literals are therefore carried through the
/// optimizer as the pure private call (%f64 "<canonical text>") -- distinct text, distinct leaf -- and turned back into
/// f64 atoms by xao-fl-dec before anything is printed. No built-in law rewrites an f64 expression: every arithmetic law
/// demands a proven fixnum/integer operand, and the folder only folds integer literals.
pub fn xao_fl_enc(s: Val) -> Val {
    vec![sym("%f64"), f64_to_str(f64(s))]
}

/// Recognize the internal (%f64 "<text>") wrapper used to keep float leaves distinct in the e-graph.
pub fn xao_fl_form_p(x: Val) -> Val {
    (
        pairp(x) &&
        (
            al_eq(head(x), sym("%f64")) &&
            (pairp(tail(x)) && (stringp(head(tail(x))) && tail(tail(x)).is_none()))
        )
    )
}

/// The encoding must be unforgeable: user symbols whose name starts with "%f64" are escaped by inserting a "~" after that
/// prefix ("%f64" -> "%f64~", "%f64~" -> "%f64~~", "%f64x" -> "%f64~x"), so the bare symbol %f64 (and the print-time
/// sentinels %f64pinf / %f64ninf) can only ever come from the encoder itself. Escaping is injective and undone on decode.
pub fn xao_f64_pfx_p(n: Val, k: Val) -> Val {
    (
        stringp(n) &&
        (
            (n.len() >= k) &&
            (
                (al_at(n, 0) == 37) &&
                (
                    (al_at(n, 1) == 102) &&
                    ((al_at(n, 2) == 54) && ((al_at(n, 3) == 52) && ((k == 4) || (al_at(n, 4) == 126))))
                )
            )
        )
    )
}

/// Fast byte-scan helper looking for any `%f64` substring starting at `i` via `bytes-find-byte` on `'%'`.
pub fn xao_str_has_f64_pfx_loop(s: Val, i: Val, n: Val) -> Val {
    if (al_wrap((i + 4)) > n) {
        None
    } else {
        let hit = bytes_find_byte(s, i, 37);
        if ((hit < 0) || (al_wrap((hit + 4)) > n)) {
            None
        } else if ((al_at(s, al_wrap((hit + 1))) == 102) &&
            (al_at(s, al_wrap((hit + 2))) == 54) &&
            (al_at(s, al_wrap((hit + 3))) == 52)) {
            true
        } else {
            xao_str_has_f64_pfx_loop(s, al_wrap((hit + 1)), n)
        }
    }
}

/// Quick pre-check for whether serialized text contains `%f64` so the print-mode float fixup pass can be skipped when absent.
pub fn xao_str_has_f64_pfx_p(s: Val) -> Val {
    xao_str_has_f64_pfx_loop(s, 0, s.len())
}

/// Escape user symbols starting with "%f64" by inserting '~' so the internal float wrapper is unforgeable.
pub fn xao_esc_sym(x: Val) -> Val {
    let n = x.to_string();
    if al_truthy(&(xao_f64_pfx_p(n, 4))) {
        string_to_symbol(concat("%f64~", (&n[4..n.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
    } else {
        x
    }
}

/// Undo the "%f64~" escape on user symbols when decoding ASTs back to external form.
pub fn xao_unesc_sym(x: Val) -> Val {
    let n = x.to_string();
    if al_truthy(&(xao_f64_pfx_p(n, 5))) {
        string_to_symbol(concat("%f64", (&n[5..n.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
    } else {
        x
    }
}

/// Decoders. mode 1 ("compare"): real f64 atoms (inf included), symbols unescaped -- equals the compiler reader's output.
/// mode 0 ("print"): +-inf become the symbols %f64pinf / %f64ninf and escaped symbols stay escaped; xao-format-out then
/// prints and rewrites those tokens to the literals 1e999 / -1e999 (format-program would print a bare, unreadable inf).
pub fn xao_fl_lit(text: Val, mode: Val) -> Val {
    if ((mode == 0) && (text == "inf")) {
        sym("%f64pinf")
    } else if ((mode == 0) && (text == "-inf")) {
        sym("%f64ninf")
    } else {
        f64(text)
    }
}

/// Check whether any element of a vector AST node requires float-wrapper decoding or `%f64~` symbol unescaping.
pub fn xao_needs_dec_vec_p(v: Val, i: Val, mode: Val) -> Val {
    if (i < 0) {
        None
    } else if al_truthy(&(xao_needs_dec_loop(vec![al_at(v, i)], mode))) {
        true
    } else {
        xao_needs_dec_vec_p(v, al_wrap((i - 1)), mode)
    }
}

/// Worklist scan checking whether an AST contains any `%f64` float wrapper (or escaped `%f64~` symbol in compare mode) so unchanged trees avoid rebuilding.
pub fn xao_needs_dec_loop(stk: Val, mode: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if al_truthy(&(xao_fl_form_p(x))) {
            true
        } else if pairp(x) {
            xao_needs_dec_loop(cons(head(x), cons(tail(x), rem)), mode)
        } else if vecp(x) {
            if al_truthy(&(xao_needs_dec_vec_p(x, al_wrap((x.len() - 1)), mode))) {
                true
            } else {
                xao_needs_dec_loop(rem, mode)
            }
        } else if ((mode == 1) && symbolp(x) && al_truthy(&(xao_f64_pfx_p(x.to_string(), 5)))) {
            true
        } else {
            xao_needs_dec_loop(rem, mode)
        }
    }
}

/// Self-tail-recursive O(1)-stack float-wrapper decoder over explicit list/vector continuation frames.
/// Frame kinds: 0 list spine #(0 tail rev-acc), 1 dotted tail #(1 rev-acc), 2 vector #(2 vec idx rev-acc).
// local
fn xao_fl_dec_work(ret_p: bool, val: Val, stk: Vec<Vec<Val>>, mode: i64) -> Val {
    if al_truthy(&(ret_p)) {
        if stk.is_none() {
            val
        } else {
            let fr = head(stk);
            let rest = tail(stk);
            let k = al_at(fr, 0);
            if (k == 0) {
                let tail_2 = al_at(fr, 1);
                let acc = cons(val, al_at(fr, 2));
                if al_truthy(&(xao_fl_form_p(tail_2))) {
                    xao_fl_dec_work(true, xao_rev_append(acc, xao_fl_lit(head(tail(tail_2)), mode)), rest, mode)
                } else if pairp(tail_2) {
                    xao_fl_dec_work(None, head(tail_2), cons(vec![0, tail(tail_2), acc], rest), mode)
                } else if tail_2.is_none() {
                    xao_fl_dec_work(true, reverse(acc), rest, mode)
                } else {
                    xao_fl_dec_work(None, tail_2, cons(vec![1, acc], rest), mode)
                }
            } else if (k == 1) {
                xao_fl_dec_work(true, xao_rev_append(al_at(fr, 1), val), rest, mode)
            } else {
                let v = al_at(fr, 1);
                let i = al_at(fr, 2);
                let acc = cons(val, al_at(fr, 3));
                if (i < 0) {
                    xao_fl_dec_work(true, apply(vec, acc), rest, mode)
                } else {
                    xao_fl_dec_work(None, al_at(v, i), cons(vec![2, v, al_wrap((i - 1)), acc], rest), mode)
                }
            }
        }
    } else if al_truthy(&(xao_fl_form_p(val))) {
        xao_fl_dec_work(true, xao_fl_lit(head(tail(val)), mode), stk, mode)
    } else if pairp(val) {
        xao_fl_dec_work(None, head(val), cons(vec![0, tail(val), None], stk), mode)
    } else if vecp(val) {
        let n = val.len();
        if (n == 0) {
            xao_fl_dec_work(true, val, stk, mode)
        } else {
            xao_fl_dec_work(None, al_at(val, al_wrap((n - 1))), cons(vec![2, val, al_wrap((n - 2)), None], stk), mode)
        }
    } else if ((mode == 1) && symbolp(val)) {
        xao_fl_dec_work(true, xao_unesc_sym(val), stk, mode)
    } else {
        xao_fl_dec_work(true, val, stk, mode)
    }
}

/// Decode `(%f64 <text>)` wrappers back into `f64` literals (or print sentinels) and unescape `%f64~` symbols in O(1) stack.
pub fn xao_fl_dec_m_core(x: Val, mode: Val) -> Val {
    xao_fl_dec_work(None, x, None, mode)
}

/// Recursively decode internal float wrappers and symbol escapes in compare (1) or print (0) mode.
pub fn xao_fl_dec_m(x: Val, mode: Val) -> Val {
    if al_truthy(&(xao_needs_dec_loop(vec![x], mode))) {
        xao_fl_dec_m_core(x, mode)
    } else {
        x
    }
}

/// Decode an optimizer AST back into compiler-equivalent S-expressions with real f64 atoms.
pub fn xao_fl_dec(x: Val) -> Val {
    xao_fl_dec_m(x, 1)
}

/// ---- print-back: format-program on the print-mode tree, then a string/|sym|-aware token rewrite ----
/// Return true if a byte delimits S-expression atoms during print-back token fixup.
pub fn xao_tok_delim_p(c: Val) -> Val {
    (
        (c == 32) ||
        (
            (c == 9) ||
            (
                (c == 10) ||
                (
                    (c == 13) ||
                    (
                        (c == 40) ||
                        ((c == 41) || ((c == 59) || ((c == 34) || ((c == 39) || ((c == 44) || (c == 96))))))
                    )
                )
            )
        )
    )
}

/// Advance past a line comment up to the terminating newline or end of text.
pub fn xao_skip_comment(s: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        n
    } else if (al_at(s, i) == 10) {
        i
    } else {
        xao_skip_comment(s, al_wrap((i + 1)), n)
    }
}

/// Scan forward to the next delimiter byte to isolate one printed atom token.
pub fn xao_tok_end(s: Val, i: Val, n: Val) -> Val {
    if ((i < n) && (!(al_truthy(&(xao_tok_delim_p(al_at(s, i))))))) {
        xao_tok_end(s, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Scan past a double-quoted string literal (honoring backslash escapes) during print-back fixup.
pub fn xao_str_end(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        n
    } else if (al_at(s, i) == 92) {
        xao_str_end(s, al_wrap((i + 2)), n)
    } else if (al_at(s, i) == 34) {
        al_wrap((i + 1))
    } else {
        xao_str_end(s, al_wrap((i + 1)), n)
    }
}

/// Scan past a |...| bar-quoted symbol (honoring backslash escapes), returning -1 if unterminated.
pub fn xao_bar_end(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        -1
    } else if (al_at(s, i) == 92) {
        xao_bar_end(s, al_wrap((i + 2)), n)
    } else if (al_at(s, i) == 124) {
        al_wrap((i + 1))
    } else {
        xao_bar_end(s, al_wrap((i + 1)), n)
    }
}

/// Rewrite print-mode inf sentinels to readable 1e999/-1e999 literals and unescape %f64~ atoms.
pub fn xao_rewrite_atom(tok: Val) -> Val {
    if (tok == "%f64pinf") {
        "1e999"
    } else if (tok == "%f64ninf") {
        "-1e999"
    } else if al_truthy(&(xao_f64_pfx_p(tok, 5))) {
        concat("%f64", (&tok[5..tok.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        tok
    }
}

/// Append the pending unmodified source slice followed by a rewritten token into the string-builder accumulator.
pub fn xao_fixup_flush(s: Val, start: Val, end: Val, repl: Val, acc: Val) -> Val {
    let acc1 = if (end > start) {
        cons((&s[start..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
    } else {
        acc
    };
    cons(repl, acc1)
}

/// String- and |sym|-aware post-pass rewriting print-mode float sentinels without altering literal text.
pub fn xao_fixup_loop(s: Val, i: Val, n: Val, start: Val, acc: Val) -> Val {
    if (i >= n) {
        if (acc.is_none() && (start == 0)) {
            s
        } else {
            let acc1 = if (start < n) {
                cons((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            bytes_concat(reverse(acc1))
        }
    } else {
        let c = al_at(s, i);
        if (c == 34) {
            xao_fixup_loop(s, xao_str_end(s, al_wrap((i + 1)), n), n, start, acc)
        } else if (c == 59) {
            xao_fixup_loop(s, xao_skip_comment(s, al_wrap((i + 1)), n), n, start, acc)
        } else if (c == 124) {
            let e = xao_bar_end(s, al_wrap((i + 1)), n);
            if (e < 0) {
                xao_fixup_loop(s, n, n, start, acc)
            } else if ((al_wrap((e - i)) >= 7) &&
                (al_at(s, al_wrap((i + 1))) == 37) &&
                (al_at(s, al_wrap((i + 2))) == 102) &&
                (al_at(s, al_wrap((i + 3))) == 54) &&
                (al_at(s, al_wrap((i + 4))) == 52) &&
                (al_at(s, al_wrap((i + 5))) == 126)) {
                let repl = concat("|%f64", (&s[al_wrap((i + 6))..al_wrap((e - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "|");
                xao_fixup_loop(s, e, n, e, xao_fixup_flush(s, start, i, repl, acc))
            } else {
                xao_fixup_loop(s, e, n, start, acc)
            }
        } else if al_truthy(&(xao_tok_delim_p(c))) {
            xao_fixup_loop(s, al_wrap((i + 1)), n, start, acc)
        } else if (c == 37) {
            let e = xao_tok_end(s, i, n);
            let tok = (&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let rtok = xao_rewrite_atom(tok);
            if al_eq(rtok, tok) {
                xao_fixup_loop(s, e, n, start, acc)
            } else {
                xao_fixup_loop(s, e, n, e, xao_fixup_flush(s, start, i, rtok, acc))
            }
        } else {
            xao_fixup_loop(s, xao_tok_end(s, i, n), n, start, acc)
        }
    }
}

/// Render optimized AST forms to readable Alien source with exact f64 and escaped-symbol round-tripping.
pub fn xao_format_out(forms: Val) -> Val {
    let txt = format_program(xao_fl_dec_m(forms, 0));
    if al_truthy(&(xao_str_has_f64_pfx_p(txt))) {
        xao_fixup_loop(txt, 0, txt.len(), 0, None)
    } else {
        txt
    }
}

/// Reader: the compiler's own builtin parse-lisp (authoritative: |...| symbols, strings, comments, #( ), quotes, dots and
/// f64 literals all tokenize exactly as the compiler does). f64 atoms are then carried as (%f64 "text") leaves (see above).
pub fn xao_needs_enc_vec_p(v: Val, i: Val, check_sym: Val) -> Val {
    if (i < 0) {
        None
    } else if al_truthy(&(xao_needs_enc_loop(vec![al_at(v, i)], check_sym))) {
        true
    } else {
        xao_needs_enc_vec_p(v, al_wrap((i - 1)), check_sym)
    }
}

/// Worklist scan checking whether an AST contains any `f64` value (or `%f64`-prefixed symbol when `check-sym` is set) so float-free trees skip encoding.
pub fn xao_needs_enc_loop(stk: Val, check_sym: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if pairp(x) {
            xao_needs_enc_loop(cons(head(x), cons(tail(x), rem)), check_sym)
        } else if f64p(x) {
            true
        } else if (al_truthy(&(check_sym)) && symbolp(x)) {
            if al_truthy(&(xao_f64_pfx_p(x.to_string(), 4))) {
                true
            } else {
                xao_needs_enc_loop(rem, check_sym)
            }
        } else if vecp(x) {
            if al_truthy(&(xao_needs_enc_vec_p(x, al_wrap((x.len() - 1)), check_sym))) {
                true
            } else {
                xao_needs_enc_loop(rem, check_sym)
            }
        } else {
            xao_needs_enc_loop(rem, check_sym)
        }
    }
}

/// Self-tail-recursive O(1)-stack float-wrapper encoder over explicit list/vector continuation frames.
/// Frame kinds: 0 list spine #(0 tail rev-acc), 1 dotted tail #(1 rev-acc), 2 vector #(2 vec idx rev-acc).
// local
fn xao_enc_work(ret_p: bool, val: Val, stk: Vec<Vec<Val>>) -> Val {
    if al_truthy(&(ret_p)) {
        if stk.is_none() {
            val
        } else {
            let fr = head(stk);
            let rest = tail(stk);
            let k = al_at(fr, 0);
            if (k == 0) {
                let tail_2 = al_at(fr, 1);
                let acc = cons(val, al_at(fr, 2));
                if pairp(tail_2) {
                    xao_enc_work(None, head(tail_2), cons(vec![0, tail(tail_2), acc], rest))
                } else if tail_2.is_none() {
                    xao_enc_work(true, reverse(acc), rest)
                } else if f64p(tail_2) {
                    xao_enc_work(true, xao_rev_append(acc, xao_fl_enc(tail_2)), rest)
                } else {
                    xao_enc_work(None, tail_2, cons(vec![1, acc], rest))
                }
            } else if (k == 1) {
                xao_enc_work(true, xao_rev_append(al_at(fr, 1), val), rest)
            } else {
                let v = al_at(fr, 1);
                let i = al_at(fr, 2);
                let acc = cons(val, al_at(fr, 3));
                if (i < 0) {
                    xao_enc_work(true, apply(vec, acc), rest)
                } else {
                    xao_enc_work(None, al_at(v, i), cons(vec![2, v, al_wrap((i - 1)), acc], rest))
                }
            }
        }
    } else if pairp(val) {
        xao_enc_work(None, head(val), cons(vec![0, tail(val), None], stk))
    } else if vecp(val) {
        let n = val.len();
        if (n == 0) {
            xao_enc_work(true, val, stk)
        } else {
            xao_enc_work(None, al_at(val, al_wrap((n - 1))), cons(vec![2, val, al_wrap((n - 2)), None], stk))
        }
    } else if f64p(val) {
        xao_enc_work(true, vec![sym("%f64"), f64_to_str(val)], stk)
    } else if symbolp(val) {
        xao_enc_work(true, xao_esc_sym(val), stk)
    } else {
        xao_enc_work(true, val, stk)
    }
}

/// Wrap `f64` literals as `(%f64 <text>)` and escape `%f64`-prefixed user symbols in O(1) call stack.
pub fn xao_enc_core(x: Val) -> Val {
    xao_enc_work(None, x, None)
}

/// Encode an AST for e-graph rewriting only when a fast pre-scan finds floats or (if `check-sym`) `%f64`-prefixed symbols.
pub fn xao_enc_with_hint(x: Val, check_sym: Val) -> Val {
    if al_truthy(&(xao_needs_enc_loop(vec![x], check_sym))) {
        xao_enc_core(x)
    } else {
        x
    }
}

/// Unquoted dotted code (a . b) is not a program the optimizer can walk: return the first offending form, else nil.
pub fn xao_proper_list_p(l: Val) -> Val {
    if l.is_none() {
        true
    } else if pairp(l) {
        xao_proper_list_p(tail(l))
    } else {
        None
    }
}

/// Push the elements of a list onto the improper-check worklist as (form . qq-depth) items.
pub fn xao_improper_push(xs: Val, d: i64, stk: Val) -> Val {
    if pairp(xs) {
        xao_improper_push(tail(xs), d, cons(cons(head(xs), d), stk))
    } else {
        stk
    }
}

/// Push the elements of a vector (quasiquote templates evaluate unquotes inside #(...)) at qq depth d.
pub fn xao_improper_push_vec(v: Val, i: i64, d: i64, stk: Val) -> Val {
    if (i < 0) {
        stk
    } else {
        xao_improper_push_vec(v, al_wrap((i - 1)), d, cons(cons(al_at(v, i), d), stk))
    }
}

/// True when a code list spine is proper and does not end in an encoded dotted float tail (the reader's (a . 1.5)).
pub fn xao_code_spine_ok_p(l: Val) -> bool {
    if l.is_none() {
        true
    } else if (!pairp(l)) {
        None
    } else if al_truthy(&(xao_fl_form_p(l))) {
        None
    } else {
        xao_code_spine_ok_p(tail(l))
    }
}

/// Accept a defmacro parameter list that is proper or ends in a dotted rest symbol `(a . rest)`, as the compiler does
/// (an encoded dotted float tail `(a . 1.5)` is not a rest symbol).
pub fn xao_macro_params_ok_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if al_truthy(&(xao_fl_form_p(ps))) {
        None
    } else if pairp(ps) {
        xao_macro_params_ok_p(tail(ps))
    } else {
        (symbolp(ps) && (!(al_eq(ps, true))))
    }
}

/// Push case/match/recv-match clauses as code while skipping their data slots (case keys, match patterns); a
/// recv-match `((:after ms) ...)` head is code. Returns the new worklist, or (nil . clause) for a malformed clause.
pub fn xao_improper_push_clauses(cls: Val, kind: Symbol, stk: Val) -> Val {
    if (!pairp(cls)) {
        cons(true, stk)
    } else if (!pairp(head(cls))) {
        xao_improper_push_clauses(tail(cls), kind, stk)
    } else {
        let cl = head(cls);
        let after_p = (
            al_eq(kind, sym("recv-match")) &&
            (
                pairp(head(cl)) &&
                (symbolp(head(head(cl))) && (string_downcase(head(head(cl)).to_string()) == ":after"))
            )
        );
        if (!al_truthy(&(xao_code_spine_ok_p(cl)))) {
            cons(None, cl)
        } else {
            let s0 = if (al_eq(kind, sym("match")) || (al_eq(kind, sym("recv-match")) && (!al_truthy(&(after_p))))) {
                xao_t18_improper_push_pat(head(cl), stk)
            } else {
                stk
            };
            xao_improper_push_clauses(tail(cls), kind, xao_improper_push((if al_truthy(&(after_p)) { cl } else { tail(cl) }), 0, s0))
        }
    }
}

/// Check one quasiquote template node at depth d >= 1: dotted data is fine, (unquote x) at depth 1 is code again.
pub fn xao_improper_qq(x: Val, d: i64, rest: Val, macros: Val) -> Val {
    let hd = head(x);
    if al_eq(hd, sym("quasiquote")) {
        if al_truthy(&(xao_code_spine_ok_p(tail(x)))) {
            xao_improper_loop(xao_improper_push(tail(x), al_wrap((d + 1)), rest), macros)
        } else {
            x
        }
    } else if (al_eq(hd, sym("unquote")) || al_eq(hd, sym("unquote-splicing"))) {
        if al_truthy(&(xao_code_spine_ok_p(tail(x)))) {
            xao_improper_loop(xao_improper_push(tail(x), al_wrap((d - 1)), rest), macros)
        } else {
            x
        }
    } else {
        xao_improper_loop(cons(cons(head(x), d), cons(cons(tail(x), d), rest)), macros)
    }
}

/// Iterative worklist of (form . qq-depth) items: depth 0 is code where dotted lists are rejected, depth > 0 is
/// quasiquote template data (dotted allowed). Data slots are skipped: quote, case keys, match patterns, defmacro rest
/// params and the arguments of calls headed by a name in `macros`.
pub fn xao_improper_loop(stack: Val, macros: Val) -> Val {
    if stack.is_none() {
        None
    } else {
        let it = head(stack);
        let x = head(it);
        let d = tail(it);
        let rest = tail(stack);
        if vecp(x) {
            xao_improper_loop((if (d > 0) { xao_improper_push_vec(x, al_wrap((x.len() - 1)), d, rest) } else { rest }), macros)
        } else if (!pairp(x)) {
            xao_improper_loop(rest, macros)
        } else if al_truthy(&(xao_fl_form_p(x))) {
            xao_improper_loop(rest, macros)
        } else if (d > 0) {
            xao_improper_qq(x, d, rest, macros)
        } else if al_eq(head(x), sym("quote")) {
            if al_truthy(&(xao_code_spine_ok_p(tail(x)))) {
                xao_improper_loop(rest, macros)
            } else {
                x
            }
        } else if al_eq(head(x), sym("quasiquote")) {
            xao_improper_qq(x, 0, rest, macros)
        } else if (al_eq(head(x), sym("defmacro")) &&
            al_truthy(&(xao_code_spine_ok_p(x))) &&
            pairp(tail(x)) &&
            pairp(tail(tail(x)))) {
            if al_truthy(&(xao_macro_params_ok_p(nth(2, x)))) {
                xao_improper_loop(xao_improper_push(tail(tail(tail(x))), 0, rest), macros)
            } else {
                nth(2, x)
            }
        } else if (al_eq(head(x), sym("case")) ||
            al_eq(head(x), sym("match")) ||
            al_eq(head(x), sym("recv-match"))) {
            if (!al_truthy(&(xao_code_spine_ok_p(x)))) {
                x
            } else {
                let recv = al_eq(head(x), sym("recv-match"));
                let stk1 = if ((!al_truthy(&(recv))) && pairp(tail(x))) {
                    cons(cons(head(tail(x)), 0), rest)
                } else {
                    rest
                };
                let pc = xao_improper_push_clauses((if al_truthy(&(recv)) { tail(x) } else { (if pairp(tail(x)) { tail(tail(x)) } else { None }) }), head(x), stk1);
                if al_truthy(&(head(pc))) {
                    xao_improper_loop(tail(pc), macros)
                } else {
                    tail(pc)
                }
            }
        } else if (al_eq(head(x), sym("if-match")) || al_eq(head(x), sym("when-match"))) {
            if (!al_truthy(&(xao_code_spine_ok_p(x)))) {
                x
            } else {
                let s1 = if pairp(tail(x)) {
                    xao_t18_improper_push_pat(head(tail(x)), xao_improper_push(tail(tail(x)), 0, rest))
                } else {
                    rest
                };
                xao_improper_loop(s1, macros)
            }
        } else if (symbolp(head(x)) && al_truthy(&(xao_reader_macro_p(head(x), macros)))) {
            if al_truthy(&(xao_code_spine_ok_p(x))) {
                xao_improper_loop(rest, macros)
            } else {
                x
            }
        } else {
            xao_improper_walk(x, rest, x, macros)
        }
    }
}

/// Traverse one code list spine looking for a non-nil dotted tail outside quote.
pub fn xao_improper_walk(l: Val, rest: Val, whole: Val, macros: Val) -> Val {
    if pairp(l) {
        if al_truthy(&(xao_fl_form_p(l))) {
            whole
        } else {
            xao_improper_walk(tail(l), cons(cons(head(l), 0), rest), whole, macros)
        }
    } else if l.is_none() {
        xao_improper_loop(rest, macros)
    } else {
        whole
    }
}

/// Return the first improper (dotted) code form in a program treating calls to `macros` as data, or nil if none.
pub fn xao_improper_code_m(forms: Vec<Val>, macros: Val) -> Val {
    xao_improper_loop(xao_improper_push(forms, 0, None), macros)
}

/// Return the first unquoted improper (dotted) code form in a program (no macro knowledge), or nil if none.
pub fn xao_improper_code(forms: Val) -> Val {
    xao_improper_code_m(forms, HashMap::new())
}

/// the compiler's error messages start with a capital letter; this tool reports them lower-cased (its historical wording)
pub fn xao_lc_first(msg: Val) -> Val {
    if (stringp(msg) && (msg.len() > 0)) {
        concat(string_downcase((&msg[0..1] /* approximate: byte-string sub, panics off a UTF-8 boundary */)), (&msg[1..msg.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        msg
    }
}

/// Parse Alien source via pure builtin try-parse-lisp and encode f64 leaves for the e-graph.
pub fn xao_parse_lisp(src: String) -> (bool, Val) {
    let r = try_parse_lisp(src);
    if al_eq(al_at(r, 0), sym("ok")) {
        cons(true, xao_enc_with_hint(al_at(r, 1), (bytes_find_byte(src, 0, 37) >= 0)))
    } else {
        cons(None, xao_lc_first(al_at(r, 1)))
    }
}

/// Thread-last (->>) step heads the compiler's xa-mac-thread-bad-head-p rejects (One Reader parity; a bound `t` is a
/// valid step, only `nil` is refused separately).
pub fn xao_thread_bad_head_p(hn: String) -> bool {
    (
        (hn == "quote") ||
        (
            (hn == "__xa_vec_lit") ||
            (
                (hn == "if") ||
                (
                    (hn == "cond") ||
                    (
                        (hn == "pack-dyn") ||
                        (
                            (hn == "case") ||
                            (
                                (hn == "match") ||
                                (
                                    (hn == "recv-match") ||
                                    (
                                        (hn == "if-some") ||
                                        (
                                            (hn == "when-some") ||
                                            (
                                                (hn == "if-match") ||
                                                (
                                                    (hn == "when-match") ||
                                                    (
                                                        (hn == "let") ||
                                                        (
                                                            (hn == "let*") ||
                                                            (
                                                                (hn == "par-let") ||
                                                                (
                                                                    (hn == "mv-let") ||
                                                                    (
                                                                        (hn == "bind") ||
                                                                        (
                                                                            (hn == "lambda") ||
                                                                            (
                                                                                (hn == "progn") ||
                                                                                (
                                                                                    (hn == "and") ||
                                                                                    (
                                                                                        (hn == "or") ||
                                                                                        (
                                                                                            (hn == "def") ||
                                                                                            (
                                                                                                (hn == "defun") ||
                                                                                                (
                                                                                                    (hn == "def-") ||
                                                                                                    (
                                                                                                        (hn == "defun-local") ||
                                                                                                        (
                                                                                                            (hn == "struct") ||
                                                                                                            (
                                                                                                                (hn == "defstruct") ||
                                                                                                                (
                                                                                                                    (hn == "data") ||
                                                                                                                    (
                                                                                                                        (hn == "newtype") ||
                                                                                                                        (
                                                                                                                            (hn == "module") ||
                                                                                                                            (
                                                                                                                                (hn == "import") ||
                                                                                                                                (
                                                                                                                                    (hn == "export") ||
                                                                                                                                    (
                                                                                                                                        (hn == "setq") ||
                                                                                                                                        (
                                                                                                                                            (hn == "defvar") ||
                                                                                                                                            (
                                                                                                                                                (hn == "while") ||
                                                                                                                                                (
                                                                                                                                                    (hn == "with-arena") ||
                                                                                                                                                    (
                                                                                                                                                        (hn == "catch-return") ||
                                                                                                                                                        (
                                                                                                                                                            (hn == "return-val") ||
                                                                                                                                                            (
                                                                                                                                                                (hn == "values") ||
                                                                                                                                                                (
                                                                                                                                                                    (hn == "future") ||
                                                                                                                                                                    (
                                                                                                                                                                        (hn == "map") ||
                                                                                                                                                                        (
                                                                                                                                                                            (hn == "->>") ||
                                                                                                                                                                            (
                                                                                                                                                                                (hn == "quasiquote") ||
                                                                                                                                                                                ((hn == "unquote") || ((hn == "unquote-splicing") || (hn == "defmacro")))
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
            )
        )
    )
}

/// Validate ->> steps across a list of expressions, returning the first error string or nil.
pub fn xao_check_thread_list(xs: Val, macros: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let err = xao_check_thread_expr(head(xs), macros);
        if err.is_none() {
            xao_check_thread_list(tail(xs), macros)
        } else {
            err
        }
    }
}

/// Validate ->> steps inside unquoted expressions nested within a quasiquoted vector literal.
pub fn xao_check_thread_qq_vec(v: Val, i: i64, n: i64, depth: i64, macros: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let err = xao_check_thread_qq(al_at(v, i), depth, macros);
        if err.is_none() {
            xao_check_thread_qq_vec(v, al_wrap((i + 1)), n, depth, macros)
        } else {
            err
        }
    }
}

/// Validate ->> steps inside unquoted expressions nested within a quasiquoted list.
pub fn xao_check_thread_qq_list(xs: Val, depth: i64, macros: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let err = xao_check_thread_qq(head(xs), depth, macros);
        if err.is_none() {
            xao_check_thread_qq_list(tail(xs), depth, macros)
        } else {
            err
        }
    }
}

/// Track quasiquote nesting depth and validate ->> forms only when unquoted back to depth 0.
pub fn xao_check_thread_qq(e: Val, depth: i64, macros: Val) -> Val {
    if vecp(e) {
        xao_check_thread_qq_vec(e, 0, e.len(), depth, macros)
    } else if (!pairp(e)) {
        None
    } else if al_truthy(&(xao_fl_form_p(e))) {
        None
    } else if (symbolp(head(e)) && al_eq(head(e), sym("quasiquote"))) {
        if al_truthy(&(xao_proper_list_p(tail(e)))) {
            xao_check_thread_qq_list(tail(e), al_wrap((depth + 1)), macros)
        } else {
            None
        }
    } else if (symbolp(head(e)) &&
        (al_eq(head(e), sym("unquote")) || al_eq(head(e), sym("unquote-splicing")))) {
        if al_truthy(&(xao_proper_list_p(tail(e)))) {
            if (depth <= 1) {
                xao_check_thread_list(tail(e), macros)
            } else {
                xao_check_thread_qq_list(tail(e), al_wrap((depth - 1)), macros)
            }
        } else {
            None
        }
    } else {
        let err = xao_check_thread_qq(head(e), depth, macros);
        if err.is_none() {
            xao_check_thread_qq(tail(e), depth, macros)
        } else {
            err
        }
    }
}

/// Validate every pipeline step of a ->> form against forbidden heads and malformed step shapes. The compiler never
/// macro-expands a step head, so step arguments are code even when the head names a macro.
pub fn xao_check_thread_steps(steps: Val, macros: Val) -> Val {
    if steps.is_none() {
        None
    } else {
        let st = head(steps);
        if symbolp(st) {
            if (st.is_none() || al_truthy(&(xao_thread_bad_head_p(string_downcase(st.to_string()))))) {
                concat("Invalid ->> step: ", format_sexp(xao_fl_dec(st)))
            } else {
                xao_check_thread_steps(tail(steps), macros)
            }
        } else if (pairp(st) && (!al_truthy(&(xao_fl_form_p(st)))) && al_truthy(&(xao_proper_list_p(st)))) {
            let shd = head(st);
            if ((pairp(shd) && (!al_truthy(&(xao_fl_form_p(shd))))) ||
                (symbolp(shd) &&
                    (!shd.is_none()) &&
                    (!al_truthy(&(xao_thread_bad_head_p(string_downcase(shd.to_string()))))))) {
                let err = xao_check_thread_list(st, macros);
                if err.is_none() {
                    xao_check_thread_steps(tail(steps), macros)
                } else {
                    err
                }
            } else {
                concat("Invalid ->> step: ", format_sexp(xao_fl_dec(st)))
            }
        } else {
            concat("Invalid ->> step: ", format_sexp(xao_fl_dec(st)))
        }
    }
}

/// Validate ->> steps in the RHS expressions of let/let*/par-let bindings.
pub fn xao_check_thread_bnds(bnds: Val, macros: Val) -> Val {
    if bnds.is_none() {
        None
    } else {
        let b = head(bnds);
        if (pairp(b) && al_truthy(&(xao_proper_list_p(b))) && (xao_proper_list_len(b) == 2)) {
            let err = xao_check_thread_expr(head(tail(b)), macros);
            if err.is_none() {
                xao_check_thread_bnds(tail(bnds), macros)
            } else {
                err
            }
        } else {
            xao_check_thread_bnds(tail(bnds), macros)
        }
    }
}

/// Validate ->> steps across all clauses of a cond form.
pub fn xao_check_thread_cond(cls: Val, macros: Val) -> Val {
    if cls.is_none() {
        None
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xao_proper_list_p(cl)))) {
            let err = xao_check_thread_list(cl, macros);
            if err.is_none() {
                xao_check_thread_cond(tail(cls), macros)
            } else {
                err
            }
        } else {
            xao_check_thread_cond(tail(cls), macros)
        }
    }
}

/// Validate ->> steps across case branch bodies while skipping match key lists.
pub fn xao_check_thread_case(cls: Val, macros: Val) -> Val {
    if cls.is_none() {
        None
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xao_proper_list_p(cl)))) {
            let err = xao_check_thread_list(tail(cl), macros);
            if err.is_none() {
                xao_check_thread_case(tail(cls), macros)
            } else {
                err
            }
        } else {
            xao_check_thread_case(tail(cls), macros)
        }
    }
}

/// Validate ->> steps across match :when guards and clause bodies while skipping patterns.
pub fn xao_check_thread_match(cls: Val, macros: Val) -> Val {
    if cls.is_none() {
        None
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xao_proper_list_p(cl))) && pairp(tail(cl))) {
            let de = xao_t18_check_thread_pat(head(cl), macros);
            if (!de.is_none()) {
                de
            } else {
                let rest = tail(cl);
                if (symbolp(head(rest)) &&
                    (string_downcase(head(rest).to_string()) == ":when") &&
                    pairp(tail(rest)) &&
                    pairp(tail(tail(rest)))) {
                    let err = xao_check_thread_expr(head(tail(rest)), macros);
                    if err.is_none() {
                        let err2 = xao_check_thread_list(tail(tail(rest)), macros);
                        if err2.is_none() {
                            xao_check_thread_match(tail(cls), macros)
                        } else {
                            err2
                        }
                    } else {
                        err
                    }
                } else {
                    let err = xao_check_thread_list(rest, macros);
                    if err.is_none() {
                        xao_check_thread_match(tail(cls), macros)
                    } else {
                        err
                    }
                }
            }
        } else {
            xao_check_thread_match(tail(cls), macros)
        }
    }
}

/// Validate ->> steps across recv-match timeout expressions, :when guards, and branch bodies.
pub fn xao_check_thread_recv(cls: Val, macros: Val) -> Val {
    if cls.is_none() {
        None
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xao_proper_list_p(cl))))) {
            xao_check_thread_recv(tail(cls), macros)
        } else if (pairp(head(cl)) &&
            symbolp(head(head(cl))) &&
            al_truthy(&({
                let kw = string_downcase(head(head(cl)).to_string());
                ((kw == ":after") || (kw == ":timeout"))
            }))) {
            let err = (if pairp(tail(head(cl))) { xao_check_thread_expr(head(tail(head(cl))), macros) } else { None });
            if err.is_none() {
                let err2 = xao_check_thread_list(tail(cl), macros);
                if err2.is_none() {
                    xao_check_thread_recv(tail(cls), macros)
                } else {
                    err2
                }
            } else {
                err
            }
        } else {
            let err = xao_check_thread_match(vec![cl], macros);
            if err.is_none() {
                xao_check_thread_recv(tail(cls), macros)
            } else {
                err
            }
        }
    }
}

/// Validate ->> forms recursively within an expression, respecting quoting and special binding forms; the
/// arguments of a known macro call are unevaluated syntax handed to the macro, so they are never checked.
pub fn xao_check_thread_expr(expr: Val, macros: Val) -> Val {
    if (!pairp(expr)) {
        None
    } else if al_truthy(&(xao_fl_form_p(expr))) {
        None
    } else if (!al_truthy(&(xao_proper_list_p(expr)))) {
        None
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if (!symbolp(hd)) {
            xao_check_thread_list(expr, macros)
        } else if al_truthy(&(xao_reader_macro_p(hd, macros))) {
            None
        } else {
            let hn = string_downcase(hd.to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                None
            } else if (hn == "quasiquote") {
                if pairp(args) {
                    xao_check_thread_qq(head(args), 1, macros)
                } else {
                    None
                }
            } else if (hn == "->>") {
                if args.is_none() {
                    "Syntax error: ->> requires at least 1 argument"
                } else {
                    let err = xao_check_thread_expr(head(args), macros);
                    if err.is_none() {
                        xao_check_thread_steps(tail(args), macros)
                    } else {
                        err
                    }
                }
            } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) &&
                pairp(args) &&
                al_truthy(&(xao_proper_list_p(head(args))))) {
                let err = xao_check_thread_bnds(head(args), macros);
                if err.is_none() {
                    xao_check_thread_list(tail(args), macros)
                } else {
                    err
                }
            } else if (((hn == "mv-let") || (hn == "bind")) && pairp(args) && pairp(tail(args))) {
                let err = xao_check_thread_expr(head(tail(args)), macros);
                if err.is_none() {
                    xao_check_thread_list(tail(tail(args)), macros)
                } else {
                    err
                }
            } else if ((hn == "lambda") && pairp(args)) {
                let rest = tail(args);
                if (pairp(rest) &&
                    symbolp(head(rest)) &&
                    (string_downcase(head(rest).to_string()) == "->") &&
                    pairp(tail(rest)) &&
                    pairp(tail(tail(rest)))) {
                    xao_check_thread_list(tail(tail(rest)), macros)
                } else {
                    xao_check_thread_list(rest, macros)
                }
            } else if (hn == "cond") {
                xao_check_thread_cond(args, macros)
            } else if ((hn == "case") && pairp(args)) {
                let err = xao_check_thread_expr(head(args), macros);
                if err.is_none() {
                    xao_check_thread_case(tail(args), macros)
                } else {
                    err
                }
            } else if ((hn == "pack-dyn") && al_truthy(&(xao_list_len_eq_fast(args, 2)))) {
                xao_check_thread_expr(head(tail(args)), macros)
            } else if ((hn == "match") && pairp(args)) {
                let err = xao_check_thread_expr(head(args), macros);
                if err.is_none() {
                    xao_check_thread_match(tail(args), macros)
                } else {
                    err
                }
            } else if (hn == "recv-match") {
                xao_check_thread_recv(args, macros)
            } else if ((hn == "if-some") || (hn == "when-some")) {
                xao_t18_check_thread_some(args, macros)
            } else if ((hn == "if-match") || (hn == "when-match")) {
                xao_t18_check_thread_ifmatch(args, macros)
            } else {
                xao_check_thread_list(args, macros)
            }
        }
    }
}

/// Validate ->> steps inside inline parameter refinement predicates.
pub fn xao_check_thread_params(ps: Val, macros: Val) -> Val {
    if ps.is_none() {
        None
    } else {
        let p = head(ps);
        if (pairp(p) && al_truthy(&(xao_proper_list_p(p))) && (xao_proper_list_len(p) == 3)) {
            let err = xao_check_thread_expr(nth(2, p), macros);
            if err.is_none() {
                xao_check_thread_params(tail(ps), macros)
            } else {
                err
            }
        } else {
            xao_check_thread_params(tail(ps), macros)
        }
    }
}

/// Validate ->> steps in a defun tail with in-scope type/effect params: at most one `-> ret` (its refinement predicate
/// checked) and one capability slot are skipped exactly like xao-split-def-parts, then the whole remaining tail is code.
pub fn xao_check_thread_def_rest_with_eff(rest: Val, tpset: Val, epset: Val, macros: Val) -> Val {
    let has_ret = (
        pairp(rest) &&
        (
            symbolp(head(rest)) &&
            (
                (string_downcase(head(rest).to_string()) == "->") &&
                (pairp(tail(rest)) && pairp(tail(tail(rest))))
            )
        )
    );
    let pred = if al_truthy(&(has_ret)) {
        tail(xao_split_ret_refinement_with_eff(head(tail(rest)), tpset, epset))
    } else {
        None
    };
    let err0 = (if pred.is_none() { None } else { xao_check_thread_expr(pred, macros) });
    let rem0 = (if al_truthy(&(has_ret)) { tail(tail(rest)) } else { rest });
    let rem1 = if (pairp(rem0) && pairp(tail(rem0)) && al_truthy(&(xao_cap_slot_p(head(rem0))))) {
        tail(rem0)
    } else {
        rem0
    };
    if err0.is_none() {
        xao_check_thread_list(rem1, macros)
    } else {
        err0
    }
}

/// Validate ->> steps across all top-level and module forms, skipping type/struct/data/import/export declarations
/// and the unevaluated arguments of calls to the known macros in `macros`.
pub fn xao_check_thread_top(forms: Val, macros: Val) -> Val {
    if forms.is_none() {
        None
    } else {
        let f = head(forms);
        let err = (if ((!pairp(f)) || (!al_truthy(&(xao_proper_list_p(f)))) || (!symbolp(head(f)))) { xao_check_thread_expr(f, macros) } else { {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "struct") ||
                (hn == "defstruct") ||
                (hn == "data") ||
                (hn == "newtype") ||
                (hn == "type") ||
                (hn == "import") ||
                (hn == "export")) {
                None
            } else if ((hn == "module") && pairp(tail(f))) {
                xao_check_thread_top(tail(tail(f)), macros)
            } else if (((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                (xao_proper_list_len(f) >= 4) &&
                al_truthy(&(xao_fn_hdr_valid_p(head(tail(f))))) &&
                al_truthy(&(xao_proper_list_p(nth(2, f))))) {
                let tpset = xao_tparams_set(xao_fn_hdr_tparams(head(tail(f))), HashMap::new());
                let epset = xao_eparams_set(xao_fn_hdr_eparams(head(tail(f))), HashMap::new());
                let pe = xao_check_thread_params(nth(2, f), macros);
                if pe.is_none() {
                    xao_check_thread_def_rest_with_eff(tail(tail(tail(f))), tpset, epset, macros)
                } else {
                    pe
                }
            } else if ((hn == "defmacro") && (xao_proper_list_len(f) >= 4)) {
                xao_check_thread_list(tail(tail(tail(f))), macros)
            } else if (((hn == "law") || (hn == "bidi-law") || (hn == "verify-theorem")) &&
                (xao_proper_list_len(f) >= 5)) {
                xao_check_thread_list(tail(tail(tail(f))), macros)
            } else if ((hn == "defvar") && (xao_proper_list_len(f) == 3)) {
                xao_check_thread_expr(nth(2, f), macros)
            } else {
                xao_check_thread_expr(f, macros)
            }
        } });
        if err.is_none() {
            xao_check_thread_top(tail(forms), macros)
        } else {
            err
        }
    }
}

/// Clean error message for the first improper (dotted) code form found by xao-improper-code-m.
pub fn xao_improper_msg(bad: Val) -> String {
    if (pairp(bad) && al_eq(head(bad), sym("quote"))) {
        "malformed quote: improper argument list"
    } else {
        concat("improper (dotted) list outside quote: ", format_sexp(xao_fl_dec(bad)))
    }
}

/// The lenient reader treats every non-reserved symbol in the input as a possible macro head.
/// Check that case on demand rather than collecting, sorting and filtering the whole symbol set.
pub fn xao_reader_macro_p(hd: Val, macros: Val) -> bool {
    if macros.is_none() {
        ((!hd.is_none()) && (!al_truthy(&(xao_macro_reserved_p(hd)))))
    } else {
        macros.contains_key(hd)
    }
}

/// Reader core: builtin parse plus a first, lenient dotted-code check (any non-reserved head may be a macro, so only
/// special-form structure is checked), enough for import resolution to walk the forms safely.
pub fn xao_parse_program_raw(src: String) -> (bool, Val) {
    let r = xao_parse_lisp(src);
    if head(r).is_none() {
        r
    } else {
        let bad = xao_improper_code_m(tail(r), None);
        if bad.is_none() {
            r
        } else {
            cons(None, xao_improper_msg(bad))
        }
    }
}

/// Names the compiler refuses as defmacro names (xa-umac-reserved-p), so a call headed by one is never a macro call.
pub fn xao_macro_reserved_p(s: Val) -> bool {
    let hn = string_downcase(s.to_string());
    let n = hn.len();
    (
        (hn == "nil") ||
        (
            (hn == "t") ||
            (
                (hn == "quote") ||
                (
                    (hn == "quasiquote") ||
                    (
                        (hn == "unquote") ||
                        (
                            (hn == "unquote-splicing") ||
                            (
                                (hn == "if") ||
                                (
                                    (hn == "cond") ||
                                    (
                                        (hn == "pack-dyn") ||
                                        (
                                            (hn == "case") ||
                                            (
                                                (hn == "match") ||
                                                (
                                                    (hn == "recv-match") ||
                                                    (
                                                        (hn == "if-some") ||
                                                        (
                                                            (hn == "when-some") ||
                                                            (
                                                                (hn == "if-match") ||
                                                                (
                                                                    (hn == "when-match") ||
                                                                    (
                                                                        (hn == "let") ||
                                                                        (
                                                                            (hn == "let*") ||
                                                                            (
                                                                                (hn == "par-let") ||
                                                                                (
                                                                                    (hn == "mv-let") ||
                                                                                    (
                                                                                        (hn == "bind") ||
                                                                                        (
                                                                                            (hn == "lambda") ||
                                                                                            (
                                                                                                (hn == "progn") ||
                                                                                                (
                                                                                                    (hn == "and") ||
                                                                                                    (
                                                                                                        (hn == "or") ||
                                                                                                        (
                                                                                                            (hn == "def") ||
                                                                                                            (
                                                                                                                (hn == "defun") ||
                                                                                                                (
                                                                                                                    (hn == "def-") ||
                                                                                                                    (
                                                                                                                        (hn == "defun-local") ||
                                                                                                                        (
                                                                                                                            (hn == "defmacro") ||
                                                                                                                            (
                                                                                                                                (hn == "struct") ||
                                                                                                                                (
                                                                                                                                    (hn == "defstruct") ||
                                                                                                                                    (
                                                                                                                                        (hn == "data") ||
                                                                                                                                        (
                                                                                                                                            (hn == "newtype") ||
                                                                                                                                            (
                                                                                                                                                (hn == "module") ||
                                                                                                                                                (
                                                                                                                                                    (hn == "import") ||
                                                                                                                                                    (
                                                                                                                                                        (hn == "export") ||
                                                                                                                                                        (
                                                                                                                                                            (hn == "law") ||
                                                                                                                                                            (
                                                                                                                                                                (hn == "bidi-law") ||
                                                                                                                                                                (
                                                                                                                                                                    (hn == "verify-theorem") ||
                                                                                                                                                                    (
                                                                                                                                                                        (hn == "requires") ||
                                                                                                                                                                        (
                                                                                                                                                                            (hn == "ensures") ||
                                                                                                                                                                            (
                                                                                                                                                                                (hn == "decreases") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (hn == "setq") ||
                                                                                                                                                                                    (
                                                                                                                                                                                        (hn == "defvar") ||
                                                                                                                                                                                        (
                                                                                                                                                                                            (hn == "while") ||
                                                                                                                                                                                            (
                                                                                                                                                                                                (hn == "with-arena") ||
                                                                                                                                                                                                (
                                                                                                                                                                                                    (hn == "catch-return") ||
                                                                                                                                                                                                    (
                                                                                                                                                                                                        (hn == "return-val") ||
                                                                                                                                                                                                        (
                                                                                                                                                                                                            (hn == "values") ||
                                                                                                                                                                                                            (
                                                                                                                                                                                                                (hn == "future") ||
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    (hn == "map") ||
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        (hn == "->>") ||
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                (n >= 5) &&
                                                                                                                                                                                                                                ((&hn[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_")
                                                                                                                                                                                                                            ) ||
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    (n >= 6) &&
                                                                                                                                                                                                                                    ((&hn[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xam_")
                                                                                                                                                                                                                                ) ||
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    (n >= 7) &&
                                                                                                                                                                                                                                    ((&hn[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-std-")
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

/// Post-resolution source checks (dotted code, then ->> shapes) outside macro-call arguments; returns an error or nil.
/// When the guard keeps the program verbatim (unresolved import, external or local strict mode) any non-reserved head
/// may be an unseen macro, so only special-form structure is checked.
pub fn xao_check_res(forms: Vec<Val>, src: String, res: Vec<Val>) -> Val {
    let sc = xao_mg_scan_toplevel(forms, None, al_at(res, 0));
    let fc = al_or(al_at(res, 1), || al_or(al_at(res, 4), || head(sc)));
    let macros = (if al_truthy(&(fc)) { None } else { tail(sc) });
    let bad = (if al_truthy(&(fc)) { None } else { xao_improper_code_m(forms, macros) });
    if (!bad.is_none()) {
        xao_improper_msg(bad)
    } else if (!(al_truthy(&(xao_str_contains_p(src, ">>"))) || al_truthy(&(xao_str_contains_p(src, "|"))))) {
        None
    } else {
        xao_check_thread_top(forms, macros)
    }
}

/// Program reader: like xao-parse-lisp, but unquoted dotted code and malformed ->> are clean errors. File-system
/// free: in-file macros are known and any import counts as unresolved (the CLI uses xao-parse-program-file).
pub fn xao_parse_program(src: String) -> (bool, Val) {
    let r = xao_parse_program_raw(src);
    if head(r).is_none() {
        r
    } else {
        let forms = tail(r);
        let res = vec![
            xao_mg_collect(forms, None, None, HashMap::new()),
            (!((xao_mg_imports(forms, None)).is_none())),
            None,
            None,
            None
        ];
        let err = xao_check_res(forms, src, res);
        if err.is_none() {
            r
        } else {
            cons(None, err)
        }
    }
}

