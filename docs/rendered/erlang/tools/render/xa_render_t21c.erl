% [Alien pure view (erlang) | 59 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_t21_len_shape_p/1, xar_t21_collect_len_vars/2, xar_t21_compound_len_p/3, xar_t21_len_raw_str/1, xar_t21_len_ident/2, xar_t21_prepare_vecops/2, xar_t21_render_pjtr/4, xar_t21_render_go/3, xar_t21_render_cpp/3, xar_t21_render_erl/3, xar_t21_render_swift/3, xar_t21_render_kotlin/3, xar_t21_pjtr_prelude/2, xar_t21_go_prelude/1, xar_t21_cpp_vec_push_def/0, xar_t21_cpp_prelude/1, xar_t21_erl_prelude/1, xar_t21_swift_prelude/1, xar_t21_kotlin_prelude/1]).

%% Recognize an exact non-negative surface length integer literal in 0..1048576.
% local
% -spec xar_t21_len_lit_p(any()) -> boolean().
xar_t21_len_lit_p(X) ->
    (is_number(X) andalso (not is_float(X)) andalso (X >= 0) andalso (X =< 1048576)).

%% Recognize a linear length arithmetic operator head (`+`, `-`, or `*`).
% local
% -spec xar_t21_len_op_p(any()) -> boolean().
xar_t21_len_op_p(X) ->
    case is_atom(X) of
        true ->
            case (not (X =:= nil orelse X =:= [])) of
                true ->
                    case (not (X =:= true)) of
                        true ->
                            begin
                                S = string:lowercase(al_str(X)),
                                ((S =:= "+") orelse (S =:= "-") orelse (S =:= "*"))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Syntactic shape check for a compound length slot (`(+ ...)`, `(- ...)`, or `(* ...)`), used during header pre-scan.
% -spec xar_t21_len_shape_p(any()) -> boolean().
xar_t21_len_shape_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case al_truthy(xar_proper_list_p(X)) of
                true ->
                    case al_truthy(xar_t21_len_op_p(al_car(X))) of
                        true ->
                            (al_pairp(al_cdr(X)) andalso al_pairp(al_cdr(al_cdr(X))));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Collect every symbol inside a compound length expression into the length-parameter set `lens`.
xar_t21_collect_len_vars(X, Lens) ->
    xar_t21_collect_len_vars_loop([X], Lens, 64).

%% Explicit-stack walk recording every variable symbol occurring inside a compound length slot into `lens`.
% local
% -spec xar_t21_collect_len_vars_loop(any(), any(), integer()) -> any().
xar_t21_collect_len_vars_loop(Stk, Lens, Fuel) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (Fuel =< 0)) of
        true -> Lens;
        false -> Cur = al_car(Stk),
        Rem = al_cdr(Stk),
        case (is_atom(Cur) andalso (not (Cur =:= nil orelse Cur =:= [])) andalso (not (Cur =:= true))) of
            true -> xar_t21_collect_len_vars_loop(
                Rem,
                al_put(Lens, string:lowercase(al_str(Cur)), true),
                al_wrap((Fuel - 1))
            );
            false -> case ((is_list(Cur) andalso Cur =/= []) andalso
                al_truthy(xar_proper_list_p(Cur)) andalso
                al_truthy(xar_t21_len_op_p(al_car(Cur)))) of
                true -> xar_t21_collect_len_vars_loop(xar_push_list_rev(al_cdr(Cur), Rem), Lens, al_wrap((Fuel - 1)));
                false -> xar_t21_collect_len_vars_loop(Rem, Lens, al_wrap((Fuel - 1)))
            end
        end
    end.

%% Validate a list of operands of a `(+ ...)` compound length expression within depth/node budgets.
% local
% -spec xar_t21_len_args_ok_p(any(), any(), any(), integer(), integer()) -> {boolean(), integer()}.
xar_t21_len_args_ok_p(Xs, Stbl, Tpset, Depth, Budget) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, Budget);
        false ->
            R = xar_t21_len_node_ok_p(al_car(Xs), Stbl, Tpset, Depth, Budget),
            case al_null(al_car(R)) of
                true -> R;
                false -> xar_t21_len_args_ok_p(al_cdr(Xs), Stbl, Tpset, Depth, al_cdr(R))
            end
    end.

%% Validate one length AST node against Section 4.1 grammar (`n`, `N`, `(+ ...)`, `(- l1 l2)`, `(* k l)` / `(* l k)`).
% local
% -spec xar_t21_len_node_ok_p(any(), any(), any(), integer(), integer()) -> {boolean(), integer()}.
xar_t21_len_node_ok_p(X, Stbl, Tpset, Depth, Budget) ->
    B1 = al_wrap((Budget - 1)),
    case ((Depth > 8) orelse (B1 < 0)) of
        true -> al_cons(nil, B1);
        false -> case al_truthy(xar_t21_len_lit_p(X)) of
            true -> al_cons(true, B1);
            false -> case al_truthy(xar_t12_len_var_p(X, Stbl, Tpset)) of
                true -> al_cons(true, B1);
                false -> case ((is_list(X) andalso X =/= []) andalso
                    al_truthy(xar_proper_list_p(X)) andalso
                    al_truthy(xar_t21_len_op_p(al_car(X)))) of
                    true -> Op = string:lowercase(al_str(al_car(X))),
                    Args = al_cdr(X),
                    N = xar_proper_list_len(Args),
                    D1 = al_wrap((Depth + 1)),
                    case ((Op =:= "+") andalso (N >= 2) andalso (N =< 8)) of
                        true -> xar_t21_len_args_ok_p(Args, Stbl, Tpset, D1, B1);
                        false -> case ((Op =:= "-") andalso (N =:= 2)) of
                            true -> xar_t21_len_args_ok_p(Args, Stbl, Tpset, D1, B1);
                            false -> case ((Op =:= "*") andalso (N =:= 2)) of
                                true -> A = al_car(Args),
                                B = al_car(al_cdr(Args)),
                                case al_truthy(xar_t21_len_lit_p(A)) of
                                    true -> xar_t21_len_node_ok_p(B, Stbl, Tpset, D1, al_wrap((B1 - 1)));
                                    false -> case al_truthy(xar_t21_len_lit_p(B)) of
                                        true -> xar_t21_len_node_ok_p(A, Stbl, Tpset, D1, al_wrap((B1 - 1)));
                                        false -> al_cons(nil, B1)
                                    end
                                end;
                                false -> al_cons(nil, B1)
                            end
                        end
                    end;
                    false -> al_cons(nil, B1)
                end
            end
        end
    end.

%% Return true when `x` is a compound linear length expression (`+`/`-`/`*`) valid under `stbl`/`tpset`.
% -spec xar_t21_compound_len_p(any(), any(), any()) -> boolean().
xar_t21_compound_len_p(X, Stbl, Tpset) ->
    case al_truthy(xar_t21_len_shape_p(X)) of
        true ->
            al_car(xar_t21_len_node_ok_p(X, Stbl, Tpset, 0, 32));
        false -> nil
    end.

%% Print a compound length expression in lowercase canonical S-exp form (`(+ m n)`) for `xar-t12-len-ident`.
% -spec xar_t21_len_raw_str(any()) -> string().
xar_t21_len_raw_str(X) ->
    case al_truthy(xar_t21_len_lit_p(X)) of
        true -> al_str(X);
        false -> case (is_atom(X) andalso (not (X =:= nil orelse X =:= [])) andalso (not (X =:= true))) of
            true -> string:lowercase(al_str(X));
            false -> case ((is_list(X) andalso X =/= []) andalso al_truthy(xar_proper_list_p(X))) of
                true -> ("(" ++ string:lowercase(al_str(al_car(X))) ++ " " ++ string_join(xar_map_list(al_cdr(X), fun xar_t21_len_raw_str/1), " ") ++ ")");
                false -> ""
            end
        end
    end.

%% Check whether byte `b` is an ASCII identifier character inside a printed compound length string.
% local
% -spec xar_t21_ident_byte_p(integer()) -> boolean().
xar_t21_ident_byte_p(B) ->
    (((B >= 97) andalso (B =< 122)) orelse
        ((B >= 65) andalso (B =< 90)) orelse
        ((B >= 48) andalso (B =< 57)) orelse
        (B =:= 95) orelse
        (B =:= 45)).

%% Advance past one identifier token inside a printed compound length string.
% local
% -spec xar_t21_scan_ident_end(string(), integer(), integer()) -> integer().
xar_t21_scan_ident_end(S, I, N) ->
    case ((I < N) andalso al_truthy(xar_t21_ident_byte_p(al_at(S, I)))) of
        true -> xar_t21_scan_ident_end(S, al_wrap((I + 1)), N);
        false -> I
    end.

%% Pascal-case every variable identifier token inside a printed compound length string `(+ m n)` -> `(+ M N)`.
% local
% -spec xar_t21_len_ident_loop(string(), integer(), integer(), any(), list(string())) -> string().
xar_t21_len_ident_loop(S, I, N, Kw, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            B = al_at(S, I),
            case (((B >= 97) andalso (B =< 122)) orelse ((B >= 65) andalso (B =< 90)) orelse (B =:= 95)) of
                true ->
                    J = xar_t21_scan_ident_end(S, I, N),
                    Tok = al_sub(S, I, J),
                    xar_t21_len_ident_loop(S, J, N, Kw, al_cons(xar_pascal_ident(Tok, Kw), Acc));
                false -> xar_t21_len_ident_loop(S, al_wrap((I + 1)), N, Kw, al_cons(al_sub(S, I, al_wrap((I + 1))), Acc))
            end
    end.

%% Format a symbolic or compound length string for target provenance comments, keeping compound structure intact.
% -spec xar_t21_len_ident(string(), any()) -> string().
xar_t21_len_ident(S, Kw) ->
    case ((al_len(S) > 0) andalso (al_at(S, 0) =:= 40)) of
        true -> xar_t21_len_ident_loop(S, 0, al_len(S), Kw, nil);
        false -> case (al_len(S) =:= 0) of
            true -> S;
            false -> xar_pascal_ident(S, Kw)
        end
    end.

%% Recognize the six Pillar C vector builtins and return their fixed arity, or -1 for any other head.
% local
% -spec xar_t21_vecop_arity(string()) -> integer().
xar_t21_vecop_arity(Hn) ->
    case ((Hn =:= "vec-append") orelse
        (Hn =:= "vec-push") orelse
        (Hn =:= "vec-take") orelse
        (Hn =:= "vec-drop")) of
        true -> 2;
        false -> case (Hn =:= "vec-sub") of
            true -> 3;
            false -> case (Hn =:= "vec-tail") of
                true -> 1;
                false -> -1
            end
        end
    end.

%% Fast O(N) scan checking whether `forms` mentions any of the six Pillar C vector builtins outside quotes.
% local
% -spec xar_t21_forms_has_vecop_p(any()) -> boolean().
xar_t21_forms_has_vecop_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Cur = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_atom(Cur) andalso (not (Cur =:= nil orelse Cur =:= [])) andalso (not (Cur =:= true))) of
                true -> case (xar_t21_vecop_arity(string:lowercase(al_str(Cur))) > 0) of
                    true -> true;
                    false -> xar_t21_forms_has_vecop_p(Rem)
                end;
                false -> case (is_list(Cur) andalso Cur =/= []) of
                    true -> case (is_atom(al_car(Cur)) andalso
                        (not al_null(al_car(Cur))) andalso
                        ((string:lowercase(al_str(al_car(Cur))) =:= "quote") orelse
                            (string:lowercase(al_str(al_car(Cur))) =:= "quasiquote"))) of
                        true -> xar_t21_forms_has_vecop_p(Rem);
                        false -> xar_t21_forms_has_vecop_p([al_car(Cur) | al_cons(al_cdr(Cur), Rem)])
                    end;
                    false -> xar_t21_forms_has_vecop_p(Rem)
                end
            end
    end.

%% Qualify a lowercased declaration name with the enclosing module scope when inside a `(module ...)` body.
% local
% -spec xar_t21_scope_key(string(), string()) -> string().
xar_t21_scope_key(Scope, Nm) ->
    case (Scope =:= "") of
        true -> Nm;
        false -> (Scope ++ "/" ++ Nm)
    end.

%% Look up an indexed key (`"alias/"`, `"ret/"`, `"def/"`) in current module scope first, then top level.
% local
% -spec xar_t21_idx_get(any(), string(), string(), string()) -> any().
xar_t21_idx_get(Idx, Pfx, Nm, Scope) ->
    Hit = case ((Scope =:= "") orelse (bytes_find_byte(Nm, 0, 47) >= 0)) of
        true -> nil;
        false -> maps:get((Pfx ++ Scope ++ "/" ++ Nm), Idx, nil)
    end,
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> Hit;
        false -> maps:get((Pfx ++ Nm), Idx, nil)
    end.

%% Register struct field accessors (`<skey>-<field> -> fty`) in `idx` for family inference on field reads.
% local
% -spec xar_t21_index_struct_fields(any(), string(), any()) -> any().
xar_t21_index_struct_fields(Fields, Skey, Idx) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Idx;
        false ->
            {values, Fsym, HasTy, Ty} = xar_split_typed_item(al_car(Fields)),
            Fl = string:lowercase(al_str(Fsym)),
            I1 = case al_truthy(HasTy) of
                true -> al_put(Idx, ("ret/" ++ Skey ++ "-" ++ Fl), Ty);
                false -> Idx
            end,
            xar_t21_index_struct_fields(al_cdr(Fields), Skey, I1)
    end.

%% Index top-level and module declarations (`type` aliases, `def` return types & shadow defs, `struct` fields, `trait` methods).
% local
% -spec xar_t21_build_idx(any(), string(), any()) -> any().
xar_t21_build_idx(Forms, Scope, Idx) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Idx;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F))))) of
                true -> xar_t21_build_idx(Rem, Scope, Idx);
                false ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    Flen = xar_proper_list_len(F),
                    case ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                        true -> xar_t21_build_idx(
                            Rem,
                            Scope,
                            xar_t21_build_idx(al_cdr(al_cdr(F)), string:lowercase(al_str(al_car(al_cdr(F)))), Idx)
                        );
                        false -> case ((Hn =:= "type") andalso (Flen =:= 3)) of
                            true -> {values, _Ts, Traw, _Tps} = xar_split_type_hdr(al_car(al_cdr(F))),
                            xar_t21_build_idx(
                                Rem,
                                Scope,
                                al_put(Idx, ("alias/" ++ xar_t21_scope_key(Scope, string:lowercase(Traw))), al_nth(2, F))
                            );
                            false -> case ((Flen >= 3) andalso
                                ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) andalso
                                al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                                true -> {values, _Fs, Fraw, _Tps_1} = xar_split_fn_hdr(al_car(al_cdr(F))),
                                {values, HasRet, RawRet, _Hc, _Cs, _Rq, _En, _Dc, _Bd} = xar_split_defun_parts_ev(al_cdr(al_cdr(al_cdr(F))), nil),
                                Fk = xar_t21_scope_key(Scope, string:lowercase(Fraw)),
                                I1 = al_put(Idx, ("def/" ++ Fk), true),
                                I2 = case al_truthy(HasRet) of
                                    true -> al_put(I1, ("ret/" ++ Fk), RawRet);
                                    false -> I1
                                end,
                                xar_t21_build_idx(Rem, Scope, I2);
                                false -> case (((Hn =:= "struct") orelse (Hn =:= "defstruct")) andalso
                                    (Flen >= 2) andalso
                                    (is_atom(al_car(al_cdr(F))) orelse
                                        (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                    true -> {values, _Ss, Sraw, _Tps_2} = xar_split_type_hdr(al_car(al_cdr(F))),
                                    Sk = xar_t21_scope_key(Scope, string:lowercase(Sraw)),
                                    xar_t21_build_idx(Rem, Scope, xar_t21_index_struct_fields(al_cdr(al_cdr(F)), Sk, Idx));
                                    false -> case al_truthy(xar_impl_form_p(F)) of
                                        true -> xar_t21_build_idx(Rem, Scope, xar_t21_build_idx(xar_impl_members(F), Scope, Idx));
                                        false -> xar_t21_build_idx(Rem, Scope, Idx)
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Strip a leading `!` or `&` qualifier sigil from a lowercased type name.
% local
% -spec xar_t21_strip_sigil(string()) -> string().
xar_t21_strip_sigil(S) ->
    case ((al_len(S) > 1) andalso ((al_at(S, 0) =:= 33) orelse (al_at(S, 0) =:= 38))) of
        true -> al_sub(S, 1, al_len(S));
        false -> S
    end.

%% Map a bare lowercased type head (after stripping `!`/`&`) to one of the six vector family names, or nil.
% local
% -spec xar_t21_head_to_family(string()) -> any().
xar_t21_head_to_family(Nm) ->
    case ((Nm =:= "vec") orelse (Nm =:= "vector")) of
        true -> "vec";
        false -> case ((Nm =:= "i64-vec") orelse
            (Nm =:= "f64-vec") orelse
            (Nm =:= "f32-vec") orelse
            (Nm =:= "i32-vec") orelse
            (Nm =:= "u8-vec")) of
            true -> Nm;
            false -> nil
        end
    end.

%% Resolve a raw Alien type expression (following aliases and unwrapping refinements) to one of the six vector families, or nil.
% local
% -spec xar_t21_type_family(any(), any(), string(), integer()) -> any().
xar_t21_type_family(Ty, Idx, Scope, Depth) ->
    case ((Ty =:= nil orelse Ty =:= []) orelse (Depth >= 8)) of
        true -> nil;
        false -> case (is_atom(Ty) andalso (not (Ty =:= true))) of
            true -> Low = xar_t21_strip_sigil(string:lowercase(al_str(Ty))),
            Fam = xar_t21_head_to_family(Low),
            case (not (Fam =:= nil orelse Fam =:= [])) of
                true -> Fam;
                false ->
                    Al = xar_t21_idx_get(Idx, "alias/", Low, Scope),
                    case (not (Al =:= nil orelse Al =:= [])) of
                        true -> xar_t21_type_family(Al, Idx, Scope, al_wrap((Depth + 1)));
                        false -> nil
                    end
            end;
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty)) andalso (not al_null(al_car(Ty)))) of
                true -> Low_1 = xar_t21_strip_sigil(string:lowercase(al_str(al_car(Ty)))),
                Fam_1 = xar_t21_head_to_family(Low_1),
                case (not (Fam_1 =:= nil orelse Fam_1 =:= [])) of
                    true -> Fam_1;
                    false ->
                        Al_1 = xar_t21_idx_get(Idx, "alias/", Low_1, Scope),
                        case (not (Al_1 =:= nil orelse Al_1 =:= [])) of
                            true -> xar_t21_type_family(Al_1, Idx, Scope, al_wrap((Depth + 1)));
                            false -> case (al_pairp(al_cdr(Ty)) andalso
                                al_pairp(al_cdr(al_cdr(Ty))) andalso
                                is_atom(al_car(al_cdr(Ty))) andalso
                                al_pairp(al_car(al_cdr(al_cdr(Ty))))) of
                                true -> xar_t21_type_family(al_car(Ty), Idx, Scope, al_wrap((Depth + 1)));
                                false -> nil
                            end
                        end
                end;
                false -> nil
            end
        end
    end.

%% Human-readable label for a non-vector or unknown operand type in fail-closed diagnostics.
% local
% -spec xar_t21_nonvec_label(any(), any(), string(), integer()) -> string().
xar_t21_nonvec_label(Ty, Idx, Scope, Depth) ->
    case ((Ty =:= nil orelse Ty =:= []) orelse (Depth >= 8)) of
        true -> "unknown";
        false -> case (is_atom(Ty) andalso (not (Ty =:= true))) of
            true -> Low = string:lowercase(al_str(Ty)),
            case ((Low =:= "any") orelse (Low =:= "val")) of
                true -> "unknown";
                false ->
                    Al = xar_t21_idx_get(Idx, "alias/", xar_t21_strip_sigil(Low), Scope),
                    case (not (Al =:= nil orelse Al =:= [])) of
                        true -> xar_t21_nonvec_label(Al, Idx, Scope, al_wrap((Depth + 1)));
                        false -> Low
                    end
            end;
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty)) andalso (not al_null(al_car(Ty)))) of
                true -> string:lowercase(al_str(al_car(Ty)));
                false -> "unknown"
            end
        end
    end.

%% Infer the vector family produced by a built-in vector constructor or vector-preserving builtin head, or nil.
% local
% -spec xar_t21_builtin_ret_ty(string()) -> any().
xar_t21_builtin_ret_ty(Hn) ->
    case ((Hn =:= "vec") orelse
        (Hn =:= "__xa_vec_lit") orelse
        (Hn =:= "vec-make") orelse
        (Hn =:= "vec-set") orelse
        (Hn =:= "list->vec") orelse
        (Hn =:= "list-to-vec")) of
        true -> vec;
        false -> case ((Hn =:= "i64-vec-make") orelse (Hn =:= "i64-vec-from-list") orelse (Hn =:= "i64-vec-set")) of
            true -> 'i64-vec';
            false -> case ((Hn =:= "f64-vec-make") orelse
                (Hn =:= "f64-vec-from-list") orelse
                (Hn =:= "f64-vec-set") orelse
                (Hn =:= "f64-vec-add") orelse
                (Hn =:= "f64-vec-mul") orelse
                (Hn =:= "f64-vec-scale") orelse
                (Hn =:= "f64-vec-axpy")) of
                true -> 'f64-vec';
                false -> case ((Hn =:= "f32-vec-make") orelse
                    (Hn =:= "f32-vec-from-list") orelse
                    (Hn =:= "f32-vec-set") orelse
                    (Hn =:= "f32-vec-add") orelse
                    (Hn =:= "f32-vec-scale")) of
                    true -> 'f32-vec';
                    false -> case ((Hn =:= "i32-vec-make") orelse
                        (Hn =:= "i32-vec-from-list") orelse
                        (Hn =:= "i32-vec-set") orelse
                        (Hn =:= "i32-vec-add")) of
                        true -> 'i32-vec';
                        false -> case ((Hn =:= "u8-vec-make") orelse (Hn =:= "u8-vec-from-list") orelse (Hn =:= "u8-vec-set")) of
                            true -> 'u8-vec';
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Bind a list of `bind`/`mv-let` variables (possibly typed) into `vmap`.
% local
xar_t21_bind_vars(Vs, Vmap) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Vmap;
        false ->
            {values, Sym, Ht, Ty} = xar_split_let_lhs(al_car(Vs)),
            xar_t21_bind_vars(
                al_cdr(Vs),
                al_put(Vmap, string:lowercase(al_str(Sym)), case al_truthy(Ht) of
                    true -> Ty;
                    false -> nil
                end)
            )
    end.

%% Clear pattern-bound symbols from `vmap` (setting them to nil so they shadow outer names cleanly).
% local
xar_t21_shadow_pat(Pat, Vmap) ->
    case (is_atom(Pat) andalso (not (Pat =:= nil orelse Pat =:= [])) andalso (not (Pat =:= true))) of
        true -> S = string:lowercase(al_str(Pat)),
        case ((S =:= "_") orelse (S =:= "else") orelse (al_at(S, 0) =:= 58)) of
            true -> Vmap;
            false -> al_put(Vmap, S, nil)
        end;
        false -> case (is_list(Pat) andalso Pat =/= []) of
            true -> case (is_atom(al_car(Pat)) andalso
                (not al_null(al_car(Pat))) andalso
                (string:lowercase(al_str(al_car(Pat))) =:= "quote")) of
                true -> Vmap;
                false -> xar_t21_shadow_pat_list(al_cdr(Pat), Vmap)
            end;
            false -> Vmap
        end
    end.

%% Shadow every pattern variable across a sub-pattern list.
% local
xar_t21_shadow_pat_list(Ps, Vmap) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Vmap;
        false -> xar_t21_shadow_pat_list(al_cdr(Ps), xar_t21_shadow_pat(al_car(Ps), Vmap))
    end.

%% Walk a list of expressions under `vmap`, returning `(values new-exprs inferred-types)`.
% local
% -spec xar_t21_walk_exprs(any(), any(), any(), string(), string(), any(), any()) -> any().
xar_t21_walk_exprs(Xs, Vmap, Idx, Scope, Lang, AccE, AccT) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> {values, lists:reverse(AccE), lists:reverse(AccT)};
        false ->
            {values, E, Ty} = xar_t21_walk_expr(al_car(Xs), Vmap, Idx, Scope, Lang),
            xar_t21_walk_exprs(al_cdr(Xs), Vmap, Idx, Scope, Lang, al_cons(E, AccE), al_cons(Ty, AccT))
    end.

%% Walk `let` / `let*` / `par-let` bindings, propagating declared or inferred RHS types into `inner`.
% local
% -spec xar_t21_walk_let(any(), any(), any(), boolean(), any(), string(), string(), any()) -> any().
xar_t21_walk_let(Bs, Outer, Inner, Star, Idx, Scope, Lang, Acc) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> {values, lists:reverse(Acc), Inner};
        false ->
            B = al_car(Bs),
            case (not ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)))) of
                true -> xar_t21_walk_let(al_cdr(Bs), Outer, Inner, Star, Idx, Scope, Lang, al_cons(B, Acc));
                false ->
                    {values, Sym, Ht, Dty} = xar_split_let_lhs(al_car(B)),
                    {values, E, Ity} = xar_t21_walk_expr(
                        al_car(al_cdr(B)),
                        case al_truthy(Star) of
                            true -> Inner;
                            false -> Outer
                        end,
                        Idx,
                        Scope,
                        Lang
                    ),
                    Ty = case al_truthy(Ht) of
                        true -> Dty;
                        false -> Ity
                    end,
                    xar_t21_walk_let(
                        al_cdr(Bs),
                        Outer,
                        al_put(Inner, string:lowercase(al_str(Sym)), Ty),
                        Star,
                        Idx,
                        Scope,
                        Lang,
                        al_cons([al_car(B) | al_cons(E, al_cdr(al_cdr(B)))], Acc)
                    )
            end
    end.

%% Walk `cond`, `case`, or `match` clauses, respecting pattern binder shadowing in `match`.
% local
% -spec xar_t21_walk_clauses(any(), string(), any(), any(), string(), string(), any()) -> any().
xar_t21_walk_clauses(Cls, Mode, Vmap, Idx, Scope, Lang, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cls),
            case (not (is_list(C) andalso C =/= [])) of
                true -> xar_t21_walk_clauses(al_cdr(Cls), Mode, Vmap, Idx, Scope, Lang, al_cons(C, Acc));
                false ->
                    Vm1 = case (Mode =:= "match") of
                        true -> xar_t21_shadow_pat(al_car(C), Vmap);
                        false -> Vmap
                    end,
                    {values, Hd, _Ht} = case (Mode =:= "cond") of
                        true -> xar_t21_walk_expr(al_car(C), Vmap, Idx, Scope, Lang);
                        false -> {values, al_car(C), nil}
                    end,
                    {values, Bs, _Ts} = xar_t21_walk_exprs(al_cdr(C), Vm1, Idx, Scope, Lang, nil, nil),
                    xar_t21_walk_clauses(al_cdr(Cls), Mode, Vmap, Idx, Scope, Lang, al_cons(al_cons(Hd, Bs), Acc))
            end
    end.

%% Unwrap a nullable `(? T)` type when passing through `__xar_t18_nonnil`.
% local
xar_t21_unwrap_opt(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        is_atom(al_car(Ty)) andalso
        (string:lowercase(al_str(al_car(Ty))) =:= "?") andalso
        al_pairp(al_cdr(Ty))) of
        true -> al_car(al_cdr(Ty));
        false -> Ty
    end.

%% Lower an unshadowed Pillar C vector builtin call into `(__xar_t21_vecop op fam args...)`, failing closed when unknown or mismatched.
% local
% -spec xar_t21_lower_vecop(string(), any(), any(), any(), string(), string()) -> any().
xar_t21_lower_vecop(Hn, Es, Ts, Idx, Scope, Lang) ->
    Want = xar_t21_vecop_arity(Hn),
    Got = xar_proper_list_len(Es),
    case (not (Got =:= Want)) of
        true -> error(("render: " ++ Hn ++ " arity mismatch is not supported in " ++ Lang));
        false ->
            T0 = case (is_list(Ts) andalso Ts =/= []) of
                true -> al_car(Ts);
                false -> nil
            end,
            Fam0 = xar_t21_type_family(T0, Idx, Scope, 0),
            case (Fam0 =:= nil orelse Fam0 =:= []) of
                true -> error(("render: " ++ Hn ++ " on " ++ xar_t21_nonvec_label(T0, Idx, Scope, 0) ++ " is not supported in " ++ Lang));
                false -> case (Hn =:= "vec-append") of
                    true -> T1 = al_car(al_cdr(Ts)),
                    Fam1 = xar_t21_type_family(T1, Idx, Scope, 0),
                    case (Fam1 =:= nil orelse Fam1 =:= []) of
                        true -> error(("render: vec-append on " ++ xar_t21_nonvec_label(T1, Idx, Scope, 0) ++ " is not supported in " ++ Lang));
                        false -> case (not (Fam0 =:= Fam1)) of
                            true -> error(("render: vec-append on " ++ Fam0 ++ " and " ++ Fam1 ++ " is not supported in " ++ Lang));
                            false -> {values, ['__xar_t21_vecop' | [Hn | al_cons(Fam0, Es)]], T0}
                        end
                    end;
                    false -> {values, ['__xar_t21_vecop' | [Hn | al_cons(Fam0, Es)]], T0}
                end
            end
    end.

%% Walk one expression for Pillar C vector builtins, preserving all metadata slots of T15/T18/T18B markers.
% local
% -spec xar_t21_walk_expr(any(), any(), any(), string(), string()) -> any().
xar_t21_walk_expr(X, Vmap, Idx, Scope, Lang) ->
    case (X =:= nil orelse X =:= []) of
        true -> {values, nil, nil};
        false -> case (X =:= true) of
            true -> {values, true, bool};
            false -> case is_number(X) of
                true -> {values, X, case is_float(X) of
    true -> f64;
    false -> i64
end};
                false -> case is_list(X) of
                    true -> {values, X, str};
                    false -> case is_atom(X) of
                        true -> {values, X, maps:get(string:lowercase(al_str(X)), Vmap, nil)};
                        false -> case (not ((is_list(X) andalso X =/= []) andalso
                            al_truthy(xar_proper_list_p(X)) andalso
                            is_atom(al_car(X)) andalso
                            (not al_null(al_car(X))))) of
                            true -> case (is_list(X) andalso X =/= []) of
                                true ->
                                    {values, Es, _Ts} = xar_t21_walk_exprs(X, Vmap, Idx, Scope, Lang, nil, nil),
                                    {values, Es, nil};
                                false -> {values, X, nil}
                            end;
                            false -> Hd = al_car(X),
                            Hn = string:lowercase(al_str(al_car(X))),
                            case ((Hn =:= "quote") orelse (Hn =:= "quasiquote")) of
                                true -> {values, X, nil};
                                false -> case ((Hn =:= "->>") andalso
                                    (not maps:is_key("->>", Vmap)) andalso
                                    al_truthy(xar_t21_forms_has_vecop_p([al_cdr(X)]))) of
                                    true -> xar_t21_walk_expr(xar_desugar_thread(al_cdr(X), nil), Vmap, Idx, Scope, Lang);
                                    false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso al_pairp(al_cdr(X))) of
                                        true -> {values, Bs, Vm2} = xar_t21_walk_let(al_car(al_cdr(X)), Vmap, Vmap, (Hn =:= "let*"), Idx, Scope, Lang, nil),
                                        {values, Es_1, Ts} = xar_t21_walk_exprs(al_cdr(al_cdr(X)), Vm2, Idx, Scope, Lang, nil, nil),
                                        {values, [Hd | al_cons(Bs, Es_1)], case (Ts =:= nil orelse Ts =:= []) of
    true -> nil;
    false -> al_car(lists:reverse(Ts))
end};
                                        false -> case (((Hn =:= "bind") orelse (Hn =:= "mv-let")) andalso
                                            al_pairp(al_cdr(X)) andalso
                                            al_pairp(al_cdr(al_cdr(X)))) of
                                            true -> {values, Rhs, _Rt} = xar_t21_walk_expr(al_nth(2, X), Vmap, Idx, Scope, Lang),
                                            Vm2_1 = xar_t21_bind_vars(al_car(al_cdr(X)), Vmap),
                                            {values, Es_2, Ts_1} = xar_t21_walk_exprs(al_cdr(al_cdr(al_cdr(X))), Vm2_1, Idx, Scope, Lang, nil, nil),
                                            {values, [Hd | [al_car(al_cdr(X)) | al_cons(Rhs, Es_2)]], case (Ts_1 =:= nil orelse Ts_1 =:= []) of
    true -> nil;
    false -> al_car(lists:reverse(Ts_1))
end};
                                            false -> case ((Hn =:= "lambda") andalso al_pairp(al_cdr(X))) of
                                                true -> Vm2_2 = xar_t18b_bind_params(al_car(al_cdr(X)), Vmap),
                                                {values, Es_3, _Ts_1} = xar_t21_walk_exprs(al_cdr(al_cdr(X)), Vm2_2, Idx, Scope, Lang, nil, nil),
                                                {values, [Hd | al_cons(al_car(al_cdr(X)), Es_3)], nil};
                                                false -> case ((Hn =:= "if") andalso (xar_proper_list_len(X) >= 3)) of
                                                    true -> {values, Es_4, Ts_2} = xar_t21_walk_exprs(al_cdr(X), Vmap, Idx, Scope, Lang, nil, nil),
                                                    Ft = case al_pairp(al_cdr(Ts_2)) of
                                                        true -> xar_t21_type_family(al_car(al_cdr(Ts_2)), Idx, Scope, 0);
                                                        false -> nil
                                                    end,
                                                    Fe = case al_pairp(al_cdr(al_cdr(Ts_2))) of
                                                        true -> xar_t21_type_family(al_nth(2, Ts_2), Idx, Scope, 0);
                                                        false -> nil
                                                    end,
                                                    Rt = case ((not (Ft =:= nil orelse Ft =:= [])) andalso (Ft =:= Fe)) of
                                                        true -> al_car(al_cdr(Ts_2));
                                                        false -> nil
                                                    end,
                                                    {values, al_cons(Hd, Es_4), Rt};
                                                    false -> case ((Hn =:= "progn") orelse (Hn =:= "with-arena")) of
                                                        true -> {values, Es_5, Ts_3} = xar_t21_walk_exprs(al_cdr(X), Vmap, Idx, Scope, Lang, nil, nil),
                                                        {values, al_cons(Hd, Es_5), case (Ts_3 =:= nil orelse Ts_3 =:= []) of
    true -> nil;
    false -> al_car(lists:reverse(Ts_3))
end};
                                                        false -> case (Hn =:= "cond") of
                                                            true -> {values, al_cons(Hd, xar_t21_walk_clauses(al_cdr(X), "cond", Vmap, Idx, Scope, Lang, nil)), nil};
                                                            false -> case (((Hn =:= "case") orelse (Hn =:= "match")) andalso al_pairp(al_cdr(X))) of
                                                                true -> {values, Sc, _St} = xar_t21_walk_expr(al_car(al_cdr(X)), Vmap, Idx, Scope, Lang),
                                                                {values, [Hd | al_cons(Sc, xar_t21_walk_clauses(al_cdr(al_cdr(X)), Hn, Vmap, Idx, Scope, Lang, nil))], nil};
                                                                false -> case ((Hn =:= "__xar_t18_nonnil") andalso al_pairp(al_cdr(X))) of
                                                                    true -> {values, E2, T2} = xar_t21_walk_expr(al_car(al_cdr(X)), Vmap, Idx, Scope, Lang),
                                                                    {values, [Hd, E2], xar_t21_unwrap_opt(T2)};
                                                                    false -> case ((Hn =:= "__xar_t18_as") andalso al_pairp(al_cdr(X)) andalso al_pairp(al_cdr(al_cdr(X)))) of
                                                                        true -> {values, E2_1, _T2} = xar_t21_walk_expr(al_nth(2, X), Vmap, Idx, Scope, Lang),
                                                                        {values, [Hd, al_car(al_cdr(X)), E2_1], al_car(al_cdr(X))};
                                                                        false -> case ((Hn =:= "__xar_t18b_dyn_pack") orelse
                                                                            (Hn =:= "__xar_t18b_dyn_call") orelse
                                                                            (Hn =:= "__xar_t15_call") orelse
                                                                            (Hn =:= "__xar_t15_generic") orelse
                                                                            (Hn =:= "__xar_t18_kind") orelse
                                                                            (Hn =:= "__xar_t18_nominal")) of
                                                                            true -> case al_pairp(al_cdr(X)) of
                                                                                true ->
                                                                                    {values, Es_6, _Ts_2} = xar_t21_walk_exprs(al_cdr(al_cdr(X)), Vmap, Idx, Scope, Lang, nil, nil),
                                                                                    {values, [Hd | al_cons(al_car(al_cdr(X)), Es_6)], nil};
                                                                                false -> {values, X, nil}
                                                                            end;
                                                                            false -> case ((Hn =:= "__xar_t18_field") andalso (xar_proper_list_len(X) =:= 4)) of
                                                                                true -> {values, E2_2, _T2_1} = xar_t21_walk_expr(al_nth(2, X), Vmap, Idx, Scope, Lang),
                                                                                {values, [Hd, al_car(al_cdr(X)), E2_2, al_nth(3, X)], nil};
                                                                                false -> {values, Es_7, Ts_4} = xar_t21_walk_exprs(al_cdr(X), Vmap, Idx, Scope, Lang, nil, nil),
                                                                                IsVecop = ((xar_t21_vecop_arity(Hn) > 0) andalso
                                                                                    (not maps:is_key(Hn, Vmap)) andalso
                                                                                    al_null(xar_t21_idx_get(Idx, "def/", Hn, Scope))),
                                                                                case al_truthy(IsVecop) of
                                                                                    true -> xar_t21_lower_vecop(Hn, Es_7, Ts_4, Idx, Scope, Lang);
                                                                                    false ->
                                                                                        Bty = case maps:is_key(Hn, Vmap) of
                                                                                            true -> nil;
                                                                                            false -> xar_t21_builtin_ret_ty(Hn)
                                                                                        end,
                                                                                        {values, al_cons(Hd, Es_7), case (not (Bty =:= nil orelse Bty =:= [])) of
    true -> Bty;
    false -> case maps:is_key(Hn, Vmap) of
        true -> nil;
        false -> xar_t21_idx_get(Idx, "ret/", Hn, Scope)
    end
end}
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
                    end
                end
            end
        end
    end.

%% Split a `def` tail past optional `-> ret`, `!caps`, and `requires`/`ensures`/`decreases` clauses into `(values pre body)`.
% local
xar_t21_split_def_prefix(Rest, Acc) ->
    case (not (is_list(Rest) andalso Rest =/= [])) of
        true -> {values, lists:reverse(Acc), nil};
        false -> case (is_atom(al_car(Rest)) andalso
            (al_car(Rest) =:= '->') andalso
            al_pairp(al_cdr(Rest)) andalso
            al_pairp(al_cdr(al_cdr(Rest)))) of
            true -> xar_t21_split_def_prefix(al_cdr(al_cdr(Rest)), [al_car(al_cdr(Rest)) | al_cons(al_car(Rest), Acc)]);
            false -> case (al_pairp(al_cdr(Rest)) andalso
                ((is_atom(al_car(Rest)) andalso
                        (not al_null(al_car(Rest))) andalso
                        (al_len(al_str(al_car(Rest))) > 1) andalso
                        (al_at(al_str(al_car(Rest)), 0) =:= 33)) orelse
                    (al_pairp(al_car(Rest)) andalso
                        is_atom(al_car(al_car(Rest))) andalso
                        (not al_null(al_car(al_car(Rest)))) andalso
                        (al_len(al_str(al_car(al_car(Rest)))) > 1) andalso
                        (al_at(al_str(al_car(al_car(Rest))), 0) =:= 33)))) of
                true -> xar_t21_split_def_prefix(al_cdr(Rest), al_cons(al_car(Rest), Acc));
                false -> case (al_pairp(al_cdr(Rest)) andalso
                    al_pairp(al_car(Rest)) andalso
                    is_atom(al_car(al_car(Rest))) andalso
                    (not al_null(al_car(al_car(Rest)))) andalso
                    al_truthy(begin
                        Ch = string:lowercase(al_str(al_car(al_car(Rest)))),
                        ((Ch =:= "requires") orelse (Ch =:= "ensures") orelse (Ch =:= "decreases"))
                    end)) of
                    true -> xar_t21_split_def_prefix(al_cdr(Rest), al_cons(al_car(Rest), Acc));
                    false -> {values, lists:reverse(Acc), Rest}
                end
            end
        end
    end.

%% Walk a `def`/`def-`/`defun`/`defun-local` body under its declared parameter types.
% local
% -spec xar_t21_walk_def(any(), any(), string(), string()) -> any().
xar_t21_walk_def(F, Idx, Scope, Lang) ->
    Params = al_nth(2, F),
    Vmap = xar_t18b_bind_params(Params, #{}),
    Rest = al_cdr(al_cdr(al_cdr(F))),
    {values, Pre, Body} = xar_t21_split_def_prefix(Rest, nil),
    {values, B2, _Ts} = xar_t21_walk_exprs(Body, Vmap, Idx, Scope, Lang, nil, nil),
    [al_car(F) | [al_car(al_cdr(F)) | al_cons(Params, xar_append_fast(Pre, B2))]].

%% Walk top-level and inline-module forms for Pillar C vector builtins.
% local
% -spec xar_t21_walk_forms(any(), any(), string(), string(), any()) -> any().
xar_t21_walk_forms(Forms, Idx, Scope, Lang, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F))))) of
                true -> {values, E2, _T} = xar_t21_walk_expr(F, #{}, Idx, Scope, Lang),
                xar_t21_walk_forms(Rem, Idx, Scope, Lang, al_cons(E2, Acc));
                false -> Hn = string:lowercase(al_str(al_car(F))),
                Flen = xar_proper_list_len(F),
                case ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                    true -> Body2 = xar_t21_walk_forms(al_cdr(al_cdr(F)), Idx, string:lowercase(al_str(al_car(al_cdr(F)))), Lang, nil),
                    xar_t21_walk_forms(
                        Rem,
                        Idx,
                        Scope,
                        Lang,
                        al_cons([al_car(F) | al_cons(al_car(al_cdr(F)), Body2)], Acc)
                    );
                    false -> case ((Flen >= 3) andalso
                        ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) andalso
                        al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                        true -> xar_t21_walk_forms(Rem, Idx, Scope, Lang, al_cons(xar_t21_walk_def(F, Idx, Scope, Lang), Acc));
                        false -> case al_truthy(xar_impl_form_p(F)) of
                            true -> Mems = xar_impl_members(F),
                            Mems2 = xar_t21_walk_forms(Mems, Idx, Scope, Lang, nil),
                            Nf = case (al_cdr(al_cdr(F)) =:= Mems) of
                                true -> [al_car(F) | al_cons(al_car(al_cdr(F)), Mems2)];
                                false -> [al_car(F) | [al_car(al_cdr(F)) | al_cons(al_nth(2, F), Mems2)]]
                            end,
                            xar_t21_walk_forms(Rem, Idx, Scope, Lang, al_cons(Nf, Acc));
                            false -> case ((Hn =:= "struct") orelse
                                (Hn =:= "defstruct") orelse
                                (Hn =:= "data") orelse
                                (Hn =:= "type") orelse
                                (Hn =:= "trait") orelse
                                (Hn =:= "import") orelse
                                (Hn =:= "export") orelse
                                (Hn =:= "defmacro")) of
                                true -> xar_t21_walk_forms(Rem, Idx, Scope, Lang, al_cons(F, Acc));
                                false -> {values, E2_1, _T_1} = xar_t21_walk_expr(F, #{}, Idx, Scope, Lang),
                                xar_t21_walk_forms(Rem, Idx, Scope, Lang, al_cons(E2_1, Acc))
                            end
                        end
                    end
                end
            end
    end.

%% Entry point called by `xar-t11-prepare`: lower Pillar C vector builtins with six-family checking and fail-closed diagnostics.
% -spec xar_t21_prepare_vecops(any(), string()) -> any().
xar_t21_prepare_vecops(Forms, Lang) ->
    case (not al_truthy(xar_t21_forms_has_vecop_p([Forms]))) of
        true -> Forms;
        false ->
            Idx = xar_t21_build_idx(Forms, "", #{}),
            xar_t21_walk_forms(Forms, Idx, "", Lang, nil)
    end.

%% Map `(op, fam)` to the checked Python or Erlang helper function name.
% local
% -spec xar_t21_snake_helper(string(), string(), boolean()) -> string().
xar_t21_snake_helper(Op, Fam, IsErl) ->
    case (Op =:= "vec-append") of
        true -> case al_truthy(IsErl) of
            true -> case (Fam =:= "u8-vec") of
                true -> "al_vec_append_u8";
                false -> case ((Fam =:= "i32-vec") orelse (Fam =:= "f32-vec")) of
                    true -> "al_vec_append32";
                    false -> "al_vec_append"
                end
            end;
            false -> case (Fam =:= "i64-vec") of
                true -> "al_i64_vec_append";
                false -> case (Fam =:= "f64-vec") of
                    true -> "al_f64_vec_append";
                    false -> case (Fam =:= "f32-vec") of
                        true -> "al_f32_vec_append";
                        false -> case (Fam =:= "i32-vec") of
                            true -> "al_i32_vec_append";
                            false -> case (Fam =:= "u8-vec") of
                                true -> "al_u8_vec_append";
                                false -> "al_vec_append"
                            end
                        end
                    end
                end
            end
        end;
        false -> case (Op =:= "vec-push") of
            true -> case (Fam =:= "i64-vec") of
                true -> "al_i64_vec_push";
                false -> case (Fam =:= "f64-vec") of
                    true -> "al_f64_vec_push";
                    false -> case (Fam =:= "f32-vec") of
                        true -> "al_f32_vec_push";
                        false -> case (Fam =:= "i32-vec") of
                            true -> "al_i32_vec_push";
                            false -> case (Fam =:= "u8-vec") of
                                true -> "al_u8_vec_push";
                                false -> "al_vec_push"
                            end
                        end
                    end
                end
            end;
            false -> case (Op =:= "vec-sub") of
                true -> "al_vec_sub";
                false -> case (Op =:= "vec-take") of
                    true -> "al_vec_take";
                    false -> case (Op =:= "vec-drop") of
                        true -> "al_vec_drop";
                        false -> "al_vec_tail"
                    end
                end
            end
        end
    end.

%% Map `(op, fam)` to the checked Rust helper function name.
% local
% -spec xar_t21_rust_helper(string(), string()) -> string().
xar_t21_rust_helper(Op, Fam) ->
    case (Op =:= "vec-append") of
        true -> case (Fam =:= "u8-vec") of
            true -> "al_vec_append_u8";
            false -> case ((Fam =:= "i32-vec") orelse (Fam =:= "f32-vec")) of
                true -> "al_vec_append_32";
                false -> "al_vec_append"
            end
        end;
        false -> case (Op =:= "vec-push") of
            true -> case (Fam =:= "i32-vec") of
                true -> "al_vec_push_i32";
                false -> case (Fam =:= "u8-vec") of
                    true -> "al_vec_push_u8";
                    false -> case (Fam =:= "f32-vec") of
                        true -> "al_vec_push_f32";
                        false -> "al_vec_push"
                    end
                end
            end;
            false -> case (Op =:= "vec-sub") of
                true -> "al_vec_sub";
                false -> case (Op =:= "vec-take") of
                    true -> "al_vec_take";
                    false -> case (Op =:= "vec-drop") of
                        true -> "al_vec_drop";
                        false -> "al_vec_tail"
                    end
                end
            end
        end
    end.

%% Map `(op, fam)` to the checked camelCase helper name for JS/TS, Go, Swift, or Kotlin.
% local
% -spec xar_t21_camel_helper(string(), string(), string()) -> string().
xar_t21_camel_helper(Op, Fam, Lang) ->
    case (Op =:= "vec-append") of
        true -> "alVecAppend";
        false -> case (Op =:= "vec-push") of
            true -> case (((Lang =:= "js") orelse (Lang =:= "ts")) andalso (Fam =:= "i64-vec")) of
                true -> "alVecPushI64";
                false -> case (((Lang =:= "go") orelse (Lang =:= "swift")) andalso (Fam =:= "i32-vec")) of
                    true -> "alVecPushI32";
                    false -> case (((Lang =:= "go") orelse (Lang =:= "swift")) andalso (Fam =:= "u8-vec")) of
                        true -> "alVecPushU8";
                        false -> case (((Lang =:= "go") orelse (Lang =:= "swift")) andalso (Fam =:= "f32-vec")) of
                            true -> "alVecPushF32";
                            false -> "alVecPush"
                        end
                    end
                end
            end;
            false -> case (Op =:= "vec-sub") of
                true -> "alVecSub";
                false -> case (Op =:= "vec-take") of
                    true -> "alVecTake";
                    false -> case (Op =:= "vec-drop") of
                        true -> "alVecDrop";
                        false -> "alVecTail"
                    end
                end
            end
        end
    end.

%% Render `(__xar_t21_vecop op fam args...)` for Python, JavaScript, TypeScript, and Rust.
% -spec xar_t21_render_pjtr(any(), any(), any(), string()) -> string().
xar_t21_render_pjtr(Args, Env, Stbl, Lang) ->
    Op = al_car(Args),
    Fam = al_car(al_cdr(Args)),
    Vals = xar_render_expr_list(al_cdr(al_cdr(Args)), Env, Stbl, Lang, nil),
    case (Lang =:= "py") of
        true -> (xar_t21_snake_helper(Op, Fam, nil) ++ "(" ++ string_join(Vals, ", ") ++ ")");
        false -> case ((Lang =:= "js") orelse (Lang =:= "ts")) of
            true -> (xar_t21_camel_helper(Op, Fam, Lang) ++ "(" ++ string_join(Vals, ", ") ++ ")");
            false -> Fn = xar_t21_rust_helper(Op, Fam),
            Raws = al_cdr(al_cdr(Args)),
            A0 = case al_truthy(xar_t21_rust_is_bor_var_p(al_car(Raws), Stbl)) of
                true -> al_car(Vals);
                false -> ("&(" ++ al_car(Vals) ++ ")")
            end,
            case (Op =:= "vec-append") of
                true -> A1 = case al_truthy(xar_t21_rust_is_bor_var_p(al_car(al_cdr(Raws)), Stbl)) of
                    true -> al_car(al_cdr(Vals));
                    false -> ("&(" ++ al_car(al_cdr(Vals)) ++ ")")
                end,
                (Fn ++ "(" ++ A0 ++ ", " ++ A1 ++ ")");
                false -> case (Op =:= "vec-tail") of
                    true -> (Fn ++ "(" ++ A0 ++ ")");
                    false -> (Fn ++ "(" ++ A0 ++ ", " ++ string_join(al_cdr(Vals), ", ") ++ ")")
                end
            end
        end
    end.

%% Render `(__xar_t21_vecop op fam args...)` for Go.
% -spec xar_t21_render_go(any(), any(), any()) -> string().
xar_t21_render_go(Args, Env, Stbl) ->
    Op = al_car(Args),
    Fam = al_car(al_cdr(Args)),
    Vals = xar_go_render_expr_list(al_cdr(al_cdr(Args)), Env, Stbl, nil),
    (xar_t21_camel_helper(Op, Fam, "go") ++ "(" ++ string_join(Vals, ", ") ++ ")").

%% Render `(__xar_t21_vecop op fam args...)` for C++20.
% -spec xar_t21_render_cpp(any(), any(), any()) -> string().
xar_t21_render_cpp(Args, Env, Stbl) ->
    Op = al_car(Args),
    Vals = xar_cpp_render_expr_list(al_cdr(al_cdr(Args)), Env, Stbl, nil),
    Fn = case (Op =:= "vec-append") of
        true -> "al_vec_append";
        false -> case (Op =:= "vec-push") of
            true -> "al_vec_push";
            false -> case (Op =:= "vec-sub") of
                true -> "al_vec_sub";
                false -> case (Op =:= "vec-take") of
                    true -> "al_vec_take";
                    false -> case (Op =:= "vec-drop") of
                        true -> "al_vec_drop";
                        false -> "al_vec_tail"
                    end
                end
            end
        end
    end,
    (Fn ++ "(" ++ string_join(Vals, ", ") ++ ")").

%% Render `(__xar_t21_vecop op fam args...)` for Erlang, returning `(values code used)`.
xar_t21_render_erl(Args, Env, Stbl) ->
    Op = al_car(Args),
    Fam = al_car(al_cdr(Args)),
    {values, Vals, U1} = xar_erl_expr_list(al_cdr(al_cdr(Args)), Env, Stbl, nil),
    {values, (xar_t21_snake_helper(Op, Fam, true) ++ "(" ++ string_join(Vals, ", ") ++ ")"), U1}.

%% Render `(__xar_t21_vecop op fam args...)` for Swift.
% -spec xar_t21_render_swift(any(), any(), any()) -> string().
xar_t21_render_swift(Args, Env, Stbl) ->
    Op = al_car(Args),
    Fam = al_car(al_cdr(Args)),
    Vals = xar_sw_render_expr_list(al_cdr(al_cdr(Args)), Env, Stbl, nil),
    (xar_t21_camel_helper(Op, Fam, "swift") ++ "(" ++ string_join(Vals, ", ") ++ ")").

%% Render `(__xar_t21_vecop op fam args...)` for Kotlin.
% -spec xar_t21_render_kotlin(any(), any(), any()) -> string().
xar_t21_render_kotlin(Args, Env, Stbl) ->
    Op = al_car(Args),
    Fam = al_car(al_cdr(Args)),
    Vals = xar_kt_render_expr_list(al_cdr(al_cdr(Args)), Env, Stbl, nil),
    (xar_t21_camel_helper(Op, Fam, "kotlin") ++ "(" ++ string_join(Vals, ", ") ++ ")").

%% Test whether `body` calls helper `name(` so preludes emit only referenced helpers.
% local
% -spec xar_t21_uses_p(string(), string()) -> boolean().
xar_t21_uses_p(Body, Name) ->
    xar_str_contains_p(Body, (Name ++ "(")).

%% Emit checked Python prelude helpers for all six vector families used in `body`.
% local
% -spec xar_t21_py_prelude(string()) -> string().
xar_t21_py_prelude(Body) ->
    UApp = xar_t21_uses_p(Body, "al_vec_append"),
    UAi64 = xar_t21_uses_p(Body, "al_i64_vec_append"),
    UAf64 = xar_t21_uses_p(Body, "al_f64_vec_append"),
    UAf32 = xar_t21_uses_p(Body, "al_f32_vec_append"),
    UAi32 = xar_t21_uses_p(Body, "al_i32_vec_append"),
    UAu8 = xar_t21_uses_p(Body, "al_u8_vec_append"),
    UP = xar_t21_uses_p(Body, "al_vec_push"),
    UPi64 = xar_t21_uses_p(Body, "al_i64_vec_push"),
    UPf64 = xar_t21_uses_p(Body, "al_f64_vec_push"),
    UPf32 = xar_t21_uses_p(Body, "al_f32_vec_push"),
    UPi32 = xar_t21_uses_p(Body, "al_i32_vec_push"),
    UPu8 = xar_t21_uses_p(Body, "al_u8_vec_push"),
    UTk = xar_t21_uses_p(Body, "al_vec_take"),
    UDr = xar_t21_uses_p(Body, "al_vec_drop"),
    UTl = xar_t21_uses_p(Body, "al_vec_tail"),
    USub = case xar_t21_uses_p(Body, "al_vec_sub") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case UTk of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case UDr of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> UTl end
            end
    end,
    UAnyApp = case UApp of
        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
        _ ->
            case UAi64 of
                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                _ ->
                    case UAf64 of
                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                        _ ->
                            case UAf32 of
                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                _ ->
                                    case UAi32 of AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8; _ -> UAu8 end
                            end
                    end
            end
    end,
    (case al_truthy(UAnyApp) of
    true -> ("def _al_vec_append_max(a, b, max_len):\n" ++ "    if not isinstance(a, list) or not isinstance(b, list): raise TypeError(\"vec-append: expected vector\")\n" ++ "    if len(a) + len(b) > max_len: raise IndexError(\"vector size limit exceeded\")\n" ++ "    return [*a, *b]\n");
    false -> ""
end ++ case al_truthy(UApp) of
    true -> "def al_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)\n";
    false -> ""
end ++ case al_truthy(UAi64) of
    true -> "def al_i64_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)\n";
    false -> ""
end ++ case al_truthy(UAf64) of
    true -> "def al_f64_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)\n";
    false -> ""
end ++ case al_truthy(UAf32) of
    true -> "def al_f32_vec_append(a, b): return _al_vec_append_max(a, b, 134217724)\n";
    false -> ""
end ++ case al_truthy(UAi32) of
    true -> "def al_i32_vec_append(a, b): return _al_vec_append_max(a, b, 134217724)\n";
    false -> ""
end ++ case al_truthy(UAu8) of
    true -> "def al_u8_vec_append(a, b): return _al_vec_append_max(a, b, 268435456)\n";
    false -> ""
end ++ case al_truthy(UP) of
    true -> ("def al_vec_push(v, x):\n" ++ "    if not isinstance(v, list): raise TypeError(\"vec-push: expected vector\")\n" ++ "    if len(v) >= 33554432: raise IndexError(\"vector size limit exceeded\")\n" ++ "    return [*v, x]\n");
    false -> ""
end ++ case al_truthy(UPi64) of
    true -> ("def al_i64_vec_push(v, x):\n" ++ "    if not isinstance(v, list): raise TypeError(\"vec-push: expected i64-vec\")\n" ++ "    if type(x) is not int or x < -(1 << 63) or x > (1 << 63) - 1: raise ValueError(\"i64 out of range\")\n" ++ "    if len(v) >= 33554432: raise IndexError(\"vector size limit exceeded\")\n" ++ "    return [*v, x]\n");
    false -> ""
end ++ case al_truthy(UPf64) of
    true -> ("def al_f64_vec_push(v, x):\n" ++ "    if not isinstance(v, list): raise TypeError(\"vec-push: expected f64-vec\")\n" ++ "    if type(x) not in (int, float): raise TypeError(\"f64-vec: expected number\")\n" ++ "    if len(v) >= 33554432: raise IndexError(\"vector size limit exceeded\")\n" ++ "    return [*v, float(x)]\n");
    false -> ""
end ++ case al_truthy(UPf32) of
    true -> ("def al_f32_vec_push(v, x):\n" ++ "    import math, struct\n" ++ "    if not isinstance(v, list): raise TypeError(\"vec-push: expected f32-vec\")\n" ++ "    if type(x) not in (int, float): raise TypeError(\"f32-vec: expected number\")\n" ++ "    fx = float(x)\n" ++ "    try: fx = struct.unpack(\"f\", struct.pack(\"f\", fx))[0]\n" ++ "    except OverflowError: fx = math.copysign(float(\"inf\"), fx)\n" ++ "    if len(v) >= 134217724: raise IndexError(\"vector size limit exceeded\")\n" ++ "    return [*v, fx]\n");
    false -> ""
end ++ case al_truthy(UPi32) of
    true -> ("def al_i32_vec_push(v, x):\n" ++ "    if not isinstance(v, list): raise TypeError(\"vec-push: expected i32-vec\")\n" ++ "    if type(x) is not int or x < -2147483648 or x > 2147483647: raise ValueError(\"i32 out of range\")\n" ++ "    if len(v) >= 134217724: raise IndexError(\"vector size limit exceeded\")\n" ++ "    return [*v, x]\n");
    false -> ""
end ++ case al_truthy(UPu8) of
    true -> ("def al_u8_vec_push(v, x):\n" ++ "    if not isinstance(v, list): raise TypeError(\"vec-push: expected u8-vec\")\n" ++ "    if type(x) is not int or x < 0 or x > 255: raise ValueError(\"u8 out of range\")\n" ++ "    if len(v) >= 268435456: raise IndexError(\"vector size limit exceeded\")\n" ++ "    return [*v, x]\n");
    false -> ""
end ++ case al_truthy(USub) of
    true -> ("def al_vec_sub(v, lo, hi):\n" ++ "    if not isinstance(v, list): raise TypeError(\"vec-sub: expected vector\")\n" ++ "    if type(lo) is not int or type(hi) is not int: raise TypeError(\"vec-sub: expected integer bounds\")\n" ++ "    if lo < 0 or hi < lo or hi > len(v): raise IndexError(\"Index out of bounds\")\n" ++ "    return v[lo:hi]\n");
    false -> ""
end ++ case al_truthy(UTk) of
    true -> ("def al_vec_take(v, k):\n" ++ "    if not isinstance(v, list): raise TypeError(\"vec-take: expected vector\")\n" ++ "    if type(k) is not int: raise TypeError(\"vec-take: expected integer\")\n" ++ "    return al_vec_sub(v, 0, k)\n");
    false -> ""
end ++ case al_truthy(UDr) of
    true -> ("def al_vec_drop(v, k):\n" ++ "    if not isinstance(v, list): raise TypeError(\"vec-drop: expected vector\")\n" ++ "    if type(k) is not int: raise TypeError(\"vec-drop: expected integer\")\n" ++ "    return al_vec_sub(v, k, len(v))\n");
    false -> ""
end ++ case al_truthy(UTl) of
    true -> ("def al_vec_tail(v):\n" ++ "    if not isinstance(v, list): raise TypeError(\"vec-tail: expected vector\")\n" ++ "    return al_vec_sub(v, 1, len(v))\n");
    false -> ""
end).

%% Emit checked family-preserving JavaScript or TypeScript prelude helpers for `alVecAppend` / `alVecPush*` / `alVecSub*`.
% local
% -spec xar_t21_jsts_prelude(string(), boolean()) -> string().
xar_t21_jsts_prelude(Body, Ts) ->
    UApp = xar_t21_uses_p(Body, "alVecAppend"),
    UP = xar_t21_uses_p(Body, "alVecPush"),
    UPi64 = xar_t21_uses_p(Body, "alVecPushI64"),
    UTk = xar_t21_uses_p(Body, "alVecTake"),
    UDr = xar_t21_uses_p(Body, "alVecDrop"),
    UTl = xar_t21_uses_p(Body, "alVecTail"),
    USub = case xar_t21_uses_p(Body, "alVecSub") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case UTk of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case UDr of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> UTl end
            end
    end,
    UMax = case UApp of
        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
        _ ->
            case UP of AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5; _ -> USub end
    end,
    A = case al_truthy(Ts) of
        true -> ": any";
        false -> ""
    end,
    R = case al_truthy(Ts) of
        true -> ": any";
        false -> ""
    end,
    (case al_truthy(UMax) of
    true ->
        ("function _alVecMax(v" ++ A ++ ")" ++ case al_truthy(Ts) of
    true -> ": number";
    false -> ""
end ++ " {\n" ++ "  if (Array.isArray(v) || v instanceof Float64Array) return 33554432;\n" ++ "  if (v instanceof Float32Array || v instanceof Int32Array) return 134217724;\n" ++ "  if (v instanceof Uint8Array) return 268435456;\n" ++ "  return -1;\n" ++ "}\n");
    false -> ""
end ++ case al_truthy(UApp) of
    true ->
        (case al_truthy(Ts) of
    true -> ("function alVecAppend(a: Readonly<Float64Array>, b: Readonly<Float64Array>): Float64Array;\n" ++ "function alVecAppend(a: Readonly<Float32Array>, b: Readonly<Float32Array>): Float32Array;\n" ++ "function alVecAppend(a: Readonly<Int32Array>, b: Readonly<Int32Array>): Int32Array;\n" ++ "function alVecAppend(a: Readonly<Uint8Array>, b: Readonly<Uint8Array>): Uint8Array;\n" ++ "function alVecAppend<T>(a: readonly T[], b: readonly T[]): T[];\n");
    false -> ""
end ++ "function alVecAppend(a" ++ A ++ ", b" ++ A ++ ")" ++ R ++ " {\n" ++ "  const maxLen = _alVecMax(a);\n" ++ "  if (maxLen < 0) throw new TypeError(\"vec-append: expected vector\");\n" ++ "  if (_alVecMax(b) < 0 || a.constructor !== b.constructor) throw new TypeError(\"vec-append: vector family mismatch\");\n" ++ "  if (a.length + b.length > maxLen) throw new RangeError(\"vector size limit exceeded\");\n" ++ "  if (Array.isArray(a)) return [...a, ...b];\n" ++ "  const out = new a.constructor(a.length + b.length);\n" ++ "  out.set(a, 0); out.set(b, a.length); return out;\n" ++ "}\n");
    false -> ""
end ++ case al_truthy(UP) of
    true ->
        (case al_truthy(Ts) of
    true -> ("function alVecPush(v: Readonly<Float64Array>, x: number | bigint): Float64Array;\n" ++ "function alVecPush(v: Readonly<Float32Array>, x: number | bigint): Float32Array;\n" ++ "function alVecPush(v: Readonly<Int32Array>, x: bigint): Int32Array;\n" ++ "function alVecPush(v: Readonly<Uint8Array>, x: bigint): Uint8Array;\n" ++ "function alVecPush<T>(v: readonly T[], x: T): T[];\n");
    false -> ""
end ++ "function alVecPush(v" ++ A ++ ", x" ++ A ++ ")" ++ R ++ " {\n" ++ "  const maxLen = _alVecMax(v);\n" ++ "  if (maxLen < 0) throw new TypeError(\"vec-push: expected vector\");\n" ++ "  if (Array.isArray(v)) {\n" ++ "    if (v.length >= maxLen) throw new RangeError(\"vector size limit exceeded\");\n" ++ "    return [...v, x];\n" ++ "  }\n" ++ "  let elem" ++ case al_truthy(Ts) of
    true -> ": number";
    false -> ""
end ++ ";\n" ++ "  if (v instanceof Float64Array) {\n" ++ "    if (typeof x !== \"number\" && typeof x !== \"bigint\") throw new TypeError(\"f64-vec: expected number\");\n" ++ "    elem = Number(x);\n" ++ "  } else if (v instanceof Float32Array) {\n" ++ "    if (typeof x !== \"number\" && typeof x !== \"bigint\") throw new TypeError(\"f32-vec: expected number\");\n" ++ "    elem = Math.fround(Number(x));\n" ++ "  } else if (v instanceof Int32Array) {\n" ++ "    if (typeof x !== \"bigint\" || x < -2147483648n || x > 2147483647n) throw new RangeError(\"i32 out of range\");\n" ++ "    elem = Number(x);\n" ++ "  } else {\n" ++ "    if (typeof x !== \"bigint\" || x < 0n || x > 255n) throw new RangeError(\"u8 out of range\");\n" ++ "    elem = Number(x);\n" ++ "  }\n" ++ "  if (v.length >= maxLen) throw new RangeError(\"vector size limit exceeded\");\n" ++ "  const out = new v.constructor(v.length + 1);\n" ++ "  out.set(v, 0); out[v.length] = elem; return out;\n" ++ "}\n");
    false -> ""
end ++ case al_truthy(UPi64) of
    true ->
        ("function alVecPushI64(v" ++ case al_truthy(Ts) of
    true -> ": readonly bigint[]";
    false -> ""
end ++ ", x" ++ case al_truthy(Ts) of
    true -> ": bigint";
    false -> ""
end ++ ")" ++ case al_truthy(Ts) of
    true -> ": bigint[]";
    false -> ""
end ++ " {\n" ++ "  if (!Array.isArray(v)) throw new TypeError(\"vec-push: expected i64-vec\");\n" ++ "  if (typeof x !== \"bigint\" || x < -9223372036854775808n || x > 9223372036854775807n) throw new RangeError(\"i64 out of range\");\n" ++ "  if (v.length >= 33554432) throw new RangeError(\"vector size limit exceeded\");\n" ++ "  return [...v, x];\n" ++ "}\n");
    false -> ""
end ++ case al_truthy(USub) of
    true ->
        (case al_truthy(Ts) of
    true -> ("function alVecSub(v: Readonly<Float64Array>, lo: bigint, hi: bigint): Float64Array;\n" ++ "function alVecSub(v: Readonly<Float32Array>, lo: bigint, hi: bigint): Float32Array;\n" ++ "function alVecSub(v: Readonly<Int32Array>, lo: bigint, hi: bigint): Int32Array;\n" ++ "function alVecSub(v: Readonly<Uint8Array>, lo: bigint, hi: bigint): Uint8Array;\n" ++ "function alVecSub<T>(v: readonly T[], lo: bigint, hi: bigint): T[];\n");
    false -> ""
end ++ "function alVecSub(v" ++ A ++ ", lo" ++ A ++ ", hi" ++ A ++ ")" ++ R ++ " {\n" ++ "  if (_alVecMax(v) < 0) throw new TypeError(\"vec-sub: expected vector\");\n" ++ "  if (typeof lo !== \"bigint\" || typeof hi !== \"bigint\") throw new TypeError(\"index must be an integer\");\n" ++ "  const i = Number(lo), j = Number(hi);\n" ++ "  if (i < 0 || j < i || j > v.length) throw new RangeError(\"Index out of bounds\");\n" ++ "  return Array.isArray(v) ? v.slice(i, j) : new v.constructor(v.subarray(i, j));\n" ++ "}\n");
    false -> ""
end ++ case al_truthy(UTk) of
    true ->
        (case al_truthy(Ts) of
    true -> ("function alVecTake(v: Readonly<Float64Array>, k: bigint): Float64Array;\n" ++ "function alVecTake(v: Readonly<Float32Array>, k: bigint): Float32Array;\n" ++ "function alVecTake(v: Readonly<Int32Array>, k: bigint): Int32Array;\n" ++ "function alVecTake(v: Readonly<Uint8Array>, k: bigint): Uint8Array;\n" ++ "function alVecTake<T>(v: readonly T[], k: bigint): T[];\n");
    false -> ""
end ++ "function alVecTake(v" ++ A ++ ", k" ++ A ++ ")" ++ R ++ " { return alVecSub(v, 0n, k); }\n");
    false -> ""
end ++ case al_truthy(UDr) of
    true ->
        (case al_truthy(Ts) of
    true -> ("function alVecDrop(v: Readonly<Float64Array>, k: bigint): Float64Array;\n" ++ "function alVecDrop(v: Readonly<Float32Array>, k: bigint): Float32Array;\n" ++ "function alVecDrop(v: Readonly<Int32Array>, k: bigint): Int32Array;\n" ++ "function alVecDrop(v: Readonly<Uint8Array>, k: bigint): Uint8Array;\n" ++ "function alVecDrop<T>(v: readonly T[], k: bigint): T[];\n");
    false -> ""
end ++ "function alVecDrop(v" ++ A ++ ", k" ++ A ++ ")" ++ R ++ " {\n" ++ "  if (_alVecMax(v) < 0) throw new TypeError(\"vec-drop: expected vector\");\n" ++ "  return alVecSub(v, k, BigInt(v.length));\n" ++ "}\n");
    false -> ""
end ++ case al_truthy(UTl) of
    true ->
        (case al_truthy(Ts) of
    true -> ("function alVecTail(v: Readonly<Float64Array>): Float64Array;\n" ++ "function alVecTail(v: Readonly<Float32Array>): Float32Array;\n" ++ "function alVecTail(v: Readonly<Int32Array>): Int32Array;\n" ++ "function alVecTail(v: Readonly<Uint8Array>): Uint8Array;\n" ++ "function alVecTail<T>(v: readonly T[]): T[];\n");
    false -> ""
end ++ "function alVecTail(v" ++ A ++ ")" ++ R ++ " {\n" ++ "  if (_alVecMax(v) < 0) throw new TypeError(\"vec-tail: expected vector\");\n" ++ "  return alVecSub(v, 1n, BigInt(v.length));\n" ++ "}\n");
    false -> ""
end).

%% Emit checked family-preserving Rust prelude helpers for `al_vec_*` used in `body`.
% local
% -spec xar_t21_rust_prelude(string()) -> string().
xar_t21_rust_prelude(Body) ->
    UA = xar_t21_uses_p(Body, "al_vec_append"),
    UA32 = xar_t21_uses_p(Body, "al_vec_append_32"),
    UAu8 = xar_t21_uses_p(Body, "al_vec_append_u8"),
    UP = xar_t21_uses_p(Body, "al_vec_push"),
    UPi32 = xar_t21_uses_p(Body, "al_vec_push_i32"),
    UPu8 = xar_t21_uses_p(Body, "al_vec_push_u8"),
    UPf32 = xar_t21_uses_p(Body, "al_vec_push_f32"),
    UTk = xar_t21_uses_p(Body, "al_vec_take"),
    UDr = xar_t21_uses_p(Body, "al_vec_drop"),
    UTl = xar_t21_uses_p(Body, "al_vec_tail"),
    USub = case xar_t21_uses_p(Body, "al_vec_sub") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case UTk of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case UDr of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> UTl end
            end
    end,
    (case (al_truthy(UA) orelse al_truthy(UA32) orelse al_truthy(UAu8)) of
    true -> "fn _al_vec_append_max<T: Clone>(a: &[T], b: &[T], max_len: usize) -> Vec<T> { if a.len().checked_add(b.len()).map_or(true, |n| n > max_len) { panic!(\"vector size limit exceeded\"); } [a, b].concat() }\n";
    false -> ""
end ++ case al_truthy(UA) of
    true -> "fn al_vec_append<T: Clone>(a: &[T], b: &[T]) -> Vec<T> { _al_vec_append_max(a, b, 33554432) }\n";
    false -> ""
end ++ case al_truthy(UA32) of
    true -> "fn al_vec_append_32<T: Clone>(a: &[T], b: &[T]) -> Vec<T> { _al_vec_append_max(a, b, 134217724) }\n";
    false -> ""
end ++ case al_truthy(UAu8) of
    true -> "fn al_vec_append_u8(a: &[u8], b: &[u8]) -> Vec<u8> { _al_vec_append_max(a, b, 268435456) }\n";
    false -> ""
end ++ case al_truthy(UP) of
    true -> "fn al_vec_push<T: Clone>(v: &[T], x: T) -> Vec<T> { if v.len() >= 33554432 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(x); out }\n";
    false -> ""
end ++ case al_truthy(UPi32) of
    true -> "fn al_vec_push_i32(v: &[i32], x: i64) -> Vec<i32> { let e = i32::try_from(x).expect(\"i32 out of range\"); if v.len() >= 134217724 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(e); out }\n";
    false -> ""
end ++ case al_truthy(UPu8) of
    true -> "fn al_vec_push_u8(v: &[u8], x: i64) -> Vec<u8> { let e = u8::try_from(x).expect(\"u8 out of range\"); if v.len() >= 268435456 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(e); out }\n";
    false -> ""
end ++ case al_truthy(UPf32) of
    true -> "fn al_vec_push_f32(v: &[f32], x: f64) -> Vec<f32> { if v.len() >= 134217724 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(x as f32); out }\n";
    false -> ""
end ++ case al_truthy(USub) of
    true -> "fn al_vec_sub<T: Clone>(v: &[T], lo: i64, hi: i64) -> Vec<T> { if lo < 0 || hi < lo || (hi as usize) > v.len() { panic!(\"Index out of bounds\"); } v[lo as usize..hi as usize].to_vec() }\n";
    false -> ""
end ++ case al_truthy(UTk) of
    true -> "fn al_vec_take<T: Clone>(v: &[T], k: i64) -> Vec<T> { al_vec_sub(v, 0, k) }\n";
    false -> ""
end ++ case al_truthy(UDr) of
    true -> "fn al_vec_drop<T: Clone>(v: &[T], k: i64) -> Vec<T> { al_vec_sub(v, k, v.len() as i64) }\n";
    false -> ""
end ++ case al_truthy(UTl) of
    true -> "fn al_vec_tail<T: Clone>(v: &[T]) -> Vec<T> { al_vec_sub(v, 1, v.len() as i64) }\n";
    false -> ""
end).

%% Dispatch Pillar C prelude emission for Python, JavaScript, TypeScript, and Rust.
% -spec xar_t21_pjtr_prelude(string(), string()) -> string().
xar_t21_pjtr_prelude(Body, Lang) ->
    case (Lang =:= "py") of
        true -> xar_t21_py_prelude(Body);
        false -> case (Lang =:= "js") of
            true -> xar_t21_jsts_prelude(Body, nil);
            false -> case (Lang =:= "ts") of
                true -> xar_t21_jsts_prelude(Body, true);
                false -> xar_t21_rust_prelude(Body)
            end
        end
    end.

%% Emit checked family-preserving Go prelude helpers for `alVecAppend`, `alVecPush*`, and `alVecSub*`.
% -spec xar_t21_go_prelude(string()) -> string().
xar_t21_go_prelude(Body) ->
    UApp = xar_t21_uses_p(Body, "alVecAppend"),
    UP = xar_t21_uses_p(Body, "alVecPush"),
    UPi32 = xar_t21_uses_p(Body, "alVecPushI32"),
    UPu8 = xar_t21_uses_p(Body, "alVecPushU8"),
    UPf32 = xar_t21_uses_p(Body, "alVecPushF32"),
    UTk = xar_t21_uses_p(Body, "alVecTake"),
    UDr = xar_t21_uses_p(Body, "alVecDrop"),
    UTl = xar_t21_uses_p(Body, "alVecTail"),
    USub = case xar_t21_uses_p(Body, "alVecSub") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case UTk of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case UDr of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> UTl end
            end
    end,
    (case al_truthy(UApp) of
    true -> ("func alVecMaxLen[T any](v []T) int {\n" ++ "\tswitch any(v).(type) {\n" ++ "\tcase []uint8:\n\t\treturn 268435456\n" ++ "\tcase []int32, []float32:\n\t\treturn 134217724\n" ++ "\tdefault:\n\t\treturn 33554432\n" ++ "\t}\n}\n" ++ "func alVecAppend[T any](a, b []T) []T {\n" ++ "\tif len(a)+len(b) > alVecMaxLen(a) {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n" ++ "\tout := make([]T, len(a)+len(b))\n" ++ "\tcopy(out, a)\n\tcopy(out[len(a):], b)\n\treturn out\n}\n");
    false -> ""
end ++ case al_truthy(UP) of
    true -> ("func alVecPush[T any](v []T, x T) []T {\n" ++ "\tif len(v) >= 33554432 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n" ++ "\tout := make([]T, len(v)+1)\n" ++ "\tcopy(out, v)\n\tout[len(v)] = x\n\treturn out\n}\n");
    false -> ""
end ++ case al_truthy(UPi32) of
    true -> ("func alVecPushI32(v []int32, x int64) []int32 {\n" ++ "\tif x < -2147483648 || x > 2147483647 {\n\t\tpanic(\"i32 out of range\")\n\t}\n" ++ "\tif len(v) >= 134217724 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n" ++ "\tout := make([]int32, len(v)+1)\n" ++ "\tcopy(out, v)\n\tout[len(v)] = int32(x)\n\treturn out\n}\n");
    false -> ""
end ++ case al_truthy(UPu8) of
    true -> ("func alVecPushU8(v []uint8, x int64) []uint8 {\n" ++ "\tif x < 0 || x > 255 {\n\t\tpanic(\"u8 out of range\")\n\t}\n" ++ "\tif len(v) >= 268435456 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n" ++ "\tout := make([]uint8, len(v)+1)\n" ++ "\tcopy(out, v)\n\tout[len(v)] = uint8(x)\n\treturn out\n}\n");
    false -> ""
end ++ case al_truthy(UPf32) of
    true -> ("func alVecPushF32(v []float32, x float64) []float32 {\n" ++ "\tif len(v) >= 134217724 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n" ++ "\tout := make([]float32, len(v)+1)\n" ++ "\tcopy(out, v)\n\tout[len(v)] = float32(x)\n\treturn out\n}\n");
    false -> ""
end ++ case al_truthy(USub) of
    true -> ("func alVecSub[T any](v []T, lo, hi int64) []T {\n" ++ "\tif lo < 0 || hi < lo || hi > int64(len(v)) {\n\t\tpanic(\"Index out of bounds\")\n\t}\n" ++ "\tout := make([]T, hi-lo)\n" ++ "\tcopy(out, v[lo:hi])\n\treturn out\n}\n");
    false -> ""
end ++ case al_truthy(UTk) of
    true -> "func alVecTake[T any](v []T, k int64) []T { return alVecSub(v, 0, k) }\n";
    false -> ""
end ++ case al_truthy(UDr) of
    true -> "func alVecDrop[T any](v []T, k int64) []T { return alVecSub(v, k, int64(len(v))) }\n";
    false -> ""
end ++ case al_truthy(UTl) of
    true -> "func alVecTail[T any](v []T) []T { return alVecSub(v, 1, int64(len(v))) }\n";
    false -> ""
end).

%% Checked C++20 `al_vec_push` definition validating six-family lane conversions, types, and max sizes.
% -spec xar_t21_cpp_vec_push_def() -> string().
xar_t21_cpp_vec_push_def() ->
    ("template <typename C, typename V> inline C al_vec_push(C c, const V& v) {\n" ++ "  using DC = std::decay_t<C>;\n" ++ "  if constexpr (requires { typename DC::value_type; c.size(); c.push_back(std::declval<typename DC::value_type>()); } && !std::is_same_v<DC, std::string>) {\n" ++ "    using E = typename DC::value_type;\n" ++ "    using DV = std::decay_t<V>;\n" ++ "    constexpr std::size_t max_len = std::is_same_v<E, uint8_t> ? 268435456u : ((std::is_same_v<E, int32_t> || std::is_same_v<E, float>) ? 134217724u : 33554432u);\n" ++ "    if constexpr (std::is_same_v<E, uint8_t>) {\n" ++ "      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"u8-vec: expected integer\");\n" ++ "      const int64_t iv = static_cast<int64_t>(v);\n" ++ "      if (iv < 0 || iv > 255) throw std::runtime_error(\"u8 out of range\");\n" ++ "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n" ++ "      c.push_back(static_cast<uint8_t>(iv));\n" ++ "    } else if constexpr (std::is_same_v<E, int32_t>) {\n" ++ "      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"i32-vec: expected integer\");\n" ++ "      const int64_t iv = static_cast<int64_t>(v);\n" ++ "      if (iv < -2147483648LL || iv > 2147483647LL) throw std::runtime_error(\"i32 out of range\");\n" ++ "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n" ++ "      c.push_back(static_cast<int32_t>(iv));\n" ++ "    } else if constexpr (std::is_same_v<E, int64_t>) {\n" ++ "      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"i64-vec: expected integer\");\n" ++ "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n" ++ "      c.push_back(static_cast<int64_t>(v));\n" ++ "    } else if constexpr (std::is_same_v<E, float> || std::is_same_v<E, double>) {\n" ++ "      if constexpr (!std::is_arithmetic_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"float-vec: expected number\");\n" ++ "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n" ++ "      c.push_back(static_cast<E>(v));\n" ++ "    } else {\n" ++ "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n" ++ "      c.push_back(static_cast<E>(v));\n" ++ "    }\n" ++ "    return c;\n" ++ "  } else { (void)v; throw std::runtime_error(\"vec-push: expected vector\"); }\n" ++ "}\n").

%% Emit checked C++20 prelude helpers for `al_vec_append`, `al_vec_sub`, `al_vec_take`, `al_vec_drop`, and `al_vec_tail`.
% -spec xar_t21_cpp_prelude(string()) -> string().
xar_t21_cpp_prelude(Body) ->
    UApp = xar_t21_uses_p(Body, "al_vec_append"),
    UTk = xar_t21_uses_p(Body, "al_vec_take"),
    UDr = xar_t21_uses_p(Body, "al_vec_drop"),
    UTl = xar_t21_uses_p(Body, "al_vec_tail"),
    USub = case xar_t21_uses_p(Body, "al_vec_sub") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case UTk of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case UDr of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> UTl end
            end
    end,
    (case al_truthy(UApp) of
    true -> ("template <typename E> inline std::vector<E> al_vec_append(const std::vector<E>& a, const std::vector<E>& b) {\n" ++ "  constexpr std::size_t max_len = std::is_same_v<E, uint8_t> ? 268435456u : ((std::is_same_v<E, int32_t> || std::is_same_v<E, float>) ? 134217724u : 33554432u);\n" ++ "  if (a.size() > max_len || b.size() > max_len - a.size()) throw std::out_of_range(\"vector size limit exceeded\");\n" ++ "  std::vector<E> out; out.reserve(a.size() + b.size());\n" ++ "  out.insert(out.end(), a.begin(), a.end());\n" ++ "  out.insert(out.end(), b.begin(), b.end());\n" ++ "  return out;\n" ++ "}\n");
    false -> ""
end ++ case al_truthy(USub) of
    true -> ("template <typename E> inline std::vector<E> al_vec_sub(const std::vector<E>& v, int64_t lo, int64_t hi) {\n" ++ "  if (lo < 0 || hi < lo || static_cast<std::size_t>(hi) > v.size()) throw std::out_of_range(\"Index out of bounds\");\n" ++ "  return std::vector<E>(v.begin() + lo, v.begin() + hi);\n" ++ "}\n");
    false -> ""
end ++ case al_truthy(UTk) of
    true -> "template <typename E> inline std::vector<E> al_vec_take(const std::vector<E>& v, int64_t k) { return al_vec_sub(v, 0, k); }\n";
    false -> ""
end ++ case al_truthy(UDr) of
    true -> "template <typename E> inline std::vector<E> al_vec_drop(const std::vector<E>& v, int64_t k) { return al_vec_sub(v, k, static_cast<int64_t>(v.size())); }\n";
    false -> ""
end ++ case al_truthy(UTl) of
    true -> "template <typename E> inline std::vector<E> al_vec_tail(const std::vector<E>& v) { return al_vec_sub(v, 1, static_cast<int64_t>(v.size())); }\n";
    false -> ""
end).

%% Emit checked Erlang prelude helpers for all six vector families used in `body`.
% -spec xar_t21_erl_prelude(string()) -> string().
xar_t21_erl_prelude(Body) ->
    UA = xar_t21_uses_p(Body, "al_vec_append"),
    UA32 = xar_t21_uses_p(Body, "al_vec_append32"),
    UAu8 = xar_t21_uses_p(Body, "al_vec_append_u8"),
    UP = xar_t21_uses_p(Body, "al_vec_push"),
    UPi64 = xar_t21_uses_p(Body, "al_i64_vec_push"),
    UPi32 = xar_t21_uses_p(Body, "al_i32_vec_push"),
    UPu8 = xar_t21_uses_p(Body, "al_u8_vec_push"),
    UPf64 = xar_t21_uses_p(Body, "al_f64_vec_push"),
    UPf32 = xar_t21_uses_p(Body, "al_f32_vec_push"),
    UTk = xar_t21_uses_p(Body, "al_vec_take"),
    UDr = xar_t21_uses_p(Body, "al_vec_drop"),
    UTl = xar_t21_uses_p(Body, "al_vec_tail"),
    USub = case xar_t21_uses_p(Body, "al_vec_sub") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case UTk of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case UDr of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> UTl end
            end
    end,
    (case (al_truthy(UA) orelse al_truthy(UA32) orelse al_truthy(UAu8)) of
    true -> ("al_vec_append_max({al_vec, A}, {al_vec, B}, Max) when is_list(A), is_list(B) ->\n" ++ "    case length(A) + length(B) =< Max of true -> {al_vec, A ++ B}; false -> erlang:error(badarg) end;\n" ++ "al_vec_append_max(_, _, _) -> erlang:error(badarg).\n\n");
    false -> ""
end ++ case al_truthy(UA) of
    true -> "al_vec_append(A, B) -> al_vec_append_max(A, B, 33554432).\n\n";
    false -> ""
end ++ case al_truthy(UA32) of
    true -> "al_vec_append32(A, B) -> al_vec_append_max(A, B, 134217724).\n\n";
    false -> ""
end ++ case al_truthy(UAu8) of
    true -> "al_vec_append_u8(A, B) -> al_vec_append_max(A, B, 268435456).\n\n";
    false -> ""
end ++ case al_truthy(UP) of
    true -> ("al_vec_push({al_vec, V}, X) when is_list(V) ->\n" ++ "    case length(V) < 33554432 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n" ++ "al_vec_push(_, _) -> erlang:error(badarg).\n\n");
    false -> ""
end ++ case al_truthy(UPi64) of
    true -> ("al_i64_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= -9223372036854775808, X =< 9223372036854775807 ->\n" ++ "    case length(V) < 33554432 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n" ++ "al_i64_vec_push(_, _) -> erlang:error(badarg).\n\n");
    false -> ""
end ++ case al_truthy(UPi32) of
    true -> ("al_i32_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= -2147483648, X =< 2147483647 ->\n" ++ "    case length(V) < 134217724 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n" ++ "al_i32_vec_push(_, _) -> erlang:error(badarg).\n\n");
    false -> ""
end ++ case al_truthy(UPu8) of
    true -> ("al_u8_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= 0, X =< 255 ->\n" ++ "    case length(V) < 268435456 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n" ++ "al_u8_vec_push(_, _) -> erlang:error(badarg).\n\n");
    false -> ""
end ++ case al_truthy(UPf64) of
    true -> ("al_f64_vec_push({al_vec, V}, X) when is_list(V), is_number(X) ->\n" ++ "    case length(V) < 33554432 of true -> {al_vec, V ++ [float(X)]}; false -> erlang:error(badarg) end;\n" ++ "al_f64_vec_push(_, _) -> erlang:error(badarg).\n\n");
    false -> ""
end ++ case al_truthy(UPf32) of
    true -> ("al_f32_vec_push({al_vec, V}, X) when is_list(V), is_number(X) ->\n" ++ "    <<F:32/float>> = <<(float(X)):32/float>>,\n" ++ "    case length(V) < 134217724 of true -> {al_vec, V ++ [F]}; false -> erlang:error(badarg) end;\n" ++ "al_f32_vec_push(_, _) -> erlang:error(badarg).\n\n");
    false -> ""
end ++ case al_truthy(USub) of
    true -> ("al_vec_sub({al_vec, V}, Lo, Hi) when is_list(V), is_integer(Lo), is_integer(Hi), Lo >= 0, Lo =< Hi ->\n" ++ "    case Hi =< length(V) of true -> {al_vec, lists:sublist(V, Lo + 1, Hi - Lo)}; false -> erlang:error(badarg) end;\n" ++ "al_vec_sub(_, _, _) -> erlang:error(badarg).\n\n");
    false -> ""
end ++ case al_truthy(UTk) of
    true -> ("al_vec_take({al_vec, V}, K) when is_list(V), is_integer(K) -> al_vec_sub({al_vec, V}, 0, K);\n" ++ "al_vec_take(_, _) -> erlang:error(badarg).\n\n");
    false -> ""
end ++ case al_truthy(UDr) of
    true -> ("al_vec_drop({al_vec, V}, K) when is_list(V), is_integer(K) -> al_vec_sub({al_vec, V}, K, length(V));\n" ++ "al_vec_drop(_, _) -> erlang:error(badarg).\n\n");
    false -> ""
end ++ case al_truthy(UTl) of
    true -> ("al_vec_tail({al_vec, V}) when is_list(V) -> al_vec_sub({al_vec, V}, 1, length(V));\n" ++ "al_vec_tail(_) -> erlang:error(badarg).\n\n");
    false -> ""
end).

%% Emit checked family-preserving Swift prelude helpers for `alVecAppend`, `alVecPush*`, and `alVecSub*`.
% -spec xar_t21_swift_prelude(string()) -> string().
xar_t21_swift_prelude(Body) ->
    UApp = xar_t21_uses_p(Body, "alVecAppend"),
    UP = xar_t21_uses_p(Body, "alVecPush"),
    UPi32 = xar_t21_uses_p(Body, "alVecPushI32"),
    UPu8 = xar_t21_uses_p(Body, "alVecPushU8"),
    UPf32 = xar_t21_uses_p(Body, "alVecPushF32"),
    UTk = xar_t21_uses_p(Body, "alVecTake"),
    UDr = xar_t21_uses_p(Body, "alVecDrop"),
    UTl = xar_t21_uses_p(Body, "alVecTail"),
    USub = case xar_t21_uses_p(Body, "alVecSub") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case UTk of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case UDr of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> UTl end
            end
    end,
    Code = (case al_truthy(UApp) of
    true -> ("private func alVecAppend<T>(_ a: [T], _ b: [T]) -> [T] {\n" ++ "    let maxLen = T.self == UInt8.self ? 268435456 : ((T.self == Int32.self || T.self == Float.self) ? 134217724 : 33554432)\n" ++ "    if a.count + b.count > maxLen { fatalError(\"vector size limit exceeded\") }\n" ++ "    return a + b\n}\n");
    false -> ""
end ++ case al_truthy(UP) of
    true -> ("private func alVecPush<T>(_ v: [T], _ x: T) -> [T] {\n" ++ "    if v.count >= 33554432 { fatalError(\"vector size limit exceeded\") }\n" ++ "    return v + [x]\n}\n");
    false -> ""
end ++ case al_truthy(UPi32) of
    true -> ("private func alVecPushI32(_ v: [Int32], _ x: Int64) -> [Int32] {\n" ++ "    guard let e = Int32(exactly: x) else { fatalError(\"i32 out of range\") }\n" ++ "    if v.count >= 134217724 { fatalError(\"vector size limit exceeded\") }\n" ++ "    return v + [e]\n}\n");
    false -> ""
end ++ case al_truthy(UPu8) of
    true -> ("private func alVecPushU8(_ v: [UInt8], _ x: Int64) -> [UInt8] {\n" ++ "    guard let e = UInt8(exactly: x) else { fatalError(\"u8 out of range\") }\n" ++ "    if v.count >= 268435456 { fatalError(\"vector size limit exceeded\") }\n" ++ "    return v + [e]\n}\n");
    false -> ""
end ++ case al_truthy(UPf32) of
    true -> ("private func alVecPushF32(_ v: [Float], _ x: Double) -> [Float] {\n" ++ "    if v.count >= 134217724 { fatalError(\"vector size limit exceeded\") }\n" ++ "    return v + [Float(x)]\n}\n");
    false -> ""
end ++ case al_truthy(USub) of
    true -> ("private func alVecSub<T>(_ v: [T], _ lo: Int64, _ hi: Int64) -> [T] {\n" ++ "    if lo < 0 || hi < lo || hi > Int64(v.count) { fatalError(\"Index out of bounds\") }\n" ++ "    return Array(v[Int(lo)..<Int(hi)])\n}\n");
    false -> ""
end ++ case al_truthy(UTk) of
    true -> "private func alVecTake<T>(_ v: [T], _ k: Int64) -> [T] { alVecSub(v, 0, k) }\n";
    false -> ""
end ++ case al_truthy(UDr) of
    true -> "private func alVecDrop<T>(_ v: [T], _ k: Int64) -> [T] { alVecSub(v, k, Int64(v.count)) }\n";
    false -> ""
end ++ case al_truthy(UTl) of
    true -> "private func alVecTail<T>(_ v: [T]) -> [T] { alVecSub(v, 1, Int64(v.count)) }\n";
    false -> ""
end),
    case (al_len(Code) =:= 0) of
        true -> "";
        false -> (Code ++ "\n")
    end.

%% Emit Kotlin six-family overloads for `alVecAppend` and `alVecPush`.
% local
% -spec xar_t21_kotlin_prelude_ap(boolean(), boolean()) -> string().
xar_t21_kotlin_prelude_ap(UApp, UP) ->
    (case al_truthy(UApp) of
    true -> ("private fun <T> alVecAppend(a: List<T>, b: List<T>): List<T> { if (a.size + b.size > 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n" ++ "private fun alVecAppend(a: LongArray, b: LongArray): LongArray { if (a.size + b.size > 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n" ++ "private fun alVecAppend(a: DoubleArray, b: DoubleArray): DoubleArray { if (a.size + b.size > 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n" ++ "private fun alVecAppend(a: FloatArray, b: FloatArray): FloatArray { if (a.size + b.size > 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n" ++ "private fun alVecAppend(a: IntArray, b: IntArray): IntArray { if (a.size + b.size > 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n" ++ "private fun alVecAppend(a: ByteArray, b: ByteArray): ByteArray { if (a.size + b.size > 268435456) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n");
    false -> ""
end ++ case al_truthy(UP) of
    true -> ("private fun <T> alVecPush(v: List<T>, x: T): List<T> { if (v.size >= 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x }\n" ++ "private fun alVecPush(v: LongArray, x: Long): LongArray { if (v.size >= 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x }\n" ++ "private fun alVecPush(v: DoubleArray, x: Double): DoubleArray { if (v.size >= 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x }\n" ++ "private fun alVecPush(v: FloatArray, x: Double): FloatArray { if (v.size >= 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x.toFloat() }\n" ++ "private fun alVecPush(v: IntArray, x: Long): IntArray { if (x < Int.MIN_VALUE || x > Int.MAX_VALUE) throw IllegalArgumentException(\"i32 out of range\"); if (v.size >= 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x.toInt() }\n" ++ "private fun alVecPush(v: ByteArray, x: Long): ByteArray { if (x < 0L || x > 255L) throw IllegalArgumentException(\"u8 out of range\"); if (v.size >= 268435456) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x.toByte() }\n");
    false -> ""
end).

%% Emit Kotlin six-family overloads for `alVecSub`, `alVecTake`, `alVecDrop`, and `alVecTail`.
% local
% -spec xar_t21_kotlin_prelude_slice(boolean(), boolean(), boolean(), boolean()) -> string().
xar_t21_kotlin_prelude_slice(USub, UTk, UDr, UTl) ->
    (case al_truthy(USub) of
    true -> ("private fun <T> alVecSub(v: List<T>, lo: Long, hi: Long): List<T> { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.subList(lo.toInt(), hi.toInt()).toList() }\n" ++ "private fun alVecSub(v: LongArray, lo: Long, hi: Long): LongArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n" ++ "private fun alVecSub(v: DoubleArray, lo: Long, hi: Long): DoubleArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n" ++ "private fun alVecSub(v: FloatArray, lo: Long, hi: Long): FloatArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n" ++ "private fun alVecSub(v: IntArray, lo: Long, hi: Long): IntArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n" ++ "private fun alVecSub(v: ByteArray, lo: Long, hi: Long): ByteArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n");
    false -> ""
end ++ case al_truthy(UTk) of
    true -> ("private fun <T> alVecTake(v: List<T>, k: Long): List<T> = alVecSub(v, 0L, k)\n" ++ "private fun alVecTake(v: LongArray, k: Long): LongArray = alVecSub(v, 0L, k)\n" ++ "private fun alVecTake(v: DoubleArray, k: Long): DoubleArray = alVecSub(v, 0L, k)\n" ++ "private fun alVecTake(v: FloatArray, k: Long): FloatArray = alVecSub(v, 0L, k)\n" ++ "private fun alVecTake(v: IntArray, k: Long): IntArray = alVecSub(v, 0L, k)\n" ++ "private fun alVecTake(v: ByteArray, k: Long): ByteArray = alVecSub(v, 0L, k)\n");
    false -> ""
end ++ case al_truthy(UDr) of
    true -> ("private fun <T> alVecDrop(v: List<T>, k: Long): List<T> = alVecSub(v, k, v.size.toLong())\n" ++ "private fun alVecDrop(v: LongArray, k: Long): LongArray = alVecSub(v, k, v.size.toLong())\n" ++ "private fun alVecDrop(v: DoubleArray, k: Long): DoubleArray = alVecSub(v, k, v.size.toLong())\n" ++ "private fun alVecDrop(v: FloatArray, k: Long): FloatArray = alVecSub(v, k, v.size.toLong())\n" ++ "private fun alVecDrop(v: IntArray, k: Long): IntArray = alVecSub(v, k, v.size.toLong())\n" ++ "private fun alVecDrop(v: ByteArray, k: Long): ByteArray = alVecSub(v, k, v.size.toLong())\n");
    false -> ""
end ++ case al_truthy(UTl) of
    true -> ("private fun <T> alVecTail(v: List<T>): List<T> = alVecSub(v, 1L, v.size.toLong())\n" ++ "private fun alVecTail(v: LongArray): LongArray = alVecSub(v, 1L, v.size.toLong())\n" ++ "private fun alVecTail(v: DoubleArray): DoubleArray = alVecSub(v, 1L, v.size.toLong())\n" ++ "private fun alVecTail(v: FloatArray): FloatArray = alVecSub(v, 1L, v.size.toLong())\n" ++ "private fun alVecTail(v: IntArray): IntArray = alVecSub(v, 1L, v.size.toLong())\n" ++ "private fun alVecTail(v: ByteArray): ByteArray = alVecSub(v, 1L, v.size.toLong())\n");
    false -> ""
end).

%% Emit checked six-family Kotlin prelude helpers referenced by `body`.
% -spec xar_t21_kotlin_prelude(string()) -> string().
xar_t21_kotlin_prelude(Body) ->
    UApp = xar_t21_uses_p(Body, "alVecAppend"),
    UP = xar_t21_uses_p(Body, "alVecPush"),
    UTk = xar_t21_uses_p(Body, "alVecTake"),
    UDr = xar_t21_uses_p(Body, "alVecDrop"),
    UTl = xar_t21_uses_p(Body, "alVecTail"),
    USub = case xar_t21_uses_p(Body, "alVecSub") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case UTk of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case UDr of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> UTl end
            end
    end,
    Code = (xar_t21_kotlin_prelude_ap(UApp, UP) ++ xar_t21_kotlin_prelude_slice(USub, UTk, UDr, UTl)),
    case (al_len(Code) =:= 0) of
        true -> "";
        false -> (Code ++ "\n")
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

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

al_vec_append_max({al_vec, A}, {al_vec, B}, Max) when is_list(A), is_list(B) ->
    case length(A) + length(B) =< Max of true -> {al_vec, A ++ B}; false -> erlang:error(badarg) end;
al_vec_append_max(_, _, _) -> erlang:error(badarg).

al_vec_append(A, B) -> al_vec_append_max(A, B, 33554432).

al_vec_append32(A, B) -> al_vec_append_max(A, B, 134217724).

al_vec_append_u8(A, B) -> al_vec_append_max(A, B, 268435456).

al_vec_push({al_vec, V}, X) when is_list(V) ->
    case length(V) < 33554432 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;
al_vec_push(_, _) -> erlang:error(badarg).

al_i64_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= -9223372036854775808, X =< 9223372036854775807 ->
    case length(V) < 33554432 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;
al_i64_vec_push(_, _) -> erlang:error(badarg).

al_i32_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= -2147483648, X =< 2147483647 ->
    case length(V) < 134217724 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;
al_i32_vec_push(_, _) -> erlang:error(badarg).

al_u8_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= 0, X =< 255 ->
    case length(V) < 268435456 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;
al_u8_vec_push(_, _) -> erlang:error(badarg).

al_f64_vec_push({al_vec, V}, X) when is_list(V), is_number(X) ->
    case length(V) < 33554432 of true -> {al_vec, V ++ [float(X)]}; false -> erlang:error(badarg) end;
al_f64_vec_push(_, _) -> erlang:error(badarg).

al_f32_vec_push({al_vec, V}, X) when is_list(V), is_number(X) ->
    <<F:32/float>> = <<(float(X)):32/float>>,
    case length(V) < 134217724 of true -> {al_vec, V ++ [F]}; false -> erlang:error(badarg) end;
al_f32_vec_push(_, _) -> erlang:error(badarg).

al_vec_sub({al_vec, V}, Lo, Hi) when is_list(V), is_integer(Lo), is_integer(Hi), Lo >= 0, Lo =< Hi ->
    case Hi =< length(V) of true -> {al_vec, lists:sublist(V, Lo + 1, Hi - Lo)}; false -> erlang:error(badarg) end;
al_vec_sub(_, _, _) -> erlang:error(badarg).

al_vec_take({al_vec, V}, K) when is_list(V), is_integer(K) -> al_vec_sub({al_vec, V}, 0, K);
al_vec_take(_, _) -> erlang:error(badarg).

al_vec_drop({al_vec, V}, K) when is_list(V), is_integer(K) -> al_vec_sub({al_vec, V}, K, length(V));
al_vec_drop(_, _) -> erlang:error(badarg).

al_vec_tail({al_vec, V}) when is_list(V) -> al_vec_sub({al_vec, V}, 1, length(V));
al_vec_tail(_) -> erlang:error(badarg).

