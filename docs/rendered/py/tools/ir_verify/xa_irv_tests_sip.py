# [Alien pure view (python) | 50 fns, 0 structs | 4 effectful]
# effects: sys-exec=3
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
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

# Two verified user functions with distinct tables, including a two-slot table with distinct local targets.
# local
def xav_sip_test_dump() -> list[Any]:
    return [
        sym("xa-air-mir-dump"),
        "binding-test",
        None,
        None,
        [
            [
                "xfn_sip_entry",
                0,
                0,
                True,
                [
                    [0, "xfn_sip_entry"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [9, "xfn_sip_leaf"],
                    [4, 1, 0],
                    [15, 10, "xjtbl_sip"],
                    [44, 11, 10, 1],
                    [60, 11],
                    [0, "xjta_sip"],
                    [4, 0, 7],
                    [7, 50],
                    [0, "xjtd_sip"],
                    [4, 0, 15],
                    [0, 50],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ],
                [["xjtbl_sip", "xjta_sip", "xjtd_sip"]]
            ],
            [
                "xfn_sip_leaf",
                0,
                0,
                True,
                [
                    [0, "xfn_sip_leaf"],
                    [4, 1, 0],
                    [15, 10, "xjtbl_sip_leaf"],
                    [44, 11, 10, 1],
                    [60, 11],
                    [0, "xjta_sip_leaf"],
                    [4, 0, 7],
                    [21]
                ],
                [["xjtbl_sip_leaf", "xjta_sip_leaf"]]
            ]
        ]
    ]

# Change one byte without changing layout, to distinguish content failures from parse failures.
# local
def xav_sip_test_flip(s: str, i: int) -> str:
    return (al_sub(s, 0, i) + bytes_byte((al_at(s, i) ^ 1)) + al_sub(s, al_wrap((i + 1)), al_len(s)))

# Exercise exact binding even when all files still have valid PT_LOAD headers.
# local
# !caps: (!fs !exec)
def xav_sip_test_binding(elf: str, dump, comp: str, td: str) -> str:
    text = xav_elf_bind_form(xav_sip_test_flip(elf, 192), dump, comp, td)
    data = xav_elf_bind_form(xav_sip_test_flip(elf, al_wrap((al_len(elf) - 8))), dump, comp, td)
    dead = xav_elf_bind_form(elf, xav_sip_test_dead_dump(), comp, td)
    first_table = xav_elf_bind_form(xav_sip_test_flip(elf, al_wrap((al_len(elf) - 24))), dump, comp, td)
    if (not al_equal(text, "ELF text differs from re-encoded MIR")):
        return ("text mutation: " + text)
    elif (not al_equal(data, "ELF jump-table data differs from the MIR manifest")):
        return ("second table mutation: " + data)
    elif (not al_equal(first_table, "ELF jump-table data differs from the MIR manifest")):
        return ("first table mutation: " + first_table)
    elif (string_find(dead, "unreachable instruction", 0) < 0):
        return ("unreachable gadget block: " + dead)
    elif al_equal(xav_elf_bind_bytes(xav_sip_test_flip(elf, 128), elf), ""):
        return "accepted a modified PT_LOAD offset"
    elif al_equal(xav_elf_bind_bytes((elf + "extra"), elf), ""):
        return "accepted trailing file bytes"
    elif al_equal(xav_elf_bind_bytes(xav_sip_test_flip(elf, 176), elf), ""):
        return "accepted modified padding"
    else:
        return xav_elf_bind_form(elf, dump, comp, td)

# The caller relies on the callee's checked return ABI. A local frame address must not reach its rax.
# local
def xav_sip_test_return_dump() -> list[Any]:
    return [
        sym("xa-air-mir-dump"),
        "return-test",
        None,
        None,
        [
            [
                "xfn_sip_caller",
                0,
                0,
                True,
                [
                    [0, "xfn_sip_caller"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [9, "xfn_sip_bad_result"],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ],
                None
            ],
            [
                "xfn_sip_bad_result",
                0,
                0,
                True,
                [[0, "xfn_sip_bad_result"], [18, 5], [1, 5, 4], [20, 0], [14, 0, 5, -8], [1, 4, 5], [19, 5], [21]],
                None
            ]
        ]
    ]

# An unrestricted user argument cannot serve as the count of a staged runtime frame window.
# local
def xav_sip_test_count_dump(bounded: bool) -> list[Any]:
    body = append(
        [[0, "xfn_sip_count"], [18, 5], [1, 5, 4], [20, 1], [12, 4, 8], [142, 5, -16, 7]],
        ([[31, 7, 1]] if al_truthy(bounded) else None),
        [[14, 6, 5, -16], [9, "rt_b_vec"], [1, 4, 5], [19, 5], [21]]
    )
    return [
        sym("xa-air-mir-dump"),
        "count-test",
        None,
        None,
        [
            [
                "xfn_sip_forward_count",
                0,
                0,
                True,
                [
                    [0, "xfn_sip_forward_count"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [9, "xfn_sip_count"],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ],
                None
            ],
            ["xfn_sip_count", 1, 0, True, body, None]
        ]
    ]

# A block no control path reaches is checked for opcode and label bounds only, so its bytes must never be bound.
# local
def xav_sip_test_dead_dump() -> list[Any]:
    return [
        sym("xa-air-mir-dump"),
        "dead-test",
        None,
        None,
        [
            [
                "xfn_sip_dead",
                0,
                0,
                True,
                [
                    [0, "xfn_sip_dead"],
                    [4, 0, 7],
                    [21],
                    [0, ".Lsip_dead"],
                    [4, 0, 4198408],
                    [3, 0, 0, 1],
                    [4, 11, 4194496],
                    [60, 11],
                    [71, 208, 0],
                    [21]
                ],
                None
            ]
        ]
    ]

# Require a negative to fail at the intended verifier check, not an unrelated shape or encoder error.
# local
def xav_sip_test_mir_err(dump, diagnostic: str) -> str:
    ok, msg, _af, _mf, _mi = xav_verify_air_form_rt(dump, xav_make_rt_tables_opts(True))
    if ((not al_truthy(ok)) and (string_find(msg, diagnostic, 0) >= 0)):
        return ""
    else:
        return ("expected " + diagnostic + ": " + msg)

# A checked build must compile the stock code: `-O2 --verify-ir` takes the stock `-O2` inline plan, so a module whose
# private helpers that plan inlines yields the stock ELF byte for byte.
# local
# !caps: (!fs !exec)
def xav_sip_verify_ir_parity(comp: str, td: str) -> str:
    src = xav_path_join(td, "vir-parity.aln")
    stock = xav_path_join(td, "vir-parity-o2")
    checked = xav_path_join(td, "vir-parity-checked")
    _w = write_file(
        src,
        ("(def- sq ((x i64)) -> i64 (* x x))\n" + "(def- add3 ((a i64) (b i64) (c i64)) -> i64 (+ a (+ b c)))\n" + "(def main () -> i64 (add3 (sq 3) (sq 4) 5))\n")
    )
    r1 = sys_exec(
        [comp, "--call", "xa-compile-air-m4b-elf-o2", "--aln-file-arg", src, "--out-elf", stock],
        ""
    )
    r2 = sys_exec(
        [
            comp,
            "--call",
            "xa-compile-air-elf-verified",
            "--aln-file-arg",
            src,
            "--args",
            "(\"all\" t nil t t nil nil nil nil)",
            "--out-elf",
            checked,
            "--",
            "--verify-ir"
        ],
        ""
    )
    if (not al_num_eq(head(r1), 0)):
        return ("stock -O2 build: " + nth(2, r1))
    elif (not al_num_eq(head(r2), 0)):
        return ("--verify-ir -O2 build: " + nth(2, r2))
    elif (not al_equal(read_file(stock), read_file(checked))):
        return "the --verify-ir -O2 ELF differs from the stock -O2 ELF"
    else:
        return ""

# Each final x86-64 IR case is `(args-tail expected-output-prefix)`: a guarded function passes, while a lost entry
# stack guard, a dangling local label and a compile result without frame facts are rejected.
# local
def xav_sip_final_ir_cases() -> list[Any]:
    g = "(70 11 504) (22 4 11) (5 \"be\" \"rt_sb_stack_err\")"
    facts = " (0 0 0 full (nil 0 nil 0))"
    fail = "\"Post-peephole IR check failed in f: "
    return [
        [("((0 \"xfn_f\") " + g + " (4 0 7) (21))" + facts), "nil"],
        [("((0 \"xfn_f\") (4 0 7) (21))" + facts), (fail + "missing entry stack guard")],
        [("((0 \"xfn_f\") " + g + " (7 77) (21))" + facts), (fail + "undefined local numeric label: 77")],
        [("((0 \"xfn_f\") " + g + " (4 0 7) (21)) (0 0 0 full)"), (fail + "no post-emission frame facts")]
    ]

# Run the final (post-peephole) x86-64 IR check that checked builds apply to every user function; "" when each case
# prints its expected result.
# local
# !caps: !exec
def xav_sip_final_ir_loop(comp: str, cases: list[Any]) -> str:
    if (cases is None):
        return ""
    else:
        c = head(cases)
        r = sys_exec([comp, "--call", "xa-be-x64-final-ir-err", "--args", ("(\"f\" " + head(c) + ")")], "")
        out = nth(1, r)
        if (al_num_eq(head(r), 0) and al_truthy(string_eq_at(out, 0, nth(1, c)))):
            return xav_sip_final_ir_loop(comp, tail(cases))
        else:
            return ("final x86-64 IR check, expected " + nth(1, c) + ": " + out + nth(2, r))

# Generate the candidate with independent ordered relocations, then test strict MIR and full-image binding.
# !caps: (!fs !exec)
def xav_sip_selftest(comp: str, td: str) -> str:
    dump = xav_sip_test_dump()
    fns = nth(4, dump)
    code = cons([0, "_start"], append(nth(4, head(fns)), nth(4, head(tail(fns)))))
    data = [[0, "xjtbl_sip"], [47, "xjta_sip"], [47, "xjtd_sip"], [0, "xjtbl_sip_leaf"], [47, "xjta_sip_leaf"]]
    out = xav_path_join(td, "elf-bind-fixture")
    err_ret = xav_sip_test_mir_err(xav_sip_test_return_dump(), "frame pointer passed in rax to <return>")
    err_count = xav_sip_test_mir_err(xav_sip_test_count_dump(None), "staged-array count in rdi")
    err_final = xav_sip_final_ir_loop(comp, xav_sip_final_ir_cases())
    err_parity = xav_sip_verify_ir_parity(comp, td)
    if (not al_equal(err_ret, "")):
        return err_ret
    elif (not al_equal(err_count, "")):
        return err_count
    elif (not al_equal(err_final, "")):
        return err_final
    elif (not al_equal(err_parity, "")):
        return err_parity
    else:
        ok_count, msg_count, _af, _mf, _mi = xav_verify_air_form_rt(xav_sip_test_count_dump(True), xav_make_rt_tables_opts(True))
        if (not al_truthy(ok_count)):
            return ("bounded dynamic staged count: " + msg_count)
        else:
            ok, msg = xav_elf_encode(comp, td, code, data, out)
            if al_truthy(ok):
                return xav_sip_test_binding(read_file(out), dump, comp, td)
            else:
                return msg

# Additional positive vector-scratch cases: compiled Wave 311 `rax` buffer reload shape and `ubnd <= 2` half proof.
def xav_pol_pos_vscr_ext_cases() -> list[Any]:
    return [
        [
            "vscr-pos-fma-ret-reload",
            True,
            xav_pol_dump(
                "xfn_vscrep1",
                0,
                [
                    [0, "xfn_vscrep1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 64],
                    [14, 7, 5, -64],
                    [98, 7, 0, 0],
                    [98, 7, 16, 0],
                    [98, 7, 32, 0],
                    [9, "rt_fma_soft_v2f64"],
                    [1, 6, 0],
                    [97, 0, 6, 0],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ],
        [
            "vscr-pos-f16w-ubnd2",
            True,
            xav_pol_dump(
                "xfn_vscrep2",
                0,
                [
                    [0, "xfn_vscrep2"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 32],
                    [14, 7, 5, -32],
                    [98, 7, 0, 0],
                    [10, 6, 2],
                    [5, "ae", 1],
                    [9, "rt_f16_widen_v"],
                    [0, 1],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ],
        [
            "ext-bytes-pos-strict-unpriv-builtins",
            True,
            xav_pol_dump(
                "xfn_ebpos1",
                0,
                [
                    [0, "xfn_ebpos1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 7],
                    [9, "rt_ext_bytes_len"],
                    [4, 7, 7],
                    [4, 6, 0],
                    [9, "rt_ext_bytes_u8_at"],
                    [4, 7, 7],
                    [9, "rt_mut_bytes_len"],
                    [4, 7, 7],
                    [4, 6, 0],
                    [4, 2, 0],
                    [9, "rt_mut_bytes_set_u8"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ],
        [
            "ext-bytes-pos-ffi-wrap-and-handle-tier-a",
            None,
            xav_pol_dump(
                "xfn_ebpos2",
                0,
                [
                    [0, "xfn_ebpos2"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 7],
                    [9, "rt_ffi_ext_bytes_wrap"],
                    [4, 7, 7],
                    [9, "rt_ffi_handle_new"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ],
        [
            "ubnd-pos-cmp-jne-fallthrough-staged-err",
            True,
            xav_pol_dump(
                "xfn_jne_ub1",
                1,
                [
                    [0, "xfn_jne_ub1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [12, 4, 16],
                    [142, 5, -16, 7],
                    [10, 7, 1],
                    [5, "ne", 1],
                    [14, 6, 5, -16],
                    [9, "rt_b_error"],
                    [0, 1],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ]
    ]

# Additional negative vector-scratch cases: returned `rax` frame provenance (retaddr/saved-rbp/escape), full 48/32B
# input-lane raw & R2-03 `'adr` checks, `'clob` spill overlap, `ubnd <= 3` half bound, and TC `rsi` under `ubnd <= 2`.
def xav_pol_neg_vscr_ext_cases() -> list[Any]:
    return [
        [
            "vscr-neg-fma-ret-rax-retaddr",
            True,
            xav_pol_dump(
                "xfn_vscren1",
                0,
                [
                    [0, "xfn_vscren1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 64],
                    [14, 7, 5, -64],
                    [98, 7, 0, 0],
                    [98, 7, 16, 0],
                    [98, 7, 32, 0],
                    [9, "rt_fma_soft_v2f64"],
                    [4, 1, 4702111234474983745],
                    [3, 0, 72, 1],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "overlaps protected frame header/retaddr"
        ],
        [
            "vscr-neg-fma-ret-rax-savedrbp",
            True,
            xav_pol_dump(
                "xfn_vscren2",
                0,
                [
                    [0, "xfn_vscren2"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 64],
                    [14, 7, 5, -64],
                    [98, 7, 0, 0],
                    [98, 7, 16, 0],
                    [98, 7, 32, 0],
                    [9, "rt_fma_soft_v2f64"],
                    [4, 1, 4702111234474983745],
                    [3, 0, 64, 1],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "overlaps protected frame header/retaddr"
        ],
        [
            "vscr-neg-fma-ret-rax-escape",
            True,
            xav_pol_dump(
                "xfn_vscren3",
                0,
                [
                    [0, "xfn_vscren3"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 64],
                    [14, 7, 5, -64],
                    [98, 7, 0, 0],
                    [98, 7, 16, 0],
                    [98, 7, 32, 0],
                    [9, "rt_fma_soft_v2f64"],
                    [3, 5, -24, 0],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "frame-derived address"
        ],
        [
            "vscr-neg-f16w-ret-rax-retaddr",
            True,
            xav_pol_dump(
                "xfn_vscren4",
                0,
                [
                    [0, "xfn_vscren4"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 64],
                    [14, 7, 5, -32],
                    [98, 7, 0, 0],
                    [163, 6, 6],
                    [9, "rt_f16_widen_v"],
                    [4, 1, 4702111234474983745],
                    [3, 0, 40, 1],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "overlaps protected frame header/retaddr"
        ],
        [
            "vscr-neg-fma-uninit-input",
            True,
            xav_pol_dump(
                "xfn_vscren5",
                0,
                [
                    [0, "xfn_vscren5"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 64],
                    [14, 7, 5, -64],
                    [98, 7, 0, 0],
                    [9, "rt_fma_soft_v2f64"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "vector scratch footprint [rbp-64..-16) is not pre-initialized raw scratch for rt_fma_soft_v2f64"
        ],
        [
            "vscr-neg-narrow-uninit-input",
            True,
            xav_pol_dump(
                "xfn_vscren6",
                0,
                [
                    [0, "xfn_vscren6"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 48],
                    [14, 7, 5, -48],
                    [98, 7, 0, 0],
                    [9, "rt_f16_narrow_v"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "vector scratch footprint [rbp-48..-16) is not pre-initialized raw scratch for rt_f16_narrow_v"
        ],
        [
            "vscr-neg-fma-heap-ptr-input",
            True,
            xav_pol_dump(
                "xfn_vscren7h",
                1,
                [
                    [0, "xfn_vscren7h"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [20, 7],
                    [12, 4, 96],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [14, 7, 5, -80],
                    [98, 7, 0, 0],
                    [98, 7, 16, 0],
                    [98, 7, 32, 0],
                    [3, 5, -48, 0],
                    [9, "rt_fma_soft_v2f64"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "vector scratch footprint [rbp-80..-32) is not pre-initialized raw scratch for rt_fma_soft_v2f64"
        ],
        [
            "vscr-neg-fma-adr-input",
            True,
            xav_pol_dump(
                "xfn_vscren7",
                1,
                [
                    [0, "xfn_vscren7"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [20, 7],
                    [12, 4, 96],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [31, 0, -8],
                    [14, 7, 5, -80],
                    [98, 7, 0, 0],
                    [98, 7, 16, 0],
                    [98, 7, 32, 0],
                    [3, 5, -48, 0],
                    [9, "rt_fma_soft_v2f64"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "reads an address spill into unmarked raw output for rt_fma_soft_v2f64"
        ],
        [
            "vscr-neg-f16w-adr-input",
            True,
            xav_pol_dump(
                "xfn_vscren8",
                1,
                [
                    [0, "xfn_vscren8"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [20, 7],
                    [12, 4, 64],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [31, 0, -8],
                    [14, 7, 5, -48],
                    [98, 7, 0, 0],
                    [3, 5, -40, 0],
                    [4, 6, 1],
                    [9, "rt_f16_widen_v"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "reads an address spill into unmarked raw output for rt_f16_widen_v"
        ],
        [
            "vscr-neg-fma-clob-overlap",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_vscren9a",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_vscren9a"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 64],
                            [9, "xfn_vscren9b"],
                            [14, 7, 5, -64],
                            [98, 7, 0, 0],
                            [98, 7, 16, 0],
                            [98, 7, 32, 0],
                            [3, 5, -24, 6],
                            [9, "rt_fma_soft_v2f64"],
                            [4, 0, 7],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    ["xfn_vscren9b", 0, 80, True, [[0, "xfn_vscren9b"], [70, 6, 0], [4, 0, 7], [21]]]
                ]
            ),
            "overlaps call-clobbered spill slot for rt_fma_soft_v2f64"
        ],
        [
            "vscr-neg-f16w-half-ubnd3",
            True,
            xav_pol_dump(
                "xfn_vscren10",
                0,
                [
                    [0, "xfn_vscren10"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 32],
                    [14, 7, 5, -32],
                    [98, 7, 0, 0],
                    [10, 6, 3],
                    [5, "ae", 1],
                    [9, "rt_f16_widen_v"],
                    [0, 1],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
        ],
        [
            "vscr-neg-f16w-half-tc-ubnd2",
            True,
            xav_pol_dump(
                "xfn_vscren11",
                0,
                [
                    [0, "xfn_vscren11"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 32],
                    [14, 7, 5, -32],
                    [98, 7, 0, 0],
                    [70, 6, 0],
                    [10, 6, 2],
                    [5, "ae", 1],
                    [9, "rt_f16_widen_v"],
                    [0, 1],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "thread-context pointer passed in rsi to rt_f16_widen_v"
        ],
        [
            "ext-bytes-neg-internal-resolve-denied",
            None,
            xav_pol_dump(
                "xfn_ebneg1",
                0,
                [
                    [0, "xfn_ebneg1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 7],
                    [9, "rt_ext_bytes_resolve"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "non-user-callable runtime routine: rt_ext_bytes_resolve"
        ],
        [
            "mut-bytes-neg-internal-resolve-denied",
            None,
            xav_pol_dump(
                "xfn_ebneg2",
                0,
                [
                    [0, "xfn_ebneg2"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 7],
                    [9, "rt_mut_bytes_resolve"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "non-user-callable runtime routine: rt_mut_bytes_resolve"
        ],
        [
            "ext-bytes-neg-ffi-wrap-strict-unpriv",
            True,
            xav_pol_dump(
                "xfn_ebneg3",
                0,
                [
                    [0, "xfn_ebneg3"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 7],
                    [9, "rt_ffi_ext_bytes_wrap"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_ext_bytes_wrap"
        ],
        [
            "ext-bytes-neg-ffi-handle-strict-unpriv",
            True,
            xav_pol_dump(
                "xfn_ebneg4",
                0,
                [
                    [0, "xfn_ebneg4"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 7],
                    [9, "rt_ffi_handle_new"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_handle_new"
        ],
        [
            "ext-bytes-neg-f32-dot-u-raw-rax-gc-slot",
            True,
            xav_pol_dump(
                "xfn_ebneg5",
                1,
                [
                    [0, "xfn_ebneg5"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [12, 4, 16],
                    [142, 5, -16, 7],
                    [4, 7, 7],
                    [4, 6, 0],
                    [4, 2, 7],
                    [4, 1, 0],
                    [9, "rt_ext_bytes_f32_dot_at_u"],
                    [3, 5, -16, 0],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "R1 violation: raw/uninit value live in GC-root slot"
        ]
    ]

# Direct unit checks for vector-scratch CFI memory taint (`cfm`), helper arity/use-mask, and unframed end overlap.
def xav_run_vscr_unit_tests():
    st_cfi = xav_amir_st_cfi(
        xav_amir_mk_st(-72, 0, 3, 4096, 0, 1515543125, 0, None, 0, 0, map_put({}, 7, -72), {}, 0, 0),
        0,
        0,
        None
    )
    st_unf = xav_amir_mk_st(-64, 0, 0, 4096, 0, 1515543125, 0, None, 0, 0, map_put({}, 7, -16), {}, 0, 0)
    unf_err = xav_amir_vec_scratch_err(st_unf, 48, "rt_fma_soft_v2f64", "u_vscr", 0)
    _a, _b, m1, _e = xav_amir_cfi_words([9, "rt_fma_soft_v2f64"], None, st_cfi, 0, 0, 1515543125, {}, {})
    if (al_num_eq((xav_cfm_get(m1, -72) & 1), 0) or al_num_eq((xav_cfm_get(m1, -64) & 1), 0)):
        return (None, "vscr unit failed: xav-amir-cfi-words did not taint [buf, buf+16) in cfm")
    elif (not (al_num_eq(xav_amir_rt_arity("rt_fma_soft_v2f64"), 1) and
        al_num_eq(xav_amir_rt_arity("rt_fma_soft_v4f32"), 1) and
        al_num_eq(xav_amir_rt_arity("rt_f16_narrow_v"), 1) and
        al_num_eq(xav_amir_rt_arity("rt_f16_widen_v"), 2) and
        al_num_eq(xav_amir_rt_use_mask("rt_fma_soft_v2f64"), 128) and
        al_num_eq(xav_amir_rt_use_mask("rt_f16_widen_v"), 192))):
        return (None, "vscr unit failed: vector scratch helper arity/use-mask mismatch")
    elif (not al_truthy(xav_str_contains_p(unf_err, "unframed vector scratch buffer overlaps saved rbp/caller frame"))):
        return (None, ("vscr unit failed: unframed end overlap check missed: " + unf_err))
    else:
        return (True, None)

# Negatives (R159) on catch-handler lanes: x1..x7 are dead at a handler (whatever this function, the thrower or the
# unwinder left there) and x10 holds the live outer record after rt_unwind_return; only the verified multi-value
# receive (entry marker == x29 and entry count > lane, the marker and count unchanged since entry, the lane untouched
# and the other csel source plain) revives a lane.
# local
def xav_a64_neg_r159_cases() -> list[Any]:
    un = "store through unknown-offset frame/TC pointer x"
    es = "forbidden store escaping TC/frame/stack pointer to memory"
    return [
        [
            "a64-neg-r159-lane-x1-link",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15901",
                [[sym("ldr-x"), 1, 29, 0], [sym("bl"), "rt_b_car"]],
                [[sym("movz"), 0, 4096, 0], [sym("str-x"), 0, 1, 8]]
            ),
            ("xfn_r15901@38: " + un + "1")
        ],
        [
            "a64-neg-r159-lane-x3-trap",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15902",
                [[sym("ldr-x"), 3, 29, 0], [sym("cbz"), 4, "rt_prim_oob"]],
                [[sym("movz"), 0, 4096, 0], [sym("str-x"), 0, 3, 8]]
            ),
            ("xfn_r15902@38: " + un + "3")
        ],
        [
            "a64-neg-r159-lane-x7-tc",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15903",
                [[sym("mov-rr"), 7, 28], [sym("bl"), "rt_b_car"]],
                [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 7, 496]]
            ),
            ("xfn_r15903@38: " + un + "7")
        ],
        [
            "a64-neg-r159-lane-x1-outer-record",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15904",
                [[sym("bl"), "rt_b_car"]],
                [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 1, 24]]
            ),
            ("xfn_r15904@37: " + un + "1")
        ],
        [
            "a64-neg-r159-lane-x2-popped-record",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15905",
                [[sym("bl"), "rt_b_car"]],
                [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 2, 24]]
            ),
            ("xfn_r15905@37: " + un + "2")
        ],
        [
            "a64-neg-r159-x10-prev-link",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15906",
                [[sym("bl"), "rt_b_car"]],
                [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 10, 24]]
            ),
            ("xfn_r15906@37: " + un + "10")
        ],
        [
            "a64-neg-r159-lane-clean-pre-throw",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15907",
                [[sym("movz"), 3, 5, 0], [sym("bl"), "rt_b_car"]],
                [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 3, 0]]
            ),
            ("xfn_r15907@38: " + un + "3")
        ],
        [
            "a64-neg-r159-lane-stored",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15908",
                [[sym("movz"), 5, 7, 0], [sym("bl"), "rt_b_car"]],
                [[sym("str-x"), 5, 0, 0]]
            ),
            ("xfn_r15908@37: " + es)
        ],
        [
            "a64-neg-r159-recv-marker-stored",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15909",
                [[sym("bl"), "rt_b_car"]],
                xav_a64_r159_recv([[sym("str-x"), 29, 28, 224], [sym("movz"), 17, 8, 0], [sym("str-x"), 17, 28, 216]], [
                    [sym("ccmp-i"), 17, 1, 4, "eq"],
                    [sym("csel"), 1, 1, 16, "gt"],
                    [sym("str-x"), 31, 28, 224],
                    [sym("str-x"), 1, 0, 0]
                ])
            ),
            ("xfn_r15909@45: " + es)
        ],
        [
            "a64-neg-r159-recv-nzcv0",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15910",
                [[sym("bl"), "rt_b_car"]],
                xav_a64_r159_recv(None, [
                    [sym("ccmp-i"), 17, 1, 0, "eq"],
                    [sym("csel"), 1, 1, 16, "gt"],
                    [sym("str-x"), 31, 28, 224],
                    [sym("str-x"), 1, 0, 0]
                ])
            ),
            ("xfn_r15910@42: " + es)
        ],
        [
            "a64-neg-r159-recv-lane-above-count",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15911",
                [[sym("bl"), "rt_b_car"]],
                xav_a64_r159_recv(None, [
                    [sym("ccmp-i"), 17, 1, 4, "eq"],
                    [sym("csel"), 2, 2, 16, "gt"],
                    [sym("str-x"), 31, 28, 224],
                    [sym("str-x"), 2, 0, 0]
                ])
            ),
            ("xfn_r15911@42: " + es)
        ],
        [
            "a64-neg-r159-recv-flags-clobbered",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15912",
                [[sym("bl"), "rt_b_car"]],
                xav_a64_r159_recv(None, [
                    [sym("cmp-i"), 0, 0],
                    [sym("ccmp-i"), 17, 1, 4, "eq"],
                    [sym("csel"), 1, 1, 16, "gt"],
                    [sym("str-x"), 31, 28, 224],
                    [sym("str-x"), 1, 0, 0]
                ])
            ),
            ("xfn_r15912@43: " + es)
        ],
        [
            "a64-neg-r159-recv-flags-subs",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15932",
                [[sym("bl"), "rt_b_car"]],
                xav_a64_r159_recv(None, [
                    [sym("ccmp-i"), 17, 1, 4, "eq"],
                    [sym("subs-i"), 12, 12, 0],
                    [sym("csel"), 1, 1, 16, "gt"],
                    [sym("str-x"), 31, 28, 224],
                    [sym("str-x"), 1, 0, 0]
                ])
            ),
            ("xfn_r15932@43: " + es)
        ],
        [
            "a64-neg-r159-recv-count-forged",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15913",
                [[sym("bl"), "rt_b_car"]],
                [
                    [sym("ldr-x"), 16, 28, 224],
                    [sym("movz"), 17, 8, 0],
                    [sym("cmp-r"), 16, 29],
                    [sym("movz"), 16, 7, 0],
                    [sym("ccmp-i"), 17, 1, 4, "eq"],
                    [sym("csel"), 1, 1, 16, "gt"],
                    [sym("str-x"), 31, 28, 224],
                    [sym("str-x"), 1, 0, 0]
                ]
            ),
            ("xfn_r15913@43: " + es)
        ],
        [
            "a64-neg-r159-recv-marker-forged",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15914",
                [[sym("bl"), "rt_b_car"]],
                [
                    [sym("ldr-x"), 16, 28, 216],
                    [sym("ldr-x"), 17, 28, 216],
                    [sym("cmp-r"), 16, 29],
                    [sym("movz"), 16, 7, 0],
                    [sym("ccmp-i"), 17, 1, 4, "eq"],
                    [sym("csel"), 1, 1, 16, "gt"],
                    [sym("str-x"), 31, 28, 224],
                    [sym("str-x"), 1, 0, 0]
                ]
            ),
            ("xfn_r15914@43: " + es)
        ],
        [
            "a64-neg-r159-recv-count-unchecked-marker",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15915",
                [[sym("bl"), "rt_b_car"]],
                [
                    [sym("ldr-x"), 17, 28, 216],
                    [sym("movz"), 16, 7, 0],
                    [sym("cmp-i"), 17, 1],
                    [sym("csel"), 1, 1, 16, "gt"],
                    [sym("str-x"), 31, 28, 224],
                    [sym("str-x"), 1, 0, 0]
                ]
            ),
            ("xfn_r15915@41: " + es)
        ],
        [
            "a64-neg-r159-recv-marker-mismatch-edge",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15916",
                [[sym("bl"), "rt_b_car"]],
                [
                    [sym("ldr-x"), 16, 28, 224],
                    [sym("cmp-r"), 16, 29],
                    [sym("bcond"), "eq", ".Lk"],
                    [sym("ldr-x"), 17, 28, 216],
                    [sym("movz"), 16, 7, 0],
                    [sym("cmp-i"), 17, 1],
                    [sym("csel"), 1, 1, 16, "gt"],
                    [sym("str-x"), 1, 0, 0],
                    [sym("lbl"), ".Lk"],
                    [sym("str-x"), 31, 28, 224]
                ]
            ),
            ("xfn_r15916@43: " + es)
        ],
        [
            "a64-neg-r159-recv-mkok-other-flags",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15933",
                [[sym("bl"), "rt_b_car"]],
                [
                    [sym("cmp-i"), 0, 0],
                    [sym("bcond"), "ne", ".Lk"],
                    [sym("ldr-x"), 17, 28, 216],
                    [sym("movz"), 16, 7, 0],
                    [sym("cmp-i"), 17, 1],
                    [sym("csel"), 1, 1, 16, "gt"],
                    [sym("str-x"), 1, 0, 0],
                    [sym("lbl"), ".Lk"],
                    [sym("str-x"), 31, 28, 224]
                ]
            ),
            ("xfn_r15933@42: " + es)
        ],
        [
            "a64-neg-r159-recv-lane-overwritten",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15917",
                [[sym("bl"), "rt_b_car"]],
                xav_a64_r159_recv([[sym("add-i"), 1, 29, 0]], [
                    [sym("ccmp-i"), 17, 1, 4, "eq"],
                    [sym("csel"), 1, 1, 16, "gt"],
                    [sym("str-x"), 31, 28, 224],
                    [sym("str-x"), 1, 0, 0]
                ])
            ),
            ("xfn_r15917@43: " + es)
        ],
        [
            "a64-neg-r159-recv-else-pointer",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15918",
                [[sym("bl"), "rt_b_car"]],
                xav_a64_r159_recv(None, [
                    [sym("ccmp-i"), 17, 1, 4, "eq"],
                    [sym("csel"), 1, 1, 29, "gt"],
                    [sym("str-x"), 31, 28, 224],
                    [sym("str-x"), 1, 0, 0]
                ])
            ),
            ("xfn_r15918@42: " + es)
        ]
    ]

# Negatives (R159) on deliveries and trap edges: x0 handed to rt_unwind_return (branch, call or conditional branch) and
# x0..x7 at an inline catch unwind tail may not be frame, stack, TC or catch pointers, a trap edge carries this
# function's own x0 (an address, the handler label the catch-enter sequence leaves there, or a forged closure word),
# static addresses in x8..x27 and the FP/SIMD registers stay tainted across the unwind, and a dead lane is no closure.
# local
def xav_a64_neg_r159_cases_b() -> list[Any]:
    un = "store through unknown-offset frame/TC pointer x"
    sa = "forbidden store through static code/data label address x"
    dv = "catch-return value x0 is a frame/stack/TC pointer"
    cc = "closure dispatcher rt_call_clo called with an unverified closure value in x0"
    return [
        [
            "a64-neg-r159-deliver-b",
            True,
            xav_a64_dump(
                "xfn_r15919",
                [
                    [sym("lbl"), "xfn_r15919"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("add-i"), 0, 31, 0],
                    [sym("b"), "rt_unwind_return"]
                ]
            ),
            ("xfn_r15919@4: " + dv)
        ],
        [
            "a64-neg-r159-deliver-bl",
            True,
            xav_a64_dump(
                "xfn_r15920",
                [
                    [sym("lbl"), "xfn_r15920"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("mov-rr"), 0, 28],
                    [sym("bl"), "rt_unwind_return"],
                    [sym("brk"), 0]
                ]
            ),
            ("xfn_r15920@4: " + dv)
        ],
        [
            "a64-neg-r159-deliver-cbz",
            True,
            xav_a64_dump(
                "xfn_r15921",
                [
                    [sym("lbl"), "xfn_r15921"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("add-i"), 0, 29, 0],
                    [sym("cbz"), 4, "rt_unwind_return"],
                    [sym("movz"), 0, 0, 0],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            ("xfn_r15921@4: " + dv)
        ],
        [
            "a64-neg-r159-deliver-tail-lane",
            True,
            xav_a64_dump(
                "xfn_r15922",
                [
                    [sym("lbl"), "xfn_r15922"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movz"), 0, 1, 0],
                    [sym("add-i"), 3, 29, 0],
                    [sym("ldr-x"), 9, 28, 208],
                    [sym("cbz"), 9, "rt_unwind_return"],
                    [sym("movz"), 16, 2, 0],
                    [sym("str-x"), 16, 28, 216],
                    [sym("ldr-x"), 16, 9, 8],
                    [sym("str-x"), 16, 28, 224],
                    [sym("ldr-x"), 16, 9, 0],
                    [sym("str-x"), 16, 28, 208],
                    [sym("ldp-off"), 29, 16, 9, 1],
                    [sym("mov-rr"), 31, 16],
                    [sym("ldr-x"), 16, 9, 24],
                    [sym("br"), 16]
                ]
            ),
            "xfn_r15922@13: catch unwind tail delivers a frame/stack/TC pointer in x3"
        ],
        [
            "a64-neg-r159-trap-call-x0-label",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15934",
                [[sym("adr-lbl"), 0, ".Lj"], [sym("bl"), "rt_unwind_return"]],
                [[sym("movz"), 1, 0, 0], [sym("str-x"), 1, 0, 0]]
            ),
            ("xfn_r15934@38: " + sa + "0")
        ],
        [
            "a64-neg-r159-trap-x0-frame",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15923",
                [[sym("add-i"), 0, 29, 0], [sym("cbz"), 4, "rt_prim_oob"], [sym("movz"), 0, 0, 0]],
                [[sym("movz"), 1, 0, 0], [sym("str-x"), 1, 0, 8]]
            ),
            ("xfn_r15923@39: " + un + "0")
        ],
        [
            "a64-neg-r159-trap-x0-handler-label",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15924",
                [[sym("cbz"), 4, "rt_prim_oob"]],
                [[sym("movz"), 1, 0, 0], [sym("str-x"), 1, 0, 0]]
            ),
            ("xfn_r15924@37: " + sa + "0")
        ],
        [
            "a64-neg-r159-sa-x11-call",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15925",
                [[sym("adr-lbl"), 11, ".Lj"], [sym("bl"), "rt_b_car"]],
                [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 11, 0]]
            ),
            ("xfn_r15925@38: " + sa + "11")
        ],
        [
            "a64-neg-r159-sa-x17-trap",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15926",
                [[sym("adr-lbl"), 17, ".Lj"], [sym("cbz"), 4, "rt_prim_oob"]],
                [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 17, 0]]
            ),
            ("xfn_r15926@38: " + sa + "17")
        ],
        [
            "a64-neg-r159-sa-x10-trap",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15927",
                [[sym("adr-lbl"), 10, ".Lj"], [sym("b"), "rt_prim_oob"]],
                [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 10, 0]]
            ),
            ("xfn_r15927@38: " + sa + "10")
        ],
        [
            "a64-neg-r159-sa-x8-call",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15928",
                [[sym("adr-lbl"), 8, ".Lj"], [sym("bl"), "rt_b_car"]],
                [[sym("movz"), 0, 0, 0], [sym("str-x"), 0, 8, 0]]
            ),
            ("xfn_r15928@38: " + sa + "8")
        ],
        [
            "a64-neg-r159-sa-d0-call",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15929",
                [[sym("adr-lbl"), 11, ".Lj"], [sym("fmov-dx"), 0, 11], [sym("bl"), "rt_b_car"]],
                [[sym("fmov-xd"), 12, 0], [sym("movz"), 0, 0, 0], [sym("str-x"), 0, 12, 0]]
            ),
            ("xfn_r15929@40: " + sa + "12")
        ],
        [
            "a64-neg-r159-lane-forged-closure",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15930",
                [[sym("movz"), 3, 4, 0], [sym("movk"), 3, 4096, 1], [sym("bl"), "rt_b_car"]],
                [[sym("mov-rr"), 0, 3], [sym("movz"), 1, 0, 0], [sym("bl"), "rt_call_clo"]]
            ),
            ("xfn_r15930@40: " + cc)
        ],
        [
            "a64-neg-r159-trap-x0-forged-closure",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r15931",
                [
                    [sym("movz"), 0, 4, 0],
                    [sym("movk"), 0, 4096, 1],
                    [sym("cbz"), 4, "rt_prim_oob"],
                    [sym("movz"), 0, 0, 0]
                ],
                [[sym("movz"), 1, 0, 0], [sym("bl"), "rt_call_clo"]]
            ),
            ("xfn_r15931@40: " + cc)
        ]
    ]

# The compiled multi-value receive head (load the count and the marker, compare the marker with x29, load the tagged nil)
# after `pre`, followed by the lane selects `lanes`.
# local
def xav_a64_r159_recv(pre: list[Any], lanes: list[Any]) -> list[Any]:
    return append(
        pre,
        append([[sym("ldp-off"), 17, 16, 28, 27], [sym("cmp-r"), 16, 29], [sym("movz"), 16, 7, 0]], lanes)
    )

# Positives (R159): compiled multi-value receives revive the lanes they check (the cascade with skipped lanes and a
# csel into another register, the branching form for nine or more values) as plain values a handler may also dispatch
# as closures, pre-throw pointers in lanes and x10 stay harmless when the receive replaces them, and checked deliveries
# (nil to rt_unwind_return, clean mv tail lanes) pass.
# local
def xav_a64_r159_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-r159-recv-skipped-lanes",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r159p1",
                [[sym("bl"), "rt_b_car"]],
                [
                    [sym("ldp-off"), 17, 16, 28, 27],
                    [sym("cmp-r"), 16, 29],
                    [sym("movz"), 16, 7, 0],
                    [sym("ccmp-i"), 17, 1, 4, "eq"],
                    [sym("ccmp-i"), 17, 2, 4, "gt"],
                    [sym("ccmp-i"), 17, 3, 4, "gt"],
                    [sym("csel"), 3, 3, 16, "gt"],
                    [sym("ccmp-i"), 17, 4, 4, "gt"],
                    [sym("ccmp-i"), 17, 5, 4, "gt"],
                    [sym("ccmp-i"), 17, 6, 4, "gt"],
                    [sym("ccmp-i"), 17, 7, 4, "gt"],
                    [sym("csel"), 20, 7, 16, "gt"],
                    [sym("str-x"), 31, 28, 224],
                    [sym("stp-off"), 3, 20, 0, 0]
                ]
            )
        ],
        [
            "a64-pos-r159-recv-branching",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r159p2",
                [[sym("bl"), "rt_b_car"]],
                [
                    [sym("ldr-x"), 16, 28, 224],
                    [sym("cmp-r"), 16, 29],
                    [sym("bcond"), "ne", ".Lsng"],
                    [sym("ldr-x"), 17, 28, 216],
                    [sym("stur-x"), 17, 29, -64],
                    [sym("movz"), 16, 7, 0],
                    [sym("cmp-i"), 17, 1],
                    [sym("csel"), 1, 1, 16, "gt"],
                    [sym("cmp-i"), 17, 2],
                    [sym("csel"), 2, 2, 16, "gt"],
                    [sym("stp-off"), 1, 2, 0, 0],
                    [sym("b"), ".Ldn"],
                    [sym("lbl"), ".Lsng"],
                    [sym("movz"), 3, 7, 0],
                    [sym("stp-off"), 3, 3, 0, 0],
                    [sym("lbl"), ".Ldn"],
                    [sym("str-x"), 31, 28, 224]
                ]
            )
        ],
        [
            "a64-pos-r159-recv-replaces-ptrs",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r159p3",
                [[sym("ldr-x"), 3, 29, 0], [sym("add-i"), 10, 29, 0], [sym("bl"), "rt_b_car"]],
                [
                    [sym("ldp-off"), 17, 16, 28, 27],
                    [sym("cmp-r"), 16, 29],
                    [sym("movz"), 16, 7, 0],
                    [sym("ccmp-i"), 17, 1, 4, "eq"],
                    [sym("csel"), 1, 1, 16, "gt"],
                    [sym("ccmp-i"), 17, 2, 4, "gt"],
                    [sym("csel"), 2, 2, 16, "gt"],
                    [sym("str-x"), 31, 28, 224],
                    [sym("mov-rr"), 3, 0],
                    [sym("stp-off"), 1, 2, 3, 0]
                ]
            )
        ],
        [
            "a64-pos-r159-deliver-nil",
            True,
            xav_a64_dump(
                "xfn_r159p4",
                [
                    [sym("lbl"), "xfn_r159p4"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movz"), 0, 7, 0],
                    [sym("str-x"), 31, 28, 224],
                    [sym("b"), "rt_unwind_return"]
                ]
            )
        ],
        [
            "a64-pos-r159-deliver-tail",
            True,
            xav_a64_dump(
                "xfn_r159p5",
                [
                    [sym("lbl"), "xfn_r159p5"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movz"), 0, 1, 0],
                    [sym("movz"), 1, 2, 0],
                    [sym("ldr-x"), 9, 28, 208],
                    [sym("cbz"), 9, "rt_unwind_return"],
                    [sym("movz"), 16, 2, 0],
                    [sym("str-x"), 16, 28, 216],
                    [sym("ldr-x"), 16, 9, 8],
                    [sym("str-x"), 16, 28, 224],
                    [sym("ldr-x"), 16, 9, 0],
                    [sym("str-x"), 16, 28, 208],
                    [sym("ldp-off"), 29, 16, 9, 1],
                    [sym("mov-rr"), 31, 16],
                    [sym("ldr-x"), 16, 9, 24],
                    [sym("br"), 16]
                ]
            )
        ],
        [
            "a64-pos-r159-recv-closure",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r159p7",
                [[sym("bl"), "rt_b_car"]],
                xav_a64_r159_recv(None, [
                    [sym("ccmp-i"), 17, 1, 4, "eq"],
                    [sym("csel"), 1, 1, 16, "gt"],
                    [sym("str-x"), 31, 28, 224],
                    [sym("mov-rr"), 0, 1],
                    [sym("movz"), 1, 0, 0],
                    [sym("bl"), "rt_call_clo"]
                ])
            )
        ],
        [
            "a64-pos-r159-sa-overwritten",
            True,
            xav_a64_w6_catch_fn(
                "xfn_r159p6",
                [[sym("adr-lbl"), 11, ".Lj"], [sym("bl"), "rt_b_car"]],
                [[sym("movz"), 11, 0, 0], [sym("str-x"), 0, 31, 0]]
            )
        ]
    ]

# Negative AArch64 fixtures (R191): staged-array window bounds/provenance/unwritten/dead-spill checks for variadic
# `rt_b_vec`/`rt_b_list`/`rt_b_funcall` and `rt_call_clo`, `rt_tail_guard` variadic rejection, and frame/stack/TC
# pointer argument checks on `rt_*`, user calls and indirect closure calls (`blr`).
# local
def xav_a64_neg_r191_staged_cases() -> list[Any]:
    return [
        [
            "a64-neg-r191-vec-saved-fp",
            True,
            xav_a64_dump(
                "xfn_r191_01",
                [
                    [sym("lbl"), "xfn_r191_01"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movz"), 0, 2, 0],
                    [sym("mov-rr"), 1, 29],
                    [sym("bl"), "rt_b_vec"],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "staged-array footprint [-16..0) overlaps saved x29/x30 or caller frame for rt_b_vec"
        ],
        [
            "a64-neg-r191-vec-tc-base",
            True,
            xav_a64_dump(
                "xfn_r191_02",
                [
                    [sym("lbl"), "xfn_r191_02"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movz"), 0, 2, 0],
                    [sym("mov-rr"), 1, 28],
                    [sym("bl"), "rt_b_vec"],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "staged-array base in x1 is not a tracked own-stack pointer for rt_b_vec"
        ],
        [
            "a64-neg-r191-list-dead-spill",
            True,
            xav_a64_dump(
                "xfn_r191_03",
                [
                    [sym("lbl"), "xfn_r191_03"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("bl"), "rt_b_null"],
                    [sym("str-x"), 17, 31, 0],
                    [sym("movz"), 0, 1, 0],
                    [sym("mov-rr"), 1, 31],
                    [sym("bl"), "rt_b_list"],
                    [sym("add-i"), 31, 31, 16],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "staged-array footprint [-32..-24) contains dead scratch spill for rt_b_list"
        ],
        [
            "a64-neg-r191-vec-oob-cnt",
            True,
            xav_a64_dump(
                "xfn_r191_04",
                [
                    [sym("lbl"), "xfn_r191_04"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("movz"), 10, 7, 0],
                    [sym("str-x"), 10, 31, 0],
                    [sym("movz"), 0, 100, 0],
                    [sym("mov-rr"), 1, 31],
                    [sym("bl"), "rt_b_vec"],
                    [sym("add-i"), 31, 31, 16],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "staged-array footprint [-32..768) overlaps saved x29/x30 or caller frame for rt_b_vec"
        ],
        [
            "a64-neg-r191-vec-unbounded-cnt",
            True,
            xav_a64_dump(
                "xfn_r191_05",
                [
                    [sym("lbl"), "xfn_r191_05"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("movz"), 10, 7, 0],
                    [sym("str-x"), 10, 31, 0],
                    [sym("mov-rr"), 1, 31],
                    [sym("bl"), "rt_b_vec"],
                    [sym("add-i"), 31, 31, 16],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "staged-array count in x0 has no proven upper bound for rt_b_vec"
        ],
        [
            "a64-neg-r191-vec-unwritten-slot",
            True,
            xav_a64_dump(
                "xfn_r191_06",
                [
                    [sym("lbl"), "xfn_r191_06"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("movz"), 10, 7, 0],
                    [sym("str-x"), 10, 31, 0],
                    [sym("movz"), 0, 2, 0],
                    [sym("mov-rr"), 1, 31],
                    [sym("bl"), "rt_b_vec"],
                    [sym("add-i"), 31, 31, 16],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "staged-array footprint [-32..-16) contains unwritten stack bytes for rt_b_vec"
        ],
        [
            "a64-neg-r191-vec-forged-base",
            True,
            xav_a64_dump(
                "xfn_r191_07",
                [
                    [sym("lbl"), "xfn_r191_07"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movz"), 0, 2, 0],
                    [sym("movz"), 1, 64, 1],
                    [sym("bl"), "rt_b_vec"],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "staged-array base in x1 is not a tracked own-stack pointer for rt_b_vec"
        ],
        [
            "a64-neg-r191-vec-tail-guard",
            True,
            xav_a64_dump(
                "xfn_r191_08",
                [
                    [sym("lbl"), "xfn_r191_08"],
                    [sym("adr-lbl"), 10, "rt_b_vec"],
                    [sym("movz"), 11, 1, 0],
                    [sym("movz"), 0, 2, 0],
                    [sym("mov-rr"), 1, 31],
                    [sym("b"), "rt_tail_guard"]
                ]
            ),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        [
            "a64-neg-r191-call-clo-bad-argv",
            True,
            xav_a64_dump(
                "xfn_r191_09",
                [
                    [sym("lbl"), "xfn_r191_09"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movz"), 1, 2, 0],
                    [sym("mov-rr"), 2, 29],
                    [sym("bl"), "rt_call_clo"],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "staged-array footprint [-16..0) overlaps saved x29/x30 or caller frame for rt_call_clo"
        ],
        [
            "a64-neg-r191-funcall-oob-argc",
            True,
            xav_a64_dump(
                "xfn_r191_10",
                [
                    [sym("lbl"), "xfn_r191_10"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("str-x"), 0, 31, 0],
                    [sym("movz"), 0, 10, 0],
                    [sym("mov-rr"), 1, 31],
                    [sym("bl"), "rt_b_funcall"],
                    [sym("add-i"), 31, 31, 16],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "staged-array footprint [-32..48) overlaps saved x29/x30 or caller frame for rt_b_funcall"
        ],
        [
            "a64-neg-r191-cons-x29-arg",
            True,
            xav_a64_dump(
                "xfn_r191_11",
                [
                    [sym("lbl"), "xfn_r191_11"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("mov-rr"), 0, 29],
                    [sym("movz"), 1, 7, 0],
                    [sym("bl"), "rt_b_cons"],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "frame/stack/TC pointer passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191-user-call-x29",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r191_12a",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191_12a"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("mov-rr"), 0, 29],
                            [sym("bl"), "xfn_r191_12b"],
                            [sym("str-x"), 1, 0, 8],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_r191_12b", 0, 0, None, [[sym("lbl"), "xfn_r191_12b"], [sym("ret")]]]
                ]
            ],
            "frame/stack/TC pointer passed in x0 to xfn_r191_12b"
        ],
        [
            "a64-neg-r191-blr-x29-arg",
            True,
            xav_a64_dump(
                "xfn_r191_13",
                [
                    [sym("lbl"), "xfn_r191_13"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("and-bm"), 17, 0, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("mov-rr"), 9, 0],
                    [sym("ldur-x"), 16, 0, 4],
                    [sym("mov-rr"), 0, 29],
                    [sym("blr"), 16],
                    [sym("lbl"), ".Lx"],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "frame/stack/TC pointer passed in x0 to closure call blr"
        ]
    ]

# Negative AArch64 fixtures (R191): unwritten stack byte reads (`sub-i`, stale re-lower, partial write over-read,
# one-arm CFG join, FP/SIMD unwritten load, `tbz` oracle) and saved `x30` return-address leak.
# local
def xav_a64_neg_r191_unwritten_cases() -> list[Any]:
    return [
        [
            "a64-neg-r191-unwritten-u01",
            True,
            xav_a64_dump(
                "xfn_r191_21",
                [
                    [sym("lbl"), "xfn_r191_21"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("ldr-x"), 0, 31, 0],
                    [sym("add-i"), 31, 31, 16],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "read of unwritten stack bytes [-32..-24)"
        ],
        [
            "a64-neg-r191-unwritten-tbz",
            True,
            xav_a64_dump(
                "xfn_r191_22",
                [
                    [sym("lbl"), "xfn_r191_22"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("ldr-x"), 10, 31, 0],
                    [sym("tbz"), 10, 12, ".L0"],
                    [sym("movz"), 0, 8, 0],
                    [sym("b"), ".L1"],
                    [sym("lbl"), ".L0"],
                    [sym("movz"), 0, 0, 0],
                    [sym("lbl"), ".L1"],
                    [sym("add-i"), 31, 31, 16],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "read of unwritten stack bytes [-32..-24)"
        ],
        [
            "a64-neg-r191-stale-relower",
            True,
            xav_a64_dump(
                "xfn_r191_23",
                [
                    [sym("lbl"), "xfn_r191_23"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("movz"), 0, 7, 0],
                    [sym("str-x"), 0, 31, 0],
                    [sym("add-i"), 31, 31, 16],
                    [sym("bl"), "rt_b_null"],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("ldr-x"), 0, 31, 0],
                    [sym("add-i"), 31, 31, 16],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "read of unwritten stack bytes [-32..-24)"
        ],
        [
            "a64-neg-r191-partial-overread",
            True,
            xav_a64_dump(
                "xfn_r191_24",
                [
                    [sym("lbl"), "xfn_r191_24"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("movz"), 0, 0, 0],
                    [sym("str-b"), 0, 31, 0],
                    [sym("ldr-x"), 0, 31, 0],
                    [sym("add-i"), 31, 31, 16],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "read of unwritten stack bytes [-32..-24)"
        ],
        [
            "a64-neg-r191-join-unwritten",
            True,
            xav_a64_dump(
                "xfn_r191_25",
                [
                    [sym("lbl"), "xfn_r191_25"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("cbz"), 0, ".Lm"],
                    [sym("movz"), 1, 8, 0],
                    [sym("str-x"), 1, 31, 0],
                    [sym("lbl"), ".Lm"],
                    [sym("ldr-x"), 0, 31, 0],
                    [sym("add-i"), 31, 31, 16],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "read of unwritten stack bytes [-32..-24)"
        ],
        [
            "a64-neg-r191-saved-x30-return",
            True,
            xav_a64_dump(
                "xfn_r191_26",
                [
                    [sym("lbl"), "xfn_r191_26"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("ldr-x"), 0, 29, 8],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "ret returns a frame/stack/TC pointer in x0"
        ],
        [
            "a64-neg-r191-fp-unwritten-load",
            True,
            xav_a64_dump(
                "xfn_r191_27",
                [
                    [sym("lbl"), "xfn_r191_27"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("ldr-d"), 0, 31, 0],
                    [sym("add-i"), 31, 31, 16],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "read of unwritten stack bytes [-32..-24)"
        ]
    ]

# Positive AArch64 fixtures (R191 / R191b): valid staged `rt_b_vec`, zero-arg `rt_b_list`, exact partial write+read,
# 1-arg user call with dead `x1`, `return-val` arena-unwind save/restore bracket with dead `x2`, inter-procedural
# 1-arg callee chain, catch-handler self-call, verified MV receive after SV call, and arity-1 guarded closure `blr`.
# local
def xav_a64_r191_pos_cases() -> list[Any]:
    cbw = [
        "xfn_r191b_cb1",
        0,
        0,
        None,
        [[sym("lbl"), "xfn_r191b_cb1"], [sym("add-i"), 0, 0, 8], [sym("ret")]]
    ]
    return [
        [
            "a64-pos-r191-vec-staged-valid",
            True,
            xav_a64_dump(
                "xfn_r191p1",
                [
                    [sym("lbl"), "xfn_r191p1"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("movz"), 10, 7, 0],
                    [sym("stp-off"), 10, 10, 31, 0],
                    [sym("movz"), 0, 2, 0],
                    [sym("mov-rr"), 1, 31],
                    [sym("bl"), "rt_b_vec"],
                    [sym("add-i"), 31, 31, 16],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-r191-list-zero-cnt",
            True,
            xav_a64_dump(
                "xfn_r191p2",
                [
                    [sym("lbl"), "xfn_r191p2"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movz"), 0, 0, 0],
                    [sym("movz"), 1, 0, 0],
                    [sym("bl"), "rt_b_list"],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-r191-partial-write-read",
            True,
            xav_a64_dump(
                "xfn_r191p3",
                [
                    [sym("lbl"), "xfn_r191p3"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("movz"), 10, 42, 0],
                    [sym("str-b"), 10, 31, 0],
                    [sym("ldr-b"), 0, 31, 0],
                    [sym("add-i"), 31, 31, 16],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-r191-user-call-dead-x1",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r191p4a",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191p4a"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 1, 29],
                            [sym("bl"), "xfn_r191p4b"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_r191p4b", 0, 0, None, [[sym("lbl"), "xfn_r191p4b"], [sym("ret")]]]
                ]
            ]
        ],
        [
            "a64-pos-r191b-catch-ret-arena-unwind-x2",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r191bp5a",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191bp5a"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 2, 29],
                            [sym("bl"), "xfn_r191bp5b"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_r191bp5b",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191bp5b"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("tbnz"), 0, 63, ".Luw"],
                            [sym("add-i"), 1, 0, 8],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Luw"],
                            [sym("movz"), 0, 8, 0],
                            [sym("movz"), 1, 16, 0],
                            [sym("ldr-x"), 9, 28, 208],
                            [sym("cbz"), 9, "rt_unwind_return"],
                            [sym("add-i12"), 16, 28, 15],
                            [sym("ldr-x"), 16, 16, 4056],
                            [sym("cbz"), 16, ".Lgo"],
                            [sym("stp-pre"), 0, 1, 31, -2],
                            [sym("stp-pre"), 2, 3, 31, -2],
                            [sym("stp-pre"), 4, 5, 31, -2],
                            [sym("stp-pre"), 6, 7, 31, -2],
                            [sym("stp-pre"), 9, 30, 31, -2],
                            [sym("ldr-x"), 0, 9, 8],
                            [sym("mov-rr"), 1, 9],
                            [sym("bl"), "rt_arena_unwind_to"],
                            [sym("ldp-post"), 9, 30, 31, 2],
                            [sym("ldp-post"), 6, 7, 31, 2],
                            [sym("ldp-post"), 4, 5, 31, 2],
                            [sym("ldp-post"), 2, 3, 31, 2],
                            [sym("ldp-post"), 0, 1, 31, 2],
                            [sym("lbl"), ".Lgo"],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 9, 8],
                            [sym("str-x"), 16, 28, 224],
                            [sym("ldr-x"), 16, 9, 0],
                            [sym("str-x"), 16, 28, 208],
                            [sym("ldp-off"), 29, 16, 9, 1],
                            [sym("mov-rr"), 31, 16],
                            [sym("ldr-x"), 16, 9, 24],
                            [sym("br"), 16]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r191b-interproc-callee-chain",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r191bp6a",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191bp6a"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 8, 0],
                            [sym("mov-rr"), 1, 29],
                            [sym("bl"), "xfn_r191bp6b"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_r191bp6b",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191bp6b"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_r191b_cb1"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ]
        ],
        [
            "a64-pos-r191b-mv-revive-after-sv-call",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r191bp7a",
                        0,
                        32,
                        None,
                        [
                            [sym("lbl"), "xfn_r191bp7a"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("movz"), 10, 7, 0],
                            [sym("str-x"), 10, 31, 0],
                            [sym("movz"), 0, 1, 0],
                            [sym("mov-rr"), 1, 31],
                            [sym("bl"), "rt_b_string_append"],
                            [sym("bl"), "xfn_r191bp7m"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("mov-rr"), 0, 1],
                            [sym("bl"), "xfn_r191b_cb1"],
                            [sym("add-i"), 31, 31, 16],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_r191bp7m",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191bp7m"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 8, 0],
                            [sym("movz"), 1, 16, 0],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ]
        ],
        [
            "a64-pos-r191b-blr-guarded-arity1",
            True,
            xav_a64_dump(
                "xfn_r191bp8",
                [
                    [sym("lbl"), "xfn_r191bp8"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("and-bm"), 17, 0, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("ldur-x"), 17, 0, 12],
                    [sym("cmp-i"), 17, 1],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("mov-rr"), 9, 0],
                    [sym("ldur-x"), 16, 9, 4],
                    [sym("mov-rr"), 2, 29],
                    [sym("movz"), 0, 7, 0],
                    [sym("blr"), 16],
                    [sym("lbl"), ".Lx"],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-r191c-cd-own-spill-reload",
            True,
            xav_a64_dump(
                "xfn_r191cp1",
                [
                    [sym("lbl"), "xfn_r191cp1"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("bl"), "rt_b_car"],
                    [sym("stur-x"), 11, 29, -16],
                    [sym("movz"), 11, 7, 0],
                    [sym("ldur-x"), 11, 29, -16],
                    [sym("movz"), 0, 7, 0],
                    [sym("add-i"), 31, 31, 16],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-r191c-mv-fwd-tail-call",
            True,
            xav_a64_dump(
                "xfn_r191cp2",
                [
                    [sym("lbl"), "xfn_r191cp2"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("stur-x"), 0, 29, -16],
                    [sym("movz"), 1, 0, 0],
                    [sym("str-x"), 31, 28, 224],
                    [sym("bl"), "rt_call_clo"],
                    [sym("ldr-x"), 16, 28, 224],
                    [sym("cmp-r"), 16, 29],
                    [sym("bcond"), "ne", ".Ld"],
                    [sym("ldr-x"), 16, 29, 0],
                    [sym("str-x"), 16, 28, 224],
                    [sym("lbl"), ".Ld"],
                    [sym("add-i"), 31, 31, 16],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-r191c-rmv-valid-pair",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-o2",
                None,
                [
                    sym("air-module"),
                    sym("module"),
                    [sym("attrs"), sym("target-independent")],
                    [
                        sym("func"),
                        sym("rmv_pair"),
                        [[sym("a"), sym("val"), [sym("fix")]], [sym("b"), sym("val"), [sym("fix")]]],
                        sym("->"),
                        [sym("val"), sym("val")],
                        [sym("attrs"), sym("raw-mv"), sym("closed-world")],
                        [
                            sym("block"),
                            sym("entry"),
                            [[sym("a"), sym("val"), [sym("fix")]], [sym("b"), sym("val"), [sym("fix")]]],
                            [sym("ret"), sym("a"), sym("b")]
                        ]
                    ],
                    [
                        sym("func"),
                        sym("main"),
                        None,
                        sym("->"),
                        [sym("val")],
                        [sym("attrs"), sym("loop-opt")],
                        [
                            sym("block"),
                            sym("entry"),
                            None,
                            [sym("="), [sym("v0"), sym("val")], [sym("h.const"), [sym("i"), 1]]],
                            [sym("="), [sym("v1"), sym("val")], [sym("h.const"), [sym("i"), 2]]],
                            [
                                sym("="),
                                [[sym("r0"), sym("val")], [sym("r1"), sym("val")]],
                                [sym("call"), [sym("sym"), sym("rmv_pair")], sym("v0"), sym("v1")],
                                [sym("attr"), sym("mv-exact"), True],
                                [
                                    sym("attr"),
                                    sym("abi"),
                                    [[sym("raw-mv")], [sym("params"), "val", "val"], [sym("rets"), "val", "val"]]
                                ]
                            ],
                            [sym("ret"), sym("r1")]
                        ]
                    ]
                ],
                [
                    [
                        "xfn_r191cp3a",
                        0,
                        0,
                        None,
                        [[sym("lbl"), "xfn_r191cp3a"], [sym("ret")]],
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "rmv_pair"],
                            [
                                sym("tier2-v1"),
                                [
                                    sym("sig"),
                                    [sym("params"), sym("val"), sym("val")],
                                    [sym("rets"), sym("val"), sym("val")],
                                    [sym("raw-mv")]
                                ],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ],
                    [
                        "xfn_r191cp3b",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191cp3b"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 8, 0],
                            [sym("movz"), 1, 16, 0],
                            [sym("bl"), "xfn_r191cp3a"],
                            [sym("mov-rr"), 0, 1],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ],
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "main"],
                            [
                                sym("tier2-v1"),
                                [sym("sig"), [sym("params")], [sym("rets"), sym("val")], sym("legacy")],
                                [sym("layout")],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Negative AArch64 fixtures (R191b / R287-1): call-clobbered-dead (`cd-m`, slot 33) laundering across `bl`/`blr`
# for `x0..x15` (`e-caller-saved-x3-cons`, `e-x30-ret`, `e-store-heap`, `e-rt-launder-cons`, `bound-x1`/`x15`,
# TC/FP store-base, load-base, `blr` roundtrip, closure-tail `br` forwarding, and stale MV `csel` revival).
# local
def xav_a64_neg_r191b_cd_cases() -> list[Any]:
    cbw = [
        "xfn_r191b_w",
        0,
        0,
        None,
        [
            [sym("lbl"), "xfn_r191b_w"],
            [sym("movz"), 0, 8, 0],
            [sym("movz"), 1, 16, 0],
            [sym("movz"), 2, 24, 0],
            [sym("ret")]
        ]
    ]
    return [
        [
            "a64-neg-r191b-cd-x3-cons",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r191b_01",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191b_01"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("mov-rr"), 3, 29],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_r191b_w"],
                            [sym("mov-rr"), 0, 3],
                            [sym("movz"), 1, 7, 0],
                            [sym("bl"), "rt_b_cons"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191b-cd-x30-ret",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r191b_02",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191b_02"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("ldr-x"), 3, 29, 8],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_r191b_w"],
                            [sym("mov-rr"), 0, 3],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ],
            "ret returns a call-clobbered dead register in x0"
        ],
        [
            "a64-neg-r191b-cd-store-heap",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r191b_03",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191b_03"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("mov-rr"), 4, 0],
                            [sym("mov-rr"), 3, 29],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_r191b_w"],
                            [sym("str-x"), 3, 4, 8],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ],
            "forbidden store of call-clobbered dead register to memory"
        ],
        [
            "a64-neg-r191b-cd-rt-launder",
            True,
            xav_a64_dump(
                "xfn_r191b_04",
                [
                    [sym("lbl"), "xfn_r191b_04"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("mov-rr"), 3, 29],
                    [sym("movz"), 0, 7, 0],
                    [sym("bl"), "rt_b_car"],
                    [sym("mov-rr"), 0, 3],
                    [sym("movz"), 1, 7, 0],
                    [sym("bl"), "rt_b_cons"],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191b-cd-bound-x1",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r191b_05",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191b_05"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("mov-rr"), 1, 29],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_r191b_w"],
                            [sym("mov-rr"), 0, 1],
                            [sym("movz"), 1, 7, 0],
                            [sym("bl"), "rt_b_cons"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191b-cd-bound-x15",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r191b_06",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191b_06"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("mov-rr"), 15, 29],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_r191b_w"],
                            [sym("mov-rr"), 0, 15],
                            [sym("movz"), 1, 7, 0],
                            [sym("bl"), "rt_b_cons"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191b-cd-store-base-tc",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r191b_07",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191b_07"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 1, 28],
                            [sym("bl"), "xfn_r191b_w"],
                            [sym("movz"), 2, 0, 0],
                            [sym("str-x"), 2, 1, 504],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ],
            "forbidden store through call-clobbered dead register x1"
        ],
        [
            "a64-neg-r191b-cd-store-base-fp",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r191b_08",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191b_08"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 1, 29],
                            [sym("bl"), "xfn_r191b_w"],
                            [sym("movz"), 2, 0, 0],
                            [sym("str-x"), 2, 1, 8],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ],
            "forbidden store through call-clobbered dead register x1"
        ],
        [
            "a64-neg-r191b-cd-load-base",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r191b_09",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191b_09"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 1, 29],
                            [sym("bl"), "xfn_r191b_w"],
                            [sym("ldr-x"), 0, 1, 8],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ],
            "memory load through call-clobbered dead register x1"
        ],
        [
            "a64-neg-r191b-cd-blr-x10",
            True,
            xav_a64_dump(
                "xfn_r191b_10",
                [
                    [sym("lbl"), "xfn_r191b_10"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("and-bm"), 17, 0, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("mov-rr"), 9, 0],
                    [sym("ldur-x"), 16, 0, 4],
                    [sym("mov-rr"), 10, 29],
                    [sym("blr"), 16],
                    [sym("mov-rr"), 0, 10],
                    [sym("movz"), 1, 7, 0],
                    [sym("bl"), "rt_b_cons"],
                    [sym("lbl"), ".Lx"],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191b-clo-tail-br-x1",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r191b_11a",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191b_11a"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("mov-rr"), 1, 29],
                            [sym("bl"), "xfn_r191b_11b"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_r191b_11b",
                        0,
                        0,
                        None,
                        [
                            [sym("lbl"), "xfn_r191b_11b"],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 0, 4],
                            [sym("br"), 16],
                            [sym("lbl"), ".Lx"],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "frame/stack/TC pointer passed in x1 to xfn_r191b_11b"
        ],
        [
            "a64-neg-r191b-cd-stale-mv-revive",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r191b_12a",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191b_12a"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_r191b_12m"],
                            [sym("mov-rr"), 3, 29],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_r191b_w"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 3, 4, "eq"],
                            [sym("csel"), 3, 3, 16, "gt"],
                            [sym("mov-rr"), 0, 3],
                            [sym("movz"), 1, 7, 0],
                            [sym("bl"), "rt_b_cons"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_r191b_12m",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_r191b_12m"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 8, 0],
                            [sym("movz"), 1, 16, 0],
                            [sym("movz"), 2, 24, 0],
                            [sym("movz"), 3, 32, 0],
                            [sym("movz"), 16, 4, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    cbw
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ]
    ]

# Negative AArch64 fixtures (R191c part A): stale-marker MV revival, non-x28 TC-copy count publication, unverified MV
# pub/dead-lane pub, `raw-mv` param/lane/tailcall bypasses, inline catch-unwind TC-copy count, `blr` DLV bypass, and
# catch-handler sticky bit-31 reload leaks.
# local
def xav_a64_neg_r191c_cases_a() -> list[Any]:
    nop = ["xfn_r191c_nop", 0, 0, None, [[sym("lbl"), "xfn_r191c_nop"], [sym("movz"), 0, 7, 0], [sym("ret")]]]
    mk_hdl = (lambda nm, hbody: [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        None,
        None,
        [
            [
                nm,
                0,
                32,
                True,
                append(
                    [
                        [sym("lbl"), "xfn_c"],
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("sub-i"), 31, 31, 144],
                        [sym("stp-off"), 20, 19, 29, -3],
                        [sym("stp-off"), 22, 21, 29, -5],
                        [sym("stp-off"), 24, 23, 29, -7],
                        [sym("stur-x"), 25, 29, -72],
                        [sym("stp-d-off"), 9, 8, 29, -11],
                        [sym("stp-d-off"), 11, 10, 29, -13],
                        [sym("stp-d-off"), 13, 12, 29, -15],
                        [sym("stp-d-off"), 15, 14, 29, -17],
                        [sym("mov-rr"), 3, 29],
                        [sym("movz"), 0, 7, 0],
                        [sym("bl"), "xfn_r191c_nop"],
                        [sym("movz"), 2, 0, 0],
                        [sym("stp-pre"), 2, 3, 31, -2],
                        [sym("ldr-x"), 1, 28, 208],
                        [sym("cbz"), 1, ".Li"],
                        [sym("add-i"), 2, 1, 32],
                        [sym("add-i12"), 0, 28, 15],
                        [sym("add-i"), 0, 0, 1952],
                        [sym("cmp-r"), 2, 0],
                        [sym("bcond"), "cs", ".Lf"],
                        [sym("b"), ".Lg"],
                        [sym("lbl"), ".Li"],
                        [sym("add-i12"), 2, 28, 2],
                        [sym("add-i"), 2, 2, 512],
                        [sym("lbl"), ".Lg"],
                        [sym("stp-off"), 1, 29, 2, 0],
                        [sym("mov-rr"), 0, 31],
                        [sym("str-x"), 0, 2, 16],
                        [sym("adr-lbl"), 0, ".Lh"],
                        [sym("str-x"), 0, 2, 24],
                        [sym("str-x"), 2, 28, 208],
                        [sym("movz"), 0, 7, 0],
                        [sym("bl"), "rt_b_car"],
                        [sym("ldr-x"), 16, 28, 208],
                        [sym("ldr-x"), 16, 16, 0],
                        [sym("str-x"), 16, 28, 208],
                        [sym("b"), ".Lj"],
                        [sym("lbl"), ".Lh"]
                    ],
                    append(
                        hbody,
                        [
                            [sym("ldp-off"), 20, 19, 29, -3],
                            [sym("ldp-off"), 22, 21, 29, -5],
                            [sym("ldp-off"), 24, 23, 29, -7],
                            [sym("ldur-x"), 25, 29, -72],
                            [sym("ldp-d-off"), 9, 8, 29, -11],
                            [sym("ldp-d-off"), 11, 10, 29, -13],
                            [sym("ldp-d-off"), 13, 12, 29, -15],
                            [sym("ldp-d-off"), 15, 14, 29, -17],
                            [sym("lbl"), ".Lj"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Lf"],
                            [sym("bl"), "rt_err_catch_depth"],
                            [sym("brk"), 0]
                        ]
                    )
                )
            ],
            nop
        ]
    ])
    mk_rmv = (lambda p_tys, callee_ins, caller_ins: [
        sym("xa-air-a64-mir-dump"),
        "a64-o2",
        None,
        [
            sym("air-module"),
            sym("module"),
            [sym("attrs"), sym("target-independent")],
            [
                sym("func"),
                sym("rmv_fn"),
                p_tys,
                sym("->"),
                [sym("val"), sym("val")],
                [sym("attrs"), sym("raw-mv"), sym("closed-world")],
                [
                    sym("block"),
                    sym("entry"),
                    p_tys,
                    [sym("="), [sym("v0"), sym("val")], [sym("h.const"), [sym("i"), 1]]],
                    [sym("="), [sym("v1"), sym("val")], [sym("h.const"), [sym("i"), 2]]],
                    [sym("ret"), sym("v0"), sym("v1")]
                ]
            ],
            [
                sym("func"),
                sym("main"),
                None,
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("loop-opt")],
                [
                    sym("block"),
                    sym("entry"),
                    None,
                    [sym("="), [sym("v0"), sym("val")], [sym("h.const"), [sym("i"), 0]]],
                    [sym("ret"), sym("v0")]
                ]
            ]
        ],
        [
            [
                "xfn_rmv_c",
                0,
                16,
                None,
                cons([sym("lbl"), "xfn_rmv_c"], callee_ins),
                None,
                [
                    sym("ev"),
                    1,
                    [sym("air-fn"), "rmv_fn"],
                    [
                        sym("tier2-v1"),
                        [
                            sym("sig"),
                            cons(
                                sym("params"),
                                ([sym("val")] if al_num_eq(xav_list_len(p_tys), 1) else [sym("val"), sym("val")])
                            ),
                            [sym("rets"), sym("val"), sym("val")],
                            [sym("raw-mv")]
                        ],
                        (
                            [sym("layout"), [0, sym("val"), sym("gpr"), 0]]
                            if al_num_eq(xav_list_len(p_tys), 1)
                            else [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]]
                        ),
                        0,
                        0,
                        [sym("entry-copy"), 0, 0],
                        [sym("calls")]
                    ]
                ]
            ],
            [
                "xfn_rmv_m",
                0,
                16,
                None,
                cons([sym("lbl"), "xfn_rmv_m"], caller_ins),
                None,
                [
                    sym("ev"),
                    1,
                    [sym("air-fn"), "main"],
                    [
                        sym("tier2-v1"),
                        [sym("sig"), [sym("params")], [sym("rets"), sym("val")], sym("legacy")],
                        [sym("layout")],
                        0,
                        0,
                        [sym("entry-copy"), 0, 0],
                        [sym("calls")]
                    ]
                ]
            ]
        ]
    ])
    return [
        [
            "a64-neg-r191c-stale-marker-same-depth",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_c01m",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c01m"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_c01f1"],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_c01f2"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_c01f1",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c01f1"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_c01g"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_c01g",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c01g"],
                            [sym("movz"), 16, 8, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("str-x"), 29, 28, 224],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_c01f2",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c01f2"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("mov-rr"), 3, 29],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_r191c_nop"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 3, 4, "eq"],
                            [sym("csel"), 3, 3, 16, "gt"],
                            [sym("mov-rr"), 0, 3],
                            [sym("movz"), 1, 7, 0],
                            [sym("bl"), "rt_b_cons"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    nop
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-root-entry-mv-revive",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_c02",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c02"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("mov-rr"), 3, 29],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_r191c_nop"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 3, 4, "eq"],
                            [sym("csel"), 3, 3, 16, "gt"],
                            [sym("mov-rr"), 0, 3],
                            [sym("movz"), 1, 7, 0],
                            [sym("bl"), "rt_b_cons"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    nop
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-callee-count-tc-copy",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_c03",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c03"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("mov-rr"), 3, 29],
                            [sym("movz"), 0, 7, 0],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_c03p"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 3, 4, "eq"],
                            [sym("csel"), 3, 3, 16, "gt"],
                            [sym("mov-rr"), 0, 3],
                            [sym("movz"), 1, 7, 0],
                            [sym("bl"), "rt_b_cons"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_c03p",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c03p"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 8, 0],
                            [sym("mov-rr"), 5, 28],
                            [sym("movz"), 16, 8, 0],
                            [sym("str-x"), 16, 5, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden MV count/marker store through non-x28 TC copy [x28 + 216]"
        ],
        [
            "a64-neg-r191c-unverified-mv-pub-ret",
            True,
            xav_a64_dump(
                "xfn_c04",
                [
                    [sym("lbl"), "xfn_c04"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movz"), 0, 7, 0],
                    [sym("ldr-x"), 16, 29, 0],
                    [sym("str-x"), 16, 28, 224],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "ret returns after unverified multi-value marker [x28 + 224] publication"
        ],
        [
            "a64-neg-r191c-mv-pub-dead-lane",
            True,
            xav_a64_dump(
                "xfn_c05",
                [
                    [sym("lbl"), "xfn_c05"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("bl"), "rt_b_car"],
                    [sym("movz"), 16, 4, 0],
                    [sym("str-x"), 16, 28, 216],
                    [sym("ldr-x"), 16, 29, 0],
                    [sym("str-x"), 16, 28, 224],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "ret returns a call-clobbered dead register in x1"
        ],
        [
            "a64-neg-r191c-rmv-x29-param-exploit",
            True,
            mk_rmv([[sym("a"), sym("val"), [sym("fix")]], [sym("b"), sym("val"), [sym("fix")]]], [[sym("movz"), 0, 8, 0], [sym("ret")]], [
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("movz"), 0, 8, 0],
                [sym("mov-rr"), 1, 29],
                [sym("bl"), "xfn_rmv_c"],
                [sym("mov-rr"), 0, 1],
                [sym("movz"), 1, 7, 0],
                [sym("bl"), "rt_b_cons"],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "frame/stack/TC pointer passed in x1 to xfn_rmv_c"
        ],
        [
            "a64-neg-r191c-rmv-cd-dead-param",
            True,
            mk_rmv([[sym("a"), sym("val"), [sym("fix")]], [sym("b"), sym("val"), [sym("fix")]]], [[sym("movz"), 0, 8, 0], [sym("ret")]], [
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("movz"), 0, 8, 0],
                [sym("bl"), "rt_b_car"],
                [sym("bl"), "xfn_rmv_c"],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "call-clobbered dead register passed in x1 to xfn_rmv_c"
        ],
        [
            "a64-neg-r191c-rmv-pointer-lane1",
            True,
            mk_rmv([[sym("a"), sym("val"), [sym("fix")]]], [[sym("movz"), 0, 8, 0], [sym("mov-rr"), 1, 29], [sym("ret")]], [
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("movz"), 0, 8, 0],
                [sym("bl"), "xfn_rmv_c"],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "ret returns a frame/stack/TC pointer in x1"
        ],
        [
            "a64-neg-r191c-rmv-tailcall-legacy",
            True,
            mk_rmv([[sym("a"), sym("val"), [sym("fix")]]], [[sym("b"), "xfn_rmv_m"]], [[sym("movz"), 0, 8, 0], [sym("ret")]]),
            "raw-mv function tail-transfers to target xfn_rmv_m that does not return all required GPR lanes"
        ],
        [
            "a64-neg-r191c-catch-tail-tc-copy-cnt8",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_c06",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c06"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("mov-rr"), 3, 29],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_r191c_nop"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("movz"), 0, 8, 0],
                            [sym("ldr-x"), 9, 28, 208],
                            [sym("cbz"), 9, "rt_unwind_return"],
                            [sym("movz"), 16, 1, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("mov-rr"), 12, 28],
                            [sym("movz"), 13, 8, 0],
                            [sym("str-x"), 13, 12, 216],
                            [sym("ldr-x"), 16, 9, 8],
                            [sym("str-x"), 16, 28, 224],
                            [sym("ldr-x"), 16, 9, 0],
                            [sym("str-x"), 16, 28, 208],
                            [sym("ldp-off"), 29, 16, 9, 1],
                            [sym("mov-rr"), 31, 16],
                            [sym("ldr-x"), 16, 9, 24],
                            [sym("br"), 16]
                        ]
                    ],
                    nop
                ]
            ],
            "forbidden MV count/marker store through non-x28 TC copy [x28 + 216]"
        ],
        [
            "a64-neg-r191c-catch-tail-tcplus8-cnt8",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_c07",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c07"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("mov-rr"), 3, 29],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_r191c_nop"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("movz"), 0, 8, 0],
                            [sym("ldr-x"), 9, 28, 208],
                            [sym("cbz"), 9, "rt_unwind_return"],
                            [sym("movz"), 16, 1, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("add-i"), 12, 28, 8],
                            [sym("movz"), 13, 8, 0],
                            [sym("str-x"), 13, 12, 208],
                            [sym("ldr-x"), 16, 9, 8],
                            [sym("str-x"), 16, 28, 224],
                            [sym("ldr-x"), 16, 9, 0],
                            [sym("str-x"), 16, 28, 208],
                            [sym("ldp-off"), 29, 16, 9, 1],
                            [sym("mov-rr"), 31, 16],
                            [sym("ldr-x"), 16, 9, 24],
                            [sym("br"), 16]
                        ]
                    ],
                    nop
                ]
            ],
            "forbidden MV count/marker store through non-x28 TC copy [x28 + 216]"
        ],
        [
            "a64-neg-r191c-blr-dlv-x1-arity2",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_c08",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c08"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("stp-off"), 20, 19, 31, 0],
                            [sym("mov-rr"), 19, 0],
                            [sym("mov-rr"), 1, 29],
                            [sym("movz"), 0, 7, 0],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_r191c_nop"],
                            [sym("and-bm"), 17, 19, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("ldur-x"), 17, 19, 12],
                            [sym("cmp-i"), 17, 2],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("mov-rr"), 9, 19],
                            [sym("ldur-x"), 16, 9, 4],
                            [sym("movz"), 0, 7, 0],
                            [sym("blr"), 16],
                            [sym("lbl"), ".Lx"],
                            [sym("ldr-x"), 16, 28, 224],
                            [sym("ldp-off"), 20, 19, 31, 0],
                            [sym("add-i"), 31, 31, 16],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    nop
                ]
            ],
            "frame/stack/TC pointer passed in x1 to closure call blr"
        ],
        [
            "a64-neg-r191c-blr-dlv-dead-mv-load",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_c09",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c09"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("stp-off"), 20, 19, 31, 0],
                            [sym("mov-rr"), 19, 0],
                            [sym("mov-rr"), 1, 29],
                            [sym("movz"), 0, 7, 0],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_r191c_nop"],
                            [sym("and-bm"), 17, 19, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("ldur-x"), 17, 19, 12],
                            [sym("cmp-i"), 17, 2],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("mov-rr"), 9, 19],
                            [sym("ldur-x"), 16, 9, 4],
                            [sym("movz"), 0, 7, 0],
                            [sym("blr"), 16],
                            [sym("lbl"), ".Lx"],
                            [sym("ldp-off"), 20, 19, 31, 0],
                            [sym("add-i"), 31, 31, 16],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Ld"],
                            [sym("ldr-x"), 16, 28, 224],
                            [sym("ret")]
                        ]
                    ],
                    nop
                ]
            ],
            "frame/stack/TC pointer passed in x1 to closure call blr"
        ],
        [
            "a64-neg-r191c-handler-reload-bit8-ldr",
            True,
            mk_hdl("xfn_c", [[sym("ldr-x"), 4, 31, 8], [sym("mov-rr"), 0, 4], [sym("movz"), 1, 7, 0], [sym("bl"), "rt_b_cons"]]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-handler-reload-bit8-ldp",
            True,
            mk_hdl("xfn_c", [
                [sym("ldp-off"), 5, 4, 31, 0],
                [sym("mov-rr"), 0, 4],
                [sym("movz"), 1, 7, 0],
                [sym("bl"), "rt_b_cons"]
            ]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-handler-reload-bit8-fp",
            True,
            mk_hdl("xfn_c", [
                [sym("ldr-d"), 0, 31, 8],
                [sym("fmov-xd"), 4, 0],
                [sym("mov-rr"), 0, 4],
                [sym("movz"), 1, 7, 0],
                [sym("bl"), "rt_b_cons"]
            ]),
            "call-clobbered dead register escapes into an FP/SIMD register"
        ]
    ]

# Negative AArch64 fixtures (R191c part B): callee-planted pointers in x1..x15, non-argument entry registers x8..x18,
# `rt_tail_guard` argument forwarding (`x0..x7`), and `x30` (LR) leaks.
# local
def xav_a64_neg_r191c_cases_b() -> list[Any]:
    nop = ["xfn_r191c_n2", 0, 0, None, [[sym("lbl"), "xfn_r191c_n2"], [sym("movz"), 0, 7, 0], [sym("ret")]]]
    rd = [
        "xfn_r191c_rd",
        0,
        32,
        True,
        [
            [sym("lbl"), "xfn_r191c_rd"],
            [sym("stp-pre"), 29, 30, 31, -2],
            [sym("mov-rr"), 29, 31],
            [sym("movz"), 1, 7, 0],
            [sym("bl"), "rt_b_cons"],
            [sym("ldp-post"), 29, 30, 31, 2],
            [sym("ret")]
        ]
    ]
    mk_f1 = (lambda nm, reg, src_ins: [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        None,
        None,
        [
            [
                nm,
                0,
                32,
                True,
                [
                    [sym("lbl"), nm],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movz"), reg, 0, 0],
                    [sym("movz"), 0, 7, 0],
                    [sym("bl"), "xfn_c_lk"],
                    [sym("mov-rr"), 0, reg],
                    [sym("movz"), 1, 7, 0],
                    [sym("bl"), "rt_b_cons"],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ],
            ["xfn_c_lk", 0, 32, True, [[sym("lbl"), "xfn_c_lk"], src_ins, [sym("movz"), 0, 7, 0], [sym("ret")]]]
        ]
    ])
    mk_f2 = (lambda nm, reg: [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        None,
        None,
        [
            [
                nm,
                0,
                32,
                True,
                [
                    [sym("lbl"), nm],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("mov-rr"), reg, 29],
                    [sym("movz"), 0, 7, 0],
                    [sym("bl"), "xfn_c_r2"],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ],
            [
                "xfn_c_r2",
                0,
                32,
                True,
                [
                    [sym("lbl"), "xfn_c_r2"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("mov-rr"), 0, reg],
                    [sym("movz"), 1, 7, 0],
                    [sym("bl"), "rt_b_cons"],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ]
        ]
    ])
    return [
        [
            "a64-neg-r191c-callee-x29-in-x3",
            True,
            mk_f1("xfn_c10", 3, [sym("mov-rr"), 3, 29]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-callee-sp-in-x3",
            True,
            mk_f1("xfn_c11", 3, [sym("mov-rr"), 3, 31]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-callee-tc-in-x3",
            True,
            mk_f1("xfn_c12", 3, [sym("add-i"), 3, 28, 0]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-callee-x29-in-x8",
            True,
            mk_f1("xfn_c13", 8, [sym("mov-rr"), 8, 29]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-callee-x29-in-x15",
            True,
            mk_f1("xfn_c14", 15, [sym("mov-rr"), 15, 29]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-callee-x29-in-x1-ret",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_c15",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c15"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 1, 0, 0],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_c15l"],
                            [sym("mov-rr"), 0, 1],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_c15l",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_c15l"], [sym("mov-rr"), 1, 29], [sym("movz"), 0, 7, 0], [sym("ret")]]
                    ]
                ]
            ],
            "ret returns a call-clobbered dead register in x0"
        ],
        [
            "a64-neg-r191c-callee-x29-in-x3-store",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_c16",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c16"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("stp-off"), 20, 19, 31, 0],
                            [sym("mov-rr"), 19, 0],
                            [sym("movz"), 3, 0, 0],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_c16l"],
                            [sym("str-x"), 3, 19, 8],
                            [sym("ldp-off"), 20, 19, 31, 0],
                            [sym("add-i"), 31, 31, 16],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_c16l",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_c16l"], [sym("mov-rr"), 3, 29], [sym("movz"), 0, 7, 0], [sym("ret")]]
                    ]
                ]
            ],
            "forbidden store of call-clobbered dead register to memory"
        ],
        [
            "a64-neg-r191c-entry-x8-cons",
            True,
            mk_f2("xfn_c17", 8),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-entry-x10-cons",
            True,
            mk_f2("xfn_c18", 10),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-entry-x15-cons",
            True,
            mk_f2("xfn_c19", 15),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-root-entry-x18-cons",
            True,
            xav_a64_dump(
                "xfn_c20",
                [
                    [sym("lbl"), "xfn_c20"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("mov-rr"), 0, 18],
                    [sym("movz"), 1, 7, 0],
                    [sym("bl"), "rt_b_cons"],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-tailguard-x29",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_c21",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c21"],
                            [sym("adr-lbl"), 10, "xfn_r191c_rd"],
                            [sym("movz"), 11, 1, 0],
                            [sym("mov-rr"), 0, 29],
                            [sym("b"), "rt_tail_guard"]
                        ]
                    ],
                    rd
                ]
            ],
            "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
        ],
        [
            "a64-neg-r191c-tailguard-sp",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_c22",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c22"],
                            [sym("adr-lbl"), 10, "xfn_r191c_rd"],
                            [sym("movz"), 11, 1, 0],
                            [sym("mov-rr"), 0, 31],
                            [sym("b"), "rt_tail_guard"]
                        ]
                    ],
                    rd
                ]
            ],
            "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
        ],
        [
            "a64-neg-r191c-tailguard-tc",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_c23",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c23"],
                            [sym("adr-lbl"), 10, "xfn_r191c_rd"],
                            [sym("movz"), 11, 1, 0],
                            [sym("mov-rr"), 0, 28],
                            [sym("b"), "rt_tail_guard"]
                        ]
                    ],
                    rd
                ]
            ],
            "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
        ],
        [
            "a64-neg-r191c-tailguard-bl-x29",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_c24",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c24"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl"), 10, "xfn_r191c_rd"],
                            [sym("movz"), 11, 1, 0],
                            [sym("mov-rr"), 0, 29],
                            [sym("bl"), "rt_tail_guard"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    rd
                ]
            ],
            "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
        ],
        [
            "a64-neg-r191c-tailguard-cd-dead-x0",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_c25",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c25"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("mov-rr"), 3, 29],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_r191c_n2"],
                            [sym("adr-lbl"), 10, "xfn_r191c_rd"],
                            [sym("movz"), 11, 1, 0],
                            [sym("mov-rr"), 0, 3],
                            [sym("bl"), "rt_tail_guard"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    rd,
                    nop
                ]
            ],
            "call-clobbered dead register passed in x0 to xfn_r191c_rd"
        ],
        [
            "a64-neg-r191c-tailguard-clo-x1-x29",
            True,
            xav_a64_dump(
                "xfn_c26",
                [
                    [sym("lbl"), "xfn_c26"],
                    [sym("and-bm"), 17, 0, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("ldur-x"), 17, 0, 12],
                    [sym("cmp-i"), 17, 2],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("mov-rr"), 9, 0],
                    [sym("ldur-x"), 10, 9, 4],
                    [sym("movz"), 0, 7, 0],
                    [sym("mov-rr"), 1, 29],
                    [sym("movz"), 11, 2, 0],
                    [sym("b"), "rt_tail_guard"],
                    [sym("lbl"), ".Lx"],
                    [sym("ret")]
                ]
            ),
            "frame/stack/TC pointer passed in x1 to rt_tail_guard"
        ],
        [
            "a64-neg-r191c-tailguard-clo-x1-sp",
            True,
            xav_a64_dump(
                "xfn_c27",
                [
                    [sym("lbl"), "xfn_c27"],
                    [sym("and-bm"), 17, 0, 0, 2],
                    [sym("cmp-i"), 17, 4],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("ldur-x"), 17, 0, 12],
                    [sym("cmp-i"), 17, 2],
                    [sym("bcond"), "ne", ".Lx"],
                    [sym("mov-rr"), 9, 0],
                    [sym("ldur-x"), 10, 9, 4],
                    [sym("movz"), 0, 7, 0],
                    [sym("mov-rr"), 1, 31],
                    [sym("movz"), 11, 2, 0],
                    [sym("b"), "rt_tail_guard"],
                    [sym("lbl"), ".Lx"],
                    [sym("ret")]
                ]
            ),
            "frame/stack/TC pointer passed in x1 to rt_tail_guard"
        ],
        [
            "a64-neg-r191c-x30-leaf-ret",
            True,
            xav_a64_dump("xfn_c28", [[sym("lbl"), "xfn_c28"], [sym("mov-rr"), 0, 30], [sym("ret")]]),
            "ret returns a frame/stack/TC pointer in x0"
        ],
        [
            "a64-neg-r191c-x30-direct-cons",
            True,
            xav_a64_dump(
                "xfn_c29",
                [
                    [sym("lbl"), "xfn_c29"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("mov-rr"), 0, 30],
                    [sym("movz"), 1, 7, 0],
                    [sym("bl"), "rt_b_cons"],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "frame/stack/TC pointer passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-x30-across-call-cons",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_c30",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c30"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("mov-rr"), 3, 30],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_r191c_n2"],
                            [sym("mov-rr"), 0, 3],
                            [sym("movz"), 1, 7, 0],
                            [sym("bl"), "rt_b_cons"],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    nop
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-x30-after-bl-ret",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_c31",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_c31"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_r191c_n2"],
                            [sym("mov-rr"), 0, 30],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    nop
                ]
            ],
            "ret returns a frame/stack/TC pointer in x0"
        ]
    ]

# Negative x86-64 policy fixtures (R191 LOW-4): forged raw immediates to `rt_fatal_str`, `rt_b_format_sexp`, `rt_b_car`,
# `rt_err_expects`, `rt_err_arity_clo` and `rt_err_i64_val` (both `call` and tail `jmp`).
def xav_pol_neg_r191_low4_cases() -> list[Any]:
    return [
        [
            "v2-neg-r191-tail-fatal-str",
            True,
            xav_pol_dump(
                "xfn_r191_31",
                0,
                [
                    [0, "xfn_r191_31"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 4194306],
                    [1, 4, 5],
                    [19, 5],
                    [7, "rt_fatal_str"]
                ]
            ),
            "non-user-callable runtime routine: rt_fatal_str"
        ],
        [
            "v2-neg-r191-tail-format-sexp",
            True,
            xav_pol_dump(
                "xfn_r191_32",
                0,
                [
                    [0, "xfn_r191_32"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 4194306],
                    [1, 4, 5],
                    [19, 5],
                    [7, "rt_b_format_sexp"]
                ]
            ),
            "raw/unboxed value passed in rdi to rt_b_format_sexp"
        ],
        [
            "v2-neg-r191-tail-car-raw",
            True,
            xav_pol_dump(
                "xfn_r191_33",
                0,
                [
                    [0, "xfn_r191_33"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 4194306],
                    [1, 4, 5],
                    [19, 5],
                    [7, "rt_b_car"]
                ]
            ),
            "raw/unboxed value passed in rdi to rt_b_car"
        ],
        [
            "v2-neg-r191-call-car-raw",
            True,
            xav_pol_dump(
                "xfn_r191_34",
                0,
                [
                    [0, "xfn_r191_34"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 4194306],
                    [9, "rt_b_car"],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "raw/unboxed value passed in rdi to rt_b_car"
        ],
        [
            "v2-neg-r191-err-expects-forged",
            True,
            xav_pol_dump(
                "xfn_r191_35",
                0,
                [
                    [0, "xfn_r191_35"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 4194306],
                    [4, 6, 4194306],
                    [9, "rt_err_expects"]
                ]
            ),
            "non-user-callable runtime routine: rt_err_expects"
        ],
        [
            "v2-neg-r191-err-arity-clo-rsp",
            True,
            xav_pol_dump(
                "xfn_r191_36",
                0,
                [[0, "xfn_r191_36"], [18, 5], [1, 5, 4], [20, 0], [1, 7, 4], [4, 6, 0], [9, "rt_err_arity_clo"]]
            ),
            "non-user-callable runtime routine: rt_err_arity_clo"
        ],
        [
            "v2-neg-r191-err-i64-val-raw",
            True,
            xav_pol_dump(
                "xfn_r191_37",
                0,
                [[0, "xfn_r191_37"], [18, 5], [1, 5, 4], [20, 0], [4, 7, 4194309], [9, "rt_err_i64_val"]]
            ),
            "raw/unboxed value passed in rdi to rt_err_i64_val"
        ]
    ]

# Negative AArch64 fixtures (R191d HIGH-1 & HIGH-2 & LOW-2/3): MV publication obligation stickiness across calls,
# count re-stores, tail transfers, fps-without-fr relay, post-forward lane overwrites, unaligned `ldp-off` reloads of
# own-stack `cd`-dead spills, FP stores to `[x28 + 224]`, and Tier A cross-unit dead-lane calls.
def xav_a64_neg_r191d_cases_a() -> list[Any]:
    pub = [
        "xfn_d_pub",
        0,
        32,
        True,
        [
            [sym("lbl"), "xfn_d_pub"],
            [sym("movz"), 0, 7, 0],
            [sym("movz"), 1, 7, 0],
            [sym("movz"), 2, 7, 0],
            [sym("movz"), 3, 7, 0],
            [sym("movz"), 4, 7, 0],
            [sym("movz"), 5, 7, 0],
            [sym("movz"), 6, 7, 0],
            [sym("movz"), 7, 7, 0],
            [sym("movz"), 16, 8, 0],
            [sym("str-x"), 16, 28, 216],
            [sym("str-x"), 29, 28, 224],
            [sym("ret")]
        ]
    ]
    pl = [
        "xfn_d_pl",
        0,
        32,
        True,
        [
            [sym("lbl"), "xfn_d_pl"],
            [sym("mov-rr"), 1, 29],
            [sym("mov-rr"), 3, 29],
            [sym("movz"), 0, 7, 0],
            [sym("ret")]
        ]
    ]
    return [
        [
            "a64-neg-r191d-mv-fps-nofr-relay",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_d01",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_d01"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("bl"), "xfn_d_pub"],
                            [sym("mov-rr"), 1, 29],
                            [sym("movz"), 0, 7, 0],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    pub
                ]
            ],
            "call before frame pointer x29 is set up"
        ],
        [
            "a64-neg-r191d-mv-count-restore",
            True,
            xav_a64_dump(
                "xfn_d02",
                [
                    [sym("lbl"), "xfn_d02"],
                    [sym("movz"), 16, 1, 0],
                    [sym("str-x"), 16, 28, 216],
                    [sym("str-x"), 29, 28, 224],
                    [sym("movz"), 16, 8, 0],
                    [sym("str-x"), 16, 28, 216],
                    [sym("mov-rr"), 1, 31],
                    [sym("movz"), 0, 7, 0],
                    [sym("ret")]
                ]
            ),
            "ret returns a frame/stack/TC pointer in x1"
        ],
        [
            "a64-neg-r191d-mv-pub-then-bl",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_d03",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_d03"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 16, 8, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 9, 29, 0],
                            [sym("str-x"), 9, 28, 224],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_d_pl"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    pl
                ]
            ],
            "ret returns a call-clobbered dead register in x1"
        ],
        [
            "a64-neg-r191d-mv-badpub-then-bl",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_d04",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_d04"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("mov-rr"), 6, 29],
                            [sym("ldr-x"), 5, 6, 0],
                            [sym("movz"), 16, 8, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("str-x"), 5, 28, 224],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_d_pl"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    pl
                ]
            ],
            "ret returns after unverified multi-value marker [x28 + 224] publication"
        ],
        [
            "a64-neg-r191d-mv-pub-then-tail",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_d05",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_d05"],
                            [sym("movz"), 16, 8, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("str-x"), 29, 28, 224],
                            [sym("b"), "xfn_d_pl"]
                        ]
                    ],
                    pl
                ]
            ],
            "tail branch to xfn_d_pl after unchecked multi-value marker [x28 + 224] publication"
        ],
        [
            "a64-neg-r191d-mv-fwd-then-overwrite",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_d06",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_d06"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_d_pub"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("bcond"), "ne", ".Lnf"],
                            [sym("ldr-x"), 9, 29, 0],
                            [sym("str-x"), 9, 28, 224],
                            [sym("mov-rr"), 1, 29],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Lnf"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    pub
                ]
            ],
            "ret returns a frame/stack/TC pointer in x1"
        ],
        [
            "a64-neg-r191d-unaligned-ldp-cd",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_d07",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_d07"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("movz"), 7, 7, 0],
                            [sym("stur-x"), 7, 29, -24],
                            [sym("stur-x"), 7, 29, -8],
                            [sym("stur-x"), 7, 29, -32],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_d_pl"],
                            [sym("stur-x"), 3, 29, -16],
                            [sym("sub-i"), 5, 29, 20],
                            [sym("ldp-off"), 1, 2, 5, 0],
                            [sym("mov-rr"), 0, 1],
                            [sym("movz"), 1, 7, 0],
                            [sym("bl"), "rt_b_cons"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    pl
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191d-strd-mv-marker",
            True,
            xav_a64_dump(
                "xfn_d08",
                [
                    [sym("lbl"), "xfn_d08"],
                    [sym("movz"), 5, 7, 0],
                    [sym("fmov-dx"), 0, 5],
                    [sym("str-d"), 0, 28, 224],
                    [sym("movz"), 0, 7, 0],
                    [sym("ret")]
                ]
            ),
            "forbidden non-qword-GPR store to MV count/marker [x28 + 224]"
        ],
        [
            "a64-neg-r191d-tier-a-cross-unit-dlv",
            None,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_d09",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_d09"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_d_pub"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn:ext_other"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    pub
                ]
            ],
            "call-clobbered dead register passed in x1 to xfn:ext_other"
        ]
    ]

# Negative AArch64 fixtures (R191d MED-2 & LOW-1 mutant killers): cross-call static-label taint (`xstr`, code label,
# FP `d1` round trip, identity-function laundering) plus pins killing Mg (`x30` in `all-ptr-mask`), Ml (own-stack
# `cd` spill marking), and Mq (publisher call clearing `mv-clean`).
def xav_a64_neg_r191d_cases_b() -> list[Any]:
    pub = [
        "xfn_d_pub2",
        0,
        32,
        True,
        [
            [sym("lbl"), "xfn_d_pub2"],
            [sym("movz"), 0, 7, 0],
            [sym("movz"), 1, 7, 0],
            [sym("movz"), 2, 7, 0],
            [sym("movz"), 3, 7, 0],
            [sym("movz"), 4, 7, 0],
            [sym("movz"), 5, 7, 0],
            [sym("movz"), 6, 7, 0],
            [sym("movz"), 7, 7, 0],
            [sym("movz"), 16, 8, 0],
            [sym("str-x"), 16, 28, 216],
            [sym("str-x"), 29, 28, 224],
            [sym("ret")]
        ]
    ]
    pl = [
        "xfn_d_pl2",
        0,
        32,
        True,
        [[sym("lbl"), "xfn_d_pl2"], [sym("mov-rr"), 1, 29], [sym("movz"), 0, 7, 0], [sym("ret")]]
    ]
    return [
        [
            "a64-neg-r191d-sa-callee-literal-store",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_d10",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_d10"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_d10a"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_d10a",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_d10a"], [sym("adr-lbl-add"), 0, "xstr_7", 2], [sym("ret")]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191d-sa-callee-code-store",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_d11",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_d11"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_d11a"],
                            [sym("movz"), 5, 7, 0],
                            [sym("str-x"), 5, 0, 0],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_d11a", 0, 32, True, [[sym("lbl"), "xfn_d11a"], [sym("adr-lbl"), 0, "xfn_d11"], [sym("ret")]]]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191d-sa-callee-fp-d1-store",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_d12",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_d12"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_d12a"],
                            [sym("fmov-xd"), 4, 1],
                            [sym("movz"), 5, 7, 0],
                            [sym("str-x"), 5, 4, 0],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_d12a",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_d12a"],
                            [sym("adr-lbl"), 2, "xfn_d12"],
                            [sym("fmov-dx"), 1, 2],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x4"
        ],
        [
            "a64-neg-r191d-sa-id-launder-store",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_d13",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_d13"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("bl"), "xfn_d13_id"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_d13_id", 0, 32, True, [[sym("lbl"), "xfn_d13_id"], [sym("ret")]]]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191d-x30-fmov-mg",
            True,
            xav_a64_dump(
                "xfn_d14",
                [[sym("lbl"), "xfn_d14"], [sym("fmov-dx"), 0, 30], [sym("fmov-xd"), 0, 0], [sym("ret")]]
            ),
            "forbidden move of TC/frame/stack pointer into FP/SIMD register"
        ],
        [
            "a64-neg-r191d-cd-own-spill-reload-ml",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_d15",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_d15"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_d_pl2"],
                            [sym("stur-x"), 3, 29, -16],
                            [sym("ldur-x"), 0, 29, -16],
                            [sym("movz"), 1, 7, 0],
                            [sym("bl"), "rt_b_cons"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    pl
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191d-pub-clears-mvclean-mq",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_d16",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_d16"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_d_pub2"],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_d_pl2"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("mov-rr"), 0, 1],
                            [sym("movz"), 1, 7, 0],
                            [sym("bl"), "rt_b_cons"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    pub,
                    pl
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ]
    ]

# Positive AArch64 fixtures (R191d): clean verified MV forward (writing clean x0 only) and clean static-literal read
# across a call return.
def xav_a64_r191d_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-r191d-mv-fwd-clean",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_dp01",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_dp01"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_dp01g"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("bcond"), "ne", ".Lnf"],
                            [sym("ldr-x"), 9, 29, 0],
                            [sym("str-x"), 9, 28, 224],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Lnf"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_dp01g",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_dp01g"],
                            [sym("movz"), 0, 7, 0],
                            [sym("movz"), 1, 7, 0],
                            [sym("movz"), 2, 7, 0],
                            [sym("movz"), 3, 7, 0],
                            [sym("movz"), 4, 7, 0],
                            [sym("movz"), 5, 7, 0],
                            [sym("movz"), 6, 7, 0],
                            [sym("movz"), 7, 7, 0],
                            [sym("movz"), 16, 8, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("str-x"), 29, 28, 224],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r191d-sa-callee-literal-read",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_dp02",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_dp02"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_dp02a"],
                            [sym("ldur-x"), 0, 0, -2],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_dp02a",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_dp02a"], [sym("adr-lbl-add"), 0, "xstr_7", 2], [sym("ret")]]
                    ]
                ]
            ]
        ]
    ]

# Negative AArch64 fixtures (R191e LOW-2 mutant killers & MED-1): MV forward tail/count/join/blr pins (killing N03,
# N04, N06, N23), `ubnd` range-check split-rebuild pins (MED-1 / N18), `gp` deref (N20), and `csa` spill reload (N22).
def xav_a64_neg_r191e_cases_a() -> list[Any]:
    pub = [
        "xfn_e_pub",
        0,
        32,
        True,
        [
            [sym("lbl"), "xfn_e_pub"],
            [sym("movz"), 0, 7, 0],
            [sym("movz"), 1, 7, 0],
            [sym("movz"), 2, 7, 0],
            [sym("movz"), 3, 7, 0],
            [sym("movz"), 4, 7, 0],
            [sym("movz"), 5, 7, 0],
            [sym("movz"), 6, 7, 0],
            [sym("movz"), 7, 7, 0],
            [sym("movz"), 16, 8, 0],
            [sym("str-x"), 16, 28, 216],
            [sym("str-x"), 29, 28, 224],
            [sym("ret")]
        ]
    ]
    return [
        [
            "a64-neg-r191e-mv-fwd-tail-n03",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_e01",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e01"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_e_pub"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("bcond"), "ne", ".Lnf"],
                            [sym("ldr-x"), 9, 29, 0],
                            [sym("str-x"), 9, 28, 224],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("b"), "xfn_e01t"],
                            [sym("lbl"), ".Lnf"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    pub,
                    [
                        "xfn_e01t",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_e01t"], [sym("mov-rr"), 1, 29], [sym("movz"), 0, 7, 0], [sym("ret")]]
                    ]
                ]
            ],
            "tail branch to xfn_e01t after unchecked multi-value marker [x28 + 224] publication"
        ],
        [
            "a64-neg-r191e-mv-fwd-cnt-restore-n04",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_e02",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e02"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_e_pub"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("bcond"), "ne", ".Lnf"],
                            [sym("ldr-x"), 9, 29, 0],
                            [sym("str-x"), 9, 28, 224],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("add-i"), 1, 31, 0],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Lnf"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    pub
                ]
            ],
            "ret returns a frame/stack/TC pointer in x1"
        ],
        [
            "a64-neg-r191e-mv-pub-then-blr-n06",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_e03",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e03"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("ldr-x"), 9, 29, 0],
                            [sym("movz"), 16, 8, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("str-x"), 9, 28, 224],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("ldur-x"), 17, 0, 12],
                            [sym("cmp-i"), 17, 1],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 0, 4],
                            [sym("blr"), 16],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Lx"],
                            [sym("bl"), "rt_err_not_num"],
                            [sym("brk"), 0]
                        ]
                    ]
                ]
            ],
            "ret returns a call-clobbered dead register in x1"
        ],
        [
            "a64-neg-r191e-mv-fwd-onearm-join-n23",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_e04",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e04"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_e_pub"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("bcond"), "ne", ".Lj"],
                            [sym("ldr-x"), 9, 29, 0],
                            [sym("str-x"), 9, 28, 224],
                            [sym("lbl"), ".Lj"],
                            [sym("mov-rr"), 1, 29],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    pub
                ]
            ],
            "ret returns a frame/stack/TC pointer in x1"
        ],
        [
            "a64-neg-r191e-ubnd-split-rebuild-n18",
            True,
            xav_a64_dump(
                "xfn_e05",
                [
                    [sym("lbl"), "xfn_e05"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("adr-lbl-add"), 0, "xstr_7", 2],
                    [sym("ubfm"), 1, 0, 0, 11],
                    [sym("ubfm"), 2, 0, 12, 23],
                    [sym("ubfm"), 3, 0, 24, 35],
                    [sym("cmp-i"), 1, 4095],
                    [sym("bcond"), "hi", ".Lo"],
                    [sym("cmp-i"), 2, 4095],
                    [sym("bcond"), "hi", ".Lo"],
                    [sym("cmp-i"), 3, 4095],
                    [sym("bcond"), "hi", ".Lo"],
                    [sym("orr-r-lsl"), 4, 1, 2, 12],
                    [sym("orr-r-lsl"), 4, 4, 3, 24],
                    [sym("movz"), 5, 7, 0],
                    [sym("stur-x"), 5, 4, -2],
                    [sym("lbl"), ".Lo"],
                    [sym("movz"), 0, 7, 0],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x4"
        ],
        [
            "a64-neg-r191e-ubnd-split-csa-n18b",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_e06",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e06"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_e06a"],
                            [sym("ubfm"), 1, 0, 0, 11],
                            [sym("ubfm"), 2, 0, 12, 23],
                            [sym("ubfm"), 3, 0, 24, 35],
                            [sym("cmp-i"), 1, 4095],
                            [sym("bcond"), "hi", ".Lo"],
                            [sym("cmp-i"), 2, 4095],
                            [sym("bcond"), "hi", ".Lo"],
                            [sym("cmp-i"), 3, 4095],
                            [sym("bcond"), "hi", ".Lo"],
                            [sym("orr-r-lsl"), 4, 1, 2, 12],
                            [sym("orr-r-lsl"), 4, 4, 3, 24],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 4, -2],
                            [sym("lbl"), ".Lo"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_e06a",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_e06a"], [sym("adr-lbl-add"), 0, "xstr_7", 2], [sym("ret")]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x4"
        ],
        [
            "a64-neg-r191e-gp-code-deref-n20",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_e07",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e07"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_e07a"],
                            [sym("ldr-x"), 1, 0, 0],
                            [sym("movz"), 5, 7, 0],
                            [sym("str-x"), 5, 1, 0],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_e07a", 0, 32, True, [[sym("lbl"), "xfn_e07a"], [sym("adr-lbl"), 0, "xfn_e07"], [sym("ret")]]]
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191e-csa-spill-reload-n22",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_e08",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e08"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_e08a"],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("stur-x"), 0, 29, -16],
                            [sym("ldur-x"), 1, 29, -16],
                            [sym("add-i"), 31, 31, 16],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 1, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_e08a",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_e08a"], [sym("adr-lbl-add"), 0, "xstr_7", 2], [sym("ret")]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x1"
        ]
    ]

# Negative AArch64 fixtures (R191e MED-2): multi-level and tail-branch identity chains, deref and `rt_call_clo`
# eligibility of callee-returned static addresses, TC extra-arg identity and roundtrip, `rt_b_car`/`rt_b_cdr`, and
# downward parameter store.
def xav_a64_neg_r191e_cases_b() -> list[Any]:
    sa_a = [
        "xfn_e_sa",
        0,
        32,
        True,
        [[sym("lbl"), "xfn_e_sa"], [sym("adr-lbl-add"), 0, "xstr_7", 2], [sym("ret")]]
    ]
    id_g = ["xfn_e_idg", 0, 32, True, [[sym("lbl"), "xfn_e_idg"], [sym("ret")]]]
    return [
        [
            "a64-neg-r191e-sa-nested-id-2",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_e09",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e09"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("bl"), "xfn_e09f"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_e09f",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e09f"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_e_idg"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    id_g
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191e-sa-nested-id-3",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_e10",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e10"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("bl"), "xfn_e10f"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_e10f",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e10f"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_e10f2"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_e10f2",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e10f2"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_e_idg"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    id_g
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191e-sa-tail-id",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_e11",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e11"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("bl"), "xfn_e11f"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_e11f", 0, 32, True, [[sym("lbl"), "xfn_e11f"], [sym("b"), "xfn_e_idg"]]],
                    id_g
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191e-sa-csa-deref-store",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_e12",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e12"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_e_sa"],
                            [sym("ldur-x"), 1, 0, 6],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 1, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    sa_a
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191e-sa-csa-load-clo",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_e13",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e13"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_e_sa"],
                            [sym("ldur-x"), 0, 0, 6],
                            [sym("movz"), 1, 0, 0],
                            [sym("movz"), 2, 0, 0],
                            [sym("bl"), "rt_call_clo"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    sa_a
                ]
            ],
            "closure dispatcher rt_call_clo called with an unverified closure value in x0"
        ],
        [
            "a64-neg-r191e-sa-tc-extra-id",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_e14",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e14"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("str-x"), 0, 28, 512],
                            [sym("bl"), "xfn_e14ld"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_e14ld", 0, 32, True, [[sym("lbl"), "xfn_e14ld"], [sym("ldr-x"), 0, 28, 512], [sym("ret")]]]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191e-sa-tc-roundtrip",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_e15",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e15"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_e15w"],
                            [sym("ldr-x"), 0, 28, 512],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_e15w",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e15w"],
                            [sym("adr-lbl-add"), 5, "xstr_7", 2],
                            [sym("str-x"), 5, 28, 512],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191e-sa-rt-car",
            True,
            xav_a64_dump(
                "xfn_e16",
                [
                    [sym("lbl"), "xfn_e16"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("adr-lbl-add"), 0, "xstr_7", 2],
                    [sym("bl"), "rt_b_car"],
                    [sym("movz"), 5, 7, 0],
                    [sym("stur-x"), 5, 0, -2],
                    [sym("movz"), 0, 7, 0],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191e-sa-rt-cdr",
            True,
            xav_a64_dump(
                "xfn_e17",
                [
                    [sym("lbl"), "xfn_e17"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("adr-lbl-add"), 0, "xstr_7", 2],
                    [sym("bl"), "rt_b_cdr"],
                    [sym("movz"), 5, 7, 0],
                    [sym("stur-x"), 5, 0, -2],
                    [sym("movz"), 0, 7, 0],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191e-sa-downward-store",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_e18",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e18"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("bl"), "xfn_e18w"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_e18w",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e18w"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_e18w (stores through parameter)"
        ],
        [
            "a64-neg-r191e-blr-clo-sa-spill-store",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_e19",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_e19"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("and-bm"), 16, 0, 0, 2],
                            [sym("cmp-i"), 16, 4],
                            [sym("bcond"), "ne", ".Lf"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 9, 4],
                            [sym("blr"), 16],
                            [sym("stur-x"), 0, 29, -8],
                            [sym("movz"), 0, 7, 0],
                            [sym("ldur-x"), 1, 29, -8],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 1, -2],
                            [sym("lbl"), ".Lf"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    sa_a
                ]
            ],
            "forbidden store through static code/data label address x1"
        ]
    ]

# Positive AArch64 fixtures (R191e MED-1 N19 & LOW-3): exact-constant `ne`/`eq`/`cbz` clearing of `sa-m` and paired
# spill taint isolation (`stp-off`/`ldp-off`) in call summaries.
def xav_a64_r191e_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-r191e-sa-ne-const-clear-n19",
            True,
            xav_a64_dump(
                "xfn_ep01",
                [
                    [sym("lbl"), "xfn_ep01"],
                    [sym("adr-lbl-add"), 0, "xstr_7", 2],
                    [sym("cmp-i"), 0, 0],
                    [sym("bcond"), "ne", ".Lo"],
                    [sym("add-r"), 4, 1, 0],
                    [sym("movz"), 5, 7, 0],
                    [sym("str-x"), 5, 4, 0],
                    [sym("lbl"), ".Lo"],
                    [sym("movz"), 0, 7, 0],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-r191e-sa-eq-const-clear",
            True,
            xav_a64_dump(
                "xfn_ep02",
                [
                    [sym("lbl"), "xfn_ep02"],
                    [sym("adr-lbl-add"), 0, "xstr_7", 2],
                    [sym("cmp-i"), 0, 0],
                    [sym("bcond"), "eq", ".Leq"],
                    [sym("b"), ".Lo"],
                    [sym("lbl"), ".Leq"],
                    [sym("add-r"), 4, 1, 0],
                    [sym("movz"), 5, 7, 0],
                    [sym("str-x"), 5, 4, 0],
                    [sym("lbl"), ".Lo"],
                    [sym("movz"), 0, 7, 0],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-r191e-sa-cbz-const-clear",
            True,
            xav_a64_dump(
                "xfn_ep03",
                [
                    [sym("lbl"), "xfn_ep03"],
                    [sym("adr-lbl-add"), 0, "xstr_7", 2],
                    [sym("cbz"), 0, ".Lz"],
                    [sym("b"), ".Lo"],
                    [sym("lbl"), ".Lz"],
                    [sym("add-r"), 4, 1, 0],
                    [sym("movz"), 5, 7, 0],
                    [sym("str-x"), 5, 4, 0],
                    [sym("lbl"), ".Lo"],
                    [sym("movz"), 0, 7, 0],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-r191e-sa-pair-spill-iso",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_ep04",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_ep04"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("bl"), "xfn_ep04f"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, 8],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_ep04f",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_ep04f"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("ldur-x"), 2, 0, 8],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("stp-off"), 2, 1, 29, -2],
                            [sym("ldp-off"), 2, 1, 29, -2],
                            [sym("add-i"), 31, 31, 16],
                            [sym("mov-rr"), 0, 2],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Build a caller-first `n`-deep call chain whose leaf generates a static string address (`xstr_7`), pinning linear
# worklist convergence and fail-closed deep-chain propagation (R191f MED-3 / LOW-2, kills M08).
# local
def xav_a64_r191f_chain_fns(i: int, n: int, acc: list[Any]) -> list[Any]:
    if (i > n):
        return acc
    else:
        nm = ("xfn_fc_" + str(i))
        nxt = ("xfn_fc_" + str(al_wrap((i + 1))))
        body = (
            [[sym("lbl"), nm], [sym("adr-lbl-add"), 0, "xstr_7", 2], [sym("ret")]]
            if al_num_eq(i, n)
            else [
                [sym("lbl"), nm],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("bl"), nxt],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]
        )
        return xav_a64_r191f_chain_fns(al_wrap((i + 1)), n, append(acc, [[nm, 0, 32, True, body]]))

# Negative AArch64 fixtures (R191f MED-1, MED-2, MED-3 part A): FP loads through static addresses, unproven fake
# vector element store, callee self-param deref, transitive FP filter, TC extra args, and high-half sinks/deref.
def xav_a64_neg_r191f_cases_a() -> list[Any]:
    sa_a = [
        "xfn_f_sa",
        0,
        32,
        True,
        [[sym("lbl"), "xfn_f_sa"], [sym("adr-lbl-add"), 0, "xstr_7", 2], [sym("ret")]]
    ]
    st_w = [
        "xfn_f_w",
        0,
        32,
        True,
        [
            [sym("lbl"), "xfn_f_w"],
            [sym("movz"), 5, 7, 0],
            [sym("stur-x"), 5, 0, -2],
            [sym("movz"), 0, 7, 0],
            [sym("ret")]
        ]
    ]
    return [
        [
            "a64-neg-r191f-fp-load-static-base",
            True,
            xav_a64_dump(
                "xfn_f01",
                [
                    [sym("lbl"), "xfn_f01"],
                    [sym("adr-lbl-add"), 0, "xstr_7", 2],
                    [sym("ldur-d"), 0, 0, 6],
                    [sym("fmov-xd"), 1, 0],
                    [sym("movz"), 5, 7, 0],
                    [sym("str-x"), 5, 1, 0],
                    [sym("movz"), 0, 7, 0],
                    [sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191f-fp-load-q-static",
            True,
            xav_a64_dump(
                "xfn_f02",
                [
                    [sym("lbl"), "xfn_f02"],
                    [sym("adr-lbl-add"), 0, "xstr_7", 2],
                    [sym("ldr-q"), 0, 0, 0],
                    [sym("fmov-xd"), 1, 0],
                    [sym("movz"), 5, 7, 0],
                    [sym("str-x"), 5, 1, 0],
                    [sym("movz"), 0, 7, 0],
                    [sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191f-callee-fp-load-static",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f03",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f03"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_f03a"],
                            [sym("movz"), 5, 7, 0],
                            [sym("str-x"), 5, 0, 0],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_f03a",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f03a"],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("ldur-d"), 0, 1, 6],
                            [sym("fmov-xd"), 0, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-fake-vec-store-t32",
            True,
            xav_a64_dump(
                "xfn_f04",
                [
                    [sym("lbl"), "xfn_f04"],
                    [sym("adr-lbl-add"), 0, "xstr_7", 2],
                    [sym("movz"), 2, 16, 0],
                    [sym("movz"), 1, 0, 0],
                    [sym("cmp-r-lsl"), 1, 2, 3],
                    [sym("bcond"), "cs", ".Lo"],
                    [sym("add-i"), 3, 0, 11],
                    [sym("movz"), 5, 7, 0],
                    [sym("str-rx"), 5, 3, 1, 0],
                    [sym("lbl"), ".Lo"],
                    [sym("movz"), 0, 7, 0],
                    [sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x3"
        ],
        [
            "a64-neg-r191f-callee-param-deref-t1",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f05",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f05"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("bl"), "xfn_f05a"],
                            [sym("movz"), 5, 7, 0],
                            [sym("str-x"), 5, 0, 0],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_f05a", 0, 32, True, [[sym("lbl"), "xfn_f05a"], [sym("ldur-x"), 0, 0, 6], [sym("ret")]]]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-callee-param-store-field-t1c",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f06",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f06"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("bl"), "xfn_f06a"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_f06a",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f06a"],
                            [sym("ldur-x"), 1, 0, 6],
                            [sym("movz"), 5, 7, 0],
                            [sym("str-x"), 5, 1, 0],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_f06a (stores through parameter)"
        ],
        [
            "a64-neg-r191f-transitive-fp-t2",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f07",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f07"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("fmov-dx"), 0, 0],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_f07m"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_f07m",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f07m"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_f07f"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_f07f", 0, 32, True, [[sym("lbl"), "xfn_f07f"], [sym("fmov-xd"), 0, 0], [sym("ret")]]]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-tc-exact-store-t3",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f08",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f08"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("str-x"), 0, 28, 512],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_f08a"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_f08a",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f08a"],
                            [sym("movz"), 1, 7, 0],
                            [sym("str-x"), 1, 28, 520],
                            [sym("ldr-x"), 0, 28, 512],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-tc-arg-storing-callee-t6",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f09",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f09"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("str-x"), 0, 28, 512],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_f09w"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_f09w",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f09w"],
                            [sym("ldr-x"), 1, 28, 512],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 1, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in tc to xfn_f09w (stores through parameter)"
        ],
        [
            "a64-neg-r191f-hi-half-storing-callee-t4",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f10",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f10"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("and-bm"), 16, 0, 0, 2],
                            [sym("cmp-i"), 16, 4],
                            [sym("bcond"), "ne", ".Lf"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 9, 4],
                            [sym("blr"), 16],
                            [sym("bl"), "xfn_f_w"],
                            [sym("lbl"), ".Lf"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    sa_a,
                    st_w
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_f_w (stores through parameter)"
        ],
        [
            "a64-neg-r191f-hi-half-direct-store-m16",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f11",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f11"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("and-bm"), 16, 0, 0, 2],
                            [sym("cmp-i"), 16, 4],
                            [sym("bcond"), "ne", ".Lf"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 9, 4],
                            [sym("blr"), 16],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("lbl"), ".Lf"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    sa_a
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-hi-half-deref-store-t5",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f12",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f12"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("and-bm"), 16, 0, 0, 2],
                            [sym("cmp-i"), 16, 4],
                            [sym("bcond"), "ne", ".Lf"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 9, 4],
                            [sym("blr"), 16],
                            [sym("ldur-x"), 1, 0, 6],
                            [sym("movz"), 5, 7, 0],
                            [sym("str-x"), 5, 1, 0],
                            [sym("lbl"), ".Lf"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    sa_a
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191f-hi-half-load-clo-t5b",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f13",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f13"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("and-bm"), 16, 0, 0, 2],
                            [sym("cmp-i"), 16, 4],
                            [sym("bcond"), "ne", ".Lf"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 9, 4],
                            [sym("blr"), 16],
                            [sym("ldur-x"), 0, 0, 6],
                            [sym("movz"), 1, 0, 0],
                            [sym("movz"), 2, 0, 0],
                            [sym("bl"), "rt_call_clo"],
                            [sym("lbl"), ".Lf"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    sa_a
                ]
            ],
            "closure dispatcher rt_call_clo called with an unverified closure value in x0"
        ]
    ]

# Negative AArch64 fixtures (R191f MED-3 part B & LOW-1 mutant killers): `cs` bound-check laundering, MV-root TC
# roundtrip, 2-level downward sink (M06), indirect closure sink (t26), callee own-literal deref (M01/M01b), FP
# preservation across non-FP call (M17), FP arg downward sink (M19), `ldp` high-half preservation (M22), and 20-deep
# caller-first chain (t8 / M08).
def xav_a64_neg_r191f_cases_b() -> list[Any]:
    sa_a = [
        "xfn_fb_sa",
        0,
        32,
        True,
        [[sym("lbl"), "xfn_fb_sa"], [sym("adr-lbl-add"), 0, "xstr_7", 2], [sym("ret")]]
    ]
    return [
        [
            "a64-neg-r191f-cs-index-launder-t9",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f14",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f14"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("bl"), "xfn_f14a"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_f14a",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f14a"],
                            [sym("cmp-r-lsl"), 0, 1, 3],
                            [sym("bcond"), "cs", ".Lo"],
                            [sym("ret")],
                            [sym("lbl"), ".Lo"],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-mv-root-tc-roundtrip-t12",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f15",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f15"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_f15w"],
                            [sym("ldr-x"), 0, 28, 216],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_f15w",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f15w"],
                            [sym("adr-lbl-add"), 5, "xstr_7", 2],
                            [sym("str-x"), 5, 28, 216],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-two-level-sink-m06",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f16",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f16"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("bl"), "xfn_f16m"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_f16m",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f16m"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_f16w"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_f16w",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f16w"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_f16m (stores through parameter)"
        ],
        [
            "a64-neg-r191f-indirect-sink-t26",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f17",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f17"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl"), 0, "xfn_f17w"],
                            [sym("movz"), 1, 1, 0],
                            [sym("movz"), 2, 0, 0],
                            [sym("movz"), 3, 7, 0],
                            [sym("bl"), "rt_alloc_clo"],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lf"],
                            [sym("ldur-x"), 17, 0, 12],
                            [sym("cmp-i"), 17, 1],
                            [sym("bcond"), "ne", ".Lf"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 9, 4],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("blr"), 16],
                            [sym("lbl"), ".Lf"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_f17w",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f17w"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x0 to closure call blr (stores through parameter)"
        ],
        [
            "a64-neg-r191f-callee-deref-own-lit-m01",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f18",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f18"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_f18a"],
                            [sym("movz"), 5, 7, 0],
                            [sym("str-x"), 5, 0, 0],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_f18a",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f18a"],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("ldur-x"), 0, 1, 6],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-callee-ldr-rx-lit-m01b",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f19",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f19"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_f19a"],
                            [sym("movz"), 5, 7, 0],
                            [sym("str-x"), 5, 0, 0],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_f19a",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f19a"],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("movz"), 2, 0, 0],
                            [sym("ldr-rx"), 0, 1, 2, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-fp-survives-nonfp-call-m17",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f20",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f20"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("fmov-dx"), 1, 0],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_f20c"],
                            [sym("fmov-xd"), 1, 1],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 1, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_f20c", 0, 32, True, [[sym("lbl"), "xfn_f20c"], [sym("movz"), 0, 7, 0], [sym("ret")]]]
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191f-fp-arg-storing-callee-m19",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f21",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f21"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("fmov-dx"), 0, 0],
                            [sym("movz"), 0, 7, 0],
                            [sym("bl"), "xfn_f21w"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_f21w",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f21w"],
                            [sym("fmov-xd"), 1, 0],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 1, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in fp to xfn_f21w (stores through parameter)"
        ],
        [
            "a64-neg-r191f-ldp-keeps-hi-taint-m22",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f22",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f22"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("movz"), 2, 7, 0],
                            [sym("stp-off"), 2, 2, 29, -2],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lf"],
                            [sym("ldur-x"), 17, 0, 12],
                            [sym("cmp-i"), 17, 0],
                            [sym("bcond"), "ne", ".Lf"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 9, 4],
                            [sym("blr"), 16],
                            [sym("ldp-off"), 2, 3, 29, -2],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("lbl"), ".Lf"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    sa_a
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-chain20-callerfirst-t8",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                cons(
                    [
                        "xfn_f23",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f23"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_fc_1"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    xav_a64_r191f_chain_fns(1, 20, None)
                )
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-cycle-wl-m08",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f24a",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f24a"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("cbz"), 0, ".La"],
                            [sym("bl"), "xfn_f24b"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".La"],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_f24b",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f24b"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("cbz"), 0, ".Lb"],
                            [sym("bl"), "xfn_f24a"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Lb"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_f24",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f24"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_f24b"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-hi-spill-reload-m16",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_f25",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_f25"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lf"],
                            [sym("ldur-x"), 17, 0, 12],
                            [sym("cmp-i"), 17, 0],
                            [sym("bcond"), "ne", ".Lf"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 9, 4],
                            [sym("blr"), 16],
                            [sym("movz"), 2, 7, 0],
                            [sym("stur-x"), 2, 29, -8],
                            [sym("stur-w"), 0, 29, -8],
                            [sym("movz"), 0, 7, 0],
                            [sym("ldur-x"), 1, 29, -8],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 1, -2],
                            [sym("lbl"), ".Lf"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    sa_a
                ]
            ],
            "forbidden store through static code/data label address x1"
        ]
    ]

# Positive AArch64 fixtures (R191f LOW-1 M12/M13 killers & MED-2 precision): `rt_w1d_vec_writable` `cbz` taint
# clearing in both main and summary passes, and `:ok`/`:err` MV-discriminant clearing.
def xav_a64_r191f_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-r191f-wr-drop-m12",
            True,
            xav_a64_dump(
                "xfn_fp01",
                [
                    [sym("lbl"), "xfn_fp01"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 16],
                    [sym("stur-x"), 19, 29, -8],
                    [sym("adr-lbl-add"), 19, "xstr_7", 2],
                    [sym("sub-i"), 0, 19, 5],
                    [sym("bl"), "rt_w1d_vec_writable"],
                    [sym("cbz"), 0, ".Lo"],
                    [sym("movz"), 5, 7, 0],
                    [sym("stur-x"), 5, 19, 8],
                    [sym("lbl"), ".Lo"],
                    [sym("movz"), 0, 7, 0],
                    [sym("ldur-x"), 19, 29, -8],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-r191f-sum-wr-cbz-m13",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_fp02",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_fp02"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_fp02a"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, 8],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_fp02a",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_fp02a"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("stur-x"), 19, 29, -8],
                            [sym("adr-lbl-add"), 19, "xstr_7", 2],
                            [sym("sub-i"), 0, 19, 5],
                            [sym("bl"), "rt_w1d_vec_writable"],
                            [sym("cbnz"), 0, ".Lok"],
                            [sym("movz"), 0, 7, 0],
                            [sym("ldur-x"), 19, 29, -8],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Lok"],
                            [sym("mov-rr"), 0, 19],
                            [sym("ldur-x"), 19, 29, -8],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r191f-mv-ok-err-disc",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_fp03",
                        0,
                        32,
                        None,
                        [
                            [sym("lbl"), "xfn_fp03"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_fp03a"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("movz"), 16, 101, 0],
                            [sym("cmp-r"), 0, 16],
                            [sym("bcond"), "ne", ".Le"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 1, 8],
                            [sym("lbl"), ".Le"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_fp03a",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_fp03a"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("cbz"), 0, ".Lerr"],
                            [sym("movz"), 0, 101, 0],
                            [sym("movz"), 1, 16, 0],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Lerr"],
                            [sym("movz"), 0, 100, 0],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Build the 400-slot shift-loop body (descending `399->400 .. 0->1`) that exhausts per-function summary fuel (`x03`).
# local
def xav_a64_r191g_shift_body(k: int, lim: int, acc: list[Any]) -> list[Any]:
    if (k >= lim):
        return acc
    else:
        return xav_a64_r191g_shift_body(al_wrap((k + 1)), lim, cons(
            [sym("ldr-x"), 3, 31, al_wrap((k * 8))],
            cons([sym("str-x"), 3, 31, al_wrap((al_wrap((k + 1)) * 8))], acc)
        ))

# Build the zero-init prefix of the 400-slot shift-loop function (`x03`).
# local
def xav_a64_r191g_shift_init(k: int, acc: list[Any]) -> list[Any]:
    if (k < 0):
        return acc
    else:
        return xav_a64_r191g_shift_init(al_wrap((k - 1)), cons([sym("str-x"), 31, 31, al_wrap((k * 8))], acc))

# Build a `-v2` AIR-backed dump whose AIR-L module holds `(data str_0 string "hello")` (5 B) and `(imap (fn fname) (0 0 main 0 N))`.
# local
def xav_a64_r191g_v2_xstr_dump(fname: str, insts: list[Any], adr_idx: int) -> list[Any]:
    n = xav_list_len(insts)
    return [
        sym("xa-air-a64-mir-dump-v2"),
        "a64-test",
        None,
        [
            sym("air-module"),
            sym("m"),
            [sym("data"), sym("str_0"), sym("string"), "hello"],
            [
                sym("func"),
                string_to_symbol(fname),
                [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs")],
                [
                    sym("block"),
                    sym("b0"),
                    [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                    [sym("="), [sym("v0"), sym("val")], [sym("h.const"), [sym("data"), sym("str_0")]]],
                    [sym("ret"), sym("v0")]
                ]
            ]
        ],
        [
            [
                fname,
                0,
                32,
                True,
                insts,
                None,
                [
                    sym("ev"),
                    1,
                    [
                        sym("csp-v1"),
                        0,
                        -1,
                        [
                            sym("imap"),
                            [sym("fn"), string_to_symbol(fname)],
                            [0, 0, sym("main"), 0, al_wrap((n - 1))],
                            [0, 1, sym("main"), al_wrap((n - 1)), n]
                        ],
                        [sym("def")],
                        [sym("use")],
                        [sym("calls")]
                    ],
                    [
                        sym("tier2-v1"),
                        [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                        [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                        0,
                        0,
                        [sym("entry-copy"), 0, 0],
                        [sym("calls")]
                    ]
                ]
            ]
        ]
    ]

# Negative AArch64 fixtures (R191g MED-1..MED-3): bounded RO literal OOB/v1/launder, stale marker clobbers, self-recursion.
def xav_a64_neg_r191g_cases_a() -> list[Any]:
    return [
        [
            "a64-neg-r191g-med1-v2-oob-rb",
            True,
            xav_a64_r191g_v2_xstr_dump("xfn_g1a", [
                [sym("lbl"), "xfn_g1a"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("adr-lbl-add"), 0, "xstr_0", 2],
                [sym("add-i"), 0, 0, 14],
                [sym("cmp-i"), 1, 6],
                [sym("bcond"), "cs", ".Le"],
                [sym("ldr-rb"), 2, 0, 1, 0],
                [sym("movz"), 5, 7, 0],
                [sym("stur-x"), 5, 2, 0],
                [sym("lbl"), ".Le"],
                [sym("movz"), 0, 7, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ], 3),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-r191g-med1-v2-oob-ldrd",
            True,
            xav_a64_r191g_v2_xstr_dump("xfn_g1b", [
                [sym("lbl"), "xfn_g1b"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("adr-lbl-add"), 0, "xstr_0", 2],
                [sym("add-i"), 0, 0, 14],
                [sym("ldr-d"), 0, 0, 0],
                [sym("fmov-xd"), 2, 0],
                [sym("movz"), 5, 7, 0],
                [sym("stur-x"), 5, 2, 0],
                [sym("movz"), 0, 7, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ], 3),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-r191g-med1-v2-oob-ldrrx",
            True,
            xav_a64_r191g_v2_xstr_dump("xfn_g1c", [
                [sym("lbl"), "xfn_g1c"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("adr-lbl-add"), 0, "xstr_0", 2],
                [sym("add-i"), 0, 0, 14],
                [sym("movz"), 2, 4000, 0],
                [sym("ldr-rx"), 1, 0, 2, 0],
                [sym("movz"), 5, 7, 0],
                [sym("stur-x"), 5, 1, -2],
                [sym("movz"), 0, 7, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ], 3),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191g-med1-v1-u1-ldrd",
            True,
            xav_a64_dump(
                "xfn_g1d",
                [
                    [sym("lbl"), "xfn_g1d"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("adr-lbl-add"), 0, "xstr_7", 2],
                    [sym("add-i"), 0, 0, 14],
                    [sym("ldr-d"), 0, 0, 4000],
                    [sym("fmov-xd"), 1, 0],
                    [sym("movz"), 5, 7, 0],
                    [sym("stur-x"), 5, 1, -2],
                    [sym("movz"), 0, 7, 0],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191g-med1-v1-u2-ldrrx",
            True,
            xav_a64_dump(
                "xfn_g1e",
                [
                    [sym("lbl"), "xfn_g1e"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("adr-lbl-add"), 0, "xstr_7", 2],
                    [sym("add-i"), 0, 0, 14],
                    [sym("movz"), 2, 4000, 0],
                    [sym("ldr-rx"), 1, 0, 2, 0],
                    [sym("movz"), 5, 7, 0],
                    [sym("stur-x"), 5, 1, -2],
                    [sym("movz"), 0, 7, 0],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191g-med1-v1-u3-callee",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_g1f",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_g1f"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_g1fc"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_g1fc",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_g1fc"],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("add-i"), 1, 1, 14],
                            [sym("movz"), 2, 4000, 0],
                            [sym("ldr-rx"), 0, 1, 2, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191g-med2-sp-clobber",
            True,
            xav_a64_dump(
                "xfn_g2a",
                [
                    [sym("lbl"), "xfn_g2a"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 32],
                    [sym("adr-lbl"), 1, "xba_dfk_3"],
                    [sym("stur-x"), 1, 29, -16],
                    [sym("adr-lbl-add"), 2, "xstr_9", 2],
                    [sym("stur-x"), 2, 31, 16],
                    [sym("ldur-x"), 1, 29, -16],
                    [sym("ldr-d"), 0, 1, 0],
                    [sym("fmov-xd"), 3, 0],
                    [sym("movz"), 5, 7, 0],
                    [sym("stur-x"), 5, 3, -2],
                    [sym("add-i"), 31, 31, 32],
                    [sym("movz"), 0, 7, 0],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x3"
        ],
        [
            "a64-neg-r191g-med2-stp-sp-clobber",
            True,
            xav_a64_dump(
                "xfn_g2b",
                [
                    [sym("lbl"), "xfn_g2b"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 32],
                    [sym("adr-lbl"), 1, "xba_dfk_3"],
                    [sym("stur-x"), 1, 29, -16],
                    [sym("adr-lbl-add"), 2, "xstr_9", 2],
                    [sym("stp-off"), 2, 2, 31, 2],
                    [sym("ldur-x"), 1, 29, -16],
                    [sym("ldr-d"), 0, 1, 0],
                    [sym("fmov-xd"), 3, 0],
                    [sym("movz"), 5, 7, 0],
                    [sym("stur-x"), 5, 3, -2],
                    [sym("add-i"), 31, 31, 32],
                    [sym("movz"), 0, 7, 0],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x3"
        ],
        [
            "a64-neg-r191g-med2-unaligned-clobber",
            True,
            xav_a64_dump(
                "xfn_g2c",
                [
                    [sym("lbl"), "xfn_g2c"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 32],
                    [sym("adr-lbl"), 1, "xba_dfk_3"],
                    [sym("stur-x"), 1, 29, -16],
                    [sym("adr-lbl-add"), 2, "xstr_9", 2],
                    [sym("stur-x"), 2, 29, -20],
                    [sym("ldur-x"), 1, 29, -16],
                    [sym("ldr-d"), 0, 1, 0],
                    [sym("fmov-xd"), 3, 0],
                    [sym("movz"), 5, 7, 0],
                    [sym("stur-x"), 5, 3, -2],
                    [sym("add-i"), 31, 31, 32],
                    [sym("movz"), 0, 7, 0],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x3"
        ],
        [
            "a64-neg-r191g-med2-fp-store-clobber",
            True,
            xav_a64_dump(
                "xfn_g2d",
                [
                    [sym("lbl"), "xfn_g2d"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 32],
                    [sym("adr-lbl"), 1, "xba_dfk_3"],
                    [sym("stur-x"), 1, 29, -16],
                    [sym("adr-lbl-add"), 2, "xstr_9", 2],
                    [sym("fmov-dx"), 1, 2],
                    [sym("stur-d"), 1, 29, -16],
                    [sym("ldur-x"), 1, 29, -16],
                    [sym("ldr-d"), 0, 1, 0],
                    [sym("fmov-xd"), 3, 0],
                    [sym("movz"), 5, 7, 0],
                    [sym("stur-x"), 5, 3, -2],
                    [sym("add-i"), 31, 31, 32],
                    [sym("movz"), 0, 7, 0],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x3"
        ],
        [
            "a64-neg-r191g-med3-selfrec-ret-w2",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_g3a",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_g3a"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 7, 0],
                            [sym("adr-lbl-add"), 2, "xstr_7", 2],
                            [sym("movz"), 1, 1, 0],
                            [sym("bl"), "xfn_g3af"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_g3af",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_g3af"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("cbz"), 1, ".Lb"],
                            [sym("mov-rr"), 0, 2],
                            [sym("movz"), 1, 0, 0],
                            [sym("bl"), "xfn_g3af"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Lb"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191g-med3-selfrec-sink-w4",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_g3b",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_g3b"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 7, 0],
                            [sym("adr-lbl-add"), 2, "xstr_7", 2],
                            [sym("movz"), 1, 1, 0],
                            [sym("movz"), 3, 1, 0],
                            [sym("bl"), "xfn_g3bf"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_g3bf",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_g3bf"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("cbz"), 1, ".Lb"],
                            [sym("mov-rr"), 0, 2],
                            [sym("movz"), 1, 0, 0],
                            [sym("bl"), "xfn_g3bf"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Lb"],
                            [sym("movz"), 5, 7, 0],
                            [sym("cbz"), 3, ".Lc"],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("lbl"), ".Lc"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x2 to xfn_g3bf (stores through parameter)"
        ]
    ]

# Negative AArch64 fixtures (R191g MED-4 + LOW-1): rt_b_funcall writing closure, X02/X03/X05/X06/X08/X09/X10/X11/X13 pins.
def xav_a64_neg_r191g_cases_b() -> list[Any]:
    x03_fn = append(
        [
            [sym("lbl"), "xfn_gx03f"],
            [sym("stp-pre"), 29, 30, 31, -2],
            [sym("mov-rr"), 29, 31],
            [sym("sub-i"), 31, 31, 3216]
        ],
        append(
            xav_a64_r191g_shift_init(400, [[sym("movz"), 2, 401, 0], [sym("lbl"), ".Lloop"]]),
            xav_a64_r191g_shift_body(0, 400, [
                [sym("str-x"), 0, 31, 0],
                [sym("sub-i"), 2, 2, 1],
                [sym("cbnz"), 2, ".Lloop"],
                [sym("ldr-x"), 0, 31, 3200],
                [sym("add-i"), 31, 31, 3216],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        )
    )
    return [
        [
            "a64-neg-r191g-med4-funcall-wr",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_g4w",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_g4w"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_g4n",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_g4n"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("adr-lbl"), 0, "xfn_g4w"],
                            [sym("movz"), 1, 1, 0],
                            [sym("movz"), 2, 0, 0],
                            [sym("movz"), 3, 0, 0],
                            [sym("bl"), "rt_alloc_clo"],
                            [sym("stur-x"), 0, 29, -16],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("stur-x"), 1, 29, -8],
                            [sym("movz"), 0, 2, 0],
                            [sym("sub-i"), 1, 29, 16],
                            [sym("bl"), "rt_b_funcall"],
                            [sym("movz"), 0, 7, 0],
                            [sym("add-i"), 31, 31, 32],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address in staged arguments to rt_b_funcall (stores through parameter)"
        ],
        [
            "a64-neg-r191g-low1-x02b-icall",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_gx02h",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_gx02h"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl"), 0, "xfn_gx02w"],
                            [sym("movz"), 1, 1, 0],
                            [sym("movz"), 2, 0, 0],
                            [sym("movz"), 3, 0, 0],
                            [sym("bl"), "rt_alloc_clo"],
                            [sym("bl"), "xfn_gx02k"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_gx02k",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_gx02k"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("ldur-x"), 17, 0, 12],
                            [sym("cmp-i"), 17, 1],
                            [sym("bcond"), "ne", ".Lx"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 0, 4],
                            [sym("movz"), 0, 7, 0],
                            [sym("blr"), 16],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Lx"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_gx02w",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_gx02w"], [sym("adr-lbl-add"), 0, "xstr_7", 2], [sym("ret")]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191g-low1-x03-fuel",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_gx03h",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_gx03h"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("bl"), "xfn_gx03f"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_gx03f", 0, 32, True, x03_fn]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_gx03f (stores through parameter)"
        ],
        [
            "a64-neg-r191g-low1-x05-cmpr",
            True,
            xav_a64_dump(
                "xfn_gx05",
                [
                    [sym("lbl"), "xfn_gx05"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("movz"), 1, 5, 0],
                    [sym("movz"), 2, 5, 0],
                    [sym("cmp-r"), 1, 2],
                    [sym("bcond"), "eq", ".La"],
                    [sym("b"), ".Le"],
                    [sym("lbl"), ".La"],
                    [sym("adr-lbl-add"), 0, "xstr_7", 2],
                    [sym("movz"), 5, 7, 0],
                    [sym("stur-x"), 5, 0, -2],
                    [sym("lbl"), ".Le"],
                    [sym("movz"), 0, 7, 0],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191g-low1-x06-disc",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_gx06",
                        0,
                        32,
                        None,
                        [
                            [sym("lbl"), "xfn_gx06"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_gx06a"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("adr-lbl-add"), 1, "xstr_9", 2],
                            [sym("movz"), 16, 101, 0],
                            [sym("cmp-r"), 0, 16],
                            [sym("bcond"), "ne", ".Le"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 1, 8],
                            [sym("lbl"), ".Le"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_gx06a",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_gx06a"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("cbz"), 0, ".Lerr"],
                            [sym("movz"), 0, 101, 0],
                            [sym("movz"), 1, 16, 0],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Lerr"],
                            [sym("movz"), 0, 100, 0],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191g-low1-x08b-andbm",
            True,
            xav_a64_dump(
                "xfn_gx08",
                [
                    [sym("lbl"), "xfn_gx08"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("adr-lbl-add"), 0, "xstr_7", 2],
                    [sym("and-bm"), 1, 0, 48, 7],
                    [sym("movz"), 5, 7, 0],
                    [sym("stur-x"), 5, 1, 0],
                    [sym("movz"), 0, 7, 0],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191g-low1-x09-sum-andbm",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_gx09",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_gx09"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("bl"), "xfn_gx09c"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, 0],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_gx09c", 0, 32, True, [[sym("lbl"), "xfn_gx09c"], [sym("and-bm"), 0, 0, 48, 7], [sym("ret")]]]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191g-low1-x10-sclo-air",
            True,
            [
                sym("xa-air-a64-mir-dump-v2"),
                "a64-test",
                None,
                [
                    sym("air-module"),
                    sym("m"),
                    [
                        sym("func"),
                        sym("xfn_gx10w"),
                        [[sym("a"), sym("val")]],
                        sym("->"),
                        [sym("val")],
                        [sym("attrs")],
                        [
                            sym("block"),
                            sym("b0"),
                            [[sym("a"), sym("val")]],
                            [sym("="), [sym("v0"), sym("val")], [sym("h.const"), 7]],
                            [sym("ret"), sym("v0")]
                        ]
                    ],
                    [
                        sym("func"),
                        sym("xfn_gx10"),
                        [[sym("a"), sym("val")]],
                        sym("->"),
                        [sym("val")],
                        [sym("attrs")],
                        [
                            sym("block"),
                            sym("b0"),
                            [[sym("a"), sym("val")]],
                            [sym("="), [sym("v0"), sym("val")], [sym("h.const"), 7]],
                            [sym("ret"), sym("v0")]
                        ]
                    ]
                ],
                [
                    [
                        "xfn_gx10w",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_gx10w"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ],
                        None,
                        [
                            sym("ev"),
                            1,
                            [
                                sym("csp-v1"),
                                0,
                                -1,
                                [sym("imap"), [sym("fn"), sym("xfn_gx10w")], [0, 0, sym("main"), 0, 4], [0, 1, sym("main"), 4, 5]],
                                [sym("def")],
                                [sym("use")],
                                [sym("calls")]
                            ],
                            [
                                sym("tier2-v1"),
                                [sym("sig"), [sym("params"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ],
                    [
                        "xfn_gx10",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_gx10"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("adr-lbl-add"), 0, "xclo_gx10w", 4],
                            [sym("stur-x"), 0, 29, -16],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("stur-x"), 1, 29, -8],
                            [sym("movz"), 0, 2, 0],
                            [sym("sub-i"), 1, 29, 16],
                            [sym("bl"), "rt_b_funcall"],
                            [sym("movz"), 0, 7, 0],
                            [sym("add-i"), 31, 31, 32],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ],
                        None,
                        [
                            sym("ev"),
                            1,
                            [
                                sym("csp-v1"),
                                0,
                                4,
                                [sym("imap"), [sym("fn"), sym("xfn_gx10")], [0, 0, sym("main"), 0, 15], [0, 1, sym("main"), 15, 16]],
                                [sym("def")],
                                [sym("use")],
                                [sym("calls"), [10, [sym("call"), "rt_b_funcall"], 0]]
                            ],
                            [
                                sym("tier2-v1"),
                                [sym("sig"), [sym("params"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address in staged arguments to rt_b_funcall (stores through parameter)"
        ],
        [
            "a64-neg-r191g-low1-x11-xstr-idx",
            True,
            xav_a64_r191g_v2_xstr_dump("xfn_gx11", [
                [sym("lbl"), "xfn_gx11"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("adr-lbl-add"), 0, "xstr_0", 2],
                [sym("add-i"), 0, 0, 14],
                [sym("adr-lbl-add"), 3, "xstr_9", 2],
                [sym("sub-r"), 2, 3, 0],
                [sym("cmp-i"), 2, 5],
                [sym("bcond"), "cs", ".Le"],
                [sym("ldr-rb"), 1, 0, 2, 0],
                [sym("movz"), 5, 7, 0],
                [sym("stur-x"), 5, 1, -2],
                [sym("lbl"), ".Le"],
                [sym("movz"), 0, 7, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ], 3),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191g-low1-x13-non-t5trap",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_gx13",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_gx13"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("and-bm"), 17, 0, 0, 2],
                            [sym("cmp-i"), 17, 4],
                            [sym("bcond"), "ne", ".Lf"],
                            [sym("ldur-x"), 17, 0, 12],
                            [sym("cmp-i"), 17, 0],
                            [sym("bcond"), "ne", ".Lf"],
                            [sym("mov-rr"), 9, 0],
                            [sym("ldur-x"), 16, 9, 4],
                            [sym("blr"), 16],
                            [sym("bl"), "xfn_gx13p"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, -2],
                            [sym("lbl"), ".Lf"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_gx13p", 0, 32, True, [[sym("lbl"), "xfn_gx13p"], [sym("ret")]]],
                    [
                        "xfn_gx13a",
                        0,
                        32,
                        True,
                        [[sym("lbl"), "xfn_gx13a"], [sym("adr-lbl-add"), 0, "xstr_7", 2], [sym("ret")]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ]
    ]

# Positive AArch64 fixtures (R191g MED-1 + MED-4): bounded `-v2` `xstr_*` read-only load and clean `rt_b_funcall` closure.
def xav_a64_r191g_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-r191g-med1-v2-inbounds",
            True,
            xav_a64_r191g_v2_xstr_dump("xfn_gp1", [
                [sym("lbl"), "xfn_gp1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("adr-lbl-add"), 0, "xstr_0", 2],
                [sym("add-i"), 0, 0, 14],
                [sym("cmp-i"), 1, 5],
                [sym("bcond"), "cs", ".Le"],
                [sym("ldr-rb"), 2, 0, 1, 0],
                [sym("movz"), 5, 7, 0],
                [sym("stur-x"), 5, 2, 0],
                [sym("lbl"), ".Le"],
                [sym("movz"), 0, 7, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ], 3)
        ],
        [
            "a64-pos-r191g-med4-funcall-clean",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    ["xfn_g4c", 0, 32, True, [[sym("lbl"), "xfn_g4c"], [sym("movz"), 0, 7, 0], [sym("ret")]]],
                    [
                        "xfn_g4p",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_g4p"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("adr-lbl"), 0, "xfn_g4c"],
                            [sym("movz"), 1, 1, 0],
                            [sym("movz"), 2, 0, 0],
                            [sym("movz"), 3, 0, 0],
                            [sym("bl"), "rt_alloc_clo"],
                            [sym("stur-x"), 0, 29, -16],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("stur-x"), 1, 29, -8],
                            [sym("movz"), 0, 2, 0],
                            [sym("sub-i"), 1, 29, 16],
                            [sym("bl"), "rt_b_funcall"],
                            [sym("movz"), 0, 7, 0],
                            [sym("add-i"), 31, 31, 32],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Build one CRIT-1 atomic/exclusive store-through-static-label negative fixture for `st-ins`.
# local
def xav_a64_r191h_atomic_neg(tag: str, fname: str, st_ins: list[Any]) -> list[Any]:
    return [
        tag,
        True,
        xav_a64_dump(
            fname,
            [
                [sym("lbl"), fname],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("adr-lbl-add"), 3, "xstr_7", 2],
                [sym("movz"), 1, 0, 0],
                [sym("movz"), 2, 5, 0],
                st_ins,
                [sym("movz"), 0, 7, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]
        ),
        "forbidden store through static code/data label address x3"
    ]

# Build a `-v2` AIR-backed dump whose AIR-L module holds `(data str_0 string s)` for a single function.
# local
def xav_a64_r191h_v2_str_dump(fname: str, s: str, insts: list[Any]) -> list[Any]:
    n = xav_list_len(insts)
    return [
        sym("xa-air-a64-mir-dump-v2"),
        "a64-test",
        None,
        [
            sym("air-module"),
            sym("m"),
            [sym("data"), sym("str_0"), sym("string"), s],
            [
                sym("func"),
                string_to_symbol(fname),
                [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs")],
                [
                    sym("block"),
                    sym("b0"),
                    [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                    [sym("="), [sym("v0"), sym("val")], [sym("h.const"), [sym("data"), sym("str_0")]]],
                    [sym("ret"), sym("v0")]
                ]
            ]
        ],
        [
            [
                fname,
                0,
                32,
                True,
                insts,
                None,
                [
                    sym("ev"),
                    1,
                    [
                        sym("csp-v1"),
                        0,
                        -1,
                        [
                            sym("imap"),
                            [sym("fn"), string_to_symbol(fname)],
                            [0, 0, sym("main"), 0, al_wrap((n - 1))],
                            [0, 1, sym("main"), al_wrap((n - 1)), n]
                        ],
                        [sym("def")],
                        [sym("use")],
                        [sym("calls")]
                    ],
                    [
                        sym("tier2-v1"),
                        [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                        [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                        0,
                        0,
                        [sym("entry-copy"), 0, 0],
                        [sym("calls")]
                    ]
                ]
            ]
        ]
    ]

# Negative AArch64 fixtures (R191h CRIT-1): all 12 atomic and exclusive store opcodes through a static data label.
def xav_a64_neg_r191h_cases_a() -> list[Any]:
    return [
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-casal-h", "xfn_h1c1", [sym("casal-h"), 1, 2, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-casal-b", "xfn_h1c2", [sym("casal-b"), 1, 2, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-ldaddal-w", "xfn_h1c3", [sym("ldaddal-w"), 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-ldaddal-h", "xfn_h1c4", [sym("ldaddal-h"), 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-ldaddal-b", "xfn_h1c5", [sym("ldaddal-b"), 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-swpal-w", "xfn_h1c6", [sym("swpal-w"), 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-swpal-h", "xfn_h1c7", [sym("swpal-h"), 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-swpal-b", "xfn_h1c8", [sym("swpal-b"), 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-ldsetal-w", "xfn_h1c9", [sym("ldsetal-w"), 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-ldclral-w", "xfn_h1c10", [sym("ldclral-w"), 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-stlxr-h", "xfn_h1c11", [sym("stlxr-h"), 1, 2, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-stlxr-b", "xfn_h1c12", [sym("stlxr-b"), 1, 2, 3])
    ]

# Negative AArch64 fixtures (R191h MED-1, MED-2, LOW-1, LOW-2, LOW-3): self-add bounds, x1 tag5/nt5, wr-vec, 6 unpinned guards.
def xav_a64_neg_r191h_cases_b() -> list[Any]:
    return [
        [
            "a64-neg-r191h-med1-selfadd-e2",
            True,
            xav_a64_r191h_v2_str_dump("xfn_he2", "hello world!", [
                [sym("lbl"), "xfn_he2"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("adr-lbl-add"), 0, "xstr_0", 2],
                [sym("add-i"), 0, 0, 14],
                [sym("and-bm"), 1, 1, 0, 7],
                [sym("add-i"), 1, 1, 4000],
                [sym("cmp-i"), 1, 4003],
                [sym("bcond"), "cs", ".Le"],
                [sym("ldr-rx"), 2, 0, 1, 0],
                [sym("movz"), 5, 7, 0],
                [sym("stur-x"), 5, 2, 0],
                [sym("lbl"), ".Le"],
                [sym("movz"), 0, 7, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-r191h-med1-selfadd-sum-e3",
            True,
            [
                sym("xa-air-a64-mir-dump-v2"),
                "a64-test",
                None,
                [
                    sym("air-module"),
                    sym("m"),
                    [sym("data"), sym("str_0"), sym("string"), "hello world!"],
                    [
                        sym("func"),
                        sym("xfn_he3h"),
                        [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                        sym("->"),
                        [sym("val")],
                        [sym("attrs")],
                        [
                            sym("block"),
                            sym("b0"),
                            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                            [sym("="), [sym("v0"), sym("val")], [sym("h.const"), 9]],
                            [
                                sym("="),
                                [sym("v1"), sym("val")],
                                [sym("call"), [sym("sym"), sym("xfn_he3g")], sym("v0"), sym("v0")]
                            ],
                            [sym("ret"), sym("v1")]
                        ]
                    ],
                    [
                        sym("func"),
                        sym("xfn_he3g"),
                        [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                        sym("->"),
                        [sym("val")],
                        [sym("attrs")],
                        [
                            sym("block"),
                            sym("b0"),
                            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                            [sym("="), [sym("v0"), sym("val")], [sym("h.const"), [sym("data"), sym("str_0")]]],
                            [sym("ret"), sym("v0")]
                        ]
                    ]
                ],
                [
                    [
                        "xfn_he3h",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_he3h"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 1, 9, 0],
                            [sym("bl"), "xfn_he3g"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, 0],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ],
                        None,
                        [
                            sym("ev"),
                            1,
                            [
                                sym("csp-v1"),
                                0,
                                -1,
                                [
                                    sym("imap"),
                                    [sym("fn"), sym("xfn_he3h")],
                                    [0, 0, sym("main"), 0, 4],
                                    [0, 1, sym("main"), 4, 5],
                                    [0, 2, sym("main"), 5, 11]
                                ],
                                [sym("def")],
                                [sym("use")],
                                [sym("calls"), [4, [sym("air"), 0, 1, sym("main")], 0]]
                            ],
                            [
                                sym("tier2-v1"),
                                [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ],
                    [
                        "xfn_he3g",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_he3g"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_0", 2],
                            [sym("add-i"), 0, 0, 14],
                            [sym("and-bm"), 1, 1, 0, 7],
                            [sym("add-i"), 1, 1, 4000],
                            [sym("cmp-i"), 1, 4003],
                            [sym("bcond"), "cs", ".Lz"],
                            [sym("ldr-rx"), 0, 0, 1, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Lz"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ],
                        None,
                        [
                            sym("ev"),
                            1,
                            [
                                sym("csp-v1"),
                                0,
                                -1,
                                [sym("imap"), [sym("fn"), sym("xfn_he3g")], [0, 0, sym("main"), 0, 17], [0, 1, sym("main"), 17, 18]],
                                [sym("def")],
                                [sym("use")],
                                [sym("calls")]
                            ],
                            [
                                sym("tier2-v1"),
                                [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191h-med2-x1-tag5-t3",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_ht3h",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_ht3h"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_ht3g"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("and-bm"), 9, 1, 0, 2],
                            [sym("cmp-i"), 9, 5],
                            [sym("bcond"), "ne", ".Lskip"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 1, 3],
                            [sym("lbl"), ".Lskip"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_ht3g",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_ht3g"],
                            [sym("movz"), 0, 7, 0],
                            [sym("adr-lbl-add"), 1, "xstr_7", 5],
                            [sym("movz"), 2, 7, 0],
                            [sym("movz"), 3, 7, 0],
                            [sym("movz"), 4, 7, 0],
                            [sym("movz"), 5, 7, 0],
                            [sym("movz"), 6, 7, 0],
                            [sym("movz"), 7, 7, 0],
                            [sym("movz"), 16, 8, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("str-x"), 29, 28, 224],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191h-low1-x1-nt5-t1",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_ht1h",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_ht1h"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_ht1g"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("and-bm"), 9, 1, 0, 2],
                            [sym("cmp-i"), 9, 5],
                            [sym("bcond"), "ne", ".Lskip"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 1, 3],
                            [sym("lbl"), ".Lskip"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_ht1g",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_ht1g"],
                            [sym("movz"), 0, 7, 0],
                            [sym("adr-lbl"), 1, "xfn_ht1g"],
                            [sym("add-i"), 1, 1, 5],
                            [sym("movz"), 2, 7, 0],
                            [sym("movz"), 3, 7, 0],
                            [sym("movz"), 4, 7, 0],
                            [sym("movz"), 5, 7, 0],
                            [sym("movz"), 6, 7, 0],
                            [sym("movz"), 7, 7, 0],
                            [sym("movz"), 16, 8, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("str-x"), 29, 28, 224],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191h-low2-wr-lsl-scaled-d1",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_hd1h",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_hd1h"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 7, 0],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("bl"), "xfn_hd1f"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_hd1f",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_hd1f"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stp-off"), 19, 20, 31, 0],
                            [sym("mov-rr"), 19, 0],
                            [sym("mov-rr"), 20, 1],
                            [sym("sub-i"), 0, 19, 5],
                            [sym("bl"), "rt_w1d_vec_writable"],
                            [sym("cbz"), 0, ".Lno"],
                            [sym("ldur-x"), 9, 19, 3],
                            [sym("cmp-r-lsl"), 20, 9, 3],
                            [sym("bcond"), "cs", ".Lno"],
                            [sym("add-i"), 10, 19, 11],
                            [sym("movz"), 11, 7, 0],
                            [sym("str-rx"), 11, 10, 20, 1],
                            [sym("lbl"), ".Lno"],
                            [sym("ldp-off"), 19, 20, 31, 0],
                            [sym("add-i"), 31, 31, 32],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x1 to xfn_hd1f (stores through parameter)"
        ],
        [
            "a64-neg-r191h-low2-wr-ubfm-scaled-d1c",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_hd1ch",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_hd1ch"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 7, 0],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("bl"), "xfn_hd1cf"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_hd1cf",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_hd1cf"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stp-off"), 19, 20, 31, 0],
                            [sym("mov-rr"), 19, 0],
                            [sym("mov-rr"), 20, 1],
                            [sym("sub-i"), 0, 19, 5],
                            [sym("bl"), "rt_w1d_vec_writable"],
                            [sym("cbz"), 0, ".Lno"],
                            [sym("ldur-x"), 9, 19, 3],
                            [sym("ubfm"), 12, 9, 61, 60],
                            [sym("cmp-r"), 20, 12],
                            [sym("bcond"), "cs", ".Lno"],
                            [sym("add-i"), 10, 19, 11],
                            [sym("movz"), 11, 7, 0],
                            [sym("str-rx"), 11, 10, 20, 1],
                            [sym("lbl"), ".Lno"],
                            [sym("ldp-off"), 19, 20, 31, 0],
                            [sym("add-i"), 31, 31, 32],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x1 to xfn_hd1cf (stores through parameter)"
        ],
        [
            "a64-neg-r191h-low2-wr-stale-v-d2",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_hd2h",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_hd2h"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 7, 0],
                            [sym("movz"), 1, 7, 0],
                            [sym("adr-lbl-add"), 2, "xstr_7", 2],
                            [sym("bl"), "xfn_hd2f"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_hd2f",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_hd2f"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stp-off"), 19, 20, 31, 0],
                            [sym("stp-off"), 21, 22, 31, 2],
                            [sym("mov-rr"), 19, 0],
                            [sym("mov-rr"), 20, 1],
                            [sym("mov-rr"), 21, 2],
                            [sym("sub-i"), 0, 19, 5],
                            [sym("bl"), "rt_w1d_vec_writable"],
                            [sym("cbz"), 0, ".Lno"],
                            [sym("add-i"), 22, 19, 11],
                            [sym("sub-i"), 0, 20, 5],
                            [sym("bl"), "rt_w1d_vec_writable"],
                            [sym("cbz"), 0, ".Lno"],
                            [sym("mov-rr"), 19, 20],
                            [sym("ldur-x"), 9, 19, 3],
                            [sym("cmp-r"), 21, 9],
                            [sym("bcond"), "cs", ".Lno"],
                            [sym("movz"), 11, 7, 0],
                            [sym("str-rx"), 11, 22, 21, 1],
                            [sym("lbl"), ".Lno"],
                            [sym("ldp-off"), 19, 20, 31, 0],
                            [sym("ldp-off"), 21, 22, 31, 2],
                            [sym("add-i"), 31, 31, 32],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x2 to xfn_hd2f (stores through parameter)"
        ],
        [
            "a64-neg-r509-wr-fakelen-elem",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_hp2h",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_hp2h"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 7, 0],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("bl"), "xfn_hp2f"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_hp2f",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_hp2f"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stp-off"), 19, 20, 31, 0],
                            [sym("mov-rr"), 19, 0],
                            [sym("mov-rr"), 20, 1],
                            [sym("sub-i"), 0, 19, 5],
                            [sym("bl"), "rt_w1d_vec_writable"],
                            [sym("cbz"), 0, ".Lno"],
                            [sym("ldur-x"), 9, 19, 3],
                            [sym("cmp-r"), 20, 9],
                            [sym("bcond"), "cs", ".Lno"],
                            [sym("add-i"), 10, 19, 11],
                            [sym("movz"), 11, 7, 0],
                            [sym("str-rx"), 11, 10, 20, 1],
                            [sym("lbl"), ".Lno"],
                            [sym("ldp-off"), 19, 20, 31, 0],
                            [sym("add-i"), 31, 31, 32],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x1 to xfn_hp2f (stores through parameter)"
        ],
        [
            "a64-neg-r509-wr-fakelen-byte",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_hp3h",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_hp3h"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 7, 0],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("bl"), "xfn_hp3f"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_hp3f",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_hp3f"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stp-off"), 19, 20, 31, 0],
                            [sym("mov-rr"), 19, 0],
                            [sym("mov-rr"), 20, 1],
                            [sym("sub-i"), 0, 19, 5],
                            [sym("bl"), "rt_w1d_vec_writable"],
                            [sym("cbz"), 0, ".Lno"],
                            [sym("ldur-x"), 9, 19, 3],
                            [sym("cmp-r-lsl"), 20, 9, 3],
                            [sym("bcond"), "cs", ".Lno"],
                            [sym("add-i"), 10, 19, 11],
                            [sym("movz"), 11, 7, 0],
                            [sym("str-rx"), 11, 10, 20, 0],
                            [sym("lbl"), ".Lno"],
                            [sym("ldp-off"), 19, 20, 31, 0],
                            [sym("add-i"), 31, 31, 32],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x1 to xfn_hp3f (stores through parameter)"
        ]
    ]

# Negative AArch64 fixtures (R191h LOW-3): pin the 6 remaining guards (MED1a, MED1d, Y01, Y03, Y07, Y09).
def xav_a64_neg_r191h_cases_c() -> list[Any]:
    return [
        [
            "a64-neg-r191h-low3-med1a-base-ldurd",
            True,
            xav_a64_r191h_v2_str_dump("xfn_he4", "hello", [
                [sym("lbl"), "xfn_he4"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("adr-lbl-add"), 0, "xstr_0", 2],
                [sym("ldur-d"), 0, 0, 200],
                [sym("fmov-xd"), 2, 0],
                [sym("movz"), 5, 7, 0],
                [sym("stur-x"), 5, 2, 0],
                [sym("movz"), 0, 7, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-r191h-low3-med1d-unbnd-ldrrb",
            True,
            xav_a64_r191h_v2_str_dump("xfn_he5", "hello", [
                [sym("lbl"), "xfn_he5"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("adr-lbl-add"), 0, "xstr_0", 2],
                [sym("add-i"), 0, 0, 14],
                [sym("ldr-rb"), 2, 0, 1, 0],
                [sym("movz"), 5, 7, 0],
                [sym("stur-x"), 5, 2, 0],
                [sym("movz"), 0, 7, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-r191h-low3-y01-cset-stale",
            True,
            xav_a64_r191h_v2_str_dump("xfn_hy01", "hello", [
                [sym("lbl"), "xfn_hy01"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("adr-lbl-add"), 0, "xstr_0", 2],
                [sym("add-i"), 0, 0, 14],
                [sym("cmp-i"), 1, 5],
                [sym("cset"), 2, "lo"],
                [sym("add-i"), 1, 1, 64],
                [sym("cbz"), 2, ".Le"],
                [sym("ldr-rb"), 3, 0, 1, 0],
                [sym("movz"), 5, 7, 0],
                [sym("stur-x"), 5, 3, 0],
                [sym("lbl"), ".Le"],
                [sym("movz"), 0, 7, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "forbidden store through static code/data label address x3"
        ],
        [
            "a64-neg-r191h-low3-y03-wr-nobound",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_hy03h",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_hy03h"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 7, 0],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("bl"), "xfn_hy03f"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_hy03f",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_hy03f"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stp-off"), 19, 20, 31, 0],
                            [sym("mov-rr"), 19, 0],
                            [sym("mov-rr"), 20, 1],
                            [sym("sub-i"), 0, 19, 5],
                            [sym("bl"), "rt_w1d_vec_writable"],
                            [sym("cbz"), 0, ".Lno"],
                            [sym("ldur-x"), 9, 19, 3],
                            [sym("add-i"), 10, 19, 11],
                            [sym("movz"), 11, 7, 0],
                            [sym("str-rx"), 11, 10, 20, 1],
                            [sym("lbl"), ".Lno"],
                            [sym("ldp-off"), 19, 20, 31, 0],
                            [sym("add-i"), 31, 31, 32],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x1 to xfn_hy03f (stores through parameter)"
        ],
        [
            "a64-neg-r191h-low3-y07-wr-othervec",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_hy07h",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_hy07h"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 7, 0],
                            [sym("movz"), 1, 7, 0],
                            [sym("adr-lbl-add"), 2, "xstr_7", 2],
                            [sym("bl"), "xfn_hy07f"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_hy07f",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_hy07f"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stp-off"), 19, 20, 31, 0],
                            [sym("stp-off"), 21, 22, 31, 2],
                            [sym("mov-rr"), 19, 0],
                            [sym("mov-rr"), 20, 1],
                            [sym("mov-rr"), 21, 2],
                            [sym("sub-i"), 0, 19, 5],
                            [sym("bl"), "rt_w1d_vec_writable"],
                            [sym("cbz"), 0, ".Lno"],
                            [sym("add-i"), 22, 19, 11],
                            [sym("sub-i"), 0, 20, 5],
                            [sym("bl"), "rt_w1d_vec_writable"],
                            [sym("cbz"), 0, ".Lno"],
                            [sym("ldur-x"), 9, 20, 3],
                            [sym("cmp-r"), 21, 9],
                            [sym("bcond"), "cs", ".Lno"],
                            [sym("movz"), 11, 7, 0],
                            [sym("str-rx"), 11, 22, 21, 1],
                            [sym("lbl"), ".Lno"],
                            [sym("ldp-off"), 19, 20, 31, 0],
                            [sym("ldp-off"), 21, 22, 31, 2],
                            [sym("add-i"), 31, 31, 32],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x2 to xfn_hy07f (stores through parameter)"
        ],
        [
            "a64-neg-r191h-low3-y09-pay-step",
            True,
            xav_a64_r191h_v2_str_dump("xfn_hy09", "hello", [
                [sym("lbl"), "xfn_hy09"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("adr-lbl-add"), 0, "xstr_0", 2],
                [sym("add-i"), 0, 0, 14],
                [sym("add-i"), 0, 0, 100],
                [sym("cmp-i"), 1, 5],
                [sym("bcond"), "cs", ".Le"],
                [sym("ldr-rb"), 3, 0, 1, 0],
                [sym("movz"), 5, 7, 0],
                [sym("stur-x"), 5, 3, 0],
                [sym("lbl"), ".Le"],
                [sym("movz"), 0, 7, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "forbidden store through static code/data label address x3"
        ]
    ]

# Negative AArch64 fixtures (R191i/R191j/R191k): pin R509 MED-2 (`movk` hw=0 clearing `nt5`), 3 LOW-1 meta-step guards
# (alu2 `t6`, `ldur-x` reload, `ldp-off` reload), 4 MED-1 store-through-param regressions, 2 `.Ltm` soundness pins, and
# the R536 `393`-join / `.Ltm` soundness pins (appended via `xav-a64-neg-r536-cases`).
def xav_a64_neg_r191i_cases() -> list[Any]:
    x1_caller = [
        [sym("lbl"), "xfn_ih"],
        [sym("stp-pre"), 29, 30, 31, -2],
        [sym("mov-rr"), 29, 31],
        [sym("str-x"), 31, 28, 224],
        [sym("bl"), "xfn_ig"],
        [sym("ldp-off"), 17, 16, 28, 27],
        [sym("cmp-r"), 16, 29],
        [sym("movz"), 16, 7, 0],
        [sym("ccmp-i"), 17, 1, 4, "eq"],
        [sym("csel"), 1, 1, 16, "gt"],
        [sym("and-bm"), 9, 1, 0, 2],
        [sym("cmp-i"), 9, 5],
        [sym("bcond"), "ne", ".Lskip"],
        [sym("movz"), 5, 7, 0],
        [sym("stur-x"), 5, 1, 3],
        [sym("lbl"), ".Lskip"],
        [sym("movz"), 0, 7, 0],
        [sym("mov-rr"), 31, 29],
        [sym("ldp-post"), 29, 30, 31, 2],
        [sym("ret")]
    ]
    wr_caller = [
        [sym("lbl"), "xfn_iwh"],
        [sym("stp-pre"), 29, 30, 31, -2],
        [sym("mov-rr"), 29, 31],
        [sym("movz"), 0, 7, 0],
        [sym("adr-lbl-add"), 1, "xstr_7", 2],
        [sym("bl"), "xfn_iwf"],
        [sym("movz"), 0, 7, 0],
        [sym("mov-rr"), 31, 29],
        [sym("ldp-post"), 29, 30, 31, 2],
        [sym("ret")]
    ]
    ltm_sink = [
        [sym("lbl"), "xfn_jws"],
        [sym("movz"), 5, 7, 0],
        [sym("stur-x"), 5, 0, 3],
        [sym("movz"), 0, 7, 0],
        [sym("ret")]
    ]
    return append(
        [
            [
                "a64-neg-r191i-med2-x1-movk-tag5",
                True,
                [
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    [
                        ["xfn_ih", 0, 32, True, x1_caller],
                        [
                            "xfn_ig",
                            0,
                            32,
                            True,
                            [
                                [sym("lbl"), "xfn_ig"],
                                [sym("adr-lbl-add"), 1, "xstr_7", 2],
                                [sym("movk"), 1, 5, 0],
                                [sym("movz"), 0, 7, 0],
                                [sym("movz"), 2, 7, 0],
                                [sym("movz"), 3, 7, 0],
                                [sym("movz"), 4, 7, 0],
                                [sym("movz"), 5, 7, 0],
                                [sym("movz"), 6, 7, 0],
                                [sym("movz"), 7, 7, 0],
                                [sym("movz"), 16, 8, 0],
                                [sym("str-x"), 16, 28, 216],
                                [sym("str-x"), 29, 28, 224],
                                [sym("ret")]
                            ]
                        ]
                    ]
                ],
                "forbidden store through static code/data label address x1"
            ],
            [
                "a64-neg-r191i-med2-x0-movk-tag5",
                True,
                [
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    [
                        [
                            "xfn_ih0",
                            0,
                            32,
                            True,
                            [
                                [sym("lbl"), "xfn_ih0"],
                                [sym("stp-pre"), 29, 30, 31, -2],
                                [sym("mov-rr"), 29, 31],
                                [sym("bl"), "xfn_ig0"],
                                [sym("and-bm"), 9, 0, 0, 2],
                                [sym("cmp-i"), 9, 5],
                                [sym("bcond"), "ne", ".Lskip"],
                                [sym("movz"), 5, 7, 0],
                                [sym("stur-x"), 5, 0, 3],
                                [sym("lbl"), ".Lskip"],
                                [sym("movz"), 0, 7, 0],
                                [sym("mov-rr"), 31, 29],
                                [sym("ldp-post"), 29, 30, 31, 2],
                                [sym("ret")]
                            ]
                        ],
                        [
                            "xfn_ig0",
                            0,
                            32,
                            True,
                            [
                                [sym("lbl"), "xfn_ig0"],
                                [sym("adr-lbl-add"), 0, "xstr_7", 2],
                                [sym("movk"), 0, 5, 0],
                                [sym("ret")]
                            ]
                        ]
                    ]
                ],
                "forbidden store through static code/data label address x0"
            ],
            [
                "a64-neg-r191i-low1-alu2-t6",
                True,
                [
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    [
                        ["xfn_ih", 0, 32, True, x1_caller],
                        [
                            "xfn_ig",
                            0,
                            32,
                            True,
                            [
                                [sym("lbl"), "xfn_ig"],
                                [sym("movz"), 0, 7, 0],
                                [sym("adr-lbl"), 1, "xfn_ig"],
                                [sym("adr-lbl-add"), 9, "xstr_7", 5],
                                [sym("orr-r"), 1, 9, 31],
                                [sym("movz"), 2, 7, 0],
                                [sym("movz"), 3, 7, 0],
                                [sym("movz"), 4, 7, 0],
                                [sym("movz"), 5, 7, 0],
                                [sym("movz"), 6, 7, 0],
                                [sym("movz"), 7, 7, 0],
                                [sym("movz"), 16, 8, 0],
                                [sym("str-x"), 16, 28, 216],
                                [sym("str-x"), 29, 28, 224],
                                [sym("ret")]
                            ]
                        ]
                    ]
                ],
                "forbidden store through static code/data label address x1"
            ],
            [
                "a64-neg-r191i-low1-ldx-reload",
                True,
                [
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    [
                        ["xfn_ih", 0, 32, True, x1_caller],
                        [
                            "xfn_ig",
                            0,
                            32,
                            True,
                            [
                                [sym("lbl"), "xfn_ig"],
                                [sym("stp-pre"), 29, 30, 31, -2],
                                [sym("mov-rr"), 29, 31],
                                [sym("sub-i"), 31, 31, 16],
                                [sym("adr-lbl-add"), 9, "xstr_7", 5],
                                [sym("stur-x"), 9, 31, 0],
                                [sym("adr-lbl"), 1, "xfn_ig"],
                                [sym("ldur-x"), 1, 31, 0],
                                [sym("add-i"), 31, 31, 16],
                                [sym("ldp-post"), 29, 30, 31, 2],
                                [sym("movz"), 0, 7, 0],
                                [sym("movz"), 2, 7, 0],
                                [sym("movz"), 3, 7, 0],
                                [sym("movz"), 4, 7, 0],
                                [sym("movz"), 5, 7, 0],
                                [sym("movz"), 6, 7, 0],
                                [sym("movz"), 7, 7, 0],
                                [sym("movz"), 16, 8, 0],
                                [sym("str-x"), 16, 28, 216],
                                [sym("str-x"), 29, 28, 224],
                                [sym("ret")]
                            ]
                        ]
                    ]
                ],
                "forbidden store through static code/data label address x1"
            ],
            [
                "a64-neg-r191i-low1-ldp-reload",
                True,
                [
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    [
                        ["xfn_ih", 0, 32, True, x1_caller],
                        [
                            "xfn_ig",
                            0,
                            32,
                            True,
                            [
                                [sym("lbl"), "xfn_ig"],
                                [sym("stp-pre"), 29, 30, 31, -2],
                                [sym("mov-rr"), 29, 31],
                                [sym("sub-i"), 31, 31, 16],
                                [sym("adr-lbl-add"), 9, "xstr_7", 5],
                                [sym("stp-off"), 9, 9, 31, 0],
                                [sym("adr-lbl"), 1, "xfn_ig"],
                                [sym("ldp-off"), 1, 2, 31, 0],
                                [sym("add-i"), 31, 31, 16],
                                [sym("ldp-post"), 29, 30, 31, 2],
                                [sym("movz"), 0, 7, 0],
                                [sym("movz"), 2, 7, 0],
                                [sym("movz"), 3, 7, 0],
                                [sym("movz"), 4, 7, 0],
                                [sym("movz"), 5, 7, 0],
                                [sym("movz"), 6, 7, 0],
                                [sym("movz"), 7, 7, 0],
                                [sym("movz"), 16, 8, 0],
                                [sym("str-x"), 16, 28, 216],
                                [sym("str-x"), 29, 28, 224],
                                [sym("ret")]
                            ]
                        ]
                    ]
                ],
                "forbidden store through static code/data label address x1"
            ],
            [
                "a64-neg-r191i-med1-wr-keyed-len",
                True,
                [
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    [
                        ["xfn_iwh", 0, 32, True, wr_caller],
                        [
                            "xfn_iwf",
                            0,
                            32,
                            True,
                            [
                                [sym("lbl"), "xfn_iwf"],
                                [sym("stp-pre"), 29, 30, 31, -2],
                                [sym("mov-rr"), 29, 31],
                                [sym("sub-i"), 31, 31, 32],
                                [sym("stp-off"), 19, 20, 31, 0],
                                [sym("mov-rr"), 19, 0],
                                [sym("mov-rr"), 20, 1],
                                [sym("sub-i"), 0, 19, 5],
                                [sym("bl"), "rt_w1d_vec_writable"],
                                [sym("cbz"), 0, ".Lno"],
                                [sym("ldur-x"), 9, 19, 3],
                                [sym("add-i"), 9, 9, 100],
                                [sym("cmp-r"), 20, 9],
                                [sym("bcond"), "cs", ".Lno"],
                                [sym("add-i"), 10, 19, 11],
                                [sym("movz"), 11, 7, 0],
                                [sym("str-rx"), 11, 10, 20, 1],
                                [sym("lbl"), ".Lno"],
                                [sym("ldp-off"), 19, 20, 31, 0],
                                [sym("add-i"), 31, 31, 32],
                                [sym("movz"), 0, 7, 0],
                                [sym("mov-rr"), 31, 29],
                                [sym("ldp-post"), 29, 30, 31, 2],
                                [sym("ret")]
                            ]
                        ]
                    ]
                ],
                "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
            ],
            [
                "a64-neg-r191i-med1-wr-lsl-bytelen",
                True,
                [
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    [
                        ["xfn_iwh", 0, 32, True, wr_caller],
                        [
                            "xfn_iwf",
                            0,
                            32,
                            True,
                            [
                                [sym("lbl"), "xfn_iwf"],
                                [sym("stp-pre"), 29, 30, 31, -2],
                                [sym("mov-rr"), 29, 31],
                                [sym("sub-i"), 31, 31, 32],
                                [sym("stp-off"), 19, 20, 31, 0],
                                [sym("mov-rr"), 19, 0],
                                [sym("mov-rr"), 20, 1],
                                [sym("sub-i"), 0, 19, 5],
                                [sym("bl"), "rt_w1d_vec_writable"],
                                [sym("cbz"), 0, ".Lno"],
                                [sym("ldur-x"), 9, 19, 3],
                                [sym("ubfm"), 12, 9, 61, 60],
                                [sym("cmp-r-lsl"), 20, 12, 3],
                                [sym("bcond"), "cs", ".Lno"],
                                [sym("add-i"), 10, 19, 11],
                                [sym("movz"), 11, 7, 0],
                                [sym("str-rx"), 11, 10, 20, 0],
                                [sym("lbl"), ".Lno"],
                                [sym("ldp-off"), 19, 20, 31, 0],
                                [sym("add-i"), 31, 31, 32],
                                [sym("movz"), 0, 7, 0],
                                [sym("mov-rr"), 31, 29],
                                [sym("ldp-post"), 29, 30, 31, 2],
                                [sym("ret")]
                            ]
                        ]
                    ]
                ],
                "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
            ],
            [
                "a64-neg-r191i-med1-wr-ubfm-twice",
                True,
                [
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    [
                        ["xfn_iwh", 0, 32, True, wr_caller],
                        [
                            "xfn_iwf",
                            0,
                            32,
                            True,
                            [
                                [sym("lbl"), "xfn_iwf"],
                                [sym("stp-pre"), 29, 30, 31, -2],
                                [sym("mov-rr"), 29, 31],
                                [sym("sub-i"), 31, 31, 32],
                                [sym("stp-off"), 19, 20, 31, 0],
                                [sym("mov-rr"), 19, 0],
                                [sym("mov-rr"), 20, 1],
                                [sym("sub-i"), 0, 19, 5],
                                [sym("bl"), "rt_w1d_vec_writable"],
                                [sym("cbz"), 0, ".Lno"],
                                [sym("ldur-x"), 9, 19, 3],
                                [sym("ubfm"), 12, 9, 61, 60],
                                [sym("ubfm"), 13, 12, 61, 60],
                                [sym("cmp-r"), 20, 13],
                                [sym("bcond"), "cs", ".Lno"],
                                [sym("add-i"), 10, 19, 11],
                                [sym("movz"), 11, 7, 0],
                                [sym("str-rx"), 11, 10, 20, 0],
                                [sym("lbl"), ".Lno"],
                                [sym("ldp-off"), 19, 20, 31, 0],
                                [sym("add-i"), 31, 31, 32],
                                [sym("movz"), 0, 7, 0],
                                [sym("mov-rr"), 31, 29],
                                [sym("ldp-post"), 29, 30, 31, 2],
                                [sym("ret")]
                            ]
                        ]
                    ]
                ],
                "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
            ],
            [
                "a64-neg-r191i-med1-wr-strq-elem",
                True,
                [
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    [
                        ["xfn_iwh", 0, 32, True, wr_caller],
                        [
                            "xfn_iwf",
                            0,
                            32,
                            True,
                            [
                                [sym("lbl"), "xfn_iwf"],
                                [sym("stp-pre"), 29, 30, 31, -2],
                                [sym("mov-rr"), 29, 31],
                                [sym("sub-i"), 31, 31, 32],
                                [sym("stp-off"), 19, 20, 31, 0],
                                [sym("mov-rr"), 19, 0],
                                [sym("mov-rr"), 20, 1],
                                [sym("sub-i"), 0, 19, 5],
                                [sym("bl"), "rt_w1d_vec_writable"],
                                [sym("cbz"), 0, ".Lno"],
                                [sym("ldur-x"), 9, 19, 3],
                                [sym("cmp-r"), 20, 9],
                                [sym("bcond"), "cs", ".Lno"],
                                [sym("add-i"), 10, 19, 11],
                                [sym("ldur-q"), 0, 31, 0],
                                [sym("str-rq"), 0, 10, 20, 1],
                                [sym("lbl"), ".Lno"],
                                [sym("ldp-off"), 19, 20, 31, 0],
                                [sym("add-i"), 31, 31, 32],
                                [sym("movz"), 0, 7, 0],
                                [sym("mov-rr"), 31, 29],
                                [sym("ldp-post"), 29, 30, 31, 2],
                                [sym("ret")]
                            ]
                        ]
                    ]
                ],
                "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
            ],
            [
                "a64-neg-r191j-o2-ltm-two-errk",
                True,
                [
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    [
                        [
                            "xfn_j1c",
                            0,
                            32,
                            True,
                            [
                                [sym("lbl"), "xfn_j1c"],
                                [sym("stp-pre"), 29, 30, 31, -2],
                                [sym("mov-rr"), 29, 31],
                                [sym("str-x"), 31, 28, 224],
                                [sym("bl"), "xfn_j1g"],
                                [sym("ldp-off"), 17, 16, 28, 27],
                                [sym("cmp-r"), 16, 29],
                                [sym("movz"), 16, 7, 0],
                                [sym("ccmp-i"), 17, 1, 4, "eq"],
                                [sym("csel"), 1, 1, 16, "gt"],
                                [sym("movz"), 16, 12112, 0],
                                [sym("movk"), 16, 341, 1],
                                [sym("cmp-r"), 0, 16],
                                [sym("bcond"), "ne", ".Lskip"],
                                [sym("mov-rr"), 0, 1],
                                [sym("bl"), "xfn_jws"],
                                [sym("lbl"), ".Lskip"],
                                [sym("movz"), 0, 7, 0],
                                [sym("mov-rr"), 31, 29],
                                [sym("ldp-post"), 29, 30, 31, 2],
                                [sym("ret")]
                            ]
                        ],
                        [
                            "xfn_j1g",
                            0,
                            32,
                            True,
                            [
                                [sym("lbl"), "xfn_j1g"],
                                [sym("stp-pre"), 29, 30, 31, -2],
                                [sym("mov-rr"), 29, 31],
                                [sym("cbz"), 0, ".Le2"],
                                [sym("cmp-i"), 0, 8],
                                [sym("bcond"), "eq", ".Lok"],
                                [sym("movz"), 0, 12104, 0],
                                [sym("movk"), 0, 341, 1],
                                [sym("adr-lbl-add"), 1, "xstr_7", 2],
                                [sym("b"), ".Ltm"],
                                [sym("lbl"), ".Le2"],
                                [sym("movz"), 0, 12112, 0],
                                [sym("movk"), 0, 341, 1],
                                [sym("adr-lbl-add"), 1, "xstr_7", 2],
                                [sym("b"), ".Ltm"],
                                [sym("lbl"), ".Lok"],
                                [sym("movz"), 0, 12096, 0],
                                [sym("movk"), 0, 341, 1],
                                [sym("movz"), 1, 7, 0],
                                [sym("lbl"), ".Ltm"],
                                [sym("movz"), 16, 2, 0],
                                [sym("str-x"), 16, 28, 216],
                                [sym("ldr-x"), 16, 29, 0],
                                [sym("str-x"), 16, 28, 224],
                                [sym("mov-rr"), 31, 29],
                                [sym("ldp-post"), 29, 30, 31, 2],
                                [sym("ret")]
                            ]
                        ],
                        ["xfn_jws", 0, 32, True, ltm_sink]
                    ]
                ],
                "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
            ],
            [
                "a64-neg-r191j-o2-ltm-x1-reclobber",
                True,
                [
                    sym("xa-air-a64-mir-dump"),
                    "a64-test",
                    None,
                    None,
                    [
                        [
                            "xfn_j2c",
                            0,
                            32,
                            True,
                            [
                                [sym("lbl"), "xfn_j2c"],
                                [sym("stp-pre"), 29, 30, 31, -2],
                                [sym("mov-rr"), 29, 31],
                                [sym("str-x"), 31, 28, 224],
                                [sym("bl"), "xfn_j2g"],
                                [sym("ldp-off"), 17, 16, 28, 27],
                                [sym("cmp-r"), 16, 29],
                                [sym("movz"), 16, 7, 0],
                                [sym("ccmp-i"), 17, 1, 4, "eq"],
                                [sym("csel"), 1, 1, 16, "gt"],
                                [sym("movz"), 16, 12096, 0],
                                [sym("movk"), 16, 341, 1],
                                [sym("cmp-r"), 0, 16],
                                [sym("bcond"), "ne", ".Lskip"],
                                [sym("mov-rr"), 0, 1],
                                [sym("bl"), "xfn_jws"],
                                [sym("lbl"), ".Lskip"],
                                [sym("movz"), 0, 7, 0],
                                [sym("mov-rr"), 31, 29],
                                [sym("ldp-post"), 29, 30, 31, 2],
                                [sym("ret")]
                            ]
                        ],
                        [
                            "xfn_j2g",
                            0,
                            32,
                            True,
                            [
                                [sym("lbl"), "xfn_j2g"],
                                [sym("stp-pre"), 29, 30, 31, -2],
                                [sym("mov-rr"), 29, 31],
                                [sym("cbz"), 0, ".Lok"],
                                [sym("movz"), 0, 12104, 0],
                                [sym("movk"), 0, 341, 1],
                                [sym("adr-lbl-add"), 1, "xstr_7", 2],
                                [sym("b"), ".Ltm"],
                                [sym("lbl"), ".Lok"],
                                [sym("movz"), 0, 12096, 0],
                                [sym("movk"), 0, 341, 1],
                                [sym("movz"), 1, 7, 0],
                                [sym("lbl"), ".Ltm"],
                                [sym("adr-lbl-add"), 1, "xstr_7", 2],
                                [sym("movz"), 16, 2, 0],
                                [sym("str-x"), 16, 28, 216],
                                [sym("ldr-x"), 16, 29, 0],
                                [sym("str-x"), 16, 28, 224],
                                [sym("mov-rr"), 31, 29],
                                [sym("ldp-post"), 29, 30, 31, 2],
                                [sym("ret")]
                            ]
                        ],
                        ["xfn_jws", 0, 32, True, ltm_sink]
                    ]
                ],
                "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
            ]
        ],
        append(xav_a64_neg_r536_cases(ltm_sink), xav_a64_neg_r672_sip_cases())
    )

# Negative AArch64 fixtures (R536): pin `393` join disagreement, `.Ltm` x0/x1 rewrites, Err1/Ok/Err2 order, and `390`.
def xav_a64_neg_r536_cases(ltm_sink: list[Any]) -> list[Any]:
    return [
        [
            "a64-neg-r536-dr-mismatch-join",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_k6c",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_k6c"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 1, 0],
                            [sym("movz"), 2, 1, 0],
                            [sym("bl"), "xfn_k6g"],
                            [sym("bl"), "xfn_jws"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_k6g",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_k6g"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("cbz"), 2, ".Lq"],
                            [sym("cbz"), 0, ".Lpb"],
                            [sym("movz"), 0, 12104, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("adr-lbl-add"), 9, "xstr_7", 2],
                            [sym("b"), ".Lj0"],
                            [sym("lbl"), ".Lpb"],
                            [sym("movz"), 0, 12096, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("movz"), 9, 7, 0],
                            [sym("lbl"), ".Lj0"],
                            [sym("movz"), 1, 12112, 0],
                            [sym("movk"), 1, 341, 1],
                            [sym("b"), ".Lj2"],
                            [sym("lbl"), ".Lq"],
                            [sym("cbz"), 0, ".Lqb"],
                            [sym("movz"), 1, 12104, 0],
                            [sym("movk"), 1, 341, 1],
                            [sym("adr-lbl-add"), 9, "xstr_7", 2],
                            [sym("b"), ".Lj1"],
                            [sym("lbl"), ".Lqb"],
                            [sym("movz"), 9, 7, 0],
                            [sym("lbl"), ".Lj1"],
                            [sym("b"), ".Lj2"],
                            [sym("lbl"), ".Lj2"],
                            [sym("movz"), 16, 12112, 0],
                            [sym("movk"), 16, 341, 1],
                            [sym("cmp-r"), 1, 16],
                            [sym("bcond"), "ne", ".Lout"],
                            [sym("mov-rr"), 0, 9],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Lout"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_jws", 0, 32, True, ltm_sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        [
            "a64-neg-r536-ltm-x0-rewrite",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_k7c",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_k7c"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_k7g"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("movz"), 16, 12112, 0],
                            [sym("movk"), 16, 341, 1],
                            [sym("cmp-r"), 0, 16],
                            [sym("bcond"), "ne", ".Lskip"],
                            [sym("mov-rr"), 0, 1],
                            [sym("bl"), "xfn_jws"],
                            [sym("lbl"), ".Lskip"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_k7g",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_k7g"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stur-x"), 21, 29, -16],
                            [sym("cbz"), 0, ".Le2"],
                            [sym("cmp-i"), 0, 8],
                            [sym("bcond"), "eq", ".Lok"],
                            [sym("movz"), 0, 12104, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("mov-rr"), 21, 1],
                            [sym("b"), ".Ltm"],
                            [sym("lbl"), ".Le2"],
                            [sym("movz"), 0, 12104, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("b"), ".Ltm"],
                            [sym("lbl"), ".Lok"],
                            [sym("movz"), 0, 12096, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("movz"), 1, 7, 0],
                            [sym("lbl"), ".Ltm"],
                            [sym("add-i"), 0, 0, 8],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("ldur-x"), 21, 29, -16],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_jws", 0, 32, True, ltm_sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        [
            "a64-neg-r536-ltm-x1-rewrite-x9-kept",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_k8c",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_k8c"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_k8g"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("movz"), 16, 12096, 0],
                            [sym("movk"), 16, 341, 1],
                            [sym("cmp-r"), 0, 16],
                            [sym("bcond"), "ne", ".Lskip"],
                            [sym("mov-rr"), 0, 1],
                            [sym("bl"), "xfn_jws"],
                            [sym("lbl"), ".Lskip"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_k8g",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_k8g"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stur-x"), 21, 29, -16],
                            [sym("cbz"), 0, ".Le2"],
                            [sym("cmp-i"), 0, 8],
                            [sym("bcond"), "eq", ".Lok"],
                            [sym("movz"), 0, 12104, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("mov-rr"), 9, 1],
                            [sym("b"), ".Ltm"],
                            [sym("lbl"), ".Le2"],
                            [sym("movz"), 0, 12104, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("b"), ".Ltm"],
                            [sym("lbl"), ".Lok"],
                            [sym("movz"), 0, 12096, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("movz"), 1, 7, 0],
                            [sym("lbl"), ".Ltm"],
                            [sym("adr-lbl"), 1, "xstr_7"],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("ldur-x"), 21, 29, -16],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_jws", 0, 32, True, ltm_sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        [
            "a64-neg-r536-ltm-order-e1-ok-e2",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_k9c",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_k9c"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_k9g"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("movz"), 16, 12112, 0],
                            [sym("movk"), 16, 341, 1],
                            [sym("cmp-r"), 0, 16],
                            [sym("bcond"), "ne", ".Lskip"],
                            [sym("mov-rr"), 0, 1],
                            [sym("bl"), "xfn_jws"],
                            [sym("lbl"), ".Lskip"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_k9g",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_k9g"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("cbz"), 0, ".Lok"],
                            [sym("cmp-i"), 0, 8],
                            [sym("bcond"), "eq", ".Le2"],
                            [sym("movz"), 0, 12104, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("b"), ".Ltm"],
                            [sym("lbl"), ".Lok"],
                            [sym("movz"), 0, 12096, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("movz"), 1, 7, 0],
                            [sym("b"), ".Ltm"],
                            [sym("lbl"), ".Le2"],
                            [sym("movz"), 0, 12112, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("b"), ".Ltm"],
                            [sym("lbl"), ".Ltm"],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_jws", 0, 32, True, ltm_sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        [
            "a64-neg-r536-movrr0-x9-with-390",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_kac",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_kac"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_kag"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("movz"), 16, 12112, 0],
                            [sym("movk"), 16, 341, 1],
                            [sym("cmp-r"), 0, 16],
                            [sym("bcond"), "ne", ".Lskip"],
                            [sym("mov-rr"), 0, 1],
                            [sym("bl"), "xfn_jws"],
                            [sym("lbl"), ".Lskip"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_kag",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_kag"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("cbz"), 0, ".Lok"],
                            [sym("movz"), 1, 12104, 0],
                            [sym("movk"), 1, 341, 1],
                            [sym("movz"), 9, 12112, 0],
                            [sym("movk"), 9, 341, 1],
                            [sym("cbz"), 2, ".Lsw"],
                            [sym("movz"), 3, 7, 0],
                            [sym("lbl"), ".Lsw"],
                            [sym("mov-rr"), 0, 9],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("b"), ".Ltm"],
                            [sym("lbl"), ".Lok"],
                            [sym("movz"), 0, 12096, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("movz"), 1, 7, 0],
                            [sym("lbl"), ".Ltm"],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_jws", 0, 32, True, ltm_sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        [
            "a64-neg-r581-disc-clobber-no-copy",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r581nc",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r581nc"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_r581ng"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("mov-rr"), 0, 1],
                            [sym("movz"), 16, 12096, 0],
                            [sym("movk"), 16, 341, 1],
                            [sym("cmp-r"), 2, 16],
                            [sym("bcond"), "ne", ".Lskip"],
                            [sym("bl"), "xfn_jws"],
                            [sym("lbl"), ".Lskip"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_r581ng",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r581ng"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("cbz"), 0, ".Lok"],
                            [sym("movz"), 0, 12104, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("b"), ".Ltm"],
                            [sym("lbl"), ".Lok"],
                            [sym("movz"), 0, 12096, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("movz"), 1, 7, 0],
                            [sym("lbl"), ".Ltm"],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_jws", 0, 32, True, ltm_sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        [
            "a64-neg-r581-paired-csel-diff-cc",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r581dc",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r581dc"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stur-x"), 21, 29, -16],
                            [sym("adr-lbl-add"), 2, "xstr_7", 2],
                            [sym("cmp-i"), 0, 8],
                            [sym("movz"), 3, 12096, 0],
                            [sym("movk"), 3, 341, 1],
                            [sym("movz"), 4, 12104, 0],
                            [sym("movk"), 4, 341, 1],
                            [sym("csel"), 3, 3, 4, "ne"],
                            [sym("csel"), 21, 0, 2, "eq"],
                            [sym("movz"), 16, 12096, 0],
                            [sym("movk"), 16, 341, 1],
                            [sym("cmp-r"), 3, 16],
                            [sym("bcond"), "ne", ".Lskip"],
                            [sym("mov-rr"), 0, 21],
                            [sym("bl"), "xfn_jws"],
                            [sym("lbl"), ".Lskip"],
                            [sym("movz"), 0, 7, 0],
                            [sym("ldur-x"), 21, 29, -16],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_jws", 0, 32, True, ltm_sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        [
            "a64-neg-r581-paired-csel-same-k",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r581sk",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r581sk"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stur-x"), 21, 29, -16],
                            [sym("adr-lbl-add"), 2, "xstr_7", 2],
                            [sym("cmp-i"), 0, 8],
                            [sym("movz"), 3, 12104, 0],
                            [sym("movk"), 3, 341, 1],
                            [sym("movz"), 4, 12104, 0],
                            [sym("movk"), 4, 341, 1],
                            [sym("csel"), 3, 3, 4, "ne"],
                            [sym("csel"), 21, 0, 2, "ne"],
                            [sym("movz"), 16, 12096, 0],
                            [sym("movk"), 16, 341, 1],
                            [sym("cmp-r"), 3, 16],
                            [sym("bcond"), "ne", ".Lskip"],
                            [sym("mov-rr"), 0, 21],
                            [sym("bl"), "xfn_jws"],
                            [sym("lbl"), ".Lskip"],
                            [sym("movz"), 0, 7, 0],
                            [sym("ldur-x"), 21, 29, -16],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_jws", 0, 32, True, ltm_sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ]
    ]

# R672 negative SIP fixtures: high TC slot `TCB+768` (`k=32`) exact pass-through.
# local
def xav_a64_neg_r672_sip_cases() -> list[Any]:
    return [
        [
            "a64-neg-r672-hi-tc-slot-exact",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r672tcnc",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r672tcnc"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("str-x"), 1, 28, 768],
                            [sym("bl"), "xfn_r672tcng"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_r672tcng",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r672tcng"],
                            [sym("ldr-x"), 2, 28, 768],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 2, 3],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "xfn_r672tcnc@5: forbidden static code/data label address passed in tc to xfn_r672tcng"
        ],
        [
            "a64-neg-rt-err-i64-msg-returns",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_imsg",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_imsg"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("movz"), 0, 0, 0],
                            [sym("bl"), "rt_err_i64_msg"],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 1, 3],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "non-user-callable runtime routine: rt_err_i64_msg"
        ],
        [
            "a64-neg-slice-off3-keeps-taint",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_slc3c",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_slc3c"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("bl"), "xfn_slc3g"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_slc3g",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_slc3g"],
                            [sym("and-bm"), 1, 0, 0, 2],
                            [sym("cmp-i"), 1, 5],
                            [sym("bcond"), "ne", ".Le"],
                            [sym("ldur-x"), 1, 0, -5],
                            [sym("and-bm"), 1, 1, 61, 4],
                            [sym("cmp-i"), 1, 200],
                            [sym("bcond"), "ne", ".Le"],
                            [sym("ldur-x"), 2, 0, 3],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 2, 3],
                            [sym("lbl"), ".Le"],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            "xfn_slc3c@4: forbidden static code/data label address passed in x0 to xfn_slc3g (stores through parameter)"
        ]
    ]

# Positive AArch64 fixtures (R191h/R191i/R191j): add-i bound tightening, `movk hw=1` controls, and `-O2` `.Ltm` MV epilogue.
def xav_a64_r191h_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-f64v-off3-len",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_fv3c",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_fv3c"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("bl"), "xfn_fv3g"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_fv3g",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_fv3g"],
                            [sym("and-bm"), 1, 0, 0, 2],
                            [sym("cmp-i"), 1, 5],
                            [sym("bcond"), "ne", ".Le"],
                            [sym("ldur-x"), 1, 0, -5],
                            [sym("and-bm"), 1, 1, 61, 4],
                            [sym("cmp-i"), 1, 56],
                            [sym("bcond"), "ne", ".Le"],
                            [sym("ldur-x"), 2, 0, 3],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 2, 3],
                            [sym("lbl"), ".Le"],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r191h-med1-distinct-src",
            True,
            xav_a64_r191h_v2_str_dump("xfn_hp1", "hello", [
                [sym("lbl"), "xfn_hp1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("adr-lbl-add"), 0, "xstr_0", 2],
                [sym("add-i"), 0, 0, 14],
                [sym("and-bm"), 1, 1, 0, 7],
                [sym("add-i"), 3, 1, 2],
                [sym("cmp-i"), 3, 5],
                [sym("bcond"), "cs", ".Le"],
                [sym("ldr-rb"), 2, 0, 1, 0],
                [sym("movz"), 5, 7, 0],
                [sym("stur-x"), 5, 2, 0],
                [sym("lbl"), ".Le"],
                [sym("movz"), 0, 7, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        [
            "a64-pos-r191i-med2-x1-movk-hi16",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_ip1h",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_ip1h"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_ip1g"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("and-bm"), 9, 1, 0, 2],
                            [sym("cmp-i"), 9, 5],
                            [sym("bcond"), "ne", ".Lskip"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 1, 3],
                            [sym("lbl"), ".Lskip"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_ip1g",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_ip1g"],
                            [sym("adr-lbl"), 1, "xfn_ip1g"],
                            [sym("movk"), 1, 5, 1],
                            [sym("movz"), 0, 7, 0],
                            [sym("movz"), 2, 7, 0],
                            [sym("movz"), 3, 7, 0],
                            [sym("movz"), 4, 7, 0],
                            [sym("movz"), 5, 7, 0],
                            [sym("movz"), 6, 7, 0],
                            [sym("movz"), 7, 7, 0],
                            [sym("movz"), 16, 8, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("str-x"), 29, 28, 224],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r191i-med2-x0-movk-hi16",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_ip0h",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_ip0h"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("bl"), "xfn_ip0g"],
                            [sym("and-bm"), 9, 0, 0, 2],
                            [sym("cmp-i"), 9, 5],
                            [sym("bcond"), "ne", ".Lskip"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, 3],
                            [sym("lbl"), ".Lskip"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_ip0g",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_ip0g"],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("movk"), 0, 5, 1],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r191j-o2-ltm-disc-clear",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_jp1c",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_jp1c"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_jp1g"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("movz"), 16, 12096, 0],
                            [sym("movk"), 16, 341, 1],
                            [sym("cmp-r"), 0, 16],
                            [sym("bcond"), "ne", ".Lskip"],
                            [sym("mov-rr"), 0, 1],
                            [sym("bl"), "xfn_jp1s"],
                            [sym("lbl"), ".Lskip"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_jp1g",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_jp1g"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stur-x"), 21, 29, -16],
                            [sym("cbz"), 0, ".Le2"],
                            [sym("cmp-i"), 0, 8],
                            [sym("bcond"), "eq", ".Lok"],
                            [sym("movz"), 0, 12104, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("mov-rr"), 21, 1],
                            [sym("b"), ".Ltm"],
                            [sym("lbl"), ".Le2"],
                            [sym("movz"), 0, 12104, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("b"), ".Ltm"],
                            [sym("lbl"), ".Lok"],
                            [sym("movz"), 0, 12096, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("movz"), 1, 7, 0],
                            [sym("lbl"), ".Ltm"],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("ldur-x"), 21, 29, -16],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_jp1s",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_jp1s"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, 3],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r191j-o2-ltm-movrr01",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_jp2c",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_jp2c"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_jp2g"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("movz"), 16, 12096, 0],
                            [sym("movk"), 16, 341, 1],
                            [sym("cmp-r"), 0, 16],
                            [sym("bcond"), "ne", ".Lskip"],
                            [sym("mov-rr"), 0, 1],
                            [sym("bl"), "xfn_jp2s"],
                            [sym("lbl"), ".Lskip"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_jp2g",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_jp2g"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("cbz"), 0, ".Lok"],
                            [sym("movz"), 1, 12104, 0],
                            [sym("movk"), 1, 341, 1],
                            [sym("cmp-i"), 0, 8],
                            [sym("bcond"), "ne", ".Le2"],
                            [sym("adr-lbl-add"), 0, "xstr_7", 2],
                            [sym("b"), ".Lsw"],
                            [sym("lbl"), ".Le2"],
                            [sym("adr-lbl-add"), 0, "xstr_8", 2],
                            [sym("lbl"), ".Lsw"],
                            [sym("mov-rr"), 16, 0],
                            [sym("mov-rr"), 0, 1],
                            [sym("mov-rr"), 1, 16],
                            [sym("b"), ".Ltm"],
                            [sym("lbl"), ".Lok"],
                            [sym("movz"), 0, 12096, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("movz"), 1, 7, 0],
                            [sym("lbl"), ".Ltm"],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_jp2s",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_jp2s"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, 3],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r581-disc-movrr-dreg-diamond",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r581pc",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r581pc"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("cbz"), 0, ".Lalt"],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_r581pg"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("mov-rr"), 2, 0],
                            [sym("mov-rr"), 0, 1],
                            [sym("b"), ".Lj"],
                            [sym("lbl"), ".Lalt"],
                            [sym("movz"), 2, 12096, 0],
                            [sym("movk"), 2, 341, 1],
                            [sym("movz"), 0, 7, 0],
                            [sym("lbl"), ".Lj"],
                            [sym("movz"), 16, 12096, 0],
                            [sym("movk"), 16, 341, 1],
                            [sym("cmp-r"), 2, 16],
                            [sym("bcond"), "ne", ".Lskip"],
                            [sym("bl"), "xfn_r581ps"],
                            [sym("lbl"), ".Lskip"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_r581pg",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r581pg"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("cbz"), 0, ".Lok"],
                            [sym("movz"), 0, 12104, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("b"), ".Ltm"],
                            [sym("lbl"), ".Lok"],
                            [sym("movz"), 0, 12096, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("movz"), 1, 7, 0],
                            [sym("lbl"), ".Ltm"],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_r581ps",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r581ps"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, 3],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r581-paired-csel-disc",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r581qc",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r581qc"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_r581qg"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("movz"), 16, 12096, 0],
                            [sym("movk"), 16, 341, 1],
                            [sym("cmp-r"), 0, 16],
                            [sym("bcond"), "ne", ".Lskip"],
                            [sym("mov-rr"), 0, 1],
                            [sym("bl"), "xfn_r581qs"],
                            [sym("lbl"), ".Lskip"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_r581qg",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r581qg"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 32],
                            [sym("stur-x"), 19, 29, -16],
                            [sym("adr-lbl-add"), 3, "xstr_7", 2],
                            [sym("cbnz"), 2, ".Lerr"],
                            [sym("movz"), 4, 12096, 0],
                            [sym("movk"), 4, 341, 1],
                            [sym("movz"), 5, 12104, 0],
                            [sym("movk"), 5, 341, 1],
                            [sym("cmp-i"), 0, 8],
                            [sym("csel"), 4, 4, 5, "ls"],
                            [sym("csel"), 19, 1, 3, "ls"],
                            [sym("mov-rr"), 1, 4],
                            [sym("b"), ".Lj"],
                            [sym("lbl"), ".Lerr"],
                            [sym("movz"), 1, 12104, 0],
                            [sym("movk"), 1, 341, 1],
                            [sym("mov-rr"), 19, 3],
                            [sym("lbl"), ".Lj"],
                            [sym("movz"), 16, 12096, 0],
                            [sym("movk"), 16, 341, 1],
                            [sym("cmp-r"), 1, 16],
                            [sym("bcond"), "eq", ".Lok"],
                            [sym("movz"), 0, 12104, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("mov-rr"), 1, 19],
                            [sym("b"), ".Ltm"],
                            [sym("lbl"), ".Lok"],
                            [sym("movz"), 0, 12096, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("mov-rr"), 1, 19],
                            [sym("lbl"), ".Ltm"],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("ldur-x"), 19, 29, -16],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_r581qs",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r581qs"],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 0, 3],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r672-hi-tc-slot-exact",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r672tcpc",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r672tcpc"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("adr-lbl-add"), 1, "xstr_7", 2],
                            [sym("str-x"), 1, 28, 512],
                            [sym("movz"), 2, 7, 0],
                            [sym("str-x"), 2, 28, 768],
                            [sym("bl"), "xfn_r672tcpg"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_r672tcpg",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r672tcpg"],
                            [sym("ldr-x"), 2, 28, 768],
                            [sym("movz"), 5, 7, 0],
                            [sym("stur-x"), 5, 2, 3],
                            [sym("movz"), 0, 7, 0],
                            [sym("ret")]
                        ]
                    ]
                ]
            ]
        ]
    ]

