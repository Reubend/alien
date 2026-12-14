# [Alien pure view (python) | 85 fns, 0 structs | 10 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Construct a checked P0 optional runtime manifest record bundling trusted forms, signatures,
# bridges, handwritten assembly stubs, static data IR, declared data labels, and relocations.
def xa_acr_mk_manifest(name, rt_forms, expected_sigs, bridge_map, extra_asm_ir, asm_roots, extra_data_ir, data_labels, reloc_targets):
    return [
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

# Return the manifest identifier string.
def xa_acr_man_name(m):
    return nth(0, m)

# Return the manifest's trusted Alien-S v2 (data ...) and (routine ...) forms.
def xa_acr_man_rt_forms(m):
    return nth(1, m)

# Return the manifest's exact-signature allowlist entries: ((name param-types ret-types) ...).
def xa_acr_man_expected_sigs(m):
    return nth(2, m)

# Return the manifest's user-to-runtime bridge entries: ((user-fn rt-target arity) ...).
def xa_acr_man_bridge_map(m):
    return nth(3, m)

# Return the manifest's forward x86-64 handwritten ASM IR list.
def xa_acr_man_extra_asm_ir(m):
    return nth(4, m)

# Return the manifest's declared handwritten ASM root entries: ((label param-types ret-types) ...).
def xa_acr_man_asm_roots(m):
    return nth(5, m)

# Return the manifest's forward x86-64 static .data IR list.
def xa_acr_man_extra_data_ir(m):
    return nth(6, m)

# Return the manifest's declared static .data label list.
def xa_acr_man_data_labels(m):
    return nth(7, m)

# Return the manifest's declared quad-label relocation target list.
def xa_acr_man_reloc_targets(m):
    return nth(8, m)

# Return (cons t val) for an internal validation success result.
def xa_acr_ok(v):
    return cons(True, v)

# Return (cons nil msg) for an internal fail-closed validation error.
def xa_acr_err(msg):
    return cons(None, msg)

# True iff a validation result succeeded.
def xa_acr_ok_p(r):
    return (pairp(r) and al_bool((not (head(r) is None))))

# Extract parameter type strings from parsed Alien-S v2 parameter descriptors ((nm ty nil) ...).
def xa_acr_param_types(params, acc):
    if (params is None):
        return reverse(acc)
    else:
        return xa_acr_param_types(tail(params), cons(nth(1, head(params)), acc))

# True iff every element of a type-name list equals "val".
def xa_acr_all_val_types_p(tys):
    if (tys is None):
        return True
    elif (not al_equal(head(tys), "val")):
        return None
    else:
        return xa_acr_all_val_types_p(tail(tys))

# Collect (entry ...) alias strings from parsed Alien-S v2 routine attrs.
def xa_acr_collect_entry_aliases(attrs, acc):
    if (attrs is None):
        return reverse(acc)
    else:
        a = head(attrs)
        if (pairp(a) and al_equal(head(a), "entry")):
            return xa_acr_collect_entry_aliases(tail(attrs), xa_rev_prepend(tail(a), acc))
        else:
            return xa_acr_collect_entry_aliases(tail(attrs), acc)

# Merge all key-value pairs from map src into map dst (tail-recursive over src keys).
def xa_acr_merge_map_keys(ks, src, dst):
    if (ks is None):
        return dst
    else:
        k = head(ks)
        hit = xa_sb_get(k, src)
        return xa_acr_merge_map_keys(tail(ks), src, (dst if (hit is None) else xa_sb_put(k, tail(hit), dst)))

# Merge map src onto map dst, overwriting matching keys.
def xa_acr_merge_map(src, dst):
    return xa_acr_merge_map_keys(map_keys(src), src, dst)

# Collect label names from stock AIR (data ...) records into a membership map.
def xa_acr_collect_air_data_names(items, acc):
    if (items is None):
        return acc
    else:
        return xa_acr_collect_air_data_names(tail(items), xa_sb_put(nth(0, head(items)), True, acc))

# Build the complete set of stock .data and AIR (data ...) labels to prevent collisions.
# local
def xa_acr_stock_data_names_from(items):
    return xa_acr_collect_air_data_names(items, xa_air_m4b_collect_data_lbls(xa_air_m4b_rt_data_opts(None, None), {}))

# Index trusted stock symbols once and pass the same snapshot to validation and runtime lowering.
# Returns (validation-result . stock-raw), so no caller can supply a competing stock symbol set.
def xa_acr_prepare_manifest(man):
    stock_raw = xa_air_rt_full_raw_and_lbl_map()
    return cons(xa_acr_validate_manifest_with_stock(man, stock_raw), stock_raw)

# Validate a standalone optional runtime manifest using the compiler's bundled stock runtime.
def xa_acr_validate_manifest(man):
    return head(xa_acr_prepare_manifest(man))

# Index expected signature allowlist ((name ptypes rtypes) ...) into a map; fail closed on duplicates.
def xa_acr_index_expected_sigs(xs, seen):
    if (xs is None):
        return xa_acr_ok(seen)
    else:
        it = head(xs)
        if (not (pairp(it) and
            al_truthy(xa_air_proper_list_p(it)) and
            al_num_eq(xa_list_len(it), 3) and
            stringp(nth(0, it)))):
            return xa_acr_err("acr-manifest: malformed expected-sigs entry")
        else:
            nm = nth(0, it)
            if (not (xa_sb_get(nm, seen) is None)):
                return xa_acr_err(("acr-manifest: duplicate expected signature for " + nm))
            else:
                return xa_acr_index_expected_sigs(tail(xs), xa_sb_put(nm, cons(nth(1, it), nth(2, it)), seen))

# Scan normalized x86-64 IR instructions for (label name) [opcode 0] and (quad-label name) [opcode 47].
# Returns (cons label-map reloc-list) or (xa-acr-err ...) on duplicate label definitions.
def xa_acr_scan_asm_ir(insts, lbls, relocs):
    if (insts is None):
        return xa_acr_ok(cons(lbls, reverse(relocs)))
    else:
        ins = head(insts)
        op = (head(ins) if pairp(ins) else -1)
        if (numberp(op) and al_num_eq(op, 0)):
            nm = nth(1, ins)
            if (not stringp(nm)):
                return xa_acr_err("acr-manifest: non-string label in IR")
            elif (not (xa_sb_get(nm, lbls) is None)):
                return xa_acr_err(("acr-manifest: duplicate IR label " + nm))
            else:
                return xa_acr_scan_asm_ir(tail(insts), xa_sb_put(nm, True, lbls), relocs)
        elif (numberp(op) and al_num_eq(op, 47)):
            tgt = nth(1, ins)
            if (not stringp(tgt)):
                return xa_acr_err("acr-manifest: non-string quad-label target in IR")
            else:
                return xa_acr_scan_asm_ir(tail(insts), lbls, cons(tgt, relocs))
        else:
            return xa_acr_scan_asm_ir(tail(insts), lbls, relocs)

# Register and validate (entry ...) aliases for one optional routine against stock and seen sets.
def xa_acr_val_aliases(aliases, arity, stock_rt, stock_data, opt_lbls, seen_syms):
    if (aliases is None):
        return xa_acr_ok(cons(opt_lbls, seen_syms))
    else:
        al = head(aliases)
        if (not stringp(al)):
            return xa_acr_err("acr-manifest: non-string entry alias")
        elif (not (xa_sb_get(al, stock_rt) is None)):
            return xa_acr_err(("acr-manifest: entry alias collides with stock routine " + al))
        elif (not (xa_sb_get(al, stock_data) is None)):
            return xa_acr_err(("acr-manifest: entry alias collides with stock data " + al))
        elif (not (xa_sb_get(al, seen_syms) is None)):
            return xa_acr_err(("acr-manifest: duplicate symbol/alias " + al))
        else:
            return xa_acr_val_aliases(tail(aliases), arity, stock_rt, stock_data, xa_sb_put(al, [al, None, arity], opt_lbls), xa_sb_put(al, True, seen_syms))

# Validate trusted Alien-S v2 (data ...) and (routine ...) forms against stock symbols and expected-sigs.
def xa_acr_val_rt_forms(forms, exp_sigs, stock_rt, stock_data, data_rev, rforms_rev, opt_sigs, opt_lbls, seen_syms, matched_sigs, rt_ptypes):
    if (forms is None):
        return xa_acr_ok([reverse(data_rev), reverse(rforms_rev), opt_sigs, opt_lbls, seen_syms, matched_sigs, rt_ptypes])
    else:
        f = head(forms)
        if (not (pairp(f) and al_truthy(xa_air_proper_list_p(f)))):
            return xa_acr_err("acr-manifest: malformed form in rt-forms")
        else:
            kw = xa_air_rt_kw_str(head(f))
            if al_equal(kw, "data"):
                dr = xa_air_parse_data(f)
                if al_truthy(xa_air_err_p(dr)):
                    return xa_acr_err(("acr-manifest: invalid data form: " + tail(dr)))
                else:
                    drec = tail(dr)
                    dnm = nth(0, drec)
                    if (not (xa_sb_get(dnm, stock_rt) is None)):
                        return xa_acr_err(("acr-manifest: AIR data collides with stock routine " + dnm))
                    elif (not (xa_sb_get(dnm, stock_data) is None)):
                        return xa_acr_err(("acr-manifest: AIR data collides with stock data " + dnm))
                    elif (not (xa_sb_get(dnm, seen_syms) is None)):
                        return xa_acr_err(("acr-manifest: duplicate AIR data symbol " + dnm))
                    else:
                        return xa_acr_val_rt_forms(tail(forms), exp_sigs, stock_rt, stock_data, cons(drec, data_rev), rforms_rev, opt_sigs, opt_lbls, xa_sb_put(dnm, True, seen_syms), matched_sigs, rt_ptypes)
            elif al_equal(kw, "routine"):
                hdr = xa_air_rt_parse_routine_hdr(f)
                nm = nth(0, hdr)
                params = nth(1, hdr)
                rets = nth(2, hdr)
                attrs = nth(3, hdr)
                ptypes = xa_acr_param_types(params, None)
                arity = xa_list_len(ptypes)
                aliases = xa_acr_collect_entry_aliases(attrs, None)
                ehit = xa_sb_get(nm, exp_sigs)
                if (not (xa_sb_get(nm, stock_rt) is None)):
                    return xa_acr_err(("acr-manifest: routine overrides stock symbol " + nm))
                elif (not (xa_sb_get(nm, stock_data) is None)):
                    return xa_acr_err(("acr-manifest: routine collides with stock data " + nm))
                elif (not (xa_sb_get(nm, seen_syms) is None)):
                    return xa_acr_err(("acr-manifest: duplicate routine " + nm))
                elif (ehit is None):
                    return xa_acr_err(("acr-manifest: routine not in signature allowlist: " + nm))
                elif ((not al_equal(ptypes, head(tail(ehit)))) or (not al_equal(rets, tail(tail(ehit))))):
                    return xa_acr_err(("acr-manifest: signature mismatch for routine " + nm))
                else:
                    opt_lbls1 = xa_sb_put(nm, [nm, None, arity], opt_lbls)
                    seen1 = xa_sb_put(nm, True, seen_syms)
                    ar = xa_acr_val_aliases(aliases, arity, stock_rt, stock_data, opt_lbls1, seen1)
                    if (not al_truthy(xa_acr_ok_p(ar))):
                        return ar
                    else:
                        return xa_acr_val_rt_forms(tail(forms), exp_sigs, stock_rt, stock_data, data_rev, cons(f, rforms_rev), xa_sb_put(nm, rets, opt_sigs), head(tail(ar)), tail(tail(ar)), xa_sb_put(nm, True, matched_sigs), xa_sb_put(nm, cons(ptypes, rets), rt_ptypes))
            else:
                return xa_acr_err(("acr-manifest: unsupported form kind in rt-forms: " + kw))

# Ensure every allowlisted entry in expected-sigs corresponded to an actual routine in rt-forms.
def xa_acr_check_all_sigs_matched(ks, matched):
    if (ks is None):
        return xa_acr_ok(True)
    elif (xa_sb_get(head(ks), matched) is None):
        return xa_acr_err(("acr-manifest: expected-sigs routine missing from rt-forms: " + head(ks)))
    else:
        return xa_acr_check_all_sigs_matched(tail(ks), matched)

# Ensure no label defined in extra-asm-ir collides with any stock runtime or stock data symbol.
def xa_acr_check_asm_no_stock_coll(ks, stock_rt, stock_data):
    if (ks is None):
        return xa_acr_ok(True)
    elif (al_equal(head(ks), "_start") or al_equal(head(ks), "xa_bss_base")):
        return xa_acr_err(("acr-manifest: reserved ELF label " + head(ks)))
    elif (not (xa_sb_get(head(ks), stock_rt) is None)):
        return xa_acr_err(("acr-manifest: extra-asm-ir label collides with stock routine " + head(ks)))
    elif (not (xa_sb_get(head(ks), stock_data) is None)):
        return xa_acr_err(("acr-manifest: extra-asm-ir label collides with stock data " + head(ks)))
    else:
        return xa_acr_check_asm_no_stock_coll(tail(ks), stock_rt, stock_data)

# Add every assembler definition to the combined text/data namespace, not only callable roots.
def xa_acr_join_asm_names(ks, seen):
    if (ks is None):
        return xa_acr_ok(seen)
    elif (not (xa_sb_get(head(ks), seen) is None)):
        return xa_acr_err(("acr-manifest: duplicate text/data label " + head(ks)))
    else:
        return xa_acr_join_asm_names(tail(ks), xa_sb_put(head(ks), True, seen))

# Validate declared handwritten ASM roots against normalized extra-asm-ir labels and stock symbols.
def xa_acr_val_asm_roots(roots, asm_lbls, stock_rt, stock_data, opt_sigs, opt_lbls, seen_syms):
    if (roots is None):
        return xa_acr_ok([opt_sigs, opt_lbls, seen_syms])
    else:
        it = head(roots)
        if (not (pairp(it) and
            al_truthy(xa_air_proper_list_p(it)) and
            al_num_eq(xa_list_len(it), 3) and
            stringp(nth(0, it)) and
            al_truthy(xa_air_proper_list_p(nth(1, it))) and
            al_truthy(xa_air_proper_list_p(nth(2, it))))):
            return xa_acr_err("acr-manifest: malformed asm-roots entry")
        else:
            nm = nth(0, it)
            arity = xa_list_len(nth(1, it))
            rets = nth(2, it)
            if (not (xa_sb_get(nm, stock_rt) is None)):
                return xa_acr_err(("acr-manifest: asm root collides with stock routine " + nm))
            elif (not (xa_sb_get(nm, stock_data) is None)):
                return xa_acr_err(("acr-manifest: asm root collides with stock data " + nm))
            elif (not (xa_sb_get(nm, seen_syms) is None)):
                return xa_acr_err(("acr-manifest: duplicate asm root " + nm))
            elif (xa_sb_get(nm, asm_lbls) is None):
                return xa_acr_err(("acr-manifest: asm root not defined in extra-asm-ir: " + nm))
            else:
                return xa_acr_val_asm_roots(tail(roots), asm_lbls, stock_rt, stock_data, xa_sb_put(nm, rets, opt_sigs), xa_sb_put(nm, [nm, None, arity], opt_lbls), xa_sb_put(nm, True, seen_syms))

# Validate declared static .data labels against extra-data-ir definitions and stock symbols.
def xa_acr_val_data_labels(dlbls, ir_lbls, stock_rt, stock_data, seen_syms, decl_map):
    if (dlbls is None):
        return xa_acr_ok(cons(seen_syms, decl_map))
    else:
        nm = head(dlbls)
        if (not stringp(nm)):
            return xa_acr_err("acr-manifest: non-string entry in data-labels")
        elif (al_equal(nm, "_start") or al_equal(nm, "xa_bss_base")):
            return xa_acr_err(("acr-manifest: reserved ELF label " + nm))
        elif (not (xa_sb_get(nm, stock_rt) is None)):
            return xa_acr_err(("acr-manifest: data label collides with stock routine " + nm))
        elif (not (xa_sb_get(nm, stock_data) is None)):
            return xa_acr_err(("acr-manifest: data label collides with stock data " + nm))
        elif (not (xa_sb_get(nm, seen_syms) is None)):
            return xa_acr_err(("acr-manifest: duplicate data label " + nm))
        elif (xa_sb_get(nm, ir_lbls) is None):
            return xa_acr_err(("acr-manifest: declared data label missing from extra-data-ir: " + nm))
        else:
            return xa_acr_val_data_labels(tail(dlbls), ir_lbls, stock_rt, stock_data, xa_sb_put(nm, True, seen_syms), xa_sb_put(nm, True, decl_map))

# Ensure every (label ...) emitted in extra-data-ir is explicitly listed in data-labels.
def xa_acr_check_no_undeclared_data_lbls(ks, decl_map):
    if (ks is None):
        return xa_acr_ok(True)
    elif (xa_sb_get(head(ks), decl_map) is None):
        return xa_acr_err(("acr-manifest: undeclared label in extra-data-ir: " + head(ks)))
    else:
        return xa_acr_check_no_undeclared_data_lbls(tail(ks), decl_map)

# Build a membership map of declared relocation targets and verify each resolves to a known optional symbol.
def xa_acr_val_reloc_targets(targets, known_syms, acc):
    if (targets is None):
        return xa_acr_ok(acc)
    else:
        tgt = head(targets)
        if (not stringp(tgt)):
            return xa_acr_err("acr-manifest: non-string relocation target")
        elif (xa_sb_get(tgt, known_syms) is None):
            return xa_acr_err(("acr-manifest: unresolved relocation target " + tgt))
        else:
            return xa_acr_val_reloc_targets(tail(targets), known_syms, xa_sb_put(tgt, True, acc))

# Ensure every (quad-label ...) found in extra-data-ir is declared in reloc-targets and resolves.
def xa_acr_check_ir_relocs(ir_relocs, decl_relocs, known_syms):
    if (ir_relocs is None):
        return xa_acr_ok(True)
    else:
        tgt = head(ir_relocs)
        if (xa_sb_get(tgt, decl_relocs) is None):
            return xa_acr_err(("acr-manifest: undeclared quad-label relocation in extra-data-ir: " + tgt))
        elif (xa_sb_get(tgt, known_syms) is None):
            return xa_acr_err(("acr-manifest: unresolved quad-label target in extra-data-ir: " + tgt))
        else:
            return xa_acr_check_ir_relocs(tail(ir_relocs), decl_relocs, known_syms)

# Validate bridge-map entries ((user-fn rt-target arity) ...) against optional routines only.
def xa_acr_val_bridge_map(bmap, rt_ptypes, seen_users):
    if (bmap is None):
        return xa_acr_ok(seen_users)
    else:
        it = head(bmap)
        if (not (pairp(it) and
            al_truthy(xa_air_proper_list_p(it)) and
            al_num_eq(xa_list_len(it), 3) and
            stringp(nth(0, it)) and
            stringp(nth(1, it)) and
            numberp(nth(2, it)))):
            return xa_acr_err("acr-manifest: malformed bridge-map entry")
        else:
            ufn = nth(0, it)
            rtgt = nth(1, it)
            arity = nth(2, it)
            rhit = xa_sb_get(rtgt, rt_ptypes)
            if (not (xa_sb_get(ufn, seen_users) is None)):
                return xa_acr_err(("acr-manifest: duplicate bridge user function " + ufn))
            elif (rhit is None):
                return xa_acr_err(("acr-manifest: bridge target is not an optional routine: " + rtgt))
            elif (not al_num_eq(xa_list_len(head(tail(rhit))), arity)):
                return xa_acr_err(("acr-manifest: bridge arity mismatch for " + ufn))
            elif (not al_truthy(xa_acr_all_val_types_p(head(tail(rhit))))):
                return xa_acr_err(("acr-manifest: bridge target must take val parameters: " + rtgt))
            elif (not al_equal(tail(tail(rhit)), ["val"])):
                return xa_acr_err(("acr-manifest: bridge target must return (val): " + rtgt))
            else:
                return xa_acr_val_bridge_map(tail(bmap), rt_ptypes, xa_sb_put(ufn, it, seen_users))

# Validate against stock labels and data indexed from the compiler's own bundled runtime.
# local
def xa_acr_validate_manifest_with_stock(man, stock_raw):
    if (not (pairp(man) and
        al_truthy(xa_air_proper_list_p(man)) and
        al_num_eq(xa_list_len(man), 9) and
        stringp(xa_acr_man_name(man)))):
        return xa_acr_err("acr-manifest: malformed manifest record")
    else:
        esr = xa_acr_index_expected_sigs(xa_acr_man_expected_sigs(man), {})
        if (not al_truthy(xa_acr_ok_p(esr))):
            return esr
        else:
            exp_sigs = tail(esr)
            stock_rt = xa_sb_put("_start", True, xa_sb_put("xa_bss_base", True, nth(3, stock_raw)))
            stock_data = xa_acr_stock_data_names_from(nth(0, stock_raw))
            rtr = xa_acr_val_rt_forms(xa_acr_man_rt_forms(man), exp_sigs, stock_rt, stock_data, None, None, {}, {}, {}, {}, {})
            if (not al_truthy(xa_acr_ok_p(rtr))):
                return rtr
            else:
                rtv = tail(rtr)
                opt_data = nth(0, rtv)
                opt_rforms = nth(1, rtv)
                opt_sigs0 = nth(2, rtv)
                opt_lbls0 = nth(3, rtv)
                seen0 = nth(4, rtv)
                matched_sigs = nth(5, rtv)
                rt_ptypes = nth(6, rtv)
                msr = xa_acr_check_all_sigs_matched(map_keys(exp_sigs), matched_sigs)
                if (not al_truthy(xa_acr_ok_p(msr))):
                    return msr
                else:
                    asm_norm = xa_norm_insts(xa_acr_man_extra_asm_ir(man))
                    asr = xa_acr_scan_asm_ir(asm_norm, {}, None)
                    if (not al_truthy(xa_acr_ok_p(asr))):
                        return asr
                    else:
                        asm_lbls = head(tail(asr))
                        asm_names = map_keys(asm_lbls)
                        acr = xa_acr_check_asm_no_stock_coll(asm_names, stock_rt, stock_data)
                        asj = xa_acr_join_asm_names(asm_names, seen0)
                        if (not (al_truthy(xa_acr_ok_p(acr)) and al_truthy(xa_acr_ok_p(asj)) and (tail(tail(asr)) is None))):
                            if (not al_truthy(xa_acr_ok_p(acr))):
                                return acr
                            elif (not al_truthy(xa_acr_ok_p(asj))):
                                return asj
                            else:
                                return xa_acr_err("acr-manifest: quad-label outside data")
                        else:
                            arr = xa_acr_val_asm_roots(xa_acr_man_asm_roots(man), asm_lbls, stock_rt, stock_data, opt_sigs0, opt_lbls0, seen0)
                            if (not al_truthy(xa_acr_ok_p(arr))):
                                return arr
                            else:
                                arv = tail(arr)
                                opt_sigs = nth(0, arv)
                                opt_lbls = nth(1, arv)
                                seen1 = tail(asj)
                                data_norm = xa_norm_insts(xa_acr_man_extra_data_ir(man))
                                dsr = xa_acr_scan_asm_ir(data_norm, {}, None)
                                if (not al_truthy(xa_acr_ok_p(dsr))):
                                    return dsr
                                else:
                                    ir_dlbls = head(tail(dsr))
                                    ir_relocs = tail(tail(dsr))
                                    dlr = xa_acr_val_data_labels(xa_acr_man_data_labels(man), ir_dlbls, stock_rt, stock_data, seen1, {})
                                    if (not al_truthy(xa_acr_ok_p(dlr))):
                                        return dlr
                                    else:
                                        seen2 = head(tail(dlr))
                                        decl_dlbls = tail(tail(dlr))
                                        udr = xa_acr_check_no_undeclared_data_lbls(map_keys(ir_dlbls), decl_dlbls)
                                        if (not al_truthy(xa_acr_ok_p(udr))):
                                            return udr
                                        else:
                                            rtr2 = xa_acr_val_reloc_targets(xa_acr_man_reloc_targets(man), seen2, {})
                                            if (not al_truthy(xa_acr_ok_p(rtr2))):
                                                return rtr2
                                            else:
                                                irr = xa_acr_check_ir_relocs(ir_relocs, tail(rtr2), seen2)
                                                if (not al_truthy(xa_acr_ok_p(irr))):
                                                    return irr
                                                else:
                                                    bmr = xa_acr_val_bridge_map(xa_acr_man_bridge_map(man), rt_ptypes, {})
                                                    if (not al_truthy(xa_acr_ok_p(bmr))):
                                                        return bmr
                                                    else:
                                                        return xa_acr_ok([opt_data, opt_rforms, opt_sigs, opt_lbls, asm_norm, data_norm, tail(bmr)])

# Index handwritten ASM root signatures into a map (name -> root-entry) for O(1) call-site lookup.
def xa_acr_index_asm_roots(roots, acc):
    if (roots is None):
        return acc
    else:
        return xa_acr_index_asm_roots(tail(roots), xa_sb_put(head(head(roots)), head(roots), acc))

# Check explicit native ABI argument types, including the exact count.
# local
def xa_acr_asm_args_match(args, types, table):
    if (args is None):
        return al_bool((types is None))
    elif (types is None):
        return None
    elif al_equal(xa_air_v_op_type(head(args), table), head(types)):
        return xa_acr_asm_args_match(tail(args), tail(types), table)
    else:
        return None

# AIR's built-in verifier does not enforce handwritten call.rt signatures.
# local
def xa_acr_asm_signature_ok(args, rets, table, roots_m):
    root = xa_sb_get_val(xa_air_v_callee_name(args), roots_m)
    return (
        True
        if (root is None)
        else (
            xa_acr_asm_args_match(tail(args), nth(1, root), table)
            if al_equal(nth(2, root), rets)
            else None
        )
    )

# Walk all instructions in one AIR-L block and fail closed on any ASM root signature mismatch.
# local
def xa_acr_check_asm_insts(is_, i, n, table, roots_m, pfx):
    if (i >= n):
        return True
    else:
        ins = xa_air_v_inst_at(is_, i)
        op = xa_air_inst_op(ins)
        if (al_truthy(xa_air_v_any_call_op_p(op)) and
            (not al_truthy(xa_acr_asm_signature_ok(xa_air_inst_args(ins), xa_acr_param_types(xa_air_inst_dsts(ins), None), table, roots_m)))):
            raise RuntimeError((pfx + (": ASM call signature mismatch: " + xa_air_v_callee_name(xa_air_inst_args(ins)))))
        else:
            return xa_acr_check_asm_insts(is_, al_wrap((i + 1)), n, table, roots_m, pfx)

# Tail calls use the enclosing ABI return type instead of lowered destinations.
# local
def xa_acr_check_asm_blocks(bs, i, n, table, rets, roots_m, pfx):
    if (i >= n):
        return True
    else:
        b = xa_air_v_blk_at(bs, i)
        is_ = xa_air_blk_insts(b)
        term = xa_air_blk_term(b)
        op = xa_air_term_op(term)
        xa_acr_check_asm_insts(is_, 0, xa_air_v_ninsts(is_), table, roots_m, pfx)
        if ((al_equal(op, "tailcall.rt") or al_equal(op, "tailcall") or al_equal(op, "tailcall.u")) and
            (not al_truthy(xa_acr_asm_signature_ok(xa_air_term_args(term), rets, table, roots_m)))):
            raise RuntimeError((pfx + (": ASM tailcall signature mismatch: " + xa_air_v_callee_name(xa_air_term_args(term)))))
        else:
            return xa_acr_check_asm_blocks(bs, al_wrap((i + 1)), n, table, rets, roots_m, pfx)

# Walk every lowered optional routine against the indexed handwritten ASM root map with error prefix pfx.
def xa_acr_check_asm_calls_m(fs, roots_m, pfx):
    if (fs is None):
        return True
    else:
        f = head(fs)
        bs = xa_air_fn_blocks(f)
        xa_acr_check_asm_blocks(bs, 0, xa_air_v_nblks(bs), xa_air_fn_valtbl(f), xa_air_fn_rets(f), roots_m, pfx)
        return xa_acr_check_asm_calls_m(tail(fs), roots_m, pfx)

# Check all handwritten call boundaries before emitting native code.
def xa_acr_check_asm_calls(fs, roots):
    return xa_acr_check_asm_calls_m(fs, xa_acr_index_asm_roots(roots, {}), "acr-adapter")

# Match one normalized 6-instruction xa-rt-data-bclo record at the head of xs; returns (list clbl flbl tail) or nil.
# local
def xa_acr_data_bclo_at_p(xs):
    if ((xs is None) or (tail(xs) is None) or (tail(tail(xs)) is None)):
        return None
    else:
        i0 = head(xs)
        xs1 = tail(xs)
        i1 = head(xs1)
        xs2 = tail(xs1)
        i2 = head(xs2)
        xs3 = tail(xs2)
        if (pairp(i0) and
            al_num_eq(head(i0), 0) and
            stringp(nth(1, i0)) and
            pairp(i1) and
            al_num_eq(head(i1), 46) and
            al_equal(nth(1, i1), 10272) and
            pairp(i2) and
            al_num_eq(head(i2), 47) and
            stringp(nth(1, i2)) and
            pairp(xs3) and
            pairp(tail(xs3)) and
            pairp(tail(tail(xs3)))):
            i3 = head(xs3)
            xs4 = tail(xs3)
            i4 = head(xs4)
            xs5 = tail(xs4)
            i5 = head(xs5)
            if (pairp(i3) and
                al_num_eq(head(i3), 46) and
                pairp(i4) and
                al_num_eq(head(i4), 46) and
                al_equal(nth(1, i4), 0) and
                pairp(i5) and
                al_num_eq(head(i5), 46) and
                al_equal(nth(1, i5), 7)):
                return [nth(1, i0), nth(1, i2), tail(xs5)]
            else:
                return None
        else:
            return None

# Scan normalized static .data IR into (cons bclo-target-map non-bclo-relocs) for optional runtime shaking.
# local
def xa_acr_scan_data_bclos(xs, bclo_m, extra_relocs):
    if (xs is None):
        return cons(bclo_m, extra_relocs)
    else:
        hit = xa_acr_data_bclo_at_p(xs)
        if (not (hit is None)):
            return xa_acr_scan_data_bclos(nth(2, hit), xa_sb_put(nth(0, hit), nth(1, hit), bclo_m), extra_relocs)
        else:
            ins = head(xs)
            return xa_acr_scan_data_bclos(tail(xs), bclo_m, (
                cons(nth(1, ins), extra_relocs)
                if (pairp(ins) and al_num_eq(head(ins), 47) and stringp(nth(1, ins)))
                else extra_relocs
            ))

# Keep all non-bclo static .data items and only bclo records whose target routine survived tree-shaking.
# local
def xa_acr_shake_data_norm(xs, visited, alias_m0, acc):
    if (xs is None):
        return reverse(acc)
    else:
        hit = xa_acr_data_bclo_at_p(xs)
        if (not (hit is None)):
            flbl = nth(1, hit)
            canon = xa_sb_get_val(flbl, alias_m0)
            keep = (True if (canon is None) else xa_sb_has_p(canon, visited))
            if al_truthy(keep):
                xs1 = tail(xs)
                xs2 = tail(xs1)
                xs3 = tail(xs2)
                xs4 = tail(xs3)
                xs5 = tail(xs4)
                return xa_acr_shake_data_norm(nth(2, hit), visited, alias_m0, cons(
                    head(xs5),
                    cons(head(xs4), cons(head(xs3), cons(head(xs2), cons(head(xs1), cons(head(xs), acc)))))
                ))
            else:
                return xa_acr_shake_data_norm(nth(2, hit), visited, alias_m0, acc)
        else:
            return xa_acr_shake_data_norm(tail(xs), visited, alias_m0, cons(head(xs), acc))

# Map each bclo label clbl in bclo-m to the canonical optional routine name of its target flbl.
# local
def xa_acr_add_bclo_aliases(ks, bclo_m, alias_m0, alias_m):
    if (ks is None):
        return alias_m
    else:
        clbl = head(ks)
        flbl = xa_sb_get_val(clbl, bclo_m)
        canon = (xa_sb_get_val(flbl, alias_m0) if stringp(flbl) else None)
        return xa_acr_add_bclo_aliases(tail(ks), bclo_m, alias_m0, (alias_m if (canon is None) else xa_sb_put(clbl, canon, alias_m)))

# Map every fn-lbl-map key (e.g. __acr_b_*) whose target routine is in alias-m0 to that canonical routine name.
# local
def xa_acr_add_fnlbl_aliases(ks, fn_lbl_map, alias_m0, alias_m):
    if (ks is None):
        return alias_m
    else:
        k = head(ks)
        ent = xa_sb_get_val(k, fn_lbl_map)
        rtgt = (nth(0, ent) if pairp(ent) else None)
        canon = (xa_sb_get_val(rtgt, alias_m0) if stringp(rtgt) else None)
        return xa_acr_add_fnlbl_aliases(tail(ks), fn_lbl_map, alias_m0, (alias_m if (canon is None) else xa_sb_put(k, canon, alias_m)))

# Collect all string label references from normalized x86-64 handwritten ASM IR (jcc, jmp, call, rip-rel, quad-label).
def xa_acr_scan_x64_asm_refs(insts, acc):
    if (insts is None):
        return acc
    else:
        ins = head(insts)
        op = (head(ins) if pairp(ins) else -1)
        if (al_num_eq(op, 5) or al_num_eq(op, 15) or al_num_eq(op, 16)):
            t2 = nth(2, ins)
            return xa_acr_scan_x64_asm_refs(tail(insts), (cons(t2, acc) if stringp(t2) else acc))
        elif (al_num_eq(op, 7) or al_num_eq(op, 9) or al_num_eq(op, 17) or al_num_eq(op, 47)):
            t1 = nth(1, ins)
            return xa_acr_scan_x64_asm_refs(tail(insts), (cons(t1, acc) if stringp(t1) else acc))
        else:
            return xa_acr_scan_x64_asm_refs(tail(insts), acc)

# Collect all string label references from AArch64 handwritten ASM IR (branches, calls, adr, reloc words).
def xa_acr_scan_a64_asm_refs(insts, acc):
    if (insts is None):
        return acc
    else:
        ins = head(insts)
        op = (head(ins) if pairp(ins) else None)
        if (al_eq(op, sym("b")) or
            al_eq(op, sym("b-far")) or
            al_eq(op, sym("bl")) or
            al_eq(op, sym("u64-lbl")) or
            al_eq(op, sym("addr"))):
            t1 = nth(1, ins)
            return xa_acr_scan_a64_asm_refs(tail(insts), (cons(t1, acc) if stringp(t1) else acc))
        elif (al_eq(op, sym("bcond")) or
            al_eq(op, sym("bcond-far")) or
            al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("cbz-far")) or
            al_eq(op, sym("cbnz-far")) or
            al_eq(op, sym("adr-lbl")) or
            al_eq(op, sym("adr-lbl-add")) or
            al_eq(op, sym("adr-ldr-x"))):
            t2 = nth(2, ins)
            return xa_acr_scan_a64_asm_refs(tail(insts), (cons(t2, acc) if stringp(t2) else acc))
        elif (al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("tbz-far")) or
            al_eq(op, sym("tbnz-far")) or
            al_eq(op, sym("adr-str-x"))):
            t3 = nth(3, ins)
            return xa_acr_scan_a64_asm_refs(tail(insts), (cons(t3, acc) if stringp(t3) else acc))
        else:
            return xa_acr_scan_a64_asm_refs(tail(insts), acc)

# Preserve the original ISA/PAL impl chain, adding only the disabled ACR feature arms.
# stash-mode: 'open (object/--lib), 'none (closed binary with no recv-match), or 'tracked (closed binary with recv-match).
# local
def xa_acr_feature_target(target, node_p, reactor_p, stash_mode):
    if (al_truthy(node_p) and al_truthy(reactor_p) and al_eq(stash_mode, sym("tracked"))):
        return target
    else:
        td = (xa_tgt_lookup(target) if stringp(target) else target)
        chain = xa_air_rt_target_chain(target)
        r0 = (cons("acr-no-recv-stash", chain) if al_eq(stash_mode, sym("none")) else (cons("acr-open-stash", chain) if al_eq(stash_mode, sym("open")) else chain))
        r = (r0 if al_truthy(reactor_p) else cons("acr-no-reactor", r0))
        return [
            nth(0, td),
            nth(1, td),
            nth(2, td),
            nth(3, td),
            nth(4, td),
            nth(5, td),
            nth(6, td),
            (r if al_truthy(node_p) else cons("acr-no-node", r))
        ]

# Detect any visited routine from the reactor manifest, including UDP, Unix, signals and probe hooks.
# local
def xa_acr_reached_reactor_p(sigs, visited):
    return (
        al_or(
            xa_sb_has_p(head(head(sigs)), visited),
            lambda: xa_acr_reached_reactor_p(tail(sigs), visited)
        )
        if pairp(sigs)
        else None
    )

# Stock node builtin labels may also be roots (e.g. address-taken aliases).
# local
def xa_acr_stock_node_ref_p(refs):
    return (
        (
            True
            if al_equal(head(refs), "rt_b_node_listen")
            else (
                True
                if al_equal(head(refs), "rt_b_node_connect")
                else (
                    True
                    if al_equal(head(refs), "rt_clo_node_listen")
                    else (True if al_equal(head(refs), "rt_clo_node_connect") else xa_acr_stock_node_ref_p(tail(refs)))
                )
            )
        )
        if pairp(refs)
        else None
    )

# Return true iff refs contains string name nm.
def xa_acr_refs_has_p(nm, refs):
    return (
        (True if al_equal(head(refs), nm) else xa_acr_refs_has_p(nm, tail(refs)))
        if pairp(refs)
        else None
    )

# Remove stock rt_b_recv_stash_{put,take} from refs when a closed ACR executable links its own TC+122968 wrappers.
def xa_acr_drop_stash_refs(refs, acc):
    if (refs is None):
        return reverse(acc)
    else:
        x = head(refs)
        return xa_acr_drop_stash_refs(tail(refs), (
            acc
            if (al_equal(x, "rt_b_recv_stash_put") or al_equal(x, "rt_b_recv_stash_take"))
            else cons(x, acc)
        ))

# Add rt_acr_recv_stash_{put,take} to optional roots whenever user code references stock rt_b_recv_stash_{put,take}.
def xa_acr_add_stash_opt_refs(u_refs, opt_refs):
    r1 = (
        cons("rt_acr_recv_stash_put", opt_refs)
        if al_truthy(xa_acr_refs_has_p("rt_b_recv_stash_put", u_refs))
        else opt_refs
    )
    if al_truthy(xa_acr_refs_has_p("rt_b_recv_stash_take", u_refs)):
        return cons("rt_acr_recv_stash_take", r1)
    else:
        return r1

# Recognize any node routine or remote registration endpoint, even without a node builtin root.
# local
def xa_acr_reached_node_p(names):
    return (
        al_or(
            xa_acr_p_starts_with_p(head(names), "rt_acr_node_"),
            lambda: (
                True
                if al_equal(head(names), "rt_acr_rmon_add")
                else (True if al_equal(head(names), "rt_acr_rwatch_attach") else xa_acr_reached_node_p(tail(names)))
            )
        )
        if pairp(names)
        else None
    )

# Probe the closed call graph without passive scheduler/actor hooks. Re-enable features reached by any
# independent root, then rescan for their newly exposed dependencies. Each feature can only be added.
# local
def xa_acr_feature_reach(roots, aliases, bodies, target, node_p, reactor_p, stash_mode):
    td = xa_acr_feature_target(target, node_p, reactor_p, stash_mode)
    seen = xa_air_rt_raw_worklist(roots, {}, aliases, bodies, td, {})
    node1 = (node_p if al_truthy(node_p) else xa_acr_reached_node_p(map_keys(seen)))
    reactor1 = (
        reactor_p
        if al_truthy(reactor_p)
        else (node1 if al_truthy(node1) else xa_acr_reached_reactor_p(xa_acr_reactor_expected_sigs(), seen))
    )
    if (al_equal(node1, node_p) and al_equal(reactor1, reactor_p)):
        return cons(seen, td)
    else:
        return xa_acr_feature_reach(roots, aliases, bodies, target, node1, reactor1, stash_mode)

# Index reactor syscall stubs as graph leaves, so unused assembly does not escape AIR pruning.
# local
def xa_acr_reactor_asm_leaves(roots, m):
    if (roots is None):
        return m
    else:
        nm = head(head(roots))
        return xa_acr_reactor_asm_leaves(tail(roots), xa_sb_put(nm, nm, m))

# Add the optional reactor syscall labels to the assembly leaf map.
# local
def xa_acr_optional_asm_leaves(m):
    return xa_acr_reactor_asm_leaves(xa_acr_reactor_asm_roots(True), m)

# Omit unreferenced syscall stub bodies. The x86-64 sigreturn failure label is local to its stub.
# local
def xa_acr_prune_asm_leaves(ir, lbl_op, leaves, visited, keep, acc):
    if (ir is None):
        return reverse(acc)
    else:
        ins = head(ir)
        label = (nth(1, ins) if al_equal(head(ins), lbl_op) else None)
        keep1 = (keep if ((label is None) or al_equal(label, "rt_acr_signal_return_failed")) else (xa_sb_has_p(label, visited) if al_truthy(xa_sb_has_p(label, leaves)) else True))
        return xa_acr_prune_asm_leaves(tail(ir), lbl_op, leaves, visited, keep1, (cons(ins, acc) if al_truthy(keep1) else acc))

# Closed ELF images retain only reachable optional syscall stubs.
def xa_acr_shake_asm(ir, lbl_op, shaken):
    return xa_acr_prune_asm_leaves(ir, lbl_op, xa_acr_optional_asm_leaves({}), nth(2, shaken), True, None)

# Pre-shake optional ACR routines and builtin closure records from lowered AIR, ASM and relocations.
# Return (kept-rforms kept-data-norm visited optional-target); stock lowering keeps its original target.
def xa_acr_shake_opt_bundle(opt_rforms, data_norm, asm_refs, user_refs, fn_lbl_map, target):
    ds = xa_acr_scan_data_bclos(data_norm, {}, None)
    bclo_m = head(ds)
    extra_relocs = tail(ds)
    maps = xa_air_rt_raw_build_maps_and_lbls(opt_rforms, {}, {}, {}, None, {})
    body_m = nth(0, maps)
    alias_m0 = nth(1, maps)
    alias_m1 = xa_acr_add_bclo_aliases(map_keys(bclo_m), bclo_m, alias_m0, alias_m0)
    alias_m = xa_acr_optional_asm_leaves(xa_acr_add_fnlbl_aliases(map_keys(fn_lbl_map), fn_lbl_map, alias_m0, alias_m1))
    wl0 = xa_rev_prepend(asm_refs, xa_rev_prepend(extra_relocs, user_refs))
    node_p = (True if pairp(target) else xa_acr_stock_node_ref_p(wl0))
    stash_mode = (sym("open") if pairp(target) else (sym("tracked") if (al_truthy(xa_acr_refs_has_p("rt_b_recv_stash_put", wl0)) or
        al_truthy(xa_acr_refs_has_p("rt_b_recv_stash_take", wl0))) else sym("none")))
    reach = xa_acr_feature_reach(wl0, alias_m, body_m, target, node_p, node_p, stash_mode)
    visited = head(reach)
    kept_rforms = xa_air_rt_raw_filter_forms(opt_rforms, visited, None)
    kept_data = xa_acr_shake_data_norm(data_norm, visited, alias_m0, None)
    return [kept_rforms, kept_data, visited, tail(reach)]

# Handwritten x86-64 leaf stub rt_acr_probe_stub(a: i64 in rdi, b: i64 in rsi) -> (a * 3) + b + 7.
def xa_acr_p0_stub_ir():
    return reverse(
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

# Private P0 static .data IR with scalar word, mutable state, data-to-data relocs, and data-to-code reloc.
def xa_acr_p0_data_ir():
    return reverse(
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

# Trusted bundled Alien-S v2 P0 fixture forms proving live lowering, AIR data, static relocs, and ASM dispatch.
def xa_acr_p0_rt_forms():
    return [
        [sym("data"), "acr_d_probe_bytes", "raw", [66, 69, 65, 77, 48]],
        [
            sym("routine"),
            "rt_acr_probe_helper",
            [[sym("x"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tbl"), sym("i64"), [sym("sym-addr"), "acr_probe_table"]],
                    [sym("magic_p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tbl")], 0]],
                    [sym("state_p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tbl")], 8]],
                    [sym("stub_p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tbl")], 16]],
                    [sym("stub_sym"), sym("i64"), [sym("sym-addr"), "rt_acr_probe_stub"]],
                    [sym("magic"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("magic_p")], 0]],
                    [sym("old_s"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("state_p")], 0]],
                    [sym("bp"), sym("i64"), [sym("val->i64"), [sym("data"), "acr_d_probe_bytes"]]],
                    [
                        sym("b0"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("bp")], 0]]
                    ],
                    [
                        sym("b4"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("bp")], 4]]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), sym("magic"), 322420463],
                        [sym("!="), sym("stub_p"), sym("stub_sym")],
                        [sym("!="), sym("b0"), 66],
                        [sym("!="), sym("b4"), 48]
                    ],
                    [sym("ret"), -1]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("state_p")], 0, [sym("+"), sym("old_s"), sym("x")]],
                [
                    sym("let"),
                    [[sym("stub_res"), sym("i64"), [sym("call"), "rt_acr_probe_stub", sym("x"), sym("old_s")]]],
                    [sym("ret"), [sym("+"), [sym("+"), sym("stub_res"), sym("old_s")], sym("x")]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_probe_entry",
            [[sym("arg"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), [sym("entry"), "rt_acr_probe_alias"]],
            [
                sym("let*"),
                [
                    [sym("raw_x"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("arg")], 3]],
                    [sym("res"), sym("i64"), [sym("call"), "rt_acr_probe_helper", sym("raw_x")]]
                ],
                [sym("ret"), [sym("i64->val"), [sym("shl"), sym("res"), 3]]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_probe_read_state",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("sp"), sym("i64"), [sym("sym-addr"), "acr_probe_state"]],
                    [sym("v"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0]]
                ],
                [sym("ret"), [sym("i64->val"), [sym("shl"), sym("v"), 3]]]
            ]
        ]
    ]

# Exact-signature allowlist matching xa-acr-p0-rt-forms.
def xa_acr_p0_expected_sigs():
    return [
        ["rt_acr_probe_helper", ["i64"], ["i64"]],
        ["rt_acr_probe_entry", ["val"], ["val"]],
        ["rt_acr_probe_read_state", None, ["val"]]
    ]

# Construct the checked P0 synthetic fixture manifest.
def xa_acr_p0_manifest():
    return xa_acr_mk_manifest("xa_acr_p0_probe", xa_acr_p0_rt_forms(), xa_acr_p0_expected_sigs(), [["acr-probe-step", "rt_acr_probe_entry", 1], ["acr-probe-state", "rt_acr_probe_read_state", 0]], xa_acr_p0_stub_ir(), [["rt_acr_probe_stub", ["i64", "i64"], ["i64"]]], xa_acr_p0_data_ir(), ["acr_probe_magic", "acr_probe_state", "acr_probe_table"], ["acr_probe_magic", "acr_probe_state", "rt_acr_probe_stub"])

# True iff f is exactly lib/acr_qos.aln's compile-time stamp `(def- qos-build-flag-p () -> bool nil)`;
# a same-named definition with any other shape (another body, params, or return type) is left alone.
# local
def xa_acr_rt_qos_flag_def_p(f):
    return (
        al_equal(f, [sym("def-"), sym("qos-build-flag-p"), None, sym("->"), sym("bool"), None]) or
        al_equal(f, [sym("defun-local"), sym("qos-build-flag-p"), None, sym("->"), sym("bool"), None])
    )

# True iff f is the module-flattened top-level form of lib/acr_qos.aln's compile-time stamp
# (produced when Tier-1 macro caching or `--expand-macros` lowers `(module acr_qos ...)` ahead of codegen).
# local
def xa_acr_rt_qos_flat_flag_def_p(f):
    return (
        al_equal(f, [sym("defun-local"), sym("acr_qos/qos-build-flag-p"), None, sym("->"), sym("bool"), None]) or
        al_equal(f, [sym("def-"), sym("acr_qos/qos-build-flag-p"), None, sym("->"), sym("bool"), None])
    )

# Replace the stamp definition inside one module body; returns (cons hit-count new-body).
# local
def xa_acr_rt_qos_stamp_body(body, acc, hits):
    if (body is None):
        return cons(hits, reverse(acc))
    elif al_truthy(xa_acr_rt_qos_flag_def_p(head(body))):
        return xa_acr_rt_qos_stamp_body(tail(body), cons([head(head(body)), sym("qos-build-flag-p"), None, sym("->"), sym("bool"), True], acc), (hits + 1))
    else:
        return xa_acr_rt_qos_stamp_body(tail(body), cons(head(body), acc), hits)

# True iff f is the `(module acr_qos ...)` form.
# local
def xa_acr_rt_qos_module_p(f):
    return (
        pairp(f) and
        (al_eq(head(f), sym("module")) and (pairp(tail(f)) and al_eq(nth(1, f), sym("acr_qos"))))
    )

# Walk top-level forms, stamping the flag inside `(module acr_qos ...)` or its flattened top-level lowering;
# returns (cons hit-count forms).
# local
def xa_acr_rt_qos_stamp_loop(forms, acc, hits):
    if (forms is None):
        return cons(hits, reverse(acc))
    else:
        f = head(forms)
        if al_truthy(xa_acr_rt_qos_module_p(f)):
            r = xa_acr_rt_qos_stamp_body(tail(tail(f)), None, 0)
            return xa_acr_rt_qos_stamp_loop(tail(forms), cons(cons(sym("module"), cons(sym("acr_qos"), tail(r))), acc), (hits + head(r)))
        elif al_truthy(xa_acr_rt_qos_flat_flag_def_p(f)):
            return xa_acr_rt_qos_stamp_loop(tail(forms), cons([head(f), sym("acr_qos/qos-build-flag-p"), None, sym("->"), sym("bool"), True], acc), (hits + 1))
        else:
            return xa_acr_rt_qos_stamp_loop(tail(forms), cons(f, acc), hits)

# Stamp `--acr-rt-qos` into user forms: lib/acr_qos.aln's `qos-build-flag-p` becomes t. Programs
# that do not import acr_qos compile byte-identically to the stock ACR entry.
def xa_acr_rt_qos_stamp_forms(forms):
    return tail(xa_acr_rt_qos_stamp_loop(forms, None, 0))

# `--acr-rt-qos` variant of xa-acr-compile-elf-packed (x86-64, -O1, preemptive).
# !caps: (!jit !io !try)
def xa_acr_compile_elf_rt_qos_packed(forms):
    return xa_acr_compile_elf_packed(xa_acr_rt_qos_stamp_forms(forms))

# `--acr-rt-qos` variant of xa-acr-compile-elf-o2-packed (x86-64, -O2, preemptive).
# !caps: (!jit !io !try)
def xa_acr_compile_elf_o2_rt_qos_packed(forms):
    return xa_acr_compile_elf_o2_packed(xa_acr_rt_qos_stamp_forms(forms))

# `--acr-rt-qos` variant of xa-acr-compile-elf-coop-packed (x86-64, -O1, cooperative).
# !caps: (!jit !io !try)
def xa_acr_compile_elf_coop_rt_qos_packed(forms):
    return xa_acr_compile_elf_coop_packed(xa_acr_rt_qos_stamp_forms(forms))

# `--acr-rt-qos` variant of xa-acr-compile-a64-elf-packed (AArch64, -O1, preemptive).
# !caps: (!jit !io !try)
def xa_acr_compile_a64_elf_rt_qos_packed(forms):
    return xa_acr_compile_a64_elf_packed(xa_acr_rt_qos_stamp_forms(forms))

# `--acr-rt-qos` variant of xa-acr-compile-a64-elf-o2-packed (AArch64, -O2, preemptive).
# !caps: (!jit !io !try)
def xa_acr_compile_a64_elf_o2_rt_qos_packed(forms):
    return xa_acr_compile_a64_elf_o2_packed(xa_acr_rt_qos_stamp_forms(forms))

# `--acr-rt-qos` variant of xa-acr-compile-a64-elf-coop-packed (AArch64, -O1, cooperative).
# !caps: (!jit !io !try)
def xa_acr_compile_a64_elf_coop_rt_qos_packed(forms):
    return xa_acr_compile_a64_elf_coop_packed(xa_acr_rt_qos_stamp_forms(forms))

# Run xa-acr-verify-post-ra-cfg-norm with explicit TC-addressing mode r15-p and assert acr-cfg fails closed.
# local
# !caps: !try
def xa_acr_st_expect_cfg_err_mode(label, fn_name, ir, r15_p):
    r = xa_try((lambda : xa_acr_verify_post_ra_cfg_norm(fn_name, xa_norm_insts(ir), None, r15_p)))
    if (al_eq(al_at(r, 0), sym("err")) and al_truthy(xa_acr_p_starts_with_p(al_at(r, 1), "acr-cfg:"))):
        return True
    else:
        raise RuntimeError(("acr-pass-selftest FAILED (expected acr-cfg reject for " + (label + ("): " + format_sexp(r)))))

# Run xa-acr-verify-post-ra-cfg on a mutant IR list and assert that acr-cfg fails closed.
# local
# !caps: !try
def xa_acr_st_expect_cfg_err(label, fn_name, ir):
    return xa_acr_st_expect_cfg_err_jt(label, fn_name, ir, None)

# Run xa-acr-verify-post-ra-cfg-opts with jump-table map jm on a mutant IR list and assert that acr-cfg fails closed.
# local
# !caps: !try
def xa_acr_st_expect_cfg_err_jt(label, fn_name, ir, jm):
    r = xa_try((lambda : xa_acr_verify_post_ra_cfg_opts(fn_name, ir, jm)))
    if (al_eq(al_at(r, 0), sym("err")) and al_truthy(xa_acr_p_starts_with_p(al_at(r, 1), "acr-cfg:"))):
        return True
    else:
        raise RuntimeError(("acr-pass-selftest FAILED (expected acr-cfg reject for " + (label + ("): " + format_sexp(r)))))

# Assert that condition cond-p holds, otherwise abort selftest with msg.
# local
def xa_acr_st_assert(cond_p, msg):
    if al_truthy(cond_p):
        return True
    else:
        raise RuntimeError(("acr-pass-selftest FAILED: " + msg))

# Verify inline 2-instruction x86-64 preemption fast-path acceptance (GS + tc-r15) and fail-closed mutation rejection.
# local
# !caps: !try
def xa_acr_st_inline_poll_cases():
    gs_b = xa_acr_inline_dec_bytes_gs()
    r15_b = xa_acr_inline_dec_bytes_r15()
    bad_off_b = bytes_concat([bytes_u32(746801253), bytes_byte(37), bytes_u32(122888), bytes_byte(1)])
    bad_imm_b = bytes_concat([bytes_u32(746801253), bytes_byte(37), bytes_u32(122880), bytes_byte(0)])
    loop_src = [
        [0, "xfn_ip_ok"],
        [9, "rt_acr_poll"],
        [0, ".Lhdr"],
        [9, "rt_acr_poll"],
        [12, 7, 8],
        [10, 7, 0],
        [5, "ne", ".Lhdr"],
        [21]
    ]
    gs_ir = xa_acr_inline_poll_x64(loop_src, "ip_ok", None)
    r15_ir = xa_acr_inline_poll_x64(loop_src, "ip_ok_r15", True)
    gs_v = xa_acr_verify_post_ra_cfg_norm("ip_ok", gs_ir, None, None)
    r15_v = xa_acr_verify_post_ra_cfg_norm("ip_ok_r15", r15_ir, None, True)
    xa_acr_st_assert(al_eq(head(gs_v), True), "valid GS inline poll loop rejected")
    xa_acr_st_assert(al_eq(head(r15_v), True), "valid tc-r15 inline poll loop rejected")
    xa_acr_st_expect_cfg_err_mode("inline-r15-loop-in-gs-mode", "ip_r15_gs", r15_ir, None)
    xa_acr_st_expect_cfg_err_mode("inline-gs-loop-in-r15-mode", "ip_gs_r15", gs_ir, True)
    xa_acr_st_expect_cfg_err_mode("inline-r15-tail-in-gs-mode", "ip_r15_t_gs", [
        [0, "xfn_ip_rg"],
        [48, r15_b],
        [5, "le", ".Lacr_p_0"],
        [0, ".Lacr_pr_0"],
        [7, "xfn_other"],
        [0, ".Lacr_p_0"],
        [9, "rt_acr_poll_slow"],
        [7, ".Lacr_pr_0"]
    ], None)
    xa_acr_st_expect_cfg_err_mode("inline-gs-tail-in-r15-mode", "ip_gs_t_r15", [
        [0, "xfn_ip_gr"],
        [48, gs_b],
        [5, "le", ".Lacr_p_0"],
        [0, ".Lacr_pr_0"],
        [7, "xfn_other"],
        [0, ".Lacr_p_0"],
        [9, "rt_acr_poll_slow"],
        [7, ".Lacr_pr_0"]
    ], True)
    xa_acr_st_expect_cfg_err("inline-missing-dec", "ip_no_dec", [
        [0, "xfn_ip_nd"],
        [5, "le", ".Lacr_p_0"],
        [0, ".Lacr_pr_0"],
        [7, "xfn_other"],
        [0, ".Lacr_p_0"],
        [9, "rt_acr_poll_slow"],
        [7, ".Lacr_pr_0"]
    ])
    xa_acr_st_expect_cfg_err("inline-wrong-off", "ip_bad_off", [
        [0, "xfn_ip_bo"],
        [48, bad_off_b],
        [5, "le", ".Lacr_p_0"],
        [0, ".Lacr_pr_0"],
        [7, "xfn_other"],
        [0, ".Lacr_p_0"],
        [9, "rt_acr_poll_slow"],
        [7, ".Lacr_pr_0"]
    ])
    xa_acr_st_expect_cfg_err("inline-wrong-imm", "ip_bad_imm", [
        [0, "xfn_ip_bi"],
        [48, bad_imm_b],
        [5, "le", ".Lacr_p_0"],
        [0, ".Lacr_pr_0"],
        [7, "xfn_other"],
        [0, ".Lacr_p_0"],
        [9, "rt_acr_poll_slow"],
        [7, ".Lacr_pr_0"]
    ])
    xa_acr_st_expect_cfg_err("inline-wrong-cc", "ip_bad_cc", [
        [0, "xfn_ip_cc"],
        [48, gs_b],
        [5, "l", ".Lacr_p_0"],
        [0, ".Lacr_pr_0"],
        [7, "xfn_other"],
        [0, ".Lacr_p_0"],
        [9, "rt_acr_poll_slow"],
        [7, ".Lacr_pr_0"]
    ])
    xa_acr_st_expect_cfg_err("inline-wrong-callee", "ip_bad_callee", [
        [0, "xfn_ip_cal"],
        [48, gs_b],
        [5, "le", ".Lacr_p_0"],
        [0, ".Lacr_pr_0"],
        [7, "xfn_other"],
        [0, ".Lacr_p_0"],
        [9, "rt_acr_self"],
        [7, ".Lacr_pr_0"]
    ])
    xa_acr_st_expect_cfg_err("inline-missing-resume-jmp", "ip_no_jmp", [
        [0, "xfn_ip_nj"],
        [48, gs_b],
        [5, "le", ".Lacr_p_0"],
        [0, ".Lacr_pr_0"],
        [7, "xfn_other"],
        [0, ".Lacr_p_0"],
        [9, "rt_acr_poll_slow"],
        [21]
    ])
    xa_acr_st_expect_cfg_err("inline-wrong-resume-target", "ip_bad_res", [
        [0, "xfn_ip_br"],
        [48, gs_b],
        [5, "le", ".Lacr_p_0"],
        [0, ".Lacr_pr_0"],
        [7, "xfn_other"],
        [0, ".Lacr_p_0"],
        [9, "rt_acr_poll_slow"],
        [7, ".Lacr_other"],
        [0, ".Lacr_other"],
        [21]
    ])
    xa_acr_st_expect_cfg_err("inline-dup-cold-lbl", "ip_dup_cold", [
        [0, "xfn_ip_dc"],
        [48, gs_b],
        [5, "le", ".Lacr_p_0"],
        [0, ".Lacr_pr_0"],
        [7, "xfn_other"],
        [0, ".Lacr_p_0"],
        [9, "rt_acr_poll_slow"],
        [7, ".Lacr_pr_0"],
        [0, ".Lacr_p_0"],
        [21]
    ])
    return xa_acr_st_expect_cfg_err("inline-loop-bad-cc", "ip_loop_cc", [
        [0, "xfn_ip_lc"],
        [9, "rt_acr_poll"],
        [0, ".Lhdr"],
        [48, gs_b],
        [5, "l", ".Lacr_p_1"],
        [0, ".Lacr_pr_1"],
        [12, 7, 8],
        [5, "ne", ".Lhdr"],
        [21],
        [0, ".Lacr_p_1"],
        [9, "rt_acr_poll_slow"],
        [7, ".Lacr_pr_1"]
    ])

