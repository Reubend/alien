# [Alien pure view (python) | 40 fns, 0 structs | 18 effectful]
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

# The --self-test usage line, counted from the live suites so it cannot drift: AIR/M4b targets, -O2 AIR targets,
# the AIR regress jobs (each xav-air-reg3-tags source air/m4b/-O2, plus reg_gql and reg_tailfall air/m4b), AIR
# negatives (including the 2 extra trailing-form and handler-omit checks), gcd units and stub-hoist pass units.
def xav_self_test_usage() -> str:
    return ("  --self-test         Run AIR/MIR (" + str(xav_list_len(xav_air_self_test_targets())) + "x2+" + str(xav_list_len(xav_air_o2_self_test_targets())) + "xO2 + " + str(al_wrap((al_wrap((3 * xav_list_len(xav_air_reg3_tags()))) + 4))) + " regress + " + str(al_wrap((xav_list_len(xav_air_negative_tests()) + 2))) + " neg), " + str(xav_list_len(xav_gcd_unit_cases())) + " gcd + " + str(xav_list_len(xav_sh_unit_cases())) + " stub-hoist + " + str(xav_list_len(xcl_unit_cases())) + " ct-leaf units & encoder cross-check")

# Print CLI usage and option descriptions for alien-ir-verify.
# !caps: !io
def xav_print_help():
    print("Alien Pure Native AIR/MIR CFG Verifier & 0..179 (177-Opcode) Encoder Cross-Checker")
    print("")
    print("Usage: alien-ir-verify [options]")
    print("  --file <aln>        Dump & verify AIR-H/AIR-L CFG/SSA/P1 and x86-64/AArch64 MIR at -O1 and -O2")
    print("  --lib-dir <dir>     Library modules of a --file importing modules it does not define (flattened by the")
    print("                      sibling alien CLI, modules beside the file first; default: the lib/ beside this tool)")
    print("  --arch <arch>       Target architecture for --file / --air-file: x86-64 (default) or aarch64")
    print("  --target <triple>   Target triple: hosted (x86_64-linux, x86-64-linux, aarch64-linux) or freestanding")
    print("                      (x86-64-none, x86_64-none, x86_64-unknown-none, x86-64-unknown-none, x86_64-none-elf,")
    print("                       aarch64-none, arm64-none, aarch64-unknown-none, aarch64-none-elf)")
    print("  --air-file <dump>   Directly verify a dumped AIR, x86-64 MIR, or AArch64 MIR S-expression file")
    print("  --verify-elf-mir <elf>  Bind a closed packed x86-64 ELF to --air-file <mir> under strict MIR policy")
    print("  --strict-unpriv     Enforce Tier B capability-free MIR policy (reject FFI, JIT, I/O, and effectful closures)")
    print("  --allow-priv-isa    With --strict-unpriv: permit only the narrow Typed Alien-S l.isa MIR lowering matrix")
    print("  --check-encoder     Run exhaustive opcode size + ELF64 vs GAS cross-check")
    print("  --ct-check <fn>:<i,j,...>")
    print("                      Two-level constant-time taint check of <fn> with secret parameters i,j,... over")
    print("                      AIR-L (Level A) and post-RA x86-64 or AArch64 (--arch aarch64) MIR (Level B) of --file")
    print("                      (-O1 and -O2) or --air-file (an xa-air-a64-mir-dump selects the AArch64 model)")
    print("                      Repeatable; one value may also list several specs (a:0s,1s,b:0x). Each report shows")
    print("                      ISA, -O level, function, secret parameters and, per violation, its class and a fix hint;")
    print("                      the exit code is nonzero on any violation, so one line can gate CI")
    print("  --ct-check-all      With --file: check every def whose ;; docblock has a ';; ct-check: <i,j,...>' line")
    print("                      (a ';; ct-declassify' docblock line declassifies that def)")
    print("  --ct-declassify <fn> Allow secret branches in <fn> that only select its returned value (repeatable)")
    print("  --ct-level <a|b|both> Restrict --ct-check to one level (default: both)")
    print("  --ct-leaf <elf>     Decode and audit the machine code of every hand-emitted crypto leaf symbol of a -g")
    print("                      x86-64 or AArch64 ELF: allowlisted opcodes, no secret branches or addresses, wiped")
    print("                      vector registers and stack frame at every ret")
    print("  --ct-leaf-hex <hex> Audit a raw instruction stream for --arch (default x86-64)")
    print("  --leaf <sym>        With --ct-leaf: audit exactly these symbols (repeatable, each must exist); with")
    print("                      --ct-leaf-hex: use the policy of this known leaf")
    print(xav_self_test_usage())
    print("  --selftest          Alias for --self-test")
    print("  --jobs <N>          Parallel worker threads for --self-test (1..16, default: 8)")
    print("  --compiler <path>   Compiler binary (default: next to this executable)")
    print("  --legacy-dump       Accept historical -v1 MIR dump roots (reserved; no gate passes it)")
    print("  --strict-binding    Reject an AArch64 csp-v1 AIR binding the post-emission passes left inconsistent")
    print("  --image <exe>       Verify linked x86-64 ELF against --air-file <dump> (rt-air-v1) or inspect layout with --x64-edge-table")
    print("  --x64-edge-table    Print the x86-64 lowering edge table and check that every row is well formed")
    print("  --verbose, -v       Print per-target verification details")
    print("  --help, -h          Show this help message")
    return 0

# Default helper binaries are siblings of this executable (kernel view via /proc, symlinks
# resolved), never CWD-relative: running a tool inside an untrusted checkout must not
# execute that checkout's build/ binaries.  Explicit --flag <path> overrides still win.
# Find the index of the final '/' separator in a path string, or -1 if none.
def xav_last_slash(s: str, i: int) -> int:
    if (i < 0):
        return -1
    elif al_num_eq(al_at(s, i), 47):
        return i
    else:
        return xav_last_slash(s, al_wrap((i - 1)))

# Resolve the directory containing the running verifier binary via /proc/$PPID/exe.
# !caps: !exec
def xav_self_dir():
    ex = sys_exec(["/bin/sh", "-c", "/bin/readlink -f \"/proc/$PPID/exe\" 2>/dev/null"], "")
    raw = nth(1, ex)
    n0 = al_len(raw)
    out = (
        al_sub(raw, 0, al_wrap((n0 - 1)))
        if ((n0 > 0) and al_num_eq(al_at(raw, al_wrap((n0 - 1))), 10))
        else raw
    )
    n = al_len(out)
    if (al_num_eq(nth(0, ex), 0) and (n > 1) and al_num_eq(al_at(out, 0), 47)):
        i = xav_last_slash(out, al_wrap((n - 1)))
        if (i > 0):
            return al_sub(out, 0, i)
        else:
            return "/"
    else:
        return None

# Build a sibling binary path under the verifier's own install directory.
def xav_default_path(dir, name: str) -> str:
    if (dir is None):
        return ""
    elif al_equal(dir, "/"):
        return ("/" + name)
    else:
        return (dir + "/" + name)

# Populate the default sibling alien-compiler path when --compiler was not supplied.
# !caps: !exec
def xav_fill_defaults(cfg: XaiCfgMap) -> XaiCfgMap:
    if (cfg.get("compiler") is None):
        return map_put(cfg, "compiler", xav_default_path(xav_self_dir(), "alien-compiler"))
    else:
        return cfg

# Construct the default CLI configuration map before argument parsing.
def xav_default_cfg() -> XaiCfgMap:
    m = {}
    m_2 = map_put(m, "file", None)
    m_3 = map_put(m_2, "lib-dir", None)
    m_4 = map_put(m_3, "air-file", None)
    m_5 = map_put(m_4, "elf-mir", None)
    m_6 = map_put(m_5, "check-encoder", None)
    m_7 = map_put(m_6, "self-test", None)
    m_8 = map_put(m_7, "compiler", None)
    m_9 = map_put(m_8, "jobs", 8)
    m_10 = map_put(m_9, "verbose", None)
    m_11 = map_put(m_10, "strict-unpriv", None)
    m_12 = map_put(m_11, "allow-priv-isa", None)
    m_13 = map_put(m_12, "arch", "x86-64")
    m_14 = map_put(m_13, "arch-explicit", None)
    m_15 = map_put(m_14, "arch-val", None)
    m_16 = map_put(m_15, "target-val", None)
    m_17 = map_put(m_16, "target-arch", None)
    m_18 = map_put(m_17, "fs-target", None)
    m_19 = map_put(m_18, "help", None)
    m_20 = map_put(m_19, "ct-specs", None)
    m_21 = map_put(m_20, "ct-declass", None)
    m_22 = map_put(m_21, "ct-level", "both")
    m_23 = map_put(m_22, "ct-leaf", None)
    m_24 = map_put(m_23, "ct-leaf-hex", None)
    m_25 = map_put(m_24, "leaves", None)
    return m_25

# Parse a strictly positive decimal integer string for --jobs (capped at 16 to avoid 61-bit wraparound), returning nil on non-digits or overflow.
def xav_parse_pos_int_loop(s: str, i: int, n: int, acc: int):
    if (acc > 16):
        return None
    elif (i >= n):
        return acc
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            return xav_parse_pos_int_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))))
        else:
            return None

# Map a supported hosted or freestanding `--target` triple string to `(arch . fs-target-p)`, or nil when unknown.
def xav_parse_target_triple(s: str) -> tuple[str, bool] | None:
    if (al_equal(s, "x86_64-linux") or al_equal(s, "x86-64-linux")):
        return cons("x86-64", None)
    elif al_equal(s, "aarch64-linux"):
        return cons("aarch64", None)
    elif (al_equal(s, "x86-64-none") or
        al_equal(s, "x86_64-none") or
        al_equal(s, "x86_64-unknown-none") or
        al_equal(s, "x86-64-unknown-none") or
        al_equal(s, "x86_64-none-elf")):
        return cons("x86-64", True)
    elif (al_equal(s, "aarch64-none") or
        al_equal(s, "arm64-none") or
        al_equal(s, "aarch64-unknown-none") or
        al_equal(s, "aarch64-none-elf")):
        return cons("aarch64", True)
    else:
        return None

# Parse CLI flags and option values into the configuration map, rejecting unknown or incomplete flags.
def xav_parse_args_loop(args: XaiStrList, cfg: XaiCfgMap) -> tuple[bool, Any]:
    if (args is None):
        if al_truthy(cfg.get("help")):
            return cons(True, cfg)
        elif (al_truthy(cfg.get("allow-priv-isa")) and (not al_truthy(cfg.get("strict-unpriv")))):
            return cons(None, "--allow-priv-isa requires --strict-unpriv")
        elif (al_truthy(cfg.get("allow-priv-isa")) and (not al_truthy(cfg.get("fs-target")))):
            return cons(None, "--allow-priv-isa requires a freestanding *-none --target (x86-64-none or aarch64-none)")
        elif (al_truthy(cfg.get("fs-target")) and (not al_truthy(cfg.get("strict-unpriv")))):
            return cons(None, ("freestanding --target " + str(cfg.get("target-val")) + " requires --strict-unpriv"))
        else:
            return cons(True, cfg)
    else:
        a = head(args)
        rem = tail(args)
        if (al_equal(a, "--help") or al_equal(a, "-h")):
            return xav_parse_args_loop(rem, map_put(cfg, "help", True))
        elif al_equal(a, "--verbose"):
            return xav_parse_args_loop(rem, map_put(cfg, "verbose", True))
        elif al_equal(a, "-v"):
            return xav_parse_args_loop(rem, map_put(cfg, "verbose", True))
        elif al_equal(a, "--strict-unpriv"):
            return xav_parse_args_loop(rem, map_put(cfg, "strict-unpriv", True))
        elif al_equal(a, "--allow-priv-isa"):
            return xav_parse_args_loop(rem, map_put(cfg, "allow-priv-isa", True))
        elif al_equal(a, "--arch"):
            if ((rem is None) or (not (al_equal(head(rem), "x86-64") or al_equal(head(rem), "aarch64")))):
                return cons(None, "invalid --arch value (expected x86-64 or aarch64)")
            else:
                av = head(rem)
                tv = cfg.get("target-val")
                if (not (cfg.get("arch-val") is None)):
                    return cons(None, "duplicate --arch flag")
                elif ((not (tv is None)) and (not al_equal(av, cfg.get("target-arch")))):
                    return cons(None, ("--arch " + av + " conflicts with --target " + tv))
                elif ((not (tv is None)) and al_truthy(cfg.get("fs-target"))):
                    return cons(None, ("--arch cannot override freestanding --target " + tv))
                else:
                    return xav_parse_args_loop(tail(rem), map_put(map_put(map_put(cfg, "arch", av), "arch-explicit", True), "arch-val", av))
        elif al_equal(a, "--target"):
            tp = (xav_parse_target_triple(head(rem)) if pairp(rem) else None)
            if (tp is None):
                return cons(
                    None,
                    "invalid --target value (expected x86_64-linux, x86-64-linux, aarch64-linux, x86-64-none, or aarch64-none)"
                )
            else:
                tv = head(rem)
                av = cfg.get("arch-val")
                if (not (cfg.get("target-val") is None)):
                    return cons(None, "duplicate --target flag")
                elif ((not (av is None)) and (not al_equal(head(tp), av))):
                    return cons(None, ("--target " + tv + " conflicts with --arch " + av))
                elif ((not (av is None)) and al_truthy(tail(tp))):
                    return cons(None, ("--arch cannot be combined with freestanding --target " + tv))
                else:
                    return xav_parse_args_loop(tail(rem), map_put(map_put(map_put(map_put(map_put(cfg, "arch", head(tp)), "arch-explicit", True), "fs-target", tail(tp)), "target-val", tv), "target-arch", head(tp)))
        elif al_equal(a, "--check-encoder"):
            return xav_parse_args_loop(rem, map_put(cfg, "check-encoder", True))
        elif (al_equal(a, "--self-test") or al_equal(a, "--selftest")):
            return xav_parse_args_loop(rem, map_put(cfg, "self-test", True))
        elif al_equal(a, "--jobs"):
            if (rem is None):
                return cons(None, "missing value for --jobs")
            else:
                sv = head(rem)
                jv = (None if al_num_eq(al_len(sv), 0) else xav_parse_pos_int_loop(sv, 0, al_len(sv), 0))
                if ((jv is None) or (jv < 1) or (jv > 16)):
                    return cons(None, ("invalid --jobs value (expected 1..16): " + sv))
                else:
                    return xav_parse_args_loop(tail(rem), map_put(cfg, "jobs", jv))
        elif al_equal(a, "--file"):
            if (rem is None):
                return cons(None, "missing value for --file")
            else:
                return xav_parse_args_loop(tail(rem), map_put(cfg, "file", head(rem)))
        elif al_equal(a, "--lib-dir"):
            if (rem is None):
                return cons(None, "missing value for --lib-dir")
            else:
                return xav_parse_args_loop(tail(rem), map_put(cfg, "lib-dir", head(rem)))
        elif al_equal(a, "--air-file"):
            if ((rem is None) or al_truthy(cfg.get("air-file"))):
                return cons(None, "expected one --air-file <dump>")
            else:
                return xav_parse_args_loop(tail(rem), map_put(cfg, "air-file", head(rem)))
        elif al_equal(a, "--verify-elf-mir"):
            if ((rem is None) or al_truthy(cfg.get("elf-mir"))):
                return cons(None, "expected one --verify-elf-mir <elf>")
            else:
                return xav_parse_args_loop(tail(rem), map_put(cfg, "elf-mir", head(rem)))
        elif al_equal(a, "--ct-check"):
            if (rem is None):
                return cons(None, "missing value for --ct-check")
            else:
                return xav_parse_args_loop(tail(rem), map_put(cfg, "ct-specs", xav_append_fast(cfg.get("ct-specs"), xav_ct_split_specs(head(rem)))))
        elif al_equal(a, "--ct-check-all"):
            return xav_parse_args_loop(rem, map_put(cfg, "ct-all", True))
        elif al_equal(a, "--ct-declassify"):
            if (rem is None):
                return cons(None, "missing value for --ct-declassify")
            else:
                return xav_parse_args_loop(tail(rem), map_put(cfg, "ct-declass", cons(head(rem), cfg.get("ct-declass"))))
        elif al_equal(a, "--ct-level"):
            if ((rem is None) or
                (not (al_equal(head(rem), "a") or al_equal(head(rem), "b") or al_equal(head(rem), "both")))):
                return cons(None, "invalid --ct-level value (expected a, b or both)")
            else:
                return xav_parse_args_loop(tail(rem), map_put(cfg, "ct-level", head(rem)))
        elif al_equal(a, "--ct-leaf"):
            if (rem is None):
                return cons(None, "missing value for --ct-leaf")
            else:
                return xav_parse_args_loop(tail(rem), map_put(cfg, "ct-leaf", head(rem)))
        elif al_equal(a, "--ct-leaf-hex"):
            if (rem is None):
                return cons(None, "missing value for --ct-leaf-hex")
            else:
                return xav_parse_args_loop(tail(rem), map_put(cfg, "ct-leaf-hex", head(rem)))
        elif al_equal(a, "--leaf"):
            if (rem is None):
                return cons(None, "missing value for --leaf")
            else:
                return xav_parse_args_loop(tail(rem), map_put(cfg, "leaves", xav_append_fast(cfg.get("leaves"), [head(rem)])))
        elif al_equal(a, "--compiler"):
            if (rem is None):
                return cons(None, "missing value for --compiler")
            else:
                return xav_parse_args_loop(tail(rem), map_put(cfg, "compiler", head(rem)))
        elif al_equal(a, "--legacy-dump"):
            return xav_parse_args_loop(rem, map_put(cfg, "legacy-dump", True))
        elif al_equal(a, "--strict-binding"):
            return xav_parse_args_loop(rem, map_put(cfg, "strict-binding", True))
        elif al_equal(a, "--image"):
            if ((rem is None) or al_truthy(cfg.get("image"))):
                return cons(None, "expected one --image <exe>")
            else:
                return xav_parse_args_loop(tail(rem), map_put(cfg, "image", head(rem)))
        elif al_equal(a, "--x64-edge-table"):
            return xav_parse_args_loop(rem, map_put(cfg, "x64-edge-table", True))
        else:
            return cons(None, ("unknown argument: " + a))

# Clean up the scratch directory, print timed PASS/FAIL summary, and return exit code 0 or 1.
# !caps: (!io !fs-ro !exec)
def xav_finish(td, t0, ok_p: bool, msg: str) -> int:
    _rm = xav_rm_rf(td)
    ms = xav_ms_since(t0)
    if al_truthy(ok_p):
        print(("IR-VERIFY PASS (" + str(ms) + " ms): " + msg))
        return 0
    else:
        xav_write_stderr(("IR-VERIFY FAIL (" + str(ms) + " ms): " + msg + "\n"))
        return 1

# Lowercase name of the symbol `x`, or nil.
def xav_sym_name(x) -> str | None:
    if symbolp(x):
        return string_downcase(str(x))
    else:
        return None

# Explicit-stack collector for module names defined and imported across nested `(module ...)` forms.
# local
def xav_mod_names_stk(fs, stk, dm: dict[str, bool], im: list[Any]) -> tuple[dict[str, bool], list[Any]]:
    if (not pairp(fs)):
        if (stk is None):
            return cons(dm, im)
        else:
            return xav_mod_names_stk(head(stk), tail(stk), dm, im)
    else:
        f = head(fs)
        rem = tail(fs)
        h = (xav_sym_name(head(f)) if pairp(f) else None)
        nm = (xav_sym_name(nth(1, f)) if (stringp(h) and pairp(tail(f))) else None)
        if (al_equal(h, "import") and stringp(nm)):
            return xav_mod_names_stk(rem, stk, dm, cons(nm, im))
        elif (al_equal(h, "module") and stringp(nm)):
            return xav_mod_names_stk(tail(tail(f)), (cons(rem, stk) if pairp(rem) else stk), map_put(dm, nm, True), im)
        else:
            return xav_mod_names_stk(rem, stk, dm, im)

# Module names the forms `fs` define and import, as (defined-set . imported-list).
def xav_mod_names(fs, dm: dict[str, bool], im: list[Any]) -> tuple[dict[str, bool], list[Any]]:
    return xav_mod_names_stk(fs, None, dm, im)

# True when some name of `im` is missing from defined-module set `dm`.
def xav_names_missing_p(im, dm: dict[str, bool]) -> bool:
    if (im is None):
        return None
    elif (head(im) in dm):
        return xav_names_missing_p(tail(im), dm)
    else:
        return True

# True when the source file `lp` reads and parses and imports a module that it does not define itself (modules
# defined in the same file are resolved by the compiler, so such a file is verified as is).
# !caps: (!fs-ro !try)
def xav_file_imports_p(lp: str) -> bool:
    rf = xa_try((lambda : read_file(lp)))
    return (
        (
            (
                lambda pr:
                    (
                        (
                            (lambda r: xav_names_missing_p(tail(r), head(r)))(xav_mod_names(al_at(pr, 1), {}, None))
                            if al_eq(al_at(pr, 0), sym("ok"))
                            else None
                        )
                        if vecp(pr)
                        else None
                    )
            )(xa_try((lambda : parse_lisp(al_at(rf, 1)))))
            if al_eq(al_at(rf, 0), sym("ok"))
            else None
        )
        if vecp(rf)
        else None
    )

# Executable `alien` CLI beside the compiler `comp`, else beside this verifier, else nil (never a CWD-relative
# binary, like every other default helper of this tool).
# !caps: (!fs-ro !exec !try)
def xav_sibling_cli(comp: str) -> str | None:
    i = xav_last_slash(comp, al_wrap((al_len(comp) - 1)))
    p1 = ((al_sub(comp, 0, i) + "/alien") if (i > 0) else ("/alien" if al_num_eq(i, 0) else ""))
    p2 = xav_default_path(xav_self_dir(), "alien")
    if ((al_len(p1) > 0) and al_truthy(xav_executable_p(p1))):
        return p1
    elif ((al_len(p2) > 0) and al_truthy(xav_executable_p(p2))):
        return p2
    else:
        return None

# Library directory for flattening imports: --lib-dir, else the `lib` directory beside this verifier's directory (the
# repository's lib/ for build/alien-ir-verify) when it exists, else nil (modules beside the source only).
# !caps: (!fs-ro !exec !try)
def xav_lib_dir(cfg: XaiCfgMap) -> str | None:
    if (not (cfg.get("lib-dir") is None)):
        return cfg.get("lib-dir")
    else:
        sd = xav_self_dir()
        i = (-1 if (sd is None) else xav_last_slash(sd, al_wrap((al_len(sd) - 1))))
        p = ((al_sub(sd, 0, i) + "/lib") if (i > 0) else "")
        sr = (xa_try((lambda : sys_stat(p))) if (al_len(p) > 0) else None)
        st = (al_at(sr, 1) if (vecp(sr) and al_eq(al_at(sr, 0), sym("ok"))) else None)
        if ((not (st is None)) and al_truthy(nth(3, st))):
            return p
        else:
            return None

# The configuration the --file dump steps use. The compiler resolves no module paths, so a source that imports a
# module it does not define is first flattened to one file by the `alien` CLI (`--expand-macros`, modules beside the
# source, then the library directory) under `td`; "file" then names that copy and "file-label" the original. Returns
# (ok . cfg-or-msg).
# !caps: (!fs-ro !exec !try)
def xav_resolve_file_cfg(cfg: XaiCfgMap, td: str) -> tuple[bool, Any]:
    lp = cfg.get("file")
    if ((lp is None) or
        (not al_truthy(xav_file_exists_p(lp))) or
        (not al_truthy(xav_file_imports_p(lp)))):
        return cons(True, cfg)
    else:
        cli = xav_sibling_cli(cfg.get("compiler"))
        ld = xav_lib_dir(cfg)
        out = xav_path_join(td, "flat_src.aln")
        if (cli is None):
            return cons(
                None,
                (lp + " imports modules, but no alien CLI was found next to the compiler or this verifier")
            )
        else:
            ok, msg = xav_run_cmd(
    append(
        [cli, "--compiler", cfg.get("compiler")],
        (None if (ld is None) else ["--lib-dir", ld]),
        ["--file", lp, "--expand-macros", "--out", out]
    ),
    ("flatten imports of " + lp)
)
            if al_truthy(ok):
                return cons(True, map_put(map_put(cfg, "file", out), "file-label", lp))
            else:
                return cons(None, ((msg + " (pass --lib-dir <dir> for library modules)") if (ld is None) else msg))

# The --file path to report: the original source when its flattened copy is the one verified.
def xav_file_label(cfg: XaiCfgMap) -> str:
    if (cfg.get("file-label") is None):
        return cfg.get("file")
    else:
        return cfg.get("file-label")

# Verify a source file's AIR-H, AIR-L, and MIR in both baseline and shaken -O2 builds.
# !caps: (!io !fs-ro !exec !try)
def xav_run_file_mode(cfg: XaiCfgMap, td: str, t0) -> int:
    comp = cfg.get("compiler")
    lp = cfg.get("file")
    lbl = xav_file_label(cfg)
    if (not al_truthy(xav_file_exists_p(lp))):
        return xav_finish(td, t0, None, ("source file not found: " + lp))
    else:
        rt_tbls = xav_make_rt_tables_opts(cfg.get("strict-unpriv"))
        ok1, m1, af1, mf1, mi1 = xav_verify_lisp_air_rt(comp, lp, td, "file_air", None, rt_tbls)
        if (ok1 is None):
            return xav_finish(td, t0, None, (lbl + " (AIR): " + m1))
        else:
            ok2, m2, af2, mf2, mi2 = xav_verify_lisp_air_rt(comp, lp, td, "file_m4b", True, rt_tbls)
            if (ok2 is None):
                return xav_finish(td, t0, None, (lbl + " (AIR m4b): " + m2))
            else:
                ok3, m3, af3, mf3, mi3 = xav_verify_lisp_air_o2_rt(comp, lp, td, "file_air_o2", rt_tbls)
                if (ok3 is None):
                    return xav_finish(td, t0, None, (lbl + " (AIR -O2): " + m3))
                else:
                    ok4, m4, af4, mf4, mi4 = xav_verify_lisp_air_m4b_o2_rt(comp, lp, td, "file_air_m4b_o2", rt_tbls)
                    if (ok4 is None):
                        return xav_finish(td, t0, None, (lbl + " (AIR m4b -O2): " + m4))
                    else:
                        return xav_finish(td, t0, True, ("file=" + lbl + " air(air_fns=" + str(af1) + ",mir_fns=" + str(mf1) + ",mir_insts=" + str(mi1) + ")" + " air-m4b(air_fns=" + str(af2) + ",mir_fns=" + str(mf2) + ",mir_insts=" + str(mi2) + ")" + " air-o2(air_fns=" + str(af3) + ",mir_fns=" + str(mf3) + ",mir_insts=" + str(mi3) + ")" + " air-m4b-o2(air_fns=" + str(af4) + ",mir_fns=" + str(mf4) + ",mir_insts=" + str(mi4) + ")"))

# Source-file mode for the selected --arch, after imports are resolved (xav-resolve-file-cfg).
# !caps: (!io !fs-ro !exec !try)
def xav_run_file_modes(cfg: XaiCfgMap, td: str, t0) -> int:
    rc = xav_resolve_file_cfg(cfg, td)
    if (not al_truthy(head(rc))):
        return xav_finish(td, t0, None, tail(rc))
    elif al_equal(cfg.get("arch"), "aarch64"):
        return xav_a64_run_file_mode(tail(rc), td, t0)
    else:
        return xav_run_file_mode(tail(rc), td, t0)

# Split one --ct-check value into specs: a comma at bracket depth 0 starts a new spec only when the next segment
# names a function ("fn:..."), so "f:0s,1s" stays one spec and "f:0s,1s,g:0x" yields two.
# local
def xav_ct_split_specs(s: str) -> XaiStrList:
    return xav_ct_merge_segs(xav_ct_segs(s, 0, 0, 0, None), None)

# Depth-0 comma segments of s from i (start = current segment start).
# local
def xav_ct_segs(s: str, i: int, start: int, depth: int, acc: XaiStrList) -> XaiStrList:
    if (i >= al_len(s)):
        return reverse(cons(al_sub(s, start, i), acc))
    elif al_num_eq(al_at(s, i), 91):
        return xav_ct_segs(s, al_wrap((i + 1)), start, al_wrap((depth + 1)), acc)
    elif al_num_eq(al_at(s, i), 93):
        return xav_ct_segs(s, al_wrap((i + 1)), start, al_wrap((depth - 1)), acc)
    elif (al_num_eq(al_at(s, i), 44) and al_num_eq(depth, 0)):
        return xav_ct_segs(s, al_wrap((i + 1)), al_wrap((i + 1)), depth, cons(al_sub(s, start, i), acc))
    else:
        return xav_ct_segs(s, al_wrap((i + 1)), start, depth, acc)

# Rejoin segments: a segment with ':' opens a spec, any other segment continues the open spec's index list.
# local
def xav_ct_merge_segs(segs: XaiStrList, acc: XaiStrList) -> XaiStrList:
    if (segs is None):
        return reverse(acc)
    elif ((acc is None) or (string_find(head(segs), ":", 0) >= 0)):
        return xav_ct_merge_segs(tail(segs), cons(head(segs), acc))
    else:
        return xav_ct_merge_segs(tail(segs), cons((head(acc) + "," + head(segs)), tail(acc)))

# Name defined by a trimmed source line "(def name ..." / "(def- name ..." (non-generic headers), else nil.
# local
def xav_ct_def_name(ln: str):
    k = (5 if al_truthy(xav_str_starts_with_p(ln, "(def ")) else (6 if al_truthy(xav_str_starts_with_p(ln, "(def- ")) else -1))
    if ((k < 0) or (k >= al_len(ln)) or al_num_eq(al_at(ln, k), 40)):
        return None
    else:
        e = xav_ct_tok_end(ln, k)
        if (e > k):
            return al_sub(ln, k, e)
        else:
            return None

# End of the symbol token of s starting at i (stops at whitespace or a paren).
# local
def xav_ct_tok_end(s: str, i: int) -> int:
    if ((i >= al_len(s)) or
        al_truthy(xav_is_ws(al_at(s, i))) or
        al_num_eq(al_at(s, i), 40) or
        al_num_eq(al_at(s, i), 41)):
        return i
    else:
        return xav_ct_tok_end(s, al_wrap((i + 1)))

# Scan source lines for ';; ct-check: <indices>' and ';; ct-declassify' docblock lines and attach them to the def that
# follows: (values specs declassified-names orphan-line). An annotation whose docblock does not end at a
# "(def name" / "(def- name" header is an orphan (orphan-line = its 1-based line, else 0), so it fails closed; an
# empty or duplicate ';; ct-check:' line returns -line. ';; ct-declassify' must match exactly; at = newest annotation line.
# local
def xav_ct_annots(lines: XaiStrList, no: int, at: int, pend: str, dc: bool, specs: XaiStrList, decl: XaiStrList, orph: int):
    open_p = (dc if al_truthy(dc) else al_bool((al_len(pend) > 0)))
    if (lines is None):
        return (reverse(specs), decl, (at if (al_num_eq(orph, 0) and al_truthy(open_p)) else orph))
    else:
        ln = xav_trim(head(lines))
        n1 = al_wrap((no + 1))
        if al_truthy(xav_str_starts_with_p(ln, ";; ct-check:")):
            p = xav_trim(al_sub(ln, 12, al_len(ln)))
            if (al_num_eq(al_len(p), 0) or (al_len(pend) > 0)):
                return (None, None, al_wrap((0 - n1)))
            else:
                return xav_ct_annots(tail(lines), n1, n1, p, dc, specs, decl, orph)
        elif al_equal(ln, ";; ct-declassify"):
            return xav_ct_annots(tail(lines), n1, n1, pend, True, specs, decl, orph)
        elif al_truthy(xav_str_starts_with_p(ln, ";")):
            return xav_ct_annots(tail(lines), n1, at, pend, dc, specs, decl, orph)
        else:
            nm = xav_ct_def_name(ln)
            return xav_ct_annots(tail(lines), n1, 0, "", None, (cons((nm + ":" + pend), specs) if (stringp(nm) and (al_len(pend) > 0)) else specs), (cons(nm, decl) if (stringp(nm) and al_truthy(dc)) else decl), (at if (al_num_eq(orph, 0) and (nm is None) and al_truthy(open_p)) else orph))

# Add the --ct-check-all source annotations of --file to the spec and declassify lists: (pair ok-p cfg-or-error).
# local
# !caps: (!fs-ro !try)
def xav_ct_add_annots(cfg: XaiCfgMap) -> tuple[bool, Any]:
    f = cfg.get("file")
    if (not al_truthy(cfg.get("ct-all"))):
        return cons(True, cfg)
    elif ((f is None) or (not al_truthy(xav_file_exists_p(f)))):
        return cons(None, "--ct-check-all requires an existing --file <aln>")
    else:
        rf = xa_try((lambda : read_file(f)))
        if (not (vecp(rf) and al_eq(al_at(rf, 0), sym("ok")))):
            return cons(None, ("--ct-check-all: cannot read " + f + ": " + str((al_at(rf, 1) if vecp(rf) else rf))))
        else:
            specs, decl, orph = xav_ct_annots(xav_split_lines(al_at(rf, 1)), 0, 0, "", None, None, None, 0)
            if (orph < 0):
                return cons(
                    None,
                    ("--ct-check-all: " + f + ":" + str(al_wrap((0 - orph))) + ": empty ';; ct-check:' annotation or a second " + "';; ct-check:' line in the same docblock (put every spec on one line: ';; ct-check: 0s,1s')")
                )
            elif (orph > 0):
                return cons(
                    None,
                    ("--ct-check-all: " + f + ":" + str(orph) + ": ct-check / ct-declassify annotation is not attached to a " + "(def name ...) or (def- name ...) header (the docblock must end directly above it)")
                )
            elif (specs is None):
                return cons(None, ("--ct-check-all: no ';; ct-check: <i,j,...>' docblock annotations in " + f))
            else:
                return cons(
                    True,
                    map_put(map_put(cfg, "ct-specs", xav_append_fast(cfg.get("ct-specs"), specs)), "ct-declass", xav_append_fast(decl, cfg.get("ct-declass")))
                )

# Final CI verdict line over all reports: "CT-CHECK SUMMARY PASS|FAIL: ..." naming the ISA, -O levels and CT levels.
# local
# !caps: !io
def xav_ct_summary(r: tuple[int, int], isa: str, opts: str, lvl: str) -> int:
    n = al_wrap((r[0] + r[1]))
    lv = ("Level A AIR-L" if al_equal(lvl, "a") else ("Level B post-RA MIR" if al_equal(lvl, "b") else "Level A AIR-L + Level B post-RA MIR"))
    print(("CT-CHECK SUMMARY " + ("PASS" if al_num_eq(r[1], 0) else "FAIL") + ": " + str(r[0]) + " of " + str(n) + " checks passed, " + str(r[1]) + " failed (isa=" + isa + ", " + opts + ", " + lv + ")"))
    if al_num_eq(r[1], 0):
        return 0
    else:
        return 1

# Constant-time taint mode: check every --ct-check spec (and --ct-check-all annotation) against --air-file, or against
# the -O1 and -O2 dumps of --file produced by the compiler; prints a summary and exits 0 only when every check passes.
# !caps: (!io !fs-ro !exec !try)
def xav_run_ct_mode(cfg0: XaiCfgMap, t0) -> int:
    ar = xav_ct_add_annots(cfg0)
    if (head(ar) is None):
        return xav_err(tail(ar))
    else:
        cfg = tail(ar)
        specs = cfg.get("ct-specs")
        lvl = cfg.get("ct-level")
        dc = cfg.get("ct-declass")
        isa = ("aarch64" if al_equal(cfg.get("arch"), "aarch64") else "x86-64")
        if (not (cfg.get("air-file") is None)):
            return xav_ct_summary(xcb_run_dump(cfg.get("air-file"), specs, "dump", lvl, dc, xav_make_rt_tables()), "from dump", "dump", lvl)
        elif (cfg.get("file") is None):
            return xav_err("--ct-check requires --file <aln> or --air-file <dump>")
        elif (not al_truthy(xav_file_exists_p(cfg.get("file")))):
            return xav_err(("source file not found: " + cfg.get("file")))
        elif (not al_truthy(xav_file_exists_p(cfg.get("compiler")))):
            return xav_err(("compiler not found: " + cfg.get("compiler")))
        else:
            td_res = xav_mktemp_dir()
            if (head(td_res) is None):
                return xav_err(tail(td_res))
            else:
                rc = xav_resolve_file_cfg(cfg, tail(td_res))
                r = (
                    xcb_run_file(
                        cfg.get("compiler"),
                        tail(rc).get("file"),
                        tail(td_res),
                        specs,
                        lvl,
                        dc,
                        al_equal(isa, "aarch64")
                    )
                    if al_truthy(head(rc))
                    else None
                )
                xav_rm_rf(tail(td_res))
                if al_truthy(head(rc)):
                    return xav_ct_summary(r, isa, "-O1 and -O2", lvl)
                else:
                    return xav_err(tail(rc))

# Dispatch binary binding before the dump-only and CT modes so it cannot accidentally report their PASS.
# local
# !caps: (!io !fs !exec !try)
def xav_run_elf_mir_mode(cfg: XaiCfgMap, t0) -> int:
    elf = cfg.get("elf-mir")
    mir = cfg.get("air-file")
    comp = cfg.get("compiler")
    if ((mir is None) or
        (not al_equal(cfg.get("arch"), "x86-64")) or
        al_truthy(cfg.get("file")) or
        al_truthy(cfg.get("check-encoder")) or
        al_truthy(cfg.get("self-test")) or
        al_truthy(cfg.get("ct-leaf")) or
        al_truthy(cfg.get("ct-leaf-hex")) or
        al_truthy(cfg.get("ct-specs")) or
        al_truthy(cfg.get("ct-all"))):
        return xav_err("--verify-elf-mir requires --air-file <x86-64 MIR dump> and no other verifier mode")
    elif (not al_truthy(xav_file_exists_p(elf))):
        return xav_err(("ELF file not found: " + elf))
    elif (not al_truthy(xav_file_exists_p(mir))):
        return xav_err(("MIR dump not found: " + mir))
    elif (not al_truthy(xav_executable_p(comp))):
        return xav_err(("encoder compiler not executable: " + comp))
    else:
        td = xav_mktemp_dir()
        if (not al_truthy(head(td))):
            return xav_err(tail(td))
        else:
            err = xav_elf_bind_files(elf, mir, comp, tail(td))
            return xav_finish(tail(td), t0, al_equal(err, ""), ("packed ELF text and jump-table bytes match verified MIR" if al_equal(err, "") else err))

# `--x64-edge-table`: print the x86-64 lowering edge table and every runtime name it accounts for as S-expressions
# (read by tests/compiler/w13_x64_edge_table_test.aln), passing only when every row is well formed; with
# `--image <exe>` also print the linked-image layout (xav-elf-image-layout) and require a supported one.
# local
# !caps: (!io !fs-ro !exec !try)
def xav_run_x64_edge_table_mode(cfg: XaiCfgMap, t0) -> int:
    rows = xav_x64_lower_edges()
    err0 = xav_x64_lower_edges_err(rows)
    img = cfg.get("image")
    uerr = (xav_fpre_decoder_unit_tests() if (al_equal(err0, "") and (img is None)) else "")
    img_rf = (
        None
        if ((img is None) or (not al_truthy(xav_file_exists_p(img))))
        else xa_try((lambda : read_file(img)))
    )
    lay = (
        xav_elf_image_layout(al_at(img_rf, 1))
        if (vecp(img_rf) and al_eq(al_at(img_rf, 0), sym("ok")))
        else None
    )
    err = (err0 if (not al_equal(err0, "")) else (uerr if (not al_equal(uerr, "")) else (("unsupported linked image layout: " + img) if ((not (img is None)) and ((lay is None) or al_num_eq(al_at(lay, 0), 0))) else "")))
    print(
        format_sexp(
            [
                sym("x64-lower-edges"),
                cons(sym("rows"), rows),
                cons(sym("names"), xav_x64_lower_edge_names(rows, None))
            ]
        )
    )
    if (lay is None):
        None
    else:
        print(format_sexp([sym("image-layout"), al_at(lay, 0), al_at(lay, 1), al_at(lay, 2), al_at(lay, 3), al_at(lay, 4)]))
    return xav_finish(None, t0, al_equal(err, ""), (("x64-edge-table rows=" + str(xav_list_len(rows))) if al_equal(err, "") else err))

# `--air-file <dump> --image <exe>`: verify a linked x86-64 ELF against its `(rt-air-v1 ...)` MIR dump.
# local
# !caps: (!io !fs !exec !try)
def xav_run_image_mode(cfg: XaiCfgMap, t0) -> int:
    img = cfg.get("image")
    ap = cfg.get("air-file")
    comp = cfg.get("compiler")
    if (ap is None):
        return xav_err("--image requires --air-file <dump> or --x64-edge-table")
    elif (not al_truthy(xav_file_exists_p(img))):
        return xav_err(("ELF image not found: " + img))
    elif (not al_truthy(xav_file_exists_p(ap))):
        return xav_err(("MIR dump not found: " + ap))
    elif (not al_truthy(xav_executable_p(comp))):
        return xav_err(("encoder compiler not executable: " + comp))
    else:
        td = xav_mktemp_dir()
        if (not al_truthy(head(td))):
            return xav_err(tail(td))
        else:
            err = xav_fpre_verify_image_files(img, ap, comp, tail(td))
            return xav_finish(tail(td), t0, al_equal(err, ""), (("linked image verified: " + img) if al_equal(err, "") else err))

# Decode a dump root form once into `(isa . kind)` (`("x86-64" . "mir")`, `("aarch64" . "mir")`, `("any" . "air")`), or nil.
def xav_dump_root_isa_kind(form) -> tuple[str, str] | None:
    if (not pairp(form)):
        return None
    else:
        id = xav_air_id(head(form))
        if (al_equal(id, "xa-air-mir-dump") or al_equal(id, "xa-air-mir-dump-v2")):
            return cons("x86-64", "mir")
        elif (al_equal(id, "xa-air-a64-mir-dump-v2") or al_equal(id, "xa-air-a64-mir-dump")):
            return cons("aarch64", "mir")
        elif al_equal(id, "air-module"):
            return cons("any", "air")
        else:
            return None

# Verify one parsed dump form with format-preserving `(isa, kind)` binding when `req-arch` is non-nil (`fs-target-p` enforces MIR root).
def xav_verify_dump_form_bound_rt(form, rt_tbls: list[Any], req_arch, fs_target_p: bool) -> tuple[bool, str, int, int, int]:
    rk = xav_dump_root_isa_kind(form)
    if ((not (req_arch is None)) and
        al_truthy(fs_target_p) and
        ((rk is None) or (not al_equal(tail(rk), "mir")))):
        return (None, ("freestanding target " + str(req_arch) + " requires a MIR dump (got " + ((str(head(form)) if pairp(form) else "non-list") if (rk is None) else tail(rk)) + ")"), 0, 0, 0)
    elif ((not (req_arch is None)) and
        (not (rk is None)) and
        (not al_equal(head(rk), "any")) and
        (not al_equal(head(rk), req_arch))):
        return (None, ("dump root ISA " + head(rk) + " does not match requested target/arch " + str(req_arch)), 0, 0, 0)
    elif ((not (req_arch is None)) and
        al_truthy(fs_target_p) and
        (not (rk is None)) and
        al_equal(tail(rk), "mir") and
        (xav_list_len(form) >= 5) and
        (nth(4, form) is None)):
        return (None, ("freestanding target " + str(req_arch) + " requires MIR functions in dump"), 0, 0, 0)
    elif ((not (rk is None)) and al_equal(head(rk), "aarch64")):
        return xav_a64_verify_form_rt(form, rt_tbls)
    else:
        return xav_verify_air_form_rt(form, rt_tbls)

# Read, parse once, and verify an `--air-file` dump with optional explicit ISA / freestanding MIR-root binding.
# !caps: (!fs-ro !try)
def xav_verify_air_file_bound_rt(air_path: str, rt_tbls: list[Any], req_arch, fs_target_p: bool) -> tuple[bool, str, int, int, int]:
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
                else:
                    return xav_verify_dump_form_bound_rt(head(forms), rt_tbls, req_arch, fs_target_p)

# Build a D-deep nested `(module mN ...)` form in O(1) stack for `xav-mod-names` regression testing.
# local
def xav_nest_mod_form(n: int, inner: Any) -> Any:
    if (n <= 0):
        return inner
    else:
        return xav_nest_mod_form(al_wrap((n - 1)), [sym("module"), string_to_symbol(("m" + str(n))), inner])

# Verify explicit-stack O(N) `xav-mod-names` on 2000-deep nested modules and missing-import detection.
# local
def xav_cli_hardening_ok_p() -> bool:
    f_ok = [xav_nest_mod_form(2000, [sym("import"), sym("m1")])]
    r_ok = xav_mod_names(f_ok, {}, None)
    f_miss = [xav_nest_mod_form(2000, [sym("import"), sym("ext_mod")])]
    r_miss = xav_mod_names(f_miss, {}, None)
    return (
        xav_names_missing_p(tail(r_miss), head(r_miss))
        if (not al_truthy(xav_names_missing_p(tail(r_ok), head(r_ok))))
        else None
    )

# Exported CLI entrypoint dispatching dump, binary binding, source and self-test modes.
# !caps: (!io !fs !exec !actors !try)
def xa_cli_main():
    t0 = sys_time_ns()
    pres = xav_parse_args_loop(tail(sys_argv()), xav_default_cfg())
    if (head(pres) is None):
        return xav_err(tail(pres))
    else:
        cfg = xav_fill_defaults(tail(pres))
        if al_truthy(cfg.get("help")):
            return xav_print_help()
        elif (al_truthy(cfg.get("x64-edge-table")) and
            (al_truthy(cfg.get("air-file")) or al_truthy(cfg.get("elf-mir")) or al_truthy(cfg.get("file")))):
            return xav_err("--x64-edge-table cannot verify a MIR dump or Alien source")
        elif al_truthy(cfg.get("x64-edge-table")):
            return xav_run_x64_edge_table_mode(cfg, t0)
        elif al_truthy(cfg.get("image")):
            return xav_run_image_mode(cfg, t0)
        elif al_truthy(cfg.get("elf-mir")):
            return xav_run_elf_mir_mode(cfg, t0)
        elif (not (cfg.get("ct-leaf") is None)):
            if (not al_truthy(xav_file_exists_p(cfg.get("ct-leaf")))):
                return xav_err(("ELF file not found: " + cfg.get("ct-leaf")))
            else:
                return xav_finish(None, t0, xcl_run_elf(cfg.get("ct-leaf"), cfg.get("leaves")), ("ct-leaf " + cfg.get("ct-leaf")))
        elif (not (cfg.get("ct-leaf-hex") is None)):
            return xav_finish(None, t0, xcl_run_hex(
                cfg.get("ct-leaf-hex"),
                cfg.get("arch"),
                (None if (cfg.get("leaves") is None) else head(cfg.get("leaves")))
            ), "ct-leaf-hex")
        elif (al_truthy(cfg.get("ct-all")) or (not (cfg.get("ct-specs") is None))):
            return xav_run_ct_mode(cfg, t0)
        elif (not (cfg.get("air-file") is None)):
            ap = cfg.get("air-file")
            rt0 = xav_make_rt_tables_opts(cfg.get("strict-unpriv"))
            rt1 = (xav_rt_with_allow_priv_isa(rt0) if al_truthy(cfg.get("allow-priv-isa")) else rt0)
            rt2 = (xav_a64_csp_legacy_tbls(rt1) if al_truthy(cfg.get("legacy-dump")) else rt1)
            rt_tbls = (xav_a64_csp_strict_tbls(rt2) if al_truthy(cfg.get("strict-binding")) else rt2)
            req_arch = (cfg.get("arch") if al_truthy(cfg.get("arch-explicit")) else None)
            fs_p = al_bool((not (cfg.get("fs-target") is None)))
            ok, msg, af, mf, mi = xav_verify_air_file_bound_rt(ap, rt_tbls, req_arch, fs_p)
            if al_truthy(ok):
                return xav_finish(None, t0, True, ("air-file=" + ap + " air_fns=" + str(af) + " mir_fns=" + str(mf) + " mir_insts=" + str(mi)))
            else:
                return xav_finish(None, t0, None, (ap + ": " + msg))
        elif (al_truthy(cfg.get("self-test")) or
            al_truthy(cfg.get("check-encoder")) or
            (not (cfg.get("file") is None))):
            comp = cfg.get("compiler")
            if (not al_truthy(xav_file_exists_p(comp))):
                return xav_err(("compiler not found: " + comp))
            else:
                td_res = xav_mktemp_dir()
                if (head(td_res) is None):
                    return xav_err(tail(td_res))
                else:
                    td = tail(td_res)
                    if al_truthy(cfg.get("self-test")):
                        if (not al_truthy(xav_cli_hardening_ok_p())):
                            return xav_finish(td, t0, None, "xav-mod-names deep module regression check failed")
                        else:
                            ok, msg = xav_run_self_test(comp, td, cfg.get("verbose"), cfg.get("jobs"))
                            return xav_finish(td, t0, ok, msg)
                    elif al_truthy(cfg.get("check-encoder")):
                        ok, msg = xav_run_check_encoder(comp, td)
                        return xav_finish(td, t0, ok, msg)
                    else:
                        return xav_run_file_modes(cfg, td, t0)
        else:
            xav_print_help()
            return 1

