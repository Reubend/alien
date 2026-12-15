# [Alien pure view (python) | 7 fns, 0 structs | 4 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))

# Prints `alien-air-eval` CLI usage and supported flags to stdout and returns exit code 0.
# !caps: !io
def xaire_print_help() -> int:
    print("Usage: alien-air-eval [OPTIONS]")
    print("  --self-test           Run built-in AIR-H + AIR-L + fact-check self-test suite")
    print("  --file <path>         Load AIR module from file")
    print("  --eval '<air-mod>'    Load AIR module from string")
    print("  --call <fn>           Entry function (default: xa_main or main)")
    print("  --args '(<arg> ...)'  Optional ALIEN literal args")
    print("  --check-facts         Assert dynamic facts (§4.2) at defs, h.refine & params")
    print("  --fuel <N>            Execution fuel limit (default: 10000000)")
    print("  --expect-trap <KIND>  Exit 0 when execution traps with KIND")
    print("  --help, -h            Show this help message")
    return 0

# Constructs the default CLI option map (including the default 10,000,000 fuel limit).
def xaire_default_cfg() -> XaaeStrMap:
    m = {}
    m_2 = map_put(m, "self-test", None)
    m_3 = map_put(m_2, "file", None)
    m_4 = map_put(m_3, "eval", None)
    m_5 = map_put(m_4, "call", None)
    m_6 = map_put(m_5, "args", None)
    m_7 = map_put(m_6, "check-facts", None)
    m_8 = map_put(m_7, "fuel", 10000000)
    m_9 = map_put(m_8, "expect-trap", None)
    m_10 = map_put(m_9, "help", None)
    return m_10

# Tail-recursively parses CLI flags (`--self-test`, `--file`, `--eval`, `--call`, `--args`,
# `--check-facts`, `--fuel`, `--expect-trap`, `--help`).
def xaire_parse_cli(args: XaaeStrList, cfg: XaaeStrMap) -> XaaeParseRes:
    if (args is None):
        return cons(True, cfg)
    else:
        a = head(args)
        rem = tail(args)
        if (al_equal(a, "--help") or al_equal(a, "-h")):
            return xaire_parse_cli(rem, map_put(cfg, "help", True))
        elif al_equal(a, "--self-test"):
            return xaire_parse_cli(rem, map_put(cfg, "self-test", True))
        elif al_equal(a, "--check-facts"):
            return xaire_parse_cli(rem, map_put(cfg, "check-facts", True))
        elif al_equal(a, "--file"):
            if (rem is None):
                return cons(None, "missing value for --file")
            else:
                return xaire_parse_cli(tail(rem), map_put(cfg, "file", head(rem)))
        elif al_equal(a, "--eval"):
            if (rem is None):
                return cons(None, "missing value for --eval")
            else:
                return xaire_parse_cli(tail(rem), map_put(cfg, "eval", head(rem)))
        elif al_equal(a, "--call"):
            if (rem is None):
                return cons(None, "missing value for --call")
            else:
                return xaire_parse_cli(tail(rem), map_put(cfg, "call", head(rem)))
        elif al_equal(a, "--args"):
            if (rem is None):
                return cons(None, "missing value for --args")
            else:
                return xaire_parse_cli(tail(rem), map_put(cfg, "args", head(rem)))
        elif al_equal(a, "--fuel"):
            if (rem is None):
                return cons(None, "missing value for --fuel")
            else:
                fs = head(rem)
                fv = (
                    None
                    if (al_num_eq(al_len(fs), 0) or (al_len(fs) > 19) or al_num_eq(al_at(fs, 0), 45))
                    else xaire_parse_int_str(fs)
                )
                if ((fv is None) or (not al_truthy(fixnump(fv))) or (fv < 0)):
                    return cons(None, ("invalid --fuel value: " + fs))
                else:
                    return xaire_parse_cli(tail(rem), map_put(map_put(cfg, "fuel", fv), "fuel-set", True))
        elif al_equal(a, "--expect-trap"):
            if (rem is None):
                return cons(None, "missing value for --expect-trap")
            else:
                return xaire_parse_cli(tail(rem), map_put(cfg, "expect-trap", head(rem)))
        else:
            return cons(None, ("unknown option: " + a))

# Parses the `--args` S-expression string into a proper list of entry arguments, rejecting malformed or dotted lists.
def xaire_parse_cli_args_str(s: str | None) -> XaaeParseRes:
    if (s is None):
        return xaire_ok(None)
    else:
        pr = xaire_safe_parse_lisp(s)
        if al_truthy(xaire_err_p(pr)):
            return pr
        else:
            fs = tail(pr)
            if (fs is None):
                return xaire_ok(None)
            elif ((tail(fs) is None) and al_truthy(xaire_proper_list_p(head(fs)))):
                return xaire_ok(head(fs))
            else:
                return xaire_err("invalid --args: expected exactly one proper list")

# Prints a CLI usage error to stderr and returns exit code 2.
# !caps: !io
def xaire_usage_err(msg: str) -> int:
    print_err(("alien-air-eval: error: " + msg))
    return 2

# Read an AIR module from a regular file, mapping stat/read failures to a CLI diagnostic.
# !caps: (!fs-ro !try)
def xaire_read_cli_file(fp: str) -> XaaeParseRes:
    r = xa_try(
        (lambda : (
            lambda st:
                (xaire_err(("file not found: " + fp)) if (st is None) else (xaire_err(("not a regular file: " + fp)) if (not al_num_eq((nth(2, st) & 61440), 32768)) else xaire_ok(read_file(fp))))
        )(sys_stat(fp)))
    )
    if al_eq(al_at(r, 0), sym("ok")):
        return al_at(r, 1)
    else:
        return xaire_err(("could not read file: " + fp + ": " + str(al_at(r, 1))))

# Exported CLI entrypoint dispatching --help, --self-test, or a module run with --expect-trap.
# !caps: (!io !fs-ro !try)
def xa_cli_main() -> int:
    pres = xaire_parse_cli(tail(sys_argv()), xaire_default_cfg())
    if (head(pres) is None):
        return xaire_usage_err(tail(pres))
    else:
        cfg = tail(pres)
        if al_truthy(cfg.get("help")):
            return xaire_print_help()
        elif al_truthy(cfg.get("self-test")):
            if (al_truthy(cfg.get("file")) or
                al_truthy(cfg.get("eval")) or
                al_truthy(cfg.get("call")) or
                al_truthy(cfg.get("args")) or
                al_truthy(cfg.get("check-facts")) or
                al_truthy(cfg.get("expect-trap")) or
                al_truthy(cfg.get("fuel-set"))):
                return xaire_usage_err("--self-test cannot be combined with execution options")
            else:
                return xaire_report_self_tests(xaire_run_all_self_tests(), 0, 0)
        elif ((cfg.get("file") is None) and (cfg.get("eval") is None)):
            return xaire_usage_err("must specify --self-test, --file <path>, or --eval '<air-module>'")
        elif ((not (cfg.get("file") is None)) and (not (cfg.get("eval") is None))):
            return xaire_usage_err("cannot specify both --file and --eval")
        else:
            src_res = (
                xaire_ok(cfg.get("eval"))
                if (not (cfg.get("eval") is None))
                else xaire_read_cli_file(cfg.get("file"))
            )
            if al_truthy(xaire_err_p(src_res)):
                print_err(("alien-air-eval: error: " + tail(src_res)))
                return 1
            else:
                ar = xaire_parse_cli_args_str(cfg.get("args"))
                if al_truthy(xaire_err_p(ar)):
                    return xaire_usage_err(tail(ar))
                else:
                    res = xaire_run_src(tail(src_res), cfg.get("call"), tail(ar), cfg.get("fuel"), cfg.get("check-facts"))
                    out = xaire_res_ok_str(res)
                    exp_trap = cfg.get("expect-trap")
                    print(out)
                    if al_eq(head(res), sym("done")):
                        if (exp_trap is None):
                            return 0
                        else:
                            return 1
                    elif al_eq(head(res), sym("trap")):
                        if ((not (exp_trap is None)) and al_equal(nth(1, res), exp_trap)):
                            return 0
                        else:
                            return 1
                    elif al_eq(head(res), sym("fact-fail")):
                        if ((not (exp_trap is None)) and al_equal(exp_trap, "fact-fail")):
                            return 0
                        else:
                            return 1
                    else:
                        return 1

