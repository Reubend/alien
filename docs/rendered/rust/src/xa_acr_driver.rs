// [Alien pure view (rust) | 85 fns, 0 structs | 10 effectful]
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

/// Construct a checked P0 optional runtime manifest record bundling trusted forms, signatures,
/// bridges, handwritten assembly stubs, static data IR, declared data labels, and relocations.
pub fn xa_acr_mk_manifest(name: Val, rt_forms: Val, expected_sigs: Val, bridge_map: Val, extra_asm_ir: Val, asm_roots: Val, extra_data_ir: Val, data_labels: Val, reloc_targets: Val) -> Val {
    vec![
        name,
        rt_forms,
        expected_sigs,
        bridge_map,
        extra_asm_ir,
        asm_roots,
        extra_data_ir,
        data_labels,
        reloc_targets
    ]
}

/// Return the manifest identifier string.
pub fn xa_acr_man_name(m: Val) -> Val {
    nth(0, m)
}

/// Return the manifest's trusted Alien-S v2 (data ...) and (routine ...) forms.
pub fn xa_acr_man_rt_forms(m: Val) -> Val {
    nth(1, m)
}

/// Return the manifest's exact-signature allowlist entries: ((name param-types ret-types) ...).
pub fn xa_acr_man_expected_sigs(m: Val) -> Val {
    nth(2, m)
}

/// Return the manifest's user-to-runtime bridge entries: ((user-fn rt-target arity) ...).
pub fn xa_acr_man_bridge_map(m: Val) -> Val {
    nth(3, m)
}

/// Return the manifest's forward x86-64 handwritten ASM IR list.
pub fn xa_acr_man_extra_asm_ir(m: Val) -> Val {
    nth(4, m)
}

/// Return the manifest's declared handwritten ASM root entries: ((label param-types ret-types) ...).
pub fn xa_acr_man_asm_roots(m: Val) -> Val {
    nth(5, m)
}

/// Return the manifest's forward x86-64 static .data IR list.
pub fn xa_acr_man_extra_data_ir(m: Val) -> Val {
    nth(6, m)
}

/// Return the manifest's declared static .data label list.
pub fn xa_acr_man_data_labels(m: Val) -> Val {
    nth(7, m)
}

/// Return the manifest's declared quad-label relocation target list.
pub fn xa_acr_man_reloc_targets(m: Val) -> Val {
    nth(8, m)
}

/// Return (cons t val) for an internal validation success result.
pub fn xa_acr_ok(v: Val) -> Val {
    cons(true, v)
}

/// Return (cons nil msg) for an internal fail-closed validation error.
pub fn xa_acr_err(msg: Val) -> Val {
    cons(None, msg)
}

/// True iff a validation result succeeded.
pub fn xa_acr_ok_p(r: Val) -> Val {
    (pairp(r) && (!head(r).is_none()))
}

/// Extract parameter type strings from parsed Alien-S v2 parameter descriptors ((nm ty nil) ...).
pub fn xa_acr_param_types(params: Val, acc: Val) -> Val {
    if params.is_none() {
        reverse(acc)
    } else {
        xa_acr_param_types(tail(params), cons(nth(1, head(params)), acc))
    }
}

/// True iff every element of a type-name list equals "val".
pub fn xa_acr_all_val_types_p(tys: Val) -> Val {
    if tys.is_none() {
        true
    } else if (!(head(tys) == "val")) {
        None
    } else {
        xa_acr_all_val_types_p(tail(tys))
    }
}

/// Collect (entry ...) alias strings from parsed Alien-S v2 routine attrs.
pub fn xa_acr_collect_entry_aliases(attrs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else {
        let a = head(attrs);
        if (pairp(a) && (head(a) == "entry")) {
            xa_acr_collect_entry_aliases(tail(attrs), xa_rev_prepend(tail(a), acc))
        } else {
            xa_acr_collect_entry_aliases(tail(attrs), acc)
        }
    }
}

/// Merge all key-value pairs from map src into map dst (tail-recursive over src keys).
pub fn xa_acr_merge_map_keys(ks: Val, src: Val, dst: Val) -> Val {
    if ks.is_none() {
        dst
    } else {
        let k = head(ks);
        let hit = xa_sb_get(k, src);
        xa_acr_merge_map_keys(tail(ks), src, (if hit.is_none() { dst } else { xa_sb_put(k, tail(hit), dst) }))
    }
}

/// Merge map src onto map dst, overwriting matching keys.
pub fn xa_acr_merge_map(src: Val, dst: Val) -> Val {
    xa_acr_merge_map_keys(map_keys(src), src, dst)
}

/// Collect label names from stock AIR (data ...) records into a membership map.
pub fn xa_acr_collect_air_data_names(items: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        xa_acr_collect_air_data_names(tail(items), xa_sb_put(nth(0, head(items)), true, acc))
    }
}

/// Build the complete set of stock .data and AIR (data ...) labels to prevent collisions.
// local
fn xa_acr_stock_data_names_from(items: Val) -> Val {
    xa_acr_collect_air_data_names(items, xa_air_m4b_collect_data_lbls(xa_air_m4b_rt_data_opts(None, None), HashMap::new()))
}

/// Index trusted stock symbols once and pass the same snapshot to validation and runtime lowering.
/// Returns (validation-result . stock-raw), so no caller can supply a competing stock symbol set.
pub fn xa_acr_prepare_manifest(man: Val) -> Val {
    let stock_raw = xa_air_rt_full_raw_and_lbl_map();
    cons(xa_acr_validate_manifest_with_stock(man, stock_raw), stock_raw)
}

/// Validate a standalone optional runtime manifest using the compiler's bundled stock runtime.
pub fn xa_acr_validate_manifest(man: Val) -> Val {
    head(xa_acr_prepare_manifest(man))
}

/// Index expected signature allowlist ((name ptypes rtypes) ...) into a map; fail closed on duplicates.
pub fn xa_acr_index_expected_sigs(xs: Val, seen: Val) -> Val {
    if xs.is_none() {
        xa_acr_ok(seen)
    } else {
        let it = head(xs);
        if (!(pairp(it) &&
            al_truthy(&(xa_air_proper_list_p(it))) &&
            (xa_list_len(it) == 3) &&
            stringp(nth(0, it)))) {
            xa_acr_err("acr-manifest: malformed expected-sigs entry")
        } else {
            let nm = nth(0, it);
            if (!((xa_sb_get(nm, seen)).is_none())) {
                xa_acr_err(concat("acr-manifest: duplicate expected signature for ", nm))
            } else {
                xa_acr_index_expected_sigs(tail(xs), xa_sb_put(nm, cons(nth(1, it), nth(2, it)), seen))
            }
        }
    }
}

/// Scan normalized x86-64 IR instructions for (label name) [opcode 0] and (quad-label name) [opcode 47].
/// Returns (cons label-map reloc-list) or (xa-acr-err ...) on duplicate label definitions.
pub fn xa_acr_scan_asm_ir(insts: Val, lbls: Val, relocs: Val) -> Val {
    if insts.is_none() {
        xa_acr_ok(cons(lbls, reverse(relocs)))
    } else {
        let ins = head(insts);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        if (numberp(op) && (op == 0)) {
            let nm = nth(1, ins);
            if (!stringp(nm)) {
                xa_acr_err("acr-manifest: non-string label in IR")
            } else if (!((xa_sb_get(nm, lbls)).is_none())) {
                xa_acr_err(concat("acr-manifest: duplicate IR label ", nm))
            } else {
                xa_acr_scan_asm_ir(tail(insts), xa_sb_put(nm, true, lbls), relocs)
            }
        } else if (numberp(op) && (op == 47)) {
            let tgt = nth(1, ins);
            if (!stringp(tgt)) {
                xa_acr_err("acr-manifest: non-string quad-label target in IR")
            } else {
                xa_acr_scan_asm_ir(tail(insts), lbls, cons(tgt, relocs))
            }
        } else {
            xa_acr_scan_asm_ir(tail(insts), lbls, relocs)
        }
    }
}

/// Register and validate (entry ...) aliases for one optional routine against stock and seen sets.
pub fn xa_acr_val_aliases(aliases: Val, arity: Val, stock_rt: Val, stock_data: Val, opt_lbls: Val, seen_syms: Val) -> Val {
    if aliases.is_none() {
        xa_acr_ok(cons(opt_lbls, seen_syms))
    } else {
        let al = head(aliases);
        if (!stringp(al)) {
            xa_acr_err("acr-manifest: non-string entry alias")
        } else if (!((xa_sb_get(al, stock_rt)).is_none())) {
            xa_acr_err(concat("acr-manifest: entry alias collides with stock routine ", al))
        } else if (!((xa_sb_get(al, stock_data)).is_none())) {
            xa_acr_err(concat("acr-manifest: entry alias collides with stock data ", al))
        } else if (!((xa_sb_get(al, seen_syms)).is_none())) {
            xa_acr_err(concat("acr-manifest: duplicate symbol/alias ", al))
        } else {
            xa_acr_val_aliases(tail(aliases), arity, stock_rt, stock_data, xa_sb_put(al, vec![al, None, arity], opt_lbls), xa_sb_put(al, true, seen_syms))
        }
    }
}

/// Validate trusted Alien-S v2 (data ...) and (routine ...) forms against stock symbols and expected-sigs.
pub fn xa_acr_val_rt_forms(forms: Val, exp_sigs: Val, stock_rt: Val, stock_data: Val, data_rev: Val, rforms_rev: Val, opt_sigs: Val, opt_lbls: Val, seen_syms: Val, matched_sigs: Val, rt_ptypes: Val) -> Val {
    if forms.is_none() {
        xa_acr_ok(vec![reverse(data_rev), reverse(rforms_rev), opt_sigs, opt_lbls, seen_syms, matched_sigs, rt_ptypes])
    } else {
        let f = head(forms);
        if (!(pairp(f) && al_truthy(&(xa_air_proper_list_p(f))))) {
            xa_acr_err("acr-manifest: malformed form in rt-forms")
        } else {
            let kw = xa_air_rt_kw_str(head(f));
            if (kw == "data") {
                let dr = xa_air_parse_data(f);
                if al_truthy(&(xa_air_err_p(dr))) {
                    xa_acr_err(concat("acr-manifest: invalid data form: ", tail(dr)))
                } else {
                    let drec = tail(dr);
                    let dnm = nth(0, drec);
                    if (!((xa_sb_get(dnm, stock_rt)).is_none())) {
                        xa_acr_err(concat("acr-manifest: AIR data collides with stock routine ", dnm))
                    } else if (!((xa_sb_get(dnm, stock_data)).is_none())) {
                        xa_acr_err(concat("acr-manifest: AIR data collides with stock data ", dnm))
                    } else if (!((xa_sb_get(dnm, seen_syms)).is_none())) {
                        xa_acr_err(concat("acr-manifest: duplicate AIR data symbol ", dnm))
                    } else {
                        xa_acr_val_rt_forms(tail(forms), exp_sigs, stock_rt, stock_data, cons(drec, data_rev), rforms_rev, opt_sigs, opt_lbls, xa_sb_put(dnm, true, seen_syms), matched_sigs, rt_ptypes)
                    }
                }
            } else if (kw == "routine") {
                let hdr = xa_air_rt_parse_routine_hdr(f);
                let nm = nth(0, hdr);
                let params = nth(1, hdr);
                let rets = nth(2, hdr);
                let attrs = nth(3, hdr);
                let ptypes = xa_acr_param_types(params, None);
                let arity = xa_list_len(ptypes);
                let aliases = xa_acr_collect_entry_aliases(attrs, None);
                let ehit = xa_sb_get(nm, exp_sigs);
                if (!((xa_sb_get(nm, stock_rt)).is_none())) {
                    xa_acr_err(concat("acr-manifest: routine overrides stock symbol ", nm))
                } else if (!((xa_sb_get(nm, stock_data)).is_none())) {
                    xa_acr_err(concat("acr-manifest: routine collides with stock data ", nm))
                } else if (!((xa_sb_get(nm, seen_syms)).is_none())) {
                    xa_acr_err(concat("acr-manifest: duplicate routine ", nm))
                } else if ehit.is_none() {
                    xa_acr_err(concat("acr-manifest: routine not in signature allowlist: ", nm))
                } else if ((!(ptypes == head(tail(ehit)))) || (!(rets == tail(tail(ehit))))) {
                    xa_acr_err(concat("acr-manifest: signature mismatch for routine ", nm))
                } else {
                    let opt_lbls1 = xa_sb_put(nm, vec![nm, None, arity], opt_lbls);
                    let seen1 = xa_sb_put(nm, true, seen_syms);
                    let ar = xa_acr_val_aliases(aliases, arity, stock_rt, stock_data, opt_lbls1, seen1);
                    if (!al_truthy(&(xa_acr_ok_p(ar)))) {
                        ar
                    } else {
                        xa_acr_val_rt_forms(tail(forms), exp_sigs, stock_rt, stock_data, data_rev, cons(f, rforms_rev), xa_sb_put(nm, rets, opt_sigs), head(tail(ar)), tail(tail(ar)), xa_sb_put(nm, true, matched_sigs), xa_sb_put(nm, cons(ptypes, rets), rt_ptypes))
                    }
                }
            } else {
                xa_acr_err(concat("acr-manifest: unsupported form kind in rt-forms: ", kw))
            }
        }
    }
}

/// Ensure every allowlisted entry in expected-sigs corresponded to an actual routine in rt-forms.
pub fn xa_acr_check_all_sigs_matched(ks: Val, matched: Val) -> Val {
    if ks.is_none() {
        xa_acr_ok(true)
    } else if (xa_sb_get(head(ks), matched)).is_none() {
        xa_acr_err(concat("acr-manifest: expected-sigs routine missing from rt-forms: ", head(ks)))
    } else {
        xa_acr_check_all_sigs_matched(tail(ks), matched)
    }
}

/// Ensure no label defined in extra-asm-ir collides with any stock runtime or stock data symbol.
pub fn xa_acr_check_asm_no_stock_coll(ks: Val, stock_rt: Val, stock_data: Val) -> Val {
    if ks.is_none() {
        xa_acr_ok(true)
    } else if ((head(ks) == "_start") || (head(ks) == "xa_bss_base")) {
        xa_acr_err(concat("acr-manifest: reserved ELF label ", head(ks)))
    } else if (!((xa_sb_get(head(ks), stock_rt)).is_none())) {
        xa_acr_err(concat("acr-manifest: extra-asm-ir label collides with stock routine ", head(ks)))
    } else if (!((xa_sb_get(head(ks), stock_data)).is_none())) {
        xa_acr_err(concat("acr-manifest: extra-asm-ir label collides with stock data ", head(ks)))
    } else {
        xa_acr_check_asm_no_stock_coll(tail(ks), stock_rt, stock_data)
    }
}

/// Add every assembler definition to the combined text/data namespace, not only callable roots.
pub fn xa_acr_join_asm_names(ks: Val, seen: Val) -> Val {
    if ks.is_none() {
        xa_acr_ok(seen)
    } else if (!((xa_sb_get(head(ks), seen)).is_none())) {
        xa_acr_err(concat("acr-manifest: duplicate text/data label ", head(ks)))
    } else {
        xa_acr_join_asm_names(tail(ks), xa_sb_put(head(ks), true, seen))
    }
}

/// Validate declared handwritten ASM roots against normalized extra-asm-ir labels and stock symbols.
pub fn xa_acr_val_asm_roots(roots: Val, asm_lbls: Val, stock_rt: Val, stock_data: Val, opt_sigs: Val, opt_lbls: Val, seen_syms: Val) -> Val {
    if roots.is_none() {
        xa_acr_ok(vec![opt_sigs, opt_lbls, seen_syms])
    } else {
        let it = head(roots);
        if (!(pairp(it) &&
            al_truthy(&(xa_air_proper_list_p(it))) &&
            (xa_list_len(it) == 3) &&
            stringp(nth(0, it)) &&
            al_truthy(&(xa_air_proper_list_p(nth(1, it)))) &&
            al_truthy(&(xa_air_proper_list_p(nth(2, it)))))) {
            xa_acr_err("acr-manifest: malformed asm-roots entry")
        } else {
            let nm = nth(0, it);
            let arity = xa_list_len(nth(1, it));
            let rets = nth(2, it);
            if (!((xa_sb_get(nm, stock_rt)).is_none())) {
                xa_acr_err(concat("acr-manifest: asm root collides with stock routine ", nm))
            } else if (!((xa_sb_get(nm, stock_data)).is_none())) {
                xa_acr_err(concat("acr-manifest: asm root collides with stock data ", nm))
            } else if (!((xa_sb_get(nm, seen_syms)).is_none())) {
                xa_acr_err(concat("acr-manifest: duplicate asm root ", nm))
            } else if (xa_sb_get(nm, asm_lbls)).is_none() {
                xa_acr_err(concat("acr-manifest: asm root not defined in extra-asm-ir: ", nm))
            } else {
                xa_acr_val_asm_roots(tail(roots), asm_lbls, stock_rt, stock_data, xa_sb_put(nm, rets, opt_sigs), xa_sb_put(nm, vec![nm, None, arity], opt_lbls), xa_sb_put(nm, true, seen_syms))
            }
        }
    }
}

/// Validate declared static .data labels against extra-data-ir definitions and stock symbols.
pub fn xa_acr_val_data_labels(dlbls: Val, ir_lbls: Val, stock_rt: Val, stock_data: Val, seen_syms: Val, decl_map: Val) -> Val {
    if dlbls.is_none() {
        xa_acr_ok(cons(seen_syms, decl_map))
    } else {
        let nm = head(dlbls);
        if (!stringp(nm)) {
            xa_acr_err("acr-manifest: non-string entry in data-labels")
        } else if ((nm == "_start") || (nm == "xa_bss_base")) {
            xa_acr_err(concat("acr-manifest: reserved ELF label ", nm))
        } else if (!((xa_sb_get(nm, stock_rt)).is_none())) {
            xa_acr_err(concat("acr-manifest: data label collides with stock routine ", nm))
        } else if (!((xa_sb_get(nm, stock_data)).is_none())) {
            xa_acr_err(concat("acr-manifest: data label collides with stock data ", nm))
        } else if (!((xa_sb_get(nm, seen_syms)).is_none())) {
            xa_acr_err(concat("acr-manifest: duplicate data label ", nm))
        } else if (xa_sb_get(nm, ir_lbls)).is_none() {
            xa_acr_err(concat("acr-manifest: declared data label missing from extra-data-ir: ", nm))
        } else {
            xa_acr_val_data_labels(tail(dlbls), ir_lbls, stock_rt, stock_data, xa_sb_put(nm, true, seen_syms), xa_sb_put(nm, true, decl_map))
        }
    }
}

/// Ensure every (label ...) emitted in extra-data-ir is explicitly listed in data-labels.
pub fn xa_acr_check_no_undeclared_data_lbls(ks: Val, decl_map: Val) -> Val {
    if ks.is_none() {
        xa_acr_ok(true)
    } else if (xa_sb_get(head(ks), decl_map)).is_none() {
        xa_acr_err(concat("acr-manifest: undeclared label in extra-data-ir: ", head(ks)))
    } else {
        xa_acr_check_no_undeclared_data_lbls(tail(ks), decl_map)
    }
}

/// Build a membership map of declared relocation targets and verify each resolves to a known optional symbol.
pub fn xa_acr_val_reloc_targets(targets: Val, known_syms: Val, acc: Val) -> Val {
    if targets.is_none() {
        xa_acr_ok(acc)
    } else {
        let tgt = head(targets);
        if (!stringp(tgt)) {
            xa_acr_err("acr-manifest: non-string relocation target")
        } else if (xa_sb_get(tgt, known_syms)).is_none() {
            xa_acr_err(concat("acr-manifest: unresolved relocation target ", tgt))
        } else {
            xa_acr_val_reloc_targets(tail(targets), known_syms, xa_sb_put(tgt, true, acc))
        }
    }
}

/// Ensure every (quad-label ...) found in extra-data-ir is declared in reloc-targets and resolves.
pub fn xa_acr_check_ir_relocs(ir_relocs: Val, decl_relocs: Val, known_syms: Val) -> Val {
    if ir_relocs.is_none() {
        xa_acr_ok(true)
    } else {
        let tgt = head(ir_relocs);
        if (xa_sb_get(tgt, decl_relocs)).is_none() {
            xa_acr_err(concat("acr-manifest: undeclared quad-label relocation in extra-data-ir: ", tgt))
        } else if (xa_sb_get(tgt, known_syms)).is_none() {
            xa_acr_err(concat("acr-manifest: unresolved quad-label target in extra-data-ir: ", tgt))
        } else {
            xa_acr_check_ir_relocs(tail(ir_relocs), decl_relocs, known_syms)
        }
    }
}

/// Validate bridge-map entries ((user-fn rt-target arity) ...) against optional routines only.
pub fn xa_acr_val_bridge_map(bmap: Val, rt_ptypes: Val, seen_users: Val) -> Val {
    if bmap.is_none() {
        xa_acr_ok(seen_users)
    } else {
        let it = head(bmap);
        if (!(pairp(it) &&
            al_truthy(&(xa_air_proper_list_p(it))) &&
            (xa_list_len(it) == 3) &&
            stringp(nth(0, it)) &&
            stringp(nth(1, it)) &&
            numberp(nth(2, it)))) {
            xa_acr_err("acr-manifest: malformed bridge-map entry")
        } else {
            let ufn = nth(0, it);
            let rtgt = nth(1, it);
            let arity = nth(2, it);
            let rhit = xa_sb_get(rtgt, rt_ptypes);
            if (!((xa_sb_get(ufn, seen_users)).is_none())) {
                xa_acr_err(concat("acr-manifest: duplicate bridge user function ", ufn))
            } else if rhit.is_none() {
                xa_acr_err(concat("acr-manifest: bridge target is not an optional routine: ", rtgt))
            } else if (!(xa_list_len(head(tail(rhit))) == arity)) {
                xa_acr_err(concat("acr-manifest: bridge arity mismatch for ", ufn))
            } else if (!al_truthy(&(xa_acr_all_val_types_p(head(tail(rhit)))))) {
                xa_acr_err(concat("acr-manifest: bridge target must take val parameters: ", rtgt))
            } else if (!(tail(tail(rhit)) == vec!["val"])) {
                xa_acr_err(concat("acr-manifest: bridge target must return (val): ", rtgt))
            } else {
                xa_acr_val_bridge_map(tail(bmap), rt_ptypes, xa_sb_put(ufn, it, seen_users))
            }
        }
    }
}

/// Validate against stock labels and data indexed from the compiler's own bundled runtime.
// local
fn xa_acr_validate_manifest_with_stock(man: Val, stock_raw: Val) -> Val {
    if (!(pairp(man) &&
        al_truthy(&(xa_air_proper_list_p(man))) &&
        (xa_list_len(man) == 9) &&
        stringp(xa_acr_man_name(man)))) {
        xa_acr_err("acr-manifest: malformed manifest record")
    } else {
        let esr = xa_acr_index_expected_sigs(xa_acr_man_expected_sigs(man), HashMap::new());
        if (!al_truthy(&(xa_acr_ok_p(esr)))) {
            esr
        } else {
            let exp_sigs = tail(esr);
            let stock_rt = xa_sb_put("_start", true, xa_sb_put("xa_bss_base", true, nth(3, stock_raw)));
            let stock_data = xa_acr_stock_data_names_from(nth(0, stock_raw));
            let rtr = xa_acr_val_rt_forms(xa_acr_man_rt_forms(man), exp_sigs, stock_rt, stock_data, None, None, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
            if (!al_truthy(&(xa_acr_ok_p(rtr)))) {
                rtr
            } else {
                let rtv = tail(rtr);
                let opt_data = nth(0, rtv);
                let opt_rforms = nth(1, rtv);
                let opt_sigs0 = nth(2, rtv);
                let opt_lbls0 = nth(3, rtv);
                let seen0 = nth(4, rtv);
                let matched_sigs = nth(5, rtv);
                let rt_ptypes = nth(6, rtv);
                let msr = xa_acr_check_all_sigs_matched(map_keys(exp_sigs), matched_sigs);
                if (!al_truthy(&(xa_acr_ok_p(msr)))) {
                    msr
                } else {
                    let asm_norm = xa_norm_insts(xa_acr_man_extra_asm_ir(man));
                    let asr = xa_acr_scan_asm_ir(asm_norm, HashMap::new(), None);
                    if (!al_truthy(&(xa_acr_ok_p(asr)))) {
                        asr
                    } else {
                        let asm_lbls = head(tail(asr));
                        let asm_names = map_keys(asm_lbls);
                        let acr = xa_acr_check_asm_no_stock_coll(asm_names, stock_rt, stock_data);
                        let asj = xa_acr_join_asm_names(asm_names, seen0);
                        if (!(al_truthy(&(xa_acr_ok_p(acr))) && al_truthy(&(xa_acr_ok_p(asj))) && tail(tail(asr)).is_none())) {
                            if (!al_truthy(&(xa_acr_ok_p(acr)))) {
                                acr
                            } else if (!al_truthy(&(xa_acr_ok_p(asj)))) {
                                asj
                            } else {
                                xa_acr_err("acr-manifest: quad-label outside data")
                            }
                        } else {
                            let arr = xa_acr_val_asm_roots(xa_acr_man_asm_roots(man), asm_lbls, stock_rt, stock_data, opt_sigs0, opt_lbls0, seen0);
                            if (!al_truthy(&(xa_acr_ok_p(arr)))) {
                                arr
                            } else {
                                let arv = tail(arr);
                                let opt_sigs = nth(0, arv);
                                let opt_lbls = nth(1, arv);
                                let seen1 = tail(asj);
                                let data_norm = xa_norm_insts(xa_acr_man_extra_data_ir(man));
                                let dsr = xa_acr_scan_asm_ir(data_norm, HashMap::new(), None);
                                if (!al_truthy(&(xa_acr_ok_p(dsr)))) {
                                    dsr
                                } else {
                                    let ir_dlbls = head(tail(dsr));
                                    let ir_relocs = tail(tail(dsr));
                                    let dlr = xa_acr_val_data_labels(xa_acr_man_data_labels(man), ir_dlbls, stock_rt, stock_data, seen1, HashMap::new());
                                    if (!al_truthy(&(xa_acr_ok_p(dlr)))) {
                                        dlr
                                    } else {
                                        let seen2 = head(tail(dlr));
                                        let decl_dlbls = tail(tail(dlr));
                                        let udr = xa_acr_check_no_undeclared_data_lbls(map_keys(ir_dlbls), decl_dlbls);
                                        if (!al_truthy(&(xa_acr_ok_p(udr)))) {
                                            udr
                                        } else {
                                            let rtr2 = xa_acr_val_reloc_targets(xa_acr_man_reloc_targets(man), seen2, HashMap::new());
                                            if (!al_truthy(&(xa_acr_ok_p(rtr2)))) {
                                                rtr2
                                            } else {
                                                let irr = xa_acr_check_ir_relocs(ir_relocs, tail(rtr2), seen2);
                                                if (!al_truthy(&(xa_acr_ok_p(irr)))) {
                                                    irr
                                                } else {
                                                    let bmr = xa_acr_val_bridge_map(xa_acr_man_bridge_map(man), rt_ptypes, HashMap::new());
                                                    if (!al_truthy(&(xa_acr_ok_p(bmr)))) {
                                                        bmr
                                                    } else {
                                                        xa_acr_ok(vec![opt_data, opt_rforms, opt_sigs, opt_lbls, asm_norm, data_norm, tail(bmr)])
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Index handwritten ASM root signatures into a map (name -> root-entry) for O(1) call-site lookup.
pub fn xa_acr_index_asm_roots(roots: Val, acc: Val) -> Val {
    if roots.is_none() {
        acc
    } else {
        xa_acr_index_asm_roots(tail(roots), xa_sb_put(head(head(roots)), head(roots), acc))
    }
}

/// Check explicit native ABI argument types, including the exact count.
// local
fn xa_acr_asm_args_match(args: Val, types: Val, table: Val) -> Val {
    if args.is_none() {
        types.is_none()
    } else if types.is_none() {
        None
    } else if (xa_air_v_op_type(head(args), table) == head(types)) {
        xa_acr_asm_args_match(tail(args), tail(types), table)
    } else {
        None
    }
}

/// AIR's built-in verifier does not enforce handwritten call.rt signatures.
// local
fn xa_acr_asm_signature_ok(args: Val, rets: Val, table: Val, roots_m: Val) -> Val {
    let root = xa_sb_get_val(xa_air_v_callee_name(args), roots_m);
    if root.is_none() {
        true
    } else {
        if (nth(2, root) == rets) {
            xa_acr_asm_args_match(tail(args), nth(1, root), table)
        } else {
            None
        }
    }
}

/// Walk all instructions in one AIR-L block and fail closed on any ASM root signature mismatch.
// local
fn xa_acr_check_asm_insts(is: Val, i: Val, n: Val, table: Val, roots_m: Val, pfx: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = xa_air_v_inst_at(is, i);
        let op = xa_air_inst_op(ins);
        if (al_truthy(&(xa_air_v_any_call_op_p(op))) &&
            (!(al_truthy(&(xa_acr_asm_signature_ok(xa_air_inst_args(ins), xa_acr_param_types(xa_air_inst_dsts(ins), None), table, roots_m)))))) {
            panic!("{}", concat(pfx, concat(": ASM call signature mismatch: ", xa_air_v_callee_name(xa_air_inst_args(ins)))));
        } else {
            xa_acr_check_asm_insts(is, al_wrap((i + 1)), n, table, roots_m, pfx)
        }
    }
}

/// Tail calls use the enclosing ABI return type instead of lowered destinations.
// local
fn xa_acr_check_asm_blocks(bs: Val, i: Val, n: Val, table: Val, rets: Val, roots_m: Val, pfx: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let b = xa_air_v_blk_at(bs, i);
        let is = xa_air_blk_insts(b);
        let term = xa_air_blk_term(b);
        let op = xa_air_term_op(term);
        xa_acr_check_asm_insts(is, 0, xa_air_v_ninsts(is), table, roots_m, pfx);
        if (((op == "tailcall.rt") || (op == "tailcall") || (op == "tailcall.u")) &&
            (!(al_truthy(&(xa_acr_asm_signature_ok(xa_air_term_args(term), rets, table, roots_m)))))) {
            panic!("{}", concat(pfx, concat(": ASM tailcall signature mismatch: ", xa_air_v_callee_name(xa_air_term_args(term)))));
        } else {
            xa_acr_check_asm_blocks(bs, al_wrap((i + 1)), n, table, rets, roots_m, pfx)
        }
    }
}

/// Walk every lowered optional routine against the indexed handwritten ASM root map with error prefix pfx.
pub fn xa_acr_check_asm_calls_m(fs: Val, roots_m: Val, pfx: Val) -> Val {
    if fs.is_none() {
        true
    } else {
        let f = head(fs);
        let bs = xa_air_fn_blocks(f);
        xa_acr_check_asm_blocks(bs, 0, xa_air_v_nblks(bs), xa_air_fn_valtbl(f), xa_air_fn_rets(f), roots_m, pfx);
        xa_acr_check_asm_calls_m(tail(fs), roots_m, pfx)
    }
}

/// Check all handwritten call boundaries before emitting native code.
pub fn xa_acr_check_asm_calls(fs: Val, roots: Val) -> Val {
    xa_acr_check_asm_calls_m(fs, xa_acr_index_asm_roots(roots, HashMap::new()), "acr-adapter")
}

/// Match one normalized 6-instruction xa-rt-data-bclo record at the head of xs; returns (list clbl flbl tail) or nil.
// local
fn xa_acr_data_bclo_at_p(xs: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none() || tail(tail(xs)).is_none()) {
        None
    } else {
        let i0 = head(xs);
        let xs1 = tail(xs);
        let i1 = head(xs1);
        let xs2 = tail(xs1);
        let i2 = head(xs2);
        let xs3 = tail(xs2);
        if (pairp(i0) &&
            (head(i0) == 0) &&
            stringp(nth(1, i0)) &&
            pairp(i1) &&
            (head(i1) == 46) &&
            (nth(1, i1) == 10272) &&
            pairp(i2) &&
            (head(i2) == 47) &&
            stringp(nth(1, i2)) &&
            pairp(xs3) &&
            pairp(tail(xs3)) &&
            pairp(tail(tail(xs3)))) {
            let i3 = head(xs3);
            let xs4 = tail(xs3);
            let i4 = head(xs4);
            let xs5 = tail(xs4);
            let i5 = head(xs5);
            if (pairp(i3) &&
                (head(i3) == 46) &&
                pairp(i4) &&
                (head(i4) == 46) &&
                (nth(1, i4) == 0) &&
                pairp(i5) &&
                (head(i5) == 46) &&
                (nth(1, i5) == 7)) {
                vec![nth(1, i0), nth(1, i2), tail(xs5)]
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Scan normalized static .data IR into (cons bclo-target-map non-bclo-relocs) for optional runtime shaking.
// local
fn xa_acr_scan_data_bclos(xs: Val, bclo_m: Val, extra_relocs: Val) -> Val {
    if xs.is_none() {
        cons(bclo_m, extra_relocs)
    } else {
        let hit = xa_acr_data_bclo_at_p(xs);
        if (!hit.is_none()) {
            xa_acr_scan_data_bclos(nth(2, hit), xa_sb_put(nth(0, hit), nth(1, hit), bclo_m), extra_relocs)
        } else {
            let ins = head(xs);
            xa_acr_scan_data_bclos(tail(xs), bclo_m, if (pairp(ins) && (head(ins) == 47) && stringp(nth(1, ins))) {
                cons(nth(1, ins), extra_relocs)
            } else {
                extra_relocs
            })
        }
    }
}

/// Keep all non-bclo static .data items and only bclo records whose target routine survived tree-shaking.
// local
fn xa_acr_shake_data_norm(xs: Val, visited: Val, alias_m0: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let hit = xa_acr_data_bclo_at_p(xs);
        if (!hit.is_none()) {
            let flbl = nth(1, hit);
            let canon = xa_sb_get_val(flbl, alias_m0);
            let keep = (if canon.is_none() { true } else { xa_sb_has_p(canon, visited) });
            if al_truthy(&(keep)) {
                let xs1 = tail(xs);
                let xs2 = tail(xs1);
                let xs3 = tail(xs2);
                let xs4 = tail(xs3);
                let xs5 = tail(xs4);
                xa_acr_shake_data_norm(nth(2, hit), visited, alias_m0, cons(
                    head(xs5),
                    cons(head(xs4), cons(head(xs3), cons(head(xs2), cons(head(xs1), cons(head(xs), acc)))))
                ))
            } else {
                xa_acr_shake_data_norm(nth(2, hit), visited, alias_m0, acc)
            }
        } else {
            xa_acr_shake_data_norm(tail(xs), visited, alias_m0, cons(head(xs), acc))
        }
    }
}

/// Map each bclo label clbl in bclo-m to the canonical optional routine name of its target flbl.
// local
fn xa_acr_add_bclo_aliases(ks: Val, bclo_m: Val, alias_m0: Val, alias_m: Val) -> Val {
    if ks.is_none() {
        alias_m
    } else {
        let clbl = head(ks);
        let flbl = xa_sb_get_val(clbl, bclo_m);
        let canon = (if stringp(flbl) { xa_sb_get_val(flbl, alias_m0) } else { None });
        xa_acr_add_bclo_aliases(tail(ks), bclo_m, alias_m0, (if canon.is_none() { alias_m } else { xa_sb_put(clbl, canon, alias_m) }))
    }
}

/// Map every fn-lbl-map key (e.g. __acr_b_*) whose target routine is in alias-m0 to that canonical routine name.
// local
fn xa_acr_add_fnlbl_aliases(ks: Val, fn_lbl_map: Val, alias_m0: Val, alias_m: Val) -> Val {
    if ks.is_none() {
        alias_m
    } else {
        let k = head(ks);
        let ent = xa_sb_get_val(k, fn_lbl_map);
        let rtgt = (if pairp(ent) { nth(0, ent) } else { None });
        let canon = (if stringp(rtgt) { xa_sb_get_val(rtgt, alias_m0) } else { None });
        xa_acr_add_fnlbl_aliases(tail(ks), fn_lbl_map, alias_m0, (if canon.is_none() { alias_m } else { xa_sb_put(k, canon, alias_m) }))
    }
}

/// Collect all string label references from normalized x86-64 handwritten ASM IR (jcc, jmp, call, rip-rel, quad-label).
pub fn xa_acr_scan_x64_asm_refs(insts: Val, acc: Val) -> Val {
    if insts.is_none() {
        acc
    } else {
        let ins = head(insts);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        if ((op == 5) || (op == 15) || (op == 16)) {
            let t2 = nth(2, ins);
            xa_acr_scan_x64_asm_refs(tail(insts), (if stringp(t2) { cons(t2, acc) } else { acc }))
        } else if ((op == 7) || (op == 9) || (op == 17) || (op == 47)) {
            let t1 = nth(1, ins);
            xa_acr_scan_x64_asm_refs(tail(insts), (if stringp(t1) { cons(t1, acc) } else { acc }))
        } else {
            xa_acr_scan_x64_asm_refs(tail(insts), acc)
        }
    }
}

/// Collect all string label references from AArch64 handwritten ASM IR (branches, calls, adr, reloc words).
pub fn xa_acr_scan_a64_asm_refs(insts: Val, acc: Val) -> Val {
    if insts.is_none() {
        acc
    } else {
        let ins = head(insts);
        let op = (if pairp(ins) { head(ins) } else { None });
        if (al_eq(op, sym("b")) ||
            al_eq(op, sym("b-far")) ||
            al_eq(op, sym("bl")) ||
            al_eq(op, sym("u64-lbl")) ||
            al_eq(op, sym("addr"))) {
            let t1 = nth(1, ins);
            xa_acr_scan_a64_asm_refs(tail(insts), (if stringp(t1) { cons(t1, acc) } else { acc }))
        } else if (al_eq(op, sym("bcond")) ||
            al_eq(op, sym("bcond-far")) ||
            al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("cbz-far")) ||
            al_eq(op, sym("cbnz-far")) ||
            al_eq(op, sym("adr-lbl")) ||
            al_eq(op, sym("adr-lbl-add")) ||
            al_eq(op, sym("adr-ldr-x"))) {
            let t2 = nth(2, ins);
            xa_acr_scan_a64_asm_refs(tail(insts), (if stringp(t2) { cons(t2, acc) } else { acc }))
        } else if (al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz-far")) ||
            al_eq(op, sym("adr-str-x"))) {
            let t3 = nth(3, ins);
            xa_acr_scan_a64_asm_refs(tail(insts), (if stringp(t3) { cons(t3, acc) } else { acc }))
        } else {
            xa_acr_scan_a64_asm_refs(tail(insts), acc)
        }
    }
}

/// Preserve the original ISA/PAL impl chain, adding only the disabled ACR feature arms.
/// stash-mode: 'open (object/--lib), 'none (closed binary with no recv-match), or 'tracked (closed binary with recv-match).
// local
fn xa_acr_feature_target(target: Val, node_p: Val, reactor_p: Val, stash_mode: Val) -> Val {
    if (al_truthy(&(node_p)) && al_truthy(&(reactor_p)) && al_eq(stash_mode, sym("tracked"))) {
        target
    } else {
        let td = (if stringp(target) { xa_tgt_lookup(target) } else { target });
        let chain = xa_air_rt_target_chain(target);
        let r0 = (if al_eq(stash_mode, sym("none")) { cons("acr-no-recv-stash", chain) } else { (if al_eq(stash_mode, sym("open")) { cons("acr-open-stash", chain) } else { chain }) });
        let r = (if al_truthy(&(reactor_p)) { r0 } else { cons("acr-no-reactor", r0) });
        vec![
            nth(0, td),
            nth(1, td),
            nth(2, td),
            nth(3, td),
            nth(4, td),
            nth(5, td),
            nth(6, td),
            (if al_truthy(&(node_p)) { r } else { cons("acr-no-node", r) })
        ]
    }
}

/// Detect any visited routine from the reactor manifest, including UDP, Unix, signals and probe hooks.
// local
fn xa_acr_reached_reactor_p(sigs: Val, visited: Val) -> Val {
    if pairp(sigs) {
        al_or(xa_sb_has_p(head(head(sigs)), visited), || xa_acr_reached_reactor_p(tail(sigs), visited))
    } else {
        None
    }
}

/// Stock node builtin labels may also be roots (e.g. address-taken aliases).
// local
fn xa_acr_stock_node_ref_p(refs: Val) -> Val {
    if pairp(refs) {
        if (head(refs) == "rt_b_node_listen") {
            true
        } else {
            if (head(refs) == "rt_b_node_connect") {
                true
            } else {
                if (head(refs) == "rt_clo_node_listen") {
                    true
                } else {
                    (if (head(refs) == "rt_clo_node_connect") { true } else { xa_acr_stock_node_ref_p(tail(refs)) })
                }
            }
        }
    } else {
        None
    }
}

/// Return true iff refs contains string name nm.
pub fn xa_acr_refs_has_p(nm: Val, refs: Val) -> Val {
    if pairp(refs) {
        (if (head(refs) == nm) { true } else { xa_acr_refs_has_p(nm, tail(refs)) })
    } else {
        None
    }
}

/// Remove stock rt_b_recv_stash_{put,take} from refs when a closed ACR executable links its own TC+122968 wrappers.
pub fn xa_acr_drop_stash_refs(refs: Val, acc: Val) -> Val {
    if refs.is_none() {
        reverse(acc)
    } else {
        let x = head(refs);
        xa_acr_drop_stash_refs(tail(refs), if ((x == "rt_b_recv_stash_put") || (x == "rt_b_recv_stash_take")) {
            acc
        } else {
            cons(x, acc)
        })
    }
}

/// Add rt_acr_recv_stash_{put,take} to optional roots whenever user code references stock rt_b_recv_stash_{put,take}.
pub fn xa_acr_add_stash_opt_refs(u_refs: Val, opt_refs: Val) -> Val {
    let r1 = if al_truthy(&(xa_acr_refs_has_p("rt_b_recv_stash_put", u_refs))) {
        cons("rt_acr_recv_stash_put", opt_refs)
    } else {
        opt_refs
    };
    if al_truthy(&(xa_acr_refs_has_p("rt_b_recv_stash_take", u_refs))) {
        cons("rt_acr_recv_stash_take", r1)
    } else {
        r1
    }
}

/// Recognize any node routine or remote registration endpoint, even without a node builtin root.
// local
fn xa_acr_reached_node_p(names: Val) -> Val {
    if pairp(names) {
        al_or(
            xa_acr_p_starts_with_p(head(names), "rt_acr_node_"),
            || if (head(names) == "rt_acr_rmon_add") {
                true
            } else {
                if (head(names) == "rt_acr_rwatch_attach") {
                    true
                } else {
                    xa_acr_reached_node_p(tail(names))
                }
            }
        )
    } else {
        None
    }
}

/// Probe the closed call graph without passive scheduler/actor hooks. Re-enable features reached by any
/// independent root, then rescan for their newly exposed dependencies. Each feature can only be added.
// local
fn xa_acr_feature_reach(roots: Val, aliases: Val, bodies: Val, target: Val, node_p: Val, reactor_p: Val, stash_mode: Val) -> Val {
    let td = xa_acr_feature_target(target, node_p, reactor_p, stash_mode);
    let seen = xa_air_rt_raw_worklist(roots, HashMap::new(), aliases, bodies, td, HashMap::new());
    let node1 = (if al_truthy(&(node_p)) { node_p } else { xa_acr_reached_node_p(map_keys(seen)) });
    let reactor1 = if al_truthy(&(reactor_p)) {
        reactor_p
    } else {
        if al_truthy(&(node1)) {
            node1
        } else {
            xa_acr_reached_reactor_p(xa_acr_reactor_expected_sigs(), seen)
        }
    };
    if ((node1 == node_p) && (reactor1 == reactor_p)) {
        cons(seen, td)
    } else {
        xa_acr_feature_reach(roots, aliases, bodies, target, node1, reactor1, stash_mode)
    }
}

/// Index reactor syscall stubs as graph leaves, so unused assembly does not escape AIR pruning.
// local
fn xa_acr_reactor_asm_leaves(roots: Val, m: Val) -> Val {
    if roots.is_none() {
        m
    } else {
        let nm = head(head(roots));
        xa_acr_reactor_asm_leaves(tail(roots), xa_sb_put(nm, nm, m))
    }
}

/// Add the optional reactor syscall labels to the assembly leaf map.
// local
fn xa_acr_optional_asm_leaves(m: Val) -> Val {
    xa_acr_reactor_asm_leaves(xa_acr_reactor_asm_roots(true), m)
}

/// Omit unreferenced syscall stub bodies. The x86-64 sigreturn failure label is local to its stub.
// local
fn xa_acr_prune_asm_leaves(ir: Val, lbl_op: Val, leaves: Val, visited: Val, keep: Val, acc: Val) -> Val {
    if ir.is_none() {
        reverse(acc)
    } else {
        let ins = head(ir);
        let label = (if (head(ins) == lbl_op) { nth(1, ins) } else { None });
        let keep1 = (if (label.is_none() || (label == "rt_acr_signal_return_failed")) { keep } else { (if al_truthy(&(xa_sb_has_p(label, leaves))) { xa_sb_has_p(label, visited) } else { true }) });
        xa_acr_prune_asm_leaves(tail(ir), lbl_op, leaves, visited, keep1, (if al_truthy(&(keep1)) { cons(ins, acc) } else { acc }))
    }
}

/// Closed ELF images retain only reachable optional syscall stubs.
pub fn xa_acr_shake_asm(ir: Val, lbl_op: Val, shaken: Val) -> Val {
    xa_acr_prune_asm_leaves(ir, lbl_op, xa_acr_optional_asm_leaves(HashMap::new()), nth(2, shaken), true, None)
}

/// Pre-shake optional ACR routines and builtin closure records from lowered AIR, ASM and relocations.
/// Return (kept-rforms kept-data-norm visited optional-target); stock lowering keeps its original target.
pub fn xa_acr_shake_opt_bundle(opt_rforms: Val, data_norm: Val, asm_refs: Val, user_refs: Val, fn_lbl_map: Val, target: Val) -> Val {
    let ds = xa_acr_scan_data_bclos(data_norm, HashMap::new(), None);
    let bclo_m = head(ds);
    let extra_relocs = tail(ds);
    let maps = xa_air_rt_raw_build_maps_and_lbls(
        opt_rforms,
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        None,
        HashMap::new()
    );
    let body_m = nth(0, maps);
    let alias_m0 = nth(1, maps);
    let alias_m1 = xa_acr_add_bclo_aliases(map_keys(bclo_m), bclo_m, alias_m0, alias_m0);
    let alias_m = xa_acr_optional_asm_leaves(xa_acr_add_fnlbl_aliases(map_keys(fn_lbl_map), fn_lbl_map, alias_m0, alias_m1));
    let wl0 = xa_rev_prepend(asm_refs, xa_rev_prepend(extra_relocs, user_refs));
    let node_p = (if pairp(target) { true } else { xa_acr_stock_node_ref_p(wl0) });
    let stash_mode = (if pairp(target) { sym("open") } else { (if (al_truthy(&(xa_acr_refs_has_p("rt_b_recv_stash_put", wl0))) ||
        al_truthy(&(xa_acr_refs_has_p("rt_b_recv_stash_take", wl0)))) { sym("tracked") } else { sym("none") }) });
    let reach = xa_acr_feature_reach(wl0, alias_m, body_m, target, node_p, node_p, stash_mode);
    let visited = head(reach);
    let kept_rforms = xa_air_rt_raw_filter_forms(opt_rforms, visited, None);
    let kept_data = xa_acr_shake_data_norm(data_norm, visited, alias_m0, None);
    vec![kept_rforms, kept_data, visited, tail(reach)]
}

/// Handwritten x86-64 leaf stub rt_acr_probe_stub(a: i64 in rdi, b: i64 in rsi) -> (a * 3) + b + 7.
pub fn xa_acr_p0_stub_ir() -> Val {
    reverse(
        xa_asm(
            None,
            label("rt_acr_probe_stub"),
            mov_rr(0, 7),
            add_rr(0, 7),
            add_rr(0, 7),
            add_rr(0, 6),
            add_ri(0, 7),
            ret()
        )
    )
}

/// Private P0 static .data IR with scalar word, mutable state, data-to-data relocs, and data-to-code reloc.
pub fn xa_acr_p0_data_ir() -> Val {
    reverse(
        xa_asm(
            None,
            align8(),
            label("acr_probe_magic"),
            quad_data(322420463),
            label("acr_probe_state"),
            quad_data(100),
            label("acr_probe_table"),
            quad_label("acr_probe_magic"),
            quad_label("acr_probe_state"),
            quad_label("rt_acr_probe_stub")
        )
    )
}

/// Trusted bundled Alien-S v2 P0 fixture forms proving live lowering, AIR data, static relocs, and ASM dispatch.
pub fn xa_acr_p0_rt_forms() -> Val {
    vec![
        vec![sym("data"), "acr_d_probe_bytes", "raw", vec![66, 69, 65, 77, 48]],
        vec![
            sym("routine"),
            "rt_acr_probe_helper",
            vec![vec![sym("x"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tbl"), sym("i64"), vec![sym("sym-addr"), "acr_probe_table"]],
                    vec![
                        sym("magic_p"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tbl")], 0]
                    ],
                    vec![
                        sym("state_p"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tbl")], 8]
                    ],
                    vec![
                        sym("stub_p"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tbl")], 16]
                    ],
                    vec![sym("stub_sym"), sym("i64"), vec![sym("sym-addr"), "rt_acr_probe_stub"]],
                    vec![
                        sym("magic"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("magic_p")], 0]
                    ],
                    vec![
                        sym("old_s"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("state_p")], 0]
                    ],
                    vec![sym("bp"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "acr_d_probe_bytes"]]],
                    vec![
                        sym("b0"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("bp")], 0]]
                    ],
                    vec![
                        sym("b4"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("bp")], 4]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), sym("magic"), 322420463],
                        vec![sym("!="), sym("stub_p"), sym("stub_sym")],
                        vec![sym("!="), sym("b0"), 66],
                        vec![sym("!="), sym("b4"), 48]
                    ],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("state_p")],
                    0,
                    vec![sym("+"), sym("old_s"), sym("x")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("stub_res"), sym("i64"), vec![sym("call"), "rt_acr_probe_stub", sym("x"), sym("old_s")]]],
                    vec![sym("ret"), vec![sym("+"), vec![sym("+"), sym("stub_res"), sym("old_s")], sym("x")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_probe_entry",
            vec![vec![sym("arg"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), vec![sym("entry"), "rt_acr_probe_alias"]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("raw_x"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("arg")], 3]],
                    vec![sym("res"), sym("i64"), vec![sym("call"), "rt_acr_probe_helper", sym("raw_x")]]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), sym("res"), 3]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_probe_read_state",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sp"), sym("i64"), vec![sym("sym-addr"), "acr_probe_state"]],
                    vec![sym("v"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0]]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), sym("v"), 3]]]
            ]
        ]
    ]
}

/// Exact-signature allowlist matching xa-acr-p0-rt-forms.
pub fn xa_acr_p0_expected_sigs() -> Val {
    vec![
        vec!["rt_acr_probe_helper", vec!["i64"], vec!["i64"]],
        vec!["rt_acr_probe_entry", vec!["val"], vec!["val"]],
        vec!["rt_acr_probe_read_state", None, vec!["val"]]
    ]
}

/// Construct the checked P0 synthetic fixture manifest.
pub fn xa_acr_p0_manifest() -> Val {
    xa_acr_mk_manifest("xa_acr_p0_probe", xa_acr_p0_rt_forms(), xa_acr_p0_expected_sigs(), vec![
        vec!["acr-probe-step", "rt_acr_probe_entry", 1],
        vec!["acr-probe-state", "rt_acr_probe_read_state", 0]
    ], xa_acr_p0_stub_ir(), vec![vec!["rt_acr_probe_stub", vec!["i64", "i64"], vec!["i64"]]], xa_acr_p0_data_ir(), vec!["acr_probe_magic", "acr_probe_state", "acr_probe_table"], vec!["acr_probe_magic", "acr_probe_state", "rt_acr_probe_stub"])
}

/// True iff f is exactly lib/acr_qos.aln's compile-time stamp `(def- qos-build-flag-p () -> bool nil)`;
/// a same-named definition with any other shape (another body, params, or return type) is left alone.
// local
fn xa_acr_rt_qos_flag_def_p(f: Val) -> Val {
    (
        (f == vec![sym("def-"), sym("qos-build-flag-p"), None, sym("->"), sym("bool"), None]) ||
        (f == vec![sym("defun-local"), sym("qos-build-flag-p"), None, sym("->"), sym("bool"), None])
    )
}

/// True iff f is the module-flattened top-level form of lib/acr_qos.aln's compile-time stamp
/// (produced when Tier-1 macro caching or `--expand-macros` lowers `(module acr_qos ...)` ahead of codegen).
// local
fn xa_acr_rt_qos_flat_flag_def_p(f: Val) -> Val {
    (
        (f == vec![sym("defun-local"), sym("acr_qos/qos-build-flag-p"), None, sym("->"), sym("bool"), None]) ||
        (f == vec![sym("def-"), sym("acr_qos/qos-build-flag-p"), None, sym("->"), sym("bool"), None])
    )
}

/// Replace the stamp definition inside one module body; returns (cons hit-count new-body).
// local
fn xa_acr_rt_qos_stamp_body(body: Val, acc: Val, hits: Val) -> Val {
    if body.is_none() {
        cons(hits, reverse(acc))
    } else if al_truthy(&(xa_acr_rt_qos_flag_def_p(head(body)))) {
        xa_acr_rt_qos_stamp_body(tail(body), cons(vec![head(head(body)), sym("qos-build-flag-p"), None, sym("->"), sym("bool"), true], acc), (hits + 1))
    } else {
        xa_acr_rt_qos_stamp_body(tail(body), cons(head(body), acc), hits)
    }
}

/// True iff f is the `(module acr_qos ...)` form.
// local
fn xa_acr_rt_qos_module_p(f: Val) -> Val {
    (
        pairp(f) &&
        (al_eq(head(f), sym("module")) && (pairp(tail(f)) && al_eq(nth(1, f), sym("acr_qos"))))
    )
}

/// Walk top-level forms, stamping the flag inside `(module acr_qos ...)` or its flattened top-level lowering;
/// returns (cons hit-count forms).
// local
fn xa_acr_rt_qos_stamp_loop(forms: Val, acc: Val, hits: Val) -> Val {
    if forms.is_none() {
        cons(hits, reverse(acc))
    } else {
        let f = head(forms);
        if al_truthy(&(xa_acr_rt_qos_module_p(f))) {
            let r = xa_acr_rt_qos_stamp_body(tail(tail(f)), None, 0);
            xa_acr_rt_qos_stamp_loop(tail(forms), cons(cons(sym("module"), cons(sym("acr_qos"), tail(r))), acc), (hits + head(r)))
        } else if al_truthy(&(xa_acr_rt_qos_flat_flag_def_p(f))) {
            xa_acr_rt_qos_stamp_loop(tail(forms), cons(vec![head(f), sym("acr_qos/qos-build-flag-p"), None, sym("->"), sym("bool"), true], acc), (hits + 1))
        } else {
            xa_acr_rt_qos_stamp_loop(tail(forms), cons(f, acc), hits)
        }
    }
}

/// Stamp `--acr-rt-qos` into user forms: lib/acr_qos.aln's `qos-build-flag-p` becomes t. Programs
/// that do not import acr_qos compile byte-identically to the stock ACR entry.
pub fn xa_acr_rt_qos_stamp_forms(forms: Val) -> Val {
    tail(xa_acr_rt_qos_stamp_loop(forms, None, 0))
}

/// `--acr-rt-qos` variant of xa-acr-compile-elf-packed (x86-64, -O1, preemptive).
// !caps: (!jit !io !try)
pub fn xa_acr_compile_elf_rt_qos_packed(forms: Val) -> Val {
    xa_acr_compile_elf_packed(xa_acr_rt_qos_stamp_forms(forms))
}

/// `--acr-rt-qos` variant of xa-acr-compile-elf-o2-packed (x86-64, -O2, preemptive).
// !caps: (!jit !io !try)
pub fn xa_acr_compile_elf_o2_rt_qos_packed(forms: Val) -> Val {
    xa_acr_compile_elf_o2_packed(xa_acr_rt_qos_stamp_forms(forms))
}

/// `--acr-rt-qos` variant of xa-acr-compile-elf-coop-packed (x86-64, -O1, cooperative).
// !caps: (!jit !io !try)
pub fn xa_acr_compile_elf_coop_rt_qos_packed(forms: Val) -> Val {
    xa_acr_compile_elf_coop_packed(xa_acr_rt_qos_stamp_forms(forms))
}

/// `--acr-rt-qos` variant of xa-acr-compile-a64-elf-packed (AArch64, -O1, preemptive).
// !caps: (!jit !io !try)
pub fn xa_acr_compile_a64_elf_rt_qos_packed(forms: Val) -> Val {
    xa_acr_compile_a64_elf_packed(xa_acr_rt_qos_stamp_forms(forms))
}

/// `--acr-rt-qos` variant of xa-acr-compile-a64-elf-o2-packed (AArch64, -O2, preemptive).
// !caps: (!jit !io !try)
pub fn xa_acr_compile_a64_elf_o2_rt_qos_packed(forms: Val) -> Val {
    xa_acr_compile_a64_elf_o2_packed(xa_acr_rt_qos_stamp_forms(forms))
}

/// `--acr-rt-qos` variant of xa-acr-compile-a64-elf-coop-packed (AArch64, -O1, cooperative).
// !caps: (!jit !io !try)
pub fn xa_acr_compile_a64_elf_coop_rt_qos_packed(forms: Val) -> Val {
    xa_acr_compile_a64_elf_coop_packed(xa_acr_rt_qos_stamp_forms(forms))
}

/// Run xa-acr-verify-post-ra-cfg-norm with explicit TC-addressing mode r15-p and assert acr-cfg fails closed.
// local
// !caps: !try
fn xa_acr_st_expect_cfg_err_mode(label: Val, fn_name: Val, ir: Val, r15_p: Val) -> Val {
    let r = xa_try(
        (|| {
            xa_acr_verify_post_ra_cfg_norm(fn_name, xa_norm_insts(ir), None, r15_p)
        })
    );
    if (al_eq(al_at(r, 0), sym("err")) &&
        al_truthy(&(xa_acr_p_starts_with_p(al_at(r, 1), "acr-cfg:")))) {
        true
    } else {
        panic!("{}", concat("acr-pass-selftest FAILED (expected acr-cfg reject for ", concat(label, concat("): ", format_sexp(r)))));
    }
}

/// Run xa-acr-verify-post-ra-cfg on a mutant IR list and assert that acr-cfg fails closed.
// local
// !caps: !try
fn xa_acr_st_expect_cfg_err(label: Val, fn_name: Val, ir: Val) -> Val {
    xa_acr_st_expect_cfg_err_jt(label, fn_name, ir, None)
}

/// Run xa-acr-verify-post-ra-cfg-opts with jump-table map jm on a mutant IR list and assert that acr-cfg fails closed.
// local
// !caps: !try
fn xa_acr_st_expect_cfg_err_jt(label: Val, fn_name: Val, ir: Val, jm: Val) -> Val {
    let r = xa_try(
        (|| {
            xa_acr_verify_post_ra_cfg_opts(fn_name, ir, jm)
        })
    );
    if (al_eq(al_at(r, 0), sym("err")) &&
        al_truthy(&(xa_acr_p_starts_with_p(al_at(r, 1), "acr-cfg:")))) {
        true
    } else {
        panic!("{}", concat("acr-pass-selftest FAILED (expected acr-cfg reject for ", concat(label, concat("): ", format_sexp(r)))));
    }
}

/// Assert that condition cond-p holds, otherwise abort selftest with msg.
// local
fn xa_acr_st_assert(cond_p: Val, msg: Val) -> Val {
    if al_truthy(&(cond_p)) {
        true
    } else {
        panic!("{}", concat("acr-pass-selftest FAILED: ", msg));
    }
}

/// Verify inline 2-instruction x86-64 preemption fast-path acceptance (GS + tc-r15) and fail-closed mutation rejection.
// local
// !caps: !try
fn xa_acr_st_inline_poll_cases() -> Val {
    let gs_b = xa_acr_inline_dec_bytes_gs();
    let r15_b = xa_acr_inline_dec_bytes_r15();
    let bad_off_b = bytes_concat(vec![bytes_u32(746801253), bytes_byte(37), bytes_u32(122888), bytes_byte(1)]);
    let bad_imm_b = bytes_concat(vec![bytes_u32(746801253), bytes_byte(37), bytes_u32(122880), bytes_byte(0)]);
    let loop_src = vec![
        vec![0, "xfn_ip_ok"],
        vec![9, "rt_acr_poll"],
        vec![0, ".Lhdr"],
        vec![9, "rt_acr_poll"],
        vec![12, 7, 8],
        vec![10, 7, 0],
        vec![5, "ne", ".Lhdr"],
        vec![21]
    ];
    let gs_ir = xa_acr_inline_poll_x64(loop_src, "ip_ok", None);
    let r15_ir = xa_acr_inline_poll_x64(loop_src, "ip_ok_r15", true);
    let gs_v = xa_acr_verify_post_ra_cfg_norm("ip_ok", gs_ir, None, None);
    let r15_v = xa_acr_verify_post_ra_cfg_norm("ip_ok_r15", r15_ir, None, true);
    xa_acr_st_assert(al_eq(head(gs_v), true), "valid GS inline poll loop rejected");
    xa_acr_st_assert(al_eq(head(r15_v), true), "valid tc-r15 inline poll loop rejected");
    xa_acr_st_expect_cfg_err_mode("inline-r15-loop-in-gs-mode", "ip_r15_gs", r15_ir, None);
    xa_acr_st_expect_cfg_err_mode("inline-gs-loop-in-r15-mode", "ip_gs_r15", gs_ir, true);
    xa_acr_st_expect_cfg_err_mode("inline-r15-tail-in-gs-mode", "ip_r15_t_gs", vec![
        vec![0, "xfn_ip_rg"],
        vec![48, r15_b],
        vec![5, "le", ".Lacr_p_0"],
        vec![0, ".Lacr_pr_0"],
        vec![7, "xfn_other"],
        vec![0, ".Lacr_p_0"],
        vec![9, "rt_acr_poll_slow"],
        vec![7, ".Lacr_pr_0"]
    ], None);
    xa_acr_st_expect_cfg_err_mode("inline-gs-tail-in-r15-mode", "ip_gs_t_r15", vec![
        vec![0, "xfn_ip_gr"],
        vec![48, gs_b],
        vec![5, "le", ".Lacr_p_0"],
        vec![0, ".Lacr_pr_0"],
        vec![7, "xfn_other"],
        vec![0, ".Lacr_p_0"],
        vec![9, "rt_acr_poll_slow"],
        vec![7, ".Lacr_pr_0"]
    ], true);
    xa_acr_st_expect_cfg_err("inline-missing-dec", "ip_no_dec", vec![
        vec![0, "xfn_ip_nd"],
        vec![5, "le", ".Lacr_p_0"],
        vec![0, ".Lacr_pr_0"],
        vec![7, "xfn_other"],
        vec![0, ".Lacr_p_0"],
        vec![9, "rt_acr_poll_slow"],
        vec![7, ".Lacr_pr_0"]
    ]);
    xa_acr_st_expect_cfg_err("inline-wrong-off", "ip_bad_off", vec![
        vec![0, "xfn_ip_bo"],
        vec![48, bad_off_b],
        vec![5, "le", ".Lacr_p_0"],
        vec![0, ".Lacr_pr_0"],
        vec![7, "xfn_other"],
        vec![0, ".Lacr_p_0"],
        vec![9, "rt_acr_poll_slow"],
        vec![7, ".Lacr_pr_0"]
    ]);
    xa_acr_st_expect_cfg_err("inline-wrong-imm", "ip_bad_imm", vec![
        vec![0, "xfn_ip_bi"],
        vec![48, bad_imm_b],
        vec![5, "le", ".Lacr_p_0"],
        vec![0, ".Lacr_pr_0"],
        vec![7, "xfn_other"],
        vec![0, ".Lacr_p_0"],
        vec![9, "rt_acr_poll_slow"],
        vec![7, ".Lacr_pr_0"]
    ]);
    xa_acr_st_expect_cfg_err("inline-wrong-cc", "ip_bad_cc", vec![
        vec![0, "xfn_ip_cc"],
        vec![48, gs_b],
        vec![5, "l", ".Lacr_p_0"],
        vec![0, ".Lacr_pr_0"],
        vec![7, "xfn_other"],
        vec![0, ".Lacr_p_0"],
        vec![9, "rt_acr_poll_slow"],
        vec![7, ".Lacr_pr_0"]
    ]);
    xa_acr_st_expect_cfg_err("inline-wrong-callee", "ip_bad_callee", vec![
        vec![0, "xfn_ip_cal"],
        vec![48, gs_b],
        vec![5, "le", ".Lacr_p_0"],
        vec![0, ".Lacr_pr_0"],
        vec![7, "xfn_other"],
        vec![0, ".Lacr_p_0"],
        vec![9, "rt_acr_self"],
        vec![7, ".Lacr_pr_0"]
    ]);
    xa_acr_st_expect_cfg_err("inline-missing-resume-jmp", "ip_no_jmp", vec![
        vec![0, "xfn_ip_nj"],
        vec![48, gs_b],
        vec![5, "le", ".Lacr_p_0"],
        vec![0, ".Lacr_pr_0"],
        vec![7, "xfn_other"],
        vec![0, ".Lacr_p_0"],
        vec![9, "rt_acr_poll_slow"],
        vec![21]
    ]);
    xa_acr_st_expect_cfg_err("inline-wrong-resume-target", "ip_bad_res", vec![
        vec![0, "xfn_ip_br"],
        vec![48, gs_b],
        vec![5, "le", ".Lacr_p_0"],
        vec![0, ".Lacr_pr_0"],
        vec![7, "xfn_other"],
        vec![0, ".Lacr_p_0"],
        vec![9, "rt_acr_poll_slow"],
        vec![7, ".Lacr_other"],
        vec![0, ".Lacr_other"],
        vec![21]
    ]);
    xa_acr_st_expect_cfg_err("inline-dup-cold-lbl", "ip_dup_cold", vec![
        vec![0, "xfn_ip_dc"],
        vec![48, gs_b],
        vec![5, "le", ".Lacr_p_0"],
        vec![0, ".Lacr_pr_0"],
        vec![7, "xfn_other"],
        vec![0, ".Lacr_p_0"],
        vec![9, "rt_acr_poll_slow"],
        vec![7, ".Lacr_pr_0"],
        vec![0, ".Lacr_p_0"],
        vec![21]
    ]);
    xa_acr_st_expect_cfg_err("inline-loop-bad-cc", "ip_loop_cc", vec![
        vec![0, "xfn_ip_lc"],
        vec![9, "rt_acr_poll"],
        vec![0, ".Lhdr"],
        vec![48, gs_b],
        vec![5, "l", ".Lacr_p_1"],
        vec![0, ".Lacr_pr_1"],
        vec![12, 7, 8],
        vec![5, "ne", ".Lhdr"],
        vec![21],
        vec![0, ".Lacr_p_1"],
        vec![9, "rt_acr_poll_slow"],
        vec![7, ".Lacr_pr_1"]
    ])
}

