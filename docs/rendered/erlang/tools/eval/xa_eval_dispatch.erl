% [Alien pure view (erlang) | 21 fns, 0 structs | 7 effectful]
% effects: sys-exec=1, xa-jit-call=1, spawn=1, pmap=1, io=5
-module(alien_mod).
-export([xae_dispatch_pure_2/3, xae_dispatch_pure_1/3, xae_unwrap_guard_mv/1, xae_dispatch_leaf/3, xae_dispatch_builtin/3, xae_reg_builtins/2, xae_make_env_ex/1, xae_del_syms/2, xae_make_pure_env/0, xae_make_env/0, xae_make_env_ct/0, xae_strip_trailing_nl/1, xae_try_run_ex/2, xae_try_run/2, xae_try_call/3, xae_try_parse_args/1]).

%% Finish pure dispatch with scalar floats, persistent vectors, aliases, and foreign-operation diagnostics.
% local
xae_dispatch_pure_tail(Bname, ArgVals, Genv) ->
    case Bname of
        f64 -> xae_b_f64(ArgVals, Genv);
        'f64->int' -> xae_b_f64_to_int(ArgVals, Genv);
        'f64->str' -> xae_b_f64_to_str(ArgVals, Genv);
        f64p -> xae_b_f64p(ArgVals, Genv);
        'f64+' -> xae_b_f64_add(ArgVals, Genv);
        'f64-' -> xae_b_f64_sub(ArgVals, Genv);
        'f64*' -> xae_b_f64_mul(ArgVals, Genv);
        'f64/' -> xae_b_f64_div(ArgVals, Genv);
        f64sqrt -> xae_b_f64sqrt(ArgVals, Genv);
        'f64-floor' -> xae_b_f64_floor(ArgVals, Genv);
        'f64-ceil' -> xae_b_f64_ceil(ArgVals, Genv);
        'f64-trunc' -> xae_b_f64_trunc(ArgVals, Genv);
        'f64-fma' -> xae_b_f64_fma(ArgVals, Genv);
        'f32-fma' -> xae_b_f32_fma(ArgVals, Genv);
        'f16-bits->f32' -> xae_b_f16_widen(ArgVals, Genv);
        'f32->f16-bits' -> xae_b_f16_narrow(ArgVals, Genv);
        'f64<' -> xae_b_f64_lt(ArgVals, Genv);
        'f64>' -> xae_b_f64_gt(ArgVals, Genv);
        'f64=' -> xae_b_f64_eq(ArgVals, Genv);
        'pvec-empty' -> xae_b_pvec_empty(ArgVals, Genv);
        pvecp -> xae_b_pvecp(ArgVals, Genv);
        'pvec-len' -> xae_b_pvec_len(ArgVals, Genv);
        'pvec-ref' -> xae_b_pvec_ref(ArgVals, Genv);
        'pvec-set' -> xae_b_pvec_set(ArgVals, Genv);
        'pvec-push' -> xae_b_pvec_push(ArgVals, Genv);
        'xa-pvec-ok-p' -> xae_b_xa_pvec_ok_p(ArgVals, Genv);
        'xa-pvec-len' -> xae_b_xa_pvec_len(ArgVals, Genv);
        'xa-pvec-ref' -> xae_b_xa_pvec_ref(ArgVals, Genv);
        map -> xae_b_map(ArgVals, Genv);
        len -> xae_b_len(ArgVals, Genv);
        at -> xae_b_at(ArgVals, Genv);
        put -> xae_b_put(ArgVals, Genv);
        str -> xae_b_str(ArgVals, Genv);
        sym -> xae_b_sym(ArgVals, Genv);
        int -> xae_b_int(ArgVals, Genv);
        cat -> xae_b_string_append(ArgVals, Genv);
        sub -> xae_b_substring(ArgVals, Genv);
        byte -> xae_b_byte(ArgVals, Genv);
        get -> xae_b_map_get(ArgVals, Genv);
        has -> xae_b_map_has(ArgVals, Genv);
        del -> xae_b_map_del(ArgVals, Genv);
        'map-get-or' -> xae_b_map_get_or(ArgVals, Genv);
        'get-or' -> xae_b_map_get_or(ArgVals, Genv);
        'vec-get-or' -> xae_b_vec_get_or(ArgVals, Genv);
        'pvec-get-or' -> xae_b_pvec_get_or(ArgVals, Genv);
        'list-head-or' -> xae_b_list_head_or(ArgVals, Genv);
        'try-parse-lisp' -> xae_b_try_parse_lisp(ArgVals, Genv);
        'xa-std-parse-lisp-try' -> xae_b_xa_std_parse_lisp_try(ArgVals, Genv);
        futurep -> xae_b_futurep(ArgVals, Genv);
        AlCase_1 when AlCase_1 =:= 'vec-append'; AlCase_1 =:= 'vec-push'; AlCase_1 =:= 'vec-sub'; AlCase_1 =:= 'vec-take'; AlCase_1 =:= 'vec-drop'; AlCase_1 =:= 'vec-tail' -> xae_t21_dispatch(Bname, ArgVals, Genv);
        'ffi-null-ptr' -> xae_arity0(ArgVals, "ffi-null-ptr"),
        0;
        'ffi-ptr-null?' -> P = xae_expect_int(xae_arity1(ArgVals, "ffi-ptr-null?"), "ffi-ptr-null?"),
        (P == 0);
        AlCase_2 when AlCase_2 =:= 'ffi-ptr-add'; AlCase_2 =:= 'ffi-read-bytes'; AlCase_2 =:= 'ffi-write-bytes'; AlCase_2 =:= 'ffi-read-str'; AlCase_2 =:= 'ffi-read-cstr'; AlCase_2 =:= 'ffi-read-i64'; AlCase_2 =:= 'ffi-read-i64-fx'; AlCase_2 =:= 'ffi-write-i64'; AlCase_2 =:= 'ffi-read-i32'; AlCase_2 =:= 'ffi-read-u32'; AlCase_2 =:= 'ffi-write-i32'; AlCase_2 =:= 'ffi-read-f64'; AlCase_2 =:= 'ffi-write-f64'; AlCase_2 =:= 'ffi-read-f32'; AlCase_2 =:= 'ffi-write-f32'; AlCase_2 =:= 'ffi-read-u32-be'; AlCase_2 =:= 'ffi-write-u32-be'; AlCase_2 =:= 'ffi-read-u64-be'; AlCase_2 =:= 'ffi-write-u64-be'; AlCase_2 =:= 'ffi-find-json-special'; AlCase_2 =:= 'ffi-skip-json-ws'; AlCase_2 =:= 'ffi-read-u8'; AlCase_2 =:= 'ffi-write-u8'; AlCase_2 =:= 'ffi-memcpy'; AlCase_2 =:= 'ffi-memset'; AlCase_2 =:= 'ffi-span-eq'; AlCase_2 =:= 'ffi-memeq'; AlCase_2 =:= 'ffi-copy-at'; AlCase_2 =:= 'ffi-scan-copy-json-str'; AlCase_2 =:= 'ffi-parse-i64-to'; AlCase_2 =:= 'ffi-parse-f64-to'; AlCase_2 =:= 'ffi-read-leb128-to'; AlCase_2 =:= 'ffi-read-zigzag-to'; AlCase_2 =:= 'ffi-read-zigzag-array'; AlCase_2 =:= 'ffi-write-leb128'; AlCase_2 =:= 'ffi-write-zigzag'; AlCase_2 =:= 'ffi-write-zigzag-from'; AlCase_2 =:= 'ffi-write-zigzag-array'; AlCase_2 =:= 'ffi-write-i64-dec'; AlCase_2 =:= 'ffi-read-f64-vec'; AlCase_2 =:= 'ffi-read-f64-vec-into!'; AlCase_2 =:= 'ffi-write-f64-vec'; AlCase_2 =:= 'ffi-read-i64-vec'; AlCase_2 =:= 'ffi-write-i64-vec'; AlCase_2 =:= 'ffi-f64-dot-ptr'; AlCase_2 =:= 'ffi-f64-dot-norm-ptr'; AlCase_2 =:= 'ffi-alloc-buf'; AlCase_2 =:= 'ffi-free-buf'; AlCase_2 =:= 'ffi-state-get'; AlCase_2 =:= 'ffi-state-set'; AlCase_2 =:= 'ffi-secret-alloc'; AlCase_2 =:= 'ffi-zeroize!'; AlCase_2 =:= 'secret-slot-from-ffi'; AlCase_2 =:= 'ffi-aes128-gcm-seal'; AlCase_2 =:= 'ffi-aes128-gcm-open'; AlCase_2 =:= 'ffi-aes256-gcm-seal'; AlCase_2 =:= 'ffi-aes256-gcm-open'; AlCase_2 =:= 'ffi-chacha20-poly1305-seal'; AlCase_2 =:= 'ffi-chacha20-poly1305-open'; AlCase_2 =:= 'ffi-sha256'; AlCase_2 =:= 'ffi-hmac-sha256' -> xae_raise(("FFI error: cannot execute foreign memory builtin '" ++ al_str(Bname) ++ "' in alien-eval interpreter (compile with --out-obj)"));
        AlCase_3 when AlCase_3 =:= 'sys-fd-read-ptr'; AlCase_3 =:= 'sys-fd-read-exact-ptr'; AlCase_3 =:= 'sys-fd-write-ptr'; AlCase_3 =:= 'sys-fd-read-bytes'; AlCase_3 =:= 'sys-fd-write-bytes' -> xae_raise(("IO error: cannot execute raw-fd I/O builtin '" ++ al_str(Bname) ++ "' in alien-eval interpreter (compile with --out-obj)"));
        _ -> xae_dispatch_word(Bname, ArgVals, Genv)
    end.

%% Dispatch fixnum, byte, slice, map, and packed vector operations before the remaining pure builtins.
xae_dispatch_pure_2(Bname, ArgVals, Genv) ->
    case Bname of
        'fx+' -> xae_b_fx_add(ArgVals, Genv);
        'fx-' -> xae_b_fx_sub(ArgVals, Genv);
        'fx*' -> xae_b_fx_mul(ArgVals, Genv);
        'fx/' -> xae_b_fx_div(ArgVals, Genv);
        fxmod -> xae_b_fx_mod(ArgVals, Genv);
        'fx<' -> xae_b_fx_lt(ArgVals, Genv);
        'fx>' -> xae_b_fx_gt(ArgVals, Genv);
        'fx<=' -> xae_b_fx_le(ArgVals, Genv);
        'fx>=' -> xae_b_fx_ge(ArgVals, Genv);
        'fx=' -> xae_b_fx_eq(ArgVals, Genv);
        fxand -> xae_b_fxand(ArgVals, Genv);
        fxor -> xae_b_fxor(ArgVals, Genv);
        fxxor -> xae_b_fxxor(ArgVals, Genv);
        fxshl -> xae_b_fxshl(ArgVals, Genv);
        fxshr -> xae_b_fxshr(ArgVals, Genv);
        'bytes-skip-ws' -> xae_b_bytes_skip_ws(ArgVals, Genv);
        'bytes-scan-atom' -> xae_b_bytes_scan_atom(ArgVals, Genv);
        'bytes-find-byte' -> xae_b_bytes_find_byte(ArgVals, Genv);
        'bytes-find-non-ascii' -> xae_b_bytes_find_non_ascii(ArgVals, Genv);
        'bytes-find-html-special' -> xae_b_bytes_find_html_special(ArgVals, Genv);
        'bytes-find-byte-in' -> xae_b_bounded_scan(ArgVals, "bytes-find-byte-in", find);
        'bytes-find-json-special' -> xae_b_bounded_scan(ArgVals, "bytes-find-json-special", special);
        'bytes-skip-json-ws' -> xae_b_bounded_scan(ArgVals, "bytes-skip-json-ws", ws);
        'bytes-span-eq' -> xae_b_string_eq_at(ArgVals, Genv);
        'strbuf-new' -> xae_b_strbuf_new(ArgVals, Genv);
        strbufp -> xae_b_strbufp(ArgVals, Genv);
        'strbuf-len' -> xae_b_strbuf_len(ArgVals, Genv);
        'strbuf-push-byte!' -> xae_b_strbuf_push_byte(ArgVals, Genv);
        'strbuf-push-str!' -> xae_b_strbuf_push_str(ArgVals, Genv);
        'strbuf-push-slice!' -> xae_b_strbuf_push_slice(ArgVals, Genv);
        'strbuf-push-backref!' -> xae_b_strbuf_push_backref(ArgVals, Genv);
        'strbuf-push-i64!' -> xae_b_strbuf_push_i64(ArgVals, Genv);
        'strbuf-to-str' -> xae_b_strbuf_to_str(ArgVals, Genv);
        'strbuf-clear!' -> xae_b_strbuf_clear(ArgVals, Genv);
        'bytes-i64-at' -> xae_b_bytes_i64_at(ArgVals, Genv);
        slice -> xae_b_slice(ArgVals, Genv);
        slicep -> xae_b_slicep(ArgVals, Genv);
        'slice-len' -> xae_b_slice_len(ArgVals, Genv);
        'slice-ref' -> xae_b_slice_ref(ArgVals, Genv);
        'slice-to-string' -> xae_b_slice_to_string(ArgVals, Genv);
        'slice-to-symbol' -> xae_b_slice_to_symbol(ArgVals, Genv);
        'slice-eq' -> xae_b_slice_eq(ArgVals, Genv);
        'map-from-pairs' -> xae_b_map_from_pairs(ArgVals, Genv);
        'map-merge' -> xae_b_map_merge(ArgVals, Genv);
        'f64-vec-from-list' -> xae_b_f64_vec_from_list(ArgVals, Genv);
        'f64-vec-len' -> xae_b_f64_vec_len(ArgVals, Genv);
        'f64-vec-ref' -> xae_b_f64_vec_ref(ArgVals, Genv);
        'f64-vec-set' -> xae_b_f64_vec_set(ArgVals, Genv);
        'f64-vec-dot' -> xae_b_f64_vec_dot(ArgVals, Genv);
        'f64-vec-add' -> xae_b_f64_vec_add(ArgVals, Genv);
        'f64-vec-mul' -> xae_b_f64_vec_mul(ArgVals, Genv);
        'f64-vec-scale' -> xae_b_f64_vec_scale(ArgVals, Genv);
        'f64-vec-sum' -> xae_b_f64_vec_sum(ArgVals, Genv);
        'f64-vecp' -> xae_b_f64_vecp(ArgVals, Genv);
        'f64-vec-axpy' -> xae_b_f64_vec_axpy(ArgVals, Genv);
        'i64-vec-make' -> xae_b_i64_vec_make(ArgVals, Genv);
        'i64-vec-from-list' -> xae_b_i64_vec_from_list(ArgVals, Genv);
        'i64-vec-len' -> xae_b_i64_vec_len(ArgVals, Genv);
        'i64-vec-ref' -> xae_b_i64_vec_ref(ArgVals, Genv);
        'i64-vec-set' -> xae_b_i64_vec_set(ArgVals, Genv);
        'i64-vec-sum' -> xae_b_i64_vec_sum(ArgVals, Genv);
        'i64-vecp' -> xae_b_i64_vecp(ArgVals, Genv);
        'f32-vec-make' -> xae_b_f32_vec_make(ArgVals, Genv);
        'f32-vec-from-list' -> xae_b_f32_vec_from_list(ArgVals, Genv);
        'f32-vecp' -> xae_b_f32_vecp(ArgVals, Genv);
        'f32-vec-len' -> xae_b_f32_vec_len(ArgVals, Genv);
        'f32-vec-ref' -> xae_b_f32_vec_ref(ArgVals, Genv);
        'f32-vec-set' -> xae_b_f32_vec_set(ArgVals, Genv);
        'f32-vec-dot' -> xae_b_f32_vec_dot(ArgVals, Genv);
        'f32-vec-add' -> xae_b_f32_vec_add(ArgVals, Genv);
        'f32-vec-scale' -> xae_b_f32_vec_scale(ArgVals, Genv);
        'f32-vec-sum' -> xae_b_f32_vec_sum(ArgVals, Genv);
        'i32-vec-make' -> xae_b_i32_vec_make(ArgVals, Genv);
        'i32-vec-from-list' -> xae_b_i32_vec_from_list(ArgVals, Genv);
        'i32-vecp' -> xae_b_i32_vecp(ArgVals, Genv);
        'i32-vec-len' -> xae_b_i32_vec_len(ArgVals, Genv);
        'i32-vec-ref' -> xae_b_i32_vec_ref(ArgVals, Genv);
        'i32-vec-set' -> xae_b_i32_vec_set(ArgVals, Genv);
        'i32-vec-add' -> xae_b_i32_vec_add(ArgVals, Genv);
        'i32-vec-dot' -> xae_b_i32_vec_dot(ArgVals, Genv);
        'i32-vec-sum' -> xae_b_i32_vec_sum(ArgVals, Genv);
        'u8-vec-make' -> xae_b_u8_vec_make(ArgVals, Genv);
        'u8-vec-from-list' -> xae_b_u8_vec_from_list(ArgVals, Genv);
        'u8-vecp' -> xae_b_u8_vecp(ArgVals, Genv);
        'u8-vec-len' -> xae_b_u8_vec_len(ArgVals, Genv);
        'u8-vec-ref' -> xae_b_u8_vec_ref(ArgVals, Genv);
        'u8-vec-set' -> xae_b_u8_vec_set(ArgVals, Genv);
        'u8-vec-copy-str' -> xae_b_u8_vec_copy_str(ArgVals, Genv);
        'u8-vec-copy-str-2d' -> xae_b_u8_vec_copy_str_2d(ArgVals, Genv);
        'u8-vec-blit-2d' -> xae_b_u8_vec_blit_2d(ArgVals, Genv);
        'u8-vec-find' -> xae_b_u8_vec_find(ArgVals, Genv);
        'u8-vec-sum' -> xae_b_u8_vec_sum(ArgVals, Genv);
        _ -> xae_dispatch_pure_tail(Bname, ArgVals, Genv)
    end.

%% First-stage pure builtin case dispatcher covering pairs, arithmetic, strings, vecs, maps, bytes, and formatting.
xae_dispatch_pure_1(Bname, ArgVals, Genv) ->
    case Bname of
        cons -> xae_b_cons(ArgVals, Genv);
        car -> xae_b_car(ArgVals, Genv);
        cdr -> xae_b_cdr(ArgVals, Genv);
        cadr -> xae_b_cadr(ArgVals, Genv);
        cddr -> xae_b_cddr(ArgVals, Genv);
        caar -> xae_b_caar(ArgVals, Genv);
        cdar -> xae_b_cdar(ArgVals, Genv);
        list -> xae_b_list(ArgVals, Genv);
        null -> xae_b_null(ArgVals, Genv);
        'not' -> xae_b_not(ArgVals, Genv);
        pairp -> xae_b_pairp(ArgVals, Genv);
        symbolp -> xae_b_symbolp(ArgVals, Genv);
        stringp -> xae_b_stringp(ArgVals, Genv);
        AlCase_1 when AlCase_1 =:= numberp; AlCase_1 =:= integerp -> xae_b_numberp(ArgVals, Genv);
        fixnump -> xae_b_fixnump(ArgVals, Genv);
        functionp -> xae_b_functionp(ArgVals, Genv);
        eq -> xae_b_eq(ArgVals, Genv);
        equal -> xae_b_equal(ArgVals, Genv);
        append -> xae_b_append(ArgVals, Genv);
        reverse -> xae_b_reverse(ArgVals, Genv);
        length -> xae_b_length(ArgVals, Genv);
        nth -> xae_b_nth(ArgVals, Genv);
        elt -> xae_b_elt(ArgVals, Genv);
        assoc -> xae_b_assoc(ArgVals, Genv);
        member -> xae_b_member(ArgVals, Genv);
        '+' -> xae_b_add(ArgVals, Genv);
        '-' -> xae_b_sub(ArgVals, Genv);
        '*' -> xae_b_mul(ArgVals, Genv);
        '/' -> xae_b_div(ArgVals, Genv);
        mod -> xae_b_mod(ArgVals, Genv);
        '<' -> xae_b_lt(ArgVals, Genv);
        '>' -> xae_b_gt(ArgVals, Genv);
        '<=' -> xae_b_le(ArgVals, Genv);
        '>=' -> xae_b_ge(ArgVals, Genv);
        '=' -> xae_b_num_eq(ArgVals, Genv);
        'string-length' -> xae_b_string_length(ArgVals, Genv);
        'string-ref' -> xae_b_string_ref(ArgVals, Genv);
        substring -> xae_b_substring(ArgVals, Genv);
        'string-append' -> xae_b_string_append(ArgVals, Genv);
        'string-downcase' -> xae_b_string_downcase(ArgVals, Genv);
        sha256 -> xae_b_sha256(ArgVals, Genv);
        'hmac-sha256' -> xae_b_hmac_sha256(ArgVals, Genv);
        'bytes-sha256-slice' -> xae_b_bytes_sha256_slice(ArgVals, Genv);
        'char-code' -> xae_b_char_code(ArgVals, Genv);
        'string-to-symbol' -> xae_b_string_to_symbol(ArgVals, Genv);
        'symbol-to-string' -> xae_b_symbol_to_string(ArgVals, Genv);
        'string-to-number' -> xae_b_string_to_number(ArgVals, Genv);
        'number-to-string' -> xae_b_number_to_string(ArgVals, Genv);
        'format-sexp' -> xae_b_format_sexp(ArgVals, Genv);
        'format-program' -> xae_b_format_program(ArgVals, Genv);
        'parse-lisp' -> xae_b_parse_lisp(ArgVals, Genv);
        error -> xae_b_error(ArgVals, Genv);
        vec -> xae_b_vec(ArgVals, Genv);
        'vec-ref' -> xae_b_vec_ref(ArgVals, Genv);
        'vec-set' -> xae_b_vec_set(ArgVals, Genv);
        'vec-len' -> xae_b_vec_len(ArgVals, Genv);
        vecp -> xae_b_vecp(ArgVals, Genv);
        'plain-vec-p' -> xae_plain_vec_p(al_car(ArgVals));
        'raw-f64-struct-p' -> V = al_car(ArgVals),
        Nf = al_car(al_cdr(ArgVals)),
        Tag = al_nth(2, ArgVals),
        case al_truthy(xae_raw_struct_p(V)) of
            true ->
                case (xae_raw_struct_rkind(V) =:= 'raw-f64') of
                    true ->
                        begin
                            Iv = xae_raw_struct_inner(V),
                            ((al_len(Iv) =:= al_wrap((Nf + 1))) andalso (al_at(Iv, 0) =:= Tag))
                        end;
                    false -> nil
                end;
            false -> nil
        end;
        'raw-i64-struct-p' -> V_1 = al_car(ArgVals),
        Nf_1 = al_car(al_cdr(ArgVals)),
        Tag_1 = al_nth(2, ArgVals),
        case al_truthy(xae_raw_struct_p(V_1)) of
            true ->
                case (xae_raw_struct_rkind(V_1) =:= 'raw-i64') of
                    true ->
                        begin
                            Iv_1 = xae_raw_struct_inner(V_1),
                            ((al_len(Iv_1) =:= al_wrap((Nf_1 + 1))) andalso (al_at(Iv_1, 0) =:= Tag_1))
                        end;
                    false -> nil
                end;
            false -> nil
        end;
        'make-map' -> xae_b_make_map(ArgVals, Genv);
        'map-get' -> xae_b_map_get(ArgVals, Genv);
        'map-put' -> xae_b_map_put(ArgVals, Genv);
        'map-del' -> xae_b_map_del(ArgVals, Genv);
        'map-has' -> xae_b_map_has(ArgVals, Genv);
        'map-len' -> xae_b_map_len(ArgVals, Genv);
        'map-keys' -> xae_b_map_keys(ArgVals, Genv);
        mapp -> xae_b_mapp(ArgVals, Genv);
        'bytes-byte' -> xae_b_bytes_byte(ArgVals, Genv);
        'bytes-u32' -> xae_b_bytes_u32(ArgVals, Genv);
        'bytes-u64' -> xae_b_bytes_u64(ArgVals, Genv);
        'bytes-concat' -> xae_b_bytes_concat(ArgVals, Genv);
        'bytes-patch-u32' -> xae_b_bytes_patch_u32(ArgVals, Genv);
        'bytes-u32-at' -> xae_b_bytes_u32_at(ArgVals, Genv);
        'bytes-u64-at' -> xae_b_bytes_u64_at(ArgVals, Genv);
        'char-code-at' -> xae_b_char_code_at(ArgVals, Genv);
        'string-eq-at' -> xae_b_string_eq_at(ArgVals, Genv);
        'string-find' -> xae_b_string_find(ArgVals, Genv);
        'string-join' -> xae_b_string_join(ArgVals, Genv);
        pidp -> xae_b_pidp(ArgVals, Genv);
        _ -> xae_dispatch_pure_2(Bname, ArgVals, Genv)
    end.

%% Unwraps a host-guarded leaf builtin result #(ok #(xae-ok-sentinel v ng)) or unwinds evaluator/host errors cleanly.
xae_unwrap_guard_mv(Tr) ->
    case ((is_tuple(Tr) andalso element(1, Tr) =:= al_vec) andalso (al_at(Tr, 0) =:= ok)) of
        true ->
            Res = al_at(Tr, 1),
            case ((is_tuple(Res) andalso element(1, Res) =:= al_vec) andalso
                (al_len(Res) =:= 3) andalso
                (al_at(Res, 0) =:= 'xae-ok-sentinel')) of
                true -> {values, al_at(Res, 1), al_at(Res, 2)};
                false -> throw({al_return, Res})
            end;
        false -> xae_raise_nonl(al_at(Tr, 1))
    end.

%% Dispatches leaf effectful and host-throwing builtins returning (values result new-genv) for guarded execution.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_dispatch_leaf(Bname, ArgVals, Genv) ->
    case Bname of
        'read-file' -> {values, xae_b_read_file(ArgVals, Genv), Genv};
        'mmap-file' -> {values, xae_b_read_file(ArgVals, Genv), Genv};
        'write-file' -> {values, xae_b_write_file(ArgVals, Genv), Genv};
        'write-stdout' -> {values, xae_b_write_stdout(ArgVals, Genv), Genv};
        'append-file' -> {values, xae_b_append_file(ArgVals, Genv), Genv};
        'read-line' -> {values, xae_b_read_line(ArgVals, Genv), Genv};
        'bytes-write-file' -> {values, xae_b_bytes_write_file(ArgVals, Genv), Genv};
        spawn -> {values, xae_b_spawn(ArgVals, Genv), Genv};
        'make-pid' -> {values, xae_b_make_pid(ArgVals, Genv), Genv};
        send -> {values, xae_b_send(ArgVals, Genv), Genv};
        recv -> xae_b_recv(ArgVals, Genv);
        'recv-timeout' -> xae_b_recv_timeout(ArgVals, Genv);
        monitor -> {values, xae_b_monitor(ArgVals, Genv), Genv};
        'node-listen' -> xae_b_node_listen(ArgVals, Genv);
        'node-connect' -> xae_b_node_connect(ArgVals, Genv);
        'sys-stat' -> {values, xae_b_sys_stat(ArgVals, Genv), Genv};
        'sys-lstat' -> {values, xae_b_sys_lstat(ArgVals, Genv), Genv};
        'sys-readlink' -> {values, xae_b_sys_readlink(ArgVals, Genv), Genv};
        'sys-getcwd' -> {values, xae_b_sys_getcwd(ArgVals, Genv), Genv};
        'sys-mkdir' -> {values, xae_b_sys_mkdir(ArgVals, Genv), Genv};
        'sys-rename' -> {values, xae_b_sys_rename(ArgVals, Genv), Genv};
        'sys-unlink' -> {values, xae_b_sys_unlink(ArgVals, Genv), Genv};
        'sys-readdir' -> {values, xae_b_sys_readdir(ArgVals, Genv), Genv};
        'sys-exec' -> {values, xae_b_sys_exec(ArgVals, Genv), Genv};
        'proc-spawn' -> {values, xae_b_proc_spawn(ArgVals, Genv), Genv};
        'proc-write' -> {values, xae_b_proc_write(ArgVals, Genv), Genv};
        'proc-read-line' -> {values, xae_b_proc_read_line(ArgVals, Genv), Genv};
        'proc-wait' -> {values, xae_b_proc_wait(ArgVals, Genv), Genv};
        _ -> {values, xae_dispatch_pure_1(Bname, ArgVals, Genv), Genv}
    end.

%% Preserve native builder errors, translating the host representation of interpreter-only wrapper values.
% local
% !caps: !try
% -spec xae_dispatch_strbuf(atom(), list(any()), any()) -> any().
xae_dispatch_strbuf(Bname, Args, Genv) ->
    R = al_try(fun() -> try
        al_vec(['xae-ok-sentinel', xae_dispatch_pure_1(Bname, Args, Genv), Genv])
    catch
        throw:{al_return, AlRv_1} -> AlRv_1
    end end),
    Prefix = "strbuf: expected builder, got ",
    case ((al_at(R, 0) =:= err) andalso al_truthy(xae_str_pfx_p(al_at(R, 1), Prefix))) of
        true -> xae_raise_nonl((Prefix ++ xae_type_name(al_car(Args)) ++ "\n"));
        false -> xae_unwrap_guard_mv(R)
    end.

%% Top-level builtin dispatcher guarding leaf effectful and host-throwing builtins with xa-try while keeping recursion
%% unclamped. An effectful builtin first checks the running function's capability context (`xae-caps-check`).
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_dispatch_builtin(Bname, ArgVals, Genv) ->
    xae_caps_check(Bname, ArgVals, Genv),
    xae_dispatch_builtin_go(Bname, ArgVals, Genv).

%% Builtin dispatch proper, after the capability check.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_dispatch_builtin_go(Bname, ArgVals, Genv) ->
    case Bname of
        funcall -> xae_b_funcall(ArgVals, Genv);
        apply -> xae_b_apply(ArgVals, Genv);
        'cli-args' -> {values, xae_b_cli_args(ArgVals, Genv), Genv};
        print -> {values, xae_b_print(ArgVals, Genv), Genv};
        'print-err' -> {values, xae_b_print_err(ArgVals, Genv), Genv};
        self -> {values, xae_b_self(ArgVals, Genv), Genv};
        'sys-argv' -> {values, xae_b_sys_argv(ArgVals, Genv), Genv};
        'sys-time-ns' -> {values, xae_b_sys_time_ns(ArgVals, Genv), Genv};
        'sys-wall-seconds' -> {values, xae_b_sys_wall_seconds(ArgVals, Genv), Genv};
        'xa-jit-call' -> {values, xae_b_xa_jit_call(ArgVals, Genv), case (al_at(Genv, 17) =:= 'plain-maps') of
    true -> al_put(Genv, 17, nil);
    false -> Genv
end};
        pmap -> xae_b_pmap(ArgVals, Genv);
        'xa-try' -> {values, V, Ng} = xae_b_xa_try(ArgVals, Genv),
        {values, V, xae_genv_with_caps(Ng, xae_genv_caps(Genv))};
        'pmap-vec' -> xae_b_pmap_vec(ArgVals, Genv);
        pfold -> xae_b_pfold(ArgVals, Genv);
        'map-fold' -> xae_b_map_fold(ArgVals, Genv);
        force -> xae_b_force(ArgVals, Genv);
        AlCase_1 when AlCase_1 =:= 'strbuf-new'; AlCase_1 =:= 'strbuf-len'; AlCase_1 =:= 'strbuf-push-byte!'; AlCase_1 =:= 'strbuf-push-str!'; AlCase_1 =:= 'strbuf-push-slice!'; AlCase_1 =:= 'strbuf-push-i64!'; AlCase_1 =:= 'strbuf-push-backref!'; AlCase_1 =:= 'strbuf-to-str'; AlCase_1 =:= 'strbuf-clear!'; AlCase_1 =:= 'strbuf-push-u16!'; AlCase_1 =:= 'strbuf-push-u32!'; AlCase_1 =:= 'strbuf-push-u56!'; AlCase_1 =:= 'strbuf-push-u64!'; AlCase_1 =:= 'strbuf-push-f64!'; AlCase_1 =:= 'strbuf-push-f32!' -> xae_dispatch_strbuf(Bname, ArgVals, Genv);
        AlCase_2 when AlCase_2 =:= 'read-file'; AlCase_2 =:= 'mmap-file'; AlCase_2 =:= 'write-file'; AlCase_2 =:= 'write-stdout'; AlCase_2 =:= 'append-file'; AlCase_2 =:= 'read-line'; AlCase_2 =:= 'bytes-write-file'; AlCase_2 =:= spawn; AlCase_2 =:= 'make-pid'; AlCase_2 =:= send; AlCase_2 =:= recv; AlCase_2 =:= 'recv-timeout'; AlCase_2 =:= monitor; AlCase_2 =:= 'node-listen'; AlCase_2 =:= 'node-connect'; AlCase_2 =:= 'sys-stat'; AlCase_2 =:= 'sys-lstat'; AlCase_2 =:= 'sys-readlink'; AlCase_2 =:= 'sys-getcwd'; AlCase_2 =:= 'sys-mkdir'; AlCase_2 =:= 'sys-rename'; AlCase_2 =:= 'sys-unlink'; AlCase_2 =:= 'sys-readdir'; AlCase_2 =:= 'sys-exec'; AlCase_2 =:= 'proc-spawn'; AlCase_2 =:= 'proc-write'; AlCase_2 =:= 'proc-read-line'; AlCase_2 =:= 'proc-wait'; AlCase_2 =:= f64; AlCase_2 =:= 'f64->int'; AlCase_2 =:= int; AlCase_2 =:= 'string-to-number'; AlCase_2 =:= 'f64->str'; AlCase_2 =:= f64sqrt; AlCase_2 =:= 'f64-floor'; AlCase_2 =:= 'f64-ceil'; AlCase_2 =:= 'f64-trunc'; AlCase_2 =:= 'f64-fma'; AlCase_2 =:= 'f32-fma'; AlCase_2 =:= 'f16-bits->f32'; AlCase_2 =:= 'f32->f16-bits'; AlCase_2 =:= 'f64-vec-from-list'; AlCase_2 =:= 'f64-vec-dot'; AlCase_2 =:= 'f64-vec-add'; AlCase_2 =:= 'f64-vec-mul'; AlCase_2 =:= 'f64-vec-scale'; AlCase_2 =:= 'f64-vec-axpy'; AlCase_2 =:= 'i64-vec-make'; AlCase_2 =:= 'i64-vec-from-list'; AlCase_2 =:= 'i64-vec-sum'; AlCase_2 =:= 'f32-vec-make'; AlCase_2 =:= 'f32-vec-from-list'; AlCase_2 =:= 'f32-vec-dot'; AlCase_2 =:= 'f32-vec-add'; AlCase_2 =:= 'f32-vec-scale'; AlCase_2 =:= 'i32-vec-make'; AlCase_2 =:= 'i32-vec-from-list'; AlCase_2 =:= 'i32-vec-sum'; AlCase_2 =:= 'u8-vec-make'; AlCase_2 =:= 'u8-vec-from-list'; AlCase_2 =:= 'u8-vec-sum'; AlCase_2 =:= 'bytes-byte'; AlCase_2 =:= 'bytes-u32'; AlCase_2 =:= 'bytes-u64'; AlCase_2 =:= 'bytes-concat'; AlCase_2 =:= 'bytes-patch-u32'; AlCase_2 =:= 'bytes-u32-at'; AlCase_2 =:= 'bytes-u64-at'; AlCase_2 =:= 'bytes-i64-at'; AlCase_2 =:= 'bytes-xxh32'; AlCase_2 =:= 'bytes-xxh64'; AlCase_2 =:= 'bytes-xxh64-low'; AlCase_2 =:= 'f64-vec-make'; AlCase_2 =:= 'vec-make'; AlCase_2 =:= 'f64->bits'; AlCase_2 =:= 'bits->f64'; AlCase_2 =:= 'i64-popcnt'; AlCase_2 =:= 'i64-ctz'; AlCase_2 =:= 'i64-clz'; AlCase_2 =:= 'crc32-ieee-str'; AlCase_2 =:= 'crc32-ieee-u8-vec'; AlCase_2 =:= 'adler32-update'; AlCase_2 =:= 'adler32-combine'; AlCase_2 =:= 'u8-vec-u16-at'; AlCase_2 =:= 'u8-vec-u32-at'; AlCase_2 =:= 'u8-vec-u56-at'; AlCase_2 =:= 'u8-vec-set-u16'; AlCase_2 =:= 'u8-vec-set-u32'; AlCase_2 =:= 'u8-vec-set-u56'; AlCase_2 =:= 'u8-vec-copy'; AlCase_2 =:= 'u8-vec-fill'; AlCase_2 =:= 'u8-vec-eq-range'; AlCase_2 =:= u64; AlCase_2 =:= 'u64->i64'; AlCase_2 =:= 'u64-not'; AlCase_2 =:= 'u64-bswap'; AlCase_2 =:= 'u64+'; AlCase_2 =:= 'u64-'; AlCase_2 =:= 'u64*'; AlCase_2 =:= 'u64-mulhi'; AlCase_2 =:= 'u64-div'; AlCase_2 =:= 'u64-rem'; AlCase_2 =:= 'u64-add-carry'; AlCase_2 =:= 'u64-sub-borrow'; AlCase_2 =:= 'u64-and'; AlCase_2 =:= 'u64-or'; AlCase_2 =:= 'u64-xor'; AlCase_2 =:= 'u64-shl'; AlCase_2 =:= 'u64-shr'; AlCase_2 =:= 'u64-sar'; AlCase_2 =:= 'u64-rotl'; AlCase_2 =:= 'u64-rotr'; AlCase_2 =:= 'u64='; AlCase_2 =:= 'u64<'; AlCase_2 =:= 'u64<='; AlCase_2 =:= 'u64>'; AlCase_2 =:= 'u64>='; AlCase_2 =:= sha256; AlCase_2 =:= 'hmac-sha256'; AlCase_2 =:= 'bytes-sha256-slice' -> case (xae_genv_try_depth(Genv) > 0) of
            true -> xae_dispatch_leaf(Bname, ArgVals, Genv);
            false ->
                xae_unwrap_guard_mv(
                    al_try(fun() -> try
                            {values, V_1, Ng_1} = xae_dispatch_leaf(Bname, ArgVals, Genv),
                            al_vec(['xae-ok-sentinel', V_1, Ng_1])
                        catch
                            throw:{al_return, AlRv_1} -> AlRv_1
                        end end)
                )
        end;
        _ -> {values, xae_dispatch_pure_1(Bname, ArgVals, Genv), Genv}
    end.

%% Registers a list of builtin symbol names as descriptor closures in the global binding map.
% -spec xae_reg_builtins(xae_sym_map(), xae_sym_list()) -> xae_sym_map().
xae_reg_builtins(M, Specs) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> M;
        false ->
            Sym = al_car(Specs),
            xae_reg_builtins(al_put(M, Sym, xae_make_builtin(Sym)), al_cdr(Specs))
    end.

%% Constructs a fresh full evaluator genv populated with all 115+ builtins and child-actor flag.
%% Populates a symbol-to-integer dispatch table from a static alternating `#(sym code ...)` vector.
% local
% -spec xae_put_sym_codes(list(), integer(), integer(), #{atom() => integer()}) -> #{atom() => integer()}.
xae_put_sym_codes(V, I, N, M) ->
    case (I >= N) of
        true -> M;
        false -> xae_put_sym_codes(V, al_wrap((I + 2)), N, al_put(M, al_at(V, I), al_at(V, al_wrap((I + 1)))))
    end.

%% Builds the O(1) symbol-to-opcode map stored in `genv` slot 19 for `xae-eval-special-d`.
% local
% -spec xae_make_special_map() -> #{atom() => integer()}.
xae_make_special_map() ->
    V = {al_vec, [byte, 1, mod, 2, '*', 3, '<', 4, '>', 5, '<=', 6, '>=', 7, cadr, 8, cddr, 9, nth, 10, numberp, 11, symbolp, 12, pairp, 13, stringp, 14, equal, 15, 'map-get', 16, get, 16, 'map-put', 17, 'fx*', 18, list, 19, null, 20, 'not', 20, eq, 21, funcall, 22, apply, 23, 'f64+', 24, 'f64-', 25, 'fx>', 26, 'fx<=', 27, 'fx>=', 28, quote, 29, 'ffi-callback', 30, 'par-let', 31, values, 32, 'mv-let', 33, bind, 33, progn, 34, 'with-arena', 35, 'and', 36, 'or', 37, 'cond', 38, 'case', 39, lambda, 40, 'let*', 41, future, 42, quasiquote, 43, unquote, 44, 'unquote-splicing', 45, '->>', 46, defvar, 47, setq, 47, while, 47, 'catch-return', 48, 'return-val', 49, export, 50, defun, 51, 'defun-local', 51, def, 51, 'def-', 51, 'extern-c', 51, 'export-c', 51, defstruct, 51, struct, 51, data, 51, trait, 51, impl, 51, 'pack-dyn', 52, '__xae_b_tcon_chk', 53, '__xae_b_ref_all', 54, '__xae_b_nt_ok_p', 55, newtype, 56, match, 57, 'recv-match', 58, 'if-some', 59, 'when-some', 59, 'if-match', 60, 'when-match', 60, module, 61, import, 62 | {al_vec, [
        63,
        '__xae_b_vec',
        64,
        '__xae_b_vecp',
        64,
        '__xae_b_vec-len',
        64,
        '__xae_b_vec-ref',
        64,
        '__xae_b_vec-set',
        64,
        '__xae_b_plain-vec-p',
        64,
        '__xae_b_raw-f64-struct-p',
        64,
        '__xae_b_raw-i64-struct-p',
        64,
        '__xae_b_eq',
        64,
        '__xae_b_fx=',
        64,
        '__xae_b_fx>=',
        64,
        '__xae_b_fx<',
        64,
        '__xae_b_fx-',
        64,
        '__xae_b_fx+',
        64,
        '__xae_b_>=',
        64,
        '__xae_b_<',
        64,
        '__xae_b_numberp',
        64,
        fxshl,
        65,
        fxshr,
        65
    ]}]},
    xae_put_sym_codes(V, 0, al_len(V), #{}).

%% Constructs a fresh evaluator environment with all builtins, capability mask, and slot-19 special-form opcode map.
% -spec xae_make_env_ex(boolean()) -> list().
xae_make_env_ex(IsChild) ->
    M0 = #{},
    M1 = xae_reg_builtins(
        M0,
        [
            cons,
            car,
            cdr,
            cadr,
            cddr,
            caar,
            cdar,
            list,
            null,
            'not',
            pairp,
            symbolp,
            stringp,
            numberp,
            integerp,
            fixnump,
            functionp,
            eq,
            equal,
            append,
            reverse,
            length,
            nth,
            elt,
            assoc,
            member,
            '+',
            '-',
            '*',
            '/',
            mod,
            '<',
            '>',
            '<=',
            '>=',
            '=',
            'string-length',
            'string-ref',
            substring,
            'string-append',
            'string-downcase',
            sha256,
            'hmac-sha256',
            'bytes-sha256-slice',
            'char-code',
            'string-to-symbol',
            'symbol-to-string',
            'string-to-number',
            'number-to-string',
            funcall,
            apply,
            'read-file',
            'mmap-file',
            'write-file',
            'write-stdout',
            'append-file',
            'read-line',
            'cli-args',
            'format-sexp',
            'format-program',
            'parse-lisp',
            print,
            'print-err',
            error
        ]
    ),
    M2 = xae_reg_builtins(
        M1,
        [
            vec,
            'vec-ref',
            'vec-set',
            'vec-len',
            vecp,
            'make-map',
            'map-get',
            'map-put',
            'map-del',
            'map-has',
            'map-len',
            'map-keys',
            mapp,
            'bytes-byte',
            'bytes-u32',
            'bytes-u64',
            'bytes-concat',
            'bytes-patch-u32',
            'bytes-write-file',
            'bytes-u32-at',
            'bytes-u64-at',
            'char-code-at',
            'string-eq-at',
            'string-find',
            'string-join',
            'fx+',
            'fx-',
            'fx*',
            'fx/',
            fxmod,
            'fx<',
            'fx>',
            'fx<=',
            'fx>=',
            'fx=',
            fxand,
            fxor,
            fxxor,
            fxshl,
            fxshr,
            spawn,
            self,
            pidp,
            'make-pid',
            send,
            recv,
            'recv-timeout',
            monitor,
            'node-listen',
            'node-connect',
            'xa-jit-call',
            'sys-argv',
            'sys-stat',
            'sys-lstat',
            'sys-readlink',
            'sys-getcwd',
            'sys-mkdir',
            'sys-rename',
            'sys-unlink',
            'sys-time-ns',
            'sys-wall-seconds',
            'sys-readdir',
            'sys-exec',
            'proc-spawn',
            'proc-write',
            'proc-read-line',
            'proc-wait',
            pmap,
            'pmap-vec',
            pfold,
            force,
            futurep,
            'bytes-skip-ws',
            'bytes-scan-atom',
            'bytes-find-byte',
            'bytes-find-non-ascii',
            'bytes-find-html-special',
            'bytes-i64-at',
            'bytes-find-byte-in',
            'bytes-find-json-special',
            'bytes-skip-json-ws',
            'bytes-span-eq',
            'strbuf-new',
            strbufp,
            'strbuf-len',
            'strbuf-push-byte!',
            'strbuf-push-str!',
            'strbuf-push-slice!',
            'strbuf-push-i64!',
            'strbuf-push-backref!',
            'strbuf-to-str',
            'strbuf-clear!',
            slice,
            slicep,
            'slice-len',
            'slice-ref',
            'slice-to-string',
            'slice-to-symbol',
            'slice-eq',
            'map-from-pairs',
            'map-merge',
            'map-fold',
            'f64-vec-from-list',
            'f64-vec-len',
            'f64-vec-ref',
            'f64-vec-set',
            'f64-vec-dot',
            'f64-vec-add',
            'f64-vec-mul',
            'f64-vec-scale',
            'f64-vec-sum',
            'f64-vecp',
            'f64-vec-axpy',
            'i64-vec-make',
            'i64-vec-from-list',
            'i64-vec-len',
            'i64-vec-ref',
            'i64-vec-set',
            'i64-vec-sum',
            'i64-vecp',
            'f32-vec-make',
            'f32-vec-from-list',
            'f32-vecp',
            'f32-vec-len',
            'f32-vec-ref',
            'f32-vec-set',
            'f32-vec-dot',
            'f32-vec-add',
            'f32-vec-scale',
            'f32-vec-sum',
            'i32-vec-make',
            'i32-vec-from-list',
            'i32-vecp',
            'i32-vec-len',
            'i32-vec-ref',
            'i32-vec-set',
            'i32-vec-add',
            'i32-vec-dot',
            'i32-vec-sum',
            'u8-vec-make',
            'u8-vec-from-list',
            'u8-vecp',
            'u8-vec-len',
            'u8-vec-ref',
            'u8-vec-set',
            'u8-vec-copy-str',
            'u8-vec-copy-str-2d',
            'u8-vec-blit-2d',
            'u8-vec-find',
            'u8-vec-sum',
            f64,
            'f64->int',
            'f64->str',
            f64p,
            'f64+',
            'f64-',
            'f64*',
            'f64/',
            f64sqrt,
            'f64-floor',
            'f64-ceil',
            'f64-trunc',
            'f64<',
            'f64>',
            'f64=',
            'f64-fma',
            'f32-fma',
            'f16-bits->f32',
            'f32->f16-bits',
            'pvec-empty',
            pvecp,
            'pvec-len',
            'pvec-ref',
            'pvec-set',
            'pvec-push',
            'xa-pvec-ok-p',
            'xa-pvec-len',
            'xa-pvec-ref',
            'xa-std-parse-lisp-try',
            map,
            len,
            at,
            put,
            str,
            sym,
            int,
            cat,
            sub,
            byte,
            'xa-try',
            get,
            has,
            del,
            'map-get-or',
            'get-or',
            'vec-get-or',
            'pvec-get-or',
            'list-head-or',
            'try-parse-lisp',
            'ffi-null-ptr',
            'ffi-ptr-null?',
            'ffi-ptr-add',
            'ffi-read-bytes',
            'ffi-write-bytes',
            'ffi-find-json-special',
            'ffi-skip-json-ws',
            'ffi-read-str',
            'ffi-read-cstr',
            'ffi-read-i64',
            'ffi-read-i64-fx',
            'ffi-write-i64',
            'ffi-read-i32',
            'ffi-read-u32',
            'ffi-write-i32',
            'ffi-read-f64',
            'ffi-write-f64',
            'ffi-read-f32',
            'ffi-write-f32',
            'ffi-read-u32-be',
            'ffi-write-u32-be',
            'ffi-read-u64-be',
            'ffi-write-u64-be',
            'ffi-span-eq',
            'ffi-memeq',
            'ffi-copy-at',
            'ffi-scan-copy-json-str',
            'ffi-parse-i64-to',
            'ffi-parse-f64-to',
            'ffi-read-leb128-to',
            'ffi-read-zigzag-to',
            'ffi-read-zigzag-array',
            'ffi-write-leb128',
            'ffi-write-zigzag',
            'ffi-write-zigzag-from',
            'ffi-write-zigzag-array',
            'ffi-write-i64-dec',
            'ffi-read-u8',
            'ffi-write-u8',
            'ffi-memcpy',
            'ffi-memset',
            'ffi-read-f64-vec',
            'ffi-read-f64-vec-into!',
            'ffi-write-f64-vec',
            'ffi-read-i64-vec',
            'ffi-write-i64-vec',
            'ffi-f64-dot-ptr',
            'ffi-f64-dot-norm-ptr',
            'ffi-alloc-buf',
            'ffi-free-buf',
            'ffi-state-get',
            'ffi-state-set',
            'ffi-secret-alloc',
            'ffi-zeroize!',
            'secret-slot-from-ffi',
            'ffi-aes128-gcm-seal',
            'ffi-aes128-gcm-open',
            'ffi-aes256-gcm-seal',
            'ffi-aes256-gcm-open',
            'ffi-chacha20-poly1305-seal',
            'ffi-chacha20-poly1305-open',
            'ffi-sha256',
            'ffi-hmac-sha256',
            'sys-fd-read-ptr',
            'sys-fd-read-exact-ptr',
            'sys-fd-write-ptr',
            'sys-fd-read-bytes',
            'sys-fd-write-bytes'
        ]
    ),
    al_vec([
        xae_t21_reg_builtins(xae_word_reg_builtins(M2)),
        0,
        #{},
        #{},
        IsChild,
        #{},
        nil,
        al_cons('env-id', IsChild),
        0,
        nil,
        nil,
        al_cons(0, #{}),
        nil,
        0,
        0,
        0,
        0,
        nil,
        xae_caps_all(),
        xae_make_special_map()
    ]).

%% Removes a list of keys from a map (used to strip impure builtins from macro environments).
% -spec xae_del_syms(#{K => V}, list(K)) -> #{K => V}.
xae_del_syms(M, Syms) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> M;
        false -> xae_del_syms(maps:remove(al_car(Syms), M), al_cdr(Syms))
    end.

%% Constructs a sandboxed pure evaluator environment for macro expansion by stripping all IO/FS/net/actor/JIT builtins.
% -spec xae_make_pure_env() -> list().
xae_make_pure_env() ->
    Env = xae_make_env_ex(nil),
    Bm = xae_del_syms(
        xae_genv_bindings(Env),
        [
            'read-file',
            'mmap-file',
            'write-file',
            'write-stdout',
            'append-file',
            'read-line',
            'cli-args',
            print,
            'print-err',
            'bytes-write-file',
            spawn,
            self,
            'make-pid',
            send,
            recv,
            'recv-timeout',
            monitor,
            'node-listen',
            'node-connect',
            'xa-jit-call',
            'sys-argv',
            'sys-stat',
            'sys-lstat',
            'sys-readlink',
            'sys-getcwd',
            'sys-mkdir',
            'sys-rename',
            'sys-unlink',
            'sys-time-ns',
            'sys-wall-seconds',
            'sys-readdir',
            'sys-exec',
            'proc-spawn',
            'proc-write',
            'proc-read-line',
            'proc-wait',
            'xa-try',
            'ffi-ptr-add',
            'ffi-read-bytes',
            'ffi-write-bytes',
            'ffi-read-str',
            'ffi-read-cstr',
            'ffi-find-json-special',
            'ffi-skip-json-ws',
            'ffi-read-i64',
            'ffi-read-i64-fx',
            'ffi-write-i64',
            'ffi-read-i32',
            'ffi-read-u32',
            'ffi-write-i32',
            'ffi-read-f64',
            'ffi-write-f64',
            'ffi-read-f32',
            'ffi-write-f32',
            'ffi-read-u32-be',
            'ffi-write-u32-be',
            'ffi-read-u64-be',
            'ffi-write-u64-be',
            'ffi-span-eq',
            'ffi-memeq',
            'ffi-copy-at',
            'ffi-scan-copy-json-str',
            'ffi-parse-i64-to',
            'ffi-parse-f64-to',
            'ffi-read-leb128-to',
            'ffi-read-zigzag-to',
            'ffi-read-zigzag-array',
            'ffi-write-leb128',
            'ffi-write-zigzag',
            'ffi-write-zigzag-from',
            'ffi-write-zigzag-array',
            'ffi-write-i64-dec',
            'ffi-read-u8',
            'ffi-write-u8',
            'ffi-memcpy',
            'ffi-memset',
            'ffi-read-f64-vec',
            'ffi-read-f64-vec-into!',
            'ffi-write-f64-vec',
            'ffi-read-i64-vec',
            'ffi-write-i64-vec',
            'ffi-f64-dot-ptr',
            'ffi-f64-dot-norm-ptr',
            'ffi-alloc-buf',
            'ffi-free-buf',
            'ffi-state-get',
            'ffi-state-set',
            'ffi-secret-alloc',
            'ffi-zeroize!',
            'secret-slot-from-ffi',
            'ffi-aes128-gcm-seal',
            'ffi-aes128-gcm-open',
            'ffi-aes256-gcm-seal',
            'ffi-aes256-gcm-open',
            'ffi-chacha20-poly1305-seal',
            'ffi-chacha20-poly1305-open',
            'ffi-sha256',
            'ffi-hmac-sha256',
            'sys-fd-read-ptr',
            'sys-fd-read-exact-ptr',
            'sys-fd-write-ptr',
            'sys-fd-read-bytes',
            'sys-fd-write-bytes'
        ]
    ),
    al_put(xae_genv_with_bindings(Env, Bm), 7, ['pure-env']).

%% Constructs a fresh top-level evaluator environment with default (non-contract-checking) settings.
% -spec xae_make_env() -> list().
xae_make_env() ->
    xae_make_env_ex(nil).

%% Contracts (requires/ensures/decreases/refinements) are only checked when
%% enabled (CLI --check-contracts), matching the compiled default.
% -spec xae_make_env_ct() -> list().
xae_make_env_ct() ->
    xae_genv_with_ctr(xae_make_env_ex(nil), true).

%% Strips a single trailing newline from a caught host runtime error string for clean CLI reporting.
% -spec xae_strip_trailing_nl(string()) -> string().
xae_strip_trailing_nl(S) ->
    N = al_len(S),
    case ((N > 0) andalso (al_at(S, al_wrap((N - 1))) =:= 10)) of
        true -> al_sub(S, 0, al_wrap((N - 1)));
        false -> S
    end.

%% Evaluates Alien source inside catch-return with host-guarded parsing and builtins, returning (values ok-p val-or-err new-genv).
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_try_run_ex(string(), list()) -> any().
xae_try_run_ex(Src, Genv) ->
    Res = try
        Ptr = al_try(fun() -> try
        al_vec(['xae-ok-sentinel', xae_parse_lisp(Src)])
    catch
        throw:{al_return, AlRv_1} -> AlRv_1
    end end),
        Forms = case ((is_tuple(Ptr) andalso element(1, Ptr) =:= al_vec) andalso (al_at(Ptr, 0) =:= ok)) of
            true ->
                Pr = al_at(Ptr, 1),
                case ((is_tuple(Pr) andalso element(1, Pr) =:= al_vec) andalso
                    (al_len(Pr) =:= 2) andalso
                    (al_at(Pr, 0) =:= 'xae-ok-sentinel')) of
                    true -> al_at(Pr, 1);
                    false -> throw({al_return, Pr})
                end;
            false -> xae_raise_nonl(al_at(Ptr, 1))
        end,
        {values, V, Ng} = xae_eval_program(Forms, Genv),
        al_vec(['xae-ok-sentinel', V, Ng])
    catch
        throw:{al_return, AlRv_2} -> AlRv_2
    end,
    case ((is_tuple(Res) andalso element(1, Res) =:= al_vec) andalso
        (al_len(Res) =:= 3) andalso
        (al_at(Res, 0) =:= 'xae-ok-sentinel')) of
        true -> {values, true, al_at(Res, 1), al_at(Res, 2)};
        false -> case ((is_list(Res) andalso Res =/= []) andalso (al_car(Res) =:= 'xae-err-sentinel')) of
            true -> {values, nil, xae_strip_trailing_nl(xae_err_text(al_cdr(Res))), Genv};
            false -> {values, nil, "Uncaught return-val outside catch-return", Genv}
        end
    end.

%% Returns (cons t value) on success, or (cons nil err-msg) on interpreter error.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_try_run(string(), list()) -> xae_try_res().
xae_try_run(Src, Genv) ->
    {values, Ok, V, _Ng} = xae_try_run_ex(Src, Genv),
    al_cons(Ok, V).

%% Invokes a named global function with pre-parsed args inside catch-return, returning (t . val) or (nil . err).
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_try_call(list(), string(), list(any())) -> xae_try_res().
xae_try_call(Genv, FnName, CallArgs) ->
    Res = try
        Fn = xae_env_lookup(al_sym(FnName), nil, Genv),
        {values, V, _Ng} = xae_apply_tail(Fn, CallArgs, Genv),
        al_cons('xae-ok-sentinel', xae_single(V))
    catch
        throw:{al_return, AlRv_1} -> AlRv_1
    end,
    case ((is_list(Res) andalso Res =/= []) andalso (al_car(Res) =:= 'xae-ok-sentinel')) of
        true -> al_cons(true, al_cdr(Res));
        false -> case ((is_list(Res) andalso Res =/= []) andalso (al_car(Res) =:= 'xae-err-sentinel')) of
            true -> al_cons(nil, xae_strip_trailing_nl(xae_err_text(al_cdr(Res))));
            false -> al_cons(nil, "Uncaught return-val outside catch-return")
        end
    end.

%% Parses the CLI --args string and validates it is a single proper list S-expression.
% -spec xae_try_parse_args(string()) -> xae_try_res().
xae_try_parse_args(ArgsStr) ->
    Res = try
        Forms = xae_parse_lisp(ArgsStr),
        case ((is_list(Forms) andalso Forms =/= []) andalso al_null(al_cdr(Forms))) of
            true ->
                Al = al_car(Forms),
                xae_check_proper_list(Al, "cli --args"),
                al_cons('xae-ok-sentinel', Al);
            false -> xae_raise("--args must be a single proper list S-expression")
        end
    catch
        throw:{al_return, AlRv_1} -> AlRv_1
    end,
    case ((is_list(Res) andalso Res =/= []) andalso (al_car(Res) =:= 'xae-ok-sentinel')) of
        true -> al_cons(true, al_cdr(Res));
        false -> al_cons(nil, xae_err_text(al_cdr(Res)))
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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

