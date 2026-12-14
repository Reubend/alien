% [Alien pure view (erlang) | 81 fns, 0 structs | 3 effectful]
-module(alien_mod).
-export([xac_warn_analyze_unreachable/1, xac_warn_analyze_non_exhaustive/1, xac_warn_analyze_implicit_any/1]).

%% True when byte `c` is a Lisp delimiter matching `xa-std-is-delim` in `src/xa_stdlib.aln`.
% local
% -spec xac_wu_delim_p(integer()) -> boolean().
xac_wu_delim_p(C) ->
    ((C =:= 9) orelse
        (C =:= 10) orelse
        (C =:= 13) orelse
        (C =:= 32) orelse
        (C =:= 34) orelse
        (C =:= 39) orelse
        (C =:= 40) orelse
        (C =:= 41) orelse
        (C =:= 44) orelse
        (C =:= 59) orelse
        (C =:= 96)).

%% Advance to the end of a bare atom starting at `i` in `s`, matching `xa-std-scan-atom`.
% local
% -spec xac_wu_tok_end(string(), integer(), integer()) -> integer().
xac_wu_tok_end(S, I, N) ->
    case ((I < N) andalso (not al_truthy(xac_wu_delim_p(al_at(S, I))))) of
        true -> xac_wu_tok_end(S, al_wrap((I + 1)), N);
        false -> I
    end.

%% Skip a double-quoted string literal starting right after `"`, returning `(vec next-i next-ln next-ls)` or nil on EOF.
% local
% -spec xac_wu_skip_str(string(), integer(), integer(), integer(), integer()) -> any().
xac_wu_skip_str(S, I, N, Ln, Ls) ->
    case (I >= N) of
        true -> nil;
        false -> case (al_at(S, I) =:= 92) of
            true -> case (al_wrap((I + 1)) >= N) of
                true -> nil;
                false ->
                    Nc = al_at(S, al_wrap((I + 1))),
                    xac_wu_skip_str(
                        S,
                        al_wrap((I + 2)),
                        N,
                        case (Nc =:= 10) of
                            true -> al_wrap((Ln + 1));
                            false -> Ln
                        end,
                        case (Nc =:= 10) of
                            true -> al_wrap((I + 2));
                            false -> Ls
                        end
                    )
            end;
            false -> case (al_at(S, I) =:= 34) of
                true -> al_vec([al_wrap((I + 1)), Ln, Ls]);
                false -> case (al_at(S, I) =:= 10) of
                    true -> xac_wu_skip_str(S, al_wrap((I + 1)), N, al_wrap((Ln + 1)), al_wrap((I + 1)));
                    false -> xac_wu_skip_str(S, al_wrap((I + 1)), N, Ln, Ls)
                end
            end
        end
    end.

%% Decode a single backslash escape character inside a `|...|` bar-quoted symbol, matching `xa-std-unesc`.
% local
% -spec xac_wu_unesc(integer()) -> string().
xac_wu_unesc(C) ->
    case (C =:= 110) of
        true -> "\n";
        false -> case (C =:= 116) of
            true -> "\t";
            false -> case (C =:= 114) of
                true -> "\r";
                false -> case (C =:= 34) of
                    true -> "\"";
                    false -> case (C =:= 92) of
                        true -> "\\";
                        false -> bytes_byte(C)
                    end
                end
            end
        end
    end.

%% Scan a `|...|` bar-quoted symbol starting right after `|`, returning `(vec next-i next-ln next-ls text)` or nil on EOF.
% local
% -spec xac_wu_read_bar(string(), integer(), integer(), integer(), integer(), xac_strlist()) -> any().
xac_wu_read_bar(S, I, N, Ln, Ls, Acc) ->
    case (I >= N) of
        true -> nil;
        false ->
            C = al_at(S, I),
            case (C =:= 92) of
                true -> case (al_wrap((I + 1)) >= N) of
                    true -> nil;
                    false ->
                        Nc = al_at(S, al_wrap((I + 1))),
                        Nln = case (Nc =:= 10) of
                            true -> al_wrap((Ln + 1));
                            false -> Ln
                        end,
                        Nls = case (Nc =:= 10) of
                            true -> al_wrap((I + 2));
                            false -> Ls
                        end,
                        xac_wu_read_bar(S, al_wrap((I + 2)), N, Nln, Nls, al_cons(xac_wu_unesc(Nc), Acc))
                end;
                false -> case (C =:= 124) of
                    true -> al_vec([al_wrap((I + 1)), Ln, Ls, bytes_concat(lists:reverse(Acc))]);
                    false -> case (C =:= 10) of
                        true -> xac_wu_read_bar(S, al_wrap((I + 1)), N, al_wrap((Ln + 1)), al_wrap((I + 1)), al_cons("\n", Acc));
                        false -> xac_wu_read_bar(S, al_wrap((I + 1)), N, Ln, Ls, al_cons(bytes_byte(C), Acc))
                    end
                end
            end
    end.

%% Advance past contiguous ASCII decimal digits in `s` starting at `i`.
% local
% -spec xac_wu_scan_digits(string(), integer(), integer()) -> integer().
xac_wu_scan_digits(S, I, N) ->
    case ((I < N) andalso (al_at(S, I) >= 48) andalso (al_at(S, I) =< 57)) of
        true -> xac_wu_scan_digits(S, al_wrap((I + 1)), N);
        false -> I
    end.

%% True when bare token `tok` matches Alien's base-10 integer or f64 literal grammar (`xa-std-parse-atom`).
% local
% -spec xac_wu_num_tok_p(string()) -> boolean().
xac_wu_num_tok_p(Tok) ->
    N = al_len(Tok),
    case (N =:= 0) of
        true -> nil;
        false ->
            C0 = al_at(Tok, 0),
            Signed = ((C0 =:= 45) orelse (C0 =:= 43)),
            I1 = case al_truthy(Signed) of
                true -> 1;
                false -> 0
            end,
            E1 = xac_wu_scan_digits(Tok, I1, N),
            case (E1 =:= I1) of
                true -> nil;
                false -> case (E1 =:= N) of
                    true -> (not (C0 =:= 43));
                    false -> Dot = ((E1 < N) andalso (al_at(Tok, E1) =:= 46)),
                    E2 = case al_truthy(Dot) of
                        true -> xac_wu_scan_digits(Tok, al_wrap((E1 + 1)), N);
                        false -> E1
                    end,
                    case (al_truthy(Dot) andalso (E2 =:= al_wrap((E1 + 1)))) of
                        true -> nil;
                        false ->
                            E3 = case ((E2 < N) andalso ((al_at(Tok, E2) =:= 101) orelse (al_at(Tok, E2) =:= 69))) of
                                true ->
                                    J = case ((al_wrap((E2 + 1)) < N) andalso
                                        ((al_at(Tok, al_wrap((E2 + 1))) =:= 45) orelse (al_at(Tok, al_wrap((E2 + 1))) =:= 43))) of
                                        true -> al_wrap((E2 + 2));
                                        false -> al_wrap((E2 + 1))
                                    end,
                                    K = xac_wu_scan_digits(Tok, J, N),
                                    case (K =:= J) of
                                        true -> -1;
                                        false -> K
                                    end;
                                false -> E2
                            end,
                            case (E3 =:= N) of
                                true ->
                                    case Dot of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (E3 > E2) end;
                                false -> nil
                            end
                    end
                end
            end
    end.

%% Convert any stray `'dot` marker node back to an ordinary `'sym` `"."` node.
% local
% -spec xac_wu_undot(list()) -> list().
xac_wu_undot(Nd) ->
    case (al_at(Nd, 0) =:= dot) of
        true -> al_vec([sym, ".", al_at(Nd, 2), al_at(Nd, 3), al_at(Nd, 4), al_at(Nd, 5)]);
        false -> Nd
    end.

%% Reverse accumulated frame elements while normalizing any stray `'dot` markers to `'sym` `"."`.
% local
% -spec xac_wu_fix_dots(list(list()), list(list())) -> list(list()).
xac_wu_fix_dots(Rxs, Acc) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Acc;
        false -> xac_wu_fix_dots(al_cdr(Rxs), al_cons(xac_wu_undot(al_car(Rxs)), Acc))
    end.

%% True when reversed frame elements `rxs` have a bare `'dot` marker in penultimate position.
% local
% -spec xac_wu_dot_penult_p(list(list())) -> boolean().
xac_wu_dot_penult_p(Rxs) ->
    ((is_list(Rxs) andalso Rxs =/= []) andalso
        al_pairp(al_cdr(Rxs)) andalso
        al_pairp(al_cdr(al_cdr(Rxs))) andalso
        (al_at(al_nth(1, Rxs), 0) =:= dot)).

%% Attach finished spanned node `nd` onto pending prefix frames and the enclosing list/vector or top-level list.
% local
% -spec xac_wu_attach(list(), list(list()), list(list())) -> {list(list()), list(list())}.
xac_wu_attach(Nd, Open, Tops) ->
    case (Open =:= nil orelse Open =:= []) of
        true -> [nil | al_cons(Nd, Tops)];
        false -> case (al_at(al_car(Open), 0) =:= pfx) of
            true -> Pf = al_car(Open),
            xac_wu_attach(
                al_vec([al_at(Pf, 1), Nd, al_at(Pf, 2), al_at(Pf, 3), al_at(Pf, 4), al_at(Nd, 5)]),
                al_cdr(Open),
                Tops
            );
            false -> Fr = al_car(Open),
            al_cons(al_cons(al_vec([al_at(Fr, 0), al_cons(Nd, al_at(Fr, 1)), al_at(Fr, 2), al_at(Fr, 3), al_at(Fr, 4)]), al_cdr(Open)), Tops)
        end
    end.

%% Close the active `'list` or `'vec` frame on `)` at byte `i`, returning `(cons open tops)` or nil on syntax error.
% local
% -spec xac_wu_close_paren(integer(), list(list()), list(list())) -> any().
xac_wu_close_paren(I, Open, Tops) ->
    case ((Open =:= nil orelse Open =:= []) orelse (al_at(al_car(Open), 0) =:= pfx)) of
        true -> nil;
        false ->
            Fr = al_car(Open),
            Fkind = al_at(Fr, 0),
            Ritems = al_at(Fr, 1),
            Ln = al_at(Fr, 2),
            Col = al_at(Fr, 3),
            S0 = al_at(Fr, 4),
            case (Fkind =:= vec) of
                true -> case al_truthy(xac_wu_dot_penult_p(Ritems)) of
                    true -> nil;
                    false ->
                        xac_wu_attach(
                            al_vec([vec, xac_wu_fix_dots(Ritems, nil), Ln, Col, S0, al_wrap((I + 1))]),
                            al_cdr(Open),
                            Tops
                        )
                end;
                false -> case al_truthy(xac_wu_dot_penult_p(Ritems)) of
                    true -> Nd = al_vec([
                        dlist,
                        al_cons(xac_wu_fix_dots(al_cdr(al_cdr(Ritems)), nil), xac_wu_undot(al_car(Ritems))),
                        Ln,
                        Col,
                        S0,
                        al_wrap((I + 1))
                    ]),
                    xac_wu_attach(Nd, al_cdr(Open), Tops);
                    false -> xac_wu_attach(
                        al_vec([list, xac_wu_fix_dots(Ritems, nil), Ln, Col, S0, al_wrap((I + 1))]),
                        al_cdr(Open),
                        Tops
                    )
                end
            end
    end.

%% Explicit-stack spanned S-expression reader matching `xa-std-parse-lisp` (shebang, `#(...)`, `|...|`, dotted pairs).
% local
% -spec xac_wu_parse_loop(string(), integer(), integer(), integer(), integer(), list(list()), list(list())) -> list(list()).
xac_wu_parse_loop(S, I, N, Ln, Ls, Open, Tops) ->
    case (I >= N) of
        true ->
            case (Open =:= nil orelse Open =:= []) of
                true -> xac_wu_fix_dots(Tops, nil);
                false -> nil
            end;
        false ->
            C = al_at(S, I),
            case ((I =:= 0) andalso (C =:= 35) andalso (1 < N) andalso (al_at(S, 1) =:= 33)) of
                true -> Nl = string_find(S, "\n", 0),
                case (Nl < 0) of
                    true -> nil;
                    false -> xac_wu_parse_loop(S, al_wrap((Nl + 1)), N, 2, al_wrap((Nl + 1)), Open, Tops)
                end;
                false -> case (C =:= 10) of
                    true -> xac_wu_parse_loop(S, al_wrap((I + 1)), N, al_wrap((Ln + 1)), al_wrap((I + 1)), Open, Tops);
                    false -> case ((C =:= 32) orelse (C =:= 9) orelse (C =:= 13)) of
                        true -> xac_wu_parse_loop(S, al_wrap((I + 1)), N, Ln, Ls, Open, Tops);
                        false -> case (C =:= 59) of
                            true -> Nl_1 = string_find(S, "\n", I),
                            case (Nl_1 < 0) of
                                true ->
                                    case (Open =:= nil orelse Open =:= []) of
                                        true -> xac_wu_fix_dots(Tops, nil);
                                        false -> nil
                                    end;
                                false -> xac_wu_parse_loop(S, al_wrap((Nl_1 + 1)), N, al_wrap((Ln + 1)), al_wrap((Nl_1 + 1)), Open, Tops)
                            end;
                            false -> case (C =:= 40) of
                                true -> xac_wu_parse_loop(
                                    S,
                                    al_wrap((I + 1)),
                                    N,
                                    Ln,
                                    Ls,
                                    al_cons(al_vec([list, nil, Ln, al_wrap((al_wrap((I - Ls)) + 1)), I]), Open),
                                    Tops
                                );
                                false -> case ((C =:= 35) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 40)) of
                                    true -> xac_wu_parse_loop(
                                        S,
                                        al_wrap((I + 2)),
                                        N,
                                        Ln,
                                        Ls,
                                        al_cons(al_vec([vec, nil, Ln, al_wrap((al_wrap((I - Ls)) + 1)), I]), Open),
                                        Tops
                                    );
                                    false -> case (C =:= 41) of
                                        true -> AtR = xac_wu_close_paren(I, Open, Tops),
                                        case (AtR =:= nil orelse AtR =:= []) of
                                            true -> nil;
                                            false -> xac_wu_parse_loop(S, al_wrap((I + 1)), N, Ln, Ls, al_car(AtR), al_cdr(AtR))
                                        end;
                                        false -> case (C =:= 39) of
                                            true -> xac_wu_parse_loop(
                                                S,
                                                al_wrap((I + 1)),
                                                N,
                                                Ln,
                                                Ls,
                                                al_cons(al_vec([pfx, quote, Ln, al_wrap((al_wrap((I - Ls)) + 1)), I]), Open),
                                                Tops
                                            );
                                            false -> case (C =:= 96) of
                                                true -> xac_wu_parse_loop(
                                                    S,
                                                    al_wrap((I + 1)),
                                                    N,
                                                    Ln,
                                                    Ls,
                                                    al_cons(al_vec([pfx, qq, Ln, al_wrap((al_wrap((I - Ls)) + 1)), I]), Open),
                                                    Tops
                                                );
                                                false -> case (C =:= 44) of
                                                    true -> Sp = ((al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 64)),
                                                    xac_wu_parse_loop(
                                                        S,
                                                        al_wrap((I + case al_truthy(Sp) of
                                                            true -> 2;
                                                            false -> 1
                                                        end)),
                                                        N,
                                                        Ln,
                                                        Ls,
                                                        al_cons(al_vec([
                                                            pfx,
                                                            case al_truthy(Sp) of
                                                                true -> unqs;
                                                                false -> unq
                                                            end,
                                                            Ln,
                                                            al_wrap((al_wrap((I - Ls)) + 1)),
                                                            I
                                                        ]), Open),
                                                        Tops
                                                    );
                                                    false -> case (C =:= 34) of
                                                        true -> R = xac_wu_skip_str(S, al_wrap((I + 1)), N, Ln, Ls),
                                                        case (R =:= nil orelse R =:= []) of
                                                            true -> nil;
                                                            false ->
                                                                AtR_1 = xac_wu_attach(al_vec([str, "", Ln, al_wrap((al_wrap((I - Ls)) + 1)), I, al_at(R, 0)]), Open, Tops),
                                                                xac_wu_parse_loop(S, al_at(R, 0), N, al_at(R, 1), al_at(R, 2), al_car(AtR_1), al_cdr(AtR_1))
                                                        end;
                                                        false -> case (C =:= 124) of
                                                            true -> R_1 = xac_wu_read_bar(S, al_wrap((I + 1)), N, Ln, Ls, nil),
                                                            case (R_1 =:= nil orelse R_1 =:= []) of
                                                                true -> nil;
                                                                false ->
                                                                    AtR_2 = xac_wu_attach(
                                                                        al_vec([bsym, al_at(R_1, 3), Ln, al_wrap((al_wrap((I - Ls)) + 1)), I, al_at(R_1, 0)]),
                                                                        Open,
                                                                        Tops
                                                                    ),
                                                                    xac_wu_parse_loop(S, al_at(R_1, 0), N, al_at(R_1, 1), al_at(R_1, 2), al_car(AtR_2), al_cdr(AtR_2))
                                                            end;
                                                            false -> E = xac_wu_tok_end(S, al_wrap((I + 1)), N),
                                                            Tok = al_sub(S, I, E),
                                                            PfxP = ((is_list(Open) andalso Open =/= []) andalso (al_at(al_car(Open), 0) =:= pfx)),
                                                            Kind = case ((not al_truthy(PfxP)) andalso (Tok =:= ".")) of
                                                                true -> dot;
                                                                false -> case al_truthy(xac_wu_num_tok_p(Tok)) of
                                                                    true -> num;
                                                                    false -> sym
                                                                end
                                                            end,
                                                            AtR_3 = xac_wu_attach(al_vec([Kind, Tok, Ln, al_wrap((al_wrap((I - Ls)) + 1)), I, E]), Open, Tops),
                                                            xac_wu_parse_loop(S, E, N, Ln, Ls, al_car(AtR_3), al_cdr(AtR_3))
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

%% Push paired `(cons span-elem real-elem)` entries for a proper list, returning updated worklist or nil on mismatch.
% local
% -spec xac_wu_pair_list(list(list()), any(), list()) -> any().
xac_wu_pair_list(Ses, R, Stk) ->
    case (Ses =:= nil orelse Ses =:= []) of
        true -> case (R =:= nil orelse R =:= []) of
            true -> al_cons(true, Stk);
            false -> nil
        end;
        false -> case (not (is_list(R) andalso R =/= [])) of
            true -> nil;
            false -> xac_wu_pair_list(al_cdr(Ses), al_cdr(R), al_cons(al_cons(al_car(Ses), al_car(R)), Stk))
        end
    end.

%% Push paired `(cons span-elem real-elem)` entries for a dotted list, returning `(cons t stk)` or nil on mismatch.
% local
% -spec xac_wu_pair_dlist(list(list()), list(), any(), list()) -> any().
xac_wu_pair_dlist(Ses, Tl, R, Stk) ->
    case (Ses =:= nil orelse Ses =:= []) of
        true -> [true | al_cons(al_cons(Tl, R), Stk)];
        false -> case (not (is_list(R) andalso R =/= [])) of
            true -> nil;
            false -> xac_wu_pair_dlist(al_cdr(Ses), Tl, al_cdr(R), al_cons(al_cons(al_car(Ses), al_car(R)), Stk))
        end
    end.

%% Push paired `(cons span-elem real-elem)` entries for a vector literal, returning `(cons t stk)` or nil on mismatch.
% local
% -spec xac_wu_pair_vec(list(list()), any(), integer(), list()) -> any().
xac_wu_pair_vec(Ses, Rv, Idx, Stk) ->
    case (Ses =:= nil orelse Ses =:= []) of
        true -> al_cons(true, Stk);
        false ->
            xac_wu_pair_vec(
                al_cdr(Ses),
                Rv,
                al_wrap((Idx + 1)),
                al_cons(al_cons(al_car(Ses), al_at(Rv, Idx)), Stk)
            )
    end.

%% Iterative fail-closed structural parity check verifying a spanned AST matches `xa-std-parse-lisp` output exactly.
% local
% -spec xac_wu_parity_stk(list()) -> boolean().
xac_wu_parity_stk(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            It = al_car(Stk),
            Nd = al_car(It),
            R = al_cdr(It),
            Rest = al_cdr(Stk),
            K = al_at(Nd, 0),
            case (K =:= sym) of
                true -> Low = string:lowercase(al_at(Nd, 1)),
                case (Low =:= "nil") of
                    true -> case (R =:= nil orelse R =:= []) of true -> xac_wu_parity_stk(Rest); false -> nil end;
                    false ->
                        case is_atom(R) of
                            true ->
                                case (not (R =:= nil orelse R =:= [])) of
                                    true ->
                                        case (al_str(R) =:= Low) of true -> xac_wu_parity_stk(Rest); false -> nil end;
                                    false -> nil
                                end;
                            false -> nil
                        end
                end;
                false -> case (K =:= bsym) of
                    true -> Low_1 = string:lowercase(al_at(Nd, 1)),
                    case is_atom(R) of
                        true ->
                            case (not (R =:= nil orelse R =:= [])) of
                                true ->
                                    case (al_str(R) =:= Low_1) of true -> xac_wu_parity_stk(Rest); false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case (K =:= str) of
                        true -> case is_list(R) of true -> xac_wu_parity_stk(Rest); false -> nil end;
                        false -> case (K =:= num) of
                            true -> case (is_number(R) orelse is_float(R)) of true -> xac_wu_parity_stk(Rest); false -> nil end;
                            false -> case ((K =:= quote) orelse (K =:= qq) orelse (K =:= unq) orelse (K =:= unqs)) of
                                true -> Qsym = case (K =:= quote) of
                                    true -> quote;
                                    false -> case (K =:= qq) of
                                        true -> quasiquote;
                                        false -> case (K =:= unq) of
                                            true -> unquote;
                                            false -> 'unquote-splicing'
                                        end
                                    end
                                end,
                                case (is_list(R) andalso R =/= []) of
                                    true ->
                                        case (al_car(R) =:= Qsym) of
                                            true ->
                                                case al_pairp(al_cdr(R)) of
                                                    true ->
                                                        case al_null(al_cdr(al_cdr(R))) of
                                                            true ->
                                                                xac_wu_parity_stk(al_cons(al_cons(al_at(Nd, 1), al_nth(1, R)), Rest));
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                                false -> case (K =:= vec) of
                                    true -> case (is_tuple(R) andalso element(1, R) =:= al_vec) of
                                        true ->
                                            case (al_len(al_at(Nd, 1)) =:= al_len(R)) of
                                                true ->
                                                    begin
                                                        Pr = xac_wu_pair_vec(al_at(Nd, 1), R, 0, Rest),
                                                        case (not (Pr =:= nil orelse Pr =:= [])) of
                                                            true ->
                                                                xac_wu_parity_stk(al_cdr(Pr));
                                                            false -> nil
                                                        end
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                    false -> case (K =:= list) of
                                        true -> Pr_1 = xac_wu_pair_list(al_at(Nd, 1), R, Rest),
                                        case (not (Pr_1 =:= nil orelse Pr_1 =:= [])) of
                                            true ->
                                                xac_wu_parity_stk(al_cdr(Pr_1));
                                            false -> nil
                                        end;
                                        false -> case (K =:= dlist) of
                                            true -> Pr_2 = xac_wu_pair_dlist(al_car(al_at(Nd, 1)), al_cdr(al_at(Nd, 1)), R, Rest),
                                            case (not (Pr_2 =:= nil orelse Pr_2 =:= [])) of
                                                true ->
                                                    xac_wu_parity_stk(al_cdr(Pr_2));
                                                false -> nil
                                            end;
                                            false -> nil
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Keep only top-level spanned forms whose structure agrees 100% with the corresponding `xa-std-parse-lisp` form.
% local
% -spec xac_wu_filter_parity(list(list()), list(), list(list())) -> list(list()).
xac_wu_filter_parity(Sfs, Rfs, Acc) ->
    case ((Sfs =:= nil orelse Sfs =:= []) andalso (Rfs =:= nil orelse Rfs =:= [])) of
        true -> lists:reverse(Acc);
        false -> case ((Sfs =:= nil orelse Sfs =:= []) orelse (Rfs =:= nil orelse Rfs =:= [])) of
            true -> nil;
            false -> case al_truthy(xac_wu_parity_stk([al_cons(al_car(Sfs), al_car(Rfs))])) of
                true -> xac_wu_filter_parity(al_cdr(Sfs), al_cdr(Rfs), al_cons(al_car(Sfs), Acc));
                false -> xac_wu_filter_parity(al_cdr(Sfs), al_cdr(Rfs), Acc)
            end
        end
    end.

%% Back up byte index `e` past any UTF-8 continuation bytes (`0x80..0xBF`) so truncation never splits a character.
% local
% -spec xac_wu_trim_utf8(string(), integer(), integer()) -> integer().
xac_wu_trim_utf8(Src, S0, E) ->
    case ((E > S0) andalso (al_at(Src, E) >= 128) andalso (al_at(Src, E) < 192)) of
        true -> xac_wu_trim_utf8(Src, S0, al_wrap((E - 1)));
        false -> E
    end.

%% Extract a UTF-8-safe single-line source snippet (at most 64 bytes) for spanned node `nd`.
% local
% -spec xac_wu_snippet(string(), list()) -> string().
xac_wu_snippet(Src, Nd) ->
    S0 = al_at(Nd, 4),
    E0 = al_at(Nd, 5),
    Nl = string_find(Src, "\n", S0),
    E1 = case ((Nl >= 0) andalso (Nl < E0)) of
        true -> Nl;
        false -> E0
    end,
    E2 = case ((E1 > S0) andalso (al_at(Src, al_wrap((E1 - 1))) =:= 13)) of
        true -> al_wrap((E1 - 1));
        false -> E1
    end,
    E3 = case (al_wrap((E2 - S0)) > 64) of
        true -> xac_wu_trim_utf8(Src, S0, al_wrap((S0 + 64)));
        false -> E2
    end,
    case (E3 > S0) of
        true -> al_sub(Src, S0, E3);
        false -> ""
    end.

%% Lowercased symbol name of spanned node `nd`, or "" if not a `'sym` or `'bsym` node.
% local
% -spec xac_wu_sym_low(list()) -> string().
xac_wu_sym_low(Nd) ->
    case ((al_at(Nd, 0) =:= sym) orelse (al_at(Nd, 0) =:= bsym)) of
        true -> string:lowercase(al_at(Nd, 1));
        false -> ""
    end.

%% Lowercased head symbol of spanned `'list` node `nd`, or "".
% local
% -spec xac_wu_head(list()) -> string().
xac_wu_head(Nd) ->
    case ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1))) of
        true -> xac_wu_sym_low(al_car(al_at(Nd, 1)));
        false -> ""
    end.

%% Extract lowercased binder name from a spanned parameter or let-binding LHS node.
% local
% -spec xac_wu_binder_name(list()) -> string().
xac_wu_binder_name(Nd) ->
    case ((al_at(Nd, 0) =:= sym) orelse (al_at(Nd, 0) =:= bsym)) of
        true -> string:lowercase(al_at(Nd, 1));
        false -> case ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1))) of
            true -> xac_wu_sym_low(al_car(al_at(Nd, 1)));
            false -> ""
        end
    end.

%% Bind all parameter names of a spanned parameter list node into `env`.
% local
% -spec xac_wu_bind_params(any(), xac_strset()) -> xac_strset().
xac_wu_bind_params(Ps, Env) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false ->
            Nm = xac_wu_binder_name(al_car(Ps)),
            xac_wu_bind_params(
                al_cdr(Ps),
                case ((Nm =:= "") orelse (Nm =:= "_")) of
                    true -> Env;
                    false -> al_put(Env, Nm, true)
                end
            )
    end.

%% Skip optional `-> Type` and effect tag clauses at the start of a spanned body list.
% local
% -spec xac_wu_skip_ret_eff(list(list())) -> list(list()).
xac_wu_skip_ret_eff(Body) ->
    B1 = case ((is_list(Body) andalso Body =/= []) andalso
        (xac_wu_sym_low(al_car(Body)) =:= "->") andalso
        al_pairp(al_cdr(Body))) of
        true -> al_cdr(al_cdr(Body));
        false -> Body
    end,
    H = case (is_list(B1) andalso B1 =/= []) of
        true -> al_car(B1);
        false -> nil
    end,
    Hs = case al_truthy(H) of
        true -> xac_wu_sym_low(H);
        false -> ""
    end,
    Hcs = case al_truthy(H) of
        true -> xac_wu_head(H);
        false -> ""
    end,
    case ((is_list(B1) andalso B1 =/= []) andalso
        al_pairp(al_cdr(B1)) andalso
        (al_truthy(xac_starts_with_p(Hs, "!")) orelse al_truthy(xac_starts_with_p(Hcs, "!")))) of
        true -> al_cdr(B1);
        false -> B1
    end.

%% Insert variant constructor names from one `(data ...)` variant list into `acc`.
% local
% -spec xac_wu_add_data_variants(list(list()), xac_strset()) -> xac_strset().
xac_wu_add_data_variants(Vs, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Acc;
        false ->
            V = al_car(Vs),
            Nm = case ((al_at(V, 0) =:= sym) orelse (al_at(V, 0) =:= bsym)) of
                true -> string:lowercase(al_at(V, 1));
                false -> case ((al_at(V, 0) =:= list) andalso al_pairp(al_at(V, 1))) of
                    true -> xac_wu_sym_low(al_car(al_at(V, 1)));
                    false -> ""
                end
            end,
            xac_wu_add_data_variants(
                al_cdr(Vs),
                case (Nm =:= "") of
                    true -> Acc;
                    false -> al_put(Acc, Nm, true)
                end
            )
    end.

%% Insert symbol names from an `(import mod :only (...))` list into `acc`.
% local
% -spec xac_wu_add_only_syms(list(list()), xac_strset()) -> xac_strset().
xac_wu_add_only_syms(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            Nm = xac_wu_sym_low(al_car(Xs)),
            xac_wu_add_only_syms(
                al_cdr(Xs),
                case (Nm =:= "") of
                    true -> Acc;
                    false -> al_put(Acc, Nm, true)
                end
            )
    end.

%% Scan `(import mod opts...)` clauses, adding `:only` names to `dvars` and flagging unqualified imports.
% local
% -spec xac_wu_scan_import_opts(list(list()), xac_strset(), boolean(), boolean()) -> {xac_strset(), boolean()}.
xac_wu_scan_import_opts(Opts, Dvars, HasAs, HasOnly) ->
    case (Opts =:= nil orelse Opts =:= []) of
        true -> al_cons(Dvars, (not (al_truthy(HasAs) orelse al_truthy(HasOnly))));
        false ->
            Kw = xac_wu_sym_low(al_car(Opts)),
            case ((Kw =:= ":as") andalso al_pairp(al_cdr(Opts))) of
                true -> xac_wu_scan_import_opts(al_cdr(al_cdr(Opts)), Dvars, true, HasOnly);
                false -> case ((Kw =:= ":only") andalso al_pairp(al_cdr(Opts)) andalso (al_at(al_nth(1, Opts), 0) =:= list)) of
                    true -> xac_wu_scan_import_opts(
                        al_cdr(al_cdr(Opts)),
                        xac_wu_add_only_syms(al_at(al_nth(1, Opts), 1), Dvars),
                        HasAs,
                        true
                    );
                    false -> al_cons(Dvars, true)
                end
            end
    end.

%% Collect `(vec dvars has-unqual-imp macs)` across top-level and `(module ...)` forms.
% local
% -spec xac_wu_collect_top_info(list(list()), xac_strset(), boolean(), xac_strset()) -> list().
xac_wu_collect_top_info(Forms, Dvars, Unqual, Macs) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_vec([Dvars, Unqual, Macs]);
        false ->
            F = al_car(Forms),
            H = xac_wu_head(F),
            case ((H =:= "module") andalso al_pairp(al_at(F, 1)) andalso al_pairp(al_cdr(al_at(F, 1)))) of
                true -> xac_wu_collect_top_info((al_cdr(al_cdr(al_at(F, 1))) ++ al_cdr(Forms)), Dvars, Unqual, Macs);
                false -> case ((H =:= "data") andalso al_pairp(al_at(F, 1)) andalso al_pairp(al_cdr(al_at(F, 1)))) of
                    true -> xac_wu_collect_top_info(
                        al_cdr(Forms),
                        xac_wu_add_data_variants(al_cdr(al_cdr(al_at(F, 1))), Dvars),
                        Unqual,
                        Macs
                    );
                    false -> case ((H =:= "import") andalso al_pairp(al_at(F, 1)) andalso al_pairp(al_cdr(al_at(F, 1)))) of
                        true -> Ir = xac_wu_scan_import_opts(al_cdr(al_cdr(al_at(F, 1))), Dvars, nil, nil),
                        xac_wu_collect_top_info(
                            al_cdr(Forms),
                            al_car(Ir),
                            case Unqual of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(Ir) end,
                            Macs
                        );
                        false -> case ((H =:= "defmacro") andalso al_pairp(al_at(F, 1)) andalso al_pairp(al_cdr(al_at(F, 1)))) of
                            true -> Mn = xac_wu_sym_low(al_nth(1, al_at(F, 1))),
                            xac_wu_collect_top_info(
                                al_cdr(Forms),
                                Dvars,
                                Unqual,
                                case (Mn =:= "") of
                                    true -> Macs;
                                    false -> al_put(Macs, Mn, true)
                                end
                            );
                            false -> xac_wu_collect_top_info(al_cdr(Forms), Dvars, Unqual, Macs)
                        end
                    end
                end
            end
    end.

%% Bind pattern variables from a spanned `match` pattern (list, dotted pair, or vector) into `env`.
% local
% -spec xac_wu_bind_pat_stk(list(list()), xac_strset()) -> xac_strset().
xac_wu_bind_pat_stk(Stk, Env) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Env;
        false ->
            P = al_car(Stk),
            Rest = al_cdr(Stk),
            case ((al_at(P, 0) =:= sym) orelse (al_at(P, 0) =:= bsym)) of
                true -> Nm = string:lowercase(al_at(P, 1)),
                xac_wu_bind_pat_stk(
                    Rest,
                    case ((Nm =:= "_") orelse
                        (Nm =:= "nil") orelse
                        (Nm =:= "t") orelse
                        (Nm =:= ".") orelse
                        al_truthy(xac_starts_with_p(Nm, ":"))) of
                        true -> Env;
                        false -> al_put(Env, Nm, true)
                    end
                );
                false -> case (al_at(P, 0) =:= list) of
                    true -> H = xac_wu_head(P),
                    case ((H =:= "quote") orelse (H =:= "quasiquote")) of
                        true -> xac_wu_bind_pat_stk(Rest, Env);
                        false ->
                            xac_wu_bind_pat_stk(
                                case al_pairp(al_at(P, 1)) of
                                    true -> (al_cdr(al_at(P, 1)) ++ Rest);
                                    false -> Rest
                                end,
                                Env
                            )
                    end;
                    false -> case (al_at(P, 0) =:= dlist) of
                        true -> xac_wu_bind_pat_stk((al_car(al_at(P, 1)) ++ al_cons(al_cdr(al_at(P, 1)), Rest)), Env);
                        false -> case (al_at(P, 0) =:= vec) of
                            true -> xac_wu_bind_pat_stk((al_at(P, 1) ++ Rest), Env);
                            false -> xac_wu_bind_pat_stk(Rest, Env)
                        end
                    end
                end
            end
    end.

%% True when spanned `cond` test node `tst` is an unshadowed unconditional catch-all (`t`, `else`, or `otherwise`).
% local
% -spec xac_wu_cond_catchall_p(list(), xac_strset()) -> boolean().
xac_wu_cond_catchall_p(Tst, Env) ->
    case (not ((al_at(Tst, 0) =:= sym) orelse (al_at(Tst, 0) =:= bsym))) of
        true -> nil;
        false ->
            Nm = string:lowercase(al_at(Tst, 1)),
            (((Nm =:= "t") orelse (Nm =:= "else") orelse (Nm =:= "otherwise")) andalso
                (not maps:is_key(Nm, Env)))
    end.

%% True when any pattern in worklist `ps` (expanding `(or ...)` iteratively) is an unconditional catch-all.
% local
% -spec xac_wu_any_catchall_p(list(list()), xac_strset(), boolean()) -> boolean().
xac_wu_any_catchall_p(Ps, Dvars, Unqual) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            Pat = al_car(Ps),
            Rest = al_cdr(Ps),
            Pk = al_at(Pat, 0),
            case ((Pk =:= sym) orelse (Pk =:= bsym)) of
                true -> Raw = al_at(Pat, 1),
                Low = string:lowercase(Raw),
                C0 = case (al_len(Raw) > 0) of
                    true -> al_at(Raw, 0);
                    false -> 0
                end,
                case ((Low =:= "_") orelse (Low =:= "else")) of
                    true -> true;
                    false -> case ((Low =:= "nil") orelse (Low =:= "t") orelse (Low =:= ".")) of
                        true -> xac_wu_any_catchall_p(Rest, Dvars, Unqual);
                        false -> case (al_truthy(xac_starts_with_p(Low, ":")) orelse (string_find(Raw, "/", 0) >= 0)) of
                            true -> xac_wu_any_catchall_p(Rest, Dvars, Unqual);
                            false -> case maps:is_key(Low, Dvars) of
                                true -> xac_wu_any_catchall_p(Rest, Dvars, Unqual);
                                false -> case ((C0 >= 65) andalso (C0 =< 90)) of
                                    true -> xac_wu_any_catchall_p(Rest, Dvars, Unqual);
                                    false -> case al_truthy(Unqual) of
                                        true -> xac_wu_any_catchall_p(Rest, Dvars, Unqual);
                                        false -> true
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> case ((Pk =:= list) andalso (xac_wu_head(Pat) =:= "or")) of
                    true -> xac_wu_any_catchall_p((al_cdr(al_at(Pat, 1)) ++ Rest), Dvars, Unqual);
                    false -> xac_wu_any_catchall_p(Rest, Dvars, Unqual)
                end
            end
    end.

%% True when a spanned `match` pattern is an unconditional catch-all (`_`, `else`, safe bare variable, or `or` with one).
% local
% -spec xac_wu_match_catchall_p(list(), xac_strset(), boolean()) -> boolean().
xac_wu_match_catchall_p(Pat, Dvars, Unqual) ->
    xac_wu_any_catchall_p([Pat], Dvars, Unqual).

%% Push `(vec node env qq)` frames for reversed spanned nodes `rxs` onto `stk`.
% local
% -spec xac_wu_push_nodes_rev(list(list()), xac_strset(), integer(), list(list())) -> list(list()).
xac_wu_push_nodes_rev(Rxs, Env, Qq, Stk) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Stk;
        false -> xac_wu_push_nodes_rev(al_cdr(Rxs), Env, Qq, al_cons(al_vec([al_car(Rxs), Env, Qq]), Stk))
    end.

%% Push `(vec node env qq)` frames for spanned nodes `xs` onto `stk` preserving source order.
% local
% -spec xac_wu_push_nodes(list(list()), xac_strset(), integer(), list(list())) -> list(list()).
xac_wu_push_nodes(Xs, Env, Qq, Stk) ->
    xac_wu_push_nodes_rev(lists:reverse(Xs), Env, Qq, Stk).

%% Check `cond` clauses for arms after an unconditional catch-all, pushing reachable arms onto `stk`.
% local
% -spec xac_wu_check_cond(list(list()), boolean(), string(), xac_strset(), list(list()), list(list())) -> list().
xac_wu_check_cond(Cls, Seen, Src, Env, Stk, Ws) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_vec([Stk, Ws]);
        false ->
            Cl = al_car(Cls),
            case al_truthy(Seen) of
                true -> W = al_vec([
                    "unreachable",
                    xac_wu_snippet(Src, Cl),
                    "unreachable cond arm after unconditional catch-all",
                    al_at(Cl, 2),
                    al_at(Cl, 3)
                ]),
                xac_wu_check_cond(al_cdr(Cls), true, Src, Env, Stk, al_cons(W, Ws));
                false -> case ((al_at(Cl, 0) =:= list) andalso al_pairp(al_at(Cl, 1))) of
                    true -> Elems = al_at(Cl, 1),
                    Tst = al_car(Elems),
                    Ca = xac_wu_cond_catchall_p(Tst, Env),
                    Stk2 = xac_wu_push_nodes(Elems, Env, 0, Stk),
                    xac_wu_check_cond(al_cdr(Cls), Ca, Src, Env, Stk2, Ws);
                    false -> xac_wu_check_cond(al_cdr(Cls), nil, Src, Env, Stk, Ws)
                end
            end
    end.

%% Check `match` clauses for arms after an unguarded catch-all, pushing reachable guards/bodies onto `stk`.
% local
% -spec xac_wu_check_match(list(list()), boolean(), string(), xac_strset(), xac_strset(), boolean(), list(list()), list(list())) -> list().
xac_wu_check_match(Cls, Seen, Src, Env, Dvars, Unqual, Stk, Ws) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_vec([Stk, Ws]);
        false ->
            Cl = al_car(Cls),
            case al_truthy(Seen) of
                true -> W = al_vec([
                    "unreachable",
                    xac_wu_snippet(Src, Cl),
                    "unreachable match arm after unguarded catch-all pattern",
                    al_at(Cl, 2),
                    al_at(Cl, 3)
                ]),
                xac_wu_check_match(al_cdr(Cls), true, Src, Env, Dvars, Unqual, Stk, al_cons(W, Ws));
                false -> case ((al_at(Cl, 0) =:= list) andalso al_pairp(al_at(Cl, 1))) of
                    true -> Elems = al_at(Cl, 1),
                    Pat = al_car(Elems),
                    Crest = al_cdr(Elems),
                    Guarded = ((is_list(Crest) andalso Crest =/= []) andalso (xac_wu_sym_low(al_car(Crest)) =:= ":when")),
                    Env2 = case (xac_wu_sym_low(Pat) =:= "else") of
                        true -> Env;
                        false -> xac_wu_bind_pat_stk([Pat], Env)
                    end,
                    BodyNodes = case al_truthy(Guarded) of
                        true -> al_cdr(Crest);
                        false -> Crest
                    end,
                    Stk2 = xac_wu_push_nodes(BodyNodes, Env2, 0, Stk),
                    Ca = case (not al_truthy(Guarded)) of
                        true ->
                            xac_wu_match_catchall_p(Pat, Dvars, Unqual);
                        false -> nil
                    end,
                    xac_wu_check_match(al_cdr(Cls), Ca, Src, Env, Dvars, Unqual, Stk2, Ws);
                    false -> xac_wu_check_match(al_cdr(Cls), nil, Src, Env, Dvars, Unqual, Stk, Ws)
                end
            end
    end.

%% Check `(if test then [else])` for constant `nil`/`t` conditions with dead branches.
% local
% -spec xac_wu_check_if(list(list()), string(), xac_strset(), list(list()), list(list())) -> list().
xac_wu_check_if(Args, Src, Env, Stk, Ws) ->
    case ((Args =:= nil orelse Args =:= []) orelse al_null(al_cdr(Args))) of
        true -> al_vec([xac_wu_push_nodes(Args, Env, 0, Stk), Ws]);
        false ->
            Tst = al_car(Args),
            Thn = al_nth(1, Args),
            HasEls = al_pairp(al_cdr(al_cdr(Args))),
            Els = case al_truthy(HasEls) of
                true -> al_nth(2, Args);
                false -> nil
            end,
            Tlow = xac_wu_sym_low(Tst),
            case ((al_at(Tst, 0) =:= sym) andalso (Tlow =:= "nil") andalso (not maps:is_key("nil", Env))) of
                true -> W = al_vec([
                    "unreachable",
                    xac_wu_snippet(Src, Thn),
                    "dead then-branch in constant (if nil ...)",
                    al_at(Thn, 2),
                    al_at(Thn, 3)
                ]),
                al_vec([
                    case al_truthy(HasEls) of
                        true -> al_cons(al_vec([Els, Env, 0]), Stk);
                        false -> Stk
                    end,
                    al_cons(W, Ws)
                ]);
                false -> case (((al_at(Tst, 0) =:= sym) orelse (al_at(Tst, 0) =:= bsym)) andalso
                    (Tlow =:= "t") andalso
                    (not maps:is_key("t", Env))) of
                    true -> Stk2 = al_cons(al_vec([Thn, Env, 0]), Stk),
                    case al_truthy(HasEls) of
                        true ->
                            al_vec([
                                Stk2,
                                al_cons(al_vec([
                                    "unreachable",
                                    xac_wu_snippet(Src, Els),
                                    "dead else-branch in constant (if t ...)",
                                    al_at(Els, 2),
                                    al_at(Els, 3)
                                ]), Ws)
                            ]);
                        false -> al_vec([Stk2, Ws])
                    end;
                    false -> al_vec([xac_wu_push_nodes(Args, Env, 0, Stk), Ws])
                end
            end
    end.

%% Push `let` binding init expressions and body onto `stk` with bound names added to `benv`.
% local
% -spec xac_wu_push_let(list(list()), list(list()), xac_strset(), xac_strset(), list(list())) -> list(list()).
xac_wu_push_let(Bnds, Body, Env, Benv, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xac_wu_push_nodes(Body, Benv, 0, Stk);
        false ->
            B = al_car(Bnds),
            case ((al_at(B, 0) =:= list) andalso al_pairp(al_at(B, 1)) andalso al_pairp(al_cdr(al_at(B, 1)))) of
                true ->
                    Nm = xac_wu_binder_name(al_car(al_at(B, 1))),
                    Benv2 = case ((Nm =:= "") orelse (Nm =:= "_")) of
                        true -> Benv;
                        false -> al_put(Benv, Nm, true)
                    end,
                    xac_wu_push_let(
                        al_cdr(Bnds),
                        Body,
                        Env,
                        Benv2,
                        al_cons(al_vec([al_nth(1, al_at(B, 1)), Env, 0]), Stk)
                    );
                false -> xac_wu_push_let(al_cdr(Bnds), Body, Env, Benv, Stk)
            end
    end.

%% Push `let*` (or `let-some`/`let-result`) binding init expressions sequentially and body onto `stk`.
% local
% -spec xac_wu_push_letstar(list(list()), list(list()), xac_strset(), list(list())) -> list(list()).
xac_wu_push_letstar(Bnds, Body, Env, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xac_wu_push_nodes(Body, Env, 0, Stk);
        false ->
            B = al_car(Bnds),
            case ((al_at(B, 0) =:= list) andalso al_pairp(al_at(B, 1)) andalso al_pairp(al_cdr(al_at(B, 1)))) of
                true ->
                    Nm = xac_wu_binder_name(al_car(al_at(B, 1))),
                    Env2 = case ((Nm =:= "") orelse (Nm =:= "_")) of
                        true -> Env;
                        false -> al_put(Env, Nm, true)
                    end,
                    xac_wu_push_letstar(
                        al_cdr(Bnds),
                        Body,
                        Env2,
                        al_cons(al_vec([al_nth(1, al_at(B, 1)), Env, 0]), Stk)
                    );
                false -> xac_wu_push_letstar(al_cdr(Bnds), Body, Env, Stk)
            end
    end.

%% Push executable bodies of `(case scrut ((d1 ...) body...) (else body...))` without walking datum lists.
% local
% -spec xac_wu_push_case(list(list()), xac_strset(), list(list())) -> list(list()).
xac_wu_push_case(Cls, Env, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case ((al_at(Cl, 0) =:= list) andalso al_pairp(al_at(Cl, 1))) of
                true -> xac_wu_push_case(al_cdr(Cls), Env, xac_wu_push_nodes(al_cdr(al_at(Cl, 1)), Env, 0, Stk));
                false -> xac_wu_push_case(al_cdr(Cls), Env, Stk)
            end
    end.

%% Dispatch one live (`qq == 0`) spanned `'list` node for unreachable-branch analysis.
% local
% -spec xac_wu_step_list(list(), string(), xac_strset(), list(), list(list()), list(list())) -> list().
xac_wu_step_list(Nd, Src, Env, Info, Rest, Ws) ->
    Elems = al_at(Nd, 1),
    H = case (is_list(Elems) andalso Elems =/= []) of
        true -> xac_wu_sym_low(al_car(Elems));
        false -> ""
    end,
    Args = case (is_list(Elems) andalso Elems =/= []) of
        true -> al_cdr(Elems);
        false -> nil
    end,
    Dvars = al_at(Info, 0),
    Unqual = al_at(Info, 1),
    Macs = al_at(Info, 2),
    case ((H =:= "quote") orelse
        (H =:= "type") orelse
        (H =:= "struct") orelse
        (H =:= "defstruct") orelse
        (H =:= "data") orelse
        (H =:= "newtype") orelse
        (H =:= "import") orelse
        (H =:= "export") orelse
        (H =:= "trait") orelse
        (H =:= "extern-c") orelse
        (H =:= "export-c") orelse
        maps:is_key(H, Macs)) of
        true -> al_vec([Rest, Ws]);
        false -> case (H =:= "quasiquote") of
            true -> al_vec([xac_wu_push_nodes(Args, Env, 1, Rest), Ws]);
            false -> case ((H =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                true -> al_vec([xac_wu_push_case(al_cdr(Args), Env, al_cons(al_vec([al_car(Args), Env, 0]), Rest)), Ws]);
                false -> case (H =:= "cond") of
                    true -> xac_wu_check_cond(Args, nil, Src, Env, Rest, Ws);
                    false -> case ((H =:= "match") andalso (is_list(Args) andalso Args =/= [])) of
                        true -> xac_wu_check_match(
                            al_cdr(Args),
                            nil,
                            Src,
                            Env,
                            Dvars,
                            Unqual,
                            al_cons(al_vec([al_car(Args), Env, 0]), Rest),
                            Ws
                        );
                        false -> case (H =:= "if") of
                            true -> xac_wu_check_if(Args, Src, Env, Rest, Ws);
                            false -> case ((H =:= "module") andalso (is_list(Args) andalso Args =/= [])) of
                                true -> al_vec([xac_wu_push_nodes(al_cdr(Args), Env, 0, Rest), Ws]);
                                false -> case ((H =:= "impl") andalso (is_list(Args) andalso Args =/= [])) of
                                    true -> al_vec([xac_wu_push_nodes(al_cdr(Args), Env, 0, Rest), Ws]);
                                    false -> case (((H =:= "def") orelse
                                            (H =:= "def-") orelse
                                            (H =:= "defun") orelse
                                            (H =:= "defun-local") orelse
                                            (H =:= "defmacro")) andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args)) andalso
                                        (al_at(al_nth(1, Args), 0) =:= list)) of
                                        true -> Env2 = xac_wu_bind_params(al_at(al_nth(1, Args), 1), #{}),
                                        Body = xac_wu_skip_ret_eff(al_cdr(al_cdr(Args))),
                                        al_vec([xac_wu_push_nodes(Body, Env2, 0, Rest), Ws]);
                                        false -> case ((H =:= "lambda") andalso
                                            (is_list(Args) andalso Args =/= []) andalso
                                            (al_at(al_car(Args), 0) =:= list)) of
                                            true -> Env2_1 = xac_wu_bind_params(al_at(al_car(Args), 1), Env),
                                            Body_1 = xac_wu_skip_ret_eff(al_cdr(Args)),
                                            al_vec([xac_wu_push_nodes(Body_1, Env2_1, 0, Rest), Ws]);
                                            false -> case ((H =:= "let") andalso (is_list(Args) andalso Args =/= [])) of
                                                true -> Named = (((al_at(al_car(Args), 0) =:= sym) orelse (al_at(al_car(Args), 0) =:= bsym)) andalso
                                                    al_pairp(al_cdr(Args)) andalso
                                                    (al_at(al_nth(1, Args), 0) =:= list)),
                                                BndsNd = case al_truthy(Named) of
                                                    true -> al_nth(1, Args);
                                                    false -> al_car(Args)
                                                end,
                                                Body_2 = case al_truthy(Named) of
                                                    true -> al_cdr(al_cdr(Args));
                                                    false -> al_cdr(Args)
                                                end,
                                                Benv0 = case al_truthy(Named) of
                                                    true -> al_put(Env, xac_wu_sym_low(al_car(Args)), true);
                                                    false -> Env
                                                end,
                                                case (al_at(BndsNd, 0) =:= list) of
                                                    true -> al_vec([xac_wu_push_let(al_at(BndsNd, 1), Body_2, Env, Benv0, Rest), Ws]);
                                                    false -> al_vec([xac_wu_push_nodes(Args, Env, 0, Rest), Ws])
                                                end;
                                                false -> case (((H =:= "let*") orelse (H =:= "and-let*")) andalso
                                                    (is_list(Args) andalso Args =/= []) andalso
                                                    (al_at(al_car(Args), 0) =:= list)) of
                                                    true -> al_vec([xac_wu_push_letstar(al_at(al_car(Args), 1), al_cdr(Args), Env, Rest), Ws]);
                                                    false -> case (((H =:= "let-some") orelse (H =:= "let-result")) andalso
                                                        (is_list(Args) andalso Args =/= []) andalso
                                                        (al_at(al_car(Args), 0) =:= list)) of
                                                        true -> A0 = al_at(al_car(Args), 1),
                                                        HasCtors = ((is_list(A0) andalso A0 =/= []) andalso
                                                            (not (al_at(al_car(A0), 0) =:= list)) andalso
                                                            al_pairp(al_cdr(Args)) andalso
                                                            (al_at(al_nth(1, Args), 0) =:= list)),
                                                        Bnds = case al_truthy(HasCtors) of
                                                            true -> al_at(al_nth(1, Args), 1);
                                                            false -> A0
                                                        end,
                                                        Body_3 = case al_truthy(HasCtors) of
                                                            true -> al_cdr(al_cdr(Args));
                                                            false -> al_cdr(Args)
                                                        end,
                                                        al_vec([xac_wu_push_letstar(Bnds, Body_3, Env, Rest), Ws]);
                                                        false -> case (((H =:= "if-some") orelse (H =:= "if-let") orelse (H =:= "when-let")) andalso
                                                            (is_list(Args) andalso Args =/= []) andalso
                                                            al_pairp(al_cdr(Args)) andalso
                                                            (al_at(al_car(Args), 0) =:= list) andalso
                                                            al_pairp(al_at(al_car(Args), 1)) andalso
                                                            al_pairp(al_cdr(al_at(al_car(Args), 1)))) of
                                                            true -> Spec = al_at(al_car(Args), 1),
                                                            Nm = xac_wu_binder_name(al_car(Spec)),
                                                            Env2_2 = case ((Nm =:= "") orelse (Nm =:= "_")) of
                                                                true -> Env;
                                                                false -> al_put(Env, Nm, true)
                                                            end,
                                                            S1 = case al_pairp(al_cdr(al_cdr(Args))) of
                                                                true -> al_cons(al_vec([al_nth(2, Args), Env, 0]), Rest);
                                                                false -> Rest
                                                            end,
                                                            al_vec([
                                                                [al_vec([al_nth(1, Spec), Env, 0]) | al_cons(al_vec([al_nth(1, Args), Env2_2, 0]), S1)],
                                                                Ws
                                                            ]);
                                                            false -> case (((H =:= "dolist") orelse (H =:= "dotimes")) andalso
                                                                (is_list(Args) andalso Args =/= []) andalso
                                                                (al_at(al_car(Args), 0) =:= list) andalso
                                                                al_pairp(al_at(al_car(Args), 1)) andalso
                                                                al_pairp(al_cdr(al_at(al_car(Args), 1)))) of
                                                                true -> Spec_1 = al_at(al_car(Args), 1),
                                                                Nm_1 = xac_wu_binder_name(al_car(Spec_1)),
                                                                Env2_3 = case ((Nm_1 =:= "") orelse (Nm_1 =:= "_")) of
                                                                    true -> Env;
                                                                    false -> al_put(Env, Nm_1, true)
                                                                end,
                                                                al_vec([
                                                                    al_cons(al_vec([al_nth(1, Spec_1), Env, 0]), xac_wu_push_nodes(al_cdr(Args), Env2_3, 0, Rest)),
                                                                    Ws
                                                                ]);
                                                                false -> case (((H =:= "bind") orelse (H =:= "mv-let")) andalso
                                                                    (is_list(Args) andalso Args =/= []) andalso
                                                                    al_pairp(al_cdr(Args)) andalso
                                                                    (al_at(al_car(Args), 0) =:= list)) of
                                                                    true -> Env2_4 = xac_wu_bind_params(al_at(al_car(Args), 1), Env),
                                                                    al_vec([
                                                                        al_cons(al_vec([al_nth(1, Args), Env, 0]), xac_wu_push_nodes(al_cdr(al_cdr(Args)), Env2_4, 0, Rest)),
                                                                        Ws
                                                                    ]);
                                                                    false -> al_vec([xac_wu_push_nodes(Elems, Env, 0, Rest), Ws])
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

%% Explicit-stack walker collecting located unreachable warnings across spanned AST nodes.
% local
% -spec xac_wu_walk(list(list()), string(), list(), list(list())) -> list(list()).
xac_wu_walk(Stk, Src, Info, Ws) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> lists:reverse(Ws);
        false ->
            Fr = al_car(Stk),
            Nd = al_at(Fr, 0),
            Env = al_at(Fr, 1),
            Qq = al_at(Fr, 2),
            Rest = al_cdr(Stk),
            K = al_at(Nd, 0),
            case ((K =:= sym) orelse (K =:= bsym) orelse (K =:= str) orelse (K =:= num) orelse (K =:= quote)) of
                true -> xac_wu_walk(Rest, Src, Info, Ws);
                false -> case (K =:= vec) of
                    true -> case (Qq > 0) of
                        true -> xac_wu_walk(xac_wu_push_nodes(al_at(Nd, 1), Env, Qq, Rest), Src, Info, Ws);
                        false -> xac_wu_walk(Rest, Src, Info, Ws)
                    end;
                    false -> case (K =:= dlist) of
                        true -> case (Qq > 0) of
                            true ->
                                xac_wu_walk(
                                    xac_wu_push_nodes(
                                        al_car(al_at(Nd, 1)),
                                        Env,
                                        Qq,
                                        al_cons(al_vec([al_cdr(al_at(Nd, 1)), Env, Qq]), Rest)
                                    ),
                                    Src,
                                    Info,
                                    Ws
                                );
                            false -> xac_wu_walk(Rest, Src, Info, Ws)
                        end;
                        false -> case (K =:= qq) of
                            true -> xac_wu_walk(al_cons(al_vec([al_at(Nd, 1), Env, al_wrap((Qq + 1))]), Rest), Src, Info, Ws);
                            false -> case ((K =:= unq) orelse (K =:= unqs)) of
                                true -> case (Qq > 0) of
                                    true -> xac_wu_walk(al_cons(al_vec([al_at(Nd, 1), Env, al_wrap((Qq - 1))]), Rest), Src, Info, Ws);
                                    false -> xac_wu_walk(Rest, Src, Info, Ws)
                                end;
                                false -> case (Qq > 0) of
                                    true -> H = xac_wu_head(Nd),
                                    case (H =:= "quasiquote") of
                                        true -> xac_wu_walk(xac_wu_push_nodes(al_cdr(al_at(Nd, 1)), Env, al_wrap((Qq + 1)), Rest), Src, Info, Ws);
                                        false -> case ((H =:= "unquote") orelse (H =:= "unquote-splicing")) of
                                            true -> xac_wu_walk(xac_wu_push_nodes(al_cdr(al_at(Nd, 1)), Env, al_wrap((Qq - 1)), Rest), Src, Info, Ws);
                                            false -> xac_wu_walk(xac_wu_push_nodes(al_at(Nd, 1), Env, Qq, Rest), Src, Info, Ws)
                                        end
                                    end;
                                    false -> R = xac_wu_step_list(Nd, Src, Env, Info, Rest, Ws),
                                    xac_wu_walk(al_at(R, 0), Src, Info, al_at(R, 1))
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Run `--warn=unreachable` analysis directly on user source `src` with fail-closed `xa-std-parse-lisp` parity checking.
% !caps: !try
% -spec xac_warn_analyze_unreachable(string()) -> list(list()).
xac_warn_analyze_unreachable(Src) ->
    Pr = al_try(fun() -> xa_std_parse_lisp(Src) end),
    case (not (al_at(Pr, 0) =:= ok)) of
        true -> nil;
        false ->
            Rtops = al_at(Pr, 1),
            Stops = xac_wu_parse_loop(Src, 0, al_len(Src), 1, 0, nil, nil),
            Verified = case ((Stops =:= nil orelse Stops =:= []) orelse (not (al_len(Stops) =:= al_len(Rtops)))) of
                true -> nil;
                false -> xac_wu_filter_parity(Stops, Rtops, nil)
            end,
            case (Verified =:= nil orelse Verified =:= []) of
                true -> nil;
                false ->
                    Info = xac_wu_collect_top_info(Stops, #{}, nil, #{}),
                    xac_wu_walk(xac_wu_push_nodes(Verified, #{}, 0, nil), Src, Info, nil)
            end
    end.

%% Extract declared lowercased field type names (`""` when untyped or non-atomic) from variant field specs `fs`.
% local
% -spec xac_wne_field_types(list(list()), list(string())) -> list(string()).
xac_wne_field_types(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fs),
            Ft = case ((al_at(F, 0) =:= list) andalso al_pairp(al_at(F, 1)) andalso al_pairp(al_cdr(al_at(F, 1)))) of
                true -> xac_wu_sym_low(al_nth(1, al_at(F, 1)));
                false -> ""
            end,
            xac_wne_field_types(al_cdr(Fs), al_cons(Ft, Acc))
    end.

%% Extract constructor descriptors `(vec low-name orig-name arity ftypes)` from `(data TypeName (Ctor ...) ...)`,
%% skipping `:keyword` option pairs (e.g. `:derive (...)`).
% local
% -spec xac_wne_data_ctors(list(list()), list(list())) -> list(list()).
xac_wne_data_ctors(Vs, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            V = al_car(Vs),
            K = al_at(V, 0),
            case (((K =:= sym) orelse (K =:= bsym)) andalso
                (al_len(al_at(V, 1)) > 0) andalso
                (al_at(al_at(V, 1), 0) =:= 58)) of
                true -> xac_wne_data_ctors(
                    case al_pairp(al_cdr(Vs)) of
                        true -> al_cdr(al_cdr(Vs));
                        false -> nil
                    end,
                    Acc
                );
                false -> case ((K =:= list) andalso
                    al_pairp(al_at(V, 1)) andalso
                    ((al_at(al_car(al_at(V, 1)), 0) =:= sym) orelse (al_at(al_car(al_at(V, 1)), 0) =:= bsym)) andalso
                    (al_len(al_at(al_car(al_at(V, 1)), 1)) > 0) andalso
                    (al_at(al_at(al_car(al_at(V, 1)), 1), 0) =:= 58)) of
                    true -> xac_wne_data_ctors(al_cdr(Vs), Acc);
                    false -> case ((K =:= sym) orelse (K =:= bsym)) of
                        true -> Orig = al_at(V, 1),
                        xac_wne_data_ctors(
                            al_cdr(Vs),
                            case (al_len(Orig) > 0) of
                                true -> al_cons(al_vec([string:lowercase(Orig), Orig, 0, nil]), Acc);
                                false -> Acc
                            end
                        );
                        false -> case ((K =:= list) andalso
                            al_pairp(al_at(V, 1)) andalso
                            ((al_at(al_car(al_at(V, 1)), 0) =:= sym) orelse (al_at(al_car(al_at(V, 1)), 0) =:= bsym))) of
                            true -> Elems = al_at(V, 1),
                            Orig_1 = al_at(al_car(Elems), 1),
                            Ar = al_len(al_cdr(Elems)),
                            Fts = xac_wne_field_types(al_cdr(Elems), nil),
                            xac_wne_data_ctors(
                                al_cdr(Vs),
                                case (al_len(Orig_1) > 0) of
                                    true -> al_cons(al_vec([string:lowercase(Orig_1), Orig_1, Ar, Fts]), Acc);
                                    false -> Acc
                                end
                            );
                            false -> xac_wne_data_ctors(al_cdr(Vs), Acc)
                        end
                    end
                end
            end
    end.

%% Register lowercased constructor names from `ctors` for `tlow` into `ctor-adt` (marking collisions as `""`).
% local
% -spec xac_wne_reg_ctors(list(list()), string(), map()) -> map().
xac_wne_reg_ctors(Ctors, Tlow, M) ->
    case (Ctors =:= nil orelse Ctors =:= []) of
        true -> M;
        false ->
            C = al_at(al_car(Ctors), 0),
            Prev = maps:get(C, M, nil),
            Val = case (Prev =:= nil orelse Prev =:= []) of
                true -> Tlow;
                false -> case (Prev =:= Tlow) of
                    true -> Tlow;
                    false -> ""
                end
            end,
            xac_wne_reg_ctors(al_cdr(Ctors), Tlow, al_put(M, C, Val))
    end.

%% Explicit-stack collector over top-level and `(module ...)` forms building `(cons adt-m c2a)` in O(1) call stack.
% local
% -spec xac_wne_collect_adts_stk(list(list()), list(list(list())), map(), map()) -> {map(), map()}.
xac_wne_collect_adts_stk(Forms, Stk, AdtM, C2a) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true ->
            case (Stk =:= nil orelse Stk =:= []) of
                true -> al_cons(AdtM, C2a);
                false -> xac_wne_collect_adts_stk(al_car(Stk), al_cdr(Stk), AdtM, C2a)
            end;
        false ->
            Nd = al_car(Forms),
            Rem = al_cdr(Forms),
            H = xac_wu_head(Nd),
            case ((H =:= "module") andalso (al_at(Nd, 0) =:= list) andalso al_pairp(al_cdr(al_at(Nd, 1)))) of
                true -> xac_wne_collect_adts_stk(
                    al_cdr(al_cdr(al_at(Nd, 1))),
                    case (Rem =:= nil orelse Rem =:= []) of
                        true -> Stk;
                        false -> al_cons(Rem, Stk)
                    end,
                    AdtM,
                    C2a
                );
                false -> case ((H =:= "data") andalso
                    (al_at(Nd, 0) =:= list) andalso
                    al_pairp(al_cdr(al_at(Nd, 1))) andalso
                    al_pairp(al_cdr(al_cdr(al_at(Nd, 1))))) of
                    true -> TnNd = al_nth(1, al_at(Nd, 1)),
                    Orig = case ((al_at(TnNd, 0) =:= sym) orelse (al_at(TnNd, 0) =:= bsym)) of
                        true -> al_at(TnNd, 1);
                        false -> case ((al_at(TnNd, 0) =:= list) andalso
                            al_pairp(al_at(TnNd, 1)) andalso
                            ((al_at(al_car(al_at(TnNd, 1)), 0) =:= sym) orelse (al_at(al_car(al_at(TnNd, 1)), 0) =:= bsym))) of
                            true -> al_at(al_car(al_at(TnNd, 1)), 1);
                            false -> ""
                        end
                    end,
                    Tlow = string:lowercase(Orig),
                    Ctors = xac_wne_data_ctors(al_cdr(al_cdr(al_at(Nd, 1))), nil),
                    case ((al_len(Tlow) > 0) andalso (is_list(Ctors) andalso Ctors =/= [])) of
                        true ->
                            Dup = maps:is_key(Tlow, AdtM),
                            xac_wne_collect_adts_stk(
                                Rem,
                                Stk,
                                al_put(AdtM, Tlow, case al_truthy(Dup) of
                                    true -> nil;
                                    false -> al_vec([Orig, Ctors])
                                end),
                                xac_wne_reg_ctors(
                                    Ctors,
                                    case al_truthy(Dup) of
                                        true -> "";
                                        false -> Tlow
                                    end,
                                    C2a
                                )
                            );
                        false -> xac_wne_collect_adts_stk(Rem, Stk, AdtM, C2a)
                    end;
                    false -> xac_wne_collect_adts_stk(Rem, Stk, AdtM, C2a)
                end
            end
    end.

%% Collect `(cons adt-m c2a)` from top-level `(data ...)` forms (descending into `(module ...)` bodies);
%% `adt-m` maps lowercased type name -> `(vec orig-tname ctors)` (or `nil` on cross-module duplicate).
% local
% -spec xac_wne_collect_adts(list(list()), map(), map()) -> {map(), map()}.
xac_wne_collect_adts(Forms, AdtM, C2a) ->
    xac_wne_collect_adts_stk(Forms, nil, AdtM, C2a).

%% True when match arm `elems` carries a `:when` guard keyword (case-insensitive) at position 1.
% local
% -spec xac_wne_guarded_p(list(list())) -> boolean().
xac_wne_guarded_p(Elems) ->
    (al_pairp(al_cdr(Elems)) andalso (xac_wu_sym_low(al_nth(1, Elems)) =:= ":when")).

%% True when spanned pattern `pat` is an irrefutable wildcard or variable binder (not a literal, keyword, bool, or ADT ctor).
% local
% -spec xac_wne_irrefut_p(list(), map()) -> boolean().
xac_wne_irrefut_p(Pat, C2a) ->
    Pk = al_at(Pat, 0),
    case (not ((Pk =:= sym) orelse (Pk =:= bsym))) of
        true -> nil;
        false ->
            Nm = string:lowercase(al_at(Pat, 1)),
            case ((Nm =:= "_") orelse (Nm =:= "else") orelse (Nm =:= "otherwise")) of
                true -> true;
                false -> case (not al_null(maps:get(Nm, C2a, nil))) of
                    true -> nil;
                    false -> case ((Nm =:= "nil") orelse
                        (Nm =:= "t") orelse
                        (Nm =:= "true") orelse
                        (Nm =:= "false") orelse
                        ((al_len(Nm) > 0) andalso (al_at(Nm, 0) =:= 58))) of
                        true -> nil;
                        false -> true
                    end
                end
            end
    end.

%% True when every subpattern in `ps` is irrefutable.
% local
% -spec xac_wne_all_irrefut_p(list(list()), map()) -> boolean().
xac_wne_all_irrefut_p(Ps, C2a) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_truthy(xac_wne_irrefut_p(al_car(Ps), C2a)) of
            true -> xac_wne_all_irrefut_p(al_cdr(Ps), C2a);
            false -> nil
        end
    end.

%% Prepend a field-pattern row `row` onto constructor `cn`'s row list in `rows-m`.
% local
% -spec xac_wne_add_row(map(), string(), list(list())) -> map().
xac_wne_add_row(RowsM, Cn, Row) ->
    al_put(RowsM, Cn, al_cons(Row, al_map_get_or(RowsM, Cn, nil))).

%% Fold pattern worklist `pats` (expanding `(or ...)` case-insensitively) into `(vec wild refs seen rows-m)`.
%% When `guarded` is true, only `refs` is updated so guarded arms identify the ADT without claiming coverage.
% local
% -spec xac_wne_scan_pats(list(list()), map(), boolean(), boolean(), map(), map(), map()) -> list().
xac_wne_scan_pats(Pats, C2a, Guarded, Wild, Refs, Seen, RowsM) ->
    case ((Pats =:= nil orelse Pats =:= []) orelse ((not al_truthy(Guarded)) andalso al_truthy(Wild))) of
        true -> al_vec([Wild, Refs, Seen, RowsM]);
        false ->
            Pat = al_car(Pats),
            Pk = al_at(Pat, 0),
            case ((Pk =:= sym) orelse (Pk =:= bsym)) of
                true -> Nm = string:lowercase(al_at(Pat, 1)),
                case ((Nm =:= "_") orelse (Nm =:= "else") orelse (Nm =:= "otherwise")) of
                    true -> xac_wne_scan_pats(
                        al_cdr(Pats),
                        C2a,
                        Guarded,
                        case al_truthy(Guarded) of
                            true -> Wild;
                            false -> true
                        end,
                        Refs,
                        Seen,
                        RowsM
                    );
                    false -> case (not al_null(maps:get(Nm, C2a, nil))) of
                        true -> xac_wne_scan_pats(
                            al_cdr(Pats),
                            C2a,
                            Guarded,
                            Wild,
                            al_put(Refs, Nm, true),
                            case al_truthy(Guarded) of
                                true -> Seen;
                                false -> al_put(Seen, Nm, true)
                            end,
                            RowsM
                        );
                        false -> case ((Nm =:= "nil") orelse
                            (Nm =:= "t") orelse
                            (Nm =:= "true") orelse
                            (Nm =:= "false") orelse
                            ((al_len(Nm) > 0) andalso (al_at(Nm, 0) =:= 58))) of
                            true -> xac_wne_scan_pats(al_cdr(Pats), C2a, Guarded, Wild, Refs, Seen, RowsM);
                            false -> xac_wne_scan_pats(
                                al_cdr(Pats),
                                C2a,
                                Guarded,
                                case al_truthy(Guarded) of
                                    true -> Wild;
                                    false -> true
                                end,
                                Refs,
                                Seen,
                                RowsM
                            )
                        end
                    end
                end;
                false -> case ((Pk =:= list) andalso
                    al_pairp(al_at(Pat, 1)) andalso
                    ((al_at(al_car(al_at(Pat, 1)), 0) =:= sym) orelse (al_at(al_car(al_at(Pat, 1)), 0) =:= bsym))) of
                    true -> Elems = al_at(Pat, 1),
                    Cn = string:lowercase(al_at(al_car(Elems), 1)),
                    Fargs = al_cdr(Elems),
                    case (Cn =:= "or") of
                        true -> xac_wne_scan_pats((Fargs ++ al_cdr(Pats)), C2a, Guarded, Wild, Refs, Seen, RowsM);
                        false -> case (not al_null(maps:get(Cn, C2a, nil))) of
                            true -> Refs1 = al_put(Refs, Cn, true),
                            Irref = case (not al_truthy(Guarded)) of true -> xac_wne_all_irrefut_p(Fargs, C2a); false -> nil end,
                            Seen1 = case al_truthy(Irref) of
                                true -> al_put(Seen, Cn, true);
                                false -> Seen
                            end,
                            Rows1 = case (al_truthy(Guarded) orelse al_truthy(Irref)) of
                                true -> RowsM;
                                false -> xac_wne_add_row(RowsM, Cn, Fargs)
                            end,
                            xac_wne_scan_pats(al_cdr(Pats), C2a, Guarded, Wild, Refs1, Seen1, Rows1);
                            false -> xac_wne_scan_pats(al_cdr(Pats), C2a, Guarded, Wild, Refs, Seen, RowsM)
                        end
                    end;
                    false -> xac_wne_scan_pats(al_cdr(Pats), C2a, Guarded, Wild, Refs, Seen, RowsM)
                end
            end
    end.

%% True when spanned top-level arm pattern `pat` is bare `t` (an ADT match catch-all wildcard in Alien).
% local
% -spec xac_wne_top_t_p(list()) -> boolean().
xac_wne_top_t_p(Pat) ->
    (((al_at(Pat, 0) =:= sym) orelse (al_at(Pat, 0) =:= bsym)) andalso
        (string:lowercase(al_at(Pat, 1)) =:= "t")).

%% Scan match arms `(pat [:when g] body...)` returning `(vec has-catchall refs seen rows-m)`.
% local
% -spec xac_wne_scan_arms(list(list()), map(), boolean(), map(), map(), map()) -> list().
xac_wne_scan_arms(Arms, C2a, Wild, Refs, Seen, RowsM) ->
    case ((Arms =:= nil orelse Arms =:= []) orelse al_truthy(Wild)) of
        true -> al_vec([Wild, Refs, Seen, RowsM]);
        false ->
            Arm = al_car(Arms),
            case ((not (al_at(Arm, 0) =:= list)) orelse al_null(al_at(Arm, 1))) of
                true -> xac_wne_scan_arms(al_cdr(Arms), C2a, Wild, Refs, Seen, RowsM);
                false ->
                    Elems = al_at(Arm, 1),
                    Guarded = xac_wne_guarded_p(Elems),
                    Pat0 = al_car(Elems),
                    case ((not al_truthy(Guarded)) andalso al_truthy(xac_wne_top_t_p(Pat0))) of
                        true -> al_vec([true, Refs, Seen, RowsM]);
                        false ->
                            St = xac_wne_scan_pats([Pat0], C2a, Guarded, Wild, Refs, Seen, RowsM),
                            xac_wne_scan_arms(al_cdr(Arms), C2a, al_at(St, 0), al_at(St, 1), al_at(St, 2), al_at(St, 3))
                    end
            end
    end.

%% Return element at 0-based index `idx` of pattern row `row`, or nil.
% local
% -spec xac_wne_row_at(list(list()), integer()) -> any().
xac_wne_row_at(Row, Idx) ->
    case (Row =:= nil orelse Row =:= []) of
        true -> nil;
        false -> case (Idx =:= 0) of
            true -> al_car(Row);
            false -> xac_wne_row_at(al_cdr(Row), al_wrap((Idx - 1)))
        end
    end.

%% Find the first column index in `row` holding a refutable pattern, or -1 if all irrefutable.
% local
% -spec xac_wne_row_refut_col(list(list()), map(), integer()) -> integer().
xac_wne_row_refut_col(Row, C2a, Idx) ->
    case (Row =:= nil orelse Row =:= []) of
        true -> -1;
        false -> case (not al_truthy(xac_wne_irrefut_p(al_car(Row), C2a))) of
            true -> Idx;
            false -> xac_wne_row_refut_col(al_cdr(Row), C2a, al_wrap((Idx + 1)))
        end
    end.

%% True when any row in `rows` has all irrefutable patterns.
% local
% -spec xac_wne_any_wild_row_p(list(list(list())), map()) -> boolean().
xac_wne_any_wild_row_p(Rows, C2a) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> nil;
        false -> case al_truthy(xac_wne_all_irrefut_p(al_car(Rows), C2a)) of
            true -> true;
            false -> xac_wne_any_wild_row_p(al_cdr(Rows), C2a)
        end
    end.

%% Find the smallest column index across `rows` holding a refutable pattern, or -1.
% local
% -spec xac_wne_first_refut_col(list(list(list())), map(), integer()) -> integer().
xac_wne_first_refut_col(Rows, C2a, Best) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> Best;
        false ->
            C = xac_wne_row_refut_col(al_car(Rows), C2a, 0),
            xac_wne_first_refut_col(
                al_cdr(Rows),
                C2a,
                case ((C >= 0) andalso ((Best < 0) orelse (C < Best))) of
                    true -> C;
                    false -> Best
                end
            )
    end.

%% Inspect pattern `p` (expanding `(or ...)`) to update `(vec adt-name has-bool has-other)` for column classification.
% local
% -spec xac_wne_pat_col_info(list(list()), map(), string(), boolean(), boolean()) -> list().
xac_wne_pat_col_info(Ps, C2a, Adt, Hbool, Hoth) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse al_truthy(Hoth)) of
        true -> al_vec([Adt, Hbool, Hoth]);
        false ->
            P = al_car(Ps),
            Pk = al_at(P, 0),
            case al_truthy(xac_wne_irrefut_p(P, C2a)) of
                true -> xac_wne_pat_col_info(al_cdr(Ps), C2a, Adt, Hbool, Hoth);
                false -> case ((Pk =:= sym) orelse (Pk =:= bsym)) of
                    true -> Nm = string:lowercase(al_at(P, 1)),
                    case ((Nm =:= "t") orelse (Nm =:= "true") orelse (Nm =:= "nil") orelse (Nm =:= "false")) of
                        true -> xac_wne_pat_col_info(al_cdr(Ps), C2a, Adt, true, Hoth);
                        false -> case (not al_null(maps:get(Nm, C2a, nil))) of
                            true -> Tn = al_map_get_or(C2a, Nm, ""),
                            case ((Tn =:= "") orelse ((not (Adt =:= "")) andalso (not (Adt =:= Tn)))) of
                                true -> al_vec(["", Hbool, true]);
                                false -> xac_wne_pat_col_info(al_cdr(Ps), C2a, Tn, Hbool, Hoth)
                            end;
                            false -> al_vec(["", Hbool, true])
                        end
                    end;
                    false -> case ((Pk =:= list) andalso
                        al_pairp(al_at(P, 1)) andalso
                        ((al_at(al_car(al_at(P, 1)), 0) =:= sym) orelse (al_at(al_car(al_at(P, 1)), 0) =:= bsym))) of
                        true -> Cn = string:lowercase(al_at(al_car(al_at(P, 1)), 1)),
                        case (Cn =:= "or") of
                            true -> xac_wne_pat_col_info((al_cdr(al_at(P, 1)) ++ al_cdr(Ps)), C2a, Adt, Hbool, Hoth);
                            false -> case (not al_null(maps:get(Cn, C2a, nil))) of
                                true -> Tn_1 = al_map_get_or(C2a, Cn, ""),
                                case ((Tn_1 =:= "") orelse ((not (Adt =:= "")) andalso (not (Adt =:= Tn_1)))) of
                                    true -> al_vec(["", Hbool, true]);
                                    false -> xac_wne_pat_col_info(al_cdr(Ps), C2a, Tn_1, Hbool, Hoth)
                                end;
                                false -> al_vec(["", Hbool, true])
                            end
                        end;
                        false -> al_vec(["", Hbool, true])
                    end
                end
            end
    end.

%% Classify column `col` across all `rows` as `(vec adt-name has-bool has-other)`.
% local
% -spec xac_wne_col_info(list(list(list())), integer(), map(), string(), boolean(), boolean()) -> list().
xac_wne_col_info(Rows, Col, C2a, Adt, Hbool, Hoth) ->
    case ((Rows =:= nil orelse Rows =:= []) orelse al_truthy(Hoth)) of
        true -> al_vec([Adt, Hbool, Hoth]);
        false ->
            P = xac_wne_row_at(al_car(Rows), Col),
            case (P =:= nil orelse P =:= []) of
                true -> xac_wne_col_info(al_cdr(Rows), Col, C2a, Adt, Hbool, Hoth);
                false ->
                    St = xac_wne_pat_col_info([P], C2a, Adt, Hbool, Hoth),
                    xac_wne_col_info(al_cdr(Rows), Col, C2a, al_at(St, 0), al_at(St, 1), al_at(St, 2))
            end
    end.

%% Build `n` synthetic wildcard pattern nodes.
% local
% -spec xac_wne_wild_n(integer(), list(list())) -> list(list()).
xac_wne_wild_n(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xac_wne_wild_n(al_wrap((N - 1)), al_cons(al_vec([sym, "_", 0, 0, 0, 0]), Acc))
    end.

%% Replace column `col` in `row` with replacement pattern list `rep`.
% local
% -spec xac_wne_splice_col(list(list()), integer(), list(list()), list(list())) -> list(list()).
xac_wne_splice_col(Row, Col, Rep, Acc) ->
    case (Row =:= nil orelse Row =:= []) of
        true -> lists:reverse(Acc);
        false -> case (Col =:= 0) of
            true -> (lists:reverse(Acc) ++ (Rep ++ al_cdr(Row)));
            false -> xac_wne_splice_col(al_cdr(Row), al_wrap((Col - 1)), Rep, al_cons(al_car(Row), Acc))
        end
    end.

%% Collect subpattern lists matching constructor `(clow, arity)` from pattern worklist `ps` (expanding `(or ...)`),
%% deduplicating 0-arity matches and returning `'overflow` if expansion exceeds `cap` to prevent exponential DoS.
% local
% -spec xac_wne_match_ctor_pats(list(list()), string(), integer(), map(), integer(), integer(), list(list(list()))) -> any().
xac_wne_match_ctor_pats(Ps, Clow, Arity, C2a, Cap, Cnt, Acc) ->
    case (Cnt > Cap) of
        true -> overflow;
        false -> case (Ps =:= nil orelse Ps =:= []) of
            true -> lists:reverse(Acc);
            false -> P = al_car(Ps),
            Pk = al_at(P, 0),
            case al_truthy(xac_wne_irrefut_p(P, C2a)) of
                true -> case ((Arity =:= 0) andalso (is_list(Acc) andalso Acc =/= [])) of
                    true -> xac_wne_match_ctor_pats(al_cdr(Ps), Clow, Arity, C2a, Cap, Cnt, Acc);
                    false ->
                        xac_wne_match_ctor_pats(
                            al_cdr(Ps),
                            Clow,
                            Arity,
                            C2a,
                            Cap,
                            al_wrap((Cnt + 1)),
                            al_cons(xac_wne_wild_n(Arity, nil), Acc)
                        )
                end;
                false -> case ((Pk =:= sym) orelse (Pk =:= bsym)) of
                    true -> Nm = string:lowercase(al_at(P, 1)),
                    case ((Nm =:= Clow) andalso (Arity =:= 0)) of
                        true ->
                            case (is_list(Acc) andalso Acc =/= []) of
                                true -> xac_wne_match_ctor_pats(al_cdr(Ps), Clow, Arity, C2a, Cap, Cnt, Acc);
                                false -> xac_wne_match_ctor_pats(al_cdr(Ps), Clow, Arity, C2a, Cap, al_wrap((Cnt + 1)), al_cons(nil, Acc))
                            end;
                        false -> xac_wne_match_ctor_pats(al_cdr(Ps), Clow, Arity, C2a, Cap, Cnt, Acc)
                    end;
                    false -> case ((Pk =:= list) andalso
                        al_pairp(al_at(P, 1)) andalso
                        ((al_at(al_car(al_at(P, 1)), 0) =:= sym) orelse (al_at(al_car(al_at(P, 1)), 0) =:= bsym))) of
                        true -> Elems = al_at(P, 1),
                        Cn = string:lowercase(al_at(al_car(Elems), 1)),
                        Fargs = al_cdr(Elems),
                        case (Cn =:= "or") of
                            true -> xac_wne_match_ctor_pats((Fargs ++ al_cdr(Ps)), Clow, Arity, C2a, Cap, Cnt, Acc);
                            false -> case ((Cn =:= Clow) andalso (al_len(Fargs) =:= Arity)) of
                                true -> case ((Arity =:= 0) andalso (is_list(Acc) andalso Acc =/= [])) of
                                    true -> xac_wne_match_ctor_pats(al_cdr(Ps), Clow, Arity, C2a, Cap, Cnt, Acc);
                                    false -> xac_wne_match_ctor_pats(al_cdr(Ps), Clow, Arity, C2a, Cap, al_wrap((Cnt + 1)), al_cons(Fargs, Acc))
                                end;
                                false -> xac_wne_match_ctor_pats(al_cdr(Ps), Clow, Arity, C2a, Cap, Cnt, Acc)
                            end
                        end;
                        false -> xac_wne_match_ctor_pats(al_cdr(Ps), Clow, Arity, C2a, Cap, Cnt, Acc)
                    end
                end
            end
        end
    end.

%% Append spliced rows for each replacement subpattern list in `reps`, tracking row count against `cap`.
% local
% -spec xac_wne_push_spliced(list(list()), integer(), list(list(list())), integer(), integer(), list(list(list()))) -> any().
xac_wne_push_spliced(Row, Col, Reps, Cap, Cnt, Acc) ->
    case (Cnt > Cap) of
        true -> overflow;
        false -> case (Reps =:= nil orelse Reps =:= []) of
            true -> al_cons(Cnt, Acc);
            false -> xac_wne_push_spliced(
                Row,
                Col,
                al_cdr(Reps),
                Cap,
                al_wrap((Cnt + 1)),
                al_cons(xac_wne_splice_col(Row, Col, al_car(Reps), nil), Acc)
            )
        end
    end.

%% Specialize pattern matrix `rows` on column `col` for ADT constructor `(clow, arity)`, returning `'overflow` past `cap` rows.
% local
% -spec xac_wne_spec_ctor(list(list(list())), integer(), string(), integer(), map(), integer(), integer(), list(list(list()))) -> any().
xac_wne_spec_ctor(Rows, Col, Clow, Arity, C2a, Cap, Cnt, Acc) ->
    case (Cnt > Cap) of
        true -> overflow;
        false -> case (Rows =:= nil orelse Rows =:= []) of
            true -> lists:reverse(Acc);
            false -> Row = al_car(Rows),
            P = xac_wne_row_at(Row, Col),
            Reps = case (P =:= nil orelse P =:= []) of
                true -> nil;
                false -> xac_wne_match_ctor_pats([P], Clow, Arity, C2a, Cap, 0, nil)
            end,
            case (Reps =:= overflow) of
                true -> overflow;
                false ->
                    Pr = xac_wne_push_spliced(Row, Col, Reps, Cap, Cnt, Acc),
                    case (Pr =:= overflow) of
                        true -> overflow;
                        false -> xac_wne_spec_ctor(al_cdr(Rows), Col, Clow, Arity, C2a, Cap, al_car(Pr), al_cdr(Pr))
                    end
            end
        end
    end.

%% True when pattern worklist `ps` (expanding `(or ...)`) matches boolean value `want-t`.
% local
% -spec xac_wne_match_bool_p(list(list()), boolean(), map()) -> boolean().
xac_wne_match_bool_p(Ps, WantT, C2a) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            P = al_car(Ps),
            Pk = al_at(P, 0),
            case al_truthy(xac_wne_irrefut_p(P, C2a)) of
                true -> true;
                false -> case ((Pk =:= sym) orelse (Pk =:= bsym)) of
                    true -> Nm = string:lowercase(al_at(P, 1)),
                    case al_truthy(case al_truthy(WantT) of
                        true -> ((Nm =:= "t") orelse (Nm =:= "true"));
                        false -> ((Nm =:= "nil") orelse (Nm =:= "false"))
                    end) of
                        true -> true;
                        false -> xac_wne_match_bool_p(al_cdr(Ps), WantT, C2a)
                    end;
                    false -> case ((Pk =:= list) andalso
                        al_pairp(al_at(P, 1)) andalso
                        (xac_wu_sym_low(al_car(al_at(P, 1))) =:= "or")) of
                        true -> xac_wne_match_bool_p((al_cdr(al_at(P, 1)) ++ al_cdr(Ps)), WantT, C2a);
                        false -> xac_wne_match_bool_p(al_cdr(Ps), WantT, C2a)
                    end
                end
            end
    end.

%% Specialize pattern matrix `rows` on column `col` for boolean `want-t`, returning `'overflow` past `cap` rows.
% local
% -spec xac_wne_spec_bool(list(list(list())), integer(), boolean(), map(), integer(), integer(), list(list(list()))) -> any().
xac_wne_spec_bool(Rows, Col, WantT, C2a, Cap, Cnt, Acc) ->
    case (Cnt > Cap) of
        true -> overflow;
        false -> case (Rows =:= nil orelse Rows =:= []) of
            true -> lists:reverse(Acc);
            false -> Row = al_car(Rows),
            P = xac_wne_row_at(Row, Col),
            case ((not (P =:= nil orelse P =:= [])) andalso al_truthy(xac_wne_match_bool_p([P], WantT, C2a))) of
                true ->
                    xac_wne_spec_bool(
                        al_cdr(Rows),
                        Col,
                        WantT,
                        C2a,
                        Cap,
                        al_wrap((Cnt + 1)),
                        al_cons(xac_wne_splice_col(Row, Col, nil, nil), Acc)
                    );
                false -> xac_wne_spec_bool(al_cdr(Rows), Col, WantT, C2a, Cap, Cnt, Acc)
            end
        end
    end.

%% Return string element at 0-based index `idx` of `xs`, or "".
% local
% -spec xac_wne_str_at(list(string()), integer()) -> string().
xac_wne_str_at(Xs, Idx) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> "";
        false -> case (Idx =:= 0) of
            true -> al_car(Xs);
            false -> xac_wne_str_at(al_cdr(Xs), al_wrap((Idx - 1)))
        end
    end.

%% Replace column `col` in field-type list `fts` with replacement type list `rep`.
% local
% -spec xac_wne_splice_fts(list(string()), integer(), list(string()), list(string())) -> list(string()).
xac_wne_splice_fts(Fts, Col, Rep, Acc) ->
    case (Fts =:= nil orelse Fts =:= []) of
        true -> lists:reverse(Acc);
        false -> case (Col =:= 0) of
            true -> (lists:reverse(Acc) ++ (Rep ++ al_cdr(Fts)));
            false -> xac_wne_splice_fts(al_cdr(Fts), al_wrap((Col - 1)), Rep, al_cons(al_car(Fts), Acc))
        end
    end.

%% Check whether all ADT constructors `ctors` are exhausted by `rows` at column `col`, threading work `fuel`.
% local
% -spec xac_wne_ctors_exhaust_p(list(list()), list(list(list())), list(string()), integer(), map(), map(), integer(), integer()) -> {boolean(), integer()}.
xac_wne_ctors_exhaust_p(Ctors, Rows, Fts, Col, AdtM, C2a, Depth, Fuel) ->
    case (Ctors =:= nil orelse Ctors =:= []) of
        true -> al_cons(true, Fuel);
        false -> case (Fuel =< 0) of
            true -> al_cons(nil, 0);
            false -> Cd = al_car(Ctors),
            Spec = xac_wne_spec_ctor(Rows, Col, al_at(Cd, 0), al_at(Cd, 2), C2a, 256, 0, nil),
            case ((Spec =:= overflow) orelse (not (is_list(Spec) andalso Spec =/= []))) of
                true -> al_cons(nil, al_wrap((Fuel - 1)));
                false ->
                    Fts1 = xac_wne_splice_fts(Fts, Col, al_at(Cd, 3), nil),
                    R1 = xac_wne_rows_exhaust_p(Spec, Fts1, AdtM, C2a, al_wrap((Depth - 1)), al_wrap((Fuel - 1))),
                    case (not al_truthy(al_car(R1))) of
                        true -> R1;
                        false -> xac_wne_ctors_exhaust_p(al_cdr(Ctors), Rows, Fts, Col, AdtM, C2a, Depth, al_cdr(R1))
                    end
            end
        end
    end.

%% Bounded Maranget matrix exhaustiveness check over unguarded refutable field-pattern rows for one variant,
%% returning `(cons exhausted-p rem-fuel)` capped at 256 rows/step and bounded total work `fuel`.
% local
% -spec xac_wne_rows_exhaust_p(list(list(list())), list(string()), map(), map(), integer(), integer()) -> {boolean(), integer()}.
xac_wne_rows_exhaust_p(Rows, Fts, AdtM, C2a, Depth, Fuel) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> al_cons(nil, Fuel);
        false -> case al_truthy(xac_wne_any_wild_row_p(Rows, C2a)) of
            true -> al_cons(true, Fuel);
            false -> case ((Depth =< 0) orelse (Fuel =< 0)) of
                true -> al_cons(nil, 0);
                false -> Col = xac_wne_first_refut_col(Rows, C2a, -1),
                case (Col < 0) of
                    true -> al_cons(true, Fuel);
                    false ->
                        Ci = xac_wne_col_info(Rows, Col, C2a, "", nil, nil),
                        Adt = al_at(Ci, 0),
                        Hbool = al_at(Ci, 1),
                        Hoth = al_at(Ci, 2),
                        Ft = xac_wne_str_at(Fts, Col),
                        case al_truthy(Hoth) of
                            true -> al_cons(nil, al_wrap((Fuel - 1)));
                            false -> case ((not (Adt =:= "")) andalso (not al_truthy(Hbool)) andalso (Ft =:= Adt)) of
                                true -> Rec = al_map_get_or(AdtM, Adt, nil),
                                case (Rec =:= nil orelse Rec =:= []) of
                                    true -> al_cons(nil, al_wrap((Fuel - 1)));
                                    false -> xac_wne_ctors_exhaust_p(al_at(Rec, 1), Rows, Fts, Col, AdtM, C2a, Depth, al_wrap((Fuel - 1)))
                                end;
                                false -> case (al_truthy(Hbool) andalso (Adt =:= "") andalso (Ft =:= "bool")) of
                                    true -> Fts1 = xac_wne_splice_fts(Fts, Col, nil, nil),
                                    St = xac_wne_spec_bool(Rows, Col, true, C2a, 256, 0, nil),
                                    case (St =:= overflow) of
                                        true -> al_cons(nil, 0);
                                        false ->
                                            R1 = xac_wne_rows_exhaust_p(St, Fts1, AdtM, C2a, al_wrap((Depth - 1)), al_wrap((Fuel - 1))),
                                            case (not al_truthy(al_car(R1))) of
                                                true -> R1;
                                                false ->
                                                    Sf = xac_wne_spec_bool(Rows, Col, nil, C2a, 256, 0, nil),
                                                    case (Sf =:= overflow) of
                                                        true -> al_cons(nil, 0);
                                                        false -> xac_wne_rows_exhaust_p(Sf, Fts1, AdtM, C2a, al_wrap((Depth - 1)), al_cdr(R1))
                                                    end
                                            end
                                    end;
                                    false -> al_cons(nil, al_wrap((Fuel - 1)))
                                end
                            end
                        end
                end
            end
        end
    end.

%% Resolve referenced constructor keys to a single unambiguous lowercased ADT type name, or "".
% local
% -spec xac_wne_match_adt(list(string()), map(), string()) -> string().
xac_wne_match_adt(Ks, C2a, Cur) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Cur;
        false ->
            Tn = al_map_get_or(C2a, al_car(Ks), ""),
            case (Tn =:= "") of
                true -> "";
                false -> case (Cur =:= "") of
                    true -> xac_wne_match_adt(al_cdr(Ks), C2a, Tn);
                    false -> case (Cur =:= Tn) of
                        true -> xac_wne_match_adt(al_cdr(Ks), C2a, Cur);
                        false -> ""
                    end
                end
            end
    end.

%% Filter ADT constructor descriptors `ctors` keeping original names of variants not exhausted by `seen` or `rows-m`.
% local
% -spec xac_wne_missing(list(list()), map(), map(), map(), map(), list(string())) -> list(string()).
xac_wne_missing(Ctors, Seen, RowsM, AdtM, C2a, Acc) ->
    case (Ctors =:= nil orelse Ctors =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Cd = al_car(Ctors),
            Clow = al_at(Cd, 0),
            Orig = al_at(Cd, 1),
            Cov = case (not al_null(maps:get(Clow, Seen, nil))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    begin
                        Rs = al_map_get_or(RowsM, Clow, nil),
                        case (is_list(Rs) andalso Rs =/= []) of
                            true ->
                                al_car(xac_wne_rows_exhaust_p(Rs, al_at(Cd, 3), AdtM, C2a, 8, 1024));
                            false -> nil
                        end
                    end
            end,
            xac_wne_missing(
                al_cdr(Ctors),
                Seen,
                RowsM,
                AdtM,
                C2a,
                case al_truthy(Cov) of
                    true -> Acc;
                    false -> al_cons(Orig, Acc)
                end
            )
    end.

%% Push executable bodies of `(case scrut ((d1 ...) body...) ...)` onto the non-exhaustive walk stack without datum lists.
% local
% -spec xac_wne_push_case(list(list()), list(list())) -> list(list()).
xac_wne_push_case(Cls, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case ((al_at(Cl, 0) =:= list) andalso al_pairp(al_at(Cl, 1))) of
                true -> xac_wne_push_case(al_cdr(Cls), (al_cdr(al_at(Cl, 1)) ++ Stk));
                false -> xac_wne_push_case(al_cdr(Cls), Stk)
            end
    end.

%% Walk spanned AST stack checking `(match ...)` forms for non-exhaustive ADT coverage (skipping quoted/decl/case datum bodies).
% local
% -spec xac_wne_walk(list(list()), map(), map(), list(list())) -> list(list()).
xac_wne_walk(Stk, AdtM, C2a, Ws) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> lists:reverse(Ws);
        false ->
            Nd = al_car(Stk),
            Rest = al_cdr(Stk),
            K = al_at(Nd, 0),
            case (not (K =:= list)) of
                true -> xac_wne_walk(Rest, AdtM, C2a, Ws);
                false ->
                    Elems = al_at(Nd, 1),
                    H = xac_wu_head(Nd),
                    case ((H =:= "quote") orelse
                        (H =:= "quasiquote") orelse
                        (H =:= "defmacro") orelse
                        (H =:= "type") orelse
                        (H =:= "struct") orelse
                        (H =:= "defstruct") orelse
                        (H =:= "data") orelse
                        (H =:= "newtype") orelse
                        (H =:= "trait") orelse
                        (H =:= "import") orelse
                        (H =:= "export") orelse
                        (H =:= "extern-c") orelse
                        (H =:= "export-c")) of
                        true -> xac_wne_walk(Rest, AdtM, C2a, Ws);
                        false -> case ((H =:= "case") andalso al_pairp(al_cdr(Elems))) of
                            true -> xac_wne_walk(
                                al_cons(al_car(al_cdr(Elems)), xac_wne_push_case(al_cdr(al_cdr(Elems)), Rest)),
                                AdtM,
                                C2a,
                                Ws
                            );
                            false -> Ws1 = case ((H =:= "match") andalso al_pairp(al_cdr(Elems)) andalso al_pairp(al_cdr(al_cdr(Elems)))) of
                                true ->
                                    Sr = xac_wne_scan_arms(al_cdr(al_cdr(Elems)), C2a, nil, #{}, #{}, #{}),
                                    Tlow = case al_truthy(al_at(Sr, 0)) of
                                        true -> "";
                                        false -> xac_wne_match_adt(maps:keys(al_at(Sr, 1)), C2a, "")
                                    end,
                                    Rec = case (Tlow =:= "") of
                                        true -> nil;
                                        false -> al_map_get_or(AdtM, Tlow, nil)
                                    end,
                                    Miss = case (Rec =:= nil orelse Rec =:= []) of
                                        true -> nil;
                                        false -> xac_wne_missing(al_at(Rec, 1), al_at(Sr, 2), al_at(Sr, 3), AdtM, C2a, nil)
                                    end,
                                    case (is_list(Miss) andalso Miss =/= []) of
                                        true ->
                                            al_cons(al_vec([
    "non-exhaustive",
    al_at(Rec, 0),
    ("non-exhaustive match on " ++ al_at(Rec, 0) ++ ": missing " ++ string_join(Miss, ", ")),
    al_at(Nd, 2),
    al_at(Nd, 3)
]), Ws);
                                        false -> Ws
                                    end;
                                false -> Ws
                            end,
                            xac_wne_walk((Elems ++ Rest), AdtM, C2a, Ws1)
                        end
                    end
            end
    end.

%% Run `--warn=non-exhaustive` static ADT match exhaustiveness check on user source `src`.
% !caps: !try
% -spec xac_warn_analyze_non_exhaustive(string()) -> list(list()).
xac_warn_analyze_non_exhaustive(Src) ->
    Pr = al_try(fun() -> xa_std_parse_lisp(Src) end),
    case (not (al_at(Pr, 0) =:= ok)) of
        true -> nil;
        false ->
            Rtops = al_at(Pr, 1),
            Stops = xac_wu_parse_loop(Src, 0, al_len(Src), 1, 0, nil, nil),
            Verified = case ((Stops =:= nil orelse Stops =:= []) orelse (not (al_len(Stops) =:= al_len(Rtops)))) of
                true -> nil;
                false -> xac_wu_filter_parity(Stops, Rtops, nil)
            end,
            case (Verified =:= nil orelse Verified =:= []) of
                true -> nil;
                false ->
                    Adts = xac_wne_collect_adts(Verified, #{}, #{}),
                    case (al_len(al_car(Adts)) =:= 0) of
                        true -> nil;
                        false -> xac_wne_walk(Verified, al_car(Adts), al_cdr(Adts), nil)
                    end
            end
    end.

%% Check parameter list `ps` of function `fname` for untyped or explicit `any` parameters (case-insensitive).
% local
% -spec xac_wia_params(list(list()), string(), list(list())) -> list(list()).
xac_wia_params(Ps, Fname, Ws) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Ws;
        false ->
            P = al_car(Ps),
            Pk = al_at(P, 0),
            case ((Pk =:= sym) orelse (Pk =:= bsym)) of
                true -> Nm = al_at(P, 1),
                Low = string:lowercase(Nm),
                case ((Low =:= "&rest") orelse
                    (Low =:= "&optional") orelse
                    (Low =:= "&key") orelse
                    (Low =:= "&body") orelse
                    ((al_len(Nm) > 0) andalso (al_at(Nm, 0) =:= 95))) of
                    true -> xac_wia_params(al_cdr(Ps), Fname, Ws);
                    false ->
                        xac_wia_params(
                            al_cdr(Ps),
                            Fname,
                            al_cons(al_vec([
                                "implicit-any",
                                Nm,
                                ("parameter '" ++ Nm ++ "' in '" ++ Fname ++ "' has implicit any type"),
                                al_at(P, 2),
                                al_at(P, 3)
                            ]), Ws)
                        )
                end;
                false -> case ((Pk =:= list) andalso
                    al_pairp(al_at(P, 1)) andalso
                    al_pairp(al_cdr(al_at(P, 1))) andalso
                    ((al_at(al_car(al_at(P, 1)), 0) =:= sym) orelse (al_at(al_car(al_at(P, 1)), 0) =:= bsym))) of
                    true -> Nm_1 = al_at(al_car(al_at(P, 1)), 1),
                    Ty = al_nth(1, al_at(P, 1)),
                    IsAny = (xac_wu_sym_low(Ty) =:= "any"),
                    xac_wia_params(
                        al_cdr(Ps),
                        Fname,
                        case al_truthy(IsAny) of
                            true ->
                                al_cons(al_vec([
                            "implicit-any",
                            Nm_1,
                            ("parameter '" ++ Nm_1 ++ "' in '" ++ Fname ++ "' has explicit any type"),
                            al_at(Ty, 2),
                            al_at(Ty, 3)
                        ]), Ws);
                            false -> Ws
                        end
                    );
                    false -> xac_wia_params(al_cdr(Ps), Fname, Ws)
                end
            end
    end.

%% Check top-level `def`/`def-` forms (descending into `(module ...)` bodies) for implicit/explicit `any` signatures.
% local
% -spec xac_wia_walk(list(list()), list(list())) -> list(list()).
xac_wia_walk(Forms, Ws) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Ws);
        false ->
            Nd = al_car(Forms),
            H = xac_wu_head(Nd),
            case ((H =:= "module") andalso (al_at(Nd, 0) =:= list) andalso al_pairp(al_cdr(al_at(Nd, 1)))) of
                true -> xac_wia_walk((al_cdr(al_cdr(al_at(Nd, 1))) ++ al_cdr(Forms)), Ws);
                false -> case (((H =:= "def") orelse (H =:= "def-")) andalso
                    (al_at(Nd, 0) =:= list) andalso
                    al_pairp(al_cdr(al_at(Nd, 1))) andalso
                    al_pairp(al_cdr(al_cdr(al_at(Nd, 1)))) andalso
                    al_pairp(al_cdr(al_cdr(al_cdr(al_at(Nd, 1)))))) of
                    true -> Elems = al_at(Nd, 1),
                    NmNd = al_nth(1, Elems),
                    Fname = case ((al_at(NmNd, 0) =:= sym) orelse (al_at(NmNd, 0) =:= bsym)) of
                        true -> al_at(NmNd, 1);
                        false -> case ((al_at(NmNd, 0) =:= list) andalso
                            al_pairp(al_at(NmNd, 1)) andalso
                            ((al_at(al_car(al_at(NmNd, 1)), 0) =:= sym) orelse (al_at(al_car(al_at(NmNd, 1)), 0) =:= bsym))) of
                            true -> al_at(al_car(al_at(NmNd, 1)), 1);
                            false -> ""
                        end
                    end,
                    PNd = al_nth(2, Elems),
                    After = al_cdr(al_cdr(al_cdr(Elems))),
                    case ((Fname =:= "") orelse (al_at(Fname, 0) =:= 95) orelse (not (al_at(PNd, 0) =:= list))) of
                        true -> xac_wia_walk(al_cdr(Forms), Ws);
                        false ->
                            Ws1 = xac_wia_params(al_at(PNd, 1), Fname, Ws),
                            HasArrow = ((is_list(After) andalso After =/= []) andalso
                                al_pairp(al_cdr(After)) andalso
                                (xac_wu_sym_low(al_car(After)) =:= "->")),
                            RetAny = case al_truthy(HasArrow) of
                                true ->
                                    (xac_wu_sym_low(al_nth(1, After)) =:= "any");
                                false -> nil
                            end,
                            Ws2 = case (not al_truthy(HasArrow)) of
                                true -> al_cons(al_vec([
    "implicit-any",
    Fname,
    ("function '" ++ Fname ++ "' omits return type annotation (implicit any)"),
    al_at(Nd, 2),
    al_at(Nd, 3)
]), Ws1);
                                false -> case al_truthy(RetAny) of
                                    true -> al_cons(al_vec([
    "implicit-any",
    Fname,
    ("function '" ++ Fname ++ "' returns explicit any"),
    al_at(al_nth(1, After), 2),
    al_at(al_nth(1, After), 3)
]), Ws1);
                                    false -> Ws1
                                end
                            end,
                            xac_wia_walk(al_cdr(Forms), Ws2)
                    end;
                    false -> xac_wia_walk(al_cdr(Forms), Ws)
                end
            end
    end.

%% Run `--warn=implicit-any` static check on user source `src` with fail-closed `xa-std-parse-lisp` parity checking.
% !caps: !try
% -spec xac_warn_analyze_implicit_any(string()) -> list(list()).
xac_warn_analyze_implicit_any(Src) ->
    Pr = al_try(fun() -> xa_std_parse_lisp(Src) end),
    case (not (al_at(Pr, 0) =:= ok)) of
        true -> nil;
        false ->
            Rtops = al_at(Pr, 1),
            Stops = xac_wu_parse_loop(Src, 0, al_len(Src), 1, 0, nil, nil),
            Verified = case ((Stops =:= nil orelse Stops =:= []) orelse (not (al_len(Stops) =:= al_len(Rtops)))) of
                true -> nil;
                false -> xac_wu_filter_parity(Stops, Rtops, nil)
            end,
            case (Verified =:= nil orelse Verified =:= []) of
                true -> nil;
                false -> xac_wia_walk(Verified, nil)
            end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

