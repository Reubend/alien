// [Alien pure view (rust) | 225 fns, 0 structs | 23 effectful]
// effects: sys-exec=1, io=4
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Builds the struct/ADT table the compiler's xa-mac-collect-structs gives match expansion, from top-level forms only:
/// "s:<name>" -> struct field count, "v:<variant>" -> #(type nfields), "d:<type>" -> #(type variants tparams) with
/// variants #(name nfields field-types) in declaration order, " tp" -> every generic struct/data tparam, and for the
/// alias pass "n:<name>" -> struct/data tparam count, "t:<alias>" -> #(tparams target), " al" -> t when aliases exist.
pub fn xae_smv_table(forms: Val, smap: Val) -> Val {
    xae_smv_table_loop(forms, smap, xae_smv_decl_loop(forms, map_put(map_put(HashMap::new(), " tp", HashMap::new()), " smap", smap)))
}

/// Pass 1: records struct/data tparam counts and generic tparams, and top-level type aliases (xa-ta-collect-sd-loop,
/// xa-ta-collect-aliases); malformed declarations are skipped, their own validation reports them.
pub fn xae_smv_decl_loop(forms: Val, tbl: Val) -> Val {
    if pairp(forms) {
        let f = head(forms);
        let hn = if (pairp(f) && symbolp(head(f)) && pairp(tail(f)) && al_truthy(&(xae_proper_list_p(f)))) {
            string_downcase(head(f).to_string())
        } else {
            ""
        };
        let hdr = (if (hn == "") { None } else { xae_smv_type_hdr(head(tail(f))) });
        xae_smv_decl_loop(tail(forms), (if hdr.is_none() { tbl } else { (if ((hn == "struct") || (hn == "defstruct") || (hn == "data") || (hn == "newtype")) { xae_smv_add_tps(map_put(tbl, concat("n:", head(hdr)), xae_proper_list_len_loop(tail(hdr), 0)), tail(hdr)) } else { (if ((hn == "type") && (xae_proper_list_len_loop(f, 0) == 3)) { map_put(map_put(tbl, concat("t:", head(hdr)), vec![tail(hdr), nth(2, f)]), " al", true) } else { tbl }) }) }))
    } else {
        tbl
    }
}

/// Pass 2: folds xae-smv-table-form over the top-level forms.
pub fn xae_smv_table_loop(forms: Val, smap: Val, tbl: Val) -> Val {
    if pairp(forms) {
        xae_smv_table_loop(tail(forms), smap, xae_smv_table_form(head(forms), smap, tbl))
    } else {
        tbl
    }
}

/// Adds one top-level struct or data declaration; a malformed one is skipped (its own validation reports it) and the
/// first declaration of a name wins.
pub fn xae_smv_table_form(f: Val, smap: Val, tbl: Val) -> Val {
    if (pairp(f) && symbolp(head(f)) && pairp(tail(f)) && al_truthy(&(xae_proper_list_p(f)))) {
        let hn = string_downcase(head(f).to_string());
        let hdr = xae_smv_type_hdr(head(tail(f)));
        if hdr.is_none() {
            tbl
        } else if ((hn == "struct") || (hn == "defstruct")) {
            xae_smv_table_struct(f, hdr, smap, tbl)
        } else if (hn == "data") {
            xae_smv_table_data(f, hdr, tbl)
        } else {
            tbl
        }
    } else {
        tbl
    }
}

/// Leniently parses a struct/data/alias header into (lowercase-name . lowercase-tparams), or nil when malformed.
pub fn xae_smv_type_hdr(hdr: Val) -> Val {
    if (symbolp(hdr) && (!hdr.is_none())) {
        cons(string_downcase(hdr.to_string()), None)
    } else if (pairp(hdr) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none()) &&
        pairp(tail(hdr)) &&
        al_truthy(&(xae_proper_list_p(hdr)))) {
        cons(string_downcase(head(hdr).to_string()), reverse(xae_collect_sym_strs(tail(hdr), None)))
    } else {
        None
    }
}

/// Records every generic type parameter name in the table's " tp" set (the compiler's __all_tparams).
pub fn xae_smv_add_tps(tbl: Val, tps: Val) -> Val {
    if tps.is_none() {
        tbl
    } else {
        map_put(tbl, " tp", xae_tparam_set(tps, tbl.get(" tp")))
    }
}

/// Registers a struct's field count, using the evaluator's struct field-list reading (one `(f T)` spec vs a field list).
pub fn xae_smv_table_struct(f: Val, hdr: Val, smap: Val, tbl: Val) -> Val {
    let key = concat("s:", head(hdr));
    let fields = xae_defstruct_raw_fields(tail(tail(f)), xae_tparam_set(tail(hdr), HashMap::new()), smap);
    let nf = xae_proper_list_len_loop(fields, 0);
    if (tbl.contains_key(key) || (nf < 0)) {
        tbl
    } else {
        map_put(tbl, key, nf)
    }
}

/// Registers an ADT with its variants (field counts and alias-expanded field types); a declaration with a malformed
/// variant or field spec is skipped.
pub fn xae_smv_table_data(f: Val, hdr: Val, tbl: Val) -> Val {
    let tname = head(hdr);
    let vs = if tbl.contains_key(concat("d:", tname)) {
        sym("bad")
    } else {
        xae_smv_variants(tail(tail(f)), xae_smv_id_sub(tail(hdr), HashMap::new()), tbl, None)
    };
    if al_eq(vs, sym("bad")) {
        tbl
    } else {
        xae_smv_put_vars(vs, tname, map_put(tbl, concat("d:", tname), vec![tname, vs, tail(hdr)]))
    }
}

/// Parses the variant specs of a data declaration into #(name nfields field-types), or the symbol `bad`.
pub fn xae_smv_variants(vars: Val, sub: Val, tbl: Val, acc: Val) -> Val {
    if vars.is_none() {
        reverse(acc)
    } else if (!pairp(vars)) {
        sym("bad")
    } else {
        let v = head(vars);
        if (symbolp(v) && (!v.is_none())) {
            xae_smv_variants(tail(vars), sub, tbl, cons(vec![string_downcase(v.to_string()), 0, None], acc))
        } else if (pairp(v) && symbolp(head(v)) && (!head(v).is_none()) && al_truthy(&(xae_proper_list_p(v)))) {
            let raws = xae_smv_raw_ftypes(tail(v), sub, tbl, None);
            if al_eq(raws, sym("bad")) {
                sym("bad")
            } else {
                xae_smv_variants(tail(vars), sub, tbl, cons(vec![string_downcase(head(v).to_string()), xae_proper_list_len_loop(raws, 0), raws], acc))
            }
        } else {
            sym("bad")
        }
    }
}

/// True when bare variant field symbol `sp` auto-promotes to a typed field (0-arity declared type, in-scope value
/// generic parameter, or nullary builtin value type), matching `xae-rewrite-fields-type-promote` and the AOT compiler.
pub fn xae_smv_bare_prom_p(sp: Val, sub: Val, tbl: Val) -> bool {
    if (sp.is_none() || al_eq(sp, true)) {
        None
    } else {
        let low = string_downcase(sp.to_string());
        let nar = tbl.get(concat("n:", low));
        let tal = tbl.get(concat("t:", low));
        let sar = xae_lookup_tdecl_arity(low, tbl.get(" smap"));
        if (!nar.is_none()) {
            (nar == 0)
        } else if (!tal.is_none()) {
            (al_at(tal, 0)).is_none()
        } else if (!sar.is_none()) {
            (sar == 0)
        } else if (sub.contains_key(low) && (low.len() > 0) && (!(al_at(low, 0) == 33))) {
            true
        } else {
            xae_promotable_builtin_p(sp)
        }
    }
}

/// Field types of a variant's field specs (0 for an untyped field, as xa-mac-struct-rawftypes) after bare-symbol
/// auto-promotion and the compiler's alias pass, or `bad` for a malformed spec.
pub fn xae_smv_raw_ftypes(specs: Val, sub: Val, tbl: Val, acc: Val) -> Val {
    if specs.is_none() {
        reverse(acc)
    } else {
        let sp = head(specs);
        if (symbolp(sp) && (!sp.is_none())) {
            xae_smv_raw_ftypes(tail(specs), sub, tbl, cons(
                if al_truthy(&(xae_smv_bare_prom_p(sp, sub, tbl))) {
                    xae_smv_expand_type(sp, sub, tbl)
                } else {
                    0
                },
                acc
            ))
        } else if (pairp(sp) && symbolp(head(sp)) && pairp(tail(sp)) && tail(tail(sp)).is_none()) {
            xae_smv_raw_ftypes(tail(specs), sub, tbl, cons(xae_smv_expand_type(head(tail(sp)), sub, tbl), acc))
        } else {
            sym("bad")
        }
    }
}

/// Registers each variant name of an ADT as "v:<name>" -> #(type nfields), keeping the first owner of a name.
pub fn xae_smv_put_vars(vs: Val, tname: Val, tbl: Val) -> Val {
    if vs.is_none() {
        tbl
    } else {
        let key = concat("v:", al_at(head(vs), 0));
        xae_smv_put_vars(tail(vs), tname, (if tbl.contains_key(key) { tbl } else { map_put(tbl, key, vec![tname, al_at(head(vs), 1)]) }))
    }
}

/// Identity substitution of enclosing type parameters, which shadow aliases (xa-ta-tpset-submap).
pub fn xae_smv_id_sub(tps: Val, acc: Val) -> Val {
    if pairp(tps) {
        xae_smv_id_sub(tail(tps), map_put(acc, head(tps), string_to_symbol(head(tps))))
    } else {
        acc
    }
}

/// Applies the compiler's alias pass to a declared type when the program has aliases (it skips the pass otherwise).
pub fn xae_smv_expand_type(te: Val, sub: Val, tbl: Val) -> Val {
    if al_truthy(&(tbl.get(" al"))) {
        xae_smv_ta(te, sub, HashMap::new(), tbl, 64)
    } else {
        te
    }
}

/// Mirrors the compiler's type-alias expansion (xa-ta-exp-eval), which rewrites declared types before match expansion:
/// aliases are substituted (`submap` binds shadowing type parameters and alias parameters) and, inside an alias body, a
/// bare non-generic struct/data name becomes `(struct Name)`, an opaque domain for exhaustiveness. Expansion errors
/// (arity, cycles) keep the type as written; the evaluator's alias validation reports them.
pub fn xae_smv_ta(te: Val, submap: Val, vis: Val, tbl: Val, fuel: i64) -> Val {
    if (fuel <= 0) {
        te
    } else if (symbolp(te) && (!te.is_none())) {
        let low = string_downcase(te.to_string());
        let ent = tbl.get(concat("t:", low));
        if submap.contains_key(low) {
            submap.get(low)
        } else if ent.is_none() {
            if ((vis.len() > 0) && (tbl.get(concat("n:", low)) == 0)) {
                vec![sym("struct"), te]
            } else {
                te
            }
        } else if ((!((al_at(ent, 0)).is_none())) || vis.contains_key(low)) {
            te
        } else {
            xae_smv_ta(al_at(ent, 1), HashMap::new(), map_put(vis, low, true), tbl, al_wrap((fuel - 1)))
        }
    } else if (pairp(te) && symbolp(head(te)) && (!head(te).is_none()) && al_truthy(&(xae_proper_list_p(te)))) {
        let hs = string_downcase(head(te).to_string());
        let ent = tbl.get(concat("t:", hs));
        if ((hs == "struct") || (hs == "fn")) {
            te
        } else if ent.is_none() {
            if tail(te).is_none() {
                te
            } else {
                cons(head(te), xae_smv_ta_list(tail(te), submap, vis, tbl, fuel))
            }
        } else if (vis.contains_key(hs) ||
            (!(xae_proper_list_len_loop(al_at(ent, 0), 0) == xae_proper_list_len_loop(tail(te), 0)))) {
            te
        } else {
            xae_smv_ta(al_at(ent, 1), xae_smv_bind_sub(al_at(ent, 0), xae_smv_ta_list(tail(te), submap, vis, tbl, fuel), HashMap::new()), map_put(vis, hs, true), tbl, al_wrap((fuel - 1)))
        }
    } else {
        te
    }
}

/// Expands each type of a list (alias arguments or constructor arguments) under the current substitution.
pub fn xae_smv_ta_list(xs: Val, submap: Val, vis: Val, tbl: Val, fuel: i64) -> Val {
    if pairp(xs) {
        cons(
            xae_smv_ta(head(xs), submap, vis, tbl, fuel),
            xae_smv_ta_list(tail(xs), submap, vis, tbl, fuel)
        )
    } else {
        None
    }
}

/// Binds alias parameters to their expanded argument types (xa-ta-bind-submap).
pub fn xae_smv_bind_sub(tps: Val, vals: Val, acc: Val) -> Val {
    if (pairp(tps) && pairp(vals)) {
        xae_smv_bind_sub(tail(tps), tail(vals), map_put(acc, head(tps), head(vals)))
    } else {
        acc
    }
}

/// Variant record #(type nfields) of a lowercase name, or nil.
pub fn xae_smv_var(tbl: Val, nm: String) -> Val {
    tbl.get(concat("v:", nm))
}

/// Mirrors xa-mac-pat-var-sym-p: a symbol other than `_`, `nil` and `t` binds a variable unless, in an ADT match, it
/// names a variant.
pub fn xae_smv_pvar_p(p: Val, allow_adt: Val, tbl: Val) -> bool {
    if symbolp(p) {
        {
            let nm = string_downcase(p.to_string());
            (
                (!(nm == "_")) &&
                (
                    (!(nm == "nil")) &&
                    ((!(nm == "t")) && ((!al_truthy(&(allow_adt))) || (xae_smv_var(tbl, nm)).is_none()))
                )
            )
        }
    } else {
        None
    }
}

/// Mirrors xa-mac-pat-dup-loop: no pattern binds a variable twice along any `or` path, within the compiler's limits
/// (65536 steps, 512 `or` patterns, 64 queued alternatives).
pub fn xae_smv_dup_loop(stk: Val, seen: Val, alts: Val, allow_adt: Val, tbl: Val, brcnt: i64, orsteps: i64, steps: i64) -> Val {
    if (steps > 65536) {
        xae_raise("Match pattern complexity limit exceeded")
    } else {
        let nsteps = al_wrap((steps + 1));
        if stk.is_none() {
            if alts.is_none() {
                true
            } else {
                xae_smv_dup_loop(head(head(alts)), tail(head(alts)), tail(alts), allow_adt, tbl, brcnt, orsteps, nsteps)
            }
        } else if al_truthy(&(xae_smv_pvar_p(head(stk), allow_adt, tbl))) {
            let low = string_downcase(head(stk).to_string());
            if seen.contains_key(low) {
                xae_raise(concat("Match error: duplicate pattern variable ", head(stk).to_string()))
            } else {
                xae_smv_dup_loop(tail(stk), map_put(seen, low, true), alts, allow_adt, tbl, brcnt, orsteps, nsteps)
            }
        } else if ((!pairp(head(stk))) || (!symbolp(head(head(stk))))) {
            xae_smv_dup_loop(tail(stk), seen, alts, allow_adt, tbl, brcnt, orsteps, nsteps)
        } else {
            let p = head(stk);
            let rem = tail(stk);
            let hn = string_downcase(head(p).to_string());
            if (!al_truthy(&(xae_proper_list_p(tail(p))))) {
                xae_raise((if (hn == "or") { "match: invalid or pattern" } else { "match: invalid pattern list" }))
            } else if (hn == "quote") {
                if (pairp(tail(p)) && tail(tail(p)).is_none()) {
                    xae_smv_dup_loop(rem, seen, alts, allow_adt, tbl, brcnt, orsteps, nsteps)
                } else {
                    xae_raise("Match error: quote pattern expects 1 argument")
                }
            } else if (hn == "__xa_vec_lit") {
                xae_smv_dup_loop(rem, seen, alts, allow_adt, tbl, brcnt, orsteps, nsteps)
            } else if (hn == ":") {
                let sub = (if pairp(tail(p)) { cons(head(tail(p)), rem) } else { rem });
                xae_smv_dup_loop(sub, seen, alts, allow_adt, tbl, brcnt, orsteps, nsteps)
            } else if (hn == "record") {
                let it = xae_t18_rec_extract_items(tail(p), None, None);
                let ns = xae_t18_smv_add_binders_dup(head(it), seen);
                xae_smv_dup_loop(xae_rev_onto(tail(it), rem), ns, alts, allow_adt, tbl, brcnt, orsteps, nsteps)
            } else if (hn == "or") {
                let nos = al_wrap((orsteps + 1));
                if (nos > 512) {
                    xae_raise("Match error: pattern or-expansion limit exceeded")
                } else if tail(p).is_none() {
                    xae_smv_dup_loop(rem, seen, alts, allow_adt, tbl, brcnt, nos, nsteps)
                } else {
                    let pr = xae_smv_dup_push_or(tail(tail(p)), rem, seen, alts, brcnt);
                    xae_smv_dup_loop(cons(head(tail(p)), rem), seen, head(pr), allow_adt, tbl, tail(pr), nos, nsteps)
                }
            } else {
                xae_smv_dup_loop(xae_rev_onto(tail(p), rem), seen, alts, allow_adt, tbl, brcnt, orsteps, nsteps)
            }
        }
    }
}

/// Mirrors xa-mac-pat-dup-push-or: queues the other `or` alternatives with the current binder set (64-branch cap).
pub fn xae_smv_dup_push_or(args: Val, rem: Val, seen: Val, alts: Val, brcnt: i64) -> Val {
    if pairp(args) {
        let nb = al_wrap((brcnt + 1));
        if (nb > 64) {
            xae_raise("Match error: pattern or-expansion limit exceeded")
        } else {
            xae_smv_dup_push_or(tail(args), rem, seen, cons(cons(cons(head(args), rem), seen), alts), nb)
        }
    } else {
        cons(alts, brcnt)
    }
}

/// Mirrors xa-mac-pat-flat-vars-loop: the set of variables a pattern binds (the first alternative of each `or`).
pub fn xae_smv_flat_vars(stk: Val, allow_adt: Val, tbl: Val, vset: Val) -> Val {
    if stk.is_none() {
        vset
    } else if al_truthy(&(xae_smv_pvar_p(head(stk), allow_adt, tbl))) {
        xae_smv_flat_vars(tail(stk), allow_adt, tbl, map_put(vset, string_downcase(head(stk).to_string()), true))
    } else if ((!pairp(head(stk))) || (!symbolp(head(head(stk))))) {
        xae_smv_flat_vars(tail(stk), allow_adt, tbl, vset)
    } else {
        let p = head(stk);
        let hn = string_downcase(head(p).to_string());
        if ((hn == "quote") || (hn == "__xa_vec_lit")) {
            xae_smv_flat_vars(tail(stk), allow_adt, tbl, vset)
        } else if (hn == ":") {
            xae_smv_flat_vars((if pairp(tail(p)) { cons(head(tail(p)), tail(stk)) } else { tail(stk) }), allow_adt, tbl, vset)
        } else if (hn == "record") {
            let it = xae_t18_rec_extract_items(tail(p), None, None);
            xae_smv_flat_vars(xae_rev_onto(tail(it), tail(stk)), allow_adt, tbl, xae_t18_add_binders_set(head(it), vset))
        } else if (hn == "or") {
            xae_smv_flat_vars((if pairp(tail(p)) { cons(head(tail(p)), tail(stk)) } else { tail(stk) }), allow_adt, tbl, vset)
        } else {
            xae_smv_flat_vars(xae_rev_onto(tail(p), tail(stk)), allow_adt, tbl, vset)
        }
    }
}

/// Mirrors xa-mac-collect-ors-loop: the alternative lists of every `or` subpattern, nested ones included.
pub fn xae_smv_collect_ors(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if ((!pairp(head(stk))) || (!symbolp(head(head(stk))))) {
        xae_smv_collect_ors(tail(stk), acc)
    } else {
        let p = head(stk);
        let hn = string_downcase(head(p).to_string());
        if ((hn == "quote") || (hn == "__xa_vec_lit")) {
            xae_smv_collect_ors(tail(stk), acc)
        } else if (hn == ":") {
            xae_smv_collect_ors((if pairp(tail(p)) { cons(head(tail(p)), tail(stk)) } else { tail(stk) }), acc)
        } else if (hn == "record") {
            let it = xae_t18_rec_extract_items(tail(p), None, None);
            xae_smv_collect_ors(xae_rev_onto(tail(it), tail(stk)), acc)
        } else {
            xae_smv_collect_ors(xae_rev_onto(tail(p), tail(stk)), (if (hn == "or") { cons(tail(p), acc) } else { acc }))
        }
    }
}

/// Mirrors xa-mac-check-or-vars-pat: every `or` subpattern is a non-empty proper list whose alternatives all bind the
/// variables of its first alternative.
pub fn xae_smv_check_or_vars(pat: Val, allow_adt: Val, tbl: Val) -> Val {
    xae_smv_check_or_list(xae_smv_collect_ors(vec![pat], None), allow_adt, tbl)
}

/// Checks each collected `or` alternative list in turn (xa-mac-check-one-or).
pub fn xae_smv_check_or_list(ors: Val, allow_adt: Val, tbl: Val) -> Val {
    if ors.is_none() {
        true
    } else if (head(ors).is_none() || (!al_truthy(&(xae_proper_list_p(head(ors)))))) {
        xae_raise("Match error: invalid or-pattern")
    } else {
        let alts = head(ors);
        let ref_ = xae_smv_flat_vars(vec![head(alts)], allow_adt, tbl, HashMap::new());
        let _ok = xae_smv_check_or_alts(tail(alts), ref_, allow_adt, tbl);
        xae_smv_check_or_list(tail(ors), allow_adt, tbl)
    }
}

/// Rejects an `or` alternative whose binder set differs from the first alternative's (xa-mac-check-or-alts-loop).
pub fn xae_smv_check_or_alts(alts: Val, ref_: Val, allow_adt: Val, tbl: Val) -> Val {
    if alts.is_none() {
        true
    } else if al_truthy(&({
        let vs = xae_smv_flat_vars(vec![head(alts)], allow_adt, tbl, HashMap::new());
        (if (vs.len() == ref_.len()) { xae_var_keys_in_p(map_keys(vs), ref_) } else { None })
    })) {
        xae_smv_check_or_alts(tail(alts), ref_, allow_adt, tbl)
    } else {
        xae_raise("Match error: or-pattern alternatives must bind identical variables")
    }
}

/// Mirrors xa-mac-split-all-clauses: #(pat hasg guard body) per clause, with a bare top-level `else` read as `_`.
pub fn xae_smv_split_all(cls: Val, acc: Val) -> Val {
    if pairp(cls) {
        let sc = xae_split_match_clause(head(cls));
        xae_smv_split_all(tail(cls), cons(vec![xae_norm_top_pat(al_at(sc, 0), None), al_at(sc, 1), al_at(sc, 2), al_at(sc, 3)], acc))
    } else {
        reverse(acc)
    }
}

/// Mirrors xa-mac-check-clause-dups: binder uniqueness then `or` consistency for every split clause, in order.
pub fn xae_smv_check_dups(scls: Val, allow_adt: Val, tbl: Val) -> Val {
    if scls.is_none() {
        true
    } else {
        let pat = al_at(head(scls), 0);
        let _d = xae_smv_dup_loop(vec![pat], HashMap::new(), None, allow_adt, tbl, 1, 0, 0);
        let _o = xae_smv_check_or_vars(pat, allow_adt, tbl);
        xae_smv_check_dups(tail(scls), allow_adt, tbl)
    }
}

/// Mirrors xa-mac-adt-detect-pat: the data record of the first variant a top-level pattern (or a top-level `or`
/// alternative) names, or nil.
pub fn xae_smv_detect_pat(stk: Val, tbl: Val) -> Val {
    if stk.is_none() {
        None
    } else if (pairp(head(stk)) && symbolp(head(head(stk)))) {
        let pat = head(stk);
        let hn = string_downcase(head(pat).to_string());
        if (hn == "or") {
            xae_smv_detect_pat(append((if al_truthy(&(xae_proper_list_p(tail(pat)))) { tail(pat) } else { None }), tail(stk)), tbl)
        } else {
            let v = xae_smv_var(tbl, hn);
            if v.is_none() {
                xae_smv_detect_pat(tail(stk), tbl)
            } else {
                tbl.get(concat("d:", al_at(v, 0)))
            }
        }
    } else if symbolp(head(stk)) {
        let sn = string_downcase(head(stk).to_string());
        if ((sn == "_") || (sn == "else") || (sn == "t") || (sn == "nil")) {
            xae_smv_detect_pat(tail(stk), tbl)
        } else {
            let v = xae_smv_var(tbl, sn);
            if v.is_none() {
                xae_smv_detect_pat(tail(stk), tbl)
            } else {
                tbl.get(concat("d:", al_at(v, 0)))
            }
        }
    } else {
        xae_smv_detect_pat(tail(stk), tbl)
    }
}

/// Mirrors xa-mac-adt-detect: the data record of the first clause whose top-level pattern names a variant.
pub fn xae_smv_detect(cls: Val, tbl: Val) -> Val {
    if pairp(cls) {
        let hit = (if pairp(head(cls)) { xae_smv_detect_pat(vec![head(head(cls))], tbl) } else { None });
        if hit.is_none() {
            xae_smv_detect(tail(cls), tbl)
        } else {
            hit
        }
    } else {
        None
    }
}

/// Mirrors xa-mac-has-any-adt-pat: does a variant name appear at any depth of a pattern (outside quoted data)?
pub fn xae_smv_any_adt_pat(stk: Val, tbl: Val) -> Val {
    if stk.is_none() {
        None
    } else if (pairp(head(stk)) && symbolp(head(head(stk)))) {
        let pat = head(stk);
        let hn = string_downcase(head(pat).to_string());
        if ((hn == "quote") || (hn == "__xa_vec_lit")) {
            xae_smv_any_adt_pat(tail(stk), tbl)
        } else if (hn == ":") {
            xae_smv_any_adt_pat((if pairp(tail(pat)) { cons(head(tail(pat)), tail(stk)) } else { tail(stk) }), tbl)
        } else if (hn == "record") {
            let it = xae_t18_rec_extract_items(tail(pat), None, None);
            xae_smv_any_adt_pat(append(tail(it), tail(stk)), tbl)
        } else if (!((xae_smv_var(tbl, hn)).is_none())) {
            true
        } else {
            xae_smv_any_adt_pat(append((if al_truthy(&(xae_proper_list_p(tail(pat)))) { tail(pat) } else { None }), tail(stk)), tbl)
        }
    } else if symbolp(head(stk)) {
        let sn = string_downcase(head(stk).to_string());
        if ((sn == "_") || (sn == "else") || (sn == "t") || (sn == "nil")) {
            xae_smv_any_adt_pat(tail(stk), tbl)
        } else if (!((xae_smv_var(tbl, sn)).is_none())) {
            true
        } else {
            xae_smv_any_adt_pat(tail(stk), tbl)
        }
    } else {
        xae_smv_any_adt_pat(tail(stk), tbl)
    }
}

/// Mirrors xa-mac-has-any-adt-p over raw match clauses.
pub fn xae_smv_any_adt(cls: Val, tbl: Val) -> Val {
    if (!pairp(cls)) {
        None
    } else if (pairp(head(cls)) && al_truthy(&(xae_smv_any_adt_pat(vec![head(head(cls))], tbl)))) {
        true
    } else {
        xae_smv_any_adt(tail(cls), tbl)
    }
}

/// Mirrors xa-mac-adt-simple-fields-p: every field pattern is a plain variable or `_` (no literal or variant).
pub fn xae_smv_simple_fields_p(pats: Val, tbl: Val) -> Val {
    if (!pairp(pats)) {
        true
    } else if symbolp(head(pats)) {
        let nm = string_downcase(head(pats).to_string());
        if ((nm == "nil") || (nm == "t") || (!((xae_smv_var(tbl, nm)).is_none()))) {
            None
        } else {
            xae_smv_simple_fields_p(tail(pats), tbl)
        }
    } else {
        None
    }
}

/// Structural membership (`equal`) of a pattern among earlier unguarded arm patterns (xa-mac-adt-pat-in-list-p).
pub fn xae_smv_member_p(p: Val, ps: Val) -> Val {
    if ps.is_none() {
        None
    } else if (p == head(ps)) {
        true
    } else {
        xae_smv_member_p(p, tail(ps))
    }
}

/// Field-count check shared by ADT arm validation: raises the compiler's "expects N fields" message on a mismatch.
pub fn xae_smv_chk_arity(hn: String, v: Val, got: i64) -> Val {
    if (got == al_at(v, 1)) {
        true
    } else {
        xae_raise(concat("Match error: variant ", hn, " expects ", (al_at(v, 1)).to_string(), " fields, got ", got.to_string()))
    }
}

/// Mirrors xa-mac-adt-or-check2: validates the alternatives of a top-level ADT `or` arm (variant membership, field
/// counts, duplicates against earlier arms) and returns #(seen seenpats owild).
pub fn xae_smv_or_check(stk: Val, tname: Val, tbl: Val, hasg: Val, preseen: Val, seen: Val, seenpats: Val, owild: Val) -> Val {
    if stk.is_none() {
        vec![seen, seenpats, owild]
    } else {
        let p = head(stk);
        let rem = tail(stk);
        if (p.is_none() || (symbolp(p) && (string_downcase(p.to_string()) == "nil"))) {
            xae_raise("Match error: invalid nil pattern in data match")
        } else if (pairp(p) && symbolp(head(p))) {
            let hn = string_downcase(head(p).to_string());
            let fargs = tail(p);
            if (!al_truthy(&(xae_proper_list_p(fargs)))) {
                xae_raise("Match error: invalid pattern list in data match")
            } else if (hn == "or") {
                if fargs.is_none() {
                    xae_raise("Match error: empty or-pattern in data match")
                } else {
                    xae_smv_or_check(append(fargs, rem), tname, tbl, hasg, preseen, seen, seenpats, owild)
                }
            } else {
                let v = xae_smv_var(tbl, hn);
                if v.is_none() {
                    xae_raise(concat("Match error: unknown variant ", hn))
                } else if (!(al_at(v, 0) == tname)) {
                    xae_raise(concat("Match error: variant ", hn, " does not belong to data type ", tname))
                } else if (!(al_truthy(&(xae_smv_chk_arity(hn, v, xae_proper_list_len_loop(fargs, 0)))))) {
                    None
                } else if preseen.contains_key(hn) {
                    xae_raise(concat("Match error: duplicate pattern for variant ", hn))
                } else if ((!al_truthy(&(hasg))) && al_truthy(&(xae_smv_member_p(p, seenpats)))) {
                    xae_raise(concat("Match error: duplicate pattern for variant ", hn))
                } else {
                    xae_smv_or_check(rem, tname, tbl, hasg, preseen, if ((!al_truthy(&(hasg))) && al_truthy(&(xae_smv_simple_fields_p(fargs, tbl)))) {
                        map_put(seen, hn, true)
                    } else {
                        seen
                    }, (if al_truthy(&(hasg)) { seenpats } else { cons(p, seenpats) }), owild)
                }
            }
        } else if symbolp(p) {
            let sn = string_downcase(p.to_string());
            let v = (if (sn == "t") { None } else { xae_smv_var(tbl, sn) });
            if (sn == "t") {
                xae_smv_or_check(rem, tname, tbl, hasg, preseen, seen, seenpats, owild)
            } else if v.is_none() {
                xae_smv_or_check(rem, tname, tbl, hasg, preseen, seen, seenpats, true)
            } else if (!(al_at(v, 0) == tname)) {
                xae_raise(concat("Match error: variant ", sn, " does not belong to data type ", tname))
            } else if (!(al_at(v, 1) == 0)) {
                xae_raise(concat("Match error: variant ", sn, " expects ", (al_at(v, 1)).to_string(), " fields, got 0"))
            } else if preseen.contains_key(sn) {
                xae_raise(concat("Match error: duplicate pattern for variant ", sn))
            } else if ((!al_truthy(&(hasg))) && al_truthy(&(xae_smv_member_p(p, seenpats)))) {
                xae_raise(concat("Match error: duplicate pattern for variant ", sn))
            } else {
                xae_smv_or_check(rem, tname, tbl, hasg, preseen, (if al_truthy(&(hasg)) { seen } else { map_put(seen, sn, true) }), (if al_truthy(&(hasg)) { seenpats } else { cons(p, seenpats) }), owild)
            }
        } else {
            xae_raise("Match error: invalid pattern in data match")
        }
    }
}

/// Mirrors xa-mac-adt-validate-scls over clauses whose top-level `t`/`else` read as `_`: rejects `nil` patterns,
/// unknown or foreign variants, wrong field counts, duplicate variant arms and arms after an unguarded wildcard, and
/// returns #(seen haswild) for the exhaustiveness check.
pub fn xae_smv_adt_validate(scls: Val, tname: Val, tbl: Val, seen: Val, seenpats: Val, haswild: Val) -> Val {
    if scls.is_none() {
        vec![seen, haswild]
    } else if al_truthy(&(haswild)) {
        xae_raise("Match error: unreachable arm after wildcard")
    } else {
        let sc = head(scls);
        let pat = al_at(sc, 0);
        let hasg = al_at(sc, 1);
        if (pat.is_none() || (symbolp(pat) && (string_downcase(pat.to_string()) == "nil"))) {
            xae_raise("Match error: invalid nil pattern in data match")
        } else if (pairp(pat) && symbolp(head(pat))) {
            let hn = string_downcase(head(pat).to_string());
            let fargs = tail(pat);
            if (!al_truthy(&(xae_proper_list_p(fargs)))) {
                xae_raise("Match error: invalid pattern list in data match")
            } else if (hn == "or") {
                if fargs.is_none() {
                    xae_raise("Match error: empty or-pattern in data match")
                } else {
                    let ores = xae_smv_or_check(fargs, tname, tbl, hasg, seen, seen, seenpats, None);
                    xae_smv_adt_validate(tail(scls), tname, tbl, al_at(ores, 0), al_at(ores, 1), (if ((!al_truthy(&(hasg))) && al_truthy(&(al_at(ores, 2)))) { true } else { haswild }))
                }
            } else {
                let v = xae_smv_var(tbl, hn);
                if v.is_none() {
                    xae_raise(concat("Match error: unknown variant ", hn))
                } else if (!(al_at(v, 0) == tname)) {
                    xae_raise(concat("Match error: variant ", hn, " does not belong to data type ", tname))
                } else if (!(al_truthy(&(xae_smv_chk_arity(hn, v, xae_proper_list_len_loop(fargs, 0)))))) {
                    None
                } else if seen.contains_key(hn) {
                    xae_raise(concat("Match error: duplicate pattern for variant ", hn))
                } else if ((!al_truthy(&(hasg))) && al_truthy(&(xae_smv_member_p(pat, seenpats)))) {
                    xae_raise(concat("Match error: duplicate pattern for variant ", hn))
                } else {
                    xae_smv_adt_validate(tail(scls), tname, tbl, if ((!al_truthy(&(hasg))) && al_truthy(&(xae_smv_simple_fields_p(fargs, tbl)))) {
                        map_put(seen, hn, true)
                    } else {
                        seen
                    }, (if al_truthy(&(hasg)) { seenpats } else { cons(pat, seenpats) }), haswild)
                }
            }
        } else if symbolp(pat) {
            let sn = string_downcase(pat.to_string());
            let wild = ((sn == "_") || ((sn == "else") || (sn == "t")));
            let v = (if al_truthy(&(wild)) { None } else { xae_smv_var(tbl, sn) });
            if v.is_none() {
                xae_smv_adt_validate(tail(scls), tname, tbl, seen, seenpats, (if al_truthy(&(hasg)) { haswild } else { true }))
            } else if (!(al_at(v, 0) == tname)) {
                xae_raise(concat("Match error: variant ", sn, " does not belong to data type ", tname))
            } else if (!(al_at(v, 1) == 0)) {
                xae_raise(concat("Match error: variant ", sn, " expects ", (al_at(v, 1)).to_string(), " fields, got 0"))
            } else if seen.contains_key(sn) {
                xae_raise(concat("Match error: duplicate pattern for variant ", sn))
            } else if ((!al_truthy(&(hasg))) && al_truthy(&(xae_smv_member_p(pat, seenpats)))) {
                xae_raise(concat("Match error: duplicate pattern for variant ", sn))
            } else {
                xae_smv_adt_validate(tail(scls), tname, tbl, (if al_truthy(&(hasg)) { seen } else { map_put(seen, sn, true) }), (if al_truthy(&(hasg)) { seenpats } else { cons(pat, seenpats) }), haswild)
            }
        } else {
            xae_raise("Match error: invalid pattern in data match")
        }
    }
}

/// Mirrors xa-mac-adt-collect-sub-or for one variant: the field-pattern lists of the matching `or` alternatives.
pub fn xae_smv_sub_or(alts: Val, vn: String, acc: Val) -> Val {
    if pairp(alts) {
        let p = head(alts);
        if (pairp(p) && symbolp(head(p)) && (string_downcase(head(p).to_string()) == "or")) {
            xae_smv_sub_or(append(tail(p), tail(alts)), vn, acc)
        } else if (pairp(p) && symbolp(head(p)) && (string_downcase(head(p).to_string()) == vn)) {
            xae_smv_sub_or(tail(alts), vn, cons(tail(p), acc))
        } else if (symbolp(p) && (string_downcase(p.to_string()) == vn)) {
            xae_smv_sub_or(tail(alts), vn, cons(None, acc))
        } else {
            xae_smv_sub_or(tail(alts), vn, acc)
        }
    } else {
        acc
    }
}

/// Mirrors xa-mac-adt-ung-vrows: the field-pattern rows of the unguarded arms naming variant `vn` (in any order).
pub fn xae_smv_ung_rows(scls: Val, vn: String, acc: Val) -> Val {
    if scls.is_none() {
        acc
    } else {
        let pat = al_at(head(scls), 0);
        xae_smv_ung_rows(tail(scls), vn, (if al_truthy(&(al_at(head(scls), 1))) { acc } else { (if (pairp(pat) && symbolp(head(pat))) { {
            let hn = string_downcase(head(pat).to_string());
            if (hn == "or") {
                xae_smv_sub_or(tail(pat), vn, acc)
            } else if (hn == vn) {
                cons(tail(pat), acc)
            } else {
                acc
            }
        } } else { (if (symbolp(pat) && (string_downcase(pat.to_string()) == vn)) { cons(None, acc) } else { acc }) }) }))
    }
}

/// Mirrors xa-mac-mat-targ-for: the type argument bound to ADT type parameter `s` (0 when unknown), else `rt`.
pub fn xae_smv_targ_for(s: String, rt: Val, tps: Val, targs: Val) -> Val {
    if (!pairp(tps)) {
        rt
    } else if (s == head(tps)) {
        if pairp(targs) {
            head(targs)
        } else {
            0
        }
    } else {
        xae_smv_targ_for(s, rt, tail(tps), (if pairp(targs) { tail(targs) } else { None }))
    }
}

/// Mirrors xa-mac-mat-subst-eval: substitutes an ADT's type parameters in a raw field type (heads are kept).
pub fn xae_smv_subst(rt: Val, tps: Val, targs: Val) -> Val {
    if (symbolp(rt) && (!rt.is_none())) {
        xae_smv_targ_for(string_downcase(rt.to_string()), rt, tps, targs)
    } else if (pairp(rt) && pairp(tail(rt)) && al_truthy(&(xae_proper_list_p(rt)))) {
        cons(head(rt), xae_smv_domains(tail(rt), tps, targs))
    } else {
        rt
    }
}

/// Mirrors xa-mac-mat-field-domains for source declarations: raw field types instantiated with type arguments.
pub fn xae_smv_domains(raws: Val, tps: Val, targs: Val) -> Val {
    if pairp(raws) {
        cons(xae_smv_subst(head(raws), tps, targs), xae_smv_domains(tail(raws), tps, targs))
    } else {
        None
    }
}

/// Mirrors xa-mac-mat-resolve: (data-record . type-args) for a column type naming a declared ADT; a type parameter
/// (the definition's own, or a generic struct/data tparam no declared nullary type of the same name shadows), a builtin,
/// a struct, an alias-wrapped `(struct Name)` or an unknown (0) type is an open domain (nil).
pub fn xae_smv_resolve(rt: Val, tbl: Val, fntps: Val) -> Val {
    if rt.is_none() {
        None
    } else if symbolp(rt) {
        let s = string_downcase(rt.to_string());
        if (((tbl.get(" tp")).contains_key(s) && (!(tbl.get(concat("n:", s)) == 0))) ||
            fntps.contains_key(s)) {
            None
        } else {
            let d = tbl.get(concat("d:", s));
            if d.is_none() {
                None
            } else {
                cons(d, None)
            }
        }
    } else if (pairp(rt) && symbolp(head(rt)) && (!head(rt).is_none()) && al_truthy(&(xae_proper_list_p(rt)))) {
        let d = tbl.get(concat("d:", string_downcase(head(rt).to_string())));
        if d.is_none() {
            None
        } else {
            cons(d, tail(rt))
        }
    } else {
        None
    }
}

/// Mirrors xa-mac-mat-is-wild-p: `_` and binder symbols are wildcards; `nil`, `t`, literals and variants are not.
pub fn xae_smv_wild_p(p: Val, tbl: Val) -> bool {
    if symbolp(p) {
        let sn = string_downcase(p.to_string());
        if (sn == "_") {
            true
        } else if ((sn == "nil") || (sn == "t")) {
            None
        } else {
            (xae_smv_var(tbl, sn)).is_none()
        }
    } else {
        None
    }
}

/// Tests whether some matrix row holds only wildcards (xa-mac-mat-any-wild-row-p).
pub fn xae_smv_wild_row_p(rows: Val, tbl: Val) -> Val {
    if rows.is_none() {
        None
    } else if al_truthy(&(xae_smv_all_wild_p(head(rows), tbl))) {
        true
    } else {
        xae_smv_wild_row_p(tail(rows), tbl)
    }
}

/// Tests whether every cell of a matrix row is a wildcard (xa-mac-mat-row-wild-p).
pub fn xae_smv_all_wild_p(row: Val, tbl: Val) -> Val {
    if (!pairp(row)) {
        true
    } else if al_truthy(&(xae_smv_wild_p(head(row), tbl))) {
        xae_smv_all_wild_p(tail(row), tbl)
    } else {
        None
    }
}

/// Builds `n` wildcard cells (xa-mac-mat-mk-wilds).
pub fn xae_smv_wilds(n: i64, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xae_smv_wilds(al_wrap((n - 1)), cons(sym("_"), acc))
    }
}

/// Mirrors xa-mac-mat-replace-col: replaces column `c` of a row with the spliced list `sub`.
pub fn xae_smv_replace_col(row: Val, c: i64, sub: Val, acc: Val) -> Val {
    if (!pairp(row)) {
        reverse(acc)
    } else if (c == 0) {
        xae_smv_replace_col(tail(row), al_wrap((c - 1)), sub, xae_rev_onto(sub, acc))
    } else {
        xae_smv_replace_col(tail(row), al_wrap((c - 1)), sub, cons(head(row), acc))
    }
}

/// Mirrors xa-mac-mat-flat-ors: nested `or` cells flattened into one alternative list.
pub fn xae_smv_flat_ors(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        reverse(acc)
    } else if (pairp(head(stk)) &&
        symbolp(head(head(stk))) &&
        (string_downcase(head(head(stk)).to_string()) == "or")) {
        xae_smv_flat_ors(append(tail(head(stk)), tail(stk)), acc)
    } else {
        xae_smv_flat_ors(tail(stk), cons(head(stk), acc))
    }
}

/// Mirrors xa-mac-mat-expand-col-rows: one row per `or` alternative in column `c`.
pub fn xae_smv_expand_rows(rows: Val, c: i64, acc: Val) -> Val {
    if rows.is_none() {
        reverse(acc)
    } else {
        let pc = nth(c, head(rows));
        if (pairp(pc) && symbolp(head(pc)) && (string_downcase(head(pc).to_string()) == "or")) {
            xae_smv_expand_rows(tail(rows), c, xae_smv_expand_alts(head(rows), c, xae_smv_flat_ors(tail(pc), None), acc))
        } else {
            xae_smv_expand_rows(tail(rows), c, cons(head(rows), acc))
        }
    }
}

/// Pushes one copy of `row` per alternative placed in column `c` (xa-mac-mat-expand-col-alts).
pub fn xae_smv_expand_alts(row: Val, c: i64, alts: Val, acc: Val) -> Val {
    if alts.is_none() {
        acc
    } else {
        xae_smv_expand_alts(row, c, tail(alts), cons(xae_smv_replace_col(row, c, vec![head(alts)], None), acc))
    }
}

/// Mirrors xa-mac-mat-find-col: the leftmost column holding a non-wildcard cell, or -1.
pub fn xae_smv_find_col(rows: Val, c: i64, ncols: i64, tbl: Val) -> Val {
    if (c >= ncols) {
        -1
    } else if al_truthy(&(xae_smv_col_nonwild_p(rows, c, tbl))) {
        c
    } else {
        xae_smv_find_col(rows, al_wrap((c + 1)), ncols, tbl)
    }
}

/// Tests whether column `c` holds a non-wildcard cell in some row (xa-mac-mat-col-has-nonwild-p).
pub fn xae_smv_col_nonwild_p(rows: Val, c: i64, tbl: Val) -> Val {
    if rows.is_none() {
        None
    } else if al_truthy(&(xae_smv_wild_p(nth(c, head(rows)), tbl))) {
        xae_smv_col_nonwild_p(tail(rows), c, tbl)
    } else {
        true
    }
}

/// Mirrors xa-mac-mat-spec-rows: specializes column `c` on variant `vname` of arity `varity`; a nil `vname` keeps
/// only the wildcard rows (the default matrix of an open domain).
pub fn xae_smv_spec_rows(rows: Val, c: i64, vname: Val, varity: i64, tbl: Val, acc: Val) -> Val {
    if rows.is_none() {
        reverse(acc)
    } else {
        let row = head(rows);
        let pc = nth(c, row);
        if al_truthy(&(xae_smv_wild_p(pc, tbl))) {
            xae_smv_spec_rows(tail(rows), c, vname, varity, tbl, cons(xae_smv_replace_col(row, c, xae_smv_wilds(varity, None), None), acc))
        } else if (al_truthy(&(vname)) &&
            pairp(pc) &&
            symbolp(head(pc)) &&
            (string_downcase(head(pc).to_string()) == vname) &&
            (xae_proper_list_len_loop(tail(pc), 0) == varity)) {
            xae_smv_spec_rows(tail(rows), c, vname, varity, tbl, cons(xae_smv_replace_col(row, c, tail(pc), None), acc))
        } else if (al_truthy(&(vname)) &&
            symbolp(pc) &&
            (string_downcase(pc.to_string()) == vname) &&
            (varity == 0)) {
            xae_smv_spec_rows(tail(rows), c, vname, varity, tbl, cons(xae_smv_replace_col(row, c, None, None), acc))
        } else {
            xae_smv_spec_rows(tail(rows), c, vname, varity, tbl, acc)
        }
    }
}

/// Mirrors xa-mac-mat-push-vmeta: one specialized sub-problem per constructor of the resolved column ADT.
pub fn xae_smv_push_vars(vs: Val, drec: Val, targs: Val, rows: Val, types: Val, c: i64, tbl: Val, work: Val) -> Val {
    if pairp(vs) {
        let fields = xae_smv_domains(al_at(head(vs), 2), al_at(drec, 2), targs);
        let srows = xae_smv_spec_rows(rows, c, al_at(head(vs), 0), xae_proper_list_len_loop(fields, 0), tbl, None);
        xae_smv_push_vars(tail(vs), drec, targs, rows, types, c, tbl, cons(cons(srows, xae_smv_replace_col(types, c, fields, None)), work))
    } else {
        work
    }
}

/// Mirrors xa-mac-mat-exhaust-loop: proves coverage of declared field domains over a pattern-matrix worklist.
pub fn xae_smv_exhaust(work: Val, tbl: Val, fntps: Val) -> Val {
    if work.is_none() {
        true
    } else {
        let rows = head(head(work));
        let types = tail(head(work));
        let rem = tail(work);
        if rows.is_none() {
            None
        } else if al_truthy(&(xae_smv_wild_row_p(rows, tbl))) {
            xae_smv_exhaust(rem, tbl, fntps)
        } else {
            let c = xae_smv_find_col(rows, 0, xae_proper_list_len_loop(types, 0), tbl);
            let erows = xae_smv_expand_rows(rows, c, None);
            let dr = xae_smv_resolve(nth(c, types), tbl, fntps);
            if al_truthy(&(dr)) {
                xae_smv_exhaust(xae_smv_push_vars(al_at(head(dr), 1), head(dr), tail(dr), erows, types, c, tbl, rem), tbl, fntps)
            } else {
                xae_smv_exhaust(cons(
                    cons(xae_smv_spec_rows(erows, c, None, 0, tbl, None), xae_smv_replace_col(types, c, None, None)),
                    rem
                ), tbl, fntps)
            }
        }
    }
}

/// Mirrors xa-mac-adt-check-exhaust: every variant of the matched ADT is covered by a simple unguarded arm or by a
/// matrix proof over its field domains instantiated with the scrutinee's type arguments.
pub fn xae_smv_check_exhaust(vs: Val, seen: Val, tname: String, scls: Val, targs: Val, drec: Val, tbl: Val, fntps: Val) -> Val {
    if (!pairp(vs)) {
        true
    } else if seen.contains_key(al_at(head(vs), 0)) {
        xae_smv_check_exhaust(tail(vs), seen, tname, scls, targs, drec, tbl, fntps)
    } else {
        let vn = al_at(head(vs), 0);
        let rows = xae_smv_ung_rows(scls, vn, None);
        if ((!rows.is_none()) &&
            al_truthy(&(xae_smv_exhaust(vec![cons(rows, xae_smv_domains(al_at(head(vs), 2), al_at(drec, 2), targs))], tbl, fntps)))) {
            xae_smv_check_exhaust(tail(vs), seen, tname, scls, targs, drec, tbl, fntps)
        } else {
            xae_raise(concat("Non-exhaustive match on ", tname, ": missing variant ", vn))
        }
    }
}

/// Mirrors the error behavior of xa-mac-pt-eval: walks a pattern as the compiler lowers it, rejecting a non-symbol
/// head, a `cons` without exactly 2 parts, an unknown head and wrong struct or variant field counts.
pub fn xae_smv_pt_chk(pat: Val, allow_adt: Val, tbl: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || stringp(pat)) {
        true
    } else if symbolp(pat) {
        let nm = string_downcase(pat.to_string());
        let v = if ((!al_truthy(&(allow_adt))) || (nm == "nil") || (nm == "t")) {
            None
        } else {
            xae_smv_var(tbl, nm)
        };
        if (v.is_none() || (al_at(v, 1) == 0)) {
            true
        } else {
            xae_raise(concat("Match error: variant ", nm, " expects ", (al_at(v, 1)).to_string(), " fields, got 0"))
        }
    } else if (!pairp(pat)) {
        true
    } else if (!symbolp(head(pat))) {
        xae_raise("match: invalid pattern")
    } else {
        let hn = string_downcase(head(pat).to_string());
        let args = tail(pat);
        if ((hn == "quote") || (hn == "__xa_vec_lit")) {
            true
        } else if (hn == "record") {
            xae_t18_smv_pt_chk_rec(pat, allow_adt, tbl, None)
        } else if (hn == ":") {
            xae_t18_smv_pt_chk_ty(pat, allow_adt, tbl, None)
        } else if ((hn == "list") || (hn == "vec")) {
            xae_smv_pt_chk_list(args, allow_adt, tbl)
        } else if (hn == "or") {
            xae_t18_smv_pt_chk_or_list(args, allow_adt, tbl, true)
        } else if (hn == "cons") {
            if (xae_proper_list_len_loop(args, 0) == 2) {
                xae_smv_pt_chk_list(args, allow_adt, tbl)
            } else {
                xae_raise("match: cons pattern expects 2 args")
            }
        } else if (!((tbl.get(concat("s:", hn))).is_none())) {
            if (xae_proper_list_len_loop(args, 0) == tbl.get(concat("s:", hn))) {
                xae_smv_pt_chk_list(args, allow_adt, tbl)
            } else {
                xae_raise(concat("match: wrong arity for struct ", hn))
            }
        } else {
            let v = xae_smv_var(tbl, hn);
            if v.is_none() {
                xae_raise(concat("match: unknown pattern head: ", hn))
            } else {
                xae_smv_chk_arity(hn, v, xae_proper_list_len_loop(args, 0));
                xae_smv_pt_chk_list(args, allow_adt, tbl)
            }
        }
    }
}

/// Applies xae-smv-pt-chk to each subpattern in order.
pub fn xae_smv_pt_chk_list(xs: Val, allow_adt: Val, tbl: Val) -> Val {
    if pairp(xs) {
        xae_smv_pt_chk(head(xs), allow_adt, tbl);
        xae_smv_pt_chk_list(tail(xs), allow_adt, tbl)
    } else {
        true
    }
}

/// Mirrors xa-mac-pat-has-or-vars-p: does some `or` subpattern bind variables (its arm then lowers per disjunct)?
pub fn xae_smv_has_or_vars(stk: Val, allow_adt: Val, tbl: Val) -> Val {
    if stk.is_none() {
        None
    } else if ((!pairp(head(stk))) || (!symbolp(head(head(stk))))) {
        xae_smv_has_or_vars(tail(stk), allow_adt, tbl)
    } else {
        let p = head(stk);
        let hn = string_downcase(head(p).to_string());
        if ((hn == "quote") || (hn == "__xa_vec_lit")) {
            xae_smv_has_or_vars(tail(stk), allow_adt, tbl)
        } else if (hn == ":") {
            xae_smv_has_or_vars((if pairp(tail(p)) { cons(head(tail(p)), tail(stk)) } else { tail(stk) }), allow_adt, tbl)
        } else if (hn == "record") {
            let it = xae_t18_rec_extract_items(tail(p), None, None);
            xae_smv_has_or_vars(xae_rev_onto(tail(it), tail(stk)), allow_adt, tbl)
        } else if (hn == "or") {
            if ((xae_smv_flat_vars(vec![p], allow_adt, tbl, HashMap::new())).len() > 0) {
                true
            } else {
                xae_smv_has_or_vars(tail(stk), allow_adt, tbl)
            }
        } else {
            xae_smv_has_or_vars(xae_rev_onto(tail(p), tail(stk)), allow_adt, tbl)
        }
    }
}

/// Mirrors xa-mac-pat-find-or: the one-step expansion of the leftmost `or` subpattern (nil when there is none).
pub fn xae_smv_find_or(cur: Val, ctx: Val) -> Val {
    if pairp(cur) {
        let hd = head(cur);
        if (symbolp(hd) &&
            ((string_downcase(hd.to_string()) == "quote") || (hd.to_string() == "__xa_vec_lit"))) {
            xae_smv_find_or_cont(cur, ctx)
        } else if (symbolp(hd) && (string_downcase(hd.to_string()) == ":")) {
            xae_t18_smv_find_or_ty(cur, ctx)
        } else if (symbolp(hd) && (string_downcase(hd.to_string()) == "record")) {
            xae_t18_smv_find_or_rec(cur, ctx)
        } else if (symbolp(hd) && (string_downcase(hd.to_string()) == "or")) {
            xae_smv_plug_alts(tail(cur), ctx, None)
        } else {
            xae_smv_find_or(head(cur), cons(cons(None, tail(cur)), ctx))
        }
    } else {
        xae_smv_find_or_cont(cur, ctx)
    }
}

/// Continuation of xae-smv-find-or across sibling elements and enclosing zipper frames (xa-mac-pat-find-or-cont).
pub fn xae_smv_find_or_cont(val: Val, ctx: Val) -> Val {
    if ctx.is_none() {
        None
    } else {
        let ndone = cons(val, head(head(ctx)));
        let todo = tail(head(ctx));
        if pairp(todo) {
            xae_smv_find_or(head(todo), cons(cons(ndone, tail(todo)), tail(ctx)))
        } else {
            xae_smv_find_or_cont(reverse(ndone), tail(ctx))
        }
    }
}

/// Plugs each `or` alternative back into its zipper context (xa-mac-pat-plug-or-alts).
pub fn xae_smv_plug_alts(alts: Val, ctx: Val, acc: Val) -> Val {
    if pairp(alts) {
        xae_smv_plug_alts(tail(alts), ctx, cons(xae_smv_plug(head(alts), ctx), acc))
    } else {
        reverse(acc)
    }
}

/// Rebuilds a pattern around a replacement subpattern through its zipper frames (xa-mac-pat-plug-ctx).
pub fn xae_smv_plug(val: Val, ctx: Val) -> Val {
    if ctx.is_none() {
        val
    } else {
        xae_smv_plug(xae_rev_onto(head(head(ctx)), cons(val, tail(head(ctx)))), tail(ctx))
    }
}

/// Mirrors xa-mac-pat-dist-ors: distributes nested `or` patterns into disjuncts, rejecting more than 128 branches.
pub fn xae_smv_dist_ors(todo: Val, done: Val, cnt: i64) -> Val {
    if todo.is_none() {
        reverse(done)
    } else {
        let ex = xae_smv_find_or(head(todo), None);
        if ex.is_none() {
            xae_smv_dist_ors(tail(todo), cons(head(todo), done), cnt)
        } else {
            let nc = al_wrap((cnt + xae_proper_list_len_loop(ex, 0)));
            if (nc > 128) {
                xae_raise("Match error: or-pattern expansion exceeds 128 branches")
            } else {
                xae_smv_dist_ors(append(ex, tail(todo)), done, nc)
            }
        }
    }
}

/// Mirrors one arm's lowering (xa-mac-match-clause-one): an arm whose `or` subpatterns bind variables is distributed
/// into disjuncts lowered last-first, any other pattern is lowered as is.
pub fn xae_smv_arm_chk(pat: Val, allow_adt: Val, tbl: Val) -> Val {
    xae_t18_chk_no_dflt_in_or(pat, None);
    if al_truthy(&(xae_smv_has_or_vars(vec![pat], allow_adt, tbl))) {
        xae_smv_pt_chk_list(reverse(xae_smv_dist_ors(vec![pat], None, 0)), allow_adt, tbl)
    } else {
        xae_smv_pt_chk(pat, allow_adt, tbl)
    }
}

/// Lowers the split arms in the compiler's order (xa-mac-match-scls-loop folds them from the last one).
pub fn xae_smv_arms_chk(rscls: Val, allow_adt: Val, tbl: Val) -> Val {
    if rscls.is_none() {
        true
    } else {
        xae_smv_arm_chk(al_at(head(rscls), 0), allow_adt, tbl);
        xae_smv_arms_chk(tail(rscls), allow_adt, tbl)
    }
}

/// Rewrites top-level `t`/`else` arm patterns of an ADT match to `_` (xa-mac-adt-norm-scls).
pub fn xae_smv_norm_adt(scls: Val, acc: Val) -> Val {
    if scls.is_none() {
        reverse(acc)
    } else {
        let sc = head(scls);
        let pat = al_at(sc, 0);
        let low = (if symbolp(pat) { string_downcase(pat.to_string()) } else { "" });
        xae_smv_norm_adt(tail(scls), cons(
            vec![
                (if ((low == "t") || (low == "else")) { sym("_") } else { pat }),
                al_at(sc, 1),
                al_at(sc, 2),
                al_at(sc, 3)
            ],
            acc
        ))
    }
}

/// Mirrors xa-mac-scrut-targs: the declared type arguments of a scrutinee naming a typed, never-rebound parameter
/// whose (alias-pass) type is the matched ADT, else nil (type-parameter fields then stay open domains).
pub fn xae_smv_scrut_targs(scrut: Val, tname: String, mtp: Val) -> Val {
    if (symbolp(scrut) && (!scrut.is_none()) && (!mtp.is_none())) {
        let rt = mtp.get(string_downcase(scrut.to_string()));
        if (pairp(rt) &&
            symbolp(head(rt)) &&
            (!head(rt).is_none()) &&
            (string_downcase(head(rt).to_string()) == tname)) {
            tail(rt)
        } else {
            None
        }
    } else {
        None
    }
}

/// Checks the subpatterns of a validated ADT match arm (variant heads are already validated against the ADT, not structs).
pub fn xae_smv_adt_pat_chk(pat: Val, tbl: Val) -> Val {
    if (!pairp(pat)) {
        true
    } else if (!symbolp(head(pat))) {
        xae_raise("match: invalid pattern")
    } else if (string_downcase(head(pat).to_string()) == "or") {
        xae_smv_adt_pat_chk_list(tail(pat), tbl)
    } else {
        xae_smv_pt_chk_list(tail(pat), true, tbl)
    }
}

/// Applies xae-smv-adt-pat-chk to every disjunct of a top-level ADT `or` pattern.
pub fn xae_smv_adt_pat_chk_list(pats: Val, tbl: Val) -> Val {
    if pairp(pats) {
        xae_smv_adt_pat_chk(head(pats), tbl);
        xae_smv_adt_pat_chk_list(tail(pats), tbl)
    } else {
        true
    }
}

/// Lowers a single ADT match arm: distributes variable-binding `or` subpatterns then checks each variant's field subpatterns.
pub fn xae_smv_adt_arm_chk(pat: Val, tbl: Val) -> Val {
    if al_truthy(&(xae_smv_has_or_vars(vec![pat], true, tbl))) {
        xae_smv_adt_pat_chk_list(reverse(xae_smv_dist_ors(vec![pat], None, 0)), tbl)
    } else {
        xae_smv_adt_pat_chk(pat, tbl)
    }
}

/// Lowers the validated arms of an ADT match in the compiler's last-first order without letting same-name structs shadow variants.
pub fn xae_smv_adt_arms_chk(rscls: Val, tbl: Val) -> Val {
    if rscls.is_none() {
        true
    } else {
        xae_smv_adt_arm_chk(al_at(head(rscls), 0), tbl);
        xae_smv_adt_arms_chk(tail(rscls), tbl)
    }
}

/// Mirrors the checks of xa-mac-expand-match for one `match` (ctx #(table fn-tparams scoped-typed-params)): clause
/// shapes, binder rules, ADT arm validation and exhaustiveness (when no unguarded wildcard arm), then pattern lowering.
pub fn xae_smv_match(scrut: Val, cls: Val, ctx: Val) -> Val {
    let tbl = map_put(al_at(ctx, 0), " fntps", al_at(ctx, 1));
    let scls0 = xae_smv_split_all(cls, None);
    let is_typed = xae_t18_smv_typed_match_p(scls0, tbl);
    let drec = (if al_truthy(&(is_typed)) { None } else { xae_smv_detect(cls, tbl) });
    let allow_adt = (if (!drec.is_none()) { true } else { xae_smv_any_adt(cls, tbl) });
    let _d = xae_smv_check_dups(scls0, allow_adt, tbl);
    if drec.is_none() {
        xae_smv_arms_chk(reverse(scls0), allow_adt, tbl)
    } else {
        let tname = al_at(drec, 0);
        let scls = xae_smv_norm_adt(scls0, None);
        let vr = xae_smv_adt_validate(scls, tname, tbl, HashMap::new(), None, None);
        let _e = if al_truthy(&(al_at(vr, 1))) {
            true
        } else {
            xae_smv_check_exhaust(al_at(drec, 1), al_at(vr, 0), tname, scls, xae_smv_scrut_targs(scrut, tname, al_at(ctx, 2)), drec, tbl, al_at(ctx, 1))
        };
        xae_smv_adt_arms_chk(reverse(scls), tbl)
    }
}

/// Mirrors xa-mac-parse-recv-raw: #(clauses has-after after-spec) of a recv-match (clauses #(pat hasg guard body),
/// after-spec (timeout-expr . body)), raising its syntax errors.
pub fn xae_smv_parse_recv(cls: Val, seen_after: Val, pcls: Val, after: Val) -> Val {
    if cls.is_none() {
        if (pcls.is_none() && (!al_truthy(&(seen_after)))) {
            xae_raise("recv-match: expected at least one clause")
        } else {
            vec![reverse(pcls), seen_after, after]
        }
    } else if (!pairp(cls)) {
        xae_raise("Malformed recv-match: improper argument list")
    } else if ((!pairp(head(cls))) || (!al_truthy(&(xae_proper_list_p(head(cls)))))) {
        xae_raise("recv-match: invalid clause")
    } else if al_truthy(&(seen_after)) {
        xae_raise("recv-match: :after clause must be last")
    } else {
        let cl = head(cls);
        let c0 = head(cl);
        let crest = tail(cl);
        if (symbolp(c0) && (string_downcase(c0.to_string()) == ":after")) {
            xae_raise("recv-match: :after clause must be ((:after timeout-ms) body...)")
        } else if (pairp(c0) && symbolp(head(c0)) && (string_downcase(head(c0).to_string()) == ":after")) {
            if ((!pairp(tail(c0))) || (!tail(tail(c0)).is_none())) {
                xae_raise("recv-match: :after expects 1 timeout expression")
            } else {
                xae_smv_parse_recv(tail(cls), true, pcls, cons(head(tail(c0)), crest))
            }
        } else if (pairp(crest) && symbolp(head(crest)) && (string_downcase(head(crest).to_string()) == ":when")) {
            if pairp(tail(crest)) {
                xae_smv_parse_recv(tail(cls), None, cons(vec![xae_norm_top_pat(c0, None), true, head(tail(crest)), tail(tail(crest))], pcls), after)
            } else {
                xae_raise("recv-match: :when expects guard expression")
            }
        } else {
            xae_smv_parse_recv(tail(cls), None, cons(vec![xae_norm_top_pat(c0, None), None, true, crest], pcls), after)
        }
    }
}

/// Mirrors xa-mac-adt-detect-recv: the ADT named by the first recv-match clause whose top-level pattern is a variant.
pub fn xae_smv_detect_recv(pcls: Val, tbl: Val) -> Val {
    if pcls.is_none() {
        None
    } else {
        let hit = xae_smv_detect_pat(vec![al_at(head(pcls), 0)], tbl);
        if hit.is_none() {
            xae_smv_detect_recv(tail(pcls), tbl)
        } else {
            hit
        }
    }
}

/// Mirrors xa-mac-has-any-adt-recv: checks whether any parsed recv-match clause mentions an ADT variant at any depth.
pub fn xae_smv_any_adt_recv(pcls: Val, tbl: Val) -> Val {
    if pcls.is_none() {
        None
    } else if al_truthy(&(xae_smv_any_adt_pat(vec![al_at(head(pcls), 0)], tbl))) {
        true
    } else {
        xae_smv_any_adt_recv(tail(pcls), tbl)
    }
}

/// Mirrors the per-clause checks of xa-mac-expand-recv-match from the last clause: binder rules, then pattern lowering
/// (unmatched messages stay queued, so there is no exhaustiveness check).
pub fn xae_smv_recv_loop(rcls: Val, allow_adt: Val, tbl: Val) -> Val {
    if rcls.is_none() {
        true
    } else {
        let pat = al_at(head(rcls), 0);
        let _d = xae_smv_dup_loop(vec![pat], HashMap::new(), None, allow_adt, tbl, 1, 0, 0);
        let _o = xae_smv_check_or_vars(pat, allow_adt, tbl);
        let _p = xae_smv_arm_chk(pat, allow_adt, tbl);
        xae_smv_recv_loop(tail(rcls), allow_adt, tbl)
    }
}

/// Mirrors the shape check of xa-mac-rw-bnd-type-in: a typed let binder `(name T)` needs a symbol name and one type.
pub fn xae_smv_chk_bnd(b: Val) -> Val {
    if (pairp(b) && pairp(head(b))) {
        let lhs = head(b);
        if ((!symbolp(head(lhs))) || (!pairp(tail(lhs))) || (!tail(tail(lhs)).is_none())) {
            xae_raise("Invalid typed binding in let/let*")
        } else {
            true
        }
    } else {
        true
    }
}

/// Walks one expression in the compiler macro pass's order: every match/recv-match is validated after its scrutinee,
/// guards and bodies, typed let binders before their initializers; quoted data and quasiquote templates are skipped.
pub fn xae_smv_walk(e: Val, ctx: Val) -> Val {
    if (!pairp(e)) {
        true
    } else {
        let args = tail(e);
        if (!symbolp(head(e))) {
            xae_smv_walk_list(e, ctx)
        } else {
            let hn = string_downcase(head(e).to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                true
            } else if (hn == "pack-dyn") {
                if (pairp(args) && pairp(tail(args))) {
                    xae_smv_walk(head(tail(args)), ctx)
                } else {
                    true
                }
            } else if ((hn == "let") || (hn == "let*")) {
                if pairp(args) {
                    xae_smv_walk_bnds(head(args), ctx);
                    xae_smv_walk_list(tail(args), ctx)
                } else {
                    true
                }
            } else if (hn == "par-let") {
                if pairp(args) {
                    xae_smv_chk_bnds(head(args));
                    xae_smv_walk_bnd_inits(head(args), ctx);
                    xae_smv_walk_list(tail(args), ctx)
                } else {
                    true
                }
            } else if (hn == "quasiquote") {
                if pairp(args) {
                    xae_smv_walk_qq(head(args), 0, ctx)
                } else {
                    true
                }
            } else if (hn == "cond") {
                xae_smv_walk_cond(args, ctx)
            } else if (hn == "lambda") {
                xae_smv_walk_list(xae_smv_lambda_body(args), ctx)
            } else if ((hn == "mv-let") || (hn == "bind") || (hn == "__xa_setq")) {
                if pairp(args) {
                    xae_smv_walk_list(tail(args), ctx)
                } else {
                    true
                }
            } else if (hn == "case") {
                if pairp(args) {
                    xae_smv_walk(head(args), ctx);
                    xae_smv_walk_bodies(tail(args), ctx)
                } else {
                    true
                }
            } else if (hn == "match") {
                if pairp(args) {
                    xae_smv_walk(head(args), ctx);
                    xae_t18_walk_cls_dflts(
                        tail(args),
                        (|x| {
                            xae_smv_walk(x, ctx)
                        })
                    );
                    xae_smv_walk_bodies(tail(args), ctx);
                    xae_smv_match(head(args), tail(args), ctx)
                } else {
                    true
                }
            } else if (hn == "recv-match") {
                let pr = xae_smv_parse_recv(args, None, None, None);
                let rtbl = map_put(al_at(ctx, 0), " fntps", al_at(ctx, 1));
                xae_t18_walk_cls_dflts(
                    args,
                    (|x| {
                        xae_smv_walk(x, ctx)
                    })
                );
                xae_smv_walk_recv_bodies(al_at(pr, 0), ctx);
                xae_smv_walk_list(al_at(pr, 2), ctx);
                xae_smv_recv_loop(reverse(al_at(pr, 0)), if (!((xae_smv_detect_recv(al_at(pr, 0), rtbl)).is_none())) {
                    true
                } else {
                    xae_smv_any_adt_recv(al_at(pr, 0), rtbl)
                }, rtbl)
            } else if ((hn == "if-some") || (hn == "when-some")) {
                xae_t18_smv_walk_some(hn, args, ctx)
            } else if ((hn == "if-match") || (hn == "when-match")) {
                xae_t18_smv_walk_ifmatch(hn, args, ctx)
            } else {
                xae_smv_walk_list(args, ctx)
            }
        }
    }
}

/// Walks every element of a list as an expression.
pub fn xae_smv_walk_list(xs: Val, ctx: Val) -> Val {
    if pairp(xs) {
        xae_smv_walk(head(xs), ctx);
        xae_smv_walk_list(tail(xs), ctx)
    } else {
        true
    }
}

/// Walks `cond` clauses, each clause's test and body being expressions (xa-mac-rw-cond).
pub fn xae_smv_walk_cond(cls: Val, ctx: Val) -> Val {
    if pairp(cls) {
        if pairp(head(cls)) {
            xae_smv_walk_list(head(cls), ctx);
        } else {
            xae_smv_walk(head(cls), ctx);
        }
        xae_smv_walk_cond(tail(cls), ctx)
    } else {
        true
    }
}

/// Walks the bodies of case/match clauses (guards included), leaving keys and patterns alone (xa-mac-rw-clauses).
pub fn xae_smv_walk_bodies(cls: Val, ctx: Val) -> Val {
    if pairp(cls) {
        if pairp(head(cls)) {
            xae_smv_walk_list(tail(head(cls)), ctx);
        } else {
            true;
        }
        xae_smv_walk_bodies(tail(cls), ctx)
    } else {
        true
    }
}

/// Walks the guards and bodies of parsed recv-match clauses.
pub fn xae_smv_walk_recv_bodies(pcls: Val, ctx: Val) -> Val {
    if pcls.is_none() {
        true
    } else {
        xae_smv_walk(al_at(head(pcls), 2), ctx);
        xae_smv_walk_list(al_at(head(pcls), 3), ctx);
        xae_smv_walk_recv_bodies(tail(pcls), ctx)
    }
}

/// Mirrors xa-mac-rw-let: checks each typed binder, then walks its initializer, binding by binding.
pub fn xae_smv_walk_bnds(bnds: Val, ctx: Val) -> Val {
    if pairp(bnds) {
        xae_smv_chk_bnd(head(bnds));
        if (pairp(head(bnds)) && pairp(tail(head(bnds)))) {
            xae_smv_walk(head(tail(head(bnds))), ctx);
        } else {
            true;
        }
        xae_smv_walk_bnds(tail(bnds), ctx)
    } else {
        true
    }
}

/// Checks every typed binder of a binding list (par-let validates all of them before its initializers).
pub fn xae_smv_chk_bnds(bnds: Val) -> Val {
    if pairp(bnds) {
        xae_smv_chk_bnd(head(bnds));
        xae_smv_chk_bnds(tail(bnds))
    } else {
        true
    }
}

/// Walks the initializers of a binding list.
pub fn xae_smv_walk_bnd_inits(bnds: Val, ctx: Val) -> Val {
    if pairp(bnds) {
        if (pairp(head(bnds)) && pairp(tail(head(bnds)))) {
            xae_smv_walk(head(tail(head(bnds))), ctx);
        } else {
            true;
        }
        xae_smv_walk_bnd_inits(tail(bnds), ctx)
    } else {
        true
    }
}

/// Walks elements of a quasiquoted vector literal `#(...)` to validate depth-0 unquote holes.
pub fn xae_smv_walk_qq_vec(v: Val, i: i64, n: i64, depth: i64, ctx: Val) -> Val {
    if (i >= n) {
        true
    } else {
        xae_smv_walk_qq(al_at(v, i), depth, ctx);
        xae_smv_walk_qq_vec(v, al_wrap((i + 1)), n, depth, ctx)
    }
}

/// Walks the depth-0 unquote holes of a quasiquote template (lists and vector literals; the template itself is data).
pub fn xae_smv_walk_qq(e: Val, depth: i64, ctx: Val) -> Val {
    if vecp(e) {
        xae_smv_walk_qq_vec(e, 0, e.len(), depth, ctx)
    } else if (!pairp(e)) {
        true
    } else if (symbolp(head(e)) &&
        pairp(tail(e)) &&
        tail(tail(e)).is_none() &&
        ((string_downcase(head(e).to_string()) == "unquote") ||
            (string_downcase(head(e).to_string()) == "unquote-splicing"))) {
        if (depth == 0) {
            xae_smv_walk(head(tail(e)), ctx)
        } else {
            xae_smv_walk_qq(head(tail(e)), al_wrap((depth - 1)), ctx)
        }
    } else if (symbolp(head(e)) &&
        pairp(tail(e)) &&
        tail(tail(e)).is_none() &&
        (string_downcase(head(e).to_string()) == "quasiquote")) {
        xae_smv_walk_qq(head(tail(e)), al_wrap((depth + 1)), ctx)
    } else {
        xae_smv_walk_qq(head(e), depth, ctx);
        xae_smv_walk_qq(tail(e), depth, ctx)
    }
}

/// The body of a `lambda` after its parameter list and optional `-> T` (xa-parse-lambda-hdr).
pub fn xae_smv_lambda_body(args: Val) -> Val {
    if pairp(args) {
        let rest = tail(args);
        if (pairp(rest) &&
            symbolp(head(rest)) &&
            (head(rest).to_string() == "->") &&
            pairp(tail(rest)) &&
            pairp(tail(tail(rest)))) {
            tail(tail(rest))
        } else {
            rest
        }
    } else {
        None
    }
}

/// Mirrors xa-mac-body-binders: every name a definition body may rebind (let/lambda/bind binders, nested definition
/// names and parameters, setq/defvar targets, and every symbol of a match/recv-match pattern).
pub fn xae_smv_binders(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if (!pairp(head(stk))) {
        xae_smv_binders(tail(stk), acc)
    } else {
        let e = head(stk);
        let args = tail(e);
        let hn = if (symbolp(head(e)) && (!head(e).is_none())) {
            string_downcase(head(e).to_string())
        } else {
            ""
        };
        if ((hn == "quote") || (hn == "__xa_vec_lit")) {
            xae_smv_binders(tail(stk), acc)
        } else {
            xae_smv_binders(xae_smv_push_any(e, tail(stk)), (if (!pairp(args)) { acc } else { (if ((hn == "let") || (hn == "let*") || (hn == "par-let")) { xae_smv_bnd_names(head(args), acc) } else { (if ((hn == "lambda") || (hn == "mv-let") || (hn == "bind")) { xae_smv_param_names(head(args), acc) } else { (if ((hn == "def") ||
                (hn == "defun") ||
                (hn == "def-") ||
                (hn == "defun-local") ||
                (hn == "defmacro")) { xae_smv_param_names((if pairp(tail(args)) { head(tail(args)) } else { None }), xae_smv_param_names(vec![head(args)], acc)) } else { (if ((hn == "setq") || (hn == "defvar")) { xae_smv_param_names(vec![head(args)], acc) } else { (if (hn == "match") { xae_smv_cls_pat_syms(tail(args), acc) } else { (if (hn == "recv-match") { xae_smv_cls_pat_syms(args, acc) } else { (if ((hn == "if-some") || (hn == "when-some")) { xae_t18_smv_some_binders(args, acc) } else { (if ((hn == "if-match") || (hn == "when-match")) { xae_smv_pat_syms(vec![head(args)], acc) } else { acc }) }) }) }) }) }) }) }) }))
        }
    }
}

/// Pushes every element of a list, an improper tail included, onto a worklist (xa-mod-push-any).
pub fn xae_smv_push_any(xs: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else if pairp(xs) {
        xae_smv_push_any(tail(xs), cons(head(xs), stk))
    } else {
        cons(xs, stk)
    }
}

/// Adds the names a parameter list binds (bare symbols, `(name T ...)` entries, a dotted rest name) to a set.
pub fn xae_smv_param_names(ps: Val, acc: Val) -> Val {
    if pairp(ps) {
        let p = head(ps);
        xae_smv_param_names(tail(ps), (if (symbolp(p) && (!p.is_none())) { map_put(acc, string_downcase(p.to_string()), true) } else { (if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) { map_put(acc, string_downcase(head(p).to_string()), true) } else { acc }) }))
    } else if (symbolp(ps) && (!ps.is_none())) {
        map_put(acc, string_downcase(ps.to_string()), true)
    } else {
        acc
    }
}

/// Adds the binder names of a let/let*/par-let binding list (plain or typed binders) to a set.
pub fn xae_smv_bnd_names(bnds: Val, acc: Val) -> Val {
    if pairp(bnds) {
        let b = head(bnds);
        let v = (if symbolp(b) { b } else { (if pairp(b) { (if pairp(head(b)) { head(head(b)) } else { head(b) }) } else { None }) });
        xae_smv_bnd_names(tail(bnds), if (symbolp(v) && (!v.is_none())) {
            map_put(acc, string_downcase(v.to_string()), true)
        } else {
            acc
        })
    } else {
        acc
    }
}

/// Adds every symbol of the patterns of match/recv-match clauses to a set (any of them may be a binder).
pub fn xae_smv_cls_pat_syms(cls: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        acc
    } else if pairp(head(cls)) {
        xae_smv_cls_pat_syms(tail(cls), xae_smv_pat_syms(vec![head(head(cls))], acc))
    } else {
        xae_smv_cls_pat_syms(tail(cls), acc)
    }
}

/// Adds every binder symbol of a pattern tree to a set (skipping types in `(: p T)` and keys/defaults in `(record ...)`).
pub fn xae_smv_pat_syms(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if pairp(head(stk)) {
        let p = head(stk);
        if al_truthy(&(xae_t18_ty_pat_p(p))) {
            xae_smv_pat_syms((if pairp(tail(p)) { cons(head(tail(p)), tail(stk)) } else { tail(stk) }), acc)
        } else if al_truthy(&(xae_t18_rec_pat_p(p))) {
            let it = xae_t18_rec_extract_items(tail(p), None, None);
            xae_smv_pat_syms(xae_rev_onto(tail(it), tail(stk)), xae_t18_add_binders_set(head(it), acc))
        } else {
            xae_smv_pat_syms(cons(head(p), cons(tail(p), tail(stk))), acc)
        }
    } else if (symbolp(head(stk)) && (!head(stk).is_none())) {
        xae_smv_pat_syms(tail(stk), map_put(acc, string_downcase(head(stk).to_string()), true))
    } else {
        xae_smv_pat_syms(tail(stk), acc)
    }
}

/// Mirrors xa-mac-typed-params: name -> alias-pass type of each `(name T ...)` parameter whose name is not in `rebound`.
pub fn xae_smv_typed_params(params: Val, rebound: Val, acc: Val, sub: Val, tbl: Val) -> Val {
    if pairp(params) {
        let p = head(params);
        xae_smv_typed_params(tail(params), rebound, if (pairp(p) &&
                symbolp(head(p)) &&
                (!head(p).is_none()) &&
                pairp(tail(p)) &&
                (!rebound.contains_key(string_downcase(head(p).to_string())))) {
            map_put(acc, string_downcase(head(p).to_string()), xae_smv_expand_type(head(tail(p)), sub, tbl))
        } else {
            acc
        }, sub, tbl)
    } else {
        acc
    }
}

/// Mirrors xa-mac-def-scope-stbl: the typed parameters a definition body never rebinds (nil when none is typed, so
/// untyped definitions skip the binder scan); `sub` shadows aliases with the definition's own type parameters.
pub fn xae_smv_scope(params: Val, body: Val, sub: Val, tbl: Val) -> Val {
    let typed = xae_smv_typed_params(params, HashMap::new(), HashMap::new(), sub, tbl);
    if (typed.len() == 0) {
        None
    } else {
        let rebound = xae_smv_binders(body, HashMap::new());
        if (rebound.len() == 0) {
            typed
        } else {
            xae_smv_typed_params(params, rebound, HashMap::new(), sub, tbl)
        }
    }
}

/// Walks a top-level definition like xa-mac-expand-top-counted: parameter refinement predicates and a return
/// refinement under the definition's type parameters, then the body with its never-rebound typed parameters.
pub fn xae_smv_def(f: Val, tbl: Val) -> Val {
    if (pairp(tail(f)) && pairp(tail(tail(f))) && al_truthy(&(xae_proper_list_p(f)))) {
        let hinfo = (if pairp(head(tail(f))) { xae_parse_fn_hdr(head(tail(f))) } else { None });
        let fntps = (if hinfo.is_none() { HashMap::new() } else { al_at(hinfo, 2) });
        let params = nth(2, f);
        let after = tail(tail(tail(f)));
        let has_ret = (
            pairp(after) &&
            (
                symbolp(head(after)) &&
                ((head(after).to_string() == "->") && (pairp(tail(after)) && pairp(tail(tail(after)))))
            )
        );
        let after1 = (if al_truthy(&(has_ret)) { tail(tail(after)) } else { after });
        let body = if (pairp(after1) && pairp(tail(after1)) && al_truthy(&(xae_mac_cap_spec_p(head(after1))))) {
            tail(after1)
        } else {
            after1
        };
        let pctx = vec![tbl, fntps, None];
        let _p = xae_smv_walk_param_preds(params, pctx);
        let _r = if (al_truthy(&(has_ret)) && al_truthy(&(xae_mac_ret_refinement_p(head(tail(after)))))) {
            xae_smv_walk(head(tail(head(tail(after)))), pctx)
        } else {
            true
        };
        xae_smv_walk_list(body, vec![
            tbl,
            fntps,
            xae_smv_scope(params, body, xae_smv_id_sub((if hinfo.is_none() { None } else { al_at(hinfo, 1) }), HashMap::new()), tbl)
        ])
    } else {
        xae_smv_walk_list(tail(f), vec![tbl, HashMap::new(), None])
    }
}

/// Walks the refinement predicate of every `(name T pred ...)` parameter (xa-mac-rw-param-preds).
pub fn xae_smv_walk_param_preds(ps: Val, ctx: Val) -> Val {
    if pairp(ps) {
        if (pairp(head(ps)) && pairp(tail(head(ps))) && pairp(tail(tail(head(ps))))) {
            xae_smv_walk(nth(2, head(ps)), ctx);
        } else {
            true;
        }
        xae_smv_walk_param_preds(tail(ps), ctx)
    } else {
        true
    }
}

/// Validates one top-level form as xa-mac-expand-top-counted dispatches it (declarations hold no code to check).
pub fn xae_smv_top_form(f: Val, tbl: Val) -> Val {
    let hn = (if (pairp(f) && symbolp(head(f))) { head(f).to_string() } else { "" });
    if ((hn == "defstruct") ||
        (hn == "struct") ||
        (hn == "data") ||
        (hn == "export") ||
        (hn == "type") ||
        (hn == "extern-c") ||
        (hn == "export-c") ||
        (hn == "trait") ||
        (hn == "impl") ||
        (hn == "defmacro") ||
        (hn == "__xa_mod_priv_meta") ||
        (hn == "__xa_type_meta")) {
        true
    } else if (hn == "__xa_mod_top") {
        if (pairp(tail(f)) && pairp(tail(tail(f)))) {
            xae_smv_walk(nth(2, f), vec![tbl, HashMap::new(), None])
        } else {
            true
        }
    } else if ((hn == "defun") || (hn == "defun-local") || (hn == "def") || (hn == "def-")) {
        xae_smv_def(f, tbl)
    } else {
        xae_smv_walk(f, vec![tbl, HashMap::new(), None])
    }
}

/// Validates every top-level form in order.
pub fn xae_smv_top(forms: Val, tbl: Val) -> Val {
    if pairp(forms) {
        xae_smv_top_form(head(forms), tbl);
        xae_smv_top(tail(forms), tbl)
    } else {
        true
    }
}

/// Entry point of the static macro-pass validation: builds the struct/ADT table from the expanded program and checks
/// every top-level form before anything is evaluated.
pub fn xae_smv_program(forms: Val, smap: Val) -> Val {
    xae_smv_top(forms, xae_smv_table(forms, smap))
}

/// A closed CLI program can only obtain a raw wrapper by constructing one, by receiving a wire value,
/// or by evaluating dynamically supplied code. Scan expanded code and its first-class builtin references;
/// any internal builtin alias is conservatively treated as a possible ingress.
// local
fn xae_plain_map_program_p(stk: Vec<Val>) -> bool {
    if stk.is_none() {
        true
    } else {
        let x = head(stk);
        let rest = tail(stk);
        if pairp(x) {
            xae_plain_map_program_p(cons(head(x), cons(tail(x), rest)))
        } else if vecp(x) {
            xae_plain_map_program_p(xae_push_vec_work(x, al_wrap((x.len() - 1)), rest))
        } else if symbolp(x) {
            let __xar_case_k = x;
            if __xar_case_k == sym("struct") || __xar_case_k == sym("defstruct") || __xar_case_k == sym("recv") || __xar_case_k == sym("recv-timeout") || __xar_case_k == sym("recv-match") || __xar_case_k == sym("xa-jit-call") {
                None
            } else {
                let name = x.to_string();
                if (!((name.len() >= 2) && (al_at(name, 0) == 95) && (al_at(name, 1) == 95))) {
                    xae_plain_map_program_p(rest)
                } else {
                    None
                }
            }
        } else {
            xae_plain_map_program_p(rest)
        }
    }
}

/// Strips an internal `(__xa_mod_top mod form)` ownership wrapper when present, returning the inner form.
pub fn xae_unwrap_mod_top(f: Val) -> Val {
    if (pairp(f) &&
        symbolp(head(f)) &&
        (string_downcase(head(f).to_string()) == "__xa_mod_top") &&
        pairp(tail(f)) &&
        pairp(tail(tail(f))) &&
        tail(tail(tail(f))).is_none()) {
        nth(2, f)
    } else {
        f
    }
}

/// Tests whether a program declares any trait or impl at its top level (or inside a `__xa_mod_top` wrapper).
pub fn xae_has_trait_p(forms: Val) -> bool {
    if (!pairp(forms)) {
        None
    } else if al_truthy(&({
        let h = xae_top_head(xae_unwrap_mod_top(head(forms)));
        ((h == "trait") || (h == "impl"))
    })) {
        true
    } else {
        xae_has_trait_p(tail(forms))
    }
}

/// Lowercase head name of a top-level form, or "" when it is not a symbol-headed list.
pub fn xae_top_head(f: Val) -> String {
    if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) {
        string_downcase(head(f).to_string())
    } else {
        ""
    }
}

/// Partitions top-level forms into type declarations, traits, and everything else, each kept in source order.
pub fn xae_trait_order_loop(forms: Val, decls: Val, traits: Val, rest: Val) -> Val {
    if (!pairp(forms)) {
        append(reverse(decls), append(xae_trait_topo(reverse(traits)), reverse(rest)))
    } else {
        let f = head(forms);
        let h = xae_top_head(f);
        if ((h == "struct") || (h == "defstruct") || (h == "data") || (h == "type")) {
            xae_trait_order_loop(tail(forms), cons(f, decls), traits, rest)
        } else if (h == "trait") {
            xae_trait_order_loop(tail(forms), decls, cons(f, traits), rest)
        } else {
            xae_trait_order_loop(tail(forms), decls, traits, cons(f, rest))
        }
    }
}

/// Lowercase name a top-level trait form declares, or "" when its header is malformed (eval reports that).
pub fn xae_trait_form_name(f: Val) -> String {
    let hdr = (if pairp(tail(f)) { head(tail(f)) } else { None });
    if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none())) {
        string_downcase(head(hdr).to_string())
    } else {
        ""
    }
}

/// Lowercase direct supertrait names of a top-level trait form, read loosely (xae-eval-trait validates the clause).
pub fn xae_trait_form_supers(f: Val) -> Val {
    let body = (if pairp(tail(f)) { tail(tail(f)) } else { None });
    if (pairp(body) && al_truthy(&(xae_super_kw_p(head(body)))) && pairp(tail(body))) {
        xae_trait_entry_names(xae_super_spec_entries(head(tail(body))), None)
    } else {
        None
    }
}

/// Lowercase head names of well-shaped `(Name a)` supertrait entries.
pub fn xae_trait_entry_names(es: Val, acc: Val) -> Val {
    if (!pairp(es)) {
        reverse(acc)
    } else {
        xae_trait_entry_names(tail(es), if (pairp(head(es)) && symbolp(head(head(es))) && (!head(head(es)).is_none())) {
            cons(string_downcase(head(head(es)).to_string()), acc)
        } else {
            acc
        })
    }
}

/// Maps each trait name to its first declaring form.
pub fn xae_trait_name_map(fs: Val, acc: Val) -> Val {
    if (!pairp(fs)) {
        acc
    } else {
        let nm = xae_trait_form_name(head(fs));
        xae_trait_name_map(tail(fs), (if ((nm == "") || acc.contains_key(nm)) { acc } else { map_put(acc, nm, head(fs)) }))
    }
}

/// Renders the supertrait cycle that closes on `nm` from the active visit path (most recent first).
pub fn xae_trait_cycle_str(path: Val, nm: String, acc: String) -> String {
    if (!pairp(path)) {
        acc
    } else if (head(path) == nm) {
        concat(nm, " -> ", acc)
    } else {
        xae_trait_cycle_str(tail(path), nm, concat(head(path), " -> ", acc))
    }
}

/// Depth-first visit of one trait name: its supertraits are emitted first, and meeting a name already on the visit
/// path is the cycle error. Returns (values done emitted-reversed).
pub fn xae_trait_topo_visit(nm: String, nmap: Val, path: Val, done: Val, acc: Val) -> Val {
    if done.contains_key(nm) {
        (done, acc)
    } else if al_truthy(&(xae_eff_member_p(nm, path))) {
        xae_raise(concat("Trait error: supertrait cycle: ", xae_trait_cycle_str(path, nm, nm)))
    } else if (!nmap.contains_key(nm)) {
        (done, acc)
    } else {
        let f = nmap.get(nm);
        let (d2, a2) = xae_trait_topo_supers(xae_trait_form_supers(f), nmap, cons(nm, path), done, acc);
        (map_put(d2, nm, true), cons(f, a2))
    }
}

/// Visits every supertrait of one trait in declaration order.
pub fn xae_trait_topo_supers(sups: Val, nmap: Val, path: Val, done: Val, acc: Val) -> Val {
    if (!pairp(sups)) {
        (done, acc)
    } else {
        let (d2, a2) = xae_trait_topo_visit(head(sups), nmap, path, done, acc);
        xae_trait_topo_supers(tail(sups), nmap, path, d2, a2)
    }
}

/// Walks the trait forms in source order; a malformed or duplicate declaration is kept in place for eval to reject.
pub fn xae_trait_topo_loop(fs: Val, nmap: Val, done: Val, acc: Val) -> Val {
    if (!pairp(fs)) {
        reverse(acc)
    } else {
        let f = head(fs);
        let nm = xae_trait_form_name(f);
        if ((nm == "") || (!(al_eq(nmap.get(nm), f)))) {
            xae_trait_topo_loop(tail(fs), nmap, done, cons(f, acc))
        } else {
            let (d2, a2) = xae_trait_topo_visit(nm, nmap, None, done, acc);
            xae_trait_topo_loop(tail(fs), nmap, d2, a2)
        }
    }
}

/// Orders trait declarations so every supertrait precedes the traits extending it (a stable topological sort that
/// keeps source order otherwise), rejecting a supertrait cycle of any length with the names on the cycle.
pub fn xae_trait_topo(fs: Val) -> Val {
    xae_trait_topo_loop(fs, xae_trait_name_map(fs, HashMap::new()), HashMap::new(), None)
}

/// Gives a trait program the compiler's whole-program view: every struct, ADT, alias and trait is declared before
/// any impl, definition or expression runs, so an impl may precede the trait or type it names, and a trait's
/// methods are checked against every struct and ADT helper. Local binders taking the reserved `__xat_` namespace
/// are refused first, as the compiler refuses them in a trait program. Programs without traits keep their order.
pub fn xae_trait_order(forms: Val) -> Val {
    if al_truthy(&(xae_has_trait_p(forms))) {
        let _lb = xae_xat_chk_locals(forms);
        xae_trait_order_loop(forms, None, None, None)
    } else {
        forms
    }
}

/// Rejects one local binder taking the reserved `__xat_` namespace with the compiler's diagnostic: in the compiled
/// program such a binder would shadow the impl helper or specialization calls Pass B writes inside its scope.
pub fn xae_xat_bind_chk(x: Val) -> bool {
    if (symbolp(x) &&
        (!x.is_none()) &&
        (string_find(string_downcase(x.to_string()), "__xat_", 0) >= 0)) {
        xae_raise(concat("Trait error: forbidden internal compiler name ", string_downcase(x.to_string()), ": the __xat_ prefix is reserved for trait lowering"))
    } else {
        true
    }
}

/// Checks a parameter or binder list: plain symbols, `(name type ...)` entries, and a dotted or bare rest symbol.
pub fn xae_xat_chk_params(ps: Val) -> bool {
    if symbolp(ps) {
        xae_xat_bind_chk(ps)
    } else if (!pairp(ps)) {
        true
    } else {
        let p = head(ps);
        let _c = (if symbolp(p) { xae_xat_bind_chk(p) } else { (if (pairp(p) && symbolp(head(p))) { xae_xat_bind_chk(head(p)) } else { true }) });
        xae_xat_chk_params(tail(ps))
    }
}

/// Checks `let`-style bindings: `name`, `(name init)` and `((name type) init)`.
pub fn xae_xat_chk_bnds(bs: Val) -> bool {
    if (!pairp(bs)) {
        true
    } else {
        let b = head(bs);
        let _c = (if symbolp(b) { xae_xat_bind_chk(b) } else { (if (pairp(b) && symbolp(head(b))) { xae_xat_bind_chk(head(b)) } else { (if (pairp(b) && pairp(head(b)) && symbolp(head(head(b)))) { xae_xat_bind_chk(head(head(b))) } else { true }) }) });
        xae_xat_chk_bnds(tail(bs))
    }
}

/// Checks every symbol a `match` pattern binds (quoted literals excepted).
pub fn xae_xat_chk_pat(stk: Val) -> bool {
    if (!pairp(stk)) {
        true
    } else {
        let p = head(stk);
        if symbolp(p) {
            xae_xat_bind_chk(p);
            xae_xat_chk_pat(tail(stk))
        } else if (pairp(p) &&
            al_truthy(&({
                let ph = xae_top_head(p);
                ((ph == "quote") || (ph == "quasiquote"))
            }))) {
            xae_xat_chk_pat(tail(stk))
        } else if pairp(p) {
            xae_xat_chk_pat(cons(head(p), cons(tail(p), tail(stk))))
        } else {
            xae_xat_chk_pat(tail(stk))
        }
    }
}

/// Checks the pattern of every clause of a `match` / `recv-match`.
pub fn xae_xat_chk_clauses(cls: Val) -> bool {
    if (!pairp(cls)) {
        true
    } else {
        let _p = (if pairp(head(cls)) { xae_xat_chk_pat(vec![head(head(cls))]) } else { true });
        xae_xat_chk_clauses(tail(cls))
    }
}

/// Pushes the initializer expressions of `let`-style bindings onto a worklist.
pub fn xae_xat_bnd_inits(bs: Val, stk: Val) -> Val {
    if (!pairp(bs)) {
        stk
    } else if (pairp(head(bs)) && pairp(tail(head(bs)))) {
        xae_xat_bnd_inits(tail(bs), append(tail(head(bs)), stk))
    } else {
        xae_xat_bnd_inits(tail(bs), stk)
    }
}

/// Pushes the refinement predicates of `(x T pred)` parameters onto a worklist.
pub fn xae_xat_push_param_preds(ps: Val, stk: Val) -> Val {
    if (!pairp(ps)) {
        stk
    } else if (pairp(head(ps)) && pairp(tail(head(ps))) && pairp(tail(tail(head(ps))))) {
        xae_xat_push_param_preds(tail(ps), append(tail(tail(head(ps))), stk))
    } else {
        xae_xat_push_param_preds(tail(ps), stk)
    }
}

/// Checks the binders of every `match` / `recv-match` clause pattern and pushes each clause's guard and body
/// expressions onto a worklist.
pub fn xae_xat_cls_exprs(cls: Val, stk: Val) -> Val {
    if (!pairp(cls)) {
        stk
    } else if pairp(head(cls)) {
        let _p = xae_xat_chk_pat(vec![head(head(cls))]);
        xae_xat_cls_exprs(tail(cls), append(tail(head(cls)), stk))
    } else {
        xae_xat_cls_exprs(tail(cls), stk)
    }
}

/// Walks a trait program (a worklist of forms) structurally, checking the binders of every `let`, `let*`,
/// `par-let`, `lambda`, `bind`, `mv-let`, definition parameter and `match` / `recv-match` pattern, and walking
/// initializers, refinements, guards and bodies as expressions; quoted data is skipped. Mirrors the binders the
/// compiler's Pass B checks.
pub fn xae_xat_chk_locals(stk: Val) -> bool {
    if (!pairp(stk)) {
        true
    } else {
        let f = head(stk);
        let rem = tail(stk);
        if (!pairp(f)) {
            xae_xat_chk_locals(rem)
        } else {
            let h = xae_top_head(f);
            let args = (if al_truthy(&(xae_proper_list_p(f))) { tail(f) } else { None });
            if ((h == "quote") || (h == "quasiquote")) {
                xae_xat_chk_locals(rem)
            } else if ((h == "let") || (h == "let*") || (h == "par-let")) {
                let _b = (if pairp(args) { xae_xat_chk_bnds(head(args)) } else { true });
                xae_xat_chk_locals((if pairp(args) { xae_xat_bnd_inits(head(args), append(tail(args), rem)) } else { rem }))
            } else if ((h == "lambda") || (h == "bind") || (h == "mv-let")) {
                let _b = (if pairp(args) { xae_xat_chk_params(head(args)) } else { true });
                xae_xat_chk_locals((if pairp(args) { xae_xat_push_param_preds(head(args), append(tail(args), rem)) } else { rem }))
            } else if ((h == "def") || (h == "def-") || (h == "defun") || (h == "defun-local")) {
                if (pairp(args) && pairp(tail(args))) {
                    let _b = xae_xat_chk_params(head(tail(args)));
                    xae_xat_chk_locals(xae_xat_push_param_preds(head(tail(args)), append(tail(tail(args)), rem)))
                } else {
                    xae_xat_chk_locals(rem)
                }
            } else if (h == "match") {
                xae_xat_chk_locals((if pairp(args) { cons(head(args), xae_xat_cls_exprs(tail(args), rem)) } else { rem }))
            } else if (h == "recv-match") {
                xae_xat_chk_locals(xae_xat_cls_exprs(args, rem))
            } else {
                xae_xat_chk_locals(append((if al_truthy(&(xae_proper_list_p(f))) { f } else { None }), rem))
            }
        }
    }
}

/// Lowercase names of the top-level `defmacro` forms of a program (unwrapping `__xa_mod_top`).
pub fn xae_trait_macro_names(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f = xae_unwrap_mod_top(head(forms));
        if ((xae_top_head(f) == "defmacro") &&
            pairp(tail(f)) &&
            symbolp(head(tail(f))) &&
            (!head(tail(f)).is_none())) {
            xae_trait_macro_names(tail(forms), map_put(acc, string_downcase(head(tail(f)).to_string()), true))
        } else {
            xae_trait_macro_names(tail(forms), acc)
        }
    }
}

/// First method of one trait body (signatures and default methods, a `:super` clause skipped) named like a macro,
/// as `(method . trait)`, or nil.
pub fn xae_trait_macro_hit_ms(ms0: Val, tlow: String, mset: Val) -> Val {
    xae_trait_macro_hit_l(xae_trait_body_items(ms0), tlow, mset)
}

/// Spine walk of xae-trait-macro-hit-ms over the method items.
pub fn xae_trait_macro_hit_l(ms: Val, tlow: String, mset: Val) -> Val {
    let h = (if pairp(ms) { xae_trait_item_head(head(ms)) } else { None });
    if (!pairp(ms)) {
        None
    } else if (symbolp(h) && (!h.is_none()) && mset.contains_key(string_downcase(h.to_string()))) {
        cons(string_downcase(h.to_string()), tlow)
    } else {
        xae_trait_macro_hit_l(tail(ms), tlow, mset)
    }
}

/// Rejects a trait method named like a user macro before the macros expand, with the compiler's diagnostic: the
/// macro would silently rewrite every call of the method into its expansion.
pub fn xae_trait_chk_macros(forms: Val, mset: Val) -> bool {
    if (!pairp(forms)) {
        true
    } else {
        let f = xae_unwrap_mod_top(head(forms));
        if ((xae_top_head(f) == "trait") &&
            pairp(tail(f)) &&
            pairp(head(tail(f))) &&
            symbolp(head(head(tail(f))))) {
            let hit = xae_trait_macro_hit_ms(tail(tail(f)), string_downcase(head(head(tail(f))).to_string()), mset);
            if hit.is_none() {
                xae_trait_chk_macros(tail(forms), mset)
            } else {
                xae_raise(concat("Trait error: method ", head(hit), " of trait ", tail(hit), " collides with the definition of ", head(hit), " in this unit"))
            }
        } else {
            xae_trait_chk_macros(tail(forms), mset)
        }
    }
}

/// Rejects any top-level `trait` whose method name is bound by an unqualified top-level `(import ...)` in `unqual`.
pub fn xae_trait_chk_unqual_imports(forms: Val, unqual: Val) -> bool {
    if ((!pairp(forms)) || (unqual.len() == 0)) {
        true
    } else {
        let f = xae_unwrap_mod_top(head(forms));
        if ((xae_top_head(f) == "trait") &&
            pairp(tail(f)) &&
            pairp(head(tail(f))) &&
            symbolp(head(head(tail(f))))) {
            let hit = xae_trait_macro_hit_ms(tail(tail(f)), string_downcase(head(head(tail(f))).to_string()), unqual);
            if hit.is_none() {
                xae_trait_chk_unqual_imports(tail(forms), unqual)
            } else {
                let qn = tail(unqual.get(head(hit)));
                xae_raise(concat("Trait error: method ", head(hit), " of trait ", tail(hit), " collides with imported ", qn, " in this unit"))
            }
        } else {
            xae_trait_chk_unqual_imports(tail(forms), unqual)
        }
    }
}

/// Every lowercase symbol of a work list of forms (vectors included), as a set (the compiler's `xa-mpm-sym-set-loop`).
pub fn xae_sym_set_loop(stk: Vec<Val>, acc: XaeStrSet) -> XaeStrSet {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            xae_sym_set_loop(rem, (if x.is_none() { acc } else { map_put(acc, string_downcase(x.to_string()), true) }))
        } else if pairp(x) {
            xae_sym_set_loop(cons(head(x), cons(tail(x), rem)), acc)
        } else if vecp(x) {
            xae_sym_set_loop(xae_push_vec_work(x, al_wrap((x.len() - 1)), rem), acc)
        } else {
            xae_sym_set_loop(rem, acc)
        }
    }
}

/// Full program pipeline: normalize f64 lits, prevalidate, expand modules & macros, enforce privacy, prescan types, run the
/// compiler's static macro-pass checks (match/recv-match/typed binders, dead code included), and eval.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_program(forms0: Val, genv: Val) -> Val {
    let forms0a = xae_t18c_erase_forms(xae_norm_f64_lits(forms0), None);
    let _pgdm = xae_mac_chk_progn_defmacro(xae_mac_tag_forms(forms0a, None, None));
    let _nxam = (if al_truthy(&(xae_has_defmacro_p(forms0a))) { xae_mac_chk_no_xam(forms0a) } else { true });
    let hasmac = xae_has_defmacro_p(forms0a);
    let _pv0 = (if al_truthy(&(hasmac)) { xae_pvi_forms(forms0a) } else { xae_prevalidate(forms0a) });
    let forms = xae_t21a_desugar_forms(forms0a);
    let hasm = xae_mod_has_forms_p(forms);
    let mres = if al_truthy(&(hasm)) {
        xae_expand_modules_with_privs_u(forms)
    } else {
        vec![forms, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new()]
    };
    let expanded0 = al_at(mres, 0);
    let privmap = al_at(mres, 1);
    let unqual = al_at(mres, 2);
    let authcounts = al_at(mres, 3);
    let _pchk0 = if (al_truthy(&(hasm)) || (privmap.len() > 0)) {
        xae_mod_chk_all_privs_pre(expanded0, privmap)
    } else {
        true
    };
    let _tic = if ((unqual.len() > 0) && al_truthy(&(xae_has_trait_p(expanded0)))) {
        xae_trait_chk_unqual_imports(expanded0, unqual)
    } else {
        true
    };
    let scope = if (al_truthy(&(hasm)) && ((al_at(mres, 4)).len() > 0)) {
        xae_mod_scope_binds_all(forms, al_at(mres, 4), HashMap::new())
    } else {
        HashMap::new()
    };
    let _msc = if al_truthy(&(xae_has_trait_p(forms))) {
        xae_mod_chk_scope_binds(forms, scope)
    } else {
        true
    };
    let _tmac = if (al_truthy(&(hasmac)) && al_truthy(&(xae_has_trait_p(expanded0)))) {
        xae_trait_chk_macros(expanded0, xae_trait_macro_names(expanded0, HashMap::new()))
    } else {
        true
    };
    let (expanded1, authcounts2) = if al_truthy(&(xae_has_defmacro_p(expanded0))) {
    {
        let (wout, wac) = xae_mac_run_waves_acc(
        expanded0,
        (xae_mac_max_mg(vec![expanded0], 0) + 1),
        0,
        HashMap::new(),
        unqual,
        privmap,
        hasm,
        authcounts
    );
        (xae_norm_f64_lits(wout), wac)
    }
} else {
    (expanded0, authcounts)
};
    let _mscw = (if (scope.len() > 0) { xae_mod_chk_scope_binds(expanded1, scope) } else { true });
    let stripped = if (al_truthy(&(hasm)) || (privmap.len() > 0)) {
        xae_mh_strip_loop(expanded1, None)
    } else {
        expanded1
    };
    let _gcol = if (al_truthy(&(hasm)) || (privmap.len() > 0)) {
        xae_mod_chk_gen_collisions(stripped, HashMap::new())
    } else {
        true
    };
    let _tpd = xae_chk_top_progn_decls(stripped, xae_top_def_names(stripped, HashMap::new()));
    let expanded_pre = if (al_truthy(&(hasm)) || (privmap.len() > 0)) {
        xae_mod_enforce_privs_loop(stripped, privmap, true, authcounts2, None)
    } else {
        expanded1
    };
    let _pv1 = (if al_truthy(&(hasmac)) { xae_prevalidate(expanded_pre) } else { true });
    let expanded = (if al_truthy(&(hasmac)) { xae_t21a_desugar_forms(expanded_pre) } else { expanded_pre });
    let smap1 = xae_t15_prescan_assocs(expanded, xae_prescan_type_decls_loop(expanded, xae_genv_structs(genv)));
    let _smv = xae_smv_program(expanded, smap1);
    let _tchk = xae_validate_top_types(expanded, smap1);
    let _t21h = xae_t21a_chk_helper_redefs(expanded, smap1);
    let _t12 = xae_t12_static_program(expanded, smap1, privmap);
    let expanded_t15 = xae_t15_static_and_rewrite(expanded, smap1);
    let smap1d = xae_xat_prescan_defs(expanded_t15, smap1);
    let ntr = xae_t21n_rewrite(expanded_t15, smap1);
    let g1 = xae_genv_with_structs(
        genv,
        if (al_at(ntr, 1)).is_none() {
            smap1d
        } else {
            map_put(smap1d, sym("__t21n_dflt"), al_at(ntr, 1))
        }
    );
    let eval_forms = if al_truthy(&(xae_genv_ctr(genv))) {
        xae_t12e_wr_program(al_at(ntr, 0), smap1)
    } else {
        al_at(ntr, 0)
    };
    let g2 = if al_eq(al_at(genv, 17), sym("check-maps")) {
        map_put(g1, 17, sym("plain-maps"))
    } else {
        g1
    };
    let (v, ng) = xae_eval_forms_loop(xae_trait_order(eval_forms), g2, None);
    let smap2 = xae_genv_structs(ng);
    xae_impl_chk_pending(reverse(al_map_get_or(smap2, sym("__xat_pending_sup"), None)), smap2);
    xae_t15_chk_pending(reverse(al_map_get_or(smap2, sym("__xat_t15_pending"), None)), smap2);
    if ((!smap2.get(sym("__xat_any_gen")).is_none()) || (!smap2.get(sym("__xat_any_trait")).is_none())) {
        xae_xat_audit_program(expanded_t15, smap2);
    } else {
        true;
    }
    xae_t18b_audit_program(expanded_t15, smap2);
    (v, ng)
}

/// Builtin handler for xa-jit-call evaluating forms in a fresh isolated env and invoking only a newly defined user closure.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_b_xa_jit_call(args: Val, genv: Val) -> Val {
    xae_arity3(args, "xa-jit-call");
    let forms = head(args);
    let fn_name = xae_expect_str(head(tail(args)), "xa-jit-call");
    let call_args = nth(2, args);
    xae_check_proper_list(forms, "xa-jit-call");
    xae_check_proper_list(call_args, "xa-jit-call");
    let jit_env0 = xae_genv_with_nest_try(
        xae_genv_with_try_depth(xae_make_env(), xae_genv_try_depth(genv)),
        xae_genv_nest_try(genv)
    );
    let fn_sym = string_to_symbol(fn_name);
    let bm0 = xae_genv_bindings(jit_env0);
    let pre_val = al_map_get_or(bm0, fn_sym, xae_ok_sentinel);
    let (_res, jit_env1) = xae_eval_program(forms, jit_env0);
    let bm1 = xae_genv_bindings(jit_env1);
    if (!bm1.contains_key(fn_sym)) {
        xae_raise(concat("Unknown user function in xa-jit-call: ", fn_name))
    } else {
        let fn_ = bm1.get(fn_sym);
        if (al_eq(fn_, pre_val) ||
            (!al_truthy(&(functionp(fn_)))) ||
            (!(al_eq(al_at(fn_(), 0), sym("xae-clo")) || al_eq(al_at(fn_(), 0), sym("xae-raw-ctor"))))) {
            xae_raise(concat("Unknown user function in xa-jit-call: ", fn_name))
        } else {
            let (cres, _jit_env2) = xae_apply_tail(fn_, call_args, jit_env1);
            xae_single(cres)
        }
    }
}

/// Builtin handler for sys-exec delegating stdin and argv validation to the host runtime so every error message
/// (Expected string, Expected pair, NUL byte, argv over 1048576 entries or 16 MiB) is byte-identical to the compiled
/// backends, which check stdin first; it also walks a long argv once instead of twice.
// !caps: !exec
pub fn xae_b_sys_exec(args: Val, genv: Val) -> Val {
    xae_arity2(args, "sys-exec");
    sys_exec(head(args), head(tail(args)))
}

/// Builtin handler for proc-spawn delegating argv validation to the host runtime so every error message (Expected pair,
/// Expected string, NUL byte, argv over 1048576 entries or 16 MiB) is byte-identical to the compiled backends.
// !caps: !exec
pub fn xae_b_proc_spawn(args: Val, genv: Val) -> Val {
    proc_spawn(xae_arity1(args, "proc-spawn"))
}

/// Builtin handler for proc-write delegating to the host runtime, which validates the handle before the data argument
/// exactly like the compiled backends (binary-safe string write, or nil to close the child's stdin).
// !caps: !exec
pub fn xae_b_proc_write(args: Val, genv: Val) -> Val {
    xae_arity2(args, "proc-write");
    proc_write(head(args), head(tail(args)))
}

/// Builtin handler for proc-read-line reading one dynamic newline-delimited line from child stdout.
// !caps: !exec
pub fn xae_b_proc_read_line(args: Val, genv: Val) -> Val {
    let h = xae_arity1(args, "proc-read-line");
    proc_read_line(h)
}

/// Builtin handler for proc-wait closing stdin, draining stdout to EOF, reaping the child, and returning normalized exit status.
// !caps: !exec
pub fn xae_b_proc_wait(args: Val, genv: Val) -> Val {
    let h = xae_arity1(args, "proc-wait");
    proc_wait(h)
}

/// Sequentially evaluates pmap over a proper list under the non-tail task barrier, preserving compiled error parity.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_pmap_loop(fn_: Val, xs: Val, genv: Val, acc: Val) -> Val {
    if xs.is_none() {
        (reverse(acc), genv)
    } else if pairp(xs) {
        let (v, ng) = xae_apply_task_nt(fn_, vec![head(xs)], genv);
        xae_pmap_loop(fn_, tail(xs), ng, cons(v, acc))
    } else {
        xae_raise("Expected pair")
    }
}

/// Builtin handler for pmap: rejects a non-callable (or future) function, then, like compiled code, raises "Expected pair"
/// for anything but a proper list before any element runs.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_b_pmap(args: Val, genv: Val) -> Val {
    xae_arity2(args, "pmap");
    let fn_ = head(args);
    let xs = head(tail(args));
    if ((!al_truthy(&(functionp(fn_)))) || al_truthy(&(xae_futurep(fn_)))) {
        xae_raise("Not callable")
    } else if (xae_proper_list_len_loop(xs, 0) < 0) {
        xae_raise("Expected pair")
    } else {
        xae_pmap_loop(fn_, xs, genv, None)
    }
}

/// Builtin handler for force evaluating a future thunk under the task barrier and memoizing the result by future id.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_b_force(args: Val, genv: Val) -> Val {
    let f = xae_arity1(args, "force");
    if al_truthy(&(xae_futurep(f))) {
        let desc = f();
        let thunk = al_at(desc, 1);
        let fid = al_vec_get_or(desc, 2, -1);
        let fc = xae_genv_fcache(genv);
        let cmap = tail(fc);
        if ((fid >= 0) && cmap.contains_key(fid)) {
            (cmap.get(fid), genv)
        } else {
            let (v, ng) = xae_apply_task(thunk, None, genv);
            let sv = xae_single(v);
            let fc2 = xae_genv_fcache(ng);
            let ng2 = if (fid >= 0) {
                xae_genv_with_fcache(ng, cons(head(fc2), map_put(tail(fc2), fid, sv)))
            } else {
                ng
            };
            (sv, ng2)
        }
    } else {
        xae_raise(concat("force expects future, got ", xae_format_sexp(f)))
    }
}

/// Maps a callable across vector elements under the task barrier, returning a new immutable vector. Each element call
/// is non-tail (`xae-apply-task-nt`, like `pmap`): a typed callee's `-> T` checks its own element result, never the
/// enclosing definition's pending typed tail return (that is the result vector).
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_pmap_vec_loop(fn_: Val, v: Val, i: Val, n: Val, genv: Val, acc: Val) -> Val {
    if (i >= n) {
        (apply(vec, reverse(acc)), genv)
    } else {
        let (val, ng) = xae_apply_task_nt(fn_, vec![al_at(v, i)], genv);
        xae_pmap_vec_loop(fn_, v, al_wrap((i + 1)), n, ng, cons(val, acc))
    }
}

/// Builtin handler for pmap-vec validating callable and boxed-vector arguments (rejecting raw structs for AOT parity) before task-isolated mapping.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_b_pmap_vec(args: Val, genv: Val) -> Val {
    xae_arity2(args, "pmap-vec");
    let fn_ = head(args);
    let v = head(tail(args));
    if ((!al_truthy(&(functionp(fn_)))) || al_truthy(&(xae_futurep(fn_)))) {
        xae_raise("Not callable")
    } else if (!al_truthy(&(xae_plain_vec_p(v)))) {
        xae_raise("Runtime type error")
    } else {
        xae_pmap_vec_loop(fn_, v, 0, v.len(), genv, None)
    }
}

/// Evaluates one pfold element by applying fn then combine under the task barrier, both non-tail so a typed callee's
/// `-> T` checks its own result rather than joining the caller's pending typed tail return.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_pfold_step(fn_: Val, combine: Val, el: Val, acc: Val, genv: Val) -> Val {
    let (mapped, ng1) = xae_apply_task_nt(fn_, vec![el], genv);
    let (nacc, ng2) = xae_apply_task_nt(combine, vec![acc, mapped], ng1);
    (nacc, ng2)
}

/// Folds a proper list left-to-right with xae-pfold-step under the task barrier.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_pfold_list_loop(fn_: Val, combine: Val, xs: Val, acc: Val, genv: Val) -> Val {
    if xs.is_none() {
        (acc, genv)
    } else if pairp(xs) {
        let (nacc, ng) = xae_pfold_step(fn_, combine, head(xs), acc, genv);
        xae_pfold_list_loop(fn_, combine, tail(xs), nacc, ng)
    } else {
        xae_raise("pfold expects proper list")
    }
}

/// Reads element i from a generic or packed typed vector (vec, i64, f64, f32, i32, u8) for pfold.
pub fn xae_pfold_elem(coll: Val, kind: Val, i: Val) -> Val {
    let __xar_case_k = kind;
    if __xar_case_k == sym("vec") {
        al_at(coll, i)
    } else if __xar_case_k == sym("i64") {
        al_vec_ref(coll, i)
    } else if __xar_case_k == sym("f64") {
        al_vec_ref(coll, i)
    } else if __xar_case_k == sym("f32") {
        al_vec_ref(coll, i)
    } else if __xar_case_k == sym("i32") {
        al_vec_ref(coll, i)
    } else {
        al_vec_ref(coll, i)
    }
}

/// Folds a contiguous chunk [i, n) of an indexed collection using xae-pfold-step.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_pfold_idx_loop(fn_: Val, combine: Val, coll: Val, kind: Val, i: Val, n: Val, acc: Val, genv: Val) -> Val {
    if (i >= n) {
        (acc, genv)
    } else {
        let (nacc, ng) = xae_pfold_step(fn_, combine, xae_pfold_elem(coll, kind, i), acc, genv);
        xae_pfold_idx_loop(fn_, combine, coll, kind, al_wrap((i + 1)), n, nacc, ng)
    }
}

/// Computes the chunk count floor(n/32) clamped to [1, 4096], matching the compiled runtime's pfold reduction tree.
pub fn xae_pfold_k(n: Val) -> Val {
    let k = al_div(n, 32);
    if (k < 1) {
        1
    } else if (k > 4096) {
        4096
    } else {
        k
    }
}

/// Reduces chunks independently from init and merges chunk totals with combine to mirror compiled pfold associativity.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_pfold_chunks(fn_: Val, combine: Val, init: Val, coll: Val, kind: Val, n: Val, k: Val, j: Val, lo: Val, total: Val, genv: Val) -> Val {
    if (j >= k) {
        (total, genv)
    } else {
        let hi = al_div(((j + 1) * n), k);
        let (r, g1) = xae_pfold_idx_loop(fn_, combine, coll, kind, lo, hi, init, genv);
        if (j == 0) {
            xae_pfold_chunks(fn_, combine, init, coll, kind, n, k, (j + 1), hi, r, g1)
        } else {
            let (nt, g2) = xae_apply_task_nt(combine, vec![total, xae_single(r)], g1);
            xae_pfold_chunks(fn_, combine, init, coll, kind, n, k, (j + 1), hi, nt, g2)
        }
    }
}

/// Dispatches chunked pfold reduction over an indexed collection, returning init directly when empty.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_pfold_run(fn_: Val, combine: Val, init: Val, coll: Val, kind: Val, n: Val, genv: Val) -> Val {
    if (n <= 0) {
        (init, genv)
    } else {
        xae_pfold_chunks(fn_, combine, init, coll, kind, n, xae_pfold_k(n), 0, 0, None, genv)
    }
}

/// Builtin handler for pfold validating callables and dispatching across vec, packed vectors, and proper lists; as in
/// compiled code an improper list raises "Expected pair" and any other collection "Runtime type error".
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_b_pfold(args: Val, genv: Val) -> Val {
    xae_arity4(args, "pfold");
    let fn_ = head(args);
    let combine = head(tail(args));
    let init = nth(2, args);
    let coll = nth(3, args);
    if ((!al_truthy(&(functionp(fn_)))) || al_truthy(&(xae_futurep(fn_)))) {
        xae_raise("Not callable")
    } else if ((!al_truthy(&(functionp(combine)))) || al_truthy(&(xae_futurep(combine)))) {
        xae_raise("Not callable")
    } else if al_truthy(&(xae_raw_struct_p(coll))) {
        xae_raise("Runtime type error")
    } else if al_truthy(&(xae_vecp(coll))) {
        xae_pfold_run(fn_, combine, init, coll, sym("vec"), coll.len(), genv)
    } else if i64_vecp(coll) {
        xae_pfold_run(fn_, combine, init, coll, sym("i64"), coll.len(), genv)
    } else if f32_vecp(coll) {
        xae_pfold_run(fn_, combine, init, coll, sym("f32"), coll.len(), genv)
    } else if i32_vecp(coll) {
        xae_pfold_run(fn_, combine, init, coll, sym("i32"), coll.len(), genv)
    } else if u8_vecp(coll) {
        xae_pfold_run(fn_, combine, init, coll, sym("u8"), coll.len(), genv)
    } else if f64_vecp(coll) {
        xae_pfold_run(fn_, combine, init, coll, sym("f64"), coll.len(), genv)
    } else if (coll.is_none() || pairp(coll)) {
        if (xae_proper_list_len_loop(coll, 0) < 0) {
            xae_raise("Expected pair")
        } else {
            xae_pfold_run(fn_, combine, init, apply(vec, coll), sym("vec"), coll.len(), genv)
        }
    } else {
        xae_raise("Runtime type error")
    }
}

/// Scan only after native-style fixnum checks (scanner positions are clamped, not bounds-checked).
pub fn xae_b_byte_scan(args: Val, name: Val, op: Val) -> Val {
    xae_arity2(args, name);
    let s = xae_expect_str(head(args), name);
    let i = head(tail(args));
    if (numberp(i) && al_truthy(&(xae_fix61p(i)))) {
        op(s, i)
    } else {
        xae_raise("Index out of bounds")
    }
}

/// Dispatch the ASCII-whitespace scanner with native offset errors.
pub fn xae_b_bytes_skip_ws(args: Val, genv: Val) -> Val {
    xae_b_byte_scan(args, "bytes-skip-ws", bytes_skip_ws)
}

/// Dispatch the atom-delimiter scanner with native offset errors.
pub fn xae_b_bytes_scan_atom(args: Val, genv: Val) -> Val {
    xae_b_byte_scan(args, "bytes-scan-atom", bytes_scan_atom)
}

/// Check both fixnum arguments before searching; a valid fixnum needle is masked to a byte.
pub fn xae_b_bytes_find_byte(args: Val, genv: Val) -> Val {
    xae_arity3(args, "bytes-find-byte");
    let s = xae_expect_str(head(args), "bytes-find-byte");
    let i = head(tail(args));
    let b = nth(2, args);
    if (numberp(i) && al_truthy(&(xae_fix61p(i))) && numberp(b) && al_truthy(&(xae_fix61p(b)))) {
        bytes_find_byte(s, i, b)
    } else {
        xae_raise("Index out of bounds")
    }
}

/// Native checks in native order (a string, then a fixnum start; a negative start scans from 0), then the reference
/// scan below rather than the native kernel, so alien-eval parity independently checks the SIMD paths.
pub fn xae_b_bytes_find_html_special(args: Val, genv: Val) -> Val {
    xae_arity2(args, "bytes-find-html-special");
    let s = xae_expect_str(head(args), "bytes-find-html-special");
    let i = head(tail(args));
    if (numberp(i) && al_truthy(&(xae_fix61p(i)))) {
        xae_html_special_at(s, (if (i < 0) { 0 } else { i }), s.len())
    } else {
        xae_raise("Index out of bounds")
    }
}

/// Reference HTML special scan: the first index >= i of `"` (34), `&` (38), `'` (39), `<` (60) or `>` (62), else -1.
pub fn xae_html_special_at(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        -1
    } else {
        let b = al_at(s, i);
        if ((b == 34) || (b == 38) || (b == 39) || (b == 60) || (b == 62)) {
            i
        } else {
            xae_html_special_at(s, al_wrap((i + 1)), n)
        }
    }
}

/// Mirror the runtime's checked start offset and end-of-string sentinel.
pub fn xae_b_bytes_find_non_ascii(args: Val, genv: Val) -> Val {
    xae_arity2(args, "bytes-find-non-ascii");
    let s = xae_expect_str(head(args), "bytes-find-non-ascii");
    let i = xae_expect_cidx(head(tail(args)), "bytes-find-non-ascii");
    if ((i < 0) || (i > s.len())) {
        xae_raise("Index out of bounds")
    } else {
        bytes_find_non_ascii(s, i)
    }
}

/// Dispatch bounded scans after checking offsets with native fixnum semantics.
pub fn xae_b_bounded_scan(args: Val, name: Val, mode: Val) -> Val {
    if al_eq(mode, sym("find")) {
        xae_arity4(args, name);
    } else {
        xae_arity3(args, name);
    }
    let b = (if al_eq(mode, sym("find")) { xae_expect_cidx(nth(3, args), name) } else { 0 });
    let s = xae_expect_str(head(args), name);
    let i = xae_expect_cidx(head(tail(args)), name);
    let end = xae_expect_cidx(nth(2, args), name);
    if al_eq(mode, sym("find")) {
        bytes_find_byte_in(s, i, end, b)
    } else if al_eq(mode, sym("special")) {
        bytes_find_json_special(s, i, end)
    } else {
        bytes_skip_json_ws(s, i, end)
    }
}

/// Builtin handler for slice: fixnum start/end (else out of bounds), then a string/slice source, then 0 <= start <= end <= len,
/// in compiled code's order.
pub fn xae_b_slice(args: Val, genv: Val) -> Val {
    xae_arity3(args, "slice");
    let src = head(args);
    let st = xae_expect_cidx(head(tail(args)), "slice");
    let en = xae_expect_cidx(nth(2, args), "slice");
    let n = (if stringp(src) { src.len() } else { (if al_truthy(&(slicep(src))) { src.len() } else { xae_raise("Expected string") }) });
    if ((st < 0) || (st > en) || (en > n)) {
        xae_raise("Index out of bounds")
    } else {
        (&src[st..en] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Builtin handler for slice-eq comparing byte contents of any combination of strings and slices.
pub fn xae_b_slice_eq(args: Val, genv: Val) -> Val {
    xae_arity2(args, "slice-eq");
    let a = head(args);
    let b = head(tail(args));
    if ((stringp(a) || al_truthy(&(slicep(a)))) && (stringp(b) || al_truthy(&(slicep(b))))) {
        slice_eq(a, b)
    } else {
        xae_raise("Expected string")
    }
}

/// Checks that every map-from-pairs element is a cons pair ("Expected pair"); like compiled code, a non-list tail ends the walk.
pub fn xae_check_alist(xs: Val) -> Val {
    if (!pairp(xs)) {
        true
    } else if pairp(head(xs)) {
        xae_check_alist(tail(xs))
    } else {
        xae_raise("Expected pair")
    }
}

/// Inserts key-value pairs from a validated alist into acc with raw-struct and NaN key equivalence (stopping on any non-pair tail).
pub fn xae_map_from_pairs_loop(ps: Val, acc: Val, plain: bool) -> Val {
    if (!pairp(ps)) {
        acc
    } else {
        let p = head(ps);
        xae_map_from_pairs_loop(tail(ps), xae_map_put_eq(acc, head(p), tail(p), plain), plain)
    }
}

/// Builtin handler for map-from-pairs returning an empty map for non-list inputs and validating alists otherwise.
pub fn xae_b_map_from_pairs(args: Val, genv: Val) -> Val {
    let ps = xae_arity1(args, "map-from-pairs");
    if (ps.is_none() || pairp(ps)) {
        xae_check_alist(ps);
        xae_map_from_pairs_loop(ps, HashMap::new(), xae_genv_plain_maps_p(genv))
    } else {
        HashMap::new()
    }
}

/// Merges entries of host map b over acc with raw-struct and NaN key equivalence.
pub fn xae_map_merge_loop(b: HashMap<Val, Val>, ks: Vec<Val>, acc: Val, plain: bool) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        xae_map_merge_loop(b, tail(ks), xae_map_put_eq(acc, k, b.get(k), plain), plain)
    }
}

/// Merges a list of (key . val) NaN-key entries into acc without host map get lookups.
pub fn xae_map_merge_entries(entries: Vec<Val>, acc: Val, plain: bool) -> Val {
    if entries.is_none() {
        acc
    } else {
        let e = head(entries);
        xae_map_merge_entries(tail(entries), xae_map_put_eq(acc, head(e), tail(e), plain), plain)
    }
}

/// Builtin handler for map-merge overlaying b's entries (including NaN-key entries) onto a.
pub fn xae_b_map_merge(args: Val, genv: Val) -> Val {
    xae_arity2(args, "map-merge");
    let a = xae_expect_map(head(args), "map-merge");
    let b = xae_expect_map(head(tail(args)), "map-merge");
    let bbase = (if al_truthy(&(xae_nan_map_p(b))) { xae_nan_map_base(b) } else { b });
    let plain = xae_genv_plain_maps_p(genv);
    let acc1 = xae_map_merge_loop(bbase, map_keys(bbase), a, plain);
    if al_truthy(&(xae_nan_map_p(b))) {
        xae_map_merge_entries(xae_nan_map_entries(b), acc1, plain)
    } else {
        acc1
    }
}

/// Folds host-map entries `(fn acc k v)` over keys ks, threading updated global env.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_map_fold_keys(fn_: Val, m: Val, ks: Val, acc: Val, genv: Val) -> Val {
    if ks.is_none() {
        (acc, genv)
    } else {
        let k = head(ks);
        let (nacc, ng) = xae_apply_nt(fn_, vec![acc, k, m.get(k)], genv);
        xae_map_fold_keys(fn_, m, tail(ks), xae_single(nacc), ng)
    }
}

/// Folds a list of NaN-key `(k . v)` entries `(fn acc k v)`, threading updated global env.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_map_fold_entries(fn_: Val, entries: Val, acc: Val, genv: Val) -> Val {
    if entries.is_none() {
        (acc, genv)
    } else {
        let e = head(entries);
        let (nacc, ng) = xae_apply_nt(fn_, vec![acc, head(e), tail(e)], genv);
        xae_map_fold_entries(fn_, tail(entries), xae_single(nacc), ng)
    }
}

/// Builtin handler for unordered `(map-fold fn init m)` validating callable fn and map m, including NaN-key entries.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_b_map_fold(args: Val, genv: Val) -> Val {
    xae_arity3(args, "map-fold");
    let fn_ = head(args);
    let init = head(tail(args));
    let m = nth(2, args);
    if ((!al_truthy(&(functionp(fn_)))) || al_truthy(&(xae_futurep(fn_)))) {
        xae_raise("Not callable")
    } else {
        let mv = xae_expect_map(m, "map-fold");
        let mbase = (if al_truthy(&(xae_nan_map_p(mv))) { xae_nan_map_base(mv) } else { mv });
        let (acc1, g1) = xae_map_fold_keys(fn_, mbase, map_keys(mbase), init, genv);
        if al_truthy(&(xae_nan_map_p(mv))) {
            xae_map_fold_entries(fn_, xae_nan_map_entries(mv), acc1, g1)
        } else {
            (acc1, g1)
        }
    }
}

/// Validates a proper list of f64 or integer values for f64-vec-from-list.
pub fn xae_check_f64num_list(xs: Val, who: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        xae_expect_f64num(head(xs), who);
        xae_check_f64num_list(tail(xs), who)
    } else {
        xae_raise("Expected pair")
    }
}

/// Validates that a builtin argument is a packed f64-vec.
pub fn xae_expect_f64vec(v: Val, name: Val) -> Val {
    if f64_vecp(v) {
        v
    } else {
        xae_raise(concat("f64-vec operation expects an f64-vec, got ", xae_type_name(v)))
    }
}

/// Builtin handler for f64-vec-from-list checking numeric list elements before constructing a packed f64-vec.
pub fn xae_b_f64_vec_from_list(args: Val, genv: Val) -> Val {
    let xs = xae_arity1(args, "f64-vec-from-list");
    xae_check_f64num_list(xs, "f64-vec-from-list");
    xs.clone()
}

/// Builtin handler for f64-vec-axpy verifying scalar f64 and matching vector lengths before computing a*x + y.
pub fn xae_b_f64_vec_axpy(args: Val, genv: Val) -> Val {
    xae_arity3(args, "f64-vec-axpy");
    let a = xae_expect_f64(head(args), "f64-vec-axpy");
    let x = xae_expect_f64vec(head(tail(args)), "f64-vec-axpy");
    let y = xae_expect_f64vec(head(tail(tail(args))), "f64-vec-axpy");
    if (!(x.len() == y.len())) {
        xae_raise("Index out of bounds")
    } else {
        f64_vec_axpy(a, x, y)
    }
}

/// Validates that a builtin argument is a packed i64-vec.
pub fn xae_expect_i64vec(v: Val, name: Val) -> Val {
    if i64_vecp(v) {
        v
    } else {
        xae_raise(concat("i64-vec operation expects an i64-vec, got ", xae_type_name(v)))
    }
}

/// Checks a packed i64 lane before calling the native builtin, preserving its integer error.
pub fn xae_expect_i64_elem(v: Val) -> Val {
    if al_truthy(&(xae_fix64p(v))) {
        v
    } else {
        xae_raise("Expected integer")
    }
}

/// Validates a proper list of signed 64-bit integers for i64-vec-from-list.
pub fn xae_check_i64_list(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        xae_expect_i64_elem(head(xs));
        xae_check_i64_list(tail(xs))
    } else {
        xae_raise("Expected pair")
    }
}

/// Builtin handler for i64-vec-make enforcing size 0..33554432 and a signed 64-bit fill value.
pub fn xae_b_i64_vec_make(args: Val, genv: Val) -> Val {
    xae_arity2(args, "i64-vec-make");
    let n = xae_expect_idx(head(args), "i64-vec-make");
    if ((n < 0) || (n > 33554432)) {
        xae_raise("Vector size out of range (valid sizes are 0 to 33554432 elements)")
    } else {
        let fill = xae_expect_i64_elem(head(tail(args)));
        vec![fill; (n) as usize]
    }
}

/// Builtin handler for i64-vec-from-list checking signed 64-bit elements before constructing a packed i64-vec.
pub fn xae_b_i64_vec_from_list(args: Val, genv: Val) -> Val {
    let xs = xae_arity1(args, "i64-vec-from-list");
    xae_check_i64_list(xs);
    xs.clone()
}

/// Builtin handler for i64-vec-set supporting negative fixnum indices and signed 64-bit elements.
pub fn xae_b_i64_vec_set(args: Val, genv: Val) -> Val {
    xae_arity3(args, "i64-vec-set");
    let v = xae_expect_i64vec(head(args), "i64-vec-set");
    let idx = xae_expect_cidx(head(tail(args)), "i64-vec-set");
    let n = v.len();
    let ridx = (if (idx < 0) { (idx + n) } else { idx });
    if ((ridx < 0) || (ridx >= n)) {
        xae_raise("Index out of bounds")
    } else {
        let val = xae_expect_i64_elem(nth(2, args));
        i64_vec_set(v, ridx, val)
    }
}

/// Validates that a builtin argument is a packed f32-vec.
pub fn xae_expect_f32vec(v: Val, name: Val) -> Val {
    if f32_vecp(v) {
        v
    } else {
        xae_raise(concat("f32-vec operation expects an f32-vec, got ", xae_type_name(v)))
    }
}

/// Validates that a builtin argument is a packed i32-vec.
pub fn xae_expect_i32vec(v: Val, name: Val) -> Val {
    if i32_vecp(v) {
        v
    } else {
        xae_raise(concat("i32-vec operation expects an i32-vec, got ", xae_type_name(v)))
    }
}

/// Validates that a builtin argument is a packed u8-vec.
pub fn xae_expect_u8vec(v: Val, name: Val) -> Val {
    if u8_vecp(v) {
        v
    } else {
        xae_raise(concat("u8-vec operation expects a u8-vec, got ", xae_type_name(v)))
    }
}

/// Validates that a value is an integer within signed 32-bit range (-2^31..2^31-1).
pub fn xae_expect_i32(v: Val, name: Val) -> Val {
    let n = xae_expect_int(v, name);
    if ((n >= -2147483648) && (n <= 2147483647)) {
        n
    } else {
        xae_raise("i32 element out of range (expected -2147483648..2147483647)")
    }
}

/// Validates that a value is an integer within unsigned byte range (0..255).
pub fn xae_expect_u8(v: Val, name: Val) -> Val {
    let n = xae_expect_int(v, name);
    if ((n >= 0) && (n <= 255)) {
        n
    } else {
        xae_raise("u8 element out of range (expected 0..255)")
    }
}

/// Validates a proper list of i32 elements within the 134,217,724-element i32-vec cap.
pub fn xae_check_i32_list(xs: Val, who: Val, cnt: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        if (cnt >= 134217724) {
            xae_raise(concat(who, ": list exceeds max i32-vec length"))
        } else {
            xae_expect_i32(head(xs), who);
            xae_check_i32_list(tail(xs), who, (cnt + 1))
        }
    } else {
        xae_raise("Expected pair")
    }
}

/// Validates a proper list of u8 bytes within the 268,435,456-element u8-vec cap.
pub fn xae_check_u8_list(xs: Val, who: Val, cnt: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        if (cnt >= 268435456) {
            xae_raise(concat(who, ": list exceeds max u8-vec length"))
        } else {
            xae_expect_u8(head(xs), who);
            xae_check_u8_list(tail(xs), who, (cnt + 1))
        }
    } else {
        xae_raise("Expected pair")
    }
}

/// Validates a proper list of numeric f32 elements within the 134,217,724-element f32-vec cap.
pub fn xae_check_f32_list(xs: Val, who: Val, cnt: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        if (cnt >= 134217724) {
            xae_raise(concat(who, ": list exceeds max f32-vec length"))
        } else {
            xae_expect_f64num(head(xs), who);
            xae_check_f32_list(tail(xs), who, (cnt + 1))
        }
    } else {
        xae_raise("Expected pair")
    }
}

/// Builtin handler for f32-vec-make enforcing size 0..134217724 and numeric fill value.
pub fn xae_b_f32_vec_make(args: Val, genv: Val) -> Val {
    xae_arity2(args, "f32-vec-make");
    let n = xae_expect_idx(head(args), "f32-vec-make");
    if ((n < 0) || (n > 134217724)) {
        xae_raise("Vector size out of range (valid sizes are 0 to 134217724 elements)")
    } else {
        let fill = xae_expect_f64num(head(tail(args)), "f32-vec-make");
        vec![fill; (n) as usize]
    }
}

/// Builtin handler for f32-vec-from-list checking list length and element types before building an f32-vec.
pub fn xae_b_f32_vec_from_list(args: Val, genv: Val) -> Val {
    let xs = xae_arity1(args, "f32-vec-from-list");
    xae_check_f32_list(xs, "f32-vec-from-list", 0);
    xs.clone()
}

/// Builtin handler for i32-vec-make enforcing size 0..134217724 and signed 32-bit fill value.
pub fn xae_b_i32_vec_make(args: Val, genv: Val) -> Val {
    xae_arity2(args, "i32-vec-make");
    let n = xae_expect_idx(head(args), "i32-vec-make");
    if ((n < 0) || (n > 134217724)) {
        xae_raise("Vector size out of range (valid sizes are 0 to 134217724 elements)")
    } else {
        let fill = xae_expect_i32(head(tail(args)), "i32-vec-make");
        vec![fill; (n) as usize]
    }
}

/// Builtin handler for i32-vec-from-list checking list length and i32 element range before building an i32-vec.
pub fn xae_b_i32_vec_from_list(args: Val, genv: Val) -> Val {
    let xs = xae_arity1(args, "i32-vec-from-list");
    xae_check_i32_list(xs, "i32-vec-from-list", 0);
    xs.clone()
}

/// i32-vec-dot is exact (mathematical integer, BigInt when needed).
pub fn xae_i32_dot_loop(a: Val, b: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xae_i32_dot_loop(a, b, al_wrap((i + 1)), n, (acc + (al_vec_ref(a, i) * al_vec_ref(b, i))))
    }
}

/// Builtin handler for i32-vec-dot checking equal lengths and computing an exact arbitrary-precision dot product.
pub fn xae_b_i32_vec_dot(args: Val, genv: Val) -> Val {
    xae_arity2(args, "i32-vec-dot");
    let a = xae_expect_i32vec(head(args), "i32-vec-dot");
    let b = xae_expect_i32vec(head(tail(args)), "i32-vec-dot");
    if (!(a.len() == b.len())) {
        xae_raise("Index out of bounds")
    } else {
        xae_i32_dot_loop(a, b, 0, a.len(), 0)
    }
}

/// Builtin handler for u8-vec-make enforcing size 0..268435456 and byte fill value in 0..255.
pub fn xae_b_u8_vec_make(args: Val, genv: Val) -> Val {
    xae_arity2(args, "u8-vec-make");
    let n = xae_expect_idx(head(args), "u8-vec-make");
    if ((n < 0) || (n > 268435456)) {
        xae_raise("Vector size out of range (valid sizes are 0 to 268435456 elements)")
    } else {
        let fill = xae_expect_u8(head(tail(args)), "u8-vec-make");
        vec![fill; (n) as usize]
    }
}

/// Builtin handler for u8-vec-from-list checking list length and byte element range before building a u8-vec.
pub fn xae_b_u8_vec_from_list(args: Val, genv: Val) -> Val {
    let xs = xae_arity1(args, "u8-vec-from-list");
    xae_check_u8_list(xs, "u8-vec-from-list", 0);
    xs.clone()
}

/// Copy string bytes with the same bounds and persistent semantics as compiled code.
pub fn xae_b_u8_vec_copy_str(args: Val, genv: Val) -> Val {
    xae_arity3(args, "u8-vec-copy-str");
    let v = xae_expect_u8vec(head(args), "u8-vec-copy-str");
    let s = xae_expect_str(nth(2, args), "u8-vec-copy-str");
    let i = xae_expect_cidx(head(tail(args)), "u8-vec-copy-str");
    if ((i < 0) || (i > (v.len() - s.len()))) {
        xae_raise("Index out of bounds")
    } else {
        u8_vec_copy_str(v, i, s)
    }
}

/// Enforces an exact argument count for the wide byte-buffer builtins, returning args.
pub fn xae_arity_exact(args: Val, n: i64, name: Val) -> Val {
    let got = xae_proper_list_len_loop(args, 0);
    if (got == n) {
        args
    } else {
        xae_raise_arity("function", n, got)
    }
}

/// True when a 2D rectangle (rows rows of w bytes, row r at off + r * st) fits a len-byte vector, by the compiled
/// runtime's rule: off <= len always, and with rows > 0 and w > 0 also w <= len - off and, compared by division so
/// no product can overflow, (rows - 1) * st <= len - off - w. All arguments are non-negative fixnums.
pub fn xae_span2d_ok(vlen: i64, off: i64, st: i64, w: i64, rows: i64) -> bool {
    if (off > vlen) {
        None
    } else if ((rows == 0) || (w == 0)) {
        true
    } else if (w > (vlen - off)) {
        None
    } else if ((rows == 1) || (st == 0)) {
        true
    } else {
        ((rows - 1) <= al_wrap(al_div(((vlen - off) - w), st)))
    }
}

/// Copy a string into rows of a u8-vec with the compiled checks and error order (u8-vec, string, fixnum offset,
/// stride and row count, all non-negative, rectangle inside the vector), then the native copy.
pub fn xae_b_u8_vec_copy_str_2d(args: Val, genv: Val) -> Val {
    xae_arity_exact(args, 5, "u8-vec-copy-str-2d");
    let v = xae_expect_u8vec(head(args), "u8-vec-copy-str-2d");
    let s = xae_expect_str(nth(4, args), "u8-vec-copy-str-2d");
    let off = xae_expect_cidx(nth(1, args), "u8-vec-copy-str-2d");
    let st = xae_expect_cidx(nth(2, args), "u8-vec-copy-str-2d");
    let rows = xae_expect_cidx(nth(3, args), "u8-vec-copy-str-2d");
    if ((off < 0) ||
        (st < 0) ||
        (rows < 0) ||
        (!(al_truthy(&(xae_span2d_ok(v.len(), off, st, s.len(), rows)))))) {
        xae_raise("Index out of bounds")
    } else {
        u8_vec_copy_str_2d(v, off, st, rows, s)
    }
}

/// Blit a rectangle between u8-vecs with the compiled checks and error order (destination then source u8-vec, six
/// non-negative fixnum counts, both rectangles inside their vectors), then the native blit, which reads the source as
/// it was before the call even when it is the destination itself.
pub fn xae_b_u8_vec_blit_2d(args: Val, genv: Val) -> Val {
    xae_arity_exact(args, 8, "u8-vec-blit-2d");
    let d = xae_expect_u8vec(head(args), "u8-vec-blit-2d");
    let s = xae_expect_u8vec(nth(3, args), "u8-vec-blit-2d");
    let doff = xae_expect_cidx(nth(1, args), "u8-vec-blit-2d");
    let dst = xae_expect_cidx(nth(2, args), "u8-vec-blit-2d");
    let soff = xae_expect_cidx(nth(4, args), "u8-vec-blit-2d");
    let sst = xae_expect_cidx(nth(5, args), "u8-vec-blit-2d");
    let w = xae_expect_cidx(nth(6, args), "u8-vec-blit-2d");
    let rows = xae_expect_cidx(nth(7, args), "u8-vec-blit-2d");
    if ((doff < 0) ||
        (dst < 0) ||
        (soff < 0) ||
        (sst < 0) ||
        (w < 0) ||
        (rows < 0) ||
        (!(al_truthy(&(xae_span2d_ok(d.len(), doff, dst, w, rows))))) ||
        (!(al_truthy(&(xae_span2d_ok(s.len(), soff, sst, w, rows)))))) {
        xae_raise("Index out of bounds")
    } else {
        u8_vec_blit_2d(d, doff, dst, s, soff, sst, w, rows)
    }
}

/// Builtin handler for u8-vec-find checking target byte range and start offset in 0..len before scanning.
pub fn xae_b_u8_vec_find(args: Val, genv: Val) -> Val {
    xae_arity3(args, "u8-vec-find");
    let v = xae_expect_u8vec(head(args), "u8-vec-find");
    let b = xae_expect_u8(head(tail(args)), "u8-vec-find");
    let st = xae_expect_cidx(nth(2, args), "u8-vec-find");
    let n = v.len();
    if ((st < 0) || (st > n)) {
        xae_raise("Index out of bounds")
    } else {
        u8_vec_find(v, b, st)
    }
}

/// Builtin handler for f64 converting an integer, f64, or numeric string into an IEEE-754 f64.
pub fn xae_b_f64(args: Val, genv: Val) -> Val {
    let v = xae_arity1(args, "f64");
    if (numberp(v) || f64p(v) || stringp(v)) {
        f64(v)
    } else {
        xae_raise("Expected integer")
    }
}

/// Validates that a builtin argument is a persistent vector (pvec), raising a nonl error matching AOT.
pub fn xae_expect_pvec(v: Val, name: Val) -> Val {
    if al_truthy(&(pvecp(v))) {
        v
    } else {
        xae_raise_nonl(concat(name, ": expected pvec"))
    }
}

/// Private stdlib twin of `pvecp` (reserved by the compiler; lib/result.aln calls it so user overrides cannot hijack it).
pub fn xae_b_xa_pvec_ok_p(args: Val, genv: Val) -> Val {
    xae_b_pvecp(args, genv)
}

/// Private stdlib twin of `pvec-len` used by lib/result.aln (same checks and messages as the public builtin).
pub fn xae_b_xa_pvec_len(args: Val, genv: Val) -> Val {
    xae_b_pvec_len(args, genv)
}

/// Private stdlib twin of `pvec-ref` used by lib/result.aln (same checks and messages as the public builtin).
pub fn xae_b_xa_pvec_ref(args: Val, genv: Val) -> Val {
    xae_b_pvec_ref(args, genv)
}

/// Builds a persistent map from flat alternating key/value arguments, raising on odd argument counts.
pub fn xae_map_kv_loop(xs: Val, acc: Val, plain: bool) -> Val {
    if xs.is_none() {
        acc
    } else if tail(xs).is_none() {
        xae_raise("map expects even number of key/value arguments")
    } else {
        xae_map_kv_loop(tail(tail(xs)), xae_map_put_eq(acc, head(xs), head(tail(xs)), plain), plain)
    }
}

/// Builtin handler for variadic (map k1 v1 ...) map construction.
pub fn xae_b_map(args: Val, genv: Val) -> Val {
    xae_map_kv_loop(args, HashMap::new(), xae_genv_plain_maps_p(genv))
}

/// Builtin handler for polymorphic len across nil, strings, vecs, packed vecs, maps, slices, pvecs, and lists.
pub fn xae_b_len(args: Val, genv: Val) -> Val {
    let x = xae_arity1(args, "len");
    if x.is_none() {
        0
    } else if stringp(x) {
        x.len()
    } else if al_truthy(&(xae_mapp(x))) {
        xae_map_len_val(x)
    } else if vecp(x) {
        xae_vec_unwrap(x).len()
    } else if i64_vecp(x) {
        x.len()
    } else if f64_vecp(x) {
        x.len()
    } else if f32_vecp(x) {
        x.len()
    } else if i32_vecp(x) {
        x.len()
    } else if u8_vecp(x) {
        x.len()
    } else if al_truthy(&(slicep(x))) {
        x.len()
    } else if al_truthy(&(pvecp(x))) {
        pvec_len(x)
    } else if pairp(x) {
        x.len()
    } else {
        xae_raise(concat("len expects str, vec, map, slice, or list, got ", xae_type_name(x)))
    }
}

/// Builtin handler for polymorphic at dispatching indexed access across vecs, packed vecs, pvecs, slices, strings, and lists.
pub fn xae_b_at(args: Val, genv: Val) -> Val {
    xae_arity2(args, "at");
    let seq = head(args);
    if al_truthy(&(xae_vecp(seq))) {
        xae_b_vec_ref(args, genv)
    } else if i64_vecp(seq) {
        xae_b_i64_vec_ref(args, genv)
    } else if f64_vecp(seq) {
        xae_b_f64_vec_ref(args, genv)
    } else if f32_vecp(seq) {
        xae_b_f32_vec_ref(args, genv)
    } else if i32_vecp(seq) {
        xae_b_i32_vec_ref(args, genv)
    } else if u8_vecp(seq) {
        xae_b_u8_vec_ref(args, genv)
    } else if al_truthy(&(pvecp(seq))) {
        xae_b_pvec_ref(args, genv)
    } else if al_truthy(&(slicep(seq))) {
        xae_b_slice_ref(args, genv)
    } else if stringp(seq) {
        xae_b_char_code_at(args, genv)
    } else if (pairp(seq) || seq.is_none()) {
        let idx = xae_expect_idx(head(tail(args)), "at");
        if (idx < 0) {
            None
        } else {
            xae_nth_walk(idx, seq)
        }
    } else {
        xae_raise(concat("at expects str, list, vec, typed vec, or slice, got ", xae_type_name(seq)))
    }
}

/// Builtin handler for polymorphic put dispatching functional update across maps, vecs, packed vecs, and pvecs.
pub fn xae_b_put(args: Val, genv: Val) -> Val {
    xae_arity3(args, "put");
    let col = head(args);
    if al_truthy(&(xae_mapp(col))) {
        xae_map_put_eq(col, head(tail(args)), nth(2, args), xae_genv_plain_maps_p(genv))
    } else if vecp(col) {
        xae_b_vec_set(args, genv)
    } else if i64_vecp(col) {
        xae_b_i64_vec_set(args, genv)
    } else if f32_vecp(col) {
        xae_b_f32_vec_set(args, genv)
    } else if i32_vecp(col) {
        xae_b_i32_vec_set(args, genv)
    } else if u8_vecp(col) {
        xae_b_u8_vec_set(args, genv)
    } else if al_truthy(&(pvecp(col))) {
        xae_b_pvec_set(args, genv)
    } else if f64_vecp(col) {
        xae_b_f64_vec_set(args, genv)
    } else {
        xae_raise(concat("put expects vec, typed vec, f64-vec, or map, got ", xae_type_name(col)))
    }
}

/// Builtin handler for polymorphic str converting atoms directly and falling back to xae-format-sexp for containers.
pub fn xae_b_str(args: Val, genv: Val) -> Val {
    let x = xae_arity1(args, "str");
    if stringp(x) {
        x
    } else if x.is_none() {
        "nil"
    } else if al_eq(x, true) {
        "t"
    } else if symbolp(x) {
        x.to_string()
    } else if numberp(x) {
        x.to_string()
    } else if f64p(x) {
        x.to_string()
    } else if al_truthy(&(slicep(x))) {
        x.to_string()
    } else {
        xae_format_sexp(x)
    }
}

/// Builtin handler for sym interning a symbol from a symbol, string, or byte slice.
pub fn xae_b_sym(args: Val, genv: Val) -> Val {
    let x = xae_arity1(args, "sym");
    if symbolp(x) {
        x
    } else if stringp(x) {
        string_to_symbol(x)
    } else if al_truthy(&(slicep(x))) {
        string_to_symbol(x)
    } else {
        xae_raise(concat("sym expects str, sym, or slice, got ", xae_type_name(x)))
    }
}

/// Builtin handler for int converting integers, f64s, or lenient decimal strings into integers.
pub fn xae_b_int(args: Val, genv: Val) -> Val {
    let x = xae_arity1(args, "int");
    if numberp(x) {
        x
    } else if f64p(x) {
        (x as i64)
    } else if stringp(x) {
        (x as i64)
    } else {
        xae_raise(concat("int expects integer, str, or f64, got ", xae_type_name(x)))
    }
}

/// Builtin handler for byte aliasing 2-arg char-code-at string byte indexing.
pub fn xae_b_byte(args: Val, genv: Val) -> Val {
    xae_arity2(args, "byte");
    xae_b_char_code_at(args, genv)
}

/// Builtin handler for 3-arg map-get-or / get-or returning the stored value (including nil) when present or default otherwise.
pub fn xae_b_map_get_or(args: Val, genv: Val) -> Val {
    xae_arity3(args, "map-get-or");
    let m = head(args);
    let k = head(tail(args));
    let default = nth(2, args);
    if (!al_truthy(&(xae_mapp(m)))) {
        xae_raise_nonl("map-get-or: expected map")
    } else {
        xae_map_get_eq(m, k, default, xae_genv_plain_maps_p(genv))
    }
}

/// Builtin handler for 3-arg vec-get-or supporting negative indices and returning default when out of bounds.
pub fn xae_b_vec_get_or(args: Val, genv: Val) -> Val {
    xae_arity3(args, "vec-get-or");
    let v = head(args);
    let i = head(tail(args));
    let default = nth(2, args);
    if (!al_truthy(&(xae_vecp(v)))) {
        xae_raise_nonl("vec-get-or: expected vec")
    } else if (!numberp(i)) {
        xae_raise_nonl("vec-get-or: expected integer index")
    } else {
        al_vec_get_or(xae_vec_unwrap(v), i, default)
    }
}

/// Builtin handler for 3-arg pvec-get-or supporting negative indices and returning default when out of bounds.
pub fn xae_b_pvec_get_or(args: Val, genv: Val) -> Val {
    xae_arity3(args, "pvec-get-or");
    let v = head(args);
    let i = head(tail(args));
    let default = nth(2, args);
    if (!al_truthy(&(pvecp(v)))) {
        xae_raise_nonl("pvec-get-or: expected pvec")
    } else if (!numberp(i)) {
        xae_raise_nonl("pvec-get-or: expected integer index")
    } else {
        al_vec_get_or(v, i, default)
    }
}

/// Builtin handler for 2-arg list-head-or returning car on pairs, default on nil, or raising on non-lists.
pub fn xae_b_list_head_or(args: Val, genv: Val) -> Val {
    xae_arity2(args, "list-head-or");
    let xs = head(args);
    let default = head(tail(args));
    if pairp(xs) {
        head(xs)
    } else if xs.is_none() {
        default
    } else {
        xae_raise_nonl("list-head-or: expected list")
    }
}

/// Probes once whether the host compiled runtime supports native nested xa-try (1 yes, -1 no).
// !caps: !try
pub fn xae_probe_native_nest_try() -> Val {
    let p = xa_try(
        (|| {
            xa_try(
                (|| {
                    true
                })
            )
        })
    );
    if (vecp(p) &&
        al_eq(al_at(p, 0), sym("ok")) &&
        vecp(al_at(p, 1)) &&
        al_eq(al_at(al_at(p, 1), 0), sym("ok"))) {
        1
    } else {
        -1
    }
}

/// (xa-try thunk) -> #(ok v) | #(err msg); catches evaluator errors and native
/// runtime errors alike (used for batch differential testing). Nestable both
/// before and after native nestable xa-try lands.
/// Translates native xa-try + catch-return envelopes into #(ok v) or #(err msg) with AOT newline parity and state restoration.
pub fn xae_try_unwrap(r: Val, genv: Val) -> Val {
    let d0 = xae_genv_depth(genv);
    let c0 = xae_genv_chk(genv);
    let b0 = xae_genv_barrier(genv);
    let td0 = xae_genv_try_depth(genv);
    if al_eq(al_at(r, 0), sym("ok")) {
        let res = al_at(r, 1);
        if (vecp(res) && (res.len() == 3) && al_eq(al_at(res, 0), xae_ok_sentinel)) {
            (vec![sym("ok"), al_at(res, 1)], xae_genv_with_try_depth(
                xae_genv_with_barrier(xae_genv_with_chk(xae_genv_with_depth(al_at(res, 2), d0), c0), b0),
                td0
            ))
        } else if (pairp(res) && al_eq(head(res), xae_err_sentinel)) {
            (vec![sym("err"), (if vecp(tail(res)) { al_at(tail(res), 1) } else { concat(tail(res), "\n") })], genv)
        } else if (vecp(res) && (res.len() == 3) && al_eq(al_at(res, 0), xae_ret_sentinel)) {
            (vec![sym("err"), "return-val outside catch-return\n"], genv)
        } else {
            return res;
        }
    } else {
        (r, genv)
    }
}

/// Builtin handler for nestable xa-try catching both evaluator-raised and native runtime errors into #(ok v) or #(err msg).
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_b_xa_try(args: Val, genv: Val) -> Val {
    let f = xae_arity1(args, "xa-try");
    if ((!al_truthy(&(functionp(f)))) || al_truthy(&(xae_futurep(f)))) {
        xae_raise("xa-try expects a 0-arg function")
    } else {
        let td = xae_genv_try_depth(genv);
        let nc0 = xae_genv_nest_try(genv);
        let nc = (if ((td == 0) && (nc0 == 0)) { xae_probe_native_nest_try() } else { nc0 });
        let g0 = (if (nc == nc0) { genv } else { xae_genv_with_nest_try(genv, nc) });
        let igenv = xae_genv_with_try_depth(xae_genv_with_barrier(g0, None), al_wrap((td + 1)));
        if ((td > 0) && (!(nc == 1))) {
            xae_try_unwrap(vec![
                sym("ok"),
                catch_return(|| {
                    let (v, ng) = xae_apply_nt(f, None, igenv);
                    vec![xae_ok_sentinel, v, ng]
                })
            ], g0)
        } else {
            xae_try_unwrap(xa_try(
                (|| {
                    catch_return(|| {
                        let (v, ng) = xae_apply_nt(f, None, igenv);
                        vec![xae_ok_sentinel, v, ng]
                    })
                })
            ), g0)
        }
    }
}

pub fn al_toplevel() {
    xae_def_b_cap(xae_b_sys_argv, "sys-argv", _bangio, sys_argv);
    xae_def_b_cap(xae_b_sys_stat, "sys-stat", _bangfs_ro, sys_stat, str);
    xae_def_b_cap(xae_b_sys_lstat, "sys-lstat", _bangfs_ro, sys_lstat, str);
    xae_def_b_cap(xae_b_sys_readlink, "sys-readlink", _bangfs_ro, sys_readlink, str);
    xae_def_b_cap(xae_b_sys_getcwd, "sys-getcwd", _bangfs_ro, sys_getcwd);
    xae_def_b_cap(xae_b_sys_mkdir, "sys-mkdir", _bangfs, sys_mkdir, str);
    xae_def_b_cap(xae_b_sys_rename, "sys-rename", _bangfs, sys_rename, str, str);
    xae_def_b_cap(xae_b_sys_unlink, "sys-unlink", _bangfs, sys_unlink, str);
    xae_def_b_cap(xae_b_sys_time_ns, "sys-time-ns", _bangio, sys_time_ns);
    xae_def_b_cap(xae_b_sys_wall_seconds, "sys-wall-seconds", _bangio, sys_wall_seconds);
    xae_def_b_cap(xae_b_sys_readdir, "sys-readdir", _bangfs_ro, sys_readdir, str);
    xae_def_b(xae_b_futurep, "futurep", xae_futurep, any);
    xae_def_b_bytes_at(xae_b_bytes_i64_at, "bytes-i64-at", 8, bytes_i64_at);
    xae_def_b(xae_b_slicep, "slicep", slicep, any);
    xae_def_b(xae_b_slice_len, "slice-len", len, slice);
    xae_def_b_ref(xae_b_slice_ref, "slice-ref", slice, cidx, len, at);
    xae_def_b(xae_b_slice_to_string, "slice-to-string", str, slice);
    xae_def_b(xae_b_slice_to_symbol, "slice-to-symbol", sym, slice);
    xae_def_b(xae_b_f64_vecp, "f64-vecp", f64_vecp, any);
    xae_def_b(xae_b_f64_vec_len, "f64-vec-len", f64_vec_len, f64vec);
    xae_def_b_ref(xae_b_f64_vec_ref, "f64-vec-ref", f64vec, cidx, f64_vec_len, f64_vec_ref);
    xae_def_b_set(xae_b_f64_vec_set, "f64-vec-set", f64vec, f64num_f64, f64_vec_len, f64_vec_set);
    xae_def_b_veclen2(xae_b_f64_vec_dot, "f64-vec-dot", f64vec, f64_vec_len, f64_vec_dot);
    xae_def_b_veclen2(xae_b_f64_vec_add, "f64-vec-add", f64vec, f64_vec_len, f64_vec_add);
    xae_def_b_veclen2(xae_b_f64_vec_mul, "f64-vec-mul", f64vec, f64_vec_len, f64_vec_mul);
    xae_def_b(xae_b_f64_vec_scale, "f64-vec-scale", f64_vec_scale, f64vec, f64);
    xae_def_b(xae_b_f64_vec_sum, "f64-vec-sum", f64_vec_sum, f64vec);
    xae_def_b(xae_b_i64_vecp, "i64-vecp", i64_vecp, any);
    xae_def_b(xae_b_i64_vec_len, "i64-vec-len", i64_vec_len, i64vec);
    xae_def_b_ref(xae_b_i64_vec_ref, "i64-vec-ref", i64vec, cidx, i64_vec_len, i64_vec_ref);
    xae_def_b(xae_b_i64_vec_sum, "i64-vec-sum", i64_vec_sum, i64vec);
    xae_def_b(xae_b_f32_vecp, "f32-vecp", f32_vecp, any);
    xae_def_b(xae_b_f32_vec_len, "f32-vec-len", f32_vec_len, f32vec);
    xae_def_b_ref(xae_b_f32_vec_ref, "f32-vec-ref", f32vec, cidx, f32_vec_len, f32_vec_ref);
    xae_def_b_set(xae_b_f32_vec_set, "f32-vec-set", f32vec, f64num, f32_vec_len, f32_vec_set);
    xae_def_b_veclen2(xae_b_f32_vec_dot, "f32-vec-dot", f32vec, f32_vec_len, f32_vec_dot);
    xae_def_b_veclen2(xae_b_f32_vec_add, "f32-vec-add", f32vec, f32_vec_len, f32_vec_add);
    xae_def_b(xae_b_f32_vec_scale, "f32-vec-scale", f32_vec_scale, f32vec, f64num);
    xae_def_b(xae_b_f32_vec_sum, "f32-vec-sum", f32_vec_sum, f32vec);
    xae_def_b(xae_b_i32_vecp, "i32-vecp", i32_vecp, any);
    xae_def_b(xae_b_i32_vec_len, "i32-vec-len", i32_vec_len, i32vec);
    xae_def_b_ref(xae_b_i32_vec_ref, "i32-vec-ref", i32vec, cidx, i32_vec_len, i32_vec_ref);
    xae_def_b_set(xae_b_i32_vec_set, "i32-vec-set", i32vec, i32, i32_vec_len, i32_vec_set);
    xae_def_b_veclen2(xae_b_i32_vec_add, "i32-vec-add", i32vec, i32_vec_len, i32_vec_add);
    xae_def_b(xae_b_i32_vec_sum, "i32-vec-sum", i32_vec_sum, i32vec);
    xae_def_b(xae_b_u8_vecp, "u8-vecp", u8_vecp, any);
    xae_def_b(xae_b_u8_vec_len, "u8-vec-len", u8_vec_len, u8vec);
    xae_def_b_ref(xae_b_u8_vec_ref, "u8-vec-ref", u8vec, cidx, u8_vec_len, u8_vec_ref);
    xae_def_b_set(xae_b_u8_vec_set, "u8-vec-set", u8vec, u8, u8_vec_len, u8_vec_set);
    xae_def_b(xae_b_u8_vec_sum, "u8-vec-sum", u8_vec_sum, u8vec);
    xae_def_b(xae_b_f64_to_int, "f64->int", f64_to_int, f64num);
    xae_def_b(xae_b_f64_to_str, "f64->str", f64_to_str, f64num);
    xae_def_b(xae_b_f64p, "f64p", f64p, any);
    xae_def_b(xae_b_f64_add, "f64+", f64_plus_, f64num, f64num);
    xae_def_b(xae_b_f64_sub, "f64-", f64_, f64num, f64num);
    xae_def_b(xae_b_f64_mul, "f64*", f64_star_, f64num, f64num);
    xae_def_b(xae_b_f64_div, "f64/", f64_div_, f64num, f64num);
    xae_def_b(xae_b_f64sqrt, "f64sqrt", f64sqrt, f64num);
    xae_def_b(xae_b_f64_lt, "f64<", f64_lt_, f64num, f64num);
    xae_def_b(xae_b_f64_gt, "f64>", f64_gt_, f64num, f64num);
    xae_def_b(xae_b_f64_eq, "f64=", f64_eq_, f64num, f64num);
    xae_def_b(xae_b_pvec_empty, "pvec-empty", pvec_empty);
    xae_def_b(xae_b_pvecp, "pvecp", pvecp, any);
    xae_def_b(xae_b_pvec_len, "pvec-len", pvec_len, pvec);
    xae_def_b_ref(xae_b_pvec_ref, "pvec-ref", pvec, idx, pvec_len, pvec_ref);
    xae_def_b_set(xae_b_pvec_set, "pvec-set", pvec, any, pvec_len, pvec_set);
    xae_def_b(xae_b_pvec_push, "pvec-push", pvec_push, pvec, any);
}

