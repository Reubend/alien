# [Alien pure view (python) | 41 fns, 0 structs | 18 effectful]
# effects: sys-exec=3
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

# Consume a repeatable non-empty string flag (--quoted-def, --source), rejecting control chars.
def xac_take_rep_str(flag: str, rest: XacStrlist, opts: XacOpts, key: str) -> XacResult[Any]:
    if (rest is None):
        return cons(None, ("missing value for " + flag))
    else:
        val = head(rest)
        if (al_num_eq(al_len(val), 0) or al_truthy(xac_has_bad_path_ctrl_p(val))):
            return cons(None, ("invalid " + flag + " value (empty or contains control characters)"))
        else:
            return xac_parse_args_loop(tail(rest), map_put(opts, key, cons(val, al_map_get_or(opts, key, None))))

# Print freestanding Typed Alien-S compilation and --lean --alien-s passthrough CLI flags.
# !caps: !io
def xac_print_help_freestanding() -> int:
    print("")
    print("Freestanding Typed Alien-S (--target x86-64-none / aarch64-none) & --lean --alien-s:")
    print("  --alien-s                 Explicit Typed Alien-S mode (implied on *-none; selects Alien-S in --lean)")
    print("  --quoted-def <d1,d2,...>  Extract Typed Alien-S forms from 0-arg quoted defs in --file (repeatable)")
    print("  --out-bin <path>          Emit flat position-independent machine code bytes")
    print("  --emit-symmap <path>      Emit deterministic symbol/layout/reloc/SHA-256 manifest (.json for JSON)")
    print("  --emit-mir <path>         Emit canonical post-RA MIR dump")
    print("  --base-addr <addr>        Page-aligned virtual load address for --out-elf (decimal or 0x-hex)")
    print("  --phys-addr <addr>        Page-aligned physical load address for --out-elf (required for high-half VA)")
    print("  --entry <leaf>            Entry leaf name for --out-elf e_entry (default: first leaf)")
    print("  --section <name>          Executable section name for --out-obj (default: .text)")
    print("  --sym-prefix <pfx>        Optional symbol prefix for emitted ELF/C/symmap leaf names")
    print("  --leaf-align <1|4|16|32|64> Per-leaf alignment in bytes (default: 32; 1 rejected on aarch64-none)")
    print("  --trap-mode <inline|extern|sym:NAME> Bounds-trap lowering (default: inline; extern/sym: --out-obj only)")
    print("  --allow-priv-isa          Permit target-matching privileged ISA intrinsics (off by default)")
    print("  --allow-fp-simd           Permit hardware popcnt in non-ISR leaves (off by default)")
    print("  --ir-verify-bin <path>    Path to native alien-ir-verify binary for --verify-ir")
    print("  --source <file[:d1,...]>  Repeatable multi-source input for --lean --alien-s (excludes --file)")
    print("  --standalone-leaves       Allow standalone runtime-leaf quoted defs in --lean --alien-s")
    print("  --roots <a,b,...>         Extract only listed roots and transitive callees in --lean --alien-s")
    print("  --emit-prelude            Emit versioned Init-only AlienSModel.lean prelude in --lean --alien-s")
    print("  --import-prelude          Import shared prelude module in --lean --alien-s")
    print("  --prelude-module <Mod>    Override imported prelude module name (requires --import-prelude)")
    print("  --mmio-model <trace|ram>  MMIO semantics for --lean --alien-s (default: trace)")
    print("  --isa-oracle <x86-64|aarch64> Target-gated privileged ISA oracle for --lean --alien-s")
    print("  --model-unchecked-as-checked Model at-unchecked as checked loads in --lean --alien-s")
    print("  --check                   Drift-check extracted Lean output against --out in --lean --alien-s")
    print("  --verify-lean             Run Lean elaboration check on extracted output in --lean --alien-s")
    print("  --lean-exe <path>         Path to lean executable forwarded as alien-lean --lean <path>")
    return 0

# Map any internal CLI options key back to its user-facing flag spelling for fail-closed diagnostics.
def xac_fs_flag_name(opts: XacOpts, k: str) -> str:
    if al_equal(k, "bin"):
        return "--out-elf"
    elif al_equal(k, "manifest"):
        return "--aln-manifest"
    elif al_equal(k, "o2"):
        return "-O2"
    elif al_equal(k, "o1-set"):
        return "-O1"
    elif al_equal(k, "debug-info"):
        return "-g"
    elif al_equal(k, "warn-mask"):
        return "--warn"
    elif al_equal(k, "warn-error"):
        return "-Werror"
    elif al_equal(k, "runtime-set"):
        return "--runtime"
    elif al_equal(k, "quoted-defs-rev"):
        return "--quoted-def"
    elif al_equal(k, "sources-rev"):
        return "--source"
    elif al_equal(k, "debug-prefix-map-rev"):
        return "--debug-prefix-map"
    elif al_equal(k, "target-set"):
        return "--target"
    elif al_equal(k, "freestanding"):
        return "--freestanding"
    else:
        return xac_flag_for_key(opts, k)

# Strict positive allowlist of CLI option keys permitted on freestanding (*-none) compile targets.
def xac_fs_allowed_key_p(k: str) -> bool:
    return (
        al_equal(k, "target") or
        (
            al_equal(k, "target-set") or
            (
                al_equal(k, "alien-s") or
                (
                    al_equal(k, "file") or
                    (
                        al_equal(k, "orig-file") or
                        (
                            al_equal(k, "quoted-defs-rev") or
                            (
                                al_equal(k, "o1-set") or
                                (
                                    al_equal(k, "o2") or
                                    (
                                        al_equal(k, "caps") or
                                        (
                                            al_equal(k, "compiler") or
                                            (
                                                al_equal(k, "ir-verify-bin") or
                                                (
                                                    al_equal(k, "json") or
                                                    (
                                                        al_equal(k, "out-obj") or
                                                        (
                                                            al_equal(k, "bin") or
                                                            (
                                                                al_equal(k, "out-bin") or
                                                                (
                                                                    al_equal(k, "emit-header") or
                                                                    (
                                                                        al_equal(k, "emit-symmap") or
                                                                        (
                                                                            al_equal(k, "emit-mir") or
                                                                            (
                                                                                al_equal(k, "base-addr") or
                                                                                (
                                                                                    al_equal(k, "phys-addr") or
                                                                                    (
                                                                                        al_equal(k, "entry") or
                                                                                        (
                                                                                            al_equal(k, "section") or
                                                                                            (
                                                                                                al_equal(k, "sym-prefix") or
                                                                                                (
                                                                                                    al_equal(k, "leaf-align") or
                                                                                                    (
                                                                                                        al_equal(k, "trap-mode") or
                                                                                                        (al_equal(k, "allow-priv-isa") or (al_equal(k, "allow-fp-simd") or al_equal(k, "verify-ir")))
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

# Find the first active option key from keys and return its user-facing flag spelling, or nil.
# local
def xac_first_active_key(opts: XacOpts, keys: XacStrlist) -> Any:
    if (keys is None):
        return None
    elif (not (opts.get(head(keys)) is None)):
        return xac_fs_flag_name(opts, head(keys))
    else:
        return xac_first_active_key(opts, tail(keys))

# Reject freestanding-only or --lean --alien-s-only flags when invoked on a hosted target/mode.
def xac_hosted_fs_flag_err(opts: XacOpts) -> Any:
    fs_f = xac_first_active_key(opts, [
        "out-bin",
        "emit-symmap",
        "emit-mir",
        "base-addr",
        "phys-addr",
        "entry",
        "section",
        "sym-prefix",
        "leaf-align",
        "trap-mode",
        "allow-priv-isa",
        "allow-fp-simd",
        "ir-verify-bin"
    ])
    ln_f = xac_first_active_key(opts, [
        "sources-rev",
        "standalone-leaves",
        "roots",
        "emit-prelude",
        "import-prelude",
        "prelude-module",
        "mmio-model",
        "isa-oracle",
        "model-unchecked-as-checked",
        "check",
        "verify-lean",
        "lean-exe"
    ])
    if (not (fs_f is None)):
        return cons(
            "cli",
            (fs_f + " is only valid with freestanding targets (--target x86-64-none or --target aarch64-none)")
        )
    elif al_truthy(opts.get("alien-s")):
        return cons(
            "cli",
            "--alien-s requires a freestanding target (--target x86-64-none / aarch64-none) or --lean --alien-s"
        )
    elif (not (opts.get("quoted-defs-rev") is None)):
        return cons(
            "cli",
            "--quoted-def requires a freestanding target (--target x86-64-none / aarch64-none) or --lean --alien-s"
        )
    elif (not (ln_f is None)):
        return cons("cli", (ln_f + " requires --lean --alien-s"))
    else:
        return None

# Validate --leaf-align (1|4|16|32|64; 1 forbidden on aarch64-none).
# local
def xac_fs_leaf_align_err(opts: XacOpts) -> Any:
    la = opts.get("leaf-align")
    tgt = xac_target_name(opts)
    if (la is None):
        return None
    elif (al_equal(la, "1") and al_equal(tgt, "aarch64-none")):
        return "--leaf-align 1 is not supported on aarch64-none (minimum alignment is 4)"
    elif (al_equal(la, "1") or
        al_equal(la, "4") or
        al_equal(la, "16") or
        al_equal(la, "32") or
        al_equal(la, "64")):
        return None
    else:
        return ("invalid --leaf-align value: " + la + " (expected 1, 4, 16, 32, or 64)")

# Validate --trap-mode (inline, extern, or sym:<NAME>; extern/sym: allowed only with --out-obj).
# local
def xac_fs_trap_mode_err(opts: XacOpts) -> Any:
    tm = opts.get("trap-mode")
    if ((tm is None) or al_equal(tm, "inline")):
        return None
    elif (al_equal(tm, "extern") or
        (al_truthy(xac_starts_with_p(tm, "sym:")) and
            (al_len(tm) > 4) and
            (not al_truthy(xac_has_bad_path_ctrl_p(tm))))):
        if (opts.get("out-obj") is None):
            return ("--trap-mode " + tm + " requires --out-obj")
        elif ((not (opts.get("bin") is None)) or (not (opts.get("out-bin") is None))):
            return ("--trap-mode " + tm + " cannot be combined with --out-elf or --out-bin")
        else:
            return None
    else:
        return ("invalid --trap-mode value: " + tm + " (expected inline, extern, or sym:<NAME>)")

# Validate a list of non-empty control-char-free string option keys, returning the first error or nil.
# local
def xac_fs_check_str_opts(opts: XacOpts, keys: XacStrlist) -> Any:
    if (keys is None):
        return None
    else:
        k = head(keys)
        v = opts.get(k)
        if ((not (v is None)) and (al_num_eq(al_len(v), 0) or al_truthy(xac_has_bad_path_ctrl_p(v)))):
            return ("invalid " + xac_fs_flag_name(opts, k) + " value (empty or contains control characters)")
        else:
            return xac_fs_check_str_opts(opts, tail(keys))

# Validate all freestanding compile options against the Section 2.2 positive allowlist and flag dependencies.
def xac_fs_validate_opts(opts: XacOpts) -> Any:
    tgt = xac_target_name(opts)
    badk = xac_find_bad_opt_key(map_keys(opts), opts, xac_fs_allowed_key_p)
    caps = opts.get("caps")
    has_primary = (
        al_bool((not (opts.get("out-obj") is None))) or
        (al_bool((not (opts.get("bin") is None))) or al_bool((not (opts.get("out-bin") is None))))
    )
    serr = xac_fs_check_str_opts(opts, ["base-addr", "phys-addr", "entry", "section"])
    if (not (badk is None)):
        return ("freestanding target " + tgt + " does not support " + xac_fs_flag_name(opts, badk))
    elif ((not (caps is None)) and (not al_equal(caps, "none"))):
        return ("freestanding target " + tgt + " only supports --caps none (got --caps " + caps + ")")
    elif (opts.get("file") is None):
        return "freestanding compilation requires --file <path>"
    elif (al_num_eq(al_len(opts.get("file")), 0) or al_truthy(xac_has_bad_path_ctrl_p(opts.get("file")))):
        return "invalid --file path"
    elif (not al_truthy(has_primary)):
        return "freestanding compilation requires at least one primary output (--out-obj, --out-elf, or --out-bin)"
    elif ((not (opts.get("base-addr") is None)) and (opts.get("bin") is None)):
        return "--base-addr requires --out-elf"
    elif ((not (opts.get("phys-addr") is None)) and (opts.get("bin") is None)):
        return "--phys-addr requires --out-elf"
    elif ((not (opts.get("entry") is None)) and (opts.get("bin") is None)):
        return "--entry requires --out-elf"
    elif ((not (opts.get("section") is None)) and (opts.get("out-obj") is None)):
        return "--section requires --out-obj"
    elif ((not (opts.get("ir-verify-bin") is None)) and (not al_truthy(opts.get("verify-ir")))):
        return "--ir-verify-bin requires --verify-ir"
    elif (not (xac_fs_leaf_align_err(opts) is None)):
        return xac_fs_leaf_align_err(opts)
    elif (not (xac_fs_trap_mode_err(opts) is None)):
        return xac_fs_trap_mode_err(opts)
    elif (not (serr is None)):
        return serr
    elif ((not (opts.get("sym-prefix") is None)) and
        al_truthy(xac_has_bad_path_ctrl_p(opts.get("sym-prefix")))):
        return "invalid --sym-prefix value (contains control characters)"
    else:
        return None

# Extract the final filename component of a POSIX path.
# local
def xac_fs_basename(path: str) -> str:
    n = al_len(path)
    idx = (xac_last_slash(path, al_wrap((n - 1))) if (n > 0) else -1)
    if (idx < 0):
        return path
    else:
        return al_sub(path, al_wrap((idx + 1)), n)

# Collect active freestanding outputs as #(key flag dest) entries in deterministic order.
# local
def xac_fs_collect_specs(opts: XacOpts, pairs: list[XacStrpair], acc: list[list[Any]]) -> list[list[Any]]:
    if (pairs is None):
        return reverse(acc)
    else:
        p = head(pairs)
        v = opts.get(head(p))
        return xac_fs_collect_specs(opts, tail(pairs), (acc if (v is None) else cons([head(p), tail(p), v], acc)))

# Return active freestanding output specs across all 6 output flags.
# local
def xac_fs_output_specs(opts: XacOpts) -> list[list[Any]]:
    return xac_fs_collect_specs(opts, [
        cons("out-obj", "--out-obj"),
        cons("bin", "--out-elf"),
        cons("out-bin", "--out-bin"),
        cons("emit-header", "--emit-header"),
        cons("emit-symmap", "--emit-symmap"),
        cons("emit-mir", "--emit-mir")
    ], None)

# Check whether two paths refer to the same file via raw equality, canonicalized path, or hard link.
# !caps: (!fs-ro !exec !try)
def xac_fs_paths_alias_p(p1: str, p2: str) -> bool:
    if al_equal(p1, p2):
        return True
    else:
        r1 = xac_realpath_missing(p1)
        r2 = xac_realpath_missing(p2)
        if (stringp(r1) and stringp(r2) and al_equal(r1, r2)):
            return True
        else:
            return xac_output_alias_p(p1, p2)

# Validate each output path against empty/control bytes, trailing slashes, symlinks, and directories.
# local
# !caps: (!fs-ro !exec !try)
def xac_fs_check_out_paths(specs: list[list[Any]]) -> Any:
    if (specs is None):
        return None
    else:
        sp = head(specs)
        flag = al_at(sp, 1)
        out_p = al_at(sp, 2)
        n = al_len(out_p)
        if (al_num_eq(n, 0) or al_truthy(xac_has_bad_path_ctrl_p(out_p))):
            return ("invalid " + flag + " path: " + out_p)
        elif al_num_eq(al_at(out_p, al_wrap((n - 1))), 47):
            return (flag + " path is a directory: " + out_p)
        elif al_truthy((
            lambda bn:
                (al_bool(al_num_eq(al_len(bn), 0)) or (al_equal(bn, ".") or al_equal(bn, "..")))
        )(xac_fs_basename(out_p))):
            return ("invalid " + flag + " path: " + out_p)
        else:
            shit = xac_path_symlink_hit(out_p)
            if (not (shit is None)):
                return ("Security error: refusing symlinked " + flag + " path: " + shit)
            elif al_truthy((lambda st: (nth(3, st) if al_truthy(st) else None))(xac_try_stat(out_p))):
                return (flag + " path is a directory: " + out_p)
            elif al_truthy((
                lambda lst:
                    (al_bool((not al_num_eq((nth(2, lst) & 61440), 32768))) if al_truthy(lst) else None)
            )(xac_try_lstat(out_p))):
                return ("Security error: refusing non-regular " + flag + " path: " + out_p)
            else:
                return xac_fs_check_out_paths(tail(specs))

# Compare one (flag . path) entry against every later entry for path aliasing.
# local
# !caps: (!fs-ro !exec !try)
def xac_fs_check_alias_one(entry: XacStrpair, rest: list[XacStrpair]) -> Any:
    if (rest is None):
        return None
    else:
        other = head(rest)
        if al_truthy(xac_fs_paths_alias_p(tail(entry), tail(other))):
            return ("path alias: " + head(entry) + " and " + head(other) + " refer to the same path (" + tail(entry) + ")")
        else:
            return xac_fs_check_alias_one(entry, tail(rest))

# Pairwise path-alias scan across all active input and output paths.
# local
# !caps: (!fs-ro !exec !try)
def xac_fs_check_alias_loop(entries: list[XacStrpair]) -> Any:
    if (entries is None):
        return None
    else:
        e = xac_fs_check_alias_one(head(entries), tail(entries))
        if (not (e is None)):
            return e
        else:
            return xac_fs_check_alias_loop(tail(entries))

# Convert #(key flag dest) output specs into (flag . dest) pairs for pairwise alias checking.
# local
def xac_fs_specs_to_pairs(specs: list[list[Any]], acc: list[XacStrpair]) -> list[XacStrpair]:
    if (specs is None):
        return reverse(acc)
    else:
        sp = head(specs)
        return xac_fs_specs_to_pairs(tail(specs), cons(cons(al_at(sp, 1), al_at(sp, 2)), acc))

# Check all freestanding output paths and pairwise aliases across --file and every requested output.
# local
# !caps: (!fs-ro !exec !try)
def xac_fs_check_paths_and_aliases(opts: XacOpts, specs: list[list[Any]]) -> Any:
    oerr = xac_fs_check_out_paths(specs)
    if (not (oerr is None)):
        return oerr
    else:
        out_pairs = xac_fs_specs_to_pairs(specs, None)
        file_p = opts.get("file")
        orig_f = opts.get("orig-file")
        e1 = xac_fs_check_alias_loop(cons(cons("--file", file_p), out_pairs))
        if ((not (e1 is None)) or (orig_f is None) or al_equal(orig_f, file_p)):
            return e1
        else:
            return xac_fs_check_alias_one(cons("--file", orig_f), out_pairs)

# Check that no freestanding output path aliases a resolved tool binary (compiler or alien-ir-verify).
# local
# !caps: (!fs-ro !exec !try)
def xac_fs_check_tool_alias(specs: list[list[Any]], tool_path: str, label: str) -> Any:
    if (specs is None):
        return None
    elif al_truthy(xac_fs_paths_alias_p(al_at(head(specs), 2), tool_path)):
        return (al_at(head(specs), 1) + " aliases the " + label + " binary (" + tool_path + ")")
    else:
        return xac_fs_check_tool_alias(tail(specs), tool_path, label)

# Pre-dispatch freestanding validation hook called from xa-cli-main before hosted conflict checks.
# !caps: (!fs-ro !exec !try)
def xac_fs_pre_err(opts: XacOpts) -> Any:
    verr = xac_fs_validate_opts(opts)
    if (not (verr is None)):
        return cons("cli", verr)
    else:
        perr = xac_fs_check_paths_and_aliases(opts, xac_fs_output_specs(opts))
        if (not (perr is None)):
            return cons("cli", perr)
        else:
            return None

# Clean up every temporary staging directory in dirs.
# local
# !caps: !exec
def xac_fs_rm_dirs(dirs: XacStrlist):
    if (dirs is None):
        return None
    else:
        xac_rm_temp_dir(head(dirs))
        return xac_fs_rm_dirs(tail(dirs))

# Allocate private sibling staging dirs and paths (#(key flag dest staged)) for every requested output.
# local
# !caps: (!fs-ro !exec !try)
def xac_fs_stage_alloc(specs: list[list[Any]], dmap: XacStrmap, dirs: XacStrlist, used: XacStrset, acc: list[list[Any]]) -> XacResult[Any]:
    if (specs is None):
        return cons(True, cons(dirs, reverse(acc)))
    else:
        sp = head(specs)
        dest = al_at(sp, 2)
        dkey = xac_dirname(dest)
        bn = xac_fs_basename(dest)
        existing_sd = dmap.get(dkey)
        reuse_ok = (stringp(existing_sd) and al_bool((not (xac_path_join(existing_sd, bn) in used))))
        if al_truthy(reuse_ok):
            spath = xac_path_join(existing_sd, bn)
            return xac_fs_stage_alloc(tail(specs), dmap, dirs, map_put(used, spath, True), cons([al_at(sp, 0), al_at(sp, 1), dest, spath], acc))
        else:
            dr = xac_build_staging_dir(dest)
            if (head(dr) is None):
                xac_fs_rm_dirs(dirs)
                return dr
            else:
                sd = tail(dr)
                spath = xac_path_join(sd, bn)
                dmap2 = (map_put(dmap, dkey, sd) if (existing_sd is None) else dmap)
                return xac_fs_stage_alloc(tail(specs), dmap2, cons(sd, dirs), map_put(used, spath, True), cons([al_at(sp, 0), al_at(sp, 1), dest, spath], acc))

# Find the staged path for an output key in staged specs, or nil if absent.
# local
def xac_fs_find_staged(staged: list[list[Any]], key: str) -> Any:
    if (staged is None):
        return None
    elif al_equal(al_at(head(staged), 0), key):
        return al_at(head(staged), 3)
    else:
        return xac_fs_find_staged(tail(staged), key)

# Append repeated flag/value pairs onto a reversed argv accumulator in original CLI order.
# local
def xac_fs_push_rep(rev: XacStrlist, flag: str, items: XacStrlist) -> XacStrlist:
    if (items is None):
        return rev
    else:
        return xac_fs_push_rep(cons(head(items), cons(flag, rev)), flag, tail(items))

# Append staged output flag/path pairs onto a reversed argv accumulator.
# local
def xac_fs_push_staged(rev: XacStrlist, staged: list[list[Any]]) -> XacStrlist:
    if (staged is None):
        return rev
    else:
        sp = head(staged)
        return xac_fs_push_staged(cons(al_at(sp, 3), cons(al_at(sp, 1), rev)), tail(staged))

# Append a list of optional (key . flag) string options onto a reversed argv accumulator.
# local
def xac_fs_push_kvs(opts: XacOpts, pairs: list[XacStrpair], rev: XacStrlist) -> XacStrlist:
    if (pairs is None):
        return rev
    else:
        p = head(pairs)
        return xac_fs_push_kvs(opts, tail(pairs), xac_push_opt_kv(rev, tail(p), opts.get(head(p))))

# Append a list of optional (key . flag) boolean options onto a reversed argv accumulator.
# local
def xac_fs_push_flags(opts: XacOpts, pairs: list[XacStrpair], rev: XacStrlist) -> XacStrlist:
    if (pairs is None):
        return rev
    else:
        p = head(pairs)
        return xac_fs_push_flags(opts, tail(pairs), xac_push_opt_flag(rev, tail(p), opts.get(head(p))))

# Build the compiler argv for freestanding xa-compile-air-obj-cli using staged output paths.
# local
def xac_fs_compile_argv(opts: XacOpts, compiler: str, staged: list[list[Any]], tmp_mir: Any) -> XacStrlist:
    r0 = reverse(
        [
            compiler,
            "--call",
            "xa-compile-air-obj-cli",
            "--",
            "--target",
            xac_target_name(opts),
            "--file",
            opts.get("file")
        ]
    )
    r1 = xac_push_opt_flag(r0, "--alien-s", opts.get("alien-s"))
    r2 = xac_fs_push_rep(r1, "--quoted-def", reverse(al_map_get_or(opts, "quoted-defs-rev", None)))
    r3 = xac_push_opt_kv(
        cons(("-O2" if al_truthy(opts.get("o2")) else "-O1"), r2),
        "--caps",
        opts.get("caps")
    )
    r4 = xac_fs_push_staged(r3, staged)
    __th_1 = (xac_push_opt_kv(r4, "--emit-mir", tmp_mir) if (not (tmp_mir is None)) else r4)
    __th_2 = xac_fs_push_kvs(opts, [
        cons("base-addr", "--base-addr"),
        cons("phys-addr", "--phys-addr"),
        cons("entry", "--entry"),
        cons("section", "--section"),
        cons("sym-prefix", "--sym-prefix"),
        cons("leaf-align", "--leaf-align"),
        cons("trap-mode", "--trap-mode")
    ], __th_1)
    __th_3 = xac_fs_push_flags(opts, [
        cons("allow-priv-isa", "--allow-priv-isa"),
        cons("allow-fp-simd", "--allow-fp-simd"),
        cons("verify-ir", "--verify-ir")
    ], __th_2)
    return reverse(__th_3)

# Confirm every requested output was written as a regular staged file before publication.
# local
# !caps: (!fs-ro !try)
def xac_fs_check_staged_files(staged: list[list[Any]]) -> Any:
    if (staged is None):
        return None
    elif (not al_truthy(xac_regular_file_p(al_at(head(staged), 3)))):
        return ("compiler produced no output for " + al_at(head(staged), 1))
    else:
        return xac_fs_check_staged_files(tail(staged))

# Publish every staged output to its destination via atomic sys-rename.
# local
# !caps: (!fs !try)
def xac_fs_publish_staged(staged: list[list[Any]]) -> Any:
    if (staged is None):
        return None
    elif (not al_truthy(sys_rename(al_at(head(staged), 3), al_at(head(staged), 2)))):
        return ("could not publish output: " + al_at(head(staged), 2))
    else:
        return xac_fs_publish_staged(tail(staged))

# Run independent Tier-B alien-ir-verify over the staged MIR dump before publishing any output.
# local
# !caps: (!io !fs !exec !try)
def xac_fs_run_ir_verify(opts: XacOpts, irv_bin: str, mir_path: str, t0: int) -> XacResult[int]:
    if (not al_truthy(xac_regular_file_p(mir_path))):
        return cons(None, xac_err_opts(opts, "verify-ir", "compiler produced no MIR dump for --verify-ir", 1, t0))
    else:
        r0 = reverse([irv_bin, "--target", xac_target_name(opts), "--air-file", mir_path, "--strict-unpriv"])
        ex = sys_exec(reverse(xac_push_opt_flag(r0, "--allow-priv-isa", opts.get("allow-priv-isa"))), "")
        rc = nth(0, ex)
        out = nth(1, ex)
        err = nth(2, ex)
        nrc = xac_norm_rc(rc)
        if al_num_eq(rc, 0):
            return cons(True, 0)
        else:
            frc = (1 if al_num_eq(nrc, 0) else nrc)
            return cons(
                None,
                (
                    xac_emit_json_err("verify-ir", xac_pick_err_msg(out, err, "alien-ir-verify failed"), frc, t0)
                    if al_truthy(opts.get("json"))
                    else (xac_forward_io(out, err), frc)[-1]
                )
            )

# Execute staged freestanding compile, optional independent MIR verification, and atomic publication.
# local
# !caps: (!io !fs !exec !try)
def xac_fs_exec_staged(opts: XacOpts, compiler: str, irv_bin: Any, staged: list[list[Any]], all_dirs: XacStrlist, tmp_mir: Any, t0: int) -> int:
    ex = sys_exec(xac_fs_compile_argv(opts, compiler, staged, tmp_mir), "")
    rc = nth(0, ex)
    out = nth(1, ex)
    err = nth(2, ex)
    if (not al_num_eq(rc, 0)):
        xac_fs_rm_dirs(all_dirs)
        return xac_emit_build_fail(opts, out, err, rc, "freestanding compilation failed", t0)
    else:
        miss_err = xac_fs_check_staged_files(staged)
        if (not (miss_err is None)):
            xac_fs_rm_dirs(all_dirs)
            if al_truthy(opts.get("json")):
                return xac_emit_json_err("compile", xac_pick_err_msg(out, err, miss_err), 1, t0)
            else:
                xac_forward_io(out, err)
                return xac_err(miss_err)
        else:
            mir_path = (tmp_mir if al_truthy(tmp_mir) else xac_fs_find_staged(staged, "emit-mir"))
            iv_res = (
                xac_fs_run_ir_verify(opts, irv_bin, mir_path, t0)
                if al_truthy(opts.get("verify-ir"))
                else cons(True, 0)
            )
            if (head(iv_res) is None):
                xac_fs_rm_dirs(all_dirs)
                return tail(iv_res)
            else:
                pub_err = xac_fs_publish_staged(staged)
                xac_fs_rm_dirs(all_dirs)
                if (not (pub_err is None)):
                    return xac_err_opts(opts, "compile", pub_err, 1, t0)
                else:
                    primary = al_or(opts.get("out-obj"), lambda: al_or(opts.get("bin"), lambda: opts.get("out-bin")))
                    xac_emit_build_ok(opts, primary, "freestanding", err, t0)
                    return 0

# Top-level freestanding target dispatcher: validate allowlist/aliases, resolve tools, stage, verify, and publish.
# !caps: (!io !fs !exec !try)
def xac_dispatch_freestanding(opts: XacOpts, self_dir: str, t0: int) -> int:
    pre = xac_fs_pre_err(opts)
    if (not (pre is None)):
        return xac_err_opts(opts, head(pre), tail(pre), 1, t0)
    else:
        file_p = opts.get("file")
        if (not al_truthy(xac_regular_file_p(file_p))):
            return xac_err_opts(opts, "cli", ("input file not found: " + file_p), 1, t0)
        else:
            specs = xac_fs_output_specs(opts)
            return xac_let_ok_with(
                e(xac_err_opts(opts, "compile", e, 1, t0)),
                (compiler(xac_resolve_compiler(opts, self_dir)))(),
                xac_let_ok_with(
                    e(xac_err_opts(opts, "verify-ir", e, 1, t0)),
                    (irv_bin(
                        (
                            xac_resolve_ir_verify_bin(opts, self_dir)
                            if al_truthy(opts.get("verify-ir"))
                            else cons(True, None)
                        )
                    ))(),
                    (
                        lambda t_err:
                            (
                                xac_err_opts(opts, "compile", t_err, 1, t0)
                                if (not (t_err is None))
                                else xac_let_ok_with(
                                    e(xac_err_opts(opts, "compile", e, 1, t0)),
                                    (st_pair(xac_fs_stage_alloc(specs, {}, None, {}, None)))(),
                                    (
                                        lambda sdirs, staged:
                                            xac_let_ok_with(
                                                e((xac_fs_rm_dirs(sdirs), xac_err_opts(opts, "compile", e, 1, t0))[-1]),
                                                (tmir(
                                                    (
                                                        xac_let_ok(
                                                            mdir(xac_mktemp_dir("xa_cli_fs_mir"))(),
                                                            cons(True, cons(mdir, xac_path_join(mdir, "verify.mir")))
                                                        )
                                                        if (al_truthy(opts.get("verify-ir")) and (opts.get("emit-mir") is None))
                                                        else cons(True, None)
                                                    )
                                                ))(),
                                                (
                                                    lambda all_dirs, tmp_mir:
                                                        xac_fs_exec_staged(opts, compiler, irv_bin, staged, all_dirs, tmp_mir, t0)
                                                )((sdirs if (tmir is None) else cons(head(tmir), sdirs)), (None if (tmir is None) else tail(tmir)))
                                            )
                                    )(head(st_pair), tail(st_pair))
                                )
                            )
                    )(al_or(
                            xac_fs_check_tool_alias(specs, compiler, "compiler"),
                            lambda: (xac_fs_check_tool_alias(specs, irv_bin, "ir verifier") if stringp(irv_bin) else None)
                        ))
                )
            )

# Positive allowlist of CLI option keys permitted for --lean --alien-s passthrough.
def xac_lean_alien_s_allowed_key_p(k: str) -> bool:
    return (
        al_equal(k, "lean") or
        (
            al_equal(k, "alien-s") or
            (
                al_equal(k, "file") or
                (
                    al_equal(k, "orig-file") or
                    (
                        al_equal(k, "sources-rev") or
                        (
                            al_equal(k, "quoted-defs-rev") or
                            (
                                al_equal(k, "standalone-leaves") or
                                (
                                    al_equal(k, "roots") or
                                    (
                                        al_equal(k, "lean-out") or
                                        (
                                            al_equal(k, "lean-out-flag") or
                                            (
                                                al_equal(k, "lean-module") or
                                                (
                                                    al_equal(k, "emit-prelude") or
                                                    (
                                                        al_equal(k, "import-prelude") or
                                                        (
                                                            al_equal(k, "prelude-module") or
                                                            (
                                                                al_equal(k, "mmio-model") or
                                                                (
                                                                    al_equal(k, "isa-oracle") or
                                                                    (
                                                                        al_equal(k, "model-unchecked-as-checked") or
                                                                        (
                                                                            al_equal(k, "check") or
                                                                            (
                                                                                al_equal(k, "verify-lean") or
                                                                                (
                                                                                    al_equal(k, "lean-exe") or
                                                                                    (
                                                                                        al_equal(k, "lean-bin") or
                                                                                        (
                                                                                            al_equal(k, "stats") or
                                                                                            (al_equal(k, "target") or (al_equal(k, "target-set") or al_equal(k, "json")))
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

# Validate --target and --isa-oracle consistency for --lean --alien-s (accepting only *-none targets).
# local
def xac_lean_alien_s_target_err(opts: XacOpts) -> Any:
    tgt = opts.get("target")
    oracle = opts.get("isa-oracle")
    if ((not (oracle is None)) and
        (not al_equal(oracle, "x86-64")) and
        (not al_equal(oracle, "aarch64"))):
        return ("invalid --isa-oracle value: " + oracle + " (expected x86-64 or aarch64)")
    elif (tgt is None):
        return None
    elif (not al_truthy(xac_freestanding_target_p(opts))):
        return ("--lean --alien-s does not support hosted --target " + tgt + " (use x86-64-none or aarch64-none)")
    elif (al_equal(tgt, "x86-64-none") and al_equal(oracle, "aarch64")):
        return "--target x86-64-none conflicts with --isa-oracle aarch64"
    elif (al_equal(tgt, "aarch64-none") and al_equal(oracle, "x86-64")):
        return "--target aarch64-none conflicts with --isa-oracle x86-64"
    else:
        return None

# Find the last index `<= i` of byte `b` in string `s`, or `-1` when absent.
# local
def xac_rfind_byte(s: str, i: int, b: int) -> int:
    if (i < 0):
        return -1
    elif al_num_eq(al_at(s, i), b):
        return i
    else:
        return xac_rfind_byte(s, al_wrap((i - 1)), b)

# Extract the file path prefix from a --source <path[:defs]> entry (splitting at the last `:`) and check if it aliases out-p.
# local
# !caps: (!fs-ro !exec !try)
def xac_lean_sources_alias_err(srcs: XacStrlist, out_p: str) -> Any:
    if (srcs is None):
        return None
    else:
        s = head(srcs)
        colon = xac_rfind_byte(s, al_wrap((al_len(s) - 1)), 58)
        p = (al_sub(s, 0, colon) if (colon > 0) else s)
        if (al_truthy(xac_fs_paths_alias_p(s, out_p)) or al_truthy(xac_fs_paths_alias_p(p, out_p))):
            return ("path alias: --source and --out refer to the same path (" + p + ")")
        else:
            return xac_lean_sources_alias_err(tail(srcs), out_p)

# Validate all --lean --alien-s options fail-closed (rejecting --opt, --no-typecheck, --strict-types, hosted --target).
# !caps: (!fs-ro !exec !try)
def xac_lean_alien_s_pre_err(opts: XacOpts) -> Any:
    terr = xac_lean_alien_s_target_err(opts)
    badk = xac_find_bad_opt_key(map_keys(opts), opts, xac_lean_alien_s_allowed_key_p)
    mmio = opts.get("mmio-model")
    file_p = opts.get("file")
    srcs = opts.get("sources-rev")
    out_p = opts.get("lean-out")
    serr = xac_fs_check_str_opts(opts, ["roots", "prelude-module", "lean-exe"])
    if al_truthy(opts.get("no-typecheck")):
        return cons("lean", "--lean --alien-s cannot be combined with --no-typecheck")
    elif al_truthy(opts.get("strict-types")):
        return cons("lean", "--lean --alien-s cannot be combined with --strict-types")
    elif al_truthy(opts.get("opt")):
        return cons("lean", "--lean --alien-s cannot be combined with --opt")
    elif (not (terr is None)):
        return cons("lean", terr)
    elif (not (badk is None)):
        return cons("lean", ("--lean --alien-s cannot be combined with " + xac_fs_flag_name(opts, badk)))
    elif (not (serr is None)):
        return cons("lean", serr)
    elif ((not (mmio is None)) and (not al_equal(mmio, "trace")) and (not al_equal(mmio, "ram"))):
        return cons("lean", ("invalid --mmio-model value: " + mmio + " (expected trace or ram)"))
    elif ((not (opts.get("prelude-module") is None)) and (not al_truthy(opts.get("import-prelude")))):
        return cons("lean", "--prelude-module requires --import-prelude")
    elif ((not (file_p is None)) and (not (srcs is None))):
        return cons("lean", "--file and --source are mutually exclusive")
    elif ((not al_truthy(opts.get("emit-prelude"))) and (file_p is None) and (srcs is None)):
        return cons("lean", "--lean --alien-s requires --file <path>, --source <spec>, or --emit-prelude")
    elif (al_truthy(opts.get("check")) and (out_p is None)):
        return cons("lean", "--check requires --out <path>")
    elif ((not (opts.get("lean-out-flag") is None)) and
        (not al_equal(opts.get("lean-out-flag"), "--out"))):
        return cons("lean", ("--lean --alien-s accepts only --out (got " + opts.get("lean-out-flag") + ")"))
    elif ((not (out_p is None)) and
        (al_num_eq(al_len(out_p), 0) or al_truthy(xac_has_bad_path_ctrl_p(out_p)))):
        return cons("lean", ("invalid --out path: " + out_p))
    elif ((not (out_p is None)) and
        (not al_truthy(opts.get("check"))) and
        (not (xac_path_symlink_hit(out_p) is None))):
        return cons("lean", ("Security error: refusing symlinked --out path: " + xac_path_symlink_hit(out_p)))
    elif ((not (out_p is None)) and
        (not al_truthy(opts.get("check"))) and
        al_truthy((lambda st: (nth(3, st) if al_truthy(st) else None))(xac_try_stat(out_p)))):
        return cons("lean", ("--out path is a directory: " + out_p))
    elif ((not (file_p is None)) and
        (not (out_p is None)) and
        al_truthy(xac_fs_paths_alias_p(file_p, out_p))):
        return cons("lean", ("path alias: --file and --out refer to the same path (" + file_p + ")"))
    elif ((not (srcs is None)) and
        (not (out_p is None)) and
        (not (xac_lean_sources_alias_err(srcs, out_p) is None))):
        return cons("lean", xac_lean_sources_alias_err(srcs, out_p))
    else:
        return None

# Build direct alien-lean argv for --lean --alien-s (mapping --lean-exe to alien-lean --lean and forwarding --target as --isa-oracle).
# local
def xac_lean_alien_s_argv(opts: XacOpts, lean_bin: str) -> XacStrlist:
    r0 = reverse([lean_bin, "--alien-s"])
    r1 = xac_push_opt_kv(r0, "--file", opts.get("file"))
    r2 = xac_fs_push_rep(r1, "--source", reverse(al_map_get_or(opts, "sources-rev", None)))
    tgt = opts.get("target")
    oracle = al_or(
        opts.get("isa-oracle"),
        lambda: ("x86-64" if al_equal(tgt, "x86-64-none") else ("aarch64" if al_equal(tgt, "aarch64-none") else None))
    )
    opts2 = (opts if (oracle is None) else map_put(opts, "isa-oracle", oracle))
    __th_1 = None
    __th_2 = al_map_get_or(opts, "quoted-defs-rev", __th_1)
    __th_3 = reverse(__th_2)
    __th_4 = xac_fs_push_rep(r2, "--quoted-def", __th_3)
    __th_5 = xac_fs_push_kvs(opts2, [
        cons("roots", "--roots"),
        cons("lean-out", "--out"),
        cons("lean-module", "--module"),
        cons("prelude-module", "--prelude-module"),
        cons("mmio-model", "--mmio-model"),
        cons("isa-oracle", "--isa-oracle"),
        cons("lean-exe", "--lean")
    ], __th_4)
    __th_6 = xac_fs_push_flags(opts, [
        cons("standalone-leaves", "--standalone-leaves"),
        cons("emit-prelude", "--emit-prelude"),
        cons("import-prelude", "--import-prelude"),
        cons("model-unchecked-as-checked", "--model-unchecked-as-checked"),
        cons("check", "--check"),
        cons("verify-lean", "--verify-lean"),
        cons("stats", "--stats")
    ], __th_5)
    return reverse(__th_6)

# Handle --lean --alien-s directly by forwarding all Typed Alien-S flags to build/alien-lean.
# !caps: (!io !fs !exec !try)
def xac_do_lean_alien_s(opts: XacOpts, self_dir: str, t0: int) -> int:
    pre = xac_lean_alien_s_pre_err(opts)
    if (not (pre is None)):
        return xac_err_opts(opts, head(pre), tail(pre), 1, t0)
    else:
        file_p = opts.get("file")
        if ((not (file_p is None)) and (not al_truthy(xac_regular_file_p(file_p)))):
            return xac_err_opts(opts, "lean", ("input file not found: " + file_p), 1, t0)
        else:
            return xac_let_ok_with(
                e(xac_err_opts(opts, "lean", e, 1, t0)),
                (lean_bin(xac_resolve_lean_bin(opts, self_dir)))(),
                (
                    lambda ex:
                        (
                            lambda rc:
                                (
                                    lambda out:
                                        (
                                            lambda err:
                                                (
                                                    lambda nrc:
                                                        (
                                                            lambda label:
                                                                (
                                                                    (
                                                                        (print(
                                                                            bytes_concat(
                                                                                [
                                                                                    "{\"ok\":true,\"stage\":\"lean\",\"file\":",
                                                                                    xac_json_str(label),
                                                                                    ",\"stdout\":",
                                                                                    xac_json_str(out),
                                                                                    ",\"stderr\":",
                                                                                    xac_json_str(err),
                                                                                    ",\"rc\":0,\"ms\":",
                                                                                    xac_format_ms((sys_time_ns() - t0)),
                                                                                    "}"
                                                                                ]
                                                                            )
                                                                        ), 0)[-1]
                                                                        if al_num_eq(rc, 0)
                                                                        else xac_emit_json_err("lean", xac_pick_err_msg(out, err, "alien-lean failed"), nrc, t0)
                                                                    )
                                                                    if al_truthy(opts.get("json"))
                                                                    else (xac_forward_io(out, err), nrc)[-1]
                                                                )
                                                        )(al_or(xac_orig_label(opts, "file"), lambda: ""))
                                                )(xac_norm_rc(rc))
                                        )(nth(2, ex))
                                )(nth(1, ex))
                        )(nth(0, ex))
                )(sys_exec(xac_lean_alien_s_argv(opts, lean_bin), ""))
            )

