# [Alien pure view (python) | 209 fns, 0 structs | 3 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Valtype byte for i32 values.
def xa_obj_wasm_i32():
    return 127

# Valtype byte for i64 values.
def xa_obj_wasm_i64():
    return 126

# Valtype byte for f32 values.
def xa_obj_wasm_f32():
    return 125

# Valtype byte for f64 values.
def xa_obj_wasm_f64():
    return 124

# Block type byte for an empty (void) structured block.
def xa_obj_wasm_bt_void():
    return 64

# Prepend one byte (masked to 0..255) onto a reversed accumulator.
def xa_obj_wasm_b(x, acc):
    return cons((x & 255), acc)

# Prepend a list of literal bytes (in forward order) onto a reversed accumulator.
def xa_obj_wasm_bs(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_obj_wasm_bs(tail(xs), cons(head(xs), acc))

# Prepend an unsigned LEB128 integer (any non-negative magnitude, BigInt-safe) onto a reversed accumulator.
def xa_obj_wasm_uleb(v, acc):
    if (v < 0):
        raise RuntimeError("xa-obj-wasm: negative unsigned LEB128 immediate")
    else:
        return xa_obj_wasm_uleb_loop(v, acc)

# Emit the remaining groups after checking the unsigned LEB128 input.
def xa_obj_wasm_uleb_loop(v, acc):
    byte = (v % 128)
    rest = al_div((v - byte), 128)
    if al_num_eq(rest, 0):
        return cons(byte, acc)
    else:
        return xa_obj_wasm_uleb_loop(rest, cons((byte + 128), acc))

# Prepend a signed LEB128 integer (BigInt-safe, floored arithmetic) onto a reversed accumulator.
def xa_obj_wasm_sleb(v, acc):
    byte = (v % 128)
    rest = al_div((v - byte), 128)
    sign = (byte & 64)
    if ((al_num_eq(rest, 0) and al_num_eq(sign, 0)) or (al_num_eq(rest, -1) and al_num_eq(sign, 64))):
        return cons(byte, acc)
    else:
        return xa_obj_wasm_sleb(rest, cons((byte + 128), acc))

# Normalize a raw 64-bit bit pattern for the signed LEB128 representation.
def xa_obj_wasm_norm_i64(v):
    if ((v >= -9223372036854775808) and (v < 9223372036854775808)):
        return v
    else:
        m = (v % 18446744073709551616)
        if (m >= 9223372036854775808):
            return (m - 18446744073709551616)
        else:
            return m

# Normalize an integer into the signed 32-bit range.
def xa_obj_wasm_norm_i32(v):
    m = (v % 4294967296)
    if (m >= 2147483648):
        return (m - 4294967296)
    else:
        return m

# Prepend a little-endian fixed-width unsigned integer of `n` bytes onto a reversed accumulator.
def xa_obj_wasm_le(v, n, acc):
    if (n <= 0):
        return acc
    else:
        byte = (v % 256)
        return xa_obj_wasm_le(al_div((v - byte), 256), al_wrap((n - 1)), cons(byte, acc))

# Prepend the raw bytes of a string (length-prefixed as a wasm `name`) onto a reversed accumulator.
def xa_obj_wasm_name(s, acc):
    return xa_obj_wasm_str_bytes(s, 0, al_len(s), xa_obj_wasm_uleb(al_len(s), acc))

# Prepend the bytes of `s[i..n)` onto a reversed accumulator.
def xa_obj_wasm_str_bytes(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_obj_wasm_str_bytes(s, al_wrap((i + 1)), n, cons(al_at(s, i), acc))

# Prepend a forward byte list onto a reversed accumulator (alias of xa-obj-wasm-bs for clarity at call sites).
def xa_obj_wasm_fwd(xs, acc):
    return xa_obj_wasm_bs(xs, acc)

# Return the length of a list without Stage-0 recursion.
def xa_obj_wasm_len(xs):
    return xa_obj_wasm_len_loop(xs, 0)

# Tail-recursive list length counter.
def xa_obj_wasm_len_loop(xs, n):
    if (xs is None):
        return n
    else:
        return xa_obj_wasm_len_loop(tail(xs), al_wrap((n + 1)))

# Reverse a list (forward bytes from a reversed accumulator).
def xa_obj_wasm_rev(xs):
    return reverse(xs)

# Emit a one-byte opcode.
def xa_obj_wasm_op(code, acc):
    return cons(code, acc)

# Emit an opcode followed by one unsigned LEB immediate (local/global/func/label indices).
def xa_obj_wasm_op_u(code, x, acc):
    return xa_obj_wasm_uleb(x, cons(code, acc))

# Emit an opcode followed by two unsigned LEB immediates (call_indirect, memarg).
def xa_obj_wasm_op_uu(code, x, y, acc):
    return xa_obj_wasm_uleb(y, xa_obj_wasm_uleb(x, cons(code, acc)))

# Emit `i32.const v`.
def xa_obj_wasm_i32_const(v, acc):
    return xa_obj_wasm_sleb(xa_obj_wasm_norm_i32(v), cons(65, acc))

# Emit `i64.const v`.
def xa_obj_wasm_i64_const(v, acc):
    return xa_obj_wasm_sleb(xa_obj_wasm_norm_i64(v), cons(66, acc))

# Emit `f64.const` from a raw 64-bit IEEE bit pattern (any integer; normalized to u64 little-endian).
def xa_obj_wasm_f64_const_bits(bits, acc):
    return xa_obj_wasm_le((bits % 18446744073709551616), 8, cons(68, acc))

# Emit `f32.const` from a raw 32-bit IEEE bit pattern.
def xa_obj_wasm_f32_const_bits(bits, acc):
    return xa_obj_wasm_le((bits % 4294967296), 4, cons(67, acc))

# Emit `local.get i`.
def xa_obj_wasm_local_get(i, acc):
    return xa_obj_wasm_uleb(i, cons(32, acc))

# Emit `local.set i`.
def xa_obj_wasm_local_set(i, acc):
    return xa_obj_wasm_uleb(i, cons(33, acc))

# Emit `local.tee i`.
def xa_obj_wasm_local_tee(i, acc):
    return xa_obj_wasm_uleb(i, cons(34, acc))

# Emit `global.get i`.
def xa_obj_wasm_global_get(i, acc):
    return xa_obj_wasm_uleb(i, cons(35, acc))

# Emit `global.set i`.
def xa_obj_wasm_global_set(i, acc):
    return xa_obj_wasm_uleb(i, cons(36, acc))

# Emit `call f`.
def xa_obj_wasm_call(f, acc):
    return xa_obj_wasm_uleb(f, cons(16, acc))

# Emit `return_call f` (tail-call proposal).
def xa_obj_wasm_return_call(f, acc):
    return xa_obj_wasm_uleb(f, cons(18, acc))

# Emit `call_indirect type table0`.
def xa_obj_wasm_call_indirect(ty, acc):
    return cons(0, xa_obj_wasm_uleb(ty, cons(17, acc)))

# Emit `return_call_indirect type table0` (tail-call proposal).
def xa_obj_wasm_return_call_indirect(ty, acc):
    return cons(0, xa_obj_wasm_uleb(ty, cons(19, acc)))

# Emit `br depth`.
def xa_obj_wasm_br(d, acc):
    return xa_obj_wasm_uleb(d, cons(12, acc))

# Emit `br_if depth`.
def xa_obj_wasm_br_if(d, acc):
    return xa_obj_wasm_uleb(d, cons(13, acc))

# Emit `br_table` with a forward list of label depths and a default depth.
def xa_obj_wasm_br_table(depths, dflt, acc):
    return xa_obj_wasm_uleb(dflt, xa_obj_wasm_br_table_loop(depths, xa_obj_wasm_uleb(xa_obj_wasm_len(depths), cons(14, acc))))

# Emit each br_table target depth.
def xa_obj_wasm_br_table_loop(ds, acc):
    if (ds is None):
        return acc
    else:
        return xa_obj_wasm_br_table_loop(tail(ds), xa_obj_wasm_uleb(head(ds), acc))

# Emit `block` with a block type byte (64 = void, or a valtype byte).
def xa_obj_wasm_block(bt, acc):
    return cons(bt, cons(2, acc))

# Emit `loop` with a block type byte.
def xa_obj_wasm_loop(bt, acc):
    return cons(bt, cons(3, acc))

# Emit `if` with a block type byte.
def xa_obj_wasm_if(bt, acc):
    return cons(bt, cons(4, acc))

# Emit `else`.
def xa_obj_wasm_else(acc):
    return cons(5, acc)

# Emit `end`.
def xa_obj_wasm_end(acc):
    return cons(11, acc)

# Emit `return`.
def xa_obj_wasm_return(acc):
    return cons(15, acc)

# Emit `unreachable`.
def xa_obj_wasm_unreachable(acc):
    return cons(0, acc)

# Emit `drop`.
def xa_obj_wasm_drop(acc):
    return cons(26, acc)

# Emit `select` (numeric operands).
def xa_obj_wasm_select(acc):
    return cons(27, acc)

# Emit a load/store opcode with memarg (align log2, offset).
def xa_obj_wasm_mem(code, align, off, acc):
    return xa_obj_wasm_uleb(off, xa_obj_wasm_uleb(align, cons(code, acc)))

# Emit `memory.size 0`.
def xa_obj_wasm_memory_size(acc):
    return cons(0, cons(63, acc))

# Emit `memory.grow 0`.
def xa_obj_wasm_memory_grow(acc):
    return cons(0, cons(64, acc))

# Emit a 0xFC-prefixed opcode (saturating truncation and bulk memory) with sub-opcode `sub`.
def xa_obj_wasm_fc(sub, acc):
    return xa_obj_wasm_uleb(sub, cons(252, acc))

# Emit a 0xFD-prefixed SIMD128 opcode with sub-opcode `sub` (ULEB-encoded, so sub-opcodes >= 128 take two bytes).
def xa_obj_wasm_simd(sub, acc):
    return xa_obj_wasm_uleb(sub, cons(253, acc))

# Emit a SIMD128 lane instruction (`extract_lane` / `replace_lane`) with its one-byte lane index.
def xa_obj_wasm_simd_lane(sub, lane, acc):
    return cons((lane & 255), xa_obj_wasm_simd(sub, acc))

# Emit `v128.const` (or `i8x16.shuffle` when sub is 13) followed by the 16 raw immediate bytes of list bs.
def xa_obj_wasm_simd_bytes(sub, bs, acc):
    return xa_obj_wasm_bs(bs, xa_obj_wasm_simd(sub, acc))

# Emit `memory.copy 0 0`.
def xa_obj_wasm_memory_copy(acc):
    return cons(0, cons(0, xa_obj_wasm_fc(10, acc)))

# Emit `memory.fill 0`.
def xa_obj_wasm_memory_fill(acc):
    return cons(0, xa_obj_wasm_fc(11, acc))

# Emit legacy-EH `try` with a block type.
def xa_obj_wasm_try(bt, acc):
    return cons(bt, cons(6, acc))

# Emit legacy-EH `catch tag`.
def xa_obj_wasm_catch(tag, acc):
    return xa_obj_wasm_uleb(tag, cons(7, acc))

# Emit legacy-EH `catch_all`.
def xa_obj_wasm_catch_all(acc):
    return cons(25, acc)

# Emit legacy-EH `throw tag`.
def xa_obj_wasm_throw(tag, acc):
    return xa_obj_wasm_uleb(tag, cons(8, acc))

# Emit legacy-EH `rethrow depth`.
def xa_obj_wasm_rethrow(d, acc):
    return xa_obj_wasm_uleb(d, cons(9, acc))

# Fetch an alist entry value from a module spec, or nil.
def xa_obj_wasm_spec_get(spec, k):
    if (spec is None):
        return None
    elif al_eq(head(head(spec)), k):
        return tail(head(spec))
    else:
        return xa_obj_wasm_spec_get(tail(spec), k)

# Prepend a vector of valtypes (length-prefixed) onto a reversed accumulator.
def xa_obj_wasm_valtypes(vs, acc):
    return xa_obj_wasm_bs(vs, xa_obj_wasm_uleb(xa_obj_wasm_len(vs), acc))

# Encode the type section entries.
def xa_obj_wasm_enc_types(ts, acc):
    if (ts is None):
        return acc
    else:
        t0 = head(ts)
        return xa_obj_wasm_enc_types(tail(ts), xa_obj_wasm_valtypes(nth(1, t0), xa_obj_wasm_valtypes(nth(0, t0), cons(96, acc))))

# Encode function import entries.
def xa_obj_wasm_enc_imports(is_, acc):
    if (is_ is None):
        return acc
    else:
        i0 = head(is_)
        return xa_obj_wasm_enc_imports(tail(is_), xa_obj_wasm_uleb(nth(2, i0), cons(0, xa_obj_wasm_name(nth(1, i0), xa_obj_wasm_name(nth(0, i0), acc)))))

# Validate non-shared linear memory limits (1 <= mn <= mx <= 65536).
def xa_obj_wasm_check_mem_limits(mn, mx):
    if ((not numberp(mn)) or (mn < 1)):
        raise RuntimeError(("xa-obj-wasm: invalid memory min pages " + str(mn)))
    elif ((not numberp(mx)) or (mx < mn) or (mx > 65536)):
        raise RuntimeError(("xa-obj-wasm: invalid memory max pages " + str(mx) + " (min " + str(mn) + ")"))
    else:
        return True

# Encode one non-shared linear memory import `(module field min max)` (kind 0x02, limits flag 0x01 = min+max).
def xa_obj_wasm_enc_mem_import(mi, acc):
    md = nth(0, mi)
    fl = nth(1, mi)
    mn = nth(2, mi)
    mx = nth(3, mi)
    if ((not stringp(md)) or al_num_eq(al_len(md), 0)):
        raise RuntimeError("xa-obj-wasm: mem-import module must be a non-empty string")
    elif ((not stringp(fl)) or al_num_eq(al_len(fl), 0)):
        raise RuntimeError("xa-obj-wasm: mem-import field must be a non-empty string")
    else:
        xa_obj_wasm_check_mem_limits(mn, mx)
        return xa_obj_wasm_limits(mn, mx, cons(2, xa_obj_wasm_name(fl, xa_obj_wasm_name(md, acc))))

# Encode the function section (type index per defined function).
def xa_obj_wasm_enc_funcsec(fs, acc):
    if (fs is None):
        return acc
    else:
        return xa_obj_wasm_enc_funcsec(tail(fs), xa_obj_wasm_uleb(nth(0, head(fs)), acc))

# Encode resizable limits (min, optional max).
def xa_obj_wasm_limits(mn, mx, acc):
    if (mx is None):
        return xa_obj_wasm_uleb(mn, cons(0, acc))
    else:
        return xa_obj_wasm_uleb(mx, xa_obj_wasm_uleb(mn, cons(1, acc)))

# Encode global entries.
def xa_obj_wasm_enc_globals(gs, acc):
    if (gs is None):
        return acc
    else:
        g = head(gs)
        return xa_obj_wasm_enc_globals(tail(gs), cons(11, xa_obj_wasm_bs(nth(2, g), cons((1 if al_truthy(nth(1, g)) else 0), cons(nth(0, g), acc)))))

# Reject duplicate names across all export kinds before producing an invalid module.
def xa_obj_wasm_check_exports(es, seen):
    if (es is None):
        return True
    else:
        name = nth(0, head(es))
        if (name in seen):
            raise RuntimeError(("unsupported on wasm32: duplicate export name " + name))
        else:
            return xa_obj_wasm_check_exports(tail(es), map_put(seen, name, True))

# Encode export entries.
def xa_obj_wasm_enc_exports(es, acc):
    if (es is None):
        return acc
    else:
        e = head(es)
        return xa_obj_wasm_enc_exports(tail(es), xa_obj_wasm_uleb(nth(2, e), cons(nth(1, e), xa_obj_wasm_name(nth(0, e), acc))))

# Encode a list of unsigned indices (length-prefixed).
def xa_obj_wasm_idx_vec(xs, acc):
    return xa_obj_wasm_idx_loop(xs, xa_obj_wasm_uleb(xa_obj_wasm_len(xs), acc))

# Encode each index of an index vector.
def xa_obj_wasm_idx_loop(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_obj_wasm_idx_loop(tail(xs), xa_obj_wasm_uleb(head(xs), acc))

# Encode active element segments for table 0 (flags 0, i32.const offset).
def xa_obj_wasm_enc_elems(es, acc):
    if (es is None):
        return acc
    else:
        e = head(es)
        return xa_obj_wasm_enc_elems(tail(es), xa_obj_wasm_idx_vec(nth(1, e), cons(11, xa_obj_wasm_i32_const(nth(0, e), cons(0, acc)))))

# Encode active data segments for memory 0 (flags 0, i32.const offset).
def xa_obj_wasm_enc_datas(ds, acc):
    if (ds is None):
        return acc
    else:
        d = head(ds)
        bs = nth(1, d)
        return xa_obj_wasm_enc_datas(tail(ds), xa_obj_wasm_bs(bs, xa_obj_wasm_uleb(xa_obj_wasm_len(bs), cons(11, xa_obj_wasm_i32_const(nth(0, d), cons(0, acc))))))

# Compress a list of local valtypes into (count type) runs (reversed run list).
def xa_obj_wasm_local_runs(ls, cur, cnt, acc):
    if (ls is None):
        if (cnt > 0):
            return cons([cnt, cur], acc)
        else:
            return acc
    elif ((cnt > 0) and al_equal(head(ls), cur)):
        return xa_obj_wasm_local_runs(tail(ls), cur, al_wrap((cnt + 1)), acc)
    else:
        return xa_obj_wasm_local_runs(tail(ls), head(ls), 1, (cons([cnt, cur], acc) if (cnt > 0) else acc))

# Encode local declaration runs (already in forward order).
def xa_obj_wasm_enc_local_runs(rs, acc):
    if (rs is None):
        return acc
    else:
        return xa_obj_wasm_enc_local_runs(tail(rs), cons(nth(1, head(rs)), xa_obj_wasm_uleb(nth(0, head(rs)), acc)))

# Encode one function body (locals + instructions + end) as a size-prefixed entry.
def xa_obj_wasm_enc_body(f, acc):
    runs = reverse(xa_obj_wasm_local_runs(nth(1, f), 0, 0, None))
    hdr = xa_obj_wasm_enc_local_runs(runs, xa_obj_wasm_uleb(xa_obj_wasm_len(runs), None))
    body = nth(2, f)
    sz = al_wrap((al_wrap((xa_obj_wasm_len(hdr) + xa_obj_wasm_len(body))) + 1))
    return cons(11, xa_obj_wasm_bs(body, xa_obj_wasm_bs(reverse(hdr), xa_obj_wasm_uleb(sz, acc))))

# Encode all function bodies of the code section.
def xa_obj_wasm_enc_code(fs, acc):
    if (fs is None):
        return acc
    else:
        return xa_obj_wasm_enc_code(tail(fs), xa_obj_wasm_enc_body(head(fs), acc))

# Compute exact Code-section-relative `(code-start . code-len)` byte spans for each function body in `fs`.
def xa_obj_wasm_code_spans_loop(fs, off, acc):
    if (fs is None):
        return reverse(acc)
    else:
        f = head(fs)
        runs = reverse(xa_obj_wasm_local_runs(nth(1, f), 0, 0, None))
        hdr = xa_obj_wasm_enc_local_runs(runs, xa_obj_wasm_uleb(xa_obj_wasm_len(runs), None))
        hlen = xa_obj_wasm_len(hdr)
        blen = xa_obj_wasm_len(nth(2, f))
        sz = al_wrap((al_wrap((hlen + blen)) + 1))
        suleb = xa_obj_wasm_len(xa_obj_wasm_uleb(sz, None))
        cstart = al_wrap((al_wrap((off + suleb)) + hlen))
        clen = al_wrap((blen + 1))
        return xa_obj_wasm_code_spans_loop(tail(fs), al_wrap((al_wrap((off + suleb)) + sz)), cons(cons(cstart, clen), acc))

# Return Code-section-relative `(code-start . code-len)` byte spans for all function bodies `fs` (WebAssembly DWARF PCs).
def xa_obj_wasm_code_spans(fs):
    return xa_obj_wasm_code_spans_loop(fs, xa_obj_wasm_len(xa_obj_wasm_uleb(xa_obj_wasm_len(fs), None)), None)

# Encode the function-name subsection entries (index, name); a nil name leaves that function unnamed.
def xa_obj_wasm_enc_fnames(ns, i, acc):
    if (ns is None):
        return acc
    elif (head(ns) is None):
        return xa_obj_wasm_enc_fnames(tail(ns), al_wrap((i + 1)), acc)
    else:
        return xa_obj_wasm_enc_fnames(tail(ns), al_wrap((i + 1)), xa_obj_wasm_name(head(ns), xa_obj_wasm_uleb(i, acc)))

# Number of non-nil names in ns.
def xa_obj_wasm_named_count(ns, n):
    if (ns is None):
        return n
    elif (head(ns) is None):
        return xa_obj_wasm_named_count(tail(ns), n)
    else:
        return xa_obj_wasm_named_count(tail(ns), al_wrap((n + 1)))

# Append a section `(id size content)` given its REVERSED content accumulator; skipped when `emit-p` is nil.
def xa_obj_wasm_section(id, content_rev, emit_p, acc):
    if (not al_truthy(emit_p)):
        return acc
    else:
        return xa_obj_wasm_bs(reverse(content_rev), xa_obj_wasm_uleb(xa_obj_wasm_len(content_rev), cons(id, acc)))

# Encode a module spec alist into the forward byte list of a binary .wasm module.
def xa_obj_wasm_emit(spec):
    types = xa_obj_wasm_spec_get(spec, sym("types"))
    imports = xa_obj_wasm_spec_get(spec, sym("imports"))
    funcs = xa_obj_wasm_spec_get(spec, sym("funcs"))
    table = xa_obj_wasm_spec_get(spec, sym("table"))
    memory = xa_obj_wasm_spec_get(spec, sym("memory"))
    mem_import = xa_obj_wasm_spec_get(spec, sym("mem-import"))
    _ = (
        raise_err("xa-obj-wasm: cannot both import and define linear memory")
        if ((not (memory is None)) and (not (mem_import is None)))
        else True
    )
    __2 = (True if (memory is None) else xa_obj_wasm_check_mem_limits(nth(0, memory), nth(1, memory)))
    imp_cnt = al_wrap((xa_obj_wasm_len(imports) + (0 if (mem_import is None) else 1)))
    imp_body = (
        None
        if al_num_eq(imp_cnt, 0)
        else (
            lambda b0:
                (b0 if (mem_import is None) else xa_obj_wasm_enc_mem_import(mem_import, b0))
        )(xa_obj_wasm_enc_imports(imports, xa_obj_wasm_uleb(imp_cnt, None)))
    )
    tags = xa_obj_wasm_spec_get(spec, sym("tags"))
    globals = xa_obj_wasm_spec_get(spec, sym("globals"))
    exports = xa_obj_wasm_spec_get(spec, sym("exports"))
    __3 = xa_obj_wasm_check_exports(exports, {})
    start = xa_obj_wasm_spec_get(spec, sym("start"))
    elems = xa_obj_wasm_spec_get(spec, sym("elems"))
    datas = xa_obj_wasm_spec_get(spec, sym("datas"))
    names = xa_obj_wasm_spec_get(spec, sym("names"))
    __4 = (
        raise_err("wasm name section: function index out of range")
        if (xa_obj_wasm_len(names) > al_wrap((xa_obj_wasm_len(imports) + xa_obj_wasm_len(funcs))))
        else True
    )
    customs = xa_obj_wasm_spec_get(spec, sym("customs"))
    a0 = xa_obj_wasm_bs([0, 97, 115, 109, 1, 0, 0, 0], None)
    a1 = xa_obj_wasm_section(1, xa_obj_wasm_enc_types(types, xa_obj_wasm_uleb(xa_obj_wasm_len(types), None)), al_bool((not (types is None))), a0)
    a2 = xa_obj_wasm_section(2, imp_body, al_bool((imp_cnt > 0)), a1)
    a3 = xa_obj_wasm_section(3, xa_obj_wasm_enc_funcsec(funcs, xa_obj_wasm_uleb(xa_obj_wasm_len(funcs), None)), al_bool((not (funcs is None))), a2)
    a4 = xa_obj_wasm_section(4, (None if (table is None) else xa_obj_wasm_limits(nth(0, table), nth(1, table), [112, 1])), al_bool((not (table is None))), a3)
    a5 = xa_obj_wasm_section(5, (None if (memory is None) else xa_obj_wasm_limits(nth(0, memory), nth(1, memory), [1])), al_bool((not (memory is None))), a4)
    a5t = xa_obj_wasm_section(13, xa_obj_wasm_enc_tags(tags, xa_obj_wasm_uleb(xa_obj_wasm_len(tags), None)), al_bool((not (tags is None))), a5)
    a6 = xa_obj_wasm_section(6, xa_obj_wasm_enc_globals(globals, xa_obj_wasm_uleb(xa_obj_wasm_len(globals), None)), al_bool((not (globals is None))), a5t)
    a7 = xa_obj_wasm_section(7, xa_obj_wasm_enc_exports(exports, xa_obj_wasm_uleb(xa_obj_wasm_len(exports), None)), al_bool((not (exports is None))), a6)
    a8 = xa_obj_wasm_section(8, (None if (start is None) else xa_obj_wasm_uleb(start, None)), al_bool((not (start is None))), a7)
    a9 = xa_obj_wasm_section(9, xa_obj_wasm_enc_elems(elems, xa_obj_wasm_uleb(xa_obj_wasm_len(elems), None)), al_bool((not (elems is None))), a8)
    a10 = xa_obj_wasm_section(10, xa_obj_wasm_enc_code(funcs, xa_obj_wasm_uleb(xa_obj_wasm_len(funcs), None)), al_bool((not (funcs is None))), a9)
    a11 = xa_obj_wasm_section(11, xa_obj_wasm_enc_datas(datas, xa_obj_wasm_uleb(xa_obj_wasm_len(datas), None)), al_bool((not (datas is None))), a10)
    __th_1 = (
        a11
        if (names is None)
        else (
            lambda sub:
                (
                    lambda sub1:
                        (
                            lambda content:
                                xa_obj_wasm_section(0, xa_obj_wasm_bs(reverse(sub1), content), True, a11)
                        )(xa_obj_wasm_name("name", None))
                )(xa_obj_wasm_bs(reverse(sub), xa_obj_wasm_uleb(xa_obj_wasm_len(sub), [1])))
        )(xa_obj_wasm_enc_fnames(names, 0, xa_obj_wasm_uleb(xa_obj_wasm_named_count(names, 0), None)))
    )
    __th_2 = xa_obj_wasm_enc_customs(customs, __th_1)
    return reverse(__th_2)

# Append custom sections (name, raw string payload).
def xa_obj_wasm_enc_customs(cs, acc):
    if (cs is None):
        return acc
    else:
        c = head(cs)
        return xa_obj_wasm_enc_customs(tail(cs), xa_obj_wasm_section(0, xa_obj_wasm_str_bytes(nth(1, c), 0, al_len(nth(1, c)), xa_obj_wasm_name(nth(0, c), None)), True, acc))

# Encode exception tag entries (attribute 0 = exception, function type index).
def xa_obj_wasm_enc_tags(ts, acc):
    if (ts is None):
        return acc
    else:
        return xa_obj_wasm_enc_tags(tail(ts), xa_obj_wasm_uleb(head(ts), cons(0, acc)))

# Immediate shape of an opcode: 0 none, 1 one LEB, 2 two LEBs, 3 one raw byte, 4 and 8 raw bytes, 9 br_table,
# 10 the 0xFC prefix, 11 the 0xFD prefix, -1 unknown.
def xa_obj_wasm_pp_shape(op):
    if ((op <= 1) or
        al_num_eq(op, 5) or
        al_num_eq(op, 11) or
        al_num_eq(op, 15) or
        al_num_eq(op, 25) or
        al_num_eq(op, 26) or
        al_num_eq(op, 27)):
        return 0
    elif (((op >= 2) and (op <= 4)) or al_num_eq(op, 6)):
        return 1
    elif (((op >= 7) and (op <= 9)) or
        al_num_eq(op, 12) or
        al_num_eq(op, 13) or
        al_num_eq(op, 16) or
        al_num_eq(op, 18)):
        return 1
    elif al_num_eq(op, 14):
        return 9
    elif (al_num_eq(op, 17) or al_num_eq(op, 19)):
        return 2
    elif ((op >= 32) and (op <= 38)):
        return 1
    elif ((op >= 40) and (op <= 62)):
        return 2
    elif (al_num_eq(op, 63) or al_num_eq(op, 64)):
        return 3
    elif (al_num_eq(op, 65) or al_num_eq(op, 66)):
        return 1
    elif al_num_eq(op, 67):
        return 4
    elif al_num_eq(op, 68):
        return 8
    elif ((op >= 69) and (op <= 196)):
        return 0
    elif al_num_eq(op, 208):
        return 3
    elif al_num_eq(op, 209):
        return 0
    elif al_num_eq(op, 210):
        return 1
    elif al_num_eq(op, 252):
        return 10
    elif al_num_eq(op, 253):
        return 11
    else:
        return -1

# Read one unsigned LEB128 from a forward byte list, returning (value . rest).
def xa_obj_wasm_pp_uleb(xs, v, sh):
    b = head(xs)
    if al_num_eq((b & 128), 0):
        return cons((v + (b * sh)), tail(xs))
    else:
        return xa_obj_wasm_pp_uleb(tail(xs), (v + ((b & 127) * sh)), (sh * 128))

# Copy one LEB128 (signed or unsigned) from xs onto the reversed accumulator, returning (rest . acc).
def xa_obj_wasm_pp_copy_leb(xs, acc):
    if al_num_eq((head(xs) & 128), 0):
        return cons(tail(xs), cons(head(xs), acc))
    else:
        return xa_obj_wasm_pp_copy_leb(tail(xs), cons(head(xs), acc))

# Copy n raw bytes from xs onto the reversed accumulator, returning (rest . acc).
def xa_obj_wasm_pp_copy_n(xs, n, acc):
    if (n <= 0):
        return cons(xs, acc)
    else:
        return xa_obj_wasm_pp_copy_n(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))

# Copy k LEB128 values from xs onto the reversed accumulator, returning (rest . acc).
def xa_obj_wasm_pp_copy_lebs(xs, k, acc):
    if (k <= 0):
        return cons(xs, acc)
    else:
        r = xa_obj_wasm_pp_copy_leb(xs, acc)
        return xa_obj_wasm_pp_copy_lebs(head(r), al_wrap((k - 1)), tail(r))

# Copy the immediates after the sub-opcode of a 0xFD SIMD128 instruction: a memarg (2 LEBs) for the loads and
# stores 0..11 and 92..93, a memarg plus a lane byte for the lane loads/stores 84..91, 16 raw bytes for `v128.const`
# (12) and `i8x16.shuffle` (13), a lane byte for `extract_lane`/`replace_lane` (21..34), and none for the rest.
def xa_obj_wasm_pp_copy_simd(sub, xs, acc):
    if ((sub <= 11) or al_num_eq(sub, 92) or al_num_eq(sub, 93)):
        return xa_obj_wasm_pp_copy_lebs(xs, 2, acc)
    elif (al_num_eq(sub, 12) or al_num_eq(sub, 13)):
        return xa_obj_wasm_pp_copy_n(xs, 16, acc)
    elif ((sub >= 21) and (sub <= 34)):
        return xa_obj_wasm_pp_copy_n(xs, 1, acc)
    elif ((sub >= 84) and (sub <= 91)):
        r = xa_obj_wasm_pp_copy_lebs(xs, 2, acc)
        return xa_obj_wasm_pp_copy_n(head(r), 1, tail(r))
    elif (sub <= 255):
        return cons(xs, acc)
    else:
        raise RuntimeError(("xa-obj-wasm: undecodable SIMD128 opcode " + str(sub)))

# Copy the immediates of a 0xFC (bulk memory, saturating truncation) or 0xFD (SIMD128) instruction.
def xa_obj_wasm_pp_copy_prefixed(op, xs, acc):
    sv = xa_obj_wasm_pp_uleb(xs, 0, 1)
    sub = head(sv)
    r = xa_obj_wasm_pp_copy_leb(xs, acc)
    if (al_num_eq(op, 252) and (sub <= 7)):
        return r
    elif (al_num_eq(op, 252) and al_num_eq(sub, 8)):
        r2 = xa_obj_wasm_pp_copy_leb(head(r), tail(r))
        return xa_obj_wasm_pp_copy_n(head(r2), 1, tail(r2))
    elif (al_num_eq(op, 252) and al_num_eq(sub, 9)):
        return xa_obj_wasm_pp_copy_leb(head(r), tail(r))
    elif (al_num_eq(op, 252) and al_num_eq(sub, 10)):
        return xa_obj_wasm_pp_copy_n(head(r), 2, tail(r))
    elif (al_num_eq(op, 252) and al_num_eq(sub, 11)):
        return xa_obj_wasm_pp_copy_n(head(r), 1, tail(r))
    elif al_num_eq(op, 253):
        return xa_obj_wasm_pp_copy_simd(sub, head(r), tail(r))
    else:
        raise RuntimeError(("xa-obj-wasm: undecodable prefixed opcode " + str(op) + " " + str(sub)))

# Copy the immediates of opcode op (already consumed) from xs onto acc by its shape, returning (rest . acc).
def xa_obj_wasm_pp_copy_imm(op, xs, acc):
    sh = xa_obj_wasm_pp_shape(op)
    if al_num_eq(sh, 0):
        return cons(xs, acc)
    elif al_num_eq(sh, 1):
        return xa_obj_wasm_pp_copy_leb(xs, acc)
    elif al_num_eq(sh, 2):
        return xa_obj_wasm_pp_copy_lebs(xs, 2, acc)
    elif al_num_eq(sh, 3):
        return xa_obj_wasm_pp_copy_n(xs, 1, acc)
    elif (al_num_eq(sh, 4) or al_num_eq(sh, 8)):
        return xa_obj_wasm_pp_copy_n(xs, sh, acc)
    elif al_num_eq(sh, 9):
        return xa_obj_wasm_pp_copy_lebs(xs, al_wrap((head(xa_obj_wasm_pp_uleb(xs, 0, 1)) + 2)), acc)
    elif (sh >= 10):
        return xa_obj_wasm_pp_copy_prefixed(op, xs, acc)
    else:
        raise RuntimeError(("xa-obj-wasm: undecodable opcode " + str(op)))

# Increment the integer count of key k in map m.
def xa_obj_wasm_pp_inc(m, k):
    c = m.get(k)
    return map_put(m, k, (1 if (c is None) else al_wrap((c + 1))))

# True when body stream item `x` is a zero-width `(dbg src)` marker.
def xa_obj_wasm_pp_dbg_p(x):
    return (pairp(x) and al_eq(head(x), sym("dbg")))

# Strip leading `(dbg src)` markers from forward stream `xs` onto `acc`, returning `(rest . acc)`.
def xa_obj_wasm_pp_skip_dbg(xs, acc):
    if (pairp(xs) and al_truthy(xa_obj_wasm_pp_dbg_p(head(xs)))):
        return xa_obj_wasm_pp_skip_dbg(tail(xs), cons(head(xs), acc))
    else:
        return cons(xs, acc)

# Invert the top non-debug comparison opcode on reversed accumulator `acc`, preserving leading `(dbg src)` markers.
def xa_obj_wasm_pp_inv_top(acc):
    return xa_obj_wasm_pp_inv_top_loop(acc, None)

# Inner loop of `xa-obj-wasm-pp-inv-top` collecting skipped `(dbg src)` markers in `ds`.
def xa_obj_wasm_pp_inv_top_loop(acc, ds):
    if (pairp(acc) and al_truthy(xa_obj_wasm_pp_dbg_p(head(acc)))):
        return xa_obj_wasm_pp_inv_top_loop(tail(acc), cons(head(acc), ds))
    else:
        return xa_obj_wasm_pp_revcat(ds, cons(xa_obj_wasm_pp_inv_cmp(head(acc)), tail(acc)))

# Drop the top non-debug opcode on reversed accumulator `acc`, preserving leading `(dbg src)` markers.
def xa_obj_wasm_pp_drop_top(acc):
    return xa_obj_wasm_pp_drop_top_loop(acc, None)

# Inner loop of `xa-obj-wasm-pp-drop-top` collecting skipped `(dbg src)` markers in `ds`.
def xa_obj_wasm_pp_drop_top_loop(acc, ds):
    if (pairp(acc) and al_truthy(xa_obj_wasm_pp_dbg_p(head(acc)))):
        return xa_obj_wasm_pp_drop_top_loop(tail(acc), cons(head(acc), ds))
    else:
        return xa_obj_wasm_pp_revcat(ds, tail(acc))

# Scan local reads and writes, trap branches, and the last opcode before rewriting a forward body.
def xa_obj_wasm_pp_scan(xs, gets, writes, ntbr, last):
    if (xs is None):
        return [gets, writes, ntbr, last]
    elif pairp(head(xs)):
        if al_eq(head(head(xs)), sym("tbr")):
            return xa_obj_wasm_pp_scan(tail(xs), gets, writes, al_wrap((ntbr + 1)), -1)
        elif al_eq(head(head(xs)), sym("dbg")):
            return xa_obj_wasm_pp_scan(tail(xs), gets, writes, ntbr, last)
        else:
            raise RuntimeError(("xa-obj-wasm: unexpected body placeholder " + str(head(xs))))
    elif ((head(xs) >= 32) and (head(xs) <= 34)):
        r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
        if al_num_eq(head(xs), 32):
            return xa_obj_wasm_pp_scan(tail(r), xa_obj_wasm_pp_inc(gets, head(r)), writes, ntbr, 32)
        else:
            return xa_obj_wasm_pp_scan(tail(r), gets, xa_obj_wasm_pp_inc(writes, head(r)), ntbr, head(xs))
    else:
        return xa_obj_wasm_pp_scan(head(xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), None)), gets, writes, ntbr, head(xs))

# End of a straight-line region. Trap placeholders only side-exit; they cannot enter another region in this body.
def xa_obj_wasm_pp_copy_barrier_p(op):
    return (
        al_bool(al_num_eq(op, 0)) or
        (
            (al_bool((op >= 2)) and al_bool((op <= 15))) or
            (al_bool(al_num_eq(op, 18)) or (al_bool(al_num_eq(op, 19)) or al_bool(al_num_eq(op, 25))))
        )
    )

# Recognize the second instruction of a local copy (skipping `(dbg src)` markers), keeping immediates out of the stream.
def xa_obj_wasm_pp_copy_dst(xs):
    s = head(xa_obj_wasm_pp_skip_dbg(xs, None))
    if (pairp(s) and (not pairp(head(s))) and al_num_eq(head(s), 33)):
        return xa_obj_wasm_pp_uleb(tail(s), 0, 1)
    else:
        return None

# Find single-read, single-write copies whose use is in the same region and sees the original source version.
# A write token changes even for a GC reload. This deliberately does not coalesce overlapping copy chains.
def xa_obj_wasm_pp_copies(xs, np, gets, writes, versions, pending, copies):
    if (xs is None):
        return copies
    elif pairp(head(xs)):
        return xa_obj_wasm_pp_copies(tail(xs), np, gets, writes, versions, pending, copies)
    elif al_num_eq(head(xs), 32):
        r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
        v = head(r)
        p = pending.get(v)
        dst = (xa_obj_wasm_pp_copy_dst(tail(r)) if (p is None) else None)
        if ((not (p is None)) and al_eq(tail(p), versions.get(head(p)))):
            return xa_obj_wasm_pp_copies(tail(r), np, gets, writes, versions, pending, map_put(copies, v, head(p)))
        elif ((not (dst is None)) and
            (head(dst) >= np) and
            (not al_num_eq(v, head(dst))) and
            al_eq(gets.get(head(dst)), 1) and
            al_eq(writes.get(head(dst)), 1)):
            return xa_obj_wasm_pp_copies(tail(dst), np, gets, writes, xa_obj_wasm_pp_inc(versions, head(dst)), map_put(pending, head(dst), cons(v, versions.get(v))), copies)
        else:
            return xa_obj_wasm_pp_copies(tail(r), np, gets, writes, versions, pending, copies)
    elif (al_num_eq(head(xs), 33) or al_num_eq(head(xs), 34)):
        r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
        return xa_obj_wasm_pp_copies(tail(r), np, gets, writes, xa_obj_wasm_pp_inc(versions, head(r)), pending, copies)
    else:
        rest = head(xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), None))
        if al_truthy(xa_obj_wasm_pp_copy_barrier_p(head(xs))):
            return xa_obj_wasm_pp_copies(rest, np, gets, writes, {}, {}, copies)
        else:
            return xa_obj_wasm_pp_copies(rest, np, gets, writes, versions, pending, copies)

# Emit a pending `local.set` (pend >= 0) onto the reversed accumulator.
def xa_obj_wasm_pp_flush(pend, acc):
    if (pend < 0):
        return acc
    else:
        return xa_obj_wasm_pp_lop(33, pend, acc)

# Push a local.get/set/tee (op 32/33/34) of local v as a (loc op v) placeholder, renumbered by xa-obj-wasm-pp-fix.
def xa_obj_wasm_pp_lop(op, v, acc):
    return cons([sym("loc"), op, v], acc)

# Shift a branch label that leaves the body (label >= depth d) past the w wrapper blocks.
def xa_obj_wasm_pp_lbl(v, d, w):
    if (v >= d):
        return al_wrap((v + w))
    else:
        return v

# Copy br_table's k remaining labels, shifted by xa-obj-wasm-pp-lbl, returning (rest . acc).
def xa_obj_wasm_pp_brt(xs, k, d, w, acc):
    if (k <= 0):
        return cons(xs, acc)
    else:
        r = xa_obj_wasm_pp_uleb(xs, 0, 1)
        return xa_obj_wasm_pp_brt(tail(r), al_wrap((k - 1)), d, w, xa_obj_wasm_uleb(xa_obj_wasm_pp_lbl(head(r), d, w), acc))

# Inverse of an integer comparison opcode (i32 and i64 eq/ne/lt/gt/le/ge, signed and unsigned), or -1.
def xa_obj_wasm_pp_inv_cmp(op):
    if (al_num_eq(op, 70) or al_num_eq(op, 81)):
        return al_wrap((op + 1))
    elif (al_num_eq(op, 71) or al_num_eq(op, 82)):
        return al_wrap((op - 1))
    elif (((op >= 72) and (op <= 75)) or ((op >= 83) and (op <= 86))):
        return xa_obj_wasm_pp_inv_cmp_lo(op)
    elif (((op >= 76) and (op <= 79)) or ((op >= 87) and (op <= 90))):
        return xa_obj_wasm_pp_inv_cmp_hi(op)
    else:
        return -1

# lt_s lt_u gt_s gt_u -> ge_s ge_u le_s le_u (i32 72..75 -> 78 79 76 77, i64 83..86 -> 89 90 87 88).
def xa_obj_wasm_pp_inv_cmp_lo(op):
    k = (al_wrap((op - 72)) if (op < 80) else al_wrap((op - 83)))
    base = (76 if (op < 80) else 87)
    return al_wrap((base + (2 if al_num_eq(k, 0) else (3 if al_num_eq(k, 1) else (0 if al_num_eq(k, 2) else 1)))))

# le_s le_u ge_s ge_u -> gt_s gt_u lt_s lt_u (i32 76..79 -> 74 75 72 73, i64 87..90 -> 85 86 83 84).
def xa_obj_wasm_pp_inv_cmp_hi(op):
    k = (al_wrap((op - 76)) if (op < 80) else al_wrap((op - 87)))
    base = (72 if (op < 80) else 83)
    return al_wrap((base + (2 if al_num_eq(k, 0) else (3 if al_num_eq(k, 1) else (0 if al_num_eq(k, 2) else 1)))))

# Swapped-operand equivalent of a commutative or flippable integer binary opcode (`op(b, a) == swap(op)(a, b)`), or -1.
def xa_obj_wasm_pp_swap_binop(op):
    if (al_num_eq(op, 70) or
        al_num_eq(op, 71) or
        al_num_eq(op, 81) or
        al_num_eq(op, 82) or
        al_num_eq(op, 106) or
        al_num_eq(op, 108) or
        al_num_eq(op, 113) or
        al_num_eq(op, 114) or
        al_num_eq(op, 115) or
        al_num_eq(op, 124) or
        al_num_eq(op, 126) or
        al_num_eq(op, 131) or
        al_num_eq(op, 132) or
        al_num_eq(op, 133)):
        return op
    elif (al_num_eq(op, 72) or
        al_num_eq(op, 73) or
        al_num_eq(op, 76) or
        al_num_eq(op, 77) or
        al_num_eq(op, 83) or
        al_num_eq(op, 84) or
        al_num_eq(op, 87) or
        al_num_eq(op, 88)):
        return al_wrap((op + 2))
    elif (al_num_eq(op, 74) or
        al_num_eq(op, 75) or
        al_num_eq(op, 78) or
        al_num_eq(op, 79) or
        al_num_eq(op, 85) or
        al_num_eq(op, 86) or
        al_num_eq(op, 89) or
        al_num_eq(op, 90)):
        return al_wrap((op - 2))
    else:
        return -1

# Collect the set of copy-source locals that have at least one copy alias in `copies`.
def xa_obj_wasm_pp_aliased_srcs(ks, copies, m):
    if (ks is None):
        return m
    else:
        return xa_obj_wasm_pp_aliased_srcs(tail(ks), copies, map_put(m, copies.get(head(ks)), True))

# Parse one pure push instruction (`i32.const`, `i64.const`, `global.get`, or `local.get != pend`) for set-push-get fusion.
# Returns `(rest-after-push . emitted-rev-bytes)` or nil.
def xa_obj_wasm_pp_simple_push(xs, pend, lp):
    if ((xs is None) or pairp(head(xs))):
        return None
    else:
        op = head(xs)
        if (al_num_eq(op, 65) or al_num_eq(op, 66) or al_num_eq(op, 35)):
            r = xa_obj_wasm_pp_copy_imm(op, tail(xs), cons(op, None))
            return cons(head(r), tail(r))
        elif al_num_eq(op, 32):
            r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
            src = (nth(1, lp)).get(head(r))
            u = (head(r) if (src is None) else src)
            if (al_num_eq(head(r), pend) or
                al_num_eq(u, pend) or
                (not (xa_obj_wasm_pp_copy_dst(tail(r)) is None))):
                return None
            else:
                return cons(tail(r), xa_obj_wasm_pp_lop(32, u, None))
        else:
            return None

# Match `pend` (unaliased 1-use `local.set pend`) followed by `simple-push; local.get pend; comm/flip-binop`.
# Rejects any `pend` with copy aliases (`nth 2 lp`) so eliding `local.set pend` can never break alias reads.
def xa_obj_wasm_pp_match_spg(xs, pend, lp):
    if ((pend < 0) or (not al_eq((nth(0, lp)).get(pend), 1)) or (not ((nth(2, lp)).get(pend) is None))):
        return None
    else:
        p = xa_obj_wasm_pp_simple_push(xs, pend, lp)
        if (p is None):
            return None
        else:
            sk1 = xa_obj_wasm_pp_skip_dbg(head(p), None)
            r1 = head(sk1)
            if (pairp(r1) and (not pairp(head(r1))) and al_num_eq(head(r1), 32)):
                g = xa_obj_wasm_pp_uleb(tail(r1), 0, 1)
                sk2 = xa_obj_wasm_pp_skip_dbg(tail(g), tail(sk1))
                r2 = head(sk2)
                if (al_num_eq(head(g), pend) and pairp(r2) and (not pairp(head(r2)))):
                    sw = xa_obj_wasm_pp_swap_binop(head(r2))
                    if (sw >= 0):
                        return [tail(r2), sw, xa_obj_wasm_pp_revcat(reverse(tail(sk2)), tail(p))]
                    else:
                        return None
                else:
                    return None
            else:
                return None

# Rewrite a forward body into (body-rev . call-targets). `lp` holds `(gets copies aliased-srcs)`;
# `lc` is 0 (none), 1 (last op was an invertible comparison), or 2 (last op was i64.extend_i32_{s,u}).
def xa_obj_wasm_pp_rw(xs, lp, d, w, pend, lc, cs, acc):
    if (xs is None):
        return cons(xa_obj_wasm_pp_flush(pend, acc), cs)
    elif pairp(head(xs)):
        if al_eq(head(head(xs)), sym("dbg")):
            return xa_obj_wasm_pp_rw(tail(xs), lp, d, w, pend, lc, cs, cons(head(xs), acc))
        else:
            return xa_obj_wasm_pp_rw(tail(xs), lp, d, w, -1, 0, cs, xa_obj_wasm_br_if(al_wrap((d + al_wrap((w - 1)))), xa_obj_wasm_pp_flush(pend, acc)))
    else:
        spg = xa_obj_wasm_pp_match_spg(xs, pend, lp)
        if (not (spg is None)):
            sw = nth(1, spg)
            return xa_obj_wasm_pp_rw(nth(0, spg), lp, d, w, -1, (1 if (xa_obj_wasm_pp_inv_cmp(sw) >= 0) else 0), cs, cons(sw, xa_obj_wasm_pp_revcat(reverse(nth(2, spg)), acc)))
        else:
            op = head(xs)
            if al_num_eq(op, 32):
                r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
                dst = xa_obj_wasm_pp_copy_dst(tail(r))
                src = (nth(1, lp)).get(head(r))
                if ((not (dst is None)) and al_eq((nth(1, lp)).get(head(dst)), head(r))):
                    return xa_obj_wasm_pp_rw(tail(dst), lp, d, w, pend, lc, cs, tail(xa_obj_wasm_pp_skip_dbg(tail(r), acc)))
                else:
                    return xa_obj_wasm_pp_rw_get(tail(r), (head(r) if (src is None) else src), lp, d, w, pend, lc, cs, acc)
            elif (al_num_eq(op, 33) or al_num_eq(op, 34)):
                return xa_obj_wasm_pp_rw_set(op, xa_obj_wasm_pp_uleb(tail(xs), 0, 1), lp, d, w, pend, lc, cs, acc)
            elif (al_num_eq(op, 69) and al_num_eq(lc, 1) and (pend < 0)):
                return xa_obj_wasm_pp_rw(tail(xs), lp, d, w, -1, 0, cs, xa_obj_wasm_pp_inv_top(acc))
            elif (al_num_eq(op, 167) and al_num_eq(lc, 2) and (pend < 0)):
                return xa_obj_wasm_pp_rw(tail(xs), lp, d, w, -1, 0, cs, xa_obj_wasm_pp_drop_top(acc))
            else:
                return xa_obj_wasm_pp_rw_op(op, tail(xs), lp, d, w, cs, xa_obj_wasm_pp_flush(pend, acc))

# Elide write-only locals while preserving the producer and its stack effect.
def xa_obj_wasm_pp_rw_set(op, r, lp, d, w, pend, lc, cs, acc):
    v = head(r)
    a = xa_obj_wasm_pp_flush(pend, acc)
    if (((nth(0, lp)).get(v) is None) and ((nth(2, lp)).get(v) is None)):
        return xa_obj_wasm_pp_rw(tail(r), lp, d, w, -1, 0, cs, (xa_obj_wasm_drop(a) if al_num_eq(op, 33) else a))
    elif al_num_eq(op, 33):
        return xa_obj_wasm_pp_rw(tail(r), lp, d, w, v, (lc if (pend < 0) else 0), cs, a)
    else:
        return xa_obj_wasm_pp_rw(tail(r), lp, d, w, -1, 0, cs, xa_obj_wasm_pp_lop(34, v, a))

# Fuse adjacent set/get of the same local, or elide both when no other read (direct or alias) can observe the store.
def xa_obj_wasm_pp_rw_get(xs, v, lp, d, w, pend, lc, cs, acc):
    if (not al_num_eq(v, pend)):
        return xa_obj_wasm_pp_rw(xs, lp, d, w, -1, 0, cs, xa_obj_wasm_pp_lop(32, v, xa_obj_wasm_pp_flush(pend, acc)))
    elif (al_eq((nth(0, lp)).get(v), 1) and ((nth(2, lp)).get(v) is None)):
        return xa_obj_wasm_pp_rw(xs, lp, d, w, -1, lc, cs, acc)
    else:
        return xa_obj_wasm_pp_rw(xs, lp, d, w, -1, 0, cs, xa_obj_wasm_pp_lop(34, v, acc))

# Rewrite one non-local instruction op (immediates in xs) for xa-obj-wasm-pp-rw.
def xa_obj_wasm_pp_rw_op(op, xs, lp, d, w, cs, acc):
    if (al_num_eq(op, 12) or al_num_eq(op, 13)):
        r = xa_obj_wasm_pp_uleb(xs, 0, 1)
        return xa_obj_wasm_pp_rw(tail(r), lp, d, w, -1, 0, cs, xa_obj_wasm_uleb(xa_obj_wasm_pp_lbl(head(r), d, w), cons(op, acc)))
    elif al_num_eq(op, 14):
        r = xa_obj_wasm_pp_uleb(xs, 0, 1)
        b = xa_obj_wasm_pp_brt(tail(r), al_wrap((head(r) + 1)), d, w, xa_obj_wasm_uleb(head(r), cons(op, acc)))
        return xa_obj_wasm_pp_rw(head(b), lp, d, w, -1, 0, cs, tail(b))
    elif (al_num_eq(op, 16) or al_num_eq(op, 18) or al_num_eq(op, 210)):
        r = xa_obj_wasm_pp_uleb(xs, 0, 1)
        return xa_obj_wasm_pp_rw(tail(r), lp, d, w, -1, 0, cons(head(r), cs), cons([sym("call"), op, head(r)], acc))
    else:
        r = xa_obj_wasm_pp_copy_imm(op, xs, cons(op, acc))
        d2 = (al_wrap((d + 1)) if (((op >= 2) and (op <= 4)) or al_num_eq(op, 6)) else (al_wrap((d - 1)) if al_num_eq(op, 11) else d))
        lc2 = (1 if (xa_obj_wasm_pp_inv_cmp(op) >= 0) else (2 if (al_num_eq(op, 172) or al_num_eq(op, 173)) else 0))
        return xa_obj_wasm_pp_rw(head(r), lp, d2, w, -1, lc2, cs, tail(r))

# Opcodes after which the operand stack is polymorphic (unreachable, br, br_table, return, the tail calls, throw).
def xa_obj_wasm_pp_noreturn_p(op):
    return (
        al_bool(al_num_eq(op, 0)) or
        (
            al_bool(al_num_eq(op, 8)) or
            (
                al_bool(al_num_eq(op, 9)) or
                (
                    al_bool(al_num_eq(op, 12)) or
                    (
                        al_bool(al_num_eq(op, 14)) or
                        (al_bool(al_num_eq(op, 15)) or (al_bool(al_num_eq(op, 18)) or al_bool(al_num_eq(op, 19))))
                    )
                )
            )
        )
    )

# Post-process one forward body of a function with np parameters, declared locals (valtypes of indices np, np+1,
# ...), result valtypes rv and trap function index trap-fn. Returns (list body-rev call-targets locals local-remap):
# unused locals are dropped and the most used ones take the indices below 128 (one-byte LEB). A body that ends
# reachable gets an inner result block plus `return` inside the trap block.
def xa_obj_wasm_pp_body(body, np, locals, rv, trap_fn):
    r = xa_obj_wasm_pp_body_rw(body, np, locals, rv, trap_fn)
    lr = xa_obj_wasm_pp_relocal(head(r), np, locals)
    return [head(r), tail(r), head(lr), tail(lr)]

# Rewrite pass plus trap block wrapper of xa-obj-wasm-pp-body, returning (body-rev . call-targets).
def xa_obj_wasm_pp_body_rw(body, np, locals, rv, trap_fn):
    sc = xa_obj_wasm_pp_scan(body, {}, {}, 0, -1)
    copies = (
        {}
        if (locals is None)
        else xa_obj_wasm_pp_copies(body, np, nth(0, sc), nth(1, sc), {}, {}, {})
    )
    ntbr = nth(2, sc)
    w = (0 if al_num_eq(ntbr, 0) else (1 if al_truthy(xa_obj_wasm_pp_noreturn_p(nth(3, sc))) else 2))
    mv_chk = (
        raise_err("wasm-pp: multi-value return unsupported in trap wrapper")
        if (al_num_eq(w, 2) and (not (rv is None)) and (not (tail(rv) is None)))
        else True
    )
    pre = (None if al_num_eq(w, 0) else (xa_obj_wasm_block(64, None) if al_num_eq(w, 1) else xa_obj_wasm_block((64 if (rv is None) else head(rv)), xa_obj_wasm_block(64, None))))
    aliased = xa_obj_wasm_pp_aliased_srcs(map_keys(copies), copies, {})
    r = xa_obj_wasm_pp_rw(body, [nth(0, sc), copies, aliased], 0, w, -1, 0, None, pre)
    if al_num_eq(w, 0):
        return r
    else:
        tail_2 = (
            xa_obj_wasm_end(xa_obj_wasm_return(xa_obj_wasm_end(head(r))))
            if al_num_eq(w, 2)
            else xa_obj_wasm_end(head(r))
        )
        return cons(xa_obj_wasm_unreachable(cons([sym("call"), 16, trap_fn], tail_2)), cons(trap_fn, tail(r)))

# Use counts of the (loc op v) placeholders of a reversed body.
def xa_obj_wasm_pp_lcount(rev, m):
    if (rev is None):
        return m
    elif (pairp(head(rev)) and al_eq(head(head(rev)), sym("loc"))):
        return xa_obj_wasm_pp_lcount(tail(rev), xa_obj_wasm_pp_inc(m, nth(2, head(rev))))
    else:
        return xa_obj_wasm_pp_lcount(tail(rev), m)

# Sort entries (negated-count index valtype) of the used declared locals from index i.
def xa_obj_wasm_pp_lents(ls, i, cnt, acc):
    if (ls is None):
        return reverse(acc)
    else:
        c = cnt.get(i)
        return xa_obj_wasm_pp_lents(tail(ls), al_wrap((i + 1)), cnt, (acc if (c is None) else cons([al_wrap((0 - c)), i, head(ls)], acc)))

# Re-key entries (k index valtype) by valtype for grouping same-typed locals into one declaration run.
def xa_obj_wasm_pp_bytype(es, acc):
    if (es is None):
        return reverse(acc)
    else:
        return xa_obj_wasm_pp_bytype(tail(es), cons(cons(nth(2, head(es)), head(es)), acc))

# Split a list after its first n elements: (prefix . rest).
def xa_obj_wasm_pp_split(xs, n, acc):
    if ((xs is None) or (n <= 0)):
        return cons(reverse(acc), xs)
    else:
        return xa_obj_wasm_pp_split(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))

# Assign indices from next to (type . (k index valtype)) entries: (locals-rev . remap).
def xa_obj_wasm_pp_lassign(es, next, lacc, m):
    if (es is None):
        return cons(lacc, m)
    else:
        e = tail(head(es))
        return xa_obj_wasm_pp_lassign(tail(es), al_wrap((next + 1)), cons(nth(2, e), lacc), map_put(m, nth(1, e), next))

# New local declarations and old -> new local index map: used locals only, the (128 - np) most used first (each
# group sorted by valtype so declarations stay a few runs), parameters unchanged.
def xa_obj_wasm_pp_relocal(rev, np, locals):
    es = xa_air_ra_sort_car(xa_obj_wasm_pp_lents(locals, np, xa_obj_wasm_pp_lcount(rev, {}), None))
    sp = xa_obj_wasm_pp_split(es, al_wrap((128 - np)), None)
    hot = xa_air_ra_sort_car(xa_obj_wasm_pp_bytype(head(sp), None))
    cold = xa_air_ra_sort_car(xa_obj_wasm_pp_bytype(tail(sp), None))
    a1 = xa_obj_wasm_pp_lassign(hot, np, None, {})
    a2 = xa_obj_wasm_pp_lassign(cold, al_wrap((np + xa_obj_wasm_len(hot))), head(a1), tail(a1))
    return cons(reverse(head(a2)), tail(a2))

# Turn a post-processed reversed body into forward bytes, renumbering (call op idx) placeholders through remap and
# (loc op idx) placeholders through the local map lmap (indices it does not hold, the parameters, stay).
def xa_obj_wasm_pp_fix(rev, remap, lmap, out):
    if (rev is None):
        return out
    elif pairp(head(rev)):
        x = head(rev)
        if al_eq(head(x), sym("dbg")):
            return xa_obj_wasm_pp_fix(tail(rev), remap, lmap, out)
        else:
            v = nth(2, x)
            n = (
                (lambda l: (v if (l is None) else l))(lmap.get(v))
                if al_eq(head(x), sym("loc"))
                else remap.get(v)
            )
            return xa_obj_wasm_pp_fix(tail(rev), remap, lmap, cons(nth(1, x), xa_obj_wasm_pp_revcat(xa_obj_wasm_uleb(n, None), out)))
    else:
        return xa_obj_wasm_pp_fix(tail(rev), remap, lmap, cons(head(rev), out))

# Convert `(tail-len . src)` markers recorded from end-of-body into exact forward `(rel-off . src)` offsets.
def xa_obj_wasm_pp_dbg_offs(ds, total, acc):
    if (ds is None):
        return reverse(acc)
    else:
        return xa_obj_wasm_pp_dbg_offs(tail(ds), total, cons(cons(al_wrap((total - head(head(ds)))), tail(head(ds))), acc))

# Like `xa-obj-wasm-pp-fix`, returning `(list forward-bytes exact-dbg-rows (cons total-bytes local-uses-map))`
# with zero `(dbg src)` markers left in bytes and exact `(op tlen-start tlen-end)` access spans per final local.
def xa_obj_wasm_pp_fix_dbg(rev, remap, lmap, out, tlen, ds, luse):
    if (rev is None):
        return [out, xa_obj_wasm_pp_dbg_offs(ds, tlen, None), cons(tlen, luse)]
    elif pairp(head(rev)):
        x = head(rev)
        if al_eq(head(x), sym("dbg")):
            return xa_obj_wasm_pp_fix_dbg(tail(rev), remap, lmap, out, tlen, cons(cons(tlen, nth(1, x)), ds), luse)
        else:
            is_loc = al_eq(head(x), sym("loc"))
            v = nth(2, x)
            n = ((lambda l: (v if (l is None) else l))(lmap.get(v)) if al_truthy(is_loc) else remap.get(v))
            ub = xa_obj_wasm_uleb(n, None)
            tlen1 = al_wrap((tlen + al_wrap((1 + xa_obj_wasm_len(ub)))))
            luse1 = (map_put(luse, n, cons([nth(1, x), tlen1, tlen], luse.get(n))) if al_truthy(is_loc) else luse)
            return xa_obj_wasm_pp_fix_dbg(tail(rev), remap, lmap, cons(nth(1, x), xa_obj_wasm_pp_revcat(ub, out)), tlen1, ds, luse1)
    else:
        return xa_obj_wasm_pp_fix_dbg(tail(rev), remap, lmap, cons(head(rev), out), al_wrap((tlen + 1)), ds, luse)

# Prepend the reverse of xs onto acc.
def xa_obj_wasm_pp_revcat(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_obj_wasm_pp_revcat(tail(xs), cons(head(xs), acc))

# Map function index -> call targets of post-processed funcs (typeidx locals body-rev targets) starting at nimp.
def xa_obj_wasm_pp_callmap(fs, i, m):
    if (fs is None):
        return m
    else:
        return xa_obj_wasm_pp_callmap(tail(fs), al_wrap((i + 1)), map_put(m, i, nth(3, head(fs))))

# Mark every function index reachable from the worklist through the call map.
def xa_obj_wasm_pp_reach(work, cm, seen):
    if (work is None):
        return seen
    elif (not (seen.get(head(work)) is None)):
        return xa_obj_wasm_pp_reach(tail(work), cm, seen)
    else:
        return xa_obj_wasm_pp_reach(xa_append_fast(cm.get(head(work)), tail(work)), cm, map_put(seen, head(work), True))

# Identity index map for the nimp imported functions.
def xa_obj_wasm_pp_imp_map(i, n, m):
    if (i >= n):
        return m
    else:
        return xa_obj_wasm_pp_imp_map(al_wrap((i + 1)), n, map_put(m, i, i))

# Assign consecutive new indices (from next) to the reachable functions, returning the old -> new map.
def xa_obj_wasm_pp_renum(fs, i, next, seen, m):
    if (fs is None):
        return m
    elif (seen.get(i) is None):
        return xa_obj_wasm_pp_renum(tail(fs), al_wrap((i + 1)), next, seen, m)
    else:
        return xa_obj_wasm_pp_renum(tail(fs), al_wrap((i + 1)), al_wrap((next + 1)), seen, map_put(m, i, next))

# Final encoder funcs (typeidx locals body) of the reachable functions (typeidx locals body-rev targets local-map),
# in index order.
def xa_obj_wasm_pp_keep(fs, i, seen, remap, acc):
    if (fs is None):
        return reverse(acc)
    elif (seen.get(i) is None):
        return xa_obj_wasm_pp_keep(tail(fs), al_wrap((i + 1)), seen, remap, acc)
    else:
        f = head(fs)
        return xa_obj_wasm_pp_keep(tail(fs), al_wrap((i + 1)), seen, remap, cons([nth(0, f), nth(1, f), xa_obj_wasm_pp_fix(nth(2, f), remap, nth(4, f), None)], acc))

# Accumulate call-site counts of targets `ts` into `m`.
def xa_obj_wasm_pp_add_calls(ts, m):
    if (ts is None):
        return m
    else:
        return xa_obj_wasm_pp_add_calls(tail(ts), xa_obj_wasm_pp_inc(m, head(ts)))

# Count total call occurrences to every function across all reachable bodies in `fs`.
def xa_obj_wasm_pp_call_counts(fs, i, seen, m):
    if (fs is None):
        return m
    elif (seen.get(i) is None):
        return xa_obj_wasm_pp_call_counts(tail(fs), al_wrap((i + 1)), seen, m)
    else:
        return xa_obj_wasm_pp_call_counts(tail(fs), al_wrap((i + 1)), seen, xa_obj_wasm_pp_add_calls(nth(3, head(fs)), m))

# Collect `(neg-call-count . (old-idx . fn-rec))` pairs for reachable functions so hot callees get 1-byte indices.
def xa_obj_wasm_pp_hot_ents(fs, i, seen, cnts, acc):
    if (fs is None):
        return reverse(acc)
    elif (seen.get(i) is None):
        return xa_obj_wasm_pp_hot_ents(tail(fs), al_wrap((i + 1)), seen, cnts, acc)
    else:
        c = (lambda v: (0 if (v is None) else v))(cnts.get(i))
        return xa_obj_wasm_pp_hot_ents(tail(fs), al_wrap((i + 1)), seen, cnts, cons(cons(al_wrap((0 - c)), cons(i, head(fs))), acc))

# Assign consecutive new indices from `next` to sorted `(neg-cnt . (old-idx . fn-rec))` entries.
def xa_obj_wasm_pp_hot_renum(es, next, m):
    if (es is None):
        return m
    else:
        return xa_obj_wasm_pp_hot_renum(tail(es), al_wrap((next + 1)), map_put(m, head(tail(head(es))), next))

# Materialize sorted surviving functions in their final index order, renumbering calls and locals.
def xa_obj_wasm_pp_hot_keep(es, remap, acc):
    if (es is None):
        return reverse(acc)
    else:
        f = tail(tail(head(es)))
        return xa_obj_wasm_pp_hot_keep(tail(es), remap, cons([nth(0, f), nth(1, f), xa_obj_wasm_pp_fix(nth(2, f), remap, nth(4, f), None)], acc))

# Compare two `(neg-cnt . (old-idx . fn-rec))` entries deterministically by `(neg-cnt, old-idx)` ascending.
def xa_obj_wasm_pp_hot_lt(a, b):
    return (
        al_bool((head(a) < head(b))) or
        (al_bool(al_num_eq(head(a), head(b))) and al_bool((head(tail(a)) < head(tail(b)))))
    )

# Merge two sorted hot-entry lists preserving `(neg-cnt, old-idx)` order.
def xa_obj_wasm_pp_hot_merge(a, b, acc):
    if (a is None):
        return xa_obj_wasm_pp_revcat(b, acc)
    elif (b is None):
        return xa_obj_wasm_pp_revcat(a, acc)
    elif al_truthy(xa_obj_wasm_pp_hot_lt(head(a), head(b))):
        return xa_obj_wasm_pp_hot_merge(tail(a), b, cons(head(a), acc))
    else:
        return xa_obj_wasm_pp_hot_merge(a, tail(b), cons(head(b), acc))

# Wrap each entry as a 1-element sorted run for tail-recursive bottom-up merge sort.
def xa_obj_wasm_pp_hot_runs(es, acc):
    if (es is None):
        return acc
    else:
        return xa_obj_wasm_pp_hot_runs(tail(es), cons([head(es)], acc))

# Merge adjacent sorted run pairs in one tail-recursive pass.
def xa_obj_wasm_pp_hot_pass(runs, acc):
    if (runs is None):
        return acc
    elif (tail(runs) is None):
        return cons(head(runs), acc)
    else:
        return xa_obj_wasm_pp_hot_pass(tail(tail(runs)), cons(reverse(xa_obj_wasm_pp_hot_merge(head(runs), head(tail(runs)), None)), acc))

# Repeatedly merge sorted runs until one sorted list remains (100% tail-recursive, Stage-0 safe).
def xa_obj_wasm_pp_hot_fold(runs):
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return xa_obj_wasm_pp_hot_fold(xa_obj_wasm_pp_hot_pass(runs, None))

# Deterministic tail-recursive merge sort of `(neg-cnt . (old-idx . fn-rec))` by `(neg-cnt, old-idx)` ascending.
def xa_obj_wasm_pp_sort_hot(es):
    return xa_obj_wasm_pp_hot_fold(xa_obj_wasm_pp_hot_runs(es, None))

# Drop every defined function that the roots (exported, table and start function indices) cannot reach. Returns
# (funcs . remap): encoder funcs plus the old -> new function index map (imports keep their indices). When more
# than 128 functions survive, sort by `(neg-call-count, old-index)` so hot callees take 1-byte LEB indices.
def xa_obj_wasm_pp_shake(fs, nimp, roots):
    seen = xa_obj_wasm_pp_reach(roots, xa_obj_wasm_pp_callmap(fs, nimp, {}), {})
    imp_m = xa_obj_wasm_pp_imp_map(0, nimp, {})
    if (al_wrap((nimp + al_len(seen))) <= 128):
        remap = xa_obj_wasm_pp_renum(fs, nimp, nimp, seen, imp_m)
        return cons(xa_obj_wasm_pp_keep(fs, nimp, seen, remap, None), remap)
    else:
        cnts = xa_obj_wasm_pp_call_counts(fs, nimp, seen, {})
        sorted = xa_obj_wasm_pp_sort_hot(xa_obj_wasm_pp_hot_ents(fs, nimp, seen, cnts, None))
        remap = xa_obj_wasm_pp_hot_renum(sorted, nimp, imp_m)
        return cons(xa_obj_wasm_pp_hot_keep(sorted, remap, None), remap)

# Like `xa-obj-wasm-pp-keep`, returning `(list funcs-fwd exact-dbg-rows-fwd lmaps-fwd)`.
def xa_obj_wasm_pp_keep_dbg(fs, i, seen, remap, acc, dacc, lacc):
    if (fs is None):
        return [reverse(acc), reverse(dacc), reverse(lacc)]
    elif (seen.get(i) is None):
        return xa_obj_wasm_pp_keep_dbg(tail(fs), al_wrap((i + 1)), seen, remap, acc, dacc, lacc)
    else:
        f = head(fs)
        fxr = xa_obj_wasm_pp_fix_dbg(nth(2, f), remap, nth(4, f), None, 0, None, {})
        return xa_obj_wasm_pp_keep_dbg(tail(fs), al_wrap((i + 1)), seen, remap, cons([nth(0, f), nth(1, f), nth(0, fxr)], acc), cons(nth(1, fxr), dacc), cons(cons(nth(4, f), nth(2, fxr)), lacc))

# Like `xa-obj-wasm-pp-hot-keep`, returning `(list funcs-fwd exact-dbg-rows-fwd lmaps-fwd)`.
def xa_obj_wasm_pp_hot_keep_dbg(es, remap, acc, dacc, lacc):
    if (es is None):
        return [reverse(acc), reverse(dacc), reverse(lacc)]
    else:
        f = tail(tail(head(es)))
        fxr = xa_obj_wasm_pp_fix_dbg(nth(2, f), remap, nth(4, f), None, 0, None, {})
        return xa_obj_wasm_pp_hot_keep_dbg(tail(es), remap, cons([nth(0, f), nth(1, f), nth(0, fxr)], acc), cons(nth(1, fxr), dacc), cons(cons(nth(4, f), nth(2, fxr)), lacc))

# Like `xa-obj-wasm-pp-shake`, returning `(list funcs remap exact-dbg-rows lmaps)` with exact post-shake byte offsets.
def xa_obj_wasm_pp_shake_dbg(fs, nimp, roots):
    seen = xa_obj_wasm_pp_reach(roots, xa_obj_wasm_pp_callmap(fs, nimp, {}), {})
    imp_m = xa_obj_wasm_pp_imp_map(0, nimp, {})
    if (al_wrap((nimp + al_len(seen))) <= 128):
        remap = xa_obj_wasm_pp_renum(fs, nimp, nimp, seen, imp_m)
        kr = xa_obj_wasm_pp_keep_dbg(fs, nimp, seen, remap, None, None, None)
        return [nth(0, kr), remap, nth(1, kr), nth(2, kr)]
    else:
        cnts = xa_obj_wasm_pp_call_counts(fs, nimp, seen, {})
        sorted = xa_obj_wasm_pp_sort_hot(xa_obj_wasm_pp_hot_ents(fs, nimp, seen, cnts, None))
        remap = xa_obj_wasm_pp_hot_renum(sorted, nimp, imp_m)
        kr = xa_obj_wasm_pp_hot_keep_dbg(sorted, remap, None, None, None)
        return [nth(0, kr), remap, nth(1, kr), nth(2, kr)]

# Record per-user-function Wasm local map, local types, param types, `dbg-locals`, and `ipa-owner` on `mc` under `-g`.
def xa_obj_wasm_rec_dbg_vmap(mc, rt_p, nm, fn, fx, pv):
    if (al_truthy(rt_p) or (xa_be_wasm_o(mc, "dbg") is None)):
        return mc
    else:
        vm0 = mc.get("dbg-vmaps")
        attrs = xa_air_fn_attrs(fn)
        dl = xa_air_v_get_attr(attrs, "dbg-locals")
        ioa = xa_air_v_get_attr(attrs, "ipa-owner")
        __th_1 = (tail(ioa) if (pairp(ioa) and stringp(tail(ioa))) else None)
        __th_2 = [fx.get("loc"), fx.get("lvt"), pv, (tail(dl) if pairp(dl) else None), __th_1]
        __th_3 = map_put((vm0 if mapp(vm0) else {}), str(nm), __th_2)
        return map_put(mc, "dbg-vmaps", __th_3)

# Map final user function index -> t for original user range `[i, end)` through `remap`.
# local
def xa_obj_wasm_dw_user_set(i, end, remap, m):
    if (i >= end):
        return m
    else:
        ni = remap.get(i)
        return xa_obj_wasm_dw_user_set(al_wrap((i + 1)), end, remap, (m if (ni is None) else map_put(m, ni, True)))

# Look up `(file . line)` for Wasm debug function name `nm` in source scan `lmap`.
# local
def xa_obj_wasm_dw_fl(nm, lmap):
    k = xa_dw_line_key(nm)
    h = lmap.get(nm)
    if (h is None):
        return lmap.get(k)
    else:
        return h

# Build DWARF subprogram records `(list name file line low sz stmts lmap luse disp-name)` for resolved user functions.
# local
def xa_obj_wasm_dw_subs(spans, names, drows, lmaps, user_set, lmap, dbg_vmaps, idx, acc):
    if (spans is None):
        return reverse(acc)
    else:
        sp = head(spans)
        low = head(sp)
        sz = tail(sp)
        nm = (head(names) if pairp(names) else None)
        stmts = (head(drows) if pairp(drows) else None)
        lm_rec = (head(lmaps) if pairp(lmaps) else None)
        lm = (head(lm_rec) if pairp(lm_rec) else None)
        luse = (tail(lm_rec) if pairp(lm_rec) else None)
        vmr = (dbg_vmaps.get(nm) if (stringp(nm) and mapp(dbg_vmaps)) else None)
        own = (al_at(vmr, 4) if (vecp(vmr) and (al_len(vmr) > 4) and stringp(al_at(vmr, 4))) else None)
        dnm = (own if stringp(own) else (xa_dw_strip_twin(nm) if stringp(nm) else nm))
        fl = (
            xa_obj_wasm_dw_fl(dnm, lmap)
            if ((not (user_set.get(idx) is None)) and stringp(dnm) and (sz > 0))
            else None
        )
        return xa_obj_wasm_dw_subs(tail(spans), (tail(names) if pairp(names) else None), (tail(drows) if pairp(drows) else None), (tail(lmaps) if pairp(lmaps) else None), user_set, lmap, dbg_vmaps, al_wrap((idx + 1)), (acc if (fl is None) else cons([nm, head(fl), tail(fl), low, sz, stmts, lm, luse, dnm], acc)))

# Compute `(cons min-low max-end)` across subprogram records `subs`.
# local
def xa_obj_wasm_dw_bounds(subs, lo, hi):
    if (subs is None):
        return cons(lo, hi)
    else:
        s = head(subs)
        a = nth(3, s)
        b = al_wrap((a + nth(4, s)))
        return xa_obj_wasm_dw_bounds(tail(subs), (a if (a < lo) else lo), (b if (b > hi) else hi))

# DWARF v4 `.debug_abbrev` for WebAssembly (`addr_size = 4`, params/locals via `DW_OP_WASM_location`, inlines, structs).
# local
def xa_obj_wasm_dw_abbrev():
    return xa_dwc_bytes(
        reverse(
            [
                1,
                17,
                1,
                37,
                14,
                19,
                5,
                3,
                14,
                27,
                14,
                16,
                23,
                17,
                1,
                18,
                6,
                0,
                0,
                2,
                46,
                0,
                3,
                14,
                58,
                6,
                59,
                6,
                17,
                1,
                18,
                6,
                0,
                0,
                3,
                46,
                1,
                3,
                14,
                58,
                6,
                59,
                6,
                17,
                1,
                18,
                6,
                0,
                0,
                4,
                36,
                0,
                3,
                14,
                62,
                11,
                11,
                11,
                0,
                0,
                5,
                5,
                0,
                3,
                14,
                73,
                19,
                2,
                24,
                0,
                0,
                6,
                52,
                0,
                3,
                14,
                58,
                15,
                59,
                15,
                73,
                19,
                2,
                24,
                0,
                0,
                7,
                46,
                0,
                3,
                14,
                58,
                15,
                59,
                15,
                32,
                11,
                0,
                0,
                8,
                29,
                0,
                49,
                19,
                17,
                1,
                18,
                6,
                88,
                15,
                89,
                15,
                0,
                0,
                9,
                29,
                1,
                49,
                19,
                17,
                1,
                18,
                6,
                88,
                15,
                89,
                15,
                0,
                0,
                10,
                19,
                1,
                3,
                14,
                11,
                15,
                0,
                0,
                11,
                13,
                0,
                3,
                14,
                73,
                19,
                56,
                15,
                0,
                0,
                12,
                15,
                0,
                11,
                11,
                73,
                19,
                0,
                0,
                13,
                11,
                1,
                17,
                1,
                18,
                6,
                0,
                0,
                0
            ]
        )
    )

# Encode `DW_OP_WASM_location 0x00 <uleb128 idx>, DW_OP_stack_value` as a `DW_FORM_exprloc` byte string.
# local
def xa_obj_wasm_dw_loc_expr(idx):
    e = xa_dw_join([xa_dw_u8(237), xa_dw_u8(0), xa_dw_uleb(idx), xa_dw_u8(159)])
    return (xa_dw_uleb(al_len(e)) + e)

# Emit one Wasm DWARF base type (abbrev 4) into `st`, returning `(bytes . st1)`.
# local
def xa_obj_wasm_dw_one_bt(name, enc, sz, st):
    sr = xa_dw_strtab_add(name, st)
    return cons(xa_dw_join([xa_dw_u8(4), xa_dw_u32(head(sr)), xa_dw_u8(enc), xa_dw_u8(sz)]), tail(sr))

# Emit the four Wasm base types (`aln_value`, `i64`, `f64`, `b1`) from CU offset `off`: `#(bytes ty-map st1)`.
# local
def xa_obj_wasm_dw_base_types(off, st):
    r0 = xa_obj_wasm_dw_one_bt("aln_value", 5, 8, st)
    o1 = al_wrap((off + 7))
    r1 = xa_obj_wasm_dw_one_bt("i64", 5, 8, tail(r0))
    o2 = al_wrap((o1 + 7))
    r2 = xa_obj_wasm_dw_one_bt("f64", 4, 8, tail(r1))
    o3 = al_wrap((o2 + 7))
    r3 = xa_obj_wasm_dw_one_bt("b1", 2, 1, tail(r2))
    tm = map_put(map_put(map_put(map_put({}, "val", off), "i64", o1), "f64", o2), "b1", o3)
    return [xa_dw_join([head(r0), head(r1), head(r2), head(r3)]), tm, tail(r3)]

# Emit Wasm `DW_TAG_member` DIEs (abbrev 11) for struct fields `fs`: `(bytes . st1)`.
# local
def xa_obj_wasm_dw_members(fs, ty_map, st, parts):
    if (fs is None):
        return cons(xa_dw_join(reverse(parts)), st)
    else:
        f = head(fs)
        sr = xa_dw_strtab_add(al_at(f, 0), st)
        t0 = ty_map.get(al_at(f, 1))
        ty = (t0 if numberp(t0) else ty_map.get("val"))
        die = xa_dw_join([xa_dw_u8(11), xa_dw_u32(head(sr)), xa_dw_u32(ty), xa_dw_uleb(al_at(f, 2))])
        return xa_obj_wasm_dw_members(tail(fs), ty_map, tail(sr), cons(die, parts))

# Emit Wasm `DW_TAG_structure_type` + `DW_TAG_member` + `DW_TAG_pointer_type` DIEs: `#(bytes ty-map1 st1)`.
# local
def xa_obj_wasm_dw_structs(specs, ty_map, off, st, parts):
    if (specs is None):
        return [xa_dw_join(reverse(parts)), ty_map, st]
    else:
        sp = head(specs)
        sr = xa_dw_strtab_add(al_at(sp, 0), st)
        head_2 = xa_dw_join([xa_dw_u8(10), xa_dw_u32(head(sr)), xa_dw_uleb(al_at(sp, 2))])
        mr = xa_obj_wasm_dw_members(al_at(sp, 3), ty_map, tail(sr), None)
        sdie = xa_dw_join([head_2, head(mr), xa_dw_u8(0)])
        slen = al_len(sdie)
        poff = al_wrap((off + slen))
        pdie = xa_dw_join([xa_dw_u8(12), xa_dw_u8(4), xa_dw_u32(off)])
        tlen = al_wrap((slen + al_len(pdie)))
        return xa_obj_wasm_dw_structs(tail(specs), map_put(ty_map, al_at(sp, 1), poff), al_wrap((off + tlen)), tail(mr), cons(pdie, cons(sdie, parts)))

# Emit Wasm abstract `DW_TAG_subprogram` DIEs (abbrev 7) for inlined `callees`: `#(bytes abs-map st1)`.
# local
def xa_obj_wasm_dw_abs_subs(callees, lmap, off, st, parts, m):
    if (callees is None):
        return [xa_dw_join(reverse(parts)), m, st]
    else:
        nm = head(callees)
        fl = (xa_dw_get2(lmap, nm, xa_dw_line_key(nm)) if mapp(lmap) else None)
        file = (head(fl) if pairp(fl) else 1)
        line = (tail(fl) if pairp(fl) else 1)
        sr = xa_dw_strtab_add(nm, st)
        die = xa_dw_join([xa_dw_u8(7), xa_dw_u32(head(sr)), xa_dw_uleb(file), xa_dw_uleb(line), xa_dw_u8(1)])
        return xa_obj_wasm_dw_abs_subs(tail(callees), lmap, al_wrap((off + al_len(die))), tail(sr), cons(die, parts), map_put(m, nm, off))

# Build `#(abs-lo abs-hi chain)` segments for inline tree construction from one Wasm function's `(rel-off . src)` rows.
# local
def xa_obj_wasm_dw_inl_segs(stmts, low, sz, acc):
    if (stmts is None):
        return reverse(acc)
    else:
        r = head(stmts)
        rest = tail(stmts)
        ro = head(r)
        ch = xa_dws_src_chain(tail(r))
        nxt = (head(head(rest)) if (pairp(rest) and (head(head(rest)) < sz)) else sz)
        return xa_obj_wasm_dw_inl_segs(rest, low, sz, (
            cons([al_wrap((low + ro)), al_wrap((low + nxt)), ch], acc)
            if ((ro >= 0) and (ro < nxt))
            else acc
        ))

# Build map `sub-low -> inline-tree-nodes` across all Wasm user subprograms `subs`.
# local
def xa_obj_wasm_dw_inlm(subs, m):
    if (subs is None):
        return m
    else:
        s = head(subs)
        low = nth(3, s)
        segs = xa_obj_wasm_dw_inl_segs(nth(5, s), low, nth(4, s), None)
        nodes = (None if (segs is None) else xa_dws_inl_build_level(segs, 0, None))
        return xa_obj_wasm_dw_inlm(tail(subs), (m if (nodes is None) else map_put(m, low, nodes)))

# Mutual helper for nested Wasm `DW_TAG_inlined_subroutine` DIEs (32-bit `low_pc` / `high_pc`).
# local
def xa_obj_wasm_dw_inl_dies_kids(kids, abs_map):
    return xa_obj_wasm_dw_inl_dies(kids, abs_map, None)

# Encode Wasm `DW_TAG_inlined_subroutine` DIEs (abbrevs 8/9, 32-bit PCs) for inline tree `nodes`.
# local
def xa_obj_wasm_dw_inl_dies(nodes, abs_map, acc):
    if (nodes is None):
        return xa_dw_join(reverse(acc))
    else:
        nd = head(nodes)
        aoff = abs_map.get(al_at(nd, 0))
        kids = al_at(nd, 5)
        cf = (al_at(nd, 1) if (al_at(nd, 1) > 0) else 1)
        cl = (al_at(nd, 2) if (al_at(nd, 2) > 0) else 1)
        lo = al_at(nd, 3)
        hi = al_at(nd, 4)
        if ((not numberp(aoff)) or (lo >= hi)):
            return xa_obj_wasm_dw_inl_dies(tail(nodes), abs_map, acc)
        else:
            return xa_obj_wasm_dw_inl_dies(tail(nodes), abs_map, cons(
                (
                    xa_dw_join(
                        [
                            xa_dw_u8(8),
                            xa_dw_u32(aoff),
                            xa_dw_u32(lo),
                            xa_dw_u32(al_wrap((hi - lo))),
                            xa_dw_uleb(cf),
                            xa_dw_uleb(cl)
                        ]
                    )
                    if (kids is None)
                    else xa_dw_join(
                        [
                            xa_dw_u8(9),
                            xa_dw_u32(aoff),
                            xa_dw_u32(lo),
                            xa_dw_u32(al_wrap((hi - lo))),
                            xa_dw_uleb(cf),
                            xa_dw_uleb(cl),
                            xa_obj_wasm_dw_inl_dies_kids(kids, abs_map),
                            xa_dw_u8(0)
                        ]
                    )
                ),
                acc
            ))

# Emit Wasm `DW_TAG_formal_parameter` DIEs (abbrev 5) for parameter names `pnames` at Wasm locals `k..`: `(bytes . st1)`.
# Wasm32 Alien values are 64-bit tagged `i64` words (or unboxed `f64`), so parameters stay typed `aln_value`/`f64`
# to match the Wasm local's exact width while compound `DW_TAG_structure_type` DIEs live in the CU.
# local
def xa_obj_wasm_dw_param_dies(pnames, pv, k, ty_map, st, acc):
    if ((pnames is None) or (pv is None)):
        return cons(xa_dw_join(reverse(acc)), st)
    else:
        sr = xa_dw_strtab_add(head(pnames), st)
        tk = ("f64" if al_num_eq(head(pv), 124) else "val")
        t0 = ty_map.get(tk)
        ty = (t0 if numberp(t0) else ty_map.get("val"))
        die = xa_dw_join([xa_dw_u8(5), xa_dw_u32(head(sr)), xa_dw_u32(ty), xa_obj_wasm_dw_loc_expr(k)])
        return xa_obj_wasm_dw_param_dies(tail(pnames), tail(pv), al_wrap((k + 1)), ty_map, tail(sr), cons(die, acc))

# Map AIR/Wasm local type `vty` and Wasm value type `lvt` to a DWARF type-map key.
# local
def xa_obj_wasm_dw_vty(vty, lvt):
    if (al_equal(vty, "f64") or al_equal(lvt, "f64")):
        return "f64"
    elif (al_equal(vty, "i64") or al_equal(lvt, "i64")):
        return "i64"
    elif (al_equal(vty, "b1") or al_equal(lvt, "b1")):
        return "b1"
    else:
        return "val"

# Earliest statement relative offset `ro` in `stmts` matching `(f . l)` within `[0, sz)`, or nil.
# local
def xa_obj_wasm_dw_decl_rel(stmts, f, l, sz):
    if (stmts is None):
        return None
    else:
        r = head(stmts)
        ro = head(r)
        src = tail(r)
        if ((ro >= 0) and
            (ro < sz) and
            al_num_eq(xa_dws_src_file(src), f) and
            al_num_eq(xa_dws_src_line(src), l)):
            return ro
        else:
            return xa_obj_wasm_dw_decl_rel(tail(stmts), f, l, sz)

# Count defining `local.set` (33) / `local.tee` (34) records in `recs`.
# local
def xa_obj_wasm_dw_def_count(recs, cnt):
    if (recs is None):
        return cnt
    else:
        op = nth(0, head(recs))
        return xa_obj_wasm_dw_def_count(tail(recs), (al_wrap((cnt + 1)) if (al_num_eq(op, 33) or al_num_eq(op, 34)) else cnt))

# Extract `(list def-end last-end next-redef-start-or-nil)` for the first definition of a Wasm local at/after
# `min-rel` in ascending `(op tlen1 tlen)` records `recs`, stopping before any subsequent redefinition (slot reuse).
# local
def xa_obj_wasm_dw_lspan_from(recs, total, min_rel, def_end, last_end):
    if (recs is None):
        if numberp(def_end):
            return [def_end, last_end, None]
        else:
            return None
    else:
        r = head(recs)
        op = nth(0, r)
        ost = al_wrap((total - nth(1, r)))
        oend = al_wrap((total - nth(2, r)))
        is_def = (al_bool(al_num_eq(op, 33)) or al_bool(al_num_eq(op, 34)))
        if (def_end is None):
            if (al_truthy(is_def) and (ost >= min_rel)):
                return xa_obj_wasm_dw_lspan_from(tail(recs), total, min_rel, oend, oend)
            else:
                return xa_obj_wasm_dw_lspan_from(tail(recs), total, min_rel, None, None)
        elif al_truthy(is_def):
            return [def_end, last_end, ost]
        else:
            return xa_obj_wasm_dw_lspan_from(tail(recs), total, min_rel, def_end, oend)

# Earliest statement offset `ro` in `stmts` at/after `bound` (strictly after when `strict`) within `sz`, else `sz`.
# local
def xa_obj_wasm_dw_next_stmt(stmts, bound, strict, sz):
    if (stmts is None):
        return sz
    else:
        ro = head(head(stmts))
        if ((ro <= sz) and
            al_truthy((al_bool((ro > bound)) if al_truthy(strict) else al_bool((ro >= bound))))):
            return ro
        else:
            return xa_obj_wasm_dw_next_stmt(tail(stmts), bound, strict, sz)

# Clamp upper relative bound `hi` before any instruction in `recs` starting at/after `bound`.
# local
def xa_obj_wasm_dw_clamp_recs(recs, total, bound, strict, hi):
    if (recs is None):
        return hi
    else:
        ost = al_wrap((total - nth(1, head(recs))))
        if ((ost < hi) and
            al_truthy((al_bool((ost > bound)) if al_truthy(strict) else al_bool((ost >= bound))))):
            return xa_obj_wasm_dw_clamp_recs(tail(recs), total, bound, strict, ost)
        else:
            return xa_obj_wasm_dw_clamp_recs(tail(recs), total, bound, strict, hi)

# Clamp `hi` before any post-inner access to another local (outer or sibling) sharing the same source name.
# local
def xa_obj_wasm_dw_clamp_others(fins, fin, luse_m, total, bound, strict, hi):
    if (fins is None):
        return hi
    else:
        ofin = head(fins)
        hi1 = (
            hi
            if al_num_eq(ofin, fin)
            else xa_obj_wasm_dw_clamp_recs(luse_m.get(ofin), total, bound, strict, hi)
        )
        return xa_obj_wasm_dw_clamp_others(tail(fins), fin, luse_m, total, bound, strict, hi1)

# Compute exact non-overlapping `[lo-rel, hi-rel)` lexical-block span for shadowed local `fin` declared at `(f . l)`,
# handling Wasm local-slot reuse across siblings and failing closed (nil) when unanchorable.
# local
def xa_obj_wasm_dw_shadow_span(fin, f, l, same_fins, luse, stmts, sz):
    if ((not pairp(luse)) or (not mapp(tail(luse)))):
        return None
    else:
        total = head(luse)
        luse_m = tail(luse)
        recs = luse_m.get(fin)
        drel = xa_obj_wasm_dw_decl_rel(stmts, f, l, sz)
        min_rel = (drel if numberp(drel) else (0 if al_num_eq(xa_obj_wasm_dw_def_count(recs, 0), 1) else -1))
        if (min_rel < 0):
            return None
        else:
            sp = xa_obj_wasm_dw_lspan_from(recs, total, min_rel, None, None)
            if (sp is None):
                return None
            else:
                def_end = nth(0, sp)
                last_end = nth(1, sp)
                redef = nth(2, sp)
                strict = al_bool(al_num_eq(last_end, def_end))
                hi0 = xa_obj_wasm_dw_next_stmt(stmts, last_end, strict, sz)
                hi1 = (redef if (numberp(redef) and (redef < hi0)) else hi0)
                hi = xa_obj_wasm_dw_clamp_others(same_fins, fin, luse_m, total, last_end, strict, hi1)
                if ((def_end >= 0) and (hi > def_end) and (hi <= sz)):
                    return cons(def_end, hi)
                else:
                    return None

# Look up final Wasm local index for `dbg-locals` entry `d`, falling back to its slot-4 unboxed/alias SSA var.
# local
def xa_obj_wasm_dw_resolve_fin(d, vmap, lmap, np):
    s0 = al_at(d, 2)
    p0 = (vmap.get(s0) if mapp(vmap) else None)
    f0 = (None if (not numberp(p0)) else (p0 if (p0 < np) else (lmap.get(p0) if mapp(lmap) else None)))
    if (not (f0 is None)):
        return cons(f0, s0)
    elif (al_len(d) > 4):
        s1 = al_at(d, 4)
        p1 = (vmap.get(s1) if (stringp(s1) and mapp(vmap)) else None)
        f1 = (None if (not numberp(p1)) else (p1 if (p1 < np) else (lmap.get(p1) if mapp(lmap) else None)))
        if (f1 is None):
            return None
        else:
            return cons(f1, s1)
    else:
        return None

# Collect `var-name -> list-of-final-local-indices` across all live entries of `dlocs`.
# local
def xa_obj_wasm_dw_name_fins(dlocs, vmap, lmap, np, m):
    if (dlocs is None):
        return m
    else:
        d = head(dlocs)
        vnm = al_at(d, 0)
        rf = xa_obj_wasm_dw_resolve_fin(d, vmap, lmap, np)
        return xa_obj_wasm_dw_name_fins(tail(dlocs), vmap, lmap, np, (m if (rf is None) else map_put(m, vnm, cons(head(rf), m.get(vnm)))))

# Collect `(lo . hi)` PC ranges of all emitted top-level `DW_TAG_inlined_subroutine` sibling DIEs in `nodes`.
# local
def xa_obj_wasm_dw_inl_ranges(nodes, abs_map, acc):
    if (nodes is None):
        return acc
    else:
        nd = head(nodes)
        aoff = abs_map.get(al_at(nd, 0))
        lo = al_at(nd, 3)
        hi = al_at(nd, 4)
        return xa_obj_wasm_dw_inl_ranges(tail(nodes), abs_map, (cons(cons(lo, hi), acc) if (numberp(aoff) and (lo < hi)) else acc))

# True when `[lo, hi)` overlaps any `(rlo . rhi)` interval in `ranges`.
# local
def xa_obj_wasm_dw_overlaps_p(lo, hi, ranges):
    if (ranges is None):
        return None
    elif ((lo < tail(head(ranges))) and (head(head(ranges)) < hi)):
        return True
    else:
        return xa_obj_wasm_dw_overlaps_p(lo, hi, tail(ranges))

# Insert `(lo hi vdie)` into lexical-block groups `blks` (list of `(lo hi . rev-vdies)`): merge on exact `(lo, hi)`
# match, fail closed (drop) if `[lo, hi)` overlaps `inl-ranges` or any distinct group in `blks`.
# local
def xa_obj_wasm_dw_blk_add_eq(lo, hi, vdie, blks, acc):
    if (blks is None):
        return None
    elif (al_num_eq(nth(0, head(blks)), lo) and al_num_eq(nth(1, head(blks)), hi)):
        return xa_rev_prepend(acc, cons(cons(lo, cons(hi, cons(vdie, tail(tail(head(blks)))))), tail(blks)))
    else:
        return xa_obj_wasm_dw_blk_add_eq(lo, hi, vdie, tail(blks), cons(head(blks), acc))

# True when `[lo, hi)` overlaps any group `(glo ghi . _)` in `blks`.
# local
def xa_obj_wasm_dw_blk_overlaps_p(lo, hi, blks):
    if (blks is None):
        return None
    elif ((lo < nth(1, head(blks))) and (nth(0, head(blks)) < hi)):
        return True
    else:
        return xa_obj_wasm_dw_blk_overlaps_p(lo, hi, tail(blks))

# Encode grouped `DW_TAG_lexical_block` DIEs (abbrev 13) in `blks` into bytes.
# local
def xa_obj_wasm_dw_emit_blks(blks, acc):
    if (blks is None):
        return xa_dw_join(reverse(acc))
    else:
        b = head(blks)
        lo = nth(0, b)
        hi = nth(1, b)
        vs = xa_dw_join(reverse(tail(tail(b))))
        return xa_obj_wasm_dw_emit_blks(tail(blks), cons(xa_dw_join([xa_dw_u8(13), xa_dw_u32(lo), xa_dw_u32(al_wrap((hi - lo))), vs, xa_dw_u8(0)]), acc))

# Emit Wasm `DW_TAG_variable` DIEs (abbrev 6) for live `dbg-locals` entries `dlocs`, grouping shadowed inner
# bindings into disjoint PC-scoped `DW_TAG_lexical_block` DIEs (abbrev 13) that never overlap sibling blocks
# or `DW_TAG_inlined_subroutine` ranges `inl-ranges`: `(bytes . st1)`.
# local
def xa_obj_wasm_dw_var_dies(dlocs, vmap, lvt, lmap, luse, np, ty_map, stmts, low, sz, name_fins, inl_ranges, seen, st, acc, blks):
    if (dlocs is None):
        return cons(xa_dw_join([xa_dw_join(reverse(acc)), xa_obj_wasm_dw_emit_blks(reverse(blks), None)]), st)
    else:
        d = head(dlocs)
        vnm = al_at(d, 0)
        dsrc = al_at(d, 1)
        rf = xa_obj_wasm_dw_resolve_fin(d, vmap, lmap, np)
        fin = (None if (rf is None) else head(rf))
        ssa = (al_at(d, 2) if (rf is None) else tail(rf))
        vty = (
            al_at(d, 5)
            if ((not (rf is None)) and (not al_equal(ssa, al_at(d, 2))) and (al_len(d) > 5))
            else al_at(d, 3)
        )
        if (fin is None):
            return xa_obj_wasm_dw_var_dies(tail(dlocs), vmap, lvt, lmap, luse, np, ty_map, stmts, low, sz, name_fins, inl_ranges, seen, st, acc, blks)
        else:
            f0 = (xa_dws_src_file(dsrc) if numberp(dsrc) else 1)
            l0 = (xa_dws_src_line(dsrc) if numberp(dsrc) else 1)
            f = (f0 if (f0 > 0) else 1)
            l = (l0 if (l0 > 0) else 1)
            shad_p = al_bool((vnm in seen))
            sp = (
                xa_obj_wasm_dw_shadow_span(fin, f, l, name_fins.get(vnm), luse, stmts, sz)
                if (al_truthy(shad_p) and (sz > 0))
                else None
            )
            abs_lo = (0 if (sp is None) else al_wrap((low + head(sp))))
            abs_hi = (0 if (sp is None) else al_wrap((low + tail(sp))))
            if (al_truthy(shad_p) and
                ((sp is None) or al_truthy(xa_obj_wasm_dw_overlaps_p(abs_lo, abs_hi, inl_ranges)))):
                return xa_obj_wasm_dw_var_dies(tail(dlocs), vmap, lvt, lmap, luse, np, ty_map, stmts, low, sz, name_fins, inl_ranges, seen, st, acc, blks)
            else:
                sr = xa_dw_strtab_add(vnm, st)
                tk = xa_obj_wasm_dw_vty(vty, (lvt.get(ssa) if mapp(lvt) else None))
                t0 = ty_map.get(tk)
                ty = (t0 if numberp(t0) else ty_map.get("val"))
                vdie = xa_dw_join(
                    [
                        xa_dw_u8(6),
                        xa_dw_u32(head(sr)),
                        xa_dw_uleb(f),
                        xa_dw_uleb(l),
                        xa_dw_u32(ty),
                        xa_obj_wasm_dw_loc_expr(fin)
                    ]
                )
                if (not al_truthy(shad_p)):
                    return xa_obj_wasm_dw_var_dies(tail(dlocs), vmap, lvt, lmap, luse, np, ty_map, stmts, low, sz, name_fins, inl_ranges, map_put(seen, vnm, True), tail(sr), cons(vdie, acc), blks)
                else:
                    merged = xa_obj_wasm_dw_blk_add_eq(abs_lo, abs_hi, vdie, blks, None)
                    if (not (merged is None)):
                        return xa_obj_wasm_dw_var_dies(tail(dlocs), vmap, lvt, lmap, luse, np, ty_map, stmts, low, sz, name_fins, inl_ranges, seen, tail(sr), acc, merged)
                    elif al_truthy(xa_obj_wasm_dw_blk_overlaps_p(abs_lo, abs_hi, blks)):
                        return xa_obj_wasm_dw_var_dies(tail(dlocs), vmap, lvt, lmap, luse, np, ty_map, stmts, low, sz, name_fins, inl_ranges, seen, st, acc, blks)
                    else:
                        return xa_obj_wasm_dw_var_dies(tail(dlocs), vmap, lvt, lmap, luse, np, ty_map, stmts, low, sz, name_fins, inl_ranges, seen, tail(sr), acc, cons([abs_lo, abs_hi, vdie], blks))

# Encode all Wasm `DW_TAG_subprogram` DIEs (with params, locals and inlined children): `(bytes-list . st1)`.
# local
def xa_obj_wasm_dw_sub_dies(subs, funs, ftypes, dbg_vmaps, inlm, ty_map, abs_map, st, acc):
    if (subs is None):
        return cons(reverse(acc), st)
    else:
        s = head(subs)
        nm = nth(0, s)
        low = nth(3, s)
        sz = nth(4, s)
        stmts = nth(5, s)
        lmap = nth(6, s)
        luse = nth(7, s)
        dnm = (nth(8, s) if stringp(nth(8, s)) else nm)
        sr = xa_dw_strtab_add(dnm, st)
        vmr = (dbg_vmaps.get(nm) if mapp(dbg_vmaps) else None)
        pv = (al_at(vmr, 2) if vecp(vmr) else None)
        np = xa_list_len(pv)
        pnames = (xa_dwl_params(xa_sb_get_val(dnm, funs)) if ((not (funs is None)) and (np > 0)) else None)
        pr = (
            cons("", tail(sr))
            if (pnames is None)
            else xa_obj_wasm_dw_param_dies(pnames, pv, 0, ty_map, tail(sr), None)
        )
        inls = (inlm.get(low) if mapp(inlm) else None)
        inl_ranges = (None if (inls is None) else xa_obj_wasm_dw_inl_ranges(inls, abs_map, None))
        dlocs = (al_at(vmr, 3) if (vecp(vmr) and (al_len(vmr) > 3)) else None)
        nfins = (None if (dlocs is None) else xa_obj_wasm_dw_name_fins(dlocs, al_at(vmr, 0), lmap, np, {}))
        vr = (
            cons("", tail(pr))
            if (dlocs is None)
            else xa_obj_wasm_dw_var_dies(dlocs, al_at(vmr, 0), al_at(vmr, 1), lmap, luse, np, ty_map, stmts, low, sz, nfins, inl_ranges, {}, tail(pr), None, None)
        )
        ib = ("" if (inls is None) else xa_obj_wasm_dw_inl_dies(inls, abs_map, None))
        kids = xa_dw_join([head(pr), head(vr), ib])
        has_kids = al_bool((al_len(kids) > 0))
        die = (
            xa_dw_join(
                [
                    xa_dw_u8(3),
                    xa_dw_u32(head(sr)),
                    xa_dw_u32(nth(1, s)),
                    xa_dw_u32(nth(2, s)),
                    xa_dw_u32(low),
                    xa_dw_u32(sz),
                    kids,
                    xa_dw_u8(0)
                ]
            )
            if al_truthy(has_kids)
            else xa_dw_join(
                [
                    xa_dw_u8(2),
                    xa_dw_u32(head(sr)),
                    xa_dw_u32(nth(1, s)),
                    xa_dw_u32(nth(2, s)),
                    xa_dw_u32(low),
                    xa_dw_u32(sz)
                ]
            )
        )
        return xa_obj_wasm_dw_sub_dies(tail(subs), funs, ftypes, dbg_vmaps, inlm, ty_map, abs_map, tail(vr), cons(die, acc))

# Emit statement-level `.debug_line` opcodes for one Wasm subprogram's exact `(rel-off . src)` list.
# local
def xa_obj_wasm_dw_line_stmts(stmts, sz, cur_rel, cur_file, cur_line, acc):
    if (stmts is None):
        return cons(cur_rel, acc)
    else:
        r = head(stmts)
        ro = head(r)
        src = tail(r)
        f = xa_dws_src_file(src)
        l = xa_dws_src_line(src)
        if ((ro <= cur_rel) or
            (ro >= sz) or
            (f <= 0) or
            (l <= 0) or
            (al_num_eq(f, cur_file) and al_num_eq(l, cur_line))):
            return xa_obj_wasm_dw_line_stmts(tail(stmts), sz, cur_rel, cur_file, cur_line, acc)
        else:
            a1 = (acc if al_num_eq(f, cur_file) else cons(xa_dw_uleb(f), cons(xa_dw_u8(4), acc)))
            a2 = (
                a1
                if al_num_eq(l, cur_line)
                else cons(xa_dw_sleb(al_wrap((l - cur_line))), cons(xa_dw_u8(3), a1))
            )
            a3 = cons(xa_dw_u8(1), cons(xa_dw_uleb(al_wrap((ro - cur_rel))), cons(xa_dw_u8(2), a2)))
            return xa_obj_wasm_dw_line_stmts(tail(stmts), sz, ro, f, l, a3)

# Emit `.debug_line` sequences for all Wasm user subprograms `subs` (`addr_size = 4`, Code-section-relative PCs).
# local
def xa_obj_wasm_dw_line_seqs(subs, acc):
    if (subs is None):
        return xa_dw_join(reverse(acc))
    else:
        s = head(subs)
        f = nth(1, s)
        l = nth(2, s)
        low = nth(3, s)
        sz = nth(4, s)
        stmts = nth(5, s)
        a0 = cons(
            xa_dw_u8(1),
            cons(
                xa_dw_sleb(al_wrap((l - 1))),
                cons(
                    xa_dw_u8(3),
                    cons(
                        xa_dw_uleb(f),
                        cons(
                            xa_dw_u8(4),
                            cons(xa_dw_u32(low), cons(xa_dw_u8(2), cons(xa_dw_u8(5), cons(xa_dw_u8(0), acc))))
                        )
                    )
                )
            )
        )
        sr = xa_obj_wasm_dw_line_stmts(stmts, sz, 0, f, l, a0)
        a1 = cons(
            xa_dw_u8(1),
            cons(
                xa_dw_u8(1),
                cons(xa_dw_u8(0), cons(xa_dw_uleb(al_wrap((sz - head(sr)))), cons(xa_dw_u8(2), tail(sr))))
            )
        )
        return xa_obj_wasm_dw_line_seqs(tail(subs), a1)

# Build DWARF v4 `.debug_line` payload for Wasm user subprograms `subs` and source file list `usrcs`.
# local
def xa_obj_wasm_dw_line(subs, usrcs):
    files = (["<alien>"] if (usrcs is None) else usrcs)
    pro = xa_dw_join(
        [
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(251),
            xa_dw_u8(14),
            xa_dw_u8(13),
            xa_dw_u8(0),
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(0),
            xa_dw_u8(0),
            xa_dw_u8(0),
            xa_dw_u8(1),
            xa_dw_u8(0),
            xa_dw_u8(0),
            xa_dw_u8(1),
            xa_dw_u8(0),
            xa_dw_line_files(files, None)
        ]
    )
    prog = xa_obj_wasm_dw_line_seqs(subs, None)
    ulen = al_wrap((al_wrap((6 + al_len(pro))) + al_len(prog)))
    return xa_dw_join([xa_dw_u32(ulen), xa_dw_u16(4), xa_dw_u32(al_len(pro)), pro, prog])

# Build WebAssembly DWARF v4 custom sections (`.debug_abbrev`, `.debug_info`, `.debug_line`, `.debug_str`)
# with formal parameters, locals (`DW_OP_WASM_location`), inlined subroutines, and struct/ADT DIEs.
# !caps: (!fs-ro !try)
def xa_obj_wasm_dwarf_customs(funcs, all_names, dbg_rows, dbg_lmaps, nimp, u_start, u_end, remap, dbg, cmod, dbg_vmaps):
    if (dbg is None):
        return None
    else:
        disp = xa_dw_display(dbg)
        cdir = al_at(disp, 0)
        usrcs = al_at(disp, 1)
        scan = xa_dw_scan_sources(nth(1, dbg))
        lmap = al_at(scan, 0)
        structs = xa_dw_scan_structs(nth(1, dbg))
        spans = xa_obj_wasm_code_spans(funcs)
        kept = xa_be_wasm_keep_names(all_names, 0, remap, None)
        fnames = xa_be_wasm_drop_n(kept, nimp)
        uset = xa_obj_wasm_dw_user_set(u_start, u_end, remap, {})
        subs = xa_obj_wasm_dw_subs(spans, fnames, dbg_rows, dbg_lmaps, uset, lmap, dbg_vmaps, nimp, None)
        bnds = (cons(0, 0) if (subs is None) else xa_obj_wasm_dw_bounds(subs, nth(3, head(subs)), 0))
        cu_lo = head(bnds)
        cu_sz = al_wrap((tail(bnds) - cu_lo))
        p0 = xa_dw_strtab_add(xa_dw_producer(), xa_dw_strtab_new())
        p1 = xa_dw_strtab_add((head(usrcs) if pairp(usrcs) else "<alien>"), tail(p0))
        p2 = xa_dw_strtab_add(cdir, tail(p1))
        cu_die = xa_dw_join(
            [
                xa_dw_u8(1),
                xa_dw_u32(head(p0)),
                xa_dw_u16(xa_dw_lang()),
                xa_dw_u32(head(p1)),
                xa_dw_u32(head(p2)),
                xa_dw_u32(0),
                xa_dw_u32(cu_lo),
                xa_dw_u32(cu_sz)
            ]
        )
        off0 = al_wrap((11 + al_len(cu_die)))
        bt = xa_obj_wasm_dw_base_types(off0, tail(p2))
        off1 = al_wrap((off0 + al_len(al_at(bt, 0))))
        st_ty = (
            ["", al_at(bt, 1), al_at(bt, 2)]
            if (structs is None)
            else xa_obj_wasm_dw_structs(structs, al_at(bt, 1), off1, al_at(bt, 2), None)
        )
        off2 = al_wrap((off1 + al_len(al_at(st_ty, 0))))
        inlm = xa_obj_wasm_dw_inlm(subs, {})
        callees = (
            xa_dw_all_inl_callees(xa_dwc_isort(map_keys(inlm)), inlm, {}, None)
            if (al_len(inlm) > 0)
            else None
        )
        ab = (
            ["", {}, al_at(st_ty, 2)]
            if (callees is None)
            else xa_obj_wasm_dw_abs_subs(callees, lmap, off2, al_at(st_ty, 2), None, {})
        )
        funs = (None if (cmod is None) else xa_cmod_xcmfuns(cmod))
        tt = (None if (cmod is None) else xa_cmod_typtbl(cmod))
        ftypes = (head(tt) if pairp(tt) else None)
        sd = xa_obj_wasm_dw_sub_dies(subs, funs, ftypes, dbg_vmaps, inlm, al_at(st_ty, 1), al_at(ab, 1), al_at(ab, 2), None)
        body = xa_dw_join(
            cons(
                cu_die,
                cons(
                    al_at(bt, 0),
                    cons(al_at(st_ty, 0), cons(al_at(ab, 0), xa_append_fast(head(sd), [xa_dw_u8(0)])))
                )
            )
        )
        info = xa_dw_join([xa_dw_u32(al_wrap((7 + al_len(body)))), xa_dw_u16(4), xa_dw_u32(0), xa_dw_u8(4), body])
        abbrev = xa_obj_wasm_dw_abbrev()
        line = xa_obj_wasm_dw_line(subs, usrcs)
        dstr = xa_dw_strtab_bytes(tail(sd))
        return [[".debug_abbrev", abbrev], [".debug_info", info], [".debug_line", line], [".debug_str", dstr]]

# Mark signature indices referenced by surviving functions or imports.
def xa_obj_wasm_pp_type_uses(recs, col, m):
    if (recs is None):
        return m
    else:
        return xa_obj_wasm_pp_type_uses(tail(recs), col, map_put(m, nth(col, head(recs)), True))

# Retain live signatures, recording the old-to-new index map in declaration order.
def xa_obj_wasm_pp_type_plan(types, uses, i, j, m, acc):
    if (types is None):
        return cons(reverse(acc), m)
    elif (not (i in uses)):
        return xa_obj_wasm_pp_type_plan(tail(types), uses, al_wrap((i + 1)), j, m, acc)
    else:
        return xa_obj_wasm_pp_type_plan(tail(types), uses, al_wrap((i + 1)), al_wrap((j + 1)), map_put(m, i, j), cons(head(types), acc))

# Rewrite imports or defined functions, preserving all non-signature fields.
def xa_obj_wasm_pp_type_recs(recs, imports_p, m, acc):
    if (recs is None):
        return reverse(acc)
    else:
        r = head(recs)
        return xa_obj_wasm_pp_type_recs(tail(recs), imports_p, m, cons(
            (
                [head(r), nth(1, r), m.get(nth(2, r))]
                if al_truthy(imports_p)
                else cons(m.get(head(r)), tail(r))
            ),
            acc
        ))

# Compact backend signatures after shaking; call_indirect and tags reserve indices 0 and 1.
def xa_obj_wasm_pp_types(types, imports, funcs):
    uses = xa_obj_wasm_pp_type_uses(imports, 2, xa_obj_wasm_pp_type_uses(funcs, 0, map_put(map_put({}, 0, True), 1, True)))
    plan = xa_obj_wasm_pp_type_plan(types, uses, 0, 0, {}, None)
    return [
        head(plan),
        xa_obj_wasm_pp_type_recs(imports, True, tail(plan), None),
        xa_obj_wasm_pp_type_recs(funcs, None, tail(plan), None)
    ]

# Forward bytes of one post-processed body (all locals parameters) with identity call numbering (trap function 7).
def xa_obj_wasm_pp_run(body, rv):
    r = xa_obj_wasm_pp_body(body, 64, None, rv, 7)
    return xa_obj_wasm_pp_fix(nth(0, r), xa_obj_wasm_pp_imp_map(0, 16, {}), nth(3, r), None)

# Post-processed (typeidx locals body-rev targets local-map) record of a parameterless body for the shake cases.
def xa_obj_wasm_pp_rec(body):
    r = xa_obj_wasm_pp_body(body, 0, None, None, 0)
    return [0, None, nth(0, r), nth(1, r), nth(3, r)]

# Name of each failing post-pass case among (name got want) triples.
def xa_obj_wasm_pp_check(cases, acc):
    if (cases is None):
        return reverse(acc)
    elif al_equal(nth(1, head(cases)), nth(2, head(cases))):
        return xa_obj_wasm_pp_check(tail(cases), acc)
    else:
        return xa_obj_wasm_pp_check(tail(cases), cons(nth(0, head(cases)), acc))

# Post-pass regression cases: tee/elision, immediates that look like local ops, compare inversion, trap branch
# depths with label shifting (one and two wrapper blocks) and dead-function shaking with call renumbering.
def xa_obj_wasm_pp_selftest():
    tbr = [sym("tbr")]
    sh = xa_obj_wasm_pp_shake([xa_obj_wasm_pp_rec([16, 3]), xa_obj_wasm_pp_rec([16, 1]), xa_obj_wasm_pp_rec([16, 0])], 1, [1])
    rl = xa_obj_wasm_pp_body([32, 3, 32, 3, 124, 32, 2, 26, 34, 0, 26], 1, [126, 127, 126, 126], None, 0)
    ts = xa_obj_wasm_pp_types([sym("closure"), sym("tag"), sym("dead"), sym("live")], [["env", "f", 3]], [[3, None, None]])
    return xa_obj_wasm_pp_check([
        [
            "tee-and-elide",
            xa_obj_wasm_pp_run([32, 0, 33, 1, 32, 1, 32, 1, 124, 33, 2, 32, 2, 26], None),
            [32, 0, 34, 1, 32, 1, 124, 26]
        ],
        [
            "immediates",
            xa_obj_wasm_pp_run([66, 33, 32, 33, 33, 33, 32, 5, 65, 161, 33, 26], None),
            [66, 33, 32, 33, 33, 33, 32, 5, 65, 161, 33, 26]
        ],
        [
            "cmp-invert",
            xa_obj_wasm_pp_run([32, 0, 32, 1, 81, 33, 2, 32, 2, 69, 13, 0], None),
            [32, 0, 32, 1, 82, 13, 0]
        ],
        [
            "cmp-keep",
            xa_obj_wasm_pp_run([32, 0, 32, 1, 81, 33, 2, 32, 2, 69, 32, 2, 26], None),
            [32, 0, 32, 1, 81, 34, 2, 69, 32, 2, 26]
        ],
        [
            "trap-depth",
            xa_obj_wasm_pp_run([2, 64, 65, 1, tbr, 12, 1, 65, 0, 14, 1, 0, 1, 11, 0], None),
            [2, 64, 2, 64, 65, 1, 13, 1, 12, 2, 65, 0, 14, 1, 0, 2, 11, 0, 11, 16, 7, 0]
        ],
        [
            "trap-result",
            xa_obj_wasm_pp_run([65, 1, tbr, 66, 5], [126]),
            [2, 64, 2, 126, 65, 1, 13, 1, 66, 5, 11, 15, 11, 16, 7, 0]
        ],
        ["shake-funcs", xa_list_len(head(sh)), 2],
        ["shake-calls", nth(2, head(head(sh))), [16, 2]],
        ["shake-import", nth(2, nth(1, head(sh))), [16, 0]],
        ["shake-dead", tail(sh).get(2), None],
        [
            "compact-types-keeps-implicit-indices",
            ts,
            [[sym("closure"), sym("tag"), sym("live")], [["env", "f", 2]], [[2, None, None]]]
        ],
        ["relocal-decls", nth(2, rl), [126, 127]],
        [
            "relocal-body",
            xa_obj_wasm_pp_fix(nth(0, rl), {}, nth(3, rl), None),
            [32, 1, 32, 1, 124, 32, 2, 26, 26]
        ],
        [
            "spg-add",
            xa_obj_wasm_pp_run([32, 0, 33, 1, 66, 5, 32, 1, 124, 26], None),
            [32, 0, 66, 5, 124, 26]
        ],
        [
            "spg-lt-flip",
            xa_obj_wasm_pp_run([32, 0, 33, 1, 32, 2, 32, 1, 83, 69, 26], None),
            [32, 0, 32, 2, 87, 26]
        ],
        [
            "spg-i32-add",
            xa_obj_wasm_pp_run([32, 0, 33, 1, 65, 5, 32, 1, 106, 26], None),
            [32, 0, 65, 5, 106, 26]
        ],
        [
            "spg-i32-lt-flip",
            xa_obj_wasm_pp_run([32, 0, 33, 1, 32, 2, 32, 1, 72, 69, 26], None),
            [32, 0, 32, 2, 76, 26]
        ],
        [
            "spg-neg-two-reads",
            xa_obj_wasm_pp_run([32, 0, 33, 1, 66, 5, 32, 1, 124, 32, 1, 124, 26], None),
            [32, 0, 33, 1, 66, 5, 32, 1, 124, 32, 1, 124, 26]
        ],
        [
            "spg-neg-push-pend",
            xa_obj_wasm_pp_run([32, 0, 33, 1, 32, 1, 32, 1, 124, 26], None),
            [32, 0, 34, 1, 32, 1, 124, 26]
        ],
        [
            "spg-neg-sub",
            xa_obj_wasm_pp_run([32, 0, 33, 1, 66, 5, 32, 1, 125, 26], None),
            [32, 0, 33, 1, 66, 5, 32, 1, 125, 26]
        ],
        [
            "spg-neg-tee",
            xa_obj_wasm_pp_run([32, 0, 33, 1, 66, 5, 34, 2, 32, 1, 124, 32, 2, 124, 26], None),
            [32, 0, 33, 1, 66, 5, 34, 2, 32, 1, 124, 32, 2, 124, 26]
        ],
        [
            "simd-const",
            xa_obj_wasm_pp_run([253, 12, 33, 0, 32, 0, 34, 1, 33, 1, 32, 1, 33, 2, 32, 2, 34, 3, 26], None),
            [253, 12, 33, 0, 32, 0, 34, 1, 33, 1, 32, 1, 33, 2, 32, 2, 34, 3, 26]
        ],
        [
            "simd-lane",
            xa_obj_wasm_pp_run([32, 0, 253, 27, 32, 33, 1, 32, 1, 26], None),
            [32, 0, 253, 27, 32, 26]
        ],
        [
            "simd-wide-sub",
            xa_obj_wasm_pp_run([32, 0, 32, 1, 253, 174, 1, 33, 2, 32, 2, 26], None),
            [32, 0, 32, 1, 253, 174, 1, 26]
        ],
        [
            "simd-memarg",
            xa_obj_wasm_pp_run([32, 0, 253, 0, 4, 33, 33, 1, 32, 1, 26], None),
            [32, 0, 253, 0, 4, 33, 26]
        ],
        [
            "simd-load-lane",
            xa_obj_wasm_pp_run([32, 0, 32, 1, 253, 84, 0, 0, 32, 33, 2, 32, 2, 26], None),
            [32, 0, 32, 1, 253, 84, 0, 0, 32, 26]
        ],
        [
            "shake-ref-func",
            nth(
                2,
                head(head(xa_obj_wasm_pp_shake([xa_obj_wasm_pp_rec([210, 3, 26]), xa_obj_wasm_pp_rec([16, 1]), xa_obj_wasm_pp_rec([16, 0])], 1, [1])))
            ),
            [210, 2, 26]
        ]
    ], None)

# Inspect copy rewrites before local renumbering so test bodies can refer to stable local indices.
def xa_obj_wasm_pp_copy_test(body):
    r = xa_obj_wasm_pp_body_rw(body, 1, [126, 126], None, 7)
    return xa_obj_wasm_pp_fix(head(r), xa_obj_wasm_pp_imp_map(0, 16, {}), {}, None)

# Pin the single-use optimization and its guards against changed sources, branch joins, GC reloads and chains.
def xa_obj_wasm_pp_copy_selftest():
    modified = [32, 0, 33, 1, 66, 5, 34, 0, 26, 32, 1, 26]
    branch = [32, 0, 33, 1, 65, 1, 4, 64, 66, 5, 33, 0, 11, 32, 1, 26]
    reload = [32, 0, 33, 1, 16, 3, 65, 0, 41, 3, 0, 33, 1, 32, 1, 26]
    twice = [32, 0, 33, 1, 1, 32, 1, 32, 1, 124, 26]
    spg_alias = [32, 0, 66, 1, 124, 33, 1, 32, 1, 33, 2, 66, 5, 32, 2, 124, 26]
    spg_alias2 = [32, 0, 66, 1, 124, 33, 1, 32, 1, 33, 2, 66, 5, 32, 2, 124, 32, 1, 124, 26]
    return xa_obj_wasm_pp_check([
        ["copy-single", xa_obj_wasm_pp_copy_test([32, 0, 33, 1, 1, 32, 1, 26]), [1, 32, 0, 26]],
        ["copy-tee-modified", xa_obj_wasm_pp_copy_test(modified), modified],
        ["copy-branch-boundary", xa_obj_wasm_pp_copy_test(branch), branch],
        ["copy-gc-reload", xa_obj_wasm_pp_copy_test(reload), [32, 0, 33, 1, 16, 3, 65, 0, 41, 3, 0, 26]],
        ["copy-two-reads", xa_obj_wasm_pp_copy_test(twice), twice],
        [
            "copy-chain",
            xa_obj_wasm_pp_copy_test([32, 0, 33, 1, 1, 32, 1, 33, 2, 1, 66, 5, 33, 0, 32, 2, 26]),
            [1, 32, 0, 33, 2, 1, 66, 5, 33, 0, 32, 2, 26]
        ],
        [
            "spg-neg-aliased",
            xa_obj_wasm_pp_copy_test(spg_alias),
            [32, 0, 66, 1, 124, 33, 1, 66, 5, 32, 1, 124, 26]
        ],
        [
            "spg-neg-aliased-extra",
            xa_obj_wasm_pp_copy_test(spg_alias2),
            [32, 0, 66, 1, 124, 33, 1, 66, 5, 32, 1, 124, 32, 1, 124, 26]
        ]
    ], None)

# Verify memory-import binary encoding (alone, alongside function imports, and >256 MiB max pages).
def xa_obj_wasm_mem_import_selftest():
    only_mem = xa_obj_wasm_emit([cons(sym("mem-import"), ["env", "memory", 16, 4096])])
    with_fn = xa_obj_wasm_emit([
        cons(sym("types"), [[None, None]]),
        cons(sym("imports"), [["env", "p", 0]]),
        cons(sym("mem-import"), ["env", "memory", 64, 32768])
    ])
    big_def = xa_obj_wasm_emit([cons(sym("memory"), [16, 65536])])
    return xa_obj_wasm_pp_check([
        [
            "mem-import-only",
            only_mem,
            [
                0,
                97,
                115,
                109,
                1,
                0,
                0,
                0,
                2,
                17,
                1,
                3,
                101,
                110,
                118,
                6,
                109,
                101,
                109,
                111,
                114,
                121,
                2,
                1,
                16,
                128,
                32
            ]
        ],
        [
            "mem-import-with-fn",
            with_fn,
            [
                0,
                97,
                115,
                109,
                1,
                0,
                0,
                0,
                1,
                4,
                1,
                96,
                0,
                0,
                2,
                26,
                2,
                3,
                101,
                110,
                118,
                1,
                112,
                0,
                0,
                3,
                101,
                110,
                118,
                6,
                109,
                101,
                109,
                111,
                114,
                121,
                2,
                1,
                64,
                128,
                128,
                2
            ]
        ],
        ["mem-def-65536", big_def, [0, 97, 115, 109, 1, 0, 0, 0, 5, 6, 1, 1, 16, 128, 128, 4]]
    ], None)

# CLI entry (`alien-compiler --call xa-obj-wasm-pp-selftest-cli`) failing unless every post-pass case passes.
# !caps: !io
def xa_obj_wasm_pp_selftest_cli():
    bad = xa_append_fast(
        xa_obj_wasm_pp_selftest(),
        xa_append_fast(xa_obj_wasm_pp_copy_selftest(), xa_obj_wasm_mem_import_selftest())
    )
    if (bad is None):
        print("[PASS] wasm body post-pass self-test (38 cases)")
        return 0
    else:
        raise RuntimeError(("wasm body post-pass self-test failed: " + format_sexp(bad)))

# Build a small module exercising every section and the tail-call, br_table, memory and EH encoders.
def xa_obj_wasm_selftest_spec():
    i64_2 = xa_obj_wasm_i64()
    i32 = xa_obj_wasm_i32()
    b0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    (
                                                                                                        lambda __th_13:
                                                                                                            (
                                                                                                                lambda __th_14:
                                                                                                                    (
                                                                                                                        lambda __th_15:
                                                                                                                            (
                                                                                                                                lambda __th_16:
                                                                                                                                    (
                                                                                                                                        lambda __th_17:
                                                                                                                                            (
                                                                                                                                                lambda __th_18:
                                                                                                                                                    (
                                                                                                                                                        lambda __th_19:
                                                                                                                                                            (
                                                                                                                                                                lambda __th_20:
                                                                                                                                                                    (
                                                                                                                                                                        lambda __th_21:
                                                                                                                                                                            (
                                                                                                                                                                                lambda __th_22:
                                                                                                                                                                                    (
                                                                                                                                                                                        lambda __th_23:
                                                                                                                                                                                            (lambda __th_24: xa_obj_wasm_return_call(2, __th_24))(xa_obj_wasm_local_get(1, __th_23))
                                                                                                                                                                                    )(xa_obj_wasm_end(__th_22))
                                                                                                                                                                            )(xa_obj_wasm_end(__th_21))
                                                                                                                                                                    )(xa_obj_wasm_br(0, __th_20))
                                                                                                                                                            )(xa_obj_wasm_local_set(0, __th_19))
                                                                                                                                                    )(xa_obj_wasm_op(125, __th_18))
                                                                                                                                            )(xa_obj_wasm_i64_const(1, __th_17))
                                                                                                                                    )(xa_obj_wasm_local_get(0, __th_16))
                                                                                                                            )(xa_obj_wasm_local_set(1, __th_15))
                                                                                                                    )(xa_obj_wasm_op(124, __th_14))
                                                                                                            )(xa_obj_wasm_local_get(0, __th_13))
                                                                                                    )(xa_obj_wasm_local_get(1, __th_12))
                                                                                            )(xa_obj_wasm_end(__th_11))
                                                                                    )(xa_obj_wasm_br_table([0, 0], 0, __th_10))
                                                                            )(xa_obj_wasm_i32_const(0, __th_9))
                                                                    )(xa_obj_wasm_block(64, __th_8))
                                                            )(xa_obj_wasm_br_if(1, __th_7))
                                                    )(xa_obj_wasm_op(80, __th_6))
                                            )(xa_obj_wasm_local_get(0, __th_5))
                                    )(xa_obj_wasm_loop(64, __th_4))
                            )(xa_obj_wasm_block(64, __th_3))
                    )(xa_obj_wasm_local_set(1, __th_2))
            )(xa_obj_wasm_i64_const(0, __th_1))
    )(None)
    b1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (lambda __th_7: xa_obj_wasm_drop(__th_7))(xa_obj_wasm_memory_size(__th_6))
                                            )(xa_obj_wasm_mem(41, 3, 0, __th_5))
                                    )(xa_obj_wasm_i32_const(4096, __th_4))
                            )(xa_obj_wasm_mem(55, 3, 0, __th_3))
                    )(xa_obj_wasm_local_get(0, __th_2))
            )(xa_obj_wasm_i32_const(4096, __th_1))
    )(None)
    b2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (lambda __th_9: xa_obj_wasm_return_call_indirect(0, __th_9))(xa_obj_wasm_i32_const(0, __th_8))
                                                            )(xa_obj_wasm_i64_const(5, __th_7))
                                                    )(xa_obj_wasm_drop(__th_6))
                                            )(xa_obj_wasm_i64_const(-7046029254386353131, __th_5))
                                    )(xa_obj_wasm_end(__th_4))
                            )(xa_obj_wasm_catch(0, __th_3))
                    )(xa_obj_wasm_throw(0, __th_2))
            )(xa_obj_wasm_try(64, __th_1))
    )(None)
    b3 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (lambda __th_7: xa_obj_wasm_drop(__th_7))(xa_obj_wasm_memory_grow(__th_6))
                                            )(xa_obj_wasm_i32_const(1, __th_5))
                                    )(xa_obj_wasm_global_set(0, __th_4))
                            )(xa_obj_wasm_op(133, __th_3))
                    )(xa_obj_wasm_i64_const(9223372036854775808, __th_2))
            )(xa_obj_wasm_call(0, __th_1))
    )(None)
    return [
        cons(sym("types"), [[[i64_2], [i64_2]], [None, [i64_2]], [None, None]]),
        cons(sym("imports"), [["fixture", "init", 1]]),
        cons(
            sym("funcs"),
            [[0, [i64_2], reverse(b0)], [0, None, reverse(b1)], [1, None, reverse(b2)], [2, None, reverse(b3)]]
        ),
        cons(sym("table"), [1, 1]),
        cons(sym("memory"), [1, 16]),
        cons(sym("tags"), [2]),
        cons(sym("globals"), [[i64_2, True, reverse(xa_obj_wasm_i64_const(0, None))]]),
        cons(sym("exports"), [["sum", 0, 1], ["eh", 0, 3], ["memory", 2, 0], ["g0", 3, 0]]),
        cons(sym("start"), 4),
        cons(sym("elems"), [[0, [2]]]),
        cons(sym("datas"), [[8192, [104, 105]]]),
        cons(sym("names"), ["fixture_init", "sum", "mem_rt", "eh", "fixture_start"]),
        cons(sym("customs"), [["alien.fixture", "encoder"]])
    ]

# Encode the self-test module (validated live by tests/multi_target/wasm32_e2e_test.aln under node/bun).
def xa_obj_wasm_selftest_bytes():
    return xa_obj_wasm_emit(xa_obj_wasm_selftest_spec())

# CLI entry (`alien-compiler --call xa-obj-wasm-selftest-cli -- <out.wasm>`) writing the encoder self-test module.
# !caps: (!io !fs)
def xa_obj_wasm_selftest_cli():
    av = xa_obj_cli_after_dd(sys_argv())
    out = (head(av) if pairp(av) else "selftest.wasm")
    xa_obj_write_file(out, xa_obj_wasm_selftest_bytes())
    return 0

