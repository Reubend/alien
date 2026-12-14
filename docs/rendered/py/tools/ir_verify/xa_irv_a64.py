# [Alien pure view (python) | 135 fns, 0 structs | 4 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Return true when `x` is a fixnum integer (not a float or BigInt).
# local
def xav_a64_fx_p(x) -> bool:
    return fixnump(x)

# Return true when `r` is a valid AArch64 register index in `0..31`.
# local
def xav_a64_reg31_p(r) -> bool:
    return ((al_bool((r >= 0)) and al_bool((r <= 31))) if al_truthy(fixnump(r)) else None)

# Return true when `r` is a valid non-SP/XZR GPR index in `0..30`.
# local
def xav_a64_gpr30_p(r) -> bool:
    return ((al_bool((r >= 0)) and al_bool((r <= 30))) if al_truthy(fixnump(r)) else None)

# Return true when `cc` is a valid ARMv8 condition code string.
# local
def xav_a64_cc_p(cc) -> bool:
    return (
        stringp(cc) and
        (
            al_equal(cc, "eq") or
            (
                al_equal(cc, "e") or
                (
                    al_equal(cc, "ne") or
                    (
                        al_equal(cc, "cs") or
                        (
                            al_equal(cc, "hs") or
                            (
                                al_equal(cc, "ae") or
                                (
                                    al_equal(cc, "cc") or
                                    (
                                        al_equal(cc, "lo") or
                                        (
                                            al_equal(cc, "b") or
                                            (
                                                al_equal(cc, "mi") or
                                                (
                                                    al_equal(cc, "s") or
                                                    (
                                                        al_equal(cc, "pl") or
                                                        (
                                                            al_equal(cc, "ns") or
                                                            (
                                                                al_equal(cc, "vs") or
                                                                (
                                                                    al_equal(cc, "o") or
                                                                    (
                                                                        al_equal(cc, "vc") or
                                                                        (
                                                                            al_equal(cc, "no") or
                                                                            (
                                                                                al_equal(cc, "hi") or
                                                                                (
                                                                                    al_equal(cc, "a") or
                                                                                    (
                                                                                        al_equal(cc, "ls") or
                                                                                        (
                                                                                            al_equal(cc, "be") or
                                                                                            (
                                                                                                al_equal(cc, "ge") or
                                                                                                (
                                                                                                    al_equal(cc, "lt") or
                                                                                                    (
                                                                                                        al_equal(cc, "l") or
                                                                                                        (al_equal(cc, "gt") or (al_equal(cc, "g") or (al_equal(cc, "le") or al_equal(cc, "al"))))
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

# Return true when `op` is a forbidden privileged, exception, system-register, PAC/BTI, or cache-maintenance mnemonic.
def xav_a64_priv_op_p(op) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("svc")) or al_equal(__xar_case_k, sym("hvc")) or al_equal(__xar_case_k, sym("smc")) or al_equal(__xar_case_k, sym("eret")) or al_equal(__xar_case_k, sym("wfi")) or al_equal(__xar_case_k, sym("msr")) or al_equal(__xar_case_k, sym("mrs")) or al_equal(__xar_case_k, sym("msr-tpidr")) or al_equal(__xar_case_k, sym("mrs-tpidr")) or al_equal(__xar_case_k, sym("mrs-ctr-el0")) or al_equal(__xar_case_k, sym("mrs-cntvct")) or al_equal(__xar_case_k, sym("mrs-sysreg")) or al_equal(__xar_case_k, sym("msr-sysreg")) or al_equal(__xar_case_k, sym("dc-cvau")) or al_equal(__xar_case_k, sym("dc-zva")) or al_equal(__xar_case_k, sym("dc-civac")) or al_equal(__xar_case_k, sym("dc-cvac")) or al_equal(__xar_case_k, sym("dc-ivac")) or al_equal(__xar_case_k, sym("ic-ivau")) or al_equal(__xar_case_k, sym("ic-iallu")) or al_equal(__xar_case_k, sym("sys")) or al_equal(__xar_case_k, sym("sysl")) or al_equal(__xar_case_k, sym("at")) or al_equal(__xar_case_k, sym("tlbi")) or al_equal(__xar_case_k, sym("tlbi-aside1is")) or al_equal(__xar_case_k, sym("tlbi-vae1is")) or al_equal(__xar_case_k, sym("msr-daifset")) or al_equal(__xar_case_k, sym("msr-daifclr")) or al_equal(__xar_case_k, sym("paciasp")) or al_equal(__xar_case_k, sym("autiasp")) or al_equal(__xar_case_k, sym("pacibsp")) or al_equal(__xar_case_k, sym("autibsp")) or al_equal(__xar_case_k, sym("pacia")) or al_equal(__xar_case_k, sym("autia")) or al_equal(__xar_case_k, sym("pacib")) or al_equal(__xar_case_k, sym("autib")) or al_equal(__xar_case_k, sym("bti")) or al_equal(__xar_case_k, sym("retaa")) or al_equal(__xar_case_k, sym("retab")) or al_equal(__xar_case_k, sym("braa")) or al_equal(__xar_case_k, sym("brab")) or al_equal(__xar_case_k, sym("blraa")) or al_equal(__xar_case_k, sym("blrab")) or al_equal(__xar_case_k, sym("xpaclri")):
        return True
    else:
        return None

# Return true when `arr` is an encodable NEON arrangement for vector opcode `op`.
# local
def xav_a64_v_arr_p(op, arr) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("v-fmls")):
        return (al_eq(arr, sym("s4")) or al_eq(arr, sym("d2")))
    elif al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fsqrt")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")):
        return (al_eq(arr, sym("s2")) or (al_eq(arr, sym("s4")) or al_eq(arr, sym("d2"))))
    elif al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")):
        return (
            al_eq(arr, sym("b8")) or
            (
                al_eq(arr, sym("b16")) or
                (
                    al_eq(arr, sym("h4")) or
                    (al_eq(arr, sym("h8")) or (al_eq(arr, sym("s2")) or al_eq(arr, sym("s4"))))
                )
            )
        )
    elif al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")):
        return (
            al_eq(arr, sym("b8")) or
            (
                al_eq(arr, sym("b16")) or
                (al_eq(arr, sym("h4")) or (al_eq(arr, sym("h8")) or al_eq(arr, sym("s4"))))
            )
        )
    elif al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")) or al_equal(__xar_case_k, sym("v-eor")) or al_equal(__xar_case_k, sym("v-bsl")):
        return (al_eq(arr, sym("b8")) or al_eq(arr, sym("b16")))
    else:
        return (
            al_eq(arr, sym("b8")) or
            (
                al_eq(arr, sym("b16")) or
                (
                    al_eq(arr, sym("h4")) or
                    (
                        al_eq(arr, sym("h8")) or
                        (al_eq(arr, sym("s2")) or (al_eq(arr, sym("s4")) or al_eq(arr, sym("d2"))))
                    )
                )
            )
        )

# Return the element bit-width for a NEON arrangement symbol, or 0 if invalid.
# local
def xav_a64_v_ebits(arr) -> int:
    __xar_case_k = arr
    if al_equal(__xar_case_k, sym("b8")) or al_equal(__xar_case_k, sym("b16")):
        return 8
    elif al_equal(__xar_case_k, sym("h4")) or al_equal(__xar_case_k, sym("h8")):
        return 16
    elif al_equal(__xar_case_k, sym("s2")) or al_equal(__xar_case_k, sym("s4")):
        return 32
    elif al_equal(__xar_case_k, sym("d2")):
        return 64
    else:
        return 0

# Return true when `idx` is a valid lane index for `ebits`-bit elements inside a 128-bit NEON register.
# local
def xav_a64_v_lane_p(ebits: int, idx) -> bool:
    return (
        (
            al_bool((idx >= 0)) and
            al_bool((idx <= (lambda __xar_k: (15 if al_equal(__xar_k, 8) else (7 if al_equal(__xar_k, 16) else (3 if al_equal(__xar_k, 32) else (1 if al_equal(__xar_k, 64) else -1)))))(ebits)))
        )
        if al_truthy(fixnump(idx))
        else None
    )

# Return scaled byte alignment for a scaled AArch64 load/store mnemonic.
# local
def xav_a64_mem_scale(op) -> int:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("str-d")):
        return 8
    elif al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("str-s")):
        return 4
    elif al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("ldrsh-x")):
        return 2
    elif al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("str-q")):
        return 16
    else:
        return 1

# Validate operands for AArch64 instruction group 1 (ALU, bitfield, select, scalar/vector memory).
# local
def xav_a64_chk_inst_g1(ins: list[Any], fn_name: str, idx: int, op) -> str:
    n = xav_list_len(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("lbl")):
        l = xav_i1(ins)
        if (not (al_num_eq(n, 2) and (not (l is None)))):
            return (fn_name + "@" + str(idx) + ": invalid lbl")
        elif al_truthy(fixnump(l)):
            return ""
        elif (not stringp(l)):
            return (fn_name + "@" + str(idx) + ": invalid lbl")
        elif (al_equal(l, fn_name) and (al_num_eq(idx, 0) or al_num_eq(idx, 1))):
            return ""
        elif (al_truthy(xav_a64_local_lbl_p(l)) and
            (not al_truthy(xav_amir_rt_reserved_lbl_p(l))) and
            (not al_truthy(xav_str_contains_p(l, "#")))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": forbidden AArch64 label definition outside local code namespaces: " + l)
    elif al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("movn")):
        if (al_num_eq(n, 4) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_fx_p(xav_i2(ins))) and
            (xav_i2(ins) >= 0) and
            (xav_i2(ins) <= 65535) and
            al_truthy(xav_a64_fx_p(xav_i3(ins))) and
            (xav_i3(ins) >= 0) and
            (xav_i3(ins) <= 3)):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid movw operand")
    elif al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("scvtf-dx")) or al_equal(__xar_case_k, sym("fcvtzs-xd")) or al_equal(__xar_case_k, sym("fsqrt-s")) or al_equal(__xar_case_k, sym("fmov-ss")) or al_equal(__xar_case_k, sym("fmov-sx")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")) or al_equal(__xar_case_k, sym("fcvt-sh")) or al_equal(__xar_case_k, sym("fcvt-hs")) or al_equal(__xar_case_k, sym("cnt-8b")) or al_equal(__xar_case_k, sym("addv-8b")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("stlr-b")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("ldaxr-b")) or al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("fcmp-s")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-sp")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("tst-r")):
        if (al_num_eq(n, 3) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins)))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid 2-reg operand")
    elif al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")):
        if (al_num_eq(n, 4) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i3(ins))) and
            (not al_num_eq(xav_i1(ins), xav_i2(ins))) and
            (not al_num_eq(xav_i1(ins), xav_i3(ins)))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid stlxr operand")
    elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")) or al_equal(__xar_case_k, sym("crc32cb")) or al_equal(__xar_case_k, sym("crc32ch")) or al_equal(__xar_case_k, sym("crc32cw")) or al_equal(__xar_case_k, sym("crc32cx")) or al_equal(__xar_case_k, sym("v-sha1c")) or al_equal(__xar_case_k, sym("v-sha1p")) or al_equal(__xar_case_k, sym("v-sha1m")) or al_equal(__xar_case_k, sym("v-sha1su0")) or al_equal(__xar_case_k, sym("v-sha256h")) or al_equal(__xar_case_k, sym("v-sha256h2")) or al_equal(__xar_case_k, sym("v-sha256su1")) or al_equal(__xar_case_k, sym("v-smull-h8")) or al_equal(__xar_case_k, sym("v-smull2-h8")) or al_equal(__xar_case_k, sym("v-smull-s4")) or al_equal(__xar_case_k, sym("v-smull2-s4")) or al_equal(__xar_case_k, sym("v-addp-s4")) or al_equal(__xar_case_k, sym("v-sdot-s4")) or al_equal(__xar_case_k, sym("v-zip1-d")) or al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")) or al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
        if (al_num_eq(n, 4) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i3(ins)))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid 3-reg operand")
    elif al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")):
        if (al_num_eq(n, 5) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i3(ins))) and
            al_truthy(xav_a64_fx_p(xav_i4(ins))) and
            (xav_i4(ins) >= 0) and
            (xav_i4(ins) <= 63)):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid shifted 3-reg operand")
    elif al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")):
        if (al_num_eq(n, 4) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_fx_p(xav_i3(ins))) and
            (xav_i3(ins) >= 0) and
            (xav_i3(ins) <= 63)):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid shifted cmp/tst operand")
    elif al_equal(__xar_case_k, sym("msub")) or al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fmsub-s")):
        if (al_num_eq(n, 5) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i3(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i4(ins)))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid 4-reg operand")
    elif al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("subs-i12")):
        if (al_num_eq(n, 4) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_fx_p(xav_i3(ins))) and
            (xav_i3(ins) >= 0) and
            (xav_i3(ins) <= 4095)):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid imm12 operand")
    elif al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmn-i12")):
        if (al_num_eq(n, 3) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_fx_p(xav_i2(ins))) and
            (xav_i2(ins) >= 0) and
            (xav_i2(ins) <= 4095)):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid cmp-i operand")
    elif al_equal(__xar_case_k, sym("ccmp-i")):
        if (al_num_eq(n, 5) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_fx_p(xav_i2(ins))) and
            (xav_i2(ins) >= 0) and
            (xav_i2(ins) <= 31) and
            al_truthy(xav_a64_fx_p(xav_i3(ins))) and
            (xav_i3(ins) >= 0) and
            (xav_i3(ins) <= 15) and
            al_truthy(xav_a64_cc_p(xav_i4(ins)))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid ccmp-i operand")
    elif al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")):
        lim = (31 if al_eq(op, sym("ror-i32")) else 63)
        if (al_num_eq(n, 4) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_fx_p(xav_i3(ins))) and
            (xav_i3(ins) >= 0) and
            (xav_i3(ins) <= lim)):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid rotate operand")
    elif al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm0")):
        if (al_num_eq(n, 5) and
            al_truthy(xav_a64_gpr30_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_fx_p(xav_i3(ins))) and
            (xav_i3(ins) >= 0) and
            (xav_i3(ins) <= 63) and
            al_truthy(xav_a64_fx_p(xav_i4(ins))) and
            (xav_i4(ins) >= 0) and
            (xav_i4(ins) <= 63)):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid logical bitmask operand (rd=31 writes sp)")
    elif al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")):
        if (al_num_eq(n, 5) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_fx_p(xav_i3(ins))) and
            (xav_i3(ins) >= 0) and
            (xav_i3(ins) <= 63) and
            al_truthy(xav_a64_fx_p(xav_i4(ins))) and
            (xav_i4(ins) >= 0) and
            (xav_i4(ins) <= 63)):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid bitfield operand")
    elif al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")):
        if (al_num_eq(n, 4) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_fx_p(xav_i2(ins))) and
            (xav_i2(ins) >= 0) and
            (xav_i2(ins) <= 63) and
            al_truthy(xav_a64_fx_p(xav_i3(ins))) and
            (xav_i3(ins) >= 0) and
            (xav_i3(ins) <= 63)):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid tst-bm operand")
    elif al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("fcsel-d")):
        if (al_num_eq(n, 5) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i3(ins))) and
            al_truthy(xav_a64_cc_p(xav_i4(ins)))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid csel operand")
    elif al_equal(__xar_case_k, sym("cset")):
        if (al_num_eq(n, 3) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_cc_p(xav_i2(ins)))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid cset operand")
    else:
        return xav_a64_chk_inst_g2(ins, fn_name, idx, op, n)

# Validate operands for AArch64 instruction group 2 (loads/stores, pairs, branches, barriers, NEON).
# local
def xav_a64_chk_inst_g2(ins: list[Any], fn_name: str, idx: int, op, n: int) -> str:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("stur-q")):
        if (al_num_eq(n, 4) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_fx_p(xav_i3(ins))) and
            (xav_i3(ins) >= -256) and
            (xav_i3(ins) <= 255)):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid unscaled mem simm9 operand")
    elif al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("str-q")):
        sc = xav_a64_mem_scale(op)
        if (al_num_eq(n, 4) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_fx_p(xav_i3(ins))) and
            (xav_i3(ins) >= 0) and
            (xav_i3(ins) <= al_wrap((4095 * sc))) and
            al_num_eq((xav_i3(ins) % sc), 0)):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid scaled mem operand")
    elif al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-rq")):
        if (al_num_eq(n, 5) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i3(ins))) and
            al_truthy(xav_a64_fx_p(xav_i4(ins))) and
            (al_num_eq(xav_i4(ins), 0) or al_num_eq(xav_i4(ins), 1))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid reg-offset mem operand")
    elif al_equal(__xar_case_k, sym("stp-pre")):
        if (not (al_num_eq(n, 5) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i3(ins))) and
            al_truthy(xav_a64_fx_p(xav_i4(ins))) and
            (xav_i4(ins) >= -64) and
            (xav_i4(ins) <= 63))):
            return (fn_name + "@" + str(idx) + ": invalid stp-pre operand")
        elif (not al_num_eq(xav_i3(ins), 31)):
            return (fn_name + "@" + str(idx) + ": forbidden stp-pre writeback on non-sp base x" + str(xav_i3(ins)))
        else:
            return ""
    elif al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")):
        if (al_num_eq(n, 5) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i3(ins))) and
            al_truthy(xav_a64_fx_p(xav_i4(ins))) and
            (xav_i4(ins) >= -64) and
            (xav_i4(ins) <= 63)):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid stp pair operand")
    elif al_equal(__xar_case_k, sym("ldp-post")):
        if (not (al_num_eq(n, 5) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            (not al_num_eq(xav_i1(ins), xav_i2(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i3(ins))) and
            al_truthy(xav_a64_fx_p(xav_i4(ins))) and
            (xav_i4(ins) >= -64) and
            (xav_i4(ins) <= 63))):
            return (fn_name + "@" + str(idx) + ": invalid ldp-post operand")
        elif (not al_num_eq(xav_i3(ins), 31)):
            return (fn_name + "@" + str(idx) + ": forbidden ldp-post writeback on non-sp base x" + str(xav_i3(ins)))
        else:
            return ""
    elif al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("ldp-q-off")):
        if (al_num_eq(n, 5) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            (not al_num_eq(xav_i1(ins), xav_i2(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i3(ins))) and
            al_truthy(xav_a64_fx_p(xav_i4(ins))) and
            (xav_i4(ins) >= -64) and
            (xav_i4(ins) <= 63)):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid ldp pair operand")
    elif al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("bl")):
        if (al_num_eq(n, 2) and (not (xav_i1(ins) is None))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": missing branch target")
    elif al_equal(__xar_case_k, sym("bcond")):
        if (al_num_eq(n, 3) and al_truthy(xav_a64_cc_p(xav_i1(ins))) and (not (xav_i2(ins) is None))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid bcond operand")
    elif al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")):
        if (al_num_eq(n, 3) and al_truthy(xav_a64_gpr30_p(xav_i1(ins))) and (not (xav_i2(ins) is None))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid cbz/cbnz operand")
    elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")):
        if (al_num_eq(n, 4) and
            al_truthy(xav_a64_gpr30_p(xav_i1(ins))) and
            al_truthy(xav_a64_fx_p(xav_i2(ins))) and
            (xav_i2(ins) >= 0) and
            (xav_i2(ins) <= 63) and
            (not (xav_i3(ins) is None))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid tbz/tbnz operand")
    elif al_equal(__xar_case_k, sym("adr-lbl")):
        if (al_num_eq(n, 3) and al_truthy(xav_a64_reg31_p(xav_i1(ins))) and (not (xav_i2(ins) is None))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid adr-lbl operand")
    elif al_equal(__xar_case_k, sym("adr-lbl-add")):
        if (al_num_eq(n, 4) and
            al_truthy(xav_a64_gpr30_p(xav_i1(ins))) and
            (not (xav_i2(ins) is None)) and
            al_truthy(xav_a64_fx_p(xav_i3(ins))) and
            (xav_i3(ins) >= 0) and
            (xav_i3(ins) <= 7)):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid adr-lbl-add operand")
    elif al_equal(__xar_case_k, sym("adr-ldr-x")):
        if (al_num_eq(n, 3) and al_truthy(xav_a64_gpr30_p(xav_i1(ins))) and (not (xav_i2(ins) is None))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid adr-ldr-x operand")
    elif al_equal(__xar_case_k, sym("adr-str-x")):
        if (al_num_eq(n, 4) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_gpr30_p(xav_i2(ins))) and
            (not al_num_eq(xav_i1(ins), xav_i2(ins))) and
            (not (xav_i3(ins) is None))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid adr-str-x operand")
    elif al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("blr")):
        if (al_num_eq(n, 2) and al_truthy(xav_a64_gpr30_p(xav_i1(ins)))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid indirect branch operand")
    elif al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("dmb-ish")) or al_equal(__xar_case_k, sym("dmb-ishld")) or al_equal(__xar_case_k, sym("dmb-oshld")) or al_equal(__xar_case_k, sym("dmb-osh")) or al_equal(__xar_case_k, sym("dsb-ish")) or al_equal(__xar_case_k, sym("dsb-ishst")) or al_equal(__xar_case_k, sym("dsb-sy")) or al_equal(__xar_case_k, sym("isb")) or al_equal(__xar_case_k, sym("yield")) or al_equal(__xar_case_k, sym("clrex")):
        if al_num_eq(n, 1):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": unexpected operand on nullary op")
    elif al_equal(__xar_case_k, sym("align32")):
        if (al_num_eq(n, 1) and al_num_eq(idx, 0)):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": align32 is only allowed at function entry (index 0)")
    elif al_equal(__xar_case_k, sym("brk")):
        if (al_num_eq(n, 2) and al_truthy(xav_a64_fx_p(xav_i1(ins))) and al_num_eq(xav_i1(ins), 0)):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid brk immediate")
    elif al_equal(__xar_case_k, sym("v-add")) or al_equal(__xar_case_k, sym("v-sub")) or al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")) or al_equal(__xar_case_k, sym("v-cmeq")) or al_equal(__xar_case_k, sym("v-cmgt")) or al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fmls")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")) or al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")) or al_equal(__xar_case_k, sym("v-bsl")):
        if (al_num_eq(n, 5) and
            al_truthy(xav_a64_v_arr_p(op, xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i3(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i4(ins)))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid NEON 3-reg operand")
    elif al_equal(__xar_case_k, sym("v-eor")):
        if ((al_num_eq(n, 5) and
                al_truthy(xav_a64_v_arr_p(op, xav_i1(ins))) and
                al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
                al_truthy(xav_a64_reg31_p(xav_i3(ins))) and
                al_truthy(xav_a64_reg31_p(xav_i4(ins)))) or
            (al_num_eq(n, 4) and
                al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
                al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
                al_truthy(xav_a64_reg31_p(xav_i3(ins))))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid NEON v-eor operand")
    elif al_equal(__xar_case_k, sym("v-mov")) or al_equal(__xar_case_k, sym("v-fcvtl")) or al_equal(__xar_case_k, sym("v-fcvtl2")) or al_equal(__xar_case_k, sym("v-fcvtl-h")) or al_equal(__xar_case_k, sym("v-fcvtl2-h")) or al_equal(__xar_case_k, sym("v-fcvtn-h")) or al_equal(__xar_case_k, sym("v-fcvtn2-h")) or al_equal(__xar_case_k, sym("v-sxtl")) or al_equal(__xar_case_k, sym("v-addp-d")) or al_equal(__xar_case_k, sym("v-faddp-d")) or al_equal(__xar_case_k, sym("v-rev32")) or al_equal(__xar_case_k, sym("v-sha1h")) or al_equal(__xar_case_k, sym("v-sha1su1")) or al_equal(__xar_case_k, sym("v-sha256su0")) or al_equal(__xar_case_k, sym("v-saddlp-s4")):
        if (al_num_eq(n, 3) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins)))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid NEON 2-reg operand")
    elif al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")) or al_equal(__xar_case_k, sym("v-dup-gpr")) or al_equal(__xar_case_k, sym("v-fsqrt")):
        if (al_num_eq(n, 4) and
            al_truthy(xav_a64_v_arr_p(op, xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i3(ins)))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid NEON 2-reg-arr operand")
    elif al_equal(__xar_case_k, sym("v-ushr")) or al_equal(__xar_case_k, sym("v-usra")):
        if (al_num_eq(n, 5) and
            al_truthy(xav_a64_v_arr_p(op, xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i3(ins))) and
            al_truthy(xav_a64_fx_p(xav_i4(ins))) and
            (xav_i4(ins) >= 1) and
            (xav_i4(ins) <= xav_a64_v_ebits(xav_i1(ins)))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid NEON shift operand")
    elif al_equal(__xar_case_k, sym("v-dup-elt")):
        if (al_num_eq(n, 5) and
            al_truthy(xav_a64_v_arr_p(op, xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i3(ins))) and
            al_truthy(xav_a64_v_lane_p(xav_a64_v_ebits(xav_i1(ins)), xav_i4(ins)))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid NEON dup-elt operand")
    elif al_equal(__xar_case_k, sym("v-dup-s")) or al_equal(__xar_case_k, sym("v-dup-d")) or al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("v-umov-d")) or al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("v-smov-s")):
        eb = (lambda __xar_k: (8 if al_equal(__xar_k, sym("v-umov-b")) or al_equal(__xar_k, sym("v-smov-b")) else (16 if al_equal(__xar_k, sym("v-umov-h")) or al_equal(__xar_k, sym("v-smov-h")) else (32 if al_equal(__xar_k, sym("v-dup-s")) or al_equal(__xar_k, sym("v-umov-s")) or al_equal(__xar_k, sym("v-smov-s")) else 64))))(op)
        if (al_num_eq(n, 4) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_reg31_p(xav_i2(ins))) and
            al_truthy(xav_a64_v_lane_p(eb, xav_i3(ins)))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid NEON lane operand")
    elif al_equal(__xar_case_k, sym("v-movi0")):
        if (al_num_eq(n, 2) and al_truthy(xav_a64_reg31_p(xav_i1(ins)))):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid NEON movi0 operand")
    elif al_equal(__xar_case_k, sym("fmov-di")):
        if (al_num_eq(n, 3) and
            al_truthy(xav_a64_reg31_p(xav_i1(ins))) and
            al_truthy(xav_a64_fx_p(xav_i2(ins))) and
            (xav_i2(ins) >= 0) and
            (xav_i2(ins) <= 255)):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": invalid fmov immediate operand")
    else:
        return (fn_name + "@" + str(idx) + ": unknown or disallowed AArch64 opcode: " + str(op))

# Validate one symbolic AArch64 instruction for privileged opcodes, standalone `brk`, and operand legality.
def xav_a64_check_inst_op(ins, fn_name: str, idx: int, prev_trap_bl: bool, strict_p: bool, allow_priv: bool) -> str:
    if (not pairp(ins)):
        return (fn_name + "@" + str(idx) + ": non-list AArch64 instruction")
    elif al_truthy(xav_a64_d4a_priv_op_p(head(ins))):
        return xav_a64_chk_d4a_op(ins, fn_name, idx, strict_p, allow_priv)
    elif al_truthy(xav_a64_priv_op_p(head(ins))):
        return (fn_name + "@" + str(idx) + ": forbidden privileged/system instruction: " + str(head(ins)))
    elif (al_eq(head(ins), sym("brk")) and (not al_truthy(prev_trap_bl))):
        return (fn_name + "@" + str(idx) + ": forbidden standalone brk instruction outside trap stub")
    else:
        return xav_a64_chk_inst_g1(ins, fn_name, idx, head(ins))

# Return true when `lbl` names an intra-function local block or trampoline label.
def xav_a64_local_lbl_p(lbl) -> bool:
    if al_truthy(fixnump(lbl)):
        return True
    elif (not stringp(lbl)):
        return None
    elif ((al_len(lbl) >= 2) and al_truthy(string_eq_at(lbl, 0, ".L"))):
        return True
    elif ((al_len(lbl) >= 5) and
        (al_truthy(string_eq_at(lbl, 0, "xjta_")) or
            al_truthy(string_eq_at(lbl, 0, "xjtd_")) or
            al_truthy(string_eq_at(lbl, 0, "xjtb_")))):
        return True
    else:
        return None

# Return true when `lbl` names a static data/table/closure object that must never be jumped or called directly.
# local
def xav_a64_data_lbl_p(lbl) -> bool:
    if (not stringp(lbl)):
        return None
    else:
        return al_or(
            xav_str_starts_with_p(lbl, "xjtbl_"),
            lambda: al_or(
                xav_str_starts_with_p(lbl, "xstr_"),
                lambda: al_or(
                    xav_str_starts_with_p(lbl, "xraw_"),
                    lambda: al_or(
                        xav_str_starts_with_p(lbl, "xglb_"),
                        lambda: al_or(
                            xav_str_starts_with_p(lbl, "xbig_"),
                            lambda: al_or(
                                xav_str_starts_with_p(lbl, "xsym_"),
                                lambda: al_or(
                                    xav_str_starts_with_p(lbl, "xquo_"),
                                    lambda: al_or(
                                        xav_str_starts_with_p(lbl, "xf64_"),
                                        lambda: al_or(
                                            xav_str_starts_with_p(lbl, "xclo_"),
                                            lambda: al_or(
                                                xav_str_starts_with_p(lbl, "xrt_"),
                                                lambda: al_or(xav_str_starts_with_p(lbl, "rt_clo_"), lambda: xav_str_starts_with_p(lbl, "rt_acr_clo_"))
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

# Return true when `lbl` is a noreturn runtime trap or unwind label (never wildcarding `rt_sb_`, since
# `rt_sandbox_tick` and `rt_sb_chk_cap` return normally).
def xav_a64_trap_lbl_p(lbl) -> bool:
    return (
        (
            al_or(
                xav_trap_label_p(lbl),
                lambda: al_or(
                    xav_str_starts_with_p(lbl, "rt_err_"),
                    lambda: (
                        al_equal(lbl, "rt_sb_stack_err") or
                        (
                            al_equal(lbl, "rt_sb_cap_err") or
                            (
                                al_equal(lbl, "rt_sandbox_fuel_err") or
                                (
                                    al_equal(lbl, "rt_prim_oob") or
                                    (
                                        al_equal(lbl, "rt_div_zero") or
                                        (
                                            al_equal(lbl, "rt_fx_ovf") or
                                            (
                                                al_equal(lbl, "rt_type_err") or
                                                (
                                                    al_equal(lbl, "rt_gc_oom") or
                                                    (
                                                        al_equal(lbl, "rt_fatal_str") or
                                                        (
                                                            al_equal(lbl, "rt_bad_ret") or
                                                            (
                                                                al_equal(lbl, "rt_error") or
                                                                (al_equal(lbl, "rt_b_error") or al_equal(lbl, "rt_unwind_return"))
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
            if (not al_equal(lbl, "rt_err_i64_msg"))
            else None
        )
        if stringp(lbl)
        else None
    )

# Check call/tail-branch target `tgt` against Tier A (defined function entries, callable `rt_*`, or externally
# callable entries xav-env-ext-call-p) and Tier B (`--strict-unpriv`) runtime/module policies.
def xav_a64_target_policy_err(tgt, fn_entries: XaiStrSet, strict_p: bool, fn_name: str, idx: int) -> str:
    if (not stringp(tgt)):
        return (fn_name + "@" + str(idx) + ": invalid non-string external target: " + str(tgt))
    elif al_truthy(xav_a64_data_lbl_p(tgt)):
        return (fn_name + "@" + str(idx) + ": forbidden transfer to data/closure label: " + tgt)
    elif al_truthy(xav_str_starts_with_p(tgt, "rt_")):
        if (xav_amir_vec_scratch_size(tgt) > 0):
            return (fn_name + "@" + str(idx) + ": x86-64-only scratch helper on AArch64: " + tgt)
        elif al_equal(tgt, "rt_x64_wr_slow"):
            return (fn_name + "@" + str(idx) + ": x86-64-only helper on AArch64: " + tgt)
        elif (not al_truthy(xav_amir_rt_callable_p(tgt))):
            return (fn_name + "@" + str(idx) + ": non-user-callable runtime routine: " + tgt)
        elif (al_truthy(strict_p) and (not al_truthy(xav_amir_rt_strict_unpriv_p(tgt)))):
            return (fn_name + "@" + str(idx) + ": forbidden effectful runtime routine under --strict-unpriv: " + tgt)
        else:
            return ""
    elif (tgt in fn_entries):
        return ""
    elif al_truthy(strict_p):
        return (fn_name + "@" + str(idx) + ": forbidden cross-unit call/jump under --strict-unpriv: " + tgt)
    elif (not al_truthy(xav_env_ext_call_p(tgt))):
        return (fn_name + "@" + str(idx) + ": forbidden cross-unit call/jump to non-exported label: " + tgt)
    else:
        return ""

# Check `adr-lbl` / `adr-lbl-add` target `lbl` against Tier A/B closure and cross-unit policies, and (both tiers)
# reject runtime data, trampoline, or internal labels other than static closures and user-callable routines (the
# address of a runtime cell such as `rt_sa_main_tc` would hand MIR an untracked thread-context alias).
# local
def xav_a64_adr_policy_err(lbl, fn_entries: XaiStrSet, local_lbls: XaiStrSet, strict_p: bool, fn_name: str, idx: int) -> str:
    if (not stringp(lbl)):
        if (al_truthy(fixnump(lbl)) and (xav_lbl_key(lbl) in local_lbls)):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": adr-lbl references undefined local label: " + str(lbl))
    elif al_truthy(xav_a64_local_lbl_p(lbl)):
        if (lbl in local_lbls):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": adr-lbl references undefined local label: " + lbl)
    elif (al_truthy(xav_amir_rt_reserved_lbl_p(lbl)) or al_truthy(xav_amir_rt_tramp_code_lbl_p(lbl))):
        return (fn_name + "@" + str(idx) + ": forbidden adr-lbl of runtime or trampoline label: " + lbl)
    elif (al_truthy(xav_str_starts_with_p(lbl, "rt_")) and
        (not al_truthy(xav_a64_clo_lbl_p(lbl))) and
        ((not al_truthy(xav_amir_rt_callable_p(lbl))) or
            (xav_amir_vec_scratch_size(lbl) > 0) or
            al_equal(lbl, "rt_x64_wr_slow"))):
        return (fn_name + "@" + str(idx) + ": forbidden adr-lbl of runtime data or internal label: " + lbl)
    elif (al_truthy(strict_p) and (not al_truthy(xav_amir_clo_strict_unpriv_p(lbl)))):
        return (fn_name + "@" + str(idx) + ": forbidden adr-lbl of effectful builtin closure under --strict-unpriv: " + lbl)
    elif ((al_truthy(xav_amir_user_ns_p(lbl, "xfn_")) or al_truthy(xav_amir_user_ns_p(lbl, "xfn:"))) and
        (not (lbl in fn_entries))):
        if al_truthy(strict_p):
            return (fn_name + "@" + str(idx) + ": forbidden cross-unit code address under --strict-unpriv: " + lbl)
        elif (not al_truthy(xav_env_ext_call_p(lbl))):
            return (fn_name + "@" + str(idx) + ": forbidden cross-unit adr-lbl of non-exported code label: " + lbl)
        else:
            return ""
    else:
        return ""

# Check the `adr-ldr-x` (PC-relative load) label: only static value cells (module data, `rt_val_*`) may be read, never
# a local or function code label, a jump table, or another runtime cell (e.g. the thread-context pointer
# `rt_sa_main_tc`, which would escape TC provenance tracking).
# local
def xav_a64_adr_ldr_policy_err(lbl, fn_entries: XaiStrSet, fn_name: str, idx: int) -> str:
    if (not stringp(lbl)):
        return (fn_name + "@" + str(idx) + ": forbidden adr-ldr-x of local code label: " + str(lbl))
    elif (al_truthy(xav_a64_local_lbl_p(lbl)) or
        (lbl in fn_entries) or
        al_truthy(xav_amir_user_ns_p(lbl, "xfn_")) or
        al_truthy(xav_amir_user_ns_p(lbl, "xfn:")) or
        al_truthy(xav_amir_user_ns_p(lbl, "xjtbl_")) or
        al_truthy(xav_amir_rt_tramp_code_lbl_p(lbl))):
        return (fn_name + "@" + str(idx) + ": forbidden adr-ldr-x of code or jump-table label: " + lbl)
    elif (al_truthy(xav_amir_rt_reserved_lbl_p(lbl)) or
        (al_truthy(xav_str_starts_with_p(lbl, "rt_")) and
            (not al_truthy(xav_str_starts_with_p(lbl, "rt_val_"))))):
        return (fn_name + "@" + str(idx) + ": forbidden adr-ldr-x of runtime cell: " + lbl)
    else:
        return ""

# True when `adr-ldr-x` label `lbl` names a cell holding a tagged Alien value (module global `xglb_*`, interned symbol
# `xsym_*`, quoted constant `xq_*`, bignum `xbig_*`, runtime constant `rt_val_*`), not raw constant-pool bits.
# local
def xav_a64_value_cell_lbl_p(lbl) -> bool:
    return (
        al_or(
            xav_str_starts_with_p(lbl, "xglb_"),
            lambda: al_or(
                xav_str_starts_with_p(lbl, "xsym_"),
                lambda: al_or(
                    xav_str_starts_with_p(lbl, "xq_"),
                    lambda: al_or(xav_str_starts_with_p(lbl, "xbig_"), lambda: xav_str_starts_with_p(lbl, "rt_val_"))
                )
            )
        )
        if stringp(lbl)
        else None
    )

# Return the bitmask of GPRs `0..30` written by `ins` (excluding `sp=31`, including `stp-pre`/`ldp-post` base
# writeback and `bl`/`blr` caller-saved `x0..x17` + `x30`).
# local
def xav_a64_gpr_write_mask(ins: list[Any]) -> int:
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")):
        r1 = xav_i1(ins)
        if (al_truthy(fixnump(r1)) and (r1 >= 0) and (r1 < 31)):
            return xav_bit(r1)
        else:
            return 0
    elif al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("brk")):
        return 0
    elif al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("blr")):
        return (262143 | xav_bit(30))
    elif al_equal(__xar_case_k, sym("ldp-off")):
        r1 = xav_i1(ins)
        r2 = xav_i2(ins)
        return ((xav_bit(r1) if (r1 < 31) else 0) | (xav_bit(r2) if (r2 < 31) else 0))
    elif al_equal(__xar_case_k, sym("stp-pre")):
        rb = xav_i3(ins)
        if (rb < 31):
            return xav_bit(rb)
        else:
            return 0
    elif al_equal(__xar_case_k, sym("ldp-post")):
        r1 = xav_i1(ins)
        r2 = xav_i2(ins)
        rb = xav_i3(ins)
        return ((xav_bit(r1) if (r1 < 31) else 0) | ((xav_bit(r2) if (r2 < 31) else 0) | (xav_bit(rb) if (rb < 31) else 0)))
    elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("align32")) or al_equal(__xar_case_k, sym("dmb-ish")) or al_equal(__xar_case_k, sym("dmb-ishld")) or al_equal(__xar_case_k, sym("dmb-oshld")) or al_equal(__xar_case_k, sym("dmb-osh")) or al_equal(__xar_case_k, sym("dsb-ish")) or al_equal(__xar_case_k, sym("dsb-ishst")) or al_equal(__xar_case_k, sym("dsb-sy")) or al_equal(__xar_case_k, sym("isb")) or al_equal(__xar_case_k, sym("wfi")) or al_equal(__xar_case_k, sym("yield")) or al_equal(__xar_case_k, sym("clrex")) or al_equal(__xar_case_k, sym("msr-sysreg")) or al_equal(__xar_case_k, sym("dc-cvac")) or al_equal(__xar_case_k, sym("dc-civac")) or al_equal(__xar_case_k, sym("dc-ivac")) or al_equal(__xar_case_k, sym("ic-ivau")) or al_equal(__xar_case_k, sym("tlbi-aside1is")) or al_equal(__xar_case_k, sym("tlbi-vae1is")) or al_equal(__xar_case_k, sym("msr-daifset")) or al_equal(__xar_case_k, sym("msr-daifclr")) or al_equal(__xar_case_k, sym("cmp-sp")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("stlr-b")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("ldp-q-off")) or al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("fcsel-d")) or al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("scvtf-dx")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")) or al_equal(__xar_case_k, sym("fsqrt-s")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-s")) or al_equal(__xar_case_k, sym("fcmp-s")) or al_equal(__xar_case_k, sym("fmov-ss")) or al_equal(__xar_case_k, sym("fmov-sx")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")) or al_equal(__xar_case_k, sym("fcvt-sh")) or al_equal(__xar_case_k, sym("fcvt-hs")) or al_equal(__xar_case_k, sym("cnt-8b")) or al_equal(__xar_case_k, sym("addv-8b")) or al_equal(__xar_case_k, sym("v-add")) or al_equal(__xar_case_k, sym("v-sub")) or al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")) or al_equal(__xar_case_k, sym("v-cmeq")) or al_equal(__xar_case_k, sym("v-cmgt")) or al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fsqrt")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fmls")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")) or al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")) or al_equal(__xar_case_k, sym("v-eor")) or al_equal(__xar_case_k, sym("v-bsl")) or al_equal(__xar_case_k, sym("v-mov")) or al_equal(__xar_case_k, sym("v-fcvtl")) or al_equal(__xar_case_k, sym("v-fcvtl2")) or al_equal(__xar_case_k, sym("v-sxtl")) or al_equal(__xar_case_k, sym("v-ushr")) or al_equal(__xar_case_k, sym("v-usra")) or al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")) or al_equal(__xar_case_k, sym("v-addp-d")) or al_equal(__xar_case_k, sym("v-faddp-d")) or al_equal(__xar_case_k, sym("v-dup-gpr")) or al_equal(__xar_case_k, sym("v-dup-elt")) or al_equal(__xar_case_k, sym("v-dup-s")) or al_equal(__xar_case_k, sym("v-dup-d")) or al_equal(__xar_case_k, sym("v-movi0")) or al_equal(__xar_case_k, sym("fmov-di")) or al_equal(__xar_case_k, sym("v-smull-h8")) or al_equal(__xar_case_k, sym("v-smull2-h8")) or al_equal(__xar_case_k, sym("v-smull-s4")) or al_equal(__xar_case_k, sym("v-smull2-s4")) or al_equal(__xar_case_k, sym("v-addp-s4")) or al_equal(__xar_case_k, sym("v-saddlp-s4")) or al_equal(__xar_case_k, sym("v-sdot-s4")) or al_equal(__xar_case_k, sym("v-zip1-d")) or al_equal(__xar_case_k, sym("v-fcvtl-h")) or al_equal(__xar_case_k, sym("v-fcvtl2-h")) or al_equal(__xar_case_k, sym("v-fcvtn-h")) or al_equal(__xar_case_k, sym("v-fcvtn2-h")) or al_equal(__xar_case_k, sym("v-rev32")) or al_equal(__xar_case_k, sym("v-sha1c")) or al_equal(__xar_case_k, sym("v-sha1p")) or al_equal(__xar_case_k, sym("v-sha1m")) or al_equal(__xar_case_k, sym("v-sha1su0")) or al_equal(__xar_case_k, sym("v-sha1h")) or al_equal(__xar_case_k, sym("v-sha1su1")) or al_equal(__xar_case_k, sym("v-sha256h")) or al_equal(__xar_case_k, sym("v-sha256h2")) or al_equal(__xar_case_k, sym("v-sha256su0")) or al_equal(__xar_case_k, sym("v-sha256su1")):
        return 0
    elif al_equal(__xar_case_k, sym("hvc")) or al_equal(__xar_case_k, sym("smc")):
        return 262143
    elif al_equal(__xar_case_k, sym("adr-str-x")):
        r2 = xav_i2(ins)
        if (r2 < 31):
            return xav_bit(r2)
        else:
            return 0
    elif al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")):
        rs = xav_i1(ins)
        if (rs < 31):
            return xav_bit(rs)
        else:
            return 0
    elif al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
        rt = xav_i2(ins)
        if (rt < 31):
            return xav_bit(rt)
        else:
            return 0
    else:
        r1 = xav_i1(ins)
        if (al_truthy(fixnump(r1)) and (r1 >= 0) and (r1 < 31)):
            return xav_bit(r1)
        else:
            return 0

# Return bitmask `(1 << r)` for GPR `r`, including bit 31 only when `sp-p` is true (`reg 31` is SP, not XZR).
# local
def xav_a64_reg_bit(r: int, sp_p: bool) -> int:
    if ((r < 0) or (r > 31)):
        return 0
    elif al_num_eq(r, 31):
        if al_truthy(sp_p):
            return xav_bit(31)
        else:
            return 0
    else:
        return xav_bit(r)

# Return the bitmask of GPR value-source operands read by `ins` (excluding memory base registers on loads/stores,
# and distinguishing `reg 31` = SP vs XZR per opcode matching `xa-be-a64-inst-word`).
# local
def xav_a64_gpr_val_read_mask(ins: list[Any]) -> int:
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("ldp-post")) or al_equal(__xar_case_k, sym("brk")):
        return 0
    elif al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("sub-i")):
        return xav_a64_reg_bit(xav_i2(ins), True)
    elif al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("neg-r")):
        return xav_a64_reg_bit(xav_i2(ins), None)
    elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")):
        return (xav_a64_reg_bit(xav_i2(ins), None) | xav_a64_reg_bit(xav_i3(ins), None))
    elif al_equal(__xar_case_k, sym("stp-off")):
        return (xav_a64_reg_bit(xav_i1(ins), None) | xav_a64_reg_bit(xav_i2(ins), None))
    elif al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("msr-sysreg")) or al_equal(__xar_case_k, sym("dc-cvac")) or al_equal(__xar_case_k, sym("dc-civac")) or al_equal(__xar_case_k, sym("dc-ivac")) or al_equal(__xar_case_k, sym("ic-ivau")) or al_equal(__xar_case_k, sym("tlbi-aside1is")) or al_equal(__xar_case_k, sym("tlbi-vae1is")):
        return xav_a64_reg_bit(xav_i1(ins), None)
    elif al_equal(__xar_case_k, sym("cmp-i")):
        return xav_a64_reg_bit(xav_i1(ins), True)
    elif al_equal(__xar_case_k, sym("hvc")) or al_equal(__xar_case_k, sym("smc")):
        return 15
    elif al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("align32")) or al_equal(__xar_case_k, sym("dmb-ish")) or al_equal(__xar_case_k, sym("dmb-ishld")) or al_equal(__xar_case_k, sym("dmb-oshld")) or al_equal(__xar_case_k, sym("dmb-osh")) or al_equal(__xar_case_k, sym("dsb-ish")) or al_equal(__xar_case_k, sym("dsb-ishst")) or al_equal(__xar_case_k, sym("dsb-sy")) or al_equal(__xar_case_k, sym("isb")) or al_equal(__xar_case_k, sym("wfi")) or al_equal(__xar_case_k, sym("yield")) or al_equal(__xar_case_k, sym("clrex")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("mrs-sysreg")) or al_equal(__xar_case_k, sym("msr-daifset")) or al_equal(__xar_case_k, sym("msr-daifclr")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("ldp-q-off")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("ldaxr-b")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("fcsel-d")) or al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("fcvtzs-xd")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")) or al_equal(__xar_case_k, sym("fsqrt-s")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-s")) or al_equal(__xar_case_k, sym("fcmp-s")) or al_equal(__xar_case_k, sym("fmov-ss")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")) or al_equal(__xar_case_k, sym("fcvt-sh")) or al_equal(__xar_case_k, sym("fcvt-hs")) or al_equal(__xar_case_k, sym("cnt-8b")) or al_equal(__xar_case_k, sym("addv-8b")) or al_equal(__xar_case_k, sym("v-add")) or al_equal(__xar_case_k, sym("v-sub")) or al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")) or al_equal(__xar_case_k, sym("v-cmeq")) or al_equal(__xar_case_k, sym("v-cmgt")) or al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fsqrt")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fmls")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")) or al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")) or al_equal(__xar_case_k, sym("v-eor")) or al_equal(__xar_case_k, sym("v-bsl")) or al_equal(__xar_case_k, sym("v-mov")) or al_equal(__xar_case_k, sym("v-fcvtl")) or al_equal(__xar_case_k, sym("v-fcvtl2")) or al_equal(__xar_case_k, sym("v-sxtl")) or al_equal(__xar_case_k, sym("v-ushr")) or al_equal(__xar_case_k, sym("v-usra")) or al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")) or al_equal(__xar_case_k, sym("v-addp-d")) or al_equal(__xar_case_k, sym("v-faddp-d")) or al_equal(__xar_case_k, sym("v-dup-elt")) or al_equal(__xar_case_k, sym("v-dup-s")) or al_equal(__xar_case_k, sym("v-dup-d")) or al_equal(__xar_case_k, sym("v-movi0")) or al_equal(__xar_case_k, sym("fmov-di")) or al_equal(__xar_case_k, sym("v-smull-h8")) or al_equal(__xar_case_k, sym("v-smull2-h8")) or al_equal(__xar_case_k, sym("v-smull-s4")) or al_equal(__xar_case_k, sym("v-smull2-s4")) or al_equal(__xar_case_k, sym("v-addp-s4")) or al_equal(__xar_case_k, sym("v-saddlp-s4")) or al_equal(__xar_case_k, sym("v-sdot-s4")) or al_equal(__xar_case_k, sym("v-zip1-d")) or al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("v-umov-d")) or al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("v-smov-s")) or al_equal(__xar_case_k, sym("v-fcvtl-h")) or al_equal(__xar_case_k, sym("v-fcvtl2-h")) or al_equal(__xar_case_k, sym("v-fcvtn-h")) or al_equal(__xar_case_k, sym("v-fcvtn2-h")) or al_equal(__xar_case_k, sym("v-rev32")) or al_equal(__xar_case_k, sym("v-sha1c")) or al_equal(__xar_case_k, sym("v-sha1p")) or al_equal(__xar_case_k, sym("v-sha1m")) or al_equal(__xar_case_k, sym("v-sha1su0")) or al_equal(__xar_case_k, sym("v-sha1h")) or al_equal(__xar_case_k, sym("v-sha1su1")) or al_equal(__xar_case_k, sym("v-sha256h")) or al_equal(__xar_case_k, sym("v-sha256h2")) or al_equal(__xar_case_k, sym("v-sha256su0")) or al_equal(__xar_case_k, sym("v-sha256su1")):
        return 0
    elif al_equal(__xar_case_k, sym("movk")):
        return xav_a64_reg_bit(xav_i1(ins), None)
    elif al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("subs-i12")):
        return xav_a64_reg_bit(xav_i2(ins), True)
    elif al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")):
        return (xav_a64_reg_bit(xav_i2(ins), True) | xav_a64_reg_bit(xav_i3(ins), None))
    elif al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmn-i12")):
        return xav_a64_reg_bit(xav_i1(ins), True)
    elif al_equal(__xar_case_k, sym("cmp-sp")):
        return (xav_a64_reg_bit(xav_i1(ins), True) | xav_a64_reg_bit(xav_i2(ins), None))
    elif al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("fmov-sx")) or al_equal(__xar_case_k, sym("scvtf-dx")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm0")):
        return xav_a64_reg_bit(xav_i2(ins), None)
    elif al_equal(__xar_case_k, sym("v-dup-gpr")):
        return xav_a64_reg_bit(xav_i3(ins), None)
    elif al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("crc32cb")) or al_equal(__xar_case_k, sym("crc32ch")) or al_equal(__xar_case_k, sym("crc32cw")) or al_equal(__xar_case_k, sym("crc32cx")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")):
        return (xav_a64_reg_bit(xav_i2(ins), None) | xav_a64_reg_bit(xav_i3(ins), None))
    elif al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")):
        return (xav_a64_reg_bit(xav_i2(ins), None) | (xav_a64_reg_bit(xav_i3(ins), None) | xav_a64_reg_bit(xav_i4(ins), None)))
    elif al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")):
        return (xav_a64_reg_bit(xav_i1(ins), None) | xav_a64_reg_bit(xav_i2(ins), None))
    elif al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("blr")) or al_equal(__xar_case_k, sym("adr-str-x")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("stlr-b")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")):
        return xav_a64_reg_bit(xav_i1(ins), None)
    elif al_equal(__xar_case_k, sym("stp-pre")):
        return (xav_a64_reg_bit(xav_i1(ins), None) | xav_a64_reg_bit(xav_i2(ins), None))
    elif al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")):
        return xav_a64_reg_bit(xav_i2(ins), None)
    elif al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")):
        return (xav_a64_reg_bit(xav_i1(ins), None) | xav_a64_reg_bit(xav_i2(ins), None))
    elif al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
        return xav_a64_reg_bit(xav_i1(ins), None)
    else:
        return 0

# Construct a 32-slot AArch64 abstract state vector:
#   0:sp-off 1:framed 2:fp-saved 3:fp-off 4:cs-dirty (bits 0..6 x19..x25, 7..14 d8..d15)
#   5:cs-saves (keys 19..25 GPR, 108..115 d8..d15) 6:ubnds 7:um 8:hp-pre 9:hp-cand 10:hp-rem 11:clo-m 12:clofn-m
#   13:consts 14:tc-ptrs 15:stk-ptrs 16:unk-m 17:ctop-m 18:ccand-m 19:crec-m
#   20:flags 21:x9-save-sp (0 when unsaved, else exact negative sp-off of saved x9)
#   22:elig-m (closure-eligible GPRs) 23:eslots (stack words: bit 1 eligible, bit 2 static-address tainted, bit 4
#      a spilled dead scratch register, xav-a64-dead-spill-p)
#   24:tcf (TC words written here: bit 1 forged / not eligible, bit 2 static-address tainted)
#   25:sa-m (GPRs holding or derived from a static label address)
#   26:hstk (own installed catch handlers: nil never installed, (h (blk sp fp) ...) innermost first, or unk)
#   27:ftop-m (GPRs holding the current catch top, loaded from [x28 + 208] since the last catch-top store or call)
#   28:fsa-m (FP/SIMD registers v0..v31 holding bits derived from a static label address)
#   29:fuel-m (sandbox fuel copies, xav-a64-step-fuel: bits 0..29 x0..x29 equal [x28 + 328], bits 30..59 x0..x29
#      hold it minus a positive immediate)
#   30:env-w (closure-environment identity, xav-a64-step-env: bits 0..28 Q (x0..x28 other than x9 known bit-identical
#      to x9), bits 29..57 WR (clofn-m code words of a guarded closure bit-identical to the current x9), bit 58 EN (x9
#      still holds the closure an x9 reader was entered with, xav-a64-env-en-p)) 31:hdlv (xav-a64-hdlv-post)
#   32:us (allocated but unwritten stack bytes as ascending disjoint entry-SP-relative `(lo . hi)` ranges, xav-a64-step-us)
#   33:cd-m (call-clobbered-dead GPR bitmask for x0..x30, mirroring x86-64 slot 13, xav-a64-step-cd)
#   flags (20): 1 after rt_alloc, 2 x9 verified non-null catch top, 4 x9 spilled, 8 catch top proven null (ztop), 16 mv-marker cleared
# local
def xav_a64_mk_st(sp_off: int, framed, fp_saved, fp_off: int, cs_dirty: int, cs_saves: XaiIntIntMap, ubnds: XaiIntIntMap, um: int, hp_pre: XaiIntIntMap, hp_cand: int, hp_rem: int, clo_m: int, clofn_m: int, consts: XaiIntIntMap, tc_ptrs: XaiIntIntMap, stk_ptrs: XaiIntIntMap, unk_m: int, ctop_m: int, ccand_m: int, crec_m: int, flags: int, x9_save_sp: int, elig_m: int, eslots: XaiIntIntMap, tcf: XaiIntIntMap, sa_m: int, hstk, ftop_m: int, fsa_m: int, fuel_m: int, env_w: int, hdlv: int, us, cd_m: int) -> list[Any]:
    return [
        sp_off,
        framed,
        fp_saved,
        fp_off,
        cs_dirty,
        cs_saves,
        ubnds,
        um,
        hp_pre,
        hp_cand,
        hp_rem,
        clo_m,
        clofn_m,
        consts,
        tc_ptrs,
        stk_ptrs,
        unk_m,
        ctop_m,
        ccand_m,
        crec_m,
        flags,
        x9_save_sp,
        elig_m,
        eslots,
        tcf,
        sa_m,
        hstk,
        ftop_m,
        fsa_m,
        fuel_m,
        env_w,
        hdlv,
        us,
        cd_m
    ]

# Return the initial AArch64 entry state (sp-off=0, unframed, all callee-saved clean, x28 -> TC+0, only the
# parameter registers x0..x7 closure-eligible).
# local
def xav_a64_entry_st() -> list[Any]:
    return xav_a64_mk_st(0, None, None, 0, 0, {}, {}, 0, {}, 0, 0, 0, 0, {}, map_put({}, 28, 0), {}, 0, 0, 0, 0, 31744, 0, 255, {}, {}, 0, None, 0, 0, 0, 0, 0, None, 0)

# True when catch-handler stack `h` may hold a record this function installed (or is unknown), so the frame must not
# be left and a potential throw reaches one of its handlers.
# local
def xav_a64_hstk_live_p(h) -> bool:
    return (al_eq(h, sym("unk")) or (pairp(h) and pairp(tail(h))))

# Merge two catch-handler stacks at a CFG join: equal stacks stay, two empty ones become installed-before `(h)`, and
# any other pair is a mismatch (`unk`, which the caller rejects).
# local
def xav_a64_hstk_merge(a, b):
    if al_equal(a, b):
        return a
    elif ((not al_truthy(xav_a64_hstk_live_p(a))) and (not al_truthy(xav_a64_hstk_live_p(b)))):
        return [sym("h")]
    else:
        return sym("unk")

# Intersect two `int -> int` maps keeping only keys mapped to the exact same value on both sides.
# local
def xav_a64_map_eq_inter_loop(ks: XaiIntList, a: XaiIntIntMap, b: XaiIntIntMap, acc: XaiIntIntMap) -> XaiIntIntMap:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        if ((k in b) and al_num_eq(a.get(k), b.get(k))):
            return xav_a64_map_eq_inter_loop(tail(ks), a, b, map_put(acc, k, a.get(k)))
        else:
            return xav_a64_map_eq_inter_loop(tail(ks), a, b, acc)

# Compare two `int -> int` maps by pointer identity, length, then entries (every entry of `a` in `b` with the same
# value: an unordered map-fold, so no sorted key list is built).
# local
def xav_a64_imap_eq_p(a: XaiIntIntMap, b: XaiIntIntMap) -> bool:
    if al_eq(a, b):
        return True
    elif (not al_num_eq(al_len(a), al_len(b))):
        return None
    elif al_num_eq(al_len(a), 0):
        return True
    else:
        return al_map_fold((lambda acc, k, v: ((al_bool((k in b)) and al_bool(al_num_eq(v, b.get(k)))) if al_truthy(acc) else None)), True, a)

# Merge two AArch64 unsigned upper-bound maps (`r in 0..30`, bitmask `um`), keeping `max` on common regs.
# local
def xav_a64_ubnd_merge_loop(ks: XaiIntList, u1: XaiIntIntMap, u2: XaiIntIntMap, acc: XaiIntIntMap, am: int) -> tuple[XaiIntIntMap, int]:
    if (ks is None):
        return (acc, am)
    else:
        r = head(ks)
        if (r in u2):
            v1 = u1.get(r)
            v2 = u2.get(r)
            if ((not al_num_eq(v1, v2)) and ((v1 >= 2147483648) or (v2 >= 2147483648))):
                return xav_a64_ubnd_merge_loop(tail(ks), u1, u2, acc, am)
            else:
                return xav_a64_ubnd_merge_loop(tail(ks), u1, u2, map_put(acc, r, (v2 if (v2 > v1) else v1)), (am | xav_bit(r)))
        else:
            return xav_a64_ubnd_merge_loop(tail(ks), u1, u2, acc, am)

# Delete every GPR in 31-bit mask `kill` from an `int -> int` map.
# local
def xav_a64_del_mask_loop(m: XaiIntIntMap, kill: int, r: int) -> XaiIntIntMap:
    if (al_num_eq(kill, 0) or al_num_eq(al_len(m), 0)):
        return m
    elif al_num_eq((kill & 1), 0):
        return xav_a64_del_mask_loop(m, (kill >> 1), al_wrap((r + 1)))
    else:
        return xav_a64_del_mask_loop(map_del(m, r), (kill >> 1), al_wrap((r + 1)))

# Clear bitmask `kill` from `(ubnds, um)` for GPRs `0..30`.
# local
def xav_a64_ubnd_kill(ubnds: XaiIntIntMap, um: int, kill: int) -> tuple[XaiIntIntMap, int]:
    k = (um & kill)
    if al_num_eq(k, 0):
        return (ubnds, um)
    else:
        return (xav_a64_del_mask_loop(ubnds, k, 0), (um & (k ^ 2147483647)))

# Tighten GPR `r`'s exclusive unsigned upper bound (`0 <= unsigned(r) < u`, `u > 0`).
# local
def xav_a64_ubnd_tighten(ubnds: XaiIntIntMap, um: int, r: int, u: int) -> tuple[XaiIntIntMap, int]:
    if ((r < 0) or (r >= 31) or (u <= 0)):
        return (ubnds, um)
    else:
        bit = xav_bit(r)
        if (not al_num_eq((um & bit), 0)):
            if (u < ubnds.get(r)):
                return (map_put(ubnds, r, u), um)
            else:
                return (ubnds, um)
        else:
            return (map_put(ubnds, r, u), (um | bit))

# Exact structural equality of two AArch64 abstract states.
# local
def xav_a64_st_eq_p(a: list[Any], b: list[Any]) -> bool:
    return (
        True
        if al_eq(a, b)
        else (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        (
                                                                                                            (
                                                                                                                (
                                                                                                                    (
                                                                                                                        (
                                                                                                                            (
                                                                                                                                (
                                                                                                                                    (
                                                                                                                                        (
                                                                                                                                            (True if al_eq(al_at(a, 15), al_at(b, 15)) else xav_a64_imap_eq_p(al_at(a, 15), al_at(b, 15)))
                                                                                                                                            if al_truthy((True if al_eq(al_at(a, 14), al_at(b, 14)) else xav_a64_imap_eq_p(al_at(a, 14), al_at(b, 14))))
                                                                                                                                            else None
                                                                                                                                        )
                                                                                                                                        if al_truthy((True if al_eq(al_at(a, 13), al_at(b, 13)) else xav_a64_imap_eq_p(al_at(a, 13), al_at(b, 13))))
                                                                                                                                        else None
                                                                                                                                    )
                                                                                                                                    if al_truthy((True if al_eq(al_at(a, 8), al_at(b, 8)) else xav_a64_imap_eq_p(al_at(a, 8), al_at(b, 8))))
                                                                                                                                    else None
                                                                                                                                )
                                                                                                                                if al_truthy((True if al_eq(al_at(a, 6), al_at(b, 6)) else xav_a64_imap_eq_p(al_at(a, 6), al_at(b, 6))))
                                                                                                                                else None
                                                                                                                            )
                                                                                                                            if al_truthy((True if al_eq(al_at(a, 5), al_at(b, 5)) else xav_a64_imap_eq_p(al_at(a, 5), al_at(b, 5))))
                                                                                                                            else None
                                                                                                                        )
                                                                                                                        if al_truthy((True if al_eq(al_at(a, 24), al_at(b, 24)) else xav_a64_imap_eq_p(al_at(a, 24), al_at(b, 24))))
                                                                                                                        else None
                                                                                                                    )
                                                                                                                    if al_truthy((True if al_eq(al_at(a, 23), al_at(b, 23)) else xav_a64_imap_eq_p(al_at(a, 23), al_at(b, 23))))
                                                                                                                    else None
                                                                                                                )
                                                                                                                if (al_eq(al_at(a, 32), al_at(b, 32)) or al_equal(al_at(a, 32), al_at(b, 32)))
                                                                                                                else None
                                                                                                            )
                                                                                                            if al_num_eq(al_at(a, 33), al_at(b, 33))
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_num_eq(al_at(a, 31), al_at(b, 31))
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_num_eq(al_at(a, 30), al_at(b, 30))
                                                                                                    else None
                                                                                                )
                                                                                                if al_num_eq(al_at(a, 29), al_at(b, 29))
                                                                                                else None
                                                                                            )
                                                                                            if al_num_eq(al_at(a, 28), al_at(b, 28))
                                                                                            else None
                                                                                        )
                                                                                        if al_num_eq(al_at(a, 27), al_at(b, 27))
                                                                                        else None
                                                                                    )
                                                                                    if (al_eq(al_at(a, 26), al_at(b, 26)) or al_equal(al_at(a, 26), al_at(b, 26)))
                                                                                    else None
                                                                                )
                                                                                if al_num_eq(al_at(a, 25), al_at(b, 25))
                                                                                else None
                                                                            )
                                                                            if al_num_eq(al_at(a, 22), al_at(b, 22))
                                                                            else None
                                                                        )
                                                                        if al_num_eq(al_at(a, 21), al_at(b, 21))
                                                                        else None
                                                                    )
                                                                    if al_num_eq(al_at(a, 20), al_at(b, 20))
                                                                    else None
                                                                )
                                                                if al_num_eq(al_at(a, 19), al_at(b, 19))
                                                                else None
                                                            )
                                                            if al_num_eq(al_at(a, 18), al_at(b, 18))
                                                            else None
                                                        )
                                                        if al_num_eq(al_at(a, 17), al_at(b, 17))
                                                        else None
                                                    )
                                                    if al_num_eq(al_at(a, 16), al_at(b, 16))
                                                    else None
                                                )
                                                if al_num_eq(al_at(a, 12), al_at(b, 12))
                                                else None
                                            )
                                            if al_num_eq(al_at(a, 11), al_at(b, 11))
                                            else None
                                        )
                                        if al_num_eq(al_at(a, 10), al_at(b, 10))
                                        else None
                                    )
                                    if al_num_eq(al_at(a, 9), al_at(b, 9))
                                    else None
                                )
                                if al_num_eq(al_at(a, 7), al_at(b, 7))
                                else None
                            )
                            if al_num_eq(al_at(a, 4), al_at(b, 4))
                            else None
                        )
                        if al_num_eq(al_at(a, 3), al_at(b, 3))
                        else None
                    )
                    if al_eq(al_at(a, 2), al_at(b, 2))
                    else None
                )
                if al_eq(al_at(a, 1), al_at(b, 1))
                else None
            )
            if al_num_eq(al_at(a, 0), al_at(b, 0))
            else None
        )
    )

# Collect bitmask of keys in `ks` that are missing from `other`, for union tainting at CFG merge.
# local
def xav_a64_ptr_only_b_loop(ks: XaiIntList, other: XaiIntIntMap, unk: int) -> int:
    if (ks is None):
        return unk
    else:
        k = head(ks)
        return xav_a64_ptr_only_b_loop(tail(ks), other, (unk if (k in other) else (unk | xav_bit(k))))

# Merge two `tc-ptrs` or `stk-ptrs` maps over their key UNION: identical offsets stay exact; one-sided or
# disagreeing keys are tainted into `unk` (with `crec-keep` masking registers proven valid catch records on both edges).
# local
def xav_a64_ptr_merge_a(ks: XaiIntList, a: XaiIntIntMap, b: XaiIntIntMap, crec_keep: int, acc: XaiIntIntMap, unk: int) -> tuple[XaiIntIntMap, int]:
    if (ks is None):
        return (acc, unk)
    else:
        k = head(ks)
        if ((k in b) and al_num_eq(a.get(k), b.get(k))):
            return xav_a64_ptr_merge_a(tail(ks), a, b, crec_keep, map_put(acc, k, a.get(k)), unk)
        elif (not al_num_eq((crec_keep & xav_bit(k)), 0)):
            return xav_a64_ptr_merge_a(tail(ks), a, b, crec_keep, acc, unk)
        else:
            return xav_a64_ptr_merge_a(tail(ks), a, b, crec_keep, acc, (unk | xav_bit(k)))

# Collect bitmask of GPRs mapped to exact catch-record base offset `8704` in `tc-ptrs`.
# local
def xav_a64_tc_crec_mask(ks: XaiIntList, tc: XaiIntIntMap, acc: int) -> int:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return xav_a64_tc_crec_mask(tail(ks), tc, ((acc | xav_bit(k)) if al_num_eq(tc.get(k), 8704) else acc))

# Merge two AArch64 abstract states at a CFG join; fails closed when stack depth or frame status disagrees.
# local
def xav_a64_st_merge(a: list[Any], b: list[Any], fn_name: str, blk: int) -> tuple[bool, list[Any], str]:
    if (not (al_num_eq(al_at(a, 0), al_at(b, 0)) and
        al_eq(al_at(a, 1), al_at(b, 1)) and
        al_eq(al_at(a, 2), al_at(b, 2)) and
        al_num_eq(al_at(a, 3), al_at(b, 3)))):
        return (None, a, (fn_name + "@B" + str(blk) + ": stack/frame mismatch at CFG merge (sp=" + str(al_at(a, 0)) + " vs " + str(al_at(b, 0)) + ", framed=" + str(al_at(a, 1)) + " vs " + str(al_at(b, 1)) + ")"))
    elif al_truthy(xav_a64_st_eq_p(a, b)):
        return (True, a, "")
    elif al_eq(xav_a64_hstk_merge(al_at(a, 26), al_at(b, 26)), sym("unk")):
        return (None, a, (fn_name + "@B" + str(blk) + ": catch handler stack mismatch at CFG merge"))
    else:
        nu, num = ((al_at(a, 6), al_at(a, 7)) if al_eq(al_at(a, 6), al_at(b, 6)) else (({}, 0) if al_num_eq((al_at(a, 7) & al_at(b, 7)), 0) else xav_a64_ubnd_merge_loop(map_keys(al_at(a, 6)), al_at(a, 6), al_at(b, 6), {}, 0)))
        crec_a = (al_at(a, 19) | (
            0
            if al_num_eq((al_at(a, 20) & 8), 0)
            else xav_a64_tc_crec_mask(map_keys(al_at(a, 14)), al_at(a, 14), 0)
        ))
        crec_b = (al_at(b, 19) | (
            0
            if al_num_eq((al_at(b, 20) & 8), 0)
            else xav_a64_tc_crec_mask(map_keys(al_at(b, 14)), al_at(b, 14), 0)
        ))
        ncrec = (crec_a & crec_b)
        not_crec = (ncrec ^ 2147483647)
        diff_bm = (((al_at(a, 17) ^ al_at(b, 17)) | ((al_at(a, 18) ^ al_at(b, 18)) | (crec_a ^ crec_b))) & not_crec)
        unk0 = (((al_at(a, 16) | al_at(b, 16)) & not_crec) | diff_bm)
        ntc, unk1b = (
    (al_at(a, 14), (unk0 & not_crec))
    if al_eq(al_at(a, 14), al_at(b, 14))
    else (
        lambda ntc0, unk1:
            (ntc0, (xav_a64_ptr_only_b_loop(map_keys(al_at(b, 14)), al_at(a, 14), unk1) & not_crec))
    )(*(xav_a64_ptr_merge_a(map_keys(al_at(a, 14)), al_at(a, 14), al_at(b, 14), ncrec, {}, unk0)))
)
        nstk, unk3 = (
    (al_at(a, 15), unk1b)
    if al_eq(al_at(a, 15), al_at(b, 15))
    else (
        lambda nstk0, unk2:
            (nstk0, xav_a64_ptr_only_b_loop(map_keys(al_at(b, 15)), al_at(a, 15), unk2))
    )(*(xav_a64_ptr_merge_a(map_keys(al_at(a, 15)), al_at(a, 15), al_at(b, 15), 0, {}, unk1b)))
)
        cs_saves = (al_at(a, 5) if al_eq(al_at(a, 5), al_at(b, 5)) else ({} if (al_num_eq(al_len(al_at(a, 5)), 0) or al_num_eq(al_len(al_at(b, 5)), 0)) else xav_a64_map_eq_inter_loop(map_keys(al_at(a, 5)), al_at(a, 5), al_at(b, 5), {})))
        hp_pre = xav_a64_hp_pre_merge(al_at(a, 8), al_at(b, 8))
        consts0 = (al_at(a, 13) if al_eq(al_at(a, 13), al_at(b, 13)) else ({} if (al_num_eq(al_len(al_at(a, 13)), 0) or al_num_eq(al_len(al_at(b, 13)), 0)) else xav_a64_map_eq_inter_loop(map_keys(al_at(a, 13)), al_at(a, 13), al_at(b, 13), {})))
        consts = xav_a64_merge_disc_consts(
            consts0,
            al_at(a, 13),
            al_at(b, 13),
            al_at(a, 23),
            al_at(b, 23),
            al_at(a, 25),
            al_at(b, 25)
        )
        hp_rem = (al_at(a, 10) if (al_at(a, 10) < al_at(b, 10)) else al_at(b, 10))
        same_x9s = (al_bool((al_at(a, 21) < 0)) and al_bool(al_num_eq(al_at(a, 21), al_at(b, 21))))
        nx9s = (al_at(a, 21) if al_truthy(same_x9s) else 0)
        nflags = xav_a64_flags_merge(al_at(a, 20), al_at(b, 20), same_x9s)
        nelig, neslots, ntcf = xav_a64_elig_merge(a, b)
        return (True, xav_a64_mk_st(al_at(a, 0), al_at(a, 1), al_at(a, 2), al_at(a, 3), (al_at(a, 4) | al_at(b, 4)), cs_saves, nu, num, hp_pre, (al_at(a, 9) & al_at(b, 9)), hp_rem, (al_at(a, 11) & al_at(b, 11)), (al_at(a, 12) & al_at(b, 12)), consts, ntc, nstk, unk3, (al_at(a, 17) & al_at(b, 17)), (al_at(a, 18) & al_at(b, 18)), ncrec, nflags, nx9s, nelig, neslots, ntcf, (al_at(a, 25) | al_at(b, 25)), xav_a64_hstk_merge(al_at(a, 26), al_at(b, 26)), (al_at(a, 27) & al_at(b, 27)), (al_at(a, 28) | al_at(b, 28)), (al_at(a, 29) & al_at(b, 29)), (al_at(a, 30) & al_at(b, 30)), xav_a64_hdlv_merge(a, b), xav_us_union(al_at(a, 32), al_at(b, 32)), (al_at(a, 33) | al_at(b, 33))), "")

# Return true when byte span `[elo, ehi)` is completely contained within audited public writable Thread-Context
# (`x28`) slots (Appendix B of docs/AIR.md: 200=extra-argc, 208=catch-top, 216=mv-count, 224=mv-marker,
# 232..263=mv-roots, 328=sandbox-fuel, 512..8703=extra-args [zero control/cap fields], 8704..8735=initial
# catch frame; FFI slots 70016/70024/70056 forbidden under --strict-unpriv). Rejects wide stores spilling out.
# local
def xav_a64_tc_store_span_ok_p(elo: int, ehi: int, strict_p: bool) -> bool:
    w = al_wrap((ehi - elo))
    return (
        (
            al_bool(al_num_eq(w, 8)) and
            (
                al_bool(al_num_eq(elo, 200)) or
                (
                    al_bool(al_num_eq(elo, 208)) or
                    (
                        al_bool(al_num_eq(elo, 216)) or
                        (
                            al_bool(al_num_eq(elo, 224)) or
                            (
                                al_bool(al_num_eq(elo, 328)) or
                                (
                                    al_bool((not al_truthy(strict_p))) and
                                    (
                                        al_bool(al_num_eq(elo, 70016)) or
                                        (al_bool(al_num_eq(elo, 70024)) or al_bool(al_num_eq(elo, 70056)))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        ) or
        (
            (al_bool((elo >= 232)) and (al_bool((ehi <= 264)) and al_bool(al_num_eq((elo & 7), 0)))) or
            (
                (al_bool((elo >= 512)) and (al_bool((ehi <= 8704)) and al_bool(al_num_eq((elo & 7), 0)))) or
                (al_bool((elo >= 8704)) and (al_bool((ehi <= 8736)) and al_bool(al_num_eq((elo & 7), 0))))
            )
        )
    )

# Compute `[lo, hi)` byte bounds of a memory store relative to its base register, or `(values nil -1 0 0)`.
# local
def xav_a64_store_span(ins: list[Any]) -> tuple[bool, int, int, int]:
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-d")):
        o = xav_i3(ins)
        return (True, xav_i2(ins), o, al_wrap((o + 8)))
    elif al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-s")):
        o = xav_i3(ins)
        return (True, xav_i2(ins), o, al_wrap((o + 4)))
    elif al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-h")):
        o = xav_i3(ins)
        return (True, xav_i2(ins), o, al_wrap((o + 2)))
    elif al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-b")):
        o = xav_i3(ins)
        return (True, xav_i2(ins), o, al_wrap((o + 1)))
    elif al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("str-q")):
        o = xav_i3(ins)
        return (True, xav_i2(ins), o, al_wrap((o + 16)))
    elif al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-d-off")):
        o = al_wrap((8 * xav_i4(ins)))
        return (True, xav_i3(ins), o, al_wrap((o + 16)))
    elif al_equal(__xar_case_k, sym("stp-q-off")):
        o = al_wrap((16 * xav_i4(ins)))
        return (True, xav_i3(ins), o, al_wrap((o + 32)))
    elif al_equal(__xar_case_k, sym("stp-pre")):
        o = al_wrap((8 * xav_i4(ins)))
        return (True, xav_i3(ins), o, al_wrap((o + 16)))
    else:
        return (None, -1, 0, 0)

# Return the index register `Rm` of a register-offset load or store (`ldr-r*`, `ldrs*-r*`, `str-r*`), or -1. The
# address is `Rn + (Rm << s)`, so with `s = 0` the index is as much an address operand as the base.
# local
def xav_a64_dyn_index(ins: list[Any]) -> int:
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")):
        return xav_i3(ins)
    else:
        return -1

# True when GPR `r` (0..30) holds a frame, stack, TC, catch or unknown-offset pointer (x28, x29, `tc-ptrs`, `stk-ptrs`,
# `unk-m`, `ctop-m`, `ccand-m`, `crec-m`), which no indexed or atomic store may use as an address operand.
# local
def xav_a64_frame_ptr_reg_p(r: int, st: list[Any]) -> bool:
    return (
        al_bool(al_num_eq(r, 28)) or
        (
            al_bool(al_num_eq(r, 29)) or
            (
                al_bool(al_num_eq(r, 30)) or
                (
                    al_bool((r in al_at(st, 14))) or
                    (
                        al_bool((r in al_at(st, 15))) or
                        (
                            al_bool((r < 31)) and
                            al_bool((not al_num_eq(((al_at(st, 16) | (al_at(st, 17) | (al_at(st, 18) | al_at(st, 19)))) & xav_bit(r)), 0)))
                        )
                    )
                )
            )
        )
    )

# Return base register for an indexed or atomic store (`str-r*`, `stlr-*`, `stlxr-*`, LSE atomics), or -1.
# local
def xav_a64_dyn_store_base(ins: list[Any]) -> int:
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("stlr-b")):
        return xav_i2(ins)
    elif al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")) or al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")) or al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
        return xav_i3(ins)
    else:
        return -1

# Return the bitmask of the GPR keys (0..30) of register map `m` (an unordered map-fold over its keys).
# local
def xav_a64_map_bitmask(m: XaiIntIntMap) -> int:
    if al_num_eq(al_len(m), 0):
        return 0
    else:
        return al_map_fold((lambda acc, r, _v: ((acc | xav_bit(r)) if ((r >= 0) and (r < 31)) else acc)), 0, m)

# Return the bitmask of all GPRs (0..30) holding tracked or unknown TC/frame/stack/catch pointer provenance.
# local
def xav_a64_all_ptr_mask(st: list[Any]) -> int:
    return (1879048192 | (al_at(st, 16) | (al_at(st, 17) | (al_at(st, 18) | (al_at(st, 19) | ((0 if (al_len(al_at(st, 14)) <= 1) else xav_a64_map_bitmask(al_at(st, 14))) | xav_a64_map_bitmask(al_at(st, 15))))))))

# Resolve a stack base register (`31`=SP, `29`=FP when framed, or `stk-ptrs`) to its entry-SP-relative offset.
# local
def xav_a64_stk_base_off(base: int, st: list[Any]) -> tuple[bool, int]:
    if al_num_eq(base, 31):
        return (True, al_at(st, 0))
    elif (al_num_eq(base, 29) and al_truthy(al_at(st, 1))):
        return (True, al_at(st, 3))
    elif (base in al_at(st, 15)):
        return (True, (al_at(st, 15)).get(base))
    else:
        return (None, 0)

# True when `[base + disp]` is the thread-context word at byte offset `off` in state `st` (through x28 or an exact
# `tc-ptrs` copy of it).
# local
def xav_a64_tc_off_p(st: list[Any], base, disp, off: int) -> bool:
    return (
        (
            (
                (al_bool(al_num_eq(base, 28)) and al_bool(al_num_eq(disp, off))) or
                (
                    al_bool((base in al_at(st, 14))) and
                    al_bool(al_num_eq(al_wrap(((al_at(st, 14)).get(base) + disp)), off))
                )
            )
            if al_truthy(fixnump(disp))
            else None
        )
        if al_truthy(fixnump(base))
        else None
    )

# True when TC store `ins` at offset `elo` may write the sandbox fuel word: only a whole `str-x` / `stur-x` of a GPR
# holding the current fuel minus a positive immediate (fuel-m bits 30..59), the compiler's fuel tick, so guest code
# can never reset or raise its own budget (W6-A R3).
# local
def xav_a64_fuel_store_ok_p(ins: list[Any], st: list[Any], elo: int) -> bool:
    rt = xav_i1(ins)
    return (
        (
            (
                (al_bool((rt < 30)) and al_bool((not al_num_eq(((al_at(st, 29) >> 30) & xav_bit(rt)), 0))))
                if al_truthy(fixnump(rt))
                else None
            )
            if al_num_eq(elo, 328)
            else None
        )
        if (al_eq(head(ins), sym("str-x")) or al_eq(head(ins), sym("stur-x")))
        else None
    )

# True when local label `lbl` of `imap` starts a block whose first instruction calls or branches to
# rt_sandbox_fuel_err (a cold fuel-exhaustion stub).
# local
def xav_a64_fuel_stub_p(imap: list[Any], lbl, i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif al_truthy((
        lambda ins:
            (al_eq(head(ins), sym("lbl")) and al_equal(xav_lbl_key(xav_i1(ins)), xav_lbl_key(lbl)))
    )(al_at(imap, i))):
        j = xav_a64_skip_lbl_idx(imap, al_wrap((i + 1)), n)
        return (
            (
                lambda nx:
                    (
                        (al_eq(head(nx), sym("bl")) or al_eq(head(nx), sym("b"))) and
                        al_equal(xav_i1(nx), "rt_sandbox_fuel_err")
                    )
            )(al_at(imap, j))
            if (j < n)
            else None
        )
    else:
        return xav_a64_fuel_stub_p(imap, lbl, al_wrap((i + 1)), n)

# First index at or after `i` (below `n`) of `imap` that is no `lbl` pseudo-instruction.
# local
def xav_a64_skip_lbl_idx(imap: list[Any], i: int, n: int) -> int:
    if ((i < n) and al_eq(head(al_at(imap, i)), sym("lbl"))):
        return xav_a64_skip_lbl_idx(imap, al_wrap((i + 1)), n)
    else:
        return i

# Fuel tick shape check of instruction `i` of block `[s, ..)` in state `st` (before it): "" unless it stores to the
# fuel word [x28 + 328] without the instruction before it being the `subs-i` that produced the stored register (its
# flags reach the check) and the one after it `b.lt` to rt_sandbox_fuel_err or a cold stub calling it, the compiler
# fuel tick; without that trap a guest could keep storing smaller budgets past zero until the signed fuel wraps.
# local
def xav_a64_fuel_tick_err(imap: list[Any], s: int, i: int, st: list[Any], fn_name: str) -> str:
    ins = al_at(imap, i)
    if (not ((al_eq(head(ins), sym("str-x")) or al_eq(head(ins), sym("stur-x"))) and
        al_truthy(xav_a64_tc_off_p(st, xav_i2(ins), xav_i3(ins), 328)))):
        return ""
    else:
        n = al_len(imap)
        rt = xav_i1(ins)
        pv = (al_at(imap, al_wrap((i - 1))) if (i > s) else [sym("none")])
        nx = (al_at(imap, al_wrap((i + 1))) if (al_wrap((i + 1)) < n) else [sym("none")])
        tgt = (xav_i2(nx) if al_eq(head(nx), sym("bcond")) else None)
        if (not (al_eq(head(pv), sym("subs-i")) and al_equal(xav_i1(pv), rt))):
            return (fn_name + "@" + str(i) + ": sandbox fuel [x28 + 328] store not directly after the subs-i of its fuel tick")
        elif (not (al_eq(head(nx), sym("bcond")) and
            (al_equal(xav_i1(nx), "lt") or al_equal(xav_i1(nx), "l")) and
            (al_equal(tgt, "rt_sandbox_fuel_err") or al_truthy(xav_a64_fuel_stub_p(imap, tgt, 0, n))))):
            return (fn_name + "@" + str(i) + ": sandbox fuel [x28 + 328] store not directly followed by the b.lt" + " rt_sandbox_fuel_err trap of its fuel tick")
        else:
            return ""

# Sandbox fuel copies (slot 29) after `ins` from state `st` (`wmask` its GPR write mask): bits 0..29 mark x0..x29
# equal to the current fuel [x28 + 328] (a qword load of it, or a copy), bits 30..59 mark them holding it minus a
# positive immediate (one flag-setting `subs-i` of a current-fuel copy, the compiler tick, or a copy); the fuel store
# leaves its source the only copy equal to the new fuel, and a call (whose callee ticks the fuel) or any other write
# drops the marks.
# local
def xav_a64_step_fuel(ins: list[Any], st: list[Any], wmask: int) -> int:
    op = head(ins)
    fm = al_at(st, 29)
    keep = ((wmask ^ -1) & 1073741823)
    f0 = ((fm & keep) | al_wrap((((fm >> 30) & keep) << 30)))
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("blr")):
        return 0
    elif al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")):
        rd = xav_i1(ins)
        if (al_truthy(fixnump(rd)) and
            (rd < 30) and
            al_truthy(xav_a64_tc_off_p(st, xav_i2(ins), xav_i3(ins), 328))):
            return (f0 | xav_bit(rd))
        else:
            return f0
    elif al_equal(__xar_case_k, sym("subs-i")):
        rd = xav_i1(ins)
        rn = xav_i2(ins)
        k = xav_i3(ins)
        if ((rd < 30) and
            (rn < 30) and
            al_truthy(fixnump(k)) and
            (k >= 1) and
            (not al_num_eq((fm & xav_bit(rn)), 0))):
            return (f0 | al_wrap((xav_bit(rd) << 30)))
        else:
            return f0
    elif al_equal(__xar_case_k, sym("mov-rr")):
        rd = xav_i1(ins)
        rn = xav_i2(ins)
        if ((rd < 30) and (rn < 30)):
            return (f0 | ((0 if al_num_eq((fm & xav_bit(rn)), 0) else xav_bit(rd)) | (0 if al_num_eq(((fm >> 30) & xav_bit(rn)), 0) else al_wrap((xav_bit(rd) << 30)))))
        else:
            return f0
    elif al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-x")):
        rt = xav_i1(ins)
        if (al_truthy(fixnump(rt)) and
            (rt < 30) and
            al_truthy(xav_a64_tc_off_p(st, xav_i2(ins), xav_i3(ins), 328))):
            return xav_bit(rt)
        else:
            return f0
    else:
        return f0

# Invalidate any callee-saved slot entry in `cs-saves` whose 8-byte slot overlaps `[lo, hi)` (except `keep1`/`keep2`).
# local
def xav_a64_inval_cs_slots(ks: XaiIntList, cs: XaiIntIntMap, lo: int, hi: int, keep1: int, keep2: int) -> XaiIntIntMap:
    if (ks is None):
        return cs
    else:
        r = head(ks)
        off = cs.get(r)
        if ((not al_num_eq(r, keep1)) and
            (not al_num_eq(r, keep2)) and
            (off < hi) and
            (al_wrap((off + 8)) > lo)):
            return xav_a64_inval_cs_slots(tail(ks), map_del(cs, r), lo, hi, keep1, keep2)
        else:
            return xav_a64_inval_cs_slots(tail(ks), cs, lo, hi, keep1, keep2)

# Update callee-saved `(cs-dirty, cs-saves)` across one instruction in unified entry-SP-relative coordinates
# (covering `x29`, `sp`, and derived `stk-ptrs` saves, reloads, and clobbering stores).
# local
def xav_a64_step_cs(ins: list[Any], st: list[Any], wmask: int) -> tuple[int, XaiIntIntMap]:
    op = head(ins)
    dirty = al_at(st, 4)
    saves = al_at(st, 5)
    if (al_eq(op, sym("stur-x")) or al_eq(op, sym("str-x"))):
        is_stk, boff = xav_a64_stk_base_off(xav_i2(ins), st)
        if (not al_truthy(is_stk)):
            return (dirty, saves)
        else:
            rt = xav_i1(ins)
            off = al_wrap((boff + xav_i3(ins)))
            is_save = (
                al_bool((rt >= 19)) and
                (al_bool((rt <= 25)) and al_bool(al_num_eq((dirty & xav_bit(al_wrap((rt - 19)))), 0)))
            )
            s1 = xav_a64_inval_cs_slots(map_keys(saves), saves, off, al_wrap((off + 8)), (rt if al_truthy(is_save) else -1), -1)
            return (dirty, (map_put(s1, rt, off) if al_truthy(is_save) else s1))
    elif al_eq(op, sym("stp-off")):
        is_stk, boff = xav_a64_stk_base_off(xav_i3(ins), st)
        if (not al_truthy(is_stk)):
            return (dirty, saves)
        else:
            r1 = xav_i1(ins)
            r2 = xav_i2(ins)
            off = al_wrap((boff + al_wrap((8 * xav_i4(ins)))))
            s1_ok = (
                al_bool((r1 >= 19)) and
                (al_bool((r1 <= 25)) and al_bool(al_num_eq((dirty & xav_bit(al_wrap((r1 - 19)))), 0)))
            )
            s2_ok = (
                al_bool((r2 >= 19)) and
                (al_bool((r2 <= 25)) and al_bool(al_num_eq((dirty & xav_bit(al_wrap((r2 - 19)))), 0)))
            )
            s0 = xav_a64_inval_cs_slots(map_keys(saves), saves, off, al_wrap((off + 16)), (r1 if al_truthy(s1_ok) else -1), (r2 if al_truthy(s2_ok) else -1))
            s1 = (map_put(s0, r1, off) if al_truthy(s1_ok) else s0)
            s2 = (map_put(s1, r2, al_wrap((off + 8))) if al_truthy(s2_ok) else s1)
            return (dirty, s2)
    elif (al_eq(op, sym("ldur-x")) or al_eq(op, sym("ldr-x"))):
        rt = xav_i1(ins)
        is_stk, boff = xav_a64_stk_base_off(xav_i2(ins), st)
        if (al_truthy(is_stk) and (rt >= 19) and (rt <= 25)):
            b = xav_bit(al_wrap((rt - 19)))
            off = al_wrap((boff + xav_i3(ins)))
            if ((rt in saves) and al_num_eq(saves.get(rt), off)):
                return ((dirty & (b ^ 32767)), saves)
            else:
                return ((dirty | b), saves)
        else:
            return ((dirty | ((wmask >> 19) & 127)), saves)
    elif al_eq(op, sym("ldp-off")):
        is_stk, boff = xav_a64_stk_base_off(xav_i3(ins), st)
        if (not al_truthy(is_stk)):
            return ((dirty | ((wmask >> 19) & 127)), saves)
        else:
            r1 = xav_i1(ins)
            r2 = xav_i2(ins)
            off = al_wrap((boff + al_wrap((8 * xav_i4(ins)))))
            d1 = (
                (
                    lambda b:
                        ((dirty & (b ^ 32767)) if ((r1 in saves) and al_num_eq(saves.get(r1), off)) else (dirty | b))
                )(xav_bit(al_wrap((r1 - 19))))
                if ((r1 >= 19) and (r1 <= 25))
                else dirty
            )
            d2 = (
                (
                    lambda b:
                        (
                            (d1 & (b ^ 32767))
                            if ((r2 in saves) and al_num_eq(saves.get(r2), al_wrap((off + 8))))
                            else (d1 | b)
                        )
                )(xav_bit(al_wrap((r2 - 19))))
                if ((r2 >= 19) and (r2 <= 25))
                else d1
            )
            return (d2, saves)
    elif (al_eq(op, sym("movz")) or
        al_eq(op, sym("mov-rr")) or
        al_eq(op, sym("add-i")) or
        al_eq(op, sym("sub-i")) or
        al_eq(op, sym("cmp-i")) or
        al_eq(op, sym("cmp-r")) or
        al_eq(op, sym("lbl")) or
        al_eq(op, sym("bl")) or
        al_eq(op, sym("blr")) or
        al_eq(op, sym("tst-bm")) or
        al_eq(op, sym("and-bm")) or
        al_eq(op, sym("cset")) or
        al_eq(op, sym("movk")) or
        al_eq(op, sym("ubfm")) or
        al_eq(op, sym("sbfm"))):
        return ((dirty | ((wmask >> 19) & 127)), saves)
    else:
        is_st, base, lo, hi = xav_a64_store_span(ins)
        is_stk, boff = (xav_a64_stk_base_off(base, st) if al_truthy(is_st) else (None, 0))
        s1 = (
            xav_a64_inval_cs_slots(map_keys(saves), saves, al_wrap((boff + lo)), al_wrap((boff + hi)), -1, -1)
            if al_truthy(is_stk)
            else saves
        )
        cs_w = ((wmask >> 19) & 127)
        return ((dirty | cs_w), s1)

# Return the `cs-dirty` bit (7..14) of callee-saved FP/SIMD register `r` in 8..15 (AAPCS64 preserves the low 64 bits
# d8..d15 of v8..v15), or 0 for any other register.
# local
def xav_a64_fp_cs_bit(r) -> int:
    if (al_truthy(fixnump(r)) and (r >= 8) and (r <= 15)):
        return xav_bit(al_wrap((r - 1)))
    else:
        return 0

# Return the bit of FP/SIMD register `r` (0..31), or 0.
# local
def xav_a64_vbit(r) -> int:
    if (al_truthy(fixnump(r)) and (r >= 0) and (r <= 31)):
        return xav_bit(r)
    else:
        return 0

# Return the bitmask of FP/SIMD destination registers v0..v31 written by `ins` (scalar FP ops, FP loads, NEON lane and
# vector ops, `fmov-dx`/`scvtf-dx`/`v-dup-gpr` from a GPR); `bl`/`blr` count none here.
def xav_a64_fp_dest_mask(ins: list[Any]) -> int:
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("and-bm")):
        return 0
    elif al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("scvtf-dx")) or al_equal(__xar_case_k, sym("fsqrt-s")) or al_equal(__xar_case_k, sym("fmov-ss")) or al_equal(__xar_case_k, sym("fmov-sx")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")) or al_equal(__xar_case_k, sym("fcvt-sh")) or al_equal(__xar_case_k, sym("fcvt-hs")) or al_equal(__xar_case_k, sym("cnt-8b")) or al_equal(__xar_case_k, sym("addv-8b")) or al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")) or al_equal(__xar_case_k, sym("v-sha1c")) or al_equal(__xar_case_k, sym("v-sha1p")) or al_equal(__xar_case_k, sym("v-sha1m")) or al_equal(__xar_case_k, sym("v-sha1su0")) or al_equal(__xar_case_k, sym("v-sha256h")) or al_equal(__xar_case_k, sym("v-sha256h2")) or al_equal(__xar_case_k, sym("v-sha256su1")) or al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fmsub-s")) or al_equal(__xar_case_k, sym("fcsel-d")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("v-mov")) or al_equal(__xar_case_k, sym("v-fcvtl")) or al_equal(__xar_case_k, sym("v-fcvtl2")) or al_equal(__xar_case_k, sym("v-sxtl")) or al_equal(__xar_case_k, sym("v-addp-d")) or al_equal(__xar_case_k, sym("v-faddp-d")) or al_equal(__xar_case_k, sym("v-rev32")) or al_equal(__xar_case_k, sym("v-sha1h")) or al_equal(__xar_case_k, sym("v-sha1su1")) or al_equal(__xar_case_k, sym("v-sha256su0")) or al_equal(__xar_case_k, sym("v-dup-s")) or al_equal(__xar_case_k, sym("v-dup-d")) or al_equal(__xar_case_k, sym("v-movi0")) or al_equal(__xar_case_k, sym("fmov-di")) or al_equal(__xar_case_k, sym("v-fcvtl-h")) or al_equal(__xar_case_k, sym("v-fcvtl2-h")) or al_equal(__xar_case_k, sym("v-fcvtn-h")) or al_equal(__xar_case_k, sym("v-fcvtn2-h")) or al_equal(__xar_case_k, sym("v-smull-h8")) or al_equal(__xar_case_k, sym("v-smull2-h8")) or al_equal(__xar_case_k, sym("v-smull-s4")) or al_equal(__xar_case_k, sym("v-smull2-s4")) or al_equal(__xar_case_k, sym("v-addp-s4")) or al_equal(__xar_case_k, sym("v-sdot-s4")) or al_equal(__xar_case_k, sym("v-zip1-d")) or al_equal(__xar_case_k, sym("v-saddlp-s4")):
        return xav_a64_vbit(xav_i1(ins))
    elif al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("ldp-q-off")):
        return (xav_a64_vbit(xav_i1(ins)) | xav_a64_vbit(xav_i2(ins)))
    elif al_equal(__xar_case_k, sym("v-add")) or al_equal(__xar_case_k, sym("v-sub")) or al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")) or al_equal(__xar_case_k, sym("v-cmeq")) or al_equal(__xar_case_k, sym("v-cmgt")) or al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fmls")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")) or al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")) or al_equal(__xar_case_k, sym("v-bsl")) or al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")) or al_equal(__xar_case_k, sym("v-dup-gpr")) or al_equal(__xar_case_k, sym("v-ushr")) or al_equal(__xar_case_k, sym("v-usra")) or al_equal(__xar_case_k, sym("v-dup-elt")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fsqrt")):
        return xav_a64_vbit(xav_i2(ins))
    elif al_equal(__xar_case_k, sym("v-eor")):
        return xav_a64_vbit((xav_i1(ins) if al_num_eq(xav_list_len(ins), 4) else xav_i2(ins)))
    else:
        return 0

# Return the d8..d15 `cs-dirty` bits (7..14) for the FP/SIMD destinations of `ins` (xav-a64-fp-dest-mask).
# local
def xav_a64_fp_cs_wmask(ins: list[Any]) -> int:
    return ((xav_a64_fp_dest_mask(ins) >> 1) & 32640)

# Return the bitmask of FP/SIMD source registers of an FP/SIMD compute op or FP-to-GPR move `ins` (accumulating,
# SHA and high-half-inserting `v-fcvtn2-h` ops also read their destination); 0 for loads/stores, GPR-to-FP moves, immediates.
# local
def xav_a64_fp_src_mask(ins: list[Any]) -> int:
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fsqrt-s")) or al_equal(__xar_case_k, sym("fmov-ss")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")) or al_equal(__xar_case_k, sym("fcvt-sh")) or al_equal(__xar_case_k, sym("fcvt-hs")) or al_equal(__xar_case_k, sym("cnt-8b")) or al_equal(__xar_case_k, sym("addv-8b")) or al_equal(__xar_case_k, sym("v-mov")) or al_equal(__xar_case_k, sym("v-fcvtl")) or al_equal(__xar_case_k, sym("v-fcvtl2")) or al_equal(__xar_case_k, sym("v-fcvtl-h")) or al_equal(__xar_case_k, sym("v-fcvtl2-h")) or al_equal(__xar_case_k, sym("v-fcvtn-h")) or al_equal(__xar_case_k, sym("v-sxtl")) or al_equal(__xar_case_k, sym("v-addp-d")) or al_equal(__xar_case_k, sym("v-faddp-d")) or al_equal(__xar_case_k, sym("v-rev32")) or al_equal(__xar_case_k, sym("v-sha1h")) or al_equal(__xar_case_k, sym("v-dup-s")) or al_equal(__xar_case_k, sym("v-dup-d")) or al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvtzs-xd")) or al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("v-umov-d")) or al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("v-smov-s")) or al_equal(__xar_case_k, sym("v-saddlp-s4")):
        return xav_a64_vbit(xav_i2(ins))
    elif al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")) or al_equal(__xar_case_k, sym("fcsel-d")) or al_equal(__xar_case_k, sym("v-smull-h8")) or al_equal(__xar_case_k, sym("v-smull2-h8")) or al_equal(__xar_case_k, sym("v-smull-s4")) or al_equal(__xar_case_k, sym("v-smull2-s4")) or al_equal(__xar_case_k, sym("v-addp-s4")) or al_equal(__xar_case_k, sym("v-zip1-d")):
        return (xav_a64_vbit(xav_i2(ins)) | xav_a64_vbit(xav_i3(ins)))
    elif al_equal(__xar_case_k, sym("v-sha1c")) or al_equal(__xar_case_k, sym("v-sha1p")) or al_equal(__xar_case_k, sym("v-sha1m")) or al_equal(__xar_case_k, sym("v-sha1su0")) or al_equal(__xar_case_k, sym("v-sha256h")) or al_equal(__xar_case_k, sym("v-sha256h2")) or al_equal(__xar_case_k, sym("v-sha256su1")) or al_equal(__xar_case_k, sym("v-sdot-s4")):
        return (xav_a64_vbit(xav_i1(ins)) | (xav_a64_vbit(xav_i2(ins)) | xav_a64_vbit(xav_i3(ins))))
    elif al_equal(__xar_case_k, sym("v-sha1su1")) or al_equal(__xar_case_k, sym("v-sha256su0")) or al_equal(__xar_case_k, sym("v-fcvtn2-h")):
        return (xav_a64_vbit(xav_i1(ins)) | xav_a64_vbit(xav_i2(ins)))
    elif al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fmsub-s")):
        return (xav_a64_vbit(xav_i2(ins)) | (xav_a64_vbit(xav_i3(ins)) | xav_a64_vbit(xav_i4(ins))))
    elif al_equal(__xar_case_k, sym("v-add")) or al_equal(__xar_case_k, sym("v-sub")) or al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")) or al_equal(__xar_case_k, sym("v-cmeq")) or al_equal(__xar_case_k, sym("v-cmgt")) or al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")) or al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")):
        return (xav_a64_vbit(xav_i3(ins)) | xav_a64_vbit(xav_i4(ins)))
    elif al_equal(__xar_case_k, sym("v-eor")):
        if al_num_eq(xav_list_len(ins), 4):
            return (xav_a64_vbit(xav_i2(ins)) | xav_a64_vbit(xav_i3(ins)))
        else:
            return (xav_a64_vbit(xav_i3(ins)) | xav_a64_vbit(xav_i4(ins)))
    elif al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fmls")) or al_equal(__xar_case_k, sym("v-bsl")):
        return (xav_a64_vbit(xav_i2(ins)) | (xav_a64_vbit(xav_i3(ins)) | xav_a64_vbit(xav_i4(ins))))
    elif al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")) or al_equal(__xar_case_k, sym("v-ushr")) or al_equal(__xar_case_k, sym("v-dup-elt")) or al_equal(__xar_case_k, sym("v-fsqrt")):
        return xav_a64_vbit(xav_i3(ins))
    elif al_equal(__xar_case_k, sym("v-usra")):
        return (xav_a64_vbit(xav_i2(ins)) | xav_a64_vbit(xav_i3(ins)))
    else:
        return 0

# Advance `fsa-m` (FP/SIMD registers holding bits of a static label address): a GPR-to-FP move or conversion of a
# `sa-m` register, an FP load of a tainted own stack/TC word, and any FP compute op with a tainted source taint their
# destination; other writes clean it, and calls keep v8..v15 plus any callee-returned `fsa`.
# local
def xav_a64_step_fsa(ins: list[Any], st: list[Any], csa: int) -> int:
    op = head(ins)
    f = al_at(st, 28)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")):
        return f
    elif al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("blr")):
        return ((f & 65280) | ((csa >> 8) & 4294902015))
    else:
        dm = xav_a64_fp_dest_mask(ins)
        if al_num_eq(dm, 0):
            return f
        else:
            f0 = (f & (dm ^ 4294967295))
            sa_raw = al_at(st, 25)
            sa_all = ((sa_raw & 1073741823) | (sa_raw >> 30))
            taint = (lambda __xar_k: (al_bool((not al_num_eq((sa_all & xav_a64_reg_bit(xav_i2(ins), None)), 0))) if al_equal(__xar_k, sym("fmov-dx")) or al_equal(__xar_k, sym("fmov-sx")) or al_equal(__xar_k, sym("scvtf-dx")) else (al_bool((not al_num_eq((sa_all & xav_a64_reg_bit(xav_i3(ins), None)), 0))) if al_equal(__xar_k, sym("v-dup-gpr")) else ((
                lambda b:
                    (
                        lambda ro_f64:
                            (
                                lambda b_t:
                                    (
                                        lambda i_t:
                                            al_or(
                                                (
                                                    al_or(
                                                        xav_a64_load_reads_sa_p(ins, st),
                                                        lambda: (xav_a64_load_reads_hi_p(ins, st) if (al_len(al_at(st, 23)) > 0) else None)
                                                    )
                                                    if (not al_truthy(ro_f64))
                                                    else None
                                                ),
                                                lambda: al_bool((not al_num_eq((sa_all & (b_t | i_t)), 0)))
                                            )
                                    )((xav_a64_reg_bit(xav_i3(ins), None) if (xav_a64_dyn_index(ins) >= 0) else 0))
                            )((0 if al_truthy(ro_f64) else xav_a64_reg_bit(b, None)))
                    )(xav_a64_ro_load_ok_p(ins, al_map_get_or(al_at(st, 13), b, 0), al_at(st, 6), al_at(st, 7)))
            )(nth((3 if (al_eq(op, sym("ldp-d-off")) or al_eq(op, sym("ldp-q-off"))) else 2), ins)) if al_equal(__xar_k, sym("ldr-d")) or al_equal(__xar_k, sym("ldur-d")) or al_equal(__xar_k, sym("ldr-s")) or al_equal(__xar_k, sym("ldur-s")) or al_equal(__xar_k, sym("ldr-q")) or al_equal(__xar_k, sym("ldur-q")) or al_equal(__xar_k, sym("ldr-rd")) or al_equal(__xar_k, sym("ldr-rs")) or al_equal(__xar_k, sym("ldr-rq")) or al_equal(__xar_k, sym("ldp-d-off")) or al_equal(__xar_k, sym("ldp-q-off")) else al_bool((not al_num_eq((f & xav_a64_fp_src_mask(ins)), 0)))))))(op)
            if al_truthy(taint):
                return (f0 | dm)
            else:
                return f0

# True when FP register `r` is a clean (unclobbered) callee-saved d8..d15 register, so storing it records a save.
# local
def xav_a64_fp_cs_clean_p(r, dirty: int) -> bool:
    b = xav_a64_fp_cs_bit(r)
    return (al_bool((b > 0)) and al_bool(al_num_eq((dirty & b), 0)))

# Reload transfer for callee-saved FP register `r` from entry-SP-relative slot `off`: restoring from the exact slot its
# clean value was saved to clears its dirty bit, any other write of d8..d15 sets it.
# local
def xav_a64_fp_cs_reload(r, stk: bool, off: int, dirty: int, saves: XaiIntIntMap) -> int:
    b = xav_a64_fp_cs_bit(r)
    if al_num_eq(b, 0):
        return dirty
    elif (al_truthy(stk) and
        (al_wrap((100 + r)) in saves) and
        al_num_eq(saves.get(al_wrap((100 + r))), off)):
        return (dirty & (b ^ 32767))
    else:
        return (dirty | b)

# Update the d8..d15 part of `(cs-dirty, cs-saves)` (keys 108..115) after the GPR step `xav-a64-step-cs` (which already
# invalidated every save slot a store overlaps): stack saves by `str-d`/`stur-d`/`str-q`/`stur-q`/`stp-d-off`/
# `stp-q-off` of a clean register, exact-slot reloads by `ldr-d`/`ldur-d`/`ldr-q`/`ldur-q`/`ldp-d-off`/`ldp-q-off`.
# local
def xav_a64_step_cs_fp(ins: list[Any], st: list[Any], dirty: int, saves: XaiIntIntMap) -> tuple[int, XaiIntIntMap]:
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("blr")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")):
        return (dirty, saves)
    elif al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-q")):
        is_stk, boff = xav_a64_stk_base_off(xav_i2(ins), st)
        if (al_truthy(is_stk) and al_truthy(xav_a64_fp_cs_clean_p(xav_i1(ins), dirty))):
            return (dirty, map_put(saves, al_wrap((100 + xav_i1(ins))), al_wrap((boff + xav_i3(ins)))))
        else:
            return (dirty, saves)
    elif al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")):
        is_stk, boff = xav_a64_stk_base_off(xav_i3(ins), st)
        if (not al_truthy(is_stk)):
            return (dirty, saves)
        else:
            sc = (8 if al_eq(op, sym("stp-d-off")) else 16)
            off = al_wrap((boff + al_wrap((sc * xav_i4(ins)))))
            r1 = xav_i1(ins)
            r2 = xav_i2(ins)
            s1 = (
                map_put(saves, al_wrap((100 + r1)), off)
                if al_truthy(xav_a64_fp_cs_clean_p(r1, dirty))
                else saves
            )
            return (dirty, (
                map_put(s1, al_wrap((100 + r2)), al_wrap((off + sc)))
                if al_truthy(xav_a64_fp_cs_clean_p(r2, dirty))
                else s1
            ))
    elif al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldur-q")):
        is_stk, boff = xav_a64_stk_base_off(xav_i2(ins), st)
        return (xav_a64_fp_cs_reload(xav_i1(ins), is_stk, al_wrap((boff + xav_i3(ins))), dirty, saves), saves)
    elif al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("ldp-q-off")):
        is_stk, boff = xav_a64_stk_base_off(xav_i3(ins), st)
        sc = (8 if al_eq(op, sym("ldp-d-off")) else 16)
        off = al_wrap((boff + al_wrap((sc * xav_i4(ins)))))
        d1 = xav_a64_fp_cs_reload(xav_i1(ins), is_stk, off, dirty, saves)
        return (xav_a64_fp_cs_reload(xav_i2(ins), is_stk, al_wrap((off + sc)), d1, saves), saves)
    else:
        return ((dirty | xav_a64_fp_cs_wmask(ins)), saves)

# Advance per-GPR unsigned upper bounds `(ubnds, um)` across one AArch64 instruction.
# local
def xav_a64_step_ubnds(ins: list[Any], ubnds: XaiIntIntMap, um: int, wmask: int) -> tuple[XaiIntIntMap, int]:
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("movz")):
        rd = xav_i1(ins)
        imm = xav_i2(ins)
        hw = xav_i3(ins)
        if ((rd < 31) and al_num_eq(hw, 0)):
            return (map_put(ubnds, rd, al_wrap((imm + 1))), (um | xav_bit(rd)))
        else:
            return xav_a64_ubnd_kill(ubnds, um, wmask)
    elif al_equal(__xar_case_k, sym("mov-rr")):
        rd = xav_i1(ins)
        rn = xav_i2(ins)
        if ((rd < 31) and (rn < 31) and (not al_num_eq((um & xav_bit(rn)), 0))):
            return (map_put(ubnds, rd, ubnds.get(rn)), (um | xav_bit(rd)))
        else:
            return xav_a64_ubnd_kill(ubnds, um, wmask)
    elif al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("ubfm")):
        rd = xav_i1(ins)
        rn = xav_i2(ins)
        sub = (ubnds.get(rn) if ((rn < 31) and (not al_num_eq((um & xav_bit(rn)), 0))) else 0)
        ub = (xav_a64_ubnd_alu_val(op, ins, sub) if (rd < 31) else 0)
        if (ub > 0):
            return (map_put(ubnds, rd, ub), (um | xav_bit(rd)))
        else:
            return xav_a64_ubnd_kill(ubnds, um, wmask)
    elif al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("add-i")):
        rd = xav_i1(ins)
        rn = xav_i2(ins)
        if ((rd < 31) and (rn < 31) and (not al_num_eq((um & xav_bit(rn)), 0))):
            ub = xav_a64_ubnd_alu_val(op, ins, ubnds.get(rn))
            if (ub > 0):
                return (map_put(ubnds, rd, ub), (um | xav_bit(rd)))
            else:
                return xav_a64_ubnd_kill(ubnds, um, wmask)
        else:
            return xav_a64_ubnd_kill(ubnds, um, wmask)
    elif al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldr-rb")):
        rd = xav_i1(ins)
        if (rd < 31):
            return (map_put(ubnds, rd, 256), (um | xav_bit(rd)))
        else:
            return (ubnds, um)
    elif al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldr-rh")):
        rd = xav_i1(ins)
        if (rd < 31):
            return (map_put(ubnds, rd, 65536), (um | xav_bit(rd)))
        else:
            return (ubnds, um)
    elif al_equal(__xar_case_k, sym("cset")):
        rd = xav_i1(ins)
        if (rd < 31):
            return (map_put(ubnds, rd, 2), (um | xav_bit(rd)))
        else:
            return (ubnds, um)
    else:
        return xav_a64_ubnd_kill(ubnds, um, wmask)

# Advance tracked small GPR constants `consts` (used for large `sub-ext sp` and `add-r x27` checks), plus the code
# address markers of `adr-lbl` (local labels, and verified function entries / closure dispatchers for the A7 sinks; an
# x9 reader's own entry gets the self marker). `movz`/`movn`/`movk` keep an exact 48-bit sign-extended word exact
# (xav-a64-put-k48); a `movk` on a far-negative marker would drop its high bits and turn a code address into a small
# exact constant (W9-3), so it untracks the register.
# local
def xav_a64_step_consts(ins: list[Any], consts: XaiIntIntMap, wmask: int, fn_entries: XaiStrSet, strict_p: bool, fn_name: str, ro_p: bool, xlens: XaiStrIntMap) -> XaiIntIntMap:
    op = head(ins)
    c0 = xav_a64_consts_inval_cset(consts, wmask)
    if (al_eq(op, sym("adr-lbl")) and
        (xav_i1(ins) < 31) and
        al_truthy(xav_a64_local_lbl_p(xav_i2(ins)))):
        return map_put(c0, xav_i1(ins), xav_a64_code_lbl_mark())
    elif (al_eq(op, sym("adr-lbl")) and
        (xav_i1(ins) < 31) and
        (not al_num_eq(xav_a64_code_addr_mark(xav_i2(ins), fn_entries, strict_p), 0))):
        mk = xav_a64_code_addr_mark(xav_i2(ins), fn_entries, strict_p)
        return map_put(c0, xav_i1(ins), (
            xav_a64_self_entry_mark()
            if (al_num_eq(mk, xav_a64_env_entry_mark()) and al_equal(xav_i2(ins), fn_name))
            else mk
        ))
    elif (al_truthy(ro_p) and
        al_eq(op, sym("adr-lbl")) and
        (xav_i1(ins) < 31) and
        stringp(xav_i2(ins)) and
        al_truthy(xav_amir_user_ns_p(xav_i2(ins), "xba_dfk_"))):
        return map_put(c0, xav_i1(ins), -281474976710667)
    elif (al_truthy(ro_p) and
        al_eq(op, sym("adr-lbl-add")) and
        (xav_i1(ins) < 31) and
        al_equal(xav_i3(ins), 2) and
        stringp(xav_i2(ins)) and
        al_truthy(xav_amir_user_ns_p(xav_i2(ins), "xstr_"))):
        bl = al_map_get_or(xlens, xav_i2(ins), -1)
        if ((bl > 0) and (bl <= 16777215)):
            return map_put(c0, xav_i1(ins), al_wrap((-281474976720000 - bl)))
        else:
            return xav_a64_del_mask_loop(c0, wmask, 0)
    elif ((al_eq(op, sym("add-i")) or al_eq(op, sym("add-i12"))) and
        (xav_i1(ins) < 31) and
        (xav_i2(ins) < 31) and
        (not al_num_eq(xav_a64_xstr_step_add(op, ins, al_map_get_or(c0, xav_i2(ins), 0)), 0))):
        return map_put(c0, xav_i1(ins), xav_a64_xstr_step_add(op, ins, al_map_get_or(c0, xav_i2(ins), 0)))
    elif ((al_eq(op, sym("movz")) or al_eq(op, sym("movn"))) and (xav_i1(ins) < 31)):
        return xav_a64_put_k48(
            c0,
            xav_i1(ins),
            xav_a64_movw_lo(op, xav_i2(ins), xav_i3(ins)),
            xav_a64_movw_hi(op, xav_i2(ins), xav_i3(ins))
        )
    elif (al_eq(op, sym("movk")) and
        (xav_i1(ins) < 31) and
        (xav_i1(ins) in c0) and
        al_truthy(xav_a64_k48_p(c0.get(xav_i1(ins))))):
        rd = xav_i1(ins)
        old = c0.get(rd)
        hw = xav_i3(ins)
        lo = (old & 281474976710655)
        if (hw <= 2):
            return xav_a64_put_k48(
                c0,
                rd,
                ((lo & (al_wrap((65535 << (al_wrap((hw * 16)) & 63))) ^ 281474976710655)) | al_wrap((xav_i2(ins) << (al_wrap((hw * 16)) & 63)))),
                (65535 if (old < 0) else 0)
            )
        else:
            return xav_a64_put_k48(c0, rd, lo, xav_i2(ins))
    elif (al_eq(op, sym("mov-rr")) and (xav_i1(ins) < 31) and (xav_i2(ins) < 31) and (xav_i2(ins) in c0)):
        return map_put(c0, xav_i1(ins), c0.get(xav_i2(ins)))
    else:
        return xav_a64_del_mask_loop(c0, wmask, 0)

# Advance stack/frame fields `(sp-off framed fp-saved fp-off)` and check `x29`/`x30`/`sp` invariants.
# local
def xav_a64_step_frame(ins: list[Any], st: list[Any], wmask: int, fn_name: str, idx: int, next_brk: bool) -> tuple[bool, int, bool, bool, int, str]:
    op = head(ins)
    sp = al_at(st, 0)
    fr = al_at(st, 1)
    fps = al_at(st, 2)
    fpo = al_at(st, 3)
    consts = al_at(st, 13)
    if (al_eq(head(ins), sym("stp-pre")) and al_equal(ins, [sym("stp-pre"), 29, 30, 31, -2])):
        if (al_truthy(fr) or al_truthy(fps)):
            return (None, sp, fr, fps, fpo, (fn_name + "@" + str(idx) + ": nested stp-pre x29/x30 while frame is active"))
        else:
            return (True, al_wrap((sp - 16)), None, True, al_wrap((sp - 16)), "")
    elif (al_eq(op, sym("stp-pre")) and al_num_eq(xav_i3(ins), 31)):
        d = al_wrap((8 * xav_i4(ins)))
        if ((d < 0) and al_num_eq((d & 15), 0)):
            return (True, al_wrap((sp + d)), fr, fps, fpo, "")
        else:
            return (None, sp, fr, fps, fpo, (fn_name + "@" + str(idx) + ": unaligned or non-negative stp-pre on sp"))
    elif (al_eq(head(ins), sym("ldp-post")) and al_equal(ins, [sym("ldp-post"), 29, 30, 31, 2])):
        if (al_truthy(fps) and al_num_eq(sp, fpo)):
            return (True, al_wrap((sp + 16)), None, None, 0, "")
        else:
            return (None, sp, fr, fps, fpo, (fn_name + "@" + str(idx) + ": unbalanced ldp-post x29/x30 (fps=" + str(fps) + " sp=" + str(sp) + " fp=" + str(fpo) + ")"))
    elif (al_eq(op, sym("ldp-post")) and al_num_eq(xav_i3(ins), 31)):
        d = al_wrap((8 * xav_i4(ins)))
        nsp = al_wrap((sp + d))
        if ((not al_num_eq((wmask & (xav_bit(29) | xav_bit(30))), 0)) and
            (not (al_eq(head(ins), sym("ldp-post")) and
                al_equal(ins, [sym("ldp-post"), 9, 30, 31, 2]) and
                (not al_num_eq((al_at(st, 20) & 4), 0)) and
                (al_at(st, 21) < 0) and
                al_num_eq(sp, al_at(st, 21))))):
            return (None, sp, fr, fps, fpo, (fn_name + "@" + str(idx) + ": ldp-post reloads x29/x30 from an unverified stack slot"))
        elif ((d > 0) and
            al_num_eq((d & 15), 0) and
            (nsp <= (fpo if (al_truthy(fr) or al_truthy(fps)) else 0))):
            return (True, nsp, fr, fps, fpo, "")
        else:
            return (None, sp, fr, fps, fpo, (fn_name + "@" + str(idx) + ": unbalanced ldp-post on sp"))
    elif (al_eq(head(ins), sym("mov-rr")) and al_equal(ins, [sym("mov-rr"), 29, 31])):
        if (al_truthy(fps) and (not al_truthy(fr)) and al_num_eq(sp, fpo)):
            return (True, sp, True, True, fpo, "")
        else:
            return (None, sp, fr, fps, fpo, (fn_name + "@" + str(idx) + ": corrupted frame pointer x29 setup"))
    elif (al_eq(head(ins), sym("mov-rr")) and al_equal(ins, [sym("mov-rr"), 31, 29])):
        if al_truthy(fr):
            return (True, fpo, fr, fps, fpo, "")
        else:
            return (None, sp, fr, fps, fpo, (fn_name + "@" + str(idx) + ": mov sp, x29 without active frame"))
    elif (al_eq(op, sym("mov-rr")) and al_num_eq(xav_i1(ins), 31)):
        return (None, sp, fr, fps, fpo, (fn_name + "@" + str(idx) + ": untracked modification of sp"))
    elif ((al_eq(op, sym("sub-i")) or
            al_eq(op, sym("sub-i12")) or
            al_eq(op, sym("add-i")) or
            al_eq(op, sym("add-i12"))) and
        al_num_eq(xav_i1(ins), 31)):
        if (not al_num_eq(xav_i2(ins), 31)):
            return (None, sp, fr, fps, fpo, (fn_name + "@" + str(idx) + ": sp set from non-sp base register"))
        else:
            mag = (
                al_wrap((xav_i3(ins) * 4096))
                if (al_eq(op, sym("sub-i12")) or al_eq(op, sym("add-i12")))
                else xav_i3(ins)
            )
            nsp = (
                al_wrap((sp - mag))
                if (al_eq(op, sym("sub-i")) or al_eq(op, sym("sub-i12")))
                else al_wrap((sp + mag))
            )
            if (not al_num_eq((nsp & 15), 0)):
                return (None, sp, fr, fps, fpo, (fn_name + "@" + str(idx) + ": unaligned stack pointer sp (" + str(nsp) + ")"))
            elif (nsp > (fpo if (al_truthy(fr) or al_truthy(fps)) else 0)):
                return (None, sp, fr, fps, fpo, (fn_name + "@" + str(idx) + ": stack pointer sp raised above frame base"))
            else:
                return (True, nsp, fr, fps, fpo, "")
    elif ((al_eq(op, sym("sub-ext")) or al_eq(op, sym("add-ext"))) and al_num_eq(xav_i1(ins), 31)):
        if (al_num_eq(xav_i2(ins), 31) and (xav_i3(ins) in consts)):
            mag = consts.get(xav_i3(ins))
            nsp = (al_wrap((sp - mag)) if al_eq(op, sym("sub-ext")) else al_wrap((sp + mag)))
            if ((mag > 0) and
                al_num_eq((nsp & 15), 0) and
                (nsp <= (fpo if (al_truthy(fr) or al_truthy(fps)) else 0))):
                return (True, nsp, fr, fps, fpo, "")
            else:
                return (None, sp, fr, fps, fpo, (fn_name + "@" + str(idx) + ": unaligned or out-of-range sp ext adjustment"))
        else:
            return (None, sp, fr, fps, fpo, (fn_name + "@" + str(idx) + ": unknown dynamic sp adjustment"))
    elif (not al_num_eq((wmask & xav_bit(29)), 0)):
        return (None, sp, fr, fps, fpo, (fn_name + "@" + str(idx) + ": corrupted frame pointer x29"))
    elif (al_eq(op, sym("bl")) or al_eq(op, sym("blr"))):
        noreturn_trap = (
            (next_brk if al_truthy(xav_a64_trap_lbl_p(xav_i1(ins))) else None)
            if al_eq(op, sym("bl"))
            else None
        )
        if (not al_num_eq((sp & 15), 0)):
            return (None, sp, fr, fps, fpo, (fn_name + "@" + str(idx) + ": unaligned stack pointer sp at call"))
        elif ((not al_truthy(fps)) and (not al_truthy(noreturn_trap))):
            return (None, sp, fr, fps, fpo, (fn_name + "@" + str(idx) + ": call clobbers unsaved link register x30"))
        elif ((not al_truthy(fr)) and
            (not al_truthy(noreturn_trap)) and
            (not (al_eq(op, sym("bl")) and al_truthy(xav_a64_rt_mv_clr_p(xav_i1(ins)))))):
            return (None, sp, fr, fps, fpo, (fn_name + "@" + str(idx) + ": call before frame pointer x29 is set up"))
        else:
            return (True, sp, fr, fps, fpo, "")
    elif (not al_num_eq((wmask & xav_bit(30)), 0)):
        return (None, sp, fr, fps, fpo, (fn_name + "@" + str(idx) + ": corrupted link register x30"))
    else:
        return (True, sp, fr, fps, fpo, "")

# Check function exit invariants at `ret`, non-trap tail-`b`, or closure tail-`br`.
# local
def xav_a64_check_exit(st: list[Any], fn_name: str, idx: int, what: str, ret_m: int) -> str:
    if (al_truthy(al_at(st, 1)) or al_truthy(al_at(st, 2))):
        return (fn_name + "@" + str(idx) + ": " + what + " with unbalanced x29/x30 frame still active")
    elif (not al_num_eq(al_at(st, 0), 0)):
        return (fn_name + "@" + str(idx) + ": " + what + " with unbalanced stack pointer sp (" + str(al_at(st, 0)) + ")")
    elif (not al_num_eq(al_at(st, 4), 0)):
        return (fn_name + "@" + str(idx) + ": " + what + " with unrestored callee-saved register(s) mask=" + str(al_at(st, 4)))
    elif al_truthy(xav_a64_hstk_live_p(al_at(st, 26))):
        return (fn_name + "@" + str(idx) + ": " + what + " with own catch record still installed")
    elif (not al_equal(xav_a64_exit_ptr_err(st, what, ret_m), "")):
        return (fn_name + "@" + str(idx) + ": " + xav_a64_exit_ptr_err(st, what, ret_m))
    else:
        return ""

# Advance exact `tc-ptrs`, `stk-ptrs` (unified entry-SP-relative, framed or unframed), `unk-m`, and catch-record
# provenance `(ctop-m, ccand-m, crec-m)` using a strict whitelist: ANY non-whitelisted op reading a pointer value
# taints its written GPRs into `unk-m`, and non-plain TC loads taint their destination into `unk-m`.
# local
def xav_a64_step_ptrs(ins: list[Any], st: list[Any], wmask: int, framed: bool, sp_off: int, fp_off: int, t2_in_b: int) -> tuple[XaiIntIntMap, XaiIntIntMap, int, int, int, int]:
    if al_num_eq((wmask & 2147483647), 0):
        return (al_at(st, 14), al_at(st, 15), al_at(st, 16), al_at(st, 17), al_at(st, 18), al_at(st, 19))
    else:
        op = head(ins)
        keep = (wmask ^ 2147483647)
        tc_in = al_at(st, 14)
        stk_in = al_at(st, 15)
        unk_in = al_at(st, 16)
        ctop_in = al_at(st, 17)
        ccand_in = al_at(st, 18)
        crec_in = al_at(st, 19)
        tc0 = (tc_in if (al_len(tc_in) <= 1) else map_put(xav_a64_del_mask_loop(tc_in, wmask, 0), 28, 0))
        stk0 = xav_a64_del_mask_loop(stk_in, wmask, 0)
        unk0 = (unk_in & keep)
        ctop0 = (ctop_in & keep)
        ccand0 = (ccand_in & keep)
        crec0 = (crec_in & keep)
        consts = al_at(st, 13)
        rd = (xav_i1(ins) if (pairp(tail(ins)) and al_truthy(fixnump(xav_i1(ins)))) else -1)
        rbit = (xav_bit(rd) if ((rd >= 0) and (rd < 31)) else 0)
        if (al_eq(head(ins), sym("ldp-post")) and
            al_equal(ins, [sym("ldp-post"), 9, 30, 31, 2]) and
            (not al_num_eq((al_at(st, 20) & 4), 0)) and
            (al_at(st, 21) < 0) and
            al_num_eq(al_at(st, 0), al_at(st, 21))):
            return (tc0, stk0, (unk0 | xav_bit(9)), (ctop0 | xav_bit(9)), ccand0, crec0)
        elif ((al_eq(op, sym("ldr-x")) or
                al_eq(op, sym("ldur-x")) or
                al_eq(op, sym("ldr-w")) or
                al_eq(op, sym("ldur-w")) or
                al_eq(op, sym("ldrsw-x")) or
                al_eq(op, sym("ldursw-x")) or
                al_eq(op, sym("ldr-h")) or
                al_eq(op, sym("ldur-h")) or
                al_eq(op, sym("ldrsh-x")) or
                al_eq(op, sym("ldursh-x")) or
                al_eq(op, sym("ldr-b")) or
                al_eq(op, sym("ldur-b")) or
                al_eq(op, sym("ldrsb-x")) or
                al_eq(op, sym("ldursb-x"))) and
            (rbit > 0)):
            is_tc, toff = xav_a64_tc_base_off(xav_i2(ins), tc_in)
            if ((not al_truthy(is_tc)) and
                al_eq(op, sym("ldr-x")) and
                al_num_eq(xav_i3(ins), 0) and
                (xav_i2(ins) < 31) and
                (not al_num_eq(((ctop_in | crec_in) & xav_bit(xav_i2(ins))), 0))):
                return (tc0, stk0, (unk0 | rbit), (ctop0 | rbit), ccand0, crec0)
            elif (not al_truthy(is_tc)):
                return (tc0, stk0, (unk0 | xav_a64_link_taint_mask(ins, st, wmask, t2_in_b)), ctop0, ccand0, crec0)
            elif (al_eq(op, sym("ldr-x")) and al_num_eq(al_wrap((toff + xav_i3(ins))), 208)):
                return (tc0, stk0, (unk0 | rbit), (ctop0 | rbit), ccand0, crec0)
            elif al_truthy(xav_a64_tc_plain_load_p(ins, toff)):
                return (tc0, stk0, unk0, ctop0, ccand0, crec0)
            else:
                return (tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0)
        elif ((al_eq(op, sym("ldp-off")) or al_eq(op, sym("ldp-post"))) and
            (al_num_eq(xav_i3(ins), 28) or (xav_i3(ins) in tc_in))):
            return (tc0, stk0, (unk0 | wmask), ctop0, ccand0, crec0)
        elif al_num_eq((wmask & 2147483647), 0):
            return (tc0, stk0, unk0, ctop0, ccand0, crec0)
        elif (al_eq(op, sym("mov-rr")) and (rbit > 0)):
            rn = xav_i2(ins)
            if al_num_eq(rn, 28):
                return (map_put(tc0, rd, 0), stk0, unk0, ctop0, ccand0, crec0)
            elif (rn in tc_in):
                return (map_put(tc0, rd, tc_in.get(rn)), stk0, unk0, ctop0, ccand0, crec0)
            elif (al_truthy(framed) and al_num_eq(rn, 29)):
                return (tc0, map_put(stk0, rd, fp_off), unk0, ctop0, ccand0, crec0)
            elif (al_num_eq(rn, 29) or al_num_eq(rn, 30)):
                return (tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0)
            elif al_num_eq(rn, 31):
                return (tc0, map_put(stk0, rd, sp_off), unk0, ctop0, ccand0, crec0)
            elif (rn in stk_in):
                return (tc0, map_put(stk0, rd, stk_in.get(rn)), unk0, ctop0, ccand0, crec0)
            elif ((rn < 31) and (not al_num_eq((crec_in & xav_bit(rn)), 0))):
                return (tc0, stk0, unk0, ctop0, ccand0, (crec0 | rbit))
            elif ((rn < 31) and (not al_num_eq((ctop_in & xav_bit(rn)), 0))):
                return (tc0, stk0, (unk0 | rbit), (ctop0 | rbit), ccand0, crec0)
            elif ((rn < 31) and (not al_num_eq((ccand_in & xav_bit(rn)), 0))):
                return (tc0, stk0, (unk0 | rbit), ctop0, (ccand0 | rbit), crec0)
            elif ((rn < 31) and (not al_num_eq((unk_in & xav_bit(rn)), 0))):
                return (tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0)
            else:
                return (tc0, stk0, unk0, ctop0, ccand0, crec0)
        elif ((al_eq(op, sym("add-i")) or
                al_eq(op, sym("add-i12")) or
                al_eq(op, sym("sub-i")) or
                al_eq(op, sym("sub-i12"))) and
            (rbit > 0)):
            rn = xav_i2(ins)
            mag = (
                al_wrap((xav_i3(ins) * 4096))
                if (al_eq(op, sym("add-i12")) or al_eq(op, sym("sub-i12")))
                else xav_i3(ins)
            )
            delta = (al_wrap((0 - mag)) if (al_eq(op, sym("sub-i")) or al_eq(op, sym("sub-i12"))) else mag)
            if (al_num_eq(rn, 28) or (rn in tc_in)):
                return (map_put(tc0, rd, al_wrap(((0 if al_num_eq(rn, 28) else tc_in.get(rn)) + delta))), stk0, unk0, ctop0, ccand0, crec0)
            elif ((al_truthy(framed) and al_num_eq(rn, 29)) or al_num_eq(rn, 31) or (rn in stk_in)):
                bo = (fp_off if al_num_eq(rn, 29) else (sp_off if al_num_eq(rn, 31) else stk_in.get(rn)))
                return (tc0, map_put(stk0, rd, al_wrap((bo + delta))), unk0, ctop0, ccand0, crec0)
            elif (al_eq(op, sym("add-i")) and
                al_num_eq(delta, 32) and
                (rn < 31) and
                (not al_num_eq((al_at(st, 27) & xav_bit(rn)), 0))):
                return (tc0, stk0, (unk0 | rbit), ctop0, (ccand0 | rbit), crec0)
            elif (al_num_eq(rn, 29) or
                al_num_eq(rn, 30) or
                ((rn < 31) and (not al_num_eq(((unk_in | (ctop_in | (ccand_in | crec_in))) & xav_bit(rn)), 0)))):
                return (tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0)
            else:
                return (tc0, stk0, unk0, ctop0, ccand0, crec0)
        elif ((al_eq(op, sym("add-r")) or
                al_eq(op, sym("sub-r")) or
                al_eq(op, sym("add-ext")) or
                al_eq(op, sym("sub-ext"))) and
            (rbit > 0)):
            rn = xav_i2(ins)
            rm = xav_i3(ins)
            is_sub = (al_eq(op, sym("sub-r")) or al_eq(op, sym("sub-ext")))
            has_c = (al_bool((rm in consts)) and al_bool((consts.get(rm) >= 0)))
            delta = (
                (al_wrap((0 - consts.get(rm))) if al_truthy(is_sub) else consts.get(rm))
                if al_truthy(has_c)
                else 0
            )
            pm = (xav_a64_all_ptr_mask(st) | (xav_bit(31) if (al_eq(op, sym("add-ext")) or al_eq(op, sym("sub-ext"))) else 0))
            rm_ptr = (al_bool((rm < 31)) and al_bool((not al_num_eq((pm & xav_bit(rm)), 0))))
            if ((not al_truthy(rm_ptr)) and (al_num_eq(rn, 28) or (rn in tc_in))):
                if al_truthy(has_c):
                    return (map_put(tc0, rd, al_wrap(((0 if al_num_eq(rn, 28) else tc_in.get(rn)) + delta))), stk0, unk0, ctop0, ccand0, crec0)
                else:
                    return (tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0)
            elif ((not al_truthy(rm_ptr)) and
                ((al_truthy(framed) and al_num_eq(rn, 29)) or
                    ((al_eq(op, sym("add-ext")) or al_eq(op, sym("sub-ext"))) and al_num_eq(rn, 31)) or
                    (rn in stk_in))):
                if al_truthy(has_c):
                    bo = (fp_off if al_num_eq(rn, 29) else (sp_off if al_num_eq(rn, 31) else stk_in.get(rn)))
                    return (tc0, map_put(stk0, rd, al_wrap((bo + delta))), unk0, ctop0, ccand0, crec0)
                else:
                    return (tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0)
            elif (not al_num_eq((xav_a64_gpr_val_read_mask(ins) & pm), 0)):
                return (tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0)
            else:
                return (tc0, stk0, unk0, ctop0, ccand0, crec0)
        else:
            pm = (xav_a64_all_ptr_mask(st) | xav_bit(31))
            reads_ptr = al_bool((not al_num_eq((xav_a64_gpr_val_read_mask(ins) & pm), 0)))
            return (tc0, stk0, (unk0 | (
                (wmask & 2147483647)
                if al_truthy(reads_ptr)
                else xav_a64_link_taint_mask(ins, st, wmask, t2_in_b)
            )), ctop0, ccand0, crec0)

# Write mask of `ins` for facts anchored on the current `x27` (`hp-pre`, `hp-cand`): a call may allocate or collect,
# moving `x27` and `x26`, so `bl`/`blr` count as writing both.
# local
def xav_a64_hp_wmask(ins: list[Any], wmask: int) -> int:
    if (al_eq(head(ins), sym("bl")) or al_eq(head(ins), sym("blr"))):
        return (wmask | (xav_bit(27) | xav_bit(26)))
    else:
        return wmask

# Advance `hp-pre` (positive 8-byte-aligned deltas above `x27` and dynamic alignment mask `100`, xav-a64-hp-pre-step).
# local
def xav_a64_step_hp_pre(ins: list[Any], hp_pre: XaiIntIntMap, consts: XaiIntIntMap, ubnds: XaiIntIntMap, um: int, wmask: int) -> XaiIntIntMap:
    op = head(ins)
    if (al_num_eq(al_len(hp_pre), 0) and
        (not (al_eq(op, sym("add-i")) or
            al_eq(op, sym("add-i12")) or
            al_eq(op, sym("add-r")) or
            al_eq(op, sym("add-ext")) or
            al_eq(op, sym("ubfm")) or
            (al_eq(op, sym("and-bm")) and al_equal(xav_i3(ins), 61) and al_equal(xav_i4(ins), 60))))):
        return hp_pre
    else:
        return xav_a64_hp_pre_step(ins, hp_pre, consts, ubnds, um, wmask)

# True when `lbl` names a static closure object (`rt_clo_*` excluding code routines `rt_clo_name` and
# `rt_clo_name_in_table`, `rt_acr_clo_*`, `xclo_*` / `xclo:*` bare or behind an object prefix, xav-sclo-lbl-p),
# whose tagged address `+ 4` is a real closure value.
# local
def xav_a64_clo_lbl_p(lbl) -> bool:
    return (
        al_or(
            (
                (
                    al_bool((not al_equal(lbl, "rt_clo_name"))) and
                    al_bool((not al_equal(lbl, "rt_clo_name_in_table")))
                )
                if al_truthy(xav_str_starts_with_p(lbl, "rt_clo_"))
                else None
            ),
            lambda: al_or(xav_str_starts_with_p(lbl, "rt_acr_clo_"), lambda: xav_sclo_lbl_p(lbl))
        )
        if stringp(lbl)
        else None
    )

# Return how runtime routine `lbl` receives the closure it calls after only a tag check (so a forged tag-4 word reaches
# an arbitrary code address, exactly like an inline `blr`): 1 in x0 (`rt_call_clo*`), 2 as `argv[0]` of the variadic
# `(x0 = argc, x1 = argv)` convention (`rt_b_funcall`, `rt_b_apply`), or 0 for any other label.
# local
def xav_a64_clo_disp_kind(lbl) -> int:
    if (not stringp(lbl)):
        return 0
    elif (al_equal(lbl, "rt_call_clo") or
        al_equal(lbl, "rt_call_clo_vec") or
        al_equal(lbl, "rt_call_clo_task") or
        al_equal(lbl, "rt_call_clo_task_vec")):
        return 1
    elif (al_equal(lbl, "rt_b_funcall") or al_equal(lbl, "rt_b_apply")):
        return 2
    else:
        return 0

# Marker value in `consts` of a register holding the address of a verified, callable function entry or runtime routine
# from `adr-lbl` (a legal rt_tail_guard target or rt_alloc_clo code pointer); far negative like xav-a64-code-lbl-mark.
# local
def xav_a64_fn_entry_mark() -> int:
    return -1152921504606846973

# Marker value in `consts` of a register holding the address of a verified function entry that reads x9 as its
# closure environment (xav-a64-env-fn-p): a legal rt_alloc_clo code pointer, never a rt_tail_guard target (W9-3: only
# the reader's own entry, xav-a64-self-entry-mark, while x9 is its unmodified entry closure).
# local
def xav_a64_env_entry_mark() -> int:
    return -1152921504606846972

# Marker value in `consts` of a register holding the address of a closure dispatcher of kind `k` (xav-a64-clo-disp-kind)
# from `adr-lbl`: a legal rt_tail_guard target only when xav-a64-clo-disp-ok-p holds, never closure code.
# local
def xav_a64_disp_mark(k: int) -> int:
    return al_wrap((-1152921504606846973 + al_wrap((2 * k))))

# Return the `consts` marker for `adr-lbl` of non-local label `lbl`: the dispatcher or function-entry marker when a
# direct `bl`/`b` to it would pass xav-a64-target-policy-err, or 0 for trap/unwind labels, the register-target
# trampolines (`rt_tail_guard*`, `rt_alloc_clo`) and every rejected or data label.
# local
def xav_a64_code_addr_mark(lbl, fn_entries: XaiStrSet, strict_p: bool) -> int:
    if (not stringp(lbl)):
        return 0
    elif (al_truthy(xav_a64_trap_lbl_p(lbl)) or
        al_truthy(xav_str_starts_with_p(lbl, "rt_tail_guard")) or
        al_equal(lbl, "rt_alloc_clo") or
        al_equal(lbl, "rt_arena_unwind_to")):
        return 0
    elif (not al_equal(xav_a64_target_policy_err(lbl, fn_entries, strict_p, "", 0), "")):
        return 0
    elif (xav_a64_clo_disp_kind(lbl) > 0):
        return xav_a64_disp_mark(xav_a64_clo_disp_kind(lbl))
    elif al_truthy(xav_rt_variadic_name_p(lbl)):
        return 0
    elif al_truthy(xav_a64_env_fn_p(lbl, fn_entries)):
        return xav_a64_env_entry_mark()
    else:
        return xav_a64_fn_entry_mark()

# `m` without every key whose 8-byte word `[k, k + 8)` overlaps the byte span `[lo, hi)` (an unordered map-fold: the
# deletions do not depend on the visiting order, so no sorted key list is built).
# local
def xav_a64_del_overlap(m: XaiIntIntMap, lo: int, hi: int) -> XaiIntIntMap:
    if al_num_eq(al_len(m), 0):
        return m
    else:
        return al_map_fold((lambda acc, k, _v: (map_del(acc, k) if ((k < hi) and (al_wrap((k + 8)) > lo)) else acc)), m, m)

# `m` with every key below `lim` released (stack words under sp, which a callee, the unwinder or a signal frame may
# overwrite): such a word loses its eligibility (bit 1) but keeps its static-address (bit 2) and dead scratch (bit 4)
# taint, since lowering sp again exposes the same bytes; a key left with no bit is dropped.
# local
def xav_a64_del_below(m: XaiIntIntMap, lim: int) -> XaiIntIntMap:
    return al_map_fold((lambda acc, k, v: (acc if (k >= lim) else (map_del(acc, k) if al_num_eq((v & 6), 0) else (acc if al_num_eq((v & 1), 0) else map_put(acc, k, (v & 6)))))), m, m)

# True when GPR `r` (0..30) is closure-eligible in mask `em`.
# local
def xav_a64_elig_reg_p(r, em: int) -> bool:
    return (
        (al_bool((r >= 0)) and (al_bool((r < 31)) and al_bool((not al_num_eq((em & xav_bit(r)), 0)))))
        if al_truthy(fixnump(r))
        else None
    )

# True when a 64-bit load of `[base + off]` may yield a closure-eligible word: an own stack slot only when it was last
# written whole by an eligible register, a TC word only in the extra-argument (512..8703) or multi-value root
# (232..263) areas and not forged in this function, never through x26/x27 or a TC/frame/catch pointer of unknown
# offset, and otherwise heap or global memory under the AIR-verified typed-value invariant.
# local
def xav_a64_load_elig_p(base: int, off: int, st: list[Any]) -> bool:
    is_stk, boff = xav_a64_stk_base_off(base, st)
    if al_truthy(is_stk):
        return al_bool(al_num_eq((al_map_get_or(al_at(st, 23), al_wrap((boff + off)), 0) & 1), 1))
    else:
        is_tc, toff = xav_a64_tc_base_off(base, al_at(st, 14))
        if al_truthy(is_tc):
            w = al_wrap((toff + off))
            return (
                al_bool(al_num_eq((w & 7), 0)) and
                (
                    al_bool(al_num_eq((al_map_get_or(al_at(st, 24), w, 0) & 1), 0)) and
                    (
                        al_bool((not (-16 in al_at(st, 24)))) and
                        ((al_bool((w >= 232)) and al_bool((w < 264))) or (al_bool((w >= 512)) and al_bool((w < 8704))))
                    )
                )
            )
        else:
            sa_raw = al_at(st, 25)
            sa_all = ((sa_raw & 1073741823) | (sa_raw >> 30))
            return (
                al_bool((base < 31)) and
                (
                    al_bool((not al_num_eq(base, 26))) and
                    (
                        al_bool((not al_num_eq(base, 27))) and
                        al_bool(al_num_eq(((sa_all | xav_a64_all_ptr_mask(st)) & xav_bit(base)), 0))
                    )
                )
            )

# True when register-offset index `x` keeps a load in heap memory: XZR, or a register that is neither a frame / stack /
# TC / catch pointer, x26/x27, nor a static label address (with shift 0 the index is a full address operand).
# local
def xav_a64_heap_index_p(x: int, st: list[Any]) -> bool:
    return (
        True
        if al_num_eq(x, 31)
        else (
            lambda sa_raw:
                (
                    lambda sa_all:
                        (
                            al_bool((not al_num_eq(x, 26))) and
                            (
                                al_bool((not al_num_eq(x, 27))) and
                                (
                                    al_bool((not al_truthy(xav_a64_frame_ptr_reg_p(x, st)))) and
                                    al_bool(al_num_eq((sa_all & xav_bit(x)), 0))
                                )
                            )
                        )
                )(((sa_raw & 1073741823) | (sa_raw >> 30)))
        )(al_at(st, 25))
    )

# Return the closure-eligibility bits a GPR-writing `ins` generates (A7). A register is eligible when, if its low 3
# bits are the closure tag 4, it holds a real closure: call results x0..x7, copies and `csel` of eligible registers,
# 64-bit loads passing xav-a64-load-elig-p (a dynamic `ldr-rx` only from heap memory), an `adr-lbl-add` of a closure
# label + 4, an `adr-ldr-x` of a value cell, `cset`, and an exact `movz`/`movk` constant (post-step `nconsts`)
# whose low 3 bits are not 4; 0 for every other op.
# local
def xav_a64_elig_gen(ins: list[Any], st: list[Any], rbit: int, nconsts: XaiIntIntMap) -> int:
    op = head(ins)
    em = al_at(st, 22)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("blr")):
        return 255
    elif al_equal(__xar_case_k, sym("cset")):
        return rbit
    elif al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movk")):
        rd = xav_i1(ins)
        if ((rd in nconsts) and (nconsts.get(rd) >= 0) and (not al_num_eq((nconsts.get(rd) & 7), 4))):
            return rbit
        else:
            return 0
    elif al_equal(__xar_case_k, sym("mov-rr")):
        if al_truthy(xav_a64_elig_reg_p(xav_i2(ins), em)):
            return rbit
        else:
            return 0
    elif al_equal(__xar_case_k, sym("csel")):
        if (al_truthy(xav_a64_elig_reg_p(xav_i2(ins), em)) and
            al_truthy(xav_a64_elig_reg_p(xav_i3(ins), em))):
            return rbit
        else:
            return 0
    elif al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")):
        if al_truthy(xav_a64_load_elig_p(xav_i2(ins), xav_i3(ins), st)):
            return rbit
        else:
            return 0
    elif al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("ldaxr-x")):
        if al_truthy(xav_a64_load_elig_p(xav_i2(ins), 0, st)):
            return rbit
        else:
            return 0
    elif al_equal(__xar_case_k, sym("ldr-rx")):
        b = xav_i2(ins)
        x = xav_i3(ins)
        if ((not al_num_eq(b, 31)) and
            (not al_num_eq(b, 29)) and
            (not al_num_eq(b, 28)) and
            (not (b in al_at(st, 14))) and
            (not (b in al_at(st, 15))) and
            al_truthy(xav_a64_heap_index_p(x, st)) and
            al_truthy(xav_a64_load_elig_p(b, 0, st))):
            return rbit
        else:
            return 0
    elif al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldp-post")):
        r1 = xav_i1(ins)
        r2 = xav_i2(ins)
        b = xav_i3(ins)
        off = (0 if al_eq(op, sym("ldp-post")) else al_wrap((8 * xav_i4(ins))))
        return ((xav_bit(r1) if ((r1 < 31) and al_truthy(xav_a64_load_elig_p(b, off, st))) else 0) | (
            xav_bit(r2)
            if ((r2 < 31) and al_truthy(xav_a64_load_elig_p(b, al_wrap((off + 8)), st)))
            else 0
        ))
    elif al_equal(__xar_case_k, sym("adr-lbl-add")):
        if (al_truthy(xav_a64_clo_lbl_p(xav_i2(ins))) and al_num_eq(xav_i3(ins), 4)):
            return rbit
        else:
            return 0
    elif al_equal(__xar_case_k, sym("adr-ldr-x")):
        if al_truthy(xav_a64_value_cell_lbl_p(xav_i2(ins))):
            return rbit
        else:
            return 0
    else:
        return 0

# Return the address-register bitmask (base, plus index for `ldr-r*`) of a GPR load `ins`, or -1 for any other op.
# local
def xav_a64_load_addr_mask(ins: list[Any]) -> int:
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("ldaxr-b")):
        return xav_a64_reg_bit(xav_i2(ins), None)
    elif al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")):
        return (xav_a64_reg_bit(xav_i2(ins), None) | xav_a64_reg_bit(xav_i3(ins), None))
    elif al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldp-post")):
        return xav_a64_reg_bit(xav_i3(ins), None)
    else:
        return -1

# Advance `ftop-m`: a 64-bit load of the catch top word [x28 + 208] (directly or through an exact TC pointer) and copies
# of it hold the current top; any catch-top store or call clears the mask (the top may have changed).
# local
def xav_a64_step_ftop(ins: list[Any], st: list[Any], wmask: int) -> int:
    op = head(ins)
    f0 = (al_at(st, 27) & ((wmask & 2147483647) ^ 2147483647))
    rd = (xav_i1(ins) if (pairp(tail(ins)) and al_truthy(fixnump(xav_i1(ins)))) else -1)
    if (al_eq(op, sym("bl")) or al_eq(op, sym("blr")) or al_truthy(xav_a64_top_store_p(ins, st))):
        return 0
    elif ((rd < 0) or (rd >= 31)):
        return f0
    elif (al_eq(op, sym("mov-rr")) and
        (xav_i2(ins) < 31) and
        (not al_num_eq((al_at(st, 27) & xav_bit(xav_i2(ins))), 0))):
        return (f0 | xav_bit(rd))
    elif (al_eq(op, sym("ldr-x")) or al_eq(op, sym("ldur-x"))):
        is_tc, toff = xav_a64_tc_base_off(xav_i2(ins), al_at(st, 14))
        if (al_truthy(is_tc) and al_num_eq(al_wrap((toff + xav_i3(ins))), 208)):
            return (f0 | xav_bit(rd))
        else:
            return f0
    else:
        return f0

# Advance the static-label-address taint `sa-m` (bits 0..29 intra-procedural and direct-call static addresses; bits
# 30..59 imprecise `clo-gen` union from indirect `blr`/`rt_call_clo`/`rt_b_funcall`/`rt_b_apply` calls): stores through
# either half are rejected (xav-a64-check-store), and loads through low `sa-m` propagate taint and block closure
# eligibility (xav-a64-load-elig-p).
# local
def xav_a64_step_sa(ins: list[Any], st: list[Any], wmask: int, csa: int, xstr_b: bool) -> int:
    op = head(ins)
    sa_raw = al_at(st, 25)
    w30 = (wmask & 1073741823)
    if al_num_eq(w30, 0):
        return sa_raw
    elif (al_eq(op, sym("bl")) or al_eq(op, sym("blr"))):
        keep = (w30 ^ 1073741823)
        is_ind = (
            al_eq(op, sym("blr")) or
            (
                al_equal(xav_i1(ins), "rt_call_clo") or
                (al_equal(xav_i1(ins), "rt_b_funcall") or al_equal(xav_i1(ins), "rt_b_apply"))
            )
        )
        ind_hi = (al_bool(al_num_eq((csa & 2199023255552), 0)) if al_truthy(is_ind) else None)
        g8 = (csa & 255)
        x0_hi = al_bool((not al_num_eq((csa & 8796093022208), 0)))
        x1_hi = al_bool((not al_num_eq((csa & 4398046511104), 0)))
        hi_m = ((1 if al_truthy(x0_hi) else 0) | (2 if al_truthy(x1_hi) else 0))
        lo = ((sa_raw & keep) | (0 if al_truthy(ind_hi) else (g8 if al_truthy(is_ind) else (g8 & (hi_m ^ 255)))))
        hi = (((sa_raw >> 30) & keep) | (g8 if al_truthy(ind_hi) else (0 if al_truthy(is_ind) else hi_m)))
        return (lo | al_wrap((hi << 30)))
    elif (al_eq(op, sym("adr-lbl")) or al_eq(op, sym("adr-lbl-add"))):
        keep = (w30 ^ 1073741823)
        lo = ((sa_raw & keep) | w30)
        hi = ((sa_raw >> 30) & keep)
        return (lo | al_wrap((hi << 30)))
    elif (al_num_eq(sa_raw, 0) and
        al_num_eq(al_at(st, 28), 0) and
        al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("movz")) or al_equal(__xar_k, sym("movn")) or al_equal(__xar_k, sym("mov-rr")) or al_equal(__xar_k, sym("add-i")) or al_equal(__xar_k, sym("sub-i")) or al_equal(__xar_k, sym("add-i12")) or al_equal(__xar_k, sym("sub-i12")) or al_equal(__xar_k, sym("add-r")) or al_equal(__xar_k, sym("sub-r")) or al_equal(__xar_k, sym("orr-r")) or al_equal(__xar_k, sym("eor-r")) or al_equal(__xar_k, sym("and-r")) or al_equal(__xar_k, sym("and-bm")) or al_equal(__xar_k, sym("orr-bm")) or al_equal(__xar_k, sym("eor-bm")) or al_equal(__xar_k, sym("ubfm")) or al_equal(__xar_k, sym("sbfm")) or al_equal(__xar_k, sym("cset")) or al_equal(__xar_k, sym("movk")) or al_equal(__xar_k, sym("csel")) or al_equal(__xar_k, sym("neg-r")) or al_equal(__xar_k, sym("mvn-r")) or al_equal(__xar_k, sym("mul")) or al_equal(__xar_k, sym("adds-i")) or al_equal(__xar_k, sym("subs-i")) else al_bool((xav_a64_load_addr_mask(ins) < 0))))(op))):
        return 0
    else:
        keep = (w30 ^ 1073741823)
        sa = (sa_raw & 1073741823)
        hi = (sa_raw >> 30)
        sa0 = (sa & keep)
        hi0 = (hi & keep)
        lm = xav_a64_load_addr_mask(ins)
        if al_truthy(xav_a64_fp_to_gpr_op_p(op)):
            if al_num_eq((al_at(st, 28) & xav_a64_fp_src_mask(ins)), 0):
                return (sa0 | al_wrap((hi0 << 30)))
            else:
                return ((sa0 | w30) | al_wrap((hi0 << 30)))
        elif (al_eq(op, sym("ldp-off")) or al_eq(op, sym("ldp-post"))):
            if (al_num_eq(sa_raw, 0) and
                al_num_eq(al_len(al_at(st, 23)), 0) and
                al_num_eq(al_len(al_at(st, 24)), 0) and
                al_eq(op, sym("ldp-off")) and
                al_equal(xav_i3(ins), 29) and
                al_truthy(al_at(st, 1)) and
                (al_wrap((al_at(st, 3) + al_wrap((8 * xav_i4(ins))))) >= al_at(st, 0))):
                return 0
            else:
                return xav_a64_step_sa_ldp(ins, st, sa0, sa, hi0, hi, w30)
        elif (lm >= 0):
            lm1 = ((lm & (xav_a64_reg_bit(xav_i2(ins), None) ^ 2147483647)) if al_truthy(xstr_b) else lm)
            l_sa = (
                True
                if (not al_num_eq((lm1 & sa), 0))
                else (xav_a64_load_reads_sa_p(ins, st) if (not al_truthy(xstr_b)) else None)
            )
            l_hi = (
                True
                if (not al_num_eq((lm1 & hi), 0))
                else (
                    (xav_a64_load_reads_hi_p(ins, st) if (al_len(al_at(st, 23)) > 0) else None)
                    if (not al_truthy(xstr_b))
                    else None
                )
            )
            return (((sa0 | w30) if al_truthy(l_sa) else sa0) | al_wrap((((hi0 | w30) if al_truthy(l_hi) else hi0) << 30)))
        elif (al_eq(op, sym("and-bm")) and
            (xav_i4(ins) <= 15) and
            ((al_wrap((xav_i4(ins) + (al_wrap((64 - xav_i3(ins))) & 63))) < 16) or
                al_num_eq(xav_i3(ins), 61))):
            return (sa0 | al_wrap((hi0 << 30)))
        else:
            rm = xav_a64_gpr_val_read_mask(ins)
            nlo = (sa0 if al_num_eq((rm & sa), 0) else (sa0 | w30))
            nhi = (hi0 if al_num_eq((rm & hi), 0) else (hi0 | w30))
            return (nlo | al_wrap((nhi << 30)))

# True when `op` moves or converts an FP/SIMD register into a GPR.
# local
def xav_a64_fp_to_gpr_op_p(op) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvtzs-xd")) or al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("v-umov-d")) or al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("v-smov-s")):
        return True
    else:
        return None

# True when load `ins` may read a static-address tainted word of the own frame or thread context: an overlapping tainted
# stack or TC word, a frame read below sp (a callee's stale data), or a register-offset load whose base or index is a
# frame/stack/TC pointer (its slot is unknown). Spilling a label address and reloading it therefore keeps the taint.
# local
def xav_a64_load_reads_sa_p(ins: list[Any], st: list[Any]) -> bool:
    op = head(ins)
    w = xav_a64_load_width(op)
    di = xav_a64_dyn_index(ins)
    if al_num_eq(w, 0):
        return None
    elif (di >= 0):
        b = xav_i2(ins)
        return (
            True
            if al_num_eq(b, 31)
            else al_or(
                xav_a64_frame_ptr_reg_p(b, st),
                lambda: (xav_a64_frame_ptr_reg_p(di, st) if (di < 31) else None)
            )
        )
    else:
        b = (
            xav_i3(ins)
            if (al_eq(op, sym("ldp-off")) or
                al_eq(op, sym("ldp-post")) or
                al_eq(op, sym("ldp-d-off")) or
                al_eq(op, sym("ldp-q-off")))
            else xav_i2(ins)
        )
        off = xav_a64_load_off(ins)
        is_stk, boff = xav_a64_stk_base_off(b, st)
        if al_truthy(is_stk):
            lo = al_wrap((boff + off))
            return (
                True
                if (lo < al_at(st, 0))
                else xav_a64_word_bit_overlap_p(al_at(st, 23), lo, al_wrap((lo + w)), 2)
            )
        else:
            is_tc, toff = xav_a64_tc_base_off(b, al_at(st, 14))
            return (
                (
                    lambda lo:
                        al_or(
                            xav_a64_word_bit_overlap_p(al_at(st, 24), lo, al_wrap((lo + w)), 2),
                            lambda: (xav_a64_tc_wr_overlap_p(lo, al_wrap((lo + w))) if (-16 in al_at(st, 24)) else None)
                        )
                )(al_wrap((toff + off)))
                if al_truthy(is_tc)
                else None
            )

# Return the data register stored whole into the 8-byte word at `w` by a GPR store `ins` spanning from `elo`
# (`str-x`/`stur-x` Rt, `stp-off`/`stp-pre` Rt1 or Rt2), or -1 for any partial, FP/SIMD or other store.
# local
def xav_a64_word_src(ins: list[Any], w: int, elo: int) -> int:
    op = head(ins)
    if (not al_num_eq((elo & 7), 0)):
        return -1
    elif ((al_eq(op, sym("str-x")) or al_eq(op, sym("stur-x"))) and al_num_eq(w, elo)):
        return xav_i1(ins)
    elif ((al_eq(op, sym("stp-off")) or al_eq(op, sym("stp-pre"))) and al_num_eq(w, elo)):
        return xav_i1(ins)
    elif ((al_eq(op, sym("stp-off")) or al_eq(op, sym("stp-pre"))) and al_num_eq(w, al_wrap((elo + 8)))):
        return xav_i2(ins)
    else:
        return -1

# True when a GPR store `ins` writes a static-address tainted data register (`sa`) into memory (Rt, and Rt2 of a pair).
# local
def xav_a64_store_data_sa_p(ins: list[Any], sa: int) -> bool:
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("stur-b")):
        return al_bool((not al_num_eq((sa & xav_a64_reg_bit(xav_i1(ins), None)), 0)))
    elif al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-pre")):
        return al_bool((not al_num_eq((sa & (xav_a64_reg_bit(xav_i1(ins), None) | xav_a64_reg_bit(xav_i2(ins), None))), 0)))
    else:
        return None

# True when x9 of `st` is a guarded closure that is no static closure record: no static-label-address taint (sa-m),
# which every `adr-lbl` / `adr-lbl-add` result carries, so a 40-byte record without captured slots never becomes the
# environment of a function that reads x9 (xav-sclo-err).
# local
def xav_a64_env_x9_ok_p(st: list[Any]) -> bool:
    return (
        al_bool((not al_num_eq((al_at(st, 11) & 512), 0))) and
        al_bool(al_num_eq((al_at(st, 25) & 549755814400), 0))
    )

# Check per-instruction policy rules (calls, indirect calls, `adr-lbl`/`adr-str-x`, and FP/SIMD pointer escape).
# local
def xav_a64_check_inst_policy(ins: list[Any], st: list[Any], fn_entries: XaiStrSet, local_lbls: XaiStrSet, strict_p: bool, fn_name: str, idx: int, ctx: list[Any]) -> str:
    op = head(ins)
    if al_eq(op, sym("bl")):
        pe = xav_a64_target_policy_err(xav_i1(ins), fn_entries, strict_p, fn_name, idx)
        if al_equal(pe, ""):
            return xav_a64_sink_err(xav_i1(ins), st, fn_entries, ctx, fn_name, idx)
        else:
            return pe
    elif al_eq(op, sym("blr")):
        bad0 = (255 & (xav_a64_all_ptr_mask(st) | al_at(st, 33)))
        am = (
            xav_env_a_clo_use(al_at(ctx, 3), al_wrap((idx - 1)), 32, xav_i1(ins), True)
            if ((not al_num_eq(bad0, 0)) or (not al_num_eq(al_at(al_at(ctx, 9), 4), 0)))
            else 0
        )
        bad = (bad0 & am)
        if al_num_eq((al_at(st, 12) & xav_bit(xav_i1(ins))), 0):
            return (fn_name + "@" + str(idx) + ": unvalidated indirect call blr x" + str(xav_i1(ins)))
        elif al_num_eq((al_at(st, 11) & xav_bit(9)), 0):
            return (fn_name + "@" + str(idx) + ": closure call blr x" + str(xav_i1(ins)) + " without a guarded closure environment in x9")
        elif (not al_truthy(xav_a64_env_wr_p(st, xav_i1(ins)))):
            return (fn_name + "@" + str(idx) + ": closure call blr x" + str(xav_i1(ins)) + " with the code word of a guarded closure" + " other than the closure environment x9 (mixed closure code word and environment)")
        elif (not al_num_eq(bad, 0)):
            return (fn_name + "@" + str(idx) + ": frame/stack/TC pointer passed in x" + str(xav_first_bit_loop(bad, 0)) + " to closure call blr")
        else:
            return xav_a64_sa_ind_store_err(st, ctx, am, fn_name, idx, "closure call blr")
    elif (al_eq(op, sym("adr-lbl")) or al_eq(op, sym("adr-lbl-add"))):
        return xav_a64_adr_policy_err(xav_i2(ins), fn_entries, local_lbls, strict_p, fn_name, idx)
    elif al_eq(op, sym("adr-ldr-x")):
        return xav_a64_adr_ldr_policy_err(xav_i2(ins), fn_entries, fn_name, idx)
    elif al_eq(op, sym("adr-str-x")):
        glbl = xav_i3(ins)
        if (not (stringp(glbl) and
            (al_truthy(xav_str_starts_with_p(glbl, "xglb_")) or
                al_truthy(xav_str_starts_with_p(glbl, "xpc_"))))):
            return (fn_name + "@" + str(idx) + ": forbidden adr-str-x to non-global/counter label: " + str(glbl))
        elif (not al_num_eq((xav_a64_gpr_val_read_mask(ins) & (xav_a64_all_ptr_mask(st) | al_at(st, 33))), 0)):
            return (fn_name + "@" + str(idx) + ": forbidden adr-str-x escaping TC/frame/stack pointer to global: " + glbl)
        else:
            return ""
    elif (al_eq(op, sym("fmov-dx")) or
        al_eq(op, sym("fmov-sx")) or
        al_eq(op, sym("scvtf-dx")) or
        al_eq(op, sym("v-dup-gpr"))):
        if (not al_num_eq((xav_a64_gpr_val_read_mask(ins) & (xav_a64_all_ptr_mask(st) | al_at(st, 33))), 0)):
            return (fn_name + "@" + str(idx) + ": forbidden move of TC/frame/stack pointer into FP/SIMD register")
        else:
            return ""
    else:
        return ""

# Update saved catch-top spill tracking `(flags, x9-save-sp)` across one instruction, invalidating `x9-save-sp`
# if any stack store overlaps `[x9-save-sp, x9-save-sp + 16)` or if `sp` rises above it.
# local
def xav_a64_step_x9_save(ins: list[Any], st: list[Any], wmask: int, nsp: int, f1: int) -> tuple[int, int]:
    x9s = al_at(st, 21)
    if (al_eq(head(ins), sym("stp-pre")) and
        al_equal(ins, [sym("stp-pre"), 9, 30, 31, -2]) and
        (not al_num_eq((f1 & 2), 0))):
        return ((f1 | 4), nsp)
    elif (al_eq(head(ins), sym("ldp-post")) and
        al_equal(ins, [sym("ldp-post"), 9, 30, 31, 2]) and
        (not al_num_eq((f1 & 4), 0)) and
        (x9s < 0) and
        al_num_eq(al_at(st, 0), x9s)):
        return (((f1 & (4 ^ 67108863)) | 2), 0)
    else:
        f_w9 = ((f1 & (2 ^ 67108863)) if (not al_num_eq((wmask & xav_bit(9)), 0)) else f1)
        clob = (
            None
            if (x9s >= 0)
            else (
                True
                if (nsp > x9s)
                else (
                    lambda is_st, base, lo, hi:
                        (
                            None
                            if (not al_truthy(is_st))
                            else (
                                lambda is_stk, boff:
                                    (
                                        (
                                            al_bool((al_wrap((boff + lo)) < al_wrap((x9s + 16)))) and
                                            al_bool((al_wrap((boff + hi)) > x9s))
                                        )
                                        if al_truthy(is_stk)
                                        else None
                                    )
                            )(*(xav_a64_stk_base_off(base, st)))
                        )
                )(*(xav_a64_store_span(ins)))
            )
        )
        if al_truthy(clob):
            return ((f_w9 & (4 ^ 67108863)), 0)
        else:
            return (f_w9, x9s)

# Advance the closure masks across one instruction: `clo-m` (guarded closures, kept by copies), `clofn-m` (code words
# loaded by `ldur-x d s 4` from a guarded, untainted closure) and `elig-m` (xav-a64-elig-gen on written GPRs).
# local
def xav_a64_step_clo(ins: list[Any], st: list[Any], wmask: int, nconsts: XaiIntIntMap) -> tuple[int, int, int]:
    op = head(ins)
    keep = (wmask ^ 2147483647)
    rd = (xav_i1(ins) if (pairp(tail(ins)) and al_truthy(fixnump(xav_i1(ins)))) else -1)
    rbit = (xav_bit(rd) if ((rd >= 0) and (rd < 31) and (not al_num_eq((wmask & xav_bit(rd)), 0))) else 0)
    clo0 = (al_at(st, 11) & keep)
    clofn0 = (al_at(st, 12) & keep)
    return (((clo0 | rbit) if (al_eq(op, sym("mov-rr")) and
        (rbit > 0) and
        (xav_i2(ins) < 31) and
        (not al_num_eq((al_at(st, 11) & xav_bit(xav_i2(ins))), 0))) else ((clo0 | rbit) if (al_eq(op, sym("adr-lbl-add")) and
        (rbit > 0) and
        al_truthy(xav_a64_clo_lbl_p(xav_i2(ins))) and
        al_num_eq(xav_i3(ins), 4)) else clo0)), (
        (clofn0 | rbit)
        if (al_eq(op, sym("ldur-x")) and
            (rbit > 0) and
            al_num_eq(xav_i3(ins), 4) and
            (not al_num_eq((al_at(st, 11) & xav_bit(xav_i2(ins))), 0)) and
            al_num_eq(((xav_a64_all_ptr_mask(st) | al_at(st, 33)) & xav_bit(xav_i2(ins))), 0))
        else clofn0
    ), ((al_at(st, 22) & keep) | (xav_a64_elig_gen(ins, st, rbit, nconsts) & wmask)))

# True when GPR `s` holds the value of x9 in environment word `e` (x9 itself or a Q copy among x0..x28).
# local
def xav_a64_env_x9_p(e: int, s) -> bool:
    return (
        (
            al_bool((s >= 0)) and
            (
                al_bool((s < 29)) and
                (al_bool(al_num_eq(s, 9)) or al_bool((not al_num_eq((e & xav_bit(s)), 0))))
            )
        )
        if al_truthy(fixnump(s))
        else None
    )

# Environment word (slot 30) after `ins` from `st` (`wmask` its GPR write mask, `nclofn` the post-step clofn-m): a
# write that may change x9 empties Q and WR (`mov-rr x9, s` of a register outside Q restarts Q as {s}; a copy from x9
# or a Q register keeps x9's value); a `mov-rr` copy of x9 or a Q register joins Q, any other write leaves it; the
# code-word load `ldur-x d s 4` of a guarded closure is WR when `s` is x9 or in Q. WR stays a subset of clofn-m, so
# a blr / br / rt_tail_guard closure transfer passes the very closure its code word came from as the environment;
# EN survives exactly while x9 keeps its value.
# local
def xav_a64_step_env(ins: list[Any], st: list[Any], wmask: int, nclofn: int) -> int:
    ew = al_at(st, 30)
    if al_num_eq((wmask & 1073741823), 0):
        return (ew & (288230376151711744 | (536870911 | al_wrap(((nclofn & 536870911) << 29)))))
    else:
        op = head(ins)
        en = (ew & 288230376151711744)
        q = (ew & 536870911)
        wr = ((ew >> 29) & 536870911)
        keep = ((wmask ^ -1) & 536870911)
        q1 = (q & keep)
        wr1 = ((wr & keep) & nclofn)
        mv = al_eq(op, sym("mov-rr"))
        d = (xav_i1(ins) if pairp(tail(ins)) else -1)
        s = (
            xav_i2(ins)
            if ((al_truthy(mv) or al_eq(op, sym("ldur-x"))) and pairp(tail(tail(ins))))
            else -1
        )
        s_x9 = xav_a64_env_x9_p(q, s)
        if (not al_num_eq((wmask & 512), 0)):
            if (al_truthy(mv) and al_equal(d, 9) and al_truthy(s_x9)):
                return (en | (q | al_wrap(((wr & nclofn) << 29))))
            elif (al_truthy(mv) and al_equal(d, 9) and al_truthy(fixnump(s)) and (s >= 0) and (s < 29)):
                return xav_bit(s)
            else:
                return 0
        elif (al_truthy(mv) and al_truthy(s_x9) and al_truthy(fixnump(d)) and (d >= 0) and (d < 29)):
            return (en | ((q1 | xav_bit(d)) | al_wrap((wr1 << 29))))
        elif (al_eq(op, sym("ldur-x")) and
            al_truthy(s_x9) and
            al_equal(xav_i3(ins), 4) and
            al_truthy(fixnump(d)) and
            (d >= 0) and
            (d < 29)):
            return (en | (q1 | al_wrap((((wr1 | xav_bit(d)) & nclofn) << 29))))
        else:
            return (en | (q1 | al_wrap((wr1 << 29))))

# True when code-word register `r` holds the code word of a guarded closure bit-identical to x9 (env-w WR, slot 30).
# local
def xav_a64_env_wr_p(st: list[Any], r) -> bool:
    return (
        (
            al_bool((r >= 0)) and
            (al_bool((r < 29)) and al_bool((not al_num_eq(((al_at(st, 30) >> 29) & xav_bit(r)), 0))))
        )
        if al_truthy(fixnump(r))
        else None
    )

# Step one non-branch AArch64 instruction (including `bl`/`blr`), returning `(values ok next-st err)`.
# local
def xav_a64_step_inst(ins: list[Any], st: list[Any], fn_entries: XaiStrSet, local_lbls: XaiStrSet, strict_p: bool, fn_name: str, idx: int, next_brk: bool, in_pat: bool, t2_in_b: int, ctx: list[Any]) -> tuple[bool, list[Any], str]:
    op = head(ins)
    wmask = xav_a64_gpr_write_mask(ins)
    w30 = (wmask & 1073741823)
    is_call = (al_eq(op, sym("bl")) or al_eq(op, sym("blr")))
    nonst_gpr = (
        al_bool((not al_num_eq(w30, 0))) and
        (
            al_bool((not al_truthy(is_call))) and
            al_bool((not al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("stlxr-x")) or al_equal(__xar_k, sym("stlxr-w")) or al_equal(__xar_k, sym("stlxr-h")) or al_equal(__xar_k, sym("stlxr-b")) or al_equal(__xar_k, sym("casal-x")) or al_equal(__xar_k, sym("casal-w")) or al_equal(__xar_k, sym("casal-h")) or al_equal(__xar_k, sym("casal-b")) or al_equal(__xar_k, sym("swpal-x")) or al_equal(__xar_k, sym("swpal-w")) or al_equal(__xar_k, sym("swpal-h")) or al_equal(__xar_k, sym("swpal-b")) or al_equal(__xar_k, sym("ldaddal-x")) or al_equal(__xar_k, sym("ldaddal-w")) or al_equal(__xar_k, sym("ldaddal-h")) or al_equal(__xar_k, sym("ldaddal-b")) or al_equal(__xar_k, sym("ldsetal-x")) or al_equal(__xar_k, sym("ldsetal-w")) or al_equal(__xar_k, sym("ldclral-x")) or al_equal(__xar_k, sym("ldclral-w")) or al_equal(__xar_k, sym("stp-pre")) or al_equal(__xar_k, sym("adr-str-x")) else None))(op))))
        )
    )
    pure_alu = (
        (lambda __xar_k: (True if al_equal(__xar_k, sym("movn")) or al_equal(__xar_k, sym("and-bm")) or al_equal(__xar_k, sym("orr-bm")) or al_equal(__xar_k, sym("eor-bm")) or al_equal(__xar_k, sym("ubfm")) or al_equal(__xar_k, sym("sbfm")) or al_equal(__xar_k, sym("sub-i")) or al_equal(__xar_k, sym("add-i12")) or al_equal(__xar_k, sym("sub-i12")) or al_equal(__xar_k, sym("adds-i")) or al_equal(__xar_k, sym("subs-i")) or al_equal(__xar_k, sym("neg-r")) or al_equal(__xar_k, sym("mvn-r")) or al_equal(__xar_k, sym("add-r")) or al_equal(__xar_k, sym("sub-r")) or al_equal(__xar_k, sym("orr-r")) or al_equal(__xar_k, sym("eor-r")) or al_equal(__xar_k, sym("and-r")) or al_equal(__xar_k, sym("bic-r")) or al_equal(__xar_k, sym("mul")) or al_equal(__xar_k, sym("sdiv")) or al_equal(__xar_k, sym("udiv")) else None))(op)
        if al_truthy(nonst_gpr)
        else None
    )
    e_st = (
        ""
        if al_truthy(nonst_gpr)
        else xav_a64_check_store(ins, st, strict_p, fn_name, idx, in_pat, al_at(ctx, 10))
    )
    if (not al_equal(e_st, "")):
        return (None, st, e_st)
    else:
        e_res, nhp_rem = (
    ("", al_at(st, 10))
    if (al_num_eq((wmask & 470024192), 0) and (not al_truthy(is_call)))
    else xav_a64_check_reserved_writes(ins, st, wmask, strict_p, fn_name, idx)
)
        e_pol = (e_res if (not al_equal(e_res, "")) else ("" if al_truthy(pure_alu) else xav_a64_inst_policy_err(ins, st, fn_entries, local_lbls, strict_p, fn_name, idx, t2_in_b, ctx)))
        if (not al_equal(e_pol, "")):
            return (None, st, e_pol)
        else:
            okf, nsp, nfr, nfps, nfpo, ef = (
    (True, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), "")
    if (al_num_eq((wmask & 1610612736), 0) and
        (not (al_eq(op, sym("stp-pre")) or al_eq(op, sym("ldp-post")) or al_truthy(is_call))) and
        (not (pairp(tail(ins)) and al_equal(xav_i1(ins), 31))))
    else xav_a64_step_frame(ins, st, wmask, fn_name, idx, next_brk)
)
            if (not al_truthy(okf)):
                return (None, st, ef)
            else:
                ndirty0, nsaves0 = (
    (al_at(st, 4), al_at(st, 5))
    if (al_truthy(nonst_gpr) and al_num_eq((wmask & 66584576), 0))
    else xav_a64_step_cs(ins, st, wmask)
)
                ndirty, nsaves1 = (
    (ndirty0, nsaves0)
    if (not al_num_eq(w30, 0))
    else xav_a64_step_cs_fp(ins, st, ndirty0, nsaves0)
)
                nsaves = ({} if (al_truthy(al_at(st, 2)) and (not al_truthy(nfps))) else nsaves1)
                nub, num = (
    (al_at(st, 6), al_at(st, 7))
    if (al_num_eq((wmask & 2147483647), 0) or
        (al_num_eq(al_at(st, 7), 0) and
            al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("mov-rr")) or al_equal(__xar_k, sym("movn")) or al_equal(__xar_k, sym("movk")) or al_equal(__xar_k, sym("add-i")) or al_equal(__xar_k, sym("sub-i")) or al_equal(__xar_k, sym("add-i12")) or al_equal(__xar_k, sym("sub-i12")) or al_equal(__xar_k, sym("adds-i")) or al_equal(__xar_k, sym("subs-i")) or al_equal(__xar_k, sym("orr-bm")) or al_equal(__xar_k, sym("eor-bm")) or al_equal(__xar_k, sym("sbfm")) or al_equal(__xar_k, sym("neg-r")) or al_equal(__xar_k, sym("mvn-r")) or al_equal(__xar_k, sym("add-r")) or al_equal(__xar_k, sym("sub-r")) or al_equal(__xar_k, sym("orr-r")) or al_equal(__xar_k, sym("eor-r")) or al_equal(__xar_k, sym("and-r")) or al_equal(__xar_k, sym("bic-r")) or al_equal(__xar_k, sym("mul")) or al_equal(__xar_k, sym("sdiv")) or al_equal(__xar_k, sym("udiv")) or al_equal(__xar_k, sym("csel")) or al_equal(__xar_k, sym("ldur-x")) or al_equal(__xar_k, sym("ldr-x")) or al_equal(__xar_k, sym("ldp-off")) or al_equal(__xar_k, sym("adr-lbl")) or al_equal(__xar_k, sym("adr-lbl-add")) else None))(op))))
    else xav_a64_step_ubnds(ins, al_at(st, 6), al_at(st, 7), wmask)
)
                ntc, nstk, nunk, nctop, nccand, ncrec = (
    (al_at(st, 14), al_at(st, 15), al_at(st, 16), al_at(st, 17), al_at(st, 18), al_at(st, 19))
    if (al_num_eq(nsp, al_at(st, 0)) and
        al_eq(nfr, al_at(st, 1)) and
        al_num_eq(nfpo, al_at(st, 3)) and
        (al_num_eq((wmask & 2147483647), 0) or
            (al_num_eq(al_len(al_at(st, 14)), 0) and
                al_num_eq(al_len(al_at(st, 15)), 0) and
                al_num_eq(al_at(st, 16), 0) and
                al_num_eq(al_at(st, 17), 0) and
                al_num_eq(al_at(st, 18), 0) and
                al_num_eq(al_at(st, 19), 0) and
                al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("movz")) or al_equal(__xar_k, sym("movn")) or al_equal(__xar_k, sym("cset")) or al_equal(__xar_k, sym("movk")) or al_equal(__xar_k, sym("and-bm")) or al_equal(__xar_k, sym("orr-bm")) or al_equal(__xar_k, sym("eor-bm")) or al_equal(__xar_k, sym("ubfm")) or al_equal(__xar_k, sym("sbfm")) or al_equal(__xar_k, sym("neg-r")) or al_equal(__xar_k, sym("mvn-r")) or al_equal(__xar_k, sym("mul")) or al_equal(__xar_k, sym("sdiv")) or al_equal(__xar_k, sym("udiv")) or al_equal(__xar_k, sym("adr-lbl")) or al_equal(__xar_k, sym("adr-lbl-add")) else None))(op)))))
    else xav_a64_step_ptrs(ins, st, wmask, nfr, nsp, nfpo, t2_in_b)
)
                nconsts0 = (
                    al_at(st, 13)
                    if (al_num_eq((wmask & 2147483647), 0) or
                        (al_num_eq(al_len(al_at(st, 13)), 0) and
                            (not (al_eq(op, sym("movz")) or
                                al_eq(op, sym("movn")) or
                                al_eq(op, sym("adr-lbl")) or
                                al_eq(op, sym("adr-lbl-add"))))))
                    else xav_a64_step_consts(ins, al_at(st, 13), wmask, fn_entries, strict_p, fn_name, al_bool((fn_name in al_at(al_at(ctx, 9), 7))), al_at(al_at(ctx, 9), 9))
                )
                nconsts1 = (
                    nconsts0
                    if (not (101 in nconsts0))
                    else xav_a64_inval_disc_consts(nconsts0, ins, st, wmask, nsp)
                )
                hwm = xav_a64_hp_wmask(ins, wmask)
                nhp_pre = xav_a64_step_hp_pre(ins, al_at(st, 8), al_at(st, 13), al_at(st, 6), al_at(st, 7), hwm)
                keep = (wmask ^ 2147483647)
                hp_cand = (0 if (not al_num_eq((hwm & (xav_bit(27) | xav_bit(26))), 0)) else (al_at(st, 9) & keep))
                f0 = (al_at(st, 20) & (
                    (9 ^ 67108863)
                    if (al_truthy(is_call) or
                        ((al_eq(op, sym("str-x")) or
                                al_eq(op, sym("stur-x")) or
                                al_eq(op, sym("stp-off")) or
                                al_eq(op, sym("stp-pre"))) and
                            al_truthy(xav_a64_top_store_p(ins, st))))
                    else (1 ^ 67108863)
                ))
                f0b = ((f0 | 1) if (al_eq(op, sym("bl")) and al_equal(xav_i1(ins), "rt_alloc")) else f0)
                f1 = (
                    xav_a64_step_mv_flags(ins, st, f0b, wmask, al_at(ctx, 4), al_at(ctx, 2))
                    if al_truthy(xav_a64_mv_flags_active_p(op, ins, f0b, is_call, ctx))
                    else f0b
                )
                ncd = (xav_a64_step_cd(ins, st, wmask, al_at(ctx, 1)) if al_truthy(is_call) else (al_at(st, 33) if (al_num_eq(al_at(st, 33), 0) or al_num_eq((wmask & 2147483647), 0)) else xav_a64_step_cd(ins, st, wmask, al_at(ctx, 1))))
                nus = (
                    None
                    if ((al_at(st, 32) is None) and al_num_eq(nsp, al_at(st, 0)))
                    else xav_a64_step_us(ins, st, nsp)
                )
                clo_m, clofn_m, nelig = ((al_at(st, 11), al_at(st, 12), al_at(st, 22)) if al_num_eq((wmask & 2147483647), 0) else (((al_at(st, 11) & keep), (al_at(st, 12) & keep), (al_at(st, 22) & keep)) if al_truthy(pure_alu) else xav_a64_step_clo(ins, st, wmask, nconsts1)))
                csa = (xav_a64_call_sa_pack(ins, st, ctx) if al_truthy(is_call) else 0)
                neslots, ntcf = (
    (al_at(st, 23), al_at(st, 24))
    if (al_truthy(nonst_gpr) and al_num_eq(nsp, al_at(st, 0)))
    else xav_a64_step_words(ins, st, nsp, csa, al_at(al_at(ctx, 9), 8))
)
                f2, nx9s = (
    (f1, al_at(st, 21))
    if ((al_at(st, 21) >= 0) and al_num_eq((wmask & 512), 0) and (not al_eq(op, sym("stp-pre"))))
    else xav_a64_step_x9_save(ins, st, wmask, nsp, f1)
)
                f2b = (
                    ((f2 & (33554432 ^ 67108863)) | (33554432 if (not al_num_eq((csa & 2199023255552), 0)) else 0))
                    if al_truthy(is_call)
                    else f2
                )
                nconsts = (
                    lambda nc1:
                        (lambda __xar_k: (xav_a64_step_consts_extra(op, ins, st, ctx, csa, nc1, idx) if al_equal(__xar_k, sym("bl")) or al_equal(__xar_k, sym("csel")) or al_equal(__xar_k, sym("cset")) or al_equal(__xar_k, sym("stur-x")) or al_equal(__xar_k, sym("str-x")) or al_equal(__xar_k, sym("stp-off")) or al_equal(__xar_k, sym("ldur-x")) or al_equal(__xar_k, sym("ldr-x")) or al_equal(__xar_k, sym("ldp-off")) or al_equal(__xar_k, sym("adr-lbl-add")) else nc1))(op)
                )((
                        xav_a64_consts_slot_inval(nconsts1, ins, st)
                        if ((not al_truthy(nonst_gpr)) and (4000 in nconsts1))
                        else nconsts1
                    ))
                sa_zero = (
                    al_bool(al_num_eq(al_at(st, 25), 0)) and
                    (al_bool(al_num_eq(csa, 0)) and al_bool(al_num_eq(al_at(st, 28), 0)))
                )
                lw = (
                    xav_a64_load_width(op)
                    if (al_truthy(sa_zero) and
                        (not al_truthy(pure_alu)) and
                        (not al_eq(op, sym("mov-rr"))) and
                        (not al_eq(op, sym("add-i"))))
                    else 0
                )
                nsa = (al_at(st, 25) if al_num_eq(w30, 0) else (0 if (al_truthy(sa_zero) and
                    al_num_eq(lw, 0) and
                    (not al_eq(op, sym("adr-lbl"))) and
                    (not al_eq(op, sym("adr-lbl-add")))) else xav_a64_step_sa(ins, st, wmask, csa, (
                    xav_a64_ro_load_ok_p(ins, al_map_get_or(al_at(st, 13), xav_i2(ins), 0), al_at(st, 6), al_at(st, 7))
                    if (al_eq(op, sym("ldr-rb")) or
                        al_eq(op, sym("ldr-rx")) or
                        al_eq(op, sym("ldr-rw")) or
                        al_eq(op, sym("ldr-rh")))
                    else None
                ))))
                nfsa = (
                    0
                    if (al_truthy(sa_zero) and ((not al_num_eq(w30, 0)) or al_num_eq(lw, 0)))
                    else xav_a64_step_fsa(ins, st, csa)
                )
                nst0 = xav_a64_mk_st(nsp, nfr, nfps, nfpo, ndirty, nsaves, nub, num, nhp_pre, hp_cand, nhp_rem, clo_m, clofn_m, nconsts, ntc, nstk, nunk, nctop, nccand, ncrec, f2b, nx9s, (nelig if al_num_eq(ncd, 0) else (nelig & (ncd ^ 2147483647))), neslots, ntcf, nsa, al_at(st, 26), (
                    0
                    if (al_num_eq(al_at(st, 27), 0) and
                        (not al_eq(op, sym("ldr-x"))) and
                        (not al_eq(op, sym("ldur-x"))))
                    else xav_a64_step_ftop(ins, st, wmask)
                ), nfsa, (
                    0
                    if (al_num_eq(al_at(st, 29), 0) and
                        (not al_eq(op, sym("ldr-x"))) and
                        (not al_eq(op, sym("ldur-x"))))
                    else xav_a64_step_fuel(ins, st, wmask)
                ), (
                    0
                    if (al_num_eq(al_at(st, 30), 0) and
                        (not al_eq(op, sym("mov-rr"))) and
                        (not al_eq(op, sym("ldur-x"))))
                    else xav_a64_step_env(ins, st, wmask, clofn_m)
                ), al_at(st, 31), nus, ncd)
                return (True, (
                    nst0
                    if (al_num_eq(al_at(st, 31), 0) and
                        ((al_truthy(nonst_gpr) and
                                (al_num_eq(al_len(al_at(st, 23)), 0) or
                                    (not (al_eq(op, sym("ldr-x")) or al_eq(op, sym("ldur-x")))))) or
                            (not (al_truthy(is_call) or
                                al_eq(op, sym("str-x")) or
                                al_eq(op, sym("stur-x")) or
                                al_eq(op, sym("stp-off")) or
                                al_eq(op, sym("stp-pre")) or
                                ((al_eq(op, sym("ldr-x")) or al_eq(op, sym("ldur-x"))) and (al_len(al_at(st, 23)) > 0))))))
                    else xav_a64_step_post(ins, st, nst0, al_at(ctx, 7))
                ), "")

# Return true when AArch64 opcode `op` terminates a basic block.
# local
def xav_a64_term_op_p(op) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("brk")):
        return True
    else:
        return None

# Build `(imap bmap l2b local-lbls)` for one AArch64 function's instruction list.
# local
def xav_a64_index_loop(insts: list[Any], idx: int, cur_s: int, nb: int, prev_term: bool, blks_rev: list[Any], l2b: XaiStrIntMap, llbls: XaiStrSet) -> list[Any]:
    if (insts is None):
        b2 = (cons(cons(cur_s, idx), blks_rev) if (idx > cur_s) else blks_rev)
        return [reverse(b2), l2b, llbls]
    else:
        ins = head(insts)
        op = (head(ins) if pairp(ins) else None)
        is_lbl = al_eq(op, sym("lbl"))
        split = ((is_lbl if al_truthy(is_lbl) else prev_term) if (idx > cur_s) else None)
        blks1 = (cons(cons(cur_s, idx), blks_rev) if al_truthy(split) else blks_rev)
        ns = (idx if al_truthy(split) else cur_s)
        nb1 = (al_wrap((nb + 1)) if al_truthy(split) else nb)
        lk = (xav_lbl_key(xav_i1(ins)) if al_truthy(is_lbl) else None)
        l2b1 = (map_put(l2b, lk, nb1) if al_truthy(is_lbl) else l2b)
        ll1 = (map_put(llbls, lk, True) if al_truthy(is_lbl) else llbls)
        return xav_a64_index_loop(tail(insts), al_wrap((idx + 1)), ns, nb1, xav_a64_term_op_p(op), blks1, l2b1, ll1)

# Validate all instructions in `imap` linearly (opcode legality, operand bounds, `brk`, `--strict-unpriv`, `--allow-priv-isa`).
# local
def xav_a64_precheck_loop_opts(imap: list[Any], i: int, n: int, prev_trap_bl: bool, fn_name: str, strict_p: bool, allow_priv: bool) -> str:
    if (i >= n):
        return ""
    else:
        ins = al_at(imap, i)
        e = xav_a64_check_inst_op(ins, fn_name, i, prev_trap_bl, strict_p, allow_priv)
        if (not al_equal(e, "")):
            return e
        else:
            is_trap_bl = (
                (xav_a64_trap_lbl_p(xav_i1(ins)) if al_eq(head(ins), sym("bl")) else None)
                if pairp(ins)
                else None
            )
            return xav_a64_precheck_loop_opts(imap, al_wrap((i + 1)), n, is_trap_bl, fn_name, strict_p, allow_priv)

# Validate all instructions in `imap` linearly with `--allow-priv-isa` disabled (interprocedural CFG builder entrypoint).
# local
def xav_a64_precheck_loop(imap: list[Any], i: int, n: int, prev_trap_bl: bool, fn_name: str, strict_p: bool) -> str:
    return xav_a64_precheck_loop_opts(imap, i, n, prev_trap_bl, fn_name, strict_p, None)

# Clone an AArch64 34-slot abstract state vector for an edge refinement.
# local
def xav_a64_st_clone(st: list[Any]) -> list[Any]:
    return [
        al_at(st, 0),
        al_at(st, 1),
        al_at(st, 2),
        al_at(st, 3),
        al_at(st, 4),
        al_at(st, 5),
        al_at(st, 6),
        al_at(st, 7),
        al_at(st, 8),
        al_at(st, 9),
        al_at(st, 10),
        al_at(st, 11),
        al_at(st, 12),
        al_at(st, 13),
        al_at(st, 14),
        al_at(st, 15),
        al_at(st, 16),
        al_at(st, 17),
        al_at(st, 18),
        al_at(st, 19),
        al_at(st, 20),
        al_at(st, 21),
        al_at(st, 22),
        al_at(st, 23),
        al_at(st, 24),
        al_at(st, 25),
        al_at(st, 26),
        al_at(st, 27),
        al_at(st, 28),
        al_at(st, 29),
        al_at(st, 30),
        al_at(st, 31),
        al_at(st, 32),
        al_at(st, 33)
    ]

# Apply `(r < u)` to `st`, also tightening `sr` to `u - c` when `imap[i0 - 2]` is `(add-i r sr c)` on non-wrapping `sr`,
# or tightening an adjacent same-block `(mov-rr d r)` / `(mov-rr r sr)` copy to `u`.
# local
def xav_a64_st_with_ubnd_add(st: list[Any], imap: list[Any], s: int, i0: int, r: int, u: int) -> list[Any]:
    st1 = xav_a64_st_with_ubnd(st, r, u)
    if (i0 < al_wrap((s + 2))):
        return st1
    else:
        p2 = al_at(imap, al_wrap((i0 - 2)))
        if (al_eq(head(p2), sym("mov-rr")) and
            al_truthy(fixnump(xav_i1(p2))) and
            al_truthy(fixnump(xav_i2(p2))) and
            (xav_i1(p2) >= 0) and
            (xav_i1(p2) < 30) and
            (xav_i2(p2) >= 0) and
            (xav_i2(p2) < 30) and
            (not al_num_eq(xav_i1(p2), xav_i2(p2))) and
            (al_num_eq(xav_i1(p2), r) or al_num_eq(xav_i2(p2), r))):
            return xav_a64_st_with_ubnd(st1, (xav_i2(p2) if al_num_eq(xav_i1(p2), r) else xav_i1(p2)), u)
        elif (al_eq(head(p2), sym("add-i")) and
            al_equal(xav_i1(p2), r) and
            al_truthy(fixnump(xav_i2(p2))) and
            (xav_i2(p2) >= 0) and
            (xav_i2(p2) < 30) and
            (not al_num_eq(xav_i2(p2), r)) and
            al_truthy(fixnump(xav_i3(p2))) and
            (xav_i3(p2) >= 1) and
            (xav_i3(p2) < u) and
            (not al_num_eq((al_at(st, 7) & xav_bit(xav_i2(p2))), 0))):
            return xav_a64_st_with_ubnd(st1, xav_i2(p2), al_wrap((u - xav_i3(p2))))
        else:
            return st1

# Apply an unsigned upper-bound refinement `(r < u)` onto an AArch64 abstract state.
# local
def xav_a64_st_with_ubnd(st: list[Any], r: int, u: int) -> list[Any]:
    nu, nm = xav_a64_ubnd_tighten(al_at(st, 6), al_at(st, 7), r, u)
    return map_put(map_put(xav_a64_st_clone(st), 6, nu), 7, nm)

# `st` with the static-label taint (both `sa-m` halves) of `r` dropped: used only on edges that prove `r` equals a
# small constant (`cbz` taken, `cmp-i r k` + `eq` taken / `ne` fallthrough), never on range bounds, since a value in
# `[0, 4096)` may still carry bits of a label address (e.g. its low 12 bits).
# local
def xav_a64_st_drop_sa(st: list[Any], r: int) -> list[Any]:
    sa = al_at(st, 25)
    if ((not al_num_eq(sa, 0)) and
        (r >= 0) and
        (r < 30) and
        (not al_num_eq((((sa & 1073741823) | (sa >> 30)) & xav_bit(r)), 0))):
        k = (xav_bit(r) ^ 1073741823)
        return map_put(xav_a64_st_clone(st), 25, ((sa & k) | al_wrap((((sa >> 30) & k) << 30))))
    else:
        return st

# Set bit `bit` on slot `slot` of an AArch64 abstract state (for `hp-cand`, `clo-m`, `flags` edge refinements).
# local
def xav_a64_st_set_bit(st: list[Any], slot: int, bit: int) -> list[Any]:
    nv = xav_a64_st_clone(st)
    return map_put(nv, slot, (al_at(st, slot) | bit))

# Promote `r` to verified catch-record `crec-m` (clearing `unk-m` and `ccand-m` bits) on a proven `< x28+63392` edge.
# local
def xav_a64_st_promote_crec(st: list[Any], r: int) -> list[Any]:
    b = xav_bit(r)
    clr = (b ^ 2147483647)
    nv = xav_a64_st_clone(st)
    return map_put(map_put(map_put(nv, 16, (al_at(st, 16) & clr)), 18, (al_at(st, 18) & clr)), 19, (al_at(st, 19) | b))

# Record a proven nursery limit check (`r <= x26`): set `hp-cand` bit and lift `hp-rem` if `hp-pre[r] > 0`.
# local
def xav_a64_st_prove_hp(st: list[Any], r: int) -> list[Any]:
    nv = xav_a64_st_set_bit(st, 9, xav_bit(r))
    d = al_map_get_or(al_at(st, 8), r, 0)
    if (d > al_at(st, 10)):
        return map_put(nv, 10, d)
    else:
        return nv

# Compute taken and fallthrough refined states for a conditional branch ending block `[s, e)`.
# local
def xav_a64_refine_branch(imap: list[Any], s: int, e: int, st: list[Any]) -> tuple[list[Any], list[Any]]:
    i0 = al_wrap((e - 1))
    ins0 = al_at(imap, i0)
    op0 = head(ins0)
    if al_eq(op0, sym("cbz")):
        r = xav_i1(ins0)
        st_t0 = xav_a64_st_drop_sa(xav_a64_st_with_ubnd(st, r, 1), r)
        st_t = (
            map_put(st_t0, 20, (al_at(st_t0, 20) | 8))
            if ((r < 31) and (not al_num_eq((al_at(st, 27) & xav_bit(r)), 0)))
            else st_t0
        )
        is_catch = (al_bool(al_num_eq(r, 9)) and al_bool((not al_num_eq((al_at(st, 17) & xav_bit(9)), 0))))
        st_f0 = (xav_a64_st_set_bit(st, 20, 2) if al_truthy(is_catch) else st)
        wr = (
            xav_a64_sa_bl_wr_reg(xav_i1(al_at(imap, al_wrap((i0 - 1)))), imap, s, al_wrap((i0 - 1)))
            if (al_num_eq(r, 0) and
                (i0 >= al_wrap((s + 2))) and
                al_eq(head(al_at(imap, al_wrap((i0 - 1)))), sym("bl")))
            else 31
        )
        st_f1 = (xav_a64_st_drop_sa(st_f0, wr) if (wr < 31) else st_f0)
        st_f = (
            (
                lambda pv:
                    xav_a64_st_with_ubnd(st_f1, ((pv >> 12) & 31), (pv & 4095))
            )((al_at(st, 13)).get(al_wrap((5000 + r))))
            if ((5030 in al_at(st, 13)) and (al_wrap((5000 + r)) in al_at(st, 13)))
            else st_f1
        )
        return (st_t, st_f)
    elif al_eq(op0, sym("bcond")):
        cc = xav_i1(ins0)
        if (i0 < al_wrap((s + 1))):
            return (st, st)
        else:
            ins1 = al_at(imap, al_wrap((i0 - 1)))
            op1 = head(ins1)
            if (al_eq(op1, sym("cmp-i")) and (xav_i1(ins1) < 31)):
                r = xav_i1(ins1)
                k = xav_i2(ins1)
                clo_src = (
                    (
                        lambda ins2:
                            (
                                xav_i2(ins2)
                                if (al_eq(head(ins2), sym("and-bm")) and
                                    al_num_eq(xav_i1(ins2), r) and
                                    (xav_i2(ins2) < 31) and
                                    (not al_num_eq(xav_i2(ins2), r)) and
                                    al_num_eq(xav_i3(ins2), 0) and
                                    al_num_eq(xav_i4(ins2), 2) and
                                    al_truthy(xav_a64_elig_reg_p(xav_i2(ins2), al_at(st, 22))))
                                else -1
                            )
                    )(al_at(imap, al_wrap((i0 - 2))))
                    if (al_num_eq(k, 4) and (i0 >= al_wrap((s + 2))))
                    else -1
                )
                if ((al_equal(cc, "cs") or al_equal(cc, "hs") or al_equal(cc, "ae")) and (k >= 1)):
                    return (st, xav_a64_st_with_ubnd_add(st, imap, s, i0, r, k))
                elif (al_equal(cc, "hi") or al_equal(cc, "a")):
                    return (st, xav_a64_st_with_ubnd_add(st, imap, s, i0, r, al_wrap((k + 1))))
                elif ((al_equal(cc, "cc") or al_equal(cc, "lo") or al_equal(cc, "b")) and (k >= 1)):
                    return (xav_a64_st_with_ubnd_add(st, imap, s, i0, r, k), st)
                elif (al_equal(cc, "ls") or al_equal(cc, "be")):
                    return (xav_a64_st_with_ubnd_add(st, imap, s, i0, r, al_wrap((k + 1))), st)
                elif (al_equal(cc, "eq") or al_equal(cc, "e")):
                    st_t1 = (
                        xav_a64_st_drop_slot_from_ld(
                            xav_a64_st_drop_sa(xav_a64_st_with_ubnd(st, r, al_wrap((k + 1))), r),
                            imap,
                            al_wrap((i0 - 2)),
                            r,
                            True
                        )
                        if ((k >= 0) and (k < 4096))
                        else xav_a64_st_with_ubnd(st, r, al_wrap((k + 1)))
                    )
                    return ((xav_a64_st_set_bit(st_t1, 11, xav_bit(clo_src)) if (clo_src >= 0) else st_t1), st)
                elif al_equal(cc, "ne"):
                    st_f0 = (
                        xav_a64_st_drop_slot_from_ld(
                            xav_a64_st_drop_sa(xav_a64_st_with_ubnd(st, r, al_wrap((k + 1))), r),
                            imap,
                            al_wrap((i0 - 2)),
                            r,
                            True
                        )
                        if ((k >= 0) and (k < 4096))
                        else xav_a64_st_with_ubnd(st, r, al_wrap((k + 1)))
                    )
                    return (st, (xav_a64_st_set_bit(st_f0, 11, xav_bit(clo_src)) if (clo_src >= 0) else st_f0))
                else:
                    return (st, st)
            elif (al_eq(op1, sym("cmp-r")) and
                al_num_eq(xav_i2(ins1), 26) and
                (xav_i1(ins1) < 31) and
                (xav_i1(ins1) in al_at(st, 8))):
                r = xav_i1(ins1)
                if (al_equal(cc, "hi") or al_equal(cc, "a")):
                    return (st, xav_a64_st_prove_hp(st, r))
                elif (al_equal(cc, "ls") or al_equal(cc, "be")):
                    return (xav_a64_st_prove_hp(st, r), st)
                else:
                    return (st, st)
            elif (al_eq(op1, sym("cmp-r")) and
                (xav_i1(ins1) < 31) and
                (not al_num_eq((al_at(st, 18) & xav_bit(xav_i1(ins1))), 0)) and
                (xav_i2(ins1) in al_at(st, 14)) and
                al_num_eq((al_at(st, 14)).get(xav_i2(ins1)), 63392)):
                r = xav_i1(ins1)
                if (al_equal(cc, "cs") or al_equal(cc, "hs") or al_equal(cc, "ae")):
                    return (st, xav_a64_st_promote_crec(st, r))
                elif (al_equal(cc, "cc") or al_equal(cc, "lo") or al_equal(cc, "b")):
                    return (xav_a64_st_promote_crec(st, r), st)
                else:
                    return (st, st)
            elif (al_eq(op1, sym("cmp-r")) and
                (xav_i1(ins1) < 31) and
                (xav_i2(ins1) < 31) and
                (xav_i2(ins1) in al_at(st, 13))):
                r = xav_i1(ins1)
                k = (al_at(st, 13)).get(xav_i2(ins1))
                if ((k <= 0) or (k > 1073741824)):
                    return (st, st)
                elif (al_equal(cc, "hi") or al_equal(cc, "a")):
                    return (st, xav_a64_st_with_ubnd(st, r, al_wrap((k + 1))))
                elif (al_equal(cc, "ls") or al_equal(cc, "be")):
                    return (xav_a64_st_with_ubnd(st, r, al_wrap((k + 1))), st)
                elif (al_equal(cc, "cs") or al_equal(cc, "hs") or al_equal(cc, "ae")):
                    return (st, xav_a64_st_with_ubnd(st, r, k))
                elif (al_equal(cc, "cc") or al_equal(cc, "lo") or al_equal(cc, "b")):
                    return (xav_a64_st_with_ubnd(st, r, k), st)
                else:
                    return (st, st)
            else:
                return (st, st)
    else:
        return (st, st)

# Match a jump-table dispatch ending at `(br dst)` (`adr-lbl base xjtbl_*` -> `ldr-rx dst base idx 1` -> `br dst`),
# returning `(values t jtbl-lbl idx-reg)` or `(values nil nil -1)`.
# local
def xav_a64_match_jtbl_br(imap: list[Any], s: int, i0: int, dst: int) -> tuple[bool, str, int]:
    if (i0 < al_wrap((s + 2))):
        return (None, "", -1)
    else:
        ld = al_at(imap, al_wrap((i0 - 1)))
        ad = al_at(imap, al_wrap((i0 - 2)))
        if (al_eq(head(ld), sym("ldr-rx")) and
            al_num_eq(xav_i1(ld), dst) and
            al_num_eq(xav_i4(ld), 1) and
            (xav_i3(ld) < 31) and
            (not al_num_eq(xav_i2(ld), xav_i3(ld))) and
            al_eq(head(ad), sym("adr-lbl")) and
            al_num_eq(xav_i1(ad), xav_i2(ld)) and
            stringp(xav_i2(ad)) and
            al_truthy(xav_str_starts_with_p(xav_i2(ad), "xjtbl_"))):
            return (True, xav_i2(ad), xav_i3(ld))
        else:
            return (None, "", -1)

# Resolve every slot target in a jump-table manifest to its local block index, rejecting any non-local/undefined slot.
# local
def xav_a64_jtbl_targets(slots: list[Any], l2b: XaiStrIntMap, st: list[Any], tlbl: str, fn_name: str, idx: int, acc: list[Any]) -> tuple[bool, list[Any], str]:
    if (slots is None):
        return (True, acc, "")
    else:
        t0 = head(slots)
        tk = xav_lbl_key(t0)
        if (not (tk in l2b)):
            return (None, None, (fn_name + "@" + str(idx) + ": jump-table " + tlbl + " target " + str(t0) + " is not a local label"))
        else:
            return xav_a64_jtbl_targets(tail(slots), l2b, st, tlbl, fn_name, idx, cons(cons(l2b.get(tk), st), acc))

# True when `[k, k + 6)` inside `[s, lim)` is the exact compiler catch-enter sequence installing record R with handler
# L: `(stp-off P 29 R 0) (mov-rr T 31) (str-x T R 16) (adr-lbl T L) (str-x T R 24) (str-x R 28 208)`, so the record
# holds the current x29 and sp and the unwinder lands at a block verified with exactly that frame.
# local
def xav_a64_catch_enter_at_p(imap: list[Any], s: int, lim: int, k: int) -> bool:
    return (
        (
            (
                lambda i0, i1, i3:
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        lambda r, tt:
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                al_equal(al_at(imap, al_wrap((k + 4))), [sym("str-x"), tt, r, 24]) and
                                                                                al_equal(al_at(imap, al_wrap((k + 5))), [sym("str-x"), r, 28, 208])
                                                                            )
                                                                            if al_truthy(xav_a64_local_lbl_p(nth(2, i3)))
                                                                            else None
                                                                        )
                                                                        if al_num_eq(nth(1, i3), tt)
                                                                        else None
                                                                    )
                                                                    if al_eq(head(i3), sym("adr-lbl"))
                                                                    else None
                                                                )
                                                                if al_equal(al_at(imap, al_wrap((k + 2))), [sym("str-x"), tt, r, 16])
                                                                else None
                                                            )
                                                    )(xav_i3(i0), xav_i1(i1))
                                                    if (not al_num_eq(xav_i1(i1), xav_i3(i0)))
                                                    else None
                                                )
                                                if (xav_i1(i1) < 31)
                                                else None
                                            )
                                            if al_num_eq(xav_i2(i1), 31)
                                            else None
                                        )
                                        if al_eq(head(i1), sym("mov-rr"))
                                        else None
                                    )
                                    if (xav_i3(i0) < 31)
                                    else None
                                )
                                if al_num_eq(xav_i4(i0), 0)
                                else None
                            )
                            if al_num_eq(xav_i2(i0), 29)
                            else None
                        )
                        if al_eq(head(i0), sym("stp-off"))
                        else None
                    )
            )(al_at(imap, k), al_at(imap, al_wrap((k + 1))), al_at(imap, al_wrap((k + 3))))
            if (al_wrap((k + 5)) < lim)
            else None
        )
        if (k >= s)
        else None
    )

# True when `[k, k + 5)` inside `[s, lim)` is the 5-instruction paired catch-enter sequence:
# `(stp-off P 29 R 0) (mov-rr T1 31) (adr-lbl T2 L) (stp-off T1 T2 R 2) (str-x R 28 208)`.
# local
def xav_a64_catch_enter_5_at_p(imap: list[Any], s: int, lim: int, k: int) -> bool:
    return (
        (
            (
                lambda i0, i1, i2:
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            lambda r, t1, t2:
                                                                                (
                                                                                    al_equal(al_at(imap, al_wrap((k + 3))), [sym("stp-off"), t1, t2, r, 2]) and
                                                                                    al_equal(al_at(imap, al_wrap((k + 4))), [sym("str-x"), r, 28, 208])
                                                                                )
                                                                        )(xav_i3(i0), xav_i1(i1), xav_i1(i2))
                                                                        if al_truthy(xav_a64_local_lbl_p(nth(2, i2)))
                                                                        else None
                                                                    )
                                                                    if (not al_num_eq(xav_i1(i2), xav_i1(i1)))
                                                                    else None
                                                                )
                                                                if (not al_num_eq(xav_i1(i2), xav_i3(i0)))
                                                                else None
                                                            )
                                                            if (xav_i1(i2) < 31)
                                                            else None
                                                        )
                                                        if al_eq(head(i2), sym("adr-lbl"))
                                                        else None
                                                    )
                                                    if (not al_num_eq(xav_i1(i1), xav_i3(i0)))
                                                    else None
                                                )
                                                if (xav_i1(i1) < 31)
                                                else None
                                            )
                                            if al_num_eq(xav_i2(i1), 31)
                                            else None
                                        )
                                        if al_eq(head(i1), sym("mov-rr"))
                                        else None
                                    )
                                    if (xav_i3(i0) < 31)
                                    else None
                                )
                                if al_num_eq(xav_i4(i0), 0)
                                else None
                            )
                            if al_num_eq(xav_i2(i0), 29)
                            else None
                        )
                        if al_eq(head(i0), sym("stp-off"))
                        else None
                    )
            )(al_at(imap, k), al_at(imap, al_wrap((k + 1))), al_at(imap, al_wrap((k + 2))))
            if (al_wrap((k + 4)) < lim)
            else None
        )
        if (k >= s)
        else None
    )

# Return the start of the 6- or 5-instruction catch-enter sequence that store instruction `i` belongs to, or -1.
# local
def xav_a64_catch_enter_k(imap: list[Any], s: int, lim: int, i: int) -> int:
    op = head(al_at(imap, i))
    if (not (al_eq(op, sym("str-x")) or al_eq(op, sym("stp-off")))):
        return -1
    elif al_truthy(xav_a64_catch_enter_at_p(imap, s, lim, i)):
        return i
    elif al_truthy(xav_a64_catch_enter_at_p(imap, s, lim, al_wrap((i - 2)))):
        return al_wrap((i - 2))
    elif al_truthy(xav_a64_catch_enter_at_p(imap, s, lim, al_wrap((i - 4)))):
        return al_wrap((i - 4))
    elif al_truthy(xav_a64_catch_enter_at_p(imap, s, lim, al_wrap((i - 5)))):
        return al_wrap((i - 5))
    elif al_truthy(xav_a64_catch_enter_5_at_p(imap, s, lim, i)):
        return i
    elif al_truthy(xav_a64_catch_enter_5_at_p(imap, s, lim, al_wrap((i - 3)))):
        return al_wrap((i - 3))
    elif al_truthy(xav_a64_catch_enter_5_at_p(imap, s, lim, al_wrap((i - 4)))):
        return al_wrap((i - 4))
    else:
        return -1

# True when store `i` is the compiler's catch-record pop `(ldr-x R 28 208) (ldr-x R R 0) (str-x R 28 208)`: it
# reinstalls the link word of the current catch top.
# local
def xav_a64_catch_pop_at_p(imap: list[Any], s: int, i: int) -> bool:
    ins = al_at(imap, i)
    return (
        (
            (
                (
                    (
                        lambda r:
                            (
                                al_bool((r < 28)) and
                                (
                                    al_equal(al_at(imap, al_wrap((i - 1))), [sym("ldr-x"), r, r, 0]) and
                                    al_equal(al_at(imap, al_wrap((i - 2))), [sym("ldr-x"), r, 28, 208])
                                )
                            )
                    )(xav_i1(ins))
                    if al_num_eq(xav_i3(ins), 208)
                    else None
                )
                if al_num_eq(xav_i2(ins), 28)
                else None
            )
            if al_eq(head(ins), sym("str-x"))
            else None
        )
        if (i >= al_wrap((s + 2)))
        else None
    )

# Build the CFG edge from a potential throw point in state `st` (a call, or with `trap-p` a trap branch) to the
# innermost own catch handler of stack `h`: the unwinder pops the record and lands with the record's sp and x29, every
# callee-saved register dirty (skipped frames never restore them). It restores nothing else: x0 is the delivered value
# (on a trap edge this function's own x0), every x1..x25 is an unknown-offset pointer (the lanes x1..x7 dead until a
# verified multi-value receive revives them, x9/x10 the popped record and its prev link, x19..x25 and the caller-saved
# scratch what the thrower or the unwinder left; xav-a64-hdl-unk-m, xav-a64-hdl-hdlv), and pre-throw pointers and
# static addresses (FP/SIMD ones too) stay tainted (xav-a64-hdl-sa-m), like the stack words below the record's sp
# (released by xav-a64-del-below). Fails on an unknown stack, a dead frame or an sp above the record's.
# local
def xav_a64_unwind_edges(st: list[Any], h, fn_name: str, idx: int, trap_p: bool) -> tuple[bool, list[Any], str]:
    if al_eq(h, sym("unk")):
        return (None, None, (fn_name + "@" + str(idx) + ": potential throw with an unknown catch handler stack"))
    elif (not al_truthy(xav_a64_hstk_live_p(h))):
        return (True, None, "")
    else:
        e = head(tail(h))
        hsp = nth(1, e)
        hfp = nth(2, e)
        if (not (al_truthy(al_at(st, 1)) and
            al_truthy(al_at(st, 2)) and
            al_num_eq(al_at(st, 3), hfp) and
            (al_at(st, 0) <= hsp))):
            return (None, None, (fn_name + "@" + str(idx) + ": potential throw outside the frame of its installed catch record"))
        else:
            return (True, [
                cons(
                    head(e),
                    xav_a64_mk_st(hsp, True, True, hfp, 32767, xav_a64_inval_cs_slots(map_keys(al_at(st, 5)), al_at(st, 5), -1099511627776, hsp, -1, -1), {}, 0, {}, 0, 0, 0, 0, {}, map_put({}, 28, 0), {}, xav_a64_hdl_unk_m(st, trap_p), 0, 0, 0, 31744, 0, xav_a64_hdl_elig_m(st, trap_p), (
                        al_at(st, 23)
                        if al_num_eq(al_len(al_at(st, 23)), 0)
                        else xav_a64_del_below(al_at(st, 23), hsp)
                    ), al_at(st, 24), xav_a64_hdl_sa_m(st, trap_p), cons(sym("h"), tail(tail(h))), 0, al_at(st, 28), 0, 0, xav_a64_hdl_hdlv(st), xav_us_drop_below(al_at(st, 32), hsp), (al_at(st, 33) & (2415918849 if al_truthy(trap_p) else 2415918848)))
                )
            ], "")

# Advance the catch-handler stack across instruction `i` (pre-state `st`, post-state `nst`): the catch-enter install
# pushes `(handler-block sp fp)`, the compiler pop idiom pops, any other catch-top store makes an installed stack
# unknown, and a call (a potential throw) yields an unwind edge to the innermost own handler (a trap edge for a direct
# call of rt_unwind_return, which delivers this function's own x0).
# local
def xav_a64_catch_step(ins: list[Any], st: list[Any], nst: list[Any], imap: list[Any], s: int, lim: int, k: int, i: int, l2b: XaiStrIntMap, fn_name: str) -> tuple[bool, list[Any], str, list[Any]]:
    op = head(ins)
    h = al_at(st, 26)
    if (al_eq(op, sym("bl")) or al_eq(op, sym("blr"))):
        ok, edges, err = xav_a64_unwind_edges(st, h, fn_name, i, (al_eq(op, sym("bl")) and al_equal(xav_i1(ins), "rt_unwind_return")))
        return (ok, nst, err, edges)
    elif (not al_truthy(xav_a64_top_store_p(ins, st))):
        return (True, nst, "", None)
    elif ((k >= 0) and
        ((al_num_eq(i, al_wrap((k + 5))) and al_truthy(xav_a64_catch_enter_at_p(imap, s, lim, k))) or
            (al_num_eq(i, al_wrap((k + 4))) and al_truthy(xav_a64_catch_enter_5_at_p(imap, s, lim, k))))):
        lk = xav_lbl_key(nth(2, al_at(imap, al_wrap((i - 2)))))
        r = xav_i1(ins)
        if (not (lk in l2b)):
            return (None, nst, (fn_name + "@" + str(i) + ": catch handler label is not a local block"), None)
        elif (not al_truthy(al_at(st, 1))):
            return (None, nst, (fn_name + "@" + str(i) + ": catch record installed outside an active x29 frame"), None)
        elif (al_num_eq((al_at(st, 19) & xav_bit(r)), 0) and al_num_eq((al_at(st, 20) & 8), 0)):
            return (None, nst, (fn_name + "@" + str(i) + ": TC initial catch frame installed while the catch top may be non-null"), None)
        elif al_eq(h, sym("unk")):
            return (True, xav_a64_top_store_clear(nst), "", None)
        else:
            return (True, map_put(xav_a64_top_store_clear(nst), 26, cons(sym("h"), cons([l2b.get(lk), al_at(st, 0), al_at(st, 3)], (tail(h) if pairp(h) else None)))), "", None)
    elif al_truthy(xav_a64_catch_pop_at_p(imap, s, i)):
        n2 = xav_a64_top_store_clear(nst)
        return (True, (
            map_put(n2, 26, (h if al_eq(h, sym("unk")) else cons(sym("h"), tail(tail(h)))))
            if al_truthy(xav_a64_hstk_live_p(h))
            else n2
        ), "", None)
    elif (h is None):
        return (True, xav_a64_top_store_clear(nst), "", None)
    else:
        return (True, map_put(xav_a64_top_store_clear(nst), 26, sym("unk")), "", None)

# State after any store to the catch top: every record built so far (`crec-m`) or about to be (`ccand-m`) may now alias
# a live record and keeps only its unknown-pointer taint, and `ftop-m` plus the proven-null top flag 8 are void, so a
# new record must be rebuilt from a fresh catch-top load (it then lies strictly above every live record).
# local
def xav_a64_top_store_clear(nst: list[Any]) -> list[Any]:
    n2 = xav_a64_st_clone(nst)
    return map_put(map_put(map_put(map_put(map_put(n2, 16, (al_at(nst, 16) | (al_at(nst, 18) | al_at(nst, 19)))), 18, 0), 19, 0), 27, 0), 20, (al_at(nst, 20) & (8 ^ 67108863)))

# True when `ins` stores to the catch top word [x28 + 208] (directly or through an exact TC pointer).
# local
def xav_a64_top_store_p(ins: list[Any], st: list[Any]) -> bool:
    op = head(ins)
    if (al_eq(op, sym("str-x")) or
        al_eq(op, sym("stur-x")) or
        al_eq(op, sym("stp-off")) or
        al_eq(op, sym("stp-pre")) or
        al_eq(op, sym("str-w")) or
        al_eq(op, sym("stur-w")) or
        al_eq(op, sym("str-h")) or
        al_eq(op, sym("stur-h")) or
        al_eq(op, sym("str-b")) or
        al_eq(op, sym("stur-b")) or
        al_eq(op, sym("str-d")) or
        al_eq(op, sym("stur-d")) or
        al_eq(op, sym("str-s")) or
        al_eq(op, sym("stur-s")) or
        al_eq(op, sym("str-q")) or
        al_eq(op, sym("stur-q")) or
        al_eq(op, sym("stp-d-off")) or
        al_eq(op, sym("stp-q-off"))):
        is_st, base, lo, hi = xav_a64_store_span(ins)
        return (
            (
                lambda is_tc, toff:
                    (
                        (al_bool((al_wrap((toff + lo)) < 216)) and al_bool((al_wrap((toff + hi)) > 208)))
                        if al_truthy(is_tc)
                        else None
                    )
            )(*(xav_a64_tc_base_off(base, al_at(st, 14))))
            if al_truthy(is_st)
            else None
        )
    else:
        return None

# Return the unwind edges of a block terminator that is a potential throw (a direct or conditional branch to a
# noreturn trap / unwind label), taken from the pre-terminator state `st`.
# local
def xav_a64_term_throw_edges(ins0: list[Any], st: list[Any], fn_name: str, idx: int) -> tuple[bool, list[Any], str]:
    op0 = head(ins0)
    tgt = (lambda __xar_k: (xav_i1(ins0) if al_equal(__xar_k, sym("b")) else (xav_i2(ins0) if al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbnz")) else (xav_i3(ins0) if al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbnz")) else None))))(op0)
    if (stringp(tgt) and al_truthy(xav_a64_trap_lbl_p(tgt))):
        return xav_a64_trap_unwind_edges(st, tgt, fn_name, idx)
    else:
        return (True, None, "")

# Step all non-terminator instructions in block `[s, lim)`, returning `(values ok st err extra-edges dead)` where the
# extra edges lead from potential throw points to the function's own catch handlers and `dead` marks a block cut short
# by a call to a noreturn trap / unwind label (xav-a64-trap-lbl-p), whose fallthrough never executes.
# local
def xav_a64_step_blk_body(imap: list[Any], s: int, i: int, lim: int, st: list[Any], fn_entries: XaiStrSet, local_lbls: XaiStrSet, l2b: XaiStrIntMap, strict_p: bool, fn_name: str, acc: list[Any], t2_in_b: int, ctx: list[Any]) -> tuple[bool, list[Any], str, list[Any], bool]:
    if (i >= lim):
        return (True, st, "", acc, None)
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if (al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("lbl")) or al_equal(__xar_k, sym("nop")) or al_equal(__xar_k, sym("align32")) or al_equal(__xar_k, sym("cmp-i")) or al_equal(__xar_k, sym("cmp-r")) or al_equal(__xar_k, sym("cmp-r-lsl")) or al_equal(__xar_k, sym("tst-bm")) or al_equal(__xar_k, sym("tst-r")) or al_equal(__xar_k, sym("ccmp-i")) or al_equal(__xar_k, sym("cmp-sp")) or al_equal(__xar_k, sym("fcmp-d")) or al_equal(__xar_k, sym("fcmp-s")) or al_equal(__xar_k, sym("cmn-i")) or al_equal(__xar_k, sym("cmn-r")) else None))(op)) and
            al_num_eq((al_at(st, 20) & 65537), 0) and
            al_num_eq(al_at(st, 31), 0) and
            ((not al_truthy(al_at(ctx, 8))) or (((al_at(st, 20) >> 10) & 31) >= 30))):
            return xav_a64_step_blk_body(imap, s, al_wrap((i + 1)), lim, st, fn_entries, local_lbls, l2b, strict_p, fn_name, acc, t2_in_b, ctx)
        else:
            next_brk = (
                al_eq(op, sym("bl")) and
                (
                    al_bool((al_wrap((i + 1)) < al_len(imap))) and
                    al_equal(al_at(imap, al_wrap((i + 1))), [sym("brk"), 0])
                )
            )
            k = (
                xav_a64_catch_enter_k(imap, s, lim, i)
                if (al_eq(op, sym("str-x")) or al_eq(op, sym("stp-off")))
                else -1
            )
            ok, nst, err = xav_a64_step_inst(ins, st, fn_entries, local_lbls, strict_p, fn_name, i, next_brk, al_bool((k >= 0)), t2_in_b, ctx)
            fe = (
                xav_a64_fuel_tick_err(imap, s, i, st, fn_name)
                if (al_truthy(ok) and (al_eq(op, sym("str-x")) or al_eq(op, sym("stur-x"))))
                else ""
            )
            if ((not al_truthy(ok)) or (not al_equal(fe, ""))):
                return (None, st, (err if (not al_truthy(ok)) else fe), acc, None)
            elif (not al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("bl")) or al_equal(__xar_k, sym("blr")) or al_equal(__xar_k, sym("str-x")) or al_equal(__xar_k, sym("stur-x")) or al_equal(__xar_k, sym("stp-off")) or al_equal(__xar_k, sym("stp-pre")) or al_equal(__xar_k, sym("str-w")) or al_equal(__xar_k, sym("stur-w")) or al_equal(__xar_k, sym("str-h")) or al_equal(__xar_k, sym("stur-h")) or al_equal(__xar_k, sym("str-b")) or al_equal(__xar_k, sym("stur-b")) or al_equal(__xar_k, sym("str-d")) or al_equal(__xar_k, sym("stur-d")) or al_equal(__xar_k, sym("str-s")) or al_equal(__xar_k, sym("stur-s")) or al_equal(__xar_k, sym("str-q")) or al_equal(__xar_k, sym("stur-q")) or al_equal(__xar_k, sym("stp-d-off")) or al_equal(__xar_k, sym("stp-q-off")) else None))(op))):
                return xav_a64_step_blk_body(imap, s, al_wrap((i + 1)), lim, nst, fn_entries, local_lbls, l2b, strict_p, fn_name, acc, t2_in_b, ctx)
            else:
                okc, nst2, errc, edges = xav_a64_catch_step(ins, st, nst, imap, s, lim, k, i, l2b, fn_name)
                acc1 = (acc if (edges is None) else append(edges, acc))
                if (not al_truthy(okc)):
                    return (None, st, errc, acc, None)
                elif (al_eq(op, sym("bl")) and al_truthy(xav_a64_trap_lbl_p(xav_i1(ins)))):
                    return (True, nst2, "", acc1, True)
                else:
                    return xav_a64_step_blk_body(imap, s, al_wrap((i + 1)), lim, nst2, fn_entries, local_lbls, l2b, strict_p, fn_name, acc1, t2_in_b, ctx)

# Validate a block terminator and return its outgoing `(dst-blk . dst-st)` edge list.
# local
def xav_a64_step_term(imap: list[Any], b: int, nb: int, s: int, e: int, st: list[Any], l2b: XaiStrIntMap, jtbl_m: dict[str, list[Any]], fn_entries: XaiStrSet, strict_p: bool, fn_name: str, ctx: list[Any]) -> tuple[bool, list[Any], str]:
    i0 = al_wrap((e - 1))
    ins0 = al_at(imap, i0)
    op0 = head(ins0)
    __xar_case_k = op0
    if al_equal(__xar_case_k, sym("ret")):
        ee = xav_a64_check_exit(st, fn_name, i0, "ret", al_at(ctx, 6))
        if al_equal(ee, ""):
            return (True, None, "")
        else:
            return (None, None, ee)
    elif al_equal(__xar_case_k, sym("brk")):
        return (True, None, "")
    elif al_equal(__xar_case_k, sym("b")):
        tgt = xav_i1(ins0)
        tk = xav_lbl_key(tgt)
        if (tk in l2b):
            return (True, [cons(l2b.get(tk), st)], "")
        elif al_truthy(xav_a64_local_lbl_p(tgt)):
            return (None, None, (fn_name + "@" + str(i0) + ": branch to undefined local label: " + str(tgt)))
        else:
            pe = xav_a64_target_policy_err(tgt, fn_entries, strict_p, fn_name, i0)
            ee = (
                ""
                if al_truthy(xav_a64_trap_lbl_p(tgt))
                else xav_a64_check_exit(st, fn_name, i0, ("tail branch to " + str(tgt)), al_at(ctx, 6))
            )
            se = xav_a64_sink_err(tgt, st, fn_entries, ctx, fn_name, i0)
            re = xav_a64_rmv_tail_err(tgt, al_at(ctx, 1), al_at(ctx, 6), fn_name, i0)
            if (not al_equal(pe, "")):
                return (None, None, pe)
            elif ((not al_equal(ee, "")) and
                (not al_truthy(xav_str_starts_with_p(tgt, "rt_"))) and
                (not al_truthy(xav_a64_env_fn_p(tgt, fn_entries)))):
                return (None, None, ee)
            elif (not al_equal(se, "")):
                return (None, None, se)
            elif al_truthy(xav_a64_trap_lbl_p(tgt)):
                return (True, None, "")
            elif (not al_equal(ee, "")):
                return (None, None, ee)
            elif (not al_equal(re, "")):
                return (None, None, re)
            else:
                return (True, None, "")
    elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")):
        if (al_wrap((b + 1)) >= nb):
            return (None, None, (fn_name + "@" + str(i0) + ": conditional branch falls off end of function"))
        else:
            tgt = (xav_i3(ins0) if (al_eq(op0, sym("tbz")) or al_eq(op0, sym("tbnz"))) else xav_i2(ins0))
            tk = xav_lbl_key(tgt)
            st_t, st_f = xav_a64_refine_branch_mv(imap, s, e, st, al_at(ctx, 9))
            if (tk in l2b):
                ck = (
                    (
                        lambda ins1, cs:
                            (
                                (
                                    lambda eqp, cc:
                                        (1 if ((al_equal(cc, "eq") and al_truthy(eqp)) or (al_equal(cc, "ne") and (not al_truthy(eqp)))) else (2 if ((al_equal(cc, "eq") and (not al_truthy(eqp))) or (al_equal(cc, "ne") and al_truthy(eqp))) else 0))
                                )(al_bool(al_num_eq(cs.get(xav_i1(ins1)), cs.get(xav_i2(ins1)))), xav_i1(ins0))
                                if (al_eq(head(ins1), sym("cmp-r")) and
                                    (xav_i1(ins1) in cs) and
                                    (xav_i2(ins1) in cs) and
                                    al_truthy(xav_a64_k48_p(cs.get(xav_i1(ins1)))) and
                                    al_truthy(xav_a64_k48_p(cs.get(xav_i2(ins1)))))
                                else 0
                            )
                    )(al_at(imap, al_wrap((i0 - 1))), al_at(st, 13))
                    if (al_eq(op0, sym("bcond")) and (i0 >= al_wrap((s + 1))))
                    else 0
                )
                if al_num_eq(ck, 1):
                    return (True, [cons(l2b.get(tk), st_t)], "")
                elif al_num_eq(ck, 2):
                    return (True, [cons(al_wrap((b + 1)), st_f)], "")
                else:
                    return (True, [cons(l2b.get(tk), st_t), cons(al_wrap((b + 1)), st_f)], "")
            elif al_truthy(xav_a64_local_lbl_p(tgt)):
                return (None, None, (fn_name + "@" + str(i0) + ": conditional branch to undefined local label: " + str(tgt)))
            else:
                pe = xav_a64_target_policy_err(tgt, fn_entries, strict_p, fn_name, i0)
                ee = (
                    ""
                    if al_truthy(xav_a64_trap_lbl_p(tgt))
                    else xav_a64_check_exit(st_t, fn_name, i0, ("conditional tail branch to " + str(tgt)), al_at(ctx, 6))
                )
                se = xav_a64_sink_err(tgt, st_t, fn_entries, ctx, fn_name, i0)
                re = xav_a64_rmv_tail_err(tgt, al_at(ctx, 1), al_at(ctx, 6), fn_name, i0)
                if (not al_equal(pe, "")):
                    return (None, None, pe)
                elif ((not al_equal(ee, "")) and
                    (not al_truthy(xav_str_starts_with_p(tgt, "rt_"))) and
                    (not al_truthy(xav_a64_env_fn_p(tgt, fn_entries)))):
                    return (None, None, ee)
                elif (not al_equal(se, "")):
                    return (None, None, se)
                elif al_truthy(xav_a64_trap_lbl_p(tgt)):
                    return (True, [cons(al_wrap((b + 1)), st_f)], "")
                elif (not al_equal(ee, "")):
                    return (None, None, ee)
                elif (not al_equal(re, "")):
                    return (None, None, re)
                else:
                    return (True, [cons(al_wrap((b + 1)), st_f)], "")
    elif al_equal(__xar_case_k, sym("br")):
        r = xav_i1(ins0)
        is_jt, tlbl, ireg = xav_a64_match_jtbl_br(imap, s, i0, r)
        if al_truthy(is_jt):
            slots = al_map_get_or(jtbl_m, tlbl, None)
            if (not pairp(slots)):
                return (None, None, (fn_name + "@" + str(i0) + ": missing jump-table metadata for " + str(tlbl)))
            else:
                span = xav_list_len(slots)
                ubnds = al_at(st, 6)
                um = al_at(st, 7)
                if al_num_eq((um & xav_bit(ireg)), 0):
                    return (None, None, (fn_name + "@" + str(i0) + ": jump-table " + str(tlbl) + " index x" + str(ireg) + " not proven in [0, " + str(span) + ")"))
                elif (ubnds.get(ireg) > span):
                    return (None, None, (fn_name + "@" + str(i0) + ": jump-table " + str(tlbl) + " index x" + str(ireg) + " bound " + str(ubnds.get(ireg)) + " exceeds table span " + str(span)))
                else:
                    return xav_a64_jtbl_targets(slots, l2b, st, tlbl, fn_name, i0, None)
        elif ((not al_num_eq((al_at(st, 12) & xav_bit(r)), 0)) and
            al_num_eq((al_at(st, 11) & xav_bit(9)), 0)):
            return (None, None, (fn_name + "@" + str(i0) + ": closure tail br x" + str(r) + " without a guarded closure environment in x9"))
        elif ((not al_num_eq((al_at(st, 12) & xav_bit(r)), 0)) and (not al_truthy(xav_a64_env_wr_p(st, r)))):
            return (None, None, (fn_name + "@" + str(i0) + ": closure tail br x" + str(r) + " with the code word of a guarded" + " closure other than the closure environment x9 (mixed closure code word and environment)"))
        elif (not al_num_eq((al_at(st, 12) & xav_bit(r)), 0)):
            ee = xav_a64_check_exit(st, fn_name, i0, "closure tail br", al_at(ctx, 6))
            re = xav_a64_rmv_tail_err("closure", al_at(ctx, 1), al_at(ctx, 6), fn_name, i0)
            bad0 = (255 & (xav_a64_all_ptr_mask(st) | al_at(st, 33)))
            am = (
                xav_env_a_clo_use(imap, al_wrap((i0 - 1)), 32, r, True)
                if ((not al_num_eq(bad0, 0)) or (not al_num_eq(al_at(al_at(ctx, 9), 4), 0)))
                else 0
            )
            bad = (bad0 & am)
            ie = xav_a64_sa_ind_store_err(st, ctx, am, fn_name, i0, "closure tail br")
            if (not al_equal(ee, "")):
                return (None, None, ee)
            elif (not al_equal(re, "")):
                return (None, None, re)
            elif (not al_num_eq(bad, 0)):
                return (None, None, (fn_name + "@" + str(i0) + ": frame/stack/TC pointer passed in x" + str(xav_first_bit_loop(bad, 0)) + " to closure tail br"))
            elif (not al_equal(ie, "")):
                return (None, None, ie)
            else:
                return (True, None, "")
        else:
            return (None, None, (fn_name + "@" + str(i0) + ": unvalidated indirect branch br x" + str(r)))
    else:
        if (al_wrap((b + 1)) >= nb):
            return (None, None, (fn_name + "@" + str(i0) + ": control falls off end of function"))
        else:
            return (True, [cons(al_wrap((b + 1)), st)], "")

# Push outgoing CFG edges into the worklist, merging states at already-visited blocks.
# local
def xav_a64_push_edges(edges: list[Any], in_map: dict[int, list[Any]], wl: list[Any], fn_name: str) -> tuple[bool, dict[int, list[Any]], list[Any], str]:
    if (edges is None):
        return (True, in_map, wl, "")
    else:
        ed = head(edges)
        dst = head(ed)
        nst = tail(ed)
        if (not (dst in in_map)):
            return xav_a64_push_edges(tail(edges), map_put(in_map, dst, nst), cons(dst, wl), fn_name)
        else:
            old = in_map.get(dst)
            okm, mst, em = xav_a64_st_merge(old, nst, fn_name, dst)
            if (not al_truthy(okm)):
                return (None, in_map, None, em)
            elif al_truthy(xav_a64_st_eq_p(old, mst)):
                return xav_a64_push_edges(tail(edges), in_map, wl, fn_name)
            else:
                return xav_a64_push_edges(tail(edges), map_put(in_map, dst, mst), cons(dst, wl), fn_name)

# The state of the first edge of `edges` that enters block 0 (the function entry) without the unmodified entry closure
# in x9 (EN, xav-a64-env-en-p), or nil.
# local
def xav_a64_entry_edges_bad(edges: list[Any]):
    if (edges is None):
        return None
    elif (al_num_eq(head(head(edges)), 0) and (not al_truthy(xav_a64_env_en_p(tail(head(edges)))))):
        return tail(head(edges))
    else:
        return xav_a64_entry_edges_bad(tail(edges))

# xav-a64-push-edges after the entry check of a function that reads x9 on entry (xav-a64-env-fn-p): a branch back to
# its entry block re-enters its body with that environment, so it must still carry its unmodified entry closure in
# x9 (instruction `i` names the branch in the diagnostic).
# local
def xav_a64_push_edges_env(edges: list[Any], in_map: dict[int, list[Any]], wl: list[Any], fn_name: str, fn_entries: XaiStrSet, i: int) -> tuple[bool, dict[int, list[Any]], list[Any], str]:
    bad = xav_a64_entry_edges_bad(edges)
    if ((not (bad is None)) and al_truthy(xav_a64_env_fn_p(fn_name, fn_entries))):
        return (None, in_map, None, (fn_name + "@" + str(i) + ": branch back to the entry of a function that reads x9 as its closure" + " environment with an x9 " + (
            "other than its unmodified entry closure"
            if al_truthy(xav_a64_env_x9_ok_p(bad))
            else "that is not a guarded closure (or is a static closure record)"
        )))
    else:
        return xav_a64_push_edges(edges, in_map, wl, fn_name)

# Run worklist fixpoint dataflow verification over all reachable AArch64 basic blocks.
# local
def xav_a64_wl_loop(wl: list[Any], in_map: dict[int, list[Any]], bmap: list[Any], imap: list[Any], l2b: XaiStrIntMap, llbls: XaiStrSet, jtbl_m: dict[str, list[Any]], fn_entries: XaiStrSet, strict_p: bool, fn_name: str, steps: int, max_steps: int, t2_in_b: int, ctx: list[Any]) -> tuple[bool, str]:
    if (wl is None):
        return (True, "OK")
    elif (steps > max_steps):
        return (None, (fn_name + ": AArch64 CFG dataflow exceeded step budget"))
    else:
        b = head(wl)
        nb = al_len(bmap)
        rng = al_at(bmap, b)
        s = head(rng)
        e = tail(rng)
        st0 = in_map.get(b)
        tail_n = xav_a64_catch_unwind_len(imap, s, e)
        is_catch_tail = al_bool((tail_n > 0))
        last_op = head(al_at(imap, al_wrap((e - 1))))
        body_end = (al_wrap((e - tail_n)) if al_truthy(is_catch_tail) else (al_wrap((e - 1)) if al_truthy(xav_a64_term_op_p(last_op)) else e))
        okb, st1, eb, xedges, dead = xav_a64_step_blk_body(imap, s, s, body_end, st0, fn_entries, llbls, l2b, strict_p, fn_name, None, t2_in_b, ctx)
        if (not al_truthy(okb)):
            return (None, eb)
        elif al_truthy(dead):
            okp, nim, nwl, ep = xav_a64_push_edges_env(xedges, in_map, tail(wl), fn_name, fn_entries, al_wrap((e - 1)))
            if (not al_truthy(okp)):
                return (None, ep)
            else:
                return xav_a64_wl_loop(nwl, nim, bmap, imap, l2b, llbls, jtbl_m, fn_entries, strict_p, fn_name, al_wrap((steps + 1)), max_steps, t2_in_b, ctx)
        elif al_truthy(is_catch_tail):
            ce = xav_a64_catch_tail_err(st1, imap, s, body_end)
            if (not al_equal(ce, "")):
                return (None, (fn_name + "@" + str(al_wrap((e - tail_n))) + ": " + ce))
            else:
                okp, nim, nwl, ep = xav_a64_push_edges_env(xedges, in_map, tail(wl), fn_name, fn_entries, al_wrap((e - 1)))
                if (not al_truthy(okp)):
                    return (None, ep)
                else:
                    return xav_a64_wl_loop(nwl, nim, bmap, imap, l2b, llbls, jtbl_m, fn_entries, strict_p, fn_name, al_wrap((steps + 1)), max_steps, t2_in_b, ctx)
        else:
            okt, edges, et = xav_a64_step_term(imap, b, nb, s, e, st1, l2b, jtbl_m, fn_entries, strict_p, fn_name, ctx)
            okw, wedges, ew = (
    xav_a64_term_throw_edges(al_at(imap, al_wrap((e - 1))), st1, fn_name, al_wrap((e - 1)))
    if al_truthy(okt)
    else (True, None, "")
)
            if (not al_truthy(okt)):
                return (None, et)
            elif (not al_truthy(okw)):
                return (None, ew)
            else:
                okp, nim, nwl, ep = xav_a64_push_edges_env(append(wedges, append(xedges, edges)), in_map, tail(wl), fn_name, fn_entries, al_wrap((e - 1)))
                if (not al_truthy(okp)):
                    return (None, ep)
                else:
                    return xav_a64_wl_loop(nwl, nim, bmap, imap, l2b, llbls, jtbl_m, fn_entries, strict_p, fn_name, al_wrap((steps + 1)), max_steps, t2_in_b, ctx)

# Build a map `xjtbl-lbl -> ordered slot target list` from a function's 6th-element jump-table manifest.
# local
def xav_a64_build_jtbl_map(jtbls, acc: dict[str, list[Any]]) -> dict[str, list[Any]]:
    if (not pairp(jtbls)):
        return acc
    else:
        jt = head(jtbls)
        if (pairp(jt) and stringp(head(jt))):
            return xav_a64_build_jtbl_map(tail(jtbls), map_put(acc, head(jt), tail(jt)))
        else:
            return xav_a64_build_jtbl_map(tail(jtbls), acc)

# Collect all declared function entry labels from an AArch64 MIR function list.
# local
def xav_a64_collect_entries(fents, m: XaiStrSet) -> XaiStrSet:
    if (not pairp(fents)):
        return m
    else:
        fe = head(fents)
        if (pairp(fe) and stringp(head(fe))):
            return xav_a64_collect_entries(tail(fents), map_put(m, head(fe), True))
        else:
            return xav_a64_collect_entries(tail(fents), m)

# Check for malformed, forbidden-namespace (xav-a64-fn-lbl-ok-p), or duplicate function entry labels in an AArch64 MIR dump.
# local
def xav_a64_dup_entry_err(fents, seen: XaiStrSet, s_mode_p: bool) -> str | None:
    if (not pairp(fents)):
        return None
    else:
        fe = head(fents)
        if (not (pairp(fe) and stringp(head(fe)))):
            return "malformed AArch64 MIR function entry"
        elif (not al_truthy(xav_a64_fn_lbl_ok_p(head(fe), s_mode_p))):
            return ("forbidden AArch64 MIR function label outside the user code namespaces: " + head(fe))
        elif (head(fe) in seen):
            return ("duplicate AArch64 MIR function label: " + head(fe))
        else:
            return xav_a64_dup_entry_err(tail(fents), map_put(seen, head(fe), True), s_mode_p)

# xav-a64-verify-fn with the function's liveness CFG `cfg` (xav-a64-x9-cfg, nil when absent): a CFG that exists already
# passed the operand pre-check over the same instruction vector, so its vector, blocks and label maps are reused.
# A verified body is then handed to the W13 cold-safepoint and Tier-2 shards with the dump's AIR-L module `lmod`.
# local
def xav_a64_verify_fn_cfg(fent: list[Any], fn_entries: XaiStrSet, strict_p: bool, cfg, lmod, ctx: list[Any]) -> tuple[bool, str, int]:
    flen = xav_list_len(fent)
    if (not ((al_num_eq(flen, 5) or
            al_num_eq(flen, 6) or
            (al_num_eq(flen, 7) and al_truthy(xav_mir_ev_elem_p(nth(6, fent))))) and
        stringp(nth(0, fent)) and
        al_truthy(fixnump(nth(1, fent))) and
        al_truthy(fixnump(nth(2, fent))) and
        pairp(nth(4, fent)))):
        return (None, "malformed AArch64 MIR function entry shape", 0)
    else:
        fn_name = nth(0, fent)
        insts = nth(4, fent)
        jtbls = (nth(5, fent) if (flen >= 6) else None)
        n = xav_list_len(insts)
        if (n <= 0):
            return (None, (fn_name + ": empty or dotted AArch64 instruction list"), 0)
        else:
            imap = (nth(0, cfg) if pairp(cfg) else vec(*insts))
            i0 = al_at(imap, 0)
            has_align = (pairp(i0) and (al_eq(head(i0), sym("align32")) and al_bool((n > 1))))
            entry_ins = (al_at(imap, 1) if al_truthy(has_align) else i0)
            if (not (pairp(entry_ins) and
                al_eq(head(entry_ins), sym("lbl")) and
                al_equal(nth(1, entry_ins), fn_name))):
                return (None, (fn_name + ": AArch64 function must start with (lbl \"" + fn_name + "\")"), 0)
            else:
                allow_priv = (al_bool((al_len(ctx) > 11)) and al_bool((not (al_at(ctx, 11) is None))))
                pe = (
                    ""
                    if (pairp(cfg) and (not al_truthy(allow_priv)))
                    else xav_a64_precheck_loop_opts(imap, 0, n, None, fn_name, strict_p, allow_priv)
                )
                if (not al_equal(pe, "")):
                    return (None, pe, 0)
                else:
                    ix = (None if pairp(cfg) else xav_a64_index_loop(insts, 0, 0, 0, None, None, {}, {}))
                    bmap = (nth(1, cfg) if pairp(cfg) else vec(*(nth(0, ix))))
                    l2b = (nth(3, cfg) if pairp(cfg) else nth(1, ix))
                    llbls = (nth(7, cfg) if pairp(cfg) else nth(2, ix))
                    nb = al_len(bmap)
                    jtbl_m = xav_a64_build_jtbl_map(jtbls, {})
                    env_p = xav_a64_env_fn_p(fn_name, fn_entries)
                    t2_pm = al_at(ctx, 5)
                    ecd = ((523520 if al_truthy(env_p) else 524032) | ((255 & (t2_pm.get(fn_name) ^ 255)) if ((not (t2_pm is None)) and (fn_name in t2_pm)) else 0))
                    est0 = (
                        xav_a64_st_set_bit(xav_a64_st_set_bit(xav_a64_entry_st(), 11, xav_bit(9)), 30, 288230376151711744)
                        if al_truthy(env_p)
                        else xav_a64_entry_st()
                    )
                    in_map = map_put({}, 0, xav_a64_st_set_bit(est0, 33, ecd))
                    mv_en = (
                        al_bool((fn_name in al_at(al_at(ctx, 4), 2)))
                        if pairp(cfg)
                        else xav_a64_fn_reads_mv_p(imap, 0, n)
                    )
                    mv_wr = (al_bool((fn_name in al_at(al_at(ctx, 4), 0))) if pairp(cfg) else True)
                    ok, msg = xav_a64_wl_loop([0], in_map, bmap, imap, l2b, llbls, jtbl_m, fn_entries, strict_p, fn_name, 0, al_wrap((256 + al_wrap((nb * 32)))), xav_t2_fn_in_bytes(fent, lmod), [
    al_at(ctx, 0),
    al_at(ctx, 1),
    al_at(ctx, 2),
    imap,
    al_at(ctx, 4),
    t2_pm,
    al_map_get_or(al_at(ctx, 1), fn_name, 1),
    mv_en,
    mv_wr,
    al_at(ctx, 9),
    al_bool((fn_name in al_at(ctx, 10))),
    allow_priv
])
                    ok1, msg1 = (xav_a64_csp_check(fent, imap, cfg, lmod) if al_truthy(ok) else (ok, msg))
                    return (ok1, msg1, n)

# Verify all AArch64 MIR functions in a dump sequentially, totaling verified instruction count; a root entrypoint
# that reads x9 on entry (`roots` value t, xav-a64-env-roots) or a function materializing a refused static closure
# record (`roots` value its diagnostic) is rejected once its body verifies. `cfgm` maps each function to its liveness
# CFG (xav-a64-env-cfgs) and `ctx` holds `(vec arg-masks raw-mv-map)`.
# local
def xav_a64_verify_fns_loop(fents, fn_entries: XaiStrSet, strict_p: bool, roots: dict[Any, Any], cfgm: dict[Any, Any], ctx: list[Any], nf: int, ni: int, lmod) -> tuple[bool, str, int, int]:
    if (fents is None):
        return (True, "OK", nf, ni)
    else:
        ok, msg, cnt = xav_a64_verify_fn_cfg(head(fents), fn_entries, strict_p, (
    al_map_get_or(cfgm, nth(0, head(fents)), None)
    if (pairp(head(fents)) and stringp(nth(0, head(fents))))
    else None
), lmod, ctx)
        if (not al_truthy(ok)):
            return (None, msg, nf, ni)
        elif ((al_len(roots) > 0) and stringp(al_map_get_or(roots, nth(0, head(fents)), None))):
            return (None, (nth(0, head(fents)) + roots.get(nth(0, head(fents)))), nf, ni)
        elif ((al_len(roots) > 0) and (nth(0, head(fents)) in roots)):
            fn = nth(0, head(fents))
            rv = roots.get(fn)
            return (None, ((fn + ": externally callable entry reads x9 as its closure environment on entry;" + " another unit can enter it without a verified environment") if al_truthy(xav_env_ext_entry_p(fn)) else ((fn + ": top-level function reads x9 as its closure environment on entry;" + " the host enters it through its static closure record") if al_eq(rv, sym("wp-top")) else (fn + ": root entrypoint reads x9 as its closure environment on entry, but no" + " verified caller in this dump passes it one (no function that does not read x9 itself reaches it" + " through direct transfers or entry addresses)"))), nf, ni)
        else:
            return xav_a64_verify_fns_loop(tail(fents), fn_entries, strict_p, roots, cfgm, ctx, al_wrap((nf + 1)), al_wrap((ni + cnt)), lmod)

# Verify a `(xa-air-a64-mir-dump[-v2] <mode> <air-h> <air-l> <mir-fns>)` form (`-v2` entries carry their evidence).
def xav_a64_verify_form_rt(form, rt_tbls: list[Any]) -> tuple[bool, str, int, int, int]:
    if (not (pairp(xav_mir_dump_root_of(form, "a64")) and
        al_truthy(xav_mir_dump_len_ok_p(xav_mir_dump_root_of(form, "a64"), form)) and
        stringp(nth(1, form)))):
        return (None, "malformed xa-air-a64-mir-dump root form", 0, 0, 0)
    elif ((nth(2, form) is None) and (nth(3, form) is None) and (nth(4, form) is None)):
        return (None, "empty xa-air-a64-mir-dump (no AIR or AArch64 MIR input)", 0, 0, 0)
    elif (al_equal(nth(1, xav_mir_dump_root_of(form, "a64")), 1) and
        (not al_truthy(xav_a64_csp_legacy_p(rt_tbls)))):
        return (None, "-v1 xa-air-a64-mir-dump root requires --legacy-dump (use the versioned -v2 dump)", 0, 0, 0)
    elif (not (xav_mir_dump_form_ev_err(form, "a64") is None)):
        return (None, ("[" + nth(1, form) + " A64-MIR] " + str(xav_mir_dump_form_ev_err(form, "a64"))), 0, 0, 0)
    else:
        mode = nth(1, form)
        hmod = nth(2, form)
        lmod = nth(3, form)
        mir_fns = nth(4, form)
        strict_p = xav_rt_strict_unpriv_p(rt_tbls)
        allow_priv = xav_rt_allow_priv_isa_p(rt_tbls)
        ok_h, msg_h, nf_h = (
    (True, "OK", 0)
    if (hmod is None)
    else xav_air_verify_mod_opts(hmod, al_bool((mir_fns is None)))
)
        if (ok_h is None):
            return (None, ("[" + mode + " AIR-H] " + msg_h), 0, 0, 0)
        else:
            ok_l, msg_l, nf_l = (
    (True, "OK", 0)
    if (lmod is None)
    else xav_air_verify_mod_opts(lmod, al_bool((mir_fns is None)))
)
            if (ok_l is None):
                return (None, ("[" + mode + " AIR-L] " + msg_l), nf_h, 0, 0)
            elif ((not (mir_fns is None)) and (xav_list_len(mir_fns) < 0)):
                return (None, ("[" + mode + " A64-MIR] malformed mir-fns list"), al_wrap((nf_h + nf_l)), 0, 0)
            elif (mir_fns is None):
                return (True, "OK", al_wrap((nf_h + nf_l)), 0, 0)
            else:
                dup = al_or(
                    xav_a64_dup_entry_err(mir_fns, {}, al_equal(mode, "a64-alien-s")),
                    lambda: (
                        xav_a64_check_unpriv_d4a_fns(mir_fns)
                        if ((not al_truthy(strict_p)) and ((not (hmod is None)) or (not (lmod is None))))
                        else None
                    )
                )
                if (not (dup is None)):
                    return (None, ("[" + mode + " A64-MIR] " + dup), al_wrap((nf_h + nf_l)), 0, 0)
                else:
                    cfgs, env1, added = xav_a64_env_cfgs(
    mir_fns,
    xav_a64_collect_entries(mir_fns, {}),
    (al_bool((not al_truthy(allow_priv))) if al_truthy(strict_p) else None)
)
                    entries = (env1 if al_num_eq(al_len(added), 0) else xav_a64_env_fix_rounds(cfgs, env1, added, 63))
                    roots, am = xav_a64_alloc_roots_am(
    cfgs,
    entries,
    xav_a64_env_extents(cfgs, entries, {}),
    strict_p,
    xav_a64_env_roots(cfgs, entries, strict_p)
)
                    cfgm = xav_list_fold(
                        (lambda acc, c: (map_put(acc, head(c), tail(c)) if pairp(tail(c)) else acc)),
                        {},
                        cfgs
                    )
                    am1 = (
                        xav_a64_arg_masks(cfgs)
                        if ((am is None) and
                            al_truthy(xav_list_fold(
                                (lambda acc, c: (
                                    acc
                                    if al_truthy(acc)
                                    else (xav_a64_any_in_set_p(nth(6, tail(c)), cfgm) if pairp(tail(c)) else None)
                                )),
                                None,
                                cfgs
                            )))
                        else am
                    )
                    mv_sets = xav_a64_build_mv_sets(cfgs, cfgm)
                    v2_p = al_equal(nth(1, xav_mir_dump_root_of(form, "a64")), 2)
                    rmv_m, t2_pm = xav_t2_a64_air_maps(mir_fns, lmod)
                    sa_info = xav_a64_build_sa_ret(cfgs, cfgm, mv_sets, rmv_m, mir_fns, lmod)
                    ctx = [
                        am1,
                        rmv_m,
                        cfgm,
                        None,
                        mv_sets,
                        t2_pm,
                        1,
                        None,
                        None,
                        sa_info,
                        xav_t2_raw_mv_set(mir_fns, lmod),
                        allow_priv
                    ]
                    ok_m, msg_m, mf, mi = xav_a64_verify_fns_loop(mir_fns, entries, strict_p, roots, cfgm, ctx, 0, 0, xav_a64_csp_prep_form(form, lmod, mir_fns, rt_tbls))
                    if (not al_truthy(ok_m)):
                        return (None, xav_a64_mir_fail_msg(mir_fns, lmod, v2_p, mode, msg_m), al_wrap((nf_h + nf_l)), mf, mi)
                    else:
                        ok_t2, msg_t2 = xav_a64_tier2_verify_mod(mir_fns, lmod, v2_p)
                        if (not al_truthy(ok_t2)):
                            return (None, ("[" + mode + " A64-MIR-T2] " + msg_t2), al_wrap((nf_h + nf_l)), mf, mi)
                        else:
                            ok_gc, msg_gc = xav_a64_gc_r14_verify_mod(mir_fns, lmod, cfgm, xav_rt_strict_noalloc_set())
                            if (not al_truthy(ok_gc)):
                                return (None, ("[" + mode + " A64-MIR-GC] " + msg_gc), al_wrap((nf_h + nf_l)), mf, mi)
                            else:
                                return (True, "OK", al_wrap((nf_h + nf_l)), mf, mi)

# Verify a parsed dump file containing either an AArch64 MIR dump or a standard AIR/x86-64 MIR dump.
# !caps: (!fs-ro !try)
def xav_a64_verify_air_file_rt(air_path: str, rt_tbls: list[Any]) -> tuple[bool, str, int, int, int]:
    if (not al_truthy(xav_file_exists_p(air_path))):
        return (None, ("AIR file not found: " + air_path), 0, 0, 0)
    else:
        rf = xa_try((lambda : read_file(air_path)))
        if (not (vecp(rf) and al_eq(al_at(rf, 0), sym("ok")))):
            return (None, ("AIR read error in " + air_path + ": " + str(al_at(rf, 1))), 0, 0, 0)
        else:
            pr = try_parse_lisp(al_at(rf, 1))
            if (not (vecp(pr) and al_eq(al_at(pr, 0), sym("ok")))):
                return (None, ("AIR parse error in " + air_path + ": " + str(al_at(pr, 1))), 0, 0, 0)
            else:
                forms = al_at(pr, 1)
                if (forms is None):
                    return (None, ("empty AIR file: " + air_path), 0, 0, 0)
                elif (not (tail(forms) is None)):
                    return (None, ("unexpected top-level forms after the AIR dump in " + air_path), 0, 0, 0)
                elif pairp(xav_mir_dump_root_of(head(forms), "a64")):
                    return xav_a64_verify_form_rt(head(forms), rt_tbls)
                else:
                    return xav_verify_air_forms_rt(forms, rt_tbls, air_path)

# Dump and verify a `.aln` source file through AArch64 MIR at `-O1` or `-O2`.
# !caps: (!fs-ro !exec !try)
def xav_a64_verify_lisp_rt(comp: str, lisp_path: str, td: str, tag: str, o2: bool, rt_tbls: list[Any]) -> tuple[bool, str, int, int, int]:
    ap = xav_path_join(td, (tag + ".a64dump"))
    fn_name = ("xa-dump-air-a64-mir-o2-to" if al_truthy(o2) else "xa-dump-air-a64-mir-to")
    ok_d, msg_d = xav_run_cmd(
    [comp, "--call", fn_name, "--aln-file-arg", lisp_path, "--arg", ap],
    ("dump-a64 " + tag)
)
    if (ok_d is None):
        return (None, msg_d, 0, 0, 0)
    else:
        return xav_a64_verify_air_file_rt(ap, rt_tbls)

# Dump and verify a Typed Alien-S `.aln` module file through AArch64 MIR.
# !caps: (!fs-ro !exec !try)
def xav_a64_verify_s_lisp_rt(comp: str, s_path: str, td: str, tag: str, rt_tbls: list[Any]) -> tuple[bool, str, int, int, int]:
    ap = xav_path_join(td, (tag + ".a64sdump"))
    ok_d, msg_d = xav_run_cmd(
    [comp, "--call", "xa-dump-air-a64-s-mir-to", "--aln-file-arg", s_path, "--arg", ap],
    ("dump-a64-s " + tag)
)
    if (ok_d is None):
        return (None, msg_d, 0, 0, 0)
    else:
        return xav_a64_verify_air_file_rt(ap, rt_tbls)

# CLI `--arch aarch64 --file <aln>` mode: verify AArch64 MIR at both `-O1` and `-O2`.
# !caps: (!io !fs-ro !exec !try)
def xav_a64_run_file_mode(cfg: XaiCfgMap, td: str, t0) -> int:
    comp = cfg.get("compiler")
    lp = cfg.get("file")
    lbl = xav_file_label(cfg)
    if (not al_truthy(xav_file_exists_p(lp))):
        return xav_finish(td, t0, None, ("source file not found: " + lp))
    else:
        rt_tbls = xav_make_rt_tables_opts(cfg.get("strict-unpriv"))
        ok1, m1, af1, mf1, mi1 = xav_a64_verify_lisp_rt(comp, lp, td, "file_a64_o1", None, rt_tbls)
        if (ok1 is None):
            return xav_finish(td, t0, None, (lbl + " (AArch64 -O1): " + m1))
        else:
            ok2, m2, af2, mf2, mi2 = xav_a64_verify_lisp_rt(comp, lp, td, "file_a64_o2", True, rt_tbls)
            if (ok2 is None):
                return xav_finish(td, t0, None, (lbl + " (AArch64 -O2): " + m2))
            else:
                return xav_finish(
                    td,
                    t0,
                    True,
                    ("file=" + lbl + " a64-o1(air_fns=" + str(af1) + ",mir_fns=" + str(mf1) + ",mir_insts=" + str(mi1) + ")" + " a64-o2(air_fns=" + str(af2) + ",mir_fns=" + str(mf2) + ",mir_insts=" + str(mi2) + ")")
                )

