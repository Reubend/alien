# [Alien pure view (python) | 42 fns, 0 structs | 8 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Print CLI usage and option descriptions for alien-opt.
# !caps: !io
def xao_print_help():
    print("Alien Proof-Carrying E-Graph AST Optimizer")
    print("")
    print("Usage: alien-opt [options]")
    print("  --file <in.aln>                 Input Alien source file to optimize")
    print("  --out <out.aln>                 Output optimized Alien path (default: stdout)")
    print("  --lib-dir <dir>                 Module search root for (import ...) (repeatable)")
    print("  --emit-lean-proof <out.lean>    Emit kernel-checkable Lean 4 optimization certificate")
    print("  --laws <laws.aln>              Optional custom (law ...) / (bidi-law ...) file")
    print("  --iters <N>                     Max e-graph saturation iterations (default: 4)")
    print("  --node-cap <N>                  Max e-nodes per expression (default: 250)")
    print("  --stats                         Print OPT stats line")
    print("  --equiv-orig                    Output will be checked by alien-verify --equiv-orig: defer laws it does not model (literal map get)")
    print("  --list-builtin-laws             List built-in rewrite law names (one per line)")
    print("  --list-builtin-law-definitions  List exact built-in law definitions")
    print("  --self-test                     Run built-in verification & parity test suite")
    print("  --help, -h                      Show this help message")
    return 0

# Serialize a compiled built-in law's patterns and guards for --list-builtin-law-definitions.
def xao_law_definition(law):
    return [
        xao_law_name(law),
        xao_law_bidi(law),
        xao_law_vars(law),
        xao_law_lhs(law),
        xao_law_rhs(law),
        xao_law_fwd_pure(law),
        xao_law_bwd_pure(law),
        xao_law_fwd_reqs(law),
        xao_law_bwd_reqs(law)
    ]

# Print each built-in rewrite law's name or full compiled definition.
# !caps: !io
def xao_print_builtin_laws_loop(laws, definitions):
    if (laws is None):
        return 0
    else:
        law = head(laws)
        print((format_sexp(xao_law_definition(law)) if al_truthy(definitions) else str(xao_law_name(law))))
        return xao_print_builtin_laws_loop(tail(laws), definitions)

# Entrypoint for --list-builtin-laws and --list-builtin-law-definitions.
# !caps: !io
def xao_list_builtin_laws(definitions):
    return xao_print_builtin_laws_loop(xao_builtin_laws(), definitions)

# Construct the default CLI options map (iters=4, node-cap=250, lib-dirs=nil).
def xao_default_opts() -> XaoOptsMap:
    return map_put(map_put(map_put({}, "iters", 4), "node-cap", 250), "lib-dirs", None)

# Consume a required string option value during CLI argument parsing.
def xao_take_str(flag: str, rest: XaoStrList, opts: XaoOptsMap, key: str) -> tuple[bool, Any]:
    if (rest is None):
        return cons(None, ("missing value for " + flag))
    else:
        return xao_parse_args_loop(tail(rest), map_put(opts, key, head(rest)))

# Consume a repeatable --lib-dir option value, preserving CLI order after reversing on use.
def xao_take_lib_dir(flag: str, rest: XaoStrList, opts: XaoOptsMap) -> tuple[bool, Any]:
    if (rest is None):
        return cons(None, ("missing value for " + flag))
    else:
        prev = opts.get("lib-dirs")
        return xao_parse_args_loop(tail(rest), map_put(opts, "lib-dirs", cons(head(rest), prev)))

# Consume, parse, and range-check a required non-negative integer option value (0..1000000) during CLI argument parsing.
def xao_take_uint(flag: str, rest: XaoStrList, opts: XaoOptsMap, key: str) -> tuple[bool, Any]:
    if (rest is None):
        return cons(None, ("missing integer value for " + flag))
    else:
        val = xao_parse_uint(head(rest))
        if ((val is None) or (val > 1000000)):
            return cons(None, ("invalid non-negative integer for " + flag + " (expected 0..1000000): " + head(rest)))
        else:
            return xao_parse_args_loop(tail(rest), map_put(opts, key, val))

# Parse alien-opt CLI flags and option arguments into an options map.
def xao_parse_args_loop(args: XaoStrList, opts: XaoOptsMap) -> tuple[bool, Any]:
    if (args is None):
        return cons(True, opts)
    else:
        a = head(args)
        rest = tail(args)
        if (al_equal(a, "--help") or al_equal(a, "-h")):
            return xao_parse_args_loop(rest, map_put(opts, "help", True))
        elif al_equal(a, "--file"):
            return xao_take_str(a, rest, opts, "file")
        elif al_equal(a, "--out"):
            return xao_take_str(a, rest, opts, "out")
        elif al_equal(a, "--lib-dir"):
            return xao_take_lib_dir(a, rest, opts)
        elif al_equal(a, "--emit-lean-proof"):
            return xao_take_str(a, rest, opts, "emit-lean-proof")
        elif al_equal(a, "--laws"):
            return xao_take_str(a, rest, opts, "laws")
        elif al_equal(a, "--iters"):
            return xao_take_uint(a, rest, opts, "iters")
        elif al_equal(a, "--node-cap"):
            return xao_take_uint(a, rest, opts, "node-cap")
        elif al_equal(a, "--stats"):
            return xao_parse_args_loop(rest, map_put(opts, "stats", True))
        elif al_equal(a, "--equiv-orig"):
            return xao_parse_args_loop(rest, map_put(opts, "equiv-orig", True))
        elif al_equal(a, "--list-builtin-laws"):
            return xao_parse_args_loop(rest, map_put(opts, "list-builtin-laws", True))
        elif al_equal(a, "--list-builtin-law-definitions"):
            return xao_parse_args_loop(rest, map_put(opts, "list-builtin-law-definitions", True))
        elif al_equal(a, "--self-test-in"):
            return xao_take_str(a, rest, opts, "self-test-in")
        elif al_equal(a, "--self-test"):
            return xao_parse_args_loop(rest, map_put(opts, "self-test", True))
        elif al_equal(a, "--"):
            if (rest is None):
                return cons(True, opts)
            else:
                return cons(None, ("unexpected argument after --: " + head(rest)))
        else:
            return cons(None, ("unknown argument: " + a))

# Record a macro name in unqualified, module-qualified, and alias-qualified forms for the macro-call guard.
def xao_mg_add_macro(name: str, mname, alias, m: XaoSymSet) -> XaoSymSet:
    m1 = map_put(m, name, True)
    m2 = (m1 if (mname is None) else map_put(m1, string_to_symbol((mname + "/" + str(name))), True))
    if (alias is None):
        return m2
    else:
        return map_put(m2, string_to_symbol((alias + "/" + str(name))), True)

# Collect all defmacro names defined directly or inside nested (module ...) forms.
def xao_mg_collect(forms: list[Any], mname, alias, m: XaoSymSet) -> XaoSymSet:
    if (forms is None):
        return m
    else:
        f = head(forms)
        if (pairp(f) and al_eq(head(f), sym("defmacro")) and pairp(tail(f)) and symbolp(head(tail(f)))):
            return xao_mg_collect(tail(forms), mname, alias, xao_mg_add_macro(head(tail(f)), mname, alias, m))
        elif (pairp(f) and al_eq(head(f), sym("module")) and al_truthy(xao_proper_list_p(f))):
            subm = (string_downcase(str(head(tail(f)))) if (pairp(tail(f)) and symbolp(head(tail(f)))) else mname)
            sub_al = (alias if ((not (mname is None)) and al_equal(subm, mname)) else None)
            return xao_mg_collect(tail(forms), mname, alias, xao_mg_collect(tail(tail(f)), subm, sub_al, m))
        else:
            return xao_mg_collect(tail(forms), mname, alias, m)

# Collect defmacro names from an in-file `(module <target-mname> ...)` definition under both module and `:as` alias prefixes.
def xao_mg_collect_in_file_mod(forms: list[Any], target_mname: str, alias, m: XaoSymSet) -> XaoSymSet:
    if (forms is None):
        return m
    else:
        f = head(forms)
        if (pairp(f) and
            al_eq(head(f), sym("module")) and
            al_truthy(xao_proper_list_p(f)) and
            pairp(tail(f)) and
            symbolp(head(tail(f)))):
            subm = string_downcase(str(head(tail(f))))
            m1 = (
                xao_mg_collect(tail(tail(f)), target_mname, alias, m)
                if al_equal(subm, target_mname)
                else xao_mg_collect_in_file_mod(tail(tail(f)), target_mname, alias, m)
            )
            return xao_mg_collect_in_file_mod(tail(forms), target_mname, alias, m1)
        else:
            return xao_mg_collect_in_file_mod(tail(forms), target_mname, alias, m)

# all (import ...) forms, recursing into (module ...) bodies
def xao_mg_imports(forms: list[Any], acc: list[Any]) -> list[Any]:
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and al_eq(head(f), sym("import"))):
            return xao_mg_imports(tail(forms), cons(f, acc))
        elif (pairp(f) and al_eq(head(f), sym("module")) and al_truthy(xao_proper_list_p(f))):
            return xao_mg_imports(tail(forms), xao_mg_imports(tail(tail(f)), acc))
        else:
            return xao_mg_imports(tail(forms), acc)

# Check whether an imported module name is already defined inside the current source file.
def xao_mg_in_file_module_p(forms: list[Any], mname: str) -> bool:
    if (forms is None):
        return None
    else:
        f = head(forms)
        if (pairp(f) and
            al_eq(head(f), sym("module")) and
            al_truthy(xao_proper_list_p(f)) and
            symbolp(head(tail(f)))):
            return (
                True
                if al_equal(string_downcase(str(head(tail(f)))), mname)
                else al_or(
                    xao_mg_in_file_module_p(tail(tail(f)), mname),
                    lambda: xao_mg_in_file_module_p(tail(forms), mname)
                )
            )
        else:
            return xao_mg_in_file_module_p(tail(forms), mname)

# Return true if a string contains a '/' separator byte.
def xao_str_has_slash(s: str) -> bool:
    return xao_str_has_slash_loop(s, 0)

# Byte-scan loop testing whether a string contains '/'.
def xao_str_has_slash_loop(s: str, i: int) -> bool:
    if (i >= al_len(s)):
        return None
    elif al_num_eq(al_at(s, i), 47):
        return True
    else:
        return xao_str_has_slash_loop(s, al_wrap((i + 1)))

# Probe candidate search roots in order for a validated module relative path, failing closed on stat I/O errors.
# !caps: (!fs-ro !try)
def xao_mg_find_mod_in_roots(roots: XaoStrList, rel1: str, rel2):
    if (roots is None):
        return None
    else:
        root = head(roots)
        p1 = xao_path_join(root, rel1)
        r1 = xao_mod_file_probe(p1)
        if al_eq(r1, sym("err")):
            return sym("err")
        elif al_eq(r1, True):
            return p1
        elif (not (rel2 is None)):
            p2 = xao_path_join(root, rel2)
            r2 = xao_mod_file_probe(p2)
            if al_eq(r2, sym("err")):
                return sym("err")
            elif al_eq(r2, True):
                return p2
            else:
                return xao_mg_find_mod_in_roots(tail(roots), rel1, rel2)
        else:
            return xao_mg_find_mod_in_roots(tail(roots), rel1, rel2)

# Locate an external module file across entry-dir and --lib-dir roots using dotted-to-path mapping.
# !caps: (!fs-ro !try)
def xao_mg_find_mod_file(roots: XaoStrList, raw_name: str, mname: str):
    rel1 = xao_mod_name_to_relpath(raw_name)
    rel2 = (None if al_equal(raw_name, mname) else xao_mod_name_to_relpath(mname))
    return xao_mg_find_mod_in_roots(roots, rel1, rel2)

# Collect exported type declarations from an external imported module file (wrapped or bare) into `mod-tdecls`, returning `(ok-p . updated-mod-tdecls)`.
# local
def xao_collect_ext_mod_tdecls(ext_forms: list[Any], mname: str, mod_tdecls):
    ar = xao_collect_and_validate_aliases_with(ext_forms, {}, mod_tdecls)
    if (al_at(ar, 0) is None):
        return cons(None, mod_tdecls)
    else:
        al = al_at(ar, 1)
        mt1 = al_at(ar, 2)
        seen = al_at(ar, 3)
        if al_truthy(xao_has_top_module_p(ext_forms, mname)):
            return cons(True, mt1)
        else:
            er = xao_collect_mod_body_exps(ext_forms, {}, None)
            exptm = xao_project_exported_tdecls_loop(map_keys(seen), al, head(er), tail(er), {})
            return cons(True, map_put(mt1, mname, exptm))

# Read and parse one imported module file, reusing a parse already made in this resolution (the same path is
# imported by many modules and the result depends only on the file): returns (vec ok-p forms pcache).
# local
# !caps: (!fs-ro !try)
def xao_mg_read_module(path: str, pcache) -> list[Any]:
    hit = al_map_get_or(pcache, path, None)
    if (not (hit is None)):
        return [True, hit, pcache]
    else:
        rd = xa_try((lambda : read_file(path)))
        if (not al_eq(al_at(rd, 0), sym("ok"))):
            return [None, None, pcache]
        else:
            pr = xao_parse_program_raw(al_at(rd, 1))
            if (head(pr) is None):
                return [None, None, pcache]
            else:
                return [True, tail(pr), map_put(pcache, path, tail(pr))]

# Resolve (import ...) declarations recursively across entry-dir and --lib-dir roots, returning macros, unresolved flag, exports, leaked top shadows, external strict flag, visited paths, exported module type declarations, and the module parse cache.
# local
# !caps: (!fs-ro !try)
def xao_mg_import_loop_t(imps: list[Any], forms: list[Any], search_roots: XaoStrList, m: XaoSymSet, unres: bool, mod_exps: XaoModExports, ext_top: XaoShadowSet, ext_strict: bool, visited: XaoStrSet, mod_tdecls, pc) -> tuple[XaoSymSet, bool, XaoModExports, XaoShadowSet, bool, XaoStrSet, Any, Any]:
    if (imps is None):
        return (m, unres, mod_exps, ext_top, ext_strict, visited, mod_tdecls, pc)
    else:
        imp = head(imps)
        raw_name = (str(head(tail(imp))) if (pairp(tail(imp)) and symbolp(head(tail(imp)))) else None)
        mname = (None if (raw_name is None) else string_downcase(raw_name))
        opts = (
            xao_parse_import_opts_strict(tail(tail(imp)), None, None, None)
            if ((not (raw_name is None)) and al_truthy(xao_proper_list_p(imp)))
            else [None, None, None, None]
        )
        opts_ok = al_at(opts, 0)
        alias = al_at(opts, 1)
        if ((raw_name is None) or (opts_ok is None) or (not al_truthy(xao_valid_mod_name_p(raw_name)))):
            return xao_mg_import_loop_t(tail(imps), forms, search_roots, m, True, mod_exps, ext_top, ext_strict, visited, mod_tdecls, pc)
        elif al_truthy(xao_mg_in_file_module_p(forms, mname)):
            m1 = xao_mg_collect_in_file_mod(forms, mname, alias, m)
            return xao_mg_import_loop_t(tail(imps), forms, search_roots, m1, unres, mod_exps, ext_top, ext_strict, visited, mod_tdecls, pc)
        else:
            path = xao_mg_find_mod_file(search_roots, raw_name, mname)
            if ((path is None) or al_eq(path, sym("err"))):
                return xao_mg_import_loop_t(tail(imps), forms, search_roots, m, True, mod_exps, ext_top, ext_strict, visited, mod_tdecls, pc)
            else:
                rm = xao_mg_read_module(path, pc)
                pc1 = al_at(rm, 2)
                if (al_at(rm, 0) is None):
                    return xao_mg_import_loop_t(tail(imps), forms, search_roots, m, True, mod_exps, ext_top, ext_strict, visited, mod_tdecls, pc1)
                else:
                    ext_forms = al_at(rm, 1)
                    m1 = xao_mg_collect(ext_forms, mname, alias, m)
                    if (path in visited):
                        return xao_mg_import_loop_t(tail(imps), forms, search_roots, m1, unres, mod_exps, ext_top, ext_strict, visited, mod_tdecls, pc1)
                    elif (al_len(visited) >= 256):
                        return xao_mg_import_loop_t(tail(imps), forms, search_roots, m1, True, mod_exps, ext_top, ext_strict, visited, mod_tdecls, pc1)
                    else:
                        vis1 = map_put(visited, path, True)
                        sub_imps = xao_mg_imports(ext_forms, None)
                        m2, unres2, me2, et2, es2, vis2, mt2, pc2 = xao_mg_import_loop_t(sub_imps, ext_forms, search_roots, m1, unres, mod_exps, ext_top, ext_strict, vis1, mod_tdecls, pc1)
                        me3 = xao_collect_ext_mod_exports(ext_forms, mname, me2)
                        sc_ext = xao_mg_scan_toplevel(ext_forms, es2, m2)
                        mtr = xao_collect_ext_mod_tdecls(ext_forms, mname, mt2)
                        es3 = al_or(head(sc_ext), lambda: al_bool((head(mtr) is None)))
                        m3 = tail(sc_ext)
                        et_local = xao_apply_imports_in_body(ext_forms, me3, xao_collect_top_shadow(ext_forms, {}))
                        et3 = xao_shadow_merge_op_only(et2, et_local)
                        return xao_mg_import_loop_t(tail(imps), forms, search_roots, m3, unres2, me3, et3, es3, vis2, tail(mtr), pc2)

# Stack-walk an expression to detect any list headed by a known macro name. Quoted data is walked too: `(quote ...)`
# is also a case/cond/match clause or a binding named quote, and over-approximating only keeps more defs verbatim.
def xao_mg_walk(stk: list[Any], macros: Any) -> bool:
    if (stk is None):
        return None
    else:
        e = head(stk)
        if (not pairp(e)):
            return xao_mg_walk(tail(stk), macros)
        elif (al_eq(head(e), sym("pack-dyn")) and pairp(tail(e))):
            return xao_mg_walk(xao_mg_push_elems(tail(tail(e)), tail(stk)), macros)
        elif (symbolp(head(e)) and (head(e) in macros)):
            return True
        else:
            return xao_mg_walk(xao_mg_push_elems(e, tail(stk)), macros)

# Push proper list elements onto the macro-guard traversal stack.
def xao_mg_push_elems(l, stk: list[Any]) -> list[Any]:
    if pairp(l):
        return xao_mg_push_elems(tail(l), cons(head(l), stk))
    else:
        return stk

# Module form shape the optimizer recurses into (shared by the optimizer, the protect pass and the restore pass).
def xao_opt_module_form_p(f) -> bool:
    return (
        pairp(f) and
        (
            al_eq(head(f), sym("module")) and
            (al_bool((xao_proper_list_len(f) >= 2)) and symbolp(head(tail(f))))
        )
    )

# Trait declaration shape `(trait (TraitName tyvar ...) member-spec ...)` (Wave-T9C, and the Wave-T15 N-ary and
# associated-type forms): recognized only so the form is kept verbatim and its method names shadow same-named
# builtins. Any other `trait` form makes the guarded entry keep the whole program verbatim.
def xao_opt_trait_form_p(f) -> bool:
    return xao_t15_trait_form_p(f)

# Concrete impl shape `(impl (TraitName T1 ... Tn) member ...)` the optimizer recurses into (shared by the optimizer,
# defun counting, the protect pass and the restore pass); each implemented type may be any type name, builtins
# included, or a container application such as `(list i64)`. The Wave-T15 shared rule keeps it apart from the
# parameterized shape.
def xao_opt_impl_form_p(f) -> bool:
    return xao_t15_cimpl_form_p(f)

# Recognize an implemented type in an impl header: a plain type name or a container application such as
# `(list i64)` or `(pair a b)`, never an empty or non-symbol-headed form.
def xao_impl_type_expr_ok_p(ty) -> bool:
    return al_or(
        xao_non_nil_sym_p(ty),
        lambda: (
            (
                (xao_non_nil_sym_p(head(ty)) if pairp(tail(ty)) else None)
                if al_truthy(xao_proper_list_p(ty))
                else None
            )
            if pairp(ty)
            else None
        )
    )

# Parameterized impl shape `(impl (a (b Trait ...) ...) (TraitName P1 ... Pn) member ...)`: the variable list (bare
# or trait-bounded) precedes the applied head. Recognized so its members optimize like a plain impl's while the
# variable list and head are reprinted verbatim; the Wave-T15 shared rule keeps it apart from the concrete shape.
def xao_opt_param_impl_form_p(f) -> bool:
    return xao_t15_pimpl_form_p(f)

# Member forms of a recognized impl block: a parameterized impl carries its constraint list and applied head type
# before the members, a plain Wave-T9C impl only its `(Trait Type)` header.
def xao_impl_member_forms(f):
    if al_truthy(xao_opt_param_impl_form_p(f)):
        return tail(tail(tail(f)))
    else:
        return tail(tail(f))

# Defun form shape the per-defun optimizer accepts, shared by the top-level branch, impl members and defun counting.
def xao_opt_defun_form_p(f) -> bool:
    return (
        (
            (
                (xao_proper_list_p(nth(2, f)) if al_truthy(xao_fn_hdr_valid_p(head(tail(f)))) else None)
                if (xao_proper_list_len(f) >= 4)
                else None
            )
            if al_truthy(xao_defun_head_p(head(f)))
            else None
        )
        if pairp(f)
        else None
    )

# Def form the optimizer would rewrite whose tail mentions a known macro call, so it must be kept verbatim.
def xao_mg_guarded_def_p(f, macros: Any) -> bool:
    return (
        (
            (
                (
                    (xao_mg_walk(tail(tail(tail(f))), macros) if al_truthy(xao_proper_list_p(nth(2, f))) else None)
                    if al_truthy(xao_fn_hdr_valid_p(head(tail(f))))
                    else None
                )
                if (xao_proper_list_len(f) >= 4)
                else None
            )
            if al_truthy(xao_defun_head_p(head(f)))
            else None
        )
        if pairp(f)
        else None
    )

# Swap each guarded def for a same-header placeholder with an atom body (never rewritten, still shadows its name);
# returns (values forms count). Nothing in-band marks it: the restore pass matches forms by position.
def xao_mg_protect_loop(forms: list[Any], macros: Any, acc: list[Any], n: int) -> tuple[list[Any], int]:
    if (forms is None):
        return (reverse(acc), n)
    else:
        f = head(forms)
        if al_truthy(xao_opt_module_form_p(f)):
            sub, n2 = xao_mg_protect_loop(tail(tail(f)), macros, None, n)
            return xao_mg_protect_loop(tail(forms), macros, cons(cons(sym("module"), cons(head(tail(f)), sub)), acc), n2)
        elif al_truthy(xao_opt_impl_form_p(f)):
            sub, n2 = xao_mg_protect_loop(tail(tail(f)), macros, None, n)
            return xao_mg_protect_loop(tail(forms), macros, cons(cons(sym("impl"), cons(head(tail(f)), sub)), acc), n2)
        elif al_truthy(xao_opt_param_impl_form_p(f)):
            sub, n2 = xao_mg_protect_loop(tail(tail(tail(f))), macros, None, n)
            return xao_mg_protect_loop(tail(forms), macros, cons(cons(sym("impl"), cons(head(tail(f)), cons(nth(2, f), sub))), acc), n2)
        elif al_truthy(xao_mg_guarded_def_p(f, macros)):
            return xao_mg_protect_loop(tail(forms), macros, cons([head(f), head(tail(f)), nth(2, f), None], acc), al_wrap((n + 1)))
        else:
            return xao_mg_protect_loop(tail(forms), macros, cons(f, acc), n)

# Walk original and optimized forms in lockstep (the optimizer keeps form count and order), putting every guarded
# def back verbatim; returns (ok . forms), ok = nil on any shape mismatch so the caller can fail closed.
def xao_mg_restore_loop(forms: list[Any], oforms: list[Any], macros: Any, acc: list[Any]) -> tuple[bool, Any]:
    if (forms is None):
        if (oforms is None):
            return cons(True, reverse(acc))
        else:
            return cons(None, None)
    elif (not pairp(oforms)):
        return cons(None, None)
    else:
        f = head(forms)
        of = head(oforms)
        if al_truthy(xao_opt_module_form_p(f)):
            if (pairp(of) and
                al_eq(head(of), sym("module")) and
                pairp(tail(of)) and
                al_equal(head(tail(of)), head(tail(f)))):
                sub = xao_mg_restore_loop(tail(tail(f)), tail(tail(of)), macros, None)
                if al_truthy(head(sub)):
                    return xao_mg_restore_loop(tail(forms), tail(oforms), macros, cons(cons(sym("module"), cons(head(tail(f)), tail(sub))), acc))
                else:
                    return sub
            else:
                return cons(None, None)
        elif al_truthy(xao_opt_impl_form_p(f)):
            if (pairp(of) and
                al_eq(head(of), sym("impl")) and
                pairp(tail(of)) and
                al_equal(head(tail(of)), head(tail(f)))):
                sub = xao_mg_restore_loop(tail(tail(f)), tail(tail(of)), macros, None)
                if al_truthy(head(sub)):
                    return xao_mg_restore_loop(tail(forms), tail(oforms), macros, cons(cons(sym("impl"), cons(head(tail(f)), tail(sub))), acc))
                else:
                    return sub
            else:
                return cons(None, None)
        elif al_truthy(xao_opt_param_impl_form_p(f)):
            if (pairp(of) and
                al_eq(head(of), sym("impl")) and
                (xao_proper_list_len(of) >= 3) and
                al_equal(head(tail(of)), head(tail(f))) and
                al_equal(nth(2, of), nth(2, f))):
                sub = xao_mg_restore_loop(tail(tail(tail(f))), tail(tail(tail(of))), macros, None)
                if al_truthy(head(sub)):
                    return xao_mg_restore_loop(tail(forms), tail(oforms), macros, cons(cons(sym("impl"), cons(head(tail(f)), cons(nth(2, f), tail(sub)))), acc))
                else:
                    return sub
            else:
                return cons(None, None)
        elif al_truthy(xao_mg_guarded_def_p(f, macros)):
            return xao_mg_restore_loop(tail(forms), tail(oforms), macros, cons(f, acc))
        else:
            return xao_mg_restore_loop(tail(forms), tail(oforms), macros, cons(of, acc))

# Top-level forms that can only define/declare something by themselves.  ANY other top-level form is a
# macro call (or unknown form) that may itself generate defmacro/def forms alien-opt cannot see, so the whole file
# then falls back to strict mode (every call head must be a core form/builtin or defined by a literal def here).
def xao_mg_decl_head_p(hd: str) -> bool:
    return al_or(
        xao_defun_head_p(hd),
        lambda: (
            al_eq(hd, sym("defmacro")) or
            (
                al_eq(hd, sym("defstruct")) or
                (
                    al_eq(hd, sym("struct")) or
                    (
                        al_eq(hd, sym("data")) or
                        (
                            al_eq(hd, sym("newtype")) or
                            (
                                al_eq(hd, sym("type")) or
                                (
                                    al_eq(hd, sym("module")) or
                                    (
                                        al_eq(hd, sym("import")) or
                                        (al_eq(hd, sym("export")) or (al_eq(hd, sym("trait")) or al_eq(hd, sym("impl"))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Test whether a form mentions a given symbol anywhere in its tree, vectors included (used to spot macro-generating
# macros).
def xao_mg_mentions_p(stk: list[Any], sym_2: str) -> bool:
    if (stk is None):
        return None
    else:
        e = head(stk)
        if pairp(e):
            return xao_mg_mentions_p(cons(head(e), cons(tail(e), tail(stk))), sym_2)
        elif vecp(e):
            return xao_mg_mentions_p(xao_push_vec_elems(e, al_wrap((al_len(e) - 1)), tail(stk)), sym_2)
        elif al_eq(e, sym_2):
            return True
        else:
            return xao_mg_mentions_p(tail(stk), sym_2)

# Every symbol atom under the forms, vectors included (an unquote inside a quasiquoted #(...) is code), is a possible
# generated macro name.
def xao_mg_add_atoms(stk: list[Any], m: XaoSymSet) -> XaoSymSet:
    if (stk is None):
        return m
    else:
        e = head(stk)
        if pairp(e):
            return xao_mg_add_atoms(cons(head(e), cons(tail(e), tail(stk))), m)
        elif vecp(e):
            return xao_mg_add_atoms(xao_push_vec_elems(e, al_wrap((al_len(e) - 1)), tail(stk)), m)
        elif (symbolp(e) and (not (e is None))):
            return xao_mg_add_atoms(tail(stk), map_put(m, e, True))
        else:
            return xao_mg_add_atoms(tail(stk), m)

# Returns (cons strict-p macro-map). A form headed by a known macro is a macro call even when its name is a declaration
# keyword the compiler does not reserve for macros (`type`), so it makes the file strict.
def xao_mg_scan_toplevel(forms: list[Any], strict: bool, m: XaoSymSet) -> tuple[bool, XaoSymSet]:
    if (forms is None):
        return cons(strict, m)
    else:
        f = head(forms)
        if (not pairp(f)):
            return xao_mg_scan_toplevel(tail(forms), strict, m)
        elif (symbolp(head(f)) and al_eq(head(f), sym("module")) and al_truthy(xao_proper_list_p(f))):
            r = xao_mg_scan_toplevel(tail(tail(f)), strict, m)
            return xao_mg_scan_toplevel(tail(forms), head(r), tail(r))
        elif (symbolp(head(f)) and
            al_eq(head(f), sym("impl")) and
            (not (head(f) in m)) and
            al_truthy(xao_proper_list_p(f))):
            r = xao_mg_scan_toplevel(xao_t15_drop_assoc_bindings(xao_impl_member_forms(f)), strict, m)
            return xao_mg_scan_toplevel(tail(forms), head(r), tail(r))
        elif (symbolp(head(f)) and al_truthy(xao_mg_decl_head_p(head(f))) and (not (head(f) in m))):
            return xao_mg_scan_toplevel(tail(forms), (
                strict
                if al_truthy(strict)
                else (xao_mg_mentions_p([tail(f)], sym("defmacro")) if al_eq(head(f), sym("defmacro")) else None)
            ), m)
        else:
            return xao_mg_scan_toplevel(tail(forms), True, xao_mg_add_atoms([f], m))

# Iterative O(1)-stack check whether `(module ...)` nesting exceeds max-depth (fail-closed guard against O(D^3) nested-module DoS).
# local
def xao_mod_depth_work(stk: list[tuple[list[Any], int]], max_d: int) -> bool:
    if (stk is None):
        return None
    else:
        it = head(stk)
        forms = head(it)
        d = tail(it)
        rest = tail(stk)
        if (not pairp(forms)):
            return xao_mod_depth_work(rest, max_d)
        else:
            f = head(forms)
            tail_2 = tail(forms)
            if (pairp(f) and
                al_eq(head(f), sym("module")) and
                pairp(tail(f)) and
                al_truthy(xao_proper_list_p(f))):
                if (d >= max_d):
                    return True
                else:
                    return xao_mod_depth_work(cons(
                        cons(tail(tail(f)), al_wrap((d + 1))),
                        (cons(cons(tail_2, d), rest) if pairp(tail_2) else rest)
                    ), max_d)
            else:
                return xao_mod_depth_work((cons(cons(tail_2, d), rest) if pairp(tail_2) else rest), max_d)

# True when any `(module ...)` chain in `forms` nests deeper than 16 levels.
def xao_mod_depth_exceeded_p(forms: list[Any]) -> bool:
    return xao_mod_depth_work([cons(forms, 0)], 16)

# Iterative O(1)-stack defun counter across top-level, module, and impl forms (avoids stack overflow on deep nesting).
# local
def xao_count_defuns_work(stk: list[list[Any]], acc: int) -> int:
    if (stk is None):
        return acc
    else:
        forms = head(stk)
        rest = tail(stk)
        if (not pairp(forms)):
            return xao_count_defuns_work(rest, acc)
        else:
            f = head(forms)
            tail_2 = tail(forms)
            r1 = (cons(tail_2, rest) if pairp(tail_2) else rest)
            if (pairp(f) and
                al_eq(head(f), sym("module")) and
                (xao_proper_list_len(f) >= 2) and
                symbolp(head(tail(f)))):
                return xao_count_defuns_work(cons(tail(tail(f)), r1), acc)
            elif al_truthy(xao_opt_impl_form_p(f)):
                return xao_count_defuns_work(cons(tail(tail(f)), r1), acc)
            elif al_truthy(xao_opt_param_impl_form_p(f)):
                return xao_count_defuns_work(cons(tail(tail(tail(f))), r1), acc)
            elif al_truthy(xao_opt_defun_form_p(f)):
                return xao_count_defuns_work(r1, al_wrap((acc + 1)))
            else:
                return xao_count_defuns_work(r1, acc)

# Count valid defun forms at top level and inside modules and impls, parameterized impls included (for fail-closed
# stats when imports are unresolved).
def xao_count_defuns(forms: list[Any], acc: int) -> int:
    return xao_count_defuns_work([forms], acc)

# Resolve imports across dir and repeatable lib-dirs once for the guard and the ->> check:
# #(macros unresolved-p mod-exports ext-top-shadow ext-strict-p mod-tdecls).
# Fails closed in O(N) time and O(1) stack if `(module ...)` nesting exceeds 16 levels.
# !caps: (!fs-ro !try)
def xao_mg_resolve(forms: list[Any], dir: str, lib_dirs: XaoStrList) -> list[Any]:
    if al_truthy(xao_mod_depth_exceeded_p(forms)):
        return [{}, True, {}, {}, True, {}]
    else:
        m0 = xao_mg_collect(forms, None, None, {})
        me0 = xao_collect_mod_exports_with_imps(forms, xao_collect_mod_exports(forms, {}))
        m1, unres, mod_exps, ext_top, ext_strict, _vis, mod_tdecls, _pc = xao_mg_import_loop_t(xao_mg_imports(forms, None), forms, cons(dir, lib_dirs), m0, None, me0, {}, None, {}, {}, {})
        return [m1, unres, mod_exps, ext_top, ext_strict, mod_tdecls]

