# [Alien pure view (python) | 9 fns, 0 structs | 4 effectful]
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

# Format a user-facing CLI flag name for an alien-eval mode symbol.
# local
def xae_mode_flag(m) -> str:
    if al_eq(m, sym("self-test")):
        return "--self-test"
    elif al_eq(m, sym("eval-file")):
        return "--eval-file"
    elif al_eq(m, sym("eval-expr")):
        return "--eval"
    elif al_eq(m, sym("dist-node2")):
        return "--dist-node2"
    else:
        return ""

# Reject conflicting or repeated mode flags, otherwise continue parsing with `new-mode`.
# local
def xae_cli_set_mode(cur, new_mode):
    if (cur is None):
        return None
    else:
        return [sym("err"), ("Conflicting mode flags: " + xae_mode_flag(cur) + " and " + xae_mode_flag(new_mode))]

# Reject CLI options that the selected mode cannot honor so flags are never silently dropped.
# local
def xae_cli_mode_err(cfg):
    mode = al_at(cfg, 0)
    call_fn = al_at(cfg, 2)
    args_str = al_at(cfg, 3)
    raw_flag = al_at(cfg, 4)
    contracts = al_at(cfg, 7)
    if ((mode is None) or al_eq(mode, sym("err")) or al_eq(mode, sym("help"))):
        return None
    elif ((not (call_fn is None)) and (not al_eq(mode, sym("eval-file")))):
        return ("--call cannot be combined with " + xae_mode_flag(mode))
    elif ((not (args_str is None)) and (not al_eq(mode, sym("eval-file")))):
        return ("--args cannot be combined with " + xae_mode_flag(mode))
    elif ((not (args_str is None)) and (call_fn is None)):
        return "--args requires --call <fn>"
    elif ((al_eq(mode, sym("self-test")) or al_eq(mode, sym("dist-node2"))) and
        (al_truthy(raw_flag) or al_truthy(contracts))):
        return (("--raw" if al_truthy(raw_flag) else "--check-contracts") + " cannot be combined with " + xae_mode_flag(mode))
    else:
        return None

# Parse flags once so a path or argument that spells --check-contracts stays data.
def xae_cli_parse(argv: XaeStrList, mode, eval_file, call_fn, args_str, raw_flag: bool, eval_expr, dist_args, contracts: bool) -> list[Any]:
    if (argv is None):
        cfg = [mode, eval_file, call_fn, args_str, raw_flag, eval_expr, dist_args, contracts]
        merr = xae_cli_mode_err(cfg)
        if (merr is None):
            return cfg
        else:
            return [sym("err"), merr]
    else:
        a = head(argv)
        rem = tail(argv)
        if al_equal(a, "--"):
            cfg = [mode, eval_file, call_fn, args_str, raw_flag, eval_expr, dist_args, contracts]
            merr = xae_cli_mode_err(cfg)
            if (merr is None):
                return cfg
            else:
                return [sym("err"), merr]
        elif (al_equal(a, "--gc-size") or al_equal(a, "--gc-thresh")):
            if pairp(rem):
                return xae_cli_parse(tail(rem), mode, eval_file, call_fn, args_str, raw_flag, eval_expr, dist_args, contracts)
            else:
                return [sym("err"), ("Missing value for " + a)]
        elif (al_equal(a, "--gc-stats") or al_equal(a, "--profile")):
            return xae_cli_parse(rem, mode, eval_file, call_fn, args_str, raw_flag, eval_expr, dist_args, contracts)
        elif al_equal(a, "--check-contracts"):
            return xae_cli_parse(rem, mode, eval_file, call_fn, args_str, raw_flag, eval_expr, dist_args, True)
        elif (al_equal(a, "--help") or al_equal(a, "-h")):
            return [sym("help")]
        elif al_equal(a, "--self-test"):
            ce = xae_cli_set_mode(mode, sym("self-test"))
            if (ce is None):
                return xae_cli_parse(rem, sym("self-test"), eval_file, call_fn, args_str, raw_flag, eval_expr, dist_args, contracts)
            else:
                return ce
        elif al_equal(a, "--raw"):
            return xae_cli_parse(rem, mode, eval_file, call_fn, args_str, True, eval_expr, dist_args, contracts)
        elif al_equal(a, "--eval-file"):
            ce = xae_cli_set_mode(mode, sym("eval-file"))
            if (not (ce is None)):
                return ce
            elif pairp(rem):
                return xae_cli_parse(tail(rem), sym("eval-file"), head(rem), call_fn, args_str, raw_flag, eval_expr, dist_args, contracts)
            else:
                return [sym("err"), "Missing path for --eval-file"]
        elif al_equal(a, "--call"):
            if pairp(rem):
                return xae_cli_parse(tail(rem), mode, eval_file, head(rem), args_str, raw_flag, eval_expr, dist_args, contracts)
            else:
                return [sym("err"), "Missing fn for --call"]
        elif al_equal(a, "--args"):
            if pairp(rem):
                return xae_cli_parse(tail(rem), mode, eval_file, call_fn, head(rem), raw_flag, eval_expr, dist_args, contracts)
            else:
                return [sym("err"), "Missing sexp for --args"]
        elif al_equal(a, "--eval"):
            ce = xae_cli_set_mode(mode, sym("eval-expr"))
            if (not (ce is None)):
                return ce
            elif pairp(rem):
                return xae_cli_parse(tail(rem), sym("eval-expr"), eval_file, call_fn, args_str, raw_flag, head(rem), dist_args, contracts)
            else:
                return [sym("err"), "Missing expr for --eval"]
        elif al_equal(a, "--dist-node2"):
            ce = xae_cli_set_mode(mode, sym("dist-node2"))
            if (not (ce is None)):
                return ce
            elif (pairp(rem) and pairp(tail(rem)) and pairp(tail(tail(rem)))):
                return xae_cli_parse(tail(tail(tail(rem))), sym("dist-node2"), eval_file, call_fn, args_str, raw_flag, eval_expr, [head(rem), head(tail(rem)), nth(2, rem)], contracts)
            else:
                return [sym("err"), "Missing args for --dist-node2"]
        else:
            return [sym("err"), ("Unknown CLI option: " + a)]

# Prints an evaluation result either raw (for strings under --raw) or formatted via xae-format-sexp.
# !caps: !io
def xae_print_result(val, raw_flag):
    if (al_truthy(raw_flag) and stringp(val)):
        return print(val)
    else:
        return print(xae_format_sexp(val))

# Loads and evaluates a regular source file from disk, optionally invoking --call with parsed --args, and returns a process exit code.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_cli_eval_file(path, call_fn, args_str, raw_flag, contracts: bool):
    st_r = xa_try((lambda : sys_stat(path)))
    if (not (vecp(st_r) and al_eq(al_at(st_r, 0), sym("ok")))):
        print("Error: cannot read file:", path)
        return 1
    else:
        st = al_at(st_r, 1)
        if (st is None):
            print("Error: file not found:", path)
            return 1
        elif (al_truthy(nth(3, st)) or (not al_num_eq((nth(2, st) & 61440), 32768))):
            print("Error: cannot read file:", path)
            return 1
        else:
            rd = xa_try((lambda : read_file(path)))
            if (not (vecp(rd) and al_eq(al_at(rd, 0), sym("ok")))):
                print("Error: cannot read file:", path)
                return 1
            else:
                src = al_at(rd, 1)
                env = map_put((xae_make_env_ct() if al_truthy(contracts) else xae_make_env()), 17, sym("check-maps"))
                load_ok, load_val, env1 = xae_try_run_ex(src, env)
                if (not al_truthy(load_ok)):
                    print("LispError:", load_val)
                    return 1
                elif (call_fn is None):
                    xae_print_result(load_val, raw_flag)
                    return 0
                elif (sym("xa-cli-main") in xae_genv_bindings(env1)):
                    call_r = xae_try_call(env1, "xa-cli-main", None)
                    if (not al_truthy(head(call_r))):
                        print("LispError:", tail(call_r))
                        return 1
                    else:
                        v = tail(call_r)
                        if al_truthy(fixnump(v)):
                            return (v & 255)
                        else:
                            return 0
                else:
                    parsed_a = (cons(True, None) if (args_str is None) else xae_try_parse_args(args_str))
                    if (not al_truthy(head(parsed_a))):
                        print("LispError:", tail(parsed_a))
                        return 1
                    else:
                        call_r = xae_try_call(env1, call_fn, tail(parsed_a))
                        if (not al_truthy(head(call_r))):
                            print("LispError:", tail(call_r))
                            return 1
                        else:
                            xae_print_result(tail(call_r), raw_flag)
                            return 0

# Evaluates an inline --eval expression string (honoring --check-contracts and --raw) and returns a process exit code.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_cli_eval_expr(src, raw_flag, contracts: bool):
    env = map_put((xae_make_env_ct() if al_truthy(contracts) else xae_make_env()), 17, sym("check-maps"))
    r = xae_try_run(src, env)
    if al_truthy(head(r)):
        xae_print_result(tail(r), raw_flag)
        return 0
    else:
        print("LispError:", tail(r))
        return 1

# Returns the canonical CLI usage line for alien-eval.
def xae_usage_line() -> str:
    return "Usage: alien-eval --self-test | --eval-file <path> [--call <fn>] [--args <sexp>] [--raw] [--check-contracts] | --eval <expr> [--raw] [--check-contracts] | --help"

# Standalone CLI entry point for alien-eval dispatching self-test, file/expr evaluation, distributed test worker, and help.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xa_cli_main():
    cfg = xae_cli_parse(tail(sys_argv()), None, None, None, None, None, None, None, None)
    mode = al_at(cfg, 0)
    if al_eq(mode, sym("self-test")):
        return xae_run_self_test()
    elif al_eq(mode, sym("eval-file")):
        return xae_cli_eval_file(al_at(cfg, 1), al_at(cfg, 2), al_at(cfg, 3), al_at(cfg, 4), al_at(cfg, 7))
    elif al_eq(mode, sym("eval-expr")):
        return xae_cli_eval_expr(al_at(cfg, 5), al_at(cfg, 4), al_at(cfg, 7))
    elif al_eq(mode, sym("dist-node2")):
        da = al_at(cfg, 6)
        return xae_run_dist_node2(nth(0, da), nth(1, da), nth(2, da))
    elif al_eq(mode, sym("err")):
        print("Error:", al_at(cfg, 1))
        return 1
    elif al_eq(mode, sym("help")):
        print(xae_usage_line())
        return 0
    else:
        print(xae_usage_line())
        return 1

