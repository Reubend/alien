# [Alien pure view (python) | 119 fns, 0 structs | 0 effectful]
# effects: pmap=1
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Name of one parameter spec (a symbol, or `(name type ...)`), or nil for `&`-markers and destructuring patterns.
def xa_dwl_param_name(p):
    if symbolp(p):
        n = symbol_to_string(p)
        if (al_num_eq(al_len(n), 0) or al_num_eq(al_at(n, 0), 38)):
            return None
        else:
            return n
    elif (pairp(p) and symbolp(head(p))):
        return xa_dwl_param_name(head(p))
    else:
        return None

# True when a type-table parameter type is an FP/SIMD type (passed in xmm/v0..v7 rather than GPRs; aliases are
# already resolved there; a refinement keeps the base type at its head).
def xa_dwl_f64_type_p(ty):
    if stringp(ty):
        return (
            al_equal(ty, "f64") or
            (
                al_equal(ty, "f32") or
                (
                    al_equal(ty, "f64x2") or
                    (
                        al_equal(ty, "f32x4") or
                        (
                            al_equal(ty, "i64x2") or
                            (al_equal(ty, "i32x4") or (al_equal(ty, "i16x8") or al_equal(ty, "i8x16")))
                        )
                    )
                )
            )
        )
    elif symbolp(ty):
        return xa_dwl_f64_type_p(symbol_to_string(ty))
    elif pairp(ty):
        return xa_dwl_f64_type_p(head(ty))
    else:
        return None

# True when function `name` has an `f64` parameter according to the type table `ftypes` (name -> `(ptypes . rtype)`).
def xa_dwl_f64_fn_p(name, ftypes):
    hit = (None if (ftypes is None) else xa_sb_get(name, ftypes))
    return ((xa_dwl_any_f64_p(head(tail(hit))) if pairp(tail(hit)) else None) if pairp(hit) else None)

# True when a parameter type list holds an `f64`.
def xa_dwl_any_f64_p(tys):
    if (not pairp(tys)):
        return None
    elif al_truthy(xa_dwl_f64_type_p(head(tys))):
        return True
    else:
        return xa_dwl_any_f64_p(tail(tys))

# Parameter names of the function table entry `rec`, or nil (none, or not describable).
def xa_dwl_params(rec):
    if (pairp(rec) and pairp(tail(rec)) and pairp(tail(tail(rec)))):
        return xa_dwl_params_loop(nth(2, rec), None)
    else:
        return None

# Collect the names of the parameter specs `ps`; nil as soon as one cannot be described.
def xa_dwl_params_loop(ps, acc):
    if (ps is None):
        return reverse(acc)
    elif (not pairp(ps)):
        return None
    else:
        n = xa_dwl_param_name(head(ps))
        if (n is None):
            return None
        else:
            return xa_dwl_params_loop(tail(ps), cons(n, acc))

# Bitmask of bits `0..min(n,30)-1` for loop-invariant parameter tracking.
def xa_dwl_inv_all_mask(n):
    c = (n if (n < 30) else 30)
    if (c <= 0):
        return 0
    else:
        return al_wrap((al_wrap((1 << (c & 63))) - 1))

# Index of parameter name `nm` in `pnames` starting at `k`, or -1 when absent.
def xa_dwl_param_idx(nm, pnames, k):
    if (pnames is None):
        return -1
    elif al_equal(nm, head(pnames)):
        return k
    else:
        return xa_dwl_param_idx(nm, tail(pnames), al_wrap((k + 1)))

# Add one bound parameter/variable name from pattern `pat` into shadow map `sh`.
def xa_dwl_sh_add_pat(pat, sh):
    if symbolp(pat):
        return map_put(sh, symbol_to_string(pat), True)
    elif (pairp(pat) and symbolp(head(pat))):
        return map_put(sh, symbol_to_string(head(pat)), True)
    else:
        return sh

# Add every bound name in parameter/variable list `ps` into shadow map `sh`.
def xa_dwl_sh_add_list(ps, sh):
    if (not pairp(ps)):
        return sh
    else:
        return xa_dwl_sh_add_list(tail(ps), xa_dwl_sh_add_pat(head(ps), sh))

# Push each expression in `es` paired with shadow map `sh` onto worklist `wl`.
def xa_dwl_inv_push_exprs(es, sh, wl):
    if (not pairp(es)):
        return wl
    else:
        return xa_dwl_inv_push_exprs(tail(es), sh, cons(cons(head(es), sh), wl))

# Push `let` binding init expressions under outer `sh` and collect bound names into `sh1`: `(wl . sh1)`.
def xa_dwl_inv_push_let(bnds, sh, wl, sh1):
    if (not pairp(bnds)):
        return cons(wl, sh1)
    else:
        b = head(bnds)
        if pairp(b):
            return xa_dwl_inv_push_let(tail(bnds), sh, xa_dwl_inv_push_exprs(tail(b), sh, wl), xa_dwl_sh_add_pat(head(b), sh1))
        else:
            return xa_dwl_inv_push_let(tail(bnds), sh, wl, xa_dwl_sh_add_pat(b, sh1))

# Push `let*` binding init expressions sequentially under cumulative `sh`: `(wl . sh1)`.
def xa_dwl_inv_push_letstar(bnds, sh, wl):
    if (not pairp(bnds)):
        return cons(wl, sh)
    else:
        b = head(bnds)
        if pairp(b):
            return xa_dwl_inv_push_letstar(tail(bnds), xa_dwl_sh_add_pat(head(b), sh), xa_dwl_inv_push_exprs(tail(b), sh, wl))
        else:
            return xa_dwl_inv_push_letstar(tail(bnds), xa_dwl_sh_add_pat(b, sh), wl)

# Push `case` clause bodies (skipping datum tags) under `sh` onto `wl`.
def xa_dwl_inv_push_case(cls, sh, wl):
    if (not pairp(cls)):
        return wl
    else:
        c = head(cls)
        return xa_dwl_inv_push_case(tail(cls), sh, (xa_dwl_inv_push_exprs(tail(c), sh, wl) if pairp(c) else wl))

# Push `cond` clause expressions under `sh` onto `wl`.
def xa_dwl_inv_push_cond(cls, sh, wl):
    if (not pairp(cls)):
        return wl
    else:
        c = head(cls)
        return xa_dwl_inv_push_cond(tail(cls), sh, (xa_dwl_inv_push_exprs(c, sh, wl) if pairp(c) else wl))

# Clear bit `k` in `inv` for every self-call argument that is not the unshadowed parameter `p_k` (0 on arity mismatch).
def xa_dwl_inv_check_call(args, pnames, k, sh, inv):
    if ((args is None) and (pnames is None)):
        return inv
    elif ((not pairp(args)) or (not pairp(pnames))):
        return 0
    else:
        a = head(args)
        pn = head(pnames)
        same = (symbolp(a) and (al_equal(symbol_to_string(a), pn) and al_bool((not (pn in sh)))))
        inv1 = (inv if (al_truthy(same) or (k >= 30)) else (inv & (xa_dwl_bit(k) ^ 1073741823)))
        return xa_dwl_inv_check_call(tail(args), tail(pnames), al_wrap((k + 1)), sh, inv1)

# Iterative tail-recursive AST walk computing `(inv-mask . mut-mask)` for function `fname` with `pnames`.
# A parameter stays in `inv-mask` only if never `setq`'d and passed unchanged in every self-call; fails closed.
def xa_dwl_inv_walk(wl, fname, pnames, inv, mut):
    if (wl is None):
        return cons(inv, mut)
    else:
        item = head(wl)
        expr = head(item)
        sh = tail(item)
        rest = tail(wl)
        if (not pairp(expr)):
            return xa_dwl_inv_walk(rest, fname, pnames, inv, mut)
        elif symbolp(head(expr)):
            hn = string_downcase(symbol_to_string(head(expr)))
            args = tail(expr)
            if al_equal(hn, "quote"):
                return xa_dwl_inv_walk(rest, fname, pnames, inv, mut)
            elif (al_equal(hn, "setq") or al_equal(hn, "__xa_setq")):
                vs = (symbol_to_string(head(args)) if (pairp(args) and symbolp(head(args))) else None)
                idx = (xa_dwl_param_idx(vs, pnames, 0) if ((not (vs is None)) and (not (vs in sh))) else -1)
                bit = (xa_dwl_bit(idx) if ((idx >= 0) and (idx < 30)) else 0)
                inv1 = (inv & (bit ^ 1073741823))
                mut1 = (mut | bit)
                wl1 = (xa_dwl_inv_push_exprs(tail(args), sh, rest) if pairp(args) else rest)
                return xa_dwl_inv_walk(wl1, fname, pnames, inv1, mut1)
            elif (al_equal(hn, "let") or al_equal(hn, "par-let")):
                if pairp(args):
                    lr = xa_dwl_inv_push_let(head(args), sh, rest, sh)
                    wl1 = xa_dwl_inv_push_exprs(tail(args), tail(lr), head(lr))
                    return xa_dwl_inv_walk(wl1, fname, pnames, inv, mut)
                else:
                    return xa_dwl_inv_walk(rest, fname, pnames, inv, mut)
            elif al_equal(hn, "let*"):
                if pairp(args):
                    lr = xa_dwl_inv_push_letstar(head(args), sh, rest)
                    wl1 = xa_dwl_inv_push_exprs(tail(args), tail(lr), head(lr))
                    return xa_dwl_inv_walk(wl1, fname, pnames, inv, mut)
                else:
                    return xa_dwl_inv_walk(rest, fname, pnames, inv, mut)
            elif (al_equal(hn, "lambda") or al_equal(hn, "fn")):
                if pairp(args):
                    wl1 = xa_dwl_inv_push_exprs(tail(args), xa_dwl_sh_add_list(head(args), sh), rest)
                    return xa_dwl_inv_walk(wl1, fname, pnames, inv, mut)
                else:
                    return xa_dwl_inv_walk(rest, fname, pnames, inv, mut)
            elif (al_equal(hn, "mv-let") or al_equal(hn, "bind") or al_equal(hn, "multiple-value-bind")):
                if (pairp(args) and pairp(tail(args))):
                    wl1 = cons(cons(head(tail(args)), sh), rest)
                    wl2 = xa_dwl_inv_push_exprs(tail(tail(args)), xa_dwl_sh_add_list(head(args), sh), wl1)
                    return xa_dwl_inv_walk(wl2, fname, pnames, inv, mut)
                else:
                    return xa_dwl_inv_walk(rest, fname, pnames, inv, mut)
            elif al_equal(hn, "case"):
                if pairp(args):
                    return xa_dwl_inv_walk(xa_dwl_inv_push_case(tail(args), sh, cons(cons(head(args), sh), rest)), fname, pnames, inv, mut)
                else:
                    return xa_dwl_inv_walk(rest, fname, pnames, inv, mut)
            elif al_equal(hn, "cond"):
                return xa_dwl_inv_walk(xa_dwl_inv_push_cond(args, sh, rest), fname, pnames, inv, mut)
            elif (al_equal(hn, "funcall") or al_equal(hn, "apply")):
                inv1 = (
                    0
                    if (pairp(args) and
                        symbolp(head(args)) and
                        al_equal(string_downcase(symbol_to_string(head(args))), fname) and
                        (not (symbol_to_string(head(args)) in sh)))
                    else inv
                )
                return xa_dwl_inv_walk(xa_dwl_inv_push_exprs(args, sh, rest), fname, pnames, inv1, mut)
            else:
                inv1 = (
                    xa_dwl_inv_check_call(args, pnames, 0, sh, inv)
                    if (al_equal(hn, fname) and (not (symbol_to_string(head(expr)) in sh)))
                    else inv
                )
                return xa_dwl_inv_walk(xa_dwl_inv_push_exprs(args, sh, rest), fname, pnames, inv1, mut)
        else:
            return xa_dwl_inv_walk(xa_dwl_inv_push_exprs(tail(expr), sh, cons(cons(head(expr), sh), rest)), fname, pnames, inv, mut)

# Compute `(inv-mask . mut-mask)` for function `fname` from its `funs` record `rec` and `pnames`; fails closed `(0 . 0)`.
def xa_dwl_fn_inv(fname, rec, pnames):
    if (stringp(fname) and
        pairp(rec) and
        pairp(tail(rec)) and
        pairp(tail(tail(rec))) and
        pairp(tail(tail(tail(rec)))) and
        (not (nth(3, rec) is None))):
        return xa_dwl_inv_walk([cons(nth(3, rec), {})], string_downcase(fname), pnames, xa_dwl_inv_all_mask(al_len(pnames)), 0)
    else:
        return cons(0, 0)

# Mask of the x86-64 registers a call may change: rax, rcx, rdx, rsi, rdi and r8-r11 (rbx, r14 and r15 are
# preserved, r12, r13, rbp and rsp pinned).
def xa_dwl_call_mask():
    return 4039

# Mask of the AArch64 registers a call may change: x0..x18, x26, x27 and x30 (x19..x25, x28 and x29 survive calls).
def xa_dwl_call_mask_a64():
    return 1275592703

# Bit of hardware register `r`.
def xa_dwl_bit(r):
    return al_wrap((1 << (r & 63)))

# Bit of AArch64 GPR `r` (0 for xzr/sp = 31).
def xa_dwl_a64_bit(r):
    if ((r < 0) or (r >= 31)):
        return 0
    else:
        return al_wrap((1 << (r & 63)))

# Write-mask effect for a single AArch64 destination GPR `r` (xzr/sp writes no tracked register).
def xa_dwl_a64_w1(r):
    return [1, xa_dwl_a64_bit(r)]

# ModRM reg field extended by REX.R.
def xa_dwl_reg(m, rex):
    return (((m >> 3) & 7) | (0 if al_num_eq((rex & 4), 0) else 8))

# ModRM rm field extended by REX.B.
def xa_dwl_rm(m, rex):
    return ((m & 7) | (0 if al_num_eq((rex & 1), 0) else 8))

# Register in the low three opcode bits, extended by REX.B.
def xa_dwl_opreg(op, rex):
    return ((op & 7) | (0 if al_num_eq((rex & 1), 0) else 8))

# Write effect on the rm operand: its register when the operand is a register (mod 3), nothing for memory.
def xa_dwl_rm_write(m, rex):
    return [1, (xa_dwl_bit(xa_dwl_rm(m, rex)) if al_num_eq((m >> 6), 3) else 0)]

# Effect of the instruction `[i, end)` of `s` (decoded length known).
def xa_dwl_effect(s, i, end):
    return xa_dwl_eff_pfx(s, i, end)

# Skip legacy prefixes, then a REX byte, and classify the opcode.
def xa_dwl_eff_pfx(s, i, end):
    if (i >= end):
        return [4]
    else:
        b = al_at(s, i)
        if al_truthy(xa_dwc_legacy_pfx_p(b)):
            return xa_dwl_eff_pfx(s, al_wrap((i + 1)), end)
        elif ((b >= 64) and (b <= 79)):
            return xa_dwl_eff_op(s, al_wrap((i + 1)), end, b)
        else:
            return xa_dwl_eff_op(s, i, end, 0)

# ALU block `00`-`3F`: rows 0-6 write their destination, `cmp` (row 7) writes nothing.
def xa_dwl_eff_alu(op, m, rex):
    lo = (op & 7)
    if (lo >= 6):
        return [4]
    elif al_num_eq((op & 56), 56):
        return [1, 0]
    elif (lo < 2):
        return xa_dwl_rm_write(m, rex)
    elif (lo < 4):
        return [1, xa_dwl_bit(xa_dwl_reg(m, rex))]
    else:
        return [1, 1]

# Groups `F6`/`F7` (test, not, neg, mul/imul/div/idiv) and `FE`/`FF` (inc, dec, call, jmp, push) by ModRM reg `g`.
def xa_dwl_eff_grp(op, g, m, rex):
    if (op < 254):
        if (g < 2):
            return [1, 0]
        elif (g < 4):
            return xa_dwl_rm_write(m, rex)
        else:
            return [1, 5]
    elif (g < 2):
        return xa_dwl_rm_write(m, rex)
    elif (g < 4):
        return [3]
    elif (g < 6):
        return [0]
    elif al_num_eq(g, 6):
        return [1, 0]
    else:
        return [4]

# One-byte opcodes `40`-`FF`.
def xa_dwl_eff_1b(op, m, rex):
    w = al_bool((not al_num_eq((rex & 8), 0)))
    mod3 = al_bool(al_num_eq((m >> 6), 3))
    reg = xa_dwl_reg(m, rex)
    if ((op >= 80) and (op <= 87)):
        return [1, 0]
    elif ((op >= 88) and (op <= 95)):
        return [1, xa_dwl_bit(xa_dwl_opreg(op, rex))]
    elif (al_num_eq(op, 104) or
        al_num_eq(op, 106) or
        al_num_eq(op, 132) or
        al_num_eq(op, 133) or
        al_num_eq(op, 168) or
        al_num_eq(op, 169)):
        return [1, 0]
    elif (al_num_eq(op, 105) or al_num_eq(op, 107) or al_num_eq(op, 138) or al_num_eq(op, 141)):
        return [1, xa_dwl_bit(reg)]
    elif ((op >= 112) and (op <= 127)):
        return [1, 0]
    elif ((op >= 128) and (op <= 131)):
        if al_num_eq(((m >> 3) & 7), 7):
            return [1, 0]
        else:
            return xa_dwl_rm_write(m, rex)
    elif (al_num_eq(op, 134) or al_num_eq(op, 135)):
        return [1, (xa_dwl_bit(reg) | (xa_dwl_bit(xa_dwl_rm(m, rex)) if al_truthy(mod3) else 0))]
    elif al_num_eq(op, 136):
        return xa_dwl_rm_write(m, rex)
    elif al_num_eq(op, 137):
        if (al_truthy(mod3) and al_truthy(w)):
            return [2, xa_dwl_rm(m, rex), reg]
        else:
            return xa_dwl_rm_write(m, rex)
    elif al_num_eq(op, 139):
        if (al_truthy(mod3) and al_truthy(w)):
            return [2, reg, xa_dwl_rm(m, rex)]
        else:
            return [1, xa_dwl_bit(reg)]
    elif ((op >= 144) and (op <= 151)):
        r = xa_dwl_opreg(op, rex)
        if al_num_eq(r, 0):
            return [1, 0]
        else:
            return [1, (1 | xa_dwl_bit(r))]
    elif al_num_eq(op, 152):
        return [1, 1]
    elif al_num_eq(op, 153):
        return [1, 4]
    elif ((op >= 176) and (op <= 191)):
        return [1, xa_dwl_bit(xa_dwl_opreg(op, rex))]
    elif (al_num_eq(op, 192) or
        al_num_eq(op, 193) or
        ((op >= 208) and (op <= 211)) or
        al_num_eq(op, 198) or
        al_num_eq(op, 199)):
        return xa_dwl_rm_write(m, rex)
    elif (al_num_eq(op, 194) or
        al_num_eq(op, 195) or
        al_num_eq(op, 204) or
        al_num_eq(op, 205) or
        al_num_eq(op, 233) or
        al_num_eq(op, 235)):
        return [0]
    elif al_num_eq(op, 201):
        return [1, 48]
    elif al_num_eq(op, 232):
        return [3]
    elif (al_num_eq(op, 246) or al_num_eq(op, 247) or al_num_eq(op, 254) or al_num_eq(op, 255)):
        return xa_dwl_eff_grp(op, ((m >> 3) & 7), m, rex)
    else:
        return [4]

# Opcode at `i` (after prefixes and REX `rex`).
def xa_dwl_eff_op(s, i, end, rex):
    if (i >= end):
        return [4]
    else:
        op = al_at(s, i)
        m = (al_at(s, al_wrap((i + 1))) if (al_wrap((i + 1)) < end) else 0)
        if al_num_eq(op, 15):
            return xa_dwl_eff_0f(s, al_wrap((i + 1)), end, rex)
        elif (op < 64):
            return xa_dwl_eff_alu(op, m, rex)
        else:
            return xa_dwl_eff_1b(op, m, rex)

# Two-byte opcodes `0F xx`: the general-register forms used by the code generator and the SSE forms whose only
# destination is a vector register (or memory or flags).
def xa_dwl_eff_0f(s, i, end, rex):
    if (i >= end):
        return [4]
    else:
        op = al_at(s, i)
        m = (al_at(s, al_wrap((i + 1))) if (al_wrap((i + 1)) < end) else 0)
        reg = xa_dwl_reg(m, rex)
        if al_num_eq(op, 5):
            return [1, 2051]
        elif al_num_eq(op, 11):
            return [0]
        elif (al_num_eq(op, 31) or al_num_eq(op, 163) or ((op >= 128) and (op <= 143))):
            return [1, 0]
        elif al_num_eq(op, 49):
            return [1, 5]
        elif al_num_eq(op, 162):
            return [1, 15]
        elif (((op >= 64) and (op <= 79)) or
            al_num_eq(op, 175) or
            al_num_eq(op, 182) or
            al_num_eq(op, 183) or
            al_num_eq(op, 190) or
            al_num_eq(op, 191) or
            al_num_eq(op, 188) or
            al_num_eq(op, 189) or
            al_num_eq(op, 184) or
            al_num_eq(op, 44) or
            al_num_eq(op, 45) or
            al_num_eq(op, 80) or
            al_num_eq(op, 197) or
            al_num_eq(op, 215)):
            return [1, xa_dwl_bit(reg)]
        elif (((op >= 144) and (op <= 159)) or
            al_num_eq(op, 171) or
            al_num_eq(op, 179) or
            al_num_eq(op, 187) or
            al_num_eq(op, 164) or
            al_num_eq(op, 165) or
            al_num_eq(op, 172) or
            al_num_eq(op, 173) or
            al_num_eq(op, 126)):
            return xa_dwl_rm_write(m, rex)
        elif al_num_eq(op, 186):
            if al_num_eq(((m >> 3) & 7), 4):
                return [1, 0]
            else:
                return xa_dwl_rm_write(m, rex)
        elif ((op >= 200) and (op <= 207)):
            return [1, xa_dwl_bit(xa_dwl_opreg(op, rex))]
        elif (al_num_eq(op, 16) or
            al_num_eq(op, 17) or
            al_num_eq(op, 40) or
            al_num_eq(op, 41) or
            al_num_eq(op, 46) or
            al_num_eq(op, 47) or
            ((op >= 81) and (op <= 95)) or
            al_num_eq(op, 110) or
            al_num_eq(op, 194) or
            al_num_eq(op, 198) or
            al_num_eq(op, 214) or
            al_num_eq(op, 127) or
            al_num_eq(op, 111)):
            return [1, 0]
        else:
            return [4]

# AArch64 branch, exception and system register effects.
def xa_dwl_eff_a64_br(w):
    if al_num_eq((w & 4227858432), 335544320):
        return [0]
    elif al_num_eq((w & 4227858432), 2483027968):
        return [3]
    elif (al_num_eq((w & 4278190096), 1409286144) or
        al_num_eq((w & 2113929216), 872415232) or
        al_num_eq((w & 2113929216), 905969664)):
        return [1, 0]
    elif al_num_eq((w & 4294966303), 3592355840):
        return [0]
    elif al_num_eq((w & 4294966303), 3594452992):
        return [3]
    elif al_num_eq((w & 4294966303), 3596550144):
        return [0]
    elif (al_num_eq((w & 4292870175), 3558866944) or al_num_eq((w >> 16), 0)):
        return [0]
    elif ((al_num_eq((w & 4294967071), 3573751839) and (w <= 3573751999)) or
        al_num_eq((w & 4294967103), 3573752863) or
        al_num_eq(w, 3573752479) or
        al_num_eq((w & 4294963231), 3573755935)):
        return [1, 0]
    elif al_num_eq((w & 4293918720), 3576692736):
        return xa_dwl_a64_w1((w & 31))
    else:
        return [4]

# AArch64 data-processing immediate register effects.
def xa_dwl_eff_a64_imm(w):
    rd = (w & 31)
    rn = ((w >> 5) & 31)
    if (al_num_eq((w & 4294966272), 2432696320) and (rd < 31) and (rn < 31)):
        return [2, rd, rn]
    elif (al_num_eq((w & 520093696), 268435456) or
        al_num_eq((w & 520093696), 285212672) or
        al_num_eq((w & 528482304), 301989888) or
        al_num_eq((w & 528482304), 310378496) or
        al_num_eq((w & 528482304), 318767104) or
        al_num_eq((w & 528482304), 327155712)):
        return xa_dwl_a64_w1(rd)
    else:
        return [4]

# AArch64 data-processing register effects (GPR instructions).
def xa_dwl_eff_a64_reg(w):
    rd = (w & 31)
    rm = ((w >> 16) & 31)
    if al_num_eq((w & 4292935648), 2852127712):
        if ((rd < 31) and (rm < 31)):
            return [2, rd, rm]
        else:
            return xa_dwl_a64_w1(rd)
    elif al_num_eq((w & 534773760), 440401920):
        return [1, 0]
    else:
        return xa_dwl_a64_w1(rd)

# AArch64 load/store register effects (pairs, single-reg unscaled/scaled/reg-offset, literals).
def xa_dwl_eff_a64_ldst(w):
    rt = (w & 31)
    rn = ((w >> 5) & 31)
    rt2 = ((w >> 10) & 31)
    v = al_bool((not al_num_eq((w & 67108864), 0)))
    if al_num_eq((w & 973078528), 671088640):
        load = al_bool((not al_num_eq((w & 4194304), 0)))
        idx = ((w >> 23) & 3)
        wb = (al_bool(al_num_eq(idx, 1)) or al_bool(al_num_eq(idx, 3)))
        m0 = ((xa_dwl_a64_bit(rt) | xa_dwl_a64_bit(rt2)) if (al_truthy(load) and (not al_truthy(v))) else 0)
        return [1, ((m0 | xa_dwl_a64_bit(rn)) if al_truthy(wb) else m0)]
    elif (al_num_eq((w & 991952896), 941621248) and (not al_num_eq((w & 3072), 2048))):
        return [4]
    elif (al_num_eq((w & 989855744), 939524096) or al_num_eq((w & 989855744), 956301312)):
        opc = ((w >> 22) & 3)
        wb = al_bool(al_num_eq((w & 18875392), 1024))
        m0 = (xa_dwl_a64_bit(rt) if ((not al_truthy(v)) and (not al_num_eq(opc, 0))) else 0)
        return [1, ((m0 | xa_dwl_a64_bit(rn)) if al_truthy(wb) else m0)]
    elif al_num_eq((w & 989855744), 402653184):
        if al_truthy(v):
            return [1, 0]
        else:
            return xa_dwl_a64_w1(rt)
    else:
        return [4]

# AArch64 scalar FP and Advanced SIMD register effects (vector-only ops write no GPR; FP/SIMD-to-GPR writes Rd).
def xa_dwl_eff_a64_fp(w):
    if (al_num_eq((w & 1595935744), 505415680) or
        al_num_eq((w & 1595964416), 505430016) or
        al_num_eq((w & 1593835520), 520093696) or
        al_num_eq((w & 1595935744), 505416704) or
        al_num_eq((w & 1595939840), 505417728) or
        al_num_eq((w & 1595948032), 505421824)):
        return [1, 0]
    elif al_num_eq((w & 520093696), 234881024):
        if (al_num_eq((w & 3219192832), 234892288) or al_num_eq((w & 3219192832), 234896384)):
            return xa_dwl_a64_w1((w & 31))
        else:
            return [1, 0]
    else:
        return xa_dwl_a64_w1((w & 31))

# General-register effect of one 32-bit AArch64 instruction word `w`.
def xa_dwl_effect_a64(w):
    op0 = ((w >> 25) & 15)
    if al_num_eq((op0 & 14), 10):
        return xa_dwl_eff_a64_br(w)
    elif al_num_eq((op0 & 14), 8):
        return xa_dwl_eff_a64_imm(w)
    elif al_num_eq((op0 & 5), 4):
        return xa_dwl_eff_a64_ldst(w)
    elif al_num_eq((op0 & 7), 5):
        return xa_dwl_eff_a64_reg(w)
    elif al_num_eq((op0 & 7), 7):
        return xa_dwl_eff_a64_fp(w)
    else:
        if al_num_eq((w >> 16), 0):
            return [0]
        else:
            return [4]

# Decode every instruction in `[i, end)` of `s` into `(ok . ascending-rel-pk-list)`.
def xa_dwl_decode_all(s, i, end, base, acc, a64):
    if (i >= end):
        return cons(al_bool(al_num_eq(i, end)), reverse(acc))
    else:
        pk = (xa_dwa_decode(s, i, end) if al_truthy(a64) else xa_dwc_decode(s, i, end))
        if al_num_eq(pk, 0):
            return cons(None, None)
        else:
            return xa_dwl_decode_all(s, al_wrap((i + xa_dwc_pk_len(pk))), end, base, cons(cons(al_wrap((i - base)), pk), acc), a64)

# Extract exact signed displacement `disp` when x86-64 ModRM `m` at `mi` addresses `[rbp + disp]` with no index.
def xa_dwl_x64_rbp_disp(s, mi, end, m, rex):
    md = (m >> 6)
    rm = (m & 7)
    if (not al_num_eq((rex & 1), 0)):
        return None
    elif al_num_eq(rm, 5):
        if (al_num_eq(md, 1) and (al_wrap((mi + 1)) < end)):
            return xa_dwl_s8(al_at(s, al_wrap((mi + 1))))
        elif (al_num_eq(md, 2) and (al_wrap((mi + 4)) < end)):
            return xa_dwl_s32(s, al_wrap((mi + 1)))
        else:
            return None
    elif (al_num_eq(rm, 4) and (al_num_eq(md, 1) or al_num_eq(md, 2)) and (al_wrap((mi + 1)) < end)):
        sib = al_at(s, al_wrap((mi + 1)))
        if ((not al_num_eq((sib & 7), 5)) or
            (not al_num_eq((rex & 2), 0)) or
            (not al_num_eq(((sib >> 3) & 7), 4))):
            return None
        elif (al_num_eq(md, 1) and (al_wrap((mi + 2)) < end)):
            return xa_dwl_s8(al_at(s, al_wrap((mi + 2))))
        elif (al_num_eq(md, 2) and (al_wrap((mi + 5)) < end)):
            return xa_dwl_s32(s, al_wrap((mi + 2)))
        else:
            return None
    else:
        return None

# Decode x86-64 64-bit `mov %reg, disp(%rbp)` (want-op = 137) or `mov disp(%rbp), %reg` (want-op = 139): `(reg . disp)` or nil.
def xa_dwl_x64_fp_mov(s, i, end, want_op):
    pf = xa_dwl_x64_pfx(s, i, end, None)
    oi = al_at(pf, 0)
    rex = al_at(pf, 1)
    if ((al_wrap((oi + 1)) >= end) or
        al_num_eq((rex & 8), 0) or
        (not al_num_eq(al_at(s, oi), want_op))):
        return None
    else:
        mi = al_wrap((oi + 1))
        m = al_at(s, mi)
        d = xa_dwl_x64_rbp_disp(s, mi, end, m, rex)
        if (d is None):
            return None
        else:
            return cons(xa_dwl_reg(m, rex), d)

# Decode AArch64 64-bit GPR store (`stur`/`str`/`stp`) or load (`ldur`/`ldr`/`ldp`) relative to `x29`/`x16`/`x17`:
# returns list of `(reg . fp-off)` pairs or nil.
def xa_dwl_a64_fp_mem_ops(w, x16o, x17o, load_p):
    rn = ((w >> 5) & 31)
    boff = (0 if al_num_eq(rn, 29) else (x16o if al_num_eq(rn, 16) else (x17o if al_num_eq(rn, 17) else None)))
    if (boff is None):
        return None
    else:
        rt = (w & 31)
        rt2 = ((w >> 10) & 31)
        if al_num_eq((w & 4292873216), (4164943872 if al_truthy(load_p) else 4160749568)):
            imm9 = ((w >> 12) & 511)
            d = al_wrap((boff + (al_wrap((imm9 - 512)) if (imm9 >= 256) else imm9)))
            if ((not al_truthy(load_p)) or (rt < 31)):
                return [cons(rt, d)]
            else:
                return None
        elif al_num_eq((w & 4290772992), (4181721088 if al_truthy(load_p) else 4177526784)):
            d = al_wrap((boff + al_wrap((8 * ((w >> 10) & 4095)))))
            if ((not al_truthy(load_p)) or (rt < 31)):
                return [cons(rt, d)]
            else:
                return None
        elif al_num_eq((w & 4290772992), (2839543808 if al_truthy(load_p) else 2835349504)):
            imm7 = ((w >> 15) & 127)
            d = al_wrap((boff + al_wrap((8 * (al_wrap((imm7 - 128)) if (imm7 >= 64) else imm7)))))
            a1 = ([cons(rt2, al_wrap((d + 8)))] if ((not al_truthy(load_p)) or (rt2 < 31)) else None)
            if ((not al_truthy(load_p)) or (rt < 31)):
                return cons(cons(rt, d), a1)
            else:
                return a1
        else:
            return None

# Insert integer `x` into ascending deduplicated list `xs`.
def xa_dwl_slot_add(xs, x, acc):
    if (xs is None):
        return xa_dwc_rev_onto(acc, [x])
    elif al_num_eq(head(xs), x):
        return xa_dwc_rev_onto(acc, xs)
    elif (head(xs) > x):
        return xa_dwc_rev_onto(acc, cons(x, xs))
    else:
        return xa_dwl_slot_add(tail(xs), x, cons(head(xs), acc))

# Remove any slot in `xs` overlapping `[lo, hi)`.
def xa_dwl_slot_kill_rng(xs, lo, hi, acc):
    if (xs is None):
        return reverse(acc)
    elif ((head(xs) < hi) and (al_wrap((head(xs) + 8)) > lo)):
        return xa_dwl_slot_kill_rng(tail(xs), lo, hi, acc)
    else:
        return xa_dwl_slot_kill_rng(tail(xs), lo, hi, cons(head(xs), acc))

# Remove any slot in `xs` that instruction `[i, end)` / `w` may overwrite.
def xa_dwl_slot_kill_inst(xs, s, i, end, w, x16o, x17o, a64, acc):
    if (xs is None):
        return reverse(acc)
    else:
        sl = head(xs)
        hit = (
            xa_dwl_a64_fp_store_p(w, sl, x16o, x17o, None)
            if al_truthy(a64)
            else xa_dwl_x64_fp_store_p(s, i, end, sl, None)
        )
        return xa_dwl_slot_kill_inst(tail(xs), s, i, end, w, x16o, x17o, a64, (acc if al_truthy(hit) else cons(sl, acc)))

# Intersect two ascending integer lists `a` and `b`.
def xa_dwl_slots_inter(a, b, acc):
    if ((a is None) or (b is None)):
        return reverse(acc)
    elif al_num_eq(head(a), head(b)):
        return xa_dwl_slots_inter(tail(a), tail(b), cons(head(a), acc))
    elif (head(a) < head(b)):
        return xa_dwl_slots_inter(tail(a), b, acc)
    else:
        return xa_dwl_slots_inter(a, tail(b), acc)

# True when integer `x` occurs in ascending list `xs`.
def xa_dwl_slot_has_p(xs, x):
    if (xs is None):
        return None
    elif al_num_eq(head(xs), x):
        return True
    elif (head(xs) > x):
        return None
    else:
        return xa_dwl_slot_has_p(tail(xs), x)

# Build initial multi-block parameter list for `n` parameters (`(reg-mask . mem-slots)` per param),
# dropping any parameter marked mutated by `setq` in `mut-mask`.
def xa_dwl_df_init_ps(k, n, acc, a64, mut_mask):
    if (k >= n):
        return reverse(acc)
    else:
        mut_p = (al_bool((k < 30)) and al_bool((not al_num_eq((mut_mask & xa_dwl_bit(k)), 0))))
        r = (-1 if al_truthy(mut_p) else ((k if (k < 8) else -1) if al_truthy(a64) else (nth(k, [7, 6, 2, 1, 8, 9]) if (k < 6) else -1)))
        return xa_dwl_df_init_ps(al_wrap((k + 1)), n, cons(cons((0 if (r < 0) else xa_dwl_bit(r)), None), acc), a64, mut_mask)

# Initial dataflow state `#(fp-ok x16o x17o params)` at function entry.
def xa_dwl_df_init(n, a64, mut_mask):
    return [None, None, None, xa_dwl_df_init_ps(0, n, None, a64, mut_mask)]

# Drop entry-value homes for every parameter `k` not proven loop-invariant in `inv-mask`.
def xa_dwl_ps_kill_varying(ps, k, inv_mask, acc):
    if (ps is None):
        return reverse(acc)
    else:
        keep = (al_bool((k < 30)) and al_bool((not al_num_eq((inv_mask & xa_dwl_bit(k)), 0))))
        return xa_dwl_ps_kill_varying(tail(ps), al_wrap((k + 1)), inv_mask, cons((head(ps) if al_truthy(keep) else cons(0, None)), acc))

# Clear non-invariant parameter homes on dataflow state `st` when crossing a backward branch edge.
def xa_dwl_st_kill_varying(st, inv_mask):
    if (st is None):
        return None
    else:
        return [al_at(st, 0), al_at(st, 1), al_at(st, 2), xa_dwl_ps_kill_varying(al_at(st, 3), 0, inv_mask, None)]

# Meet two parameter lists component-wise (intersection of reg-masks and, when `fp`, mem-slots).
def xa_dwl_ps_meet(a, b, fp, acc):
    if ((a is None) or (b is None)):
        return reverse(acc)
    else:
        p1 = head(a)
        p2 = head(b)
        return xa_dwl_ps_meet(tail(a), tail(b), fp, cons(
            cons(
                (head(p1) & head(p2)),
                (xa_dwl_slots_inter(tail(p1), tail(p2), None) if al_truthy(fp) else None)
            ),
            acc
        ))

# Meet two dataflow states `a` and `b` (nil is top / unreached).
def xa_dwl_st_meet(a, b):
    if (a is None):
        return b
    elif (b is None):
        return a
    else:
        fp = (al_at(b, 0) if al_truthy(al_at(a, 0)) else None)
        return [
            fp,
            (al_at(a, 1) if (al_truthy(fp) and al_equal(al_at(a, 1), al_at(b, 1))) else None),
            (al_at(a, 2) if (al_truthy(fp) and al_equal(al_at(a, 2), al_at(b, 2))) else None),
            xa_dwl_ps_meet(al_at(a, 3), al_at(b, 3), fp, None)
        ]

# Apply spill pairs `spills` (`(reg . fp-off)`) to one parameter `(mask . slots)`.
def xa_dwl_apply_spills(mask, slots, spills):
    if (spills is None):
        return slots
    else:
        sp = head(spills)
        r = head(sp)
        d = tail(sp)
        s1 = xa_dwl_slot_kill_rng(slots, d, al_wrap((d + 8)), None)
        s2 = (
            xa_dwl_slot_add(s1, d, None)
            if ((r >= 0) and (r < 31) and (not al_num_eq((mask & xa_dwl_bit(r)), 0)))
            else s1
        )
        return xa_dwl_apply_spills(mask, s2, tail(spills))

# Apply reload pairs `loads` (`(dst . fp-off)`) to one parameter `(mask . slots)`, returning updated `mask`.
def xa_dwl_apply_loads(mask, slots, loads, a64):
    if (loads is None):
        return mask
    else:
        ld = head(loads)
        r = head(ld)
        d = tail(ld)
        m1 = (mask & xa_dwl_not(xa_dwl_bit(r), a64))
        m2 = ((m1 | xa_dwl_bit(r)) if al_truthy(xa_dwl_slot_has_p(slots, d)) else m1)
        return xa_dwl_apply_loads(m2, slots, tail(loads), a64)

# Transfer one parameter `(mask . slots)` through a single instruction's decoded effects.
def xa_dwl_step_one_p(p, eff, fp_ok, clear_mem, spills, loads, s, i, end, w, x16o, x17o, a64):
    m0 = head(p)
    s0 = (None if (al_truthy(clear_mem) or (not al_truthy(fp_ok))) else tail(p))
    k = head(eff)
    if al_num_eq(k, 4):
        return cons(0, None)
    else:
        s1 = (None if (not al_truthy(fp_ok)) else (xa_dwl_apply_spills(m0, s0, spills) if (not (spills is None)) else (None if (s0 is None) else xa_dwl_slot_kill_inst(s0, s, i, end, w, x16o, x17o, a64, None))))
        m1 = (xa_dwl_apply_loads(m0, s0, loads, a64) if (not (loads is None)) else ((m0 & xa_dwl_not(head(tail(eff)), a64)) if al_num_eq(k, 1) else ((
            lambda dstb:
                (
                    (m0 & xa_dwl_not(dstb, a64))
                    if al_num_eq((m0 & xa_dwl_bit(nth(2, eff))), 0)
                    else ((m0 & xa_dwl_not(dstb, a64)) | dstb)
                )
        )(xa_dwl_bit(head(tail(eff)))) if al_num_eq(k, 2) else ((m0 & xa_dwl_not((xa_dwl_call_mask_a64() if al_truthy(a64) else xa_dwl_call_mask()), a64)) if al_num_eq(k, 3) else m0))))
        return cons(m1, s1)

# Transfer all parameters in `ps` through one instruction.
def xa_dwl_step_ps(ps, eff, fp_ok, clear_mem, spills, loads, s, i, end, w, x16o, x17o, a64, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_dwl_step_ps(tail(ps), eff, fp_ok, clear_mem, spills, loads, s, i, end, w, x16o, x17o, a64, cons(
            xa_dwl_step_one_p(head(ps), eff, fp_ok, clear_mem, spills, loads, s, i, end, w, x16o, x17o, a64),
            acc
        ))

# Transfer full dataflow state `st` across instruction `[rel, nxt)` (`pk`): returns `(post-st . call-p)`.
def xa_dwl_step_inst(st, s, off, rel, nxt, pk, a64):
    i = al_wrap((off + rel))
    end = al_wrap((off + nxt))
    w = (xa_dwa_word(s, i) if al_truthy(a64) else 0)
    eff = (xa_dwl_effect_a64(w) if al_truthy(a64) else xa_dwl_effect(s, i, end))
    kind = xa_dwc_pk_kind(pk)
    fp0 = al_at(st, 0)
    x16o = al_at(st, 1)
    x17o = al_at(st, 2)
    setup_p = al_bool(al_num_eq(kind, 5))
    td_p = (xa_dwl_frame_teardown_p(pk, a64) if (not al_truthy(setup_p)) else None)
    fp1 = (True if al_truthy(setup_p) else (None if al_truthy(td_p) else fp0))
    clear_mem = (
        setup_p
        if al_truthy(setup_p)
        else (td_p if al_truthy(td_p) else al_bool((not al_truthy(fp1))))
    )
    spills = (
        (
            xa_dwl_a64_fp_mem_ops(w, x16o, x17o, None)
            if al_truthy(a64)
            else (lambda mv: (None if (mv is None) else [mv]))(xa_dwl_x64_fp_mov(s, i, end, 137))
        )
        if (al_truthy(fp0) and (not al_truthy(clear_mem)))
        else None
    )
    loads = (
        (
            xa_dwl_a64_fp_mem_ops(w, x16o, x17o, True)
            if al_truthy(a64)
            else (lambda mv: (None if (mv is None) else [mv]))(xa_dwl_x64_fp_mov(s, i, end, 139))
        )
        if (al_truthy(fp0) and (not al_truthy(clear_mem)))
        else None
    )
    ps1 = xa_dwl_step_ps(al_at(st, 3), eff, fp1, clear_mem, spills, loads, s, i, end, w, x16o, x17o, a64, None)
    nx = (
        xa_dwl_a64_track_x1617(w, eff, x16o, x17o)
        if (al_truthy(a64) and al_truthy(fp1) and (not al_truthy(setup_p)))
        else cons(None, None)
    )
    return cons([fp1, head(nx), tail(nx), ps1], al_bool(al_num_eq(head(eff), 3)))

# Propagate edge state `edge` into `in-map` at target `tg`: returns `(in-map1 . changed-p)`.
def xa_dwl_df_edge(in_map, tg, edge, changed):
    old = in_map.get(tg)
    nv = xa_dwl_st_meet(old, edge)
    if al_equal(old, nv):
        return cons(in_map, changed)
    else:
        return cons(map_put(in_map, tg, nv), True)

# Propagate edge state `edge` from `rel` to every jump-table target in `tgs`, killing loop-varying parameters
# on backward edges (`tg <= rel`): returns `(in-map1 . changed-p)`.
def xa_dwl_df_edges(in_map, tgs, edge, rel, inv_mask, changed):
    if (tgs is None):
        return cons(in_map, changed)
    else:
        tg = head(tgs)
        e1 = (xa_dwl_st_kill_varying(edge, inv_mask) if (tg <= rel) else edge)
        r = xa_dwl_df_edge(in_map, tg, e1, changed)
        return xa_dwl_df_edges(head(r), tail(tgs), edge, rel, inv_mask, tail(r))

# True when x86-64 instruction at `off + rel` of length `ln` is the 2-byte `pause` (`F3 90`) trap tail.
def xa_dwl_x64_pause_p(s, off, rel, ln, a64):
    return (
        al_bool((not al_truthy(a64))) and
        (
            al_bool(al_num_eq(ln, 2)) and
            (
                al_bool(al_num_eq(al_at(s, al_wrap((off + rel))), 243)) and
                al_bool(al_num_eq(al_at(s, al_wrap((off + al_wrap((rel + 1))))), 144))
            )
        )
    )

# One forward dataflow sweep over ascending `decs`: returns `(in-map1 . changed-p)`.
# Any backward edge (`tg <= rel`) kills entry-value homes for parameters not proven loop-invariant in `inv-mask`.
def xa_dwl_df_sweep(decs, s, off, fnlen, tgts, jt_rels, in_map, cur, prev_call, changed, inv_mask, a64):
    if (decs is None):
        return cons(in_map, changed)
    else:
        d = head(decs)
        rel = head(d)
        pk = tail(d)
        ln = xa_dwc_pk_len(pk)
        nxt = al_wrap((rel + ln))
        tgt_p = al_bool((rel in tgts))
        st = xa_dwl_st_meet(cur, in_map.get(rel))
        if (st is None):
            return xa_dwl_df_sweep(tail(decs), s, off, fnlen, tgts, jt_rels, in_map, None, None, changed, inv_mask, a64)
        else:
            r0 = (xa_dwl_df_edge(in_map, rel, st, changed) if al_truthy(tgt_p) else cons(in_map, changed))
            im0 = head(r0)
            ch0 = tail(r0)
            sr = xa_dwl_step_inst(st, s, off, rel, nxt, pk, a64)
            post = head(sr)
            kind = xa_dwc_pk_kind(pk)
            trap_pause = (
                (xa_dwl_x64_pause_p(s, off, rel, ln, a64) if (not al_truthy(tgt_p)) else None)
                if al_truthy(prev_call)
                else None
            )
            tg = (xa_dwc_ev_target(d, fnlen, a64) if (al_num_eq(kind, 9) or al_num_eq(kind, 10)) else -1)
            r1 = (xa_dwl_df_edge(im0, tg, (xa_dwl_st_kill_varying(post, inv_mask) if (tg <= rel) else post), ch0) if (tg >= 0) else (xa_dwl_df_edges(im0, jt_rels, post, rel, inv_mask, ch0) if al_num_eq(kind, 11) else cons(im0, ch0)))
            cur2 = (
                None
                if (al_truthy(trap_pause) or
                    al_num_eq(kind, 8) or
                    al_num_eq(kind, 9) or
                    al_num_eq(kind, 11) or
                    al_num_eq(kind, 12))
                else post
            )
            return xa_dwl_df_sweep(tail(decs), s, off, fnlen, tgts, jt_rels, head(r1), cur2, al_bool(al_num_eq(kind, 18)), tail(r1), inv_mask, a64)

# Iterate `xa-dwl-df-sweep` until fixed point (at most `left` passes); returns converged `in-map` or nil.
def xa_dwl_df_fix(decs, s, off, fnlen, tgts, jt_rels, in_map, left, inv_mask, a64):
    r = xa_dwl_df_sweep(decs, s, off, fnlen, tgts, jt_rels, in_map, None, None, None, inv_mask, a64)
    if (not al_truthy(tail(r))):
        return head(r)
    elif (left <= 0):
        return None
    else:
        return xa_dwl_df_fix(decs, s, off, fnlen, tgts, jt_rels, head(r), al_wrap((left - 1)), inv_mask, a64)

# Lowest register of a non-zero mask.
def xa_dwl_low(mask, r):
    if al_num_eq((mask & xa_dwl_bit(r)), 0):
        return xa_dwl_low(mask, al_wrap((r + 1)))
    else:
        return r

# Complement of `x` within the target's general-purpose register bits (16 on x86-64, 31 on AArch64).
def xa_dwl_not(x, a64):
    all = (2147483647 if al_truthy(a64) else 65535)
    return ((x ^ all) & all)

# Bitmask of preferred callee-saved GPRs for parameter home selection (`rbx/r14/r15` on x64; `x19..x25` on AArch64).
def xa_dwl_cs_pref_mask(a64):
    if al_truthy(a64):
        return 66584576
    else:
        return 49160

# True when `home` (integer GPR or `(mem . fp-off)`) is still valid in parameter state `p` (`(mask . slots)`).
def xa_dwl_home_valid_p(home, p):
    if (home is None):
        return None
    elif numberp(home):
        return al_bool((not al_num_eq((head(p) & xa_dwl_bit(home)), 0)))
    elif (pairp(home) and al_eq(head(home), sym("mem"))):
        return xa_dwl_slot_has_p(tail(p), tail(home))
    else:
        return None

# Choose the best home for parameter state `p`: keep `cur-home` if still valid, else prefer callee-saved GPR,
# else lowest GPR, else first frame slot, else nil.
def xa_dwl_pick_home(cur_home, p, a64):
    if al_truthy(xa_dwl_home_valid_p(cur_home, p)):
        return cur_home
    else:
        m = head(p)
        csm = (m & xa_dwl_cs_pref_mask(a64))
        if (not al_num_eq(csm, 0)):
            return xa_dwl_low(csm, 0)
        elif (not al_num_eq(m, 0)):
            return xa_dwl_low(m, 0)
        elif pairp(tail(p)):
            return cons(sym("mem"), head(tail(p)))
        else:
            return None

# Update per-parameter range accumulators `#(home start end ranges)` for instruction `[rel, nxt)` with state `ps`.
# Splits contiguous ranges at branch targets (`tgt-p`) so no single `.debug_loc` entry straddles an incoming branch.
def xa_dwl_emit_step(accs, ps, rel, nxt, tgt_p, a64, out):
    if (accs is None):
        return reverse(out)
    else:
        a = head(accs)
        ch = al_at(a, 0)
        cs = al_at(a, 1)
        ce = al_at(a, 2)
        rs = al_at(a, 3)
        nh = (None if (ps is None) else xa_dwl_pick_home(ch, head(ps), a64))
        na = ([ch, cs, nxt, rs] if ((not (nh is None)) and al_equal(nh, ch) and al_num_eq(ce, rel) and (not al_truthy(tgt_p))) else (
            lambda rs1:
                ([None, 0, 0, rs1] if (nh is None) else [nh, rel, nxt, rs1])
        )((cons([cs, ce, ch], rs) if ((not (ch is None)) and (cs < ce)) else rs)))
        return xa_dwl_emit_step(tail(accs), (None if (ps is None) else tail(ps)), rel, nxt, tgt_p, a64, cons(na, out))

# Build initial empty range accumulators for `n` parameters.
def xa_dwl_emit_init(n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_dwl_emit_init(al_wrap((n - 1)), cons([None, 0, 0, None], acc))

# Finalize per-parameter range accumulators into ascending `(begin end home)` lists.
def xa_dwl_emit_finish(accs, out):
    if (accs is None):
        return reverse(out)
    else:
        a = head(accs)
        rs = (
            cons([al_at(a, 1), al_at(a, 2), al_at(a, 0)], al_at(a, 3))
            if ((not (al_at(a, 0) is None)) and (al_at(a, 1) < al_at(a, 2)))
            else al_at(a, 3)
        )
        return xa_dwl_emit_finish(tail(accs), cons(reverse(rs), out))

# Single linear emission pass over `decs` using converged `in-map`, returning per-parameter range lists.
def xa_dwl_emit_sweep(decs, s, off, tgts, in_map, cur, prev_call, accs, a64):
    if (decs is None):
        return xa_dwl_emit_finish(accs, None)
    else:
        d = head(decs)
        rel = head(d)
        pk = tail(d)
        ln = xa_dwc_pk_len(pk)
        nxt = al_wrap((rel + ln))
        tgt_p = al_bool((rel in tgts))
        st = xa_dwl_st_meet(cur, in_map.get(rel))
        if (st is None):
            return xa_dwl_emit_sweep(tail(decs), s, off, tgts, in_map, None, None, xa_dwl_emit_step(accs, None, rel, nxt, tgt_p, a64, None), a64)
        else:
            sr = xa_dwl_step_inst(st, s, off, rel, nxt, pk, a64)
            eff_st = (head(sr) if al_truthy(tail(sr)) else st)
            accs1 = xa_dwl_emit_step(accs, al_at(eff_st, 3), rel, nxt, tgt_p, a64, None)
            kind = xa_dwc_pk_kind(pk)
            trap_pause = (
                (xa_dwl_x64_pause_p(s, off, rel, ln, a64) if (not al_truthy(tgt_p)) else None)
                if al_truthy(prev_call)
                else None
            )
            cur2 = (
                None
                if (al_truthy(trap_pause) or
                    al_num_eq(kind, 8) or
                    al_num_eq(kind, 9) or
                    al_num_eq(kind, 11) or
                    al_num_eq(kind, 12))
                else head(sr)
            )
            return xa_dwl_emit_sweep(tail(decs), s, off, tgts, in_map, cur2, al_bool(al_num_eq(kind, 18)), accs1, a64)

# Collect function-relative jump-table target offsets from sorted absolute `jts` within `[flo, fhi)`.
def xa_dwl_jt_rel_list(jts, flo, fhi, acc):
    if ((jts is None) or (head(jts) >= fhi)):
        return reverse(acc)
    elif (head(jts) < flo):
        return xa_dwl_jt_rel_list(tail(jts), flo, fhi, acc)
    else:
        return xa_dwl_jt_rel_list(tail(jts), flo, fhi, cons(al_wrap((head(jts) - flo)), acc))

# Count occurrences of each internal branch target offset in `xs`.
def xa_dwl_target_counts(xs, m):
    if (xs is None):
        return m
    else:
        k = head(xs)
        c = m.get(k)
        return xa_dwl_target_counts(tail(xs), map_put(m, k, (1 if (c is None) else al_wrap((c + 1)))))

# Per-parameter ascending `(begin end home)` ranges of `n` parameters across all basic blocks of `[off, off+fnlen)`,
# killing non-invariant parameters on backward edges (`inv-mask`) and `setq`-mutated parameters at entry (`mut-mask`).
def xa_dwl_fn_locs_jt_inv(s, off, fnlen, n, a64, jt_rels, inv_mask, mut_mask):
    if ((n <= 0) or (fnlen <= 0)):
        return None
    else:
        dec = xa_dwl_decode_all(s, off, al_wrap((off + fnlen)), off, None, a64)
        if (not al_truthy(head(dec))):
            return None
        else:
            decs = tail(dec)
            tlist0 = xa_dwc_fn_targets(decs, fnlen, None, a64)
            tlist = xa_dwc_dedup(xa_dwc_isort(append(tlist0, jt_rels)), -1, None)
            if (not al_truthy(xa_dwc_fn_check_targets(s, off, al_wrap((off + fnlen)), off, tlist, a64))):
                return None
            else:
                tgts = xa_dwl_target_counts(tlist, {})
                im0 = map_put({}, 0, xa_dwl_df_init(n, a64, mut_mask))
                im = xa_dwl_df_fix(decs, s, off, fnlen, tgts, jt_rels, im0, 12, inv_mask, a64)
                if (im is None):
                    return None
                else:
                    return xa_dwl_emit_sweep(decs, s, off, tgts, im, None, None, xa_dwl_emit_init(n, None), a64)

# Per-parameter ascending `(begin end home)` ranges of `n` parameters across all basic blocks of `[off, off+fnlen)`
# (fails closed on backward edges when loop invariance is unknown).
def xa_dwl_fn_locs_jt(s, off, fnlen, n, a64, jt_rels):
    return xa_dwl_fn_locs_jt_inv(s, off, fnlen, n, a64, jt_rels, 0, 0)

# Per-parameter ascending `(begin end home)` ranges (offsets in the function) of `n` parameters of the
# function `[off, off+fnlen)` of `s`, or nil when its code does not decode.
def xa_dwl_fn_locs(s, off, fnlen, n, a64):
    return xa_dwl_fn_locs_jt(s, off, fnlen, n, a64, None)

# DWARF register number of hardware register `r`: on AArch64 x0..x30 map directly to 0..30; on x86-64
# rax 0, rdx 1, rcx 2, rbx 3, rsi 4, rdi 5, rbp 6, rsp 7, r8-r15.
def xa_dwl_dwreg(r, a64):
    if al_truthy(a64):
        return r
    elif (r >= 8):
        return r
    else:
        return nth(r, [0, 2, 1, 3, 7, 6, 4, 5])

# True when DWARF type key `ty` names a tagged heap struct/ADT pointer (`struct:*` or `data:*`).
def xa_dwl_ptr_type_p(ty):
    return (
        al_or(xa_dw_prefix_p(ty, "struct:"), lambda: xa_dw_prefix_p(ty, "data:"))
        if stringp(ty)
        else None
    )

# Location expression of a value in register `r`: the tagged word, shown untagged (`word >> 3`) when it is a fixnum
# (low three bits clear), as a computed value.
def xa_dwl_expr(r, a64):
    return xa_dwc_bytes(reverse([al_wrap((112 + xa_dwl_dwreg(r, a64))), 0, 18, 55, 26, 40, 2, 0, 51, 38, 159]))

# Location expression of a tagged heap pointer in register `r`: clears the 3-bit low heap tag (`word & ~7`)
# before `DW_OP_stack_value` so `DW_TAG_pointer_type` dereferences (`p *p`) read the real heap object.
def xa_dwl_expr_ptr(r, a64):
    return xa_dwc_bytes(reverse([al_wrap((112 + xa_dwl_dwreg(r, a64))), 0, 55, 32, 26, 159]))

# Location expression for a parameter home (`r` GPR integer or `(mem . fp-off)` frame-pointer slot).
def xa_dwl_home_expr(home, a64, ptr_p):
    if (pairp(home) and al_eq(head(home), sym("mem"))):
        base = (xa_dw_u8((141 if al_truthy(a64) else 118)) + xa_dw_sleb(tail(home)))
        if al_truthy(ptr_p):
            return (base + xa_dwc_bytes(reverse([6, 55, 32, 26, 159])))
        else:
            return (base + xa_dwc_bytes(reverse([6, 18, 55, 26, 40, 2, 0, 51, 38, 159])))
    elif al_truthy(ptr_p):
        return xa_dwl_expr_ptr(home, a64)
    else:
        return xa_dwl_expr(home, a64)

# Location-list bytes of ranges `rs` in a function at address `base`, terminated by the end-of-list entry.
def xa_dwl_loclist(rs, base, acc, a64, ptr_p):
    if (rs is None):
        return xa_dw_join(reverse(cons(xa_dw_join([xa_dw_u64(0), xa_dw_u64(0)]), acc)))
    else:
        r = head(rs)
        e = xa_dwl_home_expr(nth(2, r), a64, ptr_p)
        return xa_dwl_loclist(tail(rs), base, cons(
            xa_dw_join(
                [
                    xa_dw_u64(al_wrap((base + nth(0, r)))),
                    xa_dw_u64(al_wrap((base + nth(1, r)))),
                    xa_dw_u16(al_len(e)),
                    e
                ]
            ),
            acc
        ), a64, ptr_p)

# Parameter entries `(name . loclist-offset-or-nil)` of one function, appending its lists to `loc` (reversed byte
# strings, `pos` bytes so far); returns `(entries pos . loc)`.
def xa_dwl_fn_params(names, ranges, base, pos, loc, acc, a64):
    if (names is None):
        return cons(reverse(acc), cons(pos, loc))
    else:
        rs = (head(ranges) if pairp(ranges) else None)
        if (rs is None):
            return xa_dwl_fn_params(tail(names), (tail(ranges) if pairp(ranges) else None), base, pos, loc, cons(cons(head(names), None), acc), a64)
        else:
            ll = xa_dwl_loclist(rs, base, None, a64, None)
            return xa_dwl_fn_params(tail(names), tail(ranges), base, al_wrap((pos + al_len(ll))), cons(ll, loc), cons(cons(head(names), pos), acc), a64)

# Parameter information of the user records `fs` over the image `img` (mapped at `vb`), the function table `funs`
# and the type table `ftypes`: `(start->entries . debug-loc-bytes)`.
def xa_dwl_cu_params(fs, funs, ftypes, img, vb, m, pos, loc, a64):
    if (fs is None):
        return cons(m, xa_dw_join(reverse(loc)))
    else:
        f = head(fs)
        rec = (
            xa_sb_get_val(al_at(f, 2), funs)
            if (al_truthy(al_at(f, 3)) and
                al_num_eq(al_at(f, 6), 0) and
                (not al_truthy(xa_dwl_f64_fn_p(al_at(f, 2), ftypes))))
            else None
        )
        names = (None if (rec is None) else xa_dwl_params(rec))
        if (names is None):
            return xa_dwl_cu_params(tail(fs), funs, ftypes, img, vb, m, pos, loc, a64)
        else:
            im = xa_dwl_fn_inv(al_at(f, 2), rec, names)
            rngs = xa_dwl_fn_locs_jt_inv(img, al_wrap((al_at(f, 0) - vb)), al_wrap((al_at(f, 1) - al_at(f, 0))), al_len(names), a64, None, head(im), tail(im))
            r = xa_dwl_fn_params(names, rngs, al_at(f, 0), pos, loc, None, a64)
            return xa_dwl_cu_params(tail(fs), funs, ftypes, img, vb, map_put(m, al_at(f, 0), head(r)), head(tail(r)), tail(tail(r)), a64)

# DWARF 4 location expression bytes for local variable type `vty` (`"val"`, `"i64"`, `"f64"`, `"b1"`, or
# `"struct:*"`/`"data:*"`) at resolved location `xloc` (`(gpr . r)`, `(xmm . r)`, `(fpr . r)`, or `(mem . fp-off)`).
def xa_dwl_local_expr(vty, xloc, a64):
    tag = head(xloc)
    val = tail(xloc)
    ptr_p = xa_dwl_ptr_type_p(vty)
    if al_eq(tag, sym("gpr")):
        if al_truthy(ptr_p):
            return xa_dwl_expr_ptr(val, a64)
        elif al_equal(vty, "val"):
            return xa_dwl_expr(val, a64)
        else:
            return xa_dw_u8(al_wrap((80 + xa_dwl_dwreg(val, a64))))
    elif (al_eq(tag, sym("xmm")) or al_eq(tag, sym("fpr"))):
        dwr = (al_wrap((64 + val)) if al_truthy(a64) else al_wrap((17 + val)))
        if (dwr < 32):
            return xa_dw_u8(al_wrap((80 + dwr)))
        else:
            return (xa_dw_u8(144) + xa_dw_uleb(dwr))
    elif al_eq(tag, sym("mem")):
        fb = (xa_dw_u8(145) + xa_dw_sleb(al_wrap((val - 16))))
        if al_truthy(ptr_p):
            return (fb + xa_dwc_bytes(reverse([6, 55, 32, 26, 159])))
        elif al_equal(vty, "val"):
            return (fb + xa_dwc_bytes(reverse([6, 18, 55, 26, 40, 2, 0, 51, 38, 159])))
        else:
            return fb
    else:
        return ""

# Sign-extend an 8-bit unsigned byte `b`.
def xa_dwl_s8(b):
    if (b >= 128):
        return al_wrap((b - 256))
    else:
        return b

# Read a signed 32-bit little-endian integer at byte offset `i` of `s`.
def xa_dwl_s32(s, i):
    u = (al_at(s, i) | (al_wrap((al_at(s, al_wrap((i + 1))) << 8)) | (al_wrap((al_at(s, al_wrap((i + 2))) << 16)) | al_wrap((al_at(s, al_wrap((i + 3))) << 24)))))
    if (u >= 2147483648):
        return al_wrap((u - 4294967296))
    else:
        return u

# Skip x86-64 legacy prefixes and optional REX byte: returns `#(op-idx rex has-f2f3)`.
def xa_dwl_x64_pfx(s, i, end, f2f3):
    if (i >= end):
        return [i, 0, f2f3]
    else:
        b = al_at(s, i)
        if al_truthy(xa_dwc_legacy_pfx_p(b)):
            return xa_dwl_x64_pfx(s, al_wrap((i + 1)), end, (f2f3 if al_truthy(f2f3) else (al_bool(al_num_eq(b, 242)) or al_bool(al_num_eq(b, 243)))))
        elif ((b >= 64) and (b <= 79)):
            return [al_wrap((i + 1)), b, f2f3]
        else:
            return [i, 0, f2f3]

# True when x86-64 instruction `[i, end)` of `s` may store to frame slot `[rbp + val, rbp + val + 8)`.
# When `def-p` is nil (clobber check), unknown/VEX/indexed stores fail closed as t; when `def-p` is t
# (defining-store check), only proven overlapping stores to `[rbp + disp]` return t.
def xa_dwl_x64_fp_store_p(s, i, end, val, def_p):
    pf = xa_dwl_x64_pfx(s, i, end, None)
    oi = al_at(pf, 0)
    rex = al_at(pf, 1)
    f2f3 = al_at(pf, 2)
    if (oi >= end):
        return None
    else:
        op = al_at(s, oi)
        if (al_num_eq(op, 196) or al_num_eq(op, 197)):
            return al_bool((not al_truthy(def_p)))
        elif al_num_eq(op, 15):
            if (al_wrap((oi + 2)) >= end):
                return None
            else:
                op2 = al_at(s, al_wrap((oi + 1)))
                mi = al_wrap((oi + 2))
                m = al_at(s, mi)
                if (al_num_eq(op2, 56) or al_num_eq(op2, 58)):
                    return al_bool((not al_truthy(def_p)))
                else:
                    is_w = (
                        al_bool(al_num_eq(op2, 17)) or
                        (
                            al_bool(al_num_eq(op2, 19)) or
                            (
                                al_bool(al_num_eq(op2, 23)) or
                                (
                                    al_bool(al_num_eq(op2, 41)) or
                                    (
                                        al_bool(al_num_eq(op2, 43)) or
                                        (
                                            al_bool(al_num_eq(op2, 126)) or
                                            (
                                                al_bool(al_num_eq(op2, 127)) or
                                                (
                                                    al_bool(al_num_eq(op2, 214)) or
                                                    (
                                                        al_bool(al_num_eq(op2, 231)) or
                                                        (
                                                            al_bool(al_num_eq(op2, 171)) or
                                                            (
                                                                al_bool(al_num_eq(op2, 179)) or
                                                                (
                                                                    al_bool(al_num_eq(op2, 187)) or
                                                                    (
                                                                        al_bool(al_num_eq(op2, 186)) or
                                                                        (
                                                                            al_bool(al_num_eq(op2, 164)) or
                                                                            (
                                                                                al_bool(al_num_eq(op2, 165)) or
                                                                                (
                                                                                    al_bool(al_num_eq(op2, 172)) or
                                                                                    (
                                                                                        al_bool(al_num_eq(op2, 173)) or
                                                                                        (
                                                                                            al_bool(al_num_eq(op2, 176)) or
                                                                                            (
                                                                                                al_bool(al_num_eq(op2, 177)) or
                                                                                                (
                                                                                                    al_bool(al_num_eq(op2, 192)) or
                                                                                                    (
                                                                                                        al_bool(al_num_eq(op2, 193)) or
                                                                                                        (al_bool(al_num_eq(op2, 199)) or (al_bool((op2 >= 144)) and al_bool((op2 <= 159))))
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
                    sz = (
                        16
                        if (al_num_eq(op2, 41) or
                            al_num_eq(op2, 43) or
                            al_num_eq(op2, 127) or
                            al_num_eq(op2, 231) or
                            (al_num_eq(op2, 17) and (not al_truthy(f2f3))))
                        else 8
                    )
                    if al_truthy(is_w):
                        return xa_dwl_x64_rbp_hit_p(s, mi, end, m, rex, val, sz, def_p)
                    else:
                        return None
        else:
            if (al_wrap((oi + 1)) >= end):
                return None
            else:
                mi = al_wrap((oi + 1))
                m = al_at(s, mi)
                g = ((m >> 3) & 7)
                is_w = (
                    (al_bool((op < 56)) and al_bool(((op & 7) < 2))) or
                    (
                        (al_bool((op >= 128)) and (al_bool((op <= 131)) and al_bool((not al_num_eq(g, 7))))) or
                        (
                            al_bool(al_num_eq(op, 134)) or
                            (
                                al_bool(al_num_eq(op, 135)) or
                                (
                                    al_bool(al_num_eq(op, 136)) or
                                    (
                                        al_bool(al_num_eq(op, 137)) or
                                        (
                                            (al_bool(al_num_eq(op, 143)) and al_bool(al_num_eq(g, 0))) or
                                            (
                                                al_bool(al_num_eq(op, 192)) or
                                                (
                                                    al_bool(al_num_eq(op, 193)) or
                                                    (
                                                        al_bool(al_num_eq(op, 198)) or
                                                        (
                                                            al_bool(al_num_eq(op, 199)) or
                                                            (
                                                                (al_bool((op >= 208)) and al_bool((op <= 211))) or
                                                                (
                                                                    (
                                                                        (al_bool(al_num_eq(op, 246)) or al_bool(al_num_eq(op, 247))) and
                                                                        (al_bool(al_num_eq(g, 2)) or al_bool(al_num_eq(g, 3)))
                                                                    ) or
                                                                    ((al_bool(al_num_eq(op, 254)) or al_bool(al_num_eq(op, 255))) and al_bool((g < 2)))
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
                if al_truthy(is_w):
                    return xa_dwl_x64_rbp_hit_p(s, mi, end, m, rex, val, 8, def_p)
                else:
                    return None

# True when ModRM `m` at `mi` targets `[rbp + disp]` overlapping `[rbp + val, rbp + val + 8)` with store width `sz`.
def xa_dwl_x64_rbp_hit_p(s, mi, end, m, rex, val, sz, def_p):
    md = (m >> 6)
    rm = (m & 7)
    if (not al_num_eq((rex & 1), 0)):
        return None
    elif al_num_eq(rm, 5):
        if (al_num_eq(md, 1) and (al_wrap((mi + 1)) < end)):
            d = xa_dwl_s8(al_at(s, al_wrap((mi + 1))))
            return (al_bool((d < al_wrap((val + 8)))) and al_bool((al_wrap((d + sz)) > val)))
        elif (al_num_eq(md, 2) and (al_wrap((mi + 4)) < end)):
            d = xa_dwl_s32(s, al_wrap((mi + 1)))
            return (al_bool((d < al_wrap((val + 8)))) and al_bool((al_wrap((d + sz)) > val)))
        else:
            return None
    elif (al_num_eq(rm, 4) and (al_num_eq(md, 1) or al_num_eq(md, 2)) and (al_wrap((mi + 1)) < end)):
        sib = al_at(s, al_wrap((mi + 1)))
        if (not al_num_eq((sib & 7), 5)):
            return None
        elif (not (al_num_eq((rex & 2), 0) and al_num_eq(((sib >> 3) & 7), 4))):
            return al_bool((not al_truthy(def_p)))
        elif (al_num_eq(md, 1) and (al_wrap((mi + 2)) < end)):
            d = xa_dwl_s8(al_at(s, al_wrap((mi + 2))))
            return (al_bool((d < al_wrap((val + 8)))) and al_bool((al_wrap((d + sz)) > val)))
        elif (al_num_eq(md, 2) and (al_wrap((mi + 5)) < end)):
            d = xa_dwl_s32(s, al_wrap((mi + 2)))
            return (al_bool((d < al_wrap((val + 8)))) and al_bool((al_wrap((d + sz)) > val)))
        else:
            return None
    else:
        return None

# True when 32-bit AArch64 instruction `w` may store to frame slot `[x29 + val, x29 + val + 8)`.
# Tracks `x16`/`x17` relative to `x29` via `x16o`/`x17o`; fails closed as `(not def-p)` on untracked base or writeback.
def xa_dwl_a64_fp_store_p(w, val, x16o, x17o, def_p):
    op0 = ((w >> 25) & 15)
    if (not al_num_eq((op0 & 5), 4)):
        return None
    else:
        rn = ((w >> 5) & 31)
        v = al_bool((not al_num_eq((w & 67108864), 0)))
        has_b = (al_bool(al_num_eq(rn, 29)) or (al_bool(al_num_eq(rn, 16)) or al_bool(al_num_eq(rn, 17))))
        boff = (0 if al_num_eq(rn, 29) else (x16o if al_num_eq(rn, 16) else (x17o if al_num_eq(rn, 17) else None)))
        if (not al_truthy(has_b)):
            return None
        elif al_num_eq((w & 973078528), 671088640):
            if (not al_num_eq((w & 4194304), 0)):
                return None
            elif (boff is None):
                return al_bool((not al_truthy(def_p)))
            else:
                imm7 = ((w >> 15) & 127)
                si7 = (al_wrap((imm7 - 128)) if (imm7 >= 64) else imm7)
                opc = ((w >> 30) & 3)
                sc = (al_wrap((4 << (opc & 63))) if al_truthy(v) else (8 if al_num_eq(opc, 2) else 4))
                d = al_wrap((boff + al_wrap((si7 * sc))))
                return (al_bool((d < al_wrap((val + 8)))) and al_bool((al_wrap((d + al_wrap((2 * sc)))) > val)))
        elif al_num_eq((w & 989855744), 939524096):
            opc = ((w >> 22) & 3)
            if (not (al_num_eq(opc, 0) or (al_truthy(v) and al_num_eq(opc, 2)))):
                return None
            elif ((boff is None) or (not al_num_eq((w & 3072), 0))):
                return al_bool((not al_truthy(def_p)))
            else:
                imm9 = ((w >> 12) & 511)
                d = al_wrap((boff + (al_wrap((imm9 - 512)) if (imm9 >= 256) else imm9)))
                sz = (16 if (al_truthy(v) and al_num_eq(opc, 2)) else al_wrap((1 << (((w >> 30) & 3) & 63))))
                return (al_bool((d < al_wrap((val + 8)))) and al_bool((al_wrap((d + sz)) > val)))
        elif al_num_eq((w & 989855744), 956301312):
            opc = ((w >> 22) & 3)
            if (not (al_num_eq(opc, 0) or (al_truthy(v) and al_num_eq(opc, 2)))):
                return None
            elif (boff is None):
                return al_bool((not al_truthy(def_p)))
            else:
                imm12 = ((w >> 10) & 4095)
                sz = (16 if (al_truthy(v) and al_num_eq(opc, 2)) else al_wrap((1 << (((w >> 30) & 3) & 63))))
                d = al_wrap((boff + al_wrap((imm12 * sz))))
                return (al_bool((d < al_wrap((val + 8)))) and al_bool((al_wrap((d + sz)) > val)))
        else:
            return None

# Update tracked `(x16-off . x17-off)` offsets relative to `x29` after 32-bit AArch64 instruction `w` with `eff`.
def xa_dwl_a64_track_x1617(w, eff, x16o, x17o):
    k = head(eff)
    wm = (head(tail(eff)) if al_num_eq(k, 1) else (xa_dwl_a64_bit(head(tail(eff))) if al_num_eq(k, 2) else -1))
    n16 = (None if ((wm < 0) or (not al_num_eq((wm & 65536), 0))) else x16o)
    n17 = (None if ((wm < 0) or (not al_num_eq((wm & 131072), 0))) else x17o)
    hi9 = (w & 4286578688)
    is_add = al_bool(al_num_eq(hi9, 2432696320))
    is_sub = al_bool(al_num_eq(hi9, 3506438144))
    if (not (al_truthy(is_add) or al_truthy(is_sub))):
        return cons(n16, n17)
    else:
        rd = (w & 31)
        rn = ((w >> 5) & 31)
        if (not (al_num_eq(rd, 16) or al_num_eq(rd, 17))):
            return cons(n16, n17)
        else:
            base = (0 if al_num_eq(rn, 29) else (x16o if al_num_eq(rn, 16) else (x17o if al_num_eq(rn, 17) else None)))
            imm12 = ((w >> 10) & 4095)
            sh = ((w >> 22) & 1)
            mag = (al_wrap((imm12 << 12)) if al_num_eq(sh, 1) else imm12)
            nv = (None if (base is None) else (al_wrap((base + mag)) if al_truthy(is_add) else al_wrap((base - mag))))
            if al_num_eq(rd, 16):
                return cons(nv, n17)
            else:
                return cons(n16, nv)

# Bitmask of XMM registers written by x86-64 instruction `[i, end)` of `s`, or -1 when unknown/VEX.
def xa_dwl_fp_write_mask_x64(s, i, end):
    pf = xa_dwl_x64_pfx(s, i, end, None)
    oi = al_at(pf, 0)
    rex = al_at(pf, 1)
    f2f3 = al_at(pf, 2)
    if (oi >= end):
        return 0
    else:
        op = al_at(s, oi)
        if (al_num_eq(op, 196) or al_num_eq(op, 197)):
            return -1
        elif (not al_num_eq(op, 15)):
            return 0
        elif (al_wrap((oi + 2)) >= end):
            return 0
        else:
            op2 = al_at(s, al_wrap((oi + 1)))
            m = al_at(s, al_wrap((oi + 2)))
            reg = xa_dwl_reg(m, rex)
            mod3 = al_bool(al_num_eq((m >> 6), 3))
            if (al_num_eq(op2, 16) or
                ((op2 >= 18) and (op2 <= 22)) or
                al_num_eq(op2, 40) or
                al_num_eq(op2, 42) or
                ((op2 >= 81) and (op2 <= 95)) or
                al_num_eq(op2, 110) or
                al_num_eq(op2, 111) or
                (al_num_eq(op2, 126) and al_truthy(f2f3)) or
                al_num_eq(op2, 194) or
                al_num_eq(op2, 198) or
                ((op2 >= 208) and (op2 <= 213)) or
                ((op2 >= 216) and (op2 <= 255))):
                return xa_dwl_bit(reg)
            elif (al_num_eq(op2, 17) or al_num_eq(op2, 41) or al_num_eq(op2, 127) or al_num_eq(op2, 214)):
                if al_truthy(mod3):
                    return xa_dwl_bit(xa_dwl_rm(m, rex))
                else:
                    return 0
            elif al_num_eq(op2, 126):
                return 0
            elif (al_num_eq(op2, 46) or
                al_num_eq(op2, 47) or
                al_num_eq(op2, 44) or
                al_num_eq(op2, 45) or
                al_num_eq(op2, 80) or
                al_num_eq(op2, 197) or
                al_num_eq(op2, 215) or
                al_num_eq(op2, 5) or
                al_num_eq(op2, 11) or
                al_num_eq(op2, 31) or
                al_num_eq(op2, 49) or
                al_num_eq(op2, 162) or
                al_num_eq(op2, 163) or
                ((op2 >= 64) and (op2 <= 79)) or
                ((op2 >= 128) and (op2 <= 159)) or
                al_num_eq(op2, 164) or
                al_num_eq(op2, 165) or
                al_num_eq(op2, 171) or
                al_num_eq(op2, 172) or
                al_num_eq(op2, 173) or
                al_num_eq(op2, 175) or
                al_num_eq(op2, 179) or
                al_num_eq(op2, 182) or
                al_num_eq(op2, 183) or
                al_num_eq(op2, 184) or
                al_num_eq(op2, 186) or
                al_num_eq(op2, 187) or
                al_num_eq(op2, 188) or
                al_num_eq(op2, 189) or
                al_num_eq(op2, 190) or
                al_num_eq(op2, 191) or
                ((op2 >= 200) and (op2 <= 207))):
                return 0
            else:
                return -1

# Bitmask of AArch64 FP/SIMD registers `v0..v31` written by 32-bit instruction `w`, or -1 when unknown.
def xa_dwl_fp_write_mask_a64(w):
    op0 = ((w >> 25) & 15)
    if al_num_eq((op0 & 7), 7):
        if (al_num_eq((w & 4280351751), 505421824) or al_num_eq((w & 4280290304), 505414656)):
            return 0
        else:
            return al_wrap((1 << ((w & 31) & 63)))
    elif al_num_eq((op0 & 5), 4):
        if al_num_eq((w & 67108864), 0):
            return 0
        else:
            rt = (w & 31)
            rt2 = ((w >> 10) & 31)
            if al_num_eq((w & 973078528), 671088640):
                if (not al_num_eq((w & 4194304), 0)):
                    return (al_wrap((1 << (rt & 63))) | al_wrap((1 << (rt2 & 63))))
                else:
                    return 0
            elif (al_num_eq((w & 989855744), 939524096) or al_num_eq((w & 989855744), 956301312)):
                opc = ((w >> 22) & 3)
                if (al_num_eq(opc, 0) or al_num_eq(opc, 2)):
                    return 0
                else:
                    return al_wrap((1 << (rt & 63)))
            elif al_num_eq((w & 989855744), 402653184):
                return al_wrap((1 << (rt & 63)))
            else:
                return -1
    else:
        return 0

# Map each instruction's end offset `nxt` to its start offset `rel` across `[off, off + fnlen)`.
def xa_dwl_prev_map(s, off, fnlen, rel, m, a64):
    if (rel >= fnlen):
        return m
    else:
        pk = (
            xa_dwa_decode(s, al_wrap((off + rel)), al_wrap((off + fnlen)))
            if al_truthy(a64)
            else xa_dwc_decode(s, al_wrap((off + rel)), al_wrap((off + fnlen)))
        )
        if al_num_eq(pk, 0):
            return m
        else:
            nxt = al_wrap((rel + xa_dwc_pk_len(pk)))
            return xa_dwl_prev_map(s, off, fnlen, nxt, map_put(m, nxt, rel), a64)

# True when the single machine instruction `[i, end)` of `s` writes the register in `xloc` (`gpr`/`xmm`/`fpr`),
# or unconditionally true for `mem` locations.
def xa_dwl_inst_writes_loc_p(s, i, end, xloc, a64):
    tag = head(xloc)
    if al_eq(tag, sym("mem")):
        return True
    elif al_eq(tag, sym("gpr")):
        r = tail(xloc)
        bit = (xa_dwl_a64_bit(r) if al_truthy(a64) else xa_dwl_bit(r))
        eff = (xa_dwl_effect_a64(xa_dwa_word(s, i)) if al_truthy(a64) else xa_dwl_effect(s, i, end))
        k = head(eff)
        if al_num_eq(k, 1):
            return al_bool((not al_num_eq((head(tail(eff)) & bit), 0)))
        elif al_num_eq(k, 2):
            return al_bool(al_num_eq(head(tail(eff)), r))
        elif al_num_eq(k, 3):
            return (
                True
                if al_num_eq(r, 0)
                else (al_bool(al_num_eq(r, 1)) if al_truthy(a64) else al_bool(al_num_eq(r, 2)))
            )
        else:
            return None
    else:
        r = tail(xloc)
        w = (xa_dwa_word(s, i) if al_truthy(a64) else 0)
        eff = (xa_dwl_effect_a64(w) if al_truthy(a64) else xa_dwl_effect(s, i, end))
        fpm = (xa_dwl_fp_write_mask_a64(w) if al_truthy(a64) else xa_dwl_fp_write_mask_x64(s, i, end))
        if al_num_eq(head(eff), 3):
            return al_bool(al_num_eq(r, 0))
        elif (fpm < 0):
            return None
        else:
            return al_bool((not al_num_eq((fpm & al_wrap((1 << (r & 63)))), 0)))

# Collect sorted addresses of jump-table landing labels (`xjta_`/`xjtd_`/`xjtb_`) in `tbl` within `[lo, hi)`.
def xa_dwl_jt_addrs(lbls, tbl, lo, hi, acc):
    if (lbls is None):
        return xa_dwc_isort(acc)
    else:
        l = head(lbls)
        if (stringp(l) and
            (al_truthy(xa_dw_prefix_p(l, "xjta_")) or
                al_truthy(xa_dw_prefix_p(l, "xjtd_")) or
                al_truthy(xa_dw_prefix_p(l, "xjtb_")))):
            a = xa_dw_lbl_addr(tbl.get(l))
            return xa_dwl_jt_addrs(tail(lbls), tbl, lo, hi, (cons(a, acc) if (numberp(a) and (a >= lo) and (a < hi)) else acc))
        else:
            return xa_dwl_jt_addrs(tail(lbls), tbl, lo, hi, acc)

# Mark any jump-table landing addresses in `jts` falling within `[flo, fhi)` as internal branch targets in `tcnt`.
def xa_dwl_add_jt_targets(jts, flo, fhi, tcnt):
    if ((jts is None) or (head(jts) >= fhi)):
        return tcnt
    elif (head(jts) < flo):
        return xa_dwl_add_jt_targets(tail(jts), flo, fhi, tcnt)
    else:
        rel = al_wrap((head(jts) - flo))
        return xa_dwl_add_jt_targets(tail(jts), flo, fhi, map_put(tcnt, rel, al_wrap(((tcnt.get(rel) if (rel in tcnt) else 0) + 1))))

# Collect offsets immediately following no-fall-through instructions in decoded list `decs` of `[off, off+fnlen)`.
def xa_dwl_nofall_set(s, off, decs, m, a64):
    if (decs is None):
        return m
    else:
        d = head(decs)
        rel = head(d)
        pk = tail(d)
        nxt = al_wrap((rel + xa_dwc_pk_len(pk)))
        eff = (
            xa_dwl_effect_a64(xa_dwa_word(s, al_wrap((off + rel))))
            if al_truthy(a64)
            else xa_dwl_effect(s, al_wrap((off + rel)), al_wrap((off + nxt)))
        )
        return xa_dwl_nofall_set(s, off, tail(decs), (map_put(m, nxt, True) if al_num_eq(head(eff), 0) else m), a64)

# True when decoded instruction `pk` tears down or modifies the frame pointer (`rbp`/`x29`).
def xa_dwl_frame_teardown_p(pk, a64):
    kind = xa_dwc_pk_kind(pk)
    if al_truthy(a64):
        return (
            al_bool(al_num_eq(kind, 5)) or
            (
                al_bool(al_num_eq(kind, 6)) or
                (al_bool(al_num_eq(kind, 14)) or (al_bool(al_num_eq(kind, 15)) or al_bool(al_num_eq(kind, 20))))
            )
        )
    else:
        return (
            al_bool(al_num_eq(kind, 5)) or
            (
                al_bool(al_num_eq(kind, 6)) or
                (
                    al_bool(al_num_eq(kind, 7)) or
                    (
                        al_bool(al_num_eq(kind, 14)) or
                        (
                            al_bool(al_num_eq(kind, 15)) or
                            (
                                al_bool(al_num_eq(kind, 17)) or
                                (al_bool(al_num_eq(kind, 2)) and al_bool(al_num_eq(xa_dwc_pk_arg(pk), 5)))
                            )
                        )
                    )
                )
            )
        )

# Walk final machine code `[off + i, off + fnlen)` to find the sound end offset of a local variable at `xloc`,
# stopping at overwrites (GPR/FPR/frame-slot), calls, frame teardown, unknown ops, terminators, and branch targets.
def xa_dwl_local_end_off(s, off, fnlen, i, start_off, tcnt, xloc, x16o, x17o, a64):
    if ((i >= fnlen) or ((i > start_off) and mapp(tcnt) and (i in tcnt))):
        return i
    else:
        pk = (
            xa_dwa_decode(s, al_wrap((off + i)), al_wrap((off + fnlen)))
            if al_truthy(a64)
            else xa_dwc_decode(s, al_wrap((off + i)), al_wrap((off + fnlen)))
        )
        if al_num_eq(pk, 0):
            return i
        else:
            nxt = al_wrap((i + xa_dwc_pk_len(pk)))
            tag = head(xloc)
            w = (xa_dwa_word(s, al_wrap((off + i))) if al_truthy(a64) else 0)
            eff = (
                xa_dwl_effect_a64(w)
                if al_truthy(a64)
                else xa_dwl_effect(s, al_wrap((off + i)), al_wrap((off + nxt)))
            )
            k = head(eff)
            if al_eq(tag, sym("mem")):
                td = xa_dwl_frame_teardown_p(pk, a64)
                if (al_truthy(td) or al_num_eq(k, 4)):
                    return i
                elif al_num_eq(k, 0):
                    return nxt
                elif al_truthy((
                    xa_dwl_a64_fp_store_p(w, tail(xloc), x16o, x17o, None)
                    if al_truthy(a64)
                    else xa_dwl_x64_fp_store_p(s, al_wrap((off + i)), al_wrap((off + nxt)), tail(xloc), None)
                )):
                    return i
                else:
                    nx = (xa_dwl_a64_track_x1617(w, eff, x16o, x17o) if al_truthy(a64) else None)
                    return xa_dwl_local_end_off(s, off, fnlen, nxt, start_off, tcnt, xloc, (head(nx) if al_truthy(a64) else None), (tail(nx) if al_truthy(a64) else None), a64)
            elif al_num_eq(k, 4):
                return i
            elif al_num_eq(k, 0):
                return nxt
            elif al_eq(tag, sym("gpr")):
                r = tail(xloc)
                bit = (xa_dwl_a64_bit(r) if al_truthy(a64) else xa_dwl_bit(r))
                cs = xa_dws_cs_gpr_p(r, a64)
                if (al_num_eq(k, 3) and (not al_truthy(cs))):
                    return i
                elif (al_num_eq(k, 1) and (not al_num_eq((head(tail(eff)) & bit), 0))):
                    return i
                elif (al_num_eq(k, 2) and al_num_eq(head(tail(eff)), r)):
                    return i
                else:
                    return xa_dwl_local_end_off(s, off, fnlen, nxt, start_off, tcnt, xloc, x16o, x17o, a64)
            else:
                r = tail(xloc)
                cs_fp = ((al_bool((r >= 8)) and al_bool((r <= 15))) if al_truthy(a64) else None)
                fpm = (
                    xa_dwl_fp_write_mask_a64(w)
                    if al_truthy(a64)
                    else xa_dwl_fp_write_mask_x64(s, al_wrap((off + i)), al_wrap((off + nxt)))
                )
                if (al_num_eq(k, 3) and (not al_truthy(cs_fp))):
                    return i
                elif ((fpm < 0) or (not al_num_eq((fpm & al_wrap((1 << (r & 63)))), 0))):
                    return i
                else:
                    return xa_dwl_local_end_off(s, off, fnlen, nxt, start_off, tcnt, xloc, x16o, x17o, a64)

# Recover `(x16o . x17o)` offsets relative to `x29` from up to two straight-line AArch64 instructions before `rel`.
def xa_dwl_a64_prev_x1617(s, off, rel, tcnt, nofall, pmap):
    p1 = (
        pmap.get(rel)
        if (mapp(pmap) and
            (not (mapp(tcnt) and (rel in tcnt))) and
            (not (mapp(nofall) and (rel in nofall))))
        else None
    )
    if (not numberp(p1)):
        return cons(None, None)
    else:
        p2 = (
            pmap.get(p1)
            if ((not (mapp(tcnt) and (p1 in tcnt))) and (not (mapp(nofall) and (p1 in nofall))))
            else None
        )
        st0 = (
            (
                lambda w2:
                    xa_dwl_a64_track_x1617(w2, xa_dwl_effect_a64(w2), None, None)
            )(xa_dwa_word(s, al_wrap((off + p2))))
            if numberp(p2)
            else cons(None, None)
        )
        w1 = xa_dwa_word(s, al_wrap((off + p1)))
        return xa_dwl_a64_track_x1617(w1, xa_dwl_effect_a64(w1), head(st0), tail(st0))

# True when a proven straight-line store to frame slot `[fp + val, fp + val + 8)` precedes `cur` within `steps`
# instructions without crossing a branch target, call, frame teardown, or unknown instruction.
def xa_dwl_mem_written_p(s, off, fnlen, cur, soff, val, tcnt, nofall, pmap, a64, steps):
    if ((steps <= 0) or
        ((cur < soff) and ((mapp(tcnt) and (cur in tcnt)) or (mapp(nofall) and (cur in nofall))))):
        return None
    else:
        prel = (pmap.get(cur) if mapp(pmap) else None)
        if (not numberp(prel)):
            return None
        else:
            pk = (
                xa_dwa_decode(s, al_wrap((off + prel)), al_wrap((off + fnlen)))
                if al_truthy(a64)
                else xa_dwc_decode(s, al_wrap((off + prel)), al_wrap((off + fnlen)))
            )
            if (al_num_eq(pk, 0) or al_truthy(xa_dwl_frame_teardown_p(pk, a64))):
                return None
            else:
                w = (xa_dwa_word(s, al_wrap((off + prel))) if al_truthy(a64) else 0)
                eff = (
                    xa_dwl_effect_a64(w)
                    if al_truthy(a64)
                    else xa_dwl_effect(s, al_wrap((off + prel)), al_wrap((off + cur)))
                )
                k = head(eff)
                if (al_num_eq(k, 0) or al_num_eq(k, 3) or al_num_eq(k, 4)):
                    return None
                elif al_truthy((
                    (
                        lambda xo:
                            xa_dwl_a64_fp_store_p(w, val, head(xo), tail(xo), True)
                    )(xa_dwl_a64_prev_x1617(s, off, prel, tcnt, nofall, pmap))
                    if al_truthy(a64)
                    else xa_dwl_x64_fp_store_p(s, al_wrap((off + prel)), al_wrap((off + cur)), val, True)
                )):
                    return True
                else:
                    return xa_dwl_mem_written_p(s, off, fnlen, prel, soff, val, tcnt, nofall, pmap, a64, al_wrap((steps - 1)))

# Find the first label in `lbls` that has an entry in `m`, returning `(lbl . val)` or nil.
def xa_dwl_find_fn_entry(lbls, m):
    if ((lbls is None) or (not mapp(m))):
        return None
    elif (head(lbls) in m):
        return cons(head(lbls), m.get(head(lbls)))
    else:
        return xa_dwl_find_fn_entry(tail(lbls), m)

# Append one `.debug_loc` single-range list `(saddr, eaddr, expr)` at offset `pos`, returning `(bytes . relocs)`.
def xa_dwl_one_loclist(saddr, eaddr, expr, pos, rel1):
    bytes = xa_dw_join([xa_dw_u64(saddr), xa_dw_u64(eaddr), xa_dw_u16(al_len(expr)), expr, xa_dw_u64(0), xa_dw_u64(0)])
    rels = (None if (rel1 is None) else [cons(al_wrap((pos + 8)), rel1), cons(pos, rel1)])
    return cons(bytes, rels)

# Validate one local record `rec` at its `xdbg_vs_*` start address, verifying branch-target, no-fall-through, and
# preceding-instruction register/frame-slot write checks; returns `#(nm file line vty saddr eaddr expr nil)` or nil.
def xa_dwl_try_one_var(rec, fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64):
    idx = al_at(rec, 0)
    saddr = (fstarts.get(idx) if mapp(fstarts) else None)
    if ((not numberp(saddr)) or (saddr < flo) or (saddr >= fhi)):
        return None
    else:
        soff = al_wrap((saddr - flo))
        if ((mapp(tcnt) and (soff in tcnt)) or (mapp(nofall) and (soff in nofall))):
            return None
        else:
            xloc = al_at(rec, 5)
            off = al_wrap((flo - vb))
            fnlen = al_wrap((fhi - flo))
            prel = (pmap.get(soff) if mapp(pmap) else None)
            w_ok = (
                xa_dwl_mem_written_p(img, off, fnlen, soff, soff, tail(xloc), tcnt, nofall, pmap, a64, 4)
                if al_eq(head(xloc), sym("mem"))
                else (
                    xa_dwl_inst_writes_loc_p(img, al_wrap((off + prel)), al_wrap((off + soff)), xloc, a64)
                    if numberp(prel)
                    else None
                )
            )
            if (not al_truthy(w_ok)):
                return None
            else:
                eoff = xa_dwl_local_end_off(img, off, fnlen, soff, soff, tcnt, xloc, None, None, a64)
                eaddr = al_wrap((flo + eoff))
                expr = xa_dwl_local_expr(al_at(rec, 4), xloc, a64)
                if ((eaddr <= saddr) or (eaddr > fhi) or al_num_eq(al_len(expr), 0)):
                    return None
                else:
                    return [al_at(rec, 1), al_at(rec, 2), al_at(rec, 3), al_at(rec, 4), saddr, eaddr, expr, None]

# Collect raw local variable records for one function, falling back to the boxed `val` record (slot 7) if an
# unboxed candidate fails machine-byte verification.
def xa_dwl_collect_raw_vars(recs, fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64, acc):
    if (recs is None):
        return reverse(acc)
    else:
        rec = head(recs)
        hit0 = xa_dwl_try_one_var(rec, fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64)
        fb = (al_at(rec, 7) if ((hit0 is None) and (al_len(rec) > 7)) else None)
        hit = (hit0 if (not (hit0 is None)) else (xa_dwl_try_one_var(fb, fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64) if vecp(fb) else None))
        return xa_dwl_collect_raw_vars(tail(recs), fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64, (acc if (hit is None) else cons(hit, acc)))

# Clip any earlier local record in `done` with the same name as `nm` that overlaps `[inner-s, inner-e)`.
def xa_dwl_clip_outer(done, nm, inner_s, inner_e, acc):
    if (done is None):
        return reverse(acc)
    else:
        it = head(done)
        if (al_equal(al_at(it, 0), nm) and (al_at(it, 4) < inner_e) and (al_at(it, 5) > inner_s)):
            return xa_dwl_clip_outer(tail(done), nm, inner_s, inner_e, (cons(
                [
                    al_at(it, 0),
                    al_at(it, 1),
                    al_at(it, 2),
                    al_at(it, 3),
                    al_at(it, 4),
                    inner_s,
                    al_at(it, 6),
                    al_at(it, 7)
                ],
                acc
            ) if (al_at(it, 4) < inner_s) else (cons(
                [
                    al_at(it, 0),
                    al_at(it, 1),
                    al_at(it, 2),
                    al_at(it, 3),
                    inner_e,
                    al_at(it, 5),
                    al_at(it, 6),
                    al_at(it, 7)
                ],
                acc
            ) if (al_at(it, 5) > inner_e) else acc)))
        else:
            return xa_dwl_clip_outer(tail(done), nm, inner_s, inner_e, cons(it, acc))

# Resolve shadowed `let` bindings in `raws`: mark each shadowed inner binding for `DW_TAG_lexical_block` and clip
# any overlapping earlier binding of the same name while preserving disjoint sibling-branch bindings.
def xa_dwl_resolve_shadows(raws, seen, done):
    if (raws is None):
        return done
    else:
        it = head(raws)
        nm = al_at(it, 0)
        if (nm in seen):
            done1 = xa_dwl_clip_outer(done, nm, al_at(it, 4), al_at(it, 5), None)
            nit = [
                al_at(it, 0),
                al_at(it, 1),
                al_at(it, 2),
                al_at(it, 3),
                al_at(it, 4),
                al_at(it, 5),
                al_at(it, 6),
                True
            ]
            return xa_dwl_resolve_shadows(tail(raws), seen, append(done1, [nit]))
        else:
            return xa_dwl_resolve_shadows(tail(raws), map_put(seen, nm, True), append(done, [it]))

# Emit `.debug_loc` entries for shadow-resolved local records, producing
# `#(nm file line vty loc-off expr-or-nil block-p saddr eaddr)`: `(entries pos loc rels)`.
def xa_dwl_emit_var_locs(items, pos, loc, rels, rel1, acc):
    if (items is None):
        return [reverse(acc), pos, loc, rels]
    else:
        it = head(items)
        saddr = al_at(it, 4)
        eaddr = al_at(it, 5)
        ll = xa_dwl_one_loclist(saddr, eaddr, al_at(it, 6), pos, rel1)
        return xa_dwl_emit_var_locs(tail(items), al_wrap((pos + al_len(head(ll)))), cons(head(ll), loc), append(tail(ll), rels), rel1, cons(
            [al_at(it, 0), al_at(it, 1), al_at(it, 2), al_at(it, 3), pos, None, al_at(it, 7), saddr, eaddr],
            acc
        ))

# Build `DW_TAG_variable` entries for one function's resolved locals using branch-target, no-fall-through, and
# preceding-instruction write guards. Fails closed (drops locals) when instruction decoding fails.
def xa_dwl_fn_vars(recs, fstarts, flo, fhi, img, vb, pos, loc, rels, a64, rel1, jts, acc):
    off = al_wrap((flo - vb))
    fnlen = al_wrap((fhi - flo))
    dec = xa_dwc_fn_decode(img, off, al_wrap((off + fnlen)), off, None, a64)
    if (not al_truthy(head(dec))):
        return [None, pos, loc, rels]
    else:
        decs = reverse(tail(dec))
        tcnt0 = xa_dwl_target_counts(xa_dwc_fn_targets(decs, fnlen, None, a64), {})
        tcnt = xa_dwl_add_jt_targets(jts, flo, fhi, tcnt0)
        nofall = xa_dwl_nofall_set(img, off, decs, {}, a64)
        pmap = xa_dwl_prev_map(img, off, fnlen, 0, {}, a64)
        raws = xa_dwl_collect_raw_vars(recs, fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64, None)
        resolved = xa_dwl_resolve_shadows(raws, {}, None)
        return xa_dwl_emit_var_locs(resolved, pos, loc, rels, rel1, acc)

# Parameter location-list relocations for Mach-O 64 (`rel1` non-nil) across ranges `rs` starting at `pos`.
def xa_dwl_param_loc_rels(rs, pos, rel1, a64, ptr_p, acc):
    if ((rs is None) or (rel1 is None)):
        return acc
    else:
        r = head(rs)
        e = xa_dwl_home_expr(nth(2, r), a64, ptr_p)
        esz = al_wrap((18 + al_len(e)))
        return xa_dwl_param_loc_rels(tail(rs), al_wrap((pos + esz)), rel1, a64, ptr_p, cons(cons(al_wrap((pos + 8)), rel1), cons(cons(pos, rel1), acc)))

# Normalize a type-table parameter type into a DWARF type-map key (`"struct:<name>"`, `"data:<name>"`, or `"val"`).
def xa_dwl_param_type_key(ty):
    if stringp(ty):
        s = string_downcase(ty)
        if (al_truthy(xa_dw_prefix_p(s, "struct:")) or al_truthy(xa_dw_prefix_p(s, "data:"))):
            return s
        else:
            return "val"
    elif symbolp(ty):
        return xa_dwl_param_type_key(symbol_to_string(ty))
    elif pairp(ty):
        return xa_dwl_param_type_key(head(ty))
    else:
        return "val"

# Parameter type-key list for function `name` from `ftypes` (nil when unavailable).
def xa_dwl_fn_ptypes(name, ftypes):
    hit = (None if (ftypes is None) else xa_sb_get(name, ftypes))
    if (pairp(hit) and pairp(tail(hit)) and pairp(head(tail(hit)))):
        return head(tail(hit))
    else:
        return None

# Like `xa-dwl-fn-params`, also collecting Mach-O 64 `rel1` relocations on `.debug_loc` range entries and
# carrying per-parameter type keys `(list name loc-off-or-nil ty-key)`.
def xa_dwl_fn_params_rel(names, ptys, ranges, base, pos, loc, rels, acc, a64, rel1):
    if (names is None):
        return [reverse(acc), pos, loc, rels]
    else:
        rs = (head(ranges) if pairp(ranges) else None)
        tk = (xa_dwl_param_type_key(head(ptys)) if pairp(ptys) else "val")
        pt1 = (tail(ptys) if pairp(ptys) else None)
        if (rs is None):
            return xa_dwl_fn_params_rel(tail(names), pt1, (tail(ranges) if pairp(ranges) else None), base, pos, loc, rels, cons([head(names), None, tk], acc), a64, rel1)
        else:
            ptr_p = xa_dwl_ptr_type_p(tk)
            ll = xa_dwl_loclist(rs, base, None, a64, ptr_p)
            pr = xa_dwl_param_loc_rels(rs, pos, rel1, a64, ptr_p, rels)
            return xa_dwl_fn_params_rel(tail(names), pt1, tail(ranges), base, al_wrap((pos + al_len(ll))), cons(ll, loc), pr, cons([head(names), pos, tk], acc), a64, rel1)

# Compute both formal parameters and local variables for all user records `fs`:
# returns `#(param-map var-map debug-loc-bytes loc-rels)`.
def xa_dwl_cu_all(fs, funs, ftypes, img, vb, fn_locals_map, var_starts, jts, a64, rel1, pm, vm, pos, loc, rels):
    if (fs is None):
        return [pm, vm, xa_dw_join(reverse(loc)), rels]
    else:
        f = head(fs)
        flo = al_at(f, 0)
        fhi = al_at(f, 1)
        jts1 = xa_dws_skip_below(jts, flo)
        rec = (
            xa_sb_get_val(al_at(f, 2), funs)
            if ((not (funs is None)) and
                al_truthy(al_at(f, 3)) and
                al_num_eq(al_at(f, 6), 0) and
                (not al_truthy(xa_dwl_f64_fn_p(al_at(f, 2), ftypes))))
            else None
        )
        pnames = (None if (rec is None) else xa_dwl_params(rec))
        ptys = (None if (pnames is None) else xa_dwl_fn_ptypes(al_at(f, 2), ftypes))
        im = (cons(0, 0) if (pnames is None) else xa_dwl_fn_inv(al_at(f, 2), rec, pnames))
        pr = (
            [None, pos, loc, rels]
            if (pnames is None)
            else xa_dwl_fn_params_rel(pnames, ptys, xa_dwl_fn_locs_jt_inv(img, al_wrap((flo - vb)), al_wrap((fhi - flo)), al_len(pnames), a64, xa_dwl_jt_rel_list(jts1, flo, fhi, None), head(im), tail(im)), flo, pos, loc, rels, None, a64, rel1)
        )
        pm1 = (pm if (nth(0, pr) is None) else map_put(pm, flo, nth(0, pr)))
        lhit = (
            xa_dwl_find_fn_entry(al_at(f, 7), fn_locals_map)
            if (al_truthy(al_at(f, 3)) and mapp(fn_locals_map))
            else None
        )
        vr = (
            [None, nth(1, pr), nth(2, pr), nth(3, pr)]
            if (lhit is None)
            else xa_dwl_fn_vars(tail(lhit), (var_starts.get(head(lhit)) if mapp(var_starts) else None), flo, fhi, img, vb, nth(1, pr), nth(2, pr), nth(3, pr), a64, rel1, jts1, None)
        )
        vm1 = (vm if (nth(0, vr) is None) else map_put(vm, flo, nth(0, vr)))
        return xa_dwl_cu_all(tail(fs), funs, ftypes, img, vb, fn_locals_map, var_starts, jts1, a64, rel1, pm1, vm1, nth(1, vr), nth(2, vr), nth(3, vr))

