# [Alien pure view (python) | 21 fns, 0 structs | 7 effectful]
# effects: sys-exec=1, xa-jit-call=1, spawn=1, pmap=1, io=5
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

# Finish pure dispatch with scalar floats, persistent vectors, aliases, and foreign-operation diagnostics.
# local
def xae_dispatch_pure_tail(bname, arg_vals, genv):
    __xar_case_k = bname
    if al_equal(__xar_case_k, sym("f64")):
        return xae_b_f64(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64->int")):
        return xae_b_f64_to_int(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64->str")):
        return xae_b_f64_to_str(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64p")):
        return xae_b_f64p(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64+")):
        return xae_b_f64_add(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64-")):
        return xae_b_f64_sub(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64*")):
        return xae_b_f64_mul(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64/")):
        return xae_b_f64_div(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64sqrt")):
        return xae_b_f64sqrt(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64-floor")):
        return xae_b_f64_floor(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64-ceil")):
        return xae_b_f64_ceil(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64-trunc")):
        return xae_b_f64_trunc(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64-fma")):
        return xae_b_f64_fma(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f32-fma")):
        return xae_b_f32_fma(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f16-bits->f32")):
        return xae_b_f16_widen(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f32->f16-bits")):
        return xae_b_f16_narrow(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64<")):
        return xae_b_f64_lt(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64>")):
        return xae_b_f64_gt(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64=")):
        return xae_b_f64_eq(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("pvec-empty")):
        return xae_b_pvec_empty(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("pvecp")):
        return xae_b_pvecp(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("pvec-len")):
        return xae_b_pvec_len(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("pvec-ref")):
        return xae_b_pvec_ref(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("pvec-set")):
        return xae_b_pvec_set(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("pvec-push")):
        return xae_b_pvec_push(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("xa-pvec-ok-p")):
        return xae_b_xa_pvec_ok_p(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("xa-pvec-len")):
        return xae_b_xa_pvec_len(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("xa-pvec-ref")):
        return xae_b_xa_pvec_ref(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("map")):
        return xae_b_map(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("len")):
        return xae_b_len(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("at")):
        return xae_b_at(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("put")):
        return xae_b_put(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("str")):
        return xae_b_str(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("sym")):
        return xae_b_sym(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("int")):
        return xae_b_int(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("cat")):
        return xae_b_string_append(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("sub")):
        return xae_b_substring(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("byte")):
        return xae_b_byte(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("get")):
        return xae_b_map_get(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("has")):
        return xae_b_map_has(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("del")):
        return xae_b_map_del(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("map-get-or")):
        return xae_b_map_get_or(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("get-or")):
        return xae_b_map_get_or(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("vec-get-or")):
        return xae_b_vec_get_or(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("pvec-get-or")):
        return xae_b_pvec_get_or(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("list-head-or")):
        return xae_b_list_head_or(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("try-parse-lisp")):
        return xae_b_try_parse_lisp(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("xa-std-parse-lisp-try")):
        return xae_b_xa_std_parse_lisp_try(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("futurep")):
        return xae_b_futurep(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("vec-append")) or al_equal(__xar_case_k, sym("vec-push")) or al_equal(__xar_case_k, sym("vec-sub")) or al_equal(__xar_case_k, sym("vec-take")) or al_equal(__xar_case_k, sym("vec-drop")) or al_equal(__xar_case_k, sym("vec-tail")):
        return xae_t21_dispatch(bname, arg_vals, genv)
    elif al_equal(__xar_case_k, sym("ffi-null-ptr")):
        xae_arity0(arg_vals, "ffi-null-ptr")
        return 0
    elif al_equal(__xar_case_k, sym("ffi-ptr-null?")):
        p = xae_expect_int(xae_arity1(arg_vals, "ffi-ptr-null?"), "ffi-ptr-null?")
        return al_bool(al_num_eq(p, 0))
    elif al_equal(__xar_case_k, sym("ffi-ptr-add")) or al_equal(__xar_case_k, sym("ffi-read-bytes")) or al_equal(__xar_case_k, sym("ffi-write-bytes")) or al_equal(__xar_case_k, sym("ffi-read-str")) or al_equal(__xar_case_k, sym("ffi-read-cstr")) or al_equal(__xar_case_k, sym("ffi-read-i64")) or al_equal(__xar_case_k, sym("ffi-read-i64-fx")) or al_equal(__xar_case_k, sym("ffi-write-i64")) or al_equal(__xar_case_k, sym("ffi-read-i32")) or al_equal(__xar_case_k, sym("ffi-read-u32")) or al_equal(__xar_case_k, sym("ffi-write-i32")) or al_equal(__xar_case_k, sym("ffi-read-f64")) or al_equal(__xar_case_k, sym("ffi-write-f64")) or al_equal(__xar_case_k, sym("ffi-read-f32")) or al_equal(__xar_case_k, sym("ffi-write-f32")) or al_equal(__xar_case_k, sym("ffi-read-u32-be")) or al_equal(__xar_case_k, sym("ffi-write-u32-be")) or al_equal(__xar_case_k, sym("ffi-read-u64-be")) or al_equal(__xar_case_k, sym("ffi-write-u64-be")) or al_equal(__xar_case_k, sym("ffi-find-json-special")) or al_equal(__xar_case_k, sym("ffi-skip-json-ws")) or al_equal(__xar_case_k, sym("ffi-read-u8")) or al_equal(__xar_case_k, sym("ffi-write-u8")) or al_equal(__xar_case_k, sym("ffi-memcpy")) or al_equal(__xar_case_k, sym("ffi-memset")) or al_equal(__xar_case_k, sym("ffi-span-eq")) or al_equal(__xar_case_k, sym("ffi-memeq")) or al_equal(__xar_case_k, sym("ffi-copy-at")) or al_equal(__xar_case_k, sym("ffi-scan-copy-json-str")) or al_equal(__xar_case_k, sym("ffi-parse-i64-to")) or al_equal(__xar_case_k, sym("ffi-parse-f64-to")) or al_equal(__xar_case_k, sym("ffi-read-leb128-to")) or al_equal(__xar_case_k, sym("ffi-read-zigzag-to")) or al_equal(__xar_case_k, sym("ffi-read-zigzag-array")) or al_equal(__xar_case_k, sym("ffi-write-leb128")) or al_equal(__xar_case_k, sym("ffi-write-zigzag")) or al_equal(__xar_case_k, sym("ffi-write-zigzag-from")) or al_equal(__xar_case_k, sym("ffi-write-zigzag-array")) or al_equal(__xar_case_k, sym("ffi-write-i64-dec")) or al_equal(__xar_case_k, sym("ffi-read-f64-vec")) or al_equal(__xar_case_k, sym("ffi-read-f64-vec-into!")) or al_equal(__xar_case_k, sym("ffi-write-f64-vec")) or al_equal(__xar_case_k, sym("ffi-read-i64-vec")) or al_equal(__xar_case_k, sym("ffi-write-i64-vec")) or al_equal(__xar_case_k, sym("ffi-f64-dot-ptr")) or al_equal(__xar_case_k, sym("ffi-f64-dot-norm-ptr")) or al_equal(__xar_case_k, sym("ffi-alloc-buf")) or al_equal(__xar_case_k, sym("ffi-free-buf")) or al_equal(__xar_case_k, sym("ffi-state-get")) or al_equal(__xar_case_k, sym("ffi-state-set")) or al_equal(__xar_case_k, sym("ffi-secret-alloc")) or al_equal(__xar_case_k, sym("ffi-zeroize!")) or al_equal(__xar_case_k, sym("secret-slot-from-ffi")) or al_equal(__xar_case_k, sym("ffi-aes128-gcm-seal")) or al_equal(__xar_case_k, sym("ffi-aes128-gcm-open")) or al_equal(__xar_case_k, sym("ffi-aes256-gcm-seal")) or al_equal(__xar_case_k, sym("ffi-aes256-gcm-open")) or al_equal(__xar_case_k, sym("ffi-chacha20-poly1305-seal")) or al_equal(__xar_case_k, sym("ffi-chacha20-poly1305-open")) or al_equal(__xar_case_k, sym("ffi-sha256")) or al_equal(__xar_case_k, sym("ffi-hmac-sha256")):
        return xae_raise(("FFI error: cannot execute foreign memory builtin '" + str(bname) + "' in alien-eval interpreter (compile with --out-obj)"))
    elif al_equal(__xar_case_k, sym("sys-fd-read-ptr")) or al_equal(__xar_case_k, sym("sys-fd-read-exact-ptr")) or al_equal(__xar_case_k, sym("sys-fd-write-ptr")) or al_equal(__xar_case_k, sym("sys-fd-read-bytes")) or al_equal(__xar_case_k, sym("sys-fd-write-bytes")):
        return xae_raise(("IO error: cannot execute raw-fd I/O builtin '" + str(bname) + "' in alien-eval interpreter (compile with --out-obj)"))
    else:
        return xae_dispatch_word(bname, arg_vals, genv)

# Dispatch fixnum, byte, slice, map, and packed vector operations before the remaining pure builtins.
def xae_dispatch_pure_2(bname, arg_vals, genv):
    __xar_case_k = bname
    if al_equal(__xar_case_k, sym("fx+")):
        return xae_b_fx_add(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("fx-")):
        return xae_b_fx_sub(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("fx*")):
        return xae_b_fx_mul(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("fx/")):
        return xae_b_fx_div(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("fxmod")):
        return xae_b_fx_mod(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("fx<")):
        return xae_b_fx_lt(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("fx>")):
        return xae_b_fx_gt(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("fx<=")):
        return xae_b_fx_le(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("fx>=")):
        return xae_b_fx_ge(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("fx=")):
        return xae_b_fx_eq(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("fxand")):
        return xae_b_fxand(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("fxor")):
        return xae_b_fxor(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("fxxor")):
        return xae_b_fxxor(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("fxshl")):
        return xae_b_fxshl(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("fxshr")):
        return xae_b_fxshr(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("bytes-skip-ws")):
        return xae_b_bytes_skip_ws(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("bytes-scan-atom")):
        return xae_b_bytes_scan_atom(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("bytes-find-byte")):
        return xae_b_bytes_find_byte(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("bytes-find-non-ascii")):
        return xae_b_bytes_find_non_ascii(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("bytes-find-html-special")):
        return xae_b_bytes_find_html_special(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("bytes-find-byte-in")):
        return xae_b_bounded_scan(arg_vals, "bytes-find-byte-in", sym("find"))
    elif al_equal(__xar_case_k, sym("bytes-find-json-special")):
        return xae_b_bounded_scan(arg_vals, "bytes-find-json-special", sym("special"))
    elif al_equal(__xar_case_k, sym("bytes-skip-json-ws")):
        return xae_b_bounded_scan(arg_vals, "bytes-skip-json-ws", sym("ws"))
    elif al_equal(__xar_case_k, sym("bytes-span-eq")):
        return xae_b_string_eq_at(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("strbuf-new")):
        return xae_b_strbuf_new(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("strbufp")):
        return xae_b_strbufp(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("strbuf-len")):
        return xae_b_strbuf_len(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("strbuf-push-byte!")):
        return xae_b_strbuf_push_byte(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("strbuf-push-str!")):
        return xae_b_strbuf_push_str(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("strbuf-push-slice!")):
        return xae_b_strbuf_push_slice(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("strbuf-push-backref!")):
        return xae_b_strbuf_push_backref(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("strbuf-push-i64!")):
        return xae_b_strbuf_push_i64(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("strbuf-to-str")):
        return xae_b_strbuf_to_str(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("strbuf-clear!")):
        return xae_b_strbuf_clear(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("bytes-i64-at")):
        return xae_b_bytes_i64_at(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("slice")):
        return xae_b_slice(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("slicep")):
        return xae_b_slicep(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("slice-len")):
        return xae_b_slice_len(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("slice-ref")):
        return xae_b_slice_ref(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("slice-to-string")):
        return xae_b_slice_to_string(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("slice-to-symbol")):
        return xae_b_slice_to_symbol(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("slice-eq")):
        return xae_b_slice_eq(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("map-from-pairs")):
        return xae_b_map_from_pairs(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("map-merge")):
        return xae_b_map_merge(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64-vec-from-list")):
        return xae_b_f64_vec_from_list(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64-vec-len")):
        return xae_b_f64_vec_len(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64-vec-ref")):
        return xae_b_f64_vec_ref(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64-vec-set")):
        return xae_b_f64_vec_set(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64-vec-dot")):
        return xae_b_f64_vec_dot(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64-vec-add")):
        return xae_b_f64_vec_add(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64-vec-mul")):
        return xae_b_f64_vec_mul(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64-vec-scale")):
        return xae_b_f64_vec_scale(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64-vec-sum")):
        return xae_b_f64_vec_sum(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64-vecp")):
        return xae_b_f64_vecp(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f64-vec-axpy")):
        return xae_b_f64_vec_axpy(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("i64-vec-make")):
        return xae_b_i64_vec_make(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("i64-vec-from-list")):
        return xae_b_i64_vec_from_list(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("i64-vec-len")):
        return xae_b_i64_vec_len(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("i64-vec-ref")):
        return xae_b_i64_vec_ref(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("i64-vec-set")):
        return xae_b_i64_vec_set(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("i64-vec-sum")):
        return xae_b_i64_vec_sum(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("i64-vecp")):
        return xae_b_i64_vecp(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f32-vec-make")):
        return xae_b_f32_vec_make(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f32-vec-from-list")):
        return xae_b_f32_vec_from_list(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f32-vecp")):
        return xae_b_f32_vecp(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f32-vec-len")):
        return xae_b_f32_vec_len(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f32-vec-ref")):
        return xae_b_f32_vec_ref(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f32-vec-set")):
        return xae_b_f32_vec_set(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f32-vec-dot")):
        return xae_b_f32_vec_dot(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f32-vec-add")):
        return xae_b_f32_vec_add(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f32-vec-scale")):
        return xae_b_f32_vec_scale(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("f32-vec-sum")):
        return xae_b_f32_vec_sum(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("i32-vec-make")):
        return xae_b_i32_vec_make(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("i32-vec-from-list")):
        return xae_b_i32_vec_from_list(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("i32-vecp")):
        return xae_b_i32_vecp(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("i32-vec-len")):
        return xae_b_i32_vec_len(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("i32-vec-ref")):
        return xae_b_i32_vec_ref(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("i32-vec-set")):
        return xae_b_i32_vec_set(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("i32-vec-add")):
        return xae_b_i32_vec_add(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("i32-vec-dot")):
        return xae_b_i32_vec_dot(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("i32-vec-sum")):
        return xae_b_i32_vec_sum(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("u8-vec-make")):
        return xae_b_u8_vec_make(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("u8-vec-from-list")):
        return xae_b_u8_vec_from_list(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("u8-vecp")):
        return xae_b_u8_vecp(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("u8-vec-len")):
        return xae_b_u8_vec_len(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("u8-vec-ref")):
        return xae_b_u8_vec_ref(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("u8-vec-set")):
        return xae_b_u8_vec_set(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("u8-vec-copy-str")):
        return xae_b_u8_vec_copy_str(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("u8-vec-copy-str-2d")):
        return xae_b_u8_vec_copy_str_2d(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("u8-vec-blit-2d")):
        return xae_b_u8_vec_blit_2d(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("u8-vec-find")):
        return xae_b_u8_vec_find(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("u8-vec-sum")):
        return xae_b_u8_vec_sum(arg_vals, genv)
    else:
        return xae_dispatch_pure_tail(bname, arg_vals, genv)

# First-stage pure builtin case dispatcher covering pairs, arithmetic, strings, vecs, maps, bytes, and formatting.
def xae_dispatch_pure_1(bname, arg_vals, genv):
    __xar_case_k = bname
    if al_equal(__xar_case_k, sym("cons")):
        return xae_b_cons(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("car")):
        return xae_b_car(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("cdr")):
        return xae_b_cdr(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("cadr")):
        return xae_b_cadr(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("cddr")):
        return xae_b_cddr(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("caar")):
        return xae_b_caar(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("cdar")):
        return xae_b_cdar(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("list")):
        return xae_b_list(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("null")):
        return xae_b_null(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("not")):
        return xae_b_not(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("pairp")):
        return xae_b_pairp(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("symbolp")):
        return xae_b_symbolp(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("stringp")):
        return xae_b_stringp(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("numberp")) or al_equal(__xar_case_k, sym("integerp")):
        return xae_b_numberp(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("fixnump")):
        return xae_b_fixnump(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("functionp")):
        return xae_b_functionp(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("eq")):
        return xae_b_eq(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("equal")):
        return xae_b_equal(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("append")):
        return xae_b_append(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("reverse")):
        return xae_b_reverse(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("length")):
        return xae_b_length(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("nth")):
        return xae_b_nth(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("elt")):
        return xae_b_elt(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("assoc")):
        return xae_b_assoc(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("member")):
        return xae_b_member(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("+")):
        return xae_b_add(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("-")):
        return xae_b_sub(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("*")):
        return xae_b_mul(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("/")):
        return xae_b_div(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("mod")):
        return xae_b_mod(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("<")):
        return xae_b_lt(arg_vals, genv)
    elif al_equal(__xar_case_k, sym(">")):
        return xae_b_gt(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("<=")):
        return xae_b_le(arg_vals, genv)
    elif al_equal(__xar_case_k, sym(">=")):
        return xae_b_ge(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("=")):
        return xae_b_num_eq(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("string-length")):
        return xae_b_string_length(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("string-ref")):
        return xae_b_string_ref(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("substring")):
        return xae_b_substring(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("string-append")):
        return xae_b_string_append(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("string-downcase")):
        return xae_b_string_downcase(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("sha256")):
        return xae_b_sha256(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("hmac-sha256")):
        return xae_b_hmac_sha256(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("bytes-sha256-slice")):
        return xae_b_bytes_sha256_slice(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("char-code")):
        return xae_b_char_code(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("string-to-symbol")):
        return xae_b_string_to_symbol(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("symbol-to-string")):
        return xae_b_symbol_to_string(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("string-to-number")):
        return xae_b_string_to_number(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("number-to-string")):
        return xae_b_number_to_string(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("format-sexp")):
        return xae_b_format_sexp(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("format-program")):
        return xae_b_format_program(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("parse-lisp")):
        return xae_b_parse_lisp(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("error")):
        return xae_b_error(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("vec")):
        return xae_b_vec(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("vec-ref")):
        return xae_b_vec_ref(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("vec-set")):
        return xae_b_vec_set(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("vec-len")):
        return xae_b_vec_len(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("vecp")):
        return xae_b_vecp(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("plain-vec-p")):
        return xae_plain_vec_p(head(arg_vals))
    elif al_equal(__xar_case_k, sym("raw-f64-struct-p")):
        v = head(arg_vals)
        nf = head(tail(arg_vals))
        tag = nth(2, arg_vals)
        return (
            (
                (
                    lambda iv:
                        (al_bool(al_num_eq(al_len(iv), al_wrap((nf + 1)))) and al_eq(al_at(iv, 0), tag))
                )(xae_raw_struct_inner(v))
                if al_eq(xae_raw_struct_rkind(v), sym("raw-f64"))
                else None
            )
            if al_truthy(xae_raw_struct_p(v))
            else None
        )
    elif al_equal(__xar_case_k, sym("raw-i64-struct-p")):
        v = head(arg_vals)
        nf = head(tail(arg_vals))
        tag = nth(2, arg_vals)
        return (
            (
                (
                    lambda iv:
                        (al_bool(al_num_eq(al_len(iv), al_wrap((nf + 1)))) and al_eq(al_at(iv, 0), tag))
                )(xae_raw_struct_inner(v))
                if al_eq(xae_raw_struct_rkind(v), sym("raw-i64"))
                else None
            )
            if al_truthy(xae_raw_struct_p(v))
            else None
        )
    elif al_equal(__xar_case_k, sym("make-map")):
        return xae_b_make_map(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("map-get")):
        return xae_b_map_get(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("map-put")):
        return xae_b_map_put(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("map-del")):
        return xae_b_map_del(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("map-has")):
        return xae_b_map_has(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("map-len")):
        return xae_b_map_len(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("map-keys")):
        return xae_b_map_keys(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("mapp")):
        return xae_b_mapp(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("bytes-byte")):
        return xae_b_bytes_byte(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("bytes-u32")):
        return xae_b_bytes_u32(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("bytes-u64")):
        return xae_b_bytes_u64(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("bytes-concat")):
        return xae_b_bytes_concat(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("bytes-patch-u32")):
        return xae_b_bytes_patch_u32(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("bytes-u32-at")):
        return xae_b_bytes_u32_at(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("bytes-u64-at")):
        return xae_b_bytes_u64_at(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("char-code-at")):
        return xae_b_char_code_at(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("string-eq-at")):
        return xae_b_string_eq_at(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("string-find")):
        return xae_b_string_find(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("string-join")):
        return xae_b_string_join(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("pidp")):
        return xae_b_pidp(arg_vals, genv)
    else:
        return xae_dispatch_pure_2(bname, arg_vals, genv)

# Unwraps a host-guarded leaf builtin result #(ok #(xae-ok-sentinel v ng)) or unwinds evaluator/host errors cleanly.
def xae_unwrap_guard_mv(tr):
    if (vecp(tr) and al_eq(al_at(tr, 0), sym("ok"))):
        res = al_at(tr, 1)
        if (vecp(res) and al_num_eq(al_len(res), 3) and al_eq(al_at(res, 0), xae_ok_sentinel)):
            return (al_at(res, 1), al_at(res, 2))
        else:
            raise ReturnVal(res)
    else:
        return xae_raise_nonl(al_at(tr, 1))

# Dispatches leaf effectful and host-throwing builtins returning (values result new-genv) for guarded execution.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_dispatch_leaf(bname, arg_vals, genv):
    __xar_case_k = bname
    if al_equal(__xar_case_k, sym("read-file")):
        return (xae_b_read_file(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("mmap-file")):
        return (xae_b_read_file(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("write-file")):
        return (xae_b_write_file(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("write-stdout")):
        return (xae_b_write_stdout(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("append-file")):
        return (xae_b_append_file(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("read-line")):
        return (xae_b_read_line(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("bytes-write-file")):
        return (xae_b_bytes_write_file(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("spawn")):
        return (xae_b_spawn(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("make-pid")):
        return (xae_b_make_pid(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("send")):
        return (xae_b_send(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("recv")):
        return xae_b_recv(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("recv-timeout")):
        return xae_b_recv_timeout(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("monitor")):
        return (xae_b_monitor(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("node-listen")):
        return xae_b_node_listen(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("node-connect")):
        return xae_b_node_connect(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("sys-stat")):
        return (xae_b_sys_stat(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("sys-lstat")):
        return (xae_b_sys_lstat(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("sys-readlink")):
        return (xae_b_sys_readlink(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("sys-getcwd")):
        return (xae_b_sys_getcwd(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("sys-mkdir")):
        return (xae_b_sys_mkdir(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("sys-rename")):
        return (xae_b_sys_rename(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("sys-unlink")):
        return (xae_b_sys_unlink(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("sys-readdir")):
        return (xae_b_sys_readdir(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("sys-exec")):
        return (xae_b_sys_exec(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("proc-spawn")):
        return (xae_b_proc_spawn(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("proc-write")):
        return (xae_b_proc_write(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("proc-read-line")):
        return (xae_b_proc_read_line(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("proc-wait")):
        return (xae_b_proc_wait(arg_vals, genv), genv)
    else:
        return (xae_dispatch_pure_1(bname, arg_vals, genv), genv)

# Preserve native builder errors, translating the host representation of interpreter-only wrapper values.
# local
# !caps: !try
def xae_dispatch_strbuf(bname: str, args: list[Any], genv: Any):
    r = xa_try((lambda : catch_return(lambda: [xae_ok_sentinel, xae_dispatch_pure_1(bname, args, genv), genv])))
    prefix = "strbuf: expected builder, got "
    if (al_eq(al_at(r, 0), sym("err")) and al_truthy(xae_str_pfx_p(al_at(r, 1), prefix))):
        return xae_raise_nonl((prefix + xae_type_name(head(args)) + "\n"))
    else:
        return xae_unwrap_guard_mv(r)

# Top-level builtin dispatcher guarding leaf effectful and host-throwing builtins with xa-try while keeping recursion
# unclamped. An effectful builtin first checks the running function's capability context (`xae-caps-check`).
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_dispatch_builtin(bname, arg_vals, genv):
    xae_caps_check(bname, arg_vals, genv)
    return xae_dispatch_builtin_go(bname, arg_vals, genv)

# Builtin dispatch proper, after the capability check.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_dispatch_builtin_go(bname, arg_vals, genv):
    __xar_case_k = bname
    if al_equal(__xar_case_k, sym("funcall")):
        return xae_b_funcall(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("apply")):
        return xae_b_apply(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("cli-args")):
        return (xae_b_cli_args(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("print")):
        return (xae_b_print(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("print-err")):
        return (xae_b_print_err(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("self")):
        return (xae_b_self(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("sys-argv")):
        return (xae_b_sys_argv(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("sys-time-ns")):
        return (xae_b_sys_time_ns(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("sys-wall-seconds")):
        return (xae_b_sys_wall_seconds(arg_vals, genv), genv)
    elif al_equal(__xar_case_k, sym("xa-jit-call")):
        return (xae_b_xa_jit_call(arg_vals, genv), (map_put(genv, 17, None) if al_eq(al_at(genv, 17), sym("plain-maps")) else genv))
    elif al_equal(__xar_case_k, sym("pmap")):
        return xae_b_pmap(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("xa-try")):
        v, ng = xae_b_xa_try(arg_vals, genv)
        return (v, xae_genv_with_caps(ng, xae_genv_caps(genv)))
    elif al_equal(__xar_case_k, sym("pmap-vec")):
        return xae_b_pmap_vec(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("pfold")):
        return xae_b_pfold(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("map-fold")):
        return xae_b_map_fold(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("force")):
        return xae_b_force(arg_vals, genv)
    elif al_equal(__xar_case_k, sym("strbuf-new")) or al_equal(__xar_case_k, sym("strbuf-len")) or al_equal(__xar_case_k, sym("strbuf-push-byte!")) or al_equal(__xar_case_k, sym("strbuf-push-str!")) or al_equal(__xar_case_k, sym("strbuf-push-slice!")) or al_equal(__xar_case_k, sym("strbuf-push-i64!")) or al_equal(__xar_case_k, sym("strbuf-push-backref!")) or al_equal(__xar_case_k, sym("strbuf-to-str")) or al_equal(__xar_case_k, sym("strbuf-clear!")) or al_equal(__xar_case_k, sym("strbuf-push-u16!")) or al_equal(__xar_case_k, sym("strbuf-push-u32!")) or al_equal(__xar_case_k, sym("strbuf-push-u56!")) or al_equal(__xar_case_k, sym("strbuf-push-u64!")) or al_equal(__xar_case_k, sym("strbuf-push-f64!")) or al_equal(__xar_case_k, sym("strbuf-push-f32!")):
        return xae_dispatch_strbuf(bname, arg_vals, genv)
    elif al_equal(__xar_case_k, sym("read-file")) or al_equal(__xar_case_k, sym("mmap-file")) or al_equal(__xar_case_k, sym("write-file")) or al_equal(__xar_case_k, sym("write-stdout")) or al_equal(__xar_case_k, sym("append-file")) or al_equal(__xar_case_k, sym("read-line")) or al_equal(__xar_case_k, sym("bytes-write-file")) or al_equal(__xar_case_k, sym("spawn")) or al_equal(__xar_case_k, sym("make-pid")) or al_equal(__xar_case_k, sym("send")) or al_equal(__xar_case_k, sym("recv")) or al_equal(__xar_case_k, sym("recv-timeout")) or al_equal(__xar_case_k, sym("monitor")) or al_equal(__xar_case_k, sym("node-listen")) or al_equal(__xar_case_k, sym("node-connect")) or al_equal(__xar_case_k, sym("sys-stat")) or al_equal(__xar_case_k, sym("sys-lstat")) or al_equal(__xar_case_k, sym("sys-readlink")) or al_equal(__xar_case_k, sym("sys-getcwd")) or al_equal(__xar_case_k, sym("sys-mkdir")) or al_equal(__xar_case_k, sym("sys-rename")) or al_equal(__xar_case_k, sym("sys-unlink")) or al_equal(__xar_case_k, sym("sys-readdir")) or al_equal(__xar_case_k, sym("sys-exec")) or al_equal(__xar_case_k, sym("proc-spawn")) or al_equal(__xar_case_k, sym("proc-write")) or al_equal(__xar_case_k, sym("proc-read-line")) or al_equal(__xar_case_k, sym("proc-wait")) or al_equal(__xar_case_k, sym("f64")) or al_equal(__xar_case_k, sym("f64->int")) or al_equal(__xar_case_k, sym("int")) or al_equal(__xar_case_k, sym("string-to-number")) or al_equal(__xar_case_k, sym("f64->str")) or al_equal(__xar_case_k, sym("f64sqrt")) or al_equal(__xar_case_k, sym("f64-floor")) or al_equal(__xar_case_k, sym("f64-ceil")) or al_equal(__xar_case_k, sym("f64-trunc")) or al_equal(__xar_case_k, sym("f64-fma")) or al_equal(__xar_case_k, sym("f32-fma")) or al_equal(__xar_case_k, sym("f16-bits->f32")) or al_equal(__xar_case_k, sym("f32->f16-bits")) or al_equal(__xar_case_k, sym("f64-vec-from-list")) or al_equal(__xar_case_k, sym("f64-vec-dot")) or al_equal(__xar_case_k, sym("f64-vec-add")) or al_equal(__xar_case_k, sym("f64-vec-mul")) or al_equal(__xar_case_k, sym("f64-vec-scale")) or al_equal(__xar_case_k, sym("f64-vec-axpy")) or al_equal(__xar_case_k, sym("i64-vec-make")) or al_equal(__xar_case_k, sym("i64-vec-from-list")) or al_equal(__xar_case_k, sym("i64-vec-sum")) or al_equal(__xar_case_k, sym("f32-vec-make")) or al_equal(__xar_case_k, sym("f32-vec-from-list")) or al_equal(__xar_case_k, sym("f32-vec-dot")) or al_equal(__xar_case_k, sym("f32-vec-add")) or al_equal(__xar_case_k, sym("f32-vec-scale")) or al_equal(__xar_case_k, sym("i32-vec-make")) or al_equal(__xar_case_k, sym("i32-vec-from-list")) or al_equal(__xar_case_k, sym("i32-vec-sum")) or al_equal(__xar_case_k, sym("u8-vec-make")) or al_equal(__xar_case_k, sym("u8-vec-from-list")) or al_equal(__xar_case_k, sym("u8-vec-sum")) or al_equal(__xar_case_k, sym("bytes-byte")) or al_equal(__xar_case_k, sym("bytes-u32")) or al_equal(__xar_case_k, sym("bytes-u64")) or al_equal(__xar_case_k, sym("bytes-concat")) or al_equal(__xar_case_k, sym("bytes-patch-u32")) or al_equal(__xar_case_k, sym("bytes-u32-at")) or al_equal(__xar_case_k, sym("bytes-u64-at")) or al_equal(__xar_case_k, sym("bytes-i64-at")) or al_equal(__xar_case_k, sym("bytes-xxh32")) or al_equal(__xar_case_k, sym("bytes-xxh64")) or al_equal(__xar_case_k, sym("bytes-xxh64-low")) or al_equal(__xar_case_k, sym("f64-vec-make")) or al_equal(__xar_case_k, sym("vec-make")) or al_equal(__xar_case_k, sym("f64->bits")) or al_equal(__xar_case_k, sym("bits->f64")) or al_equal(__xar_case_k, sym("i64-popcnt")) or al_equal(__xar_case_k, sym("i64-ctz")) or al_equal(__xar_case_k, sym("i64-clz")) or al_equal(__xar_case_k, sym("crc32-ieee-str")) or al_equal(__xar_case_k, sym("crc32-ieee-u8-vec")) or al_equal(__xar_case_k, sym("adler32-update")) or al_equal(__xar_case_k, sym("adler32-combine")) or al_equal(__xar_case_k, sym("u8-vec-u16-at")) or al_equal(__xar_case_k, sym("u8-vec-u32-at")) or al_equal(__xar_case_k, sym("u8-vec-u56-at")) or al_equal(__xar_case_k, sym("u8-vec-set-u16")) or al_equal(__xar_case_k, sym("u8-vec-set-u32")) or al_equal(__xar_case_k, sym("u8-vec-set-u56")) or al_equal(__xar_case_k, sym("u8-vec-copy")) or al_equal(__xar_case_k, sym("u8-vec-fill")) or al_equal(__xar_case_k, sym("u8-vec-eq-range")) or al_equal(__xar_case_k, sym("u64")) or al_equal(__xar_case_k, sym("u64->i64")) or al_equal(__xar_case_k, sym("u64-not")) or al_equal(__xar_case_k, sym("u64-bswap")) or al_equal(__xar_case_k, sym("u64+")) or al_equal(__xar_case_k, sym("u64-")) or al_equal(__xar_case_k, sym("u64*")) or al_equal(__xar_case_k, sym("u64-mulhi")) or al_equal(__xar_case_k, sym("u64-div")) or al_equal(__xar_case_k, sym("u64-rem")) or al_equal(__xar_case_k, sym("u64-add-carry")) or al_equal(__xar_case_k, sym("u64-sub-borrow")) or al_equal(__xar_case_k, sym("u64-and")) or al_equal(__xar_case_k, sym("u64-or")) or al_equal(__xar_case_k, sym("u64-xor")) or al_equal(__xar_case_k, sym("u64-shl")) or al_equal(__xar_case_k, sym("u64-shr")) or al_equal(__xar_case_k, sym("u64-sar")) or al_equal(__xar_case_k, sym("u64-rotl")) or al_equal(__xar_case_k, sym("u64-rotr")) or al_equal(__xar_case_k, sym("u64=")) or al_equal(__xar_case_k, sym("u64<")) or al_equal(__xar_case_k, sym("u64<=")) or al_equal(__xar_case_k, sym("u64>")) or al_equal(__xar_case_k, sym("u64>=")) or al_equal(__xar_case_k, sym("sha256")) or al_equal(__xar_case_k, sym("hmac-sha256")) or al_equal(__xar_case_k, sym("bytes-sha256-slice")):
        if (xae_genv_try_depth(genv) > 0):
            return xae_dispatch_leaf(bname, arg_vals, genv)
        else:
            return xae_unwrap_guard_mv(xa_try((lambda : catch_return(lambda: (lambda v, ng: [xae_ok_sentinel, v, ng])(*(xae_dispatch_leaf(bname, arg_vals, genv)))))))
    else:
        return (xae_dispatch_pure_1(bname, arg_vals, genv), genv)

# Registers a list of builtin symbol names as descriptor closures in the global binding map.
def xae_reg_builtins(m: XaeSymMap, specs: XaeSymList) -> XaeSymMap:
    if (specs is None):
        return m
    else:
        sym_2 = head(specs)
        return xae_reg_builtins(map_put(m, sym_2, xae_make_builtin(sym_2)), tail(specs))

# Constructs a fresh full evaluator genv populated with all 115+ builtins and child-actor flag.
# Populates a symbol-to-integer dispatch table from a static alternating `#(sym code ...)` vector.
# local
def xae_put_sym_codes(v: list[Any], i: int, n: int, m: dict[str, int]) -> dict[str, int]:
    if (i >= n):
        return m
    else:
        return xae_put_sym_codes(v, al_wrap((i + 2)), n, map_put(m, al_at(v, i), al_at(v, al_wrap((i + 1)))))

# Builds the O(1) symbol-to-opcode map stored in `genv` slot 19 for `xae-eval-special-d`.
# local
def xae_make_special_map() -> dict[str, int]:
    v = cons(sym("byte"), cons(1, cons(sym("mod"), cons(2, cons(sym("*"), cons(3, cons(sym("<"), cons(4, cons(sym(">"), cons(5, cons(sym("<="), cons(6, cons(sym(">="), cons(7, cons(sym("cadr"), cons(8, cons(sym("cddr"), cons(9, cons(sym("nth"), cons(10, cons(sym("numberp"), cons(11, cons(sym("symbolp"), cons(12, cons(sym("pairp"), cons(13, cons(sym("stringp"), cons(14, cons(sym("equal"), cons(15, cons(sym("map-get"), cons(16, cons(sym("get"), cons(16, cons(sym("map-put"), cons(17, cons(sym("fx*"), cons(18, cons(sym("list"), cons(19, cons(sym("null"), cons(20, cons(sym("not"), cons(20, cons(sym("eq"), cons(21, cons(sym("funcall"), cons(22, cons(sym("apply"), cons(23, cons(sym("f64+"), cons(24, cons(sym("f64-"), cons(25, cons(sym("fx>"), cons(26, cons(sym("fx<="), cons(27, cons(sym("fx>="), cons(28, cons(sym("quote"), cons(29, cons(sym("ffi-callback"), cons(30, cons(sym("par-let"), cons(31, cons(sym("values"), cons(32, cons(sym("mv-let"), cons(33, cons(sym("bind"), cons(33, cons(sym("progn"), cons(34, cons(sym("with-arena"), cons(35, cons(sym("and"), cons(36, cons(sym("or"), cons(37, cons(sym("cond"), cons(38, cons(sym("case"), cons(39, cons(sym("lambda"), cons(40, cons(sym("let*"), cons(41, cons(sym("future"), cons(42, cons(sym("quasiquote"), cons(43, cons(sym("unquote"), cons(44, cons(sym("unquote-splicing"), cons(45, cons(sym("->>"), cons(46, cons(sym("defvar"), cons(47, cons(sym("setq"), cons(47, cons(sym("while"), cons(47, cons(sym("catch-return"), cons(48, cons(sym("return-val"), cons(49, cons(sym("export"), cons(50, cons(sym("defun"), cons(51, cons(sym("defun-local"), cons(51, cons(sym("def"), cons(51, cons(sym("def-"), cons(51, cons(sym("extern-c"), cons(51, cons(sym("export-c"), cons(51, cons(sym("defstruct"), cons(51, cons(sym("struct"), cons(51, cons(sym("data"), cons(51, cons(sym("trait"), cons(51, cons(sym("impl"), cons(51, cons(sym("pack-dyn"), cons(52, cons(sym("__xae_b_tcon_chk"), cons(53, cons(sym("__xae_b_ref_all"), cons(54, cons(sym("__xae_b_nt_ok_p"), cons(55, cons(sym("newtype"), cons(56, cons(sym("match"), cons(57, cons(sym("recv-match"), cons(58, cons(sym("if-some"), cons(59, cons(sym("when-some"), cons(59, cons(sym("if-match"), cons(60, cons(sym("when-match"), cons(60, cons(sym("module"), cons(61, cons(sym("import"), cons(62, [
        63,
        sym("__xae_b_vec"),
        64,
        sym("__xae_b_vecp"),
        64,
        sym("__xae_b_vec-len"),
        64,
        sym("__xae_b_vec-ref"),
        64,
        sym("__xae_b_vec-set"),
        64,
        sym("__xae_b_plain-vec-p"),
        64,
        sym("__xae_b_raw-f64-struct-p"),
        64,
        sym("__xae_b_raw-i64-struct-p"),
        64,
        sym("__xae_b_eq"),
        64,
        sym("__xae_b_fx="),
        64,
        sym("__xae_b_fx>="),
        64,
        sym("__xae_b_fx<"),
        64,
        sym("__xae_b_fx-"),
        64,
        sym("__xae_b_fx+"),
        64,
        sym("__xae_b_>="),
        64,
        sym("__xae_b_<"),
        64,
        sym("__xae_b_numberp"),
        64,
        sym("fxshl"),
        65,
        sym("fxshr"),
        65
    ]))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))
    return xae_put_sym_codes(v, 0, al_len(v), {})

# Constructs a fresh evaluator environment with all builtins, capability mask, and slot-19 special-form opcode map.
def xae_make_env_ex(is_child: bool) -> list[Any]:
    m0 = {}
    m1 = xae_reg_builtins(m0, [
        sym("cons"),
        sym("car"),
        sym("cdr"),
        sym("cadr"),
        sym("cddr"),
        sym("caar"),
        sym("cdar"),
        sym("list"),
        sym("null"),
        sym("not"),
        sym("pairp"),
        sym("symbolp"),
        sym("stringp"),
        sym("numberp"),
        sym("integerp"),
        sym("fixnump"),
        sym("functionp"),
        sym("eq"),
        sym("equal"),
        sym("append"),
        sym("reverse"),
        sym("length"),
        sym("nth"),
        sym("elt"),
        sym("assoc"),
        sym("member"),
        sym("+"),
        sym("-"),
        sym("*"),
        sym("/"),
        sym("mod"),
        sym("<"),
        sym(">"),
        sym("<="),
        sym(">="),
        sym("="),
        sym("string-length"),
        sym("string-ref"),
        sym("substring"),
        sym("string-append"),
        sym("string-downcase"),
        sym("sha256"),
        sym("hmac-sha256"),
        sym("bytes-sha256-slice"),
        sym("char-code"),
        sym("string-to-symbol"),
        sym("symbol-to-string"),
        sym("string-to-number"),
        sym("number-to-string"),
        sym("funcall"),
        sym("apply"),
        sym("read-file"),
        sym("mmap-file"),
        sym("write-file"),
        sym("write-stdout"),
        sym("append-file"),
        sym("read-line"),
        sym("cli-args"),
        sym("format-sexp"),
        sym("format-program"),
        sym("parse-lisp"),
        sym("print"),
        sym("print-err"),
        sym("error")
    ])
    m2 = xae_reg_builtins(m1, [
        sym("vec"),
        sym("vec-ref"),
        sym("vec-set"),
        sym("vec-len"),
        sym("vecp"),
        sym("make-map"),
        sym("map-get"),
        sym("map-put"),
        sym("map-del"),
        sym("map-has"),
        sym("map-len"),
        sym("map-keys"),
        sym("mapp"),
        sym("bytes-byte"),
        sym("bytes-u32"),
        sym("bytes-u64"),
        sym("bytes-concat"),
        sym("bytes-patch-u32"),
        sym("bytes-write-file"),
        sym("bytes-u32-at"),
        sym("bytes-u64-at"),
        sym("char-code-at"),
        sym("string-eq-at"),
        sym("string-find"),
        sym("string-join"),
        sym("fx+"),
        sym("fx-"),
        sym("fx*"),
        sym("fx/"),
        sym("fxmod"),
        sym("fx<"),
        sym("fx>"),
        sym("fx<="),
        sym("fx>="),
        sym("fx="),
        sym("fxand"),
        sym("fxor"),
        sym("fxxor"),
        sym("fxshl"),
        sym("fxshr"),
        sym("spawn"),
        sym("self"),
        sym("pidp"),
        sym("make-pid"),
        sym("send"),
        sym("recv"),
        sym("recv-timeout"),
        sym("monitor"),
        sym("node-listen"),
        sym("node-connect"),
        sym("xa-jit-call"),
        sym("sys-argv"),
        sym("sys-stat"),
        sym("sys-lstat"),
        sym("sys-readlink"),
        sym("sys-getcwd"),
        sym("sys-mkdir"),
        sym("sys-rename"),
        sym("sys-unlink"),
        sym("sys-time-ns"),
        sym("sys-wall-seconds"),
        sym("sys-readdir"),
        sym("sys-exec"),
        sym("proc-spawn"),
        sym("proc-write"),
        sym("proc-read-line"),
        sym("proc-wait"),
        sym("pmap"),
        sym("pmap-vec"),
        sym("pfold"),
        sym("force"),
        sym("futurep"),
        sym("bytes-skip-ws"),
        sym("bytes-scan-atom"),
        sym("bytes-find-byte"),
        sym("bytes-find-non-ascii"),
        sym("bytes-find-html-special"),
        sym("bytes-i64-at"),
        sym("bytes-find-byte-in"),
        sym("bytes-find-json-special"),
        sym("bytes-skip-json-ws"),
        sym("bytes-span-eq"),
        sym("strbuf-new"),
        sym("strbufp"),
        sym("strbuf-len"),
        sym("strbuf-push-byte!"),
        sym("strbuf-push-str!"),
        sym("strbuf-push-slice!"),
        sym("strbuf-push-i64!"),
        sym("strbuf-push-backref!"),
        sym("strbuf-to-str"),
        sym("strbuf-clear!"),
        sym("slice"),
        sym("slicep"),
        sym("slice-len"),
        sym("slice-ref"),
        sym("slice-to-string"),
        sym("slice-to-symbol"),
        sym("slice-eq"),
        sym("map-from-pairs"),
        sym("map-merge"),
        sym("map-fold"),
        sym("f64-vec-from-list"),
        sym("f64-vec-len"),
        sym("f64-vec-ref"),
        sym("f64-vec-set"),
        sym("f64-vec-dot"),
        sym("f64-vec-add"),
        sym("f64-vec-mul"),
        sym("f64-vec-scale"),
        sym("f64-vec-sum"),
        sym("f64-vecp"),
        sym("f64-vec-axpy"),
        sym("i64-vec-make"),
        sym("i64-vec-from-list"),
        sym("i64-vec-len"),
        sym("i64-vec-ref"),
        sym("i64-vec-set"),
        sym("i64-vec-sum"),
        sym("i64-vecp"),
        sym("f32-vec-make"),
        sym("f32-vec-from-list"),
        sym("f32-vecp"),
        sym("f32-vec-len"),
        sym("f32-vec-ref"),
        sym("f32-vec-set"),
        sym("f32-vec-dot"),
        sym("f32-vec-add"),
        sym("f32-vec-scale"),
        sym("f32-vec-sum"),
        sym("i32-vec-make"),
        sym("i32-vec-from-list"),
        sym("i32-vecp"),
        sym("i32-vec-len"),
        sym("i32-vec-ref"),
        sym("i32-vec-set"),
        sym("i32-vec-add"),
        sym("i32-vec-dot"),
        sym("i32-vec-sum"),
        sym("u8-vec-make"),
        sym("u8-vec-from-list"),
        sym("u8-vecp"),
        sym("u8-vec-len"),
        sym("u8-vec-ref"),
        sym("u8-vec-set"),
        sym("u8-vec-copy-str"),
        sym("u8-vec-copy-str-2d"),
        sym("u8-vec-blit-2d"),
        sym("u8-vec-find"),
        sym("u8-vec-sum"),
        sym("f64"),
        sym("f64->int"),
        sym("f64->str"),
        sym("f64p"),
        sym("f64+"),
        sym("f64-"),
        sym("f64*"),
        sym("f64/"),
        sym("f64sqrt"),
        sym("f64-floor"),
        sym("f64-ceil"),
        sym("f64-trunc"),
        sym("f64<"),
        sym("f64>"),
        sym("f64="),
        sym("f64-fma"),
        sym("f32-fma"),
        sym("f16-bits->f32"),
        sym("f32->f16-bits"),
        sym("pvec-empty"),
        sym("pvecp"),
        sym("pvec-len"),
        sym("pvec-ref"),
        sym("pvec-set"),
        sym("pvec-push"),
        sym("xa-pvec-ok-p"),
        sym("xa-pvec-len"),
        sym("xa-pvec-ref"),
        sym("xa-std-parse-lisp-try"),
        sym("map"),
        sym("len"),
        sym("at"),
        sym("put"),
        sym("str"),
        sym("sym"),
        sym("int"),
        sym("cat"),
        sym("sub"),
        sym("byte"),
        sym("xa-try"),
        sym("get"),
        sym("has"),
        sym("del"),
        sym("map-get-or"),
        sym("get-or"),
        sym("vec-get-or"),
        sym("pvec-get-or"),
        sym("list-head-or"),
        sym("try-parse-lisp"),
        sym("ffi-null-ptr"),
        sym("ffi-ptr-null?"),
        sym("ffi-ptr-add"),
        sym("ffi-read-bytes"),
        sym("ffi-write-bytes"),
        sym("ffi-find-json-special"),
        sym("ffi-skip-json-ws"),
        sym("ffi-read-str"),
        sym("ffi-read-cstr"),
        sym("ffi-read-i64"),
        sym("ffi-read-i64-fx"),
        sym("ffi-write-i64"),
        sym("ffi-read-i32"),
        sym("ffi-read-u32"),
        sym("ffi-write-i32"),
        sym("ffi-read-f64"),
        sym("ffi-write-f64"),
        sym("ffi-read-f32"),
        sym("ffi-write-f32"),
        sym("ffi-read-u32-be"),
        sym("ffi-write-u32-be"),
        sym("ffi-read-u64-be"),
        sym("ffi-write-u64-be"),
        sym("ffi-span-eq"),
        sym("ffi-memeq"),
        sym("ffi-copy-at"),
        sym("ffi-scan-copy-json-str"),
        sym("ffi-parse-i64-to"),
        sym("ffi-parse-f64-to"),
        sym("ffi-read-leb128-to"),
        sym("ffi-read-zigzag-to"),
        sym("ffi-read-zigzag-array"),
        sym("ffi-write-leb128"),
        sym("ffi-write-zigzag"),
        sym("ffi-write-zigzag-from"),
        sym("ffi-write-zigzag-array"),
        sym("ffi-write-i64-dec"),
        sym("ffi-read-u8"),
        sym("ffi-write-u8"),
        sym("ffi-memcpy"),
        sym("ffi-memset"),
        sym("ffi-read-f64-vec"),
        sym("ffi-read-f64-vec-into!"),
        sym("ffi-write-f64-vec"),
        sym("ffi-read-i64-vec"),
        sym("ffi-write-i64-vec"),
        sym("ffi-f64-dot-ptr"),
        sym("ffi-f64-dot-norm-ptr"),
        sym("ffi-alloc-buf"),
        sym("ffi-free-buf"),
        sym("ffi-state-get"),
        sym("ffi-state-set"),
        sym("ffi-secret-alloc"),
        sym("ffi-zeroize!"),
        sym("secret-slot-from-ffi"),
        sym("ffi-aes128-gcm-seal"),
        sym("ffi-aes128-gcm-open"),
        sym("ffi-aes256-gcm-seal"),
        sym("ffi-aes256-gcm-open"),
        sym("ffi-chacha20-poly1305-seal"),
        sym("ffi-chacha20-poly1305-open"),
        sym("ffi-sha256"),
        sym("ffi-hmac-sha256"),
        sym("sys-fd-read-ptr"),
        sym("sys-fd-read-exact-ptr"),
        sym("sys-fd-write-ptr"),
        sym("sys-fd-read-bytes"),
        sym("sys-fd-write-bytes")
    ])
    return [
        xae_t21_reg_builtins(xae_word_reg_builtins(m2)),
        0,
        {},
        {},
        is_child,
        {},
        None,
        cons(sym("env-id"), is_child),
        0,
        None,
        None,
        cons(0, {}),
        None,
        0,
        0,
        0,
        0,
        None,
        xae_caps_all(),
        xae_make_special_map()
    ]

# Removes a list of keys from a map (used to strip impure builtins from macro environments).
def xae_del_syms[K, V](m: dict[K, V], syms: list[K]) -> dict[K, V]:
    if (syms is None):
        return m
    else:
        return xae_del_syms(map_del(m, head(syms)), tail(syms))

# Constructs a sandboxed pure evaluator environment for macro expansion by stripping all IO/FS/net/actor/JIT builtins.
def xae_make_pure_env() -> list[Any]:
    env = xae_make_env_ex(None)
    bm = xae_del_syms(xae_genv_bindings(env), [
        sym("read-file"),
        sym("mmap-file"),
        sym("write-file"),
        sym("write-stdout"),
        sym("append-file"),
        sym("read-line"),
        sym("cli-args"),
        sym("print"),
        sym("print-err"),
        sym("bytes-write-file"),
        sym("spawn"),
        sym("self"),
        sym("make-pid"),
        sym("send"),
        sym("recv"),
        sym("recv-timeout"),
        sym("monitor"),
        sym("node-listen"),
        sym("node-connect"),
        sym("xa-jit-call"),
        sym("sys-argv"),
        sym("sys-stat"),
        sym("sys-lstat"),
        sym("sys-readlink"),
        sym("sys-getcwd"),
        sym("sys-mkdir"),
        sym("sys-rename"),
        sym("sys-unlink"),
        sym("sys-time-ns"),
        sym("sys-wall-seconds"),
        sym("sys-readdir"),
        sym("sys-exec"),
        sym("proc-spawn"),
        sym("proc-write"),
        sym("proc-read-line"),
        sym("proc-wait"),
        sym("xa-try"),
        sym("ffi-ptr-add"),
        sym("ffi-read-bytes"),
        sym("ffi-write-bytes"),
        sym("ffi-read-str"),
        sym("ffi-read-cstr"),
        sym("ffi-find-json-special"),
        sym("ffi-skip-json-ws"),
        sym("ffi-read-i64"),
        sym("ffi-read-i64-fx"),
        sym("ffi-write-i64"),
        sym("ffi-read-i32"),
        sym("ffi-read-u32"),
        sym("ffi-write-i32"),
        sym("ffi-read-f64"),
        sym("ffi-write-f64"),
        sym("ffi-read-f32"),
        sym("ffi-write-f32"),
        sym("ffi-read-u32-be"),
        sym("ffi-write-u32-be"),
        sym("ffi-read-u64-be"),
        sym("ffi-write-u64-be"),
        sym("ffi-span-eq"),
        sym("ffi-memeq"),
        sym("ffi-copy-at"),
        sym("ffi-scan-copy-json-str"),
        sym("ffi-parse-i64-to"),
        sym("ffi-parse-f64-to"),
        sym("ffi-read-leb128-to"),
        sym("ffi-read-zigzag-to"),
        sym("ffi-read-zigzag-array"),
        sym("ffi-write-leb128"),
        sym("ffi-write-zigzag"),
        sym("ffi-write-zigzag-from"),
        sym("ffi-write-zigzag-array"),
        sym("ffi-write-i64-dec"),
        sym("ffi-read-u8"),
        sym("ffi-write-u8"),
        sym("ffi-memcpy"),
        sym("ffi-memset"),
        sym("ffi-read-f64-vec"),
        sym("ffi-read-f64-vec-into!"),
        sym("ffi-write-f64-vec"),
        sym("ffi-read-i64-vec"),
        sym("ffi-write-i64-vec"),
        sym("ffi-f64-dot-ptr"),
        sym("ffi-f64-dot-norm-ptr"),
        sym("ffi-alloc-buf"),
        sym("ffi-free-buf"),
        sym("ffi-state-get"),
        sym("ffi-state-set"),
        sym("ffi-secret-alloc"),
        sym("ffi-zeroize!"),
        sym("secret-slot-from-ffi"),
        sym("ffi-aes128-gcm-seal"),
        sym("ffi-aes128-gcm-open"),
        sym("ffi-aes256-gcm-seal"),
        sym("ffi-aes256-gcm-open"),
        sym("ffi-chacha20-poly1305-seal"),
        sym("ffi-chacha20-poly1305-open"),
        sym("ffi-sha256"),
        sym("ffi-hmac-sha256"),
        sym("sys-fd-read-ptr"),
        sym("sys-fd-read-exact-ptr"),
        sym("sys-fd-write-ptr"),
        sym("sys-fd-read-bytes"),
        sym("sys-fd-write-bytes")
    ])
    return map_put(xae_genv_with_bindings(env, bm), 7, cons(sym("pure-env"), None))

# Constructs a fresh top-level evaluator environment with default (non-contract-checking) settings.
def xae_make_env() -> list[Any]:
    return xae_make_env_ex(None)

# Contracts (requires/ensures/decreases/refinements) are only checked when
# enabled (CLI --check-contracts), matching the compiled default.
def xae_make_env_ct() -> list[Any]:
    return xae_genv_with_ctr(xae_make_env_ex(None), True)

# Strips a single trailing newline from a caught host runtime error string for clean CLI reporting.
def xae_strip_trailing_nl(s: str) -> str:
    n = al_len(s)
    if ((n > 0) and al_num_eq(al_at(s, al_wrap((n - 1))), 10)):
        return al_sub(s, 0, al_wrap((n - 1)))
    else:
        return s

# Evaluates Alien source inside catch-return with host-guarded parsing and builtins, returning (values ok-p val-or-err new-genv).
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_try_run_ex(src: str, genv: list[Any]):
    res = catch_return(lambda: (
        lambda ptr:
            (
                lambda forms:
                    (lambda v, ng: [xae_ok_sentinel, v, ng])(*(xae_eval_program(forms, genv)))
            )((
                    (
                        lambda pr:
                            (
                                al_at(pr, 1)
                                if (vecp(pr) and al_num_eq(al_len(pr), 2) and al_eq(al_at(pr, 0), xae_ok_sentinel))
                                else return_val(pr)
                            )
                    )(al_at(ptr, 1))
                    if (vecp(ptr) and al_eq(al_at(ptr, 0), sym("ok")))
                    else xae_raise_nonl(al_at(ptr, 1))
                ))
    )(xa_try((lambda : catch_return(lambda: [xae_ok_sentinel, xae_parse_lisp(src)])))))
    if (vecp(res) and al_num_eq(al_len(res), 3) and al_eq(al_at(res, 0), xae_ok_sentinel)):
        return (True, al_at(res, 1), al_at(res, 2))
    elif (pairp(res) and al_eq(head(res), xae_err_sentinel)):
        return (None, xae_strip_trailing_nl(xae_err_text(tail(res))), genv)
    else:
        return (None, "Uncaught return-val outside catch-return", genv)

# Returns (cons t value) on success, or (cons nil err-msg) on interpreter error.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_try_run(src: str, genv: list[Any]) -> XaeTryRes:
    ok, v, _ng = xae_try_run_ex(src, genv)
    return cons(ok, v)

# Invokes a named global function with pre-parsed args inside catch-return, returning (t . val) or (nil . err).
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_try_call(genv: list[Any], fn_name: str, call_args: list[Any]) -> XaeTryRes:
    res = catch_return(lambda: (
        lambda fn:
            (lambda v, _ng: cons(xae_ok_sentinel, xae_single(v)))(*(xae_apply_tail(fn, call_args, genv)))
    )(xae_env_lookup(string_to_symbol(fn_name), None, genv)))
    if (pairp(res) and al_eq(head(res), xae_ok_sentinel)):
        return cons(True, tail(res))
    elif (pairp(res) and al_eq(head(res), xae_err_sentinel)):
        return cons(None, xae_strip_trailing_nl(xae_err_text(tail(res))))
    else:
        return cons(None, "Uncaught return-val outside catch-return")

# Parses the CLI --args string and validates it is a single proper list S-expression.
def xae_try_parse_args(args_str: str) -> XaeTryRes:
    res = catch_return(lambda: (
        lambda forms:
            (
                (
                    lambda al:
                        (xae_check_proper_list(al, "cli --args"), cons(xae_ok_sentinel, al))[-1]
                )(head(forms))
                if (pairp(forms) and (tail(forms) is None))
                else xae_raise("--args must be a single proper list S-expression")
            )
    )(xae_parse_lisp(args_str)))
    if (pairp(res) and al_eq(head(res), xae_ok_sentinel)):
        return cons(True, tail(res))
    else:
        return cons(None, xae_err_text(tail(res)))

