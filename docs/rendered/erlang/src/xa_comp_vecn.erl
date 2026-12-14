% [Alien pure view (erlang) | 77 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_vecn_packed_kind_p/1, xa_vecn_max_len/0, xa_vecn_len_ok_p/1, xa_vecn_packed_elem/1, xa_vecn_desc_pfx/1, xa_vecn_desc/2, xa_typ_vecn_kind/1, xa_typ_is_vecn_p/1, xa_vecn_desc_suffix/1, xa_typ_vecn_len/1, xa_vecn_sym_mark/0, xa_vecn_sym_suffix/1, xa_vecn_sym_suffix_p/1, xa_vecn_desc_sym_name/1, xa_vecn_len_sym_name/1, xa_vecn_len_sym_p/1, xa_vecn_len_arg_p/1, xa_vecn_len_declared_p/5, xa_vecn_len_arg_ok_p/5, xa_vecn_norm_len/6, xa_vecn_int_lit_p/1, xa_vecn_parse/1, xa_vecn_check_len/2, xa_vecn_roles_push/2, xa_vecn_roles_push_args/2, xa_vecn_roles_loop/4, xa_vecn_roles_clash/2, xa_vecn_sig_param_types/2, xa_vecn_sig_ret_types/2, xa_vecn_chk_sig_roles/2, xa_gtyp_vn_p/1, xa_gtyp_mk_vn/3, xa_gtyp_mk_vn_k/4, xa_gtyp_vn_inferred_p/1, xa_vecn_len_var_p/1, xa_vecn_len_rigid_p/1, xa_vecn_deref_len/2, xa_vecn_fmt_len/2, xa_vecn_resolve_len/2, xa_vecn_bind_len/3, xa_vecn_unify_len/3, xa_vecn_len_mismatch_msg/3, xa_vecn_arg_len_note/3, xa_gtyp_unify_vn/5, xa_gtyp_vec_lit_len/1, xa_gtyp_vecn_decl_idx/2, xa_gtyp_chk_vecn_idx/4, xa_gtyp_packed_bi_kind/2, xa_gtyp_packed_kind_or_nil/1, xa_gtyp_packed_fromlist_kind/2, xa_gtyp_packed_keeplen_kind/2, xa_gtyp_packed_bi_p/2, xa_gtyp_eval_packed_vecn/7, xa_gtyp_eval_vec_make/5, xa_gtyp_eval_packed_vecn_ext/7, xa_vecn_fresh_len/4, xa_vecn_raw_len/4, xa_vecn_guard_and_len/3, xa_vecn_ptype_sym/1, xa_vecn_len_eq_guard/2, xa_vecn_ptype_opt_p/1, xa_vecn_peers_any_opt_p/2, xa_vecn_len_pair_guard/4, xa_vecn_conj_list/1, xa_vecn_len_conj/4, xa_vecn_len_guard_of/3, xa_vecn_len_guard_opt/3, xa_vecn_occs_of/2, xa_vecn_prefix_occs/3, xa_vecn_occ_peers/4, xa_vecn_occs_guards/3, xa_vecn_param_len_guard/4, xa_vecn_join_guard/2, xa_vecn_cw_drop_types/3, xa_vecn_ret_len_guard/4, xa_vecn_wrap_ret_len/4, xa_vecn_wrap_ret_guards/6]).

%% Recognizes the five packed length-indexed vector constructors, whose element type is fixed by the kind
%% itself so `(f64-vec N)` takes only the compile-time length.
xa_vecn_packed_kind_p(S) ->
    ((S =:= "f64-vec") orelse
        (S =:= "i64-vec") orelse
        (S =:= "f32-vec") orelse
        (S =:= "i32-vec") orelse
        (S =:= "u8-vec")).

%% Upper bound on a compile-time vector length index; it keeps `(vec T N)` lengths inside the fixnum range
%% every static length computation (index bounds, descriptor strings) assumes.
xa_vecn_max_len() ->
    1048576.

%% Tests whether `n` is a usable compile-time vector length literal (a non-negative fixnum within the budget).
xa_vecn_len_ok_p(N) ->
    (is_number(N) andalso al_null(is_float(N)) andalso (N >= 0) andalso (N =< xa_vecn_max_len())).

%% Element type term of a packed length-indexed vector kind (`f64`-valued vs `i64`-valued lanes).
xa_vecn_packed_elem(Kind) ->
    case ((Kind =:= "f64-vec") orelse (Kind =:= "f32-vec")) of
        true -> "f64";
        false -> "i64"
    end.

%% Runtime descriptor prefix of a length-indexed vector kind, the locked `xa-norm-type` contract shared with
%% the AIR lowering and evaluator guards (`(f64-vec 16)` -> `"f64vn:16"`).
xa_vecn_desc_pfx(Kind) ->
    case (Kind =:= "vec") of
        true -> "vecn:";
        false -> case (Kind =:= "f64-vec") of
            true -> "f64vn:";
            false -> case (Kind =:= "i64-vec") of
                true -> "i64vn:";
                false -> case (Kind =:= "f32-vec") of
                    true -> "f32vn:";
                    false -> case (Kind =:= "i32-vec") of
                        true -> "i32vn:";
                        false -> "u8vn:"
                    end
                end
            end
        end
    end.

%% Builds the runtime descriptor string of a length-indexed vector type. A literal length prints as its
%% decimal count and a Wave-T12 symbolic length as the `"#name"` suffix `xa-vecn-sym-suffix` produced.
xa_vecn_desc(Kind, N) ->
    (xa_vecn_desc_pfx(Kind) ++ al_str(N)).

%% Recovers the vector kind of a length-indexed runtime descriptor string, or `nil` for any other type code.
xa_typ_vecn_kind(Tp) ->
    case (al_null(is_list(Tp)) orelse (al_len(Tp) < 6)) of
        true -> nil;
        false -> case (al_sub(Tp, 0, 5) =:= "vecn:") of
            true -> "vec";
            false -> case (al_sub(Tp, 0, 6) =:= "f64vn:") of
                true -> "f64-vec";
                false -> case (al_sub(Tp, 0, 6) =:= "i64vn:") of
                    true -> "i64-vec";
                    false -> case (al_sub(Tp, 0, 6) =:= "f32vn:") of
                        true -> "f32-vec";
                        false -> case (al_sub(Tp, 0, 6) =:= "i32vn:") of
                            true -> "i32-vec";
                            false -> case (al_sub(Tp, 0, 5) =:= "u8vn:") of
                                true -> "u8-vec";
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Tests whether a runtime descriptor string is length-indexed.
xa_typ_is_vecn_p(Tp) ->
    (not al_null(xa_typ_vecn_kind(Tp))).

%% Length suffix of a length-indexed runtime descriptor string (the text after the kind prefix), or `nil`.
xa_vecn_desc_suffix(Tp) ->
    K = xa_typ_vecn_kind(Tp),
    case (K =:= nil orelse K =:= []) of
        true -> nil;
        false -> al_sub(Tp, al_len(xa_vecn_desc_pfx(K)), al_len(Tp))
    end.

%% Parses the LITERAL declared length out of a length-indexed runtime descriptor string. A Wave-T12
%% symbolic length has no statically known count, so it reads as `nil` rather than a bogus zero.
xa_typ_vecn_len(Tp) ->
    Suf = xa_vecn_desc_suffix(Tp),
    case (Suf =:= nil orelse Suf =:= []) of
        true -> nil;
        false -> case al_truthy(xa_vecn_sym_suffix_p(Suf)) of
            true -> nil;
            false -> xa_parse_uint_str(Suf, 0, 0)
        end
    end.

%% Byte code of the marker that opens a symbolic length suffix, chosen because `#` can never begin the
%% decimal count a Wave-T9B literal descriptor carries.
xa_vecn_sym_mark() ->
    35.

%% Encodes a declared length parameter name as the descriptor suffix `"#name"`.
xa_vecn_sym_suffix(Nm) ->
    ("#" ++ Nm).

%% Tests whether a descriptor length suffix names a generic parameter rather than a literal count.
xa_vecn_sym_suffix_p(Suf) ->
    (is_list(Suf) andalso (al_len(Suf) > 1) andalso (al_at(Suf, 0) =:= xa_vecn_sym_mark())).

%% Name of the symbolic length carried by a runtime descriptor string, or `nil` when its length is literal
%% or the string is not a length-indexed descriptor at all.
xa_vecn_desc_sym_name(Tp) ->
    Suf = xa_vecn_desc_suffix(Tp),
    case (al_truthy(xa_vecn_sym_suffix_p(Suf)) andalso (not al_truthy(xa_vlin_desc_suffix_p(Suf)))) of
        true -> al_sub(Suf, 1, al_len(Suf));
        false -> nil
    end.

%% Lowercased name of a symbolic length type argument, or `nil` when the argument cannot name one: an
%% effect token, a reserved built-in type name and a numeric type name all stay out of the length slot.
xa_vecn_len_sym_name(X) ->
    case al_null(is_atom(X)) of
        true -> nil;
        false ->
            S = string:lowercase(al_str(X)),
            case (al_len(S) =:= 0) of
                true -> nil;
                false -> case (al_at(S, 0) =:= 33) of
                    true -> nil;
                    false -> case al_truthy(xa_builtin_type_name_p(S)) of
                        true -> nil;
                        false -> case al_truthy(xa_numeric_type_name_p(S)) of
                            true -> nil;
                            false -> S
                        end
                    end
                end
            end
    end.

%% Tests whether a parsed length argument is a symbolic parameter rather than an integer literal.
xa_vecn_len_sym_p(X) ->
    (not al_null(xa_vecn_len_sym_name(X))).

%% Tests whether a type argument may sit in a vector length slot at all, the shape test `xa-vecn-parse`
%% applies before any declaration lookup: an integer literal, or a plausible parameter name.
xa_vecn_len_arg_p(X) ->
    case (is_list(X) andalso X =/= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_vecn_int_lit_p(X) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_vecn_len_sym_p(X)
            end
    end.

%% Reports whether a symbolic length name is declared, by the enclosing header's own type parameters or
%% (where the caller admits them) by any generic declaration in scope.
xa_vecn_len_declared_p(Nm, Stbl, Isstypes, Tpset, AllowAlltp) ->
    (((not (Tpset =:= nil orelse Tpset =:= [])) andalso (not al_null(xa_sb_has_p(Nm, Tpset)))) orelse
        ((not (AllowAlltp =:= nil orelse AllowAlltp =:= [])) andalso
            (not al_null(xa_all_tparams_has_p(Nm, Stbl, Isstypes))))).

%% Acceptance test for a length argument in the syntactic type-expression validator: a literal inside the
%% budget, or a symbolic name the enclosing signature declared.
xa_vecn_len_arg_ok_p(Raw, Stbl, Isstypes, Tpset, AllowAlltp) ->
    Nm = xa_vecn_len_sym_name(Raw),
    case (is_list(Raw) andalso Raw =/= []) of
        true -> (not al_null(xa_vlin_norm_len(Raw, [vec, Raw], Stbl, Isstypes, Tpset, AllowAlltp)));
        false -> case (Nm =:= nil orelse Nm =:= []) of
            true -> xa_vecn_len_ok_p(Raw);
            false -> xa_vecn_len_declared_p(Nm, Stbl, Isstypes, Tpset, AllowAlltp)
        end
    end.

%% Validated length of a parsed length-indexed vector type: a literal stays its own count and a declared
%% parameter becomes its `"#name"` suffix. An undeclared name is the Wave-T12 compile-time rejection, named
%% so the fix (adding it to the generic header) is obvious.
xa_vecn_norm_len(Pr, Typ, Stbl, Isstypes, Tpset, AllowAlltp) ->
    Nm = xa_vecn_len_sym_name(al_nth(2, Pr)),
    case al_pairp(al_nth(2, Pr)) of
        true -> xa_vlin_norm_len(al_nth(2, Pr), Typ, Stbl, Isstypes, Tpset, AllowAlltp);
        false -> case (Nm =:= nil orelse Nm =:= []) of
            true -> xa_vecn_check_len(Pr, Typ);
            false -> case al_truthy(xa_vecn_len_declared_p(Nm, Stbl, Isstypes, Tpset, AllowAlltp)) of
                true -> xa_vecn_sym_suffix(Nm);
                false -> error(("Type error: undeclared length parameter " ++ (al_str(al_nth(2, Pr)) ++ (" in " ++ (format_sexp(Typ) ++ "; declare it in the generic header, as (def (f N) ((v (f64-vec N))) ...)")))))
            end
        end
    end.

%% Tests whether a type argument is an integer literal, the only shape that turns `(vec T x)` into a
%% length-indexed vector instead of the historical wrong-arity diagnostic.
xa_vecn_int_lit_p(N) ->
    (is_number(N) andalso al_null(is_float(N))).

%% Recognizes a length-indexed vector type expression (`(vec T N)`, `(!vec T N)`, `(f64-vec N)`, `(!u8-vec N)`),
%% returning `(kind elem-raw raw-N)` with the length argument still unvalidated, else `nil`. `raw-N` is an
%% integer literal or, since Wave-T12, a symbolic length parameter name.
xa_vecn_parse(Typ) ->
    case (al_null((is_list(Typ) andalso Typ =/= [])) orelse
        al_null(is_atom(al_car(Typ))) orelse
        al_null(xa_asm_proper_list_p(Typ))) of
        true -> nil;
        false ->
            Raw = string:lowercase(al_str(al_car(Typ))),
            Kind = case ((al_len(Raw) > 1) andalso ((al_at(Raw, 0) =:= 33) orelse al_truthy(xa_bor_head_p(Raw)))) of
                true -> al_sub(Raw, 1, al_len(Raw));
                false -> Raw
            end,
            Args = al_cdr(Typ),
            Argc = xa_list_len(Args),
            case ((Kind =:= "vec") andalso (Argc =:= 2) andalso al_truthy(xa_vecn_len_arg_p(al_nth(1, Args)))) of
                true -> [Kind, al_nth(0, Args), al_nth(1, Args)];
                false -> case (al_truthy(xa_vecn_packed_kind_p(Kind)) andalso
                    (Argc =:= 1) andalso
                    al_truthy(xa_vecn_len_arg_p(al_nth(0, Args)))) of
                    true -> [Kind, nil, al_nth(0, Args)];
                    false -> nil
                end
            end
    end.

%% Validates the length argument of a parsed length-indexed vector type, raising a compile-time error for a
%% negative or over-budget `N`.
xa_vecn_check_len(Pr, Typ) ->
    N = al_nth(2, Pr),
    case al_truthy(xa_vecn_len_ok_p(N)) of
        true -> N;
        false -> error(("Type error: " ++ (al_nth(0, Pr) ++ (" length must be a non-negative integer literal <= 1048576, got " ++ al_str(al_nth(2, Pr))))))
    end.

%% Pushes the type arguments of one type expression onto the role-scan worklist, tagging the length slot of
%% a length-indexed vector so one walk separates length names from value-type names. A `(fn ...)` type's
%% first argument is a LIST OF TYPES rather than a constructor application, so its elements are pushed one
%% by one; any other headless list is pushed element-wise for the same reason.
xa_vecn_roles_push(Typ, Rem) ->
    Pr = xa_vecn_parse(Typ),
    case (not (Pr =:= nil orelse Pr =:= [])) of
        true -> L = al_nth(2, Pr),
        Rem1 = case (is_list(L) andalso L =/= []) of
            true -> xa_vlin_role_items(al_nth(1, xa_vlin_parse_data(L, nil)), Rem);
            false -> al_cons(al_cons(L, true), Rem)
        end,
        case al_null(al_nth(1, Pr)) of
            true -> Rem1;
            false -> al_cons([al_nth(1, Pr)], Rem1)
        end;
        false -> case al_null(case (is_list(Typ) andalso Typ =/= []) of true -> xa_asm_proper_list_p(Typ); false -> nil end) of
            true -> Rem;
            false -> case al_truthy(xa_rec_type_p(Typ)) of
                true -> xa_rec_roles_push(al_cdr(Typ), Rem);
                false -> case (is_atom(al_car(Typ)) andalso
                    (string:lowercase(al_str(al_car(Typ))) =:= "fn") andalso
                    al_pairp(al_cdr(Typ))) of
                    true -> xa_vecn_roles_push_args(xa_nth_safe(1, Typ), xa_vecn_roles_push_args(al_cdr(al_cdr(Typ)), Rem));
                    false -> case is_atom(al_car(Typ)) of
                        true -> xa_vecn_roles_push_args(al_cdr(Typ), Rem);
                        false -> xa_vecn_roles_push_args(Typ, Rem)
                    end
                end
            end
        end
    end.

%% Pushes a list of type arguments onto the role-scan worklist, all in value-type position.
xa_vecn_roles_push_args(Xs, Rem) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Rem;
        false -> xa_vecn_roles_push_args(al_cdr(Xs), al_cons([al_car(Xs)], Rem))
    end.

%% Explicit-stack walk over a signature's type expressions collecting, into two sets, the declared parameter
%% names used as vector lengths and those used as ordinary value types. Returns `(lens . vals)`.
xa_vecn_roles_loop(Stk, Tpset, Lens, Vals) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(Lens, Vals);
        false ->
            It = al_car(Stk),
            Typ = al_car(It),
            Islen = al_cdr(It),
            Rem = al_cdr(Stk),
            case ((Islen =:= row) andalso is_atom(Typ)) of
                true -> S = string:lowercase(al_str(Typ)),
                xa_vecn_roles_loop(
                    Rem,
                    Tpset,
                    case al_truthy(xa_sb_has_p(S, Tpset)) of
                        true -> xa_avl_put((" row:" ++ S), true, Lens);
                        false -> Lens
                    end,
                    Vals
                );
                false -> case (al_truthy(Islen) andalso is_atom(Typ)) of
                    true -> Nm = xa_vecn_len_sym_name(Typ),
                    case ((not (Nm =:= nil orelse Nm =:= [])) andalso (not al_null(xa_sb_has_p(Nm, Tpset)))) of
                        true -> xa_vecn_roles_loop(Rem, Tpset, xa_avl_put(Nm, true, Lens), Vals);
                        false -> xa_vecn_roles_loop(Rem, Tpset, Lens, Vals)
                    end;
                    false -> case is_atom(Typ) of
                        true -> S_1 = string:lowercase(al_str(Typ)),
                        case (not al_null(xa_sb_has_p(S_1, Tpset))) of
                            true -> xa_vecn_roles_loop(Rem, Tpset, Lens, xa_avl_put(S_1, true, Vals));
                            false -> xa_vecn_roles_loop(Rem, Tpset, Lens, Vals)
                        end;
                        false -> case ((is_list(Typ) andalso Typ =/= []) andalso al_truthy(xa_asm_proper_list_p(Typ))) of
                            true -> xa_vecn_roles_loop(xa_vecn_roles_push(Typ, Rem), Tpset, Lens, Vals);
                            false -> xa_vecn_roles_loop(Rem, Tpset, Lens, Vals)
                        end
                    end
                end
            end
    end.

%% Names the first parameter that plays both roles in one signature, or `nil` when none does.
xa_vecn_roles_clash(Names, Vals) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false -> case (not al_null(xa_sb_has_p(al_car(Names), Vals))) of
            true -> al_car(Names);
            false -> xa_vecn_roles_clash(al_cdr(Names), Vals)
        end
    end.

%% Collects the declared type annotations of a `def` parameter list, skipping untyped parameters.
xa_vecn_sig_param_types(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> case (al_pairp(al_car(Ps)) andalso
            al_truthy(xa_asm_proper_list_p(al_car(Ps))) andalso
            (xa_list_len(al_car(Ps)) >= 2)) of
            true -> xa_vecn_sig_param_types(al_cdr(Ps), al_cons([al_nth(1, al_car(Ps))], Acc));
            false -> xa_vecn_sig_param_types(al_cdr(Ps), Acc)
        end
    end.

%% Collects the `-> RetType` annotations written in a `def` body so the return type joins the role scan.
xa_vecn_sig_ret_types(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (is_atom(al_car(Xs)) andalso (al_str(al_car(Xs)) =:= "->") andalso al_pairp(al_cdr(Xs))) of
            true -> xa_vecn_sig_ret_types(al_cdr(al_cdr(Xs)), al_cons([al_nth(1, Xs)], Acc));
            false -> xa_vecn_sig_ret_types(al_cdr(Xs), Acc)
        end
    end.

%% Rejects a generic signature that uses one declared parameter as BOTH a value type variable and a vector
%% length variable: no instantiation could satisfy both roles, so the header is a mistake rather than a
%% polymorphic signature. `hi` is the `xa-parse-fn-hdr` record and `args` the whole `def` tail.
xa_vecn_chk_sig_roles(Hi, Args) ->
    Tps = al_nth(2, Hi),
    case (Tps =:= nil orelse Tps =:= []) of
        true -> true;
        false ->
            Tpset = xa_str_list_to_avl(Tps, nil),
            Stk = xa_vecn_sig_ret_types(al_cdr(al_cdr(Args)), xa_vecn_sig_param_types(al_nth(1, Args), nil)),
            Rr = xa_vecn_roles_loop(Stk, Tpset, nil, nil),
            Bad = xa_vecn_roles_clash(xa_avl_keys_stk([al_car(Rr)], nil), al_cdr(Rr)),
            _Rw = xa_rec_chk_row_roles(xa_avl_keys_stk([al_car(Rr)], nil), al_car(Rr), al_cdr(Rr), al_nth(0, Hi)),
            case (Bad =:= nil orelse Bad =:= []) of
                true -> true;
                false -> error(("Type error in " ++ (al_nth(0, Hi) ++ (": parameter " ++ (Bad ++ " is used both as a vector length and as a value type; use two separate parameters")))))
            end
    end.

%% Recognizes the generic-unifier term of a length-indexed vector, `("vn" kind elem N)`.
xa_gtyp_vn_p(Tp) ->
    ((is_list(Tp) andalso Tp =/= []) andalso (al_car(Tp) =:= "vn")).

%% Constructs the generic-unifier term of a length-indexed vector type.
xa_gtyp_mk_vn(Kind, Elem, N) ->
    ["vn", Kind, Elem, N].

%% Constructs a length-indexed vector term keeping the `'inf` marker of an INFERRED length (a `*-make`
%% call), which constant-index bounds rejection must not treat as a programmer-declared length.
xa_gtyp_mk_vn_k(Kind, Elem, N, Inf) ->
    case (Inf =:= nil orelse Inf =:= []) of
        true -> ["vn", Kind, Elem, N];
        false -> ["vn", Kind, Elem, N, Inf]
    end.

%% Tests whether a length-indexed vector term's length was inferred from a constructor rather than declared.
xa_gtyp_vn_inferred_p(Tp) ->
    (not al_null(xa_nth_safe(4, Tp))).

%% Recognizes the FLEXIBLE length term a call site instantiates a generic length parameter to; it is an
%% ordinary unification variable, so one substitution carries both value-type and length bindings.
xa_vecn_len_var_p(L) ->
    ((is_list(L) andalso L =/= []) andalso (al_car(L) =:= "uv")).

%% Recognizes the RIGID length term a generic body checks its own length slots against (a skolemized `N`).
xa_vecn_len_rigid_p(L) ->
    ((is_list(L) andalso L =/= []) andalso (al_car(L) =:= "tp")).

%% Follows flexible variables inside any length slot (atomic or compound `"lin"`), collapsing
%% resolved sums to their canonical form or `nil` on budget overflow.
xa_vecn_deref_len(L, Subst) ->
    xa_vlu_deref_len(L, Subst).

%% Human-readable spelling of a length slot for a diagnostic: counts print as themselves,
%% parameters by name, and compound linear lengths in user-facing grammar form.
xa_vecn_fmt_len(L, Subst) ->
    xa_vlu_fmt_len(L, Subst).

%% Resolves a length slot for a reported or stored type: bound variables collapse to their count,
%% rigid parameter, or canonical linear slot; budget overflow or unknown `any` returns `nil` to widen.
xa_vecn_resolve_len(L, Subst) ->
    xa_vecn_deref_len(L, Subst).

%% Binds a flexible length variable to `val` in the substitution, the one write length unification makes.
xa_vecn_bind_len(L, Val, Subst) ->
    xa_avl_put(xa_gtyp_uv_key(al_nth(1, L)), Val, Subst).

%% Unifies two length slots: equal canonical slots pass, any compound `"lin"` slot records an equation
%% in the active call length transaction instead of solving greedily, and atomic flexible variables
%% bind as in Wave-T12. Returns `(ok . subst)`.
xa_vecn_unify_len(L1, L2, Subst) ->
    D1 = xa_vecn_deref_len(L1, Subst),
    D2 = xa_vecn_deref_len(L2, Subst),
    case ((D1 =:= nil orelse D1 =:= []) orelse (D2 =:= nil orelse D2 =:= [])) of
        true -> al_cons(nil, Subst);
        false -> case (D1 =:= D2) of
            true -> al_cons(true, Subst);
            false -> case (al_truthy(xa_vlin_p(L1)) orelse
                al_truthy(xa_vlin_p(L2)) orelse
                al_truthy(xa_vlin_p(D1)) orelse
                al_truthy(xa_vlin_p(D2)) orelse
                (al_truthy(Subst) andalso
                    (not al_null(maps:get(" ?vlrec", Subst, nil))) andalso
                    (al_truthy(xa_vecn_len_var_p(D1)) orelse al_truthy(xa_vecn_len_var_p(D2))))) of
                true -> case (al_truthy(Subst) andalso (not al_null(maps:get(" ?vltx", Subst, nil)))) of
                    true -> al_cons(true, xa_vlu_tx_add(D1, D2, Subst));
                    false -> al_cons(nil, Subst)
                end;
                false -> case al_truthy(xa_vecn_len_var_p(D1)) of
                    true -> al_cons(true, xa_vecn_bind_len(D1, D2, Subst));
                    false -> case al_truthy(xa_vecn_len_var_p(D2)) of
                        true -> al_cons(true, xa_vecn_bind_len(D2, D1, Subst));
                        false -> al_cons(nil, Subst)
                    end
                end
            end
        end
    end.

%% Diagnostic for a rejected length pairing, naming the parameter or compound expression when one
%% side is symbolic/linear and the two concrete counts otherwise.
xa_vecn_len_mismatch_msg(L1, L2, Subst) ->
    D1 = xa_vecn_deref_len(L1, Subst),
    D2 = xa_vecn_deref_len(L2, Subst),
    case (al_truthy(xa_vecn_len_rigid_p(D1)) orelse
        al_truthy(xa_vecn_len_rigid_p(D2)) orelse
        al_truthy(xa_vlin_p(D1)) orelse
        al_truthy(xa_vlin_p(D2))) of
        true -> ("length mismatch: " ++ (xa_vecn_fmt_len(D2, Subst) ++ (" vs " ++ xa_vecn_fmt_len(D1, Subst))));
        false -> ("vector length mismatch: expected " ++ (xa_vecn_fmt_len(D2, Subst) ++ (", got " ++ xa_vecn_fmt_len(D1, Subst))))
    end.

%% Extra clause appended to an argument type error when both sides are the same vector kind and only their
%% lengths disagree, naming the two lengths (declared parameters by name) so the cause reads as the length
%% rather than the element type. Empty for every other pairing.
xa_vecn_arg_len_note(Da, Dk, Subst) ->
    case (al_truthy(xa_gtyp_vn_p(Da)) andalso
        al_truthy(xa_gtyp_vn_p(Dk)) andalso
        (al_nth(1, Da) =:= al_nth(1, Dk)) andalso
        al_null(al_car(xa_vecn_unify_len(al_nth(3, Da), al_nth(3, Dk), Subst)))) of
        true -> ("; " ++ xa_vecn_len_mismatch_msg(al_nth(3, Da), al_nth(3, Dk), Subst));
        false -> ""
    end.

%% Unifies a length-indexed vector term against its partner, enforcing the one-way widening of the feature:
%% `(vec T N)` flows into `(vec T)` / `vec` / an N-element tuple (and a packed `(f64-vec N)` into `f64-vec`),
%% an exactly N-element vector literal flows into `(vec T N)`, and every other pairing (reverse widening or a
%% mismatched length) is rejected so a length index is never invented or silently dropped. Wave-T12 routes
%% the length slots through `xa-vecn-unify-len`, so a symbolic `N` unifies instead of comparing literally.
xa_gtyp_unify_vn(T1, T2, Rem, Subst, N) ->
    case (al_truthy(xa_gtyp_vn_p(T1)) andalso al_truthy(xa_gtyp_vn_p(T2))) of
        true -> case al_null((al_nth(1, T1) =:= al_nth(1, T2))) of
            true -> al_cons(nil, Subst);
            false ->
                Lr = xa_vecn_unify_len(al_nth(3, T1), al_nth(3, T2), Subst),
                case al_null(al_car(Lr)) of
                    true -> al_cons(nil, Subst);
                    false -> case al_truthy(xa_gtyp_cov_arg_ok_p(al_nth(2, T1), al_nth(2, T2), al_cdr(Lr))) of
                        true -> xa_gtyp_unify_loop_n(al_cons(al_cons(al_nth(2, T1), al_nth(2, T2)), Rem), al_cdr(Lr), N);
                        false -> al_cons(nil, al_cdr(Lr))
                    end
                end
        end;
        false -> case al_truthy(xa_gtyp_vn_p(T1)) of
            true -> case (T2 =:= al_nth(1, T1)) of
                true -> case al_null(xa_gtyp_eff_claim_neg_p(al_nth(2, T1), Subst)) of
                    true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
                    false -> al_cons(nil, Subst)
                end;
                false -> case ((al_nth(1, T1) =:= "vec") andalso
                    (is_list(T2) andalso T2 =/= []) andalso
                    (al_car(T2) =:= "g") andalso
                    (al_nth(1, T2) =:= "vec") andalso
                    (xa_list_len(al_nth(2, T2)) =:= 1)) of
                    true -> case al_truthy(xa_gtyp_cov_arg_ok_p(al_nth(2, T1), al_car(al_nth(2, T2)), Subst)) of
                        true -> xa_gtyp_unify_loop_n(al_cons(al_cons(al_nth(2, T1), al_car(al_nth(2, T2))), Rem), Subst, N);
                        false -> al_cons(nil, Subst)
                    end;
                    false -> case ((al_nth(1, T1) =:= "vec") andalso
                        (is_list(T2) andalso T2 =/= []) andalso
                        (al_car(T2) =:= "g") andalso
                        (al_nth(1, T2) =:= "tuple") andalso
                        (xa_list_len(al_nth(2, T2)) =:= xa_vecn_deref_len(al_nth(3, T1), Subst))) of
                        true -> xa_gtyp_unify_loop_n(xa_trdyn_push_ms(al_nth(2, T1), al_nth(2, T2), Rem), Subst, N);
                        false -> al_cons(nil, Subst)
                    end
                end
            end;
            false -> case al_null((al_nth(1, T2) =:= "vec")) of
                true -> al_cons(nil, Subst);
                false -> case ((is_list(T1) andalso T1 =/= []) andalso
                    (al_car(T1) =:= "h") andalso
                    (al_nth(1, T1) =:= "vec") andalso
                    al_pairp(xa_nth_safe(2, T1))) of
                    true -> Lr_1 = xa_vecn_unify_len(xa_list_len(xa_nth_safe(2, T1)), al_nth(3, T2), Subst),
                    case al_truthy(al_car(Lr_1)) of
                        true ->
                            xa_gtyp_unify_loop_n(
                                xa_air_opt_kd_add_ref_aliases(xa_nth_safe(2, T1), al_nth(2, T2), Rem),
                                al_cdr(Lr_1),
                                N
                            );
                        false -> al_cons(nil, Subst)
                    end;
                    false -> case ((is_list(T1) andalso T1 =/= []) andalso
                        (al_car(T1) =:= "g") andalso
                        (al_nth(1, T1) =:= "tuple")) of
                        true -> Lr_2 = xa_vecn_unify_len(xa_list_len(al_nth(2, T1)), al_nth(3, T2), Subst),
                        case al_truthy(al_car(Lr_2)) of
                            true ->
                                xa_gtyp_unify_loop_n(
                                    xa_air_opt_kd_add_ref_aliases(al_nth(2, T1), al_nth(2, T2), Rem),
                                    al_cdr(Lr_2),
                                    N
                                );
                            false -> al_cons(nil, Subst)
                        end;
                        false -> case ((is_list(T1) andalso T1 =/= []) andalso
                            (al_car(T1) =:= "g") andalso
                            (al_nth(1, T1) =:= "vec") andalso
                            (xa_list_len(al_nth(2, T1)) =:= 1) andalso
                            (not al_null(xa_gtyp_vec_lit_len(T1)))) of
                            true -> Lr_3 = xa_vecn_unify_len(xa_gtyp_vec_lit_len(T1), al_nth(3, T2), Subst),
                            case al_null(al_car(Lr_3)) of
                                true -> al_cons(nil, Subst);
                                false -> case al_truthy(xa_gtyp_cov_arg_ok_p(al_car(al_nth(2, T1)), al_nth(2, T2), al_cdr(Lr_3))) of
                                    true -> xa_gtyp_unify_loop_n(al_cons(al_cons(al_car(al_nth(2, T1)), al_nth(2, T2)), Rem), al_cdr(Lr_3), N);
                                    false -> al_cons(nil, al_cdr(Lr_3))
                                end
                            end;
                            false -> al_cons(nil, Subst)
                        end
                    end
                end
            end
        end
    end.

%% Statically known element count of an inferred `(vec ...)` literal term (`'empty` marks the zero-element
%% literal), or `nil` when the term carries no literal element list.
xa_gtyp_vec_lit_len(T0) ->
    Lits = xa_nth_safe(3, T0),
    case (is_list(Lits) andalso Lits =/= []) of
        true -> xa_list_len(Lits);
        false -> case (Lits =:= empty) of
            true -> 0;
            false -> nil
        end
    end.

%% Constant index of an indexing call on a DECLARED length-indexed vector; a length merely inferred from a
%% `*-make` call yields `nil` so such a call keeps the runtime trap its `xa-try` callers expect.
xa_gtyp_vecn_decl_idx(T0, ArgsOrig) ->
    case al_truthy(xa_gtyp_vn_inferred_p(T0)) of
        true -> nil;
        false -> al_nth(1, ArgsOrig)
    end.

%% Rejects a compile-time constant index that provably traps on a length-indexed vector, accepting the
%% negative-from-the-end form `-N .. -1` exactly as the runtime does. A Wave-T12 symbolic length proves
%% nothing statically, so an indexing call on one is left to the runtime bounds check.
xa_gtyp_chk_vecn_idx(Hn, Idx, N, State) ->
    case (is_number(N) andalso
        al_null(is_float(N)) andalso
        is_number(Idx) andalso
        al_null(is_float(Idx)) andalso
        ((Idx < (0 - N)) orelse (Idx >= N))) of
        true -> error(("Type error in " ++ (al_at(State, 0) ++ (": index " ++ (al_str(Idx) ++ (" out of bounds for " ++ (Hn ++ (" on a length-" ++ al_str(N) ++ " vector"))))))));
        false -> true
    end.

%% Names the length-indexed vector kind a packed builtin operates on (`"f64-vec-ref"` -> `"f64-vec"`), or
%% `nil` when `hn` is not one of the packed `*-ref` / `*-set` / `*-make` operations at that arity.
xa_gtyp_packed_bi_kind(Hn, Argc) ->
    N = al_len(Hn),
    case ((Argc =:= 2) andalso (N > 4) andalso (al_sub(Hn, (N - 4), N) =:= "-ref")) of
        true -> xa_gtyp_packed_kind_or_nil(al_sub(Hn, 0, (N - 4)));
        false -> case ((Argc =:= 3) andalso (N > 4) andalso (al_sub(Hn, (N - 4), N) =:= "-set")) of
            true -> xa_gtyp_packed_kind_or_nil(al_sub(Hn, 0, (N - 4)));
            false -> case ((Argc =:= 2) andalso (N > 5) andalso (al_sub(Hn, (N - 5), N) =:= "-make")) of
                true -> xa_gtyp_packed_kind_or_nil(al_sub(Hn, 0, (N - 5)));
                false -> nil
            end
        end
    end.

%% Returns `k` when it names a packed flat vector kind, else `nil`.
xa_gtyp_packed_kind_or_nil(K) ->
    case al_truthy(xa_vecn_packed_kind_p(K)) of
        true -> K;
        false -> nil
    end.

%% Names the packed vector kind CONSTRUCTED by a 1-argument `*-from-list` builtin, which is the only way
%% `f64-vec` values are built, so `(f64-vec N)` stays an inhabitable type rather than a dead annotation.
xa_gtyp_packed_fromlist_kind(Hn, Argc) ->
    N = al_len(Hn),
    case ((Argc =:= 1) andalso (N > 10) andalso (al_sub(Hn, (N - 10), N) =:= "-from-list")) of
        true -> xa_gtyp_packed_kind_or_nil(al_sub(Hn, 0, (N - 10)));
        false -> nil
    end.

%% Names the packed vector kind of a LENGTH-PRESERVING elementwise builtin (`f64-vec-add`, `f64-vec-mul`,
%% `f64-vec-scale`, `f32-vec-add`, `f32-vec-scale`, `i32-vec-add`), whose result has exactly the length of
%% its first argument; `*-set` keeps its length through `xa-gtyp-eval-packed-vecn`'s 3-argument path.
xa_gtyp_packed_keeplen_kind(Hn, Argc) ->
    case (not (Argc =:= 2)) of
        true -> nil;
        false -> case al_truthy(xa_str_in(Hn, "f64-vec-add", "f64-vec-mul", "f64-vec-scale")) of
            true -> "f64-vec";
            false -> case al_truthy(xa_str_in(Hn, "f32-vec-add", "f32-vec-scale")) of
                true -> "f32-vec";
                false -> case (Hn =:= "i32-vec-add") of
                    true -> "i32-vec";
                    false -> nil
                end
            end
        end
    end.

%% Reports whether `hn` at arity `argc` is a packed vector operation whose length-indexed behavior
%% `xa-gtyp-eval-packed-vecn` refines (`*-ref` / `*-set` / `*-make`, `*-from-list`, length-preserving ops).
xa_gtyp_packed_bi_p(Hn, Argc) ->
    ((not al_null(xa_gtyp_packed_bi_kind(Hn, Argc))) orelse
        (not al_null(xa_gtyp_packed_fromlist_kind(Hn, Argc))) orelse
        (not al_null(xa_gtyp_packed_keeplen_kind(Hn, Argc)))).

%% Refines a packed vector builtin on a length-indexed receiver: `*-make` and `*-from-list` with a literal
%% length infer `(f64-vec N)`, an elementwise op keeps its first argument's length, `*-ref` / `*-set` reject
%% a provably out-of-range constant index, and `*-set` keeps the length in its result. Returns `nil` when no
%% length index is involved so the generic path applies.
xa_gtyp_eval_packed_vecn(Hn, Argc, ArgsOrig, ArgVals, Env, State, Dyn) ->
    Vk = xa_gtyp_packed_bi_kind(Hn, Argc),
    case (Vk =:= nil orelse Vk =:= []) of
        true -> xa_gtyp_eval_packed_vecn_ext(Hn, Argc, ArgsOrig, ArgVals, Env, State, Dyn);
        false -> case (Argc =:= 2) of
            true -> case (al_sub(Hn, (al_len(Hn) - 5), al_len(Hn)) =:= "-make") of
                true ->
                    Dyn1 = xa_gtyp_chk_bi_args(Hn, Argc, ArgVals, 0, State, Dyn),
                    Nlen = xa_vlu_len_expr(al_car(ArgsOrig), Env, State, al_car(Dyn1)),
                    case ((not (Nlen =:= nil orelse Nlen =:= [])) andalso
                        al_truthy(xa_vlin_nonneg_p(Nlen, xa_vlu_facts(al_car(Dyn1))))) of
                        true -> al_cons(xa_gtyp_mk_vn_k(Vk, xa_vecn_packed_elem(Vk), Nlen, inf), Dyn1);
                        false -> al_cons(Vk, Dyn1)
                    end;
                false ->
                    T0 = xa_gtyp_deref(al_car(ArgVals), al_car(Dyn)),
                    case al_null(xa_gtyp_vn_p(T0)) of
                        true -> nil;
                        false ->
                            Dyn1_1 = xa_gtyp_chk_bi_args(Hn, Argc, ArgVals, 0, State, Dyn),
                            _B = xa_gtyp_chk_vecn_idx(Hn, xa_gtyp_vecn_decl_idx(T0, ArgsOrig), al_nth(3, T0), State),
                            al_cons(xa_vecn_packed_elem(Vk), Dyn1_1)
                    end
            end;
            false -> T0_1 = xa_gtyp_deref(al_car(ArgVals), al_car(Dyn)),
            case al_null(xa_gtyp_vn_p(T0_1)) of
                true -> nil;
                false ->
                    Dyn1_2 = xa_gtyp_chk_bi_args(Hn, Argc, ArgVals, 0, State, Dyn),
                    _B_1 = xa_gtyp_chk_vecn_idx(Hn, xa_gtyp_vecn_decl_idx(T0_1, ArgsOrig), al_nth(3, T0_1), State),
                    al_cons(T0_1, Dyn1_2)
            end
        end
    end.

%% Types `(vec-make n init)` like a vector literal of its fill: `(vec T)` for a fill of type `T`, or `(vec T L)`
%% (length marked inferred, like the packed `*-make` builtins) when `n` is a length expression whose
%% non-negativity is entailed. A `nil` fill or a zero length leaves the element type unknown.
xa_gtyp_eval_vec_make(ArgsOrig, ArgVals, Env, State, Dyn) ->
    Dyn1 = xa_gtyp_chk_bi_args("vec-make", 2, ArgVals, 0, State, Dyn),
    Er = xa_gtyp_eval_vec_elems(al_cdr(ArgVals), Dyn1, al_at(State, 10)),
    Vt = al_car(Er),
    Et0 = case ((is_list(Vt) andalso Vt =/= []) andalso (al_car(Vt) =:= "g")) of
        true -> al_car(al_nth(2, Vt));
        false -> nil
    end,
    Nlen = xa_vlu_len_expr(al_car(ArgsOrig), Env, State, al_car(al_cdr(Er))),
    Et = case ((Et0 =:= "nil") orelse (Nlen =:= 0)) of
        true -> nil;
        false -> Et0
    end,
    case ((not (Nlen =:= nil orelse Nlen =:= [])) andalso
        al_truthy(xa_vlin_nonneg_p(Nlen, xa_vlu_facts(al_car(al_cdr(Er)))))) of
        true -> al_cons(xa_gtyp_mk_vn_k("vec", Et, Nlen, inf), al_cdr(Er));
        false -> al_cons(["g", "vec", [Et]], al_cdr(Er))
    end.

%% Length-index refinement of the packed builtins outside the `*-ref` / `*-set` / `*-make` trio: a
%% `*-from-list` of a literal list of length `N` infers `(kind N)`, and an elementwise op inherits the
%% length index of its first argument. Lengths inferred here stay marked `'inf`, so they type-check as
%% `(f64-vec N)` without ever turning a runtime bounds trap into a compile-time rejection.
xa_gtyp_eval_packed_vecn_ext(Hn, Argc, ArgsOrig, ArgVals, Env, State, Dyn) ->
    Fk = xa_gtyp_packed_fromlist_kind(Hn, Argc),
    case (not (Fk =:= nil orelse Fk =:= [])) of
        true ->
            Nlit = xa_gtyp_lit_list_len(al_car(ArgsOrig), Env, State),
            Dyn1 = xa_gtyp_chk_bi_args(Hn, Argc, ArgVals, 0, State, Dyn),
            case ((not (Nlit =:= nil orelse Nlit =:= [])) andalso al_truthy(xa_vecn_len_ok_p(Nlit))) of
                true -> al_cons(xa_gtyp_mk_vn_k(Fk, xa_vecn_packed_elem(Fk), Nlit, inf), Dyn1);
                false -> al_cons(Fk, Dyn1)
            end;
        false ->
            Kk = xa_gtyp_packed_keeplen_kind(Hn, Argc),
            T0 = xa_gtyp_deref(al_car(ArgVals), al_car(Dyn)),
            case ((Kk =:= nil orelse Kk =:= []) orelse
                al_null(xa_gtyp_vn_p(T0)) orelse
                al_null((al_nth(1, T0) =:= Kk))) of
                true -> nil;
                false ->
                    Dyn1_1 = xa_gtyp_chk_bi_args(Hn, Argc, ArgVals, 0, State, Dyn),
                    al_cons(xa_gtyp_mk_vn_k(Kk, xa_vecn_packed_elem(Kk), al_nth(3, T0), inf), Dyn1_1)
            end
    end.

%% Refreshes a length slot at a call site exactly as the element type is refreshed: a rigid parameter maps
%% through the skolem map, a variable through the call's variable map (allocating a fresh variable when new),
%% and a compound `"lin"` refreshes every term inside it. Returns `(len uvmap gid)`.
xa_vecn_fresh_len(L, Tmap, Uvmap, Gid) ->
    case al_truthy(xa_vlin_p(L)) of
        true -> xa_vlu_fresh_len(L, Tmap, Uvmap, Gid);
        false -> case (al_truthy(xa_vecn_len_rigid_p(L)) andalso (not (Tmap =:= nil orelse Tmap =:= []))) of
            true -> Th = xa_gtyp_lr_get(al_nth(1, L), Tmap),
            [
                case (Th =:= nil orelse Th =:= []) of
                    true -> L;
                    false -> al_cdr(Th)
                end,
                Uvmap,
                Gid
            ];
            false -> case al_truthy(xa_vecn_len_var_p(L)) of
                true -> Uk = al_str(al_nth(1, L)),
                Uh = xa_avl_get(Uk, Uvmap),
                case (not (Uh =:= nil orelse Uh =:= [])) of
                    true -> [al_cdr(Uh), Uvmap, Gid];
                    false ->
                        Nv = ["uv", Gid],
                        [Nv, xa_avl_put(Uk, Nv, Uvmap), (Gid + 1)]
                end;
                false -> [L, Uvmap, Gid]
            end
        end
    end.

%% Length term of a RAW surface type for the generic checker: a literal stays its count and a declared
%% parameter becomes the term its enclosing signature bound it to, rigid while checking a generic body and
%% a fresh variable at each call site, so one substitution carries value-type and length bindings alike.
xa_vecn_raw_len(Pr, Rawt, Tmap, St0) ->
    Nm = xa_vecn_len_sym_name(al_nth(2, Pr)),
    case al_pairp(al_nth(2, Pr)) of
        true -> xa_vlin_raw_len(al_nth(2, Pr), Rawt, Tmap, St0);
        false -> case (Nm =:= nil orelse Nm =:= []) of
            true -> xa_vecn_check_len(Pr, Rawt);
            false -> xa_vlin_raw_name(Nm, Rawt, Tmap, St0)
        end
    end.

%% Runtime guard for a length-indexed vector value: its kind predicate, plus an exact-length check only
%% when the length is a literal count. A symbolic length has no count until the call, so it is covered by
%% the shared-length entry guard of Section 6 instead.
xa_vecn_guard_and_len(Kindg, Lenexpr, N) ->
    case (N =:= nil orelse N =:= []) of
        true -> Kindg;
        false -> ['and', Kindg, ['__xa_b_fx=', Lenexpr, N]]
    end.

%% Symbolic length name of a normalized parameter type, or `nil` when the parameter is not a vector whose
%% length is a generic parameter. This is the key the shared-length entry guard groups on. A nullable
%% `(? (f64-vec N))` normalizes to an `"opt:"`-prefixed descriptor and shares the same length, so the
%% prefix is looked through rather than hiding the parameter from the guard.
xa_vecn_ptype_sym(Pt) ->
    case al_null(is_list(Pt)) of
        true -> nil;
        false -> case ((al_len(Pt) > 4) andalso (al_sub(Pt, 0, 4) =:= "opt:")) of
            true -> xa_vecn_desc_sym_name(al_sub(Pt, 4, al_len(Pt)));
            false -> xa_vecn_desc_sym_name(Pt)
        end
    end.

%% Source-level entry guard asserting that two values sharing one symbolic length are equally long. It is
%% emitted with the other parameter guards, so it holds across `-O1`, `-O2`, GC64K, `--no-typecheck` and
%% every backend.
xa_vecn_len_eq_guard(Psym, Anchor) ->
    ['__xa_b_fx=', ['__xa_b_len', Psym], ['__xa_b_len', Anchor]].

%% True when a normalized parameter or return type is the nullable `(? ...)` form, whose value may be `nil`
%% at run time and therefore has no length to compare.
xa_vecn_ptype_opt_p(Pt) ->
    (is_list(Pt) andalso (al_len(Pt) > 4) andalso (al_sub(Pt, 0, 4) =:= "opt:")).

%% True when `popt` or any peer of the group is nullable, the case that needs the pairwise form.
xa_vecn_peers_any_opt_p(Popt, Peers) ->
    case (not (Popt =:= nil orelse Popt =:= [])) of
        true -> true;
        false -> case (Peers =:= nil orelse Peers =:= []) of
            true -> nil;
            false -> case (not al_null(al_cdr(al_car(Peers)))) of
                true -> true;
                false -> xa_vecn_peers_any_opt_p(nil, al_cdr(Peers))
            end
        end
    end.

%% One pairwise length check between two values sharing a symbolic length, skipped at run time for
%% whichever side is a nullable `(? ...)` holding `nil`, so `(f v nil)` passes while two present vectors of
%% different lengths still trap.
xa_vecn_len_pair_guard(Psym, Popt, Qsym, Qopt) ->
    Eqg = xa_vecn_len_eq_guard(Psym, Qsym),
    case ((Popt =:= nil orelse Popt =:= []) andalso (Qopt =:= nil orelse Qopt =:= [])) of
        true -> Eqg;
        false -> case (Qopt =:= nil orelse Qopt =:= []) of
            true -> ['or', ['__xa_b_null', Psym], Eqg];
            false -> case (Popt =:= nil orelse Popt =:= []) of
                true -> ['or', ['__xa_b_null', Qsym], Eqg];
                false -> ['or', ['__xa_b_null', Psym], ['__xa_b_null', Qsym], Eqg]
            end
        end
    end.

%% Folds a guard list into one expression, keeping a single-element list as the bare guard.
xa_vecn_conj_list(Gs) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Gs)) of
            true -> al_car(Gs);
            false -> al_cons('and', Gs)
        end
    end.

%% Conjunction of the pairwise checks of `psym` against every peer, which is exactly "all present values of
%% the group have the same length" once every parameter of the group carries its own conjunction.
xa_vecn_len_conj(Psym, Popt, Peers, Acc) ->
    case (Peers =:= nil orelse Peers =:= []) of
        true -> xa_vecn_conj_list(lists:reverse(Acc));
        false ->
            xa_vecn_len_conj(
                Psym,
                Popt,
                al_cdr(Peers),
                al_cons(xa_vecn_len_pair_guard(Psym, Popt, al_car(al_car(Peers)), al_cdr(al_car(Peers))), Acc)
            )
    end.

%% Length guard of one value against the parameters sharing its symbolic length: the plain equality against
%% the leftmost peer when no nullable parameter takes part (the shape every non-nullable signature already
%% emitted), and the nil-tolerant pairwise conjunction otherwise.
xa_vecn_len_guard_of(Psym, Pt, Peers) ->
    xa_vecn_len_guard_opt(Psym, xa_vecn_ptype_opt_p(Pt), Peers).

%% `xa-vecn-len-guard-of` for a value (a parameter symbol or a pure record field read) whose nullability `popt`
%% the caller already knows.
xa_vecn_len_guard_opt(Psym, Popt, Peers) ->
    case (Peers =:= nil orelse Peers =:= []) of
        true -> nil;
        false -> case al_truthy(xa_vecn_peers_any_opt_p(Popt, Peers)) of
            true -> xa_vecn_len_conj(Psym, Popt, Peers, nil);
            false -> xa_vecn_len_eq_guard(Psym, al_car(al_car(Peers)))
        end
    end.

%% Symbolic-length occurrences `(expr name nullable)` of one parameter or result: the value itself when its type
%% has a symbolic length, then every record field (Wave-T15) with one, read through `__xa_b_map-get`.
xa_vecn_occs_of(Psym, Pt) ->
    Nm = xa_vecn_ptype_sym(Pt),
    Rs = xa_rec_len_occs(Psym, Pt),
    Lin = xa_vlin_ptype_lin(Pt),
    case al_truthy(Lin) of
        true -> al_cons([Psym, Lin, xa_vecn_ptype_opt_p(Pt)], Rs);
        false -> case al_truthy(Nm) of
            true -> al_cons([Psym, Nm, xa_vecn_ptype_opt_p(Pt)], Rs);
            false -> case al_truthy(xa_vlin_ptype_union_p(Pt)) of
                true -> xa_vlin_union_occs(xa_vlin_ptype_slots(Pt), Psym, Rs);
                false -> Rs
            end
        end
    end.

%% Every occurrence of the parameters of a reversed prefix, in source order.
xa_vecn_prefix_occs(Rparams, Rptypes, Acc) ->
    case ((Rparams =:= nil orelse Rparams =:= []) orelse (Rptypes =:= nil orelse Rptypes =:= [])) of
        true -> Acc;
        false ->
            xa_vecn_prefix_occs(
                al_cdr(Rparams),
                al_cdr(Rptypes),
                xa_append_fast(xa_vecn_occs_of(al_car(Rparams), al_car(Rptypes)), Acc)
            )
    end.

%% Peer cells `(expr . nullable)` of the earlier occurrences sharing name `nm`, in source order, without `self`.
xa_vecn_occ_peers(Occs, Nm, Self, Acc) ->
    case (Occs =:= nil orelse Occs =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((al_nth(1, al_car(Occs)) =:= Nm) andalso (not (al_nth(0, al_car(Occs)) =:= Self))) of
            true -> xa_vecn_occ_peers(
                al_cdr(Occs),
                Nm,
                Self,
                al_cons(al_cons(al_nth(0, al_car(Occs)), al_nth(2, al_car(Occs))), Acc)
            );
            false -> xa_vecn_occ_peers(al_cdr(Occs), Nm, Self, Acc)
        end
    end.

%% Conjoined length guards of the occurrences `own` against all earlier occurrences (`prior`, then the earlier
%% ones of `own` itself).
xa_vecn_occs_guards(Own, Prior, Acc) ->
    case (Own =:= nil orelse Own =:= []) of
        true -> xa_vecn_conj_list(lists:reverse(Acc));
        false ->
            O = al_car(Own),
            G = case al_truthy(xa_vlin_p(al_nth(1, O))) of
                true -> nil;
                false ->
                    xa_vecn_len_guard_opt(
                        al_nth(0, O),
                        al_nth(2, O),
                        xa_vecn_occ_peers(Prior, al_nth(1, O), al_nth(0, O), nil)
                    )
            end,
            xa_vecn_occs_guards(
                al_cdr(Own),
                xa_append_fast(Prior, [O]),
                case (G =:= nil orelse G =:= []) of
                    true -> Acc;
                    false -> al_cons(G, Acc)
                end
            )
    end.

%% Entry length-equality guard for one parameter of a `def`, given the reversed prefix of the parameters
%% walked before it, or `nil` when no length of it is symbolic and shared. Record parameters contribute their
%% fields' lengths (Wave-T15), nil-tolerant below an optional key.
xa_vecn_param_len_guard(Psym, Pt, Rparams, Rptypes) ->
    Own = xa_vecn_occs_of(Psym, Pt),
    case (Own =:= nil orelse Own =:= []) of
        true -> nil;
        false -> xa_vecn_occs_guards(Own, xa_vecn_prefix_occs(Rparams, Rptypes, nil), nil)
    end.

%% Conjoins a parameter's own type guard with its shared-length equality guard, keeping a single `and` so
%% the emitted entry block stays one check chain whichever of the two is present.
xa_vecn_join_guard(G, Ge) ->
    case (Ge =:= nil orelse Ge =:= []) of
        true -> G;
        false -> case (G =:= nil orelse G =:= []) of
            true -> Ge;
            false -> ['and', G, Ge]
        end
    end.

%% Parameter types for a closed-world rewrap, with each dropped struct parameter's type replaced by untyped
%% `0`. A type carrying a shared symbolic length is never zeroed, whatever the closed-world proof says: the
%% proof covers a value's KIND and never its length (`(S tup nil)` and `(O . "f64-vec")` carry no count at
%% all), so zeroing it would silently erase that parameter's entry length guard and the anchor every later
%% parameter of the same length group compares itself against.
xa_vecn_cw_drop_types(Pts, Drops, Acc) ->
    case (Pts =:= nil orelse Pts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_vecn_cw_drop_types(
                al_cdr(Pts),
                case (is_list(Drops) andalso Drops =/= []) of
                    true -> al_cdr(Drops);
                    false -> nil
                end,
                al_cons(case ((is_list(Drops) andalso Drops =/= []) andalso
                    al_truthy(al_car(Drops)) andalso
                    al_null(xa_vecn_occs_of(x, al_car(Pts)))) of
                    true -> 0;
                    false -> al_car(Pts)
                end, Acc)
            )
    end.

%% Runtime guard asserting that a symbolic-length return is exactly as long as the parameters anchoring the
%% same length name. The declared length of a return such as `-> (f64-vec n)` is a promise every caller
%% reads as `n`, and without this check a body may return a vector of any length, which later indexes and
%% `-O2` bounds-check elimination then trust. Nil for a literal, unshared or unparameterized length.
xa_vecn_ret_len_guard(Rsym, Rtype, Params, Ptypes) ->
    Own = xa_vecn_occs_of(Rsym, Rtype),
    case (Own =:= nil orelse Own =:= []) of
        true -> nil;
        false ->
            Rp = xa_air_l_cmod_rev_param_types(Params, Ptypes, nil, nil),
            xa_vecn_occs_guards(Own, xa_vecn_prefix_occs(al_car(Rp), al_cdr(Rp), nil), nil)
    end.

%% Wraps a definition body in its symbolic-length return check, binding the result once so the body is
%% evaluated exactly as before and a failure traps with the same `Runtime type error` every other
%% synthesized guard raises.
xa_vecn_wrap_ret_len(Body, Rtype, Params, Ptypes) ->
    Expected = xa_vlin_ret_expected(Rtype, Params, Ptypes),
    G = case al_truthy(Expected) of
        true -> nil;
        false -> xa_vecn_ret_len_guard('__air_ret', Rtype, Params, Ptypes)
    end,
    case al_truthy(Expected) of
        true -> xa_vlin_wrap_ret_expected(Body, Rtype, Expected);
        false -> case (G =:= nil orelse G =:= []) of
            true -> Body;
            false -> [
                [
                    'let',
                    [['__air_ret', xa_air_l_cmod_body_expr(Body)]],
                    ['if', G, '__air_ret', ['__xa_b_error', "Runtime type error\n"]]
                ]
            ]
        end
    end.

%% Both return guards of a compiler-module definition in one call site: the struct/ADT/union kind guard the
%% AIR lowering synthesizes (`symret`), then the symbolic-length check around it. Keeping them together lets
%% the lowering store one wrapped body for the closed-world pass to rebuild from, so no guard is lost when
%% closed-world elision rewraps a definition.
xa_vecn_wrap_ret_guards(Body, Rtype, Symret, Params, Ptypes, Cmod) ->
    xa_vlin_wrap_ret_union(
        xa_vecn_wrap_ret_len(
            case (Symret =:= nil orelse Symret =:= []) of
                true -> Body;
                false -> xa_air_l_cmod_wrap_ret_guard(Body, Rtype, Cmod)
            end,
            Rtype,
            Params,
            Ptypes
        ),
        Rtype,
        Params,
        Ptypes,
        Cmod
    ).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};
al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).

al_nth(I, L) when is_list(L), I >= 0 ->
    case I < length(L) of
        true -> lists:nth(I + 1, L);
        false -> nil
    end;
al_nth(_, _) -> nil.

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

