# [Alien pure view (python) | 172 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Local index of an SSA value in the current function (error when unknown).
def xa_be_wasm_loc(name, fx):
    i = fx.get("loc").get(name)
    if (i is None):
        raise RuntimeError(("xa-be-wasm: unknown SSA value " + str(name) + " in " + str(fx.get("name"))))
    else:
        return i

# Tagged word of SSA value name when it is a rematerialized constant (xa-be-wasm-kconst-map), else nil.
def xa_be_wasm_kconst_of(name, fx):
    km = fx.get("kconst")
    if (km is None):
        return None
    else:
        return km.get(name)

# Wasm valtype of an SSA value's local.
def xa_be_wasm_lvt(name, fx):
    v = fx.get("lvt").get(name)
    if (v is None):
        return 126
    else:
        return v

# Convert the value on the wasm stack from valtype `from` to valtype `to` (bit-preserving moves).
def xa_be_wasm_conv(from_, to, acc):
    if al_num_eq(from_, to):
        return acc
    elif (al_num_eq(from_, 127) and al_num_eq(to, 126)):
        return cons(173, acc)
    elif (al_num_eq(from_, 126) and al_num_eq(to, 127)):
        return cons(167, acc)
    elif (al_num_eq(from_, 126) and al_num_eq(to, 124)):
        return cons(191, acc)
    elif (al_num_eq(from_, 124) and al_num_eq(to, 126)):
        return cons(189, acc)
    elif (al_num_eq(from_, 126) and al_num_eq(to, 125)):
        return cons(190, cons(167, acc))
    elif (al_num_eq(from_, 125) and al_num_eq(to, 126)):
        return cons(172, cons(188, acc))
    elif (al_num_eq(from_, 127) and al_num_eq(to, 125)):
        return cons(190, acc)
    elif (al_num_eq(from_, 125) and al_num_eq(to, 127)):
        return cons(188, acc)
    elif (al_num_eq(from_, 124) and al_num_eq(to, 125)):
        return cons(182, acc)
    elif (al_num_eq(from_, 125) and al_num_eq(to, 124)):
        return cons(187, acc)
    elif (al_num_eq(from_, 127) and al_num_eq(to, 124)):
        return cons(191, cons(173, acc))
    elif (al_num_eq(from_, 124) and al_num_eq(to, 127)):
        return cons(167, cons(189, acc))
    else:
        raise RuntimeError(("xa-be-wasm: unsupported value conversion " + str(from_) + " -> " + str(to)))

# Load an 8-byte cell at a data label (`i32.const addr; i64.load`).
def xa_be_wasm_load_cell(lbl, acc):
    return xa_obj_wasm_mem(41, 3, 0, xa_be_wasm_addr32(lbl, 0, acc))

# Decode an imm-f payload string into its IEEE-754 64-bit pattern.
def xa_be_wasm_fbits(a1):
    sp = xa_be_a64_float_special_bits(a1)
    if (not (sp is None)):
        return sp
    elif al_truthy(xa_air_hex_imm_p(a1)):
        return xa_be_a64_parse_hex_i64(a1)
    else:
        return xa_be_a64_f64_to_bits(f64(a1))

# Allocate a fresh data label with prefix through the cmod id counter, returning (lbl . mc).
def xa_be_wasm_new_lbl(pfx, mc):
    lp = xa_cmod_next_id(mc.get("cmod"))
    cm = tail(lp)
    return cons(xa_obj_sym(pfx, head(lp), cm), map_put(mc, "cmod", cm))

# Append one data IR record to the cmod data section held in mc.
def xa_be_wasm_emit_data(rec, mc):
    return map_put(mc, "cmod", xa_cmod_emit_data(rec, mc.get("cmod")))

# Push a boxed f64 constant (static 16-byte box object, tag 5) as an i64 val, deduplicated by raw bits.
def xa_be_wasm_static_f64_box(bits, mc, acc):
    fmap = mc.get("f64-lbls")
    hit = (None if (fmap is None) else fmap.get(bits))
    if (not (hit is None)):
        return cons(xa_be_wasm_addr64(hit, 5, acc), mc)
    else:
        lp = xa_be_wasm_new_lbl("xbw_df64_", mc)
        lbl = head(lp)
        mc1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_be_wasm_emit_data([46, bits], __th_4)
                                )(xa_be_wasm_emit_data([46, 4312], __th_3))
                        )(xa_be_wasm_emit_data([0, lbl], __th_2))
                )(xa_be_wasm_emit_data([50], __th_1))
        )(tail(lp))
        mc2 = (mc1 if (fmap is None) else map_put(mc1, "f64-lbls", map_put(fmap, bits, lbl)))
        return cons(xa_be_wasm_addr64(lbl, 5, acc), mc2)

# Push a static string object pointer (tag 2), using the empty-string singleton for "".
def xa_be_wasm_str_const(s, mc, acc):
    if al_num_eq(al_len(s), 0):
        return cons(xa_be_wasm_load_cell("rt_val_empty_str", acc), mc)
    else:
        pr = xa_cmod_intern_str(s, mc.get("cmod"))
        cm = tail(pr)
        lbl = xa_obj_sym("xstr_", head(pr), cm)
        return cons(xa_be_wasm_addr64(lbl, 2, acc), map_put(mc, "cmod", cm))

# Push an interned symbol value (loaded from its startup-initialized xsym_ slot, or rt_val_t for t).
def xa_be_wasm_sym_const(s, mc, acc):
    low = string_downcase(s)
    if al_equal(low, "t"):
        return cons(xa_be_wasm_load_cell("rt_val_t", acc), mc)
    else:
        pr = xa_cmod_intern_sym(low, mc.get("cmod"))
        cm = tail(pr)
        lbl = xa_obj_sym("xsym_", head(pr), cm)
        return cons(xa_be_wasm_load_cell(lbl, acc), map_put(mc, "cmod", cm))

# Push an integer as a tagged val: inline fixnum or a startup-parsed BigInt slot.
def xa_be_wasm_int_val(n, mc, acc):
    if al_truthy(xa_be_a64_fixnum_fits(n)):
        return cons(xa_obj_wasm_i64_const((n * 8), acc), mc)
    else:
        pr = xa_cmod_intern_big(number_to_string(n), mc.get("cmod"))
        cm = tail(pr)
        lbl = xa_obj_sym("xbig_", head(pr), cm)
        return cons(xa_be_wasm_load_cell(lbl, acc), map_put(mc, "cmod", cm))

# Push a static typed-vector object (u8/i32/i64) built from payload as a tagged val.
def xa_be_wasm_tvec_const(kind, payload, mc, acc):
    lp = xa_be_wasm_new_lbl("xbw_dtv_", mc)
    lbl = head(lp)
    xs = (None if (payload is None) else xa_be_a64_vec_to_list(payload))
    n = xa_list_len(xs)
    knum = (248 if al_equal(kind, "u8-vec") else (184 if al_equal(kind, "i32-vec") else 136))
    eb = (1 if al_equal(kind, "u8-vec") else (4 if al_equal(kind, "i32-vec") else 8))
    aligned = xa_be_a64_align_up((16 + (n * eb)), 8)
    hdr = (knum + (aligned * 256))
    mc1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: xa_be_wasm_emit_data([46, n], __th_4))(xa_be_wasm_emit_data([46, hdr], __th_3))
                    )(xa_be_wasm_emit_data([0, lbl], __th_2))
            )(xa_be_wasm_emit_data([50], __th_1))
    )(tail(lp))
    cm = mc1.get("cmod")
    cm2 = (xa_be_a64_emit_byte_list_data(xs, cm) if al_equal(kind, "u8-vec") else (xa_be_a64_emit_i32_list_data(xs, cm) if al_equal(kind, "i32-vec") else xa_be_a64_emit_i64_list_data(xs, cm)))
    return cons(xa_be_wasm_addr64(lbl, 5, acc), map_put(mc1, "cmod", cm2))

# Push the value of a (data LABEL) operand according to its data-map kind (port of the AArch64 kit's rules).
def xa_be_wasm_data_const(lbl, boxed, fx, mc, acc):
    dm = fx.get("dm")
    entry = (None if (dm is None) else dm.get(lbl))
    if (entry is None):
        raise RuntimeError(("unsupported on wasm32: unresolved AIR data label " + str(lbl)))
    else:
        kind = nth(0, entry)
        payload = nth(1, entry)
        if al_equal(kind, "string"):
            return xa_be_wasm_str_const(payload, mc, acc)
        elif al_equal(kind, "bytes"):
            if stringp(payload):
                return xa_be_wasm_str_const(payload, mc, acc)
            else:
                return xa_be_wasm_str_const(xa_be_wasm_bytes_to_str(xa_be_a64_vec_to_list(payload), None), mc, acc)
        elif al_equal(kind, "raw"):
            if numberp(payload):
                return cons(xa_obj_wasm_i64_const(payload, acc), mc)
            elif (stringp(payload) or pairp(payload) or vecp(payload)):
                rmap = mc.get("raw-lbls")
                rkey = (None if (rmap is None) else (("r:" if al_truthy(fx.get("rt-p")) else "u:") + str(lbl)))
                hit = (None if (rkey is None) else rmap.get(rkey))
                if (not (hit is None)):
                    if al_equal(head(hit), payload):
                        return cons(xa_be_wasm_addr64(tail(hit), 0, acc), mc)
                    else:
                        raise RuntimeError(("xa-be-wasm: conflicting raw data payload for label " + rkey))
                else:
                    lp = xa_be_wasm_new_lbl("xbw_dr_", mc)
                    l2 = head(lp)
                    mc1 = tail(lp)
                    mc2 = (
                        map_put(mc1, "cmod", xa_be_a64_emit_raw_str_data(l2, payload, mc1.get("cmod")))
                        if stringp(payload)
                        else (
                            lambda m1:
                                (
                                    lambda cm:
                                        map_put(m1, "cmod", cm)
                                )(xa_be_a64_emit_byte_list_data(xa_be_a64_vec_to_list(payload), m1.get("cmod")))
                        )((
                                lambda __th_1:
                                    (lambda __th_2: xa_be_wasm_emit_data([0, l2], __th_2))(xa_be_wasm_emit_data([50], __th_1))
                            )(mc1))
                    )
                    mc3 = (mc2 if (rkey is None) else map_put(mc2, "raw-lbls", map_put(rmap, rkey, cons(payload, l2))))
                    return cons(xa_be_wasm_addr64(l2, 0, acc), mc3)
            else:
                return cons(xa_obj_wasm_i64_const(0, acc), mc)
        elif al_equal(kind, "symbol"):
            return xa_be_wasm_sym_const(str(payload), mc, acc)
        elif al_equal(kind, "bigint"):
            dec = (payload if stringp(payload) else number_to_string(payload))
            pr = xa_cmod_intern_big(dec, mc.get("cmod"))
            cm = tail(pr)
            return cons(xa_be_wasm_load_cell(xa_obj_sym("xbig_", head(pr), cm), acc), map_put(mc, "cmod", cm))
        elif al_equal(kind, "f64"):
            bits = xa_be_wasm_fbits((f64_to_str(payload) if f64p(payload) else str(payload)))
            if al_truthy(boxed):
                return xa_be_wasm_static_f64_box(bits, mc, acc)
            else:
                return cons(xa_obj_wasm_i64_const(bits, acc), mc)
        elif (al_equal(kind, "u8-vec") or al_equal(kind, "i32-vec") or al_equal(kind, "i64-vec")):
            return xa_be_wasm_tvec_const(kind, payload, mc, acc)
        elif (al_equal(kind, "pair") or al_equal(kind, "vec") or al_equal(kind, "map")):
            pr = xa_be_a64_data_quote(kind, lbl, payload, mc.get("cmod"))
            cm = tail(pr)
            return cons(xa_be_wasm_load_cell(xa_obj_sym("xq_", head(pr), cm), acc), map_put(mc, "cmod", cm))
        else:
            return cons(xa_obj_wasm_i64_const(7, acc), mc)

# Convert a list of byte integers into a byte string.
def xa_be_wasm_bytes_to_str(xs, acc):
    if (xs is None):
        return bytes_concat(reverse(acc))
    else:
        return xa_be_wasm_bytes_to_str(tail(xs), cons(bytes_byte(head(xs)), acc))

# Push operand `op` converted to valtype `want` (126/127/124/125/123); `boxed` selects val immediates
# (fixnum ints, boxed floats) as for h.const. Returns (acc . mc).
def xa_be_wasm_op(op, want, boxed, fx, mc, acc):
    tag = xa_air_v_op_tag(op)
    a1 = xa_air_v_op_arg1(op)
    if al_eq(tag, sym("var")):
        tr = xa_be_wasm_tree_of(a1, fx)
        if (not (tr is None)):
            return xa_be_wasm_emit_tree(tr, want, fx, mc, acc)
        else:
            kw = xa_be_wasm_kconst_of(a1, fx)
            if (not (kw is None)):
                return cons(xa_be_wasm_conv(126, want, xa_obj_wasm_i64_const(kw, acc)), mc)
            else:
                srm = fx.get("slot-res")
                sk = (None if (srm is None) else srm.get(a1))
                if (not (sk is None)):
                    rm = fx.get("rslot-m")
                    rf = (None if (rm is None) else rm.get(sk))
                    return cons(
                        xa_be_wasm_conv(126, want, (
                            xa_obj_wasm_call(rf, acc)
                            if (not (rf is None))
                            else xa_obj_wasm_mem(41, 3, al_wrap((8 * sk)), xa_obj_wasm_local_get(fx.get("tsb"), acc))
                        )),
                        mc
                    )
                else:
                    return cons(
                        xa_be_wasm_conv(xa_be_wasm_lvt(a1, fx), want, xa_obj_wasm_local_get(xa_be_wasm_loc(a1, fx), acc)),
                        mc
                    )
    elif al_eq(tag, sym("imm-i")):
        if al_truthy(boxed):
            r = xa_be_wasm_int_val(a1, mc, acc)
            return cons(xa_be_wasm_conv(126, want, head(r)), tail(r))
        elif al_num_eq(want, 127):
            return cons(xa_obj_wasm_i32_const(a1, acc), mc)
        elif al_num_eq(want, 124):
            return cons(xa_obj_wasm_f64_const_bits(xa_be_a64_f64_to_bits(f64(a1)), acc), mc)
        elif al_num_eq(want, 125):
            return cons(cons(182, xa_obj_wasm_f64_const_bits(xa_be_a64_f64_to_bits(f64(a1)), acc)), mc)
        else:
            return cons(xa_obj_wasm_i64_const(a1, acc), mc)
    elif al_eq(tag, sym("imm-f")):
        bits = xa_be_wasm_fbits(a1)
        if al_truthy(boxed):
            r = xa_be_wasm_static_f64_box(bits, mc, acc)
            return cons(xa_be_wasm_conv(126, want, head(r)), tail(r))
        elif al_num_eq(want, 124):
            return cons(xa_obj_wasm_f64_const_bits(bits, acc), mc)
        elif al_num_eq(want, 125):
            fb = xa_be_wasm_f32_exact_bits(bits)
            return cons(
                (
                    cons(182, xa_obj_wasm_f64_const_bits(bits, acc))
                    if (fb is None)
                    else xa_obj_wasm_f32_const_bits(fb, acc)
                ),
                mc
            )
        elif al_num_eq(want, 127):
            return cons(xa_obj_wasm_i32_const((bits % 4294967296), acc), mc)
        else:
            return cons(xa_obj_wasm_i64_const(bits, acc), mc)
    elif al_eq(tag, sym("imm-nil")):
        return cons(xa_be_wasm_conv(126, want, xa_obj_wasm_i64_const(7, acc)), mc)
    elif al_eq(tag, sym("imm-t")):
        return cons(xa_be_wasm_conv(126, want, xa_be_wasm_load_cell("rt_val_t", acc)), mc)
    elif al_eq(tag, sym("imm-sym")):
        r = xa_be_wasm_sym_const(str(a1), mc, acc)
        return cons(xa_be_wasm_conv(126, want, head(r)), tail(r))
    elif al_eq(tag, sym("imm-str")):
        r = xa_be_wasm_str_const(a1, mc, acc)
        return cons(xa_be_wasm_conv(126, want, head(r)), tail(r))
    elif al_eq(tag, sym("imm-data")):
        r = xa_be_wasm_data_const(a1, boxed, fx, mc, acc)
        return cons(xa_be_wasm_conv(126, want, head(r)), tail(r))
    else:
        raise RuntimeError(("xa-be-wasm: unsupported operand " + str(op)))

# Push a list of operands converted to the given valtype list (raw immediates).
def xa_be_wasm_ops(ops, wants, fx, mc, acc):
    if (ops is None):
        return cons(acc, mc)
    elif (wants is None):
        raise RuntimeError(("xa-be-wasm: too many call arguments in " + str(fx.get("name"))))
    else:
        r = xa_be_wasm_op(head(ops), head(wants), None, fx, mc, acc)
        return xa_be_wasm_ops(tail(ops), tail(wants), fx, tail(r), head(r))

# Store the i64/f64/... value on the stack (valtype `from`) into SSA destination `name` (or its shadow slot when slot-resident).
def xa_be_wasm_set(name, from_, fx, acc):
    srm = fx.get("slot-res")
    sk = (None if (srm is None) else srm.get(name))
    if (not (sk is None)):
        wm = fx.get("wslot-m")
        wf = (None if (wm is None) else wm.get(sk))
        a0 = xa_be_wasm_conv(from_, 126, acc)
        if (not (wf is None)):
            return xa_obj_wasm_call(wf, a0)
        else:
            ta = fx.get("ta")
            __th_1 = a0
            __th_2 = xa_obj_wasm_local_set(ta, __th_1)
            __th_3 = xa_obj_wasm_local_get(fx.get("tsb"), __th_2)
            __th_4 = xa_obj_wasm_local_get(ta, __th_3)
            return xa_obj_wasm_mem(55, 3, al_wrap((8 * sk)), __th_4)
    else:
        return xa_obj_wasm_local_set(
            xa_be_wasm_loc(name, fx),
            xa_be_wasm_conv(from_, xa_be_wasm_lvt(name, fx), acc)
        )

# Sign-extend the i64 on the stack to the canonical form of a narrow integer type (no-op for 64-bit types).
def xa_be_wasm_wrap(ty, acc):
    if al_equal(ty, "i8"):
        return cons(194, acc)
    elif al_equal(ty, "i16"):
        return cons(195, acc)
    elif al_equal(ty, "i32"):
        return cons(196, acc)
    else:
        return acc

# Byte mask for zero-extending a narrow source type (nil for 64-bit types).
def xa_be_wasm_zmask(ty):
    if al_equal(ty, "i8"):
        return 255
    elif al_equal(ty, "i16"):
        return 65535
    elif al_equal(ty, "i32"):
        return 4294967295
    else:
        return None

# Byte span of one load or store of AIR memory type ty (i8/b1 1, i16 2, i32/f32 4, vec 16, else 8).
def xa_be_wasm_mem_width(ty):
    if (al_equal(ty, "i8") or al_equal(ty, "b1")):
        return 1
    elif al_equal(ty, "i16"):
        return 2
    elif (al_equal(ty, "i32") or al_equal(ty, "f32")):
        return 4
    elif al_equal(ty, "vec"):
        return 16
    else:
        return 8

# Name of the outlined bounds-check helper for access width nb, or nil.
def xa_be_wasm_chk_stub(nb):
    if al_num_eq(nb, 1):
        return "__wasm_chk1"
    elif al_num_eq(nb, 2):
        return "__wasm_chk2"
    elif al_num_eq(nb, 4):
        return "__wasm_chk4"
    elif al_num_eq(nb, 8):
        return "__wasm_chk8"
    elif al_num_eq(nb, 16):
        return "__wasm_chk16"
    else:
        return None

# Turn the i64 address on the stack into a bounds-checked i32 address for an access of nb bytes. Calls the low-index
# outlined `__wasm_chkN` helper when present, falling back to inline checking for custom widths or unit fixtures.
def xa_be_wasm_chk_addr(nb, fx, mc, acc):
    snm = xa_be_wasm_chk_stub(nb)
    info = (None if (snm is None) else xa_be_wasm_fn_info(snm, mc))
    if (not (info is None)):
        return xa_obj_wasm_call(nth(0, info), acc)
    else:
        ta = fx.get("ta")
        lim = xa_be_wasm_g_lim(nb)
        __th_1 = acc
        __th_2 = xa_obj_wasm_local_tee(ta, __th_1)
        __th_3 = xa_obj_wasm_i64_const(4096, __th_2)
        __th_4 = xa_obj_wasm_op(125, __th_3)
        __th_5 = xa_be_wasm_chk_limit(nb, lim, __th_4)
        __th_6 = xa_be_wasm_oob_br(__th_5)
        __th_7 = xa_obj_wasm_local_get(ta, __th_6)
        return xa_obj_wasm_op(167, __th_7)

# Biased form of xa-be-wasm-chk-addr: the i64 on the stack is already addr - 4096, and the checked i32 it leaves
# is that biased value, so the access adds 4096 back through its memarg offset (xa-be-wasm-moff).
def xa_be_wasm_chk_addr_b(nb, fx, mc, acc):
    ta = fx.get("ta")
    __th_1 = acc
    __th_2 = xa_obj_wasm_local_tee(ta, __th_1)
    __th_3 = xa_be_wasm_chk_limit(nb, xa_be_wasm_g_lim(nb), __th_2)
    __th_4 = xa_be_wasm_oob_br(__th_3)
    __th_5 = xa_obj_wasm_local_get(ta, __th_4)
    return xa_obj_wasm_op(167, __th_5)

# Does a load or store with offset operand off use the biased address form? Only a nonzero immediate offset folds
# the -4096 bias into its own constant for free; the access then carries memarg offset 4096.
def xa_be_wasm_bias_p(off):
    return (
        al_eq(xa_air_v_op_tag(off), sym("imm-i")) and
        al_bool((not al_num_eq(xa_air_v_op_arg1(off), 0)))
    )

# Memarg offset of a load or store addressed by xa-be-wasm-addr-b / xa-be-wasm-addrx-b with offset operand off.
def xa_be_wasm_moff(off):
    if al_truthy(xa_be_wasm_bias_p(off)):
        return 4096
    else:
        return 0

# Compare addr - 4096 (on the stack) against the nb-byte access limit, from global lim when present.
def xa_be_wasm_chk_limit(nb, lim, acc):
    if (lim is None):
        return xa_be_wasm_chk_span(nb, xa_obj_wasm_global_get(xa_be_wasm_g_memlim(), acc))
    else:
        return xa_obj_wasm_op(86, xa_obj_wasm_global_get(lim, acc))

# Branch to the function's shared memory-fault trap block (rt_wasm_oob_trap) when the i32 on the stack is nonzero:
# a `(tbr)` placeholder that xa-obj-wasm-pp-body turns into `br_if` once the body's nesting depth is known.
def xa_be_wasm_oob_br(acc):
    return cons([sym("tbr")], acc)

# Finish the bounds compare of xa-be-wasm-chk-addr ($memlim4k is on the stack above addr - 4096): a one-byte access
# traps on (addr - 4096) >=u $memlim4k, a wider one on (addr - 4096) >u ($memlim4k - nb).
def xa_be_wasm_chk_span(nb, acc):
    if (nb <= 1):
        return xa_obj_wasm_op(90, acc)
    else:
        __th_1 = acc
        __th_2 = xa_obj_wasm_i64_const(nb, __th_1)
        __th_3 = xa_obj_wasm_op(125, __th_2)
        return xa_obj_wasm_op(86, __th_3)

# Raise the memory-fault error unless [ta, ta + n) stays inside linear memory, given that xa-be-wasm-chk-addr has just
# accepted ta and the i64 local n holds a count already known to be <= $memlim4k (so the sum cannot wrap).
def xa_be_wasm_chk_range(n, fx, mc, acc):
    __th_1 = acc
    __th_2 = xa_obj_wasm_local_get(fx.get("ta"), __th_1)
    __th_3 = xa_obj_wasm_i64_const(4096, __th_2)
    __th_4 = xa_obj_wasm_op(125, __th_3)
    __th_5 = xa_obj_wasm_local_get(n, __th_4)
    __th_6 = xa_obj_wasm_op(124, __th_5)
    __th_7 = xa_obj_wasm_global_get(xa_be_wasm_g_memlim(), __th_6)
    __th_8 = xa_obj_wasm_op(86, __th_7)
    return xa_be_wasm_oob_br(__th_8)

# Push the i32 address base + off (both operands, off typically immediate), checked for an nb-byte access.
def xa_be_wasm_addr(base, off, nb, fx, mc, acc):
    r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc)
    r1 = (
        r0
        if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) and al_num_eq(xa_air_v_op_arg1(off), 0))
        else (
            lambda r:
                cons(cons(124, head(r)), tail(r))
        )(xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0)))
    )
    return cons(xa_be_wasm_chk_addr(nb, fx, tail(r1), head(r1)), tail(r1))

# Fold 1..4096 into a SIMD memarg: a passing biased check proves base did not wrap and fits wasm32.
def xa_be_wasm_vmem_addr(base, off, fx, mc, acc):
    k = (xa_air_v_op_arg1(off) if al_eq(xa_air_v_op_tag(off), sym("imm-i")) else 0)
    info = xa_be_wasm_fn_info("__wasm_chk16_off", mc)
    if ((not (info is None)) and (1 <= k) and (k <= 4096)):
        r = xa_be_wasm_op(base, 126, None, fx, mc, acc)
        return [xa_obj_wasm_call(nth(0, info), xa_obj_wasm_i64_const((4096 - k), head(r))), tail(r), k]
    else:
        r = xa_be_wasm_addr(base, off, 16, fx, mc, acc)
        return [head(r), tail(r), 0]

# Load/store addressing: like xa-be-wasm-addr, but a nonzero immediate offset k is pushed as k - 4096 and checked
# biased (xa-be-wasm-chk-addr-b), saving the separate bias subtraction; pair with memarg offset xa-be-wasm-moff.
def xa_be_wasm_addr_b(base, off, nb, fx, mc, acc):
    if al_truthy(xa_be_wasm_bias_p(off)):
        r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc)
        return cons(
            xa_be_wasm_chk_addr_b(nb, fx, tail(r0), cons(124, xa_obj_wasm_i64_const((xa_air_v_op_arg1(off) - 4096), head(r0)))),
            tail(r0)
        )
    else:
        return xa_be_wasm_addr(base, off, nb, fx, mc, acc)

# Indexed form of xa-be-wasm-addr-b: base + idx*scale + off (a zero immediate offset adds nothing).
def xa_be_wasm_addrx_b(base, idx, scale, off, nb, fx, mc, acc):
    r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc)
    r1 = xa_be_wasm_op(idx, 126, None, fx, tail(r0), head(r0))
    r2 = xa_be_wasm_op(scale, 126, None, fx, tail(r1), head(r1))
    a2 = cons(124, cons(126, head(r2)))
    if al_truthy(xa_be_wasm_bias_p(off)):
        return cons(
            xa_be_wasm_chk_addr_b(nb, fx, tail(r2), cons(124, xa_obj_wasm_i64_const((xa_air_v_op_arg1(off) - 4096), a2))),
            tail(r2)
        )
    elif al_eq(xa_air_v_op_tag(off), sym("imm-i")):
        return cons(xa_be_wasm_chk_addr(nb, fx, tail(r2), a2), tail(r2))
    else:
        r3 = xa_be_wasm_op(off, 126, None, fx, tail(r2), a2)
        return cons(xa_be_wasm_chk_addr(nb, fx, tail(r3), cons(124, head(r3))), tail(r3))

# Push the i32 address base + idx*scale + off, checked for an nb-byte access (skips `* 1` and `+ 0`).
def xa_be_wasm_addrx(base, idx, scale, off, nb, fx, mc, acc):
    r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc)
    r1 = xa_be_wasm_op(idx, 126, None, fx, tail(r0), head(r0))
    sk = (xa_air_v_op_arg1(scale) if al_eq(xa_air_v_op_tag(scale), sym("imm-i")) else 0)
    r2 = (r1 if al_num_eq(sk, 1) else (cons(cons(134, xa_obj_wasm_i64_const(1, head(r1))), tail(r1)) if al_num_eq(sk, 2) else (cons(cons(134, xa_obj_wasm_i64_const(2, head(r1))), tail(r1)) if al_num_eq(sk, 4) else (cons(cons(134, xa_obj_wasm_i64_const(3, head(r1))), tail(r1)) if al_num_eq(sk, 8) else (
        lambda rs:
            cons(cons(126, head(rs)), tail(rs))
    )(xa_be_wasm_op(scale, 126, None, fx, tail(r1), head(r1)))))))
    a2 = cons(124, head(r2))
    r3 = (
        cons(a2, tail(r2))
        if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) and al_num_eq(xa_air_v_op_arg1(off), 0))
        else (
            lambda ro:
                cons(cons(124, head(ro)), tail(ro))
        )(xa_be_wasm_op(off, 126, None, fx, tail(r2), a2))
    )
    return cons(xa_be_wasm_chk_addr(nb, fx, tail(r3), head(r3)), tail(r3))

# Emit a typed load from the i32 address on the stack, leaving the value in its natural valtype.
def xa_be_wasm_load_ty(ty, acc):
    return xa_be_wasm_load_ty_o(ty, 0, acc)

# xa-be-wasm-load-ty with static memarg offset mo.
def xa_be_wasm_load_ty_o(ty, mo, acc):
    if al_equal(ty, "f64"):
        return xa_obj_wasm_mem(43, 3, mo, acc)
    elif al_equal(ty, "f32"):
        return xa_obj_wasm_mem(42, 2, mo, acc)
    elif al_equal(ty, "i32"):
        return xa_obj_wasm_mem(52, 2, mo, acc)
    elif al_equal(ty, "i16"):
        return xa_obj_wasm_mem(50, 1, mo, acc)
    elif al_equal(ty, "i8"):
        return xa_obj_wasm_mem(48, 0, mo, acc)
    elif al_equal(ty, "b1"):
        __th_1 = acc
        __th_2 = xa_obj_wasm_mem(45, 0, mo, __th_1)
        __th_3 = xa_obj_wasm_i32_const(0, __th_2)
        return xa_obj_wasm_op(71, __th_3)
    elif al_equal(ty, "vec"):
        return xa_obj_wasm_uleb(mo, xa_obj_wasm_uleb(4, xa_obj_wasm_uleb(0, cons(253, acc))))
    else:
        return xa_obj_wasm_mem(41, 3, mo, acc)

# Emit a typed store of (i32 address, value) on the stack.
def xa_be_wasm_store_ty(ty, acc):
    return xa_be_wasm_store_ty_o(ty, 0, acc)

# xa-be-wasm-store-ty with static memarg offset mo.
def xa_be_wasm_store_ty_o(ty, mo, acc):
    if al_equal(ty, "f64"):
        return xa_obj_wasm_mem(57, 3, mo, acc)
    elif al_equal(ty, "f32"):
        return xa_obj_wasm_mem(56, 2, mo, acc)
    elif al_equal(ty, "i32"):
        return xa_obj_wasm_mem(62, 2, mo, acc)
    elif al_equal(ty, "i16"):
        return xa_obj_wasm_mem(61, 1, mo, acc)
    elif al_equal(ty, "i8"):
        return xa_obj_wasm_mem(60, 0, mo, acc)
    elif al_equal(ty, "b1"):
        return xa_obj_wasm_mem(58, 0, mo, acc)
    elif al_equal(ty, "vec"):
        return xa_obj_wasm_uleb(mo, xa_obj_wasm_uleb(4, xa_obj_wasm_uleb(11, cons(253, acc))))
    else:
        return xa_obj_wasm_mem(55, 3, mo, acc)

# Valtype produced by xa-be-wasm-load-ty for an AIR memory type.
def xa_be_wasm_mem_vt(ty):
    if al_equal(ty, "f64"):
        return 124
    elif al_equal(ty, "f32"):
        return 125
    elif al_equal(ty, "b1"):
        return 127
    elif al_equal(ty, "vec"):
        return 123
    else:
        return 126

# Extract the AIR type name of an (imm-type T) first operand, or nil.
def xa_be_wasm_imm_type(args):
    if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))):
        return xa_be_wasm_tyname(xa_air_v_op_arg1(head(args)))
    else:
        return None

# Look up a callable function's record (idx param-air-types ret-air-types var-results-p) by AIR name.
def xa_be_wasm_fn_info(name, mc):
    return mc.get("fns").get(name)

# Allocate (or reuse) the table slot of the closure thunk for function `name`, returning (slot . mc).
def xa_be_wasm_thunk_slot(name, mc):
    hit = mc.get("thunks").get(name)
    if (not (hit is None)):
        return cons(hit, mc)
    elif (xa_be_wasm_fn_info(name, mc) is None):
        raise RuntimeError(("xa-be-wasm: address of unknown function " + str(name)))
    else:
        k = al_wrap((mc.get("nthunk") + 1))
        return cons(
            k,
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    xa_be_wasm_mput("thunk-ord", cons(name, mc.get("thunk-ord")), __th_3)
                            )(xa_be_wasm_mput("thunks", map_put(mc.get("thunks"), name, k), __th_2))
                    )(xa_be_wasm_mput("nthunk", k, __th_1))
            )(mc)
        )

# Resolve a code label (xfn_N / runtime routine label) to its AIR function name, or nil for data labels.
def xa_be_wasm_code_lbl_name(lbl, mc):
    nm = mc.get("lbl2name").get(lbl)
    if (not (nm is None)):
        return nm
    elif (not (xa_be_wasm_fn_info(lbl, mc) is None)):
        return lbl
    else:
        return None

# Spill the given val names to their shadow slots (skipping slot-resident vals, already written on definition).
def xa_be_wasm_spill(names, fx, acc):
    if (names is None):
        return acc
    else:
        nm = head(names)
        srm = fx.get("slot-res")
        if ((not (srm is None)) and (not (srm.get(nm) is None))):
            return xa_be_wasm_spill(tail(names), fx, acc)
        else:
            k = fx.get("slots").get(nm)
            wm = fx.get("wslot-m")
            wf = (None if (wm is None) else wm.get(k))
            return xa_be_wasm_spill(tail(names), fx, (
                xa_obj_wasm_call(wf, xa_obj_wasm_local_get(xa_be_wasm_loc(nm, fx), acc))
                if (not (wf is None))
                else (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                (
                                    lambda __th_3:
                                        xa_obj_wasm_mem(55, 3, al_wrap((8 * k)), __th_3)
                                )(xa_obj_wasm_local_get(xa_be_wasm_loc(nm, fx), __th_2))
                        )(xa_obj_wasm_local_get(fx.get("tsb"), __th_1))
                )(acc)
            ))

# Reload the given val names from their shadow slots (skipping slot-resident vals, always read directly from their slot).
def xa_be_wasm_reload(names, fx, acc):
    if (names is None):
        return acc
    else:
        nm = head(names)
        srm = fx.get("slot-res")
        if ((not (srm is None)) and (not (srm.get(nm) is None))):
            return xa_be_wasm_reload(tail(names), fx, acc)
        else:
            k = fx.get("slots").get(nm)
            rm = fx.get("rslot-m")
            rf = (None if (rm is None) else rm.get(k))
            return xa_be_wasm_reload(tail(names), fx, (
                xa_obj_wasm_local_set(xa_be_wasm_loc(nm, fx), xa_obj_wasm_call(rf, acc))
                if (not (rf is None))
                else (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                (
                                    lambda __th_3:
                                        xa_obj_wasm_local_set(xa_be_wasm_loc(nm, fx), __th_3)
                                )(xa_obj_wasm_mem(41, 3, al_wrap((8 * k)), __th_2))
                        )(xa_obj_wasm_local_get(fx.get("tsb"), __th_1))
                )(acc)
            ))

# Reload non-skipped, non-slot-resident val names live across safepoint `(bi, ii)` from their shadow slots.
def xa_be_wasm_reload_at(bi, ii, names, fx, acc):
    rs = fx.get("rskip")
    sk = (None if (rs is None) else rs.get(al_wrap((al_wrap((bi * 100000)) + ii))))
    return xa_be_wasm_reload((names if (sk is None) else xa_be_wasm_ssync_drop(names, sk, None)), fx, acc)

# True when at least one name in `names` is NOT slot-resident (needs local spill/reload around a safepoint).
def xa_be_wasm_any_local_val_p(names, fx):
    srm = fx.get("slot-res")
    return xa_be_wasm_any_local_val_loop(names, srm)

# Tail-recursive check of xa-be-wasm-any-local-val-p.
def xa_be_wasm_any_local_val_loop(names, srm):
    if (names is None):
        return None
    elif ((srm is None) or (srm.get(head(names)) is None)):
        return True
    else:
        return xa_be_wasm_any_local_val_loop(tail(names), srm)

# Val names live across the safepoint at (bi, ii).
def xa_be_wasm_across(bi, ii, fx):
    return fx.get("across").get(al_wrap((al_wrap((bi * 100000)) + ii)))

# The names of xs to spill at safepoint (bi, ii): those whose slot does not already hold their current local value
# on every path there (xa-be-wasm-ssync-skip), in order.
def xa_be_wasm_unsynced(bi, ii, xs, fx):
    sk = fx.get("ssync").get(al_wrap((al_wrap((bi * 100000)) + ii)))
    if (sk is None):
        return xs
    else:
        return xa_be_wasm_ssync_drop(xs, sk, None)

# Names of xs that set map sk does not hold, in order.
def xa_be_wasm_ssync_drop(xs, sk, acc):
    if (xs is None):
        return reverse(acc)
    elif (sk.get(head(xs)) is None):
        return xa_be_wasm_ssync_drop(tail(xs), sk, cons(head(xs), acc))
    else:
        return xa_be_wasm_ssync_drop(tail(xs), sk, acc)

# Store each operand (as an i64 word) into consecutive stage slots starting at frame slot K.
def xa_be_wasm_stage(args, j, fx, mc, acc):
    if (args is None):
        return cons(acc, mc)
    else:
        a0 = xa_obj_wasm_local_get(fx.get("tsb"), acc)
        r = xa_be_wasm_op(head(args), 126, None, fx, mc, a0)
        a1 = xa_obj_wasm_mem(55, 3, al_wrap((8 * al_wrap((fx.get("K") + j)))), head(r))
        return xa_be_wasm_stage(tail(args), al_wrap((j + 1)), fx, tail(r), a1)

# Push the i32 argv pointer of the stage area.
def xa_be_wasm_argv32(fx, acc):
    __th_1 = acc
    __th_2 = xa_obj_wasm_local_get(fx.get("tsb"), __th_1)
    __th_3 = xa_obj_wasm_i32_const(al_wrap((8 * fx.get("K"))), __th_2)
    return xa_obj_wasm_op(106, __th_3)

# Clear expired stage roots after their consumer returns, without disturbing the primary result.
def xa_be_wasm_clear_stage(n, fx, acc):
    if (n <= 0):
        return acc
    else:
        __th_1 = acc
        __th_2 = xa_be_wasm_argv32(fx, __th_1)
        __th_3 = xa_obj_wasm_i32_const(0, __th_2)
        __th_4 = xa_obj_wasm_i32_const(al_wrap((n * 8)), __th_3)
        return xa_obj_wasm_memory_fill(__th_4)

# Store received results: primary (valtype pvt, or none) into dst 0, extras from $mv globals.
def xa_be_wasm_recv(dsts, pvt, fixed_n, fx, acc):
    if (dsts is None):
        if (pvt is None):
            return acc
        else:
            return xa_obj_wasm_drop(acc)
    else:
        a0 = (
            xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, xa_obj_wasm_i64_const(7, acc))
            if (pvt is None)
            else xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), pvt, fx, acc)
        )
        return xa_be_wasm_recv_extra(tail(dsts), 1, fixed_n, fx, a0)

# Receive extra results k.. from $mv_k (guarded by $mvn unless the callee has a fixed result count > k).
def xa_be_wasm_recv_extra(dsts, k, fixed_n, fx, acc):
    if ((dsts is None) or (k > 7)):
        return acc
    else:
        nm = xa_air_v_dst_name(head(dsts))
        a1 = (
            xa_obj_wasm_global_get(xa_be_wasm_g_mv(k), acc)
            if ((not (fixed_n is None)) and (fixed_n > k))
            else (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            (
                                                lambda __th_5:
                                                    (
                                                        lambda __th_6:
                                                            (
                                                                lambda __th_7:
                                                                    (lambda __th_8: xa_obj_wasm_end(__th_8))(xa_obj_wasm_i64_const(7, __th_7))
                                                            )(xa_obj_wasm_else(__th_6))
                                                    )(xa_obj_wasm_global_get(xa_be_wasm_g_mv(k), __th_5))
                                            )(xa_obj_wasm_if(126, __th_4))
                                    )(xa_obj_wasm_op(74, __th_3))
                            )(xa_obj_wasm_i32_const(k, __th_2))
                    )(xa_obj_wasm_global_get(xa_be_wasm_g_mvn(), __th_1))
            )(acc)
        )
        return xa_be_wasm_recv_extra(tail(dsts), al_wrap((k + 1)), fixed_n, fx, xa_be_wasm_set(nm, 126, fx, a1))

# Require explicit, fixed-arity returns; tail forwarding still uses the legacy result ABI.
def xa_be_wasm_native_rets_p(blks, i, n):
    if (i >= xa_air_v_nblks(blks)):
        return True
    else:
        tm = xa_air_blk_term(xa_air_v_blk_at(blks, i))
        op = str(xa_air_term_op(tm))
        return (
            xa_be_wasm_native_rets_p(blks, al_wrap((i + 1)), n)
            if al_truthy((al_bool(al_num_eq(n, xa_list_len(xa_air_term_args(tm)))) if al_equal(op, "ret") else (
                al_equal(op, "br") or
                (
                    al_equal(op, "jump") or
                    (al_equal(op, "switch") or (al_equal(op, "trap") or al_equal(op, "unreachable")))
                )
            )))
            else None
        )

# Plan stack pops in reverse order; also collect destinations that need nil padding.
def xa_be_wasm_native_pops(vts, ds, acc):
    if (vts is None):
        return cons(acc, ds)
    else:
        return xa_be_wasm_native_pops(tail(vts), (None if (ds is None) else tail(ds)), cons([head(vts), (None if (ds is None) else xa_air_v_dst_name(head(ds)))], acc))

# Consume native results before any safepoint, rooting tagged results exactly as for single-result calls.
def xa_be_wasm_native_recv(pops, fx, acc):
    if (pops is None):
        return acc
    else:
        p = head(pops)
        return xa_be_wasm_native_recv(tail(pops), fx, (xa_obj_wasm_drop(acc) if (nth(1, p) is None) else xa_be_wasm_set(nth(1, p), head(p), fx, acc)))

# Pad missing fixed results without reading or mutating the legacy multiple-value state.
def xa_be_wasm_native_pad(ds, k, fx, acc):
    if ((ds is None) or (k > 7)):
        return acc
    else:
        return xa_be_wasm_native_pad(tail(ds), al_wrap((k + 1)), fx, xa_be_wasm_set(xa_air_v_dst_name(head(ds)), 126, fx, xa_obj_wasm_i64_const(7, acc)))

# Stash typed extra results into the legacy globals, leaving the primary result on the stack.
def xa_be_wasm_native_to_mv(vts, k, acc):
    if (k <= 0):
        return acc
    else:
        return xa_be_wasm_native_to_mv(tail(vts), al_wrap((k - 1)), xa_obj_wasm_global_set(xa_be_wasm_g_mv(k), xa_be_wasm_conv(head(vts), 126, acc)))

# Bridge native results at legacy tail calls, closure thunks, and generated entry points.
def xa_be_wasm_call_legacy(info, acc):
    if (not al_truthy(nth(4, info))):
        return acc
    else:
        vts = xa_be_wasm_info_rvts(info)
        n = xa_list_len(vts)
        __th_1 = acc
        __th_2 = xa_be_wasm_native_to_mv(reverse(vts), al_wrap((n - 1)), __th_1)
        __th_3 = xa_obj_wasm_i32_const(n, __th_2)
        return xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), __th_3)

# Actual Wasm result vector of a callable, including all fixed native results when enabled.
def xa_be_wasm_info_rvts(info):
    if al_truthy(nth(4, info)):
        return xa_be_wasm_tys_to_vts(nth(2, info), None)
    else:
        return xa_be_wasm_res_vts(nth(2, info))

# Wasm param valtypes of a callable record.
def xa_be_wasm_info_pvts(info):
    return xa_be_wasm_tys_to_vts(nth(1, info), None)

# Map a list of AIR types to valtypes.
def xa_be_wasm_tys_to_vts(tys, acc):
    if (tys is None):
        return reverse(acc)
    else:
        return xa_be_wasm_tys_to_vts(tail(tys), cons(xa_be_wasm_vt(head(tys)), acc))

# Wasm primary result valtype of a callable record (nil when void).
def xa_be_wasm_info_rvt(info):
    rs = nth(2, info)
    if (rs is None):
        return None
    else:
        return xa_be_wasm_vt(head(rs))

# Fixed result count of a callable record (nil when var-results).
def xa_be_wasm_info_nres(info):
    if al_truthy(nth(3, info)):
        return None
    else:
        return xa_list_len(nth(2, info))

# Is runtime routine `nm` called with the variadic (argc, argv) ABI?
def xa_be_wasm_variadic_p(nm, mc):
    info = xa_be_wasm_fn_info(nm, mc)
    return (
        (
            al_bool(al_num_eq(xa_list_len(nth(1, info)), 2))
            if al_truthy(xa_be_a64_rt_variadic_p(nm))
            else None
        )
        if (not (info is None))
        else None
    )

# Emit a non-tail call to callable `nm` with operands `cargs` (variadic runtime ABI staged in frame slots).
# Leaves the primary result on the stack; returns (acc mc pvt info).
def xa_be_wasm_emit_call_core(nm, cargs, fx, mc, acc):
    info = xa_be_wasm_fn_info(nm, mc)
    if (info is None):
        raise RuntimeError(("unsupported on wasm32: call to unknown function " + str(nm)))
    elif al_truthy(xa_be_wasm_variadic_p(nm, mc)):
        r = xa_be_wasm_stage(cargs, 0, fx, mc, acc)
        a1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (lambda __th_4: xa_obj_wasm_call(nth(0, info), __th_4))(xa_obj_wasm_op(173, __th_3))
                        )(xa_be_wasm_argv32(fx, __th_2))
                )(xa_obj_wasm_i64_const(xa_list_len(cargs), __th_1))
        )(head(r))
        return [xa_be_wasm_clear_stage(xa_list_len(cargs), fx, a1), tail(r), xa_be_wasm_info_rvt(info), info]
    else:
        pv = xa_be_wasm_info_pvts(info)
        _ = (
            raise_err(("xa-be-wasm: arity mismatch calling " + (str(nm) + (" from " + str(fx.get("name"))))))
            if (not al_num_eq(xa_list_len(pv), xa_list_len(cargs)))
            else True
        )
        r = xa_be_wasm_ops(cargs, pv, fx, mc, acc)
        return [xa_obj_wasm_call(nth(0, info), head(r)), tail(r), xa_be_wasm_info_rvt(info), info]

# Lower call / call.u / call.rt: inline hot writable/nursery probes when eligible, else spill, call, receive, reload.
def xa_be_wasm_emit_call(ins, bi, ii, fx, mc, acc):
    inl = xa_be_wasm_emit_call_inline(ins, bi, fx, mc, acc)
    if (not (inl is None)):
        return inl
    else:
        args = xa_air_inst_args(ins)
        nm = xa_air_v_callee_name(args)
        sp = xa_be_wasm_safepoint_p(ins, mc.get("nogc"))
        xs = (xa_be_wasm_across(bi, ii, fx) if al_truthy(sp) else None)
        a0 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, acc)
        ds = xa_air_inst_dsts(ins)
        info0 = xa_be_wasm_fn_info(nm, mc)
        dsk = (
            xa_be_wasm_slot_of(xa_air_v_dst_name(head(ds)), fx)
            if ((not (info0 is None)) and
                (not al_truthy(nth(4, info0))) and
                (not (xa_be_wasm_info_rvt(info0) is None)) and
                pairp(ds) and
                (tail(ds) is None))
            else None
        )
        cr = xa_be_wasm_emit_call_core(nm, tail(args), fx, mc, xa_be_wasm_slot_pre(dsk, fx, a0))
        info = nth(3, cr)
        a1 = (xa_be_wasm_set_pre(xa_air_v_dst_name(head(ds)), dsk, nth(2, cr), fx, nth(0, cr)) if (not (dsk is None)) else ((
            lambda p:
                xa_be_wasm_native_pad(tail(p), xa_be_wasm_info_nres(info), fx, xa_be_wasm_native_recv(head(p), fx, nth(0, cr)))
        )(xa_be_wasm_native_pops(xa_be_wasm_info_rvts(info), ds, None)) if al_truthy(nth(4, info)) else xa_be_wasm_recv(ds, nth(2, cr), None, fx, nth(0, cr))))
        return cons(xa_be_wasm_reload_at(bi, ii, xs, fx, a1), nth(1, cr))

# Push the closure-call operands (env, argv, argc, table index) for closure operand `clo` with staged args.
def xa_be_wasm_clo_callee(clo, argc, tail_p, fx, mc, acc):
    r = xa_be_wasm_op(clo, 126, None, fx, mc, acc)
    ta = fx.get("ta")
    a1 = xa_be_wasm_asm(
        head(r),
        ltee(ta),
        i64(7),
        op(131),
        i64(4),
        op(82),
        if_(64),
        call(nth(0, xa_be_wasm_fn_info("rt_err_notfn", mc))),
        unreach(),
        end(),
        lget(ta),
        xa_be_wasm_clo_argv(tail_p, fx),
        i32(argc),
        xa_be_wasm_load_clo_index(ta, fx, mc)
    )
    return cons(a1, tail(r))

# Tail calls use a dedicated handoff buffer; ordinary calls retain their counted shadow frame.
def xa_be_wasm_clo_argv(tail_p, fx, acc):
    if al_truthy(tail_p):
        return xa_be_wasm_addr32("rt_wasm_tail_argv", 0, acc)
    else:
        return xa_be_wasm_argv32(fx, acc)

# Lower call.clo / h.mv.call through the uniform closure signature.
def xa_be_wasm_emit_call_clo(ins, bi, ii, fx, mc, acc):
    args = xa_air_inst_args(ins)
    cargs = tail(args)
    ds = xa_air_inst_dsts(ins)
    dsk = (
        xa_be_wasm_slot_of(xa_air_v_dst_name(head(ds)), fx)
        if (pairp(ds) and (tail(ds) is None))
        else None
    )
    xs = xa_be_wasm_across(bi, ii, fx)
    a0 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, acc)
    r1 = xa_be_wasm_stage(cargs, 0, fx, mc, a0)
    r2 = xa_be_wasm_clo_callee(head(args), xa_list_len(cargs), None, fx, tail(r1), xa_be_wasm_slot_pre(dsk, fx, head(r1)))
    a3 = xa_be_wasm_clear_stage(xa_list_len(cargs), fx, xa_obj_wasm_call_indirect(xa_be_wasm_clo_type(), head(r2)))
    a4 = (
        xa_be_wasm_set_pre(xa_air_v_dst_name(head(ds)), dsk, 126, fx, a3)
        if (not (dsk is None))
        else xa_be_wasm_recv(ds, 126, None, fx, a3)
    )
    return cons(xa_be_wasm_reload_at(bi, ii, xs, fx, a4), tail(r2))

# Lower l.alloc: outlined bump fast path via `__wasm_alloc_hdr` (empty live-set) or `__wasm_try_alloc`, storing hdr.
# Writes directly to `dn`'s i64 local when non-slot-resident to avoid redundant `tb -> dn` copies.
def xa_be_wasm_emit_alloc(ins, bi, ii, fx, mc, acc):
    args = xa_air_inst_args(ins)
    op_n = nth(0, args)
    op_h = nth(1, args)
    dn = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
    xs = xa_be_wasm_across(bi, ii, fx)
    ta = fx.get("ta")
    tb = fx.get("tb")
    sk = xa_be_wasm_slot_of(dn, fx)
    direct_p = (al_bool((sk is None)) and al_bool(al_num_eq(xa_be_wasm_lvt(dn, fx), 126)))
    dl = (fx.get("loc").get(dn) if al_truthy(direct_p) else tb)
    imm_p = xa_be_wasm_alloc_imm_p(op_n)
    try_info = xa_be_wasm_fn_info("__wasm_try_alloc", mc)
    hdr_info = xa_be_wasm_fn_info("__wasm_alloc_hdr", mc)
    slow_idx = nth(0, xa_be_wasm_fn_info("rt_alloc_slow", mc))
    if (al_truthy(imm_p) and
        al_eq(xa_air_v_op_tag(op_h), sym("imm-i")) and
        (not al_truthy(xa_be_wasm_any_local_val_p(xs, fx))) and
        (not (hdr_info is None))):
        sz = xa_be_wasm_align(xa_air_v_op_arg1(op_n), 8)
        r1 = xa_be_wasm_op(op_h, 126, None, fx, mc, xa_obj_wasm_i64_const(sz, xa_be_wasm_slot_pre(sk, fx, acc)))
        return cons(xa_be_wasm_set_pre(dn, sk, 126, fx, xa_obj_wasm_call(nth(0, hdr_info), head(r1))), tail(r1))
    else:
        r0 = (
            (
                lambda sz:
                    (
                        cons(
                            xa_be_wasm_asm(
                                acc,
                                i64(sz),
                                call(nth(0, try_info)),
                                ltee(dl),
                                op(80),
                                if_(64),
                                xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx),
                                i64(sz),
                                call(slow_idx),
                                lset(dl),
                                xa_be_wasm_reload_at(bi, ii, xs, fx),
                                end(),
                                lget(dl),
                                op(167)
                            ),
                            mc
                        )
                        if (not (try_info is None))
                        else cons(
                            xa_be_wasm_asm(
                                acc,
                                gget(xa_be_wasm_g_hp()),
                                i64(sz),
                                op(124),
                                ltee(ta),
                                gget(xa_be_wasm_g_hl()),
                                op(88),
                                gget(xa_be_wasm_g_gc_stress()),
                                op(69),
                                op(113),
                                if_(126),
                                gget(xa_be_wasm_g_hp()),
                                lget(ta),
                                gset(xa_be_wasm_g_hp()),
                                else_(),
                                xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx),
                                i64(sz),
                                call(slow_idx),
                                xa_be_wasm_reload_at(bi, ii, xs, fx),
                                end(),
                                ltee(dl),
                                op(167)
                            ),
                            mc
                        )
                    )
            )(xa_be_wasm_align(xa_air_v_op_arg1(op_n), 8))
            if al_truthy(imm_p)
            else (
                lambda a1:
                    (
                        lambda r:
                            cons(
                                xa_be_wasm_asm(
                                    xa_be_wasm_reload_at(bi, ii, xs, fx, xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_alloc", mc)), head(r))),
                                    ltee(dl),
                                    op(167)
                                ),
                                tail(r)
                            )
                    )(xa_be_wasm_op(op_n, 126, None, fx, mc, a1))
            )(xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, acc))
        )
        r3 = xa_be_wasm_op(op_h, 126, None, fx, tail(r0), head(r0))
        a4 = xa_obj_wasm_mem(55, 3, 0, head(r3))
        return cons((a4 if al_truthy(direct_p) else xa_be_wasm_set_from_local(dn, dl, fx, a4)), tail(r3))

# Lower l.alloc.fill N HDR v: allocate through rt_alloc, store the header, then fill and barrier via rt_wasm_alloc_fill.
def xa_be_wasm_emit_alloc_fill(ins, bi, ii, fx, mc, acc):
    args = xa_air_inst_args(ins)
    op_n = nth(0, args)
    op_h = nth(1, args)
    op_v = nth(2, args)
    xs = xa_be_wasm_across(bi, ii, fx)
    tb = fx.get("tb")
    vfill = (
        xa_be_wasm_val_p(xa_air_v_op_arg1(op_v), fx.get("lvtbl"))
        if al_eq(xa_air_v_op_tag(op_v), sym("var"))
        else None
    )
    wbs = (
        16
        if (al_eq(xa_air_v_op_tag(op_h), sym("imm-i")) and al_num_eq((xa_air_v_op_arg1(op_h) % 256), 104))
        else 8
    )
    a1 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, acc)
    r1 = xa_be_wasm_op(op_n, 126, None, fx, mc, a1)
    a2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: xa_obj_wasm_op(167, __th_4))(xa_obj_wasm_local_tee(tb, __th_3))
                    )(xa_be_wasm_reload_at(bi, ii, xs, fx, __th_2))
            )(xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_alloc", mc)), __th_1))
    )(head(r1))
    r2 = xa_be_wasm_op(op_h, 126, None, fx, tail(r1), a2)
    a3 = xa_obj_wasm_local_get(tb, xa_obj_wasm_mem(55, 3, 0, head(r2)))
    r3 = xa_be_wasm_op(op_n, 126, None, fx, tail(r2), a3)
    r4 = xa_be_wasm_op(op_v, 126, vfill, fx, tail(r3), head(r3))
    a5 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_wasm_alloc_fill", tail(r4))), __th_3)
                    )(xa_obj_wasm_i64_const((1 if al_truthy(vfill) else 0), __th_2))
            )(xa_obj_wasm_i64_const(wbs, __th_1))
    )(head(r4))
    return cons(
        xa_be_wasm_set_from_local(xa_air_v_dst_name(head(xa_air_inst_dsts(ins))), tb, fx, a5),
        tail(r4)
    )

# Lower h.clo.new: static closure for capture-free functions, else rt_alloc_clo + capture stores with barriers.
def xa_be_wasm_emit_clo_new(ins, bi, ii, fx, mc, acc):
    args = xa_air_inst_args(ins)
    fname = xa_air_v_callee_name(args)
    envs = tail(args)
    dname = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
    if (envs is None):
        clbl = xa_be_a64_clo_lbl(fname, fx.get("flm"))
        if (clbl is None):
            raise RuntimeError(("unsupported on wasm32: unknown builtin closure " + str(fname)))
        else:
            sk = xa_be_wasm_slot_of(dname, fx)
            return cons(
                xa_be_wasm_set_pre(dname, sk, 126, fx, xa_be_wasm_addr64(clbl, 4, xa_be_wasm_slot_pre(sk, fx, acc))),
                mc
            )
    else:
        nenv = xa_list_len(envs)
        h = fx.get("flm").get(fname)
        arity = (0 if (h is None) else nth(2, h))
        tnm = (
            fname
            if ((not (xa_be_wasm_fn_info(fname, mc) is None)) or (h is None))
            else xa_be_wasm_code_lbl_name(nth(0, h), mc)
        )
        tfnm = (fname if (tnm is None) else tnm)
        xs = xa_be_wasm_across(bi, ii, fx)
        tb = fx.get("tb")
        a1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (lambda __th_8: xa_obj_wasm_local_set(tb, __th_8))(xa_be_wasm_reload_at(bi, ii, xs, fx, __th_7))
                                                        )(xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_alloc_clo", mc)), __th_6))
                                                )(xa_obj_wasm_i64_const(7, __th_5))
                                        )(xa_obj_wasm_i64_const(nenv, __th_4))
                                )(xa_obj_wasm_i64_const(arity, __th_3))
                        )(cons([sym("tslot"), tfnm], __th_2))
                )(xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, __th_1))
        )(acc)
        r = xa_be_wasm_clo_fill(envs, 0, fx, mc, a1)
        return cons(xa_be_wasm_set_from_local(dname, tb, fx, head(r)), tail(r))

# Store closure captures at tagged offset 36+8i through `rt_rem_slot` (which stores and records 2-gen/arena barriers).
def xa_be_wasm_clo_fill(envs, i, fx, mc, acc):
    if (envs is None):
        return cons(acc, mc)
    else:
        tb = fx.get("tb")
        off = al_wrap((36 + al_wrap((8 * i))))
        a0 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (lambda __th_3: xa_obj_wasm_op(124, __th_3))(xa_obj_wasm_i64_const(off, __th_2))
                )(xa_obj_wasm_local_get(tb, __th_1))
        )(acc)
        r = xa_be_wasm_op(head(envs), 126, None, fx, mc, a0)
        a2 = xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_rem_slot", mc)), head(r))
        return xa_be_wasm_clo_fill(tail(envs), al_wrap((i + 1)), fx, tail(r), a2)

# Push both operands of a binary op converted to valtype vt.
def xa_be_wasm_op2(args, vt, fx, mc, acc):
    r0 = xa_be_wasm_op(nth(0, args), vt, None, fx, mc, acc)
    return xa_be_wasm_op(nth(1, args), vt, None, fx, tail(r0), head(r0))

# Lower a two-operand integer ALU op (delegates to `xa-be-wasm-push-alu` for `& 0xffffffff` and `+/- 0` peepholes).
def xa_be_wasm_alu(ins, op64, op32, fx, mc, acc):
    dn = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
    sk = xa_be_wasm_slot_of(dn, fx)
    r = xa_be_wasm_push_alu(ins, op64, op32, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc))
    return cons(xa_be_wasm_set_pre(dn, sk, nth(2, r), fx, nth(0, r)), nth(1, r))

# Operand valtype used for an integer compare (i32 when an operand is a b1 value).
def xa_be_wasm_cmp_vt(args, fx):
    a = nth(0, args)
    b = nth(1, args)
    if ((al_eq(xa_air_v_op_tag(a), sym("var")) and
            al_num_eq(xa_be_wasm_lvt(xa_air_v_op_arg1(a), fx), 127)) or
        (al_eq(xa_air_v_op_tag(b), sym("var")) and
            al_num_eq(xa_be_wasm_lvt(xa_air_v_op_arg1(b), fx), 127))):
        return 127
    else:
        return 126

# Lower an integer compare producing b1 (uses `xa-be-wasm-push-cmp` for 1-byte `i64.eqz`/`i32.eqz`).
def xa_be_wasm_cmp(ins, op64, op32, fx, mc, acc):
    r = xa_be_wasm_push_cmp(str(xa_air_inst_op(ins)), xa_air_inst_args(ins), None, fx, mc, acc)
    dn = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
    return cons(xa_be_wasm_set(dn, 127, fx, head(r)), tail(r))

# Lower l.shl/l.shr/l.sar with the AArch64 kit's narrow-type semantics (pre-extend for right shifts, re-wrap).
def xa_be_wasm_shift(ins, kind, fx, mc, acc):
    args = xa_air_inst_args(ins)
    d = head(xa_air_inst_dsts(ins))
    dn = xa_air_v_dst_name(d)
    sk = xa_be_wasm_slot_of(dn, fx)
    dt = xa_be_wasm_tyname(xa_air_v_dst_type(d))
    r0 = xa_be_wasm_op(nth(0, args), 126, None, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc))
    zm = xa_be_wasm_zmask(dt)
    a1 = (cons(131, xa_obj_wasm_i64_const(zm, head(r0))) if (al_equal(kind, "shr") and (not (zm is None))) else (xa_be_wasm_wrap(dt, head(r0)) if (al_equal(kind, "sar") and (not (zm is None))) else head(r0)))
    r1 = xa_be_wasm_op(nth(1, args), 126, None, fx, tail(r0), a1)
    opc = (134 if al_equal(kind, "shl") else (136 if al_equal(kind, "shr") else 135))
    return cons(xa_be_wasm_set_pre(dn, sk, 126, fx, xa_be_wasm_wrap(dt, cons(opc, head(r1)))), tail(r1))

# Lower l.mul.ovf through fast constant-range, power-of-two, and squaring overflow paths.
def xa_be_wasm_mul_ovf(ins, fx, mc, acc):
    return xa_be_wasm_mul_ovf_fast(ins, fx, mc, acc)

# Lower overflow-checked and carry ops producing (result, flag) via constant-RHS and zero-temp fast paths.
def xa_be_wasm_ovf(ins, kind, fx, mc, acc):
    return xa_be_wasm_ovf_fast(ins, kind, fx, mc, acc)

# Lower l.sdiv/l.udiv/l.srem/l.urem via compact constant-divisor fast path or outlined stubs.
def xa_be_wasm_divrem(ins, kind, fx, mc, acc):
    return xa_be_wasm_divrem_diet(ins, kind, fx, mc, acc)

# Inline fallback for l.sdiv/l.udiv/l.srem/l.urem when outlined stubs are absent (unit fixtures).
def xa_be_wasm_divrem_fallback(ins, kind, fx, mc, acc):
    args = xa_air_inst_args(ins)
    d = head(xa_air_inst_dsts(ins))
    dt = xa_be_wasm_tyname(xa_air_v_dst_type(d))
    zm = xa_be_wasm_zmask(dt)
    unsigned = (al_equal(kind, "udiv") or al_equal(kind, "urem"))
    ta = fx.get("ta")
    tb = fx.get("tb")
    r0 = xa_be_wasm_op(nth(0, args), 126, None, fx, mc, acc)
    a0 = xa_obj_wasm_local_set(ta, xa_be_wasm_divrem_norm(unsigned, dt, zm, head(r0)))
    r1 = xa_be_wasm_op(nth(1, args), 126, None, fx, tail(r0), a0)
    a1 = xa_obj_wasm_local_set(tb, xa_be_wasm_divrem_norm(unsigned, dt, zm, head(r1)))
    a2 = xa_be_wasm_asm(
        a1,
        lget(tb),
        op(80),
        if_(64),
        call(nth(0, xa_be_wasm_fn_info("rt_div_zero", mc))),
        unreach(),
        end()
    )
    a3 = xa_be_wasm_str_case(
        kind,
        "udiv"(xa_be_wasm_asm(a2, lget(ta), lget(tb), op(128))),
        "urem"(xa_be_wasm_asm(a2, lget(ta), lget(tb), op(130))),
        else_(
            xa_be_wasm_asm(
                a2,
                lget(tb),
                i64(-1),
                op(81),
                if_(126),
                i64(0),
                lget(ta),
                op(125),
                xa_be_wasm_sdiv_m1_fix(kind),
                else_(),
                lget(ta),
                lget(tb),
                op((127 if al_equal(kind, "sdiv") else 129)),
                end()
            )
        )
    )
    return cons(xa_be_wasm_set(xa_air_v_dst_name(d), 126, fx, xa_be_wasm_wrap(dt, a3)), tail(r1))

# For srem by -1 the result is 0: replace the negation result with 0 (sdiv keeps 0 - a, wrapping MIN).
def xa_be_wasm_sdiv_m1_fix(kind, acc):
    if al_equal(kind, "srem"):
        return xa_obj_wasm_i64_const(0, xa_obj_wasm_drop(acc))
    else:
        return acc

# Lower a float binary op on f64 or f32 by destination type.
def xa_be_wasm_fbin(ins, o64, o32, fx, mc, acc):
    d = head(xa_air_inst_dsts(ins))
    f32p = al_equal(xa_be_wasm_tyname(xa_air_v_dst_type(d)), "f32")
    vt = (125 if al_truthy(f32p) else 124)
    r = xa_be_wasm_op2(xa_air_inst_args(ins), vt, fx, mc, acc)
    return cons(
        xa_be_wasm_set(xa_air_v_dst_name(d), vt, fx, cons((o32 if al_truthy(f32p) else o64), head(r))),
        tail(r)
    )

# Lower l.fmin / l.fmax (exact `(a < b) ? a : b` / `(a > b) ? a : b`) as `select a b (f64.lt|f64.gt a b)`: the
# ordered compare is false on NaN, so NaN and equal (signed-zero) operands pick `b` as on x86-64 and AArch64 (never
# the NaN-propagating, zero-ordering `f64.min` / `f64.max`).
def xa_be_wasm_fminmax(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    d = head(xa_air_inst_dsts(ins))
    tf = fx.get("tf")
    tf2 = fx.get("tf2")
    r0 = xa_be_wasm_op(nth(0, args), 124, None, fx, mc, acc)
    a0 = xa_obj_wasm_local_set(tf, head(r0))
    r1 = xa_be_wasm_op(nth(1, args), 124, None, fx, tail(r0), a0)
    a1 = xa_obj_wasm_local_set(tf2, head(r1))
    ab = xa_obj_wasm_local_get(tf2, xa_obj_wasm_local_get(tf, a1))
    cmp = cons(
        (99 if al_equal(str(xa_air_inst_op(ins)), "l.fmin") else 100),
        xa_obj_wasm_local_get(tf2, xa_obj_wasm_local_get(tf, ab))
    )
    return cons(xa_be_wasm_set(xa_air_v_dst_name(d), 124, fx, xa_obj_wasm_select(cmp)), tail(r1))

# Lower l.fcmp (pred a b) producing b1 (delegates to stack-direct `xa-be-wasm-fcmp-diet`).
def xa_be_wasm_fcmp(ins, fx, mc, acc):
    return xa_be_wasm_fcmp_diet(ins, fx, mc, acc)

# AIR type name of an operand (vars from the value table, immediates by tag).
def xa_be_wasm_opty(op, fx):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        return xa_be_wasm_vty(xa_air_v_op_arg1(op), fx.get("valtbl"))
    else:
        return xa_be_wasm_tyname(xa_air_v_op_type(op, None))

# Lower a plain move-like op (val.bits, ptr<->i64, refine, fix.word with tag0) into the destination.
def xa_be_wasm_move(ins, fx, mc, acc):
    d = head(xa_air_inst_dsts(ins))
    dn = xa_air_v_dst_name(d)
    sk = xa_be_wasm_slot_of(dn, fx)
    vt = xa_be_wasm_lvt(dn, fx)
    r = xa_be_wasm_op(head(xa_air_inst_args(ins)), vt, None, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc))
    return cons(xa_be_wasm_set_pre(dn, sk, vt, fx, head(r)), tail(r))

# Name of the specialized 1-arg 64-bit load helper for constant offset `k`, or nil.
def xa_be_wasm_ld64_off_stub(k):
    if al_num_eq(k, 0):
        return "__wasm_ld64"
    elif al_num_eq(k, -5):
        return "__wasm_ld64_m5"
    elif al_num_eq(k, 3):
        return "__wasm_ld64_3"
    elif al_num_eq(k, 6):
        return "__wasm_ld64_6"
    elif al_num_eq(k, 7):
        return "__wasm_ld64_7"
    elif al_num_eq(k, 8):
        return "__wasm_ld64_8"
    elif al_num_eq(k, 11):
        return "__wasm_ld64_11"
    elif al_num_eq(k, 14):
        return "__wasm_ld64_14"
    elif al_num_eq(k, 15):
        return "__wasm_ld64_15"
    elif al_num_eq(k, 16):
        return "__wasm_ld64_16"
    elif al_num_eq(k, 19):
        return "__wasm_ld64_19"
    elif al_num_eq(k, 24):
        return "__wasm_ld64_24"
    elif al_num_eq(k, 27):
        return "__wasm_ld64_27"
    else:
        return None

# Name of the specialized 2-arg 64-bit store helper for constant offset `k`, or nil.
def xa_be_wasm_st64_off_stub(k):
    if al_num_eq(k, 0):
        return "__wasm_st64"
    elif al_num_eq(k, 8):
        return "__wasm_st64_8"
    elif al_num_eq(k, 16):
        return "__wasm_st64_16"
    elif al_num_eq(k, 24):
        return "__wasm_st64_24"
    elif al_num_eq(k, 32):
        return "__wasm_st64_32"
    else:
        return None

# Lower l.load family: (type T) base off. Outlines 64-bit and i8 loads to low-index helpers.
def xa_be_wasm_emit_load(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    ty = xa_be_wasm_imm_type(args)
    rest = (args if (ty is None) else tail(args))
    d = head(xa_air_inst_dsts(ins))
    dn = xa_air_v_dst_name(d)
    sk = xa_be_wasm_slot_of(dn, fx)
    a0 = xa_be_wasm_slot_pre(sk, fx, acc)
    mty = (xa_be_wasm_tyname(xa_air_v_dst_type(d)) if (ty is None) else ty)
    off = (nth(1, rest) if pairp(tail(rest)) else [sym("imm-i"), 0])
    ld_info = xa_be_wasm_fn_info("__wasm_ld64_o", mc)
    ld8_info = xa_be_wasm_fn_info("__wasm_ld8_o", mc)
    chk_p = al_bool((not (xa_be_wasm_fn_info("__wasm_chk8", mc) is None)))
    if ((not (ld_info is None)) and
        al_num_eq(xa_be_wasm_mem_vt(mty), 126) and
        al_num_eq(xa_be_wasm_mem_width(mty), 8)):
        spec = (
            xa_be_wasm_ld64_off_stub(xa_air_v_op_arg1(off))
            if al_eq(xa_air_v_op_tag(off), sym("imm-i"))
            else None
        )
        r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, a0)
        if (not (spec is None)):
            return cons(
                xa_be_wasm_set_pre(dn, sk, 126, fx, xa_obj_wasm_call(xa_be_wasm_fidx(spec, tail(r0)), head(r0))),
                tail(r0)
            )
        else:
            r1 = xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0))
            return cons(xa_be_wasm_set_pre(dn, sk, 126, fx, xa_obj_wasm_call(nth(0, ld_info), head(r1))), tail(r1))
    elif ((not (ld8_info is None)) and al_equal(mty, "i8")):
        r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, a0)
        if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) and al_num_eq(xa_air_v_op_arg1(off), 0)):
            return cons(
                xa_be_wasm_set_pre(
                    dn,
                    sk,
                    126,
                    fx,
                    xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_ld8", tail(r0)), head(r0))
                ),
                tail(r0)
            )
        else:
            r1 = xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0))
            return cons(xa_be_wasm_set_pre(dn, sk, 126, fx, xa_obj_wasm_call(nth(0, ld8_info), head(r1))), tail(r1))
    elif ((not (xa_be_wasm_fn_info("__wasm_ld32_o", mc) is None)) and al_equal(mty, "i32")):
        r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, a0)
        if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) and al_num_eq(xa_air_v_op_arg1(off), 0)):
            return cons(
                xa_be_wasm_set_pre(
                    dn,
                    sk,
                    126,
                    fx,
                    xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_ld32", tail(r0)), head(r0))
                ),
                tail(r0)
            )
        else:
            r1 = xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0))
            return cons(
                xa_be_wasm_set_pre(
                    dn,
                    sk,
                    126,
                    fx,
                    xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_ld32_o", tail(r1)), head(r1))
                ),
                tail(r1)
            )
    elif al_truthy(chk_p):
        r = xa_be_wasm_addr(nth(0, rest), off, xa_be_wasm_mem_width(mty), fx, mc, a0)
        return cons(
            xa_be_wasm_set_pre(dn, sk, xa_be_wasm_mem_vt(mty), fx, xa_be_wasm_load_ty(mty, head(r))),
            tail(r)
        )
    else:
        r = xa_be_wasm_addr_b(nth(0, rest), off, xa_be_wasm_mem_width(mty), fx, mc, a0)
        return cons(
            xa_be_wasm_set_pre(
                dn,
                sk,
                xa_be_wasm_mem_vt(mty),
                fx,
                xa_be_wasm_load_ty_o(mty, xa_be_wasm_moff(off), head(r))
            ),
            tail(r)
        )

# Lower l.store family: (type T) base off val. Outlines 64-bit and i8 stores to low-index helpers.
def xa_be_wasm_emit_store(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    ty = xa_be_wasm_imm_type(args)
    rest = (args if (ty is None) else tail(args))
    off = nth(1, rest)
    vop = nth(2, rest)
    mty = (xa_be_wasm_opty(vop, fx) if (ty is None) else ty)
    st_info = xa_be_wasm_fn_info("__wasm_st64_o", mc)
    st8_info = xa_be_wasm_fn_info("__wasm_st8_o", mc)
    chk_p = al_bool((not (xa_be_wasm_fn_info("__wasm_chk8", mc) is None)))
    if ((not (st_info is None)) and
        al_num_eq(xa_be_wasm_mem_vt(mty), 126) and
        al_num_eq(xa_be_wasm_mem_width(mty), 8)):
        spec = (
            xa_be_wasm_st64_off_stub(xa_air_v_op_arg1(off))
            if al_eq(xa_air_v_op_tag(off), sym("imm-i"))
            else None
        )
        r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, acc)
        if (not (spec is None)):
            r1 = xa_be_wasm_op(vop, 126, None, fx, tail(r0), head(r0))
            return cons(xa_obj_wasm_call(xa_be_wasm_fidx(spec, tail(r1)), head(r1)), tail(r1))
        else:
            r1 = xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0))
            r2 = xa_be_wasm_op(vop, 126, None, fx, tail(r1), head(r1))
            return cons(xa_obj_wasm_call(nth(0, st_info), head(r2)), tail(r2))
    elif ((not (st8_info is None)) and al_equal(mty, "i8")):
        r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, acc)
        if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) and al_num_eq(xa_air_v_op_arg1(off), 0)):
            r1 = xa_be_wasm_op(vop, 126, None, fx, tail(r0), head(r0))
            return cons(xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_st8", tail(r1)), head(r1)), tail(r1))
        else:
            r1 = xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0))
            r2 = xa_be_wasm_op(vop, 126, None, fx, tail(r1), head(r1))
            return cons(xa_obj_wasm_call(nth(0, st8_info), head(r2)), tail(r2))
    elif ((not (xa_be_wasm_fn_info("__wasm_st32_o", mc) is None)) and al_equal(mty, "i32")):
        r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, acc)
        if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) and al_num_eq(xa_air_v_op_arg1(off), 0)):
            r1 = xa_be_wasm_op(vop, 126, None, fx, tail(r0), head(r0))
            return cons(xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_st32", tail(r1)), head(r1)), tail(r1))
        else:
            r1 = xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0))
            r2 = xa_be_wasm_op(vop, 126, None, fx, tail(r1), head(r1))
            return cons(xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_st32_o", tail(r2)), head(r2)), tail(r2))
    elif al_truthy(chk_p):
        r0 = xa_be_wasm_addr(nth(0, rest), off, xa_be_wasm_mem_width(mty), fx, mc, acc)
        r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), None, fx, tail(r0), head(r0))
        return cons(xa_be_wasm_store_ty(mty, head(r1)), tail(r1))
    else:
        r0 = xa_be_wasm_addr_b(nth(0, rest), off, xa_be_wasm_mem_width(mty), fx, mc, acc)
        r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), None, fx, tail(r0), head(r0))
        return cons(xa_be_wasm_store_ty_o(mty, xa_be_wasm_moff(off), head(r1)), tail(r1))

# Lower l.loadx: (type T) base idx scale off (delegates to outlined `x8`/`x4` stubs when available).
def xa_be_wasm_emit_loadx(ins, fx, mc, acc):
    return xa_be_wasm_emit_loadx_diet(ins, fx, mc, acc)

# Lower l.storex: (type T) base idx scale off val (delegates to outlined `x8`/`x4` stubs when available).
def xa_be_wasm_emit_storex(ins, fx, mc, acc):
    return xa_be_wasm_emit_storex_diet(ins, fx, mc, acc)

# Lower l.store.wb obj off v: single `rt_rem_slot` call (performs the store and records 2-gen/arena barriers).
def xa_be_wasm_emit_store_wb(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    obj = nth(0, args)
    off = nth(1, args)
    v = nth(2, args)
    r0 = xa_be_wasm_op(obj, 126, None, fx, mc, acc)
    r1 = (
        r0
        if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) and al_num_eq(xa_air_v_op_arg1(off), 0))
        else (
            lambda ro:
                cons(cons(124, head(ro)), tail(ro))
        )(xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0)))
    )
    r2 = xa_be_wasm_op(v, 126, None, fx, tail(r1), head(r1))
    return cons(xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_rem_slot", tail(r2))), head(r2)), tail(r2))

# Push the i32 address of a TC slot (+ optional index*8, bounds-checked when dynamic).
def xa_be_wasm_tc_addr(sname, idx, fx, mc, acc):
    sinfo = xa_air_tc_slot_info(sname)
    _ = (
        raise_err(("unsupported on wasm32: unknown TC slot " + str(sname)))
        if (sinfo is None)
        else True
    )
    off = (xa_be_wasm_tc_base() + nth(0, sinfo))
    if (idx is None):
        return cons(xa_obj_wasm_i32_const(off, acc), mc)
    elif al_eq(xa_air_v_op_tag(idx), sym("imm-i")):
        return cons(xa_obj_wasm_i32_const((off + (8 * xa_air_v_op_arg1(idx))), acc), mc)
    else:
        r = xa_be_wasm_op(idx, 126, None, fx, mc, xa_obj_wasm_i64_const(off, acc))
        return cons(
            xa_be_wasm_chk_addr(8, fx, tail(r), cons(124, cons(134, xa_obj_wasm_i64_const(3, head(r))))),
            tail(r)
        )

# Lower l.tc.load: [(type T)] slot [idx] (folds fixed `base` = 4096 and Wasm32 `sandbox` = 0).
def xa_be_wasm_emit_tc_load(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    ty = xa_be_wasm_imm_type(args)
    rem = (args if (ty is None) else tail(args))
    d = head(xa_air_inst_dsts(ins))
    sn = xa_air_v_tc_slot_name(head(rem))
    has_idx = pairp(tail(rem))
    mty = ("f64" if al_truthy(xa_air_v_float_type_p(xa_air_v_dst_type(d))) else "i64")
    if ((not al_truthy(has_idx)) and al_equal(sn, "base")):
        return cons(
            xa_be_wasm_set(xa_air_v_dst_name(d), 126, fx, xa_obj_wasm_i64_const(xa_be_wasm_tc_base(), acc)),
            mc
        )
    elif ((not al_truthy(has_idx)) and al_equal(sn, "sandbox")):
        return cons(xa_be_wasm_set(xa_air_v_dst_name(d), 126, fx, xa_obj_wasm_i64_const(0, acc)), mc)
    else:
        r = xa_be_wasm_tc_addr(sn, (nth(1, rem) if al_truthy(has_idx) else None), fx, mc, acc)
        return cons(
            xa_be_wasm_set(xa_air_v_dst_name(d), xa_be_wasm_mem_vt(mty), fx, xa_be_wasm_load_ty(mty, head(r))),
            tail(r)
        )

# Lower l.tc.store: [(type T)] slot [idx] value.
def xa_be_wasm_emit_tc_store(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    ty = xa_be_wasm_imm_type(args)
    rem = (args if (ty is None) else tail(args))
    n = xa_list_len(rem)
    mty0 = ("i64" if (ty is None) else ty)
    mty = ("f64" if al_equal(mty0, "f64") else "i64")
    r0 = xa_be_wasm_tc_addr(xa_air_v_tc_slot_name(head(rem)), (nth(1, rem) if al_num_eq(n, 3) else None), fx, mc, acc)
    r1 = xa_be_wasm_op(nth(al_wrap((n - 1)), rem), xa_be_wasm_mem_vt(mty), None, fx, tail(r0), head(r0))
    return cons(xa_be_wasm_store_ty(mty, head(r1)), tail(r1))

# Lower l.memcpy dst src n / l.memset dst byte n: calls outlined `__wasm_memcpy`/`__wasm_memset` when present.
def xa_be_wasm_emit_mem_bulk(ins, copy_p, fx, mc, acc):
    args = xa_air_inst_args(ins)
    sinfo = xa_be_wasm_fn_info(("__wasm_memcpy" if al_truthy(copy_p) else "__wasm_memset"), mc)
    if (not (sinfo is None)):
        r0 = xa_be_wasm_op(nth(0, args), 126, None, fx, mc, acc)
        r1 = xa_be_wasm_op(nth(1, args), (126 if al_truthy(copy_p) else 127), None, fx, tail(r0), head(r0))
        r2 = xa_be_wasm_op(nth(2, args), 126, None, fx, tail(r1), head(r1))
        return cons(xa_obj_wasm_call(nth(0, sinfo), head(r2)), tail(r2))
    else:
        tc = fx.get("tc")
        r0 = xa_be_wasm_op(nth(2, args), 126, None, fx, mc, acc)
        a0 = xa_be_wasm_asm(
            head(r0),
            ltee(tc),
            i64(0),
            op(85),
            if_(64),
            lget(tc),
            gget(xa_be_wasm_g_memlim()),
            op(86),
            xa_be_wasm_oob_br()
        )
        r1 = xa_be_wasm_op(nth(0, args), 126, None, fx, tail(r0), a0)
        a1 = xa_be_wasm_chk_range(tc, fx, tail(r1), xa_be_wasm_chk_addr(1, fx, tail(r1), xa_obj_wasm_local_tee(fx.get("ta"), head(r1))))
        r2 = (
            (
                lambda r:
                    cons(
                        xa_be_wasm_chk_range(tc, fx, tail(r), xa_be_wasm_chk_addr(1, fx, tail(r), xa_obj_wasm_local_tee(fx.get("ta"), head(r)))),
                        tail(r)
                    )
            )(xa_be_wasm_op(nth(1, args), 126, None, fx, tail(r1), a1))
            if al_truthy(copy_p)
            else xa_be_wasm_op(nth(1, args), 127, None, fx, tail(r1), a1)
        )
        a3 = xa_be_wasm_asm(head(r2), lget(tc), op(167))
        a4 = (xa_obj_wasm_memory_copy(a3) if al_truthy(copy_p) else xa_obj_wasm_memory_fill(a3))
        return cons(xa_obj_wasm_end(a4), tail(r2))

# Lower l.cas / l.xadd / l.xchg as plain read-modify-write (wasm32 modules are single-threaded).
def xa_be_wasm_emit_atomic(ins, kind, fx, mc, acc):
    args = xa_air_inst_args(ins)
    ty = xa_be_wasm_imm_type(args)
    rem = (args if (ty is None) else tail(args))
    dsts = xa_air_inst_dsts(ins)
    mty = (xa_be_wasm_tyname(xa_air_v_dst_type(head(dsts))) if (ty is None) else ty)
    mvt = xa_be_wasm_mem_vt(mty)
    ta = fx.get("ta")
    ti = fx.get("ti")
    tb = fx.get("tb")
    r0 = xa_be_wasm_addr(nth(0, rem), nth(1, rem), xa_be_wasm_mem_width(mty), fx, mc, acc)
    a0 = xa_obj_wasm_local_set(ti, head(r0))
    old_a = xa_be_wasm_load_ty(mty, xa_obj_wasm_local_get(ti, a0))
    a1 = xa_obj_wasm_local_set(tb, xa_be_wasm_conv(mvt, 126, old_a))
    if al_equal(kind, "cas"):
        r1 = xa_be_wasm_op(nth(2, rem), 126, None, fx, tail(r0), xa_obj_wasm_local_get(tb, a1))
        a2 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (lambda __th_4: xa_obj_wasm_local_get(ti, __th_4))(xa_obj_wasm_if(64, __th_3))
                        )(xa_obj_wasm_local_tee(fx.get("ti2"), __th_2))
                )(xa_obj_wasm_op(81, __th_1))
        )(xa_be_wasm_wrap(mty, head(r1)))
        r2 = xa_be_wasm_op(nth(3, rem), mvt, None, fx, tail(r1), a2)
        a3 = (
            lambda __th_1:
                (lambda __th_2: xa_obj_wasm_end(__th_2))(xa_be_wasm_store_ty(mty, __th_1))
        )(head(r2))
        a4 = (
            xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, xa_obj_wasm_local_get(tb, a3))
            if pairp(dsts)
            else a3
        )
        a5 = (
            xa_be_wasm_set(xa_air_v_dst_name(nth(1, dsts)), 127, fx, xa_obj_wasm_local_get(fx.get("ti2"), a4))
            if (xa_list_len(dsts) >= 2)
            else a4
        )
        return cons(a5, tail(r2))
    else:
        a2 = xa_obj_wasm_local_get(ti, a1)
        r1 = xa_be_wasm_op(nth(2, rem), 126, None, fx, tail(r0), (xa_obj_wasm_local_get(tb, a2) if al_equal(kind, "xadd") else a2))
        a3 = (cons(124, head(r1)) if al_equal(kind, "xadd") else head(r1))
        a4 = xa_be_wasm_store_ty(mty, xa_be_wasm_conv(126, mvt, a3))
        a5 = (
            xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, xa_obj_wasm_local_get(tb, a4))
            if pairp(dsts)
            else a4
        )
        return cons(a5, tail(r1))

# Syscall names emulated by `rt_wasm_sys_<name>` routines.
def xa_be_wasm_sys_routine_p(nm):
    return (
        al_equal(nm, "mmap") or
        (
            al_equal(nm, "munmap") or
            (
                al_equal(nm, "write") or
                (
                    al_equal(nm, "read") or
                    (al_equal(nm, "exit_group") or (al_equal(nm, "exit") or al_equal(nm, "clock_gettime")))
                )
            )
        )
    )

# Model the few portable runtime probes with defined single-instance behavior.
def xa_be_wasm_sys_const(nm):
    return xa_be_wasm_str_case(
        nm,
        ("futex"(
            "sched_yield",
            "nanosleep",
            "madvise",
            "mprotect",
            "rt_sigaction",
            "rt_sigprocmask",
            "sigaltstack",
            "close",
            "fsync",
            "membarrier",
            "set_robust_list",
            "munlock",
            "mlock",
            "getuid",
            "geteuid",
            "getgid",
            "getegid"
        ))(0),
        ("getpid"("gettid", "getppid"))(1),
        else_(None)
    )

# Format a user-facing diagnostic for an unsupported syscall on wasm32.
def xa_be_wasm_unsup_sys_msg(nm, wasi):
    if (al_equal(nm, "openat") or
        al_equal(nm, "open") or
        al_equal(nm, "statx") or
        al_equal(nm, "newfstatat") or
        al_equal(nm, "fstat") or
        al_equal(nm, "stat") or
        al_equal(nm, "lstat") or
        al_equal(nm, "unlinkat") or
        al_equal(nm, "unlink") or
        al_equal(nm, "mkdirat") or
        al_equal(nm, "mkdir") or
        al_equal(nm, "renameat") or
        al_equal(nm, "rename") or
        al_equal(nm, "getdents64") or
        al_equal(nm, "readlinkat") or
        al_equal(nm, "getcwd") or
        al_equal(nm, "ftruncate") or
        al_equal(nm, "fallocate") or
        al_equal(nm, "lseek")):
        return ("unsupported on " + ("wasm32-wasi" if al_truthy(wasi) else "wasm32") + ": filesystem access (" + ("open" if al_equal(nm, "openat") else ("stat" if al_equal(nm, "statx") else nm)) + ")")
    else:
        return ("unsupported on wasm32: syscall " + nm)

# Lower a supported syscall to emulation or a documented probe result.
def xa_be_wasm_emit_sys(ins, bi, ii, fx, mc, acc):
    args = xa_air_inst_args(ins)
    nm = string_downcase(str(xa_air_v_op_arg1(head(args))))
    dsts = xa_air_inst_dsts(ins)
    rnm = ("rt_wasm_sys_" + nm)
    if (al_truthy(xa_be_wasm_sys_routine_p(nm)) and (not (xa_be_wasm_fn_info(rnm, mc) is None))):
        info = xa_be_wasm_fn_info(rnm, mc)
        np = xa_list_len(nth(1, info))
        cargs = xa_be_wasm_take_pad(tail(args), np, None)
        r = xa_be_wasm_ops(cargs, xa_be_wasm_info_pvts(info), fx, mc, acc)
        a1 = xa_obj_wasm_call(nth(0, info), head(r))
        return cons(
            (
                xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, a1)
                if pairp(dsts)
                else xa_obj_wasm_drop(a1)
            ),
            tail(r)
        )
    else:
        v = xa_be_wasm_sys_const(nm)
        if (v is None):
            raise RuntimeError(xa_be_wasm_unsup_sys_msg(nm, mc.get("wasi")))
        else:
            return cons(
                (
                    xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, xa_obj_wasm_i64_const(v, acc))
                    if pairp(dsts)
                    else acc
                ),
                mc
            )

# Take exactly n operands, padding with (imm-i 0).
def xa_be_wasm_take_pad(xs, n, acc):
    if (n <= 0):
        return reverse(acc)
    elif (xs is None):
        return xa_be_wasm_take_pad(None, al_wrap((n - 1)), cons([sym("imm-i"), 0], acc))
    else:
        return xa_be_wasm_take_pad(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))

# Store nil into every shadow slot not holding a value live across safepoint (bi, ii) (arena-exit scrub).
def xa_be_wasm_scrub(live, fx, acc):
    return xa_be_wasm_scrub_loop(0, fx.get("N"), xa_be_wasm_set_add_list(xa_be_wasm_slot_ids(live, fx, None), {}), fx, acc)

# Map live names to their slot indices.
def xa_be_wasm_slot_ids(names, fx, acc):
    if (names is None):
        return acc
    else:
        return xa_be_wasm_slot_ids(tail(names), fx, cons(fx.get("slots").get(head(names)), acc))

# Scrub loop over slot indices.
def xa_be_wasm_scrub_loop(k, n, keep, fx, acc):
    if (k >= n):
        return acc
    else:
        return xa_be_wasm_scrub_loop(al_wrap((k + 1)), n, keep, fx, (
            acc
            if (not (keep.get(k) is None))
            else (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    xa_obj_wasm_mem(55, 3, al_wrap((8 * k)), __th_3)
                            )(xa_obj_wasm_i64_const(7, __th_2))
                    )(xa_obj_wasm_local_get(fx.get("tsb"), __th_1))
            )(acc)
        ))

# Lower h.arena.exit: scrub dead slots, then rt_arena_exit (one value) or rt_arena_exit_mv (staged values).
def xa_be_wasm_emit_arena_exit(ins, bi, ii, fx, mc, acc):
    args = xa_air_inst_args(ins)
    dsts = xa_air_inst_dsts(ins)
    xs = xa_be_wasm_across(bi, ii, fx)
    a0 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, acc)
    if (xa_list_len(dsts) <= 1):
        r = (
            xa_be_wasm_op(head(args), 126, None, fx, mc, a0)
            if pairp(args)
            else cons(xa_obj_wasm_i64_const(7, a0), mc)
        )
        a1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_arena_exit", mc)), __th_4)
                                )(xa_obj_wasm_local_get(fx.get("ta"), __th_3))
                        )(xa_be_wasm_scrub(xs, fx, __th_2))
                )(xa_obj_wasm_local_set(fx.get("ta"), __th_1))
        )(head(r))
        a2 = (
            xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, a1)
            if pairp(dsts)
            else xa_obj_wasm_drop(a1)
        )
        return cons(xa_be_wasm_reload_at(bi, ii, xs, fx, a2), tail(r))
    else:
        r = xa_be_wasm_stage(args, 0, fx, mc, a0)
        keep = xa_be_wasm_scrub_keep_stage(xs, xa_list_len(args), fx)
        a1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_arena_exit_mv", mc)), __th_2)
                )(xa_be_wasm_scrub_loop(0, fx.get("N"), keep, fx, __th_1))
        )(head(r))
        a2 = xa_be_wasm_clear_stage(xa_list_len(args), fx, xa_be_wasm_unstage(dsts, 0, fx, a1))
        return cons(xa_be_wasm_reload_at(bi, ii, xs, fx, a2), tail(r))

# Keep-set for multi-value arena exit: live slots plus the staged result slots.
def xa_be_wasm_scrub_keep_stage(live, n, fx):
    return xa_be_wasm_keep_range(fx.get("K"), n, xa_be_wasm_set_add_list(xa_be_wasm_slot_ids(live, fx, None), {}))

# Add slot indices base..base+n-1 to a keep set.
def xa_be_wasm_keep_range(base, n, m):
    if (n <= 0):
        return m
    else:
        return xa_be_wasm_keep_range(al_wrap((base + 1)), al_wrap((n - 1)), map_put(m, base, True))

# Move staged stage-slot values back into destinations.
def xa_be_wasm_unstage(dsts, j, fx, acc):
    if (dsts is None):
        return acc
    else:
        return xa_be_wasm_unstage(tail(dsts), al_wrap((j + 1)), fx, xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_obj_wasm_mem(41, 3, al_wrap((8 * al_wrap((fx.get("K") + j)))), __th_2)
                )(xa_obj_wasm_local_get(fx.get("tsb"), __th_1))
        )(acc)))

# Lower conversion/bit ops with a single operand.
def xa_be_wasm_emit_unary(ins, op, fx, mc, acc):
    args = xa_air_inst_args(ins)
    ty = xa_be_wasm_imm_type(args)
    src = (head(args) if (ty is None) else nth(1, args))
    d = head(xa_air_inst_dsts(ins))
    dn = xa_air_v_dst_name(d)
    dt = xa_be_wasm_tyname(xa_air_v_dst_type(d))
    sty = xa_be_wasm_opty(src, fx)
    return xa_be_wasm_str_case(
        op,
        "l.zext"(
            (
                (
                    lambda r:
                        cons(xa_be_wasm_set(dn, 126, fx, cons(173, head(r))), tail(r))
                )(xa_be_wasm_op(src, 127, None, fx, mc, acc))
                if al_equal(sty, "b1")
                else (
                    lambda r:
                        (
                            lambda zm:
                                cons(
                                    xa_be_wasm_set(dn, 126, fx, (head(r) if (zm is None) else (cons(173, cons(167, head(r))) if al_num_eq(zm, 4294967295) else cons(131, xa_obj_wasm_i64_const(zm, head(r)))))),
                                    tail(r)
                                )
                        )(xa_be_wasm_zmask(sty))
                )(xa_be_wasm_op(src, 126, None, fx, mc, acc))
            )
        ),
        "l.sext"(
            (
                (
                    lambda r:
                        cons(xa_be_wasm_set(dn, 126, fx, cons(125, cons(173, head(r)))), tail(r))
                )(xa_be_wasm_op(src, 127, None, fx, mc, xa_obj_wasm_i64_const(0, acc)))
                if al_equal(sty, "b1")
                else (
                    lambda r:
                        cons(xa_be_wasm_set(dn, 126, fx, xa_be_wasm_wrap(dt, xa_be_wasm_wrap(sty, head(r)))), tail(r))
                )(xa_be_wasm_op(src, 126, None, fx, mc, acc))
            )
        ),
        "l.trunc"(
            (
                (
                    lambda r:
                        cons(xa_be_wasm_set(dn, 127, fx, cons(113, xa_obj_wasm_i32_const(1, cons(167, head(r))))), tail(r))
                )(xa_be_wasm_op(src, 126, None, fx, mc, acc))
                if al_equal(dt, "b1")
                else (
                    lambda r:
                        cons(xa_be_wasm_set(dn, 126, fx, xa_be_wasm_wrap(dt, head(r))), tail(r))
                )(xa_be_wasm_op(src, 126, None, fx, mc, acc))
            )
        ),
        "l.bitcast"(
            (
                lambda svt:
                    (
                        lambda dvt:
                            (cons(xa_be_wasm_set(dn, 124, fx, xa_obj_wasm_f64_const_bits(xa_air_v_op_arg1(src), acc)), mc) if (al_eq(xa_air_v_op_tag(src), sym("imm-i")) and al_num_eq(dvt, 124)) else (cons(xa_be_wasm_set(dn, 125, fx, xa_obj_wasm_f32_const_bits(xa_air_v_op_arg1(src), acc)), mc) if (al_eq(xa_air_v_op_tag(src), sym("imm-i")) and al_num_eq(dvt, 125)) else (
                                lambda r:
                                    (
                                        lambda a1:
                                            (
                                                lambda a2:
                                                    cons(xa_be_wasm_set(dn, dvt, fx, a2), tail(r))
                                            )((
                                                    cons(196, a1)
                                                    if (al_num_eq(dvt, 126) and al_equal(dt, "i32") and (not al_num_eq(svt, 125)))
                                                    else a1
                                                ))
                                    )((cons(172, cons(188, head(r))) if (al_num_eq(svt, 125) and al_num_eq(dvt, 126)) else (cons(190, cons(167, head(r))) if (al_num_eq(svt, 126) and al_num_eq(dvt, 125)) else xa_be_wasm_conv(svt, dvt, head(r)))))
                            )(xa_be_wasm_op(src, svt, None, fx, mc, acc))))
                    )(xa_be_wasm_vt(dt))
            )(xa_be_wasm_vt(sty))
        ),
        "l.not"(
            (
                (
                    lambda r:
                        cons(xa_be_wasm_set(dn, 127, fx, cons(69, head(r))), tail(r))
                )(xa_be_wasm_op(src, 127, None, fx, mc, acc))
                if al_equal(dt, "b1")
                else (
                    lambda r:
                        cons(
                            xa_be_wasm_set(dn, 126, fx, xa_be_wasm_wrap(dt, cons(133, xa_obj_wasm_i64_const(-1, head(r))))),
                            tail(r)
                        )
                )(xa_be_wasm_op(src, 126, None, fx, mc, acc))
            )
        ),
        "l.neg"(
            (
                lambda r:
                    cons(xa_be_wasm_set(dn, 126, fx, xa_be_wasm_wrap(dt, cons(125, head(r)))), tail(r))
            )(xa_be_wasm_op(src, 126, None, fx, mc, xa_obj_wasm_i64_const(0, acc)))
        ),
        "l.clz"(
            (
                lambda r:
                    cons(xa_be_wasm_set(dn, 126, fx, cons(121, head(r))), tail(r))
            )(xa_be_wasm_op(src, 126, None, fx, mc, acc))
        ),
        "l.ctz"(
            (
                lambda r:
                    cons(xa_be_wasm_set(dn, 126, fx, cons(122, head(r))), tail(r))
            )(xa_be_wasm_op(src, 126, None, fx, mc, acc))
        ),
        "l.popcnt"(
            (
                lambda r:
                    (
                        lambda zm:
                            (
                                lambda a1:
                                    cons(xa_be_wasm_set(dn, 126, fx, cons(123, a1)), tail(r))
                            )((head(r) if (zm is None) else cons(131, xa_obj_wasm_i64_const(zm, head(r)))))
                    )(xa_be_wasm_zmask(dt))
            )(xa_be_wasm_op(src, 126, None, fx, mc, acc))
        ),
        "l.bswap"(
            (
                lambda r:
                    (
                        lambda a1:
                            (
                                lambda a2:
                                    cons(xa_be_wasm_set(dn, 126, fx, a2), tail(r))
                            )(xa_be_wasm_str_case(
                                    dt,
                                    "i8"(cons(194, head(r))),
                                    "i16"(cons(195, cons(135, xa_obj_wasm_i64_const(48, a1)))),
                                    "i32"(cons(196, cons(135, xa_obj_wasm_i64_const(32, a1)))),
                                    else_(a1)
                                ))
                    )(xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_wasm_bswap64", mc)), head(r)))
            )(xa_be_wasm_op(src, 126, None, fx, mc, acc))
        ),
        "l.fsqrt"(
            (
                lambda f32p:
                    (
                        lambda r:
                            cons(
                                xa_be_wasm_set(dn, (125 if al_truthy(f32p) else 124), fx, cons((145 if al_truthy(f32p) else 159), head(r))),
                                tail(r)
                            )
                    )(xa_be_wasm_op(src, (125 if al_truthy(f32p) else 124), None, fx, mc, acc))
            )(al_equal(dt, "f32"))
        ),
        ("l.ffloor"("l.fceil", "l.ftrunc"))(
            (
                lambda r:
                    (
                        lambda wop:
                            cons(xa_be_wasm_set(dn, 124, fx, cons(wop, head(r))), tail(r))
                    )((155 if al_equal(op, "l.fceil") else (156 if al_equal(op, "l.ffloor") else 157)))
            )(xa_be_wasm_op(src, 124, None, fx, mc, acc))
        ),
        "l.cvt.i64.f64"(
            (
                lambda sinfo:
                    (
                        lambda r:
                            (
                                cons(xa_be_wasm_set(dn, 126, fx, xa_obj_wasm_call(nth(0, sinfo), head(r))), tail(r))
                                if (not (sinfo is None))
                                else (
                                    lambda tf:
                                        (
                                            lambda a1:
                                                cons(xa_be_wasm_set(dn, 126, fx, a1), tail(r))
                                        )(xa_be_wasm_asm(
                                                head(r),
                                                ltee(tf),
                                                lget(tf),
                                                op(97),
                                                lget(tf),
                                                f64b(-4332462841530417152),
                                                op(102),
                                                op(113),
                                                lget(tf),
                                                f64b(4890909195324358656),
                                                op(99),
                                                op(113),
                                                if_(126),
                                                lget(tf),
                                                op(176),
                                                else_(),
                                                i64(-9223372036854775808),
                                                end()
                                            ))
                                )(fx.get("tf"))
                            )
                    )(xa_be_wasm_op(src, 124, None, fx, mc, acc))
            )(xa_be_wasm_fn_info("__wasm_f64_to_i64", mc))
        ),
        "l.cvt.f64.i64"(
            (
                lambda f32p:
                    (
                        lambda r:
                            cons(
                                xa_be_wasm_set(dn, (125 if al_truthy(f32p) else 124), fx, cons((180 if al_truthy(f32p) else 185), head(r))),
                                tail(r)
                            )
                    )(xa_be_wasm_op(src, 126, None, fx, mc, acc))
            )(al_equal(dt, "f32"))
        ),
        "l.cvt.f32.f64"(
            (
                lambda r:
                    cons(xa_be_wasm_set(dn, 125, fx, cons(182, head(r))), tail(r))
            )(xa_be_wasm_op(src, 124, None, fx, mc, acc))
        ),
        "l.cvt.f64.f32"(
            (
                lambda r:
                    cons(xa_be_wasm_set(dn, 124, fx, cons(187, head(r))), tail(r))
            )(xa_be_wasm_op(src, 125, None, fx, mc, acc))
        ),
        else_(raise_err(("unsupported on wasm32: " + op)))
    )

# Lower l.rotr32 x k (32-bit rotate; sign-extended for i32 destinations, zero-extended otherwise).
def xa_be_wasm_emit_rotr32(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    d = head(xa_air_inst_dsts(ins))
    r0 = xa_be_wasm_op(nth(0, args), 127, None, fx, mc, acc)
    r1 = xa_be_wasm_op(nth(1, args), 127, None, fx, tail(r0), head(r0))
    a2 = cons(
        (172 if al_equal(xa_be_wasm_tyname(xa_air_v_dst_type(d)), "i32") else 173),
        cons(120, head(r1))
    )
    return cons(xa_be_wasm_set(xa_air_v_dst_name(d), 126, fx, a2), tail(r1))

# Lower l.select c a b with numeric wasm `select`.
def xa_be_wasm_emit_select(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    d = head(xa_air_inst_dsts(ins))
    dn = xa_air_v_dst_name(d)
    sk = xa_be_wasm_slot_of(dn, fx)
    vt = xa_be_wasm_lvt(dn, fx)
    r0 = xa_be_wasm_op(nth(1, args), vt, None, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc))
    r1 = xa_be_wasm_op(nth(2, args), vt, None, fx, tail(r0), head(r0))
    r2 = xa_be_wasm_op(nth(0, args), 127, None, fx, tail(r1), head(r1))
    return cons(xa_be_wasm_set_pre(dn, sk, vt, fx, xa_obj_wasm_select(head(r2))), tail(r2))

# Lower l.sym.addr: function symbols become closure-thunk table slots, data symbols their linear address.
def xa_be_wasm_emit_sym_addr(ins, fx, mc, acc):
    lbl = str(xa_air_v_op_arg1(head(xa_air_inst_args(ins))))
    dn = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
    fnm = xa_be_wasm_code_lbl_name(lbl, mc)
    if (fnm is None):
        return cons(xa_be_wasm_set(dn, 126, fx, xa_be_wasm_addr64(lbl, 0, acc)), mc)
    else:
        return cons(xa_be_wasm_set(dn, 126, fx, cons([sym("tslot"), fnm], acc)), mc)

# Lower a call to the named intrinsic with no operands, storing an i64 result into the first destination.
def xa_be_wasm_emit_nullary_call(ins, nm, pre, fx, mc, acc):
    a1 = xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info(nm, mc)), xa_be_wasm_acc_append(pre, acc))
    dsts = xa_air_inst_dsts(ins)
    return cons(
        (
            xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, a1)
            if pairp(dsts)
            else xa_obj_wasm_drop(a1)
        ),
        mc
    )

# Main per-instruction AIR-L -> wasm lowering dispatcher (every opcode lowered or rejected explicitly).
def xa_be_wasm_lower_inst(ins, bi, ii, fx, mc, acc):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    dsts = xa_air_inst_dsts(ins)
    d0 = (xa_air_v_dst_name(head(dsts)) if pairp(dsts) else None)
    return xa_be_wasm_str_case(
        op,
        ("h.const"("l.fix.word", "l.tag", "l.addr"))(xa_be_wasm_emit_slot_op(ins, op, d0, fx, mc, acc)),
        "l.add"("l.ptr.add")(xa_be_wasm_alu(ins, 124, 106, fx, mc, acc)),
        "l.sub"(xa_be_wasm_alu(ins, 125, 107, fx, mc, acc)),
        "l.mul"(xa_be_wasm_alu(ins, 126, 108, fx, mc, acc)),
        "l.and"(xa_be_wasm_alu(ins, 131, 113, fx, mc, acc)),
        "l.or"(xa_be_wasm_alu(ins, 132, 114, fx, mc, acc)),
        "l.xor"(xa_be_wasm_alu(ins, 133, 115, fx, mc, acc)),
        "l.eq"(xa_be_wasm_cmp(ins, 81, 70, fx, mc, acc)),
        "l.ne"(xa_be_wasm_cmp(ins, 82, 71, fx, mc, acc)),
        "l.lt"(xa_be_wasm_cmp(ins, 83, 72, fx, mc, acc)),
        "l.le"(xa_be_wasm_cmp(ins, 87, 76, fx, mc, acc)),
        "l.gt"(xa_be_wasm_cmp(ins, 85, 74, fx, mc, acc)),
        "l.ge"(xa_be_wasm_cmp(ins, 89, 78, fx, mc, acc)),
        "l.ult"(xa_be_wasm_cmp(ins, 84, 73, fx, mc, acc)),
        "l.ule"(xa_be_wasm_cmp(ins, 88, 77, fx, mc, acc)),
        "l.ugt"(xa_be_wasm_cmp(ins, 86, 75, fx, mc, acc)),
        "l.uge"(xa_be_wasm_cmp(ins, 90, 79, fx, mc, acc)),
        "l.shl"(xa_be_wasm_shift(ins, "shl", fx, mc, acc)),
        "l.shr"(xa_be_wasm_shift(ins, "shr", fx, mc, acc)),
        "l.sar"(xa_be_wasm_shift(ins, "sar", fx, mc, acc)),
        "l.add.ovf"(xa_be_wasm_ovf(ins, "add", fx, mc, acc)),
        "l.sub.ovf"(xa_be_wasm_ovf(ins, "sub", fx, mc, acc)),
        "l.mul.ovf"(xa_be_wasm_mul_ovf(ins, fx, mc, acc)),
        "l.add.c"(xa_be_wasm_ovf(ins, "addc", fx, mc, acc)),
        "l.sub.c"(xa_be_wasm_ovf(ins, "subc", fx, mc, acc)),
        "l.sdiv"(xa_be_wasm_divrem(ins, "sdiv", fx, mc, acc)),
        "l.udiv"(xa_be_wasm_divrem(ins, "udiv", fx, mc, acc)),
        "l.srem"(xa_be_wasm_divrem(ins, "srem", fx, mc, acc)),
        "l.urem"(xa_be_wasm_divrem(ins, "urem", fx, mc, acc)),
        "l.mulh"("l.umulh")(
            (
                lambda r:
                    cons(
                        xa_be_wasm_set(d0, 126, fx, xa_obj_wasm_call(
                            nth(0, xa_be_wasm_fn_info(("rt_wasm_mulh" if al_equal(op, "l.mulh") else "rt_wasm_umulh"), mc)),
                            head(r)
                        )),
                        tail(r)
                    )
            )(xa_be_wasm_op2(args, 126, fx, mc, acc))
        ),
        "l.select"(xa_be_wasm_emit_select(ins, fx, mc, acc)),
        ("l.val.bits"("l.ptr.to.i64", "l.i64.to.ptr", "l.val.from.i64", "h.refine"))(xa_be_wasm_move(ins, fx, mc, acc)),
        ("l.load"("l.load.imm", "l.load.acq", "l.load.sc"))(xa_be_wasm_emit_load_opt(ins, bi, ii, fx, mc, acc)),
        ("l.store"("l.store.rel", "l.store.sc"))(xa_be_wasm_emit_store_opt(ins, bi, ii, fx, mc, acc)),
        "l.loadx"(xa_be_wasm_emit_loadx_opt(ins, bi, ii, fx, mc, acc)),
        "l.storex"(xa_be_wasm_emit_storex_opt(ins, bi, ii, fx, mc, acc)),
        "l.store.wb"(xa_be_wasm_emit_store_wb(ins, fx, mc, acc)),
        "l.alloc"(xa_be_wasm_emit_alloc(ins, bi, ii, fx, mc, acc)),
        "l.alloc.fill"(xa_be_wasm_emit_alloc_fill(ins, bi, ii, fx, mc, acc)),
        "l.alloca"(
            (
                lambda off:
                    cons(
                        xa_be_wasm_set(d0, 126, fx, (
                            xa_be_wasm_asm(acc, lget(fx.get("tlow")), op(173))
                            if al_num_eq(off, 0)
                            else xa_be_wasm_asm(acc, lget(fx.get("tlow")), op(173), i64(off), op(124))
                        )),
                        mc
                    )
            )(fx.get("alloca").get(d0))
        ),
        "l.hp.get"(cons(xa_be_wasm_set(d0, 126, fx, xa_obj_wasm_global_get(xa_be_wasm_g_hp(), acc)), mc)),
        "l.hl.get"(cons(xa_be_wasm_set(d0, 126, fx, xa_obj_wasm_global_get(xa_be_wasm_g_hl(), acc)), mc)),
        "l.fp.get"(cons(xa_be_wasm_set(d0, 126, fx, xa_obj_wasm_global_get(xa_be_wasm_g_fp(), acc)), mc)),
        "l.clo.self"(cons(xa_be_wasm_set(d0, 126, fx, xa_obj_wasm_global_get(xa_be_wasm_g_clo(), acc)), mc)),
        "l.hp.set"(
            (
                lambda r:
                    cons(xa_obj_wasm_global_set(xa_be_wasm_g_hp(), head(r)), tail(r))
            )(xa_be_wasm_op(head(args), 126, None, fx, mc, acc))
        ),
        "l.hl.set"(
            (
                lambda r:
                    cons(xa_obj_wasm_global_set(xa_be_wasm_g_hl(), head(r)), tail(r))
            )(xa_be_wasm_op(head(args), 126, None, fx, mc, acc))
        ),
        "l.sym.addr"(xa_be_wasm_emit_sym_addr(ins, fx, mc, acc)),
        "l.tc.load"(xa_be_wasm_emit_tc_load(ins, fx, mc, acc)),
        "l.tc.store"(xa_be_wasm_emit_tc_store(ins, fx, mc, acc)),
        "l.memcpy"(xa_be_wasm_emit_mem_bulk(ins, True, fx, mc, acc)),
        "l.memset"(xa_be_wasm_emit_mem_bulk(ins, None, fx, mc, acc)),
        "l.cas"(xa_be_wasm_emit_atomic(ins, "cas", fx, mc, acc)),
        "l.xadd"(xa_be_wasm_emit_atomic(ins, "xadd", fx, mc, acc)),
        "l.xchg"(xa_be_wasm_emit_atomic(ins, "xchg", fx, mc, acc)),
        "l.fadd"(xa_be_wasm_fbin(ins, 160, 146, fx, mc, acc)),
        "l.fsub"(xa_be_wasm_fbin(ins, 161, 147, fx, mc, acc)),
        "l.fmul"(xa_be_wasm_fbin(ins, 162, 148, fx, mc, acc)),
        "l.fdiv"(xa_be_wasm_fbin(ins, 163, 149, fx, mc, acc)),
        "l.fma"(xa_be_wasm_emit_fma(ins, None, fx, mc, acc)),
        "l.fmsub"(xa_be_wasm_emit_fma(ins, True, fx, mc, acc)),
        "l.f16.widen"(xa_be_wasm_emit_f16(ins, True, fx, mc, acc)),
        "l.f16.narrow"(xa_be_wasm_emit_f16(ins, None, fx, mc, acc)),
        "l.fcmp"(xa_be_wasm_fcmp(ins, fx, mc, acc)),
        "l.fmin"("l.fmax")(xa_be_wasm_fminmax(ins, fx, mc, acc)),
        ("l.zext"(
            "l.sext",
            "l.trunc",
            "l.bitcast",
            "l.not",
            "l.neg",
            "l.clz",
            "l.ctz",
            "l.popcnt",
            "l.bswap",
            "l.fsqrt",
            "l.ffloor",
            "l.fceil",
            "l.ftrunc",
            "l.cvt.i64.f64",
            "l.cvt.f64.i64",
            "l.cvt.f32.f64",
            "l.cvt.f64.f32"
        ))(xa_be_wasm_emit_unary(ins, op, fx, mc, acc)),
        "l.rotr32"(xa_be_wasm_emit_rotr32(ins, fx, mc, acc)),
        "l.cycles"(xa_be_wasm_emit_nullary_call(ins, "rt_wasm_clock_ns", xa_obj_wasm_i64_const(1, None), fx, mc, acc)),
        "l.cpu.has"(cons(xa_be_wasm_set(d0, 126, fx, xa_obj_wasm_i64_const(0, acc)), mc)),
        "l.fence"(
            (
                raise_err("unsupported on wasm32: native hardware I/O fence")
                if al_truthy(xa_air_v_io_fence_ord(args, xa_air_inst_attrs(ins)))
                else cons(acc, mc)
            )
        ),
        ("l.spin-hint"("l.icache.flush", "v.zeroupper"))(cons(acc, mc)),
        "l.sys"(xa_be_wasm_emit_sys(ins, bi, ii, fx, mc, acc)),
        ("call"("call.u", "call.rt"))(xa_be_wasm_emit_call(ins, bi, ii, fx, mc, acc)),
        "call.clo"("h.mv.call")(xa_be_wasm_emit_call_clo(ins, bi, ii, fx, mc, acc)),
        "call.ext"("call.ext.raw")(xa_be_wasm_emit_call_ext(ins, bi, ii, fx, mc, acc)),
        "h.clo.new"(xa_be_wasm_emit_clo_new(ins, bi, ii, fx, mc, acc)),
        "h.arena.enter"(
            (
                lambda xs:
                    cons(
                        xa_be_wasm_asm(
                            acc,
                            xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx),
                            call(nth(0, xa_be_wasm_fn_info("rt_arena_enter", mc))),
                            xa_be_wasm_reload_at(bi, ii, xs, fx)
                        ),
                        mc
                    )
            )(xa_be_wasm_across(bi, ii, fx))
        ),
        "h.arena.exit"(xa_be_wasm_emit_arena_exit(ins, bi, ii, fx, mc, acc)),
        ("v.add"("v.sub", "v.mul", "v.div", "v.min", "v.max", "v.and", "v.or", "v.xor", "v.cmpeq", "v.cmpgt"))(xa_be_wasm_emit_vbin(ins, op, fx, mc, acc)),
        "v.sqrt"(xa_be_wasm_emit_vsqrt(ins, fx, mc, acc)),
        "v.fma"(xa_be_wasm_emit_vfma(ins, fx, mc, acc)),
        "v.f16.widen"(xa_be_wasm_emit_vf16(ins, True, fx, mc, acc)),
        "v.f16.narrow"(xa_be_wasm_emit_vf16(ins, None, fx, mc, acc)),
        "v.sdot"(xa_be_wasm_emit_vsdot(ins, fx, mc, acc)),
        "v.pack"("v.packh")(xa_be_wasm_emit_vpack(ins, fx, mc, acc)),
        "v.broadcast"(xa_be_wasm_emit_vbcast(ins, fx, mc, acc)),
        "v.extract"(xa_be_wasm_emit_vextract(ins, fx, mc, acc)),
        "v.movemask"(xa_be_wasm_emit_vmovemask(ins, fx, mc, acc)),
        "v.widen"(xa_be_wasm_emit_vwiden(ins, fx, mc, acc)),
        "v.reduce"(xa_be_wasm_emit_vreduce(ins, fx, mc, acc)),
        "v.load"(xa_be_wasm_emit_vmem(ins, bi, ii, None, fx, mc, acc)),
        "v.store"(xa_be_wasm_emit_vmem(ins, bi, ii, True, fx, mc, acc)),
        else_(raise_err(("unsupported on wasm32: AIR-L op " + op)))
    )

# Wasm valtype of an FFI scalar type at the host boundary (i64/u64/int -> i64, f64, f32, else i32).
def xa_be_wasm_ffi_vt(ty):
    s = str(ty)
    if (al_equal(s, "i64") or al_equal(s, "u64") or al_equal(s, "int")):
        return 126
    elif al_equal(s, "f64"):
        return 124
    elif al_equal(s, "f32"):
        return 125
    else:
        return 127

# Lower call.ext / call.ext.raw to a declared extern-c host import (fail closed for any other symbol). The import runs
# inside a host import record, so an export the host re-enters can roll back to this call site and the caller resumes
# on its own shadow frame and arena state even if the host caught a trap of a nested export.
def xa_be_wasm_emit_call_ext(ins, bi, ii, fx, mc, acc):
    args = xa_air_inst_args(ins)
    sym_2 = str(xa_air_v_op_arg1(head(args)))
    imp = mc.get("imports").get(sym_2)
    if (imp is None):
        raise RuntimeError(("unsupported on wasm32: call.ext " + sym_2 + " (only declared extern-c host imports are callable)"))
    else:
        cargs = tail(tail(args))
        pvts = nth(1, imp)
        xs = xa_be_wasm_across(bi, ii, fx)
        a0 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, acc)
        r = xa_be_wasm_ext_args(cargs, pvts, fx, mc, a0)
        a1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_obj_wasm_call(xa_be_wasm_fidx("rt_wasm_host_return", mc), __th_3)
                        )(xa_obj_wasm_call(nth(0, imp), __th_2))
                )(xa_be_wasm_host_enter(fx, mc, __th_1))
        )(head(r))
        rvt = nth(2, imp)
        dsts = xa_air_inst_dsts(ins)
        a2 = ((a1 if (rvt is None) else xa_obj_wasm_drop(a1)) if (dsts is None) else (xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, xa_obj_wasm_i64_const(0, a1)) if (rvt is None) else (xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, cons((172 if al_truthy(nth(3, imp)) else 173), a1)) if al_num_eq(rvt, 127) else xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), rvt, fx, a1))))
        return cons(xa_be_wasm_reload_at(bi, ii, xs, fx, a2), tail(r))

# Push extern-call arguments converted to their host valtypes (i64 raw words wrap to i32 where needed).
def xa_be_wasm_ext_args(ops, vts, fx, mc, acc):
    if ((ops is None) or (vts is None)):
        return cons(acc, mc)
    else:
        r = xa_be_wasm_op(head(ops), (126 if al_num_eq(head(vts), 127) else head(vts)), None, fx, mc, acc)
        return xa_be_wasm_ext_args(tail(ops), tail(vts), fx, tail(r), (cons(167, head(r)) if al_num_eq(head(vts), 127) else head(r)))

# Push a host import record ({previous record, $fp, arena depth, FFI cleanup head, c-str scratch top, $act}) below
# $ssp, publish it as $imp_rec and clear the in-wasm flag for the host call; the call arguments stay on the operand
# stack. A record that would reach the 64 KiB red zone raises the recoverable Stack overflow error instead.
# rt_wasm_host_return pops the record once the import returns.
def xa_be_wasm_host_enter(fx, mc, acc):
    ta = fx.get("ta")
    return xa_be_wasm_asm(
        acc,
        gget(xa_be_wasm_g_ssp()),
        i64(xa_be_wasm_host_rec_size()),
        op(125),
        ltee(ta),
        i64(xa_be_wasm_shadow_soft_mc(mc)),
        op(83),
        trap_if("rt_sb_stack_err", mc),
        lget(ta),
        gset(xa_be_wasm_g_ssp()),
        lget(ta),
        op(167),
        gget(xa_be_wasm_g_imp_rec()),
        mem(55, 3, 0),
        lget(ta),
        op(167),
        gget(xa_be_wasm_g_fp()),
        mem(55, 3, 8),
        lget(ta),
        op(167),
        i32(xa_be_wasm_tc_arena_depth()),
        mem(41, 3, 0),
        mem(55, 3, 16),
        lget(ta),
        op(167),
        i32(xa_be_wasm_tc_ffi_top()),
        mem(41, 3, 0),
        mem(55, 3, 24),
        lget(ta),
        op(167),
        i32(xa_be_wasm_tc_cstr_top()),
        mem(41, 3, 0),
        mem(55, 3, 32),
        lget(ta),
        op(167),
        gget(xa_be_wasm_g_act()),
        op(173),
        mem(55, 3, 40),
        lget(ta),
        gset(xa_be_wasm_g_imp_rec()),
        i32(0),
        gset(xa_be_wasm_g_act())
    )

# Return the `__wasm_w<sk>` stub index when slot `sk` has an outlined compact store stub outside hot loop blocks.
def xa_be_wasm_wslot_id(sk, fx):
    if (sk is None):
        return None
    else:
        wm = fx.get("wslot-m")
        ilb = fx.get("in-loop-blks")
        bi = fx.get("cur-bi")
        if ((wm is None) or ((not (ilb is None)) and (not (bi is None)) and (not (ilb.get(bi) is None)))):
            return None
        else:
            return wm.get(sk)

# Single-level biased-memarg load stub `(base: i64) -> i64` at constant offset `off` for width `nb`.
def xa_be_wasm_ld_k_body(off, nb, memop, al, mc):
    return [
        [126],
        xa_be_wasm_asm(
            None,
            lget(0),
            i64((off - 4096)),
            op(124),
            ltee(1),
            gget(xa_be_wasm_g_lim(nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", mc),
            lget(1),
            op(167),
            mem(memop, al, 4096)
        )
    ]

# Single-level biased-memarg load stub `(base: i64, off: i64) -> i64` for width `nb`.
def xa_be_wasm_ld_o_body(nb, memop, al, mc):
    return [
        [126],
        xa_be_wasm_asm(
            None,
            lget(0),
            lget(1),
            op(124),
            i64(4096),
            op(125),
            ltee(2),
            gget(xa_be_wasm_g_lim(nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", mc),
            lget(2),
            op(167),
            mem(memop, al, 4096)
        )
    ]

# Single-level biased-memarg store stub `(base: i64, val: i64) -> ()` at constant offset `off` for width `nb`.
def xa_be_wasm_st_k_body(off, nb, memop, al, mc):
    return [
        [126],
        xa_be_wasm_asm(
            None,
            lget(0),
            i64((off - 4096)),
            op(124),
            ltee(2),
            gget(xa_be_wasm_g_lim(nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", mc),
            lget(2),
            op(167),
            lget(1),
            mem(memop, al, 4096)
        )
    ]

# Single-level biased-memarg store stub `(base: i64, off: i64, val: i64) -> ()` for width `nb`.
def xa_be_wasm_st_o_body(nb, memop, al, mc):
    return [
        [126],
        xa_be_wasm_asm(
            None,
            lget(0),
            lget(1),
            op(124),
            i64(4096),
            op(125),
            ltee(3),
            gget(xa_be_wasm_g_lim(nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", mc),
            lget(3),
            op(167),
            lget(2),
            mem(memop, al, 4096)
        )
    ]

# Single-level biased-memarg indexed load stub `(base: i64, idx: i64) -> i64` with shift `sh` and offset `off`.
def xa_be_wasm_ldx_k_body(sh, off, nb, memop, al, mc):
    idx_a = (
        xa_be_wasm_asm(None, lget(0), lget(1), op(124))
        if al_num_eq(sh, 0)
        else xa_be_wasm_asm(None, lget(0), lget(1), i64(sh), op(134), op(124))
    )
    return [
        [126],
        xa_be_wasm_asm(
            idx_a,
            i64((off - 4096)),
            op(124),
            ltee(2),
            gget(xa_be_wasm_g_lim(nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", mc),
            lget(2),
            op(167),
            mem(memop, al, 4096)
        )
    ]

# Single-level biased-memarg indexed store stub `(base: i64, idx: i64, val: i64) -> ()` with shift `sh` and offset `off`.
def xa_be_wasm_stx_k_body(sh, off, nb, memop, al, mc):
    idx_a = (
        xa_be_wasm_asm(None, lget(0), lget(1), op(124))
        if al_num_eq(sh, 0)
        else xa_be_wasm_asm(None, lget(0), lget(1), i64(sh), op(134), op(124))
    )
    return [
        [126],
        xa_be_wasm_asm(
            idx_a,
            i64((off - 4096)),
            op(124),
            ltee(3),
            gget(xa_be_wasm_g_lim(nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", mc),
            lget(3),
            op(167),
            lget(2),
            mem(memop, al, 4096)
        )
    ]

# Single-level biased-memarg indexed load stub `(base: i64, idx: i64, off: i64) -> i64` with shift `sh`.
def xa_be_wasm_ldx_o_body(sh, nb, memop, al, mc):
    return [
        [126],
        xa_be_wasm_asm(
            None,
            lget(0),
            lget(1),
            i64(sh),
            op(134),
            op(124),
            lget(2),
            op(124),
            i64(4096),
            op(125),
            ltee(3),
            gget(xa_be_wasm_g_lim(nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", mc),
            lget(3),
            op(167),
            mem(memop, al, 4096)
        )
    ]

# Single-level biased-memarg indexed store stub `(base: i64, idx: i64, off: i64, val: i64) -> ()` with shift `sh`.
def xa_be_wasm_stx_o_body(sh, nb, memop, al, mc):
    return [
        [126],
        xa_be_wasm_asm(
            None,
            lget(0),
            lget(1),
            i64(sh),
            op(134),
            op(124),
            lget(2),
            op(124),
            i64(4096),
            op(125),
            ltee(4),
            gget(xa_be_wasm_g_lim(nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", mc),
            lget(4),
            op(167),
            lget(3),
            mem(memop, al, 4096)
        )
    ]

# Resolve a specialized fixed-offset indexed load stub info for `(mty, scale, const-off)`, or nil.
def xa_be_wasm_ldx_spec_stub(mty, sk, ok, mc):
    if (ok is None):
        return None
    elif (al_num_eq(sk, 4) and al_equal(mty, "i32") and al_num_eq(ok, 11)):
        return xa_be_wasm_fn_info("__wasm_ld32_x4_11", mc)
    elif (al_num_eq(sk, 8) and
        al_num_eq(xa_be_wasm_mem_vt(mty), 126) and
        al_num_eq(xa_be_wasm_mem_width(mty), 8) and
        al_num_eq(ok, 11)):
        return xa_be_wasm_fn_info("__wasm_ld64_x8_11", mc)
    elif (al_num_eq(sk, 1) and al_equal(mty, "i8") and al_num_eq(ok, 14)):
        return xa_be_wasm_fn_info("__wasm_ld8_x1_14", mc)
    elif (al_num_eq(sk, 1) and al_equal(mty, "i8") and al_num_eq(ok, 11)):
        return xa_be_wasm_fn_info("__wasm_ld8_x1_11", mc)
    else:
        return None

# Resolve a general indexed load stub info for `(mty, scale)`, or nil.
def xa_be_wasm_ldx_gen_stub(mty, sk, mc):
    if (al_num_eq(sk, 8) and
        al_num_eq(xa_be_wasm_mem_vt(mty), 126) and
        al_num_eq(xa_be_wasm_mem_width(mty), 8)):
        return xa_be_wasm_fn_info("__wasm_ld64_x8", mc)
    elif (al_num_eq(sk, 4) and al_equal(mty, "i32")):
        return xa_be_wasm_fn_info("__wasm_ld32_x4", mc)
    else:
        return None

# Resolve a specialized fixed-offset indexed store stub info for `(mty, scale, const-off)`, or nil.
def xa_be_wasm_stx_spec_stub(mty, sk, ok, mc):
    if (ok is None):
        return None
    elif (al_num_eq(sk, 4) and al_equal(mty, "i32") and al_num_eq(ok, 11)):
        return xa_be_wasm_fn_info("__wasm_st32_x4_11", mc)
    elif (al_num_eq(sk, 8) and
        al_num_eq(xa_be_wasm_mem_vt(mty), 126) and
        al_num_eq(xa_be_wasm_mem_width(mty), 8) and
        al_num_eq(ok, 11)):
        return xa_be_wasm_fn_info("__wasm_st64_x8_11", mc)
    elif (al_num_eq(sk, 1) and al_equal(mty, "i8") and al_num_eq(ok, 11)):
        return xa_be_wasm_fn_info("__wasm_st8_x1_11", mc)
    elif (al_num_eq(sk, 1) and al_equal(mty, "i8") and al_num_eq(ok, 19)):
        return xa_be_wasm_fn_info("__wasm_st8_x1_19", mc)
    else:
        return None

# Resolve a general indexed store stub info for `(mty, scale)`, or nil.
def xa_be_wasm_stx_gen_stub(mty, sk, mc):
    if (al_num_eq(sk, 8) and
        al_num_eq(xa_be_wasm_mem_vt(mty), 126) and
        al_num_eq(xa_be_wasm_mem_width(mty), 8)):
        return xa_be_wasm_fn_info("__wasm_st64_x8", mc)
    elif (al_num_eq(sk, 4) and al_equal(mty, "i32")):
        return xa_be_wasm_fn_info("__wasm_st32_x4", mc)
    else:
        return None

# Record a named stub entry `(tag . aux)` into `m` when `nm` is registered in `mc`.
# local
def xa_be_wasm_sp_put(nm, tag, aux_nm, mc, m):
    i0 = xa_be_wasm_fn_info(nm, mc)
    if (i0 is None):
        return m
    else:
        aux = (
            None
            if (aux_nm is None)
            else (lambda ia: (None if (ia is None) else nth(0, ia)))(xa_be_wasm_fn_info(aux_nm, mc))
        )
        return map_put(m, nth(0, i0), cons(tag, aux))

# Populate `__wasm_r0..15` rslot entries into stub-peephole map `m`.
# local
def xa_be_wasm_sp_rslots(k, mc, m):
    if (k >= 16):
        return m
    else:
        return xa_be_wasm_sp_rslots(al_wrap((k + 1)), mc, xa_be_wasm_sp_put(("__wasm_r" + str(k)), sym("rslot"), None, mc, m))

# Pure leaf body for multi-value fixnum-tag + overflow check `(x: i64) -> (cmp_i32, x << 3)` (`cmp` = 82 ne or 81 eq).
def xa_be_wasm_shl3_chk_body(cmp):
    return [
        [126],
        xa_be_wasm_asm(None, lget(0), i64(3), op(134), ltee(1), i64(3), op(135), lget(0), op(cmp), lget(1))
    ]

# Pure leaf body for outlined tag check `(x & 7) <cmp> k` (`cmp` = 81 eq or 82 ne).
def xa_be_wasm_tag_chk_body(k, cmp):
    return [None, xa_be_wasm_asm(None, lget(0), i64(7), op(131), i64(k), op(cmp))]

# Outlined tagged-vector writability wrapper `(v: i64) -> i64`: calls `rt_w1d_vec_writable(v - 5)`.
def xa_be_wasm_vec_wr_body(mc):
    wi = xa_be_wasm_fn_info("rt_w1d_vec_writable", mc)
    if (wi is None):
        return [None, xa_obj_wasm_unreachable(None)]
    else:
        return [None, xa_be_wasm_asm(None, lget(0), i64(5), op(125), rcall(nth(0, wi), mc))]

# Mark every peephole-synthesizable target stub in `stub-m` live in `live-seen` so `finish-prep` builds its body
# (any stub remaining uncalled after rewriting is still dropped by `xa-obj-wasm-pp-shake` / `xa-be-wasm-shake-compact`).
# local
def xa_be_wasm_sp_live_loop(ks, stub_m, seen):
    if (ks is None):
        return seen
    else:
        k = head(ks)
        v = stub_m.get(k)
        seen1 = (map_put(seen, v, True) if numberp(v) else (map_put(seen, tail(v), True) if (pairp(v) and numberp(tail(v))) else seen))
        return xa_be_wasm_sp_live_loop(tail(ks), stub_m, seen1)

# Return `live-seen` augmented with peephole target stubs present in `stub-m`.
def xa_be_wasm_stub_peep_live(stub_m, live_seen):
    if ((stub_m is None) or al_num_eq(al_len(stub_m), 0)):
        return live_seen
    else:
        return xa_be_wasm_sp_live_loop(map_keys(stub_m), stub_m, live_seen)

# Build module-level stub index map for pre-pp narrow-load, void-pro, compact tag-check, and post-coloring rslot passes.
def xa_be_wasm_stub_peep_map(mc):
    m0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            xa_be_wasm_sp_rslots(0, mc, __th_11)
                                                                                    )(xa_be_wasm_sp_put("__wasm_pro_ng", sym("pro"), "__wasm_pro_v_ng", mc, __th_10))
                                                                            )(xa_be_wasm_sp_put("__wasm_pro", sym("pro"), "__wasm_pro_v", mc, __th_9))
                                                                    )(xa_be_wasm_sp_put("__wasm_ld32_x4_11", sym("ld32"), None, mc, __th_8))
                                                            )(xa_be_wasm_sp_put("__wasm_ld32_x4", sym("ld32"), None, mc, __th_7))
                                                    )(xa_be_wasm_sp_put("__wasm_ld32_o", sym("ld32"), None, mc, __th_6))
                                            )(xa_be_wasm_sp_put("__wasm_ld32", sym("ld32"), None, mc, __th_5))
                                    )(xa_be_wasm_sp_put("__wasm_ld8_x1_11", sym("ld8"), "__wasm_ld8u_x1_11", mc, __th_4))
                            )(xa_be_wasm_sp_put("__wasm_ld8_x1_14", sym("ld8"), "__wasm_ld8u_x1_14", mc, __th_3))
                    )(xa_be_wasm_sp_put("__wasm_ld8_o", sym("ld8"), "__wasm_ld8u_o", mc, __th_2))
            )(xa_be_wasm_sp_put("__wasm_ld8", sym("ld8"), "__wasm_ld8u", mc, __th_1))
    )({})
    if (not al_truthy(xa_be_wasm_o(mc, "compact"))):
        return m0
    else:
        wi = xa_be_wasm_fn_info("rt_w1d_vec_writable", mc)
        vw = xa_be_wasm_fn_info("__wasm_vec_wr", mc)
        m1 = (
            map_put(m0, sym("vec-wr"), cons(nth(0, wi), nth(0, vw)))
            if ((not (wi is None)) and (not (vw is None)))
            else m0
        )
        t1n = xa_be_wasm_fn_info("__wasm_tag1_ne", mc)
        t1e = xa_be_wasm_fn_info("__wasm_tag1_eq", mc)
        t5n = xa_be_wasm_fn_info("__wasm_tag5_ne", mc)
        t5e = xa_be_wasm_fn_info("__wasm_tag5_eq", mc)
        t2n = xa_be_wasm_fn_info("__wasm_tag2_ne", mc)
        t2e = xa_be_wasm_fn_info("__wasm_tag2_eq", mc)
        sn = xa_be_wasm_fn_info("__wasm_shl3_ovf", mc)
        se = xa_be_wasm_fn_info("__wasm_shl3_ok", mc)
        m2 = (
            m1
            if ((sn is None) or (se is None))
            else map_put(map_put(m1, sym("sh3n"), nth(0, sn)), sym("sh3e"), nth(0, se))
        )
        return xa_be_wasm_stub_peep_map_ext(
            mc,
            (m2 if ((t1n is None) or
                (t1e is None) or
                (t5n is None) or
                (t5e is None) or
                (t2n is None) or
                (t2e is None)) else map_put(map_put(map_put(map_put(map_put(map_put(m2, sym("t1n"), nth(0, t1n)), sym("t1e"), nth(0, t1e)), sym("t5n"), nth(0, t5n)), sym("t5e"), nth(0, t5e)), sym("t2n"), nth(0, t2n)), sym("t2e"), nth(0, t2e)))
        )

# Fold `call __wasm_ld8*` + `i64.const 255; i64.and` -> `call __wasm_ld8u*`, drop redundant `extend{8,32}_s`, and unscale.
# local
def xa_be_wasm_peep_stub_call(fi, ent, rest, acc):
    tag = head(ent)
    sk1 = xa_obj_wasm_pp_skip_dbg(rest, None)
    r1 = head(sk1)
    d1 = tail(sk1)
    hit = ((
        lambda sl:
            (
                lambda sk2:
                    (
                        lambda r2:
                            (
                                [tail(ent), tail(r2), tail(sk2)]
                                if (pairp(r2) and (not pairp(head(r2))) and al_num_eq(head(r2), 131))
                                else None
                            )
                    )((None if (sk2 is None) else head(sk2)))
            )((xa_obj_wasm_pp_skip_dbg(tail(sl), d1) if al_equal(head(sl), 255) else None))
    )(xa_be_wasm_peep_sleb(tail(r1), 0, 1)) if (al_eq(tag, sym("ld8")) and
        (not (tail(ent) is None)) and
        pairp(r1) and
        (not pairp(head(r1))) and
        al_num_eq(head(r1), 66)) else ([fi, tail(r1), d1] if (al_eq(tag, sym("ld8")) and pairp(r1) and (not pairp(head(r1))) and al_num_eq(head(r1), 194)) else ([fi, tail(r1), d1] if (al_eq(tag, sym("ld32")) and pairp(r1) and (not pairp(head(r1))) and al_num_eq(head(r1), 196)) else None)))
    nfi = (fi if (hit is None) else nth(0, hit))
    after = (rest if (hit is None) else nth(1, hit))
    a1 = (
        xa_obj_wasm_call(nfi, acc)
        if (hit is None)
        else xa_obj_wasm_pp_revcat(reverse(nth(2, hit)), xa_obj_wasm_call(nfi, acc))
    )
    un = xa_be_wasm_peep_narrow_unscale(after, a1)
    if (not (un is None)):
        return cons(nth(0, un), nth(2, un))
    else:
        return cons(after, a1)

# Match compact `i64.const 7; i64.and; i64.const K; i64.{eq,ne}` (+ optional `i32.eqz`) -> `call __wasm_tagK_{eq,ne}`.
# local
def xa_be_wasm_peep_tag_chk(rest, stub_m, acc):
    if ((stub_m.get(sym("t1n")) is None) or
        (not (pairp(rest) and (not pairp(head(rest))) and al_num_eq(head(rest), 7)))):
        return None
    else:
        sk1 = xa_obj_wasm_pp_skip_dbg(tail(rest), None)
        r1 = head(sk1)
        if (not (pairp(r1) and (not pairp(head(r1))) and al_num_eq(head(r1), 131))):
            return None
        else:
            sk2 = xa_obj_wasm_pp_skip_dbg(tail(r1), tail(sk1))
            r2 = head(sk2)
            if (not (pairp(r2) and
                (not pairp(head(r2))) and
                al_num_eq(head(r2), 66) and
                pairp(tail(r2)) and
                (not pairp(head(tail(r2)))))):
                return None
            else:
                k = head(tail(r2))
                sk3 = xa_obj_wasm_pp_skip_dbg(tail(tail(r2)), tail(sk2))
                r3 = head(sk3)
                if (not ((al_num_eq(k, 1) or al_num_eq(k, 2) or al_num_eq(k, 5)) and
                    pairp(r3) and
                    (not pairp(head(r3))) and
                    (al_num_eq(head(r3), 81) or al_num_eq(head(r3), 82)))):
                    return None
                else:
                    op3 = head(r3)
                    sk4 = xa_obj_wasm_pp_skip_dbg(tail(r3), tail(sk3))
                    r4 = head(sk4)
                    inv = (pairp(r4) and (al_bool((not pairp(head(r4)))) and al_bool(al_num_eq(head(r4), 69))))
                    eqp = (al_bool(al_num_eq(op3, 82)) if al_truthy(inv) else al_bool(al_num_eq(op3, 81)))
                    key = ((sym("t1e") if al_truthy(eqp) else sym("t1n")) if al_num_eq(k, 1) else ((sym("t5e") if al_truthy(eqp) else sym("t5n")) if al_num_eq(k, 5) else (sym("t2e") if al_truthy(eqp) else sym("t2n"))))
                    fi = stub_m.get(key)
                    after = (tail(r4) if al_truthy(inv) else tail(r3))
                    dbgs = (tail(sk4) if al_truthy(inv) else tail(sk3))
                    return cons(after, xa_obj_wasm_call(fi, xa_obj_wasm_pp_revcat(reverse(dbgs), acc)))

# Match compact `i64.const 5; i64.sub; call rt_w1d_vec_writable` -> `call __wasm_vec_wr`.
# local
def xa_be_wasm_peep_vec_wr(rest, stub_m, acc):
    vw = stub_m.get(sym("vec-wr"))
    if ((vw is None) or (not (pairp(rest) and (not pairp(head(rest))) and al_num_eq(head(rest), 5)))):
        return None
    else:
        sk1 = xa_obj_wasm_pp_skip_dbg(tail(rest), None)
        r1 = head(sk1)
        if (not (pairp(r1) and (not pairp(head(r1))) and al_num_eq(head(r1), 125))):
            return None
        else:
            sk2 = xa_obj_wasm_pp_skip_dbg(tail(r1), tail(sk1))
            r2 = head(sk2)
            if (pairp(r2) and (not pairp(head(r2))) and al_num_eq(head(r2), 16)):
                ul = xa_obj_wasm_pp_uleb(tail(r2), 0, 1)
                if al_num_eq(head(ul), head(vw)):
                    return cons(tail(ul), xa_obj_wasm_call(tail(vw), xa_obj_wasm_pp_revcat(reverse(tail(sk2)), acc)))
                else:
                    return None
            else:
                return None

# Match either `local.tee v` (`34 v`) or `local.set v; local.get v` (`33 v; 32 v`) at head of `xs`: `(list v rest dbgs)` or nil.
# local
def xa_be_wasm_match_tee(xs):
    if ((xs is None) or pairp(head(xs))):
        return None
    elif al_num_eq(head(xs), 34):
        u = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
        return [head(u), tail(u), None]
    elif al_num_eq(head(xs), 33):
        u1 = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
        sk = xa_obj_wasm_pp_skip_dbg(tail(u1), None)
        r1 = head(sk)
        if (pairp(r1) and (not pairp(head(r1))) and al_num_eq(head(r1), 32)):
            u2 = xa_obj_wasm_pp_uleb(tail(r1), 0, 1)
            if al_num_eq(head(u2), head(u1)):
                return [head(u1), tail(u2), tail(sk)]
            else:
                return None
        else:
            return None
    else:
        return None

# Match compact `tee A; i64.const 3; i64.shl; tee B; i64.const 3; i64.shr_s; lget A; i64.{eq,ne}` (+ optional `i32.eqz`)
# -> `ltee A; call __wasm_shl3_{ok,ovf}; lset B` (`A` becomes dead and dropped by `pp-body-rw` when 1-use).
# local
def xa_be_wasm_peep_shl3_chk(a, rest, d0, stub_m, acc):
    if (stub_m.get(sym("sh3n")) is None):
        return None
    else:
        sk1 = xa_obj_wasm_pp_skip_dbg(rest, d0)
        r1 = head(sk1)
        if (not (pairp(r1) and
            (not pairp(head(r1))) and
            al_num_eq(head(r1), 66) and
            pairp(tail(r1)) and
            (not pairp(head(tail(r1)))) and
            al_num_eq(head(tail(r1)), 3))):
            return None
        else:
            sk2 = xa_obj_wasm_pp_skip_dbg(tail(tail(r1)), tail(sk1))
            r2 = head(sk2)
            if (not (pairp(r2) and (not pairp(head(r2))) and al_num_eq(head(r2), 134))):
                return None
            else:
                sk3 = xa_obj_wasm_pp_skip_dbg(tail(r2), tail(sk2))
                tb = xa_be_wasm_match_tee(head(sk3))
                if ((tb is None) or al_num_eq(nth(0, tb), a)):
                    return None
                else:
                    b = nth(0, tb)
                    sk4 = xa_obj_wasm_pp_skip_dbg(nth(1, tb), xa_append_fast(nth(2, tb), tail(sk3)))
                    r4 = head(sk4)
                    if (not (pairp(r4) and
                        (not pairp(head(r4))) and
                        al_num_eq(head(r4), 66) and
                        pairp(tail(r4)) and
                        (not pairp(head(tail(r4)))) and
                        al_num_eq(head(tail(r4)), 3))):
                        return None
                    else:
                        sk5 = xa_obj_wasm_pp_skip_dbg(tail(tail(r4)), tail(sk4))
                        r5 = head(sk5)
                        if (not (pairp(r5) and (not pairp(head(r5))) and al_num_eq(head(r5), 135))):
                            return None
                        else:
                            sk6 = xa_obj_wasm_pp_skip_dbg(tail(r5), tail(sk5))
                            r6 = head(sk6)
                            if (not (pairp(r6) and (not pairp(head(r6))) and al_num_eq(head(r6), 32))):
                                return None
                            else:
                                ua = xa_obj_wasm_pp_uleb(tail(r6), 0, 1)
                                sk7 = (xa_obj_wasm_pp_skip_dbg(tail(ua), tail(sk6)) if al_num_eq(head(ua), a) else None)
                                r7 = (None if (sk7 is None) else head(sk7))
                                if (pairp(r7) and (not pairp(head(r7))) and (al_num_eq(head(r7), 81) or al_num_eq(head(r7), 82))):
                                    op7 = head(r7)
                                    sk8 = xa_obj_wasm_pp_skip_dbg(tail(r7), tail(sk7))
                                    r8 = head(sk8)
                                    inv = (pairp(r8) and (al_bool((not pairp(head(r8)))) and al_bool(al_num_eq(head(r8), 69))))
                                    eqp = (al_bool(al_num_eq(op7, 82)) if al_truthy(inv) else al_bool(al_num_eq(op7, 81)))
                                    fi = stub_m.get((sym("sh3e") if al_truthy(eqp) else sym("sh3n")))
                                    dbgs = (tail(sk8) if al_truthy(inv) else tail(sk7))
                                    __th_1 = acc
                                    __th_2 = xa_obj_wasm_local_tee(a, __th_1)
                                    __th_3 = xa_obj_wasm_pp_revcat(reverse(dbgs), __th_2)
                                    __th_4 = xa_obj_wasm_call(fi, __th_3)
                                    __th_5 = xa_obj_wasm_local_set(b, __th_4)
                                    return cons((tail(r8) if al_truthy(inv) else tail(r7)), __th_5)
                                else:
                                    return None

# Pre-pp pass rewriting compact signed-load, void-prologue, tag-check (outside loops/rt), shl3-ovf, and vec-writable stubs.
# local
def xa_be_wasm_peep_stub_loop(xs, stub_m, outl_p, cstk, ldepth, acc):
    if (xs is None):
        return reverse(acc)
    elif pairp(head(xs)):
        return xa_be_wasm_peep_stub_loop(tail(xs), stub_m, outl_p, cstk, ldepth, cons(head(xs), acc))
    elif al_num_eq(head(xs), 16):
        ul = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
        ent = stub_m.get(head(ul))
        if ((not (ent is None)) and (al_eq(head(ent), sym("ld8")) or al_eq(head(ent), sym("ld32")))):
            m = xa_be_wasm_peep_stub_call(head(ul), ent, tail(ul), acc)
            return xa_be_wasm_peep_stub_loop(head(m), stub_m, outl_p, cstk, ldepth, tail(m))
        elif ((not (ent is None)) and al_eq(head(ent), sym("rpair"))):
            m = xa_be_wasm_peep_rslot_pair(ent, tail(ul), acc)
            if (not (m is None)):
                return xa_be_wasm_peep_stub_loop(head(m), stub_m, outl_p, cstk, ldepth, tail(m))
            else:
                return xa_be_wasm_peep_stub_loop(tail(ul), stub_m, outl_p, cstk, ldepth, xa_obj_wasm_call(head(ul), acc))
        elif ((not (ent is None)) and al_eq(head(ent), sym("wpair"))):
            m = xa_be_wasm_peep_wslot_pair(ent, tail(ul), acc)
            if (not (m is None)):
                return xa_be_wasm_peep_stub_loop(head(m), stub_m, outl_p, cstk, ldepth, tail(m))
            else:
                return xa_be_wasm_peep_stub_loop(tail(ul), stub_m, outl_p, cstk, ldepth, xa_obj_wasm_call(head(ul), acc))
        elif ((not (ent is None)) and al_eq(head(ent), sym("pro")) and (not (tail(ent) is None))):
            sk = xa_obj_wasm_pp_skip_dbg(tail(ul), None)
            r1 = head(sk)
            if (pairp(r1) and (not pairp(head(r1))) and al_num_eq(head(r1), 26)):
                return xa_be_wasm_peep_stub_loop(tail(r1), stub_m, outl_p, cstk, ldepth, xa_obj_wasm_pp_revcat(reverse(tail(sk)), xa_obj_wasm_call(tail(ent), acc)))
            else:
                return xa_be_wasm_peep_stub_loop(tail(ul), stub_m, outl_p, cstk, ldepth, xa_obj_wasm_call(head(ul), acc))
        else:
            cp = xa_obj_wasm_pp_copy_imm(16, tail(xs), cons(16, acc))
            return xa_be_wasm_peep_stub_loop(head(cp), stub_m, outl_p, cstk, ldepth, tail(cp))
    elif (al_num_eq(head(xs), 33) or al_num_eq(head(xs), 34)):
        ta = (xa_be_wasm_match_tee(xs) if (al_truthy(outl_p) and al_num_eq(ldepth, 0)) else None)
        m = (
            None
            if (ta is None)
            else xa_be_wasm_peep_shl3_chk(nth(0, ta), nth(1, ta), nth(2, ta), stub_m, acc)
        )
        if (not (m is None)):
            return xa_be_wasm_peep_stub_loop(head(m), stub_m, outl_p, cstk, ldepth, tail(m))
        else:
            cp = xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), cons(head(xs), acc))
            return xa_be_wasm_peep_stub_loop(head(cp), stub_m, outl_p, cstk, ldepth, tail(cp))
    elif al_num_eq(head(xs), 66):
        m = al_or(
            (
                xa_be_wasm_peep_tag_chk(tail(xs), stub_m, acc)
                if (al_truthy(outl_p) and al_num_eq(ldepth, 0))
                else None
            ),
            lambda: xa_be_wasm_peep_vec_wr(tail(xs), stub_m, acc)
        )
        if (not (m is None)):
            return xa_be_wasm_peep_stub_loop(head(m), stub_m, outl_p, cstk, ldepth, tail(m))
        else:
            cp = xa_obj_wasm_pp_copy_imm(66, tail(xs), cons(66, acc))
            return xa_be_wasm_peep_stub_loop(head(cp), stub_m, outl_p, cstk, ldepth, tail(cp))
    else:
        op = head(xs)
        cp = xa_obj_wasm_pp_copy_imm(op, tail(xs), cons(op, acc))
        cstk2 = (cons(True, cstk) if al_num_eq(op, 3) else (cons(None, cstk) if (al_num_eq(op, 2) or al_num_eq(op, 4) or al_num_eq(op, 6)) else ((tail(cstk) if pairp(cstk) else None) if (al_num_eq(op, 11) or al_num_eq(op, 24)) else cstk)))
        ld2 = (al_wrap((ldepth + 1)) if al_num_eq(op, 3) else (al_wrap((ldepth - 1)) if ((al_num_eq(op, 11) or al_num_eq(op, 24)) and pairp(cstk) and al_truthy(head(cstk))) else ldepth))
        return xa_be_wasm_peep_stub_loop(head(cp), stub_m, outl_p, cstk2, ld2, tail(cp))

# Run compact narrow-load / void-pro / tag-check / shl3 stub peephole on resolved forward body `xs`.
def xa_be_wasm_peep_stub_loads(xs, stub_m, outl_p):
    if ((stub_m is None) or al_num_eq(al_len(stub_m), 0)):
        return xs
    else:
        return xa_be_wasm_peep_stub_loop(xs, stub_m, outl_p, None, 0, None)

# Drop pure-push + non-trapping unary op + `drop` (preserving `(dbg src)` markers), or return nil.
def xa_be_wasm_peep_push_drop(after, acc):
    sk1 = xa_obj_wasm_pp_skip_dbg(after, acc)
    r1 = head(sk1)
    if (not (pairp(r1) and
        (not pairp(head(r1))) and
        al_truthy((
            lambda u:
                (
                    al_bool(al_num_eq(u, 69)) or
                    (
                        al_bool(al_num_eq(u, 80)) or
                        (
                            al_bool(al_num_eq(u, 167)) or
                            (
                                al_bool(al_num_eq(u, 172)) or
                                (
                                    al_bool(al_num_eq(u, 173)) or
                                    (al_bool(al_num_eq(u, 194)) or (al_bool(al_num_eq(u, 195)) or al_bool(al_num_eq(u, 196))))
                                )
                            )
                        )
                    )
                )
        )(head(r1))))):
        return None
    else:
        sk2 = xa_obj_wasm_pp_skip_dbg(tail(r1), tail(sk1))
        r2 = head(sk2)
        if (pairp(r2) and (not pairp(head(r2))) and al_num_eq(head(r2), 26)):
            return cons(tail(r2), tail(sk2))
        else:
            return None

# Scan entry prefix (walking through leading unconditional `block <bt>` openers) for immutable-param copies.
# local
def xa_be_wasm_cf_entry_imm(xs, np, sc, tc, seen, imm):
    if (xs is None):
        return imm
    elif pairp(head(xs)):
        if al_eq(head(head(xs)), sym("dbg")):
            return xa_be_wasm_cf_entry_imm(tail(xs), np, sc, tc, seen, imm)
        else:
            return imm
    elif al_num_eq(head(xs), 2):
        cp = xa_obj_wasm_pp_copy_imm(2, tail(xs), None)
        return xa_be_wasm_cf_entry_imm(head(cp), np, sc, tc, seen, imm)
    elif al_truthy(xa_obj_wasm_pp_copy_barrier_p(head(xs))):
        return imm
    elif al_num_eq(head(xs), 32):
        r1 = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
        v = head(r1)
        sk = xa_obj_wasm_pp_skip_dbg(tail(r1), None)
        r2 = head(sk)
        if (pairp(r2) and (not pairp(head(r2))) and al_num_eq(head(r2), 33)):
            d1 = xa_obj_wasm_pp_uleb(tail(r2), 0, 1)
            d = head(d1)
            u0 = imm.get(v)
            u = (v if (u0 is None) else u0)
            if ((d >= np) and
                (not al_num_eq(d, u)) and
                al_equal(sc.get(d), 1) and
                (tc.get(d) is None) and
                (seen.get(d) is None) and
                (sc.get(u) is None) and
                (tc.get(u) is None)):
                return xa_be_wasm_cf_entry_imm(tail(d1), np, sc, tc, map_put(seen, v, True), map_put(imm, d, u))
            else:
                return xa_be_wasm_cf_entry_imm(tail(d1), np, sc, tc, map_put(seen, v, True), imm)
        else:
            return xa_be_wasm_cf_entry_imm(tail(r1), np, sc, tc, map_put(seen, v, True), imm)
    else:
        cp = xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), None)
        return xa_be_wasm_cf_entry_imm(head(cp), np, sc, tc, seen, imm)

# Invalidate all straight-line copy entries whose key or source equals written local `w`.
# local
def xa_be_wasm_cf_kill(ks, w, av):
    if (ks is None):
        return av
    elif (al_num_eq(head(ks), w) or al_num_eq(av.get(head(ks)), w)):
        return xa_be_wasm_cf_kill(tail(ks), w, map_del(av, head(ks)))
    else:
        return xa_be_wasm_cf_kill(tail(ks), w, av)

# Forward straight-line local copies (including across `call`) and entry-prefix immutable-parameter aliases.
# local
def xa_be_wasm_cf_rw(xs, imm, av, acc):
    if (xs is None):
        return reverse(acc)
    elif pairp(head(xs)):
        return xa_be_wasm_cf_rw(tail(xs), imm, av, cons(head(xs), acc))
    elif al_num_eq(head(xs), 32):
        r1 = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
        v = head(r1)
        u0 = (lambda h: (v if (h is None) else h))(imm.get(v))
        u = (lambda h: (u0 if (h is None) else h))(av.get(u0))
        sk = xa_obj_wasm_pp_skip_dbg(tail(r1), None)
        r2 = head(sk)
        if (pairp(r2) and (not pairp(head(r2))) and (al_num_eq(head(r2), 33) or al_num_eq(head(r2), 34))):
            op2 = head(r2)
            d1 = xa_obj_wasm_pp_uleb(tail(r2), 0, 1)
            d = head(d1)
            da = xa_be_wasm_pcp_emit_dbg(reverse(tail(sk)), acc)
            if al_num_eq(d, u):
                return xa_be_wasm_cf_rw(tail(d1), imm, av, (da if al_num_eq(op2, 33) else xa_obj_wasm_local_get(u, da)))
            else:
                av1 = map_put(xa_be_wasm_cf_kill(map_keys(av), d, av), d, u)
                a1 = xa_obj_wasm_op_u(op2, d, xa_be_wasm_pcp_emit_dbg(reverse(tail(sk)), xa_obj_wasm_local_get(u, acc)))
                return xa_be_wasm_cf_rw(tail(d1), imm, av1, a1)
        else:
            return xa_be_wasm_cf_rw(tail(r1), imm, av, xa_obj_wasm_local_get(u, acc))
    elif (al_num_eq(head(xs), 33) or al_num_eq(head(xs), 34)):
        r1 = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
        av1 = xa_be_wasm_cf_kill(map_keys(av), head(r1), av)
        return xa_be_wasm_cf_rw(tail(r1), imm, av1, xa_obj_wasm_op_u(head(xs), head(r1), acc))
    else:
        op = head(xs)
        cp = xa_obj_wasm_pp_copy_imm(op, tail(xs), cons(op, acc))
        av1 = ({} if al_truthy(xa_obj_wasm_pp_copy_barrier_p(op)) else av)
        return xa_be_wasm_cf_rw(head(cp), imm, av1, tail(cp))

# Entry-prefix immutable-param copy propagation and straight-line basic-block copy forwarding (pre-pp).
def xa_be_wasm_peep_copy_fwd(xs, np):
    cnt = xa_be_wasm_peep_count(xs, {}, {}, {})
    imm = xa_be_wasm_cf_entry_imm(xs, np, nth(1, cnt), nth(2, cnt), {}, {})
    return xa_be_wasm_cf_rw(xs, imm, {}, None)

# Swapped-operand equivalent for integer commutative/flippable binops and NaN-exact float comparisons, or -1.
# local
def xa_be_wasm_pcp_swap_op(op):
    i = xa_obj_wasm_pp_swap_binop(op)
    if (i >= 0):
        return i
    elif (al_num_eq(op, 91) or al_num_eq(op, 92) or al_num_eq(op, 97) or al_num_eq(op, 98)):
        return op
    elif (al_num_eq(op, 93) or al_num_eq(op, 95) or al_num_eq(op, 99) or al_num_eq(op, 101)):
        return al_wrap((op + 1))
    elif (al_num_eq(op, 94) or al_num_eq(op, 96) or al_num_eq(op, 100) or al_num_eq(op, 102)):
        return al_wrap((op - 1))
    else:
        return -1

# Count `(loc 32 v)` reads across post-coloring forward stream `xs`.
# local
def xa_be_wasm_pcp_gcnt(xs, m):
    if (xs is None):
        return m
    elif pairp(head(xs)):
        x = head(xs)
        return xa_be_wasm_pcp_gcnt(tail(xs), (
            xa_obj_wasm_pp_inc(m, nth(2, x))
            if (al_eq(head(x), sym("loc")) and al_num_eq(nth(1, x), 32))
            else m
        ))
    else:
        return xa_be_wasm_pcp_gcnt(head(xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), None)), m)

# Match one non-writing, non-branching +1 stack push in post-coloring stream `xs` (not reading `x`): `(rest . rev)`.
# local
def xa_be_wasm_pcp_push(xs, x, stub_m):
    if (xs is None):
        return None
    else:
        it = head(xs)
        if pairp(it):
            if (al_eq(head(it), sym("loc")) and al_num_eq(nth(1, it), 32) and (not al_num_eq(nth(2, it), x))):
                return cons(tail(xs), [it])
            elif (al_eq(head(it), sym("call")) and
                al_num_eq(nth(1, it), 16) and
                (not (stub_m is None)) and
                al_truthy((
                    lambda e:
                        (pairp(e) and (al_eq(head(e), sym("rslot")) or al_eq(head(e), sym("rpair"))))
                )(stub_m.get(nth(2, it))))):
                return cons(tail(xs), [it])
            else:
                return None
        elif al_num_eq(it, 65):
            cp = xa_obj_wasm_pp_copy_imm(65, tail(xs), [65])
            nx = xa_be_wasm_pcp_next(head(cp), None)
            if ((not (nx is None)) and
                (not pairp(head(head(nx)))) and
                (head(head(nx)) >= 40) and
                (head(head(nx)) <= 53)):
                lop = head(head(nx))
                a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx)), tail(cp))
                cp2 = xa_obj_wasm_pp_copy_imm(lop, tail(head(nx)), cons(lop, a1))
                return cons(head(cp2), tail(cp2))
            else:
                return cons(head(cp), tail(cp))
        elif (al_num_eq(it, 66) or al_num_eq(it, 67) or al_num_eq(it, 68) or al_num_eq(it, 35)):
            cp = xa_obj_wasm_pp_copy_imm(it, tail(xs), [it])
            return cons(head(cp), tail(cp))
        else:
            return None

# Match `(loc 33 x); <push>; (loc 32 x); <swap-op>` in post-coloring stream: drop `set` when 1-use, else `tee`.
# local
def xa_be_wasm_pcp_spg(rest, x, np, gcnt, stub_m, acc):
    nx1 = xa_be_wasm_pcp_next(rest, None)
    if (nx1 is None):
        return None
    else:
        p = xa_be_wasm_pcp_push(head(nx1), x, stub_m)
        if (p is None):
            return None
        else:
            nx2 = xa_be_wasm_pcp_next(head(p), None)
            if (not ((not (nx2 is None)) and
                pairp(head(head(nx2))) and
                al_eq(head(head(head(nx2))), sym("loc")) and
                al_num_eq(nth(1, head(head(nx2))), 32) and
                al_num_eq(nth(2, head(head(nx2))), x))):
                return None
            else:
                nx3 = xa_be_wasm_pcp_next(tail(head(nx2)), None)
                if (not ((not (nx3 is None)) and (not pairp(head(head(nx3)))))):
                    return None
                else:
                    sw = xa_be_wasm_pcp_swap_op(head(head(nx3)))
                    if (sw < 0):
                        return None
                    else:
                        a0 = (acc if ((x >= np) and al_equal(gcnt.get(x), 1)) else cons([sym("loc"), 34, x], acc))
                        a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx1)), a0)
                        a2 = xa_be_wasm_pcp_emit_dbg(reverse(tail(p)), a1)
                        a3 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), a2)
                        a4 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx3)), a3)
                        return cons(tail(head(nx3)), cons(sw, a4))

# Match `(const K); (loc 33 A); (const K); (loc 33 B)` -> `(const K); (loc 34 A); (loc 33 B)`.
# local
def xa_be_wasm_pcp_dup_const(op, rest, acc):
    cp1 = xa_obj_wasm_pp_copy_imm(op, rest, [op])
    nx1 = xa_be_wasm_pcp_next(head(cp1), None)
    if (not ((not (nx1 is None)) and
        pairp(head(head(nx1))) and
        al_eq(head(head(head(nx1))), sym("loc")) and
        al_num_eq(nth(1, head(head(nx1))), 33))):
        return None
    else:
        a = nth(2, head(head(nx1)))
        nx2 = xa_be_wasm_pcp_next(tail(head(nx1)), None)
        if (not ((not (nx2 is None)) and (not pairp(head(head(nx2)))) and al_num_eq(head(head(nx2)), op))):
            return None
        else:
            cp2 = xa_obj_wasm_pp_copy_imm(op, tail(head(nx2)), [op])
            nx3 = (xa_be_wasm_pcp_next(head(cp2), None) if al_equal(tail(cp1), tail(cp2)) else None)
            if ((not (nx3 is None)) and
                pairp(head(head(nx3))) and
                al_eq(head(head(head(nx3))), sym("loc")) and
                al_num_eq(nth(1, head(head(nx3))), 33)):
                b = nth(2, head(head(nx3)))
                a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(cp1)), acc)
                a2 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx1)), a1)
                a3 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), cons([sym("loc"), 34, a], a2))
                a4 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx3)), a3)
                return cons(tail(head(nx3)), cons([sym("loc"), 33, b], a4))
            else:
                return None

# Match `(loc 34 A); (loc 33 B); (loc 32 A|B)` -> `(loc 34 B); (loc 34 A)` or `(loc 34 A); (loc 34 B)`.
# local
def xa_be_wasm_pcp_tee_set_get(a, rest, acc):
    nx1 = xa_be_wasm_pcp_next(rest, None)
    if (not ((not (nx1 is None)) and
        pairp(head(head(nx1))) and
        al_eq(head(head(head(nx1))), sym("loc")) and
        al_num_eq(nth(1, head(head(nx1))), 33))):
        return None
    else:
        b = nth(2, head(head(nx1)))
        nx2 = xa_be_wasm_pcp_next(tail(head(nx1)), None)
        if (not ((not (nx2 is None)) and
            pairp(head(head(nx2))) and
            al_eq(head(head(head(nx2))), sym("loc")) and
            al_num_eq(nth(1, head(head(nx2))), 32))):
            return None
        else:
            c = nth(2, head(head(nx2)))
            if (al_num_eq(c, a) and (not al_num_eq(a, b))):
                a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx1)), cons([sym("loc"), 34, b], acc))
                a2 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), cons([sym("loc"), 34, a], a1))
                return cons(tail(head(nx2)), a2)
            elif al_num_eq(c, b):
                a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx1)), cons([sym("loc"), 34, a], acc))
                a2 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), cons([sym("loc"), 34, b], a1))
                return cons(tail(head(nx2)), a2)
            else:
                return None

# Match `(loc 32 S); (loc 33 A); (loc 32 S); (loc 33 B)` (`A != S`) -> `(loc 32 S); (loc 34 A); (loc 33 B)`.
# local
def xa_be_wasm_pcp_dup_get(s, rest, acc):
    nx1 = xa_be_wasm_pcp_next(rest, None)
    if (not ((not (nx1 is None)) and
        pairp(head(head(nx1))) and
        al_eq(head(head(head(nx1))), sym("loc")) and
        al_num_eq(nth(1, head(head(nx1))), 33) and
        (not al_num_eq(nth(2, head(head(nx1))), s)))):
        return None
    else:
        a = nth(2, head(head(nx1)))
        nx2 = xa_be_wasm_pcp_next(tail(head(nx1)), None)
        if (not ((not (nx2 is None)) and
            pairp(head(head(nx2))) and
            al_eq(head(head(head(nx2))), sym("loc")) and
            al_num_eq(nth(1, head(head(nx2))), 32) and
            al_num_eq(nth(2, head(head(nx2))), s))):
            return None
        else:
            nx3 = xa_be_wasm_pcp_next(tail(head(nx2)), None)
            if ((not (nx3 is None)) and
                pairp(head(head(nx3))) and
                al_eq(head(head(head(nx3))), sym("loc")) and
                al_num_eq(nth(1, head(head(nx3))), 33)):
                b = nth(2, head(head(nx3)))
                a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx1)), cons([sym("loc"), 32, s], acc))
                a2 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), cons([sym("loc"), 34, a], a1))
                a3 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx3)), a2)
                return cons(tail(head(nx3)), cons([sym("loc"), 33, b], a3))
            else:
                return None

# Match surviving `i64.const 0; i64.ne` (`66 0 82`) -> `i64.eqz; i32.eqz` (or `i64.eqz` when followed by `i32.eqz`).
# local
def xa_be_wasm_pcp_i64ne0(rest, acc):
    if (not (pairp(rest) and (not pairp(head(rest))) and al_num_eq(head(rest), 0))):
        return None
    else:
        nx1 = xa_be_wasm_pcp_next(tail(rest), None)
        if (not ((not (nx1 is None)) and (not pairp(head(head(nx1)))) and al_num_eq(head(head(nx1)), 82))):
            return None
        else:
            a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx1)), cons(80, acc))
            nx2 = xa_be_wasm_pcp_next(tail(head(nx1)), None)
            if ((not (nx2 is None)) and (not pairp(head(head(nx2)))) and al_num_eq(head(head(nx2)), 69)):
                return cons(tail(head(nx2)), xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), a1))
            else:
                return cons(tail(head(nx1)), cons(69, a1))

# Match 0-arity pure producer `p-rev` followed by `(loc 33 X); <push Y>; (loc 32 X)` (`X >= np`, 1-use) -> `<push Y>; p-rev`.
# local
def xa_be_wasm_pcp_sink_set(p_rev, after, np, gcnt, stub_m, acc):
    nx1 = xa_be_wasm_pcp_next(after, None)
    if (not ((not (nx1 is None)) and
        pairp(head(head(nx1))) and
        al_eq(head(head(head(nx1))), sym("loc")) and
        al_num_eq(nth(1, head(head(nx1))), 33))):
        return None
    else:
        x = nth(2, head(head(nx1)))
        if (not ((x >= np) and al_equal(gcnt.get(x), 1))):
            return None
        else:
            nx2 = xa_be_wasm_pcp_next(tail(head(nx1)), None)
            if (nx2 is None):
                return None
            else:
                py = xa_be_wasm_pcp_push(head(nx2), x, stub_m)
                if (py is None):
                    return None
                else:
                    nx3 = xa_be_wasm_pcp_next(head(py), None)
                    if ((not (nx3 is None)) and
                        pairp(head(head(nx3))) and
                        al_eq(head(head(head(nx3))), sym("loc")) and
                        al_num_eq(nth(1, head(head(nx3))), 32) and
                        al_num_eq(nth(2, head(head(nx3))), x)):
                        a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx1)), acc)
                        a2 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), a1)
                        a3 = xa_be_wasm_pcp_emit_dbg(reverse(tail(py)), a2)
                        a4 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx3)), a3)
                        return cons(tail(head(nx3)), xa_be_wasm_pcp_emit_dbg(reverse(p_rev), a4))
                    else:
                        return None

# Single pass of extended post-coloring peepholes over forward `(loc/call/dbg/byte)` stream `xs`.
# local
def xa_be_wasm_pcp_ext_pass(xs, np, gcnt, stub_m, cstk, acc, chg):
    if (xs is None):
        return cons(acc, chg)
    else:
        x = head(xs)
        if pairp(x):
            if al_eq(head(x), sym("loc")):
                op = nth(1, x)
                v = nth(2, x)
                m = (xa_be_wasm_pcp_tee_set_get(v, tail(xs), acc) if al_num_eq(op, 34) else (xa_be_wasm_pcp_spg(tail(xs), v, np, gcnt, stub_m, acc) if al_num_eq(op, 33) else (al_or(
                    xa_be_wasm_pcp_dup_get(v, tail(xs), acc),
                    lambda: al_or(
                        xa_be_wasm_pcp_sink_set([x], tail(xs), np, gcnt, stub_m, acc),
                        lambda: xa_be_wasm_pcp_sink2([x], tail(xs), np, gcnt, stub_m, acc)
                    )
                ) if al_num_eq(op, 32) else None)))
                if (not (m is None)):
                    return xa_be_wasm_pcp_ext_pass(head(m), np, gcnt, stub_m, cstk, tail(m), True)
                else:
                    return xa_be_wasm_pcp_ext_pass(tail(xs), np, gcnt, stub_m, cstk, cons(x, acc), chg)
            else:
                return xa_be_wasm_pcp_ext_pass(tail(xs), np, gcnt, stub_m, cstk, cons(x, acc), chg)
        elif (al_num_eq(x, 65) or al_num_eq(x, 66)):
            cp0 = xa_obj_wasm_pp_copy_imm(x, tail(xs), [x])
            m = al_or(
                (xa_be_wasm_pcp_i64ne0(tail(xs), acc) if al_num_eq(x, 66) else None),
                lambda: al_or(
                    xa_be_wasm_pcp_dup_const(x, tail(xs), acc),
                    lambda: al_or(
                        xa_be_wasm_pcp_sink_set(tail(cp0), head(cp0), np, gcnt, stub_m, acc),
                        lambda: xa_be_wasm_pcp_sink2(tail(cp0), head(cp0), np, gcnt, stub_m, acc)
                    )
                )
            )
            if (not (m is None)):
                return xa_be_wasm_pcp_ext_pass(head(m), np, gcnt, stub_m, cstk, tail(m), True)
            else:
                return xa_be_wasm_pcp_ext_pass(head(cp0), np, gcnt, stub_m, cstk, xa_be_wasm_pcp_emit_dbg(reverse(tail(cp0)), acc), chg)
        elif al_num_eq(x, 69):
            m = xa_be_wasm_pcp_eqz(tail(xs), cstk, acc)
            if (not (m is None)):
                return xa_be_wasm_pcp_ext_pass(head(m), np, gcnt, stub_m, cstk, tail(m), True)
            else:
                return xa_be_wasm_pcp_ext_pass(tail(xs), np, gcnt, stub_m, cstk, cons(69, acc), chg)
        elif al_num_eq(x, 167):
            m = xa_be_wasm_peep_wrap_ext(tail(xs), acc)
            if (not (m is None)):
                return xa_be_wasm_pcp_ext_pass(nth(0, m), np, gcnt, stub_m, cstk, nth(2, m), True)
            else:
                return xa_be_wasm_pcp_ext_pass(tail(xs), np, gcnt, stub_m, cstk, cons(167, acc), chg)
        else:
            cp = xa_obj_wasm_pp_copy_imm(x, tail(xs), cons(x, acc))
            cstk2 = (cons(
                (
                    0
                    if (pairp(tail(xs)) and (not pairp(head(tail(xs)))) and al_num_eq(head(tail(xs)), 64))
                    else 2
                ),
                cstk
            ) if al_num_eq(x, 2) else (cons(
                (
                    1
                    if (pairp(tail(xs)) and (not pairp(head(tail(xs)))) and al_num_eq(head(tail(xs)), 64))
                    else 2
                ),
                cstk
            ) if al_num_eq(x, 3) else (cons(2, cstk) if (al_num_eq(x, 4) or al_num_eq(x, 6)) else ((tail(cstk) if pairp(cstk) else None) if (al_num_eq(x, 11) or al_num_eq(x, 24)) else cstk))))
            return xa_be_wasm_pcp_ext_pass(head(cp), np, gcnt, stub_m, cstk2, tail(cp), chg)

# Fixpoint driver for extended post-coloring peepholes on reversed `crev`.
# local
def xa_be_wasm_pcp_ext_fix(crev, np, stub_m, fuel):
    if (fuel <= 0):
        return crev
    else:
        fwd = reverse(crev)
        gcnt = xa_be_wasm_pcp_gcnt(fwd, {})
        r = xa_be_wasm_pcp_ext_pass(fwd, np, gcnt, stub_m, None, None, None)
        if (not al_truthy(tail(r))):
            return head(r)
        else:
            return xa_be_wasm_pcp_ext_fix(xa_be_wasm_post_color_peep(head(r)), np, stub_m, al_wrap((fuel - 1)))

# Run extended post-coloring peepholes (tee-set-get, duplicate const/get stores, generalized spg, i64ne0) on `crev`.
def xa_be_wasm_pcp_ext(crev, np, stub_m):
    return xa_be_wasm_pcp_ext_fix(crev, np, stub_m, 4)

