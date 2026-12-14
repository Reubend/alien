% [Alien pure view (erlang) | 98 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_pjtr_fpx_prelude/2, xar_emit_ret_str/4, xar_emit_pass/3, xar_unwrap_fn_type/1, xar_fmt_rust_closure_params/3, xar_render_rust_typed_lambda/6, xar_bounds_has_tv_loop/3, xar_rust_rhs_bounded_var_p/2, xar_render_let_rhs/6, xar_render_let_type/5, xar_let_prep_loop/7, xar_emit_let_line/6, xar_emit_let_bnds/4, xar_letstar_emit_loop/6, xar_fill_default_tys/3, xar_mvlet_bind_loop/6, xar_emit_mvlet/6, xar_if_parts/1, xar_ifcond_push_body/3, xar_render_if_chain/10, xar_render_cond_chain/8, xar_py_lit_key_p/1, xar_py_lit_keys_p/1, xar_py_case_match_ok_p/1, xar_py_lit_pat_str/1, xar_py_lit_pat_list/2, xar_render_py_case_match/7, xar_render_case_if/9, xar_case_if_cond/6, xar_js_switch_labels/4, xar_render_js_switch/8, xar_py_case_no_num_key_p/1, xar_py_case_no_num_keys_p/1, xar_py_case_match_safe_p/1, xar_render_case_stmt/7, xar_rust_lit_pat_str/1, xar_rust_lit_pat_list/2, xar_render_rust_case_match/7, xar_render_match_clauses_on_var/8, xar_render_match_stmt/7, xar_render_recv_match_stmt/6, xar_stmts_any_need_block_p/2, xar_monadic_form_p/1, xar_py_monadic_expr/3, xar_stmt_needs_block_p/2, xar_render_stmts/7, xar_rest_elem_ty/3, xar_bind_typed_params_rest/9, xar_bind_typed_params_loop/6, xar_bind_params/4, xar_fmt_py_params_ex/4, xar_fmt_js_params/3, xar_fmt_ts_params_ex/4, xar_fmt_ts_params/3, xar_fmt_rust_params_ex/4, xar_make_ens_env/2, xar_ctx_add_kv_loop/4, xar_env_to_mod_ctx/1, xar_env_add_only/3, xar_env_add_keys/3, xar_add_used_idents/4, xar_ts_bind_only_rmap/5, xar_env_apply_import/4, xar_render_contract_asserts/6, xar_jsdoc_contract_tags/6, xar_js_jsdoc_tags/7, xar_render_decreases_comments/5, xar_render_cap_comment/2, xar_render_uniq_comment/2, xar_bind_defun_params_keep_used/5, xar_outer_tpset/4, xar_render_defun_env_ex/6, xar_render_defun_env/5, xar_prep_struct_fields_in/7, xar_pascal_tparams/3, xar_render_defstruct_env/4, xar_rust_struct_ctor/7, xar_trait_tp_stbl/4]).

%% Emit the Python float bridge. FastTwoSum and round-to-odd leave only one binary32 rounding.
% local
% -spec xar_py_fpx_prelude(map()) -> string().
xar_py_fpx_prelude(Used) ->
    (case (maps:is_key("al_f32_fma", Used) orelse maps:is_key("al_f16_narrow", Used)) of
    true -> ("def al_round_f32(x):\n" ++ "    import math, struct\n" ++ "    try:\n        return struct.unpack('>f', struct.pack('>f', x))[0]\n" ++ "    except OverflowError:\n        return math.copysign(math.inf, x)\n");
    false -> ""
end ++ xar_pjtr_m_prelude(
    Used,
    ("al_f64_fma")(("def al_f64_fma(a, b, c):\n" ++ "    from math import fma  # Python 3.13+; no unfused fallback.\n" ++ "    return fma(a, b, c)\n")),
    ("al_f64_floor")(("def al_f64_floor(x):\n" ++ "    import math\n" ++ "    return x if (not math.isfinite(x) or x == 0.0) else float(math.floor(x))\n")),
    ("al_f64_ceil")(("def al_f64_ceil(x):\n" ++ "    import math\n" ++ "    if not math.isfinite(x) or x == 0.0: return x\n" ++ "    r = float(math.ceil(x))\n" ++ "    return -0.0 if (r == 0.0 and x < 0.0) else r\n")),
    ("al_f64_trunc")(("def al_f64_trunc(x):\n" ++ "    import math\n" ++ "    if not math.isfinite(x) or x == 0.0: return x\n" ++ "    r = float(math.trunc(x))\n" ++ "    return -0.0 if (r == 0.0 and x < 0.0) else r\n")),
    ("al_f32_fma")(("def al_f32_fma(a, b, c):\n" ++ "    import math, struct\n" ++ "    a, b, c = al_round_f32(a), al_round_f32(b), al_round_f32(c)\n" ++ "    p = a * b  # The binary32 product is exact in binary64.\n" ++ "    if abs(p) < abs(c): p, c = c, p\n" ++ "    s = p + c\n" ++ "    if not math.isfinite(s): return s\n" ++ "    err = c - (s - p)  # FastTwoSum residual.\n" ++ "    if err != 0 and struct.pack('>d', s)[-1] & 1 == 0:\n" ++ "        s = math.nextafter(s, math.copysign(math.inf, err))\n" ++ "    return al_round_f32(s)\n")),
    ("al_f16_widen")(("def al_f16_widen(h):\n" ++ "    import struct\n" ++ "    sign, exp, frac = (h & 0x8000) << 48, (h >> 10) & 31, h & 1023\n" ++ "    if exp == 0: return (-1.0 if sign else 1.0) * (frac * (2.0 ** -24))\n" ++ "    if exp == 31 and frac: frac |= 512  # Quiet, preserving sign and payload.\n" ++ "    bits = sign | ((2047 if exp == 31 else exp + 1008) << 52) | (frac << 42)\n" ++ "    return struct.unpack('>d', struct.pack('>Q', bits))[0]\n")),
    ("al_f16_narrow")(("def al_f16_narrow(x):\n" ++ "    import math, struct\n" ++ "    x = al_round_f32(x)\n" ++ "    if math.isnan(x): return 0x7e00\n" ++ "    try:\n        return int.from_bytes(struct.pack('>e', x), 'big')\n" ++ "    except OverflowError:\n        return 0xfc00 if x < 0.0 else 0x7c00\n"))
)).

%% Emit typed Rust helpers without relying on an unstable f16 type or casting a fused f64 result to f32.
% local
% -spec xar_rust_fpx_prelude(map()) -> string().
xar_rust_fpx_prelude(Used) ->
    xar_pjtr_m_prelude(
        Used,
        ("al_f64_fma")("fn al_f64_fma(a: f64, b: f64, c: f64) -> f64 { f64::mul_add(a, b, c) }\n"),
        ("al_f64_floor")("fn al_f64_floor(x: f64) -> f64 { f64::floor(x) }\n"),
        ("al_f64_ceil")("fn al_f64_ceil(x: f64) -> f64 { f64::ceil(x) }\n"),
        ("al_f64_trunc")("fn al_f64_trunc(x: f64) -> f64 { f64::trunc(x) }\n"),
        ("al_f32_fma")(("fn al_f32_fma(a: f64, b: f64, c: f64) -> f64 {\n" ++ "    f32::mul_add(a as f32, b as f32, c as f32) as f64\n}\n")),
        ("al_f16_widen")(("fn al_f16_widen(h: i64) -> f64 {\n" ++ "    let sign = ((h as u64) & 0x8000) << 48;\n" ++ "    let exp = ((h as u64) >> 10) & 31;\n" ++ "    let mut frac = (h as u64) & 1023;\n" ++ "    if exp == 0 { return f64::from_bits(sign | ((frac as f64) / 16777216.0).to_bits()); }\n" ++ "    if exp == 31 && frac != 0 { frac |= 512; } // Quiet, preserving sign and payload.\n" ++ "    f64::from_bits(sign | ((if exp == 31 { 2047 } else { exp + 1008 }) << 52) | (frac << 42))\n}\n")),
        ("al_f16_narrow")(("fn al_f16_narrow(x: f64) -> i64 {\n" ++ "    let bits = (x as f32).to_bits();\n" ++ "    let (sign, exp, frac) = ((bits >> 16) & 0x8000, (bits >> 23) & 255, bits & 0x7fffff);\n" ++ "    if exp == 255 && frac != 0 { return 0x7e00; }\n" ++ "    if exp >= 143 { return (sign | 0x7c00) as i64; }\n" ++ "    if exp < 102 { return sign as i64; }\n" ++ "    let (base, shift, mant) = if exp >= 113 { ((exp - 112) << 10, 13, frac) }\n" ++ "        else { (0, 126 - exp, frac | 0x800000) };\n" ++ "    // Add half minus one, plus the retained bit for ties-to-even.\n" ++ "    let rounded = (mant + ((1 << (shift - 1)) - 1) + ((mant >> shift) & 1)) >> shift;\n" ++ "    (sign | (base + rounded)) as i64\n}\n"))
    ).

%% Align exact signed significands as BigInts and round once to the requested format, including subnormals.
% local
% -spec xar_js_soft_fma(boolean()) -> string().
xar_js_soft_fma(Ts) ->
    Num = case al_truthy(Ts) of
        true -> ": number";
        false -> ""
    end,
    ("function al_soft_fma(a" ++ Num ++ ", b" ++ Num ++ ", c" ++ Num ++ ", p" ++ Num ++ ", minExp" ++ Num ++ ")" ++ Num ++ " {\n" ++ "  if (!Number.isFinite(a) || !Number.isFinite(b)) return a * b + c;\n" ++ "  if (!Number.isFinite(c)) return c;\n" ++ "  const view = new DataView(new ArrayBuffer(8));\n" ++ "  function unpack(x" ++ Num ++ ")" ++ case al_truthy(Ts) of
    true -> ": [bigint, number, boolean]";
    false -> ""
end ++ " {\n" ++ "    view.setFloat64(0, x);\n" ++ "    const bits = view.getBigUint64(0), e = Number((bits >> 52n) & 2047n);\n" ++ "    const negative = (bits >> 63n) !== 0n;\n" ++ "    const m = (bits & ((1n << 52n) - 1n)) | (e === 0 ? 0n : 1n << 52n);\n" ++ "    return [negative ? -m : m, Math.max(1, e) - 1075, negative];\n" ++ "  }\n" ++ "  const [am, ae, an] = unpack(a), [bm, be, bn] = unpack(b), [cm, ce, cn] = unpack(c);\n" ++ "  const pe = ae + be, base = Math.min(pe, ce);\n" ++ "  const sum = ((am * bm) << BigInt(pe - base)) + (cm << BigInt(ce - base));\n" ++ "  if (sum === 0n) return an !== bn && cn ? -0 : 0;\n" ++ "  const mag = sum < 0n ? -sum : sum;\n" ++ "  const shift = Math.max(0, mag.toString(2).length - p, minExp - base);\n" ++ "  let q = mag >> BigInt(shift);\n" ++ "  if (shift > 0) {\n" ++ "    const half = 1n << BigInt(shift - 1), rem = mag - (q << BigInt(shift));\n" ++ "    if (rem > half || (rem === half && (q & 1n) !== 0n)) q += 1n;\n" ++ "  }\n" ++ "  const e = base + shift;\n" ++ "  // Construct the scale exactly (including subnormal powers of two).\n" ++ "  view.setBigUint64(0, e < -1022 ? 1n << BigInt(e + 1074) : BigInt(Math.min(e, 1024) + 1023) << 52n);\n" ++ "  const rounded = Number(q) * view.getFloat64(0);\n" ++ "  return sum < 0n ? -rounded : rounded;\n" ++ "}\n").

%% Emit JS/TS wrappers over the exact core and half converters using explicit IEEE bit layouts.
% local
% -spec xar_js_fpx_prelude(map(), boolean()) -> string().
xar_js_fpx_prelude(Used, Ts) ->
    Num = case al_truthy(Ts) of
        true -> ": number";
        false -> ""
    end,
    Big = case al_truthy(Ts) of
        true -> ": bigint";
        false -> ""
    end,
    (case (maps:is_key("al_f64_fma", Used) orelse maps:is_key("al_f32_fma", Used)) of
    true -> xar_js_soft_fma(Ts);
    false -> ""
end ++ xar_pjtr_m_prelude(
    Used,
    ("al_f64_fma")(("function al_f64_fma(a" ++ Num ++ ", b" ++ Num ++ ", c" ++ Num ++ ")" ++ Num ++ " {\n" ++ "  return al_soft_fma(a, b, c, 53, -1074);\n}\n")),
    ("al_f64_floor")(("function al_f64_floor(x" ++ Num ++ ")" ++ Num ++ " { return Math.floor(x); }\n")),
    ("al_f64_ceil")(("function al_f64_ceil(x" ++ Num ++ ")" ++ Num ++ " { return Math.ceil(x); }\n")),
    ("al_f64_trunc")(("function al_f64_trunc(x" ++ Num ++ ")" ++ Num ++ " { return Math.trunc(x); }\n")),
    ("al_f32_fma")(("function al_f32_fma(a" ++ Num ++ ", b" ++ Num ++ ", c" ++ Num ++ ")" ++ Num ++ " {\n" ++ "  return Math.fround(al_soft_fma(Math.fround(a), Math.fround(b), Math.fround(c), 24, -149));\n}\n")),
    ("al_f16_widen")(("function al_f16_widen(h" ++ Big ++ ")" ++ Num ++ " {\n" ++ "  const sign = (h & 0x8000n) << 48n, exp = (h >> 10n) & 31n;\n" ++ "  let frac = h & 1023n;\n" ++ "  if (exp === 0n) return (sign !== 0n ? -1 : 1) * (Number(frac) / 16777216);\n" ++ "  if (exp === 31n && frac !== 0n) frac |= 512n; // Quiet, preserving sign and payload where exposed by the engine.\n" ++ "  const view = new DataView(new ArrayBuffer(8));\n" ++ "  view.setBigUint64(0, sign | ((exp === 31n ? 2047n : exp + 1008n) << 52n) | (frac << 42n));\n" ++ "  return view.getFloat64(0);\n}\n")),
    ("al_f16_narrow")(("function al_f16_narrow(x" ++ Num ++ ")" ++ Big ++ " {\n" ++ "  const view = new DataView(new ArrayBuffer(4));\n" ++ "  view.setFloat32(0, x);\n" ++ "  const bits = view.getUint32(0);\n" ++ "  const sign = (bits >>> 16) & 0x8000, exp = (bits >>> 23) & 255, frac = bits & 0x7fffff;\n" ++ "  if (exp === 255 && frac !== 0) return 0x7e00n;\n" ++ "  if (exp >= 143) return BigInt(sign | 0x7c00);\n" ++ "  if (exp < 102) return BigInt(sign);\n" ++ "  const shift = exp >= 113 ? 13 : 126 - exp;\n" ++ "  const mant = exp >= 113 ? frac : frac | 0x800000;\n" ++ "  const base = exp >= 113 ? (exp - 112) << 10 : 0;\n" ++ "  // Add half minus one, plus the retained bit for ties-to-even.\n" ++ "  const rounded = (mant + ((1 << (shift - 1)) - 1) + ((mant >>> shift) & 1)) >>> shift;\n" ++ "  return BigInt(sign | (base + rounded));\n}\n"))
)).

%% Select the float prelude without adding helpers to files that do not call these builtins.
% -spec xar_pjtr_fpx_prelude(map(), string()) -> string().
xar_pjtr_fpx_prelude(Used, Lang) ->
    case (Lang =:= "py") of
        true -> xar_py_fpx_prelude(Used);
        false -> case (Lang =:= "rust") of
            true -> xar_rust_fpx_prelude(Used);
            false -> xar_js_fpx_prelude(Used, (Lang =:= "ts"))
        end
    end.

%% Format paired `(name, optional-type)` lists as `<pfx><name>: <ty|dflt><sfx>` joined by `jsep`.
% local
% -spec xar_pjtr_m_fmt_fields(any(), any(), string(), string(), string(), string(), xar_strlist()) -> string().
xar_pjtr_m_fmt_fields(Fs, Ts, Dflt, Pfx, Sfx, Jsep, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true ->
            case (al_len(Jsep) =:= 0) of
                true -> bytes_concat(lists:reverse(Acc));
                false -> string_join(lists:reverse(Acc), Jsep)
            end;
        false ->
            Ty = case al_null(al_car(Ts)) of
                true -> Dflt;
                false -> al_car(Ts)
            end,
            xar_pjtr_m_fmt_fields(
                al_cdr(Fs),
                al_cdr(Ts),
                Dflt,
                Pfx,
                Sfx,
                Jsep,
                al_cons((Pfx ++ al_car(Fs) ++ ": " ++ Ty ++ Sfx), Acc)
            )
    end.

%% Emit rendered trait method signatures for Python, JS, TS, or Rust.
% local
% -spec xar_pjtr_m_trait_methods(any(), string(), any(), any(), string(), any(), xar_strlist()) -> string().
xar_pjtr_m_trait_methods(Ms, Tyvar, Env, StblTp, Lang, Kw, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            D = al_car(Ms),
            {values, Nm, Ps, Rt} = xar_trait_method_sig(D, Env, StblTp, Lang, Kw),
            Line = case (al_truthy(xar_str_eq2(Lang, "py", "rust")) andalso al_truthy(xar_trait_dflt_of(D, StblTp))) of
                true -> xar_trait_default_method_code(D, xar_trait_dflt_of(D, StblTp), Nm, Ps, Rt, Env, StblTp, Lang, Kw);
                false -> case (Lang =:= "py") of
                    true -> ("    def " ++ Nm ++ "(self" ++ case (al_len(Ps) =:= 0) of
    true -> "";
    false -> (", " ++ Ps)
end ++ ")" ++ case (Rt =:= nil orelse Rt =:= []) of
    true -> "";
    false -> (" -> " ++ Rt)
end ++ ": ...\n");
                    false -> case (Lang =:= "js") of
                        true -> (" * @property {(" ++ xar_sanitize_comment(Ps, true) ++ ") => " ++ xar_sanitize_comment(
    case (Rt =:= nil orelse Rt =:= []) of
        true -> "any";
        false -> Rt
    end,
    true
) ++ "} " ++ Nm ++ "\n");
                        false -> case (Lang =:= "ts") of
                            true -> ("  " ++ Nm ++ "(" ++ Ps ++ "): " ++ case (Rt =:= nil orelse Rt =:= []) of
    true -> "unknown";
    false -> Rt
end ++ ";\n");
                            false -> Sized = case al_truthy(xar_trait_method_needs_sized_p(D, Tyvar)) of
                                true -> " where Self: Sized";
                                false -> ""
                            end,
                            ("    fn " ++ Nm ++ "(" ++ Ps ++ ") -> " ++ case (Rt =:= nil orelse Rt =:= []) of
    true -> "Val";
    false -> Rt
end ++ Sized ++ ";\n")
                        end
                    end
                end
            end,
            xar_pjtr_m_trait_methods(al_cdr(Ms), Tyvar, Env, StblTp, Lang, Kw, al_cons(Line, Acc))
    end.

%% Emit a rendered expression as a void statement, a `result = ...` contract binding, or a function
%% return expression.
xar_emit_ret_str(S, Mode, Lvl, Lang) ->
    Pad = xar_lang_indent(Lang, Lvl),
    S2 = xar_indent_cont(S, Pad),
    case (Mode =:= "void") of
        true -> case (Lang =:= "py") of
            true -> (Pad ++ S2 ++ "\n");
            false -> (Pad ++ S2 ++ ";\n")
        end;
        false -> case (Mode =:= "result") of
            true -> case (Lang =:= "py") of
                true -> (Pad ++ "result = " ++ S2 ++ "\n");
                false -> (Pad ++ "let result = " ++ S2 ++ ";\n")
            end;
            false -> case (Lang =:= "py") of
                true -> (Pad ++ "return " ++ S2 ++ "\n");
                false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                    true -> (Pad ++ "return " ++ S2 ++ ";\n");
                    false -> (Pad ++ S2 ++ "\n")
                end
            end
        end
    end.

%% Emit an empty-body fallback (`return nil` in value modes, `pass` in Python void mode, or empty
%% string in brace languages).
xar_emit_pass(Mode, Lvl, Lang) ->
    Pad = xar_lang_indent(Lang, Lvl),
    case (not (Mode =:= "void")) of
        true -> xar_emit_ret_str(xar_lit_nil(Lang), Mode, Lvl, Lang);
        false -> case (Lang =:= "py") of
            true -> (Pad ++ "pass\n");
            false -> ""
        end
    end.

%% Unwrap an Alien function type `(fn (P...) R [eff])` (ignoring `!` or `(struct ...)` wrappers) into
%% `(values t param-types ret-type)`, or `(values nil nil nil)` for non-function types.
xar_unwrap_fn_type(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
        true ->
            {values, _Isb, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
            Args = al_cdr(Ty),
            case ((Hn =:= "struct") andalso (is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                true -> xar_unwrap_fn_type(al_car(Args));
                false -> case (al_truthy(xar_str_eq2(Hn, "fn", "function")) andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_truthy(xar_proper_list_p(al_car(Args))) andalso
                    al_pairp(al_cdr(Args)) andalso
                    (al_null(al_cdr(al_cdr(Args))) orelse
                        (al_null(al_cdr(al_cdr(al_cdr(Args)))) andalso
                            al_truthy(xar_eff_spec_valid_p(al_car(al_cdr(al_cdr(Args)))))))) of
                    true -> {values, true, al_car(Args), al_car(al_cdr(Args))};
                    false -> {values, nil, nil, nil}
                end
            end;
        false -> {values, nil, nil, nil}
    end.

%% Format Rust closure parameters with explicit `: Type` annotations (`p0: T0, p1: T1`).
xar_fmt_rust_closure_params(Ps, Ptys, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            xar_fmt_rust_closure_params(
                al_cdr(Ps),
                al_cdr(Ptys),
                al_cons((al_car(Ps) ++ ": " ++ al_car(Ptys)), Acc)
            )
    end.

%% Render a Rust `(lambda ...)` bound to a local `(fn (P...) R)` type with explicit closure parameter
%% and concrete return types so omitting `: impl Fn(...)` on `let` still guides `rustc` inference.
xar_render_rust_typed_lambda(Params, Rest, FnPtys, FnRty, Env, Stbl) ->
    {values, _HasRet, _RawRet, Body} = xar_split_defun_body(Rest),
    {values, Ps, HasRest, Env2} = xar_bind_params(Params, Env, Stbl, "rust"),
    Kw = xar_env_kw(Env),
    StblDyn = xar_stbl_rust_dyn(Stbl, "rust"),
    Rptys = xar_render_type_list_in(FnPtys, "rust", Kw, Env, StblDyn, nil),
    case ((not al_truthy(HasRest)) andalso (xar_proper_list_len(Ps) =:= xar_proper_list_len(Rptys))) of
        true ->
            {values, RIsFn, _Rp, _Rr} = xar_unwrap_fn_type(FnRty),
            Pstr = xar_fmt_rust_closure_params(Ps, Rptys, nil),
            Rstr = case al_truthy(RIsFn) of
                true -> "";
                false -> (" -> " ++ xar_render_type_in(FnRty, "rust", Kw, Env, StblDyn))
            end,
            B1 = case (Body =:= nil orelse Body =:= []) of
                true -> [nil];
                false -> Body
            end,
            StblB = xar_stbl_lambda_tys(Stbl, Params, "rust"),
            Bstr = xar_render_stmts(B1, "ret", 1, Env2, StblB, "rust", nil),
            ("(|" ++ Pstr ++ "|" ++ Rstr ++ " {\n" ++ Bstr ++ "})");
        false -> xar_render_lambda_expr(Params, Rest, Env, Stbl, "rust")
    end.

%% True when rendered type-parameter name `tv` appears in any trait's bounded-parameter list in `bm`.
% -spec xar_bounds_has_tv_loop(list(string()), any(), string()) -> boolean().
xar_bounds_has_tv_loop(Ks, Bm, Tv) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(xar_str_in_list_p(Tv, maps:get(al_car(Ks), Bm, nil))) of
            true -> true;
            false -> xar_bounds_has_tv_loop(al_cdr(Ks), Bm, Tv)
        end
    end.

%% True when `rhs` is a bare symbol bound to an enclosing Rust type parameter carrying a trait
%% bound (and therefore `+ Clone`), so aliasing it in `let` clones instead of moving.
% -spec xar_rust_rhs_bounded_var_p(any(), any()) -> boolean().
xar_rust_rhs_bounded_var_p(Rhs, Stbl) ->
    case ((not (Stbl =:= nil orelse Stbl =:= [])) andalso
        maps:is_key("__cur_bounds", Stbl) andalso
        is_atom(Rhs) andalso
        (not (Rhs =:= nil orelse Rhs =:= [])) andalso
        (not (Rhs =:= true))) of
        true ->
            Aty = xar_infer_arg_ty(Rhs, Stbl),
            Tpset = xar_eff_tpset(nil, Stbl),
            Bm = maps:get("__cur_bounds", Stbl, nil),
            case is_atom(Aty) of
                true ->
                    case (not (Tpset =:= nil orelse Tpset =:= [])) of
                        true ->
                            case (not (Bm =:= nil orelse Bm =:= [])) of
                                true ->
                                    begin
                                        {values, _Isb, Nm} = xar_strip_bang(string:lowercase(al_str(Aty))),
                                        Tv = maps:get(Nm, Tpset, nil),
                                        case (not (Tv =:= nil orelse Tv =:= [])) of
                                            true ->
                                                xar_bounds_has_tv_loop(maps:keys(Bm), Bm, Tv);
                                            false -> nil
                                        end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Render a `let`/`let*`/`par-let` RHS expression, propagating Rust `(fn ...)` binding types onto
%% direct `(lambda ...)` initializers when the local `: impl Fn(...)` annotation is elided, and
%% cloning bare bounded-type-parameter aliases in Rust so the source variable stays usable.
xar_render_let_rhs(Rhs, HasTy, Ty, Env, Stbl, Lang) ->
    case (al_truthy(HasTy) andalso
        (Lang =:= "rust") andalso
        (is_list(Rhs) andalso Rhs =/= []) andalso
        is_atom(al_car(Rhs)) andalso
        (al_str(al_car(Rhs)) =:= "lambda") andalso
        al_pairp(al_cdr(Rhs))) of
        true -> {values, IsFn, Ptys, Rty} = xar_unwrap_fn_type(Ty),
        case al_truthy(IsFn) of
            true -> xar_render_rust_typed_lambda(al_car(al_cdr(Rhs)), al_cdr(al_cdr(Rhs)), Ptys, Rty, Env, Stbl);
            false -> xar_render_expr(Rhs, Env, Stbl, Lang)
        end;
        false -> case ((Lang =:= "rust") andalso al_truthy(xar_rust_rhs_bounded_var_p(Rhs, Stbl))) of
            true -> (xar_render_expr(Rhs, Env, Stbl, Lang) ++ ".clone()");
            false -> xar_render_expr(Rhs, Env, Stbl, Lang)
        end
    end.

%% Render a local `let`/`let*`/`par-let` type annotation, omitting top-level Rust `impl Fn(...)`
%% types that `rustc` rejects with E0562 while preserving concrete and container types.
xar_render_let_type(Ty, Lang, Kw, Env, Stbl) ->
    Ts = xar_render_type_in(Ty, Lang, Kw, Env, Stbl),
    case ((Lang =:= "rust") andalso (al_len(Ts) >= 5) andalso (al_sub(Ts, 0, 5) =:= "impl ")) of
        true -> nil;
        false -> Ts
    end.

%% Flatten `let` bindings into statements (parallel evaluation on outer-env!)
xar_let_prep_loop(Bnds, OuterEnv, Env, Stbl, Lang, Dedup, AccBnds) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, lists:reverse(AccBnds), Env};
        false ->
            B = al_car(Bnds),
            Lhs = case (is_list(B) andalso B =/= []) of
                true -> al_car(B);
                false -> B
            end,
            Rhs = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_car(al_cdr(B));
                false -> nil
            end,
            {values, Sym, HasTy, Ty} = xar_split_let_lhs(Lhs),
            Rstr = xar_render_let_rhs(Rhs, HasTy, Ty, OuterEnv, Stbl, Lang),
            {values, Nm, Env2} = xar_env_alloc_wild(Sym, Env, Lang, Dedup),
            TyS = case al_truthy(HasTy) of
                true -> xar_render_let_type(Ty, Lang, xar_env_kw(Env), OuterEnv, Stbl);
                false -> nil
            end,
            IsU = case al_truthy(HasTy) of true -> xar_ty_is_unique_p(Ty); false -> nil end,
            xar_let_prep_loop(
                al_cdr(Bnds),
                OuterEnv,
                Env2,
                Stbl,
                Lang,
                Dedup,
                al_cons(al_vec([Nm, Rstr, TyS, IsU]), AccBnds)
            )
    end.

%% Format a single local binding line with optional gradual type annotation and `!unique` trailing
%% comment.
xar_emit_let_line(Nm, Rstr, TyS, IsU, Pad, Lang) ->
    R2 = xar_indent_cont(Rstr, Pad),
    Tann = case (TyS =:= nil orelse TyS =:= []) of
        true -> "";
        false -> (": " ++ TyS)
    end,
    Ucmt = case al_truthy(IsU) of
        true ->
            case (Lang =:= "py") of
                true -> "  # !unique";
                false -> " // !unique"
            end;
        false -> ""
    end,
    case (Lang =:= "py") of
        true -> (Pad ++ Nm ++ Tann ++ " = " ++ R2 ++ Ucmt ++ "\n");
        false -> case (Lang =:= "js") of
            true -> (Pad ++ "const " ++ Nm ++ " = " ++ R2 ++ ";" ++ Ucmt ++ "\n");
            false -> case (Lang =:= "ts") of
                true -> (Pad ++ "const " ++ Nm ++ Tann ++ " = " ++ R2 ++ ";" ++ Ucmt ++ "\n");
                false -> (Pad ++ "let " ++ Nm ++ Tann ++ " = " ++ R2 ++ ";" ++ Ucmt ++ "\n")
            end
        end
    end.

%% Render a prepared list of parallel `let` bindings into indented target-language declaration
%% statements.
xar_emit_let_bnds(Pbnds, Lvl, Lang, Acc) ->
    case (Pbnds =:= nil orelse Pbnds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            B = al_car(Pbnds),
            Nm = al_at(B, 0),
            Rstr = al_at(B, 1),
            TyS = al_at(B, 2),
            IsU = al_vec_get_or(B, 3, nil),
            Pad = xar_lang_indent(Lang, Lvl),
            Line = xar_emit_let_line(Nm, Rstr, TyS, IsU, Pad, Lang),
            xar_emit_let_bnds(al_cdr(Pbnds), Lvl, Lang, al_cons(Line, Acc))
    end.

%% Flatten `let*` bindings sequentially (tail-recursive!)
xar_letstar_emit_loop(Bnds, Lvl, Env, Stbl, Lang, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, Env, bytes_concat(lists:reverse(Acc))};
        false ->
            B = al_car(Bnds),
            Lhs = case (is_list(B) andalso B =/= []) of
                true -> al_car(B);
                false -> B
            end,
            Rhs = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_car(al_cdr(B));
                false -> nil
            end,
            {values, Sym, HasTy, Ty} = xar_split_let_lhs(Lhs),
            Rstr = xar_render_let_rhs(Rhs, HasTy, Ty, Env, Stbl, Lang),
            TyS = case al_truthy(HasTy) of
                true -> xar_render_let_type(Ty, Lang, xar_env_kw(Env), Env, Stbl);
                false -> nil
            end,
            IsU = case al_truthy(HasTy) of true -> xar_ty_is_unique_p(Ty); false -> nil end,
            {values, Nm, Env2} = xar_env_alloc_wild(Sym, Env, Lang, true),
            Pad = xar_lang_indent(Lang, Lvl),
            Line = xar_emit_let_line(Nm, Rstr, TyS, IsU, Pad, Lang),
            Stbl2 = xar_t15_pjtr_let_tys(Stbl, [B], nil, Env, Lang),
            xar_letstar_emit_loop(al_cdr(Bnds), Lvl, Env2, Stbl2, Lang, al_cons(Line, Acc))
    end.

%% Replace nil entries in a list of optional type strings with a target fallback (e.g. `unknown` in TS, `_` in Rust).
xar_fill_default_tys(Tys, Dflt, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xar_fill_default_tys(
                al_cdr(Tys),
                Dflt,
                al_cons(case al_null(al_car(Tys)) of
                    true -> Dflt;
                    false -> al_car(Tys)
                end, Acc)
            )
    end.

%% Allocate fresh lexical binder names and optional rendered types for each target variable of an `mv-let`/`bind` destructuring.
xar_mvlet_bind_loop(Vars, Env, Stbl, Lang, AccN, AccT) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> {values, lists:reverse(AccN), lists:reverse(AccT), Env};
        false ->
            {values, Sym, HasTy, Ty} = xar_split_let_lhs(al_car(Vars)),
            {values, Nm, Env2} = xar_env_alloc_wild(Sym, Env, Lang, true),
            TyS = case al_truthy(HasTy) of
                true -> xar_render_let_type(Ty, Lang, xar_env_kw(Env), Env, Stbl);
                false -> nil
            end,
            xar_mvlet_bind_loop(al_cdr(Vars), Env2, Stbl, Lang, al_cons(Nm, AccN), al_cons(TyS, AccT))
    end.

%% Render a multiple-value `mv-let`/`bind` statement as Python tuple unpacking, JS/TS array
%% destructuring, or Rust tuple destructuring, preserving optional gradual types where supported.
xar_emit_mvlet(Vars, Prod, Lvl, Env, Stbl, Lang) ->
    Pstr = xar_render_expr(Prod, Env, Stbl, Lang),
    Pad = xar_lang_indent(Lang, Lvl),
    case ((Vars =:= nil orelse Vars =:= []) orelse (not al_truthy(xar_proper_list_p(Vars)))) of
        true -> {values, Env, xar_emit_ret_str(Pstr, "void", Lvl, Lang)};
        false ->
            {values, Nms, Tys, Env2} = xar_mvlet_bind_loop(Vars, Env, Stbl, Lang, nil, nil),
            HasTy = xar_any_bounds_p(Tys),
            Line = case (Lang =:= "py") of
                true -> case al_null(al_cdr(Nms)) of
                    true ->
                        case (not al_null(al_car(Tys))) of
                            true -> (Pad ++ al_car(Nms) ++ ": " ++ al_car(Tys) ++ " = " ++ Pstr ++ "\n");
                            false -> (Pad ++ al_car(Nms) ++ " = " ++ Pstr ++ "\n")
                        end;
                    false -> (Pad ++ string_join(Nms, ", ") ++ " = " ++ Pstr ++ "\n")
                end;
                false -> case (Lang =:= "js") of
                    true -> case al_null(al_cdr(Nms)) of
                        true -> (Pad ++ "const " ++ al_car(Nms) ++ " = " ++ Pstr ++ ";\n");
                        false -> (Pad ++ "const [" ++ string_join(Nms, ", ") ++ "] = " ++ Pstr ++ ";\n")
                    end;
                    false -> case (Lang =:= "ts") of
                        true -> case al_null(al_cdr(Nms)) of
                            true -> case (not al_null(al_car(Tys))) of
                                true -> (Pad ++ "const " ++ al_car(Nms) ++ ": " ++ al_car(Tys) ++ " = " ++ Pstr ++ ";\n");
                                false -> (Pad ++ "const " ++ al_car(Nms) ++ " = " ++ Pstr ++ ";\n")
                            end;
                            false -> case al_truthy(HasTy) of
                                true -> (Pad ++ "const [" ++ string_join(Nms, ", ") ++ "]: [" ++ string_join(xar_fill_default_tys(Tys, "unknown", nil), ", ") ++ "] = " ++ Pstr ++ ";\n");
                                false -> (Pad ++ "const [" ++ string_join(Nms, ", ") ++ "] = " ++ Pstr ++ ";\n")
                            end
                        end;
                        false -> case al_truthy(HasTy) of
                            true ->
                                case al_null(al_cdr(Nms)) of
                                    true -> (Pad ++ "let " ++ al_car(Nms) ++ ": " ++ al_car(Tys) ++ " = " ++ Pstr ++ ";\n");
                                    false -> (Pad ++ "let (" ++ string_join(Nms, ", ") ++ "): (" ++ string_join(xar_fill_default_tys(Tys, "_", nil), ", ") ++ ") = " ++ Pstr ++ ";\n")
                                end;
                            false -> (Pad ++ "let (" ++ string_join(Nms, ", ") ++ ") = " ++ Pstr ++ ";\n")
                        end
                    end
                end
            end,
            {values, Env2, Line}
    end.

%% Return `(tst thn els)` when EXPR is a statement-position `(if ...)` with >= 2 args, else nil.
xar_if_parts(Expr) ->
    case ((is_list(Expr) andalso Expr =/= []) andalso
        is_atom(al_car(Expr)) andalso
        (al_car(Expr) =:= 'if') andalso
        (xar_proper_list_len(al_cdr(Expr)) >= 2)) of
        true ->
            Ea = al_cdr(Expr),
            al_vec([
                al_car(Ea),
                al_car(al_cdr(Ea)),
                case al_pairp(al_cdr(al_cdr(Ea))) of
                    true -> al_car(al_cdr(al_cdr(Ea)));
                    false -> nil
                end
            ]);
        false -> nil
    end.

%% Push statement(s) onto the tail-recursive if/cond worklist, unpacking single nested `if`/`cond` forms.
% -spec xar_ifcond_push_body(any(), integer(), any()) -> any().
xar_ifcond_push_body(Body, Lvl, Rest) ->
    case ((is_list(Body) andalso Body =/= []) andalso al_null(al_cdr(Body))) of
        true -> al_cons(al_vec([stmt, al_car(Body), Lvl]), Rest);
        false -> al_cons(al_vec([stmts, Body, Lvl]), Rest)
    end.

%% Tail-recursively render arbitrarily deep nested `if`/`cond` statements in O(1) stack and O(N) time.
% local
% -spec xar_render_ifcond_loop(any(), any(), any(), any(), any(), any()) -> string().
xar_render_ifcond_loop(Work, Mode, Env, Stbl, Lang, Acc) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Fr = al_car(Work),
            Rem = al_cdr(Work),
            Tag = al_at(Fr, 0),
            case (Tag =:= raw) of
                true -> xar_render_ifcond_loop(Rem, Mode, Env, Stbl, Lang, al_cons(al_at(Fr, 1), Acc));
                false -> case (Tag =:= stmts) of
                    true -> xar_render_ifcond_loop(
                        Rem,
                        Mode,
                        Env,
                        Stbl,
                        Lang,
                        al_cons(xar_render_stmts(al_at(Fr, 1), Mode, al_at(Fr, 2), Env, Stbl, Lang, nil), Acc)
                    );
                    false -> case (Tag =:= stmt) of
                        true -> E = al_at(Fr, 1),
                        Lvl = al_at(Fr, 2),
                        Ip = xar_if_parts(E),
                        case (not (Ip =:= nil orelse Ip =:= [])) of
                            true -> xar_render_ifcond_loop(
                                al_cons(al_vec(['if-chain', al_at(Ip, 0), al_at(Ip, 1), al_at(Ip, 2), Lvl, true]), Rem),
                                Mode,
                                Env,
                                Stbl,
                                Lang,
                                Acc
                            );
                            false -> case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E)) andalso (al_car(E) =:= 'cond')) of
                                true -> xar_render_ifcond_loop(
                                    al_cons(al_vec(['cond-chain', al_cdr(E), Lvl, true]), Rem),
                                    Mode,
                                    Env,
                                    Stbl,
                                    Lang,
                                    Acc
                                );
                                false -> xar_render_ifcond_loop(
                                    Rem,
                                    Mode,
                                    Env,
                                    Stbl,
                                    Lang,
                                    al_cons(xar_render_stmts([E], Mode, Lvl, Env, Stbl, Lang, nil), Acc)
                                )
                            end
                        end;
                        false -> case (Tag =:= 'if-chain') of
                            true -> Tst = al_at(Fr, 1),
                            Thn = al_at(Fr, 2),
                            Els = al_at(Fr, 3),
                            Lvl_1 = al_at(Fr, 4),
                            IsFirst = al_at(Fr, 5),
                            Pad = xar_lang_indent(Lang, Lvl_1),
                            Cstr = xar_render_cond(Tst, Env, Stbl, Lang),
                            Hdr = xar_fmt_if_hdr(
                                Pad,
                                case al_truthy(IsFirst) of
                                    true -> "if";
                                    false -> case (Lang =:= "py") of
                                        true -> "elif";
                                        false -> "} else if"
                                    end
                                end,
                                Cstr,
                                Lang
                            ),
                            Eip = xar_if_parts(Els),
                            After = case (not (Eip =:= nil orelse Eip =:= [])) of
                                true -> al_cons(al_vec(['if-chain', al_at(Eip, 0), al_at(Eip, 1), al_at(Eip, 2), Lvl_1, nil]), Rem);
                                false -> case ((Els =:= nil orelse Els =:= []) andalso (Mode =:= "void")) of
                                    true -> case (Lang =:= "py") of
                                        true -> Rem;
                                        false -> al_cons(al_vec([raw, (Pad ++ "}\n")]), Rem)
                                    end;
                                    false -> Ehdr = case (Lang =:= "py") of
                                        true -> (Pad ++ "else:\n");
                                        false -> (Pad ++ "} else {\n")
                                    end,
                                    R1 = case (Lang =:= "py") of
                                        true -> Rem;
                                        false -> al_cons(al_vec([raw, (Pad ++ "}\n")]), Rem)
                                    end,
                                    [al_vec([raw, Ehdr]) | al_cons(al_vec([stmt, Els, al_wrap((Lvl_1 + 1))]), R1)]
                                end
                            end,
                            xar_render_ifcond_loop(
                                al_cons(al_vec([stmt, Thn, al_wrap((Lvl_1 + 1))]), After),
                                Mode,
                                Env,
                                Stbl,
                                Lang,
                                al_cons(Hdr, Acc)
                            );
                            false -> Clauses = al_at(Fr, 1),
                            Lvl_2 = al_at(Fr, 2),
                            IsFirst_1 = al_at(Fr, 3),
                            case (not (is_list(Clauses) andalso Clauses =/= [])) of
                                true ->
                                    Tail = case (not (Mode =:= "void")) of
                                        true -> Pad_1 = xar_lang_indent(Lang, Lvl_2),
                                        RetS = xar_emit_ret_str(xar_lit_nil(Lang), Mode, al_wrap((Lvl_2 + 1)), Lang),
                                        case (Lang =:= "py") of
                                            true -> case al_truthy(IsFirst_1) of
                                                true -> xar_emit_ret_str(xar_lit_nil(Lang), Mode, Lvl_2, Lang);
                                                false -> (Pad_1 ++ "else:\n" ++ RetS)
                                            end;
                                            false -> case al_truthy(IsFirst_1) of
                                                true -> xar_emit_ret_str(xar_lit_nil(Lang), Mode, Lvl_2, Lang);
                                                false -> (Pad_1 ++ "} else {\n" ++ RetS ++ Pad_1 ++ "}\n")
                                            end
                                        end;
                                        false -> case (al_truthy(IsFirst_1) orelse (Lang =:= "py")) of
                                            true -> "";
                                            false -> (xar_lang_indent(Lang, Lvl_2) ++ "}\n")
                                        end
                                    end,
                                    xar_render_ifcond_loop(
                                        Rem,
                                        Mode,
                                        Env,
                                        Stbl,
                                        Lang,
                                        case (al_len(Tail) =:= 0) of
                                            true -> Acc;
                                            false -> al_cons(Tail, Acc)
                                        end
                                    );
                                false ->
                                    Cl = al_car(Clauses),
                                    Crem = al_cdr(Clauses),
                                    case (not (is_list(Cl) andalso Cl =/= [])) of
                                        true ->
                                            xar_render_ifcond_loop(
                                                al_cons(al_vec(['cond-chain', Crem, Lvl_2, IsFirst_1]), Rem),
                                                Mode,
                                                Env,
                                                Stbl,
                                                Lang,
                                                Acc
                                            );
                                        false ->
                                            Tst_1 = al_car(Cl),
                                            Body = case al_null(al_cdr(Cl)) of
                                                true -> [Tst_1];
                                                false -> al_cdr(Cl)
                                            end,
                                            IsElse = (((Tst_1 =:= true) andalso al_null(maps:get("t", xar_env_rmap(Env), nil))) orelse
                                                ((is_list(Tst_1) andalso Tst_1 =/= []) andalso
                                                    (al_car(Tst_1) =:= quote) andalso
                                                    (al_car(al_cdr(Tst_1)) =:= true))),
                                            Pad_2 = xar_lang_indent(Lang, Lvl_2),
                                            case al_truthy(IsElse) of
                                                true ->
                                                    case al_truthy(IsFirst_1) of
                                                        true -> xar_render_ifcond_loop(xar_ifcond_push_body(Body, Lvl_2, Rem), Mode, Env, Stbl, Lang, Acc);
                                                        false ->
                                                            Hdr_1 = case (Lang =:= "py") of
                                                                true -> (Pad_2 ++ "else:\n");
                                                                false -> (Pad_2 ++ "} else {\n")
                                                            end,
                                                            R1_1 = case (Lang =:= "py") of
                                                                true -> Rem;
                                                                false -> al_cons(al_vec([raw, (Pad_2 ++ "}\n")]), Rem)
                                                            end,
                                                            xar_render_ifcond_loop(
                                                                xar_ifcond_push_body(Body, al_wrap((Lvl_2 + 1)), R1_1),
                                                                Mode,
                                                                Env,
                                                                Stbl,
                                                                Lang,
                                                                al_cons(Hdr_1, Acc)
                                                            )
                                                    end;
                                                false ->
                                                    Cstr_1 = xar_render_cond(Tst_1, Env, Stbl, Lang),
                                                    Hdr_2 = xar_fmt_if_hdr(
                                                        Pad_2,
                                                        case al_truthy(IsFirst_1) of
                                                            true -> "if";
                                                            false -> case (Lang =:= "py") of
                                                                true -> "elif";
                                                                false -> "} else if"
                                                            end
                                                        end,
                                                        Cstr_1,
                                                        Lang
                                                    ),
                                                    xar_render_ifcond_loop(
                                                        xar_ifcond_push_body(
                                                            Body,
                                                            al_wrap((Lvl_2 + 1)),
                                                            al_cons(al_vec(['cond-chain', Crem, Lvl_2, nil]), Rem)
                                                        ),
                                                        Mode,
                                                        Env,
                                                        Stbl,
                                                        Lang,
                                                        al_cons(Hdr_2, Acc)
                                                    )
                                            end
                                    end
                            end
                        end
                    end
                end
            end
    end.

%% If / Cond statement renderer (with elif / else if flattening!)
%% Render nested `(if c a (if c2 b d))` statements as flat `if`/`elif`/`else` (or `if`/`else
%% if`/`else`) chains in O(1) stack and O(N) time.
xar_render_if_chain(Tst, Thn, Els, Mode, Lvl, Env, Stbl, Lang, IsFirst, Acc) ->
    xar_render_ifcond_loop(
        [al_vec(['if-chain', Tst, Thn, Els, Lvl, IsFirst])],
        Mode,
        Env,
        Stbl,
        Lang,
        Acc
    ).

%% Lower a statement-position `(cond ...)` into a flat `if`/`elif`/`else` chain, treating `(t ...)` as
%% the final `else` branch in O(1) stack and O(N) time.
xar_render_cond_chain(Clauses, Mode, Lvl, Env, Stbl, Lang, IsFirst, Acc) ->
    xar_render_ifcond_loop([al_vec(['cond-chain', Clauses, Lvl, IsFirst])], Mode, Env, Stbl, Lang, Acc).

%% `case` statement helpers
%% Check whether a `case` key is a literal (`nil`, `t`, integer, finite f64, or string) directly
%% expressible in Python/Rust native `match`.
xar_py_lit_key_p(K) ->
    case (K =:= nil orelse K =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (K =:= true) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case is_number(K) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xar_finite_f64_p(K) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    is_list(K)
                            end
                    end
            end
    end.

%% Check whether every key in a multi-key `case` clause is a native-matchable literal.
xar_py_lit_keys_p(Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case ((is_list(Ks) andalso Ks =/= []) andalso al_truthy(xar_py_lit_key_p(al_car(Ks)))) of
            true -> xar_py_lit_keys_p(al_cdr(Ks));
            false -> nil
        end
    end.

%% Verify that a `case` form can emit native Python/Rust `match` (all literal keys, non-empty key
%% lists, default only in last position).
xar_py_case_match_ok_p(Clauses) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> true;
        false -> case (not (is_list(Clauses) andalso Clauses =/= [])) of
            true -> nil;
            false -> Cl = al_car(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> nil;
                false ->
                    Kpat = al_car(Cl),
                    case al_truthy(xar_case_default_p(Kpat)) of
                        true -> al_null(al_cdr(Clauses));
                        false -> case (Kpat =:= nil orelse Kpat =:= []) of
                            true -> nil;
                            false -> case (is_list(Kpat) andalso Kpat =/= []) of
                                true -> case (not (Kpat =:= nil orelse Kpat =:= [])) of
                                    true ->
                                        case al_truthy(xar_py_lit_keys_p(Kpat)) of
                                            true ->
                                                xar_py_case_match_ok_p(al_cdr(Clauses));
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                                false -> case al_truthy(xar_py_lit_key_p(Kpat)) of
                                    true ->
                                        xar_py_case_match_ok_p(al_cdr(Clauses));
                                    false -> nil
                                end
                            end
                        end
                    end
            end
        end
    end.

%% Render a single literal `case` key into a Python `match` pattern token.
xar_py_lit_pat_str(K) ->
    case (K =:= nil orelse K =:= []) of
        true -> "None";
        false -> case (K =:= true) of
            true -> "True";
            false -> case (is_number(K) orelse is_float(K)) of
                true -> xar_num_lit(K, "py");
                false -> case is_list(K) of
                    true -> xar_escape_str(K);
                    false -> "_"
                end
            end
        end
    end.

%% Join multiple literal `case` keys into a Python `k1 | k2` OR-pattern.
xar_py_lit_pat_list(Ks, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> string_join(lists:reverse(Acc), " | ");
        false -> xar_py_lit_pat_list(al_cdr(Ks), al_cons(xar_py_lit_pat_str(al_car(Ks)), Acc))
    end.

%% Emit Python 3.10+ `case` clauses for a literal-key `(case ...)`, adding a `case _: return None`
%% default in value modes.
xar_render_py_case_match(Clauses, Mode, Lvl, Env, Stbl, HasElse, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true ->
            Acc2 = case ((not al_truthy(HasElse)) andalso (not (Mode =:= "void"))) of
                true -> al_cons((xar_indent(Lvl) ++ "case _:\n" ++ xar_emit_ret_str("None", Mode, al_wrap((Lvl + 1)), "py")), Acc);
                false -> Acc
            end,
            bytes_concat(lists:reverse(Acc2));
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_render_py_case_match(Rem, Mode, Lvl, Env, Stbl, HasElse, Acc);
                false ->
                    Kpat = al_car(Cl),
                    Body = case al_null(al_cdr(Cl)) of
                        true -> [nil];
                        false -> al_cdr(Cl)
                    end,
                    IsElse = xar_case_default_p(Kpat),
                    Pstr = case al_truthy(IsElse) of
                        true -> "_";
                        false -> xar_py_lit_pat_list(xar_case_keys(Kpat), nil)
                    end,
                    Hdr = (xar_indent(Lvl) ++ "case " ++ Pstr ++ ":\n"),
                    Bstr = xar_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env, Stbl, "py", nil),
                    xar_render_py_case_match(
                        Rem,
                        Mode,
                        Lvl,
                        Env,
                        Stbl,
                        case HasElse of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsElse end,
                        [Bstr | al_cons(Hdr, Acc)]
                    )
            end
    end.

%% Lower `(case ...)` into an `if`/`elif`/`else` chain when keys include symbols, empty key lists, or
%% a non-final default clause.
xar_render_case_if(Kvar, Clauses, Mode, Lvl, Env, Stbl, Lang, First, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true ->
            case (not (Mode =:= "void")) of
                true -> Pad = xar_lang_indent(Lang, Lvl),
                case (Lang =:= "py") of
                    true ->
                        Tail = case al_truthy(First) of
                            true -> xar_emit_ret_str("None", Mode, Lvl, Lang);
                            false -> (Pad ++ "else:\n" ++ xar_emit_ret_str("None", Mode, al_wrap((Lvl + 1)), Lang))
                        end,
                        bytes_concat(lists:reverse(al_cons(Tail, Acc)));
                    false ->
                        Tail_1 = case al_truthy(First) of
                            true -> xar_emit_ret_str(xar_t12_case_fallback(Lang), Mode, Lvl, Lang);
                            false -> (Pad ++ "} else {\n" ++ xar_emit_ret_str(xar_t12_case_fallback(Lang), Mode, al_wrap((Lvl + 1)), Lang) ++ Pad ++ "}\n")
                        end,
                        bytes_concat(lists:reverse(al_cons(Tail_1, Acc)))
                end;
                false -> case (al_truthy(First) orelse (Lang =:= "py")) of
                    true -> bytes_concat(lists:reverse(Acc));
                    false -> bytes_concat(lists:reverse(al_cons((xar_lang_indent(Lang, Lvl) ++ "}\n"), Acc)))
                end
            end;
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_render_case_if(Kvar, Rem, Mode, Lvl, Env, Stbl, Lang, First, Acc);
                false ->
                    Kpat = al_car(Cl),
                    Body = case al_null(al_cdr(Cl)) of
                        true -> [nil];
                        false -> al_cdr(Cl)
                    end,
                    IsElse = xar_case_default_p(Kpat),
                    Pad_1 = xar_lang_indent(Lang, Lvl),
                    case al_truthy(IsElse) of
                        true ->
                            case al_truthy(First) of
                                true ->
                                    B0 = xar_render_stmts(Body, Mode, Lvl, Env, Stbl, Lang, nil),
                                    bytes_concat(lists:reverse(al_cons(B0, Acc)));
                                false ->
                                    Hdr = case (Lang =:= "py") of
                                        true -> (Pad_1 ++ "else:\n");
                                        false -> (Pad_1 ++ "} else {\n")
                                    end,
                                    Bstr = xar_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env, Stbl, Lang, nil),
                                    Acc2 = [Bstr | al_cons(Hdr, Acc)],
                                    case (Lang =:= "py") of
                                        true -> bytes_concat(lists:reverse(Acc2));
                                        false -> bytes_concat(lists:reverse(al_cons((Pad_1 ++ "}\n"), Acc2)))
                                    end
                            end;
                        false ->
                            Keys = xar_case_keys(Kpat),
                            EqOp = case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                                true -> " === ";
                                false -> " == "
                            end,
                            OrOp = case (Lang =:= "py") of
                                true -> " or ";
                                false -> " || "
                            end,
                            CondS = case (Keys =:= nil orelse Keys =:= []) of
                                true -> xar_lit_false(Lang);
                                false -> xar_case_if_cond(Kvar, Keys, EqOp, OrOp, Lang, nil)
                            end,
                            Hdr_1 = case (Lang =:= "py") of
                                true -> (Pad_1 ++ case al_truthy(First) of
    true -> "if ";
    false -> "elif "
end ++ CondS ++ ":\n");
                                false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                                    true -> (Pad_1 ++ case al_truthy(First) of
    true -> "if (";
    false -> "} else if ("
end ++ CondS ++ ") {\n");
                                    false -> (Pad_1 ++ case al_truthy(First) of
    true -> "if ";
    false -> "} else if "
end ++ CondS ++ " {\n")
                                end
                            end,
                            Bstr_1 = xar_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env, Stbl, Lang, nil),
                            xar_render_case_if(Kvar, Rem, Mode, Lvl, Env, Stbl, Lang, nil, [Bstr_1 | al_cons(Hdr_1, Acc)])
                    end
            end
    end.

%% Build a disjunction of equality checks (`k == key1 or k == key2`) for a `case`-as-`if` clause.
xar_case_if_cond(Kvar, Keys, EqOp, OrOp, Lang, Acc) ->
    case (not (is_list(Keys) andalso Keys =/= [])) of
        true -> string_join(lists:reverse(Acc), OrOp);
        false ->
            Chk = case (Lang =:= "py") of
                true -> ("al_equal(" ++ Kvar ++ ", " ++ xar_render_quote(al_car(Keys), Lang) ++ ")");
                false -> (Kvar ++ EqOp ++ xar_render_quote(al_car(Keys), Lang))
            end,
            xar_case_if_cond(Kvar, al_cdr(Keys), EqOp, OrOp, Lang, al_cons(Chk, Acc))
    end.

%% Emit stacked JS/TS `case <quoted-key>:` labels for a multi-key `case` branch.
xar_js_switch_labels(Keys, Pad, Lang, Acc) ->
    case (not (is_list(Keys) andalso Keys =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xar_js_switch_labels(
                al_cdr(Keys),
                Pad,
                Lang,
                al_cons((Pad ++ "case " ++ xar_render_quote(al_car(Keys), Lang) ++ ":\n"), Acc)
            )
    end.

%% Emit JS/TS `switch` cases, dropping unreachable clauses after `else`/`t` so JS `default:` semantics
%% match Alien's ordered dispatch.
xar_render_js_switch(Clauses, Mode, Lvl, Env, Stbl, Lang, HasDef, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true ->
            Acc2 = case ((not al_truthy(HasDef)) andalso (Mode =:= "ret")) of
                true -> al_cons((xar_lang_indent(Lang, Lvl) ++ "default: {\n" ++ xar_lang_indent(Lang, al_wrap((Lvl + 1))) ++ "return null;\n" ++ xar_lang_indent(Lang, Lvl) ++ "}\n"), Acc);
                false -> Acc
            end,
            bytes_concat(lists:reverse(Acc2));
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_render_js_switch(Rem, Mode, Lvl, Env, Stbl, Lang, HasDef, Acc);
                false ->
                    Kpat = al_car(Cl),
                    Body = case al_null(al_cdr(Cl)) of
                        true -> [nil];
                        false -> al_cdr(Cl)
                    end,
                    IsElse = xar_case_default_p(Kpat),
                    Pad = xar_lang_indent(Lang, Lvl),
                    Keys = case al_truthy(IsElse) of
                        true -> nil;
                        false -> xar_case_keys(Kpat)
                    end,
                    case ((not al_truthy(IsElse)) andalso (Keys =:= nil orelse Keys =:= [])) of
                        true -> xar_render_js_switch(Rem, Mode, Lvl, Env, Stbl, Lang, HasDef, Acc);
                        false -> case (al_truthy(IsElse) andalso al_truthy(HasDef)) of
                            true -> xar_render_js_switch(nil, Mode, Lvl, Env, Stbl, Lang, HasDef, Acc);
                            false -> Lbls = case al_truthy(IsElse) of
                                true -> (Pad ++ "default:\n");
                                false -> xar_js_switch_labels(Keys, Pad, Lang, nil)
                            end,
                            Open = (Pad ++ "{\n"),
                            Bstr = xar_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env, Stbl, Lang, nil),
                            Brk = case ((Mode =:= "void") andalso (not al_truthy(IsElse))) of
                                true -> (xar_lang_indent(Lang, al_wrap((Lvl + 1))) ++ "break;\n");
                                false -> ""
                            end,
                            Cls = (Pad ++ "}\n"),
                            xar_render_js_switch(
                                case al_truthy(IsElse) of
                                    true -> nil;
                                    false -> Rem
                                end,
                                Mode,
                                Lvl,
                                Env,
                                Stbl,
                                Lang,
                                case HasDef of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsElse end,
                                [Cls | [Brk | [Bstr | [Open | al_cons(Lbls, Acc)]]]]
                            )
                        end
                    end
            end
    end.

%% Python PEP 634 `case 0:` / `case 1:` matches bool (`False`/`True`) and floats (`0.0`/`1.0`),
%% so only use Python `match` for `case` when no numeric literal keys are present; otherwise use al_equal if-chain.
xar_py_case_no_num_key_p(K) ->
    ((K =:= nil orelse K =:= []) orelse (K =:= true) orelse is_list(K)).

xar_py_case_no_num_keys_p(Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case ((is_list(Ks) andalso Ks =/= []) andalso al_truthy(xar_py_case_no_num_key_p(al_car(Ks)))) of
            true -> xar_py_case_no_num_keys_p(al_cdr(Ks));
            false -> nil
        end
    end.

xar_py_case_match_safe_p(Clauses) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> true;
        false -> case (not (is_list(Clauses) andalso Clauses =/= [])) of
            true -> nil;
            false -> Cl = al_car(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> nil;
                false ->
                    Kpat = al_car(Cl),
                    case al_truthy(xar_case_default_p(Kpat)) of
                        true -> al_null(al_cdr(Clauses));
                        false -> case (Kpat =:= nil orelse Kpat =:= []) of
                            true -> nil;
                            false -> case (is_list(Kpat) andalso Kpat =/= []) of
                                true -> case al_truthy(xar_py_case_no_num_keys_p(Kpat)) of
                                    true ->
                                        xar_py_case_match_safe_p(al_cdr(Clauses));
                                    false -> nil
                                end;
                                false -> case al_truthy(xar_py_case_no_num_key_p(Kpat)) of
                                    true ->
                                        xar_py_case_match_safe_p(al_cdr(Clauses));
                                    false -> nil
                                end
                            end
                        end
                    end
            end
        end
    end.

%% Dispatch statement-position `(case ...)` to native Python/Rust `match`, JS/TS `switch`, or an
%% `if`/`elif` fallback.
xar_render_case_stmt(Key, Clauses, Mode, Lvl, Env, Stbl, Lang) ->
    Kstr = xar_render_expr(Key, Env, Stbl, Lang),
    Pad = xar_lang_indent(Lang, Lvl),
    case (Lang =:= "py") of
        true -> case al_truthy(xar_py_case_match_safe_p(Clauses)) of
            true -> (Pad ++ "match " ++ Kstr ++ ":\n" ++ xar_render_py_case_match(Clauses, Mode, al_wrap((Lvl + 1)), Env, Stbl, nil, nil));
            false ->
                {values, Kv, Env2} = xar_env_alloc('__xar_case_k', Env, "py", true),
                (Pad ++ Kv ++ " = " ++ Kstr ++ "\n" ++ xar_render_case_if(Kv, Clauses, Mode, Lvl, Env2, Stbl, "py", true, nil))
        end;
        false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
            true -> (Pad ++ "switch (" ++ Kstr ++ ") {\n" ++ xar_render_js_switch(Clauses, Mode, al_wrap((Lvl + 1)), Env, Stbl, Lang, nil, nil) ++ Pad ++ "}\n");
            false -> case al_truthy(xar_py_case_match_ok_p(Clauses)) of
                true -> (Pad ++ "match " ++ Kstr ++ " {\n" ++ xar_render_rust_case_match(Clauses, Mode, al_wrap((Lvl + 1)), Env, Stbl, nil, nil) ++ Pad ++ "}\n");
                false ->
                    {values, Kv_1, Env2_1} = xar_env_alloc('__xar_case_k', Env, "rust", true),
                    (Pad ++ "let " ++ Kv_1 ++ " = " ++ Kstr ++ ";\n" ++ xar_render_case_if(Kv_1, Clauses, Mode, Lvl, Env2_1, Stbl, "rust", true, nil))
            end
        end
    end.

%% Render a single literal `case` key into a Rust `match` pattern token.
xar_rust_lit_pat_str(K) ->
    case (K =:= nil orelse K =:= []) of
        true -> "None";
        false -> case (K =:= true) of
            true -> "true";
            false -> case (is_number(K) orelse is_float(K)) of
                true -> xar_num_lit(K, "rust");
                false -> case is_list(K) of
                    true -> xar_escape_str(K);
                    false -> "_"
                end
            end
        end
    end.

%% Join multiple literal `case` keys into a Rust `k1 | k2` pattern.
xar_rust_lit_pat_list(Ks, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> string_join(lists:reverse(Acc), " | ");
        false -> xar_rust_lit_pat_list(al_cdr(Ks), al_cons(xar_rust_lit_pat_str(al_car(Ks)), Acc))
    end.

%% Emit Rust `match` arms for a literal-key `(case ...)`, appending an exhaustive `_ =>` arm when no
%% default clause exists.
xar_render_rust_case_match(Clauses, Mode, Lvl, Env, Stbl, HasElse, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true ->
            Acc2 = case (not al_truthy(HasElse)) of
                true ->
                    al_cons((xar_indent(Lvl) ++ "_ => " ++ case (Mode =:= "ret") of
    true -> "None,\n";
    false -> "{},\n"
end), Acc);
                false -> Acc
            end,
            bytes_concat(lists:reverse(Acc2));
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_render_rust_case_match(Rem, Mode, Lvl, Env, Stbl, HasElse, Acc);
                false ->
                    Kpat = al_car(Cl),
                    Body = case al_null(al_cdr(Cl)) of
                        true -> [nil];
                        false -> al_cdr(Cl)
                    end,
                    IsElse = xar_case_default_p(Kpat),
                    Pstr = case al_truthy(IsElse) of
                        true -> "_";
                        false -> xar_rust_lit_pat_list(xar_case_keys(Kpat), nil)
                    end,
                    Pad = xar_indent(Lvl),
                    Hdr = (Pad ++ Pstr ++ " => {\n"),
                    Bstr = xar_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env, Stbl, "rust", nil),
                    Cls = (Pad ++ "}\n"),
                    xar_render_rust_case_match(
                        Rem,
                        Mode,
                        Lvl,
                        Env,
                        Stbl,
                        case HasElse of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsElse end,
                        [Cls | [Bstr | al_cons(Hdr, Acc)]]
                    )
            end
    end.

%% Render `match` clauses against an already-bound scrutinee variable, choosing native `match` or
%% `if`-chain per target.
xar_render_match_clauses_on_var(Mv, Clauses, Mode, Lvl, Env2, Stbl, Lang, IsAdt) ->
    case (Lang =:= "py") of
        true -> case al_truthy(xar_py_match_all_ok_in_p(Clauses, Env2, Stbl)) of
            true -> (xar_lang_indent(Lang, Lvl) ++ "match " ++ Mv ++ ":\n" ++ xar_render_py_match_clauses(Clauses, Mode, al_wrap((Lvl + 1)), Env2, Stbl, IsAdt, nil));
            false -> xar_render_if_match_clauses(Mv, Clauses, Mode, Lvl, Env2, Stbl, "py", true, IsAdt, nil)
        end;
        false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
            true -> xar_render_if_match_clauses(Mv, Clauses, Mode, Lvl, Env2, Stbl, Lang, true, IsAdt, nil);
            false -> case al_truthy(xar_rust_match_all_ok_in_p(Clauses, Env2, Stbl)) of
                true -> (xar_lang_indent(Lang, Lvl) ++ "match " ++ Mv ++ " {\n" ++ xar_render_rust_match_clauses(Clauses, Mode, al_wrap((Lvl + 1)), Env2, Stbl, IsAdt, nil, nil) ++ xar_lang_indent(Lang, Lvl) ++ "}\n");
                false -> xar_render_if_match_clauses(Mv, Clauses, Mode, Lvl, Env2, Stbl, "rust", true, IsAdt, nil)
            end
        end
    end.

%% Evaluate a `match` scrutinee once and dispatch its clauses to Python `match`, Rust `match`, or a
%% JS/TS/fallback `if`-chain.
xar_render_match_stmt(Scrut, Clauses, Mode, Lvl, Env, Stbl, Lang) ->
    Sstr = xar_render_expr(Scrut, Env, Stbl, Lang),
    Pad = xar_lang_indent(Lang, Lvl),
    IsAdt = xar_match_adt_in_p(Clauses, Env, Stbl),
    case (Lang =:= "py") of
        true -> case al_truthy(xar_py_match_all_ok_in_p(Clauses, Env, Stbl)) of
            true -> (Pad ++ "match " ++ Sstr ++ ":\n" ++ xar_render_py_match_clauses(Clauses, Mode, al_wrap((Lvl + 1)), Env, Stbl, IsAdt, nil));
            false ->
                {values, Mv, Env2} = xar_env_alloc('__xar_m', Env, "py", true),
                (Pad ++ Mv ++ " = " ++ Sstr ++ "\n" ++ xar_render_if_match_clauses(Mv, Clauses, Mode, Lvl, Env2, Stbl, "py", true, IsAdt, nil))
        end;
        false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
            true -> {values, Mv_1, Env2_1} = xar_env_alloc('__xar_m', Env, Lang, true),
            (Pad ++ "const " ++ Mv_1 ++ " = " ++ Sstr ++ ";\n" ++ xar_render_if_match_clauses(Mv_1, Clauses, Mode, Lvl, Env2_1, Stbl, Lang, true, IsAdt, nil));
            false -> case al_truthy(xar_rust_match_all_ok_in_p(Clauses, Env, Stbl)) of
                true -> StblM = case ((not (Stbl =:= nil orelse Stbl =:= [])) andalso
                    (maps:is_key("__cur_bounds", Stbl) orelse maps:is_key("__has_traits", Stbl))) of
                    true -> al_put(Stbl, "__cur_match_scrut_ty", xar_infer_arg_ty(Scrut, Stbl));
                    false -> Stbl
                end,
                (Pad ++ "match " ++ Sstr ++ " {\n" ++ xar_render_rust_match_clauses(Clauses, Mode, al_wrap((Lvl + 1)), Env, StblM, IsAdt, nil, nil) ++ Pad ++ "}\n");
                false -> {values, Mv_2, Env2_2} = xar_env_alloc('__xar_m', Env, "rust", true),
                StblM_1 = case ((not (Stbl =:= nil orelse Stbl =:= [])) andalso
                    (maps:is_key("__cur_bounds", Stbl) orelse maps:is_key("__has_traits", Stbl))) of
                    true -> al_put(Stbl, "__cur_match_scrut_ty", xar_infer_arg_ty(Scrut, Stbl));
                    false -> Stbl
                end,
                (Pad ++ "let " ++ Mv_2 ++ " = " ++ Sstr ++ ";\n" ++ xar_render_if_match_clauses(Mv_2, Clauses, Mode, Lvl, Env2_2, StblM_1, "rust", true, IsAdt, nil))
            end
        end
    end.

%% Render an actor `(recv-match ...)` statement using `recv()` or `recv_timeout(...)` with optional
%% `:after` timeout handling.
xar_render_recv_match_stmt(Clauses, Mode, Lvl, Env, Stbl, Lang) ->
    {values, Pcls, HasAfter, ToE, Abody} = xar_split_recv_clauses(Clauses, nil),
    Pad = xar_lang_indent(Lang, Lvl),
    IsAdt = xar_match_adt_in_p(Pcls, Env, Stbl),
    StblR = case (Lang =:= "rust") of
        true -> xar_stbl_clear_match_scrut(Stbl);
        false -> Stbl
    end,
    case (not al_truthy(HasAfter)) of
        true ->
            {values, Mv, Env2} = xar_env_alloc('__xar_msg', Env, Lang, true),
            case (Lang =:= "py") of
                true -> (Pad ++ Mv ++ " = recv()  # recv-match\n" ++ case (Pcls =:= nil orelse Pcls =:= []) of
    true -> xar_emit_pass(Mode, Lvl, Lang);
    false -> xar_render_match_clauses_on_var(Mv, Pcls, Mode, Lvl, Env2, Stbl, Lang, IsAdt)
end);
                false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                    true -> (Pad ++ "const " ++ Mv ++ " = recv(); // recv-match\n" ++ case (Pcls =:= nil orelse Pcls =:= []) of
    true -> xar_emit_pass(Mode, Lvl, Lang);
    false -> xar_render_match_clauses_on_var(Mv, Pcls, Mode, Lvl, Env2, Stbl, Lang, IsAdt)
end);
                    false -> (Pad ++ "let " ++ Mv ++ " = recv(); // recv-match\n" ++ case (Pcls =:= nil orelse Pcls =:= []) of
    true -> xar_emit_pass(Mode, Lvl, Lang);
    false -> xar_render_match_clauses_on_var(Mv, Pcls, Mode, Lvl, Env2, StblR, Lang, IsAdt)
end)
                end
            end;
        false ->
            {values, Msgv, Env1} = xar_env_alloc('__xar_msg', Env, Lang, true),
            {values, Mv_1, Env2_1} = xar_env_alloc('__xar_m', Env1, Lang, true),
            Tstr = xar_render_expr(ToE, Env, Stbl, Lang),
            Pad1 = xar_lang_indent(Lang, al_wrap((Lvl + 1))),
            Astr = xar_render_stmts(Abody, Mode, al_wrap((Lvl + 1)), Env1, Stbl, Lang, nil),
            Mstr = case (Pcls =:= nil orelse Pcls =:= []) of
                true -> xar_emit_pass(Mode, al_wrap((Lvl + 1)), Lang);
                false -> xar_render_match_clauses_on_var(Mv_1, Pcls, Mode, al_wrap((Lvl + 1)), Env2_1, StblR, Lang, IsAdt)
            end,
            case (Lang =:= "py") of
                true -> (Pad ++ Msgv ++ " = recv_timeout(" ++ Tstr ++ ")  # recv-match\n" ++ Pad ++ "if " ++ Msgv ++ " is None:\n" ++ Astr ++ Pad ++ "else:\n" ++ case (Pcls =:= nil orelse Pcls =:= []) of
    true -> "";
    false -> (Pad1 ++ Mv_1 ++ " = " ++ Msgv ++ "[1]\n")
end ++ Mstr);
                false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                    true -> (Pad ++ "const " ++ Msgv ++ " = recvTimeout(" ++ Tstr ++ "); // recv-match\n" ++ Pad ++ "if (" ++ Msgv ++ " === null) {\n" ++ Astr ++ Pad ++ "} else {\n" ++ case (Pcls =:= nil orelse Pcls =:= []) of
    true -> "";
    false -> (Pad1 ++ "const " ++ Mv_1 ++ " = " ++ Msgv ++ "[1];\n")
end ++ Mstr ++ Pad ++ "}\n");
                    false -> Astr2 = xar_render_stmts(Abody, Mode, al_wrap((Lvl + 2)), Env1, Stbl, "rust", nil),
                    Mstr2 = case (Pcls =:= nil orelse Pcls =:= []) of
                        true -> xar_emit_pass(Mode, al_wrap((Lvl + 2)), Lang);
                        false -> xar_render_match_clauses_on_var(Mv_1, Pcls, Mode, al_wrap((Lvl + 2)), Env2_1, StblR, "rust", IsAdt)
                    end,
                    Pad2 = xar_lang_indent(Lang, al_wrap((Lvl + 2))),
                    (Pad ++ "let " ++ Msgv ++ " = recv_timeout(" ++ Tstr ++ "); // recv-match\n" ++ Pad ++ "match " ++ Msgv ++ " {\n" ++ Pad1 ++ "None => {\n" ++ Astr2 ++ Pad1 ++ "}\n" ++ Pad1 ++ "Some(" ++ Mv_1 ++ ") => {\n" ++ case (Pcls =:= nil orelse Pcls =:= []) of
    true -> Pad2;
    false -> ""
end ++ Mstr2 ++ Pad1 ++ "}\n" ++ Pad ++ "}\n")
                end
            end
    end.

%% Return true if any statement in a sequence emits block-level local declarations.
xar_stmts_any_need_block_p(Xs, WrapArena) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xar_stmt_needs_block_p(al_car(Xs), WrapArena)) of
            true -> true;
            false -> xar_stmts_any_need_block_p(al_cdr(Xs), WrapArena)
        end
    end.

%% Return true when B is a valid 2-element `(var expr)` binding pair with a binder symbol.
% local
% -spec xar_monadic_pair_bnd_p(any()) -> boolean().
xar_monadic_pair_bnd_p(B) ->
    ((is_list(B) andalso B =/= []) andalso
        al_pairp(al_cdr(B)) andalso
        al_null(al_cdr(al_cdr(B))) andalso
        is_atom(al_car(B)) andalso
        (not al_null(al_car(B))) andalso
        (not (al_car(B) =:= true))).

%% Return true when BNDS is a proper list of valid `(var expr)` binding pairs.
% local
% -spec xar_monadic_pair_bnds_p(any()) -> boolean().
xar_monadic_pair_bnds_p(Bnds) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> true;
        false -> case ((is_list(Bnds) andalso Bnds =/= []) andalso al_truthy(xar_monadic_pair_bnd_p(al_car(Bnds)))) of
            true -> xar_monadic_pair_bnds_p(al_cdr(Bnds));
            false -> nil
        end
    end.

%% Parse `(let-result|let-some [(C1 C2)] ((v e) ...) body...)`, returning `(values ok bnds body)`.
% local
xar_monadic_parse_adt_let(Args) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> {values, nil, nil, nil};
        false ->
            A0 = al_car(Args),
            Rem = al_cdr(Args),
            HasCtors = ((is_list(A0) andalso A0 =/= []) andalso
                al_pairp(al_cdr(A0)) andalso
                al_null(al_cdr(al_cdr(A0))) andalso
                is_atom(al_car(A0)) andalso
                (not al_null(al_car(A0))) andalso
                (not (al_car(A0) =:= true)) andalso
                is_atom(al_car(al_cdr(A0))) andalso
                (not al_null(al_car(al_cdr(A0)))) andalso
                (not (al_car(al_cdr(A0)) =:= true))),
            case al_truthy(HasCtors) of
                true -> case ((is_list(Rem) andalso Rem =/= []) andalso
                    al_pairp(al_cdr(Rem)) andalso
                    al_truthy(xar_proper_list_p(al_cdr(Rem))) andalso
                    al_truthy(xar_monadic_pair_bnds_p(al_car(Rem)))) of
                    true -> {values, true, al_car(Rem), al_cdr(Rem)};
                    false -> {values, nil, nil, nil}
                end;
                false -> case ((is_list(Rem) andalso Rem =/= []) andalso
                    al_truthy(xar_proper_list_p(Rem)) andalso
                    al_truthy(xar_monadic_pair_bnds_p(A0))) of
                    true -> {values, true, A0, Rem};
                    false -> {values, nil, nil, nil}
                end
            end
    end.

%% Parse bare or module-qualified `os-let`, `os-try`, `let-result`, or `let-some` forms into `(values kind pfx bnds body)`.
% local
xar_monadic_parse(Expr) ->
    case (not ((is_list(Expr) andalso Expr =/= []) andalso is_atom(al_car(Expr)))) of
        true -> {values, "", "", nil, nil};
        false ->
            {values, Pfx, Bare} = xar_bare_head(al_str(al_car(Expr))),
            Args = al_cdr(Expr),
            case (Bare =:= "os-let") of
                true -> case ((is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args)) andalso
                    al_truthy(xar_proper_list_p(al_cdr(Args))) andalso
                    al_truthy(xar_monadic_pair_bnds_p(al_car(Args)))) of
                    true -> {values, "os-let", Pfx, al_car(Args), al_cdr(Args)};
                    false -> {values, "", "", nil, nil}
                end;
                false -> case (Bare =:= "os-try") of
                    true -> case ((is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args)) andalso
                        al_truthy(xar_proper_list_p(al_cdr(Args))) andalso
                        al_truthy(xar_monadic_pair_bnd_p(al_car(Args)))) of
                        true -> {values, "os-try", Pfx, [al_car(Args)], al_cdr(Args)};
                        false -> {values, "", "", nil, nil}
                    end;
                    false -> case al_truthy(xar_str_eq2(Bare, "let-result", "let-some")) of
                        true -> {values, Ok, Bnds, Body} = xar_monadic_parse_adt_let(Args),
                        case al_truthy(Ok) of
                            true -> {values, Bare, Pfx, Bnds, Body};
                            false -> {values, "", "", nil, nil}
                        end;
                        false -> {values, "", "", nil, nil}
                    end
                end
            end
    end.

%% Return true when EXPR is a structurally valid bare or qualified `os-let`/`os-try`/`let-result`/`let-some` form.
% -spec xar_monadic_form_p(any()) -> boolean().
xar_monadic_form_p(Expr) ->
    {values, Kind, _Pfx, _Bnds, _Body} = xar_monadic_parse(Expr),
    (al_len(Kind) > 0).

%% Format the optional module qualifier prefix (`os::` in Rust, `os.` in Py/JS/TS, or `""` if bare).
% local
% -spec xar_monadic_qual(string(), any(), string()) -> string().
xar_monadic_qual(Pfx, Env, Lang) ->
    case (al_len(Pfx) =:= 0) of
        true -> "";
        false ->
            Al = case (Env =:= nil orelse Env =:= []) of
                true -> nil;
                false -> xar_env_aliases(Env)
            end,
            TsAl = case ((Lang =:= "ts") andalso (not (Al =:= nil orelse Al =:= []))) of
                true -> maps:get(("__ts_alias_" ++ string:lowercase(Pfx)), Al, nil);
                false -> nil
            end,
            Q = case (not (TsAl =:= nil orelse TsAl =:= [])) of
                true -> TsAl;
                false -> xar_fmt_mod_path(Pfx, Lang, xar_env_kw(Env))
            end,
            (Q ++ case (Lang =:= "rust") of
    true -> "::";
    false -> "."
end)
    end.

%% Wrap one rendered monadic RHS expression for `os-let`, `os-try`, `let-result`, or `let-some`.
% local
% -spec xar_monadic_wrap_rhs(string(), string(), string(), string()) -> string().
xar_monadic_wrap_rhs(Kind, Qual, Rstr, Lang) ->
    case (Kind =:= "os-let") of
        true -> (Qual ++ case al_truthy(xar_is_camel(Lang)) of
    true -> "osStep(";
    false -> "os_step("
end ++ Rstr ++ ")");
        false -> case (Kind =:= "os-try") of
            true -> (Qual ++ case al_truthy(xar_is_camel(Lang)) of
    true -> "osTry(";
    false -> "os_try("
end ++ Rstr ++ ")");
            false -> case (Lang =:= "rust") of
                true -> NeedsP = case case (al_len(Rstr) >= 3) of true -> string_eq_at(Rstr, 0, "if "); false -> nil end of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        ((al_len(Rstr) > 0) andalso (al_at(Rstr, 0) =:= 45))
                end,
                case al_truthy(NeedsP) of
                    true -> ("(" ++ Rstr ++ ")?");
                    false -> (Rstr ++ "?")
                end;
                false -> case (Kind =:= "let-result") of
                    true -> (case al_truthy(xar_is_camel(Lang)) of
    true -> "unwrapOk(";
    false -> "unwrap_ok("
end ++ Rstr ++ ")");
                    false -> (case al_truthy(xar_is_camel(Lang)) of
    true -> "unwrapSome(";
    false -> "unwrap_some("
end ++ Rstr ++ ")")
                end
            end
        end
    end.

%% Allocate a sequential monadic binder, keeping `_` unrenamed in Python/Rust while deduplicating in JS/TS.
% local
% -spec xar_monadic_alloc_var(any(), any(), string()) -> any().
xar_monadic_alloc_var(Vsym, Env, Lang) ->
    Dedup = case (is_atom(Vsym) andalso
        (al_str(Vsym) =:= "_") andalso
        (not al_truthy(xar_str_eq2(Lang, "js", "ts")))) of
        true -> nil;
        false -> true
    end,
    xar_env_alloc_wild(Vsym, Env, Lang, Dedup).

%% Emit the one-line explanatory comment heading a flattened monadic binding block.
% local
% -spec xar_monadic_comment(string(), string(), string()) -> string().
xar_monadic_comment(Kind, Pad, Lang) ->
    Pfx = case (Lang =:= "py") of
        true -> "# ";
        false -> "// "
    end,
    case (Kind =:= "os-let") of
        true -> (Pad ++ Pfx ++ "os-let: sequential kernel requests (exits 1 on capability denial)\n");
        false -> case (Kind =:= "let-result") of
            true -> (Pad ++ Pfx ++ "let-result: short-circuits on Err\n");
            false -> case (Kind =:= "let-some") of
                true -> (Pad ++ Pfx ++ "let-some: short-circuits on None\n");
                false -> ""
            end
        end
    end.

%% Sequentially bind monadic `(var rhs)` pairs in `env` at indentation level `lvl`.
% local
% -spec xar_monadic_emit_loop(any(), string(), string(), integer(), any(), any(), string(), any()) -> any().
xar_monadic_emit_loop(Bnds, Kind, Qual, Lvl, Env, Stbl, Lang, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, Env, bytes_concat(lists:reverse(Acc))};
        false ->
            B = al_car(Bnds),
            Vsym = al_car(B),
            Rhs = al_car(al_cdr(B)),
            Rstr = xar_render_expr(Rhs, Env, Stbl, Lang),
            Wrapped = xar_monadic_wrap_rhs(Kind, Qual, Rstr, Lang),
            {values, Nm, Env2} = xar_monadic_alloc_var(Vsym, Env, Lang),
            Pad = xar_lang_indent(Lang, Lvl),
            Line = xar_emit_let_line(Nm, Wrapped, nil, nil, Pad, Lang),
            xar_monadic_emit_loop(al_cdr(Bnds), Kind, Qual, Lvl, Env2, Stbl, Lang, al_cons(Line, Acc))
    end.

%% Flatten `os-let`, `os-try`, `let-result`, or `let-some` into sequential statements at level `lvl`.
% local
% -spec xar_render_monadic_stmt(any(), any(), integer(), any(), any(), string(), any()) -> any().
xar_render_monadic_stmt(Expr, Mode, Lvl, Env, Stbl, Lang, Acc) ->
    {values, Kind, Pfx, Bnds, Body} = xar_monadic_parse(Expr),
    Qual = xar_monadic_qual(Pfx, Env, Lang),
    Pad = xar_lang_indent(Lang, Lvl),
    Cmt = case (Bnds =:= nil orelse Bnds =:= []) of
        true -> "";
        false -> xar_monadic_comment(Kind, Pad, Lang)
    end,
    {values, Env2, Bstr} = xar_monadic_emit_loop(Bnds, Kind, Qual, Lvl, Env, Stbl, Lang, nil),
    Hdr = (Cmt ++ Bstr),
    xar_render_stmts(
        Body,
        Mode,
        Lvl,
        Env2,
        Stbl,
        Lang,
        case (al_len(Hdr) =:= 0) of
            true -> Acc;
            false -> al_cons(Hdr, Acc)
        end
    ).

%% Lower expression-position monadic bindings in Python into nested immediately invoked lambdas.
% local
% -spec xar_py_monadic_expr_loop(any(), string(), string(), any(), any(), any()) -> any().
xar_py_monadic_expr_loop(Bnds, Kind, Qual, Body, Env, Stbl) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xar_render_progn_expr(Body, Env, Stbl, "py");
        false ->
            B = al_car(Bnds),
            Vsym = al_car(B),
            Rhs = al_car(al_cdr(B)),
            Rstr = xar_render_expr(Rhs, Env, Stbl, "py"),
            Wrapped = xar_monadic_wrap_rhs(Kind, Qual, Rstr, "py"),
            {values, Nm, Env2} = xar_env_alloc_wild(Vsym, Env, "py", true),
            Inner = xar_py_monadic_expr_loop(al_cdr(Bnds), Kind, Qual, Body, Env2, Stbl),
            xar_py_fmt_iife_lambda(Nm, Inner, Wrapped)
    end.

%% Lower expression-position `os-let`/`os-try`/`let-result`/`let-some` in Python via nested lambdas.
xar_py_monadic_expr(Expr, Env, Stbl) ->
    {values, Kind, Pfx, Bnds, Body} = xar_monadic_parse(Expr),
    xar_py_monadic_expr_loop(Bnds, Kind, xar_monadic_qual(Pfx, Env, "py"), Body, Env, Stbl).

%% Return true when a non-tail statement emits block-level local declarations that need `{ ... }`
%% scoping in brace-delimited targets (JS/TS/Rust/Go) to avoid duplicate bindings across siblings.
xar_stmt_needs_block_p(Expr, WrapArena) ->
    case ((is_list(Expr) andalso Expr =/= []) andalso is_atom(al_car(Expr))) of
        true ->
            Hn = al_str(al_car(Expr)),
            case ((Hn =:= "let") orelse
                (Hn =:= "par-let") orelse
                (Hn =:= "let*") orelse
                (Hn =:= "mv-let") orelse
                (Hn =:= "bind") orelse
                (Hn =:= "->>") orelse
                (Hn =:= "match") orelse
                (Hn =:= "case") orelse
                (Hn =:= "recv-match") orelse
                al_truthy(xar_monadic_form_p(Expr))) of
                true -> true;
                false -> case (Hn =:= "progn") of
                    true -> xar_stmts_any_need_block_p(al_cdr(Expr), WrapArena);
                    false -> case (al_truthy(WrapArena) andalso (Hn =:= "with-arena")) of
                        true -> xar_stmts_any_need_block_p(al_cdr(Expr), WrapArena);
                        false -> nil
                    end
                end
            end;
        false -> nil
    end.

%% Emit the arena annotation and target-specific block while preserving return mode.
% local
% -spec xar_render_stmt_arena(any(), any(), integer(), any(), any(), string(), xar_strlist()) -> string().
xar_render_stmt_arena(Args, Mode, Lvl, Env, Stbl, Lang, Acc) ->
    Pad = xar_lang_indent(Lang, Lvl),
    Cbody = case (Args =:= nil orelse Args =:= []) of
        true -> [nil];
        false -> Args
    end,
    case (Lang =:= "py") of
        true -> bytes_concat(lists:reverse(al_cons((Pad ++ "# with-arena\n" ++ xar_render_stmts(Cbody, Mode, Lvl, Env, Stbl, "py", nil)), Acc)));
        false -> case (al_truthy(xar_str_eq2(Lang, "js", "ts")) andalso (not (Mode =:= "result"))) of
            true -> Pad1 = xar_lang_indent(Lang, al_wrap((Lvl + 1))),
            Bstr = xar_render_stmts(Cbody, Mode, al_wrap((Lvl + 1)), Env, Stbl, Lang, nil),
            bytes_concat(lists:reverse(al_cons((Pad ++ "{\n" ++ Pad1 ++ "// with-arena\n" ++ Bstr ++ Pad ++ "}\n"), Acc)));
            false -> case (Lang =:= "rust") of
                true -> Pad1_1 = xar_lang_indent(Lang, al_wrap((Lvl + 1))),
                Bstr_1 = xar_render_stmts(Cbody, Mode, al_wrap((Lvl + 1)), Env, Stbl, "rust", nil),
                bytes_concat(lists:reverse(al_cons((Pad ++ "{\n" ++ Pad1_1 ++ "// with-arena\n" ++ Bstr_1 ++ Pad ++ "}\n"), Acc)));
                false -> bytes_concat(lists:reverse(al_cons((Pad ++ "// with-arena\n" ++ xar_render_stmts(Cbody, Mode, Lvl, Env, Stbl, Lang, nil)), Acc)))
            end
        end
    end.

%% Emit the target exception boundary with its return-value handling.
% local
% -spec xar_render_stmt_catch_return(any(), any(), integer(), any(), any(), string(), xar_strlist()) -> string().
xar_render_stmt_catch_return(Args, Mode, Lvl, Env, Stbl, Lang, Acc) ->
    Pad = xar_lang_indent(Lang, Lvl),
    Cbody = case (Args =:= nil orelse Args =:= []) of
        true -> [nil];
        false -> Args
    end,
    Bstr = xar_render_stmts(Cbody, Mode, al_wrap((Lvl + 1)), Env, Stbl, Lang, nil),
    S = case (Lang =:= "py") of
        true -> (Pad ++ "try:\n" ++ Bstr ++ Pad ++ "except ReturnVal as _rv:\n" ++ xar_indent(al_wrap((Lvl + 1))) ++ case (Mode =:= "ret") of
    true -> "return _rv.value\n";
    false -> case (Mode =:= "result") of
        true -> "result = _rv.value\n";
        false -> "_rv.value\n"
    end
end);
        false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
            true -> (Pad ++ "try {\n" ++ Bstr ++ Pad ++ "} catch (_rv) {\n" ++ xar_indent2(al_wrap((Lvl + 1))) ++ case (Mode =:= "ret") of
    true -> "return _rv;\n";
    false -> "void _rv;\n"
end ++ Pad ++ "}\n");
            false -> (Pad ++ "catch_return(|| {\n" ++ Bstr ++ Pad ++ "})\n")
        end
    end,
    bytes_concat(lists:reverse(al_cons(S, Acc))).

%% Render statement sequences, flattening tail bindings and sequencing in constant stack space.
xar_render_stmts(Stmts, Mode, Lvl, Env, Stbl, Lang, Acc) ->
    case (not (is_list(Stmts) andalso Stmts =/= [])) of
        true -> bytes_concat(lists:reverse(al_cons(xar_emit_pass(Mode, Lvl, Lang), Acc)));
        false ->
            Cur = al_car(Stmts),
            Rem = al_cdr(Stmts),
            case (is_list(Rem) andalso Rem =/= []) of
                true -> S1 = case ((not (Lang =:= "py")) andalso al_truthy(xar_stmt_needs_block_p(Cur, nil))) of
                    true ->
                        Pad = xar_lang_indent(Lang, Lvl),
                        (Pad ++ "{\n" ++ xar_render_stmts([Cur], "void", al_wrap((Lvl + 1)), Env, Stbl, Lang, nil) ++ Pad ++ "}\n");
                    false -> xar_render_stmts([Cur], "void", Lvl, Env, Stbl, Lang, nil)
                end,
                xar_render_stmts(Rem, Mode, Lvl, Env, Stbl, Lang, al_cons(S1, Acc));
                false -> case ((is_list(Cur) andalso Cur =/= []) andalso is_atom(al_car(Cur))) of
                    true -> Hn = al_str(al_car(Cur)),
                    Args = al_cdr(Cur),
                    case (Hn =:= "progn") of
                        true -> case (Args =:= nil orelse Args =:= []) of
                            true -> bytes_concat(lists:reverse(al_cons(xar_emit_pass(Mode, Lvl, Lang), Acc)));
                            false -> xar_render_stmts(Args, Mode, Lvl, Env, Stbl, Lang, Acc)
                        end;
                        false -> case (Hn =:= "with-arena") of
                            true -> xar_render_stmt_arena(Args, Mode, Lvl, Env, Stbl, Lang, Acc);
                            false -> case (al_truthy(xar_str_eq2(Hn, "let", "par-let")) andalso (is_list(Args) andalso Args =/= [])) of
                                true -> Bnds = al_car(Args),
                                Body = case al_null(al_cdr(Args)) of
                                    true -> [nil];
                                    false -> al_cdr(Args)
                                end,
                                IsPar = (Hn =:= "par-let"),
                                Pad_1 = xar_lang_indent(Lang, Lvl),
                                case (not al_truthy(xar_proper_list_p(Bnds))) of
                                    true -> xar_render_stmts(Body, Mode, Lvl, Env, Stbl, Lang, Acc);
                                    false ->
                                        Dedup = true,
                                        {values, Pbnds, Env2} = xar_let_prep_loop(Bnds, Env, Env, Stbl, Lang, Dedup, nil),
                                        Cmt = case al_truthy(IsPar) of
                                            true ->
                                                (Pad_1 ++ case (Lang =:= "py") of
    true -> "# par-let\n";
    false -> "// par-let\n"
end);
                                            false -> ""
                                        end,
                                        Bstr = (Cmt ++ xar_emit_let_bnds(Pbnds, Lvl, Lang, nil)),
                                        Stbl2 = xar_t15_pjtr_let_tys(Stbl, Bnds, nil, Env, Lang),
                                        xar_render_stmts(Body, Mode, Lvl, Env2, Stbl2, Lang, al_cons(Bstr, Acc))
                                end;
                                false -> case ((Hn =:= "let*") andalso (is_list(Args) andalso Args =/= [])) of
                                    true -> Bnds_1 = al_car(Args),
                                    Body_1 = case al_null(al_cdr(Args)) of
                                        true -> [nil];
                                        false -> al_cdr(Args)
                                    end,
                                    case (not al_truthy(xar_proper_list_p(Bnds_1))) of
                                        true -> xar_render_stmts(Body_1, Mode, Lvl, Env, Stbl, Lang, Acc);
                                        false ->
                                            {values, Env2_1, Bstr_1} = xar_letstar_emit_loop(Bnds_1, Lvl, Env, Stbl, Lang, nil),
                                            Stbl2_1 = xar_t15_pjtr_let_tys(Stbl, Bnds_1, true, Env, Lang),
                                            xar_render_stmts(Body_1, Mode, Lvl, Env2_1, Stbl2_1, Lang, al_cons(Bstr_1, Acc))
                                    end;
                                    false -> case (al_truthy(xar_str_eq2(Hn, "mv-let", "bind")) andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args))) of
                                        true -> Vars = al_car(Args),
                                        Prod = al_car(al_cdr(Args)),
                                        Body_2 = case al_null(al_cdr(al_cdr(Args))) of
                                            true -> [nil];
                                            false -> al_cdr(al_cdr(Args))
                                        end,
                                        {values, Env2_2, Bstr_2} = xar_emit_mvlet(Vars, Prod, Lvl, Env, Stbl, Lang),
                                        Stbl2_2 = xar_t15_pjtr_mvlet_tys(Stbl, Vars, Prod, Lang),
                                        xar_render_stmts(Body_2, Mode, Lvl, Env2_2, Stbl2_2, Lang, al_cons(Bstr_2, Acc));
                                        false -> case (Hn =:= "if") of
                                            true -> N = xar_proper_list_len(Args),
                                            case (N < 2) of
                                                true -> bytes_concat(lists:reverse(al_cons(xar_emit_pass(Mode, Lvl, Lang), Acc)));
                                                false ->
                                                    Tst = al_car(Args),
                                                    Thn = al_car(al_cdr(Args)),
                                                    Els = case (N >= 3) of
                                                        true -> al_car(al_cdr(al_cdr(Args)));
                                                        false -> nil
                                                    end,
                                                    S = xar_render_if_chain(Tst, Thn, Els, Mode, Lvl, Env, Stbl, Lang, true, nil),
                                                    bytes_concat(lists:reverse(al_cons(S, Acc)))
                                            end;
                                            false -> case (Hn =:= "cond") of
                                                true -> S_1 = xar_render_cond_chain(Args, Mode, Lvl, Env, Stbl, Lang, true, nil),
                                                bytes_concat(lists:reverse(al_cons(S_1, Acc)));
                                                false -> case (Hn =:= "->>") of
                                                    true -> xar_render_stmts([xar_desugar_thread(Args, Env)], Mode, Lvl, Env, Stbl, Lang, Acc);
                                                    false -> case ((Hn =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                                                        true -> S_2 = xar_render_case_stmt(al_car(Args), al_cdr(Args), Mode, Lvl, Env, Stbl, Lang),
                                                        bytes_concat(lists:reverse(al_cons(S_2, Acc)));
                                                        false -> case ((Hn =:= "match") andalso (is_list(Args) andalso Args =/= [])) of
                                                            true -> S_3 = xar_render_match_stmt(al_car(Args), al_cdr(Args), Mode, Lvl, Env, Stbl, Lang),
                                                            bytes_concat(lists:reverse(al_cons(S_3, Acc)));
                                                            false -> case ((Hn =:= "recv-match") andalso (is_list(Args) andalso Args =/= [])) of
                                                                true -> S_4 = xar_render_recv_match_stmt(Args, Mode, Lvl, Env, Stbl, Lang),
                                                                bytes_concat(lists:reverse(al_cons(S_4, Acc)));
                                                                false -> case (Hn =:= "error") of
                                                                    true -> Pad_2 = xar_lang_indent(Lang, Lvl),
                                                                    Vals = xar_render_expr_list(Args, Env, Stbl, Lang, nil),
                                                                    ArgS = case (Vals =:= nil orelse Vals =:= []) of
                                                                        true -> "\"error\"";
                                                                        false -> string_join(Vals, ", ")
                                                                    end,
                                                                    Line = case (Lang =:= "py") of
                                                                        true -> (Pad_2 ++ "raise RuntimeError(" ++ ArgS ++ ")\n");
                                                                        false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                                                                            true -> (Pad_2 ++ "throw new Error(" ++ ArgS ++ ");\n");
                                                                            false -> (Pad_2 ++ "panic!(\"{}\", " ++ al_list_head_or(Vals, "\"error\"") ++ ");\n")
                                                                        end
                                                                    end,
                                                                    bytes_concat(lists:reverse(al_cons(Line, Acc)));
                                                                    false -> case (Hn =:= "catch-return") of
                                                                        true -> xar_render_stmt_catch_return(Args, Mode, Lvl, Env, Stbl, Lang, Acc);
                                                                        false -> case (Hn =:= "return-val") of
                                                                            true -> Pad_3 = xar_lang_indent(Lang, Lvl),
                                                                            Vstr = case (Args =:= nil orelse Args =:= []) of
                                                                                true -> xar_lit_nil(Lang);
                                                                                false -> xar_render_expr(al_car(Args), Env, Stbl, Lang)
                                                                            end,
                                                                            Line_1 = case (Lang =:= "py") of
                                                                                true -> (Pad_3 ++ "raise ReturnVal(" ++ Vstr ++ ")\n");
                                                                                false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                                                                                    true -> (Pad_3 ++ "throw " ++ Vstr ++ ";\n");
                                                                                    false -> (Pad_3 ++ "return " ++ Vstr ++ ";\n")
                                                                                end
                                                                            end,
                                                                            bytes_concat(lists:reverse(al_cons(Line_1, Acc)));
                                                                            false -> case (Hn =:= "values") of
                                                                                true -> Vals_1 = xar_render_expr_list(Args, Env, Stbl, Lang, nil),
                                                                                Vstr_1 = case (xar_proper_list_len(Vals_1) =:= 1) of
                                                                                    true -> al_car(Vals_1);
                                                                                    false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
                                                                                        true -> ("[" ++ string_join(Vals_1, ", ") ++ "]");
                                                                                        false -> case (xar_proper_list_len(Vals_1) =:= 0) of
                                                                                            true -> "()";
                                                                                            false -> ("(" ++ string_join(Vals_1, ", ") ++ ")")
                                                                                        end
                                                                                    end
                                                                                end,
                                                                                bytes_concat(lists:reverse(al_cons(xar_emit_ret_str(Vstr_1, Mode, Lvl, Lang), Acc)));
                                                                                false -> case (al_null(maps:get(Hn, xar_env_rmap(Env), nil)) andalso al_truthy(xar_monadic_form_p(Cur))) of
                                                                                    true -> xar_render_monadic_stmt(Cur, Mode, Lvl, Env, Stbl, Lang, Acc);
                                                                                    false -> Estr = xar_render_expr(Cur, Env, Stbl, Lang),
                                                                                    bytes_concat(lists:reverse(al_cons(xar_emit_ret_str(Estr, Mode, Lvl, Lang), Acc)))
                                                                                end
                                                                            end
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                    false -> Estr_1 = xar_render_expr(Cur, Env, Stbl, Lang),
                    bytes_concat(lists:reverse(al_cons(xar_emit_ret_str(Estr_1, Mode, Lvl, Lang), Acc)))
                end
            end
    end.

%% Unwrap a typed `&rest` annotation to the per-element type every target's variadic syntax expects:
%% a bare type alias is expanded first (so `(type Ids (list i64))` yields `i64`, never `Vec<Ids>`),
%% `(list T)`, `(vec T)`, and `(pvec T)` yield `T`, and a bare or empty sequence annotation yields
%% `any` so the element type is never wrapped in a sequence twice.
xar_rest_elem_ty(Ty, Env, Stbl) ->
    Ety = xar_expand_ty_alias(Ty, Env, Stbl, 8),
    case (is_atom(Ety) andalso
        al_truthy(begin
            Nm = string:lowercase(al_str(Ety)),
            ((Nm =:= "list") orelse (Nm =:= "vec") orelse (Nm =:= "vector") orelse (Nm =:= "pvec"))
        end)) of
        true -> any;
        false -> case ((is_list(Ety) andalso Ety =/= []) andalso
            is_atom(al_car(Ety)) andalso
            al_truthy(xar_proper_list_p(Ety)) andalso
            al_truthy(begin
                Hn = string:lowercase(al_str(al_car(Ety))),
                ((Hn =:= "list") orelse (Hn =:= "vec") orelse (Hn =:= "pvec"))
            end)) of
            true -> case al_pairp(al_cdr(Ety)) of
                true -> al_car(al_cdr(Ety));
                false -> any
            end;
            false -> Ty
        end
    end.

%% Bind function parameters in lexical scope while collecting rendered types, `&rest`/dotted
%% variadic flags, parameter refinement predicates, and `!unique` notes.
xar_bind_typed_params_rest(Ps, IsMacro, Env, Stbl, Lang, AccN, AccT, AccP, AccU) ->
    Kw = xar_env_kw(Env),
    case (Ps =:= nil orelse Ps =:= []) of
        true -> {values, lists:reverse(AccN), lists:reverse(AccT), nil, lists:reverse(AccP), lists:reverse(AccU), Env};
        false -> case ((is_list(Ps) andalso Ps =/= []) andalso
            is_atom(al_car(Ps)) andalso
            (string:lowercase(al_str(al_car(Ps))) =:= "&rest")) of
            true -> case al_pairp(al_cdr(Ps)) of
                true ->
                    {values, Sym, HasTy, Ty, HasPred, Pred} = xar_split_typed_param(al_car(al_cdr(Ps))),
                    {values, Nm, Env2} = xar_env_alloc_wild(Sym, Env, Lang, true),
                    StblR = case (Lang =:= "rust") of
                        true -> xar_stbl_rust_dyn(Stbl, Lang);
                        false -> Stbl
                    end,
                    Tys = case al_truthy(HasTy) of
                        true -> xar_render_type_in(xar_rest_elem_ty(Ty, Env, Stbl), Lang, Kw, Env, StblR);
                        false -> nil
                    end,
                    NaccP = case al_truthy(HasPred) of
                        true -> al_cons(Pred, AccP);
                        false -> AccP
                    end,
                    NaccU = case (al_truthy(HasTy) andalso al_truthy(xar_ty_is_unique_p(Ty))) of
                        true -> al_cons((Nm ++ ": " ++ al_str(Ty)), AccU);
                        false -> AccU
                    end,
                    {values, lists:reverse(al_cons(Nm, AccN)), lists:reverse(al_cons(Tys, AccT)), true, lists:reverse(NaccP), lists:reverse(NaccU), Env2};
                false -> {values, lists:reverse(AccN), lists:reverse(AccT), nil, lists:reverse(AccP), lists:reverse(AccU), Env}
            end;
            false -> case (is_list(Ps) andalso Ps =/= []) of
                true -> {values, Sym_1, HasTy_1, Ty_1, HasPred_1, Pred_1} = xar_split_typed_param(al_car(Ps)),
                {values, Nm_1, Env2_1} = xar_env_alloc_wild(Sym_1, Env, Lang, true),
                Tys_1 = case al_truthy(HasTy_1) of
                    true -> xar_t21_bor_view(Ty_1, Lang, Kw, Env, Stbl);
                    false -> nil
                end,
                NaccP_1 = case al_truthy(HasPred_1) of
                    true -> al_cons(Pred_1, AccP);
                    false -> AccP
                end,
                NaccU_1 = case (al_truthy(HasTy_1) andalso al_truthy(xar_ty_is_unique_p(Ty_1))) of
                    true -> al_cons((Nm_1 ++ ": " ++ al_str(Ty_1)), AccU);
                    false -> AccU
                end,
                xar_bind_typed_params_rest(
                    al_cdr(Ps),
                    IsMacro,
                    Env2_1,
                    Stbl,
                    Lang,
                    al_cons(Nm_1, AccN),
                    al_cons(Tys_1, AccT),
                    NaccP_1,
                    NaccU_1
                );
                false -> case is_atom(Ps) of
                    true -> {values, Nm_2, Env2_2} = xar_env_alloc_wild(Ps, Env, Lang, true),
                    {values, lists:reverse(al_cons(Nm_2, AccN)), lists:reverse(al_cons(nil, AccT)), IsMacro, lists:reverse(AccP), lists:reverse(AccU), Env2_2};
                    false -> {values, lists:reverse(AccN), lists:reverse(AccT), nil, lists:reverse(AccP), lists:reverse(AccU), Env}
                end
            end
        end
    end.

%% Bind function parameters and return `(values param-names param-types has-rest new-env)` without
%% refinement or uniqueness lists (non-macro).
xar_bind_typed_params_loop(Ps, Env, Stbl, Lang, AccN, AccT) ->
    {values, Nms, Tys, HasRest, _Ps, _Us, Env2} = xar_bind_typed_params_rest(Ps, nil, Env, Stbl, Lang, AccN, AccT, nil, nil),
    {values, Nms, Tys, HasRest, Env2}.

%% Bind parameter names and variadic rest flag in lexical scope, discarding type annotations (used for
%% untyped lambdas).
xar_bind_params(Ps, Env, Stbl, Lang) ->
    {values, Nms, _Tys, HasRest, Env2} = xar_bind_typed_params_loop(Ps, Env, Stbl, Lang, nil, nil),
    {values, Nms, HasRest, Env2}.

%% Format Python function parameters, emitting `*name` for trailing `&rest` params and `: Type` where
%% annotated.
xar_fmt_py_params_ex(Pnames, Ptypes, HasRest, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            Nm = al_car(Pnames),
            Ty = al_car(Ptypes),
            Pfx = case (al_truthy(HasRest) andalso al_null(al_cdr(Pnames))) of
                true -> "*";
                false -> ""
            end,
            Entry = case (Ty =:= nil orelse Ty =:= []) of
                true -> (Pfx ++ Nm);
                false -> (Pfx ++ Nm ++ ": " ++ Ty)
            end,
            xar_fmt_py_params_ex(al_cdr(Pnames), al_cdr(Ptypes), HasRest, al_cons(Entry, Acc))
    end.

%% Format JavaScript function parameters, emitting `...name` for a trailing `&rest` parameter.
xar_fmt_js_params(Pnames, HasRest, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            Nm = al_car(Pnames),
            Entry = case (al_truthy(HasRest) andalso al_null(al_cdr(Pnames))) of
                true -> ("..." ++ Nm);
                false -> Nm
            end,
            xar_fmt_js_params(al_cdr(Pnames), HasRest, al_cons(Entry, Acc))
    end.

%% Format TypeScript function parameters, emitting `...name: readonly T[]` for trailing `&rest` params
%% and defaulting untyped params to `unknown`.
xar_fmt_ts_params_ex(Pnames, Ptypes, HasRest, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            Nm = al_car(Pnames),
            Ty = al_car(Ptypes),
            Et = case (Ty =:= nil orelse Ty =:= []) of
                true -> "unknown";
                false -> Ty
            end,
            IsRest = case al_truthy(HasRest) of true -> al_null(al_cdr(Pnames)); false -> nil end,
            Entry = case al_truthy(IsRest) of
                true ->
                    Arr = case (al_truthy(xar_str_contains_p(Et, "=>")) orelse
                        al_truthy(xar_str_contains_p(Et, " | ")) orelse
                        ((al_len(Et) >= 9) andalso (al_sub(Et, 0, 9) =:= "readonly "))) of
                        true -> ("readonly (" ++ Et ++ ")[]");
                        false -> ("readonly " ++ Et ++ "[]")
                    end,
                    ("..." ++ Nm ++ ": " ++ Arr);
                false -> (Nm ++ ": " ++ Et)
            end,
            xar_fmt_ts_params_ex(al_cdr(Pnames), al_cdr(Ptypes), HasRest, al_cons(Entry, Acc))
    end.

%% Format TypeScript function parameters, defaulting untyped parameters to `unknown`.
xar_fmt_ts_params(Pnames, Ptypes, Acc) ->
    xar_fmt_ts_params_ex(Pnames, Ptypes, nil, Acc).

%% Format Rust function parameters, wrapping typed `&rest` params in `Vec<T>` and defaulting untyped
%% parameters to `Val`.
xar_fmt_rust_params_ex(Pnames, Ptypes, HasRest, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            Nm = al_car(Pnames),
            Ty = al_car(Ptypes),
            IsRest = case al_truthy(HasRest) of true -> al_null(al_cdr(Pnames)); false -> nil end,
            Rt = case (Ty =:= nil orelse Ty =:= []) of
                true -> "Val";
                false -> case al_truthy(IsRest) of
                    true -> ("Vec<" ++ Ty ++ ">");
                    false -> Ty
                end
            end,
            xar_fmt_rust_params_ex(al_cdr(Pnames), al_cdr(Ptypes), HasRest, al_cons((Nm ++ ": " ++ Rt), Acc))
    end.

%% Extend a function's lexical scope with `result -> result` so `(ensures ...)` postconditions
%% reference the captured return value.
xar_make_ens_env(Env, Lang) ->
    Rmap = xar_env_rmap(Env),
    Used = xar_env_used(Env),
    Kw = xar_env_kw(Env),
    al_vec([
        al_put(Rmap, "result", "result"),
        al_put(Used, "result", true),
        Kw,
        xar_env_curmod(Env),
        xar_env_aliases(Env),
        xar_env_unqual(Env)
    ]).

%% Copy key/value entries from a map into a module-context map under a given key prefix (`__al_` or
%% `__uq_`).
xar_ctx_add_kv_loop(M, Pfx, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xar_ctx_add_kv_loop(
                M,
                Pfx,
                al_cdr(Ks),
                al_put(Acc, (Pfx ++ al_car(Ks)), maps:get(al_car(Ks), M, nil))
            )
    end.

%% Project the module, alias, and unqualified-import fields of a render environment into the flat map
%% format expected by type-context lookups.
xar_env_to_mod_ctx(Env) ->
    case (Env =:= nil orelse Env =:= []) of
        true -> #{};
        false ->
            Cm = xar_env_curmod(Env),
            Al = xar_env_aliases(Env),
            Uq = xar_env_unqual(Env),
            C0 = case (Cm =:= nil orelse Cm =:= []) of
                true -> #{};
                false -> al_put(#{}, "__curmod", Cm)
            end,
            C1 = case (Al =:= nil orelse Al =:= []) of
                true -> C0;
                false -> xar_ctx_add_kv_loop(Al, "__al_", maps:keys(Al), C0)
            end,
            case (Uq =:= nil orelse Uq =:= []) of
                true -> C1;
                false -> xar_ctx_add_kv_loop(Uq, "__uq_", maps:keys(Uq), C1)
            end
    end.

%% Register explicitly listed `:only` symbols from an `(import ...)` in the unqualified-import lookup
%% map.
xar_env_add_only(Uq, Tm, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Uq;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xar_env_add_only(
                case is_atom(al_car(Xs)) of
                    true -> al_put(Uq, string:lowercase(al_str(al_car(Xs))), Tm);
                    false -> Uq
                end,
                Tm,
                al_cdr(Xs)
            );
            false -> Uq
        end
    end.

%% Tail-recursively map a list of lowercased member names to their defining inline module.
xar_env_add_keys(Uq, Tm, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Uq;
        false -> xar_env_add_keys(al_put(Uq, al_car(Ks), Tm), Tm, al_cdr(Ks))
    end.

%% Reserve sanitized imported identifier names in the `used` set so local variables do not collide
%% with imported symbols.
xar_add_used_idents(Ks, Lang, Kw, Used) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Used;
        false ->
            xar_add_used_idents(
                al_cdr(Ks),
                Lang,
                Kw,
                al_put(Used, xar_sanitize_ident(al_car(Ks), Lang, Kw), true)
            )
    end.

%% Bind disambiguated TypeScript external `:only` imported symbols in `rmap` when hoisted aliases
%% needed a `_2` suffix to avoid colliding with another external import or inline module root.
xar_ts_bind_only_rmap(Onlys, Tm, Kw, Stbl, Rmap) ->
    case (not (is_list(Onlys) andalso Onlys =/= [])) of
        true -> Rmap;
        false ->
            S = al_car(Onlys),
            case is_atom(S) of
                true ->
                    Raw = al_str(S),
                    San = xar_sanitize_ident(Raw, "ts", Kw),
                    Chosen = case (Stbl =:= nil orelse Stbl =:= []) of
                        true -> San;
                        false -> al_map_get_or(Stbl, ("__ts_ext_only_" ++ Tm ++ ":" ++ San), San)
                    end,
                    Rm1 = case (Chosen =:= San) of
                        true -> Rmap;
                        false -> al_put(Rmap, Raw, Chosen)
                    end,
                    xar_ts_bind_only_rmap(al_cdr(Onlys), Tm, Kw, Stbl, Rm1);
                false -> xar_ts_bind_only_rmap(al_cdr(Onlys), Tm, Kw, Stbl, Rmap)
            end
    end.

%% Apply an `(import ...)` form to the lexical scope environment, updating aliases, unqualified
%% imports, disambiguated TypeScript external import bindings, and reserved `used` names.
xar_env_apply_import(Env, F, Stbl, Lang) ->
    case (not (al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F))))) of
        true -> Env;
        false ->
            Tm = string:lowercase(al_str(al_car(al_cdr(F)))),
            {values, HasAl, Alias, HasOn, Onlys} = xar_parse_import_opts(al_cdr(al_cdr(F)), nil, nil, nil, nil),
            Apfx = case al_truthy(HasAl) of
                true -> string:lowercase(al_str(Alias));
                false -> Tm
            end,
            Kw = xar_env_kw(Env),
            Al0 = xar_env_aliases(Env),
            Al1a = al_put(case (Al0 =:= nil orelse Al0 =:= []) of
    true -> #{};
    false -> Al0
end, Apfx, Tm),
            IsTsExt = ((Lang =:= "ts") andalso (not al_truthy(xar_inline_mod_p(Tm, Stbl)))),
            HasOnlyL = case al_truthy(HasOn) of
                true ->
                    case al_truthy(xar_proper_list_p(Onlys)) of
                        true ->
                            (not (Onlys =:= nil orelse Onlys =:= []));
                        false -> nil
                    end;
                false -> nil
            end,
            Al1 = case (al_truthy(IsTsExt) andalso (not al_truthy(HasOnlyL))) of
                true ->
                    WantId = case al_truthy(HasAl) of
                        true -> xar_sanitize_ident(al_str(Alias), "ts", Kw);
                        false -> xar_sanitize_ident(al_str(al_car(al_cdr(F))), "ts", Kw)
                    end,
                    Chosen = case (Stbl =:= nil orelse Stbl =:= []) of
                        true -> WantId;
                        false -> al_map_get_or(Stbl, ("__ts_ext_id_" ++ Tm ++ ":" ++ WantId), WantId)
                    end,
                    al_put(Al1a, ("__ts_alias_" ++ Apfx), Chosen);
                false -> Al1a
            end,
            Rm1 = case (al_truthy(IsTsExt) andalso al_truthy(HasOnlyL)) of
                true -> xar_ts_bind_only_rmap(Onlys, Tm, Kw, Stbl, xar_env_rmap(Env));
                false -> xar_env_rmap(Env)
            end,
            Uq0 = begin
                M = xar_env_unqual(Env),
                case (M =:= nil orelse M =:= []) of
                    true -> #{};
                    false -> M
                end
            end,
            Uq1 = case (al_truthy(HasOn) andalso al_truthy(xar_proper_list_p(Onlys))) of
                true -> xar_env_add_only(Uq0, Tm, Onlys);
                false -> case al_truthy(HasAl) of
                    true -> Uq0;
                    false -> ExpAll = case (Stbl =:= nil orelse Stbl =:= []) of
                        true -> nil;
                        false -> maps:get(("__mod_exp_all_" ++ Tm), Stbl, nil)
                    end,
                    Exps = case (Stbl =:= nil orelse Stbl =:= []) of
                        true -> nil;
                        false -> maps:get(("__mod_exps_" ++ Tm), Stbl, nil)
                    end,
                    case ((not al_truthy(ExpAll)) andalso (not (Exps =:= nil orelse Exps =:= []))) of
                        true -> xar_env_add_keys(Uq0, Tm, maps:keys(Exps));
                        false ->
                            Defs = case (Stbl =:= nil orelse Stbl =:= []) of
                                true -> nil;
                                false -> maps:get(("__mod_defs_" ++ Tm), Stbl, nil)
                            end,
                            case (Defs =:= nil orelse Defs =:= []) of
                                true -> Uq0;
                                false -> xar_env_add_keys(Uq0, Tm, maps:keys(Defs))
                            end
                    end
                end
            end,
            U1 = xar_add_used_idents(maps:keys(Uq1), Lang, Kw, xar_env_used(Env)),
            U2 = al_put(U1, xar_sanitize_ident(Apfx, Lang, Kw), true),
            al_vec([Rm1, U2, Kw, xar_env_curmod(Env), Al1, Uq1])
    end.

%% Render `(requires ...)` or `(ensures ...)` contract clauses as Python `assert` or Rust
%% `debug_assert!` statements.
xar_render_contract_asserts(Exprs, Kind, Env, Stbl, Lang, Acc) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Es = xar_render_cond(al_car(Exprs), Env, Stbl, Lang),
            Line = case (Lang =:= "py") of
                true -> ("    assert " ++ Es ++ ", \"" ++ Kind ++ "\"\n");
                false -> ("    debug_assert!(" ++ Es ++ ");\n")
            end,
            xar_render_contract_asserts(al_cdr(Exprs), Kind, Env, Stbl, Lang, al_cons(Line, Acc))
    end.

%% Format contract predicates as sanitized JSDoc `@requires` / `@ensures` tags for JS and TS.
xar_jsdoc_contract_tags(Exprs, Tag, Env, Stbl, Lang, Acc) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Es = xar_sanitize_comment(xar_render_cond(al_car(Exprs), Env, Stbl, Lang), true),
            xar_jsdoc_contract_tags(
                al_cdr(Exprs),
                Tag,
                Env,
                Stbl,
                Lang,
                al_cons(("@" ++ Tag ++ " " ++ Es), Acc)
            )
    end.

%% Assemble a single-line JSDoc `/** ... */` block combining `@param` (with a `...` rest marker on a
%% variadic tail), `@returns`, `@caps`, `@unique`, and contract tags.
xar_js_jsdoc_tags(Pnames, Ptypes, HasRet, RetTy, HasRest, ExtraTags, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true ->
            Acc1 = xar_rev_append(ExtraTags, Acc),
            Acc2 = case al_truthy(HasRet) of
                true -> al_cons(("@returns {" ++ RetTy ++ "}"), Acc1);
                false -> Acc1
            end,
            case (Acc2 =:= nil orelse Acc2 =:= []) of
                true -> "";
                false -> ("/** " ++ xar_sanitize_comment(string_join(lists:reverse(Acc2), " "), true) ++ " */\n")
            end;
        false ->
            Nm = al_car(Pnames),
            Ty = al_car(Ptypes),
            Dots = case (al_truthy(HasRest) andalso al_null(al_cdr(Pnames))) of
                true -> "...";
                false -> ""
            end,
            xar_js_jsdoc_tags(
                al_cdr(Pnames),
                al_cdr(Ptypes),
                HasRet,
                RetTy,
                HasRest,
                ExtraTags,
                case (Ty =:= nil orelse Ty =:= []) of
                    true -> Acc;
                    false -> al_cons(("@param {" ++ Dots ++ Ty ++ "} " ++ Nm), Acc)
                end
            )
    end.

%% Render `(decreases ...)` termination measures as indented comments at the top of a function body.
xar_render_decreases_comments(Decs, Env, Stbl, Lang, Acc) ->
    case (Decs =:= nil orelse Decs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Es = xar_sanitize_comment(xar_render_expr(al_car(Decs), Env, Stbl, Lang), nil),
            Pad = xar_lang_indent(Lang, 1),
            Cmt = case (Lang =:= "py") of
                true -> "# decreases: ";
                false -> "// decreases: "
            end,
            Line = (Pad ++ Cmt ++ Es ++ "\n"),
            xar_render_decreases_comments(al_cdr(Decs), Env, Stbl, Lang, al_cons(Line, Acc))
    end.

%% Render a function's static capability annotation (`!caps: ...`) as a preceding header comment for
%% Python and Rust.
xar_render_cap_comment(CapS, Lang) ->
    case ((CapS =:= nil orelse CapS =:= []) orelse (al_len(CapS) =:= 0)) of
        true -> "";
        false ->
            Cmt = case (Lang =:= "py") of
                true -> "# ";
                false -> "// "
            end,
            Clean = xar_sanitize_comment(CapS, nil),
            (Cmt ++ "!caps: " ++ Clean ++ "\n")
    end.

%% Render `!unique` ownership annotations on parameters and return types as a preceding header comment
%% for Python and Rust.
xar_render_uniq_comment(UniqNotes, Lang) ->
    case (UniqNotes =:= nil orelse UniqNotes =:= []) of
        true -> "";
        false ->
            Cmt = case (Lang =:= "py") of
                true -> "# ";
                false -> "// "
            end,
            (Cmt ++ "!unique: " ++ xar_sanitize_comment(string_join(UniqNotes, ", "), nil) ++ "\n")
    end.

%% Allocate function parameters cleanly without colliding with top-level `used` names, then merge
%% top-level `used` back for the body, keeping the parameter env's own entries (including the
%% `__xar_loc_*` shadow markers) so a parameter always masks a same-named global.
xar_bind_defun_params_keep_used(Params, IsMacro, Env0, Stbl, Lang) ->
    TopUsed = xar_env_used(Env0),
    ParamEnv0 = xar_env_with_used(Env0, #{}),
    {values, Pnames, Ptypes, HasRest, ParamReqs, UniqPs, Env1Raw} = xar_bind_typed_params_rest(Params, IsMacro, ParamEnv0, Stbl, Lang, nil, nil, nil, nil),
    Env1 = xar_env_with_used(
        Env1Raw,
        xar_merge_used_loop(Pnames, xar_merge_used_loop(xar_env_loc_marks(xar_env_used(Env1Raw)), TopUsed))
    ),
    {values, Pnames, Ptypes, HasRest, ParamReqs, UniqPs, Env1}.

%% Render a `def`/`defun`/`def-`/`defun-local`/`defmacro` form with optional generic type parameters,
%% effect parameters, gradual types, capabilities, `!unique` notes, contracts, and inline-module prefixing.
%% Extend a declaration's own type-parameter map with the enclosing scope's parameters (a
%% parameterized impl's `A`, or a trait's type variable spelled `Self`), own parameters winning.
xar_outer_tpset(Otps, Onames, Kw, Tpset) ->
    case (Otps =:= nil orelse Otps =:= []) of
        true -> Tpset;
        false ->
            Nm = al_car(Otps),
            Base = case (Tpset =:= nil orelse Tpset =:= []) of
                true -> #{};
                false -> Tpset
            end,
            xar_outer_tpset(
                al_cdr(Otps),
                Onames,
                Kw,
                case maps:is_key(Nm, Base) of
                    true -> Base;
                    false ->
                        al_put(Base, Nm, al_map_get_or(case (Onames =:= nil orelse Onames =:= []) of
                    true -> #{};
                    false -> Onames
                end, Nm, xar_pascal_ident(Nm, Kw)))
                end
            )
    end.

%% Render one definition. A symbol table carrying `__outer_tparams` (and optional `__outer_tp_names`)
%% scopes and bounds those enclosing type parameters without declaring them on this definition.
xar_render_defun_env_ex(Form, IsLocal, IsMacro, Env0, Stbl, Lang) ->
    {values, _FnSym, FnRaw, Tparams0} = xar_split_fn_hdr(al_car(al_cdr(Form))),
    {values, TparamsAll, Evars} = xar_partition_tparams(Tparams0),
    Lenvs = xar_t12_len_tparams(Form, TparamsAll),
    Tparams = xar_t12_strip_len_tps(TparamsAll, Lenvs, nil),
    Params = al_car(al_cdr(al_cdr(Form))),
    Rest = al_cdr(al_cdr(al_cdr(Form))),
    Kw = xar_env_kw(Env0),
    Cm = xar_env_curmod(Env0),
    Cmap = xar_hdr_constraints(al_car(al_cdr(Form))),
    InTraitImpl = ((not (Stbl =:= nil orelse Stbl =:= [])) andalso maps:is_key("__in_trait_impl", Stbl)),
    BaseFn0 = xar_sanitize_ident(FnRaw, Lang, Kw),
    BaseFn = case ((Lang =:= "rust") andalso (BaseFn0 =:= "_")) of
        true -> "_wild";
        false -> BaseFn0
    end,
    FnName = case ((not (Cm =:= nil orelse Cm =:= [])) andalso al_truthy(xar_str_eq2(Lang, "py", "js"))) of
        true -> xar_fix_ident_head((xar_mod_flat_pfx(Cm, Lang, Kw) ++ "__" ++ BaseFn), Kw);
        false -> BaseFn
    end,
    ModCtx = xar_env_to_mod_ctx(Env0),
    {values, Tvars, Tpset0} = xar_disambig_tparams(Tparams, Kw, nil),
    Outer = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get("__outer_tparams", Stbl, nil)
    end,
    Otps = xar_tparam_strs(Outer, nil),
    Onames = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get("__outer_tp_names", Stbl, nil)
    end,
    Tpset = xar_t12_tpset_with_lens(xar_outer_tpset(Otps, Onames, Kw, Tpset0), Lenvs),
    StblIn = case (Outer =:= nil orelse Outer =:= []) of
        true -> Stbl;
        false -> maps:remove("__outer_tp_names", maps:remove("__outer_tparams", Stbl))
    end,
    Evset = case (Evars =:= nil orelse Evars =:= []) of
        true -> nil;
        false -> xar_tparam_strs_to_set(Evars, #{})
    end,
    Bounds = xar_tparam_bounds(Tparams, Cmap, nil),
    HasBounds = xar_any_bounds_p(Bounds),
    AllTps = xar_append_fast(Otps, Tparams),
    AllBounds = xar_tparam_bounds(AllTps, xar_hdr_constraints_loop(Outer, Cmap), nil),
    HasAllBounds = xar_any_bounds_p(AllBounds),
    Bnote = case al_truthy(HasBounds) of
        true -> xar_bounds_note_in(Tvars, Bounds, Env0, Stbl, Kw, Lang, nil);
        false -> ""
    end,
    StblTp0 = xar_stbl_with_evset(xar_stbl_with_tpset(StblIn, Tpset), Evset),
    StblTp1 = case al_truthy(HasAllBounds) of
        true -> xar_stbl_with_bounds_in(StblTp0, Env0, AllTps, AllBounds, Tpset);
        false -> StblTp0
    end,
    StblTp2 = xar_t18_rust_fn_types(Lang, Rest, HasAllBounds, StblTp1, Params),
    TgenPy0 = xar_py_tgen(Tvars, Bounds, Env0, Stbl, Kw, nil),
    TgenTs0 = xar_br_tgen(Tvars, Bounds, Env0, Stbl, Kw, "ts", nil),
    TgenRs = xar_br_tgen(Tvars, Bounds, Env0, Stbl, Kw, "rust", nil),
    ReqCmt = case (al_truthy(HasBounds) andalso (Lang =:= "py") andalso al_truthy(xar_multi_bound_p(Bounds))) of
        true -> ("# requires: " ++ xar_sanitize_comment(Bnote, true) ++ "\n");
        false -> ""
    end,
    TmplAcc0 = case (Tvars =:= nil orelse Tvars =:= []) of
        true -> nil;
        false ->
            Base = [("@template " ++ string_join(Tvars, ", "))],
            case (al_len(Bnote) > 0) of
                true -> xar_append_fast(Base, [("@requires " ++ xar_sanitize_comment(Bnote, true))]);
                false -> Base
            end
    end,
    {values, TgenPy, TgenTs, WPs, WDocs, RsWhere, StblTp} = xar_t15_pjtr_defun_where(
        al_car(al_cdr(Form)),
        Params,
        Env0,
        StblTp2,
        Lang,
        Kw,
        TgenPy0,
        TgenTs0,
        Tpset
    ),
    TgenBr = case (Lang =:= "rust") of
        true -> TgenRs;
        false -> TgenTs
    end,
    TmplAcc = xar_append_fast(TmplAcc0, WDocs),
    {values, HasRet, RawRet, HasCap, CapSpec, Reqs0, Ens0, Decs, Body} = xar_split_defun_parts_ev(Rest, Evset),
    {values, RetTyExpr, HasRpred, Rpred} = case al_truthy(HasRet) of
        true -> xar_split_ret_refinement_tp(RawRet, StblTp, Tpset, ModCtx);
        false -> {values, nil, nil, nil}
    end,
    {values, Pnames, Ptypes, HasRest, ParamReqs, UniqPs, Env1} = xar_bind_defun_params_keep_used(Params, IsMacro, Env0, StblTp, Lang),
    Reqs = xar_append_fast(ParamReqs, Reqs0),
    Ens = case al_truthy(HasRpred) of
        true -> al_cons(Rpred, Ens0);
        false -> Ens0
    end,
    RetTy = case al_truthy(HasRet) of
        true -> xar_render_type_in(RetTyExpr, Lang, Kw, Env1, StblTp);
        false -> nil
    end,
    UniqAll = case (al_truthy(HasRet) andalso al_truthy(xar_ty_is_unique_p(RetTyExpr))) of
        true -> xar_append_fast(UniqPs, [("-> " ++ al_str(RetTyExpr))]);
        false -> UniqPs
    end,
    CapS = case al_truthy(HasCap) of
        true -> xar_fmt_cap_spec(CapSpec);
        false -> case (not (Evars =:= nil orelse Evars =:= [])) of
            true -> string_join(Evars, " ");
            false -> nil
        end
    end,
    CapTag = case (CapS =:= nil orelse CapS =:= []) of
        true -> nil;
        false -> [("@caps " ++ xar_sanitize_comment(CapS, true))]
    end,
    UniqTag = case (UniqAll =:= nil orelse UniqAll =:= []) of
        true -> nil;
        false -> [("@unique " ++ xar_sanitize_comment(string_join(UniqAll, ", "), true))]
    end,
    EnsEnv = xar_make_ens_env(Env1, Lang),
    DecS = xar_render_decreases_comments(Decs, Env1, StblTp, Lang, nil),
    Pstr0 = case (Lang =:= "py") of
        true -> xar_fmt_py_params_ex(Pnames, Ptypes, HasRest, nil);
        false -> case (Lang =:= "ts") of
            true -> xar_fmt_ts_params_ex(Pnames, Ptypes, HasRest, nil);
            false -> case (Lang =:= "rust") of
                true -> xar_fmt_rust_params_ex(Pnames, Ptypes, HasRest, nil);
                false -> xar_fmt_js_params(Pnames, HasRest, nil)
            end
        end
    end,
    Pstr = xar_t15_pjtr_prepend_params(WPs, Pstr0),
    LocCmt = case al_truthy(InTraitImpl) of
        true -> "";
        false -> case al_truthy(IsMacro) of
            true -> case (Lang =:= "py") of
                true -> "# macro\n";
                false -> "// macro\n"
            end;
            false -> case al_truthy(IsLocal) of
                true -> case (Lang =:= "py") of
                    true -> "# local\n";
                    false -> "// local\n"
                end;
                false -> ""
            end
        end
    end,
    case (Lang =:= "py") of
        true -> CapCmt = xar_render_cap_comment(CapS, "py"),
        UniqCmt = xar_render_uniq_comment(UniqAll, "py"),
        RetAnn = case al_truthy(HasRet) of
            true -> (" -> " ++ RetTy);
            false -> ""
        end,
        ReqS = xar_render_contract_asserts(Reqs, "requires", Env1, StblTp, "py", nil),
        Bstr = case (Ens =:= nil orelse Ens =:= []) of
            true -> xar_render_stmts(Body, "ret", 1, Env1, StblTp, "py", nil);
            false -> (xar_render_stmts(Body, "result", 1, Env1, StblTp, "py", nil) ++ xar_render_contract_asserts(Ens, "ensures", EnsEnv, StblTp, "py", nil) ++ "    return result\n")
        end,
        (LocCmt ++ ReqCmt ++ CapCmt ++ UniqCmt ++ "def " ++ FnName ++ TgenPy ++ "(" ++ Pstr ++ ")" ++ RetAnn ++ ":\n" ++ DecS ++ ReqS ++ Bstr ++ "\n");
        false -> case (Lang =:= "js") of
            true -> Ctags = xar_append_fast(
                CapTag,
                xar_append_fast(
                    UniqTag,
                    xar_append_fast(
                        xar_jsdoc_contract_tags(Reqs, "requires", Env1, StblTp, "js", nil),
                        xar_jsdoc_contract_tags(Ens, "ensures", EnsEnv, StblTp, "js", nil)
                    )
                )
            ),
            Jsdoc = xar_js_jsdoc_tags(Pnames, Ptypes, HasRet, RetTy, HasRest, Ctags, TmplAcc),
            Bstr_1 = xar_render_stmts(Body, "ret", 1, Env1, StblTp, Lang, nil),
            (LocCmt ++ Jsdoc ++ "function " ++ FnName ++ "(" ++ Pstr ++ ") {\n" ++ DecS ++ Bstr_1 ++ "}\n\n");
            false -> case (Lang =:= "ts") of
                true -> Exp2 = case (al_truthy(IsLocal) orelse al_truthy(InTraitImpl)) of
                    true -> "";
                    false -> "export "
                end,
                RetAnn_1 = case al_truthy(HasRet) of
                    true -> RetTy;
                    false -> "unknown"
                end,
                Ctags_1 = xar_append_fast(
                    CapTag,
                    xar_append_fast(
                        UniqTag,
                        xar_append_fast(
                            xar_jsdoc_contract_tags(Reqs, "requires", Env1, StblTp, "ts", nil),
                            xar_jsdoc_contract_tags(Ens, "ensures", EnsEnv, StblTp, "ts", nil)
                        )
                    )
                ),
                Jsdoc_1 = case (Ctags_1 =:= nil orelse Ctags_1 =:= []) of
                    true -> "";
                    false -> ("/** " ++ xar_sanitize_comment(string_join(Ctags_1, " "), true) ++ " */\n")
                end,
                Bstr_2 = xar_render_stmts(Body, "ret", 1, Env1, StblTp, Lang, nil),
                (LocCmt ++ Jsdoc_1 ++ Exp2 ++ "function " ++ FnName ++ TgenBr ++ "(" ++ Pstr ++ "): " ++ RetAnn_1 ++ " {\n" ++ DecS ++ Bstr_2 ++ "}\n\n");
                false -> StblRs = xar_t21_rust_bor_vars(Params, StblTp),
                CapCmt_1 = xar_render_cap_comment(CapS, "rust"),
                UniqCmt_1 = xar_render_uniq_comment(UniqAll, "rust"),
                Pub = case (al_truthy(IsLocal) orelse al_truthy(InTraitImpl)) of
                    true -> "";
                    false -> "pub "
                end,
                RetAnn_2 = case al_truthy(HasRet) of
                    true -> RetTy;
                    false -> "Val"
                end,
                ReqS_1 = xar_render_contract_asserts(Reqs, "requires", Env1, StblRs, "rust", nil),
                Bstr_3 = case (Ens =:= nil orelse Ens =:= []) of
                    true -> xar_render_stmts(Body, "ret", 1, Env1, StblRs, "rust", nil);
                    false ->
                        ResBind = case al_null(al_cdr(Body)) of
                            true -> ("    let result = " ++ xar_indent_cont(xar_render_expr(al_car(Body), Env1, StblRs, "rust"), "    ") ++ ";\n");
                            false -> ("    let result = {\n" ++ xar_render_stmts(Body, "ret", 2, Env1, StblRs, "rust", nil) ++ "    };\n")
                        end,
                        (ResBind ++ xar_render_contract_asserts(Ens, "ensures", EnsEnv, StblRs, "rust", nil) ++ "    result\n")
                end,
                (LocCmt ++ ReqCmt ++ CapCmt_1 ++ UniqCmt_1 ++ Pub ++ "fn " ++ FnName ++ TgenBr ++ "(" ++ Pstr ++ ") -> " ++ RetAnn_2 ++ RsWhere ++ " {\n" ++ DecS ++ ReqS_1 ++ Bstr_3 ++ "}\n\n")
            end
        end
    end.

%% Render a `def`/`defun`/`def-`/`defun-local` form with optional generic type parameters, gradual
%% types, capabilities, `!unique` notes, contracts, and inline-module prefixing.
xar_render_defun_env(Form, IsLocal, Env0, Stbl, Lang) ->
    xar_render_defun_env_ex(Form, IsLocal, nil, Env0, Stbl, Lang).

%% Sanitize struct/variant field names and render their optional gradual types within the active
%% scope.
xar_prep_struct_fields_in(Fields, Env, Stbl, Lang, Kw, AccN, AccT) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> {values, lists:reverse(AccN), lists:reverse(AccT)};
        false ->
            {values, Fsym, HasTy, Ty} = xar_split_typed_item(al_car(Fields)),
            Fnm = xar_sanitize_ident(al_str(Fsym), Lang, Kw),
            Fty = case al_truthy(HasTy) of
                true -> xar_render_type_in(Ty, Lang, Kw, Env, Stbl);
                false -> nil
            end,
            xar_prep_struct_fields_in(
                al_cdr(Fields),
                Env,
                Stbl,
                Lang,
                Kw,
                al_cons(Fnm, AccN),
                al_cons(Fty, AccT)
            )
    end.

%% Convert generic type-parameter names into keyword-safe PascalCase identifiers (e.g. `a` -> `A`).
xar_pascal_tparams(Tparams, Kw, Acc) ->
    case (Tparams =:= nil orelse Tparams =:= []) of
        true -> lists:reverse(Acc);
        false -> xar_pascal_tparams(al_cdr(Tparams), Kw, al_cons(xar_pascal_ident(al_car(Tparams), Kw), Acc))
    end.

%% Render a `struct`/`defstruct` declaration as a frozen Python dataclass, frozen JS class, TS
%% interface, or Rust struct plus its `make_*` constructor.
xar_render_defstruct_env(Form, Env, Stbl, Lang) ->
    {values, _Ssym, SnameRaw, Tparams} = xar_split_type_hdr(al_car(al_cdr(Form))),
    Kw = xar_env_kw(Env),
    Cname = xar_lookup_pascal_in(SnameRaw, Env, Stbl, Kw, Lang),
    {values, Tvars, Tpset} = xar_disambig_tparams(Tparams, Kw, nil),
    StblTp = xar_stbl_rust_dyn(xar_stbl_with_hdr_params(Stbl, Tpset, Tparams), Lang),
    TgenPy = case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false -> ("(Generic[" ++ string_join(Tvars, ", ") ++ "])")
    end,
    TgenBr = case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false -> ("<" ++ string_join(Tvars, ", ") ++ ">")
    end,
    Fields = xar_struct_fields_ctx(
        Form,
        StblTp,
        case (Tpset =:= nil orelse Tpset =:= []) of
            true -> #{};
            false -> Tpset
        end,
        xar_env_to_mod_ctx(Env)
    ),
    {values, Fnames, Ftypes} = xar_prep_struct_fields_in(Fields, Env, StblTp, Lang, Kw, nil, nil),
    case (Lang =:= "py") of
        true -> Flines = case (Fnames =:= nil orelse Fnames =:= []) of
            true -> "    pass\n";
            false -> xar_pjtr_m_fmt_fields(Fnames, Ftypes, "object", "    ", "\n", "", nil)
        end,
        ("@dataclass(frozen=True)\nclass " ++ Cname ++ TgenPy ++ ":\n" ++ Flines ++ "\n");
        false -> case (Lang =:= "js") of
            true -> Tmpl = case (Tvars =:= nil orelse Tvars =:= []) of
                true -> "";
                false -> ("/** @template " ++ string_join(Tvars, ", ") ++ " */\n")
            end,
            Args = string_join(Fnames, ", "),
            Assigns = xar_js_struct_assigns(Fnames, nil),
            (Tmpl ++ "class " ++ Cname ++ " {\n  constructor(" ++ Args ++ ") {\n" ++ Assigns ++ "    Object.freeze(this);\n  }\n}\n\n");
            false -> case (Lang =:= "ts") of
                true -> Flines_1 = xar_pjtr_m_fmt_fields(Fnames, Ftypes, "unknown", "  readonly ", ";\n", "", nil),
                ("export interface " ++ Cname ++ TgenBr ++ " {\n" ++ Flines_1 ++ "}\n\n");
                false -> Flines_2 = xar_pjtr_m_fmt_fields(Fnames, Ftypes, "Val", "    pub ", ",\n", "", nil),
                (xar_t18b_rust_struct_derive(Form, Env, Stbl) ++ "pub struct " ++ Cname ++ TgenBr ++ " {\n" ++ Flines_2 ++ "}\n\n" ++ xar_rust_struct_ctor(SnameRaw, Cname, TgenBr, Fnames, Ftypes, Env, Kw))
            end
        end
    end.

%% Emit the Rust `make_*` struct constructor (the counterpart of the Go and Erlang ones) so rendered
%% `(make-X ...)` calls resolve, skipping it when the program defines that function itself.
xar_rust_struct_ctor(SnameRaw, Cname, Tgen, Fnames, Ftypes, Env, Kw) ->
    MakeRaw = ("make-" ++ SnameRaw),
    case (not al_null(maps:get(MakeRaw, xar_env_rmap(Env), nil))) of
        true -> "";
        false ->
            ("pub fn " ++ xar_sanitize_ident(MakeRaw, "rust", Kw) ++ Tgen ++ "(" ++ xar_pjtr_m_fmt_fields(Fnames, Ftypes, "Val", "", "", ", ", nil) ++ ") -> " ++ Cname ++ Tgen ++ " {\n" ++ "    " ++ Cname ++ " {" ++ case (Fnames =:= nil orelse Fnames =:= []) of
    true -> "";
    false -> (" " ++ string_join(Fnames, ", ") ++ " ")
end ++ "}\n}\n\n")
    end.

%% Scoped symbol table and rendered spelling of a trait's type variable: inside a Rust trait it is
%% `Self`, every other target binds it to a PascalCase type parameter. Keep top-level `(fn ...)`
%% parameters as `impl Fn(...)` in Rust so trait declarations match their `impl` blocks.
xar_trait_tp_stbl(Tyvar, Lang, Kw, Stbl) ->
    case (Tyvar =:= "") of
        true -> {values, Stbl, ""};
        false ->
            Tv = case (Lang =:= "rust") of
                true -> "Self";
                false -> xar_pascal_ident(Tyvar, Kw)
            end,
            {values, xar_stbl_with_tpset(Stbl, al_put(#{}, Tyvar, Tv)), Tv}
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_equal(A, B) -> A =:= B.

al_vec(Xs) -> {al_vec, Xs}.

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    case K >= 0 andalso K < Len of
        true -> lists:nth(K + 1, L);
        false -> D
    end;
al_vec_get_or(_, _, _) -> erlang:error(badarg).

al_list_head_or(nil, D) -> D;
al_list_head_or([], D) -> D;
al_list_head_or([H | _], _) -> H;
al_list_head_or(_, _) -> erlang:error(badarg).

al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);
al_put({al_vec, L}, I, V) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    {Prefix, [_ | Suffix]} = lists:split(K, L),
    {al_vec, Prefix ++ [V | Suffix]}.

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};
al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

al_f64_trunc(X) when X == 0.0 -> X;
al_f64_trunc(X) when X < 0.0 -> math:ceil(X);
al_f64_trunc(X) -> math:floor(X).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

