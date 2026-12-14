% [Alien pure view (erlang) | 84 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xaf_count_lead_spaces/3, xaf_reindent_lines/6, xaf_reindent_span/5, xaf_emit_triv/3, xaf_emit_close/3, xaf_emit_item_body/3, xaf_emit_lines_loop/4, xaf_try_emit_item_single/5, xaf_try_emit_inline_args/5, xaf_try_emit_single/4, xaf_find_last_slash/2, xaf_base_sym_name/1, xaf_emit_list_default/6, xaf_emit_node/3, xaf_emit_top_loop/3, xaf_emit_checked/4, xaf_ref_parse/1, xaf_bar_escape_atom/4, xaf_guard_lead_shebang/2, xaf_checked_out/2, xaf_ind_same_forms_p/2, xaf_indent_normalize/1, xaf_format_source/2]).

%% Scan string literal state across [i, end)
%% Tail-recursive counter for leading ASCII spaces on a line.
% local
% -spec xaf_count_lead_spaces_loop(string(), integer(), integer(), integer()) -> integer().
xaf_count_lead_spaces_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> case (al_at(S, I) =:= 32) of
            true -> xaf_count_lead_spaces_loop(S, al_wrap((I + 1)), N, al_wrap((Acc + 1)));
            false -> Acc
        end
    end.

%% Count leading ASCII space characters on a line to compute relative indentation shifts.
xaf_count_lead_spaces(S, I, N) ->
    xaf_count_lead_spaces_loop(S, I, N, 0).

%% Shift indentation of subsequent lines in a verbatim span while leaving multi-line string/|symbol| bodies
%% and blank/whitespace-only (including CRLF) lines untouched.
xaf_reindent_lines(S, I, N, Delta, Instr, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Nl = bytes_find_byte(S, I, 10),
            Lend = case (Nl < 0) of
                true -> N;
                false -> Nl
            end,
            Nxt = case (Nl < 0) of
                true -> N;
                false -> al_wrap((Nl + 1))
            end,
            Line = al_sub(S, I, Lend),
            NlS = case (Nl < 0) of
                true -> "";
                false -> "\n"
            end,
            Instr2 = xaf_scan_mode(S, I, Lend, Instr, nil),
            HwsEnd = xaf_skip_horiz_ws(S, I, Lend),
            case (al_truthy(xaf_lit_p(Instr)) orelse (HwsEnd >= Lend)) of
                true -> xaf_reindent_lines(S, Nxt, N, Delta, Instr2, al_cons((Line ++ NlS), Acc));
                false ->
                    Lsp = xaf_count_lead_spaces(S, I, Lend),
                    Nind = al_wrap((Lsp + Delta)),
                    Cind = case (Nind < 0) of
                        true -> 0;
                        false -> Nind
                    end,
                    Rest = al_sub(S, al_wrap((I + Lsp)), Lend),
                    xaf_reindent_lines(S, Nxt, N, Delta, Instr2, al_cons((xaf_spaces(Cind) ++ Rest ++ NlS), Acc))
            end
    end.

%% Emit an untouched source span verbatim, reindenting continuation lines only when its starting column changed.
xaf_reindent_span(Src, St, En, OldCol, NewCol) ->
    Raw = al_sub(Src, St, En),
    case ((OldCol =:= NewCol) orelse (not al_truthy(xaf_has_nl(Raw)))) of
        true -> Raw;
        false ->
            Nl = bytes_find_byte(Raw, 0, 10),
            First = al_sub(Raw, 0, al_wrap((Nl + 1))),
            Instr1 = xaf_scan_mode(Raw, 0, Nl, nil, nil),
            Delta = al_wrap((NewCol - OldCol)),
            (First ++ xaf_reindent_lines(Raw, al_wrap((Nl + 1)), al_len(Raw), Delta, Instr1, nil))
    end.

%% Push a non-empty fragment onto reversed output list `acc`.
% local
% -spec xaf_push(string(), xaf_strlist()) -> xaf_strlist().
xaf_push(S, Acc) ->
    case (al_len(S) > 0) of
        true -> al_cons(S, Acc);
        false -> Acc
    end.

%% True when the last non-empty fragment in `acc` ends with a live `;` line comment (O(1) leaf check).
% local
% -spec xaf_acc_ends_with_cmt_p(any()) -> boolean().
xaf_acc_ends_with_cmt_p(Acc) ->
    case (not (Acc =:= nil orelse Acc =:= [])) of
        true ->
            xaf_has_trailing_line_cmt(al_car(Acc));
        false -> nil
    end.

%% Stream leading blank lines and `;` comments aligned to `col` directly onto reversed fragment list `acc`.
% local
xaf_emit_triv_acc(Triv, Col, Acc) ->
    case (Triv =:= nil orelse Triv =:= []) of
        true -> Acc;
        false ->
            T0 = al_car(Triv),
            case (al_car(T0) =:= blank) of
                true -> xaf_emit_triv_acc(al_cdr(Triv), Col, al_cons("\n", Acc));
                false -> xaf_emit_triv_acc(al_cdr(Triv), Col, ["\n" | al_cons(al_cdr(T0), xaf_push(xaf_spaces(Col), Acc))])
            end
    end.

%% Render leading blank lines and `;` comments aligned to the target column.
xaf_emit_triv(Triv, Col, Acc) ->
    bytes_concat(lists:reverse(xaf_emit_triv_acc(Triv, Col, Acc))).

%% Close a streamed S-expression in `acc`, breaking onto a new indented line if trailing comments are present.
% local
xaf_emit_close_acc(Acc, Trail, Col) ->
    Tr = xaf_strip_blank_triv(Trail, nil),
    NeedNl = case (not (Tr =:= nil orelse Tr =:= [])) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xaf_acc_ends_with_cmt_p(Acc)
    end,
    case al_truthy(NeedNl) of
        true -> al_cons(")", xaf_push(xaf_spaces(Col), xaf_emit_triv_acc(Tr, Col, al_cons("\n", Acc))));
        false -> al_cons(")", Acc)
    end.

%% Close a formatted S-expression, breaking onto a new indented line if trailing comments are present.
xaf_emit_close(BodyS, Trail, Col) ->
    bytes_concat(lists:reverse(xaf_emit_close_acc(xaf_push(BodyS, nil), Trail, Col))).

%% Stream a CST item's node followed by any attached same-line EOL comment onto `acc`.
% local
xaf_emit_item_body_acc(Src, It, Col, Acc) ->
    Acc1 = xaf_emit_node_acc(Src, xaf_item_node(It), Col, Acc),
    Eol = xaf_item_eol(It),
    case (al_len(Eol) > 0) of
        true -> [Eol | al_cons(" ", Acc1)];
        false -> Acc1
    end.

%% Emit a CST item's node followed by any attached same-line EOL comment.
xaf_emit_item_body(Src, It, Col) ->
    bytes_concat(lists:reverse(xaf_emit_item_body_acc(Src, It, Col, nil))).

%% Stream a sequence of CST items one per line aligned to `col` onto `acc` without quadratic string copying.
% local
xaf_emit_lines_acc(Src, Items, Col, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            It = al_car(Items),
            Acc1 = xaf_push(xaf_spaces(Col), xaf_emit_triv_acc(xaf_item_triv(It), Col, Acc)),
            Acc2 = xaf_emit_item_body_acc(Src, It, Col, Acc1),
            Acc3 = case al_null(al_cdr(Items)) of
                true -> Acc2;
                false -> al_cons("\n", Acc2)
            end,
            xaf_emit_lines_acc(Src, al_cdr(Items), Col, Acc3)
    end.

%% Render a sequence of CST items one per line aligned to a common column.
xaf_emit_lines_loop(Src, Items, Col, Acc) ->
    bytes_concat(lists:reverse(xaf_emit_lines_acc(Src, Items, Col, Acc))).

%% Stream `let`/`let*` binding pairs aligned under the opening binding paren onto `acc`, keeping comments intact.
% local
xaf_emit_let_bnds_acc(Src, Bitems, Bcol, Acc, Firstp) ->
    case (Bitems =:= nil orelse Bitems =:= []) of
        true -> Acc;
        false ->
            It = al_car(Bitems),
            Tr = xaf_item_triv(It),
            Acc1 = case (al_truthy(Firstp) andalso (Tr =:= nil orelse Tr =:= [])) of
                true -> Acc;
                false ->
                    xaf_push(
                        xaf_spaces(Bcol),
                        xaf_emit_triv_acc(
                            Tr,
                            Bcol,
                            case al_truthy(Firstp) of
                                true -> al_cons("\n", Acc);
                                false -> Acc
                            end
                        )
                    )
            end,
            Acc2 = xaf_emit_item_body_acc(Src, It, Bcol, Acc1),
            Acc3 = case al_null(al_cdr(Bitems)) of
                true -> Acc2;
                false -> al_cons("\n", Acc2)
            end,
            xaf_emit_let_bnds_acc(Src, al_cdr(Bitems), Bcol, Acc3, nil)
    end.

%% Return the tighter of two column caps, where a negative cap means unbounded.
% local
% -spec xaf_min_end(integer(), integer()) -> integer().
xaf_min_end(A, B) ->
    case (A < 0) of
        true -> B;
        false -> case (B < 0) of
            true -> A;
            false -> case (A < B) of
                true -> A;
                false -> B
            end
        end
    end.

%% Return true when `end-col` fits within optional column cap `max-end` (negative means unbounded).
% local
% -spec xaf_fits_end_p(integer(), integer()) -> boolean().
xaf_fits_end_p(EndCol, MaxEnd) ->
    ((MaxEnd < 0) orelse (EndCol =< MaxEnd)).

%% Render a single CST item onto one line within `max-end`, or nil if multiline, over budget, or disallowed EOL comment.
% -spec xaf_try_emit_item_single(any(), any(), integer(), integer(), boolean()) -> any().
xaf_try_emit_item_single(Src, It, Col, MaxEnd, AllowEol) ->
    Eol = xaf_item_eol(It),
    El = al_len(Eol),
    case ((not al_truthy(AllowEol)) andalso (El > 0)) of
        true -> nil;
        false ->
            NdMax = case ((MaxEnd < 0) orelse (El =:= 0)) of
                true -> MaxEnd;
                false -> al_wrap((MaxEnd - al_wrap((El + 1))))
            end,
            S = xaf_try_emit_single(Src, xaf_item_node(It), Col, NdMax),
            case (S =:= nil orelse S =:= []) of
                true -> nil;
                false -> case (El > 0) of
                    true -> (S ++ " " ++ Eol);
                    false -> S
                end
            end
    end.

%% Render call arguments onto one line with bounded column budget `max-end`, returning nil in O(1) once exceeded.
% -spec xaf_try_emit_inline_args(any(), any(), integer(), integer(), any()) -> any().
xaf_try_emit_inline_args(Src, Items, Col, MaxEnd, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            It = al_car(Items),
            Tr = xaf_item_triv(It),
            Eol = xaf_item_eol(It),
            case ((not (Tr =:= nil orelse Tr =:= [])) orelse
                (al_len(Eol) > 0) orelse
                ((MaxEnd >= 0) andalso (Col >= MaxEnd))) of
                true -> nil;
                false ->
                    ItemMax = case (MaxEnd < 0) of
                        true -> -1;
                        false -> al_wrap((MaxEnd - 1))
                    end,
                    S = xaf_try_emit_single(Src, xaf_item_node(It), Col, ItemMax),
                    case (S =:= nil orelse S =:= []) of
                        true -> nil;
                        false ->
                            xaf_try_emit_inline_args(
                                Src,
                                al_cdr(Items),
                                ((Col + 1) + al_len(S)),
                                MaxEnd,
                                al_cons((" " ++ S), Acc)
                            )
                    end
            end
    end.

%% True when a synthetic list node's special-form layout always emits at least one newline.
% local
% -spec xaf_list_always_ml_p(any(), any()) -> boolean().
xaf_list_always_ml_p(Hn, Args) ->
    case (Hn =:= nil orelse Hn =:= []) of
        true -> nil;
        false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
            (is_list(Args) andalso Args =/= []) andalso
            al_pairp(al_cdr(Args)) andalso
            (al_at(xaf_item_node(al_car(Args)), 0) =:= list)) of
            true -> true;
            false -> case ((Hn =:= "->>") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                true -> true;
                false -> case ((Hn =:= "cond") andalso (is_list(Args) andalso Args =/= [])) of
                    true -> true;
                    false -> case ((Hn =:= "if") andalso (xaf_list_len(Args) >= 2)) of
                        true -> true;
                        false -> case (al_truthy(xaf_defun_head_p(Hn)) andalso
                            (xaf_list_len(Args) >= 3) andalso
                            (not al_truthy(xaf_item_has_cmts_p(al_car(Args)))) andalso
                            (not al_truthy(xaf_item_has_cmts_p(al_car(al_cdr(Args)))))) of
                            true -> true;
                            false -> case (((Hn =:= "mv-let") orelse (Hn =:= "bind")) andalso
                                (xaf_list_len(Args) >= 3) andalso
                                (not al_truthy(xaf_item_has_cmts_p(al_car(Args))))) of
                                true -> true;
                                false -> case ((Hn =:= "lambda") andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    (not al_truthy(xaf_item_has_cmts_p(al_car(Args))))) of
                                    true -> {values, _Lhdr, Lbody} = xaf_skip_lambda_header(al_cdr(Args)),
                                    (not (Lbody =:= nil orelse Lbody =:= []));
                                    false -> case ((is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args)) andalso
                                        ((Hn =:= "case") orelse (Hn =:= "match") orelse (Hn =:= "module")) andalso
                                        (not al_truthy(xaf_item_has_cmts_p(al_car(Args))))) of
                                        true -> true;
                                        false -> case ((is_list(Args) andalso Args =/= []) andalso
                                            al_truthy(xaf_trait_impl_head_p(Hn)) andalso
                                            (al_at(xaf_item_node(al_car(Args)), 0) =:= list)) of
                                            true -> {values, _Hdr, Members} = xaf_split_trait_impl_hdr(Hn, Args),
                                            (not (Members =:= nil orelse Members =:= []));
                                            false -> case ((is_list(Args) andalso Args =/= []) andalso
                                                ((Hn =:= "progn") orelse (Hn =:= "with-arena") orelse (Hn =:= "recv-match"))) of
                                                true -> true;
                                                false -> case al_truthy(begin
                                                    Bn = xaf_base_sym_name(Hn),
                                                    ((is_list(Args) andalso Args =/= []) andalso
                                                        (xaf_list_len(Args) >= 3) andalso
                                                        ((Bn =:= "if-let") orelse (Bn =:= "when") orelse (Bn =:= "unless") orelse (Bn =:= "when-let")))
                                                end) of
                                                    true -> true;
                                                    false -> nil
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

%% Emit a synthetic `(hd arg ...)` list onto one line within `lim`, or nil if it wraps or exceeds budget.
% local
% -spec xaf_try_emit_list_inline(any(), any(), any(), any(), integer(), integer()) -> any().
xaf_try_emit_list_inline(Src, HdNd, Args, Trail, Col, Lim) ->
    case ((Lim >= 0) andalso (al_wrap((Col + 2)) >= Lim)) of
        true -> nil;
        false ->
            HdMax = case (Lim < 0) of
                true -> -1;
                false ->
                    al_wrap((Lim - case (Args =:= nil orelse Args =:= []) of
    true -> 1;
    false -> 2
end))
            end,
            HdS = xaf_try_emit_single(Src, HdNd, al_wrap((Col + 1)), HdMax),
            case (HdS =:= nil orelse HdS =:= []) of
                true -> nil;
                false -> case (Args =:= nil orelse Args =:= []) of
                    true -> case ((not al_null(xaf_strip_blank_triv(Trail, nil))) orelse
                        al_truthy(xaf_has_trailing_line_cmt(HdS)) orelse
                        (not al_truthy(xaf_fits_end_p(((Col + 2) + al_len(HdS)), Lim)))) of
                        true -> nil;
                        false -> ("(" ++ HdS ++ ")")
                    end;
                    false -> case (not (Trail =:= nil orelse Trail =:= [])) of
                        true -> nil;
                        false -> Inl = xaf_try_emit_inline_args(
                            Src,
                            Args,
                            ((Col + 1) + al_len(HdS)),
                            case (Lim < 0) of
                                true -> -1;
                                false -> al_wrap((Lim - 1))
                            end,
                            nil
                        ),
                        case ((not (Inl =:= nil orelse Inl =:= [])) andalso
                            al_truthy(xaf_fits_end_p((((Col + 2) + al_len(HdS)) + al_len(Inl)), Lim))) of
                            true -> ("(" ++ HdS ++ Inl ++ ")");
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Emit a synthetic list CST node onto one line within `max-end`, returning nil in O(1) when multiline.
% local
% -spec xaf_try_emit_list_single(any(), any(), integer(), integer()) -> any().
xaf_try_emit_list_single(Src, Nd, Col, MaxEnd) ->
    Items = al_at(Nd, 1),
    Trail = al_at(Nd, 2),
    case (Items =:= nil orelse Items =:= []) of
        true ->
            case (al_null(xaf_strip_blank_triv(Trail, nil)) andalso
                al_truthy(xaf_fits_end_p(al_wrap((Col + 2)), MaxEnd))) of
                true -> "()";
                false -> nil
            end;
        false ->
            HdIt = al_car(Items),
            HdNd = xaf_item_node(HdIt),
            Hn = xaf_sym_low(HdNd),
            Args = al_cdr(Items),
            Tag = al_vec_get_or(Nd, 6, nil),
            case (al_truthy(xaf_item_has_cmts_p(HdIt)) orelse al_truthy(xaf_list_always_ml_p(Hn, Args))) of
                true -> nil;
                false -> case ((Hn =:= "->>") andalso (is_list(Args) andalso Args =/= [])) of
                    true -> InitIt = al_car(Args),
                    case ((not al_null(xaf_strip_blank_triv(xaf_item_triv(InitIt), nil))) orelse
                        (not al_null(xaf_strip_blank_triv(Trail, nil)))) of
                        true -> nil;
                        false ->
                            Is = xaf_try_emit_item_single(
                                Src,
                                InitIt,
                                al_wrap((Col + 5)),
                                case (MaxEnd < 0) of
                                    true -> -1;
                                    false -> al_wrap((MaxEnd - 1))
                                end,
                                nil
                            ),
                            case ((not (Is =:= nil orelse Is =:= [])) andalso
                                (not al_truthy(xaf_has_trailing_line_cmt(Is))) andalso
                                al_truthy(xaf_fits_end_p(((Col + 6) + al_len(Is)), MaxEnd))) of
                                true -> ("(->> " ++ Is ++ ")");
                                false -> nil
                            end
                    end;
                    false -> case ((Hn =:= "cond") andalso (Args =:= nil orelse Args =:= [])) of
                        true -> case (al_null(xaf_strip_blank_triv(Trail, nil)) andalso
                            al_truthy(xaf_fits_end_p(al_wrap((Col + 6)), MaxEnd))) of
                            true -> "(cond)";
                            false -> nil
                        end;
                        false -> case (((Hn =:= "progn") orelse (Hn =:= "with-arena") orelse (Hn =:= "recv-match")) andalso
                            (Args =:= nil orelse Args =:= [])) of
                            true -> xaf_try_emit_list_inline(Src, HdNd, nil, Trail, Col, MaxEnd);
                            false -> case ((is_list(Args) andalso Args =/= []) andalso
                                al_null(al_cdr(Args)) andalso
                                ((Hn =:= "case") orelse (Hn =:= "match") orelse (Hn =:= "module") orelse (Hn =:= "lambda")) andalso
                                (not al_truthy(xaf_item_has_cmts_p(al_car(Args))))) of
                                true -> case (not al_null(xaf_strip_blank_triv(Trail, nil))) of
                                    true -> nil;
                                    false ->
                                        HdS = xaf_try_emit_single(
                                            Src,
                                            HdNd,
                                            al_wrap((Col + 1)),
                                            case (MaxEnd < 0) of
                                                true -> -1;
                                                false -> al_wrap((MaxEnd - 2))
                                            end
                                        ),
                                        A0S = case (HdS =:= nil orelse HdS =:= []) of
                                            true -> nil;
                                            false ->
                                                xaf_try_emit_item_single(
                                                    Src,
                                                    al_car(Args),
                                                    ((Col + al_len(Hn)) + 2),
                                                    case (MaxEnd < 0) of
                                                        true -> -1;
                                                        false -> al_wrap((MaxEnd - 1))
                                                    end,
                                                    nil
                                                )
                                        end,
                                        case ((not (A0S =:= nil orelse A0S =:= [])) andalso
                                            (not al_truthy(xaf_has_trailing_line_cmt(A0S))) andalso
                                            al_truthy(xaf_fits_end_p((((Col + 3) + al_len(HdS)) + al_len(A0S)), MaxEnd))) of
                                            true -> ("(" ++ HdS ++ " " ++ A0S ++ ")");
                                            false -> nil
                                        end
                                end;
                                false -> case ((is_list(Args) andalso Args =/= []) andalso
                                    al_truthy(xaf_trait_impl_head_p(Hn)) andalso
                                    (al_at(xaf_item_node(al_car(Args)), 0) =:= list)) of
                                    true -> nil;
                                    false -> case (Tag =:= 'type-rec') of
                                        true -> xaf_try_emit_list_inline(Src, HdNd, Args, Trail, Col, xaf_min_end(MaxEnd, 88));
                                        false -> case (Tag =:= 't15-where-hdr') of
                                            true -> Lim = xaf_min_end(MaxEnd, 80),
                                            Flat = xaf_t18b_flat_effect_header(Src, Nd, Col),
                                            case ((not (Flat =:= nil orelse Flat =:= [])) andalso
                                                (not al_truthy(xaf_has_nl(Flat))) andalso
                                                al_truthy(xaf_fits_end_p(al_wrap((Col + al_len(Flat))), Lim))) of
                                                true -> Flat;
                                                false -> case (not (Trail =:= nil orelse Trail =:= [])) of
                                                    true -> nil;
                                                    false -> Inl = xaf_try_emit_inline_args(Src, Items, al_wrap((Col + 1)), Lim, nil),
                                                    case ((not (Inl =:= nil orelse Inl =:= [])) andalso
                                                        al_truthy(xaf_fits_end_p(((Col + 1) + al_len(Inl)), Lim))) of
                                                        true -> ("(" ++ al_sub(Inl, 1, al_len(Inl)) ++ ")");
                                                        false -> nil
                                                    end
                                                end
                                            end;
                                            false -> case (Tag =:= 't18-ty-pat') of
                                                true -> xaf_try_emit_list_inline(Src, HdNd, Args, Trail, Col, MaxEnd);
                                                false -> case (Tag =:= 't18-bind-form') of
                                                    true -> xaf_try_emit_list_inline(Src, HdNd, Args, Trail, Col, xaf_min_end(MaxEnd, 80));
                                                    false -> case (Tag =:= 't21-len') of
                                                        true -> Flat_1 = xaf_t21_flat_len_node(Src, Nd, Col),
                                                        case (not (Flat_1 =:= nil orelse Flat_1 =:= [])) of
                                                            true ->
                                                                case ((not al_truthy(xaf_has_nl(Flat_1))) andalso
                                                                    al_truthy(xaf_fits_end_p(al_wrap((Col + al_len(Flat_1))), MaxEnd))) of
                                                                    true -> Flat_1;
                                                                    false -> nil
                                                                end;
                                                            false -> xaf_try_emit_list_inline(Src, HdNd, Args, Trail, Col, xaf_min_end(MaxEnd, 80))
                                                        end;
                                                        false -> case (Tag =:= 't21a-newtype') of
                                                            true -> Lim_1 = xaf_min_end(MaxEnd, 88),
                                                            N = xaf_list_len(Args),
                                                            case ((Trail =:= nil orelse Trail =:= []) andalso ((N =:= 2) orelse (N =:= 3))) of
                                                                true -> xaf_try_emit_list_inline(Src, HdNd, Args, nil, Col, Lim_1);
                                                                false -> nil
                                                            end;
                                                            false -> Budget = case (Tag =:= 'type-or') of
                                                                true -> 88;
                                                                false -> 80
                                                            end,
                                                            xaf_try_emit_list_inline(Src, HdNd, Args, Trail, Col, xaf_min_end(MaxEnd, Budget))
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

%% Emit a synthetic dotted-pair CST node onto one line within `max-end`, or nil if multiline or over budget.
% local
% -spec xaf_try_emit_dot_single(any(), any(), integer(), integer()) -> any().
xaf_try_emit_dot_single(Src, Nd, Col, MaxEnd) ->
    Items = al_at(Nd, 1),
    TailIt = al_at(Nd, 2),
    Trail = al_at(Nd, 3),
    case ((not (Trail =:= nil orelse Trail =:= [])) orelse
        (not al_null(xaf_item_triv(TailIt))) orelse
        (al_len(xaf_item_eol(TailIt)) > 0)) of
        true -> nil;
        false ->
            DotLim = xaf_min_end(
                case (MaxEnd < 0) of
                    true -> 80;
                    false -> al_wrap((MaxEnd + 1))
                end,
                80
            ),
            InlHd = xaf_try_emit_inline_args(Src, Items, al_wrap((Col + 1)), al_wrap((DotLim - 4)), nil),
            case (InlHd =:= nil orelse InlHd =:= []) of
                true -> nil;
                false ->
                    TCol = ((Col + 4) + al_len(InlHd)),
                    TS = xaf_try_emit_single(Src, xaf_item_node(TailIt), TCol, al_wrap((DotLim - 1))),
                    case ((not (TS =:= nil orelse TS =:= [])) andalso
                        ((((Col + 5) + al_len(InlHd)) + al_len(TS)) =< 80) andalso
                        al_truthy(xaf_fits_end_p((((Col + 4) + al_len(InlHd)) + al_len(TS)), MaxEnd))) of
                        true -> ("(" ++ al_sub(InlHd, 1, al_len(InlHd)) ++ " . " ++ TS ++ ")");
                        false -> nil
                    end
            end
    end.

%% Emit a CST node onto a single line within optional column cap `max-end`, or return nil in O(<=88) steps.
% -spec xaf_try_emit_single(any(), any(), integer(), integer()) -> any().
xaf_try_emit_single(Src, Nd, Col, MaxEnd) ->
    St = xaf_node_start(Nd),
    case (St >= 0) of
        true ->
            En = xaf_node_end(Nd),
            N = al_wrap((En - St)),
            case ((not al_truthy(xaf_fits_end_p(al_wrap((Col + N)), MaxEnd))) orelse
                (bytes_find_byte_in(Src, St, En, 10) >= 0)) of
                true -> nil;
                false -> al_sub(Src, St, En)
            end;
        false ->
            K = al_at(Nd, 0),
            case (K =:= atom) of
                true -> Raw = al_at(Nd, 1),
                case ((not al_truthy(xaf_fits_end_p(al_wrap((Col + al_len(Raw))), MaxEnd))) orelse
                    al_truthy(xaf_has_nl(Raw))) of
                    true -> nil;
                    false -> Raw
                end;
                false -> case (K =:= quote) of
                    true -> Qi = al_at(Nd, 2),
                    Qstr = al_at(Nd, 1),
                    Qtr = xaf_strip_blank_triv(xaf_item_triv(Qi), nil),
                    case (not (Qtr =:= nil orelse Qtr =:= [])) of
                        true -> nil;
                        false ->
                            S = xaf_try_emit_item_single(Src, Qi, al_wrap((Col + al_len(Qstr))), MaxEnd, true),
                            case (S =:= nil orelse S =:= []) of
                                true -> nil;
                                false -> (Qstr ++ S)
                            end
                    end;
                    false -> case (K =:= dot) of
                        true -> xaf_try_emit_dot_single(Src, Nd, Col, MaxEnd);
                        false -> case (K =:= vec) of
                            true -> Items = al_at(Nd, 1),
                            Trail = al_at(Nd, 2),
                            case (Items =:= nil orelse Items =:= []) of
                                true -> case (al_null(xaf_strip_blank_triv(Trail, nil)) andalso
                                    al_truthy(xaf_fits_end_p(al_wrap((Col + 3)), MaxEnd))) of
                                    true -> "#()";
                                    false -> nil
                                end;
                                false -> case (not (Trail =:= nil orelse Trail =:= [])) of
                                    true -> nil;
                                    false -> Lim = xaf_min_end(MaxEnd, 78),
                                    Inl = xaf_try_emit_inline_args(Src, Items, al_wrap((Col + 2)), Lim, nil),
                                    case ((not (Inl =:= nil orelse Inl =:= [])) andalso
                                        al_truthy(xaf_fits_end_p(((Col + 2) + al_len(Inl)), Lim))) of
                                        true -> ("#(" ++ al_sub(Inl, 1, al_len(Inl)) ++ ")");
                                        false -> nil
                                    end
                                end
                            end;
                            false -> case (K =:= list) of
                                true -> xaf_try_emit_list_single(Src, Nd, Col, MaxEnd);
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Stream one `cond` clause inline if short and comment-free, otherwise as a multi-line indented block onto `acc`.
% local
xaf_emit_cond_clause_acc(Src, Ci, Col, Acc) ->
    Cnd = xaf_item_node(Ci),
    Acc0 = xaf_push(xaf_spaces(Col), xaf_emit_triv_acc(xaf_item_triv(Ci), Col, Acc)),
    Eol = xaf_item_eol(Ci),
    AddEol = fun(A) -> case (al_len(Eol) > 0) of
            true -> [Eol | al_cons(" ", A)];
            false -> A
        end end,
    case (not (al_at(Cnd, 0) =:= list)) of
        true -> AddEol(xaf_emit_node_acc(Src, Cnd, Col, Acc0));
        false ->
            Citems = al_at(Cnd, 1),
            case ((Citems =:= nil orelse Citems =:= []) orelse (xaf_node_start(Cnd) >= 0)) of
                true -> AddEol(xaf_emit_node_acc(Src, Cnd, Col, Acc0));
                false -> case (xaf_list_len(Citems) =:= 2) of
                    true -> TIt = al_car(Citems),
                    BIt = al_car(al_cdr(Citems)),
                    TTr = xaf_strip_blank_triv(xaf_item_triv(TIt), nil),
                    BTr = xaf_item_triv(BIt),
                    TsInl = case ((TTr =:= nil orelse TTr =:= []) andalso
                        (BTr =:= nil orelse BTr =:= []) andalso
                        al_null(al_at(Cnd, 2))) of
                        true -> xaf_try_emit_item_single(Src, TIt, al_wrap((Col + 1)), 77, nil);
                        false -> nil
                    end,
                    BsInline = case ((not (TsInl =:= nil orelse TsInl =:= [])) andalso
                        (not al_truthy(xaf_has_trailing_line_cmt(TsInl)))) of
                        true -> xaf_try_emit_item_single(Src, BIt, ((Col + 2) + al_len(TsInl)), 77, nil);
                        false -> nil
                    end,
                    case ((not (BsInline =:= nil orelse BsInline =:= [])) andalso
                        (not al_truthy(xaf_has_trailing_line_cmt(BsInline))) andalso
                        ((((Col + 3) + al_len(TsInl)) + al_len(BsInline)) =< 78)) of
                        true -> AddEol([")" | [BsInline | [" " | [TsInl | al_cons("(", Acc0)]]]]);
                        false ->
                            Bcol = al_wrap((Col + 1)),
                            Acc1 = case (TTr =:= nil orelse TTr =:= []) of
                                true -> xaf_emit_item_body_acc(Src, TIt, Bcol, al_cons("(", Acc0));
                                false ->
                                    xaf_emit_item_body_acc(
                                        Src,
                                        TIt,
                                        Bcol,
                                        xaf_push(xaf_spaces(Bcol), xaf_emit_triv_acc(TTr, Bcol, al_cons("(\n", Acc0)))
                                    )
                            end,
                            Acc2 = xaf_push(xaf_spaces(Bcol), xaf_emit_triv_acc(BTr, Bcol, al_cons("\n", Acc1))),
                            Acc3 = xaf_emit_item_body_acc(Src, BIt, Bcol, Acc2),
                            AddEol(xaf_emit_close_acc(Acc3, al_at(Cnd, 2), Bcol))
                    end;
                    false -> TIt_1 = al_car(Citems),
                    TTr_1 = xaf_strip_blank_triv(xaf_item_triv(TIt_1), nil),
                    Bcol_1 = al_wrap((Col + 1)),
                    Acc1_1 = case (TTr_1 =:= nil orelse TTr_1 =:= []) of
                        true -> xaf_emit_item_body_acc(Src, TIt_1, Bcol_1, al_cons("(", Acc0));
                        false ->
                            xaf_emit_item_body_acc(
                                Src,
                                TIt_1,
                                Bcol_1,
                                xaf_push(xaf_spaces(Bcol_1), xaf_emit_triv_acc(TTr_1, Bcol_1, al_cons("(\n", Acc0)))
                            )
                    end,
                    Acc2_1 = xaf_emit_lines_acc(Src, al_cdr(Citems), Bcol_1, al_cons("\n", Acc1_1)),
                    AddEol(xaf_emit_close_acc(Acc2_1, al_at(Cnd, 2), Bcol_1))
                end
            end
    end.

%% Stream all clauses of a `cond` form separated by newlines onto `acc`.
% local
xaf_emit_cond_clauses_acc(Src, Cls, Col, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false ->
            Acc1 = xaf_emit_cond_clause_acc(Src, al_car(Cls), Col, Acc),
            Acc2 = case al_null(al_cdr(Cls)) of
                true -> Acc1;
                false -> al_cons("\n", Acc1)
            end,
            xaf_emit_cond_clauses_acc(Src, al_cdr(Cls), Col, Acc2)
    end.

%% Scan backward for `/` to separate module prefixes from base symbol names.
xaf_find_last_slash(S, I) ->
    case (I < 0) of
        true -> -1;
        false -> case (al_at(S, I) =:= 47) of
            true -> I;
            false -> xaf_find_last_slash(S, al_wrap((I - 1)))
        end
    end.

%% Strip any `mod/` qualifier from a symbol to recognize aliased Tier 1 layout forms.
xaf_base_sym_name(Hn) ->
    case (Hn =:= nil orelse Hn =:= []) of
        true -> nil;
        false ->
            Sl = xaf_find_last_slash(Hn, al_wrap((al_len(Hn) - 1))),
            case (Sl < 0) of
                true -> Hn;
                false -> al_sub(Hn, al_wrap((Sl + 1)), al_len(Hn))
            end
    end.

%% Compute the ending column of the final line of a rendered string that starts at `start-col`.
% local
% -spec xaf_last_line_col(string(), integer()) -> integer().
xaf_last_line_col(S, StartCol) ->
    Nl = xaf_find_last_nl(S, al_wrap((al_len(S) - 1))),
    case (Nl < 0) of
        true -> al_wrap((StartCol + al_len(S)));
        false -> al_wrap((al_wrap((al_len(S) - Nl)) - 1))
    end.

%% Stream a function definition's optional `-> RetType` and `!cap` annotations onto `acc`.
% local
xaf_emit_defun_hdr_acc(Src, Hdr, Col, HdrCol, Acc) ->
    case (Hdr =:= nil orelse Hdr =:= []) of
        true -> Acc;
        false ->
            Lim = case (al_vec_get_or(xaf_item_node(al_car(Hdr)), 7, nil) =:= 't12-ret') of
                true -> 88;
                false -> -1
            end,
            Hs = xaf_try_emit_inline_args(Src, Hdr, HdrCol, Lim, nil),
            case ((not (Hs =:= nil orelse Hs =:= [])) andalso
                ((Lim < 0) orelse (al_wrap((HdrCol + al_len(Hs))) =< 88))) of
                true -> xaf_push(Hs, Acc);
                false ->
                    Hcol = al_wrap((Col + 2)),
                    AIt = al_car(Hdr),
                    case (al_pairp(al_cdr(Hdr)) andalso
                        (xaf_sym_low(xaf_item_node(AIt)) =:= "->") andalso
                        (al_len(xaf_item_eol(AIt)) =:= 0) andalso
                        al_null(xaf_item_triv(al_car(al_cdr(Hdr))))) of
                        true ->
                            Acc1 = al_cons("-> ", xaf_push(xaf_spaces(Hcol), xaf_emit_triv_acc(xaf_item_triv(AIt), Hcol, al_cons("\n", Acc)))),
                            Acc2 = xaf_emit_item_body_acc(Src, al_car(al_cdr(Hdr)), al_wrap((Hcol + 3)), Acc1),
                            Rest = al_cdr(al_cdr(Hdr)),
                            case (Rest =:= nil orelse Rest =:= []) of
                                true -> Acc2;
                                false -> xaf_emit_lines_acc(Src, Rest, Hcol, al_cons("\n", Acc2))
                            end;
                        false -> xaf_emit_lines_acc(Src, Hdr, Hcol, al_cons("\n", Acc))
                    end
            end
    end.

%% Render additional `trait` (`:super <arg>`) or parameterized `impl` (`<trait-app>`) header items
%% on the opening line when comment-free, breaking to `col + 2` only for leading trivia or prior EOL comments.
% local
% -spec xaf_emit_trait_hdr_rest(string(), list(list()), integer(), integer(), xaf_strlist()) -> string().
xaf_emit_trait_hdr_rest(Src, Items, Col, CurCol, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            It = al_car(Items),
            Tr = xaf_item_triv(It),
            Eol = xaf_item_eol(It),
            NeedNl = ((CurCol < 0) orelse (not (Tr =:= nil orelse Tr =:= []))),
            Icol = case al_truthy(NeedNl) of
                true -> al_wrap((Col + 2));
                false -> al_wrap((CurCol + 1))
            end,
            Pfx = case al_truthy(NeedNl) of
                true -> ("\n" ++ xaf_emit_triv(Tr, Icol, nil) ++ xaf_spaces(Icol));
                false -> " "
            end,
            Bs = xaf_t18b_emit_trait_hdr_item(Src, It, Icol),
            NextCol = case ((al_len(Eol) > 0) orelse al_truthy(xaf_has_nl(Bs))) of
                true -> -1;
                false -> al_wrap((Icol + al_len(Bs)))
            end,
            xaf_emit_trait_hdr_rest(Src, al_cdr(Items), Col, NextCol, al_cons((Pfx ++ Bs), Acc))
    end.

%% Wave-T11 trait and impl arm of `xaf-emit-node-acc`: streams a `trait`/`impl` form's header and members onto `acc`.
% local
xaf_emit_trait_impl_acc(Src, Hn, Args, HdS, Trail, Col, Acc) ->
    {values, Hdr, Members} = xaf_split_trait_impl_hdr(Hn, Args),
    A0 = al_car(Hdr),
    HdrS = case al_null(xaf_item_triv(A0)) of
        true ->
            A0Col = ((Col + al_len(Hn)) + 2),
            A0S = xaf_t18b_emit_trait_hdr_item(Src, A0, A0Col),
            EndCol = case ((al_len(xaf_item_eol(A0)) > 0) orelse al_truthy(xaf_has_nl(A0S))) of
                true -> -1;
                false -> al_wrap((A0Col + al_len(A0S)))
            end,
            (" " ++ A0S ++ xaf_emit_trait_hdr_rest(Src, al_cdr(Hdr), Col, EndCol, nil));
        false -> xaf_emit_trait_hdr_rest(Src, Hdr, Col, -1, nil)
    end,
    Acc1 = xaf_push(HdrS, xaf_push(HdS, al_cons("(", Acc))),
    Acc2 = case (Members =:= nil orelse Members =:= []) of
        true -> Acc1;
        false -> xaf_emit_lines_acc(Src, Members, al_wrap((Col + 2)), al_cons("\n", Acc1))
    end,
    xaf_emit_close_acc(Acc2, Trail, al_wrap((Col + 2))).

%% Stream a dotted-pair CST node inline when short and comment-free, else multi-line onto `acc`.
% local
xaf_emit_dot_node_acc(Src, Nd, Col, Acc) ->
    Inl = xaf_try_emit_dot_single(Src, Nd, Col, 80),
    case (not (Inl =:= nil orelse Inl =:= [])) of
        true -> al_cons(Inl, Acc);
        false ->
            Items = al_at(Nd, 1),
            TailIt = al_at(Nd, 2),
            Trail = al_at(Nd, 3),
            Bcol = al_wrap((Col + 2)),
            Acc1 = xaf_emit_lines_acc(Src, Items, Bcol, al_cons("(\n", Acc)),
            Acc2 = al_cons(". ", xaf_push(xaf_spaces(Bcol), xaf_emit_triv_acc(xaf_item_triv(TailIt), Bcol, al_cons("\n", Acc1)))),
            Acc3 = xaf_emit_item_body_acc(Src, TailIt, al_wrap((Bcol + 2)), Acc2),
            xaf_emit_close_acc(Acc3, Trail, Bcol)
    end.

%% Stream a `let`/`let*`/`par-let` list node with aligned bindings and body lines onto `acc`.
% local
xaf_emit_list_let_acc(Src, HdS, Hn, Args, Trail, Col, Acc) ->
    BndsIt = al_car(Args),
    BndsNd = xaf_item_node(BndsIt),
    Bitems = al_at(BndsNd, 1),
    BndsTr = xaf_strip_blank_triv(xaf_item_triv(BndsIt), nil),
    BndsEol = xaf_item_eol(BndsIt),
    Bcol = case (BndsTr =:= nil orelse BndsTr =:= []) of
        true -> ((Col + al_len(Hn)) + 3);
        false -> al_wrap((Col + 3))
    end,
    Acc1 = case (BndsTr =:= nil orelse BndsTr =:= []) of
        true -> al_cons(" ", xaf_push(HdS, al_cons("(", Acc)));
        false ->
            xaf_push(
                xaf_spaces(al_wrap((Col + 2))),
                xaf_emit_triv_acc(BndsTr, al_wrap((Col + 2)), al_cons("\n", xaf_push(HdS, al_cons("(", Acc))))
            )
    end,
    Acc2 = case (Bitems =:= nil orelse Bitems =:= []) of
        true -> xaf_emit_close_acc(al_cons("(", Acc1), al_at(BndsNd, 2), Bcol);
        false ->
            xaf_emit_close_acc(
                xaf_emit_let_bnds_acc(Src, Bitems, Bcol, al_cons("(", Acc1), true),
                al_at(BndsNd, 2),
                Bcol
            )
    end,
    Acc3 = case (al_len(BndsEol) > 0) of
        true -> ["\n" | [BndsEol | al_cons(" ", Acc2)]];
        false -> al_cons("\n", Acc2)
    end,
    Acc4 = xaf_emit_lines_acc(Src, al_cdr(Args), al_wrap((Col + 2)), Acc3),
    xaf_emit_close_acc(Acc4, Trail, al_wrap((Col + 2))).

%% Stream a `(->> init step ...)` thread form with one step per indented line onto `acc`.
% local
xaf_emit_list_thread_acc(Src, Args, Trail, Col, Acc) ->
    InitIt = al_car(Args),
    Steps = al_cdr(Args),
    InitTr = xaf_strip_blank_triv(xaf_item_triv(InitIt), nil),
    case (Steps =:= nil orelse Steps =:= []) of
        true ->
            Acc1 = case (InitTr =:= nil orelse InitTr =:= []) of
                true -> xaf_emit_item_body_acc(Src, InitIt, al_wrap((Col + 5)), al_cons("(->> ", Acc));
                false ->
                    xaf_emit_item_body_acc(
                        Src,
                        InitIt,
                        al_wrap((Col + 2)),
                        xaf_push(
                            xaf_spaces(al_wrap((Col + 2))),
                            xaf_emit_triv_acc(InitTr, al_wrap((Col + 2)), al_cons("(->>\n", Acc))
                        )
                    )
            end,
            xaf_emit_close_acc(Acc1, Trail, al_wrap((Col + 2)));
        false ->
            InitInl = case (InitTr =:= nil orelse InitTr =:= []) of
                true -> xaf_try_emit_item_single(Src, InitIt, al_wrap((Col + 5)), -1, true);
                false -> nil
            end,
            Acc1_1 = case (not (InitInl =:= nil orelse InitInl =:= [])) of
                true -> ["\n" | [InitInl | al_cons("(->> ", Acc)]];
                false ->
                    al_cons("\n", xaf_emit_item_body_acc(
    Src,
    InitIt,
    al_wrap((Col + 2)),
    xaf_push(
        xaf_spaces(al_wrap((Col + 2))),
        xaf_emit_triv_acc(InitTr, al_wrap((Col + 2)), al_cons("(->>\n", Acc))
    )
))
            end,
            Acc2 = xaf_emit_lines_acc(Src, Steps, al_wrap((Col + 2)), Acc1_1),
            xaf_emit_close_acc(Acc2, Trail, al_wrap((Col + 2)))
    end.

%% Stream a `def`/`def-`/`defun`/`defun-local` form with its header, return type, and body onto `acc`.
% local
xaf_emit_list_defun_acc(Src, HdS, Hn, Args, Trail, Col, Acc) ->
    {values, Hdr, Body} = xaf_skip_defun_header(al_cdr(al_cdr(Args))),
    NmCol = ((Col + al_len(Hn)) + 2),
    NmS = xaf_emit_item_body(Src, al_car(Args), NmCol),
    NmMl = xaf_has_nl(NmS),
    PsCol = case al_truthy(NmMl) of
        true -> al_wrap((Col + 2));
        false -> al_wrap((al_wrap((NmCol + al_len(NmS))) + 1))
    end,
    PsSep = case al_truthy(NmMl) of
        true -> ("\n" ++ xaf_spaces(PsCol));
        false -> " "
    end,
    PsS = xaf_emit_item_body(Src, al_car(al_cdr(Args)), PsCol),
    HdrCol = al_wrap((xaf_last_line_col(PsS, PsCol) + 1)),
    Acc1 = xaf_push(PsS, xaf_push(PsSep, xaf_push(NmS, al_cons(" ", xaf_push(HdS, al_cons("(", Acc)))))),
    Acc2 = xaf_emit_defun_hdr_acc(Src, Hdr, Col, HdrCol, Acc1),
    Acc3 = xaf_emit_lines_acc(Src, Body, al_wrap((Col + 2)), al_cons("\n", Acc2)),
    xaf_emit_close_acc(Acc3, Trail, al_wrap((Col + 2))).

%% Stream a `mv-let` or `bind` form onto `acc`, breaking the producer onto its own line when wide.
% local
xaf_emit_list_mvlet_acc(Src, HdS, Hn, Args, Trail, Col, Acc) ->
    VsS = xaf_emit_item_body(Src, al_car(Args), ((Col + al_len(Hn)) + 2)),
    PrIt = al_car(al_cdr(Args)),
    PrCol = (((Col + al_len(Hn)) + 3) + al_len(VsS)),
    PrInl = case al_null(xaf_item_triv(PrIt)) of
        true -> xaf_try_emit_item_single(Src, PrIt, PrCol, 83, true);
        false -> nil
    end,
    Acc0 = xaf_push(VsS, al_cons(" ", xaf_push(HdS, al_cons("(", Acc)))),
    Acc1 = case ((not (PrInl =:= nil orelse PrInl =:= [])) andalso (((PrCol + 1) + al_len(PrInl)) =< 84)) of
        true -> ["\n" | [PrInl | al_cons(" ", Acc0)]];
        false ->
            al_cons("\n", xaf_emit_item_body_acc(
    Src,
    PrIt,
    al_wrap((Col + 2)),
    xaf_push(
        xaf_spaces(al_wrap((Col + 2))),
        xaf_emit_triv_acc(xaf_item_triv(PrIt), al_wrap((Col + 2)), al_cons("\n", Acc0))
    )
))
    end,
    Acc2 = xaf_emit_lines_acc(Src, al_cdr(al_cdr(Args)), al_wrap((Col + 2)), Acc1),
    xaf_emit_close_acc(Acc2, Trail, al_wrap((Col + 2))).

%% Stream a general call list inline when within budget (88 cols for tagged type-position singleton unions, 80 otherwise),
%% else one arg per line onto `acc`, streaming deep non-atom heads directly without materializing quadratic copies.
% local
xaf_emit_list_default_acc(Src, Nd, HdNd, Args, Trail, Col, Acc) ->
    Budget = case (al_vec_get_or(Nd, 6, nil) =:= 'type-or') of
        true -> 88;
        false -> 80
    end,
    HdInl = xaf_try_emit_single(Src, HdNd, al_wrap((Col + 1)), al_wrap((Budget - 1))),
    HdS = case (not (HdInl =:= nil orelse HdInl =:= [])) of
        true -> HdInl;
        false -> case ((Args =:= nil orelse Args =:= []) orelse (Col >= 73)) of
            true -> nil;
            false -> xaf_emit_node(Src, HdNd, al_wrap((Col + 1)))
        end
    end,
    case (HdS =:= nil orelse HdS =:= []) of
        true ->
            Acc1 = xaf_emit_node_acc(Src, HdNd, al_wrap((Col + 1)), al_cons("(", Acc)),
            Acc2 = case (Args =:= nil orelse Args =:= []) of
                true -> Acc1;
                false -> xaf_emit_lines_acc(Src, Args, al_wrap((Col + 2)), al_cons("\n", Acc1))
            end,
            xaf_emit_close_acc(Acc2, Trail, al_wrap((Col + 2)));
        false ->
            Inl = case ((Trail =:= nil orelse Trail =:= []) andalso (not al_truthy(xaf_has_nl(HdS)))) of
                true -> xaf_try_emit_inline_args(Src, Args, ((Col + 1) + al_len(HdS)), al_wrap((Budget - 1)), nil);
                false -> nil
            end,
            case ((not (Inl =:= nil orelse Inl =:= [])) andalso
                ((((Col + 2) + al_len(HdS)) + al_len(Inl)) =< Budget)) of
                true -> al_cons(")", xaf_push(Inl, xaf_push(HdS, al_cons("(", Acc))));
                false -> case (Args =:= nil orelse Args =:= []) of
                    true -> xaf_emit_close_acc(xaf_push(HdS, al_cons("(", Acc)), Trail, al_wrap((Col + 2)));
                    false -> A0It = al_car(Args),
                    A0Col = ((Col + 2) + al_len(HdS)),
                    A0S = case al_null(xaf_item_triv(A0It)) of
                        true -> xaf_try_emit_item_single(Src, A0It, A0Col, 75, true);
                        false -> nil
                    end,
                    case ((not (A0S =:= nil orelse A0S =:= [])) andalso
                        ((((Col + 3) + al_len(HdS)) + al_len(A0S)) =< 76)) of
                        true ->
                            Acc1_1 = [A0S | al_cons(" ", xaf_push(HdS, al_cons("(", Acc)))],
                            Acc2_1 = case al_null(al_cdr(Args)) of
                                true -> Acc1_1;
                                false -> xaf_emit_lines_acc(Src, al_cdr(Args), al_wrap((Col + 2)), al_cons("\n", Acc1_1))
                            end,
                            xaf_emit_close_acc(Acc2_1, Trail, al_wrap((Col + 2)));
                        false ->
                            xaf_emit_close_acc(
                                xaf_emit_lines_acc(Src, Args, al_wrap((Col + 2)), al_cons("\n", xaf_push(HdS, al_cons("(", Acc)))),
                                Trail,
                                al_wrap((Col + 2))
                            )
                    end
                end
            end
    end.

%% Render a general call list using the streaming accumulator emitter (compatibility wrapper for shard callers).
xaf_emit_list_default(Src, Nd, HdS, Args, Trail, Col) ->
    HdNd = al_vec([atom, HdS, string:lowercase(HdS), -1, -1, -1, nil]),
    bytes_concat(lists:reverse(xaf_emit_list_default_acc(Src, Nd, HdNd, Args, Trail, Col, nil))).

%% Stream a tagged special-layout list node (`type-rec`, `t15-where-hdr`, `t18-*`, `t21*`) onto `acc`.
% local
xaf_emit_list_tagged_acc(Src, Nd, HdNd, Hn, Args, Trail, Col, Acc) ->
    Tag = al_vec_get_or(Nd, 6, nil),
    case (Tag =:= 't15-where-hdr') of
        true -> xaf_push(xaf_t15_emit_where_hdr(Src, Nd, Col), Acc);
        false -> case (Tag =:= 't21-len') of
            true -> Flat = xaf_t21_flat_len_node(Src, Nd, Col),
            case (not (Flat =:= nil orelse Flat =:= [])) of
                true -> xaf_push(Flat, Acc);
                false -> xaf_emit_list_default_acc(Src, Nd, HdNd, Args, Trail, Col, Acc)
            end;
            false -> case ((Tag =:= 'type-rec') orelse
                (Tag =:= 't18-ty-pat') orelse
                (Tag =:= 't18-bind-form') orelse
                (Tag =:= 't21a-newtype')) of
                true -> HdS = xaf_emit_node(Src, HdNd, al_wrap((Col + 1))),
                xaf_push(
                    case (Tag =:= 'type-rec') of
                        true -> xaf_t15_emit_record(Src, Nd, HdS, Args, Trail, Col);
                        false -> case (Tag =:= 't18-ty-pat') of
                            true -> xaf_t18_emit_ty_pat(Src, Nd, HdS, Args, Trail, Col);
                            false -> case (Tag =:= 't18-bind-form') of
                                true -> xaf_t18_emit_bind_form(Src, Nd, HdS, Hn, Args, Trail, Col);
                                false -> xaf_t21a_emit_newtype(Src, Nd, HdS, Args, Trail, Col)
                            end
                        end
                    end,
                    Acc
                );
                false -> xaf_emit_list_default_acc(Src, Nd, HdNd, Args, Trail, Col, Acc)
            end
        end
    end.

%% Stream a list CST node onto `acc` by dispatching special forms and macro layouts to focused streaming emitters.
% local
xaf_emit_list_node_acc(Src, Nd, Col, Acc) ->
    Items = al_at(Nd, 1),
    Trail = al_at(Nd, 2),
    case (Items =:= nil orelse Items =:= []) of
        true -> xaf_emit_close_acc(al_cons("(", Acc), Trail, al_wrap((Col + 2)));
        false ->
            HdIt = al_car(Items),
            HdNd = xaf_item_node(HdIt),
            Hn = xaf_sym_low(HdNd),
            Args = al_cdr(Items),
            case al_truthy(xaf_item_has_cmts_p(HdIt)) of
                true -> HdTr = xaf_strip_blank_triv(xaf_item_triv(HdIt), nil),
                Acc1 = case (HdTr =:= nil orelse HdTr =:= []) of
                    true -> xaf_emit_item_body_acc(Src, HdIt, al_wrap((Col + 1)), al_cons("(", Acc));
                    false ->
                        xaf_emit_item_body_acc(
                            Src,
                            HdIt,
                            al_wrap((Col + 2)),
                            xaf_push(
                                xaf_spaces(al_wrap((Col + 2))),
                                xaf_emit_triv_acc(HdTr, al_wrap((Col + 2)), al_cons("(\n", Acc))
                            )
                        )
                end,
                Acc2 = case (Args =:= nil orelse Args =:= []) of
                    true -> Acc1;
                    false -> xaf_emit_lines_acc(Src, Args, al_wrap((Col + 2)), al_cons("\n", Acc1))
                end,
                xaf_emit_close_acc(Acc2, Trail, al_wrap((Col + 2)));
                false -> case (Hn =:= nil orelse Hn =:= []) of
                    true -> xaf_emit_list_tagged_acc(Src, Nd, HdNd, Hn, Args, Trail, Col, Acc);
                    false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args)) andalso
                        (al_at(xaf_item_node(al_car(Args)), 0) =:= list)) of
                        true -> xaf_emit_list_let_acc(Src, al_at(HdNd, 1), Hn, Args, Trail, Col, Acc);
                        false -> case ((Hn =:= "->>") andalso (is_list(Args) andalso Args =/= [])) of
                            true -> xaf_emit_list_thread_acc(Src, Args, Trail, Col, Acc);
                            false -> case (Hn =:= "cond") of
                                true -> case (Args =:= nil orelse Args =:= []) of
                                    true -> xaf_emit_close_acc(al_cons("(cond", Acc), Trail, al_wrap((Col + 2)));
                                    false ->
                                        xaf_emit_close_acc(
                                            xaf_emit_cond_clauses_acc(Src, Args, al_wrap((Col + 2)), al_cons("(cond\n", Acc)),
                                            Trail,
                                            al_wrap((Col + 2))
                                        )
                                end;
                                false -> case ((Hn =:= "if") andalso (xaf_list_len(Args) >= 2)) of
                                    true -> TIt = al_car(Args),
                                    TTr = xaf_strip_blank_triv(xaf_item_triv(TIt), nil),
                                    Acc1_1 = case (TTr =:= nil orelse TTr =:= []) of
                                        true -> al_cons("\n", xaf_emit_item_body_acc(Src, TIt, al_wrap((Col + 4)), al_cons("(if ", Acc)));
                                        false ->
                                            al_cons("\n", xaf_emit_item_body_acc(
    Src,
    TIt,
    al_wrap((Col + 2)),
    xaf_push(
        xaf_spaces(al_wrap((Col + 2))),
        xaf_emit_triv_acc(TTr, al_wrap((Col + 2)), al_cons("(if\n", Acc))
    )
))
                                    end,
                                    Acc2_1 = xaf_emit_lines_acc(Src, al_cdr(Args), al_wrap((Col + 2)), Acc1_1),
                                    xaf_emit_close_acc(Acc2_1, Trail, al_wrap((Col + 2)));
                                    false -> case (al_truthy(xaf_defun_head_p(Hn)) andalso
                                        (xaf_list_len(Args) >= 3) andalso
                                        (not al_truthy(xaf_item_has_cmts_p(al_car(Args)))) andalso
                                        (not al_truthy(xaf_item_has_cmts_p(al_car(al_cdr(Args)))))) of
                                        true -> xaf_emit_list_defun_acc(Src, al_at(HdNd, 1), Hn, Args, Trail, Col, Acc);
                                        false -> case (((Hn =:= "mv-let") orelse (Hn =:= "bind")) andalso
                                            (xaf_list_len(Args) >= 3) andalso
                                            (not al_truthy(xaf_item_has_cmts_p(al_car(Args))))) of
                                            true -> xaf_emit_list_mvlet_acc(Src, al_at(HdNd, 1), Hn, Args, Trail, Col, Acc);
                                            false -> case ((Hn =:= "lambda") andalso
                                                (is_list(Args) andalso Args =/= []) andalso
                                                (not al_truthy(xaf_item_has_cmts_p(al_car(Args))))) of
                                                true -> {values, Lhdr, Lbody} = xaf_skip_lambda_header(al_cdr(Args)),
                                                PsCol = ((Col + al_len(Hn)) + 2),
                                                PsS = xaf_emit_item_body(Src, al_car(Args), PsCol),
                                                HdrCol = al_wrap((xaf_last_line_col(PsS, PsCol) + 1)),
                                                Acc1_2 = xaf_push(PsS, al_cons(" ", xaf_push(al_at(HdNd, 1), al_cons("(", Acc)))),
                                                Acc2_2 = xaf_emit_defun_hdr_acc(Src, Lhdr, Col, HdrCol, Acc1_2),
                                                Acc3 = case (Lbody =:= nil orelse Lbody =:= []) of
                                                    true -> Acc2_2;
                                                    false -> xaf_emit_lines_acc(Src, Lbody, al_wrap((Col + 2)), al_cons("\n", Acc2_2))
                                                end,
                                                xaf_emit_close_acc(Acc3, Trail, al_wrap((Col + 2)));
                                                false -> case ((is_list(Args) andalso Args =/= []) andalso
                                                    ((Hn =:= "case") orelse (Hn =:= "match") orelse (Hn =:= "module")) andalso
                                                    (not al_truthy(xaf_item_has_cmts_p(al_car(Args))))) of
                                                    true -> Acc1_3 = xaf_emit_item_body_acc(
                                                        Src,
                                                        al_car(Args),
                                                        ((Col + al_len(Hn)) + 2),
                                                        al_cons(" ", xaf_push(al_at(HdNd, 1), al_cons("(", Acc)))
                                                    ),
                                                    Acc2_3 = case al_null(al_cdr(Args)) of
                                                        true -> Acc1_3;
                                                        false -> xaf_emit_lines_acc(Src, al_cdr(Args), al_wrap((Col + 2)), al_cons("\n", Acc1_3))
                                                    end,
                                                    xaf_emit_close_acc(Acc2_3, Trail, al_wrap((Col + 2)));
                                                    false -> case ((is_list(Args) andalso Args =/= []) andalso
                                                        al_truthy(xaf_trait_impl_head_p(Hn)) andalso
                                                        (al_at(xaf_item_node(al_car(Args)), 0) =:= list)) of
                                                        true -> xaf_emit_trait_impl_acc(Src, Hn, Args, al_at(HdNd, 1), Trail, Col, Acc);
                                                        false -> case ((Hn =:= "progn") orelse (Hn =:= "with-arena") orelse (Hn =:= "recv-match")) of
                                                            true -> case (Args =:= nil orelse Args =:= []) of
                                                                true -> xaf_emit_close_acc(xaf_push(al_at(HdNd, 1), al_cons("(", Acc)), Trail, al_wrap((Col + 2)));
                                                                false ->
                                                                    xaf_emit_close_acc(
                                                                        xaf_emit_lines_acc(
                                                                            Src,
                                                                            Args,
                                                                            al_wrap((Col + 2)),
                                                                            al_cons("\n", xaf_push(al_at(HdNd, 1), al_cons("(", Acc)))
                                                                        ),
                                                                        Trail,
                                                                        al_wrap((Col + 2))
                                                                    )
                                                            end;
                                                            false -> case al_truthy(begin
                                                                Bn = xaf_base_sym_name(Hn),
                                                                ((is_list(Args) andalso Args =/= []) andalso
                                                                    (xaf_list_len(Args) >= 3) andalso
                                                                    ((Bn =:= "if-let") orelse (Bn =:= "when") orelse (Bn =:= "unless") orelse (Bn =:= "when-let")))
                                                            end) of
                                                                true -> HdS = al_at(HdNd, 1),
                                                                A0It = al_car(Args),
                                                                A0S = case al_null(xaf_item_triv(A0It)) of
                                                                    true -> xaf_try_emit_item_single(Src, A0It, ((Col + 2) + al_len(HdS)), 75, true);
                                                                    false -> nil
                                                                end,
                                                                case ((not (A0S =:= nil orelse A0S =:= [])) andalso
                                                                    ((((Col + 3) + al_len(HdS)) + al_len(A0S)) =< 76)) of
                                                                    true ->
                                                                        xaf_emit_close_acc(
                                                                            xaf_emit_lines_acc(
                                                                                Src,
                                                                                al_cdr(Args),
                                                                                al_wrap((Col + 2)),
                                                                                ["\n" | [A0S | al_cons(" ", xaf_push(HdS, al_cons("(", Acc)))]]
                                                                            ),
                                                                            Trail,
                                                                            al_wrap((Col + 2))
                                                                        );
                                                                    false ->
                                                                        xaf_emit_close_acc(
                                                                            xaf_emit_lines_acc(Src, Args, al_wrap((Col + 2)), al_cons("\n", xaf_push(HdS, al_cons("(", Acc)))),
                                                                            Trail,
                                                                            al_wrap((Col + 2))
                                                                        )
                                                                end;
                                                                false -> xaf_emit_list_tagged_acc(Src, Nd, HdNd, Hn, Args, Trail, Col, Acc)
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

%% Stream a CST node onto `acc`: verbatim-reindent unmodified spans and lay out rewritten forms in O(output_size).
% local
xaf_emit_node_acc(Src, Nd, Col, Acc) ->
    St = xaf_node_start(Nd),
    case (St >= 0) of
        true -> xaf_push(xaf_reindent_span(Src, St, xaf_node_end(Nd), xaf_node_col(Nd), Col), Acc);
        false ->
            K = al_at(Nd, 0),
            case (K =:= atom) of
                true -> xaf_push(al_at(Nd, 1), Acc);
                false -> case (K =:= quote) of
                    true -> Qi = al_at(Nd, 2),
                    Qtr = xaf_strip_blank_triv(xaf_item_triv(Qi), nil),
                    case (Qtr =:= nil orelse Qtr =:= []) of
                        true -> xaf_emit_item_body_acc(Src, Qi, al_wrap((Col + al_len(al_at(Nd, 1)))), xaf_push(al_at(Nd, 1), Acc));
                        false ->
                            xaf_emit_item_body_acc(
                                Src,
                                Qi,
                                Col,
                                xaf_push(xaf_spaces(Col), xaf_emit_triv_acc(Qtr, Col, al_cons("\n", xaf_push(al_at(Nd, 1), Acc))))
                            )
                    end;
                    false -> case (K =:= dot) of
                        true -> xaf_emit_dot_node_acc(Src, Nd, Col, Acc);
                        false -> case (K =:= vec) of
                            true -> Items = al_at(Nd, 1),
                            Trail = al_at(Nd, 2),
                            case (Items =:= nil orelse Items =:= []) of
                                true -> xaf_emit_close_acc(al_cons("#(", Acc), Trail, al_wrap((Col + 2)));
                                false ->
                                    Inl = case (Trail =:= nil orelse Trail =:= []) of
                                        true -> xaf_try_emit_inline_args(Src, Items, al_wrap((Col + 2)), 78, nil);
                                        false -> nil
                                    end,
                                    case ((not (Inl =:= nil orelse Inl =:= [])) andalso (((Col + 2) + al_len(Inl)) =< 78)) of
                                        true -> al_cons(")", xaf_push(al_sub(Inl, 1, al_len(Inl)), al_cons("#(", Acc)));
                                        false ->
                                            xaf_emit_close_acc(
                                                xaf_emit_lines_acc(Src, Items, al_wrap((Col + 2)), al_cons("#(\n", Acc)),
                                                Trail,
                                                al_wrap((Col + 2))
                                            )
                                    end
                            end;
                            false -> case (K =:= list) of
                                true -> xaf_emit_list_node_acc(Src, Nd, Col, Acc);
                                false -> Acc
                            end
                        end
                    end
                end
            end
    end.

%% Pretty-print a CST node: verbatim-reindent unmodified spans and lay out rewritten forms cleanly.
xaf_emit_node(Src, Nd, Col) ->
    bytes_concat(lists:reverse(xaf_emit_node_acc(Src, Nd, Col, nil))).

%% Render top-level CST items directly onto reversed fragment list `acc` for a single final `bytes-concat`.
xaf_emit_top_loop(Src, Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            It = al_car(Items),
            Acc1 = xaf_emit_triv_acc(xaf_item_triv(It), 0, Acc),
            Acc2 = xaf_emit_item_body_acc(Src, It, 0, Acc1),
            xaf_emit_top_loop(Src, al_cdr(Items), al_cons("\n", Acc2))
    end.

%% Join formatted fragments once before checking the output against the compiler reader.
% -spec xaf_emit_checked(string(), string(), any(), any()) -> any().
xaf_emit_checked(Src, SbPfx, Items, Trail) ->
    Gitems = xaf_guard_lead_shebang(SbPfx, Items),
    Body = xaf_emit_top_loop(Src, Gitems, [SbPfx]),
    TailS = xaf_emit_triv(Trail, 0, nil),
    xaf_checked_out(SbPfx, bytes_concat(lists:reverse(al_cons(TailS, Body)))).

%% The compiler's own reader (pure builtin try-parse-lisp) is the oracle for what is valid source. Run it inside
%% an arena and drop the parsed AST immediately on ok so large files never pin tens of MB on the GC heap.
% -spec xaf_ref_parse(string()) -> xaf_parseres().
xaf_ref_parse(Src) ->
    % with-arena
    R = al_try_parse_lisp(Src),
    case (al_at(R, 0) =:= ok) of
        true -> [true];
        false -> al_cons(nil, al_at(R, 1))
    end.

%% Bar-quote a bare atom (escaping '|' and '\') so a leading `#!` symbol cannot become a byte-0 shebang.
% -spec xaf_bar_escape_atom(string(), integer(), integer(), xaf_strlist()) -> string().
xaf_bar_escape_atom(S, I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(al_cons("|", Acc)));
        false ->
            C = al_at(S, I),
            case (C =:= 124) of
                true -> xaf_bar_escape_atom(S, al_wrap((I + 1)), N, al_cons("\\|", Acc));
                false -> case (C =:= 92) of
                    true -> xaf_bar_escape_atom(S, al_wrap((I + 1)), N, al_cons("\\\\", Acc));
                    false -> xaf_bar_escape_atom(S, al_wrap((I + 1)), N, al_cons(al_sub(S, I, al_wrap((I + 1))), Acc))
                end
            end
    end.

%% Guard the first top-level item against starting at byte offset 0 with `#!` when the input had no shebang.
% -spec xaf_guard_lead_shebang(string(), any()) -> any().
xaf_guard_lead_shebang(SbPfx, Items) ->
    case ((al_len(SbPfx) > 0) orelse (Items =:= nil orelse Items =:= [])) of
        true -> Items;
        false ->
            It = al_car(Items),
            Nd = xaf_item_node(It),
            case (al_null(xaf_item_triv(It)) andalso
                (al_at(Nd, 0) =:= atom) andalso
                al_truthy(begin
                    Raw = al_at(Nd, 1),
                    ((al_len(Raw) >= 2) andalso (al_at(Raw, 0) =:= 35) andalso (al_at(Raw, 1) =:= 33))
                end)) of
                true ->
                    Raw_1 = al_at(Nd, 1),
                    Qraw = xaf_bar_escape_atom(Raw_1, 0, al_len(Raw_1), ["|"]),
                    Nnd = al_vec([atom, Qraw, al_at(Nd, 2), -1, -1, 0, true]),
                    al_cons(xaf_mk_item(nil, Nnd, xaf_item_eol(It)), al_cdr(Items));
                false -> Items
            end
    end.

%% Advance past ASCII whitespace and `;`-to-newline comments during zero-CST raw prescanning.
% local
% -spec xaf_raw_skip_ws(string(), integer(), integer()) -> integer().
xaf_raw_skip_ws(Src, I, N) ->
    P = bytes_skip_ws(Src, I),
    case (P >= N) of
        true -> N;
        false -> case (al_at(Src, P) =:= 59) of
            true -> Nl = bytes_find_byte(Src, al_wrap((P + 1)), 10),
            case (Nl < 0) of
                true -> N;
                false -> xaf_raw_skip_ws(Src, al_wrap((Nl + 1)), N)
            end;
            false -> P
        end
    end.

%% Skip a balanced S-expression starting with `depth >= 1`, returning `(values 'fb p)` early if it passes `limit`.
% local
% -spec xaf_raw_skip_balanced_lim(string(), integer(), integer(), integer(), integer()) -> any().
xaf_raw_skip_balanced_lim(Src, I, N, Limit, Depth) ->
    case (I >= N) of
        true -> {values, nil, N};
        false ->
            C0 = al_at(Src, I),
            P = case ((C0 =:= 41) orelse (C0 =:= 40)) of
                true -> I;
                false -> case (C0 =:= 32) of
                    true -> J = al_wrap((I + 1)),
                    case ((J < N) andalso
                        al_truthy(begin
                            C1 = al_at(Src, J),
                            ((C1 > 32) andalso (not (C1 =:= 59)))
                        end)) of
                        true -> J;
                        false -> xaf_raw_skip_ws(Src, J, N)
                    end;
                    false -> case ((C0 > 32) andalso (not (C0 =:= 59))) of
                        true -> I;
                        false -> xaf_raw_skip_ws(Src, I, N)
                    end
                end
            end,
            case (P >= N) of
                true -> {values, nil, N};
                false -> case (P > Limit) of
                    true -> {values, fb, P};
                    false -> C = al_at(Src, P),
                    case (C =:= 41) of
                        true -> case (Depth =< 1) of
                            true -> {values, true, al_wrap((P + 1))};
                            false -> xaf_raw_skip_balanced_lim(Src, al_wrap((P + 1)), N, Limit, al_wrap((Depth - 1)))
                        end;
                        false -> case (C =:= 40) of
                            true -> xaf_raw_skip_balanced_lim(Src, al_wrap((P + 1)), N, Limit, al_wrap((Depth + 1)));
                            false -> case ((C =:= 35) andalso (al_wrap((P + 1)) < N) andalso (al_at(Src, al_wrap((P + 1))) =:= 40)) of
                                true -> xaf_raw_skip_balanced_lim(Src, al_wrap((P + 2)), N, Limit, al_wrap((Depth + 1)));
                                false -> case ((C =:= 34) orelse (C =:= 124)) of
                                    true -> {values, Ok, EndPos, _Ls} = xaf_skip_lit_loop(Src, al_wrap((P + 1)), N, C, -1),
                                    case (Ok =:= nil orelse Ok =:= []) of
                                        true -> {values, nil, N};
                                        false -> xaf_raw_skip_balanced_lim(Src, EndPos, N, Limit, Depth)
                                    end;
                                    false -> case ((C =:= 39) orelse (C =:= 96)) of
                                        true -> xaf_raw_skip_balanced_lim(Src, al_wrap((P + 1)), N, Limit, Depth);
                                        false -> case (C =:= 44) of
                                            true -> Step = case ((al_wrap((P + 1)) < N) andalso (al_at(Src, al_wrap((P + 1))) =:= 64)) of
                                                true -> 2;
                                                false -> 1
                                            end,
                                            xaf_raw_skip_balanced_lim(Src, al_wrap((P + Step)), N, Limit, Depth);
                                            false -> End = bytes_scan_atom(Src, P),
                                            xaf_raw_skip_balanced_lim(
                                                Src,
                                                case (End =< P) of
                                                    true -> al_wrap((P + 1));
                                                    false -> End
                                                end,
                                                N,
                                                Limit,
                                                Depth
                                            )
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Skip a balanced S-expression starting with `depth >= 1` after `(` or `#(`, returning `(values ok next-pos)` without CST allocation.
% local
% -spec xaf_raw_skip_balanced(string(), integer(), integer(), integer()) -> any().
xaf_raw_skip_balanced(Src, I, N, Depth) ->
    case (I >= N) of
        true -> {values, nil, N};
        false ->
            C0 = al_at(Src, I),
            P = case ((C0 =:= 41) orelse (C0 =:= 40)) of
                true -> I;
                false -> case (C0 =:= 32) of
                    true -> J = al_wrap((I + 1)),
                    case ((J < N) andalso
                        al_truthy(begin
                            C1 = al_at(Src, J),
                            ((C1 > 32) andalso (not (C1 =:= 59)))
                        end)) of
                        true -> J;
                        false -> xaf_raw_skip_ws(Src, J, N)
                    end;
                    false -> case ((C0 > 32) andalso (not (C0 =:= 59))) of
                        true -> I;
                        false -> xaf_raw_skip_ws(Src, I, N)
                    end
                end
            end,
            case (P >= N) of
                true -> {values, nil, N};
                false ->
                    C = al_at(Src, P),
                    case (C =:= 41) of
                        true -> case (Depth =< 1) of
                            true -> {values, true, al_wrap((P + 1))};
                            false -> xaf_raw_skip_balanced(Src, al_wrap((P + 1)), N, al_wrap((Depth - 1)))
                        end;
                        false -> case (C =:= 40) of
                            true -> xaf_raw_skip_balanced(Src, al_wrap((P + 1)), N, al_wrap((Depth + 1)));
                            false -> case ((C =:= 35) andalso (al_wrap((P + 1)) < N) andalso (al_at(Src, al_wrap((P + 1))) =:= 40)) of
                                true -> xaf_raw_skip_balanced(Src, al_wrap((P + 2)), N, al_wrap((Depth + 1)));
                                false -> case ((C =:= 34) orelse (C =:= 124)) of
                                    true -> {values, Ok, EndPos, _Ls} = xaf_skip_lit_loop(Src, al_wrap((P + 1)), N, C, -1),
                                    case (Ok =:= nil orelse Ok =:= []) of
                                        true -> {values, nil, N};
                                        false -> xaf_raw_skip_balanced(Src, EndPos, N, Depth)
                                    end;
                                    false -> case ((C =:= 39) orelse (C =:= 96)) of
                                        true -> xaf_raw_skip_balanced(Src, al_wrap((P + 1)), N, Depth);
                                        false -> case (C =:= 44) of
                                            true -> Step = case ((al_wrap((P + 1)) < N) andalso (al_at(Src, al_wrap((P + 1))) =:= 64)) of
                                                true -> 2;
                                                false -> 1
                                            end,
                                            xaf_raw_skip_balanced(Src, al_wrap((P + Step)), N, Depth);
                                            false -> End = bytes_scan_atom(Src, P),
                                            xaf_raw_skip_balanced(
                                                Src,
                                                case (End =< P) of
                                                    true -> al_wrap((P + 1));
                                                    false -> End
                                                end,
                                                N,
                                                Depth
                                            )
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Skip one single raw datum (used for quoted forms that `xaf-items-have-uq-or-imp-loop` does not descend into).
% local
% -spec xaf_raw_skip_datum(string(), integer(), integer()) -> any().
xaf_raw_skip_datum(Src, I, N) ->
    P = xaf_raw_skip_ws(Src, I, N),
    case (P >= N) of
        true -> {values, nil, N};
        false ->
            C = al_at(Src, P),
            case (C =:= 41) of
                true -> {values, nil, P};
                false -> case (C =:= 40) of
                    true -> xaf_raw_skip_balanced(Src, al_wrap((P + 1)), N, 1);
                    false -> case ((C =:= 35) andalso (al_wrap((P + 1)) < N) andalso (al_at(Src, al_wrap((P + 1))) =:= 40)) of
                        true -> xaf_raw_skip_balanced(Src, al_wrap((P + 2)), N, 1);
                        false -> case ((C =:= 34) orelse (C =:= 124)) of
                            true -> {values, Ok, EndPos, _Ls} = xaf_skip_lit_loop(Src, al_wrap((P + 1)), N, C, -1),
                            case (Ok =:= nil orelse Ok =:= []) of
                                true -> {values, nil, N};
                                false -> {values, true, EndPos}
                            end;
                            false -> case ((C =:= 39) orelse (C =:= 96)) of
                                true -> xaf_raw_skip_datum(Src, al_wrap((P + 1)), N);
                                false -> case (C =:= 44) of
                                    true -> Step = case ((al_wrap((P + 1)) < N) andalso (al_at(Src, al_wrap((P + 1))) =:= 64)) of
                                        true -> 2;
                                        false -> 1
                                    end,
                                    xaf_raw_skip_datum(Src, al_wrap((P + Step)), N);
                                    false -> End = bytes_scan_atom(Src, P),
                                    {values, true, case (End =< P) of
    true -> al_wrap((P + 1));
    false -> End
end}
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Scan a balanced list body (`depth >= 1`) without building CST nodes, tracking whether any unquoted `(import ...)` or non-cap `!Type` appears.
% local
% -spec xaf_scan_uq_and_skip(string(), integer(), integer(), integer(), boolean(), boolean()) -> any().
xaf_scan_uq_and_skip(Src, I, N, Depth, AtHead, HasUq) ->
    P = xaf_raw_skip_ws(Src, I, N),
    case (P >= N) of
        true -> {values, nil, N, HasUq};
        false ->
            C = al_at(Src, P),
            case (C =:= 41) of
                true -> case (Depth =< 1) of
                    true -> {values, true, al_wrap((P + 1)), HasUq};
                    false -> xaf_scan_uq_and_skip(Src, al_wrap((P + 1)), N, al_wrap((Depth - 1)), nil, HasUq)
                end;
                false -> case (C =:= 40) of
                    true -> case al_truthy(HasUq) of
                        true ->
                            {values, Ok, End} = xaf_raw_skip_balanced(Src, al_wrap((P + 1)), N, al_wrap((Depth + 1))),
                            {values, Ok, End, true};
                        false -> xaf_scan_uq_and_skip(Src, al_wrap((P + 1)), N, al_wrap((Depth + 1)), true, nil)
                    end;
                    false -> case ((C =:= 35) andalso (al_wrap((P + 1)) < N) andalso (al_at(Src, al_wrap((P + 1))) =:= 40)) of
                        true -> {values, Ok_1, End_1} = xaf_raw_skip_balanced(Src, al_wrap((P + 2)), N, 1),
                        case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                            true -> {values, nil, N, HasUq};
                            false -> xaf_scan_uq_and_skip(Src, End_1, N, Depth, nil, HasUq)
                        end;
                        false -> case ((C =:= 39) orelse (C =:= 96) orelse (C =:= 44)) of
                            true -> Step = case ((C =:= 44) andalso (al_wrap((P + 1)) < N) andalso (al_at(Src, al_wrap((P + 1))) =:= 64)) of
                                true -> 2;
                                false -> 1
                            end,
                            {values, Ok_2, End_2} = xaf_raw_skip_datum(Src, al_wrap((P + Step)), N),
                            case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                                true -> {values, nil, N, HasUq};
                                false -> xaf_scan_uq_and_skip(Src, End_2, N, Depth, nil, HasUq)
                            end;
                            false -> case (C =:= 34) of
                                true -> {values, Ok_3, End_3, _Ls} = xaf_skip_lit_loop(Src, al_wrap((P + 1)), N, 34, -1),
                                case (Ok_3 =:= nil orelse Ok_3 =:= []) of
                                    true -> {values, nil, N, HasUq};
                                    false -> xaf_scan_uq_and_skip(Src, End_3, N, Depth, nil, HasUq)
                                end;
                                false -> case (C =:= 124) of
                                    true -> {values, Ok_4, End_4, _Ls_1} = xaf_skip_lit_loop(Src, al_wrap((P + 1)), N, 124, -1),
                                    case (Ok_4 =:= nil orelse Ok_4 =:= []) of
                                        true -> {values, nil, N, HasUq};
                                        false ->
                                            Nuq = case al_truthy(HasUq) of
                                                true -> true;
                                                false ->
                                                    Low = xaf_bar_low(al_sub(Src, P, End_4)),
                                                    case case al_truthy(AtHead) of true -> (Low =:= "import"); false -> nil end of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            ((al_len(Low) > 1) andalso (al_at(Low, 0) =:= 33) andalso (not al_truthy(xaf_cap_sym_p(Low))))
                                                    end
                                            end,
                                            case al_truthy(Nuq) of
                                                true ->
                                                    {values, Ok2, End2} = xaf_raw_skip_balanced(Src, End_4, N, Depth),
                                                    {values, Ok2, End2, true};
                                                false -> xaf_scan_uq_and_skip(Src, End_4, N, Depth, nil, nil)
                                            end
                                    end;
                                    false -> End_5 = bytes_scan_atom(Src, P),
                                    Nuq_1 = case al_truthy(HasUq) of
                                        true -> true;
                                        false -> case ((C =:= 33) andalso (al_wrap((End_5 - P)) > 1)) of
                                            true -> (not al_truthy(xaf_cap_sym_p(string:lowercase(al_sub(Src, P, End_5)))));
                                            false -> case (al_truthy(AtHead) andalso (al_wrap((End_5 - P)) =:= 6) andalso ((C =:= 105) orelse (C =:= 73))) of
                                                true -> (string:lowercase(al_sub(Src, P, End_5)) =:= "import");
                                                false -> nil
                                            end
                                        end
                                    end,
                                    case al_truthy(Nuq_1) of
                                        true ->
                                            {values, Ok2_1, End2_1} = xaf_raw_skip_balanced(Src, End_5, N, Depth),
                                            {values, Ok2_1, End2_1, true};
                                        false -> xaf_scan_uq_and_skip(Src, End_5, N, Depth, nil, nil)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Extract the lowercased function name (second token or `(name ...)` head) from a raw `(def* ...)` header.
% local
% -spec xaf_raw_peek_defun_name(string(), integer(), integer()) -> any().
xaf_raw_peek_defun_name(Src, I, N) ->
    P0 = xaf_raw_skip_ws(Src, I, N),
    case (P0 >= N) of
        true -> nil;
        false ->
            C0 = al_at(Src, P0),
            P = case (C0 =:= 40) of
                true -> xaf_raw_skip_ws(Src, al_wrap((P0 + 1)), N);
                false -> P0
            end,
            case (P >= N) of
                true -> nil;
                false ->
                    C = al_at(Src, P),
                    case ((C =:= 40) orelse
                        (C =:= 41) orelse
                        (C =:= 34) orelse
                        (C =:= 39) orelse
                        (C =:= 96) orelse
                        (C =:= 44)) of
                        true -> nil;
                        false -> case (C =:= 124) of
                            true -> {values, Ok, End, _Ls} = xaf_skip_lit_loop(Src, al_wrap((P + 1)), N, 124, -1),
                            case al_truthy(Ok) of
                                true -> xaf_bar_low(al_sub(Src, P, End));
                                false -> nil
                            end;
                            false -> End_1 = bytes_scan_atom(Src, P),
                            Raw = al_sub(Src, P, End_1),
                            case ((C =< 57) andalso
                                ((C >= 48) orelse (C =:= 45) orelse (C =:= 43)) andalso
                                al_truthy(xaf_atom_is_num_p(Raw))) of
                                true -> nil;
                                false -> string:lowercase(Raw)
                            end
                        end
                    end
            end
    end.

%% Confirm a raw `has-uq` hit on one top-level form at offset `p` via exact CST `xaf-items-have-uq-or-imp-loop` inside an arena.
% local
% -spec xaf_stream_confirm_uq(string(), integer(), integer()) -> atom().
xaf_stream_confirm_uq(Src, P, N) ->
    % with-arena
    {values, St, It, _End, _Ls} = xaf_parse_one_loop(Src, P, N, 0, nil, nil, nil),
    case (not (St =:= ok)) of
        true -> err;
        false -> case al_truthy(xaf_items_have_uq_or_imp_loop([It], nil)) of
            true -> yes;
            false -> no
        end
    end.

%% Preserve declarations for scope analysis instead of skipping them as raw data.
% local
% -spec xaf_prescan_decl(string(), integer(), integer(), list(list()), map(), boolean()) -> any().
xaf_prescan_decl(Src, Pos, N, Decls, Ldefs, HasUq) ->
    {values, St, Item, End, _Ls} = xaf_parse_one_loop(Src, Pos, N, 0, nil, nil, nil),
    case (St =:= ok) of
        true -> xaf_stream_prescan(Src, End, N, al_cons(Item, Decls), Ldefs, HasUq);
        false -> {values, err, nil, Ldefs, HasUq}
    end.

%% Skip a non-declaration list, confirming the first suspected unique type or import against exact CST syntax.
% local
% -spec xaf_prescan_list_body(string(), integer(), integer(), integer(), list(list()), map(), boolean(), boolean()) -> any().
xaf_prescan_list_body(Src, Start, Body, N, Decls, Ldefs, HasUq, ScanUq) ->
    case al_truthy(ScanUq) of
        true ->
            {values, Ok, End} = xaf_raw_skip_balanced(Src, Body, N, 1),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, err, nil, Ldefs, HasUq};
                false -> case (not al_truthy(HasUq)) of
                    true -> Cf = xaf_stream_confirm_uq(Src, Start, N),
                    case (Cf =:= err) of
                        true -> {values, err, nil, Ldefs, HasUq};
                        false -> xaf_stream_prescan(Src, End, N, Decls, Ldefs, (Cf =:= yes))
                    end;
                    false -> xaf_stream_prescan(Src, End, N, Decls, Ldefs, true)
                end
            end;
        false ->
            {values, Ok_1, End_1, FoundUq} = xaf_scan_uq_and_skip(Src, Body, N, 1, nil, nil),
            case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                true -> {values, err, nil, Ldefs, HasUq};
                false -> case ((not al_truthy(HasUq)) andalso al_truthy(FoundUq)) of
                    true -> Cf_1 = xaf_stream_confirm_uq(Src, Start, N),
                    case (Cf_1 =:= err) of
                        true -> {values, err, nil, Ldefs, HasUq};
                        false -> xaf_stream_prescan(Src, End_1, N, Decls, Ldefs, (Cf_1 =:= yes))
                    end;
                    false -> xaf_stream_prescan(Src, End_1, N, Decls, Ldefs, HasUq)
                end
            end
    end.

%% Pass 1 of streaming formatter: scan top-level forms collecting declaration CST items, local def names, and `!Type`/`import` presence.
% local
% -spec xaf_stream_prescan(string(), integer(), integer(), list(list()), map(), boolean()) -> any().
xaf_stream_prescan(Src, I, N, Decls, Ldefs, HasUq) ->
    P = xaf_raw_skip_ws(Src, I, N),
    case (P >= N) of
        true -> {values, ok, lists:reverse(Decls), Ldefs, HasUq};
        false ->
            C = al_at(Src, P),
            case (C =:= 41) of
                true -> {values, err, nil, Ldefs, HasUq};
                false -> case ((C =:= 39) orelse (C =:= 96) orelse (C =:= 44)) of
                    true -> Step = case ((C =:= 44) andalso (al_wrap((P + 1)) < N) andalso (al_at(Src, al_wrap((P + 1))) =:= 64)) of
                        true -> 2;
                        false -> 1
                    end,
                    {values, Ok, End} = xaf_raw_skip_datum(Src, al_wrap((P + Step)), N),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, err, nil, Ldefs, HasUq};
                        false -> xaf_stream_prescan(Src, End, N, Decls, Ldefs, HasUq)
                    end;
                    false -> case ((C =:= 35) andalso (al_wrap((P + 1)) < N) andalso (al_at(Src, al_wrap((P + 1))) =:= 40)) of
                        true -> {values, Ok_1, End_1} = xaf_raw_skip_balanced(Src, al_wrap((P + 2)), N, 1),
                        case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                            true -> {values, err, nil, Ldefs, HasUq};
                            false -> xaf_stream_prescan(Src, End_1, N, Decls, Ldefs, HasUq)
                        end;
                        false -> case (C =:= 34) of
                            true -> {values, Ok_2, End_2, _Ls} = xaf_skip_lit_loop(Src, al_wrap((P + 1)), N, 34, -1),
                            case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                                true -> {values, err, nil, Ldefs, HasUq};
                                false -> xaf_stream_prescan(Src, End_2, N, Decls, Ldefs, HasUq)
                            end;
                            false -> case (C =:= 124) of
                                true -> {values, Ok_3, End_3, _Ls_1} = xaf_skip_lit_loop(Src, al_wrap((P + 1)), N, 124, -1),
                                case (Ok_3 =:= nil orelse Ok_3 =:= []) of
                                    true -> {values, err, nil, Ldefs, HasUq};
                                    false ->
                                        Nuq = case HasUq of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                begin
                                                    Low = xaf_bar_low(al_sub(Src, P, End_3)),
                                                    ((al_len(Low) > 1) andalso (al_at(Low, 0) =:= 33) andalso (not al_truthy(xaf_cap_sym_p(Low))))
                                                end
                                        end,
                                        xaf_stream_prescan(Src, End_3, N, Decls, Ldefs, Nuq)
                                end;
                                false -> case (C =:= 40) of
                                    true -> Hp = xaf_raw_skip_ws(Src, al_wrap((P + 1)), N),
                                    case (Hp >= N) of
                                        true -> {values, err, nil, Ldefs, HasUq};
                                        false ->
                                            Hc = al_at(Src, Hp),
                                            case (Hc =:= 41) of
                                                true -> xaf_stream_prescan(Src, al_wrap((Hp + 1)), N, Decls, Ldefs, HasUq);
                                                false -> case (Hc =:= 124) of
                                                    true -> xaf_prescan_decl(Src, P, N, Decls, Ldefs, HasUq);
                                                    false -> case ((Hc =:= 40) orelse
                                                        (Hc =:= 34) orelse
                                                        (Hc =:= 39) orelse
                                                        (Hc =:= 96) orelse
                                                        (Hc =:= 44) orelse
                                                        ((Hc =:= 35) andalso (al_wrap((Hp + 1)) < N) andalso (al_at(Src, al_wrap((Hp + 1))) =:= 40))) of
                                                        true -> xaf_prescan_list_body(Src, P, Hp, N, Decls, Ldefs, HasUq, HasUq);
                                                        false -> Hend = bytes_scan_atom(Src, Hp),
                                                        Hlen = al_wrap((Hend - Hp)),
                                                        Hn = string:lowercase(al_sub(Src, Hp, Hend)),
                                                        case (Hn =:= "module") of
                                                            true -> {values, Ok_4, End_4} = xaf_raw_skip_balanced_lim(Src, Hend, N, al_wrap((P + (N bsr 2))), 1),
                                                            case (Ok_4 =:= nil orelse Ok_4 =:= []) of
                                                                true -> {values, err, nil, Ldefs, HasUq};
                                                                false -> case ((Ok_4 =:= fb) orelse (al_wrap((al_wrap((End_4 - P)) * 4)) > N)) of
                                                                    true -> {values, fallback, nil, Ldefs, HasUq};
                                                                    false -> xaf_prescan_decl(Src, P, N, Decls, Ldefs, HasUq)
                                                                end
                                                            end;
                                                            false -> case ((Hn =:= "defmacro") orelse
                                                                (Hn =:= "import") orelse
                                                                (Hn =:= "type") orelse
                                                                (Hn =:= "struct") orelse
                                                                (Hn =:= "defstruct") orelse
                                                                (Hn =:= "data") orelse
                                                                (Hn =:= "newtype") orelse
                                                                (Hn =:= "trait") orelse
                                                                (Hn =:= "impl")) of
                                                                true -> xaf_prescan_decl(Src, P, N, Decls, Ldefs, HasUq);
                                                                false -> case al_truthy(xaf_defun_head_p(Hn)) of
                                                                    true -> Hp2 = xaf_raw_skip_ws(Src, Hend, N),
                                                                    PolyHdr = ((Hp2 < N) andalso (al_at(Src, Hp2) =:= 40)),
                                                                    Fn = xaf_raw_peek_defun_name(Src, Hend, N),
                                                                    Ldefs2 = case (Fn =:= nil orelse Fn =:= []) of
                                                                        true -> Ldefs;
                                                                        false -> al_put(Ldefs, Fn, true)
                                                                    end,
                                                                    case al_truthy(PolyHdr) of
                                                                        true -> xaf_prescan_decl(Src, P, N, Decls, Ldefs2, HasUq);
                                                                        false -> xaf_prescan_list_body(Src, P, Hend, N, Decls, Ldefs2, HasUq, HasUq)
                                                                    end;
                                                                    false -> Nuq0 = case HasUq of
                                                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                        _ ->
                                                                            ((Hc =:= 33) andalso (Hlen > 1) andalso (not al_truthy(xaf_cap_sym_p(Hn))))
                                                                    end,
                                                                    xaf_prescan_list_body(Src, P, Hend, N, Decls, Ldefs, HasUq, Nuq0)
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                    end;
                                    false -> End_5 = bytes_scan_atom(Src, P),
                                    Nuq_1 = case HasUq of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            ((C =:= 33) andalso
                                                (al_wrap((End_5 - P)) > 1) andalso
                                                (not al_truthy(xaf_cap_sym_p(string:lowercase(al_sub(Src, P, End_5))))))
                                    end,
                                    xaf_stream_prescan(Src, End_5, N, Decls, Ldefs, Nuq_1)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Pass 2 of streaming formatter: parse, check structural indentation (when `chk-ind`), and check flattening one top-level form at a time inside its own arena.
% local
% -spec xaf_stream_check_loop(string(), integer(), integer(), integer(), map(), list(), boolean()) -> atom().
xaf_stream_check_loop(Src, Pos, N, Ls, B0, Flags, ChkInd) ->
    Step = begin
        % with-arena
        {values, St, It, NextPos, NextLs} = xaf_parse_one_loop(Src, Pos, N, Ls, nil, nil, nil),
        case (St =:= eof) of
            true -> case (al_truthy(ChkInd) andalso (not al_null(xaf_ind_gap_edits(Src, Pos, N, 0, 0, nil)))) of
                true -> al_vec([changed, NextPos, NextLs]);
                false -> al_vec([eof, NextPos, NextLs])
            end;
            false -> case (St =:= err) of
                true -> al_vec([err, 0, 0]);
                false -> Nd = xaf_item_node(It),
                case (al_truthy(ChkInd) andalso
                    ((not al_null(xaf_ind_gap_edits(Src, Pos, xaf_node_start(Nd), 0, 0, nil))) orelse
                        (not al_null(xaf_ind_top_edits(Src, Nd))))) of
                    true -> al_vec([changed, NextPos, NextLs]);
                    false -> case al_truthy(xaf_node_depth_gt_p(Nd, 2048)) of
                        true -> al_vec([ok, NextPos, NextLs]);
                        false -> case (xaf_list_head_low(Nd) =:= "type") of
                            true -> {values, Chg, _Nd2} = xaf_xform_type_decl_node(Nd, B0, Flags),
                            al_vec([
                                case al_truthy(Chg) of
                                    true -> changed;
                                    false -> ok
                                end,
                                NextPos,
                                NextLs
                            ]);
                            false -> {values, Chg_1, _Nd2_1} = xaf_xform_node(Nd, B0, Flags),
                            al_vec([
                                case al_truthy(Chg_1) of
                                    true -> changed;
                                    false -> ok
                                end,
                                NextPos,
                                NextLs
                            ])
                        end
                    end
                end
            end
        end
    end,
    St_1 = al_at(Step, 0),
    case (St_1 =:= ok) of
        true -> xaf_stream_check_loop(Src, al_at(Step, 1), N, al_at(Step, 2), B0, Flags, ChkInd);
        false -> case (St_1 =:= eof) of
            true -> clean;
            false -> case (St_1 =:= changed) of
                true -> changed;
                false -> err
            end
        end
    end.

%% Format already-parsed CST items (building scope tables, transforming, emitting, and checking rewritten output).
% local
% -spec xaf_format_parsed(string(), list(), any(), any()) -> any().
xaf_format_parsed(Src, Flags, Items, Trail) ->
    SbPfx = al_sub(Src, 0, xaf_shebang_end(Src)),
    HasUq = xaf_items_have_uq_or_imp_loop(Items, nil),
    InitB0 = al_put(#{}, "__xaf_src__", Src),
    InitB = case al_truthy(HasUq) of
        true -> al_put(InitB0, "__xaf_uq_file__", true);
        false -> InitB0
    end,
    {values, B0, Mmods, Mexports} = xaf_collect_macros_with_mods(Items, InitB),
    case al_truthy(al_vec_get_or(Flags, 4, nil)) of
        true ->
            Fctx0 = xaf_build_fold_ctx_init(Items, nil, nil),
            Aconf = xaf_collect_alias_conflicts(Items, Mmods, #{}),
            Tim = xaf_collect_trait_impl_defs(Items, #{}),
            B0t = case (al_len(Tim) =:= 0) of
                true -> B0;
                false -> al_put(B0, "__xaf_tim_defs__", Tim)
            end,
            B1 = al_put(al_put(al_put(al_put(B0t, "__xaf_mmods__", Mmods), "__xaf_mexports__", Mexports), "__xaf_file_topdefs__", al_at(Fctx0, 2)), "__xaf_fold_ctx__", Fctx0),
            {values, Chg, Items2} = xaf_xform_scope_items(Items, B1, Flags, Mmods, Mexports, Aconf, nil, nil),
            case (not al_truthy(Chg)) of
                true -> {values, true, nil, Src};
                false -> xaf_emit_checked(Src, SbPfx, Items2, Trail)
            end;
        false ->
            {values, Chg_1, Items2_1} = xaf_xform_decl_items(Items, B0, Flags, nil, nil),
            case (not al_truthy(Chg_1)) of
                true -> {values, true, nil, Src};
                false -> xaf_emit_checked(Src, SbPfx, Items2_1, Trail)
            end
    end.

%% Re-run formatting up to `rem` times on rewritten output so any Wave-T12 type shifted past 88 cols
%% by an outer rewrite (such as `let` -> `let*`) wraps in the same call and guarantees fixed-point idempotence.
% local
% -spec xaf_stabilize_out(string(), string(), list(), integer()) -> any().
xaf_stabilize_out(Orig, Cur, Flags, Rem) ->
    case ((Rem =< 0) orelse al_truthy(al_vec_get_or(Flags, 5, nil))) of
        true -> {values, true, (not (Orig =:= Cur)), Cur};
        false ->
            Res = begin
                % with-arena
                {values, Ok, Items, Trail} = xaf_parse_cst(Cur),
                case (Ok =:= nil orelse Ok =:= []) of
                    true -> al_vec([err, Items, nil]);
                    false ->
                        {values, Fok, Chg, Out} = xaf_format_parsed(Cur, Flags, Items, Trail),
                        al_vec([Fok, Chg, Out])
                end
            end,
            case ((al_at(Res, 0) =:= err) orelse al_null(al_at(Res, 0))) of
                true -> {values, nil, al_at(Res, 1), nil};
                false -> case al_null(al_at(Res, 1)) of
                    true -> {values, true, (not (Orig =:= Cur)), Cur};
                    false -> xaf_stabilize_out(Orig, al_at(Res, 2), Flags, al_wrap((Rem - 1)))
                end
            end
    end.

%% Run full-file CST formatting inside an arena, deferring `xaf-ref-parse` to syntax-error fallback and rewritten-output validation.
% local
% -spec xaf_format_full(string(), list()) -> any().
xaf_format_full(Src, Flags) ->
    Res = begin
        % with-arena
        {values, Ok, Items, Trail} = xaf_parse_cst(Src),
        case (Ok =:= nil orelse Ok =:= []) of
            true -> al_vec(['parse-err', Items, nil]);
            false ->
                {values, Fok, Chg, Out} = xaf_format_parsed(Src, Flags, Items, Trail),
                al_vec([Fok, Chg, Out])
        end
    end,
    case (al_at(Res, 0) =:= 'parse-err') of
        true -> Ref = xaf_ref_parse(Src),
        case al_truthy(al_car(Ref)) of
            true -> {values, nil, ("internal reader disagreement (parse-lisp accepts this source): " ++ al_at(Res, 1)), nil};
            false -> {values, nil, al_cdr(Ref), nil}
        end;
        false -> case (al_truthy(al_at(Res, 0)) andalso al_truthy(al_at(Res, 1))) of
            true -> xaf_stabilize_out(Src, al_at(Res, 2), Flags, 3);
            false -> {values, al_at(Res, 0), al_at(Res, 1), al_at(Res, 2)}
        end
    end.

%% Verify rewritten output still parses and preserves the exact byte-0 shebang prefix (fail closed).
% -spec xaf_checked_out(string(), string()) -> any().
xaf_checked_out(SbPfx, Out) ->
    Chk = xaf_ref_parse(Out),
    OutSb = al_sub(Out, 0, xaf_shebang_end(Out)),
    case al_null(al_car(Chk)) of
        true -> {values, nil, ("internal error: rewritten output does not parse: " ++ al_cdr(Chk)), nil};
        false -> case (not (OutSb =:= SbPfx)) of
            true -> {values, nil, "internal error: rewritten output altered byte-0 shebang prefix", nil};
            false -> {values, true, true, Out}
        end
    end.

%% Leading horizontal whitespace bytes (space, tab, CR) that indentation replaces.
% local
% -spec xaf_ind_hws_p(integer()) -> boolean().
xaf_ind_hws_p(C) ->
    ((C =:= 32) orelse (C =:= 9) orelse (C =:= 13)).

%% True when only horizontal whitespace separates offset `pos` from the start of its line.
% local
% -spec xaf_ind_lead_p(string(), integer()) -> boolean().
xaf_ind_lead_p(Src, Pos) ->
    case (Pos =< 0) of
        true -> true;
        false -> case (al_at(Src, al_wrap((Pos - 1))) =:= 10) of
            true -> true;
            false -> case al_truthy(xaf_ind_hws_p(al_at(Src, al_wrap((Pos - 1))))) of
                true -> xaf_ind_lead_p(Src, al_wrap((Pos - 1)));
                false -> nil
            end
        end
    end.

%% First offset in [i, end) that is not horizontal whitespace, or `end`.
% local
% -spec xaf_ind_skip_hws(string(), integer(), integer()) -> integer().
xaf_ind_skip_hws(Src, I, End) ->
    case ((I < End) andalso al_truthy(xaf_ind_hws_p(al_at(Src, I)))) of
        true -> xaf_ind_skip_hws(Src, al_wrap((I + 1)), End);
        false -> I
    end.

%% Return column of `pos` when only horizontal whitespace precedes it on its line, or -1 otherwise.
% local
% -spec xaf_ind_lead_col_loop(string(), integer(), integer()) -> integer().
xaf_ind_lead_col_loop(Src, I, Pos) ->
    case (I =< 0) of
        true -> Pos;
        false -> case (al_at(Src, al_wrap((I - 1))) =:= 10) of
            true -> al_wrap((Pos - I));
            false -> case al_truthy(xaf_ind_hws_p(al_at(Src, al_wrap((I - 1))))) of
                true -> xaf_ind_lead_col_loop(Src, al_wrap((I - 1)), Pos);
                false -> -1
            end
        end
    end.

%% Shift spans for the line-leading `;` comments in the gap [i, end) between items: each moves to `target` unless the
%% shift `pd` of the enclosing span already puts it there. Uses bounded SIMD scan to skip comment-free gaps immediately.
% local
% -spec xaf_ind_gap_edits(string(), integer(), integer(), integer(), integer(), list(list())) -> list(list()).
xaf_ind_gap_edits(Src, I, End, Target, Pd, Acc) ->
    P = bytes_find_byte_in(Src, I, End, 59),
    case (P < 0) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> nil;
                false -> lists:reverse(Acc)
            end;
        false ->
            Nl = bytes_find_byte_in(Src, P, End, 10),
            Eol = case (Nl < 0) of
                true -> End;
                false -> Nl
            end,
            Col = xaf_ind_lead_col_loop(Src, P, P),
            Delta = al_wrap((Target - Col)),
            Rec = ((Col >= 0) andalso (not (Delta =:= Pd))),
            xaf_ind_gap_edits(
                Src,
                Eol,
                End,
                Target,
                Pd,
                case al_truthy(Rec) of
                    true -> al_cons(al_vec([P, Eol, Delta]), Acc);
                    false -> Acc
                end
            )
    end.

%% Shift spans for the body items of a module (`mod-p`) or definition and the comments around them, in source order:
%% each line-leading item goes to `target` unless the enclosing shift `pd` already puts it there, and a module's
%% definitions recurse with their own shift. `prev` ends the preceding item; `close` is the closing paren.
% local
% -spec xaf_ind_items_loop(string(), any(), integer(), integer(), integer(), integer(), boolean(), list(list())) -> list(list()).
xaf_ind_items_loop(Src, Items, Prev, Close, Target, Pd, ModP, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> xaf_rev_append(Acc, xaf_ind_gap_edits(Src, Prev, Close, Target, Pd, nil));
        false ->
            Nd = xaf_item_node(al_car(Items)),
            St = xaf_node_start(Nd),
            Cm = xaf_ind_gap_edits(Src, Prev, St, Target, Pd, nil),
            Lead = xaf_ind_lead_p(Src, St),
            Delta = al_wrap((Target - xaf_node_col(Nd))),
            Own = case (al_truthy(Lead) andalso (not (Delta =:= Pd))) of
                true -> [al_vec([St, xaf_node_end(Nd), Delta])];
                false -> nil
            end,
            Inner = case (al_truthy(Lead) andalso al_truthy(ModP)) of
                true -> xaf_ind_body_edits(Src, Nd, Target, Delta, nil);
                false -> nil
            end,
            xaf_ind_items_loop(
                Src,
                al_cdr(Items),
                xaf_node_end(Nd),
                Close,
                Target,
                Pd,
                ModP,
                xaf_rev_append(xaf_append(Own, Inner), xaf_rev_append(Cm, Acc))
            )
    end.

%% Shift spans for the body of a definition, or of a `(module ...)` when `top-p`, whose head now starts at column
%% `ncol` after its own lines moved by `pd`; any other form yields none.
% local
% -spec xaf_ind_body_edits(string(), list(), integer(), integer(), boolean()) -> list(list()).
xaf_ind_body_edits(Src, Nd, Ncol, Pd, TopP) ->
    Hn = xaf_list_head_low(Nd),
    Items = case (Hn =:= nil orelse Hn =:= []) of
        true -> nil;
        false -> al_at(Nd, 1)
    end,
    Close = al_wrap((xaf_node_end(Nd) - 1)),
    case ((Items =:= nil orelse Items =:= []) orelse
        al_null(al_cdr(Items)) orelse
        al_null(al_cdr(al_cdr(Items)))) of
        true -> nil;
        false -> case (Hn =:= "module") of
            true -> case al_truthy(TopP) of
                true ->
                    xaf_ind_items_loop(
                        Src,
                        al_cdr(al_cdr(Items)),
                        xaf_node_end(xaf_item_node(al_car(al_cdr(Items)))),
                        Close,
                        al_wrap((Ncol + 2)),
                        Pd,
                        true,
                        nil
                    );
                false -> nil
            end;
            false -> case (al_truthy(xaf_defun_head_p(Hn)) orelse (Hn =:= "defmacro")) of
                true -> Params = al_car(al_cdr(al_cdr(Items))),
                Rest = al_cdr(al_cdr(al_cdr(Items))),
                {values, Hdr, Body} = case (Hn =:= "defmacro") of
                    true -> {values, nil, Rest};
                    false -> xaf_skip_defun_header(Rest)
                end,
                LastHdr = case (Hdr =:= nil orelse Hdr =:= []) of
                    true -> Params;
                    false -> al_car(lists:reverse(Hdr))
                end,
                xaf_ind_items_loop(
                    Src,
                    Body,
                    xaf_node_end(xaf_item_node(LastHdr)),
                    Close,
                    al_wrap((Ncol + 2)),
                    Pd,
                    nil,
                    nil
                );
                false -> nil
            end
        end
    end.

%% Shift spans for one top-level item that starts its line: the item moves to column 0, then its body is checked. An
%% atom on the first line that starts with `#!` stays put, since at byte 0 it would become a shebang.
% local
% -spec xaf_ind_top_edits(string(), list()) -> list(list()).
xaf_ind_top_edits(Src, Nd) ->
    St = xaf_node_start(Nd),
    Col = xaf_node_col(Nd),
    case ((not al_truthy(xaf_ind_lead_p(Src, St))) orelse
        ((St =:= Col) andalso
            (al_wrap((St + 1)) < al_len(Src)) andalso
            (al_at(Src, St) =:= 35) andalso
            (al_at(Src, al_wrap((St + 1))) =:= 33))) of
        true -> nil;
        false ->
            xaf_append(
                case (Col =:= 0) of
                    true -> nil;
                    false -> [al_vec([St, xaf_node_end(Nd), al_wrap((0 - Col))])]
                end,
                xaf_ind_body_edits(Src, Nd, 0, al_wrap((0 - Col)), true)
            )
    end.

%% Record `delta` for every line that starts in [ls, end).
% local
% -spec xaf_ind_mark_lines(string(), integer(), integer(), integer(), #{integer() => integer()}) -> #{integer() => integer()}.
xaf_ind_mark_lines(Src, Ls, End, Delta, M) ->
    case (Ls >= End) of
        true -> M;
        false ->
            Nl = bytes_find_byte(Src, Ls, 10),
            case (Nl < 0) of
                true -> al_put(M, Ls, Delta);
                false -> xaf_ind_mark_lines(Src, al_wrap((Nl + 1)), End, Delta, al_put(M, Ls, Delta))
            end
    end.

%% Fold shift spans (outer before inner, so a nested span wins) into a map from line start offset to delta.
% local
% -spec xaf_ind_line_map(string(), list(list()), #{integer() => integer()}) -> #{integer() => integer()}.
xaf_ind_line_map(Src, Spans, M) ->
    case (Spans =:= nil orelse Spans =:= []) of
        true -> M;
        false ->
            Sp = al_car(Spans),
            xaf_ind_line_map(
                Src,
                al_cdr(Spans),
                xaf_ind_mark_lines(
                    Src,
                    al_wrap((xaf_find_last_nl(Src, al_wrap((al_at(Sp, 0) - 1))) + 1)),
                    al_at(Sp, 1),
                    al_at(Sp, 2),
                    M
                )
            )
    end.

%% Collect the line deltas of every top-level form and comment, parsing one form at a time inside its own arena so
%% large files never hold a whole CST; the symbol err on a reader error.
% local
% -spec xaf_ind_scan_loop(string(), integer(), integer(), integer(), #{integer() => integer()}) -> any().
xaf_ind_scan_loop(Src, Pos, N, Ls, M) ->
    Step = begin
        % with-arena
        {values, St, It, NextPos, NextLs} = xaf_parse_one_loop(Src, Pos, N, Ls, nil, nil, nil),
        case (St =:= eof) of
            true -> al_vec([eof, xaf_ind_gap_edits(Src, Pos, N, 0, 0, nil), 0, 0]);
            false -> case (St =:= err) of
                true -> al_vec([err, nil, 0, 0]);
                false -> Nd = xaf_item_node(It),
                al_vec([
                    ok,
                    xaf_append(xaf_ind_gap_edits(Src, Pos, xaf_node_start(Nd), 0, 0, nil), xaf_ind_top_edits(Src, Nd)),
                    NextPos,
                    NextLs
                ])
            end
        end
    end,
    case (al_at(Step, 0) =:= err) of
        true -> err;
        false -> case (al_at(Step, 0) =:= eof) of
            true -> xaf_ind_line_map(Src, al_at(Step, 1), M);
            false -> xaf_ind_scan_loop(Src, al_at(Step, 2), N, al_at(Step, 3), xaf_ind_line_map(Src, al_at(Step, 1), M))
        end
    end.

%% Rewrite the leading whitespace of each line in `m` by its delta (clamped at column 0). Lines that start inside a
%% multi-line string or |symbol| literal and whitespace-only lines stay byte-identical.
% local
% -spec xaf_ind_apply_loop(string(), integer(), integer(), #{integer() => integer()}, any(), xaf_strlist()) -> string().
xaf_ind_apply_loop(Src, I, N, M, Instr, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Nl = bytes_find_byte(Src, I, 10),
            Lend = case (Nl < 0) of
                true -> N;
                false -> Nl
            end,
            Nxt = case (Nl < 0) of
                true -> N;
                false -> al_wrap((Nl + 1))
            end,
            Instr2 = xaf_scan_mode(Src, I, Lend, Instr, nil),
            D = case al_truthy(xaf_lit_p(Instr)) of
                true -> 0;
                false -> al_map_get_or(M, I, 0)
            end,
            P = case (D =:= 0) of
                true -> Lend;
                false -> xaf_ind_skip_hws(Src, I, Lend)
            end,
            case (P >= Lend) of
                true -> xaf_ind_apply_loop(Src, Nxt, N, M, Instr2, al_cons(al_sub(Src, I, Nxt), Acc));
                false ->
                    W = al_wrap((al_wrap((P - I)) + D)),
                    xaf_ind_apply_loop(
                        Src,
                        Nxt,
                        N,
                        M,
                        Instr2,
                        al_cons((xaf_spaces(
                            case (W < 0) of
                                true -> 0;
                                false -> W
                            end
                        ) ++ al_sub(Src, P, Nxt)), Acc)
                    )
            end
    end.

%% Push element pairs of equal-length vectors `a` and `b` onto explicit structural-equality worklist `stk`.
% local
% -spec xaf_ast_eq_push_vec(any(), any(), integer(), integer(), any()) -> any().
xaf_ast_eq_push_vec(A, B, I, N, Stk) ->
    case (I >= N) of
        true -> Stk;
        false -> xaf_ast_eq_push_vec(A, B, al_wrap((I + 1)), N, al_cons(al_cons(al_at(A, I), al_at(B, I)), Stk))
    end.

%% Explicit-stack O(1)-call-stack structural equality over reader ASTs (pairs, vectors, atoms) so deep nesting never traps.
% local
% -spec xaf_ast_eq_loop(any()) -> boolean().
xaf_ast_eq_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Pr = al_car(Stk),
            A = al_car(Pr),
            B = al_cdr(Pr),
            Rem = al_cdr(Stk),
            case (A =:= B) of
                true -> xaf_ast_eq_loop(Rem);
                false -> case ((is_list(A) andalso A =/= []) andalso (is_list(B) andalso B =/= [])) of
                    true -> xaf_ast_eq_loop([al_cons(al_car(A), al_car(B)) | al_cons(al_cons(al_cdr(A), al_cdr(B)), Rem)]);
                    false -> case ((is_tuple(A) andalso element(1, A) =:= al_vec) andalso
                        (is_tuple(B) andalso element(1, B) =:= al_vec)) of
                        true -> Na = al_len(A),
                        case (not (Na =:= al_len(B))) of
                            true -> nil;
                            false -> xaf_ast_eq_loop(xaf_ast_eq_push_vec(A, B, 0, Na, Rem))
                        end;
                        false -> case ((is_list(A) andalso A =/= []) orelse
                            (is_list(B) andalso B =/= []) orelse
                            (is_tuple(A) andalso element(1, A) =:= al_vec) orelse
                            (is_tuple(B) andalso element(1, B) =:= al_vec)) of
                            true -> nil;
                            false -> case (A =:= B) of
                                true -> xaf_ast_eq_loop(Rem);
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% One-Reader backstop for Section 5c: true when the re-indented text reads to exactly the forms of the source under the
%% builtin reader (both parse, same AST), so a scanner/reader disagreement can never silently change a literal.
% -spec xaf_ind_same_forms_p(string(), string()) -> boolean().
xaf_ind_same_forms_p(A, B) ->
    % with-arena
    Ra = al_try_parse_lisp(A),
    Rb = al_try_parse_lisp(B),
    case (al_at(Ra, 0) =:= ok) of
        true ->
            case (al_at(Rb, 0) =:= ok) of
                true ->
                    xaf_ast_eq_loop([al_cons(al_at(Ra, 1), al_at(Rb, 1))]);
                false -> nil
            end;
        false -> nil
    end.

%% Canonicalize structural indentation: nil when `src` already conforms (no byte would change), the symbol err when it
%% does not parse, the symbol drift when re-indenting would change what the reader sees (fail closed), else the
%% re-indented text (identical tokens, comments and literals; only line-leading whitespace changes).
% -spec xaf_indent_normalize(string()) -> any().
xaf_indent_normalize(Src) ->
    N = al_len(Src),
    SbEnd = xaf_shebang_end(Src),
    Start = case ((SbEnd > 0) andalso (al_at(Src, al_wrap((SbEnd - 1))) =:= 10)) of
        true -> al_wrap((SbEnd - 1));
        false -> SbEnd
    end,
    M = xaf_ind_scan_loop(Src, Start, N, SbEnd, #{}),
    case (M =:= err) of
        true -> err;
        false -> case (al_len(M) =:= 0) of
            true -> nil;
            false -> Out = xaf_ind_apply_loop(Src, SbEnd, N, M, nil, [al_sub(Src, 0, SbEnd)]),
            case (Out =:= Src) of
                true -> nil;
                false -> case al_truthy(xaf_ind_same_forms_p(Src, Out)) of
                    true -> Out;
                    false -> drift
                end
            end
        end
    end.

%% Check whether every top-level item and comment gap in already-parsed `items` already conforms to structural indentation.
% local
% -spec xaf_ind_items_clean_p(string(), integer(), integer(), list(list())) -> boolean().
xaf_ind_items_clean_p(Src, Pos, N, Items) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> al_null(xaf_ind_gap_edits(Src, Pos, N, 0, 0, nil));
        false ->
            Nd = xaf_item_node(al_car(Items)),
            case ((not al_null(xaf_ind_gap_edits(Src, Pos, xaf_node_start(Nd), 0, 0, nil))) orelse
                (not al_null(xaf_ind_top_edits(Src, Nd)))) of
                true -> nil;
                false -> xaf_ind_items_clean_p(Src, xaf_node_end(Nd), N, al_cdr(Items))
            end
    end.

%% Full two-phase fallback: canonicalize structural indentation, then flatten the normalized text.
% local
% -spec xaf_format_source_slow(string(), list()) -> any().
xaf_format_source_slow(Src, Flags) ->
    Norm = xaf_indent_normalize(Src),
    case (Norm =:= drift) of
        true -> {values, nil, "internal error: indentation normalization would change the program (scanner/reader disagreement)", nil};
        false -> case ((Norm =:= nil orelse Norm =:= []) orelse (Norm =:= err)) of
            true -> xaf_format_flatten(Src, Flags);
            false -> {values, Ok, Chg, Out} = xaf_format_flatten(Norm, Flags),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, Ok, Chg, Out};
                false -> {values, true, (not (Src =:= Out)), Out}
            end
        end
    end.

%% Single-parse fast path for small or `--fold-macros` inputs: check indentation on the parsed CST before formatting.
% local
% -spec xaf_format_source_small(string(), list()) -> any().
xaf_format_source_small(Src, Flags) ->
    N = al_len(Src),
    SbEnd = xaf_shebang_end(Src),
    Start = case ((SbEnd > 0) andalso (al_at(Src, al_wrap((SbEnd - 1))) =:= 10)) of
        true -> al_wrap((SbEnd - 1));
        false -> SbEnd
    end,
    Res = begin
        % with-arena
        {values, Ok, Items, Trail} = xaf_parse_cst(Src),
        case (Ok =:= nil orelse Ok =:= []) of
            true -> al_vec(['parse-err', Items, nil]);
            false -> case (not al_truthy(xaf_ind_items_clean_p(Src, Start, N, Items))) of
                true -> al_vec(['ind-dirty', nil, nil]);
                false -> {values, Fok, Chg, Out} = xaf_format_parsed(Src, Flags, Items, Trail),
                al_vec([Fok, Chg, Out])
            end
        end
    end,
    case (al_at(Res, 0) =:= 'ind-dirty') of
        true -> xaf_format_source_slow(Src, Flags);
        false -> case (al_at(Res, 0) =:= 'parse-err') of
            true -> Ref = xaf_ref_parse(Src),
            case al_truthy(al_car(Ref)) of
                true -> {values, nil, ("internal reader disagreement (parse-lisp accepts this source): " ++ al_at(Res, 1)), nil};
                false -> {values, nil, al_cdr(Ref), nil}
            end;
            false -> case (al_truthy(al_at(Res, 0)) andalso al_truthy(al_at(Res, 1))) of
                true -> xaf_stabilize_out(Src, al_at(Res, 2), Flags, 3);
                false -> {values, al_at(Res, 0), al_at(Res, 1), al_at(Res, 2)}
            end
        end
    end.

%% Public formatting pipeline: fuse structural indentation checks with the single streaming/full CST pass on clean inputs,
%% falling back to full two-phase indent normalization + flattening whenever any indentation or flattening edit triggers.
% -spec xaf_format_source(string(), list()) -> any().
xaf_format_source(Src, Flags) ->
    N = al_len(Src),
    case (al_truthy(al_vec_get_or(Flags, 4, nil)) orelse (N =< 4096)) of
        true -> xaf_format_source_small(Src, Flags);
        false ->
            SbEnd = xaf_shebang_end(Src),
            Start = case ((SbEnd > 0) andalso (al_at(Src, al_wrap((SbEnd - 1))) =:= 10)) of
                true -> al_wrap((SbEnd - 1));
                false -> SbEnd
            end,
            {values, Pst, Decls, Ldefs, HasUq0} = xaf_stream_prescan(Src, SbEnd, N, nil, #{}, nil),
            case (Pst =:= fallback) of
                true -> xaf_format_source_small(Src, Flags);
                false -> case (Pst =:= err) of
                    true -> xaf_format_source_slow(Src, Flags);
                    false -> HasUq = case HasUq0 of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xaf_items_have_uq_or_imp_loop(Decls, nil)
                    end,
                    InitB00 = al_put(#{}, "__xaf_src__", Src),
                    InitB0 = case al_truthy(HasUq) of
                        true -> al_put(InitB00, "__xaf_uq_file__", true);
                        false -> InitB00
                    end,
                    InitB = case (al_len(Ldefs) > 0) of
                        true -> al_put(InitB0, "__xaf_ldef_set__", Ldefs);
                        false -> InitB0
                    end,
                    {values, B0, _Mm, _Me} = xaf_collect_macros_with_mods(Decls, InitB),
                    Res = xaf_stream_check_loop(Src, Start, N, SbEnd, B0, Flags, true),
                    case (Res =:= clean) of
                        true -> {values, true, nil, Src};
                        false -> xaf_format_source_slow(Src, Flags)
                    end
                end
            end
    end.

%% Flattening pipeline: use per-form arena streaming on large standard-mode inputs, falling back to full-file CST emit on edits or `try-parse-lisp` on parse errors.
% local
% -spec xaf_format_flatten(string(), list()) -> any().
xaf_format_flatten(Src, Flags) ->
    N = al_len(Src),
    case (al_truthy(al_vec_get_or(Flags, 4, nil)) orelse (N =< 4096)) of
        true -> xaf_format_full(Src, Flags);
        false ->
            SbEnd = xaf_shebang_end(Src),
            Start = case ((SbEnd > 0) andalso (al_at(Src, al_wrap((SbEnd - 1))) =:= 10)) of
                true -> al_wrap((SbEnd - 1));
                false -> SbEnd
            end,
            {values, Pst, Decls, Ldefs, HasUq0} = xaf_stream_prescan(Src, SbEnd, N, nil, #{}, nil),
            case (Pst =:= err) of
                true -> xaf_format_full(Src, Flags);
                false -> case (Pst =:= fallback) of
                    true -> xaf_format_full(Src, Flags);
                    false -> HasUq = case HasUq0 of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xaf_items_have_uq_or_imp_loop(Decls, nil)
                    end,
                    InitB00 = al_put(#{}, "__xaf_src__", Src),
                    InitB0 = case al_truthy(HasUq) of
                        true -> al_put(InitB00, "__xaf_uq_file__", true);
                        false -> InitB00
                    end,
                    InitB = case (al_len(Ldefs) > 0) of
                        true -> al_put(InitB0, "__xaf_ldef_set__", Ldefs);
                        false -> InitB0
                    end,
                    {values, B0, _Mm, _Me} = xaf_collect_macros_with_mods(Decls, InitB),
                    Res = xaf_stream_check_loop(Src, Start, N, SbEnd, B0, Flags, nil),
                    case (Res =:= clean) of
                        true -> {values, true, nil, Src};
                        false -> xaf_format_full(Src, Flags)
                    end
                end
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

al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    case K >= 0 andalso K < Len of
        true -> lists:nth(K + 1, L);
        false -> D
    end;
al_vec_get_or(_, _, _) -> erlang:error(badarg).

al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);
al_try_parse_lisp(_) -> erlang:error(badarg).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

