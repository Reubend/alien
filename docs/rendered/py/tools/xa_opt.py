# [Alien pure view (python) | 20 fns, 0 structs | 12 effectful]
# effects: sys-exec=1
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

# Fail-closed result: every form kept verbatim, defuns counted, rewritten=0 verified=0, no Lean certificate records.
def xao_guard_keep_all(forms: list[Any]):
    n = xao_prog_ast_size(forms)
    return (forms, [xao_count_defuns(forms, 0), 0, 0, n, n, 0], None)

# Guarded optimizer over a precomputed resolution with the literal-get law on outside the certifying modes.
def xao_optimize_program_guarded_res(forms: list[Any], laws, max_iters: int, node_cap: int, require_lean_cert: bool, res: list[Any]):
    return xao_optimize_program_guarded_res_lg(forms, laws, max_iters, node_cap, require_lean_cert, res, al_bool((not al_truthy(require_lean_cert))))

# Guarded optimizer over a precomputed resolution. Fails closed (nothing rewritten) on an unresolved import, on a
# trait or impl it cannot read or a reserved space-led declaration (Wave-T15), or when a top-level macro call or
# macro-generating macro (here or in an imported file) may define, or shadow, any built-in; otherwise defs that call
# known macros are kept verbatim and restored by position. `litget` switches the literal-get law.
def xao_optimize_program_guarded_res_lg(forms: list[Any], laws, max_iters: int, node_cap: int, require_lean_cert: bool, res: list[Any], litget: bool):
    if (al_truthy(al_at(res, 1)) or
        al_truthy(al_at(res, 4)) or
        al_truthy(xao_mod_depth_exceeded_p(forms)) or
        al_truthy(xao_t15_unsafe_forms_p(forms))):
        return xao_guard_keep_all(forms)
    else:
        sc = xao_mg_scan_toplevel(forms, None, al_at(res, 0))
        macros = tail(sc)
        if al_truthy(head(sc)):
            return xao_guard_keep_all(forms)
        else:
            mod_exps1 = xao_collect_mod_exports_with_imps(forms, al_at(res, 2))
            mod_tdecls = (al_at(res, 5) if (al_len(res) > 5) else {})
            shadow = xao_shadow_merge(al_at(res, 3), xao_collect_top_shadow(forms, {}))
            if al_num_eq(al_len(macros), 0):
                return xao_optimize_program_cert_with_shadow_ex_tl(
                    forms,
                    laws,
                    max_iters,
                    node_cap,
                    require_lean_cert,
                    shadow,
                    mod_exps1,
                    mod_tdecls,
                    litget
                )
            else:
                pforms, n = xao_mg_protect_loop(forms, macros, None, 0)
                if al_num_eq(n, 0):
                    return xao_optimize_program_cert_with_shadow_ex_tl(
                        forms,
                        laws,
                        max_iters,
                        node_cap,
                        require_lean_cert,
                        shadow,
                        mod_exps1,
                        mod_tdecls,
                        litget
                    )
                else:
                    oforms, sv, crecs = xao_optimize_program_cert_with_shadow_ex_tl(
    pforms,
    laws,
    max_iters,
    node_cap,
    require_lean_cert,
    shadow,
    mod_exps1,
    mod_tdecls,
    litget
)
                    rr = xao_mg_restore_loop(forms, oforms, macros, None)
                    if (head(rr) is None):
                        return xao_guard_keep_all(forms)
                    else:
                        rforms = tail(rr)
                        onodes = xao_prog_ast_size(forms)
                        nnodes = (onodes if al_num_eq(al_at(sv, 1), 0) else xao_prog_ast_size(rforms))
                        return (rforms, [al_at(sv, 0), al_at(sv, 1), al_at(sv, 2), onodes, nnodes, al_at(sv, 5)], crecs)

# Guarded optimizer resolving imports across dir and repeatable lib-dirs, failing closed on any unresolved or malformed import.
# !caps: (!fs-ro !try)
def xao_optimize_program_guarded_ex(forms: list[Any], laws, max_iters: int, node_cap: int, require_lean_cert: bool, dir: str, lib_dirs: XaoStrList):
    return xao_optimize_program_guarded_res(forms, laws, max_iters, node_cap, require_lean_cert, xao_mg_resolve(forms, dir, lib_dirs))

# Protect, optimize, and restore using entry directory dir with no additional --lib-dir search roots.
# !caps: (!fs-ro !try)
def xao_optimize_program_guarded(forms: list[Any], laws, max_iters: int, node_cap: int, require_lean_cert: bool, dir: str):
    return xao_optimize_program_guarded_ex(forms, laws, max_iters, node_cap, require_lean_cert, dir, None)

# one stderr note per custom law (not a built-in) that the differential check cannot evaluate
# !caps: (!io !fs)
def xao_law_notes_loop(laws: list[list[Any]], bmap: XaoSymSet):
    if (laws is None):
        return None
    else:
        if (xao_law_name(head(laws)) in bmap):
            None
        else:
            xao_law_unchecked_note(head(laws))
        return xao_law_notes_loop(tail(laws), bmap)

# Format the single-line OPT summary showing defun, rewrite, verified, custom, AST-node, and timing stats.
def xao_format_stats(dcnt: int, rcnt: int, vcnt: int, ucnt: int, custom: bool, onodes: int, nnodes: int, ms: int) -> str:
    return ("OPT defuns=" + str(dcnt) + " rewritten=" + str(rcnt) + " verified=" + str(vcnt) + ((" unverified_custom=" + str(ucnt)) if al_truthy(custom) else "") + " orig_nodes=" + str(onodes) + " opt_nodes=" + str(nnodes) + " ms=" + str(ms))

# CLI reader: parse a file, resolve its imports once, then reject dotted code and malformed ->> outside known
# macro-call arguments (precise unless the guard keeps the program verbatim); returns (t . #(forms res)) or (nil . msg).
# !caps: (!fs-ro !try)
def xao_parse_program_file(in_path: str, lib_dirs: XaoStrList) -> tuple[bool, Any]:
    rd = xa_try((lambda : read_file(in_path)))
    if (not al_eq(al_at(rd, 0), sym("ok"))):
        return cons(None, ("cannot read file: " + in_path))
    else:
        src = al_at(rd, 1)
        r = xao_parse_program_raw(src)
        if (head(r) is None):
            return cons(None, ("parse error in " + in_path + ": " + tail(r)))
        else:
            forms = tail(r)
            res = xao_mg_resolve(forms, xao_dirname(in_path), lib_dirs)
            err = xao_check_res(forms, src, res)
            if (err is None):
                return cons(True, [forms, res])
            else:
                return cons(None, ("parse error in " + in_path + ": " + err))

# Return true when `p` contains ASCII control bytes unsafe in file paths.
# local
def xao_path_bad_ctrl_p(p: str, i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif al_truthy((lambda c: (al_bool((c < 32)) or al_bool(al_num_eq(c, 127))))(al_at(p, i))):
        return True
    else:
        return xao_path_bad_ctrl_p(p, al_wrap((i + 1)), n)

# Strip trailing slashes from a path while preserving `"/"`.
# local
def xao_strip_slashes(p: str, n: int) -> str:
    if ((n > 1) and al_num_eq(al_at(p, al_wrap((n - 1))), 47)):
        return xao_strip_slashes(p, al_wrap((n - 1)))
    else:
        return al_sub(p, 0, n)

# Walk every prefix component of `p` via `sys-lstat` and return the first symlinked prefix, or nil.
# local
# !caps: (!fs-ro !try)
def xao_out_symlink_hit_loop(p: str, i: int, n: int):
    if (i > n):
        return None
    elif ((i < n) and (not al_num_eq(al_at(p, i), 47))):
        return xao_out_symlink_hit_loop(p, al_wrap((i + 1)), n)
    else:
        pfx = al_sub(p, 0, i)
        if (al_num_eq(al_len(pfx), 0) or al_equal(pfx, ".") or al_equal(pfx, "..")):
            return xao_out_symlink_hit_loop(p, al_wrap((i + 1)), n)
        else:
            lr = xa_try((lambda : sys_lstat(pfx)))
            st = (al_at(lr, 1) if (vecp(lr) and al_eq(al_at(lr, 0), sym("ok"))) else None)
            if ((not (st is None)) and al_num_eq((nth(2, st) & 61440), 40960)):
                return pfx
            else:
                return xao_out_symlink_hit_loop(p, al_wrap((i + 1)), n)

# Validate an output path (`--out` or `--emit-lean-proof`) against control bytes, symlinks, directories, and non-regular files (e.g. FIFOs).
# local
# !caps: (!fs-ro !try)
def xao_validate_out_path(flag: str, out_path):
    if (out_path is None):
        return None
    elif (al_num_eq(al_len(out_path), 0) or
        al_truthy(xao_path_bad_ctrl_p(out_path, 0, al_len(out_path)))):
        return ("invalid " + flag + " path: " + out_path)
    else:
        p = xao_strip_slashes(out_path, al_len(out_path))
        shit = xao_out_symlink_hit_loop(p, (1 if ((al_len(p) > 0) and al_num_eq(al_at(p, 0), 47)) else 0), al_len(p))
        if (not (shit is None)):
            return ("Security error: refusing symlinked " + flag + " path: " + shit)
        else:
            sr = xa_try((lambda : sys_stat(out_path)))
            st = (al_at(sr, 1) if (vecp(sr) and al_eq(al_at(sr, 0), sym("ok"))) else None)
            if (st is None):
                return None
            elif al_truthy(nth(3, st)):
                return (flag + " path is a directory: " + out_path)
            elif ((not al_num_eq((nth(2, st) & 61440), 32768)) and (not al_equal(out_path, "/dev/null"))):
                return (flag + " path is not a regular file: " + out_path)
            else:
                return None

# Lexically normalize path `p`, collapsing repeated `/`, `.`, and `..` segments for non-existent path alias detection.
# local
def xao_norm_path_loop(p: str, i: int, n: int, seg_start: int, abs_p: bool, acc: list[str]) -> list[str]:
    if (i > n):
        return reverse(acc)
    elif ((i < n) and (not al_num_eq(al_at(p, i), 47))):
        return xao_norm_path_loop(p, al_wrap((i + 1)), n, seg_start, abs_p, acc)
    else:
        seg = al_sub(p, seg_start, i)
        return xao_norm_path_loop(p, al_wrap((i + 1)), n, al_wrap((i + 1)), abs_p, (acc if (al_num_eq(al_len(seg), 0) or al_equal(seg, ".")) else ((tail(acc) if (pairp(acc) and (not al_equal(head(acc), ".."))) else (acc if al_truthy(abs_p) else cons("..", acc))) if al_equal(seg, "..") else cons(seg, acc))))

# Return a canonically formatted lexical path (anchored at CWD when relative) for comparing output paths before either exists.
# local
# !caps: (!fs-ro !try)
def xao_norm_path(p: str) -> str:
    raw_abs = (al_bool((al_len(p) > 0)) and al_bool(al_num_eq(al_at(p, 0), 47)))
    cr = (None if al_truthy(raw_abs) else xa_try((lambda : sys_getcwd())))
    cwd = (
        al_at(cr, 1)
        if (vecp(cr) and
            al_eq(al_at(cr, 0), sym("ok")) and
            stringp(al_at(cr, 1)) and
            (al_len(al_at(cr, 1)) > 0) and
            al_num_eq(al_at(al_at(cr, 1), 0), 47))
        else None
    )
    full = ((cwd + "/" + p) if ((not al_truthy(raw_abs)) and (not (cwd is None))) else p)
    abs_p = (raw_abs if al_truthy(raw_abs) else al_bool((not (cwd is None))))
    segs = xao_norm_path_loop(full, 0, al_len(full), 0, abs_p, None)
    joined = string_join(segs, "/")
    if al_truthy(abs_p):
        return ("/" + joined)
    elif al_num_eq(al_len(joined), 0):
        return "."
    else:
        return joined

# Return true when two paths alias each other (lexically after normalization, or same existing inode via `-ef`).
# local
# !caps: (!fs-ro !exec !try)
def xao_same_file_p(a: str, b: str) -> bool:
    if al_equal(xao_norm_path(a), xao_norm_path(b)):
        return True
    else:
        ra = xa_try((lambda : sys_stat(a)))
        rb = xa_try((lambda : sys_stat(b)))
        sa = (al_at(ra, 1) if (vecp(ra) and al_eq(al_at(ra, 0), sym("ok"))) else None)
        sb = (al_at(rb, 1) if (vecp(rb) and al_eq(al_at(rb, 0), sym("ok"))) else None)
        if ((sa is None) or (sb is None)):
            return None
        elif ((not al_equal(nth(0, sa), nth(0, sb))) or
            (not al_equal(nth(1, sa), nth(1, sb))) or
            (not al_num_eq(nth(2, sa), nth(2, sb)))):
            return None
        else:
            return al_bool(al_num_eq(head(sys_exec(["/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", a, b], "")), 0))

# Refuse output paths that alias the input file, the custom laws file, or each other.
# local
# !caps: (!fs-ro !exec !try)
def xao_validate_out_aliases(out_path, lean_proof_path, in_path, laws_path):
    if ((not (out_path is None)) and
        (not (in_path is None)) and
        al_truthy(xao_same_file_p(out_path, in_path))):
        return ("refusing to overwrite input file: " + out_path)
    elif ((not (lean_proof_path is None)) and
        (not (in_path is None)) and
        al_truthy(xao_same_file_p(lean_proof_path, in_path))):
        return ("refusing to overwrite input file: " + lean_proof_path)
    elif ((not (out_path is None)) and
        (not (laws_path is None)) and
        al_truthy(xao_same_file_p(out_path, laws_path))):
        return ("refusing to overwrite laws file: " + out_path)
    elif ((not (lean_proof_path is None)) and
        (not (laws_path is None)) and
        al_truthy(xao_same_file_p(lean_proof_path, laws_path))):
        return ("refusing to overwrite laws file: " + lean_proof_path)
    elif ((not (out_path is None)) and
        (not (lean_proof_path is None)) and
        al_truthy(xao_same_file_p(out_path, lean_proof_path))):
        return ("--out and --emit-lean-proof must not refer to the same file: " + out_path)
    else:
        return None

# Safely write `text` to `out-path` under `xa-try`, returning nil on success or an error message string.
# local
# !caps: (!fs !try)
def xao_safe_write_file(out_path: str, text: str):
    wr = xa_try((lambda : write_file(out_path, text)))
    if (vecp(wr) and al_eq(al_at(wr, 0), sym("ok"))):
        return None
    else:
        return ("cannot write output file: " + out_path)

# Driver for --file mode: load laws, parse program, run guarded optimization, emit Lean cert, write output and stats.
# !caps: (!io !fs !exec !try)
def xao_run_optimize_file(opts: XaoOptsMap) -> int:
    in_path = opts.get("file")
    laws_path = opts.get("laws")
    lean_proof_path = opts.get("emit-lean-proof")
    out_path = opts.get("out")
    lib_dirs = reverse(opts.get("lib-dirs"))
    lib_err = xao_validate_lib_dirs(lib_dirs)
    out_err = al_or(
        xao_validate_out_path("--out", out_path),
        lambda: al_or(
            xao_validate_out_path("--emit-lean-proof", lean_proof_path),
            lambda: xao_validate_out_aliases(out_path, lean_proof_path, in_path, laws_path)
        )
    )
    if (in_path is None):
        return xao_err("missing --file <in.aln> (or pass --self-test / --list-builtin-laws / --help)")
    elif (not (lib_err is None)):
        return xao_err(lib_err)
    elif (not (out_err is None)):
        return xao_err(out_err)
    elif ((not (laws_path is None)) and (not (lean_proof_path is None))):
        return xao_err("--laws cannot be combined with --emit-lean-proof: custom uncertified laws cannot be emitted into a Lean 4 certificate")
    elif (not al_truthy(xao_mod_file_p(in_path))):
        return xao_err(("input file not found: " + in_path))
    else:
        t0 = sys_time_ns()
        base_laws = xao_builtin_laws()
        return xao_let_ok_or(
            xao_err,
            (laws(
                (
                    cons(True, base_laws)
                    if (laws_path is None)
                    else xao_let_ok(claws(xao_load_laws_file(laws_path))(), cons(True, xao_append_fast(base_laws, claws)))
                )
            ))(pf(xao_parse_program_file(in_path, lib_dirs))),
            (
                lambda iters, ncap, want_stats:
                    (
                        lambda oforms, sv, crecs:
                            (
                                lambda dcnt:
                                    (
                                        lambda rcnt:
                                            (
                                                lambda vcnt:
                                                    (
                                                        lambda onodes:
                                                            (
                                                                lambda nnodes:
                                                                    (
                                                                        lambda out_txt:
                                                                            (
                                                                                lambda ms:
                                                                                    (
                                                                                        lambda st_line:
                                                                                            ((xao_law_notes_loop(laws, xao_builtin_law_names_map()) if (not (laws_path is None)) else None), (
                                                                                                xao_write_stderr(("alien-opt: warning: custom laws from " + laws_path + " are TRUSTED, not proven (only a randomised integer sanity check ran); rewrites that use them are reported as unverified_custom=" + str(al_at(sv, 5)) + ", not verified\n"))
                                                                                                if (not (laws_path is None))
                                                                                                else None
                                                                                            ), (
                                                                                                lambda lerr:
                                                                                                    (xao_err(lerr) if (not (lerr is None)) else ((
                                                                                                        lambda werr:
                                                                                                            (
                                                                                                                xao_err(werr)
                                                                                                                if (not (werr is None))
                                                                                                                else ((print(st_line) if al_truthy(want_stats) else None), 0)[-1]
                                                                                                            )
                                                                                                    )(xao_safe_write_file(out_path, out_txt)) if (not (out_path is None)) else (xao_write_stdout(out_txt), (xao_write_stderr((st_line + "\n")) if al_truthy(want_stats) else None), 0)[-1]))
                                                                                            )((
                                                                                                    xao_safe_write_file(lean_proof_path, xao_emit_lean_proof_text(crecs, laws))
                                                                                                    if (not (lean_proof_path is None))
                                                                                                    else None
                                                                                                )))[-1]
                                                                                    )(xao_format_stats(dcnt, rcnt, vcnt, al_at(sv, 5), al_bool((not (laws_path is None))), onodes, nnodes, ms))
                                                                            )(xao_ms_since(t0))
                                                                    )(xao_format_out(oforms))
                                                            )(al_at(sv, 4))
                                                    )(al_at(sv, 3))
                                            )(al_at(sv, 2))
                                    )(al_at(sv, 1))
                            )(al_at(sv, 0))
                    )(*(xao_optimize_program_guarded_res_lg(al_at(pf, 0), laws, iters, ncap, al_bool((not (lean_proof_path is None))), al_at(pf, 1), (al_bool((lean_proof_path is None)) and al_bool((not al_truthy(opts.get("equiv-orig"))))))))
            )(opts.get("iters"), opts.get("node-cap"), opts.get("stats"))
        )

# Return an error message when `--self-test` is combined with optimization or law-listing options.
# local
def xao_self_test_conflict_p(opts: XaoOptsMap) -> bool:
    return (
        True
        if (not (opts.get("file") is None))
        else (
            True
            if (not (opts.get("out") is None))
            else (
                True
                if (not (opts.get("laws") is None))
                else (
                    True
                    if (not (opts.get("emit-lean-proof") is None))
                    else (
                        True
                        if (not (opts.get("lib-dirs") is None))
                        else al_or(
                            opts.get("stats"),
                            lambda: al_or(
                                opts.get("equiv-orig"),
                                lambda: (
                                    True
                                    if (not (opts.get("self-test-in") is None))
                                    else al_or(opts.get("list-builtin-laws"), lambda: opts.get("list-builtin-law-definitions"))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Exported CLI entrypoint dispatching help, built-in law listing, self-test, and file optimization modes.
# !caps: (!io !fs !exec !actors !try)
def xa_cli_main():
    argv = sys_argv()
    args = (None if (argv is None) else tail(argv))
    if (args is None):
        return xao_err("no arguments given (use --help for usage)")
    else:
        return xao_let_ok_or(
            xao_err,
            (opts(xao_parse_args_loop(args, xao_default_opts())))(),
            (xao_print_help() if al_truthy(opts.get("help")) else ((
                xao_err("--self-test cannot be combined with optimization or law-listing options")
                if al_truthy(xao_self_test_conflict_p(opts))
                else xao_run_self_test()
            ) if al_truthy(opts.get("self-test")) else (xao_list_builtin_laws(True) if al_truthy(opts.get("list-builtin-law-definitions")) else (xao_list_builtin_laws(None) if al_truthy(opts.get("list-builtin-laws")) else (xao_run_self_test_in_guarded(opts.get("self-test-in")) if al_truthy(opts.get("self-test-in")) else xao_run_optimize_file(opts))))))
        )

