# [Alien pure view (python) | 5 fns, 0 structs | 2 effectful]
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
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]

# Return the single-line CLI usage string for alien-link.
def xal_usage_line() -> str:
    return "Usage: alien-link --manifest <file> --out-elf|--out <path> --compiler <path> [--cache-dir <dir>] [--target x86_64-linux|aarch64-linux|aarch64-apple-darwin|aarch64-apple-ios|aarch64-apple-ios-sim|x86_64-pc-windows-msvc] [--workers 0..64] [--bss-size N] [--strict-types|--no-typecheck] [-O2] [--acr|--acr-coop] [--verify-ir] [-g|--debug-info] [--debug-prefix-map OLD=NEW] [--fp-contract=fast|off] [--a64-lse|--no-a64-lse] [--a64-dotprod|--no-a64-dotprod] [--json] | --self-test | --help"

# Check whether the leading CLI argument requests help (--help or -h).
def xal_help_arg_p(cli_args: XalStrlist) -> bool:
    arg0 = al_list_head_or(cli_args, "")
    return (al_equal(arg0, "--help") or al_equal(arg0, "-h"))

# Print full CLI help text covering usage and `-g` / `--debug-prefix-map` target parity.
# local
# !caps: !io
def xal_print_help():
    print(xal_usage_line())
    return print("Debug info (-g/--debug-info, --debug-prefix-map OLD=NEW): supported on x86_64-linux, aarch64-linux (ELF64 with synced PT_LOAD/.bss sh_size, including --acr/--acr-coop), aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim (BSD .a + link plan, or macOS clang + dsymutil <out>.dSYM), and x86_64-pc-windows-msvc (COFF .lib + .win64-link.json); Apple Silicon and Win64 reject --acr/--acr-coop.")

# Reject build-only flags combined with `--self-test` (only `--compiler` is accepted with `--self-test`).
# local
def xal_selftest_extra_flag_err(opts: list[Any]) -> str:
    if al_truthy(al_at(opts, 10)):
        return "--verify-ir cannot be combined with --self-test"
    elif (not al_equal(al_at(opts, 0), "")):
        return "--manifest cannot be combined with --self-test"
    elif (not al_equal(al_at(opts, 1), "")):
        return "--out-elf/--out cannot be combined with --self-test"
    elif (not al_equal(al_at(opts, 3), "")):
        return "--cache-dir cannot be combined with --self-test"
    elif (not al_num_eq(al_at(opts, 4), 0)):
        return "--workers cannot be combined with --self-test"
    elif (not al_num_eq(al_at(opts, 5), 180224)):
        return "--bss-size cannot be combined with --self-test"
    elif al_truthy(al_at(opts, 6)):
        return "--json cannot be combined with --self-test"
    elif (not al_equal(al_at(opts, 8), "x86_64-linux")):
        return "--target cannot be combined with --self-test"
    elif (not al_equal(al_at(opts, 9), "")):
        return "typecheck/debug flags cannot be combined with --self-test"
    elif (not al_equal(al_vec_get_or(opts, 11, ""), "")):
        return "--fp-contract cannot be combined with --self-test"
    elif al_truthy(al_vec_get_or(opts, 12, None)):
        return "-O2 cannot be combined with --self-test"
    elif (not al_equal(al_vec_get_or(opts, 13, ""), "")):
        return "--acr/--acr-coop cannot be combined with --self-test"
    elif (not al_equal(al_vec_get_or(opts, 14, ""), "")):
        return "--a64-lse/--no-a64-lse cannot be combined with --self-test"
    elif (not al_equal(al_vec_get_or(opts, 15, ""), "")):
        return "--a64-dotprod/--no-a64-dotprod cannot be combined with --self-test"
    else:
        return ""

# Exported standalone alien-link entrypoint: parse CLI args, run --self-test or incremental manifest build, and print stats.
# !caps: (!io !fs !exec !actors !try)
def xa_cli_main() -> int:
    argv = sys_argv()
    cli_args = (None if (argv is None) else tail(argv))
    if al_truthy(xal_help_arg_p(cli_args)):
        xal_print_help()
        return 0
    else:
        opts, perr = xal_parse_cli(cli_args, xal_default_cli_opts())
        if al_truthy(perr):
            print(("ERROR: " + perr))
            return 1
        elif al_eq(opts, sym("help")):
            xal_print_help()
            return 0
        elif (al_truthy(al_at(opts, 7)) and (not al_equal(xal_selftest_extra_flag_err(opts), ""))):
            print(("ERROR: " + xal_selftest_extra_flag_err(opts)))
            return 1
        elif al_truthy(al_at(opts, 7)):
            stats, serr = xal_run_self_test_all(al_at(opts, 2))
            if al_truthy(serr):
                print(("FAIL: " + serr))
                return 1
            else:
                print(
                    bytes_concat(
                        [
                            "[PASS] xa_xao_linker self-test: linked ELF64 (",
                            str(al_at(stats, 1)),
                            " B, code=",
                            str(al_at(stats, 2)),
                            " B, data=",
                            str(al_at(stats, 3)),
                            " B, rel32=",
                            str(al_at(stats, 7)),
                            ", rel64=",
                            str(al_at(stats, 8)),
                            ", exports=",
                            str(al_at(stats, 6)),
                            ") executed with exit code 42!"
                        ]
                    )
                )
                return 0
        else:
            man = al_at(opts, 0)
            out_elf = al_at(opts, 1)
            comp = al_at(opts, 2)
            cdir0 = al_at(opts, 3)
            workers = al_at(opts, 4)
            bss_sz = al_at(opts, 5)
            as_json = al_at(opts, 6)
            a64_lse = al_vec_get_or(opts, 14, "")
            a64_dp = al_vec_get_or(opts, 15, "")
            mode = xal_compiler_build_mode_dp(
                xal_compiler_build_mode_ex(
                    al_at(opts, 9),
                    al_at(opts, 10),
                    al_vec_get_or(opts, 11, ""),
                    al_vec_get_or(opts, 12, None),
                    al_vec_get_or(opts, 13, ""),
                    a64_lse
                ),
                a64_dp
            )
            target = al_at(opts, 8)
            if ((not al_equal(a64_lse, "")) and
                (not (al_equal(target, "aarch64-linux") or
                    al_equal(target, "aarch64-apple-darwin") or
                    al_equal(target, "aarch64-apple-ios") or
                    al_equal(target, "aarch64-apple-ios-sim")))):
                print(("ERROR: " + ("--no-a64-lse" if al_equal(a64_lse, "off") else "--a64-lse") + " is only supported on AArch64 targets (aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim)"))
                return 1
            elif ((not al_equal(a64_dp, "")) and
                (not (al_equal(target, "aarch64-linux") or
                    al_equal(target, "aarch64-apple-darwin") or
                    al_equal(target, "aarch64-apple-ios") or
                    al_equal(target, "aarch64-apple-ios-sim")))):
                print(("ERROR: " + ("--no-a64-dotprod" if al_equal(a64_dp, "off") else "--a64-dotprod") + " is only supported on AArch64 targets (aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim)"))
                return 1
            elif (al_equal(target, "aarch64-apple-darwin") and (not al_equal(al_vec_get_or(opts, 13, ""), ""))):
                print("ERROR: --acr / --acr-coop is not supported on --target aarch64-apple-darwin in alien-link")
                return 1
            elif (al_equal(man, "") or al_equal(out_elf, "") or al_equal(comp, "")):
                print("ERROR: --manifest, --out-elf/--out, and --compiler are required unless --self-test is set")
                return 1
            else:
                cdir = (xal_path_join(xal_path_dirname(out_elf), ".xao_cache") if al_equal(cdir0, "") else cdir0)
                st, berr = xal_build_manifest_target_tc(man, out_elf, comp, cdir, cons(workers, bss_sz), target, mode)
                if al_truthy(berr):
                    print(("ERROR: " + berr))
                    return 1
                else:
                    if al_truthy(as_json):
                        xal_print_build_json(st)
                    else:
                        xal_print_build_text(st)
                    return 0

