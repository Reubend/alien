# [Alien pure view (python) | 5 fns, 0 structs | 4 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d

# Execute all 29 built-in self-test suites (kernel forgeries, contracts, ADTs, modules, gaps, hardening, equiv, reader, CG,
# or-hygiene, W2 aliases/poly containers, types-audit soundness, else/or patterns, T7 types/effects, R6, typed lets, W8
# fixes, T9A unions/pid/&rest, trap model, contract guards, R29 contract-mode exploits, R32 and R34 contract/trap-model gaps,
# T9B effects & length vecs, T9C traits/impls/constrained generics, T11 exact int/num, module traits & traits v2,
# T12 singleton symbol unions & exhaustive case, polymorphic length-indexed vectors, refinement aliases,
# T15 multi-parameter traits, associated types and typed structural records,
# T18D container-element refinements and open records, T18A record/type patterns), plus the Wave-T18 `&` borrow erasure suite
# and the Wave-T21 closed-world dyn and inline-refinement suite.
# !caps: (!io !fs-ro !try)
def xan_run_self_test():
    t0 = sys_time_ns()
    p1 = xan_st_kernel_forgeries()
    p2 = xan_st_contracts()
    p3 = xan_st_rec_adt()
    p4 = xan_st_modules_laws_parity()
    p5 = xan_st_int_gaps()
    p6 = xan_st_hardening()
    p7 = xan_st_opt_equiv()
    p8 = xan_st_reader()
    p9 = xan_st_call_graph()
    p10 = xan_st_r5_or_hygiene()
    p11 = xan_st_w2_aliases_poly_containers()
    p12 = xan_st_types_audit_soundness()
    p13 = xan_st_else_or_patterns()
    p14 = xan_st_t7_types()
    p15 = xan_st_r6_soundness_and_regressions()
    p16 = xan_st_typed_lets()
    p17 = xan_st_w8_bug_fixes()
    p18 = xan_st_t9a_unions_pid_rest()
    p19 = xan_st_equiv_trap_model()
    p20 = xan_st_contract_guards()
    p21 = xan_st_r29_contract_mode()
    p22 = xan_st_r32_contract_equiv()
    p23 = xan_st_r34_contract_equiv()
    p24 = xan_st_t9b_eff_data_and_len_vecs()
    p25 = xan_st_t9c_traits_constrained_generics()
    p26 = xan_st_t11_int_num_modtraits_v2()
    p27 = xan_st_t12_sym_polyvec_refine()
    p28 = xan_st_t15_traits_records()
    p29 = xan_st_t18_container_ref_open_rec()
    p30 = xan_st_t18a_patterns()
    pt18c = xan_st_t18c_borrows()
    pt21 = xan_st_t21_dyn_refines()
    pt21a = xan_st_t21a_newtypes()
    pdeep = xan_st_deep_vc_scaling()
    pfs = (
        al_bool((not al_truthy(xan_regular_file_p("/dev/null")))) and
        al_bool((not al_truthy(xan_regular_file_p("/nonexistent_xan_reg_probe"))))
    )
    ok = (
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
                                                                                                                                    ((pfs if al_truthy(pdeep) else None) if al_truthy(pt21a) else None)
                                                                                                                                    if al_truthy(pt21)
                                                                                                                                    else None
                                                                                                                                )
                                                                                                                                if al_truthy(pt18c)
                                                                                                                                else None
                                                                                                                            )
                                                                                                                            if al_truthy(p30)
                                                                                                                            else None
                                                                                                                        )
                                                                                                                        if al_truthy(p29)
                                                                                                                        else None
                                                                                                                    )
                                                                                                                    if al_truthy(p28)
                                                                                                                    else None
                                                                                                                )
                                                                                                                if al_truthy(p27)
                                                                                                                else None
                                                                                                            )
                                                                                                            if al_truthy(p26)
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_truthy(p25)
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_truthy(p24)
                                                                                                    else None
                                                                                                )
                                                                                                if al_truthy(p23)
                                                                                                else None
                                                                                            )
                                                                                            if al_truthy(p22)
                                                                                            else None
                                                                                        )
                                                                                        if al_truthy(p21)
                                                                                        else None
                                                                                    )
                                                                                    if al_truthy(p20)
                                                                                    else None
                                                                                )
                                                                                if al_truthy(p19)
                                                                                else None
                                                                            )
                                                                            if al_truthy(p18)
                                                                            else None
                                                                        )
                                                                        if al_truthy(p17)
                                                                        else None
                                                                    )
                                                                    if al_truthy(p16)
                                                                    else None
                                                                )
                                                                if al_truthy(p15)
                                                                else None
                                                            )
                                                            if al_truthy(p14)
                                                            else None
                                                        )
                                                        if al_truthy(p13)
                                                        else None
                                                    )
                                                    if al_truthy(p12)
                                                    else None
                                                )
                                                if al_truthy(p11)
                                                else None
                                            )
                                            if al_truthy(p10)
                                            else None
                                        )
                                        if al_truthy(p9)
                                        else None
                                    )
                                    if al_truthy(p8)
                                    else None
                                )
                                if al_truthy(p7)
                                else None
                            )
                            if al_truthy(p6)
                            else None
                        )
                        if al_truthy(p5)
                        else None
                    )
                    if al_truthy(p4)
                    else None
                )
                if al_truthy(p3)
                else None
            )
            if al_truthy(p2)
            else None
        )
        if al_truthy(p1)
        else None
    )
    ms = xan_format_ms((sys_time_ns() - t0))
    print((("SELF-TEST ALL PASSED in " if al_truthy(ok) else "SELF-TEST FAILED in ") + ms + " ms"))
    if al_truthy(ok):
        return 0
    else:
        return 1

# CLI Argument Parsing & Exported Entrypoint
# Print CLI usage and summary for alien-verify.
# !caps: !io
def xan_print_help():
    print("Usage: alien-verify --file <path> [--equiv-orig <orig.aln>] [--json] [--stats] | --self-test | --help")
    print("  Pure-Alien certifying formal verifier (0 Lean, 0 Python, 0 libc).")
    print("  Checks purity, caps, types, match exhaustiveness, contracts, termination, laws &")
    print("  optimizer equivalence via an untrusted LIA/CC/poly solver gated by an independent kernel.")
    return 0

# Parse CLI flags (--file, --equiv-orig, --json, --stats, --self-test, --help) into an options map.
def xan_parse_args(args: XanStrlist, opts: dict[str, Any]) -> XanRespair:
    if (args is None):
        return cons(True, opts)
    else:
        a = head(args)
        rest = tail(args)
        if (al_equal(a, "--help") or al_equal(a, "-h")):
            return xan_parse_args(rest, map_put(opts, "help", True))
        elif al_equal(a, "--self-test"):
            return xan_parse_args(rest, map_put(opts, "self-test", True))
        elif al_equal(a, "--json"):
            return xan_parse_args(rest, map_put(opts, "json", True))
        elif al_equal(a, "--stats"):
            return xan_parse_args(rest, map_put(opts, "stats", True))
        elif al_equal(a, "--file"):
            if (rest is None):
                return cons(None, "--file requires a path")
            elif (not (al_map_get_or(opts, "file", None) is None)):
                return cons(None, "duplicate --file option")
            else:
                return xan_parse_args(tail(rest), map_put(opts, "file", head(rest)))
        elif al_equal(a, "--equiv-orig"):
            if (rest is None):
                return cons(None, "--equiv-orig requires a path")
            elif (not (al_map_get_or(opts, "equiv-orig", None) is None)):
                return cons(None, "duplicate --equiv-orig option")
            else:
                return xan_parse_args(tail(rest), map_put(opts, "equiv-orig", head(rest)))
        else:
            return xan_err_cat("unknown argument: ", a)

# Read a regular file under `xa-try`, returning `(cons t content)` or `(cons nil err-msg)`.
# local
# !caps: (!fs-ro !try)
def xan_safe_read_file(fp: str) -> XanRespair:
    rd = xa_try((lambda : read_file(fp)))
    if (vecp(rd) and al_eq(al_at(rd, 0), sym("ok"))):
        return cons(True, al_at(rd, 1))
    else:
        return cons(None, ("cannot read input file: " + fp))

# Exported CLI entrypoint dispatching help, self-test, single-file verification, and --equiv-orig equivalence modes.
# !caps: (!io !fs-ro !try)
def xa_cli_main():
    t0 = sys_time_ns()
    argv = sys_argv()
    args = (None if (argv is None) else tail(argv))
    if (args is None):
        return xan_print_help()
    else:
        pr = xan_parse_args(args, {})
        if (head(pr) is None):
            return xan_err(tail(pr))
        else:
            opts = tail(pr)
            if al_truthy(al_map_get_or(opts, "help", None)):
                return xan_print_help()
            elif al_truthy(al_map_get_or(opts, "self-test", None)):
                if (al_truthy(al_map_get_or(opts, "file", None)) or
                    al_truthy(al_map_get_or(opts, "equiv-orig", None)) or
                    al_truthy(al_map_get_or(opts, "json", None)) or
                    al_truthy(al_map_get_or(opts, "stats", None))):
                    return xan_err("--self-test cannot be combined with --file, --equiv-orig, --json, or --stats")
                else:
                    return xan_run_self_test()
            else:
                fp = al_map_get_or(opts, "file", None)
                orig_fp = al_map_get_or(opts, "equiv-orig", None)
                if (fp is None):
                    return xan_err("missing --file <path> (or --self-test)")
                elif (not al_truthy(xan_regular_file_p(fp))):
                    return xan_err(("input file not found: " + fp))
                elif ((not (orig_fp is None)) and (not al_truthy(xan_regular_file_p(orig_fp)))):
                    return xan_err(("original file not found: " + orig_fp))
                elif (not (orig_fp is None)):
                    rd_orig = xan_safe_read_file(orig_fp)
                    rd_opt = (xan_safe_read_file(fp) if al_truthy(head(rd_orig)) else rd_orig)
                    er = (xan_verify_opt_equiv(tail(rd_orig), tail(rd_opt)) if al_truthy(head(rd_opt)) else rd_opt)
                    ms = xan_format_ms((sys_time_ns() - t0))
                    if (head(er) is None):
                        if al_truthy(opts.get("json")):
                            print(("{\"ok\":false,\"stage\":\"verify-native-equiv\",\"orig\":" + xan_json_str(orig_fp) + ",\"file\":" + xan_json_str(fp) + ",\"error\":" + xan_json_str(tail(er)) + ",\"ms\":" + ms + "}"))
                            return 1
                        else:
                            return xan_err(tail(er))
                    else:
                        v = tail(er)
                        dcnt = al_at(v, 0)
                        rwcnt = al_at(v, 1)
                        vcnt = al_at(v, 2)
                        ccnt = al_at(v, 3)
                        if al_truthy(opts.get("json")):
                            print(("{\"ok\":true,\"stage\":\"verify-native-equiv\",\"orig\":" + xan_json_str(orig_fp) + ",\"file\":" + xan_json_str(fp) + ",\"defuns\":" + str(dcnt) + ",\"rewritten\":" + str(rwcnt) + ",\"vcs\":" + str(vcnt) + ",\"kernel_certs\":" + str(ccnt) + ",\"ms\":" + ms + "}"))
                        else:
                            print(("VERIFY-NATIVE-EQUIV OK defuns=" + str(dcnt) + " rewritten=" + str(rwcnt) + " vcs=" + str(vcnt) + " kernel_certs=" + str(ccnt) + " ms=" + ms))
                        return 0
                else:
                    rd = xan_safe_read_file(fp)
                    vr = (xan_verify_source(tail(rd)) if al_truthy(head(rd)) else rd)
                    ms = xan_format_ms((sys_time_ns() - t0))
                    if (head(vr) is None):
                        if al_truthy(opts.get("json")):
                            print(("{\"ok\":false,\"stage\":\"verify-native\",\"file\":" + xan_json_str(fp) + ",\"error\":" + xan_json_str(tail(vr)) + ",\"ms\":" + ms + "}"))
                            return 1
                        else:
                            return xan_err(tail(vr))
                    else:
                        v = tail(vr)
                        dcnt = al_at(v, 0)
                        scnt = al_at(v, 1)
                        lcnt = al_at(v, 2)
                        vcnt = al_at(v, 3)
                        ccnt = al_at(v, 4)
                        if al_truthy(opts.get("json")):
                            print(("{\"ok\":true,\"stage\":\"verify-native\",\"file\":" + xan_json_str(fp) + ",\"backend\":\"native\",\"defuns\":" + str(dcnt) + ",\"specs\":" + str(scnt) + ",\"laws\":" + str(lcnt) + ",\"vcs\":" + str(vcnt) + ",\"kernel_certs\":" + str(ccnt) + ",\"ms\":" + ms + "}"))
                        else:
                            print(("VERIFY-NATIVE OK defuns=" + str(dcnt) + " specs=" + str(scnt) + " laws=" + str(lcnt) + " vcs=" + str(vcnt) + " kernel_certs=" + str(ccnt) + " ms=" + ms))
                        return 0

