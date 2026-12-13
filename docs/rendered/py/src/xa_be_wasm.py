# [Alien pure view (python) | 258 fns, 0 structs | 5 effectful]
from __future__ import annotations
from typing import Annotated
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Thread-context base address (TC slots of docs/AIR.md Appendix B, 128 KiB).
def xa_be_wasm_tc_base():
    return 4096

# Lowest address of the shadow root stack (1 MiB, 192 KiB under --wasm-compact; grows down from xa-be-wasm-shadow-hi).
def xa_be_wasm_shadow_lo():
    return 135168

# One-past-highest shadow stack address (initial $ssp): --wasm-stack-size <KiB> when set, else 192 KiB compact / 1 MiB default.
def xa_be_wasm_shadow_hi(mc):
    sk = xa_be_wasm_o(mc, "stack-kib")
    if al_truthy(mc.get("mcu-nogc")):
        return 36864
    elif numberp(sk):
        return al_wrap((xa_be_wasm_shadow_lo() + al_wrap((sk * 1024))))
    elif al_truthy(xa_be_wasm_o(mc, "compact")):
        return 331776
    else:
        return 1183744

# Output capture buffer used by wasm32-unknown-unknown writes, right above the shadow stack.
def xa_be_wasm_outbuf(mc):
    return xa_be_wasm_shadow_hi(mc)

# Output capture buffer capacity in bytes (1 MiB, 4 KiB under --wasm-compact).
def xa_be_wasm_outbuf_cap(mc):
    if al_truthy(xa_be_wasm_o(mc, "compact")):
        return 4096
    else:
        return 1048576

# NUL-terminated last-error buffer returned by `alien_last_error` (4 KiB, right after the output buffer).
def xa_be_wasm_lasterr(mc):
    return (xa_be_wasm_outbuf(mc) + xa_be_wasm_outbuf_cap(mc))

# Scratch cells for capture length, exit code, WASI ciovec, errno scratch and the clock result.
def xa_be_wasm_scratch(mc):
    return (xa_be_wasm_lasterr(mc) + 4096)

# Base address of the static data image (runtime + user data).
def xa_be_wasm_data_base(mc):
    return (xa_be_wasm_scratch(mc) + 4096)

# Initial extent of the non-moving host FFI exchange arena after static data (4 MiB, 64 KiB under --wasm-compact).
def xa_be_wasm_ffi_size(mc):
    if al_truthy(mc.get("mcu-nogc")):
        return 0
    elif al_truthy(xa_be_wasm_o(mc, "compact")):
        return 65536
    else:
        return 4194304

# Default maximum linear memory pages (256 MiB; override via --wasm-max-pages up to 65536 = 4 GiB).
def xa_be_wasm_max_pages():
    return 4096

# Global index of the heap pointer ($hp).
def xa_be_wasm_g_hp():
    return 0

# Global index of the heap limit ($hl).
def xa_be_wasm_g_hl():
    return 1

# Global index of the current shadow frame pointer ($fp, 0 = none).
def xa_be_wasm_g_fp():
    return 2

# Global index of the shadow stack pointer ($ssp, lowest used byte).
def xa_be_wasm_g_ssp():
    return 3

# Global index of the current closure ($clo, read by l.clo.self).
def xa_be_wasm_g_clo():
    return 4

# Global index of the dynamic result count ($mvn, i32).
def xa_be_wasm_g_mvn():
    return 5

# Global index of extra result register k (1..7).
def xa_be_wasm_g_mv(k):
    return al_wrap((5 + k))

# Global index of the memory limit minus the 4 KiB guard ($memlim4k, i64).
def xa_be_wasm_g_memlim():
    return 13

# Global index of the runtime-initialized flag ($inited, i32).
def xa_be_wasm_g_inited():
    return 14

# Global index of the FFI arena bump pointer ($ffibrk, i64).
def xa_be_wasm_g_ffibrk():
    return 15

# Global index of the FFI arena end ($ffiend, i64).
def xa_be_wasm_g_ffiend():
    return 16

# Global index of the allocation stress flag (i32, off by default).
def xa_be_wasm_g_gc_stress():
    return 17

# Global index of the number of collections requested by the stress flag.
def xa_be_wasm_g_gc_stress_count():
    return 18

# Global index of the in-wasm flag ($act, i32): set while an export-c wrapper or the entry point runs wasm code and
# cleared around host import calls, so a host entry that still finds it set knows an uncatchable trap killed the
# previous activation.
def xa_be_wasm_g_act():
    return 19

# Global index of the innermost suspended host import record ($imp_rec, i64 shadow-stack address, 0 = none).
def xa_be_wasm_g_imp_rec():
    return 20

# Per-width limit globals ($memlim4k - nb for nb = 1, 2, 4, 8, 16) of the inline bounds check, or nil for other widths.
def xa_be_wasm_g_lim(nb):
    if al_num_eq(nb, 1):
        return 21
    elif al_num_eq(nb, 2):
        return 22
    elif al_num_eq(nb, 4):
        return 23
    elif al_num_eq(nb, 8):
        return 24
    elif al_num_eq(nb, 16):
        return 25
    else:
        return None

# Global index of the cached current shadow-frame root-slot base ($tsb, i32 linear address, mirrors $fp - 8*(N+1)).
def xa_be_wasm_g_tsb():
    return 26

# Lowest shadow-stack address ordinary functions may allocate down to; the 64 KiB red zone below it is reserved for
# noguard runtime routines (the fatal-error path) so reporting an overflow never needs more stack.
def xa_be_wasm_shadow_soft():
    return al_wrap((xa_be_wasm_shadow_lo() + 65536))

# Absolute address of the with-arena depth TC slot (TC[65496]).
def xa_be_wasm_tc_arena_depth():
    return al_wrap((xa_be_wasm_tc_base() + 65496))

# Absolute address of the FFI cleanup list head TC slot (TC[70064], ffi-cleanup-top).
def xa_be_wasm_tc_ffi_top():
    return al_wrap((xa_be_wasm_tc_base() + 70064))

# Absolute address of the c-str scratch arena top offset (TC[70080]).
def xa_be_wasm_tc_cstr_top():
    return al_wrap((xa_be_wasm_tc_base() + 70080))

# Absolute address of the saved with-arena snapshot stack head (TC[70088], wasm32 fresh-arena tasks).
def xa_be_wasm_tc_arena_save():
    return al_wrap((xa_be_wasm_tc_base() + 70088))

# Bytes of a host import record on the shadow stack: {prev record, $fp, arena depth, FFI cleanup head, c-str scratch
# top, $act} at offsets 0..40.
def xa_be_wasm_host_rec_size():
    return 48

# Static message reported by rt_wasm_oob_trap (formatted like rt_fatal_str output).
def xa_be_wasm_msg_oob():
    return "LispError: Memory access out of bounds\n"

# Static message reported by rt_wasm_stack_trap when the shadow stack floor is reached.
def xa_be_wasm_msg_stk():
    return "LispError: Stack overflow\n"

# Type index of the uniform closure signature (env i64, argv i32, argc i32) -> i64.
def xa_be_wasm_clo_type():
    return 0

# Type index of the empty () -> () signature (exception tags).
def xa_be_wasm_void_type():
    return 1

# Exception tag index used to unwind the wasm stack on process exit (unknown-unknown and lib modes).
def xa_be_wasm_exit_tag():
    return 0

# Exception tag index used by catch-return / xa-try non-local exits.
def xa_be_wasm_nlx_tag():
    return 1

# Round up to a multiple of a power-of-two alignment.
def xa_be_wasm_align(n, a):
    return (al_div((n + (a - 1)), a) * a)

# Thread-last friendly map update (`(->> m (xa-be-wasm-mput k v))` == `(put m k v)`).
def xa_be_wasm_mput(k, v, m):
    return map_put(m, k, v)

# Fetch a string-keyed entry from a persistent map context, or nil.
def xa_be_wasm_mg(m, k):
    return m.get(k)

# Prepend every element of a forward list onto a reversed accumulator.
def xa_be_wasm_revcat(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_be_wasm_revcat(tail(xs), cons(head(xs), acc))

# Expand a list of string keys into (equal v ...) tests for xa-be-wasm-str-case.
# local
def xa_be_wasm_str_eqs(v, ks, acc):
    if (ks is None):
        return reverse(acc)
    else:
        return xa_be_wasm_str_eqs(v, tail(ks), cons([sym("equal"), v, head(ks)], acc))

# Lower xa-be-wasm-str-case clauses into cond clauses (supports string, list of strings, or else/t).
# local
def xa_be_wasm_str_clauses(v, cls, acc):
    if (cls is None):
        return reverse(acc)
    else:
        cl = head(cls)
        pat = head(cl)
        body = tail(cl)
        if (symbolp(pat) and (al_eq(pat, True) or al_equal(string_downcase(str(pat)), "else"))):
            return xa_be_wasm_str_clauses(v, tail(cls), cons(cons(True, body), acc))
        elif stringp(pat):
            return xa_be_wasm_str_clauses(v, tail(cls), cons(cons([sym("equal"), v, pat], body), acc))
        elif (pairp(pat) and (tail(pat) is None) and stringp(head(pat))):
            return xa_be_wasm_str_clauses(v, tail(cls), cons(cons([sym("equal"), v, head(pat)], body), acc))
        elif pairp(pat):
            return xa_be_wasm_str_clauses(v, tail(cls), cons(cons(cons(sym("or"), xa_be_wasm_str_eqs(v, pat, None)), body), acc))
        else:
            raise RuntimeError("xa-be-wasm-str-case: invalid key pattern")

# Stage-0 string dispatch macro expanding to cond over equal tests with single scrutinee evaluation.
# macro
def xa_be_wasm_str_case(v, *clauses):
    if (symbolp(v) and (not (v is None)) and (not al_eq(v, True))):
        return cons(sym("cond"), xa_be_wasm_str_clauses(v, clauses, None))
    else:
        sv = sym("v#")
        return [sym("let"), [[sv, v]], cons(sym("cond"), xa_be_wasm_str_clauses(sv, clauses, None))]

# Lower one xa-be-wasm-asm step into a forward list of ->> pipeline forms; unknown forms pass through unchanged.
# local
def xa_be_wasm_asm_step(form):
    if (symbolp(form) and (not (form is None)) and (not al_eq(form, True))):
        return [form]
    elif (pairp(form) and symbolp(head(form))):
        h = string_downcase(str(head(form)))
        a = tail(form)
        return xa_be_wasm_str_case(h, "lget"([cons(sym("xa-obj-wasm-local-get"), a)]), "lset"([cons(sym("xa-obj-wasm-local-set"), a)]), "ltee"([cons(sym("xa-obj-wasm-local-tee"), a)]), "gget"([cons(sym("xa-obj-wasm-global-get"), a)]), "gset"([cons(sym("xa-obj-wasm-global-set"), a)]), "i32"([cons(sym("xa-obj-wasm-i32-const"), a)]), "i64"([cons(sym("xa-obj-wasm-i64-const"), a)]), "f64b"([cons(sym("xa-obj-wasm-f64-const-bits"), a)]), "op"([cons(sym("xa-obj-wasm-op"), a)]), "mem"([cons(sym("xa-obj-wasm-mem"), a)]), "call"([cons(sym("xa-obj-wasm-call"), a)]), "call-fn"([[sym("xa-obj-wasm-call"), [sym("xa-be-wasm-fidx"), head(a), head(tail(a))]]]), "rcall"([cons(sym("xa-be-wasm-rcall"), a)]), "icall"([cons(sym("xa-obj-wasm-call-indirect"), a)]), "ricall"([cons(sym("xa-be-wasm-ricall"), a)]), "if"([cons(sym("xa-obj-wasm-if"), a)]), "else"([[sym("xa-obj-wasm-else")]]), "end"([[sym("xa-obj-wasm-end")]]), "br"([cons(sym("xa-obj-wasm-br"), a)]), "drop"([[sym("xa-obj-wasm-drop")]]), "ret"([[sym("xa-obj-wasm-return")]]), "unreach"([[sym("xa-obj-wasm-unreachable")]]), "select"([[sym("xa-obj-wasm-select")]]), "try"([cons(sym("xa-obj-wasm-try"), a)]), "catch"([cons(sym("xa-obj-wasm-catch"), a)]), "catch-all"([[sym("xa-obj-wasm-catch-all")]]), "rethrow"([cons(sym("xa-obj-wasm-rethrow"), a)]), "throw"([cons(sym("xa-obj-wasm-throw"), a)]), "mcopy"([[sym("xa-obj-wasm-memory-copy")]]), "mfill"([[sym("xa-obj-wasm-memory-fill")]]), "msize"([[sym("xa-obj-wasm-memory-size")]]), "mgrow"([[sym("xa-obj-wasm-memory-grow")]]), "trap-if"(
            [
                [sym("xa-obj-wasm-if"), 64],
                [sym("xa-obj-wasm-call"), [sym("xa-be-wasm-fidx"), head(a), head(tail(a))]],
                [sym("xa-obj-wasm-unreachable")],
                [sym("xa-obj-wasm-end")]
            ]
        ), else_([form]))
    else:
        raise RuntimeError("xa-be-wasm-asm: invalid instruction form")

# Tail-recursively lower all xa-be-wasm-asm forms into a forward list of ->> steps.
# local
def xa_be_wasm_asm_steps(ops, acc):
    if (ops is None):
        return reverse(acc)
    else:
        return xa_be_wasm_asm_steps(tail(ops), xa_be_wasm_revcat(xa_be_wasm_asm_step(head(ops)), acc))

# Stage-0 macro threading concise Wasm instructions and helpers onto a reversed byte accumulator via ->>.
# macro
def xa_be_wasm_asm(acc, *ops):
    return cons(sym("->>"), cons(acc, xa_be_wasm_asm_steps(ops, None)))

# Append a reversed-accumulator fragment (newest first) onto another reversed accumulator.
def xa_be_wasm_acc_append(frag_rev, acc):
    return xa_be_wasm_revcat(reverse(frag_rev), acc)

# Map an AIR type to its wasm valtype byte (126 i64 for val/int/ptr, 127 i32 for b1, 124 f64, 125 f32, 123 v128).
def xa_be_wasm_vt(ty):
    s = (ty if stringp(ty) else (str(ty) if symbolp(ty) else ("vec" if pairp(ty) else "val")))
    if al_equal(s, "f64"):
        return 124
    elif al_equal(s, "f32"):
        return 125
    elif al_equal(s, "b1"):
        return 127
    elif al_equal(s, "vec"):
        return 123
    else:
        return 126

# Normalize an AIR type to a plain string name ("vec" for SIMD vector types).
def xa_be_wasm_tyname(ty):
    if stringp(ty):
        return ty
    elif symbolp(ty):
        return str(ty)
    elif pairp(ty):
        return "vec"
    else:
        return "val"

# Map an AIR result-type list to the wasm result list (first result only; extras travel in $mv globals).
def xa_be_wasm_res_vts(rets):
    if (rets is None):
        return None
    else:
        return [xa_be_wasm_vt(head(rets))]

# Map an AIR parameter list ((name type facts) ...) to wasm valtypes.
def xa_be_wasm_param_vts(params, acc):
    if (params is None):
        return reverse(acc)
    else:
        return xa_be_wasm_param_vts(tail(params), cons(xa_be_wasm_vt(xa_air_v_param_type(head(params))), acc))

# Return a list of n copies of x.
def xa_be_wasm_repeat(x, n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_be_wasm_repeat(x, al_wrap((n - 1)), cons(x, acc))

# Push an address placeholder for data label `lbl` + `addend` as an `i64.const` (resolved after data layout).
def xa_be_wasm_addr64(lbl, addend, acc):
    return cons([sym("a64"), lbl, addend], acc)

# Push an address placeholder for data label `lbl` + `addend` as an `i32.const`.
def xa_be_wasm_addr32(lbl, addend, acc):
    return cons([sym("a32"), lbl, addend], acc)

# Expand a reversed body accumulator with address and thunk-slot placeholders into a forward byte list using
# `amap` and `thunks`; `(tbr)` trap branches pass through to the post-pass of xa-obj-wasm-pp-body.
def xa_be_wasm_resolve_body(rev, amap, thunks, out):
    if (rev is None):
        return out
    else:
        x = head(rev)
        if (pairp(x) and (al_eq(head(x), sym("a64")) or al_eq(head(x), sym("a32")))):
            lbl = nth(1, x)
            a = amap.get(lbl)
            _ = (raise_err(("xa-be-wasm: unresolved data label " + str(lbl))) if (a is None) else True)
            v = (a + nth(2, x))
            bs = (
                xa_obj_wasm_i64_const(v, None)
                if al_eq(head(x), sym("a64"))
                else xa_obj_wasm_i32_const(v, None)
            )
            return xa_be_wasm_resolve_body(tail(rev), amap, thunks, xa_be_wasm_revcat(bs, out))
        elif (pairp(x) and al_eq(head(x), sym("tslot"))):
            fnm = nth(1, x)
            sl = (None if (thunks is None) else thunks.get(fnm))
            _ = (raise_err(("xa-be-wasm: unresolved thunk slot " + str(fnm))) if (sl is None) else True)
            bs = xa_obj_wasm_i64_const(sl, None)
            return xa_be_wasm_resolve_body(tail(rev), amap, thunks, xa_be_wasm_revcat(bs, out))
        else:
            return xa_be_wasm_resolve_body(tail(rev), amap, thunks, cons(x, out))

# Return types of the hand-written wasm intrinsics called from Alien-S routines (added to the lowering sigs).
def xa_be_wasm_intrinsic_sigs(m):
    __th_1 = m
    __th_2 = xa_sb_put("rt_wasm_memory_size", ["i64"], __th_1)
    __th_3 = xa_sb_put("rt_wasm_memory_grow", ["i64"], __th_2)
    __th_4 = xa_sb_put("rt_wasm_host_write", ["i64"], __th_3)
    __th_5 = xa_sb_put("rt_wasm_host_read", ["i64"], __th_4)
    __th_6 = xa_sb_put("rt_wasm_host_exit", None, __th_5)
    __th_7 = xa_sb_put("rt_wasm_clock_ns", ["i64"], __th_6)
    __th_8 = xa_sb_put("rt_wasm_wall_ns", ["i64"], __th_7)
    return xa_sb_put("rt_wasm_stack_trap", None, __th_8)

# Wasm emulation of the Linux syscalls the portable runtime issues, plus fail-closed reporting helpers.
def xa_be_wasm_rt_sys_routines():
    return [
        [
            sym("routine"),
            "rt_wasm_sys_mmap",
            [
                [sym("addr"), sym("i64")],
                [sym("len"), sym("i64")],
                [sym("prot"), sym("i64")],
                [sym("flags"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("off"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("!="), sym("fd"), -1], [sym("ret"), -19]],
            [sym("if"), [sym("<="), sym("len"), 0], [sym("ret"), -22]],
            [sym("if"), [sym("u>"), sym("len"), 1073741824], [sym("ret"), -12]],
            [
                sym("let*"),
                [
                    [sym("sz"), sym("i64"), [sym("and"), [sym("+"), sym("len"), 4095], -4096]],
                    [sym("prev"), sym("i64"), [sym("sym-addr"), "rt_wasm_mm_free"]],
                    [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("prev")], 0]],
                    [sym("bc"), sym("i64"), [sym("sym-addr"), "rt_wasm_mm_brk"]],
                    [sym("top"), sym("i64"), [sym("shl"), [sym("call"), "rt_wasm_memory_size"], 16]],
                    [sym("zl"), sym("i64"), sym("sz")]
                ],
                [
                    sym("while"),
                    [
                        sym("and"),
                        [sym("!="), sym("cur"), 0],
                        [sym("u<"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8], sym("sz")]
                    ],
                    [sym("set!"), sym("prev"), sym("cur")],
                    [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("cur"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("brk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bc")], 0]],
                            [sym("need"), sym("i64"), [sym("+"), sym("brk"), sym("sz")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("u>"), sym("need"), sym("top")],
                                [
                                    sym("<"),
                                    [
                                        sym("call"),
                                        "rt_wasm_memory_grow",
                                        [sym("shr"), [sym("-"), [sym("+"), sym("need"), 65535], sym("top")], 16]
                                    ],
                                    0
                                ]
                            ],
                            [sym("ret"), -12]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bc")], 0, sym("need")],
                        [
                            sym("set!"),
                            sym("zl"),
                            [sym("select"), [sym("u<"), sym("need"), sym("top")], sym("sz"), [sym("-"), sym("top"), sym("brk")]]
                        ],
                        [sym("set!"), sym("cur"), sym("brk")]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("csz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]],
                            [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]
                        ],
                        [
                            sym("if"),
                            [sym("u>"), sym("csz"), sym("sz")],
                            [
                                sym("let"),
                                [[sym("rem"), sym("i64"), [sym("+"), sym("cur"), sym("sz")]]],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rem")], 0, sym("nxt")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rem")], 8, [sym("-"), sym("csz"), sym("sz")]],
                                [sym("set!"), sym("nxt"), sym("rem")]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 0, sym("nxt")]
                    ]
                ],
                [sym("memset"), [sym("i64->ptr"), sym("cur")], 0, sym("zl")],
                [sym("ret"), sym("cur")]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_sys_munmap",
            [[sym("addr"), sym("i64")], [sym("len"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("bc"), sym("i64"), [sym("sym-addr"), "rt_wasm_mm_brk"]],
                    [sym("end"), sym("i64"), [sym("+"), sym("addr"), [sym("and"), [sym("+"), sym("len"), 4095], -4096]]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<="), sym("len"), 0],
                        [sym("!="), [sym("and"), sym("addr"), 4095], 0],
                        [sym("<"), sym("addr"), [sym("sym-addr"), "rt_wasm_mmap_base"]],
                        [sym("u>"), sym("end"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bc")], 0]]
                    ],
                    [sym("ret"), -22]
                ],
                [
                    sym("tailcall"),
                    "rt_wasm_fl_put",
                    [sym("sym-addr"), "rt_wasm_mm_free"],
                    sym("addr"),
                    sym("end"),
                    sym("bc")
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_fl_put",
            [
                [sym("head"), sym("i64")],
                [sym("h"), sym("i64")],
                [sym("end"), sym("i64")],
                [sym("bc"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("pp"), sym("i64"), sym("head")],
                    [sym("p"), sym("i64"), sym("head")],
                    [sym("c"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("head")], 0]],
                    [sym("a"), sym("i64"), sym("h")]
                ],
                [
                    sym("while"),
                    [sym("u<"), [sym("-"), sym("c"), 1], [sym("-"), sym("h"), 1]],
                    [sym("set!"), sym("pp"), sym("p")],
                    [sym("set!"), sym("p"), sym("c")],
                    [sym("set!"), sym("c"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 0]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("pe"),
                            sym("i64"),
                            [
                                sym("select"),
                                [sym("=="), sym("p"), sym("head")],
                                0,
                                [sym("+"), sym("p"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 8]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("pe"), sym("h")],
                            [sym("u<"), [sym("-"), sym("c"), 1], [sym("-"), sym("end"), 1]]
                        ],
                        [sym("ret"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("c"), sym("end")],
                        [
                            sym("progn"),
                            [
                                sym("set!"),
                                sym("end"),
                                [sym("+"), sym("c"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 8]]
                            ],
                            [sym("set!"), sym("c"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 0]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("pe"), sym("h")],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("h")], 8, 0],
                            [sym("set!"), sym("a"), sym("p")],
                            [sym("set!"), sym("p"), sym("pp")]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("bc"), 0],
                            [sym("=="), sym("end"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bc")], 0]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bc")], 0, sym("a")],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 0, sym("c")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 8, [sym("-"), sym("end"), sym("a")]],
                            [sym("set!"), sym("c"), sym("a")]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0, sym("c")],
                    [sym("ret"), 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_sys_write",
            [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<"), sym("n"), 0], [sym("ret"), -22]],
            [sym("tailcall"), "rt_wasm_host_write", sym("fd"), sym("buf"), sym("n")]
        ],
        [
            sym("routine"),
            "rt_wasm_sys_read",
            [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<"), sym("n"), 0], [sym("ret"), -22]],
            [sym("tailcall"), "rt_wasm_host_read", sym("fd"), sym("buf"), sym("n")]
        ],
        [
            sym("routine"),
            "rt_wasm_sys_exit_group",
            [[sym("code"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_wasm_host_exit", sym("code")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_wasm_sys_exit",
            [[sym("code"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_wasm_host_exit", sym("code")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_wasm_sys_clock_gettime",
            [[sym("clk"), sym("i64")], [sym("ts"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("ns"), sym("i64"), [sym("call"), "rt_wasm_clock_ns", sym("clk")]]],
                [sym("if"), [sym("<"), sym("ns"), 0], [sym("ret"), sym("ns")]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, [sym("udiv"), sym("ns"), 1000000000]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, [sym("urem"), sym("ns"), 1000000000]],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_retguard",
            [[sym("v"), sym("val")], [sym("code"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]],
                    [
                        sym("kd"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), sym("tg"), 5],
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                            -1
                        ]
                    ]
                ],
                [sym("if"), [sym("=="), sym("code"), 0], [sym("ret"), sym("v")]],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 1],
                    [
                        sym("progn"),
                        [sym("if"), [sym("=="), sym("tg"), 0], [sym("ret"), sym("v")]],
                        [sym("call-void"), "rt_err_i64_val", sym("w")],
                        [sym("ret"), sym("v")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 2],
                    [sym("if"), [sym("=="), sym("kd"), 216], [sym("ret"), sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 3],
                    [sym("if"), [sym("=="), sym("tg"), 2], [sym("ret"), sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 4],
                    [sym("if"), [sym("=="), sym("tg"), 3], [sym("ret"), sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 5],
                    [sym("if"), [sym("=="), sym("tg"), 1], [sym("ret"), sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 6],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("w"), 7], [sym("=="), sym("tg"), 1]],
                        [sym("ret"), sym("v")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 7],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("kd"), 104], [sym("=="), sym("kd"), 120], [sym("=="), sym("kd"), 152]],
                        [sym("ret"), sym("v")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 8],
                    [sym("if"), [sym("=="), sym("kd"), 168], [sym("ret"), sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 9],
                    [sym("if"), [sym("=="), sym("tg"), 4], [sym("ret"), sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 10],
                    [sym("if"), [sym("=="), sym("kd"), 200], [sym("ret"), sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 11],
                    [sym("if"), [sym("=="), sym("kd"), 72], [sym("ret"), sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 12],
                    [sym("if"), [sym("=="), sym("kd"), 136], [sym("ret"), sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 13],
                    [sym("if"), [sym("=="), sym("kd"), 56], [sym("ret"), sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 14],
                    [sym("if"), [sym("=="), sym("kd"), 88], [sym("ret"), sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 15],
                    [sym("if"), [sym("=="), sym("kd"), 184], [sym("ret"), sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 16],
                    [sym("if"), [sym("=="), sym("kd"), 248], [sym("ret"), sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 17],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("tg"), 0], [sym("=="), sym("tg"), 6], [sym("=="), sym("kd"), 216]],
                        [sym("ret"), sym("v")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 18],
                    [sym("if"), [sym("=="), sym("tg"), 6], [sym("ret"), sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 19],
                    [sym("if"), [sym("=="), sym("kd"), 176], [sym("ret"), sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 20],
                    [sym("if"), [sym("=="), sym("kd"), 120], [sym("ret"), sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 21],
                    [sym("if"), [sym("=="), sym("kd"), 152], [sym("ret"), sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 22],
                    [sym("if"), [sym("=="), sym("kd"), 64], [sym("ret"), sym("v")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("code"), 23],
                    [sym("if"), [sym("=="), sym("kd"), 96], [sym("ret"), sym("v")]]
                ],
                [sym("call-void"), "rt_err_type"],
                [sym("ret"), sym("v")]
            ]
        ]
    ]

# Wasm replacements for portable runtime routines whose portable bodies need host libc or native stacks.
def xa_be_wasm_rt_override_routines():
    return [
        [
            sym("routine"),
            "rt_pal_stack_limit_raw",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("ret"), 266240]
        ],
        [
            sym("routine"),
            "rt_pal_stack_limit",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 266240]
        ],
        [
            sym("routine"),
            "rt_b_sys_time_ns",
            None,
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 1],
            [
                sym("let"),
                [[sym("ns"), sym("i64"), [sym("call"), "rt_wasm_clock_ns", 1]]],
                [
                    sym("if"),
                    [sym("<"), sym("ns"), 0],
                    [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("sar"), [sym("shl"), sym("ns"), 3], 3], sym("ns")],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("ns"), 3]]]
                ],
                [sym("tailcall"), "rt_u64_to_val", sym("ns")]
            ]
        ],
        [
            sym("routine"),
            "rt_b_sys_wall_seconds",
            None,
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 1],
            [
                sym("let"),
                [[sym("ns"), sym("i64"), [sym("call"), "rt_wasm_wall_ns"]]],
                [sym("if"), [sym("<"), sym("ns"), 0], [sym("ret"), [sym("fix-word"), -8]]],
                [
                    sym("let"),
                    [[sym("sec"), sym("i64"), [sym("sdiv"), sym("ns"), 1000000000]]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym(">="), sym("sec"), 0],
                            [sym("=="), [sym("sar"), [sym("shl"), sym("sec"), 3], 3], sym("sec")]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("sec"), 3]]]
                    ],
                    [sym("ret"), [sym("fix-word"), -8]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_print_backtrace",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_fatal_str",
            [[sym("msg"), sym("val")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_restore_heap_regs"],
            [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_err_pfx"]],
            [sym("call-void"), "rt_write_cstr", 2, sym("msg")],
            [sym("call-void"), "rt_fatal_nl", sym("msg")],
            [sym("sys-void"), sym("exit_group"), 1],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_pal_init_fsgsbase",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_sigaction_ign_pipe",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_init_main_stk",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_main_stk_limit"]], 0, 266240],
            [sym("tc-store"), sym("stack-limit"), 266240],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_sb_stack_err",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_wasm_stack_trap"],
            [sym("ret")]
        ]
    ]

# Collect every SSA variable name referenced by a parsed operand (vars, block refs, switch arms) onto acc.
def xa_be_wasm_op_vars(op, acc):
    if (not pairp(op)):
        return acc
    elif al_eq(head(op), sym("var")):
        return cons(nth(1, op), acc)
    elif al_eq(head(op), sym("blk-ref")):
        return xa_be_wasm_ops_vars(nth(2, op), acc)
    elif symbolp(head(op)):
        return xa_be_wasm_ops_vars(tail(op), acc)
    else:
        return xa_be_wasm_ops_vars(op, acc)

# Collect SSA variable names referenced by a list of operands.
def xa_be_wasm_ops_vars(ops, acc):
    if (not pairp(ops)):
        return acc
    else:
        return xa_be_wasm_ops_vars(tail(ops), xa_be_wasm_op_vars(head(ops), acc))

# Collect block-ref target names reachable from an operand tree onto acc.
def xa_be_wasm_op_brefs(op, acc):
    if (not pairp(op)):
        return acc
    elif al_eq(head(op), sym("blk-ref")):
        return cons(nth(1, op), acc)
    elif al_eq(head(op), sym("var")):
        return acc
    elif symbolp(head(op)):
        return xa_be_wasm_ops_brefs(tail(op), acc)
    else:
        return xa_be_wasm_ops_brefs(op, acc)

# Collect block-ref target names from a list of operands.
def xa_be_wasm_ops_brefs(ops, acc):
    if (not pairp(ops)):
        return acc
    else:
        return xa_be_wasm_ops_brefs(tail(ops), xa_be_wasm_op_brefs(head(ops), acc))

# Return the successor block names of a terminator (empty for ret/tailcall/trap/unreachable).
def xa_be_wasm_term_succs(tm):
    if (tm is None):
        return None
    else:
        return reverse(xa_be_wasm_ops_brefs(xa_air_term_args(tm), None))

# Return the AIR type string of a value name from the function value table (defaults to "val").
def xa_be_wasm_vty(name, valtbl):
    e = (None if (valtbl is None) else valtbl.get(name))
    if (e is None):
        return "val"
    else:
        return xa_be_wasm_tyname(nth(1, e))

# Test whether a value name is GC-traced (AIR type val without proven immediate fact `fix` or `nogc-imm`).
def xa_be_wasm_val_p(name, valtbl):
    e = (None if (valtbl is None) else valtbl.get(name))
    return (
        al_equal(("val" if (e is None) else xa_be_wasm_tyname(nth(1, e))), "val") and
        al_bool((not (pairp(e) and
            (al_truthy(xa_air_v_has_fact_p(nth(2, e), "fix")) or
                al_truthy(xa_air_v_has_fact_p(nth(2, e), "nogc-imm"))))))
    )

# Runtime routines proven not to collect (wasm intrinsics, sys emulation, and the AArch64 kit's nogc list).
def xa_be_wasm_rt_nogc_p(nm):
    return (
        True
        if ((al_len(nm) >= 8) and
            al_equal(al_sub(nm, 0, 8), "rt_wasm_") and
            (not al_equal(nm, "rt_wasm_retguard")) and
            (not al_equal(nm, "rt_wasm_f64_from_num")))
        else (True if al_equal(nm, "rt_rem_slot") else xa_be_a64_rt_nogc_p(nm))
    )

# Classify whether an instruction is a GC safepoint (may allocate or move objects). A direct call to a function in
# the no-collection set ng (xa-be-wasm-nogc-set) is not a safepoint.
def xa_be_wasm_safepoint_p(ins, ng):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    if ((al_equal(op, "call") or al_equal(op, "call.u") or al_equal(op, "call.rt")) and
        (not (ng.get(xa_air_v_callee_name(args)) is None))):
        return None
    elif (al_equal(op, "call") or
        al_equal(op, "call.u") or
        al_equal(op, "call.clo") or
        al_equal(op, "h.mv.call") or
        al_equal(op, "call.ext") or
        al_equal(op, "l.alloc") or
        al_equal(op, "l.alloc.fill") or
        al_equal(op, "h.arena.enter") or
        al_equal(op, "h.arena.exit")):
        return True
    elif al_equal(op, "h.clo.new"):
        return al_bool((xa_list_len(args) > 1))
    elif al_equal(op, "call.rt"):
        nm = xa_air_v_callee_name(args)
        return al_bool((not (stringp(nm) and al_truthy(xa_be_wasm_rt_nogc_p(nm)))))
    else:
        return None

# Collection summary of one AIR function for xa-be-wasm-nogc-set: (gc-p . callees). gc-p is set by any safepoint
# that is not a direct call to a function in known; callees lists the known functions it calls or tail-calls.
def xa_be_wasm_gc_scan_fn(f, known):
    blks = xa_air_fn_blocks(f)
    return xa_be_wasm_gc_scan_blks(blks, 0, xa_air_v_nblks(blks), known, None, None)

# Scan blocks i..n-1 (instructions and terminators) for xa-be-wasm-gc-scan-fn.
def xa_be_wasm_gc_scan_blks(blks, i, n, known, gc, cs):
    if (i >= n):
        return cons(gc, cs)
    else:
        b = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(b)
        r = xa_be_wasm_gc_scan_insts(insts, 0, xa_air_v_ninsts(insts), known, gc, cs)
        tr = xa_be_wasm_gc_scan_term(xa_air_blk_term(b), known, head(r), tail(r))
        return xa_be_wasm_gc_scan_blks(blks, al_wrap((i + 1)), n, known, head(tr), tail(tr))

# Classify one direct call of nm (rt-p for call.rt / tailcall.rt): (gc-p . callees) after it.
def xa_be_wasm_gc_call(nm, rt_p, known, gc, cs):
    if (not stringp(nm)):
        return cons(True, cs)
    elif (al_truthy(rt_p) and al_truthy(xa_be_wasm_rt_nogc_p(nm))):
        return cons(gc, cs)
    elif (not (known.get(nm) is None)):
        return cons(gc, cons(nm, cs))
    else:
        return cons(True, cs)

# Scan instructions i..n-1 of a block for xa-be-wasm-gc-scan-fn.
def xa_be_wasm_gc_scan_insts(insts, i, n, known, gc, cs):
    if (i >= n):
        return cons(gc, cs)
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        r = (xa_be_wasm_gc_call(xa_air_v_callee_name(xa_air_inst_args(ins)), al_equal(op, "call.rt"), known, gc, cs) if (al_equal(op, "call") or al_equal(op, "call.u") or al_equal(op, "call.rt")) else (cons(True, cs) if al_truthy(xa_be_wasm_safepoint_p(ins, {})) else cons(gc, cs)))
        return xa_be_wasm_gc_scan_insts(insts, al_wrap((i + 1)), n, known, head(r), tail(r))

# Classify a terminator: direct tail calls are call edges (a return guard may collect), closure tail calls collect;
# returns, branches and traps (which never resume a wasm caller frame) do not.
def xa_be_wasm_gc_scan_term(tm, known, gc, cs):
    op = ("" if (tm is None) else str(xa_air_term_op(tm)))
    if (al_equal(op, "tailcall") or al_equal(op, "tailcall.u") or al_equal(op, "tailcall.rt")):
        r = xa_be_wasm_gc_call(xa_air_v_callee_name(xa_air_term_args(tm)), al_equal(op, "tailcall.rt"), known, gc, cs)
        return cons(
            al_or(head(r), lambda: al_bool((not (xa_be_wasm_retguard(xa_air_term_attrs(tm)) is None)))),
            tail(r)
        )
    elif (al_equal(op, "jump") or
        al_equal(op, "br") or
        al_equal(op, "br.cond") or
        al_equal(op, "switch") or
        al_equal(op, "trap") or
        al_equal(op, "unreachable")):
        return cons(gc, cs)
    elif (al_equal(op, "ret") or al_equal(op, "ret.u")):
        return cons(
            (gc if al_truthy(gc) else al_bool((not (xa_be_wasm_retguard(xa_air_term_attrs(tm)) is None)))),
            cs
        )
    else:
        return cons(True, cs)

# Name -> t map of the given AIR functions.
def xa_be_wasm_fn_name_set(fns, m):
    if (fns is None):
        return m
    else:
        return xa_be_wasm_fn_name_set(tail(fns), map_put(m, xa_air_fn_name(head(fns)), True))

# Scan every function: (seed-gc-names . callee->callers map).
def xa_be_wasm_gc_summaries(fns, known, seeds, rev):
    if (fns is None):
        return cons(seeds, rev)
    else:
        nm = xa_air_fn_name(head(fns))
        r = xa_be_wasm_gc_scan_fn(head(fns), known)
        return xa_be_wasm_gc_summaries(tail(fns), known, (cons(nm, seeds) if al_truthy(head(r)) else seeds), xa_be_wasm_gc_add_callers(tail(r), nm, rev))

# List stored under key k of map m (nil when absent).
def xa_be_wasm_mg_list(m, k):
    v = m.get(k)
    if (v is None):
        return None
    else:
        return v

# Record nm as a caller of each callee in cs.
def xa_be_wasm_gc_add_callers(cs, nm, rev):
    if (cs is None):
        return rev
    else:
        return xa_be_wasm_gc_add_callers(tail(cs), nm, map_put(rev, head(cs), cons(nm, xa_be_wasm_mg_list(rev, head(cs)))))

# Mark the worklist names and, transitively, all their callers as able to collect.
def xa_be_wasm_gc_close(work, rev, gcs):
    if (work is None):
        return gcs
    elif (not (gcs.get(head(work)) is None)):
        return xa_be_wasm_gc_close(tail(work), rev, gcs)
    else:
        return xa_be_wasm_gc_close(xa_append_fast(xa_be_wasm_mg_list(rev, head(work)), tail(work)), rev, map_put(gcs, head(work), True))

# Known functions outside the collecting set.
def xa_be_wasm_gc_complement(fns, gcs, m):
    if (fns is None):
        return m
    elif (not (gcs.get(xa_air_fn_name(head(fns))) is None)):
        return xa_be_wasm_gc_complement(tail(fns), gcs, m)
    else:
        return xa_be_wasm_gc_complement(tail(fns), gcs, map_put(m, xa_air_fn_name(head(fns)), True))

# Inter-procedural no-collection set (name -> t) over all AIR functions of the module: a function is in it when no
# path that returns to its caller can reach a safepoint (allocation, arena exit, closure or host call, or a call to
# a function outside the set). Calls to such functions need no shadow-stack spill and reload around them.
def xa_be_wasm_nogc_set(fns):
    known = xa_be_wasm_fn_name_set(fns, {})
    sm = xa_be_wasm_gc_summaries(fns, known, None, {})
    return xa_be_wasm_gc_complement(fns, xa_be_wasm_gc_close(head(sm), tail(sm), {}), {})

# Val operands that must survive (be reloaded after) a safepoint because the op consumes them after allocating.
def xa_be_wasm_post_uses(ins, valtbl):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    if al_equal(op, "h.clo.new"):
        return xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(tail(args), None), valtbl, None)
    elif al_equal(op, "l.alloc.fill"):
        return xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(tail(tail(args)), None), valtbl, None)
    else:
        return None

# Keep only val-typed names from a list.
def xa_be_wasm_filter_vals(names, valtbl, acc):
    if (names is None):
        return acc
    elif al_truthy(xa_be_wasm_val_p(head(names), valtbl)):
        return xa_be_wasm_filter_vals(tail(names), valtbl, cons(head(names), acc))
    else:
        return xa_be_wasm_filter_vals(tail(names), valtbl, acc)

# Add a list of names to a set map.
def xa_be_wasm_set_add_list(names, m):
    if (names is None):
        return m
    else:
        return xa_be_wasm_set_add_list(tail(names), map_put(m, head(names), True))

# Remove a list of names from a set map.
def xa_be_wasm_set_del_list(names, m):
    if (names is None):
        return m
    else:
        return xa_be_wasm_set_del_list(tail(names), map_del(m, head(names)))

# Union of set maps b into a.
def xa_be_wasm_set_union(a, b):
    return xa_be_wasm_set_add_list(map_keys(b), a)

# Names of an instruction's destinations.
def xa_be_wasm_dst_names(dsts, acc):
    if (dsts is None):
        return reverse(acc)
    else:
        return xa_be_wasm_dst_names(tail(dsts), cons(xa_air_v_dst_name(head(dsts)), acc))

# Names of a block's parameters.
def xa_be_wasm_param_names(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_be_wasm_param_names(tail(ps), cons(xa_air_v_param_name(head(ps)), acc))

# Compute (gen . kill) val sets of one block (gen = upward-exposed val uses).
def xa_be_wasm_blk_genkill(blk, valtbl):
    insts = xa_air_blk_insts(blk)
    kill0 = xa_be_wasm_set_add_list(xa_be_wasm_param_names(xa_air_blk_params(blk), None), {})
    r = xa_be_wasm_genkill_loop(insts, 0, xa_air_v_ninsts(insts), valtbl, {}, kill0)
    tm = xa_air_blk_term(blk)
    tuses = (
        None
        if (tm is None)
        else xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(xa_air_term_args(tm), None), valtbl, None)
    )
    gen = xa_be_wasm_gen_add(tuses, tail(r), head(r))
    return cons(gen, tail(r))

# Add uses not yet killed to gen.
def xa_be_wasm_gen_add(uses, kill, gen):
    if (uses is None):
        return gen
    elif (not (kill.get(head(uses)) is None)):
        return xa_be_wasm_gen_add(tail(uses), kill, gen)
    else:
        return xa_be_wasm_gen_add(tail(uses), kill, map_put(gen, head(uses), True))

# Walk a block's instructions forward accumulating (gen . kill).
def xa_be_wasm_genkill_loop(insts, i, n, valtbl, gen, kill):
    if (i >= n):
        return cons(gen, kill)
    else:
        ins = xa_air_v_inst_at(insts, i)
        uses = xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(xa_air_inst_args(ins), None), valtbl, None)
        gen1 = xa_be_wasm_gen_add(uses, kill, gen)
        kill1 = xa_be_wasm_set_add_list(xa_be_wasm_dst_names(xa_air_inst_dsts(ins), None), kill)
        return xa_be_wasm_genkill_loop(insts, al_wrap((i + 1)), n, valtbl, gen1, kill1)

# Build per-block vectors: names, succ index lists, gen and kill sets.
def xa_be_wasm_cfg_info(blks, valtbl):
    n = xa_air_v_nblks(blks)
    bidx = xa_be_wasm_bidx_loop(blks, 0, n, {})
    return [n, bidx, xa_be_wasm_blk_infos(blks, 0, n, bidx, valtbl, {})]

# Map block names to dispatcher indices.
def xa_be_wasm_bidx_loop(blks, i, n, m):
    if (i >= n):
        return m
    else:
        return xa_be_wasm_bidx_loop(blks, al_wrap((i + 1)), n, map_put(m, xa_air_blk_name(xa_air_v_blk_at(blks, i)), i))

# Per-block (succ-indices gen kill) records as an index-keyed map.
def xa_be_wasm_blk_infos(blks, i, n, bidx, valtbl, acc):
    if (i >= n):
        return acc
    else:
        b = xa_air_v_blk_at(blks, i)
        succs = xa_be_wasm_names_to_idx(xa_be_wasm_term_succs(xa_air_blk_term(b)), bidx, None)
        gk = xa_be_wasm_blk_genkill(b, valtbl)
        return xa_be_wasm_blk_infos(blks, al_wrap((i + 1)), n, bidx, valtbl, map_put(acc, i, [succs, head(gk), tail(gk)]))

# Translate block names to indices.
def xa_be_wasm_names_to_idx(names, bidx, acc):
    if (names is None):
        return reverse(acc)
    else:
        i = bidx.get(head(names))
        if (i is None):
            raise RuntimeError(("xa-be-wasm: unknown block target " + str(head(names))))
        else:
            return xa_be_wasm_names_to_idx(tail(names), bidx, cons(i, acc))

# Fetch the live-in set of block i (empty map when not yet computed).
def xa_be_wasm_set_of(livein, i):
    s = livein.get(i)
    if (s is None):
        return {}
    else:
        return s

# Live-out of block i = union of successor live-ins.
def xa_be_wasm_live_out(succs, livein, acc):
    if (succs is None):
        return acc
    else:
        return xa_be_wasm_live_out(tail(succs), livein, xa_be_wasm_set_union(acc, xa_be_wasm_set_of(livein, head(succs))))

# One backward sweep of live-in recomputation; returns (changed-p . livein-vec).
def xa_be_wasm_live_sweep(infos, livein, i, changed):
    if (i < 0):
        return cons(changed, livein)
    else:
        inf = infos.get(i)
        out = xa_be_wasm_live_out(nth(0, inf), livein, {})
        in_ = xa_be_wasm_set_union(nth(1, inf), xa_be_wasm_set_del_list(map_keys(nth(2, inf)), out))
        old = xa_be_wasm_set_of(livein, i)
        same = al_bool(al_num_eq(al_len(map_keys(in_)), al_len(map_keys(old))))
        if al_truthy(same):
            return xa_be_wasm_live_sweep(infos, livein, al_wrap((i - 1)), changed)
        else:
            return xa_be_wasm_live_sweep(infos, map_put(livein, i, in_), al_wrap((i - 1)), True)

# Iterate live-in sweeps to a fixed point (sets only grow, so equal sizes mean equal sets).
def xa_be_wasm_live_fix(infos, livein, n):
    r = xa_be_wasm_live_sweep(infos, livein, al_wrap((n - 1)), None)
    if al_truthy(head(r)):
        return xa_be_wasm_live_fix(infos, tail(r), n)
    else:
        return tail(r)

# Backward walk over one block recording, for each safepoint instruction, the val names live across it.
def xa_be_wasm_across_blk(insts, i, live, valtbl, bi, ng, acc):
    if (i < 0):
        return acc
    else:
        ins = xa_air_v_inst_at(insts, i)
        dn = xa_be_wasm_dst_names(xa_air_inst_dsts(ins), None)
        after = xa_be_wasm_set_del_list(dn, live)
        acc1 = (
            (
                lambda xs:
                    map_put(acc, al_wrap((al_wrap((bi * 100000)) + i)), map_keys(xs))
            )(xa_be_wasm_set_add_list(xa_be_wasm_post_uses(ins, valtbl), after))
            if al_truthy(xa_be_wasm_safepoint_p(ins, ng))
            else acc
        )
        uses = xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(xa_air_inst_args(ins), None), valtbl, None)
        before = xa_be_wasm_set_add_list(uses, after)
        return xa_be_wasm_across_blk(insts, al_wrap((i - 1)), before, valtbl, bi, ng, acc1)

# Compute the across map (key bi*100000+ii -> val names) over all blocks.
def xa_be_wasm_across_all(blks, infos, livein, i, n, valtbl, ng, acc):
    if (i >= n):
        return acc
    else:
        b = xa_air_v_blk_at(blks, i)
        inf = infos.get(i)
        out = xa_be_wasm_live_out(nth(0, inf), livein, {})
        tm = xa_air_blk_term(b)
        tuses = (
            None
            if (tm is None)
            else xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(xa_air_term_args(tm), None), valtbl, None)
        )
        live = xa_be_wasm_set_add_list(tuses, out)
        insts = xa_air_blk_insts(b)
        return xa_be_wasm_across_all(blks, infos, livein, al_wrap((i + 1)), n, valtbl, ng, xa_be_wasm_across_blk(insts, al_wrap((xa_air_v_ninsts(insts) - 1)), live, valtbl, i, ng, acc))

# Count how many non-cold safepoints each val name crosses across the `across` map.
def xa_be_wasm_across_counts(keys, across, blks, m):
    if (keys is None):
        return m
    else:
        b = (None if (blks is None) else xa_air_v_blk_at(blks, al_div(head(keys), 100000)))
        return xa_be_wasm_across_counts(tail(keys), across, blks, (
            m
            if ((not (b is None)) and al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b), "cold")))
            else xa_be_wasm_kconst_count(across.get(head(keys)), m)
        ))

# Count how many distinct val names map to each shadow slot index in `slots`.
def xa_be_wasm_slot_mult(ks, slots, m):
    if (ks is None):
        return m
    else:
        sl = slots.get(head(ks))
        c = (lambda v: (0 if (v is None) else v))(m.get(sl))
        return xa_be_wasm_slot_mult(tail(ks), slots, map_put(m, sl, al_wrap((c + 1))))

# Choose val names kept directly in exclusive shadow slots (zero spills, zero reloads, zero local):
# restricted to slots with multiplicity 1 and profitable whenever 3 * uses <= 7 * safepoints crossed.
def xa_be_wasm_slot_res_loop(names, slots, mult, acnt, uses, m):
    if (names is None):
        return m
    else:
        nm = head(names)
        sl = slots.get(nm)
        s = (lambda v: (0 if (v is None) else v))(acnt.get(nm))
        u = (lambda v: (0 if (v is None) else v))(uses.get(nm))
        return xa_be_wasm_slot_res_loop(tail(names), slots, mult, acnt, uses, (
            map_put(m, nm, sl)
            if (al_num_eq(mult.get(sl), 1) and (s >= 1) and (al_wrap((3 * u)) <= al_wrap((7 * s))))
            else m
        ))

# Build the exclusive slot-resident map (val-name -> shadow slot index) for a function's `slots` and `across` sets.
def xa_be_wasm_slot_res_map(slots, across, uses, blks):
    ks = map_keys(slots)
    if (ks is None):
        return {}
    else:
        return xa_be_wasm_slot_res_loop(ks, slots, xa_be_wasm_slot_mult(ks, slots, {}), xa_be_wasm_across_counts(map_keys(across), across, blks, {}), uses, {})

# Assign compacted shadow slots starting at `k` via greedy interference-graph coloring over `across`, returning `(slot-map . K)`.
def xa_be_wasm_assign_slots(keys, across, m, k):
    if (keys is None):
        return cons(m, k)
    else:
        adj = xa_be_wasm_build_adj(keys, across, {})
        return xa_be_wasm_color_loop(map_keys(adj), adj, m, k, k)

# Tagged word of an h.const operand that is a single i64.const (nil or a fixnum), or nil.
def xa_be_wasm_kconst_word(op):
    tag = xa_air_v_op_tag(op)
    a1 = xa_air_v_op_arg1(op)
    if al_eq(tag, sym("imm-nil")):
        return 7
    elif (al_eq(tag, sym("imm-i")) and
        numberp(a1) and
        (not f64p(a1)) and
        al_truthy(xa_be_a64_fixnum_fits(a1))):
        return (a1 * 8)
    else:
        return None

# Count every variable operand of instructions i..n-1 (and the block terminators) of blocks bi..nb-1.
def xa_be_wasm_kconst_uses(blks, bi, nb, m):
    if (bi >= nb):
        return m
    else:
        b = xa_air_v_blk_at(blks, bi)
        tm = xa_air_blk_term(b)
        m1 = xa_be_wasm_kconst_count((None if (tm is None) else xa_be_wasm_ops_vars(xa_air_term_args(tm), None)), m)
        return xa_be_wasm_kconst_uses(blks, al_wrap((bi + 1)), nb, xa_be_wasm_kconst_uses_insts(xa_air_blk_insts(b), 0, xa_air_v_ninsts(xa_air_blk_insts(b)), m1))

# Count the variable operands of instructions i..n-1 onto m.
def xa_be_wasm_kconst_uses_insts(insts, i, n, m):
    if (i >= n):
        return m
    else:
        return xa_be_wasm_kconst_uses_insts(insts, al_wrap((i + 1)), n, xa_be_wasm_kconst_count(xa_be_wasm_ops_vars(xa_air_inst_args(xa_air_v_inst_at(insts, i)), None), m))

# Add one use for each name of the list.
def xa_be_wasm_kconst_count(names, m):
    if (names is None):
        return m
    else:
        return xa_be_wasm_kconst_count(tail(names), map_put(m, head(names), al_wrap((1 + (lambda c: (0 if (c is None) else c))(m.get(head(names)))))))

# True for an h.const operand lowered to the address of a static, pointer-free object (a non-empty string literal or a
# boxed f64): static data lies below the collected heap, so such a value never moves and needs no GC root.
def xa_be_wasm_static_const_p(op, dm):
    tag = xa_air_v_op_tag(op)
    a1 = xa_air_v_op_arg1(op)
    if al_eq(tag, sym("imm-str")):
        return (stringp(a1) and al_bool((al_len(a1) > 0)))
    elif al_eq(tag, sym("imm-f")):
        return True
    elif al_eq(tag, sym("imm-data")):
        e = (None if (dm is None) else dm.get(a1))
        return (
            al_bool((not (e is None))) and
            (al_equal(nth(0, e), "string") and (stringp(nth(1, e)) and al_bool((al_len(nth(1, e)) > 0))))
        )
    else:
        return None

# Scan of the h.const destinations: (remat . nonptr), remat mapping each rematerialized name to its tagged word and
# nonptr holding every h.const destination that is never a heap pointer (fixnums, nil, static pointer-free objects).
def xa_be_wasm_kconst_map(blks, nb, lvt, dm):
    if al_num_eq(nb, 0):
        return cons({}, {})
    else:
        return xa_be_wasm_kconst_blks(blks, 0, nb, lvt, dm, xa_be_wasm_kconst_uses(blks, 0, nb, {}), cons({}, {}))

# Scan blocks bi..nb-1 for xa-be-wasm-kconst-map.
def xa_be_wasm_kconst_blks(blks, bi, nb, lvt, dm, uses, m):
    if (bi >= nb):
        return m
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi))
        return xa_be_wasm_kconst_blks(blks, al_wrap((bi + 1)), nb, lvt, dm, uses, xa_be_wasm_kconst_insts(insts, 0, xa_air_v_ninsts(insts), lvt, dm, uses, m))

# Scan instructions i..n-1 for xa-be-wasm-kconst-blks.
def xa_be_wasm_kconst_insts(insts, i, n, lvt, dm, uses, m):
    if (i >= n):
        return m
    else:
        ins = xa_air_v_inst_at(insts, i)
        ds = xa_air_inst_dsts(ins)
        onm = str(xa_air_inst_op(ins))
        hc = (al_equal(onm, "h.const") and (pairp(ds) and al_bool((tail(ds) is None))))
        fw = (al_equal(onm, "l.fix.word") and (pairp(ds) and al_bool((tail(ds) is None))))
        op = (head(xa_air_inst_args(ins)) if al_truthy(hc) else None)
        w = (xa_be_wasm_kconst_word(op) if al_truthy(hc) else None)
        nm = (xa_air_v_dst_name(head(ds)) if (al_truthy(hc) or al_truthy(fw)) else None)
        k = (0 if (nm is None) else (lambda c: (0 if (c is None) else c))(uses.get(nm)))
        rm = (
            map_put(head(m), nm, w)
            if ((not (w is None)) and al_eq(lvt.get(nm), 126) and ((k <= 1) or ((w >= -64) and (w < 64))))
            else head(m)
        )
        np = (
            map_put(tail(m), nm, True)
            if (al_truthy(fw) or
                (al_truthy(hc) and ((not (w is None)) or al_truthy(xa_be_wasm_static_const_p(op, dm)))))
            else tail(m)
        )
        return xa_be_wasm_kconst_insts(insts, al_wrap((i + 1)), n, lvt, dm, uses, cons(rm, np))

# Value table for the GC liveness analysis: non-pointer constants are retyped i64, so they get no shadow slot.
def xa_be_wasm_kconst_valtbl(names, valtbl):
    if (names is None):
        return valtbl
    else:
        return xa_be_wasm_kconst_valtbl(tail(names), map_put(({} if (valtbl is None) else valtbl), head(names), [head(names), "i64", None]))

# True when an l.alloc with size operand op-n takes the inline bump path, which spills only on its slow branch.
def xa_be_wasm_alloc_imm_p(op_n):
    return (
        al_eq(xa_air_v_op_tag(op_n), sym("imm-i")) and
        (al_bool((xa_air_v_op_arg1(op_n) > 0)) and al_bool((xa_air_v_op_arg1(op_n) <= 536870912)))
    )

# Sync set after instruction ins at across key k: spilling `xs` invalidates any different variable sharing a slot
# with `xs` (including on inline `l.alloc` slow branches), adds `xs` on unconditional safepoints, scrubs on arena exit,
# and kills redefined destinations.
def xa_be_wasm_ssync_step(ins, k, s, across, slots):
    op = str(xa_air_inst_op(ins))
    xs = across.get(k)
    s0 = (
        s
        if ((xs is None) or (slots is None) or al_num_eq(al_len(s), 0))
        else xa_be_wasm_ssync_kill_clob(map_keys(s), s, slots, xa_be_wasm_ssync_owners(xs, slots, {}))
    )
    s1 = (xa_be_wasm_set_add_list(xs, {}) if al_equal(op, "h.arena.exit") else (s0 if (al_equal(op, "l.alloc") and al_truthy(xa_be_wasm_alloc_imm_p(head(xa_air_inst_args(ins))))) else xa_be_wasm_set_add_list(xs, s0)))
    return xa_be_wasm_set_del_list(xa_be_wasm_dst_names(xa_air_inst_dsts(ins), None), s1)

# Walk instructions i..n-1 of block bi from sync set s, returning the exit set; when skip is a map, also record at
# each safepoint key the across names whose slot already matches (returns (exit-set . skip) then).
def xa_be_wasm_ssync_insts(insts, i, n, bi, s, across, slots, skip):
    if (i >= n):
        return cons(s, skip)
    else:
        k = al_wrap((al_wrap((bi * 100000)) + i))
        xs = across.get(k)
        skip1 = (
            skip
            if ((skip is None) or (xs is None))
            else map_put(skip, k, xa_be_wasm_ssync_inter(xs, s, {}))
        )
        return xa_be_wasm_ssync_insts(insts, al_wrap((i + 1)), n, bi, xa_be_wasm_ssync_step(xa_air_v_inst_at(insts, i), k, s, across, slots), across, slots, skip1)

# Set of the names in list ks that set map b holds.
def xa_be_wasm_ssync_inter(ks, b, acc):
    if (ks is None):
        return acc
    elif (b.get(head(ks)) is None):
        return xa_be_wasm_ssync_inter(tail(ks), b, acc)
    else:
        return xa_be_wasm_ssync_inter(tail(ks), b, map_put(acc, head(ks), True))

# Meet of the computed exit sets (outs entries are (set)) of predecessors ps: (found-p . intersection).
def xa_be_wasm_ssync_meet(ps, outs, found, acc):
    if (ps is None):
        return cons(found, acc)
    elif (outs.get(head(ps)) is None):
        return xa_be_wasm_ssync_meet(tail(ps), outs, found, acc)
    elif (not al_truthy(found)):
        return xa_be_wasm_ssync_meet(tail(ps), outs, True, head(outs.get(head(ps))))
    else:
        return xa_be_wasm_ssync_meet(tail(ps), outs, True, xa_be_wasm_ssync_inter(map_keys(acc), head(outs.get(head(ps))), {}))

# Entry sync set of block bi, or nil while every predecessor is still unknown (optimistic top). The function
# entry block and blocks without predecessors start empty; block parameters are rewritten by edge copies.
def xa_be_wasm_ssync_in(bi, preds, outs, bparams):
    ps = xa_be_wasm_mg_list(preds, bi)
    if (al_num_eq(bi, 0) or (ps is None)):
        return {}
    else:
        r = xa_be_wasm_ssync_meet(ps, outs, None, None)
        if al_truthy(head(r)):
            return xa_be_wasm_set_del_list(bparams.get(bi), tail(r))
        else:
            return None

# Predecessor lists (block index -> list) from the per-block successor indices in infos.
def xa_be_wasm_ssync_preds(infos, i, n, m):
    if (i >= n):
        return m
    else:
        return xa_be_wasm_ssync_preds(infos, al_wrap((i + 1)), n, xa_be_wasm_gc_add_callers(nth(0, infos.get(i)), i, m))

# One forward sweep over blocks i..n-1 recomputing exit sets (outs entries are (set)); returns (changed-p . outs).
# Sets only shrink once known, so an unchanged size means an unchanged set.
def xa_be_wasm_ssync_sweep(blks, i, n, preds, bparams, across, slots, outs, changed):
    if (i >= n):
        return cons(changed, outs)
    else:
        s = xa_be_wasm_ssync_in(i, preds, outs, bparams)
        if (s is None):
            return xa_be_wasm_ssync_sweep(blks, al_wrap((i + 1)), n, preds, bparams, across, slots, outs, changed)
        else:
            insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i))
            out = head(xa_be_wasm_ssync_insts(insts, 0, xa_air_v_ninsts(insts), i, s, across, slots, None))
            old = outs.get(i)
            same = (al_bool((not (old is None))) and al_bool(al_num_eq(al_len(head(old)), al_len(out))))
            return xa_be_wasm_ssync_sweep(blks, al_wrap((i + 1)), n, preds, bparams, across, slots, (outs if al_truthy(same) else map_put(outs, i, [out])), (changed if al_truthy(changed) else al_bool((not al_truthy(same)))))

# Iterate sweeps to the greatest fixed point.
def xa_be_wasm_ssync_fix(blks, n, preds, bparams, across, slots, outs):
    r = xa_be_wasm_ssync_sweep(blks, 0, n, preds, bparams, across, slots, outs, None)
    if al_truthy(head(r)):
        return xa_be_wasm_ssync_fix(blks, n, preds, bparams, across, slots, tail(r))
    else:
        return tail(r)

# Record the skip sets of blocks i..n-1 from the fixed point (a block whose entry stays unknown is unreachable).
def xa_be_wasm_ssync_record(blks, i, n, preds, bparams, across, slots, outs, skip):
    if (i >= n):
        return skip
    else:
        s = xa_be_wasm_ssync_in(i, preds, outs, bparams)
        return xa_be_wasm_ssync_record(blks, al_wrap((i + 1)), n, preds, bparams, across, slots, outs, (
            skip
            if (s is None)
            else (
                lambda insts:
                    tail(xa_be_wasm_ssync_insts(insts, 0, xa_air_v_ninsts(insts), i, s, across, slots, skip))
            )(xa_air_blk_insts(xa_air_v_blk_at(blks, i)))
        ))

# Map across key -> set of the names whose slot already matches their local at that safepoint (no spill needed).
def xa_be_wasm_ssync_skip(blks, infos, n, across, bparams, slots):
    if al_num_eq(al_len(across), 0):
        return {}
    else:
        preds = xa_be_wasm_ssync_preds(infos, 0, n, {})
        outs = xa_be_wasm_ssync_fix(blks, n, preds, bparams, across, slots, {})
        return xa_be_wasm_ssync_record(blks, 0, n, preds, bparams, across, slots, outs, {})

# Arithmetic, memory, and non-allocating string-print helpers the lowering calls.
def xa_be_wasm_rt_helper_routines():
    return [
        [
            sym("routine"),
            "rt_wasm_bswap64",
            [[sym("x"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("a"),
                        sym("i64"),
                        [
                            sym("or"),
                            [sym("and"), [sym("shr"), sym("x"), 8], 71777214294589695],
                            [sym("shl"), [sym("and"), sym("x"), 71777214294589695], 8]
                        ]
                    ],
                    [
                        sym("b"),
                        sym("i64"),
                        [
                            sym("or"),
                            [sym("and"), [sym("shr"), sym("a"), 16], 281470681808895],
                            [sym("shl"), [sym("and"), sym("a"), 281470681808895], 16]
                        ]
                    ]
                ],
                [sym("ret"), [sym("or"), [sym("shr"), sym("b"), 32], [sym("shl"), sym("b"), 32]]]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_umulh",
            [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("alo"), sym("i64"), [sym("and"), sym("a"), 4294967295]],
                    [sym("ahi"), sym("i64"), [sym("shr"), sym("a"), 32]],
                    [sym("blo"), sym("i64"), [sym("and"), sym("b"), 4294967295]],
                    [sym("bhi"), sym("i64"), [sym("shr"), sym("b"), 32]],
                    [sym("p0"), sym("i64"), [sym("*"), sym("alo"), sym("blo")]],
                    [sym("p1"), sym("i64"), [sym("*"), sym("alo"), sym("bhi")]],
                    [sym("p2"), sym("i64"), [sym("*"), sym("ahi"), sym("blo")]],
                    [sym("p3"), sym("i64"), [sym("*"), sym("ahi"), sym("bhi")]],
                    [
                        sym("mid"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("+"), [sym("shr"), sym("p0"), 32], [sym("and"), sym("p1"), 4294967295]],
                            [sym("and"), sym("p2"), 4294967295]
                        ]
                    ]
                ],
                [
                    sym("ret"),
                    [
                        sym("+"),
                        [sym("+"), [sym("+"), sym("p3"), [sym("shr"), sym("p1"), 32]], [sym("shr"), sym("p2"), 32]],
                        [sym("shr"), sym("mid"), 32]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_mulh",
            [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("h"), sym("i64"), [sym("call"), "rt_wasm_umulh", sym("a"), sym("b")]]],
                [sym("if"), [sym("<"), sym("a"), 0], [sym("set!"), sym("h"), [sym("-"), sym("h"), sym("b")]]],
                [sym("if"), [sym("<"), sym("b"), 0], [sym("set!"), sym("h"), [sym("-"), sym("h"), sym("a")]]],
                [sym("ret"), sym("h")]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_alloc_fill",
            [
                [sym("p"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("v"), sym("i64")],
                [sym("wbs"), sym("i64")],
                [sym("valp"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("sz"),
                        sym("i64"),
                        [sym("if"), [sym("<="), sym("n"), 0], 8, [sym("and"), [sym("+"), sym("n"), 7], -8]]
                    ],
                    [sym("i"), sym("i64"), 8],
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]
                ],
                [
                    sym("while"),
                    [sym("u<"), sym("i"), sym("sz")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("i")]], 0, sym("v")],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("valp"), 0],
                        [sym("!="), [sym("and"), sym("v"), 7], 0],
                        [sym("!="), sym("v"), 7]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [
                                sym("u>="),
                                [sym("-"), sym("p"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 16]], 0]],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 32]], 0]
                            ],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65496]], 0], 0]
                        ],
                        [
                            sym("progn"),
                            [sym("set!"), sym("i"), sym("wbs")],
                            [
                                sym("while"),
                                [sym("u<"), sym("i"), sym("sz")],
                                [sym("call-void"), "rt_rem_slot", [sym("+"), sym("p"), sym("i")], sym("v")],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                            ]
                        ]
                    ]
                ],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_write_all",
            [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("off"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("off"), sym("n")],
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_wasm_host_write",
                                    sym("fd"),
                                    [sym("+"), sym("buf"), sym("off")],
                                    [sym("-"), sym("n"), sym("off")]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("rc"), -4],
                            [sym("continue")],
                            [
                                sym("if"),
                                [sym("<="), sym("rc"), 0],
                                [sym("break")],
                                [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                            ]
                        ]
                    ]
                ],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_print_str_sp",
            [[sym("fd"), sym("i64")], [sym("s"), sym("val")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2]]],
                [
                    sym("call-void"),
                    "rt_wasm_write_all",
                    sym("fd"),
                    [sym("+"), sym("obj"), 16],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]
                ],
                [sym("call-void"), "rt_wasm_write_all", sym("fd"), [sym("sym-addr"), "rt_wasm_sp_nl"], 1],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_print_str_fd",
            [[sym("fd"), sym("i64")], [sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2]]],
                [
                    sym("call-void"),
                    "rt_wasm_write_all",
                    sym("fd"),
                    [sym("+"), sym("obj"), 16],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]
                ],
                [
                    sym("call-void"),
                    "rt_wasm_write_all",
                    sym("fd"),
                    [sym("+"), [sym("sym-addr"), "rt_wasm_sp_nl"], 1],
                    1
                ],
                [sym("ret"), sym("s")]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_print_nl_fd",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("call-void"),
                "rt_wasm_write_all",
                sym("fd"),
                [sym("+"), [sym("sym-addr"), "rt_wasm_sp_nl"], 1],
                1
            ],
            [sym("ret"), [None]]
        ]
    ]

# Index of a callable by name (error when missing).
def xa_be_wasm_fidx(nm, mc):
    info = xa_be_wasm_fn_info(nm, mc)
    if (info is None):
        raise RuntimeError(("xa-be-wasm: missing function " + nm))
    else:
        return nth(0, info)

# Hot-offset 64-bit load helper specs (single i64 base arg -> i64) for common Alien object/struct offsets.
def xa_be_wasm_ld64_specs():
    return [
        ["__wasm_ld64", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_o", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_ld64_m5", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_3", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_6", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_7", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_8", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_11", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_14", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_15", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_16", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_19", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_24", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_27", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld8", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld8_o", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_st8", ["i64", "i64"], None, [126, 126], None],
        ["__wasm_st8_o", ["i64", "i64", "i64"], None, [126, 126, 126], None]
    ]

# Outlined bounds-checked store, address-check, shadow-frame, and bump-alloc helper specs (placed at low indices < 128).
def xa_be_wasm_compact_specs():
    return xa_append_fast(
        xa_be_wasm_ld64_specs(),
        xa_append_fast(
            xa_be_wasm_diet_stub_specs(),
            [
                ["__wasm_st64", ["i64", "i64"], None, [126, 126], None],
                ["__wasm_st64_o", ["i64", "i64", "i64"], None, [126, 126, 126], None],
                ["__wasm_st64_8", ["i64", "i64"], None, [126, 126], None],
                ["__wasm_st64_16", ["i64", "i64"], None, [126, 126], None],
                ["__wasm_st64_24", ["i64", "i64"], None, [126, 126], None],
                ["__wasm_st64_32", ["i64", "i64"], None, [126, 126], None],
                ["__wasm_chk1", ["i64"], ["i32"], [126], [127]],
                ["__wasm_chk2", ["i64"], ["i32"], [126], [127]],
                ["__wasm_chk4", ["i64"], ["i32"], [126], [127]],
                ["__wasm_chk8", ["i64"], ["i32"], [126], [127]],
                ["__wasm_chk16", ["i64"], ["i32"], [126], [127]],
                ["__wasm_chk16_off", ["i64", "i64"], ["i32"], [126, 126], [127]],
                ["__wasm_pro", ["i32", "i32"], ["i32"], [127, 127], [127]],
                ["__wasm_pro_ng", ["i32", "i32"], ["i32"], [127, 127], [127]],
                ["__wasm_pro_v", ["i32", "i32"], None, [127, 127], None],
                ["__wasm_pro_v_ng", ["i32", "i32"], None, [127, 127], None],
                ["__wasm_pro0", None, None, None, None],
                ["__wasm_pro0_ng", None, None, None, None],
                ["__wasm_epi", None, None, None, None],
                ["__wasm_epi1", None, None, None, None],
                ["__wasm_try_alloc", ["i64"], ["i64"], [126], [126]],
                ["__wasm_alloc_hdr", ["i64", "i64"], ["i64"], [126, 126], [126]]
            ]
        )
    )

# Hand-written wasm stub specs: (name air-param-types air-rets wasm-params wasm-results).
def xa_be_wasm_stub_specs():
    return xa_append_fast(
        xa_be_wasm_compact_specs(),
        [
            ["rt_gc_entry", None, None, None, None],
            ["rt_call_clo", ["val", "i64", "ptr"], ["val"], [126, 126, 126], [126]],
            ["rt_call_clo_vec", ["val", "val"], ["val"], [126, 126], [126]],
            ["rt_sha256_blocks_shani", ["i64", "i64", "i64"], None, [126, 126, 126], None],
            ["rt_crc32c_hw", ["i64", "i64", "i64"], ["i64"], [126, 126, 126], [126]],
            ["rt_wasm_memory_size", None, ["i64"], None, [126]],
            ["rt_wasm_memory_grow", ["i64"], ["i64"], [126], [126]],
            ["rt_wasm_host_write", ["i64", "i64", "i64"], ["i64"], [126, 126, 126], [126]],
            ["rt_wasm_host_read", ["i64", "i64", "i64"], ["i64"], [126, 126, 126], [126]],
            ["rt_wasm_host_exit", ["i64"], None, [126], None],
            ["rt_wasm_clock_ns", ["i64"], ["i64"], [126], [126]],
            ["rt_wasm_wall_ns", None, ["i64"], None, [126]],
            ["rt_sb_longjmp", ["i64"], None, [126], None],
            [
                "rt_jit_invoke_tramp",
                ["i64", "i64", "i64", "i64", "i64", "i64", "i64"],
                ["val"],
                [126, 126, 126, 126, 126, 126, 126],
                [126]
            ],
            ["rt_clone_thread", ["i64", "i64", "i64", "i64"], ["i64"], [126, 126, 126, 126], [126]],
            ["rt_lib_run_init_on_tc", ["i64"], ["i64"], [126], [126]],
            ["rt_wasm_oob_trap", None, None, None, None],
            ["rt_wasm_stack_trap", None, None, None, None],
            ["rt_wasm_reset_state", None, None, None, None],
            [
                "rt_wasm_restore_state",
                ["i64", "i64", "i64", "i64", "i64", "i64"],
                None,
                [126, 126, 126, 126, 126, 126],
                None
            ],
            ["rt_wasm_host_return", None, None, None, None],
            ["rt_wasm_sync_memlim", None, None, None, None],
            ["rt_wasm_leaf_cold", ["i32"], None, [127], None]
        ]
    )

# Append bytes [lsrc, lsrc+ln) into a capped linear-memory buffer whose i32 length lives at len-addr, optionally NUL-terminating.
def xa_be_wasm_buf_append(buf, cap, len_addr, lsrc, ln, lt, nul_term_p, acc):
    base = xa_be_wasm_asm(acc, i32(cap), i32(len_addr), mem(40, 2, 0), op(107), lget(ln), op(167), ltee(lt), i32(cap), i32(len_addr), mem(40, 2, 0), op(107), lget(lt), op(73), select(), lset(lt), i32(buf), i32(len_addr), mem(40, 2, 0), op(106), lget(lsrc), op(167), lget(lt), mcopy(), i32(len_addr), i32(len_addr), mem(40, 2, 0), lget(lt), op(106))
    if al_truthy(nul_term_p):
        return xa_be_wasm_asm(base, ltee(lt), mem(54, 2, 0), i32(buf), lget(lt), op(106), i32(0), mem(58, 0, 0))
    else:
        return xa_obj_wasm_mem(54, 2, 0, base)

# Append bytes copying [src, src+n) (i64 locals) to the last-error buffer (capped at 4095, NUL-terminated)
# and mark `g_inited = 3` and `g_leaf_err = 3` so pure-leaf fast paths detect dirty `lasterr` without a linear-memory load.
def xa_be_wasm_lasterr_append(lsrc, ln, lt, mc, acc):
    return xa_be_wasm_lasterr_append_vec(lsrc, ln, lt, mc, acc)

# Load the table index only after checking the untagged closure address.
def xa_be_wasm_load_clo_index(clo, fx, mc, acc):
    return xa_be_wasm_asm(acc, lget(clo), i64(-8), op(131), xa_be_wasm_chk_addr(16, fx, mc), mem(41, 3, 8), op(167))

# Dispatch apply's vector through a counted, non-moving copy of its argument values.
def xa_be_wasm_call_vector_body(mc):
    fx = xa_be_wasm_gen_fx(2, 1030)
    vec_2 = fx.get("ti")
    argc = fx.get("ti2")
    return [
        xa_be_wasm_gen_locals(),
        xa_be_wasm_asm(None, lget(0), i64(7), op(131), i64(4), op(82), trap_if("rt_err_notfn", mc), lget(1), i64(7), op(131), i64(5), op(82), trap_if("rt_err_not_vec", mc), lget(1), i64(5), op(125), xa_be_wasm_chk_addr(16, fx, mc), ltee(vec_2), mem(41, 3, 0), i64(248), op(131), i64(104), op(82), trap_if("rt_err_not_vec", mc), lget(vec_2), mem(41, 3, 8), ltee(fx.get("tb")), i64(1030), op(86), trap_if("rt_prim_oob", mc), lget(fx.get("tb")), op(167), lset(argc), lget(vec_2), op(173), i64(4080), op(125), lget(fx.get("tb")), i64(3), op(134), op(124), gget(xa_be_wasm_g_memlim()), op(86), xa_be_wasm_oob_br(), xa_be_wasm_pro(fx, mc), lget(fx.get("tsb")), lget(vec_2), i32(16), op(106), lget(argc), i32(3), op(116), mcopy(), lget(0), lget(fx.get("tsb")), lget(argc), xa_be_wasm_load_clo_index(0, fx, mc), icall(xa_be_wasm_clo_type()), xa_be_wasm_epi(fx, mc))
    ]

# Emit a WASI preview1 fd_write/fd_read call using one ciovec at scratch+16 and nwritten/nread at scratch+32.
def xa_be_wasm_wasi_fd_io(scr, wasi_fn, mc, pre):
    return [
        [127],
        xa_be_wasm_asm(pre, i32((scr + 16)), lget(1), op(167), mem(54, 2, 0), i32((scr + 20)), lget(2), op(167), mem(54, 2, 0), lget(0), op(167), i32((scr + 16)), i32(1), i32((scr + 32)), call_fn(wasi_fn, mc), ltee(3), if_(126), i64(0), lget(3), op(173), op(125), else_(), i32((scr + 32)), mem(53, 2, 0), end())
    ]

# Refresh the checked-access memory limit global and its per-width limits from the current page count (top of
# stack: i64 pages).
def xa_be_wasm_sync_memlim(acc):
    return xa_be_wasm_sync_lims([1, 2, 4, 8, 16], xa_be_wasm_asm(acc, i64(16), op(134), i64(4096), op(125), gset(xa_be_wasm_g_memlim())))

# Set each per-width limit global of widths nbs to $memlim4k - nb.
def xa_be_wasm_sync_lims(nbs, acc):
    if (nbs is None):
        return acc
    else:
        return xa_be_wasm_sync_lims(tail(nbs), xa_be_wasm_asm(acc, gget(xa_be_wasm_g_memlim()), i64(head(nbs)), op(125), gset(xa_be_wasm_g_lim(head(nbs)))))

# Build the wasm body (reversed) of a handwritten runtime intrinsic; returns (locals body-rev).
def xa_be_wasm_stub_body(nm, mc):
    wasi = mc.get("wasi")
    scr = xa_be_wasm_scratch(mc)
    return xa_be_wasm_str_case(nm, "rt_gc_entry"([None, xa_obj_wasm_call(xa_be_wasm_fidx("rt_gc_run", mc), None)]), "rt_call_clo"(
        [
            [126],
            xa_be_wasm_asm(None, lget(0), i64(7), op(131), i64(4), op(82), trap_if("rt_err_notfn", mc), lget(0), lget(2), op(167), lget(1), op(167), xa_be_wasm_load_clo_index(0, map_put({}, "ta", 3), mc), ricall(xa_be_wasm_clo_type(), mc))
        ]
    ), "rt_call_clo_vec"(xa_be_wasm_call_vector_body(mc)), ("rt_sha256_blocks_shani"("rt_sb_longjmp", "rt_jit_invoke_tramp", "rt_lib_run_init_on_tc"))([None, xa_obj_wasm_unreachable(None)]), "rt_crc32c_hw"([None, xa_obj_wasm_i64_const(0, None)]), "rt_clone_thread"([None, xa_obj_wasm_i64_const(-38, None)]), "rt_wasm_memory_size"([[126], xa_be_wasm_asm(None, msize(), op(173), ltee(0), xa_be_wasm_sync_memlim(), lget(0))]), "rt_wasm_memory_grow"(
        [
            [127],
            xa_be_wasm_asm(None, lget(0), i64(65536), op(86), if_(64), i64(-1), ret(), end(), lget(0), op(167), mgrow(), ltee(1), i32(-1), op(71), if_(64), msize(), op(173), xa_be_wasm_sync_memlim(), end(), lget(1), op(172))
        ]
    ), "rt_wasm_host_write"(
        (
            lambda pre:
                (
                    xa_be_wasm_wasi_fd_io(scr, "wasi_fd_write", mc, pre)
                    if al_truthy(wasi)
                    else [
                        [127],
                        xa_be_wasm_asm(pre, lget(0), i64(1), op(81), lget(0), i64(2), op(81), op(114), op(69), if_(64), i64(-9), ret(), end(), xa_be_wasm_buf_append(xa_be_wasm_outbuf(mc), xa_be_wasm_outbuf_cap(mc), scr, 1, 2, 3, None), lget(2))
                    ]
                )
        )(xa_be_wasm_asm(None, lget(0), i64(2), op(81), if_(64), xa_be_wasm_lasterr_append(1, 2, 3, mc), end()))
    ), "rt_wasm_host_read"(
        (
            xa_be_wasm_wasi_fd_io(scr, "wasi_fd_read", mc, None)
            if al_truthy(wasi)
            else [None, xa_obj_wasm_i64_const(0, None)]
        )
    ), "rt_wasm_host_exit"(
        (
            [None, xa_be_wasm_asm(None, lget(0), op(167), call_fn("wasi_proc_exit", mc), unreach())]
            if (al_truthy(wasi) and (not al_truthy(mc.get("lib-p"))))
            else [None, xa_be_wasm_asm(None, i32((scr + 8)), lget(0), mem(55, 3, 0), xa_be_wasm_exit_throw(mc))]
        )
    ), "rt_wasm_clock_ns"(
        (
            [
                None,
                xa_be_wasm_asm(None, lget(0), i64(3), op(86), if_(127), i32(1), else_(), lget(0), op(167), end(), i64(1), i32((scr + 48)), call_fn("wasi_clock_time_get", mc), if_(126), i64(-5), else_(), i32((scr + 48)), mem(41, 3, 0), end())
            ]
            if al_truthy(wasi)
            else [
                None,
                xa_be_wasm_asm(None, i32((scr + 48)), i32((scr + 48)), mem(41, 3, 0), i64(1000), op(124), mem(55, 3, 0), i32((scr + 48)), mem(41, 3, 0))
            ]
        )
    ), "rt_wasm_wall_ns"(
        [
            None,
            (
                xa_be_wasm_asm(None, i32(0), i64(1), i32((scr + 48)), call_fn("wasi_clock_time_get", mc), if_(126), i64(-5), else_(), i32((scr + 48)), mem(41, 3, 0), end())
                if al_truthy(wasi)
                else xa_obj_wasm_i64_const(-5, None)
            )
        ]
    ), "rt_wasm_oob_trap"([None, xa_be_wasm_fatal_stub_body("rt_wasm_msg_oob", al_len(xa_be_wasm_msg_oob()), mc)]), "rt_wasm_stack_trap"([None, xa_be_wasm_fatal_stub_body("rt_wasm_msg_stk", al_len(xa_be_wasm_msg_stk()), mc)]), "rt_wasm_reset_state"([[127, 127], xa_be_wasm_reset_state_body(mc)]), "rt_wasm_restore_state"([[127], xa_be_wasm_restore_state_body(mc)]), "rt_wasm_host_return"([[127, 127], xa_be_wasm_host_return_body(mc)]), "rt_wasm_sync_memlim"(
        [
            [126],
            xa_be_wasm_asm(None, msize(), op(173), i64(16), op(134), i64(4096), op(125), ltee(0), gget(xa_be_wasm_g_memlim()), op(82), if_(64), lget(0), gset(xa_be_wasm_g_memlim()), xa_be_wasm_sync_lims([1, 2, 4, 8, 16]), end())
        ]
    ), "rt_wasm_leaf_cold"([None, xa_be_wasm_leaf_cold_body(mc)]), else_(xa_be_wasm_compact_stub_body(nm, mc)))

# Body of an outlined bounds-checked address check `(addr: i64) -> i32` for width nb (1/2/4/8/16).
def xa_be_wasm_chk_body(nb, mc):
    return [
        None,
        xa_be_wasm_asm(None, lget(0), i64(4096), op(125), gget(xa_be_wasm_g_lim(nb)), op(86), trap_if("rt_wasm_oob_trap", mc), lget(0), op(167))
    ]

# Body of an outlined bounds-checked 64-bit load at constant offset `off` `(base: i64) -> i64`.
def xa_be_wasm_ld64_k_body(off, mc):
    return [
        [126],
        xa_be_wasm_asm(None, lget(0), i64((off - 4096)), op(124), ltee(1), gget(xa_be_wasm_g_lim(8)), op(86), trap_if("rt_wasm_oob_trap", mc), lget(1), op(167), mem(41, 3, 4096))
    ]

# Body of an outlined bounds-checked 64-bit store at constant offset `off` `(base: i64, val: i64) -> ()`.
def xa_be_wasm_st64_k_body(off, mc):
    return [
        [126],
        xa_be_wasm_asm(None, lget(0), i64((off - 4096)), op(124), ltee(2), gget(xa_be_wasm_g_lim(8)), op(86), trap_if("rt_wasm_oob_trap", mc), lget(2), op(167), lget(1), mem(55, 3, 4096))
    ]

# Body of an outlined shadow-stack frame prologue `(rb: i32, n: i32) -> i32` (or void when `void-p`) computing `tot = rb + 8*(n+2)`.
def xa_be_wasm_pro_body(ng, void_p, mc):
    lim = (xa_be_wasm_shadow_lo_mc(mc) if al_truthy(ng) else xa_be_wasm_shadow_soft_mc(mc))
    err = (
        "rt_wasm_stack_trap"
        if (al_truthy(ng) or (xa_be_wasm_fn_info("rt_sb_stack_err", mc) is None))
        else "rt_sb_stack_err"
    )
    core = xa_be_wasm_asm(None, gget(xa_be_wasm_g_ssp()), lget(1), i32(3), op(116), ltee(4), lget(0), op(106), i32(16), op(106), op(173), op(125), ltee(2), i64(lim), op(83), trap_if(err, mc), lget(2), op(167), lget(0), op(106), ltee(3), lget(4), op(106), ltee(5), gget(xa_be_wasm_g_fp()), mem(55, 3, 8), lget(5), lget(1), op(173), mem(55, 3, 0), xa_be_wasm_pro_zero_slots(3, 1, 4), lget(5), i32(8), op(106), op(173), gset(xa_be_wasm_g_fp()), lget(2), gset(xa_be_wasm_g_ssp()), xa_be_wasm_set_tsb_opt(3, mc))
    return [[126, 127, 127, 127], (core if al_truthy(void_p) else xa_obj_wasm_local_get(3, core))]

# Body of an outlined 16-byte shadow-stack frame prologue `() -> ()` (strictly for framed N=0, R=0, tot=16 fns).
def xa_be_wasm_pro0_body(ng, mc):
    lim = (xa_be_wasm_shadow_lo_mc(mc) if al_truthy(ng) else xa_be_wasm_shadow_soft_mc(mc))
    err = (
        "rt_wasm_stack_trap"
        if (al_truthy(ng) or (xa_be_wasm_fn_info("rt_sb_stack_err", mc) is None))
        else "rt_sb_stack_err"
    )
    return [
        [126, 127],
        xa_be_wasm_asm(None, gget(xa_be_wasm_g_ssp()), i64(16), op(125), ltee(0), i64(lim), op(83), trap_if(err, mc), lget(0), op(167), ltee(1), gget(xa_be_wasm_g_fp()), mem(55, 3, 8), lget(1), i64(0), mem(55, 3, 0), lget(1), i32(8), op(106), op(173), gset(xa_be_wasm_g_fp()), lget(0), gset(xa_be_wasm_g_ssp()))
    ]

# Bodies of outlined memory, shadow-frame, and bump-allocator helper stubs.
def xa_be_wasm_compact_stub_body(nm, mc):
    return xa_be_wasm_str_case(nm, "__wasm_ld64"(xa_be_wasm_ld64_k_body(0, mc)), "__wasm_ld64_o"(xa_be_wasm_ld_o_body(8, 41, 3, mc)), "__wasm_ld64_m5"(xa_be_wasm_ld64_k_body(-5, mc)), "__wasm_ld64_3"(xa_be_wasm_ld64_k_body(3, mc)), "__wasm_ld64_6"(xa_be_wasm_ld64_k_body(6, mc)), "__wasm_ld64_7"(xa_be_wasm_ld64_k_body(7, mc)), "__wasm_ld64_8"(xa_be_wasm_ld64_k_body(8, mc)), "__wasm_ld64_11"(xa_be_wasm_ld64_k_body(11, mc)), "__wasm_ld64_14"(xa_be_wasm_ld64_k_body(14, mc)), "__wasm_ld64_15"(xa_be_wasm_ld64_k_body(15, mc)), "__wasm_ld64_16"(xa_be_wasm_ld64_k_body(16, mc)), "__wasm_ld64_19"(xa_be_wasm_ld64_k_body(19, mc)), "__wasm_ld64_24"(xa_be_wasm_ld64_k_body(24, mc)), "__wasm_ld64_27"(xa_be_wasm_ld64_k_body(27, mc)), "__wasm_ld8"(xa_be_wasm_ld_k_body(0, 1, 48, 0, mc)), "__wasm_ld8_o"(xa_be_wasm_ld_o_body(1, 48, 0, mc)), "__wasm_st8"(xa_be_wasm_st_k_body(0, 1, 60, 0, mc)), "__wasm_st8_o"(xa_be_wasm_st_o_body(1, 60, 0, mc)), "__wasm_st64"(xa_be_wasm_st64_k_body(0, mc)), "__wasm_st64_o"(xa_be_wasm_st_o_body(8, 55, 3, mc)), "__wasm_st64_8"(xa_be_wasm_st64_k_body(8, mc)), "__wasm_st64_16"(xa_be_wasm_st64_k_body(16, mc)), "__wasm_st64_24"(xa_be_wasm_st64_k_body(24, mc)), "__wasm_st64_32"(xa_be_wasm_st64_k_body(32, mc)), "__wasm_chk1"(xa_be_wasm_chk_body(1, mc)), "__wasm_chk2"(xa_be_wasm_chk_body(2, mc)), "__wasm_chk4"(xa_be_wasm_chk_body(4, mc)), "__wasm_chk8"(xa_be_wasm_chk_body(8, mc)), "__wasm_chk16"(xa_be_wasm_chk_body(16, mc)), "__wasm_chk16_off"(
        [
            None,
            xa_be_wasm_asm(None, lget(0), lget(1), op(125), gget(xa_be_wasm_g_lim(16)), op(86), trap_if("rt_wasm_oob_trap", mc), lget(0), op(167))
        ]
    ), "__wasm_pro"(xa_be_wasm_pro_body(None, None, mc)), "__wasm_pro_ng"(xa_be_wasm_pro_body(True, None, mc)), "__wasm_pro_v"(xa_be_wasm_pro_body(None, True, mc)), "__wasm_pro_v_ng"(xa_be_wasm_pro_body(True, True, mc)), "__wasm_pro0"(xa_be_wasm_pro0_body(None, mc)), "__wasm_pro0_ng"(xa_be_wasm_pro0_body(True, mc)), "__wasm_epi"(
        [
            [126, 127],
            xa_be_wasm_asm(None, gget(xa_be_wasm_g_fp()), ltee(0), op(167), mem(41, 3, 0), gset(xa_be_wasm_g_fp()), lget(0), i64(8), op(124), gset(xa_be_wasm_g_ssp()), xa_be_wasm_sync_tsb_opt(1, mc))
        ]
    ), "__wasm_epi1"(
        [
            [126, 127],
            xa_be_wasm_asm(None, i32(1), gset(xa_be_wasm_g_mvn()), gget(xa_be_wasm_g_fp()), ltee(0), op(167), mem(41, 3, 0), gset(xa_be_wasm_g_fp()), lget(0), i64(8), op(124), gset(xa_be_wasm_g_ssp()), xa_be_wasm_sync_tsb_opt(1, mc))
        ]
    ), "__wasm_try_alloc"(
        [
            [126],
            xa_be_wasm_asm(None, gget(xa_be_wasm_g_hp()), lget(0), op(124), ltee(1), gget(xa_be_wasm_g_hp()), op(90), lget(1), gget(xa_be_wasm_g_hl()), op(88), op(113), gget(xa_be_wasm_g_gc_stress()), op(69), op(113), if_(126), gget(xa_be_wasm_g_hp()), lget(1), gset(xa_be_wasm_g_hp()), else_(), i64(0), end())
        ]
    ), "__wasm_alloc_hdr"(
        [
            [126],
            xa_be_wasm_asm(None, lget(0), call_fn("__wasm_try_alloc", mc), ltee(2), op(80), if_(64), lget(0), call_fn("rt_alloc_slow", mc), lset(2), end(), lget(2), op(167), lget(1), mem(55, 3, 0), lget(2))
        ]
    ), else_(xa_be_wasm_diet_stub_body(nm, mc)))

# Report a fatal runtime error from the static message at data label lbl (n bytes) without touching the shadow stack:
# write it to stderr (also the last-error buffer of export-c callers), then leave through rt_wasm_host_exit (WASI
# proc_exit in a standalone WASI module, else the exit tag that export-c wrappers and the entry point catch).
def xa_be_wasm_fatal_stub_body(lbl, n, mc):
    __th_1 = None
    __th_2 = xa_obj_wasm_i64_const(2, __th_1)
    __th_3 = xa_be_wasm_addr64(lbl, 0, __th_2)
    __th_4 = xa_obj_wasm_i64_const(n, __th_3)
    __th_5 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_wasm_host_write", mc), __th_4)
    __th_6 = xa_obj_wasm_drop(__th_5)
    __th_7 = xa_obj_wasm_i64_const(1, __th_6)
    __th_8 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_wasm_host_exit", mc), __th_7)
    return xa_obj_wasm_unreachable(__th_8)

# Unwind any saved wasm32 fresh-arena snapshots below $ssp (TC[70088]), then unwind with-arena depth to tgt.
# Omitted when closed-world analysis proves the module never enters an arena.
def xa_be_wasm_unwind_arena_to(tgt, mc, acc):
    caps = mc.get("caps")
    if ((not (caps is None)) and (caps.get("uses-arena") is None)):
        return acc
    else:
        uw = xa_be_wasm_fn_info("rt_w2p_wasm_arena_unwind", mc)
        a0 = (
            acc
            if (uw is None)
            else xa_be_wasm_asm(acc, i32(xa_be_wasm_tc_arena_save()), mem(41, 3, 0), i64(0), op(82), if_(64), gget(xa_be_wasm_g_ssp()), call(nth(0, uw)), end())
        )
        __th_1 = a0
        __th_2 = xa_obj_wasm_i32_const(xa_be_wasm_tc_arena_depth(), __th_1)
        __th_3 = xa_obj_wasm_mem(41, 3, 0, __th_2)
        __th_4 = xa_be_wasm_acc_append(tgt, __th_3)
        __th_5 = xa_obj_wasm_op(82, __th_4)
        __th_6 = xa_obj_wasm_if(64, __th_5)
        __th_7 = xa_be_wasm_acc_append(tgt, __th_6)
        __th_8 = xa_obj_wasm_i64_const(1, __th_7)
        __th_9 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_arena_unwind_to_depth", mc), __th_8)
        return xa_obj_wasm_end(__th_9)

# Release FFI cleanup buffers down to the list head pushed by the reversed fragment tgt, calling rt_ffi_cleanup_unwind
# only when it differs from TC[70064] and the module can allocate FFI cleanup buffers.
def xa_be_wasm_unwind_ffi_to(tgt, mc, acc):
    caps = mc.get("caps")
    if ((not (caps is None)) and (caps.get("uses-ffi-cleanup") is None)):
        return acc
    else:
        __th_1 = acc
        __th_2 = xa_obj_wasm_i32_const(xa_be_wasm_tc_ffi_top(), __th_1)
        __th_3 = xa_obj_wasm_mem(41, 3, 0, __th_2)
        __th_4 = xa_be_wasm_acc_append(tgt, __th_3)
        __th_5 = xa_obj_wasm_op(82, __th_4)
        __th_6 = xa_obj_wasm_if(64, __th_5)
        __th_7 = xa_be_wasm_acc_append(tgt, __th_6)
        __th_8 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_cleanup_unwind", mc), __th_7)
        return xa_obj_wasm_end(__th_8)

# Store the i64 pushed by the reversed fragment tgt as the c-str scratch arena top (TC[70080]); no-op in MCU mode.
def xa_be_wasm_set_cstr_top(tgt, mc, acc):
    if al_truthy(mc.get("mcu-nogc")):
        return acc
    else:
        __th_1 = acc
        __th_2 = xa_obj_wasm_i32_const(xa_be_wasm_tc_cstr_top(), __th_1)
        __th_3 = xa_be_wasm_acc_append(tgt, __th_2)
        return xa_obj_wasm_mem(55, 3, 0, __th_3)

# Body of rt_wasm_restore_state(ssp fp ad fc cs ir): reinstate the activation state an export-c wrapper or the entry
# point saved on entry, releasing the arenas and FFI buffers the activation left behind.
def xa_be_wasm_restore_state_body(mc):
    return xa_be_wasm_asm(None, lget(0), gset(xa_be_wasm_g_ssp()), lget(1), gset(xa_be_wasm_g_fp()), xa_be_wasm_sync_tsb_from_fp(6), xa_be_wasm_unwind_arena_to(xa_obj_wasm_local_get(2, None), mc), xa_be_wasm_unwind_ffi_to(xa_obj_wasm_local_get(3, None), mc), xa_be_wasm_set_cstr_top(xa_obj_wasm_local_get(4, None), mc), lget(5), gset(xa_be_wasm_g_imp_rec()))

# Load the innermost host import record into local 0 and restore $ssp, $fp, $g_tsb, arena depth, FFI cleanup head, and c-str top.
def xa_be_wasm_restore_imp_rec(mc, acc):
    rec = xa_obj_wasm_local_get(0, None)
    return xa_be_wasm_asm(acc, gget(xa_be_wasm_g_imp_rec()), op(167), lset(0), lget(0), op(173), gset(xa_be_wasm_g_ssp()), lget(0), mem(41, 3, 8), gset(xa_be_wasm_g_fp()), xa_be_wasm_sync_tsb_from_fp(1), xa_be_wasm_unwind_arena_to(xa_obj_wasm_mem(41, 3, 16, rec), mc), xa_be_wasm_unwind_ffi_to(xa_obj_wasm_mem(41, 3, 24, rec), mc), xa_be_wasm_set_cstr_top(xa_obj_wasm_mem(41, 3, 32, rec), mc))

# Body of rt_wasm_host_return: pop the host import record at $imp_rec once the import returned, restoring the caller's
# $ssp, $fp and in-wasm flag and unwinding arena or FFI state a nested export left behind if the host caught its trap
# (the import result stays on the caller's operand stack). $fp is back on the caller's live frame before the unwind
# routines run (a collection they trigger walks that chain), and the record stays reserved until its fields are read.
def xa_be_wasm_host_return_body(mc):
    return xa_be_wasm_asm(None, call_fn("rt_wasm_sync_memlim", mc), xa_be_wasm_restore_imp_rec(mc), lget(0), mem(41, 3, 40), op(167), gset(xa_be_wasm_g_act()), lget(0), mem(41, 3, 0), gset(xa_be_wasm_g_imp_rec()), lget(0), op(173), i64(xa_be_wasm_host_rec_size()), op(124), gset(xa_be_wasm_g_ssp()))

# Poison any busy R1 library handles (TC+73704 != 0) when the module links rt_ffi_handle_poison_busy.
def xa_be_wasm_poison_busy_handles(mc, acc):
    info = xa_be_wasm_fn_info("rt_ffi_handle_poison_busy", mc)
    if (info is None):
        return acc
    else:
        __th_1 = acc
        __th_2 = xa_obj_wasm_i32_const(al_wrap((xa_be_wasm_tc_base() + 73704)), __th_1)
        __th_3 = xa_obj_wasm_mem(41, 3, 0, __th_2)
        __th_4 = xa_obj_wasm_i64_const(0, __th_3)
        __th_5 = xa_obj_wasm_op(82, __th_4)
        __th_6 = xa_obj_wasm_if(64, __th_5)
        __th_7 = xa_obj_wasm_call(nth(0, info), __th_6)
        return xa_obj_wasm_end(__th_7)

# Body of rt_wasm_reset_state, run when a host entry finds the in-wasm flag still set (an uncatchable trap killed the
# previous activation): with no suspended host import return to the idle baseline, else roll back to the innermost
# import record, whose caller may still be live. Poisons any busy R1 handles and clears the flag.
def xa_be_wasm_reset_state_body(mc):
    zero = xa_obj_wasm_i64_const(0, None)
    return xa_be_wasm_asm(None, gget(xa_be_wasm_g_imp_rec()), op(80), if_(64), i64(xa_be_wasm_shadow_hi(mc)), gset(xa_be_wasm_g_ssp()), i64(0), gset(xa_be_wasm_g_fp()), i32(0), gset(xa_be_wasm_g_tsb()), xa_be_wasm_unwind_arena_to(zero, mc), xa_be_wasm_unwind_ffi_to(zero, mc), xa_be_wasm_set_cstr_top(zero, mc), else_(), xa_be_wasm_restore_imp_rec(mc), end(), xa_be_wasm_poison_busy_handles(mc), i32(0), gset(xa_be_wasm_g_act()))

# Root a variadic tail handoff before calling code that can allocate or enter another closure.
def xa_be_wasm_thunk_var(info, rvt, mc, acc):
    fx = xa_be_wasm_gen_fx(3, 1024)
    return xa_be_wasm_asm(acc, lget(1), xa_be_wasm_addr32("rt_wasm_tail_argv", 0), op(70), if_((64 if (rvt is None) else rvt)), xa_be_wasm_pro(fx, mc), lget(fx.get("tsb")), lget(1), lget(2), i32(3), op(116), mcopy(), lget(2), op(173), lget(fx.get("tsb")), op(173), call(nth(0, info)), xa_be_wasm_epi(fx, mc), else_(), lget(2), op(173), lget(1), op(173), call(nth(0, info)), end())

# Build the closure-entry thunk (env i64, argv i32, argc i32) -> i64 for callable `nm`.
def xa_be_wasm_thunk_body(nm, mc):
    info = xa_be_wasm_fn_info(nm, mc)
    ptys = nth(1, info)
    n = xa_list_len(ptys)
    rvt = xa_be_wasm_info_rvt(info)
    if al_truthy(xa_be_wasm_variadic_p(nm, mc)):
        a = xa_be_wasm_asm(None, lget(0), gset(xa_be_wasm_g_clo()), xa_be_wasm_thunk_var(info, rvt, mc))
        return xa_be_wasm_thunk_ret(rvt, a)
    else:
        a0 = xa_be_wasm_asm(None, lget(2), i32(n), op(71), if_(64), lget(0), lget(2), op(173), call_fn("rt_err_arity_clo", mc), unreach(), end(), lget(0), gset(xa_be_wasm_g_clo()))
        a1 = xa_be_wasm_thunk_args(ptys, 0, a0)
        if ((not al_truthy(nth(4, info))) and (not (rvt is None)) and al_num_eq(rvt, 126)):
            return xa_be_wasm_rcall(nth(0, info), mc, a1)
        else:
            return xa_be_wasm_thunk_ret(rvt, xa_be_wasm_call_legacy(info, xa_obj_wasm_call(nth(0, info), a1)))

# Load thunk arguments argv[i] converted to the callee's parameter valtypes.
def xa_be_wasm_thunk_args(ptys, i, acc):
    if (ptys is None):
        return acc
    else:
        return xa_be_wasm_thunk_args(tail(ptys), al_wrap((i + 1)), xa_be_wasm_conv(
            126,
            xa_be_wasm_vt(head(ptys)),
            xa_obj_wasm_mem(41, 3, al_wrap((8 * i)), xa_obj_wasm_local_get(1, acc))
        ))

# Convert a thunk callee's primary result to the uniform i64 result.
def xa_be_wasm_thunk_ret(rvt, acc):
    if (rvt is None):
        __th_1 = acc
        __th_2 = xa_obj_wasm_i32_const(1, __th_1)
        __th_3 = xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), __th_2)
        return xa_obj_wasm_i64_const(7, __th_3)
    else:
        return xa_be_wasm_conv(rvt, 126, acc)

# The exchange starts at 4 MiB and grows from the linear-memory tail shared with mmap. The configured
# instance limit (default 256 MiB, up to 4 GiB) includes runtime/heap, static data, and headers.
# Hosts must refresh views after growth and normalize exported i32 pointers with `>>> 0`.
# Allocate contiguous, non-moving FFI blocks and return 0 if no range can satisfy a request.
def xa_be_wasm_rt_ffi_routines():
    return [
        [
            sym("routine"),
            "rt_wasm_ffi_take",
            [
                [sym("h"), sym("i64")],
                [sym("sz"), sym("i64")],
                [sym("avail"), sym("i64")],
                [sym("link"), sym("i64")],
                [sym("next"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("u>"), sym("avail"), sym("sz")],
                [
                    sym("let"),
                    [[sym("rem"), sym("i64"), [sym("+"), sym("h"), sym("sz")]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rem")], 0, sym("next")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rem")], 8, [sym("-"), sym("avail"), sym("sz")]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("link")], 0, sym("rem")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("link")], 0, sym("next")]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("h")], 8, [sym("or"), sym("sz"), 1]],
            [sym("ret"), [sym("+"), sym("h"), 16]]
        ],
        [
            sym("routine"),
            "rt_wasm_ffi_grow",
            [[sym("sz"), sym("i64")], [sym("last"), sym("i64")], [sym("last-link"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("head"), sym("i64"), [sym("sym-addr"), "rt_wasm_ffi_free_head"]],
                    [sym("extent-cell"), sym("i64"), [sym("sym-addr"), "rt_wasm_ffi_extent"]],
                    [sym("extent"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("extent-cell")], 0]],
                    [sym("end"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("extent")], 8]],
                    [sym("mm"), sym("i64"), [sym("sym-addr"), "rt_wasm_mm_brk"]],
                    [sym("brk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mm")], 0]],
                    [sym("h"), sym("i64"), [sym("+"), sym("brk"), 16]],
                    [sym("link"), sym("i64"), sym("last")]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("brk"), sym("end")],
                    [
                        sym("progn"),
                        [sym("set!"), sym("h"), sym("brk")],
                        [
                            sym("if"),
                            [sym("!="), sym("last"), sym("head")],
                            [
                                sym("if"),
                                [
                                    sym("=="),
                                    [sym("+"), sym("last"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("last")], 8]],
                                    sym("brk")
                                ],
                                [sym("progn"), [sym("set!"), sym("h"), sym("last")], [sym("set!"), sym("link"), sym("last-link")]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("need"), sym("i64"), [sym("and"), [sym("+"), sym("h"), sym("sz"), 65535], -65536]],
                        [sym("top"), sym("i64"), [sym("shl"), [sym("call"), "rt_wasm_memory_size"], 16]]
                    ],
                    [
                        sym("if"),
                        [sym("u>"), sym("need"), sym("top")],
                        [
                            sym("if"),
                            [
                                sym("<"),
                                [sym("call"), "rt_wasm_memory_grow", [sym("shr"), [sym("-"), sym("need"), sym("top")], 16]],
                                0
                            ],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("brk"), sym("end")],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("brk")], 0, sym("extent")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("extent-cell")], 0, sym("brk")],
                            [sym("set!"), sym("extent"), sym("brk")]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("extent")], 8, sym("need")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mm")], 0, sym("need")],
                    [
                        sym("ret"),
                        [
                            sym("call"),
                            "rt_wasm_ffi_take",
                            sym("h"),
                            sym("sz"),
                            [sym("-"), sym("need"), sym("h")],
                            sym("link"),
                            0
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_ffi_alloc",
            [[sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<="), sym("n"), 0], [sym("set!"), sym("n"), 16]],
            [
                sym("let*"),
                [
                    [sym("sz"), sym("i64"), [sym("+"), [sym("and"), [sym("+"), sym("n"), 15], -16], 16]],
                    [sym("prev"), sym("i64"), [sym("sym-addr"), "rt_wasm_ffi_free_head"]],
                    [sym("prev-link"), sym("i64"), sym("prev")],
                    [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("prev")], 0]]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("cur"), 0],
                    [
                        sym("let"),
                        [
                            [sym("csz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]],
                            [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]
                        ],
                        [
                            sym("if"),
                            [sym("u>="), sym("csz"), sym("sz")],
                            [
                                sym("ret"),
                                [sym("call"), "rt_wasm_ffi_take", sym("cur"), sym("sz"), sym("csz"), sym("prev"), sym("nxt")]
                            ]
                        ],
                        [sym("set!"), sym("prev-link"), sym("prev")],
                        [sym("set!"), sym("prev"), sym("cur")],
                        [sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                [sym("ret"), [sym("call"), "rt_wasm_ffi_grow", sym("sz"), sym("prev"), sym("prev-link")]]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_ffi_free",
            [[sym("p"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("base"), sym("i64"), [sym("sym-addr"), "rt_wasm_ffi_base"]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u<"), sym("p"), [sym("+"), sym("base"), 32]],
                        [sym("!="), [sym("and"), sym("p"), 15], 0]
                    ],
                    [sym("ret")]
                ],
                [sym("if"), [sym("<="), sym("n"), 0], [sym("set!"), sym("n"), 16]],
                [
                    sym("let*"),
                    [
                        [sym("h"), sym("i64"), [sym("-"), sym("p"), 16]],
                        [sym("sz"), sym("i64"), [sym("+"), [sym("and"), [sym("+"), sym("n"), 15], -16], 16]],
                        [sym("end"), sym("i64"), [sym("+"), sym("h"), sym("sz")]],
                        [
                            sym("extent"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_wasm_ffi_extent"]], 0]
                        ]
                    ],
                    [
                        sym("while"),
                        [sym("and"), [sym("!="), sym("extent"), 0], [sym("u<"), sym("h"), [sym("+"), sym("extent"), 16]]],
                        [sym("set!"), sym("extent"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("extent")], 0]]
                    ],
                    [sym("if"), [sym("=="), sym("extent"), 0], [sym("ret")]],
                    [
                        sym("if"),
                        [sym("u>"), sym("end"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("extent")], 8]],
                        [sym("ret")]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 8], [sym("or"), sym("sz"), 1]],
                        [sym("ret")]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("r"),
                                sym("i64"),
                                [sym("call"), "rt_wasm_fl_put", [sym("sym-addr"), "rt_wasm_ffi_free_head"], sym("h"), sym("end"), 0]
                            ]
                        ],
                        [sym("ret")]
                    ]
                ]
            ]
        ]
    ]

# A minimal framed function context for generated code with np params and n GC slots.
def xa_be_wasm_gen_fx(np, n):
    __th_1 = {}
    __th_2 = xa_be_wasm_mput("name", "__wasm_gen", __th_1)
    __th_3 = xa_be_wasm_mput("loc", {}, __th_2)
    __th_4 = xa_be_wasm_mput("lvt", {}, __th_3)
    __th_5 = xa_be_wasm_mput("ta", np, __th_4)
    __th_6 = xa_be_wasm_mput("tb", al_wrap((np + 1)), __th_5)
    __th_7 = xa_be_wasm_mput("tc", al_wrap((np + 2)), __th_6)
    __th_8 = xa_be_wasm_mput("tf", al_wrap((np + 3)), __th_7)
    __th_9 = xa_be_wasm_mput("tf2", al_wrap((np + 4)), __th_8)
    __th_10 = xa_be_wasm_mput("tg", al_wrap((np + 5)), __th_9)
    __th_11 = xa_be_wasm_mput("tg2", al_wrap((np + 6)), __th_10)
    __th_12 = xa_be_wasm_mput("ti", al_wrap((np + 7)), __th_11)
    __th_13 = xa_be_wasm_mput("ti2", al_wrap((np + 8)), __th_12)
    __th_14 = xa_be_wasm_mput("tpc", al_wrap((np + 9)), __th_13)
    __th_15 = xa_be_wasm_mput("tsb", al_wrap((np + 10)), __th_14)
    __th_16 = xa_be_wasm_mput("tlow", al_wrap((np + 11)), __th_15)
    __th_17 = xa_be_wasm_mput("tprev", al_wrap((np + 12)), __th_16)
    __th_18 = xa_be_wasm_mput("slots", {}, __th_17)
    __th_19 = xa_be_wasm_mput("K", n, __th_18)
    __th_20 = xa_be_wasm_mput("S", 0, __th_19)
    __th_21 = xa_be_wasm_mput("N", n, __th_20)
    __th_22 = xa_be_wasm_mput("R", 0, __th_21)
    __th_23 = xa_be_wasm_mput("framed", True, __th_22)
    return xa_be_wasm_mput("res", None, __th_23)

# Local valtypes of a generated function context (the 13 standard temps).
def xa_be_wasm_gen_locals():
    return [126, 126, 126, 124, 124, 125, 125, 127, 127, 127, 127, 127, 126]

# Push frame slot k's value.
def xa_be_wasm_slot_get(k, fx, acc):
    return xa_obj_wasm_mem(41, 3, al_wrap((8 * k)), xa_obj_wasm_local_get(fx.get("tsb"), acc))

# Store the i64 produced by `push-rev` (a reversed fragment) into frame slot k.
def xa_be_wasm_slot_put(k, push_rev, fx, acc):
    return xa_obj_wasm_mem(
        55,
        3,
        al_wrap((8 * k)),
        xa_be_wasm_acc_append(push_rev, xa_obj_wasm_local_get(fx.get("tsb"), acc))
    )

# Pre-intern every symbol, BigInt and string a quoted literal mentions (so startup init sees final tables).
def xa_be_wasm_q_intern(qv, mc):
    if (qv is None):
        return mc
    elif symbolp(qv):
        if al_equal(string_downcase(str(qv)), "t"):
            return mc
        else:
            return map_put(mc, "cmod", tail(xa_cmod_intern_sym(string_downcase(str(qv)), mc.get("cmod"))))
    elif (numberp(qv) and (not f64p(qv)) and (not al_truthy(xa_be_a64_fixnum_fits(qv)))):
        return map_put(mc, "cmod", tail(xa_cmod_intern_big(number_to_string(qv), mc.get("cmod"))))
    elif pairp(qv):
        return xa_be_wasm_q_intern_list(qv, mc)
    else:
        return mc

# Pre-intern each element of a quoted list spine (and its dotted tail).
def xa_be_wasm_q_intern_list(xs, mc):
    if (xs is None):
        return mc
    elif pairp(xs):
        return xa_be_wasm_q_intern_list(tail(xs), xa_be_wasm_q_intern(head(xs), mc))
    else:
        return xa_be_wasm_q_intern(xs, mc)

# Pre-intern all quotes of the cmod.
def xa_be_wasm_q_intern_all(quos, mc):
    if (quos is None):
        return mc
    else:
        return xa_be_wasm_q_intern_all(tail(quos), xa_be_wasm_q_intern(tail(head(quos)), mc))

# Schedule reversed list elements without consuming one shadow slot per spine node.
def xa_be_wasm_q_pairs(elems, d, tasks):
    if (elems is None):
        return tasks
    else:
        return xa_be_wasm_q_pairs(tail(elems), d, cons([sym("visit"), al_wrap((d + 1)), head(elems)], cons([sym("pair"), d, None], tasks)))

# Schedule vector elements into consecutive, GC-visible shadow slots.
def xa_be_wasm_q_vector(rev, k, tasks):
    if (rev is None):
        return tasks
    else:
        return xa_be_wasm_q_vector(tail(rev), al_wrap((k - 1)), cons([sym("visit"), k, head(rev)], tasks))

# Emit an atomic quote value; compound values are handled by the worklist.
def xa_be_wasm_q_atom(qv, mc):
    if (qv is None):
        return cons(xa_obj_wasm_i64_const(7, None), mc)
    elif stringp(qv):
        return xa_be_wasm_str_const(qv, mc, None)
    elif symbolp(qv):
        return xa_be_wasm_sym_const(str(qv), mc, None)
    elif f64p(qv):
        return xa_be_wasm_static_f64_box(xa_be_a64_f64_to_bits(qv), mc, None)
    elif numberp(qv):
        return xa_be_wasm_int_val(qv, mc, None)
    else:
        raise RuntimeError(("unsupported on wasm32: quoted literal " + format_sexp(qv)))

# Construct quote objects in postorder, leaving every intermediate rooted across calls.
def xa_be_wasm_q_work(tasks, fx, mc, acc):
    if (tasks is None):
        return cons(acc, mc)
    else:
        op = nth(0, head(tasks))
        d = nth(1, head(tasks))
        rest = tail(tasks)
        qv = nth(2, head(tasks))
        if al_eq(op, sym("pair")):
            call = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    xa_obj_wasm_call(xa_be_wasm_fidx("rt_b_cons", mc), __th_3)
                            )(xa_be_wasm_slot_get(d, fx, __th_2))
                    )(xa_be_wasm_slot_get(al_wrap((d + 1)), fx, __th_1))
            )(None)
            return xa_be_wasm_q_work(rest, fx, mc, xa_be_wasm_slot_put(d, call, fx, acc))
        elif al_eq(op, sym("map")):
            call = xa_obj_wasm_call(
                xa_be_wasm_fidx("rt_b_map_from_pairs", mc),
                xa_be_wasm_slot_get(al_wrap((d + 1)), fx, None)
            )
            return xa_be_wasm_q_work(rest, fx, mc, xa_be_wasm_slot_put(d, call, fx, acc))
        elif al_eq(op, sym("vec")):
            call = (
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
                                                            xa_obj_wasm_call(xa_be_wasm_fidx("rt_b_vec", mc), __th_6)
                                                    )(xa_obj_wasm_op(173, __th_5))
                                            )(xa_obj_wasm_op(106, __th_4))
                                    )(xa_obj_wasm_i32_const(al_wrap((8 * al_wrap((d + 1)))), __th_3))
                            )(xa_obj_wasm_local_get(fx.get("tsb"), __th_2))
                    )(xa_obj_wasm_i64_const(qv, __th_1))
            )(None)
            return xa_be_wasm_q_work(rest, fx, mc, xa_be_wasm_slot_put(d, call, fx, acc))
        elif al_eq(op, sym("vset")):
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
                                                    xa_obj_wasm_call(xa_be_wasm_fidx("rt_rem_slot", mc), __th_5)
                                            )(xa_be_wasm_slot_get(al_wrap((d + 1)), fx, __th_4))
                                    )(xa_obj_wasm_op(124, __th_3))
                            )(xa_obj_wasm_i64_const(al_wrap((11 + al_wrap((8 * qv)))), __th_2))
                    )(xa_be_wasm_slot_get(d, fx, __th_1))
            )(acc)
            return xa_be_wasm_q_work(rest, fx, mc, a1)
        elif (d >= fx.get("N")):
            raise RuntimeError("unsupported on wasm32: quoted literal exceeds startup shadow slots")
        elif (pairp(qv) and al_eq(head(qv), sym("__xa_vec_lit"))):
            if (not al_truthy(xa_air_proper_list_p(tail(qv)))):
                raise RuntimeError("Malformed vector literal: improper argument list")
            else:
                n = xa_list_len(tail(qv))
                if (n >= 32):
                    if (al_wrap((d + 1)) >= fx.get("N")):
                        raise RuntimeError("unsupported on wasm32: quoted vector exceeds startup shadow slots")
                    else:
                        alloc = (
                            lambda __th_1:
                                (
                                    lambda __th_2:
                                        xa_obj_wasm_call(xa_be_wasm_fidx("rt_w2p_alloc_vec_nil", mc), __th_2)
                                )(xa_obj_wasm_i64_const(n, __th_1))
                        )(None)
                        a1 = xa_be_wasm_slot_put(d, alloc, fx, acc)
                        return xa_be_wasm_q_work(xa_be_wasm_q_vec_fill(reverse(tail(qv)), d, al_wrap((n - 1)), rest), fx, mc, a1)
                elif (al_wrap((d + n)) >= fx.get("N")):
                    raise RuntimeError("unsupported on wasm32: quoted vector exceeds startup shadow slots")
                else:
                    return xa_be_wasm_q_work(xa_be_wasm_q_vector(reverse(tail(qv)), al_wrap((d + n)), cons([sym("vec"), d, n], rest)), fx, mc, acc)
        elif (pairp(qv) and al_eq(head(qv), sym("__xa_map_lit"))):
            return xa_be_wasm_q_work(cons([sym("visit"), al_wrap((d + 1)), tail(qv)], cons([sym("map"), d, None], rest)), fx, mc, acc)
        elif pairp(qv):
            sp = xa_qpair_split(qv, None)
            return xa_be_wasm_q_work(cons([sym("visit"), d, tail(sp)], xa_be_wasm_q_pairs(reverse(head(sp)), d, rest)), fx, mc, acc)
        else:
            r = xa_be_wasm_q_atom(qv, mc)
            return xa_be_wasm_q_work(rest, fx, tail(r), xa_be_wasm_slot_put(d, head(r), fx, acc))

# Build a quoted value into one slot, using higher slots as rooted scratch.
def xa_be_wasm_qbuild(qv, d, fx, mc, acc):
    return xa_be_wasm_q_work([[sym("visit"), d, qv]], fx, mc, acc)

# Emit construction of every quoted aggregate into its xq_N slot.
def xa_be_wasm_init_quotes(quos, fx, mc, acc):
    if (quos is None):
        return cons(acc, mc)
    else:
        ent = head(quos)
        r = xa_be_wasm_qbuild(tail(ent), 0, fx, mc, acc)
        lbl = xa_obj_sym("xq_", head(ent), tail(r).get("cmod"))
        a1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (lambda __th_3: xa_obj_wasm_mem(55, 3, 0, __th_3))(xa_be_wasm_slot_get(0, fx, __th_2))
                )(xa_be_wasm_addr32(lbl, 0, __th_1))
        )(head(r))
        return xa_be_wasm_init_quotes(tail(quos), fx, tail(r), a1)

# Generate the one-time runtime initializer (TC, shadow stack, heap via rt_init_main_tc with the --gc-size nursery
# recorded in mc, program init).
def xa_be_wasm_gen_rt_init(mc):
    tc = xa_be_wasm_tc_base()
    a = xa_be_wasm_asm(None, gget(xa_be_wasm_g_inited()), i32(2), op(78), if_(64), ret(), end(), gget(xa_be_wasm_g_inited()), if_(64), xa_be_wasm_exit_throw(mc), end(), i32(1), gset(xa_be_wasm_g_inited()), i64(1152921504606846980), gset(xa_be_wasm_g_leaf_err()), xa_be_wasm_init_try(mc), i32(tc), i64(tc), mem(55, 3, 0), i32((tc + 504)), i64((12288 if al_truthy(mc.get("mcu-nogc")) else 266240)), mem(55, 3, 0), xa_be_wasm_init_sync_memlim(mc), xa_be_wasm_addr32("rt_wasm_mm_brk", 0), xa_be_wasm_addr64("rt_wasm_mmap_base", 0), mem(55, 3, 0), xa_be_wasm_init_ffi_arena(mc), i64(xa_be_wasm_shadow_hi(mc)), gset(xa_be_wasm_g_ssp()), i64(0), gset(xa_be_wasm_g_fp()), i64(0), i64(0), i64(xa_be_wasm_mg(mc, "nursery")), call_fn("rt_init_main_tc", mc), xa_be_wasm_init_call_prog(mc), xa_be_wasm_init_gc_stress(mc), i32(2), gset(xa_be_wasm_g_inited()), i64(0), gset(xa_be_wasm_g_leaf_err()), xa_be_wasm_init_catch(mc))
    return ["__wasm_rt_init", None, None, None, a]

# Pre-initialize old-gen during startup only when `alien_wasm_gc_stress(1)` is armed before init.
# local
def xa_be_wasm_init_gc_stress(mc, acc):
    if (al_truthy(mc.get("caps").get("uses-heap")) and
        (not (xa_be_wasm_fn_info("rt_gc_run", mc) is None))):
        return xa_be_wasm_asm(acc, gget(xa_be_wasm_g_gc_stress()), if_(64), call_fn("rt_gc_run", mc), end())
    else:
        return acc

# Emit `call xa_init_program` only when the program actually has startup symbols, BigInts, quotes, or top-level forms.
def xa_be_wasm_init_call_prog(mc, acc):
    if al_truthy(mc.get("has-init")):
        return xa_obj_wasm_call(xa_be_wasm_fidx("xa_init_program", mc), acc)
    else:
        return acc

# Open the try of the runtime initializer (nothing under --wasm-no-eh, where a failed init traps with $inited at 1).
def xa_be_wasm_init_try(mc, acc):
    if al_truthy(xa_be_wasm_o(mc, "no-eh")):
        return acc
    else:
        return xa_obj_wasm_try(64, acc)

# Close the initializer try: a host exception marks initialization failed (-1) and propagates.
def xa_be_wasm_init_catch(mc, acc):
    if al_truthy(xa_be_wasm_o(mc, "no-eh")):
        return acc
    else:
        return xa_be_wasm_asm(acc, catch_all(), i32(-1), gset(xa_be_wasm_g_inited()), rethrow(0), end())

# Enter wasm from the host: refresh the linear-memory bounds-check globals after any host memory.grow(); when the
# in-wasm flag is still set, an uncatchable trap killed the previous activation, so rt_wasm_reset_state recovers its
# shadow stack, arenas and FFI buffers first; then mark wasm code as running.
def xa_be_wasm_enter(mc, acc):
    return xa_be_wasm_asm(acc, call_fn("rt_wasm_sync_memlim", mc), gget(xa_be_wasm_g_act()), if_(64), call_fn("rt_wasm_reset_state", mc), end(), i32(1), gset(xa_be_wasm_g_act()))

# Leave wasm for the host: clear the in-wasm flag.
def xa_be_wasm_leave(acc):
    return xa_obj_wasm_global_set(xa_be_wasm_g_act(), xa_obj_wasm_i32_const(0, acc))

# Restore the state xa-be-wasm-save-state stored at sv (stack-neutral, so a pending result stays on the stack).
def xa_be_wasm_restore_state(sv, mc, acc):
    return xa_be_wasm_asm(acc, lget(sv), lget(al_wrap((sv + 1))), lget(al_wrap((sv + 2))), lget(al_wrap((sv + 3))), lget(al_wrap((sv + 4))), lget(al_wrap((sv + 5))), call_fn("rt_wasm_restore_state", mc))

# Wasm valtypes of the six saved-state locals of an export-c wrapper or the entry point.
def xa_be_wasm_state_locals():
    return [126, 126, 126, 126, 126, 126]

# Generate the standalone entry: init + entry function, exit code from a fixnum result, exit-tag catch. Like an
# export-c wrapper it follows the activation protocol, so exports called later start from clean state even after
# the program exited through the exit tag, a host exception (catch_all) or an uncatchable trap.
def xa_be_wasm_gen_main(entry, mc):
    scr = xa_be_wasm_scratch(mc)
    wasi = mc.get("wasi")
    sv = (2 if al_truthy(wasi) else 1)
    einfo = (None if (entry is None) else xa_be_wasm_fn_info(entry, mc))
    _ = (
        raise_err(("unsupported on wasm32: entry function requires arguments: " + entry))
        if (pairp(einfo) and pairp(nth(1, einfo)))
        else True
    )
    call_entry = (xa_obj_wasm_i64_const(7, None) if (einfo is None) else (xa_obj_wasm_i64_const(7, xa_obj_wasm_call(nth(0, einfo), None)) if (xa_be_wasm_info_rvt(einfo) is None) else xa_be_wasm_conv(
        xa_be_wasm_info_rvt(einfo),
        126,
        xa_be_wasm_call_legacy(einfo, xa_obj_wasm_call(nth(0, einfo), None))
    )))
    body = xa_be_wasm_asm(None, call_fn("__wasm_rt_init", mc), xa_be_wasm_acc_append(call_entry), ltee(0), i64(7), op(131), op(80), if_(127), lget(0), i64(3), op(135), op(167), else_(), i32(0), end())
    dflt = xa_be_wasm_asm(None, i32((scr + 8)), mem(40, 2, 0))
    a0 = xa_be_wasm_helper_guard(sv, 127, body, dflt, mc)
    if al_truthy(wasi):
        return [
            "_start",
            None,
            None,
            xa_append_fast([126, 127], xa_be_wasm_state_locals()),
            xa_be_wasm_asm(a0, ltee(1), if_(64), lget(1), call_fn("wasi_proc_exit", mc), end())
        ]
    else:
        return ["main", None, [127], cons(126, xa_be_wasm_state_locals()), a0]

# Runtime routine converting an FFI parameter of type ty (wasm valtype already on stack) into a val; a bool keeps only
# its C ABI low byte (as the native movzbq / ldrb loads do), so dirty upper bits never read as true.
def xa_be_wasm_ffi_in(ty, mc, acc):
    s = str(ty)
    return xa_be_wasm_str_case(s, "i64"("int")(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_i64_to_val", mc), acc)), "u64"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_u64_to_val", mc), acc)), "i32"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_i64_to_val", mc), cons(172, acc))), "u32"("c-ptr")(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_u64_to_val", mc), cons(173, acc))), "bool"(xa_be_wasm_asm(acc, i32(255), cons(113), cons(173), call_fn("rt_ffi_bool_to_val", mc))), "f64"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_box_f64", mc), acc)), "f32"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_box_f64", mc), cons(187, acc))), "c-str"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_cstr_to_val", mc), cons(173, acc))), else_(raise_err(("unsupported on wasm32: export-c parameter type " + s))))

# Convert the val on the stack to an FFI result of type ty (wasm valtype), or drop for void.
def xa_be_wasm_ffi_out(ty, mc, acc):
    s = str(ty)
    return xa_be_wasm_str_case(s, "i64"("int")(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_i64", mc), acc)), "u64"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_u64", mc), acc)), "i32"(cons(167, xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_i32", mc), acc))), "u32"("c-ptr")(cons(167, xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_u32", mc), acc))), "bool"(cons(167, xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_bool", mc), acc))), "f64"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_f64", mc), acc)), "f32"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_f32", mc), acc)), "void"(xa_obj_wasm_drop(acc)), "c-str"(raise_err("unsupported on wasm32: export-c returning c-str (moving-heap pointers never cross wasm exports)")), else_(raise_err(("unsupported on wasm32: export-c result type " + s))))

# Error sentinel value of an FFI result valtype for export-c error returns.
def xa_be_wasm_ffi_err_val(ty, on_err, acc):
    vt = xa_be_wasm_ffi_vt(ty)
    s = str(ty)
    v = (0 if (on_err is None) else on_err)
    if al_equal(s, "void"):
        return acc
    elif al_num_eq(vt, 126):
        return xa_obj_wasm_i64_const(v, acc)
    elif al_num_eq(vt, 124):
        return xa_obj_wasm_f64_const_bits(0, acc)
    elif al_num_eq(vt, 125):
        return xa_obj_wasm_f32_const_bits(0, acc)
    else:
        return xa_obj_wasm_i32_const(v, acc)

# Zero/sentinel value of an FFI result valtype for error returns.
def xa_be_wasm_ffi_zero(ty, acc):
    return xa_be_wasm_ffi_err_val(ty, 0, acc)

# Push frame slots 0..n-1.
def xa_be_wasm_push_slots(i, n, fx, acc):
    if (i >= n):
        return acc
    else:
        return xa_be_wasm_push_slots(al_wrap((i + 1)), n, fx, xa_be_wasm_slot_get(i, fx, acc))

# Generate one export-c wrapper: recover from a trapped previous activation, init, marshal params into GC slots, call,
# marshal the result. Every exit (return, the exit tag of an Alien error, or a host exception through catch_all)
# restores the entry shadow stack, arena depth, FFI cleanup list and c-str scratch top, so a failed call leaks nothing.
def xa_be_wasm_gen_export(d, mc):
    csym = xa_ffi_exp_c_sym(d)
    afn = xa_ffi_exp_alien_fn(d)
    ps = xa_ffi_exp_params(d)
    ret = xa_ffi_exp_ret(d)
    np = xa_list_len(ps)
    pvts = xa_be_wasm_ffi_pvts(ps, None)
    nwp = xa_list_len(pvts)
    rvt = (None if al_equal(str(ret), "void") else xa_be_wasm_ffi_vt(ret))
    info = xa_be_wasm_fn_info(afn, mc)
    _ = (raise_err(("xa-be-wasm: export-c target not found: " + str(afn))) if (info is None) else True)
    if (al_truthy(xa_be_wasm_o(mc, "no-eh")) and
        al_truthy((
            lambda imps, caps, nogc:
                (
                    (
                        (
                            (
                                (xa_be_wasm_mcu_marshals_nogc_p(nogc, mc) if (not (nogc.get(str(afn)) is None)) else None)
                                if (caps.get("uses-ffi-cleanup") is None)
                                else None
                            )
                            if (caps.get("uses-arena") is None)
                            else None
                        )
                        if (caps.get("uses-heap") is None)
                        else None
                    )
                    if ((imps is None) or al_num_eq(al_len(imps), 0))
                    else None
                )
        )(mc.get("imports"), mc.get("caps"), mc.get("nogc"))) and
        al_truthy(xa_be_wasm_exp_nogc_int_p(d))):
        return xa_be_wasm_gen_export_mcu(csym, pvts, rvt, ps, info, ret, mc)
    else:
        fx = map_put(xa_be_wasm_gen_fx(nwp, (np if (np > 0) else 1)), "has-hnd", True)
        sv = al_wrap((nwp + 13))
        bt = (64 if (rvt is None) else rvt)
        call = (
            lambda a:
                (
                    xa_obj_wasm_i64_const(7, a)
                    if (xa_be_wasm_info_rvt(info) is None)
                    else xa_be_wasm_conv(xa_be_wasm_info_rvt(info), 126, xa_be_wasm_call_legacy(info, a))
                )
        )(xa_obj_wasm_call(nth(0, info), xa_be_wasm_push_slots(0, np, fx, None)))
        body = xa_be_wasm_asm(None, call_fn("__wasm_rt_init", mc), i32((xa_be_wasm_scratch(mc) + 24)), i32(0), mem(54, 2, 0), i32(xa_be_wasm_lasterr(mc)), i32(0), mem(58, 0, 0), i32(2), gset(xa_be_wasm_g_inited()), i64(0), gset(xa_be_wasm_g_leaf_err()), xa_be_wasm_pro(fx, mc), xa_be_wasm_exp_params(ps, 0, fx, mc), xa_be_wasm_acc_append(call), xa_be_wasm_ffi_out(ret, mc))
        a0 = xa_be_wasm_helper_guard(sv, bt, body, xa_be_wasm_ffi_err_val(ret, xa_ffi_exp_on_error(d), None), mc)
        return [
            csym,
            pvts,
            (None if (rvt is None) else [rvt]),
            xa_append_fast(xa_be_wasm_gen_locals(), xa_be_wasm_state_locals()),
            a0
        ]

# Opt-in embedded option k of the module context: the --wasm-* map the CLI stores in target descriptor slot 8
# ("no-eh", "no-simd", "no-tail-call", "compact", "strip", "min-pages", "max-pages", "import-memory"); nil when unset.
def xa_be_wasm_o(mc, k):
    o = mc.get("wo")
    if (o is None):
        return None
    else:
        return o.get(k)

# Wrap a host helper body under the activation protocol of export-c wrappers: recover a trapped previous activation,
# save the state into the six locals from sv, run the reversed fragment body (leaving a bt-typed value) inside try,
# yield the reversed fragment dflt on the exit tag, and restore the state on every exit. Under --wasm-no-eh the body
# runs without try: an Alien error traps and the next host entry recovers through the in-wasm flag, but a host
# exception thrown out of an extern-c import leaves its import record, so the host must call alien_wasm_reset() at
# top level before reusing the instance (without catch_all that state looks like a legitimate reentrant call).
def xa_be_wasm_helper_guard(sv, bt, body, dflt, mc):
    if al_truthy(xa_be_wasm_o(mc, "no-eh")):
        return xa_be_wasm_asm(None, xa_be_wasm_enter(mc), xa_be_wasm_save_state(sv, mc), xa_be_wasm_acc_append(body), xa_be_wasm_restore_state(sv, mc), xa_be_wasm_leave())
    else:
        return xa_be_wasm_asm(None, xa_be_wasm_enter(mc), xa_be_wasm_save_state(sv, mc), try_(bt), xa_be_wasm_acc_append(body), catch(xa_be_wasm_exit_tag()), xa_be_wasm_poison_busy_handles(mc), xa_be_wasm_acc_append(dflt), catch_all(), xa_be_wasm_poison_busy_handles(mc), xa_be_wasm_restore_state(sv, mc), xa_be_wasm_leave(), rethrow(0), end(), xa_be_wasm_restore_state(sv, mc), xa_be_wasm_leave())

# Leave through the exit tag, or trap with `unreachable` under --wasm-no-eh (which emits no exception handling).
def xa_be_wasm_exit_throw(mc, acc):
    if al_truthy(xa_be_wasm_o(mc, "no-eh")):
        return xa_obj_wasm_unreachable(acc)
    else:
        return xa_obj_wasm_throw(xa_be_wasm_exit_tag(), acc)

# Generate the host helper exports (allocator, prefixed lifecycle, last error, output capture, exit code, and the
# alien_wasm_reset recovery call). The helpers that run wasm code follow the export-c activation protocol.
def xa_be_wasm_gen_helpers(mc, lib_pfx):
    scr = xa_be_wasm_scratch(mc)
    init = xa_be_wasm_fidx("__wasm_rt_init", mc)
    pfx = (lib_pfx if stringp(lib_pfx) else "")
    mcu = mc.get("mcu-nogc")
    return [
        (
            ["alien_wasm_alloc", [127], [127], None, xa_obj_wasm_i32_const(0, None)]
            if al_truthy(mcu)
            else [
                "alien_wasm_alloc",
                [127],
                [127],
                xa_be_wasm_state_locals(),
                xa_be_wasm_helper_guard(1, 127, xa_be_wasm_asm(None, call(init), lget(0), op(173), call_fn("rt_wasm_ffi_alloc", mc), op(167)), xa_obj_wasm_i32_const(0, None), mc)
            ]
        ),
        (
            ["alien_wasm_free", [127, 127], None, None, None]
            if al_truthy(mcu)
            else [
                "alien_wasm_free",
                [127, 127],
                None,
                xa_be_wasm_state_locals(),
                xa_be_wasm_helper_guard(2, 64, xa_be_wasm_asm(None, call(init), lget(0), op(173), lget(1), op(173), call_fn("rt_wasm_ffi_free", mc)), None, mc)
            ]
        ),
        [
            "alien_wasm_reset",
            None,
            None,
            None,
            xa_be_wasm_asm(None, i64(0), gset(xa_be_wasm_g_imp_rec()), call_fn("rt_wasm_reset_state", mc))
        ],
        [(pfx + "alien_abi_version"), None, [127], None, xa_obj_wasm_i32_const(1, None)],
        [(pfx + "alien_last_error"), None, [127], None, xa_be_wasm_last_error_body(mc)],
        [
            "alien_wasm_gc_stress",
            [127],
            None,
            None,
            xa_obj_wasm_global_set(xa_be_wasm_g_gc_stress(), xa_obj_wasm_local_get(0, None))
        ],
        [
            "alien_wasm_gc_stress_count",
            None,
            [126],
            None,
            xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress_count(), None)
        ],
        ["alien_out_ptr", None, [127], None, xa_obj_wasm_i32_const(xa_be_wasm_outbuf(mc), None)],
        ["alien_out_len", None, [127], None, xa_obj_wasm_mem(40, 2, 0, xa_obj_wasm_i32_const(scr, None))],
        ["alien_out_reset", None, None, None, xa_be_wasm_asm(None, i32(scr), i32(0), mem(54, 2, 0))],
        [
            "alien_exit_code",
            None,
            [127],
            None,
            xa_obj_wasm_mem(40, 2, 0, xa_obj_wasm_i32_const((scr + 8), None))
        ],
        (
            [
                (pfx + "alien_lib_init"),
                None,
                [127],
                None,
                xa_be_wasm_asm(None, xa_be_wasm_enter(mc), call(init), xa_be_wasm_leave(), i32(0))
            ]
            if (al_truthy(mcu) and al_truthy(xa_be_wasm_o(mc, "no-eh")))
            else [
                (pfx + "alien_lib_init"),
                None,
                [127],
                xa_be_wasm_state_locals(),
                xa_be_wasm_helper_guard(0, 127, xa_be_wasm_asm(None, call(init), i32(0)), xa_obj_wasm_i32_const(-1, None), mc)
            ]
        ),
        [(pfx + "alien_lib_thread_detach"), None, [127], None, xa_obj_wasm_i32_const(0, None)],
        [(pfx + "alien_lib_shutdown"), None, [127], None, xa_obj_wasm_i32_const(0, None)]
    ]

# Pass 1: assign addresses to every data label (quad 8, ascii len, zero-bytes n, align8/16).
def xa_be_wasm_data_pass1(ins, pos, amap):
    if (ins is None):
        return cons(pos, amap)
    else:
        x = head(ins)
        op = head(x)
        if al_num_eq(op, 0):
            return xa_be_wasm_data_pass1(tail(ins), pos, map_put(amap, nth(1, x), pos))
        elif (al_num_eq(op, 46) or al_num_eq(op, 47)):
            return xa_be_wasm_data_pass1(tail(ins), al_wrap((pos + 8)), amap)
        elif al_num_eq(op, 48):
            return xa_be_wasm_data_pass1(tail(ins), al_wrap((pos + al_len(nth(1, x)))), amap)
        elif al_num_eq(op, 49):
            return xa_be_wasm_data_pass1(tail(ins), al_wrap((pos + nth(1, x))), amap)
        elif al_num_eq(op, 50):
            return xa_be_wasm_data_pass1(tail(ins), xa_be_wasm_align(pos, 8), amap)
        elif al_num_eq(op, 51):
            return xa_be_wasm_data_pass1(tail(ins), xa_be_wasm_align(pos, 16), amap)
        else:
            raise RuntimeError(("xa-be-wasm: unsupported data IR op " + str(op)))

# Pass 2: emit data bytes (reversed) resolving quad-labels to addresses or closure-thunk table slots.
def xa_be_wasm_data_pass2(ins, pos, amap, mc, acc):
    if (ins is None):
        return cons(acc, mc)
    else:
        x = head(ins)
        op = head(x)
        if al_num_eq(op, 0):
            return xa_be_wasm_data_pass2(tail(ins), pos, amap, mc, acc)
        elif al_num_eq(op, 46):
            return xa_be_wasm_data_pass2(tail(ins), al_wrap((pos + 8)), amap, mc, xa_obj_wasm_le((nth(1, x) % 18446744073709551616), 8, acc))
        elif al_num_eq(op, 47):
            lbl = nth(1, x)
            fnm = xa_be_wasm_code_lbl_name(lbl, mc)
            if (not (fnm is None)):
                sr = xa_be_wasm_thunk_slot(fnm, mc)
                return xa_be_wasm_data_pass2(tail(ins), al_wrap((pos + 8)), amap, tail(sr), xa_obj_wasm_le(head(sr), 8, acc))
            else:
                a = amap.get(lbl)
                if (a is None):
                    raise RuntimeError(("xa-be-wasm: unresolved data label " + str(lbl)))
                else:
                    return xa_be_wasm_data_pass2(tail(ins), al_wrap((pos + 8)), amap, mc, xa_obj_wasm_le(a, 8, acc))
        elif al_num_eq(op, 48):
            return xa_be_wasm_data_pass2(tail(ins), al_wrap((pos + al_len(nth(1, x)))), amap, mc, xa_obj_wasm_str_bytes(nth(1, x), 0, al_len(nth(1, x)), acc))
        elif al_num_eq(op, 49):
            return xa_be_wasm_data_pass2(tail(ins), al_wrap((pos + nth(1, x))), amap, mc, xa_be_wasm_repeat(0, nth(1, x), acc))
        elif al_num_eq(op, 50):
            np = xa_be_wasm_align(pos, 8)
            return xa_be_wasm_data_pass2(tail(ins), np, amap, mc, xa_be_wasm_repeat(0, al_wrap((np - pos)), acc))
        elif al_num_eq(op, 51):
            np = xa_be_wasm_align(pos, 16)
            return xa_be_wasm_data_pass2(tail(ins), np, amap, mc, xa_be_wasm_repeat(0, al_wrap((np - pos)), acc))
        else:
            raise RuntimeError(("xa-be-wasm: unsupported data IR op " + str(op)))

# Split zero-initialized memory into active segments without exceeding V8's 100,000-segment limit.
def xa_be_wasm_segments(bs, pos):
    return xa_be_wasm_segments_loop(bs, pos, None, 0, 0, 100000, None)

# Skip zero runs of 16+ bytes while reserving one segment for the remaining payload.
# Sixteen pays for the new offset/length header and avoids splitting common qword padding.
def xa_be_wasm_segments_loop(bs, pos, cur, cur_start, zrun, remaining, acc):
    if (bs is None):
        return reverse((acc if (cur is None) else cons([cur_start, reverse(xa_be_wasm_drop_n(cur, zrun))], acc)))
    elif al_num_eq(head(bs), 0):
        if (cur is None):
            return xa_be_wasm_segments_loop(tail(bs), al_wrap((pos + 1)), None, cur_start, 0, remaining, acc)
        elif ((remaining > 1) and (al_wrap((zrun + 1)) >= 16)):
            return xa_be_wasm_segments_loop(tail(bs), al_wrap((pos + 1)), None, 0, 0, al_wrap((remaining - 1)), cons([cur_start, reverse(xa_be_wasm_drop_n(cur, zrun))], acc))
        else:
            return xa_be_wasm_segments_loop(tail(bs), al_wrap((pos + 1)), cons(0, cur), cur_start, al_wrap((zrun + 1)), remaining, acc)
    else:
        if (cur is None):
            return xa_be_wasm_segments_loop(tail(bs), al_wrap((pos + 1)), [head(bs)], pos, 0, remaining, acc)
        else:
            return xa_be_wasm_segments_loop(tail(bs), al_wrap((pos + 1)), cons(head(bs), cur), cur_start, 0, remaining, acc)

# Drop the first n elements of a list.
def xa_be_wasm_drop_n(xs, n):
    if ((n <= 0) or (xs is None)):
        return xs
    else:
        return xa_be_wasm_drop_n(tail(xs), al_wrap((n - 1)))

# Wasm-specific static cells appended to the data image (lazy CRC32C BSS table, static `t` symbol, allocator heads,
# tail-call handoff buffer, and the messages of the frameless fatal-error stubs).
def xa_be_wasm_own_data():
    return [
        [50],
        [0, "rt_wasm_crc32c_init"],
        [46, 0],
        [0, "rt_wasm_crc32c_tab"],
        [49, 4096],
        [0, "rt_wasm_sp_nl"],
        [48, " \n"],
        [50],
        [0, "rt_wasm_static_str_t"],
        [46, 6160],
        [46, 1],
        [48, "t"],
        [49, 7],
        [0, "rt_wasm_static_sym_t"],
        [46, 8216],
        [46, 0],
        [46, 3928219553431546053],
        [46, 0],
        [50],
        [0, "rt_wasm_mm_free"],
        [46, 0],
        [0, "rt_wasm_mm_brk"],
        [46, 0],
        [0, "rt_wasm_ffi_extent"],
        [46, 0],
        [0, "rt_wasm_ffi_free_head"],
        [46, 0],
        [0, "rt_wasm_tail_argv"],
        [49, 8192],
        [0, "rt_wasm_msg_oob"],
        [48, xa_be_wasm_msg_oob()],
        [0, "rt_wasm_msg_stk"],
        [48, xa_be_wasm_msg_stk()],
        [0, "rt_wasm_msg_i64ovf"],
        [48, xa_be_wasm_msg_i64ovf()],
        [49, 1],
        [50],
        [0, "rt_wasm_image_end"]
    ]

# Collect the label set defined by a normalized data IR list.
def xa_be_wasm_data_lbls(ins, m):
    if (ins is None):
        return m
    else:
        return xa_be_wasm_data_lbls(tail(ins), (map_put(m, nth(1, head(ins)), True) if al_num_eq(head(head(ins)), 0) else m))

# Register AIR callables, enabling native fixed multi-results only for user code.
def xa_be_wasm_reg_air(fns, idx, mc, user_p):
    if (fns is None):
        return cons(mc, idx)
    else:
        f = head(fns)
        rets = xa_air_fn_rets(f)
        var_p = xa_air_v_has_attr_p(xa_air_fn_attrs(f), "var-results")
        rec = [
            idx,
            xa_be_wasm_ptypes(xa_air_fn_params(f), None),
            rets,
            var_p,
            (
                (
                    (
                        (
                            xa_be_wasm_native_rets_p(xa_air_fn_blocks(f), 0, xa_list_len(rets))
                            if (xa_list_len(rets) <= 8)
                            else None
                        )
                        if pairp(tail(rets))
                        else None
                    )
                    if (not al_truthy(var_p))
                    else None
                )
                if al_truthy(user_p)
                else None
            )
        ]
        return xa_be_wasm_reg_air(tail(fns), al_wrap((idx + 1)), map_put(mc, "fns", map_put(mc.get("fns"), xa_air_fn_name(f), rec)), user_p)

# AIR parameter type names of a parameter list.
def xa_be_wasm_ptypes(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_be_wasm_ptypes(tail(ps), cons(xa_be_wasm_tyname(xa_air_v_param_type(head(ps))), acc))

# Register named callables with explicit records (name air-params air-rets) at consecutive indices.
def xa_be_wasm_reg_named(specs, idx, mc):
    if (specs is None):
        return cons(mc, idx)
    else:
        s = head(specs)
        return xa_be_wasm_reg_named(tail(specs), al_wrap((idx + 1)), map_put(mc, "fns", map_put(mc.get("fns"), nth(0, s), [idx, nth(1, s), nth(2, s), None])))

# Label -> AIR name map from a fn-lbl-map (flbl and clbl both resolve to the function).
def xa_be_wasm_lbl_map(flm, ks, m):
    if (ks is None):
        return m
    else:
        h = flm.get(head(ks))
        return xa_be_wasm_lbl_map(flm, tail(ks), (m if (h is None) else map_put(m, nth(0, h), head(ks))))

# Add identity label entries for a runtime label map (routine name -> label).
def xa_be_wasm_rt_lbl_map(rlm, ks, m):
    if (ks is None):
        return m
    else:
        l = rlm.get(head(ks))
        return xa_be_wasm_rt_lbl_map(rlm, tail(ks), (map_put(m, l, head(ks)) if stringp(l) else m))

# Extern-c imports: (list import-entries imports-map) with entries (module field pvts rvts).
def xa_be_wasm_ext_imports(exts, idx, ents, m):
    if (exts is None):
        return [reverse(ents), m, idx]
    else:
        d = head(exts)
        sym_2 = xa_ffi_ext_c_sym(d)
        pvts = xa_be_wasm_ffi_pvts(xa_ffi_ext_params(d), None)
        rt = xa_ffi_ext_ret(d)
        rvt = (None if al_equal(str(rt), "void") else xa_be_wasm_ffi_vt(rt))
        signed = (al_equal(str(rt), "i32") or al_equal(str(rt), "int"))
        if (not (m.get(sym_2) is None)):
            return xa_be_wasm_ext_imports(tail(exts), idx, ents, m)
        else:
            return xa_be_wasm_ext_imports(tail(exts), al_wrap((idx + 1)), cons(["env", sym_2, pvts, (None if (rvt is None) else [rvt])], ents), map_put(m, sym_2, [idx, pvts, rvt, signed]))

# Intern a function type (params . results) returning (typeidx . mc).
def xa_be_wasm_type_idx(pv, rv, mc):
    key = format_sexp(cons(pv, rv))
    hit = mc.get("types").get(key)
    if (not (hit is None)):
        return cons(hit, mc)
    else:
        k = mc.get("ntypes")
        return cons(
            k,
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    xa_be_wasm_mput("typelist", cons([pv, rv], mc.get("typelist")), __th_3)
                            )(xa_be_wasm_mput("ntypes", al_wrap((k + 1)), __th_2))
                    )(xa_be_wasm_mput("types", map_put(mc.get("types"), key, k), __th_1))
            )(mc)
        )

# Build an inverse map `new-idx -> debug-name` for all surviving functions in `remap`.
def xa_be_wasm_name_by_new(names, i, remap, m):
    if (names is None):
        return m
    elif (remap.get(i) is None):
        return xa_be_wasm_name_by_new(tail(names), al_wrap((i + 1)), remap, m)
    else:
        return xa_be_wasm_name_by_new(tail(names), al_wrap((i + 1)), remap, map_put(m, remap.get(i), xa_be_wasm_debug_name(head(names))))

# Collect debug names in consecutive new-index order `i .. n-1` from `nmap`.
def xa_be_wasm_names_in_order(i, n, nmap, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_be_wasm_names_in_order(al_wrap((i + 1)), n, nmap, cons(nmap.get(i), acc))

# Keep the names of the functions that survive xa-obj-wasm-pp-shake in their final (new) index order.
def xa_be_wasm_keep_names(names, i, remap, acc):
    nmap = xa_be_wasm_name_by_new(names, i, remap, {})
    return xa_be_wasm_names_in_order(0, al_len(nmap), nmap, None)

# Name-section name of a function: closure-entry thunks (`__thunk_<f>`, one argument-unpacking trampoline per
# closure-callable function) stay unnamed, since the next stack frame already names their callee.
def xa_be_wasm_debug_name(nm):
    if (stringp(nm) and (al_len(nm) > 8) and al_equal(al_sub(nm, 0, 8), "__thunk_")):
        return None
    else:
        return nm

# Renumber function export entries (name kind index) through remap.
def xa_be_wasm_remap_exports(es, remap, acc):
    if (es is None):
        return reverse(acc)
    elif al_num_eq(nth(1, head(es)), 0):
        return xa_be_wasm_remap_exports(tail(es), remap, cons([nth(0, head(es)), 0, remap.get(nth(2, head(es)))], acc))
    else:
        return xa_be_wasm_remap_exports(tail(es), remap, cons(head(es), acc))

# Renumber a list of function indices through remap.
def xa_be_wasm_remap_idxs(xs, remap, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_be_wasm_remap_idxs(tail(xs), remap, cons(remap.get(head(xs)), acc))

# Function indices of the function exports (name kind index).
def xa_be_wasm_export_fidxs(es, acc):
    if (es is None):
        return acc
    elif al_num_eq(nth(1, head(es)), 0):
        return xa_be_wasm_export_fidxs(tail(es), cons(nth(2, head(es)), acc))
    else:
        return xa_be_wasm_export_fidxs(tail(es), acc)

# Build thunk records for every allocated closure slot (slot order 1..n).
def xa_be_wasm_thunk_recs(ord, mc, acc):
    if (ord is None):
        return acc
    else:
        nm = head(ord)
        locals = (xa_be_wasm_gen_locals() if al_truthy(xa_be_wasm_variadic_p(nm, mc)) else None)
        return xa_be_wasm_thunk_recs(tail(ord), mc, cons([("__thunk_" + nm), [126, 127, 127], [126], locals, xa_be_wasm_thunk_body(nm, mc)], acc))

# Stub records from stub specs (dead stubs with unrooted deps use a placeholder; `xa-be-wasm-verify-live-stubs` fails closed if reachable).
def xa_be_wasm_stub_recs(specs, mc, acc):
    if (specs is None):
        return reverse(acc)
    else:
        s = head(specs)
        nm = nth(0, s)
        b = (
            xa_be_wasm_stub_body(nm, mc)
            if (xa_be_wasm_stub_missing_dep(nm, mc) is None)
            else [None, xa_obj_wasm_unreachable(None)]
        )
        return xa_be_wasm_stub_recs(tail(specs), mc, cons([nm, nth(3, s), nth(4, s), nth(0, b), nth(1, b)], acc))

# Export entries for generated helper and entry records.
def xa_be_wasm_exports_for(names, idx, acc):
    if (names is None):
        return reverse(acc)
    else:
        return xa_be_wasm_exports_for(tail(names), al_wrap((idx + 1)), cons([head(names), 0, idx], acc))

# Record names of a record list.
def xa_be_wasm_rec_names(recs, acc):
    if (recs is None):
        return reverse(acc)
    else:
        return xa_be_wasm_rec_names(tail(recs), cons(nth(0, head(recs)), acc))

# Entry function choice (xa-cli-main, else main) among compiled user functions.
def xa_be_wasm_entry_name(mc):
    if (not (xa_be_wasm_fn_info("xa-cli-main", mc) is None)):
        return "xa-cli-main"
    elif (not (xa_be_wasm_fn_info("main", mc) is None)):
        return "main"
    else:
        return None

# Specs (name air-params air-rets) of the generated functions in emission order.
def xa_be_wasm_gen_specs(lib_p, exps):
    base = [["xa_init_program", None, None], ["__wasm_rt_init", None, None]]
    especs = xa_be_wasm_exp_specs(exps, None)
    return xa_append_fast(base, (especs if al_truthy(lib_p) else cons(["__wasm_main", None, None], especs)))

# Specs of export-c wrappers.
def xa_be_wasm_exp_specs(exps, acc):
    if (exps is None):
        return reverse(acc)
    else:
        return xa_be_wasm_exp_specs(tail(exps), cons([("__wasm_exp_" + xa_ffi_exp_c_sym(head(exps))), None, None], acc))

# Generate export-c wrapper records.
def xa_be_wasm_gen_exports(exps, mc, acc):
    if (exps is None):
        return reverse(acc)
    else:
        return xa_be_wasm_gen_exports(tail(exps), mc, cons(xa_be_wasm_gen_export(head(exps), mc), acc))

# Filter function names to those whose static closure or export-name label is referenced in `ref-lbls`.
def xa_be_wasm_used_fnclos(names, mod, ref_lbls, acc):
    if (names is None):
        return reverse(acc)
    else:
        fname = head(names)
        frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)))
        fid = head(frec)
        clbl = xa_clo_lbl_of(fid, fname, mod)
        elbl = xa_obj_sym("xen_", fid, mod)
        return xa_be_wasm_used_fnclos(tail(names), mod, ref_lbls, (
            cons(fname, acc)
            if ((not (ref_lbls.get(clbl) is None)) or (not (ref_lbls.get(elbl) is None)))
            else acc
        ))

# Collect every data label referenced by `(47 lbl)` quad-label directives in normalized data IR `ins`.
def xa_be_wasm_collect_data_refs(ins, m):
    if (ins is None):
        return m
    else:
        x = head(ins)
        return xa_be_wasm_collect_data_refs(tail(ins), (
            map_put(m, nth(1, x), True)
            if (pairp(x) and al_num_eq(head(x), 47) and stringp(nth(1, x)))
            else m
        ))

# Filter interned string entries `(sid . sval)` to those whose `xstr_<sid>` label is in `ref-lbls`.
def xa_be_wasm_used_strs(strord, mod, ref_lbls, acc):
    if (strord is None):
        return reverse(acc)
    else:
        ent = head(strord)
        lbl = xa_obj_sym("xstr_", head(ent), mod)
        return xa_be_wasm_used_strs(tail(strord), mod, ref_lbls, (cons(ent, acc) if (not (ref_lbls.get(lbl) is None)) else acc))

# Compute least-fixpoint reachability of static closures and interned strings from initial `ref` label set.
def xa_be_wasm_data_ref_fix(mod, funord, strord, ref):
    used_clos = xa_be_wasm_used_fnclos(funord, mod, ref, None)
    used_strs = xa_be_wasm_used_strs(strord, mod, ref, None)
    ref1 = xa_be_wasm_collect_data_refs(xa_norm_insts(reverse(xa_emit_data_fnclos(used_clos, mod, None))), ref)
    ref2 = xa_be_wasm_collect_data_refs(xa_norm_insts(reverse(xa_emit_data_strs(used_strs, mod, None))), ref1)
    if (al_len(ref2) > al_len(ref)):
        return xa_be_wasm_data_ref_fix(mod, funord, strord, ref2)
    else:
        return cons(used_strs, used_clos)

# Assemble pooled wasm32 user data: keeps all `xa-export-names-for` entries as roots and computes a fixpoint over
# all emitted data tables (`d0..d7`, `raw-pooled`, `exports`, `prof`, `fnclos`, `strs`) for referenced strings/closures.
def xa_be_wasm_user_data_for(mod, ref_lbls):
    rbigs = reverse(xa_cmod_xcmbigord(mod))
    rsyms = reverse(xa_cmod_xcmsymord(mod))
    d0 = xa_asm(None, label("xa_user_globals_start"))
    d1 = xa_asm(d0, label("xa_const_globals_start"))
    d2 = xa_emit_data_bigslots(rbigs, mod, d1)
    d3 = xa_emit_data_quoslots(reverse(xa_cmod_xcmquos(mod)), mod, d2)
    d4 = xa_emit_data_symslots(rsyms, mod, d3)
    d4b = xa_asm(d4, label("xa_const_globals_end"))
    d4c = xa_asm(d4b, label("xa_mut_globals_start"))
    d4d = xa_emit_data_globs(reverse(xa_cmod_xcmglobord(mod)), mod, d4c)
    d4e = xa_asm(d4d, label("xa_mut_globals_end"))
    d5 = xa_asm(d4e, label("xa_user_globals_end"))
    d6 = xa_emit_data_symstrs(rsyms, mod, d5)
    d7 = xa_emit_data_bigstrs(rbigs, mod, d6)
    raw_pooled = xa_air_pool_raw_data(xa_cmod_xcmdata(mod))
    all_exps = xa_export_names_for(mod)
    tail_rev = (
        lambda __th_1:
            (
                lambda __th_2:
                    (lambda __th_3: xa_emit_data_prof_table(mod, __th_3))(xa_emit_exports_term_onto(__th_2))
            )(xa_emit_data_exports_body(all_exps, mod, __th_1))
    )(xa_asm(None, label("xa_exports_table")))
    strord = reverse(xa_cmod_xcmstrord(mod))
    funord = xa_cmod_xcmfunord(mod)
    picked = (
        cons(strord, funord)
        if (ref_lbls is None)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_be_wasm_data_ref_fix(mod, funord, strord, __th_4)
                                )(xa_be_wasm_collect_data_refs(xa_norm_insts(reverse(tail_rev)), __th_3))
                        )(xa_be_wasm_collect_data_refs(xa_norm_insts(raw_pooled), __th_2))
                )(xa_be_wasm_collect_data_refs(xa_norm_insts(reverse(d7)), __th_1))
        )(ref_lbls)
    )
    __th_1 = d7
    __th_2 = xa_emit_data_strs(head(picked), mod, __th_1)
    __th_3 = xa_rev_prepend(raw_pooled, __th_2)
    __th_4 = xa_emit_data_fnclos(tail(picked), mod, __th_3)
    __th_5 = xa_rev_prepend(reverse(tail_rev), __th_4)
    __th_6 = reverse(__th_5)
    return xa_norm_insts(__th_6)

# Keep the public export table for label discovery; emission filters to referenced closures via xa-be-wasm-user-data-for.
def xa_be_wasm_user_data(cmod):
    return xa_be_wasm_user_data_for(cmod, None)

# Runtime `.data` forms of a wasm32 module: the portable M4b runtime data plus the PAL-only globals (perm slab head,
# library lifecycle state) that relocatable builds keep out of the static zero-libc table.
def xa_be_wasm_rt_data(bclo_refs):
    return xa_append_fast(xa_air_m4b_rt_data_opts(bclo_refs, None), xa_air_m4b_rt_data_pal())

# WASI preview1 function imports (module field params results) of a wasm32-wasi module, none for wasm32-web.
def xa_be_wasm_wasi_imports(wasi):
    if al_truthy(wasi):
        return [
            ["wasi_snapshot_preview1", "fd_write", [127, 127, 127, 127], [127]],
            ["wasi_snapshot_preview1", "fd_read", [127, 127, 127, 127], [127]],
            ["wasi_snapshot_preview1", "clock_time_get", [127, 126, 127], [127]],
            ["wasi_snapshot_preview1", "proc_exit", [127], None]
        ]
    else:
        return None

# Verify user AIR before emitting Wasm, honoring `shake-p` (nil for `--no-shake`) and `check-p` (`--verify-ir`).
# Lowering marks modules with validated extern-c imports privileged for FFI.
# !caps: (!fs-ro !exec !try)
def xa_be_wasm_compile_mod_opts_v(cmod, lmod, top_fn, fn_lbl_map, data_map, lib_p, lib_pfx, exps, exts, tgt_desc, nursery_bytes, shake_p, check_p):
    ffi_priv_p = (xa_air_v_has_attr_p(xa_air_mod_attrs(lmod), "privileged") if pairp(exts) else None)
    check = xa_air_verify_mod_opts(lmod, ffi_priv_p)
    _ = (True if al_truthy(head(check)) else raise_err(xa_air_drv_join_errs(nth(1, check), "")))
    td = tgt_desc
    wasi = xa_tgt_wasi_p(td)
    has_ffi = (al_bool((not (exps is None))) or al_bool((not (exts is None))))
    lmod1 = (
        xa_be_wasm_shake_user_lmod(lmod, cmod, top_fn, fn_lbl_map, lib_p, exps)
        if al_truthy(shake_p)
        else lmod
    )
    wl_pr = xa_be_wasm_prep_leaf_mod(lmod1, exps, td)
    lmod2 = xa_be_wasm_spec_f64_mod(xa_be_wasm_spec_print_mod(head(wl_pr), data_map), cmod, td)
    bclo_tbl = xa_air_rt_bclo_table()
    bclo_refs0 = xa_air_rt_collect_bclo_refs(lmod2, cmod)
    bclo_flbls0 = xa_be_a64_collect_bclo_flbls(bclo_refs0, bclo_tbl, None)
    bclo_flbls1 = (
        cons("rt_ffi_cbytes_to_val", bclo_flbls0)
        if al_truthy(xa_be_wasm_exps_has_ty_p(exps, "c-bytes"))
        else bclo_flbls0
    )
    bclo_flbls = (
        cons("rt_ffi_cmutbytes_to_val", bclo_flbls1)
        if al_truthy(xa_be_wasm_exps_has_ty_p(exps, "c-mut-bytes"))
        else bclo_flbls1
    )
    caps0 = xa_be_wasm_analyze_caps(lmod2, data_map, exps, exts, bclo_flbls)
    rt_chk = xa_be_wasm_build_rt_checked(
        td,
        lmod2,
        cmod,
        data_map,
        bclo_flbls,
        bclo_refs0,
        exps,
        exts,
        caps0,
        lib_p
    )
    rt_built = head(rt_chk)
    mcu_ok = tail(rt_chk)
    rfns = nth(0, rt_built)
    own_fns = nth(1, rt_built)
    rt_dm = nth(2, rt_built)
    rt_lbl_map = nth(3, rt_built)
    rt_mod_data = nth(4, rt_built)
    caps = nth(5, rt_built)
    bclo_refs1 = nth(6, rt_built)
    cmod1 = (cmod if (rt_mod_data is None) else xa_air_preintern_data_loop(rt_mod_data, cmod))
    ufns = xa_air_mod_funcs(lmod2)
    wasi_imps = xa_be_wasm_wasi_imports(wasi)
    nwi = xa_list_len(wasi_imps)
    ei = xa_be_wasm_ext_imports(exts, nwi, None, {})
    imports = xa_append_fast(wasi_imps, nth(0, ei))
    nimp = nth(2, ei)
    mc0 = (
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
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    (
                                                                                                        lambda __th_13:
                                                                                                            (
                                                                                                                lambda __th_14:
                                                                                                                    (
                                                                                                                        lambda __th_15:
                                                                                                                            (
                                                                                                                                lambda __th_16:
                                                                                                                                    (
                                                                                                                                        lambda __th_17:
                                                                                                                                            (
                                                                                                                                                lambda __th_18:
                                                                                                                                                    (
                                                                                                                                                        lambda __th_19:
                                                                                                                                                            (
                                                                                                                                                                lambda __th_20:
                                                                                                                                                                    xa_be_wasm_mput("nursery", (nursery_bytes if numberp(nursery_bytes) else 4194304), __th_20)
                                                                                                                                                            )(xa_be_wasm_mput("par-workers", xa_be_wasm_read_par_workers(), __th_19))
                                                                                                                                                    )(xa_be_wasm_mput("wleaf-map", tail(wl_pr), __th_18))
                                                                                                                                            )(xa_be_wasm_mput("mcu-nogc", mcu_ok, __th_17))
                                                                                                                                    )(xa_be_wasm_mput("wo", nth(8, td), __th_16))
                                                                                                                            )(xa_be_wasm_mput("flm-any", fn_lbl_map, __th_15))
                                                                                                                    )(xa_be_wasm_mput("typelist", [[None, None], [[126, 127, 127], [126]]], __th_14))
                                                                                                            )(xa_be_wasm_mput("ntypes", 2, __th_13))
                                                                                                    )(xa_be_wasm_mput("types", map_put(map_put({}, format_sexp(cons([126, 127, 127], [126])), 0), format_sexp(cons(None, None)), 1), __th_12))
                                                                                            )(xa_be_wasm_mput("imports", nth(1, ei), __th_11))
                                                                                    )(xa_be_wasm_mput("lib-p", lib_p, __th_10))
                                                                            )(xa_be_wasm_mput("wasi", wasi, __th_9))
                                                                    )(xa_be_wasm_mput("caps", caps, __th_8))
                                                            )(xa_be_wasm_mput("f64-lbls", {}, __th_7))
                                                    )(xa_be_wasm_mput("raw-lbls", {}, __th_6))
                                            )(xa_be_wasm_mput("nthunk", 0, __th_5))
                                    )(xa_be_wasm_mput("thunk-ord", None, __th_4))
                            )(xa_be_wasm_mput("thunks", {}, __th_3))
                    )(xa_be_wasm_mput("fns", {}, __th_2))
            )(xa_be_wasm_mput("cmod", cmod1, __th_1))
    )({})
    mc0b = (
        head(xa_be_wasm_reg_named([
            ["wasi_fd_write", None, None],
            ["wasi_fd_read", None, None],
            ["wasi_clock_time_get", None, None],
            ["wasi_proc_exit", None, None]
        ], 0, mc0))
        if al_truthy(wasi)
        else mc0
    )
    all_air_fns = xa_append_fast(ufns, xa_append_fast(rfns, own_fns))
    nogc0 = xa_be_wasm_nogc_set(all_air_fns)
    mc0c = map_put(map_put(map_put(map_put(mc0b, "nogc", nogc0), "nogrow", xa_be_wasm_nogrow_set(all_air_fns)), "nat-leaf", xa_be_wasm_nat_leaf_set(all_air_fns, nogc0)), "mvn-obs", xa_be_wasm_mvn_obs_set(all_air_fns, bclo_flbls, cmod1, fn_lbl_map, rt_lbl_map))
    stub_specs = xa_be_wasm_stub_specs()
    r0 = xa_be_wasm_reg_named(stub_specs, nimp, mc0c)
    r1 = xa_be_wasm_reg_air(ufns, tail(r0), head(r0), True)
    r2 = xa_be_wasm_reg_air(rfns, tail(r1), head(r1), None)
    r3 = xa_be_wasm_reg_air(own_fns, tail(r2), head(r2), None)
    gspecs = xa_be_wasm_gen_specs(lib_p, exps)
    r5 = xa_be_wasm_reg_named(gspecs, tail(r3), head(r3))
    helpers_n = 14
    gen_base = tail(r3)
    thunk_base = al_wrap((tail(r5) + helpers_n))
    lbl2 = xa_be_wasm_rt_lbl_map(rt_lbl_map, map_keys(rt_lbl_map), xa_be_wasm_lbl_map(fn_lbl_map, map_keys(fn_lbl_map), map_put({}, "xa_init_program", "xa_init_program")))
    rtdata0 = xa_norm_insts(xa_be_wasm_rt_data(bclo_refs1))
    dlbls = xa_be_wasm_data_lbls(xa_be_wasm_user_data(cmod1), xa_be_wasm_data_lbls(rtdata0, xa_be_wasm_data_lbls(xa_be_wasm_own_data(), {})))
    dlbls2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_be_wasm_mput("rt_wasm_ffi_limit", True, __th_4)
                            )(xa_be_wasm_mput("rt_wasm_ffi_base", True, __th_3))
                    )(xa_be_wasm_mput("rt_wasm_mmap_base", True, __th_2))
            )(xa_be_wasm_mput("rt_wasm_scratch_cells", True, __th_1))
    )(dlbls)
    mc1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_be_wasm_mput("data-lbls", dlbls2, __th_3)
                    )(xa_be_wasm_mput("lbl2name", lbl2, __th_2))
            )(xa_be_wasm_mput("noframe-nat", xa_be_wasm_noframe_nat_set(all_air_fns, nogc0, head(r5)), __th_1))
    )(head(r5))
    cu = xa_be_wasm_compile_fns_par(ufns, data_map, fn_lbl_map, None, mc1)
    cr = xa_be_wasm_compile_fns_par(rfns, rt_dm, rt_lbl_map, True, tail(cu))
    co = xa_be_wasm_compile_fns_par(own_fns, rt_dm, rt_lbl_map, True, tail(cr))
    mc2 = tail(co)
    stubs = xa_be_wasm_stub_recs(stub_specs, mc2, None)
    gi = xa_be_wasm_gen_init_program_diet(
        top_fn,
        xa_append_fast(head(cu), xa_append_fast(head(cr), head(co))),
        mc2
    )
    mc3 = tail(gi)
    rti = xa_be_wasm_gen_rt_init(mc3)
    exp_recs = xa_be_wasm_gen_exports(exps, xa_be_wasm_mput("wleaf-recs", xa_be_wasm_index_wleaf_recs(head(cu), {}), mc3), None)
    gens = (
        exp_recs
        if al_truthy(lib_p)
        else cons(xa_be_wasm_gen_main(xa_be_wasm_entry_name(mc3), mc3), exp_recs)
    )
    helpers = xa_be_wasm_gen_helpers(mc3, lib_pfx)
    _hn = (
        True
        if al_num_eq(xa_list_len(helpers), helpers_n)
        else raise_err(("xa-be-wasm: " + (str(xa_list_len(helpers)) + " host helper exports, but helpers-n reserves " + str(helpers_n))))
    )
    pre_recs = xa_append_fast(
        stubs,
        xa_append_fast(
            reverse(head(cu)),
            xa_append_fast(
                reverse(head(cr)),
                xa_append_fast(reverse(head(co)), xa_append_fast([head(gi), rti], xa_append_fast(gens, helpers)))
            )
        )
    )
    gen_names = xa_be_wasm_rec_names(xa_append_fast(gens, helpers), None)
    exports0 = cons(["memory", 2, 0], xa_be_wasm_exports_for(gen_names, al_wrap((gen_base + 2)), None))
    exp_fidxs = xa_be_wasm_export_fidxs(exports0, None)
    root_fidxs = (
        exp_fidxs
        if al_truthy(shake_p)
        else xa_append_fast(exp_fidxs, xa_be_wasm_iota_from(tail(r0), al_wrap((tail(r1) - tail(r0))), None))
    )
    dl = xa_be_wasm_layout_data_shaken(pre_recs, nimp, root_fidxs, bclo_refs1, mc3)
    segs = nth(0, dl)
    amap = nth(1, dl)
    ffi_base = nth(2, dl)
    ffi_limit = nth(3, dl)
    mmap_base = nth(4, dl)
    mc4 = nth(5, dl)
    live_seen = nth(6, dl)
    _vstubs = xa_be_wasm_verify_live_stubs(stub_specs, live_seen, mc4)
    thunks = xa_be_wasm_thunk_recs(mc4.get("thunk-ord"), mc4, None)
    all_recs = xa_append_fast(pre_recs, thunks)
    fin = xa_be_wasm_finish_funcs_live_par(all_recs, nimp, thunk_base, live_seen, amap, mc4)
    mc5 = nth(1, fin)
    imp_r = xa_be_wasm_import_types(imports, mc5, None)
    mc6 = tail(imp_r)
    image_pages = al_div(mmap_base, 65536)
    mplan = xa_be_wasm_mem_plan(image_pages, wasi, imports, mc6)
    init_pages = nth(0, mplan)
    max_pages = nth(1, mplan)
    imp_mem = nth(2, mplan)
    nthunk = mc6.get("nthunk")
    tslots = xa_be_wasm_iota_from(thunk_base, nthunk, None)
    dbg = xa_be_wasm_o(mc6, "dbg")
    shk_roots = xa_append_fast(tslots, root_fidxs)
    all_nms = xa_append_fast(xa_be_wasm_import_names(imports, None), nth(2, fin))
    shk = (xa_be_wasm_shake_compact_dbg(nth(0, fin), nimp, shk_roots, all_nms) if ((not (dbg is None)) and al_truthy(xa_be_wasm_o(mc6, "compact"))) else (xa_obj_wasm_pp_shake_dbg(nth(0, fin), nimp, shk_roots) if (not (dbg is None)) else (xa_be_wasm_shake_compact(nth(0, fin), nimp, shk_roots, all_nms) if al_truthy(xa_be_wasm_o(mc6, "compact")) else xa_obj_wasm_pp_shake(nth(0, fin), nimp, shk_roots))))
    shk_fns = head(shk)
    remap = (tail(shk) if (dbg is None) else nth(1, shk))
    dbg_rows = (None if (dbg is None) else nth(2, shk))
    dbg_lmaps = (None if (dbg is None) else nth(3, shk))
    exports = xa_be_wasm_remap_exports(exports0, remap, None)
    types = xa_obj_wasm_pp_types(reverse(mc6.get("typelist")), head(imp_r), shk_fns)
    spec = [
        cons(sym("types"), nth(0, types)),
        cons(sym("imports"), nth(1, types)),
        cons(sym("funcs"), nth(2, types)),
        cons(sym("table"), [al_wrap((nthunk + 1)), al_wrap((nthunk + 1))]),
        cons(sym("memory"), (None if al_truthy(imp_mem) else [init_pages, max_pages])),
        cons(sym("mem-import"), (["env", "memory", init_pages, max_pages] if al_truthy(imp_mem) else None)),
        cons(
            sym("tags"),
            (
                None
                if al_truthy(xa_be_wasm_o(mc6, "no-eh"))
                else [xa_be_wasm_void_type(), xa_be_wasm_void_type()]
            )
        ),
        cons(sym("globals"), xa_be_wasm_globals(((init_pages * 65536) - 4096), ffi_base, ffi_limit, mc6)),
        cons(sym("exports"), exports),
        cons(sym("start"), None),
        cons(
            sym("elems"),
            (None if al_num_eq(nthunk, 0) else [[1, xa_be_wasm_remap_idxs(tslots, remap, None)]])
        ),
        cons(sym("datas"), segs),
        cons(
            sym("names"),
            (
                None
                if al_truthy(xa_be_wasm_o(mc6, "strip"))
                else xa_be_wasm_keep_names(all_nms, 0, remap, None)
            )
        ),
        cons(
            sym("customs"),
            xa_obj_wasm_dwarf_customs(
                nth(2, types),
                all_nms,
                dbg_rows,
                dbg_lmaps,
                nimp,
                tail(r0),
                tail(r1),
                remap,
                dbg,
                cmod,
                mc6.get("dbg-vmaps")
            )
        )
    ]
    out_bytes = xa_obj_wasm_emit(spec)
    if al_truthy(check_p):
        xa_be_wasm_verify_ir_mod(ufns, out_bytes, mc6)
    return out_bytes

# Compatibility wrapper over `xa-be-wasm-compile-mod-opts-v` with `check-p = nil`.
# !caps: (!fs-ro !exec !try)
def xa_be_wasm_compile_mod_opts(cmod, lmod, top_fn, fn_lbl_map, data_map, lib_p, lib_pfx, exps, exts, tgt_desc, nursery_bytes, shake_p):
    return xa_be_wasm_compile_mod_opts_v(cmod, lmod, top_fn, fn_lbl_map, data_map, lib_p, lib_pfx, exps, exts, tgt_desc, nursery_bytes, shake_p, None)

# Default-shaking wrapper over `xa-be-wasm-compile-mod-opts` for existing callers.
# !caps: (!fs-ro !exec !try)
def xa_be_wasm_compile_mod(cmod, lmod, top_fn, fn_lbl_map, data_map, lib_p, lib_pfx, exps, exts, tgt_desc, nursery_bytes):
    return xa_be_wasm_compile_mod_opts(cmod, lmod, top_fn, fn_lbl_map, data_map, lib_p, lib_pfx, exps, exts, tgt_desc, nursery_bytes, True)

# Encoder import entries with interned type indices.
def xa_be_wasm_import_types(imps, mc, acc):
    if (imps is None):
        return cons(reverse(acc), mc)
    else:
        i = head(imps)
        tr = xa_be_wasm_type_idx(nth(2, i), nth(3, i), mc)
        return xa_be_wasm_import_types(tail(imps), tail(tr), cons([nth(0, i), nth(1, i), head(tr)], acc))

# Debug names for imported functions.
def xa_be_wasm_import_names(imps, acc):
    if (imps is None):
        return reverse(acc)
    else:
        return xa_be_wasm_import_names(tail(imps), cons(("import:" + nth(1, head(imps))), acc))

# List base, base+1, ..., base+n-1.
def xa_be_wasm_iota_from(base, n, acc):
    if (n <= 0):
        return reverse(acc)
    else:
        return xa_be_wasm_iota_from(al_wrap((base + 1)), al_wrap((n - 1)), cons(base, acc))

# AIR fixture for linear fallthrough, two arms to one block with different arguments, and compact loop dispatch.
def xa_be_wasm_cfg_fixture():
    return [
        sym("air-module"),
        sym("wasmcfg"),
        [
            sym("func"),
            sym("forward"),
            [[sym("flag"), sym("b1")], [sym("x"), sym("i64")], [sym("y"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [
                sym("block"),
                sym("entry"),
                [[sym("flag"), sym("b1")], [sym("x"), sym("i64")], [sym("y"), sym("i64")]],
                [sym("br"), sym("flag"), [sym("join"), sym("x"), sym("y")], [sym("join"), sym("y"), sym("x")]]
            ],
            [
                sym("block"),
                sym("join"),
                [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
                [sym("jump"), [sym("exit"), sym("a"), sym("b")]]
            ],
            [
                sym("block"),
                sym("exit"),
                [[sym("c"), sym("i64")], [sym("d"), sym("i64")]],
                [sym("="), [sym("r"), sym("i64")], [sym("l.sub"), sym("c"), sym("d")]],
                [sym("ret"), sym("r")]
            ]
        ],
        [
            sym("func"),
            sym("dispatch"),
            [[sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), [sym("effects"), sym("div")], [sym("caps")]],
            [
                sym("block"),
                sym("entry"),
                [[sym("n"), sym("i64")]],
                [sym("="), [sym("negative"), sym("b1")], [sym("l.lt"), sym("n"), [sym("i"), 0]]],
                [sym("br"), sym("negative"), [sym("special"), sym("n")], [sym("prefix"), sym("n")]]
            ],
            [
                sym("block"),
                sym("prefix"),
                [[sym("normal"), sym("i64")]],
                [sym("jump"), [sym("head"), sym("normal"), [sym("i"), 7], [sym("i"), 3]]]
            ],
            [
                sym("block"),
                sym("special"),
                [[sym("neg"), sym("i64")]],
                [sym("jump"), [sym("head"), sym("neg"), [sym("i"), 9], [sym("i"), 3]]]
            ],
            [
                sym("block"),
                sym("head"),
                [[sym("left"), sym("i64")], [sym("x"), sym("i64")], [sym("y"), sym("i64")]],
                [sym("="), [sym("ready"), sym("b1")], [sym("l.le"), sym("left"), [sym("i"), 0]]],
                [
                    sym("br"),
                    sym("ready"),
                    [sym("exit"), sym("x"), sym("y")],
                    [sym("dec"), sym("left"), sym("x"), sym("y")]
                ]
            ],
            [
                sym("block"),
                sym("dec"),
                [[sym("remain"), sym("i64")], [sym("a"), sym("i64")], [sym("b"), sym("i64")]],
                [
                    sym("switch"),
                    sym("remain"),
                    [[sym("i"), 1], [sym("one"), sym("a"), sym("b")]],
                    [sym("default"), [sym("again"), sym("remain"), sym("a"), sym("b")]]
                ]
            ],
            [
                sym("block"),
                sym("one"),
                [[sym("u"), sym("i64")], [sym("v"), sym("i64")]],
                [sym("jump"), [sym("exit"), sym("u"), sym("v")]]
            ],
            [
                sym("block"),
                sym("again"),
                [[sym("k"), sym("i64")], [sym("p"), sym("i64")], [sym("q"), sym("i64")]],
                [sym("="), [sym("less"), sym("i64")], [sym("l.sub"), sym("k"), [sym("i"), 1]]],
                [sym("jump"), [sym("head"), sym("less"), sym("q"), sym("p")]]
            ],
            [
                sym("block"),
                sym("exit"),
                [[sym("c"), sym("i64")], [sym("d"), sym("i64")]],
                [sym("="), [sym("r"), sym("i64")], [sym("l.sub"), sym("c"), sym("d")]],
                [sym("ret"), sym("r")]
            ]
        ],
        [
            sym("func"),
            sym("entry_loop"),
            [[sym("n"), sym("i64")], [sym("s"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), [sym("effects"), sym("div")], [sym("caps")]],
            [
                sym("block"),
                sym("entry"),
                [[sym("n"), sym("i64")], [sym("s"), sym("i64")]],
                [sym("="), [sym("ready"), sym("b1")], [sym("l.le"), sym("n"), [sym("i"), 0]]],
                [sym("br"), sym("ready"), [sym("exit"), sym("s")], [sym("step"), sym("n"), sym("s")]]
            ],
            [
                sym("block"),
                sym("step"),
                [[sym("k"), sym("i64")], [sym("a"), sym("i64")]],
                [sym("="), [sym("less"), sym("i64")], [sym("l.sub"), sym("k"), [sym("i"), 1]]],
                [sym("="), [sym("sum"), sym("i64")], [sym("l.add"), sym("a"), sym("k")]],
                [sym("jump"), [sym("entry"), sym("less"), sym("sum")]]
            ],
            [sym("block"), sym("exit"), [[sym("r"), sym("i64")]], [sym("ret"), sym("r")]]
        ]
    ]

# Lower a verified nonallocating fixture and check how many structured labels and dispatch cases it needs.
def xa_be_wasm_opt_fixture_fn(fn, type_i, expect_labels, expect_dispatch):
    mc = map_put({}, "nogc", {})
    fx = xa_be_wasm_mk_fx(fn, None, None, None, mc)
    r = xa_be_wasm_emit_body(fn, fx, mc)
    pv = xa_be_wasm_param_vts(xa_air_fn_params(fn), None)
    pp = xa_obj_wasm_pp_body(reverse(head(r)), xa_list_len(pv), reverse(fx.get("ltypes")), [126], 0)
    if (al_eq(fx.get("nlabels"), expect_labels) and
        al_equal(fx.get("dispatch-depths"), expect_dispatch)):
        return [type_i, nth(2, pp), xa_obj_wasm_pp_fix(nth(0, pp), {}, nth(3, pp), None)]
    else:
        raise RuntimeError(("wasm cfg fixture: incorrect label plan for " + xa_air_fn_name(fn)))

# Check zero runs below and at the split threshold, plus direct execution of structured edges in the engine.
def xa_be_wasm_opt_fixture_bytes():
    parsed = xa_air_parse_mod(xa_be_wasm_cfg_fixture())
    m = (raise_err(tail(parsed)) if al_truthy(xa_air_err_p(parsed)) else tail(parsed))
    check = xa_air_verify_mod_opts(m, True)
    fs = (
        xa_air_mod_funcs(m)
        if al_truthy(head(check))
        else raise_err(xa_air_drv_join_errs(nth(1, check), ""))
    )
    short = cons(5, xa_be_wasm_repeat(0, 15, [9]))
    data = [0, 0]
    long = xa_append_fast(short, xa_be_wasm_repeat(0, 16, [7]))
    bs = xa_append_fast(data, xa_append_fast(long, [0, 0, 0]))
    segments = xa_be_wasm_segments(bs, 4096)
    limited = xa_be_wasm_segments_loop(bs, 4096, None, 0, 0, 1, None)
    if (not (al_equal(segments, [[4098, short], [4131, [7]]]) and al_equal(limited, [[4098, long]]))):
        raise RuntimeError("wasm zero-run fixture: unexpected segment offsets, bytes or count")
    else:
        return xa_obj_wasm_emit(
            [
                cons(sym("types"), [[[127, 126, 126], [126]], [[126], [126]], [[126, 126], [126]]]),
                cons(
                    sym("funcs"),
                    [
                        xa_be_wasm_opt_fixture_fn(nth(0, fs), 0, 0, None),
                        xa_be_wasm_opt_fixture_fn(nth(1, fs), 1, 5, None),
                        xa_be_wasm_opt_fixture_fn(nth(2, fs), 2, 1, None)
                    ]
                ),
                cons(sym("memory"), [1, 1]),
                cons(sym("datas"), segments),
                cons(sym("globals"), xa_be_wasm_globals(61440, 0, 0, {})),
                cons(
                    sym("exports"),
                    [["forward", 0, 0], ["dispatch", 0, 1], ["entry_loop", 0, 2], ["memory", 2, 0]]
                )
            ]
        )

# Write the optimizer fixture from the test driver, which validates and runs it in a Wasm engine.
# !caps: (!io !fs)
def xa_be_wasm_opt_selftest_cli():
    av = xa_obj_cli_after_dd(sys_argv())
    xa_obj_write_file(head(av), xa_be_wasm_opt_fixture_bytes())
    return 0

# The six 128-bit lane shapes of the SIMD128 fixture, in slot-group order.
def xa_be_wasm_simd_fx_tys():
    return [
        [sym("vec"), sym("i8"), 16],
        [sym("vec"), sym("i16"), 8],
        [sym("vec"), sym("i32"), 4],
        [sym("vec"), sym("i64"), 2],
        [sym("vec"), sym("f32"), 4],
        [sym("vec"), sym("f64"), 2]
    ]

# Fixture SSA name `<pfx><t>_<k>` for type group t and item k.
def xa_be_wasm_simd_fx_nm(pfx, t, k):
    return string_to_symbol((pfx + (str(t) + ("_" + str(k)))))

# Store a scalar fixture result r of element type ety in slot (integers sign-extended to i64 first).
def xa_be_wasm_simd_fx_sstore(r, ety, t, k, slot, acc):
    if (al_equal(ety, "f32") or al_equal(ety, "f64")):
        return cons(
            [
                sym("l.store"),
                [sym("type"), string_to_symbol(ety)],
                sym("po"),
                [sym("i"), al_wrap((16 * slot))],
                r
            ],
            acc
        )
    else:
        x = xa_be_wasm_simd_fx_nm("x", t, k)
        __th_1 = acc
        __th_2 = cons([sym("="), [x, sym("i64")], [sym("l.sext"), [sym("type"), sym("i64")], r]], __th_1)
        return cons(
            [sym("l.store"), [sym("type"), sym("i64")], sym("po"), [sym("i"), al_wrap((16 * slot))], x],
            __th_2
        )

# Binary ops of one lane shape (slots 16t .. 16t+9), then fma (16t+10, integer lanes or host-fma float lanes).
def xa_be_wasm_simd_fx_bins(t, vty, ops, k, acc):
    if (ops is None):
        f = xa_be_wasm_simd_fx_nm("r", t, k)
        a = xa_be_wasm_simd_fx_nm("a", t, 0)
        __th_1 = acc
        __th_2 = cons(
            [
                sym("="),
                [f, vty],
                [sym("v.fma"), a, xa_be_wasm_simd_fx_nm("a", t, 1), xa_be_wasm_simd_fx_nm("a", t, 2)]
            ],
            __th_1
        )
        return cons(
            [
                sym("v.store"),
                [sym("type"), vty],
                sym("po"),
                [sym("i"), al_wrap((16 * al_wrap((al_wrap((16 * t)) + k))))],
                f
            ],
            __th_2
        )
    else:
        r = xa_be_wasm_simd_fx_nm("r", t, k)
        return xa_be_wasm_simd_fx_bins(t, vty, tail(ops), al_wrap((k + 1)), (
            lambda __th_1:
                (
                    lambda __th_2:
                        cons(
                            [
                                sym("v.store"),
                                [sym("type"), vty],
                                sym("po"),
                                [sym("i"), al_wrap((16 * al_wrap((al_wrap((16 * t)) + k))))],
                                r
                            ],
                            __th_2
                        )
                )(cons(
                        [
                            sym("="),
                            [r, vty],
                            [head(ops), xa_be_wasm_simd_fx_nm("a", t, 0), xa_be_wasm_simd_fx_nm("a", t, 1)]
                        ],
                        __th_1
                    ))
        )(acc))

# Lane-shape group t: loads, binary ops and fma, movemask (16t+11), reduce add/min/max (16t+12..14) and the last
# lane's extract (16t+15).
def xa_be_wasm_simd_fx_group(t, vty, acc):
    ety = str(nth(1, vty))
    ty = [sym("type"), vty]
    a = xa_be_wasm_simd_fx_nm("a", t, 0)
    a0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            cons(
                                [sym("="), [xa_be_wasm_simd_fx_nm("a", t, 2), vty], [sym("v.load"), ty, sym("pa"), [sym("i"), 32]]],
                                __th_3
                            )
                    )(cons(
                            [sym("="), [xa_be_wasm_simd_fx_nm("a", t, 1), vty], [sym("v.load"), ty, sym("pa"), [sym("i"), 16]]],
                            __th_2
                        ))
            )(cons([sym("="), [a, vty], [sym("v.load"), ty, sym("pa"), [sym("i"), 0]]], __th_1))
    )(acc)
    a1 = xa_be_wasm_simd_fx_bins(t, vty, [
        sym("v.add"),
        sym("v.sub"),
        sym("v.mul"),
        sym("v.min"),
        sym("v.max"),
        sym("v.cmpeq"),
        sym("v.cmpgt"),
        sym("v.and"),
        sym("v.or"),
        sym("v.xor")
    ], 0, a0)
    m = xa_be_wasm_simd_fx_nm("m", t, 0)
    a2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    cons(
                        [
                            sym("l.store"),
                            [sym("type"), sym("i64")],
                            sym("po"),
                            [sym("i"), al_wrap((16 * al_wrap((al_wrap((16 * t)) + 11))))],
                            m
                        ],
                        __th_2
                    )
            )(cons([sym("="), [m, sym("i64")], [sym("v.movemask"), ty, a]], __th_1))
    )(a1)
    a3 = xa_be_wasm_simd_fx_reds(t, vty, a, [sym("add"), sym("min"), sym("max")], 12, a2)
    e = xa_be_wasm_simd_fx_nm("e", t, 0)
    a4 = cons(
        [
            sym("="),
            [e, nth(1, vty)],
            [sym("v.extract"), [sym("type"), nth(1, vty)], a, [sym("i"), al_wrap((nth(2, vty) - 1))]]
        ],
        a3
    )
    return xa_be_wasm_simd_fx_sstore(e, ety, t, 99, al_wrap((al_wrap((16 * t)) + 15)), a4)

# v.reduce of vector a with each reduction in rops, results in consecutive slots from 16t + k.
def xa_be_wasm_simd_fx_reds(t, vty, a, rops, k, acc):
    if (rops is None):
        return acc
    else:
        r = xa_be_wasm_simd_fx_nm("q", t, k)
        return xa_be_wasm_simd_fx_reds(t, vty, a, tail(rops), al_wrap((k + 1)), xa_be_wasm_simd_fx_sstore(r, str(nth(1, vty)), t, k, (al_wrap((al_wrap((16 * t)) + k)) if (k < 20) else al_wrap((96 + k))), cons(
            [sym("="), [r, nth(1, vty)], [sym("v.reduce"), [sym("sym"), head(rops)], [sym("type"), vty], a]],
            acc
        )))

# Slots 96..: broadcast of a loaded scalar (96+t) and of an immediate (102+t), the two widenings (110, 111) and
# integer reduce mul/and/or/xor plus float reduce mul (k 20.. maps to slot 96 + k).
def xa_be_wasm_simd_fx_misc(tys, t, acc):
    if (tys is None):
        __th_1 = acc
        __th_2 = xa_be_wasm_simd_fx_widen(2, 3, 110, __th_1)
        return xa_be_wasm_simd_fx_widen(4, 5, 111, __th_2)
    else:
        vty = head(tys)
        ety = nth(1, vty)
        fl = (al_eq(ety, sym("f32")) or al_eq(ety, sym("f64")))
        s = xa_be_wasm_simd_fx_nm("s", t, 0)
        b = xa_be_wasm_simd_fx_nm("b", t, 0)
        c = xa_be_wasm_simd_fx_nm("b", t, 1)
        sty = (ety if al_truthy(fl) else sym("i64"))
        __th_1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                cons(
                                                    [sym("v.store"), [sym("type"), vty], sym("po"), [sym("i"), al_wrap((16 * al_wrap((102 + t))))], c],
                                                    __th_5
                                                )
                                        )(cons(
                                                [
                                                    sym("="),
                                                    [c, vty],
                                                    [sym("v.broadcast"), [sym("type"), vty], ([sym("f"), 3] if al_truthy(fl) else [sym("i"), -5])]
                                                ],
                                                __th_4
                                            ))
                                )(cons(
                                        [sym("v.store"), [sym("type"), vty], sym("po"), [sym("i"), al_wrap((16 * al_wrap((96 + t))))], b],
                                        __th_3
                                    ))
                        )(cons([sym("="), [b, vty], [sym("v.broadcast"), [sym("type"), vty], s]], __th_2))
                )(cons([sym("="), [s, sty], [sym("l.load"), [sym("type"), sty], sym("pa"), [sym("i"), 0]]], __th_1))
        )(acc)
        __th_2 = xa_be_wasm_simd_fx_reds(t, vty, xa_be_wasm_simd_fx_nm("a", t, 0), ([sym("mul")] if al_truthy(fl) else [sym("mul"), sym("and"), sym("or"), sym("xor")]), al_wrap((20 + al_wrap((4 * t)))), __th_1)
        return xa_be_wasm_simd_fx_misc(tail(tys), al_wrap((t + 1)), __th_2)

# v.widen of group ts's vector a into group td's lane shape, stored in slot.
def xa_be_wasm_simd_fx_widen(ts, td, slot, acc):
    w = xa_be_wasm_simd_fx_nm("w", ts, 0)
    vty = nth(td, xa_be_wasm_simd_fx_tys())
    __th_1 = acc
    __th_2 = cons(
        [sym("="), [w, vty], [sym("v.widen"), [sym("type"), vty], xa_be_wasm_simd_fx_nm("a", ts, 0)]],
        __th_1
    )
    return cons([sym("v.store"), [sym("type"), vty], sym("po"), [sym("i"), al_wrap((16 * slot))], w], __th_2)

# Walk the six lane-shape groups for xa-be-wasm-simd-fixture.
def xa_be_wasm_simd_fx_groups(tys, t, acc):
    if (tys is None):
        return acc
    else:
        return xa_be_wasm_simd_fx_groups(tail(tys), al_wrap((t + 1)), xa_be_wasm_simd_fx_group(t, head(tys), acc))

# Distinct source/destination offsets expose wrong address folding on either SIMD memory instruction.
def xa_be_wasm_simd_copy_cases():
    return [
        [sym("simd_copy"), 16, 32],
        [sym("simd_copy_zero"), 0, 16],
        [sym("simd_copy_neg"), -16, 0],
        [sym("simd_copy_wide"), 4097, 4113],
        [sym("simd_copy_limit"), 4096, 4112]
    ]

# Emit one checked copy per offset pair, including both immediate fallback paths.
def xa_be_wasm_simd_copy_fns(cases, acc):
    if (cases is None):
        return reverse(acc)
    else:
        c = head(cases)
        return xa_be_wasm_simd_copy_fns(tail(cases), cons(
            [
                sym("func"),
                head(c),
                [[sym("base"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), [sym("effects"), sym("read"), sym("write")]],
                [
                    sym("block"),
                    sym("entry"),
                    [[sym("base"), sym("i64")]],
                    [sym("="), [sym("ptr"), sym("ptr")], [sym("l.i64.to.ptr"), sym("base")]],
                    [
                        sym("="),
                        [sym("x"), [sym("vec"), sym("i32"), 4]],
                        [sym("v.load"), [sym("type"), [sym("vec"), sym("i32"), 4]], sym("ptr"), [sym("i"), nth(1, c)]]
                    ],
                    [
                        sym("v.store"),
                        [sym("type"), [sym("vec"), sym("i32"), 4]],
                        sym("ptr"),
                        [sym("i"), nth(2, c)],
                        sym("x")
                    ],
                    [sym("ret"), [sym("i"), 1]]
                ]
            ],
            acc
        ))

# Return the wrapped product on success or 1 on overflow (not a multiple of 8).
def xa_be_wasm_simd_fx_mul8():
    return [
        sym("func"),
        sym("mul8_overflow"),
        [[sym("x"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("i64")]],
            [
                sym("="),
                [[sym("p"), sym("i64")], [sym("ov"), sym("b1")]],
                [sym("l.mul.ovf"), sym("x"), [sym("i"), 8]]
            ],
            [sym("br"), sym("ov"), sym("overflow"), sym("ok")]
        ],
        [sym("block"), sym("overflow"), None, [sym("ret"), [sym("i"), 1]]],
        [sym("block"), sym("ok"), None, [sym("ret"), sym("p")]]
    ]

# The SIMD128 fixture covers every lowered v.* op plus checked copies at the memarg folding boundaries.
def xa_be_wasm_simd_fixture():
    pre = [
        [sym("="), [sym("pa"), sym("ptr")], [sym("l.i64.to.ptr"), [sym("i"), 4096]]],
        [sym("="), [sym("po"), sym("ptr")], [sym("l.i64.to.ptr"), [sym("i"), 8192]]]
    ]
    body = xa_be_wasm_simd_fx_misc(xa_be_wasm_simd_fx_tys(), 0, xa_be_wasm_simd_fx_groups(xa_be_wasm_simd_fx_tys(), 0, reverse(pre)))
    return cons(
        sym("air-module"),
        cons(
            sym("wasmsimd"),
            cons(
                [sym("attrs"), sym("privileged")],
                cons(
                    [
                        sym("func"),
                        sym("simd_run"),
                        None,
                        sym("->"),
                        [sym("i64")],
                        [sym("attrs"), [sym("effects"), sym("read"), sym("write")]],
                        append([sym("block"), sym("entry"), None], reverse(cons([sym("ret"), [sym("i"), 0]], body)))
                    ],
                    append(xa_be_wasm_simd_copy_fns(xa_be_wasm_simd_copy_cases(), None), [xa_be_wasm_simd_fx_mul8()])
                )
            )
        )
    )

# Encode a fixture function with an identity map for its calls into the shared check stub or host.
def xa_be_wasm_simd_fn(fn, ty, np, mc):
    fx = xa_be_wasm_mk_fx(fn, None, None, None, mc)
    r = xa_be_wasm_emit_body(fn, fx, mc)
    pp = xa_obj_wasm_pp_body(reverse(head(r)), np, reverse(fx.get("ltypes")), [126], 0)
    return [ty, nth(2, pp), xa_obj_wasm_pp_fix(nth(0, pp), xa_obj_wasm_pp_imp_map(0, 4, {}), nth(3, pp), None)]

# Append the copies and signed-overflow probe with matching export indices after the SIMD op matrix.
def xa_be_wasm_simd_copy_encode(fs, cases, i, mc, bodies, exports):
    if (cases is None):
        return cons(
            reverse(cons(xa_be_wasm_simd_fn(head(fs), 4, 1, mc), bodies)),
            reverse(cons(["mul8_overflow", 0, i], exports))
        )
    else:
        return xa_be_wasm_simd_copy_encode(tail(fs), tail(cases), al_wrap((i + 1)), mc, cons(xa_be_wasm_simd_fn(head(fs), 4, 1, mc), bodies), cons([str(head(head(cases))), 0, i], exports))

# Lower the SIMD128 opcode fixture with host.trap and separate f64/f32 signatures of host.fma.
# These host stubs exercise lane assembly, not the precision of the production soft helpers.
def xa_be_wasm_simd_fixture_bytes():
    parsed = xa_air_parse_mod(xa_be_wasm_simd_fixture())
    m = (raise_err(tail(parsed)) if al_truthy(xa_air_err_p(parsed)) else tail(parsed))
    check = xa_air_verify_mod_opts(m, True)
    fs = (
        xa_air_mod_funcs(m)
        if al_truthy(head(check))
        else raise_err(xa_air_drv_join_errs(nth(1, check), ""))
    )
    infos = map_put(map_put(map_put(map_put({}, "rt_fma_soft_f64", [1]), "rt_fma_soft_f32", [2]), "rt_wasm_oob_trap", [0]), "__wasm_chk16_off", [3])
    mc = map_put(map_put({}, "nogc", {}), "fns", infos)
    chk = nth(1, xa_be_wasm_stub_body("__wasm_chk16_off", mc))
    copies = xa_be_wasm_simd_copy_encode(tail(fs), xa_be_wasm_simd_copy_cases(), 5, mc, [xa_be_wasm_simd_fn(head(fs), 0, 0, mc), [3, None, reverse(chk)]], [["simd_run", 0, 4], ["memory", 2, 0]])
    return xa_obj_wasm_emit(
        [
            cons(
                sym("types"),
                [
                    [None, [126]],
                    [[124, 124, 124], [124]],
                    [None, None],
                    [[126, 126], [127]],
                    [[126], [126]],
                    [[125, 125, 125], [125]]
                ]
            ),
            cons(sym("imports"), [["host", "trap", 2], ["host", "fma", 1], ["host", "fma", 5]]),
            cons(sym("funcs"), head(copies)),
            cons(sym("memory"), [1, 1]),
            cons(sym("globals"), xa_be_wasm_globals(61440, 0, 0, {})),
            cons(sym("exports"), tail(copies))
        ]
    )

# Write the SIMD128 fixture from the test driver (`--call xa-be-wasm-simd-selftest-cli -- OUT.wasm`).
# !caps: (!io !fs)
def xa_be_wasm_simd_selftest_cli():
    av = xa_obj_cli_after_dd(sys_argv())
    xa_obj_write_file(head(av), xa_be_wasm_simd_fixture_bytes())
    return 0

# Mutable i64 global declaration with constant initial value v.
def xa_be_wasm_g64(v):
    return [126, True, reverse(xa_obj_wasm_i64_const(v, None))]

# Mutable i32 global declaration with constant initial value v.
def xa_be_wasm_g32(v):
    return [127, True, reverse(xa_obj_wasm_i32_const(v, None))]

# Global declarations (indices match xa-be-wasm-g-*).
def xa_be_wasm_globals(memlim, ffi_base, ffi_limit, mc):
    return [
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(xa_be_wasm_shadow_hi(mc)),
        xa_be_wasm_g64(0),
        xa_be_wasm_g32(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(memlim),
        xa_be_wasm_g32(0),
        xa_be_wasm_g64(ffi_base),
        xa_be_wasm_g64(ffi_limit),
        xa_be_wasm_g32(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g32(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64((memlim - 1)),
        xa_be_wasm_g64((memlim - 2)),
        xa_be_wasm_g64((memlim - 4)),
        xa_be_wasm_g64((memlim - 8)),
        xa_be_wasm_g64((memlim - 16)),
        xa_be_wasm_g32(0),
        xa_be_wasm_g64(0)
    ]

