# [Alien pure view (python) | 94 fns, 0 structs | 0 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Private bailout label of export c-sym (a dot label: never a symbol).
def xa_be_leaf_bail_lbl(c_sym):
    return (".Lleaf_bail_" + c_sym)

# Local non-dot fast-body symbol of export c-sym.
def xa_be_leaf_fast_lbl(c_sym):
    return ("xa_lf_fast_" + c_sym)

# Local non-dot general-trampoline symbol of export c-sym.
def xa_be_leaf_slow_lbl(c_sym):
    return ("xa_lf_slow_" + c_sym)

# The data map handed to the backend by the clone compilers only: a symbol key no user data label can spell, so the
# `no-tc` attribute alone (privileged runtime routines carry it too) never enables `leaf_bail` lowering.
def xa_be_leaf_ctx_data_map(c_sym, plan):
    return map_put({}, sym("xa-leaf-clone-ctx"), [sym("leaf-ctx"), c_sym, xa_be_leaf_bail_lbl(c_sym), plan])

# The clone context `#(leaf-ctx c-sym bail-lbl plan)` carried by data-map, or nil outside a clone compile.
def xa_be_leaf_ctx_of(data_map):
    if (mapp(data_map) and (sym("xa-leaf-clone-ctx") in data_map)):
        c = data_map.get(sym("xa-leaf-clone-ctx"))
        if (vecp(c) and al_num_eq(al_len(c), 4) and al_eq(c[0], sym("leaf-ctx")) and stringp(c[2])):
            return c
        else:
            return None
    else:
        return None

# Lower `(trap "leaf_bail")` on x86-64: an unconditional `jmp .Lleaf_bail_<c-sym>` inside a clone context, else the
# hard compiler error.
def xa_be_x64_leaf_bail_lower(data_map, st):
    c = xa_be_leaf_ctx_of(data_map)
    if (c is None):
        raise RuntimeError("x86-64: (trap \"leaf_bail\") lowered outside an explicit internal leaf clone context")
    else:
        return xa_be_x64_emit([7, c[2]], st)

# Lower `(trap "leaf_bail")` on AArch64: `b .Lleaf_bail_<c-sym>` inside a clone context, else the hard error.
def xa_be_a64_leaf_bail_lower(data_map, st):
    c = xa_be_leaf_ctx_of(data_map)
    if (c is None):
        raise RuntimeError("aarch64: (trap \"leaf_bail\") lowered outside an explicit internal leaf clone context")
    else:
        return xa_be_a64_emit([sym("b"), c[2]], st)

# Per-division identity tags (Section 3.4 (a)-(d); Sol R2-H1). Inside an explicit clone context ONLY, the selector tags
# the division it just emitted (the newest `div-r`/`idiv-r`, resp. `sdiv`/`udiv`, between the code accumulator of st1
# and the shared tail of st0) with `(xa-div name aloc bloc)`: the AIR division's SSA destination name, which keys the
# validator's per-division witness record, and the resolved locations of its dividend and divisor operands
# (`(gpr . r)`, `(mem . off)`, `(imm . word)`, or `(unk)`). The MIR verifier matches each MIR division to its own record
# and binds the divisor and dividend registers to those locations; the clone drivers strip every tag before encoding,
# and outside a clone context st1 is returned unchanged (ordinary codegen is byte-identical).
def xa_be_leaf_tag_div(data_map, ops, d0, aloc, bloc, st0, st1):
    if ((xa_be_leaf_ctx_of(data_map) is None) or (d0 is None)):
        return st1
    else:
        return cons(
            xa_be_leaf_tag_seg(head(st1), head(st0), ops, [sym("xa-div"), xa_air_v_dst_name(d0), aloc, bloc]),
            tail(st1)
        )

# Copy of the newest-first accumulator segment xs down to the shared tail old, the newest instruction whose opcode is
# in ops gaining the trailing tag.
def xa_be_leaf_tag_seg(xs, old, ops, tag):
    return xa_be_leaf_tag_seg_acc(xs, old, ops, tag, None)

def xa_be_leaf_tag_seg_acc(xs, old, ops, tag, acc):
    if ((xs is None) or al_eq(xs, old)):
        return xa_rev_prepend(acc, xs)
    elif (pairp(head(xs)) and al_truthy(xa_be_x64_leaf_in_p(head(head(xs)), ops))):
        return xa_rev_prepend(acc, cons(xa_append_fast(head(xs), [tag]), tail(xs)))
    else:
        return xa_be_leaf_tag_seg_acc(tail(xs), old, ops, tag, cons(head(xs), acc))

# Tag location of AIR operand op whose register / slot resolution is xloc (nil for an immediate).
def xa_be_leaf_op_tag_loc(op, xloc):
    if (al_eq(xa_air_v_op_tag(op), sym("imm-i")) and
        numberp(xa_air_v_op_arg1(op)) and
        (not f64p(xa_air_v_op_arg1(op)))):
        return cons(sym("imm"), tail(xa_be_leaf_iv_word(xa_air_v_op_arg1(op))))
    elif (pairp(xloc) and
        al_truthy(xa_be_x64_leaf_in_p(head(xloc), [sym("gpr"), sym("mem")])) and
        numberp(tail(xloc))):
        return cons(head(xloc), tail(xloc))
    else:
        return [sym("unk")]

# x86-64 selector hook: tag the division just emitted for AIR operands op-a (dividend) and op-b (divisor).
def xa_be_x64_leaf_tag_div(data_map, d0, op_a, op_b, loc_map, vmap, fr, st0, st1):
    if (xa_be_leaf_ctx_of(data_map) is None):
        return st1
    else:
        return xa_be_leaf_tag_div(data_map, [65, 66, 238], d0, xa_be_leaf_op_tag_loc(op_a, (
            xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)
            if al_eq(xa_air_v_op_tag(op_a), sym("var"))
            else None
        )), xa_be_leaf_op_tag_loc(op_b, (
            xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr)
            if al_eq(xa_air_v_op_tag(op_b), sym("var"))
            else None
        )), st0, st1)

# AArch64 selector hook: tag the division just emitted for AIR operands op-a (dividend) and op-b (divisor).
def xa_be_a64_leaf_tag_div(data_map, d0, op_a, op_b, loc_map, vmap, fr, st0, st1):
    if (xa_be_leaf_ctx_of(data_map) is None):
        return st1
    else:
        return xa_be_leaf_tag_div(data_map, [sym("sdiv"), sym("udiv"), sym("udiv32")], d0, xa_be_leaf_op_tag_loc(op_a, (
            xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)
            if al_eq(xa_air_v_op_tag(op_a), sym("var"))
            else None
        )), xa_be_leaf_op_tag_loc(op_b, (
            xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr)
            if al_eq(xa_air_v_op_tag(op_b), sym("var"))
            else None
        )), st0, st1)

# True when x is a division identity tag `(xa-div name aloc bloc)`.
def xa_be_leaf_div_tag_p(x):
    return (
        pairp(x) and
        (
            al_eq(head(x), sym("xa-div")) and
            (
                al_bool(al_num_eq(xa_list_len(x), 4)) and
                (stringp(nth(1, x)) and (pairp(nth(2, x)) and pairp(nth(3, x))))
            )
        )
    )

# Rebuilt AArch64 3-register instruction new keeping the division identity tag of the instruction old it replaces, so a
# copy-propagation or move fold carries the identity to the MIR verifier (which re-proves the operand binding).
def xa_be_leaf_keep_div_tag(old, new):
    if (al_num_eq(xa_list_len(old), 5) and al_truthy(xa_be_leaf_div_tag_p(nth(4, old)))):
        return xa_append_fast(new, [nth(4, old)])
    else:
        return new

# MIR list xs with every division identity tag removed (the instruction's last element), for final encoding.
def xa_be_leaf_strip_div_tags(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(head(xs)) and al_truthy(xa_be_leaf_div_tag_p(xa_be_leaf_last(head(xs))))):
        return xa_be_leaf_strip_div_tags(tail(xs), cons(xa_be_leaf_butlast(head(xs)), acc))
    else:
        return xa_be_leaf_strip_div_tags(tail(xs), cons(head(xs), acc))

def xa_be_leaf_last(xs):
    if (tail(xs) is None):
        return head(xs)
    else:
        return xa_be_leaf_last(tail(xs))

def xa_be_leaf_butlast(xs):
    return reverse(tail(reverse(xs)))

# Build a descriptor (see the file header).
def xa_be_leaf_mk_desc(isa, abi, framed_p, raw_p, cs, n, saves):
    return [sym("leaf-frame"), isa, abi, framed_p, raw_p, cs, n, saves]

# Descriptor accessors.
def xa_be_leaf_desc_isa(d):
    return d[1]

def xa_be_leaf_desc_abi(d):
    return d[2]

def xa_be_leaf_desc_framed_p(d):
    return d[3]

def xa_be_leaf_desc_raw_p(d):
    return d[4]

def xa_be_leaf_desc_cs(d):
    return d[5]

def xa_be_leaf_desc_n(d):
    return d[6]

def xa_be_leaf_desc_saves(d):
    return d[7]

# The frameless Tier-1 descriptor (no frame, packed entry).
def xa_be_leaf_frameless_desc(isa, abi):
    return xa_be_leaf_mk_desc(isa, abi, None, None, None, 0, None)

# Round n up to a multiple of 16.
def xa_be_leaf_align16(n):
    return (al_wrap((n + 15)) & -16)

# Raw-argument save slots `(kind reg off)` for the argument registers `args` (`(kind . reg)` in ABI order), the
# first at offset `top - 8` and each next 8 bytes lower.
def xa_be_leaf_save_slots(args, top, acc):
    if (args is None):
        return reverse(acc)
    else:
        return xa_be_leaf_save_slots(tail(args), al_wrap((top - 8)), cons([head(head(args)), tail(head(args)), al_wrap((top - 8))], acc))

# x86-64 descriptor: pushes `cs` after `push rbp`, then `sub rsp, n` holding the raw-argument slots right below the
# pushed registers and the `spill` bytes of private RA spill slots below them, with `(8 + 8k + n) % 16 == 8` so the body runs with `rsp % 16 == 0`.
def xa_be_x64_leaf_mk_desc(abi, cs, raw_p, args, spill):
    k = xa_list_len(cs)
    saves = (
        xa_be_leaf_save_slots(args, al_wrap((0 - al_wrap((8 * k)))), None)
        if al_truthy(raw_p)
        else None
    )
    base = al_wrap((spill + al_wrap((8 * xa_list_len(saves)))))
    pad = (al_wrap((16 - (al_wrap((al_wrap((8 * k)) + base)) & 15))) & 15)
    return xa_be_leaf_mk_desc("x86-64", abi, (raw_p if al_truthy(raw_p) else (pairp(cs) or al_bool((spill > 0)))), raw_p, cs, al_wrap((base + pad)), saves)

# AArch64 descriptor: `n` (16-aligned) holds the `<cs>` pair slots at `[x29, #-16]`, `[x29, #-32]`, ... (an odd
# count pairs its trailing register with xzr) and the raw-argument slots right below them.
def xa_be_a64_leaf_mk_desc(cs, raw_p, args):
    cs_bytes = al_wrap((16 * (al_wrap((xa_list_len(cs) + 1)) >> 1)))
    saves = (xa_be_leaf_save_slots(args, al_wrap((0 - cs_bytes)), None) if al_truthy(raw_p) else None)
    n = xa_be_leaf_align16(al_wrap((cs_bytes + al_wrap((8 * xa_list_len(saves))))))
    return xa_be_leaf_mk_desc("aarch64", "aapcs64", (raw_p if al_truthy(raw_p) else pairp(cs)), raw_p, cs, n, saves)

# True when register r appears at most once in xs.
def xa_be_leaf_uniq_p(xs, seen):
    if (xs is None):
        return True
    elif (head(xs) in seen):
        return None
    else:
        return xa_be_leaf_uniq_p(tail(xs), map_put(seen, head(xs), True))

# True when every save slot of `saves` is 8-byte aligned, inside `[lo, hi)`, and pairwise disjoint (distinct
# offsets of 8-byte slots), and names each `(kind . reg)` once.
def xa_be_leaf_saves_ok_p(saves, lo, hi, offs, regs):
    if (saves is None):
        return True
    else:
        s = head(saves)
        off = nth(2, s)
        key = (str(nth(0, s)) + ":" + str(nth(1, s)))
        return (
            (
                (
                    (
                        (
                            (
                                (
                                    xa_be_leaf_saves_ok_p(tail(saves), lo, hi, map_put(offs, off, True), map_put(regs, key, True))
                                    if (al_eq(nth(0, s), sym("g")) or al_eq(nth(0, s), sym("f")))
                                    else None
                                )
                                if (not (key in regs))
                                else None
                            )
                            if (not (off in offs))
                            else None
                        )
                        if (al_wrap((off + 8)) <= hi)
                        else None
                    )
                    if (off >= lo)
                    else None
                )
                if al_num_eq((off & 7), 0)
                else None
            )
            if numberp(off)
            else None
        )

# Allowed callee-saved GPRs of a framed leaf: SysV rbx/r12..r15, Win64 also rdi/rsi, AArch64 x19..x27 ONLY.
def xa_be_leaf_cs_allowed(isa, abi):
    if al_equal(isa, "aarch64"):
        return [19, 20, 21, 22, 23, 24, 25, 26, 27]
    elif al_equal(abi, "win64"):
        return [3, 6, 7, 12, 13, 14, 15]
    else:
        return [3, 12, 13, 14, 15]

# True when every element of xs is in ys.
def xa_be_leaf_subset_p(xs, ys):
    if (xs is None):
        return True
    elif al_truthy(xa_be_x64_leaf_in_p(head(xs), ys)):
        return xa_be_leaf_subset_p(tail(xs), ys)
    else:
        return None

# Check a descriptor (Section 3.6): allowed unique callee-saved set, `n` within 4096 B (Win64 Tier 2 within
# 3968 B), ISA alignment (x86-64 `(8k + n) % 16 == 0`; AArch64 `n % 16 == 0`), save slots disjoint and inside the
# private allocation below the callee-saved area, a frameless descriptor carrying nothing.
def xa_be_leaf_desc_ok_p(d, tier):
    isa = xa_be_leaf_desc_isa(d)
    abi = xa_be_leaf_desc_abi(d)
    cs = xa_be_leaf_desc_cs(d)
    n = xa_be_leaf_desc_n(d)
    k = xa_list_len(cs)
    cs_bytes = (al_wrap((16 * (al_wrap((k + 1)) >> 1))) if al_equal(isa, "aarch64") else al_wrap((8 * k)))
    if (not (vecp(d) and al_eq(d[0], sym("leaf-frame")) and numberp(n) and (n >= 0))):
        return None
    elif (not al_truthy(xa_be_leaf_desc_framed_p(d))):
        return (
            al_bool((cs is None)) and
            (
                al_bool(al_num_eq(n, 0)) and
                (
                    al_bool((xa_be_leaf_desc_saves(d) is None)) and
                    al_bool((not al_truthy(xa_be_leaf_desc_raw_p(d))))
                )
            )
        )
    else:
        return (
            (
                (
                    (
                        (
                            (
                                xa_be_leaf_saves_ok_p(xa_be_leaf_desc_saves(d), (al_wrap((0 - n)) if al_equal(isa, "aarch64") else al_wrap((0 - al_wrap((cs_bytes + n))))), al_wrap((0 - cs_bytes)), {}, {})
                                if al_truthy(al_or(xa_be_leaf_desc_raw_p(d), lambda: al_bool((xa_be_leaf_desc_saves(d) is None))))
                                else None
                            )
                            if al_truthy((al_bool((n >= cs_bytes)) if al_equal(isa, "aarch64") else True))
                            else None
                        )
                        if al_truthy((
                            al_bool(al_num_eq((n & 15), 0))
                            if al_equal(isa, "aarch64")
                            else al_bool(al_num_eq((al_wrap((al_wrap((8 * k)) + n)) & 15), 0))
                        ))
                        else None
                    )
                    if (n <= (3968 if (al_equal(abi, "win64") and al_num_eq(tier, 2)) else 4096))
                    else None
                )
                if al_truthy(xa_be_leaf_uniq_p(cs, {}))
                else None
            )
            if al_truthy(xa_be_leaf_subset_p(cs, xa_be_leaf_cs_allowed(isa, abi)))
            else None
        )

# Raw-argument registers `(kind . reg)` of params on x86-64 in ABI order: SysV GPRs rdi..r9 and xmm0..7; Win64
# positional slots rcx/rdx/r8/r9 or xmm<pos>.
def xa_be_x64_leaf_arg_regs(params, win64_p, pos, gi, fi, acc):
    if (params is None):
        return reverse(acc)
    else:
        f64_p = al_equal(xa_be_x64_param_fty(head(params)), "f64")
        return xa_be_x64_leaf_arg_regs(tail(params), win64_p, al_wrap((pos + 1)), (gi if al_truthy(f64_p) else al_wrap((gi + 1))), (al_wrap((fi + 1)) if al_truthy(f64_p) else fi), cons(
            (cons(sym("f"), pos) if (al_truthy(f64_p) and al_truthy(win64_p)) else (cons(sym("f"), fi) if al_truthy(f64_p) else (cons(sym("g"), nth(pos, [1, 2, 8, 9])) if al_truthy(win64_p) else cons(sym("g"), nth(gi, [7, 6, 2, 1, 8, 9]))))),
            acc
        ))

# Store (`store-p`) or reload every raw-argument slot of saves (base rbp): `mov [rbp+off], r` / `movsd [rbp+off], x`.
def xa_be_x64_leaf_slot_moves(saves, store_p, acc):
    if (saves is None):
        return reverse(acc)
    else:
        s = head(saves)
        g_p = al_eq(nth(0, s), sym("g"))
        r = nth(1, s)
        off = nth(2, s)
        return xa_be_x64_leaf_slot_moves(tail(saves), store_p, cons(
            ([3, 5, off, r] if (al_truthy(store_p) and al_truthy(g_p)) else ([96, 5, off, r] if al_truthy(store_p) else ([2, r, 5, off] if al_truthy(g_p) else [95, r, 5, off]))),
            acc
        ))

# Framed prologue: `push rbp; mov rbp, rsp; push <cs_1..k>; [sub rsp, n]` then the Tier-2 raw-argument saves.
def xa_be_x64_leaf_prologue(d):
    return xa_append_fast(
        xa_append_fast([[18, 5], [1, 5, 4]], xa_be_x64_leaf_push_list(xa_be_leaf_desc_cs(d), None)),
        xa_append_fast(
            ([[12, 4, xa_be_leaf_desc_n(d)]] if (xa_be_leaf_desc_n(d) > 0) else None),
            (
                xa_be_x64_leaf_slot_moves(xa_be_leaf_desc_saves(d), True, None)
                if al_truthy(xa_be_leaf_desc_raw_p(d))
                else None
            )
        )
    )

# `push r` for each register of cs, in order.
def xa_be_x64_leaf_push_list(cs, acc):
    if (cs is None):
        return reverse(acc)
    else:
        return xa_be_x64_leaf_push_list(tail(cs), cons([18, head(cs)], acc))

# Framed epilogue ending in `tail`: `[add rsp, n;] pop <cs_k..1>; pop rbp; tail`, with nothing after the last pop.
def xa_be_x64_leaf_epilogue(d, tail_2):
    return xa_append_fast(
        ([[11, 4, xa_be_leaf_desc_n(d)]] if (xa_be_leaf_desc_n(d) > 0) else None),
        xa_append_fast(xa_be_x64_leaf_pop_rev(xa_be_leaf_desc_cs(d), None), [[19, 5], tail_2])
    )

# `pop r` for each register of cs, in reverse push order (the last pushed register is popped first).
def xa_be_x64_leaf_pop_rev(cs, acc):
    if (cs is None):
        return acc
    else:
        return xa_be_x64_leaf_pop_rev(tail(cs), cons([19, head(cs)], acc))

# The Tier-2 bailout stub: restore every raw argument, tear the frame down, and `jmp xa_lf_slow_<c-sym>`.
def xa_be_x64_leaf_bail_stub(d, c_sym):
    return cons(
        [0, xa_be_leaf_bail_lbl(c_sym)],
        xa_append_fast(
            xa_be_x64_leaf_slot_moves(xa_be_leaf_desc_saves(d), None, None),
            xa_be_x64_leaf_epilogue(d, [7, xa_be_leaf_slow_lbl(c_sym)])
        )
    )

# Replace every `ret` of the swept clone body with the framed epilogue (frameless bodies are returned unchanged).
def xa_be_x64_leaf_frame_rets(body, d, acc):
    if (body is None):
        return reverse(acc)
    elif (al_truthy(xa_be_leaf_desc_framed_p(d)) and al_equal(head(body), [21])):
        return xa_be_x64_leaf_frame_rets(tail(body), d, xa_rev_prepend(xa_be_x64_leaf_epilogue(d, [21]), acc))
    else:
        return xa_be_x64_leaf_frame_rets(tail(body), d, cons(head(body), acc))

# The complete `xa_lf_fast_<c-sym>` body: label, prologue (framed), the raw-entry packing `pack` (Tier-2 raw
# convention), the clone with framed returns, and the bailout stub for Tier 2 only.
def xa_be_x64_leaf_fast_body(c_sym, body, d, tier, pack):
    return cons(
        [0, xa_be_leaf_fast_lbl(c_sym)],
        xa_append_fast(
            (xa_be_x64_leaf_prologue(d) if al_truthy(xa_be_leaf_desc_framed_p(d)) else None),
            xa_append_fast(
                pack,
                xa_append_fast(
                    xa_be_x64_leaf_frame_rets(body, d, None),
                    (xa_be_x64_leaf_bail_stub(d, c_sym) if al_num_eq(tier, 2) else None)
                )
            )
        )
    )

# GPR mask a leaf may touch: SysV rax/rcx/rdx/rsi/rdi/r8..r11, Win64 rax/rcx/rdx/r8..r11, plus the allowed
# callee-saved set when cs-p (a framed leaf saves exactly the ones it uses).
def xa_be_x64_leaf_rmask(win64_p, cs_p):
    return ((3847 if al_truthy(win64_p) else 4039) | ((61640 if al_truthy(win64_p) else 61448) if al_truthy(cs_p) else 0))

# Bit of GPR r when allowed by rmask, else -1.
def xa_be_x64_leaf_rbit(r, rmask):
    if (numberp(r) and
        (r >= 0) and
        (r <= 15) and
        (not al_num_eq((rmask & al_wrap((1 << (r & 63)))), 0))):
        return al_wrap((1 << (r & 63)))
    else:
        return -1

# OR of the bits of the GPR operands of ins at positions ps (all allowed), or -1.
def xa_be_x64_leaf_rbits(ins, ps, rmask, acc):
    if (ps is None):
        return acc
    else:
        b = xa_be_x64_leaf_rbit(nth(head(ps), ins), rmask)
        if (b < 0):
            return -1
        else:
            return xa_be_x64_leaf_rbits(ins, tail(ps), rmask, (acc | b))

# True when every XMM operand of ins at positions ps passes `xa-be-x64-leaf-xmm-ok-p` (xmm0..5 only on Win64).
def xa_be_x64_leaf_xmms_ok_p(ins, ps, win64_p):
    return (
        True
        if (ps is None)
        else (
            xa_be_x64_leaf_xmms_ok_p(ins, tail(ps), win64_p)
            if al_truthy(xa_be_x64_leaf_xmm_ok_p(nth(head(ps), ins), win64_p))
            else None
        )
    )

# True when x is an int32 displacement or immediate.
def xa_be_x64_leaf_i32_p(x):
    return (
        numberp(x) and
        (al_bool((not f64p(x))) and (al_bool((x >= -2147483648)) and al_bool((x <= 2147483647))))
    )

# Displacement of an indexed SIB form (optional 5th field, default 0).
def xa_be_x64_leaf_idx_disp(ins):
    if (xa_list_len(ins) > 4):
        return nth(4, ins)
    else:
        return 0

# True when r may be a SIB index (never rsp = 4; r12 = 12 is valid with REX.X = 1 per Intel SDM Vol 2 Table 2-3).
def xa_be_x64_leaf_idx_ok_p(r):
    return (numberp(r) and al_bool((not al_equal(r, 4))))

# Audited x86-64 leaf MIR allowlist (Section 3.3): return the mask of GPRs ins names, or -1 to fail closed.
# Register-only integer and scalar SSE2 forms over the allowed GPRs and XMMs; with mem-p the base+disp, indexed SIB
# and scalar SSE foreign loads/stores of the catalogue (int32 displacements, index never rsp (r12 allowed via
# REX.X=1), no gs:/fs:, no RIP-relative write); multiply / divide forms (`cqo`, `mul`, `imul`, `div`, `idiv`; never
# `div r32` 238); branches only to clone labels (keys of lm, the bailout label included).
def xa_be_x64_leaf_mir_regs(ins, lm, rmask, win64_p, mo):
    op = (head(ins) if pairp(ins) else None)
    mem_p = (mo[0] if vecp(mo) else mo)
    if (not numberp(op)):
        return -1
    elif al_truthy(xa_be_x64_leaf_spill_p(ins, mo)):
        if al_truthy(xa_be_x64_leaf_in_p(op, [2, 3])):
            return xa_be_x64_leaf_rbits(ins, ([1] if al_num_eq(op, 2) else [3]), rmask, 0)
        elif al_truthy(xa_be_x64_leaf_xmms_ok_p(ins, ([1] if al_num_eq(op, 95) else [3]), win64_p)):
            return 0
        else:
            return -1
    elif al_truthy(xa_be_x64_leaf_in_p(op, [0, 21, 51, 191, 52])):
        return 0
    elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
        if (stringp(nth(1, ins)) and (nth(2, ins) in lm)):
            return 0
        else:
            return -1
    elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
        if (nth(1, ins) in lm):
            return 0
        else:
            return -1
    elif al_num_eq(op, 14):
        if al_truthy(xa_be_x64_leaf_i32_p(nth(3, ins))):
            return xa_be_x64_leaf_rbits(ins, [1, 2], rmask, 0)
        else:
            return -1
    elif al_truthy(xa_be_x64_leaf_in_p(op, [1, 22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 56, 69, 77, 78, 189, 139, 163])):
        return xa_be_x64_leaf_rbits(ins, [1, 2], rmask, 0)
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            4,
            10,
            11,
            12,
            13,
            31,
            32,
            33,
            34,
            35,
            36,
            57,
            58,
            61,
            62,
            67,
            137,
            183,
            138,
            207,
            141,
            63,
            64,
            65,
            66
        ]
    )):
        return xa_be_x64_leaf_rbits(ins, [1], rmask, (7 if al_truthy(xa_be_x64_leaf_in_p(op, [57, 58, 67, 63, 64, 65, 66])) else 0))
    elif al_num_eq(op, 148):
        return xa_be_x64_leaf_rbits(ins, [1, 2, 3], rmask, 0)
    elif al_num_eq(op, 76):
        return xa_be_x64_leaf_rbits(ins, [2, 3], rmask, 0)
    elif al_num_eq(op, 140):
        return xa_be_x64_leaf_rbits(ins, [2], rmask, 0)
    elif al_num_eq(op, 145):
        if al_truthy(xa_be_x64_leaf_in_p(nth(1, ins), [8, 16, 32])):
            return xa_be_x64_leaf_rbits(ins, [2, 3], rmask, 0)
        else:
            return -1
    elif al_num_eq(op, 16):
        if al_equal(nth(2, ins), "rt_val_t"):
            return xa_be_x64_leaf_rbits(ins, [1], rmask, 0)
        else:
            return -1
    elif al_truthy(xa_be_x64_leaf_in_p(op, [79, 92])):
        if al_truthy(xa_be_x64_leaf_xmms_ok_p(ins, [1], win64_p)):
            return xa_be_x64_leaf_rbits(ins, [2], rmask, 0)
        else:
            return -1
    elif al_num_eq(op, 80):
        if al_truthy(xa_be_x64_leaf_xmms_ok_p(ins, [2], win64_p)):
            return xa_be_x64_leaf_rbits(ins, [1], rmask, 0)
        else:
            return -1
    elif al_truthy(xa_be_x64_leaf_in_p(op, [83, 86, 87, 88, 89, 90, 91, 94, 152, 168, 184, 185, 195, 116, 117])):
        if al_truthy(xa_be_x64_leaf_xmms_ok_p(ins, [1, 2], win64_p)):
            return 0
        else:
            return -1
    elif (not al_truthy(mem_p)):
        return -1
    else:
        return xa_be_x64_leaf_mir_mem_regs(ins, op, rmask, win64_p)

# True when ins is a private RA spill or reload in the clone's own frame: `mov r, [rbp+off]` (2), `mov [rbp+off], r`
# (3), `movsd x, [rbp+off]` (95) or `movsd [rbp+off], x` (96) with off an 8-aligned slot of the RA spill range
# `[lo, hi)` carried by mode mo `#(mem-p lo hi)` (remapped into the descriptor's private area at assembly).
def xa_be_x64_leaf_spill_p(ins, mo):
    return (
        (
            (
                lambda op:
                    (
                        lambda base:
                            (
                                lambda off:
                                    (
                                        al_equal(base, 5) and
                                        (
                                            numberp(off) and
                                            (
                                                al_bool(al_num_eq((off & 7), 0)) and
                                                (al_bool((off >= mo[1])) and al_bool((al_wrap((off + 8)) <= mo[2])))
                                            )
                                        )
                                    )
                            )((nth(3, ins) if al_truthy(xa_be_x64_leaf_in_p(op, [2, 95])) else (nth(2, ins) if al_truthy(xa_be_x64_leaf_in_p(op, [3, 96])) else None)))
                    )((nth(2, ins) if al_truthy(xa_be_x64_leaf_in_p(op, [2, 95])) else (nth(1, ins) if al_truthy(xa_be_x64_leaf_in_p(op, [3, 96])) else -1)))
            )(head(ins))
            if pairp(ins)
            else None
        )
        if vecp(mo)
        else None
    )

# Foreign-memory half of `xa-be-x64-leaf-mir-regs` (Section 3.3 MIR catalogue).
def xa_be_x64_leaf_mir_mem_regs(ins, op, rmask, win64_p):
    if al_truthy(xa_be_x64_leaf_in_p(op, [2, 38, 135, 143, 245])):
        if al_truthy(xa_be_x64_leaf_i32_p(nth(3, ins))):
            return xa_be_x64_leaf_rbits(ins, [1, 2], rmask, 0)
        else:
            return -1
    elif al_truthy(xa_be_x64_leaf_in_p(op, [3, 39, 136, 144])):
        if al_truthy(xa_be_x64_leaf_i32_p(nth(2, ins))):
            return xa_be_x64_leaf_rbits(ins, [1, 3], rmask, 0)
        else:
            return -1
    elif al_num_eq(op, 142):
        if (al_truthy(xa_be_x64_leaf_i32_p(nth(2, ins))) and al_truthy(xa_be_x64_leaf_i32_p(nth(3, ins)))):
            return xa_be_x64_leaf_rbits(ins, [1], rmask, 0)
        else:
            return -1
    elif al_truthy(xa_be_x64_leaf_in_p(op, [40, 42, 44, 120, 187, 246, 247])):
        if (al_truthy(xa_be_x64_leaf_idx_ok_p(nth(3, ins))) and
            al_truthy(xa_be_x64_leaf_i32_p(xa_be_x64_leaf_idx_disp(ins)))):
            return xa_be_x64_leaf_rbits(ins, [1, 2, 3], rmask, 0)
        else:
            return -1
    elif al_truthy(xa_be_x64_leaf_in_p(op, [41, 43, 45, 188, 248])):
        if (al_truthy(xa_be_x64_leaf_idx_ok_p(nth(2, ins))) and
            al_truthy(xa_be_x64_leaf_i32_p(xa_be_x64_leaf_idx_disp(ins)))):
            return xa_be_x64_leaf_rbits(ins, [1, 2, 3], rmask, 0)
        else:
            return -1
    elif al_truthy(xa_be_x64_leaf_in_p(op, [95, 114])):
        if (al_truthy(xa_be_x64_leaf_i32_p(nth(3, ins))) and
            al_truthy(xa_be_x64_leaf_xmms_ok_p(ins, [1], win64_p))):
            return xa_be_x64_leaf_rbits(ins, [2], rmask, 0)
        else:
            return -1
    elif al_truthy(xa_be_x64_leaf_in_p(op, [96, 115])):
        if (al_truthy(xa_be_x64_leaf_i32_p(nth(2, ins))) and
            al_truthy(xa_be_x64_leaf_xmms_ok_p(ins, [3], win64_p))):
            return xa_be_x64_leaf_rbits(ins, [1], rmask, 0)
        else:
            return -1
    elif al_truthy(xa_be_x64_leaf_in_p(op, [196, 197])):
        if (al_truthy(xa_be_x64_leaf_idx_ok_p(nth(3, ins))) and
            al_truthy(xa_be_x64_leaf_i32_p(nth(4, ins))) and
            al_truthy(xa_be_x64_leaf_in_p(nth(5, ins), [0, 1, 2, 3])) and
            al_truthy(xa_be_x64_leaf_xmms_ok_p(ins, [1], win64_p))):
            return xa_be_x64_leaf_rbits(ins, [2, 3], rmask, 0)
        else:
            return -1
    else:
        return -1

# Scan one block up to its first ret/jmp: `(successors . falls-through-p)`, 'fail on a branch outside lm. A branch
# to the bailout label `bail` is an exit (the stub is appended later, only for Tier 2).
def xa_be_x64_leaf_u_succs(xs, lm, bail, acc):
    if (xs is None):
        return cons(acc, True)
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else None)
        if al_equal(op, 21):
            return cons(acc, None)
        elif (al_equal(op, 7) or al_equal(op, 8)):
            if al_equal(nth(1, ins), bail):
                return cons(acc, None)
            elif (nth(1, ins) in lm):
                return cons(cons(nth(1, ins), acc), None)
            else:
                return sym("fail")
        elif (al_equal(op, 5) or al_equal(op, 6)):
            if al_equal(nth(2, ins), bail):
                return xa_be_x64_leaf_u_succs(tail(xs), lm, bail, acc)
            elif (nth(2, ins) in lm):
                return xa_be_x64_leaf_u_succs(tail(xs), lm, bail, cons(nth(2, ins), acc))
            else:
                return sym("fail")
        else:
            return xa_be_x64_leaf_u_succs(tail(xs), lm, bail, acc)

# Unreachable-MIR sweep: mark every block reachable from wl (branches and fallthrough; bailout jumps are exits);
# 'fail when a reachable block falls off the end or branches outside the clone.
def xa_be_x64_leaf_u_reach(wl, bm, nxt, lm, bail, seen):
    if (wl is None):
        return seen
    elif al_truthy(seen.get(head(wl))):
        return xa_be_x64_leaf_u_reach(tail(wl), bm, nxt, lm, bail, seen)
    elif (not (head(wl) in bm)):
        return sym("fail")
    else:
        sr = xa_be_x64_leaf_u_succs(bm.get(head(wl)), lm, bail, None)
        if al_eq(sr, sym("fail")):
            return sym("fail")
        elif (al_truthy(tail(sr)) and (not (head(wl) in nxt))):
            return sym("fail")
        else:
            return xa_be_x64_leaf_u_reach(xa_rev_prepend(head(sr), (cons(nxt.get(head(wl)), tail(wl)) if al_truthy(tail(sr)) else tail(wl))), bm, nxt, lm, bail, map_put(seen, head(wl), True))

# Copy one reachable block up to its first ret/jmp (align16 padding kept after it), renaming branch targets through
# lm (short branches widened), each instruction checked by `xa-be-x64-leaf-mir-regs`. Returns
# `(rev-acc . used-mask)` or 'fail.
def xa_be_x64_leaf_u_emit_insts(xs, lm, rmask, win64_p, mem_p, dead, acc, used):
    if (xs is None):
        return cons(acc, used)
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else None)
        if al_truthy(dead):
            return xa_be_x64_leaf_u_emit_insts(tail(xs), lm, rmask, win64_p, mem_p, True, (cons(ins, acc) if (al_equal(ins, [51]) or al_equal(ins, [191])) else acc), used)
        else:
            m = xa_be_x64_leaf_mir_regs(ins, lm, rmask, win64_p, mem_p)
            if (m < 0):
                return sym("fail")
            elif al_equal(op, 21):
                return xa_be_x64_leaf_u_emit_insts(tail(xs), lm, rmask, win64_p, mem_p, True, cons(ins, acc), (used | m))
            elif (al_equal(op, 7) or al_equal(op, 8)):
                return xa_be_x64_leaf_u_emit_insts(tail(xs), lm, rmask, win64_p, mem_p, True, cons([7, lm.get(nth(1, ins))], acc), used)
            elif (al_equal(op, 5) or al_equal(op, 6)):
                return xa_be_x64_leaf_u_emit_insts(tail(xs), lm, rmask, win64_p, mem_p, None, cons([5, nth(1, ins), lm.get(nth(2, ins))], acc), used)
            else:
                return xa_be_x64_leaf_u_emit_insts(tail(xs), lm, rmask, win64_p, mem_p, None, cons(ins, acc), (used | m))

# Emit the swept blocks in layout order under their clone labels: `(rev-acc . used-mask)` or 'fail.
def xa_be_x64_leaf_u_emit_blks(blks, seen, lm, rmask, win64_p, mem_p, acc, used):
    if (blks is None):
        return cons(acc, used)
    elif (seen.get(head(head(blks))) is None):
        return xa_be_x64_leaf_u_emit_blks(tail(blks), seen, lm, rmask, win64_p, mem_p, acc, used)
    else:
        r = xa_be_x64_leaf_u_emit_insts(tail(head(blks)), lm, rmask, win64_p, mem_p, None, cons([0, lm.get(head(head(blks)))], acc), used)
        if al_eq(r, sym("fail")):
            return sym("fail")
        else:
            return xa_be_x64_leaf_u_emit_blks(tail(blks), seen, lm, rmask, win64_p, mem_p, head(r), tail(r))

# Number of branches to the bailout label left in the swept stream (Tier 2 iff positive).
def xa_be_leaf_bail_refs(xs, bail, n):
    if (xs is None):
        return n
    elif (pairp(head(xs)) and
        ((al_truthy(xa_be_x64_leaf_in_p(head(head(xs)), [5, 6])) and al_equal(nth(2, head(xs)), bail)) or
            (al_truthy(xa_be_x64_leaf_in_p(head(head(xs)), [7, 8])) and al_equal(nth(1, head(xs)), bail)))):
        return xa_be_leaf_bail_refs(tail(xs), bail, al_wrap((n + 1)))
    else:
        return xa_be_leaf_bail_refs(tail(xs), bail, n)

# Callee-saved registers (in cs-order) whose bit is set in used.
def xa_be_leaf_used_cs(order, used, acc):
    if (order is None):
        return reverse(acc)
    elif (not al_num_eq((used & al_wrap((1 << (head(order) & 63)))), 0)):
        return xa_be_leaf_used_cs(tail(order), used, cons(head(order), acc))
    else:
        return xa_be_leaf_used_cs(tail(order), used, acc)

# Strip the RA-emitted frame of a spilling clone body: `push rbp; mov rbp, rsp; [push imm;] [sub rsp, S]` at entry and
# `mov rsp, rbp; pop rbp; ret` at every exit (the canonical leaf template replaces both). Returns `#(body h s)` with
# the RA spill slots in `[-(h + s), -h)` (h = 8 with the header push), `#(xs 0 0)` for a frameless body, or 'fail.
def xa_be_x64_leaf_ra_unframe(xs):
    if (not (pairp(xs) and al_equal(head(xs), [18, 5]))):
        return [xs, 0, 0]
    elif (not (pairp(tail(xs)) and al_equal(nth(1, xs), [1, 5, 4]))):
        return sym("fail")
    else:
        r1 = tail(tail(xs))
        h = (8 if (pairp(r1) and pairp(head(r1)) and al_equal(head(head(r1)), 20)) else 0)
        r2 = (tail(r1) if al_num_eq(h, 8) else r1)
        s = (
            nth(2, head(r2))
            if (pairp(r2) and
                pairp(head(r2)) and
                al_equal(head(head(r2)), 12) and
                al_equal(nth(1, head(r2)), 4) and
                numberp(nth(2, head(r2))))
            else 0
        )
        r3 = (tail(r2) if (s > 0) else r2)
        if ((not al_num_eq((s & 7), 0)) or (s > 2048)):
            return sym("fail")
        else:
            return [xa_be_x64_leaf_unframe_exits(r3, None), h, s]

# Replace every `mov rsp, rbp; pop rbp; ret` exit with a plain `ret`.
def xa_be_x64_leaf_unframe_exits(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif (al_equal(head(xs), [1, 4, 5]) and
        pairp(tail(xs)) and
        al_equal(nth(1, xs), [19, 5]) and
        pairp(tail(tail(xs))) and
        al_equal(nth(2, xs), [21])):
        return xa_be_x64_leaf_unframe_exits(tail(tail(tail(xs))), cons([21], acc))
    else:
        return xa_be_x64_leaf_unframe_exits(tail(xs), cons(head(xs), acc))

# Remap the RA spill slot offsets of a clone body into the descriptor's private spill area: a slot `off` of the RA
# frame (header h) moves to `off + h - 8k - 8 * nsaves` below the callee-saved pushes and the raw-argument slots.
def xa_be_x64_leaf_remap_spills(xs, delta, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else None)
        return xa_be_x64_leaf_remap_spills(tail(xs), delta, cons(
            ([op, nth(1, ins), 5, al_wrap((nth(3, ins) + delta))] if (al_truthy(xa_be_x64_leaf_in_p(op, [2, 95])) and al_equal(nth(2, ins), 5)) else ([op, 5, al_wrap((nth(2, ins) + delta)), nth(3, ins)] if (al_truthy(xa_be_x64_leaf_in_p(op, [3, 96])) and al_equal(nth(1, ins), 5)) else ins)),
            acc
        ))

# x86-64 MIR clone of a unified leaf body (Sections 3.4-3.5): strip the provably dead entry checks, map labels, run
# the unreachable-MIR sweep (bailout jumps are exits), check every reachable instruction against the allowlist, and
# take the tier from the swept stream. Returns `#(body tier used-cs)` (body: clone instructions with plain `ret`s and
# jumps to the bailout label) or nil.
def xa_be_x64_leaf_clone_u(u_ir, flbl, c_sym, fixr, win64_p, cs_p, mem_p, spill_p):
    ir = xa_norm_insts(u_ir)
    bail = xa_be_leaf_bail_lbl(c_sym)
    uf = (
        xa_be_x64_leaf_ra_unframe(xa_be_x64_leaf_strip_gs224(xa_be_x64_leaf_strip_dbg(tail(ir), None), None))
        if (pairp(ir) and al_equal(head(ir), [0, flbl]))
        else sym("fail")
    )
    body0 = (
        sym("fail")
        if (al_eq(uf, sym("fail")) or ((not al_truthy(spill_p)) and (uf[2] > 0)))
        else uf[0]
    )
    mo = (
        [mem_p, al_wrap((0 - al_wrap((uf[1] + uf[2])))), al_wrap((0 - uf[1]))]
        if ((not al_eq(uf, sym("fail"))) and (uf[2] > 0))
        else mem_p
    )
    lm0 = (
        sym("fail")
        if al_eq(body0, sym("fail"))
        else xa_be_x64_leaf_label_map(body0, flbl, (".Llf_" + (c_sym + "_")), {}, {})
    )
    lm = (sym("fail") if (al_eq(lm0, sym("fail")) or (bail in lm0)) else map_put(lm0, bail, bail))
    tails = (
        None
        if al_eq(lm, sym("fail"))
        else map_put(xa_be_x64_leaf_label_tails(body0, {}), bail, [[21]])
    )
    sh = (
        sym("fail")
        if (al_eq(lm, sym("fail")) or al_truthy(xa_be_x64_leaf_refs_p(body0, flbl)))
        else xa_be_x64_leaf_strip_head(body0, fixr, None, None, tails)
    )
    body = (sym("fail") if al_eq(sh, sym("fail")) else tail(sh))
    blks = (None if al_eq(body, sym("fail")) else xa_be_x64_leaf_split(body, flbl, None, None))
    seen = (
        sym("fail")
        if al_eq(body, sym("fail"))
        else xa_be_x64_leaf_u_reach([flbl], xa_be_x64_leaf_blk_map(blks, {}), xa_be_x64_leaf_next_map(blks, {}), lm, bail, {})
    )
    rmask = xa_be_x64_leaf_rmask(win64_p, cs_p)
    r = (
        sym("fail")
        if al_eq(seen, sym("fail"))
        else xa_be_x64_leaf_u_emit_blks(blks, seen, map_put(lm, flbl, (".Lleaf_" + c_sym)), rmask, win64_p, mo, None, 0)
    )
    fwd = (None if al_eq(r, sym("fail")) else reverse(head(r)))
    if ((not al_eq(r, sym("fail"))) and
        al_truthy(xa_be_x64_leaf_ends_p(head(r))) and
        ((not al_truthy(head(sh))) or
            al_truthy(xa_be_x64_leaf_r11_dead_p(fwd, 11, map_put(xa_be_x64_leaf_label_tails(fwd, {}), bail, [[21]]), {})))):
        return [
            fwd,
            (2 if (xa_be_leaf_bail_refs(fwd, bail, 0) > 0) else 1),
            xa_be_leaf_used_cs(([3, 6, 7, 12, 13, 14, 15] if al_truthy(win64_p) else [3, 12, 13, 14, 15]), tail(r), None),
            uf[2],
            uf[1]
        ]
    else:
        return None

# Unified x86-64 signature gate (Section 3.1): SysV <= 6 GPR + <= 8 XMM, Win64 <= 4 positional slots; C parameters
# i64/int/u64/c-ptr/i32/u32/bool/f64; C returns i64/int/u64/i32/u32/bool/void/f64.
def xa_be_x64_leaf_u_sig_p(params, ret_ty, win64_p):
    return (
        xa_be_x64_leaf_sig_ok_td_p(params, "i64", win64_p, 0, 0)
        if al_truthy(xa_be_x64_leaf_in_p(ret_ty, ["i64", "int", "u64", "i32", "u32", "bool", "void", "f64"]))
        else None
    )

# Framed-leaf RA target: the volatile set first, then the allowed callee-saved GPRs as allocatable scratch (the leaf
# template saves exactly the ones the body uses), rbp/rsp pinned; Win64 keeps xmm0..5 only.
def xa_be_x64_leaf_ra_tgt_cs(win64_p):
    if al_truthy(win64_p):
        return xa_air_ra_mk_target(
            "x86-64",
            None,
            None,
            ["rax", "rcx", "rdx", "r8", "r9", "r10", "rbx", "rsi", "rdi", "r12", "r13", "r14", "r15"],
            ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"],
            None,
            ["rbp", "rsp"],
            ["r11"],
            8,
            ["rcx", "rdx", "r8", "r9"],
            ["rax", "rdx", "rcx", "r8"]
        )
    else:
        return xa_air_ra_mk_target(
            "x86-64",
            None,
            None,
            ["rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "rbx", "r12", "r13", "r14", "r15"],
            [
                "xmm0",
                "xmm1",
                "xmm2",
                "xmm3",
                "xmm4",
                "xmm5",
                "xmm6",
                "xmm7",
                "xmm8",
                "xmm9",
                "xmm10",
                "xmm11",
                "xmm12",
                "xmm13",
                "xmm14"
            ],
            None,
            ["rbp", "rsp"],
            ["r11", "xmm15"],
            8,
            ["rdi", "rsi", "rdx", "rcx", "r8", "r9"],
            ["rax", "rdx", "rcx", "r8"]
        )

# Compile lfn under the explicit clone context of c-sym (Section 3.5) with RA target ra-tgt; the MIR list or nil
# (any compile error or `.rodata` cmod data declines).
def xa_be_x64_leaf_u_compile(lfn, flbl, c_sym, ra_tgt, td):
    fm = map_put({}, xa_air_fn_name(lfn), [flbl, ""])
    cr = xa_be_x64_compile_fn_ra_sv_td_nhr(
        lfn,
        fm,
        xa_be_leaf_ctx_data_map(c_sym, None),
        xa_cmod_new(),
        None,
        True,
        ra_tgt,
        {},
        td,
        None,
        None
    )
    if (al_truthy(xa_air_err_p(cr)) or (not (xa_cmod_xcmdata(nth(1, tail(cr))) is None))):
        return None
    else:
        return nth(0, tail(cr))

# XMM operand positions of a leaf MIR instruction: exactly the positions `xa-be-x64-leaf-mir-regs` checks with
# `xa-be-x64-leaf-xmms-ok-p` ('() for every other form, which that allowlist checks as GPR-only or rejects), or
# 'unknown for a non-instruction.
def xa_be_x64_leaf_xmm_pos(ins):
    op = (head(ins) if pairp(ins) else None)
    if (not numberp(op)):
        return sym("unknown")
    elif al_truthy(xa_be_x64_leaf_in_p(op, [95, 114, 79, 92, 196, 197])):
        return [1]
    elif al_truthy(xa_be_x64_leaf_in_p(op, [96, 115])):
        return [3]
    elif al_num_eq(op, 80):
        return [2]
    elif al_truthy(xa_be_x64_leaf_in_p(op, [83, 86, 87, 88, 89, 90, 91, 94, 152, 168, 184, 185, 195, 116, 117])):
        return [1, 2]
    else:
        return None

# Every XMM register the MIR names (a list), or 'unknown.
def xa_be_x64_leaf_xmm_used(mir, acc):
    if (mir is None):
        return acc
    else:
        ps = xa_be_x64_leaf_xmm_pos(head(mir))
        if al_eq(ps, sym("unknown")):
            return sym("unknown")
        else:
            return xa_be_x64_leaf_xmm_used(tail(mir), xa_be_x64_leaf_xmm_add(head(mir), ps, acc))

def xa_be_x64_leaf_xmm_add(ins, ps, acc):
    if (ps is None):
        return acc
    else:
        x = nth(head(ps), ins)
        return xa_be_x64_leaf_xmm_add(ins, tail(ps), (cons(x, acc) if (numberp(x) and (not al_truthy(xa_be_x64_leaf_in_p(x, acc)))) else acc))

# True when some AIR instruction of f has an opcode in ops.
def xa_be_leaf_fn_has_op_p(f, ops):
    return xa_be_leaf_has_op_blks(xa_air_fn_blocks(f), 0, ops)

def xa_be_leaf_has_op_blks(bs, i, ops):
    if (i >= xa_air_v_nblks(bs)):
        return None
    elif al_truthy(xa_be_leaf_has_op_insts(xa_air_blk_insts(xa_air_v_blk_at(bs, i)), 0, ops)):
        return True
    else:
        return xa_be_leaf_has_op_blks(bs, al_wrap((i + 1)), ops)

def xa_be_leaf_has_op_insts(xs, i, ops):
    if (i >= xa_air_v_ninsts(xs)):
        return None
    elif al_truthy(xa_be_x64_leaf_in_p(str(xa_air_inst_op(xa_air_v_inst_at(xs, i))), ops)):
        return True
    else:
        return xa_be_leaf_has_op_insts(xs, al_wrap((i + 1)), ops)

# Foreign-memory admission for the MIR allowlist (Section 3.3): the clone performs `l.load*`/`l.store*`/`l.memcpy`
# only through `l.i64.to.ptr` under the `ffi` capability, and some C parameter carries an address-capable
# representation tag (`tagged-56-ptr`, `tagged-61-signed`, `tagged-60-unsigned`, `raw-u64-mod`). Otherwise every
# memory instruction in the clone MIR fails closed.
def xa_be_leaf_mem_ok_p(lfn, tags):
    return (
        (
            xa_be_leaf_addr_tag_p(tags)
            if al_truthy(xa_air_cap_allowed_p(xa_air_cap_bit("ffi"), xa_air_fn_caps(lfn)))
            else None
        )
        if al_truthy(xa_be_leaf_fn_has_op_p(lfn, ["l.i64.to.ptr"]))
        else None
    )

def xa_be_leaf_addr_tag_p(tags):
    if (tags is None):
        return None
    elif al_truthy(member(head(tags), ["tagged-56-ptr", "tagged-61-signed", "tagged-60-unsigned", "raw-u64-mod"])):
        return True
    else:
        return xa_be_leaf_addr_tag_p(tail(tags))

# Clone the compiled body and run the independent MIR checks (prefix classification for Tier 2, division
# reaching-definition / reaching-flag proof with each division matched by its identity tag to the validator's
# per-division witness record in wits, the tagged entry registers fixr seeding the low3-zero proof): the clone result
# with every division identity tag stripped for encoding, or nil.
def xa_be_x64_leaf_u_clone_checked(ir, flbl, c_sym, fixr, win64_p, cs_p, mem_p, spill_p, wits):
    r = (
        None
        if (ir is None)
        else xa_be_x64_leaf_clone_u(ir, flbl, c_sym, fixr, win64_p, cs_p, mem_p, spill_p)
    )
    if ((not (r is None)) and
        (al_num_eq(r[1], 1) or
            al_truthy(xa_be_leaf_prefix_ok_p(xa_air_list_to_vec(r[0]), "x86-64", xa_be_leaf_bail_lbl(c_sym)))) and
        al_truthy(xa_be_x64_leaf_div_ok_p(r[0], wits, fixr))):
        return [xa_be_leaf_strip_div_tags(r[0], None), r[1], r[2], r[3], r[4]]
    else:
        return None

# Unified x86-64 leaf of export d (target label flbl) for target td: `#(leaf-clone fast desc tier tags)` where fast
# is the complete `xa_lf_fast_<c-sym>` instruction list, or nil to keep the general trampoline. Register-only
# volatile allocation first; on a decline the framed callee-saved target with private RA spill slots, then the
# volatile target with spill slots; on Win64 then the same two with xmm4/xmm5 kept for XMM temporaries (Section 3.6).
# Win64 Tier 2 declines until the live RtlVirtualUnwind gate.
def xa_be_x64_leaf_u_try(d, flbl, idx, td):
    params = xa_ffi_exp_params(d)
    ret_ty = str(xa_ffi_exp_ret(d))
    c_sym = xa_ffi_exp_c_sym(d)
    win64_p = (xa_tgt_win64_abi_p(td) if (not (td is None)) else None)
    hit = (None if (idx is None) else idx.get(flbl))
    ok = (
        (
            al_equal(string_downcase(str(xa_air_fn_name(head(hit)))), string_downcase(str(xa_ffi_exp_alien_fn(d))))
            if al_truthy(xa_be_x64_leaf_u_sig_p(params, ret_ty, win64_p))
            else None
        )
        if pairp(hit)
        else None
    )
    u = (
        xa_be_leaf_unbox_air_wits_mod(
            head(hit),
            (xa_be_leaf_idx_fn_map(idx) if al_truthy(xa_be_leaf_fn_has_calls_p(head(hit))) else None),
            params,
            ret_ty
        )
        if al_truthy(ok)
        else None
    )
    if (u is None):
        return None
    else:
        lfn = nth(0, u)
        tags = nth(1, u)
        wits = nth(2, u)
        eps = xa_be_leaf_entry_params(params, tags)
        fixr = xa_be_x64_leaf_fix_regs_tags(
            eps,
            ([1, 2, 8, 9] if al_truthy(win64_p) else [7, 6, 2, 1, 8, 9]),
            0,
            None
        )
        mem_p = xa_be_leaf_mem_ok_p(lfn, tags)
        r0 = xa_be_x64_leaf_u_clone_checked(xa_be_x64_leaf_u_compile(lfn, flbl, c_sym, (xa_be_x64_leaf_ra_tgt_win64() if al_truthy(win64_p) else xa_be_x64_leaf_ra_tgt_sysv()), td), flbl, c_sym, fixr, win64_p, None, mem_p, None, wits)
        r1 = (
            xa_be_x64_leaf_u_clone_checked(xa_be_x64_leaf_u_compile(lfn, flbl, c_sym, xa_be_x64_leaf_ra_tgt_cs(win64_p), td), flbl, c_sym, fixr, win64_p, True, mem_p, True, wits)
            if (r0 is None)
            else r0
        )
        r2 = (
            xa_be_x64_leaf_u_clone_checked(xa_be_x64_leaf_u_compile(lfn, flbl, c_sym, (xa_be_x64_leaf_ra_tgt_win64() if al_truthy(win64_p) else xa_be_x64_leaf_ra_tgt_sysv()), td), flbl, c_sym, fixr, win64_p, None, mem_p, True, wits)
            if (r1 is None)
            else r1
        )
        r = r2
        if ((r is None) or (al_truthy(win64_p) and al_num_eq(r[1], 2))):
            return None
        else:
            return xa_be_x64_leaf_u_assemble(c_sym, params, r, td, tags)

# Build the descriptor and the `xa_lf_fast_<c-sym>` body from a checked clone result r, then run the final-stream
# structural check; `#(leaf-clone fast desc tier tags)` or nil.
def xa_be_x64_leaf_u_assemble(c_sym, params, r, td, tags):
    win64_p = (xa_tgt_win64_abi_p(td) if (not (td is None)) else None)
    abi = ("win64" if al_truthy(win64_p) else "sysv")
    tier = r[1]
    raw_p = al_bool(al_num_eq(tier, 2))
    eps = xa_be_leaf_entry_params(params, tags)
    args = xa_be_x64_leaf_arg_regs(params, win64_p, 0, 0, 0, None)
    desc = xa_be_x64_leaf_mk_desc(abi, r[2], raw_p, args, r[3])
    delta = al_wrap((r[4] - al_wrap((8 * al_wrap((xa_list_len(r[2]) + xa_list_len(xa_be_leaf_desc_saves(desc))))))))
    pack = (reverse(xa_be_x64_leaf_tag_args_td(eps, 0, 0, 0, win64_p, None)) if al_truthy(raw_p) else None)
    fast = xa_be_x64_leaf_fast_body(c_sym, xa_be_x64_leaf_remap_spills(r[0], delta, None), desc, tier, pack)
    if (al_truthy(xa_be_leaf_desc_ok_p(desc, tier)) and
        al_truthy(xa_be_x64_leaf_final_ok_p(fast, desc, tier, c_sym))):
        return [sym("leaf-clone"), fast, desc, tier, tags]
    else:
        return None

# Final-stream structural check of `xa_lf_fast_<c-sym>` (Section 3.6): the exact prologue for a framed body, every
# `ret` and the bailout `jmp xa_lf_slow_<c-sym>` IMMEDIATELY preceded by the exact epilogue (zero instructions in
# between), the bailout label defined exactly once iff Tier 2 and named only by in-clone branches, no stack probe
# (op 182), no branch to an undefined label, and nothing but the frame code touching rsp/rbp (the allowlist already
# excluded both from the clone body).
def xa_be_x64_leaf_final_ok_p(fast, d, tier, c_sym):
    code = xa_air_list_to_vec(fast)
    lbls = xa_be_leaf_mir_labels(code, 0, 0, {})
    bail = xa_be_leaf_bail_lbl(c_sym)
    slow = xa_be_leaf_slow_lbl(c_sym)
    pro = (xa_be_x64_leaf_prologue(d) if al_truthy(xa_be_leaf_desc_framed_p(d)) else None)
    epi_n = al_wrap((xa_list_len(xa_be_leaf_desc_cs(d)) + (2 if (xa_be_leaf_desc_n(d) > 0) else 1)))
    return (
        (
            (
                (
                    xa_be_x64_leaf_final_scan(code, 0, lbls, d, epi_n, bail, slow)
                    if al_truthy((al_bool((bail in lbls)) if al_num_eq(tier, 2) else al_bool((not (bail in lbls)))))
                    else None
                )
                if al_truthy(xa_be_leaf_prefix_eq_p(code, 1, pro))
                else None
            )
            if al_truthy(xa_be_leaf_mir_cap_ok_p(fast, 0))
            else None
        )
        if al_equal(code[0], [0, xa_be_leaf_fast_lbl(c_sym)])
        else None
    )

# Section 6.3 per-export MIR cap (Sol R1 C4): the complete `xa_lf_fast_<c-sym>` body AFTER frame expansion (prologue,
# Tier-2 raw saves and packing, clone, epilogues, bailout stub) holds at most 2048 MIR instructions, labels excluded
# (alignment padding counts). Separate from the 2048-byte RA spill bound.
def xa_be_leaf_mir_max():
    return 2048

def xa_be_leaf_mir_cap_ok_p(fast, n):
    if (n > xa_be_leaf_mir_max()):
        return None
    elif (fast is None):
        return True
    elif (pairp(head(fast)) and (al_equal(head(head(fast)), 0) or al_eq(head(head(fast)), sym("lbl")))):
        return xa_be_leaf_mir_cap_ok_p(tail(fast), n)
    else:
        return xa_be_leaf_mir_cap_ok_p(tail(fast), al_wrap((n + 1)))

# True when the instructions of code from index i begin with the list xs.
def xa_be_leaf_prefix_eq_p(code, i, xs):
    if (xs is None):
        return True
    elif (i >= al_len(code)):
        return None
    elif al_equal(al_vec_ref(code, i), head(xs)):
        return xa_be_leaf_prefix_eq_p(code, al_wrap((i + 1)), tail(xs))
    else:
        return None

# Walk the fast body: branches resolve to defined labels (or the slow symbol from the stub), no op 182, and each
# `ret` / `jmp slow` of a framed body sits right after the exact epilogue of length epi-n.
def xa_be_x64_leaf_final_scan(code, i, lbls, d, epi_n, bail, slow):
    if (i >= al_len(code)):
        return True
    else:
        ins = al_vec_ref(code, i)
        op = head(ins)
        l = xa_be_leaf_mir_br_lbl(ins, "x86-64")
        return (
            (
                (
                    xa_be_x64_leaf_final_scan(code, al_wrap((i + 1)), lbls, d, epi_n, bail, slow)
                    if al_truthy((
                        (
                            (
                                xa_be_x64_leaf_epi_indep_p(code, al_wrap((i - 1)), xa_be_x64_leaf_code_pushes(code, 3, None), xa_be_x64_leaf_code_alloc(code))
                                if al_truthy(xa_be_leaf_prefix_eq_p(code, al_wrap((i - epi_n)), xa_be_x64_leaf_epilogue(d, ins)))
                                else None
                            )
                            if (i >= epi_n)
                            else None
                        )
                        if (al_truthy(xa_be_leaf_desc_framed_p(d)) and
                            (al_equal(op, 21) or (al_equal(op, 7) and al_equal(l, slow))))
                        else al_bool((not (al_equal(op, 7) and al_equal(l, slow))))
                    ))
                    else None
                )
                if ((l is None) or (l in lbls) or (al_equal(l, slow) and al_equal(op, 7)))
                else None
            )
            if (not al_equal(op, 182))
            else None
        )

# Assemble the three-symbol x86-64 leaf of export c-sym (Section 3.6): `c-sym` (frameless guard: the RIP-relative
# `rt_lib_init_state` load first, then each per-tag entry check ending in its own flag-setting op and `jne
# xa_lf_slow_<c-sym>`, so an argument that fails its entry check leaves after that check alone (the Section 6.3
# forced-slow no-regression rule), then `init_state ^ 1`, `rt_lib_err_active`, and the `rt_lib_init_errbuf` byte OR-ed
# into r11 with the final `jne`; the checks use r11/r10/rax/r9 (r9 only on SysV) and never touch an argument register;
# Tier 1 then packs the arguments), `xa_lf_fast_<c-sym>` (the clone record's fast body), and `xa_lf_slow_<c-sym>` (the
# general trampoline), contiguous and in that order.
def xa_be_x64_leaf_emit_tramp3(c_sym, alien_fn, params, ret_ty, on_err, cl, td, tags):
    eps = xa_be_leaf_entry_params(params, tags)
    win64_p = (xa_tgt_win64_abi_p(td) if (not (td is None)) else None)
    tc_r15_p = (xa_tgt_tc_r15_p(td) if (not (td is None)) else None)
    l_slow = xa_be_leaf_slow_lbl(c_sym)
    raw_p = xa_be_leaf_desc_raw_p(cl[2])
    slow0 = (
        xa_be_x64_emit_export_c_tramp_win64_err(c_sym, alien_fn, params, ret_ty, on_err)
        if al_truthy(win64_p)
        else xa_be_x64_emit_export_c_tramp_sysv_v2_err(c_sym, alien_fn, params, ret_ty, tc_r15_p, on_err)
    )
    g0 = (lambda __th_1: cons([16, 11, "rt_lib_init_state"], __th_1))([[0, c_sym]])
    ga = xa_append_fast(
        xa_be_x64_leaf_g_early(xa_be_x64_leaf_chk_args_td(eps, win64_p, None), l_slow, None),
        g0
    )
    g1 = (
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
                                                    (lambda __th_7: cons([5, "ne", l_slow], __th_7))(cons([25, 11, 10], __th_6))
                                            )(cons([31, 10, 255], __th_5))
                                    )(cons([16, 10, "rt_lib_init_errbuf"], __th_4))
                            )(cons([25, 11, 0], __th_3))
                    )(cons([16, 0, "rt_lib_err_active"], __th_2))
            )(cons([33, 11, 1], __th_1))
    )(ga)
    g2 = (g1 if al_truthy(raw_p) else xa_be_x64_leaf_tag_args_td(eps, 0, 0, 0, win64_p, g1))
    if al_equal(head(slow0), [0, c_sym]):
        return xa_rev_prepend(g2, xa_append_fast(cl[1], cons([51], cons([0, l_slow], tail(slow0)))))
    else:
        raise RuntimeError(("xa-be-x64-leaf-emit-tramp3: general trampoline must start at its C symbol: " + c_sym))

# The reversed entry-check stream rcode with every check's final `or r11, rax` / `or r11, r9` (each check's result is
# zero iff its argument passes, and the op before it sets ZF from that result: `shr`, or the `xor` of the 61-bit
# round trip) replaced by `jne slow`, in the same reversed order.
def xa_be_x64_leaf_g_early(rcode, slow, acc):
    if (rcode is None):
        return reverse(acc)
    elif (al_equal(head(rcode), [25, 11, 0]) or al_equal(head(rcode), [25, 11, 9])):
        return xa_be_x64_leaf_g_early(tail(rcode), slow, cons([5, "ne", slow], acc))
    else:
        return xa_be_x64_leaf_g_early(tail(rcode), slow, cons(head(rcode), acc))

# True when fn names a framed leaf fast body (`xa_lf_fast_*`).
def xa_obj_x64_leaf_fast_p(fn):
    return ((string_eq_at(fn, 0, "xa_lf_fast_") if (al_len(fn) > 11) else None) if stringp(fn) else None)

# True when the reversed unwind op list holds an 8-byte alloc (a `push imm`, op 20, in the prologue).
def xa_obj_x64_unw_has_alloc_p(ops):
    if (ops is None):
        return None
    elif al_eq(head(head(ops)), sym("alloc")):
        return True
    else:
        return xa_obj_x64_unw_has_alloc_p(tail(ops))

# Close an rbp frame at its first non-push instruction ins (ending at prolog offset rel): for an `xa_lf_fast_*`
# leaf whose prologue holds no `push imm` and whose first non-push is `sub rsp, N` (N > 0), the record is exactly
# `PUSH_NONVOL rbp`, `PUSH_NONVOL <cs_1..k>`, `ALLOC N` with the prolog ending after `sub rsp, N`, a fixed
# RSP-relative frame (FrameRegister = 0) and NO `SET_FPREG` (rsp never moves between prolog and epilogue); every other
# frame (and a leaf with N = 0) keeps `xa-obj-x64-unw-fp-close`. Returns `(prolog-end . reversed-ops)`.
def xa_obj_x64_leaf_unw_close(fn, ins, ops, pro, rel, nk):
    if (al_truthy(xa_obj_x64_leaf_fast_p(fn)) and
        al_equal(head(ins), 12) and
        al_equal(nth(1, ins), 4) and
        numberp(nth(2, ins)) and
        (nth(2, ins) > 0) and
        al_num_eq((nth(2, ins) & 7), 0) and
        (not al_truthy(xa_obj_x64_unw_has_alloc_p(ops)))):
        return cons(rel, cons([sym("alloc"), rel, nth(2, ins)], ops))
    else:
        return cons(pro, xa_obj_x64_unw_fp_close(fn, ops, pro, nk))

# Pushes `(r ...)` of a framed fast body read back from its code (after `push rbp; mov rbp, rsp`, from index i).
def xa_be_x64_leaf_code_pushes(code, i, acc):
    if ((i < al_len(code)) and al_equal(head(al_vec_ref(code, i)), 18)):
        return xa_be_x64_leaf_code_pushes(code, al_wrap((i + 1)), cons(nth(1, al_vec_ref(code, i)), acc))
    else:
        return acc

# The `sub rsp, N` allocation of a framed fast body read back from its code (0 when absent).
def xa_be_x64_leaf_code_alloc(code):
    return xa_be_x64_leaf_code_alloc_at(code, al_wrap((3 + xa_list_len(xa_be_x64_leaf_code_pushes(code, 3, None)))))

def xa_be_x64_leaf_code_alloc_at(code, i):
    ins = (al_vec_ref(code, i) if (i < al_len(code)) else None)
    if (pairp(ins) and al_equal(head(ins), 12) and al_equal(nth(1, ins), 4)):
        return nth(2, ins)
    else:
        return 0

# Independent epilogue check ending at index p (the instruction right before `ret` / `jmp slow`): `pop rbp`, then the
# pops of rpushes (the pushes in reverse push order, last pushed first, as read from the prologue), then
# `add rsp, alloc` when the prologue allocated.
def xa_be_x64_leaf_epi_indep_p(code, p, rpushes, alloc):
    return (
        (
            xa_be_x64_leaf_epi_pops_p(code, al_wrap((p - 1)), reverse(rpushes), alloc)
            if al_equal(al_vec_ref(code, p), [19, 5])
            else None
        )
        if (p >= 0)
        else None
    )

def xa_be_x64_leaf_epi_pops_p(code, p, pushes, alloc):
    if (pushes is None):
        return (
            al_bool(al_num_eq(alloc, 0)) or
            (al_bool((p >= 0)) and al_equal(al_vec_ref(code, p), [11, 4, alloc]))
        )
    elif ((p >= 0) and al_equal(al_vec_ref(code, p), [19, head(pushes)])):
        return xa_be_x64_leaf_epi_pops_p(code, al_wrap((p - 1)), tail(pushes), alloc)
    else:
        return None

