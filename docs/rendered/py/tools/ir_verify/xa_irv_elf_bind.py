# [Alien pure view (python) | 26 fns, 0 structs | 3 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Read a small unsigned ELF field after its enclosing header has been bounds checked.
# local
def xav_elf_le(s: str, off: int, n: int, i: int, acc: int) -> int:
    if al_num_eq(i, n):
        return acc
    else:
        return xav_elf_le(s, off, n, al_wrap((i + 1)), (acc | al_wrap((al_at(s, al_wrap((off + i))) << (al_wrap((8 * i)) & 63)))))

# Read an ELF64 address or size restricted to 32 bits, without truncating hostile high words.
# local
def xav_elf_small64(s: str, off: int) -> int:
    if al_num_eq(xav_elf_le(s, al_wrap((off + 4)), 4, 0, 0), 0):
        return xav_elf_le(s, off, 4, 0, 0)
    else:
        return -1

# Check a canonical PT_LOAD at program header `ph` whose file part `filesz` is bounded by the actual file length and
# whose memory image `memsz` (BSS included) is at least as large.
# local
def xav_elf_load2_p(s: str, ph: int, flags: int, off: int, filesz: int, memsz: int) -> bool:
    addr = al_wrap((4194304 + off))
    return (
        al_bool((off >= 0)) and
        (
            al_bool((filesz >= 0)) and
            (
                al_bool((memsz >= filesz)) and
                (
                    al_bool((off <= al_len(s))) and
                    (
                        al_bool((filesz <= al_wrap((al_len(s) - off)))) and
                        (
                            al_bool(al_num_eq(xav_elf_le(s, ph, 4, 0, 0), 1)) and
                            (
                                al_bool(al_num_eq(xav_elf_le(s, al_wrap((ph + 4)), 4, 0, 0), flags)) and
                                (
                                    al_bool(al_num_eq(xav_elf_small64(s, al_wrap((ph + 8))), off)) and
                                    (
                                        al_bool(al_num_eq(xav_elf_small64(s, al_wrap((ph + 16))), addr)) and
                                        (
                                            al_bool(al_num_eq(xav_elf_small64(s, al_wrap((ph + 24))), addr)) and
                                            (
                                                al_bool(al_num_eq(xav_elf_small64(s, al_wrap((ph + 32))), filesz)) and
                                                (
                                                    al_bool(al_num_eq(xav_elf_small64(s, al_wrap((ph + 40))), memsz)) and
                                                    al_bool(al_num_eq(xav_elf_small64(s, al_wrap((ph + 48))), 4096))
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

# Check a canonical fully file-backed PT_LOAD. Its end is bounded by the actual file length.
# local
def xav_elf_load_p(s: str, ph: int, flags: int, off: int, size: int) -> bool:
    return xav_elf_load2_p(s, ph, flags, off, size, size)

# True for the ELF identity of the packed and linked x86-64 writers (magic, class, data, version, ET_EXEC, x86-64,
# `e_phoff = 64`, header sizes, two program headers, no section headers); `e_entry` is checked by the callers.
# local
def xav_elf_ident_p(s: str) -> bool:
    return (
        al_bool(al_num_eq(xav_elf_le(s, 0, 4, 0, 0), 1179403647)) and
        (
            al_bool(al_num_eq(xav_elf_le(s, 4, 4, 0, 0), 65794)) and
            (
                al_bool(al_num_eq(xav_elf_le(s, 16, 4, 0, 0), 4063234)) and
                (
                    al_bool(al_num_eq(xav_elf_le(s, 20, 4, 0, 0), 1)) and
                    (
                        al_bool(al_num_eq(xav_elf_small64(s, 32), 64)) and
                        (
                            al_bool(al_num_eq(xav_elf_small64(s, 40), 0)) and
                            (
                                al_bool(al_num_eq(xav_elf_le(s, 48, 4, 0, 0), 0)) and
                                (
                                    al_bool(al_num_eq(xav_elf_le(s, 52, 2, 0, 0), 64)) and
                                    (
                                        al_bool(al_num_eq(xav_elf_le(s, 54, 2, 0, 0), 56)) and
                                        (
                                            al_bool(al_num_eq(xav_elf_le(s, 56, 2, 0, 0), 2)) and
                                            (
                                                al_bool(al_num_eq(xav_elf_le(s, 58, 4, 0, 0), 0)) and
                                                al_bool(al_num_eq(xav_elf_le(s, 62, 2, 0, 0), 0))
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

# Layout `#(text-end data-off data-filesz data-memsz entry)` of a production-linked x86-64 executable (Section 8.2 of
# the W13 design: RX load from offset 0, RW load at the next page with BSS, `e_entry` inside the code interval and
# zero padding between the loads), or a zero tuple for any other layout. Used by the W13-D `--image` binding.
def xav_elf_image_layout(s: str) -> list[Any]:
    if (not ((al_len(s) >= 192) and (al_len(s) <= 16777216) and al_truthy(xav_elf_ident_p(s)))):
        return [0, 0, 0, 0, 0]
    else:
        text_end = xav_elf_small64(s, 96)
        data_off = (al_wrap((text_end + 4095)) & -4096)
        data_filesz = al_wrap((al_len(s) - data_off))
        data_memsz = xav_elf_small64(s, 160)
        entry = xav_elf_small64(s, 24)
        if ((text_end > 192) and
            (data_filesz >= 0) and
            (entry >= al_wrap((4194304 + 192))) and
            (entry < al_wrap((4194304 + text_end))) and
            al_truthy(xav_elf_load2_p(s, 64, 5, 0, text_end, text_end)) and
            al_truthy(xav_elf_load2_p(s, 120, 6, data_off, data_filesz, data_memsz)) and
            al_truthy(xav_elf_zero_p(s, 8, 16)) and
            al_truthy(xav_elf_zero_p(s, 176, 192)) and
            al_truthy(xav_elf_zero_p(s, text_end, data_off))):
            return [text_end, data_off, data_filesz, data_memsz, entry]
        else:
            return [0, 0, 0, 0, 0]

# True when bytes `[i, end)` of `s` are all zero (the writer's padding between the two loads).
# local
def xav_elf_zero_p(s: str, i: int, end: int) -> bool:
    if (i >= end):
        return True
    elif al_num_eq(al_at(s, i), 0):
        return xav_elf_zero_p(s, al_wrap((i + 1)), end)
    else:
        return None

# Find text end and table-data start by parsing PT_LOAD. A zero pair denotes an unsupported layout.
# local
def xav_elf_packed_layout(s: str) -> tuple[int, int]:
    if ((al_len(s) >= 4096) and
        (al_len(s) <= 16777216) and
        al_num_eq(xav_elf_le(s, 0, 4, 0, 0), 1179403647) and
        al_num_eq(xav_elf_le(s, 4, 4, 0, 0), 65794) and
        al_num_eq(xav_elf_le(s, 16, 4, 0, 0), 4063234) and
        al_num_eq(xav_elf_le(s, 20, 4, 0, 0), 1) and
        al_num_eq(xav_elf_small64(s, 24), 4194496) and
        al_num_eq(xav_elf_small64(s, 32), 64) and
        al_num_eq(xav_elf_small64(s, 40), 0) and
        al_num_eq(xav_elf_le(s, 48, 4, 0, 0), 0) and
        al_num_eq(xav_elf_le(s, 52, 2, 0, 0), 64) and
        al_num_eq(xav_elf_le(s, 54, 2, 0, 0), 56) and
        al_num_eq(xav_elf_le(s, 56, 2, 0, 0), 2) and
        al_num_eq(xav_elf_le(s, 58, 4, 0, 0), 0) and
        al_num_eq(xav_elf_le(s, 62, 2, 0, 0), 0)):
        text_end = xav_elf_small64(s, 96)
        data_off = (al_wrap((text_end + 4095)) & -4096)
        data_size = al_wrap((al_len(s) - data_off))
        if ((text_end > 192) and
            (data_size >= 0) and
            al_num_eq((data_size & 7), 0) and
            al_truthy(xav_elf_load_p(s, 64, 5, 0, text_end)) and
            al_truthy(xav_elf_load_p(s, 120, 6, data_off, data_size))):
            return cons(text_end, data_off)
        else:
            return cons(0, 0)
    else:
        return cons(0, 0)

# Compare the exact mapped code and ordered table bytes, then reject changes in headers or padding too.
def xav_elf_bind_bytes(elf: str, expected: str) -> str:
    layout = xav_elf_packed_layout(elf)
    want = xav_elf_packed_layout(expected)
    if al_num_eq(head(layout), 0):
        return "unsupported ELF layout (expected closed packed x86-64 ELF)"
    elif (not al_equal(layout, want)):
        return "ELF load ranges do not match re-encoded MIR"
    elif (not al_equal(al_sub(elf, 192, head(layout)), al_sub(expected, 192, head(want)))):
        return "ELF text differs from re-encoded MIR"
    elif (not al_equal(al_sub(elf, tail(layout), al_len(elf)), al_sub(expected, tail(want), al_len(expected)))):
        return "ELF jump-table data differs from the MIR manifest"
    elif (not al_equal(elf, expected)):
        return "ELF headers or padding differ from the canonical encoding"
    else:
        return ""

# Restrict strings crossing the encoder subprocess boundary to printable ASCII (then escape quotes and backslashes).
# local
def xav_elf_printable_p(s: str, i: int) -> bool:
    if al_num_eq(i, al_len(s)):
        return True
    else:
        c = al_at(s, i)
        return ((xav_elf_printable_p(s, al_wrap((i + 1))) if (c <= 126) else None) if (c >= 32) else None)

# Check operands before serializing verified instructions back into the native reader.
# local
def xav_elf_operands_p(xs: list[Any]) -> bool:
    if (xs is None):
        return True
    else:
        return (
            xav_elf_operands_p(tail(xs))
            if al_truthy(al_or(
                integerp(head(xs)),
                lambda: (xav_elf_printable_p(head(xs), 0) if stringp(head(xs)) else None)
            ))
            else None
        )

# Collect code in reverse order. The synthetic entry alias must never shadow a verified code label.
# local
def xav_elf_text_rev(insts: list[Any], acc: list[Any]):
    if (insts is None):
        return acc
    else:
        ins = head(insts)
        op = head(ins)
        if ((al_num_eq(op, 0) and al_equal(xav_i1(ins), "_start")) or
            ((op >= 46) and (op <= 50)) or
            (not al_truthy(xav_elf_operands_p(tail(ins))))):
            return None
        else:
            return xav_elf_text_rev(tail(insts), cons(ins, acc))

# Emit absolute 64-bit relocations in manifest order, including duplicated targets if present.
# local
def xav_elf_slots_rev(slots: list[Any], acc: list[Any]) -> list[Any]:
    if (slots is None):
        return acc
    else:
        return xav_elf_slots_rev(tail(slots), cons([47, head(slots)], acc))

# Emit only the validated table manifests, never take raw data instructions from the dump.
# local
def xav_elf_tables_rev(tables: list[Any], acc: list[Any]) -> list[Any]:
    if (tables is None):
        return acc
    else:
        jt = head(tables)
        return xav_elf_tables_rev(tail(tables), xav_elf_slots_rev(tail(jt), cons([0, head(jt)], acc)))

# Reject table names or targets that cannot round trip through the encoder's reader.
# local
def xav_elf_table_names_p(tables: list[Any]) -> bool:
    return (
        True
        if (tables is None)
        else (xav_elf_table_names_p(tail(tables)) if al_truthy(xav_elf_operands_p(head(tables))) else None)
    )

# Push a block's successors onto the reachability worklist, newest first.
# local
def xav_elf_push_blks(xs: list[Any], wl: list[Any]) -> list[Any]:
    if (xs is None):
        return wl
    else:
        return xav_elf_push_blks(tail(xs), cons(head(xs), wl))

# Mark the blocks the entry reaches through the MIR verifier's own CFG (`cx` is
# `(vec imap bmap nb l2b llist fn-name has-jtbl jtbl-map)`), so verified jump-table arms count as reached.
# local
def xav_elf_reach(wl: list[Any], cx: list[Any], seen: XaiIntSet) -> XaiIntSet:
    if (wl is None):
        return seen
    else:
        b = head(wl)
        if ((b < 0) or (b >= al_at(cx, 2)) or (b in seen)):
            return xav_elf_reach(tail(wl), cx, seen)
        else:
            succs, _j, _e, _d = xav_amir_block_succs(
    b,
    al_at(cx, 2),
    al_at(cx, 1),
    al_at(cx, 0),
    al_at(cx, 4),
    al_at(cx, 3),
    al_at(cx, 5),
    al_at(cx, 6),
    al_at(cx, 7)
)
            return xav_elf_reach(xav_elf_push_blks(succs, tail(wl)), cx, map_put(seen, b, True))

# Index of the first instruction of block `[s, e)` that emits bytes; a bare label emits none.
# local
def xav_elf_blk_code(imap: XaiInstVec, s: int, e: int) -> int:
    if (s >= e):
        return -1
    elif al_num_eq(head(al_at(imap, s)), 0):
        return xav_elf_blk_code(imap, al_wrap((s + 1)), e)
    else:
        return s

# Report the first unreached block that emits bytes. The dataflow pass visits reachable blocks only, so such
# bytes (an unguarded indirect jump, an absolute store, a thread-context write) would enter the bound image
# with no check beyond opcode and label bounds.
# local
def xav_elf_dead_err(b: int, nb: int, bmap: XaiBlkVec, imap: XaiInstVec, seen: XaiIntSet, fname: str) -> str:
    if (b >= nb):
        return ""
    elif (b in seen):
        return xav_elf_dead_err(al_wrap((b + 1)), nb, bmap, imap, seen, fname)
    else:
        i = xav_elf_blk_code(imap, head(al_at(bmap, b)), tail(al_at(bmap, b)))
        if (i < 0):
            return xav_elf_dead_err(al_wrap((b + 1)), nb, bmap, imap, seen, fname)
        else:
            return (fname + "@" + str(i) + ": unreachable instruction in the closed packed profile" + " (no dataflow check verifies its bytes)")

# Resolve a function's jump-table manifest to target blocks exactly as the dispatch verifier does.
def xav_elf_jmap(jtbls, l2b: XaiStrIntMap, fname: str) -> XaiJtblMap:
    ok, _err, jm, _cl = xav_amir_build_jtbl_map(jtbls, l2b, fname, {}, {})
    if al_truthy(ok):
        return jm
    else:
        return {}

# Build one function's CFG and report its first unreachable instruction, or "" when every block is reached.
# local
def xav_elf_fn_dead_err(fe) -> str:
    fname = str(nth(0, fe))
    idx = xav_index_fn(nth(4, fe))
    l2b = nth(4, idx)
    has_j = al_bool(al_num_eq(xav_list_len(fe), 6))
    jmap = (xav_elf_jmap(nth(5, fe), l2b, fname) if al_truthy(has_j) else {})
    cx = [nth(1, idx), nth(2, idx), nth(3, idx), l2b, nth(5, idx), fname, has_j, jmap]
    return xav_elf_dead_err(0, nth(3, idx), nth(2, idx), nth(1, idx), xav_elf_reach([0], cx, {}), fname)

# Every emitted byte must belong to verified code, so one unreachable instruction rejects the whole image.
# local
def xav_elf_dead_code_err(fns: list[Any]) -> str:
    if (not pairp(fns)):
        return ""
    else:
        e = xav_elf_fn_dead_err(head(fns))
        if al_equal(e, ""):
            return xav_elf_dead_code_err(tail(fns))
        else:
            return e

# Commit to the complete function list and every table; legacy entries lack a binding manifest.
# local
def xav_elf_plan(fns: list[Any], code_rev: list[Any], data_rev: list[Any]) -> tuple[bool, list[Any], list[Any]]:
    if (fns is None):
        return (True, reverse(code_rev), reverse(data_rev))
    else:
        fe = head(fns)
        code = xav_elf_text_rev(nth(4, fe), code_rev)
        if ((code is None) or
            (not al_num_eq(xav_list_len(fe), 6)) or
            (not al_truthy(xav_elf_table_names_p(nth(5, fe))))):
            return (None, None, None)
        else:
            return xav_elf_plan(tail(fns), code, xav_elf_tables_rev(nth(5, fe), data_rev))

# Invoke the same native encoder used by the exhaustive oracle check, without running the candidate ELF.
# !caps: (!fs !exec)
def xav_elf_encode(comp: str, td: str, code: list[Any], data: list[Any], out: str) -> tuple[bool, str]:
    cp = xav_path_join(td, "elf-bind-code.aln")
    dp = xav_path_join(td, "elf-bind-data.aln")
    write_file(cp, xav_fmt_ir_loop(code, None))
    write_file(dp, xav_fmt_ir_loop(data, None))
    return xav_run_cmd(
        [
            comp,
            "--call",
            "xa-emit-elf-packed",
            "--aln-file-arg",
            cp,
            "--aln-file-arg",
            dp,
            "--args",
            "(0)",
            "--out-elf",
            out
        ],
        "re-encode MIR"
    )

# Verify and re-encode the exact same parsed MIR, rejecting AIR-only dumps or unresolved external symbols.
# !caps: (!fs !exec)
def xav_elf_bind_form(elf: str, form0, comp: str, td: str) -> str:
    ri = (xav_mir_dump_root_info(head(form0)) if pairp(form0) else None)
    if (not (pairp(form0) and
        pairp(ri) and
        al_truthy(xav_mir_dump_len_ok_p(ri, form0)) and
        al_equal(nth(0, ri), "x64"))):
        return "ELF binding requires a nonempty x86-64 MIR dump"
    elif al_num_eq(xav_list_len(form0), 6):
        return "rt-air-v1 requires linked-image verification, not packed ELF binding"
    elif al_num_eq(head(xav_elf_packed_layout(elf)), 0):
        return "unsupported ELF layout (expected closed packed x86-64 ELF)"
    elif (not pairp(nth(4, form0))):
        return "ELF binding requires a nonempty x86-64 MIR dump"
    elif (not (xav_mir_dump_ev_err(nth(1, ri), nth(4, form0)) is None)):
        return str(xav_mir_dump_ev_err(nth(1, ri), nth(4, form0)))
    else:
        form = [
            sym("xa-air-mir-dump"),
            nth(1, form0),
            nth(2, form0),
            nth(3, form0),
            xav_mir_dump_strip_ev_fns(nth(4, form0))
        ]
        ok, msg, _af, _mf, _mi = xav_verify_air_form_rt(form, xav_make_rt_tables_opts(True))
        dead = (xav_elf_dead_code_err(nth(4, form)) if al_truthy(ok) else "")
        if (not al_truthy(ok)):
            return msg
        elif (not al_equal(dead, "")):
            return dead
        else:
            planned, code, data = xav_elf_plan(nth(4, form), [[0, "_start"]], None)
            if (not al_truthy(planned)):
                return "MIR is not in the closed packed ELF profile"
            else:
                out = xav_path_join(td, "elf-bind-expected")
                encoded, why = xav_elf_encode(comp, td, code, data, out)
                if al_truthy(encoded):
                    return xav_elf_bind_bytes(elf, read_file(out))
                else:
                    return why

# Parse a single dump snapshot and bind it to a single candidate snapshot; I/O or reader errors reject.
# !caps: (!fs !exec !try)
def xav_elf_bind_files(elf_path: str, mir_path: str, comp: str, td: str) -> str:
    r = xa_try(
        (lambda : (
            lambda forms:
                (
                    xav_elf_bind_form(read_file(elf_path), head(forms), comp, td)
                    if (pairp(forms) and (tail(forms) is None))
                    else "expected exactly one MIR dump form"
                )
        )(parse_lisp(read_file(mir_path))))
    )
    if al_eq(al_at(r, 0), sym("ok")):
        return al_at(r, 1)
    else:
        return ("ELF binding error: " + str(al_at(r, 1)))

