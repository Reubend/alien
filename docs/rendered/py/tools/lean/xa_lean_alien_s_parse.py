# [Alien pure view (python) | 68 fns, 0 structs | 0 effectful]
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Returns true if `s` is a Lean 4 keyword or core Init type/constructor name that cannot be a module or def name.
def xal_as_lean_keyword_p(s: str) -> bool:
    return al_or(
        xal_lean_keyword_p(s),
        lambda: (
            al_equal(s, "end") or
            (
                al_equal(s, "none") or
                (
                    al_equal(s, "some") or
                    (
                        al_equal(s, "match") or
                        (
                            al_equal(s, "where") or
                            (
                                al_equal(s, "with") or
                                (
                                    al_equal(s, "let") or
                                    (
                                        al_equal(s, "def") or
                                        (
                                            al_equal(s, "if") or
                                            (
                                                al_equal(s, "then") or
                                                (
                                                    al_equal(s, "else") or
                                                    (
                                                        al_equal(s, "in") or
                                                        (
                                                            al_equal(s, "by") or
                                                            (
                                                                al_equal(s, "do") or
                                                                (
                                                                    al_equal(s, "fun") or
                                                                    (
                                                                        al_equal(s, "forall") or
                                                                        (
                                                                            al_equal(s, "return") or
                                                                            (
                                                                                al_equal(s, "structure") or
                                                                                (
                                                                                    al_equal(s, "inductive") or
                                                                                    (
                                                                                        al_equal(s, "theorem") or
                                                                                        (
                                                                                            al_equal(s, "lemma") or
                                                                                            (
                                                                                                al_equal(s, "axiom") or
                                                                                                (
                                                                                                    al_equal(s, "namespace") or
                                                                                                    (
                                                                                                        al_equal(s, "section") or
                                                                                                        (
                                                                                                            al_equal(s, "open") or
                                                                                                            (
                                                                                                                al_equal(s, "import") or
                                                                                                                (
                                                                                                                    al_equal(s, "true") or
                                                                                                                    (
                                                                                                                        al_equal(s, "false") or
                                                                                                                        (
                                                                                                                            al_equal(s, "Nat") or
                                                                                                                            (
                                                                                                                                al_equal(s, "BitVec") or
                                                                                                                                (
                                                                                                                                    al_equal(s, "UInt8") or
                                                                                                                                    (
                                                                                                                                        al_equal(s, "Bool") or
                                                                                                                                        (
                                                                                                                                            al_equal(s, "List") or
                                                                                                                                            (
                                                                                                                                                al_equal(s, "Option") or
                                                                                                                                                (
                                                                                                                                                    al_equal(s, "Unit") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(s, "Int") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(s, "String") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(s, "Char") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(s, "Type") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(s, "Prop") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(s, "Sort") or
                                                                                                                                                                            (al_equal(s, "PUnit") or (al_equal(s, "Empty") or al_equal(s, "Decidable")))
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

# Returns true if `s` collides with an AlienSModel prelude declaration or reserved runtime parameter.
def xal_as_prelude_symbol_p(s: str) -> bool:
    return (
        al_equal(s, "oracle") or
        (
            al_equal(s, "io") or
            (
                al_equal(s, "fuel") or
                (
                    al_equal(s, "Word") or
                    (
                        al_equal(s, "Slice") or
                        (
                            al_equal(s, "SRes") or
                            (
                                al_equal(s, "Flow") or
                                (
                                    al_equal(s, "FenceKind") or
                                    (
                                        al_equal(s, "IoOp") or
                                        (
                                            al_equal(s, "IoReply") or
                                            (
                                                al_equal(s, "IoEvent") or
                                                (
                                                    al_equal(s, "IoEnv") or
                                                    (
                                                        al_equal(s, "defaultFuel") or
                                                        (
                                                            al_equal(s, "widthMask") or
                                                            (
                                                                al_equal(s, "normalizeReply") or
                                                                (
                                                                    al_equal(s, "mkEvent") or
                                                                    (
                                                                        al_equal(s, "sWord") or
                                                                        (
                                                                            al_equal(s, "sShl") or
                                                                            (
                                                                                al_equal(s, "sShr") or
                                                                                (
                                                                                    al_equal(s, "sSar") or
                                                                                    (
                                                                                        al_equal(s, "sUmulh") or
                                                                                        (
                                                                                            al_equal(s, "sMulh") or
                                                                                            (
                                                                                                al_equal(s, "byteAt") or
                                                                                                (
                                                                                                    al_equal(s, "sBswap64") or
                                                                                                    (
                                                                                                        al_equal(s, "sCtz") or
                                                                                                        (
                                                                                                            al_equal(s, "sClz") or
                                                                                                            (
                                                                                                                al_equal(s, "sPopcnt") or
                                                                                                                (
                                                                                                                    al_equal(s, "sPopcntSwar") or
                                                                                                                    (
                                                                                                                        al_equal(s, "sFence") or
                                                                                                                        (
                                                                                                                            al_equal(s, "sIsaWord") or
                                                                                                                            (
                                                                                                                                al_equal(s, "sIsaVoid") or
                                                                                                                                (
                                                                                                                                    al_equal(s, "sIsaPair") or
                                                                                                                                    (
                                                                                                                                        al_equal(s, "sIsaQuad") or
                                                                                                                                        (al_equal(s, "valFits") or (al_equal(s, "checkBytes") or al_equal(s, "popcnt8Nat")))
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

# Tail-recursively validates ASCII identifier characters in one Lean segment.
# local
def xal_as_valid_seg_chars_p(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        c = al_at(s, i)
        if (((c >= 65) and (c <= 90)) or
            ((c >= 97) and (c <= 122)) or
            ((c >= 48) and (c <= 57)) or
            al_num_eq(c, 95)):
            return xal_as_valid_seg_chars_p(s, al_wrap((i + 1)), n)
        else:
            return None

# Validates a single non-dotted Lean 4 identifier segment, rejecting empty strings and Lean keywords.
def xal_as_valid_lean_seg_p(s: str) -> bool:
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    else:
        c0 = al_at(s, 0)
        return (
            (
                al_bool((not al_truthy(xal_as_lean_keyword_p(s))))
                if al_truthy(xal_as_valid_seg_chars_p(s, 1, n))
                else None
            )
            if (((c0 >= 65) and (c0 <= 90)) or ((c0 >= 97) and (c0 <= 122)) or al_num_eq(c0, 95))
            else None
        )

# Tail-recursively validates every dot-separated segment of a Lean module or namespace name.
# local
def xal_as_valid_mod_segs_p(s: str, start: int, i: int, n: int) -> bool:
    if (i >= n):
        return xal_as_valid_lean_seg_p(al_sub(s, start, n))
    elif al_num_eq(al_at(s, i), 46):
        return (
            xal_as_valid_mod_segs_p(s, al_wrap((i + 1)), al_wrap((i + 1)), n)
            if al_truthy(xal_as_valid_lean_seg_p(al_sub(s, start, i)))
            else None
        )
    else:
        return xal_as_valid_mod_segs_p(s, start, al_wrap((i + 1)), n)

# Validates a Lean 4 module or namespace identifier (dot-separated non-keyword segments).
def xal_as_valid_lean_mod_p(s: str) -> bool:
    if al_num_eq(al_len(s), 0):
        return None
    else:
        return xal_as_valid_mod_segs_p(s, 0, 0, al_len(s))

# Maps an Alien-S leaf or struct name to its readable Lean def identifier (`-` -> `_`), failing on invalid chars or keywords.
# local
def xal_as_def_ident_loop(s: str, i: int, n: int, acc: list[str]) -> XalRespair:
    if (i >= n):
        return cons(True, bytes_concat(reverse(acc)))
    else:
        c = al_at(s, i)
        if (((c >= 65) and (c <= 90)) or
            ((c >= 97) and (c <= 122)) or
            ((c >= 48) and (c <= 57)) or
            al_num_eq(c, 95)):
            return xal_as_def_ident_loop(s, al_wrap((i + 1)), n, cons(al_sub(s, i, al_wrap((i + 1))), acc))
        elif al_num_eq(c, 45):
            return xal_as_def_ident_loop(s, al_wrap((i + 1)), n, cons("_", acc))
        else:
            return cons(None, ("Alien-S: unsupported character in Lean def name " + s))

# Validates and converts a top-level leaf or struct name into a safe, readable Lean 4 definition identifier.
def xal_as_lean_def_ident(raw: str) -> XalRespair:
    if al_num_eq(al_len(raw), 0):
        return cons(None, "Alien-S: empty definition name")
    else:
        c0 = al_at(raw, 0)
        if (not (((c0 >= 65) and (c0 <= 90)) or ((c0 >= 97) and (c0 <= 122)) or al_num_eq(c0, 95))):
            return cons(None, ("Alien-S: Lean def name must start with ASCII letter or underscore: " + raw))
        else:
            return xal_let_ok(
                (id(xal_as_def_ident_loop(raw, 0, al_len(raw), None)))(),
                (cons(None, ("Alien-S: definition name collides with Lean keyword or core type: " + id)) if al_truthy(xal_as_lean_keyword_p(id)) else (cons(None, ("Alien-S: definition name collides with AlienSModel prelude symbol: " + id)) if al_truthy(xal_as_prelude_symbol_p(id)) else cons(True, id)))
            )

# Returns true when a symbol string starts with prefix `pfx`.
# local
def xal_as_pfx_p(s: str, pfx: str) -> bool:
    return xal_str_starts_with_p(s, pfx)

# Validates a Typed Alien-S identifier symbol (non-empty, not nil/t, not xa-s-*, valid UTF-8).
def xal_as_valid_name(x: Any) -> XalRespair:
    if (symbolp(x) and (not (x is None)) and (not al_eq(x, True))):
        s = symbol_to_string(x)
        if al_num_eq(al_len(s), 0):
            return cons(None, "Alien-S: empty identifier")
        elif (not al_truthy(xal_utf8_valid_p(s, 0, al_len(s)))):
            return cons(None, ("Alien-S: non-UTF-8 identifier " + s))
        elif al_truthy(xal_as_pfx_p(s, "xa-s-")):
            return cons(None, "Alien-S: names beginning with xa-s- are reserved")
        else:
            return cons(True, s)
    else:
        return cons(None, "Alien-S: expected an identifier")

# Validates a module-mode leaf name, rejecting reserved runtime and assembler prefixes.
# local
def xal_as_check_leaf_name(x: Any, standalone_p: bool) -> XalRespair:
    return xal_let_ok(
        nm(xal_as_valid_name(x))(),
        (
            cons(None, ("Alien-S: reserved leaf name " + nm))
            if ((not al_truthy(standalone_p)) and
                (al_truthy(xal_as_pfx_p(nm, "rt_")) or
                    al_truthy(xal_as_pfx_p(nm, "_")) or
                    al_truthy(xal_as_pfx_p(nm, "xa_")) or
                    al_truthy(xal_as_pfx_p(nm, "m4b_")) or
                    al_truthy(xal_as_pfx_p(nm, "acr_")) or
                    al_truthy(xal_as_pfx_p(nm, "xfn_")) or
                    al_truthy(xal_as_pfx_p(nm, "alien_")) or
                    al_equal(nm, "main")))
            else cons(True, nm)
        )
    )

# Returns the ASCII-uppercased version of string `s`.
def xal_as_ascii_upper(s: str) -> str:
    return bytes_ascii_upcase(s)

# Looks up an allowlisted AArch64 system register (exact 27-sysreg table), returning `(canon . access)` or nil.
def xal_as_sysreg_info(name: str) -> tuple[str, str] | None:
    u = xal_as_ascii_upper(name)
    if (al_equal(u, "CNTVCT_EL0") or
        al_equal(u, "CNTFRQ_EL0") or
        al_equal(u, "MPIDR_EL1") or
        al_equal(u, "ID_AA64ISAR0_EL1") or
        al_equal(u, "RNDR") or
        al_equal(u, "RNDRRS") or
        al_equal(u, "ICC_IAR0_EL1") or
        al_equal(u, "ICC_HPPIR0_EL1") or
        al_equal(u, "ICC_RPR_EL1") or
        al_equal(u, "ICC_IAR1_EL1") or
        al_equal(u, "ICC_HPPIR1_EL1")):
        return cons(u, "ro")
    elif (al_equal(u, "ICC_EOIR0_EL1") or
        al_equal(u, "ICC_DIR_EL1") or
        al_equal(u, "ICC_SGI1R_EL1") or
        al_equal(u, "ICC_ASGI1R_EL1") or
        al_equal(u, "ICC_SGI0R_EL1") or
        al_equal(u, "ICC_EOIR1_EL1")):
        return cons(u, "wo")
    elif (al_equal(u, "CNTV_CTL_EL0") or
        al_equal(u, "CNTV_CVAL_EL0") or
        al_equal(u, "CNTV_TVAL_EL0") or
        al_equal(u, "ICC_PMR_EL1") or
        al_equal(u, "ICC_BPR0_EL1") or
        al_equal(u, "ICC_BPR1_EL1") or
        al_equal(u, "ICC_CTLR_EL1") or
        al_equal(u, "ICC_SRE_EL1") or
        al_equal(u, "ICC_IGRPEN0_EL1") or
        al_equal(u, "ICC_IGRPEN1_EL1")):
        return cons(u, "rw")
    else:
        return None

# Returns `(arch kind nargs ndsts v1-excl-p)` for a Typed Alien-S ISA intrinsic symbol, or nil if not an ISA op.
def xal_as_isa_info(op: str) -> list[Any] | None:
    if (al_eq(op, sym("x64-in8")) or
        al_eq(op, sym("x64-in16")) or
        al_eq(op, sym("x64-in32")) or
        al_eq(op, sym("x64-rdmsr"))):
        return ["x86-64", sym("expr"), 1, 1, None]
    elif al_eq(op, sym("x64-rdtsc")):
        return ["x86-64", sym("expr"), 0, 1, None]
    elif (al_eq(op, sym("x64-out8!")) or
        al_eq(op, sym("x64-out16!")) or
        al_eq(op, sym("x64-out32!")) or
        al_eq(op, sym("x64-wrmsr!"))):
        return ["x86-64", sym("stmt"), 2, 0, None]
    elif al_eq(op, sym("x64-hlt")):
        return ["x86-64", sym("stmt"), 0, 0, True]
    elif al_eq(op, sym("x64-cpuid")):
        return ["x86-64", sym("mv"), 2, 4, None]
    elif (al_eq(op, sym("x64-rdrand")) or al_eq(op, sym("x64-rdseed"))):
        return ["x86-64", sym("mv"), 0, 2, None]
    elif al_eq(op, sym("a64-mrs")):
        return ["aarch64", sym("expr"), 1, 1, None]
    elif al_eq(op, sym("a64-msr!")):
        return ["aarch64", sym("stmt"), 2, 0, None]
    elif (al_eq(op, sym("a64-rndr")) or al_eq(op, sym("a64-rndrrs"))):
        return ["aarch64", sym("mv"), 0, 2, None]
    elif (al_eq(op, sym("a64-hvc0")) or al_eq(op, sym("a64-smc0"))):
        return ["aarch64", sym("mv"), 4, 4, True]
    elif al_eq(op, sym("a64-wfi")):
        return ["aarch64", sym("stmt"), 0, 0, True]
    elif al_eq(op, sym("a64-dc-ivac")):
        return ["aarch64", sym("stmt"), 1, 0, True]
    elif (al_eq(op, sym("a64-dc-cvac")) or
        al_eq(op, sym("a64-dc-civac")) or
        al_eq(op, sym("a64-ic-ivau"))):
        return ["aarch64", sym("stmt"), 1, 0, None]
    elif (al_eq(op, sym("a64-dsb-sy")) or
        al_eq(op, sym("a64-dsb-ish")) or
        al_eq(op, sym("a64-dsb-ishst")) or
        al_eq(op, sym("a64-isb"))):
        return ["aarch64", sym("stmt"), 0, 0, None]
    else:
        return None

# Single mode-dependent predicate deciding whether op steps IoEnv and threads oracle/IoEnv into callers.
def xal_as_io_active_p(op: str, mmio_model: str, isa_oracle: str | None) -> bool:
    if (al_eq(op, sym("mmio-load-u8")) or
        al_eq(op, sym("mmio-load-u16")) or
        al_eq(op, sym("mmio-load-u32")) or
        al_eq(op, sym("mmio-load-u64")) or
        al_eq(op, sym("mmio-put-u8!")) or
        al_eq(op, sym("mmio-put-u16!")) or
        al_eq(op, sym("mmio-put-u32!")) or
        al_eq(op, sym("mmio-put-u64!"))):
        return al_equal(mmio_model, "trace")
    elif (al_eq(op, sym("fence-acq")) or al_eq(op, sym("fence-rel")) or al_eq(op, sym("fence-seq"))):
        return (al_equal(mmio_model, "trace") or al_bool((not (isa_oracle is None))))
    elif (not (xal_as_isa_info(op) is None)):
        return al_bool((not (isa_oracle is None)))
    else:
        return None

# Indexes all top-level def/def- forms in a source file into `(def-map . dup-set)`.
# local
def xal_as_index_top_defs(forms: list[Any], dmap: dict[str, Any], dups: dict[str, bool]) -> tuple[dict[str, Any], dict[str, bool]]:
    if (forms is None):
        return cons(dmap, dups)
    else:
        f = head(forms)
        if (pairp(f) and
            al_truthy(xal_proper_list_p(f)) and
            (xal_proper_list_len(f) >= 3) and
            (al_eq(head(f), sym("def")) or al_eq(head(f), sym("def-"))) and
            symbolp(nth(1, f))):
            nm = symbol_to_string(nth(1, f))
            if (nm in dmap):
                return xal_as_index_top_defs(tail(forms), dmap, map_put(dups, nm, True))
            else:
                return xal_as_index_top_defs(tail(forms), map_put(dmap, nm, f), dups)
        else:
            return xal_as_index_top_defs(tail(forms), dmap, dups)

# Expands the closed syntactic argument list of `(append (<d1>) (<d2>) ...)` with depth and total-form caps.
# local
def xal_as_expand_qdef_append(args: list[Any], dmap: dict[str, Any], dups: dict[str, bool], standalone_p: bool, depth: int, vis: dict[str, bool], rem: int, acc: list[Any]) -> XalRespair:
    if (args is None):
        return cons(True, cons(reverse(acc), rem))
    else:
        a = head(args)
        if (not (pairp(a) and
            al_truthy(xal_proper_list_p(a)) and
            al_num_eq(xal_proper_list_len(a), 1) and
            symbolp(head(a)))):
            return cons(None, "quoted-def: append arguments must be 0-arg same-file quoted-def calls (<name>)")
        else:
            return xal_let_ok(
                (sub(xal_as_expand_one_qdef(symbol_to_string(head(a)), dmap, dups, standalone_p, al_wrap((depth + 1)), vis, rem)))(),
                xal_as_expand_qdef_append(tail(args), dmap, dups, standalone_p, depth, vis, tail(sub), xal_rev_append(reverse(head(sub)), acc))
            )

# Expands one named 0-arg quoted-def enforcing strict depth < 16 and total expanded form budget <= 4096.
# local
def xal_as_expand_one_qdef(qname: str, dmap: dict[str, Any], dups: dict[str, bool], standalone_p: bool, depth: int, vis: dict[str, bool], rem: int) -> XalRespair:
    if (depth >= 16):
        return cons(None, ("quoted-def: expansion depth reaches limit 16 at " + qname))
    elif (qname in vis):
        return cons(None, ("quoted-def: cycle detected involving " + qname))
    elif (qname in dups):
        return cons(None, ("quoted-def: duplicate definition in source file: " + qname))
    elif (not (qname in dmap)):
        return cons(None, ("quoted-def: definition not found: " + qname))
    else:
        f = dmap.get(qname)
        if (not (al_num_eq(xal_proper_list_len(f), 4) and (nth(2, f) is None))):
            return cons(None, ("quoted-def: expected 0-arg (def " + qname + " () <body>)"))
        else:
            body = nth(3, f)
            vis1 = map_put(vis, qname, True)
            if (pairp(body) and
                al_truthy(xal_proper_list_p(body)) and
                al_num_eq(xal_proper_list_len(body), 2) and
                al_eq(head(body), sym("quote")) and
                al_truthy(xal_proper_list_p(nth(1, body)))):
                xs = nth(1, body)
                cnt = xal_proper_list_len(xs)
                if (cnt > rem):
                    return cons(None, "quoted-def: total expanded forms exceed 4096 limit")
                else:
                    return cons(True, cons(xs, al_wrap((rem - cnt))))
            elif (pairp(body) and
                al_truthy(xal_proper_list_p(body)) and
                (xal_proper_list_len(body) >= 2) and
                al_eq(head(body), sym("append"))):
                return xal_as_expand_qdef_append(tail(body), dmap, dups, standalone_p, depth, vis1, rem, None)
            elif (al_truthy(standalone_p) and
                pairp(body) and
                al_truthy(xal_proper_list_p(body)) and
                al_num_eq(xal_proper_list_len(body), 2) and
                al_eq(head(body), sym("xa-air-rt-s-expand")) and
                pairp(nth(1, body)) and
                al_truthy(xal_proper_list_p(nth(1, body))) and
                al_num_eq(xal_proper_list_len(nth(1, body)), 2) and
                al_eq(head(nth(1, body)), sym("quote")) and
                pairp(nth(1, nth(1, body))) and
                al_truthy(xal_proper_list_p(nth(1, nth(1, body)))) and
                al_eq(head(nth(1, nth(1, body))), sym("def"))):
                if (rem < 1):
                    return cons(None, "quoted-def: total expanded forms exceed 4096 limit")
                else:
                    return cons(True, cons([nth(1, nth(1, body))], al_wrap((rem - 1))))
            else:
                return cons(None, ("quoted-def: unsupported dynamic or non-closed body in " + qname))

# Extracts Typed Alien-S forms in exact CLI order from named quoted-defs in one parsed file.
def xal_as_extract_quoted_defs(forms: list[Any], qnames: list[str], standalone_p: bool) -> XalRespair:
    idx = xal_as_index_top_defs(forms, {}, {})
    dmap = head(idx)
    dups = tail(idx)
    return xal_as_extract_qdefs_loop(qnames, dmap, dups, standalone_p, 4096, None)

# Tail-recursively extracts and concatenates each requested quoted-def name in order under a shared 4096-form cap.
# local
def xal_as_extract_qdefs_loop(qnames: list[str], dmap: dict[str, Any], dups: dict[str, bool], standalone_p: bool, rem: int, acc: list[Any]) -> XalRespair:
    if (qnames is None):
        return cons(True, reverse(acc))
    else:
        return xal_let_ok(
            (res(xal_as_expand_one_qdef(head(qnames), dmap, dups, standalone_p, 0, {}, rem)))(),
            xal_as_extract_qdefs_loop(tail(qnames), dmap, dups, standalone_p, tail(res), xal_rev_append(reverse(head(res)), acc))
        )

# Returns byte width of a struct-layout field type or an error diagnostic.
# local
def xal_as_field_width(ty: Any) -> XalRespair:
    if al_eq(ty, sym("u8")):
        return cons(True, 1)
    elif al_eq(ty, sym("u16")):
        return cons(True, 2)
    elif al_eq(ty, sym("u32")):
        return cons(True, 4)
    elif (al_eq(ty, sym("u64")) or al_eq(ty, sym("i64"))):
        return cons(True, 8)
    else:
        return cons(None, "Alien-S: struct-layout field type must be u8, u16, u32, u64, or i64")

# Rounds non-negative byte offset up to the next multiple of alignment `a`.
# local
def xal_as_align_up(off: int, a: int) -> int:
    r = (off % a)
    if al_num_eq(r, 0):
        return off
    else:
        return al_wrap((off + al_wrap((a - r))))

# Parses struct-layout fields into `(vec total-size max-align fields-list fields-map)`.
# local
def xal_as_parse_fields(fs: list[Any], packed_p: bool, off: int, maxa: int, flist: list[list[Any]], fmap: dict[str, list[Any]]) -> XalRespair:
    if (fs is None):
        tot = (off if al_truthy(packed_p) else xal_as_align_up(off, maxa))
        if (tot > 65536):
            return cons(None, "Alien-S: struct-layout exceeds 65536-byte limit")
        else:
            return cons(True, [tot, maxa, reverse(flist), fmap])
    else:
        f = head(fs)
        if (not (pairp(f) and al_truthy(xal_proper_list_p(f)) and al_num_eq(xal_proper_list_len(f), 2))):
            return cons(None, "Alien-S: expected (field type) in struct-layout")
        else:
            return xal_let_ok(
                fnm(xal_as_valid_name(head(f)))(w(xal_as_field_width(nth(1, f)))),
                (
                    cons(None, ("Alien-S: duplicate struct field " + fnm))
                    if (fnm in fmap)
                    else (
                        lambda fa:
                            (
                                lambda aoff:
                                    (
                                        lambda nmaxa:
                                            (
                                                lambda frec:
                                                    xal_as_parse_fields(tail(fs), packed_p, al_wrap((aoff + w)), nmaxa, cons(frec, flist), map_put(fmap, fnm, frec))
                                            )([fnm, aoff, w, nth(1, f)])
                                    )((fa if (fa > maxa) else maxa))
                            )(xal_as_align_up(off, fa))
                    )((1 if al_truthy(packed_p) else w))
                )
            )

# Parses one `(struct-layout [:packed] Name (field ty) ...)` form.
# local
def xal_as_parse_struct(form: list[Any], smap: dict[str, list[Any]]) -> XalRespair:
    rest = tail(form)
    packed_p = (pairp(rest) and (symbolp(head(rest)) and al_equal(symbol_to_string(head(rest)), ":packed")))
    after = (tail(rest) if al_truthy(packed_p) else rest)
    if (not (pairp(after) and pairp(tail(after)))):
        return cons(None, "Alien-S: expected (struct-layout [:packed] Name (field ty) ...)")
    else:
        return xal_let_ok(
            snm(xal_as_valid_name(head(after)))(),
            (
                cons(None, ("Alien-S: duplicate struct-layout " + snm))
                if (snm in smap)
                else xal_let_ok(
                    (desc(xal_as_parse_fields(tail(after), packed_p, 0, 1, None, {})))(),
                    cons(True, [snm, al_at(desc, 0), al_at(desc, 1), packed_p, al_at(desc, 2), al_at(desc, 3)])
                )
            )
        )

# Parses a leaf parameter list, validating types, duplicates, and the module-mode 6-word ABI cap.
# local
def xal_as_parse_params(ps: list[Any], standalone_p: bool, seen: dict[str, bool], nwords: int, acc: list[list[Any]]) -> XalRespair:
    if (ps is None):
        if ((not al_truthy(standalone_p)) and (nwords > 6)):
            return cons(None, "Alien-S: leaf exceeds 6 flattened ABI parameter words")
        else:
            return cons(True, reverse(acc))
    else:
        p = head(ps)
        if (not (pairp(p) and al_truthy(xal_proper_list_p(p)) and al_num_eq(xal_proper_list_len(p), 2))):
            return cons(None, "Alien-S: expected (name type) parameter")
        else:
            return xal_let_ok(
                nm(xal_as_valid_name(head(p)))(),
                (
                    cons(None, ("Alien-S: duplicate parameter " + nm))
                    if (nm in seen)
                    else (
                        lambda ty:
                            (xal_as_parse_params(tail(ps), standalone_p, map_put(seen, nm, True), al_wrap((nwords + 1)), cons([nm, sym("i64")], acc)) if al_eq(ty, sym("i64")) else (xal_as_parse_params(tail(ps), standalone_p, map_put(seen, nm, True), al_wrap((nwords + 2)), cons([nm, sym("slice-ro")], acc)) if al_equal(ty, [sym("slice"), sym("u8")]) else (xal_as_parse_params(tail(ps), standalone_p, map_put(seen, nm, True), al_wrap((nwords + 2)), cons([nm, sym("slice-mut")], acc)) if al_equal(ty, [sym("slice"), sym("u8"), sym("mut")]) else cons(None, "Alien-S: expected i64, (slice u8), or (slice u8 mut) parameter"))))
                    )(nth(1, p))
                )
            )

# Validates optional `(attrs ...)` clause (only `isr` supported) immediately after `-> i64`.
# local
def xal_as_check_attrs(as_: list[Any], isr_p: bool) -> XalRespair:
    if (as_ is None):
        return cons(True, isr_p)
    elif al_eq(head(as_), sym("isr")):
        return xal_as_check_attrs(tail(as_), True)
    else:
        return cons(None, ("Alien-S: unsupported leaf attribute " + format_sexp(head(as_))))

# Parses optional `(attrs isr)` and returns `(cons isr-p body-stmts)` requiring at least one statement.
# local
def xal_as_parse_attrs(tail_2: list[Any]) -> XalRespair:
    if (pairp(tail_2) and
        pairp(head(tail_2)) and
        al_truthy(xal_proper_list_p(head(tail_2))) and
        al_eq(head(head(tail_2)), sym("attrs"))):
        body = tail(tail_2)
        if (body is None):
            return cons(None, "Alien-S: missing body statements after (attrs ...)")
        else:
            return xal_let_ok((isr_p(xal_as_check_attrs(tail(head(tail_2)), None)))(), cons(True, cons(isr_p, body)))
    elif (tail_2 is None):
        return cons(None, "Alien-S: missing body statements in leaf")
    else:
        return cons(True, cons(None, tail_2))

# Registers emitted struct constant names (`<S>_sizeof`, `<S>_off_<f>`) in `lean-seen`, failing closed on collision.
# local
def xal_as_reserve_struct_defs(srec: list[Any], lean_seen: dict[str, bool]) -> XalRespair:
    return xal_let_ok(
        (sid(xal_as_lean_def_ident(al_at(srec, 0))))(),
        (
            lambda sznm:
                (
                    cons(None, ("Alien-S: emitted Lean definition collision on " + sznm))
                    if (sznm in lean_seen)
                    else xal_as_reserve_field_defs(sid, al_at(srec, 4), map_put(lean_seen, sznm, True))
                )
        )((sid + "_sizeof"))
    )

# Registers emitted `<S>_off_<field>` constant names in `lean-seen`, failing closed on collision.
# local
def xal_as_reserve_field_defs(sid: str, flist: list[list[Any]], lean_seen: dict[str, bool]) -> XalRespair:
    if (flist is None):
        return cons(True, lean_seen)
    else:
        return xal_let_ok(
            (fid(xal_as_lean_def_ident(al_at(head(flist), 0))))(),
            (
                lambda onm:
                    (
                        cons(None, ("Alien-S: emitted Lean definition collision on " + onm))
                        if (onm in lean_seen)
                        else xal_as_reserve_field_defs(sid, tail(flist), map_put(lean_seen, onm, True))
                    )
            )((sid + "_off_" + fid))
        )

# Scans module forms into `(vec structs-list structs-map raw-leaves-list raw-leaves-map)`, checking Lean def collisions.
# local
def xal_as_scan_forms(forms: list[Any], standalone_p: bool, slist: list[list[Any]], smap: dict[str, list[Any]], llist: list[list[Any]], lmap: dict[str, list[Any]], lean_seen: dict[str, bool]) -> XalRespair:
    if (forms is None):
        return cons(True, [reverse(slist), smap, reverse(llist), lmap])
    else:
        f = head(forms)
        if (not (pairp(f) and al_truthy(xal_proper_list_p(f)) and pairp(tail(f)))):
            return cons(None, "Alien-S: expected (struct-layout ...) or (def ...) form")
        elif al_eq(head(f), sym("struct-layout")):
            if al_truthy(standalone_p):
                return cons(None, "Alien-S: struct-layout is not allowed in --standalone-leaves mode")
            else:
                return xal_let_ok(
                    (srec(xal_as_parse_struct(f, smap)))(lseen1(xal_as_reserve_struct_defs(srec, lean_seen))),
                    xal_as_scan_forms(tail(forms), standalone_p, cons(srec, slist), map_put(smap, al_at(srec, 0), srec), llist, lmap, lseen1)
                )
        elif (al_eq(head(f), sym("def")) and
            (xal_proper_list_len(f) >= 6) and
            al_truthy(xal_proper_list_p(nth(2, f))) and
            al_eq(nth(3, f), sym("->")) and
            al_eq(nth(4, f), sym("i64"))):
            return xal_let_ok(
                (nm(xal_as_check_leaf_name(nth(1, f), standalone_p)))(lid(xal_as_lean_def_ident(nm))),
                (cons(None, ("Alien-S: duplicate leaf def " + nm)) if (nm in lmap) else (cons(None, ("Alien-S: emitted Lean definition collision on " + lid)) if (lid in lean_seen) else xal_let_ok(
                    (params(xal_as_parse_params(nth(2, f), standalone_p, {}, 0, None)))(ab(xal_as_parse_attrs(tail(tail(tail(tail(tail(f)))))))),
                    (
                        lambda lrec:
                            xal_as_scan_forms(tail(forms), standalone_p, slist, smap, cons(lrec, llist), map_put(lmap, nm, lrec), map_put(lean_seen, lid, True))
                    )([nm, params, head(ab), tail(ab)])
                )))
            )
        else:
            return cons(None, "Alien-S: expected (struct-layout ...) or (def name (params...) -> i64 ...)")

# Pushes let/let* initializer expressions onto a dependency-collection worklist.
# local
def xal_as_push_let_inits(bs: Any, stk: list[Any]) -> list[Any]:
    if (not pairp(bs)):
        return stk
    else:
        b = head(bs)
        return xal_as_push_let_inits(tail(bs), (
            cons(nth(2, b), stk)
            if (pairp(b) and al_truthy(xal_proper_list_p(b)) and al_num_eq(xal_proper_list_len(b), 3))
            else stk
        ))

# Collects `(callees . structs)` referenced by a leaf body worklist for DAG sorting and --roots shaking.
# local
def xal_as_collect_refs(stk: list[Any], cset: dict[str, bool], clist: list[str], sset: dict[str, bool]) -> tuple[list[str], dict[str, bool]]:
    if (stk is None):
        return cons(reverse(clist), sset)
    else:
        x = head(stk)
        rest = tail(stk)
        if (not (pairp(x) and al_truthy(xal_proper_list_p(x)))):
            return xal_as_collect_refs(rest, cset, clist, sset)
        else:
            op = head(x)
            args = tail(x)
            if ((al_eq(op, sym("let")) or al_eq(op, sym("let*"))) and pairp(args)):
                return xal_as_collect_refs(xal_as_push_let_inits(head(args), xal_append_fast(tail(args), rest)), cset, clist, sset)
            elif (al_eq(op, sym("let-mv")) and pairp(args) and pairp(tail(args))):
                return xal_as_collect_refs(xal_append_fast(tail(args), rest), cset, clist, sset)
            elif (al_eq(op, sym("call-leaf")) and pairp(args) and symbolp(head(args))):
                cnm = symbol_to_string(head(args))
                ncset = map_put(cset, cnm, True)
                nclist = (clist if (cnm in cset) else cons(cnm, clist))
                return xal_as_collect_refs(xal_append_fast(tail(args), rest), ncset, nclist, sset)
            elif ((al_eq(op, sym("sizeof")) or
                    al_eq(op, sym("offsetof")) or
                    al_eq(op, sym("field-get")) or
                    al_eq(op, sym("field-put!"))) and
                pairp(args) and
                symbolp(head(args))):
                snm = symbol_to_string(head(args))
                return xal_as_collect_refs(xal_append_fast(tail(args), rest), cset, clist, map_put(sset, snm, True))
            else:
                return xal_as_collect_refs(xal_append_fast(args, rest), cset, clist, sset)

# Depth-first topological sort of the call-leaf DAG (callees before callers), rejecting cycles and unknown callees.
# local
def xal_as_topo_dfs(stk: list[tuple[str, str]], edges: dict[str, list[str]], lmap: dict[str, list[Any]], marks: dict[str, str], order: list[str]) -> XalRespair:
    if (stk is None):
        return cons(True, cons(marks, order))
    else:
        top = head(stk)
        kind = head(top)
        nm = tail(top)
        mk = al_map_get_or(marks, nm, None)
        if al_eq(kind, sym("done")):
            return xal_as_topo_dfs(tail(stk), edges, lmap, map_put(marks, nm, sym("black")), cons(nm, order))
        elif al_eq(mk, sym("gray")):
            return cons(None, ("Alien-S: recursive call-leaf cycle involving " + nm))
        elif al_eq(mk, sym("black")):
            return xal_as_topo_dfs(tail(stk), edges, lmap, marks, order)
        elif (not (nm in lmap)):
            return cons(None, ("Alien-S: unknown call-leaf callee " + nm))
        else:
            cs = al_map_get_or(edges, nm, None)
            return xal_as_topo_dfs(xal_as_push_visits(cs, cons(cons(sym("done"), nm), tail(stk))), edges, lmap, map_put(marks, nm, sym("gray")), order)

# Pushes `(cons 'visit callee)` entries in reverse so left-to-right callee order is preserved.
# local
def xal_as_push_visits(cs: list[str], stk: list[tuple[str, str]]) -> list[tuple[str, str]]:
    if (cs is None):
        return stk
    else:
        return xal_as_push_visits(tail(cs), cons(cons(sym("visit"), head(cs)), stk))

# Runs topological DFS over all requested root names (or all module leaves), returning callees-first order.
# local
def xal_as_topo_order(roots: list[str], edges: dict[str, list[str]], lmap: dict[str, list[Any]], marks: dict[str, str], order: list[str]) -> XalRespair:
    if (roots is None):
        return cons(True, reverse(order))
    else:
        r = head(roots)
        if (not (r in lmap)):
            return cons(None, ("Alien-S: unknown --roots leaf " + r))
        else:
            return xal_let_ok(
                (res(xal_as_topo_dfs([cons(sym("visit"), r)], edges, lmap, marks, order)))(),
                xal_as_topo_order(tail(roots), edges, lmap, head(res), tail(res))
            )

# Builds `(edges . struct-refs)` maps for all scanned raw leaves.
# local
def xal_as_build_dep_maps(llist: list[list[Any]], edges: dict[str, list[str]], srefs: dict[str, dict[str, bool]]) -> tuple[dict[str, list[str]], dict[str, dict[str, bool]]]:
    if (llist is None):
        return cons(edges, srefs)
    else:
        l = head(llist)
        nm = al_at(l, 0)
        refs = xal_as_collect_refs(al_at(l, 3), {}, None, {})
        return xal_as_build_dep_maps(tail(llist), map_put(edges, nm, head(refs)), map_put(srefs, nm, tail(refs)))

# Collects the union of struct names referenced by the retained leaf list.
# local
def xal_as_union_struct_refs(names: list[str], srefs: dict[str, dict[str, bool]], acc: dict[str, bool]) -> dict[str, bool]:
    if (names is None):
        return acc
    else:
        return xal_as_union_struct_refs(tail(names), srefs, xal_as_merge_bool_map(map_keys(al_map_get_or(srefs, head(names), {})), acc))

# Inserts every key in `ks` into boolean set `acc`.
# local
def xal_as_merge_bool_map(ks: list[str], acc: dict[str, bool]) -> dict[str, bool]:
    if (ks is None):
        return acc
    else:
        return xal_as_merge_bool_map(tail(ks), map_put(acc, head(ks), True))

# Filters struct list to only structs present in `keep-set` when `--roots` shaking is active.
# local
def xal_as_filter_structs(slist: list[list[Any]], keep: dict[str, bool], acc: list[list[Any]]) -> list[list[Any]]:
    if (slist is None):
        return reverse(acc)
    else:
        s = head(slist)
        return xal_as_filter_structs(tail(slist), keep, (cons(s, acc) if (al_at(s, 0) in keep) else acc))

# Records a slice access kind bit (`1` RAM, `2` MMIO) in analysis state `st` (`vec skinds uses-io priv unchk`).
# local
def xal_as_mark_slice(st: list[Any], snm: str, bit: int) -> XalRespair:
    sk = al_at(st, 0)
    old = al_map_get_or(sk, snm, 0)
    nw = (old | bit)
    if al_num_eq(nw, 3):
        return cons(None, ("Alien-S: slice parameter " + snm + " cannot be used for both RAM and MMIO accesses"))
    else:
        return cons(True, [map_put(sk, snm, nw), al_at(st, 1), al_at(st, 2), al_at(st, 3)])

# Marks `uses-io` and/or `priv` flags on the leaf analysis state vector.
# local
def xal_as_mark_io(st: list[Any], io_p: bool, priv_p: bool) -> list[Any]:
    return [al_at(st, 0), al_or(al_at(st, 1), lambda: io_p), al_or(al_at(st, 2), lambda: priv_p), al_at(st, 3)]

# Marks `uses-unchecked` on the leaf analysis state vector.
# local
def xal_as_mark_unchk(st: list[Any]) -> list[Any]:
    return [al_at(st, 0), al_at(st, 1), al_at(st, 2), True]

# Looks up a binding in leaf lexical env (`map str sym`: `'i64`, `'slice-ro`, `'slice-mut`).
# local
def xal_as_env_get(x: Any, env: dict[str, str]) -> XalRespair:
    return xal_let_ok(
        nm(xal_as_valid_name(x))(),
        (
            cons(True, cons(nm, env.get(nm)))
            if (nm in env)
            else cons(None, ("Alien-S: unbound name " + nm))
        )
    )

# Resolves a slice parameter in `env`, requiring `(slice u8 mut)` when `need-mut` is true.
# local
def xal_as_check_slice_arg(x: Any, env: dict[str, str], need_mut: bool) -> XalRespair:
    return xal_let_ok(
        (b(xal_as_env_get(x, env)))(),
        (
            lambda nm, k:
                (cons(True, nm) if al_eq(k, sym("slice-mut")) else (cons(True, nm) if (al_eq(k, sym("slice-ro")) and (not al_truthy(need_mut))) else (cons(None, ("Alien-S: expected (slice u8 mut) parameter, got " + nm)) if al_truthy(need_mut) else cons(None, ("Alien-S: expected (slice u8) parameter, got " + nm)))))
        )(head(b), tail(b))
    )

# Validates an ISA intrinsic against `--isa-oracle`, architecture match, v1 exclusions, and sysreg rules.
# local
def xal_as_check_isa_op(op: str, want_kind: str, isa_oracle: str | None) -> XalRespair:
    info = xal_as_isa_info(op)
    if (info is None):
        return cons(None, ("Alien-S: unknown ISA intrinsic " + symbol_to_string(op)))
    elif (not al_eq(nth(1, info), want_kind)):
        return cons(None, ("Alien-S: wrong context for ISA intrinsic " + symbol_to_string(op)))
    elif (isa_oracle is None):
        return cons(
            None,
            ("Alien-S: privileged ISA intrinsic " + symbol_to_string(op) + " requires --isa-oracle <x86-64|aarch64>")
        )
    elif al_truthy(nth(4, info)):
        return cons(None, ("Alien-S: ISA intrinsic " + symbol_to_string(op) + " is excluded in v1 --isa-oracle"))
    elif (not al_equal(nth(0, info), isa_oracle)):
        return cons(
            None,
            ("Alien-S: ISA intrinsic " + symbol_to_string(op) + " does not match --isa-oracle " + isa_oracle)
        )
    else:
        return cons(True, info)

# Validates a sysreg symbol operand for `a64-mrs` (`"r"`) or `a64-msr!` (`"w"`).
# local
def xal_as_check_sysreg(sym_arg: Any, dir: str) -> XalRespair:
    if (not (symbolp(sym_arg) and (not (sym_arg is None)))):
        return cons(None, "Alien-S: a64-mrs/a64-msr! expects a system register symbol")
    else:
        nm = symbol_to_string(sym_arg)
        info = xal_as_sysreg_info(nm)
        if (info is None):
            return cons(None, ("Alien-S: disallowed or unknown AArch64 sysreg " + nm))
        elif (al_equal(dir, "r") and al_equal(tail(info), "wo")):
            return cons(None, ("Alien-S: cannot read write-only AArch64 sysreg " + nm))
        elif (al_equal(dir, "w") and al_equal(tail(info), "ro")):
            return cons(None, ("Alien-S: cannot write read-only AArch64 sysreg " + nm))
        else:
            return cons(True, head(info))

# Validates a list of `i64` expressions left-to-right, threading analysis state `st`.
# local
def xal_as_check_i64_list(xs: list[Any], env: dict[str, str], ctx: list[Any], st: list[Any]) -> XalRespair:
    if (xs is None):
        return cons(True, st)
    else:
        return xal_let_ok(
            (st1(xal_as_check_expr(head(xs), sym("i64"), env, ctx, st)))(),
            xal_as_check_i64_list(tail(xs), env, ctx, st1)
        )

# Validates a list of `bool` expressions left-to-right, threading analysis state `st`.
# local
def xal_as_check_bool_list(xs: list[Any], env: dict[str, str], ctx: list[Any], st: list[Any]) -> XalRespair:
    if (xs is None):
        return cons(True, st)
    else:
        return xal_let_ok(
            (st1(xal_as_check_expr(head(xs), sym("bool"), env, ctx, st)))(),
            xal_as_check_bool_list(tail(xs), env, ctx, st1)
        )

# Validates `(call-leaf callee arg...)` arguments, aliasing rules, ISR rules, and propagates slice kinds & io.
# local
def xal_as_check_call_args(args: list[Any], cparams: list[list[Any]], cskinds: dict[str, int], env: dict[str, str], ctx: list[Any], seen: dict[str, bool], st: list[Any]) -> XalRespair:
    if ((args is None) and (cparams is None)):
        return cons(True, st)
    elif ((args is None) or (cparams is None)):
        return cons(None, "Alien-S: call-leaf argument count mismatch")
    else:
        a = head(args)
        cp = head(cparams)
        pnm = al_at(cp, 0)
        pk = al_at(cp, 1)
        if al_eq(pk, sym("i64")):
            return xal_let_ok(
                (st1(xal_as_check_expr(a, sym("i64"), env, ctx, st)))(),
                xal_as_check_call_args(tail(args), tail(cparams), cskinds, env, ctx, seen, st1)
            )
        else:
            is_mut = al_eq(pk, sym("slice-mut"))
            return xal_let_ok(
                (snm(xal_as_check_slice_arg(a, env, is_mut)))(),
                (
                    cons(None, ("Alien-S: call-leaf passes same slice twice with mutable access: " + snm))
                    if ((snm in seen) and (al_truthy(is_mut) or al_truthy(seen.get(snm))))
                    else (
                        lambda ckind, seen1:
                            xal_let_ok(
                                (st1(xal_as_mark_slice(st, snm, ckind)))(),
                                xal_as_check_call_args(tail(args), tail(cparams), cskinds, env, ctx, seen1, st1)
                            )
                    )(al_map_get_or(cskinds, pnm, 0), map_put(seen, snm, (is_mut if al_truthy(is_mut) else al_map_get_or(seen, snm, None))))
                )
            )

# Validates a `(call-leaf callee arg...)` expression against already-analyzed callees in `ctx`.
# local
def xal_as_check_call_leaf(x: list[Any], env: dict[str, str], ctx: list[Any], st: list[Any]) -> XalRespair:
    standalone_p = al_at(ctx, 0)
    analyzed = al_at(ctx, 4)
    caller_isr = al_at(ctx, 5)
    if al_truthy(standalone_p):
        return cons(None, "Alien-S: call-leaf is not allowed in --standalone-leaves mode")
    else:
        return xal_let_ok(
            (cnm(xal_as_valid_name(nth(1, x))))(),
            (
                cons(None, ("Alien-S: unknown call-leaf callee " + cnm))
                if (not (cnm in analyzed))
                else (
                    lambda cal:
                        (
                            lambda cparams:
                                (
                                    lambda cisr:
                                        (
                                            lambda cio:
                                                (
                                                    lambda csk:
                                                        (
                                                            cons(None, ("Alien-S: ISR leaf cannot call non-ISR leaf " + cnm))
                                                            if (al_truthy(caller_isr) and (not al_truthy(cisr)))
                                                            else xal_let_ok(
                                                                (st1(xal_as_check_call_args(tail(tail(x)), cparams, csk, env, ctx, {}, st)))(),
                                                                cons(True, xal_as_mark_io(st1, cio, None))
                                                            )
                                                        )
                                                )(al_at(cal, 5))
                                        )(al_at(cal, 4))
                                )(al_at(cal, 2))
                        )(al_at(cal, 1))
                )(analyzed.get(cnm))
            )
        )

# Validates a Typed Alien-S slice read, field-get, atomic read/rmw, or MMIO load expression.
# local
def xal_as_check_mem_expr(x: list[Any], op: str, n: int, env: dict[str, str], ctx: list[Any], st: list[Any]) -> XalRespair:
    smap = al_at(ctx, 1)
    mmio_model = al_at(ctx, 2)
    isa_oracle = al_at(ctx, 3)
    model_unchk = al_at(ctx, 6)
    if (al_eq(op, sym("len")) and al_num_eq(n, 2)):
        return xal_let_ok((_snm(xal_as_check_slice_arg(nth(1, x), env, None)))(), cons(True, st))
    elif (al_eq(op, sym("at-unchecked")) and al_num_eq(n, 3)):
        if (not al_truthy(model_unchk)):
            return cons(None, "Alien-S: at-unchecked fails closed without --model-unchecked-as-checked")
        else:
            return xal_let_ok(
                (snm(xal_as_check_slice_arg(nth(1, x), env, None)))(
                    st1(xal_as_check_expr(nth(2, x), sym("i64"), env, ctx, st)),
                    st2(xal_as_mark_slice(st1, snm, 1))
                ),
                cons(True, xal_as_mark_unchk(st2))
            )
    elif ((al_eq(op, sym("at")) or
            al_eq(op, sym("load-u16")) or
            al_eq(op, sym("load-u32")) or
            al_eq(op, sym("load-u64")) or
            al_eq(op, sym("atomic-load-acq-u64"))) and
        al_num_eq(n, 3)):
        return xal_let_ok(
            (snm(xal_as_check_slice_arg(nth(1, x), env, None)))(st1(xal_as_check_expr(nth(2, x), sym("i64"), env, ctx, st))),
            xal_as_mark_slice(st1, snm, 1)
        )
    elif (al_eq(op, sym("atomic-xadd-u64!")) and al_num_eq(n, 4)):
        return xal_let_ok(
            (snm(xal_as_check_slice_arg(nth(1, x), env, True)))(st1(xal_as_check_i64_list([nth(2, x), nth(3, x)], env, ctx, st))),
            xal_as_mark_slice(st1, snm, 1)
        )
    elif (al_eq(op, sym("atomic-cas-u64!")) and al_num_eq(n, 5)):
        return xal_let_ok(
            (snm(xal_as_check_slice_arg(nth(1, x), env, True)))(st1(xal_as_check_i64_list([nth(2, x), nth(3, x), nth(4, x)], env, ctx, st))),
            xal_as_mark_slice(st1, snm, 1)
        )
    elif ((al_eq(op, sym("mmio-load-u8")) or
            al_eq(op, sym("mmio-load-u16")) or
            al_eq(op, sym("mmio-load-u32")) or
            al_eq(op, sym("mmio-load-u64"))) and
        al_num_eq(n, 3)):
        return xal_let_ok(
            (snm(xal_as_check_slice_arg(nth(1, x), env, None)))(
                st1(xal_as_check_expr(nth(2, x), sym("i64"), env, ctx, st)),
                st2(xal_as_mark_slice(st1, snm, 2))
            ),
            cons(True, xal_as_mark_io(st2, xal_as_io_active_p(op, mmio_model, isa_oracle), None))
        )
    elif (al_eq(op, sym("field-get")) and al_num_eq(n, 5)):
        if al_truthy(al_at(ctx, 0)):
            return cons(None, "Alien-S: field-get is not allowed in --standalone-leaves mode")
        else:
            return xal_let_ok(
                (snm(xal_as_valid_name(nth(1, x))))(
                    fnm(xal_as_valid_name(nth(2, x))),
                    slnm(xal_as_check_slice_arg(nth(3, x), env, None))
                ),
                (cons(None, ("Alien-S: unknown struct-layout " + snm)) if (not (snm in smap)) else (cons(None, ("Alien-S: unknown field " + fnm + " in " + snm)) if (not (fnm in al_at(smap.get(snm), 5))) else xal_let_ok(
                    (st1(xal_as_check_expr(nth(4, x), sym("i64"), env, ctx, st)))(),
                    xal_as_mark_slice(st1, slnm, 1)
                )))
            )
    else:
        return cons(None, ("Alien-S: unsupported memory expression " + symbol_to_string(op)))

# Validates an expression against expected type `want` (`'i64` or `'bool`) and threads slice/io analysis state.
# local
def xal_as_check_expr(x: Any, want: str, env: dict[str, str], ctx: list[Any], st: list[Any]) -> XalRespair:
    if f64p(x):
        return cons(None, "Alien-S: f64 literals are not supported")
    elif numberp(x):
        if (not al_eq(want, sym("i64"))):
            return cons(None, "Alien-S: expected bool expression, got integer literal")
        elif ((x < -9223372036854775808) or (x > 9223372036854775807)):
            return cons(None, "Alien-S: i64 literal out of range")
        else:
            return cons(True, st)
    elif symbolp(x):
        return xal_let_ok(
            (b(xal_as_env_get(x, env)))(),
            (cons(None, "Alien-S: a slice is not a scalar; use len or at") if (not al_eq(tail(b), sym("i64"))) else (cons(None, "Alien-S: expected bool expression, got i64") if (not al_eq(want, sym("i64"))) else cons(True, st)))
        )
    elif (not (pairp(x) and al_truthy(xal_proper_list_p(x)) and symbolp(head(x)))):
        return cons(None, "Alien-S: invalid expression form")
    else:
        return xal_as_check_expr_form(x, head(x), xal_proper_list_len(x), want, env, ctx, st)

# Dispatches compound expression validation by operator head.
# local
def xal_as_check_expr_form(x: list[Any], op: str, n: int, want: str, env: dict[str, str], ctx: list[Any], st: list[Any]) -> XalRespair:
    if (al_eq(op, sym("and")) or al_eq(op, sym("or"))):
        if ((not al_eq(want, sym("bool"))) or (n < 2)):
            return cons(None, "Alien-S: and/or require bool context and >= 1 operand")
        else:
            return xal_as_check_bool_list(tail(x), env, ctx, st)
    elif al_eq(op, sym("not")):
        if ((not al_eq(want, sym("bool"))) or (not al_num_eq(n, 2))):
            return cons(None, "Alien-S: not requires bool context and 1 operand")
        else:
            return xal_as_check_expr(nth(1, x), sym("bool"), env, ctx, st)
    elif (al_eq(op, sym("=")) or
        al_eq(op, sym("!=")) or
        al_eq(op, sym("<")) or
        al_eq(op, sym("<=")) or
        al_eq(op, sym(">")) or
        al_eq(op, sym(">=")) or
        al_eq(op, sym("u<")) or
        al_eq(op, sym("u<=")) or
        al_eq(op, sym("u>")) or
        al_eq(op, sym("u>="))):
        if ((not al_eq(want, sym("bool"))) or (not al_num_eq(n, 3))):
            return cons(
                None,
                ("Alien-S: comparison " + symbol_to_string(op) + " requires bool context and 2 operands")
            )
        else:
            return xal_as_check_i64_list([nth(1, x), nth(2, x)], env, ctx, st)
    elif (not al_eq(want, sym("i64"))):
        return cons(None, ("Alien-S: expected bool expression, got i64 form " + symbol_to_string(op)))
    elif (al_eq(op, sym("+")) or
        al_eq(op, sym("-")) or
        al_eq(op, sym("*")) or
        al_eq(op, sym("umulh")) or
        al_eq(op, sym("mulh")) or
        al_eq(op, sym("bit-and")) or
        al_eq(op, sym("bit-or")) or
        al_eq(op, sym("bit-xor")) or
        al_eq(op, sym("shl")) or
        al_eq(op, sym("shr")) or
        al_eq(op, sym("sar"))):
        if (not al_num_eq(n, 3)):
            return cons(None, ("Alien-S: binary op " + symbol_to_string(op) + " requires 2 operands"))
        else:
            return xal_as_check_i64_list([nth(1, x), nth(2, x)], env, ctx, st)
    elif (al_eq(op, sym("ctz")) or
        al_eq(op, sym("clz")) or
        al_eq(op, sym("popcnt")) or
        al_eq(op, sym("popcnt-swar")) or
        al_eq(op, sym("bswap64")) or
        al_eq(op, sym("neg")) or
        al_eq(op, sym("bit-not"))):
        if (not al_num_eq(n, 2)):
            return cons(None, ("Alien-S: unary op " + symbol_to_string(op) + " requires 1 operand"))
        elif (al_eq(op, sym("popcnt")) and al_truthy(al_at(ctx, 5))):
            return cons(None, "Alien-S: popcnt is not ISR-safe; use popcnt-swar in (attrs isr) leaves")
        else:
            return xal_as_check_expr(nth(1, x), sym("i64"), env, ctx, st)
    elif al_eq(op, sym("if")):
        if (not al_num_eq(n, 4)):
            return cons(None, "Alien-S: expression if requires (if cond then else)")
        else:
            return xal_let_ok(
                (st1(xal_as_check_expr(nth(1, x), sym("bool"), env, ctx, st)))(st2(xal_as_check_expr(nth(2, x), sym("i64"), env, ctx, st1))),
                xal_as_check_expr(nth(3, x), sym("i64"), env, ctx, st2)
            )
    elif (al_eq(op, sym("sizeof")) and al_num_eq(n, 2)):
        if al_truthy(al_at(ctx, 0)):
            return cons(None, "Alien-S: sizeof is not allowed in --standalone-leaves mode")
        else:
            return xal_let_ok(
                (snm(xal_as_valid_name(nth(1, x))))(),
                (
                    cons(True, st)
                    if (snm in al_at(ctx, 1))
                    else cons(None, ("Alien-S: unknown struct-layout " + snm))
                )
            )
    elif (al_eq(op, sym("offsetof")) and al_num_eq(n, 3)):
        if al_truthy(al_at(ctx, 0)):
            return cons(None, "Alien-S: offsetof is not allowed in --standalone-leaves mode")
        else:
            return xal_let_ok(
                (snm(xal_as_valid_name(nth(1, x))))(fnm(xal_as_valid_name(nth(2, x)))),
                (cons(None, ("Alien-S: unknown struct-layout " + snm)) if (not (snm in al_at(ctx, 1))) else (cons(None, ("Alien-S: unknown field " + fnm + " in " + snm)) if (not (fnm in al_at((al_at(ctx, 1)).get(snm), 5))) else cons(True, st)))
            )
    elif (al_eq(op, sym("call-leaf")) and (n >= 2)):
        return xal_as_check_call_leaf(x, env, ctx, st)
    elif (not (xal_as_isa_info(op) is None)):
        return xal_as_check_isa_expr(x, op, n, env, ctx, st)
    else:
        return xal_as_check_mem_expr(x, op, n, env, ctx, st)

# Validates a single-value ISA intrinsic expression (`a64-mrs`, `x64-in*`, `x64-rdmsr`, `x64-rdtsc`).
# local
def xal_as_check_isa_expr(x: list[Any], op: str, n: int, env: dict[str, str], ctx: list[Any], st: list[Any]) -> XalRespair:
    return xal_let_ok(
        (info(xal_as_check_isa_op(op, sym("expr"), al_at(ctx, 3))))(),
        (
            lambda nargs:
                (cons(None, ("Alien-S: wrong operand count for " + symbol_to_string(op))) if (not al_num_eq(al_wrap((n - 1)), nargs)) else (xal_let_ok((_sr(xal_as_check_sysreg(nth(1, x), "r")))(), cons(True, xal_as_mark_io(st, True, True))) if al_eq(op, sym("a64-mrs")) else xal_let_ok(
                    (st1(xal_as_check_i64_list(tail(x), env, ctx, st)))(),
                    cons(True, xal_as_mark_io(st1, True, True))
                )))
        )(nth(2, info))
    )

# Validates parallel `let` bindings in `outer-env` (rejecting duplicates) and returns `(cons body-env st)`.
# local
def xal_as_check_let_binds(bs: list[Any], outer: dict[str, str], benv: dict[str, str], seen: dict[str, bool], ctx: list[Any], st: list[Any]) -> XalRespair:
    if (bs is None):
        return cons(True, cons(benv, st))
    else:
        b = head(bs)
        if (not (pairp(b) and
            al_truthy(xal_proper_list_p(b)) and
            al_num_eq(xal_proper_list_len(b), 3) and
            al_eq(nth(1, b), sym("i64")))):
            return cons(None, "Alien-S: expected (name i64 initializer)")
        else:
            return xal_let_ok(
                nm(xal_as_valid_name(head(b)))(),
                (
                    cons(None, ("Alien-S: duplicate let binding " + nm))
                    if (nm in seen)
                    else xal_let_ok(
                        (st1(xal_as_check_expr(nth(2, b), sym("i64"), outer, ctx, st)))(),
                        xal_as_check_let_binds(tail(bs), outer, map_put(benv, nm, sym("i64")), map_put(seen, nm, True), ctx, st1)
                    )
                )
            )

# Validates sequential `let*` bindings and returns `(cons body-env st)`.
# local
def xal_as_check_letstar_binds(bs: list[Any], env: dict[str, str], ctx: list[Any], st: list[Any]) -> XalRespair:
    if (bs is None):
        return cons(True, cons(env, st))
    else:
        b = head(bs)
        if (not (pairp(b) and
            al_truthy(xal_proper_list_p(b)) and
            al_num_eq(xal_proper_list_len(b), 3) and
            al_eq(nth(1, b), sym("i64")))):
            return cons(None, "Alien-S: expected (name i64 initializer)")
        else:
            return xal_let_ok(
                nm(xal_as_valid_name(head(b)))(st1(xal_as_check_expr(nth(2, b), sym("i64"), env, ctx, st))),
                xal_as_check_letstar_binds(tail(bs), map_put(env, nm, sym("i64")), ctx, st1)
            )

# Validates `(let-mv ((nm i64) ...) <mv-isa> body...)` bindings and multi-value ISA form.
# local
def xal_as_check_mv_binds(bs: list[Any], env: dict[str, str], seen: dict[str, bool]) -> XalRespair:
    if (bs is None):
        return cons(True, env)
    else:
        b = head(bs)
        if (not (pairp(b) and
            al_truthy(xal_proper_list_p(b)) and
            al_num_eq(xal_proper_list_len(b), 2) and
            al_eq(nth(1, b), sym("i64")))):
            return cons(None, "Alien-S: let-mv binding must be (name i64)")
        else:
            return xal_let_ok(
                nm(xal_as_valid_name(head(b)))(),
                (
                    cons(None, ("Alien-S: duplicate let-mv binding " + nm))
                    if (nm in seen)
                    else xal_as_check_mv_binds(tail(bs), map_put(env, nm, sym("i64")), map_put(seen, nm, True))
                )
            )

# Validates a void ISA statement (`a64-msr!`, `x64-out*!`, `x64-wrmsr!`, barriers, cache ops).
# local
def xal_as_check_isa_stmt(x: list[Any], op: str, n: int, env: dict[str, str], ctx: list[Any], st: list[Any]) -> XalRespair:
    return xal_let_ok(
        (info(xal_as_check_isa_op(op, sym("stmt"), al_at(ctx, 3))))(),
        (
            lambda nargs:
                (cons(None, ("Alien-S: wrong operand count for " + symbol_to_string(op))) if (not al_num_eq(al_wrap((n - 1)), nargs)) else (xal_let_ok(
                    (_sr(xal_as_check_sysreg(nth(1, x), "w")))(st1(xal_as_check_expr(nth(2, x), sym("i64"), env, ctx, st))),
                    cons(True, cons(None, xal_as_mark_io(st1, True, True)))
                ) if al_eq(op, sym("a64-msr!")) else xal_let_ok(
                    (st1(xal_as_check_i64_list(tail(x), env, ctx, st)))(),
                    cons(True, cons(None, xal_as_mark_io(st1, True, True)))
                )))
        )(nth(2, info))
    )

# Validates a statement list, returning `(cons always-returns-p st)`.
# local
def xal_as_check_stmts(xs: list[Any], env: dict[str, str], ctx: list[Any], in_loop: bool, ret_p: bool, st: list[Any]) -> XalRespair:
    if (xs is None):
        return cons(True, cons(ret_p, st))
    else:
        return xal_let_ok(
            (r(xal_as_check_stmt(head(xs), env, ctx, in_loop, st)))(),
            xal_as_check_stmts(tail(xs), env, ctx, in_loop, (ret_p if al_truthy(ret_p) else head(r)), tail(r))
        )

# Validates a memory-write, atomic, or fence statement, returning `(cons nil st)`.
# local
def xal_as_check_mem_stmt(x: list[Any], op: str, n: int, env: dict[str, str], ctx: list[Any], st: list[Any]) -> XalRespair:
    smap = al_at(ctx, 1)
    mmio_model = al_at(ctx, 2)
    isa_oracle = al_at(ctx, 3)
    if ((al_eq(op, sym("put!")) or
            al_eq(op, sym("put-u16!")) or
            al_eq(op, sym("put-u32!")) or
            al_eq(op, sym("put-u64!")) or
            al_eq(op, sym("atomic-store-rel-u64!")) or
            al_eq(op, sym("atomic-xadd-u64!"))) and
        al_num_eq(n, 4)):
        return xal_let_ok(
            (snm(xal_as_check_slice_arg(nth(1, x), env, True)))(
                st1(xal_as_check_i64_list([nth(2, x), nth(3, x)], env, ctx, st)),
                st2(xal_as_mark_slice(st1, snm, 1))
            ),
            cons(True, cons(None, st2))
        )
    elif (al_eq(op, sym("atomic-cas-u64!")) and al_num_eq(n, 5)):
        return xal_let_ok(
            (snm(xal_as_check_slice_arg(nth(1, x), env, True)))(
                st1(xal_as_check_i64_list([nth(2, x), nth(3, x), nth(4, x)], env, ctx, st)),
                st2(xal_as_mark_slice(st1, snm, 1))
            ),
            cons(True, cons(None, st2))
        )
    elif ((al_eq(op, sym("mmio-put-u8!")) or
            al_eq(op, sym("mmio-put-u16!")) or
            al_eq(op, sym("mmio-put-u32!")) or
            al_eq(op, sym("mmio-put-u64!"))) and
        al_num_eq(n, 4)):
        return xal_let_ok(
            (snm(xal_as_check_slice_arg(nth(1, x), env, True)))(
                st1(xal_as_check_i64_list([nth(2, x), nth(3, x)], env, ctx, st)),
                st2(xal_as_mark_slice(st1, snm, 2))
            ),
            cons(True, cons(None, xal_as_mark_io(st2, xal_as_io_active_p(op, mmio_model, isa_oracle), None)))
        )
    elif ((al_eq(op, sym("fence-acq")) or al_eq(op, sym("fence-rel")) or al_eq(op, sym("fence-seq"))) and
        al_num_eq(n, 1)):
        return cons(True, cons(None, xal_as_mark_io(st, xal_as_io_active_p(op, mmio_model, isa_oracle), None)))
    elif (al_eq(op, sym("field-put!")) and al_num_eq(n, 6)):
        if al_truthy(al_at(ctx, 0)):
            return cons(None, "Alien-S: field-put! is not allowed in --standalone-leaves mode")
        else:
            return xal_let_ok(
                (snm(xal_as_valid_name(nth(1, x))))(
                    fnm(xal_as_valid_name(nth(2, x))),
                    slnm(xal_as_check_slice_arg(nth(3, x), env, True))
                ),
                (cons(None, ("Alien-S: unknown struct-layout " + snm)) if (not (snm in smap)) else (cons(None, ("Alien-S: unknown field " + fnm + " in " + snm)) if (not (fnm in al_at(smap.get(snm), 5))) else xal_let_ok(
                    (st1(xal_as_check_i64_list([nth(4, x), nth(5, x)], env, ctx, st)))(st2(xal_as_mark_slice(st1, slnm, 1))),
                    cons(True, cons(None, st2))
                )))
            )
    else:
        return cons(None, ("Alien-S: unsupported statement " + symbol_to_string(op)))

# Validates one Typed Alien-S statement, returning `(cons always-returns-p st)`.
# local
def xal_as_check_stmt(x: Any, env: dict[str, str], ctx: list[Any], in_loop: bool, st: list[Any]) -> XalRespair:
    if (not (pairp(x) and al_truthy(xal_proper_list_p(x)) and symbolp(head(x)))):
        return cons(None, "Alien-S: expected a statement")
    else:
        op = head(x)
        n = xal_proper_list_len(x)
        if (al_eq(op, sym("return")) and al_num_eq(n, 2)):
            return xal_let_ok(
                (st1(xal_as_check_expr(nth(1, x), sym("i64"), env, ctx, st)))(),
                cons(True, cons(True, st1))
            )
        elif (al_eq(op, sym("set!")) and al_num_eq(n, 3)):
            return xal_let_ok(
                (b(xal_as_env_get(nth(1, x), env)))(),
                (
                    cons(None, "Alien-S: slice parameters cannot be assigned")
                    if (not al_eq(tail(b), sym("i64")))
                    else xal_let_ok(
                        (st1(xal_as_check_expr(nth(2, x), sym("i64"), env, ctx, st)))(),
                        cons(True, cons(None, st1))
                    )
                )
            )
        elif (al_eq(op, sym("break")) and al_num_eq(n, 1)):
            if al_truthy(in_loop):
                return cons(True, cons(None, st))
            else:
                return cons(None, "Alien-S: break outside while")
        elif (al_eq(op, sym("let")) and (n >= 3) and al_truthy(xal_proper_list_p(nth(1, x)))):
            return xal_let_ok(
                (br(xal_as_check_let_binds(nth(1, x), env, env, {}, ctx, st)))(),
                xal_as_check_stmts(tail(tail(x)), head(br), ctx, in_loop, None, tail(br))
            )
        elif (al_eq(op, sym("let*")) and (n >= 3) and al_truthy(xal_proper_list_p(nth(1, x)))):
            return xal_let_ok(
                (br(xal_as_check_letstar_binds(nth(1, x), env, ctx, st)))(),
                xal_as_check_stmts(tail(tail(x)), head(br), ctx, in_loop, None, tail(br))
            )
        elif (al_eq(op, sym("let-mv")) and (n >= 4) and al_truthy(xal_proper_list_p(nth(1, x)))):
            mve = nth(2, x)
            if (not (pairp(mve) and al_truthy(xal_proper_list_p(mve)) and symbolp(head(mve)))):
                return cons(None, "Alien-S: let-mv expects a multi-value ISA intrinsic")
            else:
                return xal_let_ok(
                    (info(xal_as_check_isa_op(head(mve), sym("mv"), al_at(ctx, 3))))(),
                    (cons(None, ("Alien-S: wrong operand count for " + symbol_to_string(head(mve)))) if (not al_num_eq(al_wrap((xal_proper_list_len(mve) - 1)), nth(2, info))) else (cons(None, ("Alien-S: wrong let-mv binding count for " + symbol_to_string(head(mve)))) if (not al_num_eq(xal_proper_list_len(nth(1, x)), nth(3, info))) else xal_let_ok(
                        (st1(xal_as_check_i64_list(tail(mve), env, ctx, st)))(benv(xal_as_check_mv_binds(nth(1, x), env, {}))),
                        xal_as_check_stmts(tail(tail(tail(x))), benv, ctx, in_loop, None, xal_as_mark_io(st1, True, True))
                    )))
                )
        elif (al_eq(op, sym("if")) and (al_num_eq(n, 3) or al_num_eq(n, 4))):
            return xal_let_ok(
                (st1(xal_as_check_expr(nth(1, x), sym("bool"), env, ctx, st)))(rt(xal_as_check_stmt(nth(2, x), env, ctx, in_loop, st1))),
                (
                    xal_let_ok(
                        (re(xal_as_check_stmt(nth(3, x), env, ctx, in_loop, tail(rt))))(),
                        cons(True, cons((head(re) if al_truthy(head(rt)) else None), tail(re)))
                    )
                    if al_num_eq(n, 4)
                    else cons(True, cons(None, tail(rt)))
                )
            )
        elif (al_eq(op, sym("while")) and (n >= 3)):
            return xal_let_ok(
                (st1(xal_as_check_expr(nth(1, x), sym("bool"), env, ctx, st)))(rb(xal_as_check_stmts(tail(tail(x)), env, ctx, True, None, st1))),
                cons(True, cons(None, tail(rb)))
            )
        elif al_eq(op, sym("progn")):
            return xal_as_check_stmts(tail(x), env, ctx, in_loop, None, st)
        elif (not (xal_as_isa_info(op) is None)):
            return xal_as_check_isa_stmt(x, op, n, env, ctx, st)
        else:
            return xal_as_check_mem_stmt(x, op, n, env, ctx, st)

# Seeds the initial lexical env map from a leaf's parameter vector list.
# local
def xal_as_seed_env(params: list[list[Any]], env: dict[str, str]) -> dict[str, str]:
    if (params is None):
        return env
    else:
        return xal_as_seed_env(tail(params), map_put(env, al_at(head(params), 0), al_at(head(params), 1)))

# Computes the ordered MutState slot list `M(f)` for a leaf given its slice partition and `uses-io` flag.
# local
def xal_as_build_mut_slots(params: list[list[Any]], skinds: dict[str, int], mmio_model: str, uses_io: bool, acc: list[tuple[str, str]]) -> list[tuple[str, str]]:
    if (params is None):
        return reverse((cons(cons("io", sym("io")), acc) if al_truthy(uses_io) else acc))
    else:
        p = head(params)
        pnm = al_at(p, 0)
        pk = al_at(p, 1)
        sk = al_map_get_or(skinds, pnm, 0)
        in_mut = (
            al_eq(pk, sym("slice-mut")) and
            (al_bool(al_num_eq(sk, 1)) or (al_bool(al_num_eq(sk, 2)) and al_equal(mmio_model, "ram")))
        )
        return xal_as_build_mut_slots(tail(params), skinds, mmio_model, uses_io, (cons(cons(pnm, sym("slice")), acc) if al_truthy(in_mut) else acc))

# Analyzes all leaves in topological order (callees first), enforcing fallthrough and RAM-vs-MMIO partition.
# local
def xal_as_analyze_leaves(order: list[str], lmap: dict[str, list[Any]], smap: dict[str, list[Any]], cfg: dict[str, Any], analyzed: dict[str, list[Any]], acc: list[list[Any]], any_unchk: bool) -> XalRespair:
    if (order is None):
        return cons(True, [reverse(acc), analyzed, any_unchk])
    else:
        nm = head(order)
        raw = lmap.get(nm)
        params = al_at(raw, 1)
        isr_p = al_at(raw, 2)
        body = al_at(raw, 3)
        env0 = xal_as_seed_env(params, {})
        standalone_p = al_map_get_or(cfg, "standalone-leaves", None)
        mmio_model = al_map_get_or(cfg, "mmio-model", "trace")
        isa_oracle = al_map_get_or(cfg, "isa-oracle", None)
        model_unchk = al_map_get_or(cfg, "model-unchecked", None)
        ctx = [standalone_p, smap, mmio_model, isa_oracle, analyzed, isr_p, model_unchk]
        st0 = [{}, None, None, None]
        return xal_let_ok(
            (res(xal_as_check_stmts(body, env0, ctx, None, None, st0)))(),
            (
                cons(None, ("Alien-S: missing return in non-void leaf " + nm))
                if (not al_truthy(head(res)))
                else (
                    lambda stf:
                        (
                            lambda skinds:
                                (
                                    lambda uses_io:
                                        (
                                            lambda priv_p:
                                                (
                                                    lambda unchk_p:
                                                        (
                                                            lambda mslots:
                                                                (
                                                                    lambda lrec:
                                                                        xal_as_analyze_leaves(tail(order), lmap, smap, cfg, map_put(analyzed, nm, lrec), cons(lrec, acc), (any_unchk if al_truthy(any_unchk) else unchk_p))
                                                                )([nm, params, isr_p, body, uses_io, skinds, mslots, priv_p, unchk_p])
                                                        )(xal_as_build_mut_slots(params, skinds, mmio_model, uses_io, None))
                                                )(al_at(stf, 3))
                                        )(al_at(stf, 2))
                                )(al_at(stf, 1))
                        )(al_at(stf, 0))
                )(tail(res))
            )
        )

# Extracts ordered leaf names from the scanned raw leaf list.
# local
def xal_as_raw_leaf_names(llist: list[list[Any]], acc: list[str]) -> list[str]:
    if (llist is None):
        return reverse(acc)
    else:
        return xal_as_raw_leaf_names(tail(llist), cons(al_at(head(llist), 0), acc))

# Collects analyzed leaf records in exact `order` from `analyzed` map and reports whether any kept leaf uses `at-unchecked`.
# local
def xal_as_select_leaves(order: list[str], analyzed: dict[str, list[Any]], acc: list[list[Any]], kmap: dict[str, list[Any]], any_u: bool) -> list[Any]:
    if (order is None):
        return [reverse(acc), kmap, any_u]
    else:
        nm = head(order)
        lrec = analyzed.get(nm)
        return xal_as_select_leaves(tail(order), analyzed, cons(lrec, acc), map_put(kmap, nm, lrec), (any_u if al_truthy(any_u) else al_at(lrec, 8)))

# Parses, validates ALL module leaves first, then shakes (`--roots`) and returns the analyzed Typed Alien-S module.
def xal_as_analyze_module(forms: list[Any], cfg: dict[str, Any]) -> XalRespair:
    if al_truthy(xal_has_f64_p(forms)):
        return cons(None, "Alien-S: f64 literals are not supported")
    elif al_truthy(xal_has_non_utf8_p(forms)):
        return cons(None, "Alien-S: non-UTF-8 strings or symbols are not supported")
    else:
        standalone_p = al_map_get_or(cfg, "standalone-leaves", None)
        roots = al_map_get_or(cfg, "roots", None)
        return xal_let_ok(
            (sc(xal_as_scan_forms(forms, standalone_p, None, {}, None, {}, {})))(),
            (
                lambda slist:
                    (
                        lambda smap:
                            (
                                lambda llist:
                                    (
                                        lambda lmap:
                                            (
                                                lambda deps:
                                                    (
                                                        lambda edges:
                                                            (
                                                                lambda srefs:
                                                                    (
                                                                        lambda all_names:
                                                                            (
                                                                                cons(None, "Alien-S: module contains no leaf definitions")
                                                                                if (all_names is None)
                                                                                else xal_let_ok(
                                                                                    (full_order(xal_as_topo_order(all_names, edges, lmap, {}, None)))(full_ares(xal_as_analyze_leaves(full_order, lmap, smap, cfg, {}, None, None))),
                                                                                    (
                                                                                        cons(True, [slist, smap, al_at(full_ares, 0), al_at(full_ares, 1), al_at(full_ares, 2)])
                                                                                        if (roots is None)
                                                                                        else xal_let_ok(
                                                                                            (kept_order(xal_as_topo_order(roots, edges, lmap, {}, None)))(),
                                                                                            (
                                                                                                lambda kept_slist:
                                                                                                    (
                                                                                                        lambda kept_smap:
                                                                                                            (
                                                                                                                lambda sel:
                                                                                                                    cons(True, [kept_slist, kept_smap, al_at(sel, 0), al_at(sel, 1), al_at(sel, 2)])
                                                                                                            )(xal_as_select_leaves(kept_order, al_at(full_ares, 1), None, {}, None))
                                                                                                    )(xal_as_structs_to_map(kept_slist, {}))
                                                                                            )(xal_as_filter_structs(slist, xal_as_union_struct_refs(kept_order, srefs, {}), None))
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                    )(xal_as_raw_leaf_names(llist, None))
                                                            )(tail(deps))
                                                    )(head(deps))
                                            )(xal_as_build_dep_maps(llist, {}, {}))
                                    )(al_at(sc, 3))
                            )(al_at(sc, 2))
                    )(al_at(sc, 1))
            )(al_at(sc, 0))
        )

# Indexes a list of struct records into a name-to-record map.
# local
def xal_as_structs_to_map(slist: list[list[Any]], acc: dict[str, list[Any]]) -> dict[str, list[Any]]:
    if (slist is None):
        return acc
    else:
        return xal_as_structs_to_map(tail(slist), map_put(acc, al_at(head(slist), 0), head(slist)))

