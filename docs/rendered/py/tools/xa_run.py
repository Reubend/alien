# [Alien pure view (python) | 2 fns, 0 structs | 1 effectful]
from __future__ import annotations
# Alien semantics helpers used below
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]

# Exported standalone alien-run entrypoint: parse options, resolve toolchain, and dispatch run or self-test.
# !caps: (!io !fs !exec !try)
def xa_cli_main() -> int:
    argv = sys_argv()
    argv0 = al_list_head_or(argv, "")
    args = (None if (argv is None) else tail(argv))
    if (args is None):
        return xar_err("no script given (use --help for usage)", 2)
    else:
        return xar_let_ok_with(
            e(xar_err(e, 2)),
            (opts(xar_parse_args_loop(args, xar_default_opts())))(),
            (xar_print_help() if al_truthy(al_map_get_or(opts, "help", None)) else ((
                xar_err("--self-test cannot be combined with a script or execution options", 2)
                if al_truthy(xar_self_test_conflict_p(opts))
                else (
                    lambda self_exe:
                        (
                            lambda self_dir:
                                (lambda mnts: xar_run_self_test(opts, self_exe, self_dir, mnts))(xar_load_mountinfo())
                        )((xar_dirname(self_exe) if al_truthy(xar_abs_path_p(self_exe)) else ""))
                )(xar_real_self_exe(argv0))
            ) if al_truthy(al_map_get_or(opts, "self-test", None)) else (xar_err("--strict-types cannot be combined with --no-typecheck", 2) if (al_truthy(al_map_get_or(opts, "strict-types", None)) and
                al_truthy(al_map_get_or(opts, "no-typecheck", None))) else (xar_err("--build-only cannot be combined with --no-cache", 2) if (al_truthy(al_map_get_or(opts, "build-only", None)) and
                al_truthy(al_map_get_or(opts, "no-cache", None))) else (xar_err("missing <script.aln> (use --help for usage)", 2) if (al_map_get_or(opts, "script", None) is None) else (
                lambda script_path:
                    (xar_err("invalid script path", 1) if (al_num_eq(al_len(script_path), 0) or al_truthy(xar_has_bad_ctrl_p(script_path))) else (xar_err(("script file not found or not a regular file: " + script_path), 1) if (not al_truthy(xar_regular_file_p(script_path))) else (
                        lambda self_dir, proc_env, proc_st, mnts:
                            xar_let_ok_with(
                                e(xar_err(e, 1)),
                                (cli(xar_resolve_tool(al_map_get_or(opts, "cli", None), self_dir, ["alien"], "alien CLI", "--cli", mnts)))(
                                    compiler(
                                        xar_resolve_tool(
                                            al_map_get_or(opts, "compiler", None),
                                            self_dir,
                                            ["alien-compiler", "xa_stage2"],
                                            "compiler",
                                            "--compiler",
                                            mnts
                                        )
                                    )
                                ),
                                (
                                    lambda repo_root:
                                        xar_let_ok_with(
                                            e(xar_err(e, 1)),
                                            (lib_dir(xar_resolve_lib_dir(al_map_get_or(opts, "lib-dir", None), repo_root)))(),
                                            (
                                                lambda env_no_cache:
                                                    (
                                                        lambda no_cache:
                                                            (
                                                                xar_run_no_cache(opts, cli, compiler, lib_dir)
                                                                if al_truthy(no_cache)
                                                                else xar_run_cached(opts, cli, compiler, lib_dir, repo_root, proc_env, proc_st, mnts)
                                                            )
                                                    )(al_or(
                                                            al_map_get_or(opts, "no-cache", None),
                                                            lambda: (
                                                                al_bool((not al_truthy(al_map_get_or(opts, "build-only", None))))
                                                                if al_truthy(env_no_cache)
                                                                else None
                                                            )
                                                        ))
                                            )(al_equal(xar_getenv(proc_env, "ALIEN_SCRIPT_NO_CACHE"), "1"))
                                        )
                                )(xar_detect_repo_root(self_dir, cli))
                            )
                    )(xar_real_self_dir(argv0), xar_load_proc_env(), xar_load_proc_status(), xar_load_mountinfo())))
            )(al_map_get_or(opts, "script", "")))))))
        )

# Return true when `--self-test` is combined with a script path or script-execution flags (only `--cli`, `--compiler`, and `--gc-size`/`--gc-thresh` are allowed).
# local
def xar_self_test_conflict_p(opts: XarOpts) -> bool:
    return (
        True
        if (not (al_map_get_or(opts, "script", None) is None))
        else al_or(
            al_map_get_or(opts, "build-only", None),
            lambda: al_or(
                al_map_get_or(opts, "no-cache", None),
                lambda: al_or(
                    al_map_get_or(opts, "no-typecheck", None),
                    lambda: al_or(
                        al_map_get_or(opts, "strict-types", None),
                        lambda: al_or(
                            al_map_get_or(opts, "o2", None),
                            lambda: al_or(
                                al_map_get_or(opts, "check-contracts", None),
                                lambda: al_or(
                                    al_map_get_or(opts, "fast", None),
                                    lambda: al_or(
                                        al_map_get_or(opts, "shake", None),
                                        lambda: (
                                            al_bool((not (al_map_get_or(opts, "caps", None) is None))) or
                                            (
                                                al_bool((not (al_map_get_or(opts, "lib-dir", None) is None))) or
                                                al_bool((not (al_map_get_or(opts, "cache-dir", None) is None)))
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

